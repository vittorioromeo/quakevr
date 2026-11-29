//
//
//
// ----------------------------------------------------------------------------
// Immersive reloading (vr_reload_mode 3; docs/vr-port/RELOAD.md)
// ----------------------------------------------------------------------------
//
// The guns that load by hand (VR_Reload_ManualFor: the shotgun so far) take their rounds from the ammo pouch on the front
// of the belt: a hand gripping at it (the engine's hotspot QVR_HS_AMMO_POUCH) takes a round for the gun in the OTHER hand
// (a shell; with vr_reload_shell_pairs, two taped together), its ammo leaving the reserve at once; held within
// the gun's load point's radius of its loading port (the engine's .loadportpos, .offloadportpos: as drawn) it goes into
// the gun's magazine (its record: it stays with the gun). Let go of at the pouch (or at a holster, or the trigger pressed,
// as any carried pickup) it goes back into the reserve; let go of anywhere else it drops, a physics prop that can be taken
// again by hand or force grab, until the cap of rounds lying about (vr_reload_loose_max) or its time
// (vr_reload_loose_time) takes it: then it is lost. One in a hand at a level's end is refunded.
// Everything is the server's (each player's own pouch and rounds); the client only reports where the pouch and the port
// are. Holster, button and flick reloads skip the hand-loaded guns in this mode (VRTryReloadWeapon); the others keep the
// hip holsters' reload.
//
// The super shotgun (phase 2b, vr_reload_ssg_break): its fired shells stay in its barrels (QVR_WPNFLAG_SSG_SPENT); broken
// open (by the flick, or by both hands prying it: the front hand pushing the barrels down against the back hand, which
// the engine sends as the flick: vr_flick.cpp), it
// throws them out, and any live ones as rounds to take again, and stays open (QVR_WPNFLAG_SSG_OPEN; drawn open, it
// can't fire: a dry click). Open, its chambers take the pouch's taped pair (always a pair for it) at its load point (the
// breech face, as drawn open); a pair with one chamber free loads one and keeps the other in the hand (as the shotgun's).
// It closes by the flick again (vr_reload_ssg_close_flick), the front hand lifting the barrels back (the reverse pry:
// vr_reload_ssg_close_pry), or by itself once both chambers are loaded (vr_reload_ssg_close_auto).
//
// Magazines (phase 2: the nailgun, the super nailgun, the thunderbolt; VR_Reload_UsesMag): the gun's magazine is its
// record's (.wi_clip: what the attached magazine holds); none attached is the weapon flag QVR_WPNFLAG_NOMAG (it travels with
// the gun as its flags do; the clients draw the attached one: vr_view.cpp setupMagazines). The pouch gives a magazine for
// the other hand's gun holding min(its size, the reserve); one whose top meets the gun's well (the two radii)
// seats if the gun has none; if it has one, only a bump seats it (the hands meeting at vr_reload_bump_speed: the old one
// knocked out, flying). A seated one comes out by the gun's controller's B/Y (vr_reload_eject_button), by a hit anywhere on
// it, or by the other hand gripping it (the gun's second two-handed grip, beside its own) and pulling it off hard, snapping
// the wrist or moving the hands apart (vr_reload_pull_*: a gentle pull only holds it, as a foregrip). The engine sends the
// attached magazine's shape as drawn (.magbox*: a box, held or carried), which the grips and hits test. However the gun
// is held (by its handle in either hand, or carried anywhere on it), its magazine works the same. Out, it keeps its count: a round as the shells are (taken again, force grabbed, refunded at
// the pouch, lost to the caps).
//
// Front-loaded launchers (vr_reload_front; the author's note vrfiringrange_2026-10-07_22-18-57): the grenade launcher,
// the proximity launcher and the rocket launcher (VR_Reload_IsFront) take a round at a time at the muzzle, up to their
// magazine (4): the pouch gives a grenade, a proximity grenade or a rocket for the launcher in the other hand (in the
// launcher's other ammo mode, the mission pack's multi-grenade or multi-rocket: its ammo), a round of its own
// (.vr_ammo_front: the launcher it fits; make_rounds.py's models). Butt first: its butt (VR_Reload_RoundRef) at the
// muzzle's load point, lying within vr_reload_front_angle degrees of the barrel, nose out (a proximity grenade, a ball,
// any way round); held the wrong way round, a dull tap. It slides in as a shell does (vr_collectfx.cpp, back along the
// barrel). Loose (thrown, dropped, lying on a table and the launcher brought to it) as the shells by contact. Lying
// about, a shot or a blast sets it off (VR_GrenShot: the launcher's grenade's blast); dropped or thrown it doesn't.

// (.vr_ammo_aid, .vr_ammo_count, .vr_ammo_front, .vr_ammo_born: vr_fields.qc)
.float vr_ammo_wid;      // a magazine: the gun it fits (WID_*; 0 a shell)
.float vr_ammo_cap;      // and the rounds it holds full (VR_Reload_SetModel; the engine sends how full it is: its loot beam)
.float vr_ammo_fresh;    // a magazine just pulled out of its gun (or dropped, knocked out; the super shotgun's live shells
                         // thrown out): it goes in again only once it has left the well
.float vr_ammo_fresh_at;   // and when it came out (vr_reload_eject_cooldown),
.entity vr_ammo_fresh_from; // and whose gun it came out of (only that player's own load points keep it fresh)
.float vr_ammo_ejected_hand; // (.vr_ammo_ejected_by: vr_fields.qc) and his hand that held the gun
.float vr_ammo_pass;     // a loose round passing through the guns of a player to their load points (VR_Reload_LooseFrame;
                         // the engine's vr_box3d.cpp reachSkips): the hands (1 off, 2 main) of
.entity vr_ammo_passer;  // that player
.float vr_ammo_passing;  // a player's hands whose guns some loose round passes through (1 off, 2 main)
.float vr_mag_pull;      // a player's hands holding the attached magazine of the other hand's gun (1 off, 2 main)
.float vr_reload_sec;    // and its hands' B/Y last frame (1 off, 2 main)
.float vr_mag_pull_apart0; // how far apart the hands were as the off hand took hold of the magazine (the pull)
.float vr_mag_pull_apart1; // the main hand's
.float vr_mag_seated0;     // when the off hand's gun last had a magazine seated (no hit knocks it out just after)
.float vr_mag_seated1;     // the main hand's gun's
// (A hand that just seated the magazine it held and still grips: the hand slot's VR_HOLD_MAGREHOLD.) It holds it at
                         // once, no fresh grip needed (VR_Reload_MagFrame; the author's note: pulled out, put back in
                         // without letting go, it wouldn't pull out again). Only with vr_reload_mag_release 0: by
                         // default the magazine leaves the hand as it seats (a hand moving on to the foregrip still
                         // gripping would pull it straight back out), a fresh grip pulls it out
// What a player's pouch gives (VR_Reload_PlayerFrame): its ammo (AID_*; 0 none yet: shells) and, for a magazine, the gun
// it is for (WID_*; 0 shells): the last gun held whose ammo the pouch has (any shotgun: shells; a nailgun, a super nailgun,
// a thunderbolt: its magazine), kept while the hands hold nothing of the kind (empty, a melee weapon). And for the
// clients (STAT_QVR_POUCHKIND, STAT_QVR_POUCHCOUNT): what it shows (1 shells, 2 nailgun magazines, 3 super nailgun
// magazines, 4 cells, 5 rockets, 6 grenades, 7 proximity grenades; 0 none; 8 more: skin 1, the lava nails, plasma, the
// multi-rockets, the heavy revolver's blue slug shells) and how many of that ammo are left.
.float vr_pouch_aid;
.float vr_pouch_wid;
.float vr_pouch_front;   // (a launcher's round: the launcher; 0 none)
.float vr_pouch_slug;    // (shells for the heavy revolver: its blue slugs, the pouch's kind 1 + 8; FALSE the shotguns' red)
.float vr_pouch_kind;
.float vr_pouch_count;
.float vr_pouch_kind2;  // (ammomags: the pouch's left half, the other kind of a gun whose ammo follows its rounds; 0 none)
.float vr_pouch_count2;
.float vr_ammomag;      // (ammomags: the hands whose guns' ammo follows the rounds loaded: 1 off, 2 main; their buttons hidden)
.float vr_ammo_smoke;    // a spent thunderbolt cell (or lava nails' magazine): when it stops smoking (vr_reload_battery_smoke_time; 0 not smoking)
.float vr_ammo_puffs;    // and the wisps it has given off, since (for the log)
.float vr_ammo_smoke_from;
.float vr_ammo_tink;     // its last knock's sound
.float vr_ammo_full;     // the full gun's tap given (until it leaves the port)
.float vr_reload_at;     // a player's hands at the ammo pouch last frame (1 off, 2 main)
.float vr_reload_tried;  // and those whose grip press there was used
.float vr_ssg_flick;     // a player's hands' flick reload bits last frame (1 off, 2 main: the super shotgun's flick)
.float vr_ssg_toggled;   // when the player's off hand's super shotgun was last broken open or closed
.float vr_ssg_toggled_main; // and the main hand's (each its own: two of them flicked at once both toggle)
.float vr_ssg_pry;       // and the other hand's (the pry or the lift, sent so by the engine), as each gun hand saw them
.float vr_ssg_sec;       // and its B/Y
// (Both hands on a super shotgun, the two-handed hold until the other hand lets go: that hand's slot VR_HOLD_SSGGRIP.)
.float vr_ssg_loaded;    // when a shell last went into a super shotgun of the player's (its hand drawing back is no hit)
.float vr_ssg_fired;     // when a super shotgun of the player's last fired (the log: how soon after it it broke open)

string VR_RELOAD_SHELL = "progs/vr_shell_live.mdl";
string VR_RELOAD_PAIR = "progs/vr_shell_pair.mdl";
string VR_RELOAD_CLASS = "vr_ammo_shell";
string VR_RELOAD_MAGCLASS = "vr_ammo_mag";
float vr_reload_by_pouch; // (VR_Reload_SeatMagInto's log: a magazine from the pouch, not a loose one: VR_Reload_PouchFrame)
// (VR_RELOAD_FRONTCLASS, VR_RELOAD_ROCKET, VR_RELOAD_GRENADE, VR_RELOAD_PROX: vr_grenade.qc, before this)
void(entity xPlayer, string xKind, float xHand, string xDetail) VR_Anim_Event; // the animation recorder's (vr_motion.qc)

void() VR_Reload_Precache =
{
    precache_model(VR_RELOAD_SHELL);
    precache_model(VR_RELOAD_PAIR);
    precache_model("progs/vr_mag_nail.mdl"); // the magazines (make_mags.py)
    precache_model("progs/vr_mag_snail.mdl");
    precache_model("progs/vr_mag_light.mdl");
    precache_model("progs/vr_mag_npistol.mdl"); // the nail pistol's (make_nailpistol_mags.py)
    precache_model(VR_RELOAD_ROCKET); // the launchers' rounds (make_rounds.py)
    precache_model(VR_RELOAD_GRENADE);
    precache_model(VR_RELOAD_MULTI);
    precache_model(VR_RELOAD_PROX);
    precache_sound("vr/reload_mag_in.wav");  // a magazine seated
    precache_sound("vr/reload_mag_out.wav"); // and released
    precache_sound("vr/reload_pouch.wav");    // a round taken from the pouch, or put back
    precache_sound("vr/reload_shell_in.wav");   // a shell pushed into the port: three takes (recorded,
    precache_sound("vr/reload_shell_in_2.wav"); // make_reload_shell_sounds.py), one picked at random per insert
    precache_sound("vr/reload_shell_in_3.wav");
    precache_sound("vr/reload_empty.wav");    // the pouch found empty
    precache_sound("vr/reload_blocked.wav");  // a shell held to a full shotgun: the gate won't open
    precache_sound("vr/reload_full.wav");     // the last shell in: the tube full
    precache_sound("vr/pack_full.wav");       // a box put away while full up of it (vr_carry.qc VR_Carry_FullCue)
    precache_sound("vr/reload_ssg_open.wav");  // the super shotgun broken open (make_reload_ssg_sounds.py),
    precache_sound("vr/reload_ssg_eject.wav"); // its shells thrown out (make_sounds.py),
    precache_sound("vr/reload_ssg_close.wav"); // and snapped shut
    precache_sound("gunclick.wav");            // fired open: the dry click
    precache_sound("vr/shell_tink1.wav");     // a round knocking about (the spent shells' tinks)
    precache_sound("vr/shell_tink2.wav");
    precache_sound("vr/shell_tink3.wav");
};

// ----------------------------------------------------------------------------
// The mode

// Whether immersive reloading is on (and reloading at all: Weapon Mode Immersive).
// Of any gun: the global mode, or a gun's own override (Per-Weapon Reload Overrides): the pouch, its furniture.
float() VR_Reload_Immersive =
{
    return VR_Reload_BestMode() == QVR_RELOADMODE_IMMERSIVE && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
};

// The same of the gun `xWeapon` alone (its own mode, else the global).
float(float xWeapon) VR_Reload_ImmersiveFor =
{
    return VR_Reload_ModeOf(xWeapon) == QVR_RELOADMODE_IMMERSIVE && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
};

// The same of the gun `xWeapon` of record `xInst` (AD support: the Widowmaker's and the Plasma Gun's own modes).
float(float xWeapon, entity xInst) VR_Reload_ImmersiveForInst =
{
    return VR_Reload_ModeOfInst(xWeapon, xInst) == QVR_RELOADMODE_IMMERSIVE && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
};

// Whether `xWeapon` takes magazines (immersive reloading's phase 2).
float(float xWeapon) VR_Reload_UsesMag =
{
    return xWeapon == WID_NAILGUN || xWeapon == WID_SUPER_NAILGUN || xWeapon == WID_LIGHTNING || xWeapon == WID_NAILPISTOL;
};

// Whether `xWeapon` is a launcher loaded at the muzzle (vr_reload_front).
float(float xWeapon) VR_Reload_IsFront =
{
    return (xWeapon == WID_GRENADE_LAUNCHER || xWeapon == WID_PROXIMITY_GUN || xWeapon == WID_ROCKET_LAUNCHER) &&
           cvar_hget(cvarh_vr_reload_front);
};

// Whether `xWeapon` (its record `xInst`: world, not known) loads by hand (immersive reloading): no holster, button or
// flick reload for it.
float(float xWeapon, entity xInst) VR_Reload_ManualForInst =
{
    // (AD support: the Widowmaker's tube loads a handful at a time at its port, as the shotgun's: never broken open.)
    return VR_Reload_ImmersiveForInst(xWeapon, xInst) && (xWeapon == WID_SHOTGUN || VR_Reload_UsesMag(xWeapon) ||
        xWeapon == WID_REVOLVER || // (its cylinder swung out, a shell at a time: vr_revolver.qc)
        VR_Reload_IsFront(xWeapon) || (xWeapon == WID_SUPER_SHOTGUN && (AD_Widowmaker(xInst) || cvar_hget(cvarh_vr_reload_ssg_break))));
};

// The same of a weapon whose record isn't known (a plain one: not the Widowmaker).
float(float xWeapon) VR_Reload_ManualFor =
{
    return VR_Reload_ManualForInst(xWeapon, world);
};

// Whether the gun in `xHand` of `p` is on a flat-screen procedural reload now (vr_flatreload.qc, flatprocreload: the
// other hand takes rounds from the pouch and puts them in by this file's own paths).
float(entity p, float xHand) VR_FlatReload_ProcIn;
// Set around a flat-screen procedural reload's take (VR_FlatReload_ProcTake): VR_Reload_Take gives without the headset's
// Immersive mode.
float vr_flatreload_proc_go;

// The same of the weapon `p` holds in `xHand`.
// (A flat-screen player's only while its procedural reload runs, flatprocreload: else his guns reload at the hips,
// vr_flatreload.qc.)
float(entity p, float xHand) VR_Reload_ManualInHand =
{
    if(VR_FlatPlay(p))
    {
        return VR_FlatReload_ProcIn(p, xHand);
    }
    return VR_Reload_ManualForInst(VRGetEntWeapon(p, xHand), VRGetEntWeaponInst(p, xHand));
};

// Whether the gun in `xHand` of `p` breaks open after its shots in flat-screen play (vr_flatreload.qc, vr_flat_ssg_break).
float(entity p, float xHand) VR_FlatReload_SsgBreaks;

// Whether the gun in `xHand` of `p` is a super shotgun broken open (phase 2b: it can't fire; it loads by hand; flat-screen
// play: a reload closes it).
float(entity p, float xHand) VR_Reload_SsgIsOpen =
{
    return VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && (VR_Reload_ManualInHand(p, xHand) || VR_FlatReload_SsgBreaks(p, xHand)) &&
           (VRGetEntWeaponFlags(p, xHand) & QVR_WPNFLAG_SSG_OPEN) && !AD_WidowmakerIn(p, xHand);
};

// Whether the gun in `xHand` of `p` is a super shotgun that breaks open to load (immersive; not the Widowmaker).
float(entity p, float xHand) VR_Reload_SsgBreaks =
{
    return VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && VR_Reload_ManualInHand(p, xHand) && !AD_WidowmakerIn(p, xHand);
};

// How many spent shells the super shotgun with flags `xFlags` has in its barrels.
float(float xFlags) VR_Reload_SsgSpentOf =
{
    return floor((xFlags & QVR_WPNFLAG_SSG_SPENT) / QVR_WPNFLAG_SSG_SPENT_ONE);
};

// The super shotgun in `xHand` of self fired `xCount` barrels (W_FireSuperShotgun, W_FireShotgun): with immersive
// reloading their shells stay in, spent (thrown out as it is broken open; flat-screen play: by itself, vr_flatreload.qc).
void(float xHand, float xCount) VR_Reload_SsgFired =
{
    if(!VR_Reload_SsgBreaks(self, xHand) && !VR_FlatReload_SsgBreaks(self, xHand))
    {
        return;
    }
    float f = VRGetEntWeaponFlags(self, xHand);
    float spent = min(2, VR_Reload_SsgSpentOf(f) + xCount);
    VRSetEntWeaponFlags(self, xHand, (f - (f & QVR_WPNFLAG_SSG_SPENT)) | (spent * QVR_WPNFLAG_SSG_SPENT_ONE));
    self.vr_ssg_fired = time;
};

// The magazine's model for guns `xWeapon`.
string(float xWeapon) VR_Reload_MagModel =
{
    if(xWeapon == WID_SUPER_NAILGUN)
    {
        return "progs/vr_mag_snail.mdl";
    }
    if(xWeapon == WID_LIGHTNING)
    {
        return "progs/vr_mag_light.mdl";
    }
    if(xWeapon == WID_NAILPISTOL)
    {
        return "progs/vr_mag_npistol.mdl"; // (make_nailpistol_mags.py)
    }
    return "progs/vr_mag_nail.mdl";
};

// Whether the gun `p` holds in `xHand` (by its handle, or carried anywhere on it: QVR_WPNFLAG_FOREGRIP_CARRIED; the author:
// a gun is a gun however it is held) takes magazines (immersive) and has one in.
float(entity p, float xHand) VR_Reload_MagIn =
{
    float w = VRGetEntWeapon(p, xHand);
    float f = VRGetEntWeaponFlags(p, xHand);
    return p.ishuman && !VR_FlatPlay(p) && VR_Reload_ImmersiveForInst(w, VRGetEntWeaponInst(p, xHand)) && VR_Reload_UsesMag(w) &&
           !(f & QVR_WPNFLAG_NOMAG);
};

// The ammo whose rounds the pouch gives for the gun `p` holds in `xHand` (by its handle or carried), if it loads by hand;
// else -1.
float(entity p, float xHand) VR_Reload_AmmoFor =
{
    float w = VRGetEntWeapon(p, xHand);
    if(!p.ishuman || !VR_Reload_ManualInHand(p, xHand))
    {
        return -1;
    }
    return WeaponIdToAmmoId(w, VRGetEntWeaponFlags(p, xHand));
};

// ----------------------------------------------------------------------------
// The ammo follows the rounds loaded (ammomags, his words 2026-11-28, kit fb1127n words_1128b item 18): with immersive
// reloading in the headset, a gun with two ammo kinds (the nailguns' lava nails, the launchers' multi-rounds, the
// thunderbolt's plasma, the nail pistol's lava nails) fires the kind of magazine or round loaded in it: no ammo button
// (ToggleSecondaryAmmo refuses; the engine hides the buttons: vr_view.cpp ammoButtonHidden), the pouch split in two
// halves (the basic kind on its right, the other on its left: VR_Reload_PouchKind, VR_Reload_PlayerFrame), and no mixed
// loads: a launcher's tube takes the other kind only once empty (VR_Reload_GunTakesAid). Flat-screen play keeps N
// (VR_FlatReload_AmmoSwitch); the simple and off reload modes keep the buttons.

void(float xHand) W_SetCurrentAmmoFor; // (weapons.qc)
float(float xHand) VR_HasOtherAmmo;    // (weapons.qc: its button's other ammo is in this game)

// Whether the gun `p` holds in `xHand` fires the kind of round loaded in it (above): a player's in the headset, loaded by
// hand (immersive), with another ammo in this game.
float(entity p, float xHand) VR_Reload_AmmoByMag =
{
    if(!p.ishuman || VR_FlatPlay(p) || !VR_Reload_ManualInHand(p, xHand))
    {
        return FALSE;
    }
    entity was = self;
    self = p;
    float other = VR_HasOtherAmmo(xHand);
    self = was;
    return other;
};

// The ammo of the gun in `xHand` of `p` with its basic kind (`xAdvanced` FALSE) or its other one.
float(entity p, float xHand, float xAdvanced) VR_Reload_KindAid =
{
    float f = VRGetEntWeaponFlags(p, xHand);
    f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
    return WeaponIdToAmmoId(VRGetEntWeapon(p, xHand), xAdvanced ? f | QVR_WPNFLAG_USE_SECONDARY_AMMO : f);
};

