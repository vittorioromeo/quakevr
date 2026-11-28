// vr_flatdualreload.qc -- flat-screen play's dual reload (dualreload, his words 2026-11-28: "a way of reloading guns in
// dual-wielding mode. Maybe holster one gun at a time and reload both using the new reload animation system, then re-equip
// both? The hand holding the guns should be preserved, and this would always require one free holster"; his decision the
// same day: reloading needs a free hand, dual wielding holsters by itself). docs/vr-port/FLATPLAY.md, "The dual reload".
//
// R (or an empty clip, vr_flat_autoreload) with a gun in each hand, the procedural reload on (vr_flat_proc_reload) with the
// holsters (vr_flat_holsters) and vr_flat_dual_reload 1: the guns that can take rounds (VR_FlatReload_Can; a full one is
// skipped) reloaded one at a time by the procedural reload (the free hand, the pouch, the port: vr_flatprocreload.cpp), each
// gun back in the hand it started in. With A in the main hand and B in the off hand, both to reload:
//   1. PUT    the off hand takes B down to a free holster (its own side's hip first: VR_FlatHolster_FreeFor) and leaves it;
//   2. LOAD   the free off hand reloads A (the main hand's gun first: the keys as tuned, not mirrored; A is ready first);
//   3. PAUSE  the reload's end keys play out (vr_flat_dual_reload_pause);
//   4. SWAP   both hands at once, each to its own side: the main hand puts A in a holster, the off hand draws B;
//   5. LOAD   the free main hand reloads B;  6. PAUSE;
//   7. DRAW   the main hand draws A back.
// One gun to reload: PUT the other one, LOAD, PAUSE, DRAW it back (8). Each trip to a holster: the hand down to it over
// vr_flat_dual_reload_down (the gun goes in, or comes out, as it gets there), back over _up (the client's); times / the
// reload speed (vr_reload_speed), as the reload's keys.
//
// The client draws the trips from STAT_QVR_FLATRELOAD (.vr_flatrl): 128 the off hand on a trip, 256 the main hand; the
// holster (0 .. 5, the engine's body::Holster order) * 512 the off hand's, * 4096 the main hand's (vr_flatreload.cpp).
//
// Refused (a word, the pouch's empty knock, no gun moved) with no holster free. Ended early ("interrupted": a shot or a dry
// click of either hand before the last draw, the procedural reload cancelled: a punch, a melee, its failsafe, the weapon or
// the free hand changing): every hand that is empty and whose gun still lies in its holster draws it back (RESTORE); a gun
// that left the plan (swapped, dropped, a hand that took something else) stays where the player put it. Nothing is ever
// dropped by it: each gun is always in a hand or in a holster. A level's end draws the holstered gun back at once
// (SetChangeParms); death drops the plan (PutClientInServer clears it). Everything is the server's, per player: multiplayer
// and splitscreen seats each have their own.
//
// developer 1 prints each step ("flat dual reload: ...").

.float vr_fdrl_step;    // 0 none; VR_FDRL_*
.float vr_fdrl_at;      // the step's start (time)
.float vr_fdrl_t0;      // and the whole plan's
.float vr_fdrl_first;   // the hand whose gun is reloaded first
.float vr_fdrl_trip;    // the hands on a holster trip now: 1 off, 2 main
.float vr_fdrl_hs0;     // the off hand's gun's holster (1 + 0 .. 5; 0 none chosen)
.float vr_fdrl_hs1;     // the main hand's
.float vr_fdrl_wid0;    // the off hand's gun (its id) and its record
.float vr_fdrl_wid1;
.entity vr_fdrl_inst0;
.entity vr_fdrl_inst1;
.float vr_fdrl_need0;   // whether the off hand's gun is to be reloaded
.float vr_fdrl_need1;
.float vr_fdrl_total;   // the rounds when it started (both guns' clips and their reserves: the log's check)
.float vr_fdrl_hintat;  // the last refusal's word (time)
.float vr_fdrl_quietat; // an interruption's end: no start by an empty clip before this (time)

