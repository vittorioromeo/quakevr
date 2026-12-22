// vr_mg3_chthon.cpp -- the game code of QuakeC's vr_mg3_chthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_chthon.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int wait = 511;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int velocity_z = 18;
constexpr int count = 527;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Chthon_Available = 8925;
constexpr int boss_final_face = 8926;
constexpr int boss_final_rise1 = 8927;
constexpr int boss_final_rise2 = 8928;
constexpr int boss_final_rise3 = 8929;
constexpr int boss_final_rise4 = 8930;
constexpr int boss_final_rise5 = 8931;
constexpr int boss_final_rise6 = 8932;
constexpr int boss_final_rise7 = 8933;
constexpr int boss_final_rise8 = 8934;
constexpr int boss_final_rise9 = 8935;
constexpr int boss_final_rise10 = 8936;
constexpr int boss_final_rise11 = 8937;
constexpr int boss_final_rise12 = 8938;
constexpr int boss_final_rise13 = 8939;
constexpr int boss_final_rise14 = 8940;
constexpr int boss_final_rise15 = 8941;
constexpr int boss_final_rise16 = 8942;
constexpr int boss_final_rise17 = 8943;
constexpr int boss_final_idle1 = 8944;
constexpr int boss_final_idle2 = 8945;
constexpr int boss_final_idle3 = 8946;
constexpr int boss_final_idle4 = 8947;
constexpr int boss_final_idle5 = 8948;
constexpr int boss_final_idle6 = 8949;
constexpr int boss_final_idle7 = 8950;
constexpr int boss_final_idle8 = 8951;
constexpr int boss_final_idle9 = 8952;
constexpr int boss_final_idle10 = 8953;
constexpr int boss_final_idle11 = 8954;
constexpr int boss_final_idle12 = 8955;
constexpr int boss_final_idle13 = 8956;
constexpr int boss_final_idle14 = 8957;
constexpr int boss_final_idle15 = 8958;
constexpr int boss_final_idle16 = 8959;
constexpr int boss_final_idle17 = 8960;
constexpr int boss_final_idle18 = 8961;
constexpr int boss_final_idle19 = 8962;
constexpr int boss_final_idle20 = 8963;
constexpr int boss_final_idle21 = 8964;
constexpr int boss_final_idle22 = 8965;
constexpr int boss_final_idle23 = 8966;
constexpr int boss_final_idle24 = 8967;
constexpr int boss_final_idle25 = 8968;
constexpr int boss_final_idle26 = 8969;
constexpr int boss_final_idle27 = 8970;
constexpr int boss_final_idle28 = 8971;
constexpr int boss_final_idle29 = 8972;
constexpr int boss_final_idle30 = 8973;
constexpr int boss_final_idle31 = 8974;
constexpr int boss_final_mg1 = 8975;
constexpr int boss_final_mg2 = 8976;
constexpr int boss_final_mg3 = 8977;
constexpr int boss_final_mg4 = 8978;
constexpr int boss_final_mg5 = 8979;
constexpr int boss_final_mg6 = 8980;
constexpr int boss_final_mg7 = 8981;
constexpr int boss_final_mg8 = 8982;
constexpr int boss_final_missile1 = 8983;
constexpr int boss_final_missile2 = 8984;
constexpr int boss_final_missile3 = 8985;
constexpr int boss_final_missile4 = 8986;
constexpr int boss_final_missile5 = 8987;
constexpr int boss_final_missile6 = 8988;
constexpr int boss_final_missile7 = 8989;
constexpr int boss_final_missile8 = 8990;
constexpr int boss_final_missile9 = 8991;
constexpr int boss_final_missile10 = 8992;
constexpr int boss_final_missile11 = 8993;
constexpr int boss_final_missile12 = 8994;
constexpr int boss_final_missile13 = 8995;
constexpr int boss_final_missile14 = 8996;
constexpr int boss_final_missile15 = 8997;
constexpr int boss_final_missile16 = 8998;
constexpr int boss_final_missile17 = 8999;
constexpr int boss_final_missile18 = 9000;
constexpr int boss_final_missile19 = 9001;
constexpr int boss_final_missile20 = 9002;
constexpr int boss_final_missile21 = 9003;
constexpr int boss_final_missile22 = 9004;
constexpr int boss_final_missile23 = 9005;
constexpr int boss_final_decide = 9006;
constexpr int boss_final_shocka1 = 9007;
constexpr int boss_final_shocka2 = 9008;
constexpr int boss_final_shocka3 = 9009;
constexpr int boss_final_shocka4 = 9010;
constexpr int boss_final_shocka5 = 9011;
constexpr int boss_final_shocka6 = 9012;
constexpr int boss_final_shocka7 = 9013;
constexpr int boss_final_shocka8 = 9014;
constexpr int boss_final_shocka9 = 9015;
constexpr int boss_final_shocka10 = 9016;
constexpr int boss_final_shockb1 = 9017;
constexpr int boss_final_shockb2 = 9018;
constexpr int boss_final_shockb3 = 9019;
constexpr int boss_final_shockb4 = 9020;
constexpr int boss_final_shockb5 = 9021;
constexpr int boss_final_shockb6 = 9022;
constexpr int boss_final_shockb7 = 9023;
constexpr int boss_final_shockb8 = 9024;
constexpr int boss_final_shockb9 = 9025;
constexpr int boss_final_shockb10 = 9026;
constexpr int MG3_Chthon_HasArena = 9027;
constexpr int MG3_Chthon_UseField = 9028;
constexpr int boss_final_upgrade = 9029;
constexpr int boss_final_shockc1 = 9030;
constexpr int boss_final_shockc2 = 9031;
constexpr int boss_final_shockc3 = 9032;
constexpr int boss_final_shockc4 = 9033;
constexpr int boss_final_shockc5 = 9034;
constexpr int boss_final_shockc6 = 9035;
constexpr int boss_final_shockc7 = 9036;
constexpr int boss_final_shockc8 = 9037;
constexpr int boss_final_shockc9 = 9038;
constexpr int boss_final_shockc10 = 9039;
constexpr int boss_final_death1 = 9040;
constexpr int boss_final_death2 = 9041;
constexpr int boss_final_death3 = 9042;
constexpr int boss_final_death4 = 9043;
constexpr int boss_final_death5 = 9044;
constexpr int boss_final_death6 = 9045;
constexpr int boss_final_death7 = 9046;
constexpr int boss_final_death8 = 9047;
constexpr int boss_final_death9 = 9048;
constexpr int boss_final_death10 = 9049;
constexpr int MG3_Chthon_Rock = 9050;
constexpr int MG3_Chthon_RadiusDamage = 9051;
constexpr int boss_final_missile_line_b = 9052;
constexpr int boss_final_missile_blast = 9053;
constexpr int boss_final_missile = 9054;
constexpr int MG3_Chthon_SpiralStep = 9055;
constexpr int MG3_Chthon_Spiral = 9056;
constexpr int MG3_Chthon_Circle = 9057;
constexpr int MG3_Chthon_CircleLater = 9058;
constexpr int MG3_Chthon_Body = 9059;
constexpr int boss_final_awake = 9060;
constexpr int boss_final_pain = 9061;
constexpr int MG3_ChthonDamage = 9062;
constexpr int VR_ComfortFade = 9063;
constexpr int MG3_Chthon_Teleport = 9064;
constexpr int info_boss_teleport_first = 9065;
constexpr int info_boss_teleport_second = 9066;
constexpr int info_boss_teleport_boss = 9067;
constexpr int trigger_boss_teleport_use = 9068;
constexpr int trigger_boss_teleport = 9069;
constexpr int MG3_Chthon_Gib = 9070;
constexpr int MG3_Chthon_End = 9071;
constexpr int MG3_Chthon_Finale = 9072;
constexpr int MG3_Chthon_Precache = 9073;
constexpr int monster_boss_final = 9074;
constexpr int MG3_Chthon_SpawnerWake = 9075;
constexpr int MG3_Chthon_FromSpawner = 9076;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss1_death_wav {61930}; // "boss1/death.wav"
constexpr game::StrImm boss1_out1_wav {61922}; // "boss1/out1.wav"
constexpr game::StrImm boss1_pain_wav {61941}; // "boss1/pain.wav"
constexpr game::StrImm boss1_sight1_wav {61923}; // "boss1/sight1.wav"
constexpr game::StrImm boss1_throw_wav {61934}; // "boss1/throw.wav"
constexpr game::StrImm boss2_pop2_wav {62010}; // "boss2/pop2.wav"
constexpr game::StrImm chthon_circle {63121}; // "chthon_circle"
constexpr game::StrImm chthon_ending {63129}; // "chthon_ending"
constexpr game::StrImm chthon_no_free_teleport_point_for {63127}; // "Chthon: no free teleport point for a player\n"
constexpr game::StrImm chthon_phase_g_nl {63109}; // "Chthon: phase %g\n"
constexpr game::StrImm chthon_spiral {63120}; // "chthon_spiral"
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm info_boss_teleport_boss {63126}; // "info_boss_teleport_boss"
constexpr game::StrImm info_boss_teleport_first {63108}; // "info_boss_teleport_first"
constexpr game::StrImm info_boss_teleport_second {63125}; // "info_boss_teleport_second"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_boss_final {55936}; // "monster_boss_final"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm owned_mg3_progs_rogue_plasma_mdl {63097}; // "owned/mg3/progs/rogue/plasma.mdl"
constexpr game::StrImm owned_mg3_progs_rogue_sphere_mdl {63066}; // "owned/mg3/progs/rogue/sphere.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_boss_mdl {56466}; // "progs/boss.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm rock {63110}; // "rock"
constexpr game::StrImm vr_comfort_fade_nl {63124}; // "vr_comfort_fade\n"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_chthon.qc:63
float MG3_Chthon_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Available);
	float t0;
	// return fileexists("progs/boss.mdl") && fileexists("owned/mg3/progs/rogue/sphere.mdl") &&
	t0 = bi::fileexists (qstr::progs_boss_mdl);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_sphere_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// fileexists("owned/mg3/progs/rogue/plasma.mdl");
		bi::fileexists (qstr::owned_mg3_progs_rogue_plasma_mdl);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_chthon.qc:81
void boss_final_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_face);
	float t1 = F (86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.enemy.health <= 0 || random() < 0.02)
	t0 = QI (E (self->enemy)->health <= 0.0f);
	if (!t0)
	{
		t1 = qbi::random () < 0.0199999996f;
	}
	if (QF (t0) || t1)
	{
		// self.enemy = VR_NextPlayer(self.enemy);
		self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		// if(!self.enemy)
		if (!self->enemy)
		{
			// self.enemy = VR_NextPlayer(self.enemy);
			self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		}
		// if(self.enemy.health > 0)
	}
	if (E (self->enemy)->health > 0.0f)
	{
		// ai_face();
		qc::ai_face (self);
	}
	// };
}

// vr_mg3_chthon.qc:92
void boss_final_rise1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise1);
	// void() boss_final_rise1  = [$rise1,  boss_final_rise2 ] { sound(self, CHAN_WEAPON, "boss1/out1.wav", 1, ATTN_NORM); };
	self.state (0.0f, G->boss_final_rise2);
	qc::sound (self, G->TRUE_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
}

// vr_mg3_chthon.qc:93
void boss_final_rise2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise2);
	// void() boss_final_rise2  = [$rise2,  boss_final_rise3 ] { sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM); };
	self.state (1.0f, G->boss_final_rise3);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_);
}

