// cu_m_knight.cpp -- the game code of QuakeC's copper/cu_m_knight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu_m_knight.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_knight.h"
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
constexpr int cu_knight_stand1 = 23124;
constexpr int cu_knight_stand2 = 23125;
constexpr int cu_knight_stand3 = 23126;
constexpr int cu_knight_stand4 = 23127;
constexpr int cu_knight_stand5 = 23128;
constexpr int cu_knight_stand6 = 23129;
constexpr int cu_knight_stand7 = 23130;
constexpr int cu_knight_stand8 = 23131;
constexpr int cu_knight_stand9 = 23132;
constexpr int cu_knight_walk1 = 23133;
constexpr int cu_knight_walk2 = 23134;
constexpr int cu_knight_walk3 = 23135;
constexpr int cu_knight_walk4 = 23136;
constexpr int cu_knight_walk5 = 23137;
constexpr int cu_knight_walk6 = 23138;
constexpr int cu_knight_walk7 = 23139;
constexpr int cu_knight_walk8 = 23140;
constexpr int cu_knight_walk9 = 23141;
constexpr int cu_knight_walk10 = 23142;
constexpr int cu_knight_walk11 = 23143;
constexpr int cu_knight_walk12 = 23144;
constexpr int cu_knight_walk13 = 23145;
constexpr int cu_knight_walk14 = 23146;
constexpr int cu_knight_run1 = 23147;
constexpr int cu_knight_run2 = 23148;
constexpr int cu_knight_run3 = 23149;
constexpr int cu_knight_run4 = 23150;
constexpr int cu_knight_run5 = 23151;
constexpr int cu_knight_run6 = 23152;
constexpr int cu_knight_run7 = 23153;
constexpr int cu_knight_run8 = 23154;
constexpr int cu_knight_runatk1 = 23155;
constexpr int cu_knight_runatk2 = 23156;
constexpr int cu_knight_runatk3 = 23157;
constexpr int cu_knight_runatk4 = 23158;
constexpr int cu_knight_runatk5 = 23159;
constexpr int cu_knight_runatk6 = 23160;
constexpr int cu_knight_runatk7 = 23161;
constexpr int cu_knight_runatk8 = 23162;
constexpr int cu_knight_runatk9 = 23163;
constexpr int cu_knight_runatk10 = 23164;
constexpr int cu_knight_runatk11 = 23165;
constexpr int cu_knight_atk1 = 23166;
constexpr int cu_knight_atk2 = 23167;
constexpr int cu_knight_atk3 = 23168;
constexpr int cu_knight_atk4 = 23169;
constexpr int cu_knight_atk5 = 23170;
constexpr int cu_knight_atk6 = 23171;
constexpr int cu_knight_atk7 = 23172;
constexpr int cu_knight_atk8 = 23173;
constexpr int cu_knight_atk9 = 23174;
constexpr int cu_knight_atk10 = 23175;
constexpr int cu_knight_attack = 23176;
constexpr int cu_knight_pain1 = 23177;
constexpr int cu_knight_pain2 = 23178;
constexpr int cu_knight_pain3 = 23179;
constexpr int cu_knight_painb1 = 23180;
constexpr int cu_knight_painb2 = 23181;
constexpr int cu_knight_painb3 = 23182;
constexpr int cu_knight_painb4 = 23183;
constexpr int cu_knight_painb5 = 23184;
constexpr int cu_knight_painb6 = 23185;
constexpr int cu_knight_painb7 = 23186;
constexpr int cu_knight_painb8 = 23187;
constexpr int cu_knight_painb9 = 23188;
constexpr int cu_knight_painb10 = 23189;
constexpr int cu_knight_painb11 = 23190;
constexpr int cu_knight_pain = 23191;
constexpr int cu_knight_bow1 = 23192;
constexpr int cu_knight_bow2 = 23193;
constexpr int cu_knight_bow3 = 23194;
constexpr int cu_knight_bow4 = 23195;
constexpr int cu_knight_bow5 = 23196;
constexpr int cu_knight_bow6 = 23197;
constexpr int cu_knight_bow7 = 23198;
constexpr int cu_knight_bow8 = 23199;
constexpr int cu_knight_bow9 = 23200;
constexpr int cu_knight_bow10 = 23201;
constexpr int cu_knight_die1 = 23202;
constexpr int cu_knight_die2 = 23203;
constexpr int cu_knight_die3 = 23204;
constexpr int cu_knight_die4 = 23205;
constexpr int cu_knight_die5 = 23206;
constexpr int cu_knight_die6 = 23207;
constexpr int cu_knight_die7 = 23208;
constexpr int cu_knight_die8 = 23209;
constexpr int cu_knight_die9 = 23210;
constexpr int cu_knight_die10 = 23211;
constexpr int cu_knight_dieb1 = 23212;
constexpr int cu_knight_dieb2 = 23213;
constexpr int cu_knight_dieb3 = 23214;
constexpr int cu_knight_dieb4 = 23215;
constexpr int cu_knight_dieb5 = 23216;
constexpr int cu_knight_dieb6 = 23217;
constexpr int cu_knight_dieb7 = 23218;
constexpr int cu_knight_dieb8 = 23219;
constexpr int cu_knight_dieb9 = 23220;
constexpr int cu_knight_dieb10 = 23221;
constexpr int cu_knight_dieb11 = 23222;
constexpr int cu_knight_die = 23223;
constexpr int cu_monster_knight_spawn = 23224;
constexpr int cu_monster_knight_spawner = 23225;
constexpr int cu_monster_knight = 23226;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm was_slashed_by_a_knight {76055}; // "was slashed by a Knight"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_knight.qc:62
static void cu_knight_walk1_act (Ent)
{
	QCPP_VM ();
	// void() cu_knight_walk1 =[ $walk1,  cu_knight_walk2 ] {
	bool t0;
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "knight/idle.wav", 1,  cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::knight_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// cu_ai_walk(3);}
	qc::cu_ai_walk (3.0f);
}

