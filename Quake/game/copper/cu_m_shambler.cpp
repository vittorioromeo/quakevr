// cu_m_shambler.cpp -- the game code of QuakeC's copper/cu_m_shambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_shambler.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_shambler.h"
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
constexpr int cu_sham_stand1 = 23019;
constexpr int cu_sham_stand2 = 23020;
constexpr int cu_sham_stand3 = 23021;
constexpr int cu_sham_stand4 = 23022;
constexpr int cu_sham_stand5 = 23023;
constexpr int cu_sham_stand6 = 23024;
constexpr int cu_sham_stand7 = 23025;
constexpr int cu_sham_stand8 = 23026;
constexpr int cu_sham_stand9 = 23027;
constexpr int cu_sham_stand10 = 23028;
constexpr int cu_sham_stand11 = 23029;
constexpr int cu_sham_stand12 = 23030;
constexpr int cu_sham_stand13 = 23031;
constexpr int cu_sham_stand14 = 23032;
constexpr int cu_sham_stand15 = 23033;
constexpr int cu_sham_stand16 = 23034;
constexpr int cu_sham_stand17 = 23035;
constexpr int cu_sham_walk1 = 23036;
constexpr int cu_sham_walk2 = 23037;
constexpr int cu_sham_walk3 = 23038;
constexpr int cu_sham_walk4 = 23039;
constexpr int cu_sham_walk5 = 23040;
constexpr int cu_sham_walk6 = 23041;
constexpr int cu_sham_walk7 = 23042;
constexpr int cu_sham_walk8 = 23043;
constexpr int cu_sham_walk9 = 23044;
constexpr int cu_sham_walk10 = 23045;
constexpr int cu_sham_walk11 = 23046;
constexpr int cu_sham_walk12 = 23047;
constexpr int cu_sham_run1 = 23048;
constexpr int cu_sham_run2 = 23049;
constexpr int cu_sham_run3 = 23050;
constexpr int cu_sham_run4 = 23051;
constexpr int cu_sham_run5 = 23052;
constexpr int cu_sham_run6 = 23053;
constexpr int cu_ShamSmash = 23054;
constexpr int cu_sham_smash1 = 23055;
constexpr int cu_sham_smash2 = 23056;
constexpr int cu_sham_smash3 = 23057;
constexpr int cu_sham_smash4 = 23058;
constexpr int cu_sham_smash5 = 23059;
constexpr int cu_sham_smash6 = 23060;
constexpr int cu_sham_smash7 = 23061;
constexpr int cu_sham_smash8 = 23062;
constexpr int cu_sham_smash9 = 23063;
constexpr int cu_sham_smash10 = 23064;
constexpr int cu_sham_smash11 = 23065;
constexpr int cu_sham_smash12 = 23066;
constexpr int cu_ShamClaw = 23067;
constexpr int cu_sham_swingl1 = 23068;
constexpr int cu_sham_swingl2 = 23069;
constexpr int cu_sham_swingl3 = 23070;
constexpr int cu_sham_swingl4 = 23071;
constexpr int cu_sham_swingl5 = 23072;
constexpr int cu_sham_swingl6 = 23073;
constexpr int cu_sham_swingl7 = 23074;
constexpr int cu_sham_swingl8 = 23075;
constexpr int cu_sham_swingl9 = 23076;
constexpr int cu_sham_swingr1 = 23077;
constexpr int cu_sham_swingr2 = 23078;
constexpr int cu_sham_swingr3 = 23079;
constexpr int cu_sham_swingr4 = 23080;
constexpr int cu_sham_swingr5 = 23081;
constexpr int cu_sham_swingr6 = 23082;
constexpr int cu_sham_swingr7 = 23083;
constexpr int cu_sham_swingr8 = 23084;
constexpr int cu_sham_swingr9 = 23085;
constexpr int cu_sham_melee = 23086;
constexpr int cu_CastLightning = 23087;
constexpr int cu_sham_spawn_effect = 23088;
constexpr int cu_sham_magic1 = 23089;
constexpr int cu_sham_magic2 = 23090;
constexpr int cu_sham_magic2nm = 23091;
constexpr int cu_sham_magic3 = 23092;
constexpr int cu_sham_magic4 = 23093;
constexpr int cu_sham_magic5 = 23094;
constexpr int cu_sham_magic6 = 23095;
constexpr int cu_sham_magic9 = 23096;
constexpr int cu_sham_magic10 = 23097;
constexpr int cu_sham_magic11n = 23098;
constexpr int cu_sham_magic12 = 23099;
constexpr int cu_sham_magic11 = 23100;
constexpr int cu_sham_pain1 = 23101;
constexpr int cu_sham_pain2 = 23102;
constexpr int cu_sham_pain3 = 23103;
constexpr int cu_sham_pain4 = 23104;
constexpr int cu_sham_pain5 = 23105;
constexpr int cu_sham_pain6 = 23106;
constexpr int cu_sham_pain = 23107;
constexpr int cu_ShamCheckAttack = 23108;
constexpr int cu_sham_death1 = 23109;
constexpr int cu_sham_death2 = 23110;
constexpr int cu_sham_death3 = 23111;
constexpr int cu_sham_death4 = 23112;
constexpr int cu_sham_death5 = 23113;
constexpr int cu_sham_death6 = 23114;
constexpr int cu_sham_death7 = 23115;
constexpr int cu_sham_death8 = 23116;
constexpr int cu_sham_death9 = 23117;
constexpr int cu_sham_death10 = 23118;
constexpr int cu_sham_death11 = 23119;
constexpr int cu_sham_die = 23120;
constexpr int cu_monster_shambler_spawn = 23121;
constexpr int cu_monster_shambler_spawner = 23122;
constexpr int cu_monster_shambler = 23123;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_s_light_mdl {55594}; // "progs/s_light.mdl"
constexpr game::StrImm progs_shambler_mdl {55478}; // "progs/shambler.mdl"
constexpr game::StrImm shambler_melee1_wav {55601}; // "shambler/melee1.wav"
constexpr game::StrImm shambler_melee2_wav {55602}; // "shambler/melee2.wav"
constexpr game::StrImm shambler_sattck1_wav {55596}; // "shambler/sattck1.wav"
constexpr game::StrImm shambler_sboom_wav {55597}; // "shambler/sboom.wav"
constexpr game::StrImm shambler_sdeath_wav {55598}; // "shambler/sdeath.wav"
constexpr game::StrImm shambler_shurt2_wav {55599}; // "shambler/shurt2.wav"
constexpr game::StrImm shambler_sidle_wav {55600}; // "shambler/sidle.wav"
constexpr game::StrImm shambler_smack_wav {55603}; // "shambler/smack.wav"
constexpr game::StrImm shambler_ssight_wav {53631}; // "shambler/ssight.wav"
constexpr game::StrImm was_smashed_by_a_shambler {76054}; // "was smashed by a Shambler"
constexpr game::StrImm zombie {55627}; // "zombie"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_shambler.qc:45
void cu_sham_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand1);
	// void() cu_sham_stand1 =[ $stand1, cu_sham_stand2 ] {cu_ai_stand();}
	game::self ().state (0.0f, G->cu_sham_stand2);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:46
void cu_sham_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand2);
	// void() cu_sham_stand2 =[ $stand2, cu_sham_stand3 ] {cu_ai_stand();}
	game::self ().state (1.0f, G->cu_sham_stand3);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:47
void cu_sham_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand3);
	// void() cu_sham_stand3 =[ $stand3, cu_sham_stand4 ] {cu_ai_stand();}
	game::self ().state (2.0f, G->cu_sham_stand4);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:48
