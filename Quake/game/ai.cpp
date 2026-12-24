// ai.cpp -- the game code of QuakeC's ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/vr_stealth.h"
#include "gview/ai.h"
#include "../vr/tunables/vr_tunables_stealth.hpp"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int goalentity = 88;
constexpr int effects = 32;
constexpr int search_time = 472;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int movetarget_f = 612;
constexpr int path_corner = 613;
constexpr int t_movetarget = 614;
constexpr int t_followtarget = 615;
constexpr int followtarget_f = 616;
constexpr int path_follow = 617;
constexpr int path_follow2 = 618;
constexpr int range = 619;
constexpr int VR_SightOfs = 620;
constexpr int visible = 621;
constexpr int infront = 622;
constexpr int UpdateCharmerGoal = 623;
constexpr int HuntCharmer = 624;
constexpr int FleeCharmer = 625;
constexpr int StopHuntingCharmer = 626;
constexpr int HuntTarget = 627;
constexpr int SightSound = 628;
constexpr int FoundTarget = 629;
constexpr int FindTarget = 630;
constexpr int ai_forward = 631;
constexpr int ai_back = 632;
constexpr int ai_pain = 633;
constexpr int ai_painforward = 634;
constexpr int ai_walk = 635;
constexpr int ai_stand = 636;
constexpr int ai_turn = 637;
constexpr int ai_turn_in_place = 638;
constexpr int FacingIdeal = 640;
constexpr int CheckAnyAttack = 641;
constexpr int ai_run_melee = 642;
constexpr int ai_run_missile = 643;
constexpr int ai_run_slide = 644;
constexpr int ai_run_dodge = 645;
constexpr int ai_run = 646;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm armagon_sight_wav {53659}; // "armagon/sight.wav"
constexpr game::StrImm blob_sight1_wav {53641}; // "blob/sight1.wav"
constexpr game::StrImm boss2_sight_wav {53662}; // "boss2/sight.wav"
constexpr game::StrImm demon_sight2_wav {53632}; // "demon/sight2.wav"
constexpr game::StrImm dog_dsight_wav {53637}; // "dog/dsight.wav"
constexpr game::StrImm dragon {53663}; // "dragon"
constexpr game::StrImm dragon_see_wav {53661}; // "dragon/see.wav"
constexpr game::StrImm eel_eelc5_wav {53643}; // "eel/eelc5.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm grem_sight1_wav {53655}; // "grem/sight1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm monster_armagon {53658}; // "monster_armagon"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_decoy {53626}; // "monster_decoy"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_eel {53522}; // "monster_eel"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_movetarget_no_targetname {53617}; // "monster_movetarget: no targetname"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm monster_orb {53627}; // "monster_orb"
constexpr game::StrImm monster_ranged_knight {53640}; // "monster_ranged_knight"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm monster_vomit {53642}; // "monster_vomit"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_wrath {53644}; // "monster_wrath"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm scourge_sight_wav {53657}; // "scourge/sight.wav"
constexpr game::StrImm shalrath_sight_wav {53654}; // "shalrath/sight.wav"
constexpr game::StrImm shambler_ssight_wav {53631}; // "shambler/ssight.wav"
constexpr game::StrImm soldier_sight1_wav {53652}; // "soldier/sight1.wav"
constexpr game::StrImm wizard_wsight_wav {53634}; // "wizard/wsight.wav"
constexpr game::StrImm wrath_wsee_wav {53645}; // "wrath/wsee.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ai.qc:57
void movetarget_f (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::movetarget_f);
	// if(!self.targetname)
	if (QCPP_SNOT (self->targetname))
	{
		// objerror ("monster_movetarget: no targetname");
		bi::objerror (qstr::monster_movetarget_no_targetname);
	}
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.touch = t_movetarget;
	self.set (&qfields::touch, G->t_movetarget);
	// setsize(self, '-8 -8 -8', '8 8 8');
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// }
}

/*QUAKED path_corner (0.5 0.3 0) (-8 -8 -8) (8 8 8)
Monsters will continue walking towards the next target corner.
"delay" delay to wait before proceeding to next segment;
*/
// ai.qc:72
void path_corner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::path_corner);
	// movetarget_f();
	qc::movetarget_f (self);
	// }
}

// ai.qc:86
void t_movetarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::t_movetarget);
	int t0;
	// if(other.movetarget != self)
	if (E (G->other)->movetarget != G->self)
	{
		// return;
		return;
	}
	// if(other.enemy)
	if (E (G->other)->enemy)
	{
		// return;        // fighting, not following a path
		return;
	}
	// temp = self;
	t0 = G->self.ofs ();
	// self = other;
	G->self = G->other;
	// other = temp;
	G->other = Ent (t0);
	// if(self.classname == "monster_ogre")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_ogre))
	{
		// sound(self, CHAN_VOICE, "ogre/ogdrag.wav", 1, ATTN_IDLE);// play chainsaw drag sound
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// if(other.target != NULLSTR)
	if (QI (QCPP_SNE (E (G->other)->target, I (616))))
	{
		// self.goalentity = self.movetarget = find(world, targetname, other.target);
		game::self ().set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (G->other)->target));
		game::self ().set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
		// if(!self.movetarget)
		if (!E (G->self)->movetarget)
		{
			// self.pausetime = time + 999999;
			game::self ().set (&qfields::pausetime, G->time + 999999.0f);
			// self.th_stand();
			QCALLD (E (G->self)->th_stand);
			// return;
			return;
		}
		// else if(other.delay)
		if (!(E (G->other)->delay != 0.0f))
		{
			return;
		}
		// self.pausetime = time + other.delay;
		game::self ().set (&qfields::pausetime, G->time + E (G->other)->delay);
		// self.th_stand();
		QCALLD (E (G->self)->th_stand);
		// }
		return;
	}
	// self.pausetime = time + 999999;
	game::self ().set (&qfields::pausetime, G->time + 999999.0f);
	// self.th_stand();
	QCALLD (E (G->self)->th_stand);
	// return;
	return;
	// }
}

// ai.qc:141
void t_followtarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::t_followtarget);
	int t0, targ, client;
	glm::vec3 spot1, spot2;
	// if(!(other.flags & FL_MONSTER))
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_)))
	{
		// return;
		return;
	}
	// if(other.classname == "monster_decoy")
	if (QCPP_SEQ (E (G->other)->classname, qstr::monster_decoy))
	{
		// return;
		return;
	}
	// if(other.wetsuit_time > time)
	if (E (G->other)->wetsuit_time > G->time)
	{
		// return;
		return;
	}
	// targ = other.enemy;
	targ = E (G->other)->enemy.ofs ();
	// spot1 = other.origin + other.view_ofs;
	spot1 = E (G->other)->origin + E (G->other)->view_ofs;
	// spot2 = targ.origin + targ.view_ofs;
	spot2 = E (targ)->origin + E (targ)->view_ofs;
	// traceline(spot1, spot2, FALSE, other);
	bi::traceline (spot1, spot2, G->cVR_OffHand, G->other);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return;
		return;
	}
	// if(other.enemy)
	if (E (G->other)->enemy)
	{
		// other.oldenemy = other.enemy;
		G->other.set (&qfields::oldenemy, E (G->other)->enemy);
		// other.enemy = world;
		G->other.set (&qfields::enemy, G->world);
		// other.think = other.th_walk;
		G->other.set (&qfields::think, E (G->other)->th_walk);
	}
	// temp = self;
	t0 = G->self.ofs ();
	// self = other;
	G->self = G->other;
	// other = temp;
	G->other = Ent (t0);
	// self.goalentity = self.movetarget = find(world, targetname, other.target);
	game::self ().set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (G->other)->target));
	game::self ().set (&qfields::goalentity, Ent (I (OFS_RETURN)));
	// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
	game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
	// self.wetsuit_time = time + 2;
	game::self ().set (&qfields::wetsuit_time, G->time + 2.0f);
	// if(!self.movetarget)
	if (!E (G->self)->movetarget)
	{
		// if(self.oldenemy != world)
		if (E (G->self)->oldenemy != G->world)
		{
			// self.enemy = self.oldenemy;
			game::self ().set (&qfields::enemy, E (G->self)->oldenemy);
			// FoundTarget();
			qc::FoundTarget (game::self ());
			// return;
			return;
		}
		// client = checkclient();
		client = bi::checkclient ().ofs ();
		// if(!client)
		if (!client)
		{
			// self.enemy = client;
			game::self ().set (&qfields::enemy, Ent (client));
			// FoundTarget();
			qc::FoundTarget (game::self ());
			// return;
			return;
		}
		// self.pausetime = time + 999999;
		game::self ().set (&qfields::pausetime, G->time + 999999.0f);
		// self.th_stand();
		QCALLD (E (G->self)->th_stand);
	}
	// };
}

