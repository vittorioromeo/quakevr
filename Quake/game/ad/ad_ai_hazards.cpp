// ad_ai_hazards.cpp -- the game code of QuakeC's ad/ad_ai_hazards.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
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
constexpr int ad_proj_limit = 3865;
constexpr int ad_dpp_flame = 3720;
constexpr int ad_proj_count = 3864;
constexpr int ad_proj_source = 3870;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int ad_attack_finished = 3034;
constexpr int ad_part_exitpuff = 3740;
constexpr int ad_part_exitbusy = 3743;
constexpr int ad_walkframe = 3033;
constexpr int frame = 30;
constexpr int volume = 540;
constexpr int velocity = 16;
constexpr int ad_pain_finished = 3035;
constexpr int ad_part_qctrail = 3721;
constexpr int solid = 9;
constexpr int dmg = 518;
constexpr int cnt = 519;
constexpr int ad_infightextra = 3529;
constexpr int ad_part_soundtimer = 3739;
constexpr int ad_part_soundmiss = 3738;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_attack_speed = 3422;
constexpr int view_ofs = 62;
constexpr int origin = 10;
constexpr int oldorigin = 13;
constexpr int movetype = 8;
constexpr int touch = 42;
constexpr int ad_part_exitsound = 3742;
constexpr int ad_part_exitfade = 3741;
constexpr int lip = 528;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int avelocity = 22;
constexpr int noise = 101;
constexpr int ad_part_trstyle = 3722;
constexpr int pos2 = 533;
constexpr int t_length = 500;
constexpr int pos1 = 530;
constexpr int height = 536;
constexpr int ad_pos3 = 3075;
constexpr int ad_pos3_z = 3077;
constexpr int count = 527;
constexpr int ad_proj_trcont = 3871;
constexpr int movedir = 96;
constexpr int ad_proj_trqty = 3872;
constexpr int ad_attack_expflame = 3448;
constexpr int ad_proj_trdist = 3873;
constexpr int ad_proj_trwobble = 3875;
constexpr int ad_proj_trstep = 3874;
constexpr int ad_proj_trdmg = 3877;
constexpr int ad_proj_trlife = 3876;
constexpr int speed = 470;
constexpr int ad_finaldest = 3068;
constexpr int ad_finaldest_z = 3070;
constexpr int angles = 19;
constexpr int ad_part_soundtouch = 3737;
constexpr int ad_traileffectnum = 3660;
constexpr int effects = 32;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
constexpr int setsize = 5;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int pointcontents = 36;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_hazards.qc:78
void ad_PreCache_Flame ()
{
	QCPP_ENTERF(10217, 2);
	// precache_model (ad_MODEL_PROJ_FLAMETINY);  // 16 (wide) x  48 (high)
	I(OFS_PARM0) = G->ad_MODEL_PROJ_FLAMETINY;
	QCPP_BUILTIN(473422, 1, 19); // precache_model
	// precache_model (ad_MODEL_PROJ_FLAMESML);  // 24 (wide) x  64 (high)
	I(OFS_PARM0) = G->ad_MODEL_PROJ_FLAMESML;
	QCPP_BUILTIN(473424, 1, 19); // precache_model
	// precache_model (ad_MODEL_PROJ_FLAMEMED);  // 32 (wide) x  96 (high)
	I(OFS_PARM0) = G->ad_MODEL_PROJ_FLAMEMED;
	QCPP_BUILTIN(473426, 1, 19); // precache_model
	// precache_sound ("ambience/flames1.wav");
	I(OFS_PARM0) = QSTR(67614, "ambience/flames1.wav");
	QCPP_BUILTIN(473428, 1, 18); // precache_sound
	// precache_sound ("ambience/flames2.wav");
	I(OFS_PARM0) = QSTR(67615, "ambience/flames2.wav");
	QCPP_BUILTIN(473430, 1, 18); // precache_sound
	// precache_sound ("ambience/flames3.wav");
	I(OFS_PARM0) = QSTR(67616, "ambience/flames3.wav");
	QCPP_BUILTIN(473432, 1, 18); // precache_sound
	// precache_sound ("ambience/flames4.wav");
	I(OFS_PARM0) = QSTR(67617, "ambience/flames4.wav");
	QCPP_BUILTIN(473434, 1, 18); // precache_sound
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:91
void ad_PreCache_BlueFlame ()
{
	QCPP_ENTERF(10218, 2);
	// precache_model (ad_MODEL_PROJ_BFLAMETINY);  // 16 (wide) x  48 (high)
	I(OFS_PARM0) = G->ad_MODEL_PROJ_BFLAMETINY;
	QCPP_BUILTIN(473437, 1, 19); // precache_model
	// precache_model (ad_MODEL_PROJ_BFLAMESML);  // 24 (wide) x  64 (high)
	I(OFS_PARM0) = G->ad_MODEL_PROJ_BFLAMESML;
	QCPP_BUILTIN(473439, 1, 19); // precache_model
	// precache_model (ad_MODEL_PROJ_BFLAMEMED);  // 32 (wide) x  96 (high)
	I(OFS_PARM0) = G->ad_MODEL_PROJ_BFLAMEMED;
	QCPP_BUILTIN(473441, 1, 19); // precache_model
	// precache_sound ("ambience/flames1.wav");
	I(OFS_PARM0) = QSTR(67614, "ambience/flames1.wav");
	QCPP_BUILTIN(473443, 1, 18); // precache_sound
	// precache_sound ("ambience/flames2.wav");
	I(OFS_PARM0) = QSTR(67615, "ambience/flames2.wav");
	QCPP_BUILTIN(473445, 1, 18); // precache_sound
	// precache_sound ("ambience/flames3.wav");
	I(OFS_PARM0) = QSTR(67616, "ambience/flames3.wav");
	QCPP_BUILTIN(473447, 1, 18); // precache_sound
	// precache_sound ("ambience/flames4.wav");
	I(OFS_PARM0) = QSTR(67617, "ambience/flames4.wav");
	QCPP_BUILTIN(473449, 1, 18); // precache_sound
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:107
float ad_HazardProjectile_CheckLimit (int ad_targ, float ad_maxextra)
{
	QCPP_ENTERF(10219, 3);
	// if (ad_targ.ad_proj_limit <= 0) {
	if (E(ad_targ)->ad_proj_limit <= 0.0f)
	{
		// ad_targ.ad_proj_limit = ad_PROJ_MAXLIMIT;
		QSETF(ad_targ, fld::ad_proj_limit, 473454, G->FL_MONSTER_);
		// dprint("\b[HAZARD]\b Monster ("); dprint(ad_targ.classname);
		QBUILTIN(qb::dprint, QSTR(67618, "........ Monster ("));
		QBUILTIN(qb::dprint, QF(E(ad_targ)->classname));
		// dprint(") Setup Max ("); dprint(ftos(ad_targ.ad_proj_limit));
		QBUILTIN(qb::dprint, QSTR(67619, ") Setup Max ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->ad_proj_limit));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (ad_targ.ad_dpp_flame == 0) ad_targ.ad_dpp_flame = 0.02;
	if (E(ad_targ)->ad_dpp_flame == 0.0f)
	{
		QSETF(ad_targ, fld::ad_dpp_flame, 473471, 0.0199999996f);
	}
	// if (ad_targ.ad_proj_count < (ad_targ.ad_proj_limit - ad_maxextra)) return ad_TRUE;
	if (E(ad_targ)->ad_proj_count < (E(ad_targ)->ad_proj_limit - ad_maxextra))
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_hazards.qc:134
void ad_HazardProjectile_AddCounter (int ad_targ)
{
	QCPP_ENTERF(10220, 3);
	// if (ad_targ.ad_proj_source != world) {
	if (E(ad_targ)->ad_proj_source != G->world)
	{
		// if (ad_targ.ad_proj_source.ad_proj_count >= 0) {
		if (E(E(ad_targ)->ad_proj_source)->ad_proj_count >= 0.0f)
		{
			// ad_targ.ad_proj_source.ad_proj_count = ad_targ.ad_proj_source.ad_proj_count + 1;
			QSETF(E(ad_targ)->ad_proj_source, fld::ad_proj_count, 473491, E(E(ad_targ)->ad_proj_source)->ad_proj_count + 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:148
void ad_HazardProjectile_Finished (int ad_targ)
{
	QCPP_ENTERF(10221, 3);
	// if (ad_targ.ad_proj_source != world) {
	if (E(ad_targ)->ad_proj_source != G->world)
	{
		// if (ad_targ.ad_proj_source.ad_proj_count > 0) {
		if (E(E(ad_targ)->ad_proj_source)->ad_proj_count > 0.0f)
		{
			// ad_targ.ad_proj_source.ad_proj_count = ad_targ.ad_proj_source.ad_proj_count - 1;
			QSETF(E(ad_targ)->ad_proj_source, fld::ad_proj_count, 473505, E(E(ad_targ)->ad_proj_source)->ad_proj_count - 1.0f);
		}
		// ad_targ.ad_proj_source = world;
	}
	QSETI(ad_targ, fld::ad_proj_source, 473507, G->world);
	// if (ad_targ.ad_part_exitpuff)
	if (E(ad_targ)->ad_part_exitpuff != 0.0f)
	{
		// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, ad_targ.origin+ad_targ.view_ofs, "");
		qc::ad_SpawnExplosion(G->IID_EARTHQUAKE_, E(ad_targ)->origin + E(ad_targ)->view_ofs, QSTR(53425, ""));
	}
	// if (ad_targ.ad_part_exitsound) {
	if (E(ad_targ)->ad_part_exitsound != 0.0f)
	{
		// sound(ad_targ, ad_CHAN_WEAPON, ad_SOUND_EMPTY, 1, 1);
		qc::sound(ad_targ, G->TRUE_, G->ad_SOUND_EMPTY, 1.0f, 1.0f);
		// sound(ad_targ, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, 1);
		qc::sound(ad_targ, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, 1.0f);
		// sound(ad_targ, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, 1);
		qc::sound(ad_targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, 1.0f);
		// sound(ad_targ, ad_CHAN_BODY, ad_SOUND_EMPTY, 1, 1);
		qc::sound(ad_targ, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, 1.0f);
	}
	// if (ad_targ.ad_part_exitfade) {
	if (E(ad_targ)->ad_part_exitfade != 0.0f)
	{
		// ad_entity_stop(ad_targ);
		qc::ad_entity_stop(ad_targ);
		// ad_targ.nextthink = time + 0.02;
		QSETF(ad_targ, fld::nextthink, 473552, G->time + 0.0199999996f);
		// ad_targ.think = ad_model_fade;
		QSETI(ad_targ, fld::think, 473554, G->ad_model_fade);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_remove(ad_targ, 0.1);
	qc::ad_entity_remove(ad_targ, 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:183
void ad_HazardProjectile_Exit ()
{
	QCPP_ENTERF(10222, 2);
	// void() ad_HazardProjectile_Exit = { ad_HazardProjectile_Finished(self); };
	I(OFS_PARM0) = G->self;
	QCPP_CALL(473562, 1, qct::ad_HazardProjectile_Finished);
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:187
void ad_Animate_HazardProjectile ()
{
	QCPP_ENTERF(10223, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// if (self.owner.ad_part_exitbusy > 0 && self.ad_part_exitbusy == ad_FALSE) {
	t0 = QI(E(E(G->self)->owner)->ad_part_exitbusy > 0.0f);
	if (t0)
	{
		t1 = E(G->self)->ad_part_exitbusy == G->cVR_OffHand;
	}
	if (QF(t0) && t1)
	{
		// if (random() < 0.5) self.ad_attack_finished = 0;
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			QSETF(G->self, fld::ad_attack_finished, 473575, 0.0f);
			// else self.ad_attack_finished = time + 0.05;
		}
		else
		{
			QSETF(G->self, fld::ad_attack_finished, 473579, G->time + 0.0500000007f);
			// if (self.ad_part_exitpuff && random() < 0.5)
		}
		t0 = QI(E(G->self)->ad_part_exitpuff);
		t1 = QF(t0) != 0.0f;
		if (QI(t1))
		{
			t1 = qbi::random() < 0.5f;
		}
		if (QF(t0) && t1)
		{
			// self.ad_part_exitpuff = ad_FALSE;
			QSETF(G->self, fld::ad_part_exitpuff, 473588, 0.0f);
		}
		// self.ad_part_exitbusy = ad_TRUE;
		QSETF(G->self, fld::ad_part_exitbusy, 473590, G->TRUE_);
	}
	// if (self.ad_attack_finished < time) {ad_HazardProjectile_Finished(self); return;}
	if (E(G->self)->ad_attack_finished < G->time)
	{
		qc::ad_HazardProjectile_Finished(G->self);
		QCPP_LEAVE(); return;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 473600, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe >= ad_FRAME_FLAME) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe >= G->VR_GRAB_GRENADE_POUCH_)
	{
		QSETF(G->self, fld::ad_walkframe, 473605, 0.0f);
	}
	// self.frame = self.ad_walkframe;
	t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 473608));
	QCPP_STOREP(QI(t1), QI(E(G->self)->ad_walkframe));
	// if (self.noise != "" && self.volume < time) {
	t0 = QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, "")));
	if (t0)
	{
		t1 = E(G->self)->volume < G->time;
	}
	if (QF(t0) && t1)
	{
		// sound(self, ad_CHAN_AUTO, self.noise, 0.3, ad_ATTN_IDLE);
		qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise)), 0.300000012f, G->VR_ATT_DAGGER_);
		// self.volume = time + 1;
		t1 = QF(QCPP_ADDRESS(G->self, fld::volume, 473624));
		QCPP_STOREP(QI(t1), QI(G->time + 1.0f));
	}
	// if (ad_ext_dppart) {
	if (G->ad_ext_dppart != 0.0f)
	{
		// if (self.owner.ad_dpp_flame > 0) {
		if (E(E(G->self)->owner)->ad_dpp_flame > 0.0f)
		{
			// if (ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && random() < self.owner.ad_dpp_flame) {
			F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
			t0 = QI(F(OFS_RETURN) == G->cVR_OffHand);
			if (t0)
			{
				F(OFS_RETURN) = qbi::random();
				t1 = F(OFS_RETURN) < E(E(G->self)->owner)->ad_dpp_flame;
			}
			if (QF(t0) && t1)
			{
				// if (self.ad_part_style == ad_PARTICLE_BURST_RED)
				if (E(G->self)->ad_part_style == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					// pointparticles(particleeffectnum(ad_DPP_FLAMES), self.origin, '0 0 0', 1);
					QBUILTIN(qb::particleeffectnum, G->ad_DPP_FLAMES);
					QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
				}
				// else {
				// if (random() < 0.05) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
			}
		}
	}
	else
	{
		t0 = QI(qbi::random() < 0.0500000007f);
		if (t0)
		{
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 250.0f);
		}
		// if (random() < self.ad_part_chance)
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->ad_part_chance)
		{
			// ad_particle_explode(self.origin+self.ad_part_ofs, self.ad_part_base+random()*self.ad_part_rand, self.ad_part_life+random(), self.ad_part_style, 0);
			v0 = E(G->self)->origin + E(G->self)->ad_part_ofs;
			t0 = QI(E(G->self)->ad_part_base);
			F(OFS_RETURN) = qbi::random();
			t0 = QI(QF(t0) + (F(OFS_RETURN) * E(G->self)->ad_part_rand));
			t1 = E(G->self)->ad_part_life;
			t1 = t1 + qbi::random();
			qc::ad_particle_explode(v0, QF(t0), t1, E(G->self)->ad_part_style, 0.0f);
		}
		// self.think = ad_Animate_HazardProjectile;
	}
	QSETI(G->self, fld::think, 473682, G->ad_Animate_HazardProjectile);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 473685, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:241
void ad_Touch_HazardProjectile ()
{
	QCPP_ENTERF(10224, 3);
	float t0;
	int t1;
	// if (self.ad_touchedvoid) return;    // Marked for removal
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_skycontent(self.origin)) { ad_HazardProjectile_Finished(self); return;}
	t0 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t0))
	{
		qc::ad_HazardProjectile_Finished(G->self);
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
	// if (other.ad_classgroup == ad_CG_PROJHAZARD) return; // Touching other hazards
	if (E(G->other)->ad_classgroup == G->ad_CG_PROJHAZARD)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished < time) return; // Hazard finished, no more touch
	if (E(G->self)->ad_attack_finished < G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_pain_finished > time) return;  // Slow down touch damage
	if (E(G->self)->ad_pain_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.velocity = self.velocity * 0.5; // Slow down velocity bounce
	QSETV3(G->self, fld::velocity, 473721, E(G->self)->velocity * 0.5f);
	// self.ad_pain_finished = time + 0.1;  // Slow down touch/pain cycle
	QSETF(G->self, fld::ad_pain_finished, 473724, G->time + 0.100000001f);
	// self.ad_part_qctrail = ad_FALSE;    // No more particle trail effect
	QSETF(G->self, fld::ad_part_qctrail, 473726, 0.0f);
	// if (self.solid != ad_SOLID_TRIGGER) {
	if (E(G->self)->solid != G->TRUE_)
	{
		// self.solid = ad_SOLID_TRIGGER;
		QSETF(G->self, fld::solid, 473731, G->TRUE_);
		// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	}
	// if (other.takedamage) {
	if (E(G->other)->takedamage != 0.0f)
	{
		// if (other.ad_classgroup == self.owner.ad_classgroup) self.dmg = 0;
		if (E(G->other)->ad_classgroup == E(E(G->self)->owner)->ad_classgroup)
		{
			QSETF(G->self, fld::dmg, 473745, 0.0f);
			// else {
			// self.dmg = 1;
		}
		else
		{
			QSETF(G->self, fld::dmg, 473748, 1.0f);
			// self.cnt = 1 + ad_skill;
			QSETF(G->self, fld::cnt, 473751, 1.0f + G->ad_skill);
			// while (self.cnt > 0) {
			for (;;)
			{
				QCPP_LOOP(3);
				if (!(E(G->self)->cnt > 0.0f)) break;
				// self.dmg = self.dmg + random();
				t0 = E(G->self)->dmg;
				t0 = t0 + qbi::random();
				QSETF(G->self, fld::dmg, 473759, t0);
				// self.cnt = self.cnt - 1;
				QSETF(G->self, fld::cnt, 473763, E(G->self)->cnt - 1.0f);
			}
			// }
			// if (other.flags & ad_FL_CLIENT && other.ad_moditems & ad_IT_ARTLAVASHIELD) {
		}
		t0 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI((float)((int)E(G->other)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
		}
		if (t0 && QF(t1))
		{
			// ad_PlayLavaShieldSound(other);
			qc::ad_PlayLavaShieldSound(G->other);
			// if (self.dmg > 0) self.dmg = floor(self.dmg * 0.5);
			if (E(G->self)->dmg > 0.0f)
			{
				F(OFS_RETURN) = qbi::floor(E(G->self)->dmg * 0.5f);
				QSETF(G->self, fld::dmg, 473782, F(OFS_RETURN));
			}
			// if (self.ad_infightextra <= 0) self.ad_infightextra = 1;
		}
		if (E(G->self)->ad_infightextra <= 0.0f)
		{
			QSETF(G->self, fld::ad_infightextra, 473787, 1.0f);
		}
		// if (self.dmg > 0) self.dmg = floor(self.ad_infightextra * self.dmg);
		if (E(G->self)->dmg > 0.0f)
		{
			t1 = QI(E(G->self)->dmg);
			F(OFS_RETURN) = qbi::floor(E(G->self)->ad_infightextra * QF(t1));
			QSETF(G->self, fld::dmg, 473796, F(OFS_RETURN));
		}
		// if (self.dmg > 0) {
		if (!(E(G->self)->dmg > 0.0f)) goto s473844;
		// ad_spawn_touchblood (self, other, self.dmg);
		qc::ad_spawn_touchblood(G->self, G->other, E(G->self)->dmg);
		// ad_T_Damage (other, self, self.owner, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->dmg, G->TRUE_);
		// if (self.ad_part_soundtouch != "" && self.ad_part_soundtimer < time) {
		t0 = QCPP_SNE(E(G->self)->ad_part_soundtouch, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_part_soundtimer < G->time);
		}
		if (!(t0 && QF(t1))) goto s473844;
		// self.ad_part_soundtimer = time + 0.3;
		QSETF(G->self, fld::ad_part_soundtimer, 473819, G->time + 0.300000012f);
		// self.volume = 0.5 + (random() * 0.5);
		t0 = qbi::random() * 0.5f;
		QSETF(G->self, fld::volume, 473824, 0.5f + t0);
		// sound (self, ad_CHAN_WEAPON, self.ad_part_soundtouch, self.volume, ad_ATTN_FEET);
		qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->ad_part_soundtouch)), E(G->self)->volume, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_part_soundmiss != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_part_soundmiss, QSTR(53425, ""))))
	{
		// sound (self, ad_CHAN_WEAPON, self.ad_part_soundmiss, 1, ad_ATTN_FEET);
		qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->ad_part_soundmiss)), 1.0f, G->VR_ATT_DAGGER_);
		// self.ad_part_soundmiss = "";
		QSETI(G->self, fld::ad_part_soundmiss, 473842, QSTR(53425, ""));
	}
	// };