void cu_sham_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand4);
	// void() cu_sham_stand4 =[ $stand4, cu_sham_stand5 ] {cu_ai_stand();}
	game::self ().state (3.0f, G->cu_sham_stand5);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:49
void cu_sham_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand5);
	// void() cu_sham_stand5 =[ $stand5, cu_sham_stand6 ] {cu_ai_stand();}
	game::self ().state (4.0f, G->cu_sham_stand6);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:50
void cu_sham_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand6);
	// void() cu_sham_stand6 =[ $stand6, cu_sham_stand7 ] {cu_ai_stand();}
	game::self ().state (5.0f, G->cu_sham_stand7);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:51
void cu_sham_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand7);
	// void() cu_sham_stand7 =[ $stand7, cu_sham_stand8 ] {cu_ai_stand();}
	game::self ().state (6.0f, G->cu_sham_stand8);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:52
void cu_sham_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand8);
	// void() cu_sham_stand8 =[ $stand8, cu_sham_stand9 ] {cu_ai_stand();}
	game::self ().state (7.0f, G->cu_sham_stand9);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:53
void cu_sham_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand9);
	// void() cu_sham_stand9 =[ $stand9, cu_sham_stand10] {cu_ai_stand();}
	game::self ().state (8.0f, G->cu_sham_stand10);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:54
void cu_sham_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand10);
	// void() cu_sham_stand10 =[ $stand10, cu_sham_stand11] {cu_ai_stand();}
	game::self ().state (9.0f, G->cu_sham_stand11);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:55
void cu_sham_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand11);
	// void() cu_sham_stand11 =[ $stand11, cu_sham_stand12] {cu_ai_stand();}
	game::self ().state (10.0f, G->cu_sham_stand12);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:56
void cu_sham_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand12);
	// void() cu_sham_stand12 =[ $stand12, cu_sham_stand13] {cu_ai_stand();}
	game::self ().state (11.0f, G->cu_sham_stand13);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:57
void cu_sham_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand13);
	// void() cu_sham_stand13 =[ $stand13, cu_sham_stand14] {cu_ai_stand();}
	game::self ().state (12.0f, G->cu_sham_stand14);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:58
void cu_sham_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand14);
	// void() cu_sham_stand14 =[ $stand14, cu_sham_stand15] {cu_ai_stand();}
	game::self ().state (13.0f, G->cu_sham_stand15);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:59
void cu_sham_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand15);
	// void() cu_sham_stand15 =[ $stand15, cu_sham_stand16] {cu_ai_stand();}
	game::self ().state (14.0f, G->cu_sham_stand16);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:60
void cu_sham_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand16);
	// void() cu_sham_stand16 =[ $stand16, cu_sham_stand17] {cu_ai_stand();}
	game::self ().state (15.0f, G->cu_sham_stand17);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:61
void cu_sham_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_stand17);
	// void() cu_sham_stand17 =[ $stand17, cu_sham_stand1 ] {cu_ai_stand();}
	game::self ().state (16.0f, G->cu_sham_stand1);
	qc::cu_ai_stand ();
}

// copper/cu_m_shambler.qc:63
void cu_sham_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk1);
	// void() cu_sham_walk1  =[      $walk1,        cu_sham_walk2 ] {cu_ai_walk(10);}
	game::self ().state (17.0f, G->cu_sham_walk2);
	qc::cu_ai_walk (10.0f);
}

// copper/cu_m_shambler.qc:64
void cu_sham_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk2);
	// void() cu_sham_walk2       =[      $walk2,        cu_sham_walk3 ] {cu_ai_walk(9);}
	game::self ().state (18.0f, G->cu_sham_walk3);
	qc::cu_ai_walk (9.0f);
}

// copper/cu_m_shambler.qc:65
void cu_sham_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk3);
	// void() cu_sham_walk3       =[      $walk3,        cu_sham_walk4 ] {cu_ai_walk(9);}
	game::self ().state (19.0f, G->cu_sham_walk4);
	qc::cu_ai_walk (9.0f);
}

// copper/cu_m_shambler.qc:66
void cu_sham_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk4);
	// void() cu_sham_walk4       =[      $walk4,        cu_sham_walk5 ] {cu_ai_walk(5);}
	game::self ().state (20.0f, G->cu_sham_walk5);
	qc::cu_ai_walk (5.0f);
}

// copper/cu_m_shambler.qc:67
void cu_sham_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk5);
	// void() cu_sham_walk5       =[      $walk5,        cu_sham_walk6 ] {cu_ai_walk(6);}
	game::self ().state (21.0f, G->cu_sham_walk6);
	qc::cu_ai_walk (6.0f);
}

// copper/cu_m_shambler.qc:68
void cu_sham_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk6);
	// void() cu_sham_walk6       =[      $walk6,        cu_sham_walk7 ] {cu_ai_walk(12);}
	game::self ().state (22.0f, G->cu_sham_walk7);
	qc::cu_ai_walk (12.0f);
}

// copper/cu_m_shambler.qc:69
void cu_sham_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk7);
	// void() cu_sham_walk7       =[      $walk7,        cu_sham_walk8 ] {cu_ai_walk(8);}
	game::self ().state (23.0f, G->cu_sham_walk8);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_shambler.qc:70
void cu_sham_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk8);
	// void() cu_sham_walk8       =[      $walk8,        cu_sham_walk9 ] {cu_ai_walk(3);}
	game::self ().state (24.0f, G->cu_sham_walk9);
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_shambler.qc:71
void cu_sham_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk9);
	// void() cu_sham_walk9       =[      $walk9,        cu_sham_walk10] {cu_ai_walk(13);}
	game::self ().state (25.0f, G->cu_sham_walk10);
	qc::cu_ai_walk (13.0f);
}

// copper/cu_m_shambler.qc:72
void cu_sham_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk10);
	// void() cu_sham_walk10      =[      $walk10,       cu_sham_walk11] {cu_ai_walk(9);}
	game::self ().state (26.0f, G->cu_sham_walk11);
	qc::cu_ai_walk (9.0f);
}

// copper/cu_m_shambler.qc:73
void cu_sham_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk11);
	// void() cu_sham_walk11      =[      $walk11,       cu_sham_walk12] {cu_ai_walk(7);}
	game::self ().state (27.0f, G->cu_sham_walk12);
	qc::cu_ai_walk (7.0f);
}

// copper/cu_m_shambler.qc:74
void cu_sham_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_walk12);
	bool t0;
	// void() cu_sham_walk12      =[      $walk12,       cu_sham_walk1 ] {cu_ai_walk(7);
	game::self ().state (28.0f, G->cu_sham_walk1);
	qc::cu_ai_walk (7.0f);
	// if (random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "shambler/sidle.wav", 1, cu_ATTN_IDLE);}
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_sidle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
}

// copper/cu_m_shambler.qc:78
void cu_sham_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_run1);
	// void() cu_sham_run1       =[      $run1,        cu_sham_run2      ] {cu_ai_run(20);}
	game::self ().state (29.0f, G->cu_sham_run2);
	qc::cu_ai_run (20.0f);
}

// copper/cu_m_shambler.qc:79
void cu_sham_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_run2);
	// void() cu_sham_run2       =[      $run2,        cu_sham_run3      ] {cu_ai_run(24);}
	game::self ().state (30.0f, G->cu_sham_run3);
	qc::cu_ai_run (24.0f);
}

// copper/cu_m_shambler.qc:80
void cu_sham_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_run3);
	// void() cu_sham_run3       =[      $run3,        cu_sham_run4      ] {cu_ai_run(20);}
	game::self ().state (31.0f, G->cu_sham_run4);
	qc::cu_ai_run (20.0f);
}

