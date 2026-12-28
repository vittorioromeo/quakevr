// cu_m_fish.cpp -- the game code of QuakeC's copper/cu_m_fish.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu_m_fish.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_fish.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_customflags = 4335;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_f_stand1 = 24117;
constexpr int cu_f_stand2 = 24118;
constexpr int cu_f_stand3 = 24119;
constexpr int cu_f_stand4 = 24120;
constexpr int cu_f_stand5 = 24121;
constexpr int cu_f_stand6 = 24122;
constexpr int cu_f_stand7 = 24123;
constexpr int cu_f_stand8 = 24124;
constexpr int cu_f_stand9 = 24125;
constexpr int cu_f_stand10 = 24126;
constexpr int cu_f_stand11 = 24127;
constexpr int cu_f_stand12 = 24128;
constexpr int cu_f_stand13 = 24129;
constexpr int cu_f_stand14 = 24130;
constexpr int cu_f_stand15 = 24131;
constexpr int cu_f_stand16 = 24132;
constexpr int cu_f_stand17 = 24133;
constexpr int cu_f_stand18 = 24134;
constexpr int cu_f_walk1 = 24135;
constexpr int cu_f_walk2 = 24136;
constexpr int cu_f_walk3 = 24137;
constexpr int cu_f_walk4 = 24138;
constexpr int cu_f_walk5 = 24139;
constexpr int cu_f_walk6 = 24140;
constexpr int cu_f_walk7 = 24141;
constexpr int cu_f_walk8 = 24142;
constexpr int cu_f_walk9 = 24143;
constexpr int cu_f_walk10 = 24144;
constexpr int cu_f_walk11 = 24145;
constexpr int cu_f_walk12 = 24146;
constexpr int cu_f_walk13 = 24147;
constexpr int cu_f_walk14 = 24148;
constexpr int cu_f_walk15 = 24149;
constexpr int cu_f_walk16 = 24150;
constexpr int cu_f_walk17 = 24151;
constexpr int cu_f_walk18 = 24152;
constexpr int cu_f_run1 = 24153;
constexpr int cu_f_run2 = 24154;
constexpr int cu_f_run3 = 24155;
constexpr int cu_f_run4 = 24156;
constexpr int cu_f_run5 = 24157;
constexpr int cu_f_run6 = 24158;
constexpr int cu_f_run7 = 24159;
constexpr int cu_f_run8 = 24160;
constexpr int cu_f_run9 = 24161;
constexpr int cu_fish_melee = 24162;
constexpr int cu_fish_checkdash = 24163;
constexpr int cu_fish_checkcontinuedash = 24164;
constexpr int cu_f_dash = 24165;
constexpr int cu_f_dash1 = 24166;
constexpr int cu_f_dash2 = 24167;
constexpr int cu_f_dash3 = 24168;
constexpr int cu_f_dash4 = 24169;
constexpr int cu_f_dash5 = 24170;
constexpr int cu_f_dash6 = 24171;
constexpr int cu_f_dash7 = 24172;
constexpr int cu_f_attack = 24173;
constexpr int cu_f_attack1 = 24174;
constexpr int cu_f_attack2 = 24175;
constexpr int cu_f_attack3 = 24176;
constexpr int cu_f_attack4 = 24177;
constexpr int cu_f_attack5 = 24178;
constexpr int cu_f_attack6 = 24179;
constexpr int cu_f_attack7 = 24180;
constexpr int cu_f_attack8 = 24181;
constexpr int cu_f_attack9 = 24182;
constexpr int cu_f_attack10 = 24183;
constexpr int cu_f_attack11 = 24184;
constexpr int cu_f_attack12 = 24185;
constexpr int cu_f_attack13 = 24186;
constexpr int cu_f_attack14 = 24187;
constexpr int cu_f_attack15 = 24188;
constexpr int cu_f_attack16 = 24189;
constexpr int cu_f_attack17 = 24190;
constexpr int cu_f_attack18 = 24191;
constexpr int cu_f_death1 = 24192;
constexpr int cu_f_death2 = 24193;
constexpr int cu_f_death3 = 24194;
constexpr int cu_f_death4 = 24195;
constexpr int cu_f_death5 = 24196;
constexpr int cu_f_death6 = 24197;
constexpr int cu_f_death7 = 24198;
constexpr int cu_f_death8 = 24199;
constexpr int cu_f_death9 = 24200;
constexpr int cu_f_death10 = 24201;
constexpr int cu_f_death11 = 24202;
constexpr int cu_f_death12 = 24203;
constexpr int cu_f_death13 = 24204;
constexpr int cu_f_death14 = 24205;
constexpr int cu_f_death15 = 24206;
constexpr int cu_f_death16 = 24207;
constexpr int cu_f_death17 = 24208;
constexpr int cu_f_death18 = 24209;
constexpr int cu_f_death19 = 24210;
constexpr int cu_f_death20 = 24211;
constexpr int cu_f_death21 = 24212;
constexpr int cu_f_pain1 = 24213;
constexpr int cu_f_pain2 = 24214;
constexpr int cu_f_pain3 = 24215;
constexpr int cu_f_pain4 = 24216;
constexpr int cu_f_pain5 = 24217;
constexpr int cu_f_pain6 = 24218;
constexpr int cu_f_pain7 = 24219;
constexpr int cu_f_pain8 = 24220;
constexpr int cu_f_pain9 = 24221;
constexpr int cu_fish_pain = 24222;
constexpr int cu_fish_throwgib = 24223;
constexpr int cu_fish_gib = 24224;
constexpr int cu_fish_die = 24225;
constexpr int cu_fish_check_attack = 24226;
constexpr int cu_monster_fish_spawn = 24227;
constexpr int cu_monster_fish_spawner = 24228;
constexpr int cu_monster_fish = 24229;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm died_from_fish_damage {76130}; // "died from fish damage"
constexpr game::StrImm fish_bite_wav {61966}; // "fish/bite.wav"
constexpr game::StrImm fish_death_wav {61967}; // "fish/death.wav"
constexpr game::StrImm fish_idle_wav {61965}; // "fish/idle.wav"
constexpr game::StrImm monster_fish {53523}; // "monster_fish"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm progs_fish_mdl {55471}; // "progs/fish.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm was_fed_to_the_rotfish {76131}; // "was fed to the Rotfish"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_fish.qc:71
static void cu_f_run1_act (Ent)
{
	QCPP_VM ();
	// void() cu_f_run1 =[ $swim1, cu_f_run2 ] {cu_nmfast(); cu_ai_run(12);
	float cu_r;
	bool t0;
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (12.0f);
	// float cu_r = 0.33;
	cu_r = 0.330000013f;
	// if (cu_skill == 3) cu_r = 0.2; // lots of fast fish on nightmare makes a racket
	if (G->cu_skill == 3.0f)
	{
		cu_r = 0.200000003f;
	}
	// if (random() < cu_r)
	t0 = qbi::random () < cu_r;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "fish/idle.wav", 1, cu_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::fish_idle_wav, 1.0f, qk::ATTN_NORM);
	}
	// cu_fish_check_attack(); // calling this after ai_run is such a hack
	qc::cu_fish_check_attack ();
	// }
}

