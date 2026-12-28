// rogue_s_wrath.cpp -- the game code of QuakeC's rogue_s_wrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_s.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/rogue.h"
#include "decls/rogue_wrath.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_s_wrath.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int isSpawnPointEmpty = 8014;
constexpr int overlord_find_dest3 = 8015;
constexpr int overlord_find_dest = 8016;
constexpr int overlord_teleport = 8017;
constexpr int overlord_stand1 = 8018;
constexpr int overlord_walk01 = 8019;
constexpr int overlord_walk02 = 8020;
constexpr int overlord_walk03 = 8021;
constexpr int overlord_walk04 = 8022;
constexpr int overlord_walk05 = 8023;
constexpr int overlord_walk06 = 8024;
constexpr int overlord_walk07 = 8025;
constexpr int overlord_walk08 = 8026;
constexpr int overlord_walk09 = 8027;
constexpr int overlord_walk10 = 8028;
constexpr int overlord_walk11 = 8029;
constexpr int overlord_walk12 = 8030;
constexpr int overlord_walk13 = 8031;
constexpr int overlord_walk14 = 8032;
constexpr int overlord_walk15 = 8033;
constexpr int overlord_run01 = 8034;
constexpr int overlord_run02 = 8035;
constexpr int overlord_run03 = 8036;
constexpr int overlord_run04 = 8037;
constexpr int overlord_run05 = 8038;
constexpr int overlord_run06 = 8039;
constexpr int overlord_run07 = 8040;
constexpr int overlord_run08 = 8041;
constexpr int overlord_run09 = 8042;
constexpr int overlord_run10 = 8043;
constexpr int overlord_run11 = 8044;
constexpr int overlord_run12 = 8045;
constexpr int overlord_run13 = 8046;
constexpr int overlord_run14 = 8047;
constexpr int overlord_run15 = 8048;
constexpr int overlord_at_a01 = 8049;
constexpr int overlord_at_a02 = 8050;
constexpr int overlord_at_a03 = 8051;
constexpr int overlord_at_a04 = 8052;
constexpr int overlord_at_a05 = 8053;
constexpr int overlord_at_a06 = 8054;
constexpr int overlord_at_a07 = 8055;
constexpr int overlord_at_a08 = 8056;
constexpr int overlord_at_a09 = 8057;
constexpr int overlord_at_a10 = 8058;
constexpr int overlord_at_b01 = 8059;
constexpr int overlord_at_b02 = 8060;
constexpr int overlord_at_b03 = 8061;
constexpr int overlord_at_b04 = 8062;
constexpr int overlord_at_b05 = 8063;
constexpr int overlord_at_b06 = 8064;
constexpr int overlord_at_b07 = 8065;
constexpr int overlord_at_b08 = 8066;
constexpr int overlord_at_b09 = 8067;
constexpr int overlord_at_b10 = 8068;
constexpr int overlord_at_b11 = 8069;
constexpr int overlord_at_b12 = 8070;
constexpr int overlord_at_b13 = 8071;
constexpr int overlord_at_b14 = 8072;
constexpr int overlord_at_c01 = 8073;
constexpr int overlord_at_c02 = 8074;
constexpr int overlord_at_c03 = 8075;
constexpr int overlord_at_c04 = 8076;
constexpr int overlord_at_c05 = 8077;
constexpr int overlord_at_c06 = 8078;
constexpr int overlord_at_c07 = 8079;
constexpr int overlord_at_c08 = 8080;
constexpr int overlord_at_c09 = 8081;
constexpr int overlord_at_c10 = 8082;
constexpr int overlord_at_c11 = 8083;
constexpr int overlord_at_c12 = 8084;
constexpr int overlord_at_c13 = 8085;
constexpr int overlord_at_c14 = 8086;
constexpr int overlord_smash = 8087;
constexpr int overlord_melee = 8088;
constexpr int overlord_msl_a01 = 8089;
constexpr int overlord_msl_a02 = 8090;
constexpr int overlord_msl_a03 = 8091;
constexpr int overlord_msl_a04 = 8092;
constexpr int overlord_msl_a05 = 8093;
constexpr int overlord_msl_a06 = 8094;
constexpr int overlord_msl_a07 = 8095;
constexpr int overlord_msl_a08 = 8096;
constexpr int overlord_msl_a09 = 8097;
constexpr int overlord_msl_a10 = 8098;
constexpr int overlord_msl_a11 = 8099;
constexpr int overlord_msl_a12 = 8100;
constexpr int overlord_missile = 8101;
constexpr int overlord_pn_a01 = 8102;
constexpr int overlord_pn_a02 = 8103;
constexpr int overlord_pn_a03 = 8104;
constexpr int overlord_pn_a04 = 8105;
constexpr int overlord_pn_a05 = 8106;
constexpr int overlord_pn_a06 = 8107;
constexpr int overlord_pn_a07 = 8108;
constexpr int overlord_pn_b01 = 8109;
constexpr int overlord_pn_b02 = 8110;
constexpr int overlord_pn_b03 = 8111;
constexpr int overlord_pn_b04 = 8112;
constexpr int overlord_pn_b05 = 8113;
constexpr int overlord_pn_b06 = 8114;
constexpr int overlord_pn_b07 = 8115;
constexpr int overlord_pain = 8116;
constexpr int ol_toss = 8117;
constexpr int overlord_die01 = 8118;
constexpr int overlord_die02 = 8119;
constexpr int overlord_die03 = 8120;
constexpr int overlord_die04 = 8121;
constexpr int overlord_die05 = 8122;
constexpr int overlord_die06 = 8123;
constexpr int overlord_die07 = 8124;
constexpr int overlord_die08 = 8125;
constexpr int overlord_die09 = 8126;
constexpr int overlord_die10 = 8127;
constexpr int overlord_die11 = 8128;
constexpr int overlord_die12 = 8129;
constexpr int overlord_die13 = 8130;
constexpr int overlord_die14 = 8131;
constexpr int overlord_die15 = 8132;
constexpr int overlord_die16 = 8133;
constexpr int overlord_die17 = 8134;
constexpr int overlord_die18 = 8135;
constexpr int overlord_die19 = 8136;
constexpr int monster_super_wrath = 8137;
constexpr int info_overlord_destination = 8138;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_overlord_destination {62652}; // "info_overlord_destination"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_s_wrath_mdl {56455}; // "progs/s_wrath.mdl"
constexpr game::StrImm progs_s_wrtgb1_mdl {62660}; // "progs/s_wrtgb1.mdl"
constexpr game::StrImm progs_s_wrtgb2_mdl {62655}; // "progs/s_wrtgb2.mdl"
constexpr game::StrImm progs_s_wrtgb3_mdl {62656}; // "progs/s_wrtgb3.mdl"
constexpr game::StrImm progs_w_ball_mdl {62661}; // "progs/w_ball.mdl"
constexpr game::StrImm progs_wrthgib1_mdl {62657}; // "progs/wrthgib1.mdl"
constexpr game::StrImm progs_wrthgib2_mdl {62658}; // "progs/wrthgib2.mdl"
constexpr game::StrImm progs_wrthgib3_mdl {62659}; // "progs/wrthgib3.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm s_wrath_smash_wav {62653}; // "s_wrath/smash.wav"
constexpr game::StrImm sound_s_wrath_smash_wav {62662}; // "sound/s_wrath/smash.wav"
constexpr game::StrImm sound_wrath_watt_wav {62663}; // "sound/wrath/watt.wav"
constexpr game::StrImm sound_wrath_wdthc_wav {62664}; // "sound/wrath/wdthc.wav"
constexpr game::StrImm sound_wrath_wpain_wav {62665}; // "sound/wrath/wpain.wav"
constexpr game::StrImm sound_wrath_wsee_wav {62666}; // "sound/wrath/wsee.wav"
constexpr game::StrImm wrath_watt_wav {62667}; // "wrath/watt.wav"
constexpr game::StrImm wrath_wdthc_wav {62668}; // "wrath/wdthc.wav"
constexpr game::StrImm wrath_wpain_wav {62654}; // "wrath/wpain.wav"
constexpr game::StrImm wrath_wsee_wav {53645}; // "wrath/wsee.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_s_wrath.qc:43
float isSpawnPointEmpty (Ent thePoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::isSpawnPointEmpty);
	int neighbors, start;
	// neighbors = findradius (thePoint.origin, 64);
	RadiusList inRange (E (thePoint)->origin, 64.0f);
	neighbors = inRange.next ();
	// if(neighbors == world)
	if (neighbors == G->world.ofs ())
	{
		// return 1;
		return 1.0f;
	}
	// start = neighbors;
	start = neighbors;
	// while (neighbors)
