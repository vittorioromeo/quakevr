// button and multiple button

// VR: a brush entity drawing an external brush model instead of one of the map's own ("*N"): an entity
// file can add those (vrfiringrange's second row of monster buttons: maps/vr_spawnpanel.bsp on a
// func_wall, maps/vr_spawnbutton.bsp on a func_button; Misc/quakevr/make_spawn_buttons.py). Unlike the
// map's own models they must be precached before setmodel.
void() VR_PrecacheOwnModel =
{
    if(strlen(self.model) > 0 && substring(self.model, 0, 1) != "*")
    {
        precache_model(self.model);
    }
};

void(entity entPlayer) VRButtonPressHaptic =
{
    if(!entPlayer.ishuman)
    {
        return;
    }

    // (haptic buzzes `self`'s controllers: the touch's self is the button.)
    entity oldSelf = self;
    self = entPlayer;
    if(VRIsTouchingHandFake(entPlayer))
    {
        haptic(0, 0.0, 0.3, 75, 1.0);
        haptic(1, 0.0, 0.3, 75, 1.0);
    }
    else
    {
        haptic(VRGetTouchingHand(entPlayer), 0.0, 0.3, 75, 1.0);
    }
    self = oldSelf;
}

void() button_wait =
{
    self.state = STATE_TOP;
    self.nextthink = self.ltime + self.wait;
    self.think = button_return;
    activator = self.enemy;
    SUB_UseTargets();
    self.frame = 1;            // use alternate textures
    if(cvar_hget(cvarh_vr_debug_wallbuttons))
    {
        dprint(sprintf("button: %s in, frame %.0f, by %s\n", self.model, self.frame, self.enemy.classname));
    }
};

void() button_done =
{
    self.state = STATE_BOTTOM;
};

void() button_return =
{
    vector porg;

    porg_x = self.absmin_x + ((self.absmax_x - self.absmin_x) / 2);
    porg_y = self.absmin_y + ((self.absmax_y - self.absmin_y) / 2);
    porg_z = self.absmin_z + ((self.absmax_z - self.absmin_z) / 2);
    particle2(porg, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 64);

    self.state = STATE_DOWN;

    SUB_CalcMove (self.pos1, self.speed, button_done);

    self.frame = 0;            // use normal textures
    if(self.health)
        self.takedamage = DAMAGE_YES;    // can be shot again
};


void() button_blocked =
{    // do nothing, just don't ome all the way back out
};


string vr_button_how; // what pressed the button now firing, for vr_debug_wallbuttons (button_fire clears it)

// A hub's campaign lectern (vrstart's; buttonEffect 3 running "vr_activestartpaknameidx <n>; ...") whose campaign's
// data is missing: 1 Scourge of Armagon, 2 Dissolution of Eternity (the mission packs), 3 Dimension of the Past,
// 4 Dimension of the Machine, 5 Dawn of the Machine, 6 Arcane Dimensions, 7 Dwell, 8 Quoth (the mods' lecterns,
// vrnotes1122c2) (vr_gamedir.cpp's campaigns: their vr_<folder>_status, 1 installed).
float() button_campaign_unavailable =
{
    if(self.buttonEffect != 3) return FALSE;
    string prefix = substring(self.targetname, 0, 28);
    if(prefix == "vr_activestartpaknameidx 1; ") return !VR_Pack_Hipnotic();
    if(prefix == "vr_activestartpaknameidx 2; ") return !VR_Pack_Rogue();
    if(prefix == "vr_activestartpaknameidx 3; ") return cvar_hget(cvarh_vr_dopa_status) != 1;
    if(prefix == "vr_activestartpaknameidx 4; ") return cvar_hget(cvarh_vr_mg1_status) != 1;
    if(prefix == "vr_activestartpaknameidx 5; ") return cvar_hget(cvarh_vr_mg3_status) != 1;
    if(prefix == "vr_activestartpaknameidx 6; ") return cvar_hget(cvarh_vr_ad_status) != 1;
    if(prefix == "vr_activestartpaknameidx 7; ") return cvar_hget(cvarh_vr_dwell_status) != 1;
    if(prefix == "vr_activestartpaknameidx 8; ") return cvar_hget(cvarh_vr_quoth_status) != 1;
    return FALSE;
};

// What a lectern whose campaign is missing says (button_campaign_unavailable): a mod's (6-8) that it isn't installed.
string() button_campaign_unavailable_text =
{
    string prefix = substring(self.targetname, 0, 28);
    if(prefix == "vr_activestartpaknameidx 6; ") return "Arcane Dimensions is not installed.\nOfficial Campaigns says what it needs.";
    if(prefix == "vr_activestartpaknameidx 7; ") return "Dwell is not installed.\nOfficial Campaigns says what it needs.";
    if(prefix == "vr_activestartpaknameidx 8; ") return "Quoth is not installed.\nOfficial Campaigns says what it needs.";
    return "Campaign unavailable. Restore its owned data; Quake is available.";
};

void() button_fire =
{
    // VR: a command button (buttonEffect 3: a console command, such as the test hall's NEW GAME "campaign 1; map start")
    // only by a player: his hand, his step, what he threw, his shot; never a monster (vr_monsters_press_buttons) nor a
    // thing no player threw (a weapon or limb a blast flung: mp_armed's gib storms pressed NEW GAME, the server went to
    // start and both players were dropped; MP_PLAN.md B12c)
    if(self.buttonEffect == 3 && !(self.enemy.flags & FL_CLIENT))
    {
        return;
    }
    if(VR_AD_ButtonFire()) return; // AD support: preserve AD targets and states

    if(button_campaign_unavailable())
    {
        if(self.enemy.classname == "player")
        {
            centerprint(self.enemy, button_campaign_unavailable_text());
        }
        return;
    }

    if(self.state == STATE_UP || self.state == STATE_TOP || self.state == STATE_DISABLED)
    {
        return;
    }

    if(MG1_Campaign() && self.classname == "mge2m2_electrode_button") {
        if(self.MG1_electrode_pressed) return;
        MG1_ElectrodePressed();
    }

    if(cvar_hget(cvarh_vr_debug_wallbuttons))
    {
        dprint(sprintf("button: %s (target \"%s\") pressed by %s: %s\n", self.model, self.target, self.enemy.classname,
            vr_button_how != NULLSTR ? vr_button_how : "used or shot"));
        if(self.enemy.classname == "player")
        {
            // Where the hand was (a hand far from the button, or from the player, is a stray press).
            float h = VRGetTouchingHand(self.enemy);
            vector hp = h == cVR_OffHand ? self.enemy.offhandpos : self.enemy.handpos;
            dprint(sprintf("button:   hand %g at %v, %.0f from the button's middle %v, %.0f from the player %v (time %.2f)\n",
                h, hp, vlen(hp - realorigin(self)), realorigin(self), vlen(hp - self.enemy.origin), self.enemy.origin,
                time));
        }
    }
    vr_button_how = NULLSTR;
    particle2(realorigin(self), '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 64);

    if(MG_WorldCampaign() && self.items) {
        sound(self, CHAN_ITEM, self.noise4, 1, ATTN_NORM);
        if(MGH_Active()) MGH_horde_key_spend(self.items);
        if(!(self.spawnflags & 32)) self.items = 0;
    }
    sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);

    self.state = STATE_UP;
    SUB_CalcMove(self.pos2, self.speed, button_wait);

    // VR
    if(self.buttonEffect == 1) // Test
    {
        bprint("EFFECTS BUTTON!");
    }
    else if(self.buttonEffect == 2) // Tutorial button
    {
        bprint("Congratulations! You have hands.\n");
    }
    else if(self.buttonEffect == 3) // Command button
    {
        localcmd(self.targetname);
    }
};

