// orig_mon_enforcer.cpp -- the game code of QuakeC's orig_mon_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_SKY_)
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
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (!(t0 && t1))
	{
		// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
		qc::sound (G->self, G->TRUE_, qstr::enforcer_enfstop_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
	qc::VR_Proj_Begin (game::self (), G->VR_ATT_DAGGER_, dmg);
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
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_GUNSHOT);
		qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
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
		qc::sound (self, G->TRUE_, qstr::enforcer_enfire_wav, 1.0f, G->TRUE_);
	}
	// vec = VR_AimCone_Bend(normalize(vec), VR_AIM_NARROW); // QVR: a monster's bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend (self, qbi::normalize (vec), G->TRUE_);
	// newmis = spawn();
	newmis = bi::spawn ().ofs ();
	// newmis.owner = self;
	Ent (newmis).set (&qfields::owner, self);
	// VR_AI_Tag(newmis);
	qc::VR_AI_Tag (self, Ent (newmis));
	// newmis.movetype = MOVETYPE_FLYMISSILE; // shot-target collisions include mounted torches
	Ent (newmis).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// newmis.solid = SOLID_BBOX;
	Ent (newmis).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// newmis.effects = EF_DIMLIGHT;
	Ent (newmis).set (&qfields::effects, G->FL_CLIENT_);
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
	qc::VR_ShotPush_Launch (Ent (newmis), G->VR_ATT_DAGGER_);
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
	t0 = qc::VR_AimCone_Wait (self, G->enforcer_fire, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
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

// orig_mon_enforcer.qc:150
void enf_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_stand1);
	// void()    enf_stand1    =[    $stand1,    enf_stand2    ] {ai_stand();};
	game::self ().state (0.0f, G->enf_stand2);
	qc::ai_stand ();
}

// orig_mon_enforcer.qc:151
void enf_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_stand2);
	// void()    enf_stand2    =[    $stand2,    enf_stand3    ] {ai_stand();};
	game::self ().state (1.0f, G->enf_stand3);
	qc::ai_stand ();
}

// orig_mon_enforcer.qc:152
void enf_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_stand3);
	// void()    enf_stand3    =[    $stand3,    enf_stand4    ] {ai_stand();};
	game::self ().state (2.0f, G->enf_stand4);
	qc::ai_stand ();
}

// orig_mon_enforcer.qc:153
void enf_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_stand4);
	// void()    enf_stand4    =[    $stand4,    enf_stand5    ] {ai_stand();};
	game::self ().state (3.0f, G->enf_stand5);
	qc::ai_stand ();
}

// orig_mon_enforcer.qc:154
void enf_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_stand5);
	// void()    enf_stand5    =[    $stand5,    enf_stand6    ] {ai_stand();};
	game::self ().state (4.0f, G->enf_stand6);
	qc::ai_stand ();
}

// orig_mon_enforcer.qc:155
void enf_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_stand6);
	// void()    enf_stand6    =[    $stand6,    enf_stand7    ] {ai_stand();};
	game::self ().state (5.0f, G->enf_stand7);
	qc::ai_stand ();
}

// orig_mon_enforcer.qc:156
void enf_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_stand7);
	// void()    enf_stand7    =[    $stand7,    enf_stand1    ] {ai_stand();};
	game::self ().state (6.0f, G->enf_stand1);
	qc::ai_stand ();
}

// orig_mon_enforcer.qc:158
void enf_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk1);
	bool t0;
	// void()    enf_walk1    =[    $walk1 ,    enf_walk2    ] {
	game::self ().state (7.0f, G->enf_walk2);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "enforcer/idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::enforcer_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(2);};
	qc::ai_walk (2.0f);
}

// orig_mon_enforcer.qc:162
void enf_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk2);
	// void()    enf_walk2    =[    $walk2 ,    enf_walk3    ] {ai_walk(4);};
	game::self ().state (8.0f, G->enf_walk3);
	qc::ai_walk (4.0f);
}

// orig_mon_enforcer.qc:163
void enf_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk3);
	// void()    enf_walk3    =[    $walk3 ,    enf_walk4    ] {ai_walk(4);};
	game::self ().state (9.0f, G->enf_walk4);
	qc::ai_walk (4.0f);
}

// orig_mon_enforcer.qc:164
void enf_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk4);
	// void()    enf_walk4    =[    $walk4 ,    enf_walk5    ] {ai_walk(3);};
	game::self ().state (10.0f, G->enf_walk5);
	qc::ai_walk (3.0f);
}

// orig_mon_enforcer.qc:165
void enf_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk5);
	// void()    enf_walk5    =[    $walk5 ,    enf_walk6    ] {ai_walk(1);};
	game::self ().state (11.0f, G->enf_walk6);
	qc::ai_walk (1.0f);
}

