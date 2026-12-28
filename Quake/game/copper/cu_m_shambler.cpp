// cu_m_shambler.cpp -- the game code of QuakeC's copper/cu_m_shambler.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
constexpr int cu_SUB_Null = 21828;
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

// copper/cu_m_shambler.qc:74
static void cu_sham_walk12_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_walk12      =[      $walk12,       cu_sham_walk1 ] {cu_ai_walk(7);
	bool t0;
	qc::cu_ai_walk (7.0f);
	// if (random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "shambler/sidle.wav", 1, cu_ATTN_IDLE);}
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_sidle_wav, 1.0f, qk::ATTN_IDLE);
	}
}

// copper/cu_m_shambler.qc:83
static void cu_sham_run6_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_run6       =[      $run6,        cu_sham_run1      ] {cu_ai_run(20);
	qc::cu_ai_run (20.0f);
	// if (random() > 0.8 && time > self.cu_show_hostile)
	if (qbi::random () > 0.800000012f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "shambler/sidle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_sidle_wav, 1.0f, qk::ATTN_IDLE);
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
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, qk::cu_DMGTYPE_MELEE);
	// sound (self, cu_CHAN_VOICE, "shambler/smack.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_smack_wav, 1.0f, qk::ATTN_NORM);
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
static void cu_sham_smash1_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_smash1     =[      $smash1,       cu_sham_smash2    ] {
	// sound (self, cu_CHAN_VOICE, "shambler/melee1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_melee1_wav, 1.0f, qk::ATTN_NORM);
	// cu_ai_charge(2);
	qc::cu_ai_charge (2.0f);
	// }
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
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, qk::cu_DMGTYPE_MELEE);
	// sound (self, cu_CHAN_VOICE, "shambler/smack.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_smack_wav, 1.0f, qk::ATTN_NORM);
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
static void cu_sham_swingl1_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_swingl1 =[      $swingl1,      cu_sham_swingl2   ] {
	// sound (self, cu_CHAN_VOICE, "shambler/melee2.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_melee2_wav, 1.0f, qk::ATTN_NORM);
	// cu_ai_charge(5);
	qc::cu_ai_charge (5.0f);
	// }
}

// copper/cu_m_shambler.qc:160
static void cu_sham_swingl9_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_swingl9 =[      $swingl9,      cu_sham_run1  ] {
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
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
static void cu_sham_swingr1_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_swingr1 =[      $swingr1,      cu_sham_swingr2   ] {
	// sound (self, cu_CHAN_VOICE, "shambler/melee1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::shambler_melee1_wav, 1.0f, qk::ATTN_NORM);
	// cu_ai_charge(1);
	qc::cu_ai_charge (1.0f);
	// }
}

// copper/cu_m_shambler.qc:179
static void cu_sham_swingr9_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_swingr9 =[      $swingr9,      cu_sham_run1  ] {
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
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
		game::playFrame (G->cu_sham_smash1);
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
		game::playFrame (G->cu_sham_magic1);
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
			game::playFrame (G->cu_sham_smash1);
			// else if (cu_chance > 0.1)
		}
		else if (cu_chance > 0.100000001f)
		{
			// cu_sham_swingr1 ();
			game::playFrame (G->cu_sham_swingr1);
			// else
			// cu_sham_swingl1 ();
		}
		else
		{
			game::playFrame (G->cu_sham_swingl1);
			// else
			// if (cu_chance > 0.6)
		}
	}
	else if (cu_chance > 0.600000024f)
	{
		// cu_sham_smash1 ();
		game::playFrame (G->cu_sham_smash1);
		// else if (cu_chance > 0.3)
	}
	else if (cu_chance > 0.300000012f)
	{
		// cu_sham_swingr1 ();
		game::playFrame (G->cu_sham_swingr1);
		// else
		// cu_sham_swingl1 ();
	}
	else
	{
		game::playFrame (G->cu_sham_swingl1);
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
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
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
	qc::cu_traceline2 (cu_org, E (G->self)->origin + (cu_dir * qk::cu_SHAM_LIGHTNING_RANGE), G->self, qk::cu_TRACE_NOMONSTERS);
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
static void cu_sham_magic1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_sham_magic1     =[      $magic1,       cu_sham_magic2    ] {cu_ai_face();
	qc::cu_ai_face (self);
	// sound (self, cu_CHAN_WEAPON, "shambler/sattck1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::shambler_sattck1_wav, 1.0f, qk::ATTN_NORM);
	// self.lip = 0;
	self.set (&qfields::lip, 0.0f);
	// }
}

// copper/cu_m_shambler.qc:284
static void cu_sham_magic2nm_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_magic2nm     =[      $magic2,       cu_sham_magic3    ]
	// if (cu_range(self.enemy) == cu_RANGE_MELEE)
	F (OFS_RETURN) = qc::cu_range (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (F (OFS_RETURN) == qk::RANGE_MELEE)
	{
		// cu_sham_melee();
		qc::cu_sham_melee ();
		// return;
		return;
	}
	// sound (self, cu_CHAN_WEAPON, "shambler/sattck1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::shambler_sattck1_wav, 1.0f, qk::ATTN_NORM);
	// cu_ai_face();
	qc::cu_ai_face (game::self ());
	// }
}

// copper/cu_m_shambler.qc:294
static void cu_sham_magic3_act (Ent self)
{
	QCPP_VM ();
	// void() cu_sham_magic3     =[      $magic3,       cu_sham_magic4    ] {cu_ai_face();
	qc::cu_ai_face (self);
	// self.nextthink = self.nextthink + 0.2;
	self.set (&qfields::nextthink, self->nextthink + 0.200000003f);
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// cu_ai_face();
	qc::cu_ai_face (self);
	// cu_sham_spawn_effect();
	qc::cu_sham_spawn_effect (self);
	// }
}

// copper/cu_m_shambler.qc:300
static void cu_sham_magic4_act (Ent self)
{
	QCPP_VM ();
	// void() cu_sham_magic4     =[      $magic4,       cu_sham_magic5    ]
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// self.cu_buddy.frame = 1;
	self->cu_buddy.set (&qfields::frame, 1.0f);
	// }
}

// copper/cu_m_shambler.qc:305
static void cu_sham_magic5_act (Ent self)
{
	QCPP_VM ();
	// void() cu_sham_magic5     =[      $magic5,       cu_sham_magic6    ]
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// self.cu_buddy.frame = 2;
	self->cu_buddy.set (&qfields::frame, 2.0f);
	// }
}

// copper/cu_m_shambler.qc:310
static void cu_sham_magic6_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_magic6     =[      $magic6,       cu_sham_magic9    ]
	// remove (self.cu_buddy);
	bi::remove (Ent (QI (E (G->self)->cu_buddy.bits ())));
	// sound (self, cu_CHAN_WEAPON, "shambler/sboom.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::shambler_sboom_wav, 1.0f, qk::ATTN_NORM);
	// cu_CastLightning();
	qc::cu_CastLightning ();
	// }
}

// copper/cu_m_shambler.qc:317
static void cu_sham_magic10_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_magic10    =[      $magic10,      cu_sham_magic11n   ]{ cu_CastLightning();
	float t0;
	glm::vec3 v0;
	qc::cu_CastLightning ();
	// if (vlen(self.origin - cu_enemy_vispos()) < cu_SHAM_LIGHTNING_RANGE)
	v0 = E (G->self)->origin;
	F (OFS_RETURN) = qbi::vlen (v0 - qc::cu_enemy_vispos (game::self ()));
	if (F (OFS_RETURN) < qk::cu_SHAM_LIGHTNING_RANGE)
	{
		// cu_ai_check_refire(cu_sham_magic2nm);
		qc::cu_ai_check_refire (game::self (), G->cu_sham_magic2nm);
	}
	// cu_ai_attack_finished (1 + 2*random());
	t0 = 2.0f * qbi::random ();
	qc::cu_ai_attack_finished (game::self (), 1.0f + t0);
	// }
}

// copper/cu_m_shambler.qc:328
static void cu_sham_magic11_act (Ent)
{
	QCPP_VM ();
	// void() cu_sham_magic11    =[      $magic11,      cu_sham_magic12   ]{ if (cu_skill >= 3) cu_CastLightning(); }
	if (G->cu_skill >= 3.0f)
	{
		qc::cu_CastLightning ();
	}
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
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_shurt2_wav, 1.0f, qk::ATTN_NORM);
	// cu_PainFinished(2);
	qc::cu_PainFinished (self, 2.0f);
	// cu_sham_pain1 ();
	game::playFrame (G->cu_sham_pain1);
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
	t0 = G->cu_enemy_range == qk::RANGE_MELEE && qc::cu_CheckClearAttack (game::self ());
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
			return 1.0f;
		}
		// self.cu_attack_state = cu_AS_MELEE;
		game::self ().set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return 1.0f;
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
			return 1.0f;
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
	if (F (OFS_RETURN) > qk::cu_SHAM_LIGHTNING_RANGE)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// self.cu_attack_state = cu_AS_MISSILE;
	game::self ().set (&qfields::cu_attack_state, qk::AS_MISSILE);
	// return cu_TRUE;
	return 1.0f;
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
	qc::sound (self, qk::CHAN_VOICE, qstr::shambler_sdeath_wav, 1.0f, qk::ATTN_NORM);
	// cu_sham_death1 ();
	game::playFrame (G->cu_sham_death1);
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
	bi::setsize (G->self, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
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
	bi::setsize (G->self, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_shambler[] = {
	// copper/cu_m_shambler.qc:45
	{fnum::cu_sham_stand1, 0, fnum::cu_sham_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_sham_stand2, 1, fnum::cu_sham_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_sham_stand3, 2, fnum::cu_sham_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_sham_stand4, 3, fnum::cu_sham_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_sham_stand5, 4, fnum::cu_sham_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $stand5
	{fnum::cu_sham_stand6, 5, fnum::cu_sham_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_sham_stand7, 6, fnum::cu_sham_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7
	{fnum::cu_sham_stand8, 7, fnum::cu_sham_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $stand8
	{fnum::cu_sham_stand9, 8, fnum::cu_sham_stand10, [] (Ent) { qc::cu_ai_stand (); }}, // $stand9
	{fnum::cu_sham_stand10, 9, fnum::cu_sham_stand11, [] (Ent) { qc::cu_ai_stand (); }}, // $stand10
	{fnum::cu_sham_stand11, 10, fnum::cu_sham_stand12, [] (Ent) { qc::cu_ai_stand (); }}, // $stand11
	{fnum::cu_sham_stand12, 11, fnum::cu_sham_stand13, [] (Ent) { qc::cu_ai_stand (); }}, // $stand12
	{fnum::cu_sham_stand13, 12, fnum::cu_sham_stand14, [] (Ent) { qc::cu_ai_stand (); }}, // $stand13
	{fnum::cu_sham_stand14, 13, fnum::cu_sham_stand15, [] (Ent) { qc::cu_ai_stand (); }}, // $stand14
	{fnum::cu_sham_stand15, 14, fnum::cu_sham_stand16, [] (Ent) { qc::cu_ai_stand (); }}, // $stand15
	{fnum::cu_sham_stand16, 15, fnum::cu_sham_stand17, [] (Ent) { qc::cu_ai_stand (); }}, // $stand16
	{fnum::cu_sham_stand17, 16, fnum::cu_sham_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand17

	// copper/cu_m_shambler.qc:63
	{fnum::cu_sham_walk1, 17, fnum::cu_sham_walk2, [] (Ent) { qc::cu_ai_walk (10.0f); }}, // $walk1
	{fnum::cu_sham_walk2, 18, fnum::cu_sham_walk3, [] (Ent) { qc::cu_ai_walk (9.0f); }}, // $walk2
	{fnum::cu_sham_walk3, 19, fnum::cu_sham_walk4, [] (Ent) { qc::cu_ai_walk (9.0f); }}, // $walk3
	{fnum::cu_sham_walk4, 20, fnum::cu_sham_walk5, [] (Ent) { qc::cu_ai_walk (5.0f); }}, // $walk4
	{fnum::cu_sham_walk5, 21, fnum::cu_sham_walk6, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $walk5
	{fnum::cu_sham_walk6, 22, fnum::cu_sham_walk7, [] (Ent) { qc::cu_ai_walk (12.0f); }}, // $walk6
	{fnum::cu_sham_walk7, 23, fnum::cu_sham_walk8, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $walk7
	{fnum::cu_sham_walk8, 24, fnum::cu_sham_walk9, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk8
	{fnum::cu_sham_walk9, 25, fnum::cu_sham_walk10, [] (Ent) { qc::cu_ai_walk (13.0f); }}, // $walk9
	{fnum::cu_sham_walk10, 26, fnum::cu_sham_walk11, [] (Ent) { qc::cu_ai_walk (9.0f); }}, // $walk10
	{fnum::cu_sham_walk11, 27, fnum::cu_sham_walk12, [] (Ent) { qc::cu_ai_walk (7.0f); }}, // $walk11
	{fnum::cu_sham_walk12, 28, fnum::cu_sham_walk1, cu_sham_walk12_act}, // $walk12

	// copper/cu_m_shambler.qc:78
	{fnum::cu_sham_run1, 29, fnum::cu_sham_run2, [] (Ent) { qc::cu_ai_run (20.0f); }}, // $run1
	{fnum::cu_sham_run2, 30, fnum::cu_sham_run3, [] (Ent) { qc::cu_ai_run (24.0f); }}, // $run2
	{fnum::cu_sham_run3, 31, fnum::cu_sham_run4, [] (Ent) { qc::cu_ai_run (20.0f); }}, // $run3
	{fnum::cu_sham_run4, 32, fnum::cu_sham_run5, [] (Ent) { qc::cu_ai_run (20.0f); }}, // $run4
	{fnum::cu_sham_run5, 33, fnum::cu_sham_run6, [] (Ent) { qc::cu_ai_run (24.0f); }}, // $run5
	{fnum::cu_sham_run6, 34, fnum::cu_sham_run1, cu_sham_run6_act}, // $run6

	// copper/cu_m_shambler.qc:112
	{fnum::cu_sham_smash1, 35, fnum::cu_sham_smash2, cu_sham_smash1_act}, // $smash1
	{fnum::cu_sham_smash2, 36, fnum::cu_sham_smash3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (6.0f); }}, // $smash2
	{fnum::cu_sham_smash3, 37, fnum::cu_sham_smash4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (6.0f); }}, // $smash3
	{fnum::cu_sham_smash4, 38, fnum::cu_sham_smash5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (5.0f); }}, // $smash4
	{fnum::cu_sham_smash5, 39, fnum::cu_sham_smash6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (4.0f); }}, // $smash5
	{fnum::cu_sham_smash6, 40, fnum::cu_sham_smash7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (1.0f); }}, // $smash6
	{fnum::cu_sham_smash7, 41, fnum::cu_sham_smash8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (0.0f); }}, // $smash7
	{fnum::cu_sham_smash8, 42, fnum::cu_sham_smash9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (0.0f); }}, // $smash8
	{fnum::cu_sham_smash9, 43, fnum::cu_sham_smash10, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (0.0f); }}, // $smash9
	{fnum::cu_sham_smash10, 44, fnum::cu_sham_smash11, [] (Ent) { qc::cu_ShamSmash (); }}, // $smash10
	{fnum::cu_sham_smash11, 45, fnum::cu_sham_smash12, [] (Ent) { qc::cu_ai_charge (5.0f); }}, // $smash11
	{fnum::cu_sham_smash12, 46, fnum::cu_sham_run1, [] (Ent) { qc::cu_ai_charge (4.0f); }}, // $smash12

	// copper/cu_m_shambler.qc:149
	{fnum::cu_sham_swingl1, 56, fnum::cu_sham_swingl2, cu_sham_swingl1_act}, // $swingl1
	{fnum::cu_sham_swingl2, 57, fnum::cu_sham_swingl3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (3.0f); }}, // $swingl2
	{fnum::cu_sham_swingl3, 58, fnum::cu_sham_swingl4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (7.0f); }}, // $swingl3
	{fnum::cu_sham_swingl4, 59, fnum::cu_sham_swingl5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (3.0f); }}, // $swingl4
	{fnum::cu_sham_swingl5, 60, fnum::cu_sham_swingl6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (7.0f); }}, // $swingl5
	{fnum::cu_sham_swingl6, 61, fnum::cu_sham_swingl7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (9.0f); }}, // $swingl6
	{fnum::cu_sham_swingl7, 62, fnum::cu_sham_swingl8, [] (Ent) { qc::cu_ai_charge (15.0f); qc::cu_ShamClaw (250.0f); }}, // $swingl7
	{fnum::cu_sham_swingl8, 63, fnum::cu_sham_swingl9, [] (Ent) { qc::cu_ai_charge (4.0f); }}, // $swingl8
	{fnum::cu_sham_swingl9, 64, fnum::cu_sham_run1, cu_sham_swingl9_act}, // $swingl9

	// copper/cu_m_shambler.qc:168
	{fnum::cu_sham_swingr1, 47, fnum::cu_sham_swingr2, cu_sham_swingr1_act}, // $swingr1
	{fnum::cu_sham_swingr2, 48, fnum::cu_sham_swingr3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (8.0f); }}, // $swingr2
	{fnum::cu_sham_swingr3, 49, fnum::cu_sham_swingr4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (14.0f); }}, // $swingr3
	{fnum::cu_sham_swingr4, 50, fnum::cu_sham_swingr5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (7.0f); }}, // $swingr4
	{fnum::cu_sham_swingr5, 51, fnum::cu_sham_swingr6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (3.0f); }}, // $swingr5
	{fnum::cu_sham_swingr6, 52, fnum::cu_sham_swingr7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (6.0f); }}, // $swingr6
	{fnum::cu_sham_swingr7, 53, fnum::cu_sham_swingr8, [] (Ent) { qc::cu_ai_charge (16.0f); qc::cu_ShamClaw (-250.0f); }}, // $swingr7
	{fnum::cu_sham_swingr8, 54, fnum::cu_sham_swingr9, [] (Ent) { qc::cu_ai_charge (3.0f); }}, // $swingr8
	{fnum::cu_sham_swingr9, 55, fnum::cu_sham_run1, cu_sham_swingr9_act}, // $swingr9

	// copper/cu_m_shambler.qc:279
	{fnum::cu_sham_magic1, 65, fnum::cu_sham_magic2, cu_sham_magic1_act}, // $magic1
	{fnum::cu_sham_magic2, 66, fnum::cu_sham_magic3, [] (Ent self) { qc::cu_ai_face (self); }}, // $magic2

	// copper/cu_m_shambler.qc:284
	{fnum::cu_sham_magic2nm, 66, fnum::cu_sham_magic3, cu_sham_magic2nm_act}, // $magic2

	// copper/cu_m_shambler.qc:294
	{fnum::cu_sham_magic3, 67, fnum::cu_sham_magic4, cu_sham_magic3_act}, // $magic3
	{fnum::cu_sham_magic4, 68, fnum::cu_sham_magic5, cu_sham_magic4_act}, // $magic4
	{fnum::cu_sham_magic5, 69, fnum::cu_sham_magic6, cu_sham_magic5_act}, // $magic5
	{fnum::cu_sham_magic6, 70, fnum::cu_sham_magic9, cu_sham_magic6_act}, // $magic6
	{fnum::cu_sham_magic9, 73, fnum::cu_sham_magic10, [] (Ent) { qc::cu_CastLightning (); }}, // $magic9
	{fnum::cu_sham_magic10, 74, fnum::cu_sham_magic11n, cu_sham_magic10_act}, // $magic10

	// copper/cu_m_shambler.qc:322
	{fnum::cu_sham_magic11n, 75, fnum::cu_sham_magic12}, // $magic11

	// copper/cu_m_shambler.qc:323
	{fnum::cu_sham_magic12, 76, fnum::cu_sham_run1}, // $magic12
	{fnum::cu_sham_magic11, 75, fnum::cu_sham_magic12, cu_sham_magic11_act}, // $magic11

	// copper/cu_m_shambler.qc:331
	{fnum::cu_sham_pain1, 77, fnum::cu_sham_pain2}, // $pain1
	{fnum::cu_sham_pain2, 78, fnum::cu_sham_pain3}, // $pain2
	{fnum::cu_sham_pain3, 79, fnum::cu_sham_pain4}, // $pain3
	{fnum::cu_sham_pain4, 80, fnum::cu_sham_pain5}, // $pain4
	{fnum::cu_sham_pain5, 81, fnum::cu_sham_pain6}, // $pain5
	{fnum::cu_sham_pain6, 82, fnum::cu_sham_run1}, // $pain6

	// copper/cu_m_shambler.qc:414
	{fnum::cu_sham_death1, 83, fnum::cu_sham_death2}, // $death1
	{fnum::cu_sham_death2, 84, fnum::cu_sham_death3}, // $death2
	{fnum::cu_sham_death3, 85, fnum::cu_sham_death4}, // $death3
	{fnum::cu_sham_death4, 86, fnum::cu_sham_death5, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death4
	{fnum::cu_sham_death5, 87, fnum::cu_sham_death6}, // $death5
	{fnum::cu_sham_death6, 88, fnum::cu_sham_death7}, // $death6
	{fnum::cu_sham_death7, 89, fnum::cu_sham_death8}, // $death7
	{fnum::cu_sham_death8, 90, fnum::cu_sham_death9}, // $death8
	{fnum::cu_sham_death9, 91, fnum::cu_sham_death10}, // $death9
	{fnum::cu_sham_death10, 92, fnum::cu_sham_death11}, // $death10
	{fnum::cu_sham_death11, 93, fnum::cu_SUB_Null}, // $death11
};
// clang-format on
extern const game::FrameTable cu_m_shambler_frames {frames_cu_m_shambler, (int)Q_COUNTOF (frames_cu_m_shambler)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_ShamSmash ()
{
	float* const qg = qcvm->globals;
	qc::cu_ShamSmash ();
	QCPP_DONEG ();
}
void cu_ShamClaw ()
{
	float* const qg = qcvm->globals;
	qc::cu_ShamClaw (F (OFS_PARM0));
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