s473844:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:323
float ad_SpriteCount_Flame (glm::vec3 ad_waveqty)
{
	QCPP_ENTERF(10225, 4);
	float ad_wave_count;
	// ad_wave_count = ad_waveqty_x + (ad_skill * ad_waveqty_y);
	ad_wave_count = ad_waveqty.x + (G->ad_skill * ad_waveqty.y);
	// if (ad_wave_count > ad_waveqty_z) ad_wave_count = ad_waveqty_z;
	if (ad_wave_count > ad_waveqty.z)
	{
		ad_wave_count = ad_waveqty.z;
	}
	// return ad_wave_count;
	return QRET(ad_wave_count);
}

// ad/ad_ai_hazards.qc:333
void ad_Launch_Flame (int ad_targ, glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_color, float ad_proj_size, float ad_proj_life, float ad_proj_speed)
{
	QCPP_ENTERF(10226, 3);
	float t0, t1;
	// if ( !(ad_HazardProjectile_CheckLimit(ad_targ,1)) ) return;
	t0 = qc::ad_HazardProjectile_CheckLimit(ad_targ, 1.0f);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.owner = ad_targ;
	QSETI(G->ad_newmis, fld::owner, 473859, ad_targ);
	// ad_newmis.classname = "proj_flame"; // obj name, not really used anymore
	QSETI(G->ad_newmis, fld::classname, 473861, QSTR(67620, "proj_flame"));
	// ad_newmis.ad_classtype = ad_CT_PROJ_FLAME; // Class type number, quick identity
	QSETF(G->ad_newmis, fld::ad_classtype, 473863, G->ad_CT_PROJ_FLAME);
	// ad_newmis.ad_classgroup = ad_CG_PROJHAZARD; // Special Hazard Projectile Type
	QSETF(G->ad_newmis, fld::ad_classgroup, 473865, G->ad_CG_PROJHAZARD);
	// ad_newmis.ad_attack_speed = ad_proj_speed;  // Projectile Speed (velocity)
	QSETF(G->ad_newmis, fld::ad_attack_speed, 473867, ad_proj_speed);
	// ad_newmis.view_ofs = '0 0 16';    // Offset for particle effects
	QSETV3(G->ad_newmis, fld::view_ofs, 473869, glm::vec3(0.0f, 0.0f, 16.0f));
	// ad_newmis.oldorigin = ad_newmis.origin = ad_org; // Save starting origin
	QSETV3(G->ad_newmis, fld::origin, 473871, ad_org);
	QSETV3(G->ad_newmis, fld::oldorigin, 473873, ad_org);
	// setorigin (ad_newmis, ad_newmis.origin);  // Move to start point
	QBUILTIN(qb::setorigin, G->ad_newmis, E(G->ad_newmis)->origin);
	// if (ad_newmis.ad_attack_speed <= 0) ad_newmis.movetype = ad_MOVETYPE_NONE;
	if (E(G->ad_newmis)->ad_attack_speed <= 0.0f)
	{
		QSETF(G->ad_newmis, fld::movetype, 473881, 0.0f);
		// else ad_newmis.movetype = ad_MOVETYPE_BOUNCE;
	}
	else
	{
		QSETF(G->ad_newmis, fld::movetype, 473884, G->MOVETYPE_BOUNCE_);
		// ad_newmis.solid = ad_SOLID_TRIGGER;
	}
	QSETF(G->ad_newmis, fld::solid, 473886, G->TRUE_);
	// if (ad_targ.flags & ad_FL_MONSTER && ad_targ.enemy.flags & ad_FL_MONSTER) {
	t0 = (float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(E(ad_targ)->enemy)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		// ad_newmis.ad_infightextra = ad_targ.ad_infightextra;
		QSETF(G->ad_newmis, fld::ad_infightextra, 473898, E(ad_targ)->ad_infightextra);
	}
	// ad_newmis.touch = ad_Touch_HazardProjectile;
	QSETI(G->ad_newmis, fld::touch, 473900, G->ad_Touch_HazardProjectile);
	// if (ad_proj_life <= 0)
	if (ad_proj_life <= 0.0f)
	{
		// ad_newmis.ad_attack_finished = time + ad_LIFE_FLAME + random() + random();
		t0 = G->time + G->AID_LAVA_NAILS_;
		t0 = t0 + qbi::random();
		t0 = t0 + qbi::random();
		QSETF(G->ad_newmis, fld::ad_attack_finished, 473909, t0);
		// else ad_newmis.ad_attack_finished = time + ad_proj_life;
	}
	else
	{
		QSETF(G->ad_newmis, fld::ad_attack_finished, 473913, G->time + ad_proj_life);
		// ad_newmis.ad_part_exitpuff = ad_targ.ad_part_exitpuff;
	}
	QSETF(G->ad_newmis, fld::ad_part_exitpuff, 473916, E(ad_targ)->ad_part_exitpuff);
	// ad_newmis.ad_part_exitsound = ad_targ.ad_part_exitsound;
	QSETF(G->ad_newmis, fld::ad_part_exitsound, 473919, E(ad_targ)->ad_part_exitsound);
	// ad_newmis.ad_part_exitfade = ad_targ.ad_part_exitfade;
	QSETF(G->ad_newmis, fld::ad_part_exitfade, 473922, E(ad_targ)->ad_part_exitfade);
	// ad_newmis.ad_proj_source = ad_targ;
	QSETI(G->ad_newmis, fld::ad_proj_source, 473924, ad_targ);
	// ad_HazardProjectile_AddCounter(ad_newmis);
	qc::ad_HazardProjectile_AddCounter(G->ad_newmis);
	// if (ad_proj_size <= 0) {
	if (ad_proj_size <= 0.0f)
	{
		// ad_newmis.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->ad_newmis, fld::lip, 473931, F(OFS_RETURN));
		// if (ad_newmis.lip < 0.2) ad_proj_size = ad_FLAME_MED;
		if (E(G->ad_newmis)->lip < 0.200000003f)
		{
			ad_proj_size = G->AID_LAVA_NAILS_;
			// else if (ad_newmis.lip < 0.5) ad_proj_size = ad_FLAME_SML;
		}
		else if (E(G->ad_newmis)->lip < 0.5f)
		{
			ad_proj_size = G->VR_ATT_DAGGER_;
			// else ad_proj_size = ad_FLAME_TINY;
		}
		else
		{
			ad_proj_size = G->TRUE_;
			// if (ad_proj_size == ad_FLAME_SML) {
		}
	}
	if (ad_proj_size == G->VR_ATT_DAGGER_)
	{
		// ad_newmis.ad_bbmins = '-6 -6 0'; ad_newmis.ad_bbmaxs = '6 6 24';
		QSETV3(G->ad_newmis, fld::ad_bbmins, 473946, glm::vec3(-6.0f, -6.0f, 0.0f));
		QSETV3(G->ad_newmis, fld::ad_bbmaxs, 473948, glm::vec3(6.0f, 6.0f, 24.0f));
		// if (ad_proj_color == ad_FLAME_BLUE) setmodel (ad_newmis, ad_MODEL_PROJ_BFLAMESML);
		if (ad_proj_color == G->VR_ATT_DAGGER_)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BFLAMESML);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_FLAMESML);  // 24x64 BB=12x24
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_FLAMESML);
			// else if (ad_proj_size == ad_FLAME_MED) {
		}
	}
	else if (ad_proj_size == G->AID_LAVA_NAILS_)
	{
		// ad_newmis.ad_bbmins = '-8 -8 0'; ad_newmis.ad_bbmaxs = '8 8 32';
		QSETV3(G->ad_newmis, fld::ad_bbmins, 473962, glm::vec3(-8.0f, -8.0f, 0.0f));
		QSETV3(G->ad_newmis, fld::ad_bbmaxs, 473964, glm::vec3(8.0f, 8.0f, 32.0f));
		// if (ad_proj_color == ad_FLAME_BLUE) setmodel (ad_newmis, ad_MODEL_PROJ_BFLAMEMED);
		if (ad_proj_color == G->VR_ATT_DAGGER_)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BFLAMEMED);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_FLAMEMED);  // 32x96 BB=16x32
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_FLAMEMED);
			// else {
			// ad_newmis.ad_bbmins = '-4 -4 0'; ad_newmis.ad_bbmaxs = '4 4 16';
		}
	}
	else
	{
		QSETV3(G->ad_newmis, fld::ad_bbmins, 473976, glm::vec3(-4.0f, -4.0f, 0.0f));
		QSETV3(G->ad_newmis, fld::ad_bbmaxs, 473978, glm::vec3(4.0f, 4.0f, 16.0f));
		// if (ad_proj_color == ad_FLAME_BLUE) setmodel (ad_newmis, ad_MODEL_PROJ_BFLAMETINY);
		if (ad_proj_color == G->VR_ATT_DAGGER_)
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_BFLAMETINY);
			// else setmodel (ad_newmis, ad_MODEL_PROJ_FLAMETINY); // 16x48 BB=8x16
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_FLAMETINY);
			// setsize (ad_newmis, ad_newmis.ad_bbmins, ad_newmis.ad_bbmaxs);
		}
	}
	QBUILTIN(qb::setsize, G->ad_newmis, E(G->ad_newmis)->ad_bbmins, E(G->ad_newmis)->ad_bbmaxs);
	// ad_newmis.ad_walkframe = rint(random() * ad_FRAME_FLAME);
	F(OFS_RETURN) = qbi::random();
	F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * G->VR_GRAB_GRENADE_POUCH_);
	QSETF(G->ad_newmis, fld::ad_walkframe, 473996, F(OFS_RETURN));
	// if (ad_newmis.ad_walkframe >= ad_FRAME_FLAME) ad_newmis.ad_walkframe = 0;
	if (E(G->ad_newmis)->ad_walkframe >= G->VR_GRAB_GRENADE_POUCH_)
	{
		QSETF(G->ad_newmis, fld::ad_walkframe, 474001, 0.0f);
	}
	// ad_newmis.frame = ad_newmis.ad_walkframe;
	QSETF(G->ad_newmis, fld::frame, 474004, E(G->ad_newmis)->ad_walkframe);
	// ad_newmis.velocity = ad_dir;
	QSETV3(G->ad_newmis, fld::velocity, 474006, ad_dir);
	// ad_newmis.avelocity = '0 0 0';
	QSETV3(G->ad_newmis, fld::avelocity, 474008, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_newmis.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->ad_newmis, fld::lip, 474011, F(OFS_RETURN));
	// if (ad_newmis.lip < 0.25) ad_newmis.noise = "ambience/flames1.wav";
	if (E(G->ad_newmis)->lip < 0.25f)
	{
		QSETI(G->ad_newmis, fld::noise, 474016, QSTR(67614, "ambience/flames1.wav"));
		// else if (ad_newmis.lip < 0.5) ad_newmis.noise = "ambience/flames2.wav";
	}
	else if (E(G->ad_newmis)->lip < 0.5f)
	{
		QSETI(G->ad_newmis, fld::noise, 474022, QSTR(67615, "ambience/flames2.wav"));
		// else if (ad_newmis.lip < 0.75) ad_newmis.noise = "ambience/flames3.wav";
	}
	else if (E(G->ad_newmis)->lip < 0.75f)
	{
		QSETI(G->ad_newmis, fld::noise, 474028, QSTR(67616, "ambience/flames3.wav"));
		// else ad_newmis.noise = "ambience/flames4.wav";
	}
	else
	{
		QSETI(G->ad_newmis, fld::noise, 474031, QSTR(67617, "ambience/flames4.wav"));
		// sound(ad_newmis, ad_CHAN_VOICE, ad_newmis.noise, 0.3, ad_ATTN_IDLE);
	}
	qc::sound(G->ad_newmis, G->VR_ATT_DAGGER_, QI(QF(E(G->ad_newmis)->noise)), 0.300000012f, G->VR_ATT_DAGGER_);
	// ad_newmis.volume = time + 1;
	QSETF(G->ad_newmis, fld::volume, 474040, G->time + 1.0f);
	// if (ad_proj_color == ad_FLAME_BLUE) ad_newmis.ad_part_trstyle = ad_PARTICLE_TRAIL_PLASMA;
	if (ad_proj_color == G->VR_ATT_DAGGER_)
	{
		QSETF(G->ad_newmis, fld::ad_part_trstyle, 474044, G->MOVETYPE_BOUNCE_);
	}
	// ad_newmis.ad_part_trstyle = ad_PARTICLE_TRAIL_YELLOW;
	QSETF(G->ad_newmis, fld::ad_part_trstyle, 474046, G->TRUE_);
	// ad_Default_ParticleTrail(ad_newmis);
	qc::ad_Default_ParticleTrail(G->ad_newmis);
	// ad_newmis.nextthink = time + 0.1;
	QSETF(G->ad_newmis, fld::nextthink, 474051, G->time + 0.100000001f);
	// ad_newmis.think = ad_Animate_HazardProjectile;
	QSETI(G->ad_newmis, fld::think, 474053, G->ad_Animate_HazardProjectile);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:441