// vr_mg3_chthon.qc:94
void boss_final_rise3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise3);
	// void() boss_final_rise3  = [$rise3,  boss_final_rise4 ] {};
	game::self ().state (2.0f, G->boss_final_rise4);
}

// vr_mg3_chthon.qc:95
void boss_final_rise4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise4);
	// void() boss_final_rise4  = [$rise4,  boss_final_rise5 ] {};
	game::self ().state (3.0f, G->boss_final_rise5);
}

// vr_mg3_chthon.qc:96
void boss_final_rise5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise5);
	// void() boss_final_rise5  = [$rise5,  boss_final_rise6 ] {};
	game::self ().state (4.0f, G->boss_final_rise6);
}

// vr_mg3_chthon.qc:97
void boss_final_rise6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise6);
	// void() boss_final_rise6  = [$rise6,  boss_final_rise7 ] {};
	game::self ().state (5.0f, G->boss_final_rise7);
}

// vr_mg3_chthon.qc:98
void boss_final_rise7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise7);
	// void() boss_final_rise7  = [$rise7,  boss_final_rise8 ] {};
	game::self ().state (6.0f, G->boss_final_rise8);
}

// vr_mg3_chthon.qc:99
void boss_final_rise8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise8);
	// void() boss_final_rise8  = [$rise8,  boss_final_rise9 ] {};
	game::self ().state (7.0f, G->boss_final_rise9);
}

// vr_mg3_chthon.qc:100
void boss_final_rise9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise9);
	// void() boss_final_rise9  = [$rise9,  boss_final_rise10] {};
	game::self ().state (8.0f, G->boss_final_rise10);
}

// vr_mg3_chthon.qc:101
void boss_final_rise10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise10);
	// void() boss_final_rise10 = [$rise10, boss_final_rise11] {};
	game::self ().state (9.0f, G->boss_final_rise11);
}

// vr_mg3_chthon.qc:102
void boss_final_rise11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise11);
	// void() boss_final_rise11 = [$rise11, boss_final_rise12] {};
	game::self ().state (10.0f, G->boss_final_rise12);
}

// vr_mg3_chthon.qc:103
void boss_final_rise12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise12);
	// void() boss_final_rise12 = [$rise12, boss_final_rise13] {};
	game::self ().state (11.0f, G->boss_final_rise13);
}

// vr_mg3_chthon.qc:104
void boss_final_rise13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise13);
	// void() boss_final_rise13 = [$rise13, boss_final_rise14] {};
	game::self ().state (12.0f, G->boss_final_rise14);
}

// vr_mg3_chthon.qc:105
void boss_final_rise14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise14);
	// void() boss_final_rise14 = [$rise14, boss_final_rise15] {};
	game::self ().state (13.0f, G->boss_final_rise15);
}

// vr_mg3_chthon.qc:106
void boss_final_rise15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise15);
	// void() boss_final_rise15 = [$rise15, boss_final_rise16] {};
	game::self ().state (14.0f, G->boss_final_rise16);
}

// vr_mg3_chthon.qc:107
void boss_final_rise16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise16);
	// void() boss_final_rise16 = [$rise16, boss_final_rise17] {};
	game::self ().state (15.0f, G->boss_final_rise17);
}

// vr_mg3_chthon.qc:108
void boss_final_rise17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_rise17);
	// void() boss_final_rise17 = [$rise17, boss_final_missile1] {};
	game::self ().state (16.0f, G->boss_final_missile1);
}

// vr_mg3_chthon.qc:110
void boss_final_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle1);
	// void() boss_final_idle1  = [$walk1,  boss_final_idle2 ] {};
	game::self ().state (17.0f, G->boss_final_idle2);
}

// vr_mg3_chthon.qc:111
void boss_final_idle2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle2);
	// void() boss_final_idle2  = [$walk2,  boss_final_idle3 ] { boss_final_face(); };
	self.state (18.0f, G->boss_final_idle3);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:112
void boss_final_idle3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle3);
	// void() boss_final_idle3  = [$walk3,  boss_final_idle4 ] { boss_final_face(); };
	self.state (19.0f, G->boss_final_idle4);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:113
void boss_final_idle4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle4);
	// void() boss_final_idle4  = [$walk4,  boss_final_idle5 ] { boss_final_face(); };
	self.state (20.0f, G->boss_final_idle5);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:114
void boss_final_idle5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle5);
	// void() boss_final_idle5  = [$walk5,  boss_final_idle6 ] { boss_final_face(); };
	self.state (21.0f, G->boss_final_idle6);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:115
void boss_final_idle6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle6);
	// void() boss_final_idle6  = [$walk6,  boss_final_idle7 ] { boss_final_face(); };
	self.state (22.0f, G->boss_final_idle7);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:116
void boss_final_idle7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle7);
	// void() boss_final_idle7  = [$walk7,  boss_final_idle8 ] { boss_final_face(); };
	self.state (23.0f, G->boss_final_idle8);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:117
void boss_final_idle8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle8);
	// void() boss_final_idle8  = [$walk8,  boss_final_idle9 ] { boss_final_face(); };
	self.state (24.0f, G->boss_final_idle9);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:118
void boss_final_idle9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle9);
	// void() boss_final_idle9  = [$walk9,  boss_final_idle10] { boss_final_face(); };
	self.state (25.0f, G->boss_final_idle10);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:119
void boss_final_idle10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle10);
	// void() boss_final_idle10 = [$walk10, boss_final_idle11] { boss_final_face(); };
	self.state (26.0f, G->boss_final_idle11);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:120
void boss_final_idle11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle11);
	// void() boss_final_idle11 = [$walk11, boss_final_idle12] { boss_final_face(); };
	self.state (27.0f, G->boss_final_idle12);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:121
void boss_final_idle12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle12);
	// void() boss_final_idle12 = [$walk12, boss_final_idle13] { boss_final_face(); };
	self.state (28.0f, G->boss_final_idle13);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:122
void boss_final_idle13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle13);
	// void() boss_final_idle13 = [$walk13, boss_final_idle14] { boss_final_face(); };
	self.state (29.0f, G->boss_final_idle14);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:123
void boss_final_idle14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle14);
	// void() boss_final_idle14 = [$walk14, boss_final_idle15] { boss_final_face(); };
	self.state (30.0f, G->boss_final_idle15);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:124
void boss_final_idle15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle15);
	// void() boss_final_idle15 = [$walk15, boss_final_idle16] { boss_final_face(); };
	self.state (31.0f, G->boss_final_idle16);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:125
void boss_final_idle16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle16);
	// void() boss_final_idle16 = [$walk16, boss_final_idle17] { boss_final_face(); };
	self.state (32.0f, G->boss_final_idle17);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:126
void boss_final_idle17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle17);
	// void() boss_final_idle17 = [$walk17, boss_final_idle18] { boss_final_face(); };
	self.state (33.0f, G->boss_final_idle18);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:127
void boss_final_idle18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle18);
	// void() boss_final_idle18 = [$walk18, boss_final_idle19] { boss_final_face(); };
	self.state (34.0f, G->boss_final_idle19);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:128
void boss_final_idle19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle19);
	// void() boss_final_idle19 = [$walk19, boss_final_idle20] { boss_final_face(); };
	self.state (35.0f, G->boss_final_idle20);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:129
void boss_final_idle20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle20);
	// void() boss_final_idle20 = [$walk20, boss_final_idle21] { boss_final_face(); };
	self.state (36.0f, G->boss_final_idle21);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:130
void boss_final_idle21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle21);
	// void() boss_final_idle21 = [$walk21, boss_final_idle22] { boss_final_face(); };
	self.state (37.0f, G->boss_final_idle22);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:131
void boss_final_idle22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle22);
	// void() boss_final_idle22 = [$walk22, boss_final_idle23] { boss_final_face(); };
	self.state (38.0f, G->boss_final_idle23);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:132
void boss_final_idle23 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle23);
	// void() boss_final_idle23 = [$walk23, boss_final_idle24] { boss_final_face(); };
	self.state (39.0f, G->boss_final_idle24);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:133
void boss_final_idle24 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle24);
	// void() boss_final_idle24 = [$walk24, boss_final_idle25] { boss_final_face(); };
	self.state (40.0f, G->boss_final_idle25);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:134
void boss_final_idle25 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle25);
	// void() boss_final_idle25 = [$walk25, boss_final_idle26] { boss_final_face(); };
	self.state (41.0f, G->boss_final_idle26);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:135
void boss_final_idle26 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle26);
	// void() boss_final_idle26 = [$walk26, boss_final_idle27] { boss_final_face(); };
	self.state (42.0f, G->boss_final_idle27);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:136
void boss_final_idle27 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle27);
	// void() boss_final_idle27 = [$walk27, boss_final_idle28] { boss_final_face(); };
	self.state (43.0f, G->boss_final_idle28);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:137
void boss_final_idle28 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle28);
	// void() boss_final_idle28 = [$walk28, boss_final_idle29] { boss_final_face(); };
	self.state (44.0f, G->boss_final_idle29);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:138
void boss_final_idle29 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle29);
	// void() boss_final_idle29 = [$walk29, boss_final_idle30] { boss_final_face(); };
	self.state (45.0f, G->boss_final_idle30);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:139
void boss_final_idle30 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle30);
	// void() boss_final_idle30 = [$walk30, boss_final_idle31] { boss_final_face(); };
	self.state (46.0f, G->boss_final_idle31);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:141
void boss_final_idle31 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_idle31);
	// void() boss_final_idle31 = [$walk31, boss_final_idle1 ]
	self.state (47.0f, G->boss_final_idle1);
	// boss_final_face();
	qc::boss_final_face (self);
	// if(self.enemy)
	if (self->enemy)
	{
		// boss_final_missile1();
		qc::boss_final_missile1 (self);
		// };
		return;
	}
	// boss_final_idle1();
	qc::boss_final_idle1 ();
	// };
}

// vr_mg3_chthon.qc:152
void boss_final_mg1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_mg1);
	// void() boss_final_mg1 = [$attack1, boss_final_mg2] { boss_final_face(); };
	self.state (57.0f, G->boss_final_mg2);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:153
void boss_final_mg2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_mg2);
	// void() boss_final_mg2 = [$attack2, boss_final_mg3] { boss_final_face(); };
	self.state (58.0f, G->boss_final_mg3);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:154
void boss_final_mg3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_mg3);
	// void() boss_final_mg3 = [$attack3, boss_final_mg4] { boss_final_face(); };
	self.state (59.0f, G->boss_final_mg4);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:155
void boss_final_mg4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_mg4);
	// void() boss_final_mg4 = [$attack4, boss_final_mg5] { boss_final_face(); };
	self.state (60.0f, G->boss_final_mg5);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:156
void boss_final_mg5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_mg5);
	// void() boss_final_mg5 = [$attack5, boss_final_mg6] { boss_final_face(); };
	self.state (61.0f, G->boss_final_mg6);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:157
void boss_final_mg6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_mg6);
	// void() boss_final_mg6 = [$attack6, boss_final_mg7] { boss_final_face(); };
	self.state (62.0f, G->boss_final_mg7);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:158