// copper/cu_m_shambler.qc:81
void cu_sham_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_run4);
	// void() cu_sham_run4       =[      $run4,        cu_sham_run5      ] {cu_ai_run(20);}
	game::self ().state (32.0f, G->cu_sham_run5);
	qc::cu_ai_run (20.0f);
}

// copper/cu_m_shambler.qc:82
void cu_sham_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_run5);
	// void() cu_sham_run5       =[      $run5,        cu_sham_run6      ] {cu_ai_run(24);}
	game::self ().state (33.0f, G->cu_sham_run6);
	qc::cu_ai_run (24.0f);
}

// copper/cu_m_shambler.qc:83
void cu_sham_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_run6);
	// void() cu_sham_run6       =[      $run6,        cu_sham_run1      ] {cu_ai_run(20);
	game::self ().state (34.0f, G->cu_sham_run1);
	qc::cu_ai_run (20.0f);
	// if (random() > 0.8 && time > self.cu_show_hostile)
	if (qbi::random () > 0.800000012f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "shambler/sidle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_sidle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_shambler.qc:89
void cu_ShamSmash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ShamSmash);
	float cu_ldmg;
	int t0;
	glm::vec3 cu_delta, v0;
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// cu_ai_charge(0);
	qc::cu_ai_charge (0.0f);
	// cu_delta = self.enemy.origin - self.origin;
	cu_delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if (vlen(cu_delta) > 100)
	t0 = QI (qbi::vlen (cu_delta) > 100.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if (!cu_CanDamage (self.enemy, self.origin))
	t0 = QI (qc::cu_CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), E (G->self)->origin));
	if (!t0)
	{
		// return;
		return;
	}
	// cu_ldmg = (random() + random() + random()) * 40;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	cu_ldmg = QF (t0) * 40.0f;
	// cu_T_Damage(self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, G->FL_CLIENT_);
	// sound (self, cu_CHAN_VOICE, "shambler/smack.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_smack_wav, 1.0f, G->TRUE_);
	// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_crandom() * 100 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::cu_crandom () * 100.0f);
	qc::cu_SpawnMeatSpray (v0, QF (t0) * G->v_right);
	// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_crandom() * 100 * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI (qc::cu_crandom () * 100.0f);
	qc::cu_SpawnMeatSpray (v0, QF (t0) * G->v_right);
	// }
}

// copper/cu_m_shambler.qc:112
void cu_sham_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash1);
	// void() cu_sham_smash1     =[      $smash1,       cu_sham_smash2    ] {
	game::self ().state (35.0f, G->cu_sham_smash2);
	// sound (self, cu_CHAN_VOICE, "shambler/melee1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_melee1_wav, 1.0f, G->TRUE_);
	// cu_ai_charge(2);
	qc::cu_ai_charge (2.0f);
	// }
}

// copper/cu_m_shambler.qc:116
void cu_sham_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash2);
	// void() cu_sham_smash2     =[      $smash2,       cu_sham_smash3    ] {cu_nmfast(); cu_ai_charge(6);}
	game::self ().state (36.0f, G->cu_sham_smash3);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (6.0f);
}

// copper/cu_m_shambler.qc:117
void cu_sham_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash3);
	// void() cu_sham_smash3     =[      $smash3,       cu_sham_smash4    ] {cu_nmfast(); cu_ai_charge(6);}
	game::self ().state (37.0f, G->cu_sham_smash4);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (6.0f);
}

// copper/cu_m_shambler.qc:118
void cu_sham_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash4);
	// void() cu_sham_smash4     =[      $smash4,       cu_sham_smash5    ] {cu_nmfast(); cu_ai_charge(5);}
	game::self ().state (38.0f, G->cu_sham_smash5);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (5.0f);
}

// copper/cu_m_shambler.qc:119
void cu_sham_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash5);
	// void() cu_sham_smash5     =[      $smash5,       cu_sham_smash6    ] {cu_nmfast(); cu_ai_charge(4);}
	game::self ().state (39.0f, G->cu_sham_smash6);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (4.0f);
}

// copper/cu_m_shambler.qc:120
void cu_sham_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash6);
	// void() cu_sham_smash6     =[      $smash6,       cu_sham_smash7    ] {cu_nmfast(); cu_ai_charge(1);}
	game::self ().state (40.0f, G->cu_sham_smash7);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (1.0f);
}

// copper/cu_m_shambler.qc:121
void cu_sham_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash7);
	// void() cu_sham_smash7     =[      $smash7,       cu_sham_smash8    ] {cu_nmfast(); cu_ai_charge(0);}
	game::self ().state (41.0f, G->cu_sham_smash8);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (0.0f);
}

// copper/cu_m_shambler.qc:122
void cu_sham_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash8);
	// void() cu_sham_smash8     =[      $smash8,       cu_sham_smash9    ] {cu_nmfast(); cu_ai_charge(0);}
	game::self ().state (42.0f, G->cu_sham_smash9);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (0.0f);
}

// copper/cu_m_shambler.qc:123
void cu_sham_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash9);
	// void() cu_sham_smash9     =[      $smash9,       cu_sham_smash10   ] {cu_nmfast(); cu_ai_charge(0);}
	game::self ().state (43.0f, G->cu_sham_smash10);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (0.0f);
}

// copper/cu_m_shambler.qc:124
void cu_sham_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash10);
	// void() cu_sham_smash10    =[      $smash10,      cu_sham_smash11   ] {cu_ShamSmash();}
	game::self ().state (44.0f, G->cu_sham_smash11);
	qc::cu_ShamSmash ();
}

// copper/cu_m_shambler.qc:125
void cu_sham_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash11);
	// void() cu_sham_smash11    =[      $smash11,      cu_sham_smash12   ] {cu_ai_charge(5);}
	game::self ().state (45.0f, G->cu_sham_smash12);
	qc::cu_ai_charge (5.0f);
}

// copper/cu_m_shambler.qc:126
void cu_sham_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_smash12);
	// void() cu_sham_smash12    =[      $smash12,      cu_sham_run1    ] {cu_ai_charge(4);}
	game::self ().state (46.0f, G->cu_sham_run1);
	qc::cu_ai_charge (4.0f);
}

// copper/cu_m_shambler.qc:129
void cu_ShamClaw (float cu_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ShamClaw);
	float cu_ldmg;
	int t0;
	glm::vec3 v0;
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if (cu_vdist(self.enemy.origin, self.origin) > 100)
	t0 = QI (qc::cu_vdist (E (E (G->self)->enemy)->origin, E (G->self)->origin) > 100.0f);
	if (t0)
	{
		// return;
		return;
	}
	// cu_ldmg = (random() + random() + random()) * 20;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	cu_ldmg = QF (t0) * 20.0f;
	// cu_T_Damage(self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, G->FL_CLIENT_);
	// sound (self, cu_CHAN_VOICE, "shambler/smack.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_smack_wav, 1.0f, G->TRUE_);
	// if (cu_side)
	if (cu_side != 0.0f)
	{
		// makevectors (self.angles);
		bi::makevectors (E (G->self)->angles);
		// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_side * v_right);
		v0 = E (G->self)->origin + (G->v_forward * 16.0f);
		qc::cu_SpawnMeatSpray (v0, cu_side * G->v_right);
	}
	// }
}

// copper/cu_m_shambler.qc:149
void cu_sham_swingl1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl1);
	// void() cu_sham_swingl1 =[      $swingl1,      cu_sham_swingl2   ] {
	game::self ().state (56.0f, G->cu_sham_swingl2);
	// sound (self, cu_CHAN_VOICE, "shambler/melee2.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_melee2_wav, 1.0f, G->TRUE_);
	// cu_ai_charge(5);
	qc::cu_ai_charge (5.0f);
	// }
}

