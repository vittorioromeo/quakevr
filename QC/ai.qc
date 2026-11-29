/*

.enemy
Will be world if not currently angry at anyone.

.movetarget
The next path spot to walk toward.  If .enemy, ignore .movetarget.
When an enemy is killed, the monster will try to return to it's path.

.huntt_ime
Set to time + something when the player is in sight, but movement straight for
him is blocked.  This causes the monster to use wall following code for
movement direction instead of sighting on the player.

.ideal_yaw
A yaw angle of the intended direction, which will be turned towards at up
to 45 deg / state.  If the enemy is in view and hunt_time is not active,
this will be the exact line towards the enemy.

.pausetime
A monster will leave it's stand state and head towards it's .movetarget when
time > .pausetime.

walkmove(angle, speed) primitive is all or nothing
*/


//
// when a monster becomes angry at a player, that monster will be used
// as the sight target the next frame so that monsters near that one
// will wake up even if they wouldn't have noticed the player
//
entity    sight_entity;
float    sight_entity_time;

/*
==============================================================================

MOVETARGET CODE

The angle of the movetarget effects standing and bowing direction, but has no effect on movement, which allways heads to the next target.

targetname
must be present.  The name of this movetarget.

target
the next spot to move to.  If not present, stop here for good.

pausetime
The number of seconds to spend standing or bowing for path_stand or path_bow

==============================================================================
*/


void() movetarget_f =
{
    if(!self.targetname)
        objerror ("monster_movetarget: no targetname");

    self.solid = SOLID_TRIGGER;
    self.touch = t_movetarget;
    setsize(self, '-8 -8 -8', '8 8 8');

}

/*QUAKED path_corner (0.5 0.3 0) (-8 -8 -8) (8 8 8)
Monsters will continue walking towards the next target corner.
"delay" delay to wait before proceeding to next segment;
*/
void() path_corner =
{
    movetarget_f();
}


/*
=============
t_movetarget

Something has bumped into a movetarget.  If it is a monster
moving towards it, change the next destination and continue.
==============
*/
void() t_movetarget =
{
entity    temp;

    if(other.movetarget != self)
        return;

    if(other.enemy)
        return;        // fighting, not following a path

    temp = self;
    self = other;
    other = temp;

    if(self.classname == "monster_ogre")
        sound(self, CHAN_VOICE, "ogre/ogdrag.wav", 1, ATTN_IDLE);// play chainsaw drag sound

//dprint("t_movetarget\n");
//MED
   if(other.target != NULLSTR)
      {
      self.goalentity = self.movetarget = find(world, targetname, other.target);
      self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
      if(!self.movetarget)
         {
         self.pausetime = time + 999999;
         self.th_stand();
         return;
         }
   //MED 01/20/97
      else if(other.delay)
         {
         self.pausetime = time + other.delay;
         self.th_stand();
         }
      }
   else
      {
      self.pausetime = time + 999999;
      self.th_stand();
      return;
      }
}


//MED 01/20/97

/*
=============
t_followtarget

Something has bumped into a followtarget.  If it is a monster
moving towards it, change the next destination and continue.
==============
*/
void() t_followtarget =
{
   entity   temp;
   vector   spot1, spot2;
   entity   targ;
   entity   client;

   if(!(other.flags & FL_MONSTER))
      return;

   if(other.classname == "monster_decoy")
      return;
//   if(other.enemy == world)
//      return;
   if(other.wetsuit_time > time)
      return;
   targ = other.enemy;

// see if any entities are in the way of the shot
   spot1 = other.origin + other.view_ofs;
    spot2 = targ.origin + targ.view_ofs;

   traceline(spot1, spot2, FALSE, other);
   if(trace_fraction == 1)
      return;

    if(other.enemy)
      {
      // make the monster tame
      other.oldenemy = other.enemy;
      other.enemy = world;
      other.think = other.th_walk;
      }

    temp = self;
    self = other;
    other = temp;

    self.goalentity = self.movetarget = find(world, targetname, other.target);
/*
   bprint("target ");
   bprint(other.target);
   bprint(" targetname ");
   bprint(self.goalentity.targetname);
   bprint(" origin ");
   bprint(vtos(self.goalentity.origin));
   bprint("\n");
*/
   self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
   self.wetsuit_time = time + 2;
    if(!self.movetarget)
      {
      if(self.oldenemy != world)
         {
         self.enemy = self.oldenemy;
         FoundTarget();
         return;
         }
      else
         {
         client = checkclient();
         if(!client)
            {
            self.enemy = client;
            FoundTarget();
            return;
            }
         self.pausetime = time + 999999;
         self.th_stand();
         }
      }
};

