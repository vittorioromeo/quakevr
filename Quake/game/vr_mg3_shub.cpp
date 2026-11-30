// vr_mg3_shub.cpp -- the game code of QuakeC's vr_mg3_shub.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3_shub.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_shub.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int classname = 28;
constexpr int angles = 19;
constexpr int owner = 95;
constexpr int velocity_z = 18;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int fileexists = 301;
constexpr int WriteVec3 = 273;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int lightstyle = 31;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int pointcontents = 36;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Shub_Available = 9090;
constexpr int MG3_Shub_Is = 9091;
constexpr int MG3_Shub_IsChild = 9092;
constexpr int MG3_SZombie_Is = 9093;
constexpr int MG3_FlatDot = 9094;
constexpr int MG3_Shub_Beam = 9095;
constexpr int MG3_Shub_Blast = 9096;
constexpr int MG3_Shub_CountMonster = 9097;
constexpr int oldnew_idle1 = 9098;
constexpr int oldnew_idle2 = 9099;
constexpr int oldnew_idle3 = 9100;
constexpr int oldnew_idle4 = 9101;
constexpr int oldnew_idle5 = 9102;
constexpr int oldnew_idle6 = 9103;
constexpr int oldnew_idle7 = 9104;
constexpr int oldnew_idle8 = 9105;
constexpr int oldnew_idle9 = 9106;
constexpr int oldnew_idle10 = 9107;
constexpr int oldnew_idle11 = 9108;
constexpr int oldnew_idle12 = 9109;
constexpr int oldnew_idle13 = 9110;
constexpr int oldnew_idle14 = 9111;
constexpr int oldnew_idle15 = 9112;
constexpr int oldnew_idle16 = 9113;
constexpr int oldnew_idle17 = 9114;
constexpr int oldnew_idle18 = 9115;
constexpr int oldnew_idle19 = 9116;
constexpr int oldnew_idle20 = 9117;
constexpr int oldnew_idle21 = 9118;
constexpr int oldnew_idle22 = 9119;
constexpr int oldnew_idle23 = 9120;
constexpr int oldnew_idle24 = 9121;
constexpr int oldnew_idle25 = 9122;
constexpr int oldnew_idle26 = 9123;
constexpr int oldnew_idle27 = 9124;
constexpr int oldnew_idle28 = 9125;
constexpr int oldnew_idle29 = 9126;
constexpr int oldnew_idle30 = 9127;
constexpr int oldnew_idle31 = 9128;
constexpr int oldnew_idle32 = 9129;
constexpr int oldnew_idle33 = 9130;
constexpr int oldnew_idle34 = 9131;
constexpr int oldnew_idle35 = 9132;
constexpr int oldnew_idle36 = 9133;
constexpr int oldnew_idle37 = 9134;
constexpr int oldnew_idle38 = 9135;
constexpr int oldnew_idle39 = 9136;
constexpr int oldnew_idle40 = 9137;
constexpr int oldnew_idle41 = 9138;
constexpr int oldnew_idle42 = 9139;
constexpr int oldnew_idle43 = 9140;
constexpr int oldnew_idle44 = 9141;
constexpr int oldnew_idle45 = 9142;
constexpr int oldnew_idle46 = 9143;
constexpr int oldnew_walk1 = 9144;
constexpr int oldnew_walk2 = 9145;
constexpr int oldnew_walk3 = 9146;
constexpr int oldnew_walk4 = 9147;
constexpr int oldnew_walk5 = 9148;
constexpr int oldnew_walk6 = 9149;
constexpr int oldnew_walk7 = 9150;
constexpr int oldnew_walk8 = 9151;
constexpr int oldnew_walk9 = 9152;
constexpr int oldnew_walk10 = 9153;
constexpr int oldnew_walk11 = 9154;
constexpr int oldnew_walk12 = 9155;
constexpr int oldnew_walk13 = 9156;
constexpr int oldnew_walk14 = 9157;
constexpr int oldnew_walk15 = 9158;
constexpr int oldnew_walk16 = 9159;
constexpr int oldnew_walk17 = 9160;
constexpr int oldnew_walk18 = 9161;
constexpr int oldnew_walk19 = 9162;
constexpr int oldnew_walk20 = 9163;
constexpr int oldnew_walk21 = 9164;
constexpr int oldnew_walk22 = 9165;
constexpr int oldnew_walk23 = 9166;
constexpr int oldnew_walk24 = 9167;
constexpr int oldnew_walk25 = 9168;
constexpr int oldnew_walk26 = 9169;
constexpr int oldnew_walk27 = 9170;
constexpr int oldnew_walk28 = 9171;
constexpr int oldnew_walk29 = 9172;
constexpr int oldnew_walk30 = 9173;
constexpr int oldnew_walk31 = 9174;
constexpr int oldnew_walk32 = 9175;
constexpr int oldnew_walk33 = 9176;
constexpr int oldnew_walk34 = 9177;
constexpr int oldnew_walk35 = 9178;
constexpr int oldnew_walk36 = 9179;
constexpr int oldnew_walk37 = 9180;
constexpr int oldnew_walk38 = 9181;
constexpr int oldnew_walk39 = 9182;
constexpr int oldnew_walk40 = 9183;
constexpr int oldnew_walk41 = 9184;
constexpr int oldnew_walk42 = 9185;
constexpr int oldnew_walk43 = 9186;
constexpr int oldnew_walk44 = 9187;
constexpr int oldnew_walk45 = 9188;
constexpr int oldnew_walk46 = 9189;
constexpr int oldnew_attack = 9190;
constexpr int oldnew_thrash1 = 9191;
constexpr int oldnew_thrash2 = 9192;
constexpr int oldnew_thrash3 = 9193;
constexpr int oldnew_thrash4 = 9194;
constexpr int oldnew_thrash5 = 9195;
constexpr int oldnew_thrash6 = 9196;
constexpr int oldnew_thrash7 = 9197;
constexpr int oldnew_thrash8 = 9198;
constexpr int oldnew_thrash9 = 9199;
constexpr int oldnew_thrash10 = 9200;
constexpr int oldnew_thrash11 = 9201;
constexpr int oldnew_thrash12 = 9202;
constexpr int oldnew_thrash13 = 9203;
constexpr int oldnew_thrash14 = 9204;
constexpr int oldnew_thrash15 = 9205;
constexpr int oldnew_death1 = 9206;
constexpr int oldnew_death2 = 9207;
constexpr int oldnew_death3 = 9208;
constexpr int oldnew_death4 = 9209;
constexpr int oldnew_death5 = 9210;
constexpr int oldnew_death6 = 9211;
constexpr int oldnew_death7 = 9212;
constexpr int oldnew_death8 = 9213;
constexpr int oldnew_death9 = 9214;
constexpr int oldnew_death10 = 9215;
constexpr int oldnew_death11 = 9216;
constexpr int oldnew_death12 = 9217;
constexpr int oldnew_death13 = 9218;
constexpr int oldnew_death14 = 9219;
constexpr int oldnew_death15 = 9220;
constexpr int oldnew_death16 = 9221;
constexpr int oldnew_death17 = 9222;
constexpr int oldnew_death18 = 9223;
constexpr int oldnew_death19 = 9224;
constexpr int oldnew_death20 = 9225;
constexpr int oldnew_finale_1 = 9226;
constexpr int MG3_Shub_ThrowGibVec = 9227;
constexpr int oldnew_finale_4 = 9228;
constexpr int oldnew_cleanup_think = 9229;
constexpr int oldnew_cleanup_zombies = 9230;
constexpr int oldnew_cleanup = 9231;
constexpr int MG3_Shub_Wave = 9232;
constexpr int oldnew_pain = 9233;
constexpr int monster_oldone_new_precache = 9234;
constexpr int monster_oldone_new = 9235;
constexpr int oldnew_spam_think2 = 9236;
constexpr int oldnew_spam_think = 9237;
constexpr int oldnew_spam_touch = 9238;
constexpr int oldnew_spam_shot = 9239;
constexpr int MG3_Shub_SpamStep = 9240;
constexpr int spammer_think = 9241;
constexpr int spawn_spammer = 9242;
constexpr int oldnew_swipe = 9243;
constexpr int spawn_swiper = 9244;
constexpr int blast_touch = 9245;
constexpr int blast = 9246;
constexpr int eye_die = 9247;
constexpr int tdeath_boss_touch = 9248;
constexpr int spawn_boss_tdeath = 9249;
constexpr int MG3_Shub_TurretEye = 9250;
constexpr int spawn_blaster = 9251;
constexpr int spawn_vortex = 9252;
constexpr int eye_chase = 9253;
constexpr int eye_pain = 9254;
constexpr int eye_touch = 9255;
constexpr int MG3_Shub_SeekerEye = 9256;
constexpr int spawn_eye = 9257;
constexpr int sphere_mis_touch = 9258;
constexpr int actual_sphere = 9259;
constexpr int spawn_sphere_manager = 9260;
constexpr int sphere_chunk = 9261;
constexpr int spawn_sphere_chunk_manager = 9262;
constexpr int auto_gun = 9263;
constexpr int oldnew_autogun_check = 9264;
constexpr int MG3_Shub_GrenadeHit = 9265;
constexpr int monster_shub_eye = 9266;
constexpr int monster_shub_seeker = 9267;
constexpr int MG3_Shub_SphereDir = 9268;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_shub.qc:63
float MG3_Shub_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Available, 2);
	float t0;
	// return fileexists("progs/oldone.mdl") && fileexists("owned/mg3/progs/teleporter_eye.mdl") &&
	t0 = QBUILTINF(qb::fileexists, QSTR(62020, "progs/oldone.mdl"));
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// fileexists("owned/mg3/progs/rogue/sphere.mdl") && fileexists("owned/mg3/progs/rogue/plasma.mdl") &&
		QBUILTIN(qb::fileexists, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		QBUILTIN(qb::fileexists, QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// fileexists("owned/mg3/progs/diamond.mdl") && fileexists("owned/mg3/maps/bmodel/b_splash.bsp");
		QBUILTIN(qb::fileexists, QSTR(63132, "owned/mg3/progs/diamond.mdl"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		QBUILTIN(qb::fileexists, QSTR(63133, "owned/mg3/maps/bmodel/b_splash.bsp"));
	}
	return t0 && F(OFS_RETURN);
}

// vr_mg3_shub.qc:69
float MG3_Shub_Is (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Is, 3);
	// float(entity e) MG3_Shub_Is = { return e.classname == "monster_oldone_new"; };
	return QCPP_SEQ(E(e)->classname, QSTR(53860, "monster_oldone_new"));
}

// vr_mg3_shub.qc:70
float MG3_Shub_IsChild (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_IsChild, 3);
	int t1 = I(86387); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity e) MG3_Shub_IsChild = { return (e.classname == "oldnew_child") || (e.classname == "oldnew_eye"); };
	t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(62059, "oldnew_child")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(63134, "oldnew_eye")));
	}
	return QF(t0) || QF(t1);
}

// vr_mg3_shub.qc:85
float MG3_SZombie_Is (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SZombie_Is, 3);
	float t0, t1;
	// float(entity e) MG3_SZombie_Is = { return (e.mg3_szombie && (e.health > 0)); };
	t0 = E(e)->mg3_szombie;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->health > 0.0f;
	}
	return t0 && t1;
}

// vr_mg3_shub.qc:89
float MG3_FlatDot (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_FlatDot, 4);
	float t0;
	glm::vec3 v0;
	// a_z = 0;
	a.z = 0.0f;
	// b_z = 0;
	b.z = 0.0f;
	// return normalize(a) * normalize(b);
	QSETV(OFS_RETURN, qbi::normalize(a));
	v0 = QV(OFS_RETURN);
	t0 = qdot(v0, qbi::normalize(b));
	return t0;
}

// vr_mg3_shub.qc:99
void MG3_Shub_Beam (float te, float id, glm::vec3 from, glm::vec3 to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Beam, 3);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, te);
	qc::WriteByte(G->cVR_OffHand, te);
	// WriteEntity(MSG_BROADCAST, self);
	qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
	// WriteByte(MSG_BROADCAST, id); // (Quake VR's beam id: VR_ParseBeamEntity)
	qc::WriteByte(G->cVR_OffHand, id);
	// WriteVec3(MSG_BROADCAST, from);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, from);
	// WriteVec3(MSG_BROADCAST, to);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, to);
	// };
}

// vr_mg3_shub.qc:110
void MG3_Shub_Blast (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Blast, 3);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, org);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, org);
	// WriteByte(MSG_BROADCAST, 244);
	qc::WriteByte(G->cVR_OffHand, 244.0f);
	// WriteByte(MSG_BROADCAST, 3);
	qc::WriteByte(G->cVR_OffHand, 3.0f);
	// };
}

// vr_mg3_shub.qc:120
void MG3_Shub_CountMonster ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_CountMonster, 4);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_UPDATESTAT);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QCPP_CALL(408943, 2, qct::WriteByte);
	// WriteByte(MSG_ALL, STAT_TOTALMONSTERS);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->IID_EMPATHY_SHIELDS_;
	QCPP_CALL(408946, 2, qct::WriteByte);
	// WriteLong(MSG_ALL, total_monsters);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->total_monsters;
	QCPP_CALL(408949, 2, qct::WriteLong);
	// };
}

// vr_mg3_shub.qc:131
void oldnew_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle1, 2);
	// void() oldnew_idle1        =[      $old1,  oldnew_idle2       ] {ai_stand();};
	QCPP_STATE(0.0f, G->oldnew_idle2);
	QCPP_CALL(408952, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:132
void oldnew_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle2, 2);
	// void() oldnew_idle2        =[      $old2,  oldnew_idle3       ] {ai_stand();};
	QCPP_STATE(1.0f, G->oldnew_idle3);
	QCPP_CALL(408955, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:133
void oldnew_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle3, 2);
	// void() oldnew_idle3        =[      $old3,  oldnew_idle4       ] {ai_stand();};
	QCPP_STATE(2.0f, G->oldnew_idle4);
	QCPP_CALL(408958, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:134
void oldnew_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle4, 2);
	// void() oldnew_idle4        =[      $old4,  oldnew_idle5       ] {ai_stand();};
	QCPP_STATE(3.0f, G->oldnew_idle5);
	QCPP_CALL(408961, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:135
void oldnew_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle5, 2);
	// void() oldnew_idle5        =[      $old5,  oldnew_idle6       ] {ai_stand();};
	QCPP_STATE(4.0f, G->oldnew_idle6);
	QCPP_CALL(408964, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:136
void oldnew_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle6, 2);
	// void() oldnew_idle6        =[      $old6,  oldnew_idle7       ] {ai_stand();};
	QCPP_STATE(5.0f, G->oldnew_idle7);
	QCPP_CALL(408967, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:137
void oldnew_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle7, 2);
	// void() oldnew_idle7        =[      $old7,  oldnew_idle8       ] {ai_stand();};
	QCPP_STATE(6.0f, G->oldnew_idle8);
	QCPP_CALL(408970, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:138
void oldnew_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle8, 2);
	// void() oldnew_idle8        =[      $old8,  oldnew_idle9       ] {ai_stand();};
	QCPP_STATE(7.0f, G->oldnew_idle9);
	QCPP_CALL(408973, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:139
void oldnew_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle9, 2);
	// void() oldnew_idle9        =[      $old9,  oldnew_idle10      ] {ai_stand();};
	QCPP_STATE(8.0f, G->oldnew_idle10);
	QCPP_CALL(408976, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:140
void oldnew_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle10, 2);
	// void() oldnew_idle10       =[      $old10, oldnew_idle11      ] {ai_stand();};
	QCPP_STATE(9.0f, G->oldnew_idle11);
	QCPP_CALL(408979, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:141
void oldnew_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle11, 2);
	// void() oldnew_idle11       =[      $old11, oldnew_idle12      ] {ai_stand();};
	QCPP_STATE(10.0f, G->oldnew_idle12);
	QCPP_CALL(408982, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:142
void oldnew_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle12, 2);
	// void() oldnew_idle12       =[      $old12, oldnew_idle13      ] {ai_stand();};
	QCPP_STATE(11.0f, G->oldnew_idle13);
	QCPP_CALL(408985, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:143
void oldnew_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle13, 2);
	// void() oldnew_idle13       =[      $old13, oldnew_idle14      ] {ai_stand();};
	QCPP_STATE(12.0f, G->oldnew_idle14);
	QCPP_CALL(408988, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:144
void oldnew_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle14, 2);
	// void() oldnew_idle14       =[      $old14, oldnew_idle15      ] {ai_stand();};
	QCPP_STATE(13.0f, G->oldnew_idle15);
	QCPP_CALL(408991, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:145
void oldnew_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle15, 2);
	// void() oldnew_idle15       =[      $old15, oldnew_idle16      ] {ai_stand();};
	QCPP_STATE(14.0f, G->oldnew_idle16);
	QCPP_CALL(408994, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:146
void oldnew_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle16, 2);
	// void() oldnew_idle16       =[      $old16, oldnew_idle17      ] {ai_stand();};
	QCPP_STATE(15.0f, G->oldnew_idle17);
	QCPP_CALL(408997, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:147
void oldnew_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle17, 2);
	// void() oldnew_idle17       =[      $old17, oldnew_idle18      ] {ai_stand();};
	QCPP_STATE(16.0f, G->oldnew_idle18);
	QCPP_CALL(409000, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:148
void oldnew_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle18, 2);
	// void() oldnew_idle18       =[      $old18, oldnew_idle19      ] {ai_stand();};
	QCPP_STATE(17.0f, G->oldnew_idle19);
	QCPP_CALL(409003, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:149
void oldnew_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle19, 2);
	// void() oldnew_idle19       =[      $old19, oldnew_idle20      ] {ai_stand();};
	QCPP_STATE(18.0f, G->oldnew_idle20);
	QCPP_CALL(409006, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:150
void oldnew_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle20, 2);
	// void() oldnew_idle20       =[      $old20, oldnew_idle21      ] {ai_stand();};
	QCPP_STATE(19.0f, G->oldnew_idle21);
	QCPP_CALL(409009, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:151
void oldnew_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle21, 2);
	// void() oldnew_idle21       =[      $old21, oldnew_idle22      ] {ai_stand();};
	QCPP_STATE(20.0f, G->oldnew_idle22);
	QCPP_CALL(409012, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:152
void oldnew_idle22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle22, 2);
	// void() oldnew_idle22       =[      $old22, oldnew_idle23      ] {ai_stand();};
	QCPP_STATE(21.0f, G->oldnew_idle23);
	QCPP_CALL(409015, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:153
void oldnew_idle23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle23, 2);
	// void() oldnew_idle23       =[      $old23, oldnew_idle24      ] {ai_stand();};
	QCPP_STATE(22.0f, G->oldnew_idle24);
	QCPP_CALL(409018, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:154
void oldnew_idle24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle24, 2);
	// void() oldnew_idle24       =[      $old24, oldnew_idle25      ] {ai_stand();};
	QCPP_STATE(23.0f, G->oldnew_idle25);
	QCPP_CALL(409021, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:155
void oldnew_idle25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle25, 2);
	// void() oldnew_idle25       =[      $old25, oldnew_idle26      ] {ai_stand();};
	QCPP_STATE(24.0f, G->oldnew_idle26);
	QCPP_CALL(409024, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:156
void oldnew_idle26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle26, 2);
	// void() oldnew_idle26       =[      $old26, oldnew_idle27      ] {ai_stand();};
	QCPP_STATE(25.0f, G->oldnew_idle27);
	QCPP_CALL(409027, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:157
void oldnew_idle27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle27, 2);
	// void() oldnew_idle27       =[      $old27, oldnew_idle28      ] {ai_stand();};
	QCPP_STATE(26.0f, G->oldnew_idle28);
	QCPP_CALL(409030, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:158
void oldnew_idle28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle28, 2);
	// void() oldnew_idle28       =[      $old28, oldnew_idle29      ] {ai_stand();};
	QCPP_STATE(27.0f, G->oldnew_idle29);
	QCPP_CALL(409033, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:159
void oldnew_idle29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle29, 2);
	// void() oldnew_idle29       =[      $old29, oldnew_idle30      ] {ai_stand();};
	QCPP_STATE(28.0f, G->oldnew_idle30);
	QCPP_CALL(409036, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:160
void oldnew_idle30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle30, 2);
	// void() oldnew_idle30       =[      $old30, oldnew_idle31      ] {ai_stand();};
	QCPP_STATE(29.0f, G->oldnew_idle31);
	QCPP_CALL(409039, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:161
void oldnew_idle31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle31, 2);
	// void() oldnew_idle31       =[      $old31, oldnew_idle32      ] {ai_stand();};
	QCPP_STATE(30.0f, G->oldnew_idle32);
	QCPP_CALL(409042, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:162
void oldnew_idle32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle32, 2);
	// void() oldnew_idle32       =[      $old32, oldnew_idle33      ] {ai_stand();};
	QCPP_STATE(31.0f, G->oldnew_idle33);
	QCPP_CALL(409045, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:163
void oldnew_idle33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle33, 2);
	// void() oldnew_idle33       =[      $old33, oldnew_idle34      ] {ai_stand();};
	QCPP_STATE(32.0f, G->oldnew_idle34);
	QCPP_CALL(409048, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:164
void oldnew_idle34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle34, 2);
	// void() oldnew_idle34       =[      $old34, oldnew_idle35      ] {ai_stand();};
	QCPP_STATE(33.0f, G->oldnew_idle35);
	QCPP_CALL(409051, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:165
void oldnew_idle35 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle35, 2);
	// void() oldnew_idle35       =[      $old35, oldnew_idle36      ] {ai_stand();};
	QCPP_STATE(34.0f, G->oldnew_idle36);
	QCPP_CALL(409054, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:166
void oldnew_idle36 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle36, 2);
	// void() oldnew_idle36       =[      $old36, oldnew_idle37      ] {ai_stand();};
	QCPP_STATE(35.0f, G->oldnew_idle37);
	QCPP_CALL(409057, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:167
void oldnew_idle37 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle37, 2);
	// void() oldnew_idle37       =[      $old37, oldnew_idle38      ] {ai_stand();};
	QCPP_STATE(36.0f, G->oldnew_idle38);
	QCPP_CALL(409060, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:168
void oldnew_idle38 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle38, 2);
	// void() oldnew_idle38       =[      $old38, oldnew_idle39      ] {ai_stand();};
	QCPP_STATE(37.0f, G->oldnew_idle39);
	QCPP_CALL(409063, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:169
void oldnew_idle39 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle39, 2);
	// void() oldnew_idle39       =[      $old39, oldnew_idle40      ] {ai_stand();};
	QCPP_STATE(38.0f, G->oldnew_idle40);
	QCPP_CALL(409066, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:170
void oldnew_idle40 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle40, 2);
	// void() oldnew_idle40       =[      $old40, oldnew_idle41      ] {ai_stand();};
	QCPP_STATE(39.0f, G->oldnew_idle41);
	QCPP_CALL(409069, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:171
void oldnew_idle41 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle41, 2);
	// void() oldnew_idle41       =[      $old41, oldnew_idle42      ] {ai_stand();};
	QCPP_STATE(40.0f, G->oldnew_idle42);
	QCPP_CALL(409072, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:172
void oldnew_idle42 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle42, 2);
	// void() oldnew_idle42       =[      $old42, oldnew_idle43      ] {ai_stand();};
	QCPP_STATE(41.0f, G->oldnew_idle43);
	QCPP_CALL(409075, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:173
void oldnew_idle43 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle43, 2);
	// void() oldnew_idle43       =[      $old43, oldnew_idle44      ] {ai_stand();};
	QCPP_STATE(42.0f, G->oldnew_idle44);
	QCPP_CALL(409078, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:174
void oldnew_idle44 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle44, 2);
	// void() oldnew_idle44       =[      $old44, oldnew_idle45      ] {ai_stand();};
	QCPP_STATE(43.0f, G->oldnew_idle45);
	QCPP_CALL(409081, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:175
void oldnew_idle45 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle45, 2);
	// void() oldnew_idle45       =[      $old45, oldnew_idle46      ] {ai_stand();};
	QCPP_STATE(44.0f, G->oldnew_idle46);
	QCPP_CALL(409084, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:176
void oldnew_idle46 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_idle46, 2);
	// void() oldnew_idle46       =[      $old46, oldnew_idle1       ] {ai_stand();};
	QCPP_STATE(45.0f, G->oldnew_idle1);
	QCPP_CALL(409087, 0, qct::ai_stand);
}

