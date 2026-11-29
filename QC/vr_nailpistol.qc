//
//
//
// ----------------------------------------------------------------------------
// The nail pistol (WID_NAILPISTOL; docs/vr-port/archive/ROUND22.md, "The nail pistol")
// ----------------------------------------------------------------------------
//
// Quake VR's own sidearm (the art: Misc/quakevr/models_src/nailpistol; progs/v_nailpistol.mdl, frame 0 at rest, frame 1
// its copper slide back): one-handed, SEMI-AUTOMATIC (a shot a pull of the trigger, at most one each
// vr_nailpistol_cooldown s), fast precise nails (vr_nailpistol_speed, vr_nailpistol_spread; vr_dmg_nailpistol each: a
// grunt dies to two in the head or three in the body) from a vr_nailpistol_mag round magazine in its grip, a nail of your
// nails a round. Immersive reloading takes it as the other magazine guns (vr_reload.qc: B/Y ejects it, the pouch gives a
// new one, slapped up into the grip; progs/vr_mag_npistol.mdl, Misc/quakevr/make_nailpistol_mags.py); the other reload
// modes as any gun. Its slide snaps back each shot and runs home, stays back on an empty gun, and a magazine with
// rounds closes it with a rack (vr_nailpistol_slide_travel, _cycle; drawn by Quake/vr/vr_nailslide.cpp). Weapon settings slot 36
// (vr_weapons.inc: its grip, sights, holsters, recoil, flash). weapon_nailpistol lies ready to be picked up.
// Armed grunts carry it as a gun one hand holds (a pair dual wielded: vr_armedgrunt.qc), firing it through
// W_FireNailPistol.

.float vr_np_rearm;     // the trigger pulled since its last shot (or dry click): it fires again only once let go
.float vr_np_rearm2;
.float vr_np_slide;     // until when its slide is sent back after a shot (an armed grunt's: on its prop)
.float vr_np_slide2;
.float vr_np_lock;      // its slide as last seen: 0 not yet (another weapon), 1 home (rounds in), 2 locked back (empty)
.float vr_np_lock2;
.float vr_np_seat;      // when the slide racks closed after a magazine was seated (0 none pending): vr_nailpistol_slide_delay
.float vr_np_seat2;
.float vr_np_smoke;   // when the wisp of smoke after its last shot rises (0 none)
.float vr_np_smoke2;
.float vr_np_heat;      // its recent shots (more smoke after a quick string): decays a shot a quarter second
.float vr_np_heat2;
.float vr_np_heat_at;
.float vr_np_heat_at2;

float vr_np_shots;      // shots fired (tests)
float vr_np_dry;        // dry clicks (tests)
float vr_np_racks;      // re-racks: a locked-back slide closed by a magazine with rounds (tests)
float vr_np_hits;       // nails into vr_np_target (tests)
float vr_np_lastfactor; // the last nail's hit part's factor (tests)
entity vr_np_target;
entity vr_np_lastnail;  // a player's last nail (tests: vr_np_test 5's aim)
vector vr_np_lastfrom, vr_np_lastfwd; // where it left from, and the shot line then (the red laser's way)
vector vr_np_lasthit, vr_np_lasthitvel; // where it struck, flying how
float vr_np_lasthitat;  // and when (0 not yet)
#ifdef QVR_TESTS
void() VR_NailPistol_TestFrame; // (vr_nailpistol_test.qc)
void() VR_MagSlide_TestFrame; // (vr_magslide_test.qc)
#endif

void() VR_NailPistol_Precache =
{
    precache_model("progs/v_nailpistol.mdl");
    precache_model("progs/v_nailpistol_lava.mdl"); // its lava nails' look (nplava: vr_gunvariants.inc)
    precache_model("progs/vr_mag_npistol.mdl");
    precache_sound("vr/nailpistol_shot.wav");
    precache_sound("vr/nailpistol_rack.wav");
    precache_sound("weapons/spike2.wav");
    precache_sound("gunclick.wav");
};

float() VR_NailPistol_MagSize =
{
    return max(1, rint(cvar_hget(cvarh_vr_nailpistol_mag)));
};

// How long a shot sends its slide back (frame 1; the engine draws it running back, then home: vr_nailslide.cpp): the
// first third of vr_nailpistol_slide_cycle, a frame at least (the edge the client sees).
float() VR_NailPistol_SlideBack =
{
    return max(0.014, max(0, cvar_hget(cvarh_vr_nailpistol_slide_cycle)) / 3);
};

