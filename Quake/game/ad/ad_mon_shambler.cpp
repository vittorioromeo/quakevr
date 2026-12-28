// ad_mon_shambler.cpp -- the game code of QuakeC's ad/ad_mon_shambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_shambler.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_shambler.h"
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
constexpr int ad_sham_stand1 = 12452;
constexpr int ad_sham_stand2 = 12453;
constexpr int ad_sham_stand3 = 12454;
constexpr int ad_sham_stand4 = 12455;
constexpr int ad_sham_stand5 = 12456;
constexpr int ad_sham_stand6 = 12457;
constexpr int ad_sham_stand7 = 12458;
constexpr int ad_sham_stand8 = 12459;
constexpr int ad_sham_stand9 = 12460;
constexpr int ad_sham_stand10 = 12461;
constexpr int ad_sham_stand11 = 12462;
constexpr int ad_sham_stand12 = 12463;
constexpr int ad_sham_stand13 = 12464;
constexpr int ad_sham_stand14 = 12465;
constexpr int ad_sham_stand15 = 12466;
constexpr int ad_sham_stand16 = 12467;
constexpr int ad_sham_stand17 = 12468;
constexpr int ad_sham_walk1 = 12469;
constexpr int ad_sham_walk2 = 12470;
constexpr int ad_sham_walk3 = 12471;
constexpr int ad_sham_walk4 = 12472;
constexpr int ad_sham_walk5 = 12473;
constexpr int ad_sham_walk6 = 12474;
constexpr int ad_sham_walk7 = 12475;
constexpr int ad_sham_walk8 = 12476;
constexpr int ad_sham_walk9 = 12477;
constexpr int ad_sham_walk10 = 12478;
constexpr int ad_sham_walk11 = 12479;
constexpr int ad_sham_walk12 = 12480;
constexpr int ad_sham_run1 = 12481;
constexpr int ad_sham_run2 = 12482;
constexpr int ad_sham_run3 = 12483;
constexpr int ad_sham_run4 = 12484;
constexpr int ad_sham_run5 = 12485;
constexpr int ad_sham_run6 = 12486;
constexpr int ad_sham_meleeattack = 12487;
constexpr int ad_sham_smash1 = 12488;
constexpr int ad_sham_smash2 = 12489;
constexpr int ad_sham_smash3 = 12490;
constexpr int ad_sham_smash4 = 12491;
constexpr int ad_sham_smash5 = 12492;
constexpr int ad_sham_smash6 = 12493;
constexpr int ad_sham_smash7 = 12494;
constexpr int ad_sham_smash8 = 12495;
constexpr int ad_sham_smash9 = 12496;
constexpr int ad_sham_smash10 = 12497;
constexpr int ad_sham_smash11 = 12498;
constexpr int ad_sham_smash12 = 12499;
constexpr int ad_sham_swingl1 = 12500;
constexpr int ad_sham_swingl2 = 12501;
constexpr int ad_sham_swingl3 = 12502;
constexpr int ad_sham_swingl4 = 12503;
constexpr int ad_sham_swingl5 = 12504;
constexpr int ad_sham_swingl6 = 12505;
constexpr int ad_sham_swingl7 = 12506;
constexpr int ad_sham_swingl8 = 12507;
constexpr int ad_sham_swingl9 = 12508;
constexpr int ad_sham_swingr1 = 12509;
constexpr int ad_sham_swingr2 = 12510;
constexpr int ad_sham_swingr3 = 12511;
constexpr int ad_sham_swingr4 = 12512;
constexpr int ad_sham_swingr5 = 12513;
constexpr int ad_sham_swingr6 = 12514;
constexpr int ad_sham_swingr7 = 12515;
constexpr int ad_sham_swingr8 = 12516;
constexpr int ad_sham_swingr9 = 12517;
constexpr int ad_sham_melee = 12518;
constexpr int ad_sham_create_attachment = 12519;
constexpr int ad_sham_reset_attachment = 12520;
constexpr int ad_sham_setup_attachment = 12521;
constexpr int ad_sham_remove_attachment = 12522;
constexpr int ad_sham_lightning = 12523;
constexpr int ad_sham_casting = 12525;
constexpr int ad_sham_magic1 = 12526;
constexpr int ad_sham_magic2 = 12527;
constexpr int ad_sham_magic3 = 12528;
constexpr int ad_sham_magic3b = 12529;
constexpr int ad_sham_magic4 = 12530;
constexpr int ad_sham_magic5 = 12531;
constexpr int ad_sham_magic6 = 12532;
constexpr int ad_sham_magic9 = 12533;
constexpr int ad_sham_magic10 = 12534;
constexpr int ad_sham_magic11 = 12535;
constexpr int ad_sham_magic12 = 12536;
constexpr int ad_sham_pain1 = 12537;
constexpr int ad_sham_pain2 = 12538;
constexpr int ad_sham_pain3 = 12539;
constexpr int ad_sham_pain4 = 12540;
constexpr int ad_sham_pain5 = 12541;
constexpr int ad_sham_pain6 = 12542;
constexpr int ad_sham_pain = 12543;
constexpr int ad_sham_death1 = 12544;
constexpr int ad_sham_death2 = 12545;
constexpr int ad_sham_death3 = 12546;
constexpr int ad_sham_death4 = 12547;
constexpr int ad_sham_death5 = 12548;
constexpr int ad_sham_death6 = 12549;
constexpr int ad_sham_death7 = 12550;
constexpr int ad_sham_death8 = 12551;
constexpr int ad_sham_death9 = 12552;
constexpr int ad_sham_death10 = 12553;
constexpr int ad_sham_death11 = 12554;
constexpr int ad_sham_die = 12555;
constexpr int ad_sham_wakeup1 = 12556;
constexpr int ad_sham_wakeup2 = 12557;
constexpr int ad_sham_wakeup3 = 12558;
constexpr int ad_sham_wakeup4 = 12559;
constexpr int ad_sham_wakeup5 = 12560;
constexpr int ad_monster_shambler = 12561;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_gib_blclaw1_mdl {68834}; // "progs/gib_blclaw1.mdl"
constexpr game::StrImm progs_gib_blclaw2_mdl {68835}; // "progs/gib_blclaw2.mdl"
constexpr game::StrImm progs_gib_blfoot1_mdl {68836}; // "progs/gib_blfoot1.mdl"
constexpr game::StrImm progs_gib_blfoot2_mdl {68837}; // "progs/gib_blfoot2.mdl"
constexpr game::StrImm progs_gib_shclaw1_mdl {68838}; // "progs/gib_shclaw1.mdl"
constexpr game::StrImm progs_gib_shclaw2_mdl {68839}; // "progs/gib_shclaw2.mdl"
constexpr game::StrImm progs_gib_shfoot1_mdl {68840}; // "progs/gib_shfoot1.mdl"
constexpr game::StrImm progs_gib_shfoot2_mdl {68841}; // "progs/gib_shfoot2.mdl"
constexpr game::StrImm progs_h_shambler_mdl {68833}; // "progs/h_shambler.mdl"
constexpr game::StrImm progs_mon_shambler_mdl {68832}; // "progs/mon_shambler.mdl"
constexpr game::StrImm progs_s_light_mdl {55594}; // "progs/s_light.mdl"
constexpr game::StrImm shambler_melee1_wav {55601}; // "shambler/melee1.wav"
constexpr game::StrImm shambler_melee2_wav {55602}; // "shambler/melee2.wav"
constexpr game::StrImm shambler_sattck1_wav {55596}; // "shambler/sattck1.wav"
constexpr game::StrImm shambler_sboom_wav {55597}; // "shambler/sboom.wav"
constexpr game::StrImm shambler_sdeath_wav {55598}; // "shambler/sdeath.wav"
constexpr game::StrImm shambler_shurt2_wav {55599}; // "shambler/shurt2.wav"
constexpr game::StrImm shambler_sidle_wav {55600}; // "shambler/sidle.wav"
constexpr game::StrImm shambler_smack_wav {55603}; // "shambler/smack.wav"
constexpr game::StrImm shambler_ssight_wav {53631}; // "shambler/ssight.wav"
constexpr game::StrImm was_smashed_by_a_shambler_nl {56601}; // " was smashed by a Shambler\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_shambler.qc:99
void ad_sham_meleeattack (float ad_melee_attack, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_meleeattack);
	float ad_ldmg, ad_dmg_multiplier;
	int t0;
	// if (!self.enemy) return;     // Something to fight?
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;    // Shambler alive?
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_damagebreakable(40);      // Damage any breakables
	qc::ad_ai_damagebreakable (40.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE)) return;// Too far away // AD support: reach and melee arc
	F (OFS_RETURN) = qc::ad_ai_checkmelee (game::self (), G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI (qc::VR_MeleeBlow (game::self (), F (OFS_RETURN), float (ad_side != 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		return;
	}
	// ad_dmg_multiplier = 1;
	ad_dmg_multiplier = 1.0f;
	// if (ad_melee_attack == ad_SHAM_MSMASH) ad_ai_charge(0);  // Stationary attack
	if (ad_melee_attack == G->TRUE_)
	{
		qc::ad_ai_charge (game::self (), 0.0f);
		// else if (ad_melee_attack == ad_SHAM_MCLAW) ad_ai_charge(10); // Swing forward
	}
	else if (ad_melee_attack == G->VR_ATT_DAGGER_)
	{
		qc::ad_ai_charge (game::self (), 10.0f);
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI (qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		return;
	}
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// if (ad_melee_attack == ad_SHAM_MSMASH) {
	if (ad_melee_attack == G->TRUE_)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_meleehitsound.bits ())), 1.0f, G->TRUE_);
		// if (self.enemy.flags & ad_FL_MONSTER) ad_dmg_multiplier = ad_dmg_multiplier * 2;
		if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			ad_dmg_multiplier = ad_dmg_multiplier * 2.0f;
		}
		// ad_ldmg = (random() + random() + random()) * (40*ad_dmg_multiplier);
		t0 = QI (qbi::random ());
		t0 = QI (QF (t0) + qbi::random ());
		t0 = QI (QF (t0) + qbi::random ());
		ad_ldmg = QF (t0) * (40.0f * ad_dmg_multiplier);
		// if (ad_ldmg < 1) ad_ldmg = 1;
		if (ad_ldmg < 1.0f)
		{
			ad_ldmg = 1.0f;
		}
		// if (self.enemy.health < ad_ldmg) ad_ldmg = ad_ldmg*3;
		if (E (E (G->self)->enemy)->health < ad_ldmg)
		{
			ad_ldmg = ad_ldmg * 3.0f;
		}
		// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
		qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = QI (qc::ad_crandom () * 100.0f);
		qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), QF (t0));
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = QI (qc::ad_crandom () * 100.0f);
		qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), QF (t0));
		// };
		return;
	}
	// else if (ad_melee_attack == ad_SHAM_MCLAW) {
	if (ad_melee_attack == G->VR_ATT_DAGGER_)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_meleehitsound.bits ())), 1.0f, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 20;
		t0 = QI (qbi::random ());
		t0 = QI (QF (t0) + qbi::random ());
		t0 = QI (QF (t0) + qbi::random ());
		ad_ldmg = QF (t0) * 20.0f;
		// if (ad_ldmg < 1) ad_ldmg = 1;
		if (ad_ldmg < 1.0f)
		{
			ad_ldmg = 1.0f;
		}
		// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
		qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
		// ad_SpawnMeatSpray (self, self.enemy, ad_side);
		qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	}
	// };
}