// ai.qc:214
void followtarget_f (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::followtarget_f);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.touch = t_followtarget;
	self.set (&qfields::touch, G->t_followtarget);
	// setmodel(self, self.model);  // set size and link into world
	bi::setmodel (self, self->model);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// };
}

/*QUAKED path_follow (0.5 0.3 0) ?
Monsters will stop what they are doing and follow to the path
*/
// ai.qc:233
void path_follow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::path_follow);
	// followtarget_f();
	qc::followtarget_f (self);
	// };
}

/*QUAKED path_follow2 (0.5 0.3 0) (-8 -8 -8) (8 8 8)
Monsters will stop what they are doing and follow to the path
*/
// ai.qc:242
void path_follow2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::path_follow2);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.touch = t_followtarget;
	self.set (&qfields::touch, G->t_followtarget);
	// setsize(self, '-8 -8 -8', '8 8 8');
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// };
}

// ai.qc:263
float range (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::range);
	float t2 = F (77999); // (read before written on a path: the VM's slot)
	float r, scale, t0;
	int t1 = I (77998); // (read before written on a path: the VM's slot)
	glm::vec3 spot1, spot2;
	// spot1 = self.origin + self.view_ofs;
	spot1 = self->origin + self->view_ofs;
	// spot2 = VR_AI_Origin(targ) + targ.view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, targ));
	spot2 = QV (OFS_RETURN) + E (targ)->view_ofs;
	// r = vlen(spot1 - spot2);
	r = qbi::vlen (spot1 - spot2);
	// if(self.rangescale) { scale = self.rangescale; }
	if (self->rangescale != 0.0f)
	{
		scale = self->rangescale;
		// else                { scale = 1; }
	}
	else
	{
		scale = 1.0f;
		// if(r < 120 && !(self.vr_ai_target == targ && self.vr_ai_gate > 0))
	}
	t0 = r < 120.0f;
	if (QI (t0))
	{
		t1 = QI (self->vr_ai_target == targ);
		if (t1)
		{
			t2 = self->vr_ai_gate > 0.0f;
		}
		t1 = QI (!(QF (t1) && t2));
	}
	if (t0 && QF (t1))
	{
		// return RANGE_MELEE;
		return 0.0f;
	}
	// if(r < 500)
	if (r < 500.0f)
	{
		// return RANGE_NEAR;
		return G->TRUE_;
	}
	// if(r < 1000 * scale)
	if (r < (1000.0f * scale))
	{
		// return RANGE_MID;
		return G->VR_ATT_DAGGER_;
	}
	// return RANGE_FAR;
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// ai.qc:301
glm::vec3 VR_SightOfs (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SightOfs);
	float t4 = F (77998); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 o;
	// if(e.headpos == '0 0 0' || !VRHasBit(e.vrbits0, QVR_VRBITS0_CROUCHED) || e.classname != "player" ||
	t0 = qveq (E (e)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (t0))
	{
		t4 = !(!(!(float)((int)E (e)->vrbits0 & (int)8388608.0f)));
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		t4 = QCPP_SNE (E (e)->classname, qstr::player);
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		// !cvar_hget(cvarh_vr_crouch_sight))
		t4 = !qbi::cvar_hget (G->cvarh_vr_crouch_sight);
	}
	if (t0 || t4)
	{
		// return e.view_ofs;
		return E (e)->view_ofs;
	}
	// vector o = e.view_ofs;
	o = E (e)->view_ofs;
	// o_z = min(o_z, e.headpos_z - e.origin_z);
	o.z = qbi::min_ (o.z, E (e)->headpos.z - E (e)->origin.z);
	// return o;
	return o;
}

// ai.qc:313
float visible (Ent self, Ent client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::visible);
	float res, track, ranged, t0, t1;
	int t2 = I (78001); // (read before written on a path: the VM's slot)
	glm::vec3 spot1, spot2, v0;
	// spot1 = self.origin + self.view_ofs;
	spot1 = self->origin + self->view_ofs;
	// spot2 = client.origin + VR_SightOfs(client); // QVR: a crouched player's real eyes (vr_crouch_sight)
	v0 = E (client)->origin;
	spot2 = v0 + qc::VR_SightOfs (client);
	// float track = (self.flags & FL_MONSTER) && (client == self.enemy || self.enemy == world);
	t0 = (float)((int)self->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = client == self->enemy;
		if (!QI (t1))
		{
			t2 = QI (self->enemy == G->world);
		}
		t1 = t1 || QF (t2);
	}
	track = t0 && t1;
	// if(track)
	if (track != 0.0f)
	{
		// self.vr_ai_target = client;
		self.set (&qfields::vr_ai_target, client);
		// self.vr_ai_gate = 0;
		self.set (&qfields::vr_ai_gate, 0.0f);
	}
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_SF_AI_BBOX_CHECK))) { res = bbox_visible(self, spot2); }
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	}
	if (t0 && t1)
	{
		res = qc::bbox_visible (self, self, spot2);
		// else                                   { res = point_visible(spot1, spot2); }
	}
	else
	{
		res = qc::point_visible (self, spot1, spot2);
		// if(res && VR_Crate_HidesFrom(self, client, spot1)) { res = FALSE; }
	}
	if (res != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Crate_HidesFrom (self, client, spot1);
	}
	if (res && F (OFS_RETURN))
	{
		res = G->cVR_OffHand;
		// else if(!res && track && VR_Lean_Sight(client, spot1)) { res = TRUE; } // QVR: his body's points (leaning: vr_leanaim.qc)
	}
	else
	{
		if (((!res) && track) && qc::VR_Lean_Sight (self, client, spot1))
		{
			res = G->TRUE_;
		}
		// float ranged = !res && track && VR_AI_PortalEligible();
	}
	ranged = ((!res) && track) && qc::VR_AI_PortalEligible (self);
	// if(!res && track && (ranged || VR_Stealth_GateSight()) && client.classname == "player" &&
	t0 = (!res) && track;
	if (QI (t0))
	{
		if (!(ranged != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Stealth_GateSight (self);
		}
		t1 = ranged || F (OFS_RETURN);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (client)->classname, qstr::player);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (pointcontents(spot1) <= CONTENT_WATER) == (pointcontents(spot2) <= CONTENT_WATER))
		t1 = bi::pointcontents (spot1) <= G->CONTENT_WATER_;
		t1 = t1 == (bi::pointcontents (spot2) <= G->CONTENT_WATER_);
	}
	if (t0 && t1)
	{
		// self.vr_ai_gate = portal_ai_sight(self, client, spot1, spot2, 0);
		self.set (&qfields::vr_ai_gate, bi::portal_ai_sight (self, client, spot1, spot2, 0.0f));
		// if(!ranged && !(portal_ai_gateinfo(self.vr_ai_gate, 1) & 2)) { self.vr_ai_gate = 0; }
		t0 = !ranged;
		if (QI (t0))
		{
			t1 = (float)((int)bi::portal_ai_gateinfo (self->vr_ai_gate, 1.0f) & (int)2.0f);
			t1 = !t1;
		}
		if (t0 && t1)
		{
			self.set (&qfields::vr_ai_gate, 0.0f);
		}
		// res = self.vr_ai_gate > 0;
		res = self->vr_ai_gate > 0.0f;
	}
	// return res;
	return res;
}

