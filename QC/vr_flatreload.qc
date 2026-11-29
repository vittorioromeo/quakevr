// ----------------------------------------------------------------------------
// Flat-screen play's reload (-flatscreenmode; docs/vr-port/FLATPLAY.md, "Reloading"; his words 2026-11-08)
// ----------------------------------------------------------------------------
//
// Every gun of a flat-screen player has its clip (vr_flat_reload; VRIsWeaponReloadingEnabled), reloaded as VR's Hip
// Holsters mode reloads it (VRTryReloadWeapon: the same clip and reserve sums, the same sounds), but started only by R
// (vr_flat_key_reload: impulse 55, every hand whose gun can take rounds) or by an empty clip (vr_flat_autoreload). Never
// by a holster his hand passes, a flick or a button (vr_wpnholster.qc's vr_flatreload_go gate).
//
// A reload is a trip: the gun's hand goes down to the nearest hip holster (vr_flat_reload_down seconds; the rounds go in
// as it gets there), stays (vr_flat_reload_hold), and comes back (vr_flat_reload_up). The client draws it from
// STAT_QVR_FLATRELOAD (.vr_flatrl: 1 the off hand, 2 the main; vr_flatreload.cpp), with the same times. The hand
// doesn't fire for the whole trip (weapons.qc). Another weapon in the hand (a switch, Q's swap, a drop, a throw) cancels it:
// before the hip nothing moved, after it the rounds are in.
//
// The guns' own parts, as VR's immersive reloading moves them (his words 2026-11-10; the same functions, vr_reload.qc and
// vr_revolver.qc, so the same sounds, casings and physical magazines, its caps on rounds lying about):
//   - the super shotgun fired empty breaks open by itself vr_flat_ssg_break_delay after the shot (vr_flat_ssg_break:
//     VR_Reload_SsgBreak, its spent shells thrown out; open it only dry-clicks), and the reload snaps it shut
//     vr_flat_reload_close_delay after its rounds go in at the hip (VR_Reload_SsgClose);
//   - a magazine gun (VR_Reload_UsesMag) fired empty drops its magazine vr_flat_mag_eject_delay after its last round
//     (vr_flat_mag_eject: VR_Reload_EjectOut, as VR's eject button, pushed out at vr_flat_mag_eject_speed; the nail pistol's
//     slides out of its grip first); none in (QVR_WPNFLAG_NOMAG, the clients draw none) until the reload seats a new one at
//     the hip. A clip not yet empty reloaded by R keeps its magazine (its rounds back into the reserve, as before);
//   - the revolver fired empty swings its cylinder out by itself vr_flat_revolver_open_delay after its last shot, its spent
//     shells thrown out (his words 2026-11-10: "the revolver cylinder to automatically get ejected when all shots were
//     fired"), and only dry-clicks out; a reload with live rounds left swings it out as the trip starts, only the spent
//     ones out (vr_rv_keep_live). Either way it swings home vr_flat_reload_close_delay after the rounds go in
//     (vr_flat_revolver_eject).
// Anything still due when the hand gets to the hip is done there first (an empty gun reloaded at once: R, Auto Reload).
//
// developer 1 prints each step ("flat reload: ...").

.float vr_flatrl;        // the hands on the trip (1 off, 2 main: STAT_QVR_FLATRELOAD); + 4 off, 8 main: in place, no trip
                         // drawn (a gun stuck by its bayonet, the hand on it: it reloads where it is, still stuck)
.float vr_flatrl_unl0;   // the off hand's gun (its weapon id) emptied by the holster menu's UNLOAD: not auto reloaded
.float vr_flatrl_unl1;   // the main hand's (VR_FlatReload_HandFrame; 0 none)
.float vr_flatrl_full;   // the hands whose UNLOAD is greyed, its rounds having no room in the reserve (1 off, 2 main:
                         // STAT_QVR_FLATUNLOADFULL; VR_FlatReload_HandFrame); + 4 off, 8 main: that hand's weapon too
                         // big for a holster (the holster menu's drag); + 16 off, 32 main: UNLOAD would move rounds now;
                         // the hand grenade held: 1 .. 3 * 64 off, * 256 main (VR_FlatReload_HandFrameOn, grenhold)
.float vr_flatrl_due0;   // the off hand's gun fired empty: when it breaks open or drops its magazine (0 nothing due),
.float vr_flatrl_due1;   // the main hand's
.entity vr_flatrl_duei0; // and the gun's record it is for
.entity vr_flatrl_duei1;
.float vr_flatrl_shut0;  // the off hand's trip opened its gun (the super shotgun, the revolver's cylinder): shut it after
.float vr_flatrl_shut1;  // the rounds go in
float vr_rv_keep_live;   // (VR_Revolver_Eject: only the spent shells out)
.float vr_flatrl_rvej0;  // the off hand's revolver swung out: when its shells go (0 none: VR_FlatReload_RvEjectFrame),
.float vr_flatrl_rvej1;  // the main hand's
.float vr_flatrl_rvat0;  // and when it swung out
.float vr_flatrl_rvat1;
.entity vr_flatrl_rvi0;  // and the gun's record
.entity vr_flatrl_rvi1;
// The drawn cylinder's swing out (Quake/vr/vr_view.cpp: rvSwingOut 95 degrees at rvSwingOutSpeed 700 a second): its shells
// leave once it is fully out (his note 2026-11-10: "The cylinder should be fully open before the shells are ejected").
float VR_FLATRL_RV_SWING_TIME = 0.1357;
void(float xHand, entity r, string xHow) VR_Revolver_Open; // (vr_revolver.qc)
void(float xHand, entity r, string xHow) VR_Revolver_Close;
void(float xHand, entity r, string xHow, vector xPush) VR_Revolver_Eject;
float(entity r) VR_Revolver_IsOut;
void(entity r) VR_Revolver_Home;
float(entity r, float xState) VR_Revolver_Count;
// A gun stuck by its bayonet with the hand on it (attach2): reloaded where it is, the hand taking it on for its frames as for
// its shots (vr_propfire.qc).
entity(entity p, float xHand) VR_PropFire_Held;
void(entity w, float xHand) VR_PropFire_Begin;
void(entity w, float xHand) VR_PropFire_End;
.float vr_flatrl_at0;    // the off hand's: when its trip started,
.float vr_flatrl_at1;    // the main hand's
.float vr_flatrl_done0;  // whether its rounds went in
.float vr_flatrl_done1;
.entity vr_flatrl_inst0; // the gun's record it is for
.entity vr_flatrl_inst1;

float(float xHand) VR_FlatReload_Bit =
{
    return xHand == cVR_MainHand ? 2 : 1;
};

string(float xHand) VR_FlatReload_HandName =
{
    return xHand == cVR_MainHand ? "main" : "off";
};

// SetNewParms (client.qc): whether a new game's player takes his weapons by the flat-screen weapon cycle, not from his
// holsters: flat-screen play with its holsters off (vr_flat_holsters 0: 1 and 2 cycle what he collected, each gun taken
// loaded from the reserve, VR_FlatReload_CycleIn; the holster menu closed). His starting shotgun is then left unloaded
// in its holster, which he never draws from (its rounds would be hidden there). With the holsters on (the default) he
// draws it from the hip as a headset does, so its own magazine comes full (2026-11-10: it was drawn empty, the preload
// skipped for every flat-screen game). He isn't known to yet when his first parms are made (.vr_flatscreen comes with
// his moves): self if he is, else the local game's mode (vr_flatplay, set by the engine; single player only, where his
// is the only client).
float() VR_FlatReload_NewGameCycles =
{
    if(cvar_hget(cvarh_vr_flat_holsters) != 0)
    {
        return FALSE;
    }
    if(self.classname == "player" && VR_FlatPlay(self))
    {
        return TRUE;
    }
    return !deathmatch && !coop && cvar_hget(cvarh_vr_flatplay);
};

