// ad_mon_drole.cpp -- the game code of QuakeC's ad/ad_mon_drole.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_drole.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_drole.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int ad_drole_standA1 = 14824;
constexpr int ad_drole_standA2 = 14825;
constexpr int ad_drole_standA3 = 14826;
constexpr int ad_drole_standA4 = 14827;
constexpr int ad_drole_standA5 = 14828;
constexpr int ad_drole_standA6 = 14829;
constexpr int ad_drole_standA7 = 14830;
constexpr int ad_drole_standA8 = 14831;
constexpr int ad_drole_standA9 = 14832;
constexpr int ad_drole_standA10 = 14833;
constexpr int ad_drole_standA11 = 14834;
constexpr int ad_drole_standA12 = 14835;
constexpr int ad_drole_standA13 = 14836;
constexpr int ad_drole_standA14 = 14837;
constexpr int ad_drole_standA15 = 14838;
constexpr int ad_drole_standA16 = 14839;
constexpr int ad_drole_standA17 = 14840;
constexpr int ad_drole_standA18 = 14841;
constexpr int ad_drole_standA19 = 14842;
constexpr int ad_drole_standA20 = 14843;
constexpr int ad_drole_standA21 = 14844;
constexpr int ad_drole_standA22 = 14845;
constexpr int ad_drole_standA23 = 14846;
constexpr int ad_drole_standA24 = 14847;
constexpr int ad_drole_standA25 = 14848;
constexpr int ad_drole_standA26 = 14849;
constexpr int ad_drole_standA27 = 14850;
constexpr int ad_drole_standA28 = 14851;
constexpr int ad_drole_standA29 = 14852;
constexpr int ad_drole_standA30 = 14853;
constexpr int ad_drole_standB1 = 14854;
constexpr int ad_drole_standB2 = 14855;
constexpr int ad_drole_standB3 = 14856;
constexpr int ad_drole_standB4 = 14857;
constexpr int ad_drole_standB5 = 14858;
constexpr int ad_drole_standB6 = 14859;
constexpr int ad_drole_standB7 = 14860;
constexpr int ad_drole_standB8 = 14861;
constexpr int ad_drole_standB9 = 14862;
constexpr int ad_drole_standB10 = 14863;
constexpr int ad_drole_standB11 = 14864;
constexpr int ad_drole_standB12 = 14865;
constexpr int ad_drole_standB13 = 14866;
constexpr int ad_drole_standB14 = 14867;
constexpr int ad_drole_standB15 = 14868;
constexpr int ad_drole_standB16 = 14869;
constexpr int ad_drole_standB17 = 14870;
constexpr int ad_drole_standB18 = 14871;
constexpr int ad_drole_standB19 = 14872;
constexpr int ad_drole_standB20 = 14873;
constexpr int ad_drole_standB21 = 14874;
constexpr int ad_drole_standB22 = 14875;
constexpr int ad_drole_standB23 = 14876;
constexpr int ad_drole_standB24 = 14877;
constexpr int ad_drole_standB25 = 14878;
constexpr int ad_drole_standB26 = 14879;
constexpr int ad_drole_standB27 = 14880;
constexpr int ad_drole_standB28 = 14881;
constexpr int ad_drole_standB29 = 14882;
constexpr int ad_drole_standB30 = 14883;
constexpr int ad_drole_standB31 = 14884;
constexpr int ad_drole_standB32 = 14885;
constexpr int ad_drole_standB33 = 14886;
constexpr int ad_drole_standB34 = 14887;
constexpr int ad_drole_standB35 = 14888;
constexpr int ad_drole_standB36 = 14889;
constexpr int ad_drole_standB37 = 14890;
constexpr int ad_drole_standB38 = 14891;
constexpr int ad_drole_standB39 = 14892;
constexpr int ad_drole_standB40 = 14893;
constexpr int ad_drole_standC1 = 14894;
constexpr int ad_drole_standC2 = 14895;
constexpr int ad_drole_standC3 = 14896;
constexpr int ad_drole_standC4 = 14897;
constexpr int ad_drole_standC5 = 14898;
constexpr int ad_drole_standC6 = 14899;
constexpr int ad_drole_standC7 = 14900;
constexpr int ad_drole_standC8 = 14901;
constexpr int ad_drole_standC9 = 14902;
constexpr int ad_drole_standC10 = 14903;
constexpr int ad_drole_standC11 = 14904;
constexpr int ad_drole_standC12 = 14905;
constexpr int ad_drole_standC13 = 14906;
constexpr int ad_drole_standC14 = 14907;
constexpr int ad_drole_standC15 = 14908;
constexpr int ad_drole_standC16 = 14909;
constexpr int ad_drole_standC17 = 14910;
constexpr int ad_drole_standC18 = 14911;
constexpr int ad_drole_standC19 = 14912;
constexpr int ad_drole_standC20 = 14913;
constexpr int ad_drole_standC21 = 14914;
constexpr int ad_drole_standC22 = 14915;
constexpr int ad_drole_standC23 = 14916;
constexpr int ad_drole_standC24 = 14917;
constexpr int ad_drole_standC25 = 14918;
constexpr int ad_drole_standC26 = 14919;
constexpr int ad_drole_standC27 = 14920;
constexpr int ad_drole_standC28 = 14921;
constexpr int ad_drole_standC29 = 14922;
constexpr int ad_drole_standC30 = 14923;
constexpr int ad_drole_walk1 = 14924;
constexpr int ad_drole_walk2 = 14925;
constexpr int ad_drole_walk3 = 14926;
constexpr int ad_drole_walk4 = 14927;
constexpr int ad_drole_walk5 = 14928;
constexpr int ad_drole_walk6 = 14929;
constexpr int ad_drole_walk7 = 14930;
constexpr int ad_drole_walk8 = 14931;
constexpr int ad_drole_rage1 = 14932;
constexpr int ad_drole_rage2 = 14933;
constexpr int ad_drole_rage3 = 14934;
constexpr int ad_drole_rage4 = 14935;
constexpr int ad_drole_rage5 = 14936;
constexpr int ad_drole_rage6 = 14937;
constexpr int ad_drole_rage7 = 14938;
constexpr int ad_drole_rage8 = 14939;
constexpr int ad_drole_run1 = 14940;
constexpr int ad_drole_run2 = 14941;
constexpr int ad_drole_run3 = 14942;
constexpr int ad_drole_run4 = 14943;
constexpr int ad_drole_run5 = 14944;
constexpr int ad_drole_run6 = 14945;
constexpr int ad_drole_run7 = 14946;
constexpr int ad_drole_run8 = 14947;
constexpr int ad_drole_run = 14948;
constexpr int ad_drole_claw = 14949;
constexpr int ad_drole_charge = 14950;
constexpr int ad_drole_clawR1 = 14951;
constexpr int ad_drole_clawR2 = 14952;
constexpr int ad_drole_clawR3 = 14953;
constexpr int ad_drole_clawR4 = 14954;
constexpr int ad_drole_clawR5 = 14955;
constexpr int ad_drole_clawR6 = 14956;
constexpr int ad_drole_clawR7 = 14957;
constexpr int ad_drole_clawR8 = 14958;
constexpr int ad_drole_clawR9 = 14959;
constexpr int ad_drole_clawR10 = 14960;
constexpr int ad_drole_clawR11 = 14961;
constexpr int ad_drole_clawR12 = 14962;
constexpr int ad_drole_clawR13 = 14963;
constexpr int ad_drole_clawR14 = 14964;
constexpr int ad_drole_clawR15 = 14965;
constexpr int ad_drole_clawR16 = 14966;
constexpr int ad_drole_clawL1 = 14967;
constexpr int ad_drole_clawL2 = 14968;
constexpr int ad_drole_clawL3 = 14969;
constexpr int ad_drole_clawL4 = 14970;
constexpr int ad_drole_clawL5 = 14971;
constexpr int ad_drole_clawL6 = 14972;
constexpr int ad_drole_clawL7 = 14973;
constexpr int ad_drole_clawL8 = 14974;
constexpr int ad_drole_clawL9 = 14975;
constexpr int ad_drole_clawL10 = 14976;
constexpr int ad_drole_clawL11 = 14977;
constexpr int ad_drole_clawL12 = 14978;
constexpr int ad_drole_clawL13 = 14979;
constexpr int ad_drole_clawL14 = 14980;
constexpr int ad_drole_clawL15 = 14981;
constexpr int ad_drole_clawL16 = 14982;
constexpr int ad_drole_melee = 14983;
constexpr int ad_drole_rocket1 = 14984;
constexpr int ad_drole_rocket2 = 14985;
constexpr int ad_drole_rocket3 = 14986;
constexpr int ad_drole_rocket4 = 14987;
constexpr int ad_drole_fire = 14988;
constexpr int ad_drole_magic1 = 14989;
constexpr int ad_drole_magic2 = 14990;
constexpr int ad_drole_magic3 = 14991;
constexpr int ad_drole_magic4 = 14992;
constexpr int ad_drole_magic5 = 14993;
constexpr int ad_drole_magic6 = 14994;
constexpr int ad_drole_magic7 = 14995;
constexpr int ad_drole_magic8 = 14996;
constexpr int ad_drole_magic9 = 14997;
constexpr int ad_drole_pain1 = 14998;
constexpr int ad_drole_pain2 = 14999;
constexpr int ad_drole_pain3 = 15000;
constexpr int ad_drole_pain4 = 15001;
constexpr int ad_drole_pain5 = 15002;
constexpr int ad_drole_pain6 = 15003;
constexpr int ad_drole_pain = 15004;
constexpr int ad_drole_death1 = 15005;
constexpr int ad_drole_death2 = 15006;
constexpr int ad_drole_death3 = 15007;
constexpr int ad_drole_death4 = 15008;
constexpr int ad_drole_death5 = 15009;
constexpr int ad_drole_death6 = 15010;
constexpr int ad_drole_death7 = 15011;
constexpr int ad_drole_death8 = 15012;
constexpr int ad_drole_death9 = 15013;
constexpr int ad_drole_death10 = 15014;
constexpr int ad_drole_death11 = 15015;
constexpr int ad_drole_death12 = 15016;
constexpr int ad_drole_death13 = 15017;
constexpr int ad_drole_death14 = 15018;
constexpr int ad_drole_death15 = 15019;
constexpr int ad_drole_death16 = 15020;
constexpr int ad_drole_death17 = 15021;
constexpr int ad_drole_death18 = 15022;
constexpr int ad_drole_death19 = 15023;
constexpr int ad_drole_death20 = 15024;
constexpr int ad_drole_death21 = 15025;
constexpr int ad_drole_death22 = 15026;
constexpr int ad_drole_death23 = 15027;
constexpr int ad_drole_death24 = 15028;
constexpr int ad_drole_death25 = 15029;
constexpr int ad_drole_death26 = 15030;
constexpr int ad_drole_die = 15031;
constexpr int ad_monster_drole = 15032;
constexpr int ad_SUB_Remove = 9731;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm drole_death_wav {68996}; // "drole/death.wav"
constexpr game::StrImm drole_enrage_wav {68995}; // "drole/enrage.wav"
constexpr game::StrImm drole_fire_wav {68994}; // "drole/fire.wav"
constexpr game::StrImm drole_idle_wav {69002}; // "drole/idle.wav"
constexpr game::StrImm drole_pain_wav {69003}; // "drole/pain.wav"
constexpr game::StrImm drole_r_explode_wav {67647}; // "drole/r_explode.wav"
constexpr game::StrImm drole_sight_wav {69004}; // "drole/sight.wav"
constexpr game::StrImm drole_strike1_wav {68992}; // "drole/strike1.wav"
constexpr game::StrImm drole_strike2_wav {68993}; // "drole/strike2.wav"
constexpr game::StrImm drole_swipe_wav {68991}; // "drole/swipe.wav"
constexpr game::StrImm progs_gib_drolearm1_mdl {68999}; // "progs/gib_drolearm1.mdl"
constexpr game::StrImm progs_gib_drolearm2_mdl {69000}; // "progs/gib_drolearm2.mdl"
constexpr game::StrImm progs_gib_droleleg1_mdl {69001}; // "progs/gib_droleleg1.mdl"
constexpr game::StrImm progs_h_drole_mdl {68998}; // "progs/h_drole.mdl"
constexpr game::StrImm progs_mon_drole_mdl {68997}; // "progs/mon_drole.mdl"
constexpr game::StrImm was_decimated_by_a_drole_nl {69008}; // " was decimated by a Drole\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_drole.qc:167
static void ad_drole_standC30_act (Ent)
{
	QCPP_VM ();
	// void() ad_drole_standC30 =[ $standC30, ad_drole_standC1 ] {
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lefty, F (OFS_RETURN));
		// if (self.lefty < 0.3) self.think = ad_drole_standA1;
		if (E (G->self)->lefty < 0.300000012f)
		{
			game::self ().set (&qfields::think, G->ad_drole_standA1);
			// else if (self.lefty < 0.6) self.think = ad_drole_standB1;
		}
		else if (E (G->self)->lefty < 0.600000024f)
		{
			game::self ().set (&qfields::think, G->ad_drole_standB1);
			// else self.think = ad_drole_standC1;
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_drole_standC1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_drole.qc:180
static void ad_drole_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_drole_walk1 =[ $walk1, ad_drole_walk2 ] {ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// ad_monster_idle_sound(); ad_ai_walk(10);};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (10.0f);
}

// ad/ad_mon_drole.qc:219
void ad_drole_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_run);
	// if (self.ad_attack_rage) ad_drole_rage1();
	if (E (G->self)->ad_attack_rage != 0.0f)
	{
		game::playFrame (G->ad_drole_rage1);
		// };
		return;
	}
	// else ad_drole_run1();
	game::playFrame (G->ad_drole_run1);
	// };
}