// copper/cu_m_fish.qc:92
void cu_fish_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_melee);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_ldmg;
	int t0;
	// if (!self.enemy || !cu_alive(self.enemy))
	t0 = QI (QCPP_ENOT (E (G->self)->enemy));
	if (!t0)
	{
		t1 = !qc::cu_alive (Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (QF (t0) || t1)
	{
		// return;  // removed before stroke
		return;
	}
	// if (vlen(self.enemy.origin - self.origin) > 60)
	t0 = QI (qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin) > 60.0f);
	if (t0)
	{
		// self.think = cu_f_run1;
		game::self ().set (&qfields::think, G->cu_f_run1);
		// cu_ai_attack_finished(1);
		qc::cu_ai_attack_finished (game::self (), 1.0f);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "fish/bite.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::fish_bite_wav, 1.0f, qk::ATTN_NORM);
	// cu_ldmg = 6 + random() * 6;
	t0 = QI (qbi::random () * 6.0f);
	cu_ldmg = 6.0f + QF (t0);
	// cu_T_Damage (self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, qk::cu_DMGTYPE_MELEE);
	// }
}

// copper/cu_m_fish.qc:116
float cu_fish_checkdash (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_checkdash);
	bool t0;
	// if (cu_skill != 3)
	if (G->cu_skill != 3.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_enemy_range != cu_RANGE_NEAR || !cu_infront(self.enemy))
	if (G->cu_enemy_range != qk::RANGE_NEAR || !qc::cu_infront (self, self->enemy))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (random() < 0.3)
	t0 = qbi::random () < 0.300000012f;
	if (t0)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_m_fish.qc:127
void cu_fish_checkcontinuedash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_checkcontinuedash);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (vlen(self.origin - self.enemy.origin) < 60)
	t0 = QI (qbi::vlen (E (G->self)->origin - E (E (G->self)->enemy)->origin) < 60.0f);
	if (t0)
	{
		// if(cu_infront(self.enemy))
		t0 = QI (qc::cu_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f);
		if (t0)
		{
			// cu_f_attack3();
			game::playFrame (G->cu_f_attack3);
			// return;
			return;
		}
		// cu_f_run1();
		game::playFrame (G->cu_f_run1);
		// return;
		return;
	}
	// if (!cu_ai_fishmovecheck() || self.velocity != self.cu_oldvelocity)
	t0 = QI (!qc::cu_ai_fishmovecheck (game::self ()));
	if (!t0)
	{
		t1 = qvne (E (G->self)->velocity, E (G->self)->cu_oldvelocity);
	}
	if (QF (t0) || t1)
	{
		// cu_f_run1();
		game::playFrame (G->cu_f_run1);
		// return;
		return;
	}
	// }
}