// vr_mg3_shub.qc:178
void oldnew_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk1, 2);
	const Ent self = game::self ();
	// void() oldnew_walk1        =[      $old1,  oldnew_walk2       ] {ai_face(); self.mg3_shub_immune = 0;};
	QCPP_STATE(0.0f, G->oldnew_walk2);
	qc::ai_face();
	self.set (&qfields::mg3_shub_immune, 0.0f);
}

// vr_mg3_shub.qc:179
void oldnew_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk2, 2);
	// void() oldnew_walk2        =[      $old2,  oldnew_walk3       ] {ai_face();};
	QCPP_STATE(1.0f, G->oldnew_walk3);
	QCPP_CALL(409095, 0, qct::ai_face);
}

// vr_mg3_shub.qc:180
void oldnew_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk3, 2);
	// void() oldnew_walk3        =[      $old3,  oldnew_walk4       ] {ai_face();};
	QCPP_STATE(2.0f, G->oldnew_walk4);
	QCPP_CALL(409098, 0, qct::ai_face);
}

// vr_mg3_shub.qc:181
void oldnew_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk4, 2);
	// void() oldnew_walk4        =[      $old4,  oldnew_walk5       ] {ai_face();};
	QCPP_STATE(3.0f, G->oldnew_walk5);
	QCPP_CALL(409101, 0, qct::ai_face);
}

// vr_mg3_shub.qc:182
void oldnew_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk5, 2);
	// void() oldnew_walk5        =[      $old5,  oldnew_walk6       ] {ai_face();};
	QCPP_STATE(4.0f, G->oldnew_walk6);
	QCPP_CALL(409104, 0, qct::ai_face);
}

// vr_mg3_shub.qc:183
void oldnew_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk6, 2);
	// void() oldnew_walk6        =[      $old6,  oldnew_walk7       ] {ai_face();};
	QCPP_STATE(5.0f, G->oldnew_walk7);
	QCPP_CALL(409107, 0, qct::ai_face);
}

// vr_mg3_shub.qc:184
void oldnew_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk7, 2);
	// void() oldnew_walk7        =[      $old7,  oldnew_walk8       ] {ai_face();};
	QCPP_STATE(6.0f, G->oldnew_walk8);
	QCPP_CALL(409110, 0, qct::ai_face);
}

// vr_mg3_shub.qc:185
void oldnew_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk8, 2);
	// void() oldnew_walk8        =[      $old8,  oldnew_walk9       ] {ai_face();};
	QCPP_STATE(7.0f, G->oldnew_walk9);
	QCPP_CALL(409113, 0, qct::ai_face);
}

// vr_mg3_shub.qc:186
void oldnew_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk9, 2);
	// void() oldnew_walk9        =[      $old9,  oldnew_walk10      ] {ai_face();};
	QCPP_STATE(8.0f, G->oldnew_walk10);
	QCPP_CALL(409116, 0, qct::ai_face);
}

// vr_mg3_shub.qc:187
void oldnew_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk10, 2);
	// void() oldnew_walk10       =[      $old10, oldnew_walk11      ] {ai_face();};
	QCPP_STATE(9.0f, G->oldnew_walk11);
	QCPP_CALL(409119, 0, qct::ai_face);
}

// vr_mg3_shub.qc:188
void oldnew_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk11, 2);
	// void() oldnew_walk11       =[      $old11, oldnew_walk12      ] {ai_face();};
	QCPP_STATE(10.0f, G->oldnew_walk12);
	QCPP_CALL(409122, 0, qct::ai_face);
}

// vr_mg3_shub.qc:189
void oldnew_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk12, 2);
	// void() oldnew_walk12       =[      $old12, oldnew_walk13      ] {ai_face();};
	QCPP_STATE(11.0f, G->oldnew_walk13);
	QCPP_CALL(409125, 0, qct::ai_face);
}

// vr_mg3_shub.qc:190
void oldnew_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk13, 2);
	// void() oldnew_walk13       =[      $old13, oldnew_walk14      ] {ai_face();};
	QCPP_STATE(12.0f, G->oldnew_walk14);
	QCPP_CALL(409128, 0, qct::ai_face);
}

// vr_mg3_shub.qc:191
void oldnew_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk14, 2);
	// void() oldnew_walk14       =[      $old14, oldnew_walk15      ] {ai_face(); oldnew_attack();};
	QCPP_STATE(13.0f, G->oldnew_walk15);
	QCPP_CALL(409131, 0, qct::ai_face);
	QCPP_CALL(409132, 0, qct::oldnew_attack);
}

// vr_mg3_shub.qc:192
void oldnew_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk15, 2);
	// void() oldnew_walk15       =[      $old15, oldnew_walk16      ] {ai_face();};
	QCPP_STATE(14.0f, G->oldnew_walk16);
	QCPP_CALL(409135, 0, qct::ai_face);
}

// vr_mg3_shub.qc:193
void oldnew_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk16, 2);
	// void() oldnew_walk16       =[      $old16, oldnew_walk17      ] {ai_face();};
	QCPP_STATE(15.0f, G->oldnew_walk17);
	QCPP_CALL(409138, 0, qct::ai_face);
}

// vr_mg3_shub.qc:194
void oldnew_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk17, 2);
	// void() oldnew_walk17       =[      $old17, oldnew_walk18      ] {ai_face();};
	QCPP_STATE(16.0f, G->oldnew_walk18);
	QCPP_CALL(409141, 0, qct::ai_face);
}

// vr_mg3_shub.qc:195
void oldnew_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk18, 2);
	// void() oldnew_walk18       =[      $old18, oldnew_walk19      ] {ai_face();};
	QCPP_STATE(17.0f, G->oldnew_walk19);
	QCPP_CALL(409144, 0, qct::ai_face);
}

// vr_mg3_shub.qc:196
void oldnew_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk19, 2);
	// void() oldnew_walk19       =[      $old19, oldnew_walk20      ] {ai_face();};
	QCPP_STATE(18.0f, G->oldnew_walk20);
	QCPP_CALL(409147, 0, qct::ai_face);
}

// vr_mg3_shub.qc:197
void oldnew_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk20, 2);
	// void() oldnew_walk20       =[      $old20, oldnew_walk21      ] {ai_face();};
	QCPP_STATE(19.0f, G->oldnew_walk21);
	QCPP_CALL(409150, 0, qct::ai_face);
}

// vr_mg3_shub.qc:198
void oldnew_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk21, 2);
	// void() oldnew_walk21       =[      $old21, oldnew_walk22      ] {ai_face(); oldnew_autogun_check(1, 0.05, 1);};
	QCPP_STATE(20.0f, G->oldnew_walk22);
	QCPP_CALL(409153, 0, qct::ai_face);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 0.0500000007f;
	F(OFS_PARM2) = 1.0f;
	QCPP_CALL(409157, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:199
void oldnew_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk22, 2);
	// void() oldnew_walk22       =[      $old22, oldnew_walk23      ] {ai_face(); oldnew_autogun_check(1, 0, 2);};
	QCPP_STATE(21.0f, G->oldnew_walk23);
	QCPP_CALL(409160, 0, qct::ai_face);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 0.0f;
	F(OFS_PARM2) = 2.0f;
	QCPP_CALL(409164, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:200
void oldnew_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk23, 2);
	// void() oldnew_walk23       =[      $old23, oldnew_walk24      ] {ai_face(); MG3_SZombie_Raise(); oldnew_autogun_check(1, -0.05, 3);};
	QCPP_STATE(22.0f, G->oldnew_walk24);
	QCPP_CALL(409167, 0, qct::ai_face);
	QCPP_CALL(409168, 0, qct::MG3_SZombie_Raise);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = -0.0500000007f;
	F(OFS_PARM2) = 3.0f;
	QCPP_CALL(409172, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:201
void oldnew_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk24, 2);
	// void() oldnew_walk24       =[      $old24, oldnew_walk25      ] {ai_face(); oldnew_autogun_check(1, -0.1, 4);};
	QCPP_STATE(23.0f, G->oldnew_walk25);
	QCPP_CALL(409175, 0, qct::ai_face);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = -0.100000001f;
	F(OFS_PARM2) = 4.0f;
	QCPP_CALL(409179, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:202
void oldnew_walk25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk25, 2);
	// void() oldnew_walk25       =[      $old25, oldnew_walk26      ] {ai_face(); oldnew_autogun_check(1, -0.15, 5);};
	QCPP_STATE(24.0f, G->oldnew_walk26);
	QCPP_CALL(409182, 0, qct::ai_face);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = -0.150000006f;
	F(OFS_PARM2) = 5.0f;
	QCPP_CALL(409186, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:203
void oldnew_walk26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk26, 2);
	// void() oldnew_walk26       =[      $old26, oldnew_walk27      ] {ai_face();};
	QCPP_STATE(25.0f, G->oldnew_walk27);
	QCPP_CALL(409189, 0, qct::ai_face);
}

// vr_mg3_shub.qc:204
void oldnew_walk27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk27, 2);
	// void() oldnew_walk27       =[      $old27, oldnew_walk28      ] {ai_face();};
	QCPP_STATE(26.0f, G->oldnew_walk28);
	QCPP_CALL(409192, 0, qct::ai_face);
}

// vr_mg3_shub.qc:205
void oldnew_walk28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk28, 2);
	// void() oldnew_walk28       =[      $old28, oldnew_walk29      ] {ai_face();};
	QCPP_STATE(27.0f, G->oldnew_walk29);
	QCPP_CALL(409195, 0, qct::ai_face);
}

// vr_mg3_shub.qc:206
void oldnew_walk29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk29, 2);
	// void() oldnew_walk29       =[      $old29, oldnew_walk30      ] {ai_face(); oldnew_attack();};
	QCPP_STATE(28.0f, G->oldnew_walk30);
	QCPP_CALL(409198, 0, qct::ai_face);
	QCPP_CALL(409199, 0, qct::oldnew_attack);
}

// vr_mg3_shub.qc:207
void oldnew_walk30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk30, 2);
	// void() oldnew_walk30       =[      $old30, oldnew_walk31      ] {ai_face();};
	QCPP_STATE(29.0f, G->oldnew_walk31);
	QCPP_CALL(409202, 0, qct::ai_face);
}

// vr_mg3_shub.qc:208
void oldnew_walk31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk31, 2);
	// void() oldnew_walk31       =[      $old31, oldnew_walk32      ] {ai_face();};
	QCPP_STATE(30.0f, G->oldnew_walk32);
	QCPP_CALL(409205, 0, qct::ai_face);
}

// vr_mg3_shub.qc:209
void oldnew_walk32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk32, 2);
	// void() oldnew_walk32       =[      $old32, oldnew_walk33      ] {ai_face();};
	QCPP_STATE(31.0f, G->oldnew_walk33);
	QCPP_CALL(409208, 0, qct::ai_face);
}

// vr_mg3_shub.qc:210
void oldnew_walk33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk33, 2);
	// void() oldnew_walk33       =[      $old33, oldnew_walk34      ] {ai_face();};
	QCPP_STATE(32.0f, G->oldnew_walk34);
	QCPP_CALL(409211, 0, qct::ai_face);
}

// vr_mg3_shub.qc:211
void oldnew_walk34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk34, 2);
	// void() oldnew_walk34       =[      $old34, oldnew_walk35      ] {ai_face();};
	QCPP_STATE(33.0f, G->oldnew_walk35);
	QCPP_CALL(409214, 0, qct::ai_face);
}

// vr_mg3_shub.qc:212
void oldnew_walk35 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk35, 2);
	// void() oldnew_walk35       =[      $old35, oldnew_walk36      ] {ai_face();};
	QCPP_STATE(34.0f, G->oldnew_walk36);
	QCPP_CALL(409217, 0, qct::ai_face);
}

// vr_mg3_shub.qc:213
void oldnew_walk36 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk36, 2);
	// void() oldnew_walk36       =[      $old36, oldnew_walk37      ] {ai_face(); oldnew_autogun_check(-1, -0.05, 1);};
	QCPP_STATE(35.0f, G->oldnew_walk37);
	QCPP_CALL(409220, 0, qct::ai_face);
	F(OFS_PARM0) = -1.0f;
	F(OFS_PARM1) = -0.0500000007f;
	F(OFS_PARM2) = 1.0f;
	QCPP_CALL(409224, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:214
void oldnew_walk37 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk37, 2);
	// void() oldnew_walk37       =[      $old37, oldnew_walk38      ] {ai_face(); oldnew_autogun_check(-1, 0, 2);};
	QCPP_STATE(36.0f, G->oldnew_walk38);
	QCPP_CALL(409227, 0, qct::ai_face);
	F(OFS_PARM0) = -1.0f;
	F(OFS_PARM1) = 0.0f;
	F(OFS_PARM2) = 2.0f;
	QCPP_CALL(409231, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:215
void oldnew_walk38 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk38, 2);
	// void() oldnew_walk38       =[      $old38, oldnew_walk39      ] {ai_face(); oldnew_autogun_check(-1, 0.05, 3);};
	QCPP_STATE(37.0f, G->oldnew_walk39);
	QCPP_CALL(409234, 0, qct::ai_face);
	F(OFS_PARM0) = -1.0f;
	F(OFS_PARM1) = 0.0500000007f;
	F(OFS_PARM2) = 3.0f;
	QCPP_CALL(409238, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:216
void oldnew_walk39 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk39, 2);
	// void() oldnew_walk39       =[      $old39, oldnew_walk40      ] {ai_face(); oldnew_autogun_check(-1, 0.1, 4);};
	QCPP_STATE(38.0f, G->oldnew_walk40);
	QCPP_CALL(409241, 0, qct::ai_face);
	F(OFS_PARM0) = -1.0f;
	F(OFS_PARM1) = 0.100000001f;
	F(OFS_PARM2) = 4.0f;
	QCPP_CALL(409245, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:217
void oldnew_walk40 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk40, 2);
	// void() oldnew_walk40       =[      $old40, oldnew_walk41      ] {ai_face(); oldnew_autogun_check(-1, 0.15, 5);};
	QCPP_STATE(39.0f, G->oldnew_walk41);
	QCPP_CALL(409248, 0, qct::ai_face);
	F(OFS_PARM0) = -1.0f;
	F(OFS_PARM1) = 0.150000006f;
	F(OFS_PARM2) = 5.0f;
	QCPP_CALL(409252, 3, qct::oldnew_autogun_check);
}

// vr_mg3_shub.qc:218
void oldnew_walk41 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk41, 2);
	// void() oldnew_walk41       =[      $old41, oldnew_walk42      ] {ai_face();};
	QCPP_STATE(40.0f, G->oldnew_walk42);
	QCPP_CALL(409255, 0, qct::ai_face);
}