// Whether the gun in `xHand` of `p` takes rounds of `xAid` (a magazine's: its gun's, checked by the callers): its own
// kind; with VR_Reload_AmmoByMag its other kind too, a magazine gun's whole (none in: its callers), a launcher's tube only
// while it is empty (no mixed loads: `vr_reload_mixed` TRUE when refused for that).
float vr_reload_mixed;
float(entity p, float xHand, float xAid) VR_Reload_GunTakesAid =
{
    vr_reload_mixed = FALSE;
    float own = VR_Reload_AmmoFor(p, xHand);
    if(own < 0)
    {
        return FALSE;
    }
    if(own == xAid)
    {
        return TRUE;
    }
    if(!VR_Reload_AmmoByMag(p, xHand) || (VR_Reload_KindAid(p, xHand, FALSE) != xAid && VR_Reload_KindAid(p, xHand, TRUE) != xAid))
    {
        return FALSE;
    }
    if(!VR_Reload_UsesMag(VRGetEntWeapon(p, xHand)) && VRGetEntWeaponClip(p, xHand) > 0)
    {
        vr_reload_mixed = TRUE; // (rounds of the other kind in its tube: fire or eject them first)
        return FALSE;
    }
    return TRUE;
};

void(string xWhat) VR_Reload_Log;

// The gun in `xHand` of self takes the kind of the round `xAid` just going in (VR_Reload_SeatMagInto, VR_Reload_LoadInto):
// its ammo flag set to that kind, its model and the HUD's ammo with it (as the ammo button did).
void(float xHand, float xAid) VR_Reload_TakeKind =
{
    if(VR_Reload_AmmoFor(self, xHand) == xAid || !VR_Reload_AmmoByMag(self, xHand))
    {
        return;
    }
    float adv = VR_Reload_KindAid(self, xHand, TRUE) == xAid;
    if(!adv && VR_Reload_KindAid(self, xHand, FALSE) != xAid)
    {
        return;
    }
    float f = VRGetEntWeaponFlags(self, xHand);
    f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
    VRSetEntWeaponFlags(self, xHand, adv ? f | QVR_WPNFLAG_USE_SECONDARY_AMMO : f);
    W_SetCurrentAmmoFor(xHand);
    VR_Reload_Log(sprintf("hand %g's gun takes the round's kind: it fires %s now", xHand, adv ? "its other ammo" :
        "its own ammo")); // (vr_ammomags_test.qc)
};

// Whether `xPoint` is in the left half of the ammo pouch of `p` (its +y: the other kinds' half), else its right (the basic
// kind's).
float(entity p, vector xPoint) VR_Reload_PouchLeftHalf =
{
    return (xPoint - p.ammopouchpos) * p.ammopouchy > 0;
};

// The magazine attached to the gun in `xHand` of `p`, as the client draws it (the engine's .magbox*: a box, its middle and
// half-axes, the first from the middle up to its feed end; held or carried; none from a bot or before the first move).
float(entity p, float xHand) VR_Reload_HasMagBox =
{
    return VR_HAND_FIELD(p, xHand, magboxx, offmagboxx) != '0 0 0';
};

vector(entity p, float xHand) VR_Reload_MagBoxPos =
{
    return VR_HAND_FIELD(p, xHand, magboxpos, offmagboxpos);
};

// Its first half-axis: from its middle up to its feed end (its length's half).
vector(entity p, float xHand) VR_Reload_MagBoxUp =
{
    return VR_HAND_FIELD(p, xHand, magboxx, offmagboxx);
};

// How far `xPoint` is from that magazine (0 inside it); without its box, from the gun's well (its top).
float(entity p, float xHand, vector xPoint) VR_Reload_MagDist =
{
    if(!VR_Reload_HasMagBox(p, xHand))
    {
        return vlen(xPoint - VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos));
    }
    vector c = VR_Reload_MagBoxPos(p, xHand);
    vector d = xPoint - c;
    vector nearest = c;
    for(float i = 0; i < 3; i++)
    {
        vector a = i == 0 ? VR_HAND_FIELD(p, xHand, magboxx, offmagboxx)
                 : i == 1 ? VR_HAND_FIELD(p, xHand, magboxy, offmagboxy)
                          : VR_HAND_FIELD(p, xHand, magboxz, offmagboxz);
        float len2 = a * a;
        if(len2 > 0)
        {
            nearest = nearest + a * max(-1, min(1, (d * a) / len2));
        }
    }
    return vlen(xPoint - nearest);
};

// How near the line from `xFrom` to `xTo` comes to that magazine (sampled every unit or so).
float(entity p, float xHand, vector xFrom, vector xTo) VR_Reload_MagLineDist =
{
    float n = max(1, min(24, ceil(vlen(xTo - xFrom))));
    float best = 999999;
    for(float i = 0; i <= n; i++)
    {
        best = min(best, VR_Reload_MagDist(p, xHand, xFrom + (xTo - xFrom) * (i / n)));
    }
    return best;
};

// ----------------------------------------------------------------------------
// Feedback (Weapons > Reloading: Haptics, Sounds)

void(entity p, float xHand, float xDuration, float xFrequency, float xAmplitude) VR_Reload_Haptic =
{
    float k = cvar_hget(cvarh_vr_reload_haptics);
    if(!p.ishuman || k <= 0)
    {
        return;
    }
    entity oldSelf = self;
    self = p;
    haptic(xHand, 0.0, xDuration, xFrequency, min(1, xAmplitude * k));
    self = oldSelf;
};

void(entity e, float xChannel, string xSample, float xVolume) VR_Reload_Sound =
{
    float v = xVolume * cvar_hget(cvarh_vr_reload_volume);
    if(v > 0)
    {
        VR_SoundVaried(e, xChannel, xSample, min(1, v), ATTN_NORM);
    }
};

// The shell pushed into the port (VR_Reload_Load): one of the three takes at random, so a tube filled shell by shell
// does not repeat itself.
string() VR_Reload_ShellInSound =
{
    float k = floor(random() * 3);
    return k < 1 ? "vr/reload_shell_in.wav" : (k < 2 ? "vr/reload_shell_in_2.wav" : "vr/reload_shell_in_3.wav");
};

// The second shell of two pushed in at once (VR_Reload_ShellsIn): its own take, a touch quieter and higher, on any free
// channel (the first's is still sounding), from what took them.
void() VR_Reload_SecondShellThink =
{
    float v = self.cnt * cvar_hget(cvarh_vr_reload_volume);
    if(self.owner && v > 0)
    {
        sound_pitch(self.owner, CHAN_AUTO, VR_Reload_ShellInSound(), min(1, v), ATTN_NORM, 103 + crandom() * 3);
        if(cvar_hget(cvarh_vr_reload_debug))
        {
            dprint(sprintf("reload: the second shell's sound (%.2f volume)\n", v));
        }
    }
    remove(self);
};

// `n` shells pushed into what `e` holds at once (`xChannel` its gun's): the insert's sound, and with two or more (the
// starter shotgun's taped pairs, the Widowmaker's handful, the super shotgun's two chambers) a second one 70-90 ms
// later, so two shells are heard going in (author's note 2026-10-20). One shell: one sound, as ever.
void(entity e, float xChannel, float n) VR_Reload_ShellsIn =
{
    VR_Reload_Sound(e, xChannel, VR_Reload_ShellInSound(), 1);
    if(n < 2)
    {
        return;
    }
    entity s = spawn();
    s.classname = "vr_reload_shell2";
    s.owner = e;
    s.cnt = 0.8 + random() * 0.15;
    s.think = VR_Reload_SecondShellThink;
    s.nextthink = time + 0.07 + random() * 0.02;
};

void(string xWhat) VR_Reload_Log =
{
    if(cvar_hget(cvarh_vr_reload_debug))
    {
        dprint(sprintf("reload: %s\n", xWhat));
    }
};

// The reserve changed: the ammo counters (the hands' screens, the HUD).
void(entity p) VR_Reload_AmmoChanged =
{
    entity oldSelf = self;
    self = p;
    W_SetCurrentAmmo();
    self = oldSelf;
};

// ----------------------------------------------------------------------------
// The rounds

float(entity e) VR_Reload_IsRound =
{
    return e.classname == VR_RELOAD_CLASS || e.classname == VR_RELOAD_MAGCLASS || e.classname == VR_RELOAD_FRONTCLASS;
};

// An empty magazine (any gun's): as a spent enemy gun, never force grabbed, no grab sparkles (VR_EnemyGun_DepletedSkipped).
float(entity e) VR_Reload_MagEmpty =
{
    return e.classname == VR_RELOAD_MAGCLASS && e.vr_ammo_count <= 0;
};

// Every round lying about or held (shells, then magazines, then the launchers'): the next after `xFrom` (world: the
// first), world at the end.
entity(entity xFrom) VR_Reload_NextRound =
{
    entity e = world;
    if(xFrom == world || xFrom.classname == VR_RELOAD_CLASS)
    {
        e = find(xFrom, classname, VR_RELOAD_CLASS);
        if(e)
        {
            return e;
        }
        xFrom = world;
    }
    if(xFrom == world || xFrom.classname == VR_RELOAD_MAGCLASS)
    {
        e = find(xFrom, classname, VR_RELOAD_MAGCLASS);
        if(e)
        {
            return e;
        }
        xFrom = world;
    }
    return find(xFrom, classname, VR_RELOAD_FRONTCLASS);
};

// "a shell", "2 shells", "a magazine of 24": for the log.
string(entity r) VR_Reload_Desc =
{
    if(r.vr_ammo_wid)
    {
        return sprintf("a magazine of %g", r.vr_ammo_count);
    }
    if(r.vr_ammo_front == WID_ROCKET_LAUNCHER)
    {
        return r.vr_ammo_aid == AID_MULTI_ROCKETS ? "a multi-rocket" : "a rocket";
    }
    if(r.vr_ammo_front == WID_GRENADE_LAUNCHER)
    {
        return r.vr_ammo_aid == AID_MULTI_ROCKETS ? "a multi-grenade" : "a grenade";
    }
    if(r.vr_ammo_front == WID_PROXIMITY_GUN)
    {
        return "a proximity grenade";
    }
    return r.vr_ammo_count >= 2 ? "2 shells" : "a shell";
};

// Whether `xHand` of `p` is at the ammo pouch (immersive reloading).
float(entity p, float xHand) VR_Reload_AtPouch =
{
    return VR_Reload_Immersive() &&
           VR_HAND_FIELD(p, xHand, mainhand_hotspot, offhand_hotspot) == QVR_HS_AMMO_POUCH;
};

// A nail magazine's frame by the rounds in it (make_mags.py emptied_frames, make_nailpistol_mags.py): 0 its top two
// nails showing, 1 the upper one alone (one round left), 2 none (empty); the cell has one frame. The entity's frame goes
// to the clients and into saves as any entity's (vr_view.cpp magFrame picks the same for the seated and pouch ones).
float(float xWeapon, float xCount) VR_Reload_MagNailFrame =
{
    if(xWeapon != WID_NAILGUN && xWeapon != WID_SUPER_NAILGUN && xWeapon != WID_NAILPISTOL)
    {
        return 0;
    }
    if(xCount >= 2)
    {
        return 0;
    }
    if(xCount >= 1)
    {
        return 1;
    }
    return 2;
};

// A round's look: a single shell, the taped pair, its gun's magazine (its frame by the rounds in it), or a launcher's
// round (its own model, drawn at Size 1: the projectiles' models keep their sizes).
void(entity r) VR_Reload_SetModel =
{
    if(r.vr_ammo_front)
    {
        setmodel(r, r.vr_ammo_front == WID_ROCKET_LAUNCHER ? VR_RELOAD_ROCKET :
            VR_HandGrenade_Model(r.vr_ammo_front == WID_PROXIMITY_GUN, r.vr_ammo_aid == AID_MULTI_ROCKETS));
        setsize(r, drawnbounds(r, 0), drawnbounds(r, 1));
        return;
    }
    if(r.vr_ammo_wid)
    {
        setmodel(r, VR_Reload_MagModel(r.vr_ammo_wid));
        r.frame = VR_Reload_MagNailFrame(r.vr_ammo_wid, r.vr_ammo_count);
        r.vr_ammo_cap = WeaponIdToBaseClipSize(r.vr_ammo_wid); // (how full it is, for its loot beam: vr_lootbeams.cpp)
        float k = propvalue(r, "size"); // (its prop slot's Size, as drawn: the model's own bounds were twice the drawn magazine)
        if(k <= 0)
        {
            k = 1;
        }
        setsize(r, modelbounds(r, 0) * k, modelbounds(r, 1) * k);
        return;
    }
    setmodel(r, r.vr_ammo_count >= 2 ? VR_RELOAD_PAIR : VR_RELOAD_SHELL);
    vector lo = modelbounds(r, 0);
    vector hi = modelbounds(r, 1);
    setsize(r, lo * 1.25, hi * 1.25); // (its prop slot's Size: as the spent shells are drawn)
};

// Whether `r` is a spent magazine (taken out empty): it never goes back into the pouch, nor is taken as a pickup (the
// author's note vrfiringrange_2026-10-08_00-01-10: let go of at the pouch, it falls).
float(entity r) VR_Reload_IsSpentMag =
{
    return r.vr_ammo_wid && r.vr_ammo_count <= 0;
};

// Whether the reserve of `p` has room for what `r` holds.
float(entity p, entity r) VR_Reload_RefundFits =
{
    return VR_AmmoUtil_GetAmmoCountByAmmoId(p, r.vr_ammo_aid) + r.vr_ammo_count <= VR_MaxAmmo(p, r.vr_ammo_aid);
};

// Back into the reserve of `p` (a hand let go of it at the pouch, or took it as a pickup): TRUE if it fit (and it is
// gone), FALSE if the reserve is full or it is a spent magazine (it stays). A magazine gives its rounds back.
float(entity p, entity r, float xHand) VR_Reload_Refund =
{
    if(VR_Reload_IsSpentMag(r))
    {
        VR_Reload_Log(sprintf("%s is spent: not back in the pouch, it falls (hand %g)", VR_Reload_Desc(r), xHand));
        return FALSE;
    }
    if(!VR_Reload_RefundFits(p, r))
    {
        VR_Reload_Haptic(p, xHand, 0.12, 30, 0.8);
        VR_Reload_Log("the pouch is full: the round stays out");
        return FALSE;
    }
    VR_AmmoUtil_AddAmmoCountByAmmoId(p, r.vr_ammo_aid, r.vr_ammo_count);
    VR_Reload_AmmoChanged(p);
    if(r.carry_player != world)
    {
        VR_Hand_Release(r.carry_player, xHand, "reload");
        r.carry_player = world;
    }
    VR_Reload_Sound(p, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.6);
    VR_Reload_Haptic(p, xHand, 0.08, 90, 0.6);
    VR_Reload_Log(sprintf("%s back in the pouch (hand %g): %g left", VR_Reload_Desc(r), xHand,
        VR_AmmoUtil_GetAmmoCountByAmmoId(p, r.vr_ammo_aid)));
    remove(r);
    return TRUE;
};

// Its pickup (carry_use: a hand let go of it at a holster, the trigger pressed while holding it, a touch without
// vr_carry): back into the reserve, if it fits. self is the round, other the player.
void() VR_Reload_RoundUse =
{
    if(other.classname != "player" || !other.ishuman)
    {
        return;
    }
    VR_Reload_Refund(other, self, self.handtouch_hand);
};

// Box3D's hardest hit of a frame: the spent shells' tink (a magazine's knocks are the engine's metal), at most every
// 0.12 s.
void(float xSpeed) VR_Reload_Impact =
{
    if(self.vr_ammo_wid || self.vr_ammo_front || xSpeed < 0.6 || time < self.vr_ammo_tink + 0.12)
    {
        return;
    }
    self.vr_ammo_tink = time;
    float k = floor(random() * 3);
    sound(self, CHAN_AUTO, k < 1 ? "vr/shell_tink1.wav" : (k < 2 ? "vr/shell_tink2.wav" : "vr/shell_tink3.wav"),
        min(1, (0.25 + xSpeed * 0.15) * cvar_hget(cvarh_vr_reload_volume)), ATTN_STATIC);
};

// Gone for good (faded, or made room for another): its ammo lost.
void(entity r, string xWhy) VR_Reload_Lose =
{
    VR_Reload_Log(sprintf("%s lost (%s)", VR_Reload_Desc(r), xWhy));
    remove(r);
};

vector(entity r) VR_Reload_MagRef;

// A thunderbolt cell (`p`'s gun in `xHand`, `r` the cell) making or breaking contact (the author's note
// vrfiringrange_2026-10-07_22-14-04: it is a battery): vr_reload_battery_sparks sparks at the gun's well (its seat), or at
// the cell's top without the client's well.
void(entity p, float xHand, entity r, string xHow) VR_Reload_CellSparks =
{
    float n = cvar_hget(cvarh_vr_reload_battery_sparks);
    if(n <= 0 || r.vr_ammo_wid != WID_LIGHTNING)
    {
        return;
    }
    vector at = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
    if(vlen(at - VRGetEntHandPos(p, xHand)) > 64)
    {
        at = VR_Reload_MagRef(r);
    }
    particle2(at, '0 0 0', QVR_PARTICLE_PRESET_CONTACTSPARKS, n);
    VR_Reload_Log(sprintf("the cell's contact sparks (%s): %g", xHow, n));
};

// What a spent magazine that smokes is called in the log: a thunderbolt cell, or a magazine of lava nails (the author's
// note vrfiringrange_2026-10-08_00-00-42: they smoke as the cells do).
string(entity r) VR_Reload_SmokerName =
{
    return r.vr_ammo_wid == WID_LIGHTNING ? "cell" : "lava nail magazine";
};

// A spent thunderbolt cell or magazine of lava nails (taken out empty) smokes for vr_reload_battery_smoke_time (the
// author's notes vrfiringrange_2026-10-07_22-14-33, 2026-10-08_00-00-42), held or lying about: a wisp off its top every
// tenth of a second, thinning out.
void(entity r) VR_Reload_CellSpent =
{
    float t = cvar_hget(cvarh_vr_reload_battery_smoke_time);
    if(!(r.vr_ammo_wid == WID_LIGHTNING || (r.vr_ammo_wid && r.vr_ammo_aid == AID_LAVA_NAILS)) || r.vr_ammo_count > 0 ||
       t <= 0)
    {
        return;
    }
    r.vr_ammo_smoke = time + t;
    r.vr_ammo_puffs = 0;
    r.vr_ammo_smoke_from = time;
    r.nextthink = time + 0.05;
    VR_Reload_Log(sprintf("a spent %s smoking for %g s", VR_Reload_SmokerName(r), t));
};

void(entity r) VR_Reload_CellSmoke =
{
    if(!r.vr_ammo_smoke)
    {
        return;
    }
    float t = max(0.1, cvar_hget(cvarh_vr_reload_battery_smoke_time));
    if(time >= r.vr_ammo_smoke)
    {
        VR_Reload_Log(sprintf("the spent %s stopped smoking after %.1f s: %g wisps%s", VR_Reload_SmokerName(r),
            time - r.vr_ammo_smoke_from, r.vr_ammo_puffs, r.carry_player != world ? " (held)" : ""));
        r.vr_ammo_smoke = 0;
        return;
    }
    if(random() < 0.35 + 0.65 * (r.vr_ammo_smoke - time) / t)
    {
        particle2(VR_Reload_MagRef(r), '0 0 0', QVR_PARTICLE_PRESET_BATTERYSMOKE, 1);
        r.vr_ammo_puffs = r.vr_ammo_puffs + 1;
    }
};

// Held or flying its time waits; lying about past vr_reload_loose_time it fades away over two seconds. A spent cell
// smokes meanwhile (VR_Reload_CellSmoke: thinks every tenth of a second while it does).
void() VR_Reload_RoundThink =
{
    VR_Reload_CellSmoke(self);
    if(self.vr_shootnade)
    {
        VR_GrenShot_Update(self); // (a launcher's round: shots meet it lying about, not in a hand)
    }
    float life = cvar_hget(cvarh_vr_reload_loose_time);
    if(self.carry_player != world || (!(self.flags & FL_ONGROUND) && vlen(self.velocity) > 1))
    {
        self.vr_ammo_born = time;
    }
    if(self.carry_player != world || life <= 0 || time < self.vr_ammo_born + life)
    {
        self.alpha = 0;
        self.nextthink = time + ((self.vr_ammo_smoke || self.vr_shootnade) ? 0.1 : 0.25);
        return;
    }
    if(!self.alpha)
    {
        self.alpha = 1;
    }
    self.alpha = self.alpha - 0.05;
    if(self.alpha <= 0.05)
    {
        VR_Reload_Lose(self, "faded away");
        return;
    }
    self.nextthink = time + 0.1;
};

// Room for one more under vr_reload_loose_max: the rounds (shells, magazines) lying about longest go first (never one in
// a hand).
void() VR_Reload_MakeRoom =
{
    float most = max(1, cvar_hget(cvarh_vr_reload_loose_max));
    float n = 0;
    entity e = VR_Reload_NextRound(world);
    while(e)
    {
        if(e.carry_player == world)
        {
            n++;
        }
        e = VR_Reload_NextRound(e);
    }
    while(n >= most)
    {
        entity oldest = world;
        e = VR_Reload_NextRound(world);
        while(e)
        {
            if(e.carry_player == world && (oldest == world || e.vr_ammo_born < oldest.vr_ammo_born))
            {
                oldest = e;
            }
            e = VR_Reload_NextRound(e);
        }
        if(oldest == world)
        {
            return;
        }
        VR_Reload_Lose(oldest, "too many lying about");
        n--;
    }
};

// A launcher's round set off (VR_GrenShot_SetOff; self): let go of if a hand holds it, no longer a round, the launcher's
// grenade's blast (its owner's: who set it off).
void() VR_Reload_RoundBoom =
{
    entity p = self.carry_player;
    if(p != world)
    {
        VR_Hand_Release(p, p.mainhand_held == self ? cVR_MainHand : cVR_OffHand, "reload");
        self.carry_player = world;
    }
    VR_Reload_Log(sprintf("%s set off at %v (%s's)", VR_Reload_Desc(self), self.origin, self.owner.classname));
    self.classname = "vr_ammo_spent"; // (no longer a round: VR_Reload_NextRound; nor taken while it goes off)
    self.flags = self.flags - (self.flags & (FL_FORCEGRABBABLE | FL_EASYHANDTOUCH));
    self.handtouch = SUB_Null;
    self.carry_use = SUB_Null;
    self.movetype = MOVETYPE_NONE;
    self.velocity = '0 0 0';
    GrenadeExplode();
};

