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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_s_wrath.qc:43
float isSpawnPointEmpty (int thePoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::isSpawnPointEmpty, 3);
	int neighbors, start;
	// neighbors = findradius (thePoint.origin, 64);
	neighbors = QBUILTINI(qb::findradius, E(thePoint)->origin, 64.0f);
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
	frame.loop (1);
	if (neighbors)
	{
		// if(neighbors != thePoint)
		if (neighbors != thePoint)
		{
			// if(neighbors.flags & FL_MONSTER)
			if ((float)((int)E(neighbors)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// return 0;
				return 0.0f;
			}
			// else if(neighbors.classname == "player")
			if (QCPP_SEQ(E(neighbors)->classname, QSTR(53483, "player")))
			{
				// return 0;
				return 0.0f;
			}
			// else if(neighbors.think)
			if (E(neighbors)->think)
			{
				// return 0;
				return 0.0f;
			}
			// neighbors = neighbors.chain;
		}
		neighbors = E(neighbors)->chain.ofs ();
		// if(neighbors == start)
		if (!(neighbors == start)) goto s389665;
		// return 1;
		return 1.0f;
	}
	// return 1;
	return 1.0f;
}

// rogue_s_wrath.qc:78
int overlord_find_dest3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_find_dest3, 7);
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
	thePlayer = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// curDest=world;
	curDest = G->world.ofs ();
	// makevectors(thePlayer.angles);
	QBUILTIN(qb::makevectors, E(thePlayer)->angles);
	// curDest = find(curDest, classname, "info_overlord_destination");
	for (;;)
	{
		frame.loop (4);
		curDest = QBUILTINI(qb::find, curDest, fld::classname, QSTR(62652, "info_overlord_destination"));
		// if(curDest == world)
		if (curDest == G->world.ofs ())
		{
			// if(bestDest != world)
			if (bestDest != G->world.ofs ())
			{
				// return bestDest;
				return bestDest;
			}
			// return furthestDest;
			return furthestDest;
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
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_find_dest, 4);
	float loopCount;
	int curDest, lastDest;
	bool t0;
	// curDest = find(world, classname, "info_overlord_destination");
	curDest = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62652, "info_overlord_destination"));
	// if(curDest != world)
	if (curDest != G->world.ofs ())
	{
		// lastDest = curDest;
		lastDest = curDest;
		// loopCount = random()*5;
		loopCount = qbi::random() * 5.0f;
		// while (loopCount > 1)
		for (;;)
		{
			frame.loop (2);
			if (!(loopCount > 1.0f)) goto s389766;
			// curDest = nextent (curDest);
			curDest = QBUILTINI(qb::nextent, curDest);
			// curDest = find(curDest, classname, "info_overlord_destination");
			curDest = QBUILTINI(qb::find, curDest, fld::classname, QSTR(62652, "info_overlord_destination"));
			// if(curDest != world)
			if (!(curDest != G->world.ofs ())) break;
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
			curDest = G->world.ofs ();
		}
		// else
		// return lastDest;
		return lastDest;
		// return curDest;
s389766:
		return curDest;
	}
	// return curDest;
	return curDest;
}

// rogue_s_wrath.qc:171
void overlord_teleport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_teleport, 3);
	const Ent self = game::self ();
	float chance, t0;
	int theDest;
	glm::vec3 org;
	// if(!(self.spawnflags & 2))
	if (!QI((float)((int)self->spawnflags & (int)2.0f)))
	{
		// return;
		return;
	}
	// chance = random();
	chance = qbi::random();
	// if(chance > 0.75)
	if (chance > 0.75f)
	{
		// return;
		return;
	}
	// theDest = overlord_find_dest3();
	theDest = qc::overlord_find_dest3();
	// if(theDest == world)
	if (theDest == G->world.ofs ())
	{
		// return;
		return;
	}
	// spawn_tfog (self.origin);
	qc::spawn_tfog(self->origin);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// org = theDest.origin + 32 * v_forward;
	org = E(theDest)->origin + (32.0f * G->v_forward);
	// spawn_tfog (org);
	qc::spawn_tfog(org);
	// spawn_tdeath(theDest.origin, self);
	qc::spawn_tdeath(E(theDest)->origin, G->self.ofs ());
	// setorigin(self, theDest.origin);
	QBUILTIN(qb::setorigin, G->self, E(theDest)->origin);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// };
}

// rogue_s_wrath.qc:203
void overlord_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_stand1, 2);
	// void()  overlord_stand1 =[    $s_wtwk01,    overlord_stand1 ] { ai_stand();};
	QCPP_STATE(1.0f, G->overlord_stand1);
	QCPP_CALL(389805, 0, qct::ai_stand);
}

// rogue_s_wrath.qc:205
void overlord_walk01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk01, 3);
	// void()    overlord_walk01 =[    $s_wtwk01,    overlord_walk02 ] { ai_walk(8); };
	QCPP_STATE(1.0f, G->overlord_walk02);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389809, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:206
