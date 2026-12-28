// orig_mon_zombie.cpp -- the game code of QuakeC's orig_mon_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_zombie.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/orig_mon_zombie.h"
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
constexpr int ideal_yaw = 85;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int zombie_stand1 = 6252;
constexpr int zombie_stand2 = 6253;
constexpr int zombie_stand3 = 6254;
constexpr int zombie_stand4 = 6255;
constexpr int zombie_stand5 = 6256;
constexpr int zombie_stand6 = 6257;
constexpr int zombie_stand7 = 6258;
constexpr int zombie_stand8 = 6259;
constexpr int zombie_stand9 = 6260;
constexpr int zombie_stand10 = 6261;
constexpr int zombie_stand11 = 6262;
constexpr int zombie_stand12 = 6263;
constexpr int zombie_stand13 = 6264;
constexpr int zombie_stand14 = 6265;
constexpr int zombie_stand15 = 6266;
constexpr int zombie_lurk = 6267;
constexpr int zombie_cruc1 = 6268;
constexpr int zombie_cruc2 = 6269;
constexpr int zombie_cruc3 = 6270;
constexpr int zombie_cruc4 = 6271;
constexpr int zombie_cruc5 = 6272;
constexpr int zombie_cruc6 = 6273;
constexpr int zombie_walk1 = 6274;
constexpr int zombie_walk2 = 6275;
constexpr int zombie_walk3 = 6276;
constexpr int zombie_walk4 = 6277;
constexpr int zombie_walk5 = 6278;
constexpr int zombie_walk6 = 6279;
constexpr int zombie_walk7 = 6280;
constexpr int zombie_walk8 = 6281;
constexpr int zombie_walk9 = 6282;
constexpr int zombie_walk10 = 6283;
constexpr int zombie_walk11 = 6284;
constexpr int zombie_walk12 = 6285;
constexpr int zombie_walk13 = 6286;
constexpr int zombie_walk14 = 6287;
constexpr int zombie_walk15 = 6288;
constexpr int zombie_walk16 = 6289;
constexpr int zombie_walk17 = 6290;
constexpr int zombie_walk18 = 6291;
constexpr int zombie_walk19 = 6292;
constexpr int zombie_run1 = 6293;
constexpr int zombie_run2 = 6294;
constexpr int zombie_run3 = 6295;
constexpr int zombie_run4 = 6296;
constexpr int zombie_run5 = 6297;
constexpr int zombie_run6 = 6298;
constexpr int zombie_run7 = 6299;
constexpr int zombie_run8 = 6300;
constexpr int zombie_run9 = 6301;
constexpr int zombie_run10 = 6302;
constexpr int zombie_run11 = 6303;
constexpr int zombie_run12 = 6304;
constexpr int zombie_run13 = 6305;
constexpr int zombie_run14 = 6306;
constexpr int zombie_run15 = 6307;
constexpr int zombie_run16 = 6308;
constexpr int zombie_run17 = 6309;
constexpr int zombie_run18 = 6310;
constexpr int ZombieGrenadeTouch = 6311;
constexpr int ZombieFireGrenade = 6312;
constexpr int zombie_atta1 = 6313;
constexpr int zombie_atta2 = 6314;
constexpr int zombie_atta3 = 6315;
constexpr int zombie_atta4 = 6316;
constexpr int zombie_atta5 = 6317;
constexpr int zombie_atta6 = 6318;
constexpr int zombie_atta7 = 6319;
constexpr int zombie_atta8 = 6320;
constexpr int zombie_atta9 = 6321;
constexpr int zombie_atta10 = 6322;
constexpr int zombie_atta11 = 6323;
constexpr int zombie_atta12 = 6324;
constexpr int zombie_atta13 = 6325;
constexpr int zombie_attb1 = 6326;
constexpr int zombie_attb2 = 6327;
constexpr int zombie_attb3 = 6328;
constexpr int zombie_attb4 = 6329;
constexpr int zombie_attb5 = 6330;
constexpr int zombie_attb6 = 6331;
constexpr int zombie_attb7 = 6332;
constexpr int zombie_attb8 = 6333;
constexpr int zombie_attb9 = 6334;
constexpr int zombie_attb10 = 6335;
constexpr int zombie_attb11 = 6336;
constexpr int zombie_attb12 = 6337;
constexpr int zombie_attb13 = 6338;
constexpr int zombie_attb14 = 6339;
constexpr int zombie_attc1 = 6340;
constexpr int zombie_attc2 = 6341;
constexpr int zombie_attc3 = 6342;
constexpr int zombie_attc4 = 6343;
constexpr int zombie_attc5 = 6344;
constexpr int zombie_attc6 = 6345;
constexpr int zombie_attc7 = 6346;
constexpr int zombie_attc8 = 6347;
constexpr int zombie_attc9 = 6348;
constexpr int zombie_attc10 = 6349;
constexpr int zombie_attc11 = 6350;
constexpr int zombie_attc12 = 6351;
constexpr int zombie_missile = 6352;
constexpr int zombie_paina1 = 6353;
constexpr int zombie_paina2 = 6354;
constexpr int zombie_paina3 = 6355;
constexpr int zombie_paina4 = 6356;
constexpr int zombie_paina5 = 6357;
constexpr int zombie_paina6 = 6358;
constexpr int zombie_paina7 = 6359;
constexpr int zombie_paina8 = 6360;
constexpr int zombie_paina9 = 6361;
constexpr int zombie_paina10 = 6362;
constexpr int zombie_paina11 = 6363;
constexpr int zombie_paina12 = 6364;
constexpr int zombie_painb1 = 6365;
constexpr int zombie_painb2 = 6366;
constexpr int zombie_painb3 = 6367;
constexpr int zombie_painb4 = 6368;
constexpr int zombie_painb5 = 6369;
constexpr int zombie_painb6 = 6370;
constexpr int zombie_painb7 = 6371;
constexpr int zombie_painb8 = 6372;
constexpr int zombie_painb9 = 6373;
constexpr int zombie_painb10 = 6374;
constexpr int zombie_painb11 = 6375;
constexpr int zombie_painb12 = 6376;
constexpr int zombie_painb13 = 6377;
constexpr int zombie_painb14 = 6378;
constexpr int zombie_painb15 = 6379;
constexpr int zombie_painb16 = 6380;
constexpr int zombie_painb17 = 6381;
constexpr int zombie_painb18 = 6382;
constexpr int zombie_painb19 = 6383;
constexpr int zombie_painb20 = 6384;
constexpr int zombie_painb21 = 6385;
constexpr int zombie_painb22 = 6386;
constexpr int zombie_painb23 = 6387;
constexpr int zombie_painb24 = 6388;
constexpr int zombie_painb25 = 6389;
constexpr int zombie_painb26 = 6390;
constexpr int zombie_painb27 = 6391;
constexpr int zombie_painb28 = 6392;
constexpr int zombie_painc1 = 6393;
constexpr int zombie_painc2 = 6394;
constexpr int zombie_painc3 = 6395;
constexpr int zombie_painc4 = 6396;
constexpr int zombie_painc5 = 6397;
constexpr int zombie_painc6 = 6398;
constexpr int zombie_painc7 = 6399;
constexpr int zombie_painc8 = 6400;
constexpr int zombie_painc9 = 6401;
constexpr int zombie_painc10 = 6402;
constexpr int zombie_painc11 = 6403;
constexpr int zombie_painc12 = 6404;
constexpr int zombie_painc13 = 6405;
constexpr int zombie_painc14 = 6406;
constexpr int zombie_painc15 = 6407;
constexpr int zombie_painc16 = 6408;
constexpr int zombie_painc17 = 6409;
constexpr int zombie_painc18 = 6410;
constexpr int zombie_paind1 = 6411;
constexpr int zombie_paind2 = 6412;
constexpr int zombie_paind3 = 6413;
constexpr int zombie_paind4 = 6414;
constexpr int zombie_paind5 = 6415;
constexpr int zombie_paind6 = 6416;
constexpr int zombie_paind7 = 6417;
constexpr int zombie_paind8 = 6418;
constexpr int zombie_paind9 = 6419;
constexpr int zombie_paind10 = 6420;
constexpr int zombie_paind11 = 6421;
constexpr int zombie_paind12 = 6422;
constexpr int zombie_paind13 = 6423;
constexpr int mg3_zombie_hang1 = 6424;
constexpr int zombie_lie = 6425;
constexpr int zombie_paine1 = 6426;
constexpr int zombie_paine2 = 6427;
constexpr int zombie_paine3 = 6428;
constexpr int zombie_paine4 = 6429;
constexpr int zombie_paine5 = 6430;
constexpr int zombie_paine6 = 6431;
constexpr int zombie_paine7 = 6432;
constexpr int zombie_paine8 = 6433;
constexpr int zombie_paine9 = 6434;
constexpr int zombie_paine10 = 6435;
constexpr int zombie_paine11 = 6436;
constexpr int zombie_paine12 = 6437;
constexpr int zombie_paine13 = 6438;
constexpr int zombie_paine14 = 6439;
constexpr int zombie_paine15 = 6440;
constexpr int zombie_paine16 = 6441;
constexpr int zombie_paine17 = 6442;
constexpr int zombie_paine18 = 6443;
constexpr int zombie_paine19 = 6444;
constexpr int zombie_paine20 = 6445;
constexpr int zombie_paine21 = 6446;
constexpr int zombie_paine22 = 6447;
constexpr int zombie_paine23 = 6448;
constexpr int zombie_paine24 = 6449;
constexpr int zombie_paine25 = 6450;
constexpr int zombie_paine26 = 6451;
constexpr int zombie_paine27 = 6452;
constexpr int zombie_paine28 = 6453;
constexpr int zombie_paine29 = 6454;
constexpr int zombie_paine30 = 6455;
constexpr int zombie_die = 6456;
constexpr int zombie_fall = 6457;
constexpr int zombie_pain = 6458;
constexpr int VR_Zombie_SawDown = 6459;
constexpr int VR_Zombie_SawHurt = 6460;
constexpr int zombie_sleep = 6461;
constexpr int zombie_wake = 6462;
constexpr int zombie_escape1 = 6463;
constexpr int zombie_escape2 = 6464;
constexpr int zombie_escape3 = 6465;
constexpr int zombie_escape4 = 6466;
constexpr int zombie_escape5 = 6467;
constexpr int zombie_escape6 = 6468;
constexpr int zombie_escape7 = 6469;
constexpr int zombie_escape8 = 6470;
constexpr int zombie_escape9 = 6471;
constexpr int zombie_escape10 = 6472;
constexpr int zombie_escape11 = 6473;
constexpr int zombie_escape12 = 6474;
constexpr int zombie_escape13 = 6475;
constexpr int zombie_escape14 = 6476;
constexpr int zombie_escape15 = 6477;
constexpr int zombie_escape16 = 6478;
constexpr int zombie_escape = 6479;
constexpr int zombie_lay12 = 6480;
constexpr int zombie_lay12_pain = 6481;
constexpr int zombie_lay = 6482;
constexpr int monster_zombie_precache = 6483;
constexpr int monster_zombie = 6484;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chainsaw_zombie_cut_g_of_g {62087}; // "chainsaw: zombie cut %g of %g (%s)\n"
constexpr game::StrImm down_gibbed {62088}; // "down: gibbed"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm oldnew_child {62059}; // "oldnew_child"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm zgrenade {62060}; // "zgrenade"
constexpr game::StrImm zombie_idle_w2_wav {55624}; // "zombie/idle_w2.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_z_shot1_wav {55618}; // "zombie/z_shot1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_zombie.qc:88
void zombie_lurk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lurk);
	const Ent self = game::self ();
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_SNEAKY))
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// if(!self.pain_finished)
		if (!QI (self->pain_finished))
		{
			// if(FindTarget ())
			t0 = qc::FindTarget () != 0.0f;
			if (!QI (t0))
				goto s364774;
			// return;
			return;
		}
		// if(self.pain_finished < time)
		if (self->pain_finished < G->time)
		{
			// self.think = zombie_escape1;
			self.set (&qfields::think, G->zombie_escape1);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			// return;
			return;
		}
		// self.nextthink = time + 0.1 + random()*0.1;
	}
