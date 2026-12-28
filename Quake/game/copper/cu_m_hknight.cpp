// cu_m_hknight.cpp -- the game code of QuakeC's copper/cu_m_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu_m_hknight.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_m_hknight.h"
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
constexpr int cu_hkCheckCharge = 23939;
constexpr int cu_hkCheckContinueCharge = 23940;
constexpr int cu_hknight_stand1 = 23941;
constexpr int cu_hknight_stand2 = 23942;
constexpr int cu_hknight_stand3 = 23943;
constexpr int cu_hknight_stand4 = 23944;
constexpr int cu_hknight_stand5 = 23945;
constexpr int cu_hknight_stand6 = 23946;
constexpr int cu_hknight_stand7 = 23947;
constexpr int cu_hknight_stand8 = 23948;
constexpr int cu_hknight_stand9 = 23949;
constexpr int cu_hknight_walk1 = 23950;
constexpr int cu_hknight_walk2 = 23951;
constexpr int cu_hknight_walk3 = 23952;
constexpr int cu_hknight_walk4 = 23953;
constexpr int cu_hknight_walk5 = 23954;
constexpr int cu_hknight_walk6 = 23955;
constexpr int cu_hknight_walk7 = 23956;
constexpr int cu_hknight_walk8 = 23957;
constexpr int cu_hknight_walk9 = 23958;
constexpr int cu_hknight_walk10 = 23959;
constexpr int cu_hknight_walk11 = 23960;
constexpr int cu_hknight_walk12 = 23961;
constexpr int cu_hknight_walk13 = 23962;
constexpr int cu_hknight_walk14 = 23963;
constexpr int cu_hknight_walk15 = 23964;
constexpr int cu_hknight_walk16 = 23965;
constexpr int cu_hknight_walk17 = 23966;
constexpr int cu_hknight_walk18 = 23967;
constexpr int cu_hknight_walk19 = 23968;
constexpr int cu_hknight_walk20 = 23969;
constexpr int cu_hknight_run1 = 23970;
constexpr int cu_hknight_run2 = 23971;
constexpr int cu_hknight_run3 = 23972;
constexpr int cu_hknight_run4 = 23973;
constexpr int cu_hknight_run5 = 23974;
constexpr int cu_hknight_run6 = 23975;
constexpr int cu_hknight_run7 = 23976;
constexpr int cu_hknight_run8 = 23977;
constexpr int cu_hknight_pain1 = 23978;
constexpr int cu_hknight_pain2 = 23979;
constexpr int cu_hknight_pain3 = 23980;
constexpr int cu_hknight_pain4 = 23981;
constexpr int cu_hknight_pain5 = 23982;
constexpr int cu_hknight_pain6 = 23983;
constexpr int cu_hknight_pain7 = 23984;
constexpr int cu_hknight_die1 = 23985;
constexpr int cu_hknight_die2 = 23986;
constexpr int cu_hknight_die3 = 23987;
constexpr int cu_hknight_die4 = 23988;
constexpr int cu_hknight_die5 = 23989;
constexpr int cu_hknight_die6 = 23990;
constexpr int cu_hknight_die7 = 23991;
constexpr int cu_hknight_die8 = 23992;
constexpr int cu_hknight_die9 = 23993;
constexpr int cu_hknight_die10 = 23994;
constexpr int cu_hknight_die11 = 23995;
constexpr int cu_hknight_die12 = 23996;
constexpr int cu_hknight_dieb1 = 23997;
constexpr int cu_hknight_dieb2 = 23998;
constexpr int cu_hknight_dieb3 = 23999;
constexpr int cu_hknight_dieb4 = 24000;
constexpr int cu_hknight_dieb5 = 24001;
constexpr int cu_hknight_dieb6 = 24002;
constexpr int cu_hknight_dieb7 = 24003;
constexpr int cu_hknight_dieb8 = 24004;
constexpr int cu_hknight_dieb9 = 24005;
constexpr int cu_hknight_die = 24006;
constexpr int cu_hknight_bolt = 24007;
constexpr int cu_hknight_shot = 24008;
constexpr int cu_hknight_shot2 = 24009;
constexpr int cu_hknight_magicnm1 = 24010;
constexpr int cu_hknight_magicnm2 = 24011;
constexpr int cu_hknight_magicnm3 = 24012;
constexpr int cu_hknight_magicnm4 = 24013;
constexpr int cu_hknight_magicnm5 = 24014;
constexpr int cu_hknight_magicnm6 = 24015;
constexpr int cu_hknight_magicnm7 = 24016;
constexpr int cu_hknight_magicnm8 = 24017;
constexpr int cu_hknight_magicnm9 = 24018;
constexpr int cu_hknight_magicnm10 = 24019;
constexpr int cu_hknight_magicnm11 = 24020;
constexpr int cu_hknight_magicnm12 = 24021;
constexpr int cu_hknight_magicnm13 = 24022;
constexpr int cu_hknight_magicnm14 = 24023;
constexpr int cu_hknight_magicnm15 = 24024;
constexpr int cu_hknight_magicnm16 = 24025;
constexpr int cu_hknight_magicnm17 = 24026;
constexpr int cu_hknight_magicc1 = 24027;
constexpr int cu_hknight_magicc2 = 24028;
constexpr int cu_hknight_magicc3 = 24029;
constexpr int cu_hknight_magicc4 = 24030;
constexpr int cu_hknight_magicc5 = 24031;
constexpr int cu_hknight_magicc6 = 24032;
constexpr int cu_hknight_magicc7 = 24033;
constexpr int cu_hknight_magicc8 = 24034;
constexpr int cu_hknight_magicc9 = 24035;
constexpr int cu_hknight_magicc10 = 24036;
constexpr int cu_hknight_magicc11 = 24037;
constexpr int cu_hknight_magicc6nm = 24038;
constexpr int cu_hknight_magicc7nm = 24039;
constexpr int cu_hknight_magicc8nm = 24040;
constexpr int cu_hknight_magicc9nm = 24041;
constexpr int cu_hknight_magicc10nm = 24042;
constexpr int cu_hknight_magicc11nm = 24043;
constexpr int cu_hknight_char_a1 = 24044;
constexpr int cu_hknight_char_a2 = 24045;
constexpr int cu_hknight_char_a3 = 24046;
constexpr int cu_hknight_char_a4 = 24047;
constexpr int cu_hknight_char_a5 = 24048;
constexpr int cu_hknight_char_a6 = 24049;
constexpr int cu_hknight_char_a7 = 24050;
constexpr int cu_hknight_char_a8 = 24051;
constexpr int cu_hknight_char_a9 = 24052;
constexpr int cu_hknight_char_a10 = 24053;
constexpr int cu_hknight_char_a11 = 24054;
constexpr int cu_hknight_char_a12 = 24055;
constexpr int cu_hknight_char_a13 = 24056;
constexpr int cu_hknight_char_a14 = 24057;
constexpr int cu_hknight_char_a15 = 24058;
constexpr int cu_hknight_char_a16 = 24059;
constexpr int cu_hknight_char_b1 = 24060;
constexpr int cu_hknight_char_b2 = 24061;
constexpr int cu_hknight_char_b3 = 24062;
constexpr int cu_hknight_char_b4 = 24063;
constexpr int cu_hknight_char_b5 = 24064;
constexpr int cu_hknight_char_b6 = 24065;
constexpr int cu_hknight_slice1 = 24066;
constexpr int cu_hknight_slice2 = 24067;
constexpr int cu_hknight_slice3 = 24068;
constexpr int cu_hknight_slice4 = 24069;
constexpr int cu_hknight_slice5 = 24070;
constexpr int cu_hknight_slice6 = 24071;
constexpr int cu_hknight_slice7 = 24072;
constexpr int cu_hknight_slice8 = 24073;
constexpr int cu_hknight_slice9 = 24074;
constexpr int cu_hknight_slice10 = 24075;
constexpr int cu_hknight_smash1 = 24076;
constexpr int cu_hknight_smash2 = 24077;
constexpr int cu_hknight_smash3 = 24078;
constexpr int cu_hknight_smash4 = 24079;
constexpr int cu_hknight_smash5 = 24080;
constexpr int cu_hknight_smash6 = 24081;
constexpr int cu_hknight_smash7 = 24082;
constexpr int cu_hknight_smash8 = 24083;
constexpr int cu_hknight_smash9 = 24084;
constexpr int cu_hknight_smash10 = 24085;
constexpr int cu_hknight_smash11 = 24086;
constexpr int cu_hknight_watk1 = 24087;
constexpr int cu_hknight_watk2 = 24088;
constexpr int cu_hknight_watk3 = 24089;
constexpr int cu_hknight_watk4 = 24090;
constexpr int cu_hknight_watk5 = 24091;
constexpr int cu_hknight_watk6 = 24092;
constexpr int cu_hknight_watk7 = 24093;
constexpr int cu_hknight_watk8 = 24094;
constexpr int cu_hknight_watk9 = 24095;
constexpr int cu_hknight_watk10 = 24096;
constexpr int cu_hknight_watk11 = 24097;
constexpr int cu_hknight_watk12 = 24098;
constexpr int cu_hknight_watk13 = 24099;
constexpr int cu_hknight_watk14 = 24100;
constexpr int cu_hknight_watk15 = 24101;
constexpr int cu_hknight_watk16 = 24102;
constexpr int cu_hknight_watk17 = 24103;
constexpr int cu_hknight_watk18 = 24104;
constexpr int cu_hknight_watk19 = 24105;
constexpr int cu_hknight_watk20 = 24106;
constexpr int cu_hknight_watk21 = 24107;
constexpr int cu_hknight_watk22 = 24108;
constexpr int cu_hk_idle_sound = 24109;
constexpr int cu_hknight_pain_go = 24110;
constexpr int cu_hknight_pain = 24111;
constexpr int cu_hknight_melee = 24112;
constexpr int cu_hknight_ranged = 24113;
constexpr int cu_monster_hell_knight_spawn = 24114;
constexpr int cu_monster_hell_knight_spawner = 24115;
constexpr int cu_monster_hell_knight = 24116;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm brigade {76092}; // "brigade"
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_grunt_wav {55567}; // "hknight/grunt.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm hknight_slash1_wav {55565}; // "hknight/slash1.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_k_spike2_mdl {76083}; // "progs/k_spike2.mdl"
constexpr game::StrImm progs_k_spike_mdl {55560}; // "progs/k_spike.mdl"
constexpr game::StrImm was_slain_by_a_death_knight {76093}; // "was slain by a Death Knight"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_m_hknight.qc:53
float cu_hkCheckCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hkCheckCharge);
	float t2 = F (87873); // (read before written on a path: the VM's slot)
	float cu_dist, t0;
	int t1;
	// if (!cu_enemy_vis)
	if (!QI (G->cu_enemy_vis))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (time < self.cu_attack_finished)
	if (G->time < E (G->self)->cu_attack_finished)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if ( fabs(self.origin_z - self.enemy.origin_z) > 32)
	t1 = QI (E (E (G->self)->enemy)->origin.z);
	t0 = qbi::fabs (E (G->self)->origin.z - QF (t1)) > 32.0f;
	if (QI (t0))
	{
		// return cu_FALSE;  // too much height change
		return 0.0f;
	}
	// cu_dist = vlen (self.origin - self.enemy.origin);
	cu_dist = qbi::vlen (E (G->self)->origin - E (E (G->self)->enemy)->origin);
	// if ( cu_dist < 80 || (cu_dist > 320 && random() < 0.5))
	t0 = cu_dist < 80.0f;
	if (!QI (t0))
	{
		t1 = QI (cu_dist > 320.0f);
		if (t1)
		{
			t2 = qbi::random () < 0.5f;
		}
		t1 = QI (QF (t1) && t2);
	}
	if (t0 || QF (t1))
	{
		// return cu_FALSE;  // use regular attack
		return 0.0f;
	}
	// cu_ai_attack_finished (2);
	qc::cu_ai_attack_finished (game::self (), 2.0f);
	// cu_hknight_char_a1 ();
	game::playFrame (G->cu_hknight_char_a1);
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_m_hknight.qc:74
float cu_hkCheckContinueCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hkCheckContinueCharge);
	float t0;
	// if (time > self.cu_attack_finished)
	if (G->time > E (G->self)->cu_attack_finished)
	{
		// cu_ai_attack_finished (3);
		qc::cu_ai_attack_finished (game::self (), 3.0f);
		// cu_hknight_run1 ();
		game::playFrame (G->cu_hknight_run1);
		// return cu_FALSE;  // done charging
		return 0.0f;
	}
	// if (random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// sound (self, cu_CHAN_WEAPON, "knight/sword2.wav", 1, cu_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::knight_sword2_wav, 1.0f, qk::ATTN_NORM);
		// return cu_TRUE;
		return 1.0f;
	}
	// sound (self, cu_CHAN_WEAPON, "knight/sword1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::knight_sword1_wav, 1.0f, qk::ATTN_NORM);
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_m_hknight.qc:129
static void cu_hknight_run1_act (Ent)
{
	// void() cu_hknight_run1 =[ $run1,  cu_hknight_run2 ] {
	float t0;
	// if (!cu_hkCheckCharge()) return;
	t0 = qc::cu_hkCheckCharge ();
	if (!QI (t0))
	{
		return;
	}
	// cu_hk_idle_sound();
	qc::cu_hk_idle_sound (game::self ());
	// cu_ai_run (20);
	qc::cu_ai_run (20.0f);
	// }
}

