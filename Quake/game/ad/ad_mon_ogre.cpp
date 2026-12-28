// ad_mon_ogre.cpp -- the game code of QuakeC's ad/ad_mon_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_ogre.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_ogre.h"
#include "game_fields.h"
#include "vr_ogrevariants.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ogre_stand1 = 12051;
constexpr int ad_ogre_stand2 = 12052;
constexpr int ad_ogre_stand3 = 12053;
constexpr int ad_ogre_stand4 = 12054;
constexpr int ad_ogre_stand5 = 12055;
constexpr int ad_ogre_stand6 = 12056;
constexpr int ad_ogre_stand7 = 12057;
constexpr int ad_ogre_stand8 = 12058;
constexpr int ad_ogre_stand9 = 12059;
constexpr int ad_ogre_walk1 = 12060;
constexpr int ad_ogre_walk2 = 12061;
constexpr int ad_ogre_walk3 = 12062;
constexpr int ad_ogre_walk4 = 12063;
constexpr int ad_ogre_walk5 = 12064;
constexpr int ad_ogre_walk6 = 12065;
constexpr int ad_ogre_walk7 = 12066;
constexpr int ad_ogre_walk8 = 12067;
constexpr int ad_ogre_walk9 = 12068;
constexpr int ad_ogre_walk10 = 12069;
constexpr int ad_ogre_walk11 = 12070;
constexpr int ad_ogre_walk12 = 12071;
constexpr int ad_ogre_walk13 = 12072;
constexpr int ad_ogre_walk14 = 12073;
constexpr int ad_ogre_walk15 = 12074;
constexpr int ad_ogre_walk16 = 12075;
constexpr int ad_ogre_run1 = 12076;
constexpr int ad_ogre_run2 = 12077;
constexpr int ad_ogre_run3 = 12078;
constexpr int ad_ogre_run4 = 12079;
constexpr int ad_ogre_run5 = 12080;
constexpr int ad_ogre_run6 = 12081;
constexpr int ad_ogre_run7 = 12082;
constexpr int ad_ogre_run8 = 12083;
constexpr int ad_chainsaw = 12084;
constexpr int ad_ogre_swing1 = 12085;
constexpr int ad_ogre_swing2 = 12086;
constexpr int ad_ogre_swing3 = 12087;
constexpr int ad_ogre_swing4 = 12088;
constexpr int ad_ogre_swing5 = 12089;
constexpr int ad_ogre_swing6 = 12090;
constexpr int ad_ogre_swing7 = 12091;
constexpr int ad_ogre_swing8 = 12092;
constexpr int ad_ogre_swing9 = 12093;
constexpr int ad_ogre_swing10 = 12094;
constexpr int ad_ogre_swing11 = 12095;
constexpr int ad_ogre_swing12 = 12096;
constexpr int ad_ogre_swing13 = 12097;
constexpr int ad_ogre_swing14 = 12098;
constexpr int ad_ogre_smash1 = 12099;
constexpr int ad_ogre_smash2 = 12100;
constexpr int ad_ogre_smash3 = 12101;
constexpr int ad_ogre_smash4 = 12102;
constexpr int ad_ogre_smash5 = 12103;
constexpr int ad_ogre_smash6 = 12104;
constexpr int ad_ogre_smash7 = 12105;
constexpr int ad_ogre_smash8 = 12106;
constexpr int ad_ogre_smash9 = 12107;
constexpr int ad_ogre_smash10 = 12108;
constexpr int ad_ogre_smash11 = 12109;
constexpr int ad_ogre_smash12 = 12110;
constexpr int ad_ogre_smash13 = 12111;
constexpr int ad_ogre_smash14 = 12112;
constexpr int ad_ogre_melee = 12113;
constexpr int ad_OgreFireNails = 12114;
constexpr int ad_ogre_shoot1 = 12115;
constexpr int ad_ogre_shoot2 = 12116;
constexpr int ad_ogre_shoot3 = 12117;
constexpr int ad_ogre_shoot4 = 12118;
constexpr int ad_ogre_shoot5 = 12119;
constexpr int ad_ogre_shoot6 = 12120;
constexpr int ad_ogre_shoot7 = 12121;
constexpr int ad_ogre_nail1 = 12122;
constexpr int ad_ogre_nail2 = 12123;
constexpr int ad_ogre_nail3 = 12124;
constexpr int ad_ogre_nail4 = 12125;
constexpr int ad_ogre_nail5 = 12126;
constexpr int ad_ogre_nail6 = 12127;
constexpr int ad_ogre_nail7 = 12128;
constexpr int ad_ogre_pain1 = 12129;
constexpr int ad_ogre_pain2 = 12130;
constexpr int ad_ogre_pain3 = 12131;
constexpr int ad_ogre_pain4 = 12132;
constexpr int ad_ogre_pain5 = 12133;
constexpr int ad_ogre_painb1 = 12134;
constexpr int ad_ogre_painb2 = 12135;
constexpr int ad_ogre_painb3 = 12136;
constexpr int ad_ogre_painc1 = 12137;
constexpr int ad_ogre_painc2 = 12138;
constexpr int ad_ogre_painc3 = 12139;
constexpr int ad_ogre_painc4 = 12140;
constexpr int ad_ogre_painc5 = 12141;
constexpr int ad_ogre_painc6 = 12142;
constexpr int ad_ogre_paind1 = 12143;
constexpr int ad_ogre_paind2 = 12144;
constexpr int ad_ogre_paind3 = 12145;
constexpr int ad_ogre_paind4 = 12146;
constexpr int ad_ogre_paind5 = 12147;
constexpr int ad_ogre_paind6 = 12148;
constexpr int ad_ogre_paind7 = 12149;
constexpr int ad_ogre_paind8 = 12150;
constexpr int ad_ogre_paind9 = 12151;
constexpr int ad_ogre_paind10 = 12152;
constexpr int ad_ogre_paind11 = 12153;
constexpr int ad_ogre_paind12 = 12154;
constexpr int ad_ogre_paind13 = 12155;
constexpr int ad_ogre_paind14 = 12156;
constexpr int ad_ogre_paind15 = 12157;
constexpr int ad_ogre_paind16 = 12158;
constexpr int ad_ogre_paine1 = 12159;
constexpr int ad_ogre_paine2 = 12160;
constexpr int ad_ogre_paine3 = 12161;
constexpr int ad_ogre_paine4 = 12162;
constexpr int ad_ogre_paine5 = 12163;
constexpr int ad_ogre_paine6 = 12164;
constexpr int ad_ogre_paine7 = 12165;
constexpr int ad_ogre_paine8 = 12166;
constexpr int ad_ogre_paine9 = 12167;
constexpr int ad_ogre_paine10 = 12168;
constexpr int ad_ogre_paine11 = 12169;
constexpr int ad_ogre_paine12 = 12170;
constexpr int ad_ogre_paine13 = 12171;
constexpr int ad_ogre_paine14 = 12172;
constexpr int ad_ogre_paine15 = 12173;
constexpr int ad_ogre_pain = 12174;
constexpr int ad_ogre_die1 = 12175;
constexpr int ad_ogre_die2 = 12176;
constexpr int ad_ogre_die3 = 12177;
constexpr int ad_ogre_die4 = 12178;
constexpr int ad_ogre_die5 = 12179;
constexpr int ad_ogre_die6 = 12180;
constexpr int ad_ogre_die7 = 12181;
constexpr int ad_ogre_die8 = 12182;
constexpr int ad_ogre_die9 = 12183;
constexpr int ad_ogre_die10 = 12184;
constexpr int ad_ogre_die11 = 12185;
constexpr int ad_ogre_die12 = 12186;
constexpr int ad_ogre_die13 = 12187;
constexpr int ad_ogre_die14 = 12188;
constexpr int ad_ogre_bdie1 = 12189;
constexpr int ad_ogre_bdie2 = 12190;
constexpr int ad_ogre_bdie3 = 12191;
constexpr int ad_ogre_bdie4 = 12192;
constexpr int ad_ogre_bdie5 = 12193;
constexpr int ad_ogre_bdie6 = 12194;
constexpr int ad_ogre_bdie7 = 12195;
constexpr int ad_ogre_bdie8 = 12196;
constexpr int ad_ogre_bdie9 = 12197;
constexpr int ad_ogre_bdie10 = 12198;
constexpr int ad_ogre_die = 12199;
constexpr int ad_ogre_wakeup1 = 12200;
constexpr int ad_ogre_wakeup2 = 12201;
constexpr int ad_ogre_wakeup3 = 12202;
constexpr int ad_ogre_wakeup4 = 12203;
constexpr int ad_ogre_wakeup5 = 12204;
constexpr int ad_ogre_wakeup6 = 12205;
constexpr int ad_ogre_wakeup7 = 12206;
constexpr int ad_ogre_wakeup8 = 12207;
constexpr int ad_ogre_wakeup9 = 12208;
constexpr int ad_ogre_fishd6 = 12209;
constexpr int ad_ogre_fishd7 = 12210;
constexpr int ad_ogre_fishd8 = 12211;
constexpr int ad_ogre_fishd9 = 12212;
constexpr int ad_ogre_fishd10 = 12213;
constexpr int ad_ogre_fishd11 = 12214;
constexpr int ad_ogre_fishd12 = 12215;
constexpr int ad_ogre_fishd13 = 12216;
constexpr int ad_ogre_fishd14 = 12217;
constexpr int ad_ogre_fishd15 = 12218;
constexpr int ad_ogre_fishd16 = 12219;
constexpr int ad_ogre_fishwakeup = 12220;
constexpr int ad_monster_ogre_precache = 12221;
constexpr int ad_monster_ogre = 12222;
constexpr int ad_monster_ogre_marksman = 12223;
constexpr int ad_monster_ogre_flak = 12224;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_nail_fire_wav {68739}; // "ogre/nail_fire.wav"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_gib_ogfoot1_mdl {68742}; // "progs/gib_ogfoot1.mdl"
constexpr game::StrImm progs_gib_ogfoot2_mdl {68743}; // "progs/gib_ogfoot2.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_mon_ogre_mdl {68740}; // "progs/mon_ogre.mdl"
constexpr game::StrImm progs_w_chainsaw_mdl {68741}; // "progs/w_chainsaw.mdl"
constexpr game::StrImm progs_w_ogregl_mdl {68744}; // "progs/w_ogregl.mdl"
constexpr game::StrImm was_destroyed_by_an_ogre_nl {56660}; // " was destroyed by an Ogre\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_ogre.qc:67
static void ad_ogre_walk6_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_walk6 =[ $walk6,  ad_ogre_walk7 ] {ad_ai_walk(5);
	bool t0;
	qc::ad_ai_walk (5.0f);
	// if (random() < 0.1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);};
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
}