void boss_final_mg7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_mg7);
	float t0;
	int t1;
	// void() boss_final_mg7 = [$attack7, boss_final_mg8]
	self.state (63.0f, G->boss_final_mg8);
	// self.mg3_ch_volley = ((skill + 3) / 6) * 30;
	self.set (&qfields::mg3_ch_volley, ((G->skill + 3.0f) / 6.0f) * 30.0f);
	// self.mg3_ch_volley = self.mg3_ch_volley + floor(crandom() * 10 + 0.5);
	t0 = self->mg3_ch_volley;
	t1 = QI (qc::crandom () * 10.0f);
	t0 = t0 + qbi::floor (QF (t1) + 0.5f);
	self.set (&qfields::mg3_ch_volley, t0);
	// self.mg3_ch_left = self.mg3_ch_volley;
	self.set (&qfields::mg3_ch_left, self->mg3_ch_volley);
	// mg3_chthon_volleys = mg3_chthon_volleys + 1;
	G->mg3_chthon_volleys = G->mg3_chthon_volleys + 1.0f;
	// if(skill > 0)
	if (G->skill > 0.0f)
	{
		// self.attack_finished = time + 5; // (no fit interrupts it)
		self.set (&qfields::attack_finished, G->time + 5.0f);
	}
	// boss_final_face();
	qc::boss_final_face (self);
	// };
}

// vr_mg3_chthon.qc:168
void boss_final_mg8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_mg8);
	const Ent self = game::self ();
	float spread, fx, t0;
	// void() boss_final_mg8 = [$attack8, boss_final_missile1]
	self.state (64.0f, G->boss_final_missile1);
	// float spread = 1 - (self.mg3_ch_left / max(1, self.mg3_ch_volley)); // 0 at first, 1 at the end
	t0 = self->mg3_ch_left;
	t0 = t0 / qbi::max_ (1.0f, self->mg3_ch_volley);
	spread = 1.0f - t0;
	// spread = spread * spread;
	spread = spread * spread;
	// float fx = 0;
	fx = 0.0f;
	// if(self.mg3_ch_left % 2 == 0)
	t0 = qc::mod (self->mg3_ch_left, 2.0f) == 0.0f;
	if (QI (t0))
	{
		// fx = 1; // (wide)
		fx = 1.0f;
		// else
		// spread = spread * 0.5; // (focused)
	}
	else
	{
		spread = spread * 0.5f;
		// boss_final_missile_blast('270 60 210', spread, fx);
	}
	qc::boss_final_missile_blast (glm::vec3 (270.0f, 60.0f, 210.0f), spread, fx);
	// if(self.mg3_ch_left > 0)
	if (self->mg3_ch_left > 0.0f)
	{
		// self.think = boss_final_mg8;
		self.set (&qfields::think, G->boss_final_mg8);
	}
	// self.mg3_ch_left = self.mg3_ch_left - 1;
	self.set (&qfields::mg3_ch_left, self->mg3_ch_left - 1.0f);
	// boss_final_face();
	qc::boss_final_face (self);
	// };
}

// vr_mg3_chthon.qc:184
void boss_final_missile1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile1);
	// void() boss_final_missile1  = [$attack1,  boss_final_missile2 ] { self.mg3_chthon_immune = 0; boss_final_face(); };
	self.state (57.0f, G->boss_final_missile2);
	self.set (&qfields::mg3_chthon_immune, 0.0f);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:185
void boss_final_missile2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile2);
	// void() boss_final_missile2  = [$attack2,  boss_final_missile3 ] { boss_final_face(); };
	self.state (58.0f, G->boss_final_missile3);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:186
void boss_final_missile3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile3);
	// void() boss_final_missile3  = [$attack3,  boss_final_missile4 ] { boss_final_face(); };
	self.state (59.0f, G->boss_final_missile4);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:187
void boss_final_missile4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile4);
	// void() boss_final_missile4  = [$attack4,  boss_final_missile5 ] { boss_final_face(); };
	self.state (60.0f, G->boss_final_missile5);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:188
void boss_final_missile5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile5);
	// void() boss_final_missile5  = [$attack5,  boss_final_missile6 ] { boss_final_face(); };
	self.state (61.0f, G->boss_final_missile6);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:189
void boss_final_missile6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile6);
	// void() boss_final_missile6  = [$attack6,  boss_final_missile7 ] { boss_final_face(); };
	self.state (62.0f, G->boss_final_missile7);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:190
void boss_final_missile7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile7);
	// void() boss_final_missile7  = [$attack7,  boss_final_missile8 ] { boss_final_face(); };
	self.state (63.0f, G->boss_final_missile8);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:191
void boss_final_missile8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile8);
	// void() boss_final_missile8  = [$attack8,  boss_final_missile9 ] { boss_final_face(); };
	self.state (64.0f, G->boss_final_missile9);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:192
void boss_final_missile9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile9);
	// void() boss_final_missile9  = [$attack9,  boss_final_missile10] { boss_final_face(); };
	self.state (65.0f, G->boss_final_missile10);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:193
void boss_final_missile10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile10);
	// void() boss_final_missile10 = [$attack10, boss_final_missile11] { boss_final_missile('200 100 60'); };
	game::self ().state (66.0f, G->boss_final_missile11);
	qc::boss_final_missile (glm::vec3 (200.0f, 100.0f, 60.0f));
}

// vr_mg3_chthon.qc:194
void boss_final_missile11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile11);
	// void() boss_final_missile11 = [$attack11, boss_final_missile12] { boss_final_face(); };
	self.state (67.0f, G->boss_final_missile12);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:195
void boss_final_missile12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile12);
	// void() boss_final_missile12 = [$attack12, boss_final_missile13] { boss_final_face(); };
	self.state (68.0f, G->boss_final_missile13);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:196
void boss_final_missile13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile13);
	// void() boss_final_missile13 = [$attack13, boss_final_missile14] { boss_final_face(); };
	self.state (69.0f, G->boss_final_missile14);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:197
void boss_final_missile14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile14);
	// void() boss_final_missile14 = [$attack14, boss_final_missile15] { boss_final_face(); };
	self.state (70.0f, G->boss_final_missile15);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:198
void boss_final_missile15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile15);
	// void() boss_final_missile15 = [$attack15, boss_final_missile16] { boss_final_face(); };
	self.state (71.0f, G->boss_final_missile16);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:199
void boss_final_missile16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile16);
	// void() boss_final_missile16 = [$attack16, boss_final_missile17] { boss_final_face(); };
	self.state (72.0f, G->boss_final_missile17);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:200
void boss_final_missile17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile17);
	// void() boss_final_missile17 = [$attack17, boss_final_missile18] { boss_final_face(); };
	self.state (73.0f, G->boss_final_missile18);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:201
void boss_final_missile18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile18);
	// void() boss_final_missile18 = [$attack18, boss_final_missile19] { boss_final_face(); };
	self.state (74.0f, G->boss_final_missile19);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:202
void boss_final_missile19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile19);
	// void() boss_final_missile19 = [$attack19, boss_final_missile20] { boss_final_face(); };
	self.state (75.0f, G->boss_final_missile20);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:203
void boss_final_missile20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile20);
	// void() boss_final_missile20 = [$attack20, boss_final_missile21] { boss_final_face(); };
	self.state (76.0f, G->boss_final_missile21);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:204
void boss_final_missile21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile21);
	// void() boss_final_missile21 = [$attack21, boss_final_missile22] { boss_final_missile('200 -100 60'); };
	game::self ().state (77.0f, G->boss_final_missile22);
	qc::boss_final_missile (glm::vec3 (200.0f, -100.0f, 60.0f));
}

// vr_mg3_chthon.qc:205
void boss_final_missile22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile22);
	// void() boss_final_missile22 = [$attack22, boss_final_missile23] { boss_final_face(); };
	self.state (78.0f, G->boss_final_missile23);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:207
void boss_final_missile23 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile23);
	// void() boss_final_missile23 = [$attack23, boss_final_decide  ] { boss_final_face(); };
	self.state (79.0f, G->boss_final_decide);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:210
void boss_final_decide (Ent self)
{
	const FnFrame frame (fnum::boss_final_decide);
	// if(self.wait > 0 && random() < 0.3)
	if (self->wait > 0.0f && qbi::random () < 0.300000012f)
	{
		// boss_final_mg1();
		qc::boss_final_mg1 (self);
		// };
		return;
	}
	// boss_final_missile1();
	qc::boss_final_missile1 (self);
	// };
}

// vr_mg3_chthon.qc:218
void boss_final_shocka1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka1);
	// void() boss_final_shocka1  = [$shocka1,  boss_final_shocka2 ] {};
	game::self ().state (80.0f, G->boss_final_shocka2);
}

// vr_mg3_chthon.qc:219
void boss_final_shocka2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka2);
	// void() boss_final_shocka2  = [$shocka2,  boss_final_shocka3 ] { MG3_PainLightning('0 0 100'); };
	self.state (81.0f, G->boss_final_shocka3);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:220
void boss_final_shocka3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka3);
	// void() boss_final_shocka3  = [$shocka3,  boss_final_shocka4 ] {};
	game::self ().state (82.0f, G->boss_final_shocka4);
}

// vr_mg3_chthon.qc:221
void boss_final_shocka4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka4);
	// void() boss_final_shocka4  = [$shocka4,  boss_final_shocka5 ] {};
	game::self ().state (83.0f, G->boss_final_shocka5);
}

// vr_mg3_chthon.qc:222
void boss_final_shocka5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka5);
	// void() boss_final_shocka5  = [$shocka5,  boss_final_shocka6 ] { MG3_PainLightning('0 0 100'); };
	self.state (84.0f, G->boss_final_shocka6);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:223
void boss_final_shocka6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka6);
	// void() boss_final_shocka6  = [$shocka6,  boss_final_shocka7 ] {};
	game::self ().state (85.0f, G->boss_final_shocka7);
}

// vr_mg3_chthon.qc:224
void boss_final_shocka7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka7);
	// void() boss_final_shocka7  = [$shocka7,  boss_final_shocka8 ] {};
	game::self ().state (86.0f, G->boss_final_shocka8);
}

// vr_mg3_chthon.qc:225
void boss_final_shocka8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka8);
	// void() boss_final_shocka8  = [$shocka8,  boss_final_shocka9 ] { MG3_PainLightning('0 0 100'); };
	self.state (87.0f, G->boss_final_shocka9);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:226
void boss_final_shocka9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka9);
	// void() boss_final_shocka9  = [$shocka9,  boss_final_shocka10] {};
	game::self ().state (88.0f, G->boss_final_shocka10);
}

// vr_mg3_chthon.qc:227
void boss_final_shocka10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shocka10);
	// void() boss_final_shocka10 = [$shocka10, boss_final_missile1] { boss_final_upgrade(); };
	game::self ().state (89.0f, G->boss_final_missile1);
	qc::boss_final_upgrade ();
}

// vr_mg3_chthon.qc:229
void boss_final_shockb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb1);
	// void() boss_final_shockb1  = [$shockb1, boss_final_shockb2 ] {};
	game::self ().state (90.0f, G->boss_final_shockb2);
}

// vr_mg3_chthon.qc:230
void boss_final_shockb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb2);
	// void() boss_final_shockb2  = [$shockb2, boss_final_shockb3 ] { MG3_PainLightning('0 0 100'); };
	self.state (91.0f, G->boss_final_shockb3);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:231
void boss_final_shockb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb3);
	// void() boss_final_shockb3  = [$shockb3, boss_final_shockb4 ] {};
	game::self ().state (92.0f, G->boss_final_shockb4);
}

// vr_mg3_chthon.qc:232
void boss_final_shockb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb4);
	// void() boss_final_shockb4  = [$shockb4, boss_final_shockb5 ] {};
	game::self ().state (93.0f, G->boss_final_shockb5);
}

// vr_mg3_chthon.qc:233
void boss_final_shockb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb5);
	// void() boss_final_shockb5  = [$shockb5, boss_final_shockb6 ] { MG3_PainLightning('0 0 100'); };
	self.state (94.0f, G->boss_final_shockb6);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:234
