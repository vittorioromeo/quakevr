#ifdef QVR_TESTS
// vr_attach_test.qc -- attach2: weapon attachments, the bayonet on the shotgun and the super shotgun (QC vr_attach.qc; docs/vr-port/
// ATTACHMENTS.md, "The system"). Map vrtesthall, god, notarget, on your feet in the open. Misc/quakevr/attach_test.sh runs them.
// `vr_embed_test 79` (VR, the mock headset; vr_attach_probe 1): the shotgun in the main hand, a bayonet carried in the off hand:
//   brought to the gun's mount it snaps on (the record's .wi_attach, the carried bayonet gone); the drawn bayonet's tip where
//   the server's is (VR_Attach_TipOf: the gun's Pitch/Yaw/Roll in the hand counted); the empty off hand's grip at the mount
//   alone leaves it on, its B/Y then pulls it off into that hand (bayonet2); on again; holstered and drawn, dropped and
//   picked up by the hand, thrown at a grunt (stuck by the bayonet's point): the same record, the bayonet on it throughout;
//   stabbed into a grunt with the shotgun and with the super shotgun (hurt, stuck by its point, the hand on it), the trigger
//   then fires it where it is (one shot from the prop, the grunt hit); the shotgun with its bayonet fired in the hand.
//   Ends `attach: N passed, M failed`.
// `vr_embed_test 80` (flat-screen, -flatscreenmode): J (impulse 52) puts the bayonet the off hand carries on the shotgun, J
//   takes it off into the off hand, J on again; V's thrust sticks it in a grunt; fire shoots where it is; R reloads it there
//   (its clip back up). The super shotgun likewise: stuck, fired empty it breaks open there, R loads and shuts it.
//   Ends `attachflat: N passed, M failed`.
// `vr_embed_test 81` / `82` (persistence): 81 gives the shotgun with a bayonet in the main hand and the super shotgun with one in
//   the left hip holster (prints `attachpersist: set`); after a level change or a save and its load, 82 checks both records
//   still carry their bayonets. Ends `attachpersist: N passed, M failed`.

float VR_AT_SNAP_FRAMES = 3;  // frames between the off hand's nudges towards the mount (its move shows a frame on)
float VR_AT_SNAP_TRIES = 40;  // nudges before the snap counts as failed
float VR_AT_TIP_OFF = 1.5;    // units the drawn bayonet's tip may be off the server's
float VR_AT_HEALTH = 5000;    // the grunts' health (the stabs and shots measured, never killed)
float vr_at_s;
float vr_at_t0;
float vr_at_n;                // the nudges so far
float vr_at_after;            // the state the snap goes on to
float vr_at_count;            // a counter noted before a step (attached, detached, shots)
float vr_at_health;
float vr_at_shells;
float vr_at_flat;
float vr_at_anim;             // 86/87: J's hand trip (flatattachanim)
entity vr_at_dg;              // the dagger's record (84/85)
float vr_at_kind;             // the attachment tested: the bayonet (79/80), the dagger (84/85: daggerattach)
float vr_at_wid;              // the gun the stab case is for
entity vr_at_rec;             // the gun's record
entity vr_at_w;               // the gun lying, thrown or stuck
vector vr_at_aim;             // the off hand's aim as the snap nudges it
float vr_at_mode;             // vr_holster_mode before the test
float VR_AT_SHOT_PUSH = 60;   // bayonet2: u/s at most a stuck gun's shot may shove the grunt it is in
float vr_at_push;             // the most the stuck gun's shot shoved it (u/s, across the floor)

void(float xS) VR_AT_To =
{
    vr_at_s = xS;
    vr_at_t0 = time;
    vr_at_n = 0;
};

// A bayonet spawned and carried in `xHand` of self.
entity(float xHand) VR_AT_Bayonet =
{
    entity e = spawn();
    setorigin(e, VRGetEntHandPos(self, xHand));
    entity oldSelf = self;
    self = e;
    vr_bayonet();
    self = oldSelf;
    setorigin(e, VRGetEntHandPos(self, xHand));
    VR_Carry_Start(self, xHand, e);
    return e;
};

// daggerattach: 84/85 run 79/80 with the dagger (Daggers as Bayonets) in place of the bayonet.
float vr_at_guns; // 96: the bayonet on every other gun that takes one (bayomounts)
float vr_atg_i;   // (96) the gun tested
float VR_AER_COUNT = 11; // (97) the guns embedrate fires (bayofix: 8 .. 10 the GL, prox and RL, two-handed)
float vr_aer_to;         // (97) ... up to (not with) this one
float vr_aer_settle;     // (89, embedbay) let go of as it fires: its animation runs out on the stuck gun
string() VR_AT_Name =
{
    if(vr_at_guns)
    {
        return vr_at_guns == 2 ? (vr_aer_settle ? "embedsettle" : "embedrate") : "attachguns";
    }
    if(vr_at_anim)
    {
        return vr_at_kind == VR_ATT_DAGGER ? "attachanimdagger" : "attachanim";
    }
    if(vr_at_kind == VR_ATT_DAGGER)
    {
        return vr_at_flat ? "attachdaggerflat" : "attachdagger";
    }
    return vr_at_flat ? "attachflat" : "attach";
};

// The attachment the test puts on, into `xHand` of self: a bayonet carried, or a dagger held (a weapon, its own record).
void(float xHand) VR_AT_Attachment =
{
    if(vr_at_kind == VR_ATT_DAGGER)
    {
        VRGiveEntWeapon(self, xHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
        vr_at_dg = VRGetEntWeaponInst(self, xHand);
        W_SetCurrentAmmo();
        return;
    }
    VR_AT_Bayonet(xHand);
};

// Whether the off hand of `p` holds the attachment (taken off into it), and whether it holds nothing (put on).
float(entity p) VR_AT_OffHolds =
{
    if(vr_at_kind == VR_ATT_DAGGER)
    {
        return VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_OffHand)) == VR_SWORDKIND_DAGGER &&
               VRGetEntWeaponInst(p, cVR_OffHand) == vr_at_dg && vr_at_dg != world; // (the same dagger: its record kept on the gun)
    }
    entity c = VR_Carry_Held(p, cVR_OffHand);
    return c != world && c.classname == "vr_bayonet";
};
float(entity p) VR_AT_OffEmpty =
{
    return VR_Carry_Held(p, cVR_OffHand) == world && (vr_at_kind != VR_ATT_DAGGER || VRIsHandEmpty(p, cVR_OffHand));
};

// The off hand's attachment's gap to where it goes on (a bayonet's mount to the gun's mount; a dagger's tip to the drawn
// one's tip), -1 if it holds none.
float(entity p) VR_AT_SnapGap =
{
    if(vr_at_kind == VR_ATT_DAGGER)
    {
        return VR_AT_OffHolds(p) ? vlen(VR_Attach_MuzzleOf(p, cVR_OffHand) - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 2)) : -1;
    }
    entity c = VR_Carry_Held(p, cVR_OffHand);
    return c != world ? vlen(c.origin - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 1)) : -1;
};

// The gun `xWid` in the main hand with a new record (its bayonet on if `xOn`), its clip full and plenty of shells.
void(float xWid, float xOn) VR_AT_Give =
{
    VR_EH_Give(xWid, 0);
    vr_at_rec = VRGetEntWeaponInst(self, cVR_MainHand);
    vr_at_rec.wi_attach = xOn ? vr_at_kind : 0;
    self.ammo_shells = 60;
    vr_at_rec.wi_clip = VR_ClipSizeIn(self, cVR_MainHand);
    W_SetCurrentAmmoFor(cVR_MainHand);
    VRSetAttackFinished(cVR_MainHand, 0);
};

void() VR_AT_Finish =
{
    localcmd("-grabmain\n-graboff\n-attack\nvr_test_handcontact 1 0\nvr_mock_button main trigger 0\nvr_mock_hand_aim off off\nvr_mock_hand_aim main off\n");
    if(!vr_at_flat)
    {
        localcmd("vr_mock_button off secondary 0\nvr_mock_hand_to_absolute 0\n");
    }
    cvar_set("vr_attach_probe", "0");
    cvar_set("vr_holster_mode", ftos(vr_at_mode));
    VR_PE_Finish();
};

// One nudge of the off hand (carrying a bayonet) towards the main hand's gun's mount, pointing along the gun: TRUE once it is on.
float() VR_AT_Snap =
{
    entity p = self;
    if(vr_at_rec.wi_attach == vr_at_kind)
    {
        return TRUE;
    }
    entity c = VR_Carry_Held(p, cVR_OffHand);
    float dg = vr_at_kind == VR_ATT_DAGGER;
    if(dg ? !VR_AT_OffHolds(p) : c == world)
    {
        return FALSE;
    }
    if(vr_at_n == 0 || floor((time - vr_at_t0) * 72 + 0.5) >= vr_at_n * VR_AT_SNAP_FRAMES)
    {
        // (a dagger: its tip to the drawn one's tip, its grip-to-tip along the mounted one's way: VR_Attach_Frame's test)
        vector at = VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, dg ? 2 : 1);
        vector src = dg ? VR_Attach_MuzzleOf(p, cVR_OffHand) : c.origin;
        // (The hand's aim nudged until the carried bayonet points the way it sits on the gun: its hold turns it off the aim.)
        vector want = VR_Attach_Way(p, cVR_MainHand, vr_at_kind);
        vector ca = c.angles;
        ca_x = -ca_x;
        makevectors(ca);
        // (bayonet2: held In the Palm it may lie reversed in the hand, pointing back up the arm, where adding the difference
        // never turns it round: the aim is turned by the turn that takes the bayonet's way onto the mounted way.)
        vector bf = dg ? normalize(src - VRGetEntHandPos(p, cVR_OffHand)) : v_forward;
        vector k = VR_Cross(bf, want);
        if(vlen(k) < 0.01)
        {
            k = VR_Cross(bf, '0 0 1');
        }
        k = normalize(k);
        float cosA = max(-1, min(1, bf * want));
        float sinA = sqrt(max(0, 1 - cosA * cosA));
        makevectors(VRGetEntHandRot(p, cVR_OffHand));
        vector a0 = vr_at_n == 0 ? v_forward : vr_at_aim;
        vr_at_aim = normalize(a0 * cosA + VR_Cross(k, a0) * sinA + k * ((k * a0) * (1 - cosA)));
        localcmd(sprintf("vr_mock_hand_aim off %v\nvr_mock_hand_to off by %v\n", VRGetEntHandPos(p, cVR_OffHand) + vr_at_aim * 8000,
            at - src));
        if(cvar_hget(cvarh_developer) && !(vr_at_n & 7))
        {
            dprint(sprintf("attach: snap nudge %g: attachment %v, target %v (%.1f off, %.2f along); ", vr_at_n, src, at, vlen(at - src), bf * want));
            dprint(sprintf("its angles %v, gun hand %v, off hand %v\n", c.angles, VRGetEntHandRot(p, cVR_MainHand), VRGetEntHandRot(p, cVR_OffHand)));
        }
        vr_at_n = vr_at_n + 1;
    }
    return FALSE;
};

// The drawn bayonet's tip (the client's, vr_attach_probe_tip) against the server's.
void(string xWhat) VR_AT_TipCheck =
{
    float on = cvar_hget(cvarh_vr_attach_probe_drawn);
    vector drawn = [cvar_hget(cvarh_vr_attach_probe_x), cvar_hget(cvarh_vr_attach_probe_y), cvar_hget(cvarh_vr_attach_probe_z)];
    vector server = VR_Attach_TipOf(self, cVR_MainHand);
    if(cvar_hget(cvarh_developer))
    {
        dprint(sprintf("attach: tip drawn %v, server %v; mount %v; muzzle %v; hand %v %v\n", drawn, server,
            VR_Attach_HandPoint(self, cVR_MainHand, vr_at_kind, 1), self.muzzlepos, VRGetEntHandPos(self, cVR_MainHand),
            VRGetEntHandRot(self, cVR_MainHand)));
    }
    VR_Test_Check(on && vlen(drawn - server) <= VR_AT_TIP_OFF, sprintf("%s: the drawn bayonet's tip where the server's is (%.2f units off)",
        xWhat, on ? vlen(drawn - server) : -1));
};