// ad/ad_mon_ogre.qc:94
void ad_chainsaw (float ad_side, float ad_dmgmultipler)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_chainsaw);
	float ad_ldmg;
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
	// ad_ai_damagebreakable(20);       // Damage any breakables
	qc::ad_ai_damagebreakable (20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(self.ad_meleerange,ad_FALSE), !vr_melee_ahead, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.q
	F (OFS_RETURN) = qc::ad_ai_checkmelee (game::self (), E (G->self)->ad_meleerange, G->cVR_OffHand);
	t0 = QI (qc::VR_MeleeBlow (game::self (), F (OFS_RETURN), float (!G->vr_melee_ahead), G->cVR_OffHand));
	if (!t0)
	{
		return;
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI (qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		return;
	}
	// ad_ldmg = (random() + random() + random()) * (4*ad_dmgmultipler);
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * (4.0f * ad_dmgmultipler);
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// };
}

// ad/ad_mon_ogre.qc:122
static void ad_ogre_swing5_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_swing5 =[ $swing5,  ad_ogre_swing6 ] {ad_monster_footstep(ad_FALSE);
	float t0, t1;
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// ad_ai_charge(9); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()*25;};
	qc::ad_ai_charge (game::self (), 9.0f);
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542273, t0);
}

// ad/ad_mon_ogre.qc:124
static void ad_ogre_swing6_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_swing6 =[ $swing6,  ad_ogre_swing7 ] {ad_chainsaw(200,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_chainsaw (200.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542284, t0);
}

// ad/ad_mon_ogre.qc:125
static void ad_ogre_swing7_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_swing7 =[ $swing7,  ad_ogre_swing8 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542295, t0);
}