void ad_Fire_Trail ()
{
	QCPP_ENTERF(10227, 3);
	float ad_trblocked, ad_trstepup, t0;
	glm::vec3 v0;
	// if (self.count < 0) return;
	if (E(G->self)->count < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(ad_HazardProjectile_CheckLimit(self.owner,1)) ) ad_trblocked = ad_TRUE;
	t0 = qc::ad_HazardProjectile_CheckLimit(QI(QF(E(G->self)->owner)), 1.0f);
	if (!QI(t0))
	{
		ad_trblocked = G->TRUE_;
		// else {
		// ad_trblocked = ad_trstepup = ad_FALSE;
	}
	else
	{
		ad_trstepup = G->cVR_OffHand;
		ad_trblocked = G->cVR_OffHand;
		// self.pos2 = self.pos1 + (self.movedir * self.owner.ad_proj_trdist);
		v0 = E(G->self)->pos1 + (E(G->self)->movedir * E(E(G->self)->owner)->ad_proj_trdist);
		QSETV3(G->self, fld::pos2, 474075, v0);
		// if (pointcontents(self.pos2) == ad_CONTENT_SOLID) {
		QBUILTIN(qb::pointcontents, E(G->self)->pos2);
		if (F(OFS_RETURN) == G->CONTENT_SOLID_)
		{
			// if (pointcontents(self.pos2 + self.ad_finaldest) == ad_CONTENT_EMPTY) {
			QBUILTIN(qb::pointcontents, E(G->self)->pos2 + E(G->self)->ad_finaldest);
			if (F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				// traceline(self.pos2 + self.ad_finaldest, self.pos2, ad_TRUE, self);
				QBUILTIN(qb::traceline, E(G->self)->pos2 + E(G->self)->ad_finaldest, E(G->self)->pos2, G->TRUE_, G->self);
				// self.pos2 = trace_endpos + '0 0 8';
				QSETV3(G->self, fld::pos2, 474096, G->trace_endpos + glm::vec3(0.0f, 0.0f, 8.0f));
				// ad_trstepup = ad_TRUE;
				ad_trstepup = G->TRUE_;
				// else ad_trblocked = ad_TRUE;
			}
			else
			{
				ad_trblocked = G->TRUE_;
				// if (pointcontents(self.pos2) != ad_CONTENT_EMPTY) ad_trblocked = ad_TRUE;
			}
		}
		QBUILTIN(qb::pointcontents, E(G->self)->pos2);
		if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			ad_trblocked = G->TRUE_;
			// else {
			// traceline(self.pos1, self.pos2, ad_TRUE, self);
		}
		else
		{
			QBUILTIN(qb::traceline, E(G->self)->pos1, E(G->self)->pos2, G->TRUE_, G->self);
			// if (trace_fraction < 1 && ad_trstepup == ad_FALSE) ad_trblocked = ad_TRUE;
			if ((G->trace_fraction < 1.0f) && (ad_trstepup == G->cVR_OffHand))
			{
				ad_trblocked = G->TRUE_;
				// else {
				// traceline(self.pos2, self.pos2 - (self.ad_finaldest*2), ad_TRUE, self);
			}
			else
			{
				QBUILTIN(qb::traceline, E(G->self)->pos2, E(G->self)->pos2 - (E(G->self)->ad_finaldest * 2.0f), G->TRUE_, G->self);
				// self.t_length = fabs(self.pos1_z - trace_endpos_z);
				F(OFS_RETURN) = qbi::fabs(E(G->self)->pos1.z - G->trace_endpos.z);
				QSETF(G->self, fld::t_length, 474130, F(OFS_RETURN));
				// if ( self.t_length > (self.owner.ad_proj_trstep+8)) ad_trblocked = ad_TRUE;
				if (E(G->self)->t_length > (E(E(G->self)->owner)->ad_proj_trstep + 8.0f))
				{
					ad_trblocked = G->TRUE_;
				}
				// if (pointcontents(trace_endpos) != ad_CONTENT_EMPTY) ad_trblocked = ad_TRUE;
				QBUILTIN(qb::pointcontents, G->trace_endpos);
				if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
				{
					ad_trblocked = G->TRUE_;
				}
				// if (ad_trblocked == ad_FALSE) {
			}
		}
		if (ad_trblocked == G->cVR_OffHand)
		{
			// self.pos1 = trace_endpos;
			QSETV3(G->self, fld::pos1, 474146, G->trace_endpos);
			// self.height = self.owner.ad_proj_trlife + random() + random();
			t0 = E(E(G->self)->owner)->ad_proj_trlife;
			t0 = t0 + qbi::random();
			t0 = t0 + qbi::random();
			QSETF(G->self, fld::height, 474154, t0);
			// self.ad_pos3 = ad_vecrand(0, self.owner.ad_proj_trwobble, ad_TRUE);
			QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, E(E(G->self)->owner)->ad_proj_trwobble, G->TRUE_));
			QSETV3(G->self, fld::ad_pos3, 474161, QV(OFS_RETURN));
			// self.ad_pos3_z = 0; self.ad_pos3 = self.ad_pos3 + self.pos1;
			QSETF(G->self, fld::ad_pos3_z, 474163, 0.0f);
			QSETV3(G->self, fld::ad_pos3, 474168, E(G->self)->ad_pos3 + E(G->self)->pos1);
			// ad_Launch_Flame (self.owner, self.ad_pos3, '0 0 0', self.lip, -1, self.height, 0);
			qc::ad_Launch_Flame(QI(QF(E(G->self)->owner)), E(G->self)->ad_pos3, glm::vec3(0.0f, 0.0f, 0.0f), E(G->self)->lip, -1.0f, E(G->self)->height, 0.0f);
		}
		// self.count = self.count - 1;
	}
	QSETF(G->self, fld::count, 474180, E(G->self)->count - 1.0f);
	// if (self.count <= 0 || ad_trblocked == ad_TRUE) {
	if ((E(G->self)->count <= 0.0f) || (ad_trblocked == G->TRUE_))
	{
		// self.count = 0;
		QSETF(G->self, fld::count, 474187, 0.0f);
		// self.origin = self.pos1 + '0 0 24';
		QSETV3(G->self, fld::origin, 474191, E(G->self)->pos1 + glm::vec3(0.0f, 0.0f, 24.0f));
		// setorigin(self, self.origin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
		// ad_SpawnExplosion(self.ad_attack_expflame, self.origin, self.noise);
		qc::ad_SpawnExplosion(E(G->self)->ad_attack_expflame, E(G->self)->origin, QI(QF(E(G->self)->noise)));
		// if (self.owner.ad_proj_trdmg > 0)
		if (!(E(E(G->self)->owner)->ad_proj_trdmg > 0.0f)) goto s474218;
		// ad_T_RadiusDamage (self, self.owner, self.owner.ad_proj_trdmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->ad_proj_trdmg, G->world, G->FL_CLIENT_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_Fire_Trail;
	QSETI(G->self, fld::think, 474212, G->ad_Fire_Trail);
	// self.nextthink = time + self.speed;
	QSETF(G->self, fld::nextthink, 474216, G->time + E(G->self)->speed);
	// };
s474218:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:522
void ad_Launch_Trail (glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_color, int ad_proj_sfx)
{
	QCPP_ENTERF(10228, 3);
	float t0;
	// if ( !(ad_HazardProjectile_CheckLimit(self,1)) ) return;
	t0 = qc::ad_HazardProjectile_CheckLimit(G->self, 1.0f);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_proj_trcont) self.ad_proj_trcont = spawn ();
	if (!E(G->self)->ad_proj_trcont)
	{
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_proj_trcont, 474228, I(OFS_RETURN));
	}
	// if (self.ad_proj_trcont.count > 0) return;
	if (E(E(G->self)->ad_proj_trcont)->count > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_proj_trcont.owner = self;
	QSETI(E(G->self)->ad_proj_trcont, fld::owner, 474236, G->self);
	// self.ad_proj_trcont.classname = "proj_trail";
	QSETI(E(G->self)->ad_proj_trcont, fld::classname, 474239, QSTR(67627, "proj_trail"));
	// self.ad_proj_trcont.ad_classtype = ad_CT_CONTROL;
	QSETF(E(G->self)->ad_proj_trcont, fld::ad_classtype, 474242, G->MIN_CHARMER_DISTANCE_);
	// self.ad_proj_trcont.ad_classgroup = ad_CG_PROJHAZARD;
	QSETF(E(G->self)->ad_proj_trcont, fld::ad_classgroup, 474245, G->ad_CG_PROJHAZARD);
	// self.ad_proj_trcont.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_proj_trcont, fld::solid, 474248, 0.0f);
	// self.ad_proj_trcont.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_proj_trcont, fld::movetype, 474251, 0.0f);
	// self.ad_proj_trcont.origin = self.origin + '0 0 64';
	QSETV3(E(G->self)->ad_proj_trcont, fld::origin, 474256, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 64.0f));
	// setorigin(self.ad_proj_trcont, self.ad_proj_trcont.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_proj_trcont), E(E(G->self)->ad_proj_trcont)->origin);
	// setsize(self.ad_proj_trcont, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_proj_trcont), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_proj_trcont.movedir = ad_dir;
	QSETV3(E(G->self)->ad_proj_trcont, fld::movedir, 474267, ad_dir);
	// if (self.ad_proj_trqty <= 0) self.ad_proj_trqty = ad_FLAME_TRCOUNT;
	if (E(G->self)->ad_proj_trqty <= 0.0f)
	{
		QSETF(G->self, fld::ad_proj_trqty, 474272, G->IID_EMPATHY_SHIELDS_);
	}
	// self.ad_proj_trcont.count = self.ad_proj_trqty;
	QSETF(E(G->self)->ad_proj_trcont, fld::count, 474276, E(G->self)->ad_proj_trqty);
	// if (ad_proj_color <= 0) self.ad_proj_trcont.lip = ad_FLAME_RED;
	if (ad_proj_color <= 0.0f)
	{
		QSETF(E(G->self)->ad_proj_trcont, fld::lip, 474281, 0.0f);
		// else self.ad_proj_trcont.lip = ad_proj_color;
	}
	else
	{
		QSETF(E(G->self)->ad_proj_trcont, fld::lip, 474285, ad_proj_color);
		// if (self.ad_proj_trcont.lip == ad_FLAME_BLUE)
	}
	if (E(E(G->self)->ad_proj_trcont)->lip == G->VR_ATT_DAGGER_)
	{
		// self.ad_proj_trcont.ad_attack_expflame = ad_EXPLODE_PLASMA_BIG;
		QSETF(E(G->self)->ad_proj_trcont, fld::ad_attack_expflame, 474292, G->IID_HORN_OF_CONJURING_);
		// else self.ad_proj_trcont.ad_attack_expflame = ad_EXPLODE_BIG;
	}
	else
	{
		QSETF(E(G->self)->ad_proj_trcont, fld::ad_attack_expflame, 474296, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (ad_proj_sfx == "") self.ad_proj_trcont.noise = ad_SOUND_REXP3;
	}
	if (QCPP_SEQ(ad_proj_sfx, QSTR(53425, "")))
	{
		QSETI(E(G->self)->ad_proj_trcont, fld::noise, 474301, G->ad_SOUND_REXP3);
		// else self.ad_proj_trcont.noise = ad_proj_sfx;
	}
	else
	{
		QSETI(E(G->self)->ad_proj_trcont, fld::noise, 474305, ad_proj_sfx);
		// if (self.ad_proj_trdist <= 0) self.ad_proj_trdist = ad_FLAME_TRDIST;
	}
	if (E(G->self)->ad_proj_trdist <= 0.0f)
	{
		QSETF(G->self, fld::ad_proj_trdist, 474310, G->FL_MONSTER_);
	}
	// if (self.ad_proj_trwobble <= 0) self.ad_proj_trwobble = ad_FLAME_TRWOBBLE;
	if (E(G->self)->ad_proj_trwobble <= 0.0f)
	{
		QSETF(G->self, fld::ad_proj_trwobble, 474315, G->FL_CLIENT_);
	}
	// if (self.ad_proj_trstep <= 0) self.ad_proj_trstep = ad_FLAME_TRSTEP;
	if (E(G->self)->ad_proj_trstep <= 0.0f)
	{
		QSETF(G->self, fld::ad_proj_trstep, 474320, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// if (self.ad_proj_trdmg == 0) self.ad_proj_trdmg = ad_FLAME_TREXPLODE;
	if (E(G->self)->ad_proj_trdmg == 0.0f)
	{
		QSETF(G->self, fld::ad_proj_trdmg, 474325, G->IID_ANTIGRAV_);
	}
	// if (self.ad_proj_trlife <= 0) self.ad_proj_trlife = ad_FLAME_TRLIFE;
	if (E(G->self)->ad_proj_trlife <= 0.0f)
	{
		QSETF(G->self, fld::ad_proj_trlife, 474330, G->FL_CLIENT_);
	}
	// if (self.ad_proj_trspeed > 0.04) self.ad_proj_trcont.speed = self.ad_proj_trspeed;
	if (E(G->self)->ad_proj_trspeed > 0.0399999991f)
	{
		QSETF(E(G->self)->ad_proj_trcont, fld::speed, 474337, E(G->self)->ad_proj_trspeed);
		// else self.ad_proj_trcont.speed = 0.1 - (ad_skill * ad_FLAME_TRSPEED);
	}
	else
	{
		QSETF(E(G->self)->ad_proj_trcont, fld::speed, 474343, 0.100000001f - (G->ad_skill * G->VR_THROWARC_STEP_));
		// if (self.ad_proj_trcont.speed < 0.04) self.ad_proj_trcont.speed = 0.04;
	}
	if (E(E(G->self)->ad_proj_trcont)->speed < 0.0399999991f)
	{
		QSETF(E(G->self)->ad_proj_trcont, fld::speed, 474350, 0.0399999991f);
	}
	// self.ad_proj_trcont.ad_finaldest = '0 0 0';
	QSETV3(E(G->self)->ad_proj_trcont, fld::ad_finaldest, 474353, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_proj_trcont.ad_finaldest_z = self.ad_proj_trstep + 8;
	QSETF(E(G->self)->ad_proj_trcont, fld::ad_finaldest_z, 474358, E(G->self)->ad_proj_trstep + 8.0f);
	// traceline(ad_org, ad_org - self.ad_proj_trcont.ad_finaldest, ad_TRUE, self);
	QBUILTIN(qb::traceline, ad_org, ad_org - E(E(G->self)->ad_proj_trcont)->ad_finaldest, G->TRUE_, G->self);
	// self.ad_proj_trcont.pos1 = trace_endpos;
	QSETV3(E(G->self)->ad_proj_trcont, fld::pos1, 474369, G->trace_endpos);
	// ad_Launch_Flame (self, self.ad_proj_trcont.pos1, '0 0 0', self.ad_proj_trcont.lip, -1, -1, 0);
	qc::ad_Launch_Flame(G->self, E(E(G->self)->ad_proj_trcont)->pos1, glm::vec3(0.0f, 0.0f, 0.0f), E(E(G->self)->ad_proj_trcont)->lip, -1.0f, -1.0f, 0.0f);
	// self.ad_proj_trcont.think = ad_Fire_Trail;
	QSETI(E(G->self)->ad_proj_trcont, fld::think, 474382, G->ad_Fire_Trail);
	// self.ad_proj_trcont.nextthink = time + self.ad_proj_trcont.speed;
	QSETF(E(G->self)->ad_proj_trcont, fld::nextthink, 474388, G->time + E(E(G->self)->ad_proj_trcont)->speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_hazards.qc:599
void ad_Launch_Hazard (glm::vec3 ad_org, glm::vec3 ad_dir, glm::vec3 ad_avel, float ad_proj_type)
{
	QCPP_ENTERF(10229, 3);
	float t0;
	int t1;
	// if ( !(ad_HazardProjectile_CheckLimit(self,1)) ) return;
	t0 = qc::ad_HazardProjectile_CheckLimit(G->self, 1.0f);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.owner = self;
	QSETI(G->ad_newmis, fld::owner, 474399, G->self);
	// ad_newmis.classname = "proj_hazard"; // obj name, not really used anymore
	QSETI(G->ad_newmis, fld::classname, 474401, QSTR(67628, "proj_hazard"));
	// ad_newmis.ad_classtype = ad_proj_type;  // Class type number, quick identity
	QSETF(G->ad_newmis, fld::ad_classtype, 474403, ad_proj_type);
	// ad_newmis.ad_classgroup = ad_CG_PROJHAZARD; // Special Hazard Projectile Type
	QSETF(G->ad_newmis, fld::ad_classgroup, 474405, G->ad_CG_PROJHAZARD);
	// ad_newmis.movetype = ad_MOVETYPE_BOUNCE; // Bounce like a grenade, classic arc
	QSETF(G->ad_newmis, fld::movetype, 474407, G->MOVETYPE_BOUNCE_);
	// ad_newmis.solid = ad_SOLID_BBOX;   // trigger is limited, use bbox until touch
	QSETF(G->ad_newmis, fld::solid, 474409, G->VR_ATT_DAGGER_);
	// ad_newmis.ad_bbmins = '-4 -4 0';    // Save for touch function
	QSETV3(G->ad_newmis, fld::ad_bbmins, 474411, glm::vec3(-4.0f, -4.0f, 0.0f));
	// ad_newmis.ad_bbmaxs = '4 4 0';
	QSETV3(G->ad_newmis, fld::ad_bbmaxs, 474413, glm::vec3(4.0f, 4.0f, 0.0f));
	// ad_newmis.touch = ad_Touch_HazardProjectile;
	QSETI(G->ad_newmis, fld::touch, 474415, G->ad_Touch_HazardProjectile);
	// ad_newmis.ad_attack_finished = time + ad_LIFE_HAZARD + random() + random();
	t0 = G->time + G->AID_LAVA_NAILS_;
	t0 = t0 + qbi::random();
	t0 = t0 + qbi::random();
	QSETF(G->ad_newmis, fld::ad_attack_finished, 474422, t0);
	// ad_newmis.ad_proj_source = self;
	QSETI(G->ad_newmis, fld::ad_proj_source, 474424, G->self);
	// ad_HazardProjectile_AddCounter(ad_newmis);
	qc::ad_HazardProjectile_AddCounter(G->ad_newmis);
	// if (self.flags & ad_FL_MONSTER && self.enemy.flags & ad_FL_MONSTER) {
	t0 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_));
	}
	if (t0 && QF(t1))
	{
		// ad_newmis.ad_infightextra = self.ad_infightextra;
		QSETF(G->ad_newmis, fld::ad_infightextra, 474438, E(G->self)->ad_infightextra);
	}
	// if (ad_proj_type == ad_CT_PROJ_DPRINCE2) {
	if (ad_proj_type == G->ad_CT_PROJ_DPRINCE2)
	{
		// setmodel(ad_newmis, self.ad_attack_proj2);
		QBUILTIN(qb::setmodel, G->ad_newmis, QF(E(G->self)->ad_attack_proj2));
		// ad_newmis.ad_part_qctrail = ad_TRUE;
		QSETF(G->ad_newmis, fld::ad_part_qctrail, 474445, G->TRUE_);
		// ad_newmis.ad_part_trstyle = self.ad_part_trstyle;
		QSETF(G->ad_newmis, fld::ad_part_trstyle, 474448, E(G->self)->ad_part_trstyle);
		// ad_newmis.frame = rint((random() * 9));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
		QSETF(G->ad_newmis, fld::frame, 474453, F(OFS_RETURN));
		// ad_newmis.ad_part_soundmiss = "dknight/dprince_miss.wav";
		QSETI(G->ad_newmis, fld::ad_part_soundmiss, 474455, QSTR(67629, "dknight/dprince_miss.wav"));
		// else if (ad_proj_type == ad_CT_PROJ_SWEEPER2) {
	}
	else if (ad_proj_type == G->ad_CT_PROJ_SWEEPER2)
	{
		// setmodel(ad_newmis, self.ad_attack_proj2);
		QBUILTIN(qb::setmodel, G->ad_newmis, QF(E(G->self)->ad_attack_proj2));
		// ad_newmis.ad_part_qctrail = ad_TRUE;
		QSETF(G->ad_newmis, fld::ad_part_qctrail, 474463, G->TRUE_);
		// ad_newmis.ad_part_trstyle = self.ad_part_trstyle;
		QSETF(G->ad_newmis, fld::ad_part_trstyle, 474466, E(G->self)->ad_part_trstyle);
		// ad_newmis.frame = rint((random() * 9));
		F(OFS_RETURN) = qbi::rint(qbi::random() * 9.0f);
		QSETF(G->ad_newmis, fld::frame, 474471, F(OFS_RETURN));
		// ad_newmis.ad_part_soundmiss = "sweeper/hazard_miss.wav";
		QSETI(G->ad_newmis, fld::ad_part_soundmiss, 474473, QSTR(67630, "sweeper/hazard_miss.wav"));
	}
	// ad_newmis.velocity = ad_dir;
	QSETV3(G->ad_newmis, fld::velocity, 474475, ad_dir);
	// ad_newmis.avelocity = ad_avel;
	QSETV3(G->ad_newmis, fld::avelocity, 474477, ad_avel);
	// ad_newmis.angles = vectoangles(ad_newmis.velocity);
	QBUILTIN(qb::vectoangles, E(G->ad_newmis)->velocity);
	QSETV3(G->ad_newmis, fld::angles, 474481, QV(OFS_RETURN));
	// ad_newmis.oldorigin = ad_newmis.origin = ad_org; // Save starting origin
	QSETV3(G->ad_newmis, fld::origin, 474483, ad_org);
	QSETV3(G->ad_newmis, fld::oldorigin, 474485, ad_org);
	// setorigin (ad_newmis, ad_newmis.origin);  // Move to start point
	QBUILTIN(qb::setorigin, G->ad_newmis, E(G->ad_newmis)->origin);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_newmis.ad_part_soundtouch = ad_GIB_SOUND_ACID;
	QSETI(G->ad_newmis, fld::ad_part_soundtouch, 474494, G->ad_GIB_SOUND_ACID);
	// ad_Default_ParticleTrail(ad_newmis);
	qc::ad_Default_ParticleTrail(G->ad_newmis);
	// ad_newmis.think = ad_Custom_ParticleTrail;
	QSETI(G->ad_newmis, fld::think, 474498, G->ad_Custom_ParticleTrail);
	// ad_newmis.nextthink = time + 0.1;
	QSETF(G->ad_newmis, fld::nextthink, 474501, G->time + 0.100000001f);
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
			QSETF(G->ad_newmis, fld::ad_traileffectnum, 474514, F(OFS_RETURN));
			// ad_newmis.effects = 0;
			QSETF(G->ad_newmis, fld::effects, 474516, 0.0f);
		}
		// ad_newmis.nextthink = time + 0.02;
		QSETF(G->ad_newmis, fld::nextthink, 474519, G->time + 0.0199999996f);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_PreCache_Flame ()
{
	float *const qg = qcvm->globals;
	qc::ad_PreCache_Flame ();
	QCPP_DONEG();
}
void ad_PreCache_BlueFlame ()
{
	float *const qg = qcvm->globals;
	qc::ad_PreCache_BlueFlame ();
	QCPP_DONEG();
}
void ad_HazardProjectile_CheckLimit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_HazardProjectile_CheckLimit (I(OFS_PARM0), F(OFS_PARM1));
}
void ad_HazardProjectile_AddCounter ()
{
	float *const qg = qcvm->globals;
	qc::ad_HazardProjectile_AddCounter (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_HazardProjectile_Finished ()
{
	float *const qg = qcvm->globals;
	qc::ad_HazardProjectile_Finished (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_HazardProjectile_Exit ()
{
	float *const qg = qcvm->globals;
	qc::ad_HazardProjectile_Exit ();
	QCPP_DONEG();
}
void ad_Animate_HazardProjectile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Animate_HazardProjectile ();
	QCPP_DONEG();
}
void ad_Touch_HazardProjectile ()
{
	float *const qg = qcvm->globals;
	qc::ad_Touch_HazardProjectile ();
	QCPP_DONEG();
}
void ad_SpriteCount_Flame ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SpriteCount_Flame (QV(OFS_PARM0));
}
void ad_Launch_Flame ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_Flame (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
	QCPP_DONEG();
}
void ad_Fire_Trail ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_Trail ();
	QCPP_DONEG();
}
void ad_Launch_Trail ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_Trail (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void ad_Launch_Hazard ()
{
	float *const qg = qcvm->globals;
	qc::ad_Launch_Hazard (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
} // namespace qct