// The gun lying or flying whose record is `r`.
entity(entity r) VR_AT_Lying =
{
    for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
    {
        if(e.weaponinst == r)
        {
            return e;
        }
    }
    return world;
};

void(float xAsk) VR_AT_Begin =
{
    vr_at_guns = (xAsk == 97 || xAsk == 89) ? 2 : (xAsk == 96); // (97 embedfire2's embedrate: the guns of 96 and the shotguns fired stuck)
    vr_aer_settle = xAsk == 89; // (89 embedbay's embedsettle: the shotguns, the nailgun and the thunderbolt let go of as they fire)
    vr_atg_i = 0;
    vr_aer_to = vr_aer_settle ? 4 : VR_AER_COUNT;
    float few = cvar_hget(cvarh_scratch1);
    if(xAsk == 97 && few > 0)
    {
        // (a test aid: `scratch1 <first + 1000 * last>`, one gun or a few: 1 the super shotgun, 2 the nailgun, .. 7 the revolver, 8 .. 10 the GL, prox, RL)
        vr_aer_to = floor(few / 1000);
        vr_atg_i = few - 1000 * vr_aer_to;
        vr_aer_to = vr_aer_to + 1;
    }
    vr_at_flat = (xAsk == 80 || xAsk == 85 || xAsk == 86 || xAsk == 87 || xAsk == 96 || xAsk == 97 || xAsk == 89);
    vr_at_anim = (xAsk == 86 || xAsk == 87);
    vr_at_kind = (xAsk == 84 || xAsk == 85 || xAsk == 87) ? VR_ATT_DAGGER : VR_ATT_BAYONET;
    cvar_set("vr_attach_daggers", "1");
    VR_Test_BeginFlags(VR_AT_Name(), VR_TEST_LOUD);
    vr_pe_saved_kd = cvar_hget(cvarh_vr_knockdown);
    vr_pe_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
    vr_pe_saved_push = cvar_hget(cvarh_vr_melee_push);
    cvar_set("vr_knockdown", "0");
    cvar_set("vr_hit_stagger", "0");
    cvar_set("vr_melee_push", "0");
    cvar_set("vr_embed", "1");
    cvar_set("vr_embed_fire", "1");
    vr_at_mode = cvar_hget(cvarh_vr_holster_mode);
    cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE)); // (holstered: the hand's record itself, not a quick slot's copy)
    if(!vr_at_flat)
    {
        localcmd("vr_mock_hand_to_absolute 1\n");
        cvar_set("vr_attach_probe", "1");
    }
    vr_eh_home = VR_Player().origin;
    vr_et_on = xAsk;
    vr_et_case = 0;
    VR_ET_To(0);
    VR_AT_To(0);
};

// The stuck gun's shot (the trigger pressed: from the prop, the grunt hit).
void(string xWhat) VR_AT_ShotCheck =
{
    float shots = vr_pfire_shots - vr_at_count;
    float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
    VR_Test_Check(shots >= 1 && hurt > 0, sprintf("%s: fired where it is stuck (shots from the prop %g, the grunt hurt %g)", xWhat, shots, hurt));
};

// The HUD while the hand drives the stuck gun (bayonetfix; his flat note 2026-11-27: the ammo count went away): the server's
// readouts are the gun's (the engine's STAT_QVR_PROPHUD from .vr_pfire_hud, the counter, the ammo type, the clip size);
// the client's (vr_flathud_report after the marker: the shell script) show it.
void(string xWhat) VR_AT_HudCheck =
{
    entity p = self;
    float aid = WeaponIdToAmmoId(vr_at_wid, 0);
    float main = floor(p.vr_pfire_hud / 256);
    VR_Test_Check(main == vr_at_wid && p.currentammo == aid && p.ammocounter == VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid) &&
        p.ammocounter > 0 && p.weaponclipsize == VR_ClipSizeOf(vr_at_wid, vr_at_rec) && VRIsHandWeaponless(p, cVR_MainHand),
        sprintf("%s stuck: the HUD shows its ammo (prop weapon %g, ammo type %g, counter %g, clip size %g, its clip %g)", xWhat, main,
            p.currentammo, p.ammocounter, p.weaponclipsize, vr_at_rec.wi_clip));
    bprint(sprintf("%s: hud probe: weapon %g clip %g\n", VR_AT_Name(), vr_at_wid, vr_at_rec.wi_clip));
    localcmd("vr_flathud_report\n");
};

// The bayonet just taken off into the off hand: the client's report of what that hand is drawn holding (the shell script).
void() VR_AT_HeldProbe =
{
    entity c = VR_Carry_Held(self, cVR_OffHand);
    bprint(sprintf("%s: held probe: the off hand carries %s\n", VR_AT_Name(), c != world ? c.classname : "nothing"));
    localcmd("vr_held_report\n");
};

void(float xOn) VR_AT_Trigger =
{
    if(vr_at_flat)
    {
        localcmd(xOn ? "+attack\n" : "-attack\n");
    }
    else
    {
        localcmd(sprintf("vr_mock_button main trigger %g\n", xOn));
    }
};

void() VR_AT_HoldGrunt =
{
    // (bayonet2: the shove the stuck gun's shot gave the grunt, read before it is stilled.)
    if((vr_at_s == 22 || vr_at_s == 23) && vr_et_m != world)
    {
        vr_at_push = max(vr_at_push, vlen([vr_et_m.velocity_x, vr_et_m.velocity_y, 0]));
    }
    VR_PE_HoldStill();
    if(vr_et_m != world && vr_et_m.health > 0 && vr_et_m.health < 1000) // (low: a spawned grunt may stand at 4000, and a hit reads against it)
    {
        vr_et_m.health = VR_AT_HEALTH;
    }
};

