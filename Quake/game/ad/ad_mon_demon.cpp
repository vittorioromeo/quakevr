// ad_mon_demon.cpp -- the game code of QuakeC's ad/ad_mon_demon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_demon.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_demon1_stand1 = 11460;
constexpr int ad_demon1_stand2 = 11461;
constexpr int ad_demon1_stand3 = 11462;
constexpr int ad_demon1_stand4 = 11463;
constexpr int ad_demon1_stand5 = 11464;
constexpr int ad_demon1_stand6 = 11465;
constexpr int ad_demon1_stand7 = 11466;
constexpr int ad_demon1_stand8 = 11467;
constexpr int ad_demon1_stand9 = 11468;
constexpr int ad_demon1_stand10 = 11469;
constexpr int ad_demon1_stand11 = 11470;
constexpr int ad_demon1_stand12 = 11471;
constexpr int ad_demon1_stand13 = 11472;
constexpr int ad_demon1_walk1 = 11473;
constexpr int ad_demon1_walk2 = 11474;
constexpr int ad_demon1_walk3 = 11475;
constexpr int ad_demon1_walk4 = 11476;
constexpr int ad_demon1_walk5 = 11477;
constexpr int ad_demon1_walk6 = 11478;
constexpr int ad_demon1_walk7 = 11479;
constexpr int ad_demon1_walk8 = 11480;
constexpr int ad_demon1_run1 = 11481;
constexpr int ad_demon1_run2 = 11482;
constexpr int ad_demon1_run3 = 11483;
constexpr int ad_demon1_run4 = 11484;
constexpr int ad_demon1_run5 = 11485;
constexpr int ad_demon1_run6 = 11486;
constexpr int ad_Demon_Claw = 11487;
constexpr int ad_demon1_atta1 = 11488;
constexpr int ad_demon1_atta2 = 11489;
constexpr int ad_demon1_atta3 = 11490;
constexpr int ad_demon1_atta4 = 11491;
constexpr int ad_demon1_atta5 = 11492;
constexpr int ad_demon1_atta6 = 11493;
constexpr int ad_demon1_atta7 = 11494;
constexpr int ad_demon1_atta8 = 11495;
constexpr int ad_demon1_atta9 = 11496;
constexpr int ad_demon1_atta10 = 11497;
constexpr int ad_demon1_atta11 = 11498;
constexpr int ad_demon1_atta12 = 11499;
constexpr int ad_demon1_atta13 = 11500;
constexpr int ad_demon1_atta14 = 11501;
constexpr int ad_demon1_atta15 = 11502;
constexpr int ad_Demon_JumpTouch = 11503;
constexpr int ad_demon1_jump1 = 11504;
constexpr int ad_demon1_jump2 = 11505;
constexpr int ad_demon1_jump3 = 11506;
constexpr int ad_demon1_jump4 = 11507;
constexpr int ad_demon1_jump5 = 11508;
constexpr int ad_demon1_jump6 = 11509;
constexpr int ad_demon1_jump7 = 11510;
constexpr int ad_demon1_jump8 = 11511;
constexpr int ad_demon1_jump9 = 11512;
constexpr int ad_demon1_jump10 = 11513;
constexpr int ad_demon1_jump11 = 11514;
constexpr int ad_demon1_jump12 = 11515;
constexpr int ad_demon1_pain1 = 11516;
constexpr int ad_demon1_pain2 = 11517;
constexpr int ad_demon1_pain3 = 11518;
constexpr int ad_demon1_pain4 = 11519;
constexpr int ad_demon1_pain5 = 11520;
constexpr int ad_demon1_pain6 = 11521;
constexpr int ad_demon1_pain = 11522;
constexpr int ad_demon1_death1 = 11523;
constexpr int ad_demon1_death2 = 11524;
constexpr int ad_demon1_death3 = 11525;
constexpr int ad_demon1_death4 = 11526;
constexpr int ad_demon1_death5 = 11527;
constexpr int ad_demon1_death6 = 11528;
constexpr int ad_demon1_death7 = 11529;
constexpr int ad_demon1_death8 = 11530;
constexpr int ad_demon1_death9 = 11531;
constexpr int ad_demon1_die = 11532;
constexpr int ad_monster_demon1 = 11533;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm demon_ddeath_wav {55572}; // "demon/ddeath.wav"
constexpr game::StrImm demon_dhit2_wav {55573}; // "demon/dhit2.wav"
constexpr game::StrImm demon_djump_wav {55574}; // "demon/djump.wav"
constexpr game::StrImm demon_dpain1_wav {55575}; // "demon/dpain1.wav"
constexpr game::StrImm demon_idle1_wav {55576}; // "demon/idle1.wav"
constexpr game::StrImm demon_sight2_wav {53632}; // "demon/sight2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_gib_dmclaw1_mdl {68451}; // "progs/gib_dmclaw1.mdl"
constexpr game::StrImm progs_gib_dmclaw2_mdl {68452}; // "progs/gib_dmclaw2.mdl"
constexpr game::StrImm progs_gib_dmleg1_mdl {68448}; // "progs/gib_dmleg1.mdl"
constexpr game::StrImm progs_gib_dmleg2_mdl {68449}; // "progs/gib_dmleg2.mdl"
constexpr game::StrImm progs_gib_dmtail_mdl {68450}; // "progs/gib_dmtail.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm progs_mon_demon_mdl {68447}; // "progs/mon_demon.mdl"
constexpr game::StrImm was_eviscerated_by_a_fiend_nl {56596}; // " was eviscerated by a Fiend\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_demon.qc:47
static void ad_demon1_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_demon1_walk1 =[ $walk1,  ad_demon1_walk2 ] {
	// ad_monster_footstep(ad_FALSE); ad_monster_idle_sound(); ad_ai_walk(8);};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_demon.qc:74
void ad_Demon_Claw (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Demon_Claw);
	float ad_ldmg;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 ad_before;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// VR_MeleeArc_TurnBegin(); ad_ai_face (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)      // Turn towards enemy target
	qc::VR_MeleeArc_TurnBegin (game::self ());
	qc::ad_ai_face (game::self ());
	qc::VR_MeleeArc_TurnEnd (game::self ());
	// local vector ad_before = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_before = E (G->self)->origin;
	// ad_walkmove (self.ideal_yaw, 12);
	qc::ad_walkmove (game::self (), E (G->self)->ideal_yaw, 12.0f);
	// VR_MeleeSpace_Step(ad_before); // Get extra close to enemy target
	qc::VR_MeleeSpace_Step (game::self (), ad_before);
	// ad_ai_damagebreakable(20);   // Damage any breakables
	qc::ad_ai_damagebreakable (20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDEMON,ad_FALSE), ad_FALSE, ad_FALSE) || !self.enemy.takedamage) { // AD support: reach and melee arc (fight.qc
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (537599, 3, qct::VR_MeleeBlow);
	t0 = QI (!F (OFS_RETURN));
	if (!t0)
	{
		t1 = QI (!E (E (G->self)->enemy)->takedamage);
	}
	if (QF (t0) || QF (t1))
	{
		// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
		t0 = QI (qbi::random () < 0.5f);
		if (t0)
		{
			qc::sound (G->self, G->TRUE_, qstr::weapons_sword1a_wav, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
			return;
		}
		qc::sound (G->self, G->TRUE_, qstr::weapons_sword1b_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// sound (self, ad_CHAN_WEAPON, "demon/dhit2.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::demon_dhit2_wav, 1.0f, G->TRUE_);
	// ad_ldmg = 10 + 5*random();
	t0 = QI (5.0f * qbi::random ());
	ad_ldmg = 10.0f + QF (t0);
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// };
}

// ad/ad_mon_demon.qc:128
void ad_Demon_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Demon_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(50);    // Damage any breakables
	qc::ad_ai_jumpbreakable (50.0f);
	// self.touch = ad_SUB_Null;    // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1;  // Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit;  // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E (G->self)->ad_jumptouch == G->other)
	{
		game::self ().set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;    // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E (G->self)->ad_classtype != E (G->other)->ad_classtype;
	if (t0 && E (G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 40 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 40.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray (G->self, G->other, G->cVR_OffHand);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray (G->self, G->other, G->cVR_OffHand);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray (G->self, G->other, G->cVR_OffHand);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_demon.qc:170
static void ad_demon1_jump1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_demon1_jump1 =[ $leap1,  ad_demon1_jump2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time; // No jump time limits
	self.set (&qfields::jump_flag, G->time);
	// sound (self, ad_CHAN_VOICE, "demon/djump.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::demon_djump_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_demon.qc:176
static void ad_demon1_jump4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_demon1_jump4 =[ $leap4,  ad_demon1_jump5 ] {
	int t0;
	glm::vec3 v0;
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time; // No jump time limits
	self.set (&qfields::jump_flag, G->time);
	// self.touch = ad_Demon_JumpTouch;
	self.set (&qfields::touch, G->ad_Demon_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_demon.qc:192
static void ad_demon1_jump10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_demon1_jump10 =[  $leap10, ad_demon1_jump1 ] {
	float t0, t1;
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_demon1_jump3;
		self.set (&qfields::think, G->ad_demon1_jump3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_demon.qc:216
void ad_demon1_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_pain);
	// if (self.touch == ad_Demon_JumpTouch) return;
	if (self->touch == G->ad_Demon_JumpTouch)
	{
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_demon1_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (G->ad_demon1_pain1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.6;
			self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_demon1_pain1 ();
			game::playFrame (G->ad_demon1_pain1);
		}
		// };
	}
}

// ad/ad_mon_demon.qc:249
void ad_demon1_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_demon1_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "demon/ddeath.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::demon_ddeath_wav, 1.0f, G->TRUE_);
		// ad_demon1_death1 ();
		game::playFrame (G->ad_demon1_death1);
	}
	// };
}

// ad/ad_mon_demon.qc:264
void ad_monster_demon1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_demon1);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_demon.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_demon_mdl);
	// self.ad_headmdl = "progs/h_demon.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_demon_mdl);
	// self.ad_gib1mdl = "progs/gib_dmleg1.mdl";  // Left leg
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_gib_dmleg1_mdl);
	// self.ad_gib2mdl = "progs/gib_dmleg2.mdl";  // Right leg
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_dmleg2_mdl);
	// self.ad_gib3mdl = "progs/gib_dmtail.mdl";  // Tail
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_dmtail_mdl);
	// self.ad_gib4mdl = "progs/gib_dmclaw1.mdl";  // Claw 1
	game::self ().set (&qfields::ad_gib4mdl, qstr::progs_gib_dmclaw1_mdl);
	// self.ad_gib5mdl = "progs/gib_dmclaw2.mdl";  // Claw 2
	game::self ().set (&qfields::ad_gib5mdl, qstr::progs_gib_dmclaw2_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);  // Always precache extra models
	bi::precache_model (E (G->self)->ad_gib4mdl);
	// precache_model (self.ad_gib5mdl);  // regardless if picked or not
	bi::precache_model (E (G->self)->ad_gib5mdl);
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib1mdl, E (G->self)->ad_gib4mdl);
	}
	// if (random() < 0.5) self.ad_gib2mdl = self.ad_gib5mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, E (G->self)->ad_gib5mdl);
	}
	// self.ad_gib4mdl = ""; self.ad_gib5mdl = "";
	game::self ().set (&qfields::ad_gib4mdl, qstr::empty);
	game::self ().set (&qfields::ad_gib5mdl, qstr::empty);
	// self.ad_idle_sound = "demon/idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::demon_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_pain_sound = "demon/dpain1.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::demon_dpain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound ("demon/ddeath.wav");
	bi::precache_sound (qstr::demon_ddeath_wav);
	// precache_sound ("demon/dhit2.wav");
	bi::precache_sound (qstr::demon_dhit2_wav);
	// precache_sound ("demon/djump.wav");
	bi::precache_sound (qstr::demon_djump_wav);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// self.ad_sight_sound = "demon/sight2.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::demon_sight2_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 1;
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = 1;
		game::self ().set (&qfields::ad_gib3skin, 1.0f);
		game::self ().set (&qfields::ad_gib2skin, 1.0f);
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (ad_CheckZeroVector(self.ad_idmins)) self.ad_idmins = ad_VEC_HULL2_MIN;
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_idmins) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	}
	// if (ad_CheckZeroVector(self.ad_idmaxs)) self.ad_idmaxs = ad_VEC_HULL2_MAX;
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_idmaxs) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	}
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = ad_HP_MONDEMON1;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_GRENSHOT_KNOCK_MIN_);
	}
	// self.ad_gibhealth = -80;
	game::self ().set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;    // takes alot to pain
	game::self ().set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // High pain threshold
	game::self ().set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Tiny feet/nails
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '32 0 10';  // Claw attack offset
	game::self ().set (&qfields::ad_meleeoffset, glm::vec3 (32.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was eviscerated by a Fiend\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_eviscerated_by_a_fiend_nl);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '600 0 250';
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_jumpdist, glm::vec3 (600.0f, 0.0f, 250.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPDEMONNEAR;
	if (E (G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 538095, G->VR_SHOVE_MINSPEED_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPDEMONFAR;
	if (E (G->self)->ad_jumprange.y <= E (G->self)->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 538101, G->VR_TRAILER_CLEAN_RADIUS_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DemonCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DemonCheckAttack);
	// self.ad_th_stand = ad_demon1_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_demon1_stand1);
	// self.ad_th_walk = ad_demon1_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_demon1_walk1);
	// self.ad_th_run = ad_demon1_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_demon1_run1);
	// self.ad_th_melee = ad_demon1_atta1;  // one of two attacks
	game::self ().set (&qfields::ad_th_melee, G->ad_demon1_atta1);
	// self.ad_th_jump = ad_demon1_jump1;  // jump attack
	game::self ().set (&qfields::ad_th_jump, G->ad_demon1_jump1);
	// self.ad_th_jumpexit = ad_demon1_jump11;
	game::self ().set (&qfields::ad_th_jumpexit, G->ad_demon1_jump11);
	// self.ad_th_pain = ad_demon1_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_demon1_pain);
	// self.ad_th_die = ad_demon1_die;
	game::self ().set (&qfields::ad_th_die, G->ad_demon1_die);
	// self.ad_classtype = ad_CT_MONDEMON;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDEMON);
	// self.ad_classgroup = ad_CG_DEMON;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_DEMON);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_demon[] = {
	// ad/ad_mon_demon.qc:32
	{fnum::ad_demon1_stand1, 0, fnum::ad_demon1_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_demon1_stand2, 1, fnum::ad_demon1_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_demon1_stand3, 2, fnum::ad_demon1_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_demon1_stand4, 3, fnum::ad_demon1_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_demon1_stand5, 4, fnum::ad_demon1_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_demon1_stand6, 5, fnum::ad_demon1_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_demon1_stand7, 6, fnum::ad_demon1_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_demon1_stand8, 7, fnum::ad_demon1_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_demon1_stand9, 8, fnum::ad_demon1_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_demon1_stand10, 9, fnum::ad_demon1_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_demon1_stand11, 10, fnum::ad_demon1_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_demon1_stand12, 11, fnum::ad_demon1_stand13, [] (Ent) { qc::ad_ai_stand (); }}, // $stand12
	{fnum::ad_demon1_stand13, 12, fnum::ad_demon1_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand13

	// ad/ad_mon_demon.qc:47
	{fnum::ad_demon1_walk1, 13, fnum::ad_demon1_walk2, ad_demon1_walk1_act}, // $walk1
	{fnum::ad_demon1_walk2, 14, fnum::ad_demon1_walk3, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk2
	{fnum::ad_demon1_walk3, 15, fnum::ad_demon1_walk4, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk3
	{fnum::ad_demon1_walk4, 16, fnum::ad_demon1_walk5, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $walk4
	{fnum::ad_demon1_walk5, 17, fnum::ad_demon1_walk6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_demon1_walk6, 18, fnum::ad_demon1_walk7, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk6
	{fnum::ad_demon1_walk7, 19, fnum::ad_demon1_walk8, [] (Ent) { qc::ad_ai_walk (10.0f); }}, // $walk7
	{fnum::ad_demon1_walk8, 20, fnum::ad_demon1_walk1, [] (Ent) { qc::ad_ai_walk (10.0f); }}, // $walk8

	// ad/ad_mon_demon.qc:58
	{fnum::ad_demon1_run1, 21, fnum::ad_demon1_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (20.0f); }}, // $run1
	{fnum::ad_demon1_run2, 22, fnum::ad_demon1_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (15.0f); }}, // $run2
	{fnum::ad_demon1_run3, 23, fnum::ad_demon1_run4, [] (Ent) { qc::ad_ai_run (36.0f); }}, // $run3
	{fnum::ad_demon1_run4, 24, fnum::ad_demon1_run5, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run4
	{fnum::ad_demon1_run5, 25, fnum::ad_demon1_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (15.0f); }}, // $run5
	{fnum::ad_demon1_run6, 26, fnum::ad_demon1_run1, [] (Ent) { qc::ad_ai_run (36.0f); }}, // $run6

	// ad/ad_mon_demon.qc:106
	{fnum::ad_demon1_atta1, 54, fnum::ad_demon1_atta2, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attacka1
	{fnum::ad_demon1_atta2, 55, fnum::ad_demon1_atta3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 0.0f); }}, // $attacka2
	{fnum::ad_demon1_atta3, 56, fnum::ad_demon1_atta4, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $attacka3
	{fnum::ad_demon1_atta4, 57, fnum::ad_demon1_atta5, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $attacka4
	{fnum::ad_demon1_atta5, 58, fnum::ad_demon1_atta6, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_Demon_Claw (150.0f); }}, // $attacka5
	{fnum::ad_demon1_atta6, 59, fnum::ad_demon1_atta7, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $attacka6
	{fnum::ad_demon1_atta7, 60, fnum::ad_demon1_atta8, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $attacka7
	{fnum::ad_demon1_atta8, 61, fnum::ad_demon1_atta9, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); }}, // $attacka8
	{fnum::ad_demon1_atta9, 62, fnum::ad_demon1_atta10, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attacka9
	{fnum::ad_demon1_atta10, 63, fnum::ad_demon1_atta11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 2.0f); }}, // $attacka10
	{fnum::ad_demon1_atta11, 64, fnum::ad_demon1_atta12, [] (Ent) { qc::ad_Demon_Claw (-150.0f); }}, // $attacka11
	{fnum::ad_demon1_atta12, 65, fnum::ad_demon1_atta13, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $attacka12
	{fnum::ad_demon1_atta13, 66, fnum::ad_demon1_atta14, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); }}, // $attacka13
	{fnum::ad_demon1_atta14, 67, fnum::ad_demon1_atta15, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attacka14
	{fnum::ad_demon1_atta15, 68, fnum::ad_demon1_run1, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attacka15

	// ad/ad_mon_demon.qc:170
	{fnum::ad_demon1_jump1, 27, fnum::ad_demon1_jump2, ad_demon1_jump1_act}, // $leap1
	{fnum::ad_demon1_jump2, 28, fnum::ad_demon1_jump3, [] (Ent self) { qc::ad_ai_face (self); }}, // $leap2
	{fnum::ad_demon1_jump3, 29, fnum::ad_demon1_jump4, [] (Ent self) { qc::ad_ai_face (self); }}, // $leap3
	{fnum::ad_demon1_jump4, 30, fnum::ad_demon1_jump5, ad_demon1_jump4_act}, // $leap4
	{fnum::ad_demon1_jump5, 31, fnum::ad_demon1_jump6}, // $leap5
	{fnum::ad_demon1_jump6, 32, fnum::ad_demon1_jump7}, // $leap6
	{fnum::ad_demon1_jump7, 33, fnum::ad_demon1_jump8}, // $leap7
	{fnum::ad_demon1_jump8, 34, fnum::ad_demon1_jump9}, // $leap8
	{fnum::ad_demon1_jump9, 35, fnum::ad_demon1_jump10}, // $leap9
	{fnum::ad_demon1_jump10, 36, fnum::ad_demon1_jump1, ad_demon1_jump10_act}, // $leap10
	{fnum::ad_demon1_jump11, 37, fnum::ad_demon1_jump12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $leap11
	{fnum::ad_demon1_jump12, 38, fnum::ad_demon1_run1, [] (Ent self) { qc::ad_ai_resetangles (self); }}, // $leap12

	// ad/ad_mon_demon.qc:207
	{fnum::ad_demon1_pain1, 39, fnum::ad_demon1_pain2}, // $pain1
	{fnum::ad_demon1_pain2, 40, fnum::ad_demon1_pain3}, // $pain2
	{fnum::ad_demon1_pain3, 41, fnum::ad_demon1_pain4}, // $pain3
	{fnum::ad_demon1_pain4, 42, fnum::ad_demon1_pain5}, // $pain4
	{fnum::ad_demon1_pain5, 43, fnum::ad_demon1_pain6}, // $pain5
	{fnum::ad_demon1_pain6, 44, fnum::ad_demon1_run1}, // $pain6

	// ad/ad_mon_demon.qc:236
	{fnum::ad_demon1_death1, 45, fnum::ad_demon1_death2}, // $death1
	{fnum::ad_demon1_death2, 46, fnum::ad_demon1_death3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_demon1_death3, 47, fnum::ad_demon1_death4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_demon1_death4, 48, fnum::ad_demon1_death5}, // $death4
	{fnum::ad_demon1_death5, 49, fnum::ad_demon1_death6}, // $death5
	{fnum::ad_demon1_death6, 50, fnum::ad_demon1_death7}, // $death6
	{fnum::ad_demon1_death7, 51, fnum::ad_demon1_death8}, // $death7
	{fnum::ad_demon1_death8, 52, fnum::ad_demon1_death9, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death8
	{fnum::ad_demon1_death9, 53, fnum::ad_demon1_death9, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death9
};
// clang-format on
extern const game::FrameTable ad_mon_demon_frames {frames_ad_mon_demon, (int)Q_COUNTOF (frames_ad_mon_demon)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_Demon_Claw ()
{
	float* const qg = qcvm->globals;
	qc::ad_Demon_Claw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_Demon_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_Demon_JumpTouch ();
	QCPP_DONEG ();
}
void ad_demon1_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_demon1_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_demon1_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_demon1_die ();
	QCPP_DONEG ();
}
void ad_monster_demon1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_demon1 ();
	QCPP_DONEG ();
}
} // namespace qct