void() followtarget_f =
{
//   if(!self.targetname)
//      objerror ("monster_followtarget: no targetname");

    self.solid = SOLID_TRIGGER;
   self.touch = t_followtarget;
   setmodel(self, self.model);  // set size and link into world
    self.movetype = MOVETYPE_NONE;
    self.modelindex = 0;
    self.model = "";
//   setsize(self, '-8 -8 -8', '8 8 8');

};

/*QUAKED path_follow (0.5 0.3 0) ?
Monsters will stop what they are doing and follow to the path
*/

void() path_follow =
{
   followtarget_f();
};

/*QUAKED path_follow2 (0.5 0.3 0) (-8 -8 -8) (8 8 8)
Monsters will stop what they are doing and follow to the path
*/

void() path_follow2 =
{
   self.solid = SOLID_TRIGGER;
   self.touch = t_followtarget;
    setsize(self, '-8 -8 -8', '8 8 8');
};


//============================================================================

/*
=============
range

returns the range catagorization of an entity reletive to self
0    melee range, will become hostile even if back is turned
1    visibility and infront, or visibility and show hostile
2    infront and show hostile
3    only triggered by damage
=============
*/
float(entity targ) range =
{
    vector spot1, spot2;
    float  r;
    float  scale; // HONEY.

    spot1 = self.origin + self.view_ofs;
    spot2 = VR_AI_Origin(targ) + targ.view_ofs;

    r = vlen(spot1 - spot2);

    // HONEY.
    if(self.rangescale) { scale = self.rangescale; }
    else                { scale = 1; }

    if(r < 120 && !(self.vr_ai_target == targ && self.vr_ai_gate > 0))
        return RANGE_MELEE;

    if(r < 500)
        return RANGE_NEAR;

    if(r < 1000 * scale)
        return RANGE_MID;

    return RANGE_FAR;
}

/*
=============
visible

returns 1 if the entity is visible to self, even if not infront ()
=============
*/
// QVR: where a monster looks for `e` (visible's spot2): a VR player crouched (his crouched box: the engine's
// QVR_VRBITS0_CROUCHED) at his real eyes (vr_crouch_sight), never above a standing player's; the rest at their view_ofs.
// Behind cover lower than he stands, he is out of sight (Arcane Dimensions' height-aware sight; its monsters' too:
// vr_ad_player.qc VR_AD_ViewOfs).
vector(entity e) VR_SightOfs =
{
    if(e.headpos == '0 0 0' || !VRHasBit(e.vrbits0, QVR_VRBITS0_CROUCHED) || e.classname != "player" ||
       !cvar_hget(cvarh_vr_crouch_sight))
    {
        return e.view_ofs;
    }
    vector o = e.view_ofs;
    o_z = min(o_z, e.headpos_z - e.origin_z);
    return o;
};

float (entity client) visible =
{
    vector spot1, spot2;
    float res;

    spot1 = self.origin + self.view_ofs;
    spot2 = client.origin + VR_SightOfs(client); // QVR: a crouched player's real eyes (vr_crouch_sight)

    // The gate route is a monster's own, for its enemy (or, with none, the player FindTarget looks for): other callers'
    // visible() (projectiles, items, a gremlin's victim scan, a second target) leave it as it is.
    float track = (self.flags & FL_MONSTER) && (client == self.enemy || self.enemy == world);
    if(track)
    {
        self.vr_ai_target = client;
        self.vr_ai_gate = 0;
    }
    if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_SF_AI_BBOX_CHECK))) { res = bbox_visible(self, spot2); }
    else                                   { res = point_visible(spot1, spot2); }
    if(res && VR_Crate_HidesFrom(self, client, spot1)) { res = FALSE; }
    else if(!res && track && VR_Lean_Sight(client, spot1)) { res = TRUE; } // QVR: his body's points (leaning: vr_leanaim.qc)
    // Through a gate: not across a water surface either (point_visible's rule: one end in a liquid, the other not).
    // Ranged monsters through every gate; under the stealth rules every monster through paired ones (vr_stealth_gates:
    // a melee one walks through to him, VR_Stealth_ChaseGate).
    float ranged = !res && track && VR_AI_PortalEligible();
    if(!res && track && (ranged || VR_Stealth_GateSight()) && client.classname == "player" &&
       (pointcontents(spot1) <= CONTENT_WATER) == (pointcontents(spot2) <= CONTENT_WATER))
    {
        self.vr_ai_gate = portal_ai_sight(self, client, spot1, spot2, 0);
        if(!ranged && !(portal_ai_gateinfo(self.vr_ai_gate, 1) & 2)) { self.vr_ai_gate = 0; }
        res = self.vr_ai_gate > 0;
    }
    return res;
}


