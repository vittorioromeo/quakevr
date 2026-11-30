// ad_ai_projectiles.cpp -- the game code of QuakeC's ad/ad_ai_projectiles.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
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
constexpr int oldorigin = 13;
constexpr int lip = 528;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int dmg = 518;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int weapon = 50;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int touch = 42;
constexpr int waitmin = 537;
constexpr int delay = 512;
constexpr int count = 527;
constexpr int speed = 470;
constexpr int mdl = 496;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int avelocity = 22;
constexpr int ad_pain_finished = 3035;
constexpr int pos1 = 530;
constexpr int ad_classproj = 3229;
constexpr int ad_attack_speed = 3422;
constexpr int effects = 32;
constexpr int ad_attack_finished = 3034;
constexpr int ad_poisonous = 3098;
constexpr int angles_y = 20;
constexpr int ad_traileffectnum = 3660;
constexpr int flags = 76;
constexpr int volume = 540;
constexpr int ad_projeffect = 3230;
constexpr int ad_finaldest = 3068;
constexpr int ad_attack_ricochet = 3449;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int finalangle = 524;
constexpr int ltime = 7;
constexpr int ad_bodyfadeaway = 3132;
constexpr int enemy = 75;
constexpr int ad_attack_lifetime = 3426;
constexpr int pos1_z = 532;
constexpr int ad_dpp_name = 3714;
constexpr int ad_no_trackondeath = 3104;
constexpr int ad_attack_track = 3412;
constexpr int ad_oldenemy = 3030;
constexpr int v_angle = 70;
constexpr int origin = 10;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib1frame = 3791;
constexpr int height = 536;
constexpr int noise = 101;
constexpr int ad_attack_instant = 3445;
constexpr int ad_attack_disabled = 3419;
constexpr int ad_attack_origin = 3415;
constexpr int ad_attack_steering = 3452;
constexpr int ad_attack_maxspeed = 3423;
constexpr int ad_th_updmissile = 3392;
constexpr int ad_attack_rage = 3440;
constexpr int ad_attack_angle = 3442;
constexpr int ad_part_qctrail = 3721;
constexpr int ad_part_style = 3709;
constexpr int ad_part_trstyle = 3722;
constexpr int ad_attack_offset = 3428;
constexpr int noise1 = 102;
constexpr int ad_part_exitpuff = 3740;
constexpr int ad_part_secfunc = 3736;
constexpr int ad_part_sectimer = 3735;
constexpr int state = 529;
constexpr int ad_gib1sound = 3794;
constexpr int max_health = 79;
constexpr int ad_gibtype = 3819;
constexpr int ad_gibpartstyle = 3830;
constexpr int ad_gib1dmg = 3821;
constexpr int ad_gib1exp = 3822;
constexpr int ad_activate = 3200;
constexpr int mangle = 497;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bbmins = 3203;
constexpr int ad_attack_elev = 3400;
} // namespace fld
namespace qb
{
constexpr int particle = 42;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int vectoangles = 44;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int particleeffectnum = 9676;
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int pointparticles = 9677;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_projectiles.qc:58
void ad_Particle_Bullet ()
{
	QCPP_ENTERF(10230, 3);
	float t0;
	glm::vec3 v0;
	// if (self.waitmin > time) return;
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.delay < time) ad_entity_remove(self, 1);
	if (E(G->self)->delay < G->time)
	{
		qc::ad_entity_remove(G->self, 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5) {
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// self.oldorigin = ad_crandom() * '1 1 1';
		v0 = qc::ad_crandom() * glm::vec3(1.0f, 1.0f, 1.0f);
		QSETV3(G->self, fld::oldorigin, 474538, v0);
		// if (random() < 0.8) self.lip = rint(random()*4);
		t0 = qbi::random() < 0.800000012f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
			QSETF(G->self, fld::lip, 474546, F(OFS_RETURN));
			// else self.lip = 112 + rint(random()*4);
		}
		else
		{
			t0 = 112.0f + qbi::rint(qbi::random() * 4.0f);
			QSETF(G->self, fld::lip, 474553, t0);
			// particle (self.origin, self.oldorigin, self.lip, 1 + rint(random()*2));
		}
		t0 = 1.0f + qbi::rint(qbi::random() * 2.0f);
		QBUILTIN(qb::particle, E(G->self)->origin, E(G->self)->oldorigin, E(G->self)->lip, t0);
	}
	// self.think = ad_Particle_Bullet;
	QSETI(G->self, fld::think, 474564, G->ad_Particle_Bullet);
	// self.nextthink = time + self.speed;
	QSETF(G->self, fld::nextthink, 474568, G->time + E(G->self)->speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:76
void ad_Touch_Bullet ()
{
	QCPP_ENTERF(10231, 3);
	float t0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t0))
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin > time) return;   // bullet touch has been disabled
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// VR_AD_PelletPrepare(self);
	qc::VR_AD_PelletPrepare(G->self);
	// ad_entity_remove(self, 1);      // Setup bullet for removal
	qc::ad_entity_remove(G->self, 1.0f);
	// if (other.takedamage) {
	if (E(G->other)->takedamage != 0.0f)
	{
		// if (self.ad_classtype == ad_CT_PROJ_TRACEPART) self.dmg = 0;
		if (E(G->self)->ad_classtype == G->ad_CT_PROJ_TRACEPART)
		{
			QSETF(G->self, fld::dmg, 474606, 0.0f);
			// else if (self.ad_classtype == ad_CT_PROJ_TRACE) self.dmg = 0;
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_TRACE)
		{
			QSETF(G->self, fld::dmg, 474612, 0.0f);
			// else self.dmg = ad_DAMAGE_PSHELL * VR_AD_PelletDamage(self);
		}
		else
		{
			F(OFS_RETURN) = qc::VR_AD_PelletDamage(G->self);
			QSETF(G->self, fld::dmg, 474618, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ * F(OFS_RETURN));
			// if (ad_ai_immunebreakable(self.owner, other)) {
		}
		t0 = qc::ad_ai_immunebreakable(QI(QF(E(G->self)->owner)), G->other) != 0.0f;
		if (QI(t0))
		{
			// self.dmg = 0;
			QSETF(G->self, fld::dmg, 474625, 0.0f);
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
			qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			// else if (other.ad_resist_shells != 0) {
		}
		else if (E(G->other)->ad_resist_shells != 0.0f)
		{
			// self.dmg = ad_Resist_Damage(other, ad_IT_SHELLS, self.dmg);
			F(OFS_RETURN) = qc::ad_Resist_Damage(G->other, G->QVR_VRBITS0_MAINHAND_RELOADING_, E(G->self)->dmg);
			QSETF(G->self, fld::dmg, 474650, F(OFS_RETURN));
			// ad_Resist_Shells(other, self.origin, self.velocity, self.dmg);
			qc::ad_Resist_Shells(G->other, E(G->self)->origin, E(G->self)->velocity, E(G->self)->dmg);
			// else {
			// if (other.flags & ad_FL_MONSTER) ad_spawn_touchblood (self, other, self.dmg*2);
		}
		else if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			qc::ad_spawn_touchblood(G->self, G->other, E(G->self)->dmg * 2.0f);
			// else ad_spawn_touchblood (self, other, self.dmg);
		}
		else
		{
			qc::ad_spawn_touchblood(G->self, G->other, E(G->self)->dmg);
			// if (self.dmg > 0) VR_AD_PelletHit(other, self, self.dmg);
		}
		if (!(E(G->self)->dmg > 0.0f)) goto s474735;
		qc::VR_AD_PelletHit(G->other, G->self, E(G->self)->dmg);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_PROJ_TRACE) {
	if (E(G->self)->ad_classtype == G->ad_CT_PROJ_TRACE)
	{
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 474685, F(OFS_RETURN));
		// if (self.lip < 0.5) sound(self, ad_CHAN_VOICE, "weapons/tink1.wav", random()*0.5, ad_ATTN_LOW);
		if (E(G->self)->lip < 0.5f)
		{
			t0 = qbi::random() * 0.5f;
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54603, "weapons/tink1.wav"), t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else if (self.lip < 0.7) sound(self, ad_CHAN_VOICE, "weapons/ric2.wav", random()*0.5, ad_ATTN_LOW);
			goto s474735;
		}
		if (E(G->self)->lip < 0.699999988f)
		{
			t0 = qbi::random() * 0.5f;
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56972, "weapons/ric2.wav"), t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else sound(self, ad_CHAN_VOICE, "weapons/ric3.wav", random()*0.5, ad_ATTN_LOW);
			goto s474735;
		}
		t0 = qbi::random() * 0.5f;
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56973, "weapons/ric3.wav"), t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
	qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// };
s474735:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:153
void ad_Launch_Bullet (glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_ENTERF(10232, 3);
	float t1;
	int t0;
	// ad_proj_speed = VR_AD_PelletSpeed(self, ad_proj_speed);
	ad_proj_speed = qc::VR_AD_PelletSpeed(G->self, ad_proj_speed);
	// ad_newmis = spawn();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.owner = self;
	QSETI(G->ad_newmis, fld::owner, 474742, G->self);
	// ad_newmis.classname = "proj_bullet"; // obj name, not really used anymore
	QSETI(G->ad_newmis, fld::classname, 474744, QSTR(67631, "proj_bullet"));
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	QSETF(G->ad_newmis, fld::ad_classtype, 474746, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJSHELLS; // Ammo type
	QSETF(G->ad_newmis, fld::ad_classgroup, 474748, G->ad_PARTICLE_STYLE_PENT);
	// if (self.ad_moditems & ad_IT_UPGRADE_SSG || self.super_damage_finished > 0)
	t0 = QI((float)((int)E(G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_));
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->self)->super_damage_finished > 0.0f;
	}
	if (QF(t0) || t1)
	{
		// ad_newmis.weapon = ad_TRUE;
		QSETF(G->ad_newmis, fld::weapon, 474758, G->TRUE_);
	}
	// if (self.ad_classtype == ad_CT_PLAYER) {
	if (E(G->self)->ad_classtype == G->AID_PLASMA_)
	{
		// if (ad_playerprojsize == 0)
		if (G->ad_playerprojsize == 0.0f)
		{
			// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Large collision
			QSETF(G->ad_newmis, fld::movetype, 474765, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLY;  // Small collision
		}
		else
		{
			QSETF(G->ad_newmis, fld::movetype, 474768, G->AID_LAVA_NAILS_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Default = large collision
		}
	}
	else
	{
		QSETF(G->ad_newmis, fld::movetype, 474771, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// ad_newmis.solid = ad_SOLID_BBOX;
	}
	QSETF(G->ad_newmis, fld::solid, 474773, G->VR_ATT_DAGGER_);
	// ad_newmis.touch = ad_Touch_Bullet;     // touch function
	QSETI(G->ad_newmis, fld::touch, 474775, G->ad_Touch_Bullet);
	// ad_newmis.waitmin = 0;        // Touch function active
	QSETF(G->ad_newmis, fld::waitmin, 474777, 0.0f);
	// if (ad_proj_type == ad_CT_PROJ_TRACE || ad_proj_type == ad_CT_PROJ_TRACEPART) {
	if ((ad_proj_type == G->ad_CT_PROJ_TRACE) || (ad_proj_type == G->ad_CT_PROJ_TRACEPART))
	{
		// ad_newmis.delay = time + ad_LIFE_SHELLS;   // Maximum life time
		QSETF(G->ad_newmis, fld::delay, 474784, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// if (self.weapon & ad_IT_SUPER_SHOTGUN) ad_newmis.count = 1;
		if ((float)((int)E(G->self)->weapon & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETF(G->ad_newmis, fld::count, 474790, 1.0f);
			// else ad_newmis.count = 1 + rint(random()*2); // Default particles for SG
		}
		else
		{
			t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
			QSETF(G->ad_newmis, fld::count, 474797, QF(t0));
			// ad_newmis.speed = 0.02;      // Next function interval (very high tick)
		}
		QSETF(G->ad_newmis, fld::speed, 474799, 0.0199999996f);
		// ad_newmis.think = ad_Particle_Bullet;    // Particle trail
		QSETI(G->ad_newmis, fld::think, 474801, G->ad_Particle_Bullet);
		// ad_newmis.nextthink = time + ad_newmis.speed;
		QSETF(G->ad_newmis, fld::nextthink, 474805, G->time + E(G->ad_newmis)->speed);
		// else {
		// ad_newmis.think = ad_SUB_Remove;
	}
	else
	{
		QSETI(G->ad_newmis, fld::think, 474808, G->ad_SUB_Remove);
		// ad_newmis.nextthink = time + ad_LIFE_SHELLS; // Stop projectile going forever
		QSETF(G->ad_newmis, fld::nextthink, 474811, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// ad_newmis.mdl = ad_MODEL_PROJ_DIAM2;
	}
	QSETI(G->ad_newmis, fld::mdl, 474813, G->ad_MODEL_PROJ_DIAM2);
	// setmodel(ad_newmis, ad_newmis.mdl);    // Diamond model
	QBUILTIN(qb::setmodel, G->ad_newmis, QF(E(G->ad_newmis)->mdl));
	// ad_newmis.frame = random()*15;     // Full range of sizes
	t0 = QI(qbi::random() * 15.0f);
	QSETF(G->ad_newmis, fld::frame, 474820, QF(t0));
	// ad_newmis.skin = 16 + random()*7;    // Bright colours
	t0 = QI(qbi::random() * 7.0f);
	QSETF(G->ad_newmis, fld::skin, 474825, 16.0f + QF(t0));
	// ad_newmis.velocity = ad_dir * ad_proj_speed;   // Constant speed multiplier
	QSETV3(G->ad_newmis, fld::velocity, 474828, ad_dir * ad_proj_speed);
	// ad_newmis.angles = vectoangles(ad_dir);   // Create direction angle
	QBUILTIN(qb::vectoangles, ad_dir);
	QSETV3(G->ad_newmis, fld::angles, 474832, QV(OFS_RETURN));
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN); // Zero size
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);     // Move to starting position
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// ad_newmis.avelocity = ad_vecrand(100,200,ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
	QSETV3(G->ad_newmis, fld::avelocity, 474845, QV(OFS_RETURN));
	// VR_AD_PelletLaunch(ad_newmis);
	qc::VR_AD_PelletLaunch(G->ad_newmis);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:212
void ad_Launch_Shells (float ad_bullet_count, glm::vec3 ad_bullet_spread, float ad_bullet_type)
{
	QCPP_ENTERF(10233, 4);
	float ad_bullet_speed, ad_var_speed, t0;
	glm::vec3 ad_src_origin, ad_bullet_dir, ad_spread_dir, v0;
	// if (self.flags & ad_FL_CLIENT) {
	if ((float)((int)E(G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// makevectors(self.v_angle);
		QBUILTIN(qb::makevectors, E(G->self)->v_angle);
		// ad_src_origin = self.origin + ad_attack_vector('10 0 8');
		v0 = E(G->self)->origin;
		ad_src_origin = v0 + qc::ad_attack_vector(glm::vec3(10.0f, 0.0f, 8.0f));
		// if (ad_bullet_type == ad_CT_PROJ_SG) ad_bullet_speed = ad_SPEED_PLAYERSG;
		if (ad_bullet_type == G->ad_CT_PROJ_SG)
		{
			ad_bullet_speed = G->VR_LEAN_RANGE_;
			// else ad_bullet_speed = ad_SPEED_PLAYERSSG;
		}
		else
		{
			ad_bullet_speed = G->CHARMED_RADIUS_;
			// if (ad_autoaim_cvar < 1) ad_bullet_dir = aim(self, ad_SPEED_PLAYAIM);
		}
		if (G->ad_autoaim_cvar < 1.0f)
		{
			ad_bullet_dir = qc::aim(G->self, G->ad_SPEED_PLAYAIM);
			// else ad_bullet_dir = normalize(v_forward * ad_bullet_speed);
		}
		else
		{
			ad_bullet_dir = qbi::normalize(G->v_forward * ad_bullet_speed);
			// else {
			// makevectors(self.angles);
		}
	}
	else
	{
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// ad_src_origin = self.origin + ad_attack_vector(self.ad_attack_offset);
		v0 = E(G->self)->origin;
		ad_src_origin = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
		// ad_bullet_speed = ad_SPEED_MONSG + (ad_skill*ad_SPEED_MONSGMULT);
		ad_bullet_speed = G->ad_DEF_GRAVITY + (G->ad_skill * G->MIN_CHARMER_DISTANCE_);
		// ad_bullet_dir = self.enemy.origin - self.enemy.velocity*0.2;
		v0 = E(E(G->self)->enemy)->origin;
		ad_bullet_dir = v0 - (E(E(G->self)->enemy)->velocity * 0.200000003f);
		// ad_bullet_dir = normalize (ad_bullet_dir - self.origin);
		ad_bullet_dir = qbi::normalize(ad_bullet_dir - E(G->self)->origin);
		// ad_bullet_dir = VR_AimCone_Bend(ad_bullet_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
		ad_bullet_dir = qc::VR_AimCone_Bend(ad_bullet_dir, G->TRUE_);
		// ad_Launch_Bullet(ad_src_origin, ad_bullet_dir, ad_CT_PROJ_TRACE, ad_bullet_speed);
	}
	qc::ad_Launch_Bullet(ad_src_origin, ad_bullet_dir, G->ad_CT_PROJ_TRACE, ad_bullet_speed);
	// while (ad_bullet_count > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_bullet_count > 0.0f)) break;
		// ad_var_speed = ad_crandom()*10 + ad_bullet_speed;  // Slight speed variance
		t0 = qc::ad_crandom() * 10.0f;
		ad_var_speed = t0 + ad_bullet_speed;
		// ad_spread_dir = ad_bullet_dir + (ad_crandom()*ad_bullet_spread_x) * v_right + (ad_crandom()*ad_bullet_spread_y) * v_up;
		t0 = qc::ad_crandom() * ad_bullet_spread.x;
		v0 = ad_bullet_dir + (t0 * G->v_right);
		t0 = qc::ad_crandom() * ad_bullet_spread.y;
		ad_spread_dir = v0 + (t0 * G->v_up);
		// ad_Launch_Bullet(ad_src_origin, ad_spread_dir, ad_bullet_type, ad_var_speed);
		qc::ad_Launch_Bullet(ad_src_origin, ad_spread_dir, ad_bullet_type, ad_var_speed);
		// ad_bullet_count = ad_bullet_count - 1;
		ad_bullet_count = ad_bullet_count - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:264
void ad_Particle_Plasma ()
{
	QCPP_ENTERF(10234, 3);
	float t0;
	glm::vec3 v0;
	// if (self.waitmin > time) return;
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished < time) {ad_entity_remove(self, 0.1); return;}
	if (E(G->self)->ad_attack_finished < G->time)
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5 && !ad_ext_dppart) {
	t0 = qbi::random() < 0.5f;
	if (t0 && (!G->ad_ext_dppart))
	{
		// self.oldorigin = ad_crandom() * '1 1 1';
		v0 = qc::ad_crandom() * glm::vec3(1.0f, 1.0f, 1.0f);
		QSETV3(G->self, fld::oldorigin, 474942, v0);
		// if (self.ad_poisonous) self.lip = 56 + rint(random()*8);
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			t0 = 56.0f + qbi::rint(qbi::random() * 8.0f);
			QSETF(G->self, fld::lip, 474951, t0);
			// else self.lip = 40 + rint(random()*8);
		}
		else
		{
			t0 = 40.0f + qbi::rint(qbi::random() * 8.0f);
			QSETF(G->self, fld::lip, 474958, t0);
			// particle (self.origin, self.oldorigin, self.lip, 4 + rint(random()*4));
		}
		t0 = 4.0f + qbi::rint(qbi::random() * 4.0f);
		QBUILTIN(qb::particle, E(G->self)->origin, E(G->self)->oldorigin, E(G->self)->lip, t0);
		// if (self.ad_poisonous) self.lip = 182 + rint(random()*8);
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			t0 = 182.0f + qbi::rint(qbi::random() * 8.0f);
			QSETF(G->self, fld::lip, 474976, t0);
			// else self.lip = 198 + rint(random()*4);
		}
		else
		{
			t0 = 198.0f + qbi::rint(qbi::random() * 4.0f);
			QSETF(G->self, fld::lip, 474983, t0);
			// particle (self.origin, self.oldorigin, self.lip, 2 + rint(random()*2));
		}
		t0 = 2.0f + qbi::rint(qbi::random() * 2.0f);
		QBUILTIN(qb::particle, E(G->self)->origin, E(G->self)->oldorigin, E(G->self)->lip, t0);
	}
	// if (self.ad_classproj == ad_CT_PLAYER) {
	if (E(G->self)->ad_classproj == G->AID_PLASMA_)
	{
		// if (self.ad_pain_finished < time) {
		if (E(G->self)->ad_pain_finished < G->time)
		{
			// self.frame = self.frame + 1;
			QSETF(G->self, fld::frame, 475002, E(G->self)->frame + 1.0f);
			// if (self.frame < 6) self.ad_pain_finished = time + 0.1;
			if (E(G->self)->frame < 6.0f)
			{
				QSETF(G->self, fld::ad_pain_finished, 475008, G->time + 0.100000001f);
				// else self.frame = 6;
			}
			else
			{
				QSETF(G->self, fld::frame, 475011, 6.0f);
				// self.think = ad_Particle_Plasma;
			}
		}
	}
	QSETI(G->self, fld::think, 475013, G->ad_Particle_Plasma);
	// self.nextthink = time + self.speed;
	QSETF(G->self, fld::nextthink, 475017, G->time + E(G->self)->speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:298
void ad_Touch_PlasmaProjectile ()
{
	QCPP_ENTERF(10235, 3);
	float t1;
	int ad_tself;
	glm::vec3 ad_org, ad_vec, ad_dir;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t1 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t1))
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin > time) return;   // plasma touch has been disabled
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// VR_Proj_Begin(QVR_PROJ_LASER, 0); // Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin(G->VR_ATT_DAGGER_, 0.0f);
	// if (VR_ADGun_IsElectric(self)) VR_ADGun_BoltFx(self.origin, self.velocity, ad_TRUE);
	t1 = qc::VR_ADGun_IsElectric(G->self) != 0.0f;
	if (QI(t1))
	{
		qc::VR_ADGun_BoltFx(E(G->self)->origin, E(G->self)->velocity, G->TRUE_);
	}
	// if (self.ad_classproj == ad_CT_PLAYER) self.pos1 = ad_map_plasmagundmg;
	if (E(G->self)->ad_classproj == G->AID_PLASMA_)
	{
		QSETV3(G->self, fld::pos1, 475058, G->ad_map_plasmagundmg);
		// else if (self.ad_classproj == ad_CT_REFLECTLIGHT) self.pos1 = ad_DAMAGE_PGREFLECT;
	}
	else if (E(G->self)->ad_classproj == G->ad_CT_REFLECTLIGHT)
	{
		QSETV3(G->self, fld::pos1, 475064, G->ad_DAMAGE_PGREFLECT);
		// else if (self.ad_classproj == ad_CT_REFLECTPLASMA) self.pos1 = ad_DAMAGE_PGREFLECT;
	}
	else if (E(G->self)->ad_classproj == G->ad_CT_REFLECTPLASMA)
	{
		QSETV3(G->self, fld::pos1, 475070, G->ad_DAMAGE_PGREFLECT);
		// else if (self.ad_classproj == ad_CT_SUMMONLIGHT) self.pos1 = ad_DAMAGE_PGSUMMON;
	}
	else if (E(G->self)->ad_classproj == G->ad_CT_SUMMONLIGHT)
	{
		QSETV3(G->self, fld::pos1, 475076, G->ad_DAMAGE_PGSUMMON);
		// else if (self.ad_classproj == ad_CT_MONMINOTAUR) self.pos1 = ad_DAMAGE_PGMINOTAUR;
	}
	else if (E(G->self)->ad_classproj == G->ad_CT_MONMINOTAUR)
	{
		QSETV3(G->self, fld::pos1, 475082, G->ad_DAMAGE_PGMINOTAUR);
		// else if (self.ad_classproj == ad_CT_MONGAUNT) self.pos1 = ad_DAMAGE_PGGAUNT;
	}
	else if (E(G->self)->ad_classproj == G->ad_CT_MONGAUNT)
	{
		QSETV3(G->self, fld::pos1, 475088, G->ad_DAMAGE_PGMINOTAUR);
		// else if (self.ad_classproj == ad_CT_MONTURRETB) self.pos1 = ad_DAMAGE_PGTURRETB;
	}
	else if (E(G->self)->ad_classproj == G->GH_BRAKE_)
	{
		QSETV3(G->self, fld::pos1, 475094, G->ad_DAMAGE_PGMINOTAUR);
		// else if (self.ad_classproj == ad_CT_MONFLOYD) self.pos1 = ad_DAMAGE_PGFLOYD;
	}
	else if (E(G->self)->ad_classproj == G->ad_CT_MONFLOYD)
	{
		QSETV3(G->self, fld::pos1, 475100, G->ad_DAMAGE_PGREFLECT);
		// else if (self.ad_classproj == ad_CT_MONDEFLECTOR) self.pos1 = ad_DAMAGE_PGDEFLECT;
	}
	else if (E(G->self)->ad_classproj == G->ad_CT_MONDEFLECTOR)
	{
		QSETV3(G->self, fld::pos1, 475106, G->ad_DAMAGE_PGREFLECT);
		// else self.pos1 = ad_DAMAGE_PLASMA;
	}
	else
	{
		QSETV3(G->self, fld::pos1, 475109, G->ad_DAMAGE_PLASMA);
		// if (ad_ai_immunebreakable(self.owner, other)) self.pos1 = '0 0 0';
	}
	t1 = qc::ad_ai_immunebreakable(QI(QF(E(G->self)->owner)), G->other) != 0.0f;
	if (QI(t1))
	{
		QSETV3(G->self, fld::pos1, 475116, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// self.dmg = self.pos1_x + random()*self.pos1_y;
	t1 = E(G->self)->pos1.x;
	F(OFS_RETURN) = qbi::random();
	t1 = t1 + (F(OFS_RETURN) * E(G->self)->pos1.y);
	QSETF(G->self, fld::dmg, 475123, t1);
	// if (self.pos1_z > 0)
	if (E(G->self)->pos1.z > 0.0f)
	{
		// ad_T_RadiusDamage (self, self.owner, self.pos1_z, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), E(G->self)->pos1.z, G->world, G->FL_CLIENT_);
	}
	// if (other.takedamage) {
	if (E(G->other)->takedamage != 0.0f)
	{
		// if (ad_ai_immunebreakable(self.owner, other)) {
		t1 = qc::ad_ai_immunebreakable(QI(QF(E(G->self)->owner)), G->other) != 0.0f;
		if (QI(t1))
		{
			// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.origin, ad_SOUND_PLASMA_HIT);
			qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, E(G->self)->origin, G->ad_SOUND_PLASMA_HIT);
			// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
			// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
			t1 = qbi::random() < 0.5f;
			if (QI(t1))
			{
				qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 250.0f);
			}
			// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
			t1 = qbi::random() < 0.5f;
			if (QI(t1))
			{
				qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 300.0f, 50.0f, 150.0f);
			}
			// else if (other.ad_resist_cells != 0) {
		}
		else if (E(G->other)->ad_resist_cells != 0.0f)
		{
			// self.dmg = ad_Resist_Damage(other, ad_IT_CELLS, self.dmg);
			F(OFS_RETURN) = qc::ad_Resist_Damage(G->other, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, E(G->self)->dmg);
			QSETF(G->self, fld::dmg, 475175, F(OFS_RETURN));
			// ad_Resist_Plasma(other, self.origin);
			qc::ad_Resist_Plasma(G->other, E(G->self)->origin);
			// else {
			// if (other.flags & ad_FL_MONSTER) ad_spawn_touchblood (self, other, self.dmg*2);
		}
		else
		{
			if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				qc::ad_spawn_touchblood(G->self, G->other, E(G->self)->dmg * 2.0f);
				// else ad_spawn_touchblood (self, other, self.dmg);
			}
			else
			{
				qc::ad_spawn_touchblood(G->self, G->other, E(G->self)->dmg);
				// if (self.ad_poisonous) self.lip = ad_EXPLODE_POISON_SMALL;
			}
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				QSETF(G->self, fld::lip, 475199, G->MGP_POISE_);
				// else {
				// if (random() < 0.3) self.lip = ad_EXPLODE_PLASMA_SMALL;
			}
			else
			{
				t1 = qbi::random() < 0.300000012f;
				if (QI(t1))
				{
					QSETF(G->self, fld::lip, 475205, G->IID_WETSUIT_);
					// else self.lip = ad_EXPLODE_ELECT_SMALL;
				}
				else
				{
					QSETF(G->self, fld::lip, 475208, G->IID_LAVA_SUPER_NAILGUN_);
					// ad_SpawnExplosion(self.lip, self.origin, ad_SOUND_PLASMA_HIT);
				}
			}
			qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->origin, G->ad_SOUND_PLASMA_HIT);
			// if (other.ad_classgroup == ad_CG_ZOMBIE) self.dmg = ad_DAMAGE_ZOMBIECLASS;
		}
		if (E(G->other)->ad_classgroup == G->ad_CG_ZOMBIE)
		{
			QSETF(G->self, fld::dmg, 475217, G->TOOCLOSE_CHARMER_DISTANCE_);
		}
		// ad_tself = other; ad_org = self.origin; ad_dir = normalize(self.velocity); ad_vec_x = other.health > 0;
		ad_tself = G->other;
		ad_org = E(G->self)->origin;
		ad_dir = qbi::normalize(E(G->self)->velocity);
		ad_vec.x = E(G->other)->health > 0.0f;
		// if (self.dmg > 0) ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
		if (E(G->self)->dmg > 0.0f)
		{
			qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->TRUE_);
		}
		// if (VR_ADGun_IsElectric(self)) VR_ADGun_BoltShock(ad_tself, ad_vec_x, ad_org, ad_dir);
		t1 = qc::VR_ADGun_IsElectric(G->self) != 0.0f;
		if (QI(t1))
		{
			qc::VR_ADGun_BoltShock(ad_tself, ad_vec.x, ad_org, ad_dir);
		}
		// else {
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
		qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		// if (self.ad_poisonous) WriteByte (ad_MSG_BROADCAST, 51);
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			qc::WriteByte(G->cVR_OffHand, 51.0f);
			// else WriteByte (ad_MSG_BROADCAST, 35);
		}
		else
		{
			qc::WriteByte(G->cVR_OffHand, 35.0f);
			// WriteByte (ad_MSG_BROADCAST, 8);
		}
		qc::WriteByte(G->cVR_OffHand, 8.0f);
		// if (self.ad_poisonous) self.lip = ad_EXPLODE_POISON_SMALL;
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			QSETF(G->self, fld::lip, 475276, G->MGP_POISE_);
			// else self.lip = ad_EXPLODE_ELECT_SMALL;
		}
		else
		{
			QSETF(G->self, fld::lip, 475279, G->IID_LAVA_SUPER_NAILGUN_);
			// ad_SpawnExplosion(self.lip, self.origin, ad_SOUND_PLASMA_HIT);
		}
		qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->origin, G->ad_SOUND_PLASMA_HIT);
		// if (self.ad_classproj == ad_CT_PLAYER && other.ad_reflectplasma) {
	}
	if ((E(G->self)->ad_classproj == G->AID_PLASMA_) && E(G->other)->ad_reflectplasma)
	{
		// ad_org = self.origin;
		ad_org = E(G->self)->origin;
		// if (random() < 0.2 && self.owner)
		t1 = qbi::random() < 0.200000003f;
		if (t1 && QF(E(G->self)->owner))
		{
			// ad_dir = normalize(self.owner.origin - ad_org);
			ad_dir = qbi::normalize(E(E(G->self)->owner)->origin - ad_org);
			// else {
			// ad_vec = ad_org + ad_vecrand(0,1000,1);
		}
		else
		{
			ad_vec = ad_org + qc::ad_vecrand(0.0f, 1000.0f, 1.0f);
			// ad_dir = normalize(ad_vec - ad_org);
			ad_dir = qbi::normalize(ad_vec - ad_org);
			// ad_tself = self; self = other;
		}
		ad_tself = G->self;
		G->self = G->other;
		// ad_launch_plasma(ad_org, ad_dir, ad_CT_REFLECTPLASMA, ad_SPEED_REFLECTION);
		qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_REFLECTPLASMA, G->VR_TRAILER_CLEAN_RADIUS_);
		// self = ad_tself;
		G->self = ad_tself;
	}
	// ad_entity_remove(self, 1);
	qc::ad_entity_remove(G->self, 1.0f);
	// VR_Proj_End();
	qc::VR_Proj_End();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:419