// copper/cu_m_fish.qc:144
void cu_f_dash (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_dash);
	glm::vec3 v0;
	// cu_ai_face();
	qc::cu_ai_face (self);
	// cu_ai_face();
	qc::cu_ai_face (self);
	// self.velocity = normalize(cu_enemy_vispos() - self.origin) * 300;
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	v0 = qbi::normalize (QV (OFS_RETURN) - self->origin) * 300.0f;
	self.set (&qfields::velocity, v0);
	// self.cu_oldvelocity = self.velocity;
	self.set (&qfields::cu_oldvelocity, self->velocity);
	// cu_f_dash1();
	game::playFrame (G->cu_f_dash1, self);
	// }
}

// copper/cu_m_fish.qc:153
static void cu_f_dash1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_f_dash1 =[ $swim1, cu_f_dash2 ] {
	bool t0;
	// if (random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "fish/idle.wav", 1, cu_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::fish_idle_wav, 1.0f, qk::ATTN_NORM);
	}
	// }
}

// copper/cu_m_fish.qc:166
void cu_f_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_f_attack);
	float cu_r;
	// cu_r = random();
	cu_r = qbi::random ();
	// if (cu_r<0.33)
	if (cu_r < 0.330000013f)
	{
		// cu_f_attack1();
		game::playFrame (G->cu_f_attack1);
		// }
		return;
	}
	// else if (cu_r<0.66)
	if (cu_r < 0.660000026f)
	{
		// cu_f_attack7();
		game::playFrame (G->cu_f_attack7);
		// }
		return;
	}
	// cu_f_attack13();
	game::playFrame (G->cu_f_attack13);
	// }
}

// copper/cu_m_fish.qc:229
void cu_fish_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_pain);
	// if (time < self.cu_pain_finished) return;
	if (G->time < self->cu_pain_finished)
	{
		return;
	}
	// cu_f_pain1 ();
	game::playFrame (G->cu_f_pain1, self);
	// cu_PainFinished(1);
	qc::cu_PainFinished (self, 1.0f);
	// }
}

// copper/cu_m_fish.qc:236
void cu_fish_throwgib (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_throwgib);
	float t3;
	int cu_meat;
	glm::vec3 cu_mvel;
	// cu_mvel_x = random() * 256 - 128;
	t3 = qbi::random () * 256.0f;
	cu_mvel.x = t3 - 128.0f;
	// cu_mvel_y = random() * 256 - 128;
	t3 = qbi::random () * 256.0f;
	cu_mvel.y = t3 - 128.0f;
	// cu_mvel_z = random() * 256;
	cu_mvel.z = qbi::random () * 256.0f;
	// cu_meat = cu_ThrowGib("progs/zom_gib.mdl", cu_mvel);
	cu_meat = qc::cu_ThrowGib (self, qstr::progs_zom_gib_mdl, cu_mvel).ofs ();
	// cu_meat.cu_lifetime_finished = time + 1;
	Ent (cu_meat).set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	// }
}