/*
=============
infront

returns 1 if the entity is in front (in sight) of self
=============
*/
float(entity targ) infront =
{
    vector vec;
    float  dot;

    makevectors(self.angles);
    vec = normalize(VR_AI_Origin(targ) - self.origin);
    dot = vec * v_forward;

    if(dot > 0.3)
    {
        return TRUE;
    }
    // QVR: Dawn of the Machine's orb has a second eye at its back (upstream ai.qc: the same cone behind it).
    if(self.classname == "monster_orb" && -dot > 0.3)
    {
        return TRUE;
    }

    return FALSE;
};


//============================================================================


//MED 10/18/96 added charmed stuff
//============================================================================
void() UpdateCharmerGoal =
   {
   entity targ;
   vector d;

   d = normalize(self.origin-self.charmer.origin);

   if(self.huntingcharmer == 1)
      {
      targ = spawn();
      self.trigger_field = targ;
      setorigin(targ,self.charmer.origin);
      self.huntingcharmer = 2;
      self.goalentity = targ;
      }
   if(self.huntingcharmer == 2)
      {
      targ = self.trigger_field;
      traceline(self.origin,self.charmer.origin,TRUE,self);
      if(trace_fraction == 1.0)
         {
//         dprint("can see ");
//         dprint(vtos(self.charmer.origin));
//         dprint("\n");
         setorigin(targ,self.charmer.origin);
         }
      }
   else
      {
      targ = self.trigger_field;
      setorigin(targ,self.charmer.origin + (d*300));
      }
   };

//============================================================================
void() HuntCharmer =
{
   self.huntingcharmer = 1;
   UpdateCharmerGoal();
//   self.goalentity = self.charmer;
   self.think = self.th_walk;
   self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
   self.nextthink = time + 0.1;
};

//============================================================================
void() FleeCharmer =
{
   self.huntingcharmer = 1;
   UpdateCharmerGoal();
   self.huntingcharmer = 3;
//   self.goalentity = self.charmer;
   self.think = self.th_walk;
//   self.ideal_yaw = vectoyaw(self.originself.goalentity.origin - self.origin);
   self.nextthink = time + 0.1;
};

//============================================================================
void() StopHuntingCharmer =
{
   self.goalentity = world;
   if(self.huntingcharmer>1)
      remove(self.trigger_field);
   self.huntingcharmer = 0;
   self.think = self.th_stand;
   self.nextthink = time + 0.1;
};

//============================================================================

void() HuntTarget =
{
    self.goalentity = self.enemy;

    // HONEY
    // cg: tarbabies can now spawn really angry and start jumping around
    // without even having a clear view of player
    if(self.classname == "monster_tarbaby" && (!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_LIVID)))
    {
        self.think = self.th_missile;
    }
    else
    {
        self.think = self.th_run;
    }

    self.ideal_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
    self.nextthink = time + 0.1;
    SUB_AttackFinished (1);    // wait a while before first attack
    if(self.vr_ag)
    {
        VR_AGAI_React(); // VR: an armed humanoid's reaction time (vr_agrunt_ai_reaction: 1 s at Normal, as above)
    }
};

void() SightSound =
{
    float rsnd;

    // HONEY
    if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_SF_SILENT_WAKEUP)))
    {
        return;
    }

    if(self.classname == "monster_ogre")
        sound(self, CHAN_VOICE, MG3_RocketOgre_Sound(MG3_RO_SIGHT, "ogre/ogwake.wav"), 1, ATTN_NORM); // (QVR: MG3's rocket ogre's)
    else if(self.classname == "monster_knight")
    {
        // ROGUE
        if(self.skin == 0)
            sound(self, CHAN_VOICE, "knight/ksight.wav", 1, ATTN_NORM);
    }
    else if(self.classname == "monster_shambler")
        sound(self, CHAN_VOICE, "shambler/ssight.wav", 1, ATTN_NORM);
    else if(self.classname == "monster_demon1")
        sound(self, CHAN_VOICE, "demon/sight2.wav", 1, ATTN_NORM);
    else if(self.classname == "monster_wizard")
        sound(self, CHAN_VOICE, "wizard/wsight.wav", 1, ATTN_NORM);
    else if(self.classname == "monster_zombie")
        sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_NORM);
    else if(self.classname == "monster_dog")
        sound(self, CHAN_VOICE, "dog/dsight.wav", 1, ATTN_NORM);
    else if(self.classname == "monster_hell_knight")
    {
        // ROGUE
        if(self.skin == 0)
            sound(self, CHAN_VOICE, "hknight/sight1.wav", 1, ATTN_NORM);
    }
    else if(self.classname == "monster_ranged_knight") // QVR: Dawn of the Machine's (vr_mg3_rknight.qc)
        sound(self, CHAN_VOICE, MG3_RKnight_SightSound(), 1, ATTN_NORM);
    else if(self.classname == "monster_tarbaby")
        sound(self, CHAN_VOICE, "blob/sight1.wav", 1, ATTN_NORM);
    else if(self.classname == "monster_vomit")
    {
        // Unused.
        // sound(self, CHAN_VOICE, "vomitus/v_sight1.wav", 1, ATTN_NORM);
    }
    else if(self.classname == "monster_eel")
    {
        sound(self, CHAN_VOICE, "eel/eelc5.wav", 1, ATTN_NORM);
    }
    else if(self.classname == "monster_wrath")
    {
        sound(self, CHAN_VOICE, "wrath/wsee.wav", 1, ATTN_NORM);
    }
    else if(self.classname == "monster_enforcer")
    {
        rsnd = rint(random() * 3);
        if(rsnd == 1)
            sound(self, CHAN_VOICE, "enforcer/sight1.wav", 1, ATTN_NORM);
        else if(rsnd == 2)
            sound(self, CHAN_VOICE, "enforcer/sight2.wav", 1, ATTN_NORM);
        else if(rsnd == 0)
            sound(self, CHAN_VOICE, "enforcer/sight3.wav", 1, ATTN_NORM);
        else
            sound(self, CHAN_VOICE, "enforcer/sight4.wav", 1, ATTN_NORM);
    }
    else if(self.classname == "monster_army")
        sound(self, CHAN_VOICE, "soldier/sight1.wav", 1, ATTN_NORM);
    else if(self.classname == "monster_shalrath")
        sound(self, CHAN_VOICE, "shalrath/sight.wav", 1, ATTN_NORM);
