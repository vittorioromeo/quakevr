// ad_traps.cpp -- the game code of QuakeC's ad/ad_traps.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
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
constexpr int state = 529;
constexpr int t_width = 501;
constexpr int ad_finaldest = 3068;
constexpr int ad_finaldest_z = 3070;
constexpr int finalangle = 524;
constexpr int effects = 32;
constexpr int ad_classgroup = 3227;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int ad_pos3 = 3075;
constexpr int velocity = 16;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int ad_pausetime = 3063;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_estate = 3338;
constexpr int mdl = 496;
constexpr int noise = 101;
constexpr int ad_classproj = 3229;
constexpr int speed = 470;
constexpr int volume = 540;
constexpr int ad_classtype = 3226;
constexpr int wait = 511;
constexpr int delay = 512;
constexpr int mangle = 497;
constexpr int use = 43;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_reset = 3344;
constexpr int ad_angletarget = 3525;
constexpr int dmg = 518;
constexpr int lip = 528;
constexpr int ad_attack_finished = 3034;
constexpr int cnt = 519;
constexpr int frame = 30;
constexpr int owner = 95;
constexpr int oldorigin = 13;
constexpr int angles_z = 21;
constexpr int touch = 42;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int spawnflags = 89;
constexpr int waitmin = 537;
constexpr int angles_y = 20;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_on = 3339;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int dprint = 22;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_traps.qc:52
void ad_trap_shooter_fire ()
{
	QCPP_ENTERF(11366, 4);
	float t0;
	int t7 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 ad_lightn_start, ad_lightn_finish, v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.state = ad_STATE_OFF;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::state, 534378, G->VR_ATT_DAGGER_);
	}
	// if (self.state == ad_STATE_OFF) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRAP_TRACKING) ad_TargetMovedir(self, ad_TRUE);
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		qc::ad_TargetMovedir(G->self, G->TRUE_);
	}
	// if (self.ad_classtype == ad_CT_LIGHTSHOOTER) {
	if (E(G->self)->ad_classtype == G->ad_CT_LIGHTSHOOTER)
	{
		// if (self.t_width < time) {
		if (E(G->self)->t_width < G->time)
		{
			// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
			// self.t_width = time + 0.6;
			t7 = QCPP_ADDRESS(G->self, fld::t_width, 534404);
			QCPP_STOREP(t7, QI(G->time + 0.600000024f));
		}
		// else if (self.noise != "")
	}
	else if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// if (self.ad_classtype == ad_CT_SPIKESHOOTER) {
	if (E(G->self)->ad_classtype == G->ad_CT_SPIKESHOOTER)
	{
		// ad_launch_projectile (self.origin, self.movedir, self.ad_classproj ,self.speed);
		qc::ad_launch_projectile(E(G->self)->origin, E(G->self)->movedir, E(G->self)->ad_classproj, E(G->self)->speed);
		// else if (self.ad_classtype == ad_CT_GRENADESHOOTER) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_GRENADESHOOTER)
	{
		// self.ad_finaldest = self.movedir * self.speed;
		v0 = E(G->self)->movedir * E(G->self)->speed;
		QSETV3(G->self, fld::ad_finaldest, 534431, v0);
		// self.ad_finaldest_z = ad_ELEV_ZAXIS;
		QSETF(G->self, fld::ad_finaldest_z, 534433, G->MAX_CHARMER_DISTANCE_);
		// self.finalangle = ad_vecrand(100,200,ad_FALSE);
		QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
		QSETV3(G->self, fld::finalangle, 534439, QV(OFS_RETURN));
		// ad_Launch_Grenade(self.origin, self.ad_finaldest, self.finalangle, self.ad_classproj);
		qc::ad_Launch_Grenade(E(G->self)->origin, E(G->self)->ad_finaldest, E(G->self)->finalangle, E(G->self)->ad_classproj);
		// else if (self.ad_classtype == ad_CT_ROCKETSHOOTER) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_ROCKETSHOOTER)
	{
		// if (self.spawnflags == ad_TRAP_LAVAROCKET) self.finalangle = ad_vecrand(100,200,ad_FALSE);
		if (E(G->self)->spawnflags == G->TRUE_)
		{
			QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
			QSETV3(G->self, fld::finalangle, 534457, QV(OFS_RETURN));
			// else self.finalangle = '0 0 0';
		}
		else
		{
			QSETV3(G->self, fld::finalangle, 534460, glm::vec3(0.0f, 0.0f, 0.0f));
			// ad_Launch_Missile (self.origin, self.movedir, self.finalangle, self.ad_classproj, self.speed);
		}
		qc::ad_Launch_Missile(E(G->self)->origin, E(G->self)->movedir, E(G->self)->finalangle, E(G->self)->ad_classproj, E(G->self)->speed);
		// else if (self.ad_classtype == ad_CT_LIGHTSHOOTER) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_LIGHTSHOOTER)
	{
		// if (ad_CheckZeroVector(self.dest1)) return;
		t0 = qc::ad_CheckZeroVector(E(G->self)->dest1) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		QSETF(G->self, fld::effects, 534479, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
		// ad_lightn_start = ad_lightn_finish = '0 0 0';
		ad_lightn_finish = glm::vec3(0.0f, 0.0f, 0.0f);
		ad_lightn_start = glm::vec3(0.0f, 0.0f, 0.0f);
		// if (ad_CheckZeroVector(self.pos1) == ad_FALSE) {
		F(OFS_RETURN) = qc::ad_CheckZeroVector(E(G->self)->pos1);
		if (F(OFS_RETURN) == G->cVR_OffHand)
		{
			// ad_lightn_start_x = self.pos1_x * ad_crandom();
			t0 = E(G->self)->pos1.x;
			ad_lightn_start.x = t0 * qc::ad_crandom();
			// ad_lightn_start_y = self.pos1_y * ad_crandom();
			t0 = E(G->self)->pos1.y;
			ad_lightn_start.y = t0 * qc::ad_crandom();
			// ad_lightn_start_z = self.pos1_z * ad_crandom();
			t0 = E(G->self)->pos1.z;
			ad_lightn_start.z = t0 * qc::ad_crandom();
		}
		// ad_lightn_start = ad_lightn_start + self.origin;
		ad_lightn_start = ad_lightn_start + E(G->self)->origin;
		// if (ad_CheckZeroVector(self.pos2) == ad_FALSE) {
		F(OFS_RETURN) = qc::ad_CheckZeroVector(E(G->self)->pos2);
		if (F(OFS_RETURN) == G->cVR_OffHand)
		{
			// ad_lightn_finish_x = self.pos2_x * ad_crandom();
			t0 = E(G->self)->pos2.x;
			ad_lightn_finish.x = t0 * qc::ad_crandom();
			// ad_lightn_finish_y = self.pos2_y * ad_crandom();
			t0 = E(G->self)->pos2.y;
			ad_lightn_finish.y = t0 * qc::ad_crandom();
			// ad_lightn_finish_z = self.pos2_z * ad_crandom();
			t0 = E(G->self)->pos2.z;
			ad_lightn_finish.z = t0 * qc::ad_crandom();
		}
		// ad_lightn_finish = ad_lightn_finish + self.dest1;
		ad_lightn_finish = ad_lightn_finish + E(G->self)->dest1;
		// traceline(ad_lightn_start, ad_lightn_finish, ad_TRUE, self);
		QBUILTIN(qb::traceline, ad_lightn_start, ad_lightn_finish, G->TRUE_, G->self);
		// if (self.spawnflags & ad_TRAP_LIGHTDUST && random() < 0.7) {
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
		t7 = QI(t0 != 0.0f);
		if (t7)
		{
			t7 = QI(qbi::random() < 0.699999988f);
		}
		if (t0 && QF(t7))
		{
			// ad_newmis = spawn();
			G->ad_newmis = QBUILTINI(qb::spawn);
			// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
			QSETF(G->ad_newmis, fld::ad_classgroup, 534528, G->ad_CG_TEMPENT);
			// ad_newmis.movetype = ad_MOVETYPE_TOSS;
			QSETF(G->ad_newmis, fld::movetype, 534530, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// ad_newmis.solid = ad_SOLID_NOT;
			QSETF(G->ad_newmis, fld::solid, 534532, 0.0f);
			// setmodel(ad_newmis, ad_MODEL_PROJ_SMOKE);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SMOKE);
			// setorigin(ad_newmis, trace_endpos);
			QBUILTIN(qb::setorigin, G->ad_newmis, G->trace_endpos);
			// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// self.ad_pos3 = normalize(ad_lightn_finish - ad_lightn_start);
			QSETV(OFS_RETURN, qbi::normalize(ad_lightn_finish - ad_lightn_start));
			QSETV3(G->self, fld::ad_pos3, 534546, QV(OFS_RETURN));
			// self.ad_pos3 = vectoangles(self.ad_pos3);
			QBUILTIN(qb::vectoangles, E(G->self)->ad_pos3);
			QSETV3(G->self, fld::ad_pos3, 534550, QV(OFS_RETURN));
			// makevectors(self.ad_pos3);
			QBUILTIN(qb::makevectors, E(G->self)->ad_pos3);
			// ad_newmis.velocity = (ad_crandom()*v_right)*150 + v_forward*(150+random()*300);
			F(OFS_RETURN) = qc::ad_crandom();
			v0 = (F(OFS_RETURN) * G->v_right) * 150.0f;
			t0 = qbi::random() * 300.0f;
			v0 = v0 + (G->v_forward * (150.0f + t0));
			QSETV3(G->ad_newmis, fld::velocity, 534562, v0);
			// ad_newmis.nextthink = time + 1 + random()*3;
			t0 = G->time + 1.0f;
			t7 = QI(qbi::random() * 3.0f);
			t0 = t0 + QF(t7);
			t7 = QCPP_ADDRESS(G->ad_newmis, fld::nextthink, 534568);
			QCPP_STOREP(t7, QI(t0));
			// ad_newmis.think = ad_SUB_Remove;
			QSETI(G->ad_newmis, fld::think, 534570, G->ad_SUB_Remove);
		}
		// if (self.spawnflags & ad_TRAP_LIGHTPART)
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// ad_particle_explode(trace_endpos, 5+random()*5, 1, ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_LOSTUP);
			t0 = qbi::random() * 5.0f;
			qc::ad_particle_explode(G->trace_endpos, 5.0f + t0, 1.0f, G->FL_CLIENT_, G->QVR_VRBITS0_HANDSTRACKED_);
		}
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, self.lip);
		qc::WriteByte(G->cVR_OffHand, E(G->self)->lip);
		// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity(G->cVR_OffHand, G->self);
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, ad_lightn_start_x);
		qc::WriteCoord(G->cVR_OffHand, ad_lightn_start.x);
		// WriteCoord (ad_MSG_BROADCAST, ad_lightn_start_y);
		qc::WriteCoord(G->cVR_OffHand, ad_lightn_start.y);
		// WriteCoord (ad_MSG_BROADCAST, ad_lightn_start_z);
		qc::WriteCoord(G->cVR_OffHand, ad_lightn_start.z);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.x);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.y);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.z);
		// ad_LightningDamage (ad_lightn_start, trace_endpos, self, self.dmg);
		qc::ad_LightningDamage(ad_lightn_start, G->trace_endpos, G->self, E(G->self)->dmg);
	}
	// if (self.waitmin > 0 && time < self.ad_pausetime) {
	t0 = E(G->self)->waitmin > 0.0f;
	if (QI(t0))
	{
		t7 = QI(G->time < E(G->self)->ad_pausetime);
	}
	if (t0 && QF(t7))
	{
		// self.think = ad_trap_shooter_fire;
		QSETI(G->self, fld::think, 534627, G->ad_trap_shooter_fire);
		// self.nextthink = time + self.ad_waitmin2;
		QSETF(G->self, fld::nextthink, 534631, G->time + E(G->self)->ad_waitmin2);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRAP_TOGGLE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.think = ad_trap_shooter_fire;
		QSETI(G->self, fld::think, 534638, G->ad_trap_shooter_fire);
		// self.nextthink = time + self.wait + random()*self.delay;
		t0 = G->time + E(G->self)->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->delay);
		QSETF(G->self, fld::nextthink, 534646, t0);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 534649, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:173