float(entity p, float xHand) VR_FlatReload_Busy =
{
    return (p.vr_flatrl & VR_FlatReload_Bit(xHand)) != 0;
};

float() VR_FlatReload_DownTime = { return max(0.05, cvar_hget(cvarh_vr_flat_reload_down)); };
float() VR_FlatReload_HoldTime = { return max(0, cvar_hget(cvarh_vr_flat_reload_hold)); };
float() VR_FlatReload_UpTime = { return max(0.05, cvar_hget(cvarh_vr_flat_reload_up)); };

// The reserve the gun in `xHand` of self loads from; 0 for a hand with none (empty, a fist, a melee weapon: AID_NONE,
// which VR_AmmoUtil_GetAmmoCountByAmmoId asserts on). Until 2026-11-09 R with nothing to reload (the nail pistol with
// no nails) printed both hands' storage, the empty off hand's too: "Assertion failure! ... at 34".
float(float xHand) VR_FlatReload_Storage =
{
    if(VRIsHandWeaponless(self, xHand)) { return 0; }
    float aid = WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
    return aid == AID_NONE ? 0 : VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
};

// Whether the gun in `xHand` of self can take rounds now: a flat-screen player's, reloading (a gun with a clip), held by
// its handle, its clip not full, its reserve not empty (VRTryReloadWeapon's own tests).
float(float xHand) VR_FlatReload_Can =
{
    if(!VR_FlatPlay(self) || !self.ishuman || self.health <= 0 || VRIsHandWeaponless(self, xHand))
    {
        return FALSE;
    }
    float w = VRGetEntWeapon(self, xHand);
    float f = VRGetEntWeaponFlags(self, xHand);
    if(f & QVR_WPNFLAG_FOREGRIP_CARRIED)
    {
        return FALSE;
    }
    return VRIsWeaponReloadingEnabledFor(self, xHand) && VRGetEntWeaponClip(self, xHand) < VR_ClipSizeIn(self, xHand) &&
           PlayerHasAmmoForWeapon(self, w, f);
};

// Whether the gun in `xHand` of `p` is a super shotgun that breaks open after its shots (a flat-screen player's with clips,
// vr_flat_ssg_break; not the Widowmaker: its shells go as it fires). (Declared in vr_reload.qc: VR_Reload_SsgFired keeps
// its spent shells in, VR_Reload_SsgIsOpen dry-clicks it open.)
float(entity p, float xHand) VR_FlatReload_SsgBreaks =
{
    return VR_FlatPlay(p) && cvar_hget(cvarh_vr_flat_ssg_break) && VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN &&
           !AD_WidowmakerIn(p, xHand) && VRIsWeaponReloadingEnabledFor(p, xHand);
};

// Whether the gun in `xHand` of self drops its magazine when empty (vr_flat_mag_eject; held by its handle).
float(float xHand) VR_FlatReload_MagEjects =
{
    return VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_mag_eject) && VR_Reload_UsesMag(VRGetEntWeapon(self, xHand)) &&
           !(VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED) && VRIsWeaponReloadingEnabledFor(self, xHand);
};

// Whether the gun in `xHand` of self is the revolver whose cylinder swings out by itself (vr_flat_revolver_eject).
float(float xHand) VR_FlatReload_RevolverOpens =
{
    return VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_revolver_eject) && VRGetEntWeapon(self, xHand) == WID_REVOLVER &&
           VRGetEntWeaponInst(self, xHand) != world && VRIsWeaponReloadingEnabledFor(self, xHand);
};

// Whether the gun in `xHand` of self is fired empty with something to throw out: a closed super shotgun's spent shells,
// a magazine gun's empty magazine (in, not already sliding out), the revolver's spent shells (its cylinder home).
float(float xHand) VR_FlatReload_EjectWanted =
{
    if(VRIsHandWeaponless(self, xHand) || VRGetEntWeaponClip(self, xHand) > 0)
    {
        return FALSE;
    }
    float f = VRGetEntWeaponFlags(self, xHand);
    if(VR_FlatReload_SsgBreaks(self, xHand))
    {
        return !(f & QVR_WPNFLAG_SSG_OPEN) && VR_Reload_SsgSpentOf(f) > 0;
    }
    if(VR_FlatReload_RevolverOpens(xHand))
    {
        entity r = VRGetEntWeaponInst(self, xHand);
        return !VR_Revolver_IsOut(r) && VR_Revolver_Count(r, 2) > 0;
    }
    return VR_FlatReload_MagEjects(xHand) && !(f & QVR_WPNFLAG_NOMAG) && !(self.vr_mag_out & VR_FlatReload_Bit(xHand));
};

void(float xHand, float xDue) VR_FlatReload_SetDue =
{
    if(xHand == cVR_MainHand)
    {
        self.vr_flatrl_due1 = xDue;
        self.vr_flatrl_duei1 = VRGetEntWeaponInst(self, xHand);
    }
    else
    {
        self.vr_flatrl_due0 = xDue;
        self.vr_flatrl_duei0 = VRGetEntWeaponInst(self, xHand);
    }
};

// The revolver in `xHand` of self swings its cylinder out (`xHow`, for the log); its spent shells leave once it is fully
// out and vr_flat_revolver_eject_delay after (VR_FlatReload_RvEjectFrame).
void(float xHand, string xHow) VR_FlatReload_RvOpen =
{
    entity r = VRGetEntWeaponInst(self, xHand);
    VR_Revolver_Open(xHand, r, xHow);
    float at = time + VR_FLATRL_RV_SWING_TIME + max(0, cvar_hget(cvarh_vr_flat_revolver_eject_delay));
    if(xHand == cVR_MainHand)
    {
        self.vr_flatrl_rvej1 = at;
        self.vr_flatrl_rvat1 = time;
        self.vr_flatrl_rvi1 = r;
    }
    else
    {
        self.vr_flatrl_rvej0 = at;
        self.vr_flatrl_rvat0 = time;
        self.vr_flatrl_rvi0 = r;
    }
};

// Each frame (`xNow`: the hand at the hip, its rounds about to go in: now whatever the time): the swung-out revolver's
// spent shells out when their time comes (only the spent: the live ones stay in), if it is the same gun, still out.
void(float xHand, float xNow) VR_FlatReload_RvEjectFrame =
{
    float main = xHand == cVR_MainHand;
    float at = main ? self.vr_flatrl_rvej1 : self.vr_flatrl_rvej0;
    if(!at || (!xNow && time < at - 0.001))
    {
        return;
    }
    entity r = main ? self.vr_flatrl_rvi1 : self.vr_flatrl_rvi0;
    float since = time - (main ? self.vr_flatrl_rvat1 : self.vr_flatrl_rvat0);
    if(main)
    {
        self.vr_flatrl_rvej1 = 0;
    }
    else
    {
        self.vr_flatrl_rvej0 = 0;
    }
    if(r == world || VRGetEntWeaponInst(self, xHand) != r || !VR_Revolver_IsOut(r))
    {
        return;
    }
    vr_rv_keep_live = TRUE;
    VR_Revolver_Eject(xHand, r, "flat-screen play: swung out", '0 0 0');
    vr_rv_keep_live = FALSE;
    dprint(sprintf("flat reload: %s hand: the revolver's shells out %.3f s after it swung out\n", VR_FlatReload_HandName(xHand),
        since));
};