//MED
   else if(self.classname == "monster_gremlin")
      {
      if(self.stoleweapon == 0)
         sound(self, CHAN_VOICE, "grem/sight1.wav", 1, ATTN_NORM);
      }
//MED
    else if(self.classname == "monster_scourge")
        sound(self, CHAN_VOICE, "scourge/sight.wav", 1, ATTN_NORM);
//MED
    else if(self.classname == "monster_armagon")
        sound(self, CHAN_VOICE, "armagon/sight.wav", 1, 0.1);
    else if(self.classname == "monster_dragon")
    {
        sound(self, CHAN_VOICE, "dragon/see.wav", 1, ATTN_NORM);
    }
    else if(self.classname == "monster_orb") // QVR: Dawn of the Machine's (vr_mg3_orb.qc)
        sound(self, CHAN_VOICE, "boss2/sight.wav", 1, ATTN_NORM);
};

void() FoundTarget =
{
//MED
    if(self.enemy.classname == "player")
      {
      if(self.charmed)
         {
         if((self.charmer == self.enemy) || (self.charmer == self.enemy.charmer))
            {
            self.enemy = world;
            return;
            }
         }
      // let other monsters see this monster for a while
        sight_entity = self;
        sight_entity_time = time;
      }
   else if(self.charmed)
      {
      if((self.charmer == self.enemy.charmer))
         {
         self.enemy = world;
         return;
         }
      }

    if(self.aggro_target != string_null)
        MG3_AggroWake(); // QVR: Dawn of the Machine's aggro groups (vr_mg3_triggers.qc)

    VR_Stealth_Hostile(); // QVR: Alert no more; the monsters near it told (vr_stealth.qc)

    self.show_hostile = time + 1;        // wake up other monsters

    SightSound();
    HuntTarget();
};