// copper/cu_m_shambler.qc:153
void cu_sham_swingl2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl2);
	// void() cu_sham_swingl2 =[      $swingl2,      cu_sham_swingl3   ] {cu_nmfast(); cu_ai_charge(3);}
	game::self ().state (57.0f, G->cu_sham_swingl3);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (3.0f);
}

// copper/cu_m_shambler.qc:154
void cu_sham_swingl3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl3);
	// void() cu_sham_swingl3 =[      $swingl3,      cu_sham_swingl4   ] {cu_nmfast(); cu_ai_charge(7);}
	game::self ().state (58.0f, G->cu_sham_swingl4);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (7.0f);
}

// copper/cu_m_shambler.qc:155
void cu_sham_swingl4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl4);
	// void() cu_sham_swingl4 =[      $swingl4,      cu_sham_swingl5   ] {cu_nmfast(); cu_ai_charge(3);}
	game::self ().state (59.0f, G->cu_sham_swingl5);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (3.0f);
}

// copper/cu_m_shambler.qc:156
void cu_sham_swingl5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl5);
	// void() cu_sham_swingl5 =[      $swingl5,      cu_sham_swingl6   ] {cu_nmfast(); cu_ai_charge(7);}
	game::self ().state (60.0f, G->cu_sham_swingl6);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (7.0f);
}

// copper/cu_m_shambler.qc:157
void cu_sham_swingl6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl6);
	// void() cu_sham_swingl6 =[      $swingl6,      cu_sham_swingl7   ] {cu_nmfast(); cu_ai_charge(9);}
	game::self ().state (61.0f, G->cu_sham_swingl7);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (9.0f);
}

// copper/cu_m_shambler.qc:158
void cu_sham_swingl7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl7);
	// void() cu_sham_swingl7 =[      $swingl7,      cu_sham_swingl8   ] {cu_ai_charge(15); cu_ShamClaw(250);}
	game::self ().state (62.0f, G->cu_sham_swingl8);
	qc::cu_ai_charge (15.0f);
	qc::cu_ShamClaw (250.0f);
}

// copper/cu_m_shambler.qc:159
void cu_sham_swingl8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl8);
	// void() cu_sham_swingl8 =[      $swingl8,      cu_sham_swingl9   ] {cu_ai_charge(4);}
	game::self ().state (63.0f, G->cu_sham_swingl9);
	qc::cu_ai_charge (4.0f);
}

// copper/cu_m_shambler.qc:160
void cu_sham_swingl9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingl9);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	// void() cu_sham_swingl9 =[      $swingl9,      cu_sham_run1  ] {
	game::self ().state (64.0f, G->cu_sham_run1);
	// cu_ai_charge(8);
	qc::cu_ai_charge (8.0f);
	// if (random()<0.5 &&
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// cu_vdist(self.enemy.origin, self.origin) < 100 &&
		t1 = QI (qc::cu_vdist (E (E (G->self)->enemy)->origin, E (G->self)->origin) < 100.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// cu_CheckClearAttack())
		F (OFS_RETURN) = qc::cu_CheckClearAttack (game::self ());
	}
	if (t0 && F (OFS_RETURN))
	{
		// self.think = cu_sham_swingr1;
		game::self ().set (&qfields::think, G->cu_sham_swingr1);
	}
	// }
}

// copper/cu_m_shambler.qc:168
void cu_sham_swingr1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr1);
	// void() cu_sham_swingr1 =[      $swingr1,      cu_sham_swingr2   ] {
	game::self ().state (47.0f, G->cu_sham_swingr2);
	// sound (self, cu_CHAN_VOICE, "shambler/melee1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shambler_melee1_wav, 1.0f, G->TRUE_);
	// cu_ai_charge(1);
	qc::cu_ai_charge (1.0f);
	// }
}

// copper/cu_m_shambler.qc:172
void cu_sham_swingr2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr2);
	// void() cu_sham_swingr2 =[      $swingr2,      cu_sham_swingr3   ] {cu_nmfast(); cu_ai_charge(8);}
	game::self ().state (48.0f, G->cu_sham_swingr3);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (8.0f);
}

// copper/cu_m_shambler.qc:173
void cu_sham_swingr3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr3);
	// void() cu_sham_swingr3 =[      $swingr3,      cu_sham_swingr4   ] {cu_nmfast(); cu_ai_charge(14);}
	game::self ().state (49.0f, G->cu_sham_swingr4);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (14.0f);
}

// copper/cu_m_shambler.qc:174
void cu_sham_swingr4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr4);
	// void() cu_sham_swingr4 =[      $swingr4,      cu_sham_swingr5   ] {cu_nmfast(); cu_ai_charge(7);}
	game::self ().state (50.0f, G->cu_sham_swingr5);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (7.0f);
}

// copper/cu_m_shambler.qc:175
void cu_sham_swingr5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr5);
	// void() cu_sham_swingr5 =[      $swingr5,      cu_sham_swingr6   ] {cu_nmfast(); cu_ai_charge(3);}
	game::self ().state (51.0f, G->cu_sham_swingr6);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (3.0f);
}

// copper/cu_m_shambler.qc:176
void cu_sham_swingr6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr6);
	// void() cu_sham_swingr6 =[      $swingr6,      cu_sham_swingr7   ] {cu_nmfast(); cu_ai_charge(6);}
	game::self ().state (52.0f, G->cu_sham_swingr7);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (6.0f);
}

// copper/cu_m_shambler.qc:177
void cu_sham_swingr7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr7);
	// void() cu_sham_swingr7 =[      $swingr7,      cu_sham_swingr8   ] {cu_ai_charge(16); cu_ShamClaw(-250);}
	game::self ().state (53.0f, G->cu_sham_swingr8);
	qc::cu_ai_charge (16.0f);
	qc::cu_ShamClaw (-250.0f);
}

// copper/cu_m_shambler.qc:178
void cu_sham_swingr8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr8);
	// void() cu_sham_swingr8 =[      $swingr8,      cu_sham_swingr9   ] {cu_ai_charge(3);}
	game::self ().state (54.0f, G->cu_sham_swingr9);
	qc::cu_ai_charge (3.0f);
}

// copper/cu_m_shambler.qc:179
void cu_sham_swingr9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_swingr9);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// void() cu_sham_swingr9 =[      $swingr9,      cu_sham_run1  ] {
	game::self ().state (55.0f, G->cu_sham_run1);
	// cu_ai_charge(11);
	qc::cu_ai_charge (11.0f);
	// if (!self.deadflag && random()<0.5 &&
	t0 = !E (G->self)->deadflag;
	if (QI (t0))
	{
		t1 = qbi::random () < 0.5f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// cu_vdist(self.enemy.origin, self.origin) < 100 &&
		t1 = qc::cu_vdist (E (E (G->self)->enemy)->origin, E (G->self)->origin) < 100.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// cu_CheckClearAttack())
		F (OFS_RETURN) = qc::cu_CheckClearAttack (game::self ());
	}
	if (t0 && F (OFS_RETURN))
	{
		// self.think = cu_sham_swingl1;
		game::self ().set (&qfields::think, G->cu_sham_swingl1);
	}
	// }
}