// copper/cu_m_fish.qc:249
void cu_fish_gib (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_gib);
	glm::vec3 cu_org;
	// cu_org = self.origin - '0 0 8';
	cu_org = self->origin - glm::vec3 (0.0f, 0.0f, 8.0f);
	// particle(cu_org + '-12 12 12', '-24 24 24', 73, 24);
	bi::particle (cu_org + glm::vec3 (-12.0f, 12.0f, 12.0f), glm::vec3 (-24.0f, 24.0f, 24.0f), 73.0f, 24.0f);
	// particle(cu_org + '12 12 12',  '24 24 24', 73, 24);
	bi::particle (cu_org + glm::vec3 (12.0f, 12.0f, 12.0f), glm::vec3 (24.0f, 24.0f, 24.0f), 73.0f, 24.0f);
	// particle(cu_org + '-12 -12 12', '-24 -24 24', 73, 24);
	bi::particle (cu_org + glm::vec3 (-12.0f, -12.0f, 12.0f), glm::vec3 (-24.0f, -24.0f, 24.0f), 73.0f, 24.0f);
	// particle(cu_org + '12 -12 12', '24 -24 24', 73, 24);
	bi::particle (cu_org + glm::vec3 (12.0f, -12.0f, 12.0f), glm::vec3 (24.0f, -24.0f, 24.0f), 73.0f, 24.0f);
	// particle(cu_org + '-12 12 -12', '-24 24 -24', 73, 24);
	bi::particle (cu_org + glm::vec3 (-12.0f, 12.0f, -12.0f), glm::vec3 (-24.0f, 24.0f, -24.0f), 73.0f, 24.0f);
	// particle(cu_org + '12 12 -12', '24 24 -24', 73, 24);
	bi::particle (cu_org + glm::vec3 (12.0f, 12.0f, -12.0f), glm::vec3 (24.0f, 24.0f, -24.0f), 73.0f, 24.0f);
	// particle(cu_org + '-12 -12 -12', '-24 -24 -24', 73, 24);
	bi::particle (cu_org + glm::vec3 (-12.0f, -12.0f, -12.0f), glm::vec3 (-24.0f, -24.0f, -24.0f), 73.0f, 24.0f);
	// particle(cu_org + '12 -12 -12', '24 -24 -24', 73, 24);
	bi::particle (cu_org + glm::vec3 (12.0f, -12.0f, -12.0f), glm::vec3 (24.0f, -24.0f, -24.0f), 73.0f, 24.0f);
	// sound (self, cu_CHAN_VOICE, "player/tornoff2.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::player_tornoff2_wav, 1.0f, qk::ATTN_NORM);
	// cu_fish_throwgib();
	qc::cu_fish_throwgib (self);
	// cu_fish_throwgib();
	qc::cu_fish_throwgib (self);
	// cu_fish_throwgib();
	qc::cu_fish_throwgib (self);
	// remove(self);
	bi::remove (self);
	// }
}

// copper/cu_m_fish.qc:272
void cu_fish_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_die);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if (self.health < -30)
	if (self->health < -30.0f)
	{
		// self.think = cu_fish_gib;
		self.set (&qfields::think, G->cu_fish_gib);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "fish/death.wav", 1, cu_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::fish_death_wav, 1.0f, qk::ATTN_NORM);
	// cu_f_death1();
	game::playFrame (G->cu_f_death1);
	// }
}