// Throws it out now (VR_FlatReload_EjectWanted): the super shotgun broken open, the magazine let out.
void(float xHand, string xWhy) VR_FlatReload_EjectNow =
{
    VR_FlatReload_SetDue(xHand, 0);
    if(!VR_FlatReload_EjectWanted(xHand))
    {
        return;
    }
    string how = strcat("flat-screen play: ", xWhy);
    if(VR_FlatReload_SsgBreaks(self, xHand))
    {
        vr_ssg_eject_after_open = TRUE; // (its shells out once it is drawn fully open: vr_flat_ssg_eject_delay)
        VR_Reload_SsgBreak(self, xHand, how);
        vr_ssg_eject_after_open = FALSE;
    }
    else if(VR_FlatReload_RevolverOpens(xHand))
    {
        // Its cylinder out, its spent shells out (VR's own: the casings, the sounds); it stays out until the reload.
        VR_FlatReload_RvOpen(xHand, how);
    }
    else
    {
        VR_Reload_EjectOut(self, xHand, max(0, cvar_hget(cvarh_vr_flat_mag_eject_speed)), how);
    }
    dprint(sprintf("flat reload: %s hand: %s (weapon %g, flags %g)\n", VR_FlatReload_HandName(xHand), how,
        VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)));
};

// Each frame, each hand of a flat-screen player: a gun fired empty breaks open or drops its magazine after its delay
// (the gun changed meanwhile: nothing); a gun loaded with no magazine in or broken open (a weapon cycled in loaded, a
// pickup) has them back, as a loaded gun does.
void(float xHand) VR_FlatReload_CloseDueFrame;
void(float xHand) VR_FlatReload_EjectFrame =
{
    VR_FlatReload_CloseDueFrame(xHand);
    float main = xHand == cVR_MainHand;
    float due = main ? self.vr_flatrl_due1 : self.vr_flatrl_due0;
    entity dueInst = main ? self.vr_flatrl_duei1 : self.vr_flatrl_duei0;
    if(self.health <= 0 || !VR_FlatReload_EjectWanted(xHand) || (due && dueInst != VRGetEntWeaponInst(self, xHand)))
    {
        if(due)
        {
            VR_FlatReload_SetDue(xHand, 0);
        }
        float f = VRGetEntWeaponFlags(self, xHand);
        // (Not a super shotgun its procedural reload holds open, or left open for its close: reloadsys.)
        if(self.health > 0 && !VR_FlatReload_Busy(self, xHand) && !VRIsHandWeaponless(self, xHand) &&
           VRGetEntWeaponClip(self, xHand) > 0 && !VR_FlatReload_ProcIn(self, xHand) && self.vr_fprl_closeh != xHand + 1)
        {
            if((f & QVR_WPNFLAG_NOMAG) && VR_FlatReload_MagEjects(xHand) && !(self.vr_mag_out & VR_FlatReload_Bit(xHand)))
            {
                VRSetEntWeaponFlags(self, xHand, f - QVR_WPNFLAG_NOMAG);
            }
            if((f & QVR_WPNFLAG_SSG_OPEN) && VR_FlatReload_SsgBreaks(self, xHand))
            {
                VRSetEntWeaponFlags(self, xHand, VRGetEntWeaponFlags(self, xHand) - QVR_WPNFLAG_SSG_OPEN);
            }
            if(VR_FlatReload_RevolverOpens(xHand) && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)))
            {
                VR_Revolver_Home(VRGetEntWeaponInst(self, xHand));
            }
        }
        return;
    }
    if(!due)
    {
        float wait = cvar_hget(cvarh_vr_flat_mag_eject_delay);
        if(VR_FlatReload_SsgBreaks(self, xHand))
        {
            wait = cvar_hget(cvarh_vr_flat_ssg_break_delay);
        }
        else if(VR_FlatReload_RevolverOpens(xHand))
        {
            wait = cvar_hget(cvarh_vr_flat_revolver_open_delay);
        }
        due = time + max(0, wait);
        VR_FlatReload_SetDue(xHand, due);
    }
    if(time >= due - 0.001)
    {
        VR_FlatReload_EjectNow(xHand, "fired empty");
    }
};

// The trip's gun shut again (the super shotgun snapped shut, the revolver's cylinder home), if the trip opened it.
void(float xHand, string xWhy) VR_FlatReload_Shut =
{
    float main = xHand == cVR_MainHand;
    if(!(main ? self.vr_flatrl_shut1 : self.vr_flatrl_shut0))
    {
        return;
    }
    if(main)
    {
        self.vr_flatrl_shut1 = FALSE;
    }
    else
    {
        self.vr_flatrl_shut0 = FALSE;
    }
    string how = strcat("flat-screen play: ", xWhy);
    float w = VRGetEntWeapon(self, xHand);
    if(w == WID_SUPER_SHOTGUN && (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_SSG_OPEN))
    {
        VR_Reload_SsgClose(self, xHand, how);
    }
    else if(w == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand))) // (out for this trip)
    {
        VR_Revolver_Close(xHand, VRGetEntWeaponInst(self, xHand), how);
    }
};