// ad/ad_mon_ogre.qc:126
static void ad_ogre_swing8_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_swing8 =[ $swing8,  ad_ogre_swing9 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542306, t0);
}

// ad/ad_mon_ogre.qc:127
static void ad_ogre_swing9_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_swing9 =[ $swing9,  ad_ogre_swing10 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542317, t0);
}

// ad/ad_mon_ogre.qc:128
static void ad_ogre_swing10_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_swing10 =[ $swing10,  ad_ogre_swing11 ] {ad_chainsaw(-200,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_chainsaw (-200.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542328, t0);
}

// ad/ad_mon_ogre.qc:129
static void ad_ogre_swing11_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_swing11 =[ $swing11,  ad_ogre_swing12 ] {ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	float t0, t1;
	qc::ad_chainsaw (0.0f, 1.0f);
	t0 = E (G->self)->angles.y;
	t1 = qbi::random () * 25.0f;
	t0 = t0 + t1;
	QSETF (G->self, fld::angles_y, 542339, t0);
}

// ad/ad_mon_ogre.qc:140
static void ad_ogre_smash6_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_smash6 =[ $smash6,  ad_ogre_smash7 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(4); else ad_ai_charge(4); vr_melee_ahead = ad_TRUE; ad_chains
	bool t0;
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 4.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 4.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:141
static void ad_ogre_smash7_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_smash7 =[ $smash7,  ad_ogre_smash8 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(4); else ad_ai_charge(4); vr_melee_ahead = ad_TRUE; ad_chains
	bool t0;
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 4.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 4.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:142
static void ad_ogre_smash8_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_smash8 =[ $smash8,  ad_ogre_smash9 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(10); else ad_ai_charge(10); vr_melee_ahead = ad_TRUE; ad_chai
	bool t0;
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 10.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 10.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:143
static void ad_ogre_smash9_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_smash9 =[ $smash9,  ad_ogre_smash10 ] {ad_monster_footstep(ad_FALSE); if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(13); else ad_ai_charge(13); v
	bool t0;
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 13.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 13.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_ogre.qc:145
static void ad_ogre_smash11_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_smash11 =[ $smash11,  ad_ogre_smash12 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(2); else ad_ai_charge(2); vr_melee_ahead = ad_TRUE; ad_cha
	float t0, t1;
	t0 = qc::VR_MeleeArc_On (game::self ()) != 0.0f;
	if (QI (t0))
	{
		qc::VR_MeleeArc_ChargeAhead (game::self (), 2.0f);
	}
	else
	{
		qc::ad_ai_charge (game::self (), 2.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw (0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	// self.nextthink = self.nextthink + random()*0.2;}; // slight variation
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_ogre.qc:153
void ad_ogre_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_melee);
	bool t0;
	// sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
	// if (random() > 0.5) ad_ogre_smash1 ();
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		game::playFrame (G->ad_ogre_smash1, self);
		// };
		return;
	}
	// else ad_ogre_swing1 ();
	game::playFrame (G->ad_ogre_swing1, self);
	// };
}

// ad/ad_mon_ogre.qc:164
void ad_OgreFireNails (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_OgreFireNails);
	float ad_loopvar, t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_OgreFireNails, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_OgreFireNails, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_loopvar = 0;
	ad_loopvar = 0.0f;
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_NAILOGREPROJ + (ad_skill * ad_SPEED_NAILOGRESKILL);
	const float baseSpeed = G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_);
	self.set (&qfields::ad_attack_speed, baseSpeed * projectile::nailScale);
	// sound(self, ad_CHAN_WEAPON, "ogre/nail_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::ogre_nail_fire_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// while (ad_loopvar < self.ad_attack_count) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopvar < self->ad_attack_count))
			break;
		// ad_vec = (ad_crandom()*20)*v_right + (ad_crandom()*20)*v_up;
		t0 = qc::ad_crandom () * 20.0f;
		v0 = t0 * G->v_right;
		t0 = qc::ad_crandom () * 20.0f;
		ad_vec = v0 + (t0 * G->v_up);
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
		// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MONNG, self.ad_attack_speed);
		qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_MONNG, self->ad_attack_speed);
		// ad_loopvar = ad_loopvar + 1;
		ad_loopvar = ad_loopvar + 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_ogre.qc:195
static void ad_ogre_shoot1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ogre_shoot1 =[ $shoot1, ad_ogre_shoot2 ] {
	// ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound();
	qc::ad_MonsterGrenadeSound (self);
	// self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
	// };
}

// ad/ad_mon_ogre.qc:201
static void ad_ogre_shoot2_act (Ent self)
{
	// void() ad_ogre_shoot2 =[ $shoot2, ad_ogre_shoot3 ] {
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
	// };
}

// ad/ad_mon_ogre.qc:205
static void ad_ogre_shoot3_act (Ent self)
{
	// void() ad_ogre_shoot3 =[ $shoot2, ad_ogre_shoot4 ] {
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
	// };
}

// ad/ad_mon_ogre.qc:209
static void ad_ogre_shoot4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ogre_shoot4 =[ $shoot3, ad_ogre_shoot5 ] {
	float t0;
	// if (VR_AimCone_Wait(ad_ogre_shoot4, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_ogre_shoot4, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);
	qc::ad_MonsterFireGrenade (self, self->origin, E (self->enemy)->origin);
	// };
}

// ad/ad_mon_ogre.qc:287
void ad_ogre_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			self.set (&qfields::lip, qbi::random ());
			// if (self.lip < 0.25) ad_ogre_pain1 ();
			if (self->lip < 0.25f)
			{
				game::playFrame (G->ad_ogre_pain1);
				// else if (self.lip < 0.5) ad_ogre_painb1 ();
			}
			else if (self->lip < 0.5f)
			{
				game::playFrame (G->ad_ogre_painb1);
				// else if (self.lip < 0.75) ad_ogre_painc1 ();
			}
			else if (self->lip < 0.75f)
			{
				game::playFrame (G->ad_ogre_painc1);
				// else if (self.lip < 0.88) {
			}
			else if (self->lip < 0.879999995f)
			{
				// ad_ogre_paind1 ();
				game::playFrame (G->ad_ogre_paind1);
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// else {
				// ad_ogre_paine1 ();
			}
			else
			{
				game::playFrame (G->ad_ogre_paine1);
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// if (self.ad_pain_check == 2) {
			}
		}
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// self.ad_pain_finished = time + 1.6;
				self.set (&qfields::ad_pain_finished, G->time + 1.60000002f);
				// ad_ogre_paind1 (); // Fall to ground
				game::playFrame (G->ad_ogre_paind1);
				// };
				return;
			}
			// self.ad_pain_finished = time + 1.5;
			self.set (&qfields::ad_pain_finished, G->time + 1.5f);
			// ad_ogre_paine1 (); // Stagger backwards
			game::playFrame (G->ad_ogre_paine1);
		}
		// };
	}
}