// ai.qc:355
float infront (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::infront);
	float dot;
	glm::vec3 vec;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// vec = normalize(VR_AI_Origin(targ) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, targ));
	vec = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// dot = vec * v_forward;
	dot = qdot (vec, G->v_forward);
	// if(dot > 0.3)
	if (dot > 0.300000012f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.classname == "monster_orb" && -dot > 0.3)
	if (QCPP_SEQ (self->classname, qstr::monster_orb) && (0.0f - dot) > 0.300000012f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// ai.qc:383
void UpdateCharmerGoal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UpdateCharmerGoal);
	int targ;
	glm::vec3 d;
	// d = normalize(self.origin-self.charmer.origin);
	d = qbi::normalize (self->origin - E (self->charmer)->origin);
	// if(self.huntingcharmer == 1)
	if (self->huntingcharmer == 1.0f)
	{
		// targ = spawn();
		targ = bi::spawn ().ofs ();
		// self.trigger_field = targ;
		self.set (&qfields::trigger_field, Ent (targ));
		// setorigin(targ,self.charmer.origin);
		bi::setorigin (Ent (targ), E (self->charmer)->origin);
		// self.huntingcharmer = 2;
		self.set (&qfields::huntingcharmer, 2.0f);
		// self.goalentity = targ;
		self.set (&qfields::goalentity, Ent (targ));
	}
	// if(self.huntingcharmer == 2)
	if (self->huntingcharmer == 2.0f)
	{
		// targ = self.trigger_field;
		targ = self->trigger_field.ofs ();
		// traceline(self.origin,self.charmer.origin,TRUE,self);
		bi::traceline (self->origin, E (self->charmer)->origin, G->TRUE_, self);
		// if(trace_fraction == 1.0)
		if (!(G->trace_fraction == 1.0f))
		{
			return;
		}
		// setorigin(targ,self.charmer.origin);
		bi::setorigin (Ent (targ), E (self->charmer)->origin);
		// };
		return;
	}
	// targ = self.trigger_field;
	targ = self->trigger_field.ofs ();
	// setorigin(targ,self.charmer.origin + (d*300));
	bi::setorigin (Ent (targ), E (self->charmer)->origin + (d * 300.0f));
	// };
}

// ai.qc:418
void HuntCharmer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HuntCharmer);
	// self.huntingcharmer = 1;
	self.set (&qfields::huntingcharmer, 1.0f);
	// UpdateCharmerGoal();
	qc::UpdateCharmerGoal (self);
	// self.think = self.th_walk;
	self.set (&qfields::think, self->th_walk);
	// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->goalentity)->origin - self->origin));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ai.qc:429
void FleeCharmer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FleeCharmer);
	// self.huntingcharmer = 1;
	self.set (&qfields::huntingcharmer, 1.0f);
	// UpdateCharmerGoal();
	qc::UpdateCharmerGoal (self);
	// self.huntingcharmer = 3;
	self.set (&qfields::huntingcharmer, 3.0f);
	// self.think = self.th_walk;
	self.set (&qfields::think, self->th_walk);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ai.qc:441
void StopHuntingCharmer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::StopHuntingCharmer);
	// self.goalentity = world;
	self.set (&qfields::goalentity, G->world);
	// if(self.huntingcharmer>1)
	if (self->huntingcharmer > 1.0f)
	{
		// remove(self.trigger_field);
		bi::remove (self->trigger_field);
	}
	// self.huntingcharmer = 0;
	self.set (&qfields::huntingcharmer, 0.0f);
	// self.think = self.th_stand;
	self.set (&qfields::think, self->th_stand);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ai.qc:453
void HuntTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HuntTarget);
	float t2 = F (78001); // (read before written on a path: the VM's slot)
	int t0, t1;
	// ghostgun (2026-12-03): one knocked down (a ragdoll, or its get-up's frames: .vr_knockdown) keeps its knockdown's
	// think: told of a target then (a tug's FoundTarget on a downed armed humanoid, vr_armedgrunt_play), it hunts once
	// up. Its th_run on a ragdoll lost its get-up for good, its prop still firing as it lay ("a knocked-down grunt could
	// not get up ... kept facing me and shooting").
	const bool kdDown = self->vr_knockdown != 0.0f && self->health > 0.0f;
	const int kdThink = self->think.num ();
	const float kdNext = self->nextthink;
	// self.goalentity = self.enemy;
	t1 = QCPP_ADDRESS (self, fld::goalentity, 87526);
	QCPP_STOREP (t1, self->enemy);
	// if(self.classname == "monster_tarbaby" && (!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TBABY_LIVID)))
	t0 = QI (QCPP_SEQ (self->classname, qstr::monster_tarbaby));
	if (t0)
	{
		t1 = QI (!qc::VR_OtherFlags ());
		if (t1)
		{
			t2 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		}
		t1 = QI (QF (t1) && t2);
	}
	if (QF (t0) && QF (t1))
	{
		// self.think = self.th_missile;
		self.set (&qfields::think, self->th_missile);
		// else
		// self.think = self.th_run;
	}
	else
	{
		self.set (&qfields::think, self->th_run);
		// self.ideal_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	}
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	self.set (&qfields::ideal_yaw, bi::vectoyaw (QV (OFS_RETURN) - self->origin));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// SUB_AttackFinished (1);    // wait a while before first attack
	qc::SUB_AttackFinished (self, 1.0f);
	// if(self.vr_ag)
	if (self->vr_ag != 0.0f)
	{
		// VR_AGAI_React(); // VR: an armed humanoid's reaction time (vr_agrunt_ai_reaction: 1 s at Normal, as above)
		qc::VR_AGAI_React (self);
	}
	if (kdDown)
	{
		self.set (&qfields::think, game::Fn (kdThink)); // (ghostgun: its knockdown's, above)
		self.set (&qfields::nextthink, kdNext);
	}
	// };
}