void boss_final_shockb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb6);
	// void() boss_final_shockb6  = [$shockb6, boss_final_shockb7 ] {};
	game::self ().state (95.0f, G->boss_final_shockb7);
}

// vr_mg3_chthon.qc:235
void boss_final_shockb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb7);
	// void() boss_final_shockb7  = [$shockb1, boss_final_shockb8 ] {};
	game::self ().state (90.0f, G->boss_final_shockb8);
}

// vr_mg3_chthon.qc:236
void boss_final_shockb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb8);
	// void() boss_final_shockb8  = [$shockb2, boss_final_shockb9 ] { MG3_PainLightning('0 0 100'); };
	self.state (91.0f, G->boss_final_shockb9);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:237
void boss_final_shockb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb9);
	// void() boss_final_shockb9  = [$shockb3, boss_final_shockb10] {};
	game::self ().state (92.0f, G->boss_final_shockb10);
}

// vr_mg3_chthon.qc:238
void boss_final_shockb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockb10);
	// void() boss_final_shockb10 = [$shockb4, boss_final_missile1] { boss_final_upgrade(); };
	game::self ().state (93.0f, G->boss_final_missile1);
	qc::boss_final_upgrade ();
}

// vr_mg3_chthon.qc:242
float MG3_Chthon_HasArena ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_HasArena);
	// float() MG3_Chthon_HasArena = { return find(world, classname, "info_boss_teleport_first") != world; };
	return bi::find (G->world, fld::classname, qstr::info_boss_teleport_first).ofs () != G->world.ofs ();
}

// vr_mg3_chthon.qc:246
void MG3_Chthon_UseField (Str xTargets)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_UseField);
	const Ent self = game::self ();
	int oldtarget;
	// string oldtarget = self.target;
	oldtarget = self->target.id ();
	// self.target = xTargets;
	self.set (&qfields::target, xTargets);
	// activator = self.enemy;
	G->activator = self->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.target = oldtarget;
	self.set (&qfields::target, game::Str (oldtarget));
	// };
}

// vr_mg3_chthon.qc:257
void boss_final_upgrade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_upgrade);
	const Ent self = game::self ();
	float t0;
	// self.wait = self.wait + 1;
	self.set (&qfields::wait, self->wait + 1.0f);
	// self.mg3_chthon_immune = 0;
	self.set (&qfields::mg3_chthon_immune, 0.0f);
	// dprint(sprintf("Chthon: phase %g\n", self.wait));
	bi::dprint (bi::sprintf (qstr::chthon_phase_g_nl, self->wait));
	// if(self.wait == 2)
	if (self->wait == 2.0f)
	{
		// MG3_Chthon_UseField(self.wave1);
		qc::MG3_Chthon_UseField (self->wave1);
		// };
		return;
	}
	// else if(self.wait == 3)
	if (self->wait == 3.0f)
	{
		// MG3_Chthon_UseField(self.tele_target);
		qc::MG3_Chthon_UseField (self->tele_target);
		// if(MG3_Chthon_HasArena())
		t0 = qc::MG3_Chthon_HasArena () != 0.0f;
		if (!QI (t0))
		{
			return;
		}
		// self.think = SUB_Null;
		self.set (&qfields::think, G->SUB_Null);
		// self.frame = 0;
		self.set (&qfields::frame, 0.0f);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// self.mg3_chthon_immune = 1;
		self.set (&qfields::mg3_chthon_immune, 1.0f);
		// MG3_Chthon_Teleport(FALSE);
		qc::MG3_Chthon_Teleport (G->cVR_OffHand);
		// };
		return;
	}
	// else if(self.wait == 4)
	if (self->wait == 4.0f)
	{
		// MG3_Chthon_UseField(self.wave2);
		qc::MG3_Chthon_UseField (self->wave2);
		// };
		return;
	}
	// else if(self.wait == 5)
	if (self->wait == 5.0f)
	{
		// MG3_Chthon_UseField(self.wave3);
		qc::MG3_Chthon_UseField (self->wave3);
		// MG3_Chthon_Spiral();
		qc::MG3_Chthon_Spiral (self);
	}
	// };
}

// vr_mg3_chthon.qc:289
void boss_final_shockc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc1);
	// void() boss_final_shockc1  = [$shockc1,  boss_final_shockc2 ] {};
	game::self ().state (96.0f, G->boss_final_shockc2);
}

// vr_mg3_chthon.qc:290
void boss_final_shockc2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc2);
	// void() boss_final_shockc2  = [$shockc2,  boss_final_shockc3 ] { MG3_PainLightning('0 0 100'); };
	self.state (97.0f, G->boss_final_shockc3);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:291
void boss_final_shockc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc3);
	// void() boss_final_shockc3  = [$shockc3,  boss_final_shockc4 ] {};
	game::self ().state (98.0f, G->boss_final_shockc4);
}

// vr_mg3_chthon.qc:292
void boss_final_shockc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc4);
	// void() boss_final_shockc4  = [$shockc4,  boss_final_shockc5 ] {};
	game::self ().state (99.0f, G->boss_final_shockc5);
}

// vr_mg3_chthon.qc:293
void boss_final_shockc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc5);
	// void() boss_final_shockc5  = [$shockc5,  boss_final_shockc6 ] { MG3_PainLightning('0 0 100'); };
	self.state (100.0f, G->boss_final_shockc6);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:294
void boss_final_shockc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc6);
	// void() boss_final_shockc6  = [$shockc6,  boss_final_shockc7 ] {};
	game::self ().state (101.0f, G->boss_final_shockc7);
}

// vr_mg3_chthon.qc:295
void boss_final_shockc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc7);
	// void() boss_final_shockc7  = [$shockc7,  boss_final_shockc8 ] {};
	game::self ().state (102.0f, G->boss_final_shockc8);
}

// vr_mg3_chthon.qc:296
void boss_final_shockc8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc8);
	// void() boss_final_shockc8  = [$shockc8,  boss_final_shockc9 ] { MG3_PainLightning('0 0 100'); };
	self.state (103.0f, G->boss_final_shockc9);
	qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f));
}

// vr_mg3_chthon.qc:297
void boss_final_shockc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc9);
	// void() boss_final_shockc9  = [$shockc9,  boss_final_shockc10] {};
	game::self ().state (104.0f, G->boss_final_shockc10);
}

// vr_mg3_chthon.qc:298
void boss_final_shockc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_shockc10);
	// void() boss_final_shockc10 = [$shockc10, boss_final_death1  ] {};
	game::self ().state (105.0f, G->boss_final_death1);
}

// vr_mg3_chthon.qc:302
void boss_final_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death1);
	// void() boss_final_death1 = [$death1, boss_final_death2]
	self.state (48.0f, G->boss_final_death2);
	// sound(self, CHAN_VOICE, "boss1/death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_death_wav, 1.0f, G->TRUE_);
	// MG3_Chthon_CircleLater(1);
	qc::MG3_Chthon_CircleLater (self, 1.0f);
	// MG3_Chthon_CircleLater(3);
	qc::MG3_Chthon_CircleLater (self, 3.0f);
	// MG3_Chthon_CircleLater(5);
	qc::MG3_Chthon_CircleLater (self, 5.0f);
	// };
}

// vr_mg3_chthon.qc:309
void boss_final_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death2);
	// void() boss_final_death2 = [$death2, boss_final_death3] {};
	game::self ().state (49.0f, G->boss_final_death3);
}

// vr_mg3_chthon.qc:310
void boss_final_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death3);
	// void() boss_final_death3 = [$death3, boss_final_death4] {};
	game::self ().state (50.0f, G->boss_final_death4);
}

// vr_mg3_chthon.qc:311
void boss_final_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death4);
	// void() boss_final_death4 = [$death4, boss_final_death5] {};
	game::self ().state (51.0f, G->boss_final_death5);
}

// vr_mg3_chthon.qc:312
void boss_final_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death5);
	// void() boss_final_death5 = [$death5, boss_final_death6] {};
	game::self ().state (52.0f, G->boss_final_death6);
}

// vr_mg3_chthon.qc:313
void boss_final_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death6);
	// void() boss_final_death6 = [$death6, boss_final_death7] {};
	game::self ().state (53.0f, G->boss_final_death7);
}

// vr_mg3_chthon.qc:314
void boss_final_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death7);
	// void() boss_final_death7 = [$death7, boss_final_death8] {};
	game::self ().state (54.0f, G->boss_final_death8);
}

// vr_mg3_chthon.qc:315
void boss_final_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death8);
	// void() boss_final_death8 = [$death8, boss_final_death9] {};
	game::self ().state (55.0f, G->boss_final_death9);
}

// vr_mg3_chthon.qc:316
void boss_final_death9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death9);
	// void() boss_final_death9 = [$death9, boss_final_death10]
	self.state (56.0f, G->boss_final_death10);
	// sound(self, CHAN_BODY, "boss1/out1.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// };
}

// vr_mg3_chthon.qc:324
void boss_final_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_death10);
	const Ent self = game::self ();
	// void() boss_final_death10 = [$death9, boss_final_death10]
	self.state (56.0f, G->boss_final_death10);
	// self.frags = self.frags + 1; // (the death already used his targets once: monster_death_use)
	self.set (&qfields::frags, self->frags + 1.0f);
	// activator = self.enemy;
	G->activator = self->enemy;
	// while(self.frags < 5)
	for (;;)
	{
		frame.loop ();
		if (!(self->frags < 5.0f))
			break;
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
		// self.frags = self.frags + 1;
		self.set (&qfields::frags, self->frags + 1.0f);
	}
	// }
	// MG3_Chthon_Finale();
	qc::MG3_Chthon_Finale (self);
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_mg3_chthon.qc:344
Ent MG3_Chthon_Rock (glm::vec3 org, glm::vec3 dir, float speed, Str mdl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Rock);
	int m, t0;
	// entity m = launch_spike(org, dir);
	m = qc::launch_spike (org, dir).ofs ();
	// m.classname = "rock";
	Ent (m).set (&qfields::classname, qstr::rock);
	// setmodel(m, mdl);
	bi::setmodel (Ent (m), mdl);
	// setsize(m, '0 0 0', '0 0 0');
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// m.velocity = dir * speed;
	Ent (m).set (&qfields::velocity, dir * speed);
	// m.avelocity = '300 300 300';
	Ent (m).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// m.avelocity_x = m.avelocity_x * crandom();
	t0 = QI (E (m)->avelocity.x);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity, 407399, QF (t0));
	// m.avelocity_y = m.avelocity_y * crandom();
	t0 = QI (E (m)->avelocity.y);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity_y, 407404, QF (t0));
	// m.avelocity_z = m.avelocity_z * crandom();
	t0 = QI (E (m)->avelocity.z);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity_z, 407409, QF (t0));
	// m.touch = T_OrbTouch;
	Ent (m).set (&qfields::touch, G->T_OrbTouch);
	// mg3_chthon_spheres = mg3_chthon_spheres + 1;
	G->mg3_chthon_spheres = G->mg3_chthon_spheres + 1.0f;
	// return m;
	return Ent (m);
}

