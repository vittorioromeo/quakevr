// ad_mon_turretbal.cpp -- the game code of QuakeC's ad/ad_mon_turretbal.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_turretbal.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_turretbal.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int mangle = 497;
constexpr int mangle_y = 498;
constexpr int angles = 19;
constexpr int ad_attack_track = 3412;
constexpr int ad_finaldest = 3068;
constexpr int dest1 = 505;
constexpr int ad_anglockx_x = 3276;
constexpr int ad_anglockx_y = 3277;
constexpr int ad_anglockx_z = 3278;
constexpr int ad_anglocky_x = 3279;
constexpr int ad_anglocky_y = 3280;
constexpr int ad_anglocky_z = 3281;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_turretb_resetorigin = 18390;
constexpr int ad_turretb_rotate = 18391;
constexpr int ad_turretb_attvector = 18392;
constexpr int ad_turretb_axischeck = 18393;
constexpr int ad_turretb_ai_return = 18394;
constexpr int ad_turretb_ai_face = 18395;
constexpr int ad_turretb_idleA1 = 18396;
constexpr int ad_turretb_idleA2 = 18397;
constexpr int ad_turretb_idleA3 = 18398;
constexpr int ad_turretb_idleA4 = 18399;
constexpr int ad_turretb_idleA5 = 18400;
constexpr int ad_turretb_idleA6 = 18401;
constexpr int ad_turretb_idleA7 = 18402;
constexpr int ad_turretb_idleA8 = 18403;
constexpr int ad_turretb_idleA9 = 18404;
constexpr int ad_turretb_idleA10 = 18405;
constexpr int ad_turretb_idleB1 = 18406;
constexpr int ad_turretb_idleB2 = 18407;
constexpr int ad_turretb_idleB3 = 18408;
constexpr int ad_turretb_idleB4 = 18409;
constexpr int ad_turretb_idleB5 = 18410;
constexpr int ad_turretb_idleB6 = 18411;
constexpr int ad_turretb_idleB7 = 18412;
constexpr int ad_turretb_idleB8 = 18413;
constexpr int ad_turretb_idleB9 = 18414;
constexpr int ad_turretb_idleB10 = 18415;
constexpr int ad_turretb_idleC1 = 18416;
constexpr int ad_turretb_idleC2 = 18417;
constexpr int ad_turretb_idleC3 = 18418;
constexpr int ad_turretb_idleC4 = 18419;
constexpr int ad_turretb_idleC5 = 18420;
constexpr int ad_turretb_idleC6 = 18421;
constexpr int ad_turretb_idleC7 = 18422;
constexpr int ad_turretb_idleD1 = 18423;
constexpr int ad_turretb_idleD2 = 18424;
constexpr int ad_turretb_idleD3 = 18425;
constexpr int ad_turretb_idleD4 = 18426;
constexpr int ad_turretb_idleD5 = 18427;
constexpr int ad_turretb_idleD6 = 18428;
constexpr int ad_turretb_idleD7 = 18429;
constexpr int ad_turretb_idleD8 = 18430;
constexpr int ad_turretb_idleD9 = 18431;
constexpr int ad_turretb_idleD10 = 18432;
constexpr int ad_turretb_idle1 = 18433;
constexpr int ad_turretb_idle2 = 18434;
constexpr int ad_turretb_idle3 = 18435;
constexpr int ad_turretb_idle4 = 18436;
constexpr int ad_turretb_idle5 = 18437;
constexpr int ad_turretb_idle6 = 18438;
constexpr int ad_turretb_idle7 = 18439;
constexpr int ad_turretb_idle8 = 18440;
constexpr int ad_turretb_idle9 = 18441;
constexpr int ad_turretb_idle10 = 18442;
constexpr int ad_turretb_opening1 = 18443;
constexpr int ad_turretb_opening2 = 18444;
constexpr int ad_turretb_opening3 = 18445;
constexpr int ad_turretb_opening4 = 18446;
constexpr int ad_turretb_opening5 = 18447;
constexpr int ad_turretb_opening6 = 18448;
constexpr int ad_turretb_opening7 = 18449;
constexpr int ad_turretb_opening8 = 18450;
constexpr int ad_turretb_wakeup = 18451;
constexpr int ad_turretb_wakeup2 = 18452;
constexpr int ad_turretb_wakeup3 = 18453;
constexpr int ad_turretb_wakeup4 = 18454;
constexpr int ad_turretb_closed = 18455;
constexpr int ad_turretb_return = 18456;
constexpr int ad_turretb_return2 = 18457;
constexpr int ad_turretb_return3 = 18458;
constexpr int ad_turretb_return4 = 18459;
constexpr int ad_turretb_closing1 = 18460;
constexpr int ad_turretb_closing2 = 18461;
constexpr int ad_turretb_closing3 = 18462;
constexpr int ad_turretb_closing4 = 18463;
constexpr int ad_turretb_closing5 = 18464;
constexpr int ad_turretb_closing6 = 18465;
constexpr int ad_turretb_closing7 = 18466;
constexpr int ad_turretb_closing8 = 18467;
constexpr int ad_turretb_stand = 18468;
constexpr int ad_turretb_combat = 18469;
constexpr int ad_turretb_run = 18470;
constexpr int ad_turretb_laser = 18471;
constexpr int ad_turretb_fireframe = 18472;
constexpr int ad_turretb_fire = 18473;
constexpr int ad_turretb_spawnvec = 18474;
constexpr int ad_turretb_pain = 18475;
constexpr int ad_turretb_die = 18476;
constexpr int ad_monster_turretbal = 18477;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_turretbal.qc:84
void ad_turretb_resetorigin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_resetorigin, 7);
	const Ent self = game::self ();
	// self.velocity = self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, self->oldorigin);
	// };
}

// ad/ad_mon_turretbal.qc:93
void ad_turretb_rotate (float ad_rnd_angle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_rotate, 3);
	const Ent self = game::self ();
	int t0;
	// self.mangle = '0 0 0';
	self.set (&qfields::mangle, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mangle_x = ad_crandom() * ad_rnd_angle;
	t0 = QI(qc::ad_crandom() * ad_rnd_angle);
	QSETF(G->self, fld::mangle, 595252, QF(t0));
	// self.mangle_y = ad_crandom() * ad_rnd_angle;
	t0 = QI(qc::ad_crandom() * ad_rnd_angle);
	QSETF(G->self, fld::mangle_y, 595256, QF(t0));
	// self.angles = self.finalangle + self.mangle;
	self.set (&qfields::angles, self->finalangle + self->mangle);
	// };
}

// ad/ad_mon_turretbal.qc:107
void ad_turretb_attvector (glm::vec3 ad_att_angle, glm::vec3 ad_att_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_attvector, 8);
	const Ent self = game::self ();
	// self.ad_attack_track = ad_att_angle;
	self.set (&qfields::ad_attack_track, ad_att_angle);
	// self.ad_attack_track_x = -self.ad_attack_track_x;
	QSETF(G->self, fld::ad_attack_track, 595268, 0.0f - self->ad_attack_track.x);
	// makevectors(self.ad_attack_track);
	QBUILTIN(qb::makevectors, self->ad_attack_track);
	// self.ad_attack_track = ad_attack_vector(ad_att_offset);
	QSETV(OFS_RETURN, qc::ad_attack_vector(ad_att_offset));
	self.set (&qfields::ad_attack_track, QV(OFS_RETURN));
	// };
}