void overlord_walk02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk02, 3);
	// void()    overlord_walk02 =[    $s_wtwk02,    overlord_walk03 ] { ai_walk(8); };
	QCPP_STATE(2.0f, G->overlord_walk03);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389813, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:207
void overlord_walk03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk03, 3);
	// void()    overlord_walk03 =[    $s_wtwk03,    overlord_walk04 ] { ai_walk(8); };
	QCPP_STATE(3.0f, G->overlord_walk04);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389817, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:208
void overlord_walk04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk04, 3);
	// void()    overlord_walk04 =[    $s_wtwk04,    overlord_walk05 ] { ai_walk(8); };
	QCPP_STATE(4.0f, G->overlord_walk05);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389821, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:209
void overlord_walk05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk05, 3);
	// void()    overlord_walk05 =[    $s_wtwk05,    overlord_walk06 ] { ai_walk(8); };
	QCPP_STATE(5.0f, G->overlord_walk06);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389825, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:210
void overlord_walk06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk06, 3);
	// void()    overlord_walk06 =[    $s_wtwk06,    overlord_walk07 ] { ai_walk(8); };
	QCPP_STATE(6.0f, G->overlord_walk07);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389829, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:211
void overlord_walk07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk07, 3);
	// void()    overlord_walk07 =[    $s_wtwk07,    overlord_walk08 ] { ai_walk(8); };
	QCPP_STATE(7.0f, G->overlord_walk08);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389833, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:212
void overlord_walk08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk08, 3);
	// void()    overlord_walk08 =[    $s_wtwk08,    overlord_walk09 ] { ai_walk(8); };
	QCPP_STATE(8.0f, G->overlord_walk09);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389837, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:213
void overlord_walk09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk09, 3);
	// void()    overlord_walk09 =[    $s_wtwk09,    overlord_walk10 ] { ai_walk(8); };
	QCPP_STATE(9.0f, G->overlord_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389841, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:214
void overlord_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk10, 3);
	// void()    overlord_walk10 =[    $s_wtwk10,    overlord_walk11 ] { ai_walk(8); };
	QCPP_STATE(10.0f, G->overlord_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389845, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:215
void overlord_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk11, 3);
	// void()    overlord_walk11 =[    $s_wtwk11,    overlord_walk12 ] { ai_walk(8); };
	QCPP_STATE(11.0f, G->overlord_walk12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389849, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:216
void overlord_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk12, 3);
	// void()    overlord_walk12 =[    $s_wtwk12,    overlord_walk13 ] { ai_walk(8); };
	QCPP_STATE(12.0f, G->overlord_walk13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389853, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:217
void overlord_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk13, 3);
	// void()    overlord_walk13 =[    $s_wtwk13,    overlord_walk14 ] { ai_walk(8); };
	QCPP_STATE(13.0f, G->overlord_walk14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389857, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:218
void overlord_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk14, 3);
	// void()    overlord_walk14 =[    $s_wtwk14,    overlord_walk15 ] { ai_walk(8); };
	QCPP_STATE(14.0f, G->overlord_walk15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389861, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:219
void overlord_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_walk15, 3);
	// void()    overlord_walk15 =[    $s_wtwk15,    overlord_walk01 ] { ai_walk(8); };
	QCPP_STATE(15.0f, G->overlord_walk01);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(389865, 1, qct::ai_walk);
}

// rogue_s_wrath.qc:221
void overlord_run01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run01, 3);
	// void()    overlord_run01 =[ $s_wtwk01,    overlord_run02 ] { ai_run(12); };
	QCPP_STATE(1.0f, G->overlord_run02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389869, 1, qct::ai_run);
}

// rogue_s_wrath.qc:222
void overlord_run02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run02, 3);
	// void()    overlord_run02 =[ $s_wtwk02,    overlord_run03 ] { ai_run(12); };
	QCPP_STATE(2.0f, G->overlord_run03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389873, 1, qct::ai_run);
}

// rogue_s_wrath.qc:223
void overlord_run03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run03, 3);
	// void()    overlord_run03 =[ $s_wtwk03,    overlord_run04 ] { ai_run(12); };
	QCPP_STATE(3.0f, G->overlord_run04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389877, 1, qct::ai_run);
}

// rogue_s_wrath.qc:224
void overlord_run04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run04, 3);
	// void()    overlord_run04 =[ $s_wtwk04,    overlord_run05 ] { ai_run(12); };
	QCPP_STATE(4.0f, G->overlord_run05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389881, 1, qct::ai_run);
}

// rogue_s_wrath.qc:225
void overlord_run05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run05, 3);
	// void()    overlord_run05 =[ $s_wtwk05,    overlord_run06 ] { ai_run(12); };
	QCPP_STATE(5.0f, G->overlord_run06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389885, 1, qct::ai_run);
}