/*
===========
FindTarget

Self is currently not attacking anything, so try to find a target

Returns TRUE if an enemy was sighted

When a player fires a missile, the point of impact becomes a fakeplayer so
that monsters that see the impact will respond as if they had seen the
player.

To avoid spending too much time, only a single client (or fakeclient) is
checked each frame.  This means multi player games will have slightly
slower noticing monsters.
============
*/
float() FindTarget =
{
    entity client;
    float  r;

    if(self.vr_oblivious)
    {
        return FALSE; // QVR: oblivious until hurt (vr_oblivious: vrtrailer's grunt): it notices no one
    }

    VR_Stealth_Tick(); // QVR: the stealth AI's meter drains, beams, torches and bodies seen (vr_stealth.qc)

// if the first spawnflag bit is set, the monster will only wake up on
// really seeing the player, not another monster getting angry

// spawnflags & 3 is a big hack, because zombie crucified used the first
// spawn flag prior to the ambush flag, and I forgot about it, so the second
// spawn flag works as well

//MED 10/17/96 added charmed stuff
   if(self.charmed)
      {
      self.effects = self.effects | EF_DIMLIGHT;
      if(self.huntingcharmer > 0)
         {
         UpdateCharmerGoal();
//         self.goalentity = self.charmer;
         r = vlen(self.origin - self.goalentity.origin);
         if(r < MIN_CHARMER_DISTANCE)
            {
//            dprint("stopping\n");
            if((self.huntingcharmer == 3) && (r > TOOCLOSE_CHARMER_DISTANCE))
               return FALSE;
//            self.huntingcharmer = 0;
            StopHuntingCharmer();
            return TRUE;
            }
         }
      else if(vlen(self.origin - self.charmer.origin) > MAX_CHARMER_DISTANCE)
         {
//         self.huntingcharmer = 1;
//         dprint("hunting\n");
         HuntCharmer();
         return FALSE;
         }
      else if(vlen(self.origin - self.charmer.origin) < TOOCLOSE_CHARMER_DISTANCE)
         {
//         self.huntingcharmer = 1;
//         dprint("fleeing\n");
         FleeCharmer();
         return FALSE;
         }
      }
   if(sight_entity_time >= time - 0.1 && !(self.spawnflags & 3) && !(self.charmed))
      {
        client = sight_entity;
        if(client.enemy == self.enemy)
            return TRUE;
      }
//MED 10/17/96 added charmed clause
   else if(self.charmed)
      {
      entity head;
      entity selected;
      float dist;

      selected = world;
      dist = CHARMED_RADIUS;
      head = findradius(self.origin, CHARMED_RADIUS);
      while(head)
         {
         if(!(head.flags & FL_NOTARGET) && (head.flags & FL_MONSTER))
            {
            if(visible(head) && (visible_distance < dist) && (head.health>0))
               {
               if((head !=self) && (head != self.charmer) && (head.charmer != self.charmer))
                  {
                  selected = head;
                  dist = visible_distance;
                  }
               }
            }
         head = head.chain;
         }
      if(selected == world)
         return FALSE;

      client = selected;
      }
   else
    {
        client = checkclient();
        if(!client && (VR_AI_PortalEligible() || VR_Stealth_GateSight())) { client = portal_ai_client(self); }
      if(!client)
            return FALSE;    // current check entity isn't in PVS
    }

    if(client == self.enemy)
        return FALSE;

   //MED 10/17/96 added charmed stuff
   if(!self.charmed)
      {
      if(client.flags & FL_NOTARGET)
         return FALSE;
      }

   if(client.items & IT_INVISIBILITY) // (VR_ItemUtil_EntHasItem, directly: every sight check)
      return FALSE;

    // QVR: the stealth AI: a player is seen by the suspicion meter (light, distance, facing, movement, crouching), not
    // at once (vr_stealth.qc; another monster's sighting, the relay above, stays Quake's).
    if(client.classname == "player" && !self.charmed && VR_Stealth_MeterOn())
    {
        return VR_Stealth_See(client);
    }

    if(!visible(client)) { return FALSE; }
    r = range (client);
    if(r == RANGE_FAR && /* HONEY */ !VR_IsHoneyMarksman(self)) // can see really far
        return FALSE;


   //MED 10/17/96 added charmed stuff
   if(!self.charmed)
      {
      if(r == RANGE_NEAR)
         {
         if(client.show_hostile < time && !infront (client))
            return FALSE;
         }
      else if(r == RANGE_MID)
         {
         if(/* client.show_hostile < time || */ !infront (client))
            return FALSE;
         }
      }

//
// got one
//
    self.enemy = client;

//MED 10/17/96 added charmed stuff
   if((!self.charmed) && (!self.enemy.charmed))
      {
      if(self.enemy.classname != "player")
         {
         self.enemy = self.enemy.enemy;
         if(self.enemy.classname != "player")
            {
            self.enemy = world;
            return FALSE;
            }
         }
      }

    // PGM hack
    if(self.classname != "dragon")
    {
        FoundTarget();
    }

    return TRUE;
};


//=============================================================================

void(float dist) ai_forward =
{
    walkmove(self.angles_y, dist);
};

void(float dist) ai_back =
{
    walkmove((self.angles_y+180), dist);
};


/*
=============
ai_pain

stagger back a bit
=============
*/
void(float dist) ai_pain =
{
    ai_back (dist);
/*
    float    away;

    away = anglemod (vectoyaw (self.origin - self.enemy.origin)
    + 180*(random()- 0.5));

    walkmove(away, dist);
*/
};

/*
=============
ai_painforward

stagger back a bit
=============
*/
void(float dist) ai_painforward =
{
    walkmove(self.ideal_yaw, dist);
};

/*
=============
ai_walk

The monster is walking it's beat
=============
*/
// VR: grunts and enforcers shove you away when you stand too close (vr_enemyshove.qc): checked in the stand, walk and
// run thinks; TRUE when the shove started.
float() VR_EnemyShove_Check;
float vr_eshove_holdfire; // set by VR_EnemyShove_Check: a vore in reach waits for its shove instead of firing