// copper/cu_m_hknight.qc:180
void cu_hknight_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hknight_die);
	float t0;
	// if (self.health < -40)
	if (self->health < -40.0f)
	{
		// cu_Gib ("progs/h_hellkn.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_hellkn_mdl, self->health);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "hknight/death1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::hknight_death1_wav, 1.0f, qk::ATTN_NORM);
	// if (random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// cu_hknight_die1 ();
		game::playFrame (G->cu_hknight_die1, self);
		// }
		return;
	}
	// cu_hknight_dieb1 ();
	game::playFrame (G->cu_hknight_dieb1);
	// }
}

// copper/cu_m_hknight.qc:237
void cu_hknight_bolt (Ent self, glm::vec3 cu_dir, glm::vec3 cu_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hknight_bolt);
	float t0;
	int cu_spike;
	glm::vec3 v0;
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// cu_spike = cu_launch_projectile(self.origin + cu_org + cu_dir * 20, cu_dir * 600, "knightspike"); // FLYMISSILE
		v0 = (self->origin + cu_org) + (cu_dir * 20.0f);
		cu_spike = qc::cu_launch_projectile (self, v0, cu_dir * 600.0f, qstr::knightspike).ofs ();
		// cu_SUB_ChangeModel (cu_spike, VR_ModelOr("progs/k_spike2.mdl", "progs/k_spike.mdl"));
		qc::cu_SUB_ChangeModel (Ent (cu_spike),
		                        Str (QI (qc::VR_ModelOr (qstr::progs_k_spike2_mdl, qstr::progs_k_spike_mdl).bits ())));
		// cu_spike.dmg = 16 + 8 * random();
		t0 = 8.0f * qbi::random ();
		Ent (cu_spike).set (&qfields::dmg, 16.0f + t0);
		// else
		// cu_spike = cu_launch_projectile(self.origin + cu_org + cu_dir * 20, cu_dir * 400, "knightspike"); // FLYMISSILE
	}
	else
	{
		v0 = (self->origin + cu_org) + (cu_dir * 20.0f);
		cu_spike = qc::cu_launch_projectile (self, v0, cu_dir * 400.0f, qstr::knightspike).ofs ();
		// cu_SUB_ChangeModel (cu_spike, "progs/k_spike.mdl");
		qc::cu_SUB_ChangeModel (Ent (cu_spike), qstr::progs_k_spike_mdl);
		// cu_spike.dmg = 8;
		Ent (cu_spike).set (&qfields::dmg, 8.0f);
		// cu_spike.touch = cu_spike_touch;
	}
	Ent (cu_spike).set (&qfields::touch, G->cu_spike_touch);
	// sound (self, cu_CHAN_WEAPON, "hknight/attack1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::hknight_attack1_wav, 1.0f, qk::ATTN_NORM);
	// }
}

