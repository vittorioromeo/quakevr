// cu_m_zombie.cpp -- the game code of QuakeC's copper/cu_m_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_zombie.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int cu_customflags = 4335;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int touch = 42;
constexpr int cu_lifetime_finished = 4342;
constexpr int cu_th_die = 4287;
constexpr int enemy = 75;
constexpr int goalentity = 88;
constexpr int ideal_yaw = 85;
constexpr int cu_oldenemy = 4289;
constexpr int cu_th_stand = 4281;
constexpr int cu_th_run = 4283;
constexpr int solid = 9;
constexpr int health = 48;
constexpr int cu_think1 = 4329;
constexpr int cu_th_walk = 4282;
constexpr int spawnflags = 89;
constexpr int think = 44;
constexpr int cu_dmgtime = 4336;
constexpr int cu_pain_finished = 4291;
constexpr int flags = 76;
constexpr int cu_cnt = 4334;
constexpr int movetype = 8;
constexpr int deadflag = 61;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int cu_type = 4339;
constexpr int deathtype = 495;
constexpr int use = 43;
constexpr int frame = 30;
constexpr int cu_th_pain = 4286;
constexpr int cu_th_missile = 4284;
constexpr int cu_th_checkattack = 4288;
constexpr int skin = 31;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int setsize = 5;
constexpr int walkmove = 29;
constexpr int pointcontents = 36;
constexpr int setorigin = 3;
constexpr int particle = 42;
constexpr int setmodel = 4;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_m_zombie.qc:60
void cu_zombie_stand1 ()
{
	QCPP_ENTERF(23529, 2);
	// void() cu_zombie_stand1 =[ $stand1, cu_zombie_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_zombie_stand2);
	QCPP_CALL(820461, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:61
void cu_zombie_stand2 ()
{
	QCPP_ENTERF(23530, 2);
	// void() cu_zombie_stand2 =[ $stand2, cu_zombie_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_zombie_stand3);
	QCPP_CALL(820464, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:62
void cu_zombie_stand3 ()
{
	QCPP_ENTERF(23531, 2);
	// void() cu_zombie_stand3 =[ $stand3, cu_zombie_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_zombie_stand4);
	QCPP_CALL(820467, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:63
void cu_zombie_stand4 ()
{
	QCPP_ENTERF(23532, 2);
	// void() cu_zombie_stand4 =[ $stand4, cu_zombie_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_zombie_stand5);
	QCPP_CALL(820470, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:64
void cu_zombie_stand5 ()
{
	QCPP_ENTERF(23533, 2);
	// void() cu_zombie_stand5 =[ $stand5, cu_zombie_stand6 ] {cu_ai_stand();}
	QCPP_STATE(4.0f, G->cu_zombie_stand6);
	QCPP_CALL(820473, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:65
void cu_zombie_stand6 ()
{
	QCPP_ENTERF(23534, 2);
	// void() cu_zombie_stand6 =[ $stand6, cu_zombie_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_zombie_stand7);
	QCPP_CALL(820476, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:66
void cu_zombie_stand7 ()
{
	QCPP_ENTERF(23535, 2);
	// void() cu_zombie_stand7 =[ $stand7, cu_zombie_stand8 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_zombie_stand8);
	QCPP_CALL(820479, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:67
void cu_zombie_stand8 ()
{
	QCPP_ENTERF(23536, 2);
	// void() cu_zombie_stand8 =[ $stand8, cu_zombie_stand9 ] {cu_ai_stand();}
	QCPP_STATE(7.0f, G->cu_zombie_stand9);
	QCPP_CALL(820482, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:68
void cu_zombie_stand9 ()
{
	QCPP_ENTERF(23537, 2);
	// void() cu_zombie_stand9 =[ $stand9, cu_zombie_stand10 ] {cu_ai_stand();}
	QCPP_STATE(8.0f, G->cu_zombie_stand10);
	QCPP_CALL(820485, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:69
void cu_zombie_stand10 ()
{
	QCPP_ENTERF(23538, 2);
	// void() cu_zombie_stand10 =[ $stand10, cu_zombie_stand11 ] {cu_ai_stand();}
	QCPP_STATE(9.0f, G->cu_zombie_stand11);
	QCPP_CALL(820488, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:70
void cu_zombie_stand11 ()
{
	QCPP_ENTERF(23539, 2);
	// void() cu_zombie_stand11 =[ $stand11, cu_zombie_stand12 ] {cu_ai_stand();}
	QCPP_STATE(10.0f, G->cu_zombie_stand12);
	QCPP_CALL(820491, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:71
void cu_zombie_stand12 ()
{
	QCPP_ENTERF(23540, 2);
	// void() cu_zombie_stand12 =[ $stand12, cu_zombie_stand13 ] {cu_ai_stand();}
	QCPP_STATE(11.0f, G->cu_zombie_stand13);
	QCPP_CALL(820494, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:72
void cu_zombie_stand13 ()
{
	QCPP_ENTERF(23541, 2);
	// void() cu_zombie_stand13 =[ $stand13, cu_zombie_stand14 ] {cu_ai_stand();}
	QCPP_STATE(12.0f, G->cu_zombie_stand14);
	QCPP_CALL(820497, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:73
void cu_zombie_stand14 ()
{
	QCPP_ENTERF(23542, 2);
	// void() cu_zombie_stand14 =[ $stand14, cu_zombie_stand15 ] {cu_ai_stand();}
	QCPP_STATE(13.0f, G->cu_zombie_stand15);
	QCPP_CALL(820500, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:74
void cu_zombie_stand15 ()
{
	QCPP_ENTERF(23543, 2);
	// void() cu_zombie_stand15 =[ $stand15, cu_zombie_stand1 ] {cu_ai_stand();}
	QCPP_STATE(14.0f, G->cu_zombie_stand1);
	QCPP_CALL(820503, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:76
void cu_zombie_cruc1 ()
{
	QCPP_ENTERF(23544, 2);
	// void() cu_zombie_cruc1 = [ $cruc_1, cu_zombie_cruc2 ] {
	QCPP_STATE(192.0f, G->cu_zombie_cruc2);
	// if (random() < 0.1 && !(self.cu_customflags & cu_CFL_RETURNED))
	if (qbi::random() < 0.100000001f && !(float)((int)E(G->self)->cu_customflags & (int)G->TRUE_))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/idle_w2.wav", 1, cu_ATTN_STATIC);}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55624, "zombie/idle_w2.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:79
void cu_zombie_cruc2 ()
{
	QCPP_ENTERF(23545, 3);
	float t0, t1;
	// void() cu_zombie_cruc2 = [ $cruc_2, cu_zombie_cruc3 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(193.0f, G->cu_zombie_cruc3);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 820526, t0);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:80
void cu_zombie_cruc3 ()
{
	QCPP_ENTERF(23546, 3);
	float t0, t1;
	// void() cu_zombie_cruc3 = [ $cruc_3, cu_zombie_cruc4 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(194.0f, G->cu_zombie_cruc4);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 820534, t0);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:81
void cu_zombie_cruc4 ()
{
	QCPP_ENTERF(23547, 3);
	float t0, t1;
	// void() cu_zombie_cruc4 = [ $cruc_4, cu_zombie_cruc5 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(195.0f, G->cu_zombie_cruc5);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 820542, t0);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:82
void cu_zombie_cruc5 ()
{
	QCPP_ENTERF(23548, 3);
	float t0, t1;
	// void() cu_zombie_cruc5 = [ $cruc_5, cu_zombie_cruc6 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(196.0f, G->cu_zombie_cruc6);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 820550, t0);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:83
void cu_zombie_cruc6 ()
{
	QCPP_ENTERF(23549, 3);
	float t0, t1;
	// void() cu_zombie_cruc6 = [ $cruc_6, cu_zombie_cruc1 ] {self.nextthink = time + 0.1 + random()*0.1;}
	QCPP_STATE(197.0f, G->cu_zombie_cruc1);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 820558, t0);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:85
void cu_zombie_walk1 ()
{
	QCPP_ENTERF(23550, 3);
	// void() cu_zombie_walk1  =[ $walk1,  cu_zombie_walk2 ] {cu_ai_walk(0);
	QCPP_STATE(15.0f, G->cu_zombie_walk2);
	qc::cu_ai_walk(0.0f);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN); // defensive hack
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	QSETF(G->self, fld::cu_customflags, 820567, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:88
void cu_zombie_walk2 ()
{
	QCPP_ENTERF(23551, 3);
	// void() cu_zombie_walk2  =[ $walk2,  cu_zombie_walk3 ] {cu_ai_walk(2);}
	QCPP_STATE(16.0f, G->cu_zombie_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820572, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:89
void cu_zombie_walk3 ()
{
	QCPP_ENTERF(23552, 3);
	// void() cu_zombie_walk3  =[ $walk3,  cu_zombie_walk4 ] {cu_ai_walk(3);}
	QCPP_STATE(17.0f, G->cu_zombie_walk4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(820576, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:90
void cu_zombie_walk4 ()
{
	QCPP_ENTERF(23553, 3);
	// void() cu_zombie_walk4  =[ $walk4,  cu_zombie_walk5 ] {cu_ai_walk(2);}
	QCPP_STATE(18.0f, G->cu_zombie_walk5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820580, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:91
void cu_zombie_walk5 ()
{
	QCPP_ENTERF(23554, 3);
	// void() cu_zombie_walk5  =[ $walk5,  cu_zombie_walk6 ] {cu_ai_walk(1);}
	QCPP_STATE(19.0f, G->cu_zombie_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820584, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:92
void cu_zombie_walk6 ()
{
	QCPP_ENTERF(23555, 3);
	// void() cu_zombie_walk6  =[ $walk6,  cu_zombie_walk7 ] {cu_ai_walk(0);}
	QCPP_STATE(20.0f, G->cu_zombie_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820588, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:93
void cu_zombie_walk7 ()
{
	QCPP_ENTERF(23556, 3);
	// void() cu_zombie_walk7  =[ $walk7,  cu_zombie_walk8 ] {cu_ai_walk(0);}
	QCPP_STATE(21.0f, G->cu_zombie_walk8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820592, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:94
void cu_zombie_walk8 ()
{
	QCPP_ENTERF(23557, 3);
	// void() cu_zombie_walk8  =[ $walk8,  cu_zombie_walk9 ] {cu_ai_walk(0);}
	QCPP_STATE(22.0f, G->cu_zombie_walk9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820596, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:95
void cu_zombie_walk9 ()
{
	QCPP_ENTERF(23558, 3);
	// void() cu_zombie_walk9  =[ $walk9,  cu_zombie_walk10 ] {cu_ai_walk(0);}
	QCPP_STATE(23.0f, G->cu_zombie_walk10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820600, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:96
void cu_zombie_walk10 ()
{
	QCPP_ENTERF(23559, 3);
	// void() cu_zombie_walk10 =[ $walk10, cu_zombie_walk11 ] {cu_ai_walk(0);}
	QCPP_STATE(24.0f, G->cu_zombie_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820604, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:97
void cu_zombie_walk11 ()
{
	QCPP_ENTERF(23560, 3);
	// void() cu_zombie_walk11 =[ $walk11, cu_zombie_walk12 ] {cu_ai_walk(2);}
	QCPP_STATE(25.0f, G->cu_zombie_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820608, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:98
void cu_zombie_walk12 ()
{
	QCPP_ENTERF(23561, 3);
	// void() cu_zombie_walk12 =[ $walk12, cu_zombie_walk13 ] {cu_ai_walk(2);}
	QCPP_STATE(26.0f, G->cu_zombie_walk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820612, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:99
void cu_zombie_walk13 ()
{
	QCPP_ENTERF(23562, 3);
	// void() cu_zombie_walk13 =[ $walk13, cu_zombie_walk14 ] {cu_ai_walk(1);}
	QCPP_STATE(27.0f, G->cu_zombie_walk14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820616, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:100
void cu_zombie_walk14 ()
{
	QCPP_ENTERF(23563, 3);
	// void() cu_zombie_walk14 =[ $walk14, cu_zombie_walk15 ] {cu_ai_walk(0);}
	QCPP_STATE(28.0f, G->cu_zombie_walk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820620, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:101
void cu_zombie_walk15 ()
{
	QCPP_ENTERF(23564, 3);
	// void() cu_zombie_walk15 =[ $walk15, cu_zombie_walk16 ] {cu_ai_walk(0);}
	QCPP_STATE(29.0f, G->cu_zombie_walk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820624, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:102
void cu_zombie_walk16 ()
{
	QCPP_ENTERF(23565, 3);
	// void() cu_zombie_walk16 =[ $walk16, cu_zombie_walk17 ] {cu_ai_walk(0);}
	QCPP_STATE(30.0f, G->cu_zombie_walk17);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820628, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:103
void cu_zombie_walk17 ()
{
	QCPP_ENTERF(23566, 3);
	// void() cu_zombie_walk17 =[ $walk17, cu_zombie_walk18 ] {cu_ai_walk(0);}
	QCPP_STATE(31.0f, G->cu_zombie_walk18);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820632, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:104
void cu_zombie_walk18 ()
{
	QCPP_ENTERF(23567, 3);
	// void() cu_zombie_walk18 =[ $walk18, cu_zombie_walk19 ] {cu_ai_walk(0);}
	QCPP_STATE(32.0f, G->cu_zombie_walk19);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820636, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:105
void cu_zombie_walk19 ()
{
	QCPP_ENTERF(23568, 3);
	// void() cu_zombie_walk19 =[ $walk19, cu_zombie_walk1 ] {
	QCPP_STATE(33.0f, G->cu_zombie_walk1);
	// cu_ai_walk(0);
	qc::cu_ai_walk(0.0f);
	// if (random() < 0.2 && !(self.cu_customflags & cu_CFL_RETURNED))
	if (qbi::random() < 0.200000003f && !(float)((int)E(G->self)->cu_customflags & (int)G->TRUE_))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_IDLE);}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:110
void cu_zombie_run1 ()
{
	QCPP_ENTERF(23569, 3);
	// void() cu_zombie_run1  =[ $run1, cu_zombie_run2 ] {
	QCPP_STATE(34.0f, G->cu_zombie_run2);
	// cu_ai_run(1);
	qc::cu_ai_run(1.0f);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN); // defensive hack
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	QSETF(G->self, fld::cu_customflags, 820662, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:114
void cu_zombie_run2 ()
{
	QCPP_ENTERF(23570, 3);
	// void() cu_zombie_run2  =[ $run2, cu_zombie_run3 ] {cu_ai_run(1);}
	QCPP_STATE(35.0f, G->cu_zombie_run3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820667, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:115
void cu_zombie_run3 ()
{
	QCPP_ENTERF(23571, 3);
	// void() cu_zombie_run3  =[ $run3, cu_zombie_run4 ] {cu_ai_run(0);}
	QCPP_STATE(36.0f, G->cu_zombie_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820671, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:116
void cu_zombie_run4 ()
{
	QCPP_ENTERF(23572, 3);
	// void() cu_zombie_run4  =[ $run4, cu_zombie_run5 ] {cu_ai_run(1);}
	QCPP_STATE(37.0f, G->cu_zombie_run5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820675, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:117
void cu_zombie_run5 ()
{
	QCPP_ENTERF(23573, 3);
	// void() cu_zombie_run5  =[ $run5, cu_zombie_run6 ] {cu_ai_run(2);}
	QCPP_STATE(38.0f, G->cu_zombie_run6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820679, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:118
void cu_zombie_run6 ()
{
	QCPP_ENTERF(23574, 3);
	// void() cu_zombie_run6  =[ $run6, cu_zombie_run7 ] {cu_ai_run(3);}
	QCPP_STATE(39.0f, G->cu_zombie_run7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(820683, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:119
void cu_zombie_run7 ()
{
	QCPP_ENTERF(23575, 3);
	// void() cu_zombie_run7  =[ $run7, cu_zombie_run8 ] {cu_ai_run(4);}
	QCPP_STATE(40.0f, G->cu_zombie_run8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(820687, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:120
void cu_zombie_run8 ()
{
	QCPP_ENTERF(23576, 3);
	// void() cu_zombie_run8  =[ $run8, cu_zombie_run9 ] {cu_ai_run(4);}
	QCPP_STATE(41.0f, G->cu_zombie_run9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(820691, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:121
void cu_zombie_run9 ()
{
	QCPP_ENTERF(23577, 3);
	// void() cu_zombie_run9  =[ $run9, cu_zombie_run10] {cu_ai_run(2);}
	QCPP_STATE(42.0f, G->cu_zombie_run10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820695, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:122
void cu_zombie_run10 ()
{
	QCPP_ENTERF(23578, 3);
	// void() cu_zombie_run10  =[ $run10, cu_zombie_run11] {cu_ai_run(0);}
	QCPP_STATE(43.0f, G->cu_zombie_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820699, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:123
void cu_zombie_run11 ()
{
	QCPP_ENTERF(23579, 3);
	// void() cu_zombie_run11  =[ $run11, cu_zombie_run12] {cu_ai_run(0);}
	QCPP_STATE(44.0f, G->cu_zombie_run12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820703, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:124
void cu_zombie_run12 ()
{
	QCPP_ENTERF(23580, 3);
	// void() cu_zombie_run12  =[ $run12, cu_zombie_run13] {cu_ai_run(0);}
	QCPP_STATE(45.0f, G->cu_zombie_run13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(820707, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:125
void cu_zombie_run13 ()
{
	QCPP_ENTERF(23581, 3);
	// void() cu_zombie_run13  =[ $run13, cu_zombie_run14] {cu_ai_run(2);}
	QCPP_STATE(46.0f, G->cu_zombie_run14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820711, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:126
void cu_zombie_run14 ()
{
	QCPP_ENTERF(23582, 3);
	// void() cu_zombie_run14  =[ $run14, cu_zombie_run15] {cu_ai_run(4);}
	QCPP_STATE(47.0f, G->cu_zombie_run15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(820715, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:127
void cu_zombie_run15 ()
{
	QCPP_ENTERF(23583, 3);
	// void() cu_zombie_run15  =[ $run15, cu_zombie_run16] {cu_ai_run(6);}
	QCPP_STATE(48.0f, G->cu_zombie_run16);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(820719, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:128
void cu_zombie_run16 ()
{
	QCPP_ENTERF(23584, 3);
	// void() cu_zombie_run16  =[ $run16, cu_zombie_run17] {cu_ai_run(7);}
	QCPP_STATE(49.0f, G->cu_zombie_run17);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(820723, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:129
void cu_zombie_run17 ()
{
	QCPP_ENTERF(23585, 3);
	// void() cu_zombie_run17  =[ $run17, cu_zombie_run18] {cu_ai_run(3);}
	QCPP_STATE(50.0f, G->cu_zombie_run18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(820727, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:130
void cu_zombie_run18 ()
{
	QCPP_ENTERF(23586, 3);
	float t0;
	// void() cu_zombie_run18  =[ $run18, cu_zombie_run1 ] {
	QCPP_STATE(51.0f, G->cu_zombie_run1);
	// cu_ai_run(8);
	qc::cu_ai_run(8.0f);
	// if  (self.cu_customflags & cu_CFL_RETURNED) return;
	if ((float)((int)E(G->self)->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (QI(t0))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// if (random() > 0.8)
	t0 = qbi::random() > 0.800000012f;
	if (QI(t0))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:148
void cu_ZombieGrenadeTouch ()
{
	QCPP_ENTERF(23587, 1);
	float t0;
	// if (cu_CheckProjectilePassthru()) return;
	t0 = qc::cu_CheckProjectilePassthru() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// cu_T_Damage (other, self, self.cu_trueowner, 10 );
		qc::cu_T_Damage(G->other, G->self, QI(QF(E(G->self)->cu_trueowner)), 10.0f, 0.0f);
		// sound (self, cu_CHAN_WEAPON, "zombie/z_hit.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(55623, "zombie/z_hit.wav"), 1.0f, G->TRUE_);
		// remove (self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_WEAPON, "zombie/z_miss.wav", 1, cu_ATTN_NORM); // bounce sound
	qc::sound(G->self, G->TRUE_, QSTR(55197, "zombie/z_miss.wav"), 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 820784, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 820786, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = cu_SUB_Remove;
	QSETI(G->self, fld::touch, 820788, G->cu_SUB_Remove);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:170
void cu_ZombieFireGrenade (glm::vec3 cu_st)
{
	QCPP_ENTERF(23588, 6);
	float cu_dist;
	int cu_missile;
	glm::vec3 cu_org, cu_badvel, cu_goodvel, v0;
	// sound (self, cu_CHAN_WEAPON, "zombie/z_shot1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55618, "zombie/z_shot1.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_org = self.origin + cu_st_x * v_forward + cu_st_y * v_right + cu_st_z * v_up;
	v0 = E(G->self)->origin + (cu_st.x * G->v_forward);
	v0 = v0 + (cu_st.y * G->v_right);
	cu_org = v0 + (cu_st.z * G->v_up);
	// cu_dist = vlen(cu_enemy_vispos() - cu_org);
	cu_dist = qbi::vlen(qc::cu_enemy_vispos() - cu_org);
	// cu_goodvel = normalize(cu_enemy_vispos() - cu_org);
	cu_goodvel = qbi::normalize(qc::cu_enemy_vispos() - cu_org);
	// cu_badvel = cu_vec_scale(cu_goodvel, '1 1 0') * 600;
	cu_badvel = qc::cu_vec_scale(cu_goodvel, glm::vec3(1.0f, 1.0f, 0.0f)) * 600.0f;
	// cu_badvel_z = 200;
	cu_badvel.z = 200.0f;
	// cu_goodvel = cu_vec_scale(cu_goodvel, '1 1 1.1') * 750;
	cu_goodvel = qc::cu_vec_scale(cu_goodvel, glm::vec3(1.0f, 1.0f, 1.10000002f)) * 750.0f;
	// cu_missile = cu_toss_projectile(cu_org, cu_lerpVector(cu_goodvel, cu_badvel, cu_saturate(0.2 + cu_dist/400)),"zgrenade");
	F(OFS_RETURN) = qc::cu_saturate(0.200000003f + (cu_dist / 400.0f));
	QSETV(OFS_RETURN, qc::cu_lerpVector(cu_goodvel, cu_badvel, F(OFS_RETURN)));
	cu_missile = qc::cu_toss_projectile(cu_org, QV(OFS_RETURN), QSTR(62060, "zgrenade"));
	// cu_missile.cu_lifetime_finished = time + 2.5;
	QSETF(cu_missile, fld::cu_lifetime_finished, 820836, G->time + 2.5f);
	// cu_missile.touch = cu_ZombieGrenadeTouch;
	QSETI(cu_missile, fld::touch, 820838, G->cu_ZombieGrenadeTouch);
	// cu_missile.cu_th_die = cu_SUB_Remove;
	QSETI(cu_missile, fld::cu_th_die, 820840, G->cu_SUB_Remove);
	// cu_SUB_ChangeModel (cu_missile, "progs/zom_gib.mdl");
	qc::cu_SUB_ChangeModel(cu_missile, QSTR(55616, "progs/zom_gib.mdl"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:198
void cu_zombie_atta1 ()
{
	QCPP_ENTERF(23589, 2);
	// void() cu_zombie_atta1  =[ $atta1,  cu_zombie_atta2 ] {cu_ai_face();}
	QCPP_STATE(52.0f, G->cu_zombie_atta2);
	QCPP_CALL(820847, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:199
void cu_zombie_atta2 ()
{
	QCPP_ENTERF(23590, 2);
	// void() cu_zombie_atta2  =[ $atta2,  cu_zombie_atta3 ] {cu_ai_face();}
	QCPP_STATE(53.0f, G->cu_zombie_atta3);
	QCPP_CALL(820850, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:200
void cu_zombie_atta3 ()
{
	QCPP_ENTERF(23591, 2);
	// void() cu_zombie_atta3  =[ $atta3,  cu_zombie_atta4 ] {cu_ai_face();}
	QCPP_STATE(54.0f, G->cu_zombie_atta4);
	QCPP_CALL(820853, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:201
void cu_zombie_atta4 ()
{
	QCPP_ENTERF(23592, 2);
	// void() cu_zombie_atta4  =[ $atta4,  cu_zombie_atta5 ] {cu_ai_face();}
	QCPP_STATE(55.0f, G->cu_zombie_atta5);
	QCPP_CALL(820856, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:202
void cu_zombie_atta5 ()
{
	QCPP_ENTERF(23593, 2);
	// void() cu_zombie_atta5  =[ $atta5,  cu_zombie_atta6 ] {cu_ai_face();}
	QCPP_STATE(56.0f, G->cu_zombie_atta6);
	QCPP_CALL(820859, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:203
void cu_zombie_atta6 ()
{
	QCPP_ENTERF(23594, 2);
	// void() cu_zombie_atta6  =[ $atta6,  cu_zombie_atta7 ] {cu_ai_face();}
	QCPP_STATE(57.0f, G->cu_zombie_atta7);
	QCPP_CALL(820862, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:204
void cu_zombie_atta7 ()
{
	QCPP_ENTERF(23595, 2);
	// void() cu_zombie_atta7  =[ $atta7,  cu_zombie_atta8 ] {cu_ai_face();}
	QCPP_STATE(58.0f, G->cu_zombie_atta8);
	QCPP_CALL(820865, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:205
void cu_zombie_atta8 ()
{
	QCPP_ENTERF(23596, 2);
	// void() cu_zombie_atta8  =[ $atta8,  cu_zombie_atta9 ] {cu_ai_face();}
	QCPP_STATE(59.0f, G->cu_zombie_atta9);
	QCPP_CALL(820868, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:206
void cu_zombie_atta9 ()
{
	QCPP_ENTERF(23597, 2);
	// void() cu_zombie_atta9  =[ $atta9,  cu_zombie_atta10 ] {cu_ai_face();}
	QCPP_STATE(60.0f, G->cu_zombie_atta10);
	QCPP_CALL(820871, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:207
void cu_zombie_atta10 ()
{
	QCPP_ENTERF(23598, 2);
	// void() cu_zombie_atta10 =[ $atta10, cu_zombie_atta11 ] {cu_ai_face();}
	QCPP_STATE(61.0f, G->cu_zombie_atta11);
	QCPP_CALL(820874, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:208
void cu_zombie_atta11 ()
{
	QCPP_ENTERF(23599, 2);
	// void() cu_zombie_atta11 =[ $atta11, cu_zombie_atta12 ] {cu_ai_face();}
	QCPP_STATE(62.0f, G->cu_zombie_atta12);
	QCPP_CALL(820877, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:209
void cu_zombie_atta12 ()
{
	QCPP_ENTERF(23600, 2);
	// void() cu_zombie_atta12 =[ $atta12, cu_zombie_atta13 ] {cu_ai_face();}
	QCPP_STATE(63.0f, G->cu_zombie_atta13);
	QCPP_CALL(820880, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:210
void cu_zombie_atta13 ()
{
	QCPP_ENTERF(23601, 2);
	// void() cu_zombie_atta13 =[ $atta13, cu_zombie_run1 ] {cu_ai_face();cu_ZombieFireGrenade('10 14 8');}
	QCPP_STATE(64.0f, G->cu_zombie_run1);
	QCPP_CALL(820883, 0, qct::cu_ai_face);
	QSETV(OFS_PARM0, glm::vec3(10.0f, 14.0f, 8.0f));
	QCPP_CALL(820885, 1, qct::cu_ZombieFireGrenade);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:212
void cu_zombie_attb1 ()
{
	QCPP_ENTERF(23602, 2);
	// void() cu_zombie_attb1  =[ $attb1,  cu_zombie_attb2 ] {cu_ai_face();}
	QCPP_STATE(65.0f, G->cu_zombie_attb2);
	QCPP_CALL(820888, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:213
void cu_zombie_attb2 ()
{
	QCPP_ENTERF(23603, 2);
	// void() cu_zombie_attb2  =[ $attb2,  cu_zombie_attb3 ] {cu_ai_face();}
	QCPP_STATE(66.0f, G->cu_zombie_attb3);
	QCPP_CALL(820891, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:214
void cu_zombie_attb3 ()
{
	QCPP_ENTERF(23604, 2);
	// void() cu_zombie_attb3  =[ $attb3,  cu_zombie_attb4 ] {cu_ai_face();}
	QCPP_STATE(67.0f, G->cu_zombie_attb4);
	QCPP_CALL(820894, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:215
void cu_zombie_attb4 ()
{
	QCPP_ENTERF(23605, 2);
	// void() cu_zombie_attb4  =[ $attb4,  cu_zombie_attb5 ] {cu_ai_face();}
	QCPP_STATE(68.0f, G->cu_zombie_attb5);
	QCPP_CALL(820897, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:216
void cu_zombie_attb5 ()
{
	QCPP_ENTERF(23606, 2);
	// void() cu_zombie_attb5  =[ $attb5,  cu_zombie_attb6 ] {cu_ai_face();}
	QCPP_STATE(69.0f, G->cu_zombie_attb6);
	QCPP_CALL(820900, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:217
void cu_zombie_attb6 ()
{
	QCPP_ENTERF(23607, 2);
	// void() cu_zombie_attb6  =[ $attb6,  cu_zombie_attb7 ] {cu_ai_face();}
	QCPP_STATE(70.0f, G->cu_zombie_attb7);
	QCPP_CALL(820903, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:218
void cu_zombie_attb7 ()
{
	QCPP_ENTERF(23608, 2);
	// void() cu_zombie_attb7  =[ $attb7,  cu_zombie_attb8 ] {cu_ai_face();}
	QCPP_STATE(71.0f, G->cu_zombie_attb8);
	QCPP_CALL(820906, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:219
void cu_zombie_attb8 ()
{
	QCPP_ENTERF(23609, 2);
	// void() cu_zombie_attb8  =[ $attb8,  cu_zombie_attb9 ] {cu_ai_face();}
	QCPP_STATE(72.0f, G->cu_zombie_attb9);
	QCPP_CALL(820909, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:220
void cu_zombie_attb9 ()
{
	QCPP_ENTERF(23610, 2);
	// void() cu_zombie_attb9  =[ $attb9,  cu_zombie_attb10 ] {cu_ai_face();}
	QCPP_STATE(73.0f, G->cu_zombie_attb10);
	QCPP_CALL(820912, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:221
void cu_zombie_attb10 ()
{
	QCPP_ENTERF(23611, 2);
	// void() cu_zombie_attb10 =[ $attb10, cu_zombie_attb11 ] {cu_ai_face();}
	QCPP_STATE(74.0f, G->cu_zombie_attb11);
	QCPP_CALL(820915, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:222
void cu_zombie_attb11 ()
{
	QCPP_ENTERF(23612, 2);
	// void() cu_zombie_attb11 =[ $attb11, cu_zombie_attb12 ] {cu_ai_face();}
	QCPP_STATE(75.0f, G->cu_zombie_attb12);
	QCPP_CALL(820918, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:223
void cu_zombie_attb12 ()
{
	QCPP_ENTERF(23613, 2);
	// void() cu_zombie_attb12 =[ $attb12, cu_zombie_attb13 ] {cu_ai_face();}
	QCPP_STATE(76.0f, G->cu_zombie_attb13);
	QCPP_CALL(820921, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:224
void cu_zombie_attb13 ()
{
	QCPP_ENTERF(23614, 2);
	// void() cu_zombie_attb13 =[ $attb13, cu_zombie_attb14 ] {cu_ai_face();}
	QCPP_STATE(77.0f, G->cu_zombie_attb14);
	QCPP_CALL(820924, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:225
void cu_zombie_attb14 ()
{
	QCPP_ENTERF(23615, 2);
	// void() cu_zombie_attb14 =[ $attb13, cu_zombie_run1 ] {cu_ai_face();cu_ZombieFireGrenade('10 -10 16');}
	QCPP_STATE(77.0f, G->cu_zombie_run1);
	QCPP_CALL(820927, 0, qct::cu_ai_face);
	QSETV(OFS_PARM0, glm::vec3(10.0f, -10.0f, 16.0f));
	QCPP_CALL(820929, 1, qct::cu_ZombieFireGrenade);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:227
void cu_zombie_attc1 ()
{
	QCPP_ENTERF(23616, 2);
	// void() cu_zombie_attc1  =[ $attc1,  cu_zombie_attc2 ] {cu_ai_face();}
	QCPP_STATE(79.0f, G->cu_zombie_attc2);
	QCPP_CALL(820932, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:228
void cu_zombie_attc2 ()
{
	QCPP_ENTERF(23617, 2);
	// void() cu_zombie_attc2  =[ $attc2,  cu_zombie_attc3 ] {cu_ai_face();}
	QCPP_STATE(80.0f, G->cu_zombie_attc3);
	QCPP_CALL(820935, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:229
void cu_zombie_attc3 ()
{
	QCPP_ENTERF(23618, 2);
	// void() cu_zombie_attc3  =[ $attc3,  cu_zombie_attc4 ] {cu_ai_face();}
	QCPP_STATE(81.0f, G->cu_zombie_attc4);
	QCPP_CALL(820938, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:230
void cu_zombie_attc4 ()
{
	QCPP_ENTERF(23619, 2);
	// void() cu_zombie_attc4  =[ $attc4,  cu_zombie_attc5 ] {cu_ai_face();}
	QCPP_STATE(82.0f, G->cu_zombie_attc5);
	QCPP_CALL(820941, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:231
void cu_zombie_attc5 ()
{
	QCPP_ENTERF(23620, 2);
	// void() cu_zombie_attc5  =[ $attc5,  cu_zombie_attc6 ] {cu_ai_face();}
	QCPP_STATE(83.0f, G->cu_zombie_attc6);
	QCPP_CALL(820944, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:232
void cu_zombie_attc6 ()
{
	QCPP_ENTERF(23621, 2);
	// void() cu_zombie_attc6  =[ $attc6,  cu_zombie_attc7 ] {cu_ai_face();}
	QCPP_STATE(84.0f, G->cu_zombie_attc7);
	QCPP_CALL(820947, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:233
void cu_zombie_attc7 ()
{
	QCPP_ENTERF(23622, 2);
	// void() cu_zombie_attc7  =[ $attc7,  cu_zombie_attc8 ] {cu_ai_face();}
	QCPP_STATE(85.0f, G->cu_zombie_attc8);
	QCPP_CALL(820950, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:234
void cu_zombie_attc8 ()
{
	QCPP_ENTERF(23623, 2);
	// void() cu_zombie_attc8  =[ $attc8,  cu_zombie_attc9 ] {cu_ai_face();}
	QCPP_STATE(86.0f, G->cu_zombie_attc9);
	QCPP_CALL(820953, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:235
void cu_zombie_attc9 ()
{
	QCPP_ENTERF(23624, 2);
	// void() cu_zombie_attc9  =[ $attc9,  cu_zombie_attc10 ] {cu_ai_face();}
	QCPP_STATE(87.0f, G->cu_zombie_attc10);
	QCPP_CALL(820956, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:236
void cu_zombie_attc10 ()
{
	QCPP_ENTERF(23625, 2);
	// void() cu_zombie_attc10 =[ $attc10, cu_zombie_attc11 ] {cu_ai_face();}
	QCPP_STATE(88.0f, G->cu_zombie_attc11);
	QCPP_CALL(820959, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:237
void cu_zombie_attc11 ()
{
	QCPP_ENTERF(23626, 2);
	// void() cu_zombie_attc11 =[ $attc11, cu_zombie_attc12 ] {cu_ai_face();}
	QCPP_STATE(89.0f, G->cu_zombie_attc12);
	QCPP_CALL(820962, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:238
void cu_zombie_attc12 ()
{
	QCPP_ENTERF(23627, 2);
	// void() cu_zombie_attc12 =[ $attc12, cu_zombie_run1  ] {cu_ai_face();cu_ZombieFireGrenade('10 14 8');}
	QCPP_STATE(90.0f, G->cu_zombie_run1);
	QCPP_CALL(820965, 0, qct::cu_ai_face);
	QSETV(OFS_PARM0, glm::vec3(10.0f, 14.0f, 8.0f));
	QCPP_CALL(820967, 1, qct::cu_ZombieFireGrenade);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:241
void cu_zombie_missile ()
{
	QCPP_ENTERF(23628, 1);
	float cu_r;
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_r < 0.3)
	if (cu_r < 0.300000012f)
	{
		// cu_zombie_atta1 ();
		qc::cu_zombie_atta1();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_r < 0.6)
	if (cu_r < 0.600000024f)
	{
		// cu_zombie_attb1 ();
		qc::cu_zombie_attb1();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_zombie_attc1 ();
	qc::cu_zombie_attc1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:263
void cu_zombie_paina1 ()
{
	QCPP_ENTERF(23629, 7);
	// void() cu_zombie_paina1 =[ $paina1, cu_zombie_paina2 ] {sound (self, cu_CHAN_VOICE, "zombie/z_pain.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(91.0f, G->cu_zombie_paina2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(820987, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:264
void cu_zombie_paina2 ()
{
	QCPP_ENTERF(23630, 3);
	// void() cu_zombie_paina2 =[ $paina2, cu_zombie_paina3 ] {cu_ai_painforward(3);}
	QCPP_STATE(92.0f, G->cu_zombie_paina3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(820991, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:265
void cu_zombie_paina3 ()
{
	QCPP_ENTERF(23631, 3);
	// void() cu_zombie_paina3 =[ $paina3, cu_zombie_paina4 ] {cu_ai_painforward(1);}
	QCPP_STATE(93.0f, G->cu_zombie_paina4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820995, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:266
void cu_zombie_paina4 ()
{
	QCPP_ENTERF(23632, 3);
	// void() cu_zombie_paina4 =[ $paina4, cu_zombie_paina5 ] {cu_ai_pain(1);}
	QCPP_STATE(94.0f, G->cu_zombie_paina5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(820999, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:267
void cu_zombie_paina5 ()
{
	QCPP_ENTERF(23633, 3);
	// void() cu_zombie_paina5 =[ $paina5, cu_zombie_paina6 ] {cu_ai_pain(3);}
	QCPP_STATE(95.0f, G->cu_zombie_paina6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(821003, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:268
void cu_zombie_paina6 ()
{
	QCPP_ENTERF(23634, 3);
	// void() cu_zombie_paina6 =[ $paina6, cu_zombie_paina7 ] {cu_ai_pain(1);}
	QCPP_STATE(96.0f, G->cu_zombie_paina7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821007, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:269
void cu_zombie_paina7 ()
{
	QCPP_ENTERF(23635, 2);
	// void() cu_zombie_paina7 =[ $paina7, cu_zombie_paina8 ] {}
	QCPP_STATE(97.0f, G->cu_zombie_paina8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:270
void cu_zombie_paina8 ()
{
	QCPP_ENTERF(23636, 2);
	// void() cu_zombie_paina8 =[ $paina8, cu_zombie_paina9 ] {}
	QCPP_STATE(98.0f, G->cu_zombie_paina9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:271
void cu_zombie_paina9 ()
{
	QCPP_ENTERF(23637, 2);
	// void() cu_zombie_paina9 =[ $paina9, cu_zombie_paina10 ] {}
	QCPP_STATE(99.0f, G->cu_zombie_paina10);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:272
void cu_zombie_paina10 ()
{
	QCPP_ENTERF(23638, 4);
	// void() cu_zombie_paina10 =[ $paina10, cu_zombie_paina11 ] {
	QCPP_STATE(100.0f, G->cu_zombie_paina11);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	QSETF(G->self, fld::cu_customflags, 821019, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:275
void cu_zombie_paina11 ()
{
	QCPP_ENTERF(23639, 2);
	// void() cu_zombie_paina11 =[ $paina11, cu_zombie_paina12 ] {}
	QCPP_STATE(101.0f, G->cu_zombie_paina12);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:276
void cu_zombie_paina12 ()
{
	QCPP_ENTERF(23640, 2);
	// void() cu_zombie_paina12 =[ $paina12, cu_zombie_run1  ] {}
	QCPP_STATE(102.0f, G->cu_zombie_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:278
void cu_zombie_painb1 ()
{
	QCPP_ENTERF(23641, 7);
	// void() cu_zombie_painb1 =[ $painb1, cu_zombie_painb2 ] {sound (self, cu_CHAN_VOICE, "zombie/z_pain1.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(103.0f, G->cu_zombie_painb2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55621, "zombie/z_pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821032, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:279
void cu_zombie_painb2 ()
{
	QCPP_ENTERF(23642, 3);
	// void() cu_zombie_painb2 =[ $painb2, cu_zombie_painb3 ] {cu_ai_pain(2);}
	QCPP_STATE(104.0f, G->cu_zombie_painb3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(821036, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:280
void cu_zombie_painb3 ()
{
	QCPP_ENTERF(23643, 3);
	// void() cu_zombie_painb3 =[ $painb3, cu_zombie_painb4 ] {cu_ai_pain(8);}
	QCPP_STATE(105.0f, G->cu_zombie_painb4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(821040, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:281
void cu_zombie_painb4 ()
{
	QCPP_ENTERF(23644, 3);
	// void() cu_zombie_painb4 =[ $painb4, cu_zombie_painb5 ] {cu_ai_pain(6);}
	QCPP_STATE(106.0f, G->cu_zombie_painb5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(821044, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:282
void cu_zombie_painb5 ()
{
	QCPP_ENTERF(23645, 3);
	// void() cu_zombie_painb5 =[ $painb5, cu_zombie_painb6 ] {cu_ai_pain(2);}
	QCPP_STATE(107.0f, G->cu_zombie_painb6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(821048, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:283
void cu_zombie_painb6 ()
{
	QCPP_ENTERF(23646, 2);
	// void() cu_zombie_painb6 =[ $painb6, cu_zombie_painb7 ] {}
	QCPP_STATE(108.0f, G->cu_zombie_painb7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:284
void cu_zombie_painb7 ()
{
	QCPP_ENTERF(23647, 2);
	// void() cu_zombie_painb7 =[ $painb7, cu_zombie_painb8 ] {}
	QCPP_STATE(109.0f, G->cu_zombie_painb8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:285
void cu_zombie_painb8 ()
{
	QCPP_ENTERF(23648, 2);
	// void() cu_zombie_painb8 =[ $painb8, cu_zombie_painb9 ] {}
	QCPP_STATE(110.0f, G->cu_zombie_painb9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:286
void cu_zombie_painb9 ()
{
	QCPP_ENTERF(23649, 7);
	// void() cu_zombie_painb9 =[ $painb9, cu_zombie_painb10 ] {sound (self, cu_CHAN_BODY, "zombie/z_fall.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(111.0f, G->cu_zombie_painb10);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(55622, "zombie/z_fall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821062, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:287
void cu_zombie_painb10 ()
{
	QCPP_ENTERF(23650, 2);
	// void() cu_zombie_painb10 =[ $painb10, cu_zombie_painb11 ] {}
	QCPP_STATE(112.0f, G->cu_zombie_painb11);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:288
void cu_zombie_painb11 ()
{
	QCPP_ENTERF(23651, 2);
	// void() cu_zombie_painb11 =[ $painb11, cu_zombie_painb12 ] {}
	QCPP_STATE(113.0f, G->cu_zombie_painb12);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:289
void cu_zombie_painb12 ()
{
	QCPP_ENTERF(23652, 2);
	// void() cu_zombie_painb12 =[ $painb12, cu_zombie_painb13 ] {}
	QCPP_STATE(114.0f, G->cu_zombie_painb13);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:290
void cu_zombie_painb13 ()
{
	QCPP_ENTERF(23653, 2);
	// void() cu_zombie_painb13 =[ $painb13, cu_zombie_painb14 ] {}
	QCPP_STATE(115.0f, G->cu_zombie_painb14);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:291
void cu_zombie_painb14 ()
{
	QCPP_ENTERF(23654, 2);
	// void() cu_zombie_painb14 =[ $painb14, cu_zombie_painb15 ] {}
	QCPP_STATE(116.0f, G->cu_zombie_painb15);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:292
void cu_zombie_painb15 ()
{
	QCPP_ENTERF(23655, 2);
	// void() cu_zombie_painb15 =[ $painb15, cu_zombie_painb16 ] {}
	QCPP_STATE(117.0f, G->cu_zombie_painb16);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:293
void cu_zombie_painb16 ()
{
	QCPP_ENTERF(23656, 2);
	// void() cu_zombie_painb16 =[ $painb16, cu_zombie_painb17 ] {}
	QCPP_STATE(118.0f, G->cu_zombie_painb17);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:294
void cu_zombie_painb17 ()
{
	QCPP_ENTERF(23657, 2);
	// void() cu_zombie_painb17 =[ $painb17, cu_zombie_painb18 ] {}
	QCPP_STATE(119.0f, G->cu_zombie_painb18);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:295
void cu_zombie_painb18 ()
{
	QCPP_ENTERF(23658, 2);
	// void() cu_zombie_painb18 =[ $painb18, cu_zombie_painb19 ] {}
	QCPP_STATE(120.0f, G->cu_zombie_painb19);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:296
void cu_zombie_painb19 ()
{
	QCPP_ENTERF(23659, 2);
	// void() cu_zombie_painb19 =[ $painb19, cu_zombie_painb20 ] {}
	QCPP_STATE(121.0f, G->cu_zombie_painb20);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:297
void cu_zombie_painb20 ()
{
	QCPP_ENTERF(23660, 2);
	// void() cu_zombie_painb20 =[ $painb20, cu_zombie_painb21 ] {}
	QCPP_STATE(122.0f, G->cu_zombie_painb21);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:298
void cu_zombie_painb21 ()
{
	QCPP_ENTERF(23661, 2);
	// void() cu_zombie_painb21 =[ $painb21, cu_zombie_painb22 ] {}
	QCPP_STATE(123.0f, G->cu_zombie_painb22);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:299
void cu_zombie_painb22 ()
{
	QCPP_ENTERF(23662, 2);
	// void() cu_zombie_painb22 =[ $painb22, cu_zombie_painb23 ] {}
	QCPP_STATE(124.0f, G->cu_zombie_painb23);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:300
void cu_zombie_painb23 ()
{
	QCPP_ENTERF(23663, 2);
	// void() cu_zombie_painb23 =[ $painb23, cu_zombie_painb24 ] {}
	QCPP_STATE(125.0f, G->cu_zombie_painb24);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:301
void cu_zombie_painb24 ()
{
	QCPP_ENTERF(23664, 2);
	// void() cu_zombie_painb24 =[ $painb24, cu_zombie_painb25 ] {}
	QCPP_STATE(126.0f, G->cu_zombie_painb25);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:302
void cu_zombie_painb25 ()
{
	QCPP_ENTERF(23665, 3);
	// void() cu_zombie_painb25 =[ $painb25, cu_zombie_painb26 ] {cu_ai_painforward(1);}
	QCPP_STATE(127.0f, G->cu_zombie_painb26);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821096, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:303
void cu_zombie_painb26 ()
{
	QCPP_ENTERF(23666, 4);
	// void() cu_zombie_painb26 =[ $painb26, cu_zombie_painb27 ] {
	QCPP_STATE(128.0f, G->cu_zombie_painb27);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	QSETF(G->self, fld::cu_customflags, 821102, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:306
void cu_zombie_painb27 ()
{
	QCPP_ENTERF(23667, 2);
	// void() cu_zombie_painb27 =[ $painb27, cu_zombie_painb28 ] {}
	QCPP_STATE(129.0f, G->cu_zombie_painb28);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:307
void cu_zombie_painb28 ()
{
	QCPP_ENTERF(23668, 2);
	// void() cu_zombie_painb28 =[ $painb28, cu_zombie_run1  ] {}
	QCPP_STATE(130.0f, G->cu_zombie_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:309
void cu_zombie_painc1 ()
{
	QCPP_ENTERF(23669, 7);
	// void() cu_zombie_painc1 =[ $painc1, cu_zombie_painc2 ] {sound (self, cu_CHAN_VOICE, "zombie/z_pain1.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(131.0f, G->cu_zombie_painc2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55621, "zombie/z_pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821115, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:310
void cu_zombie_painc2 ()
{
	QCPP_ENTERF(23670, 2);
	// void() cu_zombie_painc2 =[ $painc2, cu_zombie_painc3 ] {}
	QCPP_STATE(132.0f, G->cu_zombie_painc3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:311
void cu_zombie_painc3 ()
{
	QCPP_ENTERF(23671, 3);
	// void() cu_zombie_painc3 =[ $painc3, cu_zombie_painc4 ] {cu_ai_pain(3);}
	QCPP_STATE(133.0f, G->cu_zombie_painc4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(821121, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:312
void cu_zombie_painc4 ()
{
	QCPP_ENTERF(23672, 3);
	// void() cu_zombie_painc4 =[ $painc4, cu_zombie_painc5 ] {cu_ai_pain(1);}
	QCPP_STATE(134.0f, G->cu_zombie_painc5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821125, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:313
void cu_zombie_painc5 ()
{
	QCPP_ENTERF(23673, 2);
	// void() cu_zombie_painc5 =[ $painc5, cu_zombie_painc6 ] {}
	QCPP_STATE(135.0f, G->cu_zombie_painc6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:314
void cu_zombie_painc6 ()
{
	QCPP_ENTERF(23674, 2);
	// void() cu_zombie_painc6 =[ $painc6, cu_zombie_painc7 ] {}
	QCPP_STATE(136.0f, G->cu_zombie_painc7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:315
void cu_zombie_painc7 ()
{
	QCPP_ENTERF(23675, 2);
	// void() cu_zombie_painc7 =[ $painc7, cu_zombie_painc8 ] {}
	QCPP_STATE(137.0f, G->cu_zombie_painc8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:316
void cu_zombie_painc8 ()
{
	QCPP_ENTERF(23676, 2);
	// void() cu_zombie_painc8 =[ $painc8, cu_zombie_painc9 ] {}
	QCPP_STATE(138.0f, G->cu_zombie_painc9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:317
void cu_zombie_painc9 ()
{
	QCPP_ENTERF(23677, 2);
	// void() cu_zombie_painc9 =[ $painc9, cu_zombie_painc10 ] {}
	QCPP_STATE(139.0f, G->cu_zombie_painc10);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:318
void cu_zombie_painc10 ()
{
	QCPP_ENTERF(23678, 2);
	// void() cu_zombie_painc10 =[ $painc10, cu_zombie_painc11 ] {}
	QCPP_STATE(140.0f, G->cu_zombie_painc11);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:319
void cu_zombie_painc11 ()
{
	QCPP_ENTERF(23679, 3);
	// void() cu_zombie_painc11 =[ $painc11, cu_zombie_painc12 ] {cu_ai_painforward(1);}
	QCPP_STATE(141.0f, G->cu_zombie_painc12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821141, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:320
void cu_zombie_painc12 ()
{
	QCPP_ENTERF(23680, 3);
	// void() cu_zombie_painc12 =[ $painc12, cu_zombie_painc13 ] {cu_ai_painforward(1);}
	QCPP_STATE(142.0f, G->cu_zombie_painc13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821145, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:321
void cu_zombie_painc13 ()
{
	QCPP_ENTERF(23681, 2);
	// void() cu_zombie_painc13 =[ $painc13, cu_zombie_painc14 ] {}
	QCPP_STATE(143.0f, G->cu_zombie_painc14);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:322
void cu_zombie_painc14 ()
{
	QCPP_ENTERF(23682, 2);
	// void() cu_zombie_painc14 =[ $painc14, cu_zombie_painc15 ] {}
	QCPP_STATE(144.0f, G->cu_zombie_painc15);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:323
void cu_zombie_painc15 ()
{
	QCPP_ENTERF(23683, 2);
	// void() cu_zombie_painc15 =[ $painc15, cu_zombie_painc16 ] {}
	QCPP_STATE(145.0f, G->cu_zombie_painc16);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:324
void cu_zombie_painc16 ()
{
	QCPP_ENTERF(23684, 4);
	// void() cu_zombie_painc16 =[ $painc16, cu_zombie_painc17 ] {
	QCPP_STATE(146.0f, G->cu_zombie_painc17);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	QSETF(G->self, fld::cu_customflags, 821157, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:327
void cu_zombie_painc17 ()
{
	QCPP_ENTERF(23685, 2);
	// void() cu_zombie_painc17 =[ $painc17, cu_zombie_painc18 ] {}
	QCPP_STATE(147.0f, G->cu_zombie_painc18);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:328
void cu_zombie_painc18 ()
{
	QCPP_ENTERF(23686, 2);
	// void() cu_zombie_painc18 =[ $painc18, cu_zombie_run1 ] {}
	QCPP_STATE(148.0f, G->cu_zombie_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:330
void cu_zombie_paind1 ()
{
	QCPP_ENTERF(23687, 7);
	// void() cu_zombie_paind1 =[ $paind1, cu_zombie_paind2 ] {sound (self, cu_CHAN_VOICE, "zombie/z_pain.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(149.0f, G->cu_zombie_paind2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821170, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:331
void cu_zombie_paind2 ()
{
	QCPP_ENTERF(23688, 2);
	// void() cu_zombie_paind2 =[ $paind2, cu_zombie_paind3 ] {}
	QCPP_STATE(150.0f, G->cu_zombie_paind3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:332
void cu_zombie_paind3 ()
{
	QCPP_ENTERF(23689, 2);
	// void() cu_zombie_paind3 =[ $paind3, cu_zombie_paind4 ] {}
	QCPP_STATE(151.0f, G->cu_zombie_paind4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:333
void cu_zombie_paind4 ()
{
	QCPP_ENTERF(23690, 2);
	// void() cu_zombie_paind4 =[ $paind4, cu_zombie_paind5 ] {}
	QCPP_STATE(152.0f, G->cu_zombie_paind5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:334
void cu_zombie_paind5 ()
{
	QCPP_ENTERF(23691, 2);
	// void() cu_zombie_paind5 =[ $paind5, cu_zombie_paind6 ] {}
	QCPP_STATE(153.0f, G->cu_zombie_paind6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:335
void cu_zombie_paind6 ()
{
	QCPP_ENTERF(23692, 2);
	// void() cu_zombie_paind6 =[ $paind6, cu_zombie_paind7 ] {}
	QCPP_STATE(154.0f, G->cu_zombie_paind7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:336
void cu_zombie_paind7 ()
{
	QCPP_ENTERF(23693, 2);
	// void() cu_zombie_paind7 =[ $paind7, cu_zombie_paind8 ] {}
	QCPP_STATE(155.0f, G->cu_zombie_paind8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:337
void cu_zombie_paind8 ()
{
	QCPP_ENTERF(23694, 2);
	// void() cu_zombie_paind8 =[ $paind8, cu_zombie_paind9 ] {}
	QCPP_STATE(156.0f, G->cu_zombie_paind9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:338
void cu_zombie_paind9 ()
{
	QCPP_ENTERF(23695, 3);
	// void() cu_zombie_paind9 =[ $paind9, cu_zombie_paind10 ] {cu_ai_pain(1);}
	QCPP_STATE(157.0f, G->cu_zombie_paind10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821188, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:339
void cu_zombie_paind10 ()
{
	QCPP_ENTERF(23696, 2);
	// void() cu_zombie_paind10 =[ $paind10, cu_zombie_paind11 ] {}
	QCPP_STATE(158.0f, G->cu_zombie_paind11);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:340
void cu_zombie_paind11 ()
{
	QCPP_ENTERF(23697, 4);
	// void() cu_zombie_paind11 =[ $paind11, cu_zombie_paind12 ] {
	QCPP_STATE(159.0f, G->cu_zombie_paind12);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	QSETF(G->self, fld::cu_customflags, 821196, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:343
void cu_zombie_paind12 ()
{
	QCPP_ENTERF(23698, 2);
	// void() cu_zombie_paind12 =[ $paind12, cu_zombie_paind13 ] {}
	QCPP_STATE(160.0f, G->cu_zombie_paind13);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:344
void cu_zombie_paind13 ()
{
	QCPP_ENTERF(23699, 2);
	// void() cu_zombie_paind13 =[ $paind13, cu_zombie_run1 ] {}
	QCPP_STATE(161.0f, G->cu_zombie_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:350
float cu_zombie_forget (int cu_lay, int cu_getup)
{
	QCPP_ENTERF(23700, 4);
	// if (self.enemy.classname != "player")
	if (QI(QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player"))))
	{
		// if (self.cu_oldenemy.classname == "player")
		if (QCPP_SEQ(E(E(G->self)->cu_oldenemy)->classname, QSTR(53483, "player")))
		{
			// self.enemy = self.cu_oldenemy;
			QSETI(G->self, fld::enemy, 821212, E(G->self)->cu_oldenemy);
			// self.goalentity = self.enemy;
			QSETI(G->self, fld::goalentity, 821215, E(G->self)->enemy);
			// self.ideal_yaw = cu_enemy_yaw();
			F(OFS_RETURN) = qc::cu_enemy_yaw();
			QSETF(G->self, fld::ideal_yaw, 821218, F(OFS_RETURN));
			// else
			// self.enemy = world;
		}
		else
		{
			QSETI(G->self, fld::enemy, 821221, G->world);
			// self.cu_oldenemy = world;
		}
		QSETI(G->self, fld::cu_oldenemy, 821223, G->world);
	}
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// self.cu_th_stand = cu_lay;
		QSETI(G->self, fld::cu_th_stand, 821227, cu_lay);
		// self.cu_th_run = cu_getup;
		QSETI(G->self, fld::cu_th_run, 821229, cu_getup);
		// cu_lay();
		QCALLD(cu_lay);
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_m_zombie.qc:377
void cu_zombie_paine1 ()
{
	QCPP_ENTERF(23701, 11);
	// void() cu_zombie_paine1 =[ $paine1, cu_zombie_paine2 ] {
	QCPP_STATE(162.0f, G->cu_zombie_paine2);
	// self.cu_customflags = self.cu_customflags | cu_CFL_KNOCKEDDOWN;
	QSETF(G->self, fld::cu_customflags, 821237, (float)((int)E(G->self)->cu_customflags | (int)G->FL_MONSTER_));
	// sound (self, cu_CHAN_VOICE, "zombie/z_pain.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55620, "zombie/z_pain.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:381
void cu_zombie_paine2 ()
{
	QCPP_ENTERF(23702, 3);
	// void() cu_zombie_paine2 =[ $paine2, cu_zombie_paine3 ] {cu_ai_pain(8);}
	QCPP_STATE(163.0f, G->cu_zombie_paine3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(821248, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:382
void cu_zombie_paine3 ()
{
	QCPP_ENTERF(23703, 3);
	// void() cu_zombie_paine3 =[ $paine3, cu_zombie_paine4 ] {cu_ai_pain(5);}
	QCPP_STATE(164.0f, G->cu_zombie_paine4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(821252, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:383
void cu_zombie_paine4 ()
{
	QCPP_ENTERF(23704, 3);
	// void() cu_zombie_paine4 =[ $paine4, cu_zombie_paine5 ] {cu_ai_pain(3);}
	QCPP_STATE(165.0f, G->cu_zombie_paine5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(821256, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:384
void cu_zombie_paine5 ()
{
	QCPP_ENTERF(23705, 3);
	// void() cu_zombie_paine5 =[ $paine5, cu_zombie_paine6 ] {cu_ai_pain(1);}
	QCPP_STATE(166.0f, G->cu_zombie_paine6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821260, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:385
void cu_zombie_paine6 ()
{
	QCPP_ENTERF(23706, 3);
	// void() cu_zombie_paine6 =[ $paine6, cu_zombie_paine7 ] {cu_ai_pain(2);}
	QCPP_STATE(167.0f, G->cu_zombie_paine7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(821264, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:386
void cu_zombie_paine7 ()
{
	QCPP_ENTERF(23707, 3);
	// void() cu_zombie_paine7 =[ $paine7, cu_zombie_paine8 ] {cu_ai_pain(1);self.solid = cu_SOLID_NOT;}
	QCPP_STATE(168.0f, G->cu_zombie_paine8);
	qc::cu_ai_pain(1.0f);
	QSETF(G->self, fld::solid, 821269, 0.0f);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:387
void cu_zombie_paine8 ()
{
	QCPP_ENTERF(23708, 3);
	// void() cu_zombie_paine8 =[ $paine8, cu_zombie_paine9 ] {cu_ai_pain(1);}
	QCPP_STATE(169.0f, G->cu_zombie_paine9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821274, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:388
void cu_zombie_paine9 ()
{
	QCPP_ENTERF(23709, 3);
	// void() cu_zombie_paine9 =[ $paine9, cu_zombie_paine10 ] {cu_ai_pain(2);}
	QCPP_STATE(170.0f, G->cu_zombie_paine10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(821278, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:389
void cu_zombie_paine10 ()
{
	QCPP_ENTERF(23710, 7);
	// void() cu_zombie_paine10 =[ $paine10, cu_zombie_paine11 ] {
	QCPP_STATE(171.0f, G->cu_zombie_paine11);
	// sound (self, cu_CHAN_BODY, "zombie/z_fall.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(55622, "zombie/z_fall.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(821286, 5, qct::sound);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:392
void cu_zombie_paine11 ()
{
	QCPP_ENTERF(23711, 2);
	// void() cu_zombie_paine11 =[ $paine11, cu_zombie_paine12 ] {}
	QCPP_STATE(172.0f, G->cu_zombie_paine12);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:393
void cu_zombie_paine12 ()
{
	QCPP_ENTERF(23712, 7);
	// void() cu_zombie_paine12 =[ $paine12, cu_zombie_paine13 ] {
	QCPP_STATE(173.0f, G->cu_zombie_paine13);
	// self.nextthink = time + 5;
	QSETF(G->self, fld::nextthink, 821292, G->time + 5.0f);
	// self.health = 60;
	QSETF(G->self, fld::health, 821294, 60.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:397
void cu_zombie_paine13 ()
{
	QCPP_ENTERF(23713, 6);
	int t0;
	// void() cu_zombie_paine13 =[ $paine13, cu_zombie_paine14 ]{
	QCPP_STATE(174.0f, G->cu_zombie_paine14);
	// self.health = 60;
	QSETF(G->self, fld::health, 821298, 60.0f);
	// if (cu_zombie_forget(cu_zombie_layidle, cu_zombie_paine13)) // don't get up for infights
	t0 = QI(qc::cu_zombie_forget(G->cu_zombie_layidle, G->cu_zombie_paine13) != 0.0f);
	if (t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_zombie_try_stand(cu_zombie_paine12); // see if ok to stand up
	qc::cu_zombie_try_stand(G->cu_zombie_paine12);
	// self.cu_think1 = cu_zombie_run1;
	QSETI(G->self, fld::cu_think1, 821308, G->cu_zombie_run1);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:404
void cu_zombie_paine14 ()
{
	QCPP_ENTERF(23714, 2);
	// void() cu_zombie_paine14 =[ $paine14, cu_zombie_paine15 ] {}
	QCPP_STATE(175.0f, G->cu_zombie_paine15);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:405
void cu_zombie_paine15 ()
{
	QCPP_ENTERF(23715, 8);
	// void() cu_zombie_paine15 =[ $paine15, cu_zombie_paine16 ] {
	QCPP_STATE(176.0f, G->cu_zombie_paine16);
	// self.cu_th_stand = cu_zombie_stand1;
	QSETI(G->self, fld::cu_th_stand, 821314, G->cu_zombie_stand1);
	// self.cu_th_walk = cu_zombie_walk1;
	QSETI(G->self, fld::cu_th_walk, 821316, G->cu_zombie_walk1);
	// self.cu_th_run = cu_zombie_run1;
	QSETI(G->self, fld::cu_th_run, 821318, G->cu_zombie_run1);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:410
void cu_zombie_paine16 ()
{
	QCPP_ENTERF(23716, 2);
	// void() cu_zombie_paine16 =[ $paine16, cu_zombie_paine17 ] {}
	QCPP_STATE(177.0f, G->cu_zombie_paine17);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:411
void cu_zombie_paine17 ()
{
	QCPP_ENTERF(23717, 2);
	// void() cu_zombie_paine17 =[ $paine17, cu_zombie_paine18 ] {}
	QCPP_STATE(178.0f, G->cu_zombie_paine18);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:412
void cu_zombie_paine18 ()
{
	QCPP_ENTERF(23718, 2);
	// void() cu_zombie_paine18 =[ $paine18, cu_zombie_paine19 ] {}
	QCPP_STATE(179.0f, G->cu_zombie_paine19);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:413
void cu_zombie_paine19 ()
{
	QCPP_ENTERF(23719, 2);
	// void() cu_zombie_paine19 =[ $paine19, cu_zombie_paine20 ] {}
	QCPP_STATE(180.0f, G->cu_zombie_paine20);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:414
void cu_zombie_paine20 ()
{
	QCPP_ENTERF(23720, 2);
	// void() cu_zombie_paine20 =[ $paine20, cu_zombie_paine21 ] {}
	QCPP_STATE(181.0f, G->cu_zombie_paine21);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:415
void cu_zombie_paine21 ()
{
	QCPP_ENTERF(23721, 2);
	// void() cu_zombie_paine21 =[ $paine21, cu_zombie_paine22 ] {}
	QCPP_STATE(182.0f, G->cu_zombie_paine22);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:416
void cu_zombie_paine22 ()
{
	QCPP_ENTERF(23722, 2);
	// void() cu_zombie_paine22 =[ $paine22, cu_zombie_paine23 ] {}
	QCPP_STATE(183.0f, G->cu_zombie_paine23);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:417
void cu_zombie_paine23 ()
{
	QCPP_ENTERF(23723, 2);
	// void() cu_zombie_paine23 =[ $paine23, cu_zombie_paine24 ] {}
	QCPP_STATE(184.0f, G->cu_zombie_paine24);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:418
void cu_zombie_paine24 ()
{
	QCPP_ENTERF(23724, 2);
	// void() cu_zombie_paine24 =[ $paine24, cu_zombie_paine25 ] {}
	QCPP_STATE(185.0f, G->cu_zombie_paine25);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:419
void cu_zombie_paine25 ()
{
	QCPP_ENTERF(23725, 3);
	// void() cu_zombie_paine25 =[ $paine25, cu_zombie_paine26 ] {cu_ai_painforward(5);}
	QCPP_STATE(186.0f, G->cu_zombie_paine26);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(821341, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:420
void cu_zombie_paine26 ()
{
	QCPP_ENTERF(23726, 3);
	// void() cu_zombie_paine26 =[ $paine26, cu_zombie_paine27 ] {cu_ai_painforward(3);}
	QCPP_STATE(187.0f, G->cu_zombie_paine27);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(821345, 1, qct::cu_ai_painforward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:421
void cu_zombie_paine27 ()
{
	QCPP_ENTERF(23727, 3);
	// void() cu_zombie_paine27 =[ $paine27, cu_zombie_paine28 ] {cu_ai_painforward(1);
	QCPP_STATE(188.0f, G->cu_zombie_paine28);
	qc::cu_ai_painforward(1.0f);
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWN_LYING); // clear lying spawnflag
	F(OFS_RETURN) = qc::cu_not(E(G->self)->spawnflags, G->VR_ATT_DAGGER_);
	QSETF(G->self, fld::spawnflags, 821353, F(OFS_RETURN));
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, 48.0f);
	QSETF(G->self, fld::cu_customflags, 821358, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:425
void cu_zombie_paine28 ()
{
	QCPP_ENTERF(23728, 3);
	// void() cu_zombie_paine28 =[ $paine28, cu_zombie_paine29 ] {cu_ai_pain(1);}
	QCPP_STATE(189.0f, G->cu_zombie_paine29);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(821363, 1, qct::cu_ai_pain);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:426
void cu_zombie_paine29 ()
{
	QCPP_ENTERF(23729, 2);
	// void() cu_zombie_paine29 =[ $paine29, cu_zombie_paine30 ] {}
	QCPP_STATE(190.0f, G->cu_zombie_paine30);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:427
void cu_zombie_paine30 ()
{
	QCPP_ENTERF(23730, 3);
	// void() cu_zombie_paine30 =[ $paine30, cu_zombie_run1  ] {cu_ai_attack_finished (1); self.think = self.cu_think1;}
	QCPP_STATE(191.0f, G->cu_zombie_run1);
	qc::cu_ai_attack_finished(1.0f);
	QSETI(G->self, fld::think, 821371, E(G->self)->cu_think1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:430
void cu_zombie_try_stand (int cu_giveup)
{
	QCPP_ENTERF(23731, 3);
	float t0;
	// if (time > self.cu_show_hostile)
	if (G->time > E(G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->TRUE_);
	}
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 821383, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// if (!walkmove (0, 0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
	if (!QI(t0))
	{
		// self.think = cu_giveup;
		QSETI(G->self, fld::think, 821394, cu_giveup);
		// self.solid = cu_SOLID_NOT;
		QSETF(G->self, fld::solid, 821396, 0.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:442
void cu_zombie_layidle ()
{
	QCPP_ENTERF(23732, 2);
	// void() cu_zombie_layidle =[ $paine12, cu_zombie_layidle ] {
	QCPP_STATE(173.0f, G->cu_zombie_layidle);
	// cu_ai_stand();
	qc::cu_ai_stand();
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	QSETF(G->self, fld::cu_customflags, 821403, (float)((int)E(G->self)->cu_customflags | (int)48.0f));
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 821405, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:448
void cu_zombie_getup ()
{
	QCPP_ENTERF(23733, 9);
	// void() cu_zombie_getup =[ $paine12, cu_zombie_paine13 ]{
	QCPP_STATE(173.0f, G->cu_zombie_paine13);
	// self.health = 60;
	QSETF(G->self, fld::health, 821409, 60.0f);
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	QSETF(G->self, fld::cu_customflags, 821413, (float)((int)E(G->self)->cu_customflags | (int)48.0f));
	// cu_zombie_try_stand(cu_zombie_paine12);
	qc::cu_zombie_try_stand(G->cu_zombie_paine12);
	// self.cu_dmgtime = time + 1.5;
	QSETF(G->self, fld::cu_dmgtime, 821418, G->time + 1.5f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:455
void cu_zombie_getupw ()
{
	QCPP_ENTERF(23734, 5);
	// void() cu_zombie_getupw =[ $paine13, cu_zombie_paine14 ]{
	QCPP_STATE(174.0f, G->cu_zombie_paine14);
	// self.health = 60;
	QSETF(G->self, fld::health, 821422, 60.0f);
	// cu_zombie_try_stand(cu_zombie_getupw); // see if ok to stand up
	qc::cu_zombie_try_stand(G->cu_zombie_getupw);
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	QSETF(G->self, fld::cu_customflags, 821428, (float)((int)E(G->self)->cu_customflags | (int)48.0f));
	// self.cu_think1 = cu_zombie_walk1;
	QSETI(G->self, fld::cu_think1, 821430, G->cu_zombie_walk1);
	// self.cu_dmgtime = time + 1.5;
	QSETF(G->self, fld::cu_dmgtime, 821433, G->time + 1.5f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:468
void cu_zombie_knockdown (int cu_zom)
{
	QCPP_ENTERF(23735, 5);
	int cu_oself;
	// cu_oself = self;
	cu_oself = G->self;
	// self = cu_zom;
	G->self = cu_zom;
	// if (self.cu_pain_finished < time)
	if (E(G->self)->cu_pain_finished < G->time)
	{
		// self.cu_pain_finished = time + 0.1;
		QSETF(G->self, fld::cu_pain_finished, 821442, G->time + 0.100000001f);
	}
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	QSETF(G->self, fld::cu_customflags, 821447, F(OFS_RETURN));
	// self.cu_th_pain(cu_oself, 50);
	QCALLD(E(G->self)->cu_th_pain, cu_oself, 50.0f);
	// self = cu_oself;
	G->self = cu_oself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:501
void cu_zombie_pain (int, float cu_take)
{
	QCPP_ENTERF(23736, 4);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_r;
	int t0;
	// self.health = 60;
	QSETF(G->self, fld::health, 821455, 60.0f);
	// if (cu_take < 9)
	if (cu_take < 9.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.cu_customflags & cu_CFL_KNOCKEDDOWN )
	if ((float)((int)E(G->self)->cu_customflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_take >= 25 || self.cu_pain_finished > time)
	t0 = QI(cu_take >= 25.0f);
	if (!t0)
	{
		t1 = E(G->self)->cu_pain_finished > G->time;
	}
	if (QF(t0) || t1)
	{
		// self.health = 60;
		QSETF(G->self, fld::health, 821471, 60.0f);
		// cu_zombie_paine1();
		qc::cu_zombie_paine1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.cu_customflags & cu_CFL_INPAIN )
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.cu_pain_finished = time + 3;
		QSETF(G->self, fld::cu_pain_finished, 821480, G->time + 3.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_customflags = self.cu_customflags | cu_CFL_INPAIN;
	QSETF(G->self, fld::cu_customflags, 821485, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// cu_zombie_paina1 ();
		qc::cu_zombie_paina1();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_r <  0.5)
	if (cu_r < 0.5f)
	{
		// cu_zombie_painb1 ();
		qc::cu_zombie_painb1();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_r <  0.75)
	if (cu_r < 0.75f)
	{
		// cu_zombie_painc1 ();
		qc::cu_zombie_painc1();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_zombie_paind1 ();
	qc::cu_zombie_paind1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:541
void cu_zombie_die ()
{
	QCPP_ENTERF(23737, 6);
	float t0;
	int t1;
	// sound (self, cu_CHAN_VOICE, "zombie/z_gib.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55619, "zombie/z_gib.wav"), 1.0f, G->TRUE_);
	// if (self.cu_customflags & cu_CFL_RETURNED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_GibSpray (VR_ModelOr("progs/h_zombnm.mdl", "progs/h_zombie.mdl"), self.health);
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76070, "progs/h_zombnm.mdl"), QSTR(53720, "progs/h_zombie.mdl"));
		qc::cu_GibSpray(QI(F(OFS_RETURN)), E(G->self)->health);
		// else
		// cu_GibSpray ("progs/h_zombie.mdl", self.health);
	}
	else
	{
		qc::cu_GibSpray(QSTR(53720, "progs/h_zombie.mdl"), E(G->self)->health);
		// if (cu_skill != 3) return;
	}
	if (G->cu_skill != 3.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cu_customflags & cu_CFL_RETURNED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// self.flags = cu_not(self.flags, cu_FL_MONSTER);
		F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_MONSTER_);
		QSETF(G->self, fld::flags, 821533, F(OFS_RETURN));
		// else
		// self.cu_customflags |= cu_CFL_RETURNED; // remember not to count this as a kill again
	}
	else
	{
		QSETF(G->self, fld::cu_customflags, 821538, (float)((int)E(G->self)->cu_customflags | (int)G->TRUE_));
		// self.think = cu_zombie_return;
	}
	QSETI(G->self, fld::think, 821540, G->cu_zombie_return);
	// if (cu_has_quad(cu_activator))
	t0 = qc::cu_has_quad(G->cu_activator) != 0.0f;
	if (QI(t0))
	{
		// self.cu_cnt += 2; // quads kill zombies hard enough to keep them away for a minute or two
		QSETF(G->self, fld::cu_cnt, 821548, E(G->self)->cu_cnt + 2.0f);
	}
	// 5 + // initial min
	t0 = G->time + 5.0f;
	// random() * 3 + // randomness on initial min
	t1 = QI(qbi::random() * 3.0f);
	t0 = t0 + QF(t1);
	// (1 + random() + random()) * 15 * self.cu_cnt; // escalating buffer
	t1 = QI(1.0f + qbi::random());
	t1 = QI(QF(t1) + qbi::random());
	t0 = t0 + ((QF(t1) * 15.0f) * E(G->self)->cu_cnt);
	QSETF(G->self, fld::nextthink, 821562, t0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:569
void cu_zombie_return ()
{
	QCPP_ENTERF(23738, 2);
	float cu_pc, t0, t1;
	glm::vec3 cu_org;
	// cu_pc = pointcontents(self.origin);
	cu_pc = QBUILTINF(qb::pointcontents, E(G->self)->origin);
	// if (cu_pc == cu_CONTENT_SOLID || cu_pc == cu_CONTENT_LAVA || cu_pc == cu_CONTENT_SKY)
	t0 = (cu_pc == G->CONTENT_SOLID_) || (cu_pc == G->CONTENT_LAVA_);
	if (t0 || (cu_pc == G->CONTENT_SKY_))
	{
		// return; // in something
		QCPP_LEAVE(); return;
	}
	// self.cu_customflags |= cu_CFL_OMNIVISION;
	QSETF(G->self, fld::cu_customflags, 821577, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	// if (self.velocity != '0 0 0' || cu_has_invis(self.enemy))
	if (qvne(E(G->self)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)) || qc::cu_has_invis(QI(QF(E(G->self)->enemy))))
	{
		// self.nextthink = time + 5;
		QSETF(G->self, fld::nextthink, 821587, G->time + 5.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_cnt += 1;
	QSETF(G->self, fld::cu_cnt, 821592, E(G->self)->cu_cnt + 1.0f);
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 821594, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setorigin(self,self.origin + '0 0 25');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 25.0f));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.movetype = cu_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 821605, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (walkmove(0,0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f) != 0.0f;
	if (QI(t0))
	{
		// self.deadflag = 0;
		QSETF(G->self, fld::deadflag, 821612, 0.0f);
		// self.spawnflags |= cu_SPAWN_LYING;
		QSETF(G->self, fld::spawnflags, 821616, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		// self.flags |= cu_FL_MONSTER;
		t1 = QF(QCPP_ADDRESS(G->self, fld::flags, 821620));
		QCPP_STOREP(QI(t1), QI((float)((int)E(G->self)->flags | (int)G->FL_MONSTER_)));
		// if (!cu_alive(self.enemy) || self.enemy.classname != "player")
		if (!qc::cu_alive(QI(QF(E(G->self)->enemy))) || QCPP_SNE(E(E(G->self)->enemy)->classname, QSTR(53483, "player")))
		{
			// self.enemy = world;
			QSETI(G->self, fld::enemy, 821631, G->world);
		}
		// self.avelocity = cu_VEC_ORIGIN;
		QSETV3(G->self, fld::avelocity, 821633, G->VEC_ORIGIN_);
		// cu_org = self.origin - '0 0 16';
		cu_org = E(G->self)->origin - glm::vec3(0.0f, 0.0f, 16.0f);
		// particle(cu_org, '8 8 0', 73, 16);
		QBUILTIN(qb::particle, cu_org, glm::vec3(8.0f, 8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '8 -8 0', 73, 16);
		QBUILTIN(qb::particle, cu_org, glm::vec3(8.0f, -8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '-8 8 0', 73, 16);
		QBUILTIN(qb::particle, cu_org, glm::vec3(-8.0f, 8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '-8 -8 0', 73, 16);
		QBUILTIN(qb::particle, cu_org, glm::vec3(-8.0f, -8.0f, 0.0f), 73.0f, 16.0f);
		// sound (self, cu_CHAN_BODY, "zombie/z_res.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(76071, "zombie/z_res.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// self.angles_y = cu_anglemod(self.angles_y);
		F(OFS_RETURN) = qc::cu_anglemod(E(G->self)->angles.y);
		QSETF(G->self, fld::angles_y, 821665, F(OFS_RETURN));
		// cu_monster_zombie_spawn();
		qc::cu_monster_zombie_spawn();
		// setmodel (self, VR_ModelOr("progs/zombienm.mdl", "progs/zombie.mdl"));
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76072, "progs/zombienm.mdl"), QSTR(55615, "progs/zombie.mdl"));
		QBUILTIN(qb::setmodel, G->self, F(OFS_RETURN));
		// setsize (self, '-16 -16 -24', '16 16 40');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// dprint ("zreturn in wall at: ");
	QBUILTIN(qb::dprint, QSTR(76073, "zreturn in wall at: "));
	// dprint (vtos(self.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
	// dprint ("\n");
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 821687, 0.0f);
	// self.movetype = cu_MOVETYPE_BOUNCE;
	QSETF(G->self, fld::movetype, 821689, G->MOVETYPE_BOUNCE_);
	// setsize (self, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// setorigin(self,self.origin - '0 0 25');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 25.0f));
	// if (self.cu_cnt >= 10)
	if (E(G->self)->cu_cnt >= 10.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.cu_cnt;
	QSETF(G->self, fld::nextthink, 821706, G->time + E(G->self)->cu_cnt);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:635
float cu_zombie_crucifix ()
{
	QCPP_ENTERF(23739, 7);
	float cu_lowflags, cu_hiflags;
	// cu_lowflags = self.spawnflags & 15;
	cu_lowflags = (float)((int)E(G->self)->spawnflags & (int)15.0f);
	// cu_hiflags = self.spawnflags - cu_lowflags;
	cu_hiflags = E(G->self)->spawnflags - cu_lowflags;
	// if (cu_lowflags & cu_SPAWN_CRUCIFIEDX)
	if ((float)((int)cu_lowflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_hiflags |= cu_SPAWN_CRUCIFIED;
		cu_hiflags = (float)((int)cu_hiflags | (int)G->FL_FORCEGRABBABLE_);
	}
	// cu_lowflags = floor((cu_lowflags / 2) + 0.5);
	cu_lowflags = qbi::floor((cu_lowflags / 2.0f) + 0.5f);
	// self.spawnflags = cu_lowflags + cu_hiflags;
	QSETF(G->self, fld::spawnflags, 821722, cu_lowflags + cu_hiflags);
	// return (self.spawnflags & cu_SPAWN_CRUCIFIED);
	return QRET((float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_));
}

// copper/cu_m_zombie.qc:652
void cu_monster_zombie_spawn ()
{
	QCPP_ENTERF(23740, 9);
	// self.classname = "monster_zombie";
	QSETI(G->self, fld::classname, 821727, QSTR(53635, "monster_zombie"));
	// self.cu_type = "zombie";
	QSETI(G->self, fld::cu_type, 821729, QSTR(55627, "zombie"));
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 821731, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/zombie.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55615, "progs/zombie.mdl"));
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "joins the Zombies";
		QSETI(G->self, fld::deathtype, 821739, QSTR(76074, "joins the Zombies"));
	}
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// if (self.spawnflags & cu_SPAWN_CRUCIFIED)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		// self.movetype = cu_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 821749, 0.0f);
		// self.use = cu_zombie_die;
		QSETI(G->self, fld::use, 821751, G->cu_zombie_die);
		// cu_zombie_cruc1 ();
		qc::cu_zombie_cruc1();
		// }
		QCPP_LEAVE(); return;
	}
	// self.health = 60;
	QSETF(G->self, fld::health, 821755, 60.0f);
	// if (self.spawnflags & cu_SPAWN_LYING) // lying in wait flag for zombehs
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.cu_th_stand = cu_zombie_layidle;
		QSETI(G->self, fld::cu_th_stand, 821761, G->cu_zombie_layidle);
		// self.cu_th_walk = cu_zombie_getupw;
		QSETI(G->self, fld::cu_th_walk, 821763, G->cu_zombie_getupw);
		// self.cu_th_run = cu_zombie_getup;
		QSETI(G->self, fld::cu_th_run, 821765, G->cu_zombie_getup);
		// self.frame = $paine12; // don't display frame 1 in the split second before first think
		QSETF(G->self, fld::frame, 821767, 173.0f);
		// else
		// self.cu_th_stand = cu_zombie_stand1;
	}
	else
	{
		QSETI(G->self, fld::cu_th_stand, 821770, G->cu_zombie_stand1);
		// self.cu_th_walk = cu_zombie_walk1;
		QSETI(G->self, fld::cu_th_walk, 821772, G->cu_zombie_walk1);
		// self.cu_th_run = cu_zombie_run1;
		QSETI(G->self, fld::cu_th_run, 821774, G->cu_zombie_run1);
		// self.cu_th_pain = cu_zombie_pain;
	}
	QSETI(G->self, fld::cu_th_pain, 821776, G->cu_zombie_pain);
	// self.cu_th_die = cu_zombie_die;
	QSETI(G->self, fld::cu_th_die, 821778, G->cu_zombie_die);
	// self.cu_th_missile = cu_zombie_missile;
	QSETI(G->self, fld::cu_th_missile, 821780, G->cu_zombie_missile);
	// self.cu_th_checkattack = cu_CheckAttack;
	QSETI(G->self, fld::cu_th_checkattack, 821782, G->cu_CheckAttack);
	// self.skin = 0;
	QSETF(G->self, fld::skin, 821784, 0.0f);
	// cu_walkmonster_start();
	qc::cu_walkmonster_start();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_zombie.qc:698
void cu_monster_zombie_spawner ()
{
	QCPP_ENTERF(23741, 2);
	// void() cu_monster_zombie_spawner = {cu_mon_spawner_use(cu_monster_zombie_spawn);}
	I(OFS_PARM0) = G->cu_monster_zombie_spawn;
	QCPP_CALL(821789, 1, qct::cu_mon_spawner_use);
	QCPP_LEAVE(); return;
}

/*cu:QUAKED monster_zombie (1 0 0) (-16 -16 -24) (16 16 32) CRUCIFIED AMBUSH LYING ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Zombie, 60 health points.  If crucified, stick the bounding box back 12 pixels into the wall to look right.

Flags:
"crucified" stick the bounding box 12 pixels back into a wall to look right.
"ambush" only wake up on seeing the player, not another monster getting angry
"lying" will spawn knocked down and will get up when awakened - good for hiding in water

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_zombie.qc:730
void cu_monster_zombie ()
{
	QCPP_ENTERF(23742, 1);
	float cu_crux, t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// float cu_crux = cu_zombie_crucifix();
	cu_crux = qc::cu_zombie_crucifix();
	// if (!cu_crux)
	if (!QI(cu_crux))
	{
		// if (cu_nomonster()) return;
		t0 = qc::cu_nomonster() != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// precache_model ("progs/zombie.mdl");
	}
	QBUILTIN(qb::precache_model, QSTR(55615, "progs/zombie.mdl"));
	// precache_model (VR_ModelOr("progs/zombienm.mdl", "progs/zombie.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(76072, "progs/zombienm.mdl"), QSTR(55615, "progs/zombie.mdl"))));
	// precache_model ("progs/h_zombie.mdl");
	QBUILTIN(qb::precache_model, QSTR(53720, "progs/h_zombie.mdl"));
	// precache_model (VR_ModelOr("progs/h_zombnm.mdl", "progs/h_zombie.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(76070, "progs/h_zombnm.mdl"), QSTR(53720, "progs/h_zombie.mdl"))));
	// precache_model ("progs/zom_gib.mdl");
	QBUILTIN(qb::precache_model, QSTR(55616, "progs/zom_gib.mdl"));
	// precache_sound ("zombie/z_idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(53636, "zombie/z_idle.wav"));
	// precache_sound ("zombie/z_idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55617, "zombie/z_idle1.wav"));
	// precache_sound ("zombie/z_shot1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55618, "zombie/z_shot1.wav"));
	// precache_sound ("zombie/z_gib.wav");
	QBUILTIN(qb::precache_sound, QSTR(55619, "zombie/z_gib.wav"));
	// precache_sound ("zombie/z_pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(55620, "zombie/z_pain.wav"));
	// precache_sound ("zombie/z_pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55621, "zombie/z_pain1.wav"));
	// precache_sound ("zombie/z_fall.wav");
	QBUILTIN(qb::precache_sound, QSTR(55622, "zombie/z_fall.wav"));
	// precache_sound ("zombie/z_miss.wav");
	QBUILTIN(qb::precache_sound, QSTR(55197, "zombie/z_miss.wav"));
	// precache_sound ("zombie/z_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// cu_precache_sound3 ("zombie/z_res.wav");
	qc::cu_precache_sound3(QSTR(76071, "zombie/z_res.wav"));
	// precache_sound ("zombie/idle_w2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55624, "zombie/idle_w2.wav"));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.cu_type = "zombie";
	QSETI(G->self, fld::cu_type, 821849, QSTR(55627, "zombie"));
	// if ( !cu_crux )
	if (!QI(cu_crux))
	{
		// if ( cu_monster_spawnsetup( cu_monster_zombie_spawner ) ) return;
		t0 = qc::cu_monster_spawnsetup(G->cu_monster_zombie_spawner) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// cu_addmonster(1);
		qc::cu_addmonster(1.0f);
	}
	// cu_monster_zombie_spawn();
	qc::cu_monster_zombie_spawn();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_zombie_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand1 ();
	QCPP_DONEG();
}
void cu_zombie_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand2 ();
	QCPP_DONEG();
}
void cu_zombie_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand3 ();
	QCPP_DONEG();
}
void cu_zombie_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand4 ();
	QCPP_DONEG();
}
void cu_zombie_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand5 ();
	QCPP_DONEG();
}
void cu_zombie_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand6 ();
	QCPP_DONEG();
}
void cu_zombie_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand7 ();
	QCPP_DONEG();
}
void cu_zombie_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand8 ();
	QCPP_DONEG();
}
void cu_zombie_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand9 ();
	QCPP_DONEG();
}
void cu_zombie_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand10 ();
	QCPP_DONEG();
}
void cu_zombie_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand11 ();
	QCPP_DONEG();
}
void cu_zombie_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand12 ();
	QCPP_DONEG();
}
void cu_zombie_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand13 ();
	QCPP_DONEG();
}
void cu_zombie_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand14 ();
	QCPP_DONEG();
}
void cu_zombie_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_stand15 ();
	QCPP_DONEG();
}
void cu_zombie_cruc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc1 ();
	QCPP_DONEG();
}
void cu_zombie_cruc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc2 ();
	QCPP_DONEG();
}
void cu_zombie_cruc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc3 ();
	QCPP_DONEG();
}
void cu_zombie_cruc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc4 ();
	QCPP_DONEG();
}
void cu_zombie_cruc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc5 ();
	QCPP_DONEG();
}
void cu_zombie_cruc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_cruc6 ();
	QCPP_DONEG();
}
void cu_zombie_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk1 ();
	QCPP_DONEG();
}
void cu_zombie_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk2 ();
	QCPP_DONEG();
}
void cu_zombie_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk3 ();
	QCPP_DONEG();
}
void cu_zombie_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk4 ();
	QCPP_DONEG();
}
void cu_zombie_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk5 ();
	QCPP_DONEG();
}
void cu_zombie_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk6 ();
	QCPP_DONEG();
}
void cu_zombie_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk7 ();
	QCPP_DONEG();
}
void cu_zombie_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk8 ();
	QCPP_DONEG();
}
void cu_zombie_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk9 ();
	QCPP_DONEG();
}
void cu_zombie_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk10 ();
	QCPP_DONEG();
}
void cu_zombie_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk11 ();
	QCPP_DONEG();
}
void cu_zombie_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk12 ();
	QCPP_DONEG();
}
void cu_zombie_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk13 ();
	QCPP_DONEG();
}
void cu_zombie_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk14 ();
	QCPP_DONEG();
}
void cu_zombie_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk15 ();
	QCPP_DONEG();
}
void cu_zombie_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk16 ();
	QCPP_DONEG();
}
void cu_zombie_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk17 ();
	QCPP_DONEG();
}
void cu_zombie_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk18 ();
	QCPP_DONEG();
}
void cu_zombie_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_walk19 ();
	QCPP_DONEG();
}
void cu_zombie_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run1 ();
	QCPP_DONEG();
}
void cu_zombie_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run2 ();
	QCPP_DONEG();
}
void cu_zombie_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run3 ();
	QCPP_DONEG();
}
void cu_zombie_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run4 ();
	QCPP_DONEG();
}
void cu_zombie_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run5 ();
	QCPP_DONEG();
}
void cu_zombie_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run6 ();
	QCPP_DONEG();
}
void cu_zombie_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run7 ();
	QCPP_DONEG();
}
void cu_zombie_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run8 ();
	QCPP_DONEG();
}
void cu_zombie_run9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run9 ();
	QCPP_DONEG();
}
void cu_zombie_run10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run10 ();
	QCPP_DONEG();
}
void cu_zombie_run11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run11 ();
	QCPP_DONEG();
}
void cu_zombie_run12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run12 ();
	QCPP_DONEG();
}
void cu_zombie_run13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run13 ();
	QCPP_DONEG();
}
void cu_zombie_run14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run14 ();
	QCPP_DONEG();
}
void cu_zombie_run15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run15 ();
	QCPP_DONEG();
}
void cu_zombie_run16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run16 ();
	QCPP_DONEG();
}
void cu_zombie_run17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run17 ();
	QCPP_DONEG();
}
void cu_zombie_run18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_run18 ();
	QCPP_DONEG();
}
void cu_ZombieGrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_ZombieGrenadeTouch ();
	QCPP_DONEG();
}
void cu_ZombieFireGrenade ()
{
	float *const qg = qcvm->globals;
	qc::cu_ZombieFireGrenade (QV(OFS_PARM0));
	QCPP_DONEG();
}
void cu_zombie_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta1 ();
	QCPP_DONEG();
}
void cu_zombie_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta2 ();
	QCPP_DONEG();
}
void cu_zombie_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta3 ();
	QCPP_DONEG();
}
void cu_zombie_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta4 ();
	QCPP_DONEG();
}
void cu_zombie_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta5 ();
	QCPP_DONEG();
}
void cu_zombie_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta6 ();
	QCPP_DONEG();
}
void cu_zombie_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta7 ();
	QCPP_DONEG();
}
void cu_zombie_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta8 ();
	QCPP_DONEG();
}
void cu_zombie_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta9 ();
	QCPP_DONEG();
}
void cu_zombie_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta10 ();
	QCPP_DONEG();
}
void cu_zombie_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta11 ();
	QCPP_DONEG();
}
void cu_zombie_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta12 ();
	QCPP_DONEG();
}
void cu_zombie_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_atta13 ();
	QCPP_DONEG();
}
void cu_zombie_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb1 ();
	QCPP_DONEG();
}
void cu_zombie_attb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb2 ();
	QCPP_DONEG();
}
void cu_zombie_attb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb3 ();
	QCPP_DONEG();
}
void cu_zombie_attb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb4 ();
	QCPP_DONEG();
}
void cu_zombie_attb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb5 ();
	QCPP_DONEG();
}
void cu_zombie_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb6 ();
	QCPP_DONEG();
}
void cu_zombie_attb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb7 ();
	QCPP_DONEG();
}
void cu_zombie_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb8 ();
	QCPP_DONEG();
}
void cu_zombie_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb9 ();
	QCPP_DONEG();
}
void cu_zombie_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb10 ();
	QCPP_DONEG();
}
void cu_zombie_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb11 ();
	QCPP_DONEG();
}
void cu_zombie_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb12 ();
	QCPP_DONEG();
}
void cu_zombie_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb13 ();
	QCPP_DONEG();
}
void cu_zombie_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attb14 ();
	QCPP_DONEG();
}
void cu_zombie_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc1 ();
	QCPP_DONEG();
}
void cu_zombie_attc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc2 ();
	QCPP_DONEG();
}
void cu_zombie_attc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc3 ();
	QCPP_DONEG();
}
void cu_zombie_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc4 ();
	QCPP_DONEG();
}
void cu_zombie_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc5 ();
	QCPP_DONEG();
}
void cu_zombie_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc6 ();
	QCPP_DONEG();
}
void cu_zombie_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc7 ();
	QCPP_DONEG();
}
void cu_zombie_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc8 ();
	QCPP_DONEG();
}
void cu_zombie_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc9 ();
	QCPP_DONEG();
}
void cu_zombie_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc10 ();
	QCPP_DONEG();
}
void cu_zombie_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc11 ();
	QCPP_DONEG();
}
void cu_zombie_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_attc12 ();
	QCPP_DONEG();
}
void cu_zombie_missile ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_missile ();
	QCPP_DONEG();
}
void cu_zombie_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina1 ();
	QCPP_DONEG();
}
void cu_zombie_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina2 ();
	QCPP_DONEG();
}
void cu_zombie_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina3 ();
	QCPP_DONEG();
}
void cu_zombie_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina4 ();
	QCPP_DONEG();
}
void cu_zombie_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina5 ();
	QCPP_DONEG();
}
void cu_zombie_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina6 ();
	QCPP_DONEG();
}
void cu_zombie_paina7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina7 ();
	QCPP_DONEG();
}
void cu_zombie_paina8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina8 ();
	QCPP_DONEG();
}
void cu_zombie_paina9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina9 ();
	QCPP_DONEG();
}
void cu_zombie_paina10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina10 ();
	QCPP_DONEG();
}
void cu_zombie_paina11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina11 ();
	QCPP_DONEG();
}
void cu_zombie_paina12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paina12 ();
	QCPP_DONEG();
}
void cu_zombie_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb1 ();
	QCPP_DONEG();
}
void cu_zombie_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb2 ();
	QCPP_DONEG();
}
void cu_zombie_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb3 ();
	QCPP_DONEG();
}
void cu_zombie_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb4 ();
	QCPP_DONEG();
}
void cu_zombie_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb5 ();
	QCPP_DONEG();
}
void cu_zombie_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb6 ();
	QCPP_DONEG();
}
void cu_zombie_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb7 ();
	QCPP_DONEG();
}
void cu_zombie_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb8 ();
	QCPP_DONEG();
}
void cu_zombie_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb9 ();
	QCPP_DONEG();
}
void cu_zombie_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb10 ();
	QCPP_DONEG();
}
void cu_zombie_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb11 ();
	QCPP_DONEG();
}
void cu_zombie_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb12 ();
	QCPP_DONEG();
}
void cu_zombie_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb13 ();
	QCPP_DONEG();
}
void cu_zombie_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb14 ();
	QCPP_DONEG();
}
void cu_zombie_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb15 ();
	QCPP_DONEG();
}
void cu_zombie_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb16 ();
	QCPP_DONEG();
}
void cu_zombie_painb17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb17 ();
	QCPP_DONEG();
}
void cu_zombie_painb18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb18 ();
	QCPP_DONEG();
}
void cu_zombie_painb19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb19 ();
	QCPP_DONEG();
}
void cu_zombie_painb20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb20 ();
	QCPP_DONEG();
}
void cu_zombie_painb21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb21 ();
	QCPP_DONEG();
}
void cu_zombie_painb22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb22 ();
	QCPP_DONEG();
}
void cu_zombie_painb23 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb23 ();
	QCPP_DONEG();
}
void cu_zombie_painb24 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb24 ();
	QCPP_DONEG();
}
void cu_zombie_painb25 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb25 ();
	QCPP_DONEG();
}
void cu_zombie_painb26 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb26 ();
	QCPP_DONEG();
}
void cu_zombie_painb27 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb27 ();
	QCPP_DONEG();
}
void cu_zombie_painb28 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painb28 ();
	QCPP_DONEG();
}
void cu_zombie_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc1 ();
	QCPP_DONEG();
}
void cu_zombie_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc2 ();
	QCPP_DONEG();
}
void cu_zombie_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc3 ();
	QCPP_DONEG();
}
void cu_zombie_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc4 ();
	QCPP_DONEG();
}
void cu_zombie_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc5 ();
	QCPP_DONEG();
}
void cu_zombie_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc6 ();
	QCPP_DONEG();
}
void cu_zombie_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc7 ();
	QCPP_DONEG();
}
void cu_zombie_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc8 ();
	QCPP_DONEG();
}
void cu_zombie_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc9 ();
	QCPP_DONEG();
}
void cu_zombie_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc10 ();
	QCPP_DONEG();
}
void cu_zombie_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc11 ();
	QCPP_DONEG();
}
void cu_zombie_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc12 ();
	QCPP_DONEG();
}
void cu_zombie_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc13 ();
	QCPP_DONEG();
}
void cu_zombie_painc14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc14 ();
	QCPP_DONEG();
}
void cu_zombie_painc15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc15 ();
	QCPP_DONEG();
}
void cu_zombie_painc16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc16 ();
	QCPP_DONEG();
}
void cu_zombie_painc17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc17 ();
	QCPP_DONEG();
}
void cu_zombie_painc18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_painc18 ();
	QCPP_DONEG();
}
void cu_zombie_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind1 ();
	QCPP_DONEG();
}
void cu_zombie_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind2 ();
	QCPP_DONEG();
}
void cu_zombie_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind3 ();
	QCPP_DONEG();
}
void cu_zombie_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind4 ();
	QCPP_DONEG();
}
void cu_zombie_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind5 ();
	QCPP_DONEG();
}
void cu_zombie_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind6 ();
	QCPP_DONEG();
}
void cu_zombie_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind7 ();
	QCPP_DONEG();
}
void cu_zombie_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind8 ();
	QCPP_DONEG();
}
void cu_zombie_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind9 ();
	QCPP_DONEG();
}
void cu_zombie_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind10 ();
	QCPP_DONEG();
}
void cu_zombie_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind11 ();
	QCPP_DONEG();
}
void cu_zombie_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind12 ();
	QCPP_DONEG();
}
void cu_zombie_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paind13 ();
	QCPP_DONEG();
}
void cu_zombie_forget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_zombie_forget (I(OFS_PARM0), I(OFS_PARM1));
}
void cu_zombie_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine1 ();
	QCPP_DONEG();
}
void cu_zombie_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine2 ();
	QCPP_DONEG();
}
void cu_zombie_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine3 ();
	QCPP_DONEG();
}
void cu_zombie_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine4 ();
	QCPP_DONEG();
}
void cu_zombie_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine5 ();
	QCPP_DONEG();
}
void cu_zombie_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine6 ();
	QCPP_DONEG();
}
void cu_zombie_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine7 ();
	QCPP_DONEG();
}
void cu_zombie_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine8 ();
	QCPP_DONEG();
}
void cu_zombie_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine9 ();
	QCPP_DONEG();
}
void cu_zombie_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine10 ();
	QCPP_DONEG();
}
void cu_zombie_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine11 ();
	QCPP_DONEG();
}
void cu_zombie_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine12 ();
	QCPP_DONEG();
}
void cu_zombie_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine13 ();
	QCPP_DONEG();
}
void cu_zombie_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine14 ();
	QCPP_DONEG();
}
void cu_zombie_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine15 ();
	QCPP_DONEG();
}
void cu_zombie_paine16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine16 ();
	QCPP_DONEG();
}
void cu_zombie_paine17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine17 ();
	QCPP_DONEG();
}
void cu_zombie_paine18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine18 ();
	QCPP_DONEG();
}
void cu_zombie_paine19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine19 ();
	QCPP_DONEG();
}
void cu_zombie_paine20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine20 ();
	QCPP_DONEG();
}
void cu_zombie_paine21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine21 ();
	QCPP_DONEG();
}
void cu_zombie_paine22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine22 ();
	QCPP_DONEG();
}
void cu_zombie_paine23 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine23 ();
	QCPP_DONEG();
}
void cu_zombie_paine24 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine24 ();
	QCPP_DONEG();
}
void cu_zombie_paine25 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine25 ();
	QCPP_DONEG();
}
void cu_zombie_paine26 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine26 ();
	QCPP_DONEG();
}
void cu_zombie_paine27 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine27 ();
	QCPP_DONEG();
}
void cu_zombie_paine28 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine28 ();
	QCPP_DONEG();
}
void cu_zombie_paine29 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine29 ();
	QCPP_DONEG();
}
void cu_zombie_paine30 ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_paine30 ();
	QCPP_DONEG();
}
void cu_zombie_try_stand ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_try_stand (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_zombie_layidle ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_layidle ();
	QCPP_DONEG();
}
void cu_zombie_getup ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_getup ();
	QCPP_DONEG();
}
void cu_zombie_getupw ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_getupw ();
	QCPP_DONEG();
}
void cu_zombie_knockdown ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_knockdown (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_zombie_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_zombie_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_die ();
	QCPP_DONEG();
}
void cu_zombie_return ()
{
	float *const qg = qcvm->globals;
	qc::cu_zombie_return ();
	QCPP_DONEG();
}
void cu_zombie_crucifix ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_zombie_crucifix ();
}
void cu_monster_zombie_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_zombie_spawn ();
	QCPP_DONEG();
}
void cu_monster_zombie_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_zombie_spawner ();
	QCPP_DONEG();
}
void cu_monster_zombie ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_zombie ();
	QCPP_DONEG();
}
} // namespace qct