// copper/cu_m_shambler.qc:188
void cu_sham_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_melee);
	float cu_chance;
	int t0;
	// if (self.enemy.cu_type == "zombie")
	if (QCPP_SEQ (E (E (G->self)->enemy)->cu_type, qstr::zombie))
	{
		// cu_sham_smash1(); // just fuck up a zombie and get on with life
		qc::cu_sham_smash1 ();
		// return;
		return;
	}
	// cu_chance = random();
	cu_chance = qbi::random ();
	// if (cu_chance < floor(self.lip) / 6.66) // step up by 15% every other melee
	t0 = QI (qbi::floor (E (G->self)->lip) / 6.65999985f);
	if (cu_chance < QF (t0))
	{
		// cu_sham_magic1();
		qc::cu_sham_magic1 (game::self ());
		// return;
		return;
	}
	// if (self.health > 575)
	if (E (G->self)->health > 575.0f)
	{
		// if (cu_chance > 0.2)
		if (cu_chance > 0.200000003f)
		{
			// cu_sham_smash1 ();
			qc::cu_sham_smash1 ();
			// else if (cu_chance > 0.1)
		}
		else if (cu_chance > 0.100000001f)
		{
			// cu_sham_swingr1 ();
			qc::cu_sham_swingr1 ();
			// else
			// cu_sham_swingl1 ();
		}
		else
		{
			qc::cu_sham_swingl1 ();
			// else
			// if (cu_chance > 0.6)
		}
	}
	else if (cu_chance > 0.600000024f)
	{
		// cu_sham_smash1 ();
		qc::cu_sham_smash1 ();
		// else if (cu_chance > 0.3)
	}
	else if (cu_chance > 0.300000012f)
	{
		// cu_sham_swingr1 ();
		qc::cu_sham_swingr1 ();
		// else
		// cu_sham_swingl1 ();
	}
	else
	{
		qc::cu_sham_swingl1 ();
		// self.lip += 0.5;
	}
	game::self ().set (&qfields::lip, E (G->self)->lip + 0.5f);
	// }
}

// copper/cu_m_shambler.qc:233
void cu_CastLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CastLightning);
	float t2;
	int t3;
	glm::vec3 cu_org, cu_dir, v0;
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// cu_org = self.origin + '0 0 40';
	cu_org = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 40.0f);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// if (cu_has_invis(self.enemy) && (time > self.cu_dmgtime + 1))
	t2 = qc::cu_has_invis (Ent (QI (E (G->self)->enemy.bits ())));
	t3 = QI (t2 != 0.0f);
	if (t3)
	{
		t3 = QI (G->time > (E (G->self)->cu_dmgtime + 1.0f));
	}
	if (t2 && QF (t3))
	{
		// cu_dir = v_forward;
		cu_dir = G->v_forward;
		// else
		// cu_ai_face();
	}
	else
	{
		qc::cu_ai_face (game::self ());
		// cu_dir = cu_enemy_vispos() + '0 0 16' - cu_org;
		v0 = qc::cu_enemy_vispos (game::self ()) + glm::vec3 (0.0f, 0.0f, 16.0f);
		cu_dir = v0 - cu_org;
		// cu_dir = normalize (cu_dir);
		cu_dir = qbi::normalize (cu_dir);
		// if (cu_angledif(self.ideal_yaw, self.angles_y) > 80) // no ass lightning
		t2 = qc::cu_angledif (E (G->self)->ideal_yaw, E (G->self)->angles.y) > 80.0f;
		if (QI (t2))
		{
			// cu_dir_x = v_forward_x;
			cu_dir.x = G->v_forward.x;
			// cu_dir_y = v_forward_y;
			cu_dir.y = G->v_forward.y;
			// cu_dir = normalize(cu_dir);
			cu_dir = qbi::normalize (cu_dir);
		}
		// cu_traceline2(cu_org, self.origin + cu_dir * cu_SHAM_LIGHTNING_RANGE, self, cu_TRACE_NOMONSTERS);
	}
	qc::cu_traceline2 (cu_org, E (G->self)->origin + (cu_dir * G->ad_CG_DCAPTAIN), G->self, G->TRUE_);
	// cu_ClearMultiDamage();
	qc::cu_ClearMultiDamage ();
	// cu_LightningBeam (cu_org, trace_endpos, self, 10);
	qc::cu_LightningBeam (game::self (), cu_org, G->trace_endpos, G->self, 10.0f);
	// cu_ApplyMultiDamage();
	qc::cu_ApplyMultiDamage (0.0f);
	// }
}

// copper/cu_m_shambler.qc:267
void cu_sham_spawn_effect (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_spawn_effect);
	int cu_o;
	// self.cu_buddy = spawn();
	self.set (&qfields::cu_buddy, bi::spawn ());
	// cu_o = self.cu_buddy;
	cu_o = self->cu_buddy.ofs ();
	// setmodel (cu_o, "progs/s_light.mdl");
	bi::setmodel (Ent (cu_o), qstr::progs_s_light_mdl);
	// setorigin (cu_o, self.origin);
	bi::setorigin (Ent (cu_o), self->origin);
	// cu_o.angles = self.angles;
	Ent (cu_o).set (&qfields::angles, self->angles);
	// cu_o.nextthink = time + 0.7;
	Ent (cu_o).set (&qfields::nextthink, G->time + 0.699999988f);
	// cu_o.think = cu_SUB_Remove;
	Ent (cu_o).set (&qfields::think, G->cu_SUB_Remove);
	// }
}

// copper/cu_m_shambler.qc:279
void cu_sham_magic1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic1);
	// void() cu_sham_magic1     =[      $magic1,       cu_sham_magic2    ] {cu_ai_face();
	self.state (65.0f, G->cu_sham_magic2);
	qc::cu_ai_face (self);
	// sound (self, cu_CHAN_WEAPON, "shambler/sattck1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::shambler_sattck1_wav, 1.0f, G->TRUE_);
	// self.lip = 0;
	self.set (&qfields::lip, 0.0f);
	// }
}

// copper/cu_m_shambler.qc:283
void cu_sham_magic2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic2);
	// void() cu_sham_magic2     =[      $magic2,       cu_sham_magic3    ] {cu_ai_face();}
	self.state (66.0f, G->cu_sham_magic3);
	qc::cu_ai_face (self);
}

// copper/cu_m_shambler.qc:284
void cu_sham_magic2nm ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic2nm);
	// void() cu_sham_magic2nm     =[      $magic2,       cu_sham_magic3    ]
	game::self ().state (66.0f, G->cu_sham_magic3);
	// if (cu_range(self.enemy) == cu_RANGE_MELEE)
	F (OFS_RETURN) = qc::cu_range (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// cu_sham_melee();
		qc::cu_sham_melee ();
		// return;
		return;
	}
	// sound (self, cu_CHAN_WEAPON, "shambler/sattck1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::shambler_sattck1_wav, 1.0f, G->TRUE_);
	// cu_ai_face();
	qc::cu_ai_face (game::self ());
	// }
}

// copper/cu_m_shambler.qc:294
void cu_sham_magic3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic3);
	// void() cu_sham_magic3     =[      $magic3,       cu_sham_magic4    ] {cu_ai_face();
	self.state (67.0f, G->cu_sham_magic4);
	qc::cu_ai_face (self);
	// self.nextthink = self.nextthink + 0.2;
	self.set (&qfields::nextthink, self->nextthink + 0.200000003f);
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// cu_ai_face();
	qc::cu_ai_face (self);
	// cu_sham_spawn_effect();
	qc::cu_sham_spawn_effect (self);
	// }
}

// copper/cu_m_shambler.qc:300
void cu_sham_magic4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic4);
	// void() cu_sham_magic4     =[      $magic4,       cu_sham_magic5    ]
	self.state (68.0f, G->cu_sham_magic5);
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.cu_buddy.frame = 1;
	self->cu_buddy.set (&qfields::frame, 1.0f);
	// }
}

