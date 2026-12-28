// orig_mon_enforcer.cpp -- the game code of QuakeC's orig_mon_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/orig_mon_enforcer.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int Laser_Touch = 5110;
constexpr int LaunchLaser = 5111;
constexpr int enforcer_fire = 5112;
constexpr int enf_stand1 = 5113;
constexpr int enf_stand2 = 5114;
constexpr int enf_stand3 = 5115;
constexpr int enf_stand4 = 5116;
constexpr int enf_stand5 = 5117;
constexpr int enf_stand6 = 5118;
constexpr int enf_stand7 = 5119;
constexpr int enf_walk1 = 5120;
constexpr int enf_walk2 = 5121;
constexpr int enf_walk3 = 5122;
constexpr int enf_walk4 = 5123;
constexpr int enf_walk5 = 5124;
constexpr int enf_walk6 = 5125;
constexpr int enf_walk7 = 5126;
constexpr int enf_walk8 = 5127;
constexpr int enf_walk9 = 5128;
constexpr int enf_walk10 = 5129;
constexpr int enf_walk11 = 5130;
constexpr int enf_walk12 = 5131;
constexpr int enf_walk13 = 5132;
constexpr int enf_walk14 = 5133;
constexpr int enf_walk15 = 5134;
constexpr int enf_walk16 = 5135;
constexpr int enf_run1 = 5136;
constexpr int enf_run2 = 5137;
constexpr int enf_run3 = 5138;
constexpr int enf_run4 = 5139;
constexpr int enf_run5 = 5140;
constexpr int enf_run6 = 5141;
constexpr int enf_run7 = 5142;
constexpr int enf_run8 = 5143;
constexpr int enf_atk1 = 5144;
constexpr int enf_atk2 = 5145;
constexpr int enf_atk3 = 5146;
constexpr int enf_atk4 = 5147;
constexpr int enf_atk5 = 5148;
constexpr int enf_atk6 = 5149;
constexpr int enf_atk7 = 5150;
constexpr int enf_atk8 = 5151;
constexpr int enf_atk9 = 5152;
constexpr int enf_atk10 = 5153;
constexpr int enf_atk11 = 5154;
constexpr int enf_atk12 = 5155;
constexpr int enf_atk13 = 5156;
constexpr int enf_atk14 = 5157;
constexpr int enf_shove1 = 5158;
constexpr int enf_shove2 = 5159;
constexpr int enf_shove3 = 5160;
constexpr int enf_shove4 = 5161;
constexpr int enf_shove5 = 5162;
constexpr int enf_shove6 = 5163;
constexpr int enf_paina1 = 5164;
constexpr int enf_paina2 = 5165;
constexpr int enf_paina3 = 5166;
constexpr int enf_paina4 = 5167;
constexpr int enf_painb1 = 5168;
constexpr int enf_painb2 = 5169;
constexpr int enf_painb3 = 5170;
constexpr int enf_painb4 = 5171;
constexpr int enf_painb5 = 5172;
constexpr int enf_painc1 = 5173;
constexpr int enf_painc2 = 5174;
constexpr int enf_painc3 = 5175;
constexpr int enf_painc4 = 5176;
constexpr int enf_painc5 = 5177;
constexpr int enf_painc6 = 5178;
constexpr int enf_painc7 = 5179;
constexpr int enf_painc8 = 5180;
constexpr int enf_paind1 = 5181;
constexpr int enf_paind2 = 5182;
constexpr int enf_paind3 = 5183;
constexpr int enf_paind4 = 5184;
constexpr int enf_paind5 = 5185;
constexpr int enf_paind6 = 5186;
constexpr int enf_paind7 = 5187;
constexpr int enf_paind8 = 5188;
constexpr int enf_paind9 = 5189;
constexpr int enf_paind10 = 5190;
constexpr int enf_paind11 = 5191;
constexpr int enf_paind12 = 5192;
constexpr int enf_paind13 = 5193;
constexpr int enf_paind14 = 5194;
constexpr int enf_paind15 = 5195;
constexpr int enf_paind16 = 5196;
constexpr int enf_paind17 = 5197;
constexpr int enf_paind18 = 5198;
constexpr int enf_paind19 = 5199;
constexpr int enf_pain = 5200;
constexpr int EnforcerDrop = 5201;
constexpr int enf_die1 = 5202;
constexpr int enf_die2 = 5203;
constexpr int enf_die3 = 5204;
constexpr int enf_die4 = 5205;
constexpr int enf_die5 = 5206;
constexpr int enf_die6 = 5207;
constexpr int enf_die7 = 5208;
constexpr int enf_die8 = 5209;
constexpr int enf_die9 = 5210;
constexpr int enf_die10 = 5211;
constexpr int enf_die11 = 5212;
constexpr int enf_die12 = 5213;
constexpr int enf_die13 = 5214;
constexpr int enf_die14 = 5215;
constexpr int enf_fdie1 = 5216;
constexpr int enf_fdie2 = 5217;
constexpr int enf_fdie3 = 5218;
constexpr int enf_fdie4 = 5219;
constexpr int enf_fdie5 = 5220;
constexpr int enf_fdie6 = 5221;
constexpr int enf_fdie7 = 5222;
constexpr int enf_fdie8 = 5223;
constexpr int enf_fdie9 = 5224;
constexpr int enf_fdie10 = 5225;
constexpr int enf_fdie11 = 5226;
constexpr int enf_die = 5227;
constexpr int monster_enforcer = 5228;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_laser {61957}; // "enforcer_laser"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_morph {53776}; // "monster_morph"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_enforcer_mdl {55470}; // "progs/enforcer.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_mega_mdl {53706}; // "progs/h_mega.mdl"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm shot_a_laser_met_s_health {61956}; // "shot: a laser met %s (health %g) at %v\n"
constexpr game::StrImm the_world {55813}; // "the world"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_enforcer.qc:45
void Laser_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Laser_Touch);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float dmg, ternary, t0;
	int ternary_77504;
	glm::vec3 org, v0, v1;
	// if(VR_OwnerSpared(other))
	t0 = qc::VR_OwnerSpared (game::self (), G->other) != 0.0f;
	if (QI (t0))
	{
		// return;        // don't explode on owner (QVR: unless through a teleporter)
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(!((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_SILENT))))
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_SILENT);
	}
	if (!(t0 && t1))
	{
		// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::enforcer_enfstop_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// org = self.origin - 8*normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	org = v0 - v1;
	// float dmg = self.vr_laser_damage ? self.vr_laser_damage : VR_RN_LaserDamage(); // VR: an enforcer's rifle's (vr_enemyguns.qc); else the ruleset's (15, Copper's
	if (E (G->self)->vr_laser_damage != 0.0f)
	{
		ternary = E (G->self)->vr_laser_damage;
	}
	else
	{
		ternary = qc::VR_RN_LaserDamage ();
	}
	dmg = ternary;
	// VR_Proj_Begin(QVR_PROJ_LASER, dmg);
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_LASER, dmg);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("shot: a laser met %s (health %g) at %v\n", other == world ? "the world" : other.classname,
		if (G->other == G->world)
		{
			ternary_77504 = qstr::the_world.id ();
		}
		else
		{
			ternary_77504 = E (G->other)->classname.id ();
			// other.health, self.origin));
		}
		bi::dprint (bi::sprintf (qstr::shot_a_laser_met_s_health, ternary_77504, E (G->other)->health, E (G->self)->origin));
	}
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// VR_HitBlood(other, org, self.velocity*0.2, 15);
		qc::VR_HitBlood (G->other, org, E (G->self)->velocity * 0.200000003f, 15.0f);
		// T_Damage(other, self, self.owner, dmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
		// else
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte(MSG_BROADCAST, TE_GUNSHOT);
		qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
		// WriteVec3(MSG_BROADCAST, org);
		qc::WriteVec3 (to::everyoneLossy (), org);
		// VR_Proj_End();
	}
	qc::VR_Proj_End ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// orig_mon_enforcer.qc:89
