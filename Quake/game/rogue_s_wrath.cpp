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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
constexpr int pain_finished = 476;
constexpr int velocity = 16;
constexpr int nextthink = 46;
constexpr int model = 29;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_melee = 466;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int origin = 10;
} // namespace fld
namespace qb
{
constexpr int findradius = 20;
constexpr int find = 17;
constexpr int makevectors = 2;
constexpr int nextent = 41;
constexpr int setorigin = 3;
constexpr int WriteVec3 = 273;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// rogue_s_wrath.qc:43
float isSpawnPointEmpty (int thePoint)
{
	QCPP_ENTERF(8014, 3);
	int neighbors, start;
	// neighbors = findradius (thePoint.origin, 64);
	neighbors = QBUILTINI(qb::findradius, E(thePoint)->origin, 64.0f);
	// if(neighbors == world)
	if (neighbors == G->world)
	{
		// return 1;
		return QRET(1.0f);
	}
	// start = neighbors;
	start = neighbors;
	// while (neighbors)
s389665:
	QCPP_LOOP(1);
	if (neighbors)
	{
		// if(neighbors != thePoint)
		if (neighbors != thePoint)
		{
			// if(neighbors.flags & FL_MONSTER)
			if ((float)((int)E(neighbors)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// return 0;
				return QRET(0.0f);
			}
			// else if(neighbors.classname == "player")
			if (QCPP_SEQ(E(neighbors)->classname, QSTR(53483, "player")))
			{
				// return 0;
				return QRET(0.0f);
			}
			// else if(neighbors.think)
			if (E(neighbors)->think)
			{
				// return 0;
				return QRET(0.0f);
			}
			// neighbors = neighbors.chain;
		}
		neighbors = E(neighbors)->chain;
		// if(neighbors == start)
		if (!(neighbors == start)) goto s389665;
		// return 1;
		return QRET(1.0f);
	}
	// return 1;
	return QRET(1.0f);
}

// rogue_s_wrath.qc:78
int overlord_find_dest3 ()
{
	QCPP_ENTERF(8015, 7);
	float theDist, curDist, dot;
	int furthestDest, bestDest, curDest, thePlayer;
	glm::vec3 curVector;
	bool t0;
	// furthestDest = world;
	furthestDest = G->world;
	// bestDest = world;
	bestDest = G->world;
	// theDist=0;
	theDist = 0.0f;
	// thePlayer=VR_Player();
	thePlayer = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// curDest=world;
	curDest = G->world;
	// makevectors(thePlayer.angles);
	QBUILTIN(qb::makevectors, E(thePlayer)->angles);
	// curDest = find(curDest, classname, "info_overlord_destination");
	for (;;)
	{
		QCPP_LOOP(4);
		curDest = QBUILTINI(qb::find, curDest, fld::classname, QSTR(62652, "info_overlord_destination"));
		// if(curDest == world)
		if (curDest == G->world)
		{
			// if(bestDest != world)
			if (bestDest != G->world)
			{
				// return bestDest;
				return QRET(bestDest);
			}
			// return furthestDest;
			return QRET(furthestDest);
		}
		// if(isSpawnPointEmpty(curDest))
		t0 = qc::isSpawnPointEmpty(curDest) != 0.0f;
		if (!t0) continue;
		// curVector = curDest.origin - thePlayer.origin;
		curVector = E(curDest)->origin - E(thePlayer)->origin;
		// curDist = vlen(curVector);
		curDist = qbi::vlen(curVector);
		// curVector = normalize(curVector);
		curVector = qbi::normalize(curVector);
		// dot = curVector * v_forward;
		dot = qdot(curVector, G->v_forward);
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
		if (!(curDist > theDist)) continue;
		// furthestDest = curDest;
		furthestDest = curDest;
		// theDist = curDist;
		theDist = curDist;
	}
	// }
}

// rogue_s_wrath.qc:136
int overlord_find_dest ()
{
	QCPP_ENTERF(8016, 4);
	float loopCount;
	int curDest, lastDest;
	bool t0;
	// curDest = find(world, classname, "info_overlord_destination");
	curDest = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62652, "info_overlord_destination"));
	// if(curDest != world)
	if (curDest != G->world)
	{
		// lastDest = curDest;
		lastDest = curDest;
		// loopCount = random()*5;
		loopCount = qbi::random() * 5.0f;
		// while (loopCount > 1)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(loopCount > 1.0f)) goto s389766;
			// curDest = nextent (curDest);
			curDest = QBUILTINI(qb::nextent, curDest);
			// curDest = find(curDest, classname, "info_overlord_destination");
			curDest = QBUILTINI(qb::find, curDest, fld::classname, QSTR(62652, "info_overlord_destination"));
			// if(curDest != world)
			if (!(curDest != G->world)) break;
			// if(isSpawnPointEmpty(curDest))
			t0 = qc::isSpawnPointEmpty(curDest) != 0.0f;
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
			curDest = G->world;
		}
		// else
		// return lastDest;
		return QRET(lastDest);
		// return curDest;
s389766:
		return QRET(curDest);
	}
	// return curDest;
	return QRET(curDest);
}