void ad_trap_shooter_use ()
{
	QCPP_ENTERF(11367, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		QSETF(G->self, fld::state, 534668, G->TRUE_);
		// if (self.waitmin > 0) self.ad_pausetime = time + self.waitmin;
		if (E(G->self)->waitmin > 0.0f)
		{
			QSETF(G->self, fld::ad_pausetime, 534675, G->time + E(G->self)->waitmin);
		}
		// if (!self.ad_waitmin2) self.ad_waitmin2 = 0.1;
		if (!QI(E(G->self)->ad_waitmin2))
		{
			QSETF(G->self, fld::ad_waitmin2, 534679, 0.100000001f);
		}
		// else self.state = ad_STATE_OFF;
	}
	else
	{
		QSETF(G->self, fld::state, 534682, G->VR_ATT_DAGGER_);
		// ad_trap_shooter_fire();
	}
	qc::ad_trap_shooter_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:194
void ad_spikeshooter_use ()
{
	QCPP_ENTERF(11368, 1);
	// void() ad_spikeshooter_use = {};
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:198
void ad_trap_shooter_reset ()
{
	QCPP_ENTERF(11369, 5);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 534687, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 534689, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:205
void ad_trap_spikeshooter ()
{
	QCPP_ENTERF(11370, 4);
	float t0;
	// if (self.spawnflags & ad_TRAP_SNGSPIKE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_SNG;
		QSETI(G->self, fld::mdl, 534696, G->ad_MODEL_PROJ_SNG);
		// self.noise = "weapons/spike2.wav";
		QSETI(G->self, fld::noise, 534698, QSTR(56731, "weapons/spike2.wav"));
		// self.ad_classproj = ad_CT_PROJ_SNG;
		QSETF(G->self, fld::ad_classproj, 534700, G->ad_CT_PROJ_SNG);
		// if (!self.speed) self.speed = ad_SPEED_TRAPSPIKE;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534704, G->VR_SHOVE_FRICTION_);
		}
		// else if (self.spawnflags & ad_TRAP_LASER) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_LASER;
		QSETI(G->self, fld::mdl, 534711, G->ad_MODEL_PROJ_LASER);
		// self.noise = ad_SOUND_LASER_FIRE;
		QSETI(G->self, fld::noise, 534713, G->ad_SOUND_LASER_FIRE);
		// self.ad_classproj = ad_CT_PROJ_LASER;
		QSETF(G->self, fld::ad_classproj, 534715, G->ad_CT_PROJ_LASER);
		// if (!self.speed) self.speed = ad_SPEED_LASER;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534719, G->VR_TRAILER_CLEAN_RADIUS_);
		}
		// precache_sound (ad_SOUND_LASER_HIT);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
		// else if (self.spawnflags & ad_TRAP_WIZSPIKE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_WIZ;
		QSETI(G->self, fld::mdl, 534728, G->ad_MODEL_PROJ_WIZ);
		// self.noise = "weapons/spike2.wav";
		QSETI(G->self, fld::noise, 534730, QSTR(56731, "weapons/spike2.wav"));
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 534732, 0.5f);
		// self.ad_classproj = ad_CT_PROJ_WIZ;
		QSETF(G->self, fld::ad_classproj, 534734, G->ad_CT_PROJ_WIZ);
		// if (!self.speed) self.speed = ad_SPEED_WIZSPIKE;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534738, G->VR_SHOVE_FRICTION_);
		}
		// else if (self.spawnflags & ad_TRAP_HELLSPIKE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_HKN;
		QSETI(G->self, fld::mdl, 534745, G->ad_MODEL_PROJ_HKN);
		// self.noise = "weapons/spike2.wav";
		QSETI(G->self, fld::noise, 534747, QSTR(56731, "weapons/spike2.wav"));
		// self.volume = 0.5;
		QSETF(G->self, fld::volume, 534749, 0.5f);
		// self.ad_classproj = ad_CT_PROJ_HKN;
		QSETF(G->self, fld::ad_classproj, 534751, G->ad_CT_PROJ_HKN);
		// if (!self.speed) self.speed = ad_SPEED_HKSPIKE;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534755, G->MAX_CHARMER_DISTANCE_);
		}
		// else {
		// self.mdl = ad_MODEL_PROJ_NG;
	}
	else
	{
		QSETI(G->self, fld::mdl, 534758, G->ad_MODEL_PROJ_NG);
		// self.noise = "weapons/spike2.wav";
		QSETI(G->self, fld::noise, 534760, QSTR(56731, "weapons/spike2.wav"));
		// self.ad_classproj = ad_CT_PROJ_NG;
		QSETF(G->self, fld::ad_classproj, 534762, G->ad_CT_PROJ_NG);
		// if (!self.speed) self.speed = ad_SPEED_TRAPSPIKE;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534766, G->VR_SHOVE_FRICTION_);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_SPIKESHOOTER;
	QSETF(G->self, fld::ad_classtype, 534772, G->ad_CT_SPIKESHOOTER);
	// if (self.wait <= 0) self.wait = 1;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 534777, 1.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (E(G->self)->delay < 0.0f)
	{
		QSETF(G->self, fld::delay, 534782, 0.0f);
	}
	// if (!self.volume) self.volume = 1;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 534786, 1.0f);
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 534789, E(G->self)->angles);
	// ad_SetMovedir ();
	qc::ad_SetMovedir();
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 534795, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_shooter_use;
	QSETI(G->self, fld::ad_estate_use, 534797, G->ad_trap_shooter_use);
	// self.ad_estate_reset = ad_trap_shooter_reset;
	QSETI(G->self, fld::ad_estate_reset, 534799, G->ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 534801, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 534803, G->VR_ATT_DAGGER_);
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.ad_angletarget = self.target;
		QSETI(G->self, fld::ad_angletarget, 534809, E(G->self)->target);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::nextthink, 534814, t0);
		// self.think = ad_TargetMovedirReturn;
		QSETI(G->self, fld::think, 534816, G->ad_TargetMovedirReturn);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:285