// copper/cu_m_knight.qc:81
static void cu_knight_run1_act (Ent)
{
	QCPP_VM ();
	// void() cu_knight_run1 =[ $runb1,  cu_knight_run2 ]
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random () < 0.200000003f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "knight/idle.wav", 1,  cu_ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::knight_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// cu_nmfast();
	qc::cu_nmfast (game::self ());
	// cu_ai_run(16);
	qc::cu_ai_run (16.0f);
	// }
}

// copper/cu_m_knight.qc:98
static void cu_knight_runatk1_act (Ent)
{
	QCPP_VM ();
	// void() cu_knight_runatk1 =[ $runattack1,  cu_knight_runatk2 ]
	bool t0;
	// if (random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		// sound (self, cu_CHAN_WEAPON, "knight/sword2.wav", 1, cu_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::knight_sword2_wav, 1.0f, qk::ATTN_NORM);
		// else
		// sound (self, cu_CHAN_WEAPON, "knight/sword1.wav", 1, cu_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::knight_sword1_wav, 1.0f, qk::ATTN_NORM);
		// cu_nmfast();
	}
	qc::cu_nmfast (game::self ());
	// cu_ai_charge(20);
	qc::cu_ai_charge (20.0f);
	// }
}

// copper/cu_m_knight.qc:119
static void cu_knight_atk1_act (Ent)
{
	QCPP_VM ();
	// void() cu_knight_atk1 =[ $attackb1,  cu_knight_atk2 ]
	// sound (self, cu_CHAN_WEAPON, "knight/sword1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::knight_sword1_wav, 1.0f, qk::ATTN_NORM);
	// cu_nmfast();
	qc::cu_nmfast (game::self ());
	// cu_ai_charge(0);
	qc::cu_ai_charge (0.0f);
	// }
}