void() button_use =
{
    self.enemy = activator;
    button_fire();
};

void() button_touch =
{
    if(VR_AD_ButtonTouch()) return; // AD support

    if(other.classname != "player")
    {
        return;
    }
    // VR: in, or coming out: not pressed again (nor a buzz each frame the hand rests on it).
    if(self.state == STATE_UP || self.state == STATE_TOP || self.state == STATE_DISABLED)
    {
        vr_button_how = NULLSTR;
        return;
    }

    if(!MG_ButtonCanTouch(other)) return;
    VRButtonPressHaptic(other);

    self.enemy = other;
    button_fire();
};

// ----------------------------------------------------------------------------
// VR: what presses a wall button besides a hand (NOTES.md vrfiringrange_2026-10-02_00-56-19, _01-01-58, _01-35-19;
// archive/ROUND21.md, "Wall buttons: weapons and thrown things press them"): all of a held weapon (VR_Buttons_WeaponFrame), and
// a thing thrown at it (button_touch_any). Shot buttons (with health) are as Quake's: shot, or hit hard (T_Damage).

// A hand on it (handtouch), or the engine's line from a hand to its gun's muzzle (vr_wpntouch).
void() button_handtouch =
{
    if(other.classname == "player")
    {
        vr_button_how = VRIsTouchingHandFake(other) ? "the body (hands not tracked)" :
            sprintf("hand %g", VRGetTouchingHand(other));
    }
    button_touch();
};

void() button_wpntouch =
{
    if(other.classname == "player")
    {
        vr_button_how = sprintf("the line from hand %g to its muzzle", VRGetTouchingHand(other));
    }
    button_touch();
};

// The wall buttons a held weapon presses (a chain through .vr_button_next), listed once a map (0: a new map: listed
// again).
.entity vr_button_next;
entity vr_buttons;
float vr_buttons_listed;

void() button_touch_any;

void() VR_Buttons_List =
{
    vr_buttons = world;
    entity b = nextent(world);
    while(b != world)
    {
        if(b.classname != "func_button" && !(MG1_Campaign() && b.classname == "mge2m2_electrode_button")) { b = nextent(b); continue; }
        if(b.vr_wpntouch == button_wpntouch)
        {
            b.vr_button_next = vr_buttons;
            vr_buttons = b;
        }
        b = nextent(b);
    }
    vr_buttons_listed = TRUE;
};

// Whether the segment xA..xB, grown by xR all round, meets the box xLo..xHi (its shares within each axis's slab).
float vr_seg_t0;
float vr_seg_t1;
float(float xA, float xD, float xLo, float xHi) VR_Seg_Slab =
{
    if(fabs(xD) < 0.001)
    {
        return xA >= xLo && xA <= xHi;
    }
    float ta = (xLo - xA) / xD;
    float tb = (xHi - xA) / xD;
    vr_seg_t0 = max(vr_seg_t0, min(ta, tb));
    vr_seg_t1 = min(vr_seg_t1, max(ta, tb));
    return vr_seg_t0 <= vr_seg_t1;
};

float(vector xA, vector xB, float xR, vector xLo, vector xHi) VR_SegmentMeetsBox =
{
    vector d = xB - xA;
    vector r = '1 1 1' * xR;
    xLo = xLo - r;
    xHi = xHi + r;
    vr_seg_t0 = 0;
    vr_seg_t1 = 1;
    if(!VR_Seg_Slab(xA_x, d_x, xLo_x, xHi_x))
    {
        return FALSE;
    }
    if(!VR_Seg_Slab(xA_y, d_y, xLo_y, xHi_y))
    {
        return FALSE;
    }
    return VR_Seg_Slab(xA_z, d_z, xLo_z, xHi_z);
};

// A wall button a held thing may press now: not freed, still pressed by touch, not in or coming out.
float(entity xButton) VR_Button_Pressable =
{
    if(!VR_AD_ButtonEnabled(xButton)) return FALSE; // AD support: an AD button its map has disabled (vr_ad_bridge.qc)
    return xButton.solid == SOLID_BSP && xButton.vr_wpntouch == button_wpntouch && xButton.state != STATE_UP &&
           xButton.state != STATE_TOP && xButton.state != STATE_DISABLED;
};

// Player `xPlayer`'s hand `xHand` presses wall button `xButton` (with what: vr_button_how).
void(entity xPlayer, float xHand, entity xButton) VR_Button_PressBy =
{
    xPlayer.touchinghand = xHand; // the buzz's hand (VRButtonPressHaptic)
    entity oself = self;
    self = xButton;
    if(!MG_ButtonCanTouch(xPlayer)) { self = oself; return; }
    self.enemy = xPlayer;
    VRButtonPressHaptic(xPlayer);
    button_fire();
    self = oself;
};

