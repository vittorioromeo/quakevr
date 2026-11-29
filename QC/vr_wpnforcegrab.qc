// vr_wpnforcegrab.qc -- force grab, as Half-Life: Alyx's gravity gloves.
//
// Point an empty, open hand at an object: a dropped or thrown weapon, a backpack, an ammo or
// health box, or (in single player) a weapon lying in the level. The one nearest to where the
// hand points, within vr_forcegrab_cone degrees and vr_forcegrab_distance units and in sight,
// sparkles. Pull the trigger to lock on to it and flick the hand back or up
// (vr_forcegrab_flick_speed, vr_forcegrab_flick_turn): the object flies to the hand in an arc,
// homing on it, and gets there in a set time. Close the hand (the grip) as it arrives to catch it:
// the grip pressed at most vr_forcegrab_catch_early seconds before it arrives, or up to
// vr_forcegrab_catch_late after, while it is still within reach. Missed, it drops at the
// player's feet.
//
// In flight the object does not collide (MOVETYPE_NOCLIP, SOLID_NOT), so it cannot snag on a
// corner or a ledge. Missed, it is put back where it fits (its box traced from the player's chest
// to the hand) and falls as before, not touchable for a moment: else the hand it missed would
// pick it up anyway.

float forcegrabCatching; // TRUE while a caught object's handtouch runs (wpnthrow_handtouch_ent_hand)

// Thrown axes stuck in things (vr_axestick.qc, after weapons.qc): a force grab tugs one out first.
float(entity e) VR_AxeStick_IsStuck;
float(entity e) VR_AxeStick_Tugging;
void(entity e, entity xPlayer, float xHand) VR_AxeStick_Tug;
void() VR_AxeStick_Think;
float(entity e) VR_AxeStick_Kept;
float(entity e, entity xPlayer, float xHand) VR_Embed_Grip;
float(entity e) VR_Embed_Held;
void(entity e, float xTakes) VR_AxeStick_CutPrepare;
void(entity e) VR_AxeStick_CutDone;
void(entity e) VR_AxeStick_PulledOut;
#ifdef QVR_TESTS
void() VR_AxeStick_TestThrow;
void() VR_AxeStick_TestReach;
void() VR_AxeStick_TestReport;
#endif

// ----------------------------------------------------------------------------
// Per-hand state, on the player
// ----------------------------------------------------------------------------

entity(float xHand) VR_Forcegrab_GetTarget =
{
    if(xHand == cVR_OffHand) return self.offhand_fgtarget;
    return self.mainhand_fgtarget;
}

void(float xHand, entity xTarget, float xLocked) VR_Forcegrab_Set =
{
    if(xHand == cVR_OffHand)
    {
        self.offhand_fgtarget = xTarget;
        self.offhand_fglocked = xLocked;
    }
    else
    {
        self.mainhand_fgtarget = xTarget;
        self.mainhand_fglocked = xLocked;
    }
}

// Whether `xHand` of `xPlayer` is locked on to an object (the trigger then does not attack).
float(entity xPlayer, float xHand) VR_Forcegrab_IsHandBusy =
{
    if(xHand == cVR_OffHand) return xPlayer.offhand_fglocked;
    return xPlayer.mainhand_fglocked;
}

// Whether `xHand` of `xPlayer` is free to grab: the one answer to "can this hand grab?", asked by every grab's start (the
// carry grab, a box's touch, a ragdoll's limb, the foe grab's hand-over, a weapon lying, thrown or held by a grunt, the
// holster draw and the hand-off, a wall torch, the pouches, a grenade's catch, a magazine's pull, the force grab's start,
// catch and tug). Free: empty (VRIsHandEmpty: no weapon, its slot carries nothing), not busy (no enemy, flashlight, gun's
// fore-end, seated magazine or tug in its slot: VR_HOLD_FOE and after) and not locked on to a force grab's pull. A
// site's exceptions are said in `xAllow` (VR_HANDFREE_*, vr_fields.qc; 0: none), never written out beside the call
// (qvr_checks canonical, qc-busy-hand). The engine's climb asks its own (vr_climb.cpp handBusy: it runs before the move,
// with the client's flashlight bit and a pull in flight; it does not see the busy kinds), and the client's grips theirs
// (held::handEmpty: no slot there).
float(entity xPlayer, float xHand, float xAllow) VR_Hand_Free =
{
    if(!VRIsHandEmpty(xPlayer, xHand))
    {
        return FALSE;
    }
    float k = VR_Hand_Kind(xPlayer, xHand);
    if(k != VR_HOLD_NONE && !(xAllow & VR_HANDFREE_BUSY) && !((xAllow & VR_HANDFREE_FOE) && k == VR_HOLD_FOE) &&
       !((xAllow & VR_HANDFREE_GUNGRIP) && (k == VR_HOLD_SSGGRIP || k == VR_HOLD_MAGREHOLD)))
    {
        return FALSE;
    }
    return (xAllow & VR_HANDFREE_LOCKED) || !VR_Forcegrab_IsHandBusy(xPlayer, xHand);
}

// One object at a time per hand: none while one flies to it, and none until the trigger that
// pulled it is let go.
float(float xHand) VR_Forcegrab_IsPulling =
{
    entity pulled = self.mainhand_fgpulled;
    if(xHand == cVR_OffHand) pulled = self.offhand_fgpulled;
    return pulled != world && pulled.fg_state == 1 && pulled.fg_player == self && pulled.fg_hand == xHand;
}