// vr_mg3_chthon.qc:362
void MG3_Chthon_RadiusDamage (Ent inflictor, Ent attacker, float damage, Ent ignore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_RadiusDamage);
	float points, t0, t1;
	int head;
	glm::vec3 org;
	// entity head = findradius(inflictor.origin, damage + 40);
	RadiusList victims (E (inflictor)->origin, damage + 40.0f); // (listed first: a victim's own blast links .chain anew)
	head = victims.next ();
	// while(head)
	for (;;)
	{
		frame.loop ();
		if (!head)
			break;
		// if(head != ignore && head.takedamage && head.classname != "monster_lava_man")
		t1 = E (head)->takedamage;
		t0 = (head != ignore.ofs ()) && t1;
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (head)->classname, qstr::monster_lava_man);
		}
		if (t0 && t1)
		{
			// vector org = head.origin + (head.mins + head.maxs) * 0.5;
			org = E (head)->origin + ((E (head)->mins + E (head)->maxs) * 0.5f);
			// float points = damage - max(0, 0.5 * vlen(inflictor.origin - org));
			t0 = 0.5f * qbi::vlen (E (inflictor)->origin - org);
			points = damage - qbi::max_ (0.0f, t0);
			// if(head == attacker)
			if (head == attacker.ofs ())
			{
				// points = points * 0.5;
				points = points * 0.5f;
			}
			// if(points > 0 && CanDamage(head, inflictor))
			t0 = points > 0.0f;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::CanDamage (game::self (), Ent (head), inflictor);
			}
			if (t0 && F (OFS_RETURN))
			{
				// T_Damage(head, inflictor, attacker, points);
				qc::T_Damage (Ent (head), inflictor, attacker, points);
			}
			// head = head.chain;
		}
		head = victims.next ();
	}
	// }
	// };
}

// vr_mg3_chthon.qc:382
void boss_final_missile_line_b (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile_line_b);
	float count, offset, spread, i, t2;
	int m;
	glm::vec3 org, vec, nv, v0;
	// float count = 11;
	count = 11.0f;
	// if(skill == 0)
	switch (qcpp_case (G->skill))
	{
		case 0:
			// count = 4;
			count = 4.0f;
			// else if(skill == 1)
			break;
		case 1:
			// count = 8;
			count = 8.0f;
			// else if(skill == 3)
			break;
		case 3:
			// count = 15;
			count = 15.0f;
			break;
	}
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = E (G->self)->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t2 = qc::VR_AI_ShotReady (game::self (), org);
	if (!QI (t2))
	{
		return;
	}
	// vector vec = VR_AI_Origin(self.enemy) - org;
	vec = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) - org;
	// vec_z = 0; // (along the ground)
	vec.z = 0.0f;
	// vec = normalize(vec);
	vec = qbi::normalize (vec);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, org);
	qc::WriteVec3 (to::everyoneLossy (), org);
	// if(p_y < 0) // (his left hand: the fan sweeps left)
	if (p.y < 0.0f)
	{
		// offset = (1 / count) * 4;
		offset = (1.0f / count) * 4.0f;
		// spread = (1 / count) * -2;
		spread = (1.0f / count) * -2.0f;
		// else
		// offset = (1 / count) * -4;
	}
	else
	{
		offset = (1.0f / count) * -4.0f;
		// spread = (1 / count) * 2;
		spread = (1.0f / count) * 2.0f;
		// float i = 0;
	}
	i = 0.0f;
	// while(i < count)
	for (;;)
	{
		frame.loop ();
		if (!(i < count))
			break;
		// MG3_Chthon_RadiusDamage(self, self, 10 * random() + 10, self);
		t2 = 10.0f * qbi::random ();
		qc::MG3_Chthon_RadiusDamage (G->self, G->self, t2 + 10.0f, G->self);
		// vector nv = normalize(vec + (v_right * offset) + (v_right * spread * i));
		nv = qbi::normalize ((vec + (G->v_right * offset)) + ((G->v_right * spread) * i));
		// nv_z = 0;
		nv.z = 0.0f;
		// nv = normalize(nv);
		nv = qbi::normalize (nv);
		// entity m = MG3_Chthon_Rock(org + nv * 8, nv, 300 + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		v0 = org + (nv * 8.0f);
		t2 = qc::crandom () * 100.0f;
		m = qc::MG3_Chthon_Rock (v0, nv, 300.0f + t2, qstr::owned_mg3_progs_rogue_sphere_mdl).ofs ();
		// if(random() > 0.5)
		t2 = qbi::random () > 0.5f;
		if (QI (t2))
		{
			// m.velocity_z = (random() + 1) * 8;
			t2 = qbi::random () + 1.0f;
			QSETF (m, fld::velocity_z, 407553, t2 * 8.0f);
		}
		// if(i % 2 == 0)
		t2 = qc::mod (i, 2.0f) == 0.0f;
		if (QI (t2))
		{
			// m.frags = 1; // (upstream also lit these with KEX's candle light, which Quake VR doesn't draw)
			Ent (m).set (&qfields::frags, 1.0f);
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// };
}

// vr_mg3_chthon.qc:435
void boss_final_missile_blast (glm::vec3 p, float spread, float fx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile_blast);
	const Ent self = game::self ();
	float baseSpeed, orbs, t, t3;
	glm::vec3 spreadVec, target, org, vel, vec, nv, v0;
	// float baseSpeed = 400;
	baseSpeed = 400.0f;
	// if(skill > 2)
	if (G->skill > 2.0f)
	{
		// baseSpeed = 500;
		baseSpeed = 500.0f;
		// else if(skill > 0)
	}
	else if (G->skill > 0.0f)
	{
		// baseSpeed = 450;
		baseSpeed = 450.0f;
	}
	// vector spreadVec = '0.15 0.15 0' + '0.2 0.2 0' * fabs(spread);
	v0 = glm::vec3 (0.200000003f, 0.200000003f, 0.0f) * qbi::fabs (spread);
	spreadVec = glm::vec3 (0.150000006f, 0.150000006f, 0.0f) + v0;
	// float orbs = floor(random() * 6 + 0.5);
	t3 = qbi::random () * 6.0f;
	orbs = qbi::floor (t3 + 0.5f);
	// vector target = VR_AI_Origin(self.enemy);
	target = qc::VR_AI_Origin (self, self->enemy);
	// makevectors(vectoangles(target - self.origin));
	bi::makevectors (bi::vectoangles (target - self->origin));
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = self->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t3 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t3))
	{
		return;
	}
	// float t = vlen(target - org) / baseSpeed;
	t = qbi::vlen (target - org) / baseSpeed;
	// vector vel = VR_AI_Vector(self.enemy.velocity);
	vel = qc::VR_AI_Vector (self, E (self->enemy)->velocity);
	// vel_z = 0;
	vel.z = 0.0f;
	// vector vec = normalize(target + t / 4 * vel - org);
	vec = qbi::normalize ((target + ((t / 4.0f) * vel)) - org);
	// if(fx)
	if (fx != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, org);
		qc::WriteVec3 (to::everyoneLossy (), org);
	}
	// while(orbs > 0)
	for (;;)
	{
		frame.loop ();
		if (!(orbs > 0.0f))
			break;
		// vector nv = normalize(vec + crandom() * spreadVec_x * v_right + crandom() * spreadVec_y * v_up);
		t3 = qc::crandom () * spreadVec.x;
		v0 = vec + (t3 * G->v_right);
		t3 = qc::crandom () * spreadVec.y;
		nv = qbi::normalize (v0 + (t3 * G->v_up));
		// MG3_Chthon_Rock(org + nv * 8, nv, baseSpeed + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		v0 = org + (nv * 8.0f);
		t3 = qc::crandom () * 100.0f;
		qc::MG3_Chthon_Rock (v0, nv, baseSpeed + t3, qstr::owned_mg3_progs_rogue_sphere_mdl);
		// orbs = orbs - 1;
		orbs = orbs - 1.0f;
	}
	// }
	// };
}

// vr_mg3_chthon.qc:471
void boss_final_missile (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile);
	float t0;
	int m;
	glm::vec3 org, vec, v0;
	// if(self.spawnflags & MG3_CHTHON_KILLABLE)
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// boss_final_missile_line_b(p);
		qc::boss_final_missile_line_b (p);
		// return;
		return;
	}
	// makevectors(vectoangles(VR_AI_Origin(self.enemy) - self.origin));
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
	bi::makevectors (bi::vectoangles (QV (OFS_RETURN) - E (G->self)->origin));
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = E (G->self)->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady (game::self (), org);
	if (!QI (t0))
	{
		return;
	}
	// vector vec = normalize(VR_AI_Origin(self.enemy) - org); // (upstream: no lead on any skill)
	vec = qbi::normalize (qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) - org);
	// entity m = launch_spike(org, vec);
	m = qc::launch_spike (org, vec).ofs ();
	// setmodel(m, "progs/lavaball.mdl");
	bi::setmodel (Ent (m), qstr::progs_lavaball_mdl);
	// m.avelocity = '200 100 300';
	Ent (m).set (&qfields::avelocity, glm::vec3 (200.0f, 100.0f, 300.0f));
	// setsize(m, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (m), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// m.velocity = vec * 300;
	Ent (m).set (&qfields::velocity, vec * 300.0f);
	// m.touch = T_MissileTouch; // (a rocket's blast)
	Ent (m).set (&qfields::touch, G->T_MissileTouch);
	// mg3_chthon_lavaballs = mg3_chthon_lavaballs + 1;
	G->mg3_chthon_lavaballs = G->mg3_chthon_lavaballs + 1.0f;
	// sound(self, CHAN_WEAPON, "boss1/throw.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::boss1_throw_wav, 1.0f, G->TRUE_);
	// if(self.enemy.health <= 0)
	if (E (E (G->self)->enemy)->health <= 0.0f)
	{
		// boss_final_idle1();
		qc::boss_final_idle1 ();
	}
	// };
}

// vr_mg3_chthon.qc:499
void MG3_Chthon_SpiralStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_SpiralStep);
	const Ent self = game::self ();
	float arm;
	int t1 = I (86383); // (read before written on a path: the VM's slot)
	int m, t0;
	// if(!self.owner || self.owner.health <= 0 || self.owner.classname != "monster_boss")
	t0 = QI (QCPP_ENOT (self->owner));
	if (!t0)
	{
		t1 = QI (E (self->owner)->health <= 0.0f);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (self->owner)->classname, qstr::monster_boss));
	}
	if (QF (t0) || QF (t1))
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// self.angles = self.angles + '0 5 0';
	self.set (&qfields::angles, self->angles + glm::vec3 (0.0f, 5.0f, 0.0f));
	// self.count = self.count - 1;
	t1 = QCPP_ADDRESS (G->self, fld::count, 407740);
	QCPP_STOREP (t1, QI (self->count - 1.0f));
	// if(skill < 2 && (self.count % 10) < 5)
	t0 = QI (G->skill < 2.0f);
	if (t0)
	{
		t1 = QI (qc::mod (self->count, 10.0f) < 5.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// return;
		return;
	}
	// float arm = 3;
	arm = 3.0f;
	// while(arm >= 0)
	for (;;)
	{
		frame.loop ();
		if (!(arm >= 0.0f))
			break;
		// makevectors(self.angles + '0 1 0' * 90 * arm);
		bi::makevectors (self->angles + (glm::vec3 (0.0f, 90.0f, 0.0f) * arm));
		// entity m = MG3_Chthon_Rock(self.origin + v_forward * 100, v_forward, 100, "owned/mg3/progs/rogue/plasma.mdl");
		m = qc::MG3_Chthon_Rock (self->origin + (G->v_forward * 100.0f), G->v_forward, 100.0f, qstr::owned_mg3_progs_rogue_plasma_mdl)
		        .ofs ();
		// m.owner = self.owner;
		Ent (m).set (&qfields::owner, self->owner);
		// m.nextthink = time + 30;
		Ent (m).set (&qfields::nextthink, G->time + 30.0f);
		// arm = arm - 1;
		arm = arm - 1.0f;
	}
	// }
	// };
}