// VR: living hit reactions (vr_hitreact.qc): a monster struck a moment ago steps shorter (a leg hit: with a hitch to
// that side, taken here); its decisions untouched.
float(float dist) VR_HitReact_Dist;

void(float dist) ai_walk =
{
    dist = VR_HitReact_Dist(dist);
    movedist = dist;

    if(VR_EnemyShove_Check())
        return;

//MED 01/20/97
    // check for noticing a player
   if(FindTarget ())
      return;

    if(self.vr_ag && VR_AG_Idle()) // QVR: an unarmed armed grunt off to a weapon lying near, first (vr_armedgrunt.qc)
        return;

    if(VR_Shaft_Leave(dist)) // QVR: out of a raised lift's shaft it has no reason to be in (vr_ai_props.qc)
        return;
    if(self.vr_shaft_walked) // QVR: put to its walk to leave a shaft from its stand: out, back to its stand
    {
        self.vr_shaft_walked = 0;
        if(self.stl_state != STL_ALERT)
        {
            self.th_stand();
            return;
        }
    }

    if(VR_Stealth_Walk(dist)) // QVR: Alert: walking to what it noticed, or back to its post (vr_stealth.qc)
        return;

//MED 11/02/96
   if(self.huntingcharmer)
      {
//      movetogoal (dist*2);
      movetogoal (dist);
      self.nextthink = time + ((self.nextthink - time)/2);
      }
   else
      VR_AI_MoveToGoal (dist); // QVR: round the props in its way (vr_ai_props.qc)
};


/*
=============
ai_stand

The monster is staying in one place for a while, with slight angle turns
=============
*/
void() ai_stand =
{
    if(VR_EnemyShove_Check())
        return;

   if(FindTarget ())
      return;

    if(VR_Shaft_Stand()) // QVR: standing in a raised lift's shaft for no reason: to its walk, out (vr_ai_props.qc)
        return;

    if(self.vr_ag && VR_AG_Idle()) // QVR: an unarmed armed grunt off to a weapon lying near, first (vr_armedgrunt.qc)
        return;

    if(VR_Stealth_Stand()) // QVR: Alert: turning to look, searching (vr_stealth.qc)
        return;

    if(time > self.pausetime)
    {
        self.th_walk();
        return;
    }

// change angle slightly

};

/*
=============
ai_turn

don't move, but turn towards ideal_yaw
=============
*/
void() ai_turn =
{
    if(FindTarget ())
        return;

    ChangeYaw();
};

//MED 11/10/96 added ai_turn_in_place
/*
=============
ai_turn_in_place

don't move, but turn towards ideal_yaw
=============
*/
void() ai_turn_in_place =
   {
   float delta;

   self.nextthink = time + 0.1;
   enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
   delta = fabs(self.angles_y - enemy_yaw);
   if(delta > MIN_ANGLE_DELTA)
      {
      self.ideal_yaw = enemy_yaw;
      ChangeYaw();
      }
   else
      {
      self.think = self.th_run;
      }
   };

//=============================================================================

/*
=============
ChooseTurn
=============
*/
void(vector dest3) ChooseTurn =
{
    vector    dir, newdir;

    dir = self.origin - dest3;

    newdir_x = trace_plane_normal_y;
    newdir_y = 0 - trace_plane_normal_x;
    newdir_z = 0;

    if(dir * newdir > 0)
    {
        dir_x = 0 - trace_plane_normal_y;
        dir_y = trace_plane_normal_x;
    }
    else
    {
        dir_x = trace_plane_normal_y;
        dir_y = 0 - trace_plane_normal_x;
    }

    dir_z = 0;
    self.ideal_yaw = vectoyaw(dir);
};

/*
============
FacingIdeal

============
*/
float() FacingIdeal =
{
    float    delta;

    delta = anglemod(self.angles_y - self.ideal_yaw);
    if(delta > 45 && delta < 315)
        return FALSE;
    return TRUE;
};


//=============================================================================

float()    WizardCheckAttack;
float()    DogCheckAttack;
//MED
float()  GremlinCheckAttack;
float()  ScourgeCheckAttack;
float()  OrbCheckAttack;
float()  ArmagonCheckAttack;