float(float xHand, float xTrigger) VR_Forcegrab_WaitsForRelease =
{
    float wait = self.mainhand_fgrearm;
    if(xHand == cVR_OffHand) wait = self.offhand_fgrearm;
    if(wait && !xTrigger)
    {
        wait = FALSE;
        if(xHand == cVR_OffHand) self.offhand_fgrearm = FALSE;
        else                     self.mainhand_fgrearm = FALSE;
    }
    return wait;
}

void(float xHand, entity xPulled) VR_Forcegrab_SetPulled =
{
    if(xHand == cVR_OffHand)
    {
        self.offhand_fgpulled = xPulled;
        self.offhand_fgrearm = TRUE;
    }
    else
    {
        self.mainhand_fgpulled = xPulled;
        self.mainhand_fgrearm = TRUE;
    }
}

void(entity xPlayer) VR_Forcegrab_Reset =
{
    xPlayer.offhand_fgtarget = world;
    xPlayer.offhand_fglocked = FALSE;
    xPlayer.mainhand_fgtarget = world;
    xPlayer.mainhand_fglocked = FALSE;
    xPlayer.offhand_fgpulled = world;
    xPlayer.mainhand_fgpulled = world;
    xPlayer.offhand_fgrearm = FALSE;
    xPlayer.mainhand_fgrearm = FALSE;
}

// ----------------------------------------------------------------------------
// Targets
// ----------------------------------------------------------------------------

// Where an object is aimed at: the middle of its model as drawn (a dropped weapon or a backpack
// is drawn well off its box's middle).
vector(entity e) VR_Forcegrab_Centre =
{
    return modelcentre(e);
}

// Where it is pulled by, flies to the hand by and is caught by: a weapon by its handle (where its
// Weapon Offsets hold it in the hand), anything else by its middle.
vector(entity e) VR_Forcegrab_GrabPoint =
{
    return forcegrabpoint(e);
}


// A weapon prop that can never be fired again: a single-use enemy gun (a grunt's burst rifle, an enforcer's laser rifle,
// AD's soldiers' guns: VR_IsEnemyGun) dropped with its clip empty, or a chainsaw out of fuel (an ogre's: never refuelled;
// still a blade) (CreateThrownWeapon; a running one let go as it burns its last: VR_Saw_PropSettle). The engine reads
// it: no loot beam (vr_server.cpp), unless vr_enemy_weapon_depleted_loot.
.float vr_depleted;

float(float xWid) VR_IsEnemyGun; // (vr_enemyguns.qc)

// Whether weapon `xWid` with record `xInst` is spent for good (.vr_depleted above).
float(float xWid, entity xInst) VR_Weapon_Spent =
{
    if(xInst == world || !(VR_IsEnemyGun(xWid) || xWid == WID_CHAINSAW || xWid == WID_FLAREGUN)) // (the flare gun: both flares out)
    {
        return FALSE;
    }
    return xInst.wi_clip <= 0;
};

float(entity e) VR_Reload_MagEmpty; // (vr_reload.qc)

// Whether the force grab skips `e`, a spent enemy gun or an empty magazine (any gun's: VR_Reload_MagEmpty; his beta4
// pass, 2026-10-26) (vr_enemy_weapon_depleted_loot 0, the default): a hand takes it. No grab sparkles either (the force
// grab's aim, forcegrabbable_think_impl).
float(entity e) VR_EnemyGun_DepletedSkipped =
{
    return (e.vr_depleted || VR_Reload_MagEmpty(e)) && !cvar_hget(cvarh_vr_enemy_weapon_depleted_loot);
};

float(entity e) VR_Forcegrab_IsEligible =
{
    // Cheapest first: no model (triggers, most of what findradius finds around the hand), then
    // what kind of thing (monsters and doors are none): a dropped or thrown object, or a weapon lying
    // in the level in single player (in coop and deathmatch they stay for all).
    if(e.model == string_null || e.fg_state != 0 || e == world || VR_AxeStick_Tugging(e) || VR_Embed_Held(e))
    {
        return FALSE;
    }
    // A weapon in an armed grunt's hand (vr_armedgrunt.qc): grabbed by hand (its tug-of-war), never pulled.
    if(e.classname == "vr_ag_weapon")
    {
        return FALSE;
    }
    // Bodies may be grabbed by hand, never summoned with a force grab.
    if(isragdoll(e))
    {
        return FALSE;
    }
    // A wall torch: off its wall, or lying about (vr_walltorch.qc).
    if(VR_WallTorch_IsTorch(e))
    {
        return VR_WallTorch_ForceGrabbable(e);
    }
    float dropped = (e.flags & FL_FORCEGRABBABLE) || e.classname == "thrown_weapon";
    if((!dropped && (deathmatch || coop || e.handtouch != weapon_touch)) || e.solid == SOLID_NOT)
    {
        return FALSE;
    }

    // Never force grabbed (Held Object Offsets: Force Grab 0; the explosive boxes), nor a spent enemy gun.
    // ... nor, in a Melee Only run, a gun or ammunition (vr_run_meleeonly.qc).
    if(!propvalue(e, "forcegrab") || VR_EnemyGun_DepletedSkipped(e) || VR_Run_RefusesEnt(e))
    {
        return FALSE;
    }

    // Gibs and heads: by hand only, unless vr_grab_gibs 2.
    if(e.vr_gib && vr_grab_gibs_level < 2) // (vr_cvars.qc, once a frame)
    {
        return FALSE;
    }

    // Not while it still flies from a throw; but a live grenade in flight, to catch (vr_grenade.qc).
    return !dropped || (e.flags & FL_ONGROUND) || vlen(e.velocity) < 300 || e.vr_grenade;
}