// vr_mg3_chthon.qc:521
void MG3_Chthon_Spiral (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Spiral);
	float ternary;
	int s;
	glm::vec3 vec;
	// entity s = spawn();
	s = bi::spawn ().ofs ();
	// s.classname = "chthon_spiral";
	Ent (s).set (&qfields::classname, qstr::chthon_spiral);
	// setorigin(s, self.origin + '0 0 60');
	bi::setorigin (Ent (s), self->origin + glm::vec3 (0.0f, 0.0f, 60.0f));
	// vector vec = self.enemy.origin - self.origin;
	vec = E (self->enemy)->origin - self->origin;
	// vec_z = 0;
	vec.z = 0.0f;
	// s.angles = vectoangles(normalize(vec));
	Ent (s).set (&qfields::angles, bi::vectoangles (qbi::normalize (vec)));
	// s.owner = self;
	Ent (s).set (&qfields::owner, self);
	// s.delay = (skill <= 2) ? 0.2 : 0.15;
	if (G->skill <= 2.0f)
	{
		ternary = 0.200000003f;
	}
	else
	{
		ternary = 0.150000006f;
	}
	Ent (s).set (&qfields::delay, ternary);
	// s.count = 50;
	Ent (s).set (&qfields::count, 50.0f);
	// s.think = MG3_Chthon_SpiralStep;
	Ent (s).set (&qfields::think, G->MG3_Chthon_SpiralStep);
	// s.nextthink = time + s.delay;
	Ent (s).set (&qfields::nextthink, G->time + E (s)->delay);
	// mg3_chthon_spirals = mg3_chthon_spirals + 1;
	G->mg3_chthon_spirals = G->mg3_chthon_spirals + 1.0f;
	// };
}

// vr_mg3_chthon.qc:539
void MG3_Chthon_Circle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Circle);
	const Ent self = game::self ();
	float steps, t0;
	int m;
	glm::vec3 tang;
	// vector tang = '0 0 0';
	tang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float steps = 72;
	steps = 72.0f;
	// while(steps > 0)
	for (;;)
	{
		frame.loop ();
		if (!(steps > 0.0f))
			break;
		// makevectors(tang);
		bi::makevectors (tang);
		// entity m = MG3_Chthon_Rock(self.origin, v_forward, 250 + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		t0 = qc::crandom () * 100.0f;
		m = qc::MG3_Chthon_Rock (self->origin, G->v_forward, 250.0f + t0, qstr::owned_mg3_progs_rogue_sphere_mdl).ofs ();
		// m.nextthink = time + 20;
		Ent (m).set (&qfields::nextthink, G->time + 20.0f);
		// if(steps % 4 == 0)
		t0 = qc::mod (steps, 4.0f) == 0.0f;
		if (QI (t0))
		{
			// m.effects = m.effects | EF_DIMLIGHT;
			Ent (m).set (&qfields::effects, (float)((int)E (m)->effects | (int)G->FL_CLIENT_));
		}
		// tang = tang + '0 5 0';
		tang = tang + glm::vec3 (0.0f, 5.0f, 0.0f);
		// steps = steps - 1;
		steps = steps - 1.0f;
	}
	// }
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// self.nextthink = time + 21;
	self.set (&qfields::nextthink, G->time + 21.0f);
	// };
}

// vr_mg3_chthon.qc:556
void MG3_Chthon_CircleLater (Ent self, float wait)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_CircleLater);
	int t;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "chthon_circle";
	Ent (t).set (&qfields::classname, qstr::chthon_circle);
	// t.origin = self.origin + '0 0 60';
	Ent (t).set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 60.0f));
	// t.think = MG3_Chthon_Circle;
	Ent (t).set (&qfields::think, G->MG3_Chthon_Circle);
	// t.nextthink = time + wait;
	Ent (t).set (&qfields::nextthink, G->time + wait);
	// };
}

// vr_mg3_chthon.qc:569
void MG3_Chthon_Body (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Body);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/boss.mdl");
	bi::setmodel (self, qstr::progs_boss_mdl);
	// setsize(self, '-128 -128 -24', '128 128 256');
	bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
	// };
}

// vr_mg3_chthon.qc:578
void boss_final_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_awake);
	// MG3_Chthon_Body();
	qc::MG3_Chthon_Body (self);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.attack_finished = time + 3;
	self.set (&qfields::attack_finished, G->time + 3.0f);
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.th_die = boss_final_death1;
	self.set (&qfields::th_die, G->boss_final_death1);
	// self.health = 12000;
	self.set (&qfields::health, 12000.0f);
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// self.use = monster_use; // (not woken twice)
	self.set (&qfields::use, G->monster_use);
	// self.th_pain = boss_final_pain;
	self.set (&qfields::th_pain, G->boss_final_pain);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// boss_final_rise1();
	qc::boss_final_rise1 (self);
	// };
}

// vr_mg3_chthon.qc:600
void boss_final_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_pain);
	float t1 = F (86383); // (read before written on a path: the VM's slot)
	float fit, t0;
	// if(self.attack_finished > time || self.pain_finished > time || self.mg3_chthon_immune)
	t0 = self->attack_finished > G->time || self->pain_finished > G->time;
	t1 = self->mg3_chthon_immune;
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float fit = 0; // 1 shock a, 2 shock b
	fit = 0.0f;
	// if(self.frags == 0)
	if (self->frags == 0.0f)
	{
		// fit = 1; self.frags = 1;
		fit = 1.0f;
		self.set (&qfields::frags, 1.0f);
	}
	// if(self.frags == 1 && self.health < self.max_health * 0.83)
	if (self->frags == 1.0f && self->health < (self->max_health * 0.829999983f))
	{
		// fit = 1; self.frags = 2;
		fit = 1.0f;
		self.set (&qfields::frags, 2.0f);
	}
	// if(self.frags == 2 && self.health < self.max_health * 0.66)
	if (self->frags == 2.0f && self->health < (self->max_health * 0.660000026f))
	{
		// fit = 1; self.frags = 3;
		fit = 1.0f;
		self.set (&qfields::frags, 3.0f);
	}
	// if(self.frags == 3 && self.health < self.max_health * 0.5)
	if (self->frags == 3.0f && self->health < (self->max_health * 0.5f))
	{
		// fit = 2; self.frags = 4;
		fit = 2.0f;
		self.set (&qfields::frags, 4.0f);
	}
	// if(self.frags == 4 && self.health < self.max_health * 0.33)
	if (self->frags == 4.0f && self->health < (self->max_health * 0.330000013f))
	{
		// fit = 1; self.frags = 5;
		fit = 1.0f;
		self.set (&qfields::frags, 5.0f);
	}
	// if(self.frags == 5 && self.health < self.max_health * 0.16)
	if (self->frags == 5.0f && self->health < (self->max_health * 0.159999996f))
	{
		// fit = 2; self.frags = 6;
		fit = 2.0f;
		self.set (&qfields::frags, 6.0f);
	}
	// if(!fit)
	if (!QI (fit))
	{
		// return;
		return;
	}
	// self.mg3_chthon_immune = 1;
	self.set (&qfields::mg3_chthon_immune, 1.0f);
	// sound(self, CHAN_WEAPON, "boss1/pain.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::boss1_pain_wav, 1.0f, G->TRUE_);
	// self.pain_finished = time + 3;
	self.set (&qfields::pain_finished, G->time + 3.0f);
	// if(fit == 2)
	if (fit == 2.0f)
	{
		// boss_final_shockb1();
		qc::boss_final_shockb1 ();
		// };
		return;
	}
	// boss_final_shocka1();
	qc::boss_final_shocka1 ();
	// };
}

// vr_mg3_chthon.qc:644
float MG3_ChthonDamage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ChthonDamage);
	float t5 = F (86387); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(targ.spawnflags & MG3_CHTHON_KILLABLE))
	if (!QI ((float)((int)E (targ)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// return damage;
		return damage;
	}
	// if(targ.mg3_chthon_immune)
	if (E (targ)->mg3_chthon_immune != 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// if(attacker.classname == "monster_lava_man")
	if (QCPP_SEQ (E (attacker)->classname, qstr::monster_lava_man))
	{
		// return 0;
		return 0.0f;
	}
	// if(inflictor.classname == "hiplaser")
	if (QCPP_SEQ (E (inflictor)->classname, qstr::hiplaser))
	{
		// return damage;
		return damage;
	}
	// if(attacker.classname == "player" && hit_kind == QVR_HITKIND_SHOT && hit_hand >= 0 &&
	t0 = QCPP_SEQ (E (attacker)->classname, qstr::player) && (G->hit_kind == G->AID_LAVA_NAILS_);
	t0 = t0 && (G->hit_hand >= 0.0f);
	if (QI (t0))
	{
		// VRGetEntWeapon(attacker, hit_hand) == WID_LIGHTNING)
		t5 = ((E (attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) +
		      (E (attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand))) == 11.0f;
	}
	if (t0 && t5)
	{
		// return damage;
		return damage;
	}
	// return damage * 0.8;
	return damage * 0.800000012f;
}

// vr_mg3_chthon.qc:665
void VR_ComfortFade (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ComfortFade);
	// if(!p.ishuman)
	if (!QI (E (p)->ishuman))
	{
		// return;
		return;
	}
	// stuffcmd(p, "vr_comfort_fade\n");
	qc::stuffcmd (p, qstr::vr_comfort_fade_nl);
	// mg3_chthon_fades = mg3_chthon_fades + 1;
	G->mg3_chthon_fades = G->mg3_chthon_fades + 1.0f;
	// };
}

// vr_mg3_chthon.qc:677
void MG3_Chthon_Teleport (float variant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Teleport);
	float t0;
	int pointClass, e, pt, p;
	glm::vec3 from;
	// string pointClass = "info_boss_teleport_first";
	pointClass = qstr::info_boss_teleport_first.id ();
	// if(variant)
	t0 = variant != 0.0f;
	if (QI (t0))
	{
		// pointClass = "info_boss_teleport_second";
		pointClass = qstr::info_boss_teleport_second.id ();
		// e = find(world, classname, "monster_boss"); // (the map's Chthon of Dawn of the Machine first, then any)
		e = bi::find (G->world, fld::classname, qstr::monster_boss).ofs ();
		// while(e && !e.mg3_chthon)
		for (;;)
		{
			frame.loop ();
			if (e)
			{
				t0 = !E (e)->mg3_chthon;
			}
			t0 = QF (e) && t0;
			if (!QI (t0))
				break;
			// e = find(e, classname, "monster_boss");
			e = bi::find (Ent (e), fld::classname, qstr::monster_boss).ofs ();
		}
		// if(!e)
		if (!e)
		{
			// e = find(world, classname, "monster_boss");
			e = bi::find (G->world, fld::classname, qstr::monster_boss).ofs ();
		}
		// pt = find(world, classname, "info_boss_teleport_boss");
		pt = bi::find (G->world, fld::classname, qstr::info_boss_teleport_boss).ofs ();
		// if(pt && e)
		t0 = QF (pt) && QF (e);
		if (QI (t0))
		{
			// setorigin(e, pt.origin);
			bi::setorigin (Ent (e), E (pt)->origin);
			// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
			qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
			// WriteVec3(MSG_BROADCAST, e.origin);
			qc::WriteVec3 (to::everyoneLossy (), E (e)->origin);
			// e.think = boss_final_rise1;
			Ent (e).set (&qfields::think, G->boss_final_rise1);
			// e.nextthink = time + 0.1;
			t0 = G->time + 0.100000001f;
			Ent (e).set (&qfields::nextthink, t0);
		}
		// pt = find(world, classname, pointClass);
	}
	pt = bi::find (G->world, fld::classname, Str (pointClass)).ofs ();
	// while(pt)
	for (;;)
	{
		frame.loop ();
		if (!pt)
			break;
		// pt.wait = 0; // (free)
		t0 = QF (QCPP_ADDRESS (pt, fld::wait, 408104));
		QCPP_STOREP (QI (t0), I (616));
		// pt = find(pt, classname, pointClass);
		pt = bi::find (Ent (pt), fld::classname, Str (pointClass)).ofs ();
	}
	// }
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// pt = find(world, classname, pointClass);
		pt = bi::find (G->world, fld::classname, Str (pointClass)).ofs ();
		// while(pt && pt.wait != 0)
		for (;;)
		{
			frame.loop ();
			if (pt)
			{
				t0 = E (pt)->wait != 0.0f;
			}
			t0 = QF (pt) && t0;
			if (!QI (t0))
				break;
			// pt = find(pt, classname, pointClass);
			pt = bi::find (Ent (pt), fld::classname, Str (pointClass)).ofs ();
		}
		// if(!pt)
		if (!pt)
		{
			// dprint("Chthon: no free teleport point for a player\n");
			bi::dprint (qstr::chthon_no_free_teleport_point_for);
			// return;
			return;
		}
		// pt.wait = 1;
		Ent (pt).set (&qfields::wait, 1.0f);
		// vector from = p.origin;
		from = E (p)->origin;
		// setorigin(p, pt.origin);
		bi::setorigin (Ent (p), E (pt)->origin);
		// p.angles = pt.mangle;
		Ent (p).set (&qfields::angles, E (pt)->mangle);
		// p.flags = p.flags - (p.flags & FL_ONGROUND);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->FL_ONGROUND_);
		Ent (p).set (&qfields::flags, t0);
		// p.fixangle = TRUE;
		Ent (p).set (&qfields::fixangle, G->TRUE_);
		// p.velocity = '0 0 300';
		t0 = QF (QCPP_ADDRESS (p, fld::velocity, 408155));
		QCPP_STOREPV3 (QI (t0), glm::vec3 (0.0f, 0.0f, 300.0f));
		// VR_Carry_Teleported(p, from);
		qc::VR_Carry_Teleported (Ent (p), from);
		// VR_ComfortFade(p);
		qc::VR_ComfortFade (Ent (p));
		// makevectors(pt.mangle);
		bi::makevectors (E (pt)->mangle);
		// spawn_tfog(pt.origin + v_forward * 32);
		qc::spawn_tfog (E (pt)->origin + (G->v_forward * 32.0f));
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

/*QUAKED info_boss_teleport_first (1 0 0) (-16 -16 -24) (16 16 32)
Where Dawn of the Machine's Chthon sends the players at his third phase (one point each).
*/
// vr_mg3_chthon.qc:737
void info_boss_teleport_first (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_first);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// self.origin = self.origin + '0 0 27';
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 27.0f));
	// };
}