Ent LaunchLaser (Ent self, glm::vec3 org, glm::vec3 vec, float fixedSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LaunchLaser);
	int newmis;
	glm::vec3 v0;
	// if(self.classname == "monster_enforcer")
	if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		// sound(self, CHAN_WEAPON, "enforcer/enfire.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_WEAPON, qstr::enforcer_enfire_wav, 1.0f, qk::ATTN_NORM);
	}
	// vec = VR_AimCone_Bend(normalize(vec), VR_AIM_NARROW); // QVR: a monster's bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend (self, qbi::normalize (vec), qk::VR_AIM_NARROW);
	// newmis = spawn();
	newmis = bi::spawn ().ofs ();
	// newmis.owner = self;
	Ent (newmis).set (&qfields::owner, self);
	// VR_AI_Tag(newmis);
	qc::VR_AI_Tag (self, Ent (newmis));
	// newmis.movetype = MOVETYPE_FLYMISSILE; // shot-target collisions include mounted torches
	Ent (newmis).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// newmis.solid = SOLID_BBOX;
	Ent (newmis).set (&qfields::solid, qk::SOLID_BBOX);
	// newmis.effects = EF_DIMLIGHT;
	Ent (newmis).set (&qfields::effects, qk::EF_DIMLIGHT);
	// newmis.classname = "enforcer_laser";
	Ent (newmis).set (&qfields::classname, qstr::enforcer_laser);
	// setmodel(newmis, "progs/laser.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_laser_mdl);
	// setsize(newmis, '0 0 0', '0 0 0');
	bi::setsize (Ent (newmis), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(self.classname == "monster_morph")
	if (QCPP_SEQ (self->classname, qstr::monster_morph))
	{
		// if(!self.owner)
		if (!self->owner)
		{
			// newmis.skin = 1;
			Ent (newmis).set (&qfields::skin, 1.0f);
		}
		// setorigin(newmis, org);
	}
	bi::setorigin (Ent (newmis), org);
	// newmis.velocity = vec * max(100, cvar_hget(cvarh_vr_enforcer_laser_speed));
	v0 = vec * (fixedSpeed > 0.0f ? fixedSpeed : qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_enforcer_laser_speed)));
	Ent (newmis).set (&qfields::velocity, v0);
	// newmis.angles = vectoangles(newmis.velocity);
	Ent (newmis).set (&qfields::angles, bi::vectoangles (E (newmis)->velocity));
	// newmis.nextthink = time + 5;
	Ent (newmis).set (&qfields::nextthink, G->time + 5.0f);
	// newmis.think = SUB_Remove;
	Ent (newmis).set (&qfields::think, G->SUB_Remove);
	// newmis.touch = Laser_Touch;
	Ent (newmis).set (&qfields::touch, G->Laser_Touch);
	// VR_ShotPush_Launch(newmis, QVR_SHOTPUSH_NAIL); // VR: pushes the prop it hits or flies through
	qc::VR_ShotPush_Launch (Ent (newmis), qk::QVR_SHOTPUSH_NAIL);
	// return newmis;
	return Ent (newmis);
}