// The eligible object nearest to where the hand points, or world.
entity(vector handPos, vector aim) VR_Forcegrab_FindTargetAlong;

entity(float xHand) VR_Forcegrab_FindTarget =
{
    makeforward(VRGetHandRot(xHand));
    return VR_Forcegrab_FindTargetAlong(VRGetHandPos(xHand), v_forward);
}

// The search, from `handPos` along `aim` (a hand's, or a flatscreen player's crosshair: VR_Forcegrab_FlatGrab).
entity(vector handPos, vector aim) VR_Forcegrab_FindTargetAlong =
{
    float range = cvar_hget(cvarh_vr_forcegrab_distance);
    float minCos = cos(cvar_hget(cvarh_vr_forcegrab_cone) * 0.0174533);

    entity best = world;
    float bestScore = 0;

    for(entity e = findportalcone(handPos, range, aim, minCos); e; e = e.chain)
    {
        if(e.model == string_null) // (spares most a call: triggers)
        {
            continue;
        }

        // Where the hand points first: a pile of props in reach is mostly out of the cone, and the eligibility (its
        // settings by name) is the dearer test.
        vector c = portal_pullimage(handPos, VR_Forcegrab_Centre(e));
        float dist = vlen(c - handPos);
        if(dist < 1)
        {
            continue;
        }

        float cosAngle = ((c - handPos) * aim) / dist;
        if(cosAngle < minCos || !VR_Forcegrab_IsEligible(e))
        {
            continue;
        }

        // In sight (level geometry only).
        traceline(handPos, c, TRUE | MOVE_PORTALS, self);
        if(vlen(trace_endpos - VR_Forcegrab_Centre(e)) > 8)
        {
            continue;
        }
        // Nor behind a body (archive/ROUND22.md, "Force grabs: bodies block the view"): a monster (alive, or a solid corpse) or a
        // ragdoll the line from the hand meets before it.
        if(cvar_hget(cvarh_vr_forcegrab_bodies_block))
        {
            traceline(handPos, c, MOVE_PORTALS, self);
            // (A blade stuck in a body: never behind its own host, its middle being inside it; his note 2026-11-08 17:09.)
            if(trace_ent != world && trace_ent != e && ((trace_ent.flags & FL_MONSTER) || isragdoll(trace_ent)) &&
               !(trace_ent == e.vr_stick_ent && (e.vr_stick_kind == 3 || e.vr_stick_kind == 4))) // (a monster's model or box)
            {
                if(cvar_hget(cvarh_developer) >= 2) // (every frame an open hand points at it)
                {
                    dprint(sprintf("forcegrab: %s behind %s, skipped\n", e.classname, trace_ent.classname));
                }
                continue;
            }
        }

        // Nearest to the pointing direction first; nearer ones win close calls.
        float score = cosAngle - dist * 0.0002;
        if(best == world || score > bestScore)
        {
            best = e;
            bestScore = score;
        }
    }

    return best;
}

// A flick of the hand back towards the player or up: fast enough, or the fingers swinging that
// way fast enough.
float(float xHand, entity xTarget) VR_Forcegrab_Flicked =
{
    vector back = VRGetHandPos(xHand) - portal_pullimage(VRGetHandPos(xHand), VR_Forcegrab_Centre(xTarget));
    back_z = 0;
    vector pull = normalize(normalize(back) + '0 0 1');

    // Metres per second, and radians per second (world axes), in the play space.
    if(VRGetHandVel(xHand) * pull >= cvar_hget(cvarh_vr_forcegrab_flick_speed))
    {
        return TRUE;
    }

    makeforward(VRGetHandRot(xHand));
    vector w = VRGetHandAVel(xHand);
    vector f = v_forward;
    vector tip; // w x f: the fingertips' swing
    tip_x = w_y * f_z - w_z * f_y;
    tip_y = w_z * f_x - w_x * f_z;
    tip_z = w_x * f_y - w_y * f_x;

    return (tip * pull) * 57.29578 >= cvar_hget(cvarh_vr_forcegrab_flick_turn);
}

// ----------------------------------------------------------------------------
// Flight
// ----------------------------------------------------------------------------

// Back to how it was before it flew.
void(entity e) VR_Forcegrab_Restore =
{
    e.movetype = e.fg_movetype;
    e.solid = e.fg_solid;
    e.think = e.fg_think;
    e.nextthink = e.fg_think ? time + 0.02 : 0;
    e.fg_state = 0;
    e.fg_portal = 0;
    setorigin(e, e.origin);
}