// rogue_s_wrath.qc:226
void overlord_run06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run06, 3);
	// void()    overlord_run06 =[ $s_wtwk06,    overlord_run07 ] { ai_run(12); };
	QCPP_STATE(6.0f, G->overlord_run07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389889, 1, qct::ai_run);
}

// rogue_s_wrath.qc:227
void overlord_run07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run07, 3);
	// void()    overlord_run07 =[ $s_wtwk07,    overlord_run08 ] { ai_run(12); };
	QCPP_STATE(7.0f, G->overlord_run08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389893, 1, qct::ai_run);
}

// rogue_s_wrath.qc:228
void overlord_run08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run08, 3);
	// void()    overlord_run08 =[ $s_wtwk08,    overlord_run09 ] { ai_run(12); };
	QCPP_STATE(8.0f, G->overlord_run09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389897, 1, qct::ai_run);
}

// rogue_s_wrath.qc:229
void overlord_run09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run09, 3);
	// void()    overlord_run09 =[ $s_wtwk09,    overlord_run10 ] { ai_run(12); };
	QCPP_STATE(9.0f, G->overlord_run10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389901, 1, qct::ai_run);
}

// rogue_s_wrath.qc:230
void overlord_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run10, 3);
	// void()    overlord_run10 =[ $s_wtwk10,    overlord_run11 ] { ai_run(12); };
	QCPP_STATE(10.0f, G->overlord_run11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389905, 1, qct::ai_run);
}

// rogue_s_wrath.qc:231
void overlord_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run11, 3);
	// void()    overlord_run11 =[ $s_wtwk11,    overlord_run12 ] { ai_run(12); };
	QCPP_STATE(11.0f, G->overlord_run12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389909, 1, qct::ai_run);
}

// rogue_s_wrath.qc:232
void overlord_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run12, 3);
	// void()    overlord_run12 =[ $s_wtwk12,    overlord_run13 ] { ai_run(12); };
	QCPP_STATE(12.0f, G->overlord_run13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389913, 1, qct::ai_run);
}

// rogue_s_wrath.qc:233
void overlord_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run13, 3);
	// void()    overlord_run13 =[ $s_wtwk13,    overlord_run14 ] { ai_run(12); };
	QCPP_STATE(13.0f, G->overlord_run14);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389917, 1, qct::ai_run);
}

// rogue_s_wrath.qc:234
void overlord_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run14, 3);
	// void()    overlord_run14 =[ $s_wtwk14,    overlord_run15 ] { ai_run(12); };
	QCPP_STATE(14.0f, G->overlord_run15);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389921, 1, qct::ai_run);
}

// rogue_s_wrath.qc:235
void overlord_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_run15, 3);
	// void()    overlord_run15 =[ $s_wtwk15,    overlord_run01 ] { ai_run(12); };
	QCPP_STATE(15.0f, G->overlord_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389925, 1, qct::ai_run);
}

// rogue_s_wrath.qc:242
void overlord_at_a01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a01, 3);
	// void()    overlord_at_a01 =[    $s_wtaa01, overlord_at_a02 ] { ai_charge(12);};
	QCPP_STATE(16.0f, G->overlord_at_a02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389929, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:243
void overlord_at_a02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a02, 3);
	// void()    overlord_at_a02 =[    $s_wtaa02, overlord_at_a03 ] { ai_charge(12);};
	QCPP_STATE(17.0f, G->overlord_at_a03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389933, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:244
void overlord_at_a03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a03, 3);
	// void()    overlord_at_a03 =[    $s_wtaa03, overlord_at_a04 ] { ai_charge(12);};
	QCPP_STATE(18.0f, G->overlord_at_a04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389937, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:245
void overlord_at_a04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a04, 3);
	// void()    overlord_at_a04 =[    $s_wtaa04, overlord_at_a05 ] { ai_charge(12);};
	QCPP_STATE(19.0f, G->overlord_at_a05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389941, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:246
void overlord_at_a05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a05, 3);
	// void()    overlord_at_a05 =[    $s_wtaa05, overlord_at_a06 ] { ai_charge(12);};
	QCPP_STATE(20.0f, G->overlord_at_a06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389945, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:247
void overlord_at_a06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a06, 3);
	// void()    overlord_at_a06 =[    $s_wtaa06, overlord_at_a07 ] { ai_charge(12);};
	QCPP_STATE(21.0f, G->overlord_at_a07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389949, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:248
void overlord_at_a07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a07, 2);
	// void()  overlord_at_a07 =[  $s_wtaa07, overlord_at_a08 ] {overlord_smash();};
	QCPP_STATE(22.0f, G->overlord_at_a08);
	QCPP_CALL(389952, 0, qct::overlord_smash);
}