// orig_mon_enforcer.qc:166
void enf_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk6);
	// void()    enf_walk6    =[    $walk6 ,    enf_walk7    ] {ai_walk(2);};
	game::self ().state (12.0f, G->enf_walk7);
	qc::ai_walk (2.0f);
}

// orig_mon_enforcer.qc:167
void enf_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk7);
	// void()    enf_walk7    =[    $walk7 ,    enf_walk8    ] {ai_walk(2);};
	game::self ().state (13.0f, G->enf_walk8);
	qc::ai_walk (2.0f);
}

// orig_mon_enforcer.qc:168
void enf_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk8);
	// void()    enf_walk8    =[    $walk8 ,    enf_walk9    ] {ai_walk(1);};
	game::self ().state (14.0f, G->enf_walk9);
	qc::ai_walk (1.0f);
}

// orig_mon_enforcer.qc:169
void enf_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk9);
	// void()    enf_walk9    =[    $walk9 ,    enf_walk10    ] {ai_walk(2);};
	game::self ().state (15.0f, G->enf_walk10);
	qc::ai_walk (2.0f);
}

// orig_mon_enforcer.qc:170
void enf_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk10);
	// void()    enf_walk10    =[    $walk10,    enf_walk11    ] {ai_walk(4);};
	game::self ().state (16.0f, G->enf_walk11);
	qc::ai_walk (4.0f);
}

// orig_mon_enforcer.qc:171
void enf_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk11);
	// void()    enf_walk11    =[    $walk11,    enf_walk12    ] {ai_walk(4);};
	game::self ().state (17.0f, G->enf_walk12);
	qc::ai_walk (4.0f);
}

// orig_mon_enforcer.qc:172
void enf_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk12);
	// void()    enf_walk12    =[    $walk12,    enf_walk13    ] {ai_walk(1);};
	game::self ().state (18.0f, G->enf_walk13);
	qc::ai_walk (1.0f);
}

// orig_mon_enforcer.qc:173
void enf_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk13);
	// void()    enf_walk13    =[    $walk13,    enf_walk14    ] {ai_walk(2);};
	game::self ().state (19.0f, G->enf_walk14);
	qc::ai_walk (2.0f);
}

// orig_mon_enforcer.qc:174
void enf_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk14);
	// void()    enf_walk14    =[    $walk14,    enf_walk15    ] {ai_walk(3);};
	game::self ().state (20.0f, G->enf_walk15);
	qc::ai_walk (3.0f);
}

// orig_mon_enforcer.qc:175
void enf_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk15);
	// void()    enf_walk15    =[    $walk15,    enf_walk16    ] {ai_walk(4);};
	game::self ().state (21.0f, G->enf_walk16);
	qc::ai_walk (4.0f);
}

// orig_mon_enforcer.qc:176
void enf_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_walk16);
	// void()    enf_walk16    =[    $walk16,    enf_walk1    ] {ai_walk(2);};
	game::self ().state (22.0f, G->enf_walk1);
	qc::ai_walk (2.0f);
}

// orig_mon_enforcer.qc:178
void enf_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_run1);
	bool t0;
	// void()    enf_run1    =[    $run1  ,    enf_run2    ] {
	game::self ().state (23.0f, G->enf_run2);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "enforcer/idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::enforcer_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(18);};
	qc::ai_run (18.0f);
}

// orig_mon_enforcer.qc:182
void enf_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_run2);
	// void()    enf_run2    =[    $run2  ,    enf_run3    ] {ai_run(14);};
	game::self ().state (24.0f, G->enf_run3);
	qc::ai_run (14.0f);
}

// orig_mon_enforcer.qc:183
void enf_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_run3);
	// void()    enf_run3    =[    $run3  ,    enf_run4    ] {ai_run(7);};
	game::self ().state (25.0f, G->enf_run4);
	qc::ai_run (7.0f);
}

// orig_mon_enforcer.qc:184
void enf_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_run4);
	// void()    enf_run4    =[    $run4  ,    enf_run5    ] {ai_run(12);};
	game::self ().state (26.0f, G->enf_run5);
	qc::ai_run (12.0f);
}

// orig_mon_enforcer.qc:185
void enf_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_run5);
	// void()    enf_run5    =[    $run5  ,    enf_run6    ] {ai_run(14);};
	game::self ().state (27.0f, G->enf_run6);
	qc::ai_run (14.0f);
}

// orig_mon_enforcer.qc:186
void enf_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_run6);
	// void()    enf_run6    =[    $run6  ,    enf_run7    ] {ai_run(14);};
	game::self ().state (28.0f, G->enf_run7);
	qc::ai_run (14.0f);
}