// ai.qc:478
void SightSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SightSound);
	float rsnd;
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_SF_SILENT_WAKEUP)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_))
	{
		// return;
		return;
	}
	// if(self.classname == "monster_ogre")
	if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		// sound(self, CHAN_VOICE, MG3_RocketOgre_Sound(MG3_RO_SIGHT, "ogre/ogwake.wav"), 1, ATTN_NORM); // (QVR: MG3's rocket ogre's)
		I (OFS_RETURN) = qc::MG3_RocketOgre_Sound (self, G->QVR_HS_RIGHT_HIP_HOLSTER_, qstr::ogre_ogwake_wav).id ();
		qc::sound (self, G->VR_ATT_DAGGER_, game::Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_knight")
	if (QCPP_SEQ (self->classname, qstr::monster_knight))
	{
		// if(self.skin == 0)
		if (!(self->skin == 0.0f))
		{
			return;
		}
		// sound(self, CHAN_VOICE, "knight/ksight.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::knight_ksight_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_shambler")
	if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		// sound(self, CHAN_VOICE, "shambler/ssight.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_ssight_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_demon1")
	if (QCPP_SEQ (self->classname, qstr::monster_demon1))
	{
		// sound(self, CHAN_VOICE, "demon/sight2.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::demon_sight2_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_wizard")
	if (QCPP_SEQ (self->classname, qstr::monster_wizard))
	{
		// sound(self, CHAN_VOICE, "wizard/wsight.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_wsight_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_zombie")
	if (QCPP_SEQ (self->classname, qstr::monster_zombie))
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_dog")
	if (QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		// sound(self, CHAN_VOICE, "dog/dsight.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::dog_dsight_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_hell_knight")
	if (QCPP_SEQ (self->classname, qstr::monster_hell_knight))
	{
		// if(self.skin == 0)
		if (!(self->skin == 0.0f))
		{
			return;
		}
		// sound(self, CHAN_VOICE, "hknight/sight1.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::hknight_sight1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_ranged_knight") // QVR: Dawn of the Machine's (vr_mg3_rknight.qc)
	if (QCPP_SEQ (self->classname, qstr::monster_ranged_knight))
	{
		// sound(self, CHAN_VOICE, MG3_RKnight_SightSound(), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::MG3_RKnight_SightSound ().id ();
		qc::sound (self, G->VR_ATT_DAGGER_, game::Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_tarbaby")
	if (QCPP_SEQ (self->classname, qstr::monster_tarbaby))
	{
		// sound(self, CHAN_VOICE, "blob/sight1.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::blob_sight1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_vomit")
	if (QCPP_SEQ (self->classname, qstr::monster_vomit))
	{
		// };
		return;
	}
	// else if(self.classname == "monster_eel")
	if (QCPP_SEQ (self->classname, qstr::monster_eel))
	{
		// sound(self, CHAN_VOICE, "eel/eelc5.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::eel_eelc5_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_wrath")
	if (QCPP_SEQ (self->classname, qstr::monster_wrath))
	{
		// sound(self, CHAN_VOICE, "wrath/wsee.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::wrath_wsee_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_enforcer")
	if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		// rsnd = rint(random() * 3);
		rsnd = qbi::rint (qbi::random () * 3.0f);
		// if(rsnd == 1)
		if (rsnd == 1.0f)
		{
			// sound(self, CHAN_VOICE, "enforcer/sight1.wav", 1, ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_sight1_wav, 1.0f, G->TRUE_);
			// else if(rsnd == 2)
			return;
		}
		if (rsnd == 2.0f)
		{
			// sound(self, CHAN_VOICE, "enforcer/sight2.wav", 1, ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_sight2_wav, 1.0f, G->TRUE_);
			// else if(rsnd == 0)
			return;
		}
		if (rsnd == 0.0f)
		{
			// sound(self, CHAN_VOICE, "enforcer/sight3.wav", 1, ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_sight3_wav, 1.0f, G->TRUE_);
			// else
			return;
		}
		// sound(self, CHAN_VOICE, "enforcer/sight4.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_sight4_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_army")
	if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		// sound(self, CHAN_VOICE, "soldier/sight1.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::soldier_sight1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_shalrath")
	if (QCPP_SEQ (self->classname, qstr::monster_shalrath))
	{
		// sound(self, CHAN_VOICE, "shalrath/sight.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::shalrath_sight_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_gremlin")
	if (QCPP_SEQ (self->classname, qstr::monster_gremlin))
	{
		// if(self.stoleweapon == 0)
		if (!(self->stoleweapon == 0.0f))
		{
			return;
		}
		// sound(self, CHAN_VOICE, "grem/sight1.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::grem_sight1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_scourge")
	if (QCPP_SEQ (self->classname, qstr::monster_scourge))
	{
		// sound(self, CHAN_VOICE, "scourge/sight.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::scourge_sight_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_armagon")
	if (QCPP_SEQ (self->classname, qstr::monster_armagon))
	{
		// sound(self, CHAN_VOICE, "armagon/sight.wav", 1, 0.1);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::armagon_sight_wav, 1.0f, 0.100000001f);
		// };
		return;
	}
	// else if(self.classname == "monster_dragon")
	if (QCPP_SEQ (self->classname, qstr::monster_dragon))
	{
		// sound(self, CHAN_VOICE, "dragon/see.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::dragon_see_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.classname == "monster_orb") // QVR: Dawn of the Machine's (vr_mg3_orb.qc)
	if (QCPP_SEQ (self->classname, qstr::monster_orb))
	{
		// sound(self, CHAN_VOICE, "boss2/sight.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss2_sight_wav, 1.0f, G->TRUE_);
	}
	// };
}

// ai.qc:565
void FoundTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FoundTarget);
	int t0, t1;
	// if(self.enemy.classname == "player")
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		// if(self.charmed)
		if (self->charmed != 0.0f)
		{
			// if((self.charmer == self.enemy) || (self.charmer == self.enemy.charmer))
			t1 = self->enemy.ofs ();
			t0 = QI (self->charmer.ofs () == t1);
			if (!t0)
			{
				t1 = QI (self->charmer == E (self->enemy)->charmer);
			}
			if (QF (t0) || QF (t1))
			{
				// self.enemy = world;
				self.set (&qfields::enemy, G->world);
				// return;
				return;
			}
			// sight_entity = self;
		}
		// QVR hearing: one told of him (vr_stealth_share_hops) wakes no one more by being seen
		if (qvr::vr_stealth_share_hops.value <= 0.0f || self->stl_relay < qvr::vr_stealth_share_hops.value)
		{
			G->sight_entity = self;
			// sight_entity_time = time;
			G->sight_entity_time = G->time;
		}
		// else if(self.charmed)
	}
	else if (self->charmed != 0.0f)
	{
		// if((self.charmer == self.enemy.charmer))
		if (self->charmer == E (self->enemy)->charmer)
		{
			// self.enemy = world;
			self.set (&qfields::enemy, G->world);
			// return;
			return;
		}
		// if(self.aggro_target != string_null)
	}
	if (QI (QCPP_SNE (self->aggro_target, G->string_null)))
	{
		// MG3_AggroWake(); // QVR: Dawn of the Machine's aggro groups (vr_mg3_triggers.qc)
		qc::MG3_AggroWake (self);
	}
	// VR_Stealth_Hostile(); // QVR: Alert no more; the monsters near it told (vr_stealth.qc)
	qc::VR_Stealth_Hostile (self);
	// self.show_hostile = time + 1;        // wake up other monsters
	self.set (&qfields::show_hostile, G->time + 1.0f);
	// SightSound();
	qc::SightSound (self);
	// HuntTarget();
	qc::HuntTarget (self);
	// };
}

// ai.qc:619
float FindTarget ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: FindTarget");
	QCPP_VM ();
	const FnFrame frame (fnum::FindTarget);
	const Ent self = game::self ();
	float r, dist, t0;
	int t1 = I (77505); // (read before written on a path: the VM's slot)
	int client, head, selected;
	// if(self.vr_oblivious)
	if (self->vr_oblivious != 0.0f)
	{
		// return FALSE; // QVR: oblivious until hurt (vr_oblivious: vrtrailer's grunt): it notices no one
		return 0.0f;
	}
	// VR_Stealth_Tick(); // QVR: the stealth AI's meter drains, beams, torches and bodies seen (vr_stealth.qc)
	const bool hadEnemy = self->enemy != G->world;
	qc::VR_Stealth_Tick ();
	if (!hadEnemy && self->enemy != G->world)
	{
		return G->TRUE_;
	}
	// if(self.charmed)
	if (self->charmed != 0.0f)
	{
		// self.effects = self.effects | EF_DIMLIGHT;
		t1 = QCPP_ADDRESS (G->self, fld::effects, 87874);
		QCPP_STOREP (t1, QI ((float)((int)self->effects | (int)G->FL_CLIENT_)));
		// if(self.huntingcharmer > 0)
		if (self->huntingcharmer > 0.0f)
		{
			// UpdateCharmerGoal();
			qc::UpdateCharmerGoal (self);
			// r = vlen(self.origin - self.goalentity.origin);
			r = qbi::vlen (self->origin - E (self->goalentity)->origin);
			// if(r < MIN_CHARMER_DISTANCE)
			if (!(r < G->MIN_CHARMER_DISTANCE_))
				goto s87915;
			// if((self.huntingcharmer == 3) && (r > TOOCLOSE_CHARMER_DISTANCE))
			if ((self->huntingcharmer == 3.0f) && (r > G->TOOCLOSE_CHARMER_DISTANCE_))
			{
				// return FALSE;
				return 0.0f;
			}
			// StopHuntingCharmer();
			qc::StopHuntingCharmer (self);
			// return TRUE;
			return G->TRUE_;
		}
		// else if(vlen(self.origin - self.charmer.origin) > MAX_CHARMER_DISTANCE)
		if (qbi::vlen (self->origin - E (self->charmer)->origin) > G->MAX_CHARMER_DISTANCE_)
		{
			// HuntCharmer();
			qc::HuntCharmer (self);
			// return FALSE;
			return 0.0f;
		}
		// else if(vlen(self.origin - self.charmer.origin) < TOOCLOSE_CHARMER_DISTANCE)
		if (qbi::vlen (self->origin - E (self->charmer)->origin) < G->TOOCLOSE_CHARMER_DISTANCE_)
		{
			// FleeCharmer();
			qc::FleeCharmer (self);
			// return FALSE;
			return 0.0f;
		}
		// if(sight_entity_time >= time - 0.1 && !(self.spawnflags & 3) && !(self.charmed))
	}
s87915:
	t0 = G->sight_entity_time >= (G->time - 0.100000001f);
	if (QI (t0))
	{
		t1 = QI (!(float)((int)self->spawnflags & (int)3.0f));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!self->charmed);
	}
	if (t0 && QF (t1))
	{
		// client = sight_entity;
		client = G->sight_entity.ofs ();
		// if(client.enemy == self.enemy)
		t1 = self->enemy.ofs ();
		if (!(E (client)->enemy.ofs () == t1))
			goto s88000;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.charmed)
	if (self->charmed != 0.0f)
	{
		// selected = world;
		selected = G->world.ofs ();
		// dist = CHARMED_RADIUS;
		dist = G->CHARMED_RADIUS_;
		// head = findradius(self.origin, CHARMED_RADIUS);
		RadiusList inRange (self->origin, G->CHARMED_RADIUS_);
		head = inRange.next ();
		// while(head)
		for (;;)
		{
			frame.loop ();
			if (!head)
				break;
			// if(!(head.flags & FL_NOTARGET) && (head.flags & FL_MONSTER))
			t0 = !(float)((int)E (head)->flags & (int)G->VR_HANDGUARD_MAIN_);
			if (QI (t0))
			{
				t1 = QI ((float)((int)E (head)->flags & (int)G->FL_MONSTER_));
			}
			if (t0 && QF (t1))
			{
				// if(visible(head) && (visible_distance < dist) && (head.health>0))
				t0 = qc::visible (self, Ent (head));
				t1 = QI (G->visible_distance < dist);
				t0 = t0 && QF (t1);
				if (QI (t0))
				{
					t1 = QI (E (head)->health > 0.0f);
				}
				if (t0 && QF (t1))
				{
					// if((head !=self) && (head != self.charmer) && (head.charmer != self.charmer))
					t0 = head != G->self.ofs ();
					if (QI (t0))
					{
						t1 = QI (head != self->charmer.ofs ());
					}
					t0 = t0 && QF (t1);
					if (QI (t0))
					{
						t1 = QI (E (head)->charmer != self->charmer);
					}
					if (t0 && QF (t1))
					{
						// selected = head;
						selected = head;
						// dist = visible_distance;
						dist = G->visible_distance;
					}
					// head = head.chain;
				}
			}
			head = inRange.next ();
		}
		// }
		// if(selected == world)
		if (selected == G->world.ofs ())
		{
			// return FALSE;
			return 0.0f;
		}
		// client = selected;
		client = selected;
		// else
		// client = checkclient();
	}
	else
	{
		client = bi::checkclient ().ofs ();
		// if(!client && (VR_AI_PortalEligible() || VR_Stealth_GateSight())) { client = portal_ai_client(self); }
		t0 = QCPP_ENOT (client);
		if (QI (t0))
		{
			t1 = QI (qc::VR_AI_PortalEligible (self));
			if (!(QF (t1) != 0.0f))
			{
				F (OFS_RETURN) = qc::VR_Stealth_GateSight (self);
			}
			t1 = QI (QF (t1) || F (OFS_RETURN));
		}
		if (t0 && QF (t1))
		{
			client = bi::portal_ai_client (G->self).ofs ();
		}
		// if(!client)
		if (!client)
		{
			// return FALSE;    // current check entity isn't in PVS
			return 0.0f;
		}
		// if(client == self.enemy)
	}
s88000:
	if (client == self->enemy.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!self.charmed)
	if (!QI (self->charmed))
	{
		// if(client.flags & FL_NOTARGET)
		if ((float)((int)E (client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// if(client.items & IT_INVISIBILITY) // (VR_ItemUtil_EntHasItem, directly: every sight check)
	}
	if ((float)((int)E (client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(client.classname == "player" && !self.charmed && VR_Stealth_MeterOn())
	t0 = QCPP_SEQ (E (client)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = QI (!self->charmed);
	}
	if ((t0 && QF (t1)) && qc::VR_Stealth_MeterOn (self))
	{
		// return VR_Stealth_See(client);
		return qc::VR_Stealth_See (Ent (client));
	}
	// if(!visible(client)) { return FALSE; }
	t0 = qc::visible (self, Ent (client));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// r = range (client);
	r = qc::range (self, Ent (client));
	// if(r == RANGE_FAR && /* HONEY ./ !VR_IsHoneyMarksman(self)) // can see really far
	t0 = r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI (t0))
	{
		t1 = QI (!qc::VR_IsHoneyMarksman (G->self));
	}
	if (t0 && QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!self.charmed)
	if (!QI (self->charmed))
	{
		// if(r == RANGE_NEAR)
		if (r == G->TRUE_)
		{
			// if(client.show_hostile < time && !infront (client))
			t0 = E (client)->show_hostile < G->time;
			if (QI (t0))
			{
				t1 = QI (!qc::infront (self, Ent (client)));
			}
			if (!(t0 && QF (t1)))
				goto s88066;
			// return FALSE;
			return 0.0f;
		}
		// else if(r == RANGE_MID)
		if (r == G->VR_ATT_DAGGER_)
		{
			// if(/* client.show_hostile < time || ./ !infront (client))
			t0 = qc::infront (self, Ent (client));
			if (!QI (t0))
			{
				// return FALSE;
				return 0.0f;
			}
			// self.enemy = client;
		}
	}
s88066:
	self.set (&qfields::enemy, Ent (client));
	self.set (&qfields::stl_relay, 0.0f); // QVR hearing: it sees him itself (or, below, an ally that woke: one hand on)
	// if((!self.charmed) && (!self.enemy.charmed))
	t0 = !self->charmed;
	if (QI (t0))
	{
		t1 = QI (!E (self->enemy)->charmed);
	}
	if (t0 && QF (t1))
	{
		// if(self.enemy.classname != "player")
		if (QI (QCPP_SNE (E (self->enemy)->classname, qstr::player)))
		{
			// self.enemy = self.enemy.enemy;
			self.set (&qfields::stl_relay, E (self->enemy)->stl_relay + 1.0f);
			self.set (&qfields::enemy, E (self->enemy)->enemy);
			// if(self.enemy.classname != "player")
			if (QI (QCPP_SNE (E (self->enemy)->classname, qstr::player)))
			{
				// self.enemy = world;
				self.set (&qfields::enemy, G->world);
				// return FALSE;
				return 0.0f;
			}
			// if(self.classname != "dragon")
		}
	}
	if (QI (QCPP_SNE (self->classname, qstr::dragon)))
	{
		// FoundTarget();
		qc::FoundTarget (self);
	}
	// return TRUE;
	return G->TRUE_;
}

// ai.qc:788
void ai_forward (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_forward);
	// walkmove(self.angles_y, dist);
	bi::walkmove (self->angles.y, dist);
	// };
}

// ai.qc:793
void ai_back (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_back);
	// walkmove((self.angles_y+180), dist);
	bi::walkmove (self->angles.y + 180.0f, dist);
	// };
}

// ai.qc:806
void ai_pain (Ent self, float dist)
{
	const FnFrame frame (fnum::ai_pain);
	// ai_back (dist);
	qc::ai_back (self, dist);
	// };
}

// ai.qc:826
void ai_painforward (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_painforward);
	// walkmove(self.ideal_yaw, dist);
	bi::walkmove (self->ideal_yaw, dist);
	// };
}

// ai.qc:847
void ai_walk (float dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: ai_walk");
	QCPP_VM ();
	const FnFrame frame (fnum::ai_walk);
	float t0;
	// dist = VR_HitReact_Dist(dist);
	dist = qc::VR_HitReact_Dist (game::self (), dist);
	// movedist = dist;
	G->movedist = dist;
	// if(VR_EnemyShove_Check())
	t0 = qc::VR_EnemyShove_Check () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(FindTarget ())
	t0 = qc::FindTarget () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(self.vr_ag && VR_AG_Idle()) // QVR: an unarmed armed grunt off to a weapon lying near, first (vr_armedgrunt.qc)
	t0 = E (G->self)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_AG_Idle ();
	}
	if (t0 && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// if(VR_Shaft_Leave(dist)) // QVR: out of a raised lift's shaft it has no reason to be in (vr_ai_props.qc)
	t0 = qc::VR_Shaft_Leave (game::self (), dist) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(self.vr_shaft_walked) // QVR: put to its walk to leave a shaft from its stand: out, back to its stand
	if (E (G->self)->vr_shaft_walked != 0.0f)
	{
		if (E (G->self)->stl_state != G->TRUE_)
		{
			// reviewfix: the root of the stand/walk loop (84dfe8b0ae's stack overflow, then a flip-flop that never
			// left): VR_Shaft_Leave declines a frame with no step (dist <= 0: the zombie's and the Shalrath's walks
			// begin on ai_walk(0)), which read here as "out of the shaft" stood it again in the shaft, and
			// VR_Shaft_Stand walked it again at once. Still in the shaft, it walks on: its next frame steps out.
			if (dist <= 0.0f && bi::navshaft (game::self (), float (G->time < E (G->self)->vr_shaft_flee)) >= 0.0f)
			{
				return;
			}
			// 2: VR_Shaft_Stand's own th_walk call still running (its walk's first frame) and nothing to leave: never
			// stood again from inside that call (a recursion, whatever disagrees); its next walk frame stands it.
			if (E (G->self)->vr_shaft_walked == 2.0f)
			{
				return;
			}
		}
		// self.vr_shaft_walked = 0;
		game::self ().set (&qfields::vr_shaft_walked, 0.0f);
		// if(self.stl_state != STL_ALERT)
		if (E (G->self)->stl_state != G->TRUE_)
		{
			// self.th_stand();
			QCALLD (E (G->self)->th_stand);
			// return;
			return;
		}
		// if(VR_Stealth_Walk(dist)) // QVR: Alert: walking to what it noticed, or back to its post (vr_stealth.qc)
	}
	t0 = qc::VR_Stealth_Walk (dist) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(self.huntingcharmer)
	if (E (G->self)->huntingcharmer != 0.0f)
	{
		// movetogoal (dist);
		bi::movetogoal (dist);
		// self.nextthink = time + ((self.nextthink - time)/2);
		game::self ().set (&qfields::nextthink, G->time + ((E (G->self)->nextthink - G->time) / 2.0f));
		// };
		return;
	}
	// VR_AI_MoveToGoal (dist); // QVR: round the props in its way (vr_ai_props.qc)
	qc::VR_AI_MoveToGoal (game::self (), dist);
	// };
}

// ai.qc:897
void ai_stand ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: ai_stand");
	QCPP_VM ();
	const FnFrame frame (fnum::ai_stand);
	float t0;
	// if(VR_EnemyShove_Check())
	t0 = qc::VR_EnemyShove_Check () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(FindTarget ())
	// A fall or a shove can leave an idle land monster underwater without a target.
	if (qc::seekShore (game::self (), 8.f))
		return;
	t0 = qc::FindTarget () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(VR_Shaft_Stand()) // QVR: standing in a raised lift's shaft for no reason: to its walk, out (vr_ai_props.qc)
	t0 = qc::VR_Shaft_Stand () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(self.vr_ag && VR_AG_Idle()) // QVR: an unarmed armed grunt off to a weapon lying near, first (vr_armedgrunt.qc)
	t0 = E (G->self)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_AG_Idle ();
	}
	if (t0 && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// if(VR_Stealth_Stand()) // QVR: Alert: turning to look, searching (vr_stealth.qc)
	t0 = qc::VR_Stealth_Stand () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(time > self.pausetime)
	if (G->time > E (G->self)->pausetime)
	{
		// self.th_walk();
		QCALLD (E (G->self)->th_walk);
		// return;
		return;
	}
	// };
}

// ai.qc:931
void ai_turn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_turn);
	bool t0;
	// if(FindTarget ())
	t0 = qc::FindTarget () != 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// ChangeYaw();
	bi::ChangeYaw ();
	// };
}

// ai.qc:947
void ai_turn_in_place (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_turn_in_place);
	float delta;
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	G->enemy_yaw = bi::vectoyaw (QV (OFS_RETURN) - self->origin);
	// delta = fabs(self.angles_y - enemy_yaw);
	delta = qbi::fabs (self->angles.y - G->enemy_yaw);
	// if(delta > MIN_ANGLE_DELTA)
	if (delta > G->MOVETYPE_BOUNCE_)
	{
		// self.ideal_yaw = enemy_yaw;
		self.set (&qfields::ideal_yaw, G->enemy_yaw);
		// ChangeYaw();
		bi::ChangeYaw ();
		// };
		return;
	}
	// self.think = self.th_run;
	self.set (&qfields::think, self->th_run);
	// };
}

// ai.qc:1003
float FacingIdeal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FacingIdeal);
	float delta;
	// delta = anglemod(self.angles_y - self.ideal_yaw);
	delta = bi::anglemod (self->angles.y - self->ideal_yaw);
	// if(delta > 45 && delta < 315)
	if ((delta > 45.0f) && (delta < 315.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// ai.qc:1024
float CheckAnyAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckAnyAttack);
	int t0;
	// if(!enemy_vis)
	if (!QI (G->enemy_vis))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.vr_th_checkattack)
	if (E (G->self)->vr_th_checkattack)
	{
		// return self.vr_th_checkattack(); // its own (Dwell's monsters: dw_common.qc)
		return QCALLDF (E (G->self)->vr_th_checkattack);
	}
	// if(self.vr_ag)
	if (E (G->self)->vr_ag != 0.0f)
	{
		// return VR_AG_CheckAttack(); // VR: an armed monster (vr_armedgrunt.qc, vr_armedmon.qc): by its weapon
		return qc::VR_AG_CheckAttack ();
	}
	// if(self.classname == "monster_army")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_army))
	{
		// return SoldierCheckAttack();
		return qc::SoldierCheckAttack ();
	}
	// if(self.classname == "monster_ogre")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_ogre))
	{
		// return OgreCheckAttack();
		return qc::OgreCheckAttack (game::self ());
	}
	// if(self.classname == "monster_ogre_marksman") {
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_ogre_marksman))
	{
		// if(!VR_IsHoneyMarksman(self)) return OgreCheckAttack(); // (Dimension of the Machine's and id's)
		t0 = QI (qc::VR_IsHoneyMarksman (G->self));
		if (!t0)
		{
			return qc::OgreCheckAttack (game::self ());
		}
		// return OgreMarksmanCheckAttack();
		return qc::OgreMarksmanCheckAttack (game::self ());
	}
	// if(self.classname == "monster_shambler")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_shambler))
	{
		// return ShamCheckAttack();
		return qc::ShamCheckAttack (game::self ());
	}
	// if(self.classname == "monster_demon1")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_demon1))
	{
		// return DemonCheckAttack();
		return qc::DemonCheckAttack (game::self ());
	}
	// if(self.classname == "monster_dog")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_dog))
	{
		// return DogCheckAttack();
		return qc::DogCheckAttack (game::self ());
	}
	// if(self.classname == "monster_wizard")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_wizard))
	{
		// return WizardCheckAttack();
		return qc::WizardCheckAttack ();
	}
	// if(self.classname == "monster_gremlin")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_gremlin))
	{
		// return GremlinCheckAttack();
		return qc::GremlinCheckAttack (game::self ());
	}
	// if(self.classname == "monster_scourge")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_scourge))
	{
		// return ScourgeCheckAttack();
		return qc::ScourgeCheckAttack (game::self ());
	}
	// if(self.classname == "monster_armagon")
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_armagon))
	{
		// return ArmagonCheckAttack();
		return qc::ArmagonCheckAttack ();
	}
	// if(self.classname == "monster_orb") // QVR: Dawn of the Machine's (vr_mg3_orb.qc)
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_orb))
	{
		// return OrbCheckAttack();
		return qc::OrbCheckAttack ();
	}
	// return CheckAttack();
	return qc::CheckAttack ();
}

