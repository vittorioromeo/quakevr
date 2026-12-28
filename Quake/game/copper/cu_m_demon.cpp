// cu_m_demon.cpp -- the game code of QuakeC's copper/cu_m_demon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_demon.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_demon.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_demon1_stand1 = 22927;
constexpr int cu_demon1_stand2 = 22928;
constexpr int cu_demon1_stand3 = 22929;
constexpr int cu_demon1_stand4 = 22930;
constexpr int cu_demon1_stand5 = 22931;
constexpr int cu_demon1_stand6 = 22932;
constexpr int cu_demon1_stand7 = 22933;
constexpr int cu_demon1_stand8 = 22934;
constexpr int cu_demon1_stand9 = 22935;
constexpr int cu_demon1_stand10 = 22936;
constexpr int cu_demon1_stand11 = 22937;
constexpr int cu_demon1_stand12 = 22938;
constexpr int cu_demon1_stand13 = 22939;
constexpr int cu_demon1_walk1 = 22940;
constexpr int cu_demon1_walk2 = 22941;
constexpr int cu_demon1_walk3 = 22942;
constexpr int cu_demon1_walk4 = 22943;
constexpr int cu_demon1_walk5 = 22944;
constexpr int cu_demon1_walk6 = 22945;
constexpr int cu_demon1_walk7 = 22946;
constexpr int cu_demon1_walk8 = 22947;
constexpr int cu_demon1_run1 = 22949;
constexpr int cu_demon1_run2 = 22950;
constexpr int cu_demon1_run3 = 22951;
constexpr int cu_demon1_run4 = 22952;
constexpr int cu_demon1_run5 = 22953;
constexpr int cu_demon1_run6 = 22954;
constexpr int cu_demon1_charge1 = 22955;
constexpr int cu_demon1_charge2 = 22956;
constexpr int cu_demon1_charge3 = 22957;
constexpr int cu_demon1_charge4 = 22958;
constexpr int cu_demon1_charge5 = 22959;
constexpr int cu_demon1_charge6 = 22960;
constexpr int cu_demon1_pain1 = 22961;
constexpr int cu_demon1_pain2 = 22962;
constexpr int cu_demon1_pain3 = 22963;
constexpr int cu_demon1_pain4 = 22964;
constexpr int cu_demon1_pain5 = 22965;
constexpr int cu_demon1_pain6 = 22966;
constexpr int cu_demon1_pain = 22967;
constexpr int cu_demon1_die1 = 22968;
constexpr int cu_demon1_die2 = 22969;
constexpr int cu_demon1_die3 = 22970;
constexpr int cu_demon1_die4 = 22971;
constexpr int cu_demon1_die5 = 22972;
constexpr int cu_demon1_die6 = 22973;
constexpr int cu_demon1_die7 = 22974;
constexpr int cu_demon1_die8 = 22975;
constexpr int cu_demon1_die9 = 22976;
constexpr int cu_demon_die = 22977;
constexpr int cu_demon1_jumpabort = 22978;
constexpr int cu_demon1_jump1 = 22979;
constexpr int cu_demon1_jump2 = 22980;
constexpr int cu_demon1_jump3 = 22981;
constexpr int cu_demon1_jump4 = 22982;
constexpr int cu_demon1_jump5 = 22983;
constexpr int cu_demon1_jump6 = 22984;
constexpr int cu_demon1_jump7 = 22985;
constexpr int cu_demon1_jump8 = 22986;
constexpr int cu_demon1_jump9 = 22987;
constexpr int cu_demon1_jump10 = 22988;
constexpr int cu_demon1_jump11 = 22989;
constexpr int cu_demon1_jump12 = 22990;
constexpr int cu_demon1_airthink = 22991;
constexpr int cu_Demon_JumpTouchGround = 22992;
constexpr int cu_Demon_JumpTouch = 22993;
constexpr int cu_Demon_Jump = 22994;
constexpr int cu_Demon_JumpSweep = 22995;
constexpr int cu_CheckDemonJumpClearance = 22996;
constexpr int cu_CheckDemonJump = 22997;
constexpr int cu_demon1_atta1 = 22998;
constexpr int cu_demon1_atta2 = 22999;
constexpr int cu_demon1_atta3 = 23000;
constexpr int cu_demon1_atta4 = 23001;
constexpr int cu_demon1_atta5 = 23002;
constexpr int cu_demon1_atta6 = 23003;
constexpr int cu_demon1_atta7 = 23004;
constexpr int cu_demon1_atta8 = 23005;
constexpr int cu_demon1_atta9 = 23006;
constexpr int cu_demon1_atta10 = 23007;
constexpr int cu_demon1_atta11 = 23008;
constexpr int cu_demon1_atta12 = 23009;
constexpr int cu_demon1_atta13 = 23010;
constexpr int cu_demon1_atta14 = 23011;
constexpr int cu_demon1_atta15 = 23012;
constexpr int cu_CheckDemonMelee = 23013;
constexpr int cu_Demon_Melee = 23014;
constexpr int cu_DemonCheckAttack = 23015;
constexpr int cu_monster_demon_spawn = 23016;
constexpr int cu_monster_demon_spawner = 23017;
constexpr int cu_monster_demon1 = 23018;
constexpr int cu_SUB_Null = 21828;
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
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm was_eviscerated_by_a_fiend {76052}; // "was eviscerated by a Fiend"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_demon.qc:59
static void cu_demon1_walk1_act (Ent)
{
	QCPP_VM ();
	// void() cu_demon1_walk1 =[ $walk1,  cu_demon1_walk2 ] {
	bool t0;
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "demon/idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::demon_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(8);
	qc::cu_ai_walk (8.0f);
	// }
}