// A new round of `xCount` of ammo `xAid` at `xOrg` (`xWid`: a magazine for that gun; 0 a shell; vr_reload_make_front, set
// just before: a launcher's round for that launcher; the grenade and proximity launchers': the pouch grenade,
// VR_HandGrenade_Make): a carried thing (taken, thrown, force grabbed; a rigid body loose).
float vr_reload_make_front;
entity(float xWid, float xAid, float xCount, vector xOrg, vector xAngles) VR_Reload_MakeRound =
{
    float front = vr_reload_make_front;
    vr_reload_make_front = 0;
    VR_Reload_MakeRoom();
    if(front == WID_GRENADE_LAUNCHER || front == WID_PROXIMITY_GUN)
    {
        // The grenade launchers' rounds are the back pouch's grenades (vr_grenade.qc, "One grenade from either pouch"):
        // armed by their pin, or loaded while unarmed.
        return VR_HandGrenade_Make(world, front, xAid, xOrg, xAngles);
    }
    entity r = spawn();
    r.classname = xWid ? VR_RELOAD_MAGCLASS : (front ? VR_RELOAD_FRONTCLASS : VR_RELOAD_CLASS);
    r.vr_ammo_wid = xWid;
    r.vr_ammo_front = front;
    r.vr_ammo_aid = xAid;
    r.vr_ammo_count = xCount;
    VR_Reload_SetModel(r);
    r.skin = (xWid && (xAid == AID_LAVA_NAILS || xAid == AID_PLASMA)) ? 1 : 0; // (the lava nails' and plasma's look)
    if(front && xAid == AID_MULTI_ROCKETS)
    {
        r.skin = 1; // (the multi-rocket's: the grenades are VR_HandGrenade_Make's)
    }
    setorigin(r, xOrg);
    r.angles = xAngles;
    r.movetype = MOVETYPE_TOSS;
    r.solid = SOLID_NOT_BUT_TOUCHABLE;
    r.flags = r.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
    r.handtouch = VR_Reload_RoundUse; // (VR_Carry_Setup keeps it as carry_use: its pickup)
    if(xWid)
    {
        // A magazine is a light prop (the author's note 2026-11-02 01:00: "behave consistently as if they were throwing
        // light props onto enemies"): thrown hard it hits as any thrown prop does (VR_Carry_Throw, forcegrabbable_touch:
        // VR_Thrown_Damage, its Throw Damage x in props.txt; flung, VR_Prop_Flung). Not in a throw until thrown.
        r.touch = forcegrabbable_touch;
        r.throwhit = QVR_THROWHIT_HIT;
    }
    else
    {
        r.touch = SUB_Null;
        r.throwhit = QVR_THROWHIT_NEVER_HIT; // (a shell or a launcher's round thrown hurts nothing)
    }
    r.owner = world;
    SetThrownWeaponDealDamage(r, FALSE);
    SetThrownWeaponDisappearOnHit(r, FALSE);
    VR_Carry_Setup(r);
    r.vr_impact = VR_Reload_Impact;
    r.vr_ammo_born = time;
    r.think = VR_Reload_RoundThink;
    r.nextthink = time + 0.25;
    if(front)
    {
        // Lying about, a shot, a strong blow or a blast sets it off: the launcher's grenade's blast (VR_GrenShot).
        r.vr_ammo_boom = VR_Reload_RoundBoom;
        VR_GrenShot_Make(r);
        VR_GrenShot_Update(r);
        r.nextthink = time + 0.1;
    }
    return r;
};

// ----------------------------------------------------------------------------
// Magazines in and out

// The round `r` just out of the gun of `p` (ejected, pulled, knocked out, thrown out of the breech): not back in by
// contact until it has left (VR_Reload_FreshLeft).
void(entity r, entity p) VR_Reload_MarkFresh =
{
    r.vr_ammo_fresh = TRUE;
    r.vr_ammo_fresh_at = time;
    r.vr_ammo_fresh_from = p;
};

// The angles of the magazine seated in the gun in `xHand` of `p` as drawn (the engine's .magbox*: its first half-axis up
// to its feed end, the round's +z; across it the round's x, along the gun: make_mags.py's mounts, the super nailgun's
// across the other way), for the round that comes out of it (the author's note vrfiringrange_2026-10-09_12-34-55: the
// super nailgun's fell out flat, not as it sat); without its box, the hand's.
vector(entity p, float xHand) VR_Reload_SeatedMagAngles =
{
    if(!VR_Reload_HasMagBox(p, xHand))
    {
        return VRGetEntHandRot(p, xHand);
    }
    vector up = normalize(VR_Reload_MagBoxUp(p, xHand));
    vector fwd = VR_HAND_FIELD(p, xHand, magboxy, offmagboxy);
    if(VRGetEntWeapon(p, xHand) != WID_SUPER_NAILGUN)
    {
        fwd = -fwd;
    }
    fwd = normalize(fwd - up * (fwd * up));
    if(fwd == '0 0 0' || up == '0 0 0')
    {
        return VRGetEntHandRot(p, xHand);
    }
    vector a = vectoangles(fwd); // (a model's pitch: up positive)
    makevectors('-1 0 0' * a_x + '0 1 0' * a_y);
    a_z = atan2(up * v_right, up * v_up) * 57.29578;
    return a;
};

// The way out of the well of the gun in `xHand` of `p` (from the magazine's feed end to its foot, as drawn); without its
// box, down from the hand.
vector(entity p, float xHand) VR_Reload_MagOutWay =
{
    if(VR_Reload_HasMagBox(p, xHand))
    {
        return -normalize(VR_Reload_MagBoxUp(p, xHand));
    }
    makevectors(VRGetEntHandRot(p, xHand));
    return -v_up;
};

// The magazine `r` out of the gun in `xHand` of `p`, flying free at `xVel` (units/s).
void(entity p, float xHand, entity r, vector xVel) VR_Reload_MagFly =
{
    r.velocity = xVel;
    r.vr_ammo_ejected_by = p; // (falling into his pouch, it's collected: VR_Reload_PouchCatchFrame)
    r.vr_ammo_ejected_hand = xHand;
    VR_Reload_MarkFresh(r, p); // (not back in by contact until it has left the wells: VR_Reload_LooseFrame)
    r.avelocity = '0 0 1' * (crandom() * 200) + '1 0 0' * (crandom() * 300);
    r.flags = r.flags - (r.flags & FL_ONGROUND);
};

// The gun in `xHand` of `p` (a magazine gun, one in) lets its magazine go: a round of what it held, where its well is
// (the gun's angles), flying at `xVel` (units/s); the gun empty, no magazine (QVR_WPNFLAG_NOMAG). `xInto`: a hand of `p`
// that takes it at once (the pull), -1 none. The magazine.
entity(entity p, float xHand, vector xVel, float xInto, string xHow) VR_Reload_Eject =
{
    float w = VRGetEntWeapon(p, xHand);
    float f = VRGetEntWeaponFlags(p, xHand);
    float n = VRGetEntWeaponClip(p, xHand);
    vector well = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
    if(VR_Reload_HasMagBox(p, xHand))
    {
        well = VR_Reload_MagBoxPos(p, xHand); // (where it was: its middle, the round's origin)
    }
    if(vlen(well - VRGetEntHandPos(p, xHand)) > 64)
    {
        well = VRGetEntHandPos(p, xHand); // (no port reported: a bot's, a test's)
    }
    vector seatedAs = VR_Reload_SeatedMagAngles(p, xHand);
    entity r = VR_Reload_MakeRound(w, WeaponIdToAmmoId(w, f), n, well, seatedAs);
    VRSetEntWeaponClip(p, xHand, 0);
    VRSetEntWeaponFlags(p, xHand, f | QVR_WPNFLAG_NOMAG);
    VR_Reload_AmmoChanged(p);
    VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_mag_out.wav", 1);
    VR_Reload_Haptic(p, xHand, 0.06, 120, 0.7);
    if(xInto >= 0)
    {
        vr_carry_quiet = TRUE;
        VR_Carry_Start(p, xInto, r);
        vr_carry_quiet = FALSE;
        VR_Reload_MarkFresh(r, p);
        VR_Reload_Haptic(p, xInto, 0.1, 90, 0.8);
    }
    else
    {
        VR_Reload_MagFly(p, xHand, r, xVel);
    }
    string how = "";
    if(VR_Reload_HasMagBox(p, xHand) && cvar_hget(cvarh_vr_reload_debug) >= 1)
    {
        // (Its feed end along the seated one's, and the hand's way's: 1 the same.)
        vector seatedUp = normalize(VR_Reload_MagBoxUp(p, xHand));
        float asSeated = VR_Reload_RoundAxis(r) * seatedUp;
        r.angles = VRGetEntHandRot(p, xHand);
        float asHand = VR_Reload_RoundAxis(r) * seatedUp;
        r.angles = seatedAs;
        if(cvar_hget(cvarh_vr_reload_debug) >= 2)
        {
            makevectors(VRGetEntHandRot(p, xHand));
            vector aim = v_forward;
            makevectors('-1 0 0' * seatedAs_x + '0 1 0' * seatedAs_y + '0 0 1' * seatedAs_z);
            dprint(sprintf("reload: seated %v, the hand %v: its front along the hand's aim %.2f\n", seatedAs,
                VRGetEntHandRot(p, xHand), v_forward * aim));
        }
        how = sprintf(": its feed end along the seated one's %.2f (the hand's way %.2f), out at %.0f u/s (%.0f up), %.2f "
            "along the way out of the well", asSeated, asHand, vlen(xVel), xVel_z, normalize(xVel) *
            VR_Reload_MagOutWay(p, xHand));
    }
    VR_Anim_Event(p, "mag_out", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
    VR_Reload_Log(sprintf("%s out of the gun (hand %g, %s)%s", VR_Reload_Desc(r), xHand, xHow, how));
    VR_Reload_CellSparks(p, xHand, r, "taken out");
    VR_Reload_CellSpent(r);
    return r;
};

// ----------------------------------------------------------------------------
// The nail pistol's magazine sliding out of the grip (its eject button; archive/ROUND24.md, "Magazines sliding home and out")
//
// Out of the gun's count at once (the clip, the flag, the sound: as ever), but the magazine only goes free after
// vr_nailpistol_mag_eject_time: meanwhile it is rounds held here, and each client draws it sliding out of the gun in that
// hand, through the gun as drawn that frame (STAT_QVR_MAGOUT; vr_view.cpp MagSlide, its box sent slid). Then a round at
// that box: its velocity out along the grip's line at vr_nailpistol_mag_eject_speed plus vr_nailpistol_mag_eject_hand of
// the hand's. The gun gone from the hand, the player dead, a new magazine seated: let go there and then.

.float vr_mag_out;        // the hands whose gun's magazine is sliding out (1 off, 2 main: STAT_QVR_MAGOUT)
.float vr_mag_out_at0;    // the off hand's: when it goes free,
.float vr_mag_out_at1;    // the main hand's
.float vr_mag_out_n0;     // the rounds in it,
.float vr_mag_out_n1;
.float vr_mag_out_aid0;   // its ammo (AID_*),
.float vr_mag_out_aid1;
.entity vr_mag_out_inst0; // the gun's record
.entity vr_mag_out_inst1;
float vr_reload_out_hand_most = 0.45; // of the pop: the most the hand's velocity adds (still mostly outward, even against it)
entity vr_reload_out_r;       // (the tests': the last one let go, its way out, the velocity given, the hand's velocity)
vector vr_reload_out_at;
vector vr_reload_out_way;
vector vr_reload_out_vel;
vector vr_reload_out_hand;

// What it flies at, out along `xOut` (unit), from the gun in `xHand` of `p`.
vector(entity p, float xHand, vector xOut) VR_Reload_MagOutVel =
{
    float pop = max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_speed));
    vector hand = VRGetEntHandVel(p, xHand) * VRMetersToUnits() * max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_hand));
    float most = pop * vr_reload_out_hand_most;
    if(vlen(hand) > most)
    {
        hand = normalize(hand) * most;
    }
    return xOut * pop + hand;
};

// The magazine sliding out of the gun in `xHand` of `p` goes free (none: nothing).
void(entity p, float xHand, string xHow) VR_Reload_MagOutRelease =
{
    float bit = xHand == cVR_MainHand ? 2 : 1;
    if(!(p.vr_mag_out & bit))
    {
        return;
    }
    p.vr_mag_out = p.vr_mag_out - bit;
    // (The gun still there, its box says where it has slid to; else from the hand.)
    vector at = VRGetEntHandPos(p, xHand);
    vector as = VRGetEntHandRot(p, xHand);
    makevectors(as);
    vector way = -v_up;
    if(VRGetEntWeaponInst(p, xHand) == VR_HAND_FIELD(p, xHand, vr_mag_out_inst1, vr_mag_out_inst0) &&
       VR_Reload_HasMagBox(p, xHand) && vlen(VR_Reload_MagBoxPos(p, xHand) - at) <= 64)
    {
        at = VR_Reload_MagBoxPos(p, xHand);
        as = VR_Reload_SeatedMagAngles(p, xHand);
        way = -normalize(VR_Reload_MagBoxUp(p, xHand));
    }
    entity r = VR_Reload_MakeRound(WID_NAILPISTOL, VR_HAND_FIELD(p, xHand, vr_mag_out_aid1, vr_mag_out_aid0),
        VR_HAND_FIELD(p, xHand, vr_mag_out_n1, vr_mag_out_n0), at, as);
    vector vel = VR_Reload_MagOutVel(p, xHand, way);
    VR_Reload_MagFly(p, xHand, r, vel);
    vr_reload_out_r = r;
    vr_reload_out_at = at;
    vr_reload_out_way = way;
    vr_reload_out_vel = vel;
    vr_reload_out_hand = VRGetEntHandVel(p, xHand) * VRMetersToUnits();
    VR_Anim_Event(p, "mag_out", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
    VR_Reload_Log(sprintf("%s out of the gun (hand %g, %s): out along its way at %.0f u/s, %.0f u/s in all", VR_Reload_Desc(r), xHand,
        xHow, vel * way, vlen(vel)));
    VR_Reload_CellSpent(r);
};

// Its eject button: out of the gun's count now, sliding out of the grip (vr_nailpistol_mag_eject_time 0: free at once).
void(entity p, float xHand, string xHow) VR_Reload_MagOutStart =
{
    float bit = xHand == cVR_MainHand ? 2 : 1;
    float f = VRGetEntWeaponFlags(p, xHand);
    float n = VRGetEntWeaponClip(p, xHand);
    float aid = WeaponIdToAmmoId(VRGetEntWeapon(p, xHand), f);
    float at = time + max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_time));
    if(xHand == cVR_MainHand)
    {
        p.vr_mag_out_at1 = at;
        p.vr_mag_out_n1 = n;
        p.vr_mag_out_aid1 = aid;
        p.vr_mag_out_inst1 = VRGetEntWeaponInst(p, xHand);
    }
    else
    {
        p.vr_mag_out_at0 = at;
        p.vr_mag_out_n0 = n;
        p.vr_mag_out_aid0 = aid;
        p.vr_mag_out_inst0 = VRGetEntWeaponInst(p, xHand);
    }
    p.vr_mag_out = p.vr_mag_out | bit;
    VRSetEntWeaponClip(p, xHand, 0);
    VRSetEntWeaponFlags(p, xHand, f | QVR_WPNFLAG_NOMAG);
    VR_Reload_AmmoChanged(p);
    VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_mag_out.wav", 1);
    VR_Reload_Haptic(p, xHand, 0.06, 120, 0.7);
    if(at <= time)
    {
        VR_Reload_MagOutRelease(p, xHand, xHow);
    }
};

// The magazine of the gun in `xHand` of `p` let out (its eject button; flat-screen play's empty gun, vr_flatreload.qc): out
// of its well, falling with the hand's own speed and a push of `xPush` (units/s) the way the well faces (the nailgun's and
// the thunderbolt's down under the gun, the super nailgun's out of its side and a little down; never up). The nail
// pistol's slides out of the grip first, then pops on out (the way the grip points: its own vr_nailpistol_mag_eject_*).
void(entity p, float xHand, float xPush, string xHow) VR_Reload_EjectOut =
{
    if(VRGetEntWeapon(p, xHand) == WID_NAILPISTOL)
    {
        VR_Reload_MagOutStart(p, xHand, xHow);
        return;
    }
    vector out = VR_Reload_MagOutWay(p, xHand);
    out_z = min(-0.35, out_z);
    VR_Reload_Eject(p, xHand, VRGetEntHandVel(p, xHand) * VRMetersToUnits() + normalize(out) * xPush, -1, xHow);
};

// Every frame, self: those whose time has come go free; so do those whose gun has left the hand or whose player has died.
void() VR_Reload_MagOutFrame =
{
    if(!self.vr_mag_out)
    {
        return;
    }
    for(float h = 0; h < 2; h++)
    {
        float hand = h ? cVR_OffHand : cVR_MainHand;
        if(self.vr_mag_out & (hand == cVR_MainHand ? 2 : 1))
        {
            if(self.health <= 0 || !self.ishuman)
            {
                VR_Reload_MagOutRelease(self, hand, "its player dead");
            }
            else if(VRGetEntWeaponInst(self, hand) != VR_HAND_FIELD(self, hand, vr_mag_out_inst1, vr_mag_out_inst0))
            {
                VR_Reload_MagOutRelease(self, hand, "its gun gone from the hand");
            }
            else if(time >= VR_HAND_FIELD(self, hand, vr_mag_out_at1, vr_mag_out_at0))
            {
                VR_Reload_MagOutRelease(self, hand, "the button");
            }
        }
    }
};

// The magazine `r` seats in the gun in `xGunHand` of self (which has none): the gun's magazine its rounds, the magazine
// gone (from the other hand, `xHeld`; else a loose one: VR_Reload_LooseFrame).
void(float xGunHand, entity r, float xHeld) VR_Reload_SeatMagInto =
{
    float gunHand = xGunHand;
    float xHand = VRGetOtherHand(gunHand);
    VR_Reload_MagOutRelease(self, gunHand, "a new one seated"); // (the last one still sliding out: gone first)
    VR_Reload_TakeKind(gunHand, r.vr_ammo_aid); // (ammomags: a lava nails' magazine makes it fire lava nails)
    // (AD support: a fuller cell than the Plasma Gun holds, a thunderbolt's: it takes its own, the rest back to the pouch.)
    float over = r.vr_ammo_count - VR_ClipSizeIn(self, gunHand);
    if(over > 0)
    {
        r.vr_ammo_count = r.vr_ammo_count - over;
        VR_AmmoUtil_AddAmmoCountByAmmoId(self, r.vr_ammo_aid, over);
    }
    VRSetEntWeaponClip(self, gunHand, r.vr_ammo_count);
    VRSetEntWeaponFlags(self, gunHand, VRGetEntWeaponFlags(self, gunHand) - (VRGetEntWeaponFlags(self, gunHand) &
        QVR_WPNFLAG_NOMAG));
    if(xHeld)
    {
        VR_Hand_Release(self, xHand, "reload");
        r.carry_player = world;
    }
    if(gunHand == cVR_MainHand)
    {
        self.vr_mag_seated1 = time;
    }
    else
    {
        self.vr_mag_seated0 = time;
    }
    VR_Reload_AmmoChanged(self);
    VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_mag_in.wav", 1);
    if(xHeld)
    {
        VR_Reload_Haptic(self, xHand, 0.06, 150, 0.9);
        // (Release Seated Magazine off: the hand still gripping holds it on; on, it lets go: a fresh grip pulls it out.)
        if(!cvar_hget(cvarh_vr_reload_mag_release))
        {
            VR_Hand_Busy(self, xHand, VR_HOLD_MAGREHOLD, world, "seated");
        }
    }
    VR_Reload_Haptic(self, gunHand, 0.1, 60, 0.9);
    VR_Anim_Event(self, "mag_in", gunHand, xHeld ? "held" : "contact"); // (the animation recorder's: vr_animrec.cpp)
    VR_Reload_Log(sprintf("%s seated (hand %g%s): the gun holds %g", VR_Reload_Desc(r), gunHand,
        xHeld ? "" : (vr_reload_by_pouch ? ", from the pouch" : ", a loose one by contact"), r.vr_ammo_count));
    VR_Reload_CellSparks(self, gunHand, r, "seated");
    remove(r);
};

// The magazine `r` held in `xHand` of self seats in the gun in the other hand (which has none).
void(float xHand, entity r) VR_Reload_SeatMag =
{
    VR_Reload_SeatMagInto(VRGetOtherHand(xHand), r, TRUE);
};

// The radius of the load point of the gun `xWeapon` (Weapons > Reloading: vr_reload_port_<gun>_radius).
float(float xWeapon) VR_Reload_PortRadius =
{
    if(xWeapon == WID_SUPER_SHOTGUN)
    {
        return cvar_hget(cvarh_vr_reload_port_sshot_radius);
    }
    if(xWeapon == WID_NAILGUN)
    {
        return cvar_hget(cvarh_vr_reload_port_nail_radius);
    }
    if(xWeapon == WID_SUPER_NAILGUN)
    {
        return cvar_hget(cvarh_vr_reload_port_snail_radius);
    }
    if(xWeapon == WID_LIGHTNING)
    {
        return cvar_hget(cvarh_vr_reload_port_light_radius);
    }
    if(xWeapon == WID_NAILPISTOL)
    {
        return cvar_hget(cvarh_vr_reload_port_npistol_radius);
    }
    if(xWeapon == WID_REVOLVER)
    {
        return cvar_hget(cvarh_vr_reload_port_revolver_radius); // (its cylinder's back face)
    }
    if(xWeapon == WID_GRENADE_LAUNCHER)
    {
        return cvar_hget(cvarh_vr_reload_port_gl_radius);
    }
    if(xWeapon == WID_PROXIMITY_GUN)
    {
        return cvar_hget(cvarh_vr_reload_port_prox_radius);
    }
    if(xWeapon == WID_ROCKET_LAUNCHER)
    {
        return cvar_hget(cvarh_vr_reload_port_rl_radius);
    }
    return cvar_hget(cvarh_vr_reload_port_shot_radius);
};