// ---- vr_embed_test 79 (VR)
void() VR_AT_Frame =
{
    entity p = self;
    float u = time - vr_at_t0;
    float h = cVR_MainHand;
    if(u > VR_ET_GIVEUP && vr_at_s != 99)
    {
        VR_Test_Check(FALSE, sprintf("timed out: state %g/%g", vr_at_s, vr_et_s));
        VR_AT_To(99);
    }
    VR_AT_HoldGrunt();
    if(vr_at_s == 0)
    {
        setorigin(p, vr_eh_home);
        VRSetHandEmpty(p, cVR_OffHand);
        VRSetHandEmpty(p, cVR_MainHand);
        localcmd("+grabmain\n+graboff\n");
        VR_AT_To(1);
    }
    else if(vr_at_s == 1 && u > 0.1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand))
    {
        VR_AT_Give(WID_SHOTGUN, FALSE);
        VR_AT_Attachment(cVR_OffHand);
        vr_at_count = vr_att_attached;
        vr_at_after = 3;
        VR_AT_To(2);
    }
    // The snap (2), then on to vr_at_after.
    else if(vr_at_s == 2 && u > 0.15 && VR_AT_Snap())
    {
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
            sprintf("brought to the shotgun's mount, the bayonet snaps on (attach %g, after %g nudges)", vr_at_rec.wi_attach, vr_at_n));
        VR_AT_To(vr_at_after);
    }
    else if(vr_at_s == 2 && vr_at_n > VR_AT_SNAP_TRIES)
    {
        VR_Test_Check(FALSE, sprintf("the attachment never snapped on (%.1f units off the mount)", VR_AT_SnapGap(p)));
        VR_AT_To(99);
    }
    else if(vr_at_s == 3 && u > 0.2)
    {
        VR_AT_TipCheck("the shotgun in the hand");
        localcmd("-graboff\nvr_mock_hand_aim off off\n");
        VR_AT_To(4);
    }
    else if(vr_at_s == 4 && u > 0.1)
    {
        localcmd(sprintf("vr_mock_hand_to off %v\n", VR_Attach_HandPoint(p, h, vr_at_kind, 1)));
        VR_AT_To(5);
    }
    else if(vr_at_s == 5 && u > 0.15)
    {
        bprint("attach: the pull begins\n");
        vr_at_count = vr_att_detached;
        localcmd("+graboff\n");
        VR_AT_To(60);
    }
    // bayonet2 (his VR note 2026-11-27: a grip alone pulled it off, against the shotguns' two-handed grips): the grip at the
    // mount alone leaves it on (vr_attach_pull_button); the grip held and B/Y pressed pulls it off, as the head torch comes off.
    else if(vr_at_s == 60 && (vr_att_detached > vr_at_count || u > 0.3))
    {
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && vr_att_detached == vr_at_count,
            sprintf("the empty hand's grip at the mount alone leaves the bayonet on (attach %g)", vr_at_rec.wi_attach));
        localcmd("vr_mock_button off secondary 1\n");
        VR_AT_To(6);
    }
    else if(vr_at_s == 6 && (vr_att_detached > vr_at_count || u > 0.5))
    {
        localcmd("vr_mock_button off secondary 0\n");
        entity c = VR_Carry_Held(p, cVR_OffHand);
        VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p),
            sprintf("gripping at the mount, its B/Y pulls it off into that hand (attach %g, carried %s, weapon %g)", vr_at_rec.wi_attach,
                c != world ? c.classname : "nothing", VRGetEntWeapon(p, cVR_OffHand)));
        VR_AT_To(7);
    }
    else if(vr_at_s == 7 && u > 0.3)
    {
        bprint("attach: the pull ends\n");
        VR_AT_HeldProbe();
        VR_Test_Check(vr_at_rec.wi_attach == 0, "held at the mount just after the pull, it doesn't snap straight back on");
        localcmd("vr_mock_hand_to off by 0 0 -16\n"); // (taken away from the mount first: then it may go on again)
        VR_AT_To(70);
    }
    else if(vr_at_s == 70 && u > 0.3)
    {
        vr_at_count = vr_att_attached;
        vr_at_after = 8;
        VR_AT_To(2); // (on again)
    }
    // Holstered and drawn; dropped from the holster.
    else if(vr_at_s == 8 && u > 0.1)
    {
        float hs = QVR_HS_RIGHT_HIP_HOLSTER;
        setHolsterWeapon(hs, WID_FIST); // (empty: the map's start may have put a gun there)
        setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
        setHolsterWeaponFlags(hs, 0);
        VRSetEntHolsterWeaponInst(p, hs, world);
        VRLetGoAtHolster(p, h, hs, WID_SHOTGUN, 0, TRUE);
        entity hr = VRGetEntHolsterWeaponInst(p, hs);
        VR_Test_Check(getHolsterWeapon(hs) == WID_SHOTGUN && hr == vr_at_rec && hr.wi_attach == vr_at_kind,
            sprintf("holstered: the same record, the bayonet on it (attach %g)", hr != world ? hr.wi_attach : -1));
        VRDrawHolsterWeapon(p, h, hs);
        entity dr = VRGetEntWeaponInst(p, h);
        VR_Test_Check(VRGetEntWeapon(p, h) == WID_SHOTGUN && dr == vr_at_rec && dr.wi_attach == vr_at_kind,
            sprintf("drawn again: the bayonet on it (attach %g)", dr != world ? dr.wi_attach : -1));
        VRLetGoAtHolster(p, h, hs, WID_SHOTGUN, 0, TRUE);
        VR_FlatHolster_Drop(hs);
        vr_at_w = VR_AT_Lying(vr_at_rec);
        VR_Test_Check(vr_at_w != world && vr_at_rec.wi_attach == vr_at_kind, sprintf("dropped: lying with its record, the bayonet on it (%s)",
            vr_at_w != world ? "lying" : "not found"));
        localcmd("-grabmain\n");
        VR_AT_To(9);
    }
    else if(vr_at_s == 9 && u > 1)
    {
        vr_at_n = 0;
        VR_AT_To(10);
    }
    else if(vr_at_s == 10)
    {
        // The open hand onto it first, following it a few frames (it lands short of a point by the floor at first: the
        // mock's note), then the grip pressed there: a press, not a closed hand brought to it.
        vr_at_n = vr_at_n + 1;
        if(vr_at_n % 3 == 1)
        {
            // (daggerattach: a gun with a dagger on lies on its side, propped by the guard, its palm point off the mock's
            // reach: the hand onto the middle of the top of its box instead)
            if(vr_at_kind == VR_ATT_DAGGER && vr_at_w != world)
            {
                if(vr_at_n == 1) // (it rolled further off: the player stepped up to it, the mock's arm being short)
                {
                    setorigin(p, [vr_at_w.origin_x, vr_at_w.origin_y - 30, p.origin_z]);
                }
                vector top = (vr_at_w.absmin + vr_at_w.absmax) * 0.5;
                top_z = vr_at_w.absmax_z + 1;
                localcmd(sprintf("vr_mock_hand_to main %v\n", top));
            }
            else
            {
                localcmd("vr_mock_hand_to main weaponpalm 0.5\n");
            }
        }
        if(vr_at_n >= 12)
        {
            // (the gun against the hand stood in for: the mock's fist stays a few units over a gun lying on the floor, out
            // of its grip's reach without a bayonet too; vr_pickup_test 17's aid, physics.cpp weaponAgainstHand)
            localcmd("vr_test_handcontact 1 1\n+grabmain\n");
            VR_AT_To(11);
        }
    }
    else if(vr_at_s == 11 && VRGetEntWeaponInst(p, h) != vr_at_rec && u <= 1)
    {
        vr_at_n = vr_at_n + 1; // (waiting for the press's take)
    }
    else if(vr_at_s == 11)
    {
        if(vr_at_w != world && VRGetEntWeaponInst(p, h) != vr_at_rec)
        {
            dprint(sprintf("attach: pick-up missed: gun at %v angles %v box %v %v, hand %v (%.1f off)\n", vr_at_w.origin, vr_at_w.angles,
                vr_at_w.absmin, vr_at_w.absmax, VRGetEntHandPos(p, h), vlen(VRGetEntHandPos(p, h) - vr_at_w.origin)));
        }
        VR_Test_Check(VRGetEntWeaponInst(p, h) == vr_at_rec && vr_at_rec.wi_attach == vr_at_kind,
            sprintf("picked up by the hand: the same record, the bayonet on it (weapon %g)", VRGetEntWeapon(p, h)));
        localcmd("vr_test_handcontact 1 0\n");
        // Thrown at a grunt, point first: stuck by the bayonet's point. (From 160 units back: at home the grunt stands on the
        // hall's first mantle block, 32 high from y 352, and the gun's stock struck its face first: attach4.)
        setorigin(p, vr_eh_home - '0 160 0');
        vr_et_m = VR_ET_Grunt(80);
        makevectors('0 1 0' * p.v_viewangle_y);
        vector go = normalize(VR_ET_Chest(vr_et_m) - (p.origin + '0 0 16'));
        VRSetHandEmpty(p, h);
        vr_at_w = CreateThrownWeapon(p, WID_SHOTGUN, 0, vr_at_rec, p.origin + '0 0 16' + go * 24, vectoangles(go), go * 900, '0 0 0',
            FALSE, TRUE, WeaponIdToThrowDamage(WID_SHOTGUN));
        VR_AT_To(12);
    }
    else if(vr_at_s == 12 && (vr_at_w == world || vr_at_w.vr_stick_kind != 0 || u > 1.5))
    {
        float thrownStuck = vr_at_w != world && VR_AxeStick_IsStuck(vr_at_w) && vr_at_w.vr_stick_embed == AXESTICK_POINT &&
            vr_at_w.weaponinst == vr_at_rec && vr_at_rec.wi_attach == vr_at_kind;
        string thrownWhat = sprintf("thrown point first: stuck by the bayonet's point, the bayonet on it (stick %g, embed %g)",
            vr_at_w != world ? vr_at_w.vr_stick_kind : -1, vr_at_w != world ? vr_at_w.vr_stick_embed : -1);
        VR_Test_Check(thrownStuck, thrownWhat); // (its Box3D body has the bayonet's hull: vr_box3d_mesh.cpp attachmentHull)
        if(vr_at_w != world)
        {
            remove(vr_at_w);
        }
        if(vr_et_m != world)
        {
            remove(vr_et_m);
            vr_et_m = world;
        }
        vr_at_wid = WID_SHOTGUN;
        localcmd("-graboff\n"); // (the stabs one-handed: the off hand resting by the gun takes no two-handed grip on it)
        VR_ET_To(0);
        VR_AT_To(20);
    }
    // Stabbed in a grunt (the shotgun, then the super shotgun): stuck, then fired where it is.
    else if(vr_at_s == 20)
    {
        if(vr_et_s == 2 && VRGetEntWeapon(p, h) == vr_at_wid && VRGetEntWeaponInst(p, h).wi_attach == 0)
        {
            VR_AT_Give(vr_at_wid, TRUE); // (VR_EH_Blow's gun: its bayonet on before the aim lays its line)
            vr_et_m.health = VR_AT_HEALTH;
            vr_at_health = VR_AT_HEALTH;
        }
        if(VR_EH_Blow(vr_at_wid, 5, 0, FALSE, time - vr_et_t0))
        {
            vr_at_w = VR_EH_Blade();
            string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
            float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
            VR_Test_Check(vr_at_w != world && hurt > 0 && vr_at_w.vr_stick_embed == AXESTICK_POINT,
                sprintf("%s stabbed with its bayonet: the grunt hurt (%g) and the gun stuck by its point (embed %g)", what, hurt,
                    vr_at_w != world ? vr_at_w.vr_stick_embed : -1));
            VR_Test_Check(vr_at_w != world && vr_at_w.weaponinst.wi_attach == vr_at_kind && VR_PropFire_Held(p, h) == vr_at_w,
                sprintf("%s stuck: the bayonet on it, its hand drives it", what));
            if(vr_at_w == world)
            {
                VR_AT_To(29);
            }
            else
            {
                VR_AT_To(21);
            }
        }
    }
    else if(vr_at_s == 21 && u > 0.2)
    {
        VR_AT_HudCheck(vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun");
        vr_at_count = vr_pfire_shots;
        vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
        vr_at_push = 0;
        VRSetAttackFinished(h, 0);
        VR_AT_Trigger(TRUE);
        VR_AT_To(22);
    }
    else if(vr_at_s == 22 && (vr_pfire_shots != vr_at_count || u > 0.5))
    {
        VR_AT_Trigger(FALSE);
        VR_AT_To(23);
    }
    else if(vr_at_s == 23 && u > 0.1)
    {
        string sw = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
        VR_AT_ShotCheck(sw);
        // bayonet2 (his VR note 2026-11-27: a gun stuck by its bayonet and fired almost always lost the grip): its shot barely
        // shoves the grunt it is in (read before the test's hold stills it; Weapon Hits' full push, 144 u/s for the shotgun's
        // 24 and 336 for the super shotgun's 56, took the body out of the arm's reach: vr_embed_fire_push), and the hand on
        // it is given the firing margin (vr_embed_fire_letgo for vr_embed_fire_hold_time: the shot's flinch carries it).
        VR_Test_Check(vr_at_push <= VR_AT_SHOT_PUSH, sprintf("%s stuck: its shot barely shoves the grunt it is in (%.0f u/s, at most %g)",
            sw, vr_at_push, VR_AT_SHOT_PUSH));
        float margin = vr_at_w != world ? VR_Embed_FireMargin(vr_at_w) : -1;
        VR_Test_Check(margin == max(0, cvar_hget(cvarh_vr_embed_fire_letgo)) && VR_PropFire_Held(p, h) == vr_at_w,
            sprintf("%s stuck and fired: its hand still on it, with %g cm more to let go", sw, margin));
        localcmd("+graboff\n"); // (the off hand's grip again: it holds the round it brings)
        VR_AT_To((vr_at_w != world && VR_Reload_Immersive()) ? 24 : 29);
    }
    // Reloaded where it is stuck (attach4), its hand still on it: the super shotgun broken open by its B (the hand's frame
    // on the stuck gun: vr_reload.qc VR_Reload_SsgFrameWhere), then the off hand takes a round from the pouch and brings
    // it to the stuck gun's load point (the lying guns' path): it goes in, and the gun stays stuck.
    else if(vr_at_s == 24 && u > 0.1)
    {
        if(vr_at_wid == WID_SUPER_SHOTGUN && !(vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN))
        {
            localcmd("vr_mock_button main secondary 1\n");
            VR_AT_To(25);
        }
        else
        {
            VR_AT_To(26);
        }
    }
    else if(vr_at_s == 25 && ((vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN) || u > 0.5))
    {
        localcmd("vr_mock_button main secondary 0\n");
        VR_Test_Check(vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN, sprintf("the super shotgun stuck: broken open where it is by "
            "its B (flags %g, still stuck %g)", vr_at_w.weaponflags, VR_AxeStick_IsStuck(vr_at_w)));
        VR_AT_To(26);
    }
    else if(vr_at_s == 26 && u > 0.4)
    {
        vr_at_count = vr_at_w.weaponinst.wi_clip;
        if(VR_Carry_Held(p, cVR_OffHand) == world)
        {
            VR_Reload_Take(cVR_OffHand);
        }
        vr_at_n = 0;
        VR_AT_To(27);
    }
    else if(vr_at_s == 27 && vr_at_w.weaponinst.wi_clip == vr_at_count && u < 1.5)
    {
        // The off hand brought (every third frame, the mock's move from the hand's place) so its round's load end is at the
        // stuck gun's load point as it lies.
        vr_at_n = vr_at_n + 1;
        entity rd = VR_Carry_Held(p, cVR_OffHand);
        float ssgOpen = vr_at_wid == WID_SUPER_SHOTGUN && (vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN);
        if(vr_at_n % 3 == 1 && rd != world && loadportof(vr_at_w, ssgOpen ? cvar_hget(cvarh_vr_reload_ssg_open_angle) : 0))
        {
            vector to = vr_at_w.loadportpos + (VRGetEntHandPos(p, cVR_OffHand) - VR_Reload_RoundRef(rd));
            localcmd(sprintf("vr_mock_hand_to off %g %g %g\n", to_x, to_y, to_z));
        }
    }
    else if(vr_at_s == 27)
    {
        string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
        VR_Test_Check(vr_at_w.weaponinst.wi_clip > vr_at_count && VR_AxeStick_IsStuck(vr_at_w) && VR_PropFire_Held(p, h) == vr_at_w,
            sprintf("%s stuck: the off hand's round goes in where it is (clip %g -> %g), still stuck %g, its hand on it %g", what,
                vr_at_count, vr_at_w.weaponinst.wi_clip, VR_AxeStick_IsStuck(vr_at_w), VR_PropFire_Held(p, h) == vr_at_w));
        if(VR_Carry_Held(p, cVR_OffHand) != world && VR_Reload_IsRound(VR_Carry_Held(p, cVR_OffHand)))
        {
            VR_Reload_Refund(p, VR_Carry_Held(p, cVR_OffHand), cVR_OffHand); // (a pair's other shell)
        }
        localcmd("vr_mock_hand off -0.15 1.2 -0.45 70 0 0\n");
        VR_AT_To(29);
    }
    else if(vr_at_s == 29)
    {
        VR_EH_NextCase(); // (lets go of it, the hand emptied, the grunt cleared)
        if(vr_at_wid == WID_SHOTGUN)
        {
            vr_at_wid = WID_SUPER_SHOTGUN;
            localcmd("-graboff\n");
            VR_ET_To(0);
            VR_AT_To(20);
        }
        else
        {
            VR_AT_To(30);
        }
    }
    // The shotgun with its bayonet fired in the hand.
    else if(vr_at_s == 30 && u > 0.2)
    {
        setorigin(p, vr_eh_home);
        localcmd("+grabmain\nvr_mock_hand_aim main off\n");
        VR_AT_To(31);
    }
    else if(vr_at_s == 31 && u > 0.1 && VR_HandGrabUtil_IsHandGrabbing(p, h))
    {
        VR_AT_Give(WID_SHOTGUN, TRUE);
        vr_at_shells = p.ammo_shells + VRGetEntWeaponClip(p, h);
        VR_AT_Trigger(TRUE);
        VR_AT_To(32);
    }
    else if(vr_at_s == 32 && u > 0.1)
    {
        VR_AT_Trigger(FALSE);
        float left = p.ammo_shells + VRGetEntWeaponClip(p, h);
        VR_Test_Check(left == vr_at_shells - 1 && vr_at_rec.wi_attach == vr_at_kind,
            sprintf("the shotgun with its bayonet fires in the hand (%g shell spent)", vr_at_shells - left));
        VR_AT_To(99);
    }
    else if(vr_at_s == 99)
    {
        VR_AT_Finish();
    }
};