// Flatscreen play: whether `xHand` may take E's grab now: free (VR_Hand_Free, its own lock allowed) and not already
// pulling something to it. One object at a time per hand (his note 2026-11-10: two presses in quick succession sent two
// objects flying at the same hand, and only the first was collected): the next press waits for the first pull to end.
float(float xHand) VR_Forcegrab_FlatFree =
{
    return VR_Hand_Free(self, xHand, VR_HANDFREE_LOCKED) && !VR_Forcegrab_IsPulling(xHand);
};

// Flatscreen play (-flatscreenmode): E. What the view is pointed at, taken with the free hand: the same search, the
// same flight and the same catch as a force grab in VR, only asked for by a key instead of an open hand held out and
// flicked (vr_flatplay.cpp sends impulse 46; weapons.qc answers it). With both hands full there is no hand to collect
// with, and E does nothing. `xWant`: the hand the client turned palm out for it (vr_flatfgrab.cpp: impulse 50 the off
// hand, 51 the main), taken when it is still free; -1 (impulse 46) or not free: the rule below.
void(float xWant) VR_Forcegrab_FlatGrab =
{
    if(!cvar_hget(cvarh_vr_forcegrab_mode) || !self.ishuman || self.health <= 0)
    {
        return;
    }

    // The dominant (main) hand when both are empty (his note, 2026-11-08), else the empty one.
    float xHand = cVR_MainHand;
    if(xWant >= 0 && VR_Forcegrab_FlatFree(xWant))
    {
        xHand = xWant;
    }
    else if(!VR_Forcegrab_FlatFree(xHand))
    {
        xHand = cVR_OffHand;
        if(!VR_Forcegrab_FlatFree(xHand))
        {
            dprint("flat grab: neither hand is free\n");
            return;
        }
    }

    // Where the crosshair points: from his eye along his view (the free hand hangs some 60 degrees down, and searching along it
    // took what lay at his feet, not what he looked at).
    makeforward(self.v_angle);
    entity g = VR_Forcegrab_FindTargetAlong(VRGetHeadPos(self), v_forward);
    if(g == world || !VR_Forcegrab_IsEligible(g))
    {
        dprint("flat grab: nothing to take where you look\n");
        return;
    }
    if(VR_AxeStick_IsStuck(g))
    {
        VR_AxeStick_Tug(g, self, xHand);
        return;
    }
    // The headset's lock-on sparks on it as it goes (VR_Forcegrab_HandFrame's), then its launch: the same sound
    // (forcegrab.wav), and the engine's glow, tendril and trail from the pulled state (vr_fgfx.cpp).
    particle2(VR_Forcegrab_GrabPoint(g), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
    VR_Forcegrab_Launch(g, xHand);
    VR_Forcegrab_SetPulled(xHand, g);
};

// Flatscreen play: the outline on what the grab key would take now (vr_flat_grab_preview; the headset's aimed state:
// the engine's glow, vr_fgfx.cpp), on the hand VR_Forcegrab_FlatGrab would take it with. `xHand` is free (its caller's
// check); the other hand's target is cleared by its own call.
void(float xHand) VR_Forcegrab_FlatPreview =
{
    entity best = world;
    if(cvar_hget(cvarh_vr_flat_grab_preview) && !VR_Forcegrab_IsPulling(xHand) &&
       (xHand == cVR_MainHand || !VR_Forcegrab_FlatFree(cVR_MainHand)))
    {
        makeforward(self.v_angle);
        best = VR_Forcegrab_FindTargetAlong(VRGetHeadPos(self), v_forward);
    }
    VR_Forcegrab_Set(xHand, best, FALSE);
};

// Flatscreen play (-flatscreenmode): H (vr_flat_key_drop; G until 2026-11-10). What `xHand` holds goes down, TRUE if it
// held something. A weapon: the game's own path of a hand losing one (DropWeaponInHand, vr_wpnholster.qc — the hand
// empty, his ammo as it was). Never the hand-off (VRTryHandOff): a weapon held in both hands went to the other hand on
// the grip, carried there by its fore-end like a prop (his words 2026-11-10: "if the other hand is empty, it will
// automatically grab it as a prop. Please prevent that."); the drop key lets go of it. A box or a prop carried in the
// hand: let go of as VR_Carry_HandFrame lets go of what it lost (VR_Hand_Release, VR_Carry_Loose) — physics again at his
// feet, free to take again; held in both hands, one press lets go of both hands (it is too heavy for one). An empty hand
// drops nothing.
void(entity e, float xHand, string xWhy) VR_Embed_DropHand; // (vr_embedhold.qc)

float(float xHand) VR_Forcegrab_FlatDropHand =
{
    if(!VRIsHandWeaponless(self, xHand))
    {
        float wid = VRGetEntWeapon(self, xHand);
        float flags = VRGetEntWeaponFlags(self, xHand);
        DropWeaponInHand(self, xHand, wid, flags);
        VRHandStopFiring(self, xHand);
        dprint(sprintf("flat drop: weapon %g out of hand %g\n", wid, xHand));
        return TRUE;
    }

    // A blade stuck in a body that the hand holds (flatembed): let go of, it stays in (taken again by a grab, a force grab).
    // If the other hand also holds the same stuck blade (two-handed spear/Lance hold), drop both hands together as a 2H prop drop does.
    if(VR_Hand_Kind(self, xHand) == VR_HOLD_EMBED)
    {
        entity blade = VR_Hand_BusyEnt(self, xHand);
        float otherEmbed = VRGetOtherHand(xHand);
        if(VR_Hand_Kind(self, otherEmbed) == VR_HOLD_EMBED && VR_Hand_BusyEnt(self, otherEmbed) == blade)
        {
            VR_Embed_DropHand(blade, otherEmbed, "flat drop");
        }
        VR_Embed_DropHand(blade, xHand, "flat drop");
        dprint(sprintf("flat drop: hand %g let go of its stuck blade\n", xHand));
        return TRUE;
    }

    entity box = VR_Carry_Held(self, xHand);
    if(box == world)
    {
        return FALSE;
    }
    float other = VRGetOtherHand(xHand);
    if(box.carry_2h && box == VR_Carry_Held(self, other))
    {
        VR_Hand_Release(self, other, "drop");
    }
    VR_Hand_Release(self, xHand, "drop");
    VR_Carry_Loose(box);
    dprint(sprintf("flat drop: %s let go by hand %g%s\n", box.classname, xHand, box.carry_2h ? " (it was held in both)" : ""));
    return TRUE;
};

// One press, one thing: the off hand first, then the main hand (his words 2026-11-10: "Make it so that the 'H' button
// drops the object held in the non-dominant hand first."; the main hand first until then). What a hand holds as its own
// work — a grapple, a foe grabbed, a ragdoll's limb held — is not dropped by it; the flashlight worn on the head (flat
// play wears it: vr_flashlight.cpp's head mode) is F's, not H's.
void() VR_Forcegrab_FlatDrop =
{
    if(!VR_Forcegrab_FlatDropHand(cVR_OffHand) && !VR_Forcegrab_FlatDropHand(cVR_MainHand))
    {
        dprint("flat drop: neither hand holds anything\n");
    }
};

// Whether the hand closes in time: empty, gripping, and the grip pressed at most
// vr_forcegrab_catch_early seconds before `xArrive`.
float(entity xPlayer, float xHand, float xArrive) VR_Forcegrab_CanCatch =
{
    // Flatscreen play (-flatscreenmode): the key is the press, there is nothing to grip. The hand asked to collect was
    // chosen empty (VR_Forcegrab_FlatGrab), and stays empty on the way in.
    if(VR_FlatPlay(xPlayer))
    {
        return VR_Hand_Free(xPlayer, xHand, VR_HANDFREE_LOCKED);
    }

    if(!VR_Hand_Free(xPlayer, xHand, VR_HANDFREE_LOCKED) || !VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand))
    {
        return FALSE;
    }

    return VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand) >=
           xArrive - cvar_hget(cvarh_vr_forcegrab_catch_early);
}