void ad_launch_plasma (glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_ENTERF(10236, 3);
	int t0;
	glm::vec3 v0;
	// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend(ad_dir, G->TRUE_);
	// ad_newmis = spawn ();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.owner = self;
	QSETI(G->ad_newmis, fld::owner, 475329, G->self);
	// ad_newmis.classname = "proj_plasma"; // obj name, not really used anymore
	QSETI(G->ad_newmis, fld::classname, 475331, QSTR(67635, "proj_plasma"));
	// ad_newmis.ad_classtype = ad_CT_PROJ_PLASMA; // Class type number, quick identity
	QSETF(G->ad_newmis, fld::ad_classtype, 475333, G->ad_CT_PROJ_PLASMA);
	// ad_newmis.ad_classgroup = ad_CG_PROJCELLS; // Ammo type
	QSETF(G->ad_newmis, fld::ad_classgroup, 475335, G->ad_PARTICLE_STYLE_QUAD);
	// ad_newmis.ad_classproj = ad_proj_type;  // Monster type number
	QSETF(G->ad_newmis, fld::ad_classproj, 475337, ad_proj_type);
	// ad_newmis.ad_attack_speed = ad_proj_speed; // Save for later
	QSETF(G->ad_newmis, fld::ad_attack_speed, 475339, ad_proj_speed);
	// if (ad_proj_type == ad_CT_PLAYER) {
	if (ad_proj_type == G->AID_PLASMA_)
	{
		// if (ad_playerprojsize == 0)
		if (G->ad_playerprojsize == 0.0f)
		{
			// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Large collision
			QSETF(G->ad_newmis, fld::movetype, 475345, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLY;  // Small collision
		}
		else
		{
			QSETF(G->ad_newmis, fld::movetype, 475348, G->AID_LAVA_NAILS_);
			// else {
			// ad_newmis.movetype = ad_MOVETYPE_FLY;
		}
	}
	else
	{
		QSETF(G->ad_newmis, fld::movetype, 475351, G->AID_LAVA_NAILS_);
		// if (ad_proj_type != ad_CT_MONGAUNT && ad_proj_type != ad_CT_MONMINOTAUR && ad_proj_type != ad_CT_MONDPRINCE)
		t0 = QI((ad_proj_type != G->ad_CT_MONGAUNT) && (ad_proj_type != G->ad_CT_MONMINOTAUR));
		if (QF(t0) && (ad_proj_type != G->ad_CT_MONDPRINCE))
		{
			// ad_newmis.effects = ad_EF_DIMLIGHT;
			QSETF(G->ad_newmis, fld::effects, 475359, G->FL_CLIENT_);
		}
		// ad_newmis.solid = ad_SOLID_BBOX; VR_Proj_Mark(ad_newmis); // Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	QSETF(G->ad_newmis, fld::solid, 475361, G->VR_ATT_DAGGER_);
	qc::VR_Proj_Mark(G->ad_newmis);
	// ad_newmis.touch = ad_Touch_PlasmaProjectile;
	QSETI(G->ad_newmis, fld::touch, 475365, G->ad_Touch_PlasmaProjectile);
	// ad_newmis.ad_attack_finished = time + ad_LIFE_PROJECTILE;
	QSETF(G->ad_newmis, fld::ad_attack_finished, 475368, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous;
	QSETF(G->ad_newmis, fld::ad_poisonous, 475372, E(E(G->ad_newmis)->owner)->ad_poisonous);
	// if (ad_proj_type == ad_CT_MONARMYPLASMA) {
	if (ad_proj_type == G->ad_CT_MONARMYPLASMA)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMAGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMA);
			// else if (ad_proj_type == ad_CT_MONELIMATOR) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONELIMATOR)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMAGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMA);
			// else if (ad_proj_type == ad_CT_MONCENTURION) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONCENTURION)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMAGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMA);
			// else if (ad_proj_type == ad_CT_MONGAUNT) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONGAUNT)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_GAPLASMAGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GAPLASMAGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_GAPLASMA);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GAPLASMA);
			// else if (ad_proj_type == ad_CT_MONDEFLECTOR) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONDEFLECTOR)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMAGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMA);
			// else if (ad_proj_type == ad_CT_MONEEL) {
		}
	}
	else if (ad_proj_type == G->ad_CT_MONEEL)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMAGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMAGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMA);
			// else if (ad_proj_type == ad_CT_MONSEEKER) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
		}
	}
	else if (ad_proj_type == G->ad_CT_MONSEEKER)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMA);
		// else if (ad_proj_type == ad_CT_MONMAMMOTH) setmodel (ad_newmis, ad_MODEL_PROJ_PLASMA);
	}
	else if (ad_proj_type == G->ad_CT_MONMAMMOTH)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PLASMA);
		// else if (ad_proj_type == ad_CT_MONTURRETB) setmodel (ad_newmis, ad_MODEL_PROJ_LASERBLUE);
	}
	else if (ad_proj_type == G->GH_BRAKE_)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LASERBLUE);
		// else if (ad_proj_type == ad_CT_MONFLOYD) setmodel (ad_newmis, ad_MODEL_PROJ_LASERBLUE);
	}
	else if (ad_proj_type == G->ad_CT_MONFLOYD)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LASERBLUE);
		// else if (ad_proj_type == ad_CT_MONMINOTAUR) setmodel (ad_newmis, ad_MODEL_PROJ_MPLASMA);
	}
	else if (ad_proj_type == G->ad_CT_MONMINOTAUR)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_MPLASMA);
		// else if (ad_proj_type == ad_CT_SUMMONLIGHT) setmodel (ad_newmis, ad_MODEL_PROJ_LIGHTNING2);
	}
	else if (ad_proj_type == G->ad_CT_SUMMONLIGHT)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LIGHTNING2);
		// else if (ad_proj_type == ad_CT_REFLECTLIGHT) setmodel (ad_newmis, ad_MODEL_PROJ_LIGHTNING2);
	}
	else if (ad_proj_type == G->ad_CT_REFLECTLIGHT)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LIGHTNING2);
		// else if (ad_proj_type == ad_CT_REFLECTPLASMA) {
	}
	else if (ad_proj_type == G->ad_CT_REFLECTPLASMA)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_PGPLASMA);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PGPLASMA);
		// ad_newmis.avelocity = ad_vecrand(0,300,ad_TRUE); // randomize avel
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 300.0f, G->TRUE_));
		QSETV3(G->ad_newmis, fld::avelocity, 475503, QV(OFS_RETURN));
		// ad_newmis.angles_y = rint(random()*360); // Random angle
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->ad_newmis, fld::angles_y, 475508, F(OFS_RETURN));
		// ad_newmis.frame = 3;      // Medium size
		QSETF(G->ad_newmis, fld::frame, 475510, 3.0f);
		// else {
		// setmodel (ad_newmis, ad_MODEL_PROJ_PGPLASMA);
	}
	else
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_PGPLASMA);
		// ad_newmis.ad_pain_finished = time + 0.1;  // Update model frame every 0.1s
		QSETF(G->ad_newmis, fld::ad_pain_finished, 475517, G->time + 0.100000001f);
		// ad_newmis.avelocity = ad_vecrand(0,300,ad_TRUE); // randomize avel
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 300.0f, G->TRUE_));
		QSETV3(G->ad_newmis, fld::avelocity, 475523, QV(OFS_RETURN));
		// ad_newmis.angles_y = rint(random()*360); // Random angle
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->ad_newmis, fld::angles_y, 475528, F(OFS_RETURN));
		// ad_newmis.frame = 0;      // Start really small
		QSETF(G->ad_newmis, fld::frame, 475530, 0.0f);
		// if (VR_ADGun_IsElectric(ad_newmis)) {
	}
	t0 = QI(qc::VR_ADGun_IsElectric(G->ad_newmis) != 0.0f);
	if (t0)
	{
		// VR_ADGun_BoltFx(ad_org, ad_dir, ad_FALSE);
		qc::VR_ADGun_BoltFx(ad_org, ad_dir, G->cVR_OffHand);
		// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE;
		QSETF(G->ad_newmis, fld::movetype, 475540, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	}
	// if (ad_ext_dppart) {
	if (G->ad_ext_dppart != 0.0f)
	{
		// if (ad_newmis.ad_poisonous) ad_newmis.ad_traileffectnum = particleeffectnum(ad_DPP_TRPOISON);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::particleeffectnum, G->ad_DPP_TRPOISON);
			QSETF(G->ad_newmis, fld::ad_traileffectnum, 475549, F(OFS_RETURN));
			// else ad_newmis.ad_traileffectnum = particleeffectnum(ad_DPP_TRPLASMA);
		}
		else
		{
			QBUILTIN(qb::particleeffectnum, G->ad_DPP_TRPLASMA);
			QSETF(G->ad_newmis, fld::ad_traileffectnum, 475554, F(OFS_RETURN));
			// ad_newmis.effects = 0;
		}
		QSETF(G->ad_newmis, fld::effects, 475556, 0.0f);
	}
	// ad_newmis.count = 1 + rint(random()*2); // Default particles
	t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
	QSETF(G->ad_newmis, fld::count, 475562, QF(t0));
	// ad_newmis.speed = 0.02;     // Next function interval (very high tick)
	QSETF(G->ad_newmis, fld::speed, 475564, 0.0199999996f);
	// ad_newmis.think = ad_Particle_Plasma;   // Particle trail
	QSETI(G->ad_newmis, fld::think, 475566, G->ad_Particle_Plasma);
	// ad_newmis.nextthink = time + ad_newmis.speed;
	QSETF(G->ad_newmis, fld::nextthink, 475570, G->time + E(G->ad_newmis)->speed);
	// ad_newmis.velocity = ad_dir * ad_newmis.ad_attack_speed;
	v0 = ad_dir * E(G->ad_newmis)->ad_attack_speed;
	QSETV3(G->ad_newmis, fld::velocity, 475574, v0);
	// if (ad_proj_type != ad_CT_PLAYER) ad_newmis.angles = vectoangles(ad_dir);
	if (ad_proj_type != G->AID_PLASMA_)
	{
		QBUILTIN(qb::vectoangles, ad_dir);
		QSETV3(G->ad_newmis, fld::angles, 475580, QV(OFS_RETURN));
	}
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:543
void ad_Think_Projectile ()
{
	QCPP_ENTERF(10237, 3);
	float t0;
	glm::vec3 v0;
	// if (self.ad_attack_lifetime < time) {ad_entity_remove(self, 0.1); return;}
	if (E(G->self)->ad_attack_lifetime < G->time)
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 475601, t0);
	// self.velocity = self.finalangle * self.ad_attack_speed;
	v0 = E(G->self)->finalangle * E(G->self)->ad_attack_speed;
	QSETV3(G->self, fld::velocity, 475606, v0);
	// self.angles = vectoangles(self.finalangle);
	QBUILTIN(qb::vectoangles, E(G->self)->finalangle);
	QSETV3(G->self, fld::angles, 475610, QV(OFS_RETURN));
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 475613, G->time + 0.100000001f);
	// self.think = ad_Think_Projectile;
	QSETI(G->self, fld::think, 475615, G->ad_Think_Projectile);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:557