float VR_FDRL_PUT = 1;      // the hand not reloaded first puts its gun in a holster
float VR_FDRL_LOAD1 = 2;    // the first gun's procedural reload
float VR_FDRL_PAUSE1 = 3;
float VR_FDRL_SWAP = 4;     // the first gun put away, the other drawn
float VR_FDRL_LOAD2 = 5;
float VR_FDRL_PAUSE2 = 6;
float VR_FDRL_DRAWF = 7;    // the first gun drawn back
float VR_FDRL_DRAWX = 8;    // the other gun drawn back (it needed no rounds)
float VR_FDRL_RESTORE = 9;  // interrupted: the holstered guns drawn back into their empty hands
float VR_FDRL_BITS = 32640; // .vr_flatrl's: 128 + 256 + 512 * 7 + 4096 * 7

float vr_fdrl_starts;   // (the tests: counts)
float vr_fdrl_refused;
float vr_fdrl_ends;
float vr_fdrl_interrupts;

float(entity p) VR_FlatDual_On =
{
    return p.vr_fdrl_step != 0;
};

// The trip times (/ the reload speed, vr_reload_speed 0.5 .. 3, as the procedural reload's keys).
float() VR_FlatDual_Speed = { return min(3, max(0.5, cvar_hget(cvarh_vr_reload_speed))); };
float() VR_FlatDual_Down = { return max(0.05, cvar_hget(cvarh_vr_flat_dual_reload_down)) / VR_FlatDual_Speed(); };
float() VR_FlatDual_Pause = { return max(0, cvar_hget(cvarh_vr_flat_dual_reload_pause)) / VR_FlatDual_Speed(); };

float(float xHand) VR_FlatDual_Hs = { return xHand == cVR_MainHand ? self.vr_fdrl_hs1 : self.vr_fdrl_hs0; };
float(float xHand) VR_FlatDual_Wid = { return xHand == cVR_MainHand ? self.vr_fdrl_wid1 : self.vr_fdrl_wid0; };
entity(float xHand) VR_FlatDual_Inst = { return xHand == cVR_MainHand ? self.vr_fdrl_inst1 : self.vr_fdrl_inst0; };
float(float xHand) VR_FlatDual_Need = { return xHand == cVR_MainHand ? self.vr_fdrl_need1 : self.vr_fdrl_need0; };

void(float xHand, float xHs) VR_FlatDual_SetHs =
{
    if(xHand == cVR_MainHand) { self.vr_fdrl_hs1 = xHs; } else { self.vr_fdrl_hs0 = xHs; }
};

// Whether `xHand` holds its own gun of the plan (that very weapon, by its id and record).
float(float xHand) VR_FlatDual_HoldsOwn =
{
    return !VRIsHandWeaponless(self, xHand) && VRGetEntWeapon(self, xHand) == VR_FlatDual_Wid(xHand) &&
           VRGetEntWeaponInst(self, xHand) == VR_FlatDual_Inst(xHand);
};

// Whether `xHand`'s gun of the plan lies in its holster.
float(float xHand) VR_FlatDual_InHolster =
{
    float hs = VR_FlatDual_Hs(xHand);
    if(hs <= 0)
    {
        return FALSE;
    }
    float spot = VR_FlatHolster_Hotspot(hs - 1);
    return getHolsterWeapon(spot) == VR_FlatDual_Wid(xHand) && VRGetEntHolsterWeaponInst(self, spot) == VR_FlatDual_Inst(xHand);
};

// Whether `xHand` is free to draw: no weapon, nothing carried, no hand grenade.
float(float xHand) VR_FlatDual_HandFree =
{
    return VRIsHandWeaponless(self, xHand) && VR_Carry_Held(self, xHand) == world && VR_HandGrenade_PouchHandEmpty(self, xHand);
};

// The rounds of the two guns of the plan wherever they are (a hand's clip, a holstered gun's record) and their reserves.
float(float xHand) VR_FlatDual_ClipOf =
{
    if(VR_FlatDual_HoldsOwn(xHand))
    {
        return VRGetEntWeaponClip(self, xHand);
    }
    entity inst = VR_FlatDual_Inst(xHand);
    return inst != world ? inst.wi_clip : 0;
};