// A prop held in hand `xHand` (a health or ammo box, a crate, a rock, a gib; NOTES.md vrfiringrange_2026-10-03_02-23-25)
// presses a wall button it touches, as a held weapon does: its shape as the hand holds it (the engine's held body:
// heldbox), grown by vr_button_prop_reach; its box (absmin..absmax) if it has no held body.
void(entity xPlayer, float xHand) VR_Buttons_PropFrame =
{
    entity held = VR_Carry_Held(xPlayer, xHand);
    if(held == world || (xHand == cVR_OffHand && held == xPlayer.mainhand_held)) // (held in both: once)
    {
        return;
    }
    float reach = max(0, cvar_hget(cvarh_vr_button_prop_reach)) * 0.01 * VRMetersToUnits();
    if(cvar_hget(cvarh_vr_debug_wallbuttons) >= 2)
    {
        dprint(sprintf("button: hand %g holds %s, box %v to %v, reach %.1f\n", xHand, held.classname, held.absmin,
            held.absmax, reach));
    }
    entity b;
    for(b = vr_buttons; b != world; b = b.vr_button_next)
    {
        if(!VR_Button_Pressable(b))
        {
            continue;
        }
        vector lo = b.origin + b.mins;
        vector hi = b.origin + b.maxs;
        float meets = heldbox(held, lo, hi, reach);
        string how = "shape";
        if(meets < 0)
        {
            how = "box";
            float overlaps = (held.absmin_x <= hi_x + reach) && (held.absmax_x >= lo_x - reach) &&
                             (held.absmin_y <= hi_y + reach) && (held.absmax_y >= lo_y - reach) &&
                             (held.absmin_z <= hi_z + reach) && (held.absmax_z >= lo_z - reach);
            meets = overlaps;
        }
        if(meets > 0)
        {
            vr_button_how = sprintf("the %s held in hand %g (its %s)", held.classname, xHand, how);
            VR_Button_PressBy(xPlayer, xHand, b);
        }
    }
};

// Each frame (PlayerVRMelee, after VR_Melee_Frame): a weapon held in either hand presses a wall button it touches, all
// of it as its blows strike (VR_Melee_Line: from its pommel, handle's end or butt to its tip or muzzle; carried off its
// handle, its two ends), grown by vr_button_weapon_reach. (The engine's test, a thin line from the hand to the muzzle
// only, missed a sword laid against a button: its blade's middle line never reached into it.) A held prop too
// (vr_button_prop: VR_Buttons_PropFrame).
void() VR_Buttons_WeaponFrame =
{
    if(!vr_buttons_listed)
    {
        VR_Buttons_List();
    }
    if(vr_buttons == world || !VRHandsTracked(self))
    {
        return;
    }
    float props = cvar_hget(cvarh_vr_button_prop);
    float reach = max(0, cvar_hget(cvarh_vr_button_weapon_reach)) * 0.01 * VRMetersToUnits();
    entity p = self;
    float h;
    for(h = 0; h < 2; ++h)
    {
        if(props)
        {
            VR_Buttons_PropFrame(p, h);
        }
        float thing = VR_Melee_Thing(p, h);
        if(!VR_Melee_HoldsWeapon(thing) || !VR_Melee_Line(p, h, thing))
        {
            continue;
        }
        vector lineNear = vr_mline_near;
        vector lineFar = vr_mline_far;
        if(cvar_hget(cvarh_vr_debug_wallbuttons) >= 2)
        {
            dprint(sprintf("button: hand %g weapon line %v to %v, reach %.1f\n", h, lineNear, lineFar, reach));
        }
        entity b;
        for(b = vr_buttons; b != world; b = b.vr_button_next)
        {
            if(!VR_Button_Pressable(b) ||
               !VR_SegmentMeetsBox(lineNear, lineFar, reach, b.origin + b.mins, b.origin + b.maxs))
            {
                continue;
            }
            vr_button_how = sprintf("the weapon in hand %g (all of it: %v to %v)", h, lineNear, lineFar);
            VR_Button_PressBy(p, h, b);
        }
    }
};

// A thing thrown at a wall button presses it (vr_button_throw): a weapon, a rock, a box, a gib or a head, going at
// vr_button_throw_speed or faster (the physics' props touch it with the speed they came at: vr_box3d.cpp, touches).
// Not a monster or a player, nor a missile (a shot: as Quake's, only a shot button minds it).
float(entity xThing) VR_Button_Thrown =
{
    // Cosmetic fragments have no gameplay interaction; large gibs still press buttons.
    if(xThing.vr_sgib || xThing.classname == "vr_smallgib")
    {
        return FALSE;
    }
    if((xThing.flags & (FL_CLIENT | FL_MONSTER)) || xThing.movetype == MOVETYPE_FLYMISSILE ||
       xThing.movetype == MOVETYPE_BOUNCEMISSILE || xThing.movetype == MOVETYPE_FLY)
    {
        return FALSE;
    }
    return xThing.classname == "thrown_weapon" || xThing.vr_rigid || xThing.handtouch == VR_Carry_Handtouch;
};

// vr_monsters_press_buttons (default 0: id's maps are made for the player pressing them): a floor button stepped on by
// a living monster, or landed on by an object heavy enough (vr_monsters_press_buttons_mass kg: the momentum/weight
// rule, VR_Thrown_Mass), presses it as the player's foot does. TRUE: pressed.
float(entity xThing) VR_Button_PressedBy =
{
    if(!cvar_hget(cvarh_vr_monsters_press_buttons) || (xThing.flags & FL_CLIENT) || self.state == STATE_UP ||
       self.state == STATE_TOP || self.state == STATE_DISABLED)
    {
        return FALSE;
    }
    vector dir = normalize(self.movedir);
    if(dir_z >= -0.7)
    {
        return FALSE; // (a wall button: a hand's, or a thing thrown at it: VR_Button_Thrown)
    }
    float monster = (xThing.flags & FL_MONSTER) && xThing.health > 0;
    if(!monster && (!VR_Button_Thrown(xThing) || VR_Thrown_Mass(xThing) < cvar_hget(cvarh_vr_monsters_press_buttons_mass)))
    {
        return FALSE;
    }
    if(!MG_ButtonCanTouch(xThing)) return FALSE;
    vr_button_how = sprintf("%s on it", xThing.classname);
    self.enemy = xThing;
    button_fire();
    return TRUE;
};

// The touch of a button pressed by touch (not a shot one): a floor button stepped on (VR: as Quake's; a wall button
// isn't pressed by the body, only by a hand), and anything thrown at it.
void() button_touch_any =
{
    local vector dir;

    if(other.classname == "player")
    {
        // (by its direction: the official campaigns keep an authored movedir as the whole move, '0 0 -8')
        dir = normalize(self.movedir);
        if(dir_z < -0.7)
        {
            vr_button_how = "stepped on";
            button_touch();
        }
        return;
    }
    if(VR_Button_PressedBy(other))
    {
        return;
    }
    if(!cvar_hget(cvarh_vr_button_throw) || !VR_Button_Thrown(other))
    {
        return;
    }
    float speed = vlen(other.velocity);
    if(speed < cvar_hget(cvarh_vr_button_throw_speed) || self.state == STATE_UP || self.state == STATE_TOP ||
       self.state == STATE_DISABLED)
    {
        return;
    }
    // Who threw it is who pressed it (the targets' activator), else the thing itself.
    entity who = other;
    if(other.owner.flags & FL_CLIENT)
    {
        who = other.owner;
    }
    else if(other.carry_letgo.flags & FL_CLIENT)
    {
        who = other.carry_letgo;
    }
    if(!MG_ButtonCanTouch(who)) return;
    vr_button_how = sprintf("%s thrown at it, %.0f u/s", other.classname, speed);
    self.enemy = who;
    button_fire();
};