/*QUAKED info_boss_teleport_second (1 0 0) (-16 -16 -24) (16 16 32)
Where trigger_boss_teleport (spawnflag 1) sends the players (one point each).
*/
// vr_mg3_chthon.qc:748
void info_boss_teleport_second (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_second);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// self.origin = self.origin + '0 0 27';
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 27.0f));
	// };
}

/*QUAKED info_boss_teleport_boss (1 0 0) (-16 -16 -24) (16 16 32)
Where trigger_boss_teleport (spawnflag 1) sends Dawn of the Machine's Chthon; he rises there.
*/
// vr_mg3_chthon.qc:759
void info_boss_teleport_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_boss);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// };
}

// vr_mg3_chthon.qc:766
void trigger_boss_teleport_use (Ent self)
{
	const FnFrame frame (fnum::trigger_boss_teleport_use);
	// MG3_Chthon_Teleport(self.spawnflags & 1);
	qc::MG3_Chthon_Teleport ((float)((int)self->spawnflags & (int)1.0f));
	// };
}

/*QUAKED trigger_boss_teleport (.5 .5 .5) (-8 -8 -8) (8 8 8) BOSS
When used: the players to the info_boss_teleport_first points; with BOSS, to the info_boss_teleport_second points and
Chthon to info_boss_teleport_boss, rising (Dawn of the Machine).
*/
// vr_mg3_chthon.qc:775
void trigger_boss_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_boss_teleport);
	// self.use = trigger_boss_teleport_use;
	self.set (&qfields::use, G->trigger_boss_teleport_use);
	// };
}

// vr_mg3_chthon.qc:785
void MG3_Chthon_Gib (glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Gib);
	float r;
	int g_, t0, t1;
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.origin = org;
	Ent (g_).set (&qfields::origin, org);
	// float r = random();
	r = qbi::random ();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// setmodel(g, "progs/gib1.mdl");
		bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
		// else if(r < 0.6)
	}
	else if (r < 0.600000024f)
	{
		// setmodel(g, "progs/gib2.mdl");
		bi::setmodel (Ent (g_), qstr::progs_gib2_mdl);
		// else
		// setmodel(g, "progs/gib3.mdl");
	}
	else
	{
		bi::setmodel (Ent (g_), qstr::progs_gib3_mdl);
		// setsize(g, '0 0 0', '0 0 0');
	}
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.velocity = VR_Gore_Fling(dir * (800 + crandom() * 200));
	t0 = QI (qc::crandom () * 200.0f);
	Ent (g_).set (&qfields::velocity, qc::VR_Gore_Fling (dir * (800.0f + QF (t0))));
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_NOT;
	Ent (g_).set (&qfields::solid, 0.0f);
	// g.avelocity_x = random() * 600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity, 408252, QF (t0));
	// g.avelocity_y = random() * 600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity_y, 408256, QF (t0));
	// g.avelocity_z = random() * 600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity_z, 408260, QF (t0));
	// g.think = SUB_Remove;
	Ent (g_).set (&qfields::think, G->SUB_Remove);
	// g.ltime = time;
	Ent (g_).set (&qfields::ltime, G->time);
	// g.nextthink = time + 10 + random() * 10;
	t0 = QI (G->time + 10.0f);
	t1 = QI (qbi::random () * 10.0f);
	t0 = QI (QF (t0) + QF (t1));
	Ent (g_).set (&qfields::nextthink, QF (t0));
	// g.frame = 0;
	Ent (g_).set (&qfields::frame, 0.0f);
	// g.flags = 0;
	Ent (g_).set (&qfields::flags, 0.0f);
	// VR_MakeGibGrabbable(g);
	qc::VR_MakeGibGrabbable (Ent (g_));
	// VR_Gib_MakeDestroyable(g, 1);
	qc::VR_Gib_MakeDestroyable (Ent (g_), 1.0f);
	// VR_Gore_WatchFling(g);
	qc::VR_Gore_WatchFling (Ent (g_));
	// particle2(org, g.velocity, QVR_PARTICLE_PRESET_BLOOD, 40);
	bi::particle2 (org, E (g_)->velocity, G->TRUE_, 40.0f);
	// mg3_chthon_gibs = mg3_chthon_gibs + 1;
	G->mg3_chthon_gibs = G->mg3_chthon_gibs + 1.0f;
	// };
}

// vr_mg3_chthon.qc:817
void MG3_Chthon_End (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_End);
	// mg3_chthon_endings = mg3_chthon_endings + 1;
	G->mg3_chthon_endings = G->mg3_chthon_endings + 1.0f;
	// MG3_BossEnding();
	qc::MG3_BossEnding ();
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg3_chthon.qc:827
void MG3_Chthon_Finale (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Finale);
	float i, z, rad, a;
	int t;
	glm::vec3 dir;
	// sound(self, CHAN_VOICE, "boss2/pop2.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss2_pop2_wav, 1.0f, G->TRUE_);
	// float i = 1;
	i = 1.0f;
	// while(i < 51)
	for (;;)
	{
		frame.loop ();
		if (!(i < 51.0f))
			break;
		// if(i != 19)
		if (i != 19.0f)
		{
			// float z = 1.01 - 0.02 * i;
			z = 1.00999999f - (0.0199999996f * i);
			// float rad = sqrt(1 - z * z);
			rad = qbi::sqrt (1.0f - (z * z));
			// float a = (i - 1) * -137.508;
			a = (i - 1.0f) * -137.507996f;
			// vector dir = '0 0 0';
			dir = glm::vec3 (0.0f, 0.0f, 0.0f);
			// dir_x = rad * cos(a * (3.14159265 / 180));
			dir.x = rad * qbi::cos (a * 0.0174532924f);
			// dir_y = rad * sin(a * (3.14159265 / 180));
			dir.y = rad * qbi::sin (a * 0.0174532924f);
			// dir_z = z;
			dir.z = z;
			// MG3_Chthon_Gib(self.origin + dir * 64 + '0 0 48', dir);
			qc::MG3_Chthon_Gib ((self->origin + (dir * 64.0f)) + glm::vec3 (0.0f, 0.0f, 48.0f), dir);
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// if(self.mg3_chthon == 1 && MG3_Campaign())
	if (self->mg3_chthon == 1.0f && qc::MG3_Campaign ())
	{
		// entity t = spawn();
		t = bi::spawn ().ofs ();
		// t.classname = "chthon_ending";
		Ent (t).set (&qfields::classname, qstr::chthon_ending);
		// t.think = MG3_Chthon_End;
		Ent (t).set (&qfields::think, G->MG3_Chthon_End);
		// t.nextthink = time + 8;
		Ent (t).set (&qfields::nextthink, G->time + 8.0f);
	}
	// };
}

// vr_mg3_chthon.qc:857
void MG3_Chthon_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Precache);
	// precache_model("progs/boss.mdl");
	bi::precache_model (qstr::progs_boss_mdl);
	// precache_model("progs/lavaball.mdl");
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_model("owned/mg3/progs/rogue/sphere.mdl");
	bi::precache_model (qstr::owned_mg3_progs_rogue_sphere_mdl);
	// precache_model("owned/mg3/progs/rogue/plasma.mdl");
	bi::precache_model (qstr::owned_mg3_progs_rogue_plasma_mdl);
	// precache_model("progs/gib1.mdl");
	bi::precache_model (qstr::progs_gib1_mdl);
	// precache_model("progs/gib2.mdl");
	bi::precache_model (qstr::progs_gib2_mdl);
	// precache_model("progs/gib3.mdl");
	bi::precache_model (qstr::progs_gib3_mdl);
	// precache_sound("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound("boss1/out1.wav");
	bi::precache_sound (qstr::boss1_out1_wav);
	// precache_sound("boss1/sight1.wav");
	bi::precache_sound (qstr::boss1_sight1_wav);
	// precache_sound("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// precache_sound("boss1/throw.wav");
	bi::precache_sound (qstr::boss1_throw_wav);
	// precache_sound("boss1/pain.wav");
	bi::precache_sound (qstr::boss1_pain_wav);
	// precache_sound("boss1/death.wav");
	bi::precache_sound (qstr::boss1_death_wav);
	// precache_sound("boss2/pop2.wav");
	bi::precache_sound (qstr::boss2_pop2_wav);
	// };
}

