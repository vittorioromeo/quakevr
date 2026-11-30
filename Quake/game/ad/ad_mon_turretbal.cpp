// ad_mon_turretbal.cpp -- the game code of QuakeC's ad/ad_mon_turretbal.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_turretbal.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int avelocity = 22;
constexpr int velocity = 16;
constexpr int mangle = 497;
constexpr int mangle_y = 498;
constexpr int angles = 19;
constexpr int ad_attack_track = 3412;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int ad_finaldest = 3068;
constexpr int movedir = 96;
constexpr int state = 529;
constexpr int ad_idlebusy = 3502;
constexpr int lefty = 471;
constexpr int lip = 528;
constexpr int think = 44;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int ad_attack_timer = 3424;
constexpr int ad_passive_mode = 3834;
constexpr int ad_passive_state = 3835;
constexpr int ad_movetarget = 3064;
constexpr int goalentity = 88;
constexpr int enemy = 75;
constexpr int fixangle = 69;
constexpr int ad_oldenemy = 3030;
constexpr int ad_move_state = 3402;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int ad_attack_chance = 3421;
constexpr int dest1 = 505;
constexpr int ad_pain_finished = 3035;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int ad_gibtype = 3819;
constexpr int mdl = 496;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int ad_gib5mdl = 3785;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_steptype = 3559;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_blockudeath = 3820;
constexpr int ad_poisonous = 3098;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_deathstring = 3500;
constexpr int ad_attack_offset = 3428;
constexpr int ad_sight_nofront = 3517;
constexpr int ad_weaponstate = 3462;
constexpr int ad_movespeed = 3089;
constexpr int ad_attack_count = 3427;
constexpr int ad_attack_rage = 3440;
constexpr int ad_attack_frame = 3441;
constexpr int waitmin = 537;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_waitmin3 = 3088;
constexpr int distance = 539;
constexpr int volume = 540;
constexpr int finalangle = 524;
constexpr int view_ofs = 62;
constexpr int t_length = 500;
constexpr int t_width = 501;
constexpr int ad_wakeup_angle = 3488;
constexpr int ad_anglockx_x = 3276;
constexpr int ad_anglockx_y = 3277;
constexpr int ad_anglockx_z = 3278;
constexpr int ad_anglocky_x = 3279;
constexpr int ad_anglocky_y = 3280;
constexpr int ad_anglocky_z = 3281;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_turretbal.qc:84
void ad_turretb_resetorigin ()
{
	QCPP_ENTERF(18390, 7);
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 595240, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 595242, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:93
void ad_turretb_rotate (float ad_rnd_angle)
{
	QCPP_ENTERF(18391, 3);
	int t0;
	// self.mangle = '0 0 0';
	QSETV3(G->self, fld::mangle, 595248, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mangle_x = ad_crandom() * ad_rnd_angle;
	t0 = QI(qc::ad_crandom() * ad_rnd_angle);
	QSETF(G->self, fld::mangle, 595252, QF(t0));
	// self.mangle_y = ad_crandom() * ad_rnd_angle;
	t0 = QI(qc::ad_crandom() * ad_rnd_angle);
	QSETF(G->self, fld::mangle_y, 595256, QF(t0));
	// self.angles = self.finalangle + self.mangle;
	QSETV3(G->self, fld::angles, 595261, E(G->self)->finalangle + E(G->self)->mangle);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:107
void ad_turretb_attvector (glm::vec3 ad_att_angle, glm::vec3 ad_att_offset)
{
	QCPP_ENTERF(18392, 8);
	// self.ad_attack_track = ad_att_angle;
	QSETV3(G->self, fld::ad_attack_track, 595264, ad_att_angle);
	// self.ad_attack_track_x = -self.ad_attack_track_x;
	QSETF(G->self, fld::ad_attack_track, 595268, 0.0f - E(G->self)->ad_attack_track.x);
	// makevectors(self.ad_attack_track);
	QBUILTIN(qb::makevectors, E(G->self)->ad_attack_track);
	// self.ad_attack_track = ad_attack_vector(ad_att_offset);
	QSETV(OFS_RETURN, qc::ad_attack_vector(ad_att_offset));
	QSETV3(G->self, fld::ad_attack_track, 595274, QV(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:123
glm::vec3 ad_turretb_axischeck (glm::vec3 ad_angcheck)
{
	QCPP_ENTERF(18393, 3);
	glm::vec3 ad_angpos1, ad_angpos2, ad_newlockx, ad_newlocky;
	// if (self.state == ad_TURRETB_CLOSED) {
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// ad_newlockx_x = self.ad_anglockx_x + self.ad_wakeup_angle; // (270-360)
		ad_newlockx.x = E(G->self)->ad_anglockx.x + E(G->self)->ad_wakeup_angle;
		// ad_newlockx_y = self.ad_anglockx_y - self.ad_wakeup_angle; // (000-090)
		ad_newlockx.y = E(G->self)->ad_anglockx.y - E(G->self)->ad_wakeup_angle;
		// ad_newlocky_x = self.ad_anglocky_x + self.ad_wakeup_angle; // (270-360)
		ad_newlocky.x = E(G->self)->ad_anglocky.x + E(G->self)->ad_wakeup_angle;
		// ad_newlocky_y = self.ad_anglocky_y - self.ad_wakeup_angle; // (000-090)
		ad_newlocky.y = E(G->self)->ad_anglocky.y - E(G->self)->ad_wakeup_angle;
		// else {
		// ad_newlockx = self.ad_anglockx;
	}
	else
	{
		ad_newlockx = E(G->self)->ad_anglockx;
		// ad_newlocky = self.ad_anglocky;
		ad_newlocky = E(G->self)->ad_anglocky;
		// ad_angpos1_x = ad_anglemod(ad_angcheck_x - self.ad_anglockx_z);
	}
	ad_angpos1.x = qc::ad_anglemod(ad_angcheck.x - E(G->self)->ad_anglockx.z);
	// ad_angpos1_y = ad_anglemod(ad_angcheck_y - self.ad_anglocky_z);
	ad_angpos1.y = qc::ad_anglemod(ad_angcheck.y - E(G->self)->ad_anglocky.z);
	// ad_angpos1_z = 0;
	ad_angpos1.z = 0.0f;
	// ad_angpos2 = ad_angcheck;
	ad_angpos2 = ad_angcheck;
	// if (ad_angpos1_x >= 180 && ad_angpos1_x <= ad_newlockx_x)
	if ((ad_angpos1.x >= 180.0f) && (ad_angpos1.x <= ad_newlockx.x))
	{
		// ad_angpos2_x = ad_anglemod(ad_newlockx_x + self.ad_anglockx_z);
		ad_angpos2.x = qc::ad_anglemod(ad_newlockx.x + E(G->self)->ad_anglockx.z);
	}
	// if (ad_angpos1_x < 180 && ad_angpos1_x >= ad_newlockx_y)
	if ((ad_angpos1.x < 180.0f) && (ad_angpos1.x >= ad_newlockx.y))
	{
		// ad_angpos2_x = ad_anglemod(ad_newlockx_y + self.ad_anglockx_z);
		ad_angpos2.x = qc::ad_anglemod(ad_newlockx.y + E(G->self)->ad_anglockx.z);
	}
	// if (self.volume) {
	if (E(G->self)->volume != 0.0f)
	{
		// if (ad_angpos1_y >= 180 && ad_angpos1_y <= ad_newlocky_x)
		if ((ad_angpos1.y >= 180.0f) && (ad_angpos1.y <= ad_newlocky.x))
		{
			// ad_angpos2_y = ad_anglemod(ad_newlocky_x + self.ad_anglocky_z);
			ad_angpos2.y = qc::ad_anglemod(ad_newlocky.x + E(G->self)->ad_anglocky.z);
		}
		// if (ad_angpos1_y < 180 && ad_angpos1_y >= ad_newlocky_y)
		if ((ad_angpos1.y < 180.0f) && (ad_angpos1.y >= ad_newlocky.y))
		{
			// ad_angpos2_y = ad_anglemod(ad_newlocky_y + self.ad_anglocky_z);
			ad_angpos2.y = qc::ad_anglemod(ad_newlocky.y + E(G->self)->ad_anglocky.z);
		}
		// return ad_angpos2;
	}
	return QRET(ad_angpos2);
}

// ad/ad_mon_turretbal.qc:173
void ad_turretb_ai_return ()
{
	QCPP_ENTERF(18394, 3);
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos1 = v_forward;
	QSETV3(G->self, fld::pos1, 595347, G->v_forward);
	// makevectors(self.finalangle);
	QBUILTIN(qb::makevectors, E(G->self)->finalangle);
	// self.pos2 = v_forward;
	QSETV3(G->self, fld::pos2, 595351, G->v_forward);
	// self.ad_pos3 = self.pos1 + (self.pos2 * 0.5);
	QSETV3(G->self, fld::ad_pos3, 595357, E(G->self)->pos1 + (E(G->self)->pos2 * 0.5f));
	// self.ad_finaldest = vectoangles(self.ad_pos3);
	QBUILTIN(qb::vectoangles, E(G->self)->ad_pos3);
	QSETV3(G->self, fld::ad_finaldest, 595361, QV(OFS_RETURN));
	// self.ad_finaldest_x = self.ad_finaldest_x = -self.ad_finaldest_x;
	t0 = 0.0f - E(G->self)->ad_finaldest.x;
	QSETF(G->self, fld::ad_finaldest, 595365, t0);
	QSETF(G->self, fld::ad_finaldest, 595367, t0);
	// self.angles = ad_vectormod(self.ad_finaldest);
	QSETV(OFS_RETURN, qc::ad_vectormod(E(G->self)->ad_finaldest));
	QSETV3(G->self, fld::angles, 595371, QV(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:198
glm::vec3 ad_turretb_ai_face (float ad_halfspeed)
{
	QCPP_ENTERF(18395, 3);
	int t1;
	glm::vec3 ad_retangles, ad_newangles;
	// ad_retangles = self.angles;
	ad_retangles = E(G->self)->angles;
	// if (!self.enemy) return ad_retangles;
	if (!E(G->self)->enemy)
	{
		return QRET(ad_retangles);
	}
	// if (self.health < 1) return ad_retangles;
	if (E(G->self)->health < 1.0f)
	{
		return QRET(ad_retangles);
	}
	// if ( !ad_visxray(self.enemy, '0 0 0', '0 0 12', ad_FALSE) )
	t1 = QI(qc::ad_visxray(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 12.0f), G->cVR_OffHand));
	if (!t1)
	{
		// self.movedir = normalize((self.ad_move_state + '0 0 12') - self.origin);
		QSETV(OFS_RETURN, qbi::normalize((E(G->self)->ad_move_state + glm::vec3(0.0f, 0.0f, 12.0f)) - E(G->self)->origin));
		QSETV3(G->self, fld::movedir, 595394, QV(OFS_RETURN));
		// else self.movedir = normalize((self.enemy.origin + '0 0 12') - self.origin);
	}
	else
	{
		QSETV(OFS_RETURN, qbi::normalize((E(E(G->self)->enemy)->origin + glm::vec3(0.0f, 0.0f, 12.0f)) - E(G->self)->origin));
		QSETV3(G->self, fld::movedir, 595403, QV(OFS_RETURN));
		// self.pos1 = vectoangles(self.movedir);
	}
	QBUILTIN(qb::vectoangles, E(G->self)->movedir);
	QSETV3(G->self, fld::pos1, 595407, QV(OFS_RETURN));
	// ad_newangles = ad_turretb_axischeck(self.pos1);
	ad_newangles = qc::ad_turretb_axischeck(E(G->self)->pos1);
	// if (ad_halfspeed) {
	if (ad_halfspeed != 0.0f)
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.pos1 = v_forward;
		QSETV3(G->self, fld::pos1, 595416, G->v_forward);
		// makevectors(ad_newangles);
		QBUILTIN(qb::makevectors, ad_newangles);
		// self.pos2 = v_forward;
		QSETV3(G->self, fld::pos2, 595420, G->v_forward);
		// self.ad_pos3 = self.pos1 + (self.pos2 * 0.5);
		QSETV3(G->self, fld::ad_pos3, 595426, E(G->self)->pos1 + (E(G->self)->pos2 * 0.5f));
		// ad_newangles = vectoangles(self.ad_pos3);
		ad_newangles = QBUILTINV(qb::vectoangles, E(G->self)->ad_pos3);
		// ad_newangles_x = ad_newangles_x = -ad_newangles_x;
		ad_newangles.x = 0.0f - ad_newangles.x;
	}
	// (a copy to itself)
	// ad_retangles = ad_vectormod(ad_newangles);
	ad_retangles = qc::ad_vectormod(ad_newangles);
	// return ad_retangles;
	return QRET(ad_retangles);
}

// ad/ad_mon_turretbal.qc:250
void ad_turretb_idleA1 ()
{
	QCPP_ENTERF(18396, 2);
	// void() ad_turretb_idleA1 =[ $wakeup2, ad_turretb_idleA2 ] {ad_ai_stand();
	QCPP_STATE(12.0f, G->ad_turretb_idleA2);
	QCPP_CALL(595438, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle1.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69793, "turretb/barrel_idle1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(595444, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:253
void ad_turretb_idleA2 ()
{
	QCPP_ENTERF(18397, 2);
	// void() ad_turretb_idleA2 =[ $wakeup4, ad_turretb_idleA3 ] {ad_ai_stand(); };
	QCPP_STATE(14.0f, G->ad_turretb_idleA3);
	QCPP_CALL(595447, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:254
void ad_turretb_idleA3 ()
{
	QCPP_ENTERF(18398, 2);
	// void() ad_turretb_idleA3 =[ $wakeup6, ad_turretb_idleA4 ] {ad_ai_stand(); };
	QCPP_STATE(16.0f, G->ad_turretb_idleA4);
	QCPP_CALL(595450, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:255
void ad_turretb_idleA4 ()
{
	QCPP_ENTERF(18399, 2);
	// void() ad_turretb_idleA4 =[ $wakeup8, ad_turretb_idleA5 ] {ad_ai_stand(); };
	QCPP_STATE(18.0f, G->ad_turretb_idleA5);
	QCPP_CALL(595453, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:256
void ad_turretb_idleA5 ()
{
	QCPP_ENTERF(18400, 2);
	// void() ad_turretb_idleA5 =[ $wakeup7, ad_turretb_idleA6 ] {ad_ai_stand(); };
	QCPP_STATE(17.0f, G->ad_turretb_idleA6);
	QCPP_CALL(595456, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:257
void ad_turretb_idleA6 ()
{
	QCPP_ENTERF(18401, 2);
	// void() ad_turretb_idleA6 =[ $wakeup6, ad_turretb_idleA7 ] {ad_ai_stand(); };
	QCPP_STATE(16.0f, G->ad_turretb_idleA7);
	QCPP_CALL(595459, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:258
void ad_turretb_idleA7 ()
{
	QCPP_ENTERF(18402, 2);
	// void() ad_turretb_idleA7 =[ $wakeup5, ad_turretb_idleA8 ] {ad_ai_stand(); };
	QCPP_STATE(15.0f, G->ad_turretb_idleA8);
	QCPP_CALL(595462, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:259
void ad_turretb_idleA8 ()
{
	QCPP_ENTERF(18403, 2);
	// void() ad_turretb_idleA8 =[ $wakeup4, ad_turretb_idleA9 ] {ad_ai_stand(); };
	QCPP_STATE(14.0f, G->ad_turretb_idleA9);
	QCPP_CALL(595465, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:260
void ad_turretb_idleA9 ()
{
	QCPP_ENTERF(18404, 2);
	// void() ad_turretb_idleA9 =[ $wakeup3, ad_turretb_idleA10 ] {ad_ai_stand(); };
	QCPP_STATE(13.0f, G->ad_turretb_idleA10);
	QCPP_CALL(595468, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:261
void ad_turretb_idleA10 ()
{
	QCPP_ENTERF(18405, 2);
	// void() ad_turretb_idleA10 =[ $wakeup2, ad_turretb_idle1 ] {ad_ai_stand(); };
	QCPP_STATE(12.0f, G->ad_turretb_idle1);
	QCPP_CALL(595471, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:265
void ad_turretb_idleB1 ()
{
	QCPP_ENTERF(18406, 2);
	// void() ad_turretb_idleB1 =[ $idleB1, ad_turretb_idleB2 ] {ad_ai_stand();
	QCPP_STATE(59.0f, G->ad_turretb_idleB2);
	QCPP_CALL(595474, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle1.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69793, "turretb/barrel_idle1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(595480, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:268
void ad_turretb_idleB2 ()
{
	QCPP_ENTERF(18407, 2);
	// void() ad_turretb_idleB2 =[ $idleB2, ad_turretb_idleB3 ] {ad_ai_stand(); };
	QCPP_STATE(60.0f, G->ad_turretb_idleB3);
	QCPP_CALL(595483, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:269
void ad_turretb_idleB3 ()
{
	QCPP_ENTERF(18408, 2);
	// void() ad_turretb_idleB3 =[ $idleB3, ad_turretb_idleB4 ] {ad_ai_stand(); };
	QCPP_STATE(61.0f, G->ad_turretb_idleB4);
	QCPP_CALL(595486, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:270
void ad_turretb_idleB4 ()
{
	QCPP_ENTERF(18409, 2);
	// void() ad_turretb_idleB4 =[ $idleB4, ad_turretb_idleB5 ] {ad_ai_stand(); };
	QCPP_STATE(62.0f, G->ad_turretb_idleB5);
	QCPP_CALL(595489, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:271
void ad_turretb_idleB5 ()
{
	QCPP_ENTERF(18410, 2);
	// void() ad_turretb_idleB5 =[ $idleB5, ad_turretb_idleB6 ] {ad_ai_stand(); };
	QCPP_STATE(63.0f, G->ad_turretb_idleB6);
	QCPP_CALL(595492, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:272
void ad_turretb_idleB6 ()
{
	QCPP_ENTERF(18411, 2);
	// void() ad_turretb_idleB6 =[ $idleB6, ad_turretb_idleB7 ] {ad_ai_stand(); };
	QCPP_STATE(64.0f, G->ad_turretb_idleB7);
	QCPP_CALL(595495, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:273
void ad_turretb_idleB7 ()
{
	QCPP_ENTERF(18412, 2);
	// void() ad_turretb_idleB7 =[ $idleB7, ad_turretb_idleB8 ] {ad_ai_stand(); };
	QCPP_STATE(65.0f, G->ad_turretb_idleB8);
	QCPP_CALL(595498, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:274
void ad_turretb_idleB8 ()
{
	QCPP_ENTERF(18413, 2);
	// void() ad_turretb_idleB8 =[ $idleB8, ad_turretb_idleB9 ] {ad_ai_stand(); };
	QCPP_STATE(66.0f, G->ad_turretb_idleB9);
	QCPP_CALL(595501, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:275
void ad_turretb_idleB9 ()
{
	QCPP_ENTERF(18414, 2);
	// void() ad_turretb_idleB9 =[ $idleB9, ad_turretb_idleB10 ] {ad_ai_stand(); };
	QCPP_STATE(67.0f, G->ad_turretb_idleB10);
	QCPP_CALL(595504, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:276
void ad_turretb_idleB10 ()
{
	QCPP_ENTERF(18415, 2);
	// void() ad_turretb_idleB10 =[ $idleB10, ad_turretb_idle1 ] {ad_ai_stand(); };
	QCPP_STATE(68.0f, G->ad_turretb_idle1);
	QCPP_CALL(595507, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:280
void ad_turretb_idleC1 ()
{
	QCPP_ENTERF(18416, 2);
	// void() ad_turretb_idleC1 =[ $idleC1, ad_turretb_idleC2 ] {ad_ai_stand();
	QCPP_STATE(69.0f, G->ad_turretb_idleC2);
	QCPP_CALL(595510, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle2.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69794, "turretb/barrel_idle2.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(595516, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:283
void ad_turretb_idleC2 ()
{
	QCPP_ENTERF(18417, 2);
	// void() ad_turretb_idleC2 =[ $idleC2, ad_turretb_idleC3 ] {ad_ai_stand(); };
	QCPP_STATE(70.0f, G->ad_turretb_idleC3);
	QCPP_CALL(595519, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:284
void ad_turretb_idleC3 ()
{
	QCPP_ENTERF(18418, 2);
	// void() ad_turretb_idleC3 =[ $idleC3, ad_turretb_idleC4 ] {ad_ai_stand(); };
	QCPP_STATE(71.0f, G->ad_turretb_idleC4);
	QCPP_CALL(595522, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:285
void ad_turretb_idleC4 ()
{
	QCPP_ENTERF(18419, 2);
	// void() ad_turretb_idleC4 =[ $idleC4, ad_turretb_idleC5 ] {ad_ai_stand(); };
	QCPP_STATE(72.0f, G->ad_turretb_idleC5);
	QCPP_CALL(595525, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:286
void ad_turretb_idleC5 ()
{
	QCPP_ENTERF(18420, 2);
	// void() ad_turretb_idleC5 =[ $idleC5, ad_turretb_idleC6 ] {ad_ai_stand(); };
	QCPP_STATE(73.0f, G->ad_turretb_idleC6);
	QCPP_CALL(595528, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:287
void ad_turretb_idleC6 ()
{
	QCPP_ENTERF(18421, 2);
	// void() ad_turretb_idleC6 =[ $idleC6, ad_turretb_idleC7 ] {ad_ai_stand(); };
	QCPP_STATE(74.0f, G->ad_turretb_idleC7);
	QCPP_CALL(595531, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:288
void ad_turretb_idleC7 ()
{
	QCPP_ENTERF(18422, 2);
	// void() ad_turretb_idleC7 =[ $idleC7, ad_turretb_idle1 ] {ad_ai_stand(); };
	QCPP_STATE(75.0f, G->ad_turretb_idle1);
	QCPP_CALL(595534, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:292
void ad_turretb_idleD1 ()
{
	QCPP_ENTERF(18423, 2);
	// void() ad_turretb_idleD1 =[ $idleD1, ad_turretb_idleD2 ] {ad_ai_stand();
	QCPP_STATE(76.0f, G->ad_turretb_idleD2);
	QCPP_CALL(595537, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle2.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69794, "turretb/barrel_idle2.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(595543, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:295
void ad_turretb_idleD2 ()
{
	QCPP_ENTERF(18424, 2);
	// void() ad_turretb_idleD2 =[ $idleD2, ad_turretb_idleD3 ] {ad_ai_stand(); };
	QCPP_STATE(77.0f, G->ad_turretb_idleD3);
	QCPP_CALL(595546, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:296
void ad_turretb_idleD3 ()
{
	QCPP_ENTERF(18425, 2);
	// void() ad_turretb_idleD3 =[ $idleD3, ad_turretb_idleD4 ] {ad_ai_stand(); };
	QCPP_STATE(78.0f, G->ad_turretb_idleD4);
	QCPP_CALL(595549, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:297
void ad_turretb_idleD4 ()
{
	QCPP_ENTERF(18426, 2);
	// void() ad_turretb_idleD4 =[ $idleD4, ad_turretb_idleD5 ] {ad_ai_stand(); };
	QCPP_STATE(79.0f, G->ad_turretb_idleD5);
	QCPP_CALL(595552, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:298
void ad_turretb_idleD5 ()
{
	QCPP_ENTERF(18427, 2);
	// void() ad_turretb_idleD5 =[ $idleD5, ad_turretb_idleD6 ] {ad_ai_stand(); };
	QCPP_STATE(80.0f, G->ad_turretb_idleD6);
	QCPP_CALL(595555, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:299
void ad_turretb_idleD6 ()
{
	QCPP_ENTERF(18428, 2);
	// void() ad_turretb_idleD6 =[ $idleD6, ad_turretb_idleD7 ] {ad_ai_stand(); };
	QCPP_STATE(81.0f, G->ad_turretb_idleD7);
	QCPP_CALL(595558, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:300
void ad_turretb_idleD7 ()
{
	QCPP_ENTERF(18429, 2);
	// void() ad_turretb_idleD7 =[ $idleD7, ad_turretb_idleD8 ] {ad_ai_stand(); };
	QCPP_STATE(82.0f, G->ad_turretb_idleD8);
	QCPP_CALL(595561, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:301
void ad_turretb_idleD8 ()
{
	QCPP_ENTERF(18430, 2);
	// void() ad_turretb_idleD8 =[ $idleD8, ad_turretb_idleD9 ] {ad_ai_stand(); };
	QCPP_STATE(83.0f, G->ad_turretb_idleD9);
	QCPP_CALL(595564, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:302
void ad_turretb_idleD9 ()
{
	QCPP_ENTERF(18431, 2);
	// void() ad_turretb_idleD9 =[ $idleD9, ad_turretb_idleD10 ] {ad_ai_stand(); };
	QCPP_STATE(84.0f, G->ad_turretb_idleD10);
	QCPP_CALL(595567, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:303
void ad_turretb_idleD10 ()
{
	QCPP_ENTERF(18432, 2);
	// void() ad_turretb_idleD10 =[ $idleD10, ad_turretb_idle1 ] {ad_ai_stand(); };
	QCPP_STATE(85.0f, G->ad_turretb_idle1);
	QCPP_CALL(595570, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:307
void ad_turretb_idle1 ()
{
	QCPP_ENTERF(18433, 4);
	// void() ad_turretb_idle1 =[ $wakeup1, ad_turretb_idle2 ] {
	QCPP_STATE(11.0f, G->ad_turretb_idle2);
	// self.state = ad_TURRETB_OPENED;
	QSETF(G->self, fld::state, 595573, G->TRUE_);
	// ad_turretb_resetorigin();
	qc::ad_turretb_resetorigin();
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// ad_ai_stand();
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:314
void ad_turretb_idle2 ()
{
	QCPP_ENTERF(18434, 2);
	// void() ad_turretb_idle2 =[ $wakeup1, ad_turretb_idle3 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle3);
	QCPP_CALL(595580, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:315
void ad_turretb_idle3 ()
{
	QCPP_ENTERF(18435, 2);
	// void() ad_turretb_idle3 =[ $wakeup1, ad_turretb_idle4 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle4);
	QCPP_CALL(595583, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:316
void ad_turretb_idle4 ()
{
	QCPP_ENTERF(18436, 2);
	// void() ad_turretb_idle4 =[ $wakeup1, ad_turretb_idle5 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle5);
	QCPP_CALL(595586, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:317
void ad_turretb_idle5 ()
{
	QCPP_ENTERF(18437, 2);
	// void() ad_turretb_idle5 =[ $wakeup1, ad_turretb_idle6 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle6);
	QCPP_CALL(595589, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:318
void ad_turretb_idle6 ()
{
	QCPP_ENTERF(18438, 2);
	// void() ad_turretb_idle6 =[ $wakeup1, ad_turretb_idle7 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle7);
	QCPP_CALL(595592, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:319
void ad_turretb_idle7 ()
{
	QCPP_ENTERF(18439, 2);
	// void() ad_turretb_idle7 =[ $wakeup1, ad_turretb_idle8 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle8);
	QCPP_CALL(595595, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:320
void ad_turretb_idle8 ()
{
	QCPP_ENTERF(18440, 2);
	// void() ad_turretb_idle8 =[ $wakeup1, ad_turretb_idle9 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle9);
	QCPP_CALL(595598, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:321
void ad_turretb_idle9 ()
{
	QCPP_ENTERF(18441, 2);
	// void() ad_turretb_idle9 =[ $wakeup1, ad_turretb_idle10 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle10);
	QCPP_CALL(595601, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:322
void ad_turretb_idle10 ()
{
	QCPP_ENTERF(18442, 4);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_turretb_idle10 =[ $wakeup1, ad_turretb_idle1 ] {
	QCPP_STATE(11.0f, G->ad_turretb_idle1);
	// self.ad_idlebusy = ad_FALSE;
	QSETF(G->self, fld::ad_idlebusy, 595604, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION && !self.enemy) {
	F(OFS_RETURN) = qbi::random();
	t0 = QI(F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_);
	if (t0)
	{
		t1 = QI(QCPP_ENOT(E(G->self)->enemy));
	}
	if (QF(t0) && QF(t1))
	{
		// ad_turretb_rotate(25);
		qc::ad_turretb_rotate(25.0f);
		// self.ad_idlebusy = ad_TRUE;
		QSETF(G->self, fld::ad_idlebusy, 595615, G->TRUE_);
		// self.lefty = self.lip;
		QSETF(G->self, fld::lefty, 595618, E(G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(G->self)->lefty == E(G->self)->lip)) break;
			F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
			QSETF(G->self, fld::lefty, 595627, F(OFS_RETURN));
		}
		// self.lip = self.lefty;
		QSETF(G->self, fld::lip, 595631, E(G->self)->lefty);
		// if (self.lip < 1) self.think = ad_turretb_idleA1;  // Push barrels out/in
		if (E(G->self)->lip < 1.0f)
		{
			QSETI(G->self, fld::think, 595636, G->ad_turretb_idleA1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.lip < 2) self.think = ad_turretb_idleB1; // Slight rotate
		if (E(G->self)->lip < 2.0f)
		{
			QSETI(G->self, fld::think, 595642, G->ad_turretb_idleB1);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.lip < 3) self.think = ad_turretb_idleC1; // Slight Twist
		if (E(G->self)->lip < 3.0f)
		{
			QSETI(G->self, fld::think, 595648, G->ad_turretb_idleC1);
			// };
			QCPP_LEAVE(); return;
		}
		// else self.think = ad_turretb_idleD1;     // Full rotate
		QSETI(G->self, fld::think, 595651, G->ad_turretb_idleD1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:343
void ad_turretb_opening1 ()
{
	QCPP_ENTERF(18443, 9);
	// void() ad_turretb_opening1 = [ $move1, ad_turretb_opening2 ] {
	QCPP_STATE(1.0f, G->ad_turretb_opening2);
	// self.state = ad_TURRETB_OPENING;
	QSETF(G->self, fld::state, 595655, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69794, "turretb/barrel_idle2.wav"), 1.0f, G->TRUE_);
	// if (self.ad_turretopening != "") ad_trigger_strs(self.ad_turretopening, self.enemy);
	if (QI(QCPP_SNE(E(G->self)->ad_turretopening, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_turretopening)), QI(QF(E(G->self)->enemy)));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:350
void ad_turretb_opening2 ()
{
	QCPP_ENTERF(18444, 2);
	// void() ad_turretb_opening2 = [ $move2, ad_turretb_opening3 ] {};
	QCPP_STATE(2.0f, G->ad_turretb_opening3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:351
void ad_turretb_opening3 ()
{
	QCPP_ENTERF(18445, 2);
	// void() ad_turretb_opening3 = [ $move3, ad_turretb_opening4 ] {};
	QCPP_STATE(3.0f, G->ad_turretb_opening4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:352
void ad_turretb_opening4 ()
{
	QCPP_ENTERF(18446, 2);
	// void() ad_turretb_opening4 = [ $move4, ad_turretb_opening5 ] {};
	QCPP_STATE(4.0f, G->ad_turretb_opening5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:353
void ad_turretb_opening5 ()
{
	QCPP_ENTERF(18447, 2);
	// void() ad_turretb_opening5 = [ $move5, ad_turretb_opening6 ] {};
	QCPP_STATE(5.0f, G->ad_turretb_opening6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:354
void ad_turretb_opening6 ()
{
	QCPP_ENTERF(18448, 2);
	// void() ad_turretb_opening6 = [ $move6, ad_turretb_opening7 ] {};
	QCPP_STATE(6.0f, G->ad_turretb_opening7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:355
void ad_turretb_opening7 ()
{
	QCPP_ENTERF(18449, 2);
	// void() ad_turretb_opening7 = [ $move7, ad_turretb_opening8 ] {};
	QCPP_STATE(7.0f, G->ad_turretb_opening8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:356
void ad_turretb_opening8 ()
{
	QCPP_ENTERF(18450, 11);
	// void() ad_turretb_opening8 = [ $move9, ad_turretb_wakeup ] {
	QCPP_STATE(9.0f, G->ad_turretb_wakeup);
	// self.state = ad_TURRETB_OPENED;
	QSETF(G->self, fld::state, 595683, G->TRUE_);
	// self.takedamage = ad_DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 595685, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 595687, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (!self.enemy) self.think = ad_turretb_idle1;
	if (!E(G->self)->enemy)
	{
		QSETI(G->self, fld::think, 595695, G->ad_turretb_idle1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:370
void ad_turretb_wakeup ()
{
	QCPP_ENTERF(18451, 9);
	// void() ad_turretb_wakeup =[ $wakeup4, ad_turretb_wakeup2 ] {
	QCPP_STATE(14.0f, G->ad_turretb_wakeup2);
	// self.ad_attack_timer = time + self.waitmin;
	QSETF(G->self, fld::ad_attack_timer, 595701, G->time + E(G->self)->waitmin);
	// self.state = ad_TURRETB_BARREL;
	QSETF(G->self, fld::state, 595703, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.angles = ad_turretb_ai_face(ad_TRUE);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->TRUE_));
	QSETV3(G->self, fld::angles, 595707, QV(OFS_RETURN));
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69793, "turretb/barrel_idle1.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:379
void ad_turretb_wakeup2 ()
{
	QCPP_ENTERF(18452, 3);
	// void() ad_turretb_wakeup2 =[ $wakeup6, ad_turretb_wakeup3 ] {self.angles = ad_turretb_ai_face(ad_TRUE);};
	QCPP_STATE(16.0f, G->ad_turretb_wakeup3);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->TRUE_));
	QSETV3(G->self, fld::angles, 595719, QV(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:380
void ad_turretb_wakeup3 ()
{
	QCPP_ENTERF(18453, 3);
	// void() ad_turretb_wakeup3 =[ $wakeup8, ad_turretb_wakeup4 ] {self.angles = ad_turretb_ai_face(ad_TRUE);};
	QCPP_STATE(18.0f, G->ad_turretb_wakeup4);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->TRUE_));
	QSETV3(G->self, fld::angles, 595725, QV(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:381
void ad_turretb_wakeup4 ()
{
	QCPP_ENTERF(18454, 3);
	// void() ad_turretb_wakeup4 =[ $wakeup10, ad_turretb_combat ] {self.angles = ad_turretb_ai_face(ad_FALSE);};
	QCPP_STATE(20.0f, G->ad_turretb_combat);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->cVR_OffHand));
	QSETV3(G->self, fld::angles, 595731, QV(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:386
void ad_turretb_closed ()
{
	QCPP_ENTERF(18455, 8);
	int t0;
	// void() ad_turretb_closed = [ $move1, ad_turretb_closed ] {
	QCPP_STATE(1.0f, G->ad_turretb_closed);
	// self.state = ad_TURRETB_CLOSED;
	QSETF(G->self, fld::state, 595735, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 595737, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 595739, 0.0f);
	// ad_turretb_resetorigin();
	qc::ad_turretb_resetorigin();
	// if (self.ad_attack_timer < time) {
	if (E(G->self)->ad_attack_timer < G->time)
	{
		// if (self.ad_passive_mode) self.ad_passive_mode = ad_FALSE;
		if (E(G->self)->ad_passive_mode != 0.0f)
		{
			QSETF(G->self, fld::ad_passive_mode, 595748, 0.0f);
		}
		// if (self.ad_passive_state) self.ad_passive_state = ad_FALSE;
		if (E(G->self)->ad_passive_state != 0.0f)
		{
			QSETF(G->self, fld::ad_passive_state, 595753, 0.0f);
		}
		// if (ad_FindTarget ()) {
		t0 = QI(qc::ad_FindTarget() != 0.0f);
		if (t0)
		{
			// if (!self.enemy) return;
			if (!E(G->self)->enemy)
			{
				QCPP_LEAVE(); return;
			}
			// self.ad_finaldest = ad_turretb_ai_face(ad_FALSE);
			QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->cVR_OffHand));
			QSETV3(G->self, fld::ad_finaldest, 595763, QV(OFS_RETURN));
			// self.ad_finaldest_x = -self.ad_finaldest_x;
			QSETF(G->self, fld::ad_finaldest, 595767, 0.0f - E(G->self)->ad_finaldest.x);
			// if ( ad_visang(self.enemy, '0 0 0', self.ad_finaldest, ad_FALSE) ) {
			t0 = QI(qc::ad_visang(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->ad_finaldest, G->cVR_OffHand) != 0.0f);
			if (t0)
			{
				// self.lip = ad_range_distance(self.enemy, ad_FALSE);
				F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
				QSETF(G->self, fld::lip, 595779, F(OFS_RETURN));
				// if (self.lip >= self.distance) {
				if (E(G->self)->lip >= E(G->self)->distance)
				{
					// self.enemy = self.goalentity = self.ad_movetarget = world;
					QSETI(G->self, fld::ad_movetarget, 595785, G->world);
					QSETI(G->self, fld::goalentity, 595787, G->world);
					QSETI(G->self, fld::enemy, 595789, G->world);
					// self.think = ad_turretb_closed;
					QSETI(G->self, fld::think, 595791, G->ad_turretb_closed);
					// else self.think = ad_turretb_opening1;
					goto s595805;
				}
				QSETI(G->self, fld::think, 595794, G->ad_turretb_opening1);
				// };
				QCPP_LEAVE(); return;
			}
			// self.enemy = self.goalentity = self.ad_movetarget = world;
			QSETI(G->self, fld::ad_movetarget, 595797, G->world);
			QSETI(G->self, fld::goalentity, 595799, G->world);
			QSETI(G->self, fld::enemy, 595801, G->world);
			// self.think = ad_turretb_closed;
			QSETI(G->self, fld::think, 595803, G->ad_turretb_closed);
		}
		// };
	}
s595805:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:433
void ad_turretb_return ()
{
	QCPP_ENTERF(18456, 4);
	// void() ad_turretb_return =[ $wakeup8, ad_turretb_return2 ] {
	QCPP_STATE(18.0f, G->ad_turretb_return2);
	// self.state = ad_TURRETB_BARREL;
	QSETF(G->self, fld::state, 595807, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_turretb_ai_return();
	qc::ad_turretb_ai_return();
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69793, "turretb/barrel_idle1.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:439
void ad_turretb_return2 ()
{
	QCPP_ENTERF(18457, 2);
	// void() ad_turretb_return2 =[ $wakeup6, ad_turretb_return3 ] {ad_turretb_ai_return();};
	QCPP_STATE(16.0f, G->ad_turretb_return3);
	QCPP_CALL(595818, 0, qct::ad_turretb_ai_return);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:440
void ad_turretb_return3 ()
{
	QCPP_ENTERF(18458, 2);
	// void() ad_turretb_return3 =[ $wakeup4, ad_turretb_return4 ] {ad_turretb_ai_return();};
	QCPP_STATE(14.0f, G->ad_turretb_return4);
	QCPP_CALL(595821, 0, qct::ad_turretb_ai_return);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:441
void ad_turretb_return4 ()
{
	QCPP_ENTERF(18459, 7);
	// void() ad_turretb_return4 =[ $wakeup2, ad_turretb_closing1 ] {
	QCPP_STATE(12.0f, G->ad_turretb_closing1);
	// self.angles = self.finalangle;
	QSETV3(G->self, fld::angles, 595825, E(G->self)->finalangle);
	// self.fixangle = ad_TRUE;
	QSETF(G->self, fld::fixangle, 595827, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:450
void ad_turretb_closing1 ()
{
	QCPP_ENTERF(18460, 13);
	// void() ad_turretb_closing1 = [ $move8, ad_turretb_closing2 ] {
	QCPP_STATE(8.0f, G->ad_turretb_closing2);
	// self.state = ad_TURRETB_CLOSING;
	QSETF(G->self, fld::state, 595831, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 595833, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 595835, 0.0f);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69794, "turretb/barrel_idle2.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:458
void ad_turretb_closing2 ()
{
	QCPP_ENTERF(18461, 2);
	// void() ad_turretb_closing2 = [ $move7, ad_turretb_closing3 ] {};
	QCPP_STATE(7.0f, G->ad_turretb_closing3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:459
void ad_turretb_closing3 ()
{
	QCPP_ENTERF(18462, 2);
	// void() ad_turretb_closing3 = [ $move6, ad_turretb_closing4 ] {};
	QCPP_STATE(6.0f, G->ad_turretb_closing4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:460
void ad_turretb_closing4 ()
{
	QCPP_ENTERF(18463, 2);
	// void() ad_turretb_closing4 = [ $move5, ad_turretb_closing5 ] {};
	QCPP_STATE(5.0f, G->ad_turretb_closing5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:461
void ad_turretb_closing5 ()
{
	QCPP_ENTERF(18464, 2);
	// void() ad_turretb_closing5 = [ $move4, ad_turretb_closing6 ] {};
	QCPP_STATE(4.0f, G->ad_turretb_closing6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:462
void ad_turretb_closing6 ()
{
	QCPP_ENTERF(18465, 4);
	// void() ad_turretb_closing6 = [ $move3, ad_turretb_closing7 ] {
	QCPP_STATE(3.0f, G->ad_turretb_closing7);
	// if (self.ad_turretclosing != "") ad_trigger_strs(self.ad_turretclosing, self.ad_oldenemy);
	if (QI(QCPP_SNE(E(G->self)->ad_turretclosing, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_turretclosing)), QI(QF(E(G->self)->ad_oldenemy)));
	}
	// self.ad_oldenemy = world;
	QSETI(G->self, fld::ad_oldenemy, 595859, G->world);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:466
void ad_turretb_closing7 ()
{
	QCPP_ENTERF(18466, 2);
	// void() ad_turretb_closing7 = [ $move2, ad_turretb_closing8 ] {};
	QCPP_STATE(2.0f, G->ad_turretb_closing8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:467
void ad_turretb_closing8 ()
{
	QCPP_ENTERF(18467, 4);
	float t0;
	// void() ad_turretb_closing8 = [ $move1, ad_turretb_closed ] {
	QCPP_STATE(1.0f, G->ad_turretb_closed);
	// self.ad_attack_timer = time + self.ad_waitmin2 + (random() * self.ad_waitmin2);
	t0 = G->time + E(G->self)->ad_waitmin2;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_waitmin2);
	QSETF(G->self, fld::ad_attack_timer, 595871, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:475
void ad_turretb_stand ()
{
	QCPP_ENTERF(18468, 3);
	// if (self.ad_attack_timer < 0) self.ad_attack_timer = time + self.ad_waitmin3;
	if (E(G->self)->ad_attack_timer < 0.0f)
	{
		QSETF(G->self, fld::ad_attack_timer, 595879, G->time + E(G->self)->ad_waitmin3);
		// else self.ad_attack_timer = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_timer, 595882, 0.0f);
		// ad_turretb_resetorigin();
	}
	qc::ad_turretb_resetorigin();
	// if (self.state == ad_TURRETB_CLOSED) ad_turretb_closed();
	if (E(G->self)->state == G->cVR_OffHand)
	{
		qc::ad_turretb_closed();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_TURRETB_OPENED) ad_turretb_idle1();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_turretb_idle1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:491
void ad_turretb_combat ()
{
	QCPP_ENTERF(18469, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_turretb_combat =[ $run1, ad_turretb_combat ] {
	QCPP_STATE(21.0f, G->ad_turretb_combat);
	// self.state = ad_TURRETB_COMBAT;
	QSETF(G->self, fld::state, 595896, G->AID_LAVA_NAILS_);
	// ad_turretb_resetorigin();
	qc::ad_turretb_resetorigin();
	// if (self.ad_attack_timer < time && !self.ad_turretlocked) {
	t0 = QI(E(G->self)->ad_attack_timer < G->time);
	if (t0)
	{
		t1 = !E(G->self)->ad_turretlocked;
	}
	if (QF(t0) && t1)
	{
		// self.ad_oldenemy = self.enemy;
		QSETI(G->self, fld::ad_oldenemy, 595907, E(G->self)->enemy);
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		QSETI(G->self, fld::ad_movetarget, 595909, G->world);
		QSETI(G->self, fld::goalentity, 595911, G->world);
		QSETI(G->self, fld::enemy, 595913, G->world);
		// ad_turretb_return();
		qc::ad_turretb_return();
		// };
		QCPP_LEAVE(); return;
	}
	// self.angles = ad_turretb_ai_face(ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->cVR_OffHand));
	QSETV3(G->self, fld::angles, 595919, QV(OFS_RETURN));
	// ad_ai_run(0);
	qc::ad_ai_run(0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:516
void ad_turretb_run ()
{
	QCPP_ENTERF(18470, 9);
	glm::vec3 v0;
	// self.ad_attack_timer = time + self.waitmin;
	QSETF(G->self, fld::ad_attack_timer, 595926, G->time + E(G->self)->waitmin);
	// self.ad_move_state = self.enemy.origin;
	v0 = E(E(G->self)->enemy)->origin;
	QSETV3(G->self, fld::ad_move_state, 595930, v0);
	// ad_turretb_resetorigin();
	qc::ad_turretb_resetorigin();
	// if (self.state == ad_TURRETB_CLOSED) ad_turretb_opening1();
	if (E(G->self)->state == G->cVR_OffHand)
	{
		qc::ad_turretb_opening1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_TURRETB_OPENED) ad_turretb_wakeup();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_turretb_wakeup();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_TURRETB_COMBAT) ad_turretb_combat();
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		qc::ad_turretb_combat();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:533
void ad_turretb_laser (glm::vec3 ad_att_offset)
{
	QCPP_ENTERF(18471, 2);
	glm::vec3 ad_org, ad_vec;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 595957, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// ad_turretb_attvector(self.angles, ad_att_offset);
	qc::ad_turretb_attvector(E(G->self)->angles, ad_att_offset);
	// ad_org = self.origin + self.ad_attack_track;
	ad_org = E(G->self)->origin + E(G->self)->ad_attack_track;
	// ad_vec = v_forward;
	ad_vec = G->v_forward;
	// self.ad_attack_speed = ad_SPEED_TURRETBPROJ + (ad_skill * ad_SPEED_TURRETBPROJSKILL);
	QSETF(G->self, fld::ad_attack_speed, 595968, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// if (self.spawnflags & ad_MON_TURRETB_PLASMA) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
		// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONTURRETB, self.ad_attack_speed);
		qc::ad_launch_plasma(ad_org, ad_vec, G->GH_BRAKE_, E(G->self)->ad_attack_speed);
		// };
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:567
void ad_turretb_fireframe ()
{
	QCPP_ENTERF(18472, 3);
	float t0;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.05 + (0.01*(self.ad_attack_rage-self.ad_attack_chance));
	t0 = (G->time + 0.0500000007f) + (0.00999999978f * (E(G->self)->ad_attack_rage - E(G->self)->ad_attack_chance));
	QSETF(G->self, fld::nextthink, 596008, t0);
	// self.think = ad_turretb_fireframe;
	QSETI(G->self, fld::think, 596010, G->ad_turretb_fireframe);
	// self.angles = ad_turretb_ai_face(ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->cVR_OffHand));
	QSETV3(G->self, fld::angles, 596014, QV(OFS_RETURN));
	// if (self.spawnflags & ad_MON_TURRETB_TRIPLE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $blast1 + self.ad_walkframe;
		QSETF(G->self, fld::frame, 596022, 49.0f + E(G->self)->ad_walkframe);
		// if (self.ad_walkframe == 1) ad_turretb_laser('66 0 5');
		if (E(G->self)->ad_walkframe == 1.0f)
		{
			qc::ad_turretb_laser(glm::vec3(66.0f, 0.0f, 5.0f));
		}
		// if (self.ad_walkframe == 1) ad_turretb_laser('66 6 -4');
		if (E(G->self)->ad_walkframe == 1.0f)
		{
			qc::ad_turretb_laser(glm::vec3(66.0f, 6.0f, -4.0f));
		}
		// if (self.ad_walkframe == 1) ad_turretb_laser('66 -6 -4');
		if (E(G->self)->ad_walkframe == 1.0f)
		{
			qc::ad_turretb_laser(glm::vec3(66.0f, -6.0f, -4.0f));
		}
		// if (self.ad_walkframe == 2)
		if (E(G->self)->ad_walkframe == 2.0f)
		{
			// sound (self, ad_CHAN_BODY, "turretb/attack1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69804, "turretb/attack1.wav"), 1.0f, G->TRUE_);
		}
		// else {
		// self.frame = $fire1 + self.ad_walkframe;
	}
	else
	{
		QSETF(G->self, fld::frame, 596051, 22.0f + E(G->self)->ad_walkframe);
		// if (self.ad_walkframe == 1) ad_turretb_laser('66 0 5');
		switch (qcpp_case(E(G->self)->ad_walkframe))
		{
		case 1:
			qc::ad_turretb_laser(glm::vec3(66.0f, 0.0f, 5.0f));
			// else if (self.ad_walkframe == 10) ad_turretb_laser('66 0 5');
			break;
		case 10:
			qc::ad_turretb_laser(glm::vec3(66.0f, 0.0f, 5.0f));
			// else if (self.ad_walkframe == 18) ad_turretb_laser('66 0 5');
			break;
		case 18:
			qc::ad_turretb_laser(glm::vec3(66.0f, 0.0f, 5.0f));
			break;
		}
		// if (self.ad_walkframe == 2)
		if (E(G->self)->ad_walkframe == 2.0f)
		{
			// sound (self, ad_CHAN_BODY, "turretb/attack1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69804, "turretb/attack1.wav"), 1.0f, G->TRUE_);
		}
		// if (self.ad_walkframe == 11)
		if (E(G->self)->ad_walkframe == 11.0f)
		{
			// sound (self, ad_CHAN_BODY, "turretb/attack1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69804, "turretb/attack1.wav"), 1.0f, G->TRUE_);
		}
		// if (self.ad_walkframe == 19)
		if (E(G->self)->ad_walkframe == 19.0f)
		{
			// sound (self, ad_CHAN_BODY, "turretb/attack1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69804, "turretb/attack1.wav"), 1.0f, G->TRUE_);
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	QSETF(G->self, fld::ad_walkframe, 596099, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > self.ad_attack_frame) {
	if (E(G->self)->ad_walkframe > E(G->self)->ad_attack_frame)
	{
		// self.ad_walkframe = 1;
		QSETF(G->self, fld::ad_walkframe, 596105, 1.0f);
		// self.lip = ad_range_distance(self.enemy, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
		QSETF(G->self, fld::lip, 596110, F(OFS_RETURN));
		// if (self.lip >= self.distance) {
		if (E(G->self)->lip >= E(G->self)->distance)
		{
			// self.think = ad_turretb_combat;
			QSETI(G->self, fld::think, 596116, G->ad_turretb_combat);
			// self.ad_attack_timer = 0;
			QSETF(G->self, fld::ad_attack_timer, 596118, 0.0f);
			// };
			QCPP_LEAVE(); return;
		}
		// self.ad_finaldest = self.angles;
		QSETV3(G->self, fld::ad_finaldest, 596122, E(G->self)->angles);
		// self.ad_finaldest_x = -self.ad_finaldest_x;
		QSETF(G->self, fld::ad_finaldest, 596126, 0.0f - E(G->self)->ad_finaldest.x);
		// if ( !ad_visang(self.enemy, '0 0 0', self.ad_finaldest, ad_FALSE) ) {
		t0 = qc::ad_visang(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->ad_finaldest, G->cVR_OffHand);
		if (!QI(t0))
		{
			// sound (self, ad_CHAN_BODY, "turretb/spin_down.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69805, "turretb/spin_down.wav"), 1.0f, G->TRUE_);
			// self.think = ad_turretb_combat;
			QSETI(G->self, fld::think, 596141, G->ad_turretb_combat);
			// if ( ad_visxray(self.enemy, '0 0 0',  '0 0 0', ad_FALSE) ) {
			t0 = qc::ad_visxray(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f;
			if (QI(t0))
			{
				// self.ad_attack_timer = 0;
				QSETF(G->self, fld::ad_attack_timer, 596150, 0.0f);
				// else {
				goto s596172;
			}
			// self.ad_attack_timer = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random();
			QSETF(G->self, fld::ad_attack_timer, 596156, t0);
			// };
			QCPP_LEAVE(); return;
		}
		// self.ad_move_state = self.enemy.origin;
		v0 = E(E(G->self)->enemy)->origin;
		QSETV3(G->self, fld::ad_move_state, 596161, v0);
		// if (self.ad_attack_chance < self.ad_attack_rage)
		if (E(G->self)->ad_attack_chance < E(G->self)->ad_attack_rage)
		{
			// self.ad_attack_chance = self.ad_attack_chance + self.ad_attack_count;
			t0 = E(G->self)->ad_attack_chance + E(G->self)->ad_attack_count;
			QSETF(G->self, fld::ad_attack_chance, 596170, t0);
		}
		// };
	}
s596172:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:651
void ad_turretb_fire ()
{
	QCPP_ENTERF(18473, 5);
	// self.ad_walkframe = 0; self.ad_attack_chance = 0; ad_turretb_fireframe();
	QSETF(G->self, fld::ad_walkframe, 596173, 0.0f);
	QSETF(G->self, fld::ad_attack_chance, 596175, 0.0f);
	qc::ad_turretb_fireframe();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:657
glm::vec3 ad_turretb_spawnvec ()
{
	QCPP_ENTERF(18474, 2);
	// makevectors(self.finalangle);
	QBUILTIN(qb::makevectors, E(G->self)->finalangle);
	// if(self.volume) return v_forward;
	if (E(G->self)->volume != 0.0f)
	{
		return QRET(G->v_forward);
	}
	// else return -v_forward;
	return QRET(glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward);
}

// ad/ad_mon_turretbal.qc:667
void ad_turretb_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18475, 3);
	int t0;
	glm::vec3 v0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// self.dest1 = ad_turretb_spawnvec();
	QSETV(OFS_RETURN, qc::ad_turretb_spawnvec());
	QSETV3(G->self, fld::dest1, 596191, QV(OFS_RETURN));
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = E(G->self)->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(E(G->self)->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = E(G->self)->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(E(G->self)->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = E(G->self)->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(E(G->self)->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = QI(qbi::random() * 10.0f);
	qc::ad_particle_dust(E(G->self)->origin, 10.0f + QF(t0), 16.0f, G->TRUE_);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		QSETF(G->self, fld::ad_pain_finished, 596238, G->time + 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:688
void ad_turretb_die ()
{
	QCPP_ENTERF(18476, 1);
	int t0;
	glm::vec3 v0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// self.dest1 = ad_turretb_spawnvec();
	QSETV(OFS_RETURN, qc::ad_turretb_spawnvec());
	QSETV3(G->self, fld::dest1, 596243, QV(OFS_RETURN));
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = E(G->self)->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(E(G->self)->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = E(G->self)->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(E(G->self)->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = E(G->self)->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(E(G->self)->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = QI(qbi::random() * 10.0f);
	qc::ad_particle_dust(E(G->self)->origin, 10.0f + QF(t0), 16.0f, G->TRUE_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound);
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QI(QF(E(G->self)->ad_death_sound)));
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 596286, G->CONTENT_WATER_);
	// self.health = -100;
	QSETF(G->self, fld::health, 596288, -100.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	QSETF(G->self, fld::ad_gibtype, 596290, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 1);      // Base of gun barrel
	qc::ad_ThrowGib(11.0f, 1.0f);
	// ad_ThrowGib(12, 1 + rint(random()*2));  // End of barrel (max 3)
	t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(12.0f, QF(t0));
	// ad_ThrowGib(13, 2 + rint(random()*2));  // Barrel section
	t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(13.0f, QF(t0));
	// ad_ThrowGib(14, 1 + rint(random()*2));  // Main body chunks
	t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(14.0f, QF(t0));
	// ad_ThrowGib(15, 2 + rint(random()*3));  // Generic metal
	t0 = QI(2.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(15.0f, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_turretbal.qc:721
void ad_monster_turretbal ()
{
	QCPP_ENTERF(18477, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_turretbal.mdl";  // Turret
	QSETI(G->self, fld::mdl, 596328, QSTR(69806, "progs/mon_turretbal.mdl"));
	// self.ad_gib1mdl = "progs/gib_turretbal1.mdl"; // base of gun barrel
	QSETI(G->self, fld::ad_gib1mdl, 596330, QSTR(69807, "progs/gib_turretbal1.mdl"));
	// self.ad_gib2mdl = "progs/gib_turretbal2.mdl"; // end of metal barrel
	QSETI(G->self, fld::ad_gib2mdl, 596332, QSTR(69808, "progs/gib_turretbal2.mdl"));
	// self.ad_gib3mdl = "progs/gib_turretbal3.mdl"; // barrel section
	QSETI(G->self, fld::ad_gib3mdl, 596334, QSTR(69809, "progs/gib_turretbal3.mdl"));
	// self.ad_gib4mdl = "progs/gib_turretbal4.mdl"; // main body section
	QSETI(G->self, fld::ad_gib4mdl, 596336, QSTR(69810, "progs/gib_turretbal4.mdl"));
	// self.ad_gib5mdl = "progs/gib_metal1.mdl";  // generic metal chunk
	QSETI(G->self, fld::ad_gib5mdl, 596338, QSTR(69037, "progs/gib_metal1.mdl"));
	// precache_model (self.mdl);   // Turret
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_gib1mdl);  // frame of gun barrel
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);  // end of metal barrel
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);  // barrel section
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib4mdl);  // main body section
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib4mdl));
	// precache_model (self.ad_gib5mdl);  // generic metal chunk
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib5mdl));
	// self.ad_idle_sound = "turretb/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 596352, QSTR(69811, "turretb/idle1.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_idle_sound2 = "turretb/idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 596356, QSTR(69812, "turretb/idle2.wav"));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound ("turretb/barrel_idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69793, "turretb/barrel_idle1.wav"));
	// precache_sound ("turretb/barrel_idle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69794, "turretb/barrel_idle2.wav"));
	// precache_sound ("turretb/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69804, "turretb/attack1.wav"));
	// precache_sound ("turretb/spin_down.wav");
	QBUILTIN(qb::precache_sound, QSTR(69805, "turretb/spin_down.wav"));
	// precache_model (ad_MODEL_PROJ_LASER);   // Copy of enforcer laser
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
	// precache_sound (ad_SOUND_LASER_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
	// precache_sound (ad_SOUND_LASER_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
	// precache_model (ad_MODEL_PROJ_LASERBLUE);  // Blue version of laser
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASERBLUE);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// self.ad_pain_sound = "turretb/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 596380, QSTR(69813, "turretb/pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = "turretb/explode_major.wav";
	QSETI(G->self, fld::ad_death_sound, 596384, QSTR(69814, "turretb/explode_major.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// self.ad_sight_sound = "turretb/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 596388, QSTR(69815, "turretb/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 596392, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 596394, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SQUARE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 596399, G->VR_ATT_DAGGER_);
	}
	// if (self.health < 1) self.health = 180;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 596404, 180.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
	QSETF(G->self, fld::ad_gibhealth, 596406, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 596408, 0.0f);
	// self.ad_pain_flinch = 1;    // Always flinch
	QSETF(G->self, fld::ad_pain_flinch, 596410, 1.0f);
	// self.ad_pain_timeout = 1;    // Low pain threshold
	QSETF(G->self, fld::ad_pain_timeout, 596412, 1.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	QSETF(G->self, fld::ad_steptype, 596414, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 596416, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 596418, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	QSETF(G->self, fld::ad_poisonous, 596420, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	QSETF(G->self, fld::ad_no_liquiddmg, 596422, G->TRUE_);
	// self.ad_deathstring = " was blasted to hell by a Turret\n";
	QSETI(G->self, fld::ad_deathstring, 596424, QSTR(69816, " was blasted to hell by a Turret\n"));
	// self.ad_attack_offset = '66 0 0';  // Middle of three barrels
	QSETV3(G->self, fld::ad_attack_offset, 596426, glm::vec3(66.0f, 0.0f, 0.0f));
	// self.ad_sight_nofront = ad_TRUE;   // Has no front facing
	QSETF(G->self, fld::ad_sight_nofront, 596428, G->TRUE_);
	// self.ad_weaponstate = ad_FALSE;   // Open/close barrel state
	QSETF(G->self, fld::ad_weaponstate, 596430, 0.0f);
	// self.ad_movespeed = -1;    // Never move model
	QSETF(G->self, fld::ad_movespeed, 596432, -1.0f);
	// if (self.ad_attack_count < 0) self.ad_attack_count = 0;
	if (E(G->self)->ad_attack_count < 0.0f)
	{
		QSETF(G->self, fld::ad_attack_count, 596437, 0.0f);
		// else self.ad_attack_count = 1;   // Fire rate Increment
	}
	else
	{
		QSETF(G->self, fld::ad_attack_count, 596440, 1.0f);
		// self.ad_attack_rage = 5;    // Fire rate Maximum
	}
	QSETF(G->self, fld::ad_attack_rage, 596442, 5.0f);
	// if (self.spawnflags & ad_MON_TURRETB_TRIPLE) self.ad_attack_frame = 10;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_attack_frame, 596448, 10.0f);
		// else self.ad_attack_frame = 24;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_frame, 596451, 24.0f);
		// if (self.state < ad_TURRETB_CLOSED) self.state = ad_TURRETB_CLOSED;
	}
	if (E(G->self)->state < G->cVR_OffHand)
	{
		QSETF(G->self, fld::state, 596456, 0.0f);
	}
	// if (self.state > ad_TURRETB_COMBAT) self.state = ad_TURRETB_COMBAT;
	if (E(G->self)->state > G->AID_LAVA_NAILS_)
	{
		QSETF(G->self, fld::state, 596461, G->AID_LAVA_NAILS_);
	}
	// if (self.state == ad_TURRETB_CLOSED) self.frame = $move1;
	if (E(G->self)->state == G->cVR_OffHand)
	{
		QSETF(G->self, fld::frame, 596466, 1.0f);
	}
	// if (self.waitmin <= 0) self.waitmin = 2; // Give up timer
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 596471, 2.0f);
	}
	// if (self.ad_waitmin2 <= 0) self.ad_waitmin2 = 2; // Stay hidden timer
	if (E(G->self)->ad_waitmin2 <= 0.0f)
	{
		QSETF(G->self, fld::ad_waitmin2, 596476, 2.0f);
	}
	// if (self.ad_waitmin3 <= 0) self.ad_waitmin3 = 2; // Delay start turrets
	if (E(G->self)->ad_waitmin3 <= 0.0f)
	{
		QSETF(G->self, fld::ad_waitmin3, 596481, 2.0f);
	}
	// if (self.distance <= 0) self.distance = 600;// Attack distance
	if (E(G->self)->distance <= 0.0f)
	{
		QSETF(G->self, fld::distance, 596486, 600.0f);
	}
	// if (!(self.spawnflags & ad_MON_SPAWN_DELAY)) self.ad_attack_timer = -1;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		QSETF(G->self, fld::ad_attack_timer, 596491, -1.0f);
		// else self.ad_attack_timer = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_attack_timer, 596494, 0.0f);
		// if (self.angles == '0 -1 0') self.angles = '90 0 0';  // UP
	}
	if (qveq(E(G->self)->angles, glm::vec3(0.0f, -1.0f, 0.0f)))
	{
		QSETV3(G->self, fld::angles, 596499, glm::vec3(90.0f, 0.0f, 0.0f));
		// else if (self.angles == '0 -2 0') self.angles = '270 0 0'; // Down
	}
	else if (qveq(E(G->self)->angles, glm::vec3(0.0f, -2.0f, 0.0f)))
	{
		QSETV3(G->self, fld::angles, 596505, glm::vec3(270.0f, 0.0f, 0.0f));
		// else self.angles_x = 0;  // Yaw movement only (wall setup)
	}
	else
	{
		QSETF(G->self, fld::angles, 596508, 0.0f);
		// if (self.angles_x > 0) self.volume = ad_FALSE;
	}
	if (E(G->self)->angles.x > 0.0f)
	{
		QSETF(G->self, fld::volume, 596513, 0.0f);
		// else self.volume = ad_TRUE;
	}
	else
	{
		QSETF(G->self, fld::volume, 596516, G->TRUE_);
		// self.angles = ad_vectormod(self.angles);
	}
	QSETV(OFS_RETURN, qc::ad_vectormod(E(G->self)->angles));
	QSETV3(G->self, fld::angles, 596520, QV(OFS_RETURN));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.movedir = v_forward;
	QSETV3(G->self, fld::movedir, 596524, G->v_forward);
	// self.finalangle = self.angles;
	QSETV3(G->self, fld::finalangle, 596527, E(G->self)->angles);
	// if (self.volume) self.view_ofs = v_forward*8;
	if (E(G->self)->volume != 0.0f)
	{
		QSETV3(G->self, fld::view_ofs, 596533, G->v_forward * 8.0f);
		// else self.view_ofs = (-v_forward)*8;
	}
	else
	{
		QSETV3(G->self, fld::view_ofs, 596538, (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward) * 8.0f);
		// if (self.t_length <= 15) self.t_length = 75;
	}
	if (E(G->self)->t_length <= 15.0f)
	{
		QSETF(G->self, fld::t_length, 596543, 75.0f);
	}
	// if (self.t_length > 90) self.t_length = 90;
	if (E(G->self)->t_length > 90.0f)
	{
		QSETF(G->self, fld::t_length, 596548, 90.0f);
	}
	// if (self.t_width <= 15) self.t_width = 75;
	if (E(G->self)->t_width <= 15.0f)
	{
		QSETF(G->self, fld::t_width, 596553, 75.0f);
	}
	// if (self.t_width > 90) self.t_width = 90;
	if (E(G->self)->t_width > 90.0f)
	{
		QSETF(G->self, fld::t_width, 596558, 90.0f);
	}
	// if (self.ad_wakeup_angle <= 0) {
	if (E(G->self)->ad_wakeup_angle <= 0.0f)
	{
		// if (!self.volume) self.ad_wakeup_angle = ad_TURRETB_WAKEUPDOWN;
		if (!QI(E(G->self)->volume))
		{
			QSETF(G->self, fld::ad_wakeup_angle, 596565, G->AID_LAVA_NAILS_);
			// else self.ad_wakeup_angle = ad_TURRETB_WAKEWALL;
		}
		else
		{
			QSETF(G->self, fld::ad_wakeup_angle, 596568, G->MOVETYPE_BOUNCE_);
			// if (self.ad_wakeup_angle > (self.t_length - self.ad_wakeup_angle))
		}
	}
	if (E(G->self)->ad_wakeup_angle > (E(G->self)->t_length - E(G->self)->ad_wakeup_angle))
	{
		// self.ad_wakeup_angle = self.t_length - self.ad_wakeup_angle;
		t0 = E(G->self)->t_length - E(G->self)->ad_wakeup_angle;
		QSETF(G->self, fld::ad_wakeup_angle, 596579, t0);
	}
	// self.ad_anglockx_x = 0 - self.t_length;
	QSETF(G->self, fld::ad_anglockx_x, 596583, 0.0f - E(G->self)->t_length);
	// self.ad_anglockx_y = 0 + self.t_length;
	QSETF(G->self, fld::ad_anglockx_y, 596586, E(G->self)->t_length);
	// self.ad_anglockx_z = self.angles_x;
	QSETF(G->self, fld::ad_anglockx_z, 596589, E(G->self)->angles.x);
	// self.ad_anglockx = ad_vectormod(self.ad_anglockx);
	QSETV(OFS_RETURN, qc::ad_vectormod(E(G->self)->ad_anglockx));
	QSETV3(G->self, fld::ad_anglockx_x, 596593, QV(OFS_RETURN));
	// self.ad_anglocky_x = 0 - self.t_width;
	QSETF(G->self, fld::ad_anglocky_x, 596597, 0.0f - E(G->self)->t_width);
	// self.ad_anglocky_y = 0 + self.t_width;
	QSETF(G->self, fld::ad_anglocky_y, 596600, E(G->self)->t_width);
	// self.ad_anglocky_z = self.angles_y;
	QSETF(G->self, fld::ad_anglocky_z, 596603, E(G->self)->angles.y);
	// self.ad_anglocky = ad_vectormod(self.ad_anglocky);
	QSETV(OFS_RETURN, qc::ad_vectormod(E(G->self)->ad_anglocky));
	QSETV3(G->self, fld::ad_anglocky_x, 596607, QV(OFS_RETURN));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 596609, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 596611, 0.0f);
	// self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 596613, 0.0f);
	// self.ad_resist_rockets = -1; // Double damage from grenades/rockets
	QSETF(G->self, fld::ad_resist_rockets, 596615, -1.0f);
	// self.ad_th_checkattack = ad_TurretbCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 596617, G->ad_TurretbCheckAttack);
	// self.ad_th_stand = ad_turretb_stand;
	QSETI(G->self, fld::ad_th_stand, 596619, G->ad_turretb_stand);
	// self.ad_th_walk = ad_turretb_stand;
	QSETI(G->self, fld::ad_th_walk, 596621, G->ad_turretb_stand);
	// self.ad_th_run = ad_turretb_run;
	QSETI(G->self, fld::ad_th_run, 596623, G->ad_turretb_run);
	// self.ad_th_missile = ad_turretb_fire;
	QSETI(G->self, fld::ad_th_missile, 596625, G->ad_turretb_fire);
	// self.ad_th_pain = ad_turretb_pain;
	QSETI(G->self, fld::ad_th_pain, 596627, G->ad_turretb_pain);
	// self.ad_th_die = ad_turretb_die;
	QSETI(G->self, fld::ad_th_die, 596629, G->ad_turretb_die);
	// self.ad_classtype = ad_CT_MONTURRETB;
	QSETF(G->self, fld::ad_classtype, 596631, G->GH_BRAKE_);
	// self.ad_classgroup = ad_CG_ROBOT;
	QSETF(G->self, fld::ad_classgroup, 596633, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVESTATIC;
	QSETF(G->self, fld::ad_classmove, 596635, G->FL_CLIENT_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_turretb_resetorigin ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_resetorigin ();
	QCPP_DONEG();
}
void ad_turretb_rotate ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_rotate (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_turretb_attvector ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_attvector (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ad_turretb_axischeck ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_turretb_axischeck (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_turretb_ai_return ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_ai_return ();
	QCPP_DONEG();
}
void ad_turretb_ai_face ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_turretb_ai_face (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_turretb_idleA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA1 ();
	QCPP_DONEG();
}
void ad_turretb_idleA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA2 ();
	QCPP_DONEG();
}
void ad_turretb_idleA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA3 ();
	QCPP_DONEG();
}
void ad_turretb_idleA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA4 ();
	QCPP_DONEG();
}
void ad_turretb_idleA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA5 ();
	QCPP_DONEG();
}
void ad_turretb_idleA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA6 ();
	QCPP_DONEG();
}
void ad_turretb_idleA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA7 ();
	QCPP_DONEG();
}
void ad_turretb_idleA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA8 ();
	QCPP_DONEG();
}
void ad_turretb_idleA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA9 ();
	QCPP_DONEG();
}
void ad_turretb_idleA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleA10 ();
	QCPP_DONEG();
}
void ad_turretb_idleB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB1 ();
	QCPP_DONEG();
}
void ad_turretb_idleB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB2 ();
	QCPP_DONEG();
}
void ad_turretb_idleB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB3 ();
	QCPP_DONEG();
}
void ad_turretb_idleB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB4 ();
	QCPP_DONEG();
}
void ad_turretb_idleB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB5 ();
	QCPP_DONEG();
}
void ad_turretb_idleB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB6 ();
	QCPP_DONEG();
}
void ad_turretb_idleB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB7 ();
	QCPP_DONEG();
}
void ad_turretb_idleB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB8 ();
	QCPP_DONEG();
}
void ad_turretb_idleB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB9 ();
	QCPP_DONEG();
}
void ad_turretb_idleB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleB10 ();
	QCPP_DONEG();
}
void ad_turretb_idleC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleC1 ();
	QCPP_DONEG();
}
void ad_turretb_idleC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleC2 ();
	QCPP_DONEG();
}
void ad_turretb_idleC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleC3 ();
	QCPP_DONEG();
}
void ad_turretb_idleC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleC4 ();
	QCPP_DONEG();
}
void ad_turretb_idleC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleC5 ();
	QCPP_DONEG();
}
void ad_turretb_idleC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleC6 ();
	QCPP_DONEG();
}
void ad_turretb_idleC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleC7 ();
	QCPP_DONEG();
}
void ad_turretb_idleD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD1 ();
	QCPP_DONEG();
}
void ad_turretb_idleD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD2 ();
	QCPP_DONEG();
}
void ad_turretb_idleD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD3 ();
	QCPP_DONEG();
}
void ad_turretb_idleD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD4 ();
	QCPP_DONEG();
}
void ad_turretb_idleD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD5 ();
	QCPP_DONEG();
}
void ad_turretb_idleD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD6 ();
	QCPP_DONEG();
}
void ad_turretb_idleD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD7 ();
	QCPP_DONEG();
}
void ad_turretb_idleD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD8 ();
	QCPP_DONEG();
}
void ad_turretb_idleD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD9 ();
	QCPP_DONEG();
}
void ad_turretb_idleD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idleD10 ();
	QCPP_DONEG();
}
void ad_turretb_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle1 ();
	QCPP_DONEG();
}
void ad_turretb_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle2 ();
	QCPP_DONEG();
}
void ad_turretb_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle3 ();
	QCPP_DONEG();
}
void ad_turretb_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle4 ();
	QCPP_DONEG();
}
void ad_turretb_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle5 ();
	QCPP_DONEG();
}
void ad_turretb_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle6 ();
	QCPP_DONEG();
}
void ad_turretb_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle7 ();
	QCPP_DONEG();
}
void ad_turretb_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle8 ();
	QCPP_DONEG();
}
void ad_turretb_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle9 ();
	QCPP_DONEG();
}
void ad_turretb_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_idle10 ();
	QCPP_DONEG();
}
void ad_turretb_opening1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_opening1 ();
	QCPP_DONEG();
}
void ad_turretb_opening2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_opening2 ();
	QCPP_DONEG();
}
void ad_turretb_opening3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_opening3 ();
	QCPP_DONEG();
}
void ad_turretb_opening4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_opening4 ();
	QCPP_DONEG();
}
void ad_turretb_opening5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_opening5 ();
	QCPP_DONEG();
}
void ad_turretb_opening6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_opening6 ();
	QCPP_DONEG();
}
void ad_turretb_opening7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_opening7 ();
	QCPP_DONEG();
}
void ad_turretb_opening8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_opening8 ();
	QCPP_DONEG();
}
void ad_turretb_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_wakeup ();
	QCPP_DONEG();
}
void ad_turretb_wakeup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_wakeup2 ();
	QCPP_DONEG();
}
void ad_turretb_wakeup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_wakeup3 ();
	QCPP_DONEG();
}
void ad_turretb_wakeup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_wakeup4 ();
	QCPP_DONEG();
}
void ad_turretb_closed ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closed ();
	QCPP_DONEG();
}
void ad_turretb_return ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_return ();
	QCPP_DONEG();
}
void ad_turretb_return2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_return2 ();
	QCPP_DONEG();
}
void ad_turretb_return3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_return3 ();
	QCPP_DONEG();
}
void ad_turretb_return4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_return4 ();
	QCPP_DONEG();
}
void ad_turretb_closing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closing1 ();
	QCPP_DONEG();
}
void ad_turretb_closing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closing2 ();
	QCPP_DONEG();
}
void ad_turretb_closing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closing3 ();
	QCPP_DONEG();
}
void ad_turretb_closing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closing4 ();
	QCPP_DONEG();
}
void ad_turretb_closing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closing5 ();
	QCPP_DONEG();
}
void ad_turretb_closing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closing6 ();
	QCPP_DONEG();
}
void ad_turretb_closing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closing7 ();
	QCPP_DONEG();
}
void ad_turretb_closing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_closing8 ();
	QCPP_DONEG();
}
void ad_turretb_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_stand ();
	QCPP_DONEG();
}
void ad_turretb_combat ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_combat ();
	QCPP_DONEG();
}
void ad_turretb_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_run ();
	QCPP_DONEG();
}
void ad_turretb_laser ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_laser (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_turretb_fireframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_fireframe ();
	QCPP_DONEG();
}
void ad_turretb_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_fire ();
	QCPP_DONEG();
}
void ad_turretb_spawnvec ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_turretb_spawnvec ();
	QSETV(OFS_RETURN, r);
}
void ad_turretb_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_turretb_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_turretb_die ();
	QCPP_DONEG();
}
void ad_monster_turretbal ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_turretbal ();
	QCPP_DONEG();
}
} // namespace qct