// ai.qc:1081
void ai_run_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_run_melee);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	int t0;
	// self.ideal_yaw = enemy_yaw;
	game::self ().set (&qfields::ideal_yaw, G->enemy_yaw);
	// ChangeYaw();
	bi::ChangeYaw ();
	// if(FacingIdeal())
	t0 = QI (qc::FacingIdeal (game::self ()) != 0.0f);
	if (t0)
	{
		// self.vr_melee_begun = time; // VR: one attack's blows, one parry (combat.qc VR_Parry)
		game::self ().set (&qfields::vr_melee_begun, G->time);
		// vr_melee_begun_last = time;
		G->vr_melee_begun_last = G->time;
		// if(self.classname == "monster_knight" && !self.vr_ag) // (an armed one: its layer's melee, vr_agknight)
		t0 = QI (QCPP_SEQ (E (G->self)->classname, qstr::monster_knight));
		if (t0)
		{
			t1 = !E (G->self)->vr_ag;
		}
		if (QF (t0) && t1)
		{
			// knight_attack(); // QVR: as CheckAttack's (it turned first here: melee arc)
			qc::knight_attack (game::self ());
			// else
			// self.th_melee();
		}
		else
		{
			QCALLD (E (G->self)->th_melee);
			// self.attack_state = AS_STRAIGHT;
		}
		game::self ().set (&qfields::attack_state, G->TRUE_);
	}
	// };
}