// vr_mg3_shub.qc:219
void oldnew_walk42 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk42, 2);
	// void() oldnew_walk42       =[      $old42, oldnew_walk43      ] {ai_face();};
	QCPP_STATE(41.0f, G->oldnew_walk43);
	QCPP_CALL(409258, 0, qct::ai_face);
}

// vr_mg3_shub.qc:220
void oldnew_walk43 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk43, 2);
	// void() oldnew_walk43       =[      $old43, oldnew_walk44      ] {ai_face();};
	QCPP_STATE(42.0f, G->oldnew_walk44);
	QCPP_CALL(409261, 0, qct::ai_face);
}

// vr_mg3_shub.qc:221
void oldnew_walk44 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk44, 2);
	// void() oldnew_walk44       =[      $old44, oldnew_walk45      ] {ai_face(); oldnew_attack();};
	QCPP_STATE(43.0f, G->oldnew_walk45);
	QCPP_CALL(409264, 0, qct::ai_face);
	QCPP_CALL(409265, 0, qct::oldnew_attack);
}

// vr_mg3_shub.qc:222
void oldnew_walk45 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk45, 2);
	// void() oldnew_walk45       =[      $old45, oldnew_walk46      ] {ai_face(); MG3_SZombie_Raise();};
	QCPP_STATE(44.0f, G->oldnew_walk46);
	QCPP_CALL(409268, 0, qct::ai_face);
	QCPP_CALL(409269, 0, qct::MG3_SZombie_Raise);
}

// vr_mg3_shub.qc:223
void oldnew_walk46 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_walk46, 2);
	// void() oldnew_walk46       =[      $old46, oldnew_walk1       ] {ai_face();};
	QCPP_STATE(45.0f, G->oldnew_walk1);
	QCPP_CALL(409272, 0, qct::ai_face);
}

// vr_mg3_shub.qc:229
void oldnew_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_attack, 3);
	const Ent self = game::self ();
	float t0;
	// if(self.mg3_shub_immune)
	if (self->mg3_shub_immune != 0.0f)
	{
		// return;
		return;
	}
	// if(self.cnt % 3 != 0)
	t0 = qc::mod(self->cnt, 3.0f) != 0.0f;
	if (QI(t0))
	{
		// if(self.mg3_shub_phase <= 3)
		if (self->mg3_shub_phase <= 3.0f)
		{
			// spawn_sphere_chunk_manager(1);
			qc::spawn_sphere_chunk_manager(1.0f);
			// else
			// spawn_sphere_chunk_manager(2);
		}
		else
		{
			qc::spawn_sphere_chunk_manager(2.0f);
			// else if(self.mg3_shub_phase == 0) // the prelude
		}
	}
	else if (self->mg3_shub_phase == 0.0f)
	{
		// spawn_sphere_chunk_manager(1);
		qc::spawn_sphere_chunk_manager(1.0f);
		// else if(self.mg3_shub_phase == 1)
	}
	else if (self->mg3_shub_phase == 1.0f)
	{
		// if(self.count == 0)
		if (self->count == 0.0f)
		{
			// spawn_spammer();
			qc::spawn_spammer();
			// else
			// spawn_swiper();
		}
		else
		{
			qc::spawn_swiper();
			// self.count = self.count + 1;
		}
		self.set (&qfields::count, self->count + 1.0f);
		// if(self.count > 1)
		if (self->count > 1.0f)
		{
			// self.count = 0;
			self.set (&qfields::count, 0.0f);
		}
		// else if(self.mg3_shub_phase == 2)
	}
	else if (self->mg3_shub_phase == 2.0f)
	{
		// if(self.count == 0)
		if (self->count == 0.0f)
		{
			// spawn_vortex();
			qc::spawn_vortex();
			// else if(self.count == 1)
		}
		else if (self->count == 1.0f)
		{
			// spawn_swiper();
			qc::spawn_swiper();
			// else
			// spawn_spammer();
		}
		else
		{
			qc::spawn_spammer();
			// self.count = self.count + 1;
		}
		self.set (&qfields::count, self->count + 1.0f);
		// if(self.count > 2)
		if (self->count > 2.0f)
		{
			// self.count = 0;
			self.set (&qfields::count, 0.0f);
		}
		// else if(self.mg3_shub_phase == 3)
	}
	else if (self->mg3_shub_phase == 3.0f)
	{
		// if(self.count == 0)
		if (self->count == 0.0f)
		{
			// spawn_blaster();
			qc::spawn_blaster();
			// else
			// spawn_swiper(); // (upstream: the seeker was once the second)
		}
		else
		{
			qc::spawn_swiper();
			// self.count = self.count + 1;
		}
		self.set (&qfields::count, self->count + 1.0f);
		// if(self.count > 3)
		if (self->count > 3.0f)
		{
			// self.count = 0;
			self.set (&qfields::count, 0.0f);
		}
		// else
		// if(self.count == 0)
	}
	else
	{
		switch (qcpp_case(self->count))
		{
		case 0:
			// spawn_spammer();
			qc::spawn_spammer();
			// else if(self.count == 1)
			break;
		case 1:
			// spawn_eye();
			qc::spawn_eye();
			// else if(self.count == 2)
			break;
		case 2:
			// spawn_swiper();
			qc::spawn_swiper();
			// else
			// spawn_blaster();
			break;
		default:
			qc::spawn_blaster();
			// self.count = self.count + 1;
			break;
		}
		self.set (&qfields::count, self->count + 1.0f);
		// if(self.count > 3)
		if (self->count > 3.0f)
		{
			// self.count = 0;
			self.set (&qfields::count, 0.0f);
		}
		// self.cnt = self.cnt + 1;
	}
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// };
}

// vr_mg3_shub.qc:295
void oldnew_thrash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash1, 2);
	// void() oldnew_thrash1        =[ $shake1,  oldnew_thrash2       ] {};
	QCPP_STATE(46.0f, G->oldnew_thrash2);
}

// vr_mg3_shub.qc:296
void oldnew_thrash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash2, 2);
	// void() oldnew_thrash2        =[ $shake2,  oldnew_thrash3       ] {};
	QCPP_STATE(47.0f, G->oldnew_thrash3);
}

// vr_mg3_shub.qc:297
void oldnew_thrash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash3, 2);
	// void() oldnew_thrash3        =[ $shake3,  oldnew_thrash4       ] {};
	QCPP_STATE(48.0f, G->oldnew_thrash4);
}

// vr_mg3_shub.qc:298
void oldnew_thrash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash4, 3);
	// void() oldnew_thrash4        =[ $shake4,  oldnew_thrash5       ] {MG3_PainLightning('0 0 100');};
	QCPP_STATE(49.0f, G->oldnew_thrash5);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(409398, 1, qct::MG3_PainLightning);
}

// vr_mg3_shub.qc:299
void oldnew_thrash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash5, 2);
	// void() oldnew_thrash5        =[ $shake5,  oldnew_thrash6       ] {};
	QCPP_STATE(50.0f, G->oldnew_thrash6);
}

// vr_mg3_shub.qc:300
void oldnew_thrash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash6, 2);
	// void() oldnew_thrash6        =[ $shake6,  oldnew_thrash7       ] {};
	QCPP_STATE(51.0f, G->oldnew_thrash7);
}

// vr_mg3_shub.qc:301
void oldnew_thrash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash7, 3);
	// void() oldnew_thrash7        =[ $shake7,  oldnew_thrash8       ] {MG3_PainLightning('0 0 100');};
	QCPP_STATE(52.0f, G->oldnew_thrash8);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(409406, 1, qct::MG3_PainLightning);
}

// vr_mg3_shub.qc:302
void oldnew_thrash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash8, 2);
	// void() oldnew_thrash8        =[ $shake8,  oldnew_thrash9       ] {};
	QCPP_STATE(53.0f, G->oldnew_thrash9);
}

// vr_mg3_shub.qc:303
void oldnew_thrash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash9, 2);
	// void() oldnew_thrash9        =[ $shake9,  oldnew_thrash10      ] {};
	QCPP_STATE(54.0f, G->oldnew_thrash10);
}

// vr_mg3_shub.qc:304
void oldnew_thrash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash10, 2);
	// void() oldnew_thrash10       =[ $shake10, oldnew_thrash11      ] {};
	QCPP_STATE(55.0f, G->oldnew_thrash11);
}

// vr_mg3_shub.qc:305
void oldnew_thrash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash11, 3);
	// void() oldnew_thrash11       =[ $shake11, oldnew_thrash12      ] {MG3_PainLightning('0 0 100');};
	QCPP_STATE(56.0f, G->oldnew_thrash12);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(409416, 1, qct::MG3_PainLightning);
}

// vr_mg3_shub.qc:306
void oldnew_thrash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash12, 2);
	// void() oldnew_thrash12       =[ $shake12, oldnew_thrash13      ] {};
	QCPP_STATE(57.0f, G->oldnew_thrash13);
}

// vr_mg3_shub.qc:307
void oldnew_thrash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash13, 2);
	// void() oldnew_thrash13       =[ $shake13, oldnew_thrash14      ] {};
	QCPP_STATE(58.0f, G->oldnew_thrash14);
}

// vr_mg3_shub.qc:308
void oldnew_thrash14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash14, 5);
	const Ent self = game::self ();
	// void() oldnew_thrash14       =[ $shake14, oldnew_thrash15      ]
	QCPP_STATE(59.0f, G->oldnew_thrash15);
	// self.mg3_shub_immune = 1;
	self.set (&qfields::mg3_shub_immune, 1.0f);
	// if(skill > 2)
	if (G->skill > 2.0f)
	{
		// spawn_sphere_manager(self.mg3_shub_phase);
		qc::spawn_sphere_manager(self->mg3_shub_phase);
		// };
		return;
	}
	// spawn_sphere_manager(1);
	qc::spawn_sphere_manager(1.0f);
	// };
}

// vr_mg3_shub.qc:316
void oldnew_thrash15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_thrash15, 4);
	const Ent self = game::self ();
	// void() oldnew_thrash15       =[ $shake15, oldnew_walk1         ] {self.mg3_shub_immune = 0;};
	QCPP_STATE(60.0f, G->oldnew_walk1);
	self.set (&qfields::mg3_shub_immune, 0.0f);
}

// vr_mg3_shub.qc:321
void oldnew_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death1, 7);
	// void() oldnew_death1        =[ $shake1,  oldnew_death2       ] {sound(self, CHAN_VOICE, "boss2/death.wav", 1, ATTN_NORM);};
	QCPP_STATE(46.0f, G->oldnew_death2);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(62008, "boss2/death.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(409443, 5, qct::sound);
}

// vr_mg3_shub.qc:322
void oldnew_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death2, 2);
	// void() oldnew_death2        =[ $shake2,  oldnew_death3       ] {};
	QCPP_STATE(47.0f, G->oldnew_death3);
}

// vr_mg3_shub.qc:323
void oldnew_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death3, 2);
	// void() oldnew_death3        =[ $shake3,  oldnew_death4       ] {};
	QCPP_STATE(48.0f, G->oldnew_death4);
}

// vr_mg3_shub.qc:324
void oldnew_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death4, 3);
	// void() oldnew_death4        =[ $shake4,  oldnew_death5       ] {MG3_PainLightning('0 0 100');};
	QCPP_STATE(49.0f, G->oldnew_death5);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(409451, 1, qct::MG3_PainLightning);
}

// vr_mg3_shub.qc:325
void oldnew_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death5, 2);
	// void() oldnew_death5        =[ $shake5,  oldnew_death6       ] {};
	QCPP_STATE(50.0f, G->oldnew_death6);
}

// vr_mg3_shub.qc:326
void oldnew_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death6, 2);
	// void() oldnew_death6        =[ $shake6,  oldnew_death7       ] {};
	QCPP_STATE(51.0f, G->oldnew_death7);
}

// vr_mg3_shub.qc:327
void oldnew_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death7, 3);
	// void() oldnew_death7        =[ $shake7,  oldnew_death8       ] {MG3_PainLightning('0 0 100');};
	QCPP_STATE(52.0f, G->oldnew_death8);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(409459, 1, qct::MG3_PainLightning);
}

// vr_mg3_shub.qc:328
void oldnew_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death8, 2);
	// void() oldnew_death8        =[ $shake8,  oldnew_death9       ] {};
	QCPP_STATE(53.0f, G->oldnew_death9);
}

// vr_mg3_shub.qc:329
void oldnew_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death9, 2);
	// void() oldnew_death9        =[ $shake9,  oldnew_death10      ] {};
	QCPP_STATE(54.0f, G->oldnew_death10);
}

// vr_mg3_shub.qc:330
void oldnew_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death10, 3);
	// void() oldnew_death10       =[ $shake10, oldnew_death11      ] {MG3_PainLightning('0 0 100');};
	QCPP_STATE(55.0f, G->oldnew_death11);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(409467, 1, qct::MG3_PainLightning);
}

// vr_mg3_shub.qc:331
void oldnew_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death11, 2);
	// void() oldnew_death11       =[ $shake11, oldnew_death12      ] {};
	QCPP_STATE(56.0f, G->oldnew_death12);
}

// vr_mg3_shub.qc:332
void oldnew_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death12, 2);
	// void() oldnew_death12       =[ $shake12, oldnew_death13      ] {};
	QCPP_STATE(57.0f, G->oldnew_death13);
}

// vr_mg3_shub.qc:333
void oldnew_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death13, 2);
	// void() oldnew_death13       =[ $shake13, oldnew_death14      ] {};
	QCPP_STATE(58.0f, G->oldnew_death14);
}

// vr_mg3_shub.qc:334
void oldnew_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death14, 2);
	// void() oldnew_death14       =[ $shake14, oldnew_death15      ] {};
	QCPP_STATE(59.0f, G->oldnew_death15);
}

// vr_mg3_shub.qc:335
void oldnew_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death15, 8);
	const Ent self = game::self ();
	// void() oldnew_death15       =[ $shake15, oldnew_death16      ]
	QCPP_STATE(60.0f, G->oldnew_death16);
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if(self.cnt != 3)
	if (self->cnt != 3.0f)
	{
		// self.think = oldnew_death1;
		self.set (&qfields::think, G->oldnew_death1);
	}
	// };
}

// vr_mg3_shub.qc:341
void oldnew_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death16, 4);
	// void() oldnew_death16       =[ $shake16, oldnew_death17      ] {lightstyle(0, "g");};
	QCPP_STATE(61.0f, G->oldnew_death17);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(409491, 2, 31); // lightstyle
}

// vr_mg3_shub.qc:342
void oldnew_death17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death17, 4);
	// void() oldnew_death17       =[ $shake17, oldnew_death18      ] {lightstyle(0, "c");};
	QCPP_STATE(62.0f, G->oldnew_death18);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(409496, 2, 31); // lightstyle
}

// vr_mg3_shub.qc:343
void oldnew_death18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death18, 4);
	// void() oldnew_death18       =[ $shake18, oldnew_death19      ] {lightstyle(0, "b");};
	QCPP_STATE(63.0f, G->oldnew_death19);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55408, "b");
	QCPP_BUILTIN(409501, 2, 31); // lightstyle
}

// vr_mg3_shub.qc:344
void oldnew_death19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death19, 4);
	// void() oldnew_death19       =[ $shake19, oldnew_death20      ] {lightstyle(0, "a");};
	QCPP_STATE(64.0f, G->oldnew_death20);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(409506, 2, 31); // lightstyle
}

// vr_mg3_shub.qc:345
void oldnew_death20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_death20, 2);
	// void() oldnew_death20       =[ $shake20, oldnew_death20      ] {oldnew_finale_4();};
	QCPP_STATE(65.0f, G->oldnew_death20);
	QCPP_CALL(409509, 0, qct::oldnew_finale_4);
}

// vr_mg3_shub.qc:349
void oldnew_finale_1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_finale_1, 7);
	const Ent self = game::self ();
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.mg3_shub_immune = 1;
	self.set (&qfields::mg3_shub_immune, 1.0f);
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// oldnew_death1();
	qc::oldnew_death1();
	// oldnew_cleanup();
	qc::oldnew_cleanup();
	// if(skill > 2)
	if (G->skill > 2.0f)
	{
		// spawn_sphere_manager(self.mg3_shub_phase);
		qc::spawn_sphere_manager(self->mg3_shub_phase);
		// };
		return;
	}
	// spawn_sphere_manager(1);
	qc::spawn_sphere_manager(1.0f);
	// };
}

// vr_mg3_shub.qc:363
void MG3_Shub_ThrowGibVec (glm::vec3 org, glm::vec3 vec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_ThrowGibVec, 1);
	float r;
	int g_, t0, t1;
	glm::vec3 v0;
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// g.origin = org;
	Ent (g_).set (&qfields::origin, org);
	// float r = random();
	r = qbi::random();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// setmodel(g, "progs/gib1.mdl");
		QBUILTIN(qb::setmodel, g_, QSTR(53702, "progs/gib1.mdl"));
		// else if(r < 0.6)
	}
	else if (r < 0.600000024f)
	{
		// setmodel(g, "progs/gib2.mdl");
		QBUILTIN(qb::setmodel, g_, QSTR(53703, "progs/gib2.mdl"));
		// else
		// setmodel(g, "progs/gib3.mdl");
	}
	else
	{
		QBUILTIN(qb::setmodel, g_, QSTR(53704, "progs/gib3.mdl"));
		// setsize(g, '0 0 0', '0 0 0');
	}
	QBUILTIN(qb::setsize, g_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// g.velocity = vec * (800 + crandom() * 200);
	t0 = QI(qc::crandom() * 200.0f);
	v0 = vec * (800.0f + QF(t0));
	Ent (g_).set (&qfields::velocity, v0);
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_NOT;
	Ent (g_).set (&qfields::solid, 0.0f);
	// g.avelocity_x = random() * 600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(g_, fld::avelocity_x, 409564, QF(t0));
	// g.avelocity_y = random() * 600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(g_, fld::avelocity_y, 409568, QF(t0));
	// g.avelocity_z = random() * 600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(g_, fld::avelocity_z, 409572, QF(t0));
	// g.think = SUB_Remove;
	Ent (g_).set (&qfields::think, G->SUB_Remove);
	// g.ltime = time;
	Ent (g_).set (&qfields::ltime, G->time);
	// g.nextthink = time + 10 + random() * 10;
	t0 = QI(G->time + 10.0f);
	t1 = QI(qbi::random() * 10.0f);
	t0 = QI(QF(t0) + QF(t1));
	Ent (g_).set (&qfields::nextthink, QF(t0));
	// g.frame = 0;
	Ent (g_).set (&qfields::frame, 0.0f);
	// g.flags = 0;
	Ent (g_).set (&qfields::flags, 0.0f);
	// mg3_shub_gibs = mg3_shub_gibs + 1;
	G->mg3_shub_gibs = G->mg3_shub_gibs + 1.0f;
	// };
}