void() button_killed =
{
    self.enemy = damage_attacker;
    self.health = self.max_health;
    self.takedamage = DAMAGE_NO;    // wil be reset upon return
    button_fire();
};


/*QUAKED func_button (0 .5 .8) ?
When a button is touched, it moves some distance in the direction of it's angle, triggers all of it's targets, waits some time, then returns to it's original position where it can be triggered again.

"angle"        determines the opening direction
"target"    all entities with a matching targetname will be used
"speed"        override the default 40 speed
"wait"        override the default 1 second wait (-1 = never return)
"lip"        override the default 4 pixel lip remaining at end of move
"health"    if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
"buttonEffect" // VR
0) normal button
N) code button
*/
void() func_button =
{
    if(VR_SF_SpawnInhibited()) return;
    if(MG_WorldCampaign()) MG_ButtonInit();
    // The hub's Continue button ("vr_continue"): there only when there is a save to continue (the engine's
    // vr_continue_available, looked at as a Quake VR map spawns: vr_continue.cpp); its save is shown over it.
    if(self.buttonEffect == 3 && substring(self.targetname, 0, 11) == "vr_continue" && !cvar_hget(cvarh_vr_continue_available))
    {
        remove(self);
        return;
    }
    if(button_campaign_unavailable())
    {
        self.worldtext = strcat(self.worldtext, "\n(unavailable)");
    }

    if(self.sounds == 0)
    {
        precache_sound("buttons/airbut1.wav");
        self.noise = "buttons/airbut1.wav";
    }
    else if(self.sounds == 1)
    {
        precache_sound("buttons/switch21.wav");
        self.noise = "buttons/switch21.wav";
    }
    else if(self.sounds == 2)
    {
        precache_sound("buttons/switch02.wav");
        self.noise = "buttons/switch02.wav";
    }
    else if(self.sounds == 3)
    {
        precache_sound("buttons/switch04.wav");
        self.noise = "buttons/switch04.wav";
    }

    float mgExplicitMove = MG_ExplicitMoveDir();
    SetMovedir();

    self.movetype = MOVETYPE_PUSH;
    self.solid = SOLID_BSP;
    VR_PrecacheOwnModel();
    setmodel(self, self.model);

    self.blocked = button_blocked;
    self.use = button_use;

    if(self.health)
    {
        self.max_health = self.health;
        self.th_die = button_killed;
        self.takedamage = DAMAGE_YES;
    }
    else
    {
        // VR: For vertical button, let's enable normal touch as well so that
        // they can activated by stepping on them; and every one is pressed by
        // what is thrown at it (button_touch_any).
        self.touch = button_touch_any;

        self.handtouch = button_handtouch;
        self.vr_wpntouch = button_wpntouch;
    }

    if(!self.speed)
        self.speed = 40;
    if(!self.wait)
        self.wait = 1;
    if(!self.lip)
        self.lip = 4;

    // HONEY
    if(!MG_WorldCampaign() && self.items) {
        self.flags = self.flags | FL_SPECIFICDAMAGE;
    }

    self.state = STATE_BOTTOM;

    self.pos1 = self.origin;
    if(mgExplicitMove) self.pos2 = self.pos1 + self.movedir;
    else self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);

    // HONEY
    if(!VR_OtherFlags() && (self.spawnflags & START_DISABLED)) {
        button_disable(self);
    }

    if(self.worldtext != NULLSTR)
    {
        vector dir = self.movedir;
        vector ang = vectoangles(dir);

        // Its board's half height (vr_text3d.cpp's boards: 8 units a character at scale 1, half a character a row,
        // 1.2 characters of margin and bezel). On a button shorter than 24 (vrstart's) just over the button, its board
        // 2 above the top; on the others 12 over its centre, as always.
        float sc = self.worldtext_scale != 0 ? self.worldtext_scale : 1;
        float rows = 1;
        float n = strlen(self.worldtext);
        for(float i = 0; i < n; i++)
        {
            if(str2chr(self.worldtext, i) == 10) rows++;
        }
        float half = 8 * sc * (rows * 0.5 + 1.2);
        float up = 12;
        if(self.size_z < 24) up = self.size_z * 0.5 + 2 + half;
        self.vr_button_label_top = up + half - self.size_z * 0.5;

        float wth = worldtext_hmake();
        worldtext_hsettext(wth, self.worldtext);
        worldtext_hsetpos(wth, realorigin(self) + '0 0 1' * up - dir * 6.0);
        worldtext_hsetangles(wth, ang);
        worldtext_hsethalign(wth, self.worldtext_halign);
        
        if(self.worldtext_scale != 0)
        {
            worldtext_hsetscale(wth, self.worldtext_scale);
        }
    }
};

void() func_particle_emitter_think =
{
    particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_BIGSMOKE, 1);
    self.nextthink = time + 0.1;
}

void() func_particle_emitter =
{
    self.think = func_particle_emitter_think;
    self.nextthink = time + 0.1;
}

void() func_worldtext_banner_think =
{
    float wth = self.weapon;
    float len = self.t_length;
    float nPages = self.lip;

    float startIdx;
    float endIdx;

    if(self.state == 0) // On first page
    {
        startIdx = 0;
        endIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, 0);
    }
    else if(self.state == (nPages - 1)) // On last page
    {
        startIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state - 1) + 1;
        endIdx = len;
    }
    else
    {
        startIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state - 1) + 1;
        endIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state);
    }

    string newText = substring(self.worldtext, startIdx, endIdx - startIdx);
    worldtext_hsettext(wth, newText);

    self.state += 1;
    if(self.state == nPages)
    {
        self.state = 0;
    }

    self.nextthink = time + (self.speed * (endIdx - startIdx));
}

float(entity xEntWorldText, float xPageIdx)
VR_WorldTextUtil_GetPageStringCharStartIdx =
{
    ASSERT(xPageIdx >= 0);
    ASSERT(xPageIdx < 6);
    ASSERT(xPageIdx < xEntWorldText.lip);

    return xEntWorldText.holsterhover[xPageIdx];
}