// The same of the gun `xWeapon` of record `xInst` (AD support: the Widowmaker's port, the Plasma Gun's well: their own).
float(float xWeapon, entity xInst) VR_Reload_PortRadiusOf =
{
    if(xWeapon == WID_SUPER_SHOTGUN && AD_Widowmaker(xInst))
    {
        return cvar_hget(cvarh_vr_reload_port_widow_radius);
    }
    if(xWeapon == WID_LIGHTNING && AD_PlasmaGunInst(xInst))
    {
        return cvar_hget(cvarh_vr_reload_port_adplasma_radius);
    }
    return VR_Reload_PortRadius(xWeapon);
};

// The same of the gun `p` holds in `xHand`.
float(entity p, float xHand) VR_Reload_PortRadiusIn =
{
    return VR_Reload_PortRadiusOf(VRGetEntWeapon(p, xHand), VRGetEntWeaponInst(p, xHand));
};

// A magazine's own radius round its reference point (vr_reload_mag_<kind>_radius; 0: a shell).
float(float xWid) VR_Reload_MagRadius =
{
    if(xWid == WID_NAILGUN)
    {
        return cvar_hget(cvarh_vr_reload_mag_nail_radius);
    }
    if(xWid == WID_SUPER_NAILGUN)
    {
        return cvar_hget(cvarh_vr_reload_mag_snail_radius);
    }
    if(xWid == WID_LIGHTNING)
    {
        return cvar_hget(cvarh_vr_reload_mag_light_radius);
    }
    if(xWid == WID_NAILPISTOL)
    {
        return cvar_hget(cvarh_vr_reload_mag_npistol_radius);
    }
    return 0;
};

// A magazine's reference point in the world: its top, its feed end (make_mags.py: up its +z from its middle, 3.3 the
// nailgun's, 4.7 the super nailgun's, 3.6 the cell's), moved by vr_reload_mag_<kind>_x/y/z, as it is turned and sized
// (its prop slot's Size). The engine draws the same (vr_view.cpp heldRoundRef).
vector(entity r) VR_Reload_MagRef =
{
    float top = 3.3;
    vector off = '0 0 0';
    if(r.vr_ammo_wid == WID_SUPER_NAILGUN)
    {
        top = 4.7;
        off = cvar_hget(cvarh_vr_reload_mag_snail_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_snail_y) * '0 1 0' +
              cvar_hget(cvarh_vr_reload_mag_snail_z) * '0 0 1';
    }
    else if(r.vr_ammo_wid == WID_LIGHTNING)
    {
        top = 3.6;
        off = cvar_hget(cvarh_vr_reload_mag_light_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_light_y) * '0 1 0' +
              cvar_hget(cvarh_vr_reload_mag_light_z) * '0 0 1';
    }
    else if(r.vr_ammo_wid == WID_NAILPISTOL)
    {
        top = 2.76; // (make_nailpistol_mags.py: its body's top; the nails peek 0.3 over it)
        off = cvar_hget(cvarh_vr_reload_mag_npistol_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_npistol_y) * '0 1 0' +
              cvar_hget(cvarh_vr_reload_mag_npistol_z) * '0 0 1';
    }
    else
    {
        off = cvar_hget(cvarh_vr_reload_mag_nail_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_nail_y) * '0 1 0' +
              cvar_hget(cvarh_vr_reload_mag_nail_z) * '0 0 1';
    }
    float k = propvalue(r, "size");
    if(k <= 0)
    {
        k = 1;
    }
    makevectors('-1 0 0' * r.angles_x + '0 1 0' * r.angles_y + '0 0 1' * r.angles_z); // (a model's pitch is the other way)
    return r.origin + (v_forward * off_x - v_right * off_y + v_up * (top + off_z)) * k;
};

// Whether a magazine `r` fits the gun `p` holds in `xHand` by its handle: that gun's, of its ammo.
float(entity p, float xHand, entity r) VR_Reload_MagFits =
{
    return r.vr_ammo_wid && VRGetEntWeapon(p, xHand) == r.vr_ammo_wid &&
           VR_Reload_GunTakesAid(p, xHand, r.vr_ammo_aid);
};

// The magazine `r` in `xHand` of self, its top at the well of the gun in the other hand: seated if the gun has none. A
// gun with one in takes nothing (a dull tap): knock that one out first (VR_Reload_HitFrame: the bump), then seat this one
// (the author: never in one touch). TRUE if it left the hand.
float(float xHand, entity r) VR_Reload_MagAtWell =
{
    float gunHand = VRGetOtherHand(xHand);
    if(!VR_Reload_MagIn(self, gunHand))
    {
        VR_Reload_SeatMag(xHand, r);
        return TRUE;
    }
    if(!r.vr_ammo_full)
    {
        r.vr_ammo_full = TRUE;
        VR_Reload_Haptic(self, xHand, 0.05, 40, 0.5); // (a magazine in already: knock it out)
    }
    return FALSE;
};

// ----------------------------------------------------------------------------
// The pouch

// The pouch's round for the gun `xWeapon` (its flags `xFlags`): its ammo, and `vr_reload_kind_wid` the gun a magazine is
// for (0: shells), `vr_reload_kind_front` the launcher a launcher's round is for (0: none). -1: none (a melee weapon's,
// the launchers' without vr_reload_front: the pouch gives nothing for it).
float vr_reload_kind_wid;
float vr_reload_kind_front;
float vr_reload_kind_slug; // (and TRUE: shells for the heavy revolver, drawn as its blue slugs: skin 1)
float(float xWeapon, float xFlags) VR_Reload_KindOf =
{
    vr_reload_kind_wid = 0;
    vr_reload_kind_front = 0;
    vr_reload_kind_slug = FALSE;
    if(xWeapon == WID_FIST || xWeapon == WID_GRAPPLE)
    {
        return -1;
    }
    float aid = WeaponIdToAmmoId(xWeapon, xFlags);
    if(aid == AID_SHELLS)
    {
        vr_reload_kind_slug = xWeapon == WID_REVOLVER;
        return aid; // (the shotgun, the super shotgun, the grunts' shotgun: shells, by hand into the shotgun)
    }
    if(VR_Reload_UsesMag(xWeapon))
    {
        vr_reload_kind_wid = xWeapon;
        return aid;
    }
    if(VR_Reload_IsFront(xWeapon))
    {
        vr_reload_kind_front = xWeapon; // (its ammo mode's: the rockets, or the multi-rockets)
        return aid;
    }
    return -1;
};

// Whether `xWeapon` held draws on the pouch's cells by a coiled cord (the engine draws it: vr_cellcord.cpp): the laser
// cannon (vr_cellcord_laser), Mjolnir (vr_cellcord_hammer), the Super Axe (vr_cellcord_superaxe).
float(float xWeapon) VR_Reload_Corded =
{
    if(xWeapon == WID_LASER_CANNON)
    {
        return cvar_hget(cvarh_vr_cellcord_laser);
    }
    if(xWeapon == WID_MJOLNIR)
    {
        return cvar_hget(cvarh_vr_cellcord_hammer);
    }
    if(xWeapon == WID_SUPERAXE)
    {
        return cvar_hget(cvarh_vr_cellcord_superaxe);
    }
    return FALSE;
};

float() VR_Reload_PouchNearHand;
float(float xHand) DW_LanceHeld; // (dwell/dw_items.qc)

// Once a player frame (W_Frame, before the hands'): the pouch's last kind from the guns held (the main hand's first),
// and what the clients draw. A weapon held on its cell cord (VR_Reload_Corded) first: the pouch gives and shows cells
// (the lightning gun's), the cord plugged into one.
void() VR_Reload_PlayerFrame =
{
    VR_Reload_MagOutFrame();
    float corded = FALSE;
    if(self.ishuman && VR_Reload_Immersive())
    {
        corded = (VR_Reload_Corded(VRGetEntWeapon(self, cVR_MainHand)) || VR_Reload_Corded(VRGetEntWeapon(self, cVR_OffHand)));
        // Dwell's Crystal Lance as a lance (no magazine: its shots from the pouch's cells, dw_items.qc
        // DW_LanceFedFromPouch), its cord from the butt of its pole (vr_cellcord_lance; dwellweap2).
        corded = (corded || (cvar_hget(cvarh_vr_cellcord_lance) && (DW_LanceHeld(cVR_MainHand) || DW_LanceHeld(cVR_OffHand))));
    }
    if(corded)
    {
        self.vr_pouch_aid = AID_CELLS;
        self.vr_pouch_wid = WID_LIGHTNING;
        self.vr_pouch_front = 0;
        self.vr_pouch_slug = FALSE;
    }
    // (A gun brought to the pouch to reload there first: the pouch shows its rounds. VR_Reload_PouchFrame.)
    float near = corded ? -1 : VR_Reload_PouchNearHand();
    float split = -1; // (ammomags: the hand whose gun's two kinds split the pouch in halves; -1 none)
    for(float h = 0; h < 2 && !corded; h++)
    {
        float hand = h ? cVR_OffHand : cVR_MainHand;
        if(near >= 0)
        {
            hand = h ? VRGetOtherHand(near) : near;
        }
        float f = VRGetEntWeaponFlags(self, hand);
        float byMag = VR_Reload_AmmoByMag(self, hand);
        if(byMag)
        {
            f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO); // (the right half's: its basic kind)
        }
        float aid = VR_Reload_KindOf(VRGetEntWeapon(self, hand), f);
        // (Flat-screen play's procedural reload of that gun too, reloadmuzzle: the pouch shows a launcher's rounds.)
        if(aid >= 0 && self.ishuman && (VR_Reload_Immersive() || VR_FlatReload_ProcIn(self, hand)))
        {
            self.vr_pouch_aid = aid;
            self.vr_pouch_wid = vr_reload_kind_wid;
            self.vr_pouch_front = vr_reload_kind_front;
            self.vr_pouch_slug = vr_reload_kind_slug;
            split = byMag ? hand : -1;
            break;
        }
    }
    if(!self.vr_pouch_aid)
    {
        self.vr_pouch_aid = AID_SHELLS;
        self.vr_pouch_wid = 0;
        self.vr_pouch_front = 0;
        self.vr_pouch_slug = FALSE;
    }
    float w = self.vr_pouch_wid;
    self.vr_pouch_kind = w == WID_NAILGUN ? 2 : (w == WID_SUPER_NAILGUN ? 3 : (w == WID_LIGHTNING ? 4 : 1));
    if(w == WID_NAILPISTOL)
    {
        self.vr_pouch_kind = 2 + 16; // (a nailgun's kind, its 16 the nail pistol's magazines: vr_pouchitems.cpp)
    }
    w = self.vr_pouch_front;
    if(w)
    {
        // (5 rockets, 6 grenades, 7 proximity grenades: the clients draw as many as are left, up to 3, 4 and 4.)
        self.vr_pouch_kind = w == WID_ROCKET_LAUNCHER ? 5 : (w == WID_GRENADE_LAUNCHER ? 6 : 7);
    }
    if(self.vr_pouch_aid == AID_LAVA_NAILS || self.vr_pouch_aid == AID_PLASMA || self.vr_pouch_aid == AID_MULTI_ROCKETS ||
       (self.vr_pouch_kind == 1 && self.vr_pouch_slug))
    {
        // (And the shells for the heavy revolver: its blue slugs, vr_shell_live.mdl's skin 1.)
        self.vr_pouch_kind = self.vr_pouch_kind + 8; // (the clients draw them glowing, or the multi-rounds: skin 1)
    }
    self.vr_pouch_count = VR_AmmoUtil_GetAmmoCountByAmmoId(self, self.vr_pouch_aid);
    // ammomags: a gun with two kinds held, its ammo following the rounds loaded: the pouch's left half shows its other kind
    // (STAT_QVR_POUCHKIND2, _POUCHCOUNT2: the same kind with its 8, the lava nails', plasma's, the multi-rounds' look;
    // 0 none: the whole pouch the one kind). Which hands' guns follow their rounds (1 off, 2 main): their buttons hidden
    // on the others' clients (vr_server.cpp writeGunLooks).
    self.vr_pouch_kind2 = 0;
    self.vr_pouch_count2 = 0;
    if(split >= 0 && !(self.vr_pouch_kind & 8))
    {
        self.vr_pouch_kind2 = self.vr_pouch_kind + 8;
        self.vr_pouch_count2 = VR_AmmoUtil_GetAmmoCountByAmmoId(self, VR_Reload_KindAid(self, split, TRUE));
    }
    self.vr_ammomag = (VR_Reload_AmmoByMag(self, cVR_OffHand) ? 1 : 0) + (VR_Reload_AmmoByMag(self, cVR_MainHand) ? 2 : 0);
};

// What `xHand` of self takes from the pouch: the round for the gun in the other hand if the pouch has its ammo, else the
// pouch's last kind (both hands empty, a melee weapon there). Its ammo; `vr_reload_kind_wid` the gun a magazine is for.
float(float xHand) VR_Reload_PouchKind =
{
    float other = VRGetOtherHand(xHand);
    float f = VRGetEntWeaponFlags(self, other);
    if(VR_Reload_AmmoByMag(self, other))
    {
        // (ammomags: the pouch in two halves, the basic kind on its right, the other on its left: the hand's half.)
        f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
        if(VR_Reload_PouchLeftHalf(self, VRGetEntHandPos(self, xHand)))
        {
            f = f | QVR_WPNFLAG_USE_SECONDARY_AMMO;
        }
    }
    float aid = VR_Reload_KindOf(VRGetEntWeapon(self, other), f);
    if(aid >= 0) // (held by its handle or carried anywhere on it)
    {
        return aid;
    }
    vr_reload_kind_wid = self.vr_pouch_wid;
    vr_reload_kind_front = self.vr_pouch_front;
    vr_reload_kind_slug = self.vr_pouch_slug;
    return self.vr_pouch_aid ? self.vr_pouch_aid : AID_SHELLS;
};

// `xHand` of self (empty, at the pouch, its grip just pressed) takes a round by its ammo (VR_Reload_PouchKind: the gun in
// the other hand's, else the last kind): a shell (a taped pair with vr_reload_shell_pairs, the default, and two or more
// left, unless the gun in the other hand has one place left), or a
// magazine holding min(its size, the reserve), out of the reserve. None left: the empty pouch's dull pats.
void(float xHand) VR_Reload_Take =
{
    float aid = VR_Reload_PouchKind(xHand);
    float w = vr_reload_kind_wid;
    float front = vr_reload_kind_front;
    float slug = vr_reload_kind_slug;
    if(aid < 0 || !(VR_Reload_Immersive() || vr_flatreload_proc_go))
    {
        return;
    }
    float have = VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
    if(have < 1)
    {
        VR_Reload_Haptic(self, xHand, 0.12, 30, 0.8);
        VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_empty.wav", 0.8);
        VR_Reload_Log("the pouch is empty");
        return;
    }
    // (The super shotgun in the other hand: always a taped pair, its two chambers loaded at once.)
    float ssg = VR_Reload_SsgBreaks(self, VRGetOtherHand(xHand));
    // (The heavy revolver: a taped pair of its slugs with vr_revolver_shell_pairs, else a shell at a time into its
    // chambers, vr_revolver.qc; one place left, a single one, as for the shotgun below.)
    float revolver = VRGetEntWeapon(self, VRGetOtherHand(xHand)) == WID_REVOLVER &&
                     VR_Reload_ManualInHand(self, VRGetOtherHand(xHand));
    float pairs = revolver ? cvar_hget(cvarh_vr_revolver_shell_pairs) : (cvar_hget(cvarh_vr_reload_shell_pairs) || ssg);
    float n = (pairs && have >= 2) ? 2 : 1;
    if(AD_WidowmakerIn(self, VRGetOtherHand(xHand)) && VR_Reload_ManualInHand(self, VRGetOtherHand(xHand)))
    {
        // (AD support: the Widowmaker's tube: a handful, all into its port at once; no more than it has room for.)
        float widowRoom = VR_ClipSizeIn(self, VRGetOtherHand(xHand)) - VRGetEntWeaponClip(self, VRGetOtherHand(xHand));
        n = max(1, min(have, min(max(1, widowRoom), max(1, rint(cvar_hget(cvarh_vr_ad_widowmaker_handful))))));
    }
    if(ssg)
    {
        // (One chamber free, the other loaded, or a spent shell in it: a single shell; a pair only for two.)
        float gunHand = VRGetOtherHand(xHand);
        float gf = VRGetEntWeaponFlags(self, gunHand);
        float free = 2 - VRGetEntWeaponClip(self, gunHand) - ((gf & QVR_WPNFLAG_SSG_OPEN) ? 0 : VR_Reload_SsgSpentOf(gf));
        if(free == 1)
        {
            n = 1;
        }
    }
    else if(n == 2 && aid == AID_SHELLS && VR_Reload_ManualInHand(self, VRGetOtherHand(xHand)) &&
            VR_ClipSizeIn(self, VRGetOtherHand(xHand)) - VRGetEntWeaponClip(self, VRGetOtherHand(xHand)) < 2)
    {
        n = 1; // (one place left in the gun's tube, or none: a single shell, not a pair)
    }
    if(w)
    {
        // (A magazine for the gun in the other hand: its own size; AD support: the Plasma Gun's cell holds fewer than the
        // thunderbolt's, VR_ClipSizeOf.)
        float other = VRGetOtherHand(xHand);
        n = min(VRGetEntWeapon(self, other) == w ? VR_ClipSizeIn(self, other) : WeaponIdToBaseClipSize(w), have);
    }
    if(front)
    {
        n = 1; // (a launcher's round: one at a time)
        vr_reload_make_front = front;
    }
    entity r = VR_Reload_MakeRound(w, aid, n, VRGetEntHandPos(self, xHand), VRGetEntHandRot(self, xHand));
    if(slug && !w && !front && aid == AID_SHELLS)
    {
        r.skin = 1; // (for the heavy revolver: its blue slug, as in its chambers)
    }
    VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, n);
    VR_Reload_AmmoChanged(self);
    vr_carry_quiet = TRUE; // (the pouch's own sound)
    VR_Carry_Start(self, xHand, r);
    vr_carry_quiet = FALSE;
    if(r.vr_shootnade)
    {
        VR_GrenShot_Update(r); // (in a hand: no shot meets it)
    }
    if(front)
    {
        // A launcher's round: the same place in the hand every time, whatever the round (the author's note
        // vrfiringrange_2026-10-08_22-18-19), turned by vr_reload_front_hold_* (vr_grip.cpp serverFromPouch).
        r.carry_offset = carryfrontpouch(r, VRGetEntHandRot(self, xHand), r.carry_offset);
    }
    VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.9);
    VR_Reload_Haptic(self, xHand, 0.07, 120, 0.7);
    VR_Anim_Event(self, "pouch_take", xHand, ftos(n)); // (the animation recorder's: vr_animrec.cpp)
    VR_Reload_Log(sprintf("%s taken from the pouch by hand %g: %g left", (w || front) ? VR_Reload_Desc(r) : (n > 2 ?
        sprintf("a handful of %g shells", n) : (n == 2 ? "a taped pair" : "a shell")), xHand,
        VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
};

// `xHand` of self lets go of `r` (VR_Carry_HandFrame, before its own let-go): a round at the pouch goes back (TRUE);
// else FALSE (let go of as any carried thing).
float(float xHand, entity r) VR_Reload_LetGo =
{
    if(!VR_Reload_IsRound(r) || !VR_Reload_AtPouch(self, xHand))
    {
        return FALSE;
    }
    VR_CollectFx_Note(r);
    if(!VR_Reload_Refund(self, r, xHand))
    {
        return FALSE;
    }
    VR_CollectFx_Send(xHand, r, QVR_HS_AMMO_POUCH); // (drawn going in: vr_collect_fx)
    return TRUE;
};

// Whether `e` is an ammo box (a map's, the mission packs', the horde's; a backpack is not).
float(entity e) VR_Reload_IsAmmoBox =
{
    string c = e.classname;
    return c == "item_shells" || c == "item_spikes" || c == "item_rockets" || c == "item_cells" ||
           c == "item_lava_spikes" || c == "item_multi_rockets" || c == "item_plasma" ||
           e.carry_use == ammo_touch || e.carry_use == MGH_horde_ammo_touch;
};

// `xHand` of self lets go of the carried `box` (VR_Carry_HandFrame): an ammo box at the ammo pouch goes into it, as at a
// holster (the pack), whatever vr_carry_take says (the pouch is the place for ammo); full up, it drops there. TRUE if it
// was an ammo box at the pouch.
float(float xHand, entity box) VR_Reload_PouchTakesBox =
{
    if(!VR_Reload_AtPouch(self, xHand) || !VR_Reload_IsAmmoBox(box))
    {
        return FALSE;
    }
    VR_Carry_Take(xHand, box);
    if(box.model == string_null)
    {
        VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.8);
        VR_Reload_Haptic(self, xHand, 0.08, 90, 0.7);
        VR_Reload_Log(sprintf("an ammo box into the pouch (hand %g)", xHand));
        return TRUE;
    }
    VR_Carry_FullCue(xHand, box); // (full up: it drops there, not a miss of the pouch)
    VR_Hand_Release(self, xHand, "reload");
    VR_Carry_Loose(box);
    box.velocity = '0 0 0';
    return TRUE;
};