s389665:
	frame.loop ();
	if (neighbors)
	{
		// if(neighbors != thePoint)
		if (neighbors != thePoint.ofs ())
		{
			// if(neighbors.flags & FL_MONSTER)
			if ((float)((int)E (neighbors)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// return 0;
				return 0.0f;
			}
			// else if(neighbors.classname == "player")
			if (QCPP_SEQ (E (neighbors)->classname, qstr::player))
			{
				// return 0;
				return 0.0f;
			}
			// else if(neighbors.think)
			if (E (neighbors)->think)
			{
				// return 0;
				return 0.0f;
			}
			// neighbors = neighbors.chain;
		}
		neighbors = inRange.next ();
		// if(neighbors == start)
		if (!(neighbors == start))
			goto s389665;
		// return 1;
		return 1.0f;
	}
	// return 1;
	return 1.0f;
}

// rogue_s_wrath.qc:78
Ent overlord_find_dest3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_find_dest3);
	float theDist, curDist, dot;
	int furthestDest, bestDest, curDest, thePlayer;
	glm::vec3 curVector;
	bool t0;
	// furthestDest = world;
	furthestDest = G->world.ofs ();
	// bestDest = world;
	bestDest = G->world.ofs ();
	// theDist=0;
	theDist = 0.0f;
	// thePlayer=VR_Player();
	thePlayer = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// curDest=world;
	curDest = G->world.ofs ();
	// makevectors(thePlayer.angles);
	bi::makevectors (E (thePlayer)->angles);
	// curDest = find(curDest, classname, "info_overlord_destination");
	for (;;)
	{
		frame.loop ();
		curDest = bi::find (Ent (curDest), fld::classname, qstr::info_overlord_destination).ofs ();
		// if(curDest == world)
		if (curDest == G->world.ofs ())
		{
			// if(bestDest != world)
			if (bestDest != G->world.ofs ())
			{
				// return bestDest;
				return Ent (bestDest);
			}
			// return furthestDest;
			return Ent (furthestDest);
		}
		// if(isSpawnPointEmpty(curDest))
		t0 = qc::isSpawnPointEmpty (Ent (curDest)) != 0.0f;
		if (!t0)
			continue;
		// curVector = curDest.origin - thePlayer.origin;
		curVector = E (curDest)->origin - E (thePlayer)->origin;
		// curDist = vlen(curVector);
		curDist = qbi::vlen (curVector);
		// curVector = normalize(curVector);
		curVector = qbi::normalize (curVector);
		// dot = curVector * v_forward;
		dot = qdot (curVector, G->v_forward);
		// if(dot > 0.6)
		if (dot > 0.600000024f)
		{
			// if(curDist > 150)
			if (curDist > 150.0f)
			{
				// bestDest = curDest;
				bestDest = curDest;
			}
			// if(curDist > theDist)
		}
		if (!(curDist > theDist))
			continue;
		// furthestDest = curDest;
		furthestDest = curDest;
		// theDist = curDist;
		theDist = curDist;
	}
	// }
}