// orig_mon_enforcer.qc:187
void enf_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_run7);
	// void()    enf_run7    =[    $run7  ,    enf_run8    ] {ai_run(7);};
	game::self ().state (29.0f, G->enf_run8);
	qc::ai_run (7.0f);
}

// orig_mon_enforcer.qc:188
void enf_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_run8);
	// void()    enf_run8    =[    $run8  ,    enf_run1    ] {ai_run(11);};
	game::self ().state (30.0f, G->enf_run1);
	qc::ai_run (11.0f);
}

// orig_mon_enforcer.qc:190
void enf_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk1);
	// void()    enf_atk1    =[    $attack1,    enf_atk2    ] {ai_face();};
	self.state (31.0f, G->enf_atk2);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:191
void enf_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk2);
	// void()    enf_atk2    =[    $attack2,    enf_atk3    ] {ai_face();};
	self.state (32.0f, G->enf_atk3);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:192
void enf_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk3);
	// void()    enf_atk3    =[    $attack3,    enf_atk4    ] {ai_face();};
	self.state (33.0f, G->enf_atk4);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:193
void enf_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk4);
	// void()    enf_atk4    =[    $attack4,    enf_atk5    ] {ai_face();};
	self.state (34.0f, G->enf_atk5);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:194
void enf_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk5);
	// void()    enf_atk5    =[    $attack5,    enf_atk6    ] {ai_face();};
	self.state (35.0f, G->enf_atk6);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:195
void enf_atk6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk6);
	// void()    enf_atk6    =[    $attack6,    enf_atk7    ] {enforcer_fire();};
	self.state (36.0f, G->enf_atk7);
	qc::enforcer_fire (self);
}

// orig_mon_enforcer.qc:196
void enf_atk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk7);
	// void()    enf_atk7    =[    $attack7,    enf_atk8    ] {ai_face();};
	self.state (37.0f, G->enf_atk8);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:197
void enf_atk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk8);
	// void()    enf_atk8    =[    $attack8,    enf_atk9    ] {ai_face();};
	self.state (38.0f, G->enf_atk9);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:198
void enf_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk9);
	// void()    enf_atk9    =[    $attack5,    enf_atk10    ] {ai_face();};
	self.state (35.0f, G->enf_atk10);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:199
void enf_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk10);
	// void()    enf_atk10    =[    $attack6,    enf_atk11    ] {enforcer_fire();};
	self.state (36.0f, G->enf_atk11);
	qc::enforcer_fire (self);
}

// orig_mon_enforcer.qc:200
void enf_atk11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk11);
	// void()    enf_atk11    =[    $attack7,    enf_atk12    ] {ai_face();};
	self.state (37.0f, G->enf_atk12);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:201
void enf_atk12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk12);
	// void()    enf_atk12    =[    $attack8,    enf_atk13    ] {ai_face();};
	self.state (38.0f, G->enf_atk13);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:202
void enf_atk13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk13);
	// void()    enf_atk13    =[    $attack9,    enf_atk14    ] {ai_face();};
	self.state (39.0f, G->enf_atk14);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:203
void enf_atk14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_atk14);
	// void()    enf_atk14    =[    $attack10,    enf_run1    ] {ai_face();
	self.state (40.0f, G->enf_run1);
	qc::ai_face (self);
	// SUB_CheckRefire (enf_atk1);
	qc::SUB_CheckRefire (self, G->enf_atk1);
	// };
}

// orig_mon_enforcer.qc:208
void enf_shove1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_shove1);
	// void()    enf_shove1    =[    $shove1,    enf_shove2    ] {ai_face();};
	self.state (102.0f, G->enf_shove2);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:209
void enf_shove2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_shove2);
	// void()    enf_shove2    =[    $shove2,    enf_shove3    ] {ai_face();};
	self.state (103.0f, G->enf_shove3);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:210
void enf_shove3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_shove3);
	// void()    enf_shove3    =[    $shove3,    enf_shove4    ] {ai_face();};
	self.state (104.0f, G->enf_shove4);
	qc::ai_face (self);
}

// orig_mon_enforcer.qc:211
void enf_shove4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_shove4);
	// void()    enf_shove4    =[    $shove4,    enf_shove5    ] {VR_EnemyShove_Hit();};
	game::self ().state (105.0f, G->enf_shove5);
	qc::VR_EnemyShove_Hit ();
}

// orig_mon_enforcer.qc:212
void enf_shove5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_shove5);
	// void()    enf_shove5    =[    $shove5,    enf_shove6    ] {};
	game::self ().state (106.0f, G->enf_shove6);
}

// orig_mon_enforcer.qc:213
void enf_shove6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_shove6);
	// void()    enf_shove6    =[    $shove6,    enf_run1    ] {};
	game::self ().state (107.0f, G->enf_run1);
}