s364774:
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// orig_mon_zombie.qc:111
static void zombie_cruc1_act (Ent)
{
	QCPP_VM ();
	// void() zombie_cruc1    = [ $cruc_1, zombie_cruc2 ]
	bool t0;
	// zombie_lurk();
	qc::zombie_lurk ();
	// if(random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/idle_w2.wav", 1, ATTN_STATIC);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_idle_w2_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// orig_mon_zombie.qc:141
static void zombie_walk19_act (Ent)
{
	QCPP_VM ();
	// void() zombie_walk19    =[    $walk19,    zombie_walk1    ] {
	bool t0;
	// ai_walk(0);
	qc::ai_walk (0.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);};
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
}

// orig_mon_zombie.qc:163
static void zombie_run18_act (Ent)
{
	QCPP_VM ();
	// void() zombie_run18        =[    $run18,        zombie_run1    ] {
	bool t0;
	// ai_run(8);
	qc::ai_run (8.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// orig_mon_zombie.qc:180
void ZombieGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ZombieGrenadeTouch);
	float t1, t2;
	int t0;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;        // don't explode on owner
		return;
	}
	// if(self.owner.mg3_szombie && (MG3_Shub_Is(other) || other.classname == "oldnew_child"))
	t0 = QI (E (E (G->self)->owner)->mg3_szombie);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = qc::MG3_Shub_Is (G->other);
		t2 = t1 != 0.0f;
		if (!QI (t2))
		{
			t2 = QCPP_SEQ (E (G->other)->classname, qstr::oldnew_child);
		}
		t1 = t1 || t2;
	}
	if (QF (t0) && t1)
	{
		// remove(self); // (a shub zombie's flesh passes Shub and her eyes: upstream SzombieGrenadeTouch)
		bi::remove (G->self);
		// return;
		return;
	}
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// VR_Proj_Begin(QVR_PROJ_BOLT, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->TRUE_, 0.0f);
		// T_Damage(other, self, self.owner, 10);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 10.0f);
		// sound(self, CHAN_WEAPON, "zombie/z_hit.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::zombie_z_hit_wav, 1.0f, G->TRUE_);
		// VR_Proj_End();
		qc::VR_Proj_End ();
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// sound(self, CHAN_WEAPON, "zombie/z_miss.wav", 1, ATTN_NORM);    // bounce sound
	qc::sound (G->self, G->TRUE_, qstr::zombie_z_miss_wav, 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Remove;
	game::self ().set (&qfields::touch, G->SUB_Remove);
	// };
}