// ---- vr_embed_test 80 (flat-screen)
void() VR_AT_FlatFrame =
{
    entity p = self;
    float u = time - vr_at_t0;
    float h = cVR_MainHand;
    entity w = VR_EH_Blade();
    if(u > VR_ET_GIVEUP && vr_at_s != 99)
    {
        VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_at_s));
        VR_AT_To(99);
    }
    VR_AT_HoldGrunt();
    if(vr_at_s == 0)
    {
        setorigin(p, vr_eh_home - '0 40 0');
        p.velocity = '0 0 0';
        VRSetHandEmpty(p, cVR_OffHand);
        VRSetHandEmpty(p, h);
        VR_AT_Give(WID_SHOTGUN, FALSE);
        VR_AT_Attachment(cVR_OffHand);
        vr_at_count = vr_att_attached;
        if(vr_at_kind == VR_ATT_DAGGER)
        {
            cvar_set("vr_attach_daggers", "0"); // (Daggers as Bayonets off first: J puts nothing on)
        }
        localcmd("impulse 52\n"); // (J: vr_flatplay.cpp sends the same impulse; weapons.qc runs VR_Attach_Key)
        VR_AT_To(vr_at_kind == VR_ATT_DAGGER ? 40 : 1);
    }
    else if(vr_at_s == 40 && u > 0.1)
    {
        VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
            "Daggers as Bayonets off: J leaves the dagger in the off hand, the shotgun as it was");
        cvar_set("vr_attach_daggers", "1");
        localcmd("impulse 52\n");
        VR_AT_To(1);
    }
    else if(vr_at_s == 1 && u > 0.1)
    {
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
            vr_at_kind == VR_ATT_DAGGER ? "J: the dagger in the off hand goes on the shotgun as its bayonet (its hand empty)" :
                "J: the bayonet in the off hand goes on the shotgun");
        localcmd("impulse 52\n");
        VR_AT_To(2);
    }
    else if(vr_at_s == 2 && u > 0.1)
    {
        VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), "J again: taken off into the empty off hand");
        VR_AT_To(5);
    }
    else if(vr_at_s == 5 && u > 0.3)
    {
        VR_AT_HeldProbe(); // (eased into the hand by now: drawn there, blade up, on the screen)
        VR_AT_To(6);
    }
    else if(vr_at_s == 6 && u > 0.1)
    {
        localcmd("impulse 52\n");
        VR_AT_To(3);
    }
    else if(vr_at_s == 3 && u > 0.1)
    {
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind, "J: on again");
        vr_at_wid = WID_SHOTGUN;
        VR_AT_To(10);
    }
    // Stuck by V's thrust (the shotgun, then the super shotgun), fired there, reloaded there.
    else if(vr_at_s == 10 && u > 0.2)
    {
        if(vr_at_wid == WID_SUPER_SHOTGUN)
        {
            VRSetHandEmpty(p, cVR_OffHand);
            VR_AT_Give(WID_SUPER_SHOTGUN, TRUE);
        }
        VR_PE_Grunt(42);
        vr_et_m.health = VR_AT_HEALTH;
        vr_at_health = VR_AT_HEALTH;
        VR_AT_To(11);
    }
    else if(vr_at_s == 11 && u > 0.6)
    {
        vr_at_health = vr_et_m != world ? vr_et_m.health : 0; // (now: the spawned grunt's own setup may have changed it since)
        localcmd("vr_flat_punch v\n");
        VR_AT_To(12);
    }
    else if(vr_at_s == 12 && (w != world || u > 0.9))
    {
        string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
        float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
        VR_Test_Check(w != world && hurt > 0 && VR_PropFire_Held(p, h) == w, sprintf("V: %s's bayonet thrust in: hurt %g, stuck, the hand drives it", what, hurt));
        vr_at_w = w;
        VR_AT_To(w != world ? 13 : 29);
    }
    else if(vr_at_s == 13 && u > 0.2)
    {
        VR_AT_HudCheck(vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun");
        vr_at_count = vr_pfire_shots;
        vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
        vr_at_shells = vr_at_rec.wi_clip;
        VRSetAttackFinished(h, 0);
        VR_AT_Trigger(TRUE);
        VR_AT_To(14);
    }
    else if(vr_at_s == 14 && (vr_pfire_shots != vr_at_count || u > 0.5))
    {
        VR_AT_Trigger(FALSE);
        VR_AT_To(15);
    }
    else if(vr_at_s == 15 && u > 0.1)
    {
        string what2 = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
        VR_AT_ShotCheck(what2);
        VR_Test_Check(w == vr_at_w && w != world, sprintf("%s: still stuck after its shot (no pull)", what2));
        if(vr_at_wid == WID_SUPER_SHOTGUN && w != world)
        {
            // (the other barrel: fired empty, it breaks open where it is)
            vr_at_count = vr_pfire_shots;
            VRSetAttackFinished(h, 0);
            VR_AT_Trigger(TRUE);
            VR_AT_To(16);
        }
        else
        {
            VR_AT_To(18);
        }
    }
    else if(vr_at_s == 16 && (vr_pfire_shots != vr_at_count || u > 0.5))
    {
        VR_AT_Trigger(FALSE);
        VR_AT_To(17);
    }
    else if(vr_at_s == 17 && ((w != world && (w.weaponflags & QVR_WPNFLAG_SSG_OPEN)) || u > 1.5))
    {
        VR_Test_Check(w != world && (w.weaponflags & QVR_WPNFLAG_SSG_OPEN) && vr_at_rec.wi_clip == 0,
            sprintf("the super shotgun fired empty while stuck breaks open there (clip %g)", vr_at_rec.wi_clip));
        VR_AT_To(18);
    }
    else if(vr_at_s == 18 && u > 0.1)
    {
        vr_at_shells = vr_at_rec.wi_clip;
        localcmd("impulse 55\n");
        VR_AT_To(19);
    }
    else if(vr_at_s == 19 && ((vr_at_rec.wi_clip > vr_at_shells && !(p.vr_flatrl & 2)) || u > 3))
    {
        string what3 = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
        VR_Test_Check(vr_at_rec.wi_clip > vr_at_shells && w == vr_at_w && w != world,
            sprintf("R: %s reloaded where it is stuck (clip %g -> %g), still stuck", what3, vr_at_shells, vr_at_rec.wi_clip));
        if(vr_at_wid == WID_SUPER_SHOTGUN)
        {
            VR_Test_Check(w != world && !(w.weaponflags & QVR_WPNFLAG_SSG_OPEN), "and shut again");
        }
        VR_AT_To(28);
    }
    else if(vr_at_s == 28 && u > 0.3)
    {
        VR_Test_Check(w == vr_at_w && w != world && VR_PropFire_Held(p, h) == w, "and still stuck, the hand on it, after the reload");
        VR_AT_To(29);
    }
    else if(vr_at_s == 29)
    {
        if(w != world)
        {
            VR_Embed_DropHands(w, "test");
            remove(w);
        }
        if(vr_et_m != world)
        {
            remove(vr_et_m);
            vr_et_m = world;
        }
        if(vr_at_wid == WID_SHOTGUN)
        {
            vr_at_wid = WID_SUPER_SHOTGUN;
            VR_AT_To(10);
        }
        else
        {
            VR_AT_To(99);
        }
    }
    else if(vr_at_s == 99)
    {
        VR_AT_Finish();
    }
};

// ---- vr_embed_test 86 / 87 (flatattachanim, flat-screen): J's hand trip (the engine's vr_flatattach.cpp): the off hand,
// holding the bayonet (86) or the dagger (87), goes to the shotgun's mount and the impulse goes as it gets there (not before:
// halfway, nothing on yet), the hand at the mount then; J again, the empty hand goes there and takes it off into the hand;
// a shot mid-reach cancels the trip (nothing put on, the attachment still in the hand), and J after it puts it on.
// Ends `attachanim: N passed, M failed` / `attachanimdagger: ...`.
float vr_at_press;   // J's press (time)
float vr_at_gap0;    // the off hand's gap to the mount before the trip

// The off hand's gap to the main hand's gun's mount (the server's).
float(entity p) VR_AT_MountGap =
{
    return vlen(VRGetEntHandPos(p, cVR_OffHand) - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 1));
};

void(float xNext) VR_AT_PressJ =
{
    localcmd("vr_mock_key j down\n");
    vr_at_press = time;
    vr_at_gap0 = VR_AT_MountGap(self);
    VR_AT_To(xNext);
};

// The impulse's arrival after J (`xWhat`): after the reach time, the hand at the gun.
void(string xWhat) VR_AT_ArrivalCheck =
{
    float reach = cvar_hget(cvarh_vr_flat_attach_reach_time);
    float delay = time - vr_at_press;
    float gap = VR_AT_MountGap(self);
    VR_Test_Check(delay >= reach - 0.02 && delay <= reach + 0.1 && gap < vr_at_gap0 && gap < 24,
        sprintf("%s %.3f s after J (reach time %.2f), the off hand %.1f units from the mount (%.1f before)", xWhat, delay, reach, gap,
            vr_at_gap0));
};

void() VR_AT_AnimFrame =
{
    entity p = self;
    float u = time - vr_at_t0;
    float reach = cvar_hget(cvarh_vr_flat_attach_reach_time);
    float trip = reach + cvar_hget(cvarh_vr_flat_attach_slide_time) + cvar_hget(cvarh_vr_flat_attach_return_time);
    if(u > VR_ET_GIVEUP && vr_at_s != 99)
    {
        VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_at_s));
        VR_AT_To(99);
    }
    if(vr_at_s == 0)
    {
        setorigin(p, vr_eh_home - '0 40 0');
        p.velocity = '0 0 0';
        VRSetHandEmpty(p, cVR_OffHand);
        VRSetHandEmpty(p, cVR_MainHand);
        VR_AT_Give(WID_SHOTGUN, FALSE);
        VR_AT_Attachment(cVR_OffHand);
        cvar_set("vr_flat_attach_debug", "1");
        VR_AT_To(1);
    }
    else if(vr_at_s == 1 && u > 0.3) // (drawn in the hand by now: the trip measures it there)
    {
        vr_at_count = vr_att_attached;
        VR_AT_PressJ(2);
    }
    else if(vr_at_s == 2 && u > reach * 0.5)
    {
        VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
            "J: halfway to the gun, nothing on yet (the impulse held while the hand reaches)");
        localcmd("vr_mock_key j up\n");
        VR_AT_To(3);
    }
    else if(vr_at_s == 3 && (vr_att_attached > vr_at_count || u > reach + 1))
    {
        VR_AT_ArrivalCheck(vr_at_kind == VR_ATT_DAGGER ? "J: the dagger goes on" : "J: the bayonet goes on");
        VR_AT_To(4);
    }
    else if(vr_at_s == 4 && u > trip + 0.15)
    {
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p), "the trip over: on the gun, the off hand empty");
        vr_at_count = vr_att_detached;
        VR_AT_PressJ(5);
    }
    else if(vr_at_s == 5 && u > reach * 0.5)
    {
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && vr_att_detached == vr_at_count, "J again: halfway to the mount, still on");
        localcmd("vr_mock_key j up\n");
        VR_AT_To(6);
    }
    else if(vr_at_s == 6 && (vr_att_detached > vr_at_count || u > reach + 1))
    {
        VR_AT_ArrivalCheck("J again: taken off");
        VR_AT_To(7);
    }
    else if(vr_at_s == 7 && u > trip + 0.15)
    {
        VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), "the trip over: in the off hand, the gun bare (not snapped back on)");
        vr_at_count = vr_att_attached;
        VR_AT_PressJ(8);
    }
    else if(vr_at_s == 8 && u > reach * 0.4)
    {
        localcmd("vr_mock_key j up\n+attack\n");
        VR_AT_To(9);
    }
    else if(vr_at_s == 9 && u > 0.05)
    {
        localcmd("-attack\n");
        VR_AT_To(10);
    }
    else if(vr_at_s == 10 && u > trip + 0.2)
    {
        VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
            "a shot mid-reach cancels: nothing put on, the attachment still in the off hand");
        VRSetAttackFinished(cVR_MainHand, 0);
        VR_AT_PressJ(11);
    }
    else if(vr_at_s == 11 && u > 0.05)
    {
        localcmd("vr_mock_key j up\n");
        VR_AT_To(12);
    }
    else if(vr_at_s == 12 && (vr_att_attached > vr_at_count || u > reach + 1))
    {
        // (as it arrives, not snapped on by the hand's way there: the reach comes at it from ahead of the gun)
        VR_AT_ArrivalCheck("J after the cancel: on");
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p), "J after the cancel: on the gun, the off hand empty");
        VR_AT_To(13);
    }
    else if(vr_at_s == 13 && u > trip + 0.15)
    {
        localcmd("vr_flatattach_report\n");
        cvar_set("vr_flat_attach_debug", "0");
        VR_AT_To(99);
    }
    else if(vr_at_s == 99)
    {
        VR_AT_Finish();
    }
};