// orig_mon_enforcer.qc:215
void enf_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paina1);
	// void()    enf_paina1    =[    $paina1,    enf_paina2    ] {};
	game::self ().state (66.0f, G->enf_paina2);
}

// orig_mon_enforcer.qc:216
void enf_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paina2);
	// void()    enf_paina2    =[    $paina2,    enf_paina3    ] {};
	game::self ().state (67.0f, G->enf_paina3);
}

// orig_mon_enforcer.qc:217
void enf_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paina3);
	// void()    enf_paina3    =[    $paina3,    enf_paina4    ] {};
	game::self ().state (68.0f, G->enf_paina4);
}

// orig_mon_enforcer.qc:218
void enf_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paina4);
	// void()    enf_paina4    =[    $paina4,    enf_run1    ] {};
	game::self ().state (69.0f, G->enf_run1);
}

// orig_mon_enforcer.qc:220
void enf_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painb1);
	// void()    enf_painb1    =[    $painb1,    enf_painb2    ] {};
	game::self ().state (70.0f, G->enf_painb2);
}

// orig_mon_enforcer.qc:221
void enf_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painb2);
	// void()    enf_painb2    =[    $painb2,    enf_painb3    ] {};
	game::self ().state (71.0f, G->enf_painb3);
}

// orig_mon_enforcer.qc:222
void enf_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painb3);
	// void()    enf_painb3    =[    $painb3,    enf_painb4    ] {};
	game::self ().state (72.0f, G->enf_painb4);
}

// orig_mon_enforcer.qc:223
void enf_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painb4);
	// void()    enf_painb4    =[    $painb4,    enf_painb5    ] {};
	game::self ().state (73.0f, G->enf_painb5);
}

// orig_mon_enforcer.qc:224
void enf_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painb5);
	// void()    enf_painb5    =[    $painb5,    enf_run1    ] {};
	game::self ().state (74.0f, G->enf_run1);
}

// orig_mon_enforcer.qc:226
void enf_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painc1);
	// void()    enf_painc1    =[    $painc1,    enf_painc2    ] {};
	game::self ().state (75.0f, G->enf_painc2);
}

// orig_mon_enforcer.qc:227
void enf_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painc2);
	// void()    enf_painc2    =[    $painc2,    enf_painc3    ] {};
	game::self ().state (76.0f, G->enf_painc3);
}

// orig_mon_enforcer.qc:228
void enf_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painc3);
	// void()    enf_painc3    =[    $painc3,    enf_painc4    ] {};
	game::self ().state (77.0f, G->enf_painc4);
}

// orig_mon_enforcer.qc:229
void enf_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painc4);
	// void()    enf_painc4    =[    $painc4,    enf_painc5    ] {};
	game::self ().state (78.0f, G->enf_painc5);
}

// orig_mon_enforcer.qc:230
void enf_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painc5);
	// void()    enf_painc5    =[    $painc5,    enf_painc6    ] {};
	game::self ().state (79.0f, G->enf_painc6);
}

// orig_mon_enforcer.qc:231
void enf_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painc6);
	// void()    enf_painc6    =[    $painc6,    enf_painc7    ] {};
	game::self ().state (80.0f, G->enf_painc7);
}

// orig_mon_enforcer.qc:232
void enf_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painc7);
	// void()    enf_painc7    =[    $painc7,    enf_painc8    ] {};
	game::self ().state (81.0f, G->enf_painc8);
}

// orig_mon_enforcer.qc:233
void enf_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_painc8);
	// void()    enf_painc8    =[    $painc8,    enf_run1    ] {};
	game::self ().state (82.0f, G->enf_run1);
}

// orig_mon_enforcer.qc:235
void enf_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind1);
	// void()    enf_paind1    =[    $paind1,    enf_paind2    ] {};
	game::self ().state (83.0f, G->enf_paind2);
}

// orig_mon_enforcer.qc:236
void enf_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind2);
	// void()    enf_paind2    =[    $paind2,    enf_paind3    ] {};
	game::self ().state (84.0f, G->enf_paind3);
}

// orig_mon_enforcer.qc:237
void enf_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind3);
	// void()    enf_paind3    =[    $paind3,    enf_paind4    ] {};
	game::self ().state (85.0f, G->enf_paind4);
}

// orig_mon_enforcer.qc:238
void enf_paind4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind4);
	// void()    enf_paind4    =[    $paind4,    enf_paind5    ] {ai_painforward(2);};
	self.state (86.0f, G->enf_paind5);
	qc::ai_painforward (self, 2.0f);
}

// orig_mon_enforcer.qc:239
void enf_paind5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind5);
	// void()    enf_paind5    =[    $paind5,    enf_paind6    ] {ai_painforward(1);};
	self.state (87.0f, G->enf_paind6);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_enforcer.qc:240