// orig_mon_zombie.qc:209
void ZombieFireGrenade (Ent self, glm::vec3 st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ZombieFireGrenade);
	int missile, t0;
	glm::vec3 org, v0;
	// sound(self, CHAN_WEAPON, "zombie/z_shot1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::zombie_z_shot1_wav, 1.0f, G->TRUE_);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.classname = "zgrenade";
	Ent (missile).set (&qfields::classname, qstr::zgrenade);
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// org = self.origin + st_x * v_forward + st_y * v_right + (st_z - 24) * v_up;
	v0 = self->origin + (st.x * G->v_forward);
	v0 = v0 + (st.y * G->v_right);
	org = v0 + ((st.z - 24.0f) * G->v_up);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if(!VR_AI_ShotReady(org)) { remove(missile); return; }
	t0 = QI (qc::VR_AI_ShotReady (self, org));
	if (!t0)
	{
		bi::remove (Ent (missile));
		return;
	}
	// missile.velocity = normalize(VR_AI_Origin(self.enemy) - org);
	Ent (missile).set (&qfields::velocity, qbi::normalize (qc::VR_AI_Origin (self, self->enemy) - org));
	// missile.velocity = missile.velocity * AD_MonsterSpeed(600, AD_PROJ_ZOMBIE); // AD support: AD's speed for the skill by the Projectile Rules (vr_ad_bridge.qc)
	v0 = E (missile)->velocity;
	v0 = v0 * qc::AD_MonsterSpeed (600.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	Ent (missile).set (&qfields::velocity, v0);
	// missile.velocity_z = 200;
	QSETF (missile, fld::velocity_z, 365088, 200.0f);
	// VR_Lob_Aim(missile, org); // QVR: at the enemy's height (vr_ogre_aim_height)
	qc::VR_Lob_Aim (self, Ent (missile), org);
	// missile.velocity = VR_AimCone_Bend(missile.velocity, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	Ent (missile).set (&qfields::velocity, qc::VR_AimCone_Bend (self, E (missile)->velocity, G->VR_ATT_DAGGER_));
	// missile.avelocity = '3000 1000 2000';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (3000.0f, 1000.0f, 2000.0f));
	// missile.touch = ZombieGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->ZombieGrenadeTouch);
	// missile.nextthink = time + 2.5;
	Ent (missile).set (&qfields::nextthink, G->time + 2.5f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/zom_gib.mdl");
	bi::setmodel (Ent (missile), qstr::progs_zom_gib_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	bi::setorigin (Ent (missile), org);
	// };
}

// orig_mon_zombie.qc:262
static void zombie_atta13_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_atta13    =[    $atta13,    zombie_run1    ] {
	bool t0;
	// if(VR_AimCone_Wait(zombie_atta13, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->zombie_atta13, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-10 -22 30');};
	qc::ai_face (self);
	qc::ZombieFireGrenade (self, glm::vec3 (-10.0f, -22.0f, 30.0f));
}

// orig_mon_zombie.qc:279
static void zombie_attb14_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_attb14    =[    $attb13,    zombie_run1    ] {
	bool t0;
	// if(VR_AimCone_Wait(zombie_attb14, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->zombie_attb14, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-10 -24 29');};
	qc::ai_face (self);
	qc::ZombieFireGrenade (self, glm::vec3 (-10.0f, -24.0f, 29.0f));
}

// orig_mon_zombie.qc:294
static void zombie_attc12_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_attc12    =[    $attc12,    zombie_run1        ] {
	bool t0;
	// if(VR_AimCone_Wait(zombie_attc12, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->zombie_attc12, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-12 -19 29');};
	qc::ai_face (self);
	qc::ZombieFireGrenade (self, glm::vec3 (-12.0f, -19.0f, 29.0f));
}

// orig_mon_zombie.qc:299
void zombie_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_missile);
	float r;
	// droptofloor();
	bi::droptofloor ();
	// r = random();
	r = qbi::random ();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// zombie_atta1();
		game::playFrame (G->zombie_atta1);
		// };
		return;
	}
	// else if(r < 0.6)
	if (r < 0.600000024f)
	{
		// zombie_attb1();
		game::playFrame (G->zombie_attb1);
		// };
		return;
	}
	// zombie_attc1();
	game::playFrame (G->zombie_attc1);
	// };
}

// orig_mon_zombie.qc:343
static void zombie_painb9_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_painb9    =[    $painb9,    zombie_painb10    ] {
	// sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
	// self.wad = ZOMBIE_ONGROUND;
	self.set (&qfields::wad, game::Str (G->ZOMBIE_ONGROUND_));
	// };
}

// orig_mon_zombie.qc:392
static void zombie_paind1_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_paind1    =[    $paind1,    zombie_paind2    ]
	// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_);
	// droptofloor();
	bi::droptofloor ();
	// };
}

// orig_mon_zombie.qc:414
void zombie_lie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lie);
	// setsize(self, '-16 -16 -24', '16 16 -16');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, -16.0f));
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// orig_mon_zombie.qc:418
static void zombie_paine1_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_paine1    =[    $paine1,    zombie_paine2    ]
	// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// };
}

// orig_mon_zombie.qc:431
static void zombie_paine10_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_paine10    =[    $paine10,    zombie_paine11    ]
	// sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
	// zombie_lie(); // QVR: lying in reach of shots (stock: not solid, only an explosion's blast could reach it)
	qc::zombie_lie (self);
	// self.wad = ZOMBIE_ONGROUND;
	self.set (&qfields::wad, game::Str (G->ZOMBIE_ONGROUND_));
	// };
}

// orig_mon_zombie.qc:439
static void zombie_paine11_act (Ent self)
{
	// void() zombie_paine11    =[    $paine11,    zombie_paine12    ]
	// droptofloor();
	bi::droptofloor ();
	// self.nextthink = self.nextthink + 5;
	self.set (&qfields::nextthink, self->nextthink + 5.0f);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// };
}

// orig_mon_zombie.qc:445
static void zombie_paine12_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_paine12    =[    $paine12,    zombie_paine13    ]
	int t0;
	// droptofloor();
	bi::droptofloor ();
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(!walkmove(0, 0))
	t0 = QI (bi::walkmove (0.0f, 0.0f));
	if (!t0)
	{
		// self.think = zombie_paine11;
		self.set (&qfields::think, G->zombie_paine11);
		// zombie_lie(); // QVR: (stock: not solid; it could lie there for good, untouchable)
		qc::zombie_lie (self);
		// return;
		return;
	}
	// self.wad = "";
	self.set (&qfields::wad, qstr::empty);
	// };
}

// orig_mon_zombie.qc:483
void zombie_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_die);
	// sound(self, CHAN_VOICE, "zombie/z_gib.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_gib_wav, 1.0f, G->TRUE_);
	// ThrowHead ("progs/h_zombie.mdl", self.health);
	F (OFS_PARM1) = self->health;
	I (OFS_PARM0) = qstr::progs_h_zombie_mdl.id ();
	QCPP_CALL (365630, 2, qct::ThrowHead);
	// ThrowGib("progs/gib1.mdl", self.health);
	F (OFS_PARM1) = self->health;
	I (OFS_PARM0) = qstr::progs_gib1_mdl.id ();
	QCPP_CALL (365633, 2, qct::ThrowGib);
	// ThrowGib("progs/gib2.mdl", self.health);
	F (OFS_PARM1) = self->health;
	I (OFS_PARM0) = qstr::progs_gib2_mdl.id ();
	QCPP_CALL (365636, 2, qct::ThrowGib);
	// ThrowGib("progs/gib3.mdl", self.health);
	F (OFS_PARM1) = self->health;
	I (OFS_PARM0) = qstr::progs_gib3_mdl.id ();
	QCPP_CALL (365639, 2, qct::ThrowGib);
	// };
}

// orig_mon_zombie.qc:514
void zombie_fall (Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_fall);
	const Ent self = game::self ();
	int t0;
	// self.inpain = 2;
	self.set (&qfields::inpain, 2.0f);
	// if(VR_Knockdown_ZombieFall(self, attacker))
	t0 = QI (qc::VR_Knockdown_ZombieFall (G->self, attacker) != 0.0f);
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// zombie_paine1();
	game::playFrame (G->zombie_paine1, self);
	// };
}

// orig_mon_zombie.qc:525
void zombie_pain (Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_pain);
	const Ent self = game::self ();
	float r;
	if (qc::VR_Cruc_OnWall (self.ofs ()))
	{
		return; // QVR: still on its wall: its hits are summed there (vr_crucified.cpp VR_Cruc_Damage)
	}
	// self.health = 60;        // allways reset health
	self.set (&qfields::health, 60.0f);
	// if(take < 9)
	if (take < 9.0f)
	{
		// return;                // totally ignore
		return;
	}
	// if(self.inpain == 2)
	if (self->inpain == 2.0f)
	{
		// return;            // down on ground, so don't reset any counters
		return;
	}
	// if(self.vr_knockdown)
	if (self->vr_knockdown != 0.0f)
	{
		// return;
		return;
	}
	// if(take >= 25)
	if (take >= 25.0f)
	{
		// zombie_fall(attacker);
		qc::zombie_fall (attacker);
		// return;
		return;
	}
	// if(self.inpain)
	if (self->inpain != 0.0f)
	{
		// self.pain_finished = time + 3;
		self.set (&qfields::pain_finished, G->time + 3.0f);
		// return;            // currently going through an animation, don't change
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// zombie_fall(attacker);
		qc::zombie_fall (attacker);
		// return;
		return;
	}
	// self.inpain = 1;
	self.set (&qfields::inpain, 1.0f);
	// r = random();
	r = qbi::random ();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// zombie_paina1();
		game::playFrame (G->zombie_paina1, self);
		// };
		return;
	}
	// else if(r <  0.5)
	if (r < 0.5f)
	{
		// zombie_painb1();
		game::playFrame (G->zombie_painb1, self);
		// };
		return;
	}
	// else if(r <  0.75)
	if (r < 0.75f)
	{
		// zombie_painc1();
		game::playFrame (G->zombie_painc1, self);
		// };
		return;
	}
	// zombie_paind1();
	game::playFrame (G->zombie_paind1, self);
	// };
}