// ad/ad_mon_drole.qc:228
void ad_drole_claw (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_claw);
	float ad_ldmg;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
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
	// ad_ai_damagebreakable(50);   // Damage any breakables
	qc::ad_ai_damagebreakable (50.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDROLE1,ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE) // AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F (OFS_RETURN) = qc::ad_ai_checkmelee (game::self (), G->VR_GREN_BOUNCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI (!qc::VR_MeleeBlow (game::self (), F (OFS_RETURN), float (ad_side != 0.0f), G->cVR_OffHand));
	// || !self.enemy.takedamage) {
	if (!t0)
	{
		t1 = QI (!E (E (G->self)->enemy)->takedamage);
	}
	if (QF (t0) || QF (t1))
	{
		// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "drole/strike1.wav", 1, ad_ATTN_NORM);
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::sound (G->self, G->TRUE_, qstr::drole_strike1_wav, 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_WEAPON, "drole/strike2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::drole_strike2_wav, 1.0f, G->TRUE_);
		// ad_ldmg = 12 + 6*random();
	}
	t0 = QI (6.0f * qbi::random ());
	ad_ldmg = 12.0f + QF (t0);
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// };
}

// ad/ad_mon_drole.qc:256
void ad_drole_charge (Ent self, float ad_ragespd)
{
	const FnFrame frame (fnum::ad_drole_charge);
	// if (self.ad_attack_rage) ad_ai_charge(ad_ragespd);
	if (self->ad_attack_rage != 0.0f)
	{
		qc::ad_ai_charge (self, ad_ragespd);
		// }
		return;
	}
	// else ad_ai_charge(rint(ad_ragespd*0.7));
	qc::ad_ai_charge (self, qbi::rint (ad_ragespd * 0.699999988f));
	// }
}