// copper/cu_m_hknight.qc:257
void cu_hknight_shot (Ent self, float cu_h_offset, float cu_v_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hknight_shot);
	float cu_badaim;
	glm::vec3 cu_offang, cu_vec;
	// cu_vec = cu_enemy_vispos() - self.origin;
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	cu_vec = QV (OFS_RETURN) - self->origin;
	// cu_vec += cu_enemy_aim_vertical();
	cu_vec = cu_vec + qc::cu_enemy_aim_vertical (self);
	// cu_offang = vectoangles(cu_vec);
	cu_offang = bi::vectoangles (cu_vec);
	// cu_offang_y = cu_offang_y + cu_h_offset * 6;
	cu_offang.y = cu_offang.y + (cu_h_offset * 6.0f);
	// cu_offang_x = -cu_offang_x;
	cu_offang.x = 0.0f - cu_offang.x;
	// cu_badaim = cu_angledif(vectoyaw(cu_vec), cu_offang_y) - 45;
	cu_badaim = qc::cu_angledif (bi::vectoyaw (cu_vec), cu_offang.y) - 45.0f;
	// cu_badaim = cu_max(0, cu_badaim);
	cu_badaim = qc::cu_max (0.0f, cu_badaim);
	// cu_badaim = cu_badaim / 135;
	cu_badaim = cu_badaim / 135.0f;
	// cu_vec = cu_lerpVector(cu_offang, self.angles + '0 6 0' * cu_h_offset, cu_badaim);
	cu_vec = qc::cu_lerpVector (cu_offang, self->angles + (glm::vec3 (0.0f, 6.0f, 0.0f) * cu_h_offset), cu_badaim);
	// makevectors(cu_vec);
	bi::makevectors (cu_vec);
	// cu_vec = normalize(v_forward) + '0 0 0.05' * cu_v_offset;
	cu_vec = qbi::normalize (G->v_forward) + (glm::vec3 (0.0f, 0.0f, 0.0500000007f) * cu_v_offset);
	// cu_hknight_bolt(cu_vec, '0 0 8');
	qc::cu_hknight_bolt (self, cu_vec, glm::vec3 (0.0f, 0.0f, 8.0f));
	// }
}

// copper/cu_m_hknight.qc:280
void cu_hknight_shot2 (Ent self, float cu_v_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hknight_shot2);
	glm::vec3 cu_vec;
	// cu_vec = cu_enemy_vispos() - self.origin;
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	cu_vec = QV (OFS_RETURN) - self->origin;
	// cu_vec += cu_enemy_aim_vertical();
	cu_vec = cu_vec + qc::cu_enemy_aim_vertical (self);
	// cu_vec = normalize(cu_vec) + '0 0 0.02' * cu_v_offset;
	cu_vec = qbi::normalize (cu_vec) + (glm::vec3 (0.0f, 0.0f, 0.0199999996f) * cu_v_offset);
	// cu_hknight_bolt(cu_vec, '0 0 22');
	qc::cu_hknight_bolt (self, cu_vec, glm::vec3 (0.0f, 0.0f, 22.0f));
	// }
}

// copper/cu_m_hknight.qc:300
static void cu_hknight_magicnm9_act (Ent self)
{
	// void() cu_hknight_magicnm9 =[ $magicb7, /* *99 ./ cu_hknight_magicnm10 ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot2(2); cu_ai_back(1);}
	qc::cu_nmfast (self);
	qc::cu_ai_face (self);
	qc::cu_hknight_shot2 (self, 2.0f);
	qc::cu_ai_back (self, 1.0f);
}

// copper/cu_m_hknight.qc:317
static void cu_hknight_magicc5_act (Ent self)
{
	QCPP_VM ();
	// void() cu_hknight_magicc5 =[ $magicc5, cu_hknight_magicc6 ] {cu_nmfast(); cu_ai_face();
	qc::cu_nmfast (self);
	qc::cu_ai_face (self);
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// self.think = cu_hknight_magicc6nm;
		self.set (&qfields::think, G->cu_hknight_magicc6nm);
	}
	// }
}

// copper/cu_m_hknight.qc:329
static void cu_hknight_magicc6nm_act (Ent self)
{
	// void() cu_hknight_magicc6nm =[ $magicc6, cu_hknight_magicc7nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot(-2.6, cu_crandom() ); cu_hknight_shot(-1.6, cu_crand
	qc::cu_nmfast (self);
	qc::cu_ai_face (self);
	qc::cu_hknight_shot (self, -2.5999999f, qc::cu_crandom ());
	qc::cu_hknight_shot (self, -1.60000002f, qc::cu_crandom ());
}

// copper/cu_m_hknight.qc:330
static void cu_hknight_magicc7nm_act (Ent self)
{
	// void() cu_hknight_magicc7nm =[ $magicc7, cu_hknight_magicc8nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot( -0.6, cu_crandom() ); }
	qc::cu_nmfast (self);
	qc::cu_ai_face (self);
	qc::cu_hknight_shot (self, -0.600000024f, qc::cu_crandom ());
}