// ad/ad_mon_ogre.qc:331
static void ad_ogre_die3_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_die3 =[ $death3, ad_ogre_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_ogre.qc:348
static void ad_ogre_bdie3_act (Ent)
{
	QCPP_VM ();
	// void() ad_ogre_bdie3 =[ $bdeath3, ad_ogre_bdie4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_ogre.qc:360
void ad_ogre_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.5) ad_ogre_die1();
		if (E (G->self)->lip < 0.5f)
		{
			game::playFrame (G->ad_ogre_die1);
			// };
			return;
		}
		// else ad_ogre_bdie1();
		game::playFrame (G->ad_ogre_bdie1);
	}
	// };
}

// ad/ad_mon_ogre.qc:400
static void ad_ogre_fishd16_act (Ent self)
{
	QCPP_VM ();
	// void() ad_ogre_fishd16=[ $paind16, ad_ogre_run1 ] {
	// self.flags = self.flags | ad_FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = ad_DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_noradiusdmg = ad_FALSE;
	self.set (&qfields::ad_noradiusdmg, 0.0f);
	// self.use = ad_monster_use;
	self.set (&qfields::use, G->ad_monster_use);
	// self.ad_pain_flinch = 200;
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_timeout = 3;
	self.set (&qfields::ad_pain_timeout, 3.0f);
	// self.ad_th_stand = ad_ogre_stand1;
	self.set (&qfields::ad_th_stand, G->ad_ogre_stand1);
	// self.ad_th_walk = ad_ogre_walk1;
	self.set (&qfields::ad_th_walk, G->ad_ogre_walk1);
	// self.ad_th_run = ad_ogre_run1;
	self.set (&qfields::ad_th_run, G->ad_ogre_run1);
	// self.ad_th_melee = ad_ogre_melee;
	self.set (&qfields::ad_th_melee, G->ad_ogre_melee);
	// self.ad_th_missile = ad_ogre_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_ogre_shoot1);
	// self.ad_th_pain = ad_ogre_pain;
	self.set (&qfields::ad_th_pain, G->ad_ogre_pain);
	// self.ad_th_die = ad_ogre_die;
	self.set (&qfields::ad_th_die, G->ad_ogre_die);
	// };
}

// ad/ad_mon_ogre.qc:424
void ad_ogre_fishwakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ogre_fishwakeup);
	const Ent self = game::self ();
	// self.use = ad_SUB_Null; // Stop re-triggering
	self.set (&qfields::use, G->ad_SUB_Null);
	// ad_monster_sightsound(); // Classic wakeup sound
	qc::ad_monster_sightsound (self);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
	}
	// if (self.ad_target2 != "") {
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		// ad_trigger_strs(self.ad_target2, self);
		qc::ad_trigger_strs (self->ad_target2, G->self);
		// self.ad_target2 = "";
		self.set (&qfields::ad_target2, qstr::empty);
	}
	// setmodel(self, self.mdl);
	bi::setmodel (G->self, self->mdl);
	// self.frame = $paind6; // Has to be set after model change
	self.set (&qfields::frame, 86.0f);
	// setorigin(self, self.pos1);
	bi::setorigin (G->self, self->pos1);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	// ad_ogre_fishd6();
	game::playFrame (G->ad_ogre_fishd6);
	// };
}

// ad/ad_mon_ogre.qc:458
void ad_monster_ogre_precache (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_precache);
	int t0;
	// self.mdl = "progs/mon_ogre.mdl";  // ID + Rogue Ogre
	self.set (&qfields::mdl, qstr::progs_mon_ogre_mdl);
	// self.ad_headmdl = "progs/h_ogre.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_ogre_mdl);
	// self.ad_gib1mdl = "progs/w_chainsaw.mdl"; // Chainsaw
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_chainsaw_mdl);
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl"; // Left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_ogfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl"; // Right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_ogfoot2_mdl);
	// self.ad_gib4mdl = "progs/w_ogregl.mdl"; // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, qstr::progs_w_ogregl_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	self.set (&qfields::ad_gib4mdl, qstr::empty);
	// self.ad_idle_sound = "ogre/ogidle.wav";
	self.set (&qfields::ad_idle_sound, qstr::ogre_ogidle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::ogre_ogidle2_wav);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::ogre_ogpain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = "ogre/ogdth.wav";
	self.set (&qfields::ad_death_sound, qstr::ogre_ogdth_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("ogre/ogdrag.wav");
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// precache_sound ("ogre/ogsawatk.wav");
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// self.ad_sight_sound = "ogre/ogwake.wav";
	self.set (&qfields::ad_sight_sound, qstr::ogre_ogwake_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.spawnflags & ad_MON_OGRE_NAIL) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model (ad_MODEL_PROJ_NGRED);
		bi::precache_model (Str (G->ad_MODEL_PROJ_NGRED));
		// precache_sound("ogre/nail_fire.wav");
		bi::precache_sound (qstr::ogre_nail_fire_wav);
		// if (self.ad_attack_count < 1) self.ad_attack_count = 5;
		if (self->ad_attack_count < 1.0f)
		{
			self.set (&qfields::ad_attack_count, 5.0f);
		}
		// if (self.ad_poisonous) {
	}
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// };
}