// rogue_s_wrath.qc:249
void overlord_at_a08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a08, 3);
	// void()    overlord_at_a08 =[    $s_wtaa08, overlord_at_a09 ] { ai_charge(12);};
	QCPP_STATE(23.0f, G->overlord_at_a09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389956, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:250
void overlord_at_a09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a09, 3);
	// void()    overlord_at_a09 =[    $s_wtaa09, overlord_at_a10 ] { ai_charge(12);};
	QCPP_STATE(24.0f, G->overlord_at_a10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389960, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:251
void overlord_at_a10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_a10, 3);
	// void()    overlord_at_a10 =[    $s_wtaa10, overlord_run01 ] { ai_charge(12);};
	QCPP_STATE(25.0f, G->overlord_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389964, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:253
void overlord_at_b01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b01, 3);
	// void()    overlord_at_b01 =[    $s_wtab01,    overlord_at_b02 ] { ai_charge(12);};
	QCPP_STATE(26.0f, G->overlord_at_b02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389968, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:254
void overlord_at_b02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b02, 3);
	// void()    overlord_at_b02 =[    $s_wtab02,    overlord_at_b03 ] { ai_charge(12);};
	QCPP_STATE(27.0f, G->overlord_at_b03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389972, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:255
void overlord_at_b03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b03, 3);
	// void()    overlord_at_b03 =[    $s_wtab03,    overlord_at_b04 ] { ai_charge(12);};
	QCPP_STATE(28.0f, G->overlord_at_b04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389976, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:256
void overlord_at_b04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b04, 3);
	// void()    overlord_at_b04 =[    $s_wtab04,    overlord_at_b05 ] { ai_charge(12);};
	QCPP_STATE(29.0f, G->overlord_at_b05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389980, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:257
void overlord_at_b05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b05, 3);
	// void()    overlord_at_b05 =[    $s_wtab05,    overlord_at_b06 ] { ai_charge(12);};
	QCPP_STATE(30.0f, G->overlord_at_b06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389984, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:258
void overlord_at_b06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b06, 3);
	// void()  overlord_at_b06 =[  $s_wtab06,  overlord_at_b07 ] { ai_charge(12);};
	QCPP_STATE(31.0f, G->overlord_at_b07);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389988, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:259
void overlord_at_b07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b07, 3);
	// void()    overlord_at_b07 =[    $s_wtab07,    overlord_at_b08 ] { ai_charge(12);};
	QCPP_STATE(32.0f, G->overlord_at_b08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389992, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:260
void overlord_at_b08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b08, 2);
	// void()  overlord_at_b08 =[  $s_wtab08,  overlord_at_b09 ] {overlord_smash();};
	QCPP_STATE(33.0f, G->overlord_at_b09);
	QCPP_CALL(389995, 0, qct::overlord_smash);
}

// rogue_s_wrath.qc:261
void overlord_at_b09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b09, 3);
	// void()    overlord_at_b09 =[    $s_wtab09,    overlord_at_b10 ] { ai_charge(12);};
	QCPP_STATE(34.0f, G->overlord_at_b10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(389999, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:262
void overlord_at_b10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b10, 3);
	// void()    overlord_at_b10 =[    $s_wtab10,    overlord_at_b11 ] { ai_charge(12);};
	QCPP_STATE(35.0f, G->overlord_at_b11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390003, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:263
void overlord_at_b11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b11, 3);
	// void()    overlord_at_b11 =[    $s_wtab11,    overlord_at_b12 ] { ai_charge(12);};
	QCPP_STATE(36.0f, G->overlord_at_b12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390007, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:264
void overlord_at_b12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b12, 3);
	// void()    overlord_at_b12 =[    $s_wtab12,    overlord_at_b13 ] { ai_charge(12);};
	QCPP_STATE(37.0f, G->overlord_at_b13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390011, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:265
void overlord_at_b13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b13, 3);
	// void()    overlord_at_b13 =[    $s_wtab13,    overlord_at_b14 ] { ai_charge(12);};
	QCPP_STATE(38.0f, G->overlord_at_b14);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390015, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:266
void overlord_at_b14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_b14, 3);
	// void()    overlord_at_b14 =[    $s_wtab14,    overlord_run01 ] { ai_charge(12);};
	QCPP_STATE(39.0f, G->overlord_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390019, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:268
void overlord_at_c01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c01, 3);
	// void()    overlord_at_c01 =[    $s_wtac01,    overlord_at_c02 ] { ai_charge(12);};
	QCPP_STATE(40.0f, G->overlord_at_c02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390023, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:269
void overlord_at_c02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c02, 3);
	// void()    overlord_at_c02 =[    $s_wtac02,    overlord_at_c03 ] { ai_charge(12);};
	QCPP_STATE(41.0f, G->overlord_at_c03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390027, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:270
void overlord_at_c03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c03, 3);
	// void()    overlord_at_c03 =[    $s_wtac03,    overlord_at_c04 ] { ai_charge(12);};
	QCPP_STATE(42.0f, G->overlord_at_c04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390031, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:271
void overlord_at_c04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c04, 3);
	// void()    overlord_at_c04 =[    $s_wtac04,    overlord_at_c05 ] { ai_charge(12);};
	QCPP_STATE(43.0f, G->overlord_at_c05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390035, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:272
void overlord_at_c05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c05, 3);
	// void()    overlord_at_c05 =[    $s_wtac05,    overlord_at_c06 ] { ai_charge(12);};
	QCPP_STATE(44.0f, G->overlord_at_c06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390039, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:273
void overlord_at_c06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c06, 2);
	// void()  overlord_at_c06 =[  $s_wtac06,  overlord_at_c07 ] {overlord_smash();};
	QCPP_STATE(45.0f, G->overlord_at_c07);
	QCPP_CALL(390042, 0, qct::overlord_smash);
}

// rogue_s_wrath.qc:274
void overlord_at_c07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c07, 3);
	// void()    overlord_at_c07 =[    $s_wtac07,    overlord_at_c08 ] { ai_charge(12);};
	QCPP_STATE(46.0f, G->overlord_at_c08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390046, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:275
void overlord_at_c08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c08, 3);
	// void()    overlord_at_c08 =[    $s_wtac08,    overlord_at_c09 ] { ai_charge(12);};
	QCPP_STATE(47.0f, G->overlord_at_c09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390050, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:276
void overlord_at_c09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c09, 3);
	// void()    overlord_at_c09 =[    $s_wtac09,    overlord_at_c10 ] { ai_charge(12);};
	QCPP_STATE(48.0f, G->overlord_at_c10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390054, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:277
void overlord_at_c10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c10, 3);
	// void()    overlord_at_c10 =[    $s_wtac10,    overlord_at_c11 ] { ai_charge(12);};
	QCPP_STATE(49.0f, G->overlord_at_c11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390058, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:278
void overlord_at_c11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c11, 2);
	// void()  overlord_at_c11 =[  $s_wtac11,  overlord_at_c12 ] {overlord_smash();};
	QCPP_STATE(50.0f, G->overlord_at_c12);
	QCPP_CALL(390061, 0, qct::overlord_smash);
}

// rogue_s_wrath.qc:279
void overlord_at_c12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c12, 3);
	// void()    overlord_at_c12 =[    $s_wtac12,    overlord_at_c13 ] { ai_charge(12);};
	QCPP_STATE(51.0f, G->overlord_at_c13);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390065, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:280
void overlord_at_c13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c13, 3);
	// void()    overlord_at_c13 =[    $s_wtac13,    overlord_at_c14 ] { ai_charge(12);};
	QCPP_STATE(52.0f, G->overlord_at_c14);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390069, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:281
void overlord_at_c14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_at_c14, 3);
	// void()    overlord_at_c14 =[    $s_wtac14,    overlord_run01 ] { ai_charge(12);};
	QCPP_STATE(53.0f, G->overlord_run01);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390073, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:284
void overlord_smash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_smash, 2);
	float smashDmg;
	int t0;
	glm::vec3 delta, v0;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI(qc::CanDamage(QI(E(G->self)->enemy.bits ()), G->self.ofs ()));
	if (!t0)
	{
		// return;
		return;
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
		return;
	}
	// smashDmg = 20 + random () * 10;
	t0 = QI(qbi::random() * 10.0f);
	smashDmg = 20.0f + QF(t0);
	// sound(self, CHAN_WEAPON, "s_wrath/smash.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(62653, "s_wrath/smash.wav"), 1.0f, G->TRUE_);
	// T_Damage(self.enemy, self, self, smashDmg);
	qc::T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), smashDmg);
	// delta = normalize(self.enemy.origin - self.origin + self.enemy.view_ofs);
	v0 = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	delta = qbi::normalize(v0 + E(E(G->self)->enemy)->view_ofs);
	// SpawnBlood (self.enemy.origin - delta * 30, delta * -100, smashDmg);
	v0 = E(E(G->self)->enemy)->origin - (delta * 30.0f);
	qc::SpawnBlood(v0, delta * -100.0f, smashDmg);
	// };
}

// rogue_s_wrath.qc:309
void overlord_melee ()
{
	const FnFrame frame (fnum::overlord_melee, 1);
	float r;
	// r = random();
	r = qbi::random();
	// if(r < 0.33)
	if (r < 0.330000013f)
	{
		// overlord_at_a01();
		qc::overlord_at_a01();
		// };
		return;
	}
	// else if(r < 0.66)
	if (r < 0.660000026f)
	{
		// overlord_at_b01();
		qc::overlord_at_b01();
		// };
		return;
	}
	// overlord_at_c01();
	qc::overlord_at_c01();
	// };
}

// rogue_s_wrath.qc:333
void overlord_msl_a01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a01, 3);
	// void() overlord_msl_a01 =[ $s_wtba01, overlord_msl_a02 ] { ai_charge(12);};
	QCPP_STATE(54.0f, G->overlord_msl_a02);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390144, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:334
void overlord_msl_a02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a02, 3);
	// void() overlord_msl_a02 =[ $s_wtba02, overlord_msl_a03 ] { ai_charge(12);};
	QCPP_STATE(55.0f, G->overlord_msl_a03);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390148, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:335
void overlord_msl_a03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a03, 3);
	// void() overlord_msl_a03 =[ $s_wtba03, overlord_msl_a04 ] { ai_charge(12);};
	QCPP_STATE(56.0f, G->overlord_msl_a04);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390152, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:336
void overlord_msl_a04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a04, 3);
	// void() overlord_msl_a04 =[ $s_wtba04, overlord_msl_a05 ] { ai_charge(12);};
	QCPP_STATE(57.0f, G->overlord_msl_a05);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390156, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:337
void overlord_msl_a05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a05, 3);
	// void() overlord_msl_a05 =[ $s_wtba05, overlord_msl_a06 ] { ai_charge(12);};
	QCPP_STATE(58.0f, G->overlord_msl_a06);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390160, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:338
void overlord_msl_a06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a06, 3);
	// void() overlord_msl_a06 =[ $s_wtba06, overlord_msl_a07 ] {WrathMissile(4);};
	QCPP_STATE(59.0f, G->overlord_msl_a07);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(390164, 1, qct::WrathMissile);
}

// rogue_s_wrath.qc:339
void overlord_msl_a07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a07, 3);
	// void() overlord_msl_a07 =[ $s_wtba07, overlord_msl_a08 ] { ai_charge(12);};
	QCPP_STATE(60.0f, G->overlord_msl_a08);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390168, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:340
void overlord_msl_a08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a08, 3);
	// void() overlord_msl_a08 =[ $s_wtba08, overlord_msl_a09 ] { ai_charge(12);};
	QCPP_STATE(61.0f, G->overlord_msl_a09);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390172, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:341
void overlord_msl_a09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a09, 3);
	// void() overlord_msl_a09 =[ $s_wtba09, overlord_msl_a10 ] { ai_charge(12);};
	QCPP_STATE(62.0f, G->overlord_msl_a10);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390176, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:342
void overlord_msl_a10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a10, 3);
	// void() overlord_msl_a10 =[ $s_wtba10, overlord_msl_a11 ] { ai_charge(12);};
	QCPP_STATE(63.0f, G->overlord_msl_a11);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390180, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:343
void overlord_msl_a11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a11, 3);
	// void() overlord_msl_a11 =[ $s_wtba11, overlord_msl_a12 ] { ai_charge(12);};
	QCPP_STATE(64.0f, G->overlord_msl_a12);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(390184, 1, qct::ai_charge);
}

// rogue_s_wrath.qc:344
void overlord_msl_a12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_msl_a12, 2);
	// void() overlord_msl_a12 =[ $s_wtba12, overlord_run01 ] {overlord_teleport();};
	QCPP_STATE(65.0f, G->overlord_run01);
	QCPP_CALL(390187, 0, qct::overlord_teleport);
}

// rogue_s_wrath.qc:347
void overlord_missile ()
{
	const FnFrame frame (fnum::overlord_missile, 1);
	[[maybe_unused]] float r;
	// r = random();
	r = qbi::random();
	// overlord_msl_a01();
	qc::overlord_msl_a01();
	// };
}

// rogue_s_wrath.qc:357
void overlord_pn_a01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_a01, 2);
	// void()    overlord_pn_a01    =[    $s_wtpa01,    overlord_pn_a02    ] {};
	QCPP_STATE(66.0f, G->overlord_pn_a02);
}

// rogue_s_wrath.qc:358
void overlord_pn_a02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_a02, 2);
	// void()    overlord_pn_a02    =[    $s_wtpa02,    overlord_pn_a03    ] {};
	QCPP_STATE(67.0f, G->overlord_pn_a03);
}

// rogue_s_wrath.qc:359
void overlord_pn_a03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_a03, 2);
	// void()  overlord_pn_a03 =[  $s_wtpa03,  overlord_pn_a04 ] {overlord_teleport();};
	QCPP_STATE(68.0f, G->overlord_pn_a04);
	QCPP_CALL(390198, 0, qct::overlord_teleport);
}

// rogue_s_wrath.qc:360
void overlord_pn_a04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_a04, 2);
	// void()    overlord_pn_a04    =[    $s_wtpa04,    overlord_pn_a05    ] {};
	QCPP_STATE(69.0f, G->overlord_pn_a05);
}

// rogue_s_wrath.qc:361
void overlord_pn_a05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_a05, 2);
	// void()    overlord_pn_a05    =[    $s_wtpa05,    overlord_pn_a06    ] {};
	QCPP_STATE(70.0f, G->overlord_pn_a06);
}

// rogue_s_wrath.qc:362
void overlord_pn_a06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_a06, 2);
	// void()    overlord_pn_a06    =[    $s_wtpa06,    overlord_pn_a07    ] {};
	QCPP_STATE(71.0f, G->overlord_pn_a07);
}

// rogue_s_wrath.qc:363
void overlord_pn_a07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_a07, 2);
	// void()    overlord_pn_a07    =[    $s_wtpa07,    overlord_run01  ] {};
	QCPP_STATE(72.0f, G->overlord_run01);
}

// rogue_s_wrath.qc:365
void overlord_pn_b01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_b01, 2);
	// void()    overlord_pn_b01    =[    $s_wtpb01,    overlord_pn_b02    ] {};
	QCPP_STATE(80.0f, G->overlord_pn_b02);
}

// rogue_s_wrath.qc:366
void overlord_pn_b02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_b02, 2);
	// void()    overlord_pn_b02    =[    $s_wtpb02,    overlord_pn_b03    ] {};
	QCPP_STATE(81.0f, G->overlord_pn_b03);
}

// rogue_s_wrath.qc:367
void overlord_pn_b03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_b03, 2);
	// void()  overlord_pn_b03 =[  $s_wtpb03,  overlord_pn_b04 ] {overlord_teleport();};
	QCPP_STATE(82.0f, G->overlord_pn_b04);
	QCPP_CALL(390213, 0, qct::overlord_teleport);
}

// rogue_s_wrath.qc:368
void overlord_pn_b04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_b04, 2);
	// void()    overlord_pn_b04    =[    $s_wtpb04,    overlord_pn_b05    ] {};
	QCPP_STATE(83.0f, G->overlord_pn_b05);
}

// rogue_s_wrath.qc:369
void overlord_pn_b05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_b05, 2);
	// void()    overlord_pn_b05    =[    $s_wtpb05,    overlord_pn_b06    ] {};
	QCPP_STATE(84.0f, G->overlord_pn_b06);
}

// rogue_s_wrath.qc:370
void overlord_pn_b06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_b06, 2);
	// void()    overlord_pn_b06    =[    $s_wtpb06,    overlord_pn_b07    ] {};
	QCPP_STATE(85.0f, G->overlord_pn_b07);
}

// rogue_s_wrath.qc:371
void overlord_pn_b07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pn_b07, 2);
	// void()    overlord_pn_b07    =[    $s_wtpb07,    overlord_run01  ] {};
	QCPP_STATE(86.0f, G->overlord_run01);
}

// rogue_s_wrath.qc:375
void overlord_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_pain, 3);
	const Ent self = game::self ();
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random();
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
		qc::overlord_pn_a01();
		// else
		// overlord_pn_b01();
	}
	else
	{
		qc::overlord_pn_b01();
		// self.pain_finished = time + 2;
	}
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "wrath/wpain.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62654, "wrath/wpain.wav"), 1.0f, G->TRUE_);
	// };
}

// rogue_s_wrath.qc:396
void ol_toss (int gibName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ol_toss, 2);
	const Ent self = game::self ();
	float t0;
	int myGib;
	glm::vec3 flingVelocity;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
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
	Ent (myGib).set (&qfields::velocity, flingVelocity);
	// };
}

// rogue_s_wrath.qc:410
void overlord_die01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die01, 5);
	const Ent self = game::self ();
	// void()    overlord_die01 =[ $s_wtdt01, overlord_die02 ] {self.nextthink = time +0.05;};
	QCPP_STATE(91.0f, G->overlord_die02);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:411
void overlord_die02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die02, 9);
	const Ent self = game::self ();
	// void()    overlord_die02 =[ $s_wtdt02, overlord_die03 ]
	QCPP_STATE(92.0f, G->overlord_die03);
	// { self.flags = self.flags | FL_FLY; self.nextthink = time +0.05;};
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:413
void overlord_die03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die03, 5);
	const Ent self = game::self ();
	// void()    overlord_die03 =[ $s_wtdt03, overlord_die04 ] {self.nextthink = time +0.05;};
	QCPP_STATE(93.0f, G->overlord_die04);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:414
void overlord_die04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die04, 5);
	const Ent self = game::self ();
	// void()    overlord_die04 =[ $s_wtdt04, overlord_die05 ] {self.nextthink = time +0.05;};
	QCPP_STATE(94.0f, G->overlord_die05);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:415
void overlord_die05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die05, 5);
	const Ent self = game::self ();
	// void()    overlord_die05 =[ $s_wtdt05, overlord_die06 ] {self.nextthink = time +0.05;};
	QCPP_STATE(95.0f, G->overlord_die06);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:416