// copper/cu_m_demon.qc:105
static void cu_demon1_run6_act (Ent)
{
	QCPP_VM ();
	// void() cu_demon1_run6 = [ $run6, cu_demon1_run1 ] { cu_nmfast(); cu_ai_run(36);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (36.0f);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random () < 0.200000003f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "demon/idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::demon_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_demon.qc:126
void cu_demon1_pain (Ent self, Ent, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_pain);
	int t0;
	// if (self.touch == cu_Demon_JumpTouch)
	if (self->touch == G->cu_Demon_JumpTouch)
	{
		// return;
		return;
	}
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// if (random()*200 > cu_damage)
	t0 = QI (qbi::random () * 200.0f);
	if (QF (t0) > cu_damage)
	{
		// return;  // didn't flinch
		return;
	}
	// cu_PainFinished(1);
	qc::cu_PainFinished (self, 1.0f);
	// sound (self, cu_CHAN_VOICE, "demon/dpain1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::demon_dpain1_wav, 1.0f, G->TRUE_);
	// cu_demon1_pain1 ();
	game::playFrame (G->cu_demon1_pain1, self);
	// }
}

// copper/cu_m_demon.qc:155
void cu_demon_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon_die);
	// if (self.health < -80)
	if (self->health < -80.0f)
	{
		// cu_Gib ("progs/h_demon.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_demon_mdl, self->health);
		// return;
		return;
	}
	// cu_demon1_die1 ();
	game::playFrame (G->cu_demon1_die1, self);
	// }
}

// copper/cu_m_demon.qc:169
static void cu_demon1_jump1_act (Ent)
{
	QCPP_VM ();
	// void() cu_demon1_jump1 =[ $leap1,  cu_demon1_jump2 ]
	// cu_ai_face();
	qc::cu_ai_face (game::self ());
	// if (!self.height) {
	if (!QI (E (G->self)->height))
	{
		// cu_demon1_run1();
		game::playFrame (G->cu_demon1_run1);
		// return;
		return;
	}
	// cu_ai_attack_finished(0.5);
	qc::cu_ai_attack_finished (game::self (), 0.5f);
	// sound (self, cu_CHAN_VOICE, "demon/djump.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::demon_djump_wav, 1.0f, G->TRUE_);
	// cu_nmfast();
	qc::cu_nmfast (game::self ());
	// }
}

// copper/cu_m_demon.qc:195
static void cu_demon1_jump10_act (Ent self)
{
	QCPP_VM ();
	// void() cu_demon1_jump10 =[  $leap10, cu_demon1_airthink ] {cu_nmfast();
	qc::cu_nmfast (self);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.cu_lifetime_finished = time + 3;
	self.set (&qfields::cu_lifetime_finished, G->time + 3.0f);
	// }
}

// copper/cu_m_demon.qc:204
void cu_demon1_airthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_demon1_airthink);
	int t0, t1;
	// self.think = cu_demon1_airthink;
	game::self ().set (&qfields::think, G->cu_demon1_airthink);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 816462);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// if (time >= self.cu_lifetime_finished)
	if (G->time >= E (G->self)->cu_lifetime_finished)
	{
		// cu_demon1_jump1();
		game::playFrame (G->cu_demon1_jump1);
		// return;
		return;
	}
	// if (self.origin == self.oldorigin && self.flags & cu_FL_ONGROUND)
	t0 = QI (qveq (E (G->self)->origin, E (G->self)->oldorigin));
	if (t0)
	{
		t1 = QI ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_));
	}
	if (QF (t0) && QF (t1))
	{
		// cu_demon1_jump11();
		game::playFrame (G->cu_demon1_jump11);
		// return;
		return;
	}
	// self.oldorigin = self.origin;
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	// }
}

// copper/cu_m_demon.qc:224
void cu_Demon_JumpTouchGround (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_JumpTouchGround);
	float t0;
	// if (!(self.flags & cu_FL_ONGROUND)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_ONGROUND_)))
	{
		return;
	}
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// if (checkbottom(self))  // safely on ground
	t0 = bi::checkbottom (self) != 0.0f;
	if (QI (t0))
	{
		// if (time < self.cu_attack_finished)
		if (G->time < self->cu_attack_finished)
		{
			// cu_ai_attack_finished(1); // so don't keep doing it
			qc::cu_ai_attack_finished (self, 1.0f);
		}
		// cu_demon1_jump11();
		game::playFrame (G->cu_demon1_jump11, self);
		// return;
		return;
	}
	// self.think = cu_demon1_jump1;
	self.set (&qfields::think, G->cu_demon1_jump1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_m_demon.qc:249
void cu_Demon_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_JumpTouch);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_ldmg, t0;
	// if (self.health <= 0)
	if (E (G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// if ( vlen(self.velocity) > 300 )
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// if (other.classname != "player" || time > self.cu_touch_time) // fix for landing on the player's head
			t0 = QCPP_SNE (E (G->other)->classname, qstr::player);
			if (!QI (t0))
			{
				t1 = G->time > E (G->self)->cu_touch_time;
			}
			if (t0 || t1)
			{
				// if (other.classname == "player")
				if (QCPP_SEQ (E (G->other)->classname, qstr::player))
				{
					// self.cu_touch_time = time + 0.2;
					game::self ().set (&qfields::cu_touch_time, G->time + 0.200000003f);
				}
				// cu_ldmg = 40 + 10 * random();
				t0 = 10.0f * qbi::random ();
				cu_ldmg = 40.0f + t0;
				// cu_T_Damage(other, self, self, cu_ldmg); // fiend leap counts as a ranged attack
				qc::cu_T_Damage (G->other, G->self, G->self, cu_ldmg, 0.0f);
				// cu_ai_attack_finished(0); // free to keep going ham
				qc::cu_ai_attack_finished (game::self (), 0.0f);
			}
			// cu_Demon_JumpTouchGround();
		}
	}
	qc::cu_Demon_JumpTouchGround (game::self ());
	// }
}