// developer 1: how far its grab point, its handle (a weapon's origin) and its middle are from the hand.
void(entity e, vector xHandPos) VR_Forcegrab_Distances =
{
    dprint("grab point ");
    dprint(ftos(vlen(VR_Forcegrab_GrabPoint(e) - xHandPos)));
    dprint(", handle ");
    dprint(ftos(vlen(e.origin - xHandPos)));
    dprint(", middle ");
    dprint(ftos(vlen(VR_Forcegrab_Centre(e) - xHandPos)));
    dprint(" from the hand\n");
}

void(entity e, entity xPlayer, float xHand) VR_Forcegrab_Catch =
{
    vector handPos = VRGetEntHandPos(xPlayer, xHand);
    vector grabPoint = VR_Forcegrab_GrabPoint(e);
    dprint("force grab: caught ");
    dprint(e.classname);
    dprint(" at ");
    dprint(ftos(time - e.fg_arrive));
    dprint(" s: ");
    VR_Forcegrab_Distances(e, handPos);
    // As it flew, for the client's ease into the hand (the handover removes a weapon).
    vector flewAt = e.origin;
    vector flewAngles = e.angles;
    VR_Forcegrab_Restore(e);
    e.velocity = '0 0 0';
    e.avelocity = '0 0 0';
    e.vr_spin = '0 0 0';
    // As it lay (the settle above brought it most of the way; a catch early in the window, or with the settle off,
    // takes the rest now), so its grip takes it as a hand would there. The grab point is measured again on that turn.
    if(cvar_hget(cvarh_vr_forcegrab_settle) > 0)
    {
        e.angles = e.fg_angles;
        grabPoint = VR_Forcegrab_GrabPoint(e);
    }
    setorigin(e, handPos - (grabPoint - e.origin));

    // Handed over as the hand touching it would, the grab taken as started.
    entity oldSelf = self;
    entity oldOther = other;

    xPlayer.touchinghand = xHand;
    e.handtouch_hand = xHand;
    e.handtouch_ent = xPlayer;

    self = e;
    other = xPlayer;
    forcegrabCatching = TRUE;
    self.handtouch();
    forcegrabCatching = FALSE;

    // Felt in the catching hand: a firm knock and a short fade. After the handover, whose own
    // haptic (a pickup's) it replaces, and sent as the player (haptic() goes to self, which here
    // was the object: the catch was never felt).
    if(xPlayer.ishuman)
    {
        self = xPlayer;
        // A weapon now in the hand eases into it from how it flew (vr_forcegrab_catch_blend).
        if(!VRIsHandEmpty(xPlayer, xHand))
        {
            catchblend(xHand, e, flewAt, flewAngles);
        }
        VR_Haptic_ForceCatch(xHand);
        dprint("force grab: catch haptic, hand "); dprint(ftos(xHand)); dprint("\n");
    }

    self = oldSelf;
    other = oldOther;
}