// The magazine of the gun in `xGunHand` of self (held or carried) knocked out by a hit (VR_Reload_MagFrame): what the
// other hand brings (the fist, a prop it holds: its shape's point nearest the magazine, as on the super shotgun's barrels
// (the engine's shapenearest: its Box3D body as held, not its box), a magazine, the gun it holds: its line to the muzzle) within
// vr_reload_hit_reach of the magazine anywhere on it (its box, as drawn: VR_Reload_MagDist) at vr_reload_bump_speed or
// more (the hands' relative speed); not by that hand holding the magazine (the two-handed grip) or gripping it now (its
// grip closing on it: HS_MAGAZINE), nor in the half second after one seated. Out it flies along the blow, with the gun's
// own speed. A magazine that knocked it out must leave the well before it seats (the bump reload's second step).
void(float xGunHand) VR_Reload_HitFrame =
{
    float other = VRGetOtherHand(xGunHand);
    // Not just after a seat: the hand that pushed it in follows through, fast, by the well.
    float seated = VR_HAND_FIELD(self, xGunHand, vr_mag_seated1, vr_mag_seated0);
    // (Nor the nail pistol's: only its eject button lets it out, vr_nailpistol_mag_pull 0.)
    if(!VR_Reload_MagIn(self, xGunHand) || (self.vr_mag_pull & (other == cVR_MainHand ? 2 : 1)) ||
        time < seated + 0.5 || (VRGetEntWeapon(self, xGunHand) == WID_NAILPISTOL && !cvar_hget(cvarh_vr_nailpistol_mag_pull)))
    {
        return;
    }
    if(VRIsHandEmpty(self, other) && VR_HandGrabUtil_StartedHandGrabbing(self, other) &&
       VR_HAND_FIELD(self, other, mainhand_hotspot, offhand_hotspot) == QVR_HS_MAGAZINE)
    {
        return; // (taking hold of it, not hitting it: VR_Reload_MagFrame)
    }
    vector at = VRGetEntHandPos(self, other);
    float d = VR_Reload_MagDist(self, xGunHand, at);
    entity held = VR_Carry_Held(self, other);
    if(held != world && held.vr_ammo_wid)
    {
        // A magazine (or a round): its middle and its top, as drawn (its box, square to the world, is larger than it:
        // the bump would knock the old one out from further off, the new one then seated by the same approach).
        d = min(d, VR_Reload_MagDist(self, xGunHand, held.origin));
        d = min(d, VR_Reload_MagDist(self, xGunHand, VR_Reload_MagRef(held)));
    }
    else if(held != world)
    {
        // A prop: its surface, not its middle (a held prop is kept off the gun by the hands' collisions): its shape's
        // point nearest the magazine's length (the well's top without a box): its Box3D body as the hand holds it, turned
        // with it (the author's note 10-42-18: its box, square to the world, reached out of it by a head's width).
        vector m0 = VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos);
        vector m1 = m0;
        if(VR_Reload_HasMagBox(self, xGunHand))
        {
            m0 = VR_Reload_MagBoxPos(self, xGunHand) - VR_Reload_MagBoxUp(self, xGunHand);
            m1 = VR_Reload_MagBoxPos(self, xGunHand) + VR_Reload_MagBoxUp(self, xGunHand);
        }
        d = min(d, VR_Reload_MagDist(self, xGunHand, shapenearest(held, m0, m1)));
    }
    if(VRGetEntWeapon(self, other) != WID_FIST)
    {
        // The other gun: its line from the hand to the muzzle.
        d = min(d, VR_Reload_MagLineDist(self, xGunHand, at, VR_HAND_FIELD(self, other, muzzlepos, offmuzzlepos)));
    }
    if(d > cvar_hget(cvarh_vr_reload_hit_reach))
    {
        return;
    }
    vector rel = VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand);
    if(cvar_hget(cvarh_vr_reload_debug) >= 2)
    {
        dprint(sprintf("reload: a hit on the magazine at %.2f m/s, %.1f units from it (it pops out at %g)\n",
            vlen(rel), d, cvar_hget(cvarh_vr_reload_bump_speed)));
    }
    if(vlen(rel) < cvar_hget(cvarh_vr_reload_bump_speed))
    {
        return;
    }
    VR_Reload_Eject(self, xGunHand, VRGetEntHandVel(self, xGunHand) * VRMetersToUnits() + normalize(rel) *
        (vlen(rel) * 0.7 * VRMetersToUnits()) + '0 0 40', -1, sprintf("knocked out by a hit at %.2f m/s, %.1f units from it, %.1f from its top",
        vlen(rel), d, vlen(at - VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos))));
    if(held != world && held.vr_ammo_wid)
    {
        VR_Reload_MarkFresh(held, self); // (the bump: it seats once brought back to the well)
    }
    VR_Reload_Haptic(self, other, 0.06, 90, 0.8);
};

// The wrist snap (VR_Reload_MagFrame): how fast the hand holding a magazine turns against the gun's hand (degrees per
// second), the turn between its pose in the gun hand's frame now and as it was at least vr_reload_snap_window seconds ago
// (then that one is kept: a window, the same at any frame rate, a tracking jitter of a frame averaged out). The rate of
// the last window until the next. `xStart`: from now (the grip just taken), 0.
// (The hands' .handavel was the throw's estimate: while the grip is held "as if let go now", the peak of the last
// moments; the gun's hand, not gripping, kept its last release's spin: the old snap test read either.)
.vector vr_mag_snap_f0;  // the off hand's forward and up, in the gun hand's axes (x forward, y right, z up), at
.vector vr_mag_snap_u0;
.float vr_mag_snap_t0;   // this time
.float vr_mag_snap_rate0;
.vector vr_mag_snap_f1;  // the main hand's
.vector vr_mag_snap_u1;
.float vr_mag_snap_t1;
.float vr_mag_snap_rate1;
float vr_reload_snap_window = 0.04;
float(float xHand, float xGunHand, float xStart) VR_Reload_SnapRate =
{
    makevectors(VRGetEntHandRot(self, xGunHand));
    vector gf = v_forward;
    vector gr = v_right;
    vector gu = v_up;
    makevectors(VRGetEntHandRot(self, xHand));
    vector f = (v_forward * gf) * '1 0 0' + (v_forward * gr) * '0 1 0' + (v_forward * gu) * '0 0 1';
    vector u = (v_up * gf) * '1 0 0' + (v_up * gr) * '0 1 0' + (v_up * gu) * '0 0 1';
    float main = xHand == cVR_MainHand;
    float t0 = main ? self.vr_mag_snap_t1 : self.vr_mag_snap_t0;
    if(xStart || t0 > time || time - t0 > 1)
    {
        t0 = time;
    }
    else if(time - t0 >= vr_reload_snap_window)
    {
        vector f0 = main ? self.vr_mag_snap_f1 : self.vr_mag_snap_f0;
        vector u0 = main ? self.vr_mag_snap_u1 : self.vr_mag_snap_u0;
        // The turn's angle from the trace of the relative rotation (f.f0 + u.u0 + r.r0, r = f x u: Binet-Cauchy).
        float c = ((f * f0) + (u * u0) + (f * f0) * (u * u0) - (f * u0) * (u * f0) - 1) * 0.5;
        c = max(-1, min(1, c));
        vector turn = vectoangles(c * '1 0 0' + sqrt(max(0, 1 - c * c)) * '0 1 0');
        float angle = turn_y;
        float rate = angle / (time - t0);
        if(main)
        {
            self.vr_mag_snap_rate1 = rate;
        }
        else
        {
            self.vr_mag_snap_rate0 = rate;
        }
        t0 = time;
    }
    else
    {
        return main ? self.vr_mag_snap_rate1 : self.vr_mag_snap_rate0; // (inside the window: its last)
    }
    if(main)
    {
        self.vr_mag_snap_f1 = f;
        self.vr_mag_snap_u1 = u;
        self.vr_mag_snap_t1 = t0;
        if(xStart)
        {
            self.vr_mag_snap_rate1 = 0;
        }
        return self.vr_mag_snap_rate1;
    }
    self.vr_mag_snap_f0 = f;
    self.vr_mag_snap_u0 = u;
    self.vr_mag_snap_t0 = t0;
    if(xStart)
    {
        self.vr_mag_snap_rate0 = 0;
    }
    return self.vr_mag_snap_rate0;
};

// Every player frame, for `xHand` of self (VR_Reload_HandFrame): the magazines' ejects. The gun in this hand (held or
// carried): its B/Y pressed lets its magazine drop (vr_reload_eject_button); a hit knocks it out (VR_Reload_HitFrame).
// This hand empty, its grip closing on the other hand's gun's magazine (the engine's hotspot HS_MAGAZINE: within
// vr_reload_pull_reach of the magazine's box, nearer it than the gun's own two-handed grip; the engine's two-handed grip
// takes it there too, the gun aimed from it): it holds it (vr_mag_pull; nothing comes out), and it comes out into the hand
// only pulled off hard (the hands' relative speed along the magazine's way out of its well, vr_reload_pull_speed m/s),
// with the wrist snapping against the gun's hand (vr_reload_pull_snap degrees/s: VR_Reload_SnapRate), or with the hands
// gone vr_reload_pull_apart units further apart than when it took hold: any one of the three.
void(float xHand) VR_Reload_MagFrame =
{
    float bit = xHand == cVR_MainHand ? 2 : 1;
    float secBit = xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY;
    float sec = VRHasBit(self.vrbits0, secBit);
    float secWas = (self.vr_reload_sec & bit) != 0;
    self.vr_reload_sec = self.vr_reload_sec - (self.vr_reload_sec & bit);
    if(sec)
    {
        self.vr_reload_sec = self.vr_reload_sec | bit;
    }
    if(self.health <= 0 || !self.ishuman)
    {
        self.vr_mag_pull = 0;
        VR_Hand_Unbusy(self, cVR_OffHand, VR_HOLD_MAGREHOLD, "dead");
        VR_Hand_Unbusy(self, cVR_MainHand, VR_HOLD_MAGREHOLD, "dead");
        return;
    }
    if(sec && !secWas && cvar_hget(cvarh_vr_reload_eject_button) && VR_Reload_MagIn(self, xHand))
    {
        VR_Reload_EjectOut(self, xHand, 40, "the button");
    }
    VR_Reload_HitFrame(xHand);

    float gunHand = VRGetOtherHand(xHand);
    float grabbing = VR_HandGrabUtil_IsHandGrabbing(self, xHand);
    float rehold = VR_Hand_Kind(self, xHand) == VR_HOLD_MAGREHOLD;
    VR_Hand_Unbusy(self, xHand, VR_HOLD_MAGREHOLD, "pull frame");
    // (The nail pistol's magazine comes out only by its eject button: vr_nailpistol_mag_pull 0, his note 2026-10-29.)
    if(!grabbing || !VR_Reload_MagIn(self, gunHand) ||
       (VRGetEntWeapon(self, gunHand) == WID_NAILPISTOL && !cvar_hget(cvarh_vr_nailpistol_mag_pull)))
    {
        self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
        return;
    }
    float apart = vlen(VRGetEntHandPos(self, xHand) - VRGetEntHandPos(self, gunHand));
    if(!(self.vr_mag_pull & bit))
    {
        // On it: the engine's hotspot (the hand within Pull Reach of the magazine's box, nearer it than the gun's other
        // grips or a carried gun's handle; or holding it two-handed); without the client's box (a bot), by its well.
        float on = VR_Reload_HasMagBox(self, gunHand)
                       ? VR_HAND_FIELD(self, xHand, mainhand_hotspot, offhand_hotspot) == QVR_HS_MAGAZINE
                       : VR_Reload_MagDist(self, gunHand, VRGetEntHandPos(self, xHand)) <= cvar_hget(cvarh_vr_reload_pull_reach);
        // (Or the hand still gripping the magazine it just seated: it holds it on, to pull out again.)
        if(((VR_HandGrabUtil_StartedHandGrabbing(self, xHand) && on) || rehold) && VR_Hand_Free(self, xHand, 0))
        {
            self.vr_mag_pull = self.vr_mag_pull | bit;
            if(xHand == cVR_MainHand)
            {
                self.vr_mag_pull_apart1 = apart;
            }
            else
            {
                self.vr_mag_pull_apart0 = apart;
            }
            VR_Reload_SnapRate(xHand, gunHand, TRUE);
            VR_Reload_Haptic(self, xHand, 0.04, 140, 0.4);
            VR_Reload_Log(sprintf("hand %g holds the magazine of the gun in hand %g%s", xHand, gunHand,
                rehold ? " (still gripping it as it seated)" : ""));
        }
        return;
    }
    if(!VRIsHandEmpty(self, xHand))
    {
        self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
        return;
    }
    // The pull: the hands' relative speed (the controllers', m/s) along the magazine's way out of its well (its box's
    // length, from its feed end down; without the box, away from the well).
    vector rel = VRGetEntHandVel(self, xHand) - VRGetEntHandVel(self, gunHand);
    vector out = VR_Reload_HasMagBox(self, gunHand)
                     ? normalize(-VR_Reload_MagBoxUp(self, gunHand))
                     : normalize(VRGetEntHandPos(self, xHand) - VR_HAND_FIELD(self, gunHand, loadportpos, offloadportpos));
    float speed = rel * out;
    float snap = VR_Reload_SnapRate(xHand, gunHand, FALSE);
    float further = apart - VR_HAND_FIELD(self, xHand, vr_mag_pull_apart1, vr_mag_pull_apart0);
    if(cvar_hget(cvarh_vr_reload_debug) >= 2)
    {
        dprint(sprintf("reload: holding the magazine: pulled at %.2f m/s, the wrist at %.0f deg/s, %.1f units further apart\n",
            speed, snap, further));
    }
    string why = "";
    if(speed >= cvar_hget(cvarh_vr_reload_pull_speed))
    {
        why = sprintf("pulled off at %.2f m/s", speed);
    }
    else if(snap >= cvar_hget(cvarh_vr_reload_pull_snap))
    {
        why = sprintf("snapped off at %.0f deg/s", snap);
    }
    else if(further >= cvar_hget(cvarh_vr_reload_pull_apart))
    {
        why = sprintf("the hands %.1f units further apart", further);
    }
    if(why != "")
    {
        self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
        VR_Reload_Eject(self, gunHand, '0 0 0', xHand, why);
    }
};

// ----------------------------------------------------------------------------
// The super shotgun broken open (phase 2b)

// The super shotgun in `xHand` of `p` was broken open or closed now (VR_Reload_SsgFrame waits a moment before the next).
void(entity p, float xHand) VR_Reload_SsgSetToggled =
{
    if(xHand == cVR_MainHand)
    {
        p.vr_ssg_toggled_main = time;
    }
    else
    {
        p.vr_ssg_toggled = time;
    }
};

// Set by flat-screen play's break (VR_FlatReload_EjectNow): its spent shells leave once the gun is drawn fully open and
// vr_flat_ssg_eject_delay after (the clients' wait, QVR_EJECT_AFTER_OPEN; his words 2026-11-10).
float vr_ssg_eject_after_open;
// Set by flat-screen play's procedural reload's break (VR_FlatReload_ProcOpen, reloadsys): the live shells stay in their
// chambers (one fired: the spent one out, one shell to load), only the spent ones out.
float vr_ssg_keep_live;

// The super shotgun in `xHand` of `p` breaks open (`xHow`: what did it, for the log): its spent shells thrown out (the
// clients' casings, vr_shells.cpp), its live ones too, as rounds lying about to take again; open, empty, until closed.
void(entity p, float xHand, string xHow) VR_Reload_SsgBreak =
{
    float f = VRGetEntWeaponFlags(p, xHand);
    float spent = VR_Reload_SsgSpentOf(f);
    float live = VRGetEntWeaponClip(p, xHand);
    float kept = vr_ssg_keep_live ? live : 0; // (VR_FlatReload_ProcOpen: kept in)
    live = live - kept;
    VRSetEntWeaponFlags(p, xHand, (f - (f & QVR_WPNFLAG_SSG_SPENT)) | QVR_WPNFLAG_SSG_OPEN);
    VRSetEntWeaponClip(p, xHand, kept);
    VR_Reload_AmmoChanged(p);
    VR_Reload_SsgSetToggled(p, xHand);
    VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_ssg_open.wav", 1);
    VR_Reload_Haptic(p, xHand, 0.08, 60, 0.9);
    if(spent + live > 0)
    {
        VR_Reload_Sound(p, CHAN_AUTO, "vr/reload_ssg_eject.wav", 0.9);
        VR_Reload_Haptic(p, xHand, 0.05, 140, 0.6);
    }
    if(spent > 0)
    {
        entity oself = self;
        self = p;
        if(vr_ssg_eject_after_open)
        {
            ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, spent, max(0, cvar_hget(cvarh_vr_flat_ssg_eject_delay)),
                QVR_EJECT_AFTER_OPEN);
        }
        else
        {
            ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, spent, 0.08, 0);
        }
        self = oself;
    }
    // The live ones: out of the chambers (the breech face, as drawn), back over the hand and up.
    vector at = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
    if(vlen(at - VRGetEntHandPos(p, xHand)) > 64)
    {
        at = VRGetEntHandPos(p, xHand); // (no port reported: a bot's, a test's)
    }
    makevectors(VRGetEntHandRot(p, xHand));
    for(float i = 0; i < live; i++)
    {
        float side = i ? -1 : 1;
        entity r = VR_Reload_MakeRound(0, AID_SHELLS, 1, at + v_right * side * 1.2, VRGetEntHandRot(p, xHand));
        VR_Reload_MarkFresh(r, p); // (not back in by contact until it has left the breech)
        r.velocity = VRGetEntHandVel(p, xHand) * VRMetersToUnits() - v_forward * 70 + v_up * 90 + v_right * side * 25;
        r.avelocity = '0 1 0' * (crandom() * 400) + '1 0 0' * (crandom() * 300);
        r.flags = r.flags - (r.flags & FL_ONGROUND);
    }
    VR_Anim_Event(p, "break_open", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
    VR_Reload_Log(sprintf("the super shotgun (hand %g) broken open by %s: %g spent and %g live thrown out%s", xHand, xHow,
        spent, live, (p.vr_ssg_fired && time - p.vr_ssg_fired < 5) ? sprintf(", %.2f s after its last shot",
        time - p.vr_ssg_fired) : ""));
};

// The super shotgun in `xHand` of `p` snaps shut (`xHow`, for the log): it fires again (what its chambers hold).
void(entity p, float xHand, string xHow) VR_Reload_SsgClose =
{
    float f = VRGetEntWeaponFlags(p, xHand);
    VRSetEntWeaponFlags(p, xHand, f - (f & QVR_WPNFLAG_SSG_OPEN));
    VR_Reload_SsgSetToggled(p, xHand);
    VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_ssg_close.wav", 1);
    VR_Reload_Haptic(p, xHand, 0.1, 55, 1);
    entity heldRound = VR_Carry_Held(p, VRGetOtherHand(xHand));
    if(VRIsHandEmpty(p, VRGetOtherHand(xHand)) || (heldRound != world && VR_Reload_IsRound(heldRound)))
    {
        VR_Reload_Haptic(p, VRGetOtherHand(xHand), 0.06, 80, 0.6);
    }
    VR_Anim_Event(p, "close", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
    VR_Reload_Log(sprintf("the super shotgun (hand %g) closed by %s: %g loaded", xHand, xHow, VRGetEntWeaponClip(p,
        xHand)));
};

// Whether something the other hand brings hits the front half of the barrels of the super shotgun in `xGunHand` of
// self (its front 40%): `xSide` -1 from above (the gun's own down; it breaks open: vr_reload_ssg_hit_open_speed, _angle), 1 from below
// (its own up; open, it snaps shut: vr_reload_ssg_hit_close_*), within vr_reload_ssg_hit_reach of them (open: as they
// are turned down by vr_reload_ssg_open_angle from the breech), at the hands' relative speed: a fist, a held prop's
// shape (its nearest point: the engine's shapenearest, its Box3D body as held), the other gun's line from its hand to its muzzle. Not while both hands hold it (the pry and the lift are
// theirs). A round the hand holds (a pouch pair, a shell) changes nothing: it hits as the empty fist would, by the hand
// alone, the same speeds, reach and ways (the author's notes of 2026-10-08: shells in the hand never opened or shut it;
// then, at 22-11-35, it took more force and a more precise hit than the empty hand: its own shape and a refusal 7 units
// round the chambers, as far as the front half's start, made it another test); only a round within the port's own reach,
// where it loads this frame (VR_Reload_HeldFrame), is never a hit. What it was in vr_ssg_hitdesc.
string vr_ssg_hitdesc;

vector(entity r) VR_Reload_RoundRef;

float(float xGunHand, float xSide) VR_Reload_SsgHit =
{
    float other = VRGetOtherHand(xGunHand);
    if(VR_Hand_Kind(self, other) == VR_HOLD_SSGGRIP)
    {
        return FALSE;
    }
    if(time < self.vr_ssg_loaded + cvar_hget(cvarh_vr_reload_ssg_hit_after_load))
    {
        return FALSE; // (the hand that just loaded it, drawing back: as long as the slide-in, vr_reload_insert_time)
    }
    vector b = VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos);
    vector m = VR_HAND_FIELD(self, xGunHand, muzzlepos, offmuzzlepos);
    if(vlen(b - VRGetEntHandPos(self, xGunHand)) > 64 || vlen(m - b) < 1)
    {
        return FALSE; // (no port or muzzle reported: a bot's, a test's)
    }
    makevectors(VRGetEntHandRot(self, xGunHand));
    vector up = v_up;
    vector dir = normalize(m - b);
    if(xSide > 0)
    {
        float a = cvar_hget(cvarh_vr_reload_ssg_open_angle) / 57.2958;
        dir = normalize(v_forward * cos(a) - v_up * sin(a));
    }
    float len = vlen(m - b);
    vector p0 = b + dir * (len * 0.6);
    vector p1 = b + dir * len;
    // The nearest of what the other hand brings to that half (the other gun's line in five points).
    float d = 100000;
    float side = 0; // (where the nearest was: above the barrels (> 0) or under them, by the gun's up)
    entity held = VR_Carry_Held(self, other);
    float round = held != world && VR_Reload_IsRound(held);
    if(round && xSide > 0 &&
       vlen(VR_Reload_RoundRef(held) - b) <= VR_Reload_PortRadius(WID_SUPER_SHOTGUN) + VR_Reload_MagRadius(held.vr_ammo_wid))
    {
        return FALSE; // (open, a shell or a pair in its chambers' reach: it loads, not a hit)
    }
    vector q = '0 0 0';
    float t;
    float k;
    for(k = 0; k < 5; k++)
    {
        if(k == 0)
        {
            q = (held != world && !round) ? shapenearest(held, p0, p1) : VRGetEntHandPos(self, other); // (a round: the fist's)
        }
        else if(VRGetEntWeapon(self, other) != WID_FIST)
        {
            vector om = VR_HAND_FIELD(self, other, muzzlepos, offmuzzlepos);
            q = VRGetEntHandPos(self, other) + (om - VRGetEntHandPos(self, other)) * (k / 4);
        }
        else
        {
            break;
        }
        t = max(0, min(1, ((q - p0) * (p1 - p0)) / max(0.001, (p1 - p0) * (p1 - p0))));
        if(vlen(p0 + (p1 - p0) * t - q) < d)
        {
            d = vlen(p0 + (p1 - p0) * t - q);
            // (Where it came from, 50 ms before: on the barrels now, it hit them from that side.)
            side = (q - (VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand)) * (VRMetersToUnits() * 0.05) -
                    (p0 + (p1 - p0) * t)) * up;
        }
    }
    float reach = cvar_hget(cvarh_vr_reload_ssg_hit_reach);
    if(d > reach)
    {
        return FALSE;
    }
    vector rel = VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand);
    vector want = xSide < 0 ? -up : up;
    float speed = vlen(rel);
    float along = rel * want;
    float off = atan2(vlen(rel - want * along), along) * 57.2958;
    float need = cvar_hget(xSide < 0 ? cvarh_vr_reload_ssg_hit_open_speed : cvarh_vr_reload_ssg_hit_close_speed);
    float most = cvar_hget(xSide < 0 ? cvarh_vr_reload_ssg_hit_open_angle : cvarh_vr_reload_ssg_hit_close_angle);
    if(cvar_hget(cvarh_vr_reload_debug) >= 2)
    {
        dprint(sprintf("reload: a hit on the super shotgun's barrels at %.2f m/s, %.0f deg off %s, %.1f units off them\n",
            speed, off, xSide < 0 ? "down" : "up", d));
    }
    if(speed < need || off > most || side * xSide > 0)
    {
        return FALSE; // (too slow, from the side, or from the other side: going away)
    }
    vr_ssg_hitdesc = sprintf("a hit from %s at %.2f m/s (%.0f deg off)", xSide < 0 ? "above" : "below", speed, off);
    return TRUE;
};