void(entity xEntWorldText, float xPageIdx, float xCharStartIdx)
VR_WorldTextUtil_SetPageStringCharStartIdx =
{
    ASSERT(xPageIdx >= 0);
    ASSERT(xPageIdx < 6);
    ASSERT(xPageIdx < xEntWorldText.lip);

    xEntWorldText.holsterhover[xPageIdx] = xCharStartIdx;
}

float(entity xEntWorldText)
VR_WorldTextUtil_InitializePages =
{
    string s = xEntWorldText.worldtext;
    ASSERT(s != NULLSTR);

    float nSeps = 0;
    float len = xEntWorldText.t_length;
    for(float i = 0; i < len; ++i)
    {
        if(str2chr(s, i) == '$')
        {
            VR_WorldTextUtil_SetPageStringCharStartIdx(xEntWorldText, nSeps, i);
            ++nSeps;
        }
    }

    return nSeps + 1;
}

// Parameters:
// * `.worldtext`: Text to display. The single character `$` is interpreted as
//   a page break and will make the banner automatically scroll between pages.
// * `.worldtext_halign`: Horizontal text alignment. (`0`: Left, `1`: Center,
//   `2`: Right)
// * `.speed`: Time to scroll to the next page, in seconds per character.
void() func_worldtext_banner =
{
    ASSERT(self.worldtext_halign == 0 ||
           self.worldtext_halign == 1 ||
           self.worldtext_halign == 2);

    self.movetype = MOVETYPE_NONE;
    self.solid = SOLID_NOT;
    setmodel(self, self.model);

    if(self.worldtext == NULLSTR)
    {
        return;
    }

    // Cache string length
    self.t_length = strlen(self.worldtext);

    // Initialize pages
    self.state = 0; // Current page
    self.lip = VR_WorldTextUtil_InitializePages(self); // Number of pages

    // Create and cache world text handle
    float wth = worldtext_hmake();
    self.weapon = wth;

    worldtext_hsetpos(wth, realorigin(self));
    worldtext_hsetangles(wth, self.angles + '0 180 0');
    worldtext_hsethalign(wth, self.worldtext_halign);

    if(self.worldtext_scale != 0)
    {
        worldtext_hsetscale(wth, self.worldtext_scale);
    }

    if(self.lip > 1)
    {
        self.think = func_worldtext_banner_think;
        self.nextthink = time + 0.05;
    }
    else
    {
        worldtext_hsettext(wth, self.worldtext);
    }
}

void() func_weapon_dispenser_use =
{
    CreateThrownWeapon(self, self.weapon, 0 /* weaponflags */,
        WeaponInst_New(WeaponIdToBaseClipSize(self.weapon)) /* a new one, loaded */,
        self.origin, randomVec(180),
        '0 0 0', LegacyThrowSpin('0 0 0', randomVec(20)),
        FALSE /* disappear on hit */,
        FALSE /* deal damage */,
        WeaponIdToThrowDamage(self.weapon)
    );
}

void() func_weapon_dispenser =
{
    self.movetype = MOVETYPE_NONE;
    self.solid = SOLID_NOT;
    setmodel(self, self.model);

    self.use = func_weapon_dispenser_use;
}

// A weapon lying ready to be picked up: "weapon" its id (WID_*), "weaponflags" its flags (a knight's
// sword, WID_SWORD 13, with 1 is the hell knight's; an ogre's chainsaw, WID_CHAINSAW 14, full of fuel; a grunt's
// shotgun, WID_GRUNTGUN 15, and an enforcer's laser rifle, WID_ENFRIFLE 16, full: Enemy Weapons' Shells, Shots; the
// crowbar, WID_CROWBAR 17: vr_crowbar.qc, whose weapon_crowbar is the same; AD support: Arcane Dimensions' soldiers'
// guns, 20..27, full: vr_ad_enemyguns.qc, Quake VR's stand-ins without AD's data). Spawnflag 1 (AS_PLACED): it lies as its
// "angles" (pitch yaw roll) turn it, not any way (vrtrailer's Super Axe on its pedestal). Spawnflag 2 (BY_HANDLE): a hand
// closing anywhere on it takes it by its handle, ready to use, never carried by a hotspot (vr_grab_by_handle).
float WEAPON_GRABBABLE_AS_PLACED = 1;
float WEAPON_GRABBABLE_BY_HANDLE = 2;

// The weapon spawner `xSpawner` lays (its origin, its turn), the weapon lying about; world without the weapon's data.
// vrtrailer's reset lays it again (vr_trailer.qc).
// Its drawn box turned as it lies (an alias model's pitch the other way): the lowest of its corners, from its origin.
float(entity w) VR_WeaponGrabbable_Lowest =
{
    vector dlo = drawnbounds(w, 0);
    vector dhi = drawnbounds(w, 1);
    makevectors('-1 0 0' * w.angles_x + '0 1 0' * w.angles_y + '0 0 1' * w.angles_z);
    float lo = 100000;
    for(float c = 0; c < 8; c++)
    {
        vector k = '1 0 0' * ((c & 1) ? dhi_x : dlo_x) + '0 1 0' * ((c & 2) ? dhi_y : dlo_y) + '0 0 1' * ((c & 4) ? dhi_z : dlo_z);
        lo = min(lo, v_forward_z * k_x - v_right_z * k_y + v_up_z * k_z);
    }
    return lo;
};

// Turned at random, a long weapon placed a little over a table (vrfiringrange's laser cannons: 12 units over theirs)
// could start sunk into it, and the physics threw it out of it across the range: raised until its turned drawn box
// clears what is under its origin (it falls onto it and settles as before).
void(entity w) VR_WeaponGrabbable_Clear =
{
    float lo = VR_WeaponGrabbable_Lowest(w);
    traceline(w.origin, w.origin + '0 0 1' * (lo - 8), TRUE, w);
    if(trace_fraction >= 1 || trace_startsolid)
    {
        return;
    }
    float lift = trace_endpos_z + 1 - (w.origin_z + lo);
    if(lift > 0)
    {
        setorigin(w, w.origin + '0 0 1' * lift);
    }
};