// ad/ad_mon_drole.qc:265
static void ad_drole_clawR2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_drole_clawR2 = [ $clawR2, ad_drole_clawR3 ] {ad_drole_charge(26);
	qc::ad_drole_charge (self, 26.0f);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_drole.qc:276
static void ad_drole_clawR11_act (Ent)
{
	QCPP_VM ();
	// void() ad_drole_clawR11 = [ $clawR11, ad_drole_clawR12 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_drole_charge (game::self (), 30.0f);
	// ad_drole_claw(-250);};
	qc::ad_drole_claw (-250.0f);
}

// ad/ad_mon_drole.qc:280
static void ad_drole_clawR14_act (Ent self)
{
	QCPP_VM ();
	// void() ad_drole_clawR14 = [ $clawR14, ad_drole_clawR15 ] {ad_drole_charge(26);
	qc::ad_drole_charge (self, 26.0f);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_drole.qc:283
static void ad_drole_clawR16_act (Ent self)
{
	QCPP_VM ();
	// void() ad_drole_clawR16 = [ $clawR16, ad_drole_run ] {ad_drole_charge(28);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	bool t0;
	qc::ad_drole_charge (self, 28.0f);
	// if (random() < 0.5 && ad_ai_checkmelee(ad_MONAI_MELEEDROLE2, ad_MONAI_MELEEZTALL) &&
	t0 = qbi::random () < 0.5f && qc::ad_ai_checkmelee (self, G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (t0)
	{
		// self.enemy.health > 0 && ad_visible(self.enemy)) ad_drole_clawL1();
		t1 = QI (E (self->enemy)->health > 0.0f);
	}
	if ((t0 && QF (t1)) && qc::ad_visible (self, self->enemy))
	{
		game::playFrame (G->ad_drole_clawL1, self);
	}
	// };
}

// ad/ad_mon_drole.qc:290
static void ad_drole_clawL2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_drole_clawL2 = [ $clawL2, ad_drole_clawL3 ] {ad_drole_charge(26);
	qc::ad_drole_charge (self, 26.0f);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_drole.qc:301
static void ad_drole_clawL11_act (Ent)
{
	QCPP_VM ();
	// void() ad_drole_clawL11 = [ $clawL11, ad_drole_clawL12 ] {ad_monster_footstep(ad_FALSE);ad_drole_charge(30);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_drole_charge (game::self (), 30.0f);
	// ad_drole_claw(250);};
	qc::ad_drole_claw (250.0f);
}

// ad/ad_mon_drole.qc:305
static void ad_drole_clawL14_act (Ent self)
{
	QCPP_VM ();
	// void() ad_drole_clawL14 = [ $clawL14, ad_drole_clawL15 ] {ad_drole_charge(26);
	qc::ad_drole_charge (self, 26.0f);
	// sound (self, ad_CHAN_WEAPON, "drole/swipe.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::drole_swipe_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_drole.qc:308
static void ad_drole_clawL16_act (Ent self)
{
	QCPP_VM ();
	// void() ad_drole_clawL16 = [ $clawL16, ad_drole_run ] {ad_drole_charge(28);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	bool t0;
	qc::ad_drole_charge (self, 28.0f);
	// if (random() < 0.5 && ad_ai_checkmelee(ad_MONAI_MELEEDROLE2, ad_MONAI_MELEEZTALL) &&
	t0 = qbi::random () < 0.5f && qc::ad_ai_checkmelee (self, G->MIN_CHARMER_DISTANCE_, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	if (t0)
	{
		// self.enemy.health > 0 && ad_visible(self.enemy)) ad_drole_clawR1();
		t1 = QI (E (self->enemy)->health > 0.0f);
	}
	if ((t0 && QF (t1)) && qc::ad_visible (self, self->enemy))
	{
		game::playFrame (G->ad_drole_clawR1, self);
	}
	// };
}

// ad/ad_mon_drole.qc:315
void ad_drole_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_melee);
	bool t0;
	// if (random() < 0.5) ad_drole_clawR1();
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		game::playFrame (G->ad_drole_clawR1);
		// };
		return;
	}
	// else ad_drole_clawL1();
	game::playFrame (G->ad_drole_clawL1);
	// };
}

// ad/ad_mon_drole.qc:331
static void ad_drole_rocket4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_drole_rocket4 = [ 3, ad_SUB_Remove ] {
	// self.nextthink = time + 5;
	self.set (&qfields::nextthink, G->time + 5.0f);
	// if (ad_skill == ad_SKILL_EASY) self.velocity = self.velocity * 3.5;
	if (G->ad_skill == G->cVR_OffHand)
	{
		self.set (&qfields::velocity, self->velocity * 3.5f);
		// };
		return;
	}
	// else self.velocity = self.velocity * 4.5;
	self.set (&qfields::velocity, self->velocity * 4.5f);
	// };
}

// ad/ad_mon_drole.qc:339
void ad_drole_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_fire);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_avel, v0;
	// if (VR_AimCone_Wait(ad_drole_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_drole_fire, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_attack_speed = 80;
	self.set (&qfields::ad_attack_speed, 80.0f);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize((self.ad_attack_track + '0 0 -8') - ad_org);
	ad_dir = qbi::normalize ((self->ad_attack_track + glm::vec3 (0.0f, 0.0f, -8.0f)) - ad_org);
	// ad_avel = ad_avel = ad_vecrand(100,200,ad_FALSE);
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand));
	ad_avel = QV (OFS_RETURN);
	ad_avel = QV (OFS_RETURN);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_DROLE, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_DROLE, self->ad_attack_speed);
	// };
}