void ad_Touch_Projectile ()
{
	QCPP_ENTERF(10238, 3);
	float t2 = F(86474); // (read before written on a path: the VM's slot)
	float ad_proj_type, ad_proj_speed, ternary, t1;
	int ad_tself;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t1 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t1))
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner) return;   // no touching self
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// VR_Proj_Begin((self.ad_classtype == ad_CT_PROJ_LASER || self.ad_classtype == ad_CT_PROJ_RICLASER) ? QVR_PROJ_LASER : QVR_PROJ_BOLT, 0);
	t1 = E(G->self)->ad_classtype == G->ad_CT_PROJ_LASER;
	if (!QI(t1))
	{
		t2 = E(G->self)->ad_classtype == G->ad_CT_PROJ_RICLASER;
	}
	if (t1 || t2)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	qc::VR_Proj_Begin(ternary, 0.0f);
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 475651, G->ad_SUB_Null);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 475653, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 475655, 0.0f);
	// if (self.ad_classtype == ad_CT_PROJ_LASER) {
	if (E(G->self)->ad_classtype == G->ad_CT_PROJ_LASER)
	{
		// if (self.ad_attack_ricochet > 0)
		if (E(G->self)->ad_attack_ricochet > 0.0f)
		{
			// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_RIC, 1, ad_ATTN_STATIC);
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_RIC, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_HIT, 1, ad_ATTN_STATIC);
		}
		else
		{
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_LASER_HIT, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else if (self.ad_classtype == ad_CT_PROJ_GROCK) {
		}
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_GROCK)
	{
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 475681, F(OFS_RETURN));
		// self.volume = 0.5 + random()*0.5;
		t1 = qbi::random() * 0.5f;
		t2 = QF(QCPP_ADDRESS(G->self, fld::volume, 475686));
		QCPP_STOREP(QI(t2), QI(0.5f + t1));
		// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, ad_SOUND_IMP_ROCK1, self.volume, ad_ATTN_BREAK);
		if (E(G->self)->lip < 0.25f)
		{
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_IMP_ROCK1, E(G->self)->volume, G->VR_ATT_DAGGER_);
			// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, ad_SOUND_IMP_ROCK2, self.volume, ad_ATTN_BREAK);
		}
		else if (E(G->self)->lip < 0.5f)
		{
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_IMP_ROCK2, E(G->self)->volume, G->VR_ATT_DAGGER_);
			// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, ad_SOUND_IMP_ROCK3, self.volume, ad_ATTN_BREAK);
		}
		else if (E(G->self)->lip < 0.75f)
		{
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_IMP_ROCK3, E(G->self)->volume, G->VR_ATT_DAGGER_);
			// else sound (self, ad_CHAN_WEAPON, ad_SOUND_IMP_ROCK4, self.volume, ad_ATTN_BREAK);
		}
		else
		{
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_IMP_ROCK4, E(G->self)->volume, G->VR_ATT_DAGGER_);
			// if (other.takedamage) {
		}
	}
	if (E(G->other)->takedamage != 0.0f)
	{
		// if (self.ad_classtype == ad_CT_PROJ_SNG) self.dmg = ad_DAMAGE_SNGSPIKE;
		if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SNG)
		{
			QSETF(G->self, fld::dmg, 475730, G->QVR_PARTICLE_PRESET_BATTERYSMOKE_);
			// else if (self.ad_classtype == ad_CT_PROJ_REFNG) self.dmg = ad_DAMAGE_NGREFSPIKE;
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_REFNG)
		{
			QSETF(G->self, fld::dmg, 475736, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (self.owner.ad_classtype == ad_CT_MONJIM)
		}
		else if (E(E(G->self)->owner)->ad_classtype == G->ad_CT_MONJIM)
		{
			// self.dmg = ad_DAMAGE_BOBLASER + (random() * ad_DAMAGE_BOBLASER);
			F(OFS_RETURN) = qbi::random();
			t2 = QF(QCPP_ADDRESS(G->self, fld::dmg, 475746));
			QCPP_STOREP(QI(t2), QI(G->AID_LAVA_NAILS_ + (F(OFS_RETURN) * G->AID_LAVA_NAILS_)));
			// else if (self.ad_classtype == ad_CT_PROJ_LASER) self.dmg = ad_DAMAGE_LASER;
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_LASER)
		{
			QSETF(G->self, fld::dmg, 475752, G->VR_GRAB_AMMO_POUCH_);
			// else if (self.ad_classtype == ad_CT_PROJ_RICLASER) {
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_RICLASER)
		{
			// if (self.dmg < ad_DAMAGE_NGSPIKE) self.dmg = ad_DAMAGE_NGSPIKE;
			if (E(G->self)->dmg < G->QVR_HS_RIGHT_UPPER_HOLSTER_)
			{
				QSETF(G->self, fld::dmg, 475761, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			}
			// else if (self.ad_classtype == ad_CT_PROJ_BOLT1) {
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_BOLT1)
		{
			// if (random() < 0.3) sound (self, ad_CHAN_WEAPON, "weapons/bolt_hit1.wav", 1, ad_ATTN_NORM);
			t1 = qbi::random() < 0.300000012f;
			if (QI(t1))
			{
				qc::sound(G->self, G->TRUE_, QSTR(67636, "weapons/bolt_hit1.wav"), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_WEAPON, "weapons/bolt_hit4.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, G->TRUE_, QSTR(67637, "weapons/bolt_hit4.wav"), 1.0f, G->TRUE_);
				// if (other.ad_classtype == self.owner.ad_classtype) self.dmg = ad_DAMAGE_BOLT0;
			}
			t2 = E(E(G->self)->owner)->ad_classtype;
			if (E(G->other)->ad_classtype == t2)
			{
				QSETF(G->self, fld::dmg, 475788, G->AID_LAVA_NAILS_);
				// else self.dmg = ad_DAMAGE_BOLT1;
			}
			else
			{
				QSETF(G->self, fld::dmg, 475791, G->VR_GRAB_AMMO_POUCH_);
				// else if (self.ad_classtype == ad_CT_PROJ_BLBOLT || self.ad_classtype == ad_CT_PROJ_BLBOLT2)
			}
		}
		else
		{
			t1 = E(G->self)->ad_classtype == G->ad_CT_PROJ_BLBOLT;
			if (!QI(t1))
			{
				t2 = E(G->self)->ad_classtype == G->ad_CT_PROJ_BLBOLT2;
			}
			if (t1 || t2)
			{
				// self.dmg = ad_DAMAGE_BOGLORD;
				QSETF(G->self, fld::dmg, 475801, G->VR_MELEE_JUMP_);
				// else if (self.ad_classtype == ad_CT_PROJ_FLESH) {
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_FLESH)
			{
				// sound (self, ad_CHAN_WEAPON, "zombie/z_hit.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->TRUE_, QSTR(55623, "zombie/z_hit.wav"), 1.0f, G->TRUE_);
				// self.dmg = ad_DAMAGE_FLESH;
				QSETF(G->self, fld::dmg, 475813, G->MOVETYPE_BOUNCE_);
				// else if (self.ad_classtype == ad_CT_PROJ_SCORP) {
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SCORP)
			{
				// if (other.ad_classgroup == self.owner.ad_classgroup) self.dmg = 0;
				t2 = E(E(G->self)->owner)->ad_classgroup;
				if (E(G->other)->ad_classgroup == t2)
				{
					QSETF(G->self, fld::dmg, 475824, 0.0f);
					// else self.dmg = ad_DAMAGE_NGSPIKE;
				}
				else
				{
					QSETF(G->self, fld::dmg, 475827, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
					// else if (self.ad_classtype == ad_CT_PROJ_GROCK) {
				}
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_GROCK)
			{
				// if (other.ad_classgroup == self.owner.ad_classgroup) self.dmg = 0;
				t2 = E(E(G->self)->owner)->ad_classgroup;
				if (E(G->other)->ad_classgroup == t2)
				{
					QSETF(G->self, fld::dmg, 475838, 0.0f);
					// else self.dmg = ad_DAMAGE_NGSPIKE;
				}
				else
				{
					QSETF(G->self, fld::dmg, 475841, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
					// else self.dmg = ad_DAMAGE_NGSPIKE;
				}
			}
			else
			{
				QSETF(G->self, fld::dmg, 475844, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
				// if (ad_ai_immunebreakable(self.owner, other)) {
			}
		}
		t1 = qc::ad_ai_immunebreakable(QI(QF(E(G->self)->owner)), G->other) != 0.0f;
		if (QI(t1))
		{
			// self.dmg = self.ad_classgroup = 0;
			QSETF(G->self, fld::ad_classgroup, 475851, 0.0f);
			QSETF(G->self, fld::dmg, 475853, 0.0f);
			// self.ad_poisonous = ad_FALSE;
			QSETF(G->self, fld::ad_poisonous, 475855, 0.0f);
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
			qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			t1 = qbi::random() < 0.5f;
			if (QI(t1))
			{
				qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
			}
			// if (self.ad_poisonous == ad_TRUE) ad_PoisonDeBuff(other);
		}
		if (E(G->self)->ad_poisonous == G->TRUE_)
		{
			qc::ad_PoisonDeBuff(G->other);
		}
		// if (self.ad_classgroup == ad_CG_PROJNAILS && other.ad_resist_nails != 0) {
		t1 = E(G->self)->ad_classgroup == G->ad_CG_PROJNAILS;
		if (QI(t1))
		{
			t2 = E(G->other)->ad_resist_nails != 0.0f;
		}
		if (t1 && t2)
		{
			// self.dmg = ad_Resist_Damage(other, ad_IT_NAILS, self.dmg);
			F(OFS_RETURN) = qc::ad_Resist_Damage(G->other, G->FL_ONGROUND_, E(G->self)->dmg);
			QSETF(G->self, fld::dmg, 475896, F(OFS_RETURN));
			// ad_Resist_Nails(other, self.origin);
			qc::ad_Resist_Nails(G->other, E(G->self)->origin);
			// self.ad_projeffect = 0;
			QSETF(G->self, fld::ad_projeffect, 475901, 0.0f);
			// if (other.ad_reflectnails && random() < other.ad_resist_nails) {
			t1 = E(G->other)->ad_reflectnails;
			t2 = t1 != 0.0f;
			if (QI(t2))
			{
				F(OFS_RETURN) = qbi::random();
				t2 = F(OFS_RETURN) < E(G->other)->ad_resist_nails;
			}
			if (t1 && t2)
			{
				// ad_org = self.origin;
				ad_org = E(G->self)->origin;
				// if (random() < 0.2 && self.owner)
				t1 = qbi::random() < 0.200000003f;
				if (t1 && QF(E(G->self)->owner))
				{
					// ad_dir = normalize(self.owner.origin - ad_org);
					ad_dir = qbi::normalize(E(E(G->self)->owner)->origin - ad_org);
					// else {
					// ad_vec = ad_vecrand(0,100,1);
				}
				else
				{
					ad_vec = qc::ad_vecrand(0.0f, 100.0f, 1.0f);
					// ad_vec_z = random()*25;
					ad_vec.z = qbi::random() * 25.0f;
					// ad_vec = ad_vec + ad_org;
					ad_vec = ad_vec + ad_org;
					// ad_dir = normalize(ad_vec - ad_org);
					ad_dir = qbi::normalize(ad_vec - ad_org);
					// ad_tself = self; self = other;
				}
				ad_tself = G->self;
				G->self = G->other;
				// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_REFNG, ad_SPEED_REFLECTION);
				qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_REFNG, G->VR_TRAILER_CLEAN_RADIUS_);
				// self = ad_tself;
				G->self = ad_tself;
			}
			// if (self.dmg > 0) {
		}
		if (E(G->self)->dmg > 0.0f)
		{
			// ad_spawn_touchblood (self, other, self.dmg);
			qc::ad_spawn_touchblood(G->self, G->other, E(G->self)->dmg);
			// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->TRUE_);
		}
		// if (self.ad_projeffect & ad_IT_ARTPIERCE) {
		if ((float)((int)E(G->self)->ad_projeffect & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// if (random() < 0.2) ad_SpawnMeatSpray (self, other, ad_crandom() * 100);
			t1 = qbi::random() < 0.200000003f;
			if (QI(t1))
			{
				t1 = qc::ad_crandom() * 100.0f;
				qc::ad_SpawnMeatSpray(G->self, G->other, t1);
			}
			// self.movetype = ad_MOVETYPE_FLY;
			QSETF(G->self, fld::movetype, 475968, G->AID_LAVA_NAILS_);
			// self.solid = ad_SOLID_BBOX;
			QSETF(G->self, fld::solid, 475970, G->VR_ATT_DAGGER_);
			// self.oldorigin = self.origin;
			QSETV3(G->self, fld::oldorigin, 475973, E(G->self)->origin);
			// self.count = 0;
			QSETF(G->self, fld::count, 475975, 0.0f);
			// while (self.count < 8) {
			for (;;)
			{
				QCPP_LOOP(3);
				if (!(E(G->self)->count < 8.0f)) break;
				// self.ad_finaldest = self.oldorigin + self.finalangle*512;
				QSETV3(G->self, fld::ad_finaldest, 475984, E(G->self)->oldorigin + (E(G->self)->finalangle * 512.0f));
				// traceline(self.oldorigin, self.ad_finaldest,ad_FALSE,self);
				QBUILTIN(qb::traceline, E(G->self)->oldorigin, E(G->self)->ad_finaldest, G->cVR_OffHand, G->self);
				// if (trace_ent == other)
				if (G->trace_ent == G->other)
				{
					// self.oldorigin = self.oldorigin + self.finalangle*16;
					QSETV3(G->self, fld::oldorigin, 475997, E(G->self)->oldorigin + (E(G->self)->finalangle * 16.0f));
					// else self.count = 8;
				}
				else
				{
					QSETF(G->self, fld::count, 476000, 8.0f);
					// self.count = self.count + 1;
				}
				QSETF(G->self, fld::count, 476004, E(G->self)->count + 1.0f);
			}
			// }
			// if (pointcontents(self.oldorigin) == ad_CONTENT_EMPTY) {
			QBUILTIN(qb::pointcontents, E(G->self)->oldorigin);
			if (F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				// ad_tself = self;
				ad_tself = G->self;
				// ad_org = self.oldorigin;
				ad_org = E(G->self)->oldorigin;
				// ad_dir = self.finalangle;
				ad_dir = E(G->self)->finalangle;
				// ad_proj_type = self.ad_classtype;
				ad_proj_type = E(G->self)->ad_classtype;
				// ad_proj_speed = self.ad_attack_speed;
				ad_proj_speed = E(G->self)->ad_attack_speed;
				// self = self.owner;
				G->self = E(G->self)->owner;
				// ad_launch_projectile(ad_org, ad_dir, ad_proj_type, ad_proj_speed);
				qc::ad_launch_projectile(ad_org, ad_dir, ad_proj_type, ad_proj_speed);
				// self = ad_tself;
				G->self = ad_tself;
			}
			// else {
			// if (self.ad_attack_ricochet > 0) {
		}
	}
	else
	{
		if (E(G->self)->ad_attack_ricochet > 0.0f)
		{
			// self.ad_attack_ricochet = self.ad_attack_ricochet - 1;
			QSETF(G->self, fld::ad_attack_ricochet, 476029, E(G->self)->ad_attack_ricochet - 1.0f);
			// self.dmg = self.dmg * 0.9;
			QSETF(G->self, fld::dmg, 476033, E(G->self)->dmg * 0.899999976f);
			// self.pos1 = self.angles;
			QSETV3(G->self, fld::pos1, 476036, E(G->self)->angles);
			// self.pos1_x = -self.pos1_x;
			t2 = QF(QCPP_ADDRESS(G->self, fld::pos1, 476040));
			QCPP_STOREP(QI(t2), QI(0.0f - E(G->self)->pos1.x));
			// makevectors(self.pos1);
			QBUILTIN(qb::makevectors, E(G->self)->pos1);
			// self.pos2 = self.origin - (v_forward * 16);
			QSETV3(G->self, fld::pos2, 476047, E(G->self)->origin - (G->v_forward * 16.0f));
			// self.ad_pos3 = self.origin + (v_forward * 16);
			QSETV3(G->self, fld::ad_pos3, 476052, E(G->self)->origin + (G->v_forward * 16.0f));
			// traceline (self.pos2, self.ad_pos3, ad_FALSE, self);
			QBUILTIN(qb::traceline, E(G->self)->pos2, E(G->self)->ad_pos3, G->cVR_OffHand, G->self);
			// setorigin(self, trace_endpos);
			QBUILTIN(qb::setorigin, G->self, G->trace_endpos);
			// if (self.ad_attack_ricochet == 0 || random() < 0.25) {
			if (E(G->self)->ad_attack_ricochet == 0.0f || qbi::random() < 0.25f)
			{
				// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
				qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
				// WriteByte (ad_MSG_BROADCAST, ad_TE_KNIGHTSPIKE);
				qc::WriteByte(G->cVR_OffHand, G->FL_CLIENT_);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
				qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
				qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
				qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			}
			// self.ad_pos3 = normalize(self.finalangle);
			QSETV(OFS_RETURN, qbi::normalize(E(G->self)->finalangle));
			QSETV3(G->self, fld::ad_pos3, 476086, QV(OFS_RETURN));
			// self.velocity = self.ad_pos3 + ( 2 * trace_plane_normal );
			QSETV3(G->self, fld::velocity, 476091, E(G->self)->ad_pos3 + (2.0f * G->trace_plane_normal));
			// self.velocity = normalize(self.velocity);
			QSETV(OFS_RETURN, qbi::normalize(E(G->self)->velocity));
			QSETV3(G->self, fld::velocity, 476095, QV(OFS_RETURN));
			// self.finalangle = self.velocity;
			QSETV3(G->self, fld::finalangle, 476098, E(G->self)->velocity);
			// self.velocity = self.finalangle * self.ad_attack_speed;
			v0 = E(G->self)->finalangle * E(G->self)->ad_attack_speed;
			QSETV3(G->self, fld::velocity, 476103, v0);
			// self.angles = vectoangles(self.finalangle);
			QBUILTIN(qb::vectoangles, E(G->self)->finalangle);
			QSETV3(G->self, fld::angles, 476107, QV(OFS_RETURN));
			// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
			t1 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
			QSETF(G->self, fld::flags, 476113, t1);
			// self.movetype = ad_MOVETYPE_FLYMISSILE;
			QSETF(G->self, fld::movetype, 476115, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// self.solid = ad_SOLID_BBOX;
			QSETF(G->self, fld::solid, 476117, G->VR_ATT_DAGGER_);
			// self.touch = ad_Touch_Projectile;
			QSETI(G->self, fld::touch, 476119, G->ad_Touch_Projectile);
			// self.nextthink = time + 0.1;
			QSETF(G->self, fld::nextthink, 476122, G->time + 0.100000001f);
			// self.think = ad_Think_Projectile;
			QSETI(G->self, fld::think, 476124, G->ad_Think_Projectile);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_bodyfadeaway) {
		if (E(G->self)->ad_bodyfadeaway != 0.0f)
		{
			// if (self.ad_classtype == ad_CT_PROJ_FLESH)
			if (E(G->self)->ad_classtype == G->ad_CT_PROJ_FLESH)
			{
				// sound (self, ad_CHAN_WEAPON, "zombie/z_miss.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->TRUE_, QSTR(55197, "zombie/z_miss.wav"), 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_SPID)
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SPID)
			{
				// sound (self, ad_CHAN_WEAPON, "spider/miss.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->TRUE_, QSTR(67638, "spider/miss.wav"), 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_SWAMP)
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SWAMP)
			{
				// sound (self, ad_CHAN_WEAPON, "swampling/miss.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->TRUE_, QSTR(67639, "swampling/miss.wav"), 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_VORE)
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_VORE)
			{
				// sound (self, ad_CHAN_WEAPON, "voreling/miss.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->TRUE_, QSTR(67640, "voreling/miss.wav"), 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_ELF)
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_ELF)
			{
				// sound (self, ad_CHAN_WEAPON, "xmas/elf/miss.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->TRUE_, QSTR(67641, "xmas/elf/miss.wav"), 1.0f, G->TRUE_);
				// else if (self.ad_classtype == ad_CT_PROJ_BOLT1) {
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_BOLT1)
			{
				// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/bolt_hit2.wav", 1, ad_ATTN_NORM);
				t1 = qbi::random() < 0.5f;
				if (QI(t1))
				{
					qc::sound(G->self, G->TRUE_, QSTR(67642, "weapons/bolt_hit2.wav"), 1.0f, G->TRUE_);
					// else sound (self, ad_CHAN_WEAPON, "weapons/bolt_hit3.wav", 1, ad_ATTN_NORM);
				}
				else
				{
					qc::sound(G->self, G->TRUE_, QSTR(67643, "weapons/bolt_hit3.wav"), 1.0f, G->TRUE_);
					// self.velocity = self.avelocity = '0 0 0';
				}
			}
			QSETV3(G->self, fld::avelocity, 476199, glm::vec3(0.0f, 0.0f, 0.0f));
			QSETV3(G->self, fld::velocity, 476201, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.nextthink = time + 2 + random();
			t1 = G->time + 2.0f;
			t1 = t1 + qbi::random();
			QSETF(G->self, fld::nextthink, 476206, t1);
			// self.ltime = self.nextthink;
			QSETF(G->self, fld::ltime, 476209, E(G->self)->nextthink);
			// self.think = ad_model_fade;
			QSETI(G->self, fld::think, 476211, G->ad_model_fade);
			// return;
			QCPP_LEAVE(); return;
		}
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// if (self.ad_classtype == ad_CT_PROJ_SNG) WriteByte (ad_MSG_BROADCAST, ad_TE_SUPERSPIKE);
		if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SNG)
		{
			qc::WriteByte(G->cVR_OffHand, G->TRUE_);
			// else if (self.ad_classtype == ad_CT_PROJ_LASER) WriteByte (ad_MSG_BROADCAST, ad_TE_KNIGHTSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_LASER)
		{
			qc::WriteByte(G->cVR_OffHand, G->FL_CLIENT_);
			// else if (self.ad_classtype == ad_CT_PROJ_GROCK) WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_GROCK)
		{
			qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
			// else if (self.ad_classtype == ad_CT_PROJ_WIZ) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_WIZ)
		{
			qc::WriteByte(G->cVR_OffHand, G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_SPID) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SPID)
		{
			qc::WriteByte(G->cVR_OffHand, G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_SWAMP) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SWAMP)
		{
			qc::WriteByte(G->cVR_OffHand, G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_VORE) WriteByte (ad_MSG_BROADCAST, ad_TE_SUPERSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_VORE)
		{
			qc::WriteByte(G->cVR_OffHand, G->TRUE_);
			// else if (self.ad_classtype == ad_CT_PROJ_ELF) WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_ELF)
		{
			qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
			// else if (self.ad_classtype == ad_CT_PROJ_FURY2) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_FURY2)
		{
			qc::WriteByte(G->cVR_OffHand, G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_NOUR1) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_NOUR1)
		{
			qc::WriteByte(G->cVR_OffHand, G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_BLBOLT) WriteByte (ad_MSG_BROADCAST, ad_TE_WIZSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_BLBOLT)
		{
			qc::WriteByte(G->cVR_OffHand, G->AID_PLASMA_);
			// else if (self.ad_classtype == ad_CT_PROJ_BLBOLT2) WriteByte (ad_MSG_BROADCAST, ad_TE_KNIGHTSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_BLBOLT2)
		{
			qc::WriteByte(G->cVR_OffHand, G->FL_CLIENT_);
			// else if (self.ad_classtype == ad_CT_PROJ_HKN) WriteByte (ad_MSG_BROADCAST, ad_TE_KNIGHTSPIKE);
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_HKN)
		{
			qc::WriteByte(G->cVR_OffHand, G->FL_CLIENT_);
			// else WriteByte (ad_MSG_BROADCAST, ad_TE_SPIKE);
		}
		else
		{
			qc::WriteByte(G->cVR_OffHand, G->cVR_OffHand);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		}
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		// ad_entity_remove(self,2);
	}
	qc::ad_entity_remove(G->self, 2.0f);
	// VR_Proj_End();
	qc::VR_Proj_End();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:844
void ad_launch_projectile (glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_type, float ad_proj_speed)
{
	QCPP_ENTERF(10239, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend(ad_dir, G->TRUE_);
	// ad_newmis = spawn ();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.owner = self;
	QSETI(G->ad_newmis, fld::owner, 476331, G->self);
	// ad_newmis.classname = "proj_nail";  // obj name, not really used anymore
	QSETI(G->ad_newmis, fld::classname, 476333, QSTR(67644, "proj_nail"));
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	QSETF(G->ad_newmis, fld::ad_classtype, 476335, ad_proj_type);
	// if (ad_newmis.ad_classtype == ad_CT_PROJ_NG || ad_newmis.ad_classtype == ad_CT_PROJ_SNG)
	t0 = QI(E(G->ad_newmis)->ad_classtype == G->ad_CT_PROJ_NG);
	if (!t0)
	{
		t1 = E(G->ad_newmis)->ad_classtype == G->ad_CT_PROJ_SNG;
	}
	if (QF(t0) || t1)
	{
		// ad_newmis.ad_classgroup = ad_CG_PROJNAILS; // Ammo type
		QSETF(G->ad_newmis, fld::ad_classgroup, 476344, G->ad_CG_PROJNAILS);
		// else ad_newmis.ad_classgroup = ad_CG_PROJALL; // Ammo type (default)
	}
	else
	{
		QSETF(G->ad_newmis, fld::ad_classgroup, 476347, G->ad_CG_PROJALL);
		// if (self.ad_classtype == ad_CT_PLAYER) {
	}
	if (E(G->self)->ad_classtype == G->AID_PLASMA_)
	{
		// if (ad_playerprojsize == 0)
		if (G->ad_playerprojsize == 0.0f)
		{
			// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Large collision
			QSETF(G->ad_newmis, fld::movetype, 476354, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLY;  // Small collision
		}
		else
		{
			QSETF(G->ad_newmis, fld::movetype, 476357, G->AID_LAVA_NAILS_);
			// if (self.ad_moditems & ad_IT_ARTPIERCE && ad_newmis.ad_classgroup == ad_CG_PROJNAILS) {
		}
		t0 = QI((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
		t1 = QF(t0) != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->ad_newmis)->ad_classgroup == G->ad_CG_PROJNAILS;
		}
		if (QF(t0) && t1)
		{
			// ad_newmis.ad_projeffect = ad_IT_ARTPIERCE;
			QSETF(G->ad_newmis, fld::ad_projeffect, 476367, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
		}
		// else if (ad_proj_type == ad_CT_PROJ_LASER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_LASER)
	{
		// ad_newmis.movetype = ad_MOVETYPE_FLY;
		QSETF(G->ad_newmis, fld::movetype, 476372, G->AID_LAVA_NAILS_);
		// ad_newmis.effects = ad_EF_DIMLIGHT;
		QSETF(G->ad_newmis, fld::effects, 476374, G->FL_CLIENT_);
		// else if (ad_proj_type == ad_CT_PROJ_BOLT1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_BOLT1)
	{
		// ad_newmis.movetype = ad_MOVETYPE_FLY;
		QSETF(G->ad_newmis, fld::movetype, 476379, G->AID_LAVA_NAILS_);
		// ad_newmis.ad_bodyfadeaway = ad_TRUE;
		QSETF(G->ad_newmis, fld::ad_bodyfadeaway, 476381, G->TRUE_);
		// else ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE;
	}
	else
	{
		QSETF(G->ad_newmis, fld::movetype, 476384, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// ad_newmis.solid = ad_SOLID_BBOX; VR_Proj_Mark(ad_newmis); // Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	QSETF(G->ad_newmis, fld::solid, 476386, G->VR_ATT_DAGGER_);
	qc::VR_Proj_Mark(G->ad_newmis);
	// ad_newmis.touch = ad_Touch_Projectile;
	QSETI(G->ad_newmis, fld::touch, 476390, G->ad_Touch_Projectile);
	// ad_newmis.nextthink = time + ad_LIFE_PROJECTILE;
	QSETF(G->ad_newmis, fld::nextthink, 476393, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// ad_newmis.think = ad_SUB_Remove;
	QSETI(G->ad_newmis, fld::think, 476395, G->ad_SUB_Remove);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous;
	QSETF(G->ad_newmis, fld::ad_poisonous, 476399, E(E(G->ad_newmis)->owner)->ad_poisonous);
	// if (ad_proj_type == ad_CT_PROJ_NG) setmodel (ad_newmis, ad_MODEL_PROJ_NG);
	if (ad_proj_type == G->ad_CT_PROJ_NG)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_NG);
		// else if (ad_proj_type == ad_CT_PROJ_SNG) setmodel (ad_newmis, ad_MODEL_PROJ_SNG);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SNG)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SNG);
		// else if (ad_proj_type == ad_CT_PROJ_REFNG) setmodel (ad_newmis, ad_MODEL_PROJ_NGRED);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_REFNG)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_NGRED);
		// else if (ad_proj_type == ad_CT_PROJ_SANTA) setmodel (ad_newmis, ad_MODEL_PROJ_SNOWBALL);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SANTA)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SNOWBALL);
		// else if (ad_proj_type == ad_CT_PROJ_BOLT1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_BOLT1)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_BOLT2);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BOLT2);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_BOLT1);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BOLT1);
			// else if (ad_proj_type == ad_CT_PROJ_HKN) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_HKN)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_HKNGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_HKNGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_HKN);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_HKN);
			// else if (ad_proj_type == ad_CT_PROJ_DLORD) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DLORD)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_DLORD1);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_DLORD1);
		// if (ad_visible(self.enemy)) {
		t0 = QI(qc::ad_visible(QI(QF(E(G->self)->enemy))) != 0.0f);
		if (t0)
		{
			// ad_newmis.enemy = self.enemy;
			QSETI(G->ad_newmis, fld::enemy, 476461, E(G->self)->enemy);
			// ad_newmis.nextthink = time + 0.1;
			QSETF(G->ad_newmis, fld::nextthink, 476464, G->time + 0.100000001f);
			// ad_newmis.think = self.ad_th_updmissile;
			QSETI(G->ad_newmis, fld::think, 476467, E(G->self)->ad_th_updmissile);
		}
		// else if (ad_proj_type == ad_CT_PROJ_LASER || ad_proj_type == ad_CT_PROJ_RICLASER) {
	}
	else if ((ad_proj_type == G->ad_CT_PROJ_LASER) || (ad_proj_type == G->ad_CT_PROJ_RICLASER))
	{
		// if (ad_proj_type == ad_CT_PROJ_RICLASER) {
		if (ad_proj_type == G->ad_CT_PROJ_RICLASER)
		{
			// ad_newmis.ad_attack_ricochet = 3;
			QSETF(G->ad_newmis, fld::ad_attack_ricochet, 476476, 3.0f);
			// ad_newmis.dmg = ad_DAMAGE_LASER;
			QSETF(G->ad_newmis, fld::dmg, 476478, G->VR_GRAB_AMMO_POUCH_);
			// ad_newmis.ad_attack_lifetime = time + ad_LIFE_PROJECTILE;
			QSETF(G->ad_newmis, fld::ad_attack_lifetime, 476481, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// ad_newmis.nextthink = time + 0.1;
			QSETF(G->ad_newmis, fld::nextthink, 476484, G->time + 0.100000001f);
			// ad_newmis.think = ad_Think_Projectile;
			QSETI(G->ad_newmis, fld::think, 476486, G->ad_Think_Projectile);
		}
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_LASERGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LASERGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_LASER);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LASER);
			// if (ad_ext_dppart) {
		}
		if (G->ad_ext_dppart != 0.0f)
		{
			// if (ad_newmis.ad_poisonous) ad_newmis.ad_traileffectnum = particleeffectnum(ad_DPP_TRPOISON);
			if (E(G->ad_newmis)->ad_poisonous != 0.0f)
			{
				QBUILTIN(qb::particleeffectnum, G->ad_DPP_TRPOISON);
				QSETF(G->ad_newmis, fld::ad_traileffectnum, 476505, F(OFS_RETURN));
				// else ad_newmis.ad_traileffectnum = particleeffectnum(ad_DPP_TRLASER);
			}
			else
			{
				QBUILTIN(qb::particleeffectnum, G->ad_DPP_TRLASER);
				QSETF(G->ad_newmis, fld::ad_traileffectnum, 476510, F(OFS_RETURN));
				// ad_newmis.effects = 0; // Remove any glows
			}
			QSETF(G->ad_newmis, fld::effects, 476512, 0.0f);
		}
		// else if (ad_proj_type == ad_CT_PROJ_WBONE) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_WBONE)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_WPOISON);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_WPOISON);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_WBONE);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_WBONE);
			// else if (ad_proj_type == ad_CT_PROJ_WIZ) setmodel (ad_newmis, ad_MODEL_PROJ_WIZ);
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_WIZ)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_WIZ);
		// else if (ad_proj_type == ad_CT_PROJ_MPOISON) setmodel (ad_newmis, ad_MODEL_PROJ_MPOISON);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MPOISON)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_MPOISON);
		// else if (ad_proj_type == ad_CT_PROJ_MBLOOD) setmodel (ad_newmis, ad_MODEL_PROJ_MBLOOD);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MBLOOD)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_MBLOOD);
		// else if (ad_proj_type == ad_CT_PROJ_MONNG) setmodel (ad_newmis, ad_MODEL_PROJ_NGRED);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MONNG)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_NGRED);
		// else if (ad_proj_type == ad_CT_PROJ_SCORP) setmodel (ad_newmis, ad_MODEL_PROJ_SCORP);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SCORP)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SCORP);
		// else if (ad_proj_type == ad_CT_PROJ_FURY2) setmodel (ad_newmis, ad_MODEL_PROJ_FURY2);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_FURY2)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_FURY2);
		// else if (ad_proj_type == ad_CT_PROJ_NOUR1) setmodel (ad_newmis, ad_MODEL_PROJ_NOUR1);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_NOUR1)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_NOUR1);
		// else if (ad_proj_type == ad_CT_PROJ_BLBOLT) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_BLBOLT)
	{
		// if (self.spawnflags & ad_MON_BOGL_STRONG) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_newmis.ad_classtype = ad_CT_PROJ_BLBOLT2;
			QSETF(G->ad_newmis, fld::ad_classtype, 476576, G->ad_CT_PROJ_BLBOLT2);
			// setmodel (ad_newmis, ad_MODEL_PROJ_BLORDBOLT2);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BLORDBOLT2);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_BLORDBOLT1);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BLORDBOLT1);
			// else if (ad_proj_type == ad_CT_PROJ_GROCK) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_GROCK)
	{
		// if (random() < 0.5) setmodel (ad_newmis, ad_MODEL_PROJ_GROCK1);
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GROCK1);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_GROCK2);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GROCK2);
			// ad_newmis.frame = rint(random()*9);
		}
		F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
		QSETF(G->ad_newmis, fld::frame, 476601, F(OFS_RETURN));
		// ad_newmis.avelocity = ad_vecrand(0,200,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 200.0f, G->TRUE_));
		QSETV3(G->ad_newmis, fld::avelocity, 476607, QV(OFS_RETURN));
	}
	// ad_newmis.ad_attack_speed = ad_proj_speed;
	QSETF(G->ad_newmis, fld::ad_attack_speed, 476609, ad_proj_speed);
	// ad_newmis.finalangle = ad_dir;
	QSETV3(G->ad_newmis, fld::finalangle, 476611, ad_dir);
	// ad_newmis.velocity = ad_newmis.finalangle * ad_newmis.ad_attack_speed;
	v0 = E(G->ad_newmis)->finalangle * E(G->ad_newmis)->ad_attack_speed;
	QSETV3(G->ad_newmis, fld::velocity, 476616, v0);
	// ad_newmis.angles = vectoangles(ad_newmis.finalangle);
	QBUILTIN(qb::vectoangles, E(G->ad_newmis)->finalangle);
	QSETV3(G->ad_newmis, fld::angles, 476620, QV(OFS_RETURN));
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:991
void ad_Touch_HomingMissile ()
{
	QCPP_ENTERF(10240, 3);
	float t0, t1;
	glm::vec3 v0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t0))
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if (ad_ai_immunebreakable(self.ad_oldenemy, other)) {
	t0 = qc::ad_ai_immunebreakable(QI(QF(E(G->self)->ad_oldenemy)), G->other) != 0.0f;
	if (QI(t0))
	{
		// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE,self.origin,ad_SOUND_RESIST_ROCKET);
		qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, E(G->self)->origin, G->ad_SOUND_RESIST_ROCKET);
		// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
		// ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 250.0f);
		// ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 300.0f, 50.0f, 150.0f);
		// else {
		// if (ad_ai_foundbreakable(self.ad_oldenemy, other, ad_TRUE) && other.ad_brktrigmissile != 0) {
	}
	else
	{
		t0 = qc::ad_ai_foundbreakable(QI(QF(E(G->self)->ad_oldenemy)), G->other, G->TRUE_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->other)->ad_brktrigmissile != 0.0f;
		}
		if (t0 && t1)
		{
			// ad_trigger_ent(other, self.ad_oldenemy);
			qc::ad_trigger_ent(G->other, QI(QF(E(G->self)->ad_oldenemy)));
			// else {
			// if (other.ad_classgroup == ad_CG_ZOMBIE)
		}
		else if (E(G->other)->ad_classgroup == G->ad_CG_ZOMBIE)
		{
			// ad_T_Damage (other, world, world, ad_DAMAGE_ZOMBIECLASS, ad_NOARMOR);
			qc::ad_T_Damage(G->other, G->world, G->world, G->TOOCLOSE_CHARMER_DISTANCE_, G->VR_ATT_DAGGER_);
			// else {
			// self.pos1 = '0 0 0';
		}
		else
		{
			QSETV3(G->self, fld::pos1, 476699, glm::vec3(0.0f, 0.0f, 0.0f));
			// if (self.ad_classtype == ad_CT_PROJ_SHUB1) self.pos1 = self.ad_oldenemy.pos2;
			if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SHUB1)
			{
				v0 = E(E(G->self)->ad_oldenemy)->pos2;
				QSETV3(G->self, fld::pos1, 476706, v0);
				// else if (self.ad_classtype == ad_CT_PROJ_SHAL) self.pos1 = ad_DAMAGE_HMSHAL;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SHAL)
			{
				QSETV3(G->self, fld::pos1, 476712, G->ad_DAMAGE_HMSHAL);
				// else if (self.ad_classtype == ad_CT_PROJ_SERG) self.pos1 = ad_DAMAGE_HMSERG;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SERG)
			{
				QSETV3(G->self, fld::pos1, 476718, G->ad_DAMAGE_HMSHAL);
				// else self.pos1_z = ad_DAMAGE_MONROCKET;
			}
			else
			{
				QSETF(G->self, fld::pos1_z, 476721, G->IID_ANTIGRAV_);
				// self.dmg = self.pos1_x + (random() * self.pos1_y);
			}
			t0 = E(G->self)->pos1.x;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * E(G->self)->pos1.y);
			QSETF(G->self, fld::dmg, 476728, t0);
			// if (other.ad_resist_rockets != 0) {
			if (E(G->other)->ad_resist_rockets != 0.0f)
			{
				// self.dmg = ad_Resist_Damage(other, ad_IT_ROCKETS, self.dmg);
				F(OFS_RETURN) = qc::ad_Resist_Damage(G->other, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_, E(G->self)->dmg);
				QSETF(G->self, fld::dmg, 476737, F(OFS_RETURN));
			}
			// if (other.flags & ad_FL_CLIENT && other.ad_moditems & ad_IT_ARTBLASTBELT) {
			t0 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = (float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
			}
			if (t0 && t1)
			{
				// ad_PlayBlastBeltSound(other); // Play impact sound
				qc::ad_PlayBlastBeltSound(G->other);
				// if (other.health > 0) {
				if (E(G->other)->health > 0.0f)
				{
					// if (self.dmg <= 0 && self.pos1_z > 0)
					if (E(G->self)->dmg <= 0.0f && E(G->self)->pos1.z > 0.0f)
					{
						// ad_T_Damage (other, self, self.ad_oldenemy, self.pos1_z*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
						qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->ad_oldenemy)), E(G->self)->pos1.z * G->cVR_Forcegrab_AfterFoe, G->TRUE_);
						// else if (self.dmg > 0)
					}
					else if (E(G->self)->dmg > 0.0f)
					{
						// ad_T_Damage (other, self, self.ad_oldenemy, self.dmg*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
						qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->ad_oldenemy)), E(G->self)->dmg * G->cVR_Forcegrab_AfterFoe, G->TRUE_);
					}
					// if (self.pos1_z > 0)
				}
				if (E(G->self)->pos1.z > 0.0f)
				{
					// ad_T_RadiusDamage (self, self.ad_oldenemy, self.pos1_z, self.ad_oldenemy, ad_IGNORECLASS);
					qc::ad_T_RadiusDamage(G->self, QI(QF(E(G->self)->ad_oldenemy)), E(G->self)->pos1.z, QI(QF(E(G->self)->ad_oldenemy)), G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				}
				// else {
				// if (self.dmg > 0 && other.health > 0)
			}
			else
			{
				if (E(G->self)->dmg > 0.0f && E(G->other)->health > 0.0f)
				{
					// ad_T_Damage (other, self, self.ad_oldenemy, self.dmg, ad_DAMARMOR);
					qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->ad_oldenemy)), E(G->self)->dmg, G->TRUE_);
				}
				// if (self.pos1_z > 0) {
				if (E(G->self)->pos1.z > 0.0f)
				{
					// ad_T_RadiusDamage (self, self.ad_oldenemy, self.pos1_z, self.ad_oldenemy, ad_IGNORECLASS);
					qc::ad_T_RadiusDamage(G->self, QI(QF(E(G->self)->ad_oldenemy)), E(G->self)->pos1.z, QI(QF(E(G->self)->ad_oldenemy)), G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
					// else {
					// if (self.ad_poisonous == ad_TRUE) ad_PoisonDeBuff(other);
				}
				else if (E(G->self)->ad_poisonous == G->TRUE_)
				{
					qc::ad_PoisonDeBuff(G->other);
				}
				// if (other.ad_resist_rockets > 0) ad_Resist_Rockets(other, self.origin);
			}
		}
		if (E(G->other)->ad_resist_rockets > 0.0f)
		{
			qc::ad_Resist_Rockets(G->other, E(G->self)->origin);
			// else {
			// if (ad_ext_dppart) {
		}
		else if (G->ad_ext_dppart != 0.0f)
		{
			// if (self.ad_poisonous == ad_TRUE) self.ad_dpp_name = ad_DPP_TEPOISON;
			if (E(G->self)->ad_poisonous == G->TRUE_)
			{
				QSETI(G->self, fld::ad_dpp_name, 476829, G->ad_DPP_TEPOISON);
			}
			// pointparticles(particleeffectnum(self.ad_dpp_name), self.origin, '0 0 0', 1);
			QBUILTIN(qb::particleeffectnum, QF(E(G->self)->ad_dpp_name));
			QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// sound(self, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_REXP3, 1.0f, G->TRUE_);
			// else {
			// if (self.ad_poisonous) {
		}
		else if (E(G->self)->ad_poisonous != 0.0f)
		{
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
			qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			// WriteByte (ad_MSG_BROADCAST, 51);
			qc::WriteByte(G->cVR_OffHand, 51.0f);
			// WriteByte (ad_MSG_BROADCAST, 8);
			qc::WriteByte(G->cVR_OffHand, 8.0f);
			// ad_SpawnExplosion(ad_EXPLODE_POISON_SMALL, self.origin, ad_SOUND_REXP3);
			qc::ad_SpawnExplosion(G->MGP_POISE_, E(G->self)->origin, G->ad_SOUND_REXP3);
			// else {
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		}
		else
		{
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
			qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.origin, ad_SOUND_REXP3);
			qc::ad_SpawnExplosion(G->TRUE_, E(G->self)->origin, G->ad_SOUND_REXP3);
			// ad_entity_remove(self, 4);
		}
	}
	qc::ad_entity_remove(G->self, 4.0f);
	// VR_Proj_End();
	qc::VR_Proj_End();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1120
void ad_ShalMissileTouch ()
{
	QCPP_ENTERF(10241, 1);
	// void() ad_ShalMissileTouch = { ad_Touch_HomingMissile(); };
	QCPP_CALL(476898, 0, qct::ad_Touch_HomingMissile);
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1124
void ad_Steer_HomingMissile ()
{
	QCPP_ENTERF(10242, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// if (self.enemy.health < 1) { remove(self); return; }
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (ad_intermission_running > 0) { remove(self); return; }
	if (G->ad_intermission_running > 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (ad_cinematic_running > 0) { remove(self); return; }
	if (G->ad_cinematic_running > 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin < time) self.owner = self;
	if (E(G->self)->waitmin < G->time)
	{
		QSETI(G->self, fld::owner, 476920, G->self);
	}
	// if (self.owner.health < 1 && self.ad_no_trackondeath == ad_TRUE)
	t0 = QI(E(E(G->self)->owner)->health < 1.0f);
	if (t0)
	{
		t1 = E(G->self)->ad_no_trackondeath == G->TRUE_;
	}
	if (QF(t0) && t1)
	{
		// self.ad_no_trackondeath = ad_NEGATIVE;
		QSETF(G->self, fld::ad_no_trackondeath, 476930, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	}
	// if (self.ad_no_trackondeath == ad_NEGATIVE) return;
	if (E(G->self)->ad_no_trackondeath == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_finaldest = self.enemy.origin + self.v_angle;
	v0 = E(E(G->self)->enemy)->origin + E(G->self)->v_angle;
	QSETV3(G->self, fld::ad_finaldest, 476940, v0);
	// self.ad_attack_track = normalize(self.ad_finaldest - self.origin);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->ad_finaldest - E(G->self)->origin));
	QSETV3(G->self, fld::ad_attack_track, 476946, QV(OFS_RETURN));
	// self.velocity = self.ad_attack_track * self.ad_attack_speed;
	v0 = E(G->self)->ad_attack_track * E(G->self)->ad_attack_speed;
	QSETV3(G->self, fld::velocity, 476951, v0);
	// self.angles = vectoangles(self.velocity);
	QBUILTIN(qb::vectoangles, E(G->self)->velocity);
	QSETV3(G->self, fld::angles, 476955, QV(OFS_RETURN));
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 476958, G->time + 0.200000003f);
	// self.think = ad_Steer_HomingMissile;
	QSETI(G->self, fld::think, 476960, G->ad_Steer_HomingMissile);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1156
void ad_Launch_HomingMissile (glm::vec3 ad_orgofs, glm::vec3 ad_targofs, float ad_proj_type, float ad_proj_speed)
{
	QCPP_ENTERF(10243, 2);
	float ad_dist, ad_flytime, t0;
	glm::vec3 ad_org, ad_dir, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// if (ad_entity_pcontent(ad_org)) return;
	t0 = qc::ad_entity_pcontent(ad_org) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.owner = ad_newmis.ad_oldenemy = self;
	QSETI(G->ad_newmis, fld::ad_oldenemy, 476976, G->self);
	QSETI(G->ad_newmis, fld::owner, 476978, G->self);
	// ad_newmis.classname = "proj_rocket";  // obj name, not really used anymore
	QSETI(G->ad_newmis, fld::classname, 476980, QSTR(67645, "proj_rocket"));
	// ad_newmis.ad_classtype = ad_proj_type;   // Class type number, quick identity
	QSETF(G->ad_newmis, fld::ad_classtype, 476982, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJROCKETS;  // Ammo type
	QSETF(G->ad_newmis, fld::ad_classgroup, 476984, G->ad_PARTICLE_STYLE_SRING);
	// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Default = large collision
	QSETF(G->ad_newmis, fld::movetype, 476986, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// ad_newmis.enemy = self.enemy;    // Used for homing target
	QSETI(G->ad_newmis, fld::enemy, 476989, E(G->self)->enemy);
	// ad_newmis.v_angle = ad_targofs;    // Store for later
	QSETV3(G->ad_newmis, fld::v_angle, 476991, ad_targofs);
	// ad_dir = normalize((self.enemy.origin + ad_newmis.v_angle) - ad_org);
	ad_dir = qbi::normalize((E(E(G->self)->enemy)->origin + E(G->ad_newmis)->v_angle) - ad_org);
	// ad_dist = vlen (self.enemy.origin - ad_org);
	ad_dist = qbi::vlen(E(E(G->self)->enemy)->origin - ad_org);
	// ad_flytime = ad_dist * 0.002;
	ad_flytime = ad_dist * 0.00200000009f;
	// if (ad_flytime < 0.1) ad_flytime = 0.1;
	if (ad_flytime < 0.100000001f)
	{
		ad_flytime = 0.100000001f;
	}
	// ad_newmis.solid = ad_SOLID_BBOX;
	QSETF(G->ad_newmis, fld::solid, 477009, G->VR_ATT_DAGGER_);
	// ad_newmis.touch = ad_Touch_HomingMissile;
	QSETI(G->ad_newmis, fld::touch, 477011, G->ad_Touch_HomingMissile);
	// ad_newmis.nextthink = ad_flytime + time;
	QSETF(G->ad_newmis, fld::nextthink, 477014, ad_flytime + G->time);
	// ad_newmis.think = ad_Steer_HomingMissile;
	QSETI(G->ad_newmis, fld::think, 477016, G->ad_Steer_HomingMissile);
	// ad_newmis.ad_attack_speed = ad_proj_speed;
	QSETF(G->ad_newmis, fld::ad_attack_speed, 477018, ad_proj_speed);
	// if (self.ad_no_trackondeath == ad_NEGATIVE) ad_newmis.ad_no_trackondeath = ad_FALSE;
	if (E(G->self)->ad_no_trackondeath == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		QSETF(G->ad_newmis, fld::ad_no_trackondeath, 477023, 0.0f);
		// else if (self.ad_no_trackondeath == ad_TRUE) ad_newmis.ad_no_trackondeath = ad_TRUE;
	}
	else if (E(G->self)->ad_no_trackondeath == G->TRUE_)
	{
		QSETF(G->ad_newmis, fld::ad_no_trackondeath, 477029, G->TRUE_);
		// else if (ad_map_notrackondeath == ad_TRUE) ad_newmis.ad_no_trackondeath = ad_TRUE;
	}
	else if (G->ad_map_notrackondeath == G->TRUE_)
	{
		QSETF(G->ad_newmis, fld::ad_no_trackondeath, 477034, G->TRUE_);
		// else ad_newmis.ad_no_trackondeath = ad_FALSE;
	}
	else
	{
		QSETF(G->ad_newmis, fld::ad_no_trackondeath, 477037, 0.0f);
		// ad_newmis.waitmin = time + 3;
	}
	QSETF(G->ad_newmis, fld::waitmin, 477040, G->time + 3.0f);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous;
	QSETF(G->ad_newmis, fld::ad_poisonous, 477044, E(E(G->ad_newmis)->owner)->ad_poisonous);
	// if (ad_proj_type == ad_CT_PROJ_SHAL) {
	if (ad_proj_type == G->ad_CT_PROJ_SHAL)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_SHALGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SHALGRN);
			// else setmodel(ad_newmis, ad_MODEL_PROJ_SHAL);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SHAL);
			// ad_newmis.ad_dpp_name = ad_DPP_TEVORESPIKE;
		}
		QSETI(G->ad_newmis, fld::ad_dpp_name, 477058, G->ad_DPP_TEVORESPIKE);
		// else if (ad_proj_type == ad_CT_PROJ_SERG) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SERG)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_SHALGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SHALGRN);
			// else setmodel(ad_newmis, ad_MODEL_PROJ_SERG);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SERG);
			// ad_newmis.ad_dpp_name = ad_DPP_TEEXPLODE;
		}
		QSETI(G->ad_newmis, fld::ad_dpp_name, 477073, G->ad_DPP_TEEXPLODE);
		// else if (ad_proj_type == ad_CT_PROJ_SHUB1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SHUB1)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_SHUB1);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SHUB1);
		// ad_newmis.ad_dpp_name = ad_DPP_TEEXPLODE;
		QSETI(G->ad_newmis, fld::ad_dpp_name, 477081, G->ad_DPP_TEEXPLODE);
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// ad_dir = v_up*0.5;
		ad_dir = G->v_up * 0.5f;
	}
	// ad_newmis.ad_attack_track = ad_dir;
	QSETV3(G->ad_newmis, fld::ad_attack_track, 477086, ad_dir);
	// ad_newmis.velocity = ad_newmis.ad_attack_track * ad_newmis.ad_attack_speed;
	v0 = E(G->ad_newmis)->ad_attack_track * E(G->ad_newmis)->ad_attack_speed;
	QSETV3(G->ad_newmis, fld::velocity, 477091, v0);
	// ad_newmis.angles = vectoangles(self.velocity);
	QBUILTIN(qb::vectoangles, E(G->self)->velocity);
	QSETV3(G->ad_newmis, fld::angles, 477095, QV(OFS_RETURN));
	// ad_newmis.avelocity = ad_vecrand(100,200,ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
	QSETV3(G->ad_newmis, fld::avelocity, 477101, QV(OFS_RETURN));
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1241
void ad_Touch_Missile ()
{
	QCPP_ENTERF(10244, 3);
	float ad_lavadmg = F(77220); // (read before written on a path: the VM's slot)
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t0))
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_oldenemy) {  // stop packs of owners killing each other
	if (E(G->self)->ad_oldenemy)
	{
		// if (other.ad_classtype == self.ad_oldenemy.ad_classtype) return; }
		t1 = QI(E(E(G->self)->ad_oldenemy)->ad_classtype);
		if (E(G->other)->ad_classtype == QF(t1))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_classtype == ad_CT_PROJ_SKULLW && self.ad_th_updmissile != ad_SUB_Null) {
	}
	t0 = E(G->self)->ad_classtype == G->ad_CT_PROJ_SKULLW;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_th_updmissile != G->ad_SUB_Null);
	}
	if (t0 && QF(t1))
	{
		// self.ad_th_updmissile(); return; }
		QCALLD(E(G->self)->ad_th_updmissile);
		QCPP_LEAVE(); return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if (ad_ai_immunebreakable(self.owner, other)) {
	t0 = qc::ad_ai_immunebreakable(QI(QF(E(G->self)->owner)), G->other) != 0.0f;
	if (QI(t0))
	{
		// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE,self.origin,ad_SOUND_RESIST_ROCKET);
		qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, E(G->self)->origin, G->ad_SOUND_RESIST_ROCKET);
		// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
		// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 250.0f);
		}
		// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 300.0f, 50.0f, 150.0f);
		}
		// else {
		// if (ad_ai_foundbreakable(self.owner, other, ad_TRUE) && other.ad_brktrigmissile != 0) {
	}
	else
	{
		t0 = qc::ad_ai_foundbreakable(QI(QF(E(G->self)->owner)), G->other, G->TRUE_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->other)->ad_brktrigmissile != 0.0f);
		}
		if (t0 && QF(t1))
		{
			// ad_trigger_ent(other, self.owner);
			qc::ad_trigger_ent(G->other, QI(QF(E(G->self)->owner)));
			// else {
			// if (self.ad_classtype == ad_CT_PROJ_ROCKET) self.pos1 = ad_DAMAGE_RLPLAYER;
		}
		else
		{
			if (E(G->self)->ad_classtype == G->ad_CT_PROJ_ROCKET)
			{
				QSETV3(G->self, fld::pos1, 477201, G->ad_DAMAGE_RLPLAYER);
				// else if (self.ad_classtype == ad_CT_PROJ_LAVA) {self.pos1 = ad_DAMAGE_RLPLAYER; ad_lavadmg=ad_TRUE;}
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_LAVA)
			{
				QSETV3(G->self, fld::pos1, 477207, G->ad_DAMAGE_RLPLAYER);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_CHTHON) {self.pos1 = self.owner.pos2; ad_lavadmg=ad_TRUE;}
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_CHTHON)
			{
				v0 = E(E(G->self)->owner)->pos2;
				QSETV3(G->self, fld::pos1, 477216, v0);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_FIRETOP) {self.pos1 = ad_DAMAGE_RLFIRETOP; ad_lavadmg=ad_TRUE;}
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_FIRETOP)
			{
				QSETV3(G->self, fld::pos1, 477223, G->ad_DAMAGE_RLFIRETOP);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_EIDO1) self.pos1 = ad_DAMAGE_RLEIDO;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_EIDO1)
			{
				QSETV3(G->self, fld::pos1, 477230, G->ad_DAMAGE_RLEIDO);
				// else if (self.ad_classtype == ad_CT_PROJ_ICEG1) self.pos1 = ad_DAMAGE_RLICEG;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_ICEG1)
			{
				QSETV3(G->self, fld::pos1, 477236, G->ad_DAMAGE_RLICEG);
				// else if (self.ad_classtype == ad_CT_PROJ_BLORD2) self.pos1 = ad_DAMAGE_RLBLORD;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_BLORD2)
			{
				QSETV3(G->self, fld::pos1, 477242, G->ad_DAMAGE_RLBLORD);
				// else if (self.ad_classtype == ad_CT_PROJ_BLORD) {
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_BLORD)
			{
				// self.pos1 = ad_DAMAGE_RLBLORD;
				QSETV3(G->self, fld::pos1, 477248, G->ad_DAMAGE_RLBLORD);
				// self.oldorigin = self.origin;
				QSETV3(G->self, fld::oldorigin, 477251, E(G->self)->origin);
				// self.origin = self.origin - 8*normalize(self.velocity);
				v0 = E(G->self)->origin;
				v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
				QSETV3(G->self, fld::origin, 477258, v0 - v1);
				// self.ad_gib1mdl = ad_MODEL_PROJ_BLORD1S;
				QSETI(G->self, fld::ad_gib1mdl, 477260, G->ad_MODEL_PROJ_BLORD1S);
				// self.ad_gib1frame = 9;
				QSETF(G->self, fld::ad_gib1frame, 477262, 9.0f);
				// ad_ThrowGib(11, rint(0.5 + random()*3) );
				t0 = qbi::random() * 3.0f;
				F(OFS_RETURN) = qbi::rint(0.5f + t0);
				qc::ad_ThrowGib(11.0f, F(OFS_RETURN));
				// self.origin = self.oldorigin;
				QSETV3(G->self, fld::origin, 477272, E(G->self)->oldorigin);
				// else if (self.ad_classtype == ad_CT_PROJ_ARMY) self.pos1 = ad_DAMAGE_RLARMY;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_ARMY)
			{
				QSETV3(G->self, fld::pos1, 477278, G->ad_DAMAGE_RLARMY);
				// else if (self.ad_classtype == ad_CT_PROJ_SWEEP1) self.pos1 = ad_DAMAGE_RLSWEEPER;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SWEEP1)
			{
				QSETV3(G->self, fld::pos1, 477284, G->ad_DAMAGE_RLSWEEPER);
				// else if (self.ad_classtype == ad_CT_PROJ_DGUARDQ) {self.pos1 = ad_DAMAGE_RLDGUARDQ; ad_lavadmg=ad_TRUE;}
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_DGUARDQ)
			{
				QSETV3(G->self, fld::pos1, 477290, G->ad_DAMAGE_RLDGUARDQ);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_DROLE) {self.pos1 = ad_DAMAGE_RLDROLE; ad_lavadmg=ad_TRUE;}
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_DROLE)
			{
				QSETV3(G->self, fld::pos1, 477297, G->ad_DAMAGE_RLDROLE);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_FURY1) self.pos1 = ad_DAMAGE_RLFURY;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_FURY1)
			{
				QSETV3(G->self, fld::pos1, 477304, G->ad_DAMAGE_RLICEG);
				// else if (self.ad_classtype == ad_CT_PROJ_DPRINCE1) self.pos1 = ad_DAMAGE_RLDPRINCE;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_DPRINCE1)
			{
				QSETV3(G->self, fld::pos1, 477310, G->ad_DAMAGE_RLICEG);
				// else if (self.ad_classtype == ad_CT_PROJ_GARG) {self.pos1 = ad_DAMAGE_RLGARG; ad_lavadmg=ad_TRUE;}
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_GARG)
			{
				QSETV3(G->self, fld::pos1, 477316, G->ad_DAMAGE_RLBLORD);
				ad_lavadmg = G->TRUE_;
				// else if (self.ad_classtype == ad_CT_PROJ_JIM2) self.pos1 = ad_DAMAGE_RLJIM2;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_JIM2)
			{
				QSETV3(G->self, fld::pos1, 477323, G->ad_DAMAGE_RLEIDO);
				// else if (self.ad_classtype == ad_CT_PROJ_SKULLW) self.pos1 = ad_DAMAGE_RLSKULLW;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SKULLW)
			{
				QSETV3(G->self, fld::pos1, 477329, G->ad_DAMAGE_RLSKULLW);
				// else if (self.ad_classtype == ad_CT_PROJ_DEFLECT1) self.pos1 = ad_DAMAGE_RLDEFLECT;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_DEFLECT1)
			{
				QSETV3(G->self, fld::pos1, 477335, G->ad_DAMAGE_RLSKULLW);
				// else if (self.ad_classtype == ad_CT_PROJ_SEEKER) self.pos1 = ad_DAMAGE_RLSEEKER;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_SEEKER)
			{
				QSETV3(G->self, fld::pos1, 477341, G->ad_DAMAGE_RLEIDO);
				// else if (self.ad_classtype == ad_CT_PROJ_MAMMOTH) self.pos1 = ad_DAMAGE_RLMAMMOTH;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_MAMMOTH)
			{
				QSETV3(G->self, fld::pos1, 477347, G->ad_DAMAGE_RLSWEEPER);
				// else if (self.ad_classtype == ad_CT_PROJ_JUDGER) self.pos1 = ad_DAMAGE_RLJUDGE;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_JUDGER)
			{
				QSETV3(G->self, fld::pos1, 477353, G->ad_DAMAGE_RLSWEEPER);
				// else if (self.ad_classtype == ad_CT_PROJ_JUSTICER) self.pos1 = ad_DAMAGE_RLJUDGE;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_JUSTICER)
			{
				QSETV3(G->self, fld::pos1, 477359, G->ad_DAMAGE_RLSWEEPER);
				// else if (self.ad_classtype == ad_CT_PROJ_RAINDEER) self.pos1 = ad_DAMAGE_RLRAINDEER;
			}
			else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_RAINDEER)
			{
				QSETV3(G->self, fld::pos1, 477365, G->ad_DAMAGE_RLICEG);
			}
			// if (other.ad_classgroup == ad_CG_ZOMBIE) {
			if (E(G->other)->ad_classgroup == G->ad_CG_ZOMBIE)
			{
				// if (self.pos1_x < ad_DAMAGE_RLKILLZOM) self.pos1_x = ad_DAMAGE_RLKILLZOM;
				if (E(G->self)->pos1.x < G->VR_MELEE_TIPJUMP_)
				{
					QSETF(G->self, fld::pos1, 477373, G->VR_MELEE_TIPJUMP_);
				}
				// self.dmg = self.pos1_x + (random() * self.pos1_y);
			}
			t0 = E(G->self)->pos1.x;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * E(G->self)->pos1.y);
			QSETF(G->self, fld::dmg, 477380, t0);
			// if (other.ad_resist_rockets != 0)
			if (E(G->other)->ad_resist_rockets != 0.0f)
			{
				// self.dmg = ad_Resist_Damage(other, ad_IT_ROCKETS, self.dmg);
				F(OFS_RETURN) = qc::ad_Resist_Damage(G->other, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_, E(G->self)->dmg);
				QSETF(G->self, fld::dmg, 477389, F(OFS_RETURN));
			}
			// if (other.flags & ad_FL_CLIENT && other.ad_moditems & ad_IT_ARTLAVASHIELD && ad_lavadmg == ad_TRUE) {
			t0 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				t1 = QI((float)((int)E(G->other)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
			}
			t0 = t0 && QF(t1);
			if (t0 && (ad_lavadmg == G->TRUE_))
			{
				// ad_PlayLavaShieldSound(other);
				qc::ad_PlayLavaShieldSound(G->other);
				// self.dmg = floor(self.dmg * 0.5);
				F(OFS_RETURN) = qbi::floor(E(G->self)->dmg * 0.5f);
				QSETF(G->self, fld::dmg, 477406, F(OFS_RETURN));
				// if (self.dmg <= 0) self.dmg = 0;
				if (E(G->self)->dmg <= 0.0f)
				{
					QSETF(G->self, fld::dmg, 477411, 0.0f);
				}
				// if (other.flags & ad_FL_CLIENT && other.ad_moditems & ad_IT_ARTBLASTBELT) {
			}
			t0 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				t1 = QI((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			}
			if (t0 && QF(t1))
			{
				// ad_PlayBlastBeltSound(other); // Play impact sound
				qc::ad_PlayBlastBeltSound(G->other);
				// if (other.health > 0) {
				if (E(G->other)->health > 0.0f)
				{
					// if (self.dmg <= 0 && self.pos1_z > 0)
					t0 = E(G->self)->dmg <= 0.0f;
					if (QI(t0))
					{
						t1 = QI(E(G->self)->pos1.z > 0.0f);
					}
					if (t0 && QF(t1))
					{
						// ad_T_Damage (other, self, self.owner, self.pos1_z*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
						qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->pos1.z * G->cVR_Forcegrab_AfterFoe, G->TRUE_);
						// else if (self.dmg > 0)
					}
					else if (E(G->self)->dmg > 0.0f)
					{
						// ad_T_Damage (other, self, self.owner, self.dmg*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
						qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg * G->cVR_Forcegrab_AfterFoe, G->TRUE_);
					}
					// if (self.pos1_z > 0)
				}
				if (E(G->self)->pos1.z > 0.0f)
				{
					// ad_T_RadiusDamage (self, self.owner, self.pos1_z, other, ad_DAMAGEALL);
					qc::ad_T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), E(G->self)->pos1.z, G->other, G->FL_CLIENT_);
				}
				// else {
				// if (self.dmg > 0 && other.health > 0)
			}
			else
			{
				t0 = E(G->self)->dmg > 0.0f;
				if (QI(t0))
				{
					t1 = QI(E(G->other)->health > 0.0f);
				}
				if (t0 && QF(t1))
				{
					// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
					qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->TRUE_);
				}
				// if (self.pos1_z > 0)
				if (E(G->self)->pos1.z > 0.0f)
				{
					// ad_T_RadiusDamage (self, self.owner, self.pos1_z, other, ad_DAMAGEALL);
					qc::ad_T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), E(G->self)->pos1.z, G->other, G->FL_CLIENT_);
				}
				// if (other.ad_resist_rockets > 0) ad_Resist_Rockets(other, self.origin);
			}
		}
		if (E(G->other)->ad_resist_rockets > 0.0f)
		{
			qc::ad_Resist_Rockets(G->other, E(G->self)->origin);
			// else {
			// if (self.ad_poisonous == ad_TRUE) {
		}
		else
		{
			if (E(G->self)->ad_poisonous == G->TRUE_)
			{
				// self.height = ad_EXPLODE_POISON_MED;
				QSETF(G->self, fld::height, 477495, G->VR_GUARD_NEAR_);
				// ad_PoisonDeBuff(other);
				qc::ad_PoisonDeBuff(G->other);
			}
			// self.origin = self.origin - 8*normalize(self.velocity);
			v0 = E(G->self)->origin;
			v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
			QSETV3(G->self, fld::origin, 477504, v0 - v1);
			// if (self.height < ad_EXPLODE_PLASMA_SMALL) {
			if (E(G->self)->height < G->IID_WETSUIT_)
			{
				// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
				qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
				// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
				qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
				qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
				qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
				// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
				qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			}
			// if (self.noise == "") self.noise = ad_SOUND_REXP3;
			if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
			{
				QSETI(G->self, fld::noise, 477527, G->ad_SOUND_REXP3);
			}
			// ad_SpawnExplosion(self.height, self.origin, self.noise);
			qc::ad_SpawnExplosion(E(G->self)->height, E(G->self)->origin, QI(QF(E(G->self)->noise)));
			// ad_entity_remove(self, 1);
		}
	}
	qc::ad_entity_remove(G->self, 1.0f);
	// VR_Proj_End();
	qc::VR_Proj_End();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1407
void ad_Puff_Missile ()
{
	QCPP_ENTERF(10245, 4);
	// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.origin, "");
	QSETV(OFS_PARM1, E(G->self)->origin);
	F(OFS_PARM0) = G->IID_EARTHQUAKE_;
	I(OFS_PARM2) = QSTR(53425, "");
	QCPP_CALL(477541, 3, qct::ad_SpawnExplosion);
	// ad_entity_remove(self, 0.1);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 0.100000001f;
	QCPP_CALL(477544, 2, qct::ad_entity_remove);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1414
void ad_T_MissileTouch ()
{
	QCPP_ENTERF(10246, 1);
	// void() ad_T_MissileTouch = { ad_Touch_Missile(); };
	QCPP_CALL(477546, 0, qct::ad_Touch_Missile);
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1418
void ad_Steer_LimitedMissile ()
{
	QCPP_ENTERF(10247, 2);
	float ad_veclen, ad_vecdist, t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (ad_intermission_running > 0) { ad_Puff_Missile(); return; }
	if (G->ad_intermission_running > 0.0f)
	{
		qc::ad_Puff_Missile();
		QCPP_LEAVE(); return;
	}
	// if (ad_cinematic_running > 0) { ad_Puff_Missile(); return; }
	if (G->ad_cinematic_running > 0.0f)
	{
		qc::ad_Puff_Missile();
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished < time) {
	if (E(G->self)->ad_attack_finished < G->time)
	{
		// if (self.ad_part_qctrail == 0) ad_Puff_Missile();
		if (E(G->self)->ad_part_qctrail == 0.0f)
		{
			qc::ad_Puff_Missile();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_instant == ad_TRUE && self.noise1 != "")
	t0 = E(G->self)->ad_attack_instant == G->TRUE_;
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// sound (self, ad_CHAN_WEAPON, self.noise1, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	}
	// self.ad_attack_instant = ad_FALSE;
	QSETF(G->self, fld::ad_attack_instant, 477577, 0.0f);
	// if (self.owner.health < 1) self.ad_attack_disabled = ad_TRUE;
	if (E(E(G->self)->owner)->health < 1.0f)
	{
		QSETF(G->self, fld::ad_attack_disabled, 477583, G->TRUE_);
		// else if (self.enemy.health < 1) self.ad_attack_disabled = ad_TRUE;
	}
	else if (E(E(G->self)->enemy)->health < 1.0f)
	{
		QSETF(G->self, fld::ad_attack_disabled, 477590, G->TRUE_);
	}
	// self.think = ad_Steer_LimitedMissile;
	QSETI(G->self, fld::think, 477592, G->ad_Steer_LimitedMissile);
	// self.nextthink =  time + 0.2;
	QSETF(G->self, fld::nextthink, 477595, G->time + 0.200000003f);
	// self.count = self.count + 1;
	QSETF(G->self, fld::count, 477599, E(G->self)->count + 1.0f);
	// if ( self.count > (5 + (ad_skill*5)) ) self.ad_attack_disabled = ad_TRUE;
	if (E(G->self)->count > (5.0f + (G->ad_skill * 5.0f)))
	{
		QSETF(G->self, fld::ad_attack_disabled, 477606, G->TRUE_);
	}
	// if (!self.ad_attack_disabled) {
	if (!QI(E(G->self)->ad_attack_disabled))
	{
		// ad_veclen = vlen(self.enemy.origin - self.origin);
		ad_veclen = qbi::vlen(E(E(G->self)->enemy)->origin - E(G->self)->origin);
		// ad_vecdist = ad_SPEED_ROCSTEERDIS - (ad_skill * ad_SPEED_ROCSTEERDISSKILL);
		ad_vecdist = G->ad_SPEED_ROCSTEERDIS - (G->ad_skill * G->VR_MELEE_JUMP_);
		// if (ad_veclen < ad_vecdist) self.ad_attack_disabled = ad_TRUE;
		if (ad_veclen < ad_vecdist)
		{
			QSETF(G->self, fld::ad_attack_disabled, 477620, G->TRUE_);
			// else {
			// traceline(self.owner.origin + self.ad_attack_offset, self.ad_attack_origin, ad_TRUE, self.owner);
		}
		else
		{
			QBUILTIN(qb::traceline, E(E(G->self)->owner)->origin + E(G->self)->ad_attack_offset, E(G->self)->ad_attack_origin, G->TRUE_, QF(E(G->self)->owner));
			// if (trace_fraction == 1) {
			if (G->trace_fraction == 1.0f)
			{
				// self.ad_attack_origin = self.enemy.origin;
				v0 = E(E(G->self)->enemy)->origin;
				QSETV3(G->self, fld::ad_attack_origin, 477636, v0);
				// self.ad_attack_track = self.ad_attack_origin - self.origin;
				QSETV3(G->self, fld::ad_attack_track, 477641, E(G->self)->ad_attack_origin - E(G->self)->origin);
				// if (self.ad_attack_steering < 1) {
				if (E(G->self)->ad_attack_steering < 1.0f)
				{
					// self.ad_attack_track = self.ad_attack_track * self.ad_attack_steering;
					v0 = E(G->self)->ad_attack_track * E(G->self)->ad_attack_steering;
					QSETV3(G->self, fld::ad_attack_track, 477649, v0);
					// self.ad_attack_steering = self.ad_attack_steering + ad_SPEED_ROCSTEERINCACC;
					QSETF(G->self, fld::ad_attack_steering, 477653, E(G->self)->ad_attack_steering + G->VR_MELEE_RELOAD_FROM_);
				}
				// self.ad_attack_track = normalize(self.ad_attack_track);
				QSETV(OFS_RETURN, qbi::normalize(E(G->self)->ad_attack_track));
				QSETV3(G->self, fld::ad_attack_track, 477657, QV(OFS_RETURN));
				// else self.ad_attack_disabled = ad_TRUE;
			}
			else
			{
				QSETF(G->self, fld::ad_attack_disabled, 477660, G->TRUE_);
				// if (self.ad_attack_speed < self.ad_attack_maxspeed) {
			}
		}
	}
	if (E(G->self)->ad_attack_speed < E(G->self)->ad_attack_maxspeed)
	{
		// self.ad_attack_speed = self.ad_attack_speed + ad_SPEED_ROCSTEERINC + (ad_skill * ad_SPEED_ROCSTEERINCSKILL);
		t0 = (E(G->self)->ad_attack_speed + G->ad_PARTICLE_STYLE_FLAMES) + (G->ad_skill * G->MOVETYPE_BOUNCE_);
		QSETF(G->self, fld::ad_attack_speed, 477670, t0);
		// if (self.ad_attack_speed > self.ad_attack_maxspeed) self.ad_attack_speed = self.ad_attack_maxspeed;
		if (E(G->self)->ad_attack_speed > E(G->self)->ad_attack_maxspeed)
		{
			QSETF(G->self, fld::ad_attack_speed, 477677, E(G->self)->ad_attack_maxspeed);
		}
		// self.velocity = self.ad_attack_track * self.ad_attack_speed;
	}
	v0 = E(G->self)->ad_attack_track * E(G->self)->ad_attack_speed;
	QSETV3(G->self, fld::velocity, 477682, v0);
	// if (self.ad_attack_angle) self.angles = vectoangles(self.velocity);
	if (E(G->self)->ad_attack_angle != 0.0f)
	{
		QBUILTIN(qb::vectoangles, E(G->self)->velocity);
		QSETV3(G->self, fld::angles, 477689, QV(OFS_RETURN));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1517
void ad_Launch_Missile (glm::vec3 ad_org, glm::vec3 ad_dir, glm::vec3 ad_avel, float ad_proj_type, float ad_proj_speed)
{
	QCPP_ENTERF(10248, 3);
	float t0;
	glm::vec3 v0;
	// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend(ad_dir, G->TRUE_);
	// if (ad_entity_pcontent(ad_org)) return;
	t0 = qc::ad_entity_pcontent(ad_org) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.owner = self;
	QSETI(G->ad_newmis, fld::owner, 477703, G->self);
	// ad_newmis.classname = "proj_rocket"; // obj name, not really used anymore
	QSETI(G->ad_newmis, fld::classname, 477705, QSTR(67645, "proj_rocket"));
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	QSETF(G->ad_newmis, fld::ad_classtype, 477707, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJROCKETS; // Ammo type
	QSETF(G->ad_newmis, fld::ad_classgroup, 477709, G->ad_PARTICLE_STYLE_SRING);
	// if (self.ad_classtype == ad_CT_PLAYER) {
	if (E(G->self)->ad_classtype == G->AID_PLASMA_)
	{
		// if (ad_playerprojsize == 0)
		if (G->ad_playerprojsize == 0.0f)
		{
			// ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE; // Large collision
			QSETF(G->ad_newmis, fld::movetype, 477716, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// else ad_newmis.movetype = ad_MOVETYPE_FLY;  // Small collision
		}
		else
		{
			QSETF(G->ad_newmis, fld::movetype, 477719, G->AID_LAVA_NAILS_);
			// else {
			// ad_newmis.movetype = ad_MOVETYPE_FLY;
		}
	}
	else
	{
		QSETF(G->ad_newmis, fld::movetype, 477722, G->AID_LAVA_NAILS_);
		// if (self.ad_classtype == ad_CT_MONGARGOYLE) ad_newmis.ad_oldenemy = self;
		if (E(G->self)->ad_classtype == G->ad_CT_MONGARGOYLE)
		{
			QSETI(G->ad_newmis, fld::ad_oldenemy, 477727, G->self);
		}
		// ad_newmis.solid = ad_SOLID_BBOX; VR_Proj_Mark(ad_newmis); // Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	}
	QSETF(G->ad_newmis, fld::solid, 477729, G->VR_ATT_DAGGER_);
	qc::VR_Proj_Mark(G->ad_newmis);
	// ad_newmis.touch = ad_Touch_Missile;    // Default touch/impact
	QSETI(G->ad_newmis, fld::touch, 477733, G->ad_Touch_Missile);
	// ad_newmis.height = ad_EXPLODE_SMALL;    // Default impact sound
	QSETF(G->ad_newmis, fld::height, 477735, G->TRUE_);
	// ad_newmis.ad_attack_speed = ad_newmis.ad_attack_maxspeed = ad_proj_speed; // current/max speed
	QSETF(G->ad_newmis, fld::ad_attack_maxspeed, 477737, ad_proj_speed);
	QSETF(G->ad_newmis, fld::ad_attack_speed, 477739, ad_proj_speed);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous; // Take poison from owner (firing)
	QSETF(G->ad_newmis, fld::ad_poisonous, 477743, E(E(G->ad_newmis)->owner)->ad_poisonous);
	// ad_newmis.ad_attack_finished = time + ad_LIFE_ROCKET;// Used later for steering
	QSETF(G->ad_newmis, fld::ad_attack_finished, 477746, G->time + G->AID_LAVA_NAILS_);
	// ad_newmis.nextthink = ad_newmis.ad_attack_finished; // End of projectile life
	QSETF(G->ad_newmis, fld::nextthink, 477749, E(G->ad_newmis)->ad_attack_finished);
	// ad_newmis.think = ad_SUB_Remove;
	QSETI(G->ad_newmis, fld::think, 477751, G->ad_SUB_Remove);
	// if (ad_proj_type == ad_CT_PROJ_ROCKET) setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
	if (ad_proj_type == G->ad_CT_PROJ_ROCKET)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ROCKET);
		// else if (ad_proj_type == ad_CT_PROJ_GARG) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_GARG)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_GARGOYLEGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GARGOYLEGRN);
			// else setmodel(ad_newmis, ad_MODEL_PROJ_GARGOYLE);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GARGOYLE);
			// else if (ad_proj_type == ad_CT_PROJ_FURY1) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_FURY1)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_SHALGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SHALGRN);
			// else setmodel(ad_newmis, ad_MODEL_PROJ_FURY1);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_FURY1);
			// else if (ad_proj_type == ad_CT_PROJ_SKULLW) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SKULLW)
	{
		// if (ad_newmis.ad_poisonous) {
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			// setmodel (ad_newmis, ad_MODEL_PROJ_SWSKULLP);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SWSKULLP);
			// ad_newmis.ad_th_updmissile = self.ad_th_updmissile;
			QSETI(G->ad_newmis, fld::ad_th_updmissile, 477794, E(G->self)->ad_th_updmissile);
			// else {
			// setmodel(ad_newmis, ad_MODEL_PROJ_SWSKULL);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SWSKULL);
			// ad_newmis.ad_th_updmissile = ad_SUB_Null;
			QSETI(G->ad_newmis, fld::ad_th_updmissile, 477800, G->ad_SUB_Null);
			// else if (ad_proj_type == ad_CT_PROJ_DGUARDQ) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DGUARDQ)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_DGUARDQ);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_DGUARDQ);
		// ad_newmis.noise = "dguard/hit.wav";
		QSETI(G->ad_newmis, fld::noise, 477808, QSTR(67646, "dguard/hit.wav"));
		// else if (ad_proj_type == ad_CT_PROJ_DROLE) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DROLE)
	{
		// if (ad_newmis.ad_poisonous) setmodel (ad_newmis, ad_MODEL_PROJ_DROLEGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_DROLEGRN);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_DROLE);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_DROLE);
			// ad_newmis.noise = "drole/r_explode.wav";
		}
		QSETI(G->ad_newmis, fld::noise, 477823, QSTR(67647, "drole/r_explode.wav"));
		// ad_newmis.nextthink = time + 0.025;
		QSETF(G->ad_newmis, fld::nextthink, 477826, G->time + 0.0250000004f);
		// ad_newmis.think = self.ad_th_updmissile;
		QSETI(G->ad_newmis, fld::think, 477829, E(G->self)->ad_th_updmissile);
		// else if (ad_proj_type == ad_CT_PROJ_RAINDEER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_RAINDEER)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_RAIND);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_RAIND);
		// ad_newmis.noise = "xmas/raindeer/hit.wav";
		QSETI(G->ad_newmis, fld::noise, 477837, QSTR(67648, "xmas/raindeer/hit.wav"));
		// else if (ad_proj_type == ad_CT_PROJ_BLORD) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_BLORD)
	{
		// if (self.spawnflags & ad_MON_BOGL_STRONG) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_newmis.ad_classtype = ad_CT_PROJ_BLORD2;
			QSETF(G->ad_newmis, fld::ad_classtype, 477846, G->ad_CT_PROJ_BLORD2);
			// setmodel (ad_newmis, ad_MODEL_PROJ_BLORD2B);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BLORD2B);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_BLORD1B);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BLORD1B);
			// ad_newmis.frame = 7; // Large size
		}
		QSETF(G->ad_newmis, fld::frame, 477855, 7.0f);
		// ad_newmis.noise = "boglord/slime_explode.wav";
		QSETI(G->ad_newmis, fld::noise, 477857, QSTR(67649, "boglord/slime_explode.wav"));
		// else if (ad_proj_type == ad_CT_PROJ_JIM2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_JIM2)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ROCKET);
		// ad_newmis.noise = "jim/rocket_hit.wav";
		QSETI(G->ad_newmis, fld::noise, 477865, QSTR(67650, "jim/rocket_hit.wav"));
		// else if (ad_proj_type == ad_CT_PROJ_SEEKER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SEEKER)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ROCKET);
		// ad_newmis.noise = "seeker/rocket_hit.wav";
		QSETI(G->ad_newmis, fld::noise, 477873, QSTR(67651, "seeker/rocket_hit.wav"));
		// else if (ad_proj_type == ad_CT_PROJ_LAVA) setmodel (ad_newmis, ad_MODEL_PROJ_LAVA);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_LAVA)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LAVA);
		// else if (ad_proj_type == ad_CT_PROJ_FIRETOP) setmodel (ad_newmis, ad_MODEL_PROJ_LAVA);
	}
	else if (ad_proj_type == G->ad_CT_PROJ_FIRETOP)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LAVA);
		// else if (ad_proj_type == ad_CT_PROJ_CHTHON) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_CHTHON)
	{
		// if (self.spawnflags & ad_MON_CHTHON_GREEN) setmodel (ad_newmis, ad_MODEL_PROJ_SLIME);
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SLIME);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_LAVA);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_LAVA);
			// else if (ad_proj_type == ad_CT_PROJ_EIDO1) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_EIDO1)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_EIDO1);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_EIDO1);
		// ad_newmis.frame = 7;
		QSETF(G->ad_newmis, fld::frame, 477907, 7.0f);
		// if (random() < 0.5) ad_newmis.noise = "eidolon/rock_hit1.wav";
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETI(G->ad_newmis, fld::noise, 477912, QSTR(67652, "eidolon/rock_hit1.wav"));
			// else ad_newmis.noise = "eidolon/rock_hit2.wav";
		}
		else
		{
			QSETI(G->ad_newmis, fld::noise, 477915, QSTR(67653, "eidolon/rock_hit2.wav"));
			// if (random() < 0.5) ad_newmis.height = ad_EXPLODE_MED;
		}
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETF(G->ad_newmis, fld::height, 477920, G->VR_ATT_DAGGER_);
		}
		// else if (ad_proj_type == ad_CT_PROJ_ICEG1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_ICEG1)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_GSHARD);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GSHARD);
		// ad_newmis.noise = "golem/iceshard_impact.wav";
		QSETI(G->ad_newmis, fld::noise, 477928, QSTR(67654, "golem/iceshard_impact.wav"));
		// ad_newmis.height = ad_EXPLODE_ICE_BIG;
		QSETF(G->ad_newmis, fld::height, 477930, G->IID_MULTI_ROCKETS_);
		// ad_newmis.nextthink = time + 0.1;
		QSETF(G->ad_newmis, fld::nextthink, 477933, G->time + 0.100000001f);
		// ad_newmis.think = self.ad_th_updmissile;
		QSETI(G->ad_newmis, fld::think, 477936, E(G->self)->ad_th_updmissile);
		// ad_newmis.pos1 = self.enemy.origin;
		v0 = E(E(G->self)->enemy)->origin;
		QSETV3(G->ad_newmis, fld::pos1, 477940, v0);
		// else if (ad_proj_type == ad_CT_PROJ_ARMY) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_ARMY)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_ROCKETGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ROCKETGRN);
			// else setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ROCKET);
			// ad_newmis.noise = "soldier/rocket_hit.wav";
		}
		QSETI(G->ad_newmis, fld::noise, 477955, QSTR(67655, "soldier/rocket_hit.wav"));
		// ad_newmis.ad_attack_speed = 200;
		QSETF(G->ad_newmis, fld::ad_attack_speed, 477957, 200.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE;
		QSETF(G->ad_newmis, fld::ad_attack_rage, 477959, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE;
		QSETF(G->ad_newmis, fld::ad_attack_angle, 477961, G->TRUE_);
		// else if (ad_proj_type == ad_CT_PROJ_DEFLECT1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DEFLECT1)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_ROCKETGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ROCKETGRN);
			// else setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ROCKET);
			// ad_newmis.noise = "deflector/rocket_hit.wav";
		}
		QSETI(G->ad_newmis, fld::noise, 477976, QSTR(67656, "deflector/rocket_hit.wav"));
		// ad_newmis.ad_attack_speed = 200;
		QSETF(G->ad_newmis, fld::ad_attack_speed, 477978, 200.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		QSETF(G->ad_newmis, fld::ad_attack_rage, 477980, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE; // Rotate towards direction
		QSETF(G->ad_newmis, fld::ad_attack_angle, 477982, G->TRUE_);
		// else if (ad_proj_type == ad_CT_PROJ_DPRINCE1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_DPRINCE1)
	{
		// setmodel(ad_newmis, self.ad_attack_proj1);
		QBUILTIN(qb::setmodel, G->ad_newmis, QF(E(G->self)->ad_attack_proj1));
		// ad_newmis.ad_part_qctrail = ad_TRUE; // Custom trail
		QSETF(G->ad_newmis, fld::ad_part_qctrail, 477990, G->TRUE_);
		// ad_newmis.ad_part_style = self.ad_part_style;
		QSETF(G->ad_newmis, fld::ad_part_style, 477993, E(G->self)->ad_part_style);
		// ad_newmis.ad_part_trstyle = self.ad_part_trstyle;
		QSETF(G->ad_newmis, fld::ad_part_trstyle, 477996, E(G->self)->ad_part_trstyle);
		// ad_newmis.ad_dpp_name = self.ad_dpp_name;
		QSETI(G->ad_newmis, fld::ad_dpp_name, 477999, E(G->self)->ad_dpp_name);
		// ad_newmis.ad_attack_speed = 100;
		QSETF(G->ad_newmis, fld::ad_attack_speed, 478001, 100.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		QSETF(G->ad_newmis, fld::ad_attack_rage, 478003, G->TRUE_);
		// else if (ad_proj_type == ad_CT_PROJ_JUDGER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_JUDGER)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_JUDGER);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_JUDGER);
		// ad_newmis.noise = "judge/magic_hit.wav";
		QSETI(G->ad_newmis, fld::noise, 478011, QSTR(67657, "judge/magic_hit.wav"));
		// ad_newmis.ad_attack_speed = 100;
		QSETF(G->ad_newmis, fld::ad_attack_speed, 478013, 100.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		QSETF(G->ad_newmis, fld::ad_attack_rage, 478015, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE; // Rotate towards direction
		QSETF(G->ad_newmis, fld::ad_attack_angle, 478017, G->TRUE_);
		// ad_newmis.ad_attack_offset = '0 0 32'; // Really tall
		QSETV3(G->ad_newmis, fld::ad_attack_offset, 478019, glm::vec3(0.0f, 0.0f, 32.0f));
		// ad_newmis.ad_attack_steering = 0.5;
		QSETF(G->ad_newmis, fld::ad_attack_steering, 478021, 0.5f);
		// else if (ad_proj_type == ad_CT_PROJ_JUSTICER) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_JUSTICER)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_JUDGER);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_JUDGER);
		// else if (ad_proj_type == ad_CT_PROJ_MAMMOTH) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MAMMOTH)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_ROCKET);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ROCKET);
		// ad_newmis.noise = "mammoth/rocket_hit.wav";
		QSETI(G->ad_newmis, fld::noise, 478035, QSTR(67658, "mammoth/rocket_hit.wav"));
		// ad_newmis.ad_attack_speed = 200;
		QSETF(G->ad_newmis, fld::ad_attack_speed, 478037, 200.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		QSETF(G->ad_newmis, fld::ad_attack_rage, 478039, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE; // Rotate towards direction
		QSETF(G->ad_newmis, fld::ad_attack_angle, 478041, G->TRUE_);
		// else if (ad_proj_type == ad_CT_PROJ_SWEEP1) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SWEEP1)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_SWEEPER1);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SWEEPER1);
		// ad_newmis.noise = "sweeper/mine_hit.wav";
		QSETI(G->ad_newmis, fld::noise, 478049, QSTR(67659, "sweeper/mine_hit.wav"));
		// ad_newmis.ad_attack_instant = ad_TRUE;
		QSETF(G->ad_newmis, fld::ad_attack_instant, 478051, G->TRUE_);
		// ad_newmis.noise1 = "sweeper/mine_fire.wav";
		QSETI(G->ad_newmis, fld::noise1, 478053, QSTR(67660, "sweeper/mine_fire.wav"));
		// ad_newmis.ad_attack_speed = 200;
		QSETF(G->ad_newmis, fld::ad_attack_speed, 478055, 200.0f);
		// ad_newmis.ad_attack_rage = ad_TRUE; // Steering missile
		QSETF(G->ad_newmis, fld::ad_attack_rage, 478057, G->TRUE_);
		// ad_newmis.ad_attack_angle = ad_TRUE; // Rotate towards direction
		QSETF(G->ad_newmis, fld::ad_attack_angle, 478059, G->TRUE_);
	}
	// if (ad_newmis.ad_attack_rage == ad_TRUE) {
	if (E(G->ad_newmis)->ad_attack_rage == G->TRUE_)
	{
		// ad_newmis.ad_attack_track = ad_dir;
		QSETV3(G->ad_newmis, fld::ad_attack_track, 478064, ad_dir);
		// if (ad_newmis.ad_attack_steering == 0)
		if (E(G->ad_newmis)->ad_attack_steering == 0.0f)
		{
			// ad_newmis.ad_attack_steering = ad_SPEED_ROCSTEERBASE;
			QSETF(G->ad_newmis, fld::ad_attack_steering, 478069, G->VR_SLAP_RADIAL_);
		}
		// ad_newmis.enemy = ad_SUB_entEnemyTarget();
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		QSETI(G->ad_newmis, fld::enemy, 478072, I(OFS_RETURN));
		// ad_newmis.ad_attack_origin = ad_newmis.enemy.origin;
		v0 = E(E(G->ad_newmis)->enemy)->origin;
		QSETV3(G->ad_newmis, fld::ad_attack_origin, 478076, v0);
		// ad_newmis.ad_attack_disabled = ad_FALSE;
		QSETF(G->ad_newmis, fld::ad_attack_disabled, 478078, 0.0f);
		// ad_newmis.ad_part_exitpuff = ad_TRUE;
		QSETF(G->ad_newmis, fld::ad_part_exitpuff, 478080, G->TRUE_);
		// if (ad_newmis.ad_part_qctrail == ad_TRUE ) {
		if (E(G->ad_newmis)->ad_part_qctrail == G->TRUE_)
		{
			// ad_newmis.ad_part_secfunc = ad_Steer_LimitedMissile;
			QSETI(G->ad_newmis, fld::ad_part_secfunc, 478085, G->ad_Steer_LimitedMissile);
			// ad_newmis.ad_part_sectimer = time + 0.1;
			QSETF(G->ad_newmis, fld::ad_part_sectimer, 478088, G->time + 0.100000001f);
			// else {
			// ad_newmis.think = ad_Steer_LimitedMissile;
		}
		else
		{
			QSETI(G->ad_newmis, fld::think, 478091, G->ad_Steer_LimitedMissile);
			// ad_newmis.nextthink = time + 0.1;
			QSETF(G->ad_newmis, fld::nextthink, 478094, G->time + 0.100000001f);
			// ad_newmis.velocity = ad_dir * ad_newmis.ad_attack_maxspeed;
		}
	}
	v0 = ad_dir * E(G->ad_newmis)->ad_attack_maxspeed;
	QSETV3(G->ad_newmis, fld::velocity, 478098, v0);
	// ad_newmis.avelocity = ad_avel;
	QSETV3(G->ad_newmis, fld::avelocity, 478100, ad_avel);
	// ad_newmis.angles = vectoangles(ad_newmis.velocity);
	QBUILTIN(qb::vectoangles, E(G->ad_newmis)->velocity);
	QSETV3(G->ad_newmis, fld::angles, 478104, QV(OFS_RETURN));
	// ad_newmis.oldorigin = ad_newmis.origin = ad_org; // Save starting origin
	QSETV3(G->ad_newmis, fld::origin, 478106, ad_org);
	QSETV3(G->ad_newmis, fld::oldorigin, 478108, ad_org);
	// setorigin (ad_newmis, ad_newmis.origin);  // Move to start point
	QBUILTIN(qb::setorigin, G->ad_newmis, E(G->ad_newmis)->origin);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (ad_newmis.ad_part_qctrail == ad_TRUE ) {
	if (E(G->ad_newmis)->ad_part_qctrail == G->TRUE_)
	{
		// if (ad_ext_dppart && ad_newmis.ad_dpp_name != "") {
		t0 = G->ad_ext_dppart != 0.0f;
		if (QI(t0))
		{
			t0 = QCPP_SNE(E(G->ad_newmis)->ad_dpp_name, QSTR(53425, ""));
		}
		if (G->ad_ext_dppart && t0)
		{
			// ad_newmis.ad_traileffectnum = particleeffectnum(ad_newmis.ad_dpp_name);
			QBUILTIN(qb::particleeffectnum, QF(E(G->ad_newmis)->ad_dpp_name));
			QSETF(G->ad_newmis, fld::ad_traileffectnum, 478128, F(OFS_RETURN));
			// ad_newmis.effects = 0;
			QSETF(G->ad_newmis, fld::effects, 478130, 0.0f);
		}
		// ad_Default_ParticleTrail(ad_newmis);
		qc::ad_Default_ParticleTrail(G->ad_newmis);
		// ad_newmis.think = ad_Custom_ParticleTrail;
		QSETI(G->ad_newmis, fld::think, 478134, G->ad_Custom_ParticleTrail);
		// ad_newmis.nextthink = time + 0.02;
		QSETF(G->ad_newmis, fld::nextthink, 478137, G->time + 0.0199999996f);
	}
	// VR_AD_Ordnance(ad_newmis);
	qc::VR_AD_Ordnance(G->ad_newmis);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1759
void ad_Explode_Grenade ()
{
	QCPP_ENTERF(10249, 3);
	float t0, t1;
	glm::vec3 v0, v1;
	// if (self.state == ad_STATE_DISABLED) return;
	if (E(G->self)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 478146, G->ad_SUB_Null);
	// self.state = ad_STATE_DISABLED;
	QSETF(G->self, fld::state, 478148, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.ad_classtype == ad_CT_PROJ_GLMON) self.dmg = ad_DAMAGE_MONGRENADE;
	if (E(G->self)->ad_classtype == G->ad_CT_PROJ_GLMON)
	{
		QSETF(G->self, fld::dmg, 478153, G->IID_ANTIGRAV_);
		// else if (self.ad_classtype == ad_CT_PROJ_MEGG) self.dmg = 0;
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_MEGG)
	{
		QSETF(G->self, fld::dmg, 478159, 0.0f);
		// else if (self.ad_classtype == ad_CT_PROJ_NOUR2) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_PROJ_NOUR2)
	{
		// self.dmg = ad_DAMAGE_MONGRENADE;
		QSETF(G->self, fld::dmg, 478165, G->IID_ANTIGRAV_);
		// self.oldorigin = self.origin;
		QSETV3(G->self, fld::oldorigin, 478168, E(G->self)->origin);
		// self.origin = self.origin - 8*normalize(self.velocity);
		v0 = E(G->self)->origin;
		v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
		QSETV3(G->self, fld::origin, 478175, v0 - v1);
		// self.ad_gib1mdl = ad_MODEL_PROJ_NOUR2S;
		QSETI(G->self, fld::ad_gib1mdl, 478177, G->ad_MODEL_PROJ_NOUR2S);
		// self.ad_gib1sound = ad_GIB_IMPACT_ACID;
		QSETF(G->self, fld::ad_gib1sound, 478179, G->AID_LAVA_NAILS_);
		// self.max_health = ad_MON_GIBFOUNTAIN;
		QSETF(G->self, fld::max_health, 478181, G->CONTENT_WATER_);
		// self.ad_gib1frame = 9;
		QSETF(G->self, fld::ad_gib1frame, 478183, 9.0f);
		// self.ad_gibtype = ad_GIBTYPE_POISON;
		QSETF(G->self, fld::ad_gibtype, 478185, G->MOVETYPE_BOUNCE_);
		// self.ad_gibpartstyle = ad_PARTICLE_BURST_YELLOW;
		QSETF(G->self, fld::ad_gibpartstyle, 478187, G->TRUE_);
		// self.ad_gib1dmg = rint( 2 + (random() * ad_skill) );
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(2.0f + (F(OFS_RETURN) * G->ad_skill));
		QSETF(G->self, fld::ad_gib1dmg, 478193, F(OFS_RETURN));
		// self.ad_gib1exp = ad_EXPLODE_BURST_POISON;
		QSETF(G->self, fld::ad_gib1exp, 478195, G->QVR_DECAL_MELEEMARK_);
		// ad_ThrowGib(11, rint( 1 + random() * (1 + ad_skill) ));
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(1.0f + (F(OFS_RETURN) * (1.0f + G->ad_skill)));
		qc::ad_ThrowGib(11.0f, F(OFS_RETURN));
		// self.origin = self.oldorigin;
		QSETV3(G->self, fld::origin, 478206, E(G->self)->oldorigin);
		// self.noise = "nour/explode2.wav";
		QSETI(G->self, fld::noise, 478208, QSTR(67661, "nour/explode2.wav"));
		// else if (!self.dmg) self.dmg = ad_DAMAGE_PLAYGRENADE;
	}
	else if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 478213, G->TOOCLOSE_CHARMER_DISTANCE_);
	}
	// if (self.dmg > 0)
	if (E(G->self)->dmg > 0.0f)
	{
		// ad_T_RadiusDamage (self, self.owner, self.dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->world, G->FL_CLIENT_);
	}
	// if (self.ad_activate.flags & ad_FL_CLIENT && self.ad_activate.takedamage == ad_DAMAGE_AIM
	t0 = (float)((int)E(E(G->self)->ad_activate)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->ad_activate)->takedamage == G->VR_ATT_DAGGER_;
	}
	t0 = t0 && t1;
	// && self.ad_activate.ad_moditems & ad_IT_ARTBLASTBELT ) {
	if (QI(t0))
	{
		t1 = (float)((int)E(E(G->self)->ad_activate)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (t0 && t1)
	{
		// ad_PlayBlastBeltSound(other); // Play impact sound
		qc::ad_PlayBlastBeltSound(G->other);
		// if (self.dmg > 0 && self.ad_activate.health > 0)
		if (E(G->self)->dmg > 0.0f && E(E(G->self)->ad_activate)->health > 0.0f)
		{
			// ad_T_Damage (self.ad_activate, self, self.owner, self.dmg*ad_ART_BLASTBELT_DD, ad_DAMARMOR);
			qc::ad_T_Damage(QI(QF(E(G->self)->ad_activate)), G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg * G->cVR_Forcegrab_AfterFoe, G->TRUE_);
		}
		// if (self.ad_activate.ad_resist_rockets > 0)
	}
	if (E(E(G->self)->ad_activate)->ad_resist_rockets > 0.0f)
	{
		// ad_Resist_Rockets(self.ad_activate, self.origin);
		qc::ad_Resist_Rockets(QI(QF(E(G->self)->ad_activate)), E(G->self)->origin);
		// else {
		// if (self.ad_poisonous == ad_TRUE) {
	}
	else
	{
		if (E(G->self)->ad_poisonous == G->TRUE_)
		{
			// self.height = ad_EXPLODE_POISON_MED;
			QSETF(G->self, fld::height, 478268, G->VR_GUARD_NEAR_);
			// ad_PoisonDeBuff(other);
			qc::ad_PoisonDeBuff(G->other);
		}
		// if (self.height < ad_EXPLODE_PLASMA_SMALL) {
		if (E(G->self)->height < G->IID_WETSUIT_)
		{
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
			qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		}
		// ad_SpawnExplosion(self.height, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(E(G->self)->height, E(G->self)->origin, G->ad_SOUND_REXP3);
		// ad_entity_remove(self, 1);
	}
	qc::ad_entity_remove(G->self, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1840
void ad_Touch_Grenade ()
{
	QCPP_ENTERF(10250, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_entity_pcontent(self.origin)) {remove(self); return;}
	t0 = qc::ad_entity_pcontent(E(G->self)->origin) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner) return;   // Touching attacker, do nothing
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_activate = other;  // Always keep track of what to damage
	QSETI(G->self, fld::ad_activate, 478317, G->other);
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // Quake VR: every projectile's hit (weapons.qc)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if (self.ad_classtype == ad_CT_PROJ_MEGG && other.takedamage == ad_DAMAGE_AIM) {
	t0 = E(G->self)->ad_classtype == G->ad_CT_PROJ_MEGG;
	if (QI(t0))
	{
		t1 = E(G->other)->takedamage == G->VR_ATT_DAGGER_;
	}
	if (t0 && t1)
	{
		// if (ad_CheckZeroVector(self.velocity) == ad_FALSE) {
		F(OFS_RETURN) = qc::ad_CheckZeroVector(E(G->self)->velocity);
		if (F(OFS_RETURN) == G->cVR_OffHand)
		{
			// self.angles = vectoangles(self.mangle);
			QBUILTIN(qb::vectoangles, E(G->self)->mangle);
			QSETV3(G->self, fld::angles, 478335, QV(OFS_RETURN));
			// self.angles_y = ad_anglemod(self.angles_y + 180);
			F(OFS_RETURN) = qc::ad_anglemod(E(G->self)->angles.y + 180.0f);
			QSETF(G->self, fld::angles_y, 478340, F(OFS_RETURN));
			// self.velocity = -self.mangle; // Reverse direction
			QSETV3(G->self, fld::velocity, 478344, glm::vec3(0.0f, 0.0f, 0.0f) - E(G->self)->mangle);
			// self.mangle = self.velocity; // Update new direction
			QSETV3(G->self, fld::mangle, 478347, E(G->self)->velocity);
			// sound (self, ad_CHAN_WEAPON, self.noise, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
			// if ( vlen(self.velocity) > 100 ) self.nextthink = time + ad_LIFE_EGG;
			t0 = qbi::vlen(E(G->self)->velocity) > 100.0f;
			if (QI(t0))
			{
				QSETF(G->self, fld::nextthink, 478360, G->time + G->VR_MELEE_GUN_LAND_);
			}
			// else {
			// if (ad_ai_foundbreakable(self.owner, self.ad_activate, ad_TRUE)
		}
	}
	else
	{
		// && (self.owner.flags & ad_FL_MONSTER)) {
		t0 = qc::ad_ai_foundbreakable(QI(QF(E(G->self)->owner)), QI(QF(E(G->self)->ad_activate)), G->TRUE_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(E(G->self)->owner)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			// ad_trigger_ent(self.ad_activate, self.owner);
			qc::ad_trigger_ent(QI(QF(E(G->self)->ad_activate)), QI(QF(E(G->self)->owner)));
			// ad_Explode_Grenade();
			qc::ad_Explode_Grenade();
			// else if (self.ad_activate.takedamage == ad_DAMAGE_AIM) {
		}
		else if (E(E(G->self)->ad_activate)->takedamage == G->VR_ATT_DAGGER_)
		{
			// ad_Explode_Grenade();
			qc::ad_Explode_Grenade();
			// else {
			// sound (self, ad_CHAN_WEAPON, self.noise, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
			// if (ad_CheckZeroVector(self.velocity)) self.avelocity = '0 0 0';
			t0 = qc::ad_CheckZeroVector(E(G->self)->velocity) != 0.0f;
			if (QI(t0))
			{
				QSETV3(G->self, fld::avelocity, 478396, glm::vec3(0.0f, 0.0f, 0.0f));
			}
			// VR_Proj_End();
		}
	}
	qc::VR_Proj_End();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1888
void ad_maphack_grenade ()
{
	QCPP_ENTERF(10251, 6);
	// self.ad_classtype = ad_CT_PROJ_GLMON;
	QSETF(G->self, fld::ad_classtype, 478400, G->ad_CT_PROJ_GLMON);
	// self.ad_classgroup = ad_CG_PROJGRENADES;
	QSETF(G->self, fld::ad_classgroup, 478402, G->ad_CG_PROJGRENADES);
	// if (!self.height) self.height = ad_EXPLODE_SMALL;
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 478406, G->TRUE_);
	}
	// ad_Explode_Grenade();
	qc::ad_Explode_Grenade();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1896
void ad_OgreGrenadeExplode ()
{
	QCPP_ENTERF(10252, 1);
	// void() ad_OgreGrenadeExplode = { ad_maphack_grenade(); };
	QCPP_CALL(478410, 0, qct::ad_maphack_grenade);
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1897
void ad_GrenadeExplode ()
{
	QCPP_ENTERF(10253, 1);
	// void() ad_GrenadeExplode = { ad_maphack_grenade(); };
	QCPP_CALL(478412, 0, qct::ad_maphack_grenade);
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1898
void ad_GrenadeTouch ()
{
	QCPP_ENTERF(10254, 1);
	// void() ad_GrenadeTouch = { ad_maphack_grenade(); };
	QCPP_CALL(478414, 0, qct::ad_maphack_grenade);
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:1905
void ad_Launch_Grenade (glm::vec3 ad_org, glm::vec3 ad_dir, glm::vec3 ad_avel, float ad_proj_type)
{
	QCPP_ENTERF(10255, 3);
	float t0;
	// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_WIDE); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
	ad_dir = qc::VR_AimCone_Bend(ad_dir, G->VR_ATT_DAGGER_);
	// if (ad_entity_pcontent(ad_org)) return;
	t0 = qc::ad_entity_pcontent(ad_org) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.owner = self;
	QSETI(G->ad_newmis, fld::owner, 478427, G->self);
	// ad_newmis.classname = "proj_grenade"; // obj name, not really used anymore
	QSETI(G->ad_newmis, fld::classname, 478429, QSTR(67662, "proj_grenade"));
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	QSETF(G->ad_newmis, fld::ad_classtype, 478431, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJGRENADES;// Ammo type
	QSETF(G->ad_newmis, fld::ad_classgroup, 478433, G->ad_CG_PROJGRENADES);
	// ad_newmis.movetype = ad_MOVETYPE_BOUNCE;
	QSETF(G->ad_newmis, fld::movetype, 478435, G->MOVETYPE_BOUNCE_);
	// ad_newmis.solid = ad_SOLID_BBOX; VR_Proj_Mark(ad_newmis); // Quake VR: it meets corpses, gibs, knocked-down bodies (weapons.qc)
	QSETF(G->ad_newmis, fld::solid, 478437, G->VR_ATT_DAGGER_);
	qc::VR_Proj_Mark(G->ad_newmis);
	// ad_newmis.touch = ad_Touch_Grenade;
	QSETI(G->ad_newmis, fld::touch, 478441, G->ad_Touch_Grenade);
	// ad_newmis.nextthink = time + ad_LIFE_GRENADE;
	QSETF(G->ad_newmis, fld::nextthink, 478444, G->time + G->VR_MELEE_WRIST_POMMEL_);
	// ad_newmis.think = ad_Explode_Grenade;
	QSETI(G->ad_newmis, fld::think, 478446, G->ad_Explode_Grenade);
	// ad_newmis.noise = "weapons/bounce.wav";
	QSETI(G->ad_newmis, fld::noise, 478448, QSTR(54643, "weapons/bounce.wav"));
	// ad_newmis.ad_bbmins = ad_newmis.ad_bbmaxs = ad_VEC_ORIGIN;
	QSETV3(G->ad_newmis, fld::ad_bbmaxs, 478450, G->VEC_ORIGIN_);
	QSETV3(G->ad_newmis, fld::ad_bbmins, 478452, G->VEC_ORIGIN_);
	// ad_newmis.height = ad_EXPLODE_SMALL;
	QSETF(G->ad_newmis, fld::height, 478454, G->TRUE_);
	// ad_newmis.ad_poisonous = ad_newmis.owner.ad_poisonous;
	QSETF(G->ad_newmis, fld::ad_poisonous, 478458, E(E(G->ad_newmis)->owner)->ad_poisonous);
	// if (ad_proj_type == ad_CT_PROJ_GL) setmodel(ad_newmis, ad_MODEL_PROJ_GRENADE);
	if (ad_proj_type == G->VR_EF_HEALTH_)
	{
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GRENADE);
		// else if (ad_proj_type == ad_CT_PROJ_GLMON) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_GLMON)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_GRENADEGRN);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GRENADEGRN);
			// else setmodel(ad_newmis, ad_MODEL_PROJ_GRENADE);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_GRENADE);
			// else if (ad_proj_type == ad_CT_PROJ_FLESH) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_FLESH)
	{
		// if (ad_newmis.ad_poisonous) setmodel(ad_newmis, ad_MODEL_PROJ_FLESHP);
		if (E(G->ad_newmis)->ad_poisonous != 0.0f)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_FLESHP);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_FLESH);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_FLESH);
			// else if (ad_proj_type == ad_CT_PROJ_MEGG) {
		}
	}
	else if (ad_proj_type == G->ad_CT_PROJ_MEGG)
	{
		// if (self.ad_classtype == ad_CT_MONWRAITH) {
		if (E(G->self)->ad_classtype == G->ad_CT_MONWRAITH)
		{
			// setmodel( ad_newmis, ad_MODEL_PROJ_WEGG);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_WEGG);
			// ad_newmis.noise = "wraith/bounce.wav";
			QSETI(G->ad_newmis, fld::noise, 478500, QSTR(67663, "wraith/bounce.wav"));
			// else if (self.ad_classtype == ad_CT_MONSHAL) {
		}
		else if (E(G->self)->ad_classtype == G->ad_CT_MONSHAL)
		{
			// setmodel( ad_newmis, ad_MODEL_PROJ_SEGG);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SEGG);
			// ad_newmis.noise = "shalrath/bounce.wav";
			QSETI(G->ad_newmis, fld::noise, 478509, QSTR(67664, "shalrath/bounce.wav"));
		}
		// ad_newmis.ad_classgroup = ad_CG_MINIONEGG;  // Proper group type
		QSETF(G->ad_newmis, fld::ad_classgroup, 478511, G->ad_CG_MINIONEGG);
		// ad_newmis.enemy = ad_SUB_entEnemyTarget(); // Make sure got right enemy
		I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
		QSETI(G->ad_newmis, fld::enemy, 478514, I(OFS_RETURN));
		// ad_newmis.ad_bbmins = ad_VEC_HULLE_MIN;   // Small egg size
		QSETV3(G->ad_newmis, fld::ad_bbmins, 478516, G->ad_VEC_HULLE_MIN);
		// ad_newmis.ad_bbmaxs = ad_VEC_HULLE_MAX;
		QSETV3(G->ad_newmis, fld::ad_bbmaxs, 478518, G->ad_VEC_HULLE_MAX);
		// ad_newmis.frame = self.ad_attachment.frame; // Current ball size (frame)
		QSETF(G->ad_newmis, fld::frame, 478522, E(E(G->self)->ad_attachment)->frame);
		// ad_newmis.think = ad_Hatch_Egg;    // Eventually hatch
		QSETI(G->ad_newmis, fld::think, 478524, G->ad_Hatch_Egg);
		// ad_newmis.nextthink = time + ad_LIFE_EGG;  // Short timer
		QSETF(G->ad_newmis, fld::nextthink, 478527, G->time + G->VR_MELEE_GUN_LAND_);
		// else if (ad_proj_type == ad_CT_PROJ_SPID) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SPID)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_SPID);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SPID);
		// ad_newmis.frame = rint((random() * 9));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
		QSETF(G->ad_newmis, fld::frame, 478538, F(OFS_RETURN));
		// else if (ad_proj_type == ad_CT_PROJ_ELF) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_ELF)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_ELF);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_ELF);
		// ad_newmis.frame = rint((random() * 9));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
		QSETF(G->ad_newmis, fld::frame, 478549, F(OFS_RETURN));
		// else if (ad_proj_type == ad_CT_PROJ_SWAMP) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SWAMP)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_SWAMP);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SWAMP);
		// ad_newmis.frame = rint((random() * 9));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
		QSETF(G->ad_newmis, fld::frame, 478560, F(OFS_RETURN));
		// else if (ad_proj_type == ad_CT_PROJ_VORE) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_VORE)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_VORE);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_VORE);
		// ad_newmis.frame = rint((4 + random() * 4));
		t0 = qbi::random() * 4.0f;
		F(OFS_RETURN) = qbi::rint(4.0f + t0);
		QSETF(G->ad_newmis, fld::frame, 478572, F(OFS_RETURN));
		// else if (ad_proj_type == ad_CT_PROJ_NOUR2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_NOUR2)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_NOUR2B);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_NOUR2B);
		// ad_newmis.skin = self.skin;
		QSETF(G->ad_newmis, fld::skin, 478581, E(G->self)->skin);
		// ad_newmis.frame = 7; // Large size
		QSETF(G->ad_newmis, fld::frame, 478583, 7.0f);
		// ad_newmis.noise = "nour/bounce.wav";
		QSETI(G->ad_newmis, fld::noise, 478585, QSTR(67665, "nour/bounce.wav"));
		// else if (ad_proj_type == ad_CT_PROJ_CHTHON2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_CHTHON2)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_CHTHON1);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_CHTHON1);
		// ad_newmis.skin = self.skin;
		QSETF(G->ad_newmis, fld::skin, 478594, E(G->self)->skin);
		// ad_newmis.frame = rint((random() * 9));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
		QSETF(G->ad_newmis, fld::frame, 478599, F(OFS_RETURN));
		// ad_newmis.noise = "chthon/bounce.wav";
		QSETI(G->ad_newmis, fld::noise, 478601, QSTR(67666, "chthon/bounce.wav"));
		// ad_newmis.dmg = self.ad_pos3_z;
		QSETF(G->ad_newmis, fld::dmg, 478604, E(G->self)->ad_pos3.z);
		// else if (ad_proj_type == ad_CT_PROJ_SHUB2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SHUB2)
	{
		// setmodel (ad_newmis, ad_MODEL_PROJ_SHUB2);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SHUB2);
		// ad_newmis.frame = rint((random() * 9));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
		QSETF(G->ad_newmis, fld::frame, 478615, F(OFS_RETURN));
		// ad_newmis.noise = "shub/bounce.wav";
		QSETI(G->ad_newmis, fld::noise, 478617, QSTR(67667, "shub/bounce.wav"));
		// ad_newmis.dmg = self.ad_pos3_z;
		QSETF(G->ad_newmis, fld::dmg, 478620, E(G->self)->ad_pos3.z);
		// else if (ad_proj_type == ad_CT_PROJ_SHELLC) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SHELLC)
	{
		// setmodel(ad_newmis, ad_MODEL_PROJ_SHELLC);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SHELLC);
		// ad_newmis.touch = ad_Touch_ShellCasing;
		QSETI(G->ad_newmis, fld::touch, 478628, G->ad_Touch_ShellCasing);
		// ad_newmis.think = ad_model_fade;
		QSETI(G->ad_newmis, fld::think, 478630, G->ad_model_fade);
		// ad_newmis.nextthink = time + random() + ad_LIFE_SHELLS;
		F(OFS_RETURN) = qbi::random();
		QSETF(G->ad_newmis, fld::nextthink, 478635, (G->time + F(OFS_RETURN)) + G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// ad_newmis.ltime = ad_newmis.nextthink;
		QSETF(G->ad_newmis, fld::ltime, 478638, E(G->ad_newmis)->nextthink);
	}
	// if (ad_proj_type == ad_CT_PROJ_SPID || ad_proj_type == ad_CT_PROJ_VORE ||
	t0 = (ad_proj_type == G->ad_CT_PROJ_SPID) || (ad_proj_type == G->ad_CT_PROJ_VORE);
	// ad_proj_type == ad_CT_PROJ_SWAMP || ad_proj_type == ad_CT_PROJ_ELF ||
	t0 = t0 || (ad_proj_type == G->ad_CT_PROJ_SWAMP);
	t0 = t0 || (ad_proj_type == G->ad_CT_PROJ_ELF);
	// ad_proj_type == ad_CT_PROJ_FLESH) {
	if (t0 || (ad_proj_type == G->ad_CT_PROJ_FLESH))
	{
		// ad_newmis.touch = ad_Touch_Projectile;
		QSETI(G->ad_newmis, fld::touch, 478650, G->ad_Touch_Projectile);
		// ad_newmis.nextthink = time + ad_LIFE_PROJECTILE;
		QSETF(G->ad_newmis, fld::nextthink, 478653, G->time + G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// ad_newmis.think = ad_SUB_Remove;
		QSETI(G->ad_newmis, fld::think, 478655, G->ad_SUB_Remove);
		// ad_newmis.ad_bodyfadeaway = ad_TRUE;
		QSETF(G->ad_newmis, fld::ad_bodyfadeaway, 478657, G->TRUE_);
	}
	// ad_newmis.mangle = ad_dir; // Save for later
	QSETV3(G->ad_newmis, fld::mangle, 478659, ad_dir);
	// ad_newmis.velocity = ad_newmis.mangle;
	QSETV3(G->ad_newmis, fld::velocity, 478662, E(G->ad_newmis)->mangle);
	// ad_newmis.avelocity = ad_avel;
	QSETV3(G->ad_newmis, fld::avelocity, 478664, ad_avel);
	// ad_newmis.angles = vectoangles(ad_newmis.velocity);
	QBUILTIN(qb::vectoangles, E(G->ad_newmis)->velocity);
	QSETV3(G->ad_newmis, fld::angles, 478668, QV(OFS_RETURN));
	// setsize (ad_newmis, ad_newmis.ad_bbmins, ad_newmis.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->ad_newmis, E(G->ad_newmis)->ad_bbmins, E(G->ad_newmis)->ad_bbmaxs);
	// setorigin (ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// VR_AD_Ordnance(ad_newmis);
	qc::VR_AD_Ordnance(G->ad_newmis);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:2030
void ad_MonsterGrenadeSound ()
{
	QCPP_ENTERF(10256, 1);
	float t0;
	// { sound (self, ad_CHAN_WEAPON, "weapons/gl_loadshort.wav", 0.1+random()*0.5, ad_ATTN_LOW); };
	t0 = qbi::random() * 0.5f;
	qc::sound(G->self, G->TRUE_, QSTR(67668, "weapons/gl_loadshort.wav"), 0.100000001f + t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:2032
float ad_MonsterGrenadeSpeed ()
{
	QCPP_ENTERF(10257, 3);
	// { return ad_SPEED_MONGRENADE + (ad_skill * ad_SPEED_MONGLSKILL); };
	return QRET(G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
}

// ad/ad_ai_projectiles.qc:2036
void ad_MonsterFireGrenade (glm::vec3 ad_grenade_org, glm::vec3 ad_grenade_enemyorg)
{
	QCPP_ENTERF(10258, 10);
	float t2;
	glm::vec3 ad_ang, ad_dir, ad_avel;
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 478695, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "weapons/grenade.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56878, "weapons/grenade.wav"), 1.0f, G->TRUE_);
	// if ( ad_query_configflag(ad_SVR_ZAWARE) || self.ad_no_zaware ) {
	t2 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	if (t2 || E(G->self)->ad_no_zaware)
	{
		// makevectors (self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// ad_dir = normalize(ad_grenade_enemyorg - ad_grenade_org);
		ad_dir = qbi::normalize(ad_grenade_enemyorg - ad_grenade_org);
		// ad_dir = ad_dir * ad_SPEED_PLAYGRENADE;
		ad_dir = ad_dir * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_dir_z = ad_ELEV_ZAXIS;
		ad_dir.z = G->MAX_CHARMER_DISTANCE_;
		// else {
		// self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	}
	else
	{
		F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
		QSETF(G->self, fld::ad_attack_speed, 478719, F(OFS_RETURN));
		// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, ad_grenade_org, ad_grenade_enemyorg, self.ad_attack_speed);
		F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, ad_grenade_org, ad_grenade_enemyorg, E(G->self)->ad_attack_speed);
		QSETF(G->self, fld::ad_attack_elev, 478726, F(OFS_RETURN));
		// ad_ang = vectoangles(ad_grenade_enemyorg - ad_grenade_org);
		ad_ang = QBUILTINV(qb::vectoangles, ad_grenade_enemyorg - ad_grenade_org);
		// ad_ang_x = -self.ad_attack_elev;
		ad_ang.x = 0.0f - E(G->self)->ad_attack_elev;
		// makevectors (ad_ang);
		QBUILTIN(qb::makevectors, ad_ang);
		// ad_dir = v_forward * self.ad_attack_speed;
		ad_dir = G->v_forward * E(G->self)->ad_attack_speed;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
	}
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_grenade_org, ad_dir, ad_avel, ad_CT_PROJ_GLMON);
	qc::ad_Launch_Grenade(ad_grenade_org, ad_dir, ad_avel, G->ad_CT_PROJ_GLMON);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:2069
void ad_Touch_ShellCasing ()
{
	QCPP_ENTERF(10259, 3);
	float t0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_skycontent(self.origin)) {ad_entity_remove(self, 0.1); return;}
	t0 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t0))
	{
		qc::ad_entity_remove(G->self, 0.100000001f);
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 478768, G->ad_SUB_Null);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// sound(self, ad_CHAN_VOICE, "weapons/shellc.wav", random()*0.25, ad_ATTN_LOW);
		t0 = qbi::random() * 0.25f;
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(67669, "weapons/shellc.wav"), t0, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_projectiles.qc:2082
void ad_Launch_ShellCasing (float ad_shell_qty)
{
	QCPP_ENTERF(10260, 3);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_avel, v0;
	// if ( self.health < 1 ) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_query_configflag(ad_SVR_SHOTGCASE)) return;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.flags & ad_FL_CLIENT) makevectors (self.v_angle);
	if ((float)((int)E(G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QBUILTIN(qb::makevectors, E(G->self)->v_angle);
		// else makevectors (self.angles);
	}
	else
	{
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// ad_org = self.origin + v_up*10;
	}
	ad_org = E(G->self)->origin + (G->v_up * 10.0f);
	// while (ad_shell_qty > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_shell_qty > 0.0f)) break;
		// ad_dir = -v_right*75 + v_forward*(random()*50) + v_up*(100 + random()*100);
		v0 = (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_right) * 75.0f;
		t0 = qbi::random() * 50.0f;
		v0 = v0 + (G->v_forward * t0);
		t0 = qbi::random() * 100.0f;
		ad_dir = v0 + (G->v_up * (100.0f + t0));
		// ad_avel = ad_vecrand(0,300,ad_TRUE);
		ad_avel = qc::ad_vecrand(0.0f, 300.0f, G->TRUE_);
		// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SHELLC);
		qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SHELLC);
		// ad_shell_qty = ad_shell_qty - 1;
		ad_shell_qty = ad_shell_qty - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_Particle_Bullet ()
{
	float *const qg = qcvm->globals;
	qc::ad_Particle_Bullet ();
	QCPP_DONEG();
}
void ad_Touch_Bullet ()
{
	float *const qg = qcvm->globals;
	qc::ad_Touch_Bullet ();
	QCPP_DONEG();
}
void ad_Launch_Bullet ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_Bullet (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_Launch_Shells ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_Shells (F(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_Particle_Plasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_Particle_Plasma ();
	QCPP_DONEG();
}
void ad_Touch_PlasmaProjectile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Touch_PlasmaProjectile ();
	QCPP_DONEG();
}
void ad_launch_plasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_launch_plasma (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_Think_Projectile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Think_Projectile ();
	QCPP_DONEG();
}
void ad_Touch_Projectile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Touch_Projectile ();
	QCPP_DONEG();
}
void ad_launch_projectile ()
{
	float *const qg = qcvm->globals;
	qc::ad_launch_projectile (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_Touch_HomingMissile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Touch_HomingMissile ();
	QCPP_DONEG();
}
void ad_ShalMissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_ShalMissileTouch ();
	QCPP_DONEG();
}
void ad_Steer_HomingMissile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Steer_HomingMissile ();
	QCPP_DONEG();
}
void ad_Launch_HomingMissile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_HomingMissile (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_Touch_Missile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Touch_Missile ();
	QCPP_DONEG();
}
void ad_Puff_Missile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Puff_Missile ();
	QCPP_DONEG();
}
void ad_T_MissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_T_MissileTouch ();
	QCPP_DONEG();
}
void ad_Steer_LimitedMissile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Steer_LimitedMissile ();
	QCPP_DONEG();
}
void ad_Launch_Missile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_Missile (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void ad_Explode_Grenade ()
{
	float *const qg = qcvm->globals;
	qc::ad_Explode_Grenade ();
	QCPP_DONEG();
}
void ad_Touch_Grenade ()
{
	float *const qg = qcvm->globals;
	qc::ad_Touch_Grenade ();
	QCPP_DONEG();
}
void ad_maphack_grenade ()
{
	float *const qg = qcvm->globals;
	qc::ad_maphack_grenade ();
	QCPP_DONEG();
}
void ad_OgreGrenadeExplode ()
{
	float *const qg = qcvm->globals;
	qc::ad_OgreGrenadeExplode ();
	QCPP_DONEG();
}
void ad_GrenadeExplode ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrenadeExplode ();
	QCPP_DONEG();
}
void ad_GrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrenadeTouch ();
	QCPP_DONEG();
}
void ad_Launch_Grenade ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_Grenade (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_MonsterGrenadeSound ()
{
	float *const qg = qcvm->globals;
	qc::ad_MonsterGrenadeSound ();
	QCPP_DONEG();
}
void ad_MonsterGrenadeSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed ();
}
void ad_MonsterFireGrenade ()
{
	float *const qg = qcvm->globals;
	qc::ad_MonsterFireGrenade (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ad_Touch_ShellCasing ()
{
	float *const qg = qcvm->globals;
	qc::ad_Touch_ShellCasing ();
	QCPP_DONEG();
}
void ad_Launch_ShellCasing ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_ShellCasing (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