void(float xHand, string xWhy) VR_FlatReload_Start =
{
    self.vr_flatrl = self.vr_flatrl | VR_FlatReload_Bit(xHand);
    if(vr_fire_prop != world || VR_PropFire_Held(self, xHand) != world) // (R brackets its start: vr_fire_prop the stuck gun)
    {
        self.vr_flatrl = self.vr_flatrl | (VR_FlatReload_Bit(xHand) * 4); // (stuck: the hand stays on it, the same times)
    }
    if(xHand == cVR_MainHand)
    {
        self.vr_flatrl_at1 = time;
        self.vr_flatrl_done1 = FALSE;
        self.vr_flatrl_inst1 = VRGetEntWeaponInst(self, xHand);
    }
    else
    {
        self.vr_flatrl_at0 = time;
        self.vr_flatrl_done0 = FALSE;
        self.vr_flatrl_inst0 = VRGetEntWeaponInst(self, xHand);
    }
    // The gun opened for its rounds: the super shotgun broken open (already, or by the hip: VR_FlatReload_EjectFrame), the
    // revolver's cylinder swung out now, its spent shells thrown out.
    float shut = FALSE;
    float w = VRGetEntWeapon(self, xHand);
    if(VR_FlatReload_SsgBreaks(self, xHand))
    {
        shut = TRUE; // (VR_FlatReload_Shut: if it is open by then)
    }
    else if(VR_FlatReload_RevolverOpens(xHand))
    {
        // (Swung out already when it was fired empty: as it is. Else, live rounds left: out now, its spent shells out.)
        entity r = VRGetEntWeaponInst(self, xHand);
        if(!VR_Revolver_IsOut(r))
        {
            VR_FlatReload_RvOpen(xHand, "flat-screen play: the reload");
        }
        shut = TRUE;
    }
    if(xHand == cVR_MainHand)
    {
        self.vr_flatrl_shut1 = shut;
    }
    else
    {
        self.vr_flatrl_shut0 = shut;
    }
    dprint(sprintf("flat reload: start %s hand (%s): weapon %g, clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand), xWhy,
        VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
};

// The trip over (`xDone`: its rounds went in: a gun it opened shut now, if not yet; else, cancelled: left as it is, the
// revolver's cylinder swinging home by itself, vr_revolver.qc).
void(float xHand, float xDone) VR_FlatReload_Stop =
{
    if(xDone)
    {
        VR_FlatReload_Shut(xHand, "the reload's end");
    }
    if(xHand == cVR_MainHand)
    {
        self.vr_flatrl_shut1 = FALSE;
    }
    else
    {
        self.vr_flatrl_shut0 = FALSE;
    }
    float bits = VR_FlatReload_Bit(xHand) * 5; // (its trip's bit and its in-place bit)
    self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & bits);
};

// ----------------------------------------------------------------------------
// The procedural reload (flatprocreload; his words 2026-11-28: "adding actual procedural reloading animations to
// flatscreen play, gated behind an option, on by default ... Let's begin with the shotgun, only when held one handed"):
// with vr_flat_proc_reload on, R (or the empty clip) on the shotgun held in one hand, the other empty, doesn't start the
// timed trip to the hip. Its bit (16 off, 32 main: the gun's hand) tells the client (vr_flatprocreload.cpp), which drives
// the free hand: to the ammo pouch (shown in flat-screen play while bit 64 is up), where impulse 99 takes a taped pair
// by VR's own take (VR_Reload_Take, as a headset's grip there), to the gun's loading port, where the carried pair goes
// in by VR's own path (VR_Carry_HandFrame's VR_Reload_HeldFrame: the port's reach), and back, until the gun is full.
// Cancelled by a shot of the gun (or a dry click), a quick melee (the shove and bash impulses), impulse 106 (the client's:
// a punch, its failsafe when a round isn't seated in time), the weapon changing, the free hand taking something else:
// a round in the free hand goes back into the reserve (nothing lost). The server's own failsafe: no progress (a take, a
// round in) for vr_flat_prl_giveup seconds. Dual wielding: the dual reload (vr_flatdualreload.qc: one gun holstered, the
// free hand reloads the other by this) with the holsters on; else, and every other gun: the timed trip above.
//
// developer 1 prints each step ("flat proc reload: ...").

.float vr_fprl_at;     // the procedural reload's start (time)
.float vr_fprl_prog;   // and its last progress (the start, a take, rounds in)
.float vr_fprl_clip;   // the gun's clip then
.float vr_fprl_takes;  // rounds taken from the pouch so far (VR_Reload_Take's takes)
.entity vr_fprl_inst;  // the gun's record (another: cancelled)
.float vr_fprl_closeh; // a super shotgun left open and loaded by a procedural reload: its hand + 1 (0 none), to close
.float vr_fprl_closeat; // (by the client's close key, impulse 108; by itself at this time if that never comes)
.float vr_fprl_end;    // how the last one ended: 1 done (full, the reserve out), 2 cancelled (dualreload: VR_FlatDual_Frame)

float VR_FLATRL_PROC_ON = 64; // .vr_flatrl: the procedural reload is on for this player (the pouch shown, flat-screen)

float(float xHand) VR_FlatReload_ProcBit =
{
    return VR_FlatReload_Bit(xHand) * 16;
};

float(entity p, float xHand) VR_FlatReload_ProcIn =
{
    return VR_FlatPlay(p) && (p.vr_flatrl & VR_FlatReload_ProcBit(xHand)) != 0;
};

// Whether `xBox` is the round in the free hand of a procedural reload of `p` (vr_carry.qc VR_Carry_Follow: it goes through
// the body, as the hand does: vr_flatprocreload.cpp).
float(entity p, entity xBox) VR_FlatReload_ProcHolds =
{
    for(float h = 0; h < 2; h++)
    {
        if(VR_FlatReload_ProcIn(p, h) && VR_Carry_Held(p, VRGetOtherHand(h)) == xBox)
        {
            return TRUE;
        }
    }
    return FALSE;
};

// Whether the gun in `xHand` of self reloads procedurally now: the option on, the shotgun held by its handle in that hand,
// the other empty (nothing in it, not climbing), not stuck by its bayonet, and it can take rounds (VR_FlatReload_Can).
// Whether the gun in `xHand` of self is one the procedural reload has keys for (whatever the other hand holds).
float(float xHand) VR_FlatReload_ProcKind =
{
    // (reloadsys: the shotgun and the super shotgun, the one that breaks open in flat-screen play: vr_flat_ssg_break;
    // reloadmags: the magazine guns, VR_Reload_UsesMag: the nailguns, the thunderbolt and its plasma look, the nail pistol;
    // reloadmuzzle: the launchers loaded at the muzzle, vr_reload_front, and the heavy revolver's cylinder;
    // reloadnew: the Widowmaker and Dwell's Rotary Shotgun, their tubes loaded at the port a handful at a time)
    float w = VRGetEntWeapon(self, xHand);
    return w == WID_SHOTGUN || VR_Reload_UsesMag(w) || (w == WID_SUPER_SHOTGUN && VR_FlatReload_SsgBreaks(self, xHand)) ||
           AD_WidowmakerIn(self, xHand) ||
           VR_Reload_IsFront(w) || (w == WID_REVOLVER && VRGetEntWeaponInst(self, xHand) != world);
};

float(float xHand) VR_FlatReload_ProcWanted =
{
    if(!cvar_hget(cvarh_vr_flat_proc_reload) || !VR_FlatReload_ProcKind(xHand) || !VR_FlatReload_Can(xHand))
    {
        return FALSE;
    }
    if(vr_fire_prop != world || VR_PropFire_Held(self, xHand) != world)
    {
        return FALSE;
    }
    float other = VRGetOtherHand(xHand);
    return VR_HandGrenade_PouchHandEmpty(self, other) && VRIsHandWeaponless(self, other);
};

// A round the free hand of the reload of the gun in `xHand` holds goes back into the reserve (drawn going into the pouch,
// as VR_Reload_LetGo's); one that doesn't fit (the reserve full meanwhile) is let go of where it is (a loose round).
void(float xHand, string xWhy) VR_FlatReload_ProcPutBack =
{
    float free = VRGetOtherHand(xHand);
    entity r = VR_Carry_Held(self, free);
    if(r == world || !VR_Reload_IsRound(r))
    {
        return;
    }
    VR_CollectFx_Note(r);
    if(VR_Reload_Refund(self, r, free))
    {
        VR_CollectFx_Send(free, r, QVR_HS_AMMO_POUCH);
        dprint(sprintf("flat proc reload: the round in the %s hand back in the pouch (%s): storage %g\n",
            VR_FlatReload_HandName(free), xWhy, VR_FlatReload_Storage(xHand)));
    }
    else
    {
        VR_Carry_Release(free, r);
        dprint(sprintf("flat proc reload: the round in the %s hand let go of (%s): the reserve is full\n",
            VR_FlatReload_HandName(free), xWhy));
    }
};

void(float xHand, string xWhy) VR_FlatReload_ProcStart =
{
    self.vr_flatrl = self.vr_flatrl | VR_FlatReload_ProcBit(xHand);
    self.vr_fprl_at = time;
    self.vr_fprl_prog = time;
    self.vr_fprl_clip = VRGetEntWeaponClip(self, xHand);
    self.vr_fprl_takes = 0;
    self.vr_fprl_inst = VRGetEntWeaponInst(self, xHand);
    dprint(sprintf("flat proc reload: start %s hand (%s): weapon %g, clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
        xWhy, VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
};

// Its end (`xDone`: the gun full or the reserve out; else cancelled, `xWhy`): a round still in the free hand back in the
// reserve.
void(float xHand, float xDone, string xWhy) VR_FlatReload_ProcStop =
{
    if(!VR_FlatReload_ProcIn(self, xHand))
    {
        return;
    }
    VR_FlatReload_ProcPutBack(xHand, xWhy);
    self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FlatReload_ProcBit(xHand));
    self.vr_fprl_end = xDone ? 1 : 2;
    // A super shotgun left open with shells in: shut by the client's close key (the end's flick, impulse 108), by itself a
    // second later if that never comes (VR_FlatReload_CloseDueFrame).
    // (reloadmuzzle: so too the revolver left swung out with rounds in.)
    if(((VRGetEntWeapon(self, xHand) == WID_SUPER_SHOTGUN && (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_SSG_OPEN)) ||
        (VRGetEntWeapon(self, xHand) == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)))) &&
       VRGetEntWeaponClip(self, xHand) > 0)
    {
        self.vr_fprl_closeh = xHand + 1;
        self.vr_fprl_closeat = time + 1;
    }
    dprint(sprintf("flat proc reload: %s hand %s (%s; %.2f s, %g taken): ", VR_FlatReload_HandName(xHand),
        xDone ? "done" : "cancelled", xWhy, time - self.vr_fprl_at, self.vr_fprl_takes));
    dprint(sprintf("clip %g of %g, storage %g\n", VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand),
        VR_FlatReload_Storage(xHand)));
};