// copper/cu_m_shambler.qc:305
void cu_sham_magic5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic5);
	// void() cu_sham_magic5     =[      $magic5,       cu_sham_magic6    ]
	self.state (69.0f, G->cu_sham_magic6);
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.cu_buddy.frame = 2;
	self->cu_buddy.set (&qfields::frame, 2.0f);
	// }
}

// copper/cu_m_shambler.qc:310
void cu_sham_magic6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic6);
	// void() cu_sham_magic6     =[      $magic6,       cu_sham_magic9    ]
	game::self ().state (70.0f, G->cu_sham_magic9);
	// remove (self.cu_buddy);
	bi::remove (Ent (QI (E (G->self)->cu_buddy.bits ())));
	// sound (self, cu_CHAN_WEAPON, "shambler/sboom.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::shambler_sboom_wav, 1.0f, G->TRUE_);
	// cu_CastLightning();
	qc::cu_CastLightning ();
	// }
}

// copper/cu_m_shambler.qc:316
void cu_sham_magic9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic9);
	// void() cu_sham_magic9     =[      $magic9,       cu_sham_magic10   ]{ cu_CastLightning();}
	game::self ().state (73.0f, G->cu_sham_magic10);
	qc::cu_CastLightning ();
}

// copper/cu_m_shambler.qc:317
void cu_sham_magic10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic10);
	float t0;
	glm::vec3 v0;
	// void() cu_sham_magic10    =[      $magic10,      cu_sham_magic11n   ]{ cu_CastLightning();
	game::self ().state (74.0f, G->cu_sham_magic11n);
	qc::cu_CastLightning ();
	// if (vlen(self.origin - cu_enemy_vispos()) < cu_SHAM_LIGHTNING_RANGE)
	v0 = E (G->self)->origin;
	F (OFS_RETURN) = qbi::vlen (v0 - qc::cu_enemy_vispos (game::self ()));
	if (F (OFS_RETURN) < G->ad_CG_DCAPTAIN)
	{
		// cu_ai_check_refire(cu_sham_magic2nm);
		qc::cu_ai_check_refire (game::self (), G->cu_sham_magic2nm);
	}
	// cu_ai_attack_finished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::cu_ai_attack_finished (game::self (), 1.0f + t0);
	// }
}

// copper/cu_m_shambler.qc:322
void cu_sham_magic11n ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic11n);
	// void() cu_sham_magic11n    =[      $magic11,      cu_sham_magic12   ] {}
	game::self ().state (75.0f, G->cu_sham_magic12);
}

// copper/cu_m_shambler.qc:323
void cu_sham_magic12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic12);
	// void() cu_sham_magic12    =[      $magic12,      cu_sham_run1    ] {}
	game::self ().state (76.0f, G->cu_sham_run1);
}

// copper/cu_m_shambler.qc:328
void cu_sham_magic11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_magic11);
	// void() cu_sham_magic11    =[      $magic11,      cu_sham_magic12   ]{ if (cu_skill >= 3) cu_CastLightning(); }
	game::self ().state (75.0f, G->cu_sham_magic12);
	if (G->cu_skill >= 3.0f)
	{
		qc::cu_CastLightning ();
	}
}

// copper/cu_m_shambler.qc:331
void cu_sham_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_pain1);
	// void() cu_sham_pain1       =[      $pain1, cu_sham_pain2      ] {}
	game::self ().state (77.0f, G->cu_sham_pain2);
}

// copper/cu_m_shambler.qc:332
void cu_sham_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_pain2);
	// void() cu_sham_pain2       =[      $pain2, cu_sham_pain3      ] {}
	game::self ().state (78.0f, G->cu_sham_pain3);
}

// copper/cu_m_shambler.qc:333
void cu_sham_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_pain3);
	// void() cu_sham_pain3       =[      $pain3, cu_sham_pain4      ] {}
	game::self ().state (79.0f, G->cu_sham_pain4);
}

// copper/cu_m_shambler.qc:334
void cu_sham_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_pain4);
	// void() cu_sham_pain4       =[      $pain4, cu_sham_pain5      ] {}
	game::self ().state (80.0f, G->cu_sham_pain5);
}

// copper/cu_m_shambler.qc:335
void cu_sham_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_pain5);
	// void() cu_sham_pain5       =[      $pain5, cu_sham_pain6      ] {}
	game::self ().state (81.0f, G->cu_sham_pain6);
}

// copper/cu_m_shambler.qc:336
void cu_sham_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_pain6);
	// void() cu_sham_pain6       =[      $pain6, cu_sham_run1      ] {}
	game::self ().state (82.0f, G->cu_sham_run1);
}

// copper/cu_m_shambler.qc:340
void cu_sham_pain (Ent self, Ent, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_pain);
	float t0;
	// if (self.health <= 0) return;
	if (self->health <= 0.0f)
	{
		return;
	}
	// if (self.cu_pain_finished > time) return;
	if (self->cu_pain_finished > G->time)
	{
		return;
	}
	// if (random()*400 > cu_damage) return;  // didn't flinch
	t0 = qbi::random () * 400.0f;
	if (t0 > cu_damage)
	{
		return;
	}
	// sound (self, cu_CHAN_VOICE, "shambler/shurt2.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_shurt2_wav, 1.0f, G->TRUE_);
	// cu_PainFinished(2);
	qc::cu_PainFinished (self, 2.0f);
	// cu_sham_pain1 ();
	qc::cu_sham_pain1 ();
	// }
}

// copper/cu_m_shambler.qc:362
float cu_ShamCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ShamCheckAttack);
	float t0;
	glm::vec3 v0;
	// if (cu_enemy_range == cu_RANGE_MELEE && cu_CheckClearAttack() && cu_z_overlap(self.enemy))
	t0 = G->cu_enemy_range == G->cVR_OffHand && qc::cu_CheckClearAttack (game::self ());
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::cu_z_overlap (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (t0 && F (OFS_RETURN))
	{
		// if (cu_vdist(self.origin, self.enemy.origin) > 95)
		t0 = qc::cu_vdist (E (G->self)->origin, E (E (G->self)->enemy)->origin) > 95.0f;
		if (QI (t0))
		{
			// if (cu_ai_charge(1))
			t0 = qc::cu_ai_charge (1.0f) != 0.0f;
			if (!QI (t0))
				goto s817796;
			// self.cu_attack_state = cu_AS_MELEE;
			game::self ().set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return cu_TRUE;
			return G->TRUE_;
		}
		// self.cu_attack_state = cu_AS_MELEE;
		game::self ().set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (time < self.cu_attack_finished)
s817796:
	if (G->time < E (G->self)->cu_attack_finished)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_enemy_vis)
	if (!QI (G->cu_enemy_vis))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_has_invis(self.enemy))
	t0 = qc::cu_has_invis (Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		// if (random() < 0.1)
		t0 = qbi::random () < 0.100000001f;
		if (QI (t0))
		{
			// self.cu_attack_state = cu_AS_MELEE;
			game::self ().set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return cu_TRUE;
			return G->TRUE_;
		}
		// if (!cu_CheckClearAttack()) return cu_FALSE;
	}
	t0 = qc::cu_CheckClearAttack (game::self ());
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if (vlen(self.origin - cu_enemy_vispos()) > cu_SHAM_LIGHTNING_RANGE)
	v0 = E (G->self)->origin;
	F (OFS_RETURN) = qbi::vlen (v0 - qc::cu_enemy_vispos (game::self ()));
	if (F (OFS_RETURN) > G->ad_CG_DCAPTAIN)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// self.cu_attack_state = cu_AS_MISSILE;
	game::self ().set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_shambler.qc:414