// ad/ad_mon_ogre.qc:514
void ad_monster_ogre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre);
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
	if (qc::VR_HUM_Replace ((static_cast<int> (E (G->self)->spawnflags) & 2) != 0 ? armed::ogreFlak : armed::ogreAd) != 0.0f)
	{
		return; // AD support: an armed ogre with its weapons (vr_agogre: vr_humrepl.cpp)
	}
	// ad_monster_ogre_precache();
	qc::ad_monster_ogre_precache (game::self ());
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
	// self.ad_gibhealth = -80;
	game::self ().set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;    // Low pain flinch
	game::self ().set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small sounding feet
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEOGRE; // Chainsaw range
	game::self ().set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_no_zaware = ad_TRUE;    // Always NOT zware
	game::self ().set (&qfields::ad_no_zaware, G->TRUE_);
	// self.ad_attack_offset = '24 0 20';  // Run + Gun vector
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// self.ad_deathstring = " was destroyed by an Ogre\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_destroyed_by_an_ogre_nl);
	// if (self.health < 1) self.health = ad_HP_MONOGRE;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->MAX_CHARMER_DISTANCE_);
	}
	// if (self.spawnflags & ad_MON_OGRE_GREEN) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_OGRE_GRNUPG;
		game::self ().set (&qfields::health, E (G->self)->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		game::self ().set (&qfields::skin, 1.0f);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_ogre_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_ogre_stand1);
	// self.ad_th_walk = ad_ogre_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_ogre_walk1);
	// self.ad_th_run = ad_ogre_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_ogre_run1);
	// self.ad_th_melee = ad_ogre_melee;
	game::self ().set (&qfields::ad_th_melee, G->ad_ogre_melee);
	// self.ad_th_missile = ad_ogre_shoot1;
	game::self ().set (&qfields::ad_th_missile, G->ad_ogre_shoot1);
	// self.ad_th_pain = ad_ogre_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_ogre_pain);
	// self.ad_th_die = ad_ogre_die;
	game::self ().set (&qfields::ad_th_die, G->ad_ogre_die);
	// self.ad_th_wakeup = ad_ogre_wakeup1;
	game::self ().set (&qfields::ad_th_wakeup, G->ad_ogre_wakeup1);
	// if (self.spawnflags & ad_MON_OGRE_NAIL) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ammo_nails < 0) self.ammo_nails = 0;
		if (E (G->self)->ammo_nails < 0.0f)
		{
			game::self ().set (&qfields::ammo_nails, 0.0f);
			// else if (self.ammo_nails == 0) self.ammo_nails = 5;
		}
		else if (E (G->self)->ammo_nails == 0.0f)
		{
			game::self ().set (&qfields::ammo_nails, 5.0f);
		}
		// self.ad_th_missile = ad_ogre_nail1;
		game::self ().set (&qfields::ad_th_missile, G->ad_ogre_nail1);
		// else {
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	else
	{
		if (E (G->self)->ammo_rockets < 0.0f)
		{
			game::self ().set (&qfields::ammo_rockets, 0.0f);
			// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
		}
		else if (E (G->self)->ammo_rockets == 0.0f)
		{
			game::self ().set (&qfields::ammo_rockets, 2.0f);
		}
		// self.ad_th_missile = ad_ogre_shoot1;
		game::self ().set (&qfields::ad_th_missile, G->ad_ogre_shoot1);
		// self.ad_classtype = ad_CT_MONOGRE;  // Old style ogre
	}
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONOGRE);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_ogre.qc:581
void ad_monster_ogre_marksman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_marksman);
	// void() ad_monster_ogre_marksman = { ad_monster_ogre (); };
	qc::ad_monster_ogre ();
}