// ---- vr_embed_test 81 / 82 (persistence)
void() VR_AT_PersistSet =
{
    entity p = VR_Player(); // (StartFrame runs the tests: self is whatever ran last, after a level change not the player)
    entity oldself = self;
    self = p;
    VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 0);
    if(VRGetEntWeaponInst(p, cVR_MainHand) == world)
    {
        VRSetEntWeaponInst(p, cVR_MainHand, WeaponInst_New(0));
    }
    VRGetEntWeaponInst(p, cVR_MainHand).wi_attach = VR_ATT_BAYONET;
    p.items = p.items | IT_SHOTGUN | IT_SUPER_SHOTGUN;
    p.ammo_shells = max(p.ammo_shells, 20);
    float hs = QVR_HS_LEFT_HIP_HOLSTER;
    setHolsterWeapon(hs, WID_SUPER_SHOTGUN);
    setHolsterWeaponModel(hs, WeaponIdToModel(WID_SUPER_SHOTGUN, 0));
    setHolsterWeaponFlags(hs, 0);
    entity r = WeaponInst_New(0);
    r.wi_attach = VR_ATT_BAYONET;
    VRSetEntHolsterWeaponInst(p, hs, r);
    // daggerattach: a shotgun with a dagger on it (its own record kept on the gun's) in the off hand.
    cvar_set("vr_attach_daggers", "1");
    VRGiveEntWeapon(p, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
    entity dg = VRGetEntWeaponInst(p, cVR_OffHand);
    VRGiveEntWeapon(p, cVR_OffHand, WID_SHOTGUN, 0, 0);
    VRGetEntWeaponInst(p, cVR_OffHand).wi_attach = VR_ATT_DAGGER;
    VRGetEntWeaponInst(p, cVR_OffHand).wi_attach_inst = dg;
    W_SetCurrentAmmoFor(cVR_MainHand);
    W_SetCurrentAmmoFor(cVR_OffHand);
    bprint(sprintf("attachpersist: set (the dagger #%g)\n", dg.wi_uid));
    self = oldself;
};

void() VR_AT_PersistCheck =
{
    entity p = VR_Player();
    entity oldself = self;
    self = p; // (getHolsterWeapon reads self)
    VR_Test_BeginFlags("attachpersist", VR_TEST_LOUD);
    entity m = VRGetEntWeaponInst(p, cVR_MainHand);
    VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SHOTGUN && m != world && m.wi_attach == VR_ATT_BAYONET,
        sprintf("the shotgun in the hand still has its bayonet (weapon %g, attach %g)", VRGetEntWeapon(p, cVR_MainHand), m != world ? m.wi_attach : -1));
    float hs = QVR_HS_LEFT_HIP_HOLSTER;
    entity r = VRGetEntHolsterWeaponInst(p, hs);
    VR_Test_Check(getHolsterWeapon(hs) == WID_SUPER_SHOTGUN && r != world && r.wi_attach == VR_ATT_BAYONET,
        sprintf("the super shotgun in the left hip holster still has its bayonet (weapon %g, attach %g)", getHolsterWeapon(hs), r != world ? r.wi_attach : -1));
    // daggerattach: the off hand's shotgun still has its dagger; the Attach key with the main hand empty takes it off into
    // it: the dagger in the hand (a save keeps its record: the same id; a level change makes it a fresh one).
    entity o = VRGetEntWeaponInst(p, cVR_OffHand);
    float dgid = (o != world && o.wi_attach_inst != world) ? o.wi_attach_inst.wi_uid : 0;
    VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_SHOTGUN && o != world && o.wi_attach == VR_ATT_DAGGER,
        sprintf("the shotgun in the off hand still has its dagger (weapon %g, attach %g, the dagger's record #%g)",
            VRGetEntWeapon(p, cVR_OffHand), o != world ? o.wi_attach : -1, dgid));
    VRSetHandEmpty(p, cVR_MainHand);
    VR_Attach_Key(p);
    entity d = VRGetEntWeaponInst(p, cVR_MainHand);
    VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand)) == VR_SWORDKIND_DAGGER &&
        d != world && (!dgid || d.wi_uid == dgid) && o.wi_attach == 0 && o.wi_attach_inst == world,
        sprintf("the Attach key takes it off into the empty main hand: the dagger (weapon %g, record #%g, was #%g)",
            VRGetEntWeapon(p, cVR_MainHand), d != world ? d.wi_uid : -1, dgid));
    VR_Test_Verdict();
    self = oldself;
};

// ---- vr_embed_test 98 / 99 (embedbay; his 2026-11-29 quicksave: a nailgun whose dagger bayonet was not drawn, its blows a
// gun's: its record was a toolgun dagger's spawner, the edict of an armed grunt's stowed gun's record freed by the sweep).
// 98: nailguns with daggers on them in the main hand, the off hand (moved there: dual), the left hip holster and lying
// (dropped); a record kept only as an armed grunt's stowed gun's (.vr_ag_main_inst on a stand-in); a nailgun in the right hip
// holster whose record is no record (a stand-in entity with its fields, as in the quicksave). Prints `attachrec: set`. After
// frames end (the sweep) and a save and its load, 99: each the same record (its id), its dagger and the dagger's record; the
// stowed record kept; the broken one made a record at the load, its magazine, dagger and dagger's record on it; the Attach key
// takes the main hand's dagger off into the empty off hand (that dagger's id). Ends `attachrec: N passed, M failed`.
// The guns' record ids (slots 0 the main hand, 1 the off hand, 2 the holster, 3 lying, 4 stowed) and their daggers'
// (4: the broken one's dagger): plain globals, which a save keeps (an array's elements past the first it may not).
float vr_arec_u0, vr_arec_u1, vr_arec_u2, vr_arec_u3, vr_arec_u4;
float vr_arec_d0, vr_arec_d1, vr_arec_d2, vr_arec_d3, vr_arec_d4;
float(float i) VR_AREC_Uid = { return i == 0 ? vr_arec_u0 : i == 1 ? vr_arec_u1 : i == 2 ? vr_arec_u2 : i == 3 ? vr_arec_u3 : vr_arec_u4; };
float(float i) VR_AREC_Dg = { return i == 0 ? vr_arec_d0 : i == 1 ? vr_arec_d1 : i == 2 ? vr_arec_d2 : i == 3 ? vr_arec_d3 : vr_arec_d4; };
void(float i, float u, float d) VR_AREC_Note =
{
    if(i == 0) { vr_arec_u0 = u; vr_arec_d0 = d; }
    else if(i == 1) { vr_arec_u1 = u; vr_arec_d1 = d; }
    else if(i == 2) { vr_arec_u2 = u; vr_arec_d2 = d; }
    else if(i == 3) { vr_arec_u3 = u; vr_arec_d3 = d; }
    else { vr_arec_u4 = u; vr_arec_d4 = d; }
};
entity vr_arec_lying;  // the lying nailgun
entity vr_arec_stow;   // the armed grunt's stand-in (its stowed gun's record)
entity vr_arec_bad;    // the broken record's stand-in