void overlord_die06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die06, 5);
	const Ent self = game::self ();
	// void()    overlord_die06 =[ $s_wtdt06, overlord_die07 ] {self.nextthink = time +0.05;};
	QCPP_STATE(96.0f, G->overlord_die07);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:417
void overlord_die07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die07, 5);
	const Ent self = game::self ();
	// void()    overlord_die07 =[ $s_wtdt07, overlord_die08 ] {self.nextthink = time +0.05;};
	QCPP_STATE(97.0f, G->overlord_die08);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:418
void overlord_die08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die08, 5);
	const Ent self = game::self ();
	// void()    overlord_die08 =[ $s_wtdt08, overlord_die09 ] {self.nextthink = time +0.05;};
	QCPP_STATE(98.0f, G->overlord_die09);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:419
void overlord_die09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die09, 5);
	const Ent self = game::self ();
	// void()    overlord_die09 =[ $s_wtdt09, overlord_die10 ] {self.nextthink = time +0.05;};
	QCPP_STATE(99.0f, G->overlord_die10);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:420
void overlord_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die10, 5);
	const Ent self = game::self ();
	// void()    overlord_die10 =[ $s_wtdt09, overlord_die11 ] {self.nextthink = time +0.05;};
	QCPP_STATE(99.0f, G->overlord_die11);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:421
void overlord_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die11, 5);
	const Ent self = game::self ();
	// void()    overlord_die11 =[ $s_wtdt10, overlord_die12 ] {self.nextthink = time +0.05;};
	QCPP_STATE(100.0f, G->overlord_die12);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:422
void overlord_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die12, 5);
	const Ent self = game::self ();
	// void()    overlord_die12 =[ $s_wtdt11, overlord_die13 ] {self.nextthink = time +0.05;};
	QCPP_STATE(101.0f, G->overlord_die13);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:423
void overlord_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die13, 5);
	const Ent self = game::self ();
	// void()    overlord_die13 =[ $s_wtdt12, overlord_die14 ] {self.nextthink = time +0.05;};
	QCPP_STATE(102.0f, G->overlord_die14);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:424
void overlord_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die14, 5);
	const Ent self = game::self ();
	// void()    overlord_die14 =[ $s_wtdt13, overlord_die15 ] {self.nextthink = time +0.05;};
	QCPP_STATE(103.0f, G->overlord_die15);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:425
void overlord_die15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die15, 5);
	const Ent self = game::self ();
	// void()    overlord_die15 =[ $s_wtdt14, overlord_die16 ] {self.nextthink = time +0.05;};
	QCPP_STATE(104.0f, G->overlord_die16);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:426
void overlord_die16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die16, 5);
	const Ent self = game::self ();
	// void()    overlord_die16 =[ $s_wtdt15, overlord_die17 ] {self.nextthink = time +0.05;};
	QCPP_STATE(105.0f, G->overlord_die17);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// rogue_s_wrath.qc:427
void overlord_die17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die17, 6);
	const Ent self = game::self ();
	// void()    overlord_die17 =[ $s_wtdt16, overlord_die18 ]
	QCPP_STATE(106.0f, G->overlord_die18);
	// self.model = "";
	self.set (&qfields::model, game::Str (QSTR(53425, "")));
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, self->origin);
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
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_s_wrath.qc:444
void overlord_die18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die18, 5);
	const Ent self = game::self ();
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
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, self->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte(G->cVR_OffHand, 4.0f);
	// while(counter>0)
	for (;;)
	{
		frame.loop (2);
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
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_s_wrath.qc:465
void overlord_die19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::overlord_die19, 5);
	const Ent self = game::self ();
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
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, self->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte(G->cVR_OffHand, 4.0f);
	// while(counter>0)
	for (;;)
	{
		frame.loop (2);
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
}

/*QUAKED monster_super_wrath (1 0 0) (-16 -16 -24) (16 16 32) Ambush BossMode
The super wrath (Overlord).

BossMode enables the superwrath's powershield and the random teleporting.
*/
// rogue_s_wrath.qc:494
void monster_super_wrath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_super_wrath, 5);
	const Ent self = game::self ();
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
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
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
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/s_wrath.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56455, "progs/s_wrath.mdl"));
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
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
	qc::flymonster_start();
	// };
}

/*QUAKED info_overlord_destination (.5 .5 .5) (-8 -8 -8) (8 8 32)
This is the destination marker for the overlord.

It does not require any other fields filled in.
*/
// rogue_s_wrath.qc:550
void info_overlord_destination ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_overlord_destination, 12);
	const Ent self = game::self ();
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model = "";
	self.set (&qfields::model, game::Str (QSTR(53425, "")));
	// self.origin = self.origin + '0 0 27';
	self.set (&qfields::origin, self->origin + glm::vec3(0.0f, 0.0f, 27.0f));
	// };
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