// orig_mon_enforcer.qc:132
void enforcer_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enforcer_fire);
	float t0;
	glm::vec3 org, v0;
	// if(VR_AimCone_Wait(enforcer_fire, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->enforcer_fire, qk::VR_AIM_NARROW) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// org = self.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
	v0 = self->origin + (G->v_forward * 30.0f);
	org = (v0 + (G->v_right * 8.5f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		return;
	}
	// LaunchLaser(org, VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	qc::LaunchLaser (self, org, QV (OFS_RETURN) - self->origin);
	// vr_agr_shots_enf = vr_agr_shots_enf + 1; // (the tests: vr_armedrepl_test.qc)
	G->vr_agr_shots_enf = G->vr_agr_shots_enf + 1.0f;
	// MG3_EnforcerAltLaser(org); // QVR: Dawn of the Machine's Bloody Nightmare: a second (vr_mg3_bn.qc)
	qc::MG3_EnforcerAltLaser (self, org);
	// weaponfired(self, -1); // VR: its rifle's muzzle flash (an enforcer's: vr_weaponfx.cpp)
	bi::weaponfired (self, -1.0f);
	// };
}

// orig_mon_enforcer.qc:158
static void enf_walk1_act (Ent)
{
	QCPP_VM ();
	// void()    enf_walk1    =[    $walk1 ,    enf_walk2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "enforcer/idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::enforcer_idle1_wav, 1.0f, qk::ATTN_IDLE);
	}
	// ai_walk(2);};
	qc::ai_walk (2.0f);
}

// orig_mon_enforcer.qc:178
static void enf_run1_act (Ent)
{
	QCPP_VM ();
	// void()    enf_run1    =[    $run1  ,    enf_run2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "enforcer/idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::enforcer_idle1_wav, 1.0f, qk::ATTN_IDLE);
	}
	// ai_run(18);};
	qc::ai_run (18.0f);
}

// orig_mon_enforcer.qc:256
void enf_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_pain);
	float r, t0;
	// r = random();
	r = qbi::random ();
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(MG3_ShrugsOff(200, damage))
	t0 = qc::MG3_ShrugsOff (200.0f, damage) != 0.0f;
	if (QI (t0))
	{
		// return; // QVR: Dawn of the Machine's skill 3 (vr_mg3_bn.qc)
		return;
	}
	// if(r < 0.5)
	if (r < 0.5f)
	{
		// sound(self, CHAN_VOICE, "enforcer/pain1.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::enforcer_pain1_wav, 1.0f, qk::ATTN_NORM);
		// else
		// sound(self, CHAN_VOICE, "enforcer/pain2.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::enforcer_pain2_wav, 1.0f, qk::ATTN_NORM);
		// if(r < 0.2)
	}
	if (r < 0.200000003f)
	{
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// enf_paina1();
		game::playFrame (G->enf_paina1);
		// };
		return;
	}
	// else if(r < 0.4)
	if (r < 0.400000006f)
	{
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// enf_painb1();
		game::playFrame (G->enf_painb1);
		// };
		return;
	}
	// else if(r < 0.7)
	if (r < 0.699999988f)
	{
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// enf_painc1();
		game::playFrame (G->enf_painc1);
		// };
		return;
	}
	// self.pain_finished = time + 2;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// enf_paind1();
	game::playFrame (G->enf_paind1);
	// };
}

// orig_mon_enforcer.qc:296
void EnforcerDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::EnforcerDrop);
	const Ent self = game::self ();
	int entPlayer, t0;
	// entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop ().ofs ();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(VR_AG_SoldierDrop())
	t0 = QI (qc::VR_AG_SoldierDrop (self) != 0.0f);
	if (t0)
	{
		// return; // VR: an armed enforcer's loot: its reserve's ammo (vr_armedgrunt.qc; its weapon fell as it died)
		return;
	}
	// self.ammo_cells = 5;
	self.set (&qfields::ammo_cells, 5.0f);
	// DropBackpack();
	qc::DropBackpack (self);
	// if(entPlayer != world && ShouldDropEnemyWpn(0.45))
	t0 = QI (entPlayer != G->world.ofs ());
	if (t0)
	{
		F (OFS_RETURN) = qc::ShouldDropEnemyWpn (0.449999988f);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_NAILGUN, 0.5))
		t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 6.0f, 0.5f));
		if (!t0)
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_NAILGUN, 0.5))
			t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 7.0f, 0.5f));
			if (!t0)
			{
				// if(!TryEnemyDrop(self, entPlayer, WID_LASER_CANNON, 0.5))
				t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 12.0f, 0.5f));
				if (!t0)
				{
					// if(!TryEnemyDrop(self, entPlayer, WID_LIGHTNING, 0.5))
					t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 11.0f, 0.5f));
					if (!t0)
					{
						// if(!TryEnemyDrop(self, entPlayer, WID_AXE, 0.5))
						t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 2.0f, 0.5f));
						if (!t0)
						{
							// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_SHOTGUN, 0.2))
							t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 5.0f, 0.200000003f));
							if (!t0)
							{
								// if(!TryEnemyDrop(self, entPlayer, WID_SHOTGUN, 0.2))
								t0 = QI (qc::TryEnemyDrop (G->self, Ent (entPlayer), 4.0f, 0.200000003f));
								if (!t0)
								{
								}
								// }
							}
						}
					}
				}
			}
		}
	}
}

// orig_mon_enforcer.qc:355
void enf_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die);
	const Ent self = game::self ();
	float t0;
	// if(!VR_AG_Dying())
	t0 = qc::VR_AG_Dying ();
	if (!QI (t0))
	{
		// VR_DropEnemyGun(WID_ENFRIFLE);
		qc::VR_DropEnemyGun (self, 16.0f);
	}
	// if(self.health < -35)
	if (self->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowHead ("progs/h_mega.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_mega_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// EnforcerDrop();
		qc::EnforcerDrop ();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "enforcer/death1.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::enforcer_death1_wav, 1.0f, qk::ATTN_NORM);
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// enf_die1();
		game::playFrame (G->enf_die1);
		// };
		return;
	}
	// enf_fdie1();
	game::playFrame (G->enf_fdie1);
	// };
}

/*QUAKED monster_enforcer (1 0 0) (-16 -16 -24) (16 16 40) Ambush

*/
// orig_mon_enforcer.qc:388
void monster_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_enforcer);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(VR_AGR_Replace(1)) return; // VR: its armed version in its place, its own rifle (vr_agrunt_repl: vr_armedrepl.qc)
	t0 = qc::VR_AGR_Replace (1.0f) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// precache_model2("progs/enforcer.mdl");
	bi::precache_model2 (qstr::progs_enforcer_mdl);
	// precache_model2("progs/h_mega.mdl");
	bi::precache_model2 (qstr::progs_h_mega_mdl);
	// precache_model2("progs/laser.mdl");
	bi::precache_model2 (qstr::progs_laser_mdl);
	// precache_sound2("enforcer/death1.wav");
	bi::precache_sound2 (qstr::enforcer_death1_wav);
	// precache_sound2("enforcer/enfire.wav");
	bi::precache_sound2 (qstr::enforcer_enfire_wav);
	// precache_sound2("enforcer/enfstop.wav");
	bi::precache_sound2 (qstr::enforcer_enfstop_wav);
	// precache_sound2("enforcer/idle1.wav");
	bi::precache_sound2 (qstr::enforcer_idle1_wav);
	// precache_sound2("enforcer/pain1.wav");
	bi::precache_sound2 (qstr::enforcer_pain1_wav);
	// precache_sound2("enforcer/pain2.wav");
	bi::precache_sound2 (qstr::enforcer_pain2_wav);
	// precache_sound2("enforcer/sight1.wav");
	bi::precache_sound2 (qstr::enforcer_sight1_wav);
	// precache_sound2("enforcer/sight2.wav");
	bi::precache_sound2 (qstr::enforcer_sight2_wav);
	// precache_sound2("enforcer/sight3.wav");
	bi::precache_sound2 (qstr::enforcer_sight3_wav);
	// precache_sound2("enforcer/sight4.wav");
	bi::precache_sound2 (qstr::enforcer_sight4_wav);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	}
	if ((t0 && t1) && !E (G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// self.th_stand = enf_stand1;
	game::self ().set (&qfields::th_stand, G->enf_stand1);
	// self.th_walk = enf_walk1;
	game::self ().set (&qfields::th_walk, G->enf_walk1);
	// self.th_run = enf_run1;
	game::self ().set (&qfields::th_run, G->enf_run1);
	// self.th_pain = enf_pain;
	game::self ().set (&qfields::th_pain, G->enf_pain);
	// self.th_die = enf_die;
	game::self ().set (&qfields::th_die, G->enf_die);
	// self.th_missile = enf_atk1;
	game::self ().set (&qfields::th_missile, G->enf_atk1);
	// self.th_vrshove = enf_shove1;
	game::self ().set (&qfields::th_vrshove, G->enf_shove1);
	// monster_add_to_counter();
	qc::monster_add_to_counter (game::self ());
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		// self.use = enforcer_start;
		game::self ().set (&qfields::use, G->enforcer_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "progs/enforcer.mdl");
	bi::setmodel (G->self, qstr::progs_enforcer_mdl);
	// setsize(self, '-14 -14 -24', '14 14 28');
	bi::setsize (G->self, glm::vec3 (-14.0f, -14.0f, -24.0f), glm::vec3 (14.0f, 14.0f, 28.0f));
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_enforcer, $paind7, enf_paind7); // VR: knocked down (vr_knockdown.qc): on a knee: paind7 on rises
	qc::VR_Knockdown_SetupOwn (game::self (), G->cvarh_vr_knockdown_chance_enforcer, 89.0f, G->enf_paind7);
	// walkmonster_start();
	qc::walkmonster_start (game::self ());
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_enforcer[] = {
	// orig_mon_enforcer.qc:150
	{fnum::enf_stand1, 0, fnum::enf_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::enf_stand2, 1, fnum::enf_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::enf_stand3, 2, fnum::enf_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::enf_stand4, 3, fnum::enf_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::enf_stand5, 4, fnum::enf_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::enf_stand6, 5, fnum::enf_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::enf_stand7, 6, fnum::enf_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand7

	// orig_mon_enforcer.qc:158
	{fnum::enf_walk1, 7, fnum::enf_walk2, enf_walk1_act}, // $walk1
	{fnum::enf_walk2, 8, fnum::enf_walk3, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk2
	{fnum::enf_walk3, 9, fnum::enf_walk4, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk3
	{fnum::enf_walk4, 10, fnum::enf_walk5, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk4
	{fnum::enf_walk5, 11, fnum::enf_walk6, [] (Ent) { qc::ai_walk (1.0f); }}, // $walk5
	{fnum::enf_walk6, 12, fnum::enf_walk7, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk6
	{fnum::enf_walk7, 13, fnum::enf_walk8, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk7
	{fnum::enf_walk8, 14, fnum::enf_walk9, [] (Ent) { qc::ai_walk (1.0f); }}, // $walk8
	{fnum::enf_walk9, 15, fnum::enf_walk10, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk9
	{fnum::enf_walk10, 16, fnum::enf_walk11, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk10
	{fnum::enf_walk11, 17, fnum::enf_walk12, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk11
	{fnum::enf_walk12, 18, fnum::enf_walk13, [] (Ent) { qc::ai_walk (1.0f); }}, // $walk12
	{fnum::enf_walk13, 19, fnum::enf_walk14, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk13
	{fnum::enf_walk14, 20, fnum::enf_walk15, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk14
	{fnum::enf_walk15, 21, fnum::enf_walk16, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk15
	{fnum::enf_walk16, 22, fnum::enf_walk1, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk16

	// orig_mon_enforcer.qc:178
	{fnum::enf_run1, 23, fnum::enf_run2, enf_run1_act}, // $run1
	{fnum::enf_run2, 24, fnum::enf_run3, [] (Ent) { qc::ai_run (14.0f); }}, // $run2
	{fnum::enf_run3, 25, fnum::enf_run4, [] (Ent) { qc::ai_run (7.0f); }}, // $run3
	{fnum::enf_run4, 26, fnum::enf_run5, [] (Ent) { qc::ai_run (12.0f); }}, // $run4
	{fnum::enf_run5, 27, fnum::enf_run6, [] (Ent) { qc::ai_run (14.0f); }}, // $run5
	{fnum::enf_run6, 28, fnum::enf_run7, [] (Ent) { qc::ai_run (14.0f); }}, // $run6
	{fnum::enf_run7, 29, fnum::enf_run8, [] (Ent) { qc::ai_run (7.0f); }}, // $run7
	{fnum::enf_run8, 30, fnum::enf_run1, [] (Ent) { qc::ai_run (11.0f); }}, // $run8

	// orig_mon_enforcer.qc:190
	{fnum::enf_atk1, 31, fnum::enf_atk2, [] (Ent self) { qc::ai_face (self); }}, // $attack1
	{fnum::enf_atk2, 32, fnum::enf_atk3, [] (Ent self) { qc::ai_face (self); }}, // $attack2
	{fnum::enf_atk3, 33, fnum::enf_atk4, [] (Ent self) { qc::ai_face (self); }}, // $attack3
	{fnum::enf_atk4, 34, fnum::enf_atk5, [] (Ent self) { qc::ai_face (self); }}, // $attack4
	{fnum::enf_atk5, 35, fnum::enf_atk6, [] (Ent self) { qc::ai_face (self); }}, // $attack5
	{fnum::enf_atk6, 36, fnum::enf_atk7, [] (Ent self) { qc::enforcer_fire (self); }}, // $attack6
	{fnum::enf_atk7, 37, fnum::enf_atk8, [] (Ent self) { qc::ai_face (self); }}, // $attack7
	{fnum::enf_atk8, 38, fnum::enf_atk9, [] (Ent self) { qc::ai_face (self); }}, // $attack8
	{fnum::enf_atk9, 35, fnum::enf_atk10, [] (Ent self) { qc::ai_face (self); }}, // $attack5
	{fnum::enf_atk10, 36, fnum::enf_atk11, [] (Ent self) { qc::enforcer_fire (self); }}, // $attack6
	{fnum::enf_atk11, 37, fnum::enf_atk12, [] (Ent self) { qc::ai_face (self); }}, // $attack7
	{fnum::enf_atk12, 38, fnum::enf_atk13, [] (Ent self) { qc::ai_face (self); }}, // $attack8
	{fnum::enf_atk13, 39, fnum::enf_atk14, [] (Ent self) { qc::ai_face (self); }}, // $attack9
	{fnum::enf_atk14, 40, fnum::enf_run1, [] (Ent self) { QCPP_VM (); qc::ai_face (self); qc::SUB_CheckRefire (self, G->enf_atk1); }}, // $attack10

	// orig_mon_enforcer.qc:208
	{fnum::enf_shove1, 102, fnum::enf_shove2, [] (Ent self) { qc::ai_face (self); }}, // $shove1
	{fnum::enf_shove2, 103, fnum::enf_shove3, [] (Ent self) { qc::ai_face (self); }}, // $shove2
	{fnum::enf_shove3, 104, fnum::enf_shove4, [] (Ent self) { qc::ai_face (self); }}, // $shove3
	{fnum::enf_shove4, 105, fnum::enf_shove5, [] (Ent) { qc::VR_EnemyShove_Hit (); }}, // $shove4
	{fnum::enf_shove5, 106, fnum::enf_shove6}, // $shove5
	{fnum::enf_shove6, 107, fnum::enf_run1}, // $shove6

	// orig_mon_enforcer.qc:215
	{fnum::enf_paina1, 66, fnum::enf_paina2}, // $paina1
	{fnum::enf_paina2, 67, fnum::enf_paina3}, // $paina2
	{fnum::enf_paina3, 68, fnum::enf_paina4}, // $paina3
	{fnum::enf_paina4, 69, fnum::enf_run1}, // $paina4

	// orig_mon_enforcer.qc:220
	{fnum::enf_painb1, 70, fnum::enf_painb2}, // $painb1
	{fnum::enf_painb2, 71, fnum::enf_painb3}, // $painb2
	{fnum::enf_painb3, 72, fnum::enf_painb4}, // $painb3
	{fnum::enf_painb4, 73, fnum::enf_painb5}, // $painb4
	{fnum::enf_painb5, 74, fnum::enf_run1}, // $painb5

	// orig_mon_enforcer.qc:226
	{fnum::enf_painc1, 75, fnum::enf_painc2}, // $painc1
	{fnum::enf_painc2, 76, fnum::enf_painc3}, // $painc2
	{fnum::enf_painc3, 77, fnum::enf_painc4}, // $painc3
	{fnum::enf_painc4, 78, fnum::enf_painc5}, // $painc4
	{fnum::enf_painc5, 79, fnum::enf_painc6}, // $painc5
	{fnum::enf_painc6, 80, fnum::enf_painc7}, // $painc6
	{fnum::enf_painc7, 81, fnum::enf_painc8}, // $painc7
	{fnum::enf_painc8, 82, fnum::enf_run1}, // $painc8

	// orig_mon_enforcer.qc:235
	{fnum::enf_paind1, 83, fnum::enf_paind2}, // $paind1
	{fnum::enf_paind2, 84, fnum::enf_paind3}, // $paind2
	{fnum::enf_paind3, 85, fnum::enf_paind4}, // $paind3
	{fnum::enf_paind4, 86, fnum::enf_paind5, [] (Ent self) { qc::ai_painforward (self, 2.0f); }}, // $paind4
	{fnum::enf_paind5, 87, fnum::enf_paind6, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $paind5
	{fnum::enf_paind6, 88, fnum::enf_paind7}, // $paind6
	{fnum::enf_paind7, 89, fnum::enf_paind8}, // $paind7
	{fnum::enf_paind8, 90, fnum::enf_paind9}, // $paind8
	{fnum::enf_paind9, 91, fnum::enf_paind10}, // $paind9
	{fnum::enf_paind10, 92, fnum::enf_paind11}, // $paind10
	{fnum::enf_paind11, 93, fnum::enf_paind12, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $paind11
	{fnum::enf_paind12, 94, fnum::enf_paind13, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $paind12
	{fnum::enf_paind13, 95, fnum::enf_paind14, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $paind13
	{fnum::enf_paind14, 96, fnum::enf_paind15}, // $paind14
	{fnum::enf_paind15, 97, fnum::enf_paind16}, // $paind15
	{fnum::enf_paind16, 98, fnum::enf_paind17, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paind16
	{fnum::enf_paind17, 99, fnum::enf_paind18, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paind17
	{fnum::enf_paind18, 100, fnum::enf_paind19}, // $paind18
	{fnum::enf_paind19, 101, fnum::enf_run1}, // $paind19

	// orig_mon_enforcer.qc:322
	{fnum::enf_die1, 41, fnum::enf_die2}, // $death1
	{fnum::enf_die2, 42, fnum::enf_die3}, // $death2
	{fnum::enf_die3, 43, fnum::enf_die4, [] (Ent) { qc::EnforcerDrop (); }}, // $death3
	{fnum::enf_die4, 44, fnum::enf_die5, [] (Ent self) { qc::ai_forward (self, 14.0f); }}, // $death4
	{fnum::enf_die5, 45, fnum::enf_die6, [] (Ent self) { qc::ai_forward (self, 2.0f); }}, // $death5
	{fnum::enf_die6, 46, fnum::enf_die7}, // $death6
	{fnum::enf_die7, 47, fnum::enf_die8}, // $death7
	{fnum::enf_die8, 48, fnum::enf_die9}, // $death8
	{fnum::enf_die9, 49, fnum::enf_die10, [] (Ent self) { qc::ai_forward (self, 3.0f); }}, // $death9
	{fnum::enf_die10, 50, fnum::enf_die11, [] (Ent self) { qc::ai_forward (self, 5.0f); }}, // $death10
	{fnum::enf_die11, 51, fnum::enf_die12, [] (Ent self) { qc::ai_forward (self, 5.0f); }}, // $death11
	{fnum::enf_die12, 52, fnum::enf_die13, [] (Ent self) { qc::ai_forward (self, 5.0f); }}, // $death12
	{fnum::enf_die13, 53, fnum::enf_die14}, // $death13
	{fnum::enf_die14, 54, fnum::enf_die14, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death14

	// orig_mon_enforcer.qc:338
	{fnum::enf_fdie1, 55, fnum::enf_fdie2}, // $fdeath1
	{fnum::enf_fdie2, 56, fnum::enf_fdie3}, // $fdeath2
	{fnum::enf_fdie3, 57, fnum::enf_fdie4, [] (Ent) { qc::EnforcerDrop (); }}, // $fdeath3
	{fnum::enf_fdie4, 58, fnum::enf_fdie5}, // $fdeath4
	{fnum::enf_fdie5, 59, fnum::enf_fdie6}, // $fdeath5
	{fnum::enf_fdie6, 60, fnum::enf_fdie7}, // $fdeath6
	{fnum::enf_fdie7, 61, fnum::enf_fdie8}, // $fdeath7
	{fnum::enf_fdie8, 62, fnum::enf_fdie9}, // $fdeath8
	{fnum::enf_fdie9, 63, fnum::enf_fdie10}, // $fdeath9
	{fnum::enf_fdie10, 64, fnum::enf_fdie11}, // $fdeath10
	{fnum::enf_fdie11, 65, fnum::enf_fdie11, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $fdeath11
};
// clang-format on
extern const game::FrameTable orig_mon_enforcer_frames {frames_orig_mon_enforcer, (int)Q_COUNTOF (frames_orig_mon_enforcer)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void Laser_Touch ()
{
	float* const qg = qcvm->globals;
	qc::Laser_Touch ();
	QCPP_DONEG ();
}
void LaunchLaser ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::LaunchLaser (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void enforcer_fire ()
{
	float* const qg = qcvm->globals;
	qc::enforcer_fire (game::self ());
	QCPP_DONEG ();
}
void enf_pain ()
{
	float* const qg = qcvm->globals;
	qc::enf_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void EnforcerDrop ()
{
	float* const qg = qcvm->globals;
	qc::EnforcerDrop ();
	QCPP_DONEG ();
}
void enf_die ()
{
	float* const qg = qcvm->globals;
	qc::enf_die ();
	QCPP_DONEG ();
}
void monster_enforcer ()
{
	float* const qg = qcvm->globals;
	qc::monster_enforcer ();
	QCPP_DONEG ();
}
} // namespace qct