// copper/cu_m_knight.qc:137
void cu_knight_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_attack);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_len;
	int t0;
	glm::vec3 v0;
	bool t2;
	// cu_len = vlen(self.enemy.origin+self.enemy.view_ofs - (self.origin+self.view_ofs));
	v0 = E (E (G->self)->enemy)->origin;
	v0 = v0 + E (E (G->self)->enemy)->view_ofs;
	cu_len = qbi::vlen (v0 - (E (G->self)->origin + E (G->self)->view_ofs));
	// if (cu_len < 80 || ( cu_has_invis(self.enemy) && random() > 0.5 ))
	t0 = QI (cu_len < 80.0f);
	if (!t0)
	{
		t1 = qc::cu_has_invis (Ent (QI (E (G->self)->enemy.bits ())));
		t2 = t1 != 0.0f;
		if (t2)
		{
			t2 = qbi::random () > 0.5f;
		}
		t1 = t1 && t2;
	}
	if (QF (t0) || t1)
	{
		// cu_knight_atk1 ();
		game::playFrame (G->cu_knight_atk1);
		// }
		return;
	}
	// cu_knight_runatk1 ();
	game::playFrame (G->cu_knight_runatk1);
	// }
}

// copper/cu_m_knight.qc:170
void cu_knight_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_pain);
	float cu_r;
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "knight/khurt.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::knight_khurt_wav, 1.0f, qk::ATTN_NORM);
	// cu_r = random();
	cu_r = qbi::random ();
	// if (cu_r < 0.85)
	if (cu_r < 0.850000024f)
	{
		// cu_knight_pain1 ();
		game::playFrame (G->cu_knight_pain1, self);
		// else
		// cu_knight_painb1 ();
	}
	else
	{
		game::playFrame (G->cu_knight_painb1, self);
		// cu_PainFinished(1);
	}
	qc::cu_PainFinished (self, 1.0f);
	// }
}

// copper/cu_m_knight.qc:227
void cu_knight_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die);
	float t0;
	// if (self.health < -40)
	if (self->health < -40.0f)
	{
		// cu_Gib ("progs/h_knight.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_knight_mdl, self->health);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "knight/kdeath.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::knight_kdeath_wav, 1.0f, qk::ATTN_NORM);
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// cu_knight_die1 ();
		game::playFrame (G->cu_knight_die1);
		// }
		return;
	}
	// cu_knight_dieb1 ();
	game::playFrame (G->cu_knight_dieb1);
	// }
}

// copper/cu_m_knight.qc:246
void cu_monster_knight_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_knight_spawn);
	// self.classname = "monster_knight";
	game::self ().set (&qfields::classname, qstr::monster_knight);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/knight.mdl");
	bi::setmodel (G->self, qstr::progs_knight_mdl);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.health = 72;
	game::self ().set (&qfields::health, 72.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	game::self ().set (&qfields::cu_customflags, (float)((int)E (G->self)->cu_customflags | (int)qk::cu_CFL_MELEEONLY));
	// self.cu_th_stand = cu_knight_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_knight_stand1);
	// self.cu_th_walk = cu_knight_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_knight_walk1);
	// self.cu_th_run = cu_knight_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_knight_run1);
	// self.cu_th_melee = cu_knight_attack;
	game::self ().set (&qfields::cu_th_melee, G->cu_knight_attack);
	// self.cu_th_pain = cu_knight_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_knight_pain);
	// self.cu_th_die = cu_knight_die;
	game::self ().set (&qfields::cu_th_die, G->cu_knight_die);
	// self.cu_th_checkattack = cu_CheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_CheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was slashed by a Knight";
		game::self ().set (&qfields::deathtype, qstr::was_slashed_by_a_knight);
	}
	// cu_nmspeed(0.075);
	qc::cu_nmspeed (game::self (), 0.075000003f);
	// cu_walkmonster_start ();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_knight.qc:276
void cu_monster_knight_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_knight_spawner);
	// void() cu_monster_knight_spawner = {cu_mon_spawner_use(cu_monster_knight_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_knight_spawn);
}