// vr_mg3_shub.qc:393
void oldnew_finale_4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_finale_4, 6);
	float i, free;
	int p;
	glm::vec3 vec;
	// sound(self, CHAN_VOICE, "boss2/pop2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62010, "boss2/pop2.wav"), 1.0f, G->TRUE_);
	// if(!coop)
	if (!QI(G->coop))
	{
		// entity p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(p.health <= 0)
		if (E(p)->health <= 0.0f)
		{
			// dprint("MG3 Shub: the player is dead, no completion\n");
			QBUILTIN(qb::dprint, QSTR(63135, "MG3 Shub: the player is dead, no completion\n"));
			// oldnew_idle1();
			qc::oldnew_idle1();
			// return;
			return;
		}
		// float i = 0;
	}
	i = 0.0f;
	// while(i < 100)
	for (;;)
	{
		frame.loop (2);
		if (!(i < 100.0f)) break;
		// vector vec = MG3_Shub_SphereDir(i);
		vec = qc::MG3_Shub_SphereDir(i);
		// if(vec_z > 0)
		if (vec.z > 0.0f)
		{
			// MG3_Shub_ThrowGibVec(self.origin + vec * 64 + '0 0 48', vec);
			qc::MG3_Shub_ThrowGibVec((E(G->self)->origin + (vec * 64.0f)) + glm::vec3(0.0f, 0.0f, 48.0f), vec);
		}
		// i++;
		i = i + 1.0f;
	}
	// }
	// float free = self.mg3_shub_free;
	free = E(G->self)->mg3_shub_free;
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// lightstyle(0, "m");
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
	// if(free)
	if (free != 0.0f)
	{
		// return;
		return;
	}
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
	// MG3_ShubEnding();
	qc::MG3_ShubEnding();
	// };
}

// vr_mg3_shub.qc:432
void oldnew_cleanup_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_cleanup_think, 3);
	// if(self.takedamage)
	if (E(G->self)->takedamage != 0.0f)
	{
		// T_Damage(self, self, self, 5000);
		qc::T_Damage(G->self.ofs (), G->self.ofs (), G->self.ofs (), 5000.0f);
		// };
		return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_mg3_shub.qc:441
void oldnew_cleanup_zombies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_cleanup_zombies, 4);
	float t0 = F(86366); // (read before written on a path: the VM's slot)
	float t1;
	int f;
	// entity f = find(world, classname, "monster_zombie");
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53635, "monster_zombie"));
	// while(f && !MG3_SZombie_Is(f))
	for (;;)
	{
		frame.loop (1);
		if (f)
		{
			t0 = !qc::MG3_SZombie_Is(f);
		}
		t0 = QF(f) && t0;
		if (!QI(t0)) break;
		// f = find(f, classname, "monster_zombie");
		f = QBUILTINI(qb::find, f, fld::classname, QSTR(53635, "monster_zombie"));
	}
	// if(f)
	if (f)
	{
		// T_Damage(f, world, world, 500);
		qc::T_Damage(f, G->world.ofs (), G->world.ofs (), 500.0f);
		// self.nextthink = time + 0.2 + random() * 0.5;
		t0 = G->time + 0.200000003f;
		t1 = qbi::random() * 0.5f;
		t0 = t0 + t1;
		game::self ().set (&qfields::nextthink, t0);
		// };
		return;
	}
	// self.nextthink = time + 1.5;
	game::self ().set (&qfields::nextthink, G->time + 1.5f);
	// };
}

// vr_mg3_shub.qc:457
void oldnew_cleanup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_cleanup, 4);
	int f;
	// entity f = find(world, classname, "oldnew_child");
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62059, "oldnew_child"));
	// while(f)
	for (;;)
	{
		frame.loop (1);
		if (!f) break;
		// f.nextthink = time + 0.1;
		Ent (f).set (&qfields::nextthink, G->time + 0.100000001f);
		// f.think = oldnew_cleanup_think;
		Ent (f).set (&qfields::think, G->oldnew_cleanup_think);
		// f = find(f, classname, "oldnew_child");
		f = QBUILTINI(qb::find, f, fld::classname, QSTR(62059, "oldnew_child"));
	}
	// }
	// f = find(world, classname, "oldnew_eye");
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63134, "oldnew_eye"));
	// while(f)
	for (;;)
	{
		frame.loop (1);
		if (!f) break;
		// f.think = oldnew_cleanup_think;
		Ent (f).set (&qfields::think, G->oldnew_cleanup_think);
		// f.nextthink = time + 0.1;
		Ent (f).set (&qfields::nextthink, G->time + 0.100000001f);
		// f = find(f, classname, "oldnew_eye");
		f = QBUILTINI(qb::find, f, fld::classname, QSTR(63134, "oldnew_eye"));
	}
	// }
	// f = spawn();
	f = QBUILTINI(qb::spawn);
	// f.classname = "oldnew_zombie_cleaner";
	Ent (f).set (&qfields::classname, game::Str (QSTR(63136, "oldnew_zombie_cleaner")));
	// f.think = oldnew_cleanup_zombies;
	Ent (f).set (&qfields::think, G->oldnew_cleanup_zombies);
	// f.nextthink = time + 2;
	Ent (f).set (&qfields::nextthink, G->time + 2.0f);
	// };
}

// vr_mg3_shub.qc:480
void MG3_Shub_Wave (int wave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Wave, 2);
	const Ent self = game::self ();
	int otarget;
	// if(wave == "")
	if (QCPP_SEQ(wave, QSTR(53425, "")))
	{
		// return;
		return;
	}
	// string otarget = self.target;
	otarget = self->target.id ();
	// self.target = wave;
	self.set (&qfields::target, game::Str (wave));
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.target = otarget;
	self.set (&qfields::target, game::Str (otarget));
	// mg3_shub_waves = mg3_shub_waves + 1;
	G->mg3_shub_waves = G->mg3_shub_waves + 1.0f;
	// };
}

// vr_mg3_shub.qc:493
void oldnew_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_pain, 3);
	const Ent self = game::self ();
	float change;
	// if(self.mg3_shub_immune)
	if (self->mg3_shub_immune != 0.0f)
	{
		// return;
		return;
	}
	// float change = FALSE;
	change = 0.0f;
	// if(self.mg3_shub_phase == 0)
	if (self->mg3_shub_phase == 0.0f)
	{
		// change = TRUE;
		change = G->TRUE_;
		// self.mg3_shub_phase = 1;
		self.set (&qfields::mg3_shub_phase, 1.0f);
	}
	// if(self.mg3_shub_phase == 1 && self.health < self.max_health * 0.75)
	if (self->mg3_shub_phase == 1.0f && self->health < (self->max_health * 0.75f))
	{
		// change = TRUE;
		change = G->TRUE_;
		// self.mg3_shub_phase = 2;
		self.set (&qfields::mg3_shub_phase, 2.0f);
		// spawn_eye();
		qc::spawn_eye();
		// MG3_Shub_Wave(self.wave1);
		qc::MG3_Shub_Wave(QI(self->wave1.bits ()));
	}
	// if(self.mg3_shub_phase == 2 && self.health < self.max_health * 0.5)
	if (self->mg3_shub_phase == 2.0f && self->health < (self->max_health * 0.5f))
	{
		// change = TRUE;
		change = G->TRUE_;
		// self.mg3_shub_phase = 3;
		self.set (&qfields::mg3_shub_phase, 3.0f);
		// MG3_Shub_Wave(self.wave2);
		qc::MG3_Shub_Wave(QI(self->wave2.bits ()));
	}
	// if(self.mg3_shub_phase == 3 && self.health < self.max_health * 0.25)
	if (self->mg3_shub_phase == 3.0f && self->health < (self->max_health * 0.25f))
	{
		// change = TRUE;
		change = G->TRUE_;
		// self.mg3_shub_phase = 4;
		self.set (&qfields::mg3_shub_phase, 4.0f);
		// MG3_Shub_Wave(self.wave2);
		qc::MG3_Shub_Wave(QI(self->wave2.bits ()));
	}
	// if(change)
	if (change != 0.0f)
	{
		// self.mg3_shub_immune = 1;
		self.set (&qfields::mg3_shub_immune, 1.0f);
		// sound(self, CHAN_VOICE, "owned/mg3/orb/orb_pain.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(63068, "owned/mg3/orb/orb_pain.wav"), 1.0f, G->TRUE_);
		// self.pain_finished = time + 2.1;
		self.set (&qfields::pain_finished, G->time + 2.0999999f);
		// oldnew_thrash1();
		qc::oldnew_thrash1();
	}
	// };
}

// vr_mg3_shub.qc:531
void monster_oldone_new_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_oldone_new_precache, 2);
	// precache_model("progs/oldone.mdl");
	I(OFS_PARM0) = QSTR(62020, "progs/oldone.mdl");
	QCPP_BUILTIN(409816, 1, 19); // precache_model
	// precache_model("owned/mg3/progs/rogue/plasma.mdl");
	I(OFS_PARM0) = QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl");
	QCPP_BUILTIN(409818, 1, 19); // precache_model
	// precache_model("owned/mg3/maps/bmodel/b_splash.bsp");
	I(OFS_PARM0) = QSTR(63133, "owned/mg3/maps/bmodel/b_splash.bsp");
	QCPP_BUILTIN(409820, 1, 19); // precache_model
	// precache_model("owned/mg3/progs/rogue/sphere.mdl");
	I(OFS_PARM0) = QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl");
	QCPP_BUILTIN(409822, 1, 19); // precache_model
	// precache_model("owned/mg3/progs/teleporter_eye.mdl");
	I(OFS_PARM0) = QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl");
	QCPP_BUILTIN(409824, 1, 19); // precache_model
	// precache_model("owned/mg3/progs/diamond.mdl");
	I(OFS_PARM0) = QSTR(63132, "owned/mg3/progs/diamond.mdl");
	QCPP_BUILTIN(409826, 1, 19); // precache_model
	// precache_sound("boss2/death.wav");
	I(OFS_PARM0) = QSTR(62008, "boss2/death.wav");
	QCPP_BUILTIN(409828, 1, 18); // precache_sound
	// precache_sound("boss2/idle.wav");
	I(OFS_PARM0) = QSTR(62021, "boss2/idle.wav");
	QCPP_BUILTIN(409830, 1, 18); // precache_sound
	// precache_sound("boss2/sight.wav");
	I(OFS_PARM0) = QSTR(53662, "boss2/sight.wav");
	QCPP_BUILTIN(409832, 1, 18); // precache_sound
	// precache_sound("boss2/pop2.wav");
	I(OFS_PARM0) = QSTR(62010, "boss2/pop2.wav");
	QCPP_BUILTIN(409834, 1, 18); // precache_sound
	// precache_sound("misc/power.wav");
	I(OFS_PARM0) = QSTR(55499, "misc/power.wav");
	QCPP_BUILTIN(409836, 1, 18); // precache_sound
	// precache_sound("owned/mg3/orb/orb_pain.wav");
	I(OFS_PARM0) = QSTR(63068, "owned/mg3/orb/orb_pain.wav");
	QCPP_BUILTIN(409838, 1, 18); // precache_sound
	// precache_sound("weapons/spike2.wav");
	I(OFS_PARM0) = QSTR(56731, "weapons/spike2.wav");
	QCPP_BUILTIN(409840, 1, 18); // precache_sound
	// precache_sound("weapons/grenade.wav");
	I(OFS_PARM0) = QSTR(56878, "weapons/grenade.wav");
	QCPP_BUILTIN(409842, 1, 18); // precache_sound
	// precache_sound("weapons/lhit.wav");
	I(OFS_PARM0) = QSTR(57012, "weapons/lhit.wav");
	QCPP_BUILTIN(409844, 1, 18); // precache_sound
	// precache_sound("weapons/lstart.wav");
	I(OFS_PARM0) = QSTR(57019, "weapons/lstart.wav");
	QCPP_BUILTIN(409846, 1, 18); // precache_sound
	// MG3_SZombie_Precache();
	QCPP_CALL(409847, 0, qct::MG3_SZombie_Precache);
	// };
}

/*QUAKED monster_oldone_new (1 0 0) (-128 -128 -24) (128 128 256) X X X X X X X Tiny_box
Dawn of the Machine's Shub-Niggurath (needs the owned Dawn of the Machine data, else nothing spawns): 12000 health, killable. She faces you, firing volleys of diamonds, autoguns and, by her phase (her first wound, then under 3/4, 1/2 and 1/4 of her health), lobbed plasma, a sweeping lightning beam, eyes that spiral spheres at you and a seeker eye; she raises shub zombies at the map's info_szombie_spawn. Killed: the final text, then the credits. 'wave1': fired at phase 2; 'wave2': at phases 3 and 4.
*/
// vr_mg3_shub.qc:555
void monster_oldone_new ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_oldone_new, 1);
	const Ent self = game::self ();
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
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
	// if(!VR_Pack_RequireSpawn(MG3_Shub_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_Shub_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		return;
	}
	// monster_oldone_new_precache();
	qc::monster_oldone_new_precache();
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/oldone.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62020, "progs/oldone.mdl"));
	// if(self.spawnflags & 128)
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		// setsize(self, '1 1 -24', '1 1 0');
		QBUILTIN(qb::setsize, G->self, glm::vec3(1.0f, 1.0f, -24.0f), glm::vec3(1.0f, 1.0f, 0.0f));
		// else
		// setsize(self, '-128 -128 -24', '128 128 256');
	}
	else
	{
		QBUILTIN(qb::setsize, G->self, glm::vec3(-128.0f, -128.0f, -24.0f), glm::vec3(128.0f, 128.0f, 256.0f));
		// self.health = 12000;
	}
	self.set (&qfields::health, 12000.0f);
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// self.think = oldnew_idle1;
	self.set (&qfields::think, G->oldnew_idle1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.flags = FL_MONSTER;
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.view_ofs = '0 0 24';
	self.set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.th_pain = oldnew_pain;
	self.set (&qfields::th_pain, G->oldnew_pain);
	// self.th_die = oldnew_finale_1;
	self.set (&qfields::th_die, G->oldnew_finale_1);
	// self.th_walk = SUB_Null;
	self.set (&qfields::th_walk, G->SUB_Null);
	// self.use = monster_use;
	self.set (&qfields::use, G->monster_use);
	// self.th_run = oldnew_walk1;
	self.set (&qfields::th_run, G->oldnew_walk1);
	// self.yaw_speed = 10;
	self.set (&qfields::yaw_speed, 10.0f);
	// self.ideal_yaw = self.angles * '0 1 0';
	self.set (&qfields::ideal_yaw, qdot(self->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// };
}

// vr_mg3_shub.qc:598
void oldnew_spam_think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_spam_think2, 2);
	// MG3_Shub_Blast(self.origin);
	QSETV(OFS_PARM0, E(G->self)->origin);
	QCPP_CALL(409921, 1, qct::MG3_Shub_Blast);
	// T_RadiusDamage(self, self, 100, world);
	I(OFS_PARM0) = G->self.ofs ();
	I(OFS_PARM1) = G->self.ofs ();
	F(OFS_PARM2) = 100.0f;
	I(OFS_PARM3) = G->world.ofs ();
	QCPP_CALL(409926, 4, qct::T_RadiusDamage);
	// mg3_shub_spamblasts = mg3_shub_spamblasts + 1;
	G->mg3_shub_spamblasts = G->mg3_shub_spamblasts + 1.0f;
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(409929, 1, 14); // remove
	// };
}

// vr_mg3_shub.qc:606
void oldnew_spam_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_spam_think, 7);
	const Ent self = game::self ();
	// MG3_Shub_Beam(TE_LIGHTNING1, 0, self.origin, self.origin + '0 0 500');
	qc::MG3_Shub_Beam(G->AID_LAVA_NAILS_, 0.0f, self->origin, self->origin + glm::vec3(0.0f, 0.0f, 500.0f));
	// self.think = oldnew_spam_think2;
	self.set (&qfields::think, G->oldnew_spam_think2);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg3_shub.qc:613
void oldnew_spam_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_spam_touch, 3);
	glm::vec3 v0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		return;
	}
	// if(other == world)
	if (G->other == G->world)
	{
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = '0 1 0' * 360 * random();
		v0 = glm::vec3(0.0f, 360.0f, 0.0f) * qbi::random();
		game::self ().set (&qfields::angles, v0);
		// self.movetype = MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// setmodel(self, "owned/mg3/maps/bmodel/b_splash.bsp");
		QBUILTIN(qb::setmodel, G->self, QSTR(63133, "owned/mg3/maps/bmodel/b_splash.bsp"));
		// self.touch = SUB_Null;
		game::self ().set (&qfields::touch, G->SUB_Null);
		// self.think = oldnew_spam_think;
		game::self ().set (&qfields::think, G->oldnew_spam_think);
		// self.nextthink = time + 2;
		game::self ().set (&qfields::nextthink, G->time + 2.0f);
		// };
		return;
	}
	// else if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self.owner, self, 10);
		qc::T_Damage(G->other.ofs (), QI(E(G->self)->owner.bits ()), G->self.ofs (), 10.0f);
		// mg3_shub_spamhits = mg3_shub_spamhits + 1;
		G->mg3_shub_spamhits = G->mg3_shub_spamhits + 1.0f;
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// };
}

// vr_mg3_shub.qc:637
void oldnew_spam_shot (glm::vec3 offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_spam_shot, 5);
	const Ent self = game::self ();
	float oomph;
	int m;
	glm::vec3 vec, v0;
	// vector vec = self.angles;
	vec = self->angles;
	// vec_y = vec_y + offset_y * 6;
	vec.y = vec.y + (offset.y * 6.0f);
	// makevectors(vec);
	QBUILTIN(qb::makevectors, vec);
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.owner = self.owner;
	Ent (m).set (&qfields::owner, self->owner);
	// m.classname = "spam";
	Ent (m).set (&qfields::classname, game::Str (QSTR(63144, "spam")));
	// VR_AI_Tag(m);
	qc::VR_AI_Tag(m);
	// setmodel(m, "owned/mg3/progs/rogue/plasma.mdl");
	QBUILTIN(qb::setmodel, m, QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl"));
	// setorigin(m, self.origin + '0 0 50' + v_forward * 48);
	QBUILTIN(qb::setorigin, m, (self->origin + glm::vec3(0.0f, 0.0f, 50.0f)) + (G->v_forward * 48.0f));
	// setsize(m, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// m.touch = oldnew_spam_touch;
	Ent (m).set (&qfields::touch, G->oldnew_spam_touch);
	// sound(self, CHAN_WEAPON, "weapons/grenade.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(56878, "weapons/grenade.wav"), 1.0f, G->TRUE_);
	// m.solid = SOLID_BBOX;
	Ent (m).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// m.movetype = MOVETYPE_TOSS;
	Ent (m).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// float oomph = vlen(self.enemy.origin - self.origin) * 0.8;
	oomph = qbi::vlen(E(self->enemy)->origin - self->origin) * 0.800000012f;
	// if(oomph < 200)
	if (oomph < 200.0f)
	{
		// oomph = 200;
		oomph = 200.0f;
	}
	// m.velocity = v_forward * (oomph + 25 * self.count);
	v0 = G->v_forward * (oomph + (25.0f * self->count));
	Ent (m).set (&qfields::velocity, v0);
	// m.velocity_z = 200;
	QSETF(m, fld::velocity_z, 410041, 200.0f);
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// mg3_shub_spam = mg3_shub_spam + 1;
	G->mg3_shub_spam = G->mg3_shub_spam + 1.0f;
	// };
}