// copper/cu_m_fish.qc:291
float cu_fish_check_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fish_check_attack);
	float t2;
	int t1;
	glm::vec3 cu_tgt;
	// if (self.enemy.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO) || self.enemy.deadflag == cu_DEAD_SPECTATING)
	t1 = QI ((float)((int)E (E (G->self)->enemy)->cu_customflags & (int)2112.0f));
	t2 = QF (t1) != 0.0f;
	if (!QI (t2))
	{
		t2 = E (E (G->self)->enemy)->deadflag == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF (t1) || t2)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (pointcontents(self.origin) == cu_CONTENT_EMPTY) // airfish
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_EMPTY)
	{
		// if (self.enemy.waterlevel >= cu_WL_EYES) return cu_FALSE; // enemy is in a liquid and i'm not
		if (!(E (E (G->self)->enemy)->waterlevel >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
			goto s825080;
		return 0.0f;
	}
	// if (self.enemy.waterlevel <= cu_WL_FEET) return cu_FALSE; // enemy is out of liquid
	if (E (E (G->self)->enemy)->waterlevel <= qk::cu_WL_FEET)
	{
		return 0.0f;
	}
	// if (cu_enemy_range > cu_RANGE_MELEE) return cu_FALSE;
s825080:
	if (G->cu_enemy_range > qk::RANGE_MELEE)
	{
		return 0.0f;
	}
	// vector cu_tgt = self.enemy.origin - self.origin;
	cu_tgt = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// cu_tgt_z *= 0.75; // fish can bite from above or below
	cu_tgt.z = cu_tgt.z * 0.75f;
	// if (vlen((cu_tgt)) > 60) return cu_FALSE;
	t1 = QI (qbi::vlen (cu_tgt) > 60.0f);
	if (t1)
	{
		return 0.0f;
	}
	// self.cu_th_melee();
	QCALLD (E (G->self)->cu_th_melee);
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_m_fish.qc:322
void cu_monster_fish_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_fish_spawn);
	int t0, t1;
	// self.classname = "monster_fish";
	game::self ().set (&qfields::classname, qstr::monster_fish);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/fish.mdl");
	bi::setmodel (G->self, qstr::progs_fish_mdl);
	// setsize (self, '-16 -16 -16', '16 16 16');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	t1 = QCPP_ADDRESS (G->self, fld::cu_customflags, 825111);
	QCPP_STOREP (t1, QI ((float)((int)E (G->self)->cu_customflags | (int)qk::cu_CFL_MELEEONLY)));
	// self.cu_th_stand = cu_f_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_f_stand1);
	// self.cu_th_walk = cu_f_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_f_walk1);
	// self.cu_th_run = cu_f_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_f_run1);
	// self.cu_th_die = cu_fish_die;
	game::self ().set (&qfields::cu_th_die, G->cu_fish_die);
	// self.cu_th_pain = cu_fish_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_fish_pain);
	// self.cu_th_melee = cu_f_attack;
	game::self ().set (&qfields::cu_th_melee, G->cu_f_attack);
	// self.cu_th_checkattack = cu_fish_check_attack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_fish_check_attack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// if (cu_skill == 3 && random() < 0.5)
		t0 = QI (G->cu_skill == 3.0f);
		if (t0)
		{
			t1 = QI (qbi::random () < 0.5f);
		}
		if (QF (t0) && QF (t1))
		{
			// self.deathtype = "died from fish damage";
			game::self ().set (&qfields::deathtype, qstr::died_from_fish_damage);
			// else
			// self.deathtype = "was fed to the Rotfish";
		}
		else
		{
			game::self ().set (&qfields::deathtype, qstr::was_fed_to_the_rotfish);
			// cu_nmspeed(0.055); // look at 'em go
		}
	}
	qc::cu_nmspeed (game::self (), 0.0549999997f);
	// cu_swimmonster_start ();
	qc::cu_swimmonster_start ();
	// }
}

// copper/cu_m_fish.qc:357
void cu_monster_fish_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_fish_spawner);
	// void() cu_monster_fish_spawner = {cu_mon_spawner_use(cu_monster_fish_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_fish_spawn);
}