float() VR_FlatDual_Total =
{
    float a0 = WeaponIdToAmmoId(self.vr_fdrl_wid0, 0);
    float a1 = WeaponIdToAmmoId(self.vr_fdrl_wid1, 0);
    float n = VR_FlatDual_ClipOf(cVR_OffHand) + VR_FlatDual_ClipOf(cVR_MainHand);
    if(a1 != AID_NONE)
    {
        n += VR_AmmoUtil_GetAmmoCountByAmmoId(self, a1);
    }
    if(a0 != AID_NONE && a0 != a1)
    {
        n += VR_AmmoUtil_GetAmmoCountByAmmoId(self, a0);
    }
    return n;
};

// The client's bits: the hands on a trip and their holsters.
void() VR_FlatDual_SendBits =
{
    float bits = 0;
    if(self.vr_fdrl_trip & 1)
    {
        bits += 128 + 512 * max(0, self.vr_fdrl_hs0 - 1);
    }
    if(self.vr_fdrl_trip & 2)
    {
        bits += 256 + 4096 * max(0, self.vr_fdrl_hs1 - 1);
    }
    self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FDRL_BITS) + bits;
};

void(float xStep, float xTrip) VR_FlatDual_Step =
{
    self.vr_fdrl_step = xStep;
    self.vr_fdrl_at = time;
    self.vr_fdrl_trip = xTrip;
    VR_FlatDual_SendBits();
};

// Where each gun is now, for the log: "main: weapon W clip C (hand|holster N|gone)".
string(float xHand) VR_FlatDual_Where =
{
    string at = "gone";
    if(VR_FlatDual_HoldsOwn(xHand))
    {
        at = "hand";
    }
    else if(VR_FlatDual_InHolster(xHand))
    {
        at = sprintf("holster %g", VR_FlatDual_Hs(xHand) - 1);
    }
    else
    {
        float o = VRGetOtherHand(xHand);
        if(!VRIsHandWeaponless(self, o) && VRGetEntWeapon(self, o) == VR_FlatDual_Wid(xHand) &&
           VRGetEntWeaponInst(self, o) == VR_FlatDual_Inst(xHand))
        {
            at = "other hand";
        }
    }
    return sprintf("%s: weapon %g clip %g %s", VR_FlatReload_HandName(xHand), VR_FlatDual_Wid(xHand), VR_FlatDual_ClipOf(xHand), at);
};

// The plan's end: the bits down, the state cleared, the summary line (the tests read it).
void(string xWhy) VR_FlatDual_End =
{
    vr_fdrl_ends++;
    dprint(sprintf("flat dual reload: end (%s; %.2f s in all): %s; %s; rounds %g of %g", xWhy, time - self.vr_fdrl_t0,
        VR_FlatDual_Where(cVR_MainHand), VR_FlatDual_Where(cVR_OffHand), VR_FlatDual_Total(), self.vr_fdrl_total));
    dprint(sprintf(" (starts %g, refused %g, interrupted %g, ends %g)\n", vr_fdrl_starts, vr_fdrl_refused, vr_fdrl_interrupts,
        vr_fdrl_ends));
    self.vr_fdrl_step = 0;
    self.vr_fdrl_trip = 0;
    VR_FlatDual_SendBits();
};

// Every trace of it dropped, nothing moved (death, a new life, flat-screen play left).
void() VR_FlatDual_Clear =
{
    if(self.vr_fdrl_step != 0)
    {
        dprint("flat dual reload: dropped (a new life)\n");
    }
    self.vr_fdrl_step = 0;
    self.vr_fdrl_trip = 0;
    self.vr_fdrl_hs0 = self.vr_fdrl_hs1 = 0;
    self.vr_flatrl = self.vr_flatrl - (self.vr_flatrl & VR_FDRL_BITS);
};

// Death (PlayerDie): a round in the free hand back in the reserve, the plan dropped; each gun where it is (a hand or a
// holster), as the death's own drops then find it.
void() VR_FlatDual_Die =
{
    if(!VR_FlatDual_On(self))
    {
        return;
    }
    VR_FlatReload_ProcCancelAll("dual reload: death");
    dprint(sprintf("flat dual reload: dropped (death): %s; %s\n", VR_FlatDual_Where(cVR_MainHand), VR_FlatDual_Where(cVR_OffHand)));
    self.vr_fdrl_step = 0; // (said above)
    VR_FlatDual_Clear();
};