// Missed: it falls from where it fits, a little of its speed kept, not touchable for a moment.
void(entity e) VR_Forcegrab_Miss =
{
    dprint("force grab: missed ");
    dprint(e.classname);
    dprint("\n");
    // Back along the way to where it is from somewhere it surely fits: its box placed on the
    // player's own (a small item clips with the player-sized hull), else from the player's middle
    // (the corner is often in the table or the wall the player stands at: a small item, under 3
    // units, is traced as a point from the corner itself, and a VR player's box may lean into a
    // table), else where it is if it fits there in sight of the player, and only else where it
    // flew from (NOTES.md vrfiringrange_2026-10-01_00-25-09: a prop missed close to a table went
    // back to where it lay).
    entity p = e.fg_player;
    float placed = FALSE;
    if(p.classname == "player")
    {
        tracebox(p.origin + p.mins - e.mins, e.mins, e.maxs, e.origin, TRUE, p);
        if(trace_startsolid || trace_allsolid)
        {
            tracebox(p.origin, e.mins, e.maxs, e.origin, TRUE, p);
        }
        if(!trace_startsolid && !trace_allsolid)
        {
            setorigin(e, trace_endpos);
            placed = TRUE;
        }
        else
        {
            tracebox(e.origin, e.mins, e.maxs, e.origin, TRUE, p);
            if(!trace_startsolid && !trace_allsolid)
            {
                traceline(p.origin, e.origin, TRUE, p);
                placed = trace_fraction == 1;
            }
        }
    }
    if(!placed)
    {
        setorigin(e, e.fg_origin);
    }

    vector v = e.velocity * cvar_hget(cvarh_vr_forcegrab_miss_speed);
    v_z = 0;
    e.velocity = v;
    e.avelocity = e.avelocity * 0.5;

    e.movetype = e.fg_movetype;
    if(e.movetype == MOVETYPE_NONE || e.movetype == MOVETYPE_NOCLIP)
    {
        e.movetype = MOVETYPE_TOSS;
    }
    // A pickup that hung (armour, a key, a weapon: items.qc's objects) falls as the physics object it
    // now is, and stays one (VR_Forcegrab_Restore would hang it again wherever it has got to).
    if(e.vr_pickup_obj)
    {
        e.fg_movetype = MOVETYPE_TOSS;
        e.vr_rigid = 1;
    }
    e.flags = e.flags - (e.flags & FL_ONGROUND);
    e.fg_state = 2;
    setorigin(e, e.origin);
}

void() VR_Forcegrab_FlightThink =
{
    self.nextthink = time; // every frame

    entity p = self.fg_player;
    float hand = self.fg_hand;

    if(p.classname != "player" || p.health <= 0)
    {
        if(self.fg_state == 1)
        {
            VR_Forcegrab_Miss(self);
        }
        VR_Forcegrab_Restore(self);
        return;
    }

    vector handPos = portal_pulltarget(self, VRGetEntHandPos(p, hand), FALSE);
    if(self.fg_portal < 0)
    {
        VR_Forcegrab_Restore(self);
        self.velocity = '0 0 0';
        dprint("force grab: portal pull cancelled, object dropped in its room\n");
        return;
    }
    vector grabOffset = VR_Forcegrab_GrabPoint(self) - self.origin;
    float reach = vlen(handPos - (self.origin + grabOffset));
    float catchRadius = cvar_hget(cvarh_vr_forcegrab_catch_radius);

    if(self.fg_state == 1)
    {
        if(!self.fg_portal && reach < catchRadius && VR_Forcegrab_CanCatch(p, hand, self.fg_arrive))
        {
            VR_Forcegrab_Catch(self, p, hand);
            return;
        }

        float remaining = self.fg_arrive - time;
        if(remaining <= 0.001)
        {
            dprint("force grab: arrived, ");
            VR_Forcegrab_Distances(self, handPos);
            // (why it was not caught: the hand's state as VR_Forcegrab_CanCatch asks it)
            dprint(sprintf("force grab: hand %g free %g, gripping %g, grip pressed %.3f s before it arrived\n", hand,
                VR_Hand_Free(p, hand, VR_HANDFREE_LOCKED), VR_HandGrabUtil_IsHandGrabbing(p, hand),
                self.fg_arrive - VR_HandGrabUtil_Impl_GetLastGrabTime(p, hand)));
            VR_Forcegrab_Miss(self);
            return;
        }

        // The arc that brings its grab point to the hand (where it is now) when due: recomputed
        // every frame, it homes on a moving hand.
        vector target = handPos - grabOffset;
        self.velocity = (target - self.origin) * (1 / remaining);
        self.velocity_z = self.velocity_z + 0.5 * self.fg_gravity * remaining;
        // Its tumble settles over the flight's last vr_forcegrab_settle seconds back to how it lay (his note 2026-11-10:
        // caught at whatever turn the spin left it, a prop sat in the hand askew, not as a hand takes it where it lies):
        // turned the short way round each axis, there as it arrives. Its grip then places it from that turn (vr_carry.qc
        // VR_Carry_Start), as a hand closing on it there would.
        float settle = cvar_hget(cvarh_vr_forcegrab_settle);
        if(settle > 0 && remaining < settle)
        {
            vector turn = self.fg_angles - self.angles;
            turn_x = turn_x - 360 * rint(turn_x / 360);
            turn_y = turn_y - 360 * rint(turn_y / 360);
            turn_z = turn_z - 360 * rint(turn_z / 360);
            self.avelocity = turn * (1 / remaining);
        }
        return;
    }

    // Missed and falling: a late grab still catches it within reach.
    if(!self.fg_portal && time < self.fg_arrive + cvar_hget(cvarh_vr_forcegrab_catch_late) && reach < catchRadius * 1.5 &&
       VR_Forcegrab_CanCatch(p, hand, self.fg_arrive))
    {
        VR_Forcegrab_Catch(self, p, hand);
        return;
    }

    if(time >= self.fg_arrive + 0.4)
    {
        VR_Forcegrab_Restore(self);
    }
}