entity(entity xSpawner) VR_WeaponGrabbable_Make =
{
    // Turned any way, still: it falls and settles on its drawn shape (a rigid body, MakeThrown).
    vector rot = (xSpawner.spawnflags & WEAPON_GRABBABLE_AS_PLACED) ? xSpawner.angles : randomVec(180);
    VR_ADGun_Placed(xSpawner.weapon); // AD support: an AD soldier's gun (20..27): its model and sounds (vr_ad_enemyguns.qc)
    VR_ADMelee_Placed(xSpawner.weapon, xSpawner.weaponflags); // AD support: an AD melee weapon (vr_ad_melee.qc)
    entity inst = WeaponInst_New(WeaponIdToBaseClipSize(xSpawner.weapon)); // a new one, loaded
    inst.wi_adup = vr_grab_adup; // AD support: an upgrade's prop (the toolgun)
    inst.wi_dwvar = vr_grab_dwvar; // Dwell's weapons: a variant's prop (the toolgun; dw_items.qc DW_WeaponProp)
    if(inst.wi_dwvar) { inst.wi_adup = 0; }
    inst.wi_clip = VR_ClipSizeOf(xSpawner.weapon, inst); // (the Widowmaker's: its whole tube, not the super shotgun's 2)
    entity w = CreateThrownWeapon(xSpawner, xSpawner.weapon, xSpawner.weaponflags,
        inst,
        xSpawner.origin, rot,
        '0 0 0', '0 0 0',
        FALSE /* disappear on hit */,
        FALSE /* deal damage */,
        WeaponIdToThrowDamage(xSpawner.weapon)
    );
    vr_grab_made = w;
    w.vr_grab_by_handle = (xSpawner.spawnflags & WEAPON_GRABBABLE_BY_HANDLE) ? 1 : 0;
    if(w)
    {
        VR_WeaponGrabbable_Clear(w);
    }
    return w;
};

/*QUAKED func_weapon_grabbable (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A weapon lying about (Quake VR): "weapon" its id, "weaponflags" its flags. It falls from its origin and settles on its
shape. AS_PLACED: it lies as "angles" turn it (none: any way). BY_HANDLE: a hand closing anywhere on it takes it by its
handle, ready to use (never carried by one of its hotspots).
*/
void() func_weapon_grabbable =
{
    self.movetype = MOVETYPE_NONE;
    self.solid = SOLID_NOT;
    // The spawner draws nothing: only the weapon it lays is seen (a model left on it stood floating where it was made
    // beside its weapon, untouchable: the weapon_* classnames' from the toolgun, his report 2026-11-08).
    if(self.model != NULLSTR) { precache_model(self.model); }
    self.model = NULLSTR;
    setmodel(self, NULLSTR);
    VR_WeaponGrabbable_Make(self);
}

// Map classnames for the weapons a player holds that had none (his decision, 2026-11-08): each a func_weapon_grabbable
// of its weapon id and flags, its model the weapon table's (WeaponIdToModel), gone where its pack is missing
// (VR_Pack_WeaponAvailable). The names are permanent map API (quakevr.fgd; archive/ROUND24.md "weapon_* classnames"). The axe's
// is AD's (in an AD map AD's own pickup still spawns: vr_ad.cpp adOwnedClashes), so the toolgun's and the scenes' "Axe"
// is a func_weapon_grabbable of weapon 2 (vr_toolgun.cpp), holdable in every map.
void(float xWid, float xFlags) VR_WeaponClass_Spawn =
{
    if(!VR_Pack_WeaponAvailable(xWid)) { remove(self); return; }
    self.weapon = xWid;
    self.weaponflags = xFlags;
    precache_model(WeaponIdToModel(xWid, xFlags)); // (the weapon's; the spawner itself draws nothing)
    func_weapon_grabbable();
};

/*QUAKED weapon_axe (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
The axe lying ready to be picked up (Quake VR): a melee weapon. It falls from its origin and settles on the floor, a
physics object as func_weapon_grabbable's weapons (the same as one with weapon 2). In an Arcane Dimensions map AD's
own axe pickup spawns instead. AS_PLACED: it lies as "angles" turn it (none: any way).
*/
void() weapon_axe = { VR_WeaponClass_Spawn(WID_AXE, 0); };
/*QUAKED weapon_knight_sword (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A knight's sword lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its origin and
settles on the floor (func_weapon_grabbable with weapon 13). AS_PLACED: it lies as "angles" turn it (none: any way).
*/
void() weapon_knight_sword = { VR_WeaponClass_Spawn(WID_SWORD, 0); };
/*QUAKED weapon_hknight_sword (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A death knight's sword lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its
origin and settles on the floor (func_weapon_grabbable with weapon 13, weaponflags 1). AS_PLACED: it lies as "angles"
turn it (none: any way).
*/
void() weapon_hknight_sword = { VR_WeaponClass_Spawn(WID_SWORD, QVR_WPNFLAG_USE_SECONDARY_AMMO); };
/*QUAKED weapon_dagger (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A dagger lying ready to be picked up (Quake VR): a short one-handed blade, the knight's sword's kind (it swings, stabs,
sticks in and is thrown as a sword does). It falls from its origin and settles on the floor (func_weapon_grabbable with
weapon 13, weaponflags 3072). AS_PLACED: it lies as "angles" turn it (none: any way).
*/
void() weapon_dagger = { VR_WeaponClass_Spawn(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER)); };
/*QUAKED weapon_spear (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A spear lying ready to be picked up (Quake VR): an ash shaft with a steel head, held as a pole weapon as the Crystal Lance
is (the other hand anywhere on it); it thrusts, sticks in by its point, is thrown point first and uses no ammo. It falls
from its origin and settles on the floor (func_weapon_grabbable with weapon 13, weaponflags 3328). AS_PLACED: it lies as
"angles" turn it (none: any way).
*/
void() weapon_spear = { VR_WeaponClass_Spawn(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_SPEAR)); };
/*QUAKED weapon_chainsaw (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
An ogre's chainsaw lying ready to be picked up (Quake VR): a melee weapon with a full tank of fuel. It falls from its
origin and settles on the floor (func_weapon_grabbable with weapon 14). AS_PLACED: it lies as "angles" turn it (none:
any way).
*/
void() weapon_chainsaw = { VR_WeaponClass_Spawn(WID_CHAINSAW, 0); };
/*QUAKED weapon_gruntgun (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A grunt's burst rifle lying ready to be picked up (Quake VR): a 3-round burst, its magazine full (it takes no ammunition
of yours). It falls from its origin and settles on the floor (func_weapon_grabbable with weapon 15). AS_PLACED: it lies
as "angles" turn it (none: any way).
*/
void() weapon_gruntgun = { VR_WeaponClass_Spawn(WID_GRUNTGUN, 0); };
/*QUAKED weapon_enfrifle (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
An enforcer's laser rifle lying ready to be picked up (Quake VR): its cell full (it takes no ammunition of yours). It
falls from its origin and settles on the floor (func_weapon_grabbable with weapon 16). AS_PLACED: it lies as "angles"
turn it (none: any way).
*/
void() weapon_enfrifle = { VR_WeaponClass_Spawn(WID_ENFRIFLE, 0); };