void enf_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind6);
	// void()    enf_paind6    =[    $paind6,    enf_paind7    ] {};
	game::self ().state (88.0f, G->enf_paind7);
}

// orig_mon_enforcer.qc:241
void enf_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind7);
	// void()    enf_paind7    =[    $paind7,    enf_paind8    ] {};
	game::self ().state (89.0f, G->enf_paind8);
}

// orig_mon_enforcer.qc:242
void enf_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind8);
	// void()    enf_paind8    =[    $paind8,    enf_paind9    ] {};
	game::self ().state (90.0f, G->enf_paind9);
}

// orig_mon_enforcer.qc:243
void enf_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind9);
	// void()    enf_paind9    =[    $paind9,    enf_paind10    ] {};
	game::self ().state (91.0f, G->enf_paind10);
}

// orig_mon_enforcer.qc:244
void enf_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind10);
	// void()    enf_paind10    =[    $paind10,    enf_paind11    ] {};
	game::self ().state (92.0f, G->enf_paind11);
}

// orig_mon_enforcer.qc:245
void enf_paind11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind11);
	// void()    enf_paind11    =[    $paind11,    enf_paind12    ] {ai_painforward(1);};
	self.state (93.0f, G->enf_paind12);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_enforcer.qc:246
void enf_paind12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind12);
	// void()    enf_paind12    =[    $paind12,    enf_paind13    ] {ai_painforward(1);};
	self.state (94.0f, G->enf_paind13);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_enforcer.qc:247
void enf_paind13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind13);
	// void()    enf_paind13    =[    $paind13,    enf_paind14    ] {ai_painforward(1);};
	self.state (95.0f, G->enf_paind14);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_enforcer.qc:248
void enf_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind14);
	// void()    enf_paind14    =[    $paind14,    enf_paind15    ] {};
	game::self ().state (96.0f, G->enf_paind15);
}

// orig_mon_enforcer.qc:249
void enf_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind15);
	// void()    enf_paind15    =[    $paind15,    enf_paind16    ] {};
	game::self ().state (97.0f, G->enf_paind16);
}

// orig_mon_enforcer.qc:250
void enf_paind16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind16);
	// void()    enf_paind16    =[    $paind16,    enf_paind17    ] {ai_pain(1);};
	self.state (98.0f, G->enf_paind17);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_enforcer.qc:251
void enf_paind17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind17);
	// void()    enf_paind17    =[    $paind17,    enf_paind18    ] {ai_pain(1);};
	self.state (99.0f, G->enf_paind18);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_enforcer.qc:252
void enf_paind18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind18);
	// void()    enf_paind18    =[    $paind18,    enf_paind19    ] {};
	game::self ().state (100.0f, G->enf_paind19);
}

// orig_mon_enforcer.qc:253
void enf_paind19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_paind19);
	// void()    enf_paind19    =[    $paind19,    enf_run1    ] {};
	game::self ().state (101.0f, G->enf_run1);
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
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_pain1_wav, 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "enforcer/pain2.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_pain2_wav, 1.0f, G->TRUE_);
		// if(r < 0.2)
	}
	if (r < 0.200000003f)
	{
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// enf_paina1();
		qc::enf_paina1 ();
		// };
		return;
	}
	// else if(r < 0.4)
	if (r < 0.400000006f)
	{
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// enf_painb1();
		qc::enf_painb1 ();
		// };
		return;
	}
	// else if(r < 0.7)
	if (r < 0.699999988f)
	{
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// enf_painc1();
		qc::enf_painc1 ();
		// };
		return;
	}
	// self.pain_finished = time + 2;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// enf_paind1();
	qc::enf_paind1 ();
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

// orig_mon_enforcer.qc:322
void enf_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die1);
	// void()    enf_die1    =[    $death1,    enf_die2    ] {};
	game::self ().state (41.0f, G->enf_die2);
}

// orig_mon_enforcer.qc:323
void enf_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die2);
	// void()    enf_die2    =[    $death2,    enf_die3    ] {};
	game::self ().state (42.0f, G->enf_die3);
}

// orig_mon_enforcer.qc:324
void enf_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die3);
	// void()    enf_die3    =[    $death3,    enf_die4    ]
	game::self ().state (43.0f, G->enf_die4);
	// {EnforcerDrop();};
	qc::EnforcerDrop ();
}

// orig_mon_enforcer.qc:326
void enf_die4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die4);
	// void()    enf_die4    =[    $death4,    enf_die5    ] {ai_forward(14);};
	self.state (44.0f, G->enf_die5);
	qc::ai_forward (self, 14.0f);
}

// orig_mon_enforcer.qc:327
void enf_die5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die5);
	// void()    enf_die5    =[    $death5,    enf_die6    ] {ai_forward(2);};
	self.state (45.0f, G->enf_die6);
	qc::ai_forward (self, 2.0f);
}

// orig_mon_enforcer.qc:328
void enf_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die6);
	// void()    enf_die6    =[    $death6,    enf_die7    ] {};
	game::self ().state (46.0f, G->enf_die7);
}

// orig_mon_enforcer.qc:329
void enf_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die7);
	// void()    enf_die7    =[    $death7,    enf_die8    ] {};
	game::self ().state (47.0f, G->enf_die8);
}

// orig_mon_enforcer.qc:330
void enf_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die8);
	// void()    enf_die8    =[    $death8,    enf_die9    ] {};
	game::self ().state (48.0f, G->enf_die9);
}

// orig_mon_enforcer.qc:331
void enf_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die9);
	// void()    enf_die9    =[    $death9,    enf_die10    ] {ai_forward(3);};
	self.state (49.0f, G->enf_die10);
	qc::ai_forward (self, 3.0f);
}

// orig_mon_enforcer.qc:332
void enf_die10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die10);
	// void()    enf_die10    =[    $death10,    enf_die11    ] {ai_forward(5);};
	self.state (50.0f, G->enf_die11);
	qc::ai_forward (self, 5.0f);
}

// orig_mon_enforcer.qc:333
void enf_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die11);
	// void()    enf_die11    =[    $death11,    enf_die12    ] {ai_forward(5);};
	self.state (51.0f, G->enf_die12);
	qc::ai_forward (self, 5.0f);
}

// orig_mon_enforcer.qc:334
void enf_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die12);
	// void()    enf_die12    =[    $death12,    enf_die13    ] {ai_forward(5);};
	self.state (52.0f, G->enf_die13);
	qc::ai_forward (self, 5.0f);
}

// orig_mon_enforcer.qc:335
void enf_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die13);
	// void()    enf_die13    =[    $death13,    enf_die14    ] {};
	game::self ().state (53.0f, G->enf_die14);
}

// orig_mon_enforcer.qc:336
void enf_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_die14);
	// void()    enf_die14    =[    $death14,    enf_die14    ] { monster_check_remove_corpse(); };
	game::self ().state (54.0f, G->enf_die14);
	qc::monster_check_remove_corpse ();
}

// orig_mon_enforcer.qc:338
void enf_fdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie1);
	// void()    enf_fdie1    =[    $fdeath1,    enf_fdie2    ] {
	game::self ().state (55.0f, G->enf_fdie2);
	// };
}

// orig_mon_enforcer.qc:341
void enf_fdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie2);
	// void()    enf_fdie2    =[    $fdeath2,    enf_fdie3    ] {};
	game::self ().state (56.0f, G->enf_fdie3);
}

// orig_mon_enforcer.qc:342
void enf_fdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie3);
	// void()    enf_fdie3    =[    $fdeath3,    enf_fdie4    ]
	game::self ().state (57.0f, G->enf_fdie4);
	// {EnforcerDrop();};
	qc::EnforcerDrop ();
}

// orig_mon_enforcer.qc:344
void enf_fdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie4);
	// void()    enf_fdie4    =[    $fdeath4,    enf_fdie5    ] {};
	game::self ().state (58.0f, G->enf_fdie5);
}

// orig_mon_enforcer.qc:345
void enf_fdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie5);
	// void()    enf_fdie5    =[    $fdeath5,    enf_fdie6    ] {};
	game::self ().state (59.0f, G->enf_fdie6);
}

// orig_mon_enforcer.qc:346
void enf_fdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie6);
	// void()    enf_fdie6    =[    $fdeath6,    enf_fdie7    ] {};
	game::self ().state (60.0f, G->enf_fdie7);
}

// orig_mon_enforcer.qc:347
void enf_fdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie7);
	// void()    enf_fdie7    =[    $fdeath7,    enf_fdie8    ] {};
	game::self ().state (61.0f, G->enf_fdie8);
}

// orig_mon_enforcer.qc:348
void enf_fdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie8);
	// void()    enf_fdie8    =[    $fdeath8,    enf_fdie9    ] {};
	game::self ().state (62.0f, G->enf_fdie9);
}

// orig_mon_enforcer.qc:349
void enf_fdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie9);
	// void()    enf_fdie9    =[    $fdeath9,    enf_fdie10    ] {};
	game::self ().state (63.0f, G->enf_fdie10);
}

// orig_mon_enforcer.qc:350
void enf_fdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie10);
	// void()    enf_fdie10    =[    $fdeath10,    enf_fdie11    ] {};
	game::self ().state (64.0f, G->enf_fdie11);
}