// rogue_s_wrath.qc:136
Ent overlord_find_dest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_find_dest);
	float loopCount;
	int curDest, lastDest;
	bool t0;
	// curDest = find(world, classname, "info_overlord_destination");
	curDest = bi::find (G->world, fld::classname, qstr::info_overlord_destination).ofs ();
	// if(curDest != world)
	if (curDest != G->world.ofs ())
	{
		// lastDest = curDest;
		lastDest = curDest;
		// loopCount = random()*5;
		loopCount = qbi::random () * 5.0f;
		// while (loopCount > 1)
		for (;;)
		{
			frame.loop ();
			if (!(loopCount > 1.0f))
			{
				return Ent (curDest);
			}
			// curDest = nextent (curDest);
			curDest = bi::nextent (Ent (curDest)).ofs ();
			// curDest = find(curDest, classname, "info_overlord_destination");
			curDest = bi::find (Ent (curDest), fld::classname, qstr::info_overlord_destination).ofs ();
			// if(curDest != world)
			if (!(curDest != G->world.ofs ()))
				break;
			// if(isSpawnPointEmpty(curDest))
			t0 = qc::isSpawnPointEmpty (Ent (curDest)) != 0.0f;
			if (t0)
			{
				// loopCount = loopCount - 1;
				loopCount = loopCount - 1.0f;
				// lastDest = curDest;
				lastDest = curDest;
				// else
				continue;
			}
			// curDest = world;
			curDest = G->world.ofs ();
		}
		// else
		// return lastDest;
		return Ent (lastDest);
		// return curDest;
		return Ent (curDest);
	}
	// return curDest;
	return Ent (curDest);
}

// rogue_s_wrath.qc:171
void overlord_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_teleport);
	float chance, t0;
	int theDest;
	glm::vec3 org;
	// if(!(self.spawnflags & 2))
	if (!QI ((float)((int)self->spawnflags & (int)2.0f)))
	{
		// return;
		return;
	}
	// chance = random();
	chance = qbi::random ();
	// if(chance > 0.75)
	if (chance > 0.75f)
	{
		// return;
		return;
	}
	// theDest = overlord_find_dest3();
	theDest = qc::overlord_find_dest3 ().ofs ();
	// if(theDest == world)
	if (theDest == G->world.ofs ())
	{
		// return;
		return;
	}
	// spawn_tfog (self.origin);
	qc::spawn_tfog (self->origin);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// org = theDest.origin + 32 * v_forward;
	org = E (theDest)->origin + (32.0f * G->v_forward);
	// spawn_tfog (org);
	qc::spawn_tfog (org);
	// spawn_tdeath(theDest.origin, self);
	qc::spawn_tdeath (E (theDest)->origin, self);
	// setorigin(self, theDest.origin);
	bi::setorigin (self, E (theDest)->origin);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// };
}