// ad/ad_mon_turretbal.qc:123
glm::vec3 ad_turretb_axischeck (glm::vec3 ad_angcheck)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_axischeck, 3);
	const Ent self = game::self ();
	glm::vec3 ad_angpos1, ad_angpos2, ad_newlockx, ad_newlocky;
	// if (self.state == ad_TURRETB_CLOSED) {
	if (self->state == G->cVR_OffHand)
	{
		// ad_newlockx_x = self.ad_anglockx_x + self.ad_wakeup_angle; // (270-360)
		ad_newlockx.x = self->ad_anglockx.x + self->ad_wakeup_angle;
		// ad_newlockx_y = self.ad_anglockx_y - self.ad_wakeup_angle; // (000-090)
		ad_newlockx.y = self->ad_anglockx.y - self->ad_wakeup_angle;
		// ad_newlocky_x = self.ad_anglocky_x + self.ad_wakeup_angle; // (270-360)
		ad_newlocky.x = self->ad_anglocky.x + self->ad_wakeup_angle;
		// ad_newlocky_y = self.ad_anglocky_y - self.ad_wakeup_angle; // (000-090)
		ad_newlocky.y = self->ad_anglocky.y - self->ad_wakeup_angle;
		// else {
		// ad_newlockx = self.ad_anglockx;
	}
	else
	{
		ad_newlockx = self->ad_anglockx;
		// ad_newlocky = self.ad_anglocky;
		ad_newlocky = self->ad_anglocky;
		// ad_angpos1_x = ad_anglemod(ad_angcheck_x - self.ad_anglockx_z);
	}
	ad_angpos1.x = qc::ad_anglemod(ad_angcheck.x - self->ad_anglockx.z);
	// ad_angpos1_y = ad_anglemod(ad_angcheck_y - self.ad_anglocky_z);
	ad_angpos1.y = qc::ad_anglemod(ad_angcheck.y - self->ad_anglocky.z);
	// ad_angpos1_z = 0;
	ad_angpos1.z = 0.0f;
	// ad_angpos2 = ad_angcheck;
	ad_angpos2 = ad_angcheck;
	// if (ad_angpos1_x >= 180 && ad_angpos1_x <= ad_newlockx_x)
	if ((ad_angpos1.x >= 180.0f) && (ad_angpos1.x <= ad_newlockx.x))
	{
		// ad_angpos2_x = ad_anglemod(ad_newlockx_x + self.ad_anglockx_z);
		ad_angpos2.x = qc::ad_anglemod(ad_newlockx.x + self->ad_anglockx.z);
	}
	// if (ad_angpos1_x < 180 && ad_angpos1_x >= ad_newlockx_y)
	if ((ad_angpos1.x < 180.0f) && (ad_angpos1.x >= ad_newlockx.y))
	{
		// ad_angpos2_x = ad_anglemod(ad_newlockx_y + self.ad_anglockx_z);
		ad_angpos2.x = qc::ad_anglemod(ad_newlockx.y + self->ad_anglockx.z);
	}
	// if (self.volume) {
	if (self->volume != 0.0f)
	{
		// if (ad_angpos1_y >= 180 && ad_angpos1_y <= ad_newlocky_x)
		if ((ad_angpos1.y >= 180.0f) && (ad_angpos1.y <= ad_newlocky.x))
		{
			// ad_angpos2_y = ad_anglemod(ad_newlocky_x + self.ad_anglocky_z);
			ad_angpos2.y = qc::ad_anglemod(ad_newlocky.x + self->ad_anglocky.z);
		}
		// if (ad_angpos1_y < 180 && ad_angpos1_y >= ad_newlocky_y)
		if ((ad_angpos1.y < 180.0f) && (ad_angpos1.y >= ad_newlocky.y))
		{
			// ad_angpos2_y = ad_anglemod(ad_newlocky_y + self.ad_anglocky_z);
			ad_angpos2.y = qc::ad_anglemod(ad_newlocky.y + self->ad_anglocky.z);
		}
		// return ad_angpos2;
	}
	return ad_angpos2;
}

// ad/ad_mon_turretbal.qc:173
void ad_turretb_ai_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_ai_return, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.pos1 = v_forward;
	self.set (&qfields::pos1, G->v_forward);
	// makevectors(self.finalangle);
	QBUILTIN(qb::makevectors, self->finalangle);
	// self.pos2 = v_forward;
	self.set (&qfields::pos2, G->v_forward);
	// self.ad_pos3 = self.pos1 + (self.pos2 * 0.5);
	self.set (&qfields::ad_pos3, self->pos1 + (self->pos2 * 0.5f));
	// self.ad_finaldest = vectoangles(self.ad_pos3);
	QBUILTIN(qb::vectoangles, self->ad_pos3);
	self.set (&qfields::ad_finaldest, QV(OFS_RETURN));
	// self.ad_finaldest_x = self.ad_finaldest_x = -self.ad_finaldest_x;
	t0 = 0.0f - self->ad_finaldest.x;
	QSETF(G->self, fld::ad_finaldest, 595365, t0);
	QSETF(G->self, fld::ad_finaldest, 595367, t0);
	// self.angles = ad_vectormod(self.ad_finaldest);
	QSETV(OFS_RETURN, qc::ad_vectormod(self->ad_finaldest));
	self.set (&qfields::angles, QV(OFS_RETURN));
	// };
}

// ad/ad_mon_turretbal.qc:198
glm::vec3 ad_turretb_ai_face (float ad_halfspeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_ai_face, 3);
	const Ent self = game::self ();
	int t1;
	glm::vec3 ad_retangles, ad_newangles;
	// ad_retangles = self.angles;
	ad_retangles = self->angles;
	// if (!self.enemy) return ad_retangles;
	if (!self->enemy)
	{
		return ad_retangles;
	}
	// if (self.health < 1) return ad_retangles;
	if (self->health < 1.0f)
	{
		return ad_retangles;
	}
	// if ( !ad_visxray(self.enemy, '0 0 0', '0 0 12', ad_FALSE) )
	t1 = QI(qc::ad_visxray(QI(self->enemy.bits ()), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 12.0f), G->cVR_OffHand));
	if (!t1)
	{
		// self.movedir = normalize((self.ad_move_state + '0 0 12') - self.origin);
		QSETV(OFS_RETURN, qbi::normalize((self->ad_move_state + glm::vec3(0.0f, 0.0f, 12.0f)) - self->origin));
		self.set (&qfields::movedir, QV(OFS_RETURN));
		// else self.movedir = normalize((self.enemy.origin + '0 0 12') - self.origin);
	}
	else
	{
		QSETV(OFS_RETURN, qbi::normalize((E(self->enemy)->origin + glm::vec3(0.0f, 0.0f, 12.0f)) - self->origin));
		self.set (&qfields::movedir, QV(OFS_RETURN));
		// self.pos1 = vectoangles(self.movedir);
	}
	QBUILTIN(qb::vectoangles, self->movedir);
	self.set (&qfields::pos1, QV(OFS_RETURN));
	// ad_newangles = ad_turretb_axischeck(self.pos1);
	ad_newangles = qc::ad_turretb_axischeck(self->pos1);
	// if (ad_halfspeed) {
	if (ad_halfspeed != 0.0f)
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, self->angles);
		// self.pos1 = v_forward;
		self.set (&qfields::pos1, G->v_forward);
		// makevectors(ad_newangles);
		QBUILTIN(qb::makevectors, ad_newangles);
		// self.pos2 = v_forward;
		self.set (&qfields::pos2, G->v_forward);
		// self.ad_pos3 = self.pos1 + (self.pos2 * 0.5);
		self.set (&qfields::ad_pos3, self->pos1 + (self->pos2 * 0.5f));
		// ad_newangles = vectoangles(self.ad_pos3);
		ad_newangles = QBUILTINV(qb::vectoangles, self->ad_pos3);
		// ad_newangles_x = ad_newangles_x = -ad_newangles_x;
		ad_newangles.x = 0.0f - ad_newangles.x;
	}
	// (a copy to itself)
	// ad_retangles = ad_vectormod(ad_newangles);
	ad_retangles = qc::ad_vectormod(ad_newangles);
	// return ad_retangles;
	return ad_retangles;
}

// ad/ad_mon_turretbal.qc:250
void ad_turretb_idleA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA1, 2);
	// void() ad_turretb_idleA1 =[ $wakeup2, ad_turretb_idleA2 ] {ad_ai_stand();
	QCPP_STATE(12.0f, G->ad_turretb_idleA2);
	QCPP_CALL(595438, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle1.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69793, "turretb/barrel_idle1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(595444, 5, qct::sound);
}

