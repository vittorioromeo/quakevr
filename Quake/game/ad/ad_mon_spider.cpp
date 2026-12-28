// ad_mon_spider.cpp -- the game code of QuakeC's ad/ad_mon_spider.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_spider.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_spider.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_movespeed = 3089;
constexpr int origin_z = 12;
constexpr int view_ofs_z = 64;
constexpr int ad_pain_finished = 3035;
constexpr int angles_y = 20;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_spider_idle1 = 17207;
constexpr int ad_spider_idle2 = 17208;
constexpr int ad_spider_idle3 = 17209;
constexpr int ad_spider_idle4 = 17210;
constexpr int ad_spider_idle5 = 17211;
constexpr int ad_spider_idle6 = 17212;
constexpr int ad_spider_idle7 = 17213;
constexpr int ad_spider_idle8 = 17214;
constexpr int ad_spider_idle9 = 17215;
constexpr int ad_spider_idle10 = 17216;
constexpr int ad_spider_idle11 = 17217;
constexpr int ad_spider_idle12 = 17218;
constexpr int ad_spider_idle13 = 17219;
constexpr int ad_spider_walk1 = 17220;
constexpr int ad_spider_walk2 = 17221;
constexpr int ad_spider_walk3 = 17222;
constexpr int ad_spider_walk4 = 17223;
constexpr int ad_spider_walk5 = 17224;
constexpr int ad_spider_walk6 = 17225;
constexpr int ad_spider_walk7 = 17226;
constexpr int ad_spider_walk8 = 17227;
constexpr int ad_spider_runpause = 17228;
constexpr int ad_spider_runp1 = 17229;
constexpr int ad_spider_runp2 = 17230;
constexpr int ad_spider_runp3 = 17231;
constexpr int ad_spider_runp4 = 17232;
constexpr int ad_spider_runp5 = 17233;
constexpr int ad_spider_runp6 = 17234;
constexpr int ad_spider_runp7 = 17235;
constexpr int ad_spider_runp8 = 17236;
constexpr int ad_spider_runp9 = 17237;
constexpr int ad_spider_runp10 = 17238;
constexpr int ad_spider_runp11 = 17239;
constexpr int ad_spider_runp12 = 17240;
constexpr int ad_spider_runp13 = 17241;
constexpr int ad_spider_checkpause = 17242;
constexpr int ad_spider_run1 = 17243;
constexpr int ad_spider_run2 = 17244;
constexpr int ad_spider_run3 = 17245;
constexpr int ad_spider_run4 = 17246;
constexpr int ad_spider_run5 = 17247;
constexpr int ad_spider_run6 = 17248;
constexpr int ad_spider_run7 = 17249;
constexpr int ad_spider_run8 = 17250;
constexpr int ad_spider_slide1 = 17251;
constexpr int ad_spider_slide2 = 17252;
constexpr int ad_spider_slide3 = 17253;
constexpr int ad_spider_slide4 = 17254;
constexpr int ad_spider_slide5 = 17255;
constexpr int ad_spider_slide6 = 17256;
constexpr int ad_spider_slide7 = 17257;
constexpr int ad_spider_slide8 = 17258;
constexpr int ad_spider_spitacid = 17259;
constexpr int ad_spider_spit1 = 17260;
constexpr int ad_spider_spit2 = 17261;
constexpr int ad_spider_spit3 = 17262;
constexpr int ad_spider_spit4 = 17263;
constexpr int ad_spider_spit5 = 17264;
constexpr int ad_spider_spit6 = 17265;
constexpr int ad_spider_spit7 = 17266;
constexpr int ad_spider_spit8 = 17267;
constexpr int ad_spider_spit9 = 17268;
constexpr int ad_spider_spit10 = 17269;
constexpr int ad_spider_spit11 = 17270;
constexpr int ad_spider_spit12 = 17271;
constexpr int ad_spider_melee = 17272;
constexpr int ad_spider_bite1 = 17273;
constexpr int ad_spider_bite2 = 17274;
constexpr int ad_spider_bite3 = 17275;
constexpr int ad_spider_bite4 = 17276;
constexpr int ad_spider_bite5 = 17277;
constexpr int ad_spider_bite6 = 17278;
constexpr int ad_spider_bite7 = 17279;
constexpr int ad_spider_bite8 = 17280;
constexpr int ad_spider_bite9 = 17281;
constexpr int ad_spider_bite10 = 17282;
constexpr int ad_spider_bite11 = 17283;
constexpr int ad_spider_bite12 = 17284;
constexpr int ad_Spider_JumpTouch = 17285;
constexpr int ad_spider_leap1 = 17286;
constexpr int ad_spider_leap2 = 17287;
constexpr int ad_spider_leap3 = 17288;
constexpr int ad_spider_leap4 = 17289;
constexpr int ad_spider_leap5 = 17290;
constexpr int ad_spider_leap6 = 17291;
constexpr int ad_spider_leap7 = 17292;
constexpr int ad_spider_leap8 = 17293;
constexpr int ad_spider_leap9 = 17294;
constexpr int ad_spider_leap10 = 17295;
constexpr int ad_spider_idleup1 = 17296;
constexpr int ad_spider_idleup2 = 17297;
constexpr int ad_spider_idleup3 = 17298;
constexpr int ad_spider_idleup4 = 17299;
constexpr int ad_spider_idleup5 = 17300;
constexpr int ad_spider_idleup6 = 17301;
constexpr int ad_spider_idleup7 = 17302;
constexpr int ad_spider_idleup8 = 17303;
constexpr int ad_spider_idleup9 = 17304;
constexpr int ad_spider_idleup10 = 17305;
constexpr int ad_spider_idleup11 = 17306;
constexpr int ad_spider_idleup12 = 17307;
constexpr int ad_spider_idleup13 = 17308;
constexpr int ad_spider_droptouch = 17309;
constexpr int ad_spider_drop1 = 17310;
constexpr int ad_spider_drop2 = 17311;
constexpr int ad_spider_drop3 = 17312;
constexpr int ad_spider_drop4 = 17313;
constexpr int ad_spider_drop5 = 17314;
constexpr int ad_spider_drop6 = 17315;
constexpr int ad_spider_wakeup = 17316;
constexpr int ad_spider_growangle = 17317;
constexpr int ad_spider_grow1 = 17318;
constexpr int ad_spider_grow2 = 17319;
constexpr int ad_spider_grow3 = 17320;
constexpr int ad_spider_grow4 = 17321;
constexpr int ad_spider_grow5 = 17322;
constexpr int ad_spider_grow6 = 17323;
constexpr int ad_spider_grow7 = 17324;
constexpr int ad_spider_grow8 = 17325;
constexpr int ad_spider_grow9 = 17326;
constexpr int ad_spider_grow10 = 17327;
constexpr int ad_spider_grow = 17328;
constexpr int ad_spider_paind1 = 17329;
constexpr int ad_spider_paind2 = 17330;
constexpr int ad_spider_paind3 = 17331;
constexpr int ad_spider_paind4 = 17332;
constexpr int ad_spider_paind5 = 17333;
constexpr int ad_spider_painu1 = 17334;
constexpr int ad_spider_painu2 = 17335;
constexpr int ad_spider_painu3 = 17336;
constexpr int ad_spider_painu4 = 17337;
constexpr int ad_spider_pain = 17338;
constexpr int ad_spider_die1 = 17339;
constexpr int ad_spider_die2 = 17340;
constexpr int ad_spider_die3 = 17341;
constexpr int ad_spider_die4 = 17342;
constexpr int ad_spider_die5 = 17343;
constexpr int ad_spider_die6 = 17344;
constexpr int ad_spider_die7 = 17345;
constexpr int ad_spider_die8 = 17346;
constexpr int ad_spider_die9 = 17347;
constexpr int ad_spider_die10 = 17348;
constexpr int ad_spider_die = 17349;
constexpr int ad_monster_spider = 17350;
constexpr int ad_monster_wraithminion = 17351;
constexpr int ad_setup_spider = 17352;
constexpr int ad_minion_spider = 17353;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_spider {57080}; // "monster_spider"
constexpr game::StrImm progs_gib_spidbodyb_mdl {69552}; // "progs/gib_spidbodyb.mdl"
constexpr game::StrImm progs_gib_spidbodyg_mdl {69548}; // "progs/gib_spidbodyg.mdl"
constexpr game::StrImm progs_gib_spidlegb_mdl {69551}; // "progs/gib_spidlegb.mdl"
constexpr game::StrImm progs_gib_spidlegg_mdl {69547}; // "progs/gib_spidlegg.mdl"
constexpr game::StrImm progs_h_spiderb_mdl {69550}; // "progs/h_spiderb.mdl"
constexpr game::StrImm progs_h_spiderg_mdl {69546}; // "progs/h_spiderg.mdl"
constexpr game::StrImm progs_mon_spiderb_mdl {69549}; // "progs/mon_spiderb.mdl"
constexpr game::StrImm progs_mon_spiderg_mdl {69545}; // "progs/mon_spiderg.mdl"
constexpr game::StrImm spider_attackmunch_wav {69542}; // "spider/attackmunch.wav"
constexpr game::StrImm spider_attacktear_wav {69543}; // "spider/attacktear.wav"
constexpr game::StrImm spider_death1_wav {69544}; // "spider/death1.wav"
constexpr game::StrImm spider_hiss1_wav {69557}; // "spider/hiss1.wav"
constexpr game::StrImm spider_hiss2_wav {69554}; // "spider/hiss2.wav"
constexpr game::StrImm spider_hiss3_wav {69555}; // "spider/hiss3.wav"
constexpr game::StrImm spider_idle1_wav {69553}; // "spider/idle1.wav"
constexpr game::StrImm spider_jumpland_wav {69556}; // "spider/jumpland.wav"
constexpr game::StrImm spider_miss_wav {67638}; // "spider/miss.wav"
constexpr game::StrImm spider_pain1_wav {69417}; // "spider/pain1.wav"
constexpr game::StrImm spider_pain2_wav {69418}; // "spider/pain2.wav"
constexpr game::StrImm was_bitten_by_a_spider_nl {69561}; // " was bitten by a Spider\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_spider.qc:72
void ad_spider_runpause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_runpause);
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.jump_flag < time) self.ad_th_run();
	if (E (G->self)->jump_flag < G->time)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->cVR_OffHand);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) self.ad_th_run();
	if (E (G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_spider.qc:100
void ad_spider_checkpause (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_checkpause);
	int t0, t1;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.ad_movespeed = self.ad_movespeed + 1;
	t1 = QCPP_ADDRESS (G->self, fld::ad_movespeed, 583660);
	QCPP_STOREP (t1, QI (E (G->self)->ad_movespeed + 1.0f));
	// ad_ai_run(ad_dist + self.ad_movespeed);
	qc::ad_ai_run (ad_dist + E (G->self)->ad_movespeed);
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) return;
	if (E (G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		return;
	}
	// if (self.ad_movespeed > 7 && random() < 0.2) {
	t0 = QI (E (G->self)->ad_movespeed > 7.0f);
	if (t0)
	{
		t1 = QI (qbi::random () < 0.200000003f);
	}
	if (QF (t0) && QF (t1))
	{
		// self.jump_flag = time + random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::jump_flag, G->time + F (OFS_RETURN));
		// self.think = ad_spider_runp1;
		game::self ().set (&qfields::think, G->ad_spider_runp1);
	}
	// };
}

// ad/ad_mon_spider.qc:120
static void ad_spider_run1_act (Ent)
{
	// void() ad_spider_run1 =[ $walk1, ad_spider_run2 ] {self.ad_movespeed = 0; ad_monster_idle_sound();ad_spider_checkpause(8);};
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_spider_checkpause (8.0f);
}

// ad/ad_mon_spider.qc:143
void ad_spider_spitacid (Ent self, float ad_sideang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_spitacid);
	glm::vec3 ad_org, ad_ang, ad_dir, ad_avel, v0;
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
	// if (ad_sideang < 0) sound (self, ad_CHAN_WEAPON, self.ad_idle_sound2, 1, ad_ATTN_NORM);
	if (ad_sideang < 0.0f)
	{
		qc::sound (self, G->TRUE_, self->ad_idle_sound2, 1.0f, G->TRUE_);
	}
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_ang = vectoangles(self.enemy.origin - ad_org);
	ad_ang = bi::vectoangles (E (self->enemy)->origin - ad_org);
	// ad_ang_x = -self.ad_attack_elev; // Negative = upwards angle
	ad_ang.x = 0.0f - self->ad_attack_elev;
	// makevectors (ad_ang);
	bi::makevectors (ad_ang);
	// ad_dir = (v_forward + v_right * ad_sideang) * ad_SPEED_SPIDER;
	ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SPID);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SPID);
	// };
}