// A nailgun with a dagger on it in `xHand` of `p`: its record (its ids noted in slot `xSlot`).
entity(entity p, float xHand, float xSlot) VR_AREC_DaggerGun =
{
    VRGiveEntWeapon(p, xHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
    entity dg = VRGetEntWeaponInst(p, xHand);
    VRGiveEntWeapon(p, xHand, WID_NAILGUN, 0, 24);
    entity r = VRGetEntWeaponInst(p, xHand);
    r.wi_attach = VR_ATT_DAGGER;
    r.wi_attach_inst = dg;
    VR_AREC_Note(xSlot, r.wi_uid, dg.wi_uid);
    return r;
};

void() VR_AREC_Set =
{
    entity p = VR_Player();
    entity oldself = self;
    self = p;
    cvar_set("vr_attach_daggers", "1");
    p.items = p.items | IT_NAILGUN;
    p.ammo_nails = max(p.ammo_nails, 100);
    // (the off hand's: made in the main hand, moved to the off hand as a hand swap moves it; then the main hand's)
    VR_AREC_DaggerGun(p, cVR_MainHand, 1);
    VRMoveEntWeaponInst(p, cVR_MainHand, cVR_OffHand);
    p.weapon2 = WID_NAILGUN;
    p.weaponflags2 = 0;
    VR_AREC_DaggerGun(p, cVR_MainHand, 0);
    // (the left hip holster's: made in the main hand, holstered as the hand's record itself)
    entity keep = VRGetEntWeaponInst(p, cVR_MainHand);
    VRSetEntWeaponInst(p, cVR_MainHand, world);
    entity h = VR_AREC_DaggerGun(p, cVR_MainHand, 2);
    float hs = QVR_HS_LEFT_HIP_HOLSTER;
    setHolsterWeapon(hs, WID_NAILGUN);
    setHolsterWeaponModel(hs, WeaponIdToModel(WID_NAILGUN, 0));
    setHolsterWeaponFlags(hs, 0);
    VRSetEntHolsterWeaponInst(p, hs, h);
    // (the lying one: dropped in front)
    VRSetEntWeaponInst(p, cVR_MainHand, world);
    entity l = VR_AREC_DaggerGun(p, cVR_MainHand, 3);
    makevectors(p.angles);
    vr_arec_lying = CreateThrownWeapon(p, WID_NAILGUN, 0, l, p.origin + v_forward * 64 + '0 0 8', '0 0 0', '0 0 0', '0 0 0',
        FALSE, FALSE, 0);
    VRSetEntWeaponInst(p, cVR_MainHand, keep);
    // (an armed grunt's stowed gun: its record held only by .vr_ag_main_inst)
    vr_arec_stow = spawn();
    vr_arec_stow.classname = "vr_test_stow";
    vr_arec_stow.vr_ag_main_inst = WeaponInst_New(24);
    // (the quicksave's: the right hip holster's nailgun's record a dagger spawner with the record's fields)
    VRGiveEntWeapon(p, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
    entity bd = VRGetEntWeaponInst(p, cVR_OffHand);
    vr_arec_bad = spawn();
    vr_arec_bad.classname = "weapon_dagger";
    vr_arec_bad.wi_clip = 23;
    vr_arec_bad.wi_attach = VR_ATT_DAGGER;
    vr_arec_bad.wi_attach_inst = bd;
    VR_AREC_Note(4, vr_arec_stow.vr_ag_main_inst.wi_uid, bd.wi_uid);
    float hs2 = QVR_HS_RIGHT_HIP_HOLSTER;
    setHolsterWeapon(hs2, WID_NAILGUN);
    setHolsterWeaponModel(hs2, WeaponIdToModel(WID_NAILGUN, 0));
    setHolsterWeaponFlags(hs2, 0);
    VRSetEntHolsterWeaponInst(p, hs2, vr_arec_bad);
    // (the off hand's gun back: found again by its id)
    VRSetEntWeaponInst(p, cVR_OffHand, WeaponInst_Find(VR_AREC_Uid(1)));
    p.weapon2 = WID_NAILGUN;
    p.weaponflags2 = 0;
    W_SetCurrentAmmoFor(cVR_MainHand);
    W_SetCurrentAmmoFor(cVR_OffHand);
    bprint(sprintf("attachrec: set (guns #%g #%g #%g #%g, stowed #%g)\n", VR_AREC_Uid(0), VR_AREC_Uid(1), VR_AREC_Uid(2),
        VR_AREC_Uid(3), VR_AREC_Uid(4)));
    self = oldself;
};

// The record `r` of the gun in `xWhere` is still gun `xSlot`'s, its dagger on it.
void(entity r, float xSlot, string xWhere) VR_AREC_CheckGun =
{
    entity d = r.wi_attach_inst;
    VR_Test_Check(r != world && r.classname == "weapon_inst" && r.wi_uid == VR_AREC_Uid(xSlot) && r.wi_attach == VR_ATT_DAGGER &&
        d.classname == "weapon_inst" && d.wi_uid == VR_AREC_Dg(xSlot),
        sprintf("%s: the same record (%s #%g, was #%g), its dagger on it (attachment %g, the dagger's record #%g, was #%g)",
            xWhere, r.classname, r.wi_uid, VR_AREC_Uid(xSlot), r.wi_attach, d.wi_uid, VR_AREC_Dg(xSlot)));
};

void() VR_AREC_Check =
{
    entity p = VR_Player();
    entity oldself = self;
    self = p;
    VR_Test_BeginFlags("attachrec", VR_TEST_LOUD);
    VR_AREC_CheckGun(VRGetEntWeaponInst(p, cVR_MainHand), 0, "the main hand's nailgun");
    VR_AREC_CheckGun(VRGetEntWeaponInst(p, cVR_OffHand), 1, "the off hand's nailgun (moved there)");
    VR_AREC_CheckGun(VRGetEntHolsterWeaponInst(p, QVR_HS_LEFT_HIP_HOLSTER), 2, "the holstered nailgun");
    VR_AREC_CheckGun(vr_arec_lying.weaponinst, 3, "the lying nailgun");
    entity s = vr_arec_stow.vr_ag_main_inst;
    VR_Test_Check(s.classname == "weapon_inst" && s.wi_uid == VR_AREC_Uid(4),
        sprintf("an armed grunt's stowed gun's record kept by the sweep (%s #%g, was #%g)", s.classname, s.wi_uid, VR_AREC_Uid(4)));
    entity b = VRGetEntHolsterWeaponInst(p, QVR_HS_RIGHT_HIP_HOLSTER);
    VR_Test_Check(b.classname == "weapon_inst" && b.wi_uid > 0 && b.wi_clip == 23 && b.wi_attach == VR_ATT_DAGGER &&
        b.wi_attach_inst.wi_uid == VR_AREC_Dg(4) && b.wi_attach_inst.classname == "weapon_inst",
        sprintf("the broken record made a record at the load (%s #%g, clip %g, attachment %g, its dagger #%g, was #%g)",
            b.classname, b.wi_uid, b.wi_clip, b.wi_attach, b.wi_attach_inst.wi_uid, VR_AREC_Dg(4)));
    VR_Test_Check(vr_arec_bad.wi_attach == 0 && vr_arec_bad.wi_attach_inst == world && wi_repaired >= 1,
        sprintf("... the entity it was keeps none of it (attachment %g; %g repaired)", vr_arec_bad.wi_attach, wi_repaired));
    VRSetHandEmpty(p, cVR_OffHand);
    VR_Attach_Key(p);
    entity d = VRGetEntWeaponInst(p, cVR_OffHand);
    VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && d.wi_uid == VR_AREC_Dg(0) &&
        VRGetEntWeaponInst(p, cVR_MainHand).wi_attach == 0,
        sprintf("the Attach key takes the main hand's dagger off into the off hand (weapon %g, #%g, was #%g)",
            VRGetEntWeapon(p, cVR_OffHand), d.wi_uid, VR_AREC_Dg(0)));
    VR_Test_Verdict();
    self = oldself;
};

// ---- vr_embed_test 88 (holsterattach): the holstered guns' attachments as drawn (the client's vr_attach_report gap=,
// attach_test.sh): the shotgun with a bayonet in the right hip holster, the super shotgun with one broken open in the
// left hip holster (its barrels drawn down: the bayonet carried with them), the hands empty; `attachholster: set`.
void(float xHs, float xWid, float xFlags) VR_AT_HolsterOne =
{
    entity p = self;
    setHolsterWeapon(xHs, xWid);
    setHolsterWeaponModel(xHs, WeaponIdToModel(xWid, 0));
    setHolsterWeaponFlags(xHs, xFlags);
    entity r = WeaponInst_New(0);
    r.wi_attach = VR_ATT_BAYONET;
    VRSetEntHolsterWeaponInst(p, xHs, r);
};

void() VR_AT_HolsterSet =
{
    entity p = VR_Player();
    entity oldself = self;
    self = p; // (setHolsterWeapon reads self)
    VRSetHandEmpty(p, cVR_MainHand);
    VRSetHandEmpty(p, cVR_OffHand);
    p.items = p.items | IT_SHOTGUN | IT_SUPER_SHOTGUN;
    VR_AT_HolsterOne(QVR_HS_RIGHT_HIP_HOLSTER, WID_SHOTGUN, 0);
    VR_AT_HolsterOne(QVR_HS_LEFT_HIP_HOLSTER, WID_SUPER_SHOTGUN, QVR_WPNFLAG_SSG_OPEN);
    bprint("attachholster: set\n");
    self = oldself;
};

// attach5 (mp_test.py attach): the server's side of the multiplayer test, one-shot asks (the cvar set back to 0 after):
//   vr_dm_test 25: a bayonet spawned into the empty off hand of the player whose entity number is vr_dm_test_who
//     (coop's test impulses are off for clients, deathmatch has none); `attachmp: bayonet in player N's off hand`.
//   vr_dm_test 27: player vr_dm_test_who put at vr_dm_test_x/y/z, facing the nearest other living player (deathmatch has
//     no setpos); `attachmp: player N put at ...`.
//   vr_dm_test 26: every player's carried records' attachments and every thrown weapon's (dropped, thrown, stuck):
//     `attachmp: player ent=N main=<wid>,<attach> off=<wid>,<attach> holsters=a,b,c,d,e,f`, `attachmp: lying wid=<wid>
//     attach=<kind> stuck=<0|1> speed=<u/s> at=<x y z>`, the live monsters within 160 units of a player (`attachmp:
//     monster`), the stuck guns' shots so far (`attachmp: propshots=N`), then `attachmp: report done`.
//   vr_dm_test 28 (mpsync): 25 with a dagger (Daggers as Bayonets, a weapon of its own); `attachmp: dagger in player N's
//     off hand`.
// (An entity's number: its place among the used edicts, exact for players, whose edicts are never freed.)
float(entity e) VR_AT_EntNum =
{
    float n = 0;
    for(entity f = world; f != e && n < 8192; f = nextent(f))
    {
        n++;
    }
    return n;
};

void() VR_AttachMPTest_Frame =
{
    float ask = cvar_hget(cvarh_vr_dm_test);
    if(ask == 25)
    {
        cvar_set("vr_dm_test", "0");
        float who = cvar_hget(cvarh_vr_dm_test_who);
        entity oldself = self;
        for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
        {
            if(VR_AT_EntNum(p) == who && p.health > 0 && VRIsHandEmpty(p, cVR_OffHand) && VR_Carry_Held(p, cVR_OffHand) == world)
            {
                self = p;
                VR_AT_Bayonet(cVR_OffHand);
                self = oldself;
                bprint(sprintf("attachmp: bayonet in player %g's off hand\n", who));
                return;
            }
        }
        bprint(sprintf("attachmp: no player %g with an empty off hand\n", who));
    }
    if(ask == 28) // (mpsync) a dagger (Daggers as Bayonets) given into the empty off hand, as 25's bayonet
    {
        cvar_set("vr_dm_test", "0");
        float dwho = cvar_hget(cvarh_vr_dm_test_who);
        entity dself = self;
        for(entity dp = VR_Player(); dp; dp = VR_NextPlayer(dp))
        {
            if(VR_AT_EntNum(dp) == dwho && dp.health > 0 && VRIsHandEmpty(dp, cVR_OffHand) && VR_Carry_Held(dp, cVR_OffHand) == world)
            {
                self = dp;
                VRGiveEntWeapon(self, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
                W_SetCurrentAmmo();
                self = dself;
                bprint(sprintf("attachmp: dagger in player %g's off hand\n", dwho));
                return;
            }
        }
        bprint(sprintf("attachmp: no player %g with an empty off hand\n", dwho));
    }
    if(ask == 27)
    {
        cvar_set("vr_dm_test", "0");
        float mover = cvar_hget(cvarh_vr_dm_test_who);
        vector to = [cvar_hget(cvarh_vr_dm_test_x), cvar_hget(cvarh_vr_dm_test_y), cvar_hget(cvarh_vr_dm_test_z)];
        for(entity pm = VR_Player(); pm; pm = VR_NextPlayer(pm))
        {
            if(VR_AT_EntNum(pm) == mover && pm.health > 0)
            {
                entity near = world;
                for(entity po = VR_Player(); po; po = VR_NextPlayer(po))
                {
                    if(po != pm && po.health > 0 && (near == world || vlen(po.origin - to) < vlen(near.origin - to)))
                    {
                        near = po;
                    }
                }
                setorigin(pm, to);
                pm.velocity = '0 0 0';
                pm.flags = pm.flags - (pm.flags & FL_ONGROUND);
                if(near != world)
                {
                    vector look = near.origin - to;
                    look_z = 0;
                    pm.v_angle = pm.angles = vectoangles(look);
                    pm.fixangle = TRUE;
                }
                bprint(sprintf("attachmp: player %g put at %v\n", mover, to));
                return;
            }
        }
        bprint(sprintf("attachmp: no player %g to put\n", mover));
    }
    if(ask == 26)
    {
        cvar_set("vr_dm_test", "0");
        for(entity q = VR_Player(); q; q = VR_NextPlayer(q))
        {
            string hol = "";
            for(float i = 2; i < 8; i++)
            {
                hol = sprintf("%s%s%g", hol, i > 2 ? "," : "", VR_Attach_Of(VR_Attach_Carried(q, i)));
            }
            bprint(sprintf("attachmp: player ent=%g main=%g,%g off=%g,%g holsters=%s\n", VR_AT_EntNum(q), VRGetEntWeapon(q, cVR_MainHand),
                VR_Attach_Of(VRGetEntWeaponInst(q, cVR_MainHand)), VRGetEntWeapon(q, cVR_OffHand),
                VR_Attach_Of(VRGetEntWeaponInst(q, cVR_OffHand)), hol));
        }
        for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
        {
            bprint(sprintf("attachmp: lying wid=%g attach=%g stuck=%g speed=%.0f at=%.0f %.0f %.0f\n", w.weapon,
                VR_Attach_Of(w.weaponinst), VR_AxeStick_IsStuck(w) ? 1 : 0, vlen(w.velocity), w.origin_x, w.origin_y, w.origin_z));
        }
        for(entity mo = nextent(world); mo; mo = nextent(mo))
        {
            if((mo.flags & FL_MONSTER) && mo.health > 0)
            {
                for(entity pp = VR_Player(); pp; pp = VR_NextPlayer(pp))
                {
                    if(vlen(mo.origin - pp.origin) < 160)
                    {
                        bprint(sprintf("attachmp: monster ent=%g class=%s health=%g\n", VR_AT_EntNum(mo), mo.classname, mo.health));
                        break;
                    }
                }
            }
        }
        bprint(sprintf("attachmp: propshots=%g\n", vr_wfired_propshots)); // (mpsync: the shots stuck guns fired)
        bprint("attachmp: report done\n");
    }
};

// ---- vr_embed_test 96 (bayomounts, flat-screen): the bayonet on every other gun that takes one (his 2026-11-28 list): for
// each, J puts the bayonet the off hand carries on (the record's, the off hand empty), J takes it off, J on again; the client
// reports what it draws (`attachguns_mark hand <model>`, then vr_attach_report: the gun's bayonet and its mount); V sticks it
// in a grunt by the bayonet's point, the trigger fires the gun where it is stuck (a shot from the prop; the grunt hurt, but
// for the grenades' and the mines' delayed blasts); then, without a bayonet, holstered (`... holster`) and dropped (`...
// world`) with its mount drawn each time. Last the map pickups of those guns (`... pickup`). Misc/quakevr/attach_test.sh
// checks the marks' reports (attach_guns_check.py). Ends `attachguns: N passed, M failed`.
float VR_ATG_COUNT = 9;
entity vr_atg_pks[5]; // the pickups (removed at the end)
float vr_atg_2h;      // the gun held in both hands as V was pressed (bayofix: the GL, prox and RL are, in flat play)
string vr_atg_model;  // its model then (the hand's is the prop's once it is stuck)

float(float i) VR_ATG_Wid =
{
    if(i == 0) return WID_NAILGUN;
    if(i == 1) return WID_GRENADE_LAUNCHER;
    if(i == 2) return WID_PROXIMITY_GUN;
    if(i == 3) return WID_ROCKET_LAUNCHER;
    if(i == 4) return WID_LIGHTNING;
    if(i == 5) return WID_LIGHTNING; // (the AD Plasma Gun: the lightning gun's upgrade)
    if(i == 6) return WID_GRUNTGUN;
    if(i == 7) return WID_ENFRIFLE;
    return WID_REVOLVER;
};

// The gun of case `i` given to the main hand, loaded, its record's attachment `xOn`.
void(float i, float xOn) VR_ATG_Give =
{
    entity p = self;
    VR_EH_Give(VR_ATG_Wid(i), 0);
    vr_at_rec = VRGetEntWeaponInst(p, cVR_MainHand);
    vr_at_rec.wi_adup = i == 5 ? ad_IT_UPGRADE_LG : 0;
    p.weaponmodel = VR_Attach_HandModel(p, cVR_MainHand);
    vr_at_rec.wi_attach = xOn ? vr_at_kind : 0;
    p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 100;
    vr_at_rec.wi_clip = VR_ClipSizeIn(p, cVR_MainHand);
    W_SetCurrentAmmoFor(cVR_MainHand);
    VRSetAttackFinished(cVR_MainHand, 0);
};

void(string xWhere) VR_ATG_Report =
{
    localcmd(sprintf("echo attachguns_mark %s %s\nvr_attach_report\n", xWhere, VR_Attach_HandModel(self, cVR_MainHand)));
};

void() VR_ATG_Frame =
{
    entity p = self;
    float u = time - vr_at_t0;
    float h = cVR_MainHand;
    entity w = VR_EH_Blade();
    string what = VR_Attach_HandModel(p, h);
    if(u > VR_ET_GIVEUP && vr_at_s != 99)
    {
        VR_Test_Check(FALSE, sprintf("timed out: gun %g state %g", vr_atg_i, vr_at_s));
        VR_AT_To(99);
    }
    VR_AT_HoldGrunt();
    if(vr_at_s == 0)
    {
        setorigin(p, vr_eh_home - '0 40 0');
        p.velocity = '0 0 0';
        // (Immune: the script's `god` doesn't reach the server before it spawns, and the launchers' blasts at the grunt
        // killed the player, his death menu pausing the game until the run's timeout: embedfire2's "stall"; bayofix.)
        p.flags = p.flags | FL_GODMODE;
        VRSetHandEmpty(p, cVR_OffHand);
        VRSetHandEmpty(p, h);
        VR_ATG_Give(vr_atg_i, FALSE);
        VR_AT_Attachment(cVR_OffHand);
        vr_at_count = vr_att_attached;
        vector fits = attachinfo(VR_Attach_HandModel(p, h), vr_at_kind, 0);
        VR_Test_Check(fits_x > 0, sprintf("%s: a bayonet fits it", VR_Attach_HandModel(p, h)));
        localcmd("impulse 52\n");
        VR_AT_To(1);
    }
    else if(vr_at_s == 1 && u > 0.1)
    {
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
            sprintf("%s: J puts the bayonet in the off hand on", what));
        localcmd("impulse 52\n");
        VR_AT_To(2);
    }
    else if(vr_at_s == 2 && u > 0.1)
    {
        VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), sprintf("%s: J again takes it off into the off hand", what));
        VR_AT_To(3);
    }
    else if(vr_at_s == 3 && u > 0.3)
    {
        localcmd("impulse 52\n");
        VR_AT_To(4);
    }
    else if(vr_at_s == 4 && u > 0.3)
    {
        VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind, sprintf("%s: J: on again", what));
        VR_ATG_Report("hand");
        VR_PE_Grunt(42);
        vr_et_m.health = VR_AT_HEALTH;
        VR_AT_To(5);
    }
    else if(vr_at_s == 5 && u > 0.6)
    {
        vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
        vr_atg_2h = VRGet2HAiming(p);
        vr_atg_model = what;
        localcmd("vr_flat_punch v\n");
        VR_AT_To(6);
    }
    else if(vr_at_s == 6 && (w != world || u > 0.9))
    {
        float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
        // (The GL, the prox launcher and the RL are held in both hands in flat play once the off hand is free: V drives
        // them forward with both, flatplay::bayonetDrive2H; bayofix.)
        float wid6 = VR_ATG_Wid(vr_atg_i);
        if(wid6 == WID_GRENADE_LAUNCHER || wid6 == WID_PROXIMITY_GUN || wid6 == WID_ROCKET_LAUNCHER)
        {
            VR_Test_Check(vr_atg_2h, sprintf("%s: held in both hands as V was pressed", vr_atg_model));
        }
        VR_Test_Check(w != world && hurt > 0 && VR_PropFire_Held(p, h) == w,
            sprintf("%s: V thrusts its bayonet in%s: hurt %g, stuck by its point, the hand drives it", vr_atg_model,
                vr_atg_2h ? " (two-handed)" : "", hurt));
        vr_at_w = w;
        VR_AT_To(w != world ? 7 : 10);
    }
    else if(vr_at_s == 7 && u > 0.2)
    {
        vr_at_count = vr_pfire_shots;
        vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
        VRSetAttackFinished(h, 0);
        VR_AT_Trigger(TRUE);
        VR_AT_To(8);
    }
    else if(vr_at_s == 8 && (vr_pfire_shots != vr_at_count || u > 0.5))
    {
        VR_AT_Trigger(FALSE);
        VR_AT_To(9);
    }
    else if(vr_at_s == 9 && u > 0.3)
    {
        string sw = vr_at_w.model;
        float shots = vr_pfire_shots - vr_at_count;
        float hurt2 = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
        float delayed = VR_ATG_Wid(vr_atg_i) == WID_GRENADE_LAUNCHER || VR_ATG_Wid(vr_atg_i) == WID_PROXIMITY_GUN;
        VR_Test_Check(shots >= 1 && (hurt2 > 0 || delayed),
            sprintf("%s: fired where it is stuck (shots from the prop %g, the grunt hurt %g%s)", sw, shots, hurt2,
                delayed ? ", a delayed blast: not required" : ""));
        VR_AT_To(10);
    }
    else if(vr_at_s == 10)
    {
        if(w != world)
        {
            VR_Embed_DropHands(w, "test");
            remove(w);
        }
        if(vr_et_m != world)
        {
            remove(vr_et_m);
            vr_et_m = world;
        }
        // Without a bayonet: holstered, then dropped from the holster: its mount drawn on it each time.
        VRSetHandEmpty(p, cVR_OffHand);
        VR_ATG_Give(vr_atg_i, FALSE);
        float hs = QVR_HS_RIGHT_HIP_HOLSTER;
        setHolsterWeapon(hs, WID_FIST);
        setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
        setHolsterWeaponFlags(hs, 0);
        VRSetEntHolsterWeaponInst(p, hs, world);
        localcmd(sprintf("echo attachguns_mark holster %s\n", VR_Attach_HandModel(p, h)));
        VRLetGoAtHolster(p, h, hs, VR_ATG_Wid(vr_atg_i), 0, TRUE);
        VR_AT_To(11);
    }
    else if(vr_at_s == 11 && u > 0.2)
    {
        localcmd("vr_attach_report\n");
        VR_AT_To(12);
    }
    else if(vr_at_s == 12 && u > 0.1)
    {
        float hs2 = QVR_HS_RIGHT_HIP_HOLSTER;
        VR_FlatHolster_Drop(hs2);
        vr_at_w = VR_AT_Lying(vr_at_rec);
        VR_Test_Check(vr_at_w != world, sprintf("%s: dropped from the holster, lying", vr_at_w != world ? vr_at_w.model : "the gun"));
        if(vr_at_w != world)
        {
            localcmd(sprintf("echo attachguns_mark world %s\n", vr_at_w.model));
        }
        VR_AT_To(13);
    }
    else if(vr_at_s == 13 && u > 0.4)
    {
        localcmd("vr_attach_report\n");
        VR_AT_To(14);
    }
    else if(vr_at_s == 14 && u > 0.1)
    {
        if(vr_at_w != world)
        {
            remove(vr_at_w);
        }
        vr_atg_i = vr_atg_i + 1;
        VR_AT_To(vr_atg_i < VR_ATG_COUNT ? 0 : 20);
    }
    // The map pickups of those guns, in a row ahead.
    else if(vr_at_s == 20)
    {
        makevectors('0 1 0' * p.v_viewangle_y);
        entity oldSelf = self;
        for(float k = 0; k < 5; k++)
        {
            entity e = spawn();
            setorigin(e, oldSelf.origin + v_forward * 60 + v_right * (k - 2) * 40);
            vr_atg_pks[k] = e;
            self = e;
            if(k == 0) weapon_nailgun();
            if(k == 1) weapon_grenadelauncher();
            if(k == 2) weapon_rocketlauncher();
            if(k == 3) weapon_lightning();
            if(k == 4) weapon_proximity_gun();
            self = oldSelf;
        }
        localcmd("echo attachguns_mark pickup progs/g_nail.mdl progs/g_rock.mdl progs/g_rock2.mdl progs/g_light.mdl progs/g_prox.mdl\n");
        VR_AT_To(21);
    }
    else if(vr_at_s == 21 && u > 0.5)
    {
        localcmd("vr_attach_report\n");
        VR_AT_To(22);
    }
    else if(vr_at_s == 22 && u > 0.2)
    {
        for(float k2 = 0; k2 < 5; k2++)
        {
            if(vr_atg_pks[k2] != world && vr_atg_pks[k2].model != "")
            {
                remove(vr_atg_pks[k2]);
            }
            vr_atg_pks[k2] = world;
        }
        VR_AT_To(99);
    }
    else if(vr_at_s == 99)
    {
        VR_AT_Finish();
    }
};