// ad/ad_mon_turretbal.qc:253
void ad_turretb_idleA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA2, 2);
	// void() ad_turretb_idleA2 =[ $wakeup4, ad_turretb_idleA3 ] {ad_ai_stand(); };
	QCPP_STATE(14.0f, G->ad_turretb_idleA3);
	QCPP_CALL(595447, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:254
void ad_turretb_idleA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA3, 2);
	// void() ad_turretb_idleA3 =[ $wakeup6, ad_turretb_idleA4 ] {ad_ai_stand(); };
	QCPP_STATE(16.0f, G->ad_turretb_idleA4);
	QCPP_CALL(595450, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:255
void ad_turretb_idleA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA4, 2);
	// void() ad_turretb_idleA4 =[ $wakeup8, ad_turretb_idleA5 ] {ad_ai_stand(); };
	QCPP_STATE(18.0f, G->ad_turretb_idleA5);
	QCPP_CALL(595453, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:256
void ad_turretb_idleA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA5, 2);
	// void() ad_turretb_idleA5 =[ $wakeup7, ad_turretb_idleA6 ] {ad_ai_stand(); };
	QCPP_STATE(17.0f, G->ad_turretb_idleA6);
	QCPP_CALL(595456, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:257
void ad_turretb_idleA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA6, 2);
	// void() ad_turretb_idleA6 =[ $wakeup6, ad_turretb_idleA7 ] {ad_ai_stand(); };
	QCPP_STATE(16.0f, G->ad_turretb_idleA7);
	QCPP_CALL(595459, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:258
void ad_turretb_idleA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA7, 2);
	// void() ad_turretb_idleA7 =[ $wakeup5, ad_turretb_idleA8 ] {ad_ai_stand(); };
	QCPP_STATE(15.0f, G->ad_turretb_idleA8);
	QCPP_CALL(595462, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:259
void ad_turretb_idleA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA8, 2);
	// void() ad_turretb_idleA8 =[ $wakeup4, ad_turretb_idleA9 ] {ad_ai_stand(); };
	QCPP_STATE(14.0f, G->ad_turretb_idleA9);
	QCPP_CALL(595465, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:260
void ad_turretb_idleA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA9, 2);
	// void() ad_turretb_idleA9 =[ $wakeup3, ad_turretb_idleA10 ] {ad_ai_stand(); };
	QCPP_STATE(13.0f, G->ad_turretb_idleA10);
	QCPP_CALL(595468, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:261
void ad_turretb_idleA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleA10, 2);
	// void() ad_turretb_idleA10 =[ $wakeup2, ad_turretb_idle1 ] {ad_ai_stand(); };
	QCPP_STATE(12.0f, G->ad_turretb_idle1);
	QCPP_CALL(595471, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:265
void ad_turretb_idleB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB1, 2);
	// void() ad_turretb_idleB1 =[ $idleB1, ad_turretb_idleB2 ] {ad_ai_stand();
	QCPP_STATE(59.0f, G->ad_turretb_idleB2);
	QCPP_CALL(595474, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle1.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69793, "turretb/barrel_idle1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(595480, 5, qct::sound);
}

// ad/ad_mon_turretbal.qc:268
void ad_turretb_idleB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB2, 2);
	// void() ad_turretb_idleB2 =[ $idleB2, ad_turretb_idleB3 ] {ad_ai_stand(); };
	QCPP_STATE(60.0f, G->ad_turretb_idleB3);
	QCPP_CALL(595483, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:269
void ad_turretb_idleB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB3, 2);
	// void() ad_turretb_idleB3 =[ $idleB3, ad_turretb_idleB4 ] {ad_ai_stand(); };
	QCPP_STATE(61.0f, G->ad_turretb_idleB4);
	QCPP_CALL(595486, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:270
void ad_turretb_idleB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB4, 2);
	// void() ad_turretb_idleB4 =[ $idleB4, ad_turretb_idleB5 ] {ad_ai_stand(); };
	QCPP_STATE(62.0f, G->ad_turretb_idleB5);
	QCPP_CALL(595489, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:271
void ad_turretb_idleB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB5, 2);
	// void() ad_turretb_idleB5 =[ $idleB5, ad_turretb_idleB6 ] {ad_ai_stand(); };
	QCPP_STATE(63.0f, G->ad_turretb_idleB6);
	QCPP_CALL(595492, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:272
void ad_turretb_idleB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB6, 2);
	// void() ad_turretb_idleB6 =[ $idleB6, ad_turretb_idleB7 ] {ad_ai_stand(); };
	QCPP_STATE(64.0f, G->ad_turretb_idleB7);
	QCPP_CALL(595495, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:273
void ad_turretb_idleB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB7, 2);
	// void() ad_turretb_idleB7 =[ $idleB7, ad_turretb_idleB8 ] {ad_ai_stand(); };
	QCPP_STATE(65.0f, G->ad_turretb_idleB8);
	QCPP_CALL(595498, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:274
void ad_turretb_idleB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB8, 2);
	// void() ad_turretb_idleB8 =[ $idleB8, ad_turretb_idleB9 ] {ad_ai_stand(); };
	QCPP_STATE(66.0f, G->ad_turretb_idleB9);
	QCPP_CALL(595501, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:275
void ad_turretb_idleB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB9, 2);
	// void() ad_turretb_idleB9 =[ $idleB9, ad_turretb_idleB10 ] {ad_ai_stand(); };
	QCPP_STATE(67.0f, G->ad_turretb_idleB10);
	QCPP_CALL(595504, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:276
void ad_turretb_idleB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleB10, 2);
	// void() ad_turretb_idleB10 =[ $idleB10, ad_turretb_idle1 ] {ad_ai_stand(); };
	QCPP_STATE(68.0f, G->ad_turretb_idle1);
	QCPP_CALL(595507, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:280
void ad_turretb_idleC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleC1, 2);
	// void() ad_turretb_idleC1 =[ $idleC1, ad_turretb_idleC2 ] {ad_ai_stand();
	QCPP_STATE(69.0f, G->ad_turretb_idleC2);
	QCPP_CALL(595510, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle2.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69794, "turretb/barrel_idle2.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(595516, 5, qct::sound);
}

// ad/ad_mon_turretbal.qc:283
void ad_turretb_idleC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleC2, 2);
	// void() ad_turretb_idleC2 =[ $idleC2, ad_turretb_idleC3 ] {ad_ai_stand(); };
	QCPP_STATE(70.0f, G->ad_turretb_idleC3);
	QCPP_CALL(595519, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:284
void ad_turretb_idleC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleC3, 2);
	// void() ad_turretb_idleC3 =[ $idleC3, ad_turretb_idleC4 ] {ad_ai_stand(); };
	QCPP_STATE(71.0f, G->ad_turretb_idleC4);
	QCPP_CALL(595522, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:285
void ad_turretb_idleC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleC4, 2);
	// void() ad_turretb_idleC4 =[ $idleC4, ad_turretb_idleC5 ] {ad_ai_stand(); };
	QCPP_STATE(72.0f, G->ad_turretb_idleC5);
	QCPP_CALL(595525, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:286
void ad_turretb_idleC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleC5, 2);
	// void() ad_turretb_idleC5 =[ $idleC5, ad_turretb_idleC6 ] {ad_ai_stand(); };
	QCPP_STATE(73.0f, G->ad_turretb_idleC6);
	QCPP_CALL(595528, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:287
void ad_turretb_idleC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleC6, 2);
	// void() ad_turretb_idleC6 =[ $idleC6, ad_turretb_idleC7 ] {ad_ai_stand(); };
	QCPP_STATE(74.0f, G->ad_turretb_idleC7);
	QCPP_CALL(595531, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:288
void ad_turretb_idleC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleC7, 2);
	// void() ad_turretb_idleC7 =[ $idleC7, ad_turretb_idle1 ] {ad_ai_stand(); };
	QCPP_STATE(75.0f, G->ad_turretb_idle1);
	QCPP_CALL(595534, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:292
void ad_turretb_idleD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD1, 2);
	// void() ad_turretb_idleD1 =[ $idleD1, ad_turretb_idleD2 ] {ad_ai_stand();
	QCPP_STATE(76.0f, G->ad_turretb_idleD2);
	QCPP_CALL(595537, 0, qct::ad_ai_stand);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle2.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69794, "turretb/barrel_idle2.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(595543, 5, qct::sound);
}