// orig_mon_zombie.qc:588
float VR_Zombie_SawDown (Ent z)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Zombie_SawDown);
	int t1 = I (86279); // (read before written on a path: the VM's slot)
	int t0;
	// return z.classname == "monster_zombie" && z.th_pain == zombie_pain && z.inpain == 2 && z.health > 0;
	t0 = QI (QCPP_SEQ (E (z)->classname, qstr::monster_zombie));
	if (t0)
	{
		t1 = QI (E (z)->th_pain == G->zombie_pain);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (z)->inpain == 2.0f);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (z)->health > 0.0f);
	}
	return QF (t0) && QF (t1);
}

// orig_mon_zombie.qc:595
float VR_Zombie_SawHurt (Ent z, float hurt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Zombie_SawHurt);
	float need, ternary, scale;
	int t1 = I (86279); // (read before written on a path: the VM's slot)
	int ternary_77503, t0;
	// if(z.classname != "monster_zombie" || z.th_pain != zombie_pain || z.health <= 0 || hurt <= 0)
	t0 = QI (QCPP_SNE (E (z)->classname, qstr::monster_zombie));
	if (!t0)
	{
		t1 = QI (E (z)->th_pain != G->zombie_pain);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (z)->health <= 0.0f);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (QF (t0) || (hurt <= 0.0f))
	{
		// return hurt;
		return hurt;
	}
	// if(time > z.vr_saw_zombie_last + VR_SAW_ZOMBIE_GAP)
	if (G->time > (E (z)->vr_saw_zombie_last + G->VR_BLADE_FROM_CLUB_))
	{
		// z.vr_saw_zombie_sum = 0;
		z.set (&qfields::vr_saw_zombie_sum, 0.0f);
	}
	// z.vr_saw_zombie_last = time;
	z.set (&qfields::vr_saw_zombie_last, G->time);
	// z.vr_saw_zombie_sum = z.vr_saw_zombie_sum + hurt;
	z.set (&qfields::vr_saw_zombie_sum, E (z)->vr_saw_zombie_sum + hurt);
	// float need = z.inpain == 2 ? VR_SAW_ZOMBIE_GIB : VR_SAW_ZOMBIE_DOWN;
	if (E (z)->inpain == 2.0f)
	{
		ternary = G->VR_MELEE_TIPJUMP_;
	}
	else
	{
		ternary = G->IID_ROCKETS_;
	}
	need = ternary;
	// if(cvar_hget(cvarh_vr_debug_chainsaw))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) != 0.0f);
	if (t0)
	{
		// z.inpain == 2 ? "down: gibbed" : "knocked down"));
		if (E (z)->inpain == 2.0f)
		{
			ternary_77503 = qstr::down_gibbed.id ();
		}
		else
		{
			ternary_77503 = qstr::knocked_down.id ();
		}
		bi::dprint (bi::sprintf (qstr::chainsaw_zombie_cut_g_of_g, E (z)->vr_saw_zombie_sum, need, ternary_77503));
	}
	// if(z.vr_saw_zombie_sum < need)
	if (E (z)->vr_saw_zombie_sum < need)
	{
		// return hurt;
		return hurt;
	}
	// z.vr_saw_zombie_sum = 0;
	z.set (&qfields::vr_saw_zombie_sum, 0.0f);
	// float scale = max(0.01, cvar_hget(cvarh_vr_damage_to_enemies));
	scale = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_damage_to_enemies));
	// return max(hurt, ceil(need / scale));
	return qbi::max_ (hurt, qbi::ceil (need / scale));
}

// orig_mon_zombie.qc:625
void zombie_wake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_wake);
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	self.set (&qfields::th_walk, G->zombie_walk1);
	// self.th_pain = zombie_pain;
	self.set (&qfields::th_pain, G->zombie_pain);
	// self.th_run = zombie_run1;
	self.set (&qfields::th_run, G->zombie_run1);
	// self.th_missile = zombie_missile;
	self.set (&qfields::th_missile, G->zombie_missile);
	// zombie_paine12();
	game::playFrame (G->zombie_paine12, self);
	// };
}

// orig_mon_zombie.qc:652
static void zombie_escape14_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_escape14=[$cruc_14, zombie_escape15]
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// setorigin(self, self.origin + v_forward * 8);
	bi::setorigin (self, self->origin + (G->v_forward * 8.0f));
	// self.nextthink=time+0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// orig_mon_zombie.qc:658
static void zombie_escape15_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_escape15=[ $cruc_15, zombie_escape16]
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// setorigin(self, self.origin + v_forward * 8);
	bi::setorigin (self, self->origin + (G->v_forward * 8.0f));
	// self.nextthink=time+0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// orig_mon_zombie.qc:664
static void zombie_escape16_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_escape16 = [ $cruc_16, zombie_run1 ]
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	self.set (&qfields::th_walk, G->zombie_walk1);
	// self.th_pain = zombie_pain;
	self.set (&qfields::th_pain, G->zombie_pain);
	// self.th_run = zombie_run1;
	self.set (&qfields::th_run, G->zombie_run1);
	// self.th_missile = zombie_missile;
	self.set (&qfields::th_missile, G->zombie_missile);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	// droptofloor();
	bi::droptofloor ();
	// };
}

// orig_mon_zombie.qc:681
void zombie_escape (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape);
	// if(!self.pain_finished)
	if (!QI (self->pain_finished))
	{
		// self.pain_finished = time + self.delay;
		self.set (&qfields::pain_finished, G->time + self->delay);
	}
	// self.think = zombie_cruc1;
	self.set (&qfields::think, G->zombie_cruc1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// orig_mon_zombie.qc:695
void zombie_lay12_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lay12_pain);
	// zombie_lay12();
	game::playFrame (G->zombie_lay12, self);
	// }
}

// orig_mon_zombie.qc:699
static void zombie_lay_act (Ent self)
{
	QCPP_VM ();
	// void() zombie_lay   =[ $paine11,   zombie_lay ]
	int t0;
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_pain = zombie_lay12_pain;
	self.set (&qfields::th_pain, G->zombie_lay12_pain);
	// self.nextthink = self.nextthink + 0.1;
	self.set (&qfields::nextthink, self->nextthink + 0.100000001f);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// if(FindTarget ())
	t0 = QI (qc::FindTarget () != 0.0f);
	if (t0)
	{
		// zombie_lay12();
		game::playFrame (G->zombie_lay12, self);
		// return;
		return;
	}
	// };
}

// orig_mon_zombie.qc:718
void monster_zombie_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_zombie_precache);
	// precache_model("progs/zombie.mdl");
	bi::precache_model (qstr::progs_zombie_mdl);
	// precache_model("progs/h_zombie.mdl");
	bi::precache_model (qstr::progs_h_zombie_mdl);
	// precache_model("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// precache_sound("zombie/z_idle.wav");
	bi::precache_sound (qstr::zombie_z_idle_wav);
	// precache_sound("zombie/z_idle1.wav");
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	// precache_sound("zombie/z_shot1.wav");
	bi::precache_sound (qstr::zombie_z_shot1_wav);
	// precache_sound("zombie/z_gib.wav");
	bi::precache_sound (qstr::zombie_z_gib_wav);
	// precache_sound("zombie/z_pain.wav");
	bi::precache_sound (qstr::zombie_z_pain_wav);
	// precache_sound("zombie/z_pain1.wav");
	bi::precache_sound (qstr::zombie_z_pain1_wav);
	// precache_sound("zombie/z_fall.wav");
	bi::precache_sound (qstr::zombie_z_fall_wav);
	// precache_sound("zombie/z_miss.wav");
	bi::precache_sound (qstr::zombie_z_miss_wav);
	// precache_sound("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// precache_sound("zombie/idle_w2.wav");
	bi::precache_sound (qstr::zombie_idle_w2_wav);
	// }
}