// ---- vr_embed_test 97 (embedfire2, flat-screen; his flat note 2026-11-28: the stuck nailgun fired slower, one barrel, no
// frames nor effects; the thunderbolt's start sound again and again; the burst rifle and the revolver didn't fire): every gun
// that takes a bayonet fired in the hand for VR_AER_FOR s, then stuck in a grunt by V's thrust and fired again for as long,
// the trigger the same both times (held; the revolver's pulled again and again), its clip and ammo topped up. Stuck, it
// fires as in the hand: shots (VR_WeaponFired) within 5%, every one of them from the prop (its flash, sparks and smoke drawn
// on it), its frames go on as in the hand (drawn on the prop), the thunderbolt's start sound once, the grunt hurt (the
// grenades' and mines' delayed blasts not required). The launchers last, held in both hands (bayofix). A fresh grunt takes the thrust (the shots' pain frames bent the first off its line). Ends
// `embedrate: N passed, M failed`.
float VR_AER_FOR = 1.55;  // s each phase fires (not a multiple of the 0.1 s refires: no shot on the let-go's frame)
float VR_AER_PULSE = 0.4; // the revolver's trigger: pulled VR_AER_ON s each VR_AER_PULSE s (double action: a shot a pull)
float VR_AER_ON = 0.25;
float vr_aer_shots;       // the in-hand phase's shots, frame changes, start sounds
float vr_aer_frames;
float vr_aer_starts;
float vr_aer_n0;          // the counters as the phase began
float vr_aer_p0;
float vr_aer_s0;
float vr_aer_fc;          // frame changes seen in the phase
float vr_aer_flast;
float vr_aer_press;       // the trigger as the test holds it