// ad/ad_mon_turretbal.qc:295
void ad_turretb_idleD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD2, 2);
	// void() ad_turretb_idleD2 =[ $idleD2, ad_turretb_idleD3 ] {ad_ai_stand(); };
	QCPP_STATE(77.0f, G->ad_turretb_idleD3);
	QCPP_CALL(595546, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:296
void ad_turretb_idleD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD3, 2);
	// void() ad_turretb_idleD3 =[ $idleD3, ad_turretb_idleD4 ] {ad_ai_stand(); };
	QCPP_STATE(78.0f, G->ad_turretb_idleD4);
	QCPP_CALL(595549, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:297
void ad_turretb_idleD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD4, 2);
	// void() ad_turretb_idleD4 =[ $idleD4, ad_turretb_idleD5 ] {ad_ai_stand(); };
	QCPP_STATE(79.0f, G->ad_turretb_idleD5);
	QCPP_CALL(595552, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:298
void ad_turretb_idleD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD5, 2);
	// void() ad_turretb_idleD5 =[ $idleD5, ad_turretb_idleD6 ] {ad_ai_stand(); };
	QCPP_STATE(80.0f, G->ad_turretb_idleD6);
	QCPP_CALL(595555, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:299
void ad_turretb_idleD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD6, 2);
	// void() ad_turretb_idleD6 =[ $idleD6, ad_turretb_idleD7 ] {ad_ai_stand(); };
	QCPP_STATE(81.0f, G->ad_turretb_idleD7);
	QCPP_CALL(595558, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:300
void ad_turretb_idleD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD7, 2);
	// void() ad_turretb_idleD7 =[ $idleD7, ad_turretb_idleD8 ] {ad_ai_stand(); };
	QCPP_STATE(82.0f, G->ad_turretb_idleD8);
	QCPP_CALL(595561, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:301
void ad_turretb_idleD8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD8, 2);
	// void() ad_turretb_idleD8 =[ $idleD8, ad_turretb_idleD9 ] {ad_ai_stand(); };
	QCPP_STATE(83.0f, G->ad_turretb_idleD9);
	QCPP_CALL(595564, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:302
void ad_turretb_idleD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD9, 2);
	// void() ad_turretb_idleD9 =[ $idleD9, ad_turretb_idleD10 ] {ad_ai_stand(); };
	QCPP_STATE(84.0f, G->ad_turretb_idleD10);
	QCPP_CALL(595567, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:303
void ad_turretb_idleD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idleD10, 2);
	// void() ad_turretb_idleD10 =[ $idleD10, ad_turretb_idle1 ] {ad_ai_stand(); };
	QCPP_STATE(85.0f, G->ad_turretb_idle1);
	QCPP_CALL(595570, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:307
void ad_turretb_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle1, 4);
	// void() ad_turretb_idle1 =[ $wakeup1, ad_turretb_idle2 ] {
	QCPP_STATE(11.0f, G->ad_turretb_idle2);
	// self.state = ad_TURRETB_OPENED;
	game::self ().set (&qfields::state, G->TRUE_);
	// ad_turretb_resetorigin();
	qc::ad_turretb_resetorigin();
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// ad_ai_stand();
	qc::ad_ai_stand();
	// };
}

// ad/ad_mon_turretbal.qc:314
void ad_turretb_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle2, 2);
	// void() ad_turretb_idle2 =[ $wakeup1, ad_turretb_idle3 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle3);
	QCPP_CALL(595580, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:315
void ad_turretb_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle3, 2);
	// void() ad_turretb_idle3 =[ $wakeup1, ad_turretb_idle4 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle4);
	QCPP_CALL(595583, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:316
void ad_turretb_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle4, 2);
	// void() ad_turretb_idle4 =[ $wakeup1, ad_turretb_idle5 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle5);
	QCPP_CALL(595586, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:317
void ad_turretb_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle5, 2);
	// void() ad_turretb_idle5 =[ $wakeup1, ad_turretb_idle6 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle6);
	QCPP_CALL(595589, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:318
void ad_turretb_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle6, 2);
	// void() ad_turretb_idle6 =[ $wakeup1, ad_turretb_idle7 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle7);
	QCPP_CALL(595592, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:319
void ad_turretb_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle7, 2);
	// void() ad_turretb_idle7 =[ $wakeup1, ad_turretb_idle8 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle8);
	QCPP_CALL(595595, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:320
void ad_turretb_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle8, 2);
	// void() ad_turretb_idle8 =[ $wakeup1, ad_turretb_idle9 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle9);
	QCPP_CALL(595598, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:321
void ad_turretb_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle9, 2);
	// void() ad_turretb_idle9 =[ $wakeup1, ad_turretb_idle10 ] { ad_ai_stand(); };
	QCPP_STATE(11.0f, G->ad_turretb_idle10);
	QCPP_CALL(595601, 0, qct::ad_ai_stand);
}

// ad/ad_mon_turretbal.qc:322
void ad_turretb_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_idle10, 4);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_turretb_idle10 =[ $wakeup1, ad_turretb_idle1 ] {
	QCPP_STATE(11.0f, G->ad_turretb_idle1);
	// self.ad_idlebusy = ad_FALSE;
	self.set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION && !self.enemy) {
	F(OFS_RETURN) = qbi::random();
	t0 = QI(F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_);
	if (t0)
	{
		t1 = QI(QCPP_ENOT(self->enemy));
	}
	if (QF(t0) && QF(t1))
	{
		// ad_turretb_rotate(25);
		qc::ad_turretb_rotate(25.0f);
		// self.ad_idlebusy = ad_TRUE;
		self.set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = self.lip;
		self.set (&qfields::lefty, self->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			frame.loop (4);
			if (!(self->lefty == self->lip)) break;
			F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
			self.set (&qfields::lefty, F(OFS_RETURN));
		}
		// self.lip = self.lefty;
		self.set (&qfields::lip, self->lefty);
		// if (self.lip < 1) self.think = ad_turretb_idleA1;  // Push barrels out/in
		if (self->lip < 1.0f)
		{
			self.set (&qfields::think, G->ad_turretb_idleA1);
			// };
			return;
		}
		// else if (self.lip < 2) self.think = ad_turretb_idleB1; // Slight rotate
		if (self->lip < 2.0f)
		{
			self.set (&qfields::think, G->ad_turretb_idleB1);
			// };
			return;
		}
		// else if (self.lip < 3) self.think = ad_turretb_idleC1; // Slight Twist
		if (self->lip < 3.0f)
		{
			self.set (&qfields::think, G->ad_turretb_idleC1);
			// };
			return;
		}
		// else self.think = ad_turretb_idleD1;     // Full rotate
		self.set (&qfields::think, G->ad_turretb_idleD1);
	}
	// };
}

// ad/ad_mon_turretbal.qc:343
void ad_turretb_opening1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_opening1, 9);
	const Ent self = game::self ();
	// void() ad_turretb_opening1 = [ $move1, ad_turretb_opening2 ] {
	QCPP_STATE(1.0f, G->ad_turretb_opening2);
	// self.state = ad_TURRETB_OPENING;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69794, "turretb/barrel_idle2.wav"), 1.0f, G->TRUE_);
	// if (self.ad_turretopening != "") ad_trigger_strs(self.ad_turretopening, self.enemy);
	if (QI(QCPP_SNE(self->ad_turretopening, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(self->ad_turretopening.bits ()), QI(self->enemy.bits ()));
	}
	// };
}

// ad/ad_mon_turretbal.qc:350
void ad_turretb_opening2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_opening2, 2);
	// void() ad_turretb_opening2 = [ $move2, ad_turretb_opening3 ] {};
	QCPP_STATE(2.0f, G->ad_turretb_opening3);
}

// ad/ad_mon_turretbal.qc:351
void ad_turretb_opening3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_opening3, 2);
	// void() ad_turretb_opening3 = [ $move3, ad_turretb_opening4 ] {};
	QCPP_STATE(3.0f, G->ad_turretb_opening4);
}

// ad/ad_mon_turretbal.qc:352
void ad_turretb_opening4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_opening4, 2);
	// void() ad_turretb_opening4 = [ $move4, ad_turretb_opening5 ] {};
	QCPP_STATE(4.0f, G->ad_turretb_opening5);
}

// ad/ad_mon_turretbal.qc:353
void ad_turretb_opening5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_opening5, 2);
	// void() ad_turretb_opening5 = [ $move5, ad_turretb_opening6 ] {};
	QCPP_STATE(5.0f, G->ad_turretb_opening6);
}

// ad/ad_mon_turretbal.qc:354
void ad_turretb_opening6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_opening6, 2);
	// void() ad_turretb_opening6 = [ $move6, ad_turretb_opening7 ] {};
	QCPP_STATE(6.0f, G->ad_turretb_opening7);
}

// ad/ad_mon_turretbal.qc:355
void ad_turretb_opening7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_opening7, 2);
	// void() ad_turretb_opening7 = [ $move7, ad_turretb_opening8 ] {};
	QCPP_STATE(7.0f, G->ad_turretb_opening8);
}