// Every player frame, for the super shotgun in `xHand` of self (VR_Reload_HandFrame): it opens by the flick (its hand's
// flick bit rising: vr_reload_ssg_open_flick), the pry (the other hand's flick bit rising, that hand empty and gripping
// it: the engine's vr_flick.cpp sends it so, with both hands on it: vr_reload_ssg_pry), a hit from above (vr_reload_ssg_open_hit) or its B/Y
// (vr_reload_ssg_open_button); open, it closes by the flick (vr_reload_ssg_close_flick), the barrels lifted (the other
// hand's bit again: vr_reload_ssg_close_pry), a hit from below (vr_reload_ssg_close_hit), its B/Y (vr_reload_ssg_close_button,
// off by default: an accessibility option, the gun opened and closed with the button alone) or by itself once both
// chambers are loaded (vr_reload_ssg_close_auto). Each its own switch.
void(float xHand) VR_Reload_SsgFrame =
{
    float bit = xHand == cVR_MainHand ? 2 : 1;
    float other = VRGetOtherHand(xHand);
    // Both hands on it (the two-handed hold, until the other hand lets go): its hits are the pry's and the lift's.
    float holding = VRIsHandEmpty(self, other) && VR_HandGrabUtil_IsHandGrabbing(self, other);
    float flick = VR_HandGrabUtil_IsHandReloadFlicking(self, xHand);
    // The other hand's bit is the pry (or the lift) only with that hand on this gun: holding its own (a second super
    // shotgun), the bit is its own gun's flick (the author's note of round 22: a left flick shut the right hand's gun).
    float pry = holding && VR_HandGrabUtil_IsHandReloadFlicking(self, other);
    float sec = VRHasBit(self.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY);
    float flickEdge = flick && !(self.vr_ssg_flick & bit);
    float pryEdge = pry && !(self.vr_ssg_pry & bit);
    float secEdge = sec && !(self.vr_ssg_sec & bit);
    self.vr_ssg_flick = (self.vr_ssg_flick - (self.vr_ssg_flick & bit)) | (flick ? bit : 0);
    self.vr_ssg_pry = (self.vr_ssg_pry - (self.vr_ssg_pry & bit)) | (pry ? bit : 0);
    self.vr_ssg_sec = (self.vr_ssg_sec - (self.vr_ssg_sec & bit)) | (sec ? bit : 0);
    float f = VRGetEntWeaponFlags(self, xHand);
    if(!VR_Reload_SsgBreaks(self, xHand) || self.health <= 0 || !self.ishuman || (f & QVR_WPNFLAG_FOREGRIP_CARRIED))
    {
        VR_Hand_Unbusy(self, other, VR_HOLD_SSGGRIP, "ssg");
        return;
    }
    if(holding && VRGet2HAiming(self))
    {
        VR_Hand_Busy(self, other, VR_HOLD_SSGGRIP, world, "ssg");
    }
    else if(!holding)
    {
        VR_Hand_Unbusy(self, other, VR_HOLD_SSGGRIP, "ssg");
    }
    float toggled = VR_HAND_FIELD(self, xHand, vr_ssg_toggled_main, vr_ssg_toggled);
    if(time < toggled + 0.35)
    {
        return;
    }
    float flicks = VRIsWeaponReloadFlickingEnabledFor(self, xHand);
    if(!(f & QVR_WPNFLAG_SSG_OPEN))
    {
        // Not while it fires (the author's note, vrfiringrange_2026-10-07_22-07-20): its firing animation runs to its end
        // (the gun back at rest, frame 0) before anything breaks it open; a way tried meanwhile does nothing.
        if(VRGetWeaponFrame(xHand) != 0)
        {
            if(flickEdge || pryEdge || secEdge)
            {
                VR_Reload_Log(sprintf("the super shotgun (hand %g) is still firing (frame %g): not opened", xHand,
                    VRGetWeaponFrame(xHand)));
            }
            return;
        }
        if(flickEdge && flicks && cvar_hget(cvarh_vr_reload_ssg_open_flick))
        {
            VR_Reload_SsgBreak(self, xHand, "a flick");
        }
        else if(pryEdge && cvar_hget(cvarh_vr_reload_ssg_pry))
        {
            VR_Reload_SsgBreak(self, xHand, "the pry");
        }
        else if(secEdge && cvar_hget(cvarh_vr_reload_ssg_open_button))
        {
            VR_Reload_SsgBreak(self, xHand, "the button");
        }
        else if(cvar_hget(cvarh_vr_reload_ssg_open_hit) && VR_Reload_SsgHit(xHand, -1))
        {
            VR_Reload_SsgBreak(self, xHand, vr_ssg_hitdesc);
        }
        return;
    }
    if(flickEdge && flicks && cvar_hget(cvarh_vr_reload_ssg_close_flick))
    {
        VR_Reload_SsgClose(self, xHand, "a flick");
    }
    else if(pryEdge && cvar_hget(cvarh_vr_reload_ssg_close_pry))
    {
        VR_Reload_SsgClose(self, xHand, "the barrels lifted");
    }
    else if(secEdge && cvar_hget(cvarh_vr_reload_ssg_close_button))
    {
        VR_Reload_SsgClose(self, xHand, "the button");
    }
    else if(cvar_hget(cvarh_vr_reload_ssg_close_hit) && VR_Reload_SsgHit(xHand, 1))
    {
        VR_Reload_SsgClose(self, xHand, vr_ssg_hitdesc);
    }
    else if(cvar_hget(cvarh_vr_reload_ssg_close_auto) && VRGetEntWeaponClip(self, xHand) >= 2 &&
            time >= toggled + 0.3)
    {
        VR_Reload_SsgClose(self, xHand, "itself (both loaded)");
    }
};

// Every player frame, for `xHand` of self (W_Frame, beside the grenade pouch's): at the ammo pouch, a tap as the hand
// arrives (with a round to take for the other hand's gun, or one to put back), and a grip pressed there by an empty
// hand takes one (VR_Reload_Take).
void(float xHand) VR_Reload_LooseFrame;
void(float xHand) VR_Reload_PouchFrame;
void() VR_Reload_PouchCatchFrame;

// The grab query's ammo pouch (vr_grab.qc; self is the player): an empty hand at the pouch (immersive reloads: a kind it
// gives the other hand's gun), its grip just pressed (once a press: vr_reload_tried).
float(float xHand) VR_Reload_GrabCandidate =
{
    float bit = xHand == cVR_MainHand ? 2 : 1;
    if(!VR_Reload_AtPouch(self, xHand) || self.health <= 0 || !self.ishuman || (!deathmatch && time < self.vr_readytime))
    {
        return FALSE;
    }
    float aid = VR_Reload_Immersive() ? VR_Reload_PouchKind(xHand) : -1;
    return VR_HandGrenade_PouchHandEmpty(self, xHand) && aid >= 0 && VR_HandGrabUtil_StartedHandGrabbing(self, xHand) &&
           !(self.vr_reload_tried & bit);
};

// A hand on a gun stuck by its bayonet (vr_propfire.qc VR_PropFire_Held: the hand is empty, on the prop): the super
// shotgun's frame runs on that gun where it is (attach4; flat R's bracket, vr_flatreload.qc): the hand takes it on
// (VR_PropFire_Begin: its weapon, place, muzzle), its load point the prop's as it lies (loadportof), so the other hand's
// hit from above breaks it open, B/Y opens and shuts it, and what that does stays on the prop (VR_PropFire_End). (The
// flick and the pry are the engine's, from the hand's own gun: not on a stuck one.) The rounds go in by the lying guns'
// path (VR_Reload_PropsFrame), the gun staying stuck.
entity(entity p, float xHand) VR_PropFire_Held;
void(entity w, float xHand) VR_PropFire_Begin;
void(entity w, float xHand) VR_PropFire_End;
void(float xHand) VR_Reload_SsgFrameWhere =
{
    entity prop = VR_PropFire_Held(self, xHand);
    if(prop == world)
    {
        VR_Reload_SsgFrame(xHand);
        return;
    }
    float off = xHand == cVR_OffHand;
    vector pos = off ? self.offloadportpos : self.loadportpos;
    vector axis = off ? self.offloadportaxis : self.loadportaxis;
    vector face = off ? self.offloadportface : self.loadportface;
    float open = prop.weapon == WID_SUPER_SHOTGUN && (prop.weaponflags & QVR_WPNFLAG_SSG_OPEN);
    VR_PropFire_Begin(prop, xHand);
    if(loadportof(prop, open ? cvar_hget(cvarh_vr_reload_ssg_open_angle) : 0))
    {
        if(off)
        {
            self.offloadportpos = prop.loadportpos;
            self.offloadportaxis = prop.loadportaxis;
            self.offloadportface = prop.loadportface;
        }
        else
        {
            self.loadportpos = prop.loadportpos;
            self.loadportaxis = prop.loadportaxis;
            self.loadportface = prop.loadportface;
        }
    }
    VR_Reload_SsgFrame(xHand);
    if(off)
    {
        self.offloadportpos = pos;
        self.offloadportaxis = axis;
        self.offloadportface = face;
    }
    else
    {
        self.loadportpos = pos;
        self.loadportaxis = axis;
        self.loadportface = face;
    }
    VR_PropFire_End(prop, xHand);
};

void(float xHand) VR_Reload_HandFrame =
{
    float bit = xHand == cVR_MainHand ? 2 : 1;
    float at = VR_Reload_AtPouch(self, xHand) && self.health > 0;
    float was = (self.vr_reload_at & bit) != 0;
    self.vr_reload_at = self.vr_reload_at - (self.vr_reload_at & bit);
    if(at)
    {
        self.vr_reload_at = self.vr_reload_at | bit;
    }
    if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand))
    {
        self.vr_reload_tried = self.vr_reload_tried - (self.vr_reload_tried & bit);
    }
    VR_Reload_MagFrame(xHand);
    VR_Reload_SsgFrameWhere(xHand); // (a stuck gun the hand is on: where it is)
    VR_Reload_LooseFrame(xHand);
    VR_Reload_PouchFrame(xHand);
    if(xHand == cVR_MainHand)
    {
        VR_Reload_PouchCatchFrame(); // (one pass a frame)
    }
    if(!at || !self.ishuman || (!deathmatch && time < self.vr_readytime))
    {
        return;
    }
    float emptyHand = VR_HandGrenade_PouchHandEmpty(self, xHand);
    float aid = VR_Reload_Immersive() ? VR_Reload_PouchKind(xHand) : -1;
    if(!was)
    {
        entity held = VR_Carry_Held(self, xHand);
        if(emptyHand && aid >= 0 && VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid) >= 1)
        {
            VR_Reload_Haptic(self, xHand, 0.04, 160, 0.35); // (as a holster with a gun in it)
        }
        else if(held != world && VR_Reload_IsRound(held))
        {
            VR_Reload_Haptic(self, xHand, 0.04, 160, 0.35); // (to put it back)
        }
    }
    if(VR_Grab_Answers(xHand, VR_GRAB_AMMO_POUCH))
    {
        self.vr_reload_tried = self.vr_reload_tried | bit;
        VR_Reload_Take(xHand);
    }
};

// ----------------------------------------------------------------------------
// Loading

vector(entity r) VR_Reload_RoundAxis;

// A round's reference point, what goes to a load point: a shell's middle, a magazine's top (VR_Reload_MagRef), a
// launcher's rocket's or grenade's butt (its model's back end, along its axis), a proximity grenade's middle.
vector(entity r) VR_Reload_RoundRef =
{
    if(r.vr_ammo_wid)
    {
        return VR_Reload_MagRef(r);
    }
    if(r.vr_ammo_front && r.vr_ammo_front != WID_PROXIMITY_GUN)
    {
        vector lo = drawnbounds(r, 0); // (as drawn: a grenade at vr_grenade_scale)
        return r.origin + VR_Reload_RoundAxis(r) * (r.model == VR_RELOAD_MULTI ? lo_z : lo_x);
    }
    return r.origin;
};

// Whether the round `r` is for the gun in `xGunHand` of self as a launcher's round goes: a launcher's round only into its
// launcher, and a launcher takes only its rounds (their ammo is shared: the rockets).
float(float xGunHand, entity r) VR_Reload_FrontFits =
{
    float w = VRGetEntWeapon(self, xGunHand);
    return r.vr_ammo_front == (VR_Reload_IsFront(w) ? w : 0);
};

// Whether the launcher's round `r` lies the way it goes into the muzzle of the gun in `xGunHand` of self: butt first,
// its nose along the barrel out of the muzzle, within vr_reload_front_angle degrees (`xLoose`: of a loose one, the looser
// of that and vr_reload_contact_angle); a proximity grenade any way round (TRUE for any other round).
float(float xGunHand, entity r, float xLoose) VR_Reload_FrontLiesWithin =
{
    if(!r.vr_ammo_front || r.vr_ammo_front == WID_PROXIMITY_GUN)
    {
        return TRUE;
    }
    vector way = VR_HAND_FIELD(self, xGunHand, loadportaxis, offloadportaxis);
    if(way == '0 0 0')
    {
        return FALSE; // (no axis from the engine: a bot's)
    }
    float most = cvar_hget(cvarh_vr_reload_front_angle);
    if(xLoose)
    {
        most = max(most, cvar_hget(cvarh_vr_reload_contact_angle));
    }
    most = max(0, min(89, most));
    return VR_Reload_RoundAxis(r) * normalize(way) >= cos(most * 0.0174533);
};

float(float xGunHand, entity r) VR_Reload_FrontLies =
{
    return VR_Reload_FrontLiesWithin(xGunHand, r, FALSE);
};

// The round `r` goes into the gun in `xGunHand` of self (from the other hand, `xHeld`; else a loose one:
// VR_Reload_LooseFrame): as many of its rounds as fit (a pair with one place left: one, a single shell left in the hand
// or lying). TRUE if it is used up (gone). A full gun takes nothing: a dull tap (once, until it leaves the port).
// (The heavy revolver's: a shell into a chamber of its swung-out cylinder, vr_revolver.qc.)
float(float xGunHand, entity xRound, float xHeld) VR_Revolver_LoadInto;

float(float xGunHand, entity r, float xHeld) VR_Reload_LoadInto =
{
    if(VRGetEntWeapon(self, xGunHand) == WID_REVOLVER)
    {
        return VR_Revolver_LoadInto(xGunHand, r, xHeld);
    }
    float gunHand = xGunHand;
    float xHand = VRGetOtherHand(gunHand);
    float w = VRGetEntWeapon(self, gunHand);
    float clip = VRGetEntWeaponClip(self, gunHand);
    float size = VR_ClipSizeIn(self, gunHand); // (AD support: the Widowmaker's tube)
    float room = size - clip;
    if(VR_Reload_SsgBreaks(self, gunHand) && !VR_Reload_SsgIsOpen(self, gunHand))
    {
        if(!r.vr_ammo_full)
        {
            // (Shut: its chambers can't be reached. Once as it comes within the load point's range, until it leaves it.)
            r.vr_ammo_full = TRUE;
            VR_Reload_Haptic(self, xHeld ? xHand : gunHand, 0.06, 40, 0.6);
            VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
            VR_Reload_Log("the super shotgun is shut: break it open first");
        }
        return FALSE;
    }
    if(room <= 0)
    {
        if(!r.vr_ammo_full)
        {
            // (Once as it comes within the port's range, until it leaves it: VR_Reload_HeldFrame.)
            r.vr_ammo_full = TRUE;
            VR_Reload_Haptic(self, xHeld ? xHand : gunHand, 0.06, 40, 0.6);
            VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
            VR_Reload_Log("the gun is full: the gate won't open");
        }
        return FALSE;
    }
    VR_Reload_TakeKind(gunHand, r.vr_ammo_aid); // (ammomags: a multi-rocket into an empty launcher: it fires them now)
    float n = min(r.vr_ammo_count, room);
    VRSetEntWeaponClip(self, gunHand, clip + n);
    r.vr_ammo_count = r.vr_ammo_count - n;
    VR_Reload_AmmoChanged(self);
    VR_Reload_ShellsIn(self, VRGetGunChannel(gunHand), n);
    if(w == WID_SUPER_SHOTGUN)
    {
        self.vr_ssg_loaded = time;
    }
    if(xHeld)
    {
        VR_Reload_Haptic(self, xHand, 0.05, 160, 0.8); // the shell pushed home
    }
    VR_Reload_Haptic(self, gunHand, 0.08, 70, 0.7);  // the gun taking it
    VR_Anim_Event(self, "rounds_in", gunHand, ftos(n)); // (the animation recorder's: vr_animrec.cpp)
    VR_Reload_Log(sprintf("%g into the gun (hand %g%s): its magazine %g of %g, %g in the reserve", n, gunHand,
        xHeld ? "" : ", a loose round by contact", clip + n, size,
        VR_AmmoUtil_GetAmmoCountByAmmoId(self, r.vr_ammo_aid)));
    if(clip + n >= size)
    {
        // The last one in: the tube full (a heavier knock, a second buzz).
        VR_Reload_Sound(self, CHAN_AUTO, "vr/reload_full.wav", 1);
        VR_Reload_Haptic(self, gunHand, 0.14, 50, 0.9);
        VR_Reload_Log("the gun is full now");
    }
    // Drawn sliding into the gun on the player's client (vr_reload_insert_time; vr_collectfx.cpp's "into the gun"): the
    // round let go of at once (loaded already), as it was; of a pair with one place, a single shell where it is.
    if(r.vr_ammo_count <= 0)
    {
        collectfx(xHand, r, QVR_CFX_INTO_GUN, r.modelindex, r.origin, r.angles);
        if(xHeld)
        {
            VR_Hand_Release(self, xHand, "reload");
            r.carry_player = world;
        }
        remove(r);
        return TRUE;
    }
    VR_Reload_SetModel(r); // (a pair's other shell, still in the fingers, or lying)
    collectfx(xHand, world, QVR_CFX_INTO_GUN, r.modelindex, r.origin, r.angles);
    return FALSE;
};

// The round `r` in `xHand` of self goes into the gun in the other hand (VR_Reload_LoadInto).
float(float xHand, entity r) VR_Reload_Load =
{
    return VR_Reload_LoadInto(VRGetOtherHand(xHand), r, TRUE);
};