// ad/ad_mon_shambler.qc:148
static void ad_sham_smash1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_sham_smash1     =[      $smash1,       ad_sham_smash2    ] {
	// sound (self, ad_CHAN_VOICE, "shambler/melee1.wav", 1, ad_ATTN_NORM); ad_ai_charge(2);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_melee1_wav, 1.0f, G->TRUE_);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_shambler.qc:163
static void ad_sham_swingl1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_sham_swingl1 =[      $swingl1,      ad_sham_swingl2   ] {
	// sound (self, ad_CHAN_VOICE, "shambler/melee2.wav", 1, ad_ATTN_NORM); ad_ai_charge(5);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_melee2_wav, 1.0f, G->TRUE_);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_shambler.qc:172
static void ad_sham_swingl9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_sham_swingl9 =[      $swingl9,      ad_sham_run1  ] { ad_ai_charge(8);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	qc::ad_ai_charge (self, 8.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		// if (self.enemy && self.enemy.health > 1) {
		t0 = self->enemy.bits ();
		if (QI (t0))
		{
			t1 = QI (E (self->enemy)->health > 1.0f);
		}
		if (t0 && QF (t1))
		{
			// if (self.enemy.ad_classgroup == ad_CG_ZOMBIE) self.think = ad_sham_smash1;
			if (E (self->enemy)->ad_classgroup == G->ad_CG_ZOMBIE)
			{
				self.set (&qfields::think, G->ad_sham_smash1);
				// };
				return;
			}
			// else self.think = ad_sham_swingr1;
			self.set (&qfields::think, G->ad_sham_swingr1);
		}
		// };
	}
}

// ad/ad_mon_shambler.qc:183
static void ad_sham_swingr1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_sham_swingr1 =[      $swingr1,      ad_sham_swingr2   ] {
	// sound (self, ad_CHAN_VOICE, "shambler/melee1.wav", 1, ad_ATTN_NORM); ad_ai_charge(1);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_melee1_wav, 1.0f, G->TRUE_);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_shambler.qc:192
static void ad_sham_swingr9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_sham_swingr9 =[      $swingr9,      ad_sham_run1  ] { ad_ai_charge(10);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	qc::ad_ai_charge (self, 10.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESHAM, ad_MONAI_MELEEZTALL)) {
	t0 = qc::ad_ai_checkmelee (self, G->VR_SHOVE_MINSPEED_, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		// if (self.enemy && self.enemy.health > 1) {
		t0 = self->enemy.bits ();
		if (QI (t0))
		{
			t1 = QI (E (self->enemy)->health > 1.0f);
		}
		if (t0 && QF (t1))
		{
			// if (self.enemy.ad_classgroup == ad_CG_ZOMBIE) self.think = ad_sham_smash1;
			if (E (self->enemy)->ad_classgroup == G->ad_CG_ZOMBIE)
			{
				self.set (&qfields::think, G->ad_sham_smash1);
				// };
				return;
			}
			// else self.think = ad_sham_swingl1;
			self.set (&qfields::think, G->ad_sham_swingl1);
		}
		// };
	}
}

// ad/ad_mon_shambler.qc:204
void ad_sham_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_melee);
	float t1;
	int t0;
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment (self);
	// if (self.enemy.flags & ad_FL_MONSTER && self.enemy.health < 40) ad_sham_smash1 ();
	t0 = QI ((float)((int)E (self->enemy)->flags & (int)G->FL_MONSTER_));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health < 40.0f;
	}
	if (QF (t0) && t1)
	{
		game::playFrame (G->ad_sham_smash1, self);
		// };
		return;
	}
	// self.ad_meleeattack = random();
	self.set (&qfields::ad_meleeattack, qbi::random ());
	// if (self.ad_meleeattack > 0.6 || self.health == self.max_health) ad_sham_smash1 ();
	t0 = QI (self->ad_meleeattack > 0.600000024f);
	if (!t0)
	{
		t1 = self->health == self->max_health;
	}
	if (QF (t0) || t1)
	{
		game::playFrame (G->ad_sham_smash1, self);
		// };
		return;
	}
	// else if (self.ad_meleeattack > 0.3) ad_sham_swingr1 ();
	if (self->ad_meleeattack > 0.300000012f)
	{
		game::playFrame (G->ad_sham_swingr1, self);
		// };
		return;
	}
	// else ad_sham_swingl1 ();
	game::playFrame (G->ad_sham_swingl1, self);
	// };
}