// ad/ad_mon_turretbal.qc:356
void ad_turretb_opening8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_opening8, 11);
	const Ent self = game::self ();
	// void() ad_turretb_opening8 = [ $move9, ad_turretb_wakeup ] {
	QCPP_STATE(9.0f, G->ad_turretb_wakeup);
	// self.state = ad_TURRETB_OPENED;
	self.set (&qfields::state, G->TRUE_);
	// self.takedamage = ad_DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// if (!self.enemy) self.think = ad_turretb_idle1;
	if (!self->enemy)
	{
		self.set (&qfields::think, G->ad_turretb_idle1);
	}
	// };
}

// ad/ad_mon_turretbal.qc:370
void ad_turretb_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_wakeup, 9);
	const Ent self = game::self ();
	// void() ad_turretb_wakeup =[ $wakeup4, ad_turretb_wakeup2 ] {
	QCPP_STATE(14.0f, G->ad_turretb_wakeup2);
	// self.ad_attack_timer = time + self.waitmin;
	self.set (&qfields::ad_attack_timer, G->time + self->waitmin);
	// self.state = ad_TURRETB_BARREL;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.angles = ad_turretb_ai_face(ad_TRUE);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->TRUE_));
	self.set (&qfields::angles, QV(OFS_RETURN));
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69793, "turretb/barrel_idle1.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_turretbal.qc:379
void ad_turretb_wakeup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_wakeup2, 3);
	const Ent self = game::self ();
	// void() ad_turretb_wakeup2 =[ $wakeup6, ad_turretb_wakeup3 ] {self.angles = ad_turretb_ai_face(ad_TRUE);};
	QCPP_STATE(16.0f, G->ad_turretb_wakeup3);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->TRUE_));
	self.set (&qfields::angles, QV(OFS_RETURN));
}

// ad/ad_mon_turretbal.qc:380
void ad_turretb_wakeup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_wakeup3, 3);
	const Ent self = game::self ();
	// void() ad_turretb_wakeup3 =[ $wakeup8, ad_turretb_wakeup4 ] {self.angles = ad_turretb_ai_face(ad_TRUE);};
	QCPP_STATE(18.0f, G->ad_turretb_wakeup4);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->TRUE_));
	self.set (&qfields::angles, QV(OFS_RETURN));
}

// ad/ad_mon_turretbal.qc:381
void ad_turretb_wakeup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_wakeup4, 3);
	const Ent self = game::self ();
	// void() ad_turretb_wakeup4 =[ $wakeup10, ad_turretb_combat ] {self.angles = ad_turretb_ai_face(ad_FALSE);};
	QCPP_STATE(20.0f, G->ad_turretb_combat);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->cVR_OffHand));
	self.set (&qfields::angles, QV(OFS_RETURN));
}

// ad/ad_mon_turretbal.qc:386
void ad_turretb_closed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closed, 8);
	const Ent self = game::self ();
	int t0;
	// void() ad_turretb_closed = [ $move1, ad_turretb_closed ] {
	QCPP_STATE(1.0f, G->ad_turretb_closed);
	// self.state = ad_TURRETB_CLOSED;
	self.set (&qfields::state, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// ad_turretb_resetorigin();
	qc::ad_turretb_resetorigin();
	// if (self.ad_attack_timer < time) {
	if (self->ad_attack_timer < G->time)
	{
		// if (self.ad_passive_mode) self.ad_passive_mode = ad_FALSE;
		if (self->ad_passive_mode != 0.0f)
		{
			self.set (&qfields::ad_passive_mode, 0.0f);
		}
		// if (self.ad_passive_state) self.ad_passive_state = ad_FALSE;
		if (self->ad_passive_state != 0.0f)
		{
			self.set (&qfields::ad_passive_state, 0.0f);
		}
		// if (ad_FindTarget ()) {
		t0 = QI(qc::ad_FindTarget() != 0.0f);
		if (t0)
		{
			// if (!self.enemy) return;
			if (!self->enemy)
			{
				return;
			}
			// self.ad_finaldest = ad_turretb_ai_face(ad_FALSE);
			QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->cVR_OffHand));
			self.set (&qfields::ad_finaldest, QV(OFS_RETURN));
			// self.ad_finaldest_x = -self.ad_finaldest_x;
			QSETF(G->self, fld::ad_finaldest, 595767, 0.0f - self->ad_finaldest.x);
			// if ( ad_visang(self.enemy, '0 0 0', self.ad_finaldest, ad_FALSE) ) {
			t0 = QI(qc::ad_visang(QI(self->enemy.bits ()), glm::vec3(0.0f, 0.0f, 0.0f), self->ad_finaldest, G->cVR_OffHand) != 0.0f);
			if (t0)
			{
				// self.lip = ad_range_distance(self.enemy, ad_FALSE);
				F(OFS_RETURN) = qc::ad_range_distance(QI(self->enemy.bits ()), G->cVR_OffHand);
				self.set (&qfields::lip, F(OFS_RETURN));
				// if (self.lip >= self.distance) {
				if (self->lip >= self->distance)
				{
					// self.enemy = self.goalentity = self.ad_movetarget = world;
					self.set (&qfields::ad_movetarget, G->world);
					self.set (&qfields::goalentity, G->world);
					self.set (&qfields::enemy, G->world);
					// self.think = ad_turretb_closed;
					self.set (&qfields::think, G->ad_turretb_closed);
					// else self.think = ad_turretb_opening1;
					goto s595805;
				}
				self.set (&qfields::think, G->ad_turretb_opening1);
				// };
				return;
			}
			// self.enemy = self.goalentity = self.ad_movetarget = world;
			self.set (&qfields::ad_movetarget, G->world);
			self.set (&qfields::goalentity, G->world);
			self.set (&qfields::enemy, G->world);
			// self.think = ad_turretb_closed;
			self.set (&qfields::think, G->ad_turretb_closed);
		}
		// };
	}
s595805:
}

// ad/ad_mon_turretbal.qc:433
void ad_turretb_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_return, 4);
	const Ent self = game::self ();
	// void() ad_turretb_return =[ $wakeup8, ad_turretb_return2 ] {
	QCPP_STATE(18.0f, G->ad_turretb_return2);
	// self.state = ad_TURRETB_BARREL;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_turretb_ai_return();
	qc::ad_turretb_ai_return();
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69793, "turretb/barrel_idle1.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_turretbal.qc:439
void ad_turretb_return2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_return2, 2);
	// void() ad_turretb_return2 =[ $wakeup6, ad_turretb_return3 ] {ad_turretb_ai_return();};
	QCPP_STATE(16.0f, G->ad_turretb_return3);
	QCPP_CALL(595818, 0, qct::ad_turretb_ai_return);
}

// ad/ad_mon_turretbal.qc:440
void ad_turretb_return3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_return3, 2);
	// void() ad_turretb_return3 =[ $wakeup4, ad_turretb_return4 ] {ad_turretb_ai_return();};
	QCPP_STATE(14.0f, G->ad_turretb_return4);
	QCPP_CALL(595821, 0, qct::ad_turretb_ai_return);
}

// ad/ad_mon_turretbal.qc:441
void ad_turretb_return4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_return4, 7);
	const Ent self = game::self ();
	// void() ad_turretb_return4 =[ $wakeup2, ad_turretb_closing1 ] {
	QCPP_STATE(12.0f, G->ad_turretb_closing1);
	// self.angles = self.finalangle;
	self.set (&qfields::angles, self->finalangle);
	// self.fixangle = ad_TRUE;
	self.set (&qfields::fixangle, G->TRUE_);
	// };
}

// ad/ad_mon_turretbal.qc:450
void ad_turretb_closing1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closing1, 13);
	const Ent self = game::self ();
	// void() ad_turretb_closing1 = [ $move8, ad_turretb_closing2 ] {
	QCPP_STATE(8.0f, G->ad_turretb_closing2);
	// self.state = ad_TURRETB_CLOSING;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// sound (self, ad_CHAN_VOICE, "turretb/barrel_idle2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69794, "turretb/barrel_idle2.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_turretbal.qc:458
void ad_turretb_closing2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closing2, 2);
	// void() ad_turretb_closing2 = [ $move7, ad_turretb_closing3 ] {};
	QCPP_STATE(7.0f, G->ad_turretb_closing3);
}

// ad/ad_mon_turretbal.qc:459
void ad_turretb_closing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closing3, 2);
	// void() ad_turretb_closing3 = [ $move6, ad_turretb_closing4 ] {};
	QCPP_STATE(6.0f, G->ad_turretb_closing4);
}

// ad/ad_mon_turretbal.qc:460
void ad_turretb_closing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closing4, 2);
	// void() ad_turretb_closing4 = [ $move5, ad_turretb_closing5 ] {};
	QCPP_STATE(5.0f, G->ad_turretb_closing5);
}

// ad/ad_mon_turretbal.qc:461
void ad_turretb_closing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closing5, 2);
	// void() ad_turretb_closing5 = [ $move4, ad_turretb_closing6 ] {};
	QCPP_STATE(4.0f, G->ad_turretb_closing6);
}

// ad/ad_mon_turretbal.qc:462
void ad_turretb_closing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closing6, 4);
	const Ent self = game::self ();
	// void() ad_turretb_closing6 = [ $move3, ad_turretb_closing7 ] {
	QCPP_STATE(3.0f, G->ad_turretb_closing7);
	// if (self.ad_turretclosing != "") ad_trigger_strs(self.ad_turretclosing, self.ad_oldenemy);
	if (QI(QCPP_SNE(self->ad_turretclosing, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(self->ad_turretclosing.bits ()), QI(self->ad_oldenemy.bits ()));
	}
	// self.ad_oldenemy = world;
	self.set (&qfields::ad_oldenemy, G->world);
	// };
}

// ad/ad_mon_turretbal.qc:466
void ad_turretb_closing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closing7, 2);
	// void() ad_turretb_closing7 = [ $move2, ad_turretb_closing8 ] {};
	QCPP_STATE(2.0f, G->ad_turretb_closing8);
}

// ad/ad_mon_turretbal.qc:467
void ad_turretb_closing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_closing8, 4);
	const Ent self = game::self ();
	float t0;
	// void() ad_turretb_closing8 = [ $move1, ad_turretb_closed ] {
	QCPP_STATE(1.0f, G->ad_turretb_closed);
	// self.ad_attack_timer = time + self.ad_waitmin2 + (random() * self.ad_waitmin2);
	t0 = G->time + self->ad_waitmin2;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * self->ad_waitmin2);
	self.set (&qfields::ad_attack_timer, t0);
	// };
}

// ad/ad_mon_turretbal.qc:475
void ad_turretb_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_stand, 3);
	// if (self.ad_attack_timer < 0) self.ad_attack_timer = time + self.ad_waitmin3;
	if (E(G->self)->ad_attack_timer < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_timer, G->time + E(G->self)->ad_waitmin3);
		// else self.ad_attack_timer = 0;
	}
	else
	{
		game::self ().set (&qfields::ad_attack_timer, 0.0f);
		// ad_turretb_resetorigin();
	}
	qc::ad_turretb_resetorigin();
	// if (self.state == ad_TURRETB_CLOSED) ad_turretb_closed();
	if (E(G->self)->state == G->cVR_OffHand)
	{
		qc::ad_turretb_closed();
		// };
		return;
	}
	// else if (self.state == ad_TURRETB_OPENED) ad_turretb_idle1();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_turretb_idle1();
	}
	// };
}

// ad/ad_mon_turretbal.qc:491
void ad_turretb_combat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_combat, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_turretb_combat =[ $run1, ad_turretb_combat ] {
	QCPP_STATE(21.0f, G->ad_turretb_combat);
	// self.state = ad_TURRETB_COMBAT;
	game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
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
		game::self ().set (&qfields::ad_oldenemy, E(G->self)->enemy);
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		game::self ().set (&qfields::ad_movetarget, G->world);
		game::self ().set (&qfields::goalentity, G->world);
		game::self ().set (&qfields::enemy, G->world);
		// ad_turretb_return();
		qc::ad_turretb_return();
		// };
		return;
	}
	// self.angles = ad_turretb_ai_face(ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->cVR_OffHand));
	QSETV3(G->self, fld::angles, 595919, QV(OFS_RETURN));
	// ad_ai_run(0);
	qc::ad_ai_run(0.0f);
	// };
}

// ad/ad_mon_turretbal.qc:516
void ad_turretb_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_run, 9);
	glm::vec3 v0;
	// self.ad_attack_timer = time + self.waitmin;
	game::self ().set (&qfields::ad_attack_timer, G->time + E(G->self)->waitmin);
	// self.ad_move_state = self.enemy.origin;
	v0 = E(E(G->self)->enemy)->origin;
	game::self ().set (&qfields::ad_move_state, v0);
	// ad_turretb_resetorigin();
	qc::ad_turretb_resetorigin();
	// if (self.state == ad_TURRETB_CLOSED) ad_turretb_opening1();
	if (E(G->self)->state == G->cVR_OffHand)
	{
		qc::ad_turretb_opening1();
		// };
		return;
	}
	// else if (self.state == ad_TURRETB_OPENED) ad_turretb_wakeup();
	if (E(G->self)->state == G->TRUE_)
	{
		qc::ad_turretb_wakeup();
		// };
		return;
	}
	// else if (self.state == ad_TURRETB_COMBAT) ad_turretb_combat();
	if (E(G->self)->state == G->AID_LAVA_NAILS_)
	{
		qc::ad_turretb_combat();
	}
	// };
}

// ad/ad_mon_turretbal.qc:533
void ad_turretb_laser (glm::vec3 ad_att_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_laser, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org, ad_vec;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// ad_turretb_attvector(self.angles, ad_att_offset);
	qc::ad_turretb_attvector(self->angles, ad_att_offset);
	// ad_org = self.origin + self.ad_attack_track;
	ad_org = self->origin + self->ad_attack_track;
	// ad_vec = v_forward;
	ad_vec = G->v_forward;
	// self.ad_attack_speed = ad_SPEED_TURRETBPROJ + (ad_skill * ad_SPEED_TURRETBPROJSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// if (self.spawnflags & ad_MON_TURRETB_PLASMA) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
		// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONTURRETB, self.ad_attack_speed);
		qc::ad_launch_plasma(ad_org, ad_vec, G->GH_BRAKE_, self->ad_attack_speed);
		// };
		return;
	}
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
	// };
}