void(entity e, float xHand) VR_Forcegrab_Launch =
{
    VR_WP_Taken(e); // (a dead one's worn backpack comes off its back as it goes: vr_wornpack.qc)
    // A wall torch comes out of its holder as it goes (vr_walltorch.qc).
    if(VR_WallTorch_OnWall(e))
    {
        dprint("walltorch: pulled out by a force grab\n");
        VR_WallTorch_Take(e);
    }
    vector start = VR_Forcegrab_GrabPoint(e);
    vector handPos = portal_pulltarget(e, VRGetHandPos(xHand), TRUE);
    float dist = vlen(handPos - start);
    float flight = cvar_hget(cvarh_vr_forcegrab_time) + dist / max(1, cvar_hget(cvarh_vr_forcegrab_speed));

    // The arc peaks vr_forcegrab_arc of the distance above the straight line; lower under a
    // lower ceiling.
    float arc = cvar_hget(cvarh_vr_forcegrab_arc) * dist;
    vector mid = (start + handPos) * 0.5;
    traceline(mid, mid + '0 0 1' * (arc + 8), TRUE, e);
    arc = max(0, (arc + 8) * trace_fraction - 8);

    e.fg_movetype = e.movetype;
    e.fg_origin = e.origin;
    e.fg_angles = e.angles;
    e.fg_solid = e.solid;
    e.fg_think = e.think;
    e.fg_player = self;
    e.fg_hand = xHand;
    e.fg_state = 1;
    e.fg_arrive = time + flight;
    e.fg_gravity = 8 * arc / (flight * flight);

    // Dropped, not thrown: no damage when it lands.
    if(e.throwhit == QVR_THROWHIT_NEVER_HIT)
    {
        e.throwhit = QVR_THROWHIT_HIT;
    }
    e.owner = self; // does not land on the player's head

    e.movetype = MOVETYPE_NOCLIP;
    e.solid = SOLID_NOT;
    e.flags = e.flags - (e.flags & FL_ONGROUND);
    e.vr_spin = '0 0 0';
    e.avelocity_x = crandom() * 60;
    e.avelocity_y = crandom() * 180;
    e.avelocity_z = crandom() * 60;

    e.think = VR_Forcegrab_FlightThink;
    e.nextthink = time;
    setorigin(e, e.origin);

    sound(e, CHAN_AUTO, "forcegrab.wav", 0.65, ATTN_NORM);
    VR_Haptic_ForceLaunch(xHand);
    dprint("force grab: ");
    dprint(e.classname);
    dprint(" flies ");
    dprint(ftos(dist));
    dprint(" units in ");
    dprint(ftos(flight));
    dprint(" s\n");
}

// Isolated mock regression: put a normal grabbable gib beyond the nearest
// gate, verify gravity-glove selection and let its normal homing flight run.
void(vector at) VR_Forcegrab_PortalTest =
{
    entity g = spawn();
    setmodel(g, "progs/gib1.mdl");
    setsize(g, '0 0 0', '0 0 0');
    g.movetype = MOVETYPE_BOUNCE;
    VR_MakeGibGrabbable(g);
    VR_Gib_MakeDestroyable(g, 1);
    setorigin(g, at);
    g.velocity = '0 0 0';
    g.owner = world;
    g.flags = g.flags | FL_ONGROUND;
    makeforward(VRGetHandRot(cVR_MainHand));
    vector image = portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g));
    vector delta = image - VRGetHandPos(cVR_MainHand);
    float eligible = VR_Forcegrab_IsEligible(g);
    bprint(sprintf("portalpulltest: eligible=%g cos=%g cone=%g hand=%v aim=%v\n", eligible,
        normalize(delta) * v_forward, cvar_hget(cvarh_vr_forcegrab_cone), VRGetHandPos(cVR_MainHand), v_forward));
    entity selected = VR_Forcegrab_FindTarget(cVR_MainHand);
    bprint(sprintf("portalpulltest: selected=%g image=%v point=%v\n", selected == g,
        portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g)), VR_Forcegrab_Centre(g)));
    VR_Forcegrab_Launch(g, cVR_MainHand);
    bprint(sprintf("portalpulltest: gate=%g flight=%g\n", g.fg_portal, g.fg_arrive - time));
};