// A monster dispenser (vrfiringrange's monster buttons): when used, spawns the monster "weapon" at its
// origin. 0..4 are the map's own row of buttons (west railing), the rest the second row its entity file
// adds (east edge):
//   0 soldier, 1 ogre, 2 zombie, 3 shambler, 4 scrag,
//   5 knight, 6 hell knight, 7 rottweiler, 8 enforcer, 9 fiend, 10 vore, 11 spawn,
//   12 gremlin, 13 centroid (Scourge of Armagon), 14 mummy, 15 phantom swordsman, 16 wrath,
//   17 overlord (Dissolution of Eternity).
// Tests only (impulse 241's vr_test_spawn; no button): 18 the Guardian (Dissolution of Eternity's monster_morph, its
// Egyptian look), 19 the dragon (Dissolution of Eternity), 20 the marksman ogre (Honey's in a Honey map, else Dimension of the
// Machine's: id's ogre; honey_mon_ogre.qc);
// Dawn of the Machine's from 30: 30 an infected grunt, 31 knight, 32 enforcer, 33 death knight (vr_mg3_infected.qc),
// 34 the rocket ogre (vr_mg3_ogre.qc), 35 the demo dog (vr_mg3_demodog.qc), 36 the ranged knight (vr_mg3_rknight.qc).
// Dawn of the Machine's (read in place from the owned pack: owned/mg3/), from 40: 40 the orb, 41 the slime, 42 a ghost,
// 43 a hanging sacrifice (misc_sacrifice: gibbed when struck or used), 44 the lava man (MG3's: monster_lava_man_mg3),
// 45 the super shambler; from 60 (vr_mg3_shub.qc): 60 Shub-Niggurath (free: killed, she ends nothing), 61 a shub zombie
// (rising: vr_mg3_shub_zombie.qc), 62 an eye of hers that spirals spheres at you, 63 her seeker eye.
// 45 the super shambler; from 50 its bosses: 50 Chthon (monster_boss_final, killable, woken at you; vr_mg3_chthon.qc).
// The model of the second row's monsters: the mission packs' (and the registered game's) may not be
// installed, and precaching a missing model is an error.
string(float choice) VR_EnemyDispenser_Model =
{
         if(choice == 5)  { return "progs/knight.mdl"; }
    else if(choice == 6)  { return "progs/hknight.mdl"; }
    else if(choice == 7)  { return "progs/dog.mdl"; }
    else if(choice == 8)  { return "progs/enforcer.mdl"; }
    else if(choice == 9)  { return "progs/demon.mdl"; }
    else if(choice == 10) { return "progs/shalrath.mdl"; }
    else if(choice == 11) { return "progs/tarbaby.mdl"; }
    else if(choice == 12) { return "progs/grem.mdl"; }
    else if(choice == 13) { return "progs/scor.mdl"; }
    else if(choice == 14) { return "progs/mummy.mdl"; }
    else if(choice == 15) { return "progs/sword.mdl"; }
    else if(choice == 16) { return "progs/wrath.mdl"; }
    else if(choice == 17) { return "progs/s_wrath.mdl"; }
    else if(choice == 18) { return "progs/morph_eg.mdl"; }
    else if(choice == 19) { return "progs/dragon.mdl"; }
    else if(choice == 20) { return "progs/ogre.mdl"; } // (Honey's model only in its maps: monster_ogre_marksman)
    // Dawn of the Machine's (30..: vr_mg3_*.qc). The infected: the registered game's models they turn into.
    else if(choice == 30) { return "progs/zombie.mdl"; }
    else if(choice == 31) { return "progs/zombie.mdl"; }
    else if(choice == 32) { return "progs/demon.mdl"; }
    else if(choice == 33) { return "progs/demon.mdl"; }
    else if(choice == 34) { return "owned/mg3/progs/ogre_rocket.mdl"; } // (MG3's own: its pack's, read in place)
    else if(choice == 35) { return "owned/mg3/progs/dog_explosive.mdl"; }
    else if(choice == 36) { return "owned/mg3/progs/rknight.mdl"; }
    else if(choice == 40) { return "owned/mg3/progs/teleporter_eye_blink.mdl"; }
    else if(choice == 41) { return "progs/tarbaby.mdl"; }
    else if(choice == 42) { return "progs/player.mdl"; }
    else if(choice == 43) { return "owned/mg3/progs/player_hanging_animated.mdl"; }
    else if(choice == 44) { return "owned/mg3/progs/lavaman.mdl"; }
    else if(choice == 45) { return "owned/mg3/progs/shambler_blood.mdl"; }
    else if(choice == 60) { return "owned/mg3/progs/teleporter_eye.mdl"; } // (Shub: the registered game's model, her eyes MG3's)
    else if(choice == 61) { return "progs/zombie.mdl"; }
    else if(choice == 62) { return "owned/mg3/progs/teleporter_eye.mdl"; }
    else if(choice == 63) { return "owned/mg3/progs/teleporter_eye.mdl"; }
    else if(choice == 50) { return "progs/boss.mdl"; } // (id's: MG3's spheres too, its spawn checks)
    else if(choice == 70) { return "progs/e1/mon_kami.mdl"; }      // Dwell's (dwell/dw_monsters.qc; DWELL.md P2b)
    else if(choice == 71) { return "progs/e2/mon_brute.mdl"; }
    else if(choice == 72) { return "progs/e2/mon_excavator.mdl"; }
    else if(choice == 73) { return "progs/mon_d1boss.mdl"; }
    else if(choice >= 200 && VR_AD_DispenserModel(choice) != "") { return VR_AD_DispenserModel(choice); } // AD support: AD's monsters (vr_ad_monsters.qc)

    return NULLSTR;
};