// ad/ad_mon_drole.qc:356
static void ad_drole_magic1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_drole_magic1 = [ $magic1, ad_drole_magic2 ] {
	glm::vec3 v0;
	// self.ad_attack_track = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// sound(self, ad_CHAN_WEAPON, "drole/fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::drole_fire_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_drole.qc:379
void ad_drole_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (self.ad_attack_rage) sound (self, ad_CHAN_VOICE, "drole/enrage.wav", 0.5, ad_ATTN_NORM);
		if (self->ad_attack_rage != 0.0f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::drole_enrage_wav, 0.5f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) ad_drole_pain1 ();
		}
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (G->ad_drole_pain1, self);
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
			// ad_drole_pain1 ();
			game::playFrame (G->ad_drole_pain1, self);
		}
		// };
	}
}

// ad/ad_mon_drole.qc:429
void ad_drole_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_drole_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "drole/death.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::drole_death_wav, 1.0f, G->TRUE_);
		// ad_drole_death1 ();
		game::playFrame (G->ad_drole_death1);
	}
	// };
}

// ad/ad_mon_drole.qc:444
void ad_monster_drole ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_drole);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_drole.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_drole_mdl);
	// self.ad_headmdl = "progs/h_drole.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_drole_mdl);
	// self.ad_gib1mdl = "progs/gib_drolearm1.mdl"; // Top arm (pose 1)
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_drolearm1_mdl);
	// self.ad_gib2mdl = "progs/gib_drolearm2.mdl"; // Top arm (pose 2)
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_drolearm2_mdl);
	// self.ad_gib3mdl = "progs/gib_droleleg1.mdl"; // stretched out leg
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_droleleg1_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (ad_MODEL_PROJ_DROLE);  // growing fireball
	bi::precache_model (Str (G->ad_MODEL_PROJ_DROLE));
	// self.ad_idle_sound = "drole/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::drole_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("drole/enrage.wav"); // sight2.wav
	bi::precache_sound (qstr::drole_enrage_wav);
	// precache_sound ("drole/death.wav");
	bi::precache_sound (qstr::drole_death_wav);
	// self.ad_pain_sound = "drole/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::drole_pain_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("drole/fire.wav");  // Launch rockets
	bi::precache_sound (qstr::drole_fire_wav);
	// precache_sound ("drole/r_explode.wav"); // unique explosion sound
	bi::precache_sound (qstr::drole_r_explode_wav);
	// precache_sound ("drole/strike1.wav"); // melee impacts
	bi::precache_sound (qstr::drole_strike1_wav);
	// precache_sound ("drole/strike2.wav");
	bi::precache_sound (qstr::drole_strike2_wav);
	// precache_sound ("drole/swipe.wav");  // Missed melee
	bi::precache_sound (qstr::drole_swipe_wav);
	// self.ad_sight_sound = "drole/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::drole_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_DROLEGRN); // growing poisonball
		bi::precache_model (Str (G->ad_MODEL_PROJ_DROLEGRN));
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GIANT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->FL_CLIENT_);
	}
	// if (self.health < 1) self.health = 500;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 500.0f);
	}
	// self.ad_gibhealth = -60;    // Hard to gib
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;    // takes alot to pain
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy feet
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_attack_offset = '0 0 34';  // Middle of chest
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 34.0f));
	// self.ad_deathstring = " was decimated by a Drole\n";
	self.set (&qfields::ad_deathstring, qstr::was_decimated_by_a_drole_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DroleCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DroleCheckAttack);
	// self.ad_th_stand = ad_drole_standC1;
	self.set (&qfields::ad_th_stand, G->ad_drole_standC1);
	// self.ad_th_walk = ad_drole_walk1;
	self.set (&qfields::ad_th_walk, G->ad_drole_walk1);
	// self.ad_th_run = ad_drole_run;
	self.set (&qfields::ad_th_run, G->ad_drole_run);
	// self.ad_th_melee = ad_drole_melee;  // Claw attack
	self.set (&qfields::ad_th_melee, G->ad_drole_melee);
	// self.ad_th_missile = ad_drole_magic1;  // Fireball incoming!
	self.set (&qfields::ad_th_missile, G->ad_drole_magic1);
	// self.ad_th_updmissile = ad_drole_rocket1; // Update flying rocket
	self.set (&qfields::ad_th_updmissile, G->ad_drole_rocket1);
	// self.ad_th_pain = ad_drole_pain;
	self.set (&qfields::ad_th_pain, G->ad_drole_pain);
	// self.ad_th_die = ad_drole_die;
	self.set (&qfields::ad_th_die, G->ad_drole_die);
	// self.ad_classtype = ad_CT_MONDROLE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDROLE);
	// self.ad_classgroup = ad_CG_DEMON;
	self.set (&qfields::ad_classgroup, G->ad_CG_DEMON);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_drole[] = {
	// ad/ad_mon_drole.qc:64
	{fnum::ad_drole_standA1, 0, fnum::ad_drole_standA2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $standA1
	{fnum::ad_drole_standA2, 1, fnum::ad_drole_standA3, [] (Ent) { qc::ad_ai_stand (); }}, // $standA2
	{fnum::ad_drole_standA3, 2, fnum::ad_drole_standA4, [] (Ent) { qc::ad_ai_stand (); }}, // $standA3
	{fnum::ad_drole_standA4, 3, fnum::ad_drole_standA5, [] (Ent) { qc::ad_ai_stand (); }}, // $standA4
	{fnum::ad_drole_standA5, 4, fnum::ad_drole_standA6, [] (Ent) { qc::ad_ai_stand (); }}, // $standA5
	{fnum::ad_drole_standA6, 5, fnum::ad_drole_standA7, [] (Ent) { qc::ad_ai_stand (); }}, // $standA6
	{fnum::ad_drole_standA7, 6, fnum::ad_drole_standA8, [] (Ent) { qc::ad_ai_stand (); }}, // $standA7
	{fnum::ad_drole_standA8, 7, fnum::ad_drole_standA9, [] (Ent) { qc::ad_ai_stand (); }}, // $standA8
	{fnum::ad_drole_standA9, 8, fnum::ad_drole_standA10, [] (Ent) { qc::ad_ai_stand (); }}, // $standA9
	{fnum::ad_drole_standA10, 9, fnum::ad_drole_standA11, [] (Ent) { qc::ad_ai_stand (); }}, // $standA10
	{fnum::ad_drole_standA11, 10, fnum::ad_drole_standA12, [] (Ent) { qc::ad_ai_stand (); }}, // $standA11
	{fnum::ad_drole_standA12, 11, fnum::ad_drole_standA13, [] (Ent) { qc::ad_ai_stand (); }}, // $standA12
	{fnum::ad_drole_standA13, 12, fnum::ad_drole_standA14, [] (Ent) { qc::ad_ai_stand (); }}, // $standA13
	{fnum::ad_drole_standA14, 13, fnum::ad_drole_standA15, [] (Ent) { qc::ad_ai_stand (); }}, // $standA14
	{fnum::ad_drole_standA15, 14, fnum::ad_drole_standA16, [] (Ent) { qc::ad_ai_stand (); }}, // $standA15
	{fnum::ad_drole_standA16, 15, fnum::ad_drole_standA17, [] (Ent) { qc::ad_ai_stand (); }}, // $standA16
	{fnum::ad_drole_standA17, 16, fnum::ad_drole_standA18, [] (Ent) { qc::ad_ai_stand (); }}, // $standA17
	{fnum::ad_drole_standA18, 17, fnum::ad_drole_standA19, [] (Ent) { qc::ad_ai_stand (); }}, // $standA18
	{fnum::ad_drole_standA19, 18, fnum::ad_drole_standA20, [] (Ent) { qc::ad_ai_stand (); }}, // $standA19
	{fnum::ad_drole_standA20, 19, fnum::ad_drole_standA21, [] (Ent) { qc::ad_ai_stand (); }}, // $standA20
	{fnum::ad_drole_standA21, 20, fnum::ad_drole_standA22, [] (Ent) { qc::ad_ai_stand (); }}, // $standA21
	{fnum::ad_drole_standA22, 21, fnum::ad_drole_standA23, [] (Ent) { qc::ad_ai_stand (); }}, // $standA22
	{fnum::ad_drole_standA23, 22, fnum::ad_drole_standA24, [] (Ent) { qc::ad_ai_stand (); }}, // $standA23
	{fnum::ad_drole_standA24, 23, fnum::ad_drole_standA25, [] (Ent) { qc::ad_ai_stand (); }}, // $standA24
	{fnum::ad_drole_standA25, 24, fnum::ad_drole_standA26, [] (Ent) { qc::ad_ai_stand (); }}, // $standA25
	{fnum::ad_drole_standA26, 25, fnum::ad_drole_standA27, [] (Ent) { qc::ad_ai_stand (); }}, // $standA26
	{fnum::ad_drole_standA27, 26, fnum::ad_drole_standA28, [] (Ent) { qc::ad_ai_stand (); }}, // $standA27
	{fnum::ad_drole_standA28, 27, fnum::ad_drole_standA29, [] (Ent) { qc::ad_ai_stand (); }}, // $standA28
	{fnum::ad_drole_standA29, 28, fnum::ad_drole_standA30, [] (Ent) { qc::ad_ai_stand (); }}, // $standA29
	{fnum::ad_drole_standA30, 29, fnum::ad_drole_standC1, [] (Ent) { qc::ad_ai_stand (); }}, // $standA30

	// ad/ad_mon_drole.qc:96
	{fnum::ad_drole_standB1, 30, fnum::ad_drole_standB2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $standB1
	{fnum::ad_drole_standB2, 31, fnum::ad_drole_standB3, [] (Ent) { qc::ad_ai_stand (); }}, // $standB2
	{fnum::ad_drole_standB3, 32, fnum::ad_drole_standB4, [] (Ent) { qc::ad_ai_stand (); }}, // $standB3
	{fnum::ad_drole_standB4, 33, fnum::ad_drole_standB5, [] (Ent) { qc::ad_ai_stand (); }}, // $standB4
	{fnum::ad_drole_standB5, 34, fnum::ad_drole_standB6, [] (Ent) { qc::ad_ai_stand (); }}, // $standB5
	{fnum::ad_drole_standB6, 35, fnum::ad_drole_standB7, [] (Ent) { qc::ad_ai_stand (); }}, // $standB6
	{fnum::ad_drole_standB7, 36, fnum::ad_drole_standB8, [] (Ent) { qc::ad_ai_stand (); }}, // $standB7
	{fnum::ad_drole_standB8, 37, fnum::ad_drole_standB9, [] (Ent) { qc::ad_ai_stand (); }}, // $standB8
	{fnum::ad_drole_standB9, 38, fnum::ad_drole_standB10, [] (Ent) { qc::ad_ai_stand (); }}, // $standB9
	{fnum::ad_drole_standB10, 39, fnum::ad_drole_standB11, [] (Ent) { qc::ad_ai_stand (); }}, // $standB10
	{fnum::ad_drole_standB11, 40, fnum::ad_drole_standB12, [] (Ent) { qc::ad_ai_stand (); }}, // $standB11
	{fnum::ad_drole_standB12, 41, fnum::ad_drole_standB13, [] (Ent) { qc::ad_ai_stand (); }}, // $standB12
	{fnum::ad_drole_standB13, 42, fnum::ad_drole_standB14, [] (Ent) { qc::ad_ai_stand (); }}, // $standB13
	{fnum::ad_drole_standB14, 43, fnum::ad_drole_standB15, [] (Ent) { qc::ad_ai_stand (); }}, // $standB14
	{fnum::ad_drole_standB15, 44, fnum::ad_drole_standB16, [] (Ent) { qc::ad_ai_stand (); }}, // $standB15
	{fnum::ad_drole_standB16, 45, fnum::ad_drole_standB17, [] (Ent) { qc::ad_ai_stand (); }}, // $standB16
	{fnum::ad_drole_standB17, 46, fnum::ad_drole_standB18, [] (Ent) { qc::ad_ai_stand (); }}, // $standB17
	{fnum::ad_drole_standB18, 47, fnum::ad_drole_standB19, [] (Ent) { qc::ad_ai_stand (); }}, // $standB18
	{fnum::ad_drole_standB19, 48, fnum::ad_drole_standB20, [] (Ent) { qc::ad_ai_stand (); }}, // $standB19
	{fnum::ad_drole_standB20, 49, fnum::ad_drole_standB21, [] (Ent) { qc::ad_ai_stand (); }}, // $standB20
	{fnum::ad_drole_standB21, 50, fnum::ad_drole_standB22, [] (Ent) { qc::ad_ai_stand (); }}, // $standB21
	{fnum::ad_drole_standB22, 51, fnum::ad_drole_standB23, [] (Ent) { qc::ad_ai_stand (); }}, // $standB22
	{fnum::ad_drole_standB23, 52, fnum::ad_drole_standB24, [] (Ent) { qc::ad_ai_stand (); }}, // $standB23
	{fnum::ad_drole_standB24, 53, fnum::ad_drole_standB25, [] (Ent) { qc::ad_ai_stand (); }}, // $standB24
	{fnum::ad_drole_standB25, 54, fnum::ad_drole_standB26, [] (Ent) { qc::ad_ai_stand (); }}, // $standB25
	{fnum::ad_drole_standB26, 55, fnum::ad_drole_standB27, [] (Ent) { qc::ad_ai_stand (); }}, // $standB26
	{fnum::ad_drole_standB27, 56, fnum::ad_drole_standB28, [] (Ent) { qc::ad_ai_stand (); }}, // $standB27
	{fnum::ad_drole_standB28, 57, fnum::ad_drole_standB29, [] (Ent) { qc::ad_ai_stand (); }}, // $standB28
	{fnum::ad_drole_standB29, 58, fnum::ad_drole_standB30, [] (Ent) { qc::ad_ai_stand (); }}, // $standB29
	{fnum::ad_drole_standB30, 59, fnum::ad_drole_standB31, [] (Ent) { qc::ad_ai_stand (); }}, // $standB30
	{fnum::ad_drole_standB31, 60, fnum::ad_drole_standB32, [] (Ent) { qc::ad_ai_stand (); }}, // $standB31
	{fnum::ad_drole_standB32, 61, fnum::ad_drole_standB33, [] (Ent) { qc::ad_ai_stand (); }}, // $standB32
	{fnum::ad_drole_standB33, 62, fnum::ad_drole_standB34, [] (Ent) { qc::ad_ai_stand (); }}, // $standB33
	{fnum::ad_drole_standB34, 63, fnum::ad_drole_standB35, [] (Ent) { qc::ad_ai_stand (); }}, // $standB34
	{fnum::ad_drole_standB35, 64, fnum::ad_drole_standB36, [] (Ent) { qc::ad_ai_stand (); }}, // $standB35
	{fnum::ad_drole_standB36, 65, fnum::ad_drole_standB37, [] (Ent) { qc::ad_ai_stand (); }}, // $standB36
	{fnum::ad_drole_standB37, 66, fnum::ad_drole_standB38, [] (Ent) { qc::ad_ai_stand (); }}, // $standB37
	{fnum::ad_drole_standB38, 67, fnum::ad_drole_standB39, [] (Ent) { qc::ad_ai_stand (); }}, // $standB38
	{fnum::ad_drole_standB39, 68, fnum::ad_drole_standB40, [] (Ent) { qc::ad_ai_stand (); }}, // $standB39
	{fnum::ad_drole_standB40, 69, fnum::ad_drole_standC1, [] (Ent) { qc::ad_ai_stand (); }}, // $standB40

	// ad/ad_mon_drole.qc:138
	{fnum::ad_drole_standC1, 70, fnum::ad_drole_standC2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $standC1
	{fnum::ad_drole_standC2, 71, fnum::ad_drole_standC3, [] (Ent) { qc::ad_ai_stand (); }}, // $standC2
	{fnum::ad_drole_standC3, 72, fnum::ad_drole_standC4, [] (Ent) { qc::ad_ai_stand (); }}, // $standC3
	{fnum::ad_drole_standC4, 73, fnum::ad_drole_standC5, [] (Ent) { qc::ad_ai_stand (); }}, // $standC4
	{fnum::ad_drole_standC5, 74, fnum::ad_drole_standC6, [] (Ent) { qc::ad_ai_stand (); }}, // $standC5
	{fnum::ad_drole_standC6, 75, fnum::ad_drole_standC7, [] (Ent) { qc::ad_ai_stand (); }}, // $standC6
	{fnum::ad_drole_standC7, 76, fnum::ad_drole_standC8, [] (Ent) { qc::ad_ai_stand (); }}, // $standC7
	{fnum::ad_drole_standC8, 77, fnum::ad_drole_standC9, [] (Ent) { qc::ad_ai_stand (); }}, // $standC8
	{fnum::ad_drole_standC9, 78, fnum::ad_drole_standC10, [] (Ent) { qc::ad_ai_stand (); }}, // $standC9
	{fnum::ad_drole_standC10, 79, fnum::ad_drole_standC11, [] (Ent) { qc::ad_ai_stand (); }}, // $standC10
	{fnum::ad_drole_standC11, 80, fnum::ad_drole_standC12, [] (Ent) { qc::ad_ai_stand (); }}, // $standC11
	{fnum::ad_drole_standC12, 81, fnum::ad_drole_standC13, [] (Ent) { qc::ad_ai_stand (); }}, // $standC12
	{fnum::ad_drole_standC13, 82, fnum::ad_drole_standC14, [] (Ent) { qc::ad_ai_stand (); }}, // $standC13
	{fnum::ad_drole_standC14, 83, fnum::ad_drole_standC15, [] (Ent) { qc::ad_ai_stand (); }}, // $standC14
	{fnum::ad_drole_standC15, 84, fnum::ad_drole_standC16, [] (Ent) { qc::ad_ai_stand (); }}, // $standC15
	{fnum::ad_drole_standC16, 85, fnum::ad_drole_standC17, [] (Ent) { qc::ad_ai_stand (); }}, // $standC16
	{fnum::ad_drole_standC17, 86, fnum::ad_drole_standC18, [] (Ent) { qc::ad_ai_stand (); }}, // $standC17
	{fnum::ad_drole_standC18, 87, fnum::ad_drole_standC19, [] (Ent) { qc::ad_ai_stand (); }}, // $standC18
	{fnum::ad_drole_standC19, 88, fnum::ad_drole_standC20, [] (Ent) { qc::ad_ai_stand (); }}, // $standC19
	{fnum::ad_drole_standC20, 89, fnum::ad_drole_standC21, [] (Ent) { qc::ad_ai_stand (); }}, // $standC20
	{fnum::ad_drole_standC21, 90, fnum::ad_drole_standC22, [] (Ent) { qc::ad_ai_stand (); }}, // $standC21
	{fnum::ad_drole_standC22, 91, fnum::ad_drole_standC23, [] (Ent) { qc::ad_ai_stand (); }}, // $standC22
	{fnum::ad_drole_standC23, 92, fnum::ad_drole_standC24, [] (Ent) { qc::ad_ai_stand (); }}, // $standC23
	{fnum::ad_drole_standC24, 93, fnum::ad_drole_standC25, [] (Ent) { qc::ad_ai_stand (); }}, // $standC24
	{fnum::ad_drole_standC25, 94, fnum::ad_drole_standC26, [] (Ent) { qc::ad_ai_stand (); }}, // $standC25
	{fnum::ad_drole_standC26, 95, fnum::ad_drole_standC27, [] (Ent) { qc::ad_ai_stand (); }}, // $standC26
	{fnum::ad_drole_standC27, 96, fnum::ad_drole_standC28, [] (Ent) { qc::ad_ai_stand (); }}, // $standC27
	{fnum::ad_drole_standC28, 97, fnum::ad_drole_standC29, [] (Ent) { qc::ad_ai_stand (); }}, // $standC28
	{fnum::ad_drole_standC29, 98, fnum::ad_drole_standC30, [] (Ent) { qc::ad_ai_stand (); }}, // $standC29
	{fnum::ad_drole_standC30, 99, fnum::ad_drole_standC1, ad_drole_standC30_act}, // $standC30

	// ad/ad_mon_drole.qc:180
	{fnum::ad_drole_walk1, 109, fnum::ad_drole_walk2, ad_drole_walk1_act}, // $walk1
	{fnum::ad_drole_walk2, 110, fnum::ad_drole_walk3, [] (Ent) { qc::ad_ai_walk (9.0f); }}, // $walk2
	{fnum::ad_drole_walk3, 111, fnum::ad_drole_walk4, [] (Ent) { qc::ad_ai_walk (9.0f); }}, // $walk3
	{fnum::ad_drole_walk4, 112, fnum::ad_drole_walk5, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk4
	{fnum::ad_drole_walk5, 113, fnum::ad_drole_walk6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (6.0f); }}, // $walk5
	{fnum::ad_drole_walk6, 114, fnum::ad_drole_walk7, [] (Ent) { qc::ad_ai_walk (12.0f); }}, // $walk6
	{fnum::ad_drole_walk7, 115, fnum::ad_drole_walk8, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $walk7
	{fnum::ad_drole_walk8, 116, fnum::ad_drole_walk1, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk8

	// ad/ad_mon_drole.qc:198
	{fnum::ad_drole_rage1, 123, fnum::ad_drole_rage2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (27.0f); }}, // $run1
	{fnum::ad_drole_rage2, 124, fnum::ad_drole_rage3, [] (Ent) { qc::ad_ai_run (26.0f); }}, // $run2
	{fnum::ad_drole_rage3, 125, fnum::ad_drole_rage4, [] (Ent) { qc::ad_ai_run (30.0f); }}, // $run3
	{fnum::ad_drole_rage4, 126, fnum::ad_drole_rage5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (28.0f); }}, // $run4
	{fnum::ad_drole_rage5, 127, fnum::ad_drole_rage6, [] (Ent) { qc::ad_ai_run (27.0f); }}, // $run5
	{fnum::ad_drole_rage6, 128, fnum::ad_drole_rage7, [] (Ent) { qc::ad_ai_run (26.0f); }}, // $run6
	{fnum::ad_drole_rage7, 129, fnum::ad_drole_rage8, [] (Ent) { qc::ad_ai_run (30.0f); }}, // $run7
	{fnum::ad_drole_rage8, 130, fnum::ad_drole_run, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (28.0f); }}, // $run8

	// ad/ad_mon_drole.qc:208
	{fnum::ad_drole_run1, 109, fnum::ad_drole_run2, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (15.0f); }}, // $walk1
	{fnum::ad_drole_run2, 110, fnum::ad_drole_run3, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (14.0f); }}, // $walk2
	{fnum::ad_drole_run3, 111, fnum::ad_drole_run4, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $walk3
	{fnum::ad_drole_run4, 112, fnum::ad_drole_run5, [] (Ent) { qc::ad_ai_run (10.0f); }}, // $walk4
	{fnum::ad_drole_run5, 113, fnum::ad_drole_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (11.0f); }}, // $walk5
	{fnum::ad_drole_run6, 114, fnum::ad_drole_run7, [] (Ent) { qc::ad_ai_run (17.0f); }}, // $walk6
	{fnum::ad_drole_run7, 115, fnum::ad_drole_run8, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $walk7
	{fnum::ad_drole_run8, 116, fnum::ad_drole_run, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $walk8

	// ad/ad_mon_drole.qc:264
	{fnum::ad_drole_clawR1, 137, fnum::ad_drole_clawR2, [] (Ent self) { qc::ad_drole_charge (self, 27.0f); }}, // $clawR1
	{fnum::ad_drole_clawR2, 138, fnum::ad_drole_clawR3, ad_drole_clawR2_act}, // $clawR2
	{fnum::ad_drole_clawR3, 139, fnum::ad_drole_clawR4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_drole_charge (self, 30.0f); }}, // $clawR3
	{fnum::ad_drole_clawR4, 140, fnum::ad_drole_clawR5, [] (Ent self) { qc::ad_drole_charge (self, 28.0f); }}, // $clawR4
	{fnum::ad_drole_clawR5, 141, fnum::ad_drole_clawR6, [] (Ent self) { qc::ad_drole_charge (self, 27.0f); qc::ad_drole_claw (-250.0f); }}, // $clawR5
	{fnum::ad_drole_clawR6, 142, fnum::ad_drole_clawR7, [] (Ent self) { qc::ad_drole_charge (self, 26.0f); }}, // $clawR6
	{fnum::ad_drole_clawR7, 143, fnum::ad_drole_clawR8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_drole_charge (self, 30.0f); }}, // $clawR7
	{fnum::ad_drole_clawR8, 144, fnum::ad_drole_clawR9, [] (Ent self) { qc::ad_drole_charge (self, 28.0f); }}, // $clawR8
	{fnum::ad_drole_clawR9, 145, fnum::ad_drole_clawR10, [] (Ent self) { qc::ad_drole_charge (self, 27.0f); }}, // $clawR9
	{fnum::ad_drole_clawR10, 146, fnum::ad_drole_clawR11, [] (Ent self) { qc::ad_drole_charge (self, 26.0f); }}, // $clawR10
	{fnum::ad_drole_clawR11, 147, fnum::ad_drole_clawR12, ad_drole_clawR11_act}, // $clawR11
	{fnum::ad_drole_clawR12, 148, fnum::ad_drole_clawR13, [] (Ent self) { qc::ad_drole_charge (self, 28.0f); }}, // $clawR12
	{fnum::ad_drole_clawR13, 149, fnum::ad_drole_clawR14, [] (Ent self) { qc::ad_drole_charge (self, 27.0f); }}, // $clawR13
	{fnum::ad_drole_clawR14, 150, fnum::ad_drole_clawR15, ad_drole_clawR14_act}, // $clawR14
	{fnum::ad_drole_clawR15, 151, fnum::ad_drole_clawR16, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_drole_charge (self, 30.0f); }}, // $clawR15
	{fnum::ad_drole_clawR16, 152, fnum::ad_drole_run, ad_drole_clawR16_act}, // $clawR16

	// ad/ad_mon_drole.qc:289
	{fnum::ad_drole_clawL1, 153, fnum::ad_drole_clawL2, [] (Ent self) { qc::ad_drole_charge (self, 27.0f); }}, // $clawL1
	{fnum::ad_drole_clawL2, 154, fnum::ad_drole_clawL3, ad_drole_clawL2_act}, // $clawL2
	{fnum::ad_drole_clawL3, 155, fnum::ad_drole_clawL4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_drole_charge (self, 30.0f); }}, // $clawL3
	{fnum::ad_drole_clawL4, 156, fnum::ad_drole_clawL5, [] (Ent self) { qc::ad_drole_charge (self, 28.0f); }}, // $clawL4
	{fnum::ad_drole_clawL5, 157, fnum::ad_drole_clawL6, [] (Ent self) { qc::ad_drole_charge (self, 27.0f); qc::ad_drole_claw (250.0f); }}, // $clawL5
	{fnum::ad_drole_clawL6, 158, fnum::ad_drole_clawL7, [] (Ent self) { qc::ad_drole_charge (self, 26.0f); }}, // $clawL6
	{fnum::ad_drole_clawL7, 159, fnum::ad_drole_clawL8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_drole_charge (self, 30.0f); }}, // $clawL7
	{fnum::ad_drole_clawL8, 160, fnum::ad_drole_clawL9, [] (Ent self) { qc::ad_drole_charge (self, 28.0f); }}, // $clawL8
	{fnum::ad_drole_clawL9, 161, fnum::ad_drole_clawL10, [] (Ent self) { qc::ad_drole_charge (self, 27.0f); }}, // $clawL9
	{fnum::ad_drole_clawL10, 162, fnum::ad_drole_clawL11, [] (Ent self) { qc::ad_drole_charge (self, 26.0f); }}, // $clawL10
	{fnum::ad_drole_clawL11, 163, fnum::ad_drole_clawL12, ad_drole_clawL11_act}, // $clawL11
	{fnum::ad_drole_clawL12, 164, fnum::ad_drole_clawL13, [] (Ent self) { qc::ad_drole_charge (self, 28.0f); }}, // $clawL12
	{fnum::ad_drole_clawL13, 165, fnum::ad_drole_clawL14, [] (Ent self) { qc::ad_drole_charge (self, 27.0f); }}, // $clawL13
	{fnum::ad_drole_clawL14, 166, fnum::ad_drole_clawL15, ad_drole_clawL14_act}, // $clawL14
	{fnum::ad_drole_clawL15, 167, fnum::ad_drole_clawL16, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_drole_charge (self, 30.0f); }}, // $clawL15
	{fnum::ad_drole_clawL16, 168, fnum::ad_drole_run, ad_drole_clawL16_act}, // $clawL16

	// ad/ad_mon_drole.qc:328
	{fnum::ad_drole_rocket1, 1, fnum::ad_drole_rocket2, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }},
	{fnum::ad_drole_rocket2, 2, fnum::ad_drole_rocket3, [] (Ent self) { self.set (&qfields::velocity, self->velocity * 1.5f); }},
	{fnum::ad_drole_rocket3, 3, fnum::ad_drole_rocket4, [] (Ent self) { self.set (&qfields::velocity, self->velocity * 1.5f); }},
	{fnum::ad_drole_rocket4, 3, fnum::ad_SUB_Remove, ad_drole_rocket4_act},

	// ad/ad_mon_drole.qc:356
	{fnum::ad_drole_magic1, 100, fnum::ad_drole_magic2, ad_drole_magic1_act}, // $magic1
	{fnum::ad_drole_magic2, 101, fnum::ad_drole_magic3, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magic2
	{fnum::ad_drole_magic3, 102, fnum::ad_drole_magic4, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magic3
	{fnum::ad_drole_magic4, 103, fnum::ad_drole_magic5, [] (Ent self) { qc::ad_ai_trackenemy (self); qc::ad_drole_fire (self); }}, // $magic4
	{fnum::ad_drole_magic5, 104, fnum::ad_drole_magic6, [] (Ent self) { qc::ad_ai_face (self); }}, // $magic5
	{fnum::ad_drole_magic6, 105, fnum::ad_drole_magic7, [] (Ent self) { qc::ad_ai_face (self); }}, // $magic6
	{fnum::ad_drole_magic7, 106, fnum::ad_drole_magic8, [] (Ent self) { qc::ad_ai_face (self); }}, // $magic7
	{fnum::ad_drole_magic8, 107, fnum::ad_drole_magic9, [] (Ent self) { qc::ad_ai_face (self); }}, // $magic8
	{fnum::ad_drole_magic9, 108, fnum::ad_drole_run, [] (Ent self) { qc::ad_ai_face (self); }}, // $magic9

	// ad/ad_mon_drole.qc:370
	{fnum::ad_drole_pain1, 131, fnum::ad_drole_pain2, [] (Ent self) { qc::ad_ai_back (self, 8.0f); }}, // $pain1
	{fnum::ad_drole_pain2, 132, fnum::ad_drole_pain3, [] (Ent self) { qc::ad_ai_back (self, 10.0f); }}, // $pain2
	{fnum::ad_drole_pain3, 133, fnum::ad_drole_pain4, [] (Ent self) { qc::ad_ai_back (self, 10.0f); }}, // $pain3
	{fnum::ad_drole_pain4, 134, fnum::ad_drole_pain5, [] (Ent self) { qc::ad_ai_back (self, 8.0f); }}, // $pain4
	{fnum::ad_drole_pain5, 135, fnum::ad_drole_pain6, [] (Ent self) { qc::ad_ai_back (self, 6.0f); }}, // $pain5
	{fnum::ad_drole_pain6, 136, fnum::ad_drole_run, [] (Ent self) { qc::ad_ai_back (self, 4.0f); }}, // $pain6

	// ad/ad_mon_drole.qc:399
	{fnum::ad_drole_death1, 169, fnum::ad_drole_death2}, // $death1
	{fnum::ad_drole_death2, 170, fnum::ad_drole_death3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_drole_death3, 171, fnum::ad_drole_death4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_drole_death4, 172, fnum::ad_drole_death5}, // $death4
	{fnum::ad_drole_death5, 173, fnum::ad_drole_death6}, // $death5
	{fnum::ad_drole_death6, 174, fnum::ad_drole_death7}, // $death6
	{fnum::ad_drole_death7, 175, fnum::ad_drole_death8}, // $death7
	{fnum::ad_drole_death8, 176, fnum::ad_drole_death9}, // $death8
	{fnum::ad_drole_death9, 177, fnum::ad_drole_death10}, // $death9
	{fnum::ad_drole_death10, 178, fnum::ad_drole_death11}, // $death10
	{fnum::ad_drole_death11, 179, fnum::ad_drole_death12}, // $death11
	{fnum::ad_drole_death12, 180, fnum::ad_drole_death13}, // $death12
	{fnum::ad_drole_death13, 181, fnum::ad_drole_death14}, // $death13
	{fnum::ad_drole_death14, 182, fnum::ad_drole_death15}, // $death14
	{fnum::ad_drole_death15, 183, fnum::ad_drole_death16}, // $death15
	{fnum::ad_drole_death16, 184, fnum::ad_drole_death17}, // $death16
	{fnum::ad_drole_death17, 185, fnum::ad_drole_death18}, // $death17
	{fnum::ad_drole_death18, 186, fnum::ad_drole_death19}, // $death18
	{fnum::ad_drole_death19, 187, fnum::ad_drole_death20}, // $death19
	{fnum::ad_drole_death20, 188, fnum::ad_drole_death21}, // $death20
	{fnum::ad_drole_death21, 189, fnum::ad_drole_death22}, // $death21
	{fnum::ad_drole_death22, 190, fnum::ad_drole_death23}, // $death22
	{fnum::ad_drole_death23, 191, fnum::ad_drole_death24}, // $death23
	{fnum::ad_drole_death24, 192, fnum::ad_drole_death25}, // $death24
	{fnum::ad_drole_death25, 193, fnum::ad_drole_death26, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death25
	{fnum::ad_drole_death26, 194, fnum::ad_drole_death26, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death26
};
// clang-format on
extern const game::FrameTable ad_mon_drole_frames {frames_ad_mon_drole, (int)Q_COUNTOF (frames_ad_mon_drole)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_drole_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_run ();
	QCPP_DONEG ();
}
void ad_drole_claw ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_claw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_drole_charge ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_charge (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_drole_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_melee ();
	QCPP_DONEG ();
}
void ad_drole_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_fire (game::self ());
	QCPP_DONEG ();
}
void ad_drole_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_drole_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_drole_die ();
	QCPP_DONEG ();
}
void ad_monster_drole ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_drole ();
	QCPP_DONEG ();
}
} // namespace qct