/*cu:QUAKED monster_knight (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Knight, 72 health points.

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
// copper/cu_m_knight.qc:297
void cu_monster_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_knight);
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
	// precache_model ("progs/knight.mdl");
	bi::precache_model (qstr::progs_knight_mdl);
	// precache_model ("progs/h_knight.mdl");
	bi::precache_model (qstr::progs_h_knight_mdl);
	// precache_sound ("knight/kdeath.wav");
	bi::precache_sound (qstr::knight_kdeath_wav);
	// precache_sound ("knight/khurt.wav");
	bi::precache_sound (qstr::knight_khurt_wav);
	// precache_sound ("knight/ksight.wav");
	bi::precache_sound (qstr::knight_ksight_wav);
	// precache_sound ("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound ("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// precache_sound ("knight/idle.wav");
	bi::precache_sound (qstr::knight_idle_wav);
	// self.health = 72;
	game::self ().set (&qfields::health, 72.0f);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_knight_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_knight_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_knight_spawn();
	qc::cu_monster_knight_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_knight[] = {
	// copper/cu_m_knight.qc:52
	{fnum::cu_knight_stand1, 0, fnum::cu_knight_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_knight_stand2, 1, fnum::cu_knight_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_knight_stand3, 2, fnum::cu_knight_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_knight_stand4, 3, fnum::cu_knight_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_knight_stand5, 4, fnum::cu_knight_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $stand5
	{fnum::cu_knight_stand6, 5, fnum::cu_knight_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_knight_stand7, 6, fnum::cu_knight_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7
	{fnum::cu_knight_stand8, 7, fnum::cu_knight_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $stand8
	{fnum::cu_knight_stand9, 8, fnum::cu_knight_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand9

	// copper/cu_m_knight.qc:62
	{fnum::cu_knight_walk1, 53, fnum::cu_knight_walk2, cu_knight_walk1_act}, // $walk1
	{fnum::cu_knight_walk2, 54, fnum::cu_knight_walk3, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk2
	{fnum::cu_knight_walk3, 55, fnum::cu_knight_walk4, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk3
	{fnum::cu_knight_walk4, 56, fnum::cu_knight_walk5, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk4
	{fnum::cu_knight_walk5, 57, fnum::cu_knight_walk6, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk5
	{fnum::cu_knight_walk6, 58, fnum::cu_knight_walk7, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk6
	{fnum::cu_knight_walk7, 59, fnum::cu_knight_walk8, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk7
	{fnum::cu_knight_walk8, 60, fnum::cu_knight_walk9, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk8
	{fnum::cu_knight_walk9, 61, fnum::cu_knight_walk10, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk9
	{fnum::cu_knight_walk10, 62, fnum::cu_knight_walk11, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk10
	{fnum::cu_knight_walk11, 63, fnum::cu_knight_walk12, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk11
	{fnum::cu_knight_walk12, 64, fnum::cu_knight_walk13, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk12
	{fnum::cu_knight_walk13, 65, fnum::cu_knight_walk14, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk13
	{fnum::cu_knight_walk14, 66, fnum::cu_knight_walk1, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk14

	// copper/cu_m_knight.qc:81
	{fnum::cu_knight_run1, 9, fnum::cu_knight_run2, cu_knight_run1_act}, // $runb1
	{fnum::cu_knight_run2, 10, fnum::cu_knight_run3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (20.0f); }}, // $runb2
	{fnum::cu_knight_run3, 11, fnum::cu_knight_run4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (13.0f); }}, // $runb3
	{fnum::cu_knight_run4, 12, fnum::cu_knight_run5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (7.0f); }}, // $runb4
	{fnum::cu_knight_run5, 13, fnum::cu_knight_run6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (16.0f); }}, // $runb5
	{fnum::cu_knight_run6, 14, fnum::cu_knight_run7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (20.0f); }}, // $runb6
	{fnum::cu_knight_run7, 15, fnum::cu_knight_run8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (14.0f); }}, // $runb7
	{fnum::cu_knight_run8, 16, fnum::cu_knight_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (6.0f); }}, // $runb8

	// copper/cu_m_knight.qc:98
	{fnum::cu_knight_runatk1, 17, fnum::cu_knight_runatk2, cu_knight_runatk1_act}, // $runattack1
	{fnum::cu_knight_runatk2, 18, fnum::cu_knight_runatk3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge_side (); }}, // $runattack2
	{fnum::cu_knight_runatk3, 19, fnum::cu_knight_runatk4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge_side (); }}, // $runattack3
	{fnum::cu_knight_runatk4, 20, fnum::cu_knight_runatk5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge_side (); }}, // $runattack4
	{fnum::cu_knight_runatk5, 21, fnum::cu_knight_runatk6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_melee_side (); }}, // $runattack5
	{fnum::cu_knight_runatk6, 22, fnum::cu_knight_runatk7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_melee_side (); }}, // $runattack6
	{fnum::cu_knight_runatk7, 23, fnum::cu_knight_runatk8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_melee_side (); }}, // $runattack7
	{fnum::cu_knight_runatk8, 24, fnum::cu_knight_runatk9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_melee_side (); }}, // $runattack8
	{fnum::cu_knight_runatk9, 25, fnum::cu_knight_runatk10, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_melee_side (); }}, // $runattack9
	{fnum::cu_knight_runatk10, 26, fnum::cu_knight_runatk11, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge_side (); }}, // $runattack10
	{fnum::cu_knight_runatk11, 27, fnum::cu_knight_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $runattack11

	// copper/cu_m_knight.qc:119
	{fnum::cu_knight_atk1, 43, fnum::cu_knight_atk2, cu_knight_atk1_act}, // $attackb1
	{fnum::cu_knight_atk2, 44, fnum::cu_knight_atk3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (7.0f); }}, // $attackb2
	{fnum::cu_knight_atk3, 45, fnum::cu_knight_atk4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (4.0f); }}, // $attackb3
	{fnum::cu_knight_atk4, 46, fnum::cu_knight_atk5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (0.0f); }}, // $attackb4
	{fnum::cu_knight_atk5, 47, fnum::cu_knight_atk6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (3.0f); }}, // $attackb5
	{fnum::cu_knight_atk6, 48, fnum::cu_knight_atk7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (4.0f); qc::cu_ai_melee (); }}, // $attackb6
	{fnum::cu_knight_atk7, 49, fnum::cu_knight_atk8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (1.0f); qc::cu_ai_melee (); }}, // $attackb7
	{fnum::cu_knight_atk8, 50, fnum::cu_knight_atk9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (3.0f); qc::cu_ai_melee (); }}, // $attackb8
	{fnum::cu_knight_atk9, 51, fnum::cu_knight_atk10, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (1.0f); }}, // $attackb9
	{fnum::cu_knight_atk10, 52, fnum::cu_knight_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (5.0f); }}, // $attackb10

	// copper/cu_m_knight.qc:153
	{fnum::cu_knight_pain1, 28, fnum::cu_knight_pain2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $pain1
	{fnum::cu_knight_pain2, 29, fnum::cu_knight_pain3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $pain2
	{fnum::cu_knight_pain3, 30, fnum::cu_knight_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $pain3

	// copper/cu_m_knight.qc:157
	{fnum::cu_knight_painb1, 31, fnum::cu_knight_painb2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $painb1
	{fnum::cu_knight_painb2, 32, fnum::cu_knight_painb3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_painforward (self, 3.0f); }}, // $painb2
	{fnum::cu_knight_painb3, 33, fnum::cu_knight_painb4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $painb3
	{fnum::cu_knight_painb4, 34, fnum::cu_knight_painb5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $painb4
	{fnum::cu_knight_painb5, 35, fnum::cu_knight_painb6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_painforward (self, 2.0f); }}, // $painb5
	{fnum::cu_knight_painb6, 36, fnum::cu_knight_painb7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_painforward (self, 4.0f); }}, // $painb6
	{fnum::cu_knight_painb7, 37, fnum::cu_knight_painb8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_painforward (self, 2.0f); }}, // $painb7
	{fnum::cu_knight_painb8, 38, fnum::cu_knight_painb9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_painforward (self, 5.0f); }}, // $painb8
	{fnum::cu_knight_painb9, 39, fnum::cu_knight_painb10, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_painforward (self, 5.0f); }}, // $painb9
	{fnum::cu_knight_painb10, 40, fnum::cu_knight_painb11, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $painb10
	{fnum::cu_knight_painb11, 41, fnum::cu_knight_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $painb11

	// copper/cu_m_knight.qc:188
	{fnum::cu_knight_bow1, 67, fnum::cu_knight_bow2, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel1
	{fnum::cu_knight_bow2, 68, fnum::cu_knight_bow3, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel2
	{fnum::cu_knight_bow3, 69, fnum::cu_knight_bow4, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel3
	{fnum::cu_knight_bow4, 70, fnum::cu_knight_bow5, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel4
	{fnum::cu_knight_bow5, 71, fnum::cu_knight_bow5, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel5
	{fnum::cu_knight_bow6, 70, fnum::cu_knight_bow7, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel4
	{fnum::cu_knight_bow7, 69, fnum::cu_knight_bow8, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel3
	{fnum::cu_knight_bow8, 68, fnum::cu_knight_bow9, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel2
	{fnum::cu_knight_bow9, 67, fnum::cu_knight_bow10, [] (Ent) { qc::cu_ai_turn (); }}, // $kneel1
	{fnum::cu_knight_bow10, 53, fnum::cu_knight_walk1, [] (Ent) { qc::cu_ai_turn (); }}, // $walk1

	// copper/cu_m_knight.qc:201
	{fnum::cu_knight_die1, 76, fnum::cu_knight_die2}, // $death1
	{fnum::cu_knight_die2, 77, fnum::cu_knight_die3}, // $death2
	{fnum::cu_knight_die3, 78, fnum::cu_knight_die4}, // $death3
	{fnum::cu_knight_die4, 79, fnum::cu_knight_die5, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death4
	{fnum::cu_knight_die5, 80, fnum::cu_knight_die6}, // $death5
	{fnum::cu_knight_die6, 81, fnum::cu_knight_die7}, // $death6
	{fnum::cu_knight_die7, 82, fnum::cu_knight_die8}, // $death7
	{fnum::cu_knight_die8, 83, fnum::cu_knight_die9}, // $death8
	{fnum::cu_knight_die9, 84, fnum::cu_knight_die10}, // $death9
	{fnum::cu_knight_die10, 85, fnum::cu_SUB_Null}, // $death10

	// copper/cu_m_knight.qc:213
	{fnum::cu_knight_dieb1, 86, fnum::cu_knight_dieb2}, // $deathb1
	{fnum::cu_knight_dieb2, 87, fnum::cu_knight_dieb3}, // $deathb2
	{fnum::cu_knight_dieb3, 88, fnum::cu_knight_dieb4}, // $deathb3
	{fnum::cu_knight_dieb4, 89, fnum::cu_knight_dieb5, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $deathb4
	{fnum::cu_knight_dieb5, 90, fnum::cu_knight_dieb6}, // $deathb5
	{fnum::cu_knight_dieb6, 91, fnum::cu_knight_dieb7}, // $deathb6
	{fnum::cu_knight_dieb7, 92, fnum::cu_knight_dieb8}, // $deathb7
	{fnum::cu_knight_dieb8, 93, fnum::cu_knight_dieb9}, // $deathb8
	{fnum::cu_knight_dieb9, 94, fnum::cu_knight_dieb10}, // $deathb9
	{fnum::cu_knight_dieb10, 95, fnum::cu_knight_dieb11}, // $deathb10
	{fnum::cu_knight_dieb11, 96, fnum::cu_SUB_Null}, // $deathb11
};
// clang-format on
extern const game::FrameTable cu_m_knight_frames {frames_cu_m_knight, (int)Q_COUNTOF (frames_cu_m_knight)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_knight_attack ()
{
	float* const qg = qcvm->globals;
	qc::cu_knight_attack ();
	QCPP_DONEG ();
}
void cu_knight_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_knight_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_knight_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_knight_die (game::self ());
	QCPP_DONEG ();
}
void cu_monster_knight_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_knight_spawn ();
	QCPP_DONEG ();
}
void cu_monster_knight_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_knight_spawner ();
	QCPP_DONEG ();
}
void cu_monster_knight ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_knight ();
	QCPP_DONEG ();
}
} // namespace qct