/*QUAKED monster_boss_final (1 0 0) (-128 -128 -24) (128 128 256) X KILLABLE
Dawn of the Machine's Chthon (needs the owned Dawn of the Machine data, else nothing spawns): waits under the lava until
used, then rises at whoever used him; 12000 health, six fits as he is hurt. 'wave1', 'wave2', 'wave3': fired at his
phases 2, 4 and 5; 'tele_target' at phase 3, when he and the players move to the info_boss_teleport points (if the map
has them). KILLABLE: fans of spheres, 0.8 damage but from lightning and lasers, none during his fits.
*/
// vr_mg3_chthon.qc:882
void monster_boss_final (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_boss_final);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_Chthon_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_Chthon_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		return;
	}
	// MG3_Chthon_Precache();
	qc::MG3_Chthon_Precache ();
	// self.classname = "monster_boss";
	self.set (&qfields::classname, qstr::monster_boss);
	// self.mg3_chthon = 1;
	self.set (&qfields::mg3_chthon, 1.0f);
	// self.mg3_chthon_immune = 1;
	self.set (&qfields::mg3_chthon_immune, 1.0f);
	// self.flags = FL_MONSTER;
	self.set (&qfields::flags, G->FL_MONSTER_);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.th_run = boss_final_missile1; // (HuntTarget's, upstream)
	self.set (&qfields::th_run, G->boss_final_missile1);
	// self.frags = 0;
	self.set (&qfields::frags, 0.0f);
	// self.use = boss_final_awake;
	self.set (&qfields::use, G->boss_final_awake);
	// };
}

// vr_mg3_chthon.qc:904
void MG3_Chthon_SpawnerWake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_SpawnerWake);
	// activator = self.enemy;
	G->activator = self->enemy;
	// if(!activator)
	if (!G->activator)
	{
		// activator = VR_Player();
		G->activator = bi::find (G->world, fld::classname, qstr::player);
	}
	// boss_final_awake();
	qc::boss_final_awake (self);
	// };
}

// vr_mg3_chthon.qc:911
void MG3_Chthon_FromSpawner (Ent self, Ent user)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_FromSpawner);
	// self.classname = "monster_boss_final";
	self.set (&qfields::classname, qstr::monster_boss_final);
	// monster_boss_final();
	qc::monster_boss_final (self);
	// if(self.classname != "monster_boss")
	if (QI (QCPP_SNE (self->classname, qstr::monster_boss)))
	{
		// return; // (removed: no data)
		return;
	}
	// self.mg3_chthon = 2;
	self.set (&qfields::mg3_chthon, 2.0f);
	// self.spawnflags = MG3_CHTHON_KILLABLE;
	self.set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
	// self.enemy = user;
	self.set (&qfields::enemy, user);
	// self.think = MG3_Chthon_SpawnerWake;
	self.set (&qfields::think, G->MG3_Chthon_SpawnerWake);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Chthon_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_Chthon_Available ();
}
void boss_final_face ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_face (game::self ());
	QCPP_DONEG ();
}
void boss_final_rise1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise1 (game::self ());
	QCPP_DONEG ();
}
void boss_final_rise2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise2 (game::self ());
	QCPP_DONEG ();
}
void boss_final_rise3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise3 ();
	QCPP_DONEG ();
}
void boss_final_rise4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise4 ();
	QCPP_DONEG ();
}
void boss_final_rise5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise5 ();
	QCPP_DONEG ();
}
void boss_final_rise6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise6 ();
	QCPP_DONEG ();
}
void boss_final_rise7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise7 ();
	QCPP_DONEG ();
}
void boss_final_rise8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise8 ();
	QCPP_DONEG ();
}
void boss_final_rise9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise9 ();
	QCPP_DONEG ();
}
void boss_final_rise10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise10 ();
	QCPP_DONEG ();
}
void boss_final_rise11 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise11 ();
	QCPP_DONEG ();
}
void boss_final_rise12 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise12 ();
	QCPP_DONEG ();
}
void boss_final_rise13 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise13 ();
	QCPP_DONEG ();
}
void boss_final_rise14 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise14 ();
	QCPP_DONEG ();
}
void boss_final_rise15 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise15 ();
	QCPP_DONEG ();
}
void boss_final_rise16 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise16 ();
	QCPP_DONEG ();
}
void boss_final_rise17 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_rise17 ();
	QCPP_DONEG ();
}
void boss_final_idle1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle1 ();
	QCPP_DONEG ();
}
void boss_final_idle2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle2 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle3 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle4 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle5 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle6 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle7 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle8 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle9 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle10 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle11 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle11 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle12 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle12 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle13 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle13 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle14 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle14 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle15 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle15 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle16 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle16 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle17 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle17 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle18 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle18 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle19 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle19 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle20 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle20 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle21 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle21 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle22 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle22 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle23 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle23 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle24 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle24 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle25 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle25 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle26 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle26 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle27 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle27 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle28 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle28 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle29 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle29 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle30 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle30 (game::self ());
	QCPP_DONEG ();
}
void boss_final_idle31 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_idle31 (game::self ());
	QCPP_DONEG ();
}
void boss_final_mg1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_mg1 (game::self ());
	QCPP_DONEG ();
}
void boss_final_mg2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_mg2 (game::self ());
	QCPP_DONEG ();
}
void boss_final_mg3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_mg3 (game::self ());
	QCPP_DONEG ();
}
void boss_final_mg4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_mg4 (game::self ());
	QCPP_DONEG ();
}
void boss_final_mg5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_mg5 (game::self ());
	QCPP_DONEG ();
}
void boss_final_mg6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_mg6 (game::self ());
	QCPP_DONEG ();
}
void boss_final_mg7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_mg7 (game::self ());
	QCPP_DONEG ();
}
void boss_final_mg8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_mg8 ();
	QCPP_DONEG ();
}
void boss_final_missile1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile1 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile2 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile3 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile4 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile5 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile6 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile7 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile8 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile9 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile10 ();
	QCPP_DONEG ();
}
void boss_final_missile11 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile11 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile12 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile12 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile13 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile13 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile14 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile14 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile15 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile15 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile16 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile16 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile17 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile17 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile18 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile18 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile19 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile19 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile20 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile20 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile21 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile21 ();
	QCPP_DONEG ();
}
void boss_final_missile22 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile22 (game::self ());
	QCPP_DONEG ();
}
void boss_final_missile23 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile23 (game::self ());
	QCPP_DONEG ();
}
void boss_final_decide ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_decide (game::self ());
	QCPP_DONEG ();
}
void boss_final_shocka1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka1 ();
	QCPP_DONEG ();
}
void boss_final_shocka2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka2 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shocka3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka3 ();
	QCPP_DONEG ();
}
void boss_final_shocka4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka4 ();
	QCPP_DONEG ();
}
void boss_final_shocka5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka5 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shocka6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka6 ();
	QCPP_DONEG ();
}
void boss_final_shocka7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka7 ();
	QCPP_DONEG ();
}
void boss_final_shocka8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka8 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shocka9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka9 ();
	QCPP_DONEG ();
}
void boss_final_shocka10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shocka10 ();
	QCPP_DONEG ();
}
void boss_final_shockb1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb1 ();
	QCPP_DONEG ();
}
void boss_final_shockb2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb2 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shockb3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb3 ();
	QCPP_DONEG ();
}
void boss_final_shockb4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb4 ();
	QCPP_DONEG ();
}
void boss_final_shockb5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb5 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shockb6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb6 ();
	QCPP_DONEG ();
}
void boss_final_shockb7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb7 ();
	QCPP_DONEG ();
}
void boss_final_shockb8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb8 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shockb9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb9 ();
	QCPP_DONEG ();
}
void boss_final_shockb10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockb10 ();
	QCPP_DONEG ();
}
void MG3_Chthon_HasArena ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_Chthon_HasArena ();
}
void MG3_Chthon_UseField ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_UseField (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void boss_final_upgrade ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_upgrade ();
	QCPP_DONEG ();
}
void boss_final_shockc1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc1 ();
	QCPP_DONEG ();
}
void boss_final_shockc2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc2 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shockc3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc3 ();
	QCPP_DONEG ();
}
void boss_final_shockc4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc4 ();
	QCPP_DONEG ();
}
void boss_final_shockc5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc5 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shockc6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc6 ();
	QCPP_DONEG ();
}
void boss_final_shockc7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc7 ();
	QCPP_DONEG ();
}
void boss_final_shockc8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc8 (game::self ());
	QCPP_DONEG ();
}
void boss_final_shockc9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc9 ();
	QCPP_DONEG ();
}
void boss_final_shockc10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_shockc10 ();
	QCPP_DONEG ();
}
void boss_final_death1 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death1 (game::self ());
	QCPP_DONEG ();
}
void boss_final_death2 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death2 ();
	QCPP_DONEG ();
}
void boss_final_death3 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death3 ();
	QCPP_DONEG ();
}
void boss_final_death4 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death4 ();
	QCPP_DONEG ();
}
void boss_final_death5 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death5 ();
	QCPP_DONEG ();
}
void boss_final_death6 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death6 ();
	QCPP_DONEG ();
}
void boss_final_death7 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death7 ();
	QCPP_DONEG ();
}
void boss_final_death8 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death8 ();
	QCPP_DONEG ();
}
void boss_final_death9 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death9 (game::self ());
	QCPP_DONEG ();
}
void boss_final_death10 ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_death10 ();
	QCPP_DONEG ();
}
void MG3_Chthon_Rock ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_Chthon_Rock (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3))).ofs ();
}
void MG3_Chthon_RadiusDamage ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_RadiusDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void boss_final_missile_line_b ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile_line_b (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void boss_final_missile_blast ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile_blast (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void boss_final_missile ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_Chthon_SpiralStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_SpiralStep ();
	QCPP_DONEG ();
}
void MG3_Chthon_Spiral ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Spiral (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_Circle ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Circle ();
	QCPP_DONEG ();
}
void MG3_Chthon_CircleLater ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_CircleLater (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_Chthon_Body ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Body (game::self ());
	QCPP_DONEG ();
}
void boss_final_awake ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_awake (game::self ());
	QCPP_DONEG ();
}
void boss_final_pain ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_ChthonDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ChthonDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_ComfortFade ()
{
	float* const qg = qcvm->globals;
	qc::VR_ComfortFade (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG3_Chthon_Teleport ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Teleport (F (OFS_PARM0));
	QCPP_DONEG ();
}
void info_boss_teleport_first ()
{
	float* const qg = qcvm->globals;
	qc::info_boss_teleport_first (game::self ());
	QCPP_DONEG ();
}
void info_boss_teleport_second ()
{
	float* const qg = qcvm->globals;
	qc::info_boss_teleport_second (game::self ());
	QCPP_DONEG ();
}
void info_boss_teleport_boss ()
{
	float* const qg = qcvm->globals;
	qc::info_boss_teleport_boss (game::self ());
	QCPP_DONEG ();
}
void trigger_boss_teleport_use ()
{
	float* const qg = qcvm->globals;
	qc::trigger_boss_teleport_use (game::self ());
	QCPP_DONEG ();
}
void trigger_boss_teleport ()
{
	float* const qg = qcvm->globals;
	qc::trigger_boss_teleport (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_Gib ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Gib (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_Chthon_End ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_End (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_Finale ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Finale (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_Precache ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Precache ();
	QCPP_DONEG ();
}
void monster_boss_final ()
{
	float* const qg = qcvm->globals;
	qc::monster_boss_final (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_SpawnerWake ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_SpawnerWake (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_FromSpawner ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_FromSpawner (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