// `xHand`'s gun put in its holster (chosen at the trip's start), as the holster keys put one (VRHolsterHandWeapon): what it
// still had to throw out first (an empty magazine, the revolver's spent shells), a super shotgun left open with rounds in
// shut first (its end flick may not have come). FALSE if the holster was taken meanwhile (the gun stays in the hand).
float(float xHand) VR_FlatDual_Put =
{
    float hs = VR_FlatDual_Hs(xHand);
    float spot = VR_FlatHolster_Hotspot(max(0, hs - 1));
    if(hs <= 0 || getHolsterWeapon(spot) != WID_FIST || !VR_FlatDual_HoldsOwn(xHand))
    {
        dprint(sprintf("flat dual reload: %s hand: holster %g not free or the gun gone: kept in the hand\n",
            VR_FlatReload_HandName(xHand), hs - 1));
        return FALSE;
    }
    VR_FlatReload_EjectNow(xHand, "dual reload: holstered");
    VR_FlatReload_RvEjectFrame(xHand, TRUE);
    VR_FlatReload_ProcCloseHand(xHand, "dual reload: holstered");
    VRHandStopFiring(self, xHand);
    VRHolsterHandWeapon(self, xHand, spot);
    VR_FlatHolster_Remember(xHand, -1);
    dprint(sprintf("flat dual reload: %s hand put its gun in holster %g (%.2f s)\n", VR_FlatReload_HandName(xHand), hs - 1,
        time - self.vr_fdrl_at));
    return TRUE;
};

// `xHand`'s gun drawn back from its holster into it (empty), as the holster keys draw one (VR_FlatHolster_DrawInto).
float(float xHand) VR_FlatDual_Draw =
{
    if(!VR_FlatDual_InHolster(xHand) || !VR_FlatDual_HandFree(xHand))
    {
        return FALSE;
    }
    if(!VR_FlatHolster_DrawInto(xHand, VR_FlatDual_Hs(xHand) - 1))
    {
        return FALSE;
    }
    dprint(sprintf("flat dual reload: %s hand drew its gun from holster %g (%.2f s): clip %g of %g\n", VR_FlatReload_HandName(xHand),
        VR_FlatDual_Hs(xHand) - 1, time - self.vr_fdrl_at, VRGetEntWeaponClip(self, xHand), VR_ClipSizeIn(self, xHand)));
    return TRUE;
};

// A free holster for `xHand`'s gun (its own side's hip, chest, shoulder, then the other side's; `xVacant` counts as free:
// the one the other hand draws from in the same trip), stored for it; FALSE none.
float(float xHand, float xVacant) VR_FlatDual_ChooseHs =
{
    float i = VR_FlatHolster_FreeFor(xHand, -1, xVacant);
    VR_FlatDual_SetHs(xHand, i + 1);
    return i >= 0;
};

// Whether the gun of `xHand` (in its hand now) still wants rounds: it needed them at the start, it isn't full, its reserve
// has some (a shared reserve emptied by the first gun's reload: skipped).
float(float xHand) VR_FlatDual_StillNeeds =
{
    return VR_FlatDual_Need(xHand) && VR_FlatReload_Can(xHand);
};

// The procedural reload of `xHand`'s gun started (the other hand free); FALSE if it no longer applies (full, no reserve).
float(float xHand) VR_FlatDual_Load =
{
    if(!VR_FlatDual_HoldsOwn(xHand) || !VR_FlatReload_ProcWanted(xHand))
    {
        dprint(sprintf("flat dual reload: %s hand's gun not reloaded (nothing to load, or the free hand busy)\n",
            VR_FlatReload_HandName(xHand)));
        return FALSE;
    }
    self.vr_fprl_end = 0;
    VR_FlatReload_ProcStart(xHand, "dual reload");
    return TRUE;
};