/*QUAKED monster_zombie (1 0 0) (-16 -16 -24) (16 16 32) Crucified Lying ambush Sneaky

Crucified - Zombie stays stuck in the wall, moans and writhes.
Lying - Zombie will start lying down, and stand when player spotted.
Ambush - Just like all the other ambush flags.
Sneaky - Zombie stays stuck in the wall, but breaks his chains, hops off the wall, and attacks after seeing the player.

If crucified, stick the bounding box 12 pixels back into a wall to look right.
*/
// orig_mon_zombie.qc:745
void monster_zombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_zombie);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_zombie, $paine12, zombie_paine13); // VR: knocked down (vr_knockdown.qc): lying: paine13 on rises
	qc::VR_Knockdown_SetupOwn (game::self (), G->cvarh_vr_knockdown_chance_zombie, 173.0f, G->zombie_paine13);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// monster_zombie_precache();
	qc::monster_zombie_precache ();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E (G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 60;
	game::self ().set (&qfields::health, 60.0f);
	// self.th_stand = zombie_stand1;
	game::self ().set (&qfields::th_stand, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	game::self ().set (&qfields::th_walk, G->zombie_walk1);
	// self.th_run = zombie_run1;
	game::self ().set (&qfields::th_run, G->zombie_run1);
	// self.th_pain = zombie_pain;
	game::self ().set (&qfields::th_pain, G->zombie_pain);
	// self.th_die = zombie_die;
	game::self ().set (&qfields::th_die, G->zombie_die);
	// self.th_missile = zombie_missile;
	game::self ().set (&qfields::th_missile, G->zombie_missile);
	// if(MG3_Campaign() && (self.spawnflags & MG3_ZOMBIE_CLOSE_THROW))
	t0 = qc::MG3_Campaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	}
	if (t0 && t1)
	{
		// self.th_missile = SUB_Null; // QVR: Dawn of the Machine's spawnflag 128: it throws flesh only up close
		game::self ().set (&qfields::th_missile, G->SUB_Null);
		// self.th_melee = zombie_missile;
		game::self ().set (&qfields::th_melee, G->zombie_missile);
	}
	// monster_add_to_counter();
	qc::monster_add_to_counter (game::self ());
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	}
	if (t0 && t1)
	{
		// self.use = zombie_start2;
		game::self ().set (&qfields::use, G->zombie_start2);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/zombie.mdl");
	bi::setmodel (G->self, qstr::progs_zombie_mdl);
	// setsize(self, '-12 -12 -24', '12 12 24');
	bi::setsize (G->self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 24.0f));
	// if(self.spawnflags & SPAWN_CRUCIFIED)
	if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.movetype = MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// zombie_cruc1();
		game::playFrame (G->zombie_cruc1);
		qc::VR_Cruc_Setup (game::self ()); // QVR: it can be torn off its wall (vr_crucified.cpp)
		// else if(MG3_Campaign() && (self.spawnflags & MG3_ZOMBIE_HANGING))
	}
	else
	{
		t0 = qc::MG3_Campaign ();
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (G->self)->spawnflags & (int)G->IT_LASER_CANNON_);
		}
		if (t0 && t1)
		{
			// self.movetype = MOVETYPE_NONE; // QVR: Dawn of the Machine's hanging zombie: still, in its pain frame
			game::self ().set (&qfields::movetype, 0.0f);
			// setsize(self, '-16 -16 -24', '16 16 40');
			bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
			// mg3_zombie_hang1();
			game::playFrame (G->mg3_zombie_hang1);
			// else if(!VR_OtherFlags() && (self.spawnflags & SPAWN_LYING))
		}
		else
		{
			t0 = !qc::VR_OtherFlags ();
			if (QI (t0))
			{
				t1 = (float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
			}
			if (t0 && t1)
			{
				// self.solid = SOLID_NOT;
				game::self ().set (&qfields::solid, 0.0f);
				// self.th_stand = zombie_sleep;
				game::self ().set (&qfields::th_stand, G->zombie_sleep);
				// self.th_run = zombie_wake;
				game::self ().set (&qfields::th_run, G->zombie_wake);
				// self.th_walk = zombie_wake;
				game::self ().set (&qfields::th_walk, G->zombie_wake);
				// self.th_pain = asPainFn(zombie_wake);
				I (OFS_RETURN) = qc::asPainFn (G->zombie_wake.num ());
				game::self ().set (&qfields::th_pain, game::Fn (I (OFS_RETURN)));
				// self.th_missile = zombie_wake;
				game::self ().set (&qfields::th_missile, G->zombie_wake);
				// setsize(self, '-16 -16 -24', '16 16 -16');
				bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, -16.0f));
				// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_AMBUSH))
				t0 = !qc::VR_OtherFlags ();
				if (QI (t0))
				{
					t1 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				}
				if (t0 && t1)
				{
					// self.spawnflags = SPAWN_LYING;
					game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
				}
				// walkmonster_start();
				qc::walkmonster_start (game::self ());
				// else if(!VR_OtherFlags() && (self.spawnflags & SPAWN_SNEAKY))
			}
			else
			{
				t0 = !qc::VR_OtherFlags ();
				if (QI (t0))
				{
					t1 = (float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_);
				}
				if (t0 && t1)
				{
					// self.movetype = MOVETYPE_NONE;
					game::self ().set (&qfields::movetype, 0.0f);
					// self.solid = SOLID_NOT;
					game::self ().set (&qfields::solid, 0.0f);
					// self.th_stand = zombie_cruc1;
					game::self ().set (&qfields::th_stand, G->zombie_cruc1);
					// self.th_run = zombie_escape;
					game::self ().set (&qfields::th_run, G->zombie_escape);
					// self.th_walk = zombie_escape;
					game::self ().set (&qfields::th_walk, G->zombie_escape);
					// self.th_pain = asPainFn(zombie_escape);
					I (OFS_RETURN) = qc::asPainFn (G->zombie_escape.num ());
					game::self ().set (&qfields::th_pain, game::Fn (I (OFS_RETURN)));
					// self.th_missile = zombie_escape;
					game::self ().set (&qfields::th_missile, G->zombie_escape);
					// if(!self.delay)
					if (!QI (E (G->self)->delay))
					{
						// self.delay = 3;
						game::self ().set (&qfields::delay, 3.0f);
					}
					// self.ideal_yaw = self.angles * '0 1 0';
					QSETF (G->self, fld::ideal_yaw, 366148, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
					// if(!self.yaw_speed)
					if (!QI (E (G->self)->yaw_speed))
					{
						// self.yaw_speed = 20;
						game::self ().set (&qfields::yaw_speed, 20.0f);
					}
					// self.view_ofs = '0 0 25';
					game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
					// self.flags = self.flags | FL_MONSTER;
					game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->FL_MONSTER_));
					// self.th_stand ();
					QCALLD (E (G->self)->th_stand);
					// self.nextthink = self.nextthink + random()*0.5;
					t0 = E (G->self)->nextthink;
					t1 = qbi::random () * 0.5f;
					t0 = t0 + t1;
					t1 = QF (QCPP_ADDRESS (G->self, fld::nextthink, 366166));
					QCPP_STOREP (QI (t1), QI (t0));
					// total_monsters = total_monsters + 1;
					G->total_monsters = G->total_monsters + 1.0f;
					// else
					// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_AMBUSH))
				}
				else
				{
					if (!qc::VR_OtherFlags () &&
					    (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
					{
						// self.spawnflags = SPAWN_LYING;
						game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
					}
					// walkmonster_start();
					qc::walkmonster_start (game::self ());
					// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_LYINGDOWN))
				}
			}
		}
	}
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
	{
		// self.th_stand = zombie_lay;
		game::self ().set (&qfields::th_stand, G->zombie_lay);
	}
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_zombie[] = {
	// orig_mon_zombie.qc:69
	{fnum::zombie_stand1, 0, fnum::zombie_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::zombie_stand2, 1, fnum::zombie_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::zombie_stand3, 2, fnum::zombie_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::zombie_stand4, 3, fnum::zombie_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::zombie_stand5, 4, fnum::zombie_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::zombie_stand6, 5, fnum::zombie_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::zombie_stand7, 6, fnum::zombie_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::zombie_stand8, 7, fnum::zombie_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::zombie_stand9, 8, fnum::zombie_stand10, [] (Ent) { qc::ai_stand (); }}, // $stand9
	{fnum::zombie_stand10, 9, fnum::zombie_stand11, [] (Ent) { qc::ai_stand (); }}, // $stand10
	{fnum::zombie_stand11, 10, fnum::zombie_stand12, [] (Ent) { qc::ai_stand (); }}, // $stand11
	{fnum::zombie_stand12, 11, fnum::zombie_stand13, [] (Ent) { qc::ai_stand (); }}, // $stand12
	{fnum::zombie_stand13, 12, fnum::zombie_stand14, [] (Ent) { qc::ai_stand (); }}, // $stand13
	{fnum::zombie_stand14, 13, fnum::zombie_stand15, [] (Ent) { qc::ai_stand (); }}, // $stand14
	{fnum::zombie_stand15, 14, fnum::zombie_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand15

	// orig_mon_zombie.qc:111
	{fnum::zombie_cruc1, 192, fnum::zombie_cruc2, zombie_cruc1_act}, // $cruc_1
	{fnum::zombie_cruc2, 193, fnum::zombie_cruc3, [] (Ent) { qc::zombie_lurk (); }}, // $cruc_2
	{fnum::zombie_cruc3, 194, fnum::zombie_cruc4, [] (Ent) { qc::zombie_lurk (); }}, // $cruc_3
	{fnum::zombie_cruc4, 195, fnum::zombie_cruc5, [] (Ent) { qc::zombie_lurk (); }}, // $cruc_4
	{fnum::zombie_cruc5, 196, fnum::zombie_cruc6, [] (Ent) { qc::zombie_lurk (); }}, // $cruc_5
	{fnum::zombie_cruc6, 197, fnum::zombie_cruc1, [] (Ent) { qc::zombie_lurk (); }}, // $cruc_6

	// orig_mon_zombie.qc:123
	{fnum::zombie_walk1, 15, fnum::zombie_walk2, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk1
	{fnum::zombie_walk2, 16, fnum::zombie_walk3, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk2
	{fnum::zombie_walk3, 17, fnum::zombie_walk4, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk3
	{fnum::zombie_walk4, 18, fnum::zombie_walk5, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk4
	{fnum::zombie_walk5, 19, fnum::zombie_walk6, [] (Ent) { qc::ai_walk (1.0f); }}, // $walk5
	{fnum::zombie_walk6, 20, fnum::zombie_walk7, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk6
	{fnum::zombie_walk7, 21, fnum::zombie_walk8, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk7
	{fnum::zombie_walk8, 22, fnum::zombie_walk9, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk8
	{fnum::zombie_walk9, 23, fnum::zombie_walk10, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk9
	{fnum::zombie_walk10, 24, fnum::zombie_walk11, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk10
	{fnum::zombie_walk11, 25, fnum::zombie_walk12, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk11
	{fnum::zombie_walk12, 26, fnum::zombie_walk13, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk12
	{fnum::zombie_walk13, 27, fnum::zombie_walk14, [] (Ent) { qc::ai_walk (1.0f); }}, // $walk13
	{fnum::zombie_walk14, 28, fnum::zombie_walk15, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk14
	{fnum::zombie_walk15, 29, fnum::zombie_walk16, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk15
	{fnum::zombie_walk16, 30, fnum::zombie_walk17, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk16
	{fnum::zombie_walk17, 31, fnum::zombie_walk18, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk17
	{fnum::zombie_walk18, 32, fnum::zombie_walk19, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk18
	{fnum::zombie_walk19, 33, fnum::zombie_walk1, zombie_walk19_act}, // $walk19

	// orig_mon_zombie.qc:146
	{fnum::zombie_run1, 34, fnum::zombie_run2, [] (Ent) { qc::ai_run (1.0f); game::self ().set (&qfields::inpain, 0.0f); }}, // $run1
	{fnum::zombie_run2, 35, fnum::zombie_run3, [] (Ent) { qc::ai_run (1.0f); }}, // $run2
	{fnum::zombie_run3, 36, fnum::zombie_run4, [] (Ent) { qc::ai_run (0.0f); }}, // $run3
	{fnum::zombie_run4, 37, fnum::zombie_run5, [] (Ent) { qc::ai_run (1.0f); }}, // $run4
	{fnum::zombie_run5, 38, fnum::zombie_run6, [] (Ent) { qc::ai_run (2.0f); }}, // $run5
	{fnum::zombie_run6, 39, fnum::zombie_run7, [] (Ent) { qc::ai_run (3.0f); }}, // $run6
	{fnum::zombie_run7, 40, fnum::zombie_run8, [] (Ent) { qc::ai_run (4.0f); }}, // $run7
	{fnum::zombie_run8, 41, fnum::zombie_run9, [] (Ent) { qc::ai_run (4.0f); }}, // $run8
	{fnum::zombie_run9, 42, fnum::zombie_run10, [] (Ent) { qc::ai_run (2.0f); }}, // $run9
	{fnum::zombie_run10, 43, fnum::zombie_run11, [] (Ent) { qc::ai_run (0.0f); }}, // $run10
	{fnum::zombie_run11, 44, fnum::zombie_run12, [] (Ent) { qc::ai_run (0.0f); }}, // $run11
	{fnum::zombie_run12, 45, fnum::zombie_run13, [] (Ent) { qc::ai_run (0.0f); }}, // $run12
	{fnum::zombie_run13, 46, fnum::zombie_run14, [] (Ent) { qc::ai_run (2.0f); }}, // $run13
	{fnum::zombie_run14, 47, fnum::zombie_run15, [] (Ent) { qc::ai_run (4.0f); }}, // $run14
	{fnum::zombie_run15, 48, fnum::zombie_run16, [] (Ent) { qc::ai_run (6.0f); }}, // $run15
	{fnum::zombie_run16, 49, fnum::zombie_run17, [] (Ent) { qc::ai_run (7.0f); }}, // $run16
	{fnum::zombie_run17, 50, fnum::zombie_run18, [] (Ent) { qc::ai_run (3.0f); }}, // $run17
	{fnum::zombie_run18, 51, fnum::zombie_run1, zombie_run18_act}, // $run18

	// orig_mon_zombie.qc:250
	{fnum::zombie_atta1, 52, fnum::zombie_atta2, [] (Ent self) { qc::ai_face (self); }}, // $atta1
	{fnum::zombie_atta2, 53, fnum::zombie_atta3, [] (Ent self) { qc::ai_face (self); }}, // $atta2
	{fnum::zombie_atta3, 54, fnum::zombie_atta4, [] (Ent self) { qc::ai_face (self); }}, // $atta3
	{fnum::zombie_atta4, 55, fnum::zombie_atta5, [] (Ent self) { qc::ai_face (self); }}, // $atta4
	{fnum::zombie_atta5, 56, fnum::zombie_atta6, [] (Ent self) { qc::ai_face (self); }}, // $atta5
	{fnum::zombie_atta6, 57, fnum::zombie_atta7, [] (Ent self) { qc::ai_face (self); }}, // $atta6
	{fnum::zombie_atta7, 58, fnum::zombie_atta8, [] (Ent self) { qc::ai_face (self); }}, // $atta7
	{fnum::zombie_atta8, 59, fnum::zombie_atta9, [] (Ent self) { qc::ai_face (self); }}, // $atta8
	{fnum::zombie_atta9, 60, fnum::zombie_atta10, [] (Ent self) { qc::ai_face (self); }}, // $atta9
	{fnum::zombie_atta10, 61, fnum::zombie_atta11, [] (Ent self) { qc::ai_face (self); }}, // $atta10
	{fnum::zombie_atta11, 62, fnum::zombie_atta12, [] (Ent self) { qc::ai_face (self); }}, // $atta11
	{fnum::zombie_atta12, 63, fnum::zombie_atta13, [] (Ent self) { qc::ai_face (self); }}, // $atta12
	{fnum::zombie_atta13, 64, fnum::zombie_run1, zombie_atta13_act}, // $atta13

	// orig_mon_zombie.qc:266
	{fnum::zombie_attb1, 65, fnum::zombie_attb2, [] (Ent self) { qc::ai_face (self); }}, // $attb1
	{fnum::zombie_attb2, 66, fnum::zombie_attb3, [] (Ent self) { qc::ai_face (self); }}, // $attb2
	{fnum::zombie_attb3, 67, fnum::zombie_attb4, [] (Ent self) { qc::ai_face (self); }}, // $attb3
	{fnum::zombie_attb4, 68, fnum::zombie_attb5, [] (Ent self) { qc::ai_face (self); }}, // $attb4
	{fnum::zombie_attb5, 69, fnum::zombie_attb6, [] (Ent self) { qc::ai_face (self); }}, // $attb5
	{fnum::zombie_attb6, 70, fnum::zombie_attb7, [] (Ent self) { qc::ai_face (self); }}, // $attb6
	{fnum::zombie_attb7, 71, fnum::zombie_attb8, [] (Ent self) { qc::ai_face (self); }}, // $attb7
	{fnum::zombie_attb8, 72, fnum::zombie_attb9, [] (Ent self) { qc::ai_face (self); }}, // $attb8
	{fnum::zombie_attb9, 73, fnum::zombie_attb10, [] (Ent self) { qc::ai_face (self); }}, // $attb9
	{fnum::zombie_attb10, 74, fnum::zombie_attb11, [] (Ent self) { qc::ai_face (self); }}, // $attb10
	{fnum::zombie_attb11, 75, fnum::zombie_attb12, [] (Ent self) { qc::ai_face (self); }}, // $attb11
	{fnum::zombie_attb12, 76, fnum::zombie_attb13, [] (Ent self) { qc::ai_face (self); }}, // $attb12
	{fnum::zombie_attb13, 77, fnum::zombie_attb14, [] (Ent self) { qc::ai_face (self); }}, // $attb13
	{fnum::zombie_attb14, 77, fnum::zombie_run1, zombie_attb14_act}, // $attb13

	// orig_mon_zombie.qc:283
	{fnum::zombie_attc1, 79, fnum::zombie_attc2, [] (Ent self) { qc::ai_face (self); }}, // $attc1
	{fnum::zombie_attc2, 80, fnum::zombie_attc3, [] (Ent self) { qc::ai_face (self); }}, // $attc2
	{fnum::zombie_attc3, 81, fnum::zombie_attc4, [] (Ent self) { qc::ai_face (self); }}, // $attc3
	{fnum::zombie_attc4, 82, fnum::zombie_attc5, [] (Ent self) { qc::ai_face (self); }}, // $attc4
	{fnum::zombie_attc5, 83, fnum::zombie_attc6, [] (Ent self) { qc::ai_face (self); }}, // $attc5
	{fnum::zombie_attc6, 84, fnum::zombie_attc7, [] (Ent self) { qc::ai_face (self); }}, // $attc6
	{fnum::zombie_attc7, 85, fnum::zombie_attc8, [] (Ent self) { qc::ai_face (self); }}, // $attc7
	{fnum::zombie_attc8, 86, fnum::zombie_attc9, [] (Ent self) { qc::ai_face (self); }}, // $attc8
	{fnum::zombie_attc9, 87, fnum::zombie_attc10, [] (Ent self) { qc::ai_face (self); }}, // $attc9
	{fnum::zombie_attc10, 88, fnum::zombie_attc11, [] (Ent self) { qc::ai_face (self); }}, // $attc10
	{fnum::zombie_attc11, 89, fnum::zombie_attc12, [] (Ent self) { qc::ai_face (self); }}, // $attc11
	{fnum::zombie_attc12, 90, fnum::zombie_run1, zombie_attc12_act}, // $attc12

	// orig_mon_zombie.qc:322
	{fnum::zombie_paina1, 91, fnum::zombie_paina2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_); }}, // $paina1
	{fnum::zombie_paina2, 92, fnum::zombie_paina3, [] (Ent self) { qc::ai_painforward (self, 3.0f); }}, // $paina2
	{fnum::zombie_paina3, 93, fnum::zombie_paina4, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $paina3
	{fnum::zombie_paina4, 94, fnum::zombie_paina5, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paina4
	{fnum::zombie_paina5, 95, fnum::zombie_paina6, [] (Ent self) { qc::ai_pain (self, 3.0f); }}, // $paina5
	{fnum::zombie_paina6, 96, fnum::zombie_paina7, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paina6
	{fnum::zombie_paina7, 97, fnum::zombie_paina8}, // $paina7
	{fnum::zombie_paina8, 98, fnum::zombie_paina9}, // $paina8
	{fnum::zombie_paina9, 99, fnum::zombie_paina10}, // $paina9
	{fnum::zombie_paina10, 100, fnum::zombie_paina11}, // $paina10
	{fnum::zombie_paina11, 101, fnum::zombie_paina12}, // $paina11
	{fnum::zombie_paina12, 102, fnum::zombie_run1}, // $paina12

	// orig_mon_zombie.qc:335
	{fnum::zombie_painb1, 103, fnum::zombie_painb2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain1_wav, 1.0f, G->TRUE_); }}, // $painb1
	{fnum::zombie_painb2, 104, fnum::zombie_painb3, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $painb2
	{fnum::zombie_painb3, 105, fnum::zombie_painb4, [] (Ent self) { qc::ai_pain (self, 8.0f); }}, // $painb3
	{fnum::zombie_painb4, 106, fnum::zombie_painb5, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $painb4
	{fnum::zombie_painb5, 107, fnum::zombie_painb6, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $painb5
	{fnum::zombie_painb6, 108, fnum::zombie_painb7}, // $painb6
	{fnum::zombie_painb7, 109, fnum::zombie_painb8}, // $painb7
	{fnum::zombie_painb8, 110, fnum::zombie_painb9}, // $painb8
	{fnum::zombie_painb9, 111, fnum::zombie_painb10, zombie_painb9_act}, // $painb9
	{fnum::zombie_painb10, 112, fnum::zombie_painb11}, // $painb10
	{fnum::zombie_painb11, 113, fnum::zombie_painb12}, // $painb11
	{fnum::zombie_painb12, 114, fnum::zombie_painb13, [] (Ent self) { self.set (&qfields::wad, qstr::empty); }}, // $painb12
	{fnum::zombie_painb13, 115, fnum::zombie_painb14}, // $painb13
	{fnum::zombie_painb14, 116, fnum::zombie_painb15}, // $painb14
	{fnum::zombie_painb15, 117, fnum::zombie_painb16}, // $painb15
	{fnum::zombie_painb16, 118, fnum::zombie_painb17}, // $painb16
	{fnum::zombie_painb17, 119, fnum::zombie_painb18}, // $painb17
	{fnum::zombie_painb18, 120, fnum::zombie_painb19}, // $painb18
	{fnum::zombie_painb19, 121, fnum::zombie_painb20}, // $painb19
	{fnum::zombie_painb20, 122, fnum::zombie_painb21}, // $painb20
	{fnum::zombie_painb21, 123, fnum::zombie_painb22}, // $painb21
	{fnum::zombie_painb22, 124, fnum::zombie_painb23}, // $painb22
	{fnum::zombie_painb23, 125, fnum::zombie_painb24}, // $painb23
	{fnum::zombie_painb24, 126, fnum::zombie_painb25}, // $painb24
	{fnum::zombie_painb25, 127, fnum::zombie_painb26, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $painb25
	{fnum::zombie_painb26, 128, fnum::zombie_painb27}, // $painb26
	{fnum::zombie_painb27, 129, fnum::zombie_painb28}, // $painb27
	{fnum::zombie_painb28, 130, fnum::zombie_run1}, // $painb28

	// orig_mon_zombie.qc:373
	{fnum::zombie_painc1, 131, fnum::zombie_painc2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain1_wav, 1.0f, G->TRUE_); }}, // $painc1
	{fnum::zombie_painc2, 132, fnum::zombie_painc3}, // $painc2
	{fnum::zombie_painc3, 133, fnum::zombie_painc4, [] (Ent self) { qc::ai_pain (self, 3.0f); }}, // $painc3
	{fnum::zombie_painc4, 134, fnum::zombie_painc5, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $painc4
	{fnum::zombie_painc5, 135, fnum::zombie_painc6}, // $painc5
	{fnum::zombie_painc6, 136, fnum::zombie_painc7}, // $painc6
	{fnum::zombie_painc7, 137, fnum::zombie_painc8}, // $painc7
	{fnum::zombie_painc8, 138, fnum::zombie_painc9}, // $painc8
	{fnum::zombie_painc9, 139, fnum::zombie_painc10}, // $painc9
	{fnum::zombie_painc10, 140, fnum::zombie_painc11}, // $painc10
	{fnum::zombie_painc11, 141, fnum::zombie_painc12, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $painc11
	{fnum::zombie_painc12, 142, fnum::zombie_painc13, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $painc12
	{fnum::zombie_painc13, 143, fnum::zombie_painc14}, // $painc13
	{fnum::zombie_painc14, 144, fnum::zombie_painc15}, // $painc14
	{fnum::zombie_painc15, 145, fnum::zombie_painc16}, // $painc15
	{fnum::zombie_painc16, 146, fnum::zombie_painc17}, // $painc16
	{fnum::zombie_painc17, 147, fnum::zombie_painc18}, // $painc17
	{fnum::zombie_painc18, 148, fnum::zombie_run1}, // $painc18

	// orig_mon_zombie.qc:392
	{fnum::zombie_paind1, 149, fnum::zombie_paind2, zombie_paind1_act}, // $paind1
	{fnum::zombie_paind2, 150, fnum::zombie_paind3}, // $paind2
	{fnum::zombie_paind3, 151, fnum::zombie_paind4}, // $paind3
	{fnum::zombie_paind4, 152, fnum::zombie_paind5}, // $paind4
	{fnum::zombie_paind5, 153, fnum::zombie_paind6}, // $paind5
	{fnum::zombie_paind6, 154, fnum::zombie_paind7}, // $paind6
	{fnum::zombie_paind7, 155, fnum::zombie_paind8}, // $paind7
	{fnum::zombie_paind8, 156, fnum::zombie_paind9}, // $paind8
	{fnum::zombie_paind9, 157, fnum::zombie_paind10, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paind9
	{fnum::zombie_paind10, 158, fnum::zombie_paind11}, // $paind10
	{fnum::zombie_paind11, 159, fnum::zombie_paind12}, // $paind11
	{fnum::zombie_paind12, 160, fnum::zombie_paind13}, // $paind12
	{fnum::zombie_paind13, 161, fnum::zombie_run1}, // $paind13

	// orig_mon_zombie.qc:410
	{fnum::mg3_zombie_hang1, 162, fnum::mg3_zombie_hang1}, // $paine1; (Dawn of the Machine's hanging zombie: vr_mg3_bn.qc)

	// orig_mon_zombie.qc:418
	{fnum::zombie_paine1, 162, fnum::zombie_paine2, zombie_paine1_act}, // $paine1
	{fnum::zombie_paine2, 163, fnum::zombie_paine3, [] (Ent self) { qc::ai_pain (self, 8.0f); }}, // $paine2
	{fnum::zombie_paine3, 164, fnum::zombie_paine4, [] (Ent self) { qc::ai_pain (self, 5.0f); }}, // $paine3
	{fnum::zombie_paine4, 165, fnum::zombie_paine5, [] (Ent self) { qc::ai_pain (self, 3.0f); }}, // $paine4
	{fnum::zombie_paine5, 166, fnum::zombie_paine6, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paine5
	{fnum::zombie_paine6, 167, fnum::zombie_paine7, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $paine6
	{fnum::zombie_paine7, 168, fnum::zombie_paine8, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paine7
	{fnum::zombie_paine8, 169, fnum::zombie_paine9, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paine8
	{fnum::zombie_paine9, 170, fnum::zombie_paine10, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $paine9
	{fnum::zombie_paine10, 171, fnum::zombie_paine11, zombie_paine10_act}, // $paine10
	{fnum::zombie_paine11, 172, fnum::zombie_paine12, zombie_paine11_act}, // $paine11
	{fnum::zombie_paine12, 173, fnum::zombie_paine13, zombie_paine12_act}, // $paine12
	{fnum::zombie_paine13, 174, fnum::zombie_paine14}, // $paine13
	{fnum::zombie_paine14, 175, fnum::zombie_paine15}, // $paine14
	{fnum::zombie_paine15, 176, fnum::zombie_paine16}, // $paine15
	{fnum::zombie_paine16, 177, fnum::zombie_paine17}, // $paine16
	{fnum::zombie_paine17, 178, fnum::zombie_paine18}, // $paine17
	{fnum::zombie_paine18, 179, fnum::zombie_paine19}, // $paine18
	{fnum::zombie_paine19, 180, fnum::zombie_paine20}, // $paine19
	{fnum::zombie_paine20, 181, fnum::zombie_paine21}, // $paine20
	{fnum::zombie_paine21, 182, fnum::zombie_paine22}, // $paine21
	{fnum::zombie_paine22, 183, fnum::zombie_paine23}, // $paine22
	{fnum::zombie_paine23, 184, fnum::zombie_paine24}, // $paine23
	{fnum::zombie_paine24, 185, fnum::zombie_paine25}, // $paine24
	{fnum::zombie_paine25, 186, fnum::zombie_paine26, [] (Ent self) { qc::ai_painforward (self, 5.0f); }}, // $paine25
	{fnum::zombie_paine26, 187, fnum::zombie_paine27, [] (Ent self) { qc::ai_painforward (self, 3.0f); }}, // $paine26
	{fnum::zombie_paine27, 188, fnum::zombie_paine28, [] (Ent self) { qc::ai_painforward (self, 1.0f); }}, // $paine27
	{fnum::zombie_paine28, 189, fnum::zombie_paine29, [] (Ent self) { qc::ai_pain (self, 1.0f); }}, // $paine28
	{fnum::zombie_paine29, 190, fnum::zombie_paine30}, // $paine29
	{fnum::zombie_paine30, 191, fnum::zombie_run1}, // $paine30

	// orig_mon_zombie.qc:622
	{fnum::zombie_sleep, 172, fnum::zombie_sleep, [] (Ent) { qc::ai_stand (); }}, // $paine11

	// orig_mon_zombie.qc:639
	{fnum::zombie_escape1, 192, fnum::zombie_escape2, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $cruc_1
	{fnum::zombie_escape2, 193, fnum::zombie_escape3, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $cruc_2
	{fnum::zombie_escape3, 194, fnum::zombie_escape4, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $cruc_3
	{fnum::zombie_escape4, 195, fnum::zombie_escape5, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $cruc_4
	{fnum::zombie_escape5, 196, fnum::zombie_escape6, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $cruc_5
	{fnum::zombie_escape6, 197, fnum::zombie_escape7, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $cruc_6
	{fnum::zombie_escape7, 198, fnum::zombie_escape8, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $cruc_7
	{fnum::zombie_escape8, 199, fnum::zombie_escape9, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $cruc_8
	{fnum::zombie_escape9, 200, fnum::zombie_escape10, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $cruc_9
	{fnum::zombie_escape10, 201, fnum::zombie_escape11, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.150000006f); }}, // $cruc_10
	{fnum::zombie_escape11, 202, fnum::zombie_escape12, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.100000001f); }}, // $cruc_11
	{fnum::zombie_escape12, 203, fnum::zombie_escape13, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.100000001f); }}, // $cruc_12
	{fnum::zombie_escape13, 204, fnum::zombie_escape14, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.100000001f); }}, // $cruc_13
	{fnum::zombie_escape14, 205, fnum::zombie_escape15, zombie_escape14_act}, // $cruc_14
	{fnum::zombie_escape15, 206, fnum::zombie_escape16, zombie_escape15_act}, // $cruc_15
	{fnum::zombie_escape16, 207, fnum::zombie_run1, zombie_escape16_act}, // $cruc_16

	// orig_mon_zombie.qc:691
	{fnum::zombie_lay12, 173, fnum::zombie_paine13, [] (Ent self) { QCPP_VM (); self.set (&qfields::th_pain, G->zombie_pain); }}, // $paine12
	{fnum::zombie_lay, 172, fnum::zombie_lay, zombie_lay_act}, // $paine11
};
// clang-format on
extern const game::FrameTable orig_mon_zombie_frames {frames_orig_mon_zombie, (int)Q_COUNTOF (frames_orig_mon_zombie)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void zombie_lurk ()
{
	float* const qg = qcvm->globals;
	qc::zombie_lurk ();
	QCPP_DONEG ();
}
void ZombieGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::ZombieGrenadeTouch ();
	QCPP_DONEG ();
}
void ZombieFireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::ZombieFireGrenade (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void zombie_missile ()
{
	float* const qg = qcvm->globals;
	qc::zombie_missile ();
	QCPP_DONEG ();
}
void zombie_lie ()
{
	float* const qg = qcvm->globals;
	qc::zombie_lie (game::self ());
	QCPP_DONEG ();
}
void zombie_die ()
{
	float* const qg = qcvm->globals;
	qc::zombie_die (game::self ());
	QCPP_DONEG ();
}
void zombie_fall ()
{
	float* const qg = qcvm->globals;
	qc::zombie_fall (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void zombie_pain ()
{
	float* const qg = qcvm->globals;
	qc::zombie_pain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Zombie_SawDown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Zombie_SawDown (Ent (I (OFS_PARM0)));
}
void VR_Zombie_SawHurt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Zombie_SawHurt (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void zombie_wake ()
{
	float* const qg = qcvm->globals;
	qc::zombie_wake (game::self ());
	QCPP_DONEG ();
}
void zombie_escape ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape (game::self ());
	QCPP_DONEG ();
}
void zombie_lay12_pain ()
{
	float* const qg = qcvm->globals;
	qc::zombie_lay12_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void monster_zombie_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_zombie_precache ();
	QCPP_DONEG ();
}
void monster_zombie ()
{
	float* const qg = qcvm->globals;
	qc::monster_zombie ();
	QCPP_DONEG ();
}
} // namespace qct