// copper/cu_m_hknight.qc:331
static void cu_hknight_magicc8nm_act (Ent self)
{
	// void() cu_hknight_magicc8nm =[ $magicc8, cu_hknight_magicc9nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot(0, cu_crandom()); }
	qc::cu_nmfast (self);
	qc::cu_ai_face (self);
	qc::cu_hknight_shot (self, 0.0f, qc::cu_crandom ());
}

// copper/cu_m_hknight.qc:332
static void cu_hknight_magicc9nm_act (Ent self)
{
	// void() cu_hknight_magicc9nm =[ $magicc9, cu_hknight_magicc10nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot( 0.6, cu_crandom() );}
	qc::cu_nmfast (self);
	qc::cu_ai_face (self);
	qc::cu_hknight_shot (self, 0.600000024f, qc::cu_crandom ());
}

// copper/cu_m_hknight.qc:333
static void cu_hknight_magicc10nm_act (Ent self)
{
	// void() cu_hknight_magicc10nm =[ $magicc10, cu_hknight_magicc11nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot( 1.6, cu_crandom() ); cu_hknight_shot( 2.6, cu_cr
	qc::cu_nmfast (self);
	qc::cu_ai_face (self);
	qc::cu_hknight_shot (self, 1.60000002f, qc::cu_crandom ());
	qc::cu_hknight_shot (self, 2.5999999f, qc::cu_crandom ());
}

// copper/cu_m_hknight.qc:357
static void cu_hknight_char_b1_act (Ent)
{
	// void() cu_hknight_char_b1 =[ $char_b1, cu_hknight_char_b2 ] {
	bool t0;
	// if (cu_hkCheckContinueCharge()) return;
	t0 = qc::cu_hkCheckContinueCharge () != 0.0f;
	if (t0)
	{
		return;
	}
	// cu_ai_rush(23);
	qc::cu_ai_rush (23.0f);
	// cu_ai_melee();
	qc::cu_ai_melee ();
	// }
}

// copper/cu_m_hknight.qc:423
void cu_hk_idle_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hk_idle_sound);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random () < 0.200000003f && G->time > self->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "hknight/idle.wav", 1, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::hknight_idle_wav, 1.0f, qk::ATTN_NORM);
	}
	// }
}

// copper/cu_m_hknight.qc:429
void cu_hknight_pain_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hknight_pain_go);
	// cu_hknight_pain1 ();
	game::playFrame (G->cu_hknight_pain1, self);
	// cu_PainFinished(1);
	qc::cu_PainFinished (self, 1.0f);
	// }
}

// copper/cu_m_hknight.qc:435
void cu_hknight_pain (Ent self, Ent, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hknight_pain);
	float t0;
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// if (cu_skill < 3 && time - self.cu_pain_finished > 5)
	if (G->cu_skill < 3.0f && (G->time - self->cu_pain_finished) > 5.0f)
	{
		// cu_hknight_pain_go();
		qc::cu_hknight_pain_go (self);
		// return;
		return;
	}
	// if ( ( random()*30 > cu_damage ) )
	t0 = qbi::random () * 30.0f;
	if (t0 > cu_damage)
	{
		// return;  // didn't flinch
		return;
	}
	// cu_hknight_pain_go();
	qc::cu_hknight_pain_go (self);
	// }
}

// copper/cu_m_hknight.qc:454
void cu_hknight_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hknight_melee);
	// cu_hknight_type = cu_hknight_type + 1;
	G->cu_hknight_type = G->cu_hknight_type + 1.0f;
	// sound (self, cu_CHAN_WEAPON, "hknight/slash1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::hknight_slash1_wav, 1.0f, qk::ATTN_NORM);
	// if (cu_hknight_type == 1)
	if (G->cu_hknight_type == 1.0f)
	{
		// cu_hknight_slice1 ();
		game::playFrame (G->cu_hknight_slice1);
		// }
		return;
	}
	// else if (cu_hknight_type == 2)
	if (G->cu_hknight_type == 2.0f)
	{
		// cu_hknight_smash1 ();
		game::playFrame (G->cu_hknight_smash1);
		// }
		return;
	}
	// else if (cu_hknight_type == 3)
	if (G->cu_hknight_type == 3.0f)
	{
		// cu_hknight_watk1 ();
		game::playFrame (G->cu_hknight_watk1);
		// cu_hknight_type = 0;
		G->cu_hknight_type = 0.0f;
	}
	// }
}

// copper/cu_m_hknight.qc:470
void cu_hknight_ranged ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_hknight_ranged);
	// if (cu_skill == 3 && random() < 0.5)
	if (G->cu_skill == 3.0f && qbi::random () < 0.5f)
	{
		// cu_hknight_magicnm1();
		game::playFrame (G->cu_hknight_magicnm1);
		// }
		return;
	}
	// cu_hknight_magicc1();
	game::playFrame (G->cu_hknight_magicc1);
	// }
}

// copper/cu_m_hknight.qc:478
void cu_monster_hell_knight_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_hell_knight_spawn);
	// self.classname = "monster_hell_knight";
	game::self ().set (&qfields::classname, qstr::monster_hell_knight);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/hknight.mdl");
	bi::setmodel (G->self, qstr::progs_hknight_mdl);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.cu_th_stand = cu_hknight_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_hknight_stand1);
	// self.cu_th_walk = cu_hknight_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_hknight_walk1);
	// self.cu_th_run = cu_hknight_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_hknight_run1);
	// self.cu_th_melee = cu_hknight_melee;
	game::self ().set (&qfields::cu_th_melee, G->cu_hknight_melee);
	// self.cu_th_missile = cu_hknight_ranged;
	game::self ().set (&qfields::cu_th_missile, G->cu_hknight_ranged);
	// self.cu_th_pain = cu_hknight_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_hknight_pain);
	// self.cu_th_die = cu_hknight_die;
	game::self ().set (&qfields::cu_th_die, G->cu_hknight_die);
	// self.cu_th_checkattack = cu_CheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_CheckAttack);
	// self.cu_type = "brigade"; // no infighting amongst the hell death brigade legion squad
	game::self ().set (&qfields::cu_type, qstr::brigade);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was slain by a Death Knight";
		game::self ().set (&qfields::deathtype, qstr::was_slain_by_a_death_knight);
	}
	// cu_walkmonster_start ();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_hknight.qc:505
void cu_monster_hell_knight_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_hell_knight_spawner);
	// void() cu_monster_hell_knight_spawner = {cu_mon_spawner_use(cu_monster_hell_knight_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_hell_knight_spawn);
}