void cu_sham_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death1);
	// void() cu_sham_death1      =[      $death1,       cu_sham_death2     ] {}
	game::self ().state (83.0f, G->cu_sham_death2);
}

// copper/cu_m_shambler.qc:415
void cu_sham_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death2);
	// void() cu_sham_death2      =[      $death2,       cu_sham_death3     ] {}
	game::self ().state (84.0f, G->cu_sham_death3);
}

// copper/cu_m_shambler.qc:416
void cu_sham_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death3);
	// void() cu_sham_death3      =[      $death3,       cu_sham_death4     ] {}
	game::self ().state (85.0f, G->cu_sham_death4);
}

// copper/cu_m_shambler.qc:417
void cu_sham_death4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death4);
	// void() cu_sham_death4      =[      $death4,       cu_sham_death5     ] {self.solid = cu_SOLID_NOT;}
	self.state (86.0f, G->cu_sham_death5);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_shambler.qc:418
void cu_sham_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death5);
	// void() cu_sham_death5      =[      $death5,       cu_sham_death6     ] {}
	game::self ().state (87.0f, G->cu_sham_death6);
}

// copper/cu_m_shambler.qc:419
void cu_sham_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death6);
	// void() cu_sham_death6      =[      $death6,       cu_sham_death7     ] {}
	game::self ().state (88.0f, G->cu_sham_death7);
}

// copper/cu_m_shambler.qc:420
void cu_sham_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death7);
	// void() cu_sham_death7      =[      $death7,       cu_sham_death8     ] {}
	game::self ().state (89.0f, G->cu_sham_death8);
}

// copper/cu_m_shambler.qc:421
void cu_sham_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death8);
	// void() cu_sham_death8      =[      $death8,       cu_sham_death9     ] {}
	game::self ().state (90.0f, G->cu_sham_death9);
}

// copper/cu_m_shambler.qc:422
void cu_sham_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death9);
	// void() cu_sham_death9      =[      $death9,       cu_sham_death10    ] {}
	game::self ().state (91.0f, G->cu_sham_death10);
}

// copper/cu_m_shambler.qc:423
void cu_sham_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death10);
	// void() cu_sham_death10     =[      $death10,      cu_sham_death11    ] {}
	game::self ().state (92.0f, G->cu_sham_death11);
}

// copper/cu_m_shambler.qc:424
void cu_sham_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_death11);
	// void() cu_sham_death11     =[      $death11,      cu_SUB_Null    ] {}
	game::self ().state (93.0f, G->cu_SUB_Null);
}

// copper/cu_m_shambler.qc:427
void cu_sham_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sham_die);
	// if (self.health < -60)
	if (self->health < -60.0f)
	{
		// cu_Gib ("progs/h_shams.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_shams_mdl, self->health);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "shambler/sdeath.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_sdeath_wav, 1.0f, G->TRUE_);
	// cu_sham_death1 ();
	qc::cu_sham_death1 ();
	// }
}

// copper/cu_m_shambler.qc:444
void cu_monster_shambler_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_shambler_spawn);
	// self.classname = "monster_shambler";
	game::self ().set (&qfields::classname, qstr::monster_shambler);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/shambler.mdl");
	bi::setmodel (G->self, qstr::progs_shambler_mdl);
	// setsize (self, cu_VEC_HULL2_MIN, cu_VEC_HULL2_MAX);
	bi::setsize (G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self.cu_th_stand = cu_sham_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_sham_stand1);
	// self.cu_th_walk = cu_sham_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_sham_walk1);
	// self.cu_th_run = cu_sham_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_sham_run1);
	// self.cu_th_die = cu_sham_die;
	game::self ().set (&qfields::cu_th_die, G->cu_sham_die);
	// self.cu_th_melee = cu_sham_melee;
	game::self ().set (&qfields::cu_th_melee, G->cu_sham_melee);
	// self.cu_th_missile = cu_sham_magic1;
	game::self ().set (&qfields::cu_th_missile, G->cu_sham_magic1);
	// self.cu_th_pain = cu_sham_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_sham_pain);
	// self.cu_th_checkattack = cu_ShamCheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_ShamCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was smashed by a Shambler";
		game::self ().set (&qfields::deathtype, qstr::was_smashed_by_a_shambler);
	}
	// cu_nmspeed(0.08);
	qc::cu_nmspeed (game::self (), 0.0799999982f);
	// cu_walkmonster_start();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_shambler.qc:470
void cu_monster_shambler_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_shambler_spawner);
	// void() cu_monster_shambler_spawner = {cu_mon_spawner_use(cu_monster_shambler_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_shambler_spawn);
}

