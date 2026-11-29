// ad_ai_gibs.cpp -- the game code of QuakeC's ad/ad_ai_gibs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_traileffectnum = 3660;
constexpr int waitmin = 537;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ltime = 7;
constexpr int ad_gibAnimfinal = 3825;
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int ad_gib1dmg = 3821;
constexpr int ad_waitmin2 = 3087;
constexpr int volume = 540;
constexpr int noise = 101;
constexpr int lip = 528;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int skin = 31;
constexpr int ad_gib1exp = 3822;
constexpr int ad_gibtype = 3819;
constexpr int mdl = 496;
constexpr int weapon = 50;
constexpr int oldorigin = 13;
constexpr int ad_gibpartbase = 3826;
constexpr int ad_gibpartrnd = 3827;
constexpr int ad_gibpartlife = 3828;
constexpr int ad_gibpartchance = 3829;
constexpr int ad_gibpartoffset = 3831;
constexpr int ad_gibpartstyle = 3830;
constexpr int ad_gibAnimstart = 3824;
constexpr int ad_gibAnimTimer = 3823;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int ideal_yaw = 85;
constexpr int angles_y = 20;
constexpr int oldorigin_y = 14;
constexpr int oldorigin_z = 15;
constexpr int gravity = 2784;
constexpr int touch = 42;
constexpr int ad_pain_finished = 3035;
constexpr int ad_gibbed = 3232;
constexpr int health = 48;
constexpr int ad_bodyonflr = 3569;
constexpr int max_health = 79;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int particleeffectnum = 9676;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int pointcontents = 36;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_gibs.qc:131
void ad_precache_stonegibs ()
{
	QCPP_ENTERF(10078, 3);
	// ad_gibstone = ad_TRUE;
	G->ad_gibstone = G->TRUE_;
	// precache_model (ad_GIB1_STONE);   // New gib - arm/leg
	I(OFS_PARM0) = G->ad_GIB1_STONE;
	QCPP_BUILTIN(465459, 1, 19); // precache_model
	// precache_model (ad_GIB2_STONE);   // New gib - body
	I(OFS_PARM0) = G->ad_GIB2_STONE;
	QCPP_BUILTIN(465461, 1, 19); // precache_model
	// precache_model (ad_GIB3_STONE);   // New gib - slice
	I(OFS_PARM0) = G->ad_GIB3_STONE;
	QCPP_BUILTIN(465463, 1, 19); // precache_model
	// precache_model (ad_GIB4_STONE);   // New gib - small chunk/ball
	I(OFS_PARM0) = G->ad_GIB4_STONE;
	QCPP_BUILTIN(465465, 1, 19); // precache_model
	// precache_model (ad_GIB5_STONE);   // New gib - large chunk/ball
	I(OFS_PARM0) = G->ad_GIB5_STONE;
	QCPP_BUILTIN(465467, 1, 19); // precache_model
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:142
void ad_precache_poisongibs ()
{
	QCPP_ENTERF(10079, 3);
	// ad_gibpoison = ad_TRUE;
	G->ad_gibpoison = G->TRUE_;
	// precache_model (ad_GIB1_POISON);   // New gib - arm/leg
	I(OFS_PARM0) = G->ad_GIB1_POISON;
	QCPP_BUILTIN(465471, 1, 19); // precache_model
	// precache_model (ad_GIB2_POISON);   // New gib - body
	I(OFS_PARM0) = G->ad_GIB2_POISON;
	QCPP_BUILTIN(465473, 1, 19); // precache_model
	// precache_model (ad_GIB3_POISON);   // New gib - slice
	I(OFS_PARM0) = G->ad_GIB3_POISON;
	QCPP_BUILTIN(465475, 1, 19); // precache_model
	// precache_model (ad_GIB4_POISON);   // New gib - small chunk/ball
	I(OFS_PARM0) = G->ad_GIB4_POISON;
	QCPP_BUILTIN(465477, 1, 19); // precache_model
	// precache_model (ad_GIB5_POISON);   // New gib - large chunk/ball
	I(OFS_PARM0) = G->ad_GIB5_POISON;
	QCPP_BUILTIN(465479, 1, 19); // precache_model
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:153
void ad_precache_bloodgibs ()
{
	QCPP_ENTERF(10080, 3);
	// ad_gibblood = ad_TRUE;
	G->ad_gibblood = G->TRUE_;
	// precache_model (ad_GIB1_BLOOD);   // New gib - arm/leg
	I(OFS_PARM0) = G->ad_GIB1_BLOOD;
	QCPP_BUILTIN(465483, 1, 19); // precache_model
	// precache_model (ad_GIB2_BLOOD);   // New gib - body
	I(OFS_PARM0) = G->ad_GIB2_BLOOD;
	QCPP_BUILTIN(465485, 1, 19); // precache_model
	// precache_model (ad_GIB3_BLOOD);   // New gib - slice
	I(OFS_PARM0) = G->ad_GIB3_BLOOD;
	QCPP_BUILTIN(465487, 1, 19); // precache_model
	// precache_model (ad_GIB4_BLOOD);   // New gib - small chunk/ball
	I(OFS_PARM0) = G->ad_GIB4_BLOOD;
	QCPP_BUILTIN(465489, 1, 19); // precache_model
	// precache_model (ad_GIB5_BLOOD);   // New gib - large chunk/ball
	I(OFS_PARM0) = G->ad_GIB5_BLOOD;
	QCPP_BUILTIN(465491, 1, 19); // precache_model
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:164
float ad_check_gibsound (float ad_gibsound)
{
	QCPP_ENTERF(10081, 2);
	// if (ad_gibsound == ad_GIB_IMPACT_HEAVY) return ad_TRUE;
	if (ad_gibsound == G->TRUE_)
	{
		return QRET(G->TRUE_);
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_METALA) return ad_TRUE;
	if (ad_gibsound == G->IID_ANTIGRAV_)
	{
		return QRET(G->TRUE_);
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_METALB) return ad_TRUE;
	if (ad_gibsound == G->IID_EARTHQUAKE_)
	{
		return QRET(G->TRUE_);
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_CHAIN) return ad_TRUE;
	if (ad_gibsound == G->IID_V_SPHERE_)
	{
		return QRET(G->TRUE_);
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_WOOD) return ad_TRUE;
	if (ad_gibsound == G->VR_MELEE_JUMP_)
	{
		return QRET(G->TRUE_);
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_ACID) return ad_TRUE;
	if (ad_gibsound == G->AID_LAVA_NAILS_)
	{
		return QRET(G->TRUE_);
	}
	// else if (ad_gibsound == ad_GIB_IMPACT_CUSTOM) return ad_TRUE;
	if (ad_gibsound == G->MG3_BASE_HEALTH_)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_gibs.qc:177
void ad_DPP_blood_trail (int ad_gibent)
{
	QCPP_ENTERF(10082, 4);
	// if (ad_gibent.flags & ad_FL_CLIENT) {
	if ((float)((int)E(ad_gibent)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// dprint("\b[GIB]\b Cannot add particle trail to player!\n");
		QBUILTIN(qb::dprint, QSTR(67568, "..... Cannot add particle trail to player!\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_gibent.ad_gibtype == ad_GIBTYPE_STONE) {
	if (E(ad_gibent)->ad_gibtype == G->TRUE_)
	{
		// ad_gibent.ad_traileffectnum = particleeffectnum(ad_DPP_TRSBLOOD);
		QBUILTIN(qb::particleeffectnum, G->ad_DPP_TRSBLOOD);
		QSETF(ad_gibent, fld::ad_traileffectnum, 465527, F(OFS_RETURN));
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_gibent.ad_gibtype == ad_GIBTYPE_WOOD) {}
	if (E(ad_gibent)->ad_gibtype == G->VR_ATT_DAGGER_)
	{
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_gibent.ad_gibtype == ad_GIBTYPE_GLASS) {}
	if (E(ad_gibent)->ad_gibtype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_gibent.ad_gibtype == ad_GIBTYPE_METAL) {}
	if (E(ad_gibent)->ad_gibtype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_gibent.ad_gibtype == ad_GIBTYPE_POISON) {
	if (E(ad_gibent)->ad_gibtype == G->MOVETYPE_BOUNCE_)
	{
		// ad_gibent.ad_traileffectnum = particleeffectnum(ad_DPP_TRPBLOOD);
		QBUILTIN(qb::particleeffectnum, G->ad_DPP_TRPBLOOD);
		QSETF(ad_gibent, fld::ad_traileffectnum, 465547, F(OFS_RETURN));
		// };
		QCPP_LEAVE(); return;
	}
	// ad_gibent.ad_traileffectnum = particleeffectnum(ad_DPP_TRBLOOD);
	QBUILTIN(qb::particleeffectnum, G->ad_DPP_TRBLOOD);
	QSETF(ad_gibent, fld::ad_traileffectnum, 465552, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:212
glm::vec3 ad_DirectionForDamage (float ad_gibforce)
{
	QCPP_ENTERF(10083, 3);
	float ad_gftype, t0, t4;
	glm::vec3 ad_gvel, v0;
	// if (self.ad_gibdir < 0) ad_gftype = self.ad_gibdir;
	if (E(G->self)->ad_gibdir < 0.0f)
	{
		ad_gftype = E(G->self)->ad_gibdir;
		// else ad_gftype = self.max_health;
	}
	else
	{
		ad_gftype = E(G->self)->max_health;
		// if (ad_gftype == ad_MON_GIBFOUNTAIN) {
	}
	if (ad_gftype == G->CONTENT_WATER_)
	{
		// ad_gvel_x = ad_crandom()*100;
		ad_gvel.x = qc::ad_crandom() * 100.0f;
		// ad_gvel_y = ad_crandom()*100;
		ad_gvel.y = qc::ad_crandom() * 100.0f;
		// ad_gvel_z = 100 + (100 * random());
		t0 = 100.0f * qbi::random();
		ad_gvel.z = 100.0f + t0;
		// return ad_gvel;
		return QRET(ad_gvel);
	}
	// else if (ad_gftype == ad_MON_GIBEXPLOSION) {
	if (ad_gftype == G->CONTENT_SLIME_)
	{
		// ad_gvel_x = ad_crandom()*250;
		ad_gvel.x = qc::ad_crandom() * 250.0f;
		// ad_gvel_y = ad_crandom()*250;
		ad_gvel.y = qc::ad_crandom() * 250.0f;
		// ad_gvel_z = 400 + (100 * random());
		t0 = 100.0f * qbi::random();
		ad_gvel.z = 400.0f + t0;
		// return ad_gvel;
		return QRET(ad_gvel);
	}
	// else if (ad_gftype == ad_MON_XYGIBVELOCITY) {
	if (ad_gftype == G->CONTENT_SOLID_)
	{
		// ad_gvel = vectoangles(self.origin - self.enemy.origin);
		ad_gvel = QBUILTINV(qb::vectoangles, E(G->self)->origin - E(E(G->self)->enemy)->origin);
		// makevectors(ad_gvel);
		QBUILTIN(qb::makevectors, ad_gvel);
		// ad_gvel = v_forward * (50 + (100 * random()));
		t0 = 100.0f * qbi::random();
		ad_gvel = G->v_forward * (50.0f + t0);
		// ad_gvel = ad_gvel + (v_right * (200 * ad_crandom()));
		t0 = 200.0f * qc::ad_crandom();
		ad_gvel = ad_gvel + (G->v_right * t0);
		// ad_gvel_z = 100 + (100 * random());
		t0 = 100.0f * qbi::random();
		ad_gvel.z = 100.0f + t0;
		// else if (ad_gftype == ad_MON_NOGIBVELOCITY) {
	}
	else if (ad_gftype == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// ad_gvel = vectoangles(self.origin - self.enemy.origin);
		ad_gvel = QBUILTINV(qb::vectoangles, E(G->self)->origin - E(E(G->self)->enemy)->origin);
		// makevectors(ad_gvel);
		QBUILTIN(qb::makevectors, ad_gvel);
		// ad_gvel = v_forward * (50 + (100 * random()));
		t0 = 100.0f * qbi::random();
		ad_gvel = G->v_forward * (50.0f + t0);
		// ad_gvel = ad_gvel + (v_right * (100 * ad_crandom()));
		t0 = 100.0f * qc::ad_crandom();
		ad_gvel = ad_gvel + (G->v_right * t0);
		// ad_gvel_z = 30;
		ad_gvel.z = 30.0f;
		// else if (ad_gftype == ad_MON_GIBTARGET) {
	}
	else
	{
		if (ad_gftype == G->CONTENT_LAVA_)
		{
			// if (self.target != "") ad_TargetMovedir(self, ad_FALSE);
			if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
			{
				qc::ad_TargetMovedir(G->self, G->cVR_OffHand);
			}
			// ad_gvel = self.movedir * (self.speed + (self.ad_gibvel_x * random()));
			v0 = E(G->self)->movedir;
			t0 = E(G->self)->speed;
			t4 = E(G->self)->ad_gibvel.x;
			t4 = t4 * qbi::random();
			ad_gvel = v0 * (t0 + t4);
			// ad_gvel = ad_gvel + (v_right * (self.ad_gibvel_y * ad_crandom()));
			t0 = E(G->self)->ad_gibvel.y;
			t0 = t0 * qc::ad_crandom();
			ad_gvel = ad_gvel + (G->v_right * t0);
			// ad_gvel = ad_gvel + (v_up * (self.ad_gibvel_z * ad_crandom()));
			t0 = E(G->self)->ad_gibvel.z;
			t0 = t0 * qc::ad_crandom();
			ad_gvel = ad_gvel + (G->v_up * t0);
			// return ad_gvel;
			return QRET(ad_gvel);
		}
		// ad_gvel = vectoangles(self.origin - self.enemy.origin);
		ad_gvel = QBUILTINV(qb::vectoangles, E(G->self)->origin - E(E(G->self)->enemy)->origin);
		// makevectors(ad_gvel);
		QBUILTIN(qb::makevectors, ad_gvel);
		// ad_gvel = v_forward * (50 + (100 * random()));
		t0 = 100.0f * qbi::random();
		ad_gvel = G->v_forward * (50.0f + t0);
		// ad_gvel = ad_gvel + (v_right * (100 * ad_crandom()));
		t0 = 100.0f * qc::ad_crandom();
		ad_gvel = ad_gvel + (G->v_right * t0);
		// ad_gvel_z = 100 + (100 * random());
		t0 = 100.0f * qbi::random();
		ad_gvel.z = 100.0f + t0;
		// if (ad_gibforce > -50) ad_gvel = ad_gvel * 1.25;
	}
	if (ad_gibforce > -50.0f)
	{
		ad_gvel = ad_gvel * 1.25f;
	}
	// return ad_gvel;
	return QRET(ad_gvel);
}

// ad/ad_ai_gibs.qc:279
void ad_RemoveGib ()
{
	QCPP_ENTERF(10084, 11);
	// self.waitmin = ad_LARGE_TIMER;
	QSETF(G->self, fld::waitmin, 465672, G->ad_LARGE_TIMER);
	// self.think = ad_model_fade;
	QSETI(G->self, fld::think, 465674, G->ad_model_fade);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 465677, G->time + 0.100000001f);
	// self.ltime = self.nextthink;
	QSETF(G->self, fld::ltime, 465680, E(G->self)->nextthink);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:290
void ad_CheckFloorGib ()
{
	QCPP_ENTERF(10085, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (self.ad_pain_finished > time) {
	if (E(G->self)->ad_pain_finished > G->time)
	{
		// if (self.ad_gibpartstyle > 0) {
		if (E(G->self)->ad_gibpartstyle > 0.0f)
		{
			// if (random() < self.ad_gibpartchance) {
			F(OFS_RETURN) = qbi::random();
			if (F(OFS_RETURN) < E(G->self)->ad_gibpartchance)
			{
				// ad_particle_explode(self.origin+self.ad_gibpartoffset, self.ad_gibpartbase+random()*self.ad_gibpartrnd, self.ad_gibpartlife+random(), self.ad_gibpartstyle, 0);
				v0 = E(G->self)->origin + E(G->self)->ad_gibpartoffset;
				t0 = E(G->self)->ad_gibpartbase;
				F(OFS_RETURN) = qbi::random();
				t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_gibpartrnd);
				t1 = E(G->self)->ad_gibpartlife;
				t1 = t1 + qbi::random();
				qc::ad_particle_explode(v0, t0, t1, E(G->self)->ad_gibpartstyle, 0.0f);
			}
			// ad_ent_floorcheck(self, ad_FLOOR_TRACE_GIBS);
		}
		qc::ad_ent_floorcheck(G->self, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// if (self.ad_gibAnimfinal > 0 && self.ad_gibAnimTimer < time) {
		t0 = E(G->self)->ad_gibAnimfinal > 0.0f;
		if (QI(t0))
		{
			t1 = E(G->self)->ad_gibAnimTimer < G->time;
		}
		if (t0 && t1)
		{
			// if (self.ad_walkframe > self.ad_gibAnimfinal) {
			if (E(G->self)->ad_walkframe > E(G->self)->ad_gibAnimfinal)
			{
				// self.ad_gibAnimfinal = 0;
				QSETF(G->self, fld::ad_gibAnimfinal, 465724, 0.0f);
				// ad_RemoveGib();
				qc::ad_RemoveGib();
				// return;
				QCPP_LEAVE(); return;
			}
			// self.frame = self.ad_gibAnimstart + self.ad_walkframe;
			t0 = E(G->self)->ad_gibAnimstart + E(G->self)->ad_walkframe;
			QSETF(G->self, fld::frame, 465731, t0);
			// self.ad_walkframe = self.ad_walkframe + 1;
			QSETF(G->self, fld::ad_walkframe, 465735, E(G->self)->ad_walkframe + 1.0f);
		}
		// self.think = ad_CheckFloorGib;
		QSETI(G->self, fld::think, 465737, G->ad_CheckFloorGib);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 465740, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_RemoveGib();
	qc::ad_RemoveGib();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:325
void ad_TouchGib ()
{
	QCPP_ENTERF(10086, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gib1dmg > 0 && other.flags & ad_FL_CLIENT) {
	if (E(G->self)->ad_gib1dmg > 0.0f && (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_))
	{
		// ad_T_Damage (other, self, self, self.ad_gib1dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->ad_gib1dmg, G->TRUE_);
		// self.ad_gib1dmg = 0;
		QSETF(G->self, fld::ad_gib1dmg, 465762, 0.0f);
		// ad_SpawnExplosion(self.ad_gib1exp, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(E(G->self)->ad_gib1exp, E(G->self)->origin, G->ad_SOUND_REXP3);
		// ad_entity_remove(self, 0.1);
		qc::ad_entity_remove(G->self, 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin > time) return;   // Touch function disabled
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner) return;   // Ignore original monster
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classgroup == ad_CG_TEMPENT) return; // Ignore other temp entities
	if (E(G->other)->ad_classgroup == G->ad_CG_TEMPENT)
	{
		QCPP_LEAVE(); return;
	}
	// self.waitmin = time + 2 + random() * 2;
	t0 = G->time + 2.0f;
	t1 = qbi::random() * 2.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::waitmin, 465788, t0);
	// if (self.ad_pain_finished > time + 0.1) {
	if (E(G->self)->ad_pain_finished > (G->time + 0.100000001f))
	{
		// self.think = ad_CheckFloorGib;
		QSETI(G->self, fld::think, 465794, G->ad_CheckFloorGib);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 465797, G->time + 0.100000001f);
	}
	// if (other.ad_classgroup == ad_CG_FUNCMOVER) {
	if (E(G->other)->ad_classgroup == G->VR_BAT_MIN_SPEED_)
	{
		// if (self.ad_waitmin2 > time) return;
		if (E(G->self)->ad_waitmin2 > G->time)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_waitmin2 = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_waitmin2, 465806, G->ad_LARGE_TIMER);
	}
	// if (self.noise == "") {
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		// self.volume = ad_ATTN_GIB;
		QSETF(G->self, fld::volume, 465811, G->VR_ATT_DAGGER_);
		// self.noise = ad_SOUND_EMPTY;
		QSETI(G->self, fld::noise, 465813, G->ad_SOUND_EMPTY);
		// if (self.weapon > 0) {
		if (E(G->self)->weapon > 0.0f)
		{
			// self.volume = ad_ATTN_NORM;
			QSETF(G->self, fld::volume, 465818, G->TRUE_);
			// if (self.weapon == ad_GIB_IMPACT_HEAVY) self.noise = ad_GIB_SOUND_HEAVY;
			if (E(G->self)->weapon == G->TRUE_)
			{
				QSETI(G->self, fld::noise, 465823, G->ad_GIB_SOUND_HEAVY);
				// else if (self.weapon == ad_GIB_IMPACT_METALA) self.noise = ad_GIB_SOUND_METALA;
			}
			else if (E(G->self)->weapon == G->IID_ANTIGRAV_)
			{
				QSETI(G->self, fld::noise, 465829, G->ad_GIB_SOUND_METALA);
				// else if (self.weapon == ad_GIB_IMPACT_METALB) self.noise = ad_GIB_SOUND_METALB;
			}
			else if (E(G->self)->weapon == G->IID_EARTHQUAKE_)
			{
				QSETI(G->self, fld::noise, 465835, G->ad_GIB_SOUND_METALB);
				// else if (self.weapon == ad_GIB_IMPACT_CHAIN) self.noise = ad_GIB_SOUND_CHAIN;
			}
			else if (E(G->self)->weapon == G->IID_V_SPHERE_)
			{
				QSETI(G->self, fld::noise, 465841, G->ad_GIB_SOUND_CHAIN);
				// else if (self.weapon == ad_GIB_IMPACT_WOOD) self.noise = ad_GIB_SOUND_WOOD;
			}
			else if (E(G->self)->weapon == G->VR_MELEE_JUMP_)
			{
				QSETI(G->self, fld::noise, 465847, G->ad_GIB_SOUND_WOOD);
				// else if (self.weapon == ad_GIB_IMPACT_ACID) self.noise = ad_GIB_SOUND_ACID;
			}
			else if (E(G->self)->weapon == G->AID_LAVA_NAILS_)
			{
				QSETI(G->self, fld::noise, 465853, G->ad_GIB_SOUND_ACID);
			}
			// else {
			// if (self.ad_gibtype == ad_GIBTYPE_STONE) {
		}
		else if (E(G->self)->ad_gibtype == G->TRUE_)
		{
			// self.lip = random() * 3;
			t0 = qbi::random() * 3.0f;
			QSETF(G->self, fld::lip, 465861, t0);
			// if (self.lip < 1) self.noise = ad_GIBHIT1_STONESOUND;
			if (E(G->self)->lip < 1.0f)
			{
				QSETI(G->self, fld::noise, 465866, G->ad_GIBHIT1_STONESOUND);
				// else if (self.lip < 2) self.noise = ad_GIBHIT3_STONESOUND;
			}
			else if (E(G->self)->lip < 2.0f)
			{
				QSETI(G->self, fld::noise, 465872, G->ad_GIBHIT3_STONESOUND);
				// else self.noise = ad_GIBHIT5_STONESOUND;
			}
			else
			{
				QSETI(G->self, fld::noise, 465875, G->ad_GIBHIT5_STONESOUND);
				// else if (self.ad_gibtype == ad_GIBTYPE_METAL) {
			}
		}
		else if (E(G->self)->ad_gibtype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// self.lip = random() * 3;
			t0 = qbi::random() * 3.0f;
			QSETF(G->self, fld::lip, 465883, t0);
			// if (self.lip < 1) self.noise = ad_GIBHIT1_METALSOUND;
			if (E(G->self)->lip < 1.0f)
			{
				QSETI(G->self, fld::noise, 465888, G->ad_GIBHIT1_METALSOUND);
				// else if (self.lip < 2) self.noise = ad_GIBHIT3_METALSOUND;
			}
			else if (E(G->self)->lip < 2.0f)
			{
				QSETI(G->self, fld::noise, 465894, G->ad_GIBHIT3_METALSOUND);
				// else self.noise = ad_GIBHIT5_METALSOUND;
			}
			else
			{
				QSETI(G->self, fld::noise, 465897, G->ad_GIBHIT5_METALSOUND);
				// else if (self.noise != "") {
			}
		}
		else if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53418, ""))))
		{
			// self.lip = random() * 5;
			t0 = qbi::random() * 5.0f;
			QSETF(G->self, fld::lip, 465905, t0);
			// if (self.lip < 1) self.noise = ad_GIBHIT1_SOUND;
			if (E(G->self)->lip < 1.0f)
			{
				QSETI(G->self, fld::noise, 465910, G->ad_GIBHIT1_SOUND);
				// else if (self.lip < 2) self.noise = ad_GIBHIT2_SOUND;
			}
			else if (E(G->self)->lip < 2.0f)
			{
				QSETI(G->self, fld::noise, 465916, G->ad_GIBHIT2_SOUND);
				// else if (self.lip < 3) self.noise = ad_GIBHIT3_SOUND;
			}
			else if (E(G->self)->lip < 3.0f)
			{
				QSETI(G->self, fld::noise, 465922, G->ad_GIBHIT3_SOUND);
				// else if (self.lip < 4) self.noise = ad_GIBHIT4_SOUND;
			}
			else if (E(G->self)->lip < 4.0f)
			{
				QSETI(G->self, fld::noise, 465928, G->ad_GIBHIT4_SOUND);
				// else self.noise = ad_GIBHIT5_SOUND;
			}
			else
			{
				QSETI(G->self, fld::noise, 465931, G->ad_GIBHIT5_SOUND);
				// if (self.noise != "") sound(self, ad_CHAN_VOICE, self.noise, 1, self.volume);
			}
		}
	}
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53418, ""))))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, E(G->self)->volume);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:418
void ad_ThrowGib (float ad_gib_no, float ad_gib_qty)
{
	QCPP_ENTERF(10087, 2);
	float t0;
	int t1;
	glm::vec3 v0;
	// while (ad_gib_qty > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_gib_qty > 0.0f)) break;
		// ad_gibitem = spawn();
		G->ad_gibitem = QBUILTINI(qb::spawn);
		// ad_gibitem.owner = self;
		QSETI(G->ad_gibitem, fld::owner, 465947, G->self);
		// ad_gibitem.classname = "item_gib";
		QSETI(G->ad_gibitem, fld::classname, 465949, QSTR(67569, "item_gib"));
		// ad_gibitem.ad_classtype = ad_CT_TEMPGIB;
		QSETF(G->ad_gibitem, fld::ad_classtype, 465951, G->VR_SHOVE_FRICTION_);
		// ad_gibitem.ad_classgroup = ad_CG_TEMPENT;
		QSETF(G->ad_gibitem, fld::ad_classgroup, 465953, G->ad_CG_TEMPENT);
		// ad_gibitem.frame = ad_gibitem.skin = 0;
		QSETF(G->ad_gibitem, fld::skin, 465955, 0.0f);
		QSETF(G->ad_gibitem, fld::frame, 465957, 0.0f);
		// if (self.ad_gib1dmg > 0) ad_gibitem.ad_gib1dmg = self.ad_gib1dmg;
		if (E(G->self)->ad_gib1dmg > 0.0f)
		{
			QSETF(G->ad_gibitem, fld::ad_gib1dmg, 465963, E(G->self)->ad_gib1dmg);
		}
		// if (self.ad_gib1exp > 0) ad_gibitem.ad_gib1exp = self.ad_gib1exp;
		if (E(G->self)->ad_gib1exp > 0.0f)
		{
			QSETF(G->ad_gibitem, fld::ad_gib1exp, 465969, E(G->self)->ad_gib1exp);
		}
		// if (self.ad_gibtype) ad_gibitem.ad_gibtype = self.ad_gibtype;
		if (E(G->self)->ad_gibtype != 0.0f)
		{
			QSETF(G->ad_gibitem, fld::ad_gibtype, 465975, E(G->self)->ad_gibtype);
		}
		// if (ad_ext_dppart) ad_DPP_blood_trail(ad_gibitem);
		if (G->ad_ext_dppart != 0.0f)
		{
			qc::ad_DPP_blood_trail(G->ad_gibitem);
		}
		// if (ad_gib_no == 1) {
		switch (qcpp_case(ad_gib_no))
		{
		case 1:
			// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB1_STONE;
			if ((E(G->self)->ad_gibtype == G->TRUE_) && G->ad_gibstone)
			{
				QSETI(G->ad_gibitem, fld::mdl, 465987, G->ad_GIB1_STONE);
				// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB1_POISON;
			}
			else if ((E(G->self)->ad_gibtype == G->MOVETYPE_BOUNCE_) && G->ad_gibpoison)
			{
				QSETI(G->ad_gibitem, fld::mdl, 465994, G->ad_GIB1_POISON);
				// else ad_gibitem.mdl = ad_GIB1_BLOOD;
			}
			else
			{
				QSETI(G->ad_gibitem, fld::mdl, 465997, G->ad_GIB1_BLOOD);
				// else if (ad_gib_no == 2) {
			}
			break;
		case 2:
			// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB2_STONE;
			if ((E(G->self)->ad_gibtype == G->TRUE_) && G->ad_gibstone)
			{
				QSETI(G->ad_gibitem, fld::mdl, 466006, G->ad_GIB2_STONE);
				// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB2_POISON;
			}
			else if ((E(G->self)->ad_gibtype == G->MOVETYPE_BOUNCE_) && G->ad_gibpoison)
			{
				QSETI(G->ad_gibitem, fld::mdl, 466013, G->ad_GIB2_POISON);
				// else ad_gibitem.mdl = ad_GIB2_BLOOD;
			}
			else
			{
				QSETI(G->ad_gibitem, fld::mdl, 466016, G->ad_GIB2_BLOOD);
				// else if (ad_gib_no == 3) {
			}
			break;
		case 3:
			// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB3_STONE;
			if ((E(G->self)->ad_gibtype == G->TRUE_) && G->ad_gibstone)
			{
				QSETI(G->ad_gibitem, fld::mdl, 466025, G->ad_GIB3_STONE);
				// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB3_POISON;
			}
			else if ((E(G->self)->ad_gibtype == G->MOVETYPE_BOUNCE_) && G->ad_gibpoison)
			{
				QSETI(G->ad_gibitem, fld::mdl, 466032, G->ad_GIB3_POISON);
				// else ad_gibitem.mdl = ad_GIB3_BLOOD;
			}
			else
			{
				QSETI(G->ad_gibitem, fld::mdl, 466035, G->ad_GIB3_BLOOD);
				// else if (ad_gib_no == 4) {
			}
			break;
		case 4:
			// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB4_STONE;
			if ((E(G->self)->ad_gibtype == G->TRUE_) && G->ad_gibstone)
			{
				QSETI(G->ad_gibitem, fld::mdl, 466044, G->ad_GIB4_STONE);
				// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB4_POISON;
			}
			else if ((E(G->self)->ad_gibtype == G->MOVETYPE_BOUNCE_) && G->ad_gibpoison)
			{
				QSETI(G->ad_gibitem, fld::mdl, 466051, G->ad_GIB4_POISON);
				// else ad_gibitem.mdl = ad_GIB4_BLOOD;
			}
			else
			{
				QSETI(G->ad_gibitem, fld::mdl, 466054, G->ad_GIB4_BLOOD);
				// else if (ad_gib_no == 5) {
			}
			break;
		case 5:
			// if (self.ad_gibtype == ad_GIBTYPE_STONE && ad_gibstone) ad_gibitem.mdl = ad_GIB5_STONE;
			if ((E(G->self)->ad_gibtype == G->TRUE_) && G->ad_gibstone)
			{
				QSETI(G->ad_gibitem, fld::mdl, 466063, G->ad_GIB5_STONE);
				// else if (self.ad_gibtype == ad_GIBTYPE_POISON && ad_gibpoison) ad_gibitem.mdl = ad_GIB5_POISON;
			}
			else if ((E(G->self)->ad_gibtype == G->MOVETYPE_BOUNCE_) && G->ad_gibpoison)
			{
				QSETI(G->ad_gibitem, fld::mdl, 466070, G->ad_GIB5_POISON);
				// else ad_gibitem.mdl = ad_GIB5_BLOOD;
			}
			else
			{
				QSETI(G->ad_gibitem, fld::mdl, 466073, G->ad_GIB5_BLOOD);
				// else if (ad_gib_no == 11) {
			}
			break;
		case 11:
			// ad_gibitem.mdl = self.ad_gib1mdl;
			QSETI(G->ad_gibitem, fld::mdl, 466079, E(G->self)->ad_gib1mdl);
			// if (self.ad_gib1sound == ad_GIB_IMPACT_CUSTOM) ad_gibitem.noise = self.ad_gib1soundx;
			if (E(G->self)->ad_gib1sound == G->MG3_BASE_HEALTH_)
			{
				QSETI(G->ad_gibitem, fld::noise, 466085, E(G->self)->ad_gib1soundx);
				// else ad_gibitem.weapon = self.ad_gib1sound;
			}
			else
			{
				QSETF(G->ad_gibitem, fld::weapon, 466089, E(G->self)->ad_gib1sound);
				// if (self.ad_gib1skin > 0) ad_gibitem.skin = self.ad_gib1skin;
			}
			if (E(G->self)->ad_gib1skin > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::skin, 466095, E(G->self)->ad_gib1skin);
			}
			// if (self.ad_gib1frame > 0) ad_gibitem.frame = rint(random()*self.ad_gib1frame);
			if (E(G->self)->ad_gib1frame > 0.0f)
			{
				F(OFS_RETURN) = qbi::random();
				F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * E(G->self)->ad_gib1frame);
				QSETF(G->ad_gibitem, fld::frame, 466104, F(OFS_RETURN));
			}
			// if (!(ad_CheckZeroVector(self.ad_gib1origin))) ad_gibitem.oldorigin = self.ad_gib1origin;
			t0 = qc::ad_CheckZeroVector(E(G->self)->ad_gib1origin);
			if (!QI(t0))
			{
				QSETV3(G->ad_gibitem, fld::oldorigin, 466111, E(G->self)->ad_gib1origin);
			}
			// else if (ad_gib_no == 12) {
			break;
		case 12:
			// ad_gibitem.mdl = self.ad_gib2mdl;
			QSETI(G->ad_gibitem, fld::mdl, 466117, E(G->self)->ad_gib2mdl);
			// if (self.ad_gib2sound == ad_GIB_IMPACT_CUSTOM) ad_gibitem.noise = self.ad_gib2soundx;
			if (E(G->self)->ad_gib2sound == G->MG3_BASE_HEALTH_)
			{
				QSETI(G->ad_gibitem, fld::noise, 466123, E(G->self)->ad_gib2soundx);
				// else ad_gibitem.weapon = self.ad_gib2sound;
			}
			else
			{
				QSETF(G->ad_gibitem, fld::weapon, 466127, E(G->self)->ad_gib2sound);
				// if (self.ad_gib2skin > 0) ad_gibitem.skin = self.ad_gib2skin;
			}
			if (E(G->self)->ad_gib2skin > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::skin, 466133, E(G->self)->ad_gib2skin);
			}
			// if (self.ad_gib2frame > 0) ad_gibitem.frame = rint(random()*self.ad_gib2frame);
			if (E(G->self)->ad_gib2frame > 0.0f)
			{
				F(OFS_RETURN) = qbi::random();
				F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * E(G->self)->ad_gib2frame);
				QSETF(G->ad_gibitem, fld::frame, 466142, F(OFS_RETURN));
			}
			// if (!(ad_CheckZeroVector(self.ad_gib2origin))) ad_gibitem.oldorigin = self.ad_gib2origin;
			t0 = qc::ad_CheckZeroVector(E(G->self)->ad_gib2origin);
			if (!QI(t0))
			{
				QSETV3(G->ad_gibitem, fld::oldorigin, 466149, E(G->self)->ad_gib2origin);
			}
			// else if (ad_gib_no == 13) {
			break;
		case 13:
			// ad_gibitem.mdl = self.ad_gib3mdl;
			QSETI(G->ad_gibitem, fld::mdl, 466155, E(G->self)->ad_gib3mdl);
			// if (self.ad_gib3sound == ad_GIB_IMPACT_CUSTOM) ad_gibitem.noise = self.ad_gib3soundx;
			if (E(G->self)->ad_gib3sound == G->MG3_BASE_HEALTH_)
			{
				QSETI(G->ad_gibitem, fld::noise, 466161, E(G->self)->ad_gib3soundx);
				// else ad_gibitem.weapon = self.ad_gib3sound;
			}
			else
			{
				QSETF(G->ad_gibitem, fld::weapon, 466165, E(G->self)->ad_gib3sound);
				// if (self.ad_gib3skin > 0) ad_gibitem.skin = self.ad_gib3skin;
			}
			if (E(G->self)->ad_gib3skin > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::skin, 466171, E(G->self)->ad_gib3skin);
			}
			// if (self.ad_gib3frame > 0) ad_gibitem.frame = rint(random()*self.ad_gib3frame);
			if (E(G->self)->ad_gib3frame > 0.0f)
			{
				F(OFS_RETURN) = qbi::random();
				F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * E(G->self)->ad_gib3frame);
				QSETF(G->ad_gibitem, fld::frame, 466180, F(OFS_RETURN));
			}
			// if (!(ad_CheckZeroVector(self.ad_gib3origin))) ad_gibitem.oldorigin = self.ad_gib3origin;
			t0 = qc::ad_CheckZeroVector(E(G->self)->ad_gib3origin);
			if (!QI(t0))
			{
				QSETV3(G->ad_gibitem, fld::oldorigin, 466187, E(G->self)->ad_gib3origin);
			}
			// else if (ad_gib_no == 14) {
			break;
		case 14:
			// ad_gibitem.mdl = self.ad_gib4mdl;
			QSETI(G->ad_gibitem, fld::mdl, 466193, E(G->self)->ad_gib4mdl);
			// if (self.ad_gib4skin > 0) ad_gibitem.skin = self.ad_gib4skin;
			if (E(G->self)->ad_gib4skin > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::skin, 466199, E(G->self)->ad_gib4skin);
			}
			// else if (ad_gib_no == 15) {
			break;
		case 15:
			// ad_gibitem.mdl = self.ad_gib5mdl;
			QSETI(G->ad_gibitem, fld::mdl, 466205, E(G->self)->ad_gib5mdl);
			// if (self.ad_gib5skin > 0) ad_gibitem.skin = self.ad_gib5skin;
			if (E(G->self)->ad_gib5skin > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::skin, 466211, E(G->self)->ad_gib5skin);
			}
			// else if (ad_gib_no == 25) {
			break;
		case 25:
			// ad_gibitem.mdl = self.ad_headmdl;
			QSETI(G->ad_gibitem, fld::mdl, 466217, E(G->self)->ad_headmdl);
			// ad_gibitem.skin = self.skin;
			QSETF(G->ad_gibitem, fld::skin, 466220, E(G->self)->skin);
			break;
		}
		// if (self.ad_gibpartstyle > 0) {
		if (E(G->self)->ad_gibpartstyle > 0.0f)
		{
			// if (self.ad_gibpartbase > 0) ad_gibitem.ad_gibpartbase = self.ad_gibpartbase;
			if (E(G->self)->ad_gibpartbase > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::ad_gibpartbase, 466229, E(G->self)->ad_gibpartbase);
				// else ad_gibitem.ad_gibpartbase = 1;
			}
			else
			{
				QSETF(G->ad_gibitem, fld::ad_gibpartbase, 466232, 1.0f);
				// if (self.ad_gibpartrnd > 0) ad_gibitem.ad_gibpartrnd = self.ad_gibpartrnd;
			}
			if (E(G->self)->ad_gibpartrnd > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::ad_gibpartrnd, 466238, E(G->self)->ad_gibpartrnd);
				// else ad_gibitem.ad_gibpartrnd = 1;
			}
			else
			{
				QSETF(G->ad_gibitem, fld::ad_gibpartrnd, 466241, 1.0f);
				// if (self.ad_gibpartlife > 0) ad_gibitem.ad_gibpartlife = self.ad_gibpartlife;
			}
			if (E(G->self)->ad_gibpartlife > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::ad_gibpartlife, 466247, E(G->self)->ad_gibpartlife);
				// else ad_gibitem.ad_gibpartlife = 0.5;
			}
			else
			{
				QSETF(G->ad_gibitem, fld::ad_gibpartlife, 466250, 0.5f);
				// if (self.ad_gibpartchance > 0) ad_gibitem.ad_gibpartchance = self.ad_gibpartchance;
			}
			if (E(G->self)->ad_gibpartchance > 0.0f)
			{
				QSETF(G->ad_gibitem, fld::ad_gibpartchance, 466256, E(G->self)->ad_gibpartchance);
				// else ad_gibitem.ad_gibpartchance = 0.5;
			}
			else
			{
				QSETF(G->ad_gibitem, fld::ad_gibpartchance, 466259, 0.5f);
				// ad_gibitem.ad_gibpartoffset = self.ad_gibpartoffset;
			}
			QSETV3(G->ad_gibitem, fld::ad_gibpartoffset, 466262, E(G->self)->ad_gibpartoffset);
			// ad_gibitem.ad_gibpartstyle = self.ad_gibpartstyle;
			QSETF(G->ad_gibitem, fld::ad_gibpartstyle, 466265, E(G->self)->ad_gibpartstyle);
		}
		// if (self.ad_gibAnimfinal > 0) {
		if (E(G->self)->ad_gibAnimfinal > 0.0f)
		{
			// ad_gibitem.ad_walkframe = 0;
			QSETF(G->ad_gibitem, fld::ad_walkframe, 466270, 0.0f);
			// ad_gibitem.ad_gibAnimstart = self.ad_gibAnimstart;
			QSETF(G->ad_gibitem, fld::ad_gibAnimstart, 466273, E(G->self)->ad_gibAnimstart);
			// ad_gibitem.ad_gibAnimfinal = self.ad_gibAnimfinal;
			QSETF(G->ad_gibitem, fld::ad_gibAnimfinal, 466276, E(G->self)->ad_gibAnimfinal);
			// ad_gibitem.ad_gibAnimTimer = time + self.ad_gibAnimTimer + random()*(self.ad_gibAnimTimer*2);
			t0 = G->time + E(G->self)->ad_gibAnimTimer;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * (E(G->self)->ad_gibAnimTimer * 2.0f));
			QSETF(G->ad_gibitem, fld::ad_gibAnimTimer, 466285, t0);
		}
		// ad_gibitem.movetype = ad_MOVETYPE_BOUNCE;
		QSETF(G->ad_gibitem, fld::movetype, 466287, G->MOVETYPE_BOUNCE_);
		// ad_gibitem.solid = ad_SOLID_TRIGGER;
		QSETF(G->ad_gibitem, fld::solid, 466289, G->TRUE_);
		// setmodel (ad_gibitem, ad_gibitem.mdl);
		QBUILTIN(qb::setmodel, G->ad_gibitem, QF(E(G->ad_gibitem)->mdl));
		// if (!(ad_CheckZeroVector(self.ad_gibmins)))
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_gibmins);
		if (!QI(t0))
		{
			// setsize (ad_gibitem, self.ad_gibmins, self.ad_gibmaxs);
			QBUILTIN(qb::setsize, G->ad_gibitem, E(G->self)->ad_gibmins, E(G->self)->ad_gibmaxs);
			// else setsize (ad_gibitem, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		else
		{
			QBUILTIN(qb::setsize, G->ad_gibitem, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// if (ad_gib_no < 10) ad_gibitem.frame = rint(random()*9);
		}
		if (ad_gib_no < 10.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
			QSETF(G->ad_gibitem, fld::frame, 466312, F(OFS_RETURN));
		}
		// if (ad_gib_no == 25) {
		if (ad_gib_no == 25.0f)
		{
			// ad_gibitem.oldorigin = self.origin;
			QSETV3(G->ad_gibitem, fld::oldorigin, 466317, E(G->self)->origin);
			// setorigin(ad_gibitem, ad_gibitem.oldorigin);
			QBUILTIN(qb::setorigin, G->ad_gibitem, E(G->ad_gibitem)->oldorigin);
			// ad_gibitem.velocity_x = 50 * ad_crandom();
			t0 = 50.0f * qc::ad_crandom();
			QSETF(G->ad_gibitem, fld::velocity_x, 466324, t0);
			// ad_gibitem.velocity_y = 50 * ad_crandom();
			t0 = 50.0f * qc::ad_crandom();
			QSETF(G->ad_gibitem, fld::velocity_y, 466328, t0);
			// ad_gibitem.velocity_z = 200 + 100 * random();
			t0 = 100.0f * qbi::random();
			QSETF(G->ad_gibitem, fld::velocity_z, 466333, 200.0f + t0);
			// ad_gibitem.avelocity = '0 0 0';
			QSETV3(G->ad_gibitem, fld::avelocity, 466335, glm::vec3(0.0f, 0.0f, 0.0f));
			// ad_gibitem.avelocity_y = 200 + random() * 200;
			t0 = qbi::random() * 200.0f;
			QSETF(G->ad_gibitem, fld::avelocity_y, 466340, 200.0f + t0);
			// ad_gibitem.angles_y = ad_gibitem.ideal_yaw = random() * 360;
			t0 = qbi::random() * 360.0f;
			QSETF(G->ad_gibitem, fld::ideal_yaw, 466344, t0);
			QSETF(G->ad_gibitem, fld::angles_y, 466346, t0);
			// else {
			// if (self.ad_classtype == ad_CT_MISCGIBF) ad_gibitem.oldorigin = self.origin;
		}
		else
		{
			if (E(G->self)->ad_classtype == G->ad_CT_MISCGIBF)
			{
				QSETV3(G->ad_gibitem, fld::oldorigin, 466353, E(G->self)->origin);
			}
			// if (ad_CheckZeroVector(ad_gibitem.oldorigin)) {
			t0 = qc::ad_CheckZeroVector(E(G->ad_gibitem)->oldorigin) != 0.0f;
			if (QI(t0))
			{
				// ad_gibitem.oldorigin_x = ad_crandom()*(self.ad_bbmaxs_x*0.75);
				F(OFS_RETURN) = qc::ad_crandom();
				QSETF(G->ad_gibitem, fld::oldorigin, 466363, F(OFS_RETURN) * (E(G->self)->ad_bbmaxs.x * 0.75f));
				// ad_gibitem.oldorigin_y = ad_crandom()*(self.ad_bbmaxs_y*0.75);
				F(OFS_RETURN) = qc::ad_crandom();
				t1 = QCPP_ADDRESS(G->ad_gibitem, fld::oldorigin_y, 466369);
				QCPP_STOREP(t1, QI(F(OFS_RETURN) * (E(G->self)->ad_bbmaxs.y * 0.75f)));
				// if (self.ad_bbmaxs_z == 0 && self.ad_bbmins_z == 0) ad_gibitem.oldorigin_z = 0;
				t0 = E(G->self)->ad_bbmaxs.z == 0.0f;
				if (QI(t0))
				{
					t1 = QI(E(G->self)->ad_bbmins.z == 0.0f);
				}
				if (t0 && QF(t1))
				{
					QSETF(G->ad_gibitem, fld::oldorigin_z, 466378, 0.0f);
				}
				// if (self.ad_bbmaxs_z < 8)
				if (E(G->self)->ad_bbmaxs.z < 8.0f)
				{
					// ad_gibitem.oldorigin_z = 0 - (((self.ad_bbmaxs_z-self.ad_bbmins_z)*0.5)*random());
					t0 = (E(G->self)->ad_bbmaxs.z - E(G->self)->ad_bbmins.z) * 0.5f;
					t0 = t0 * qbi::random();
					QSETF(G->ad_gibitem, fld::oldorigin_z, 466390, 0.0f - t0);
					// else ad_gibitem.oldorigin_z = (random()*self.ad_bbmaxs_z)-12;
				}
				else
				{
					F(OFS_RETURN) = qbi::random();
					QSETF(G->ad_gibitem, fld::oldorigin_z, 466397, (F(OFS_RETURN) * E(G->self)->ad_bbmaxs.z) + -12.0f);
					// ad_gibitem.oldorigin = ad_gibitem.oldorigin + self.origin + self.ad_gib_ofs;
				}
				v0 = E(G->ad_gibitem)->oldorigin + E(G->self)->origin;
				QSETV3(G->ad_gibitem, fld::oldorigin, 466404, v0 + E(G->self)->ad_gib_ofs);
			}
			// setorigin(ad_gibitem, ad_gibitem.oldorigin);
			QBUILTIN(qb::setorigin, G->ad_gibitem, E(G->ad_gibitem)->oldorigin);
			// ad_gibitem.velocity = ad_DirectionForDamage(self.health);
			QSETV(OFS_RETURN, qc::ad_DirectionForDamage(E(G->self)->health));
			QSETV3(G->ad_gibitem, fld::velocity_x, 466411, QV(OFS_RETURN));
			// ad_gibitem.angles_y = ad_gibitem.ideal_yaw = random() * 360;
			t0 = qbi::random() * 360.0f;
			QSETF(G->ad_gibitem, fld::ideal_yaw, 466415, t0);
			QSETF(G->ad_gibitem, fld::angles_y, 466417, t0);
			// if (ad_gib_no < 10) ad_gibitem.avelocity = ad_vecrand(100,200,ad_FALSE);
			if (ad_gib_no < 10.0f)
			{
				QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
				QSETV3(G->ad_gibitem, fld::avelocity, 466425, QV(OFS_RETURN));
				// else ad_gibitem.avelocity = ad_crandom() * '0 300 0';
			}
			else
			{
				v0 = qc::ad_crandom() * glm::vec3(0.0f, 300.0f, 0.0f);
				QSETV3(G->ad_gibitem, fld::avelocity, 466430, v0);
				// if (pointcontents(ad_gibitem.oldorigin) == ad_CONTENT_WATER) {
			}
		}
		QBUILTIN(qb::pointcontents, E(G->ad_gibitem)->oldorigin);
		if (F(OFS_RETURN) == G->CONTENT_WATER_)
		{
			// ad_gibitem.gravity = 0.35;
			QSETF(G->ad_gibitem, fld::gravity, 466436, 0.349999994f);
			// ad_gibitem.velocity_z = 0;
			QSETF(G->ad_gibitem, fld::velocity_z, 466438, 0.0f);
		}
		// ad_gibitem.touch = ad_TouchGib;
		QSETI(G->ad_gibitem, fld::touch, 466440, G->ad_TouchGib);
		// ad_gibitem.nextthink = time + ad_GIB_FADETIME + random() * ad_GIB_FADETIME;
		t0 = G->time + G->MOVETYPE_BOUNCE_;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * G->MOVETYPE_BOUNCE_);
		QSETF(G->ad_gibitem, fld::nextthink, 466446, t0);
		// ad_gibitem.ad_pain_finished = ad_gibitem.nextthink;
		QSETF(G->ad_gibitem, fld::ad_pain_finished, 466449, E(G->ad_gibitem)->nextthink);
		// ad_gibitem.think = ad_RemoveGib;
		QSETI(G->ad_gibitem, fld::think, 466451, G->ad_RemoveGib);
		// VR_AD_GibThrown(ad_gibitem, ad_gib_no);
		qc::VR_AD_GibThrown(G->ad_gibitem, ad_gib_no);
		// ad_gib_qty = ad_gib_qty - 1;
		ad_gib_qty = ad_gib_qty - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:628
void ad_monster_ThrowGib ()
{
	QCPP_ENTERF(10088, 3);
	int t0;
	// self.ad_gibbed = ad_TRUE;  // Monster has offical gone to pieces ;)
	QSETF(G->self, fld::ad_gibbed, 466459, G->TRUE_);
	// VR_AD_Gibbed();
	qc::VR_AD_Gibbed();
	// if (self.ad_classgroup == ad_CG_ZOMBIE)
	if (E(G->self)->ad_classgroup == G->ad_CG_ZOMBIE)
	{
		// sound (self, ad_CHAN_VOICE, "zombie/z_gib.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55612, "zombie/z_gib.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_gibtype == ad_GIBTYPE_STONE)
	}
	else if (E(G->self)->ad_gibtype == G->TRUE_)
	{
		// sound(self, ad_CHAN_VOICE, ad_GIB_SOUND_SDEATH, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_GIB_SOUND_SDEATH, 1.0f, G->TRUE_);
		// else {
		// self.lip = random() * 4;
	}
	else
	{
		t0 = QI(qbi::random() * 4.0f);
		QSETF(G->self, fld::lip, 466484, QF(t0));
		// if (self.lip < 1) sound (self, ad_CHAN_VOICE, ad_GIB1_SOUND, 1, ad_ATTN_NORM);
		if (E(G->self)->lip < 1.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_GIB1_SOUND, 1.0f, G->TRUE_);
			// else if (self.lip < 2) sound (self, ad_CHAN_VOICE, ad_GIB3_SOUND, 1, ad_ATTN_NORM);
		}
		else if (E(G->self)->lip < 2.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_GIB3_SOUND, 1.0f, G->TRUE_);
			// else {
			// if (self.ad_blockudeath) sound (self, ad_CHAN_VOICE, ad_GIB5_SOUND, 1, ad_ATTN_NORM);
		}
		else if (E(G->self)->ad_blockudeath != 0.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_GIB5_SOUND, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, ad_GIB_SOUND_UDEATH, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_GIB_SOUND_UDEATH, 1.0f, G->TRUE_);
			// if (self.ad_th_gibdie) { self.ad_th_gibdie(); return; }
		}
	}
	if (E(G->self)->ad_th_gibdie)
	{
		QCALLD(E(G->self)->ad_th_gibdie);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gib1mdl != "") ad_ThrowGib(11, 1);
	if (QI(QCPP_SNE(E(G->self)->ad_gib1mdl, QSTR(53418, ""))))
	{
		qc::ad_ThrowGib(11.0f, 1.0f);
	}
	// if (self.ad_gib2mdl != "") ad_ThrowGib(12, 1);
	if (QI(QCPP_SNE(E(G->self)->ad_gib2mdl, QSTR(53418, ""))))
	{
		qc::ad_ThrowGib(12.0f, 1.0f);
	}
	// if (self.ad_gib3mdl != "") ad_ThrowGib(13, 1);
	if (QI(QCPP_SNE(E(G->self)->ad_gib3mdl, QSTR(53418, ""))))
	{
		qc::ad_ThrowGib(13.0f, 1.0f);
	}
	// if (self.ad_gib4mdl != "") ad_ThrowGib(14, 1);
	if (QI(QCPP_SNE(E(G->self)->ad_gib4mdl, QSTR(53418, ""))))
	{
		qc::ad_ThrowGib(14.0f, 1.0f);
	}
	// if (self.ad_classtype == ad_CT_MONDEMON) {
	if (E(G->self)->ad_classtype == G->ad_CT_MONDEMON)
	{
		// ad_ThrowGib(4, 1 + rint(random()*2));
		t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 3 + rint(random()*2));
		t0 = QI(3.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONDROLE) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONDROLE)
	{
		// ad_ThrowGib(4, 2 + rint(random()*2));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 4 + rint(random()*2));
		t0 = QI(4.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype ==  ad_CT_MONDOG) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONDOG)
	{
		// ad_ThrowGib(4, 1 + rint(random()*3));
		t0 = QI(1.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 1 + rint(random()*2));
		t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONWRAITH) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONWRAITH)
	{
		// ad_ThrowGib(4, 3 + rint(random()*2));
		t0 = QI(3.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONSHAL) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONSHAL)
	{
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONGOLEM) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONGOLEM)
	{
		// ad_ThrowGib(11, 4 + rint(random()*2));
		t0 = QI(4.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(11.0f, QF(t0));
		// ad_ThrowGib(12, 8 + rint(random()*2));
		t0 = QI(8.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(12.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONSCORPION) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONSCORPION)
	{
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classgroup == ad_CG_SPIDER) {
	}
	else if (E(G->self)->ad_classgroup == G->ad_CG_SPIDER)
	{
		// ad_ThrowGib(4, rint(random()*3));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
		qc::ad_ThrowGib(4.0f, F(OFS_RETURN));
		// ad_ThrowGib(11, rint(random()*2));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
		qc::ad_ThrowGib(11.0f, F(OFS_RETURN));
		// else if (self.ad_classtype ==  ad_CT_MONELF) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONELF)
	{
		// ad_ThrowGib(4, 3 + rint(random()*3));
		t0 = QI(3.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONSANTA) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONSANTA)
	{
		// ad_ThrowGib(3, 1);
		qc::ad_ThrowGib(3.0f, 1.0f);
		// ad_ThrowGib(4, 8 + rint(random()*4));
		t0 = QI(8.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 4 + rint(random()*2));
		t0 = QI(4.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// ad_ThrowGib(13, 8 + rint(random()*4));
		t0 = QI(8.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(13.0f, QF(t0));
		// else if (self.ad_classgroup == ad_CG_FISH) {
	}
	else if (E(G->self)->ad_classgroup == G->ad_CG_FISH)
	{
		// ad_ThrowGib(4, 3 + rint(random()*3));
		t0 = QI(3.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 1);
		qc::ad_ThrowGib(5.0f, 1.0f);
		// else if (self.ad_classtype == ad_CT_MONBOIL) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONBOIL)
	{
		// ad_ThrowGib(3, 1 + rint(random()*2));
		t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(3.0f, QF(t0));
		// ad_ThrowGib(4, 4 + rint(random()*2));
		t0 = QI(4.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(4, 5 + rint(random()*3));
		t0 = QI(5.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// else if (self.ad_classgroup == ad_CG_ZOMBIE) {
	}
	else if (E(G->self)->ad_classgroup == G->ad_CG_ZOMBIE)
	{
		// ad_ThrowGib(4, 3 + rint(random()*3));
		t0 = QI(3.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 1 + rint(random()*2));
		t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classgroup == ad_CG_OGRE) {
	}
	else if (E(G->self)->ad_classgroup == G->ad_CG_OGRE)
	{
		// ad_ThrowGib(4, 1 + rint(random()*3));
		t0 = QI(1.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classgroup == ad_CG_DCAPTAIN) {
	}
	else if (E(G->self)->ad_classgroup == G->ad_CG_DCAPTAIN)
	{
		// ad_ThrowGib(3, 1);
		qc::ad_ThrowGib(3.0f, 1.0f);
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONGARGOYLE) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONGARGOYLE)
	{
		// ad_ThrowGib(4, 2 + rint(random()*3));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 1 + rint(random()*2));
		t0 = QI(1.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONGAUNT) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONGAUNT)
	{
		// ad_ThrowGib(4, 3 + rint(random()*2));
		t0 = QI(3.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 2 + rint(random()*2));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONWIZARD) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONWIZARD)
	{
		// ad_ThrowGib(4, 3 + rint(random()*3));
		t0 = QI(3.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// else if (self.ad_classtype == ad_CT_MONSHAM) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONSHAM)
	{
		// ad_ThrowGib(3, 1);
		qc::ad_ThrowGib(3.0f, 1.0f);
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 2 + rint(random()*4));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype ==  ad_CT_MONBOGLORD) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONBOGLORD)
	{
		// ad_ThrowGib(4, 5 + rint(random()*5));
		t0 = QI(5.0f + qbi::rint(qbi::random() * 5.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 10 + rint(random()*10));
		t0 = QI(10.0f + qbi::rint(qbi::random() * 10.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else if (self.ad_classtype ==  ad_CT_MONMINOTAUR) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MONMINOTAUR)
	{
		// ad_ThrowGib(3, 1);
		qc::ad_ThrowGib(3.0f, 1.0f);
		// ad_ThrowGib(4, 2 + rint(random()*4));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 2 + rint(random()*4));
		t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// else {
		// if (self.ad_blockudeath) {
	}
	else
	{
		if (E(G->self)->ad_blockudeath != 0.0f)
		{
			// ad_ThrowGib(3, rint(random()*2));
			F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
			qc::ad_ThrowGib(3.0f, F(OFS_RETURN));
			// else if (random()<0.5) ad_ThrowGib(2, 1);
		}
		else
		{
			t0 = QI(qbi::random() < 0.5f);
			if (t0)
			{
				qc::ad_ThrowGib(2.0f, 1.0f);
			}
			// ad_ThrowGib(4, 3 + rint(random()*3));
		}
		t0 = QI(3.0f + qbi::rint(qbi::random() * 3.0f));
		qc::ad_ThrowGib(4.0f, QF(t0));
		// ad_ThrowGib(5, 1 + rint(random()*1));
		t0 = QI(1.0f + qbi::rint(qbi::random()));
		qc::ad_ThrowGib(5.0f, QF(t0));
		// if (self.ad_headmdl != "") {
	}
	if (QI(QCPP_SNE(E(G->self)->ad_headmdl, QSTR(53418, ""))))
	{
		// if (self.max_health == ad_MON_NOGIBVELOCITY)
		if (E(G->self)->max_health == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// ad_ThrowGib(4, rint(random()*4));
			F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
			qc::ad_ThrowGib(4.0f, F(OFS_RETURN));
			// else ad_ThrowGib(25, 1);
		}
		else
		{
			qc::ad_ThrowGib(25.0f, 1.0f);
			// ad_entity_hide (self);
		}
	}
	qc::ad_entity_hide(G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:794
void ad_monster_check_gib ()
{
	QCPP_ENTERF(10089, 3);
	float t0;
	// if (self.ad_gibhealth == ad_MON_NEVERGIB) return;
	if (E(G->self)->ad_gibhealth == G->ad_MON_NEVERGIB)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_touchedvoid) { ad_entity_hide(self); return; }
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide(G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gibbed) return;
	if (E(G->self)->ad_gibbed != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gibondeath) self.health = self.ad_gibhealth;
	if (E(G->self)->ad_gibondeath != 0.0f)
	{
		QSETF(G->self, fld::health, 466995, E(G->self)->ad_gibhealth);
	}
	// if ( self.health < (self.ad_gibhealth + 1) || self.ad_gibondeath) {
	t0 = E(G->self)->health < (E(G->self)->ad_gibhealth + 1.0f);
	if (t0 || E(G->self)->ad_gibondeath)
	{
		// ad_monster_ThrowGib();
		qc::ad_monster_ThrowGib();
		// ad_monster_gibrandomizer();
		qc::ad_monster_gibrandomizer();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_gibs.qc:821
void ad_monster_flrbody_gib (int ad_onflr, float ad_impactdmg)
{
	QCPP_ENTERF(10090, 9);
	int ad_tself, ad_tother;
	// ad_onflr.ad_bodyonflr = ad_string_null; // no more body gibbing
	QSETI(ad_onflr, fld::ad_bodyonflr, 467007, G->ad_string_null);
	// ad_tself = self; ad_tother = other; // save self/other
	ad_tself = G->self;
	ad_tother = G->other;
	// self = ad_onflr; other = ad_tself; // switch around
	G->self = ad_onflr;
	G->other = ad_tself;
	// if (ad_onflr.ad_classgroup == ad_CG_ZOMBIE) {
	if (E(ad_onflr)->ad_classgroup == G->ad_CG_ZOMBIE)
	{
		// self.health = 0;
		QSETF(G->self, fld::health, 467016, 0.0f);
		// ad_Killed(ad_onflr, ad_tself);
		qc::ad_Killed(ad_onflr, ad_tself);
		// else {
		// self.max_health = ad_MON_NOGIBVELOCITY; // use minimal velocity
	}
	else
	{
		QSETF(G->self, fld::max_health, 467022, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// ad_monster_ThrowGib();   // throw parts
		qc::ad_monster_ThrowGib();
		// self = ad_tself; other = ad_tother; // switch back
	}
	G->self = ad_tself;
	G->other = ad_tother;
	// ad_SpawnBlood (ad_onflr, ad_onflr.origin, '0 0 50', ad_impactdmg*4);
	qc::ad_SpawnBlood(ad_onflr, E(ad_onflr)->origin, glm::vec3(0.0f, 0.0f, 50.0f), ad_impactdmg * 4.0f);
	// if (ad_onflr.ad_bodyonflrtrig) ad_trigger_strs(ad_onflr.ad_bodyonflrtrig,self);
	if (E(ad_onflr)->ad_bodyonflrtrig)
	{
		qc::ad_trigger_strs(QI(QF(E(ad_onflr)->ad_bodyonflrtrig)), G->self);
	}
	// ad_entity_hide(ad_onflr);
	qc::ad_entity_hide(ad_onflr);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_precache_stonegibs ()
{
	float *const qg = qcvm->globals;
	qc::ad_precache_stonegibs ();
	QCPP_DONEG();
}
void ad_precache_poisongibs ()
{
	float *const qg = qcvm->globals;
	qc::ad_precache_poisongibs ();
	QCPP_DONEG();
}
void ad_precache_bloodgibs ()
{
	float *const qg = qcvm->globals;
	qc::ad_precache_bloodgibs ();
	QCPP_DONEG();
}
void ad_check_gibsound ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_gibsound (F(OFS_PARM0));
}
void ad_DPP_blood_trail ()
{
	float *const qg = qcvm->globals;
	qc::ad_DPP_blood_trail (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_DirectionForDamage ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_DirectionForDamage (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_RemoveGib ()
{
	float *const qg = qcvm->globals;
	qc::ad_RemoveGib ();
	QCPP_DONEG();
}
void ad_CheckFloorGib ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckFloorGib ();
	QCPP_DONEG();
}
void ad_TouchGib ()
{
	float *const qg = qcvm->globals;
	qc::ad_TouchGib ();
	QCPP_DONEG();
}
void ad_ThrowGib ()
{
	float *const qg = qcvm->globals;
	qc::ad_ThrowGib (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_monster_ThrowGib ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_ThrowGib ();
	QCPP_DONEG();
}
void ad_monster_check_gib ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_check_gib ();
	QCPP_DONEG();
}
void ad_monster_flrbody_gib ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_flrbody_gib (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