/*cu:QUAKED monster_hell_knight (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
"Death" Knight, 250 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry
"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_hknight.qc:526
void cu_monster_hell_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_hell_knight);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (game::self ());
	if (!QI (t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model2 ("progs/hknight.mdl");
	bi::precache_model2 (qstr::progs_hknight_mdl);
	// precache_model2 ("progs/k_spike.mdl");
	bi::precache_model2 (qstr::progs_k_spike_mdl);
	// precache_model2 (VR_ModelOr("progs/k_spike2.mdl", "progs/k_spike.mdl"));
	bi::precache_model2 (Str (QI (qc::VR_ModelOr (qstr::progs_k_spike2_mdl, qstr::progs_k_spike_mdl).bits ())));
	// precache_model2 ("progs/h_hellkn.mdl");
	bi::precache_model2 (qstr::progs_h_hellkn_mdl);
	// precache_sound2 ("hknight/attack1.wav");
	bi::precache_sound2 (qstr::hknight_attack1_wav);
	// precache_sound2 ("hknight/death1.wav");
	bi::precache_sound2 (qstr::hknight_death1_wav);
	// precache_sound2 ("hknight/pain1.wav");
	bi::precache_sound2 (qstr::hknight_pain1_wav);
	// precache_sound2 ("hknight/sight1.wav");
	bi::precache_sound2 (qstr::hknight_sight1_wav);
	// precache_sound ("hknight/hit.wav");  // used by C code, so don't sound2
	bi::precache_sound (qstr::hknight_hit_wav);
	// precache_sound2 ("hknight/slash1.wav");
	bi::precache_sound2 (qstr::hknight_slash1_wav);
	// precache_sound2 ("hknight/idle.wav");
	bi::precache_sound2 (qstr::hknight_idle_wav);
	// precache_sound2 ("hknight/grunt.wav");
	bi::precache_sound2 (qstr::hknight_grunt_wav);
	// precache_sound ("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound ("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// self.health = 250;
	game::self ().set (&qfields::health, 250.0f);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_hell_knight_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_hell_knight_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_hell_knight_spawn();
	qc::cu_monster_hell_knight_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_hknight[] = {
	// copper/cu_m_hknight.qc:92
	{fnum::cu_hknight_stand1, 0, fnum::cu_hknight_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_hknight_stand2, 1, fnum::cu_hknight_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_hknight_stand3, 2, fnum::cu_hknight_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_hknight_stand4, 3, fnum::cu_hknight_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_hknight_stand5, 4, fnum::cu_hknight_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $stand5
	{fnum::cu_hknight_stand6, 5, fnum::cu_hknight_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_hknight_stand7, 6, fnum::cu_hknight_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7
	{fnum::cu_hknight_stand8, 7, fnum::cu_hknight_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $stand8
	{fnum::cu_hknight_stand9, 8, fnum::cu_hknight_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand9

	// copper/cu_m_hknight.qc:104
	{fnum::cu_hknight_walk1, 9, fnum::cu_hknight_walk2, [] (Ent self) { qc::cu_hk_idle_sound (self); qc::cu_ai_walk (2.0f); }}, // $walk1
	{fnum::cu_hknight_walk2, 10, fnum::cu_hknight_walk3, [] (Ent) { qc::cu_ai_walk (5.0f); }}, // $walk2
	{fnum::cu_hknight_walk3, 11, fnum::cu_hknight_walk4, [] (Ent) { qc::cu_ai_walk (5.0f); }}, // $walk3
	{fnum::cu_hknight_walk4, 12, fnum::cu_hknight_walk5, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk4
	{fnum::cu_hknight_walk5, 13, fnum::cu_hknight_walk6, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk5
	{fnum::cu_hknight_walk6, 14, fnum::cu_hknight_walk7, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk6
	{fnum::cu_hknight_walk7, 15, fnum::cu_hknight_walk8, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk7
	{fnum::cu_hknight_walk8, 16, fnum::cu_hknight_walk9, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk8
	{fnum::cu_hknight_walk9, 17, fnum::cu_hknight_walk10, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk9
	{fnum::cu_hknight_walk10, 18, fnum::cu_hknight_walk11, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk10
	{fnum::cu_hknight_walk11, 19, fnum::cu_hknight_walk12, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk11
	{fnum::cu_hknight_walk12, 20, fnum::cu_hknight_walk13, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk12
	{fnum::cu_hknight_walk13, 21, fnum::cu_hknight_walk14, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $walk13
	{fnum::cu_hknight_walk14, 22, fnum::cu_hknight_walk15, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk14
	{fnum::cu_hknight_walk15, 23, fnum::cu_hknight_walk16, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk15
	{fnum::cu_hknight_walk16, 24, fnum::cu_hknight_walk17, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk16
	{fnum::cu_hknight_walk17, 25, fnum::cu_hknight_walk18, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk17
	{fnum::cu_hknight_walk18, 26, fnum::cu_hknight_walk19, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk18
	{fnum::cu_hknight_walk19, 27, fnum::cu_hknight_walk20, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk19
	{fnum::cu_hknight_walk20, 28, fnum::cu_hknight_walk1, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk20

	// copper/cu_m_hknight.qc:129
	{fnum::cu_hknight_run1, 29, fnum::cu_hknight_run2, cu_hknight_run1_act}, // $run1
	{fnum::cu_hknight_run2, 30, fnum::cu_hknight_run3, [] (Ent) { qc::cu_ai_run (25.0f); }}, // $run2
	{fnum::cu_hknight_run3, 31, fnum::cu_hknight_run4, [] (Ent) { qc::cu_ai_run (18.0f); }}, // $run3
	{fnum::cu_hknight_run4, 32, fnum::cu_hknight_run5, [] (Ent) { qc::cu_ai_run (16.0f); }}, // $run4
	{fnum::cu_hknight_run5, 33, fnum::cu_hknight_run6, [] (Ent) { qc::cu_ai_run (14.0f); }}, // $run5
	{fnum::cu_hknight_run6, 34, fnum::cu_hknight_run7, [] (Ent) { qc::cu_ai_run (25.0f); }}, // $run6
	{fnum::cu_hknight_run7, 35, fnum::cu_hknight_run8, [] (Ent) { qc::cu_ai_run (21.0f); }}, // $run7
	{fnum::cu_hknight_run8, 36, fnum::cu_hknight_run1, [] (Ent) { qc::cu_ai_run (13.0f); }}, // $run8

	// copper/cu_m_hknight.qc:144
	{fnum::cu_hknight_pain1, 37, fnum::cu_hknight_pain2, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, qstr::hknight_pain1_wav, 1.0f, qk::ATTN_NORM); }}, // $pain1
	{fnum::cu_hknight_pain2, 38, fnum::cu_hknight_pain3}, // $pain2
	{fnum::cu_hknight_pain3, 39, fnum::cu_hknight_pain4}, // $pain3
	{fnum::cu_hknight_pain4, 40, fnum::cu_hknight_pain5}, // $pain4
	{fnum::cu_hknight_pain5, 41, fnum::cu_hknight_pain6}, // $pain5
	{fnum::cu_hknight_pain6, 0, fnum::cu_hknight_pain7}, // $stand1
	{fnum::cu_hknight_pain7, 4, fnum::cu_hknight_run1}, // $stand5

	// copper/cu_m_hknight.qc:154
	{fnum::cu_hknight_die1, 42, fnum::cu_hknight_die2, [] (Ent self) { qc::cu_ai_forward (self, 10.0f); }}, // $death1
	{fnum::cu_hknight_die2, 43, fnum::cu_hknight_die3, [] (Ent self) { qc::cu_ai_forward (self, 8.0f); }}, // $death2
	{fnum::cu_hknight_die3, 44, fnum::cu_hknight_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); qc::cu_ai_forward (self, 7.0f); }}, // $death3
	{fnum::cu_hknight_die4, 45, fnum::cu_hknight_die5}, // $death4
	{fnum::cu_hknight_die5, 46, fnum::cu_hknight_die6}, // $death5
	{fnum::cu_hknight_die6, 47, fnum::cu_hknight_die7}, // $death6
	{fnum::cu_hknight_die7, 48, fnum::cu_hknight_die8}, // $death7
	{fnum::cu_hknight_die8, 49, fnum::cu_hknight_die9, [] (Ent self) { qc::cu_ai_forward (self, 10.0f); }}, // $death8
	{fnum::cu_hknight_die9, 50, fnum::cu_hknight_die10, [] (Ent self) { qc::cu_ai_forward (self, 11.0f); }}, // $death9
	{fnum::cu_hknight_die10, 51, fnum::cu_hknight_die11}, // $death10
	{fnum::cu_hknight_die11, 52, fnum::cu_hknight_die12}, // $death11
	{fnum::cu_hknight_die12, 53, fnum::cu_SUB_Null}, // $death12

	// copper/cu_m_hknight.qc:168
	{fnum::cu_hknight_dieb1, 54, fnum::cu_hknight_dieb2}, // $deathb1
	{fnum::cu_hknight_dieb2, 55, fnum::cu_hknight_dieb3}, // $deathb2
	{fnum::cu_hknight_dieb3, 56, fnum::cu_hknight_dieb4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::cu_hknight_dieb4, 57, fnum::cu_hknight_dieb5}, // $deathb4
	{fnum::cu_hknight_dieb5, 58, fnum::cu_hknight_dieb6}, // $deathb5
	{fnum::cu_hknight_dieb6, 59, fnum::cu_hknight_dieb7}, // $deathb6
	{fnum::cu_hknight_dieb7, 60, fnum::cu_hknight_dieb8}, // $deathb7
	{fnum::cu_hknight_dieb8, 61, fnum::cu_hknight_dieb9}, // $deathb8
	{fnum::cu_hknight_dieb9, 62, fnum::cu_SUB_Null}, // $deathb9

	// copper/cu_m_hknight.qc:292
	{fnum::cu_hknight_magicnm1, 79, fnum::cu_hknight_magicnm2, [] (Ent self) { qc::cu_ai_face (self); qc::cu_ai_forward (self, 1.0f); }},
	{fnum::cu_hknight_magicnm2, 80, fnum::cu_hknight_magicnm3, [] (Ent self) { qc::cu_ai_face (self); qc::cu_ai_forward (self, 1.0f); }},
	{fnum::cu_hknight_magicnm3, 81, fnum::cu_hknight_magicnm4, [] (Ent self) { qc::cu_ai_face (self); }},
	{fnum::cu_hknight_magicnm4, 82, fnum::cu_hknight_magicnm5, [] (Ent self) { qc::cu_ai_face (self); }},
	{fnum::cu_hknight_magicnm5, 84, fnum::cu_hknight_magicnm6, [] (Ent self) { qc::cu_ai_face (self); }},
	{fnum::cu_hknight_magicnm6, 85, fnum::cu_hknight_magicnm7, [] (Ent self) { qc::cu_ai_face (self); }},
	{fnum::cu_hknight_magicnm7, 83, fnum::cu_hknight_magicnm8, [] (Ent self) { qc::cu_ai_face (self); }},
	{fnum::cu_hknight_magicnm8, 86, fnum::cu_hknight_magicnm9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }},
	{fnum::cu_hknight_magicnm9, 99, fnum::cu_hknight_magicnm10, cu_hknight_magicnm9_act},
	{fnum::cu_hknight_magicnm10, 103, fnum::cu_hknight_magicnm11, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); qc::cu_hknight_shot2 (self, 1.0f); }},
	{fnum::cu_hknight_magicnm11, 101, fnum::cu_hknight_magicnm12, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); qc::cu_hknight_shot2 (self, 0.0f); }},
	{fnum::cu_hknight_magicnm12, 102, fnum::cu_hknight_magicnm13, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); qc::cu_hknight_shot2 (self, -1.0f); }},
	{fnum::cu_hknight_magicnm13, 98, fnum::cu_hknight_magicnm14, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); qc::cu_hknight_shot2 (self, -2.0f); }},
	{fnum::cu_hknight_magicnm14, 96, fnum::cu_hknight_magicnm15, [] (Ent self) { qc::cu_nmfast (self); }},
	{fnum::cu_hknight_magicnm15, 95, fnum::cu_hknight_magicnm16},
	{fnum::cu_hknight_magicnm16, 94, fnum::cu_hknight_magicnm17, [] (Ent self) { qc::cu_ai_back (self, 1.0f); }},
	{fnum::cu_hknight_magicnm17, 93, fnum::cu_hknight_run1, [] (Ent self) { qc::cu_ai_back (self, 1.0f); qc::cu_ai_face (self); }},

	// copper/cu_m_hknight.qc:313
	{fnum::cu_hknight_magicc1, 155, fnum::cu_hknight_magicc2, [] (Ent self) { qc::cu_ai_face (self); }}, // $magicc1
	{fnum::cu_hknight_magicc2, 156, fnum::cu_hknight_magicc3, [] (Ent self) { qc::cu_ai_face (self); }}, // $magicc2
	{fnum::cu_hknight_magicc3, 157, fnum::cu_hknight_magicc4, [] (Ent self) { qc::cu_ai_face (self); }}, // $magicc3
	{fnum::cu_hknight_magicc4, 158, fnum::cu_hknight_magicc5, [] (Ent self) { qc::cu_ai_face (self); }}, // $magicc4
	{fnum::cu_hknight_magicc5, 159, fnum::cu_hknight_magicc6, cu_hknight_magicc5_act}, // $magicc5
	{fnum::cu_hknight_magicc6, 160, fnum::cu_hknight_magicc7, [] (Ent self) { qc::cu_ai_face (self); qc::cu_hknight_shot (self, -2.0f, qc::cu_crandom ()); }}, // $magicc6
	{fnum::cu_hknight_magicc7, 161, fnum::cu_hknight_magicc8, [] (Ent self) { qc::cu_ai_face (self); qc::cu_hknight_shot (self, -1.0f, qc::cu_crandom ()); }}, // $magicc7
	{fnum::cu_hknight_magicc8, 162, fnum::cu_hknight_magicc9, [] (Ent self) { qc::cu_ai_face (self); qc::cu_hknight_shot (self, 0.0f, qc::cu_crandom ()); }}, // $magicc8
	{fnum::cu_hknight_magicc9, 163, fnum::cu_hknight_magicc10, [] (Ent self) { qc::cu_ai_face (self); qc::cu_hknight_shot (self, 1.0f, qc::cu_crandom ()); }}, // $magicc9
	{fnum::cu_hknight_magicc10, 164, fnum::cu_hknight_magicc11, [] (Ent self) { qc::cu_ai_face (self); qc::cu_hknight_shot (self, 2.0f, qc::cu_crandom ()); }}, // $magicc10
	{fnum::cu_hknight_magicc11, 165, fnum::cu_hknight_run1, [] (Ent self) { qc::cu_ai_face (self); qc::cu_hknight_shot (self, 3.0f, qc::cu_crandom ()); }}, // $magicc11

	// copper/cu_m_hknight.qc:329
	{fnum::cu_hknight_magicc6nm, 160, fnum::cu_hknight_magicc7nm, cu_hknight_magicc6nm_act}, // $magicc6

	// copper/cu_m_hknight.qc:330
	{fnum::cu_hknight_magicc7nm, 161, fnum::cu_hknight_magicc8nm, cu_hknight_magicc7nm_act}, // $magicc7

	// copper/cu_m_hknight.qc:331
	{fnum::cu_hknight_magicc8nm, 162, fnum::cu_hknight_magicc9nm, cu_hknight_magicc8nm_act}, // $magicc8

	// copper/cu_m_hknight.qc:332
	{fnum::cu_hknight_magicc9nm, 163, fnum::cu_hknight_magicc10nm, cu_hknight_magicc9nm_act}, // $magicc9

	// copper/cu_m_hknight.qc:333
	{fnum::cu_hknight_magicc10nm, 164, fnum::cu_hknight_magicc11nm, cu_hknight_magicc10nm_act}, // $magicc10

	// copper/cu_m_hknight.qc:334
	{fnum::cu_hknight_magicc11nm, 165, fnum::cu_hknight_run1, [] (Ent self) { qc::cu_nmfast (self); }}, // $magicc11

	// copper/cu_m_hknight.qc:338
	{fnum::cu_hknight_char_a1, 63, fnum::cu_hknight_char_a2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (20.0f); }}, // $char_a1
	{fnum::cu_hknight_char_a2, 64, fnum::cu_hknight_char_a3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (25.0f); }}, // $char_a2
	{fnum::cu_hknight_char_a3, 65, fnum::cu_hknight_char_a4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (18.0f); }}, // $char_a3
	{fnum::cu_hknight_char_a4, 66, fnum::cu_hknight_char_a5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (16.0f); qc::cu_ai_melee (); }}, // $char_a4
	{fnum::cu_hknight_char_a5, 67, fnum::cu_hknight_char_a6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (14.0f); qc::cu_ai_melee (); }}, // $char_a5
	{fnum::cu_hknight_char_a6, 68, fnum::cu_hknight_char_a7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (20.0f); qc::cu_ai_melee (); }}, // $char_a6
	{fnum::cu_hknight_char_a7, 69, fnum::cu_hknight_char_a8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (21.0f); }}, // $char_a7
	{fnum::cu_hknight_char_a8, 70, fnum::cu_hknight_char_a9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (13.0f); }}, // $char_a8
	{fnum::cu_hknight_char_a9, 71, fnum::cu_hknight_char_a10, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (20.0f); }}, // $char_a9
	{fnum::cu_hknight_char_a10, 72, fnum::cu_hknight_char_a11, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (20.0f); qc::cu_ai_melee (); }}, // $char_a10
	{fnum::cu_hknight_char_a11, 73, fnum::cu_hknight_char_a12, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (18.0f); qc::cu_ai_melee (); }}, // $char_a11
	{fnum::cu_hknight_char_a12, 74, fnum::cu_hknight_char_a13, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (16.0f); qc::cu_ai_melee (); }}, // $char_a12
	{fnum::cu_hknight_char_a13, 75, fnum::cu_hknight_char_a14, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (14.0f); qc::cu_ai_melee (); }}, // $char_a13
	{fnum::cu_hknight_char_a14, 76, fnum::cu_hknight_char_a15, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (25.0f); }}, // $char_a14
	{fnum::cu_hknight_char_a15, 77, fnum::cu_hknight_char_a16, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (21.0f); }}, // $char_a15
	{fnum::cu_hknight_char_a16, 78, fnum::cu_hknight_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (13.0f); }}, // $char_a16

	// copper/cu_m_hknight.qc:357
	{fnum::cu_hknight_char_b1, 106, fnum::cu_hknight_char_b2, cu_hknight_char_b1_act}, // $char_b1
	{fnum::cu_hknight_char_b2, 107, fnum::cu_hknight_char_b3, [] (Ent) { qc::cu_ai_rush (17.0f); qc::cu_ai_melee (); }}, // $char_b2
	{fnum::cu_hknight_char_b3, 108, fnum::cu_hknight_char_b4, [] (Ent) { qc::cu_ai_rush (12.0f); qc::cu_ai_melee (); }}, // $char_b3
	{fnum::cu_hknight_char_b4, 109, fnum::cu_hknight_char_b5, [] (Ent) { qc::cu_ai_rush (22.0f); qc::cu_ai_melee (); }}, // $char_b4
	{fnum::cu_hknight_char_b5, 110, fnum::cu_hknight_char_b6, [] (Ent) { qc::cu_ai_rush (18.0f); qc::cu_ai_melee (); }}, // $char_b5
	{fnum::cu_hknight_char_b6, 111, fnum::cu_hknight_char_b1, [] (Ent) { qc::cu_ai_rush (8.0f); qc::cu_ai_melee (); }}, // $char_b6

	// copper/cu_m_hknight.qc:370
	{fnum::cu_hknight_slice1, 112, fnum::cu_hknight_slice2, [] (Ent) { qc::cu_ai_charge (9.0f); }}, // $slice1
	{fnum::cu_hknight_slice2, 113, fnum::cu_hknight_slice3, [] (Ent) { qc::cu_ai_charge (6.0f); }}, // $slice2
	{fnum::cu_hknight_slice3, 114, fnum::cu_hknight_slice4, [] (Ent) { qc::cu_ai_charge (13.0f); }}, // $slice3
	{fnum::cu_hknight_slice4, 115, fnum::cu_hknight_slice5, [] (Ent) { qc::cu_ai_charge (4.0f); }}, // $slice4
	{fnum::cu_hknight_slice5, 116, fnum::cu_hknight_slice6, [] (Ent) { qc::cu_ai_charge (7.0f); qc::cu_ai_melee (); }}, // $slice5
	{fnum::cu_hknight_slice6, 117, fnum::cu_hknight_slice7, [] (Ent) { qc::cu_ai_charge (15.0f); qc::cu_ai_melee (); }}, // $slice6
	{fnum::cu_hknight_slice7, 118, fnum::cu_hknight_slice8, [] (Ent) { qc::cu_ai_charge (8.0f); qc::cu_ai_melee (); }}, // $slice7
	{fnum::cu_hknight_slice8, 119, fnum::cu_hknight_slice9, [] (Ent) { qc::cu_ai_charge (2.0f); qc::cu_ai_melee (); }}, // $slice8
	{fnum::cu_hknight_slice9, 120, fnum::cu_hknight_slice10, [] (Ent) { qc::cu_ai_melee (); }}, // $slice9
	{fnum::cu_hknight_slice10, 121, fnum::cu_hknight_run1, [] (Ent) { qc::cu_ai_charge (3.0f); }}, // $slice10

	// copper/cu_m_hknight.qc:383
	{fnum::cu_hknight_smash1, 122, fnum::cu_hknight_smash2, [] (Ent) { qc::cu_ai_charge (1.0f); }}, // $smash1
	{fnum::cu_hknight_smash2, 123, fnum::cu_hknight_smash3, [] (Ent) { qc::cu_ai_charge (13.0f); }}, // $smash2
	{fnum::cu_hknight_smash3, 124, fnum::cu_hknight_smash4, [] (Ent) { qc::cu_ai_charge (9.0f); }}, // $smash3
	{fnum::cu_hknight_smash4, 125, fnum::cu_hknight_smash5, [] (Ent) { qc::cu_ai_charge (11.0f); }}, // $smash4
	{fnum::cu_hknight_smash5, 126, fnum::cu_hknight_smash6, [] (Ent) { qc::cu_ai_charge (10.0f); qc::cu_ai_melee (); }}, // $smash5
	{fnum::cu_hknight_smash6, 127, fnum::cu_hknight_smash7, [] (Ent) { qc::cu_ai_charge (7.0f); qc::cu_ai_melee (); }}, // $smash6
	{fnum::cu_hknight_smash7, 128, fnum::cu_hknight_smash8, [] (Ent) { qc::cu_ai_charge (12.0f); qc::cu_ai_melee (); }}, // $smash7
	{fnum::cu_hknight_smash8, 129, fnum::cu_hknight_smash9, [] (Ent) { qc::cu_ai_charge (2.0f); qc::cu_ai_melee (); }}, // $smash8
	{fnum::cu_hknight_smash9, 130, fnum::cu_hknight_smash10, [] (Ent) { qc::cu_ai_charge (3.0f); qc::cu_ai_melee (); }}, // $smash9
	{fnum::cu_hknight_smash10, 131, fnum::cu_hknight_smash11, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $smash10
	{fnum::cu_hknight_smash11, 132, fnum::cu_hknight_run1, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $smash11

	// copper/cu_m_hknight.qc:397
	{fnum::cu_hknight_watk1, 133, fnum::cu_hknight_watk2, [] (Ent) { qc::cu_ai_charge (2.0f); }}, // $w_attack1
	{fnum::cu_hknight_watk2, 134, fnum::cu_hknight_watk3, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $w_attack2
	{fnum::cu_hknight_watk3, 135, fnum::cu_hknight_watk4, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $w_attack3
	{fnum::cu_hknight_watk4, 136, fnum::cu_hknight_watk5, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $w_attack4
	{fnum::cu_hknight_watk5, 137, fnum::cu_hknight_watk6, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $w_attack5
	{fnum::cu_hknight_watk6, 138, fnum::cu_hknight_watk7, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $w_attack6
	{fnum::cu_hknight_watk7, 139, fnum::cu_hknight_watk8, [] (Ent) { qc::cu_ai_charge (1.0f); qc::cu_ai_melee (); }}, // $w_attack7
	{fnum::cu_hknight_watk8, 140, fnum::cu_hknight_watk9, [] (Ent) { qc::cu_ai_charge (4.0f); qc::cu_ai_melee (); }}, // $w_attack8
	{fnum::cu_hknight_watk9, 141, fnum::cu_hknight_watk10, [] (Ent) { qc::cu_ai_charge (5.0f); qc::cu_ai_melee (); }}, // $w_attack9
	{fnum::cu_hknight_watk10, 142, fnum::cu_hknight_watk11, [] (Ent) { qc::cu_ai_charge (3.0f); qc::cu_ai_melee (); }}, // $w_attack10
	{fnum::cu_hknight_watk11, 143, fnum::cu_hknight_watk12, [] (Ent) { qc::cu_ai_charge (2.0f); qc::cu_ai_melee (); }}, // $w_attack11
	{fnum::cu_hknight_watk12, 144, fnum::cu_hknight_watk13, [] (Ent) { qc::cu_ai_charge (2.0f); qc::cu_ai_melee (); }}, // $w_attack12
	{fnum::cu_hknight_watk13, 145, fnum::cu_hknight_watk14, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $w_attack13
	{fnum::cu_hknight_watk14, 146, fnum::cu_hknight_watk15, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $w_attack14
	{fnum::cu_hknight_watk15, 147, fnum::cu_hknight_watk16, [] (Ent) { qc::cu_ai_charge (0.0f); }}, // $w_attack15
	{fnum::cu_hknight_watk16, 148, fnum::cu_hknight_watk17, [] (Ent) { qc::cu_ai_charge (1.0f); }}, // $w_attack16
	{fnum::cu_hknight_watk17, 149, fnum::cu_hknight_watk18, [] (Ent) { qc::cu_ai_charge (1.0f); qc::cu_ai_melee (); }}, // $w_attack17
	{fnum::cu_hknight_watk18, 150, fnum::cu_hknight_watk19, [] (Ent) { qc::cu_ai_charge (3.0f); qc::cu_ai_melee (); }}, // $w_attack18
	{fnum::cu_hknight_watk19, 151, fnum::cu_hknight_watk20, [] (Ent) { qc::cu_ai_charge (4.0f); qc::cu_ai_melee (); }}, // $w_attack19
	{fnum::cu_hknight_watk20, 152, fnum::cu_hknight_watk21, [] (Ent) { qc::cu_ai_charge (6.0f); }}, // $w_attack20
	{fnum::cu_hknight_watk21, 153, fnum::cu_hknight_watk22, [] (Ent) { qc::cu_ai_charge (7.0f); }}, // $w_attack21
	{fnum::cu_hknight_watk22, 154, fnum::cu_hknight_run1, [] (Ent) { qc::cu_ai_charge (3.0f); }}, // $w_attack22
};
// clang-format on
extern const game::FrameTable cu_m_hknight_frames {frames_cu_m_hknight, (int)Q_COUNTOF (frames_cu_m_hknight)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_hkCheckCharge ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_hkCheckCharge ();
}
void cu_hkCheckContinueCharge ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_hkCheckContinueCharge ();
}
void cu_hknight_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_hknight_die (game::self ());
	QCPP_DONEG ();
}
void cu_hknight_bolt ()
{
	float* const qg = qcvm->globals;
	qc::cu_hknight_bolt (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_hknight_shot ()
{
	float* const qg = qcvm->globals;
	qc::cu_hknight_shot (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_hknight_shot2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_hknight_shot2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_hk_idle_sound ()
{
	float* const qg = qcvm->globals;
	qc::cu_hk_idle_sound (game::self ());
	QCPP_DONEG ();
}
void cu_hknight_pain_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_hknight_pain_go (game::self ());
	QCPP_DONEG ();
}
void cu_hknight_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_hknight_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_hknight_melee ()
{
	float* const qg = qcvm->globals;
	qc::cu_hknight_melee ();
	QCPP_DONEG ();
}
void cu_hknight_ranged ()
{
	float* const qg = qcvm->globals;
	qc::cu_hknight_ranged ();
	QCPP_DONEG ();
}
void cu_monster_hell_knight_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_hell_knight_spawn ();
	QCPP_DONEG ();
}
void cu_monster_hell_knight_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_hell_knight_spawner ();
	QCPP_DONEG ();
}
void cu_monster_hell_knight ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_hell_knight ();
	QCPP_DONEG ();
}
} // namespace qct