// copper/cu_m_demon.qc:277
void cu_Demon_Jump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_Jump);
	glm::vec3 cu_leap, v0;
	// if (!self.speed) self.speed = cu_DEMON_LEAP_VEL;
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, G->ad_CG_OGRE);
	}
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// cu_leap = cu_SinCos(self.height);
	cu_leap = qc::cu_SinCos (self->height);
	// self.velocity = v_forward * cu_leap_y;
	self.set (&qfields::velocity, G->v_forward * cu_leap.y);
	// self.velocity_z = cu_leap_x;
	QSETF (self, fld::velocity_z, 816555, cu_leap.x);
	// self.velocity *= self.speed;
	v0 = self->velocity * self->speed;
	self.set (&qfields::velocity, v0);
	// self.touch = cu_Demon_JumpTouch;
	self.set (&qfields::touch, G->cu_Demon_JumpTouch);
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	self.set (&qfields::flags, qc::cu_not (self->flags, G->FL_ONGROUND_));
	// self.height = 0;
	self.set (&qfields::height, 0.0f);
	// }
}

// copper/cu_m_demon.qc:304
float cu_Demon_JumpSweep (Ent self, glm::vec3 cu_attack, float cu_ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_JumpSweep);
	float cu_headfails = F (77484); // (read before written on a path: the VM's slot)
	float cu_stepfails = F (77485); // (read before written on a path: the VM's slot)
	float cu_sweepdist, x, y, z;
	glm::vec3 cu_corner, cu_wmins, cu_dir, cu_arc, cu_hullsize;
	// float cu_sweepdist = 160;
	cu_sweepdist = 160.0f;
	// cu_arc = cu_SinCos(cu_ang - 1); // vert, horz
	cu_arc = qc::cu_SinCos (cu_ang - 1.0f);
	// cu_dir = cu_attack * cu_arc_y;
	cu_dir = cu_attack * cu_arc.y;
	// cu_dir_z = cu_arc_x;
	cu_dir.z = cu_arc.x;
	// cu_dir *= cu_sweepdist;
	cu_dir = cu_dir * cu_sweepdist;
	// traceline(self.origin, self.origin+cu_dir, cu_TRUE, self);
	bi::traceline (self->origin, self->origin + cu_dir, G->TRUE_, self);
	// if (trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_wmins = self.origin + self.mins + '0 0 0.1'; // just off the ground
	cu_wmins = (self->origin + self->mins) + glm::vec3 (0.0f, 0.0f, 0.100000001f);
	// cu_hullsize = cu_VEC_HULL2_MAX - cu_VEC_HULL2_MIN;
	cu_hullsize = glm::vec3 (64.0f, 64.0f, 88.0f);
	// for (x=0; x<=1; x+=1) for (y=0; y<=1; y+=1) for (z=0; z<=1; z+=1)
	x = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(x <= 1.0f))
			break;
		y = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(y <= 1.0f))
				break;
			z = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(z <= 1.0f))
					break;
				// cu_corner = cu_wmins + cu_vec_scale(cu_hullsize, cu_Vector(x, y, z));
				QSETV (OFS_RETURN, qc::cu_Vector (x, y, z));
				cu_corner = cu_wmins + qc::cu_vec_scale (cu_hullsize, QV (OFS_RETURN));
				// traceline(cu_corner, cu_corner+cu_dir, cu_TRUE, self);
				bi::traceline (cu_corner, cu_corner + cu_dir, G->TRUE_, self);
				// if (trace_fraction < 1 || trace_startsolid || trace_allsolid )
				if (((G->trace_fraction < 1.0f) || G->trace_startsolid) || G->trace_allsolid)
				{
					// if (z) cu_headfails++;
					if (z != 0.0f)
					{
						cu_headfails = cu_headfails + 1.0f;
						// else cu_stepfails++;
					}
					else
					{
						cu_stepfails = cu_stepfails + 1.0f;
						// }
					}
				}
				z = z + 1.0f;
			}
			y = y + 1.0f;
		}
		x = x + 1.0f;
	}
	// if (cu_headfails && cu_stepfails) return cu_FALSE;
	if (cu_headfails && cu_stepfails)
	{
		return 0.0f;
	}
	// if (cu_headfails) return cu_DEMON_BLOCKED_HEAD; // ceiling too low, should try to aim lower
	if (cu_headfails != 0.0f)
	{
		return G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	// if (cu_stepfails) return cu_DEMON_BLOCKED_TOE; // bottom blocked by a step or ledge, aim higher
	if (cu_stepfails != 0.0f)
	{
		return G->CONTENT_SOLID_;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_demon.qc:358
float cu_CheckDemonJumpClearance (Ent self, glm::vec3 cu_attack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDemonJumpClearance);
	float cu_try, cu_last, t0, t1;
	// cu_attack_z = 0;
	cu_attack.z = 0.0f;
	// cu_attack = normalize(cu_attack);
	cu_attack = qbi::normalize (cu_attack);
	// cu_try = cu_Demon_JumpSweep(cu_attack, self.height);
	cu_try = qc::cu_Demon_JumpSweep (self, cu_attack, self->height);
	// cu_last = cu_try;
	cu_last = cu_try;
	// while (cu_try < 0 && cu_try == cu_last)
	for (;;)
	{
		frame.loop ();
		t1 = cu_try == cu_last;
		if (!((cu_try < 0.0f) && t1))
			break;
		// if (cu_try == cu_DEMON_BLOCKED_HEAD && self.height >= 15)
		t0 = cu_try == G->MGH_HORDE_SQUAD_CAT_ERROR_;
		if (QI (t0))
		{
			t1 = self->height >= 15.0f;
		}
		if (t0 && t1)
		{
			// self.speed += 25;
			self.set (&qfields::speed, self->speed + 25.0f);
			// self.height -= 10;
			self.set (&qfields::height, self->height - 10.0f);
			// cu_try = cu_Demon_JumpSweep(cu_attack, self.height);
			cu_try = qc::cu_Demon_JumpSweep (self, cu_attack, self->height);
			// else if (cu_try == cu_DEMON_BLOCKED_TOE && self.height <= 35)
			continue;
		}
		t0 = cu_try == G->CONTENT_SOLID_;
		if (QI (t0))
		{
			t1 = self->height <= 35.0f;
		}
		if (!(t0 && t1))
			break;
		// self.height += 10;
		self.set (&qfields::height, self->height + 10.0f);
		// self.speed -= 25;
		self.set (&qfields::speed, self->speed - 25.0f);
		// cu_try = cu_Demon_JumpSweep(cu_attack, self.height);
		cu_try = qc::cu_Demon_JumpSweep (self, cu_attack, self->height);
	}
	// else break;
	// if (cu_try > 0)
	if (cu_try > 0.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// self.height = 0;
	self.set (&qfields::height, 0.0f);
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_demon.qc:404
float cu_CheckDemonJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDemonJump);
	float t5 = F (87872); // (read before written on a path: the VM's slot)
	float cu_d, cu_ang, t4;
	glm::vec3 cu_org, cu_dir, cu_tgt, angles;
	// if (!(self.flags & cu_FL_ONGROUND))
	if (!QI ((float)((int)self->flags & (int)G->FL_ONGROUND_)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_dir = self.enemy.origin - self.origin;
	cu_dir = E (self->enemy)->origin - self->origin;
	// cu_dir_z = cu_max(0, cu_dir_z * 2);
	cu_dir.z = qc::cu_max (0.0f, cu_dir.z * 2.0f);
	// cu_d = vlen(cu_dir);
	cu_d = qbi::vlen (cu_dir);
	// if (cu_d < 120) {//bprint("too close\n");
	if (cu_d < 120.0f)
	{
		// return cu_FALSE;}
		return 0.0f;
	}
	// if (cu_d > 360 && random() < 0.9) {//bprint("too far-ish\n");
	t4 = cu_d > 360.0f;
	if (QI (t4))
	{
		t5 = qbi::random () < 0.899999976f;
	}
	if (t4 && t5)
	{
		// return cu_FALSE;}
		return 0.0f;
	}
	// cu_org = self.origin;
	cu_org = self->origin;
	// cu_tgt = self.enemy.origin;
	cu_tgt = E (self->enemy)->origin;
	// if (!(self.enemy.flags & (cu_FL_ONGROUND|cu_FL_FLY)))
	if (!QI ((float)((int)E (self->enemy)->flags & (int)513.0f)))
	{
		// if (self.enemy.velocity_z > 0) return cu_FALSE;
		if (E (self->enemy)->velocity.z > 0.0f)
		{
			return 0.0f;
		}
		// traceline(cu_tgt,cu_tgt-'0 0 96',cu_TRUE,self.enemy);
		bi::traceline (cu_tgt, cu_tgt - glm::vec3 (0.0f, 0.0f, 96.0f), G->TRUE_, self->enemy);
		// if (trace_fraction == 1.0) return cu_FALSE;
		if (G->trace_fraction == 1.0f)
		{
			return 0.0f;
		}
		// cu_tgt = (cu_tgt + trace_endpos) * 0.5;
		cu_tgt = (cu_tgt + G->trace_endpos) * 0.5f;
	}
	// if (self.enemy.origin_z < self.origin_z - 16)
	if (E (self->enemy)->origin.z < (self->origin.z - 16.0f))
	{
		// cu_org_z += self.maxs_z;
		cu_org.z = cu_org.z + self->maxs.z;
		// cu_tgt_z += self.enemy.mins_z;
		cu_tgt.z = cu_tgt.z + E (self->enemy)->mins.z;
		// else if (self.enemy.origin_z > self.origin_z + 16)
	}
	else if (E (self->enemy)->origin.z > (self->origin.z + 16.0f))
	{
		// cu_org_z += self.mins_z;
		cu_org.z = cu_org.z + self->mins.z;
		// cu_tgt_z += self.enemy.maxs_z;
		cu_tgt.z = cu_tgt.z + E (self->enemy)->maxs.z;
	}
	// traceline(cu_org,cu_tgt,cu_TRUE,self);
	bi::traceline (cu_org, cu_tgt, G->TRUE_, self);
	// if (trace_fraction != 1.0){//bprint("not clear\n");
	if (G->trace_fraction != 1.0f)
	{
		// return cu_FALSE;}
		return 0.0f;
	}
	// cu_org = self.origin;
	cu_org = self->origin;
	// cu_d = cu_hdist(cu_tgt,cu_org);
	cu_d = qc::cu_hdist (cu_tgt, cu_org);
	// cu_tgt_z += cu_DEMON_LEAP_VVEL * (cu_d / cu_DEMON_LEAP_HVEL);
	cu_tgt.z = cu_tgt.z + (G->VR_THROW_MISSILE_SPEED_ * (cu_d / G->VR_TRAILER_CLEAN_RADIUS_));
	// cu_dir = normalize(cu_tgt - cu_org);
	cu_dir = qbi::normalize (cu_tgt - cu_org);
	// angles = vectoangles(cu_dir);
	angles = bi::vectoangles (cu_dir);
	// cu_ang = angles_x;
	cu_ang = angles.x;
	// if (cu_ang > 90) cu_ang -= 360;
	if (cu_ang > 90.0f)
	{
		cu_ang = cu_ang - 360.0f;
	}
	// if (cu_ang > 45 || cu_ang < -5 ){ //bprint("too steep\n");
	if ((cu_ang > 45.0f) || (cu_ang < -5.0f))
	{
		// return cu_FALSE;}
		return 0.0f;
	}
	// self.speed = cu_DEMON_LEAP_VEL;
	self.set (&qfields::speed, G->ad_CG_OGRE);
	// if (cu_ang < 8)
	if (cu_ang < 8.0f)
	{
		// self.speed -= (8-cu_ang) * 15; // super rough
		t4 = self->speed - ((8.0f - cu_ang) * 15.0f);
		self.set (&qfields::speed, t4);
		// cu_ang = 16 - cu_ang;
		cu_ang = 16.0f - cu_ang;
	}
	// self.height = cu_ang;
	self.set (&qfields::height, cu_ang);
	// return cu_CheckDemonJumpClearance(cu_dir);
	return qc::cu_CheckDemonJumpClearance (self, cu_dir);
}

// copper/cu_m_demon.qc:491
static void cu_demon1_atta15_act (Ent)
{
	QCPP_VM ();
	// void() cu_demon1_atta15 = [ $attacka15, cu_demon1_run1  ] {cu_nmfast(); cu_ai_charge(4);
	float t0;
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (4.0f);
	// cu_enemy_range = cu_range(self.enemy);
	G->cu_enemy_range = qc::cu_range (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// if (cu_CheckDemonMelee()) self.think = cu_demon1_atta1; // skip the one flash of run1, it makes the feet jump
	t0 = qc::cu_CheckDemonMelee (game::self ()) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::think, G->cu_demon1_atta1);
	}
	// }
}

// copper/cu_m_demon.qc:504
float cu_CheckDemonMelee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDemonMelee);
	bool t0, t1;
	// if ( !cu_alive(self.enemy) ||      // is dead
	t0 = !qc::cu_alive (self->enemy);
	// cu_enemy_range > cu_RANGE_MELEE ||   // can't reach
	t1 = G->cu_enemy_range > G->cVR_OffHand;
	t0 = t0 || t1;
	if (!t0)
	{
		// !cu_z_overlap(self.enemy) ||    // too high or low
		t1 = !qc::cu_z_overlap (self, self->enemy);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		// !cu_CanDamage(self.enemy, self.origin) )  // can't hit
		t1 = !qc::cu_CanDamage (self, self->enemy, self->origin);
	}
	if (t0 || t1)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_demon.qc:514
void cu_Demon_Melee (float cu_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Demon_Melee);
	float cu_ldmg;
	int t0;
	glm::vec3 cu_delta, v0;
	// cu_ai_face ();
	qc::cu_ai_face (game::self ());
	// walkmove (self.ideal_yaw, 12); // allow a little closing
	bi::walkmove (E (G->self)->ideal_yaw, 12.0f);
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
	// sound (self, cu_CHAN_WEAPON, "demon/dhit2.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::demon_dhit2_wav, 1.0f, G->TRUE_);
	// cu_ldmg = 10 + 5*random();
	t0 = QI (5.0f * qbi::random ());
	cu_ldmg = 10.0f + QF (t0);
	// cu_T_Damage (self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, G->FL_CLIENT_);
	// makevectors (self.angles);
	bi::makevectors (E (G->self)->angles);
	// cu_SpawnMeatSpray (self.origin + v_forward*16, cu_side * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	qc::cu_SpawnMeatSpray (v0, cu_side * G->v_right);
	// }
}