// ad/ad_mon_shambler.qc:222
void ad_sham_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.alpha = 0.85;
		self->ad_attachment.set (&qfields::alpha, 0.850000024f);
		// self.ad_attachment.state = ad_FALSE;
		self->ad_attachment.set (&qfields::state, 0.0f);
	}
	// };
}

// ad/ad_mon_shambler.qc:235
void ad_sham_reset_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_reset_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// if (self.ad_attachment.state) {
		if (E (self->ad_attachment)->state != 0.0f)
		{
			// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
			self->ad_attachment.set (&qfields::movetype, 0.0f);
			// self.ad_attachment.solid = ad_SOLID_NOT;
			self->ad_attachment.set (&qfields::solid, 0.0f);
			// self.ad_attachment.frame = 0;
			self->ad_attachment.set (&qfields::frame, 0.0f);
			// self.ad_attachment.skin = 0;
			self->ad_attachment.set (&qfields::skin, 0.0f);
			// setmodel(self.ad_attachment, "");
			bi::setmodel (self->ad_attachment, qstr::empty);
			// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// setorigin(self.ad_attachment, self.origin);
			bi::setorigin (self->ad_attachment, self->origin);
			// self.ad_attachment.angles = self.angles;
			self->ad_attachment.set (&qfields::angles, self->angles);
			// self.ad_attachment.state = ad_FALSE;
			self->ad_attachment.set (&qfields::state, 0.0f);
		}
		// };
	}
}