// rogue_s_wrath.qc:284
void overlord_smash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_smash);
	float smashDmg;
	int t0;
	glm::vec3 delta, v0;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI (qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		// return;
		return;
	}
	// ai_charge(10);
	qc::ai_charge (game::self (), 10.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// smashDmg = 20 + random () * 10;
	t0 = QI (qbi::random () * 10.0f);
	smashDmg = 20.0f + QF (t0);
	// sound(self, CHAN_WEAPON, "s_wrath/smash.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::s_wrath_smash_wav, 1.0f, G->TRUE_);
	// T_Damage(self.enemy, self, self, smashDmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, smashDmg);
	// delta = normalize(self.enemy.origin - self.origin + self.enemy.view_ofs);
	v0 = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	delta = qbi::normalize (v0 + E (E (G->self)->enemy)->view_ofs);
	// SpawnBlood (self.enemy.origin - delta * 30, delta * -100, smashDmg);
	v0 = E (E (G->self)->enemy)->origin - (delta * 30.0f);
	qc::SpawnBlood (v0, delta * -100.0f, smashDmg);
	// };
}

// rogue_s_wrath.qc:309
void overlord_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_melee);
	float r;
	// r = random();
	r = qbi::random ();
	// if(r < 0.33)
	if (r < 0.330000013f)
	{
		// overlord_at_a01();
		game::playFrame (G->overlord_at_a01);
		// };
		return;
	}
	// else if(r < 0.66)
	if (r < 0.660000026f)
	{
		// overlord_at_b01();
		game::playFrame (G->overlord_at_b01);
		// };
		return;
	}
	// overlord_at_c01();
	game::playFrame (G->overlord_at_c01);
	// };
}

// rogue_s_wrath.qc:347
void overlord_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_missile);
	[[maybe_unused]] float r;
	// r = random();
	r = qbi::random ();
	// overlord_msl_a01();
	game::playFrame (G->overlord_msl_a01);
	// };
}

// rogue_s_wrath.qc:375
void overlord_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pain);
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random ();
	// if(r > 0.2)
	if (r > 0.200000003f)
	{
		// return;
		return;
	}
	// if(r < 0.15)
	if (r < 0.150000006f)
	{
		// overlord_pn_a01();
		game::playFrame (G->overlord_pn_a01);
		// else
		// overlord_pn_b01();
	}
	else
	{
		game::playFrame (G->overlord_pn_b01);
		// self.pain_finished = time + 2;
	}
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "wrath/wpain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wrath_wpain_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_s_wrath.qc:396
void ol_toss (Ent self, game::Str gibName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ol_toss);
	float t0;
	int myGib;
	glm::vec3 flingVelocity;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// flingVelocity = v_forward*250 + v_up*300;
	flingVelocity = (G->v_forward * 250.0f) + (G->v_up * 300.0f);
	// flingVelocity = flingVelocity + v_up * (random() * 100 - 50);
	t0 = qbi::random () * 100.0f;
	flingVelocity = flingVelocity + (G->v_up * (t0 - 50.0f));
	// flingVelocity = flingVelocity + v_right * (random() * 200 - 100);
	t0 = qbi::random () * 200.0f;
	flingVelocity = flingVelocity + (G->v_right * (t0 - 100.0f));
	// myGib = StartGib (gibName);
	myGib = qc::StartGib (self, gibName).ofs ();
	// myGib.velocity = flingVelocity;
	Ent (myGib).set (&qfields::velocity, flingVelocity);
	// };
}