// Interrupted (`xWhy`): the holstered guns drawn back into their empty hands (a trip each), else the end.
void(string xWhy) VR_FlatDual_Interrupt =
{
    vr_fdrl_interrupts++;
    self.vr_fdrl_quietat = time + 1.5; // (an empty clip doesn't start it again at once: the fire button still held)
    VR_FlatReload_ProcCancelAll(strcat("dual reload: ", xWhy));
    float trip = 0;
    for(float h = 0; h < 2; h++)
    {
        if(VR_FlatDual_InHolster(h) && VR_FlatDual_HandFree(h))
        {
            trip = trip | VR_FlatReload_Bit(h);
        }
    }
    dprint(sprintf("flat dual reload: interrupted (%s; step %g): %s\n", xWhy, self.vr_fdrl_step,
        trip ? "drawing the holstered gun back" : "nothing to draw back"));
    if(!trip)
    {
        VR_FlatDual_End(strcat("interrupted: ", xWhy));
        return;
    }
    VR_FlatDual_Step(VR_FDRL_RESTORE, trip);
};

// R or an empty clip with a gun in each hand (VR_FlatReload_Begin): TRUE when it took the call (started, already running, or
// refused for want of a holster); FALSE: not a dual reload's case (the reload as before).
float(float xAuto, string xWhy) VR_FlatDual_Try =
{
    if(VR_FlatDual_On(self))
    {
        return TRUE; // (it drives the reloads itself)
    }
    if(!VR_FlatPlay(self) || !self.ishuman || self.health <= 0 || !cvar_hget(cvarh_vr_flat_dual_reload) ||
       !cvar_hget(cvarh_vr_flat_proc_reload) || !VR_FlatHolsters(self))
    {
        return FALSE;
    }
    float h;
    for(h = 0; h < 2; h++)
    {
        if(VRIsHandWeaponless(self, h) || (VRGetEntWeaponFlags(self, h) & QVR_WPNFLAG_FOREGRIP_CARRIED) ||
           VR_Carry_Held(self, h) != world || VR_PropFire_Held(self, h) != world || VR_FlatReload_Busy(self, h) ||
           VR_FlatReload_ProcIn(self, h))
        {
            return FALSE; // (not two guns held each in its hand)
        }
    }
    float needM = VR_FlatReload_Can(cVR_MainHand);
    float needO = VR_FlatReload_Can(cVR_OffHand);
    if((!needM && !needO) || (needM && !VR_FlatReload_ProcKind(cVR_MainHand)) || (needO && !VR_FlatReload_ProcKind(cVR_OffHand)))
    {
        return FALSE; // (nothing to load; a gun with no procedural reload: the timed trip as before)
    }
    if(xAuto && (time < self.vr_fdrl_quietat || VRGetFireButtonPressed(cVR_MainHand) || VRGetFireButtonPressed(cVR_OffHand)))
    {
        return TRUE; // (an empty clip while firing, or just after an interruption: not yet; R starts it)
    }
    float first = needM ? cVR_MainHand : cVR_OffHand;
    float other = VRGetOtherHand(first);
    float ow = VRGetEntWeapon(self, other);
    float ofl = VRGetEntWeaponFlags(self, other);
    if(!WeaponIdToHolsterable(ow, ofl) || VR_FlatHolster_FreeFor(other, -1, -1) < 0)
    {
        if(!xAuto || time >= self.vr_fdrl_hintat + 5)
        {
            self.vr_fdrl_hintat = time;
            vr_fdrl_refused++;
            if(!WeaponIdToHolsterable(ow, ofl))
            {
                sprint(self, sprintf("Can't reload: the %s is too big for a holster.\n", WeaponNameOf(ow, ofl)));
            }
            else
            {
                sprint(self, "Can't reload two guns: no free holster. Free one (holster menu) to reload.\n");
            }
            VR_Reload_Sound(self, VRGetGunChannel(other), "vr/reload_empty.wav", 1);
            dprint(sprintf("flat dual reload: refused (%s): no free holster for the %s hand's weapon %g\n", xWhy,
                VR_FlatReload_HandName(other), ow));
        }
        return TRUE;
    }
    for(h = 0; h < 2; h++)
    {
        float wid = VRGetEntWeapon(self, h);
        entity inst = VRGetEntWeaponInst(self, h);
        float need = h == cVR_MainHand ? needM : needO;
        if(h == cVR_MainHand)
        {
            self.vr_fdrl_wid1 = wid; self.vr_fdrl_inst1 = inst; self.vr_fdrl_need1 = need;
        }
        else
        {
            self.vr_fdrl_wid0 = wid; self.vr_fdrl_inst0 = inst; self.vr_fdrl_need0 = need;
        }
    }
    self.vr_fdrl_hs0 = self.vr_fdrl_hs1 = 0;
    self.vr_fdrl_first = first;
    self.vr_fdrl_t0 = time;
    self.vr_fdrl_total = VR_FlatDual_Total();
    VR_FlatDual_ChooseHs(other, -1);
    vr_fdrl_starts++;
    dprint(sprintf("flat dual reload: start (%s): main weapon %g clip %g of %g, ", xWhy, self.vr_fdrl_wid1,
        VRGetEntWeaponClip(self, cVR_MainHand), VR_ClipSizeIn(self, cVR_MainHand)));
    dprint(sprintf("off weapon %g clip %g of %g; the %s hand's gun first, ", self.vr_fdrl_wid0, VRGetEntWeaponClip(self, cVR_OffHand),
        VR_ClipSizeIn(self, cVR_OffHand), VR_FlatReload_HandName(first)));
    dprint(sprintf("the %s hand's to holster %g; rounds %g\n", VR_FlatReload_HandName(other), VR_FlatDual_Hs(other) - 1,
        self.vr_fdrl_total));
    VR_FlatDual_Step(VR_FDRL_PUT, VR_FlatReload_Bit(other));
    return TRUE;
};

// Whether a fire button of either hand is down (a shot or a dry click: an interruption before the last draw).
float() VR_FlatDual_FirePressed =
{
    return VRGetFireButtonPressed(cVR_MainHand) || VRGetFireButtonPressed(cVR_OffHand);
};

// Whether `xHand` is on a trip with its gun (the gun doesn't fire on its way to the holster: weapons.qc).
float(entity p, float xHand) VR_FlatDual_TripWithGun =
{
    return p.vr_fdrl_step != 0 && (p.vr_fdrl_trip & VR_FlatReload_Bit(xHand)) != 0;
};

// Each server frame (vr_wpnholster.qc's player frame, before the reloads' own frames).
void() VR_FlatDual_Frame =
{
    if(!VR_FlatDual_On(self))
    {
        return;
    }
    if(!VR_FlatPlay(self) || self.health <= 0)
    {
        dprint("flat dual reload: dropped (dead or not on the screen)\n");
        self.vr_fdrl_step = 0; // (said above)
        VR_FlatDual_Clear();
        return;
    }
    float first = self.vr_fdrl_first;
    float other = VRGetOtherHand(first);
    float step = self.vr_fdrl_step;
    // Each gun where the plan has it: in its hand or in its holster; one gone elsewhere (swapped, dropped, picked up into a
    // hand): the plan ends, what's still holstered drawn back into its empty hand.
    float h;
    for(h = 0; h < 2; h++)
    {
        if(!VR_FlatDual_HoldsOwn(h) && !VR_FlatDual_InHolster(h))
        {
            if(step == VR_FDRL_RESTORE)
            {
                VR_FlatDual_End("a gun moved");
            }
            else
            {
                VR_FlatDual_Interrupt(sprintf("the %s hand's gun moved", VR_FlatReload_HandName(h)));
            }
            return;
        }
    }
    // (The tests' cut, vr_flat_dual_reload_test_cut N: step N interrupted once, its reload cancelled as the client's punch
    // cancels it, impulse 106; a trip or a pause as a shot does.)
    if(cvar_hget(cvarh_vr_flat_dual_reload_test_cut) == step && time >= self.vr_fdrl_at + 0.05)
    {
        cvar_set("vr_flat_dual_reload_test_cut", "0");
        if(step == VR_FDRL_LOAD1 || step == VR_FDRL_LOAD2)
        {
            VR_FlatReload_ProcCancelAll("the test's cut");
        }
        else
        {
            VR_FlatDual_Interrupt(sprintf("the test's cut at step %g", step));
        }
        return;
    }
    float arrived = time >= self.vr_fdrl_at + VR_FlatDual_Down() - 0.001;
    if(step != VR_FDRL_DRAWF && step != VR_FDRL_DRAWX && step != VR_FDRL_RESTORE && step != VR_FDRL_LOAD1 && step != VR_FDRL_LOAD2 &&
       VR_FlatDual_FirePressed())
    {
        VR_FlatDual_Interrupt("fired");
        return;
    }
    if(step == VR_FDRL_PUT)
    {
        if(!arrived)
        {
            return;
        }
        if(!VR_FlatDual_Put(other))
        {
            VR_FlatDual_Interrupt("no holster");
            return;
        }
        if(!VR_FlatDual_Load(first))
        {
            VR_FlatDual_Step(VR_FDRL_DRAWX, VR_FlatReload_Bit(other));
            return;
        }
        VR_FlatDual_Step(VR_FDRL_LOAD1, 0);
        return;
    }
    if(step == VR_FDRL_LOAD1 || step == VR_FDRL_LOAD2)
    {
        float gun = step == VR_FDRL_LOAD1 ? first : other;
        if(VR_FlatReload_ProcIn(self, gun))
        {
            return;
        }
        if(self.vr_fprl_end != 1)
        {
            VR_FlatDual_Interrupt("the reload cancelled");
            return;
        }
        VR_FlatDual_Step(step == VR_FDRL_LOAD1 ? VR_FDRL_PAUSE1 : VR_FDRL_PAUSE2, 0);
        return;
    }
    if(step == VR_FDRL_PAUSE1 || step == VR_FDRL_PAUSE2)
    {
        if(time < self.vr_fdrl_at + VR_FlatDual_Pause() - 0.001)
        {
            return;
        }
        if(step == VR_FDRL_PAUSE2)
        {
            VR_FlatDual_Step(VR_FDRL_DRAWF, VR_FlatReload_Bit(first));
            return;
        }
        // The other gun wants rounds too (its reserve not emptied by the first's): both hands at once, the first's gun into a
        // holster (the one the other is drawn from counts as free), the other's out.
        // (Its clip as it was holstered: not full at the start; its reload checks the rest once it is drawn.)
        float aid = WeaponIdToAmmoId(VR_FlatDual_Wid(other), 0);
        float wantOther = VR_FlatDual_Need(other) && aid != AID_NONE && VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid) > 0;
        if(wantOther && VR_FlatDual_ChooseHs(first, VR_FlatDual_Hs(other) - 1))
        {
            VR_FlatDual_Step(VR_FDRL_SWAP, VR_FlatReload_Bit(first) | VR_FlatReload_Bit(other));
            return;
        }
        VR_FlatDual_Step(VR_FDRL_DRAWX, VR_FlatReload_Bit(other));
        return;
    }
    if(step == VR_FDRL_SWAP)
    {
        if(!arrived)
        {
            return;
        }
        // (The other's gun out first: the first's may go into that very holster.)
        if(!VR_FlatDual_Draw(other))
        {
            VR_FlatDual_Interrupt("the draw failed");
            return;
        }
        if(!VR_FlatDual_Put(first))
        {
            VR_FlatDual_End("the first gun kept in its hand (its holster taken)");
            return;
        }
        if(!VR_FlatDual_Load(other))
        {
            VR_FlatDual_Step(VR_FDRL_DRAWF, VR_FlatReload_Bit(first));
            return;
        }
        VR_FlatDual_Step(VR_FDRL_LOAD2, 0);
        return;
    }
    if(step == VR_FDRL_DRAWF || step == VR_FDRL_DRAWX || step == VR_FDRL_RESTORE)
    {
        if(!arrived)
        {
            return;
        }
        float ok = TRUE;
        for(h = 0; h < 2; h++)
        {
            if((self.vr_fdrl_trip & VR_FlatReload_Bit(h)) && !VR_FlatDual_Draw(h))
            {
                ok = FALSE;
            }
        }
        VR_FlatDual_End(step == VR_FDRL_RESTORE ? "interrupted: drawn back" : (ok ? "done" : "a draw failed"));
        return;
    }
};

// A level's end (SetChangeParms): a round in the free hand back in the reserve, the holstered gun back in its empty hand at
// once, so each gun goes on in the hand it was in.
void() VR_FlatDual_LevelEnd =
{
    if(!VR_FlatDual_On(self))
    {
        return;
    }
    VR_FlatReload_ProcCancelAll("dual reload: the level's end");
    for(float h = 0; h < 2; h++)
    {
        VR_FlatDual_Draw(h);
    }
    VR_FlatDual_End("the level's end");
};