// ----------------------------------------------------------------------------
// Player frame
// ----------------------------------------------------------------------------

void(float xHand) VR_Forcegrab_HandFrame =
{
    // A hand holding an enemy (vr_foegrab.qc) force grabs nothing (his note, vrfiringrange_2026-10-09_10-55: a judo
    // throw's hands locked on to things and pulled them): not while it holds, not for a moment after it lets go (the
    // throw's follow-through), and not until its trigger, if held, is let go.
    if(VR_FoeGrab_HandHolds(self, xHand))
    {
        if(xHand == cVR_OffHand) { self.offhand_fgheldfoe = time; self.offhand_fgrearm = TRUE; }
        else                     { self.mainhand_fgheldfoe = time; self.mainhand_fgrearm = TRUE; }
    }
    if(time < (xHand == cVR_OffHand ? self.offhand_fgheldfoe : self.mainhand_fgheldfoe) + cVR_Forcegrab_AfterFoe)
    {
        VR_Forcegrab_Set(xHand, world, FALSE);
        VR_Forcegrab_WaitsForRelease(xHand, VRGetFireButtonPressed(xHand)); // (the trigger let go meanwhile counts)
        return;
    }
    // Climbing or mantling (the engine's climbing bits: a hand on a ledge, or both as it mantles): neither hand force
    // grabs (his note: things pulled mid-climb).
    if(VRHasBit(self.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING) || VRHasBit(self.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING))
    {
        if(VRGetFireButtonPressed(xHand) && cvar_hget(cvarh_developer) >= 2)
        {
            dprint("forcegrab: off while climbing\n");
        }
        VR_Forcegrab_Set(xHand, world, FALSE);
        return;
    }
    // A busy hand force grabs nothing either, as no grab takes with it (his note, 2026-10-30): the flashlight, a gun's
    // fore-end, a just-seated magazine, a tug (the hand's own lock is this frame's state: VR_HANDFREE_LOCKED).
    if(!cvar_hget(cvarh_vr_forcegrab_mode) || !self.ishuman || self.health <= 0 ||
       !VR_Hand_Free(self, xHand, VR_HANDFREE_LOCKED))
    {
        VR_Forcegrab_Set(xHand, world, FALSE);
        return;
    }
    // Flatscreen play: no hand points (the free hand hangs, and searching along it found what lay at his feet). The
    // preview is on what the grab key would take (VR_Forcegrab_FlatGrab: the same search along the view, the same hand),
    // and the fire button never locks on.
    if(VR_FlatPlay(self))
    {
        VR_Forcegrab_FlatPreview(xHand);
        return;
    }

    entity target = VR_Forcegrab_GetTarget(xHand);
    float trigger = VRGetFireButtonPressed(xHand);

    if(VR_Forcegrab_WaitsForRelease(xHand, trigger) || VR_Forcegrab_IsPulling(xHand))
    {
        VR_Forcegrab_Set(xHand, world, FALSE);
        return;
    }

    // Locked on: flick to pull it; let go of the trigger to cancel.
    if(VR_Forcegrab_IsHandBusy(self, xHand))
    {
        if(!trigger || !VR_Forcegrab_IsEligible(target) ||
           vlen(portal_pullimage(VRGetHandPos(xHand), VR_Forcegrab_Centre(target)) - VRGetHandPos(xHand)) >
               cvar_hget(cvarh_vr_forcegrab_distance) * 1.25)
        {
            VR_Forcegrab_Set(xHand, world, FALSE);
            return;
        }

        if(VR_Forcegrab_Flicked(xHand, target))
        {
            if(VR_AxeStick_IsStuck(target))
            {
                // A thrown axe stuck in something tugs a moment first, then flies (vr_axestick.qc).
                VR_AxeStick_Tug(target, self, xHand);
                VR_Forcegrab_Set(xHand, world, FALSE);
                return;
            }
            VR_Forcegrab_Launch(target, xHand);
            VR_Forcegrab_Set(xHand, world, FALSE);
            VR_Forcegrab_SetPulled(xHand, target);
            return;
        }

        particle2(VR_Forcegrab_GrabPoint(target), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
        return;
    }

    // Pointing with an open hand.
    if(VR_HandGrabUtil_IsHandGrabbing(self, xHand))
    {
        VR_Forcegrab_Set(xHand, world, FALSE);
        return;
    }

    entity best = VR_Forcegrab_FindTarget(xHand);
    if(best != target && best != world && cvar_hget(cvarh_vr_forcegrab_eligible_haptics))
    {
        VR_Haptic_ForceEligible(xHand);
    }

    if(best == world)
    {
        VR_Forcegrab_Set(xHand, world, FALSE);
        return;
    }

    if(trigger)
    {
        VR_Forcegrab_Set(xHand, best, TRUE);
        VR_Haptic_ForceTarget(xHand);
        return;
    }

    VR_Forcegrab_Set(xHand, best, FALSE);
    if(cvar_hget(cvarh_vr_forcegrab_eligible_particles) && random() < 0.12)
    {
        particle2(VR_Forcegrab_GrabPoint(best), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
    }
}

void() W_Frame_Forcegrab =
{
    VR_Forcegrab_HandFrame(cVR_MainHand);
    VR_Forcegrab_HandFrame(cVR_OffHand);
}