/*cu:QUAKED monster_shambler (1 0 0) (-32 -32 -24) (32 32 64) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Shambler, 600 health points.  Rockets only have half damage when hitting the Shambler.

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
// copper/cu_m_shambler.qc:492
void cu_monster_shambler ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_shambler);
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
	// precache_model ("progs/shambler.mdl");
	bi::precache_model (qstr::progs_shambler_mdl);
	// precache_model ("progs/s_light.mdl");
	bi::precache_model (qstr::progs_s_light_mdl);
	// precache_model ("progs/h_shams.mdl");
	bi::precache_model (qstr::progs_h_shams_mdl);
	// precache_model ("progs/bolt.mdl");
	bi::precache_model (qstr::progs_bolt_mdl);
	// precache_sound ("shambler/sattck1.wav");
	bi::precache_sound (qstr::shambler_sattck1_wav);
	// precache_sound ("shambler/sboom.wav");
	bi::precache_sound (qstr::shambler_sboom_wav);
	// precache_sound ("shambler/sdeath.wav");
	bi::precache_sound (qstr::shambler_sdeath_wav);
	// precache_sound ("shambler/shurt2.wav");
	bi::precache_sound (qstr::shambler_shurt2_wav);
	// precache_sound ("shambler/sidle.wav");
	bi::precache_sound (qstr::shambler_sidle_wav);
	// precache_sound ("shambler/ssight.wav");
	bi::precache_sound (qstr::shambler_ssight_wav);
	// precache_sound ("shambler/melee1.wav");
	bi::precache_sound (qstr::shambler_melee1_wav);
	// precache_sound ("shambler/melee2.wav");
	bi::precache_sound (qstr::shambler_melee2_wav);
	// precache_sound ("shambler/smack.wav");
	bi::precache_sound (qstr::shambler_smack_wav);
	// self.health = 600;
	game::self ().set (&qfields::health, 600.0f);
	// setsize (self, cu_VEC_HULL2_MIN, cu_VEC_HULL2_MAX);
	bi::setsize (G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// if ( cu_monster_spawnsetup( cu_monster_shambler_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_shambler_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_shambler_spawn();
	qc::cu_monster_shambler_spawn ();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_sham_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand1 ();
	QCPP_DONEG ();
}
void cu_sham_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand2 ();
	QCPP_DONEG ();
}
void cu_sham_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand3 ();
	QCPP_DONEG ();
}
void cu_sham_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand4 ();
	QCPP_DONEG ();
}
void cu_sham_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand5 ();
	QCPP_DONEG ();
}
void cu_sham_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand6 ();
	QCPP_DONEG ();
}
void cu_sham_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand7 ();
	QCPP_DONEG ();
}
void cu_sham_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand8 ();
	QCPP_DONEG ();
}
void cu_sham_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand9 ();
	QCPP_DONEG ();
}
void cu_sham_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand10 ();
	QCPP_DONEG ();
}
void cu_sham_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand11 ();
	QCPP_DONEG ();
}
void cu_sham_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand12 ();
	QCPP_DONEG ();
}
void cu_sham_stand13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand13 ();
	QCPP_DONEG ();
}
void cu_sham_stand14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand14 ();
	QCPP_DONEG ();
}
void cu_sham_stand15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand15 ();
	QCPP_DONEG ();
}
void cu_sham_stand16 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand16 ();
	QCPP_DONEG ();
}
void cu_sham_stand17 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_stand17 ();
	QCPP_DONEG ();
}
void cu_sham_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk1 ();
	QCPP_DONEG ();
}
void cu_sham_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk2 ();
	QCPP_DONEG ();
}
void cu_sham_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk3 ();
	QCPP_DONEG ();
}
void cu_sham_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk4 ();
	QCPP_DONEG ();
}
void cu_sham_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk5 ();
	QCPP_DONEG ();
}
void cu_sham_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk6 ();
	QCPP_DONEG ();
}
void cu_sham_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk7 ();
	QCPP_DONEG ();
}
void cu_sham_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk8 ();
	QCPP_DONEG ();
}
void cu_sham_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk9 ();
	QCPP_DONEG ();
}
void cu_sham_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk10 ();
	QCPP_DONEG ();
}
void cu_sham_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk11 ();
	QCPP_DONEG ();
}
void cu_sham_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_walk12 ();
	QCPP_DONEG ();
}
void cu_sham_run1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_run1 ();
	QCPP_DONEG ();
}
void cu_sham_run2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_run2 ();
	QCPP_DONEG ();
}
void cu_sham_run3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_run3 ();
	QCPP_DONEG ();
}
void cu_sham_run4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_run4 ();
	QCPP_DONEG ();
}
void cu_sham_run5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_run5 ();
	QCPP_DONEG ();
}
void cu_sham_run6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_run6 ();
	QCPP_DONEG ();
}
void cu_ShamSmash ()
{
	float* const qg = qcvm->globals;
	qc::cu_ShamSmash ();
	QCPP_DONEG ();
}
void cu_sham_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash1 ();
	QCPP_DONEG ();
}
void cu_sham_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash2 ();
	QCPP_DONEG ();
}
void cu_sham_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash3 ();
	QCPP_DONEG ();
}
void cu_sham_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash4 ();
	QCPP_DONEG ();
}
void cu_sham_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash5 ();
	QCPP_DONEG ();
}
void cu_sham_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash6 ();
	QCPP_DONEG ();
}
void cu_sham_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash7 ();
	QCPP_DONEG ();
}
void cu_sham_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash8 ();
	QCPP_DONEG ();
}
void cu_sham_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash9 ();
	QCPP_DONEG ();
}
void cu_sham_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash10 ();
	QCPP_DONEG ();
}
void cu_sham_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash11 ();
	QCPP_DONEG ();
}
void cu_sham_smash12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_smash12 ();
	QCPP_DONEG ();
}
void cu_ShamClaw ()
{
	float* const qg = qcvm->globals;
	qc::cu_ShamClaw (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_sham_swingl1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl1 ();
	QCPP_DONEG ();
}
void cu_sham_swingl2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl2 ();
	QCPP_DONEG ();
}
void cu_sham_swingl3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl3 ();
	QCPP_DONEG ();
}
void cu_sham_swingl4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl4 ();
	QCPP_DONEG ();
}
void cu_sham_swingl5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl5 ();
	QCPP_DONEG ();
}
void cu_sham_swingl6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl6 ();
	QCPP_DONEG ();
}
void cu_sham_swingl7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl7 ();
	QCPP_DONEG ();
}
void cu_sham_swingl8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl8 ();
	QCPP_DONEG ();
}
void cu_sham_swingl9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingl9 ();
	QCPP_DONEG ();
}
void cu_sham_swingr1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr1 ();
	QCPP_DONEG ();
}
void cu_sham_swingr2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr2 ();
	QCPP_DONEG ();
}
void cu_sham_swingr3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr3 ();
	QCPP_DONEG ();
}
void cu_sham_swingr4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr4 ();
	QCPP_DONEG ();
}
void cu_sham_swingr5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr5 ();
	QCPP_DONEG ();
}
void cu_sham_swingr6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr6 ();
	QCPP_DONEG ();
}
void cu_sham_swingr7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr7 ();
	QCPP_DONEG ();
}
void cu_sham_swingr8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr8 ();
	QCPP_DONEG ();
}
void cu_sham_swingr9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_swingr9 ();
	QCPP_DONEG ();
}
void cu_sham_melee ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_melee ();
	QCPP_DONEG ();
}
void cu_CastLightning ()
{
	float* const qg = qcvm->globals;
	qc::cu_CastLightning ();
	QCPP_DONEG ();
}
void cu_sham_spawn_effect ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_spawn_effect (game::self ());
	QCPP_DONEG ();
}
void cu_sham_magic1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic1 (game::self ());
	QCPP_DONEG ();
}
void cu_sham_magic2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic2 (game::self ());
	QCPP_DONEG ();
}
void cu_sham_magic2nm ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic2nm ();
	QCPP_DONEG ();
}
void cu_sham_magic3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic3 (game::self ());
	QCPP_DONEG ();
}
void cu_sham_magic4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic4 (game::self ());
	QCPP_DONEG ();
}
void cu_sham_magic5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic5 (game::self ());
	QCPP_DONEG ();
}
void cu_sham_magic6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic6 ();
	QCPP_DONEG ();
}
void cu_sham_magic9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic9 ();
	QCPP_DONEG ();
}
void cu_sham_magic10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic10 ();
	QCPP_DONEG ();
}
void cu_sham_magic11n ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic11n ();
	QCPP_DONEG ();
}
void cu_sham_magic12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic12 ();
	QCPP_DONEG ();
}
void cu_sham_magic11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_magic11 ();
	QCPP_DONEG ();
}
void cu_sham_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_pain1 ();
	QCPP_DONEG ();
}
void cu_sham_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_pain2 ();
	QCPP_DONEG ();
}
void cu_sham_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_pain3 ();
	QCPP_DONEG ();
}
void cu_sham_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_pain4 ();
	QCPP_DONEG ();
}
void cu_sham_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_pain5 ();
	QCPP_DONEG ();
}
void cu_sham_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_pain6 ();
	QCPP_DONEG ();
}
void cu_sham_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_ShamCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ShamCheckAttack ();
}
void cu_sham_death1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death1 ();
	QCPP_DONEG ();
}
void cu_sham_death2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death2 ();
	QCPP_DONEG ();
}
void cu_sham_death3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death3 ();
	QCPP_DONEG ();
}
void cu_sham_death4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death4 (game::self ());
	QCPP_DONEG ();
}
void cu_sham_death5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death5 ();
	QCPP_DONEG ();
}
void cu_sham_death6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death6 ();
	QCPP_DONEG ();
}
void cu_sham_death7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death7 ();
	QCPP_DONEG ();
}
void cu_sham_death8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death8 ();
	QCPP_DONEG ();
}
void cu_sham_death9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death9 ();
	QCPP_DONEG ();
}
void cu_sham_death10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death10 ();
	QCPP_DONEG ();
}
void cu_sham_death11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_death11 ();
	QCPP_DONEG ();
}
void cu_sham_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_sham_die (game::self ());
	QCPP_DONEG ();
}
void cu_monster_shambler_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_shambler_spawn ();
	QCPP_DONEG ();
}
void cu_monster_shambler_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_shambler_spawner ();
	QCPP_DONEG ();
}
void cu_monster_shambler ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_shambler ();
	QCPP_DONEG ();
}
} // namespace qct
