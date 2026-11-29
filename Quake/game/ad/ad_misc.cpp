// ad_misc.cpp -- the game code of QuakeC's ad/ad_misc.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int lefty = 471;
constexpr int skin = 31;
constexpr int nextthink = 46;
constexpr int origin = 10;
constexpr int ad_attack_finished = 3034;
constexpr int oldorigin = 13;
constexpr int noise = 101;
constexpr int dmg = 518;
constexpr int think = 44;
constexpr int spawnflags = 89;
constexpr int ad_estate = 3338;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int ad_th_die = 3029;
constexpr int takedamage = 59;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int health = 48;
constexpr int ad_skin_override = 3246;
constexpr int ad_part_style = 3709;
constexpr int mdl = 496;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int angles_y = 20;
constexpr int origin_z = 12;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_bsporigin = 3191;
constexpr int angles = 19;
constexpr int enemy = 75;
constexpr int touch = 42;
constexpr int flags = 76;
constexpr int avelocity = 22;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int delay = 512;
constexpr int ad_angletarget = 3525;
constexpr int lip = 528;
constexpr int aflag = 517;
constexpr int ad_gibtype = 3819;
constexpr int pos1 = 530;
constexpr int ad_gib1skin = 3786;
constexpr int ad_gib1frame = 3791;
constexpr int ad_gib1sound = 3794;
constexpr int ad_gib2skin = 3787;
constexpr int ad_gib2frame = 3792;
constexpr int ad_gib2sound = 3795;
constexpr int pos1_y = 531;
constexpr int ad_gib3skin = 3788;
constexpr int ad_gib3frame = 3793;
constexpr int ad_gib3sound = 3796;
constexpr int pos1_z = 532;
constexpr int sounds = 100;
constexpr int noise1 = 102;
constexpr int max_health = 79;
constexpr int waitmin = 537;
constexpr int style = 461;
constexpr int count = 527;
constexpr int cnt = 519;
constexpr int ad_gibvel = 3809;
constexpr int target = 90;
constexpr int classname = 28;
constexpr int frame = 30;
constexpr int owner = 95;
constexpr int ad_headmdl = 3242;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
constexpr int ad_wakeup_dist = 3770;
constexpr int height = 536;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int ad_pos3_z = 3077;
constexpr int targetname = 91;
constexpr int ad_movetarget = 3064;
constexpr int dest1 = 505;
constexpr int movedir = 96;
constexpr int ad_dpp_vel = 3717;
constexpr int ad_exactskin = 3383;
constexpr int effects = 32;
constexpr int alpha = 662;
constexpr int ad_part_active = 3711;
constexpr int ad_part_emitter = 3704;
constexpr int gravity = 2784;
constexpr int distance = 539;
constexpr int volume = 540;
constexpr int mangle = 497;
constexpr int punchangle_x = 25;
constexpr int ltime = 7;
constexpr int dest2_x = 508;
constexpr int dest2_y = 509;
constexpr int dest2_z = 510;
constexpr int ad_bubble_count = 3050;
constexpr int ad_color_x = 3662;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_frame_box = 3248;
constexpr int ad_bodyonflr = 3569;
constexpr int deadflag = 61;
constexpr int ad_blockudeath = 3820;
constexpr int ad_gibbed = 3232;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gib4mdl = 3784;
constexpr int ad_gib5mdl = 3785;
constexpr int state = 529;
constexpr int t_width = 501;
constexpr int t_length = 500;
constexpr int ad_estate_reset = 3344;
constexpr int ad_gibhealth = 3231;
constexpr int ad_pain_finished = 3035;
constexpr int ad_th_pain = 3028;
constexpr int view_ofs = 62;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_nomonstercount = 3531;
constexpr int ad_gib_ofs = 3778;
} // namespace fld
namespace qb
{
constexpr int particle = 42;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
constexpr int droptofloor = 30;
constexpr int pointcontents = 36;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int vectoangles = 44;
constexpr int find = 17;
constexpr int traceline = 15;
constexpr int makevectors = 2;
constexpr int findradius = 20;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_misc.qc:75
void ad_misc_ebox_0 ()
{
	QCPP_ENTERF(11122, 4);
	float t0;
	// void() ad_misc_ebox_0 = [0, ad_misc_ebox_0] {
	QCPP_STATE(0.0f, G->ad_misc_ebox_0);
	// if (self.ad_attack_finished < time) {
	if (E(G->self)->ad_attack_finished < G->time)
	{
		// self.lefty = 1 - self.lefty;
		QSETF(G->self, fld::lefty, 525513, 1.0f - E(G->self)->lefty);
		// self.skin = self.lefty + (self.ad_skin_override * 2);
		t0 = E(G->self)->lefty + (E(G->self)->ad_skin_override * 2.0f);
		QSETF(G->self, fld::skin, 525519, t0);
		// self.nextthink = time + ad_MODEL_ANIM_SPEED;
		QSETF(G->self, fld::nextthink, 525522, G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:85
void ad_misc_explod_delay ()
{
	QCPP_ENTERF(11123, 6);
	float t0;
	// ad_T_RadiusDamage (self, self, self.dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->dmg, G->world, G->FL_CLIENT_);
	// ad_particle_explode(self.origin, 50+random()*50, 1, self.ad_part_style, ad_PARTICLE_BURST_UPWARD);
	t0 = qbi::random() * 50.0f;
	qc::ad_particle_explode(E(G->self)->origin, 50.0f + t0, 1.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// sound (self, ad_CHAN_WEAPON, self.noise, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// particle (self.origin, '0 0 0', 0, 255);
	QBUILTIN(qb::particle, E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, 255.0f);
	// if (self.target != "") ad_trigger_strs(self.target, other);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->other);
	}
	// self.origin = self.origin + '0 0 32';
	QSETV3(G->self, fld::origin, 525559, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f));
	// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.origin, ad_SOUND_REXP3);
	qc::ad_SpawnExplosion(G->TRUE_, E(G->self)->origin, G->ad_SOUND_REXP3);
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:109
void ad_misc_explod_fire ()
{
	QCPP_ENTERF(11124, 3);
	float t0;
	int ad_ent_explode;
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 525573, G->time + G->ad_LARGE_TIMER);
	// if (self.ad_bsporigin) self.oldorigin = ad_bmodel_origin(self);
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 525580, QV(OFS_RETURN));
		// else self.oldorigin = self.origin;
	}
	else
	{
		QSETV3(G->self, fld::oldorigin, 525584, E(G->self)->origin);
		// self.ad_estate_off();
	}
	QCALLD(E(G->self)->ad_estate_off);
	// ad_ent_explode = spawn();
	ad_ent_explode = QBUILTINI(qb::spawn);
	// setorigin(ad_ent_explode, self.oldorigin);
	QBUILTIN(qb::setorigin, ad_ent_explode, E(G->self)->oldorigin);
	// ad_ent_explode.noise = self.noise;
	QSETI(ad_ent_explode, fld::noise, 525594, E(G->self)->noise);
	// ad_ent_explode.dmg = self.dmg;
	QSETF(ad_ent_explode, fld::dmg, 525597, E(G->self)->dmg);
	// ad_ent_explode.think = ad_misc_explod_delay;
	QSETI(ad_ent_explode, fld::think, 525599, G->ad_misc_explod_delay);
	// ad_ent_explode.nextthink = 0.01 + random()*0.1;
	t0 = qbi::random() * 0.100000001f;
	QSETF(ad_ent_explode, fld::nextthink, 525604, 0.00999999978f + t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:136
void ad_misc_explobox_use ()
{
	QCPP_ENTERF(11125, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 525613, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_misc_explod_fire();
	qc::ad_misc_explod_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:148
void ad_misc_explobox_on ()
{
	QCPP_ENTERF(11126, 3);
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 525628, G->TRUE_);
	// if (self.ad_bsporigin) {
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		// self.solid = ad_SOLID_BSP;
		QSETF(G->self, fld::solid, 525633, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 525635, G->AID_PLASMA_);
		// else {
		// self.solid = ad_SOLID_BBOX;
	}
	else
	{
		QSETF(G->self, fld::solid, 525638, G->VR_ATT_DAGGER_);
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 525640, 0.0f);
		// setmodel (self, self.mdl);
	}
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.skin = self.ad_skin_override*2;
	QSETF(G->self, fld::skin, 525647, E(G->self)->ad_skin_override * 2.0f);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.ad_th_die = ad_misc_explod_fire;
	QSETI(G->self, fld::ad_th_die, 525653, G->ad_misc_explod_fire);
	// self.takedamage = ad_DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 525655, G->VR_ATT_DAGGER_);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 525658, G->time + 0.100000001f);
	// self.think = ad_misc_ebox_0;
	QSETI(G->self, fld::think, 525660, G->ad_misc_ebox_0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:176
void ad_misc_explobox_off ()
{
	QCPP_ENTERF(11127, 15);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 525663, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 525665, 0.0f);
	// self.modelindex = 0;   // Make sure no model
	QSETF(G->self, fld::modelindex, 525667, 0.0f);
	// self.model = "";    // hide model
	QSETI(G->self, fld::model, 525669, QSTR(53418, ""));
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 525671, 0.0f);
	// self.ad_th_die = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_die, 525673, G->ad_SUB_Null);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 525675, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:188
void ad_misc_explobox_setup ()
{
	QCPP_ENTERF(11128, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.noise == "") self.noise = ad_SOUND_REXP3;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53418, "")))
	{
		QSETI(G->self, fld::noise, 525681, G->ad_SOUND_REXP3);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_EXPLO_BOX;
	QSETF(G->self, fld::ad_classtype, 525685, G->ad_CT_EXPLO_BOX);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 525687, G->ad_CT_PARTICLEEMIT);
	// if (self.health < 1) self.health = 15;  // ID def = 20
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 525692, 15.0f);
	}
	// if (!self.dmg) self.dmg = 160;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 525696, 160.0f);
	}
	// if (self.ad_skin_override < 1 || self.ad_skin_override > ad_MISC_EXPLBOX_MAX)
	t0 = QI(E(G->self)->ad_skin_override < 1.0f);
	if (!t0)
	{
		t1 = E(G->self)->ad_skin_override > G->AID_LAVA_NAILS_;
	}
	if (QF(t0) || t1)
	{
		// self.ad_skin_override = 0;
		QSETF(G->self, fld::ad_skin_override, 525705, 0.0f);
	}
	// if (self.ad_skin_override == 2) self.ad_part_style = ad_PARTICLE_BURST_BLUE;
	if (E(G->self)->ad_skin_override == 2.0f)
	{
		QSETF(G->self, fld::ad_part_style, 525710, G->FL_CLIENT_);
		// else if (self.ad_skin_override == 3) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
	}
	else if (E(G->self)->ad_skin_override == 3.0f)
	{
		QSETF(G->self, fld::ad_part_style, 525716, G->VR_ATT_DAGGER_);
		// else self.ad_part_style = ad_PARTICLE_BURST_WHITE;
	}
	else
	{
		QSETF(G->self, fld::ad_part_style, 525719, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (self.ad_bsporigin) {
	}
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		// self.mdl = self.model;  // Save model for later
		QSETI(G->self, fld::mdl, 525725, E(G->self)->model);
		// setmodel (self, self.mdl); // set size and link into world
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// self.ad_bbmins = self.mins; // Save bmodel bounds for later
		QSETV3(G->self, fld::ad_bbmins, 525731, E(G->self)->mins);
		// self.ad_bbmaxs = self.maxs;
		QSETV3(G->self, fld::ad_bbmaxs, 525734, E(G->self)->maxs);
		// else {
		// if (!ad_query_configflag(ad_SVR_ITEMOFFSET)) {
	}
	else
	{
		t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_));
		if (!t0)
		{
			// self.oldorigin = self.origin + '16 16 0';
			QSETV3(G->self, fld::oldorigin, 525743, E(G->self)->origin + glm::vec3(16.0f, 16.0f, 0.0f));
			// setorigin(self, self.oldorigin);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
		}
		// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
		if (E(G->self)->angles.y <= 0.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
			QSETF(G->self, fld::angles_y, 525754, F(OFS_RETURN));
		}
		// if( !(self.spawnflags & ad_ITEM_FLOATING) ) {
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_)))
		{
			// setmodel (self, self.mdl);
			QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
			// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
			QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
			// self.solid = ad_SOLID_BBOX;
			QSETF(G->self, fld::solid, 525766, G->VR_ATT_DAGGER_);
			// self.movetype = ad_MOVETYPE_TOSS;
			QSETF(G->self, fld::movetype, 525768, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// self.origin_z = self.origin_z + 6;
			QSETF(G->self, fld::origin_z, 525772, E(G->self)->origin.z + 6.0f);
			// droptofloor();
			QBUILTIN(qb::droptofloor);
			// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
			QBUILTIN(qb::pointcontents, E(G->self)->origin);
			if (F(OFS_RETURN) == G->CONTENT_SOLID_)
			{
				// dprint ("\n\b[ExplBox]\b "); dprint (self.classname);
				QBUILTIN(qb::dprint, QSTR(68422, "\n......... "));
				QBUILTIN(qb::dprint, QF(E(G->self)->classname));
				// dprint (" stuck at ("); dprint (vtos(self.origin)); dprint (")\n");
				QBUILTIN(qb::dprint, QSTR(68090, " stuck at ("));
				QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
				QBUILTIN(qb::dprint, QSTR(62824, ")\n"));
				// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
				qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
				// remove(self);
				QBUILTIN(qb::remove, G->self);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 525800, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_explobox_on;
	QSETI(G->self, fld::ad_estate_on, 525802, G->ad_misc_explobox_on);
	// self.ad_estate_off = ad_misc_explobox_off;
	QSETI(G->self, fld::ad_estate_off, 525804, G->ad_misc_explobox_off);
	// self.ad_estate_use = ad_misc_explobox_use;
	QSETI(G->self, fld::ad_estate_use, 525806, G->ad_misc_explobox_use);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:256
void ad_misc_explobox ()
{
	QCPP_ENTERF(11129, 4);
	// self.mdl = "progs/explode_box1.mdl"; // maps/b_explob.bsp
	QSETI(G->self, fld::mdl, 525818, QSTR(68423, "progs/explode_box1.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_bbmins = '-16 -16 0';
	QSETV3(G->self, fld::ad_bbmins, 525822, glm::vec3(-16.0f, -16.0f, 0.0f));
	// self.ad_bbmaxs = '16 16 64';
	QSETV3(G->self, fld::ad_bbmaxs, 525824, glm::vec3(16.0f, 16.0f, 64.0f));
	// ad_misc_explobox_setup();
	qc::ad_misc_explobox_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:265
void ad_misc_explobox2 ()
{
	QCPP_ENTERF(11130, 4);
	// self.mdl = "progs/explode_box2.mdl"; // maps/b_explob2.bsp
	QSETI(G->self, fld::mdl, 525828, QSTR(68424, "progs/explode_box2.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_bbmins = '-16 -16 0';
	QSETV3(G->self, fld::ad_bbmins, 525832, glm::vec3(-16.0f, -16.0f, 0.0f));
	// self.ad_bbmaxs = '16 16 32';
	QSETV3(G->self, fld::ad_bbmaxs, 525834, glm::vec3(16.0f, 16.0f, 32.0f));
	// ad_misc_explobox_setup();
	qc::ad_misc_explobox_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:275
void ad_func_explobox ()
{
	QCPP_ENTERF(11131, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = self.model;    // Brushwork version
	QSETI(G->self, fld::mdl, 525843, E(G->self)->model);
	// self.ad_bsporigin = ad_TRUE;    // bmodel object
	QSETF(G->self, fld::ad_bsporigin, 525845, G->TRUE_);
	// self.angles = '0 0 0';    // Make sure no angle twist
	QSETV3(G->self, fld::angles, 525847, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_skin_override = 0;    // Only bsp skins
	QSETF(G->self, fld::ad_skin_override, 525849, 0.0f);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_FLOATING);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 525855, t0);
	// ad_misc_explobox_setup();
	qc::ad_misc_explobox_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:291
void ad_barrel_explode ()
{
	QCPP_ENTERF(11132, 1);
	int t0, t1;
	// self.enemy = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::enemy, 525860, I(OFS_RETURN));
	// setorigin(self.enemy, self.origin+'0 0 32');
	QBUILTIN(qb::setorigin, QF(E(G->self)->enemy), E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f));
	// self.enemy.noise = ad_SOUND_REXP3;
	QSETI(E(G->self)->enemy, fld::noise, 525868, G->ad_SOUND_REXP3);
	// self.enemy.dmg = 160;
	QSETF(E(G->self)->enemy, fld::dmg, 525871, 160.0f);
	// self.enemy.think = ad_misc_explod_delay;
	QSETI(E(G->self)->enemy, fld::think, 525874, G->ad_misc_explod_delay);
	// self.enemy.nextthink = 0.01 + random()*0.1;
	t0 = E(G->self)->enemy;
	t1 = QI(qbi::random() * 0.100000001f);
	QSETF(t0, fld::nextthink, 525880, 0.00999999978f + QF(t1));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:319
void ad_misc_lavaball_reset ()
{
	QCPP_ENTERF(11133, 16);
	int t0;
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 525883, G->ad_SUB_Null);
	// self.flags = 0;
	QSETF(G->self, fld::flags, 525885, 0.0f);
	// self.modelindex = 0;   // Make sure no model
	QSETF(G->self, fld::modelindex, 525887, 0.0f);
	// self.model = "";    // Hide model
	QSETI(G->self, fld::model, 525889, QSTR(53418, ""));
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 525891, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 525893, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 525899, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 525901, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = time + self.delay + (random() * self.wait);
	t0 = QI(G->time + E(G->self)->delay);
	F(OFS_RETURN) = qbi::random();
	t0 = QI(QF(t0) + (F(OFS_RETURN) * E(G->self)->wait));
	QSETF(G->self, fld::nextthink, 525909, QF(t0));
	// self.think = ad_misc_lavaball_fly;
	QSETI(G->self, fld::think, 525911, G->ad_misc_lavaball_fly);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:334
void ad_misc_lavaball_touch ()
{
	QCPP_ENTERF(11134, 5);
	float t1;
	int t0;
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 525914, G->ad_SUB_Null);
	// if (other.takedamage) {
	if (E(G->other)->takedamage != 0.0f)
	{
		// if (other.flags & ad_FL_CLIENT && other.ad_moditems & ad_IT_ARTLAVASHIELD)
		t0 = QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_));
		t1 = QF(t0) != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(G->other)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		}
		if (QF(t0) && t1)
		{
			// sound (other, ad_CHAN_ITEM, ad_SOUND_ARTLSHIELD3, 0.5, ad_ATTN_NORM);
			qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTLSHIELD3, 0.5f, G->TRUE_);
			// else ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
		}
		else
		{
			qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
			// ad_misc_lavaball_reset();
		}
	}
	qc::ad_misc_lavaball_reset();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:349
void ad_misc_lavaball_fly ()
{
	QCPP_ENTERF(11135, 4);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setorigin (self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	// self.flags = 0;
	QSETF(G->self, fld::flags, 525953, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 525955, G->TRUE_);
	// self.movetype = ad_MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 525957, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53418, "")))
	{
		// self.velocity_x = (random() * 100) - 50;
		t0 = qbi::random() * 100.0f;
		QSETF(G->self, fld::velocity, 525969, t0 - 50.0f);
		// self.velocity_y = (random() * 100) - 50;
		t0 = qbi::random() * 100.0f;
		QSETF(G->self, fld::velocity_y, 525974, t0 - 50.0f);
		// self.velocity_z = self.speed + (random() * 200);
		t0 = E(G->self)->speed;
		t1 = QI(qbi::random() * 200.0f);
		t0 = t0 + QF(t1);
		QSETF(G->self, fld::velocity_z, 525980, t0);
		// else {
		// ad_TargetMovedir(self, ad_FALSE);
	}
	else
	{
		qc::ad_TargetMovedir(G->self, G->cVR_OffHand);
		// self.velocity = self.movedir * (self.speed + (random() * 200));
		v0 = E(G->self)->movedir;
		t0 = E(G->self)->speed;
		t1 = QI(qbi::random() * 200.0f);
		v0 = v0 * (t0 + QF(t1));
		QSETV3(G->self, fld::velocity, 525992, v0);
		// self.velocity = self.velocity + (v_right * ((random() * 100) - 50));
		v0 = E(G->self)->velocity;
		t0 = qbi::random() * 100.0f;
		v0 = v0 + (G->v_right * (t0 - 50.0f));
		QSETV3(G->self, fld::velocity, 526000, v0);
		// self.nextthink = time + self.wait; // Random time start
	}
	QSETF(G->self, fld::nextthink, 526004, G->time + E(G->self)->wait);
	// self.think = ad_misc_lavaball_reset;
	QSETI(G->self, fld::think, 526006, G->ad_misc_lavaball_reset);
	// self.touch = ad_misc_lavaball_touch;
	QSETI(G->self, fld::touch, 526008, G->ad_misc_lavaball_touch);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:383
void ad_misc_lavaball_on ()
{
	QCPP_ENTERF(11136, 5);
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 526011, G->TRUE_);
	// self.nextthink = time + self.delay + (random() * self.wait);
	t0 = QI(G->time + E(G->self)->delay);
	F(OFS_RETURN) = qbi::random();
	t0 = QI(QF(t0) + (F(OFS_RETURN) * E(G->self)->wait));
	QSETF(G->self, fld::nextthink, 526019, QF(t0));
	// self.think = ad_misc_lavaball_fly;
	QSETI(G->self, fld::think, 526021, G->ad_misc_lavaball_fly);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:391
void ad_misc_fireball ()
{
	QCPP_ENTERF(11137, 4);
	// if (self.spawnflags & ad_MISC_FBALLSLIME) self.mdl = ad_MODEL_PROJ_SLIME;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETI(G->self, fld::mdl, 526028, G->ad_MODEL_PROJ_SLIME);
		// else self.mdl = ad_MODEL_PROJ_LAVA;
	}
	else
	{
		QSETI(G->self, fld::mdl, 526031, G->ad_MODEL_PROJ_LAVA);
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_FIREBALL;
	QSETF(G->self, fld::ad_classtype, 526035, G->ad_CT_FIREBALL);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 526037, G->ad_CT_PARTICLEEMIT);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 526040, E(G->self)->origin);
	// if (self.speed <= 0) self.speed = 1000;
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 526045, 1000.0f);
	}
	// if (self.dmg <= 0) self.dmg = 20;
	if (E(G->self)->dmg <= 0.0f)
	{
		QSETF(G->self, fld::dmg, 526050, 20.0f);
	}
	// if (self.wait <= 0) self.wait = 5;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 526055, 5.0f);
	}
	// if (self.delay <= 0) self.delay = 3;
	if (E(G->self)->delay <= 0.0f)
	{
		QSETF(G->self, fld::delay, 526060, 3.0f);
	}
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53418, "")))
	{
		// if (self.angles_y == 0) self.angles = '0 -1 0';
		if (E(G->self)->angles.y == 0.0f)
		{
			QSETV3(G->self, fld::angles, 526068, glm::vec3(0.0f, -1.0f, 0.0f));
		}
		// ad_SetMovedir();
		qc::ad_SetMovedir();
		// else self.ad_angletarget = self.target;
	}
	else
	{
		QSETI(G->self, fld::ad_angletarget, 526073, E(G->self)->target);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 526078, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_lavaball_on;
	QSETI(G->self, fld::ad_estate_on, 526080, G->ad_misc_lavaball_on);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:471
void ad_misc_gibfountain_fly ()
{
	QCPP_ENTERF(11138, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.lefty = rint(self.count + random()*self.cnt);
	t0 = E(G->self)->count;
	F(OFS_RETURN) = qbi::random();
	t1 = F(OFS_RETURN) * E(G->self)->cnt;
	F(OFS_RETURN) = qbi::rint(t0 + t1);
	QSETF(G->self, fld::lefty, 526101, F(OFS_RETURN));
	// while (self.lefty > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->lefty > 0.0f)) break;
		// if (self.pos1_z) {
		if (E(G->self)->pos1.z != 0.0f)
		{
			// self.lip = random();
			F(OFS_RETURN) = qbi::random();
			QSETF(G->self, fld::lip, 526110, F(OFS_RETURN));
			// if (self.lip < 0.3) self.aflag = 13;
			if (E(G->self)->lip < 0.300000012f)
			{
				QSETF(G->self, fld::aflag, 526115, 13.0f);
				// else if (self.lip < 0.6) self.aflag = 12;
			}
			else if (E(G->self)->lip < 0.600000024f)
			{
				QSETF(G->self, fld::aflag, 526121, 12.0f);
				// else self.aflag = 11;
			}
			else
			{
				QSETF(G->self, fld::aflag, 526124, 11.0f);
				// else if (self.pos1_y) {
			}
		}
		else if (E(G->self)->pos1.y != 0.0f)
		{
			// if (random() < 0.5) self.aflag = 12;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETF(G->self, fld::aflag, 526133, 12.0f);
				// else self.aflag = 11;
			}
			else
			{
				QSETF(G->self, fld::aflag, 526136, 11.0f);
				// else if (self.pos1_x) self.aflag = 11;
			}
		}
		else if (E(G->self)->pos1.x != 0.0f)
		{
			QSETF(G->self, fld::aflag, 526142, 11.0f);
			// else {
			// if (self.style == 0) self.aflag = rint(1 + random()*4);
		}
		else if (E(G->self)->style == 0.0f)
		{
			t0 = qbi::random() * 4.0f;
			F(OFS_RETURN) = qbi::rint(1.0f + t0);
			QSETF(G->self, fld::aflag, 526152, F(OFS_RETURN));
			// else self.aflag = self.style;
		}
		else
		{
			QSETF(G->self, fld::aflag, 526156, E(G->self)->style);
			// ad_ThrowGib(self.aflag, 1);
		}
		qc::ad_ThrowGib(E(G->self)->aflag, 1.0f);
		// self.lefty = self.lefty -1;
		t1 = QF(QCPP_ADDRESS(G->self, fld::lefty, 526163));
		QCPP_STOREP(QI(t1), QI(E(G->self)->lefty + -1.0f));
	}
	// }
	// if (self.noise1 != "" && random() < 0.5)
	t0 = QCPP_SNE(E(G->self)->noise1, QSTR(53418, ""));
	if (QI(t0))
	{
		t1 = qbi::random() < 0.5f;
	}
	if (t0 && t1)
	{
		// sound (self, ad_CHAN_VOICE, self.noise1, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// self.nextthink = time + self.delay + (random() * self.wait);
	}
	t0 = G->time + E(G->self)->delay;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 526192, t0);
	// self.think = ad_misc_gibfountain_fly;
	QSETI(G->self, fld::think, 526194, G->ad_misc_gibfountain_fly);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:509
void ad_misc_gibfountain_on ()
{
	QCPP_ENTERF(11139, 11);
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 526197, G->TRUE_);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	QSETF(G->self, fld::spawnflags, 526203, QF(t0));
	// if (self.lip) {
	if (E(G->self)->lip != 0.0f)
	{
		// self.lip = ad_FALSE; // Once only
		QSETF(G->self, fld::lip, 526208, 0.0f);
		// if (self.target != "") ad_TargetMovedir(self, ad_FALSE);
		if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
		{
			qc::ad_TargetMovedir(G->self, G->cVR_OffHand);
		}
		// ad_spawn_arrow(self.origin, vectoangles(self.movedir), 0);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		qc::ad_spawn_arrow(E(G->self)->origin, QV(OFS_RETURN), 0.0f);
	}
	// ad_misc_gibfountain_fly();
	qc::ad_misc_gibfountain_fly();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:526
void ad_misc_gibfountain ()
{
	QCPP_ENTERF(11140, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_gibtype == ad_GIBTYPE_STONE) {
	if (E(G->self)->ad_gibtype == G->TRUE_)
	{
		// if (!ad_gibstone) ad_precache_stonegibs(); }
		if (!QI(G->ad_gibstone))
		{
			qc::ad_precache_stonegibs();
		}
		// else if (self.ad_gibtype == ad_GIBTYPE_POISON) {
	}
	else if (E(G->self)->ad_gibtype == G->MOVETYPE_BOUNCE_)
	{
		// if (!ad_gibpoison) ad_precache_poisongibs(); }
		if (!QI(G->ad_gibpoison))
		{
			qc::ad_precache_poisongibs();
		}
		// else self.ad_gibtype = ad_GIBTYPE_BLOOD; // Default=Blood
	}
	else
	{
		QSETF(G->self, fld::ad_gibtype, 526236, 0.0f);
		// self.pos1 = '0 0 0'; // Reset
	}
	QSETV3(G->self, fld::pos1, 526238, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.ad_gib1mdl != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_gib1mdl, QSTR(53418, ""))))
	{
		// precache_model(self.ad_gib1mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
		// if (self.ad_gib1skin < 1) self.ad_gib1skin = 0;
		if (E(G->self)->ad_gib1skin < 1.0f)
		{
			QSETF(G->self, fld::ad_gib1skin, 526248, 0.0f);
		}
		// if (self.ad_gib1frame < 1) self.ad_gib1frame = 0;
		if (E(G->self)->ad_gib1frame < 1.0f)
		{
			QSETF(G->self, fld::ad_gib1frame, 526253, 0.0f);
		}
		// if (!(ad_check_gibsound(self.ad_gib1sound))) self.ad_gib1sound = 0;
		t0 = qc::ad_check_gibsound(E(G->self)->ad_gib1sound);
		if (!QI(t0))
		{
			QSETF(G->self, fld::ad_gib1sound, 526259, 0.0f);
		}
		// self.pos1_x = ad_TRUE;
		QSETF(G->self, fld::pos1, 526261, G->TRUE_);
		// if (self.ad_gib2mdl != "") {
		if (QI(QCPP_SNE(E(G->self)->ad_gib2mdl, QSTR(53418, ""))))
		{
			// precache_model(self.ad_gib2mdl);
			QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
			// if (self.ad_gib2skin < 1) self.ad_gib2skin = 0;
			if (E(G->self)->ad_gib2skin < 1.0f)
			{
				QSETF(G->self, fld::ad_gib2skin, 526271, 0.0f);
			}
			// if (self.ad_gib2frame < 1) self.ad_gib2frame = 0;
			if (E(G->self)->ad_gib2frame < 1.0f)
			{
				QSETF(G->self, fld::ad_gib2frame, 526276, 0.0f);
			}
			// if (!(ad_check_gibsound(self.ad_gib2sound))) self.ad_gib2sound = 0;
			t0 = qc::ad_check_gibsound(E(G->self)->ad_gib2sound);
			if (!QI(t0))
			{
				QSETF(G->self, fld::ad_gib2sound, 526282, 0.0f);
			}
			// self.pos1_y = ad_TRUE;
			QSETF(G->self, fld::pos1_y, 526284, G->TRUE_);
			// if (self.ad_gib3mdl != "") {
			if (QI(QCPP_SNE(E(G->self)->ad_gib3mdl, QSTR(53418, ""))))
			{
				// precache_model(self.ad_gib3mdl);
				QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
				// if (self.ad_gib3skin < 1) self.ad_gib3skin = 0;
				if (E(G->self)->ad_gib3skin < 1.0f)
				{
					QSETF(G->self, fld::ad_gib3skin, 526294, 0.0f);
				}
				// if (self.ad_gib3frame < 1) self.ad_gib3frame = 0;
				if (E(G->self)->ad_gib3frame < 1.0f)
				{
					QSETF(G->self, fld::ad_gib3frame, 526299, 0.0f);
				}
				// if (!(ad_check_gibsound(self.ad_gib3sound))) self.ad_gib3sound = 0;
				t0 = qc::ad_check_gibsound(E(G->self)->ad_gib3sound);
				if (!QI(t0))
				{
					QSETF(G->self, fld::ad_gib3sound, 526305, 0.0f);
				}
				// self.pos1_z = ad_TRUE;
				QSETF(G->self, fld::pos1_z, 526307, G->TRUE_);
			}
			// if (self.sounds < 1) self.sounds = 1;
		}
	}
	if (E(G->self)->sounds < 1.0f)
	{
		QSETF(G->self, fld::sounds, 526312, 1.0f);
	}
	// if (self.sounds == 1) {
	if (E(G->self)->sounds == 1.0f)
	{
		// self.noise = "misc/gibf_fire1.wav";
		QSETI(G->self, fld::noise, 526317, QSTR(68425, "misc/gibf_fire1.wav"));
		// self.noise1 = "misc/gibf_fire2.wav";
		QSETI(G->self, fld::noise1, 526319, QSTR(68426, "misc/gibf_fire2.wav"));
		// else if (self.sounds == 4) {
	}
	else if (E(G->self)->sounds == 4.0f)
	{
		// self.noise = "misc/null.wav";
		QSETI(G->self, fld::noise, 526325, QSTR(54319, "misc/null.wav"));
		// self.noise1 = "misc/null.wav";
		QSETI(G->self, fld::noise1, 526327, QSTR(54319, "misc/null.wav"));
	}
	// if (self.noise != "") precache_sound (self.noise);
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// if (self.noise1 != "") precache_sound (self.noise1);
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	}
	// if (self.ad_gib1soundx != "") precache_sound (self.ad_gib1soundx);
	if (QI(QCPP_SNE(E(G->self)->ad_gib1soundx, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_gib1soundx));
	}
	// if (self.ad_gib2soundx != "") precache_sound (self.ad_gib2soundx);
	if (QI(QCPP_SNE(E(G->self)->ad_gib2soundx, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_gib2soundx));
	}
	// if (self.ad_gib3soundx != "") precache_sound (self.ad_gib3soundx);
	if (QI(QCPP_SNE(E(G->self)->ad_gib3soundx, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_gib3soundx));
	}
	// self.ad_classtype = ad_CT_MISCGIBF;
	QSETF(G->self, fld::ad_classtype, 526354, G->ad_CT_MISCGIBF);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 526356, G->ad_CT_PARTICLEEMIT);
	// self.max_health = ad_MON_GIBTARGET;
	QSETF(G->self, fld::max_health, 526358, G->CONTENT_LAVA_);
	// if (self.wait <= 0) self.wait = 5;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 526363, 5.0f);
	}
	// if (self.delay <= 0) self.delay = 3;
	if (E(G->self)->delay <= 0.0f)
	{
		QSETF(G->self, fld::delay, 526368, 3.0f);
	}
	// if (self.waitmin <= 0) self.waitmin = 0.5;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 526373, 0.5f);
	}
	// if (self.style < 1 || self.style > 9) self.style = 0;
	if (E(G->self)->style < 1.0f || E(G->self)->style > 9.0f)
	{
		QSETF(G->self, fld::style, 526382, 0.0f);
	}
	// if (self.count < 1) self.count = 1;
	if (E(G->self)->count < 1.0f)
	{
		QSETF(G->self, fld::count, 526387, 1.0f);
	}
	// if (self.cnt < 1) self.cnt = 0;
	if (E(G->self)->cnt < 1.0f)
	{
		QSETF(G->self, fld::cnt, 526392, 0.0f);
	}
	// if (self.speed <= 0) self.speed = 600;
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 526397, 600.0f);
	}
	// if (ad_CheckZeroVector(self.ad_gibvel)) self.ad_gibvel = '200 100 0';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_gibvel) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_gibvel, 526403, glm::vec3(200.0f, 100.0f, 0.0f));
	}
	// if (ad_CheckZeroVector(self.angles)) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->angles) != 0.0f;
	if (QI(t0))
	{
		// self.angles = '0 -1 0';
		QSETV3(G->self, fld::angles, 526409, glm::vec3(0.0f, -1.0f, 0.0f));
		// if (self.target == "") self.target = self.ad_angletarget;
		if (QCPP_SEQ(E(G->self)->target, QSTR(53418, "")))
		{
			QSETI(G->self, fld::target, 526415, E(G->self)->ad_angletarget);
			// else self.ad_angletarget = self.target;
		}
		else
		{
			QSETI(G->self, fld::ad_angletarget, 526419, E(G->self)->target);
			// ad_SetMovedir();
		}
	}
	qc::ad_SetMovedir();
	// self.lefty = self.lip = ad_TRUE;
	QSETF(G->self, fld::lip, 526422, G->TRUE_);
	QSETF(G->self, fld::lefty, 526424, G->TRUE_);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 526429, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_gibfountain_on;
	QSETI(G->self, fld::ad_estate_on, 526431, G->ad_misc_gibfountain_on);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.waitmin + (self.waitmin * random());
	t0 = G->time + E(G->self)->waitmin;
	t1 = E(G->self)->waitmin;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 526445, t0);
	// self.think = self.ad_estate_on;
	QSETI(G->self, fld::think, 526448, E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:646
void ad_misc_bubble_remove ()
{
	QCPP_ENTERF(11141, 4);
	// if (other.ad_classtype == self.ad_classtype) return;
	if (E(G->other)->ad_classtype == E(G->self)->ad_classtype)
	{
		QCPP_LEAVE(); return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:653
void ad_misc_bubble_split ()
{
	QCPP_ENTERF(11142, 1);
	int ad_bubble;
	// ad_bubble = spawn();
	ad_bubble = QBUILTINI(qb::spawn);
	// ad_bubble.classname = self.classname;
	QSETI(ad_bubble, fld::classname, 526462, E(G->self)->classname);
	// ad_bubble.ad_classtype = ad_CT_BUBBLE;
	QSETF(ad_bubble, fld::ad_classtype, 526464, G->ad_CT_BUBBLE);
	// ad_bubble.ad_classgroup = ad_CG_TEMPENT;
	QSETF(ad_bubble, fld::ad_classgroup, 526466, G->ad_CG_TEMPENT);
	// setmodel (ad_bubble, self.mdl);
	QBUILTIN(qb::setmodel, ad_bubble, QF(E(G->self)->mdl));
	// setorigin (ad_bubble, self.origin);
	QBUILTIN(qb::setorigin, ad_bubble, E(G->self)->origin);
	// ad_bubble.movetype = ad_MOVETYPE_NOCLIP;
	QSETF(ad_bubble, fld::movetype, 526474, G->FL_CLIENT_);
	// ad_bubble.solid = ad_SOLID_NOT;
	QSETF(ad_bubble, fld::solid, 526476, 0.0f);
	// ad_bubble.velocity = self.velocity;
	QSETV3(ad_bubble, fld::velocity, 526479, E(G->self)->velocity);
	// ad_bubble.nextthink = time + 0.5;
	QSETF(ad_bubble, fld::nextthink, 526482, G->time + 0.5f);
	// ad_bubble.think = ad_misc_bubble_bob;
	QSETI(ad_bubble, fld::think, 526484, G->ad_misc_bubble_bob);
	// ad_bubble.touch = ad_misc_bubble_remove;
	QSETI(ad_bubble, fld::touch, 526486, G->ad_misc_bubble_remove);
	// ad_bubble.frame = 1;
	QSETF(ad_bubble, fld::frame, 526488, 1.0f);
	// ad_bubble.cnt = 10;
	QSETF(ad_bubble, fld::cnt, 526490, 10.0f);
	// setsize (ad_bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, ad_bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.frame = 1;  // Smaller bubble
	QSETF(G->self, fld::frame, 526496, 1.0f);
	// self.cnt = 10;
	QSETF(G->self, fld::cnt, 526498, 10.0f);
	// if (self.waterlevel != 3) remove (self);
	if (E(G->self)->waterlevel != 3.0f)
	{
		QBUILTIN(qb::remove, G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:680
void ad_misc_bubble_bob ()
{
	QCPP_ENTERF(11143, 7);
	float ad_rnd1, ad_rnd2, ad_rnd3, t0;
	int t1;
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 526508, E(G->self)->cnt + 1.0f);
	// if (self.cnt == 4) ad_misc_bubble_split();
	if (E(G->self)->cnt == 4.0f)
	{
		qc::ad_misc_bubble_split();
	}
	// if (self.cnt == 20) { remove(self); return; }
	if (E(G->self)->cnt == 20.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// ad_rnd1 = self.velocity_x + (-10 + (random() * 20));
	t0 = E(G->self)->velocity.x;
	t1 = QI(qbi::random() * 20.0f);
	ad_rnd1 = t0 + (-10.0f + QF(t1));
	// ad_rnd2 = self.velocity_y + (-10 + (random() * 20));
	t0 = E(G->self)->velocity.y;
	t1 = QI(qbi::random() * 20.0f);
	ad_rnd2 = t0 + (-10.0f + QF(t1));
	// ad_rnd3 = self.velocity_z + 10 + random() * 10;
	t0 = E(G->self)->velocity.z + 10.0f;
	t1 = QI(qbi::random() * 10.0f);
	ad_rnd3 = t0 + QF(t1);
	// if (ad_rnd1 > 10) ad_rnd1 = 5;
	if (ad_rnd1 > 10.0f)
	{
		ad_rnd1 = 5.0f;
	}
	// if (ad_rnd1 < -10) ad_rnd1 = -5;
	if (ad_rnd1 < -10.0f)
	{
		ad_rnd1 = -5.0f;
	}
	// if (ad_rnd2 > 10) ad_rnd2 = 5;
	if (ad_rnd2 > 10.0f)
	{
		ad_rnd2 = 5.0f;
	}
	// if (ad_rnd2 < -10) ad_rnd2 = -5;
	if (ad_rnd2 < -10.0f)
	{
		ad_rnd2 = -5.0f;
	}
	// if (ad_rnd3 < 10) ad_rnd3 = 15;
	if (ad_rnd3 < 10.0f)
	{
		ad_rnd3 = 15.0f;
	}
	// if (ad_rnd3 > 30) ad_rnd3 = 25;
	if (ad_rnd3 > 30.0f)
	{
		ad_rnd3 = 25.0f;
	}
	// self.velocity_x = ad_rnd1;
	QSETF(G->self, fld::velocity, 526553, ad_rnd1);
	// self.velocity_y = ad_rnd2;
	QSETF(G->self, fld::velocity_y, 526555, ad_rnd2);
	// self.velocity_z = ad_rnd3;
	QSETF(G->self, fld::velocity_z, 526557, ad_rnd3);
	// self.nextthink = time + 0.5;
	QSETF(G->self, fld::nextthink, 526560, G->time + 0.5f);
	// self.think = ad_misc_bubble_bob;
	QSETI(G->self, fld::think, 526562, G->ad_misc_bubble_bob);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:710
void ad_misc_bubble_spawn ()
{
	QCPP_ENTERF(11144, 4);
	int ad_bubble;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_bubble = spawn();
	ad_bubble = QBUILTINI(qb::spawn);
	// ad_bubble.classname = self.classname;
	QSETI(ad_bubble, fld::classname, 526573, E(G->self)->classname);
	// ad_bubble.ad_classtype = ad_CT_BUBBLE;
	QSETF(ad_bubble, fld::ad_classtype, 526575, G->ad_CT_BUBBLE);
	// ad_bubble.ad_classgroup = ad_CG_TEMPENT;
	QSETF(ad_bubble, fld::ad_classgroup, 526577, G->ad_CG_TEMPENT);
	// ad_bubble.owner = self;
	QSETI(ad_bubble, fld::owner, 526579, G->self);
	// setmodel (ad_bubble, self.mdl);
	QBUILTIN(qb::setmodel, ad_bubble, QF(E(G->self)->mdl));
	// setorigin (ad_bubble, self.origin);
	QBUILTIN(qb::setorigin, ad_bubble, E(G->self)->origin);
	// ad_bubble.movetype = ad_MOVETYPE_NOCLIP;
	QSETF(ad_bubble, fld::movetype, 526587, G->FL_CLIENT_);
	// ad_bubble.solid = ad_SOLID_NOT;
	QSETF(ad_bubble, fld::solid, 526589, 0.0f);
	// ad_bubble.velocity = '0 0 15';
	QSETV3(ad_bubble, fld::velocity, 526591, glm::vec3(0.0f, 0.0f, 15.0f));
	// ad_bubble.nextthink = time + 0.5;
	QSETF(ad_bubble, fld::nextthink, 526594, G->time + 0.5f);
	// ad_bubble.think = ad_misc_bubble_bob;
	QSETI(ad_bubble, fld::think, 526596, G->ad_misc_bubble_bob);
	// ad_bubble.touch = ad_misc_bubble_remove;
	QSETI(ad_bubble, fld::touch, 526598, G->ad_misc_bubble_remove);
	// ad_bubble.frame = ad_bubble.cnt = 0;
	QSETF(ad_bubble, fld::cnt, 526600, 0.0f);
	QSETF(ad_bubble, fld::frame, 526602, 0.0f);
	// setsize (ad_bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, ad_bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.nextthink = time + random() + 0.5;
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::nextthink, 526611, (G->time + F(OFS_RETURN)) + 0.5f);
	// self.think = ad_misc_bubble_spawn;
	QSETI(G->self, fld::think, 526613, G->ad_misc_bubble_spawn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:735
void ad_make_bubbles ()
{
	QCPP_ENTERF(11145, 3);
	// self.mdl = ad_SBUBBLE_DROWN;
	QSETI(G->self, fld::mdl, 526616, G->ad_SBUBBLE_DROWN);
	// ad_misc_bubble_spawn();
	qc::ad_misc_bubble_spawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:742
void ad_misc_bubble_on ()
{
	QCPP_ENTERF(11146, 4);
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 526620, G->TRUE_);
	// self.nextthink = time + 1 + random();
	t0 = QI(G->time + 1.0f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 526625, QF(t0));
	// self.think = ad_misc_bubble_spawn;
	QSETI(G->self, fld::think, 526627, G->ad_misc_bubble_spawn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:750
void ad_air_bubbles ()
{
	QCPP_ENTERF(11147, 2);
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// self.mdl = ad_SBUBBLE_DROWN;
	QSETI(G->self, fld::mdl, 526635, G->ad_SBUBBLE_DROWN);
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.style > 0) ad_trigger_setup_bubbles();
	if (E(G->self)->style > 0.0f)
	{
		qc::ad_trigger_setup_bubbles();
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 526646, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_bubble_on;
	QSETI(G->self, fld::ad_estate_on, 526648, G->ad_misc_bubble_on);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:787
void ad_misc_drip_reset ()
{
	QCPP_ENTERF(11148, 9);
	int t0;
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 526658, G->ad_SUB_Null);
	// self.frame = self.flags = 0;
	QSETF(G->self, fld::flags, 526660, 0.0f);
	QSETF(G->self, fld::frame, 526662, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53418, ""));
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 526667, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 526669, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 526675, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 526677, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = time + random() + self.wait;
	F(OFS_RETURN) = qbi::random();
	t0 = QI((G->time + F(OFS_RETURN)) + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 526683, QF(t0));
	// self.think = ad_misc_drip_spawn;
	QSETI(G->self, fld::think, 526685, G->ad_misc_drip_spawn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:801
void ad_s_splash1 ()
{
	QCPP_ENTERF(11149, 5);
	// void() ad_s_splash1 = [0, ad_s_splash2] {self.nextthink = time+0.05;};
	QCPP_STATE(0.0f, G->ad_s_splash2);
	QSETF(G->self, fld::nextthink, 526690, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:802
void ad_s_splash2 ()
{
	QCPP_ENTERF(11150, 5);
	// void() ad_s_splash2 = [1, ad_s_splash3] {self.nextthink = time+0.05;};
	QCPP_STATE(1.0f, G->ad_s_splash3);
	QSETF(G->self, fld::nextthink, 526695, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:803
void ad_s_splash3 ()
{
	QCPP_ENTERF(11151, 5);
	// void() ad_s_splash3 = [2, ad_s_splash4] {self.nextthink = time+0.05;};
	QCPP_STATE(2.0f, G->ad_s_splash4);
	QSETF(G->self, fld::nextthink, 526700, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:804
void ad_s_splash4 ()
{
	QCPP_ENTERF(11152, 5);
	// void() ad_s_splash4 = [3, ad_s_splash5] {self.nextthink = time+0.05;};
	QCPP_STATE(3.0f, G->ad_s_splash5);
	QSETF(G->self, fld::nextthink, 526705, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:805
void ad_s_splash5 ()
{
	QCPP_ENTERF(11153, 5);
	// void() ad_s_splash5 = [4, ad_s_splash6] {self.nextthink = time+0.05;};
	QCPP_STATE(4.0f, G->ad_s_splash6);
	QSETF(G->self, fld::nextthink, 526710, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:806
void ad_s_splash6 ()
{
	QCPP_ENTERF(11154, 5);
	// void() ad_s_splash6 = [5, ad_misc_drip_reset] {self.nextthink = time+0.05;};
	QCPP_STATE(5.0f, G->ad_misc_drip_reset);
	QSETF(G->self, fld::nextthink, 526715, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:810
void ad_misc_drip_touch ()
{
	QCPP_ENTERF(11155, 9);
	int t0, t1;
	glm::vec3 v0;
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 526718, G->ad_SUB_Null);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 526720, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 526722, 0.0f);
	// if (self.cnt) self.origin = self.pos1;
	if (E(G->self)->cnt != 0.0f)
	{
		QSETV3(G->self, fld::origin, 526728, E(G->self)->pos1);
	}
	// setorigin(self, self.origin + '0 0 12');
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 12.0f));
	// if (!(self.spawnflags & ad_MISC_DRIPSILENT)) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// self.lip = random() * 3;
		t0 = QI(qbi::random() * 3.0f);
		QSETF(G->self, fld::lip, 526740, QF(t0));
		// if (self.lip < 1) sound (self, ad_CHAN_AUTO, self.noise1, 1, ad_ATTN_STATIC);
		if (E(G->self)->lip < 1.0f)
		{
			qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise1)), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else if (self.lip < 2) sound (self, ad_CHAN_AUTO, self.noise2, 1, ad_ATTN_STATIC);
		}
		else if (E(G->self)->lip < 2.0f)
		{
			qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise2)), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else sound (self, ad_CHAN_AUTO, self.noise3, 1, ad_ATTN_STATIC);
		}
		else
		{
			qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise3)), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// particle (self.origin+'0 0 1', '0 0 0.5', self.aflag+random()*4, 5+random()*5);
		}
	}
	v0 = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 1.0f);
	t0 = QI(E(G->self)->aflag);
	t1 = QI(qbi::random() * 4.0f);
	t0 = QI(QF(t0) + QF(t1));
	t1 = QI(qbi::random() * 5.0f);
	QBUILTIN(qb::particle, v0, glm::vec3(0.0f, 0.0f, 0.5f), t0, 5.0f + QF(t1));
	// setmodel (self, self.ad_headmdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->ad_headmdl));
	// ad_s_splash1();
	qc::ad_s_splash1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:837
void ad_misc_drip_water ()
{
	QCPP_ENTERF(11156, 3);
	// if (self.ad_attack_finished < time) ad_misc_drip_reset();
	if (E(G->self)->ad_attack_finished < G->time)
	{
		qc::ad_misc_drip_reset();
	}
	// if (self.origin_z < self.pos1_z) ad_misc_drip_touch();
	if (E(G->self)->origin.z < E(G->self)->pos1.z)
	{
		qc::ad_misc_drip_touch();
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 526797, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:848
void ad_misc_drip_spawn ()
{
	QCPP_ENTERF(11157, 4);
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy) self.enemy = find(world, classname, "player");
	if (!E(G->self)->enemy)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53476, "player"));
		QSETI(G->self, fld::enemy, 526811, I(OFS_RETURN));
	}
	// if ( !(self.enemy.flags & ad_FL_CLIENT) ) {
	if (!QI((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_)))
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 526818, G->time + 0.100000001f);
		// self.think = ad_misc_drip_spawn;
		QSETI(G->self, fld::think, 526820, G->ad_misc_drip_spawn);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_range_distance(self.enemy, ad_TRUE) > self.ad_wakeup_dist) {
	F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
	if (F(OFS_RETURN) > E(G->self)->ad_wakeup_dist)
	{
		// self.nextthink = time + random() + self.wait;
		F(OFS_RETURN) = qbi::random();
		t0 = (G->time + F(OFS_RETURN)) + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 526833, t0);
		// self.think = ad_misc_drip_spawn;
		QSETI(G->self, fld::think, 526835, G->ad_misc_drip_spawn);
		// return;
		QCPP_LEAVE(); return;
	}
	// setorigin (self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 526844, G->TRUE_);
	// if (self.cnt) self.movetype = ad_MOVETYPE_NOCLIP;
	if (E(G->self)->cnt != 0.0f)
	{
		QSETF(G->self, fld::movetype, 526849, G->FL_CLIENT_);
		// else self.movetype = ad_MOVETYPE_FLY;
	}
	else
	{
		QSETF(G->self, fld::movetype, 526852, G->AID_LAVA_NAILS_);
		// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	}
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.velocity_z = -ad_map_gravity;
	QSETF(G->self, fld::velocity_z, 526859, 0.0f - G->ad_map_gravity);
	// self.think = ad_misc_drip_reset;
	QSETI(G->self, fld::think, 526861, G->ad_misc_drip_reset);
	// self.nextthink = time + 3;
	QSETF(G->self, fld::nextthink, 526864, G->time + 3.0f);
	// self.touch = ad_misc_drip_touch;
	QSETI(G->self, fld::touch, 526866, G->ad_misc_drip_touch);
	// if (self.cnt) {
	if (E(G->self)->cnt != 0.0f)
	{
		// self.ad_attack_finished = self.nextthink;
		QSETF(G->self, fld::ad_attack_finished, 526872, E(G->self)->nextthink);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 526875, G->time + 0.100000001f);
		// self.think = ad_misc_drip_water;
		QSETI(G->self, fld::think, 526877, G->ad_misc_drip_water);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:891
void ad_misc_drip_on ()
{
	QCPP_ENTERF(11158, 3);
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 526880, G->TRUE_);
	// self.nextthink = time + random() + self.wait;
	F(OFS_RETURN) = qbi::random();
	t0 = QI((G->time + F(OFS_RETURN)) + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 526886, QF(t0));
	// self.think = ad_misc_drip_spawn;
	QSETI(G->self, fld::think, 526888, G->ad_misc_drip_spawn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:899
void ad_misc_drip ()
{
	QCPP_ENTERF(11159, 4);
	float t0;
	// if (self.spawnflags & ad_MISC_DRIPBLOOD) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.mdl = ad_SBLOOD_DRIP;
		QSETI(G->self, fld::mdl, 526895, G->ad_SBLOOD_DRIP);
		// self.ad_headmdl = ad_SBLOOD_SPLASH;
		QSETI(G->self, fld::ad_headmdl, 526897, G->ad_SBLOOD_SPLASH);
		// self.aflag = 64;
		QSETF(G->self, fld::aflag, 526899, 64.0f);
		// else if (self.spawnflags & ad_MISC_DRIPSLIME) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.mdl = ad_SSLIME_DRIP;
		QSETI(G->self, fld::mdl, 526906, G->ad_SSLIME_DRIP);
		// self.ad_headmdl = ad_SSLIME_SPLASH;
		QSETI(G->self, fld::ad_headmdl, 526908, G->ad_SSLIME_SPLASH);
		// self.aflag = 48;
		QSETF(G->self, fld::aflag, 526910, 48.0f);
		// else {
		// self.mdl = ad_SWATER_DRIP;
	}
	else
	{
		QSETI(G->self, fld::mdl, 526913, G->ad_SWATER_DRIP);
		// self.ad_headmdl = ad_SWATER_SPLASH;
		QSETI(G->self, fld::ad_headmdl, 526915, G->ad_SWATER_SPLASH);
		// self.aflag = 0;
		QSETF(G->self, fld::aflag, 526917, 0.0f);
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// self.noise1 = "misc/drip1.wav";
	QSETI(G->self, fld::noise1, 526923, QSTR(68427, "misc/drip1.wav"));
	// self.noise2 = "misc/drip2.wav";
	QSETI(G->self, fld::noise2, 526925, QSTR(68428, "misc/drip2.wav"));
	// self.noise3 = "misc/drip3.wav";
	QSETI(G->self, fld::noise3, 526927, QSTR(68429, "misc/drip3.wav"));
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// if (self.wait <= 0) self.wait = 3;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 526938, 3.0f);
	}
	// if (self.ad_wakeup_dist <= 0) self.ad_wakeup_dist = 1024;
	if (E(G->self)->ad_wakeup_dist <= 0.0f)
	{
		QSETF(G->self, fld::ad_wakeup_dist, 526943, 1024.0f);
	}
	// self.ad_classtype = ad_CT_MISCDRIP;
	QSETF(G->self, fld::ad_classtype, 526945, G->ad_CT_MISCDRIP);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 526947, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 526949, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 526951, 0.0f);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.height = pointcontents(self.origin);
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	QSETF(G->self, fld::height, 526959, F(OFS_RETURN));
	// if (self.height < ad_CONTENT_SOLID) {
	if (E(G->self)->height < G->CONTENT_SOLID_)
	{
		// dprint ("\b[MISCDRIP]\b Spawned inside liquid!\n");
		QBUILTIN(qb::dprint, QSTR(68430, ".......... Spawned inside liquid!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (self.height == ad_CONTENT_SOLID) {
	if (E(G->self)->height == G->CONTENT_SOLID_)
	{
		// self.origin_z = self.origin_z - 2;
		QSETF(G->self, fld::origin_z, 526977, E(G->self)->origin.z - 2.0f);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 526980, E(G->self)->origin);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 526986, E(G->self)->origin);
	// traceline (self.pos1, self.pos1 + '0 0 -4096', ad_TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->pos1, E(G->self)->pos1 + glm::vec3(0.0f, 0.0f, -4096.0f), G->TRUE_, G->self);
	// self.pos2 = trace_endpos;
	QSETV3(G->self, fld::pos2, 526995, G->trace_endpos);
	// self.count = 8;
	QSETF(G->self, fld::count, 526997, 8.0f);
	// if (trace_inwater) self.cnt = ad_TRUE;
	if (G->trace_inwater != 0.0f)
	{
		QSETF(G->self, fld::cnt, 527001, G->TRUE_);
		// else self.count = 0;
	}
	else
	{
		QSETF(G->self, fld::count, 527004, 0.0f);
		// while (self.count > 0) {
	}
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->count > 0.0f)) break;
		// if (fabs(self.pos2_z-self.pos1_z) < 8) self.count = 0;
		t0 = qbi::fabs(E(G->self)->pos2.z - E(G->self)->pos1.z) < 8.0f;
		if (QI(t0))
		{
			QSETF(G->self, fld::count, 527015, 0.0f);
		}
		// self.ad_pos3 = self.pos1;
		QSETV3(G->self, fld::ad_pos3, 527018, E(G->self)->pos1);
		// self.ad_pos3_z = self.pos1_z + ((self.pos2_z - self.pos1_z)*0.5);
		t0 = E(G->self)->pos1.z + ((E(G->self)->pos2.z - E(G->self)->pos1.z) * 0.5f);
		QSETF(G->self, fld::ad_pos3_z, 527026, t0);
		// traceline (self.pos1, self.ad_pos3, ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->pos1, E(G->self)->ad_pos3, G->TRUE_, G->self);
		// if (trace_inwater) self.pos2 = self.ad_pos3;
		if (G->trace_inwater != 0.0f)
		{
			QSETV3(G->self, fld::pos2, 527036, E(G->self)->ad_pos3);
			// else self.pos1 = self.ad_pos3;
		}
		else
		{
			QSETV3(G->self, fld::pos1, 527040, E(G->self)->ad_pos3);
			// self.count = self.count - 1;
		}
		QSETF(G->self, fld::count, 527044, E(G->self)->count - 1.0f);
	}
	// }
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 527050, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_drip_on;
	QSETI(G->self, fld::ad_estate_on, 527052, G->ad_misc_drip_on);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:989
void ad_fx_drip ()
{
	QCPP_ENTERF(11160, 1);
	// void() ad_fx_drip = { ad_misc_drip(); };
	QCPP_CALL(527062, 0, qct::ad_misc_drip);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1028
void ad_misc_smoke_model ()
{
	QCPP_ENTERF(11161, 7);
	// self.count = self.count + 1;
	QSETF(G->self, fld::count, 527066, E(G->self)->count + 1.0f);
	// if (self.count > 59) self.count = 0;
	if (E(G->self)->count > 59.0f)
	{
		QSETF(G->self, fld::count, 527071, 0.0f);
	}
	// self.frame = self.count;
	QSETF(G->self, fld::frame, 527074, E(G->self)->count);
	// self.think = ad_misc_smoke_model;
	QSETI(G->self, fld::think, 527076, G->ad_misc_smoke_model);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 527079, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1037
void ad_misc_smoke_on ()
{
	QCPP_ENTERF(11162, 4);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 527082, G->TRUE_);
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (E(G->self)->ad_part_emitter)
	{
		qc::ad_misc_particle_on(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// if (self.mdl != "") {
	if (QI(QCPP_SNE(E(G->self)->mdl, QSTR(53418, ""))))
	{
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.skin = self.ad_exactskin;
		QSETF(G->self, fld::skin, 527099, E(G->self)->ad_exactskin);
		// self.count = rint(random()*59);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 59.0f);
		QSETF(G->self, fld::count, 527104, F(OFS_RETURN));
		// ad_misc_smoke_model();
		qc::ad_misc_smoke_model();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1055
void ad_misc_smoke_off ()
{
	QCPP_ENTERF(11163, 5);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 527108, G->VR_ATT_DAGGER_);
	// if (self.mdl != "") {
	if (QI(QCPP_SNE(E(G->self)->mdl, QSTR(53418, ""))))
	{
		// self.modelindex = 0; // Make sure no model
		QSETF(G->self, fld::modelindex, 527113, 0.0f);
		// self.model = "";  // Hide model
		QSETI(G->self, fld::model, 527115, QSTR(53418, ""));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1066
void ad_misc_smoke_setup ()
{
	QCPP_ENTERF(11164, 3);
	glm::vec3 v0;
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
	{
		// if (!self.ad_movetarget)
		if (!E(G->self)->ad_movetarget)
		{
			// self.ad_movetarget = find(world, targetname, self.target);
			QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
			QSETI(G->self, fld::ad_movetarget, 527127, I(OFS_RETURN));
		}
		// if (self.ad_movetarget) {
		if (E(G->self)->ad_movetarget)
		{
			// if (self.ad_movetarget.ad_bsporigin) self.dest1 = ad_bmodel_origin(self.ad_movetarget);
			if (E(E(G->self)->ad_movetarget)->ad_bsporigin != 0.0f)
			{
				QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_movetarget))));
				QSETV3(G->self, fld::dest1, 527137, QV(OFS_RETURN));
				// else self.dest1 = self.ad_movetarget.origin;
			}
			else
			{
				v0 = E(E(G->self)->ad_movetarget)->origin;
				QSETV3(G->self, fld::dest1, 527142, v0);
				// self.movedir = normalize(self.dest1 - self.origin);
			}
			QSETV(OFS_RETURN, qbi::normalize(E(G->self)->dest1 - E(G->self)->origin));
			QSETV3(G->self, fld::movedir, 527148, QV(OFS_RETURN));
			// self.angles = vectoangles(self.movedir);
			QBUILTIN(qb::vectoangles, E(G->self)->movedir);
			QSETV3(G->self, fld::angles, 527152, QV(OFS_RETURN));
			// self.angles_y = self.angles_y + 180;
			QSETF(G->self, fld::angles_y, 527156, E(G->self)->angles.y + 180.0f);
			// if (self.ad_part_emitter) self.ad_part_emitter.ad_dpp_vel = self.movedir*self.height;
			if (E(G->self)->ad_part_emitter)
			{
				v0 = E(G->self)->movedir * E(G->self)->height;
				QSETV3(E(G->self)->ad_part_emitter, fld::ad_dpp_vel, 527164, v0);
			}
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 527169, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_smoke_on;
	QSETI(G->self, fld::ad_estate_on, 527171, G->ad_misc_smoke_on);
	// self.ad_estate_off = ad_misc_smoke_off;
	QSETI(G->self, fld::ad_estate_off, 527173, G->ad_misc_smoke_off);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1095
void ad_misc_smoke ()
{
	QCPP_ENTERF(11165, 4);
	int t0, t1;
	// self.mdl = "progs/misc_smoke.mdl";
	QSETI(G->self, fld::mdl, 527183, QSTR(68431, "progs/misc_smoke.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_MISCSMOKE;
	QSETF(G->self, fld::ad_classtype, 527187, G->ad_CT_MISCSMOKE);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 527189, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	QSETF(G->self, fld::solid, 527191, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 527193, 0.0f);
	// if (!self.ad_exactskin) self.ad_exactskin = 0; // Default = 0
	if (!QI(E(G->self)->ad_exactskin))
	{
		QSETF(G->self, fld::ad_exactskin, 527197, 0.0f);
	}
	// if (self.wait < 0.1) self.wait = 0.1;
	if (E(G->self)->wait < 0.100000001f)
	{
		QSETF(G->self, fld::wait, 527202, 0.100000001f);
	}
	// if (self.delay <= 0) self.delay = 0.1;
	if (E(G->self)->delay <= 0.0f)
	{
		QSETF(G->self, fld::delay, 527207, 0.100000001f);
	}
	// if (self.height <= 0) self.height = 0.5 + random()*0.5;
	if (E(G->self)->height <= 0.0f)
	{
		t0 = QI(qbi::random() * 0.5f);
		QSETF(G->self, fld::height, 527215, 0.5f + QF(t0));
	}
	// if (ad_engine == ad_ENG_DPEXT) {
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		// self.effects = self.effects + ad_EF_NOSHADOW;
		QSETF(G->self, fld::effects, 527221, E(G->self)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// else {
		// if (!self.alpha) self.alpha = 0.5+random()*0.25;
	}
	else if (!QI(E(G->self)->alpha))
	{
		t0 = QI(qbi::random() * 0.25f);
		QSETF(G->self, fld::alpha, 527229, 0.5f + QF(t0));
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.movedir = v_up;
	QSETV3(G->self, fld::movedir, 527233, G->v_up);
	// if (ad_CheckZeroVector(self.angles)) self.angles_y = rint(random()*360);
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->angles) != 0.0f);
	if (t0)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->self, fld::angles_y, 527242, F(OFS_RETURN));
	}
	// if (ad_ext_dppart) {
	if (G->ad_ext_dppart != 0.0f)
	{
		// if (self.spawnflags & ad_MISC_SMOKENODPMDL) self.mdl = "";
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETI(G->self, fld::mdl, 527250, QSTR(53418, ""));
		}
		// if (ad_query_configflag(ad_SVR_PARTICLES) && !(self.spawnflags & ad_MISC_SMOKENODPFX) ) {
		t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		t1 = QI(QF(t0) != 0.0f);
		if (t1)
		{
			t1 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		if (QF(t0) && QF(t1))
		{
			// self.ad_part_active = ad_PARTICLE_STYLE_SMOKE;
			QSETF(G->self, fld::ad_part_active, 527262, G->VR_TD_FROM_);
			// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF))
			if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
			{
				// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_OFF);
				I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, G->TRUE_);
				QSETI(G->self, fld::ad_part_emitter, 527273, I(OFS_RETURN));
				// else self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
			}
			else
			{
				I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, G->VR_ATT_DAGGER_);
				QSETI(G->self, fld::ad_part_emitter, 527281, I(OFS_RETURN));
				// else {
				// if (self.spawnflags & ad_MISC_SMOKENOQSMDL) self.mdl = "";
			}
		}
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETI(G->self, fld::mdl, 527288, QSTR(53418, ""));
	}
	// self.nextthink = time + 0.1 + (rint(random()*10) * 0.1);
	t0 = QI(G->time + 0.100000001f);
	t1 = QI(qbi::rint(qbi::random() * 10.0f) * 0.100000001f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(G->self, fld::nextthink, 527296, QF(t0));
	// self.think = ad_misc_smoke_setup;
	QSETI(G->self, fld::think, 527298, G->ad_misc_smoke_setup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1176
void ad_misc_sparks_fade1 ()
{
	QCPP_ENTERF(11166, 7);
	// void() ad_misc_sparks_fade1 = [0, ad_misc_sparks_fade2] {self.alpha = 0.8; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_misc_sparks_fade2);
	QSETF(G->self, fld::alpha, 527302, 0.800000012f);
	QSETF(G->self, fld::nextthink, 527305, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1177
void ad_misc_sparks_fade2 ()
{
	QCPP_ENTERF(11167, 7);
	// void() ad_misc_sparks_fade2 = [0, ad_misc_sparks_fade3] {self.alpha = 0.6; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_misc_sparks_fade3);
	QSETF(G->self, fld::alpha, 527309, 0.600000024f);
	QSETF(G->self, fld::nextthink, 527312, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1178
void ad_misc_sparks_fade3 ()
{
	QCPP_ENTERF(11168, 7);
	// void() ad_misc_sparks_fade3 = [0, ad_misc_sparks_fade4] {self.alpha = 0.4; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_misc_sparks_fade4);
	QSETF(G->self, fld::alpha, 527316, 0.400000006f);
	QSETF(G->self, fld::nextthink, 527319, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1179
void ad_misc_sparks_fade4 ()
{
	QCPP_ENTERF(11169, 7);
	// void() ad_misc_sparks_fade4 = [0, ad_SUB_Remove] {self.alpha = 0.2; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_SUB_Remove);
	QSETF(G->self, fld::alpha, 527323, 0.200000003f);
	QSETF(G->self, fld::nextthink, 527326, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1184
void ad_misc_spark_switchoff ()
{
	QCPP_ENTERF(11170, 1);
	float t0;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.wait > 0) {
	if (E(G->self)->wait > 0.0f)
	{
		// self.think = ad_misc_spark_spawn;
		QSETI(G->self, fld::think, 527338, G->ad_misc_spark_spawn);
		// self.nextthink = time + self.wait + (random()*self.wait);
		t0 = G->time + E(G->self)->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
		QSETF(G->self, fld::nextthink, 527346, t0);
	}
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1199
void ad_misc_spark_spawn ()
{
	QCPP_ENTERF(11171, 4);
	float ad_loopvar, t0, t1;
	int ad_spark;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.fixangle > 0) {
	if (E(G->self)->fixangle > 0.0f)
	{
		// self.angles = '0 0 0';
		QSETV3(G->self, fld::angles, 527357, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles_y = rint(random()*360);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->self, fld::angles_y, 527362, F(OFS_RETURN));
		// makevectors (self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.movedir = v_forward;
		QSETV3(G->self, fld::movedir, 527366, G->v_forward);
	}
	// ad_loopvar = (0.5 + random()*0.5)*self.cnt;
	t0 = qbi::random() * 0.5f;
	ad_loopvar = (0.5f + t0) * E(G->self)->cnt;
	// while (ad_loopvar > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loopvar > 0.0f)) break;
		// ad_spark = spawn();
		ad_spark = QBUILTINI(qb::spawn);
		// ad_spark.ad_classtype = ad_CT_TEMPSPARK;
		QSETF(ad_spark, fld::ad_classtype, 527377, G->ad_CT_TEMPSPARK);
		// ad_spark.ad_classgroup = ad_CG_TEMPENT;
		QSETF(ad_spark, fld::ad_classgroup, 527379, G->ad_CG_TEMPENT);
		// ad_spark.owner = self;
		QSETI(ad_spark, fld::owner, 527381, G->self);
		// ad_spark.movetype = ad_MOVETYPE_BOUNCE;
		QSETF(ad_spark, fld::movetype, 527383, G->MOVETYPE_BOUNCE_);
		// ad_spark.solid = ad_SOLID_TRIGGER;
		QSETF(ad_spark, fld::solid, 527385, G->TRUE_);
		// setmodel (ad_spark, self.mdl);
		QBUILTIN(qb::setmodel, ad_spark, QF(E(G->self)->mdl));
		// setorigin (ad_spark, self.origin);
		QBUILTIN(qb::setorigin, ad_spark, E(G->self)->origin);
		// setsize (ad_spark, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, ad_spark, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_spark.gravity = 0.3;
		QSETF(ad_spark, fld::gravity, 527397, 0.300000012f);
		// ad_spark.velocity = ad_vecrand(0,self.height,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, E(G->self)->height, G->TRUE_));
		QSETV3(ad_spark, fld::velocity, 527403, QV(OFS_RETURN));
		// ad_spark.velocity = ad_spark.velocity + (self.movedir * self.speed);
		v0 = E(ad_spark)->velocity + (E(G->self)->movedir * E(G->self)->speed);
		QSETV3(ad_spark, fld::velocity, 527410, v0);
		// ad_spark.avelocity = '300 300 300';
		QSETV3(ad_spark, fld::avelocity, 527412, glm::vec3(300.0f, 300.0f, 300.0f));
		// ad_spark.nextthink = time + 0.5 + 1.5*random();
		t0 = G->time + 0.5f;
		t1 = 1.5f * qbi::random();
		t0 = t0 + t1;
		QSETF(ad_spark, fld::nextthink, 527418, t0);
		// ad_spark.think = ad_misc_sparks_fade1;
		QSETI(ad_spark, fld::think, 527420, G->ad_misc_sparks_fade1);
		// if (ad_engine == ad_ENG_DPEXT) ad_spark.effects = ad_spark.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			QSETF(ad_spark, fld::effects, 527426, E(ad_spark)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// if (random() < 0.33) ad_spark.skin = 0;
		t0 = qbi::random() < 0.330000013f;
		if (QI(t0))
		{
			QSETF(ad_spark, fld::skin, 527431, 0.0f);
			// else if (random() < 0.5) ad_spark.skin = 1;
		}
		else
		{
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETF(ad_spark, fld::skin, 527437, 1.0f);
				// else ad_spark.skin = 2;
			}
			else
			{
				QSETF(ad_spark, fld::skin, 527440, 2.0f);
				// if (self.spawnflags & ad_MISC_SPARKBLUE) ad_spark.skin = ad_spark.skin + 3;
			}
		}
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETF(ad_spark, fld::skin, 527448, E(ad_spark)->skin + 3.0f);
			// else if (self.spawnflags & ad_MISC_SPARKPALE) ad_spark.skin = ad_spark.skin + 6;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QSETF(ad_spark, fld::skin, 527457, E(ad_spark)->skin + 6.0f);
			// else if (self.spawnflags & ad_MISC_SPARKRED) ad_spark.skin = ad_spark.skin + 9;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			QSETF(ad_spark, fld::skin, 527466, E(ad_spark)->skin + 9.0f);
		}
		// ad_loopvar = ad_loopvar - 1;
		ad_loopvar = ad_loopvar - 1.0f;
	}
	// }
	// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, self.volume, self.distance);
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53418, ""))))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, E(G->self)->distance);
	}
	// if (self.target) {
	if (E(G->self)->target)
	{
		// ad_SUB_UseTargets();
		qc::ad_SUB_UseTargets();
		// self.nextthink = time + 0.1 + random() * 0.2;
		t0 = G->time + 0.100000001f;
		t1 = qbi::random() * 0.200000003f;
		t0 = t0 + t1;
		QSETF(G->self, fld::nextthink, 527486, t0);
		// self.think = ad_misc_spark_switchoff;
		QSETI(G->self, fld::think, 527488, G->ad_misc_spark_switchoff);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.wait > 0) {
	if (E(G->self)->wait > 0.0f)
	{
		// self.nextthink = time + 0.2 + self.wait + (random()*self.wait);
		t0 = (G->time + 0.200000003f) + E(G->self)->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
		QSETF(G->self, fld::nextthink, 527501, t0);
		// self.think = ad_misc_spark_spawn;
		QSETI(G->self, fld::think, 527503, G->ad_misc_spark_spawn);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1270
void ad_misc_spark_on ()
{
	QCPP_ENTERF(11172, 4);
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 527506, G->TRUE_);
	// self.nextthink = time + 0.1 + random();
	t0 = QI(G->time + 0.100000001f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 527511, QF(t0));
	// self.think = ad_misc_spark_spawn;
	QSETI(G->self, fld::think, 527513, G->ad_misc_spark_spawn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1278
void ad_misc_spark ()
{
	QCPP_ENTERF(11173, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// self.mdl = "progs/misc_spark.mdl";
	QSETI(G->self, fld::mdl, 527516, QSTR(68432, "progs/misc_spark.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.sounds == 1) self.noise = "misc/spark.wav";
	if (E(G->self)->sounds == 1.0f)
	{
		QSETI(G->self, fld::noise, 527523, QSTR(68433, "misc/spark.wav"));
	}
	// if (self.noise != "") precache_sound (self.noise);
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// if (self.distance < 0.1 || self.distance > ad_ATTN_STATIC) self.distance = ad_ATTN_STATIC;
	t0 = QI(E(G->self)->distance < 0.100000001f);
	if (!t0)
	{
		t1 = E(G->self)->distance > G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::distance, 527537, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// if (self.volume < 0.1 || self.volume > 1) self.volume = 1;
	t0 = QI(E(G->self)->volume < 0.100000001f);
	if (!t0)
	{
		t1 = E(G->self)->volume > 1.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::volume, 527546, 1.0f);
	}
	// self.ad_classtype = ad_CT_MISCSPARK;
	QSETF(G->self, fld::ad_classtype, 527548, G->ad_CT_MISCSPARK);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 527550, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	QSETF(G->self, fld::solid, 527552, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 527554, 0.0f);
	// if (!self.wait) self.wait = 2;  // -1 = spark once and turn off
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 527558, 2.0f);
	}
	// if (!self.cnt) self.cnt = 16;
	if (!QI(E(G->self)->cnt))
	{
		QSETF(G->self, fld::cnt, 527562, 16.0f);
	}
	// if (!self.speed) self.speed = 40;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 527566, 40.0f);
	}
	// if (!self.height) self.height = 20;
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 527570, 20.0f);
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 527572, G->VR_ATT_DAGGER_);
	// if (ad_CheckZeroVector(self.angles)) self.angles = '0 360 0';
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->angles) != 0.0f);
	if (t0)
	{
		QSETV3(G->self, fld::angles, 527578, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 527581, E(G->self)->angles);
	// ad_SetMovedir();
	qc::ad_SetMovedir();
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 527587, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_spark_on;
	QSETI(G->self, fld::ad_estate_on, 527589, G->ad_misc_spark_on);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1333
void ad_misc_shake_think ()
{
	QCPP_ENTERF(11174, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float ad_d, t0;
	int ad_plyr;
	// if (self.ad_attack_finished < time || self.ad_estate & ad_ESTATE_BLOCK) {
	t0 = E(G->self)->ad_attack_finished < G->time;
	if (!QI(t0))
	{
		t1 = (float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	if (t0 || t1)
	{
		// if (self.noise2) sound (self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
		if (E(G->self)->noise2)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
		}
		// if (self.ad_estate == ad_ESTATE_ON) self.ad_estate = ad_ESTATE_OFF;
		if (E(G->self)->ad_estate == G->TRUE_)
		{
			QSETF(G->self, fld::ad_estate, 527617, G->VR_ATT_DAGGER_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_plyr = findradius(self.origin, self.count);
	ad_plyr = QBUILTINI(qb::findradius, E(G->self)->origin, E(G->self)->count);
	// while(ad_plyr) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_plyr) break;
		// if (ad_plyr.flags & ad_FL_CLIENT) {
		if ((float)((int)E(ad_plyr)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_d = vlen(self.origin - ad_plyr.origin);
			ad_d = qbi::vlen(E(G->self)->origin - E(ad_plyr)->origin);
			// ad_d = (self.count - ad_d)/self.count;
			ad_d = (E(G->self)->count - ad_d) / E(G->self)->count;
			// if (ad_d > 0) {
			if (ad_d > 0.0f)
			{
				// ad_plyr.punchangle_x = -1 * (random() + (0.025*self.dmg*ad_d));
				F(OFS_RETURN) = qbi::random();
				QSETF(ad_plyr, fld::punchangle_x, 527646, -1.0f * (F(OFS_RETURN) + ((0.0250000004f * E(G->self)->dmg) * ad_d)));
				// if (ad_plyr.flags & ad_FL_ONGROUND && !(self.spawnflags & ad_MISC_SHAKEVIEWONLY)) {
				t0 = (float)((int)E(ad_plyr)->flags & (int)G->FL_ONGROUND_);
				t1 = t0 != 0.0f;
				if (QI(t1))
				{
					t1 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
				}
				if (t0 && t1)
				{
					// ad_d = self.dmg*ad_d;
					ad_d = E(G->self)->dmg * ad_d;
					// ad_plyr.velocity_x = ad_plyr.velocity_x + (random()*ad_d*2 - ad_d);
					t0 = E(ad_plyr)->velocity.x;
					t1 = qbi::random() * ad_d;
					t0 = t0 + ((t1 * 2.0f) - ad_d);
					QSETF(ad_plyr, fld::velocity, 527665, t0);
					// ad_plyr.velocity_y = ad_plyr.velocity_y + (random()*ad_d*2 - ad_d);
					t0 = E(ad_plyr)->velocity.y;
					t1 = qbi::random() * ad_d;
					t0 = t0 + ((t1 * 2.0f) - ad_d);
					QSETF(ad_plyr, fld::velocity_y, 527673, t0);
					// ad_plyr.velocity_z = ad_plyr.velocity_z + (random()*ad_d);
					t0 = E(ad_plyr)->velocity.z;
					t1 = qbi::random() * ad_d;
					t0 = t0 + t1;
					QSETF(ad_plyr, fld::velocity_z, 527679, t0);
				}
				// ad_plyr = ad_plyr.chain;
			}
		}
		ad_plyr = E(ad_plyr)->chain;
	}
	// }
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 527684, G->time + 0.100000001f);
	// self.think = ad_misc_shake_think;
	QSETI(G->self, fld::think, 527686, G->ad_misc_shake_think);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1378
void ad_misc_shake_on ()
{
	QCPP_ENTERF(11175, 4);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 527689, G->TRUE_);
	// if (self.noise1) sound (self, ad_CHAN_VOICE, self.noise1, 1, ad_ATTN_NORM);
	if (E(G->self)->noise1)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
	}
	// self.ad_attack_finished = time + self.wait;
	QSETF(G->self, fld::ad_attack_finished, 527701, G->time + E(G->self)->wait);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 527704, G->time + 0.100000001f);
	// self.think = ad_misc_shake_think;
	QSETI(G->self, fld::think, 527706, G->ad_misc_shake_think);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1392
void ad_misc_shake ()
{
	QCPP_ENTERF(11176, 3);
	// if (self.sounds == 1) {
	if (E(G->self)->sounds == 1.0f)
	{
		// self.noise1 = "misc/rumbleloop.wav";
		QSETI(G->self, fld::noise1, 527712, QSTR(68434, "misc/rumbleloop.wav"));
		// self.noise2 = "misc/rumbleoff.wav";
		QSETI(G->self, fld::noise2, 527714, QSTR(68435, "misc/rumbleoff.wav"));
		// else {
		// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
	}
	else
	{
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53418, "")))
		{
			QSETI(G->self, fld::noise1, 527720, G->ad_SOUND_EMPTY);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53418, "")))
		{
			QSETI(G->self, fld::noise2, 527725, G->ad_SOUND_EMPTY);
		}
		// precache_sound (self.noise1);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// self.ad_classtype = ad_CT_MISCSHAKE;
	QSETF(G->self, fld::ad_classtype, 527731, G->ad_CT_MISCSHAKE);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 527733, G->ad_CT_PARTICLEEMIT);
	// if (!self.dmg) self.dmg = 120;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 527737, 120.0f);
	}
	// if (self.count <= 0) self.count = 200;
	if (E(G->self)->count <= 0.0f)
	{
		QSETF(G->self, fld::count, 527742, 200.0f);
	}
	// if (self.wait <= 0) self.wait = 2;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 527747, 2.0f);
	}
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 527749, 0.0f);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 527754, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_shake_on;
	QSETI(G->self, fld::ad_estate_on, 527756, G->ad_misc_shake_on);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 527758, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1419
void ad_info_screenshake ()
{
	QCPP_ENTERF(11177, 4);
	// void() ad_info_screenshake = { self.wait = self.ltime; ad_misc_shake(); };
	QSETF(G->self, fld::wait, 527762, E(G->self)->ltime);
	qc::ad_misc_shake();
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1451
void ad_misc_marshlight_move ()
{
	QCPP_ENTERF(11178, 3);
	float t0, t1;
	glm::vec3 v0;
	// if (self.ad_attack_finished < time) { remove(self); return; }
	if (E(G->self)->ad_attack_finished < G->time)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) {
	if ((float)((int)E(E(G->self)->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		// if (self.ad_attack_finished == ad_LARGE_TIMER) {
		if (E(G->self)->ad_attack_finished == G->ad_LARGE_TIMER)
		{
			// self.ad_attack_finished = time + random() + random()*2;
			F(OFS_RETURN) = qbi::random();
			t0 = G->time + F(OFS_RETURN);
			t1 = qbi::random() * 2.0f;
			t0 = t0 + t1;
			QSETF(G->self, fld::ad_attack_finished, 527785, t0);
		}
		// self.think = ad_misc_marshlight_move;
	}
	QSETI(G->self, fld::think, 527787, G->ad_misc_marshlight_move);
	// self.nextthink = time + self.owner.speed;
	t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 527792));
	QCPP_STOREP(QI(t1), QI(G->time + E(E(G->self)->owner)->speed));
	// if (self.lefty > 1) self.lefty = self.lefty - 0.15;
	if (E(G->self)->lefty > 1.0f)
	{
		t1 = QF(QCPP_ADDRESS(G->self, fld::lefty, 527799));
		QCPP_STOREP(QI(t1), QI(E(G->self)->lefty - 0.150000006f));
	}
	// if (self.lefty < 1) self.lefty = 1;
	if (E(G->self)->lefty < 1.0f)
	{
		QSETF(G->self, fld::lefty, 527804, 1.0f);
	}
	// self.pos1 = (self.owner.origin - self.origin) * 0.2;
	v0 = (E(E(G->self)->owner)->origin - E(G->self)->origin) * 0.200000003f;
	QSETV3(G->self, fld::pos1, 527811, v0);
	// self.pos2 = self.velocity * 0.8;
	QSETV3(G->self, fld::pos2, 527815, E(G->self)->velocity * 0.800000012f);
	// self.velocity = self.pos2 + self.pos1;
	QSETV3(G->self, fld::velocity, 527820, E(G->self)->pos2 + E(G->self)->pos1);
	// if ( (random() < 0.03) && (self.ltime < time) ) {
	t0 = qbi::random() < 0.0299999993f;
	if (QI(t0))
	{
		t1 = E(G->self)->ltime < G->time;
	}
	if (t0 && t1)
	{
		// self.ltime = time + self.owner.waitmin; // Reset timer
		QSETF(G->self, fld::ltime, 527832, G->time + E(E(G->self)->owner)->waitmin);
		// self.lefty = self.owner.ad_waitmin2;  // Reset velocity
		QSETF(G->self, fld::lefty, 527836, E(E(G->self)->owner)->ad_waitmin2);
	}
	// self.velocity = normalize(self.velocity);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->velocity));
	QSETV3(G->self, fld::velocity, 527840, QV(OFS_RETURN));
	// self.velocity = self.velocity * (20 + (random()*8) * self.lefty);
	v0 = E(G->self)->velocity;
	t0 = qbi::random() * 8.0f;
	v0 = v0 * (20.0f + (t0 * E(G->self)->lefty));
	QSETV3(G->self, fld::velocity, 527849, v0);
	// if (self.owner.pos1_z == -1) {
	if (E(E(G->self)->owner)->pos1.z == -1.0f)
	{
		// self.height = self.height + self.lip;
		t0 = E(G->self)->height + E(G->self)->lip;
		t1 = QF(QCPP_ADDRESS(G->self, fld::height, 527858));
		QCPP_STOREP(QI(t1), QI(t0));
		// if (self.lip == 1 && self.height > self.owner.pos1_y)
		if (E(G->self)->lip == 1.0f && E(G->self)->height > E(E(G->self)->owner)->pos1.y)
		{
			// self.height = self.owner.pos1_x;
			QSETF(G->self, fld::height, 527871, E(E(G->self)->owner)->pos1.x);
			// else if (self.lip == -1 && self.height < self.owner.pos1_x)
		}
		else
		{
			if (E(G->self)->lip == -1.0f && E(G->self)->height < E(E(G->self)->owner)->pos1.x)
			{
				// self.height = self.owner.pos1_y;
				QSETF(G->self, fld::height, 527885, E(E(G->self)->owner)->pos1.y);
			}
			// if (self.height < self.owner.pos1_x || self.height > self.owner.pos1_y)
		}
		t1 = E(E(G->self)->owner)->pos1.x;
		t0 = E(G->self)->height < t1;
		if (!QI(t0))
		{
			t1 = E(G->self)->height > E(E(G->self)->owner)->pos1.y;
		}
		if (t0 || t1)
		{
			// self.height = self.owner.pos1_x + (rint( random() * fabs(self.owner.pos1_y - self.owner.pos1_x) ) );
			t0 = E(E(G->self)->owner)->pos1.x;
			F(OFS_RETURN) = qbi::random();
			F(OFS_PARM0) = E(E(G->self)->owner)->pos1.y - E(E(G->self)->owner)->pos1.x;
			t1 = F(OFS_RETURN);
			QCPP_BUILTIN(527907, 1, 37); // fabs
			t0 = t0 + qbi::rint(t1 * F(OFS_RETURN));
			QSETF(G->self, fld::height, 527911, t0);
		}
		// self.frame = self.height;
		QSETF(G->self, fld::frame, 527914, E(G->self)->height);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1504
void ad_misc_marshlight_spawn ()
{
	QCPP_ENTERF(11179, 4);
	float t0;
	int t1, t2;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_movetarget = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_movetarget, 527923, I(OFS_RETURN));
	// self.ad_movetarget.classname = self.classname;
	QSETI(E(G->self)->ad_movetarget, fld::classname, 527927, E(G->self)->classname);
	// self.ad_movetarget.ad_classtype = ad_CT_BUBBLE;
	QSETF(E(G->self)->ad_movetarget, fld::ad_classtype, 527930, G->ad_CT_BUBBLE);
	// self.ad_movetarget.ad_classgroup = ad_CG_TEMPENT;
	QSETF(E(G->self)->ad_movetarget, fld::ad_classgroup, 527933, G->ad_CG_TEMPENT);
	// self.ad_movetarget.owner = self;
	QSETI(E(G->self)->ad_movetarget, fld::owner, 527936, G->self);
	// self.ad_movetarget.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(E(G->self)->ad_movetarget, fld::ad_attack_finished, 527939, G->ad_LARGE_TIMER);
	// if (self.ad_bubble_count > 1) {
	if (E(G->self)->ad_bubble_count > 1.0f)
	{
		// if (random() < 0.2) setmodel(self.ad_movetarget, self.ad_headmdl);
		t0 = qbi::random() < 0.200000003f;
		if (QI(t0))
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_movetarget), QF(E(G->self)->ad_headmdl));
			// else setmodel(self.ad_movetarget, self.mdl);
		}
		else
		{
			QBUILTIN(qb::setmodel, QF(E(G->self)->ad_movetarget), QF(E(G->self)->mdl));
			// else setmodel(self.ad_movetarget, self.ad_headmdl);
		}
	}
	else
	{
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_movetarget), QF(E(G->self)->ad_headmdl));
		// self.ad_movetarget.movetype = ad_MOVETYPE_NOCLIP;
	}
	QSETF(E(G->self)->ad_movetarget, fld::movetype, 527959, G->FL_CLIENT_);
	// self.ad_movetarget.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_movetarget, fld::solid, 527962, 0.0f);
	// if (self.lefty) {
	if (E(G->self)->lefty != 0.0f)
	{
		// self.ad_movetarget.frame = self.ad_color_x;
		QSETF(E(G->self)->ad_movetarget, fld::frame, 527969, E(G->self)->ad_color.x);
		// self.ad_movetarget.skin = 0;
		QSETF(E(G->self)->ad_movetarget, fld::skin, 527972, 0.0f);
		// else {
		// self.ad_movetarget.frame = self.ad_movetarget.skin = 0;
	}
	else
	{
		t0 = QF(E(G->self)->ad_movetarget);
		QSETF(E(G->self)->ad_movetarget, fld::skin, 527977, 0.0f);
		QSETF(QI(t0), fld::frame, 527979, 0.0f);
		// if (self.pos1_x != self.pos1_y) {
		if (E(G->self)->pos1.x != E(G->self)->pos1.y)
		{
			// self.ad_movetarget.height = self.pos1_x + (rint( random() * fabs(self.pos1_y - self.pos1_x) ) );
			t0 = QF(E(G->self)->ad_movetarget);
			t1 = QI(E(G->self)->pos1.x);
			F(OFS_RETURN) = qbi::random();
			F(OFS_PARM0) = E(G->self)->pos1.y - E(G->self)->pos1.x;
			t2 = QI(F(OFS_RETURN));
			QCPP_BUILTIN(527992, 1, 37); // fabs
			t1 = QI(QF(t1) + qbi::rint(QF(t2) * F(OFS_RETURN)));
			QSETF(QI(t0), fld::height, 527996, QF(t1));
			// self.ad_movetarget.frame = self.ad_movetarget.height;
			t1 = QI(E(E(G->self)->ad_movetarget)->height);
			QSETF(E(G->self)->ad_movetarget, fld::frame, 528001, QF(t1));
			// if (self.pos1_z == -1 && self.lip == -2) {
			t0 = E(G->self)->pos1.z == -1.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->lip == -2.0f);
			}
			if (t0 && QF(t1))
			{
				// if (random() < 0.5) self.ad_movetarget.lip = -1;
				t0 = qbi::random() < 0.5f;
				if (QI(t0))
				{
					QSETF(E(G->self)->ad_movetarget, fld::lip, 528014, -1.0f);
					// else self.ad_movetarget.lip = 1;
				}
				else
				{
					QSETF(E(G->self)->ad_movetarget, fld::lip, 528018, 1.0f);
					// else self.ad_movetarget.lip = self.lip;
				}
			}
			else
			{
				QSETF(E(G->self)->ad_movetarget, fld::lip, 528023, E(G->self)->lip);
				// else {
				// if (self.pos1_z >= 0) self.ad_movetarget.frame = self.pos1_z;
			}
		}
		else if (E(G->self)->pos1.z >= 0.0f)
		{
			QSETF(E(G->self)->ad_movetarget, fld::frame, 528031, E(G->self)->pos1.z);
		}
		// if (self.pos2_x != self.pos2_y) {
		if (E(G->self)->pos2.x != E(G->self)->pos2.y)
		{
			// self.ad_movetarget.skin = self.pos2_x + (rint( random() * fabs(self.pos2_y - self.pos2_x) ) );
			t0 = QF(E(G->self)->ad_movetarget);
			t1 = QI(E(G->self)->pos2.x);
			F(OFS_RETURN) = qbi::random();
			F(OFS_PARM0) = E(G->self)->pos2.y - E(G->self)->pos2.x;
			t2 = QI(F(OFS_RETURN));
			QCPP_BUILTIN(528044, 1, 37); // fabs
			t1 = QI(QF(t1) + qbi::rint(QF(t2) * F(OFS_RETURN)));
			QSETF(QI(t0), fld::skin, 528048, QF(t1));
			// else {
			// if (self.pos2_z > 0) self.ad_movetarget.skin = self.pos2_z;
		}
		else if (E(G->self)->pos2.z > 0.0f)
		{
			QSETF(E(G->self)->ad_movetarget, fld::skin, 528056, E(G->self)->pos2.z);
		}
		// self.dest2_x = random() * self.finalangle_x;
	}
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::dest2_x, 528061, F(OFS_RETURN) * E(G->self)->finalangle.x);
	// self.dest2_y = random() * self.finalangle_y;
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::dest2_y, 528066, F(OFS_RETURN) * E(G->self)->finalangle.y);
	// self.dest2_z = random() * self.finalangle_z;
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::dest2_z, 528071, F(OFS_RETURN) * E(G->self)->finalangle.z);
	// self.ad_movetarget.avelocity = self.ad_pos3 + self.dest2;
	QSETV3(E(G->self)->ad_movetarget, fld::avelocity, 528077, E(G->self)->ad_pos3 + E(G->self)->dest2);
	// self.ad_movetarget.angles = ad_vecrand(180, 180, ad_FALSE);
	t0 = QF(E(G->self)->ad_movetarget);
	QSETV(OFS_RETURN, qc::ad_vecrand(180.0f, 180.0f, G->cVR_OffHand));
	QSETV3(QI(t0), fld::angles, 528084, QV(OFS_RETURN));
	// setsize (self.ad_movetarget, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_movetarget), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_movetarget.origin = self.origin + ad_vecrand(0, self.distance, ad_TRUE);
	t0 = QF(E(G->self)->ad_movetarget);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_vecrand(0.0f, E(G->self)->distance, G->TRUE_);
	QSETV3(QI(t0), fld::origin, 528097, v0);
	// setorigin(self.ad_movetarget, self.ad_movetarget.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_movetarget), E(E(G->self)->ad_movetarget)->origin);
	// self.ad_movetarget.velocity = ad_vecrand(0, self.distance, ad_TRUE);
	t0 = QF(E(G->self)->ad_movetarget);
	QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, E(G->self)->distance, G->TRUE_));
	QSETV3(QI(t0), fld::velocity, 528108, QV(OFS_RETURN));
	// self.ad_movetarget.nextthink = time + 0.1;
	QSETF(E(G->self)->ad_movetarget, fld::nextthink, 528112, G->time + 0.100000001f);
	// self.ad_movetarget.think = ad_misc_marshlight_move;
	QSETI(E(G->self)->ad_movetarget, fld::think, 528115, G->ad_misc_marshlight_move);
	// self.ad_bubble_count =  self.ad_bubble_count + 1;
	QSETF(G->self, fld::ad_bubble_count, 528119, E(G->self)->ad_bubble_count + 1.0f);
	// if (self.ad_bubble_count < self.count) {
	if (E(G->self)->ad_bubble_count < E(G->self)->count)
	{
		// self.think = ad_misc_marshlight_spawn;
		QSETI(G->self, fld::think, 528125, G->ad_misc_marshlight_spawn);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 528128, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1603
void ad_misc_marshlight_on ()
{
	QCPP_ENTERF(11180, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 528135, G->TRUE_);
	// self.ad_bubble_count = 0;
	QSETF(G->self, fld::ad_bubble_count, 528137, 0.0f);
	// self.nextthink = time + 0.5 + random();
	t0 = G->time + 0.5f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 528142, t0);
	// self.think = ad_misc_marshlight_spawn;
	QSETI(G->self, fld::think, 528144, G->ad_misc_marshlight_spawn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1615
void ad_misc_marshlight_off ()
{
	QCPP_ENTERF(11181, 5);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 528147, G->VR_ATT_DAGGER_);
	// self.ad_bubble_count = 0;
	QSETF(G->self, fld::ad_bubble_count, 528149, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1622
void ad_misc_marshlight ()
{
	QCPP_ENTERF(11182, 3);
	int t1 = I(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.mdl == "" && self.ad_headmdl == "") self.lefty = ad_TRUE;
	t0 = QI(QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53418, "")));
	}
	if (QF(t0) && QF(t1))
	{
		QSETF(G->self, fld::lefty, 528159, G->TRUE_);
	}
	// if (self.mdl == "") self.mdl = ad_SMARSH_SMALL;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 528164, G->ad_SMARSH_SMALL);
	}
	// if (self.ad_headmdl == "") self.ad_headmdl = ad_SMARSH_MED;
	if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::ad_headmdl, 528169, G->ad_SMARSH_MED);
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// self.ad_classtype = ad_CT_MISCMARSH;
	QSETF(G->self, fld::ad_classtype, 528175, G->ad_CT_MISCMARSH);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 528177, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 528179, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 528181, 0.0f);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_color_x = rint(self.ad_color_x);
	F(OFS_RETURN) = qbi::rint(E(G->self)->ad_color.x);
	QSETF(G->self, fld::ad_color_x, 528189, F(OFS_RETURN));
	// if (self.ad_color_x < 0 || self.ad_color_x > 6) self.ad_color_x = 0;
	t0 = QI(E(G->self)->ad_color.x < 0.0f);
	if (!t0)
	{
		t1 = QI(E(G->self)->ad_color.x > 6.0f);
	}
	if (QF(t0) || QF(t1))
	{
		QSETF(G->self, fld::ad_color_x, 528198, 0.0f);
	}
	// self.ad_bubble_count = 0;      // Active Marsh lights
	QSETF(G->self, fld::ad_bubble_count, 528200, 0.0f);
	// if (self.count <= 0) self.count = 5;   // Maximum Marsh lights
	if (E(G->self)->count <= 0.0f)
	{
		QSETF(G->self, fld::count, 528205, 5.0f);
	}
	// if (self.waitmin < 1) self.waitmin = 6;  // Reset timer
	if (E(G->self)->waitmin < 1.0f)
	{
		QSETF(G->self, fld::waitmin, 528210, 6.0f);
	}
	// if (self.ad_waitmin2 < 1) self.ad_waitmin2 = 4.5; // Velocity Movement
	if (E(G->self)->ad_waitmin2 < 1.0f)
	{
		QSETF(G->self, fld::ad_waitmin2, 528215, 4.5f);
	}
	// if (self.distance < 1) self.distance = 20; // Starting distance
	if (E(G->self)->distance < 1.0f)
	{
		QSETF(G->self, fld::distance, 528220, 20.0f);
	}
	// if (self.speed <= 0) self.speed = 0.1;  // Animation speed
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 528225, 0.100000001f);
	}
	// if (self.lip <= -2) self.lip = -2;   // Randomly pick
	if (E(G->self)->lip <= -2.0f)
	{
		QSETF(G->self, fld::lip, 528230, -2.0f);
		// else if (self.lip >= 0) self.lip = 1;  // Def = forward (1)
	}
	else if (E(G->self)->lip >= 0.0f)
	{
		QSETF(G->self, fld::lip, 528236, 1.0f);
	}
	// self.pos1 = ad_CheckRangeVector(self.pos1);
	QSETV(OFS_RETURN, qc::ad_CheckRangeVector(E(G->self)->pos1));
	QSETV3(G->self, fld::pos1, 528240, QV(OFS_RETURN));
	// self.pos2 = ad_CheckRangeVector(self.pos2);
	QSETV(OFS_RETURN, qc::ad_CheckRangeVector(E(G->self)->pos2));
	QSETV3(G->self, fld::pos2, 528244, QV(OFS_RETURN));
	// if (self.pos1_x != self.pos1_y) {
	if (E(G->self)->pos1.x != E(G->self)->pos1.y)
	{
		// if (self.pos1_x > self.pos1_y) {
		if (E(G->self)->pos1.x > E(G->self)->pos1.y)
		{
			// self.ad_frame_box = self.pos1_x;
			QSETF(G->self, fld::ad_frame_box, 528255, E(G->self)->pos1.x);
			// self.pos1_x = self.pos1_y;
			QSETF(G->self, fld::pos1, 528258, E(G->self)->pos1.y);
			// self.pos1_y = self.ad_frame_box;
			QSETF(G->self, fld::pos1_y, 528261, E(G->self)->ad_frame_box);
		}
		// if (self.pos1_z <= -1) self.pos1_z = -1;
		if (E(G->self)->pos1.z <= -1.0f)
		{
			QSETF(G->self, fld::pos1_z, 528266, -1.0f);
			// else self.pos1_z = 0;
		}
		else
		{
			QSETF(G->self, fld::pos1_z, 528269, 0.0f);
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 528274, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_marshlight_on;
	QSETI(G->self, fld::ad_estate_on, 528276, G->ad_misc_marshlight_on);
	// self.ad_estate_off = ad_misc_marshlight_off;
	QSETI(G->self, fld::ad_estate_off, 528278, G->ad_misc_marshlight_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1684
void ad_light_marsh ()
{
	QCPP_ENTERF(11183, 1);
	// void() ad_light_marsh = { ad_misc_marshlight(); };
	QCPP_CALL(528290, 0, qct::ad_misc_marshlight);
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1737
void ad_misc_deadbody_on ()
{
	QCPP_ENTERF(11184, 3);
	// if (self.ad_gibbed == ad_TRUE) return;
	if (E(G->self)->ad_gibbed == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_ON;   // Show entity
	QSETF(G->self, fld::ad_estate, 528296, G->TRUE_);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	QSETF(G->self, fld::solid, 528298, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 528300, 0.0f);
	// setmodel(self,self.mdl);   // Show model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.ad_bodyonflr = ad_MON_ONFLR;   // Let Shadow Axe interact
	QSETI(G->self, fld::ad_bodyonflr, 528309, G->ad_MON_ONFLR);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1750
void ad_misc_deadbody_off ()
{
	QCPP_ENTERF(11185, 3);
	// if (self.ad_gibbed == ad_TRUE) return;
	if (E(G->self)->ad_gibbed == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;  // Hide entity
	QSETF(G->self, fld::ad_estate, 528316, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	QSETF(G->self, fld::solid, 528318, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 528320, 0.0f);
	// setmodel(self,"");    // Show model
	QBUILTIN(qb::setmodel, G->self, QSTR(53418, ""));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_bodyonflr = "";   // No Shadows Axe interaction
	QSETI(G->self, fld::ad_bodyonflr, 528329, QSTR(53418, ""));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1763
void ad_misc_deadbody_setup ()
{
	QCPP_ENTERF(11186, 22);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_MISCMODEL;
	QSETF(G->self, fld::ad_classtype, 528332, G->ad_CT_MISCMODEL);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 528334, G->ad_CT_PARTICLEEMIT);
	// self.oldorigin = self.origin;  // Store for later
	QSETV3(G->self, fld::oldorigin, 528337, E(G->self)->origin);
	// self.takedamage = ad_DAMAGE_NO;  // No projectile interaction
	QSETF(G->self, fld::takedamage, 528339, 0.0f);
	// self.deadflag = ad_DEAD_DEAD;   // Body is really dead!
	QSETF(G->self, fld::deadflag, 528341, G->VR_ATT_DAGGER_);
	// self.health = self.max_health = -1;
	QSETF(G->self, fld::max_health, 528343, -1.0f);
	QSETF(G->self, fld::health, 528345, -1.0f);
	// self.ad_blockudeath = ad_TRUE;   // Body is dead, no human death noise
	QSETF(G->self, fld::ad_blockudeath, 528347, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece!
	QSETF(G->self, fld::ad_gibbed, 528349, 0.0f);
	// if (self.angles_y < 0 || self.ideal_yaw > 0)
	t0 = QI(E(G->self)->angles.y < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->ideal_yaw > 0.0f;
	}
	if (QF(t0) || t1)
	{
		// self.angles_y = rint(random()*360);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->self, fld::angles_y, 528361, F(OFS_RETURN));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 528366, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_deadbody_on;
	QSETI(G->self, fld::ad_estate_on, 528368, G->ad_misc_deadbody_on);
	// self.ad_estate_off = ad_misc_deadbody_off;
	QSETI(G->self, fld::ad_estate_off, 528370, G->ad_misc_deadbody_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1788
void ad_misc_player ()
{
	QCPP_ENTERF(11187, 11);
	int t0;
	// self.mdl = "progs/player.mdl";    // Standard player model
	QSETI(G->self, fld::mdl, 528380, QSTR(55475, "progs/player.mdl"));
	// self.ad_headmdl = "progs/h_soldier.mdl";  // Ugly monster mug
	QSETI(G->self, fld::ad_headmdl, 528382, QSTR(58016, "progs/h_soldier.mdl"));
	// self.ad_gib1mdl = "progs/gib_soldfoot1.mdl"; // Upright foot
	QSETI(G->self, fld::ad_gib1mdl, 528384, QSTR(68436, "progs/gib_soldfoot1.mdl"));
	// self.ad_gib2mdl = "progs/gib_soldfoot2.mdl"; // Fallen down foot
	QSETI(G->self, fld::ad_gib2mdl, 528386, QSTR(68437, "progs/gib_soldfoot2.mdl"));
	// if (self.fixangle) {
	if (E(G->self)->fixangle != 0.0f)
	{
		// self.mdl = "progs/misc_player.mdl";  // Custom model
		QSETI(G->self, fld::mdl, 528391, QSTR(68438, "progs/misc_player.mdl"));
		// self.ad_gib3mdl = "progs/gib_5.mdl";  // Gib for precache
		QSETI(G->self, fld::ad_gib3mdl, 528393, QSTR(67315, "progs/gib_5.mdl"));
		// if (self.spawnflags & 2) self.frame = 1;
		if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528399, 1.0f);
			// else if (self.spawnflags & 4) self.frame = 2;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528406, 2.0f);
			// else if (self.spawnflags & 8) self.frame = 3;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528413, 3.0f);
			// else if (self.spawnflags & 16) self.frame = 4;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528420, 4.0f);
			// else if (self.spawnflags & 32) self.frame = 5;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)32.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528427, 5.0f);
			// else self.frame = 0;
		}
		else
		{
			QSETF(G->self, fld::frame, 528430, 0.0f);
			// else {
			// self.mdl = "progs/player.mdl";   // Standard player model
		}
	}
	else
	{
		QSETI(G->self, fld::mdl, 528433, QSTR(55475, "progs/player.mdl"));
		// self.ad_gib3mdl = "progs/w_soldiergun.mdl";// Unique weapon
		QSETI(G->self, fld::ad_gib3mdl, 528435, QSTR(68439, "progs/w_soldiergun.mdl"));
		// self.ad_gib3sound = ad_GIB_IMPACT_WOOD;
		QSETF(G->self, fld::ad_gib3sound, 528437, G->VR_MELEE_JUMP_);
		// if (self.spawnflags & 1) self.frame = 49;
		if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528443, 49.0f);
			// else if (self.spawnflags & 2) self.frame = 60;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528450, 60.0f);
			// else if (self.spawnflags & 4) self.frame = 69;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528457, 69.0f);
			// else if (self.spawnflags & 8) self.frame = 84;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528464, 84.0f);
			// else if (self.spawnflags & 16) self.frame = 93;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528471, 93.0f);
			// else if (self.spawnflags & 32) self.frame = 102;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)32.0f) != 0.0f)
		{
			QSETF(G->self, fld::frame, 528478, 102.0f);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 528493, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox();
	// if (self.ad_exactskin < 0) self.ad_exactskin = rint(0.5 + random()*7);
	if (E(G->self)->ad_exactskin < 0.0f)
	{
		t0 = QI(qbi::random() * 7.0f);
		F(OFS_RETURN) = qbi::rint(0.5f + QF(t0));
		QSETF(G->self, fld::ad_exactskin, 528503, F(OFS_RETURN));
	}
	// if (self.ad_exactskin > 7) self.ad_exactskin = 7;
	if (E(G->self)->ad_exactskin > 7.0f)
	{
		QSETF(G->self, fld::ad_exactskin, 528508, 7.0f);
	}
	// self.skin = self.ad_exactskin;
	QSETF(G->self, fld::skin, 528511, E(G->self)->ad_exactskin);
	// ad_misc_deadbody_setup();
	qc::ad_misc_deadbody_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1842
void ad_misc_demon ()
{
	QCPP_ENTERF(11188, 16);
	int t0;
	// self.mdl = "progs/mon_demon.mdl";
	QSETI(G->self, fld::mdl, 528515, QSTR(68440, "progs/mon_demon.mdl"));
	// self.ad_headmdl = "progs/h_demon.mdl";
	QSETI(G->self, fld::ad_headmdl, 528517, QSTR(53701, "progs/h_demon.mdl"));
	// self.ad_gib1mdl = "progs/gib_dmleg1.mdl";  // Left leg
	QSETI(G->self, fld::ad_gib1mdl, 528519, QSTR(68441, "progs/gib_dmleg1.mdl"));
	// self.ad_gib2mdl = "progs/gib_dmleg2.mdl";  // Right leg
	QSETI(G->self, fld::ad_gib2mdl, 528521, QSTR(68442, "progs/gib_dmleg2.mdl"));
	// self.ad_gib3mdl = "progs/gib_dmtail.mdl";  // Tail
	QSETI(G->self, fld::ad_gib3mdl, 528523, QSTR(68443, "progs/gib_dmtail.mdl"));
	// self.ad_gib4mdl = "progs/gib_dmclaw1.mdl";  // Claw 1
	QSETI(G->self, fld::ad_gib4mdl, 528525, QSTR(68444, "progs/gib_dmclaw1.mdl"));
	// self.ad_gib5mdl = "progs/gib_dmclaw2.mdl";  // Claw 2
	QSETI(G->self, fld::ad_gib5mdl, 528527, QSTR(68445, "progs/gib_dmclaw2.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib4mdl);  // Always precache extra models
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib4mdl));
	// precache_model (self.ad_gib5mdl);  // regardless if picked or not
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib5mdl));
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETI(G->self, fld::ad_gib1mdl, 528547, E(G->self)->ad_gib4mdl);
	}
	// if (random() < 0.5) self.ad_gib2mdl = self.ad_gib5mdl;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETI(G->self, fld::ad_gib2mdl, 528553, E(G->self)->ad_gib5mdl);
	}
	// self.ad_gib4mdl = ""; self.ad_gib5mdl = "";
	QSETI(G->self, fld::ad_gib4mdl, 528555, QSTR(53418, ""));
	QSETI(G->self, fld::ad_gib5mdl, 528557, QSTR(53418, ""));
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 528562, G->AID_PLASMA_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox();
	// if (self.frame < 0) self.frame = 0;
	if (E(G->self)->frame < 0.0f)
	{
		QSETF(G->self, fld::frame, 528568, 0.0f);
	}
	// if (self.frame == 0) self.frame = 53;
	if (E(G->self)->frame == 0.0f)
	{
		QSETF(G->self, fld::frame, 528573, 53.0f);
	}
	// if (self.ad_exactskin < 0) {
	if (E(G->self)->ad_exactskin < 0.0f)
	{
		// if (random() < 0.5) self.ad_exactskin = 0;
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			QSETF(G->self, fld::ad_exactskin, 528581, 0.0f);
			// else self.ad_exactskin = 1;
		}
		else
		{
			QSETF(G->self, fld::ad_exactskin, 528584, 1.0f);
			// if (self.ad_exactskin > 1) self.ad_exactskin = 1;
		}
	}
	if (E(G->self)->ad_exactskin > 1.0f)
	{
		QSETF(G->self, fld::ad_exactskin, 528589, 1.0f);
	}
	// self.skin = self.ad_exactskin;
	QSETF(G->self, fld::skin, 528592, E(G->self)->ad_exactskin);
	// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = self.ad_exactskin;
	t0 = QI(E(G->self)->ad_exactskin);
	QSETF(G->self, fld::ad_gib3skin, 528595, QF(t0));
	QSETF(G->self, fld::ad_gib2skin, 528597, QF(t0));
	QSETF(G->self, fld::ad_gib1skin, 528599, QF(t0));
	// ad_misc_deadbody_setup();
	qc::ad_misc_deadbody_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1887
void ad_misc_dknight ()
{
	QCPP_ENTERF(11189, 12);
	int t0;
	// self.mdl = "progs/mon_dknight.mdl";   // New Hell Knight
	QSETI(G->self, fld::mdl, 528603, QSTR(68446, "progs/mon_dknight.mdl"));
	// self.ad_headmdl = "progs/h_dknight.mdl";
	QSETI(G->self, fld::ad_headmdl, 528605, QSTR(58015, "progs/h_dknight.mdl"));
	// self.ad_gib1mdl = "progs/w_dknightsword.mdl"; // Unique sword
	QSETI(G->self, fld::ad_gib1mdl, 528607, QSTR(68447, "progs/w_dknightsword.mdl"));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	QSETI(G->self, fld::ad_gib2mdl, 528609, QSTR(68448, "progs/gib_knfoot_l.mdl"));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	QSETI(G->self, fld::ad_gib3mdl, 528611, QSTR(68449, "progs/gib_knfoot_r.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 528623, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETI(G->self, fld::ad_gib2mdl, 528628, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETI(G->self, fld::ad_gib3mdl, 528633, G->ad_string_null);
	}
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 528638, G->AID_LAVA_NAILS_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox();
	// if (self.frame < 0) self.frame = 0;
	if (E(G->self)->frame < 0.0f)
	{
		QSETF(G->self, fld::frame, 528644, 0.0f);
	}
	// if (self.frame == 0) self.frame = 243;
	if (E(G->self)->frame == 0.0f)
	{
		QSETF(G->self, fld::frame, 528649, 243.0f);
	}
	// if (self.ad_exactskin > 0) self.skin = self.ad_exactskin;
	if (E(G->self)->ad_exactskin > 0.0f)
	{
		QSETF(G->self, fld::skin, 528655, E(G->self)->ad_exactskin);
	}
	// ad_misc_deadbody_setup();
	qc::ad_misc_deadbody_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:1938
void ad_misc_builtineffects_fire ()
{
	QCPP_ENTERF(11190, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.state = ad_STATE_OFF;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::state, 528663, G->VR_ATT_DAGGER_);
	}
	// if (self.state == ad_STATE_OFF) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, self.count);
	qc::WriteByte(G->cVR_OffHand, E(G->self)->count);
	// self.pos2 = self.origin;
	QSETV3(G->self, fld::pos2, 528676, E(G->self)->origin);
	// if (self.count == ad_TE_LIGHTNING1 || self.count == ad_TE_LIGHTNING2 ||
	t0 = E(G->self)->count == G->AID_LAVA_NAILS_;
	if (!QI(t0))
	{
		t1 = E(G->self)->count == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// self.count == ad_TE_LIGHTNING3) {
		t1 = E(G->self)->count == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// if (self.ad_movetarget.ad_bsporigin) self.pos1 = ad_bmodel_origin(self.ad_movetarget);
		if (E(E(G->self)->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_movetarget))));
			QSETV3(G->self, fld::pos1, 528695, QV(OFS_RETURN));
			// else self.pos1 = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E(E(G->self)->ad_movetarget)->origin;
			QSETV3(G->self, fld::pos1, 528700, v0);
			// self.pos2 = self.pos1 - self.origin;
		}
		QSETV3(G->self, fld::pos2, 528705, E(G->self)->pos1 - E(G->self)->origin);
		// self.t_width = vlen(self.pos2);
		F(OFS_RETURN) = qbi::vlen(E(G->self)->pos2);
		QSETF(G->self, fld::t_width, 528709, F(OFS_RETURN));
		// if (self.t_width > 30) self.t_length = floor(self.t_width / 30) * 30;
		if (E(G->self)->t_width > 30.0f)
		{
			t0 = qbi::floor(E(G->self)->t_width / 30.0f) * 30.0f;
			t1 = QF(QCPP_ADDRESS(G->self, fld::t_length, 528718));
			QCPP_STOREP(QI(t1), QI(t0));
			// else self.t_length = self.t_width;
		}
		else
		{
			t1 = QF(QCPP_ADDRESS(G->self, fld::t_length, 528722));
			QCPP_STOREP(QI(t1), QI(E(G->self)->t_width));
			// self.pos2 = normalize(self.pos2);
		}
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos2));
		QSETV3(G->self, fld::pos2, 528726, QV(OFS_RETURN));
		// self.pos2 = self.origin + (self.pos2 * self.t_length);
		v0 = E(G->self)->origin + (E(G->self)->pos2 * E(G->self)->t_length);
		QSETV3(G->self, fld::pos2, 528733, v0);
		// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity(G->cVR_OffHand, G->self);
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	}
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos2.x);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos2.y);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->pos2.z);
	// if (self.sounds != 4) {
	if (E(G->self)->sounds != 4.0f)
	{
		// if (self.count == ad_TE_TELEPORT) {
		if (E(G->self)->count == G->IID_WETSUIT_)
		{
			// self.lip = rint(random()*5);
			F(OFS_RETURN) = qbi::rint(qbi::random() * 5.0f);
			QSETF(G->self, fld::lip, 528768, F(OFS_RETURN));
			// if (self.lip == 0) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele1.wav", 1, ad_ATTN_NORM);
			switch (qcpp_case(E(G->self)->lip))
			{
			case 0:
				qc::sound(QI(QF(E(G->self)->ad_movetarget)), G->VR_ATT_DAGGER_, QSTR(56847, "misc/r_tele1.wav"), 1.0f, G->TRUE_);
				// else if (self.lip == 1) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele2.wav", 1, ad_ATTN_NORM);
				break;
			case 1:
				qc::sound(QI(QF(E(G->self)->ad_movetarget)), G->VR_ATT_DAGGER_, QSTR(56848, "misc/r_tele2.wav"), 1.0f, G->TRUE_);
				// else if (self.lip == 2) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele3.wav", 1, ad_ATTN_NORM);
				break;
			case 2:
				qc::sound(QI(QF(E(G->self)->ad_movetarget)), G->VR_ATT_DAGGER_, QSTR(56849, "misc/r_tele3.wav"), 1.0f, G->TRUE_);
				// else if (self.lip == 3) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele4.wav", 1, ad_ATTN_NORM);
				break;
			case 3:
				qc::sound(QI(QF(E(G->self)->ad_movetarget)), G->VR_ATT_DAGGER_, QSTR(53941, "misc/r_tele4.wav"), 1.0f, G->TRUE_);
				// else sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele5.wav", 1, ad_ATTN_NORM);
				break;
			default:
				qc::sound(QI(QF(E(G->self)->ad_movetarget)), G->VR_ATT_DAGGER_, QSTR(56850, "misc/r_tele5.wav"), 1.0f, G->TRUE_);
				// else if (self.count == ad_TE_LIGHTNING1 || self.count == ad_TE_LIGHTNING2 ||
				break;
			}
		}
		else
		{
			t0 = E(G->self)->count == G->AID_LAVA_NAILS_;
			if (!QI(t0))
			{
				t1 = E(G->self)->count == G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				// self.count == ad_TE_LIGHTNING3) {
				t1 = E(G->self)->count == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
			}
			if (t0 || t1)
			{
				// if (self.waitmin < time) {
				if (E(G->self)->waitmin < G->time)
				{
					// sound (self.ad_movetarget, ad_CHAN_WEAPON, "weapons/lhit.wav", 1, ad_ATTN_NORM);
					qc::sound(QI(QF(E(G->self)->ad_movetarget)), G->TRUE_, QSTR(57005, "weapons/lhit.wav"), 1.0f, G->TRUE_);
					// self.waitmin = time + 0.6;
					QSETF(G->self, fld::waitmin, 528838, G->time + 0.600000024f);
				}
				// else if (self.count == ad_TE_LAVASPLASH)
			}
			else if (E(G->self)->count == G->MOVETYPE_BOUNCE_)
			{
				// sound (self.ad_movetarget, ad_CHAN_BODY, "boss1/out1.wav", 1, ad_ATTN_NORM);
				qc::sound(QI(QF(E(G->self)->ad_movetarget)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(61915, "boss1/out1.wav"), 1.0f, G->TRUE_);
				// else if (self.count == ad_TE_EXPLOSION || self.count == ad_TE_TAREXPLOSION)
			}
			else
			{
				t0 = E(G->self)->count == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				if (!QI(t0))
				{
					t1 = E(G->self)->count == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
				}
				if (t0 || t1)
				{
					// sound(self.ad_movetarget, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
					qc::sound(QI(QF(E(G->self)->ad_movetarget)), G->TRUE_, G->ad_SOUND_REXP3, 1.0f, G->TRUE_);
				}
				// if (self.wait > 0) {
			}
		}
	}
	if (E(G->self)->wait > 0.0f)
	{
		// self.think = ad_misc_builtineffects_fire;
		QSETI(G->self, fld::think, 528867, G->ad_misc_builtineffects_fire);
		// self.nextthink = time + self.wait + random()*self.delay;
		t0 = G->time + E(G->self)->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->delay);
		QSETF(G->self, fld::nextthink, 528875, t0);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 528878, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2017
void ad_misc_builtineffects_use ()
{
	QCPP_ENTERF(11191, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) self.state = ad_STATE_ON;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::state, 528889, G->TRUE_);
		// else self.state = ad_STATE_OFF;
	}
	else
	{
		QSETF(G->self, fld::state, 528892, G->VR_ATT_DAGGER_);
		// ad_misc_builtineffects_fire();
	}
	qc::ad_misc_builtineffects_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2030
void ad_misc_builtineffects_reset ()
{
	QCPP_ENTERF(11192, 3);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 528896, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2036
void ad_misc_builtineffects_setup ()
{
	QCPP_ENTERF(11193, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.target != "") self.ad_movetarget = find(world, targetname, self.target);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::ad_movetarget, 528906, I(OFS_RETURN));
		// else self.ad_movetarget = self;
	}
	else
	{
		QSETI(G->self, fld::ad_movetarget, 528909, G->self);
		// if ((self.count == ad_TE_LIGHTNING1 || self.count == ad_TE_LIGHTNING2 ||
	}
	t0 = QI(E(G->self)->count == G->AID_LAVA_NAILS_);
	if (!t0)
	{
		t1 = E(G->self)->count == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// self.count == ad_TE_LIGHTNING3) && !self.ad_movetarget) {
		t1 = E(G->self)->count == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	t0 = QI(QF(t0) || t1);
	if (t0)
	{
		t1 = QCPP_ENOT(E(G->self)->ad_movetarget);
	}
	if (QF(t0) && t1)
	{
		// dprint("\b[MISC_EFFECTS]\b Missing target for lightning\n");
		QBUILTIN(qb::dprint, QSTR(68450, ".............. Missing target for lightning\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 528936, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_misc_builtineffects_use;
	QSETI(G->self, fld::ad_estate_use, 528938, G->ad_misc_builtineffects_use);
	// self.ad_estate_reset = ad_misc_builtineffects_reset;
	QSETI(G->self, fld::ad_estate_reset, 528940, G->ad_misc_builtineffects_reset);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 528942, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 528944, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2060
void ad_misc_builtineffects ()
{
	QCPP_ENTERF(11194, 3);
	float t0;
	// if (self.count == ad_TE_LAVASPLASH) precache_sound ("boss1/out1.wav");
	if (E(G->self)->count == G->MOVETYPE_BOUNCE_)
	{
		QBUILTIN(qb::precache_sound, QSTR(61915, "boss1/out1.wav"));
	}
	// self.ad_classtype = ad_CT_PARTICLEEMIT;
	QSETF(G->self, fld::ad_classtype, 528952, G->ad_CT_PARTICLEEMIT);
	// if (self.wait < 0) self.wait = 0;
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::wait, 528957, 0.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (E(G->self)->delay < 0.0f)
	{
		QSETF(G->self, fld::delay, 528962, 0.0f);
	}
	// if (!self.count) self.count = 0; // def=TE_SPIKE
	if (!QI(E(G->self)->count))
	{
		QSETF(G->self, fld::count, 528966, 0.0f);
	}
	// self.think = ad_misc_builtineffects_setup;
	QSETI(G->self, fld::think, 528968, G->ad_misc_builtineffects_setup);
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 528973, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2112
void ad_misc_corpse_die ()
{
	QCPP_ENTERF(11195, 18);
	// self.use = ad_SUB_Null;    // No triggers
	QSETI(G->self, fld::use, 528976, G->ad_SUB_Null);
	// self.ad_gibhealth = -1; self.health = -1; // Low damage velocity
	QSETF(G->self, fld::ad_gibhealth, 528978, -1.0f);
	QSETF(G->self, fld::health, 528980, -1.0f);
	// self.max_health = ad_MON_NOGIBVELOCITY; // low Z velocity
	QSETF(G->self, fld::max_health, 528982, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.enemy = self.ad_activate;   // Attacker direction
	QSETI(G->self, fld::enemy, 528985, E(G->self)->ad_activate);
	// self.deadflag = ad_DEAD_DEAD;   // Its dead jim!
	QSETF(G->self, fld::deadflag, 528987, G->VR_ATT_DAGGER_);
	// self.effects = 0;     // Remove effects on death
	QSETF(G->self, fld::effects, 528989, 0.0f);
	// if (self.target != "") ad_trigger_strs(self.target, self.ad_activate);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), QI(QF(E(G->self)->ad_activate)));
	}
	// ad_monster_ThrowGib();     // Throw gibs
	qc::ad_monster_ThrowGib();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2126
void ad_misc_corpse_pain (int, int, float)
{
	QCPP_ENTERF(11196, 3);
	// self.ad_pain_finished = -1;   // Quickly reset
	QSETF(G->self, fld::ad_pain_finished, 528999, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2132
void ad_misc_corpse_on ()
{
	QCPP_ENTERF(11197, 3);
	// if (self.ad_gibbed == ad_TRUE) return;
	if (E(G->self)->ad_gibbed == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_ON;   // Show entity
	QSETF(G->self, fld::ad_estate, 529006, G->TRUE_);
	// self.use = ad_SUB_Null;    // No more triggers
	QSETI(G->self, fld::use, 529008, G->ad_SUB_Null);
	// self.solid = ad_SOLID_BBOX;   // Interact with objects
	QSETF(G->self, fld::solid, 529010, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;  // Pretend to be a func mover
	QSETF(G->self, fld::movetype, 529012, 0.0f);
	// setmodel(self, self.mdl);   // Defined by corpse entity
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	QSETF(G->self, fld::takedamage, 529025, G->VR_ATT_DAGGER_);
	// self.ad_bodyonflr = ad_MON_ONFLR;   // Let Shadow Axe interact
	QSETI(G->self, fld::ad_bodyonflr, 529027, G->ad_MON_ONFLR);
	// self.velocity = '0 0 0';   // Make sure stationary
	QSETV3(G->self, fld::velocity, 529029, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;   // used to stop death re-triggering
	QSETF(G->self, fld::deadflag, 529031, 0.0f);
	// self.ad_th_pain = ad_misc_corpse_pain; // Reset pain timer
	QSETI(G->self, fld::ad_th_pain, 529033, G->ad_misc_corpse_pain);
	// self.ad_th_die = ad_misc_corpse_die;  // Custom death
	QSETI(G->self, fld::ad_th_die, 529035, G->ad_misc_corpse_die);
	// self.use = ad_misc_corpse_die;   // Trigger death
	QSETI(G->self, fld::use, 529037, G->ad_misc_corpse_die);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2157
void ad_misc_corpse_off ()
{
	QCPP_ENTERF(11198, 3);
	// if (self.ad_gibbed == ad_TRUE) return;
	if (E(G->self)->ad_gibbed == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;  // Hide entity
	QSETF(G->self, fld::ad_estate, 529044, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	QSETF(G->self, fld::solid, 529046, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 529048, 0.0f);
	// setmodel(self,"");    // Hide model
	QBUILTIN(qb::setmodel, G->self, QSTR(53418, ""));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_bodyonflr = "";   // No Shadows Axe interaction
	QSETI(G->self, fld::ad_bodyonflr, 529057, QSTR(53418, ""));
	// self.ad_th_die = ad_SUB_Null;   // No death
	QSETI(G->self, fld::ad_th_die, 529059, G->ad_SUB_Null);
	// self.use = ad_SUB_Null;   // No triggers
	QSETI(G->self, fld::use, 529061, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2173
void ad_misc_corpse_setup ()
{
	QCPP_ENTERF(11199, 3);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.ad_gib1mdl == "") self.ad_gib1mdl = "progs/gib_5.mdl";
	if (QCPP_SEQ(E(G->self)->ad_gib1mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::ad_gib1mdl, 529067, QSTR(67315, "progs/gib_5.mdl"));
	}
	// self.ad_gib2mdl = "progs/gib_2.mdl"; // Torso
	QSETI(G->self, fld::ad_gib2mdl, 529069, QSTR(67567, "progs/gib_2.mdl"));
	// self.ad_gib3mdl = "progs/gib_3.mdl"; // Large Slice
	QSETI(G->self, fld::ad_gib3mdl, 529071, QSTR(67316, "progs/gib_3.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_classtype = ad_CT_MISCMODEL;
	QSETF(G->self, fld::ad_classtype, 529081, G->ad_CT_MISCMODEL);
	// self.ad_classgroup = ad_CG_MISCENT;
	QSETF(G->self, fld::ad_classgroup, 529083, G->ad_CT_PARTICLEEMIT);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece!
	QSETF(G->self, fld::ad_gibbed, 529085, 0.0f);
	// self.ad_gibhealth = -1;    // Very easy gib number
	QSETF(G->self, fld::ad_gibhealth, 529087, -1.0f);
	// self.view_ofs = '0 0 -24';   // Standard setup
	QSETV3(G->self, fld::view_ofs, 529089, glm::vec3(0.0f, 0.0f, -24.0f));
	// self.ad_pain_flinch = 10;    // Always in pain
	QSETF(G->self, fld::ad_pain_flinch, 529091, 10.0f);
	// self.ad_nomonstercount = ad_TRUE;   // Don't include in initial total
	QSETF(G->self, fld::ad_nomonstercount, 529093, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // Body is dead, no human death noise
	QSETF(G->self, fld::ad_blockudeath, 529095, G->TRUE_);
	// if (self.health == 0) self.health = self.max_health = 60;
	if (E(G->self)->health == 0.0f)
	{
		QSETF(G->self, fld::max_health, 529100, 60.0f);
		QSETF(G->self, fld::health, 529102, 60.0f);
	}
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETI(G->self, fld::ad_gib2mdl, 529107, QSTR(53418, ""));
	}
	// if (self.angles_y < 0 || self.ideal_yaw > 0)
	t0 = QI(E(G->self)->angles.y < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->ideal_yaw > 0.0f;
	}
	if (QF(t0) || t1)
	{
		// self.angles_y = rint(random()*360);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->self, fld::angles_y, 529119, F(OFS_RETURN));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 529124, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_corpse_on;
	QSETI(G->self, fld::ad_estate_on, 529126, G->ad_misc_corpse_on);
	// self.ad_estate_off = ad_misc_corpse_off;
	QSETI(G->self, fld::ad_estate_off, 529128, G->ad_misc_corpse_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2211
void ad_corpse_crucified1 ()
{
	QCPP_ENTERF(11200, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // crucified
	QSETI(G->self, fld::mdl, 529138, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 9; self.skin = 7;
	QSETF(G->self, fld::frame, 529140, 9.0f);
	QSETF(G->self, fld::skin, 529142, 7.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529144, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 0';
		QSETV3(G->self, fld::ad_bbmins, 529150, glm::vec3(-8.0f, -8.0f, -40.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529152, glm::vec3(8.0f, 8.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2222
void ad_corpse_crucified2 ()
{
	QCPP_ENTERF(11201, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // crucified + headless
	QSETI(G->self, fld::mdl, 529156, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 10; self.skin = 8;
	QSETF(G->self, fld::frame, 529158, 10.0f);
	QSETF(G->self, fld::skin, 529160, 8.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 0';
		QSETV3(G->self, fld::ad_bbmins, 529166, glm::vec3(-8.0f, -8.0f, -40.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529168, glm::vec3(8.0f, 8.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2233
void ad_corpse_impaled_back1 ()
{
	QCPP_ENTERF(11202, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in back + clothed
	QSETI(G->self, fld::mdl, 529172, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 0; self.skin = 0;
	QSETF(G->self, fld::frame, 529174, 0.0f);
	QSETF(G->self, fld::skin, 529176, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529178, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -32'; self.ad_bbmaxs = '12 12 0';
		QSETV3(G->self, fld::ad_bbmins, 529184, glm::vec3(-12.0f, -12.0f, -32.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529186, glm::vec3(12.0f, 12.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2244
void ad_corpse_impaled_back2 ()
{
	QCPP_ENTERF(11203, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in back
	QSETI(G->self, fld::mdl, 529190, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 0; self.skin = 1;
	QSETF(G->self, fld::frame, 529192, 0.0f);
	QSETF(G->self, fld::skin, 529194, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529196, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -32'; self.ad_bbmaxs = '12 12 0';
		QSETV3(G->self, fld::ad_bbmins, 529202, glm::vec3(-12.0f, -12.0f, -32.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529204, glm::vec3(12.0f, 12.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2255
void ad_corpse_impaled_back3 ()
{
	QCPP_ENTERF(11204, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in back + eaten
	QSETI(G->self, fld::mdl, 529208, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 1; self.skin = 2;
	QSETF(G->self, fld::frame, 529210, 1.0f);
	QSETF(G->self, fld::skin, 529212, 2.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529214, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -24'; self.ad_bbmaxs = '12 12 0';
		QSETV3(G->self, fld::ad_bbmins, 529220, glm::vec3(-12.0f, -12.0f, -24.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529222, glm::vec3(12.0f, 12.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2267
void ad_corpse_impaled_front1 ()
{
	QCPP_ENTERF(11205, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in front + clothed
	QSETI(G->self, fld::mdl, 529226, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 2; self.skin = 0;
	QSETF(G->self, fld::frame, 529228, 2.0f);
	QSETF(G->self, fld::skin, 529230, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529232, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -16'; self.ad_bbmaxs = '12 12 16';
		QSETV3(G->self, fld::ad_bbmins, 529238, glm::vec3(-12.0f, -12.0f, -16.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529240, glm::vec3(12.0f, 12.0f, 16.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2278
void ad_corpse_impaled_front2 ()
{
	QCPP_ENTERF(11206, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in front
	QSETI(G->self, fld::mdl, 529244, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 2; self.skin = 1;
	QSETF(G->self, fld::frame, 529246, 2.0f);
	QSETF(G->self, fld::skin, 529248, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529250, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -16'; self.ad_bbmaxs = '12 12 16';
		QSETV3(G->self, fld::ad_bbmins, 529256, glm::vec3(-12.0f, -12.0f, -16.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529258, glm::vec3(12.0f, 12.0f, 16.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2289
void ad_corpse_impaled_front3 ()
{
	QCPP_ENTERF(11207, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in front + eaten
	QSETI(G->self, fld::mdl, 529262, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 3; self.skin = 3;
	QSETF(G->self, fld::frame, 529264, 3.0f);
	QSETF(G->self, fld::skin, 529266, 3.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -8'; self.ad_bbmaxs = '12 12 16';
		QSETV3(G->self, fld::ad_bbmins, 529272, glm::vec3(-12.0f, -12.0f, -8.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529274, glm::vec3(12.0f, 12.0f, 16.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2300
void ad_corpse_impaled_horizontal1 ()
{
	QCPP_ENTERF(11208, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled horizontal + clothed
	QSETI(G->self, fld::mdl, 529278, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 4; self.skin = 0;
	QSETF(G->self, fld::frame, 529280, 4.0f);
	QSETF(G->self, fld::skin, 529282, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529284, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 24';
		QSETV3(G->self, fld::ad_bbmins, 529290, glm::vec3(-8.0f, -8.0f, -40.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529292, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2311
void ad_corpse_impaled_horizontal2 ()
{
	QCPP_ENTERF(11209, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled horizontal
	QSETI(G->self, fld::mdl, 529296, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 4; self.skin = 1;
	QSETF(G->self, fld::frame, 529298, 4.0f);
	QSETF(G->self, fld::skin, 529300, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529302, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 24';
		QSETV3(G->self, fld::ad_bbmins, 529308, glm::vec3(-8.0f, -8.0f, -40.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529310, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2322
void ad_corpse_impaled_horizontal3 ()
{
	QCPP_ENTERF(11210, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled horizontal + nibbled
	QSETI(G->self, fld::mdl, 529314, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 5; self.skin = 4;
	QSETF(G->self, fld::frame, 529316, 5.0f);
	QSETF(G->self, fld::skin, 529318, 4.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 24';
		QSETV3(G->self, fld::ad_bbmins, 529324, glm::vec3(-8.0f, -8.0f, -40.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529326, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2332
void ad_corpse_impaled_horizontal4 ()
{
	QCPP_ENTERF(11211, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled horizontal + eaten
	QSETI(G->self, fld::mdl, 529330, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 6; self.skin = 5;
	QSETF(G->self, fld::frame, 529332, 6.0f);
	QSETF(G->self, fld::skin, 529334, 5.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -32'; self.ad_bbmaxs = '8 8 16';
		QSETV3(G->self, fld::ad_bbmins, 529340, glm::vec3(-8.0f, -8.0f, -32.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529342, glm::vec3(8.0f, 8.0f, 16.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2343
void ad_corpse_impaled_vertical1 ()
{
	QCPP_ENTERF(11212, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled vertical + clothed
	QSETI(G->self, fld::mdl, 529346, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 7; self.skin = 0;
	QSETF(G->self, fld::frame, 529348, 7.0f);
	QSETF(G->self, fld::skin, 529350, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529352, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -32'; self.ad_bbmaxs = '8 8 24';
		QSETV3(G->self, fld::ad_bbmins, 529358, glm::vec3(-8.0f, -8.0f, -32.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529360, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2354
void ad_corpse_impaled_vertical2 ()
{
	QCPP_ENTERF(11213, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled vertical
	QSETI(G->self, fld::mdl, 529364, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 7; self.skin = 1;
	QSETF(G->self, fld::frame, 529366, 7.0f);
	QSETF(G->self, fld::skin, 529368, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529370, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -32'; self.ad_bbmaxs = '8 8 24';
		QSETV3(G->self, fld::ad_bbmins, 529376, glm::vec3(-8.0f, -8.0f, -32.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529378, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2365
void ad_corpse_impaled_vertical3 ()
{
	QCPP_ENTERF(11214, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled vertical + eaten
	QSETI(G->self, fld::mdl, 529382, QSTR(68451, "progs/corpse_imp.mdl"));
	// self.frame = 8; self.skin = 6;
	QSETF(G->self, fld::frame, 529384, 8.0f);
	QSETF(G->self, fld::skin, 529386, 6.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -32'; self.ad_bbmaxs = '8 8 24';
		QSETV3(G->self, fld::ad_bbmins, 529392, glm::vec3(-8.0f, -8.0f, -32.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529394, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2380
void ad_corpse_lynched1 ()
{
	QCPP_ENTERF(11215, 10);
	int t0;
	// self.mdl = "progs/corpse_lynch.mdl"; // lynched + clothed
	QSETI(G->self, fld::mdl, 529398, QSTR(68464, "progs/corpse_lynch.mdl"));
	// self.frame = 0; self.skin = 0;
	QSETF(G->self, fld::frame, 529400, 0.0f);
	QSETF(G->self, fld::skin, 529402, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529404, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -96'; self.ad_bbmaxs = '8 8 -40';
		QSETV3(G->self, fld::ad_bbmins, 529410, glm::vec3(-8.0f, -8.0f, -96.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529412, glm::vec3(8.0f, 8.0f, -40.0f));
		// self.ad_gib_ofs = '0 0 -48';
		QSETV3(G->self, fld::ad_gib_ofs, 529414, glm::vec3(0.0f, 0.0f, -48.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2392
void ad_corpse_lynched2 ()
{
	QCPP_ENTERF(11216, 10);
	int t0;
	// self.mdl = "progs/corpse_lynch.mdl"; // lynched
	QSETI(G->self, fld::mdl, 529418, QSTR(68464, "progs/corpse_lynch.mdl"));
	// self.frame = 0; self.skin = 1;
	QSETF(G->self, fld::frame, 529420, 0.0f);
	QSETF(G->self, fld::skin, 529422, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529424, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -96'; self.ad_bbmaxs = '8 8 -40';
		QSETV3(G->self, fld::ad_bbmins, 529430, glm::vec3(-8.0f, -8.0f, -96.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529432, glm::vec3(8.0f, 8.0f, -40.0f));
		// self.ad_gib_ofs = '0 0 -48';
		QSETV3(G->self, fld::ad_gib_ofs, 529434, glm::vec3(0.0f, 0.0f, -48.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2404
void ad_corpse_lynched3 ()
{
	QCPP_ENTERF(11217, 10);
	int t0;
	// self.mdl = "progs/corpse_lynch.mdl"; // lynched + eaten
	QSETI(G->self, fld::mdl, 529438, QSTR(68464, "progs/corpse_lynch.mdl"));
	// self.frame = 1; self.skin = 2;
	QSETF(G->self, fld::frame, 529440, 1.0f);
	QSETF(G->self, fld::skin, 529442, 2.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529444, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -80'; self.ad_bbmaxs = '8 8 -40';
		QSETV3(G->self, fld::ad_bbmins, 529450, glm::vec3(-8.0f, -8.0f, -80.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529452, glm::vec3(8.0f, 8.0f, -40.0f));
		// self.ad_gib_ofs = '0 0 -48';
		QSETV3(G->self, fld::ad_gib_ofs, 529454, glm::vec3(0.0f, 0.0f, -48.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2421
void ad_corpse_flayed1 ()
{
	QCPP_ENTERF(11218, 10);
	int t0;
	// self.mdl = "progs/corpse_flay.mdl"; // flayed + clothed
	QSETI(G->self, fld::mdl, 529458, QSTR(68477, "progs/corpse_flay.mdl"));
	// self.frame = 0; self.skin = 0;
	QSETF(G->self, fld::frame, 529460, 0.0f);
	QSETF(G->self, fld::skin, 529462, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529464, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -80'; self.ad_bbmaxs = '8 8 -16';
		QSETV3(G->self, fld::ad_bbmins, 529470, glm::vec3(-8.0f, -8.0f, -80.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529472, glm::vec3(8.0f, 8.0f, -16.0f));
		// self.ad_gib_ofs = '0 0 -32';
		QSETV3(G->self, fld::ad_gib_ofs, 529474, glm::vec3(0.0f, 0.0f, -32.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2433
void ad_corpse_flayed2 ()
{
	QCPP_ENTERF(11219, 10);
	int t0;
	// self.mdl = "progs/corpse_flay.mdl"; // flayed
	QSETI(G->self, fld::mdl, 529478, QSTR(68477, "progs/corpse_flay.mdl"));
	// self.frame = 0; self.skin = 1;
	QSETF(G->self, fld::frame, 529480, 0.0f);
	QSETF(G->self, fld::skin, 529482, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529484, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -80'; self.ad_bbmaxs = '8 8 -16';
		QSETV3(G->self, fld::ad_bbmins, 529490, glm::vec3(-8.0f, -8.0f, -80.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529492, glm::vec3(8.0f, 8.0f, -16.0f));
		// self.ad_gib_ofs = '0 0 -32';
		QSETV3(G->self, fld::ad_gib_ofs, 529494, glm::vec3(0.0f, 0.0f, -32.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2445
void ad_corpse_flayed3 ()
{
	QCPP_ENTERF(11220, 8);
	int t0;
	// self.mdl = "progs/corpse_flay.mdl"; // flayed + eaten
	QSETI(G->self, fld::mdl, 529498, QSTR(68477, "progs/corpse_flay.mdl"));
	// self.frame = 2; self.skin = 2;
	QSETF(G->self, fld::frame, 529500, 2.0f);
	QSETF(G->self, fld::skin, 529502, 2.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -64'; self.ad_bbmaxs = '8 8 -16';
		QSETV3(G->self, fld::ad_bbmins, 529508, glm::vec3(-8.0f, -8.0f, -64.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529510, glm::vec3(8.0f, 8.0f, -16.0f));
		// self.ad_gib_ofs = '0 0 -32';
		QSETV3(G->self, fld::ad_gib_ofs, 529512, glm::vec3(0.0f, 0.0f, -32.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc.qc:2456
void ad_corpse_flayed4 ()
{
	QCPP_ENTERF(11221, 10);
	int t0;
	// self.mdl = "progs/corpse_flay.mdl"; // flayed + broken leg
	QSETI(G->self, fld::mdl, 529516, QSTR(68477, "progs/corpse_flay.mdl"));
	// self.frame = 1; self.skin = 1;
	QSETF(G->self, fld::frame, 529518, 1.0f);
	QSETF(G->self, fld::skin, 529520, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_gib1mdl, 529522, QSTR(53713, "progs/h_zombie.mdl"));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -80'; self.ad_bbmaxs = '8 8 -16';
		QSETV3(G->self, fld::ad_bbmins, 529528, glm::vec3(-8.0f, -8.0f, -80.0f));
		QSETV3(G->self, fld::ad_bbmaxs, 529530, glm::vec3(8.0f, 8.0f, -16.0f));
		// self.ad_gib_ofs = '0 0 -32';
		QSETV3(G->self, fld::ad_gib_ofs, 529532, glm::vec3(0.0f, 0.0f, -32.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_misc_ebox_0 ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_ebox_0 ();
	QCPP_DONEG();
}
void ad_misc_explod_delay ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_explod_delay ();
	QCPP_DONEG();
}
void ad_misc_explod_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_explod_fire ();
	QCPP_DONEG();
}
void ad_misc_explobox_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_explobox_use ();
	QCPP_DONEG();
}
void ad_misc_explobox_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_explobox_on ();
	QCPP_DONEG();
}
void ad_misc_explobox_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_explobox_off ();
	QCPP_DONEG();
}
void ad_misc_explobox_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_explobox_setup ();
	QCPP_DONEG();
}
void ad_misc_explobox ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_explobox ();
	QCPP_DONEG();
}
void ad_misc_explobox2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_explobox2 ();
	QCPP_DONEG();
}
void ad_func_explobox ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_explobox ();
	QCPP_DONEG();
}
void ad_barrel_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_barrel_explode ();
	QCPP_DONEG();
}
void ad_misc_lavaball_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_lavaball_reset ();
	QCPP_DONEG();
}
void ad_misc_lavaball_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_lavaball_touch ();
	QCPP_DONEG();
}
void ad_misc_lavaball_fly ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_lavaball_fly ();
	QCPP_DONEG();
}
void ad_misc_lavaball_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_lavaball_on ();
	QCPP_DONEG();
}
void ad_misc_fireball ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_fireball ();
	QCPP_DONEG();
}
void ad_misc_gibfountain_fly ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_gibfountain_fly ();
	QCPP_DONEG();
}
void ad_misc_gibfountain_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_gibfountain_on ();
	QCPP_DONEG();
}
void ad_misc_gibfountain ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_gibfountain ();
	QCPP_DONEG();
}
void ad_misc_bubble_remove ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_bubble_remove ();
	QCPP_DONEG();
}
void ad_misc_bubble_split ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_bubble_split ();
	QCPP_DONEG();
}
void ad_misc_bubble_bob ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_bubble_bob ();
	QCPP_DONEG();
}
void ad_misc_bubble_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_bubble_spawn ();
	QCPP_DONEG();
}
void ad_make_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::ad_make_bubbles ();
	QCPP_DONEG();
}
void ad_misc_bubble_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_bubble_on ();
	QCPP_DONEG();
}
void ad_air_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::ad_air_bubbles ();
	QCPP_DONEG();
}
void ad_misc_drip_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_drip_reset ();
	QCPP_DONEG();
}
void ad_s_splash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_splash1 ();
	QCPP_DONEG();
}
void ad_s_splash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_splash2 ();
	QCPP_DONEG();
}
void ad_s_splash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_splash3 ();
	QCPP_DONEG();
}
void ad_s_splash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_splash4 ();
	QCPP_DONEG();
}
void ad_s_splash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_splash5 ();
	QCPP_DONEG();
}
void ad_s_splash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_splash6 ();
	QCPP_DONEG();
}
void ad_misc_drip_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_drip_touch ();
	QCPP_DONEG();
}
void ad_misc_drip_water ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_drip_water ();
	QCPP_DONEG();
}
void ad_misc_drip_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_drip_spawn ();
	QCPP_DONEG();
}
void ad_misc_drip_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_drip_on ();
	QCPP_DONEG();
}
void ad_misc_drip ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_drip ();
	QCPP_DONEG();
}
void ad_fx_drip ()
{
	float *const qg = qcvm->globals;
	qc::ad_fx_drip ();
	QCPP_DONEG();
}
void ad_misc_smoke_model ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_smoke_model ();
	QCPP_DONEG();
}
void ad_misc_smoke_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_smoke_on ();
	QCPP_DONEG();
}
void ad_misc_smoke_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_smoke_off ();
	QCPP_DONEG();
}
void ad_misc_smoke_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_smoke_setup ();
	QCPP_DONEG();
}
void ad_misc_smoke ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_smoke ();
	QCPP_DONEG();
}
void ad_misc_sparks_fade1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_sparks_fade1 ();
	QCPP_DONEG();
}
void ad_misc_sparks_fade2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_sparks_fade2 ();
	QCPP_DONEG();
}
void ad_misc_sparks_fade3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_sparks_fade3 ();
	QCPP_DONEG();
}
void ad_misc_sparks_fade4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_sparks_fade4 ();
	QCPP_DONEG();
}
void ad_misc_spark_switchoff ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_spark_switchoff ();
	QCPP_DONEG();
}
void ad_misc_spark_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_spark_spawn ();
	QCPP_DONEG();
}
void ad_misc_spark_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_spark_on ();
	QCPP_DONEG();
}
void ad_misc_spark ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_spark ();
	QCPP_DONEG();
}
void ad_misc_shake_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_shake_think ();
	QCPP_DONEG();
}
void ad_misc_shake_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_shake_on ();
	QCPP_DONEG();
}
void ad_misc_shake ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_shake ();
	QCPP_DONEG();
}
void ad_info_screenshake ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_screenshake ();
	QCPP_DONEG();
}
void ad_misc_marshlight_move ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_marshlight_move ();
	QCPP_DONEG();
}
void ad_misc_marshlight_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_marshlight_spawn ();
	QCPP_DONEG();
}
void ad_misc_marshlight_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_marshlight_on ();
	QCPP_DONEG();
}
void ad_misc_marshlight_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_marshlight_off ();
	QCPP_DONEG();
}
void ad_misc_marshlight ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_marshlight ();
	QCPP_DONEG();
}
void ad_light_marsh ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_marsh ();
	QCPP_DONEG();
}
void ad_misc_deadbody_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_deadbody_on ();
	QCPP_DONEG();
}
void ad_misc_deadbody_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_deadbody_off ();
	QCPP_DONEG();
}
void ad_misc_deadbody_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_deadbody_setup ();
	QCPP_DONEG();
}
void ad_misc_player ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_player ();
	QCPP_DONEG();
}
void ad_misc_demon ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_demon ();
	QCPP_DONEG();
}
void ad_misc_dknight ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_dknight ();
	QCPP_DONEG();
}
void ad_misc_builtineffects_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_builtineffects_fire ();
	QCPP_DONEG();
}
void ad_misc_builtineffects_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_builtineffects_use ();
	QCPP_DONEG();
}
void ad_misc_builtineffects_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_builtineffects_reset ();
	QCPP_DONEG();
}
void ad_misc_builtineffects_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_builtineffects_setup ();
	QCPP_DONEG();
}
void ad_misc_builtineffects ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_builtineffects ();
	QCPP_DONEG();
}
void ad_misc_corpse_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_corpse_die ();
	QCPP_DONEG();
}
void ad_misc_corpse_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_corpse_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_misc_corpse_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_corpse_on ();
	QCPP_DONEG();
}
void ad_misc_corpse_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_corpse_off ();
	QCPP_DONEG();
}
void ad_misc_corpse_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_corpse_setup ();
	QCPP_DONEG();
}
void ad_corpse_crucified1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_crucified1 ();
	QCPP_DONEG();
}
void ad_corpse_crucified2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_crucified2 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_back1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_back1 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_back2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_back2 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_back3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_back3 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_front1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_front1 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_front2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_front2 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_front3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_front3 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_horizontal1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_horizontal1 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_horizontal2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_horizontal2 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_horizontal3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_horizontal3 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_horizontal4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_horizontal4 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_vertical1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_vertical1 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_vertical2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_vertical2 ();
	QCPP_DONEG();
}
void ad_corpse_impaled_vertical3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_impaled_vertical3 ();
	QCPP_DONEG();
}
void ad_corpse_lynched1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_lynched1 ();
	QCPP_DONEG();
}
void ad_corpse_lynched2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_lynched2 ();
	QCPP_DONEG();
}
void ad_corpse_lynched3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_lynched3 ();
	QCPP_DONEG();
}
void ad_corpse_flayed1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_flayed1 ();
	QCPP_DONEG();
}
void ad_corpse_flayed2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_flayed2 ();
	QCPP_DONEG();
}
void ad_corpse_flayed3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_flayed3 ();
	QCPP_DONEG();
}
void ad_corpse_flayed4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_corpse_flayed4 ();
	QCPP_DONEG();
}
} // namespace qct