void ad_trap_grenadeshooter ()
{
	QCPP_ENTERF(11371, 4);
	int t0;
	// self.mdl = ad_MODEL_PROJ_GRENADE;
	QSETI(G->self, fld::mdl, 534819, G->ad_MODEL_PROJ_GRENADE);
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.noise = "weapons/grenade.wav";
	QSETI(G->self, fld::noise, 534823, QSTR(56878, "weapons/grenade.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (self.spawnflags & ad_TRAP_LARGEGRENADE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ad_classproj = ad_CT_PROJ_GL;
		QSETF(G->self, fld::ad_classproj, 534831, G->VR_EF_HEALTH_);
		// if(!self.speed) self.speed = ad_SPEED_PLAYGRENADE;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534835, G->VR_TRAILER_CLEAN_RADIUS_);
		}
		// else {
		// self.ad_classproj = ad_CT_PROJ_GLMON;
	}
	else
	{
		QSETF(G->self, fld::ad_classproj, 534838, G->ad_CT_PROJ_GLMON);
		// if(!self.speed) self.speed = ad_SPEED_PLAYGRENADE;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534842, G->VR_TRAILER_CLEAN_RADIUS_);
		}
		// self.ad_classtype = ad_CT_GRENADESHOOTER;
	}
	QSETF(G->self, fld::ad_classtype, 534844, G->ad_CT_GRENADESHOOTER);
	// if (self.wait <= 0) self.wait = 1;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 534849, 1.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (E(G->self)->delay < 0.0f)
	{
		QSETF(G->self, fld::delay, 534854, 0.0f);
	}
	// if (!self.volume) self.volume = 1;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 534858, 1.0f);
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 534861, E(G->self)->angles);
	// ad_SetMovedir ();
	qc::ad_SetMovedir();
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 534867, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_shooter_use;
	QSETI(G->self, fld::ad_estate_use, 534869, G->ad_trap_shooter_use);
	// self.ad_estate_reset = ad_trap_shooter_reset;
	QSETI(G->self, fld::ad_estate_reset, 534871, G->ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 534873, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 534875, G->VR_ATT_DAGGER_);
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.ad_angletarget = self.target;
		QSETI(G->self, fld::ad_angletarget, 534881, E(G->self)->target);
		// self.nextthink = time + 1 + random();
		t0 = QI(G->time + 1.0f);
		t0 = QI(QF(t0) + qbi::random());
		QSETF(G->self, fld::nextthink, 534886, QF(t0));
		// self.think = ad_TargetMovedirReturn;
		QSETI(G->self, fld::think, 534888, G->ad_TargetMovedirReturn);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:344