// While `xHand` of self holds the round `r` (VR_Carry_HandFrame, gripping): at the loading port of the gun in the other
// hand (a shell's middle within the gun's radius; a magazine's top within the gun's radius plus its own), it goes in. TRUE
// if it is gone from the hand.
float(float xHand, entity r) VR_Reload_HeldFrame =
{
    if(!VR_Reload_IsRound(r))
    {
        return FALSE;
    }
    float gunHand = VRGetOtherHand(xHand);
    float mixed = FALSE; // (ammomags: the other kind at a launcher with rounds in: a dull tap at its muzzle, below)
    if(!VR_Reload_GunTakesAid(self, gunHand, r.vr_ammo_aid))
    {
        if(!vr_reload_mixed)
        {
            r.vr_ammo_full = FALSE;
            return FALSE;
        }
        mixed = TRUE;
    }
    if(r.vr_ammo_wid && !mixed && !VR_Reload_MagFits(self, gunHand, r))
    {
        r.vr_ammo_full = FALSE;
        return FALSE;
    }
    if(!VR_Reload_FrontFits(gunHand, r))
    {
        r.vr_ammo_full = FALSE;
        return FALSE; // (a launcher's round for another launcher)
    }
    vector port = VR_HAND_FIELD(self, gunHand, loadportpos, offloadportpos);
    float d = vlen(VR_Reload_RoundRef(r) - port);
    float leniency = VR_Reload_PortRadiusIn(self, gunHand) + VR_Reload_MagRadius(r.vr_ammo_wid);
    if(cvar_hget(cvarh_vr_reload_debug) >= 2)
    {
        dprint(sprintf("reload: a held round %.1f units from the port (leniency %g): at %v, the port %v (its origin %v, the hand %v)\n", d,
            leniency, VR_Reload_RoundRef(r), port, r.origin, VRGetEntHandPos(self, xHand)));
    }
    // (Well away, or vr_reload_reinsert_time gone since it came out or knocked one out: a magazine just out, or that knocked
    // one out, may seat; the author: even kept close it goes in after a moment, never at once.)
    float waitFor = cvar_hget(cvarh_vr_reload_reinsert_time);
    if(d > leniency + max(0, cvar_hget(cvarh_vr_reload_reinsert_clearance)) ||
       (r.vr_ammo_fresh && r.vr_ammo_wid && waitFor > 0 && time >= r.vr_ammo_fresh_at + waitFor))
    {
        r.vr_ammo_fresh = FALSE;
    }
    if(d > leniency)
    {
        r.vr_ammo_full = FALSE;
        return FALSE;
    }
    if(mixed)
    {
        if(!r.vr_ammo_full)
        {
            // (No mixed loads, his words: the tube emptied first. Once as it comes within the muzzle's range.)
            r.vr_ammo_full = TRUE;
            VR_Reload_Haptic(self, xHand, 0.06, 40, 0.6);
            VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
            VR_Reload_Log(sprintf("%s refused: no mixed loads, the gun holds %g of its other kind (fire or eject them first)",
                VR_Reload_Desc(r), VRGetEntWeaponClip(self, gunHand))); // (vr_ammomags_test.qc)
        }
        return FALSE;
    }
    if(r.vr_ammo_fresh)
    {
        return FALSE; // (just pulled out: not back in until it has left the well)
    }
    if(r.vr_ammo_wid)
    {
        return VR_Reload_MagAtWell(xHand, r);
    }
    if(!VR_Reload_FrontLies(gunHand, r))
    {
        if(!r.vr_ammo_full)
        {
            // (A launcher's round the wrong way round, or across the barrel: a dull tap, once as it comes within the
            // muzzle's range, until it leaves it.)
            r.vr_ammo_full = TRUE;
            VR_Reload_Haptic(self, xHand, 0.06, 40, 0.6);
            VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
            VR_Reload_Log(sprintf("%s the wrong way round: butt first into the muzzle (lying %.2f along the barrel)",
                VR_Reload_Desc(r), VR_Reload_RoundAxis(r) * normalize(gunHand == cVR_MainHand ? self.loadportaxis :
                self.offloadportaxis)));
        }
        return FALSE;
    }
    return VR_Reload_Load(xHand, r);
};

// ----------------------------------------------------------------------------
// Loose rounds by contact (the author's notes 2026-10-07): a shell or magazine lying about, dropped or thrown goes into
// the gun it meets at its load point, lying the way it goes in: shells dropped into the shotgun's port or the open
// super shotgun's barrels, a magazine dropped feed end first into its well, or the gun brought down onto one lying on a
// table. The gun's collision is its drawn hull (vr_box3d.cpp syncReach), which covers its port and well (the shotgun's
// 1.2 units in, the thunderbolt's 1.9: vr_physics_shapes): a round that fits passes through it near the load point (the
// engine's reachSkips, by .vr_ammo_pass), so that it reaches it.

// The way the round `r` lies: a shell's axis (its open end: +x), a magazine's (its feed end: +z), a launcher's rocket or
// grenade's (its nose: +x; the multi-grenade's progs/mervup.mdl stands along its +z).
vector(entity r) VR_Reload_RoundAxis =
{
    makevectors('-1 0 0' * r.angles_x + '0 1 0' * r.angles_y + '0 0 1' * r.angles_z); // (a model's pitch is the other way)
    return (r.vr_ammo_wid || r.model == VR_RELOAD_MULTI) ? v_up : v_forward;
};

// Whether the gun in `xGunHand` of self takes the loose round `r` now: it fits (its ammo; a magazine its gun's), there is
// room (a shell: the gun not full, the super shotgun open; a magazine: none in), and `r` lies the way it goes in (within
// vr_reload_contact_angle degrees of the engine's .loadportaxis: a shell's open end along the tube or the barrels, a
// magazine's feed end up the well; never sideways).
float(float xGunHand, entity r) VR_Reload_LooseFits =
{
    if(!VR_Reload_GunTakesAid(self, xGunHand, r.vr_ammo_aid)) // (ammomags: either kind; a launcher's tube not mixed)
    {
        return FALSE;
    }
    float w = VRGetEntWeapon(self, xGunHand);
    if(r.vr_ammo_wid)
    {
        if(!VR_Reload_MagFits(self, xGunHand, r) || VR_Reload_MagIn(self, xGunHand))
        {
            return FALSE;
        }
    }
    else if(VR_Reload_UsesMag(w) || VRGetEntWeaponClip(self, xGunHand) >= VR_ClipSizeIn(self, xGunHand) ||
            (VR_Reload_SsgBreaks(self, xGunHand) && !VR_Reload_SsgIsOpen(self, xGunHand)))
    {
        return FALSE;
    }
    if(!VR_Reload_FrontFits(xGunHand, r))
    {
        return FALSE;
    }
    if(r.vr_ammo_front)
    {
        return VR_Reload_FrontLiesWithin(xGunHand, r, TRUE); // (butt first; a proximity grenade any way round)
    }
    vector way = VR_HAND_FIELD(self, xGunHand, loadportaxis, offloadportaxis);
    if(way == '0 0 0')
    {
        return FALSE; // (no axis from the engine: a bot's)
    }
    float most = max(0, min(89, cvar_hget(cvarh_vr_reload_contact_angle)));
    return VR_Reload_RoundAxis(r) * normalize(way) >= cos(most * 0.0174533);
};

// How near the reference point of the loose round `r` (a shell's middle, a magazine's top) came to `xPort` this frame:
// along its way since the last (a falling round moves a few units a frame).
float(entity r, vector xPort) VR_Reload_LooseDist =
{
    vector b = VR_Reload_RoundRef(r);
    vector ab = r.velocity * frametime;
    vector a = b - ab;
    float t = 0;
    if(ab * ab > 0.0001)
    {
        t = max(0, min(1, ((xPort - a) * ab) / (ab * ab)));
    }
    return vlen(a + ab * t - xPort);
};

// Whether the round `r` just out of a gun (.vr_ammo_fresh) has left, for self: vr_reload_eject_cooldown seconds gone and,
// if it came out of one of self's guns, away from the load points of both of self's guns that take rounds (the author's
// note vrfiringrange_2026-10-09_12-33-54: one hand's gun calling it gone from its own well let the other hand's gun it had
// just dropped out of take it straight back; any pair of guns, the same gun in both hands).
float(entity r) VR_Reload_FreshLeft =
{
    if(time < r.vr_ammo_fresh_at + max(0, cvar_hget(cvarh_vr_reload_eject_cooldown)))
    {
        return FALSE;
    }
    if(r.vr_ammo_fresh_from != self)
    {
        return TRUE; // (another player's: the cooldown alone)
    }
    float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
    for(float h = 0; h < 2; h++)
    {
        if(VR_Reload_AmmoFor(self, h) >= 0)
        {
            vector port = VR_HAND_FIELD(self, h, loadportpos, offloadportpos);
            float margin = VR_Reload_PortRadiusIn(self, h) + VR_Reload_MagRadius(r.vr_ammo_wid) + 2 * lenient +
                           max(0, cvar_hget(cvarh_vr_reload_reinsert_clearance));
            if(vlen(VR_Reload_RoundRef(r) - port) <= margin)
            {
                return FALSE;
            }
        }
    }
    return TRUE;
};

// Each player frame, for each hand (VR_Reload_HandFrame): the loose rounds at the load point of the hand's gun go in,
// if they fit and lie right (VR_Reload_LooseFits): within its radius (a magazine's own radius added) and
// vr_reload_contact_leniency cm more, on the side its opening faces (the engine's .loadportface); within that leniency
// more again they pass through the gun's collision (.vr_ammo_pass), which covers the port, so that they reach it. One
// just out of a gun (a magazine dropped or knocked out, the super shotgun's live shells thrown out: .vr_ammo_fresh)
// only once it has left both hands' guns' load points (VR_Reload_FreshLeft).
void(float xHand) VR_Reload_LooseFrame =
{
    float bit = xHand == cVR_MainHand ? 2 : 1;
    float on = cvar_hget(cvarh_vr_reload_contact) && self.ishuman && self.health > 0 &&
               VR_Reload_AmmoFor(self, xHand) >= 0;
    if(!on && !(self.vr_ammo_passing & bit))
    {
        return;
    }
    self.vr_ammo_passing = self.vr_ammo_passing - (self.vr_ammo_passing & bit);
    vector port = VR_HAND_FIELD(self, xHand, loadportpos, offloadportpos);
    vector face = VR_HAND_FIELD(self, xHand, loadportface, offloadportface);
    float radius = VR_Reload_PortRadiusIn(self, xHand);
    float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
    entity r = VR_Reload_NextRound(world);
    while(r)
    {
        entity next = VR_Reload_NextRound(r);
        float pass = FALSE;
        float gone = FALSE;
        if(on && r.carry_player == world && r.fg_state != 1)
        {
            float within = radius + VR_Reload_MagRadius(r.vr_ammo_wid) + lenient;
            float d = VR_Reload_LooseDist(r, port);
            // (From the opening's side only, at most half the radius past it: not through the gun from its other side.)
            float side = (VR_Reload_RoundRef(r) - port) * face;
            if(r.vr_ammo_fresh && VR_Reload_FreshLeft(r))
            {
                r.vr_ammo_fresh = FALSE;
            }
            if(d <= within + lenient && side >= -0.5 * radius && !r.vr_ammo_fresh && VR_Reload_LooseFits(xHand, r))
            {
                pass = TRUE;
                if(cvar_hget(cvarh_vr_reload_debug) >= 2)
                {
                    dprint(sprintf("reload: %s lying loose %.1f units from the port of hand %g (in within %.1f, through the gun "
                        "within %.1f)\n", VR_Reload_Desc(r), d, xHand, within, within + lenient));
                }
                if(d <= within)
                {
                    if(r.vr_ammo_wid)
                    {
                        VR_Reload_SeatMagInto(xHand, r, FALSE);
                        gone = TRUE;
                    }
                    else
                    {
                        gone = VR_Reload_LoadInto(xHand, r, FALSE);
                    }
                }
            }
        }
        if(!gone)
        {
            if(pass)
            {
                if(r.vr_ammo_passer != self)
                {
                    r.vr_ammo_pass = 0;
                }
                r.vr_ammo_passer = self;
                r.vr_ammo_pass = r.vr_ammo_pass | bit;
                self.vr_ammo_passing = self.vr_ammo_passing | bit;
            }
            else if(r.vr_ammo_passer == self)
            {
                r.vr_ammo_pass = r.vr_ammo_pass - (r.vr_ammo_pass & bit);
            }
        }
        r = next;
    }
};

// ----------------------------------------------------------------------------
// Pouch reloading (the author's request 2026-10-13: dual-wielded super shotguns with manual reloading, no free hand to
// fetch shells; docs/vr-port/RELOAD.md "Pouch reloading"): a gun brought to the ammo pouch by its load point takes its
// rounds from the rounds standing in it (the engine's .ammopouch*: where they are drawn), out of the reserve as a hand's
// take is. Each gun by its own toggle (vr_reload_pouch_<shot|sshot|nail|snail|light>):
// - the super shotgun broken open: its open breech among the shells, at any angle (vr_reload_pouch_sshot_angle 180;
//   lower: the breech facing down into the pouch within that), within vr_reload_pouch_sshot_contact cm: its empty chambers
//   filled (two, or one with one shell left); shut, nothing;
// - the shotgun: its port's opening facing down into the pouch (onto the shells' brass heads) within vr_reload_pouch_angle
//   degrees, within vr_reload_pouch_contact cm: a shell per touch (the port taken away and brought back for the next);
// - the nailgun, the super nailgun, the thunderbolt: with their well empty (the magazine dropped or pulled out), the well
//   along the magazines standing in the pouch (their feed end up it) within that angle and that contact: a fresh
//   magazine (min(its size, the reserve)) seated; one in already, nothing (until the gun has left the pouch). With
//   vr_reload_pouch_mag_slots (the default; the author's note 2026-10-19: the receiver had to go left or right of the
//   magazine drawn), the well's load point against each magazine drawn (VR_Reload_PouchMagDist: its top, within
//   vr_reload_pouch_mag_contact cm across it and along it, the well within vr_reload_pouch_mag_angle degrees of it).
// Not the launchers (their rounds stand nose up in the pouch and go in butt first: no way to meet them muzzle first).
// A touch counts once: the next only after the load point has left the rounds by vr_reload_pouch_clearance cm more than
// the contact (.vr_pouch_touch). The gun's hand at a holster (holstering it at the hip beside the pouch): the holster
// wins, nothing. The reserve empty: the empty pouch's knock, once a touch.

.float vr_pouch_touch; // a player's hands whose gun's load point has had its touch at the pouch (1 off, 2 main), until it
                       // leaves the rounds by the clearance

// How far `xPoint` is from the rounds standing in the ammo pouch of `p` (0 among them); 999999 without the pouch.
float(entity p, vector xPoint) VR_Reload_PouchDist =
{
    if(p.ammopouchz == '0 0 0')
    {
        return 999999;
    }
    vector c = p.ammopouchpos;
    vector d = xPoint - c;
    vector nearest = c;
    for(float i = 0; i < 3; i++)
    {
        vector a = i == 0 ? p.ammopouchx : (i == 1 ? p.ammopouchy : p.ammopouchz);
        float len2 = a * a;
        if(len2 > 0)
        {
            nearest = nearest + a * max(-1, min(1, (d * a) / len2));
        }
    }
    return vlen(xPoint - nearest);
};

// Each player frame (VR_Reload_HandFrame): a magazine with rounds left that came out of his gun by itself (B/Y's eject, a
// hit knocking it out: VR_Reload_Eject), falling into his ammo pouch, goes in as a hand letting go of it there does, drawn
// going in (vr_reload_pouch_catch; his note 2026-11-02). Within vr_reload_pouch_catch_reach cm of the rounds, the magazine's
// own radius added. A hand's or a force grab's touch, or its landing, ends that; with no room it just falls past.
void() VR_Reload_PouchCatchFrame =
{
    if(!cvar_hget(cvarh_vr_reload_pouch_catch) || self.ammopouchz == '0 0 0' || self.health <= 0)
    {
        return;
    }
    float reach = max(0, cvar_hget(cvarh_vr_reload_pouch_catch_reach)) * VRMetersToUnits() / 100;
    entity r = find(world, classname, VR_RELOAD_MAGCLASS);
    while(r)
    {
        entity next = find(r, classname, VR_RELOAD_MAGCLASS);
        if(r.vr_ammo_ejected_by == self)
        {
            if(r.fg_state != 0 || (r.flags & FL_ONGROUND))
            {
                r.vr_ammo_ejected_by = world;
            }
            else if(!VR_Reload_IsSpentMag(r) && r.velocity_z < 0 && VR_Reload_RefundFits(self, r) &&
                    VR_Reload_PouchDist(self, r.origin) <= VR_Reload_MagRadius(r.vr_ammo_wid) + reach)
            {
                float hand = r.vr_ammo_ejected_hand;
                VR_CollectFx_Note(r);
                VR_Reload_Refund(self, r, hand);
                VR_CollectFx_Send(hand, r, QVR_HS_AMMO_POUCH); // (drawn going in: vr_collect_fx)
            }
        }
        r = next;
    }
};

// Whether the gun `xWeapon` reloads at the pouch (its toggle; never the launchers).
float(float xWeapon) VR_Reload_PouchOn =
{
    if(xWeapon == WID_SHOTGUN)
    {
        return cvar_hget(cvarh_vr_reload_pouch_shot);
    }
    if(xWeapon == WID_SUPER_SHOTGUN)
    {
        return cvar_hget(cvarh_vr_reload_pouch_sshot);
    }
    if(xWeapon == WID_NAILGUN)
    {
        return cvar_hget(cvarh_vr_reload_pouch_nail);
    }
    if(xWeapon == WID_SUPER_NAILGUN)
    {
        return cvar_hget(cvarh_vr_reload_pouch_snail);
    }
    if(xWeapon == WID_LIGHTNING)
    {
        return cvar_hget(cvarh_vr_reload_pouch_light);
    }
    if(xWeapon == WID_NAILPISTOL)
    {
        return cvar_hget(cvarh_vr_reload_pouch_npistol);
    }
    return FALSE;
};

// How near (units) the load point of the gun `xWeapon` must come to the pouch's rounds.
float(float xWeapon) VR_Reload_PouchContact =
{
    return max(0, cvar_hget(xWeapon == WID_SUPER_SHOTGUN ? cvarh_vr_reload_pouch_sshot_contact :
        cvarh_vr_reload_pouch_contact)) * VRMetersToUnits() / 100;
};

// The magazines standing in the pouch for the gun `xWeapon` (a nailgun's, the super nailgun's, the thunderbolt's), as the
// clients draw them (vr_pouchitems.cpp magsShown, magSlot; view::ammoPouchMags): as many as `xHave` rounds of its ammo
// show (a nailgun's one a 24, the others' one a 36; part-filled counting) up to vr_ammo_pouch_mags_max (1..6), the first
// on the pouch's right. (The pouch shows the gun's own once its load point nears it: VR_Reload_PlayerFrame,
// VR_Reload_PouchNearHand.)
float(float xWeapon, float xHave) VR_Reload_PouchMagCount =
{
    if(xHave <= 0 || !VR_Reload_UsesMag(xWeapon))
    {
        return 0;
    }
    float most = max(1, min(6, floor(cvar_hget(cvarh_vr_ammo_pouch_mags_max))));
    float each = xWeapon == WID_NAILGUN ? 24 : (xWeapon == WID_NAILPISTOL ? 12 : 36); // (vr_pouchitems.cpp magsShown)
    return min(most, floor((xHave + each - 1) / each));
};

// The top middle of magazine `xSlot` of `xCount` drawn (vr_pouchitems.cpp magSlot: up to three in a row in the middle of
// the pouch's inside, then a row of three behind and the rest in front, each row centred; the pouch's model units: x out
// of the body, y across its width, their tops 2.9 up), through the rounds' box of `p` (.ammopouch*: the model's 1.8 0 2.2,
// half-axes 1.6, 3.6 and 0.7; vr_view.cpp ammoPouchRounds): the pouch's own transform as drawn, its scale and turn.
// (The inside's middle out of the body, the magazines' pitch across it and half a row's out: their held widths and
// thicknesses and the gaps between; cells stand in the deeper frame.)
vector(entity p, float xWeapon, float xSlot, float xCount) VR_Reload_PouchMagTop =
{
    float cx = 1.5895;
    float pitch = 2.228;
    float row = 0.6155;
    if(xWeapon == WID_SUPER_NAILGUN)
    {
        pitch = 2.392;
        row = 0.6045;
    }
    else if(xWeapon == WID_LIGHTNING)
    {
        cx = 1.83775;
        pitch = 1.825;
        row = 0.78;
    }
    else if(xWeapon == WID_NAILPISTOL)
    {
        pitch = 1.886; // (its held width 1.726 and thickness 1.227 at Size 0.52: vr_pouchitems.cpp magFeet)
        row = 0.6737;
    }
    float inRow = xCount;
    float col = xSlot;
    float x = cx;
    if(xCount > 3)
    {
        if(xSlot < 3)
        {
            inRow = 3;
            x = cx - row;
        }
        else
        {
            inRow = xCount - 3;
            col = xSlot - 3;
            x = cx + row;
        }
    }
    float y = (col - (inRow - 1) * 0.5) * pitch;
    return p.ammopouchpos + p.ammopouchz + p.ammopouchx * ((x - 1.8) / 1.6) + p.ammopouchy * (y / 3.6);
};

float vr_pouch_mag_count;  // (VR_Reload_PouchMagDist: how many magazines it measured against)
float vr_pouch_mag_slot;   // (VR_Reload_PouchMagDist: the nearest magazine's slot, -1 none; the load point's distance
float vr_pouch_mag_across; // across it from the line up its middle and its height over its top, units)
float vr_pouch_mag_up;

// How far the point `xPoint` is from the nearest magazine standing in the pouch of `p` for the gun in its `xHand`
// (vr_reload_pouch_mag_slots): the larger of its distance across that magazine and above or below its top; -1: none
// (not a magazine gun, none drawn, the per-magazine check off).
float(entity p, float xHand, vector xPoint) VR_Reload_PouchMagDist =
{
    vr_pouch_mag_slot = -1;
    float w = VRGetEntWeapon(p, xHand);
    float aid = VR_Reload_AmmoFor(p, xHand);
    if(!cvar_hget(cvarh_vr_reload_pouch_mag_slots) || !VR_Reload_UsesMag(w) || aid < 0 || p.ammopouchz == '0 0 0' ||
       VR_Reload_AmmoByMag(p, xHand)) // (ammomags: a pouch in halves: its rounds' row, the half by the well's side)
    {
        return -1;
    }
    float n = VR_Reload_PouchMagCount(w, VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid));
    vr_pouch_mag_count = n;
    vector up = normalize(p.ammopouchz);
    float best = -1;
    for(float j = 0; j < n; j++)
    {
        vector d = xPoint - VR_Reload_PouchMagTop(p, w, j, n);
        float h = d * up;
        float across = vlen(d - up * h);
        float m = max(across, fabs(h));
        if(best < 0 || m < best)
        {
            best = m;
            vr_pouch_mag_slot = j;
            vr_pouch_mag_across = across;
            vr_pouch_mag_up = h;
        }
    }
    return best;
};

float vr_pouch_contact; // (VR_Reload_PouchReach: the contact it measured against, units)

// How far the load point of the gun in `xHand` of self is from the pouch's rounds it takes: a magazine gun's from the
// nearest magazine drawn (VR_Reload_PouchMagDist, vr_reload_pouch_mag_contact); else, or none drawn, from the rounds' row
// (VR_Reload_PouchDist, VR_Reload_PouchContact). `vr_pouch_contact` the contact it must come within.
float(float xHand) VR_Reload_PouchReach =
{
    vector at = VR_HAND_FIELD(self, xHand, loadportpos, offloadportpos);
    float d = VR_Reload_PouchMagDist(self, xHand, at);
    if(d >= 0)
    {
        vr_pouch_contact = max(0, cvar_hget(cvarh_vr_reload_pouch_mag_contact)) * VRMetersToUnits() / 100;
        return d;
    }
    vr_pouch_contact = VR_Reload_PouchContact(VRGetEntWeapon(self, xHand));
    return VR_Reload_PouchDist(self, at);
};