// ad/ad_mon_spider.qc:172
static void ad_spider_spit5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_spit5 =[ $atkup11,  ad_spider_spit6 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_SPIDER); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_spider.qc:174
static void ad_spider_spit6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_spit6 =[ $atkloop1,  ad_spider_spit7 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_SPIDER); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_spider.qc:176
static void ad_spider_spit7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_spit7 =[ $atkloop3,  ad_spider_spit8 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_SPIDER); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_));
}

// ad/ad_mon_spider.qc:178
static void ad_spider_spit8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_spit8 = [ $atkloop5,  ad_spider_spit9 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_spider_spit8, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_spider_spit8, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_spider_spitacid(-0.1);};
	qc::ad_spider_spitacid (self, -0.100000001f);
}

// ad/ad_mon_spider.qc:190
void ad_spider_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_melee);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_charge(10);         // Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(10);       // Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESPIDER,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (583887, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_WEAPON, "spider/attackmunch.wav", ad_TRUE, ad_TRUE);
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::sound (G->self, G->TRUE_, qstr::spider_attackmunch_wav, G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_WEAPON, "spider/attacktear.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::spider_attacktear_wav, G->TRUE_, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 3;
	}
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_spider.qc:229
static void ad_spider_bite10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_bite10 = [ $atkloop9, ad_spider_bite11 ] {
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESPIDER,ad_FALSE) && self.enemy.health > 0 && self.health > 0)
	t0 = qc::ad_ai_checkmelee (self, G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if ((t0 && t1) && self->health > 0.0f)
	{
		// self.think = ad_spider_bite6;};
		self.set (&qfields::think, G->ad_spider_bite6);
	}
}