// ad/ad_mon_shambler.qc:255
void ad_sham_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_setup_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// setmodel(self.ad_attachment, ad_MODEL_PROJ_SHAMLIT);
		bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_SHAMLIT));
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.state = ad_TRUE;
		self->ad_attachment.set (&qfields::state, G->TRUE_);
	}
	// };
}

// ad/ad_mon_shambler.qc:267
void ad_sham_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.state = ad_FALSE;
		self->ad_attachment.set (&qfields::state, 0.0f);
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_shambler.qc:279
void ad_sham_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_lightning);
	float t3;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_sham_lightning, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t3 = qc::VR_AimCone_Wait (game::self (), G->ad_sham_lightning, G->TRUE_) != 0.0f;
	if (QI (t3))
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_face ();
	qc::ad_ai_face (game::self ());
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment (game::self ());
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E (G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector (E (G->self)->ad_attack_offset);
	// ad_dir = self.enemy.origin + '0 0 16' - ad_org;
	ad_dir = (E (E (G->self)->enemy)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) - ad_org;
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize (ad_dir);
	// if (self.ad_attack_sniper == ad_TRUE)
	if (E (G->self)->ad_attack_sniper == G->TRUE_)
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->cVR_OffHand);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// else self.ad_enemydist = ad_MONAI_SHAMRANGE;
	}
	else
	{
		game::self ().set (&qfields::ad_enemydist, G->VR_TRAILER_CLEAN_RADIUS_);
		// traceline (ad_org, self.origin + ad_dir*self.ad_enemydist, ad_TRUE, self);
	}
	bi::traceline (ad_org, E (G->self)->origin + (ad_dir * E (G->self)->ad_enemydist), G->TRUE_, G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING1);
	qc::WriteByte (to::everyoneLossy (), G->AID_LAVA_NAILS_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) {
	t3 = qc::ad_ai_foundbreakable (G->self, G->trace_ent, G->cVR_OffHand) != 0.0f;
	if (QI (t3))
	{
		// ad_T_Damage (trace_ent, self, self, 80, ad_DAMARMOR);
		qc::ad_T_Damage (G->trace_ent, G->self, G->self, 80.0f, G->TRUE_);
		// };
		return;
	}
	// else ad_LightningDamage (ad_org, trace_endpos, self, 10);
	qc::ad_LightningDamage (ad_org, G->trace_endpos, G->self, 10.0f);
	// };
}

