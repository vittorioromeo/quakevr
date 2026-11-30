// rogue_lavaman.cpp -- the game code of QuakeC's rogue_lavaman.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_lavaman.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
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
constexpr int enemy = 75;
constexpr int movetarget = 516;
constexpr int goalentity = 88;
constexpr int count = 527;
constexpr int pain_finished = 476;
constexpr int origin = 10;
constexpr int owner = 95;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int angles = 19;
constexpr int touch = 42;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int takedamage = 59;
constexpr int flags = 76;
constexpr int ideal_yaw = 85;
constexpr int yaw_speed = 86;
constexpr int view_ofs = 62;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int th_melee = 466;
constexpr int use = 43;
constexpr int mg3_lavaman = 709;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
constexpr int find = 17;
constexpr int WriteVec3 = 273;
constexpr int remove = 14;
constexpr int pointcontents = 36;
constexpr int makevectors = 2;
constexpr int bprint = 21;
constexpr int spawn = 13;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int droptofloor = 30;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// rogue_lavaman.qc:43
float LavaManCheckAttack ()
{
	QCPP_ENTERF(7399, 1);
	float ternary;
	int targ;
	glm::vec3 spot1, v0;
	// ai_face();
	qc::ai_face();
	// targ = self.enemy;
	targ = E(G->self)->enemy;
	// spot1 = self.origin + '0 0 64';
	spot1 = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 64.0f);
	// visible(targ);
	qc::visible(targ);
	// traceline(spot1, VR_AI_Origin(targ), self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(targ));
	v0 = QV(OFS_RETURN);
	if (E(G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::traceline, spot1, v0, ternary, G->self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return QRET(0.0f);
	}
	// if(trace_ent != targ)
	if (G->trace_ent != targ)
	{
		// return FALSE;            // don't have a clear shot
		return QRET(0.0f);
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// self.th_missile ();
	QCALLD(E(G->self)->th_missile);
	// SUB_AttackFinished (1 + random());
	qc::SUB_AttackFinished(1.0f + qbi::random());
	// return TRUE;
	return QRET(G->TRUE_);
}

// rogue_lavaman.qc:74
void lavaman_hunt ()
{
	QCPP_ENTERF(7400, 4);
	int possibleEnemy;
	glm::vec3 viewPoint;
	// if(self.enemy.health <= 0)
	if (E(E(G->self)->enemy)->health <= 0.0f)
	{
		// viewPoint = self.origin + '0 0 96';
		viewPoint = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 96.0f);
		// possibleEnemy = VR_NextPlayer(self.enemy);
		possibleEnemy = QBUILTINI(qb::find, E(G->self)->enemy, fld::classname, QSTR(53483, "player"));
		// traceline (viewPoint, possibleEnemy.origin, TRUE, world);
		QBUILTIN(qb::traceline, viewPoint, E(possibleEnemy)->origin, G->TRUE_, G->world);
		// if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// self.enemy = possibleEnemy;
			QSETI(G->self, fld::enemy, 382948, possibleEnemy);
		}
		// if(self.enemy)
	}
	if (E(G->self)->enemy)
	{
		// ai_face();
		qc::ai_face();
		// self.movetarget = self.enemy;
		QSETI(G->self, fld::movetarget, 382954, E(G->self)->enemy);
		// self.goalentity = self.enemy;
		QSETI(G->self, fld::goalentity, 382957, E(G->self)->enemy);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:102
void lavaman_rise1 ()
{
	QCPP_ENTERF(7401, 7);
	// void() lavaman_rise1    =[    $rise1, lavaman_rise2 ]
	QCPP_STATE(0.0f, G->lavaman_rise2);
	// { sound(self, CHAN_WEAPON, "boss1/out1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(61922, "boss1/out1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(382966, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:105
void lavaman_rise2 ()
{
	QCPP_ENTERF(7402, 7);
	// void() lavaman_rise2    =[    $rise2, lavaman_rise3 ]
	QCPP_STATE(1.0f, G->lavaman_rise3);
	// sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM); };
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(61923, "boss1/sight1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(382974, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:108
void lavaman_rise3 ()
{
	QCPP_ENTERF(7403, 2);
	// void() lavaman_rise3    =[    $rise3, lavaman_rise4 ] {};
	QCPP_STATE(2.0f, G->lavaman_rise4);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:109
void lavaman_rise4 ()
{
	QCPP_ENTERF(7404, 2);
	// void() lavaman_rise4    =[    $rise4, lavaman_rise5 ] {};
	QCPP_STATE(3.0f, G->lavaman_rise5);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:110
void lavaman_rise5 ()
{
	QCPP_ENTERF(7405, 2);
	// void() lavaman_rise5    =[    $rise5, lavaman_rise6 ] {};
	QCPP_STATE(4.0f, G->lavaman_rise6);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:111
void lavaman_rise6 ()
{
	QCPP_ENTERF(7406, 2);
	// void() lavaman_rise6    =[    $rise6, lavaman_rise7 ] {};
	QCPP_STATE(5.0f, G->lavaman_rise7);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:112
void lavaman_rise7 ()
{
	QCPP_ENTERF(7407, 2);
	// void() lavaman_rise7    =[    $rise7, lavaman_rise8 ] {};
	QCPP_STATE(6.0f, G->lavaman_rise8);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:113
void lavaman_rise8 ()
{
	QCPP_ENTERF(7408, 2);
	// void() lavaman_rise8    =[    $rise8, lavaman_rise9 ] {};
	QCPP_STATE(7.0f, G->lavaman_rise9);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:114
void lavaman_rise9 ()
{
	QCPP_ENTERF(7409, 2);
	// void() lavaman_rise9    =[    $rise9, lavaman_rise10 ] {};
	QCPP_STATE(8.0f, G->lavaman_rise10);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:115
void lavaman_rise10 ()
{
	QCPP_ENTERF(7410, 2);
	// void() lavaman_rise10    =[    $rise10, lavaman_rise11 ] {};
	QCPP_STATE(9.0f, G->lavaman_rise11);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:116
void lavaman_rise11 ()
{
	QCPP_ENTERF(7411, 2);
	// void() lavaman_rise11    =[    $rise11, lavaman_rise12 ] {};
	QCPP_STATE(10.0f, G->lavaman_rise12);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:117
void lavaman_rise12 ()
{
	QCPP_ENTERF(7412, 2);
	// void() lavaman_rise12    =[    $rise12, lavaman_rise13 ] {};
	QCPP_STATE(11.0f, G->lavaman_rise13);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:118
void lavaman_rise13 ()
{
	QCPP_ENTERF(7413, 2);
	// void() lavaman_rise13    =[    $rise13, lavaman_rise14 ] {};
	QCPP_STATE(12.0f, G->lavaman_rise14);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:119
void lavaman_rise14 ()
{
	QCPP_ENTERF(7414, 2);
	// void() lavaman_rise14    =[    $rise14, lavaman_rise15 ] {};
	QCPP_STATE(13.0f, G->lavaman_rise15);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:120
void lavaman_rise15 ()
{
	QCPP_ENTERF(7415, 2);
	// void() lavaman_rise15    =[    $rise15, lavaman_rise16 ] {};
	QCPP_STATE(14.0f, G->lavaman_rise16);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:121
void lavaman_rise16 ()
{
	QCPP_ENTERF(7416, 2);
	// void() lavaman_rise16    =[    $rise16, lavaman_rise17 ] {};
	QCPP_STATE(15.0f, G->lavaman_rise17);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:122
void lavaman_rise17 ()
{
	QCPP_ENTERF(7417, 2);
	// void() lavaman_rise17    =[    $rise17, lavaman_fire1 ] {};
	QCPP_STATE(16.0f, G->lavaman_fire1);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:127
void lavaman_stand ()
{
	QCPP_ENTERF(7418, 2);
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// LavaManCheckAttack();
		qc::LavaManCheckAttack();
		// else
		// lavaman_hunt();
	}
	else
	{
		qc::lavaman_hunt();
		// ai_stand ();
	}
	qc::ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:136
void lavaman_idle1 ()
{
	QCPP_ENTERF(7419, 2);
	bool t0;
	// void() lavaman_idle1    =[    $walk1, lavaman_idle2 ]
	QCPP_STATE(17.0f, G->lavaman_idle2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(61923, "boss1/sight1.wav"), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:142
void lavaman_idle2 ()
{
	QCPP_ENTERF(7420, 2);
	// void() lavaman_idle2    =[    $walk2, lavaman_idle3 ] {lavaman_stand();};
	QCPP_STATE(18.0f, G->lavaman_idle3);
	QCPP_CALL(383025, 0, qct::lavaman_stand);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:143
void lavaman_idle3 ()
{
	QCPP_ENTERF(7421, 2);
	// void() lavaman_idle3    =[    $walk3, lavaman_idle4 ] {lavaman_stand();};
	QCPP_STATE(19.0f, G->lavaman_idle4);
	QCPP_CALL(383028, 0, qct::lavaman_stand);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:144
void lavaman_idle4 ()
{
	QCPP_ENTERF(7422, 2);
	// void() lavaman_idle4    =[    $walk4, lavaman_idle5 ] {lavaman_stand();};
	QCPP_STATE(20.0f, G->lavaman_idle5);
	QCPP_CALL(383031, 0, qct::lavaman_stand);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:145
void lavaman_idle5 ()
{
	QCPP_ENTERF(7423, 2);
	// void() lavaman_idle5    =[    $walk5, lavaman_idle6 ] {lavaman_stand();};
	QCPP_STATE(21.0f, G->lavaman_idle6);
	QCPP_CALL(383034, 0, qct::lavaman_stand);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:146
void lavaman_idle6 ()
{
	QCPP_ENTERF(7424, 2);
	// void() lavaman_idle6    =[    $walk4, lavaman_idle7 ] {lavaman_stand();};
	QCPP_STATE(20.0f, G->lavaman_idle7);
	QCPP_CALL(383037, 0, qct::lavaman_stand);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:147
void lavaman_idle7 ()
{
	QCPP_ENTERF(7425, 2);
	// void() lavaman_idle7    =[    $walk3, lavaman_idle8 ] {lavaman_stand();};
	QCPP_STATE(19.0f, G->lavaman_idle8);
	QCPP_CALL(383040, 0, qct::lavaman_stand);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:148
void lavaman_idle8 ()
{
	QCPP_ENTERF(7426, 2);
	// void() lavaman_idle8    =[    $walk2, lavaman_idle9 ] {lavaman_stand();};
	QCPP_STATE(18.0f, G->lavaman_idle9);
	QCPP_CALL(383043, 0, qct::lavaman_stand);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:149
void lavaman_idle9 ()
{
	QCPP_ENTERF(7427, 2);
	// void() lavaman_idle9    =[    $walk1, lavaman_idle1 ] {lavaman_stand();};
	QCPP_STATE(17.0f, G->lavaman_idle1);
	QCPP_CALL(383046, 0, qct::lavaman_stand);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:154
void lavaman_walk ()
{
	QCPP_ENTERF(7428, 2);
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// LavaManCheckAttack();
		qc::LavaManCheckAttack();
		// else
		// lavaman_hunt();
	}
	else
	{
		qc::lavaman_hunt();
		// ai_walk (2);
	}
	qc::ai_walk(2.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:162
void lavaman_walk1 ()
{
	QCPP_ENTERF(7429, 2);
	// void() lavaman_walk1    =[    $walk1, lavaman_walk2 ] {lavaman_walk();};
	QCPP_STATE(17.0f, G->lavaman_walk2);
	QCPP_CALL(383057, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:163
void lavaman_walk2 ()
{
	QCPP_ENTERF(7430, 2);
	// void() lavaman_walk2    =[    $walk2, lavaman_walk3 ] {lavaman_walk();};
	QCPP_STATE(18.0f, G->lavaman_walk3);
	QCPP_CALL(383060, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:164
void lavaman_walk3 ()
{
	QCPP_ENTERF(7431, 2);
	// void() lavaman_walk3    =[    $walk3, lavaman_walk4 ] {lavaman_walk();};
	QCPP_STATE(19.0f, G->lavaman_walk4);
	QCPP_CALL(383063, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:165
void lavaman_walk4 ()
{
	QCPP_ENTERF(7432, 2);
	// void() lavaman_walk4    =[    $walk4, lavaman_walk5 ] {lavaman_walk();};
	QCPP_STATE(20.0f, G->lavaman_walk5);
	QCPP_CALL(383066, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:166
void lavaman_walk5 ()
{
	QCPP_ENTERF(7433, 2);
	// void() lavaman_walk5    =[    $walk5, lavaman_walk6 ] {lavaman_walk();};
	QCPP_STATE(21.0f, G->lavaman_walk6);
	QCPP_CALL(383069, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:167
void lavaman_walk6 ()
{
	QCPP_ENTERF(7434, 2);
	// void() lavaman_walk6    =[    $walk6, lavaman_walk7 ] {lavaman_walk();};
	QCPP_STATE(22.0f, G->lavaman_walk7);
	QCPP_CALL(383072, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:168
void lavaman_walk7 ()
{
	QCPP_ENTERF(7435, 2);
	// void() lavaman_walk7    =[    $walk7, lavaman_walk8 ] {lavaman_walk();};
	QCPP_STATE(23.0f, G->lavaman_walk8);
	QCPP_CALL(383075, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:169
void lavaman_walk8 ()
{
	QCPP_ENTERF(7436, 2);
	// void() lavaman_walk8    =[    $walk8, lavaman_walk9 ] {lavaman_walk();};
	QCPP_STATE(24.0f, G->lavaman_walk9);
	QCPP_CALL(383078, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:170
void lavaman_walk9 ()
{
	QCPP_ENTERF(7437, 2);
	// void() lavaman_walk9    =[    $walk9, lavaman_walk10 ] {lavaman_walk();};
	QCPP_STATE(25.0f, G->lavaman_walk10);
	QCPP_CALL(383081, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:171
void lavaman_walk10 ()
{
	QCPP_ENTERF(7438, 2);
	// void() lavaman_walk10    =[    $walk10, lavaman_walk11 ] {lavaman_walk();};
	QCPP_STATE(26.0f, G->lavaman_walk11);
	QCPP_CALL(383084, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:172
void lavaman_walk11 ()
{
	QCPP_ENTERF(7439, 2);
	// void() lavaman_walk11    =[    $walk11, lavaman_walk12 ] {lavaman_walk();};
	QCPP_STATE(27.0f, G->lavaman_walk12);
	QCPP_CALL(383087, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:173
void lavaman_walk12 ()
{
	QCPP_ENTERF(7440, 2);
	// void() lavaman_walk12    =[    $walk12, lavaman_walk13 ] {lavaman_walk();};
	QCPP_STATE(28.0f, G->lavaman_walk13);
	QCPP_CALL(383090, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:174
void lavaman_walk13 ()
{
	QCPP_ENTERF(7441, 2);
	// void() lavaman_walk13    =[    $walk13, lavaman_walk14 ] {lavaman_walk();};
	QCPP_STATE(29.0f, G->lavaman_walk14);
	QCPP_CALL(383093, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:175
void lavaman_walk14 ()
{
	QCPP_ENTERF(7442, 2);
	// void() lavaman_walk14    =[    $walk14, lavaman_walk15 ] {lavaman_walk();};
	QCPP_STATE(30.0f, G->lavaman_walk15);
	QCPP_CALL(383096, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:176
void lavaman_walk15 ()
{
	QCPP_ENTERF(7443, 2);
	// void() lavaman_walk15    =[    $walk15, lavaman_walk16 ] {lavaman_walk();};
	QCPP_STATE(31.0f, G->lavaman_walk16);
	QCPP_CALL(383099, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:177
void lavaman_walk16 ()
{
	QCPP_ENTERF(7444, 2);
	// void() lavaman_walk16    =[    $walk16, lavaman_walk17 ] {lavaman_walk();};
	QCPP_STATE(32.0f, G->lavaman_walk17);
	QCPP_CALL(383102, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:178
void lavaman_walk17 ()
{
	QCPP_ENTERF(7445, 2);
	// void() lavaman_walk17    =[    $walk17, lavaman_walk18 ] {lavaman_walk();};
	QCPP_STATE(33.0f, G->lavaman_walk18);
	QCPP_CALL(383105, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:179
void lavaman_walk18 ()
{
	QCPP_ENTERF(7446, 2);
	// void() lavaman_walk18    =[    $walk18, lavaman_walk19 ] {lavaman_walk();};
	QCPP_STATE(34.0f, G->lavaman_walk19);
	QCPP_CALL(383108, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:180
void lavaman_walk19 ()
{
	QCPP_ENTERF(7447, 2);
	// void() lavaman_walk19    =[    $walk19, lavaman_walk20 ] {lavaman_walk();};
	QCPP_STATE(35.0f, G->lavaman_walk20);
	QCPP_CALL(383111, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:181
void lavaman_walk20 ()
{
	QCPP_ENTERF(7448, 2);
	// void() lavaman_walk20    =[    $walk20, lavaman_walk21 ] {lavaman_walk();};
	QCPP_STATE(36.0f, G->lavaman_walk21);
	QCPP_CALL(383114, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:182
void lavaman_walk21 ()
{
	QCPP_ENTERF(7449, 2);
	// void() lavaman_walk21    =[    $walk21, lavaman_walk22 ] {lavaman_walk();};
	QCPP_STATE(37.0f, G->lavaman_walk22);
	QCPP_CALL(383117, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:183
void lavaman_walk22 ()
{
	QCPP_ENTERF(7450, 2);
	// void() lavaman_walk22    =[    $walk22, lavaman_walk23 ] {lavaman_walk();};
	QCPP_STATE(38.0f, G->lavaman_walk23);
	QCPP_CALL(383120, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:184
void lavaman_walk23 ()
{
	QCPP_ENTERF(7451, 2);
	// void() lavaman_walk23    =[    $walk23, lavaman_walk24 ] {lavaman_walk();};
	QCPP_STATE(39.0f, G->lavaman_walk24);
	QCPP_CALL(383123, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:185
void lavaman_walk24 ()
{
	QCPP_ENTERF(7452, 2);
	// void() lavaman_walk24    =[    $walk24, lavaman_walk25 ] {lavaman_walk();};
	QCPP_STATE(40.0f, G->lavaman_walk25);
	QCPP_CALL(383126, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:186
void lavaman_walk25 ()
{
	QCPP_ENTERF(7453, 2);
	// void() lavaman_walk25    =[    $walk25, lavaman_walk26 ] {lavaman_walk();};
	QCPP_STATE(41.0f, G->lavaman_walk26);
	QCPP_CALL(383129, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:187
void lavaman_walk26 ()
{
	QCPP_ENTERF(7454, 2);
	// void() lavaman_walk26    =[    $walk26, lavaman_walk27 ] {lavaman_walk();};
	QCPP_STATE(42.0f, G->lavaman_walk27);
	QCPP_CALL(383132, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:188
void lavaman_walk27 ()
{
	QCPP_ENTERF(7455, 2);
	// void() lavaman_walk27    =[    $walk27, lavaman_walk28 ] {lavaman_walk();};
	QCPP_STATE(43.0f, G->lavaman_walk28);
	QCPP_CALL(383135, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:189
void lavaman_walk28 ()
{
	QCPP_ENTERF(7456, 2);
	// void() lavaman_walk28    =[    $walk28, lavaman_walk29 ] {lavaman_walk();};
	QCPP_STATE(44.0f, G->lavaman_walk29);
	QCPP_CALL(383138, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:190
void lavaman_walk29 ()
{
	QCPP_ENTERF(7457, 2);
	// void() lavaman_walk29    =[    $walk29, lavaman_walk30 ] {lavaman_walk();};
	QCPP_STATE(45.0f, G->lavaman_walk30);
	QCPP_CALL(383141, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:191
void lavaman_walk30 ()
{
	QCPP_ENTERF(7458, 2);
	// void() lavaman_walk30    =[    $walk30, lavaman_walk31 ] {lavaman_walk();};
	QCPP_STATE(46.0f, G->lavaman_walk31);
	QCPP_CALL(383144, 0, qct::lavaman_walk);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:192
void lavaman_walk31 ()
{
	QCPP_ENTERF(7459, 2);
	// void() lavaman_walk31    =[    $walk31, lavaman_walk1 ] {};
	QCPP_STATE(47.0f, G->lavaman_walk1);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:195
void lavaman_run ()
{
	QCPP_ENTERF(7460, 2);
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// LavaManCheckAttack();
		qc::LavaManCheckAttack();
		// else
		// lavaman_hunt();
	}
	else
	{
		qc::lavaman_hunt();
		// ai_run (2);
	}
	qc::ai_run(2.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:203
void lavaman_run1 ()
{
	QCPP_ENTERF(7461, 2);
	// void() lavaman_run1    =[    $walk1, lavaman_run2 ] {lavaman_run();};
	QCPP_STATE(17.0f, G->lavaman_run2);
	QCPP_CALL(383157, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:204
void lavaman_run2 ()
{
	QCPP_ENTERF(7462, 2);
	// void() lavaman_run2    =[    $walk2, lavaman_run3 ] {lavaman_run();};
	QCPP_STATE(18.0f, G->lavaman_run3);
	QCPP_CALL(383160, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:205
void lavaman_run3 ()
{
	QCPP_ENTERF(7463, 2);
	// void() lavaman_run3    =[    $walk3, lavaman_run4 ] {lavaman_run();};
	QCPP_STATE(19.0f, G->lavaman_run4);
	QCPP_CALL(383163, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:206
void lavaman_run4 ()
{
	QCPP_ENTERF(7464, 2);
	// void() lavaman_run4    =[    $walk4, lavaman_run5 ] {lavaman_run();};
	QCPP_STATE(20.0f, G->lavaman_run5);
	QCPP_CALL(383166, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:207
void lavaman_run5 ()
{
	QCPP_ENTERF(7465, 2);
	// void() lavaman_run5    =[    $walk5, lavaman_run6 ] {lavaman_run();};
	QCPP_STATE(21.0f, G->lavaman_run6);
	QCPP_CALL(383169, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:208
void lavaman_run6 ()
{
	QCPP_ENTERF(7466, 2);
	// void() lavaman_run6    =[    $walk6, lavaman_run7 ] {lavaman_run();};
	QCPP_STATE(22.0f, G->lavaman_run7);
	QCPP_CALL(383172, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:209
void lavaman_run7 ()
{
	QCPP_ENTERF(7467, 2);
	// void() lavaman_run7    =[    $walk7, lavaman_run8 ] {lavaman_run();};
	QCPP_STATE(23.0f, G->lavaman_run8);
	QCPP_CALL(383175, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:210
void lavaman_run8 ()
{
	QCPP_ENTERF(7468, 2);
	// void() lavaman_run8    =[    $walk8, lavaman_run9 ] {lavaman_run();};
	QCPP_STATE(24.0f, G->lavaman_run9);
	QCPP_CALL(383178, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:211
void lavaman_run9 ()
{
	QCPP_ENTERF(7469, 2);
	// void() lavaman_run9    =[    $walk9, lavaman_run10 ] {lavaman_run();};
	QCPP_STATE(25.0f, G->lavaman_run10);
	QCPP_CALL(383181, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:212
void lavaman_run10 ()
{
	QCPP_ENTERF(7470, 2);
	// void() lavaman_run10 =[    $walk10, lavaman_run11 ] {lavaman_run ();};
	QCPP_STATE(26.0f, G->lavaman_run11);
	QCPP_CALL(383184, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:213
void lavaman_run11 ()
{
	QCPP_ENTERF(7471, 2);
	// void() lavaman_run11 =[    $walk11, lavaman_run12 ] {lavaman_run ();};
	QCPP_STATE(27.0f, G->lavaman_run12);
	QCPP_CALL(383187, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:214
void lavaman_run12 ()
{
	QCPP_ENTERF(7472, 2);
	// void() lavaman_run12 =[    $walk12, lavaman_run13 ] {lavaman_run ();};
	QCPP_STATE(28.0f, G->lavaman_run13);
	QCPP_CALL(383190, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:215
void lavaman_run13 ()
{
	QCPP_ENTERF(7473, 2);
	// void() lavaman_run13 =[    $walk13, lavaman_run14 ] {lavaman_run ();};
	QCPP_STATE(29.0f, G->lavaman_run14);
	QCPP_CALL(383193, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:216
void lavaman_run14 ()
{
	QCPP_ENTERF(7474, 2);
	// void() lavaman_run14 =[    $walk14, lavaman_run15 ] {lavaman_run ();};
	QCPP_STATE(30.0f, G->lavaman_run15);
	QCPP_CALL(383196, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:217
void lavaman_run15 ()
{
	QCPP_ENTERF(7475, 2);
	// void() lavaman_run15 =[    $walk15, lavaman_run16 ] {lavaman_run ();};
	QCPP_STATE(31.0f, G->lavaman_run16);
	QCPP_CALL(383199, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:218
void lavaman_run16 ()
{
	QCPP_ENTERF(7476, 2);
	// void() lavaman_run16 =[    $walk16, lavaman_run17 ] {lavaman_run ();};
	QCPP_STATE(32.0f, G->lavaman_run17);
	QCPP_CALL(383202, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:219
void lavaman_run17 ()
{
	QCPP_ENTERF(7477, 2);
	// void() lavaman_run17 =[    $walk17, lavaman_run18 ] {lavaman_run ();};
	QCPP_STATE(33.0f, G->lavaman_run18);
	QCPP_CALL(383205, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:220
void lavaman_run18 ()
{
	QCPP_ENTERF(7478, 2);
	// void() lavaman_run18 =[    $walk18, lavaman_run19 ] {lavaman_run ();};
	QCPP_STATE(34.0f, G->lavaman_run19);
	QCPP_CALL(383208, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:221
void lavaman_run19 ()
{
	QCPP_ENTERF(7479, 2);
	// void() lavaman_run19 =[    $walk19, lavaman_run20 ] {lavaman_run ();};
	QCPP_STATE(35.0f, G->lavaman_run20);
	QCPP_CALL(383211, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:222
void lavaman_run20 ()
{
	QCPP_ENTERF(7480, 2);
	// void() lavaman_run20 =[    $walk20, lavaman_run21 ] {lavaman_run ();};
	QCPP_STATE(36.0f, G->lavaman_run21);
	QCPP_CALL(383214, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:223
void lavaman_run21 ()
{
	QCPP_ENTERF(7481, 2);
	// void() lavaman_run21 =[    $walk21, lavaman_run22 ] {lavaman_run ();};
	QCPP_STATE(37.0f, G->lavaman_run22);
	QCPP_CALL(383217, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:224
void lavaman_run22 ()
{
	QCPP_ENTERF(7482, 2);
	// void() lavaman_run22 =[    $walk22, lavaman_run23 ] {lavaman_run ();};
	QCPP_STATE(38.0f, G->lavaman_run23);
	QCPP_CALL(383220, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:225
void lavaman_run23 ()
{
	QCPP_ENTERF(7483, 2);
	// void() lavaman_run23 =[    $walk23, lavaman_run24 ] {lavaman_run ();};
	QCPP_STATE(39.0f, G->lavaman_run24);
	QCPP_CALL(383223, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:226
void lavaman_run24 ()
{
	QCPP_ENTERF(7484, 2);
	// void() lavaman_run24 =[    $walk24, lavaman_run25 ] {lavaman_run ();};
	QCPP_STATE(40.0f, G->lavaman_run25);
	QCPP_CALL(383226, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:227
void lavaman_run25 ()
{
	QCPP_ENTERF(7485, 2);
	// void() lavaman_run25 =[    $walk25, lavaman_run26 ] {lavaman_run ();};
	QCPP_STATE(41.0f, G->lavaman_run26);
	QCPP_CALL(383229, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:228
void lavaman_run26 ()
{
	QCPP_ENTERF(7486, 2);
	// void() lavaman_run26 =[    $walk26, lavaman_run27 ] {lavaman_run ();};
	QCPP_STATE(42.0f, G->lavaman_run27);
	QCPP_CALL(383232, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:229
void lavaman_run27 ()
{
	QCPP_ENTERF(7487, 2);
	// void() lavaman_run27 =[    $walk27, lavaman_run28 ] {lavaman_run ();};
	QCPP_STATE(43.0f, G->lavaman_run28);
	QCPP_CALL(383235, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:230
void lavaman_run28 ()
{
	QCPP_ENTERF(7488, 2);
	// void() lavaman_run28 =[    $walk28, lavaman_run29 ] {lavaman_run ();};
	QCPP_STATE(44.0f, G->lavaman_run29);
	QCPP_CALL(383238, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:231
void lavaman_run29 ()
{
	QCPP_ENTERF(7489, 2);
	// void() lavaman_run29 =[    $walk29, lavaman_run30 ] {lavaman_run ();};
	QCPP_STATE(45.0f, G->lavaman_run30);
	QCPP_CALL(383241, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:232
void lavaman_run30 ()
{
	QCPP_ENTERF(7490, 2);
	// void() lavaman_run30 =[    $walk30, lavaman_run31 ] {lavaman_run ();};
	QCPP_STATE(46.0f, G->lavaman_run31);
	QCPP_CALL(383244, 0, qct::lavaman_run);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:233
void lavaman_run31 ()
{
	QCPP_ENTERF(7491, 2);
	// void() lavaman_run31 =[    $walk31, lavaman_run1 ] {};
	QCPP_STATE(47.0f, G->lavaman_run1);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:235
void lavaman_charge ()
{
	QCPP_ENTERF(7492, 2);
	// void() lavaman_charge = { if(!self.mg3_lavaman) ai_charge(1); }; // (MG3's stands still as it throws)
	if (!QI(E(G->self)->mg3_lavaman))
	{
		qc::ai_charge(1.0f);
	}
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:237
void lavaman_fire1 ()
{
	QCPP_ENTERF(7493, 2);
	// void() lavaman_fire1 =[ $attack1, lavaman_fire2 ] { ai_face();};
	QCPP_STATE(57.0f, G->lavaman_fire2);
	QCPP_CALL(383254, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:238
void lavaman_fire2 ()
{
	QCPP_ENTERF(7494, 2);
	// void() lavaman_fire2 =[ $attack2, lavaman_fire3 ] {lavaman_charge();};
	QCPP_STATE(58.0f, G->lavaman_fire3);
	QCPP_CALL(383257, 0, qct::lavaman_charge);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:239
void lavaman_fire3 ()
{
	QCPP_ENTERF(7495, 2);
	// void() lavaman_fire3 =[ $attack3, lavaman_fire4 ] { ai_face();};
	QCPP_STATE(59.0f, G->lavaman_fire4);
	QCPP_CALL(383260, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:240
void lavaman_fire4 ()
{
	QCPP_ENTERF(7496, 2);
	// void() lavaman_fire4 =[ $attack4, lavaman_fire5 ] {ai_face();};
	QCPP_STATE(60.0f, G->lavaman_fire5);
	QCPP_CALL(383263, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:241
void lavaman_fire5 ()
{
	QCPP_ENTERF(7497, 2);
	// void() lavaman_fire5 =[ $attack5, lavaman_fire6 ] {lavaman_charge();};
	QCPP_STATE(61.0f, G->lavaman_fire6);
	QCPP_CALL(383266, 0, qct::lavaman_charge);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:242
void lavaman_fire6 ()
{
	QCPP_ENTERF(7498, 2);
	// void() lavaman_fire6 =[ $attack6, lavaman_fire7 ] {ai_face();};
	QCPP_STATE(62.0f, G->lavaman_fire7);
	QCPP_CALL(383269, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:243
void lavaman_fire7 ()
{
	QCPP_ENTERF(7499, 3);
	// void() lavaman_fire7 =[ $attack7, lavaman_fire8 ] {lavaman_missile(1);};
	QCPP_STATE(63.0f, G->lavaman_fire8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(383273, 1, qct::lavaman_missile);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:244
void lavaman_fire8 ()
{
	QCPP_ENTERF(7500, 2);
	// void() lavaman_fire8 =[ $attack8, lavaman_fire9 ] {ai_face();};
	QCPP_STATE(64.0f, G->lavaman_fire9);
	QCPP_CALL(383276, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:245
void lavaman_fire9 ()
{
	QCPP_ENTERF(7501, 2);
	// void() lavaman_fire9 =[ $attack9, lavaman_fire10 ] {ai_face();};
	QCPP_STATE(65.0f, G->lavaman_fire10);
	QCPP_CALL(383279, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:246
void lavaman_fire10 ()
{
	QCPP_ENTERF(7502, 2);
	// void() lavaman_fire10 =[ $attack10, lavaman_fire11 ] {lavaman_charge();};
	QCPP_STATE(66.0f, G->lavaman_fire11);
	QCPP_CALL(383282, 0, qct::lavaman_charge);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:247
void lavaman_fire11 ()
{
	QCPP_ENTERF(7503, 2);
	// void() lavaman_fire11 =[ $attack11, lavaman_fire12 ] {ai_face();};
	QCPP_STATE(67.0f, G->lavaman_fire12);
	QCPP_CALL(383285, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:248
void lavaman_fire12 ()
{
	QCPP_ENTERF(7504, 2);
	// void() lavaman_fire12 =[ $attack12, lavaman_fire13 ] {lavaman_charge();};
	QCPP_STATE(68.0f, G->lavaman_fire13);
	QCPP_CALL(383288, 0, qct::lavaman_charge);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:249
void lavaman_fire13 ()
{
	QCPP_ENTERF(7505, 2);
	// void() lavaman_fire13 =[ $attack13, lavaman_fire14 ] {ai_face();};
	QCPP_STATE(69.0f, G->lavaman_fire14);
	QCPP_CALL(383291, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:250
void lavaman_fire14 ()
{
	QCPP_ENTERF(7506, 2);
	// void() lavaman_fire14 =[ $attack14, lavaman_fire15 ] {ai_face();};
	QCPP_STATE(70.0f, G->lavaman_fire15);
	QCPP_CALL(383294, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:251
void lavaman_fire15 ()
{
	QCPP_ENTERF(7507, 2);
	// void() lavaman_fire15 =[ $attack15, lavaman_fire16 ] {lavaman_charge();};
	QCPP_STATE(71.0f, G->lavaman_fire16);
	QCPP_CALL(383297, 0, qct::lavaman_charge);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:252
void lavaman_fire16 ()
{
	QCPP_ENTERF(7508, 2);
	// void() lavaman_fire16 =[ $attack16, lavaman_fire17 ] {lavaman_charge();};
	QCPP_STATE(72.0f, G->lavaman_fire17);
	QCPP_CALL(383300, 0, qct::lavaman_charge);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:253
void lavaman_fire17 ()
{
	QCPP_ENTERF(7509, 2);
	// void() lavaman_fire17 =[ $attack17, lavaman_fire18 ] {ai_face();};
	QCPP_STATE(73.0f, G->lavaman_fire18);
	QCPP_CALL(383303, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:254
void lavaman_fire18 ()
{
	QCPP_ENTERF(7510, 3);
	// void() lavaman_fire18 =[ $attack18, lavaman_fire19 ] {lavaman_missile(2);};
	QCPP_STATE(74.0f, G->lavaman_fire19);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(383307, 1, qct::lavaman_missile);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:255
void lavaman_fire19 ()
{
	QCPP_ENTERF(7511, 2);
	// void() lavaman_fire19 =[ $attack19, lavaman_fire20 ] {ai_face();};
	QCPP_STATE(75.0f, G->lavaman_fire20);
	QCPP_CALL(383310, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:256
void lavaman_fire20 ()
{
	QCPP_ENTERF(7512, 2);
	// void() lavaman_fire20 =[ $attack20, lavaman_fire21 ] {ai_face();};
	QCPP_STATE(76.0f, G->lavaman_fire21);
	QCPP_CALL(383313, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:257
void lavaman_fire21 ()
{
	QCPP_ENTERF(7513, 2);
	// void() lavaman_fire21 =[ $attack21, lavaman_fire22 ] {ai_face();};
	QCPP_STATE(77.0f, G->lavaman_fire22);
	QCPP_CALL(383316, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:258
void lavaman_fire22 ()
{
	QCPP_ENTERF(7514, 2);
	// void() lavaman_fire22 =[ $attack22, lavaman_fire23 ] {lavaman_charge();};
	QCPP_STATE(78.0f, G->lavaman_fire23);
	QCPP_CALL(383319, 0, qct::lavaman_charge);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:259
void lavaman_fire23 ()
{
	QCPP_ENTERF(7515, 2);
	// void() lavaman_fire23 =[ $attack23, lavaman_run1 ] {};
	QCPP_STATE(79.0f, G->lavaman_run1);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:261
void lavaman_shocka1 ()
{
	QCPP_ENTERF(7516, 4);
	// void() lavaman_shocka1 =[ $shocka1, lavaman_shocka2 ] {if(self.mg3_lavaman) sound(self, CHAN_VOICE, "boss1/pain.wav", 1, ATTN_NORM);};
	QCPP_STATE(80.0f, G->lavaman_shocka2);
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(61941, "boss1/pain.wav"), 1.0f, G->TRUE_);
	}
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:262
void lavaman_shocka2 ()
{
	QCPP_ENTERF(7517, 2);
	// void() lavaman_shocka2 =[ $shocka2, lavaman_shocka3 ] {};
	QCPP_STATE(81.0f, G->lavaman_shocka3);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:263
void lavaman_shocka3 ()
{
	QCPP_ENTERF(7518, 2);
	// void() lavaman_shocka3 =[ $shocka3, lavaman_shocka4 ] {};
	QCPP_STATE(82.0f, G->lavaman_shocka4);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:264
void lavaman_shocka4 ()
{
	QCPP_ENTERF(7519, 2);
	// void() lavaman_shocka4 =[ $shocka4, lavaman_shocka5 ] {};
	QCPP_STATE(83.0f, G->lavaman_shocka5);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:265
void lavaman_shocka5 ()
{
	QCPP_ENTERF(7520, 2);
	// void() lavaman_shocka5 =[ $shocka5, lavaman_shocka6 ] {};
	QCPP_STATE(84.0f, G->lavaman_shocka6);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:266
void lavaman_shocka6 ()
{
	QCPP_ENTERF(7521, 2);
	// void() lavaman_shocka6 =[ $shocka6, lavaman_shocka7 ] {};
	QCPP_STATE(85.0f, G->lavaman_shocka7);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:267
void lavaman_shocka7 ()
{
	QCPP_ENTERF(7522, 2);
	// void() lavaman_shocka7 =[ $shocka7, lavaman_shocka8 ] {};
	QCPP_STATE(86.0f, G->lavaman_shocka8);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:268
void lavaman_shocka8 ()
{
	QCPP_ENTERF(7523, 2);
	// void() lavaman_shocka8 =[ $shocka8, lavaman_shocka9 ] {};
	QCPP_STATE(87.0f, G->lavaman_shocka9);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:269
void lavaman_shocka9 ()
{
	QCPP_ENTERF(7524, 2);
	// void() lavaman_shocka9 =[ $shocka9, lavaman_shocka10 ] {};
	QCPP_STATE(88.0f, G->lavaman_shocka10);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:270
void lavaman_shocka10 ()
{
	QCPP_ENTERF(7525, 2);
	// void() lavaman_shocka10 =[ $shocka10, lavaman_run1 ] {};
	QCPP_STATE(89.0f, G->lavaman_run1);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:273
void lavaman_pain (int, float)
{
	QCPP_ENTERF(7526, 3);
	float t0, t1;
	// if(self.mg3_lavaman && self.count == 0)
	t0 = E(G->self)->mg3_lavaman;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->count == 0.0f;
	}
	if (t0 && t1)
	{
		// self.count = self.count + 1;
		QSETF(G->self, fld::count, 383361, E(G->self)->count + 1.0f);
		// self.pain_finished = time + 2;
		QSETF(G->self, fld::pain_finished, 383364, G->time + 2.0f);
		// lavaman_shocka1();
		qc::lavaman_shocka1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(random() < 0.05)
	t0 = qbi::random() < 0.0500000007f;
	if (QI(t0))
	{
		// self.pain_finished = time + 2;
		QSETF(G->self, fld::pain_finished, 383376, G->time + 2.0f);
		// lavaman_shocka1();
		qc::lavaman_shocka1();
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:292
void lavaman_death1 ()
{
	QCPP_ENTERF(7527, 7);
	// void() lavaman_death1 = [$death1, lavaman_death2]
	QCPP_STATE(48.0f, G->lavaman_death2);
	// sound(self, CHAN_VOICE, "boss1/death.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(61930, "boss1/death.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(383386, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:296
void lavaman_death2 ()
{
	QCPP_ENTERF(7528, 2);
	// void() lavaman_death2 = [$death2, lavaman_death3] {};
	QCPP_STATE(49.0f, G->lavaman_death3);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:297
void lavaman_death3 ()
{
	QCPP_ENTERF(7529, 2);
	// void() lavaman_death3 = [$death3, lavaman_death4] {};
	QCPP_STATE(50.0f, G->lavaman_death4);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:298
void lavaman_death4 ()
{
	QCPP_ENTERF(7530, 2);
	// void() lavaman_death4 = [$death4, lavaman_death5] {};
	QCPP_STATE(51.0f, G->lavaman_death5);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:299
void lavaman_death5 ()
{
	QCPP_ENTERF(7531, 2);
	// void() lavaman_death5 = [$death5, lavaman_death6] {};
	QCPP_STATE(52.0f, G->lavaman_death6);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:300
void lavaman_death6 ()
{
	QCPP_ENTERF(7532, 2);
	// void() lavaman_death6 = [$death6, lavaman_death7] {};
	QCPP_STATE(53.0f, G->lavaman_death7);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:301
void lavaman_death7 ()
{
	QCPP_ENTERF(7533, 2);
	// void() lavaman_death7 = [$death7, lavaman_death8] {};
	QCPP_STATE(54.0f, G->lavaman_death8);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:302
void lavaman_death8 ()
{
	QCPP_ENTERF(7534, 2);
	// void() lavaman_death8 = [$death8, lavaman_death9] {};
	QCPP_STATE(55.0f, G->lavaman_death9);
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:303
void lavaman_death9 ()
{
	QCPP_ENTERF(7535, 7);
	glm::vec3 ternary;
	// void() lavaman_death9 = [$death9, lavaman_death10]
	QCPP_STATE(56.0f, G->lavaman_death10);
	// sound(self, CHAN_BODY, "boss1/out1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(61922, "boss1/out1.wav"), 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.mg3_lavaman ? self.origin - '0 0 50' : self.origin); // (MG3's in the lava below it)
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		ternary = E(G->self)->origin - glm::vec3(0.0f, 0.0f, 50.0f);
	}
	else
	{
		ternary = E(G->self)->origin;
	}
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, ternary);
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:311
void lavaman_death10 ()
{
	QCPP_ENTERF(7536, 4);
	// void() lavaman_death10 = [$death9, lavaman_death10]
	QCPP_STATE(56.0f, G->lavaman_death10);
	// if(self.mg3_lavaman)
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		// remove(self); // (MG3's sinks without a blast)
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:322
void lavaman_touch ()
{
	QCPP_ENTERF(7537, 3);
	float damg;
	glm::vec3 v0, v1;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;        // don't explode on owner
		QCPP_LEAVE(); return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// damg = 40;
	damg = 40.0f;
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// if(other.classname == "monster_shambler")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53630, "monster_shambler")))
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self, self.owner, damg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), damg);
	}
	// T_RadiusDamage(self, self.owner, 40, other);
	qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), 40.0f, G->other);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	QSETV3(G->self, fld::origin, 383473, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion ();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:359
void lavaman_missile (float AttackNumber)
{
	QCPP_ENTERF(7538, 2);
	float t, ternary, t0;
	int fireball;
	glm::vec3 org, vec, d, v0, v1;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// if(self.mg3_lavaman)
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		// org = self.origin + v_forward*40 + v_right*65 * (AttackNumber == 1 ? 1 : -1) + v_up*90; // (MG3's hands)
		v0 = E(G->self)->origin + (G->v_forward * 40.0f);
		v1 = G->v_right * 65.0f;
		if (AttackNumber == 1.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = -1.0f;
		}
		v0 = v0 + (v1 * ternary);
		org = v0 + (G->v_up * 90.0f);
		// else if(AttackNumber == 1)
	}
	else if (AttackNumber == 1.0f)
	{
		// org = self.origin + v_forward*40 + v_right*65 + v_up*130;
		v0 = E(G->self)->origin + (G->v_forward * 40.0f);
		v0 = v0 + (G->v_right * 65.0f);
		org = v0 + (G->v_up * 130.0f);
		// else
		// ASSERT(AttackNumber == 2);
	}
	else
	{
		if (!(AttackNumber == 2.0f))
		{
			QBUILTIN(qb::bprint, QSTR(62396, "Assertion failure!\n'lavaman_missile' at 378\nExpression is fa..."));
		}
		// org = self.origin + v_forward*40 - v_right*75 + v_up*125;
		v0 = E(G->self)->origin + (G->v_forward * 40.0f);
		v0 = v0 - (G->v_right * 75.0f);
		org = v0 + (G->v_up * 125.0f);
		// if(!VR_AI_ShotReady(org)) { return; }
	}
	t0 = qc::VR_AI_ShotReady(org);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// d = VR_AI_Origin(self.enemy);
	d = qc::VR_AI_Origin(QI(QF(E(G->self)->enemy)));
	// t = vlen(d - org);
	t = qbi::vlen(d - org);
	// t = t / 380;
	t = t / 380.0f;
	// if(t > 1.75)
	if (t > 1.75f)
	{
		// t = 1.75;
		t = 1.75f;
	}
	// if(t < 1)
	if (t < 1.0f)
	{
		// t = 1;
		t = 1.0f;
	}
	// vec = normalize(d - org);
	vec = qbi::normalize(d - org);
	// fireball = spawn();
	fireball = QBUILTINI(qb::spawn);
	// fireball.owner = self;
	QSETI(fireball, fld::owner, 383549, G->self);
	// VR_AI_Tag(fireball);
	qc::VR_AI_Tag(fireball);
	// fireball.movetype = MOVETYPE_BOUNCE;
	QSETF(fireball, fld::movetype, 383553, G->MOVETYPE_BOUNCE_);
	// fireball.solid = SOLID_BBOX;
	QSETF(fireball, fld::solid, 383555, G->VR_ATT_DAGGER_);
	// fireball.angles = vectoangles(vec);
	QBUILTIN(qb::vectoangles, vec);
	QSETV3(fireball, fld::angles, 383559, QV(OFS_RETURN));
	// fireball.touch = lavaman_touch;
	QSETI(fireball, fld::touch, 383561, G->lavaman_touch);
	// fireball.classname = "lavaman_ball";
	QSETI(fireball, fld::classname, 383563, QSTR(62398, "lavaman_ball"));
	// setmodel(fireball, "progs/lavaball.mdl");
	QBUILTIN(qb::setmodel, fireball, QSTR(56721, "progs/lavaball.mdl"));
	// setsize(fireball, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, fireball, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(fireball, org);
	QBUILTIN(qb::setorigin, fireball, org);
	// fireball.velocity = vec * 600 * t;
	QSETV3(fireball, fld::velocity, 383577, (vec * 600.0f) * t);
	// fireball.velocity_z = fireball.velocity_z + (200 * t);
	t0 = E(fireball)->velocity.z + (200.0f * t);
	QSETF(fireball, fld::velocity_z, 383582, t0);
	// fireball.avelocity = '200 100 300';
	QSETV3(fireball, fld::avelocity, 383584, glm::vec3(200.0f, 100.0f, 300.0f));
	// fireball.think = SUB_Remove;
	QSETI(fireball, fld::think, 383586, G->SUB_Remove);
	// fireball.nextthink = time + 6;
	QSETF(fireball, fld::nextthink, 383589, G->time + 6.0f);
	// sound(self, CHAN_WEAPON, "boss1/throw.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(61934, "boss1/throw.wav"), 1.0f, G->TRUE_);
	// if(self.enemy.health <= 0)
	if (E(E(G->self)->enemy)->health <= 0.0f)
	{
		// lavaman_idle1();
		qc::lavaman_idle1();
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_lavaman.qc:422
void lavaman_awake ()
{
	QCPP_ENTERF(7539, 5);
	float ternary;
	int ternary_77500, t0;
	glm::vec3 ternary_77501;
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 383603, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = self.mg3_lavaman ? MOVETYPE_FLY : MOVETYPE_STEP; // (MG3's stays at the lava's surface)
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		ternary = G->AID_LAVA_NAILS_;
	}
	else
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	QSETF(G->self, fld::movetype, 383611, ternary);
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 383613, G->VR_ATT_DAGGER_);
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 383617, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF(G->self, fld::ideal_yaw, 383621, qdot(E(G->self)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if(!self.yaw_speed)
	if (!QI(E(G->self)->yaw_speed))
	{
		// self.yaw_speed = 20;
		QSETF(G->self, fld::yaw_speed, 383625, 20.0f);
	}
	// setmodel(self, self.mg3_lavaman ? "owned/mg3/progs/lavaman.mdl" : "progs/lavaman.mdl");
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		ternary_77500 = QSTR(56463, "owned/mg3/progs/lavaman.mdl");
	}
	else
	{
		ternary_77500 = QSTR(62399, "progs/lavaman.mdl");
	}
	QBUILTIN(qb::setmodel, G->self, ternary_77500);
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self.view_ofs = '0 0 48';
	QSETV3(G->self, fld::view_ofs, 383640, glm::vec3(0.0f, 0.0f, 48.0f));
	// self.health = 1250 + (250 * cvar_hget(cvarh_skill));
	t0 = QI(250.0f * qbi::cvar_hget(G->cvarh_skill));
	QSETF(G->self, fld::health, 383646, 1250.0f + QF(t0));
	// self.th_stand = lavaman_idle1;
	QSETI(G->self, fld::th_stand, 383648, G->lavaman_idle1);
	// self.th_walk = lavaman_walk1;
	QSETI(G->self, fld::th_walk, 383650, G->lavaman_walk1);
	// self.th_run = lavaman_walk1;
	QSETI(G->self, fld::th_run, 383652, G->lavaman_walk1);
	// self.th_missile = lavaman_fire1;
	QSETI(G->self, fld::th_missile, 383654, G->lavaman_fire1);
	// self.th_pain = lavaman_pain;
	QSETI(G->self, fld::th_pain, 383656, G->lavaman_pain);
	// self.th_die = lavaman_death1;
	QSETI(G->self, fld::th_die, 383658, G->lavaman_death1);
	// self.th_melee = lavaman_fire1;
	QSETI(G->self, fld::th_melee, 383660, G->lavaman_fire1);
	// if(self.mg3_lavaman)
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		// self.use = lavaman_force_death; // (MG3's: used again, it dies, counted, its targets fired)
		QSETI(G->self, fld::use, 383665, G->lavaman_force_death);
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.mg3_lavaman ? self.origin - '0 0 50' : self.origin);
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		ternary_77501 = E(G->self)->origin - glm::vec3(0.0f, 0.0f, 50.0f);
	}
	else
	{
		ternary_77501 = E(G->self)->origin;
	}
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, ternary_77501);
	// if(!VR_ItemUtil_EntHasItem(activator, IID_INVISIBILITY))
	t0 = QI(qc::VR_ItemUtil_EntHasItem(G->activator, G->AID_PLASMA_));
	if (!t0)
	{
		// if(!(activator.flags & FL_NOTARGET))
		if (!QI((float)((int)E(G->activator)->flags & (int)G->VR_HANDGUARD_MAIN_)))
		{
			// if(activator.classname == "player")
			if (QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player")))
			{
				// self.enemy = activator;
				QSETI(G->self, fld::enemy, 383694, G->activator);
			}
			// if(!self.mg3_lavaman)
		}
	}
	if (!QI(E(G->self)->mg3_lavaman))
	{
		// droptofloor();
		QBUILTIN(qb::droptofloor);
	}
	// lavaman_rise1();
	qc::lavaman_rise1();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_lava_man (1 0 0) (-32 -32 -24) (32 32 64) Ambush Sleeping
*/
// rogue_lavaman.qc:473
void monster_lava_man ()
{
	QCPP_ENTERF(7540, 1);
	float t0;
	// if(MG3_Campaign())
	t0 = qc::MG3_Campaign() != 0.0f;
	if (QI(t0))
	{
		// self.mg3_lavaman = TRUE; // (Dawn of the Machine's maps' lava men are MG3's: vr_mg3_lavaman.qc)
		QSETF(G->self, fld::mg3_lavaman, 383704, G->TRUE_);
	}
	// if(self.mg3_lavaman)
	if (E(G->self)->mg3_lavaman != 0.0f)
	{
		// MG3_LavaMan_Spawn();
		qc::MG3_LavaMan_Spawn();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/lavaball.mdl", "progs/lavaman.mdl", "sound/boss1/death.wav", "sound/boss1/out1.wav") && VR_Has4("sound/boss1/pain.wav", 
	t0 = qc::VR_Has4(QSTR(56721, "progs/lavaball.mdl"), QSTR(62399, "progs/lavaman.mdl"), QSTR(62401, "sound/boss1/death.wav"), QSTR(62402, "sound/boss1/out1.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62403, "sound/boss1/pain.wav"), QSTR(62404, "sound/boss1/sight1.wav"), QSTR(62405, "sound/boss1/throw.wav"), QSTR(62406, "sound/misc/power.wav"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62242, "sound/weapons/rocket1i.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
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
	// precache_model("progs/lavaman.mdl");
	QBUILTIN(qb::precache_model, QSTR(62399, "progs/lavaman.mdl"));
	// precache_model("progs/lavaball.mdl");
	QBUILTIN(qb::precache_model, QSTR(56721, "progs/lavaball.mdl"));
	// precache_sound("weapons/rocket1i.wav");
	QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
	// precache_sound("boss1/out1.wav");
	QBUILTIN(qb::precache_sound, QSTR(61922, "boss1/out1.wav"));
	// precache_sound("boss1/sight1.wav");
	QBUILTIN(qb::precache_sound, QSTR(61923, "boss1/sight1.wav"));
	// precache_sound("misc/power.wav");
	QBUILTIN(qb::precache_sound, QSTR(55499, "misc/power.wav"));
	// precache_sound("boss1/throw.wav");
	QBUILTIN(qb::precache_sound, QSTR(61934, "boss1/throw.wav"));
	// precache_sound("boss1/pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(61941, "boss1/pain.wav"));
	// precache_sound("boss1/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(61930, "boss1/death.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if(self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.use = lavaman_awake;
		QSETI(G->self, fld::use, 383765, G->lavaman_awake);
		// return;
		QCPP_LEAVE(); return;
	}
	// lavaman_awake();
	qc::lavaman_awake();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void LavaManCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::LavaManCheckAttack ();
}
void lavaman_hunt ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_hunt ();
	QCPP_DONEG();
}
void lavaman_rise1 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise1 ();
	QCPP_DONEG();
}
void lavaman_rise2 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise2 ();
	QCPP_DONEG();
}
void lavaman_rise3 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise3 ();
	QCPP_DONEG();
}
void lavaman_rise4 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise4 ();
	QCPP_DONEG();
}
void lavaman_rise5 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise5 ();
	QCPP_DONEG();
}
void lavaman_rise6 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise6 ();
	QCPP_DONEG();
}
void lavaman_rise7 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise7 ();
	QCPP_DONEG();
}
void lavaman_rise8 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise8 ();
	QCPP_DONEG();
}
void lavaman_rise9 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise9 ();
	QCPP_DONEG();
}
void lavaman_rise10 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise10 ();
	QCPP_DONEG();
}
void lavaman_rise11 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise11 ();
	QCPP_DONEG();
}
void lavaman_rise12 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise12 ();
	QCPP_DONEG();
}
void lavaman_rise13 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise13 ();
	QCPP_DONEG();
}
void lavaman_rise14 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise14 ();
	QCPP_DONEG();
}
void lavaman_rise15 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise15 ();
	QCPP_DONEG();
}
void lavaman_rise16 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise16 ();
	QCPP_DONEG();
}
void lavaman_rise17 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_rise17 ();
	QCPP_DONEG();
}
void lavaman_stand ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_stand ();
	QCPP_DONEG();
}
void lavaman_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle1 ();
	QCPP_DONEG();
}
void lavaman_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle2 ();
	QCPP_DONEG();
}
void lavaman_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle3 ();
	QCPP_DONEG();
}
void lavaman_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle4 ();
	QCPP_DONEG();
}
void lavaman_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle5 ();
	QCPP_DONEG();
}
void lavaman_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle6 ();
	QCPP_DONEG();
}
void lavaman_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle7 ();
	QCPP_DONEG();
}
void lavaman_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle8 ();
	QCPP_DONEG();
}
void lavaman_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_idle9 ();
	QCPP_DONEG();
}
void lavaman_walk ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk ();
	QCPP_DONEG();
}
void lavaman_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk1 ();
	QCPP_DONEG();
}
void lavaman_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk2 ();
	QCPP_DONEG();
}
void lavaman_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk3 ();
	QCPP_DONEG();
}
void lavaman_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk4 ();
	QCPP_DONEG();
}
void lavaman_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk5 ();
	QCPP_DONEG();
}
void lavaman_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk6 ();
	QCPP_DONEG();
}
void lavaman_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk7 ();
	QCPP_DONEG();
}
void lavaman_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk8 ();
	QCPP_DONEG();
}
void lavaman_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk9 ();
	QCPP_DONEG();
}
void lavaman_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk10 ();
	QCPP_DONEG();
}
void lavaman_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk11 ();
	QCPP_DONEG();
}
void lavaman_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk12 ();
	QCPP_DONEG();
}
void lavaman_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk13 ();
	QCPP_DONEG();
}
void lavaman_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk14 ();
	QCPP_DONEG();
}
void lavaman_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk15 ();
	QCPP_DONEG();
}
void lavaman_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk16 ();
	QCPP_DONEG();
}
void lavaman_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk17 ();
	QCPP_DONEG();
}
void lavaman_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk18 ();
	QCPP_DONEG();
}
void lavaman_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk19 ();
	QCPP_DONEG();
}
void lavaman_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk20 ();
	QCPP_DONEG();
}
void lavaman_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk21 ();
	QCPP_DONEG();
}
void lavaman_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk22 ();
	QCPP_DONEG();
}
void lavaman_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk23 ();
	QCPP_DONEG();
}
void lavaman_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk24 ();
	QCPP_DONEG();
}
void lavaman_walk25 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk25 ();
	QCPP_DONEG();
}
void lavaman_walk26 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk26 ();
	QCPP_DONEG();
}
void lavaman_walk27 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk27 ();
	QCPP_DONEG();
}
void lavaman_walk28 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk28 ();
	QCPP_DONEG();
}
void lavaman_walk29 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk29 ();
	QCPP_DONEG();
}
void lavaman_walk30 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk30 ();
	QCPP_DONEG();
}
void lavaman_walk31 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_walk31 ();
	QCPP_DONEG();
}
void lavaman_run ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run ();
	QCPP_DONEG();
}
void lavaman_run1 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run1 ();
	QCPP_DONEG();
}
void lavaman_run2 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run2 ();
	QCPP_DONEG();
}
void lavaman_run3 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run3 ();
	QCPP_DONEG();
}
void lavaman_run4 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run4 ();
	QCPP_DONEG();
}
void lavaman_run5 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run5 ();
	QCPP_DONEG();
}
void lavaman_run6 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run6 ();
	QCPP_DONEG();
}
void lavaman_run7 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run7 ();
	QCPP_DONEG();
}
void lavaman_run8 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run8 ();
	QCPP_DONEG();
}
void lavaman_run9 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run9 ();
	QCPP_DONEG();
}
void lavaman_run10 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run10 ();
	QCPP_DONEG();
}
void lavaman_run11 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run11 ();
	QCPP_DONEG();
}
void lavaman_run12 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run12 ();
	QCPP_DONEG();
}
void lavaman_run13 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run13 ();
	QCPP_DONEG();
}
void lavaman_run14 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run14 ();
	QCPP_DONEG();
}
void lavaman_run15 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run15 ();
	QCPP_DONEG();
}
void lavaman_run16 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run16 ();
	QCPP_DONEG();
}
void lavaman_run17 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run17 ();
	QCPP_DONEG();
}
void lavaman_run18 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run18 ();
	QCPP_DONEG();
}
void lavaman_run19 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run19 ();
	QCPP_DONEG();
}
void lavaman_run20 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run20 ();
	QCPP_DONEG();
}
void lavaman_run21 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run21 ();
	QCPP_DONEG();
}
void lavaman_run22 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run22 ();
	QCPP_DONEG();
}
void lavaman_run23 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run23 ();
	QCPP_DONEG();
}
void lavaman_run24 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run24 ();
	QCPP_DONEG();
}
void lavaman_run25 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run25 ();
	QCPP_DONEG();
}
void lavaman_run26 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run26 ();
	QCPP_DONEG();
}
void lavaman_run27 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run27 ();
	QCPP_DONEG();
}
void lavaman_run28 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run28 ();
	QCPP_DONEG();
}
void lavaman_run29 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run29 ();
	QCPP_DONEG();
}
void lavaman_run30 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run30 ();
	QCPP_DONEG();
}
void lavaman_run31 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_run31 ();
	QCPP_DONEG();
}
void lavaman_charge ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_charge ();
	QCPP_DONEG();
}
void lavaman_fire1 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire1 ();
	QCPP_DONEG();
}
void lavaman_fire2 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire2 ();
	QCPP_DONEG();
}
void lavaman_fire3 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire3 ();
	QCPP_DONEG();
}
void lavaman_fire4 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire4 ();
	QCPP_DONEG();
}
void lavaman_fire5 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire5 ();
	QCPP_DONEG();
}
void lavaman_fire6 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire6 ();
	QCPP_DONEG();
}
void lavaman_fire7 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire7 ();
	QCPP_DONEG();
}
void lavaman_fire8 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire8 ();
	QCPP_DONEG();
}
void lavaman_fire9 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire9 ();
	QCPP_DONEG();
}
void lavaman_fire10 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire10 ();
	QCPP_DONEG();
}
void lavaman_fire11 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire11 ();
	QCPP_DONEG();
}
void lavaman_fire12 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire12 ();
	QCPP_DONEG();
}
void lavaman_fire13 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire13 ();
	QCPP_DONEG();
}
void lavaman_fire14 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire14 ();
	QCPP_DONEG();
}
void lavaman_fire15 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire15 ();
	QCPP_DONEG();
}
void lavaman_fire16 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire16 ();
	QCPP_DONEG();
}
void lavaman_fire17 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire17 ();
	QCPP_DONEG();
}
void lavaman_fire18 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire18 ();
	QCPP_DONEG();
}
void lavaman_fire19 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire19 ();
	QCPP_DONEG();
}
void lavaman_fire20 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire20 ();
	QCPP_DONEG();
}
void lavaman_fire21 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire21 ();
	QCPP_DONEG();
}
void lavaman_fire22 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire22 ();
	QCPP_DONEG();
}
void lavaman_fire23 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_fire23 ();
	QCPP_DONEG();
}
void lavaman_shocka1 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka1 ();
	QCPP_DONEG();
}
void lavaman_shocka2 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka2 ();
	QCPP_DONEG();
}
void lavaman_shocka3 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka3 ();
	QCPP_DONEG();
}
void lavaman_shocka4 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka4 ();
	QCPP_DONEG();
}
void lavaman_shocka5 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka5 ();
	QCPP_DONEG();
}
void lavaman_shocka6 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka6 ();
	QCPP_DONEG();
}
void lavaman_shocka7 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka7 ();
	QCPP_DONEG();
}
void lavaman_shocka8 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka8 ();
	QCPP_DONEG();
}
void lavaman_shocka9 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka9 ();
	QCPP_DONEG();
}
void lavaman_shocka10 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_shocka10 ();
	QCPP_DONEG();
}
void lavaman_pain ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void lavaman_death1 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death1 ();
	QCPP_DONEG();
}
void lavaman_death2 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death2 ();
	QCPP_DONEG();
}
void lavaman_death3 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death3 ();
	QCPP_DONEG();
}
void lavaman_death4 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death4 ();
	QCPP_DONEG();
}
void lavaman_death5 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death5 ();
	QCPP_DONEG();
}
void lavaman_death6 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death6 ();
	QCPP_DONEG();
}
void lavaman_death7 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death7 ();
	QCPP_DONEG();
}
void lavaman_death8 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death8 ();
	QCPP_DONEG();
}
void lavaman_death9 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death9 ();
	QCPP_DONEG();
}
void lavaman_death10 ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_death10 ();
	QCPP_DONEG();
}
void lavaman_touch ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_touch ();
	QCPP_DONEG();
}
void lavaman_missile ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_missile (F(OFS_PARM0));
	QCPP_DONEG();
}
void lavaman_awake ()
{
	float *const qg = qcvm->globals;
	qc::lavaman_awake ();
	QCPP_DONEG();
}
void monster_lava_man ()
{
	float *const qg = qcvm->globals;
	qc::monster_lava_man ();
	QCPP_DONEG();
}
} // namespace qct