float() CheckAnyAttack =
{
    if(!enemy_vis)
        return FALSE;

    if(self.vr_th_checkattack)
        return self.vr_th_checkattack(); // its own (Dwell's monsters: dw_common.qc)

    if(self.vr_ag)
        return VR_AG_CheckAttack(); // VR: an armed monster (vr_armedgrunt.qc, vr_armedmon.qc): by its weapon

    if(self.classname == "monster_army")
        return SoldierCheckAttack();

    if(self.classname == "monster_ogre")
        return OgreCheckAttack();

    if(self.classname == "monster_ogre_marksman") {
        if(!VR_IsHoneyMarksman(self)) return OgreCheckAttack(); // (Dimension of the Machine's and id's)
        return OgreMarksmanCheckAttack();
    }

    if(self.classname == "monster_shambler")
        return ShamCheckAttack();

    if(self.classname == "monster_demon1")
        return DemonCheckAttack();

    if(self.classname == "monster_dog")
        return DogCheckAttack();

    if(self.classname == "monster_wizard")
        return WizardCheckAttack();

    if(self.classname == "monster_gremlin")
        return GremlinCheckAttack();

    if(self.classname == "monster_scourge")
        return ScourgeCheckAttack();

    if(self.classname == "monster_armagon")
        return ArmagonCheckAttack();

    if(self.classname == "monster_orb") // QVR: Dawn of the Machine's (vr_mg3_orb.qc)
        return OrbCheckAttack();

    return CheckAttack();
};


/*
=============
ai_run_melee

Turn and close until within an angle to launch a melee attack
=============
*/
void() ai_run_melee =
{
    self.ideal_yaw = enemy_yaw;
    ChangeYaw();

    if(FacingIdeal())
    {
        self.vr_melee_begun = time; // VR: one attack's blows, one parry (combat.qc VR_Parry)
        vr_melee_begun_last = time;
        if(self.classname == "monster_knight" && !self.vr_ag) // (an armed one: its layer's melee, vr_agknight)
            knight_attack(); // QVR: as CheckAttack's (it turned first here: melee arc)
        else
            self.th_melee();
        self.attack_state = AS_STRAIGHT;
    }
};


/*
=============
ai_run_missile

Turn in place until within an angle to launch a missile attack
=============
*/
void() ai_run_missile =
{
    self.ideal_yaw = enemy_yaw;
    ChangeYaw();
    if(FacingIdeal())
    {
        self.th_missile();
        self.attack_state = AS_STRAIGHT;
    }
};


/*
=============
ai_run_slide

Strafe sideways, but stay at aproximately the same range
=============
*/
void() ai_run_slide =
{
    float    ofs;

    self.ideal_yaw = enemy_yaw;
    ChangeYaw();
    if(self.lefty)
        ofs = 90;
    else
        ofs = -90;

    // QVR: an armed humanoid's strafe by its strafe speed (vr_agrunt_speed_strafe: vr_armedgrunt_ai.qc VR_AG_StepDir)
    float sideStep = self.vr_ag ? movedist * VR_AG_StepDir(self.ideal_yaw + ofs) : movedist;
    if(walkmove(self.ideal_yaw + ofs, sideStep))
        return;

    // QVR: Dawn of the Machine's orb gives up a blocked strafe: the other way next time, straight at you now (upstream).
    if(self.classname == "monster_orb")
    {
        self.lefty = 1 - self.lefty;
        self.attack_state = AS_STRAIGHT;
        self.think = self.th_run;
        return;
    }

    self.lefty = 1 - self.lefty;

    walkmove(self.ideal_yaw - ofs, sideStep);
};

//MED
/*
=============
ai_run_dodge

Strafe sideways, but continue moving towards the enemy
Used by the Scourge.
=============
*/
void() ai_run_dodge =
{
    float    ofs;
    float newyaw;

   self.nextthink = time + 0.1;
   if(self.lefty)
      ofs = 40;
    else
      ofs = -40;

   if(time > self.ltime)
      {
      self.lefty = 1 - self.lefty;
      self.ltime = time + 0.8;
      }

   newyaw = enemy_yaw + ofs;
   self.ideal_yaw = enemy_yaw;
   if(walkmove(newyaw, movedist))
      {
      ChangeYaw();
      return;
      }

   self.lefty = 1 - self.lefty;
   self.ltime = time + 0.8;
   newyaw = enemy_yaw - ofs;
   self.ideal_yaw = enemy_yaw;
   walkmove(newyaw, movedist);
   ChangeYaw();
};

/*
=============
ai_run

The monster has an enemy it is trying to kill
=============
*/
float RUN_STRAIGHT;
void(entity m) VR_Parry_Hold;
void(entity m) VR_Parry_Unsway;