// ai.qc:1106
void ai_run_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_run_missile);
	int t0;
	// self.ideal_yaw = enemy_yaw;
	game::self ().set (&qfields::ideal_yaw, G->enemy_yaw);
	// ChangeYaw();
	bi::ChangeYaw ();
	// if(FacingIdeal())
	t0 = QI (qc::FacingIdeal (game::self ()) != 0.0f);
	if (t0)
	{
		// self.th_missile();
		QCALLD (E (G->self)->th_missile);
		// self.attack_state = AS_STRAIGHT;
		game::self ().set (&qfields::attack_state, G->TRUE_);
	}
	// };
}

// ai.qc:1125
void ai_run_slide (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_run_slide);
	float ofs, sideStep, ternary;
	int t0;
	// self.ideal_yaw = enemy_yaw;
	self.set (&qfields::ideal_yaw, G->enemy_yaw);
	// ChangeYaw();
	bi::ChangeYaw ();
	// if(self.lefty)
	if (self->lefty != 0.0f)
	{
		// ofs = 90;
		ofs = 90.0f;
		// else
		// ofs = -90;
	}
	else
	{
		ofs = -90.0f;
		// float sideStep = self.vr_ag ? movedist * VR_AG_StepDir(self.ideal_yaw + ofs) : movedist;
	}
	if (self->vr_ag != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_AG_StepDir (self, self->ideal_yaw + ofs);
		ternary = G->movedist * F (OFS_RETURN);
	}
	else
	{
		ternary = G->movedist;
	}
	sideStep = ternary;
	// if(walkmove(self.ideal_yaw + ofs, sideStep))
	t0 = QI (bi::walkmove (self->ideal_yaw + ofs, sideStep) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if(self.classname == "monster_orb")
	if (QCPP_SEQ (self->classname, qstr::monster_orb))
	{
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// self.attack_state = AS_STRAIGHT;
		self.set (&qfields::attack_state, G->TRUE_);
		// self.think = self.th_run;
		self.set (&qfields::think, self->th_run);
		// return;
		return;
	}
	// self.lefty = 1 - self.lefty;
	self.set (&qfields::lefty, 1.0f - self->lefty);
	// walkmove(self.ideal_yaw - ofs, sideStep);
	bi::walkmove (self->ideal_yaw - ofs, sideStep);
	// };
}

// ai.qc:1164
void ai_run_dodge (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ai_run_dodge);
	float ofs, newyaw, t0;
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if(self.lefty)
	if (self->lefty != 0.0f)
	{
		// ofs = 40;
		ofs = 40.0f;
		// else
		// ofs = -40;
	}
	else
	{
		ofs = -40.0f;
		// if(time > self.ltime)
	}
	if (G->time > self->ltime)
	{
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// self.ltime = time + 0.8;
		self.set (&qfields::ltime, G->time + 0.800000012f);
	}
	// newyaw = enemy_yaw + ofs;
	newyaw = G->enemy_yaw + ofs;
	// self.ideal_yaw = enemy_yaw;
	self.set (&qfields::ideal_yaw, G->enemy_yaw);
	// if(walkmove(newyaw, movedist))
	t0 = bi::walkmove (newyaw, G->movedist) != 0.0f;
	if (QI (t0))
	{
		// ChangeYaw();
		bi::ChangeYaw ();
		// return;
		return;
	}
	// self.lefty = 1 - self.lefty;
	self.set (&qfields::lefty, 1.0f - self->lefty);
	// self.ltime = time + 0.8;
	self.set (&qfields::ltime, G->time + 0.800000012f);
	// newyaw = enemy_yaw - ofs;
	newyaw = G->enemy_yaw - ofs;
	// self.ideal_yaw = enemy_yaw;
	self.set (&qfields::ideal_yaw, G->enemy_yaw);
	// walkmove(newyaw, movedist);
	bi::walkmove (newyaw, G->movedist);
	// ChangeYaw();
	bi::ChangeYaw ();
	// };
}

// ai.qc:1208
void ai_run (float dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: ai_run");
	QCPP_VM ();
	const FnFrame frame (fnum::ai_run);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float axis, selectedGate, angledelta, t0, t2;
	// if(self.vr_parry_stagger_until > time)
	if (E (G->self)->vr_parry_stagger_until > G->time)
	{
		// VR_Parry_Hold(self);
		qc::VR_Parry_Hold (G->self);
		// return;
		return;
	}
	// VR_Parry_Unsway(self); // (its stagger cut short: a knockdown, a grab)
	qc::VR_Parry_Unsway (G->self);
	// dist = VR_HitReact_Dist(dist); // VR: struck a moment ago: shorter steps (vr_hitreact.qc)
	dist = qc::VR_HitReact_Dist (game::self (), dist);
	// movedist = dist;
	G->movedist = dist;
	// self.vr_melee_begun = 0; // VR: running again, its melee attack (if any) is over (combat.qc VR_Parry)
	game::self ().set (&qfields::vr_melee_begun, 0.0f);
	// if(self.enemy.health <= 0 || VR_AG_Freed(self.enemy) || (self.charmed && (self.charmer == self.enemy)))
	t0 = E (E (G->self)->enemy)->health <= 0.0f || qc::VR_AG_Freed (Ent (QI (E (G->self)->enemy.bits ())));
	if (!QI (t0))
	{
		t1 = E (G->self)->charmed;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = E (G->self)->charmer == E (G->self)->enemy;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
		// if(self.charmed)
		if (E (G->self)->charmed != 0.0f)
		{
			// HuntCharmer();
			qc::HuntCharmer (game::self ());
			// return;
			return;
		}
		// if(self.oldenemy.health > 0 && !VR_AG_Freed(self.oldenemy))
		if (E (E (G->self)->oldenemy)->health > 0.0f && !qc::VR_AG_Freed (Ent (QI (E (G->self)->oldenemy.bits ()))))
		{
			// self.enemy = self.oldenemy;
			game::self ().set (&qfields::enemy, E (G->self)->oldenemy);
			// HuntTarget();
			qc::HuntTarget (game::self ());
			// else
			// if(self.movetarget)
		}
		else
		{
			if (E (G->self)->movetarget)
			{
				// self.th_walk();
				QCALLD (E (G->self)->th_walk);
				// return;
				return;
			}
			// self.th_stand();
			QCALLD (E (G->self)->th_stand);
			// return;
			return;
			// self.show_hostile = time + 1;        // wake up other monsters
		}
	}
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	// if(VR_EnemyShove_Check())
	t0 = qc::VR_EnemyShove_Check () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(vr_eshove_holdfire)
	if (G->vr_eshove_holdfire != 0.0f)
	{
		// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->enemy)->origin - E (G->self)->origin));
		// ChangeYaw();
		bi::ChangeYaw ();
		// return;
		return;
	}
	// float selectedGate = self.vr_ai_gate;
	selectedGate = E (G->self)->vr_ai_gate;
	// enemy_vis = visible(self.enemy);
	G->enemy_vis = qc::visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// if(selectedGate > 0 && !enemy_vis && self.attack_state == AS_MISSILE)
	t1 = !G->enemy_vis;
	t0 = (selectedGate > 0.0f) && t1;
	if (QI (t0))
	{
		t1 = E (G->self)->attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// self.attack_state = AS_STRAIGHT; // A pending remote attack lost its route before the animation began.
		game::self ().set (&qfields::attack_state, G->TRUE_);
	}
	// if(enemy_vis)
	if (G->enemy_vis != 0.0f)
	{
		// self.search_time = time + 5;
		t1 = QF (QCPP_ADDRESS (G->self, fld::search_time, 88552));
		QCPP_STOREP (QI (t1), QI (G->time + 5.0f));
	}
	// if(VR_Stealth_Lose(enemy_vis)) // QVR: lost him a while: Alert, to where it saw him last (vr_stealth.qc)
	t0 = qc::VR_Stealth_Lose (G->enemy_vis) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(coop && self.search_time < time && !self.charmed)
	t0 = G->coop != 0.0f;
	if (QI (t0))
	{
		t0 = E (G->self)->search_time < G->time;
	}
	t0 = G->coop && t0;
	if (QI (t0))
	{
		t1 = !E (G->self)->charmed;
	}
	if (t0 && t1)
	{
		// if(FindTarget ())
		t0 = qc::FindTarget () != 0.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// enemy_infront = infront(self.enemy);
	}
	G->enemy_infront = qc::infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// enemy_range = range(self.enemy);
	G->enemy_range = qc::range (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// enemy_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
	G->enemy_yaw = bi::vectoyaw (QV (OFS_RETURN) - E (G->self)->origin);
	// if(self.vr_ai_gate > 0 && enemy_vis && !VR_AI_PortalEligible())
	t0 = (E (G->self)->vr_ai_gate > 0.0f) && G->enemy_vis;
	if (QI (t0))
	{
		t1 = !qc::VR_AI_PortalEligible (game::self ());
	}
	if (t0 && t1)
	{
		// VR_Stealth_ChaseGate(dist);
		qc::VR_Stealth_ChaseGate (game::self (), dist);
		// return;
		return;
	}
	// if(self.th_turn)
	if (E (G->self)->th_turn)
	{
		// angledelta = fabs(self.angles_y - enemy_yaw);
		angledelta = qbi::fabs (E (G->self)->angles.y - G->enemy_yaw);
		// if(angledelta > MIN_ANGLE_DELTA)
		if (angledelta > G->MOVETYPE_BOUNCE_)
		{
			// self.th_turn();
			QCALLD (E (G->self)->th_turn);
			// return;
			return;
		}
		// if(self.attack_state == AS_MISSILE)
	}
	if (E (G->self)->attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ai_run_missile();
		qc::ai_run_missile ();
		// return;
		return;
	}
	// if(self.attack_state == AS_MELEE)
	if (E (G->self)->attack_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// ai_run_melee();
		qc::ai_run_melee ();
		// return;
		return;
	}
	// if(CheckAnyAttack ())
	t0 = qc::CheckAnyAttack () != 0.0f;
	if (QI (t0))
	{
		// return;              // beginning an attack
		return;
	}
	// if(self.vr_ai_gate > 0 && enemy_vis)
	if ((E (G->self)->vr_ai_gate > 0.0f) && G->enemy_vis)
	{
		// if(VR_NAV_Step(dist))
		t0 = qc::VR_NAV_Step (game::self (), dist) != 0.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// self.ideal_yaw = enemy_yaw;
		game::self ().set (&qfields::ideal_yaw, G->enemy_yaw);
		// ChangeYaw();
		bi::ChangeYaw ();
		// return;
		return;
	}
	// if(self.vr_ag && VR_AG_RangeMove(dist))
	t0 = E (G->self)->vr_ag;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_AG_RangeMove (game::self (), dist);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// if(self.vr_ag)
	if (E (G->self)->vr_ag != 0.0f)
	{
		// dist = dist * VR_AG_Speed();
		dist = dist * qc::VR_AG_Speed (game::self ());
		// movedist = dist;
		G->movedist = dist;
		if (qc::VR_AG_CloseIn (game::self (), dist))
		{
			return; // (its last step to you, shorter than its run's: ogrereach)
		}
	}
	// VR_Ogre_FriendStepOver(); // QVR: an ogre's sidestep for a clear shot over (vr_ogre_friends.qc)
	qc::VR_Ogre_FriendStepOver (game::self ());
	// if(self.attack_state == AS_SLIDING)
	if (E (G->self)->attack_state == G->VR_ATT_DAGGER_)
	{
		// ai_run_slide();
		qc::ai_run_slide (game::self ());
		// return;
		return;
	}
	// if(self.attack_state == AS_DODGING)
	if (E (G->self)->attack_state == G->AID_LAVA_NAILS_)
	{
		// ai_run_dodge();
		qc::ai_run_dodge (game::self ());
		// return;
		return;
	}
	// if(RUN_STRAIGHT && time > self.endtime)
	t0 = G->RUN_STRAIGHT_ != 0.0f;
	if (QI (t0))
	{
		t0 = G->time > E (G->self)->endtime;
	}
	if (G->RUN_STRAIGHT_ && t0)
	{
		// RUN_STRAIGHT = 0;
		G->RUN_STRAIGHT_ = 0.0f;
		// axis = walkmove(self.angles_y, movedist);
		axis = bi::walkmove (E (G->self)->angles.y, G->movedist);
		// if(!axis)
		if (QI (axis))
		{
			return;
		}
		// self.endtime = time + 3;
		game::self ().set (&qfields::endtime, G->time + 3.0f);
		// VR_AI_MoveToGoal (dist); // QVR: movetogoal, round the props in its way (vr_ai_props.qc)
		qc::VR_AI_MoveToGoal (game::self (), dist);
		// };
		return;
	}
	// VR_AI_MoveToGoal (dist); // QVR: movetogoal, round the props in its way (vr_ai_props.qc)
	qc::VR_AI_MoveToGoal (game::self (), dist);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void movetarget_f ()
{
	float* const qg = qcvm->globals;
	qc::movetarget_f (game::self ());
	QCPP_DONEG ();
}
void path_corner ()
{
	float* const qg = qcvm->globals;
	qc::path_corner (game::self ());
	QCPP_DONEG ();
}
void t_movetarget ()
{
	float* const qg = qcvm->globals;
	qc::t_movetarget ();
	QCPP_DONEG ();
}
void t_followtarget ()
{
	float* const qg = qcvm->globals;
	qc::t_followtarget ();
	QCPP_DONEG ();
}
void followtarget_f ()
{
	float* const qg = qcvm->globals;
	qc::followtarget_f (game::self ());
	QCPP_DONEG ();
}
void path_follow ()
{
	float* const qg = qcvm->globals;
	qc::path_follow (game::self ());
	QCPP_DONEG ();
}
void path_follow2 ()
{
	float* const qg = qcvm->globals;
	qc::path_follow2 (game::self ());
	QCPP_DONEG ();
}
void range ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::range (game::self (), Ent (I (OFS_PARM0)));
}
void VR_SightOfs ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_SightOfs (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void visible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::visible (game::self (), Ent (I (OFS_PARM0)));
}
void infront ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::infront (game::self (), Ent (I (OFS_PARM0)));
}
void UpdateCharmerGoal ()
{
	float* const qg = qcvm->globals;
	qc::UpdateCharmerGoal (game::self ());
	QCPP_DONEG ();
}
void HuntCharmer ()
{
	float* const qg = qcvm->globals;
	qc::HuntCharmer (game::self ());
	QCPP_DONEG ();
}
void FleeCharmer ()
{
	float* const qg = qcvm->globals;
	qc::FleeCharmer (game::self ());
	QCPP_DONEG ();
}
void StopHuntingCharmer ()
{
	float* const qg = qcvm->globals;
	qc::StopHuntingCharmer (game::self ());
	QCPP_DONEG ();
}
void HuntTarget ()
{
	float* const qg = qcvm->globals;
	qc::HuntTarget (game::self ());
	QCPP_DONEG ();
}
void SightSound ()
{
	float* const qg = qcvm->globals;
	qc::SightSound (game::self ());
	QCPP_DONEG ();
}
void FoundTarget ()
{
	float* const qg = qcvm->globals;
	qc::FoundTarget (game::self ());
	QCPP_DONEG ();
}
void FindTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::FindTarget ();
}
void ai_forward ()
{
	float* const qg = qcvm->globals;
	qc::ai_forward (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ai_back ()
{
	float* const qg = qcvm->globals;
	qc::ai_back (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ai_pain ()
{
	float* const qg = qcvm->globals;
	qc::ai_pain (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ai_painforward ()
{
	float* const qg = qcvm->globals;
	qc::ai_painforward (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ai_walk ()
{
	float* const qg = qcvm->globals;
	qc::ai_walk (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ai_stand ()
{
	float* const qg = qcvm->globals;
	qc::ai_stand ();
	QCPP_DONEG ();
}
void ai_turn ()
{
	float* const qg = qcvm->globals;
	qc::ai_turn ();
	QCPP_DONEG ();
}
void ai_turn_in_place ()
{
	float* const qg = qcvm->globals;
	qc::ai_turn_in_place (game::self ());
	QCPP_DONEG ();
}
void FacingIdeal ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::FacingIdeal (game::self ());
}
void CheckAnyAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::CheckAnyAttack ();
}
void ai_run_melee ()
{
	float* const qg = qcvm->globals;
	qc::ai_run_melee ();
	QCPP_DONEG ();
}
void ai_run_missile ()
{
	float* const qg = qcvm->globals;
	qc::ai_run_missile ();
	QCPP_DONEG ();
}
void ai_run_slide ()
{
	float* const qg = qcvm->globals;
	qc::ai_run_slide (game::self ());
	QCPP_DONEG ();
}
void ai_run_dodge ()
{
	float* const qg = qcvm->globals;
	qc::ai_run_dodge (game::self ());
	QCPP_DONEG ();
}
void ai_run ()
{
	float* const qg = qcvm->globals;
	qc::ai_run (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