// The hand of self whose gun's load point is at the pouch's rounds (within its contact and the clearance), a gun that
// reloads there; -1 none. (VR_Reload_PlayerFrame: the pouch shows that gun's rounds.)
float() VR_Reload_PouchNearHand =
{
    if(!self.ishuman || !VR_Reload_Immersive() || self.ammopouchz == '0 0 0')
    {
        return -1;
    }
    float clear = max(0, cvar_hget(cvarh_vr_reload_pouch_clearance)) * VRMetersToUnits() / 100;
    float best = -1;
    float bestD = 999999;
    for(float h = 0; h < 2; h++)
    {
        float w = VRGetEntWeapon(self, h);
        if(VR_Reload_AmmoFor(self, h) >= 0 && VR_Reload_PouchOn(w))
        {
            float d = VR_Reload_PouchReach(h);
            if(d <= vr_pouch_contact + clear && d < bestD)
            {
                best = h;
                bestD = d;
            }
        }
    }
    return best;
};

// How the gun in `xHand` of self lies to the rounds standing in the pouch: the cosine of its way in against theirs (a
// magazine gun's well, .loadportaxis, up along the magazines; a shotgun's port's opening, .loadportface, down into the
// pouch onto the shells' heads; the open super shotgun's breech the same); -2: no way known (a bot's).
float(float xHand, float xWeapon) VR_Reload_PouchCos =
{
    vector up = normalize(self.ammopouchz);
    vector way = VR_Reload_UsesMag(xWeapon) ? VR_HAND_FIELD(self, xHand, loadportaxis, offloadportaxis)
                                            : VR_HAND_FIELD(self, xHand, loadportface, offloadportface);
    if(way == '0 0 0')
    {
        return -2;
    }
    return normalize(way) * (VR_Reload_UsesMag(xWeapon) ? up : up * -1);
};

// Each player frame, for each hand of self (VR_Reload_HandFrame): the gun's load point at the pouch's rounds, its touch.
void(float xHand) VR_Reload_PouchFrame =
{
    float bit = xHand == cVR_MainHand ? 2 : 1;
    float w = VRGetEntWeapon(self, xHand);
    float aid = VR_Reload_AmmoFor(self, xHand); // (-1: not immersive, a bot, a gun that isn't loaded by hand)
    if(aid < 0 || self.health <= 0 || !VR_Reload_PouchOn(w) || self.ammopouchz == '0 0 0')
    {
        self.vr_pouch_touch = self.vr_pouch_touch - (self.vr_pouch_touch & bit);
        return;
    }
    float d = VR_Reload_PouchReach(xHand);
    float contact = vr_pouch_contact;
    float slot = vr_pouch_mag_slot; // (a magazine drawn in the pouch it is measured against; -1 the rounds' row)
    if(d > contact +max(0, cvar_hget(cvarh_vr_reload_pouch_clearance)) * VRMetersToUnits() / 100)
    {
        self.vr_pouch_touch = self.vr_pouch_touch - (self.vr_pouch_touch & bit); // (well away: the next touch counts)
    }
    if(d > contact || (self.vr_pouch_touch & bit) || (!deathmatch && time < self.vr_readytime))
    {
        return;
    }
    float ssg = VR_Reload_SsgBreaks(self, xHand);
    float widow = AD_WidowmakerIn(self, xHand); // (AD support: its tube, a handful a touch)
    float mag = VR_Reload_UsesMag(w);
    float debug = cvar_hget(cvarh_vr_reload_debug);
    float hs = VR_HAND_FIELD(self, xHand, mainhand_hotspot, offhand_hotspot);
    if(hs == QVR_HS_LEFT_HIP_HOLSTER || hs == QVR_HS_RIGHT_HIP_HOLSTER || hs == QVR_HS_LEFT_SHOULDER_HOLSTER ||
       hs == QVR_HS_RIGHT_SHOULDER_HOLSTER || hs == QVR_HS_LEFT_UPPER_HOLSTER || hs == QVR_HS_RIGHT_UPPER_HOLSTER)
    {
        if(debug >= 2)
        {
            dprint(sprintf("reload: hand %g's gun at the pouch from a holster (%g): the holster wins\n", xHand, hs));
        }
        return; // (holstering it beside the pouch: no reload)
    }
    if(mag && VR_Reload_MagIn(self, xHand))
    {
        self.vr_pouch_touch = self.vr_pouch_touch | bit; // (a magazine in: nothing, until the gun has left the pouch)
        if(debug)
        {
            VR_Reload_Log(sprintf("hand %g's gun at the pouch with a magazine in: nothing", xHand));
        }
        return;
    }
    float clip = VRGetEntWeaponClip(self, xHand);
    float size = VR_ClipSizeIn(self, xHand);
    float room = size - clip;
    if((ssg && !VR_Reload_SsgIsOpen(self, xHand)) || (!mag && room <= 0))
    {
        return; // (shut, or full: nothing)
    }
    if(mag && VR_Reload_AmmoByMag(self, xHand))
    {
        // (ammomags: the pouch in halves: the kind of the half its well is over, the basic on the right.)
        aid = VR_Reload_KindAid(self, xHand, VR_Reload_PouchLeftHalf(self, VR_HAND_FIELD(self, xHand, loadportpos,
            offloadportpos)));
    }
    float most = cvar_hget(ssg ? cvarh_vr_reload_pouch_sshot_angle :
        (slot >= 0 ? cvarh_vr_reload_pouch_mag_angle : cvarh_vr_reload_pouch_angle));
    float c = VR_Reload_PouchCos(xHand, w);
    float cm = 100 / VRMetersToUnits();
    if(debug >= 2 && slot >= 0)
    {
        dprint(sprintf("reload: hand %g's well at the pouch's magazine %g: %.1f cm across it, %.1f cm over its top "
            "(within %.1f), cosine %.2f along it\n", xHand, slot, vr_pouch_mag_across * cm, vr_pouch_mag_up * cm,
            contact * cm, c));
    }
    if(most < 180 && c < cos(max(0, most) * 0.0174533))
    {
        if(debug >= 2)
        {
            dprint(sprintf("reload: hand %g's gun at the pouch lying off its rounds (cosine %.2f; within %g degrees): "
                "nothing\n", xHand, c, most));
        }
        return;
    }
    self.vr_pouch_touch = self.vr_pouch_touch | bit;
    float have = VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
    if(have < 1)
    {
        VR_Reload_Haptic(self, xHand, 0.12, 30, 0.8);
        VR_Reload_Sound(self, VRGetGunChannel(xHand), "vr/reload_empty.wav", 0.8);
        VR_Reload_Log(sprintf("hand %g's gun at the pouch: the pouch is empty", xHand));
        return;
    }
    vector top = self.ammopouchpos + self.ammopouchz; // (where its rounds' tops are; the magazine's own, one met)
    if(slot >= 0)
    {
        top = VR_Reload_PouchMagTop(self, w, slot, vr_pouch_mag_count);
        if(debug)
        {
            VR_Reload_Log(sprintf("hand %g's well met the pouch's magazine %g (%.1f cm across it, %.1f cm over its top)",
                xHand, slot, vr_pouch_mag_across * cm, vr_pouch_mag_up * cm));
        }
    }
    if(mag)
    {
        // A fresh magazine, seated as one let go of into the well (VR_Reload_SeatMagInto: its sound, its buzz).
        entity r = spawn();
        r.classname = VR_RELOAD_MAGCLASS;
        r.vr_ammo_wid = w;
        r.vr_ammo_aid = aid;
        r.vr_ammo_count = min(size, have); // (its own size: AD support, the Plasma Gun's cell holds fewer)
        setorigin(r, top);
        VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, r.vr_ammo_count);
        vr_reload_by_pouch = TRUE;
        VR_Reload_SeatMagInto(xHand, r, FALSE);
        vr_reload_by_pouch = FALSE;
        return;
    }
    // Shells: the shotgun one a touch, the super shotgun its empty chambers; into the gun as one pushed into its port
    // (VR_Reload_LoadInto's sound and buzz; drawn sliding in from the pouch: vr_collectfx.cpp's "into the gun").
    float n = ssg ? min(room, have) : (widow ? min(min(room, have), max(1, rint(cvar_hget(cvarh_vr_ad_widowmaker_handful)))) : 1);
    VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, n);
    VRSetEntWeaponClip(self, xHand, clip + n);
    VR_Reload_AmmoChanged(self);
    VR_Reload_ShellsIn(self, VRGetGunChannel(xHand), n);
    VR_Reload_Haptic(self, xHand, 0.08, 70, 0.7);
    if(ssg)
    {
        self.vr_ssg_loaded = time;
    }
    entity t = spawn(); // (only for the model's index: never sent)
    setmodel(t, n >= 2 ? VR_RELOAD_PAIR : VR_RELOAD_SHELL);
    collectfx(VRGetOtherHand(xHand), world, QVR_CFX_INTO_GUN, t.modelindex, top, vectoangles(self.ammopouchz * -1));
    remove(t);
    VR_Anim_Event(self, "rounds_in", xHand, "from the pouch"); // (the animation recorder's: vr_animrec.cpp)
    VR_Reload_Log(sprintf("%g into the gun (hand %g) from the pouch: its magazine %g of %g, %g in the reserve", n, xHand,
        clip + n, size, VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
    if(clip + n >= size)
    {
        VR_Reload_Sound(self, CHAN_AUTO, "vr/reload_full.wav", 1);
        VR_Reload_Haptic(self, xHand, 0.14, 50, 0.9);
        VR_Reload_Log("the gun is full now");
    }
};

// ----------------------------------------------------------------------------
// Guns lying about (the author's note vrfiringrange_2026-10-08_10-31-35: a magazine or a shell couldn't go into a gun in
// prop form; the prop and the held gun should do most of the same): a gun lying as a prop (thrown_weapon: dropped,
// thrown, on a table) loads as a held one does, by hand and by contact: shells into the shotgun's port and the open super
// shotgun's barrels, a magazine into its empty well, a launcher's round into its muzzle. The rounds stay with the weapon
// (its record's magazine, .weaponinst.wi_clip; a magazine seated clears its QVR_WPNFLAG_NOMAG), so the hand that picks
// it up has them. Its load point is the engine's (loadportof: from its model as it lies, the super shotgun's turned down
// with its barrels open), its collision its drawn shape in convex pieces (vr_box3d.cpp gunPieces: the port and the wells
// open); a loose round that fits passes through it within the leniency (.vr_ammo_passgun: the engine's preSolve), as
// through a held gun.
// Held-only still: the magazine's pull and B/Y's eject (the gun must be held to pull against, or its button pressed),
// the bump that knocks a magazine out and the hits that break the super shotgun open or shut (the other hand's blows at
// the gun one hand holds), the flick, the ammo button's press (the hand's own gun's).

.entity vr_ammo_passgun; // a loose round passing through a gun lying about to its load point (VR_Reload_PropsFrame;
                         // the engine's vr_box3d.cpp preSolve)
.entity vr_ammo_tapped;  // a round held at a lying gun that can't take it (full, shut, the wrong way round): that gun,
                         // tapped once (until the round leaves its port)
float vr_reload_props_time; // (VR_Reload_PropsFrame: once a frame)

// The ammo whose rounds the gun lying as `g` takes, if it loads by hand (immersive); else -1.
float(entity g) VR_Reload_PropAmmoFor =
{
    if(g.classname != "thrown_weapon" || !g.weaponinst || !VR_Reload_ManualForInst(g.weapon, g.weaponinst))
    {
        return -1;
    }
    return WeaponIdToAmmoId(g.weapon, g.weaponflags);
};

// Whether the round `r` is for the gun lying as `g`: its ammo; a magazine its gun's, a launcher's round its launcher's.
float(entity g, entity r) VR_Reload_PropTakes =
{
    float w = g.weapon;
    if(VR_Reload_PropAmmoFor(g) != r.vr_ammo_aid || r.vr_ammo_front != (VR_Reload_IsFront(w) ? w : 0))
    {
        return FALSE;
    }
    if(r.vr_ammo_wid)
    {
        return r.vr_ammo_wid == w;
    }
    return !VR_Reload_UsesMag(w);
};

// Whether the gun lying as `g` has room for `r` now: a magazine its well empty; a round a place in it, the super shotgun
// open.
float(entity g, entity r) VR_Reload_PropRoom =
{
    float w = g.weapon;
    if(r.vr_ammo_wid)
    {
        return (g.weaponflags & QVR_WPNFLAG_NOMAG) != 0;
    }
    if(w == WID_REVOLVER)
    {
        return FALSE; // (the heavy revolver lies shut: its cylinder swings out in the hand)
    }
    if(w == WID_SUPER_SHOTGUN && !(g.weaponflags & QVR_WPNFLAG_SSG_OPEN) && !AD_Widowmaker(g.weaponinst))
    {
        return FALSE;
    }
    return g.weaponinst.wi_clip < VR_ClipSizeOf(w, g.weaponinst);
};

// Whether `r` lies the way it goes into the gun lying as `g` (its .loadportaxis): a launcher's round butt first within
// vr_reload_front_angle (a proximity grenade any way round); loose (`xLoose`), a shell's open end along the tube or the
// barrels, a magazine's feed end up the well, within vr_reload_contact_angle (held, any way: as into a held gun).
float(entity g, entity r, float xLoose) VR_Reload_PropLies =
{
    if(r.vr_ammo_front == WID_PROXIMITY_GUN || (!r.vr_ammo_front && !xLoose))
    {
        return TRUE;
    }
    float most = cvar_hget(cvarh_vr_reload_contact_angle);
    if(r.vr_ammo_front)
    {
        most = xLoose ? max(most, cvar_hget(cvarh_vr_reload_front_angle)) : cvar_hget(cvarh_vr_reload_front_angle);
    }
    most = max(0, min(89, most));
    return VR_Reload_RoundAxis(r) * normalize(g.loadportaxis) >= cos(most * 0.0174533);
};

// The round `r` (its model as it is now: of a pair with one place, a single shell) went into the gun lying as `g`, from
// `xHand` of a player or a loose one by contact (dropped on it, thrown in): drawn sliding in as into a held gun on every
// client that can see the gun (vr_collectfx.cpp, QVR_CFX_INTO_PROP: the engine sends it so, whoever self is; the
// author's notes vrfiringrange_2026-10-08_14-18-22, it went in at once, and of 2026-10-08, a loose one still did). Not a
// magazine (it seats at once, as into a held gun).
void(entity g, entity r, float xHand) VR_Reload_PropSlide =
{
    if(r.vr_ammo_wid)
    {
        return;
    }
    collectfx(xHand, g, QVR_CFX_INTO_PROP, r.modelindex, r.origin, r.angles);
};

// The round `r` goes into the gun lying as `g` (which takes it and has room), from `xHand` of the player `xBy` (world: a
// loose one by contact): a magazine seats (its rounds the gun's), shells go in as many as fit. TRUE if `r` is used up.
float(entity g, entity r, entity xBy, float xHand) VR_Reload_IntoProp =
{
    float w = g.weapon;
    float n = r.vr_ammo_count;
    string how = xBy ? "from a hand" : "a loose round by contact";
    if(r.vr_ammo_wid)
    {
        // (AD support: a fuller cell than the Plasma Gun holds: it takes its own, the rest back to the hand's pouch.)
        n = min(n, VR_ClipSizeOf(w, g.weaponinst));
        if(xBy && r.vr_ammo_count > n)
        {
            VR_AmmoUtil_AddAmmoCountByAmmoId(xBy, r.vr_ammo_aid, r.vr_ammo_count - n);
        }
        g.weaponinst.wi_clip = n;
        g.weaponflags = g.weaponflags - (g.weaponflags & QVR_WPNFLAG_NOMAG);
        VR_Reload_Sound(g, CHAN_AUTO, "vr/reload_mag_in.wav", 1);
        VR_Reload_Log(sprintf("%s seated in the %s lying about (%s): it holds %g", VR_Reload_Desc(r), g.netname, how, n));
        r.vr_ammo_count = 0;
    }
    else
    {
        float clip = g.weaponinst.wi_clip;
        n = min(n, VR_ClipSizeOf(w, g.weaponinst) - clip);
        g.weaponinst.wi_clip = clip + n;
        r.vr_ammo_count = r.vr_ammo_count - n;
        VR_Reload_ShellsIn(g, CHAN_AUTO, n);
        VR_Reload_Log(sprintf("%g into the %s lying about (%s): its magazine %g of %g", n, g.netname, how, clip + n,
            VR_ClipSizeOf(w, g.weaponinst)));
        if(clip + n >= VR_ClipSizeOf(w, g.weaponinst))
        {
            VR_Reload_Sound(g, CHAN_AUTO, "vr/reload_full.wav", 1);
        }
    }
    if(xBy)
    {
        VR_Reload_Haptic(xBy, xHand, 0.06, 150, 0.9); // (the round pushed home)
    }
    if(r.vr_ammo_count > 0)
    {
        VR_Reload_SetModel(r); // (a pair's other shell, still in the fingers, or lying)
        VR_Reload_PropSlide(g, r, xHand);
        return FALSE;
    }
    VR_Reload_PropSlide(g, r, xHand);
    if(xBy)
    {
        VR_Hand_Release(xBy, xHand, "reload");
        r.carry_player = world;
    }
    remove(r);
    return TRUE;
};

// The round `r` at the gun lying as `g` this frame: held in a hand, within the gun's radius (a magazine's added) of its
// load point it goes in (the wrong way round, or no room: a dull tap, once); loose, as VR_Reload_LooseFrame takes one
// into a held gun (within the radius and vr_reload_contact_leniency, from the opening's side, lying right; through
// the gun within the leniency more).
void(entity g, entity r) VR_Reload_PropRound =
{
    vector port = g.loadportpos;
    float radius = VR_Reload_PortRadiusOf(g.weapon, g.weaponinst);
    float within = radius + VR_Reload_MagRadius(r.vr_ammo_wid);
    float d;
    if(r.carry_player)
    {
        entity p = r.carry_player;
        float hand = -1;
        if(VR_Carry_Held(p, cVR_MainHand) == r)
        {
            hand = cVR_MainHand;
        }
        else if(VR_Carry_Held(p, cVR_OffHand) == r)
        {
            hand = cVR_OffHand;
        }
        if(hand < 0 || !p.ishuman || p.health <= 0 || !VR_Reload_PropTakes(g, r))
        {
            return;
        }
        d = vlen(VR_Reload_RoundRef(r) - port);
        if(d > within)
        {
            if(r.vr_ammo_tapped == g)
            {
                r.vr_ammo_tapped = world;
            }
            return;
        }
        if(!VR_Reload_PropRoom(g, r) || !VR_Reload_PropLies(g, r, FALSE))
        {
            if(r.vr_ammo_tapped != g)
            {
                r.vr_ammo_tapped = g;
                VR_Reload_Haptic(p, hand, 0.06, 40, 0.6);
                VR_Reload_Sound(g, CHAN_AUTO, "vr/reload_blocked.wav", 1);
                VR_Reload_Log(sprintf("%s held at the %s lying about: it can't take it (full, shut, or the wrong way "
                    "round)", VR_Reload_Desc(r), g.netname));
            }
            return;
        }
        VR_Reload_IntoProp(g, r, p, hand);
        return;
    }
    if(!cvar_hget(cvarh_vr_reload_contact) || r.fg_state == 1 ||
       time < r.vr_ammo_fresh_at + max(0, cvar_hget(cvarh_vr_reload_eject_cooldown)))
    {
        return; // (just out of a held gun: not into one lying under it at once)
    }
    if(VR_Reload_PropAmmoFor(g) != r.vr_ammo_aid)
    {
        return; // (the wrong ammo: VR_Reload_PropTakes below would say no; skips the distance work)
    }
    float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
    d = VR_Reload_LooseDist(r, port);
    float side = (VR_Reload_RoundRef(r) - port) * g.loadportface;
    if(d <= within + 2 * lenient && side >= -0.5 * radius && VR_Reload_PropTakes(g, r) && VR_Reload_PropRoom(g, r) &&
       VR_Reload_PropLies(g, r, TRUE))
    {
        r.vr_ammo_passgun = g; // (through its collision, which may cover the port: the engine's preSolve)
        if(d <= within + lenient)
        {
            VR_Reload_IntoProp(g, r, world, 0);
        }
    }
};

// Once a frame (StartFrame): each round (loose, or in a hand) at each gun lying about that loads by hand
// (VR_Reload_PropRound), with the gun's load point from the engine as it lies now (loadportof).
void() VR_Reload_PropsFrame =
{
    if(vr_reload_props_time == time)
    {
        return;
    }
    vr_reload_props_time = time;
    entity r = VR_Reload_NextRound(world);
    if(!r || !VR_Reload_Immersive())
    {
        return;
    }
    while(r)
    {
        r.vr_ammo_passgun = world; // (set again below while it is at one)
        r = VR_Reload_NextRound(r);
    }
    float open = cvar_hget(cvarh_vr_reload_ssg_open_angle);
    entity g = find(world, classname, "thrown_weapon");
    while(g)
    {
        entity nextGun = find(g, classname, "thrown_weapon");
        float ssgOpen = g.weapon == WID_SUPER_SHOTGUN && (g.weaponflags & QVR_WPNFLAG_SSG_OPEN);
        if(VR_Reload_PropAmmoFor(g) >= 0 && loadportof(g, ssgOpen ? open : 0))
        {
            r = VR_Reload_NextRound(world);
            while(r)
            {
                entity next = VR_Reload_NextRound(r);
                VR_Reload_PropRound(g, r);
                r = next;
            }
        }
        g = nextGun;
    }
};

// A level's end (SetChangeParms; self is the player): a round in a hand goes back into the reserve, so that it goes on
// with the player (one lying about stays behind with the level).
void() VR_Reload_LevelEnd =
{
    for(float h = 0; h < 2; h++)
    {
        float hand = h ? cVR_MainHand : cVR_OffHand;
        entity r = VR_Carry_Held(self, hand);
        if(r != world && VR_Reload_IsRound(r))
        {
            VR_Reload_Refund(self, r, hand);
        }
    }
};