// vr_mg3_shub.qc:665
float MG3_Shub_SpamStep (float n)
{
	const FnFrame frame (fnum::MG3_Shub_SpamStep, 2);
	// if(n == 1) return 1;
	if (n == 1.0f)
	{
		return 1.0f;
	}
	// if(n == 2) return -3;
	if (n == 2.0f)
	{
		return -3.0f;
	}
	// if(n == 3) return 2;
	if (n == 3.0f)
	{
		return 2.0f;
	}
	// if(n == 4) return -2;
	if (n == 4.0f)
	{
		return -2.0f;
	}
	// if(n == 5) return 3;
	if (n == 5.0f)
	{
		return 3.0f;
	}
	// if(n == 6) return -1;
	if (n == 6.0f)
	{
		return -1.0f;
	}
	// if(n == 7) return 4;
	if (n == 7.0f)
	{
		return 4.0f;
	}
	// if(n == 8) return 2;
	if (n == 8.0f)
	{
		return 2.0f;
	}
	// if(n == 9) return -1;
	if (n == 9.0f)
	{
		return -1.0f;
	}
	// if(n == 10) return -3;
	if (n == 10.0f)
	{
		return -3.0f;
	}
	// if(n == 11) return 2;
	if (n == 11.0f)
	{
		return 2.0f;
	}
	// if(n == 12) return -4;
	if (n == 12.0f)
	{
		return -4.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_mg3_shub.qc:682
void spammer_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spammer_think, 2);
	const Ent self = game::self ();
	glm::vec3 v0;
	// if(self.owner)
	if (self->owner)
	{
		// self.angles = self.owner.angles;
		v0 = E(self->owner)->angles;
		self.set (&qfields::angles, v0);
	}
	// if(self.count > 12)
	if (self->count > 12.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// oldnew_spam_shot('0 1 0' * MG3_Shub_SpamStep(self.count));
	qc::oldnew_spam_shot(glm::vec3(0.0f, 1.0f, 0.0f) * qc::MG3_Shub_SpamStep(self->count));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg3_shub.qc:695
void spawn_spammer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_spammer, 1);
	const Ent self = game::self ();
	int s;
	// entity s = spawn();
	s = QBUILTINI(qb::spawn);
	// s.classname = "oldnew_child";
	Ent (s).set (&qfields::classname, game::Str (QSTR(62059, "oldnew_child")));
	// setorigin(s, self.origin);
	QBUILTIN(qb::setorigin, s, self->origin);
	// s.think = spammer_think;
	Ent (s).set (&qfields::think, G->spammer_think);
	// s.owner = self;
	Ent (s).set (&qfields::owner, G->self);
	// if(self.enemy)
	if (self->enemy)
	{
		// s.enemy = self.enemy;
		Ent (s).set (&qfields::enemy, self->enemy);
		// else
		// s.enemy = VR_Player();
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		Ent (s).set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// s.nextthink = time + 0.1;
	}
	Ent (s).set (&qfields::nextthink, G->time + 0.100000001f);
	// mg3_shub_spammers = mg3_shub_spammers + 1;
	G->mg3_shub_spammers = G->mg3_shub_spammers + 1.0f;
	// };
}

// vr_mg3_shub.qc:714
void oldnew_swipe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_swipe, 5);
	float a, t1;
	glm::vec3 ang, org;
	// float a = self.count / 50;
	a = E(G->self)->count / 50.0f;
	// a = a * a;
	a = a * a;
	// if(!self.aflag)
	if (!QI(E(G->self)->aflag))
	{
		// a = -60 + a * 180;
		t1 = a * 180.0f;
		a = -60.0f + t1;
		// else
		// a = 60 - a * 180;
	}
	else
	{
		t1 = a * 180.0f;
		a = 60.0f - t1;
		// vector ang = self.angles;
	}
	ang = E(G->self)->angles;
	// ang_y = ang_y + a;
	ang.y = ang.y + a;
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// vector org = self.origin + v_forward * 130;
	org = E(G->self)->origin + (G->v_forward * 130.0f);
	// traceline(org, self.origin + v_forward * 1000, FALSE, self);
	QBUILTIN(qb::traceline, org, E(G->self)->origin + (G->v_forward * 1000.0f), G->cVR_OffHand, G->self);
	// if(trace_ent && (trace_ent.health != 0))
	if (G->trace_ent)
	{
		t1 = E(G->trace_ent)->health != 0.0f;
	}
	if (G->trace_ent.bits () && t1)
	{
		// if(MG3_SZombie_Is(trace_ent))
		t1 = qc::MG3_SZombie_Is(G->trace_ent.ofs ()) != 0.0f;
		if (QI(t1))
		{
			// T_Damage(trace_ent, self.owner, self.owner, 100);
			qc::T_Damage(G->trace_ent.ofs (), QI(E(G->self)->owner.bits ()), QI(E(G->self)->owner.bits ()), 100.0f);
			// else
			// T_Damage(trace_ent, self.owner, self.owner, 25);
		}
		else
		{
			qc::T_Damage(G->trace_ent.ofs (), QI(E(G->self)->owner.bits ()), QI(E(G->self)->owner.bits ()), 25.0f);
			// if(self.count % 2 == 0)
		}
	}
	t1 = qc::mod(E(G->self)->count, 2.0f) == 0.0f;
	if (QI(t1))
	{
		// MG3_Shub_Beam(TE_LIGHTNING3, 0, org, trace_endpos);
		qc::MG3_Shub_Beam(G->QVR_HS_RIGHT_UPPER_HOLSTER_, 0.0f, org, G->trace_endpos);
	}
	// if(self.t_width < time)
	if (E(G->self)->t_width < G->time)
	{
		// sound(self, CHAN_WEAPON, "weapons/lhit.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
		// self.t_width = time + 0.6;
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	// self.count = self.count + 1;
	game::self ().set (&qfields::count, E(G->self)->count + 1.0f);
	// if(self.count > 50)
	if (E(G->self)->count > 50.0f)
	{
		// self.think = SUB_Remove;
		game::self ().set (&qfields::think, G->SUB_Remove);
	}
	// self.nextthink = time + 0.025;
	game::self ().set (&qfields::nextthink, G->time + 0.0250000004f);
	// };
}

// vr_mg3_shub.qc:752
void spawn_swiper ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_swiper, 1);
	const Ent self = game::self ();
	int s;
	// entity s = spawn();
	s = QBUILTINI(qb::spawn);
	// s.classname = "oldnew_child";
	Ent (s).set (&qfields::classname, game::Str (QSTR(62059, "oldnew_child")));
	// s.think = oldnew_swipe;
	Ent (s).set (&qfields::think, G->oldnew_swipe);
	// s.nextthink = time + 0.025;
	Ent (s).set (&qfields::nextthink, G->time + 0.0250000004f);
	// s.count = 0;
	Ent (s).set (&qfields::count, 0.0f);
	// setorigin(s, self.origin);
	QBUILTIN(qb::setorigin, s, self->origin);
	// s.angles = self.angles;
	Ent (s).set (&qfields::angles, self->angles);
	// s.owner = self;
	Ent (s).set (&qfields::owner, G->self);
	// sound(self, CHAN_AUTO, "weapons/lstart.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(57019, "weapons/lstart.wav"), 1.0f, G->TRUE_);
	// s.aflag = self.aflag;
	Ent (s).set (&qfields::aflag, self->aflag);
	// self.aflag = !self.aflag;
	self.set (&qfields::aflag, !self->aflag);
	// mg3_shub_swipers = mg3_shub_swipers + 1;
	G->mg3_shub_swipers = G->mg3_shub_swipers + 1.0f;
	// };
}

// vr_mg3_shub.qc:772
void blast_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::blast_touch, 2);
	float t0;
	// if(other == world)
	if (G->other == G->world)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(other.classname == "sphere")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(63145, "sphere")))
	{
		// return;
		return;
	}
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		return;
	}
	// if(MG3_Shub_Is(other))
	t0 = qc::MG3_Shub_Is(G->other.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E(G->other)->solid == G->TRUE_)
	{
		// return; // trigger field, do nothing
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// T_Damage(other, self, self.owner, 15);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), 15.0f);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_mg3_shub.qc:796
void blast ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::blast, 2);
	float t0;
	int t1 = I(86387); // (read before written on a path: the VM's slot)
	int m;
	glm::vec3 vec, cross, v0;
	// if(MG3_Shub_Is(self.enemy))
	t0 = qc::MG3_Shub_Is(QI(E(G->self)->enemy.bits ())) != 0.0f;
	if (QI(t0))
	{
		// self.enemy = world; // (upstream: "accidentally set itself as its enemy")
		game::self ().set (&qfields::enemy, G->world);
	}
	// if((!self.enemy) || (self.enemy.classname != "player"))
	t0 = QCPP_ENOT(E(G->self)->enemy);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player")));
	}
	if (t0 || QF(t1))
	{
		// self.enemy = VR_Player();
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		game::self ().set (&qfields::enemy, Ent (I(OFS_RETURN)));
	}
	// vector vec = normalize(self.enemy.origin - self.origin);
	vec = qbi::normalize(E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// vector cross = VR_Cross(vec, '0 0 1');
	cross = qc::VR_Cross(vec, glm::vec3(0.0f, 0.0f, 1.0f));
	// vec = normalize(vec + cos(self.count * 15) * 0.5 * self.aflag * cross);
	t0 = qbi::cos(E(G->self)->count * 15.0f) * 0.5f;
	vec = qbi::normalize(vec + ((t0 * E(G->self)->aflag) * cross));
	// self.angles = vectoangles(vec);
	QBUILTIN(qb::vectoangles, vec);
	QSETV3(G->self, fld::angles, 410328, QV(OFS_RETURN));
	// entity m = launch_spike(self.origin + vec * 8, vec);
	m = qc::launch_spike(E(G->self)->origin + (vec * 8.0f), vec);
	// m.touch = blast_touch;
	Ent (m).set (&qfields::touch, G->blast_touch);
	// m.owner = self;
	Ent (m).set (&qfields::owner, G->self);
	// setmodel(m, "owned/mg3/progs/rogue/sphere.mdl");
	QBUILTIN(qb::setmodel, m, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
	// sound(self, CHAN_WEAPON, "weapons/spike2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	// setsize(m, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// m.velocity = vec * 500;
	Ent (m).set (&qfields::velocity, vec * 500.0f);
	// m.avelocity = '300 300 300' * crandom();
	v0 = glm::vec3(300.0f, 300.0f, 300.0f) * qc::crandom();
	QSETV3(m, fld::avelocity_x, 410358, v0);
	// mg3_shub_blasts = mg3_shub_blasts + 1;
	G->mg3_shub_blasts = G->mg3_shub_blasts + 1.0f;
	// self.nextthink = time + 0.2;
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
	// self.count = self.count + 1;
	game::self ().set (&qfields::count, E(G->self)->count + 1.0f);
	// if(self.count > 72)
	if (E(G->self)->count > 72.0f)
	{
		// T_Damage(self, world, world, 500);
		qc::T_Damage(G->self.ofs (), G->world.ofs (), G->world.ofs (), 500.0f);
	}
	// };
}

// vr_mg3_shub.qc:824
void eye_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eye_die, 2);
	const Ent self = game::self ();
	// MG3_Shub_Blast(self.origin);
	QSETV(OFS_PARM0, self->origin);
	QCPP_CALL(410378, 1, qct::MG3_Shub_Blast);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(410380, 1, 14); // remove
	// };
}

// vr_mg3_shub.qc:830
void tdeath_boss_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tdeath_boss_touch, 3);
	int t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		return;
	}
	// if((other.classname == "player") || MG3_Shub_Is(other))
	t0 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		F(OFS_RETURN) = qc::MG3_Shub_Is(G->other.ofs ());
	}
	if (QF(t0) || F(OFS_RETURN))
	{
		// if(other.invincible_finished > time)
		if (E(G->other)->invincible_finished > G->time)
		{
			// self.classname = "teledeath2";
			game::self ().set (&qfields::classname, game::Str (QSTR(56630, "teledeath2")));
		}
		// if(self.owner.classname != "player")
		if (QI(QCPP_SNE(E(E(G->self)->owner)->classname, QSTR(53483, "player"))))
		{
			// T_Damage(self.owner, self, self, 50000);
			qc::T_Damage(QI(E(G->self)->owner.bits ()), G->self.ofs (), G->self.ofs (), 50000.0f);
			// return;
			return;
		}
		// if(other.health)
	}
	if (E(G->other)->health != 0.0f)
	{
		// T_Damage(other, self, self, 50000);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 50000.0f);
	}
	// };
}

// vr_mg3_shub.qc:850
void spawn_boss_tdeath (glm::vec3 org, int death_owner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_boss_tdeath, 1);
	int death;
	// entity death = spawn();
	death = QBUILTINI(qb::spawn);
	// death.classname = "teledeath";
	Ent (death).set (&qfields::classname, game::Str (QSTR(56628, "teledeath")));
	// death.movetype = MOVETYPE_NONE;
	Ent (death).set (&qfields::movetype, 0.0f);
	// death.solid = SOLID_TRIGGER;
	Ent (death).set (&qfields::solid, G->TRUE_);
	// death.angles = '0 0 0';
	Ent (death).set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// setsize(death, death_owner.mins - '1 1 1', death_owner.maxs + '1 1 1');
	QBUILTIN(qb::setsize, death, E(death_owner)->mins - glm::vec3(1.0f, 1.0f, 1.0f), E(death_owner)->maxs + glm::vec3(1.0f, 1.0f, 1.0f));
	// setorigin(death, org);
	QBUILTIN(qb::setorigin, death, org);
	// death.touch = tdeath_boss_touch;
	Ent (death).set (&qfields::touch, G->tdeath_boss_touch);
	// death.nextthink = time + 0.2;
	Ent (death).set (&qfields::nextthink, G->time + 0.200000003f);
	// death.think = SUB_Remove;
	Ent (death).set (&qfields::think, G->SUB_Remove);
	// death.owner = death_owner;
	Ent (death).set (&qfields::owner, Ent (death_owner));
	// force_retouch = 2; // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// };
}

// vr_mg3_shub.qc:867
int MG3_Shub_TurretEye (glm::vec3 org, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_TurretEye, 1);
	const Ent self = game::self ();
	int e;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = "oldnew_child";
	Ent (e).set (&qfields::classname, game::Str (QSTR(62059, "oldnew_child")));
	// setorigin(e, org);
	QBUILTIN(qb::setorigin, e, org);
	// setmodel(e, "owned/mg3/progs/teleporter_eye.mdl");
	QBUILTIN(qb::setmodel, e, QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl"));
	// e.solid = SOLID_SLIDEBOX;
	Ent (e).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// e.th_die = eye_die;
	Ent (e).set (&qfields::th_die, G->eye_die);
	// e.th_run = blast;
	Ent (e).set (&qfields::th_run, G->blast);
	// e.movetype = MOVETYPE_STEP;
	Ent (e).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// e.flags = FL_MONSTER | FL_FLY;
	Ent (e).set (&qfields::flags, 33.0f);
	// setsize(e, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, e, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// spawn_boss_tdeath(org, e);
	qc::spawn_boss_tdeath(org, e);
	// e.health = 120;
	Ent (e).set (&qfields::health, 120.0f);
	// e.max_health = 120;
	Ent (e).set (&qfields::max_health, 120.0f);
	// e.takedamage = DAMAGE_AIM;
	Ent (e).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// MG3_Shub_CountMonster();
	qc::MG3_Shub_CountMonster();
	// e.owner = self;
	Ent (e).set (&qfields::owner, G->self);
	// e.angles = self.angles;
	Ent (e).set (&qfields::angles, self->angles);
	// spawn_tfog(org);
	qc::spawn_tfog(org);
	// e.aflag = side;
	Ent (e).set (&qfields::aflag, side);
	// e.count = 0;
	Ent (e).set (&qfields::count, 0.0f);
	// e.think = blast;
	Ent (e).set (&qfields::think, G->blast);
	// e.nextthink = time + 2;
	Ent (e).set (&qfields::nextthink, G->time + 2.0f);
	// return e;
	return e;
}

// vr_mg3_shub.qc:894
void spawn_blaster ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_blaster, 2);
	const Ent self = game::self ();
	glm::vec3 v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// MG3_Shub_TurretEye(self.origin + v_right * 300 + v_up * 80 + v_forward * 200, 1);
	v0 = self->origin + (G->v_right * 300.0f);
	v0 = v0 + (G->v_up * 80.0f);
	qc::MG3_Shub_TurretEye(v0 + (G->v_forward * 200.0f), 1.0f);
	// MG3_Shub_TurretEye(self.origin - v_right * 300 + v_up * 80 + v_forward * 200, -1);
	v0 = self->origin - (G->v_right * 300.0f);
	v0 = v0 + (G->v_up * 80.0f);
	qc::MG3_Shub_TurretEye(v0 + (G->v_forward * 200.0f), -1.0f);
	// mg3_shub_blasters = mg3_shub_blasters + 1;
	G->mg3_shub_blasters = G->mg3_shub_blasters + 1.0f;
	// };
}

// vr_mg3_shub.qc:902
void spawn_vortex ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_vortex, 2);
	const Ent self = game::self ();
	float side, ternary;
	int v;
	glm::vec3 v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// float side = self.ammo_cells ? 1 : -1;
	if (self->ammo_cells != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	side = ternary;
	// entity v = MG3_Shub_TurretEye(self.origin + v_right * side * 300 + v_up * 80 + v_forward * 200, side);
	v0 = self->origin + ((G->v_right * side) * 300.0f);
	v0 = v0 + (G->v_up * 80.0f);
	v = qc::MG3_Shub_TurretEye(v0 + (G->v_forward * 200.0f), side);
	// v.enemy = self.enemy;
	Ent (v).set (&qfields::enemy, self->enemy);
	// self.ammo_cells = 1 - self.ammo_cells;
	self.set (&qfields::ammo_cells, 1.0f - self->ammo_cells);
	// mg3_shub_vortices = mg3_shub_vortices + 1;
	G->mg3_shub_vortices = G->mg3_shub_vortices + 1.0f;
	// };
}

// vr_mg3_shub.qc:916
void eye_chase ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eye_chase, 2);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v, v0, v1;
	// self.speed = vlen(self.velocity);
	F(OFS_RETURN) = qbi::vlen(self->velocity);
	self.set (&qfields::speed, F(OFS_RETURN));
	// if(self.speed < 300)
	if (self->speed < 300.0f)
	{
		// self.speed = self.speed + 10;
		self.set (&qfields::speed, self->speed + 10.0f);
	}
	// vector v = normalize(self.enemy.origin - self.origin);
	v = qbi::normalize(E(self->enemy)->origin - self->origin);
	// self.velocity = v * 0.3 + normalize(self.velocity) * 0.7;
	v0 = v * 0.300000012f;
	v1 = qbi::normalize(self->velocity) * 0.699999988f;
	self.set (&qfields::velocity, v0 + v1);
	// if(self.origin_z < self.enemy.origin_z + 32)
	if (self->origin.z < (E(self->enemy)->origin.z + 32.0f))
	{
		// self.velocity_z = 0;
		QSETF(G->self, fld::velocity_z, 410581, 0.0f);
		// self.velocity = normalize(self.velocity);
		QSETV(OFS_RETURN, qbi::normalize(self->velocity));
		self.set (&qfields::velocity, QV(OFS_RETURN));
	}
	// self.angles = vectoangles(self.velocity);
	QBUILTIN(qb::vectoangles, self->velocity);
	self.set (&qfields::angles, QV(OFS_RETURN));
	// self.velocity = self.velocity * self.speed;
	v0 = self->velocity * self->speed;
	self.set (&qfields::velocity, v0);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if(self.count % 2 == 0)
	t0 = QI(qc::mod(self->count, 2.0f) == 0.0f);
	if (t0)
	{
		// self.effects = self.effects | EF_MUZZLEFLASH;
		self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
		// sound(self, CHAN_VOICE, "misc/power.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55499, "misc/power.wav"), 1.0f, G->TRUE_);
	}
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// };
}