void ad_trap_rocketshooter ()
{
	QCPP_ENTERF(11372, 4);
	float t0;
	// if (self.spawnflags & ad_TRAP_LAVAROCKET) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_LAVA;
		QSETI(G->self, fld::mdl, 534895, G->ad_MODEL_PROJ_LAVA);
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// self.noise = "boss1/throw.wav";
		QSETI(G->self, fld::noise, 534899, QSTR(61934, "boss1/throw.wav"));
		// precache_sound (self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
		// self.ad_classproj = ad_CT_PROJ_LAVA;
		QSETF(G->self, fld::ad_classproj, 534903, G->ad_CT_PROJ_LAVA);
		// if (!self.speed) self.speed = ad_SPEED_LAVABALL;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534907, G->VR_THROW_MISSILE_SPEED_);
		}
		// else if (self.spawnflags & ad_TRAP_FIREROCKET) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_GARGOYLE;
		QSETI(G->self, fld::mdl, 534914, G->ad_MODEL_PROJ_GARGOYLE);
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// self.noise = "gargoyle/attack1.wav";
		QSETI(G->self, fld::noise, 534918, QSTR(68597, "gargoyle/attack1.wav"));
		// precache_sound (self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
		// self.ad_classproj = ad_CT_PROJ_GARG;
		QSETF(G->self, fld::ad_classproj, 534922, G->ad_CT_PROJ_GARG);
		// if (!self.speed) self.speed = ad_SPEED_GARGMISSILE;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534926, G->VR_SHOVE_FRICTION_);
		}
		// else if (self.spawnflags & ad_TRAP_JIMROCKET) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_ROCKET;
		QSETI(G->self, fld::mdl, 534933, G->ad_MODEL_PROJ_ROCKET);
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// self.noise = "weapons/sgun1.wav";
		QSETI(G->self, fld::noise, 534937, QSTR(56737, "weapons/sgun1.wav"));
		// precache_sound (self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
		// precache_sound ("jim/rocket_hit.wav");
		QBUILTIN(qb::precache_sound, QSTR(67650, "jim/rocket_hit.wav"));
		// self.ad_classproj = ad_CT_PROJ_JIM2;
		QSETF(G->self, fld::ad_classproj, 534943, G->ad_CT_PROJ_JIM2);
		// if (!self.speed) self.speed = ad_SPEED_RLPLAYER;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534947, G->VR_DUMMY_HEALTH_);
		}
		// else {
		// self.mdl = ad_MODEL_PROJ_ROCKET;
	}
	else
	{
		QSETI(G->self, fld::mdl, 534950, G->ad_MODEL_PROJ_ROCKET);
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// self.noise = "weapons/sgun1.wav";
		QSETI(G->self, fld::noise, 534954, QSTR(56737, "weapons/sgun1.wav"));
		// precache_sound (self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
		// self.ad_classproj = ad_CT_PROJ_ROCKET;
		QSETF(G->self, fld::ad_classproj, 534958, G->ad_CT_PROJ_ROCKET);
		// if (!self.speed) self.speed = ad_SPEED_RLPLAYER;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 534962, G->VR_DUMMY_HEALTH_);
		}
		// self.ad_classtype = ad_CT_ROCKETSHOOTER;
	}
	QSETF(G->self, fld::ad_classtype, 534964, G->ad_CT_ROCKETSHOOTER);
	// if (self.wait <= 0) self.wait = 1;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 534969, 1.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (E(G->self)->delay < 0.0f)
	{
		QSETF(G->self, fld::delay, 534974, 0.0f);
	}
	// if (!self.volume) self.volume = 1;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 534978, 1.0f);
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 534981, E(G->self)->angles);
	// ad_SetMovedir ();
	qc::ad_SetMovedir();
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 534987, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_shooter_use;
	QSETI(G->self, fld::ad_estate_use, 534989, G->ad_trap_shooter_use);
	// self.ad_estate_reset = ad_trap_shooter_reset;
	QSETI(G->self, fld::ad_estate_reset, 534991, G->ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 534993, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 534995, G->VR_ATT_DAGGER_);
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.ad_angletarget = self.target;
		QSETI(G->self, fld::ad_angletarget, 535001, E(G->self)->target);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::nextthink, 535006, t0);
		// self.think = ad_TargetMovedirReturn;
		QSETI(G->self, fld::think, 535008, G->ad_TargetMovedirReturn);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:429