// orig_mon_enforcer.qc:351
void enf_fdie11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enf_fdie11);
	// void()    enf_fdie11    =[    $fdeath11,    enf_fdie11    ] { monster_check_remove_corpse(); };
	game::self ().state (65.0f, G->enf_fdie11);
	qc::monster_check_remove_corpse ();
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
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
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
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::enforcer_death1_wav, 1.0f, G->TRUE_);
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// enf_die1();
		qc::enf_die1 ();
		// };
		return;
	}
	// enf_fdie1();
	qc::enf_fdie1 ();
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
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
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
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = enforcer_start;
		game::self ().set (&qfields::use, G->enforcer_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
void enf_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_stand1 ();
	QCPP_DONEG ();
}
void enf_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_stand2 ();
	QCPP_DONEG ();
}
void enf_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_stand3 ();
	QCPP_DONEG ();
}
void enf_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_stand4 ();
	QCPP_DONEG ();
}
void enf_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_stand5 ();
	QCPP_DONEG ();
}
void enf_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_stand6 ();
	QCPP_DONEG ();
}
void enf_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::enf_stand7 ();
	QCPP_DONEG ();
}
void enf_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk1 ();
	QCPP_DONEG ();
}
void enf_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk2 ();
	QCPP_DONEG ();
}
void enf_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk3 ();
	QCPP_DONEG ();
}
void enf_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk4 ();
	QCPP_DONEG ();
}
void enf_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk5 ();
	QCPP_DONEG ();
}
void enf_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk6 ();
	QCPP_DONEG ();
}
void enf_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk7 ();
	QCPP_DONEG ();
}
void enf_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk8 ();
	QCPP_DONEG ();
}
void enf_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk9 ();
	QCPP_DONEG ();
}
void enf_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk10 ();
	QCPP_DONEG ();
}
void enf_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk11 ();
	QCPP_DONEG ();
}
void enf_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk12 ();
	QCPP_DONEG ();
}
void enf_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk13 ();
	QCPP_DONEG ();
}
void enf_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk14 ();
	QCPP_DONEG ();
}
void enf_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk15 ();
	QCPP_DONEG ();
}
void enf_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::enf_walk16 ();
	QCPP_DONEG ();
}
void enf_run1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_run1 ();
	QCPP_DONEG ();
}
void enf_run2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_run2 ();
	QCPP_DONEG ();
}
void enf_run3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_run3 ();
	QCPP_DONEG ();
}
void enf_run4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_run4 ();
	QCPP_DONEG ();
}
void enf_run5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_run5 ();
	QCPP_DONEG ();
}
void enf_run6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_run6 ();
	QCPP_DONEG ();
}
void enf_run7 ()
{
	float* const qg = qcvm->globals;
	qc::enf_run7 ();
	QCPP_DONEG ();
}
void enf_run8 ()
{
	float* const qg = qcvm->globals;
	qc::enf_run8 ();
	QCPP_DONEG ();
}
void enf_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk1 (game::self ());
	QCPP_DONEG ();
}
void enf_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk2 (game::self ());
	QCPP_DONEG ();
}
void enf_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk3 (game::self ());
	QCPP_DONEG ();
}
void enf_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk4 (game::self ());
	QCPP_DONEG ();
}
void enf_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk5 (game::self ());
	QCPP_DONEG ();
}
void enf_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk6 (game::self ());
	QCPP_DONEG ();
}
void enf_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk7 (game::self ());
	QCPP_DONEG ();
}
void enf_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk8 (game::self ());
	QCPP_DONEG ();
}
void enf_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk9 (game::self ());
	QCPP_DONEG ();
}
void enf_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk10 (game::self ());
	QCPP_DONEG ();
}
void enf_atk11 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk11 (game::self ());
	QCPP_DONEG ();
}
void enf_atk12 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk12 (game::self ());
	QCPP_DONEG ();
}
void enf_atk13 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk13 (game::self ());
	QCPP_DONEG ();
}
void enf_atk14 ()
{
	float* const qg = qcvm->globals;
	qc::enf_atk14 (game::self ());
	QCPP_DONEG ();
}
void enf_shove1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_shove1 (game::self ());
	QCPP_DONEG ();
}
void enf_shove2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_shove2 (game::self ());
	QCPP_DONEG ();
}
void enf_shove3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_shove3 (game::self ());
	QCPP_DONEG ();
}
void enf_shove4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_shove4 ();
	QCPP_DONEG ();
}
void enf_shove5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_shove5 ();
	QCPP_DONEG ();
}
void enf_shove6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_shove6 ();
	QCPP_DONEG ();
}
void enf_paina1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paina1 ();
	QCPP_DONEG ();
}
void enf_paina2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paina2 ();
	QCPP_DONEG ();
}
void enf_paina3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paina3 ();
	QCPP_DONEG ();
}
void enf_paina4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paina4 ();
	QCPP_DONEG ();
}
void enf_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painb1 ();
	QCPP_DONEG ();
}
void enf_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painb2 ();
	QCPP_DONEG ();
}
void enf_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painb3 ();
	QCPP_DONEG ();
}
void enf_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painb4 ();
	QCPP_DONEG ();
}
void enf_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painb5 ();
	QCPP_DONEG ();
}
void enf_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painc1 ();
	QCPP_DONEG ();
}
void enf_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painc2 ();
	QCPP_DONEG ();
}
void enf_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painc3 ();
	QCPP_DONEG ();
}
void enf_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painc4 ();
	QCPP_DONEG ();
}
void enf_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painc5 ();
	QCPP_DONEG ();
}
void enf_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painc6 ();
	QCPP_DONEG ();
}
void enf_painc7 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painc7 ();
	QCPP_DONEG ();
}
void enf_painc8 ()
{
	float* const qg = qcvm->globals;
	qc::enf_painc8 ();
	QCPP_DONEG ();
}
void enf_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind1 ();
	QCPP_DONEG ();
}
void enf_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind2 ();
	QCPP_DONEG ();
}
void enf_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind3 ();
	QCPP_DONEG ();
}
void enf_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind4 (game::self ());
	QCPP_DONEG ();
}
void enf_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind5 (game::self ());
	QCPP_DONEG ();
}
void enf_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind6 ();
	QCPP_DONEG ();
}
void enf_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind7 ();
	QCPP_DONEG ();
}
void enf_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind8 ();
	QCPP_DONEG ();
}
void enf_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind9 ();
	QCPP_DONEG ();
}
void enf_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind10 ();
	QCPP_DONEG ();
}
void enf_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind11 (game::self ());
	QCPP_DONEG ();
}
void enf_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind12 (game::self ());
	QCPP_DONEG ();
}
void enf_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind13 (game::self ());
	QCPP_DONEG ();
}
void enf_paind14 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind14 ();
	QCPP_DONEG ();
}
void enf_paind15 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind15 ();
	QCPP_DONEG ();
}
void enf_paind16 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind16 (game::self ());
	QCPP_DONEG ();
}
void enf_paind17 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind17 (game::self ());
	QCPP_DONEG ();
}
void enf_paind18 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind18 ();
	QCPP_DONEG ();
}
void enf_paind19 ()
{
	float* const qg = qcvm->globals;
	qc::enf_paind19 ();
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
void enf_die1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die1 ();
	QCPP_DONEG ();
}
void enf_die2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die2 ();
	QCPP_DONEG ();
}
void enf_die3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die3 ();
	QCPP_DONEG ();
}
void enf_die4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die4 (game::self ());
	QCPP_DONEG ();
}
void enf_die5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die5 (game::self ());
	QCPP_DONEG ();
}
void enf_die6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die6 ();
	QCPP_DONEG ();
}
void enf_die7 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die7 ();
	QCPP_DONEG ();
}
void enf_die8 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die8 ();
	QCPP_DONEG ();
}
void enf_die9 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die9 (game::self ());
	QCPP_DONEG ();
}
void enf_die10 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die10 (game::self ());
	QCPP_DONEG ();
}
void enf_die11 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die11 (game::self ());
	QCPP_DONEG ();
}
void enf_die12 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die12 (game::self ());
	QCPP_DONEG ();
}
void enf_die13 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die13 ();
	QCPP_DONEG ();
}
void enf_die14 ()
{
	float* const qg = qcvm->globals;
	qc::enf_die14 ();
	QCPP_DONEG ();
}
void enf_fdie1 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie1 ();
	QCPP_DONEG ();
}
void enf_fdie2 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie2 ();
	QCPP_DONEG ();
}
void enf_fdie3 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie3 ();
	QCPP_DONEG ();
}
void enf_fdie4 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie4 ();
	QCPP_DONEG ();
}
void enf_fdie5 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie5 ();
	QCPP_DONEG ();
}
void enf_fdie6 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie6 ();
	QCPP_DONEG ();
}
void enf_fdie7 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie7 ();
	QCPP_DONEG ();
}
void enf_fdie8 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie8 ();
	QCPP_DONEG ();
}
void enf_fdie9 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie9 ();
	QCPP_DONEG ();
}
void enf_fdie10 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie10 ();
	QCPP_DONEG ();
}
void enf_fdie11 ()
{
	float* const qg = qcvm->globals;
	qc::enf_fdie11 ();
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