// vr_mg3_shub.qc:941
void eye_pain (int attacker, float take)
{
	const FnFrame frame (fnum::eye_pain, 6);
	const Ent self = game::self ();
	glm::vec3 v, v0;
	// vector v = self.origin - attacker.origin;
	v = self->origin - E(attacker)->origin;
	// v_z = 0;
	v.z = 0.0f;
	// v = normalize(v) * 0.8 + '0 0 0.2';
	v0 = qbi::normalize(v) * 0.800000012f;
	v = v0 + glm::vec3(0.0f, 0.0f, 0.200000003f);
	// self.velocity = self.velocity + v * take * 10;
	self.set (&qfields::velocity, self->velocity + ((v * take) * 10.0f));
	// };
}

// vr_mg3_shub.qc:949
void eye_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eye_touch, 2);
	// if(other == world)
	if (G->other == G->world)
	{
		// return;
		return;
	}
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin(G->TRUE_, 0.0f);
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// T_Damage(other, self, self.owner, 500);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), 500.0f);
	}
	// VR_Proj_End();
	qc::VR_Proj_End();
	// };
}

// vr_mg3_shub.qc:961
int MG3_Shub_SeekerEye (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_SeekerEye, 1);
	int e;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = "oldnew_eye";
	Ent (e).set (&qfields::classname, game::Str (QSTR(63134, "oldnew_eye")));
	// spawn_tfog(org);
	qc::spawn_tfog(org);
	// setorigin(e, org);
	QBUILTIN(qb::setorigin, e, org);
	// setmodel(e, "owned/mg3/progs/teleporter_eye.mdl");
	QBUILTIN(qb::setmodel, e, QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl"));
	// setsize(e, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, e, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// e.solid = SOLID_SLIDEBOX;
	Ent (e).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// e.movetype = MOVETYPE_FLY;
	Ent (e).set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// VR_Proj_Mark(e); // (a projectile: it meets corpses, gibs, knocked-down bodies: weapons.qc)
	qc::VR_Proj_Mark(e);
	// e.takedamage = DAMAGE_AIM;
	Ent (e).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// e.think = eye_chase;
	Ent (e).set (&qfields::think, G->eye_chase);
	// e.th_run = eye_chase;
	Ent (e).set (&qfields::th_run, G->eye_chase);
	// e.nextthink = time + 0.1;
	Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
	// e.th_pain = eye_pain;
	Ent (e).set (&qfields::th_pain, G->eye_pain);
	// e.owner = self;
	Ent (e).set (&qfields::owner, G->self);
	// e.speed = 100;
	Ent (e).set (&qfields::speed, 100.0f);
	// e.health = 300;
	Ent (e).set (&qfields::health, 300.0f);
	// e.max_health = 300;
	Ent (e).set (&qfields::max_health, 300.0f);
	// e.th_die = eye_die;
	Ent (e).set (&qfields::th_die, G->eye_die);
	// e.touch = eye_touch;
	Ent (e).set (&qfields::touch, G->eye_touch);
	// e.enemy = VR_Player();
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	Ent (e).set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// return e;
	return e;
}

// vr_mg3_shub.qc:987
void spawn_eye ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_eye, 3);
	const Ent self = game::self ();
	// MG3_Shub_SeekerEye(self.origin + '0 0 300');
	qc::MG3_Shub_SeekerEye(self->origin + glm::vec3(0.0f, 0.0f, 300.0f));
	// mg3_shub_eyes = mg3_shub_eyes + 1;
	G->mg3_shub_eyes = G->mg3_shub_eyes + 1.0f;
	// };
}

// vr_mg3_shub.qc:996
void sphere_mis_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_mis_touch, 3);
	int t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		return;
	}
	// if(MG3_Shub_IsChild(other) || MG3_SZombie_Is(other))
	t0 = QI(qc::MG3_Shub_IsChild(G->other.ofs ()));
	if (!(QF(t0) != 0.0f))
	{
		F(OFS_RETURN) = qc::MG3_SZombie_Is(G->other.ofs ());
	}
	if (QF(t0) || F(OFS_RETURN))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E(G->other)->solid == G->TRUE_)
	{
		// return; // trigger field, do nothing
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// T_Damage(other, self, self.owner, 18);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), 18.0f);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_mg3_shub.qc:1019
void actual_sphere ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::actual_sphere, 2);
	const Ent self = game::self ();
	float i;
	int m;
	glm::vec3 vec, org, vec2, v0, v1;
	// if(!self.enemy)
	if (!self->enemy)
	{
		// self.enemy = VR_Player();
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// vector vec = v_forward;
	vec = G->v_forward;
	// float i = 0;
	i = 0.0f;
	// while(i < 100)
	for (;;)
	{
		frame.loop (2);
		if (!(i < 100.0f)) break;
		// vector org = MG3_Shub_SphereDir(i);
		org = qc::MG3_Shub_SphereDir(i);
		// vector vec2 = vec * 0.65 + normalize(org) * 0.35;
		v0 = vec * 0.649999976f;
		v1 = qbi::normalize(org) * 0.349999994f;
		vec2 = v0 + v1;
		// entity m = launch_spike(self.origin + '0 0 32' + org * 32, vec2);
		m = qc::launch_spike((self->origin + glm::vec3(0.0f, 0.0f, 32.0f)) + (org * 32.0f), vec2);
		// m.owner = self.owner;
		Ent (m).set (&qfields::owner, self->owner);
		// m.touch = sphere_mis_touch;
		Ent (m).set (&qfields::touch, G->sphere_mis_touch);
		// m.velocity = vec2 * 800;
		Ent (m).set (&qfields::velocity, vec2 * 800.0f);
		// m.dmg = 18;
		Ent (m).set (&qfields::dmg, 18.0f);
		// setmodel(m, "owned/mg3/progs/rogue/sphere.mdl");
		QBUILTIN(qb::setmodel, m, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
		// setsize(m, '0 0 0', '0 0 0');
		QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
		// i++;
		i = i + 1.0f;
	}
	// }
	// mg3_shub_spheres = mg3_shub_spheres + 1;
	G->mg3_shub_spheres = G->mg3_shub_spheres + 1.0f;
	// self.count = self.count - 1;
	self.set (&qfields::count, self->count - 1.0f);
	// if(self.count > 0)
	if (self->count > 0.0f)
	{
		// self.nextthink = time + 0.8;
		self.set (&qfields::nextthink, G->time + 0.800000012f);
		// if(self.aflag)
		if (self->aflag != 0.0f)
		{
			// self.angles = self.angles + '0 20 0';
			self.set (&qfields::angles, self->angles + glm::vec3(0.0f, 20.0f, 0.0f));
			// else
			goto s410826;
		}
		// self.angles = self.angles - '0 20 0';
		self.set (&qfields::angles, self->angles - glm::vec3(0.0f, 20.0f, 0.0f));
		// };
		return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
s410826:
}

// vr_mg3_shub.qc:1054
void spawn_sphere_manager (float max_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_sphere_manager, 1);
	const Ent self = game::self ();
	int m, t1;
	glm::vec3 vec;
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.classname = "oldnew_spheres";
	Ent (m).set (&qfields::classname, game::Str (QSTR(63152, "oldnew_spheres")));
	// setorigin(m, self.origin);
	QBUILTIN(qb::setorigin, m, self->origin);
	// m.owner = self;
	Ent (m).set (&qfields::owner, G->self);
	// if(!self.enemy)
	if (!self->enemy)
	{
		// self.enemy = VR_Player();
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	}
	// vector vec = self.enemy.origin - self.origin;
	vec = E(self->enemy)->origin - self->origin;
	// vec_z = 0;
	vec.z = 0.0f;
	// vec = normalize(vec);
	vec = qbi::normalize(vec);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// m.aflag = (MG3_FlatDot(v_right, VR_Cross(vec, '0 0 1')) > 1);
	QSETV(OFS_RETURN, qc::VR_Cross(vec, glm::vec3(0.0f, 0.0f, 1.0f)));
	t1 = QI(qc::MG3_FlatDot(G->v_right, QV(OFS_RETURN)) > 1.0f);
	Ent (m).set (&qfields::aflag, QF(t1));
	// m.angles = vectoangles(vec);
	QBUILTIN(qb::vectoangles, vec);
	Ent (m).set (&qfields::angles, QV(OFS_RETURN));
	// m.count = max;
	Ent (m).set (&qfields::count, max_);
	// m.think = actual_sphere;
	Ent (m).set (&qfields::think, G->actual_sphere);
	// m.nextthink = time + 0.1;
	Ent (m).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg3_shub.qc:1075
void sphere_chunk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_chunk, 7);
	const Ent self = game::self ();
	float t1 = F(77512); // (read before written on a path: the VM's slot)
	float t3 = F(86388); // (read before written on a path: the VM's slot)
	float y, x;
	int m, t0;
	glm::vec3 attack, exclude1, exclude2, v0;
	// vector attack = self.enemy.origin - self.origin;
	attack = E(self->enemy)->origin - self->origin;
	// attack_z = 0;
	attack.z = 0.0f;
	// attack = normalize(attack);
	attack = qbi::normalize(attack);
	// self.angles = vectoangles(attack);
	QBUILTIN(qb::vectoangles, attack);
	self.set (&qfields::angles, QV(OFS_RETURN));
	// makevectors(self.angles + '0 22.5 0');
	QBUILTIN(qb::makevectors, self->angles + glm::vec3(0.0f, 22.5f, 0.0f));
	// vector exclude1 = v_forward;
	exclude1 = G->v_forward;
	// makevectors(self.angles - '0 22.5 0');
	QBUILTIN(qb::makevectors, self->angles - glm::vec3(0.0f, 22.5f, 0.0f));
	// vector exclude2 = v_forward;
	exclude2 = G->v_forward;
	// sound(self, CHAN_WEAPON, "weapons/spike2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	// float y = -1;
	y = -1.0f;
	// while(y < 1)
	for (;;)
	{
		frame.loop (2);
		if (!(y < 1.0f)) break;
		// float x = 0;
		x = 0.0f;
		// while(x < 45)
		for (;;)
		{
			frame.loop (2);
			if (!(x < 45.0f)) break;
			// makevectors(self.angles + '0 1 0' * x * 8);
			QBUILTIN(qb::makevectors, self->angles + ((glm::vec3(0.0f, 1.0f, 0.0f) * x) * 8.0f));
			// if((MG3_FlatDot(v_forward, attack) > 0.5) &&
			t0 = QI(qc::MG3_FlatDot(G->v_forward, attack) > 0.5f);
			if (t0)
			{
				// !((MG3_FlatDot(v_forward, exclude1) > 0.985) || (MG3_FlatDot(v_forward, exclude2) > 0.985)))
				t1 = qc::MG3_FlatDot(G->v_forward, exclude1) > 0.985000014f;
				if (!QI(t1))
				{
					t3 = qc::MG3_FlatDot(G->v_forward, exclude2) > 0.985000014f;
				}
				t1 = !(t1 || t3);
			}
			if (QF(t0) && t1)
			{
				// entity m = launch_spike(self.origin + v_forward * 64 + v_up * y * 16 + '0 0 8', v_forward * 200);
				v0 = self->origin + (G->v_forward * 64.0f);
				v0 = (v0 + ((G->v_up * y) * 16.0f)) + glm::vec3(0.0f, 0.0f, 8.0f);
				m = qc::launch_spike(v0, G->v_forward * 200.0f);
				// m.owner = self.owner;
				t1 = QF(QCPP_ADDRESS(m, fld::owner, 410943));
				QCPP_STOREP(QI(t1), self->owner);
				// m.touch = sphere_mis_touch;
				Ent (m).set (&qfields::touch, G->sphere_mis_touch);
				// setmodel(m, "owned/mg3/progs/diamond.mdl");
				QBUILTIN(qb::setmodel, m, QSTR(63132, "owned/mg3/progs/diamond.mdl"));
				// setsize(m, '0 0 0', '0 0 0');
				QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
				// m.velocity = normalize(m.velocity) * 400;
				v0 = qbi::normalize(E(m)->velocity) * 400.0f;
				Ent (m).set (&qfields::velocity, v0);
				// m.avelocity = '0 0 -100';
				QSETV3(m, fld::avelocity_x, 410959, glm::vec3(0.0f, 0.0f, -100.0f));
			}
			// x++;
			x = x + 1.0f;
		}
		// }
		// self.angles_y = self.angles_y + 4;
		t1 = QF(QCPP_ADDRESS(G->self, fld::angles_y, 410965));
		QCPP_STOREP(QI(t1), QI(self->angles.y + 4.0f));
		// y++;
		y = y + 1.0f;
	}
	// }
	// mg3_shub_chunks = mg3_shub_chunks + 1;
	G->mg3_shub_chunks = G->mg3_shub_chunks + 1.0f;
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// if(self.count > self.cnt)
	if (self->count > self->cnt)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// };
}

// vr_mg3_shub.qc:1118
void spawn_sphere_chunk_manager (float max_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_sphere_chunk_manager, 1);
	const Ent self = game::self ();
	int m;
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.classname = "oldnew_chunks";
	Ent (m).set (&qfields::classname, game::Str (QSTR(63160, "oldnew_chunks")));
	// setorigin(m, self.origin);
	QBUILTIN(qb::setorigin, m, self->origin);
	// m.aflag = 1;
	Ent (m).set (&qfields::aflag, 1.0f);
	// m.owner = self;
	Ent (m).set (&qfields::owner, G->self);
	// m.wait = 22.5;
	Ent (m).set (&qfields::wait, 22.5f);
	// m.delay = 0.8;
	Ent (m).set (&qfields::delay, 0.800000012f);
	// m.angles = self.angles;
	Ent (m).set (&qfields::angles, self->angles);
	// m.count = 0;
	Ent (m).set (&qfields::count, 0.0f);
	// m.cnt = max;
	Ent (m).set (&qfields::cnt, max_);
	// if(self.enemy)
	if (self->enemy)
	{
		// m.enemy = self.enemy;
		Ent (m).set (&qfields::enemy, self->enemy);
		// else
		// m.enemy = VR_Player();
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		Ent (m).set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// m.think = sphere_chunk;
	}
	Ent (m).set (&qfields::think, G->sphere_chunk);
	// m.nextthink = time + 0.1;
	Ent (m).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg3_shub.qc:1142
void auto_gun (glm::vec3 org, float a)
{
	QCPP_VM ();
	const FnFrame frame (fnum::auto_gun, 4);
	float t0;
	int p, m;
	glm::vec3 vec, v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// vector vec = normalize(p.origin - org);
	vec = qbi::normalize(E(p)->origin - org);
	// if(a != 0)
	if (a != 0.0f)
	{
		// vec = VR_Cross(vec, '0 0 1') * a + vec * (1 - fabs(a));
		v0 = qc::VR_Cross(vec, glm::vec3(0.0f, 0.0f, 1.0f)) * a;
		t0 = 1.0f - qbi::fabs(a);
		vec = v0 + (vec * t0);
	}
	// entity m = launch_spike(org, vec);
	m = qc::launch_spike(org, vec);
	// m.owner = self;
	Ent (m).set (&qfields::owner, G->self);
	// m.touch = sphere_mis_touch;
	Ent (m).set (&qfields::touch, G->sphere_mis_touch);
	// if(a == 0)
	if (a == 0.0f)
	{
		// m.velocity = vec * 600;
		Ent (m).set (&qfields::velocity, vec * 600.0f);
		// else
		// m.velocity = vec * 800;
	}
	else
	{
		Ent (m).set (&qfields::velocity, vec * 800.0f);
		// setmodel(m, "owned/mg3/progs/rogue/sphere.mdl");
	}
	QBUILTIN(qb::setmodel, m, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
	// setsize(m, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// mg3_shub_autogun = mg3_shub_autogun + 1;
	G->mg3_shub_autogun = G->mg3_shub_autogun + 1.0f;
	// };
}

// vr_mg3_shub.qc:1160
void oldnew_autogun_check (float b, float a, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_autogun_check, 3);
	const Ent self = game::self ();
	// if(self.mg3_shub_immune)
	if (self->mg3_shub_immune != 0.0f)
	{
		// return;
		return;
	}
	// if(c > self.mg3_shub_phase + 2)
	if (c > (self->mg3_shub_phase + 2.0f))
	{
		// return;
		return;
	}
	// if(skill == 0)
	if (G->skill == 0.0f)
	{
		// return;
		return;
	}
	// if(c > skill + 1)
	if (c > (G->skill + 1.0f))
	{
		// return;
		return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// sound(self, CHAN_WEAPON, "weapons/spike2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(56731, "weapons/spike2.wav"), 1.0f, G->TRUE_);
	// auto_gun(self.origin + '0 0 80' + v_right * b * 64, a);
	qc::auto_gun((self->origin + glm::vec3(0.0f, 0.0f, 80.0f)) + ((G->v_right * b) * 64.0f), a);
	// };
}

// vr_mg3_shub.qc:1177
void MG3_Shub_GrenadeHit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_GrenadeHit, 4);
	float dmg;
	// float dmg = VR_WpnDmg(self.owner, cvarh_vr_dmg_grenade, 120);
	dmg = qc::VR_WpnDmg(QI(E(G->self)->owner.bits ()), G->cvarh_vr_dmg_grenade, 120.0f);
	// T_Damage(other, self, self.owner, dmg);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), dmg);
	// T_RadiusDamage(self, self.owner, dmg, other);
	qc::T_RadiusDamage(G->self.ofs (), QI(E(G->self)->owner.bits ()), dmg, G->other.ofs ());
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
}

/*QUAKED monster_shub_eye (1 0 0) (-32 -32 -24) (32 32 64)
One of Dawn of the Machine's Shub's eyes (needs the owned Dawn of the Machine data, else nothing spawns): it hangs where it is and after 2 s spirals 72 spheres at you (15 each), then bursts. 120 health.
*/
// vr_mg3_shub.qc:1195
void monster_shub_eye ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shub_eye, 1);
	float t0;
	int e;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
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
	// if(!VR_Pack_RequireSpawn(MG3_Shub_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_Shub_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		return;
	}
	// monster_oldone_new_precache();
	qc::monster_oldone_new_precache();
	// entity e = self;
	e = G->self.ofs ();
	// e.classname = "oldnew_child";
	Ent (e).set (&qfields::classname, game::Str (QSTR(62059, "oldnew_child")));
	// setmodel(e, "owned/mg3/progs/teleporter_eye.mdl");
	QBUILTIN(qb::setmodel, e, QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl"));
	// e.solid = SOLID_SLIDEBOX;
	Ent (e).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// e.th_die = eye_die;
	Ent (e).set (&qfields::th_die, G->eye_die);
	// e.th_run = blast;
	Ent (e).set (&qfields::th_run, G->blast);
	// e.movetype = MOVETYPE_STEP;
	Ent (e).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// e.flags = FL_MONSTER | FL_FLY;
	Ent (e).set (&qfields::flags, 33.0f);
	// setsize(e, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, e, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// e.health = 120;
	Ent (e).set (&qfields::health, 120.0f);
	// e.max_health = 120;
	Ent (e).set (&qfields::max_health, 120.0f);
	// e.takedamage = DAMAGE_AIM;
	Ent (e).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// e.aflag = 1;
	Ent (e).set (&qfields::aflag, 1.0f);
	// e.count = 0;
	Ent (e).set (&qfields::count, 0.0f);
	// e.think = blast;
	Ent (e).set (&qfields::think, G->blast);
	// e.nextthink = time + 2;
	Ent (e).set (&qfields::nextthink, G->time + 2.0f);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// };
}