// ad/ad_mon_ogre.qc:585
void ad_monster_ogre_flak ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_ogre_flak);
	// self.spawnflags = self.spawnflags | ad_MON_OGRE_NAIL;
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
	// ad_monster_ogre ();
	qc::ad_monster_ogre ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_ogre[] = {
	// ad/ad_mon_ogre.qc:51
	{fnum::ad_ogre_stand1, 0, fnum::ad_ogre_stand2, [] (Ent) { qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_ogre_stand2, 1, fnum::ad_ogre_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_ogre_stand3, 2, fnum::ad_ogre_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_ogre_stand4, 3, fnum::ad_ogre_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_ogre_stand5, 4, fnum::ad_ogre_stand6, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_ogre_stand6, 5, fnum::ad_ogre_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_ogre_stand7, 6, fnum::ad_ogre_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_ogre_stand8, 7, fnum::ad_ogre_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_ogre_stand9, 8, fnum::ad_ogre_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9

	// ad/ad_mon_ogre.qc:62
	{fnum::ad_ogre_walk1, 9, fnum::ad_ogre_walk2, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk1
	{fnum::ad_ogre_walk2, 10, fnum::ad_ogre_walk3, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk2
	{fnum::ad_ogre_walk3, 11, fnum::ad_ogre_walk4, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (2.0f); }}, // $walk3
	{fnum::ad_ogre_walk4, 12, fnum::ad_ogre_walk5, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk4
	{fnum::ad_ogre_walk5, 13, fnum::ad_ogre_walk6, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk5
	{fnum::ad_ogre_walk6, 14, fnum::ad_ogre_walk7, ad_ogre_walk6_act}, // $walk6
	{fnum::ad_ogre_walk7, 15, fnum::ad_ogre_walk8, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk7
	{fnum::ad_ogre_walk8, 16, fnum::ad_ogre_walk9, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk8
	{fnum::ad_ogre_walk9, 17, fnum::ad_ogre_walk10, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_ogre_walk10, 18, fnum::ad_ogre_walk11, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk10
	{fnum::ad_ogre_walk11, 19, fnum::ad_ogre_walk12, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk11
	{fnum::ad_ogre_walk12, 20, fnum::ad_ogre_walk13, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk12
	{fnum::ad_ogre_walk13, 21, fnum::ad_ogre_walk14, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk13
	{fnum::ad_ogre_walk14, 22, fnum::ad_ogre_walk15, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk14
	{fnum::ad_ogre_walk15, 23, fnum::ad_ogre_walk16, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk15
	{fnum::ad_ogre_walk16, 24, fnum::ad_ogre_walk1, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk16

	// ad/ad_mon_ogre.qc:81
	{fnum::ad_ogre_run1, 25, fnum::ad_ogre_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (9.0f); }}, // $run1
	{fnum::ad_ogre_run2, 26, fnum::ad_ogre_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (12.0f); }}, // $run2
	{fnum::ad_ogre_run3, 27, fnum::ad_ogre_run4, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $run3
	{fnum::ad_ogre_run4, 28, fnum::ad_ogre_run5, [] (Ent) { qc::ad_ai_run (22.0f); }}, // $run4
	{fnum::ad_ogre_run5, 29, fnum::ad_ogre_run6, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run5
	{fnum::ad_ogre_run6, 30, fnum::ad_ogre_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (4.0f); }}, // $run6
	{fnum::ad_ogre_run7, 31, fnum::ad_ogre_run8, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run7
	{fnum::ad_ogre_run8, 32, fnum::ad_ogre_run1, [] (Ent) { qc::ad_ai_run (24.0f); }}, // $run8

	// ad/ad_mon_ogre.qc:118
	{fnum::ad_ogre_swing1, 33, fnum::ad_ogre_swing2, [] (Ent self) { qc::ad_ai_charge (self, 11.0f); }}, // $swing1
	{fnum::ad_ogre_swing2, 34, fnum::ad_ogre_swing3, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $swing2
	{fnum::ad_ogre_swing3, 35, fnum::ad_ogre_swing4, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $swing3
	{fnum::ad_ogre_swing4, 36, fnum::ad_ogre_swing5, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $swing4
	{fnum::ad_ogre_swing5, 37, fnum::ad_ogre_swing6, ad_ogre_swing5_act}, // $swing5
	{fnum::ad_ogre_swing6, 38, fnum::ad_ogre_swing7, ad_ogre_swing6_act}, // $swing6
	{fnum::ad_ogre_swing7, 39, fnum::ad_ogre_swing8, ad_ogre_swing7_act}, // $swing7
	{fnum::ad_ogre_swing8, 40, fnum::ad_ogre_swing9, ad_ogre_swing8_act}, // $swing8
	{fnum::ad_ogre_swing9, 41, fnum::ad_ogre_swing10, ad_ogre_swing9_act}, // $swing9
	{fnum::ad_ogre_swing10, 42, fnum::ad_ogre_swing11, ad_ogre_swing10_act}, // $swing10
	{fnum::ad_ogre_swing11, 43, fnum::ad_ogre_swing12, ad_ogre_swing11_act}, // $swing11
	{fnum::ad_ogre_swing12, 44, fnum::ad_ogre_swing13, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $swing12
	{fnum::ad_ogre_swing13, 45, fnum::ad_ogre_swing14, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); }}, // $swing13
	{fnum::ad_ogre_swing14, 46, fnum::ad_ogre_run1, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $swing14

	// ad/ad_mon_ogre.qc:135
	{fnum::ad_ogre_smash1, 47, fnum::ad_ogre_smash2, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $smash1
	{fnum::ad_ogre_smash2, 48, fnum::ad_ogre_smash3, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash2
	{fnum::ad_ogre_smash3, 49, fnum::ad_ogre_smash4, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash3
	{fnum::ad_ogre_smash4, 50, fnum::ad_ogre_smash5, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash4
	{fnum::ad_ogre_smash5, 51, fnum::ad_ogre_smash6, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $smash5
	{fnum::ad_ogre_smash6, 52, fnum::ad_ogre_smash7, ad_ogre_smash6_act}, // $smash6
	{fnum::ad_ogre_smash7, 53, fnum::ad_ogre_smash8, ad_ogre_smash7_act}, // $smash7
	{fnum::ad_ogre_smash8, 54, fnum::ad_ogre_smash9, ad_ogre_smash8_act}, // $smash8
	{fnum::ad_ogre_smash9, 55, fnum::ad_ogre_smash10, ad_ogre_smash9_act}, // $smash9
	// AD support: melee arc: the s
	{fnum::ad_ogre_smash10, 56, fnum::ad_ogre_smash11, [] (Ent) { QCPP_VM (); G->vr_melee_ahead = G->TRUE_; qc::ad_chainsaw (1.0f, 1.0f); G->vr_melee_ahead = G->cVR_OffHand; }}, // $smash10
	{fnum::ad_ogre_smash11, 57, fnum::ad_ogre_smash12, ad_ogre_smash11_act}, // $smash11
	{fnum::ad_ogre_smash12, 58, fnum::ad_ogre_smash13, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash12
	{fnum::ad_ogre_smash13, 59, fnum::ad_ogre_smash14, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $smash13
	{fnum::ad_ogre_smash14, 60, fnum::ad_ogre_run1, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); }}, // $smash14

	// ad/ad_mon_ogre.qc:195
	{fnum::ad_ogre_shoot1, 61, fnum::ad_ogre_shoot2, ad_ogre_shoot1_act}, // $shoot1
	{fnum::ad_ogre_shoot2, 62, fnum::ad_ogre_shoot3, ad_ogre_shoot2_act}, // $shoot2
	{fnum::ad_ogre_shoot3, 62, fnum::ad_ogre_shoot4, ad_ogre_shoot3_act}, // $shoot2
	{fnum::ad_ogre_shoot4, 63, fnum::ad_ogre_shoot5, ad_ogre_shoot4_act}, // $shoot3
	{fnum::ad_ogre_shoot5, 64, fnum::ad_ogre_shoot6}, // $shoot4
	{fnum::ad_ogre_shoot6, 65, fnum::ad_ogre_shoot7}, // $shoot5
	{fnum::ad_ogre_shoot7, 66, fnum::ad_ogre_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot6

	// ad/ad_mon_ogre.qc:220
	{fnum::ad_ogre_nail1, 61, fnum::ad_ogre_nail2, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot1
	{fnum::ad_ogre_nail2, 62, fnum::ad_ogre_nail3, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot2
	{fnum::ad_ogre_nail3, 62, fnum::ad_ogre_nail4, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot2
	{fnum::ad_ogre_nail4, 63, fnum::ad_ogre_nail5, [] (Ent self) { qc::ad_ai_face (self); qc::ad_OgreFireNails (self); }}, // $shoot3
	{fnum::ad_ogre_nail5, 64, fnum::ad_ogre_nail6}, // $shoot4
	{fnum::ad_ogre_nail6, 65, fnum::ad_ogre_nail7}, // $shoot5
	{fnum::ad_ogre_nail7, 66, fnum::ad_ogre_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot6

	// ad/ad_mon_ogre.qc:231
	{fnum::ad_ogre_pain1, 67, fnum::ad_ogre_pain2}, // $pain1
	{fnum::ad_ogre_pain2, 68, fnum::ad_ogre_pain3}, // $pain2
	{fnum::ad_ogre_pain3, 69, fnum::ad_ogre_pain4}, // $pain3
	{fnum::ad_ogre_pain4, 70, fnum::ad_ogre_pain5}, // $pain4
	{fnum::ad_ogre_pain5, 71, fnum::ad_ogre_run1}, // $pain5

	// ad/ad_mon_ogre.qc:238
	{fnum::ad_ogre_painb1, 72, fnum::ad_ogre_painb2}, // $painb1
	{fnum::ad_ogre_painb2, 73, fnum::ad_ogre_painb3}, // $painb2
	{fnum::ad_ogre_painb3, 74, fnum::ad_ogre_run1}, // $painb3

	// ad/ad_mon_ogre.qc:243
	{fnum::ad_ogre_painc1, 75, fnum::ad_ogre_painc2}, // $painc1
	{fnum::ad_ogre_painc2, 76, fnum::ad_ogre_painc3}, // $painc2
	{fnum::ad_ogre_painc3, 77, fnum::ad_ogre_painc4}, // $painc3
	{fnum::ad_ogre_painc4, 78, fnum::ad_ogre_painc5}, // $painc4
	{fnum::ad_ogre_painc5, 79, fnum::ad_ogre_painc6}, // $painc5
	{fnum::ad_ogre_painc6, 80, fnum::ad_ogre_run1}, // $painc6

	// ad/ad_mon_ogre.qc:251
	{fnum::ad_ogre_paind1, 81, fnum::ad_ogre_paind2}, // $paind1
	{fnum::ad_ogre_paind2, 82, fnum::ad_ogre_paind3, [] (Ent self) { qc::ad_ai_pain (self, 10.0f); }}, // $paind2
	{fnum::ad_ogre_paind3, 83, fnum::ad_ogre_paind4, [] (Ent self) { qc::ad_ai_pain (self, 9.0f); }}, // $paind3
	{fnum::ad_ogre_paind4, 84, fnum::ad_ogre_paind5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_pain (self, 4.0f); }}, // $paind4
	{fnum::ad_ogre_paind5, 85, fnum::ad_ogre_paind6}, // $paind5
	{fnum::ad_ogre_paind6, 86, fnum::ad_ogre_paind7}, // $paind6
	{fnum::ad_ogre_paind7, 87, fnum::ad_ogre_paind8}, // $paind7
	{fnum::ad_ogre_paind8, 88, fnum::ad_ogre_paind9}, // $paind8
	{fnum::ad_ogre_paind9, 89, fnum::ad_ogre_paind10}, // $paind9
	{fnum::ad_ogre_paind10, 90, fnum::ad_ogre_paind11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $paind10
	{fnum::ad_ogre_paind11, 91, fnum::ad_ogre_paind12}, // $paind11
	{fnum::ad_ogre_paind12, 92, fnum::ad_ogre_paind13, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $paind12
	{fnum::ad_ogre_paind13, 93, fnum::ad_ogre_paind14}, // $paind13
	{fnum::ad_ogre_paind14, 94, fnum::ad_ogre_paind15}, // $paind14
	{fnum::ad_ogre_paind15, 95, fnum::ad_ogre_paind16}, // $paind15
	{fnum::ad_ogre_paind16, 96, fnum::ad_ogre_run1}, // $paind16

	// ad/ad_mon_ogre.qc:269
	{fnum::ad_ogre_paine1, 97, fnum::ad_ogre_paine2}, // $paine1
	{fnum::ad_ogre_paine2, 98, fnum::ad_ogre_paine3, [] (Ent self) { qc::ad_ai_pain (self, 10.0f); }}, // $paine2
	{fnum::ad_ogre_paine3, 99, fnum::ad_ogre_paine4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_pain (self, 9.0f); }}, // $paine3
	{fnum::ad_ogre_paine4, 100, fnum::ad_ogre_paine5, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $paine4
	{fnum::ad_ogre_paine5, 101, fnum::ad_ogre_paine6}, // $paine5
	{fnum::ad_ogre_paine6, 102, fnum::ad_ogre_paine7}, // $paine6
	{fnum::ad_ogre_paine7, 103, fnum::ad_ogre_paine8}, // $paine7
	{fnum::ad_ogre_paine8, 104, fnum::ad_ogre_paine9}, // $paine8
	{fnum::ad_ogre_paine9, 105, fnum::ad_ogre_paine10}, // $paine9
	{fnum::ad_ogre_paine10, 106, fnum::ad_ogre_paine11}, // $paine10
	{fnum::ad_ogre_paine11, 107, fnum::ad_ogre_paine12}, // $paine11
	{fnum::ad_ogre_paine12, 108, fnum::ad_ogre_paine13}, // $paine12
	{fnum::ad_ogre_paine13, 109, fnum::ad_ogre_paine14}, // $paine13
	{fnum::ad_ogre_paine14, 110, fnum::ad_ogre_paine15}, // $paine14
	{fnum::ad_ogre_paine15, 111, fnum::ad_ogre_run1}, // $paine15

	// ad/ad_mon_ogre.qc:329
	{fnum::ad_ogre_die1, 112, fnum::ad_ogre_die2}, // $death1
	{fnum::ad_ogre_die2, 113, fnum::ad_ogre_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_ogre_die3, 114, fnum::ad_ogre_die4, ad_ogre_die3_act}, // $death3
	{fnum::ad_ogre_die4, 115, fnum::ad_ogre_die5}, // $death4
	{fnum::ad_ogre_die5, 116, fnum::ad_ogre_die6}, // $death5
	{fnum::ad_ogre_die6, 117, fnum::ad_ogre_die7}, // $death6
	{fnum::ad_ogre_die7, 118, fnum::ad_ogre_die8}, // $death7
	{fnum::ad_ogre_die8, 119, fnum::ad_ogre_die9}, // $death8
	{fnum::ad_ogre_die9, 120, fnum::ad_ogre_die10}, // $death9
	{fnum::ad_ogre_die10, 121, fnum::ad_ogre_die11}, // $death10
	{fnum::ad_ogre_die11, 122, fnum::ad_ogre_die12}, // $death11
	{fnum::ad_ogre_die12, 123, fnum::ad_ogre_die13}, // $death12
	{fnum::ad_ogre_die13, 124, fnum::ad_ogre_die14, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death13
	{fnum::ad_ogre_die14, 125, fnum::ad_ogre_die14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death14

	// ad/ad_mon_ogre.qc:346
	{fnum::ad_ogre_bdie1, 126, fnum::ad_ogre_bdie2}, // $bdeath1
	{fnum::ad_ogre_bdie2, 127, fnum::ad_ogre_bdie3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 5.0f); }}, // $bdeath2
	{fnum::ad_ogre_bdie3, 128, fnum::ad_ogre_bdie4, ad_ogre_bdie3_act}, // $bdeath3
	{fnum::ad_ogre_bdie4, 129, fnum::ad_ogre_bdie5, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $bdeath4
	{fnum::ad_ogre_bdie5, 130, fnum::ad_ogre_bdie6, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $bdeath5
	{fnum::ad_ogre_bdie6, 131, fnum::ad_ogre_bdie7, [] (Ent self) { qc::ad_ai_forward (self, 7.0f); }}, // $bdeath6
	{fnum::ad_ogre_bdie7, 132, fnum::ad_ogre_bdie8, [] (Ent self) { qc::ad_ai_forward (self, 25.0f); }}, // $bdeath7
	{fnum::ad_ogre_bdie8, 133, fnum::ad_ogre_bdie9}, // $bdeath8
	{fnum::ad_ogre_bdie9, 134, fnum::ad_ogre_bdie10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $bdeath9
	{fnum::ad_ogre_bdie10, 135, fnum::ad_ogre_bdie10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $bdeath10

	// ad/ad_mon_ogre.qc:377
	{fnum::ad_ogre_wakeup1, 53, fnum::ad_ogre_wakeup2, [] (Ent self) { qc::ad_monster_sightsound (self); }}, // $smash7
	{fnum::ad_ogre_wakeup2, 52, fnum::ad_ogre_wakeup3}, // $smash6
	{fnum::ad_ogre_wakeup3, 54, fnum::ad_ogre_wakeup4}, // $smash8
	{fnum::ad_ogre_wakeup4, 55, fnum::ad_ogre_wakeup5}, // $smash9
	{fnum::ad_ogre_wakeup5, 56, fnum::ad_ogre_wakeup6}, // $smash10
	{fnum::ad_ogre_wakeup6, 57, fnum::ad_ogre_wakeup7}, // $smash11
	{fnum::ad_ogre_wakeup7, 58, fnum::ad_ogre_wakeup8}, // $smash12
	{fnum::ad_ogre_wakeup8, 59, fnum::ad_ogre_wakeup9}, // $smash13
	{fnum::ad_ogre_wakeup9, 60, fnum::ad_ogre_run1}, // $smash14

	// ad/ad_mon_ogre.qc:390
	{fnum::ad_ogre_fishd6, 86, fnum::ad_ogre_fishd7}, // $paind6
	{fnum::ad_ogre_fishd7, 87, fnum::ad_ogre_fishd8}, // $paind7
	{fnum::ad_ogre_fishd8, 88, fnum::ad_ogre_fishd9}, // $paind8
	{fnum::ad_ogre_fishd9, 89, fnum::ad_ogre_fishd10}, // $paind9
	{fnum::ad_ogre_fishd10, 90, fnum::ad_ogre_fishd11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $paind10
	{fnum::ad_ogre_fishd11, 91, fnum::ad_ogre_fishd12}, // $paind11
	{fnum::ad_ogre_fishd12, 92, fnum::ad_ogre_fishd13, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $paind12
	{fnum::ad_ogre_fishd13, 93, fnum::ad_ogre_fishd14}, // $paind13
	{fnum::ad_ogre_fishd14, 94, fnum::ad_ogre_fishd15}, // $paind14
	{fnum::ad_ogre_fishd15, 95, fnum::ad_ogre_fishd16}, // $paind15
	{fnum::ad_ogre_fishd16, 96, fnum::ad_ogre_run1, ad_ogre_fishd16_act}, // $paind16
};
// clang-format on
extern const game::FrameTable ad_mon_ogre_frames {frames_ad_mon_ogre, (int)Q_COUNTOF (frames_ad_mon_ogre)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_chainsaw ()
{
	float* const qg = qcvm->globals;
	qc::ad_chainsaw (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ogre_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_melee (game::self ());
	QCPP_DONEG ();
}
void ad_OgreFireNails ()
{
	float* const qg = qcvm->globals;
	qc::ad_OgreFireNails (game::self ());
	QCPP_DONEG ();
}
void ad_ogre_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_ogre_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_die ();
	QCPP_DONEG ();
}
void ad_ogre_fishwakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_ogre_fishwakeup ();
	QCPP_DONEG ();
}
void ad_monster_ogre_precache ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre_precache (game::self ());
	QCPP_DONEG ();
}
void ad_monster_ogre ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre ();
	QCPP_DONEG ();
}
void ad_monster_ogre_marksman ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre_marksman ();
	QCPP_DONEG ();
}
void ad_monster_ogre_flak ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_ogre_flak ();
	QCPP_DONEG ();
}
} // namespace qct