// ad/ad_mon_turretbal.qc:567
void ad_turretb_fireframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_fireframe, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.05 + (0.01*(self.ad_attack_rage-self.ad_attack_chance));
	t0 = (G->time + 0.0500000007f) + (0.00999999978f * (self->ad_attack_rage - self->ad_attack_chance));
	self.set (&qfields::nextthink, t0);
	// self.think = ad_turretb_fireframe;
	self.set (&qfields::think, G->ad_turretb_fireframe);
	// self.angles = ad_turretb_ai_face(ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_turretb_ai_face(G->cVR_OffHand));
	self.set (&qfields::angles, QV(OFS_RETURN));
	// if (self.spawnflags & ad_MON_TURRETB_TRIPLE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.frame = $blast1 + self.ad_walkframe;
		self.set (&qfields::frame, 49.0f + self->ad_walkframe);
		// if (self.ad_walkframe == 1) ad_turretb_laser('66 0 5');
		if (self->ad_walkframe == 1.0f)
		{
			qc::ad_turretb_laser(glm::vec3(66.0f, 0.0f, 5.0f));
		}
		// if (self.ad_walkframe == 1) ad_turretb_laser('66 6 -4');
		if (self->ad_walkframe == 1.0f)
		{
			qc::ad_turretb_laser(glm::vec3(66.0f, 6.0f, -4.0f));
		}
		// if (self.ad_walkframe == 1) ad_turretb_laser('66 -6 -4');
		if (self->ad_walkframe == 1.0f)
		{
			qc::ad_turretb_laser(glm::vec3(66.0f, -6.0f, -4.0f));
		}
		// if (self.ad_walkframe == 2)
		if (self->ad_walkframe == 2.0f)
		{
			// sound (self, ad_CHAN_BODY, "turretb/attack1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69804, "turretb/attack1.wav"), 1.0f, G->TRUE_);
		}
		// else {
		// self.frame = $fire1 + self.ad_walkframe;
	}
	else
	{
		self.set (&qfields::frame, 22.0f + self->ad_walkframe);
		// if (self.ad_walkframe == 1) ad_turretb_laser('66 0 5');
		switch (qcpp_case(self->ad_walkframe))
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
		if (self->ad_walkframe == 2.0f)
		{
			// sound (self, ad_CHAN_BODY, "turretb/attack1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69804, "turretb/attack1.wav"), 1.0f, G->TRUE_);
		}
		// if (self.ad_walkframe == 11)
		if (self->ad_walkframe == 11.0f)
		{
			// sound (self, ad_CHAN_BODY, "turretb/attack1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69804, "turretb/attack1.wav"), 1.0f, G->TRUE_);
		}
		// if (self.ad_walkframe == 19)
		if (self->ad_walkframe == 19.0f)
		{
			// sound (self, ad_CHAN_BODY, "turretb/attack1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69804, "turretb/attack1.wav"), 1.0f, G->TRUE_);
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > self.ad_attack_frame) {
	if (self->ad_walkframe > self->ad_attack_frame)
	{
		// self.ad_walkframe = 1;
		self.set (&qfields::ad_walkframe, 1.0f);
		// self.lip = ad_range_distance(self.enemy, ad_FALSE);
		F(OFS_RETURN) = qc::ad_range_distance(QI(self->enemy.bits ()), G->cVR_OffHand);
		self.set (&qfields::lip, F(OFS_RETURN));
		// if (self.lip >= self.distance) {
		if (self->lip >= self->distance)
		{
			// self.think = ad_turretb_combat;
			self.set (&qfields::think, G->ad_turretb_combat);
			// self.ad_attack_timer = 0;
			self.set (&qfields::ad_attack_timer, 0.0f);
			// };
			return;
		}
		// self.ad_finaldest = self.angles;
		self.set (&qfields::ad_finaldest, self->angles);
		// self.ad_finaldest_x = -self.ad_finaldest_x;
		QSETF(G->self, fld::ad_finaldest, 596126, 0.0f - self->ad_finaldest.x);
		// if ( !ad_visang(self.enemy, '0 0 0', self.ad_finaldest, ad_FALSE) ) {
		t0 = qc::ad_visang(QI(self->enemy.bits ()), glm::vec3(0.0f, 0.0f, 0.0f), self->ad_finaldest, G->cVR_OffHand);
		if (!QI(t0))
		{
			// sound (self, ad_CHAN_BODY, "turretb/spin_down.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69805, "turretb/spin_down.wav"), 1.0f, G->TRUE_);
			// self.think = ad_turretb_combat;
			self.set (&qfields::think, G->ad_turretb_combat);
			// if ( ad_visxray(self.enemy, '0 0 0',  '0 0 0', ad_FALSE) ) {
			t0 = qc::ad_visxray(QI(self->enemy.bits ()), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f;
			if (QI(t0))
			{
				// self.ad_attack_timer = 0;
				self.set (&qfields::ad_attack_timer, 0.0f);
				// else {
				goto s596172;
			}
			// self.ad_attack_timer = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random();
			self.set (&qfields::ad_attack_timer, t0);
			// };
			return;
		}
		// self.ad_move_state = self.enemy.origin;
		v0 = E(self->enemy)->origin;
		self.set (&qfields::ad_move_state, v0);
		// if (self.ad_attack_chance < self.ad_attack_rage)
		if (self->ad_attack_chance < self->ad_attack_rage)
		{
			// self.ad_attack_chance = self.ad_attack_chance + self.ad_attack_count;
			t0 = self->ad_attack_chance + self->ad_attack_count;
			self.set (&qfields::ad_attack_chance, t0);
		}
		// };
	}
s596172:
}

// ad/ad_mon_turretbal.qc:651
void ad_turretb_fire ()
{
	const FnFrame frame (fnum::ad_turretb_fire, 5);
	const Ent self = game::self ();
	// self.ad_walkframe = 0; self.ad_attack_chance = 0; ad_turretb_fireframe();
	self.set (&qfields::ad_walkframe, 0.0f);
	self.set (&qfields::ad_attack_chance, 0.0f);
	qc::ad_turretb_fireframe();
	// };
}

// ad/ad_mon_turretbal.qc:657
glm::vec3 ad_turretb_spawnvec ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_spawnvec, 2);
	const Ent self = game::self ();
	// makevectors(self.finalangle);
	QBUILTIN(qb::makevectors, self->finalangle);
	// if(self.volume) return v_forward;
	if (self->volume != 0.0f)
	{
		return G->v_forward;
	}
	// else return -v_forward;
	return glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward;
}

// ad/ad_mon_turretbal.qc:667
void ad_turretb_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_pain, 3);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// self.dest1 = ad_turretb_spawnvec();
	QSETV(OFS_RETURN, qc::ad_turretb_spawnvec());
	self.set (&qfields::dest1, QV(OFS_RETURN));
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = self->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(self->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = self->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(self->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_SpawnVelocitySmoke(self.origin, self.dest1+(ad_crandom()*v_up), 200, 200);
	v0 = self->dest1;
	F(OFS_RETURN) = qc::ad_crandom();
	qc::ad_SpawnVelocitySmoke(self->origin, v0 + (F(OFS_RETURN) * G->v_up), 200.0f, 200.0f);
	// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_YELLOW);
	t0 = QI(qbi::random() * 10.0f);
	qc::ad_particle_dust(self->origin, 10.0f + QF(t0), 16.0f, G->TRUE_);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	}
	// };
}

// ad/ad_mon_turretbal.qc:688
void ad_turretb_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_turretb_die, 1);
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
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QI(E(G->self)->ad_death_sound.bits ()));
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self.ofs ());
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	game::self ().set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
}

// ad/ad_mon_turretbal.qc:721
void ad_monster_turretbal ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_turretbal, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_turretbal.mdl";  // Turret
	self.set (&qfields::mdl, game::Str (QSTR(69806, "progs/mon_turretbal.mdl")));
	// self.ad_gib1mdl = "progs/gib_turretbal1.mdl"; // base of gun barrel
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69807, "progs/gib_turretbal1.mdl")));
	// self.ad_gib2mdl = "progs/gib_turretbal2.mdl"; // end of metal barrel
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69808, "progs/gib_turretbal2.mdl")));
	// self.ad_gib3mdl = "progs/gib_turretbal3.mdl"; // barrel section
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(69809, "progs/gib_turretbal3.mdl")));
	// self.ad_gib4mdl = "progs/gib_turretbal4.mdl"; // main body section
	self.set (&qfields::ad_gib4mdl, game::Str (QSTR(69810, "progs/gib_turretbal4.mdl")));
	// self.ad_gib5mdl = "progs/gib_metal1.mdl";  // generic metal chunk
	self.set (&qfields::ad_gib5mdl, game::Str (QSTR(69037, "progs/gib_metal1.mdl")));
	// precache_model (self.mdl);   // Turret
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_gib1mdl);  // frame of gun barrel
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);  // end of metal barrel
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);  // barrel section
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// precache_model (self.ad_gib4mdl);  // main body section
	QBUILTIN(qb::precache_model, self->ad_gib4mdl.bits ());
	// precache_model (self.ad_gib5mdl);  // generic metal chunk
	QBUILTIN(qb::precache_model, self->ad_gib5mdl.bits ());
	// self.ad_idle_sound = "turretb/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69811, "turretb/idle1.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// self.ad_idle_sound2 = "turretb/idle2.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69812, "turretb/idle2.wav")));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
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
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69813, "turretb/pain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// self.ad_death_sound = "turretb/explode_major.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(69814, "turretb/explode_major.wav")));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// self.ad_sight_sound = "turretb/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69815, "turretb/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SQUARE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->VR_ATT_DAGGER_);
	}
	// if (self.health < 1) self.health = 180;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 180.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Special explosion death
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 1;    // Always flinch
	self.set (&qfields::ad_pain_flinch, 1.0f);
	// self.ad_pain_timeout = 1;    // Low pain threshold
	self.set (&qfields::ad_pain_timeout, 1.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_deathstring = " was blasted to hell by a Turret\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69816, " was blasted to hell by a Turret\n")));
	// self.ad_attack_offset = '66 0 0';  // Middle of three barrels
	self.set (&qfields::ad_attack_offset, glm::vec3(66.0f, 0.0f, 0.0f));
	// self.ad_sight_nofront = ad_TRUE;   // Has no front facing
	self.set (&qfields::ad_sight_nofront, G->TRUE_);
	// self.ad_weaponstate = ad_FALSE;   // Open/close barrel state
	self.set (&qfields::ad_weaponstate, 0.0f);
	// self.ad_movespeed = -1;    // Never move model
	self.set (&qfields::ad_movespeed, -1.0f);
	// if (self.ad_attack_count < 0) self.ad_attack_count = 0;
	if (self->ad_attack_count < 0.0f)
	{
		self.set (&qfields::ad_attack_count, 0.0f);
		// else self.ad_attack_count = 1;   // Fire rate Increment
	}
	else
	{
		self.set (&qfields::ad_attack_count, 1.0f);
		// self.ad_attack_rage = 5;    // Fire rate Maximum
	}
	self.set (&qfields::ad_attack_rage, 5.0f);
	// if (self.spawnflags & ad_MON_TURRETB_TRIPLE) self.ad_attack_frame = 10;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_attack_frame, 10.0f);
		// else self.ad_attack_frame = 24;
	}
	else
	{
		self.set (&qfields::ad_attack_frame, 24.0f);
		// if (self.state < ad_TURRETB_CLOSED) self.state = ad_TURRETB_CLOSED;
	}
	if (self->state < G->cVR_OffHand)
	{
		self.set (&qfields::state, 0.0f);
	}
	// if (self.state > ad_TURRETB_COMBAT) self.state = ad_TURRETB_COMBAT;
	if (self->state > G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::state, G->AID_LAVA_NAILS_);
	}
	// if (self.state == ad_TURRETB_CLOSED) self.frame = $move1;
	if (self->state == G->cVR_OffHand)
	{
		self.set (&qfields::frame, 1.0f);
	}
	// if (self.waitmin <= 0) self.waitmin = 2; // Give up timer
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 2.0f);
	}
	// if (self.ad_waitmin2 <= 0) self.ad_waitmin2 = 2; // Stay hidden timer
	if (self->ad_waitmin2 <= 0.0f)
	{
		self.set (&qfields::ad_waitmin2, 2.0f);
	}
	// if (self.ad_waitmin3 <= 0) self.ad_waitmin3 = 2; // Delay start turrets
	if (self->ad_waitmin3 <= 0.0f)
	{
		self.set (&qfields::ad_waitmin3, 2.0f);
	}
	// if (self.distance <= 0) self.distance = 600;// Attack distance
	if (self->distance <= 0.0f)
	{
		self.set (&qfields::distance, 600.0f);
	}
	// if (!(self.spawnflags & ad_MON_SPAWN_DELAY)) self.ad_attack_timer = -1;
	if (!QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		self.set (&qfields::ad_attack_timer, -1.0f);
		// else self.ad_attack_timer = 0;
	}
	else
	{
		self.set (&qfields::ad_attack_timer, 0.0f);
		// if (self.angles == '0 -1 0') self.angles = '90 0 0';  // UP
	}
	if (qveq(self->angles, glm::vec3(0.0f, -1.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3(90.0f, 0.0f, 0.0f));
		// else if (self.angles == '0 -2 0') self.angles = '270 0 0'; // Down
	}
	else if (qveq(self->angles, glm::vec3(0.0f, -2.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3(270.0f, 0.0f, 0.0f));
		// else self.angles_x = 0;  // Yaw movement only (wall setup)
	}
	else
	{
		QSETF(G->self, fld::angles, 596508, 0.0f);
		// if (self.angles_x > 0) self.volume = ad_FALSE;
	}
	if (self->angles.x > 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
		// else self.volume = ad_TRUE;
	}
	else
	{
		self.set (&qfields::volume, G->TRUE_);
		// self.angles = ad_vectormod(self.angles);
	}
	QSETV(OFS_RETURN, qc::ad_vectormod(self->angles));
	self.set (&qfields::angles, QV(OFS_RETURN));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.movedir = v_forward;
	self.set (&qfields::movedir, G->v_forward);
	// self.finalangle = self.angles;
	self.set (&qfields::finalangle, self->angles);
	// if (self.volume) self.view_ofs = v_forward*8;
	if (self->volume != 0.0f)
	{
		self.set (&qfields::view_ofs, G->v_forward * 8.0f);
		// else self.view_ofs = (-v_forward)*8;
	}
	else
	{
		self.set (&qfields::view_ofs, (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward) * 8.0f);
		// if (self.t_length <= 15) self.t_length = 75;
	}
	if (self->t_length <= 15.0f)
	{
		self.set (&qfields::t_length, 75.0f);
	}
	// if (self.t_length > 90) self.t_length = 90;
	if (self->t_length > 90.0f)
	{
		self.set (&qfields::t_length, 90.0f);
	}
	// if (self.t_width <= 15) self.t_width = 75;
	if (self->t_width <= 15.0f)
	{
		self.set (&qfields::t_width, 75.0f);
	}
	// if (self.t_width > 90) self.t_width = 90;
	if (self->t_width > 90.0f)
	{
		self.set (&qfields::t_width, 90.0f);
	}
	// if (self.ad_wakeup_angle <= 0) {
	if (self->ad_wakeup_angle <= 0.0f)
	{
		// if (!self.volume) self.ad_wakeup_angle = ad_TURRETB_WAKEUPDOWN;
		if (!QI(self->volume))
		{
			self.set (&qfields::ad_wakeup_angle, G->AID_LAVA_NAILS_);
			// else self.ad_wakeup_angle = ad_TURRETB_WAKEWALL;
		}
		else
		{
			self.set (&qfields::ad_wakeup_angle, G->MOVETYPE_BOUNCE_);
			// if (self.ad_wakeup_angle > (self.t_length - self.ad_wakeup_angle))
		}
	}
	if (self->ad_wakeup_angle > (self->t_length - self->ad_wakeup_angle))
	{
		// self.ad_wakeup_angle = self.t_length - self.ad_wakeup_angle;
		t0 = self->t_length - self->ad_wakeup_angle;
		self.set (&qfields::ad_wakeup_angle, t0);
	}
	// self.ad_anglockx_x = 0 - self.t_length;
	QSETF(G->self, fld::ad_anglockx_x, 596583, 0.0f - self->t_length);
	// self.ad_anglockx_y = 0 + self.t_length;
	QSETF(G->self, fld::ad_anglockx_y, 596586, self->t_length);
	// self.ad_anglockx_z = self.angles_x;
	QSETF(G->self, fld::ad_anglockx_z, 596589, self->angles.x);
	// self.ad_anglockx = ad_vectormod(self.ad_anglockx);
	QSETV(OFS_RETURN, qc::ad_vectormod(self->ad_anglockx));
	QSETV3(G->self, fld::ad_anglockx_x, 596593, QV(OFS_RETURN));
	// self.ad_anglocky_x = 0 - self.t_width;
	QSETF(G->self, fld::ad_anglocky_x, 596597, 0.0f - self->t_width);
	// self.ad_anglocky_y = 0 + self.t_width;
	QSETF(G->self, fld::ad_anglocky_y, 596600, self->t_width);
	// self.ad_anglocky_z = self.angles_y;
	QSETF(G->self, fld::ad_anglocky_z, 596603, self->angles.y);
	// self.ad_anglocky = ad_vectormod(self.ad_anglocky);
	QSETV(OFS_RETURN, qc::ad_vectormod(self->ad_anglocky));
	QSETV3(G->self, fld::ad_anglocky_x, 596607, QV(OFS_RETURN));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	// self.ad_resist_rockets = -1; // Double damage from grenades/rockets
	self.set (&qfields::ad_resist_rockets, -1.0f);
	// self.ad_th_checkattack = ad_TurretbCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_TurretbCheckAttack);
	// self.ad_th_stand = ad_turretb_stand;
	self.set (&qfields::ad_th_stand, G->ad_turretb_stand);
	// self.ad_th_walk = ad_turretb_stand;
	self.set (&qfields::ad_th_walk, G->ad_turretb_stand);
	// self.ad_th_run = ad_turretb_run;
	self.set (&qfields::ad_th_run, G->ad_turretb_run);
	// self.ad_th_missile = ad_turretb_fire;
	self.set (&qfields::ad_th_missile, G->ad_turretb_fire);
	// self.ad_th_pain = ad_turretb_pain;
	self.set (&qfields::ad_th_pain, G->ad_turretb_pain);
	// self.ad_th_die = ad_turretb_die;
	self.set (&qfields::ad_th_die, G->ad_turretb_die);
	// self.ad_classtype = ad_CT_MONTURRETB;
	self.set (&qfields::ad_classtype, G->GH_BRAKE_);
	// self.ad_classgroup = ad_CG_ROBOT;
	self.set (&qfields::ad_classgroup, G->ad_CG_ROBOT);
	// self.ad_classmove = ad_MON_MOVESTATIC;
	self.set (&qfields::ad_classmove, G->FL_CLIENT_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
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