void ad_trap_lightningshooter ()
{
	QCPP_ENTERF(11373, 4);
	int t0;
	// self.noise = "weapons/lhit.wav";
	QSETI(G->self, fld::noise, 535011, QSTR(57012, "weapons/lhit.wav"));
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_LIGHTSHOOTER;
	QSETF(G->self, fld::ad_classtype, 535015, G->ad_CT_LIGHTSHOOTER);
	// if (self.wait <= 0) self.wait = 1;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 535020, 1.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (E(G->self)->delay < 0.0f)
	{
		QSETF(G->self, fld::delay, 535025, 0.0f);
	}
	// if (!self.volume) self.volume = 0.75;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 535029, 0.75f);
	}
	// self.t_width = 0;  // Light sound timer
	QSETF(G->self, fld::t_width, 535031, 0.0f);
	// if (self.dmg < 1) {
	if (E(G->self)->dmg < 1.0f)
	{
		// self.dmg = 15;
		QSETF(G->self, fld::dmg, 535036, 15.0f);
		// if (self.spawnflags & ad_TRAP_LIGHTLARGE) self.dmg = 30;
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			QSETF(G->self, fld::dmg, 535042, 30.0f);
		}
		// if (self.spawnflags & ad_TRAP_LIGHTLARGE) self.lip = ad_TE_LIGHTNING3;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::lip, 535048, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// else self.lip = ad_TE_LIGHTNING2;
	}
	else
	{
		QSETF(G->self, fld::lip, 535051, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// if (self.target == "") {
	}
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[TRAP]\b Lightning trap missing target!\n");
		QBUILTIN(qb::dprint, QSTR(68598, "...... Lightning trap missing target!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 535067, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_shooter_use;
	QSETI(G->self, fld::ad_estate_use, 535069, G->ad_trap_shooter_use);
	// self.ad_estate_reset = ad_trap_shooter_reset;
	QSETI(G->self, fld::ad_estate_reset, 535071, G->ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 535073, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 535075, G->VR_ATT_DAGGER_);
	// self.ad_angletarget = self.target;
	QSETI(G->self, fld::ad_angletarget, 535078, E(G->self)->target);
	// self.nextthink = time + 1 + random();
	t0 = QI(G->time + 1.0f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 535083, QF(t0));
	// self.think = ad_TargetMovedirReturn;
	QSETI(G->self, fld::think, 535085, G->ad_TargetMovedirReturn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:495
void ad_trap_gasshooter_touch ()
{
	QCPP_ENTERF(11374, 3);
	// if (other == self.owner) return;
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1) return;
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == self.owner.ad_classtype) return;
	if (E(G->other)->ad_classtype == E(E(G->self)->owner)->ad_classtype)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + 1;
	QSETF(G->self, fld::ad_attack_finished, 535115, G->time + 1.0f);
	// if (other.flags & ad_FL_CLIENT) {
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.owner.spawnflags & ad_TRAP_GASFIRE)
		if ((float)((int)E(E(G->self)->owner)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_ApplyFireDmg(other, self.owner.dmg, self.owner.dmg);
			qc::ad_ApplyFireDmg(G->other, E(E(G->self)->owner)->dmg, E(E(G->self)->owner)->dmg);
			// else if (self.owner.spawnflags & ad_TRAP_GASPOISON)
		}
		else if ((float)((int)E(E(G->self)->owner)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// ad_PoisonDeBuff(other);
			qc::ad_PoisonDeBuff(G->other);
			// else ad_T_Damage (other, self, self, self.owner.dmg, ad_NOARMOR);
		}
		else
		{
			qc::ad_T_Damage(G->other, G->self, G->self, E(E(G->self)->owner)->dmg, G->VR_ATT_DAGGER_);
			// else if (other.flags & ad_FL_MONSTER) ad_T_Damage (other, self, self, ad_DAMAGE_MONFLAME, ad_NOARMOR);
		}
	}
	else if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		qc::ad_T_Damage(G->other, G->self, G->self, G->VR_MELEE_JUMP_, G->VR_ATT_DAGGER_);
		// else ad_T_Damage (other, self, self, self.owner.dmg, ad_NOARMOR);
	}
	else
	{
		qc::ad_T_Damage(G->other, G->self, G->self, E(E(G->self)->owner)->dmg, G->VR_ATT_DAGGER_);
		// self.velocity = '0 0 0';
	}
	QSETV3(G->self, fld::velocity, 535167, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:522
void ad_trap_gasshooter_think ()
{
	QCPP_ENTERF(11375, 7);
	float t0;
	int t1;
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 535172, E(G->self)->cnt + 1.0f);
	// if (self.cnt > 6) remove(self);
	if (E(G->self)->cnt > 6.0f)
	{
		QBUILTIN(qb::remove, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// self.frame = self.cnt;
	QSETF(G->self, fld::frame, 535181, E(G->self)->cnt);
	// self.nextthink = time + 0.1 + random() * 0.05;
	t0 = G->time + 0.100000001f;
	t1 = QI(qbi::random() * 0.0500000007f);
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::nextthink, 535187, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:533
void ad_trap_gasshooter_spawn ()
{
	QCPP_ENTERF(11376, 4);
	float t0;
	int ad_partemit, t1;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.state = ad_STATE_OFF;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::state, 535194, G->VR_ATT_DAGGER_);
	}
	// if (self.state == ad_STATE_OFF) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRAP_TRACKING) ad_TargetMovedir(self, ad_FALSE);
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		qc::ad_TargetMovedir(G->self, G->cVR_OffHand);
	}
	// ad_partemit = spawn();
	ad_partemit = QBUILTINI(qb::spawn);
	// ad_partemit.ad_classtype = ad_CT_TEMPSTREAM;
	QSETF(ad_partemit, fld::ad_classtype, 535209, G->ad_CT_TEMPSTREAM);
	// ad_partemit.owner = self;
	QSETI(ad_partemit, fld::owner, 535211, G->self);
	// ad_partemit.frame = ad_partemit.cnt = 0;
	QSETF(ad_partemit, fld::cnt, 535213, 0.0f);
	QSETF(ad_partemit, fld::frame, 535215, 0.0f);
	// ad_partemit.movetype = ad_MOVETYPE_FLY; // Fly, no gravity, but contact
	QSETF(ad_partemit, fld::movetype, 535217, G->AID_LAVA_NAILS_);
	// ad_partemit.solid = ad_SOLID_TRIGGER;  // collision, touch required
	QSETF(ad_partemit, fld::solid, 535219, G->TRUE_);
	// setmodel (ad_partemit, self.mdl);
	QBUILTIN(qb::setmodel, ad_partemit, QF(E(G->self)->mdl));
	// setorigin (ad_partemit, self.origin);
	QBUILTIN(qb::setorigin, ad_partemit, E(G->self)->origin);
	// setsize (ad_partemit, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_partemit, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_partemit.oldorigin = ad_vecrand(0,20,ad_TRUE);
	QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 20.0f, G->TRUE_));
	QSETV3(ad_partemit, fld::oldorigin, 535235, QV(OFS_RETURN));
	// ad_partemit.velocity = (self.movedir * self.speed) + ad_partemit.oldorigin;
	v0 = (E(G->self)->movedir * E(G->self)->speed) + E(ad_partemit)->oldorigin;
	QSETV3(ad_partemit, fld::velocity, 535242, v0);
	// ad_partemit.angles_z = random() * 360;
	t0 = qbi::random() * 360.0f;
	QSETF(ad_partemit, fld::angles_z, 535246, t0);
	// if (ad_engine == ad_ENG_DPEXT) ad_partemit.effects = ad_partemit.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		QSETF(ad_partemit, fld::effects, 535252, E(ad_partemit)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// ad_partemit.nextthink = time + 0.1 + random() * 0.05;
	t0 = G->time + 0.100000001f;
	t1 = QI(qbi::random() * 0.0500000007f);
	t0 = t0 + QF(t1);
	QSETF(ad_partemit, fld::nextthink, 535258, t0);
	// ad_partemit.think = ad_trap_gasshooter_think;
	QSETI(ad_partemit, fld::think, 535260, G->ad_trap_gasshooter_think);
	// ad_partemit.touch = ad_trap_gasshooter_touch;
	QSETI(ad_partemit, fld::touch, 535262, G->ad_trap_gasshooter_touch);
	// if (self.spawnflags & ad_TRAP_TOGGLE || self.ad_waitmin2 > time) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = QI(t0 != 0.0f);
	if (!t1)
	{
		t1 = QI(E(G->self)->ad_waitmin2 > G->time);
	}
	if (t0 || QF(t1))
	{
		// self.think = ad_trap_gasshooter_spawn;
		QSETI(G->self, fld::think, 535272, G->ad_trap_gasshooter_spawn);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 535276, G->time + E(G->self)->wait);
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 535279, G->VR_ATT_DAGGER_);
	// sound (self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:579