// copper/cu_m_demon.qc:539
float cu_DemonCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DemonCheckAttack);
	float t0;
	// if (time < self.cu_attack_finished) return cu_FALSE;
	if (G->time < self->cu_attack_finished)
	{
		return 0.0f;
	}
	// if (!cu_CheckClearAttack())
	t0 = qc::cu_CheckClearAttack (self);
	if (!QI (t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_CheckDemonMelee())
	t0 = qc::cu_CheckDemonMelee (self) != 0.0f;
	if (QI (t0))
	{
		// self.cu_attack_state = cu_AS_MELEE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_CheckDemonJump())
	t0 = qc::cu_CheckDemonJump (self) != 0.0f;
	if (QI (t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// self.speed = cu_DEMON_LEAP_VEL;
	self.set (&qfields::speed, G->ad_CG_OGRE);
	// self.height = 0;
	self.set (&qfields::height, 0.0f);
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_demon.qc:568
void cu_monster_demon_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_demon_spawn);
	// self.classname = "monster_demon1";
	game::self ().set (&qfields::classname, qstr::monster_demon1);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/demon.mdl");
	bi::setmodel (G->self, qstr::progs_demon_mdl);
	// setsize (self, cu_VEC_HULL2_MIN, '32 32 40');
	bi::setsize (G->self, G->VEC_HULL2_MIN_, glm::vec3 (32.0f, 32.0f, 40.0f));
	// self.health = 300;
	game::self ().set (&qfields::health, 300.0f);
	// self.yaw_speed = 30;
	game::self ().set (&qfields::yaw_speed, 30.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	game::self ().set (&qfields::cu_customflags,
	                   (float)((int)E (G->self)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	// self.cu_th_stand = cu_demon1_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_demon1_stand1);
	// self.cu_th_walk = cu_demon1_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_demon1_walk1);
	// self.cu_th_run = cu_demon1_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_demon1_run1);
	// self.cu_th_die = cu_demon_die;
	game::self ().set (&qfields::cu_th_die, G->cu_demon_die);
	// self.cu_th_melee = cu_demon1_atta1;
	game::self ().set (&qfields::cu_th_melee, G->cu_demon1_atta1);
	// self.cu_th_missile = cu_demon1_jump1;
	game::self ().set (&qfields::cu_th_missile, G->cu_demon1_jump1);
	// self.cu_th_pain = cu_demon1_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_demon1_pain);
	// self.cu_th_checkattack = cu_DemonCheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_DemonCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was eviscerated by a Fiend";
		game::self ().set (&qfields::deathtype, qstr::was_eviscerated_by_a_fiend);
	}
	// cu_walkmonster_start();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_demon.qc:598
void cu_monster_demon_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_demon_spawner);
	// void() cu_monster_demon_spawner = {cu_mon_spawner_use(cu_monster_demon_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_demon_spawn);
}

/*cu:QUAKED monster_demon1 (1 0 0) (-32 -32 -24) (32 32 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Fiend (Demon), 300 health points.

Flags:
"ambush"	only wake up on seeing the player, not another monster getting angry
"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_demon.qc:619
void cu_monster_demon1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_demon1);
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
	// precache_model ("progs/demon.mdl");
	bi::precache_model (qstr::progs_demon_mdl);
	// precache_model ("progs/h_demon.mdl");
	bi::precache_model (qstr::progs_h_demon_mdl);
	// precache_sound ("demon/ddeath.wav");
	bi::precache_sound (qstr::demon_ddeath_wav);
	// precache_sound ("demon/dhit2.wav");
	bi::precache_sound (qstr::demon_dhit2_wav);
	// precache_sound ("demon/djump.wav");
	bi::precache_sound (qstr::demon_djump_wav);
	// precache_sound ("demon/dpain1.wav");
	bi::precache_sound (qstr::demon_dpain1_wav);
	// precache_sound ("demon/idle1.wav");
	bi::precache_sound (qstr::demon_idle1_wav);
	// precache_sound ("demon/sight2.wav");
	bi::precache_sound (qstr::demon_sight2_wav);
	// precache_sound ("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// self.health = 300;
	game::self ().set (&qfields::health, 300.0f);
	// setsize (self, cu_VEC_HULL2_MIN, '32 32 40');
	bi::setsize (G->self, G->VEC_HULL2_MIN_, glm::vec3 (32.0f, 32.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_demon_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_demon_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_demon_spawn();
	qc::cu_monster_demon_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_demon[] = {
	// copper/cu_m_demon.qc:45
	{fnum::cu_demon1_stand1, 0, fnum::cu_demon1_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_demon1_stand2, 1, fnum::cu_demon1_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_demon1_stand3, 2, fnum::cu_demon1_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_demon1_stand4, 3, fnum::cu_demon1_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_demon1_stand5, 4, fnum::cu_demon1_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $stand5
	{fnum::cu_demon1_stand6, 5, fnum::cu_demon1_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_demon1_stand7, 6, fnum::cu_demon1_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7
	{fnum::cu_demon1_stand8, 7, fnum::cu_demon1_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $stand8
	{fnum::cu_demon1_stand9, 8, fnum::cu_demon1_stand10, [] (Ent) { qc::cu_ai_stand (); }}, // $stand9
	{fnum::cu_demon1_stand10, 9, fnum::cu_demon1_stand11, [] (Ent) { qc::cu_ai_stand (); }}, // $stand10
	{fnum::cu_demon1_stand11, 10, fnum::cu_demon1_stand12, [] (Ent) { qc::cu_ai_stand (); }}, // $stand11
	{fnum::cu_demon1_stand12, 11, fnum::cu_demon1_stand13, [] (Ent) { qc::cu_ai_stand (); }}, // $stand12
	{fnum::cu_demon1_stand13, 12, fnum::cu_demon1_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand13

	// copper/cu_m_demon.qc:59
	{fnum::cu_demon1_walk1, 13, fnum::cu_demon1_walk2, cu_demon1_walk1_act}, // $walk1
	{fnum::cu_demon1_walk2, 14, fnum::cu_demon1_walk3, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $walk2
	{fnum::cu_demon1_walk3, 15, fnum::cu_demon1_walk4, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $walk3
	{fnum::cu_demon1_walk4, 16, fnum::cu_demon1_walk5, [] (Ent) { qc::cu_ai_walk (7.0f); }}, // $walk4
	{fnum::cu_demon1_walk5, 17, fnum::cu_demon1_walk6, [] (Ent) { qc::cu_ai_walk (4.0f); }}, // $walk5
	{fnum::cu_demon1_walk6, 18, fnum::cu_demon1_walk7, [] (Ent) { qc::cu_ai_walk (6.0f); }}, // $walk6
	{fnum::cu_demon1_walk7, 19, fnum::cu_demon1_walk8, [] (Ent) { qc::cu_ai_walk (10.0f); }}, // $walk7
	{fnum::cu_demon1_walk8, 20, fnum::cu_demon1_walk1, [] (Ent) { qc::cu_ai_walk (10.0f); }}, // $walk8

	// copper/cu_m_demon.qc:96
	{fnum::cu_demon1_run1, 21, fnum::cu_demon1_run2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (20.0f); }}, // $run1
	{fnum::cu_demon1_run2, 22, fnum::cu_demon1_run3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (15.0f); }}, // $run2
	{fnum::cu_demon1_run3, 23, fnum::cu_demon1_run4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (36.0f); }}, // $run3
	{fnum::cu_demon1_run4, 24, fnum::cu_demon1_run5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (20.0f); }}, // $run4
	{fnum::cu_demon1_run5, 25, fnum::cu_demon1_run6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (15.0f); }}, // $run5
	{fnum::cu_demon1_run6, 26, fnum::cu_demon1_run1, cu_demon1_run6_act}, // $run6

	// copper/cu_m_demon.qc:110
	{fnum::cu_demon1_charge1, 21, fnum::cu_demon1_charge2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (20.0f); qc::cu_DemonCheckAttack (game::self ()); }}, // $run1
	{fnum::cu_demon1_charge2, 22, fnum::cu_demon1_charge3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (15.0f); qc::cu_DemonCheckAttack (game::self ()); }}, // $run2
	{fnum::cu_demon1_charge3, 23, fnum::cu_demon1_charge4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (36.0f); qc::cu_DemonCheckAttack (game::self ()); }}, // $run3
	{fnum::cu_demon1_charge4, 24, fnum::cu_demon1_charge5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (20.0f); qc::cu_DemonCheckAttack (game::self ()); }}, // $run4
	{fnum::cu_demon1_charge5, 25, fnum::cu_demon1_charge6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (15.0f); qc::cu_DemonCheckAttack (game::self ()); }}, // $run5
	{fnum::cu_demon1_charge6, 26, fnum::cu_demon1_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_rush (36.0f); qc::cu_DemonCheckAttack (game::self ()); }}, // $run6

	// copper/cu_m_demon.qc:118
	{fnum::cu_demon1_pain1, 39, fnum::cu_demon1_pain2, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain1
	{fnum::cu_demon1_pain2, 40, fnum::cu_demon1_pain3, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain2
	{fnum::cu_demon1_pain3, 41, fnum::cu_demon1_pain4, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain3
	{fnum::cu_demon1_pain4, 42, fnum::cu_demon1_pain5, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain4
	{fnum::cu_demon1_pain5, 43, fnum::cu_demon1_pain6, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain5
	{fnum::cu_demon1_pain6, 44, fnum::cu_demon1_run1, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain6

	// copper/cu_m_demon.qc:143
	{fnum::cu_demon1_die1, 45, fnum::cu_demon1_die2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::demon_ddeath_wav, 1.0f, G->TRUE_); }}, // $death1
	{fnum::cu_demon1_die2, 46, fnum::cu_demon1_die3}, // $death2
	{fnum::cu_demon1_die3, 47, fnum::cu_demon1_die4}, // $death3
	{fnum::cu_demon1_die4, 48, fnum::cu_demon1_die5, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death4
	{fnum::cu_demon1_die5, 49, fnum::cu_demon1_die6}, // $death5
	{fnum::cu_demon1_die6, 50, fnum::cu_demon1_die7}, // $death6
	{fnum::cu_demon1_die7, 51, fnum::cu_demon1_die8}, // $death7
	{fnum::cu_demon1_die8, 52, fnum::cu_demon1_die9}, // $death8
	{fnum::cu_demon1_die9, 53, fnum::cu_SUB_Null}, // $death9

	// copper/cu_m_demon.qc:167
	{fnum::cu_demon1_jumpabort, 36, fnum::cu_demon1_jump11}, // $leap10

	// copper/cu_m_demon.qc:169
	{fnum::cu_demon1_jump1, 27, fnum::cu_demon1_jump2, cu_demon1_jump1_act}, // $leap1
	{fnum::cu_demon1_jump2, 28, fnum::cu_demon1_jump3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $leap2
	{fnum::cu_demon1_jump3, 29, fnum::cu_demon1_jump4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $leap3
	{fnum::cu_demon1_jump4, 30, fnum::cu_demon1_jump5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); qc::cu_Demon_Jump (self); }}, // $leap4
	{fnum::cu_demon1_jump5, 31, fnum::cu_demon1_jump6, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap5
	{fnum::cu_demon1_jump6, 32, fnum::cu_demon1_jump7, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap6
	{fnum::cu_demon1_jump7, 33, fnum::cu_demon1_jump8, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap7
	{fnum::cu_demon1_jump8, 34, fnum::cu_demon1_jump9, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap8
	{fnum::cu_demon1_jump9, 35, fnum::cu_demon1_jump10, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap9
	{fnum::cu_demon1_jump10, 36, fnum::cu_demon1_airthink, cu_demon1_jump10_act}, // $leap10
	{fnum::cu_demon1_jump11, 37, fnum::cu_demon1_jump12, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap11
	{fnum::cu_demon1_jump12, 38, fnum::cu_demon1_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $leap12

	// copper/cu_m_demon.qc:477
	{fnum::cu_demon1_atta1, 54, fnum::cu_demon1_atta2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (4.0f); }}, // $attacka1
	{fnum::cu_demon1_atta2, 55, fnum::cu_demon1_atta3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (0.0f); }}, // $attacka2
	{fnum::cu_demon1_atta3, 56, fnum::cu_demon1_atta4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (0.0f); }}, // $attacka3
	{fnum::cu_demon1_atta4, 57, fnum::cu_demon1_atta5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (1.0f); }}, // $attacka4
	{fnum::cu_demon1_atta5, 58, fnum::cu_demon1_atta6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (2.0f); qc::cu_Demon_Melee (200.0f); }}, // $attacka5
	{fnum::cu_demon1_atta6, 59, fnum::cu_demon1_atta7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (1.0f); }}, // $attacka6
	{fnum::cu_demon1_atta7, 60, fnum::cu_demon1_atta8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (6.0f); }}, // $attacka7
	{fnum::cu_demon1_atta8, 61, fnum::cu_demon1_atta9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (8.0f); }}, // $attacka8
	{fnum::cu_demon1_atta9, 62, fnum::cu_demon1_atta10, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (4.0f); }}, // $attacka9
	{fnum::cu_demon1_atta10, 63, fnum::cu_demon1_atta11, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (2.0f); }}, // $attacka10
	{fnum::cu_demon1_atta11, 64, fnum::cu_demon1_atta12, [] (Ent self) { qc::cu_nmfast (self); qc::cu_Demon_Melee (-200.0f); }}, // $attacka11
	{fnum::cu_demon1_atta12, 65, fnum::cu_demon1_atta13, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (5.0f); }}, // $attacka12
	{fnum::cu_demon1_atta13, 66, fnum::cu_demon1_atta14, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (8.0f); }}, // $attacka13
	{fnum::cu_demon1_atta14, 67, fnum::cu_demon1_atta15, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (4.0f); }}, // $attacka14
	{fnum::cu_demon1_atta15, 68, fnum::cu_demon1_run1, cu_demon1_atta15_act}, // $attacka15
};
// clang-format on
extern const game::FrameTable cu_m_demon_frames {frames_cu_m_demon, (int)Q_COUNTOF (frames_cu_m_demon)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_demon1_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_demon1_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_demon_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_demon_die (game::self ());
	QCPP_DONEG ();
}
void cu_demon1_airthink ()
{
	float* const qg = qcvm->globals;
	qc::cu_demon1_airthink ();
	QCPP_DONEG ();
}
void cu_Demon_JumpTouchGround ()
{
	float* const qg = qcvm->globals;
	qc::cu_Demon_JumpTouchGround (game::self ());
	QCPP_DONEG ();
}
void cu_Demon_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_Demon_JumpTouch ();
	QCPP_DONEG ();
}
void cu_Demon_Jump ()
{
	float* const qg = qcvm->globals;
	qc::cu_Demon_Jump (game::self ());
	QCPP_DONEG ();
}
void cu_Demon_JumpSweep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_Demon_JumpSweep (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
}
void cu_CheckDemonJumpClearance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckDemonJumpClearance (game::self (), QV (OFS_PARM0));
}
void cu_CheckDemonJump ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckDemonJump (game::self ());
}
void cu_CheckDemonMelee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckDemonMelee (game::self ());
}
void cu_Demon_Melee ()
{
	float* const qg = qcvm->globals;
	qc::cu_Demon_Melee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_DemonCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_DemonCheckAttack (game::self ());
}
void cu_monster_demon_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_demon_spawn ();
	QCPP_DONEG ();
}
void cu_monster_demon_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_demon_spawner ();
	QCPP_DONEG ();
}
void cu_monster_demon1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_demon1 ();
	QCPP_DONEG ();
}
} // namespace qct