float(float i) VR_AER_Wid =
{
    if(i == 0) return WID_SHOTGUN;
    if(i == 1) return WID_SUPER_SHOTGUN;
    if(i == 2) return WID_NAILGUN;
    if(i >= 8) return VR_ATG_Wid(i - 7); // (the GL, prox and RL, held in both hands: bayofix, V drives them with both)
    return VR_ATG_Wid(i + 1); // (the thunderbolt .. the revolver: test 96's; 4 the AD Plasma Gun)
};

float() VR_AER_Heavy =
{
    float wid = VR_AER_Wid(vr_atg_i);
    return wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ROCKET_LAUNCHER;
};

// The trigger as the phase wants it `u` s in (held; the revolver's pulled again and again), and the gun of record `r` topped up.
void(float u, entity r) VR_AER_Fire =
{
    entity p = self;
    float want = u < VR_AER_FOR;
    if(want && VR_AER_Wid(vr_atg_i) == WID_REVOLVER)
    {
        want = (u - floor(u / VR_AER_PULSE) * VR_AER_PULSE) < VR_AER_ON;
    }
    if(want != vr_aer_press)
    {
        vr_aer_press = want;
        VR_AT_Trigger(want);
    }
    p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 200;
    if(r != world)
    {
        r.wi_clip = VR_ClipSizeOf(VR_AER_Wid(vr_atg_i), r);
    }
};

void() VR_AER_PhaseStart =
{
    vr_aer_n0 = vr_wfired_shots;
    vr_aer_p0 = vr_wfired_propshots;
    vr_aer_s0 = vr_lg_starts;
    vr_aer_fc = 0;
    vr_aer_flast = -1;
    vr_aer_press = 0;
    VRSetAttackFinished(cVR_MainHand, 0);
};

void(float xFrame) VR_AER_FrameSeen =
{
    if(vr_aer_flast >= 0 && xFrame != vr_aer_flast)
    {
        vr_aer_fc++;
    }
    vr_aer_flast = xFrame;
};

void() VR_AER_Frame =
{
    entity p = self;
    float u = time - vr_at_t0;
    float h = cVR_MainHand;
    entity w = VR_EH_Blade();
    string what = VR_Attach_HandModel(p, h);
    if(vr_aer_settle)
    {
        what = WeaponIdToWeaponName(VR_AER_Wid(vr_atg_i)); // (89: the hand is empty once it lets go)
    }
    if(u > VR_ET_GIVEUP && vr_at_s != 99)
    {
        VR_Test_Check(FALSE, sprintf("timed out: gun %g state %g", vr_atg_i, vr_at_s));
        VR_AT_To(99);
    }
    VR_AT_HoldGrunt();
    if(vr_at_s == 0)
    {
        setorigin(p, vr_eh_home - '0 40 0');
        p.velocity = '0 0 0';
        p.flags = p.flags | FL_GODMODE; // (the launchers' blasts at the grunt: VR_ATG_Frame's note)
        VRSetHandEmpty(p, cVR_OffHand);
        VRSetHandEmpty(p, h);
        VR_EH_Give(VR_AER_Wid(vr_atg_i), 0);
        vr_at_rec = VRGetEntWeaponInst(p, h);
        vr_at_rec.wi_adup = vr_atg_i == 4 ? ad_IT_UPGRADE_LG : 0;
        p.weaponmodel = VR_Attach_HandModel(p, h);
        vr_at_rec.wi_attach = vr_at_kind;
        W_SetCurrentAmmoFor(h);
        if(VR_AER_Heavy() && cvar_hget(cvarh_scratch2))
        {
            // (a test aid, `scratch2 1`: the off hand busy, so flat play holds the launcher in one hand: embedfire2's stall)
            VRGiveEntWeapon(p, cVR_OffHand, WID_AXE, 0, 0);
            W_SetCurrentAmmoFor(cVR_OffHand);
        }
        VR_PE_Grunt(42);
        vr_et_m.health = VR_AT_HEALTH;
        VR_AER_Fire(VR_AER_FOR, vr_at_rec);
        VR_AT_To(1);
    }
    else if(vr_at_s == 1 && u > 0.4)
    {
        VR_AER_PhaseStart();
        VR_AT_To(2);
    }
    else if(vr_at_s == 2)
    {
        VR_AER_Fire(u, vr_at_rec);
        VR_AER_FrameSeen(VRGetWeaponFrame(h));
        if(u >= VR_AER_FOR + 0.5)
        {
            vr_aer_shots = vr_wfired_shots - vr_aer_n0;
            vr_aer_frames = vr_aer_fc;
            vr_aer_starts = vr_lg_starts - vr_aer_s0;
            dprint(sprintf("embedrate: %s in the hand: %g shots, %g frame changes, %g starts\n", what, vr_aer_shots, vr_aer_frames,
                vr_aer_starts));
            if(vr_et_m != world)
            {
                remove(vr_et_m); // (a fresh grunt to stab: the shots' pain frames may have it bent off the thrust's line)
            }
            VR_PE_Grunt(42);
            vr_et_m.health = VR_AT_HEALTH;
            VR_AT_To(6);
        }
    }
    else if(vr_at_s == 6 && u > 0.6)
    {
        if(VR_AER_Heavy())
        {
            VR_Test_Check(VRGet2HAiming(p) == !cvar_hget(cvarh_scratch2), sprintf("%s: held in %s hands as V is pressed", what,
                cvar_hget(cvarh_scratch2) ? "one of its" : "both"));
        }
        localcmd("vr_flat_punch v\n");
        VR_AT_To(3);
    }
    else if(vr_at_s == 3 && (w != world || u > 0.9))
    {
        VR_Test_Check(w != world && VR_PropFire_Held(p, h) == w, sprintf("%s: V sticks it, the hand drives it", what));
        vr_at_w = w;
        VR_AT_To(w != world ? (vr_aer_settle ? 20 : 4) : 10);
    }
    // ---- 89 (embedbay; his flat note 2026-11-29: the muzzle flame stayed on the stuck gun let go of as it fired): the
    // trigger held, the hand lets go the frame the stuck gun's firing frame shows; the trigger still held, its animation runs
    // out on it (its frames go on, back to 0) and nothing more fires.
    else if(vr_at_s == 20 && u > 0.3)
    {
        VR_AER_Fire(0, vr_at_w.weaponinst);
        if(vr_at_w.frame != 0)
        {
            vr_aer_n0 = vr_wfired_shots;
            vr_aer_s0 = vr_pfire_settles;
            vr_aer_fc = 0;
            vr_aer_flast = vr_at_w.frame;
            dprint(sprintf("embedsettle: %s let go of on its frame %g\n", what, vr_at_w.frame));
            VR_Embed_DropHands(vr_at_w, "test");
            VR_AT_To(21);
        }
        else if(u > 1.8)
        {
            VR_Test_Check(FALSE, sprintf("%s: the stuck gun fired (its frame %g)", what, vr_at_w.frame));
            VR_AT_To(10);
        }
    }
    else if(vr_at_s == 21)
    {
        VR_AER_Fire(0, vr_at_w.weaponinst);
        VR_AER_FrameSeen(vr_at_w.frame);
        if(vr_at_w.frame == 0 || u > 1.2)
        {
            float more = vr_wfired_shots - vr_aer_n0;
            float wid2 = VR_AER_Wid(vr_atg_i);
            float shots2 = wid2 == WID_SHOTGUN || wid2 == WID_SUPER_SHOTGUN;
            dprint(sprintf("embedsettle: %s at rest in %g s: %g frame changes, %g settle thinks, %g shots after\n", what, u,
                vr_aer_fc, vr_pfire_settles - vr_aer_s0, more));
            VR_Test_Check(vr_at_w.frame == 0, sprintf("%s let go of mid-animation: back at rest (frame %g, %g s)", what,
                vr_at_w.frame, u));
            VR_Test_Check(more == 0, sprintf("%s let go of, the trigger held: nothing more fires (%g)", what, more));
            VR_Test_Check(!shots2 || vr_aer_fc >= 4, sprintf("%s: its shot's frames run out on it (%g changes)", what, vr_aer_fc));
            VR_Test_Check(VR_PropFire_Held(p, h) == world, sprintf("%s: the hand let go of it", what));
            VR_AT_To(10);
        }
    }
    else if(vr_at_s == 4 && u > 0.3)
    {
        VR_AER_PhaseStart();
        vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
        VR_AT_To(5);
    }
    else if(vr_at_s == 5)
    {
        VR_AER_Fire(u, vr_at_w.weaponinst);
        VR_AER_FrameSeen(vr_at_w.frame);
        if(u >= VR_AER_FOR + 0.5)
        {
            float shots = vr_wfired_shots - vr_aer_n0;
            float fromProp = vr_wfired_propshots - vr_aer_p0;
            float starts = vr_lg_starts - vr_aer_s0;
            float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
            float wid = VR_AER_Wid(vr_atg_i);
            float delayed = wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN;
            dprint(sprintf("embedrate: %s stuck: %g shots (%g from the prop), %g frame changes, %g starts, the grunt hurt %g\n",
                what, shots, fromProp, vr_aer_fc, starts, hurt));
            VR_Test_Check(vr_aer_shots >= 1 && fabs(shots - vr_aer_shots) <= vr_aer_shots * 0.05,
                sprintf("%s stuck: fires as fast as in the hand (%g shots, %g in the hand)", what, shots, vr_aer_shots));
            VR_Test_Check(shots >= 1 && fromProp == shots,
                sprintf("%s stuck: every shot's flash and effects on the prop (%g of %g)", what, fromProp, shots));
            VR_Test_Check(vr_aer_frames == 0 ? TRUE : fabs(vr_aer_fc - vr_aer_frames) <= max(1, vr_aer_frames * 0.1),
                sprintf("%s stuck: its frames go on as in the hand (%g changes, %g in the hand)", what, vr_aer_fc, vr_aer_frames));
            VR_Test_Check(starts == vr_aer_starts && (wid != WID_LIGHTNING || vr_atg_i == 4 || starts == 1),
                sprintf("%s stuck: its start sound as in the hand (%g, %g in the hand)", what, starts, vr_aer_starts));
            VR_Test_Check(hurt > 0 || delayed, sprintf("%s stuck: the grunt hurt (%g%s)", what, hurt, delayed ? ", a delayed blast: not required" : ""));
            VR_AT_To(10);
        }
    }
    else if(vr_at_s == 10)
    {
        if(w != world)
        {
            VR_Embed_DropHands(w, "test");
            remove(w);
        }
        else if(vr_aer_settle && vr_at_w != world && vr_at_w.model != string_null)
        {
            remove(vr_at_w); // (89: let go of, still stuck)
        }
        vr_at_w = world;
        if(vr_et_m != world)
        {
            remove(vr_et_m);
            vr_et_m = world;
        }
        VRSetHandEmpty(p, cVR_OffHand);
        vr_atg_i = vr_atg_i + 1;
        VR_AT_To((vr_atg_i < VR_AER_COUNT && vr_atg_i < vr_aer_to) ? 0 : 99);
    }
    else if(vr_at_s == 99)
    {
        VR_AT_Finish();
    }
};
#endif