/*cu:QUAKED monster_fish (1 0 0) (-16 -16 -16) (16 16 16) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Rotfish, 35 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry
"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
*/
// copper/cu_m_fish.qc:378
void cu_monster_fish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_fish);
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
	// precache_model2 ("progs/fish.mdl");
	bi::precache_model2 (qstr::progs_fish_mdl);
	// precache_model ("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// precache_sound2 ("fish/death.wav");
	bi::precache_sound2 (qstr::fish_death_wav);
	// precache_sound2 ("fish/bite.wav");
	bi::precache_sound2 (qstr::fish_bite_wav);
	// precache_sound2 ("fish/idle.wav");
	bi::precache_sound2 (qstr::fish_idle_wav);
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// setsize (self, '-16 -16 -16', '16 16 16');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	// setorigin(self,self.origin - '0 0 8');
	bi::setorigin (G->self, E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 8.0f));
	// if ( cu_monster_spawnsetup( cu_monster_fish_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_fish_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_fish_spawn();
	qc::cu_monster_fish_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_fish[] = {
	// copper/cu_m_fish.qc:33
	{fnum::cu_f_stand1, 39, fnum::cu_f_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $swim1
	{fnum::cu_f_stand2, 40, fnum::cu_f_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $swim2
	{fnum::cu_f_stand3, 41, fnum::cu_f_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $swim3
	{fnum::cu_f_stand4, 42, fnum::cu_f_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $swim4
	{fnum::cu_f_stand5, 43, fnum::cu_f_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $swim5
	{fnum::cu_f_stand6, 44, fnum::cu_f_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $swim6
	{fnum::cu_f_stand7, 45, fnum::cu_f_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $swim7
	{fnum::cu_f_stand8, 46, fnum::cu_f_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $swim8
	{fnum::cu_f_stand9, 47, fnum::cu_f_stand10, [] (Ent) { qc::cu_ai_stand (); }}, // $swim9
	{fnum::cu_f_stand10, 48, fnum::cu_f_stand11, [] (Ent) { qc::cu_ai_stand (); }}, // $swim10
	{fnum::cu_f_stand11, 49, fnum::cu_f_stand12, [] (Ent) { qc::cu_ai_stand (); }}, // $swim11
	{fnum::cu_f_stand12, 50, fnum::cu_f_stand13, [] (Ent) { qc::cu_ai_stand (); }}, // $swim12
	{fnum::cu_f_stand13, 51, fnum::cu_f_stand14, [] (Ent) { qc::cu_ai_stand (); }}, // $swim13
	{fnum::cu_f_stand14, 52, fnum::cu_f_stand15, [] (Ent) { qc::cu_ai_stand (); }}, // $swim14
	{fnum::cu_f_stand15, 53, fnum::cu_f_stand16, [] (Ent) { qc::cu_ai_stand (); }}, // $swim15
	{fnum::cu_f_stand16, 54, fnum::cu_f_stand17, [] (Ent) { qc::cu_ai_stand (); }}, // $swim16
	{fnum::cu_f_stand17, 55, fnum::cu_f_stand18, [] (Ent) { qc::cu_ai_stand (); }}, // $swim17
	{fnum::cu_f_stand18, 56, fnum::cu_f_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $swim18

	// copper/cu_m_fish.qc:52
	{fnum::cu_f_walk1, 39, fnum::cu_f_walk2, [] (Ent) { qc::cu_ai_walk (5.0f); }}, // $swim1
	{fnum::cu_f_walk2, 40, fnum::cu_f_walk3, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $swim2
	{fnum::cu_f_walk3, 41, fnum::cu_f_walk4, [] (Ent) { qc::cu_ai_walk (7.0f); }}, // $swim3
	{fnum::cu_f_walk4, 42, fnum::cu_f_walk5, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $swim4
	{fnum::cu_f_walk5, 43, fnum::cu_f_walk6, [] (Ent) { qc::cu_ai_walk (9.0f); }}, // $swim5
	{fnum::cu_f_walk6, 44, fnum::cu_f_walk7, [] (Ent) { qc::cu_ai_walk (10.0f); }}, // $swim6
	{fnum::cu_f_walk7, 45, fnum::cu_f_walk8, [] (Ent) { qc::cu_ai_walk (9.0f); }}, // $swim7
	{fnum::cu_f_walk8, 46, fnum::cu_f_walk9, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $swim8
	{fnum::cu_f_walk9, 47, fnum::cu_f_walk10, [] (Ent) { qc::cu_ai_walk (7.0f); }}, // $swim9
	{fnum::cu_f_walk10, 48, fnum::cu_f_walk11, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $swim10
	{fnum::cu_f_walk11, 49, fnum::cu_f_walk12, [] (Ent) { qc::cu_ai_walk (5.0f); }}, // $swim11
	{fnum::cu_f_walk12, 50, fnum::cu_f_walk13, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $swim12
	{fnum::cu_f_walk13, 51, fnum::cu_f_walk14, [] (Ent) { qc::cu_ai_walk (7.0f); }}, // $swim13
	{fnum::cu_f_walk14, 52, fnum::cu_f_walk15, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $swim14
	{fnum::cu_f_walk15, 53, fnum::cu_f_walk16, [] (Ent) { qc::cu_ai_walk (9.0f); }}, // $swim15
	{fnum::cu_f_walk16, 54, fnum::cu_f_walk17, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $swim16
	{fnum::cu_f_walk17, 55, fnum::cu_f_walk18, [] (Ent) { qc::cu_ai_walk (7.0f); }}, // $swim17
	{fnum::cu_f_walk18, 56, fnum::cu_f_walk1, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $swim18

	// copper/cu_m_fish.qc:71
	{fnum::cu_f_run1, 39, fnum::cu_f_run2, cu_f_run1_act}, // $swim1
	{fnum::cu_f_run2, 41, fnum::cu_f_run3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (14.0f); qc::cu_fish_check_attack (); }}, // $swim3
	{fnum::cu_f_run3, 43, fnum::cu_f_run4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (16.0f); qc::cu_fish_check_attack (); }}, // $swim5
	{fnum::cu_f_run4, 45, fnum::cu_f_run5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (14.0f); qc::cu_fish_check_attack (); }}, // $swim7
	{fnum::cu_f_run5, 47, fnum::cu_f_run6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (12.0f); qc::cu_fish_check_attack (); }}, // $swim9
	{fnum::cu_f_run6, 49, fnum::cu_f_run7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (14.0f); qc::cu_fish_check_attack (); }}, // $swim11
	{fnum::cu_f_run7, 51, fnum::cu_f_run8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (16.0f); qc::cu_fish_check_attack (); }}, // $swim13
	{fnum::cu_f_run8, 53, fnum::cu_f_run9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (14.0f); qc::cu_fish_check_attack (); }}, // $swim15
	{fnum::cu_f_run9, 55, fnum::cu_f_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (12.0f); qc::cu_fish_check_attack (); }}, // $swim17

	// copper/cu_m_fish.qc:153
	{fnum::cu_f_dash1, 39, fnum::cu_f_dash2, cu_f_dash1_act}, // $swim1
	{fnum::cu_f_dash2, 41, fnum::cu_f_dash3, [] (Ent) { qc::cu_fish_checkcontinuedash (); }}, // $swim3
	{fnum::cu_f_dash3, 44, fnum::cu_f_dash4, [] (Ent) { qc::cu_fish_checkcontinuedash (); }}, // $swim6
	{fnum::cu_f_dash4, 48, fnum::cu_f_dash5, [] (Ent) { qc::cu_fish_checkcontinuedash (); }}, // $swim10
	{fnum::cu_f_dash5, 50, fnum::cu_f_dash6, [] (Ent) { qc::cu_fish_checkcontinuedash (); }}, // $swim12
	{fnum::cu_f_dash6, 52, fnum::cu_f_dash7, [] (Ent) { qc::cu_fish_checkcontinuedash (); }}, // $swim14
	{fnum::cu_f_dash7, 54, fnum::cu_f_dash1, [] (Ent) { qc::cu_fish_checkcontinuedash (); }}, // $swim16

	// copper/cu_m_fish.qc:177
	{fnum::cu_f_attack1, 0, fnum::cu_f_attack2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack1
	{fnum::cu_f_attack2, 1, fnum::cu_f_attack3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack2
	{fnum::cu_f_attack3, 2, fnum::cu_f_attack4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_fish_melee (); }}, // $attack3
	{fnum::cu_f_attack4, 3, fnum::cu_f_attack5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack4
	{fnum::cu_f_attack5, 4, fnum::cu_f_attack6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack5
	{fnum::cu_f_attack6, 5, fnum::cu_f_attack7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack6
	{fnum::cu_f_attack7, 6, fnum::cu_f_attack8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack7
	{fnum::cu_f_attack8, 7, fnum::cu_f_attack9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack8
	{fnum::cu_f_attack9, 8, fnum::cu_f_attack10, [] (Ent self) { qc::cu_nmfast (self); qc::cu_fish_melee (); }}, // $attack9
	{fnum::cu_f_attack10, 9, fnum::cu_f_attack11, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack10
	{fnum::cu_f_attack11, 10, fnum::cu_f_attack12, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack11
	{fnum::cu_f_attack12, 11, fnum::cu_f_attack13, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack12
	{fnum::cu_f_attack13, 12, fnum::cu_f_attack14, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack13
	{fnum::cu_f_attack14, 13, fnum::cu_f_attack15, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack14
	{fnum::cu_f_attack15, 14, fnum::cu_f_attack16, [] (Ent self) { qc::cu_nmfast (self); qc::cu_fish_melee (); }}, // $attack15
	{fnum::cu_f_attack16, 15, fnum::cu_f_attack17, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack16
	{fnum::cu_f_attack17, 16, fnum::cu_f_attack18, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack17
	{fnum::cu_f_attack18, 17, fnum::cu_f_attack1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack18

	// copper/cu_m_fish.qc:196
	{fnum::cu_f_death1, 18, fnum::cu_f_death2}, // $death1
	{fnum::cu_f_death2, 19, fnum::cu_f_death3}, // $death2
	{fnum::cu_f_death3, 20, fnum::cu_f_death4}, // $death3
	{fnum::cu_f_death4, 21, fnum::cu_f_death5}, // $death4
	{fnum::cu_f_death5, 22, fnum::cu_f_death6}, // $death5
	{fnum::cu_f_death6, 23, fnum::cu_f_death7}, // $death6
	{fnum::cu_f_death7, 24, fnum::cu_f_death8}, // $death7
	{fnum::cu_f_death8, 25, fnum::cu_f_death9}, // $death8
	{fnum::cu_f_death9, 26, fnum::cu_f_death10}, // $death9
	{fnum::cu_f_death10, 27, fnum::cu_f_death11}, // $death10
	{fnum::cu_f_death11, 28, fnum::cu_f_death12}, // $death11
	{fnum::cu_f_death12, 29, fnum::cu_f_death13}, // $death12
	{fnum::cu_f_death13, 30, fnum::cu_f_death14}, // $death13
	{fnum::cu_f_death14, 31, fnum::cu_f_death15}, // $death14
	{fnum::cu_f_death15, 32, fnum::cu_f_death16}, // $death15
	{fnum::cu_f_death16, 33, fnum::cu_f_death17}, // $death16
	{fnum::cu_f_death17, 34, fnum::cu_f_death18}, // $death17
	{fnum::cu_f_death18, 35, fnum::cu_f_death19}, // $death18
	{fnum::cu_f_death19, 36, fnum::cu_f_death20}, // $death19
	{fnum::cu_f_death20, 37, fnum::cu_f_death21}, // $death20
	{fnum::cu_f_death21, 38, fnum::cu_SUB_Null}, // $death21

	// copper/cu_m_fish.qc:218
	{fnum::cu_f_pain1, 57, fnum::cu_f_pain2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_nop (self); }}, // $pain1
	{fnum::cu_f_pain2, 58, fnum::cu_f_pain3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 6.0f); }}, // $pain2
	{fnum::cu_f_pain3, 59, fnum::cu_f_pain4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 6.0f); }}, // $pain3
	{fnum::cu_f_pain4, 60, fnum::cu_f_pain5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 6.0f); }}, // $pain4
	{fnum::cu_f_pain5, 61, fnum::cu_f_pain6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 6.0f); }}, // $pain5
	{fnum::cu_f_pain6, 62, fnum::cu_f_pain7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 6.0f); }}, // $pain6
	{fnum::cu_f_pain7, 63, fnum::cu_f_pain8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 6.0f); }}, // $pain7
	{fnum::cu_f_pain8, 64, fnum::cu_f_pain9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 6.0f); }}, // $pain8
	{fnum::cu_f_pain9, 65, fnum::cu_f_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 6.0f); }}, // $pain9
};
// clang-format on
extern const game::FrameTable cu_m_fish_frames {frames_cu_m_fish, (int)Q_COUNTOF (frames_cu_m_fish)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_fish_melee ()
{
	float* const qg = qcvm->globals;
	qc::cu_fish_melee ();
	QCPP_DONEG ();
}
void cu_fish_checkdash ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_fish_checkdash (game::self ());
}
void cu_fish_checkcontinuedash ()
{
	float* const qg = qcvm->globals;
	qc::cu_fish_checkcontinuedash ();
	QCPP_DONEG ();
}
void cu_f_dash ()
{
	float* const qg = qcvm->globals;
	qc::cu_f_dash (game::self ());
	QCPP_DONEG ();
}
void cu_f_attack ()
{
	float* const qg = qcvm->globals;
	qc::cu_f_attack ();
	QCPP_DONEG ();
}
void cu_fish_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_fish_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_fish_throwgib ()
{
	float* const qg = qcvm->globals;
	qc::cu_fish_throwgib (game::self ());
	QCPP_DONEG ();
}
void cu_fish_gib ()
{
	float* const qg = qcvm->globals;
	qc::cu_fish_gib (game::self ());
	QCPP_DONEG ();
}
void cu_fish_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_fish_die (game::self ());
	QCPP_DONEG ();
}
void cu_fish_check_attack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_fish_check_attack ();
}
void cu_monster_fish_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_fish_spawn ();
	QCPP_DONEG ();
}
void cu_monster_fish_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_fish_spawner ();
	QCPP_DONEG ();
}
void cu_monster_fish ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_fish ();
	QCPP_DONEG ();
}
} // namespace qct