/*QUAKED monster_shub_seeker (1 0 0) (-32 -32 -24) (32 32 64)
Dawn of the Machine's Shub's seeker eye (needs the owned Dawn of the Machine data, else nothing spawns): it chases you, faster and faster (up to 300), and its touch does 500. 300 health; not counted.
*/
// vr_mg3_shub.qc:1228
void monster_shub_seeker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shub_seeker, 2);
	float t0;
	int e;
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_Shub_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_Shub_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		return;
	}
	// monster_oldone_new_precache();
	qc::monster_oldone_new_precache();
	// entity e = self;
	e = G->self.ofs ();
	// e.classname = "oldnew_eye";
	Ent (e).set (&qfields::classname, game::Str (QSTR(63134, "oldnew_eye")));
	// setmodel(e, "owned/mg3/progs/teleporter_eye.mdl");
	QBUILTIN(qb::setmodel, e, QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl"));
	// setsize(e, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, e, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// e.solid = SOLID_SLIDEBOX;
	Ent (e).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// e.movetype = MOVETYPE_FLY;
	Ent (e).set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// e.takedamage = DAMAGE_AIM;
	Ent (e).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// e.think = eye_chase;
	Ent (e).set (&qfields::think, G->eye_chase);
	// e.th_run = eye_chase;
	Ent (e).set (&qfields::th_run, G->eye_chase);
	// e.nextthink = time + 0.1;
	Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
	// e.th_pain = eye_pain;
	Ent (e).set (&qfields::th_pain, G->eye_pain);
	// e.speed = 100;
	Ent (e).set (&qfields::speed, 100.0f);
	// e.health = 300;
	Ent (e).set (&qfields::health, 300.0f);
	// e.max_health = 300;
	Ent (e).set (&qfields::max_health, 300.0f);
	// e.th_die = eye_die;
	Ent (e).set (&qfields::th_die, G->eye_die);
	// e.touch = eye_touch;
	Ent (e).set (&qfields::touch, G->eye_touch);
	// e.enemy = VR_Player();
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	Ent (e).set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// };
}

// vr_mg3_shub.qc:1258
glm::vec3 MG3_Shub_SphereDir (float index)
{
	const FnFrame frame (fnum::MG3_Shub_SphereDir, 1);
	// switch(index)
	goto s411335;
	// case 0: return '0.056 0.13 -0.99';
s411235:
	frame.loop (1);
	return glm::vec3(0.0560000017f, 0.129999995f, -0.99000001f);
	// case 1: return '0.141 0.0 0.99';
s411236:
	frame.loop (1);
	return glm::vec3(0.141000003f, 0.0f, 0.99000001f);
	// case 2: return '-0.179 -0.164 0.97';
s411237:
	frame.loop (1);
	return glm::vec3(-0.179000005f, -0.164000005f, 0.970000029f);
	// case 3: return '0.027 0.311 0.95';
s411238:
	frame.loop (1);
	return glm::vec3(0.0270000007f, 0.31099999f, 0.949999988f);
	// case 4: return '0.224 -0.292 0.93';
s411239:
	frame.loop (1);
	return glm::vec3(0.224000007f, -0.291999996f, 0.930000007f);
	// case 5: return '-0.408 0.072 0.91';
s411240:
	frame.loop (1);
	return glm::vec3(-0.407999992f, 0.0719999969f, 0.910000026f);
	// case 6: return '0.385 0.245 0.89';
s411241:
	frame.loop (1);
	return glm::vec3(0.38499999f, 0.245000005f, 0.889999986f);
	// case 7: return '-0.128 -0.476 0.87';
s411242:
	frame.loop (1);
	return glm::vec3(-0.128000006f, -0.476000011f, 0.870000005f);
	// case 8: return '-0.243 0.467 0.85';
s411243:
	frame.loop (1);
	return glm::vec3(-0.243000001f, 0.467000008f, 0.850000024f);
	// case 9: return '0.524 -0.191 0.83';
s411244:
	frame.loop (1);
	return glm::vec3(0.523999989f, -0.191f, 0.829999983f);
	// case 10: return '-0.542 -0.224 0.81';
s411245:
	frame.loop (1);
	return glm::vec3(-0.541999996f, -0.224000007f, 0.810000002f);
	// case 11: return '0.26 0.555 0.79';
s411246:
	frame.loop (1);
	return glm::vec3(0.25999999f, 0.555000007f, 0.790000021f);
	// case 12: return '0.191 -0.609 0.77';
s411247:
	frame.loop (1);
	return glm::vec3(0.191f, -0.609000027f, 0.769999981f);
	// case 13: return '-0.572 0.332 0.75';
s411248:
	frame.loop (1);
	return glm::vec3(-0.572000027f, 0.331999987f, 0.75f);
	// case 14: return '0.668 0.147 0.73';
s411249:
	frame.loop (1);
	return glm::vec3(0.667999983f, 0.147f, 0.730000019f);
	// case 15: return '-0.405 -0.576 0.71';
s411250:
	frame.loop (1);
	return glm::vec3(-0.405000001f, -0.575999975f, 0.709999979f);
	// case 16: return '-0.093 0.718 0.69';
s411251:
	frame.loop (1);
	return glm::vec3(-0.0930000022f, 0.717999995f, 0.689999998f);
	// case 17: return '0.568 -0.478 0.67';
s411252:
	frame.loop (1);
	return glm::vec3(0.568000019f, -0.477999985f, 0.670000017f);
	// case 18: return '-0.759 -0.031 0.65';
s411253:
	frame.loop (1);
	return glm::vec3(-0.759000003f, -0.0309999995f, 0.649999976f);
	// case 19: return '-0.222 -0.1 -0.97'; // (upstream's "oops")
s411254:
	frame.loop (1);
	return glm::vec3(-0.222000003f, -0.100000001f, -0.970000029f);
	// case 20: return '0.55 0.548 0.63';
s411255:
	frame.loop (1);
	return glm::vec3(0.550000012f, 0.547999978f, 0.629999995f);
	// case 21: return '-0.037 -0.791 0.61';
s411256:
	frame.loop (1);
	return glm::vec3(-0.0370000005f, -0.791000009f, 0.610000014f);
	// case 22: return '-0.517 0.62 0.59';
s411257:
	frame.loop (1);
	return glm::vec3(-0.51700002f, 0.620000005f, 0.589999974f);
	// case 23: return '0.814 -0.11 0.57';
s411258:
	frame.loop (1);
	return glm::vec3(0.81400001f, -0.109999999f, 0.569999993f);
	// case 24: return '-0.686 -0.477 0.55';
s411259:
	frame.loop (1);
	return glm::vec3(-0.68599999f, -0.476999998f, 0.550000012f);
	// case 25: return '0.186 0.827 0.53';
s411260:
	frame.loop (1);
	return glm::vec3(0.186000004f, 0.827000022f, 0.529999971f);
	// case 26: return '0.428 -0.746 0.51';
s411261:
	frame.loop (1);
	return glm::vec3(0.428000003f, -0.745999992f, 0.50999999f);
	// case 27: return '-0.83 0.265 0.49';
s411262:
	frame.loop (1);
	return glm::vec3(-0.829999983f, 0.264999986f, 0.49000001f);
	// case 28: return '0.801 0.37 0.47';
s411263:
	frame.loop (1);
	return glm::vec3(0.800999999f, 0.370000005f, 0.469999999f);
	// case 29: return '-0.345 -0.824 0.45';
s411264:
	frame.loop (1);
	return glm::vec3(-0.344999999f, -0.824000001f, 0.449999988f);
	// case 30: return '-0.306 0.85 0.43';
s411265:
	frame.loop (1);
	return glm::vec3(-0.305999994f, 0.850000024f, 0.430000007f);
	// case 31: return '0.807 -0.424 0.41';
s411266:
	frame.loop (1);
	return glm::vec3(0.806999981f, -0.423999995f, 0.409999996f);
	// case 32: return '-0.89 -0.235 0.39';
s411267:
	frame.loop (1);
	return glm::vec3(-0.889999986f, -0.234999999f, 0.389999986f);
	// case 33: return '0.502 0.781 0.37';
s411268:
	frame.loop (1);
	return glm::vec3(0.501999974f, 0.781000018f, 0.370000005f);
	// case 34: return '0.159 -0.923 0.35';
s411269:
	frame.loop (1);
	return glm::vec3(0.158999994f, -0.922999978f, 0.349999994f);
	// case 35: return '-0.746 0.578 0.33';
s411270:
	frame.loop (1);
	return glm::vec3(-0.745999992f, 0.578000009f, 0.330000013f);
	// case 36: return '0.947 0.078 0.31';
s411271:
	frame.loop (1);
	return glm::vec3(0.947000027f, 0.0780000016f, 0.310000002f);
	// case 37: return '-0.65 -0.703 0.29';
s411272:
	frame.loop (1);
	return glm::vec3(-0.649999976f, -0.703000009f, 0.289999992f);
	// case 38: return '0.005 0.963 0.27';
s411273:
	frame.loop (1);
	return glm::vec3(0.00499999989f, 0.963f, 0.270000011f);
	// case 39: return '0.651 -0.717 0.25';
s411274:
	frame.loop (1);
	return glm::vec3(0.651000023f, -0.717000008f, 0.25f);
	// case 40: return '-0.969 0.09 0.23';
s411275:
	frame.loop (1);
	return glm::vec3(-0.968999982f, 0.0900000036f, 0.230000004f);
	// case 41: return '0.779 0.591 0.21';
s411276:
	frame.loop (1);
	return glm::vec3(0.778999984f, 0.591000021f, 0.209999993f);
	// case 42: return '-0.176 -0.966 0.19';
s411277:
	frame.loop (1);
	return glm::vec3(-0.175999999f, -0.966000021f, 0.189999998f);
	// case 43: return '-0.525 0.834 0.17';
s411278:
	frame.loop (1);
	return glm::vec3(-0.524999976f, 0.833999991f, 0.170000002f);
	// case 44: return '0.954 -0.26 0.15';
s411279:
	frame.loop (1);
	return glm::vec3(0.953999996f, -0.25999999f, 0.150000006f);
	// case 45: return '-0.882 -0.453 0.13';
s411280:
	frame.loop (1);
	return glm::vec3(-0.882000029f, -0.453000009f, 0.129999995f);
	// case 46: return '0.346 0.932 0.11';
s411281:
	frame.loop (1);
	return glm::vec3(0.345999986f, 0.931999981f, 0.109999999f);
	// case 47: return '0.376 -0.922 0.09';
s411282:
	frame.loop (1);
	return glm::vec3(0.375999987f, -0.921999991f, 0.0900000036f);
	// case 48: return '-0.901 0.427 0.07';
s411283:
	frame.loop (1);
	return glm::vec3(-0.901000023f, 0.426999986f, 0.0700000003f);
	// case 49: return '0.954 0.294 0.05';
s411284:
	frame.loop (1);
	return glm::vec3(0.953999996f, 0.294f, 0.0500000007f);
	// case 50: return '-0.505 -0.862 0.03';
s411285:
	frame.loop (1);
	return glm::vec3(-0.504999995f, -0.861999989f, 0.0299999993f);
	// case 51: return '-0.21 0.978 0.01';
s411286:
	frame.loop (1);
	return glm::vec3(-0.209999993f, 0.977999985f, 0.00999999978f);
	// case 52: return '0.815 -0.579 -0.01';
s411287:
	frame.loop (1);
	return glm::vec3(0.814999998f, -0.578999996f, -0.00999999978f);
	// case 53: return '-0.992 -0.124 -0.03';
s411288:
	frame.loop (1);
	return glm::vec3(-0.991999984f, -0.123999998f, -0.0299999993f);
	// case 54: return '0.647 0.761 -0.05';
s411289:
	frame.loop (1);
	return glm::vec3(0.647000015f, 0.760999978f, -0.0500000007f);
	// case 55: return '0.036 -0.997 -0.07';
s411290:
	frame.loop (1);
	return glm::vec3(0.0359999985f, -0.996999979f, -0.0700000003f);
	// case 56: return '-0.699 0.709 -0.09';
s411291:
	frame.loop (1);
	return glm::vec3(-0.699000001f, 0.708999991f, -0.0900000036f);
	// case 57: return '0.993 -0.051 -0.11';
s411292:
	frame.loop (1);
	return glm::vec3(0.992999971f, -0.050999999f, -0.109999999f);
	// case 58: return '-0.764 -0.632 -0.13';
s411293:
	frame.loop (1);
	return glm::vec3(-0.763999999f, -0.632000029f, -0.129999995f);
	// case 59: return '0.137 0.979 -0.15';
s411294:
	frame.loop (1);
	return glm::vec3(0.136999995f, 0.978999972f, -0.150000006f);
	// case 60: return '0.559 -0.812 -0.17';
s411295:
	frame.loop (1);
	return glm::vec3(0.559000015f, -0.811999977f, -0.170000002f);
	// case 61: return '-0.957 0.22 -0.19';
s411296:
	frame.loop (1);
	return glm::vec3(-0.957000017f, 0.219999999f, -0.189999998f);
	// case 62: return '0.851 0.482 -0.21';
s411297:
	frame.loop (1);
	return glm::vec3(0.851000011f, 0.481999993f, -0.209999993f);
	// case 63: return '-0.3 -0.926 -0.23';
s411298:
	frame.loop (1);
	return glm::vec3(-0.300000012f, -0.925999999f, -0.230000004f);
	// case 64: return '-0.402 0.881 -0.25';
s411299:
	frame.loop (1);
	return glm::vec3(-0.40200001f, 0.880999982f, -0.25f);
	// case 65: return '0.886 -0.376 -0.27';
s411300:
	frame.loop (1);
	return glm::vec3(0.885999978f, -0.375999987f, -0.270000011f);
	// case 66: return '-0.902 -0.32 -0.29';
s411301:
	frame.loop (1);
	return glm::vec3(-0.90200001f, -0.319999993f, -0.289999992f);
	// case 67: return '0.446 0.839 -0.31';
s411302:
	frame.loop (1);
	return glm::vec3(0.44600001f, 0.838999987f, -0.310000002f);
	// case 68: return '0.236 -0.914 -0.33';
s411303:
	frame.loop (1);
	return glm::vec3(0.236000001f, -0.913999975f, -0.330000013f);
	// case 69: return '-0.785 0.51 -0.35';
s411304:
	frame.loop (1);
	return glm::vec3(-0.785000026f, 0.50999999f, -0.349999994f);
	// case 70: return '0.916 0.153 -0.37';
s411305:
	frame.loop (1);
	return glm::vec3(0.916000009f, 0.152999997f, -0.370000005f);
	// case 71: return '-0.567 -0.725 -0.39';
s411306:
	frame.loop (1);
	return glm::vec3(-0.566999972f, -0.725000024f, -0.389999986f);
	// case 72: return '-0.071 0.909 -0.41';
s411307:
	frame.loop (1);
	return glm::vec3(-0.0710000023f, 0.908999979f, -0.409999996f);
	// case 73: return '0.66 -0.616 -0.43';
s411308:
	frame.loop (1);
	return glm::vec3(0.660000026f, -0.615999997f, -0.430000007f);
	// case 74: return '-0.893 0.009 -0.45';
s411309:
	frame.loop (1);
	return glm::vec3(-0.893000007f, 0.00899999961f, -0.449999988f);
	// case 75: return '0.657 0.599 -0.47';
s411310:
	frame.loop (1);
	return glm::vec3(0.657000005f, 0.598999977f, -0.469999999f);
	// case 76: return '-0.085 -0.868 -0.49';
s411311:
	frame.loop (1);
	return glm::vec3(-0.0850000009f, -0.867999971f, -0.49000001f);
	// case 77: return '-0.517 0.688 -0.51';
s411312:
	frame.loop (1);
	return glm::vec3(-0.51700002f, 0.688000023f, -0.50999999f);
	// case 78: return '0.834 -0.156 -0.53';
s411313:
	frame.loop (1);
	return glm::vec3(0.833999991f, -0.156000003f, -0.529999971f);
	// case 79: return '-0.709 -0.441 -0.55';
s411314:
	frame.loop (1);
	return glm::vec3(-0.708999991f, -0.441000015f, -0.550000012f);
	// case 80: return '0.221 0.791 -0.57';
s411315:
	frame.loop (1);
	return glm::vec3(0.221000001f, 0.791000009f, -0.569999993f);
	// case 81: return '0.365 -0.72 -0.59';
s411316:
	frame.loop (1);
	return glm::vec3(0.36500001f, -0.720000029f, -0.589999974f);
	// case 82: return '-0.742 0.279 -0.61';
s411317:
	frame.loop (1);
	return glm::vec3(-0.741999984f, 0.279000014f, -0.610000014f);
	// case 83: return '0.721 0.289 -0.63';
s411318:
	frame.loop (1);
	return glm::vec3(0.721000016f, 0.289000005f, -0.629999995f);
	// case 84: return '-0.329 -0.685 -0.65';
s411319:
	frame.loop (1);
	return glm::vec3(-0.328999996f, -0.685000002f, -0.649999976f);
	// case 85: return '-0.215 0.71 -0.67';
s411320:
	frame.loop (1);
	return glm::vec3(-0.215000004f, 0.709999979f, -0.670000017f);
	// case 86: return '0.623 -0.369 -0.69';
s411321:
	frame.loop (1);
	return glm::vec3(0.623000026f, -0.368999988f, -0.689999998f);
	// case 87: return '-0.689 -0.144 -0.71';
s411322:
	frame.loop (1);
	return glm::vec3(-0.68900001f, -0.143999994f, -0.709999979f);
	// case 88: return '0.399 0.555 -0.73';
s411323:
	frame.loop (1);
	return glm::vec3(0.398999989f, 0.555000007f, -0.730000019f);
	// case 89: return '0.079 -0.657 -0.75';
s411324:
	frame.loop (1);
	return glm::vec3(0.0790000036f, -0.657000005f, -0.75f);
	// case 90: return '-0.484 0.416 -0.77';
s411325:
	frame.loop (1);
	return glm::vec3(-0.483999997f, 0.416000009f, -0.769999981f);
	// case 91: return '0.613 0.019 -0.79';
s411326:
	frame.loop (1);
	return glm::vec3(0.612999976f, 0.0189999994f, -0.790000021f);
	// case 92: return '-0.42 -0.41 -0.81';
s411327:
	frame.loop (1);
	return glm::vec3(-0.419999987f, -0.409999996f, -0.810000002f);
	// case 93: return '0.031 0.557 -0.83';
s411328:
	frame.loop (1);
	return glm::vec3(0.0309999995f, 0.556999981f, -0.829999983f);
	// case 94: return '0.334 -0.408 -0.85';
s411329:
	frame.loop (1);
	return glm::vec3(0.333999991f, -0.407999992f, -0.850000024f);
	// case 95: return '-0.488 0.071 -0.87';
s411330:
	frame.loop (1);
	return glm::vec3(-0.488000005f, 0.0710000023f, -0.870000005f);
	// case 96: return '0.377 0.257 -0.89';
s411331:
	frame.loop (1);
	return glm::vec3(0.377000004f, 0.256999999f, -0.889999986f);
	// case 97: return '-0.095 -0.404 -0.91';
s411332:
	frame.loop (1);
	return glm::vec3(-0.0949999988f, -0.404000014f, -0.910000026f);
	// case 98: return '-0.18 0.321 -0.93';
s411333:
	frame.loop (1);
	return glm::vec3(-0.180000007f, 0.32100001f, -0.930000007f);
	// case 99: return '0.297 -0.098 -0.95';
s411334:
	frame.loop (1);
	return glm::vec3(0.296999991f, -0.0979999974f, -0.949999988f);
	// switch(index)
s411335:
	if (!(index != 0.0f)) goto s411235;
	if (index == 1.0f) goto s411236;
	if (index == 2.0f) goto s411237;
	if (index == 3.0f) goto s411238;
	if (index == 4.0f) goto s411239;
	if (index == 5.0f) goto s411240;
	if (index == 6.0f) goto s411241;
	if (index == 7.0f) goto s411242;
	if (index == 8.0f) goto s411243;
	if (index == 9.0f) goto s411244;
	if (index == 10.0f) goto s411245;
	if (index == 11.0f) goto s411246;
	if (index == 12.0f) goto s411247;
	if (index == 13.0f) goto s411248;
	if (index == 14.0f) goto s411249;
	if (index == 15.0f) goto s411250;
	if (index == 16.0f) goto s411251;
	if (index == 17.0f) goto s411252;
	if (index == 18.0f) goto s411253;
	if (index == 19.0f) goto s411254;
	if (index == 20.0f) goto s411255;
	if (index == 21.0f) goto s411256;
	if (index == 22.0f) goto s411257;
	if (index == 23.0f) goto s411258;
	if (index == 24.0f) goto s411259;
	if (index == 25.0f) goto s411260;
	if (index == 26.0f) goto s411261;
	if (index == 27.0f) goto s411262;
	if (index == 28.0f) goto s411263;
	if (index == 29.0f) goto s411264;
	if (index == 30.0f) goto s411265;
	if (index == 31.0f) goto s411266;
	if (index == 32.0f) goto s411267;
	if (index == 33.0f) goto s411268;
	if (index == 34.0f) goto s411269;
	if (index == 35.0f) goto s411270;
	if (index == 36.0f) goto s411271;
	if (index == 37.0f) goto s411272;
	if (index == 38.0f) goto s411273;
	if (index == 39.0f) goto s411274;
	if (index == 40.0f) goto s411275;
	if (index == 41.0f) goto s411276;
	if (index == 42.0f) goto s411277;
	if (index == 43.0f) goto s411278;
	if (index == 44.0f) goto s411279;
	if (index == 45.0f) goto s411280;
	if (index == 46.0f) goto s411281;
	if (index == 47.0f) goto s411282;
	if (index == 48.0f) goto s411283;
	if (index == 49.0f) goto s411284;
	if (index == 50.0f) goto s411285;
	if (index == 51.0f) goto s411286;
	if (index == 52.0f) goto s411287;
	if (index == 53.0f) goto s411288;
	if (index == 54.0f) goto s411289;
	if (index == 55.0f) goto s411290;
	if (index == 56.0f) goto s411291;
	if (index == 57.0f) goto s411292;
	if (index == 58.0f) goto s411293;
	if (index == 59.0f) goto s411294;
	if (index == 60.0f) goto s411295;
	if (index == 61.0f) goto s411296;
	if (index == 62.0f) goto s411297;
	if (index == 63.0f) goto s411298;
	if (index == 64.0f) goto s411299;
	if (index == 65.0f) goto s411300;
	if (index == 66.0f) goto s411301;
	if (index == 67.0f) goto s411302;
	if (index == 68.0f) goto s411303;
	if (index == 69.0f) goto s411304;
	if (index == 70.0f) goto s411305;
	if (index == 71.0f) goto s411306;
	if (index == 72.0f) goto s411307;
	if (index == 73.0f) goto s411308;
	if (index == 74.0f) goto s411309;
	if (index == 75.0f) goto s411310;
	if (index == 76.0f) goto s411311;
	if (index == 77.0f) goto s411312;
	if (index == 78.0f) goto s411313;
	if (index == 79.0f) goto s411314;
	if (index == 80.0f) goto s411315;
	if (index == 81.0f) goto s411316;
	if (index == 82.0f) goto s411317;
	if (index == 83.0f) goto s411318;
	if (index == 84.0f) goto s411319;
	if (index == 85.0f) goto s411320;
	if (index == 86.0f) goto s411321;
	if (index == 87.0f) goto s411322;
	if (index == 88.0f) goto s411323;
	if (index == 89.0f) goto s411324;
	if (index == 90.0f) goto s411325;
	if (index == 91.0f) goto s411326;
	if (index == 92.0f) goto s411327;
	if (index == 93.0f) goto s411328;
	if (index == 94.0f) goto s411329;
	if (index == 95.0f) goto s411330;
	if (index == 96.0f) goto s411331;
	if (index == 97.0f) goto s411332;
	if (index == 98.0f) goto s411333;
	if (index == 99.0f) goto s411334;
	// return '0 0 0';
	return glm::vec3(0.0f, 0.0f, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Shub_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Shub_Available ();
}
void MG3_Shub_Is ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Shub_Is (I(OFS_PARM0));
}
void MG3_Shub_IsChild ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Shub_IsChild (I(OFS_PARM0));
}
void MG3_SZombie_Is ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_SZombie_Is (I(OFS_PARM0));
}
void MG3_FlatDot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_FlatDot (QV(OFS_PARM0), QV(OFS_PARM1));
}
void MG3_Shub_Beam ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Shub_Beam (F(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
	QCPP_DONEG();
}
void MG3_Shub_Blast ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Shub_Blast (QV(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Shub_CountMonster ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Shub_CountMonster ();
	QCPP_DONEG();
}
void oldnew_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle1 ();
	QCPP_DONEG();
}
void oldnew_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle2 ();
	QCPP_DONEG();
}
void oldnew_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle3 ();
	QCPP_DONEG();
}
void oldnew_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle4 ();
	QCPP_DONEG();
}
void oldnew_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle5 ();
	QCPP_DONEG();
}
void oldnew_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle6 ();
	QCPP_DONEG();
}
void oldnew_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle7 ();
	QCPP_DONEG();
}
void oldnew_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle8 ();
	QCPP_DONEG();
}
void oldnew_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle9 ();
	QCPP_DONEG();
}
void oldnew_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle10 ();
	QCPP_DONEG();
}
void oldnew_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle11 ();
	QCPP_DONEG();
}
void oldnew_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle12 ();
	QCPP_DONEG();
}
void oldnew_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle13 ();
	QCPP_DONEG();
}
void oldnew_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle14 ();
	QCPP_DONEG();
}
void oldnew_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle15 ();
	QCPP_DONEG();
}
void oldnew_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle16 ();
	QCPP_DONEG();
}
void oldnew_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle17 ();
	QCPP_DONEG();
}
void oldnew_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle18 ();
	QCPP_DONEG();
}
void oldnew_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle19 ();
	QCPP_DONEG();
}
void oldnew_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle20 ();
	QCPP_DONEG();
}
void oldnew_idle21 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle21 ();
	QCPP_DONEG();
}
void oldnew_idle22 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle22 ();
	QCPP_DONEG();
}
void oldnew_idle23 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle23 ();
	QCPP_DONEG();
}
void oldnew_idle24 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle24 ();
	QCPP_DONEG();
}
void oldnew_idle25 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle25 ();
	QCPP_DONEG();
}
void oldnew_idle26 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle26 ();
	QCPP_DONEG();
}
void oldnew_idle27 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle27 ();
	QCPP_DONEG();
}
void oldnew_idle28 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle28 ();
	QCPP_DONEG();
}
void oldnew_idle29 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle29 ();
	QCPP_DONEG();
}
void oldnew_idle30 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle30 ();
	QCPP_DONEG();
}
void oldnew_idle31 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle31 ();
	QCPP_DONEG();
}
void oldnew_idle32 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle32 ();
	QCPP_DONEG();
}
void oldnew_idle33 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle33 ();
	QCPP_DONEG();
}
void oldnew_idle34 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle34 ();
	QCPP_DONEG();
}
void oldnew_idle35 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle35 ();
	QCPP_DONEG();
}
void oldnew_idle36 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle36 ();
	QCPP_DONEG();
}
void oldnew_idle37 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle37 ();
	QCPP_DONEG();
}
void oldnew_idle38 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle38 ();
	QCPP_DONEG();
}
void oldnew_idle39 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle39 ();
	QCPP_DONEG();
}
void oldnew_idle40 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle40 ();
	QCPP_DONEG();
}
void oldnew_idle41 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle41 ();
	QCPP_DONEG();
}
void oldnew_idle42 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle42 ();
	QCPP_DONEG();
}
void oldnew_idle43 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle43 ();
	QCPP_DONEG();
}
void oldnew_idle44 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle44 ();
	QCPP_DONEG();
}
void oldnew_idle45 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle45 ();
	QCPP_DONEG();
}
void oldnew_idle46 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_idle46 ();
	QCPP_DONEG();
}
void oldnew_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk1 ();
	QCPP_DONEG();
}
void oldnew_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk2 ();
	QCPP_DONEG();
}
void oldnew_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk3 ();
	QCPP_DONEG();
}
void oldnew_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk4 ();
	QCPP_DONEG();
}
void oldnew_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk5 ();
	QCPP_DONEG();
}
void oldnew_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk6 ();
	QCPP_DONEG();
}
void oldnew_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk7 ();
	QCPP_DONEG();
}
void oldnew_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk8 ();
	QCPP_DONEG();
}
void oldnew_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk9 ();
	QCPP_DONEG();
}
void oldnew_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk10 ();
	QCPP_DONEG();
}
void oldnew_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk11 ();
	QCPP_DONEG();
}
void oldnew_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk12 ();
	QCPP_DONEG();
}
void oldnew_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk13 ();
	QCPP_DONEG();
}
void oldnew_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk14 ();
	QCPP_DONEG();
}
void oldnew_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk15 ();
	QCPP_DONEG();
}
void oldnew_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk16 ();
	QCPP_DONEG();
}
void oldnew_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk17 ();
	QCPP_DONEG();
}
void oldnew_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk18 ();
	QCPP_DONEG();
}
void oldnew_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk19 ();
	QCPP_DONEG();
}
void oldnew_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk20 ();
	QCPP_DONEG();
}
void oldnew_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk21 ();
	QCPP_DONEG();
}
void oldnew_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk22 ();
	QCPP_DONEG();
}
void oldnew_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk23 ();
	QCPP_DONEG();
}
void oldnew_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk24 ();
	QCPP_DONEG();
}
void oldnew_walk25 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk25 ();
	QCPP_DONEG();
}
void oldnew_walk26 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk26 ();
	QCPP_DONEG();
}
void oldnew_walk27 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk27 ();
	QCPP_DONEG();
}
void oldnew_walk28 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk28 ();
	QCPP_DONEG();
}
void oldnew_walk29 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk29 ();
	QCPP_DONEG();
}
void oldnew_walk30 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk30 ();
	QCPP_DONEG();
}
void oldnew_walk31 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk31 ();
	QCPP_DONEG();
}
void oldnew_walk32 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk32 ();
	QCPP_DONEG();
}
void oldnew_walk33 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk33 ();
	QCPP_DONEG();
}
void oldnew_walk34 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk34 ();
	QCPP_DONEG();
}
void oldnew_walk35 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk35 ();
	QCPP_DONEG();
}
void oldnew_walk36 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk36 ();
	QCPP_DONEG();
}
void oldnew_walk37 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk37 ();
	QCPP_DONEG();
}
void oldnew_walk38 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk38 ();
	QCPP_DONEG();
}
void oldnew_walk39 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk39 ();
	QCPP_DONEG();
}
void oldnew_walk40 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk40 ();
	QCPP_DONEG();
}
void oldnew_walk41 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk41 ();
	QCPP_DONEG();
}
void oldnew_walk42 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk42 ();
	QCPP_DONEG();
}
void oldnew_walk43 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk43 ();
	QCPP_DONEG();
}
void oldnew_walk44 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk44 ();
	QCPP_DONEG();
}
void oldnew_walk45 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk45 ();
	QCPP_DONEG();
}
void oldnew_walk46 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_walk46 ();
	QCPP_DONEG();
}
void oldnew_attack ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_attack ();
	QCPP_DONEG();
}
void oldnew_thrash1 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash1 ();
	QCPP_DONEG();
}
void oldnew_thrash2 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash2 ();
	QCPP_DONEG();
}
void oldnew_thrash3 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash3 ();
	QCPP_DONEG();
}
void oldnew_thrash4 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash4 ();
	QCPP_DONEG();
}
void oldnew_thrash5 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash5 ();
	QCPP_DONEG();
}
void oldnew_thrash6 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash6 ();
	QCPP_DONEG();
}
void oldnew_thrash7 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash7 ();
	QCPP_DONEG();
}
void oldnew_thrash8 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash8 ();
	QCPP_DONEG();
}
void oldnew_thrash9 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash9 ();
	QCPP_DONEG();
}
void oldnew_thrash10 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash10 ();
	QCPP_DONEG();
}
void oldnew_thrash11 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash11 ();
	QCPP_DONEG();
}
void oldnew_thrash12 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash12 ();
	QCPP_DONEG();
}
void oldnew_thrash13 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash13 ();
	QCPP_DONEG();
}
void oldnew_thrash14 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash14 ();
	QCPP_DONEG();
}
void oldnew_thrash15 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_thrash15 ();
	QCPP_DONEG();
}
void oldnew_death1 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death1 ();
	QCPP_DONEG();
}
void oldnew_death2 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death2 ();
	QCPP_DONEG();
}
void oldnew_death3 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death3 ();
	QCPP_DONEG();
}
void oldnew_death4 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death4 ();
	QCPP_DONEG();
}
void oldnew_death5 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death5 ();
	QCPP_DONEG();
}
void oldnew_death6 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death6 ();
	QCPP_DONEG();
}
void oldnew_death7 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death7 ();
	QCPP_DONEG();
}
void oldnew_death8 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death8 ();
	QCPP_DONEG();
}
void oldnew_death9 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death9 ();
	QCPP_DONEG();
}
void oldnew_death10 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death10 ();
	QCPP_DONEG();
}
void oldnew_death11 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death11 ();
	QCPP_DONEG();
}
void oldnew_death12 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death12 ();
	QCPP_DONEG();
}
void oldnew_death13 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death13 ();
	QCPP_DONEG();
}
void oldnew_death14 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death14 ();
	QCPP_DONEG();
}
void oldnew_death15 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death15 ();
	QCPP_DONEG();
}
void oldnew_death16 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death16 ();
	QCPP_DONEG();
}
void oldnew_death17 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death17 ();
	QCPP_DONEG();
}
void oldnew_death18 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death18 ();
	QCPP_DONEG();
}
void oldnew_death19 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death19 ();
	QCPP_DONEG();
}
void oldnew_death20 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_death20 ();
	QCPP_DONEG();
}
void oldnew_finale_1 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_finale_1 ();
	QCPP_DONEG();
}
void MG3_Shub_ThrowGibVec ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Shub_ThrowGibVec (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void oldnew_finale_4 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_finale_4 ();
	QCPP_DONEG();
}
void oldnew_cleanup_think ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_cleanup_think ();
	QCPP_DONEG();
}
void oldnew_cleanup_zombies ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_cleanup_zombies ();
	QCPP_DONEG();
}
void oldnew_cleanup ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_cleanup ();
	QCPP_DONEG();
}
void MG3_Shub_Wave ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Shub_Wave (I(OFS_PARM0));
	QCPP_DONEG();
}
void oldnew_pain ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void monster_oldone_new_precache ()
{
	float *const qg = qcvm->globals;
	qc::monster_oldone_new_precache ();
	QCPP_DONEG();
}
void monster_oldone_new ()
{
	float *const qg = qcvm->globals;
	qc::monster_oldone_new ();
	QCPP_DONEG();
}
void oldnew_spam_think2 ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_spam_think2 ();
	QCPP_DONEG();
}
void oldnew_spam_think ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_spam_think ();
	QCPP_DONEG();
}
void oldnew_spam_touch ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_spam_touch ();
	QCPP_DONEG();
}
void oldnew_spam_shot ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_spam_shot (QV(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Shub_SpamStep ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Shub_SpamStep (F(OFS_PARM0));
}
void spammer_think ()
{
	float *const qg = qcvm->globals;
	qc::spammer_think ();
	QCPP_DONEG();
}
void spawn_spammer ()
{
	float *const qg = qcvm->globals;
	qc::spawn_spammer ();
	QCPP_DONEG();
}
void oldnew_swipe ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_swipe ();
	QCPP_DONEG();
}
void spawn_swiper ()
{
	float *const qg = qcvm->globals;
	qc::spawn_swiper ();
	QCPP_DONEG();
}
void blast_touch ()
{
	float *const qg = qcvm->globals;
	qc::blast_touch ();
	QCPP_DONEG();
}
void blast ()
{
	float *const qg = qcvm->globals;
	qc::blast ();
	QCPP_DONEG();
}
void eye_die ()
{
	float *const qg = qcvm->globals;
	qc::eye_die ();
	QCPP_DONEG();
}
void tdeath_boss_touch ()
{
	float *const qg = qcvm->globals;
	qc::tdeath_boss_touch ();
	QCPP_DONEG();
}
void spawn_boss_tdeath ()
{
	float *const qg = qcvm->globals;
	qc::spawn_boss_tdeath (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void MG3_Shub_TurretEye ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_Shub_TurretEye (QV(OFS_PARM0), F(OFS_PARM1));
}
void spawn_blaster ()
{
	float *const qg = qcvm->globals;
	qc::spawn_blaster ();
	QCPP_DONEG();
}
void spawn_vortex ()
{
	float *const qg = qcvm->globals;
	qc::spawn_vortex ();
	QCPP_DONEG();
}
void eye_chase ()
{
	float *const qg = qcvm->globals;
	qc::eye_chase ();
	QCPP_DONEG();
}
void eye_pain ()
{
	float *const qg = qcvm->globals;
	qc::eye_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void eye_touch ()
{
	float *const qg = qcvm->globals;
	qc::eye_touch ();
	QCPP_DONEG();
}
void MG3_Shub_SeekerEye ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_Shub_SeekerEye (QV(OFS_PARM0));
}
void spawn_eye ()
{
	float *const qg = qcvm->globals;
	qc::spawn_eye ();
	QCPP_DONEG();
}
void sphere_mis_touch ()
{
	float *const qg = qcvm->globals;
	qc::sphere_mis_touch ();
	QCPP_DONEG();
}
void actual_sphere ()
{
	float *const qg = qcvm->globals;
	qc::actual_sphere ();
	QCPP_DONEG();
}
void spawn_sphere_manager ()
{
	float *const qg = qcvm->globals;
	qc::spawn_sphere_manager (F(OFS_PARM0));
	QCPP_DONEG();
}
void sphere_chunk ()
{
	float *const qg = qcvm->globals;
	qc::sphere_chunk ();
	QCPP_DONEG();
}
void spawn_sphere_chunk_manager ()
{
	float *const qg = qcvm->globals;
	qc::spawn_sphere_chunk_manager (F(OFS_PARM0));
	QCPP_DONEG();
}
void auto_gun ()
{
	float *const qg = qcvm->globals;
	qc::auto_gun (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void oldnew_autogun_check ()
{
	float *const qg = qcvm->globals;
	qc::oldnew_autogun_check (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void MG3_Shub_GrenadeHit ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Shub_GrenadeHit ();
	QCPP_DONEG();
}
void monster_shub_eye ()
{
	float *const qg = qcvm->globals;
	qc::monster_shub_eye ();
	QCPP_DONEG();
}
void monster_shub_seeker ()
{
	float *const qg = qcvm->globals;
	qc::monster_shub_seeker ();
	QCPP_DONEG();
}
void MG3_Shub_SphereDir ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::MG3_Shub_SphereDir (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
} // namespace qct