// rogue_s_wrath.qc:171
void overlord_teleport ()
{
	QCPP_ENTERF(8017, 3);
	float chance, t0;
	int theDest;
	glm::vec3 org;
	// if(!(self.spawnflags & 2))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)2.0f)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// chance = random();
	chance = qbi::random();
	// if(chance > 0.75)
	if (chance > 0.75f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// theDest = overlord_find_dest3();
	theDest = qc::overlord_find_dest3();
	// if(theDest == world)
	if (theDest == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// spawn_tfog (self.origin);
	qc::spawn_tfog(E(G->self)->origin);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// org = theDest.origin + 32 * v_forward;
	org = E(theDest)->origin + (32.0f * G->v_forward);
	// spawn_tfog (org);
	qc::spawn_tfog(org);
	// spawn_tdeath(theDest.origin, self);
	qc::spawn_tdeath(E(theDest)->origin, G->self);
	// setorigin(self, theDest.origin);
	QBUILTIN(qb::setorigin, G->self, E(theDest)->origin);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 389801, t0);
	// };
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:203
void overlord_stand1 ()
{
	QCPP_ENTERF(8018, 2);
	// void()  overlord_stand1 =[    $s_wtwk01,    overlord_stand1 ] { ai_stand();};
	QCPP_STATE(1.0f, G->overlord_stand1);
	QCPP_CALL(389805, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:205
void overlord_walk01 ()
{
	QCPP_ENTERF(8019, 3);
	// void()    overlord_walk01 =[    $s_wtwk01,    overlord_walk02 ] { ai_walk(8); };
	QCPP_STATE(1.0f, G->overlord_walk02);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389809, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:206
void overlord_walk02 ()
{
	QCPP_ENTERF(8020, 3);
	// void()    overlord_walk02 =[    $s_wtwk02,    overlord_walk03 ] { ai_walk(8); };
	QCPP_STATE(2.0f, G->overlord_walk03);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389813, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:207
void overlord_walk03 ()
{
	QCPP_ENTERF(8021, 3);
	// void()    overlord_walk03 =[    $s_wtwk03,    overlord_walk04 ] { ai_walk(8); };
	QCPP_STATE(3.0f, G->overlord_walk04);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389817, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:208
void overlord_walk04 ()
{
	QCPP_ENTERF(8022, 3);
	// void()    overlord_walk04 =[    $s_wtwk04,    overlord_walk05 ] { ai_walk(8); };
	QCPP_STATE(4.0f, G->overlord_walk05);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389821, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:209
void overlord_walk05 ()
{
	QCPP_ENTERF(8023, 3);
	// void()    overlord_walk05 =[    $s_wtwk05,    overlord_walk06 ] { ai_walk(8); };
	QCPP_STATE(5.0f, G->overlord_walk06);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389825, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:210
void overlord_walk06 ()
{
	QCPP_ENTERF(8024, 3);
	// void()    overlord_walk06 =[    $s_wtwk06,    overlord_walk07 ] { ai_walk(8); };
	QCPP_STATE(6.0f, G->overlord_walk07);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389829, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:211
void overlord_walk07 ()
{
	QCPP_ENTERF(8025, 3);
	// void()    overlord_walk07 =[    $s_wtwk07,    overlord_walk08 ] { ai_walk(8); };
	QCPP_STATE(7.0f, G->overlord_walk08);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389833, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:212
void overlord_walk08 ()
{
	QCPP_ENTERF(8026, 3);
	// void()    overlord_walk08 =[    $s_wtwk08,    overlord_walk09 ] { ai_walk(8); };
	QCPP_STATE(8.0f, G->overlord_walk09);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389837, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:213
void overlord_walk09 ()
{
	QCPP_ENTERF(8027, 3);
	// void()    overlord_walk09 =[    $s_wtwk09,    overlord_walk10 ] { ai_walk(8); };
	QCPP_STATE(9.0f, G->overlord_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389841, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:214
void overlord_walk10 ()
{
	QCPP_ENTERF(8028, 3);
	// void()    overlord_walk10 =[    $s_wtwk10,    overlord_walk11 ] { ai_walk(8); };
	QCPP_STATE(10.0f, G->overlord_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389845, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:215
void overlord_walk11 ()
{
	QCPP_ENTERF(8029, 3);
	// void()    overlord_walk11 =[    $s_wtwk11,    overlord_walk12 ] { ai_walk(8); };
	QCPP_STATE(11.0f, G->overlord_walk12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389849, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:216
void overlord_walk12 ()
{
	QCPP_ENTERF(8030, 3);
	// void()    overlord_walk12 =[    $s_wtwk12,    overlord_walk13 ] { ai_walk(8); };
	QCPP_STATE(12.0f, G->overlord_walk13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389853, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:217
void overlord_walk13 ()
{
	QCPP_ENTERF(8031, 3);
	// void()    overlord_walk13 =[    $s_wtwk13,    overlord_walk14 ] { ai_walk(8); };
	QCPP_STATE(13.0f, G->overlord_walk14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389857, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:218
void overlord_walk14 ()
{
	QCPP_ENTERF(8032, 3);
	// void()    overlord_walk14 =[    $s_wtwk14,    overlord_walk15 ] { ai_walk(8); };
	QCPP_STATE(14.0f, G->overlord_walk15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389861, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:219
void overlord_walk15 ()
{
	QCPP_ENTERF(8033, 3);
	// void()    overlord_walk15 =[    $s_wtwk15,    overlord_walk01 ] { ai_walk(8); };
	QCPP_STATE(15.0f, G->overlord_walk01);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389865, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:221
void overlord_run01 ()
{
	QCPP_ENTERF(8034, 3);
	// void()    overlord_run01 =[ $s_wtwk01,    overlord_run02 ] { ai_run(12); };
	QCPP_STATE(1.0f, G->overlord_run02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389869, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:222
void overlord_run02 ()
{
	QCPP_ENTERF(8035, 3);
	// void()    overlord_run02 =[ $s_wtwk02,    overlord_run03 ] { ai_run(12); };
	QCPP_STATE(2.0f, G->overlord_run03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389873, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:223
void overlord_run03 ()
{
	QCPP_ENTERF(8036, 3);
	// void()    overlord_run03 =[ $s_wtwk03,    overlord_run04 ] { ai_run(12); };
	QCPP_STATE(3.0f, G->overlord_run04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389877, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:224
void overlord_run04 ()
{
	QCPP_ENTERF(8037, 3);
	// void()    overlord_run04 =[ $s_wtwk04,    overlord_run05 ] { ai_run(12); };
	QCPP_STATE(4.0f, G->overlord_run05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389881, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:225
void overlord_run05 ()
{
	QCPP_ENTERF(8038, 3);
	// void()    overlord_run05 =[ $s_wtwk05,    overlord_run06 ] { ai_run(12); };
	QCPP_STATE(5.0f, G->overlord_run06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389885, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:226
void overlord_run06 ()
{
	QCPP_ENTERF(8039, 3);
	// void()    overlord_run06 =[ $s_wtwk06,    overlord_run07 ] { ai_run(12); };
	QCPP_STATE(6.0f, G->overlord_run07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389889, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:227
void overlord_run07 ()
{
	QCPP_ENTERF(8040, 3);
	// void()    overlord_run07 =[ $s_wtwk07,    overlord_run08 ] { ai_run(12); };
	QCPP_STATE(7.0f, G->overlord_run08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389893, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:228
void overlord_run08 ()
{
	QCPP_ENTERF(8041, 3);
	// void()    overlord_run08 =[ $s_wtwk08,    overlord_run09 ] { ai_run(12); };
	QCPP_STATE(8.0f, G->overlord_run09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389897, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:229
void overlord_run09 ()
{
	QCPP_ENTERF(8042, 3);
	// void()    overlord_run09 =[ $s_wtwk09,    overlord_run10 ] { ai_run(12); };
	QCPP_STATE(9.0f, G->overlord_run10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389901, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:230
void overlord_run10 ()
{
	QCPP_ENTERF(8043, 3);
	// void()    overlord_run10 =[ $s_wtwk10,    overlord_run11 ] { ai_run(12); };
	QCPP_STATE(10.0f, G->overlord_run11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389905, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:231
void overlord_run11 ()
{
	QCPP_ENTERF(8044, 3);
	// void()    overlord_run11 =[ $s_wtwk11,    overlord_run12 ] { ai_run(12); };
	QCPP_STATE(11.0f, G->overlord_run12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389909, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:232
void overlord_run12 ()
{
	QCPP_ENTERF(8045, 3);
	// void()    overlord_run12 =[ $s_wtwk12,    overlord_run13 ] { ai_run(12); };
	QCPP_STATE(12.0f, G->overlord_run13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389913, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:233
void overlord_run13 ()
{
	QCPP_ENTERF(8046, 3);
	// void()    overlord_run13 =[ $s_wtwk13,    overlord_run14 ] { ai_run(12); };
	QCPP_STATE(13.0f, G->overlord_run14);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389917, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:234
void overlord_run14 ()
{
	QCPP_ENTERF(8047, 3);
	// void()    overlord_run14 =[ $s_wtwk14,    overlord_run15 ] { ai_run(12); };
	QCPP_STATE(14.0f, G->overlord_run15);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389921, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:235
void overlord_run15 ()
{
	QCPP_ENTERF(8048, 3);
	// void()    overlord_run15 =[ $s_wtwk15,    overlord_run01 ] { ai_run(12); };
	QCPP_STATE(15.0f, G->overlord_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389925, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:242
void overlord_at_a01 ()
{
	QCPP_ENTERF(8049, 3);
	// void()    overlord_at_a01 =[    $s_wtaa01, overlord_at_a02 ] { ai_charge(12);};
	QCPP_STATE(16.0f, G->overlord_at_a02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389929, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:243
void overlord_at_a02 ()
{
	QCPP_ENTERF(8050, 3);
	// void()    overlord_at_a02 =[    $s_wtaa02, overlord_at_a03 ] { ai_charge(12);};
	QCPP_STATE(17.0f, G->overlord_at_a03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389933, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:244
void overlord_at_a03 ()
{
	QCPP_ENTERF(8051, 3);
	// void()    overlord_at_a03 =[    $s_wtaa03, overlord_at_a04 ] { ai_charge(12);};
	QCPP_STATE(18.0f, G->overlord_at_a04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389937, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:245
void overlord_at_a04 ()
{
	QCPP_ENTERF(8052, 3);
	// void()    overlord_at_a04 =[    $s_wtaa04, overlord_at_a05 ] { ai_charge(12);};
	QCPP_STATE(19.0f, G->overlord_at_a05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389941, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:246
void overlord_at_a05 ()
{
	QCPP_ENTERF(8053, 3);
	// void()    overlord_at_a05 =[    $s_wtaa05, overlord_at_a06 ] { ai_charge(12);};
	QCPP_STATE(20.0f, G->overlord_at_a06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389945, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:247
void overlord_at_a06 ()
{
	QCPP_ENTERF(8054, 3);
	// void()    overlord_at_a06 =[    $s_wtaa06, overlord_at_a07 ] { ai_charge(12);};
	QCPP_STATE(21.0f, G->overlord_at_a07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389949, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:248
void overlord_at_a07 ()
{
	QCPP_ENTERF(8055, 2);
	// void()  overlord_at_a07 =[  $s_wtaa07, overlord_at_a08 ] {overlord_smash();};
	QCPP_STATE(22.0f, G->overlord_at_a08);
	QCPP_CALL(389952, 0, qct::overlord_smash);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:249
void overlord_at_a08 ()
{
	QCPP_ENTERF(8056, 3);
	// void()    overlord_at_a08 =[    $s_wtaa08, overlord_at_a09 ] { ai_charge(12);};
	QCPP_STATE(23.0f, G->overlord_at_a09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389956, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:250
void overlord_at_a09 ()
{
	QCPP_ENTERF(8057, 3);
	// void()    overlord_at_a09 =[    $s_wtaa09, overlord_at_a10 ] { ai_charge(12);};
	QCPP_STATE(24.0f, G->overlord_at_a10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389960, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:251
void overlord_at_a10 ()
{
	QCPP_ENTERF(8058, 3);
	// void()    overlord_at_a10 =[    $s_wtaa10, overlord_run01 ] { ai_charge(12);};
	QCPP_STATE(25.0f, G->overlord_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389964, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:253
void overlord_at_b01 ()
{
	QCPP_ENTERF(8059, 3);
	// void()    overlord_at_b01 =[    $s_wtab01,    overlord_at_b02 ] { ai_charge(12);};
	QCPP_STATE(26.0f, G->overlord_at_b02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389968, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:254
void overlord_at_b02 ()
{
	QCPP_ENTERF(8060, 3);
	// void()    overlord_at_b02 =[    $s_wtab02,    overlord_at_b03 ] { ai_charge(12);};
	QCPP_STATE(27.0f, G->overlord_at_b03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389972, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:255
void overlord_at_b03 ()
{
	QCPP_ENTERF(8061, 3);
	// void()    overlord_at_b03 =[    $s_wtab03,    overlord_at_b04 ] { ai_charge(12);};
	QCPP_STATE(28.0f, G->overlord_at_b04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389976, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:256
void overlord_at_b04 ()
{
	QCPP_ENTERF(8062, 3);
	// void()    overlord_at_b04 =[    $s_wtab04,    overlord_at_b05 ] { ai_charge(12);};
	QCPP_STATE(29.0f, G->overlord_at_b05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389980, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:257
void overlord_at_b05 ()
{
	QCPP_ENTERF(8063, 3);
	// void()    overlord_at_b05 =[    $s_wtab05,    overlord_at_b06 ] { ai_charge(12);};
	QCPP_STATE(30.0f, G->overlord_at_b06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389984, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:258
void overlord_at_b06 ()
{
	QCPP_ENTERF(8064, 3);
	// void()  overlord_at_b06 =[  $s_wtab06,  overlord_at_b07 ] { ai_charge(12);};
	QCPP_STATE(31.0f, G->overlord_at_b07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389988, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:259
void overlord_at_b07 ()
{
	QCPP_ENTERF(8065, 3);
	// void()    overlord_at_b07 =[    $s_wtab07,    overlord_at_b08 ] { ai_charge(12);};
	QCPP_STATE(32.0f, G->overlord_at_b08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389992, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:260
void overlord_at_b08 ()
{
	QCPP_ENTERF(8066, 2);
	// void()  overlord_at_b08 =[  $s_wtab08,  overlord_at_b09 ] {overlord_smash();};
	QCPP_STATE(33.0f, G->overlord_at_b09);
	QCPP_CALL(389995, 0, qct::overlord_smash);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:261
void overlord_at_b09 ()
{
	QCPP_ENTERF(8067, 3);
	// void()    overlord_at_b09 =[    $s_wtab09,    overlord_at_b10 ] { ai_charge(12);};
	QCPP_STATE(34.0f, G->overlord_at_b10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389999, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:262
void overlord_at_b10 ()
{
	QCPP_ENTERF(8068, 3);
	// void()    overlord_at_b10 =[    $s_wtab10,    overlord_at_b11 ] { ai_charge(12);};
	QCPP_STATE(35.0f, G->overlord_at_b11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390003, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:263
void overlord_at_b11 ()
{
	QCPP_ENTERF(8069, 3);
	// void()    overlord_at_b11 =[    $s_wtab11,    overlord_at_b12 ] { ai_charge(12);};
	QCPP_STATE(36.0f, G->overlord_at_b12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390007, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:264
void overlord_at_b12 ()
{
	QCPP_ENTERF(8070, 3);
	// void()    overlord_at_b12 =[    $s_wtab12,    overlord_at_b13 ] { ai_charge(12);};
	QCPP_STATE(37.0f, G->overlord_at_b13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390011, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:265
void overlord_at_b13 ()
{
	QCPP_ENTERF(8071, 3);
	// void()    overlord_at_b13 =[    $s_wtab13,    overlord_at_b14 ] { ai_charge(12);};
	QCPP_STATE(38.0f, G->overlord_at_b14);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390015, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:266
void overlord_at_b14 ()
{
	QCPP_ENTERF(8072, 3);
	// void()    overlord_at_b14 =[    $s_wtab14,    overlord_run01 ] { ai_charge(12);};
	QCPP_STATE(39.0f, G->overlord_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390019, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:268
void overlord_at_c01 ()
{
	QCPP_ENTERF(8073, 3);
	// void()    overlord_at_c01 =[    $s_wtac01,    overlord_at_c02 ] { ai_charge(12);};
	QCPP_STATE(40.0f, G->overlord_at_c02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390023, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:269
void overlord_at_c02 ()
{
	QCPP_ENTERF(8074, 3);
	// void()    overlord_at_c02 =[    $s_wtac02,    overlord_at_c03 ] { ai_charge(12);};
	QCPP_STATE(41.0f, G->overlord_at_c03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390027, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:270
void overlord_at_c03 ()
{
	QCPP_ENTERF(8075, 3);
	// void()    overlord_at_c03 =[    $s_wtac03,    overlord_at_c04 ] { ai_charge(12);};
	QCPP_STATE(42.0f, G->overlord_at_c04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390031, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:271
void overlord_at_c04 ()
{
	QCPP_ENTERF(8076, 3);
	// void()    overlord_at_c04 =[    $s_wtac04,    overlord_at_c05 ] { ai_charge(12);};
	QCPP_STATE(43.0f, G->overlord_at_c05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390035, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:272
void overlord_at_c05 ()
{
	QCPP_ENTERF(8077, 3);
	// void()    overlord_at_c05 =[    $s_wtac05,    overlord_at_c06 ] { ai_charge(12);};
	QCPP_STATE(44.0f, G->overlord_at_c06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390039, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:273
void overlord_at_c06 ()
{
	QCPP_ENTERF(8078, 2);
	// void()  overlord_at_c06 =[  $s_wtac06,  overlord_at_c07 ] {overlord_smash();};
	QCPP_STATE(45.0f, G->overlord_at_c07);
	QCPP_CALL(390042, 0, qct::overlord_smash);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:274
void overlord_at_c07 ()
{
	QCPP_ENTERF(8079, 3);
	// void()    overlord_at_c07 =[    $s_wtac07,    overlord_at_c08 ] { ai_charge(12);};
	QCPP_STATE(46.0f, G->overlord_at_c08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390046, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:275
void overlord_at_c08 ()
{
	QCPP_ENTERF(8080, 3);
	// void()    overlord_at_c08 =[    $s_wtac08,    overlord_at_c09 ] { ai_charge(12);};
	QCPP_STATE(47.0f, G->overlord_at_c09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390050, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:276
void overlord_at_c09 ()
{
	QCPP_ENTERF(8081, 3);
	// void()    overlord_at_c09 =[    $s_wtac09,    overlord_at_c10 ] { ai_charge(12);};
	QCPP_STATE(48.0f, G->overlord_at_c10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390054, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:277
void overlord_at_c10 ()
{
	QCPP_ENTERF(8082, 3);
	// void()    overlord_at_c10 =[    $s_wtac10,    overlord_at_c11 ] { ai_charge(12);};
	QCPP_STATE(49.0f, G->overlord_at_c11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390058, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:278
void overlord_at_c11 ()
{
	QCPP_ENTERF(8083, 2);
	// void()  overlord_at_c11 =[  $s_wtac11,  overlord_at_c12 ] {overlord_smash();};
	QCPP_STATE(50.0f, G->overlord_at_c12);
	QCPP_CALL(390061, 0, qct::overlord_smash);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:279
void overlord_at_c12 ()
{
	QCPP_ENTERF(8084, 3);
	// void()    overlord_at_c12 =[    $s_wtac12,    overlord_at_c13 ] { ai_charge(12);};
	QCPP_STATE(51.0f, G->overlord_at_c13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390065, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:280
void overlord_at_c13 ()
{
	QCPP_ENTERF(8085, 3);
	// void()    overlord_at_c13 =[    $s_wtac13,    overlord_at_c14 ] { ai_charge(12);};
	QCPP_STATE(52.0f, G->overlord_at_c14);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390069, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:281
void overlord_at_c14 ()
{
	QCPP_ENTERF(8086, 3);
	// void()    overlord_at_c14 =[    $s_wtac14,    overlord_run01 ] { ai_charge(12);};
	QCPP_STATE(53.0f, G->overlord_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390073, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:284
void overlord_smash ()
{
	QCPP_ENTERF(8087, 2);
	float smashDmg;
	int t0;
	glm::vec3 delta, v0;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI(qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self));
	if (!t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// ai_charge(10);
	qc::ai_charge(10.0f);
	// delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, FALSE))
	t0 = QI(qc::VR_MeleeBlow_Near(100.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		QCPP_LEAVE(); return;
	}
	// smashDmg = 20 + random () * 10;
	t0 = QI(qbi::random() * 10.0f);
	smashDmg = 20.0f + QF(t0);
	// sound(self, CHAN_WEAPON, "s_wrath/smash.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(62653, "s_wrath/smash.wav"), 1.0f, G->TRUE_);
	// T_Damage(self.enemy, self, self, smashDmg);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, smashDmg);
	// delta = normalize(self.enemy.origin - self.origin + self.enemy.view_ofs);
	v0 = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	delta = qbi::normalize(v0 + E(E(G->self)->enemy)->view_ofs);
	// SpawnBlood (self.enemy.origin - delta * 30, delta * -100, smashDmg);
	v0 = E(E(G->self)->enemy)->origin - (delta * 30.0f);
	qc::SpawnBlood(v0, delta * -100.0f, smashDmg);
	// };
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:309
void overlord_melee ()
{
	QCPP_ENTERF(8088, 1);
	float r;
	// r = random();
	r = qbi::random();
	// if(r < 0.33)
	if (r < 0.330000013f)
	{
		// overlord_at_a01();
		qc::overlord_at_a01();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(r < 0.66)
	if (r < 0.660000026f)
	{
		// overlord_at_b01();
		qc::overlord_at_b01();
		// };
		QCPP_LEAVE(); return;
	}
	// overlord_at_c01();
	qc::overlord_at_c01();
	// };
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:333
void overlord_msl_a01 ()
{
	QCPP_ENTERF(8089, 3);
	// void() overlord_msl_a01 =[ $s_wtba01, overlord_msl_a02 ] { ai_charge(12);};
	QCPP_STATE(54.0f, G->overlord_msl_a02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390144, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:334
void overlord_msl_a02 ()
{
	QCPP_ENTERF(8090, 3);
	// void() overlord_msl_a02 =[ $s_wtba02, overlord_msl_a03 ] { ai_charge(12);};
	QCPP_STATE(55.0f, G->overlord_msl_a03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390148, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:335
void overlord_msl_a03 ()
{
	QCPP_ENTERF(8091, 3);
	// void() overlord_msl_a03 =[ $s_wtba03, overlord_msl_a04 ] { ai_charge(12);};
	QCPP_STATE(56.0f, G->overlord_msl_a04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390152, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:336
void overlord_msl_a04 ()
{
	QCPP_ENTERF(8092, 3);
	// void() overlord_msl_a04 =[ $s_wtba04, overlord_msl_a05 ] { ai_charge(12);};
	QCPP_STATE(57.0f, G->overlord_msl_a05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390156, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:337
void overlord_msl_a05 ()
{
	QCPP_ENTERF(8093, 3);
	// void() overlord_msl_a05 =[ $s_wtba05, overlord_msl_a06 ] { ai_charge(12);};
	QCPP_STATE(58.0f, G->overlord_msl_a06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390160, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:338
void overlord_msl_a06 ()
{
	QCPP_ENTERF(8094, 3);
	// void() overlord_msl_a06 =[ $s_wtba06, overlord_msl_a07 ] {WrathMissile(4);};
	QCPP_STATE(59.0f, G->overlord_msl_a07);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(390164, 1, qct::WrathMissile);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:339
void overlord_msl_a07 ()
{
	QCPP_ENTERF(8095, 3);
	// void() overlord_msl_a07 =[ $s_wtba07, overlord_msl_a08 ] { ai_charge(12);};
	QCPP_STATE(60.0f, G->overlord_msl_a08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390168, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:340
void overlord_msl_a08 ()
{
	QCPP_ENTERF(8096, 3);
	// void() overlord_msl_a08 =[ $s_wtba08, overlord_msl_a09 ] { ai_charge(12);};
	QCPP_STATE(61.0f, G->overlord_msl_a09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390172, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:341
void overlord_msl_a09 ()
{
	QCPP_ENTERF(8097, 3);
	// void() overlord_msl_a09 =[ $s_wtba09, overlord_msl_a10 ] { ai_charge(12);};
	QCPP_STATE(62.0f, G->overlord_msl_a10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390176, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:342
void overlord_msl_a10 ()
{
	QCPP_ENTERF(8098, 3);
	// void() overlord_msl_a10 =[ $s_wtba10, overlord_msl_a11 ] { ai_charge(12);};
	QCPP_STATE(63.0f, G->overlord_msl_a11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390180, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:343
void overlord_msl_a11 ()
{
	QCPP_ENTERF(8099, 3);
	// void() overlord_msl_a11 =[ $s_wtba11, overlord_msl_a12 ] { ai_charge(12);};
	QCPP_STATE(64.0f, G->overlord_msl_a12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390184, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:344
void overlord_msl_a12 ()
{
	QCPP_ENTERF(8100, 2);
	// void() overlord_msl_a12 =[ $s_wtba12, overlord_run01 ] {overlord_teleport();};
	QCPP_STATE(65.0f, G->overlord_run01);
	QCPP_CALL(390187, 0, qct::overlord_teleport);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:347
void overlord_missile ()
{
	QCPP_ENTERF(8101, 1);
	[[maybe_unused]] float r;
	// r = random();
	r = qbi::random();
	// overlord_msl_a01();
	qc::overlord_msl_a01();
	// };
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:357
void overlord_pn_a01 ()
{
	QCPP_ENTERF(8102, 2);
	// void()    overlord_pn_a01    =[    $s_wtpa01,    overlord_pn_a02    ] {};
	QCPP_STATE(66.0f, G->overlord_pn_a02);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:358
void overlord_pn_a02 ()
{
	QCPP_ENTERF(8103, 2);
	// void()    overlord_pn_a02    =[    $s_wtpa02,    overlord_pn_a03    ] {};
	QCPP_STATE(67.0f, G->overlord_pn_a03);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:359
void overlord_pn_a03 ()
{
	QCPP_ENTERF(8104, 2);
	// void()  overlord_pn_a03 =[  $s_wtpa03,  overlord_pn_a04 ] {overlord_teleport();};
	QCPP_STATE(68.0f, G->overlord_pn_a04);
	QCPP_CALL(390198, 0, qct::overlord_teleport);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:360
void overlord_pn_a04 ()
{
	QCPP_ENTERF(8105, 2);
	// void()    overlord_pn_a04    =[    $s_wtpa04,    overlord_pn_a05    ] {};
	QCPP_STATE(69.0f, G->overlord_pn_a05);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:361
void overlord_pn_a05 ()
{
	QCPP_ENTERF(8106, 2);
	// void()    overlord_pn_a05    =[    $s_wtpa05,    overlord_pn_a06    ] {};
	QCPP_STATE(70.0f, G->overlord_pn_a06);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:362
void overlord_pn_a06 ()
{
	QCPP_ENTERF(8107, 2);
	// void()    overlord_pn_a06    =[    $s_wtpa06,    overlord_pn_a07    ] {};
	QCPP_STATE(71.0f, G->overlord_pn_a07);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:363
void overlord_pn_a07 ()
{
	QCPP_ENTERF(8108, 2);
	// void()    overlord_pn_a07    =[    $s_wtpa07,    overlord_run01  ] {};
	QCPP_STATE(72.0f, G->overlord_run01);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:365
void overlord_pn_b01 ()
{
	QCPP_ENTERF(8109, 2);
	// void()    overlord_pn_b01    =[    $s_wtpb01,    overlord_pn_b02    ] {};
	QCPP_STATE(80.0f, G->overlord_pn_b02);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:366
void overlord_pn_b02 ()
{
	QCPP_ENTERF(8110, 2);
	// void()    overlord_pn_b02    =[    $s_wtpb02,    overlord_pn_b03    ] {};
	QCPP_STATE(81.0f, G->overlord_pn_b03);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:367
void overlord_pn_b03 ()
{
	QCPP_ENTERF(8111, 2);
	// void()  overlord_pn_b03 =[  $s_wtpb03,  overlord_pn_b04 ] {overlord_teleport();};
	QCPP_STATE(82.0f, G->overlord_pn_b04);
	QCPP_CALL(390213, 0, qct::overlord_teleport);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:368
void overlord_pn_b04 ()
{
	QCPP_ENTERF(8112, 2);
	// void()    overlord_pn_b04    =[    $s_wtpb04,    overlord_pn_b05    ] {};
	QCPP_STATE(83.0f, G->overlord_pn_b05);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:369
void overlord_pn_b05 ()
{
	QCPP_ENTERF(8113, 2);
	// void()    overlord_pn_b05    =[    $s_wtpb05,    overlord_pn_b06    ] {};
	QCPP_STATE(84.0f, G->overlord_pn_b06);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:370
void overlord_pn_b06 ()
{
	QCPP_ENTERF(8114, 2);
	// void()    overlord_pn_b06    =[    $s_wtpb06,    overlord_pn_b07    ] {};
	QCPP_STATE(85.0f, G->overlord_pn_b07);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:371
void overlord_pn_b07 ()
{
	QCPP_ENTERF(8115, 2);
	// void()    overlord_pn_b07    =[    $s_wtpb07,    overlord_run01  ] {};
	QCPP_STATE(86.0f, G->overlord_run01);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:375
void overlord_pain (int, float)
{
	QCPP_ENTERF(8116, 3);
	float r;
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// r = random();
	r = qbi::random();
	// if(r > 0.2)
	if (r > 0.200000003f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(r < 0.15)
	if (r < 0.150000006f)
	{
		// overlord_pn_a01();
		qc::overlord_pn_a01();
		// else
		// overlord_pn_b01();
	}
	else
	{
		qc::overlord_pn_b01();
		// self.pain_finished = time + 2;
	}
	QSETF(G->self, fld::pain_finished, 390238, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "wrath/wpain.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62654, "wrath/wpain.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:396
void ol_toss (int gibName)
{
	QCPP_ENTERF(8117, 2);
	float t0;
	int myGib;
	glm::vec3 flingVelocity;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// flingVelocity = v_forward*250 + v_up*300;
	flingVelocity = (G->v_forward * 250.0f) + (G->v_up * 300.0f);
	// flingVelocity = flingVelocity + v_up * (random() * 100 - 50);
	t0 = qbi::random() * 100.0f;
	flingVelocity = flingVelocity + (G->v_up * (t0 - 50.0f));
	// flingVelocity = flingVelocity + v_right * (random() * 200 - 100);
	t0 = qbi::random() * 200.0f;
	flingVelocity = flingVelocity + (G->v_right * (t0 - 100.0f));
	// myGib = StartGib (gibName);
	myGib = qc::StartGib(gibName);
	// myGib.velocity = flingVelocity;
	QSETV3(myGib, fld::velocity, 390265, flingVelocity);
	// };
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:410
void overlord_die01 ()
{
	QCPP_ENTERF(8118, 5);
	// void()    overlord_die01 =[ $s_wtdt01, overlord_die02 ] {self.nextthink = time +0.05;};
	QCPP_STATE(91.0f, G->overlord_die02);
	QSETF(G->self, fld::nextthink, 390270, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:411
void overlord_die02 ()
{
	QCPP_ENTERF(8119, 9);
	// void()    overlord_die02 =[ $s_wtdt02, overlord_die03 ]
	QCPP_STATE(92.0f, G->overlord_die03);
	// { self.flags = self.flags | FL_FLY; self.nextthink = time +0.05;};
	QSETF(G->self, fld::flags, 390276, (float)((int)E(G->self)->flags | (int)G->TRUE_));
	QSETF(G->self, fld::nextthink, 390279, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:413
void overlord_die03 ()
{
	QCPP_ENTERF(8120, 5);
	// void()    overlord_die03 =[ $s_wtdt03, overlord_die04 ] {self.nextthink = time +0.05;};
	QCPP_STATE(93.0f, G->overlord_die04);
	QSETF(G->self, fld::nextthink, 390284, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:414
void overlord_die04 ()
{
	QCPP_ENTERF(8121, 5);
	// void()    overlord_die04 =[ $s_wtdt04, overlord_die05 ] {self.nextthink = time +0.05;};
	QCPP_STATE(94.0f, G->overlord_die05);
	QSETF(G->self, fld::nextthink, 390289, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:415
void overlord_die05 ()
{
	QCPP_ENTERF(8122, 5);
	// void()    overlord_die05 =[ $s_wtdt05, overlord_die06 ] {self.nextthink = time +0.05;};
	QCPP_STATE(95.0f, G->overlord_die06);
	QSETF(G->self, fld::nextthink, 390294, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:416
void overlord_die06 ()
{
	QCPP_ENTERF(8123, 5);
	// void()    overlord_die06 =[ $s_wtdt06, overlord_die07 ] {self.nextthink = time +0.05;};
	QCPP_STATE(96.0f, G->overlord_die07);
	QSETF(G->self, fld::nextthink, 390299, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:417
void overlord_die07 ()
{
	QCPP_ENTERF(8124, 5);
	// void()    overlord_die07 =[ $s_wtdt07, overlord_die08 ] {self.nextthink = time +0.05;};
	QCPP_STATE(97.0f, G->overlord_die08);
	QSETF(G->self, fld::nextthink, 390304, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:418
void overlord_die08 ()
{
	QCPP_ENTERF(8125, 5);
	// void()    overlord_die08 =[ $s_wtdt08, overlord_die09 ] {self.nextthink = time +0.05;};
	QCPP_STATE(98.0f, G->overlord_die09);
	QSETF(G->self, fld::nextthink, 390309, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:419
void overlord_die09 ()
{
	QCPP_ENTERF(8126, 5);
	// void()    overlord_die09 =[ $s_wtdt09, overlord_die10 ] {self.nextthink = time +0.05;};
	QCPP_STATE(99.0f, G->overlord_die10);
	QSETF(G->self, fld::nextthink, 390314, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:420
void overlord_die10 ()
{
	QCPP_ENTERF(8127, 5);
	// void()    overlord_die10 =[ $s_wtdt09, overlord_die11 ] {self.nextthink = time +0.05;};
	QCPP_STATE(99.0f, G->overlord_die11);
	QSETF(G->self, fld::nextthink, 390319, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:421
void overlord_die11 ()
{
	QCPP_ENTERF(8128, 5);
	// void()    overlord_die11 =[ $s_wtdt10, overlord_die12 ] {self.nextthink = time +0.05;};
	QCPP_STATE(100.0f, G->overlord_die12);
	QSETF(G->self, fld::nextthink, 390324, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:422
void overlord_die12 ()
{
	QCPP_ENTERF(8129, 5);
	// void()    overlord_die12 =[ $s_wtdt11, overlord_die13 ] {self.nextthink = time +0.05;};
	QCPP_STATE(101.0f, G->overlord_die13);
	QSETF(G->self, fld::nextthink, 390329, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:423
void overlord_die13 ()
{
	QCPP_ENTERF(8130, 5);
	// void()    overlord_die13 =[ $s_wtdt12, overlord_die14 ] {self.nextthink = time +0.05;};
	QCPP_STATE(102.0f, G->overlord_die14);
	QSETF(G->self, fld::nextthink, 390334, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:424
void overlord_die14 ()
{
	QCPP_ENTERF(8131, 5);
	// void()    overlord_die14 =[ $s_wtdt13, overlord_die15 ] {self.nextthink = time +0.05;};
	QCPP_STATE(103.0f, G->overlord_die15);
	QSETF(G->self, fld::nextthink, 390339, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:425
void overlord_die15 ()
{
	QCPP_ENTERF(8132, 5);
	// void()    overlord_die15 =[ $s_wtdt14, overlord_die16 ] {self.nextthink = time +0.05;};
	QCPP_STATE(104.0f, G->overlord_die16);
	QSETF(G->self, fld::nextthink, 390344, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:426
void overlord_die16 ()
{
	QCPP_ENTERF(8133, 5);
	// void()    overlord_die16 =[ $s_wtdt15, overlord_die17 ] {self.nextthink = time +0.05;};
	QCPP_STATE(105.0f, G->overlord_die17);
	QSETF(G->self, fld::nextthink, 390349, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:427
void overlord_die17 ()
{
	QCPP_ENTERF(8134, 6);
	// void()    overlord_die17 =[ $s_wtdt16, overlord_die18 ]
	QCPP_STATE(106.0f, G->overlord_die18);
	// self.model = "";
	QSETI(G->self, fld::model, 390353, QSTR(53425, ""));
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte(G->cVR_OffHand, 4.0f);
	// ol_toss("progs/s_wrtgb2.mdl");
	qc::ol_toss(QSTR(62655, "progs/s_wrtgb2.mdl"));
	// ol_toss("progs/s_wrtgb3.mdl");
	qc::ol_toss(QSTR(62656, "progs/s_wrtgb3.mdl"));
	// ol_toss("progs/wrthgib1.mdl");
	qc::ol_toss(QSTR(62657, "progs/wrthgib1.mdl"));
	// ol_toss("progs/wrthgib2.mdl");
	qc::ol_toss(QSTR(62658, "progs/wrthgib2.mdl"));
	// ol_toss("progs/wrthgib3.mdl");
	qc::ol_toss(QSTR(62659, "progs/wrthgib3.mdl"));
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 390381, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:444
void overlord_die18 ()
{
	QCPP_ENTERF(8135, 5);
	float counter;
	// void()    overlord_die18 =[ $s_wtdt17, overlord_die19 ]
	QCPP_STATE(107.0f, G->overlord_die19);
	// counter = 2;
	counter = 2.0f;
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte(G->cVR_OffHand, 4.0f);
	// while(counter>0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(counter > 0.0f)) break;
		// ol_toss("progs/gib1.mdl");
		qc::ol_toss(QSTR(53702, "progs/gib1.mdl"));
		// ol_toss("progs/gib2.mdl");
		qc::ol_toss(QSTR(53703, "progs/gib2.mdl"));
		// ol_toss("progs/gib3.mdl");
		qc::ol_toss(QSTR(53704, "progs/gib3.mdl"));
		// counter = counter - 1;
		counter = counter - 1.0f;
	}
	// }
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 390412, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_s_wrath.qc:465
void overlord_die19 ()
{
	QCPP_ENTERF(8136, 5);
	float counter;
	// void() overlord_die19 = [ $s_wtdt17, overlord_die19 ]
	QCPP_STATE(107.0f, G->overlord_die19);
	// counter = 2;
	counter = 2.0f;
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte(G->cVR_OffHand, 4.0f);
	// while(counter>0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(counter > 0.0f)) break;
		// ol_toss("progs/gib1.mdl");
		qc::ol_toss(QSTR(53702, "progs/gib1.mdl"));
		// ol_toss("progs/gib2.mdl");
		qc::ol_toss(QSTR(53703, "progs/gib2.mdl"));
		// ol_toss("progs/gib3.mdl");
		qc::ol_toss(QSTR(53704, "progs/gib3.mdl"));
		// counter = counter - 1;
		counter = counter - 1.0f;
	}
	// }
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_super_wrath (1 0 0) (-16 -16 -24) (16 16 32) Ambush BossMode
The super wrath (Overlord).

BossMode enables the superwrath's powershield and the random teleporting.
*/
// rogue_s_wrath.qc:494
void monster_super_wrath ()
{
	QCPP_ENTERF(8137, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/s_wrath.mdl", "progs/s_wrtgb1.mdl", "progs/s_wrtgb2.mdl", "progs/s_wrtgb3.mdl") && VR_Has4("progs/w_ball.mdl", "progs/wr
	t0 = qc::VR_Has4(QSTR(56455, "progs/s_wrath.mdl"), QSTR(62660, "progs/s_wrtgb1.mdl"), QSTR(62655, "progs/s_wrtgb2.mdl"), QSTR(62656, "progs/s_wrtgb3.mdl"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62661, "progs/w_ball.mdl"), QSTR(62657, "progs/wrthgib1.mdl"), QSTR(62658, "progs/wrthgib2.mdl"), QSTR(62659, "progs/wrthgib3.mdl"));
	}
	t0 = (t0 && F(OFS_RETURN)) && qc::VR_Has4(QSTR(62662, "sound/s_wrath/smash.wav"), QSTR(62663, "sound/wrath/watt.wav"), QSTR(62664, "sound/wrath/wdthc.wav"), QSTR(62665, "sound/wrath/wpain.wav"));
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62666, "sound/wrath/wsee.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/s_wrath.mdl");
	QBUILTIN(qb::precache_model, QSTR(56455, "progs/s_wrath.mdl"));
	// precache_model("progs/s_wrtgb1.mdl");
	QBUILTIN(qb::precache_model, QSTR(62660, "progs/s_wrtgb1.mdl"));
	// precache_model("progs/s_wrtgb2.mdl");
	QBUILTIN(qb::precache_model, QSTR(62655, "progs/s_wrtgb2.mdl"));
	// precache_model("progs/s_wrtgb3.mdl");
	QBUILTIN(qb::precache_model, QSTR(62656, "progs/s_wrtgb3.mdl"));
	// precache_model("progs/wrthgib1.mdl");
	QBUILTIN(qb::precache_model, QSTR(62657, "progs/wrthgib1.mdl"));
	// precache_model("progs/wrthgib2.mdl");
	QBUILTIN(qb::precache_model, QSTR(62658, "progs/wrthgib2.mdl"));
	// precache_model("progs/wrthgib3.mdl");
	QBUILTIN(qb::precache_model, QSTR(62659, "progs/wrthgib3.mdl"));
	// precache_model("progs/w_ball.mdl");
	QBUILTIN(qb::precache_model, QSTR(62661, "progs/w_ball.mdl"));
	// precache_sound("wrath/wsee.wav");
	QBUILTIN(qb::precache_sound, QSTR(53645, "wrath/wsee.wav"));
	// precache_sound("wrath/watt.wav");
	QBUILTIN(qb::precache_sound, QSTR(62667, "wrath/watt.wav"));
	// precache_sound("wrath/wpain.wav");
	QBUILTIN(qb::precache_sound, QSTR(62654, "wrath/wpain.wav"));
	// precache_sound("wrath/wdthc.wav");
	QBUILTIN(qb::precache_sound, QSTR(62668, "wrath/wdthc.wav"));
	// precache_sound("s_wrath/smash.wav");
	QBUILTIN(qb::precache_sound, QSTR(62653, "s_wrath/smash.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 390510, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 390512, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/s_wrath.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56455, "progs/s_wrath.mdl"));
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.health = 1000;
	QSETF(G->self, fld::health, 390521, 1000.0f);
	// self.pain_finished = 0;
	QSETF(G->self, fld::pain_finished, 390523, 0.0f);
	// self.th_stand = overlord_stand1;
	QSETI(G->self, fld::th_stand, 390525, G->overlord_stand1);
	// self.th_walk = overlord_walk01;
	QSETI(G->self, fld::th_walk, 390527, G->overlord_walk01);
	// self.th_run = overlord_run01;
	QSETI(G->self, fld::th_run, 390529, G->overlord_run01);
	// self.th_missile = overlord_missile;
	QSETI(G->self, fld::th_missile, 390531, G->overlord_missile);
	// self.th_melee = overlord_melee;
	QSETI(G->self, fld::th_melee, 390533, G->overlord_melee);
	// self.th_pain = overlord_pain;
	QSETI(G->self, fld::th_pain, 390535, G->overlord_pain);
	// self.th_die = overlord_die02;
	QSETI(G->self, fld::th_die, 390537, G->overlord_die02);
	// flymonster_start();
	qc::flymonster_start();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_overlord_destination (.5 .5 .5) (-8 -8 -8) (8 8 32)
This is the destination marker for the overlord.

It does not require any other fields filled in.
*/
// rogue_s_wrath.qc:550
void info_overlord_destination ()
{
	QCPP_ENTERF(8138, 12);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 390542, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 390544, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model = "";
	QSETI(G->self, fld::model, 390546, QSTR(53425, ""));
	// self.origin = self.origin + '0 0 27';
	QSETV3(G->self, fld::origin, 390550, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 27.0f));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void isSpawnPointEmpty ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::isSpawnPointEmpty (I(OFS_PARM0));
}
void overlord_find_dest3 ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::overlord_find_dest3 ();
}
void overlord_find_dest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::overlord_find_dest ();
}
void overlord_teleport ()
{
	float *const qg = qcvm->globals;
	qc::overlord_teleport ();
	QCPP_DONEG();
}
void overlord_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_stand1 ();
	QCPP_DONEG();
}
void overlord_walk01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk01 ();
	QCPP_DONEG();
}
void overlord_walk02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk02 ();
	QCPP_DONEG();
}
void overlord_walk03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk03 ();
	QCPP_DONEG();
}
void overlord_walk04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk04 ();
	QCPP_DONEG();
}
void overlord_walk05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk05 ();
	QCPP_DONEG();
}
void overlord_walk06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk06 ();
	QCPP_DONEG();
}
void overlord_walk07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk07 ();
	QCPP_DONEG();
}
void overlord_walk08 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk08 ();
	QCPP_DONEG();
}
void overlord_walk09 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk09 ();
	QCPP_DONEG();
}
void overlord_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk10 ();
	QCPP_DONEG();
}
void overlord_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk11 ();
	QCPP_DONEG();
}
void overlord_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk12 ();
	QCPP_DONEG();
}
void overlord_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk13 ();
	QCPP_DONEG();
}
void overlord_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk14 ();
	QCPP_DONEG();
}
void overlord_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_walk15 ();
	QCPP_DONEG();
}
void overlord_run01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run01 ();
	QCPP_DONEG();
}
void overlord_run02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run02 ();
	QCPP_DONEG();
}
void overlord_run03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run03 ();
	QCPP_DONEG();
}
void overlord_run04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run04 ();
	QCPP_DONEG();
}
void overlord_run05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run05 ();
	QCPP_DONEG();
}
void overlord_run06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run06 ();
	QCPP_DONEG();
}
void overlord_run07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run07 ();
	QCPP_DONEG();
}
void overlord_run08 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run08 ();
	QCPP_DONEG();
}
void overlord_run09 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run09 ();
	QCPP_DONEG();
}
void overlord_run10 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run10 ();
	QCPP_DONEG();
}
void overlord_run11 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run11 ();
	QCPP_DONEG();
}
void overlord_run12 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run12 ();
	QCPP_DONEG();
}
void overlord_run13 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run13 ();
	QCPP_DONEG();
}
void overlord_run14 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run14 ();
	QCPP_DONEG();
}
void overlord_run15 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_run15 ();
	QCPP_DONEG();
}
void overlord_at_a01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a01 ();
	QCPP_DONEG();
}
void overlord_at_a02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a02 ();
	QCPP_DONEG();
}
void overlord_at_a03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a03 ();
	QCPP_DONEG();
}
void overlord_at_a04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a04 ();
	QCPP_DONEG();
}
void overlord_at_a05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a05 ();
	QCPP_DONEG();
}
void overlord_at_a06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a06 ();
	QCPP_DONEG();
}
void overlord_at_a07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a07 ();
	QCPP_DONEG();
}
void overlord_at_a08 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a08 ();
	QCPP_DONEG();
}
void overlord_at_a09 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a09 ();
	QCPP_DONEG();
}
void overlord_at_a10 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_a10 ();
	QCPP_DONEG();
}
void overlord_at_b01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b01 ();
	QCPP_DONEG();
}
void overlord_at_b02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b02 ();
	QCPP_DONEG();
}
void overlord_at_b03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b03 ();
	QCPP_DONEG();
}
void overlord_at_b04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b04 ();
	QCPP_DONEG();
}
void overlord_at_b05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b05 ();
	QCPP_DONEG();
}
void overlord_at_b06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b06 ();
	QCPP_DONEG();
}
void overlord_at_b07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b07 ();
	QCPP_DONEG();
}
void overlord_at_b08 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b08 ();
	QCPP_DONEG();
}
void overlord_at_b09 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b09 ();
	QCPP_DONEG();
}
void overlord_at_b10 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b10 ();
	QCPP_DONEG();
}
void overlord_at_b11 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b11 ();
	QCPP_DONEG();
}
void overlord_at_b12 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b12 ();
	QCPP_DONEG();
}
void overlord_at_b13 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b13 ();
	QCPP_DONEG();
}
void overlord_at_b14 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_b14 ();
	QCPP_DONEG();
}
void overlord_at_c01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c01 ();
	QCPP_DONEG();
}
void overlord_at_c02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c02 ();
	QCPP_DONEG();
}
void overlord_at_c03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c03 ();
	QCPP_DONEG();
}
void overlord_at_c04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c04 ();
	QCPP_DONEG();
}
void overlord_at_c05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c05 ();
	QCPP_DONEG();
}
void overlord_at_c06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c06 ();
	QCPP_DONEG();
}
void overlord_at_c07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c07 ();
	QCPP_DONEG();
}
void overlord_at_c08 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c08 ();
	QCPP_DONEG();
}
void overlord_at_c09 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c09 ();
	QCPP_DONEG();
}
void overlord_at_c10 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c10 ();
	QCPP_DONEG();
}
void overlord_at_c11 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c11 ();
	QCPP_DONEG();
}
void overlord_at_c12 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c12 ();
	QCPP_DONEG();
}
void overlord_at_c13 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c13 ();
	QCPP_DONEG();
}
void overlord_at_c14 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_at_c14 ();
	QCPP_DONEG();
}
void overlord_smash ()
{
	float *const qg = qcvm->globals;
	qc::overlord_smash ();
	QCPP_DONEG();
}
void overlord_melee ()
{
	float *const qg = qcvm->globals;
	qc::overlord_melee ();
	QCPP_DONEG();
}
void overlord_msl_a01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a01 ();
	QCPP_DONEG();
}
void overlord_msl_a02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a02 ();
	QCPP_DONEG();
}
void overlord_msl_a03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a03 ();
	QCPP_DONEG();
}
void overlord_msl_a04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a04 ();
	QCPP_DONEG();
}
void overlord_msl_a05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a05 ();
	QCPP_DONEG();
}
void overlord_msl_a06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a06 ();
	QCPP_DONEG();
}
void overlord_msl_a07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a07 ();
	QCPP_DONEG();
}
void overlord_msl_a08 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a08 ();
	QCPP_DONEG();
}
void overlord_msl_a09 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a09 ();
	QCPP_DONEG();
}
void overlord_msl_a10 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a10 ();
	QCPP_DONEG();
}
void overlord_msl_a11 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a11 ();
	QCPP_DONEG();
}
void overlord_msl_a12 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_msl_a12 ();
	QCPP_DONEG();
}
void overlord_missile ()
{
	float *const qg = qcvm->globals;
	qc::overlord_missile ();
	QCPP_DONEG();
}
void overlord_pn_a01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_a01 ();
	QCPP_DONEG();
}
void overlord_pn_a02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_a02 ();
	QCPP_DONEG();
}
void overlord_pn_a03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_a03 ();
	QCPP_DONEG();
}
void overlord_pn_a04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_a04 ();
	QCPP_DONEG();
}
void overlord_pn_a05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_a05 ();
	QCPP_DONEG();
}
void overlord_pn_a06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_a06 ();
	QCPP_DONEG();
}
void overlord_pn_a07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_a07 ();
	QCPP_DONEG();
}
void overlord_pn_b01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_b01 ();
	QCPP_DONEG();
}
void overlord_pn_b02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_b02 ();
	QCPP_DONEG();
}
void overlord_pn_b03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_b03 ();
	QCPP_DONEG();
}
void overlord_pn_b04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_b04 ();
	QCPP_DONEG();
}
void overlord_pn_b05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_b05 ();
	QCPP_DONEG();
}
void overlord_pn_b06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_b06 ();
	QCPP_DONEG();
}
void overlord_pn_b07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pn_b07 ();
	QCPP_DONEG();
}
void overlord_pain ()
{
	float *const qg = qcvm->globals;
	qc::overlord_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ol_toss ()
{
	float *const qg = qcvm->globals;
	qc::ol_toss (I(OFS_PARM0));
	QCPP_DONEG();
}
void overlord_die01 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die01 ();
	QCPP_DONEG();
}
void overlord_die02 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die02 ();
	QCPP_DONEG();
}
void overlord_die03 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die03 ();
	QCPP_DONEG();
}
void overlord_die04 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die04 ();
	QCPP_DONEG();
}
void overlord_die05 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die05 ();
	QCPP_DONEG();
}
void overlord_die06 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die06 ();
	QCPP_DONEG();
}
void overlord_die07 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die07 ();
	QCPP_DONEG();
}
void overlord_die08 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die08 ();
	QCPP_DONEG();
}
void overlord_die09 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die09 ();
	QCPP_DONEG();
}
void overlord_die10 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die10 ();
	QCPP_DONEG();
}
void overlord_die11 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die11 ();
	QCPP_DONEG();
}
void overlord_die12 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die12 ();
	QCPP_DONEG();
}
void overlord_die13 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die13 ();
	QCPP_DONEG();
}
void overlord_die14 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die14 ();
	QCPP_DONEG();
}
void overlord_die15 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die15 ();
	QCPP_DONEG();
}
void overlord_die16 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die16 ();
	QCPP_DONEG();
}
void overlord_die17 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die17 ();
	QCPP_DONEG();
}
void overlord_die18 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die18 ();
	QCPP_DONEG();
}
void overlord_die19 ()
{
	float *const qg = qcvm->globals;
	qc::overlord_die19 ();
	QCPP_DONEG();
}
void monster_super_wrath ()
{
	float *const qg = qcvm->globals;
	qc::monster_super_wrath ();
	QCPP_DONEG();
}
void info_overlord_destination ()
{
	float *const qg = qcvm->globals;
	qc::info_overlord_destination ();
	QCPP_DONEG();
}
} // namespace qct