void ad_trap_gasshooter_off ()
{
	QCPP_ENTERF(11377, 5);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 535288, G->VR_ATT_DAGGER_);
	// if (self.state == ad_STATE_ON)
	if (E(G->self)->state == G->TRUE_)
	{
		// sound (self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
		// self.state = ad_STATE_OFF;
	}
	QSETF(G->self, fld::state, 535306, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:590
void ad_trap_gasshooter_reset ()
{
	QCPP_ENTERF(11378, 8);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 535309, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 535317, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:599
void ad_trap_gasshooter_on ()
{
	QCPP_ENTERF(11379, 10);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 535320, G->TRUE_);
	// self.state = ad_STATE_ON;
	QSETF(G->self, fld::state, 535322, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, self.noise1, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	// self.ad_waitmin2 = time + self.waitmin;
	QSETF(G->self, fld::ad_waitmin2, 535332, G->time + E(G->self)->waitmin);
	// ad_trap_gasshooter_spawn();
	qc::ad_trap_gasshooter_spawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:609
void ad_trap_gasshooter_use ()
{
	QCPP_ENTERF(11380, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_ON) {
	if (E(G->self)->state == G->TRUE_)
	{
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 535352, G->VR_ATT_DAGGER_);
		// sound (self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_trap_gasshooter_on();
	qc::ad_trap_gasshooter_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps.qc:627
void ad_trap_gasshooter ()
{
	QCPP_ENTERF(11381, 4);
	float t0;
	// if (self.spawnflags & ad_TRAP_GASFIRE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = ad_SBURST_FLAME;
		QSETI(G->self, fld::mdl, 535367, G->ad_SBURST_FLAME);
		// self.noise1 = "traps/flame_loop.wav";
		QSETI(G->self, fld::noise1, 535369, QSTR(68599, "traps/flame_loop.wav"));
		// self.noise2 = "traps/flame_off.wav";
		QSETI(G->self, fld::noise2, 535371, QSTR(68600, "traps/flame_off.wav"));
		// else if (self.spawnflags & ad_TRAP_GASPOISON) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.mdl = ad_SBURST_POISON;
		QSETI(G->self, fld::mdl, 535378, G->ad_SBURST_POISON);
		// self.noise1 = "traps/steam_loop.wav";
		QSETI(G->self, fld::noise1, 535380, QSTR(68601, "traps/steam_loop.wav"));
		// self.noise2 = "traps/steam_off.wav";
		QSETI(G->self, fld::noise2, 535382, QSTR(68602, "traps/steam_off.wav"));
		// else {
		// self.spawnflags = self.spawnflags | ad_TRAP_GASSTEAM;
	}
	else
	{
		QSETF(G->self, fld::spawnflags, 535387, (float)((int)E(G->self)->spawnflags | (int)G->TRUE_));
		// self.mdl = ad_SBURST_STEAM;
		QSETI(G->self, fld::mdl, 535389, G->ad_SBURST_STEAM);
		// self.noise1 = "traps/steam_loop.wav";
		QSETI(G->self, fld::noise1, 535391, QSTR(68601, "traps/steam_loop.wav"));
		// self.noise2 = "traps/steam_off.wav";
		QSETI(G->self, fld::noise2, 535393, QSTR(68602, "traps/steam_off.wav"));
		// if (self.spawnflags & ad_TRAP_GASSILENT) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.noise1 = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise1, 535399, G->ad_SOUND_EMPTY);
		// self.noise2 = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise2, 535401, G->ad_SOUND_EMPTY);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// self.ad_classtype = ad_CT_GASSHOOTER;
	QSETF(G->self, fld::ad_classtype, 535409, G->ad_CT_GASSHOOTER);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	QSETF(G->self, fld::solid, 535411, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 535413, 0.0f);
	// if (!self.dmg) self.dmg = 1;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 535417, 1.0f);
	}
	// if (self.speed < 1) self.speed = 200;
	if (E(G->self)->speed < 1.0f)
	{
		QSETF(G->self, fld::speed, 535422, 200.0f);
	}
	// if (self.wait <0.05) self.wait = 0.05;
	if (E(G->self)->wait < 0.0500000007f)
	{
		QSETF(G->self, fld::wait, 535427, 0.0500000007f);
	}
	// if (self.waitmin <=0) self.waitmin = 0.5;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 535432, 0.5f);
	}
	// if (self.spawnflags & ad_TRAP_TOGGLE) self.waitmin = ad_LARGE_TIMER;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::waitmin, 535438, G->ad_LARGE_TIMER);
	}
	// if (self.angles_y == 0) self.angles_y = 360;
	if (E(G->self)->angles.y == 0.0f)
	{
		QSETF(G->self, fld::angles_y, 535443, 360.0f);
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 535446, E(G->self)->angles);
	// ad_SetMovedir();
	qc::ad_SetMovedir();
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 535452, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_gasshooter_use;
	QSETI(G->self, fld::ad_estate_use, 535454, G->ad_trap_gasshooter_use);
	// self.ad_estate_reset = ad_trap_gasshooter_reset;
	QSETI(G->self, fld::ad_estate_reset, 535456, G->ad_trap_gasshooter_reset);
	// self.ad_estate_off = ad_trap_gasshooter_off;
	QSETI(G->self, fld::ad_estate_off, 535458, G->ad_trap_gasshooter_off);
	// self.ad_estate_on = ad_trap_gasshooter_on;
	QSETI(G->self, fld::ad_estate_on, 535460, G->ad_trap_gasshooter_on);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 535462, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 535464, G->VR_ATT_DAGGER_);
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.ad_angletarget = self.target;
		QSETI(G->self, fld::ad_angletarget, 535470, E(G->self)->target);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::nextthink, 535475, t0);
		// self.think = ad_TargetMovedirReturn;
		QSETI(G->self, fld::think, 535477, G->ad_TargetMovedirReturn);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_trap_shooter_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_shooter_fire ();
	QCPP_DONEG();
}
void ad_trap_shooter_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_shooter_use ();
	QCPP_DONEG();
}
void ad_spikeshooter_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_spikeshooter_use ();
	QCPP_DONEG();
}
void ad_trap_shooter_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_shooter_reset ();
	QCPP_DONEG();
}
void ad_trap_spikeshooter ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_spikeshooter ();
	QCPP_DONEG();
}
void ad_trap_grenadeshooter ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_grenadeshooter ();
	QCPP_DONEG();
}
void ad_trap_rocketshooter ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_rocketshooter ();
	QCPP_DONEG();
}
void ad_trap_lightningshooter ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_lightningshooter ();
	QCPP_DONEG();
}
void ad_trap_gasshooter_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_gasshooter_touch ();
	QCPP_DONEG();
}
void ad_trap_gasshooter_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_gasshooter_think ();
	QCPP_DONEG();
}
void ad_trap_gasshooter_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_gasshooter_spawn ();
	QCPP_DONEG();
}
void ad_trap_gasshooter_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_gasshooter_off ();
	QCPP_DONEG();
}
void ad_trap_gasshooter_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_gasshooter_reset ();
	QCPP_DONEG();
}
void ad_trap_gasshooter_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_gasshooter_on ();
	QCPP_DONEG();
}
void ad_trap_gasshooter_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_gasshooter_use ();
	QCPP_DONEG();
}
void ad_trap_gasshooter ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_gasshooter ();
	QCPP_DONEG();
}
} // namespace qct