// rogue_s_wrath.qc:411
static void overlord_die02_act (Ent self)
{
	QCPP_VM ();
	// void()    overlord_die02 =[ $s_wtdt02, overlord_die03 ]
	// { self.flags = self.flags | FL_FLY; self.nextthink = time +0.05;};
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:427
static void overlord_die17_act (Ent self)
{
	QCPP_VM ();
	// void()    overlord_die17 =[ $s_wtdt16, overlord_die18 ]
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte (to::everyoneLossy (), 4.0f);
	// ol_toss("progs/s_wrtgb2.mdl");
	qc::ol_toss (self, qstr::progs_s_wrtgb2_mdl);
	// ol_toss("progs/s_wrtgb3.mdl");
	qc::ol_toss (self, qstr::progs_s_wrtgb3_mdl);
	// ol_toss("progs/wrthgib1.mdl");
	qc::ol_toss (self, qstr::progs_wrthgib1_mdl);
	// ol_toss("progs/wrthgib2.mdl");
	qc::ol_toss (self, qstr::progs_wrthgib2_mdl);
	// ol_toss("progs/wrthgib3.mdl");
	qc::ol_toss (self, qstr::progs_wrthgib3_mdl);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_s_wrath.qc:444
static void overlord_die18_act (Ent self)
{
	QCPP_VM ();
	// void()    overlord_die18 =[ $s_wtdt17, overlord_die19 ]
	float counter;
	// counter = 2;
	counter = 2.0f;
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte (to::everyoneLossy (), 4.0f);
	// while(counter>0)
	for (;;)
	{
		QCPP_LOOP ();
		if (!(counter > 0.0f))
			break;
		// ol_toss("progs/gib1.mdl");
		qc::ol_toss (self, qstr::progs_gib1_mdl);
		// ol_toss("progs/gib2.mdl");
		qc::ol_toss (self, qstr::progs_gib2_mdl);
		// ol_toss("progs/gib3.mdl");
		qc::ol_toss (self, qstr::progs_gib3_mdl);
		// counter = counter - 1;
		counter = counter - 1.0f;
	}
	// }
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_s_wrath.qc:465
static void overlord_die19_act (Ent self)
{
	QCPP_VM ();
	// void() overlord_die19 = [ $s_wtdt17, overlord_die19 ]
	float counter;
	// counter = 2;
	counter = 2.0f;
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte (to::everyoneLossy (), 4.0f);
	// while(counter>0)
	for (;;)
	{
		QCPP_LOOP ();
		if (!(counter > 0.0f))
			break;
		// ol_toss("progs/gib1.mdl");
		qc::ol_toss (self, qstr::progs_gib1_mdl);
		// ol_toss("progs/gib2.mdl");
		qc::ol_toss (self, qstr::progs_gib2_mdl);
		// ol_toss("progs/gib3.mdl");
		qc::ol_toss (self, qstr::progs_gib3_mdl);
		// counter = counter - 1;
		counter = counter - 1.0f;
	}
	// }
	// remove(self);
	bi::remove (self);
	// };
}

/*QUAKED monster_super_wrath (1 0 0) (-16 -16 -24) (16 16 32) Ambush BossMode
The super wrath (Overlord).

BossMode enables the superwrath's powershield and the random teleporting.
*/
// rogue_s_wrath.qc:494
void monster_super_wrath (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_super_wrath);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/s_wrath.mdl", "progs/s_wrtgb1.mdl", "progs/s_wrtgb2.mdl", "progs/s_wrtgb3.mdl") && VR_Has4("progs/w_ball.mdl", "progs/wr
	t0 = qc::VR_Has4 (qstr::progs_s_wrath_mdl, qstr::progs_s_wrtgb1_mdl, qstr::progs_s_wrtgb2_mdl, qstr::progs_s_wrtgb3_mdl);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::progs_w_ball_mdl,
		                              qstr::progs_wrthgib1_mdl,
		                              qstr::progs_wrthgib2_mdl,
		                              qstr::progs_wrthgib3_mdl);
	}
	t0 = (t0 && F (OFS_RETURN)) &&
	     qc::VR_Has4 (qstr::sound_s_wrath_smash_wav,
	                  qstr::sound_wrath_watt_wav,
	                  qstr::sound_wrath_wdthc_wav,
	                  qstr::sound_wrath_wpain_wav);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_wrath_wsee_wav, qstr::empty, qstr::empty, qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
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
	// precache_model("progs/s_wrath.mdl");
	bi::precache_model (qstr::progs_s_wrath_mdl);
	// precache_model("progs/s_wrtgb1.mdl");
	bi::precache_model (qstr::progs_s_wrtgb1_mdl);
	// precache_model("progs/s_wrtgb2.mdl");
	bi::precache_model (qstr::progs_s_wrtgb2_mdl);
	// precache_model("progs/s_wrtgb3.mdl");
	bi::precache_model (qstr::progs_s_wrtgb3_mdl);
	// precache_model("progs/wrthgib1.mdl");
	bi::precache_model (qstr::progs_wrthgib1_mdl);
	// precache_model("progs/wrthgib2.mdl");
	bi::precache_model (qstr::progs_wrthgib2_mdl);
	// precache_model("progs/wrthgib3.mdl");
	bi::precache_model (qstr::progs_wrthgib3_mdl);
	// precache_model("progs/w_ball.mdl");
	bi::precache_model (qstr::progs_w_ball_mdl);
	// precache_sound("wrath/wsee.wav");
	bi::precache_sound (qstr::wrath_wsee_wav);
	// precache_sound("wrath/watt.wav");
	bi::precache_sound (qstr::wrath_watt_wav);
	// precache_sound("wrath/wpain.wav");
	bi::precache_sound (qstr::wrath_wpain_wav);
	// precache_sound("wrath/wdthc.wav");
	bi::precache_sound (qstr::wrath_wdthc_wav);
	// precache_sound("s_wrath/smash.wav");
	bi::precache_sound (qstr::s_wrath_smash_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/s_wrath.mdl");
	bi::setmodel (self, qstr::progs_s_wrath_mdl);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.health = 1000;
	self.set (&qfields::health, 1000.0f);
	// self.pain_finished = 0;
	self.set (&qfields::pain_finished, 0.0f);
	// self.th_stand = overlord_stand1;
	self.set (&qfields::th_stand, G->overlord_stand1);
	// self.th_walk = overlord_walk01;
	self.set (&qfields::th_walk, G->overlord_walk01);
	// self.th_run = overlord_run01;
	self.set (&qfields::th_run, G->overlord_run01);
	// self.th_missile = overlord_missile;
	self.set (&qfields::th_missile, G->overlord_missile);
	// self.th_melee = overlord_melee;
	self.set (&qfields::th_melee, G->overlord_melee);
	// self.th_pain = overlord_pain;
	self.set (&qfields::th_pain, G->overlord_pain);
	// self.th_die = overlord_die02;
	self.set (&qfields::th_die, G->overlord_die02);
	// flymonster_start();
	qc::flymonster_start (self);
	// };
}

/*QUAKED info_overlord_destination (.5 .5 .5) (-8 -8 -8) (8 8 32)
This is the destination marker for the overlord.

It does not require any other fields filled in.
*/
// rogue_s_wrath.qc:550
void info_overlord_destination (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_overlord_destination);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_s_wrath[] = {
	// rogue_s_wrath.qc:203
	{fnum::overlord_stand1, 1, fnum::overlord_stand1, [] (Ent) { qc::ai_stand (); }}, // $s_wtwk01

	// rogue_s_wrath.qc:205
	{fnum::overlord_walk01, 1, fnum::overlord_walk02, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk01
	{fnum::overlord_walk02, 2, fnum::overlord_walk03, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk02
	{fnum::overlord_walk03, 3, fnum::overlord_walk04, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk03
	{fnum::overlord_walk04, 4, fnum::overlord_walk05, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk04
	{fnum::overlord_walk05, 5, fnum::overlord_walk06, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk05
	{fnum::overlord_walk06, 6, fnum::overlord_walk07, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk06
	{fnum::overlord_walk07, 7, fnum::overlord_walk08, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk07
	{fnum::overlord_walk08, 8, fnum::overlord_walk09, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk08
	{fnum::overlord_walk09, 9, fnum::overlord_walk10, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk09
	{fnum::overlord_walk10, 10, fnum::overlord_walk11, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk10
	{fnum::overlord_walk11, 11, fnum::overlord_walk12, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk11
	{fnum::overlord_walk12, 12, fnum::overlord_walk13, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk12
	{fnum::overlord_walk13, 13, fnum::overlord_walk14, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk13
	{fnum::overlord_walk14, 14, fnum::overlord_walk15, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk14
	{fnum::overlord_walk15, 15, fnum::overlord_walk01, [] (Ent) { qc::ai_walk (8.0f); }}, // $s_wtwk15

	// rogue_s_wrath.qc:221
	{fnum::overlord_run01, 1, fnum::overlord_run02, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk01
	{fnum::overlord_run02, 2, fnum::overlord_run03, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk02
	{fnum::overlord_run03, 3, fnum::overlord_run04, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk03
	{fnum::overlord_run04, 4, fnum::overlord_run05, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk04
	{fnum::overlord_run05, 5, fnum::overlord_run06, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk05
	{fnum::overlord_run06, 6, fnum::overlord_run07, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk06
	{fnum::overlord_run07, 7, fnum::overlord_run08, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk07
	{fnum::overlord_run08, 8, fnum::overlord_run09, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk08
	{fnum::overlord_run09, 9, fnum::overlord_run10, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk09
	{fnum::overlord_run10, 10, fnum::overlord_run11, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk10
	{fnum::overlord_run11, 11, fnum::overlord_run12, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk11
	{fnum::overlord_run12, 12, fnum::overlord_run13, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk12
	{fnum::overlord_run13, 13, fnum::overlord_run14, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk13
	{fnum::overlord_run14, 14, fnum::overlord_run15, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk14
	{fnum::overlord_run15, 15, fnum::overlord_run01, [] (Ent) { qc::ai_run (12.0f); }}, // $s_wtwk15

	// rogue_s_wrath.qc:242
	{fnum::overlord_at_a01, 16, fnum::overlord_at_a02, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa01
	{fnum::overlord_at_a02, 17, fnum::overlord_at_a03, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa02
	{fnum::overlord_at_a03, 18, fnum::overlord_at_a04, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa03
	{fnum::overlord_at_a04, 19, fnum::overlord_at_a05, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa04
	{fnum::overlord_at_a05, 20, fnum::overlord_at_a06, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa05
	{fnum::overlord_at_a06, 21, fnum::overlord_at_a07, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa06
	{fnum::overlord_at_a07, 22, fnum::overlord_at_a08, [] (Ent) { qc::overlord_smash (); }}, // $s_wtaa07
	{fnum::overlord_at_a08, 23, fnum::overlord_at_a09, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa08
	{fnum::overlord_at_a09, 24, fnum::overlord_at_a10, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa09
	{fnum::overlord_at_a10, 25, fnum::overlord_run01, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtaa10

	// rogue_s_wrath.qc:253
	{fnum::overlord_at_b01, 26, fnum::overlord_at_b02, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab01
	{fnum::overlord_at_b02, 27, fnum::overlord_at_b03, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab02
	{fnum::overlord_at_b03, 28, fnum::overlord_at_b04, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab03
	{fnum::overlord_at_b04, 29, fnum::overlord_at_b05, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab04
	{fnum::overlord_at_b05, 30, fnum::overlord_at_b06, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab05
	{fnum::overlord_at_b06, 31, fnum::overlord_at_b07, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab06
	{fnum::overlord_at_b07, 32, fnum::overlord_at_b08, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab07
	{fnum::overlord_at_b08, 33, fnum::overlord_at_b09, [] (Ent) { qc::overlord_smash (); }}, // $s_wtab08
	{fnum::overlord_at_b09, 34, fnum::overlord_at_b10, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab09
	{fnum::overlord_at_b10, 35, fnum::overlord_at_b11, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab10
	{fnum::overlord_at_b11, 36, fnum::overlord_at_b12, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab11
	{fnum::overlord_at_b12, 37, fnum::overlord_at_b13, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab12
	{fnum::overlord_at_b13, 38, fnum::overlord_at_b14, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab13
	{fnum::overlord_at_b14, 39, fnum::overlord_run01, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtab14

	// rogue_s_wrath.qc:268
	{fnum::overlord_at_c01, 40, fnum::overlord_at_c02, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac01
	{fnum::overlord_at_c02, 41, fnum::overlord_at_c03, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac02
	{fnum::overlord_at_c03, 42, fnum::overlord_at_c04, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac03
	{fnum::overlord_at_c04, 43, fnum::overlord_at_c05, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac04
	{fnum::overlord_at_c05, 44, fnum::overlord_at_c06, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac05
	{fnum::overlord_at_c06, 45, fnum::overlord_at_c07, [] (Ent) { qc::overlord_smash (); }}, // $s_wtac06
	{fnum::overlord_at_c07, 46, fnum::overlord_at_c08, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac07
	{fnum::overlord_at_c08, 47, fnum::overlord_at_c09, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac08
	{fnum::overlord_at_c09, 48, fnum::overlord_at_c10, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac09
	{fnum::overlord_at_c10, 49, fnum::overlord_at_c11, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac10
	{fnum::overlord_at_c11, 50, fnum::overlord_at_c12, [] (Ent) { qc::overlord_smash (); }}, // $s_wtac11
	{fnum::overlord_at_c12, 51, fnum::overlord_at_c13, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac12
	{fnum::overlord_at_c13, 52, fnum::overlord_at_c14, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac13
	{fnum::overlord_at_c14, 53, fnum::overlord_run01, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtac14

	// rogue_s_wrath.qc:333
	{fnum::overlord_msl_a01, 54, fnum::overlord_msl_a02, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba01
	{fnum::overlord_msl_a02, 55, fnum::overlord_msl_a03, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba02
	{fnum::overlord_msl_a03, 56, fnum::overlord_msl_a04, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba03
	{fnum::overlord_msl_a04, 57, fnum::overlord_msl_a05, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba04
	{fnum::overlord_msl_a05, 58, fnum::overlord_msl_a06, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba05
	{fnum::overlord_msl_a06, 59, fnum::overlord_msl_a07, [] (Ent self) { qc::WrathMissile (self, 4.0f); }}, // $s_wtba06
	{fnum::overlord_msl_a07, 60, fnum::overlord_msl_a08, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba07
	{fnum::overlord_msl_a08, 61, fnum::overlord_msl_a09, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba08
	{fnum::overlord_msl_a09, 62, fnum::overlord_msl_a10, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba09
	{fnum::overlord_msl_a10, 63, fnum::overlord_msl_a11, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba10
	{fnum::overlord_msl_a11, 64, fnum::overlord_msl_a12, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $s_wtba11
	{fnum::overlord_msl_a12, 65, fnum::overlord_run01, [] (Ent self) { qc::overlord_teleport (self); }}, // $s_wtba12

	// rogue_s_wrath.qc:357
	{fnum::overlord_pn_a01, 66, fnum::overlord_pn_a02}, // $s_wtpa01
	{fnum::overlord_pn_a02, 67, fnum::overlord_pn_a03}, // $s_wtpa02
	{fnum::overlord_pn_a03, 68, fnum::overlord_pn_a04, [] (Ent self) { qc::overlord_teleport (self); }}, // $s_wtpa03
	{fnum::overlord_pn_a04, 69, fnum::overlord_pn_a05}, // $s_wtpa04
	{fnum::overlord_pn_a05, 70, fnum::overlord_pn_a06}, // $s_wtpa05
	{fnum::overlord_pn_a06, 71, fnum::overlord_pn_a07}, // $s_wtpa06
	{fnum::overlord_pn_a07, 72, fnum::overlord_run01}, // $s_wtpa07

	// rogue_s_wrath.qc:365
	{fnum::overlord_pn_b01, 80, fnum::overlord_pn_b02}, // $s_wtpb01
	{fnum::overlord_pn_b02, 81, fnum::overlord_pn_b03}, // $s_wtpb02
	{fnum::overlord_pn_b03, 82, fnum::overlord_pn_b04, [] (Ent self) { qc::overlord_teleport (self); }}, // $s_wtpb03
	{fnum::overlord_pn_b04, 83, fnum::overlord_pn_b05}, // $s_wtpb04
	{fnum::overlord_pn_b05, 84, fnum::overlord_pn_b06}, // $s_wtpb05
	{fnum::overlord_pn_b06, 85, fnum::overlord_pn_b07}, // $s_wtpb06
	{fnum::overlord_pn_b07, 86, fnum::overlord_run01}, // $s_wtpb07

	// rogue_s_wrath.qc:410
	{fnum::overlord_die01, 91, fnum::overlord_die02, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt01
	{fnum::overlord_die02, 92, fnum::overlord_die03, overlord_die02_act}, // $s_wtdt02
	{fnum::overlord_die03, 93, fnum::overlord_die04, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt03
	{fnum::overlord_die04, 94, fnum::overlord_die05, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt04
	{fnum::overlord_die05, 95, fnum::overlord_die06, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt05
	{fnum::overlord_die06, 96, fnum::overlord_die07, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt06
	{fnum::overlord_die07, 97, fnum::overlord_die08, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt07
	{fnum::overlord_die08, 98, fnum::overlord_die09, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt08
	{fnum::overlord_die09, 99, fnum::overlord_die10, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt09
	{fnum::overlord_die10, 99, fnum::overlord_die11, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt09
	{fnum::overlord_die11, 100, fnum::overlord_die12, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt10
	{fnum::overlord_die12, 101, fnum::overlord_die13, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt11
	{fnum::overlord_die13, 102, fnum::overlord_die14, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt12
	{fnum::overlord_die14, 103, fnum::overlord_die15, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt13
	{fnum::overlord_die15, 104, fnum::overlord_die16, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt14
	{fnum::overlord_die16, 105, fnum::overlord_die17, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }}, // $s_wtdt15
	{fnum::overlord_die17, 106, fnum::overlord_die18, overlord_die17_act}, // $s_wtdt16
	{fnum::overlord_die18, 107, fnum::overlord_die19, overlord_die18_act}, // $s_wtdt17
	{fnum::overlord_die19, 107, fnum::overlord_die19, overlord_die19_act}, // $s_wtdt17
};
// clang-format on
extern const game::FrameTable rogue_s_wrath_frames {frames_rogue_s_wrath, (int)Q_COUNTOF (frames_rogue_s_wrath)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void isSpawnPointEmpty ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::isSpawnPointEmpty (Ent (I (OFS_PARM0)));
}
void overlord_find_dest3 ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::overlord_find_dest3 ().ofs ();
}
void overlord_find_dest ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::overlord_find_dest ().ofs ();
}
void overlord_teleport ()
{
	float* const qg = qcvm->globals;
	qc::overlord_teleport (game::self ());
	QCPP_DONEG ();
}
void overlord_smash ()
{
	float* const qg = qcvm->globals;
	qc::overlord_smash ();
	QCPP_DONEG ();
}
void overlord_melee ()
{
	float* const qg = qcvm->globals;
	qc::overlord_melee ();
	QCPP_DONEG ();
}
void overlord_missile ()
{
	float* const qg = qcvm->globals;
	qc::overlord_missile ();
	QCPP_DONEG ();
}
void overlord_pain ()
{
	float* const qg = qcvm->globals;
	qc::overlord_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ol_toss ()
{
	float* const qg = qcvm->globals;
	qc::ol_toss (game::self (), game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void monster_super_wrath ()
{
	float* const qg = qcvm->globals;
	qc::monster_super_wrath (game::self ());
	QCPP_DONEG ();
}
void info_overlord_destination ()
{
	float* const qg = qcvm->globals;
	qc::info_overlord_destination (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