// ad/ad_mon_shambler.qc:325
void ad_sham_casting (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_litframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_casting);
	float ad_litpoint, t0;
	int t1;
	glm::vec3 ad_dir, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) ad_sham_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_sham_create_attachment (self);
	}
	// if (ad_litframe == 0) ad_sham_setup_attachment();
	if (ad_litframe == 0.0f)
	{
		qc::ad_sham_setup_attachment (self);
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// setorigin(self.ad_attachment, self.origin);
	bi::setorigin (self->ad_attachment, self->origin);
	// self.ad_attachment.angles = self.angles;
	self->ad_attachment.set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = ad_litframe;
	self->ad_attachment.set (&qfields::frame, ad_litframe);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos1 = self.origin + ad_attack_vector(ad_leftofs);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (ad_leftofs);
	self.set (&qfields::pos1, v0);
	// self.pos2 = self.origin + ad_attack_vector(ad_rightofs);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (ad_rightofs);
	self.set (&qfields::pos2, v0);
	// ad_dir = normalize(self.pos2 - self.pos1);
	ad_dir = qbi::normalize (self->pos2 - self->pos1);
	// ad_litpoint = vlen(self.pos2 - self.pos1) * random();
	t0 = qbi::vlen (self->pos2 - self->pos1);
	ad_litpoint = t0 * qbi::random ();
	// self.ad_pos3 = self.pos1 + (ad_dir*ad_litpoint);
	self.set (&qfields::ad_pos3, self->pos1 + (ad_dir * ad_litpoint));
	// ad_particle_explode(self.ad_pos3, 5+random()*5, 0.2+random(), ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_SKULLUP);
	t0 = qbi::random () * 5.0f;
	t0 = 5.0f + t0;
	t1 = QI (0.200000003f + qbi::random ());
	qc::ad_particle_explode (self, self->ad_pos3, t0, QF (t1), G->FL_CLIENT_, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// };
}

// ad/ad_mon_shambler.qc:359
static void ad_sham_magic1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_sham_magic1 =[ $magic1, ad_sham_magic2 ] {ad_ai_face();ad_sham_reset_attachment();
	qc::ad_ai_face (self);
	qc::ad_sham_reset_attachment (self);
	// sound (self, ad_CHAN_WEAPON, "shambler/sattck1.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::shambler_sattck1_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_shambler.qc:363
static void ad_sham_magic3_act (Ent self)
{
	// void() ad_sham_magic3 =[ $magic3, ad_sham_magic3b ] {ad_ai_face();
	qc::ad_ai_face (self);
	// ad_sham_casting('-16 42 69','7 0 80',1);};
	qc::ad_sham_casting (self, glm::vec3 (-16.0f, 42.0f, 69.0f), glm::vec3 (7.0f, 0.0f, 80.0f), 1.0f);
}

// ad/ad_mon_shambler.qc:365
static void ad_sham_magic3b_act (Ent self)
{
	// void() ad_sham_magic3b =[ $magic3, ad_sham_magic4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// ad_sham_casting('-14 38 68','8 6 78',2);};
	qc::ad_sham_casting (self, glm::vec3 (-14.0f, 38.0f, 68.0f), glm::vec3 (8.0f, 6.0f, 78.0f), 2.0f);
}

// ad/ad_mon_shambler.qc:367
static void ad_sham_magic4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_sham_magic4 =[ $magic4, ad_sham_magic5 ] {ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	// ad_sham_casting('-22 35 75','6 3 80',3);};
	qc::ad_sham_casting (self, glm::vec3 (-22.0f, 35.0f, 75.0f), glm::vec3 (6.0f, 3.0f, 80.0f), 3.0f);
}

// ad/ad_mon_shambler.qc:375
static void ad_sham_magic11_act (Ent)
{
	QCPP_VM ();
	// void() ad_sham_magic11=[ $magic11,ad_sham_magic12 ] {
	// if (ad_skill == ad_SKILL_NIGHTMARE) ad_sham_lightning();};
	if (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_sham_lightning ();
	}
}

// ad/ad_mon_shambler.qc:389
void ad_sham_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_pain);
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment (self);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_sham_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (G->ad_sham_pain1);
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
			// ad_sham_pain1 ();
			game::playFrame (G->ad_sham_pain1);
		}
		// };
	}
}

// ad/ad_mon_shambler.qc:425
void ad_sham_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sham_die);
	// ad_sham_reset_attachment();
	qc::ad_sham_reset_attachment (game::self ());
	// ad_sham_remove_attachment();
	qc::ad_sham_remove_attachment (game::self ());
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "shambler/sdeath.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_sdeath_wav, 1.0f, G->TRUE_);
		// ad_sham_death1 ();
		game::playFrame (G->ad_sham_death1);
	}
	// };
}

// ad/ad_mon_shambler.qc:472
void ad_monster_shambler ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_shambler);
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
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// self.mdl = "progs/mon_shambler.mdl";
		game::self ().set (&qfields::mdl, qstr::progs_mon_shambler_mdl);
		// self.ad_headmdl = "progs/h_shambler.mdl";  // Large head
		game::self ().set (&qfields::ad_headmdl, qstr::progs_h_shambler_mdl);
		// self.ad_gib1mdl = "progs/gib_blclaw1.mdl";  // Left claw
		game::self ().set (&qfields::ad_gib1mdl, qstr::progs_gib_blclaw1_mdl);
		// self.ad_gib2mdl = "progs/gib_blclaw2.mdl";  // Right claw
		game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_blclaw2_mdl);
		// self.ad_gib3mdl = "progs/gib_blfoot1.mdl";  // foot
		game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_blfoot1_mdl);
		// self.ad_gib4mdl = "progs/gib_blfoot2.mdl";  // foot
		game::self ().set (&qfields::ad_gib4mdl, qstr::progs_gib_blfoot2_mdl);
		// else {
		// self.mdl = "progs/mon_shambler.mdl";
	}
	else
	{
		game::self ().set (&qfields::mdl, qstr::progs_mon_shambler_mdl);
		// self.ad_headmdl = "progs/h_shambler.mdl";  // Large head
		game::self ().set (&qfields::ad_headmdl, qstr::progs_h_shambler_mdl);
		// self.ad_gib1mdl = "progs/gib_shclaw1.mdl";  // Left claw
		game::self ().set (&qfields::ad_gib1mdl, qstr::progs_gib_shclaw1_mdl);
		// self.ad_gib2mdl = "progs/gib_shclaw2.mdl";  // Right claw
		game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_shclaw2_mdl);
		// self.ad_gib3mdl = "progs/gib_shfoot1.mdl";  // foot
		game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_shfoot1_mdl);
		// self.ad_gib4mdl = "progs/gib_shfoot2.mdl";  // foot
		game::self ().set (&qfields::ad_gib4mdl, qstr::progs_gib_shfoot2_mdl);
		// precache_model (self.mdl);
	}
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_SHAMLIT);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SHAMLIT));
	// precache_model ("progs/s_light.mdl");
	bi::precache_model (qstr::progs_s_light_mdl);
	// precache_model ("progs/bolt.mdl");
	bi::precache_model (qstr::progs_bolt_mdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (E (G->self)->ad_gib4mdl);
	// self.lip = random();
	F (OFS_RETURN) = qbi::random ();
	game::self ().set (&qfields::lip, F (OFS_RETURN));
	// if (self.lip < 0.25) self.ad_gib1mdl = self.ad_gib4mdl;
	if (E (G->self)->lip < 0.25f)
	{
		game::self ().set (&qfields::ad_gib1mdl, E (G->self)->ad_gib4mdl);
		// else if (self.lip < 0.5) self.ad_gib2mdl = self.ad_gib4mdl;
	}
	else if (E (G->self)->lip < 0.5f)
	{
		game::self ().set (&qfields::ad_gib2mdl, E (G->self)->ad_gib4mdl);
		// else if (self.lip < 0.75) self.ad_gib3mdl = self.ad_gib4mdl;
	}
	else if (E (G->self)->lip < 0.75f)
	{
		game::self ().set (&qfields::ad_gib3mdl, E (G->self)->ad_gib4mdl);
	}
	// self.ad_idle_sound = "shambler/sidle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::shambler_sidle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound ("shambler/sdeath.wav");
	bi::precache_sound (qstr::shambler_sdeath_wav);
	// self.ad_pain_sound = "shambler/shurt2.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::shambler_shurt2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound ("shambler/sattck1.wav");
	bi::precache_sound (qstr::shambler_sattck1_wav);
	// precache_sound ("shambler/sboom.wav");
	bi::precache_sound (qstr::shambler_sboom_wav);
	// precache_sound ("shambler/melee1.wav");
	bi::precache_sound (qstr::shambler_melee1_wav);
	// precache_sound ("shambler/melee2.wav");
	bi::precache_sound (qstr::shambler_melee2_wav);
	// self.ad_meleehitsound = "shambler/smack.wav";
	game::self ().set (&qfields::ad_meleehitsound, qstr::shambler_smack_wav);
	// precache_sound (self.ad_meleehitsound);
	bi::precache_sound (E (G->self)->ad_meleehitsound);
	// self.ad_sight_sound = "shambler/ssight.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::shambler_ssight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 1;    // New green skin
		game::self ().set (&qfields::ad_exactskin, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_MASSIVE;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->MOVETYPE_BOUNCE_);
	}
	// if (self.health < 1) self.health = ad_HP_MONSHAMBLER;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_TRAILER_CLEAN_RADIUS_);
	}
	// self.ad_gibhealth = -60;
	game::self ().set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one peice
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	game::self ().set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // Long pause on pain
	game::self ().set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_steptype = ad_FS_TYPELARGE;  // Large stomping feet
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_blockudeath = ad_TRUE;   // No player gib sound
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_attack_offset = '0 0 40';  // Between hands
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 40.0f));
	// self.ad_deathstring = " was smashed by a Shambler\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_smashed_by_a_shambler_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_rockets, 0.5f);
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	// self.ad_th_checkattack = ad_ShamCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_ShamCheckAttack);
	// self.ad_th_stand = ad_sham_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_sham_stand1);
	// self.ad_th_walk = ad_sham_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_sham_walk1);
	// self.ad_th_run = ad_sham_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_sham_run1);
	// self.ad_th_die = ad_sham_die;
	game::self ().set (&qfields::ad_th_die, G->ad_sham_die);
	// self.ad_th_melee = ad_sham_melee;
	game::self ().set (&qfields::ad_th_melee, G->ad_sham_melee);
	// self.ad_th_missile = ad_sham_magic1;
	game::self ().set (&qfields::ad_th_missile, G->ad_sham_magic1);
	// self.ad_th_pain = ad_sham_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_sham_pain);
	// self.ad_th_wakeup = ad_sham_wakeup1;
	game::self ().set (&qfields::ad_th_wakeup, G->ad_sham_wakeup1);
	// self.ad_classtype = ad_CT_MONSHAM;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONSHAM);
	// self.ad_classgroup = ad_CG_SHAM;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_SHAM);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_shambler[] = {
	// ad/ad_mon_shambler.qc:42
	{fnum::ad_sham_stand1, 0, fnum::ad_sham_stand2, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_sham_stand2, 1, fnum::ad_sham_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_sham_stand3, 2, fnum::ad_sham_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_sham_stand4, 3, fnum::ad_sham_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_sham_stand5, 4, fnum::ad_sham_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_sham_stand6, 5, fnum::ad_sham_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_sham_stand7, 6, fnum::ad_sham_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_sham_stand8, 7, fnum::ad_sham_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_sham_stand9, 8, fnum::ad_sham_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_sham_stand10, 9, fnum::ad_sham_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_sham_stand11, 10, fnum::ad_sham_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_sham_stand12, 11, fnum::ad_sham_stand13, [] (Ent) { qc::ad_ai_stand (); }}, // $stand12
	{fnum::ad_sham_stand13, 12, fnum::ad_sham_stand14, [] (Ent) { qc::ad_ai_stand (); }}, // $stand13
	{fnum::ad_sham_stand14, 13, fnum::ad_sham_stand15, [] (Ent) { qc::ad_ai_stand (); }}, // $stand14
	{fnum::ad_sham_stand15, 14, fnum::ad_sham_stand16, [] (Ent) { qc::ad_ai_stand (); }}, // $stand15
	{fnum::ad_sham_stand16, 15, fnum::ad_sham_stand17, [] (Ent) { qc::ad_ai_stand (); }}, // $stand16
	{fnum::ad_sham_stand17, 16, fnum::ad_sham_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand17

	// ad/ad_mon_shambler.qc:61
	{fnum::ad_sham_walk1, 17, fnum::ad_sham_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (10.0f); }}, // $walk1
	{fnum::ad_sham_walk2, 18, fnum::ad_sham_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (9.0f); }}, // $walk2
	{fnum::ad_sham_walk3, 19, fnum::ad_sham_walk4, [] (Ent) { qc::ad_ai_walk (9.0f); }}, // $walk3
	{fnum::ad_sham_walk4, 20, fnum::ad_sham_walk5, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk4
	{fnum::ad_sham_walk5, 21, fnum::ad_sham_walk6, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk5
	{fnum::ad_sham_walk6, 22, fnum::ad_sham_walk7, [] (Ent) { qc::ad_ai_walk (12.0f); }}, // $walk6
	{fnum::ad_sham_walk7, 23, fnum::ad_sham_walk8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walk7
	{fnum::ad_sham_walk8, 24, fnum::ad_sham_walk9, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_sham_walk9, 25, fnum::ad_sham_walk10, [] (Ent) { qc::ad_ai_walk (13.0f); }}, // $walk9
	{fnum::ad_sham_walk10, 26, fnum::ad_sham_walk11, [] (Ent) { qc::ad_ai_walk (9.0f); }}, // $walk10
	{fnum::ad_sham_walk11, 27, fnum::ad_sham_walk12, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $walk11
	{fnum::ad_sham_walk12, 28, fnum::ad_sham_walk1, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $walk12

	// ad/ad_mon_shambler.qc:75
	{fnum::ad_sham_run1, 29, fnum::ad_sham_run2, [] (Ent self) { qc::ad_sham_reset_attachment (self); qc::ad_monster_idle_sound (game::self ()); qc::ad_ai_run (20.0f); }}, // $run1
	{fnum::ad_sham_run2, 30, fnum::ad_sham_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (24.0f); }}, // $run2
	{fnum::ad_sham_run3, 31, fnum::ad_sham_run4, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run3
	{fnum::ad_sham_run4, 32, fnum::ad_sham_run5, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run4
	{fnum::ad_sham_run5, 33, fnum::ad_sham_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (24.0f); }}, // $run5
	{fnum::ad_sham_run6, 34, fnum::ad_sham_run1, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run6

	// ad/ad_mon_shambler.qc:148
	{fnum::ad_sham_smash1, 35, fnum::ad_sham_smash2, ad_sham_smash1_act}, // $smash1
	{fnum::ad_sham_smash2, 36, fnum::ad_sham_smash3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 6.0f); }}, // $smash2
	{fnum::ad_sham_smash3, 37, fnum::ad_sham_smash4, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $smash3
	{fnum::ad_sham_smash4, 38, fnum::ad_sham_smash5, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $smash4
	{fnum::ad_sham_smash5, 39, fnum::ad_sham_smash6, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $smash5
	{fnum::ad_sham_smash6, 40, fnum::ad_sham_smash7, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash6
	{fnum::ad_sham_smash7, 41, fnum::ad_sham_smash8, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash7
	{fnum::ad_sham_smash8, 42, fnum::ad_sham_smash9, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash8
	{fnum::ad_sham_smash9, 43, fnum::ad_sham_smash10, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash9
	{fnum::ad_sham_smash10, 44, fnum::ad_sham_smash11, [] (Ent) { QCPP_VM (); qc::ad_sham_meleeattack (G->TRUE_, 0.0f); }}, // $smash10
	{fnum::ad_sham_smash11, 45, fnum::ad_sham_smash12, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $smash11
	{fnum::ad_sham_smash12, 46, fnum::ad_sham_run1, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $smash12

	// ad/ad_mon_shambler.qc:163
	{fnum::ad_sham_swingl1, 56, fnum::ad_sham_swingl2, ad_sham_swingl1_act}, // $swingl1
	{fnum::ad_sham_swingl2, 57, fnum::ad_sham_swingl3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 3.0f); }}, // $swingl2
	{fnum::ad_sham_swingl3, 58, fnum::ad_sham_swingl4, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $swingl3
	{fnum::ad_sham_swingl4, 59, fnum::ad_sham_swingl5, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $swingl4
	{fnum::ad_sham_swingl5, 60, fnum::ad_sham_swingl6, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $swingl5
	{fnum::ad_sham_swingl6, 61, fnum::ad_sham_swingl7, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $swingl6
	{fnum::ad_sham_swingl7, 62, fnum::ad_sham_swingl8, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 5.0f); qc::ad_sham_meleeattack (G->VR_ATT_DAGGER_, 250.0f); }}, // $swingl7
	{fnum::ad_sham_swingl8, 63, fnum::ad_sham_swingl9, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $swingl8
	{fnum::ad_sham_swingl9, 64, fnum::ad_sham_run1, ad_sham_swingl9_act}, // $swingl9

	// ad/ad_mon_shambler.qc:183
	{fnum::ad_sham_swingr1, 47, fnum::ad_sham_swingr2, ad_sham_swingr1_act}, // $swingr1
	{fnum::ad_sham_swingr2, 48, fnum::ad_sham_swingr3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 8.0f); }}, // $swingr2
	{fnum::ad_sham_swingr3, 49, fnum::ad_sham_swingr4, [] (Ent self) { qc::ad_ai_charge (self, 14.0f); }}, // $swingr3
	{fnum::ad_sham_swingr4, 50, fnum::ad_sham_swingr5, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $swingr4
	{fnum::ad_sham_swingr5, 51, fnum::ad_sham_swingr6, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $swingr5
	{fnum::ad_sham_swingr6, 52, fnum::ad_sham_swingr7, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $swingr6
	{fnum::ad_sham_swingr7, 53, fnum::ad_sham_swingr8, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 6.0f); qc::ad_sham_meleeattack (G->VR_ATT_DAGGER_, -250.0f); }}, // $swingr7
	{fnum::ad_sham_swingr8, 54, fnum::ad_sham_swingr9, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $swingr8
	{fnum::ad_sham_swingr9, 55, fnum::ad_sham_run1, ad_sham_swingr9_act}, // $swingr9

	// ad/ad_mon_shambler.qc:359
	{fnum::ad_sham_magic1, 65, fnum::ad_sham_magic2, ad_sham_magic1_act}, // $magic1
	{fnum::ad_sham_magic2, 66, fnum::ad_sham_magic3, [] (Ent self) { qc::ad_sham_casting (self, glm::vec3 (0.0f, 43.0f, 61.0f), glm::vec3 (16.0f, -4.0f, 75.0f), 0.0f); }}, // $magic2
	{fnum::ad_sham_magic3, 67, fnum::ad_sham_magic3b, ad_sham_magic3_act}, // $magic3

	// ad/ad_mon_shambler.qc:365
	{fnum::ad_sham_magic3b, 67, fnum::ad_sham_magic4, ad_sham_magic3b_act}, // $magic3

	// ad/ad_mon_shambler.qc:367
	{fnum::ad_sham_magic4, 68, fnum::ad_sham_magic5, ad_sham_magic4_act}, // $magic4
	{fnum::ad_sham_magic5, 69, fnum::ad_sham_magic6, [] (Ent self) { qc::ad_sham_casting (self, glm::vec3 (-3.0f, 26.0f, 88.0f), glm::vec3 (19.0f, -9.0f, 81.0f), 4.0f); }}, // $magic5
	{fnum::ad_sham_magic6, 70, fnum::ad_sham_magic9, [] (Ent) { QCPP_VM (); qc::ad_sham_lightning (); qc::sound (G->self, G->TRUE_, qstr::shambler_sboom_wav, 1.0f, G->TRUE_); }}, // $magic6
	{fnum::ad_sham_magic9, 73, fnum::ad_sham_magic10, [] (Ent) { qc::ad_sham_lightning (); }}, // $magic9
	{fnum::ad_sham_magic10, 74, fnum::ad_sham_magic11, [] (Ent) { QCPP_VM (); qc::ad_sham_lightning (); qc::ad_monster_footstep (game::self (), G->cVR_OffHand); }}, // $magic10
	{fnum::ad_sham_magic11, 75, fnum::ad_sham_magic12, ad_sham_magic11_act}, // $magic11
	{fnum::ad_sham_magic12, 76, fnum::ad_sham_run1}, // $magic12

	// ad/ad_mon_shambler.qc:380
	{fnum::ad_sham_pain1, 77, fnum::ad_sham_pain2}, // $pain1
	{fnum::ad_sham_pain2, 78, fnum::ad_sham_pain3}, // $pain2
	{fnum::ad_sham_pain3, 79, fnum::ad_sham_pain4}, // $pain3
	{fnum::ad_sham_pain4, 80, fnum::ad_sham_pain5}, // $pain4
	{fnum::ad_sham_pain5, 81, fnum::ad_sham_pain6}, // $pain5
	{fnum::ad_sham_pain6, 82, fnum::ad_sham_run1}, // $pain6

	// ad/ad_mon_shambler.qc:410
	{fnum::ad_sham_death1, 83, fnum::ad_sham_death2}, // $death1
	{fnum::ad_sham_death2, 84, fnum::ad_sham_death3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_sham_death3, 85, fnum::ad_sham_death4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_sham_death4, 86, fnum::ad_sham_death5}, // $death4
	{fnum::ad_sham_death5, 87, fnum::ad_sham_death6}, // $death5
	{fnum::ad_sham_death6, 88, fnum::ad_sham_death7}, // $death6
	{fnum::ad_sham_death7, 89, fnum::ad_sham_death8}, // $death7
	{fnum::ad_sham_death8, 90, fnum::ad_sham_death9}, // $death8
	{fnum::ad_sham_death9, 91, fnum::ad_sham_death10}, // $death9
	{fnum::ad_sham_death10, 92, fnum::ad_sham_death11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death10
	{fnum::ad_sham_death11, 93, fnum::ad_sham_death11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death11

	// ad/ad_mon_shambler.qc:461
	{fnum::ad_sham_wakeup1, 41, fnum::ad_sham_wakeup2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_melee1_wav, 1.0f, G->TRUE_); }}, // $smash7
	{fnum::ad_sham_wakeup2, 43, fnum::ad_sham_wakeup3}, // $smash9
	{fnum::ad_sham_wakeup3, 44, fnum::ad_sham_wakeup4}, // $smash10
	{fnum::ad_sham_wakeup4, 45, fnum::ad_sham_wakeup5}, // $smash11
	{fnum::ad_sham_wakeup5, 46, fnum::ad_sham_run1}, // $smash12
};
// clang-format on
extern const game::FrameTable ad_mon_shambler_frames {frames_ad_mon_shambler, (int)Q_COUNTOF (frames_ad_mon_shambler)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_sham_meleeattack ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_meleeattack (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_sham_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_melee (game::self ());
	QCPP_DONEG ();
}
void ad_sham_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sham_reset_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_reset_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sham_setup_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_setup_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sham_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_sham_lightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_lightning ();
	QCPP_DONEG ();
}
void ad_sham_casting ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_casting (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_sham_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_sham_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_sham_die ();
	QCPP_DONEG ();
}
void ad_monster_shambler ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_shambler ();
	QCPP_DONEG ();
}
} // namespace qct