// The monster `choice` (a dispenser's "weapon") spawned on self: its classname and its spawn function, as a map's
// (VR_Probe_Kinds makes each kind the map's dispensers can make this way as the map loads, then removes it).
void(float choice) VR_EnemyDispenser_Spawn =
{
    // The classname a map's monster has: sight sounds, obituaries and the like go by it.
    if(VR_AD_DispenserSpawn(choice))
    {
        return; // AD support: AD's monsters, from 100 (vr_ad_monsters.qc)
    }
         if(choice == 0)  { self.classname = "monster_army";        monster_army(); }
    else if(choice == 1)  { self.classname = "monster_ogre";        monster_ogre(); }
    else if(choice == 2)  { self.classname = "monster_zombie";      monster_zombie(); }
    else if(choice == 3)  { self.classname = "monster_shambler";    monster_shambler(); }
    else if(choice == 4)  { self.classname = "monster_wizard";      monster_wizard(); }
    else if(choice == 5)  { self.classname = "monster_knight";      monster_knight(); }
    else if(choice == 6)  { self.classname = "monster_hell_knight"; monster_hell_knight(); }
    else if(choice == 7)  { self.classname = "monster_dog";         monster_dog(); }
    else if(choice == 8)  { self.classname = "monster_enforcer";    monster_enforcer(); }
    else if(choice == 9)  { self.classname = "monster_demon1";      monster_demon1(); }
    else if(choice == 10) { self.classname = "monster_shalrath";    monster_shalrath(); }
    else if(choice == 11) { self.classname = "monster_tarbaby";     monster_tarbaby(); }
    else if(choice == 12) { self.classname = "monster_gremlin";     monster_gremlin(); }
    else if(choice == 13) { self.classname = "monster_scourge";     monster_scourge(); }
    else if(choice == 14) { self.classname = "monster_mummy";       monster_mummy(); }
    else if(choice == 15) { self.classname = "monster_sword";       monster_sword(); }
    else if(choice == 16) { self.classname = "monster_wrath";       monster_wrath(); }
    else if(choice == 17) { self.classname = "monster_super_wrath"; monster_super_wrath(); }
    else if(choice == 18) { self.classname = "monster_morph";       self.spawnflags = 4 /* MORPH_EGYPT */; monster_morph(); }
    else if(choice == 19) { self.classname = "monster_dragon";      monster_dragon(); }
    else if(choice == 20) { self.classname = "monster_ogre_marksman"; monster_ogre_marksman(); }
    else if(choice == 30) { self.classname = "monster_army_infected"; monster_army_infected(); }
    else if(choice == 31) { self.classname = "monster_knight_infected"; monster_knight_infected(); }
    else if(choice == 32) { self.classname = "monster_enforcer_infected"; monster_enforcer_infected(); }
    else if(choice == 33) { self.classname = "monster_hell_knight_infected"; monster_hell_knight_infected(); }
    else if(choice == 34) { self.classname = "monster_ogre_rocket"; monster_ogre_rocket(); }
    else if(choice == 35) { self.classname = "monster_demodog"; monster_demodog(); }
    else if(choice == 36) { self.classname = "monster_ranged_knight"; monster_ranged_knight(); }
    else if(choice == 40) { self.classname = "monster_orb";         monster_orb(); }
    else if(choice == 41) { self.classname = "monster_slime";       monster_slime(); }
    else if(choice == 42) { self.classname = "monster_ghost";       monster_ghost(); }
    else if(choice == 43) { self.classname = "misc_sacrifice";      misc_sacrifice(); }
    else if(choice == 44) { self.classname = "monster_lava_man";    monster_lava_man_mg3(); }
    else if(choice == 45) { self.classname = "monster_super_shambler"; monster_super_shambler(); }
    else if(choice == 60) { self.classname = "monster_oldone_new"; monster_oldone_new(); self.mg3_shub_free = TRUE; }
    else if(choice == 61) { self.classname = "monster_szombie"; monster_szombie(); }
    else if(choice == 62) { self.classname = "monster_shub_eye"; monster_shub_eye(); }
    else if(choice == 63) { self.classname = "monster_shub_seeker"; monster_shub_seeker(); }
    else if(choice == 50) { MG3_Chthon_FromSpawner(activator); }
    else if(choice == 70) { dw_monster_kamikaze(); } // Dwell's (their spawn functions set their classnames)
    else if(choice == 71) { dw_monster_brute(); }
    else if(choice == 72) { dw_monster_excavator(); }
    else if(choice == 73) { dw_monster_d1boss(); }

};

void() func_enemy_dispenser_use =
{
    vector org = self.origin;
    float yaw = self.angles_y; // (its "angle": the monster faces it, as a map's monster does)
    float choice = self.weapon;

    // Not installed: say what it needs instead.
    string mdl = VR_EnemyDispenser_Model(choice);
    if(mdl != NULLSTR && !fileexists(mdl)) // (its model there: the monster's own spawn checks the rest)
    {
        if(activator.classname == "player")
        {
            if(choice >= 40 && substring(mdl, 0, 6) == "owned/")
            {
                centerprint(activator, "Needs Dawn of the Machine (from the Quake re-release)");
            }
            else if(choice >= 30 && choice <= 33)
            {
                centerprint(activator, "Needs the full Quake (not the shareware)");
            }
            else if(choice >= 30)
            {
                centerprint(activator, "Needs Dawn of the Machine (from the Quake re-release)");
            }
            else if(choice >= 14)
            {
                centerprint(activator, "Needs Dissolution of Eternity (a Quake mission pack)");
            }
            else if(choice >= 12)
            {
                centerprint(activator, "Needs Scourge of Armagon (a Quake mission pack)");
            }
            else
            {
                centerprint(activator, "Needs the full Quake (not the shareware)");
            }
        }

        return;
    }

    self = spawn();
    self.spawnflags = cvar_hget(cvarh_vr_test_spawn_flags); // (0; the tests' variants: 2 a statue knight, a multi-grenade ogre)
    if((self.spawnflags & 2) && (choice == 5 || choice == 6))
    {
        self.targetname = "vr_test_statue"; // (a statue wakes when used: woken below, as its map's trigger would)
    }
    self.angles = '0 1 0' * yaw; // (before its spawn function: walkmonster_start's ideal_yaw is taken from it)
    // Where it is before its spawn function too, as a map's entity is: a spawn function that makes something at its
    // own origin (func_weapon_grabbable: AD's soldiers' guns, 312..319) made it at the world's origin, far away.
    setorigin(self, org);
    VR_AD_DispenserBossPrepare(choice); // AD support: a scripted boss named, or its spawn drops it (no trigger)

    VR_EnemyDispenser_Spawn(choice);

    setorigin(self, org);
    if(self.targetname == "vr_test_statue" && self.use)
    {
        self.use(); // (Rogue's statue knight or hell knight: stone come alive)
    }
    VR_AD_DispenserBossWake(); // AD support: the scripted boss woken, as its map's trigger would
}

void() func_enemy_dispenser =
{
    if(self.weapon < 5)
    {
        monster_army_precache();
        monster_ogre_precache();
        monster_zombie_precache();
        monster_shambler_precache();
        monster_wizard_precache();
    }
    else
    {
        // The model now, if installed (no hitch at the first press); the monster's other models and
        // its sounds as the map ends spawning (vr_probe.qc: one made then removed).
        string mdl = VR_EnemyDispenser_Model(self.weapon);
        if(mdl != NULLSTR && fileexists(mdl))
        {
            precache_model(mdl);
        }
    }

    self.movetype = MOVETYPE_NONE;
    self.solid = SOLID_NOT;
    setmodel(self, self.model);

    self.use = func_enemy_dispenser_use;
}