// ad/ad_mon_spider.qc:240
void ad_Spider_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Spider_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health <= 0) return;
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classgroup != other.ad_classgroup && other.takedamage) {
	t0 = E (G->self)->ad_classgroup != E (G->other)->ad_classgroup;
	if (t0 && E (G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 5 + 5*random();
			t0 = 5.0f * qbi::random ();
			ad_ldmg = 5.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self.enemy, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (Ent (QI (E (G->self)->enemy.bits ())),
			                         Ent (QI (E (G->self)->enemy.bits ())),
			                         ad_ldmg * 3.0f);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_spider.qc:276
static void ad_spider_leap1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_leap1 =[ $jump1, ad_spider_leap2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound (self);
	// };
}

// ad/ad_mon_spider.qc:281
static void ad_spider_leap3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_leap3 =[ $jump5, ad_spider_leap4 ] {
	float t0;
	glm::vec3 v0;
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_Spider_JumpTouch;
	self.set (&qfields::touch, G->ad_Spider_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF (self, fld::origin_z, 584078, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_spider.qc:294
static void ad_spider_leap7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_leap7 =[ $jump10, ad_spider_leap8 ] {
	float t0, t1;
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_spider_leap3;
		self.set (&qfields::think, G->ad_spider_leap3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_spider.qc:327
void ad_spider_droptouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_droptouch);
	float t0;
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.flags = self.flags - ad_FL_ONGROUND;
			self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
			// self.origin_z = self.origin_z + 8;
			QSETF (self, fld::origin_z, 584182, self->origin.z + 8.0f);
			// setorigin(self, self.origin);  // raise up
			bi::setorigin (self, self->origin);
			// self.ad_attack_timer = time + 1;  // reset timer
			self.set (&qfields::ad_attack_timer, G->time + 1.0f);
			// makevectors (self.angles);
			bi::makevectors (self->angles);
			// self.velocity = v_forward * 100 + '0 0 200';
			self.set (&qfields::velocity, (G->v_forward * 100.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
		}
		// return;
		return;
	}
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.view_ofs_z = self.maxs_z*0.5;
	QSETF (self, fld::view_ofs_z, 584209, self->maxs.z * 0.5f);
	// self.touch = ad_SUB_Null;   // No more jump touching
	self.set (&qfields::touch, G->ad_SUB_Null);
	// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and warn other monsters
	qc::ad_FoundHuntTarget (self, G->TRUE_);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_monster_sightsound();
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_monster_sightsound (self);
	}
	// self.ad_th_stand = ad_spider_idle1;
	self.set (&qfields::ad_th_stand, G->ad_spider_idle1);
	// self.ad_th_walk = ad_spider_walk1;
	self.set (&qfields::ad_th_walk, G->ad_spider_walk1);
	// self.ad_th_run = ad_spider_run1;
	self.set (&qfields::ad_th_run, G->ad_spider_run1);
	// self.ad_th_slide = ad_spider_slide1;
	self.set (&qfields::ad_th_slide, G->ad_spider_slide1);
	// self.ad_th_melee = ad_spider_bite1;
	self.set (&qfields::ad_th_melee, G->ad_spider_bite1);
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) self.ad_th_missile = ad_spider_spit1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, G->ad_spider_spit1);
		// else self.ad_th_jump = ad_spider_leap1;
	}
	else
	{
		self.set (&qfields::ad_th_jump, G->ad_spider_leap1);
		// if (!self.enemy) self.think = self.ad_th_stand;
	}
	if (!self->enemy)
	{
		self.set (&qfields::think, self->ad_th_stand);
		// else self.think = self.ad_th_run;
	}
	else
	{
		self.set (&qfields::think, self->ad_th_run);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_spider.qc:379
static void ad_spider_drop6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_drop6 =[ $drop6, ad_spider_drop6 ] {
	// if (self.ad_attack_timer < time || self.velocity_z == 0) ad_spider_droptouch();
	if (self->ad_attack_timer < G->time || self->velocity.z == 0.0f)
	{
		qc::ad_spider_droptouch (self);
	}
	// };
}

// ad/ad_mon_spider.qc:385
void ad_spider_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_wakeup);
	float t0, t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_th_walk = self.ad_th_run = self.ad_th_slide = ad_SUB_Null;
	self.set (&qfields::ad_th_slide, G->ad_SUB_Null);
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPIDER_CEILING);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// self.flags = ad_FL_MONSTER;   // reset flags
	self.set (&qfields::flags, G->FL_MONSTER_);
	// if (ad_engine == ad_ENG_FITZ) self.origin_z = self.origin_z - 8;
	if (G->ad_engine == G->TRUE_)
	{
		QSETF (self, fld::origin_z, 584295, self->origin.z - 8.0f);
		// else self.origin_z = self.origin_z - 32; // Unstick from ceiling
	}
	else
	{
		QSETF (self, fld::origin_z, 584300, self->origin.z - 32.0f);
		// setorigin(self, self.origin);  // Move down slightly
	}
	bi::setorigin (self, self->origin);
	// self.movetype = ad_MOVETYPE_TOSS;  // Affected by gravity
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_attack_timer = time + 1;  // Stuck timer
	self.set (&qfields::ad_attack_timer, G->time + 1.0f);
	// self.ad_classmove = ad_MON_MOVEWALK;  // Back to walking/running
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.ad_pain_finished = time + 1.5; // No pain
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// ad_SUB_AttackFinished(2 + random()); // No attacking
	qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
	// makevectors (self.angles);   // Move towards face direction
	bi::makevectors (self->angles);
	// self.velocity = v_forward * 50;  // Slight nudge forward
	self.set (&qfields::velocity, G->v_forward * 50.0f);
	// self.touch = ad_spider_droptouch;  // Touch something?
	self.set (&qfields::touch, G->ad_spider_droptouch);
	// if (!self.jump_flag)
	if (!QI (self->jump_flag))
	{
		// self.jump_flag = time + 1 + random()*2; // Don't jump straight away
		t0 = G->time + 1.0f;
		t1 = qbi::random () * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::jump_flag, t0);
	}
	// ad_spider_drop1();      // Turn around, cat tricks!
	game::playFrame (G->ad_spider_drop1);
	// };
}