void(float dist) ai_run =
{
    // Damage during a parry stagger may start a normal pain animation; its return to AI must not shorten it.
    if(self.vr_parry_stagger_until > time)
    {
        VR_Parry_Hold(self);
        return;
    }
    float    axis;

    VR_Parry_Unsway(self); // (its stagger cut short: a knockdown, a grab)
    dist = VR_HitReact_Dist(dist); // VR: struck a moment ago: shorter steps (vr_hitreact.qc)
    movedist = dist;
    self.vr_melee_begun = 0; // VR: running again, its melee attack (if any) is over (combat.qc VR_Parry)
// see if the enemy is dead (QVR: or removed outright: a freed edict keeps its health and lies at the map's origin, and
// a grunt hurt by a removed one's shot still in flight walked there for good: VR_AG_Freed; archive/ROUND25.md "agrunt4874")
   if(self.enemy.health <= 0 || VR_AG_Freed(self.enemy) || (self.charmed && (self.charmer == self.enemy)))
    {
        self.enemy = world;
//MED 10/30/96 added charmed stuff
      if(self.charmed)
         {
         HuntCharmer();
         return;
         }
    // FIXME: look all around for other targets
        if(self.oldenemy.health > 0 && !VR_AG_Freed(self.oldenemy))
        {
            self.enemy = self.oldenemy;
            HuntTarget();
        }
        else
        {
            if(self.movetarget)
                self.th_walk();
            else
                self.th_stand();
            return;
        }
    }

    self.show_hostile = time + 1;        // wake up other monsters

    // VR: too close, it shoves you (before deciding to fire).
    if(VR_EnemyShove_Check())
        return;
    if(vr_eshove_holdfire)
    {
        // (a vore up close, its shove due once the delay passes: it squares up to you rather than throwing a ball)
        self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
        ChangeYaw();
        return;
    }

// check knowledge of enemy
    float selectedGate = self.vr_ai_gate;
    enemy_vis = visible(self.enemy);
    if(selectedGate > 0 && !enemy_vis && self.attack_state == AS_MISSILE)
        self.attack_state = AS_STRAIGHT; // A pending remote attack lost its route before the animation began.
    if(enemy_vis)
        self.search_time = time + 5;
    if(VR_Stealth_Lose(enemy_vis)) // QVR: lost him a while: Alert, to where it saw him last (vr_stealth.qc)
        return;

// look for other coop players
//MED 10/17/96 added charmed stuff
   if(coop && self.search_time < time && !self.charmed)
    {
        if(FindTarget ())
            return;
    }
    enemy_infront = infront(self.enemy);
    enemy_range = range(self.enemy);
    enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);

    // QVR: a melee monster seeing him only through a paired teleporter (the stealth rules) runs to it and through
    if(self.vr_ai_gate > 0 && enemy_vis && !VR_AI_PortalEligible())
    {
        VR_Stealth_ChaseGate(dist);
        return;
    }

//MED
   if(self.th_turn)
      {
      float angledelta;

      angledelta = fabs(self.angles_y - enemy_yaw);
      if(angledelta > MIN_ANGLE_DELTA)
         {
         self.th_turn();
         return;
         }
      }

    if(self.attack_state == AS_MISSILE)
    {
//dprint("ai_run_missile\n");
        ai_run_missile();
        return;
    }
    if(self.attack_state == AS_MELEE)
    {
//dprint("ai_run_melee\n");
        ai_run_melee();
        return;
    }

    if(CheckAnyAttack ())
      {
      return;              // beginning an attack
      }

    if(self.vr_ai_gate > 0 && enemy_vis)
    {
        // QVR: between shots, the navmesh's path to him: through the gate (a teleporter link, vr_nav_teleports) or the
        // long way round (it stood facing him at the gate's edge for good; NAVMESH.md 17). No path: it holds its room.
        if(VR_NAV_Step(dist))
            return;
        self.ideal_yaw = enemy_yaw;
        ChangeYaw();
        return;
    }

    // VR: an armed humanoid with a gun keeps its weapon's fighting distance (vr_armedgrunt.qc, vr_agrunt_range).
    if(self.vr_ag && VR_AG_RangeMove(dist))
        return;
    if(self.vr_ag)
    {
        // VR: its speed sliders (vr_agrunt_speed; a strafe's own below: vr_armedgrunt_ai.qc VR_AG_Walk)
        dist = dist * VR_AG_Speed();
        movedist = dist;
    }

    VR_Ogre_FriendStepOver(); // QVR: an ogre's sidestep for a clear shot over (vr_ogre_friends.qc)
    if(self.attack_state == AS_SLIDING)
    {
        ai_run_slide();
        return;
    }

   if(self.attack_state == AS_DODGING)
    {
        ai_run_dodge();
        return;
    }

//MED 11/11/96
   if(RUN_STRAIGHT && time > self.endtime)
      {
      RUN_STRAIGHT = 0;
      axis = walkmove(self.angles_y, movedist);
      if(!axis)
         {
         self.endtime = time + 3;
         VR_AI_MoveToGoal (dist); // QVR: movetogoal, round the props in its way (vr_ai_props.qc)
         }
//      else
//         ChangeYaw();
      }
   else
      {
      // head straight in
      VR_AI_MoveToGoal (dist); // QVR: movetogoal, round the props in its way (vr_ai_props.qc)
      }
};