// Every procedural reload of self cancelled (`xWhy`: a quick melee, the client's impulse 106).
void(string xWhy) VR_FlatReload_ProcCancelAll =
{
    VR_FlatReload_ProcStop(cVR_MainHand, FALSE, xWhy);
    VR_FlatReload_ProcStop(cVR_OffHand, FALSE, xWhy);
};

// The magazine gun in `xHand` of self lets its magazine out for its procedural reload (reloadmags; `xWhy` for the log): the
// rounds in it back into the reserve first (as the timed reload's R on a clip not yet empty: nothing lost; what has no room
// there stays in the magazine), then out by the gun's own eject (VR_Reload_EjectOut: the nail pistol's sliding out of its
// grip; pushed out at vr_flat_mag_eject_speed as an empty gun's). TRUE if one came out; none in (already out, sliding out,
// not a magazine gun): FALSE.
float(float xHand, string xWhy) VR_FlatReload_ProcEjectHand =
{
    float w = VRGetEntWeapon(self, xHand);
    float f = VRGetEntWeaponFlags(self, xHand);
    if(!VR_Reload_UsesMag(w) || (f & QVR_WPNFLAG_NOMAG) || (self.vr_mag_out & VR_FlatReload_Bit(xHand)))
    {
        return FALSE;
    }
    VR_FlatReload_SetDue(xHand, 0);
    float n = VRGetEntWeaponClip(self, xHand);
    float aid = WeaponIdToAmmoId(w, f);
    float back = 0;
    if(n > 0 && aid != AID_NONE)
    {
        back = min(n, max(0, VR_MaxAmmo(self, aid) - VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
        VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, back);
        VRSetEntWeaponClip(self, xHand, n - back);
    }
    VR_Reload_EjectOut(self, xHand, max(0, cvar_hget(cvarh_vr_flat_mag_eject_speed)), strcat("flat-screen play: ", xWhy));
    self.vr_fprl_prog = time;
    self.vr_fprl_clip = VRGetEntWeaponClip(self, xHand);
    dprint(sprintf("flat proc reload: %s hand: the magazine out (%s): %g of its %g back in the reserve, storage %g\n",
        VR_FlatReload_HandName(xHand), xWhy, back, n, VR_FlatReload_Storage(xHand)));
    return TRUE;
};

// Impulse 99 (the client: the free hand at the pouch): it takes a round as a headset's grip there takes one
// (VR_Reload_Take: a taped pair, a single shell for the last place), the pouch's hotspot reported for it.
void() VR_FlatReload_ProcTake =
{
    float gun = VR_FlatReload_ProcIn(self, cVR_MainHand) ? cVR_MainHand : (VR_FlatReload_ProcIn(self, cVR_OffHand) ? cVR_OffHand : -1);
    if(gun < 0)
    {
        dprint("flat proc reload: take: no procedural reload on\n");
        return;
    }
    float free = VRGetOtherHand(gun);
    float spot = VR_HAND_FIELD(self, free, mainhand_hotspot, offhand_hotspot);
    if(spot != QVR_HS_AMMO_POUCH || !VR_HandGrenade_PouchHandEmpty(self, free))
    {
        dprint(sprintf("flat proc reload: take: the %s hand isn't empty at the pouch (hotspot %g, free %g)\n",
            VR_FlatReload_HandName(free), spot, VR_HandGrenade_PouchHandEmpty(self, free)));
        return;
    }
    // (reloadmuzzle: a swung-out revolver's spent shells out first if their time hasn't come yet: the empty chambers to load.)
    VR_FlatReload_RvEjectFrame(gun, TRUE);
    // (A magazine gun whose magazine is still in, its eject key skipped or not yet come: let out first, its rounds kept,
    // so the new one never seats over it and loses them: VR_FlatReload_ProcEjectHand.)
    VR_FlatReload_ProcEjectHand(gun, "the take, a magazine still in");
    vr_flatreload_proc_go = TRUE;
    VR_Reload_Take(free);
    vr_flatreload_proc_go = FALSE;
    entity r = VR_Carry_Held(self, free);
    if(r != world && VR_Reload_IsRound(r))
    {
        self.vr_fprl_takes = self.vr_fprl_takes + r.vr_ammo_count;
        self.vr_fprl_prog = time;
        dprint(sprintf("flat proc reload: take: %g from the pouch into the %s hand (%.2f s): storage %g\n", r.vr_ammo_count,
            VR_FlatReload_HandName(free), time - self.vr_fprl_at, VR_FlatReload_Storage(gun)));
    }
};

// The gun whose procedural reload runs (-1 none).
float() VR_FlatReload_ProcGun =
{
    return VR_FlatReload_ProcIn(self, cVR_MainHand) ? cVR_MainHand : (VR_FlatReload_ProcIn(self, cVR_OffHand) ? cVR_OffHand : -1);
};

// Impulse 109 (the client's eject key, reloadmags): the magazine of the gun of the procedural reload let out.
void() VR_FlatReload_ProcEject =
{
    float gun = VR_FlatReload_ProcGun();
    if(gun < 0 || !VR_FlatReload_ProcEjectHand(gun, "the reload's eject"))
    {
        dprint("flat proc reload: eject: no magazine in a gun reloading\n");
    }
};

// Impulse 107 (the client's open key, reloadsys): the super shotgun of the procedural reload broken open if it is shut (the
// VR break: its spent shells out; its live ones kept in, one shell to load for one fired).
void() VR_FlatReload_ProcOpen =
{
    float gun = VR_FlatReload_ProcGun();
    if(gun >= 0 && VRGetEntWeapon(self, gun) == WID_REVOLVER)
    {
        // (reloadmuzzle: the revolver's cylinder swung out by the reload's flick, its spent shells out once it is out:
        // VR_FlatReload_RvOpen, its live ones kept in.)
        entity rv = VRGetEntWeaponInst(self, gun);
        if(rv == world || VR_Revolver_IsOut(rv))
        {
            dprint("flat proc reload: open: the revolver is out already\n");
            return;
        }
        VR_FlatReload_SetDue(gun, 0);
        VR_FlatReload_RvOpen(gun, "flat-screen play: the reload's flick");
        self.vr_fprl_prog = time;
        dprint(sprintf("flat proc reload: %s hand: the revolver swung out: clip %g of %g\n", VR_FlatReload_HandName(gun),
            VRGetEntWeaponClip(self, gun), VR_ClipSizeIn(self, gun)));
        return;
    }
    if(gun < 0 || VRGetEntWeapon(self, gun) != WID_SUPER_SHOTGUN || !VR_FlatReload_SsgBreaks(self, gun) ||
       (VRGetEntWeaponFlags(self, gun) & QVR_WPNFLAG_SSG_OPEN))
    {
        dprint("flat proc reload: open: no shut super shotgun reloading\n");
        return;
    }
    VR_FlatReload_SetDue(gun, 0);
    vr_ssg_keep_live = TRUE;
    vr_ssg_eject_after_open = TRUE;
    VR_Reload_SsgBreak(self, gun, "flat-screen play: the reload's flick");
    vr_ssg_eject_after_open = FALSE;
    vr_ssg_keep_live = FALSE;
    self.vr_fprl_prog = time;
    self.vr_fprl_clip = VRGetEntWeaponClip(self, gun);
    dprint(sprintf("flat proc reload: %s hand: the super shotgun broken open: clip %g of %g\n", VR_FlatReload_HandName(gun),
        VRGetEntWeaponClip(self, gun), VR_ClipSizeIn(self, gun)));
};

// Impulse 108 (the client's close key, the end's flick) or its failsafe: a super shotgun left open and loaded snapped shut.
void(float xHand, string xHow) VR_FlatReload_ProcCloseHand =
{
    if(VRGetEntWeapon(self, xHand) == WID_SUPER_SHOTGUN && (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_SSG_OPEN) &&
       VR_FlatReload_SsgBreaks(self, xHand) && !VR_FlatReload_ProcIn(self, xHand) && VRGetEntWeaponClip(self, xHand) > 0)
    {
        VR_Reload_SsgClose(self, xHand, xHow);
        dprint(sprintf("flat proc reload: %s hand: the super shotgun closed (%s): clip %g\n", VR_FlatReload_HandName(xHand), xHow,
            VRGetEntWeaponClip(self, xHand)));
    }
    // (reloadmuzzle: the revolver's cylinder swung home by the end's flick, loaded.)
    if(VRGetEntWeapon(self, xHand) == WID_REVOLVER && VR_Revolver_IsOut(VRGetEntWeaponInst(self, xHand)) &&
       !VR_FlatReload_ProcIn(self, xHand) && VRGetEntWeaponClip(self, xHand) > 0)
    {
        VR_Revolver_Close(xHand, VRGetEntWeaponInst(self, xHand), xHow);
        dprint(sprintf("flat proc reload: %s hand: the revolver closed (%s): clip %g\n", VR_FlatReload_HandName(xHand), xHow,
            VRGetEntWeaponClip(self, xHand)));
    }
    if(self.vr_fprl_closeh == xHand + 1)
    {
        self.vr_fprl_closeh = 0;
    }
};

void() VR_FlatReload_ProcClose =
{
    VR_FlatReload_ProcCloseHand(cVR_MainHand, "flat-screen play: the reload's flick");
    VR_FlatReload_ProcCloseHand(cVR_OffHand, "flat-screen play: the reload's flick");
};

// Each frame, each hand: the close's failsafe (the client's key never came).
void(float xHand) VR_FlatReload_CloseDueFrame =
{
    if(self.vr_fprl_closeh == xHand + 1 && time >= self.vr_fprl_closeat)
    {
        VR_FlatReload_ProcCloseHand(xHand, "flat-screen play: the reload's end (no flick came)");
        self.vr_fprl_closeh = 0;
    }
};

// Each server frame, the gun's hand of a procedural reload: its cancels, its progress, its end.
void(float xHand) VR_FlatReload_ProcFrame =
{
    float free = VRGetOtherHand(xHand);
    if(!VR_FlatPlay(self) || self.health <= 0 || VRIsHandWeaponless(self, xHand) || VRGetEntWeaponInst(self, xHand) != self.vr_fprl_inst ||
       (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED))
    {
        VR_FlatReload_ProcStop(xHand, FALSE, "the weapon changed");
        return;
    }
    if(!cvar_hget(cvarh_vr_flat_proc_reload))
    {
        VR_FlatReload_ProcStop(xHand, FALSE, "turned off");
        return;
    }
    entity r = VR_Carry_Held(self, free);
    float holdsRound = r != world && VR_Reload_IsRound(r);
    if(!VRIsHandWeaponless(self, free) || (r != world && !holdsRound))
    {
        VR_FlatReload_ProcStop(xHand, FALSE, "the free hand took something else");
        return;
    }
    if(VRGetFireButtonPressed(xHand))
    {
        VR_FlatReload_ProcStop(xHand, FALSE, "fired");
        return;
    }
    float clip = VRGetEntWeaponClip(self, xHand);
    if(clip != self.vr_fprl_clip)
    {
        dprint(sprintf("flat proc reload: %s hand: %g in (%.2f s): clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
            clip - self.vr_fprl_clip, time - self.vr_fprl_at, clip, VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
        self.vr_fprl_clip = clip;
        self.vr_fprl_prog = time;
    }
    if(clip >= VR_ClipSizeIn(self, xHand))
    {
        VR_FlatReload_ProcStop(xHand, TRUE, "full");
        return;
    }
    if(!holdsRound && VR_FlatReload_Storage(xHand) <= 0)
    {
        VR_FlatReload_ProcStop(xHand, TRUE, "the reserve is out");
        return;
    }
    // (reloadstudio2: longer when the reloads play slower, vr_reload_speed under 1; a gun's own speed is the client's, at
    // least 0.5: its longest step between takes stays inside the default.)
    float giveUp = max(0.5, cvar_hget(cvarh_vr_flat_prl_giveup)) / min(1, max(0.5, cvar_hget(cvarh_vr_reload_speed)));
    if(time >= self.vr_fprl_prog + giveUp)
    {
        VR_FlatReload_ProcStop(xHand, FALSE, sprintf("failsafe: nothing taken or loaded for %g s", giveUp));
    }
};

// R or the empty clip: the procedural reload where it applies (VR_FlatReload_ProcWanted), else the timed trip. A gun in each
// hand: the dual reload (dualreload, vr_flatdualreload.qc: one gun holstered, the free hand reloads the other) where it
// applies; it swallows the call while it runs, and refuses (a word, a knock) with no holster free.
float(float xAuto, string xWhy) VR_FlatDual_Try; // (vr_flatdualreload.qc)
void(float xHand, string xWhy) VR_FlatReload_Begin =
{
    if(VR_FlatDual_Try(strstrofs(xWhy, "auto", 0) == 0, xWhy))
    {
        return;
    }
    if(VR_FlatReload_ProcWanted(xHand))
    {
        VR_FlatReload_ProcStart(xHand, xWhy);
        return;
    }
    VR_FlatReload_Start(xHand, xWhy);
};

// R (impulse 55): every hand whose gun can take rounds, both with a gun in each (dual wield reloads both at once).
void() VR_FlatReload_Key =
{
    float n = 0;
    for(float h = 0; h < 2; ++h)
    {
        float hand = h == 0 ? cVR_MainHand : cVR_OffHand;
        entity prop = VR_PropFire_Held(self, hand); // (a gun stuck by its bayonet, the hand on it: reloaded where it is)
        if(prop != world)
        {
            VR_PropFire_Begin(prop, hand);
        }
        if(!VR_FlatReload_Busy(self, hand) && !VR_FlatReload_ProcIn(self, hand) && VR_FlatReload_Can(hand))
        {
            VR_FlatReload_Begin(hand, "R");
            ++n;
        }
        if(prop != world)
        {
            VR_PropFire_End(prop, hand);
        }
    }
    if(!n)
    {
        dprint(sprintf("flat reload: R: nothing to reload (main: weapon %g clip %g of %g storage %g; ",
            VRGetEntWeapon(self, cVR_MainHand), VRGetEntWeaponClip(self, cVR_MainHand), VR_ClipSizeIn(self, cVR_MainHand),
            VR_FlatReload_Storage(cVR_MainHand)));
        dprint(sprintf("off: weapon %g clip %g of %g storage %g; reloading %g)\n", VRGetEntWeapon(self, cVR_OffHand),
            VRGetEntWeaponClip(self, cVR_OffHand), VR_ClipSizeIn(self, cVR_OffHand), VR_FlatReload_Storage(cVR_OffHand),
            VRIsWeaponReloadingEnabled(self)));
    }
};

// The weapon cycle (1 and 2: weapons.qc CycleWeaponCommandImpl, the weapons as an inventory) puts `xWeapon` (flags
// `xWeaponFlags`) of `xHand` away: its clip's rounds go back into the reserve (the hand's magazine record is carried to the
// next gun, VRCycleEntWeaponInst, so they'd be lost, or loaded into the wrong gun). A trip under way is cancelled by the
// change (VR_FlatReload_HandFrame).
float(float xHand, float xWeapon, float xWeaponFlags, float xCapped) VR_FlatReload_ClipBack;

void(float xHand, float xWeapon, float xWeaponFlags) VR_FlatReload_CycleOut =
{
    if(!VR_FlatPlay(self) || xWeapon == WID_FIST || !VRIsWeaponReloadingEnabledForInst(self, xWeapon, VRGetEntWeaponInst(self, xHand)))
    {
        return;
    }
    float clip = VR_FlatReload_ClipBack(xHand, xWeapon, xWeaponFlags, FALSE);
    dprint(sprintf("flat reload: %s hand put weapon %g away: %g rounds back into the reserve\n", VR_FlatReload_HandName(xHand),
        xWeapon, clip));
};

// What the holster menu's UNLOAD (impulses 82, 83; vr_flatholster.qc) can take out of the gun in `xHand` of self: the live
// rounds in its clip (the magazine, the barrels' live shells, the cylinder's: its clip, the revolver's chambers follow it,
// VR_Revolver_Sync), 0 for a gun with no clip of a real ammo kind (a single-use gun, the chainsaw's fuel, a melee weapon).
// Spent shells are not in the clip. Either mode: the weapon wheel's UNLOAD (vr_weaponwheel.cpp, VR_Wheel_Pick) is the
// headset's too (a magazine taken out of the gun is not in its clip: nothing).
float(float xHand) VR_FlatReload_Unloadable =
{
    if(VRIsHandWeaponless(self, xHand) || !VRIsWeaponReloadingEnabledFor(self, xHand) ||
       VR_ClipSizeIn(self, xHand) <= 0 || WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)) == AID_NONE)
    {
        return 0;
    }
    return max(0, VRGetEntWeaponClip(self, xHand));
};

// How many of the rounds UNLOAD can take out of `xHand`'s gun fit in self's reserve now (its cap, VR_MaxAmmo, as
// VR_FlatReload_ClipBack's `xCapped`): 0 with that ammo full up.
float(float xHand) VR_FlatReload_UnloadFits =
{
    float clip = VR_FlatReload_Unloadable(xHand);
    if(clip <= 0)
    {
        return 0;
    }
    float aid = WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
    return max(0, min(clip, VR_MaxAmmo(self, aid) - VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
};

// The clip of `xHand` (weapon `xWeapon`, flags `xWeaponFlags`) back into self's reserve (the weapon cycle's put-away, the
// holster menu's UNLOAD); `xCapped`: only what fits under the reserve's cap (VR_MaxAmmo, as a pickup's), the rest left in the
// clip. The rounds moved.
float(float xHand, float xWeapon, float xWeaponFlags, float xCapped) VR_FlatReload_ClipBack =
{
    float clip = VRGetEntWeaponClip(self, xHand);
    float aid = WeaponIdToAmmoId(xWeapon, xWeaponFlags);
    if(clip <= 0 || aid == AID_NONE)
    {
        return 0;
    }
    float n = clip;
    if(xCapped)
    {
        n = max(0, min(clip, VR_MaxAmmo(self, aid) - VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
    }
    if(n > 0)
    {
        VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, n);
        VRSetEntWeaponClip(self, xHand, clip - n);
    }
    return n;
};

// And the gun it takes comes loaded from the reserve, as a pickup does (items.qc): no trip for a weapon switch.
void(float xHand) VR_FlatReload_CycleIn =
{
    if(!VR_FlatPlay(self) || VRIsHandWeaponless(self, xHand) || !VRIsWeaponReloadingEnabledFor(self, xHand))
    {
        return;
    }
    float clip = VRGetEntWeaponClip(self, xHand);
    float n = max(0, min(VR_ClipSizeIn(self, xHand) - clip, VR_FlatReload_Storage(xHand)));
    if(n > 0)
    {
        VR_AmmoUtil_DelAmmoCountByAmmoId(self, WeaponIdToAmmoId(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)), n);
        VRSetEntWeaponClip(self, xHand, clip + n);
    }
    dprint(sprintf("flat reload: %s hand took weapon %g: clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
        VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
};

// Before `xHand` switches its weapon's ammo type (ToggleSecondaryAmmo): cancel any reload trip under way for the old
// ammo, refund its clip and (for a magazine gun with one in) drop the old magazine now -- before the flags flip -- so
// it leaves as the old ammo's rather than turning into the new one's first.
void(float xHand) VR_FlatReload_AmmoSwitch =
{
    if(!VR_FlatPlay(self))
    {
        return;
    }
    if(VR_FlatReload_Busy(self, xHand))
    {
        VR_FlatReload_Stop(xHand, FALSE);
    }
    if(xHand == cVR_MainHand)
    {
        self.vr_flatrl_unl1 = 0;
    }
    else
    {
        self.vr_flatrl_unl0 = 0;
    }
    VRTryUnloadWeapon(self, xHand, VRGetEntWeapon(self, xHand), VRGetWeaponFlags(xHand));
    VR_FlatReload_EjectNow(xHand, "the ammo changed");
};

// Each server frame, each hand (vr_wpnholster.qc's player frame): the trip's steps, its cancel, and the empty clip's start.
// A hand on a gun stuck by its bayonet takes it on for them (its break-open, its reload: where it is).
void(float xHand) VR_FlatReload_HandFrameOn;
void(float xHand) VR_FlatReload_HandFrame =
{
    entity prop = VR_PropFire_Held(self, xHand);
    if(prop != world)
    {
        VR_PropFire_Begin(prop, xHand);
    }
    VR_FlatReload_HandFrameOn(xHand);
    if(prop != world)
    {
        VR_PropFire_End(prop, xHand);
    }
};

void(float xHand) VR_FlatReload_HandFrameOn =
{
    // UNLOAD greyed with its ammo full up (his words 2026-11-11: "if the player is at full ammo capacity, the unload button
    // should be greyed out"): rounds to take out and none would fit (some fit: it stays lit and moves those).
    float fbit = VR_FlatReload_Bit(xHand);
    if(VR_FlatReload_Unloadable(xHand) > 0 && VR_FlatReload_UnloadFits(xHand) <= 0)
    {
        self.vr_flatrl_full = self.vr_flatrl_full | fbit;
    }
    else
    {
        self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & fbit);
    }
    // UNLOAD would move rounds now (some fit, the hand not reloading): bits 4 and 5, the holster menu's UNLOAD and the
    // weapon wheel's (vr_flatholster.cpp, vr_weaponwheel.cpp: lit, else greyed).
    float ubit = fbit * 16;
    if(VR_FlatReload_UnloadFits(xHand) > 0 && !VR_FlatReload_Busy(self, xHand))
    {
        self.vr_flatrl_full = self.vr_flatrl_full | ubit;
    }
    else
    {
        self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & ubit);
    }
    // The holster menu's drag (vr_flatholster.cpp): the holsters greyed under a hand's weapon too big for a holster
    // (WeaponIdToHolsterable: AD's hammer, mace, ...): bits 2 and 3.
    float bbit = fbit * 4;
    if(!VRIsHandWeaponless(self, xHand) && !WeaponIdToHolsterable(VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand)))
    {
        self.vr_flatrl_full = self.vr_flatrl_full | bbit;
    }
    else
    {
        self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & bbit);
    }
    // The hand grenade in the hand (grenhold: the weapon wheel's EMPTY HAND and BACK POUCH, the holster menu's holster
    // buttons put it back or swap it, VR_HandGrenade_Stow): two bits a hand, the off hand's * 64, the main hand's * 256:
    // 1 an unarmed grenade (or proximity grenade), 2 an unarmed multi-grenade, 3 armed.
    float gshift = fbit == 1 ? 64 : 256;
    float gcode = 0;
    entity hg = VR_Carry_Held(self, xHand);
    if(hg != world && hg.vr_hgren)
    {
        gcode = hg.vr_hgren_armed ? 3 : (hg.vr_hgren_multi ? 2 : 1);
    }
    self.vr_flatrl_full = self.vr_flatrl_full - (self.vr_flatrl_full & (gshift * 3)) + gcode * gshift;
    if(VR_FlatPlay(self))
    {
        VR_FlatReload_RvEjectFrame(xHand, FALSE);
        VR_FlatReload_EjectFrame(xHand);
    }
    // (Unloaded by the holster menu's UNLOAD: no auto reload of that gun until R fills it or the hand takes another.)
    float unl = xHand == cVR_MainHand ? self.vr_flatrl_unl1 : self.vr_flatrl_unl0;
    if(unl && (VRGetEntWeapon(self, xHand) != unl || VRGetEntWeaponClip(self, xHand) > 0))
    {
        unl = 0;
        if(xHand == cVR_MainHand) { self.vr_flatrl_unl1 = 0; } else { self.vr_flatrl_unl0 = 0; }
    }
    // The procedural reload's own steps (flatprocreload); bit 64 tells the client to show the pouch.
    if(xHand == cVR_MainHand)
    {
        float procOn = VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_proc_reload);
        self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FLATRL_PROC_ON) + (procOn ? VR_FLATRL_PROC_ON : 0);
    }
    if(VR_FlatReload_ProcIn(self, xHand))
    {
        VR_FlatReload_ProcFrame(xHand);
        return;
    }
    if(!VR_FlatReload_Busy(self, xHand))
    {
        if(cvar_hget(cvarh_vr_flat_autoreload) && !unl && !VRIsHandWeaponless(self, xHand) && VRGetEntWeaponClip(self, xHand) <= 0 &&
           VR_FlatReload_Can(xHand))
        {
            VR_FlatReload_Begin(xHand, "auto: the clip is empty");
        }
        return;
    }

    float main = xHand == cVR_MainHand;
    float at = main ? self.vr_flatrl_at1 : self.vr_flatrl_at0;
    entity inst = main ? self.vr_flatrl_inst1 : self.vr_flatrl_inst0;
    if(!VR_FlatPlay(self) || self.health <= 0 || VRIsHandWeaponless(self, xHand) || VRGetEntWeaponInst(self, xHand) != inst ||
       (VRGetEntWeaponFlags(self, xHand) & QVR_WPNFLAG_FOREGRIP_CARRIED))
    {
        VR_FlatReload_Stop(xHand, FALSE);
        dprint(sprintf("flat reload: %s hand cancelled: the weapon changed (%.2f s; weapon %g, clip %g of %g, storage %g)\n",
            VR_FlatReload_HandName(xHand), time - at, VRGetEntWeapon(self, xHand), VRGetEntWeaponClip(self, xHand),
            VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
        return;
    }

    float done = main ? self.vr_flatrl_done1 : self.vr_flatrl_done0;
    if(!done && time >= at + VR_FlatReload_DownTime() - 0.001)
    {
        // At the hip: what the empty gun still had to throw out goes first (its delay not up yet), then the rounds go in,
        // as VR's hip holster puts them in (VRTryReloadWeapon, its sounds and haptics), a new magazine seated with them.
        VR_FlatReload_EjectNow(xHand, "fired empty, reloading");
        VR_FlatReload_RvEjectFrame(xHand, TRUE);
        vr_flatreload_go = TRUE;
        VRTryReloadWeapon(self, xHand, VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand));
        vr_flatreload_go = FALSE;
        float f = VRGetEntWeaponFlags(self, xHand);
        if((f & QVR_WPNFLAG_NOMAG) && VRGetEntWeaponClip(self, xHand) > 0)
        {
            VR_Reload_MagOutRelease(self, xHand, "flat-screen play: the reload"); // (the nail pistol's, still sliding out)
            VRSetEntWeaponFlags(self, xHand, f - QVR_WPNFLAG_NOMAG);
            VR_Reload_Sound(self, VRGetGunChannel(xHand), "vr/reload_mag_in.wav", 1);
            dprint(sprintf("flat reload: %s hand: a new magazine seated (clip %g)\n", VR_FlatReload_HandName(xHand),
                VRGetEntWeaponClip(self, xHand)));
        }
        if(main)
        {
            self.vr_flatrl_done1 = TRUE;
        }
        else
        {
            self.vr_flatrl_done0 = TRUE;
        }
        dprint(sprintf("flat reload: %s hand at the hip (%.2f s): clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand),
            time - at, VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
    }
    // Its gun shut again a moment after the rounds (the super shotgun, the revolver's cylinder), within the trip.
    float closeAt = min(max(0, cvar_hget(cvarh_vr_flat_reload_close_delay)), VR_FlatReload_HoldTime() + VR_FlatReload_UpTime() * 0.5);
    if((main ? self.vr_flatrl_done1 : self.vr_flatrl_done0) && time >= at + VR_FlatReload_DownTime() + closeAt - 0.001)
    {
        VR_FlatReload_Shut(xHand, "the reload");
    }
    if(time >= at + VR_FlatReload_DownTime() + VR_FlatReload_HoldTime() + VR_FlatReload_UpTime() - 0.001)
    {
        VR_FlatReload_Stop(xHand, TRUE);
        dprint(sprintf("flat reload: %s hand done (%.2f s): clip %g of %g, storage %g\n", VR_FlatReload_HandName(xHand), time - at,
            VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand), VR_FlatReload_Storage(xHand)));
    }
};