// ad/ad_mon_spider.qc:421
void ad_spider_growangle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_growangle);
	float t0;
	// void() ad_spider_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = self->angles.y + self->lefty;
	QSETF (self, fld::angles_y, 584340, t0);
}

// ad/ad_mon_spider.qc:431
static void ad_spider_grow10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_spider_grow10= [ $grow10, ad_spider_run1 ] {
	float t0;
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	if (bi::pointcontents (self->origin) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed (G->self, G->self);
		// };
		return;
	}
	// self.angles_y = self.angles_y + self.lefty;
	t0 = self->angles.y + self->lefty;
	QSETF (G->self, fld::angles_y, 584384, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget (self, G->TRUE_);
	// self.ad_th_stand = ad_spider_idle1;
	self.set (&qfields::ad_th_stand, G->ad_spider_idle1);
	// self.ad_th_walk = ad_spider_walk1;
	self.set (&qfields::ad_th_walk, G->ad_spider_walk1);
	// self.ad_th_run = ad_spider_run1;
	self.set (&qfields::ad_th_run, G->ad_spider_run1);
	// self.ad_th_slide = ad_spider_slide1;
	self.set (&qfields::ad_th_slide, G->ad_spider_slide1);
	// self.ad_th_melee = ad_spider_bite1;
	self.set (&qfields::ad_th_melee, G->ad_spider_bite1);
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) self.ad_th_missile = ad_spider_spit1;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_th_missile, G->ad_spider_spit1);
		// };
		return;
	}
	// self.ad_th_jump = ad_spider_leap1;
	self.set (&qfields::ad_th_jump, G->ad_spider_leap1);
	// self.ad_th_jumpexit = ad_spider_leap9;
	self.set (&qfields::ad_th_jumpexit, G->ad_spider_leap9);
	// };
}

// ad/ad_mon_spider.qc:461
void ad_spider_grow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_grow);
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		self.set (&qfields::lefty, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound (self);
	// ad_spider_grow1();
	game::playFrame (G->ad_spider_grow1);
	// };
}

// ad/ad_mon_spider.qc:486
void ad_spider_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_pain);
	float t0;
	int t1;
	// if (self.spawnflags & ad_MON_SPIDER_CEILING) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// ad_spider_wakeup();
		qc::ad_spider_wakeup (self);
		// return;
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// self.ad_pain_finished = time + 1;
		}
		t1 = QCPP_ADDRESS (self, fld::ad_pain_finished, 584477);
		QCPP_STOREP (t1, QI (G->time + 1.0f));
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = QI (self->ad_pain_check == 2.0f);
		}
		if (t0 || QF (t1))
		{
			// if (self.ad_pain_check == 2) {
			if (self->ad_pain_check == 2.0f)
			{
				// self.ad_pain_finished = time + 0.4;
				t1 = QCPP_ADDRESS (self, fld::ad_pain_finished, 584490);
				QCPP_STOREP (t1, QI (G->time + 0.400000006f));
				// self.ad_axhitme = 0;
				self.set (&qfields::ad_axhitme, 0.0f);
			}
			// if ( self.frame > $atkup8 && self.frame < $atkloop10 ) ad_spider_painu1();
			t0 = self->frame > 65.0f;
			if (QI (t0))
			{
				t1 = QI (self->frame < 79.0f);
			}
			if (t0 && QF (t1))
			{
				game::playFrame (G->ad_spider_painu1);
				// };
				return;
			}
			// else ad_spider_paind1();
			game::playFrame (G->ad_spider_paind1);
		}
		// };
	}
}

// ad/ad_mon_spider.qc:531
void ad_spider_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spider_die);
	// self.max_health = ad_MON_NOGIBVELOCITY;
	game::self ().set (&qfields::max_health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// if (self.spawnflags & ad_MON_SPIDER_CEILING)
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_gibondeath = ad_TRUE;
		game::self ().set (&qfields::ad_gibondeath, G->TRUE_);
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "spider/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::spider_death1_wav, 1.0f, G->TRUE_);
		// ad_spider_die1();
		game::playFrame (G->ad_spider_die1);
	}
	// };
}

// ad/ad_mon_spider.qc:554
void ad_monster_spider ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_spider);
	const Ent self = game::self ();
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = "progs/mon_spiderg.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_spiderg_mdl);
		// self.ad_headmdl = "progs/h_spiderg.mdl";  // Front Jaws
		self.set (&qfields::ad_headmdl, qstr::progs_h_spiderg_mdl);
		// self.ad_gib1mdl = "progs/gib_spidlegg.mdl"; // Single Leg
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_spidlegg_mdl);
		// self.ad_gib2mdl = "progs/gib_spidbodyg.mdl"; // Back Body
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_spidbodyg_mdl);
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// precache_model (self.ad_headmdl);
		bi::precache_model (self->ad_headmdl);
		// precache_model (self.ad_gib1mdl);
		bi::precache_model (self->ad_gib1mdl);
		// precache_model (self.ad_gib2mdl);
		bi::precache_model (self->ad_gib2mdl);
		// precache_model (ad_MODEL_PROJ_SPID);   // Spit Projectile
		bi::precache_model (Str (G->ad_MODEL_PROJ_SPID));
	}
	// if (!(self.spawnflags & ad_MON_SPIDER_LARGE) ||
	t0 = !(float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (!QI (t0))
	{
		// self.ad_classtype == ad_CT_CACHESPIDER) {
		t1 = self->ad_classtype == G->ad_CT_CACHESPIDER;
	}
	if (t0 || t1)
	{
		// self.mdl = "progs/mon_spiderb.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_spiderb_mdl);
		// self.ad_headmdl = "progs/h_spiderb.mdl";  // Front Jaws
		self.set (&qfields::ad_headmdl, qstr::progs_h_spiderb_mdl);
		// self.ad_gib1mdl = "progs/gib_spidlegb.mdl"; // Single Leg
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_spidlegb_mdl);
		// self.ad_gib2mdl = "progs/gib_spidbodyb.mdl"; // Back Body
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_spidbodyb_mdl);
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// precache_model (self.ad_headmdl);
		bi::precache_model (self->ad_headmdl);
		// precache_model (self.ad_gib1mdl);
		bi::precache_model (self->ad_gib1mdl);
		// precache_model (self.ad_gib2mdl);
		bi::precache_model (self->ad_gib2mdl);
	}
	// self.ad_gib1frame = 9;
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.ad_idle_sound = "spider/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::spider_idle1_wav);
	// self.ad_idle_sound2 = "spider/hiss2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::spider_hiss2_wav);
	// self.ad_idle_soundcom = "spider/idle1.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::spider_idle1_wav);
	// self.ad_idle_soundcom2 = "spider/hiss3.wav";
	self.set (&qfields::ad_idle_soundcom2, qstr::spider_hiss3_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound (self.ad_idle_soundcom2);
	bi::precache_sound (self->ad_idle_soundcom2);
	// precache_sound("spider/death1.wav");
	bi::precache_sound (qstr::spider_death1_wav);
	// self.ad_pain_sound = "spider/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::spider_pain1_wav);
	// self.ad_pain_sound2 = "spider/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::spider_pain2_wav);
	// precache_sound(self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound(self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound("spider/miss.wav");
	bi::precache_sound (qstr::spider_miss_wav);
	// precache_sound("spider/attackmunch.wav");
	bi::precache_sound (qstr::spider_attackmunch_wav);
	// precache_sound("spider/attacktear.wav");
	bi::precache_sound (qstr::spider_attacktear_wav);
	// precache_sound("spider/jumpland.wav");
	bi::precache_sound (qstr::spider_jumpland_wav);
	// self.ad_sight_sound = "spider/hiss1.wav";
	self.set (&qfields::ad_sight_sound, qstr::spider_hiss1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// if (self.ad_classtype != ad_CT_CACHESPIDER) ad_setup_spider();
	if (self->ad_classtype != G->ad_CT_CACHESPIDER)
	{
		qc::ad_setup_spider ();
	}
	// };
}

// ad/ad_mon_spider.qc:616
void ad_monster_wraithminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wraithminion);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHESPIDER;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHESPIDER);
	// self.spawnflags = ad_MON_SPIDER_LARGE; // Precache both spiders
	self.set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
	// ad_monster_spider();
	qc::ad_monster_spider ();
	// };
}