// The re-rack: a slide locked back closed by a magazine with rounds (`e` the gun's holder, or an armed grunt's prop).
// Its sound on a channel of its own (CHAN_AUTO): on the hand's it was cut off by the next sound there and lost under the
// magazine's seating (his note 2026-10-30, "an audible sound feedback"); the file is the auto pump's recorded click and
// slam (make_nailpistol_sounds.py), its slam landing as the drawn slide arrives home.
void(entity e, float xHand) VR_NailPistol_Rack =
{
    sound(e, CHAN_AUTO, "vr/nailpistol_rack.wav", 1, ATTN_NORM);
    vr_np_racks++;
    if(cvar_hget(cvarh_vr_debug_shots))
    {
        dprint(sprintf("nailpistol: re-racked, hand %g (%s), reload mode %g\n", xHand, e.classname,
            VR_Reload_ModeOf(WID_NAILPISTOL)));
    }
};

// An armed grunt's nail pistol prop (vr_armedgrunt.qc VR_AG_ShootProp) fired: its slide back a moment.
void(entity p) VR_NailPistol_PropShot =
{
    p.vr_np_slide = time + VR_NailPistol_SlideBack();
    p.frame = 1;
};

// Its prop's slide each think (VR_AG_PropThink, self the prop): back after a shot, locked back while its clip is out of
// rounds, closed with the rack when it is loaded again.
void() VR_NailPistol_PropFrame =
{
    if(self.weapon != WID_NAILPISTOL)
    {
        return;
    }
    float empty = self.weaponinst && self.weaponinst.wi_clip < 1;
    if(self.vr_np_lock == 2 && !empty)
    {
        VR_NailPistol_Rack(self, cVR_MainHand);
    }
    self.vr_np_lock = empty ? 2 : 1;
    self.frame = (time < self.vr_np_slide || empty) ? 1 : 0;
};

// The weapon cycle's next weapon id from `xWeapon` (+1 or -1): the ids in order, the nail pistol between the super shotgun
// and the nailgun (the nails' slot: weapons.qc W_ChangeWeapon's impulse 4).
float(float xWeapon, float xDir) VR_NailPistol_CycleStep =
{
    if(xDir > 0)
    {
        if(xWeapon == WID_SUPER_SHOTGUN) { return WID_NAILPISTOL; }
        if(xWeapon == WID_NAILPISTOL)    { return WID_NAILGUN; }
    }
    else
    {
        if(xWeapon == WID_NAILGUN)       { return WID_NAILPISTOL; }
        if(xWeapon == WID_NAILPISTOL)    { return WID_SUPER_SHOTGUN; }
    }
    return xWeapon + xDir;
};

// Its lava nail's damage as a multiple of its plain nail's (nplava, his words 2026-11-28 item 19): the nailguns' lava
// nail over their plain nail, Weapon Damage's (vr_dmg_lava_nail over vr_dmg_nail: 15 / 9 to a monster). A player hit
// takes 3/5 of that, as Rogue's lava nails give a player (lavaspike_touch: 9 of its 15).
float(entity xOwner, entity xHit) VR_NailPistol_LavaFactor =
{
    float k = VR_WpnDmg(xOwner, cvarh_vr_dmg_lava_nail, 15) / max(1, VR_WpnDmg(xOwner, cvarh_vr_dmg_nail, 9));
    return xHit.classname == "player" ? k * 0.6 : k;
};

void() VR_Burn_LavaNail; // (vr_burning.qc)
entity(vector org, vector dir) launch_lava_spike; // (rogue_lava_wpn.qc)

float vr_np_lavahits;  // its lava nails into something that takes damage (tests)
float vr_np_lavashots; // its lava nails fired (tests)
float vr_np_lastdmg;   // the last nail's damage before its hit part's factor (tests)

// Its nail's hit (spike_touch's, with its own damage: vr_dmg_nailpistol a player's, 9 a monster's). A lava nail (fired
// with its lava nails: classname "lava_spike", launch_lava_spike's) the nailguns' lava nail's rules: its damage
// VR_NailPistol_LavaFactor times, a lava man unhurt, what it hits set on fire (VR_Burn_LavaNail).
void() VR_NailPistol_SpikeTouch =
{
    float lava = self.classname == "lava_spike";
    if(VR_OwnerSpared(other))
        return;
    if(other.solid == SOLID_TRIGGER)
        return;
    if(self == vr_np_lastnail)
    {
        vr_np_lasthit = self.origin;
        vr_np_lasthitvel = self.velocity;
        vr_np_lasthitat = time;
    }
    if(pointcontents(self.origin) == CONTENT_SKY)
    {
        remove(self);
        return;
    }
    float dmg = VR_WpnDmg(self.owner, cvarh_vr_dmg_nailpistol, 9);
    if(lava)
    {
        dmg = dmg * VR_NailPistol_LavaFactor(self.owner, other);
    }
    VR_Proj_Begin(QVR_PROJ_BOLT, dmg);
    makeforward_mdl(self.angles);
    float bleed = FALSE;
    if(other.takedamage)
    {
        float adjDmg = dmg * vr_proj_factor; // (its part: VR_Proj_Begin)
        vr_np_lastfactor = vr_proj_factor;
        vr_np_lastdmg = dmg;
        if(vr_np_target && other == vr_np_target) { vr_np_hits++; }
        if(lava)
        {
            vr_np_lavahits++;
            VR_Burn_LavaNail(); // VR: yours set it on fire (vr_burning.qc), as the nailguns' lava nails
            if(other.classname == "monster_lava_man")
            {
                adjDmg = 0; // (Rogue's lava nails leave the lava man unhurt: lavaspike_touch)
            }
        }
        if(cvar_hget(cvarh_vr_debug_shots))
        {
            dprint(sprintf("nailpistol: %s hit %s at %v, part x%.2f: %g (health %g)\n", lava ? "lava nail" : "nail",
                other.classname, vr_proj_at, vr_proj_factor, adjDmg, other.health));
        }
        if(adjDmg > 0 && T_Damage(other, self, self.owner, adjDmg))
        {
            spawn_touchblood(adjDmg);
            bleed = TRUE;
        }
        AD_NailPierce(other); // AD support: AD's Nail Piercer (vr_ad_items.qc)
    }
    if(!bleed)
    {
        spike_bullethole();
        WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
        WriteByte(MSG_BROADCAST, TE_SPIKE);
        WriteVec3(MSG_BROADCAST, self.origin);
    }
    VR_Proj_End();
    remove(self);
};

// The angle between two directions (any lengths), in degrees.
float(vector a, vector b) VR_DegreesBetween =
{
    a = normalize(a);
    b = normalize(b);
    float c = a * b;
    return atan2(vlen(a - b * c), c) * 57.29578;
};

// Its shot from `xHand` of self (a player, or an armed grunt: vr_armedgrunt.qc): a nail of its magazine (its clip;
// without reloading, your nails), fast and nearly straight; its punch, flash, kick, buzz and smoke.
void(float xHand) W_FireNailPistol =
{
    if(getCurrentAmmoOrClip(xHand) < 1)
    {
        return;
    }
    makevectors(VRGetWeaponFireRot(xHand));
    float vol = max(0, min(4, cvar_hget(cvarh_vr_nailpistol_volume)));
    // Its shot: our crack and the slide's clack (vr/nailpistol_shot.wav, make_nailpistol_sounds.py) over the super
    // nailgun's punch pitched up (a lighter, smaller gun).
    // Its lava nails (nplava: its ammo button or N, as the nailguns'): the lava nailgun's whoosh over the crack instead.
    float lava = (VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO) && vr_have_lava;
    sound(self, VRGetGunChannel(xHand), "vr/nailpistol_shot.wav", vol, ATTN_NORM);
    if(lava) { sound_pitch(self, CHAN_AUTO, "weapons/rocket1i.wav", vol * 0.6, ATTN_NORM, 125 + crandom() * 4); }
    else     { sound_pitch(self, CHAN_AUTO, "weapons/spike2.wav", vol * 0.7, ATTN_NORM, 135 + crandom() * 4); }
    delAmmoOrClipAndUpdateCounter(xHand, lava ? AID_LAVA_NAILS : AID_NAILS, 1);

    float k = max(0, cvar_hget(cvarh_vr_nailpistol_spread)) * 0.0174533; // (radians: small, its tangent)
    vector dir = normalize(v_forward + (v_right * crandom() + v_up * crandom()) * k);
    entity newmis = lava ? launch_lava_spike(VRGetMuzzlePos(xHand), dir) : launch_spike(VRGetMuzzlePos(xHand), dir);
    if(lava) { vr_np_lavashots++; }
    VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
    newmis.touch = VR_NailPistol_SpikeTouch;
    newmis.velocity = dir * max(100, cvar_hget(cvarh_vr_nailpistol_speed));
    vector carried = vrProjectileVelocity(xHand, VR_PROJK_FAST); // (the hand's and yours, as the other projectiles')
    newmis.velocity += carried;
    if(!lava)
    {
        VR_Burn_NailLaunched(newmis); // VR: through a torch's flame, a lava nail (vr_burning.qc)
    }

    self.effects = self.effects | EF_MUZZLEFLASH;
    self.punchangle_x = -1;
    VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp; slot 36's Recoil, Flash)
    VRGunHaptic(xHand, 0.06, 160, 0.85);
    particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);

    if(self.flags & FL_CLIENT)
    {
        // The slide sent back (frame 1) for a moment, the wisp of smoke after the string (VR_NailPistol_PlayerFrame).
        float heat = VR_IMPL_SELECT(xHand, self.vr_np_heat2, self.vr_np_heat);
        float since = time - VR_IMPL_SELECT(xHand, self.vr_np_heat_at2, self.vr_np_heat_at);
        heat = max(0, heat - since * 4) + 1;
        float until = time + VR_NailPistol_SlideBack();
        if(xHand == cVR_OffHand)
        {
            self.vr_np_slide2 = until;
            self.vr_np_heat2 = heat;
            self.vr_np_heat_at2 = time;
            self.vr_np_smoke2 = time + 0.3;
        }
        else
        {
            self.vr_np_slide = until;
            self.vr_np_heat = heat;
            self.vr_np_heat_at = time;
            self.vr_np_smoke = time + 0.3;
        }
        VRSetWeaponFrame(xHand, 1);
        vr_np_shots++;
        vr_np_lastnail = newmis;
        vr_np_lastfrom = newmis.origin;
        vr_np_lastfwd = VRGetWeaponFireRotFwd(xHand);
        vr_np_lasthitat = 0;
    }
    if(cvar_hget(cvarh_vr_debug_shots))
    {
        dprint(sprintf("nailpistol: hand %g fired from %v at %v, %g left\n", xHand, VRGetMuzzlePos(xHand),
            newmis.velocity, getCurrentAmmoOrClip(xHand)));
        // How far off the shot line (the red laser) it left, and what of that the carried velocity made.
        vector fwd = VRGetWeaponFireRotFwd(xHand);
        dprint(sprintf("nailpistol: off the shot line %g deg (spread %g deg); carried %v (hand %v m/s, you %v)\n",
            VR_DegreesBetween(newmis.velocity, fwd), VR_DegreesBetween(dir, fwd), carried, VRGetHandVel(xHand),
            self.velocity));
    }
};

// W_AttackImpl's: the trigger pulled (time past its cooldown). Semi-automatic: a new pull fires once (or clicks dry,
// once), then nothing until the trigger is let go (VR_NailPistol_PlayerFrame re-arms it).
void(float xHand, float xAttackFinished, float* xOutAttackFinished) VR_NailPistol_Attack =
{
    float rearm = VR_IMPL_SELECT(xHand, self.vr_np_rearm2, self.vr_np_rearm);
    if(cvar_hget(cvarh_vr_debug_shots) >= 2)
    {
        dprint(sprintf("nailpistol: the trigger, hand %g, re-arm %g\n", xHand, rearm));
    }
    // (Hasted, full auto while it has a round: VR_Haste_FullAuto; empty, still a click a pull.)
    if(rearm && !(VR_Haste_FullAuto(self) && W_CheckNoAmmo(xHand)))
    {
        return;
    }
    if(xHand == cVR_OffHand) { self.vr_np_rearm2 = TRUE; } else { self.vr_np_rearm = TRUE; }
    // A magazine just seated and the slide not yet racked closed (vr_nailpistol_slide_delay): nothing happens.
    if(cvar_hget(cvarh_vr_nailpistol_slide_delay) > 0 && VR_IMPL_SELECT(xHand, self.vr_np_lock2, self.vr_np_lock) == 2 &&
       !VR_NailPistol_Empty(xHand))
    {
        return;
    }
    float cool = max(0.02, cvar_hget(cvarh_vr_nailpistol_cooldown));
    if(!W_CheckNoAmmo(xHand))
    {
        sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
        VRGunHaptic(xHand, 0.02, 200, 0.3);
        *xOutAttackFinished = time + cool;
        vr_np_dry++;
        if(cvar_hget(cvarh_vr_debug_shots))
        {
            dprint(sprintf("nailpistol: dry click, hand %g\n", xHand));
        }
        return;
    }
    self.show_hostile = time + 1;
    VR_Stealth_Shot(self, WID_NAILPISTOL); // QVR: heard by its loudness (vr_stealth.qc)
    RuneApplyBlackNoise(self);
    SuperDamageSound();
    W_FireNailPistol(xHand);
    *xOutAttackFinished = time + RuneApplyHell(cool, self);
};

// Whether the nail pistol in `xHand` of self has no round to fire: its magazine empty or out (its slide locks back).
float(float xHand) VR_NailPistol_Empty =
{
    if(VRIsWeaponReloadingEnabledFor(self, xHand))
    {
        return VRGetWeaponClip(xHand) < 1 || (VR_Reload_ImmersiveFor(WID_NAILPISTOL) && self.ishuman && !VR_FlatPlay(self) &&
               (VRGetWeaponFlags(xHand) & QVR_WPNFLAG_NOMAG));
    }
    return getCurrentAmmoCount(xHand) < 1;
};

void(float xHand) VR_NailPistol_HandFrame =
{
    if(VRGetWeapon(xHand) != WID_NAILPISTOL)
    {
        if(xHand == cVR_OffHand) { self.vr_np_rearm2 = FALSE; self.vr_np_smoke2 = 0; self.vr_np_lock2 = 0; }
        else                     { self.vr_np_rearm = FALSE; self.vr_np_smoke = 0; self.vr_np_lock = 0; }
        return;
    }
    if(!VRGetFireButtonPressed(xHand))
    {
        if(xHand == cVR_OffHand) { self.vr_np_rearm2 = FALSE; } else { self.vr_np_rearm = FALSE; }
    }
    // The slide: sent back a moment by a shot, locked back while empty (frame 1; the engine draws it travelling back and
    // home: vr_nailslide.cpp, vr_nailpistol_slide_travel and _cycle). Locked back, then rounds in (a new magazine): it
    // closes by itself, with the rack (no hand racks it).
    // A magazine seated: the slide waits vr_nailpistol_slide_delay s (still locked back, no shot), then racks closed.
    float empty = VR_NailPistol_Empty(xHand);
    float waiting = FALSE;
    if(VR_IMPL_SELECT(xHand, self.vr_np_lock2, self.vr_np_lock) == 2 && !empty)
    {
        float seat = VR_IMPL_SELECT(xHand, self.vr_np_seat2, self.vr_np_seat);
        if(seat <= 0)
        {
            seat = time + max(0, cvar_hget(cvarh_vr_nailpistol_slide_delay));
            if(xHand == cVR_OffHand) { self.vr_np_seat2 = seat; } else { self.vr_np_seat = seat; }
        }
        if(time >= seat)
        {
            VR_NailPistol_Rack(self, xHand);
            if(xHand == cVR_OffHand) { self.vr_np_seat2 = 0; } else { self.vr_np_seat = 0; }
        }
        else
        {
            waiting = TRUE;
        }
    }
    else if(empty)
    {
        if(xHand == cVR_OffHand) { self.vr_np_seat2 = 0; } else { self.vr_np_seat = 0; }
    }
    if(xHand == cVR_OffHand) { self.vr_np_lock2 = (empty || waiting) ? 2 : 1; } else { self.vr_np_lock = (empty || waiting) ? 2 : 1; }
    float back = (time < VR_IMPL_SELECT(xHand, self.vr_np_slide2, self.vr_np_slide) || empty || waiting);
    VRSetWeaponFrame(xHand, back ? 1 : 0);
    // (Its smoke after shots comes out of its side vents now: the engine's, vr_gunfx.cpp ventSmoke, vr_nailpistol_smoke.
    // The muzzle's random wisp that was here is gone: the author's note of 2026-10-30, "too random".)
    float at = VR_IMPL_SELECT(xHand, self.vr_np_smoke2, self.vr_np_smoke);
    if(at > 0 && time >= at)
    {
        if(xHand == cVR_OffHand) { self.vr_np_smoke2 = 0; } else { self.vr_np_smoke = 0; }
    }
};

// Every player frame (client.qc PlayerPreThink, self the player).
void() VR_NailPistol_PlayerFrame =
{
    VR_NailPistol_HandFrame(cVR_MainHand);
    VR_NailPistol_HandFrame(cVR_OffHand);
};

/*QUAKED weapon_nailpistol (0 .5 .8) (-16 -16 0) (16 16 32)
Quake VR's nail pistol: one-handed, semi-automatic, a 12-round magazine in its grip fed from your nails. Picked up as the
other weapons are (with 24 nails); its own model lies there (no classic pickup model).
*/
void() weapon_nailpistol =
{
    impl_weapon_item("progs/v_nailpistol.mdl", WID_NAILPISTOL);
};