// ad/ad_mon_spider.qc:624
void ad_setup_spider ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_spider);
	const Ent self = game::self ();
	int t0;
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Always flinch
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	self.set (&qfields::ad_steptype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '24 0 20';  // Bite attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// self.ad_attack_offset = '14 0 8';  // Used by green spider, at jaws
	self.set (&qfields::ad_attack_offset, glm::vec3 (14.0f, 0.0f, 8.0f));
	// self.ad_movespeed = 1;     // Can never be a turret
	self.set (&qfields::ad_movespeed, 1.0f);
	// self.ad_deathstring = " was bitten by a Spider\n";
	self.set (&qfields::ad_deathstring, qstr::was_bitten_by_a_spider_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SpiderCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_SpiderCheckAttack);
	// self.ad_th_pain = ad_spider_pain;
	self.set (&qfields::ad_th_pain, G->ad_spider_pain);
	// self.ad_th_die = ad_spider_die;
	self.set (&qfields::ad_th_die, G->ad_spider_die);
	// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONSPIDER;
	if (!QI (self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONSPIDER);
	}
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.health < 1) self.health = 75;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 75.0f);
		}
		// self.ad_gibhealth = -25;
		self.set (&qfields::ad_gibhealth, -25.0f);
		// self.ad_poisonous = ad_TRUE;  // Always poisonous
		self.set (&qfields::ad_poisonous, G->TRUE_);
		// self.ad_th_missile = ad_spider_spit1;
		self.set (&qfields::ad_th_missile, G->ad_spider_spit1);
		// else {
		// if (self.health < 1) self.health = 30;
	}
	else
	{
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 30.0f);
		}
		// self.ad_gibhealth = -20;
		self.set (&qfields::ad_gibhealth, -20.0f);
		// self.ad_poisonous = ad_FALSE;  // Large only are poisonous
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_th_jump = ad_spider_leap1;
		self.set (&qfields::ad_th_jump, G->ad_spider_leap1);
		// self.ad_th_jumpexit = ad_spider_leap9;
		self.set (&qfields::ad_th_jumpexit, G->ad_spider_leap9);
		// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '400 0 200';
		t0 = QI (qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f);
		if (t0)
		{
			self.set (&qfields::ad_jumpdist, glm::vec3 (400.0f, 0.0f, 200.0f));
		}
		// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPSPIDERNEAR;
		if (self->ad_jumprange.x <= 0.0f)
		{
			QSETF (G->self, fld::ad_jumprange_x, 584738, G->VR_TD_FROM_);
		}
		// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPSPIDERFAR;
		if (self->ad_jumprange.y <= self->ad_jumprange.x)
		{
			QSETF (G->self, fld::ad_jumprange_y, 584744, G->MAX_CHARMER_DISTANCE_);
		}
		// if (self.ad_dangle) {
	}
	if (self->ad_dangle != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_MON_SPIDER_CEILING;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_MON_SPIDER_CEILING) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_spider_idleup1;
		self.set (&qfields::ad_th_walk, G->ad_spider_idleup1);
		self.set (&qfields::ad_th_stand, G->ad_spider_idleup1);
		// self.ad_th_run = self.ad_th_slide = ad_spider_wakeup;
		self.set (&qfields::ad_th_slide, G->ad_spider_wakeup);
		self.set (&qfields::ad_th_run, G->ad_spider_wakeup);
		// self.ad_th_melee = self.ad_th_missile = self.ad_th_jump = ad_spider_wakeup;
		self.set (&qfields::ad_th_jump, G->ad_spider_wakeup);
		self.set (&qfields::ad_th_missile, G->ad_spider_wakeup);
		self.set (&qfields::ad_th_melee, G->ad_spider_wakeup);
		// else if (self.ad_classtype == ad_CT_MINIONSPIDER) {
	}
	else if (self->ad_classtype == G->ad_CT_MINIONSPIDER)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_spider_grow;
		self.set (&qfields::ad_th_run, G->ad_spider_grow);
		self.set (&qfields::ad_th_walk, G->ad_spider_grow);
		self.set (&qfields::ad_th_stand, G->ad_spider_grow);
		// self.ad_th_melee = self.ad_th_slide = ad_SUB_Null;
		self.set (&qfields::ad_th_slide, G->ad_SUB_Null);
		self.set (&qfields::ad_th_melee, G->ad_SUB_Null);
		// self.ad_th_missile = self.ad_th_jump = ad_SUB_Null;
		self.set (&qfields::ad_th_jump, G->ad_SUB_Null);
		self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_spider_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_spider_idle1);
		// self.ad_th_walk = ad_spider_walk1;
		self.set (&qfields::ad_th_walk, G->ad_spider_walk1);
		// self.ad_th_run = ad_spider_run1;
		self.set (&qfields::ad_th_run, G->ad_spider_run1);
		// self.ad_th_melee = ad_spider_bite1;
		self.set (&qfields::ad_th_melee, G->ad_spider_bite1);
		// self.ad_th_slide = ad_spider_slide1;
		self.set (&qfields::ad_th_slide, G->ad_spider_slide1);
		// ad_monster_start();
	}
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_spider.qc:709
void ad_minion_spider (glm::vec3 ad_minion_org, Ent ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_spider);
	const Ent self = game::self ();
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent (self, ad_minion_org) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_update_minioncount(self.owner, 1);  // Update spawn counters
	qc::ad_update_minioncount (self->owner, 1.0f);
	// ad_minion = spawn();
	ad_minion = bi::spawn ().ofs ();
	// ad_minion.classname = "monster_spider"; // For function searching
	Ent (ad_minion).set (&qfields::classname, qstr::monster_spider);
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	bi::setorigin (Ent (ad_minion), ad_minion_org);
	// ad_minion.owner = self.owner;    // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, self->owner);
	// self.owner = ad_minion;     // Stop gibs interacting with minion
	self.set (&qfields::owner, Ent (ad_minion));
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONSPIDER;  // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONSPIDER);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, ad_minion_targ);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// if (random() < 0.2) ad_minion.spawnflags = ad_MON_SPIDER_LARGE;
	t0 = qbi::random () < 0.200000003f;
	if (QI (t0))
	{
		Ent (ad_minion).set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
		// else ad_minion.spawnflags = 0;
	}
	else
	{
		Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
		// if (ad_minion.spawnflags & ad_MON_SPIDER_LARGE) {
	}
	if ((float)((int)E (ad_minion)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// ad_minion.mdl = "progs/mon_spiderg.mdl";
		Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_spiderg_mdl);
		// ad_minion.ad_headmdl = "progs/h_spiderg.mdl";  // Front Jaws
		Ent (ad_minion).set (&qfields::ad_headmdl, qstr::progs_h_spiderg_mdl);
		// ad_minion.ad_gib1mdl = "progs/gib_spidlegg.mdl"; // Single Leg
		Ent (ad_minion).set (&qfields::ad_gib1mdl, qstr::progs_gib_spidlegg_mdl);
		// ad_minion.ad_gib2mdl = "progs/gib_spidbodyg.mdl"; // Back Body
		Ent (ad_minion).set (&qfields::ad_gib2mdl, qstr::progs_gib_spidbodyg_mdl);
		// else {
		// ad_minion.mdl = "progs/mon_spiderb.mdl";
	}
	else
	{
		Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_spiderb_mdl);
		// ad_minion.ad_headmdl = "progs/h_spiderb.mdl";  // Front Jaws
		Ent (ad_minion).set (&qfields::ad_headmdl, qstr::progs_h_spiderb_mdl);
		// ad_minion.ad_gib1mdl = "progs/gib_spidlegb.mdl"; // Single Leg
		Ent (ad_minion).set (&qfields::ad_gib1mdl, qstr::progs_gib_spidlegb_mdl);
		// ad_minion.ad_gib2mdl = "progs/gib_spidbodyb.mdl"; // Back Body
		Ent (ad_minion).set (&qfields::ad_gib2mdl, qstr::progs_gib_spidbodyb_mdl);
		// ad_minion.ad_gib1frame = 9;
	}
	Ent (ad_minion).set (&qfields::ad_gib1frame, 9.0f);
	// ad_minion.ad_idle_sound = "spider/idle1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, qstr::spider_idle1_wav);
	// ad_minion.ad_idle_sound2 = "spider/hiss2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound2, qstr::spider_hiss2_wav);
	// ad_minion.ad_idle_soundcom = "spider/idle1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_soundcom, qstr::spider_idle1_wav);
	// ad_minion.ad_idle_soundcom2 = "spider/hiss3.wav";
	Ent (ad_minion).set (&qfields::ad_idle_soundcom2, qstr::spider_hiss3_wav);
	// ad_minion.ad_sight_sound = "spider/hiss1.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, qstr::spider_hiss1_wav);
	// ad_minion.ad_pain_sound = "spider/pain1.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, qstr::spider_pain1_wav);
	// ad_minion.ad_pain_sound2 = "spider/pain2.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound2, qstr::spider_pain2_wav);
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_spider;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_spider);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_spider[] = {
	// ad/ad_mon_spider.qc:46
	{fnum::ad_spider_idle1, 0, fnum::ad_spider_idle2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $idle1
	{fnum::ad_spider_idle2, 1, fnum::ad_spider_idle3, [] (Ent) { qc::ad_ai_stand (); }}, // $idle2
	{fnum::ad_spider_idle3, 2, fnum::ad_spider_idle4, [] (Ent) { qc::ad_ai_stand (); }}, // $idle3
	{fnum::ad_spider_idle4, 3, fnum::ad_spider_idle5, [] (Ent) { qc::ad_ai_stand (); }}, // $idle4
	{fnum::ad_spider_idle5, 4, fnum::ad_spider_idle6, [] (Ent) { qc::ad_ai_stand (); }}, // $idle5
	{fnum::ad_spider_idle6, 5, fnum::ad_spider_idle7, [] (Ent) { qc::ad_ai_stand (); }}, // $idle6
	{fnum::ad_spider_idle7, 6, fnum::ad_spider_idle8, [] (Ent) { qc::ad_ai_stand (); }}, // $idle7
	{fnum::ad_spider_idle8, 7, fnum::ad_spider_idle9, [] (Ent) { qc::ad_ai_stand (); }}, // $idle8
	{fnum::ad_spider_idle9, 8, fnum::ad_spider_idle10, [] (Ent) { qc::ad_ai_stand (); }}, // $idle9
	{fnum::ad_spider_idle10, 9, fnum::ad_spider_idle11, [] (Ent) { qc::ad_ai_stand (); }}, // $idle10
	{fnum::ad_spider_idle11, 10, fnum::ad_spider_idle12, [] (Ent) { qc::ad_ai_stand (); }}, // $idle11
	{fnum::ad_spider_idle12, 11, fnum::ad_spider_idle13, [] (Ent) { qc::ad_ai_stand (); }}, // $idle12
	{fnum::ad_spider_idle13, 12, fnum::ad_spider_idle1, [] (Ent) { qc::ad_ai_stand (); }}, // $idle13

	// ad/ad_mon_spider.qc:61
	{fnum::ad_spider_walk1, 42, fnum::ad_spider_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (4.0f); }}, // $walk1
	{fnum::ad_spider_walk2, 44, fnum::ad_spider_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk3
	{fnum::ad_spider_walk3, 46, fnum::ad_spider_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_spider_walk4, 48, fnum::ad_spider_walk5, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk7
	{fnum::ad_spider_walk5, 50, fnum::ad_spider_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk9
	{fnum::ad_spider_walk6, 52, fnum::ad_spider_walk7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_spider_walk7, 54, fnum::ad_spider_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk13
	{fnum::ad_spider_walk8, 56, fnum::ad_spider_walk1, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk15

	// ad/ad_mon_spider.qc:84
	{fnum::ad_spider_runp1, 0, fnum::ad_spider_runp2, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle1
	{fnum::ad_spider_runp2, 1, fnum::ad_spider_runp3, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle2
	{fnum::ad_spider_runp3, 2, fnum::ad_spider_runp4, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle3
	{fnum::ad_spider_runp4, 3, fnum::ad_spider_runp5, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle4
	{fnum::ad_spider_runp5, 4, fnum::ad_spider_runp6, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle5
	{fnum::ad_spider_runp6, 5, fnum::ad_spider_runp7, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle6
	{fnum::ad_spider_runp7, 6, fnum::ad_spider_runp8, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle7
	{fnum::ad_spider_runp8, 7, fnum::ad_spider_runp9, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle8
	{fnum::ad_spider_runp9, 8, fnum::ad_spider_runp10, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle9
	{fnum::ad_spider_runp10, 9, fnum::ad_spider_runp11, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle10
	{fnum::ad_spider_runp11, 10, fnum::ad_spider_runp12, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle11
	{fnum::ad_spider_runp12, 11, fnum::ad_spider_runp13, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle12
	{fnum::ad_spider_runp13, 12, fnum::ad_spider_runp1, [] (Ent) { qc::ad_spider_runpause (); }}, // $idle13

	// ad/ad_mon_spider.qc:120
	{fnum::ad_spider_run1, 42, fnum::ad_spider_run2, ad_spider_run1_act}, // $walk1
	{fnum::ad_spider_run2, 44, fnum::ad_spider_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_spider_checkpause (6.0f); }}, // $walk3
	{fnum::ad_spider_run3, 46, fnum::ad_spider_run4, [] (Ent) { qc::ad_spider_checkpause (8.0f); }}, // $walk5
	{fnum::ad_spider_run4, 48, fnum::ad_spider_run5, [] (Ent) { qc::ad_spider_checkpause (10.0f); }}, // $walk7
	{fnum::ad_spider_run5, 50, fnum::ad_spider_run6, [] (Ent) { qc::ad_spider_checkpause (8.0f); }}, // $walk9
	{fnum::ad_spider_run6, 52, fnum::ad_spider_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_spider_checkpause (6.0f); }}, // $walk11
	{fnum::ad_spider_run7, 54, fnum::ad_spider_run8, [] (Ent) { qc::ad_spider_checkpause (8.0f); }}, // $walk13
	{fnum::ad_spider_run8, 56, fnum::ad_spider_run1, [] (Ent) { qc::ad_spider_checkpause (10.0f); }}, // $walk15

	// ad/ad_mon_spider.qc:130
	{fnum::ad_spider_slide1, 42, fnum::ad_spider_slide2, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); qc::ad_monster_idle_sound (self); }}, // $walk1
	{fnum::ad_spider_slide2, 44, fnum::ad_spider_slide3, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk3
	{fnum::ad_spider_slide3, 46, fnum::ad_spider_slide4, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk5
	{fnum::ad_spider_slide4, 48, fnum::ad_spider_slide5, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk7
	{fnum::ad_spider_slide5, 50, fnum::ad_spider_slide6, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk9
	{fnum::ad_spider_slide6, 52, fnum::ad_spider_slide7, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk11
	{fnum::ad_spider_slide7, 54, fnum::ad_spider_slide8, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk13
	{fnum::ad_spider_slide8, 56, fnum::ad_spider_run1, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $walk15

	// ad/ad_mon_spider.qc:168
	{fnum::ad_spider_spit1, 58, fnum::ad_spider_spit2, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup1
	{fnum::ad_spider_spit2, 62, fnum::ad_spider_spit3, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup5
	{fnum::ad_spider_spit3, 64, fnum::ad_spider_spit4, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup7
	{fnum::ad_spider_spit4, 66, fnum::ad_spider_spit5, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup9
	{fnum::ad_spider_spit5, 68, fnum::ad_spider_spit6, ad_spider_spit5_act}, // $atkup11
	{fnum::ad_spider_spit6, 70, fnum::ad_spider_spit7, ad_spider_spit6_act}, // $atkloop1
	{fnum::ad_spider_spit7, 72, fnum::ad_spider_spit8, ad_spider_spit7_act}, // $atkloop3
	{fnum::ad_spider_spit8, 74, fnum::ad_spider_spit9, ad_spider_spit8_act}, // $atkloop5
	{fnum::ad_spider_spit9, 76, fnum::ad_spider_spit10, [] (Ent self) { qc::ad_spider_spitacid (self, 0.0f); }}, // $atkloop7
	{fnum::ad_spider_spit10, 78, fnum::ad_spider_spit11, [] (Ent self) { qc::ad_spider_spitacid (self, 0.100000001f); }}, // $atkloop9
	{fnum::ad_spider_spit11, 64, fnum::ad_spider_spit12}, // $atkup7
	{fnum::ad_spider_spit12, 62, fnum::ad_spider_run1}, // $atkup5

	// ad/ad_mon_spider.qc:219
	{fnum::ad_spider_bite1, 58, fnum::ad_spider_bite2, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup1
	{fnum::ad_spider_bite2, 62, fnum::ad_spider_bite3, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup5
	{fnum::ad_spider_bite3, 64, fnum::ad_spider_bite4, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup7
	{fnum::ad_spider_bite4, 66, fnum::ad_spider_bite5, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup9
	{fnum::ad_spider_bite5, 68, fnum::ad_spider_bite6, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup11
	{fnum::ad_spider_bite6, 70, fnum::ad_spider_bite7, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkloop1
	{fnum::ad_spider_bite7, 72, fnum::ad_spider_bite8, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkloop3
	{fnum::ad_spider_bite8, 74, fnum::ad_spider_bite9, [] (Ent) { qc::ad_spider_melee (); }}, // $atkloop5
	{fnum::ad_spider_bite9, 76, fnum::ad_spider_bite10}, // $atkloop7
	{fnum::ad_spider_bite10, 78, fnum::ad_spider_bite11, ad_spider_bite10_act}, // $atkloop9
	{fnum::ad_spider_bite11, 64, fnum::ad_spider_bite12}, // $atkup7
	{fnum::ad_spider_bite12, 62, fnum::ad_spider_run1}, // $atkup5

	// ad/ad_mon_spider.qc:276
	{fnum::ad_spider_leap1, 80, fnum::ad_spider_leap2, ad_spider_leap1_act}, // $jump1
	{fnum::ad_spider_leap2, 82, fnum::ad_spider_leap3, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump3
	{fnum::ad_spider_leap3, 84, fnum::ad_spider_leap4, ad_spider_leap3_act}, // $jump5
	{fnum::ad_spider_leap4, 86, fnum::ad_spider_leap5}, // $jump7
	{fnum::ad_spider_leap5, 87, fnum::ad_spider_leap6}, // $jump8
	{fnum::ad_spider_leap6, 88, fnum::ad_spider_leap7}, // $jump9
	{fnum::ad_spider_leap7, 89, fnum::ad_spider_leap8, ad_spider_leap7_act}, // $jump10
	{fnum::ad_spider_leap8, 90, fnum::ad_spider_leap9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $jump11
	{fnum::ad_spider_leap9, 92, fnum::ad_spider_leap10, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $jump13
	{fnum::ad_spider_leap10, 94, fnum::ad_spider_run1, [] (Ent self) { qc::ad_ai_resetangles (self); }}, // $jump15

	// ad/ad_mon_spider.qc:311
	{fnum::ad_spider_idleup1, 13, fnum::ad_spider_idleup2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $idleup1
	{fnum::ad_spider_idleup2, 14, fnum::ad_spider_idleup3, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup2
	{fnum::ad_spider_idleup3, 15, fnum::ad_spider_idleup4, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup3
	{fnum::ad_spider_idleup4, 16, fnum::ad_spider_idleup5, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup4
	{fnum::ad_spider_idleup5, 17, fnum::ad_spider_idleup6, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup5
	{fnum::ad_spider_idleup6, 18, fnum::ad_spider_idleup7, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup6
	{fnum::ad_spider_idleup7, 19, fnum::ad_spider_idleup8, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup7
	{fnum::ad_spider_idleup8, 20, fnum::ad_spider_idleup9, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup8
	{fnum::ad_spider_idleup9, 21, fnum::ad_spider_idleup10, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup9
	{fnum::ad_spider_idleup10, 22, fnum::ad_spider_idleup11, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup10
	{fnum::ad_spider_idleup11, 23, fnum::ad_spider_idleup12, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup11
	{fnum::ad_spider_idleup12, 24, fnum::ad_spider_idleup13, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup12
	{fnum::ad_spider_idleup13, 25, fnum::ad_spider_idleup1, [] (Ent) { qc::ad_ai_stand (); }}, // $idleup13

	// ad/ad_mon_spider.qc:374
	{fnum::ad_spider_drop1, 26, fnum::ad_spider_drop2}, // $drop1
	{fnum::ad_spider_drop2, 27, fnum::ad_spider_drop3}, // $drop2
	{fnum::ad_spider_drop3, 28, fnum::ad_spider_drop4}, // $drop3
	{fnum::ad_spider_drop4, 29, fnum::ad_spider_drop5}, // $drop4
	{fnum::ad_spider_drop5, 30, fnum::ad_spider_drop6}, // $drop5
	{fnum::ad_spider_drop6, 31, fnum::ad_spider_drop6, ad_spider_drop6_act}, // $drop6

	// ad/ad_mon_spider.qc:422
	{fnum::ad_spider_grow1, 32, fnum::ad_spider_grow2}, // $grow1
	{fnum::ad_spider_grow2, 33, fnum::ad_spider_grow3, [] (Ent self) { qc::ad_spider_growangle (self); }}, // $grow2
	{fnum::ad_spider_grow3, 34, fnum::ad_spider_grow4, [] (Ent self) { qc::ad_spider_growangle (self); }}, // $grow3
	{fnum::ad_spider_grow4, 35, fnum::ad_spider_grow5, [] (Ent self) { qc::ad_spider_growangle (self); }}, // $grow4
	{fnum::ad_spider_grow5, 36, fnum::ad_spider_grow6, [] (Ent self) { qc::ad_spider_growangle (self); }}, // $grow5
	{fnum::ad_spider_grow6, 37, fnum::ad_spider_grow7, [] (Ent self) { qc::ad_spider_growangle (self); }}, // $grow6
	{fnum::ad_spider_grow7, 38, fnum::ad_spider_grow8, [] (Ent self) { qc::ad_spider_growangle (self); }}, // $grow7
	{fnum::ad_spider_grow8, 39, fnum::ad_spider_grow9, [] (Ent self) { qc::ad_spider_growangle (self); }}, // $grow8
	{fnum::ad_spider_grow9, 40, fnum::ad_spider_grow10, [] (Ent self) { qc::ad_spider_growangle (self); }}, // $grow9
	{fnum::ad_spider_grow10, 41, fnum::ad_spider_run1, ad_spider_grow10_act}, // $grow10

	// ad/ad_mon_spider.qc:471
	{fnum::ad_spider_paind1, 96, fnum::ad_spider_paind2}, // $paindown1
	{fnum::ad_spider_paind2, 98, fnum::ad_spider_paind3}, // $paindown3
	{fnum::ad_spider_paind3, 100, fnum::ad_spider_paind4}, // $paindown5
	{fnum::ad_spider_paind4, 102, fnum::ad_spider_paind5}, // $paindown7
	{fnum::ad_spider_paind5, 104, fnum::ad_spider_run1}, // $paindown9

	// ad/ad_mon_spider.qc:479
	{fnum::ad_spider_painu1, 106, fnum::ad_spider_painu2}, // $painup1
	{fnum::ad_spider_painu2, 108, fnum::ad_spider_painu3}, // $painup3
	{fnum::ad_spider_painu3, 110, fnum::ad_spider_painu4}, // $painup5
	{fnum::ad_spider_painu4, 111, fnum::ad_spider_run1}, // $painup6

	// ad/ad_mon_spider.qc:517
	{fnum::ad_spider_die1, 114, fnum::ad_spider_die2}, // $death1
	{fnum::ad_spider_die2, 116, fnum::ad_spider_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death3
	{fnum::ad_spider_die3, 118, fnum::ad_spider_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death5
	{fnum::ad_spider_die4, 120, fnum::ad_spider_die5}, // $death7
	{fnum::ad_spider_die5, 122, fnum::ad_spider_die6}, // $death9
	{fnum::ad_spider_die6, 124, fnum::ad_spider_die7}, // $death11
	{fnum::ad_spider_die7, 126, fnum::ad_spider_die8}, // $death13
	{fnum::ad_spider_die8, 128, fnum::ad_spider_die9}, // $death15
	{fnum::ad_spider_die9, 130, fnum::ad_spider_die10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death17
	{fnum::ad_spider_die10, 132, fnum::ad_spider_die10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death19
};
// clang-format on
extern const game::FrameTable ad_mon_spider_frames {frames_ad_mon_spider, (int)Q_COUNTOF (frames_ad_mon_spider)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_spider_runpause ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_runpause ();
	QCPP_DONEG ();
}
void ad_spider_checkpause ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_checkpause (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_spider_spitacid ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_spitacid (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_spider_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_melee ();
	QCPP_DONEG ();
}
void ad_Spider_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_Spider_JumpTouch ();
	QCPP_DONEG ();
}
void ad_spider_droptouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_droptouch (game::self ());
	QCPP_DONEG ();
}
void ad_spider_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_spider_growangle ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_growangle (game::self ());
	QCPP_DONEG ();
}
void ad_spider_grow ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_grow (game::self ());
	QCPP_DONEG ();
}
void ad_spider_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_spider_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_spider_die ();
	QCPP_DONEG ();
}
void ad_monster_spider ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_spider ();
	QCPP_DONEG ();
}
void ad_monster_wraithminion ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_wraithminion ();
	QCPP_DONEG ();
}
void ad_setup_spider ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_spider ();
	QCPP_DONEG ();
}
void ad_minion_spider ()
{
	float* const qg = qcvm->globals;
	qc::ad_minion_spider (QV (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct
