// ad_triggers.cpp -- the game code of QuakeC's ad/ad_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_triggers.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int deadflag = 61;
constexpr int ad_touchedvoid = 3239;
constexpr int dmg = 518;
constexpr int ad_dmgskill_x = 3233;
constexpr int ad_dmgskill_y = 3234;
constexpr int ad_dmgskill_z = 3235;
constexpr int mdl = 496;
constexpr int ad_bubble_count = 3050;
constexpr int waitmin = 537;
constexpr int count = 527;
constexpr int height = 536;
constexpr int oldorigin = 13;
constexpr int oldorigin_z = 15;
constexpr int t_width = 501;
constexpr int t_length = 500;
constexpr int yaw_speed = 86;
constexpr int touch = 42;
constexpr int lefty = 471;
constexpr int velocity_y = 17;
constexpr int velocity_x = 16;
constexpr int velocity_z = 18;
constexpr int nextthink = 46;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int frame = 30;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int think = 44;
constexpr int wait = 511;
constexpr int spawnflags = 89;
constexpr int sounds = 100;
constexpr int message = 99;
constexpr int ad_estate = 3338;
constexpr int ad_fly_sound = 3045;
constexpr int targetname = 91;
constexpr int goalentity = 88;
constexpr int state = 529;
constexpr int alpha = 662;
constexpr int pos1 = 530;
constexpr int ideal_yaw = 85;
constexpr int target = 90;
constexpr int pos2 = 533;
constexpr int ad_dest0 = 3052;
constexpr int ad_pos4 = 3078;
constexpr int dest1 = 505;
constexpr int ad_pos5 = 3081;
constexpr int angles_y = 20;
constexpr int fixangle = 69;
constexpr int teleport_time = 80;
constexpr int v_angle_y = 71;
constexpr int v_angle_z = 72;
constexpr int angles = 19;
constexpr int dest1_z = 507;
constexpr int ad_pos6 = 3084;
constexpr int ad_no_trackondeath = 3104;
constexpr int ad_pos3 = 3075;
constexpr int ad_telefxtimer = 3237;
constexpr int flags = 76;
constexpr int ad_attack_finished = 3034;
constexpr int noise = 101;
constexpr int speed = 470;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_waitmin3 = 3088;
constexpr int ad_wait2 = 3058;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int use = 43;
constexpr int ad_attachment = 3257;
constexpr int health = 48;
constexpr int armorvalue = 82;
constexpr int armortype = 81;
constexpr int ammo_shells = 54;
constexpr int ammo_cells = 57;
constexpr int ammo_rockets = 56;
constexpr int ammo_nails = 55;
constexpr int items = 58;
constexpr int ad_moditems = 3188;
constexpr int weapon = 50;
constexpr int ad_startspawn2 = 3199;
constexpr int map = 457;
constexpr int ad_estate_fire = 3343;
constexpr int ad_customkey = 3190;
constexpr int ad_angletarget = 3525;
constexpr int ad_bmodel_act = 3201;
constexpr int ad_entladder = 3287;
constexpr int ad_onladder = 3285;
constexpr int ad_distladder = 3292;
constexpr int ad_orgladder = 3289;
constexpr int finalangle = 524;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
constexpr int distance = 539;
constexpr int lip = 528;
constexpr int skin = 31;
constexpr int max_health = 79;
constexpr int ad_mega_health = 3195;
constexpr int ad_oldgravity = 3100;
constexpr int gravity = 2784;
constexpr int ad_pain_finished = 3035;
constexpr int enemy = 75;
constexpr int ad_attack_timer = 3424;
constexpr int delay = 512;
constexpr int ad_respawn_time = 3296;
constexpr int ad_respawn_trig = 3298;
constexpr int fog_density = 1964;
constexpr int ad_fog_colour_x = 3156;
constexpr int ad_fog_colour_y = 3157;
constexpr int ad_fog_colour_z = 3158;
constexpr int ad_skyfog_density = 3174;
constexpr int jump_flag = 491;
constexpr int ad_oldenemy = 3030;
constexpr int ad_movedir2 = 3072;
constexpr int ad_turretactive = 3479;
constexpr int ad_estate_disable = 3341;
constexpr int ad_target2 = 3220;
constexpr int healamount = 1085;
constexpr int ad_message2 = 3217;
constexpr int ad_estate_reset = 3344;
constexpr int ad_touchedliquid = 3240;
constexpr int ad_touchedsound = 3241;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int ltime = 7;
constexpr int ad_water_alpha = 3101;
constexpr int super_time = 485;
constexpr int ad_sound_emitter = 3262;
} // namespace fld
namespace qb
{
constexpr int precache_model = 19;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int precache_sound = 18;
constexpr int cvar = 38;
constexpr int bprint = 21;
constexpr int stof = 61;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_triggers.qc:57
float ad_trigger_check_body (int ad_body_ent, float ad_body_death)
{
	QCPP_ENTERF(10847, 4);
	float t0, t1;
	// if (ad_body_ent.flags & ad_FL_MONSTER && ad_body_ent.deadflag == ad_DEAD_DEAD) {
	t0 = (float)((int)E(ad_body_ent)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(ad_body_ent)->deadflag == G->VR_ATT_DAGGER_;
	}
	if (t0 && t1)
	{
		// ad_body_ent.deadflag = ad_body_death;
		QSETF(ad_body_ent, fld::deadflag, 510372, ad_body_death);
		// ad_body_ent.ad_touchedvoid = ad_TRUE;
		QSETF(ad_body_ent, fld::ad_touchedvoid, 510374, G->TRUE_);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_triggers.qc:70
void ad_trigger_dmgsetup (float ad_dmgdef)
{
	QCPP_ENTERF(10848, 3);
	float t0;
	// if (self.dmg < 0) self.dmg = 0;
	if (E(G->self)->dmg < 0.0f)
	{
		QSETF(G->self, fld::dmg, 510381, 0.0f);
		// else if (self.dmg == 0) self.dmg = ad_dmgdef;
	}
	else if (E(G->self)->dmg == 0.0f)
	{
		QSETF(G->self, fld::dmg, 510387, ad_dmgdef);
	}
	// if (self.ad_dmgskill_x < 0) self.ad_dmgskill_x = 0; // Skill 0
	if (E(G->self)->ad_dmgskill.x < 0.0f)
	{
		QSETF(G->self, fld::ad_dmgskill_x, 510392, 0.0f);
	}
	// if (self.ad_dmgskill_y < 0) self.ad_dmgskill_y = 0; // Skill 1
	if (E(G->self)->ad_dmgskill.y < 0.0f)
	{
		QSETF(G->self, fld::ad_dmgskill_y, 510397, 0.0f);
	}
	// if (self.ad_dmgskill_z < 0) self.ad_dmgskill_z = 0; // Skill 2+3
	if (E(G->self)->ad_dmgskill.z < 0.0f)
	{
		QSETF(G->self, fld::ad_dmgskill_z, 510402, 0.0f);
	}
	// if (ad_CheckZeroVector(self.ad_dmgskill)) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_dmgskill) != 0.0f;
	if (QI(t0))
	{
		// self.ad_dmgskill_x = self.ad_dmgskill_y = self.ad_dmgskill_z = self.dmg;
		t0 = E(G->self)->dmg;
		QSETF(G->self, fld::ad_dmgskill_z, 510409, t0);
		QSETF(G->self, fld::ad_dmgskill_y, 510411, t0);
		QSETF(G->self, fld::ad_dmgskill_x, 510413, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:88
float ad_trigger_dmgquery ()
{
	QCPP_ENTERF(10849, 2);
	// if (ad_skill == ad_SKILL_EASY) return self.ad_dmgskill_x;
	if (G->ad_skill == G->cVR_OffHand)
	{
		return QRET(E(G->self)->ad_dmgskill.x);
	}
	// else if (ad_skill == ad_SKILL_NORMAL) return self.ad_dmgskill_y;
	if (G->ad_skill == G->TRUE_)
	{
		return QRET(E(G->self)->ad_dmgskill.y);
	}
	// else return self.ad_dmgskill_z;
	return QRET(E(G->self)->ad_dmgskill.z);
}

// ad/ad_triggers.qc:100
void ad_trigger_setup_bubbles ()
{
	QCPP_ENTERF(10850, 3);
	// if (self.style == 1) self.mdl = "progs/s_bubble_grey.spr";
	switch (qcpp_case(E(G->self)->style))
	{
	case 1:
		QSETI(G->self, fld::mdl, 510429, QSTR(68275, "progs/s_bubble_grey.spr"));
		// else if (self.style == 2) self.mdl = "progs/s_bubble_brnd1.spr";
		break;
	case 2:
		QSETI(G->self, fld::mdl, 510435, QSTR(68276, "progs/s_bubble_brnd1.spr"));
		// else if (self.style == 4) self.mdl = "progs/s_bubble_grn1.spr";
		break;
	case 4:
		QSETI(G->self, fld::mdl, 510441, QSTR(68277, "progs/s_bubble_grn1.spr"));
		// else if (self.style == 5) self.mdl = "progs/s_bubble_red1.spr";
		break;
	case 5:
		QSETI(G->self, fld::mdl, 510447, QSTR(67470, "progs/s_bubble_red1.spr"));
		// else if (self.style == 6) self.mdl = "progs/s_bubble_brnd2.spr";
		break;
	case 6:
		QSETI(G->self, fld::mdl, 510453, QSTR(68278, "progs/s_bubble_brnd2.spr"));
		// else if (self.style == 7) self.mdl = "progs/s_bubble_pinkyel.spr";
		break;
	case 7:
		QSETI(G->self, fld::mdl, 510459, QSTR(68279, "progs/s_bubble_pinkyel.spr"));
		// else if (self.style == 8) self.mdl = "progs/s_bubble_brnl1.spr";
		break;
	case 8:
		QSETI(G->self, fld::mdl, 510465, QSTR(68280, "progs/s_bubble_brnl1.spr"));
		// else if (self.style == 9) self.mdl = "progs/s_bubble_purp1.spr";
		break;
	case 9:
		QSETI(G->self, fld::mdl, 510471, QSTR(68281, "progs/s_bubble_purp1.spr"));
		// else if (self.style == 10) self.mdl = "progs/s_bubble_purp2.spr";
		break;
	case 10:
		QSETI(G->self, fld::mdl, 510477, QSTR(68282, "progs/s_bubble_purp2.spr"));
		// else if (self.style == 11) self.mdl = "progs/s_bubble_brnl2.spr";
		break;
	case 11:
		QSETI(G->self, fld::mdl, 510483, QSTR(68283, "progs/s_bubble_brnl2.spr"));
		// else if (self.style == 12) self.mdl = "progs/s_bubble_grn2.spr";
		break;
	case 12:
		QSETI(G->self, fld::mdl, 510489, QSTR(68284, "progs/s_bubble_grn2.spr"));
		// else if (self.style == 13) self.mdl = "progs/s_bubble_yellow.spr";
		break;
	case 13:
		QSETI(G->self, fld::mdl, 510495, QSTR(68285, "progs/s_bubble_yellow.spr"));
		// else if (self.style == 14) self.mdl = "progs/s_bubble_blue2.spr";
		break;
	case 14:
		QSETI(G->self, fld::mdl, 510501, QSTR(68286, "progs/s_bubble_blue2.spr"));
		// else if (self.style == 15) self.mdl = "progs/s_bubble_red2.spr";
		break;
	case 15:
		QSETI(G->self, fld::mdl, 510507, QSTR(68287, "progs/s_bubble_red2.spr"));
		// else self.mdl = "progs/s_bubble_blue1.spr";
		break;
	default:
		QSETI(G->self, fld::mdl, 510510, QSTR(67469, "progs/s_bubble_blue1.spr"));
		// precache_model(self.mdl);
		break;
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.waitmin = self.ad_bubble_count = 0;  // Reset counters
	QSETF(G->self, fld::ad_bubble_count, 510514, 0.0f);
	QSETF(G->self, fld::waitmin, 510516, 0.0f);
	// if (!self.count) self.count = 5;   // max active bubbles
	if (!QI(E(G->self)->count))
	{
		QSETF(G->self, fld::count, 510520, 5.0f);
	}
	// if (!self.height) self.height = self.size_z;
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 510525, E(G->self)->size.z);
	}
	// if (self.height < 64) self.height = 64;  // min top of volume
	if (E(G->self)->height < 64.0f)
	{
		QSETF(G->self, fld::height, 510530, 64.0f);
	}
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 510534, QV(OFS_RETURN));
	// self.oldorigin_z = self.mins_z;
	QSETF(G->self, fld::oldorigin_z, 510537, E(G->self)->mins.z);
	// self.t_width = (self.size_x/2);
	QSETF(G->self, fld::t_width, 510541, E(G->self)->size.x / 2.0f);
	// self.t_length = (self.size_y/2);
	QSETF(G->self, fld::t_length, 510545, E(G->self)->size.y / 2.0f);
	// if (self.yaw_speed <= 0) self.yaw_speed = 0.5;
	if (E(G->self)->yaw_speed <= 0.0f)
	{
		QSETF(G->self, fld::yaw_speed, 510550, 0.5f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:136
void ad_trigger_remove_bubble ()
{
	QCPP_ENTERF(10851, 3);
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
	QSETI(G->self, fld::touch, 510561, G->ad_SUB_Null);
	// if (self.owner.ad_bubble_count > 0)
	if (E(E(G->self)->owner)->ad_bubble_count > 0.0f)
	{
		// self.owner.ad_bubble_count = self.owner.ad_bubble_count - 1;
		QSETF(E(G->self)->owner, fld::ad_bubble_count, 510571, E(E(G->self)->owner)->ad_bubble_count - 1.0f);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:148
void ad_trigger_update_bubble ()
{
	QCPP_ENTERF(10852, 5);
	float t0;
	int t1;
	// self.lefty = fabs(self.origin_z - self.owner.oldorigin_z);
	F(OFS_RETURN) = qbi::fabs(E(G->self)->origin.z - E(E(G->self)->owner)->oldorigin.z);
	QSETF(G->self, fld::lefty, 510581, F(OFS_RETURN));
	// if (self.lefty > self.owner.height) {
	if (E(G->self)->lefty > E(E(G->self)->owner)->height)
	{
		// ad_trigger_remove_bubble();
		qc::ad_trigger_remove_bubble();
		// };
		QCPP_LEAVE(); return;
	}
	// self.velocity_x = self.velocity_y = 0;
	QSETF(G->self, fld::velocity_y, 510590, 0.0f);
	QSETF(G->self, fld::velocity_x, 510592, 0.0f);
	// if (random() < 0.5) self.velocity_x = self.velocity_x + ad_crandom()*4;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		t0 = E(G->self)->velocity.x;
		t1 = QI(qc::ad_crandom() * 4.0f);
		t0 = t0 + QF(t1);
		QSETF(G->self, fld::velocity_x, 510601, t0);
		// else self.velocity_y = self.velocity_y + ad_crandom()*4;
	}
	else
	{
		t0 = E(G->self)->velocity.y;
		t1 = QI(qc::ad_crandom() * 4.0f);
		t0 = t0 + QF(t1);
		QSETF(G->self, fld::velocity_y, 510608, t0);
		// self.velocity_z = self.velocity_z + random();
	}
	t0 = E(G->self)->velocity.z;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::velocity_z, 510613, t0);
	// self.nextthink = time + 0.5 + random()*0.5;
	t0 = G->time + 0.5f;
	t1 = QI(qbi::random() * 0.5f);
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::nextthink, 510619, t0);
	// if (self.count < 15) self.count = self.count + 1;
	if (E(G->self)->count < 15.0f)
	{
		QSETF(G->self, fld::count, 510626, E(G->self)->count + 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_trigger_remove_bubble();
	qc::ad_trigger_remove_bubble();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:172
void ad_trigger_spawn_bubbles ()
{
	QCPP_ENTERF(10853, 4);
	float t0, t1;
	int ad_bubble;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(self.spawnflags & ad_TRIG_SPAWNBUBBLES) ) return;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bubble_count < self.count) {
	if (E(G->self)->ad_bubble_count < E(G->self)->count)
	{
		// self.ad_bubble_count = self.ad_bubble_count + 1;
		QSETF(G->self, fld::ad_bubble_count, 510646, E(G->self)->ad_bubble_count + 1.0f);
		// ad_bubble = spawn();
		ad_bubble = QBUILTINI(qb::spawn);
		// ad_bubble.owner = self;
		QSETI(ad_bubble, fld::owner, 510650, G->self);
		// ad_bubble.classname = "misc_bubble";
		QSETI(ad_bubble, fld::classname, 510652, QSTR(68288, "misc_bubble"));
		// ad_bubble.ad_classtype = ad_CT_BUBBLE;
		QSETF(ad_bubble, fld::ad_classtype, 510654, G->ad_CT_BUBBLE);
		// ad_bubble.ad_classgroup = ad_CG_TEMPENT;
		QSETF(ad_bubble, fld::ad_classgroup, 510656, G->ad_CG_TEMPENT);
		// ad_bubble.movetype = ad_MOVETYPE_NOCLIP;
		QSETF(ad_bubble, fld::movetype, 510658, G->FL_CLIENT_);
		// ad_bubble.solid = ad_SOLID_TRIGGER;
		QSETF(ad_bubble, fld::solid, 510660, G->TRUE_);
		// setmodel(ad_bubble, self.mdl);
		QBUILTIN(qb::setmodel, ad_bubble, QF(E(G->self)->mdl));
		// ad_bubble.frame = rint(random() * 3);  // Light/dark colours
		F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
		QSETF(ad_bubble, fld::frame, 510668, F(OFS_RETURN));
		// setsize (ad_bubble, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, ad_bubble, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_bubble.origin_x = self.oldorigin_x + ad_crandom()*self.t_width;
		t0 = E(G->self)->oldorigin.x;
		F(OFS_RETURN) = qc::ad_crandom();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->t_width);
		QSETF(ad_bubble, fld::origin_x, 510679, t0);
		// ad_bubble.origin_y = self.oldorigin_y + ad_crandom()*self.t_length;
		t0 = E(G->self)->oldorigin.y;
		F(OFS_RETURN) = qc::ad_crandom();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->t_length);
		QSETF(ad_bubble, fld::origin_y, 510686, t0);
		// ad_bubble.origin_z = self.oldorigin_z;
		QSETF(ad_bubble, fld::origin_z, 510689, E(G->self)->oldorigin.z);
		// setorigin(ad_bubble, ad_bubble.origin);
		QBUILTIN(qb::setorigin, ad_bubble, E(ad_bubble)->origin);
		// ad_bubble.velocity = ad_vecrand(0,5,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 5.0f, G->TRUE_));
		QSETV3(ad_bubble, fld::velocity_x, 510698, QV(OFS_RETURN));
		// ad_bubble.velocity_z = 10 + random()*15;
		t0 = qbi::random() * 15.0f;
		QSETF(ad_bubble, fld::velocity_z, 510703, 10.0f + t0);
		// ad_bubble.count = rint(random()*4);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
		QSETF(ad_bubble, fld::count, 510708, F(OFS_RETURN));
		// ad_bubble.nextthink = time + 0.5 + random()*0.5;
		t0 = G->time + 0.5f;
		t1 = qbi::random() * 0.5f;
		t0 = t0 + t1;
		QSETF(ad_bubble, fld::nextthink, 510714, t0);
		// ad_bubble.think = ad_trigger_update_bubble;
		QSETI(ad_bubble, fld::think, 510716, G->ad_trigger_update_bubble);
		// ad_bubble.touch = ad_trigger_remove_bubble;
		QSETI(ad_bubble, fld::touch, 510718, G->ad_trigger_remove_bubble);
	}
	// self.think = ad_trigger_spawn_bubbles;
	QSETI(G->self, fld::think, 510720, G->ad_trigger_spawn_bubbles);
	// self.nextthink = time + self.yaw_speed + random()*self.yaw_speed;
	t0 = G->time + E(G->self)->yaw_speed;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->yaw_speed);
	QSETF(G->self, fld::nextthink, 510728, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:234
void ad_trigger_multiple ()
{
	QCPP_ENTERF(10854, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_modver()) return; // Check mod version correct
	t0 = qc::ad_check_bmodel_modver() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// self.ad_classtype = ad_CT_TRIGMULTI;
	QSETF(G->self, fld::ad_classtype, 510744, G->ad_CT_TRIGMULTI);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 510746, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (!self.wait) self.wait = 0.2;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 510751, 0.200000003f);
	}
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:276
void ad_trigger_once ()
{
	QCPP_ENTERF(10855, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_modver()) return; // Check mod version correct
	t0 = qc::ad_check_bmodel_modver() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// self.ad_classtype = ad_CT_TRIGONCE;
	QSETF(G->self, fld::ad_classtype, 510768, G->ad_CT_TRIGONCE);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 510770, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// self.wait = -1;
	QSETF(G->self, fld::wait, 510773, -1.0f);
	// if (self.spawnflags & ad_TRIG_INVIEW) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 510781, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
		QSETF(G->self, fld::spawnflags, 510787, t0);
	}
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:320
void ad_trigger_secret ()
{
	QCPP_ENTERF(10856, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.sounds == 0) self.sounds = 1;
	if (E(G->self)->sounds == 0.0f)
	{
		QSETF(G->self, fld::sounds, 510802, 1.0f);
	}
	// ad_trigger_bmodel_sounds();    // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// self.ad_classtype = ad_CT_TRIGSECRET;
	QSETF(G->self, fld::ad_classtype, 510805, G->ad_CT_TRIGSECRET);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 510807, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// self.wait = -1;       // Trigger ONCE
	QSETF(G->self, fld::wait, 510810, -1.0f);
	// self.oldorigin = ad_bmodel_origin(self); // Save XYZ location
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 510814, QV(OFS_RETURN));
	// self.count = 1;  // Add 1 secret
	QSETF(G->self, fld::count, 510816, 1.0f);
	// total_secrets = total_secrets + self.count;
	G->total_secrets = G->total_secrets + E(G->self)->count;
	// if (!self.message) self.message = "You found a secret area!";
	if (QCPP_SNOT(E(G->self)->message))
	{
		QSETI(G->self, fld::message, 510823, QSTR(56848, "You found a secret area!"));
	}
	// if (self.spawnflags & ad_TRIG_SECRETNOMSG) self.message = "";
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETI(G->self, fld::message, 510829, QSTR(53425, ""));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 510835, t0);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:383
void ad_trigger_teleport_sound ()
{
	QCPP_ENTERF(10857, 2);
	// if (!self.owner) {
	if (!E(G->self)->owner)
	{
		// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.owner.ad_attack_finished > time) return;
	if (E(E(G->self)->owner)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 510854, G->time + 0.100000001f);
	// self.think = ad_trigger_teleport_sound;
	QSETI(G->self, fld::think, 510856, G->ad_trigger_teleport_sound);
	// if (self.owner.ad_estate != self.ad_estate) {
	if (E(E(G->self)->owner)->ad_estate != E(G->self)->ad_estate)
	{
		// self.ad_estate = self.owner.ad_estate;
		QSETF(G->self, fld::ad_estate, 510865, E(E(G->self)->owner)->ad_estate);
		// if (self.ad_estate & ad_ESTATE_BLOCK) {
		if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
		{
			// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
			// self.ad_fly_sound = ad_LARGE_TIMER;
			QSETF(G->self, fld::ad_fly_sound, 510877, G->ad_LARGE_TIMER);
			// else self.ad_fly_sound = 0;
		}
		else
		{
			QSETF(G->self, fld::ad_fly_sound, 510880, 0.0f);
			// if (self.ad_fly_sound < time ) {
		}
	}
	if (E(G->self)->ad_fly_sound < G->time)
	{
		// self.ad_fly_sound = time + self.owner.waitmin;
		QSETF(G->self, fld::ad_fly_sound, 510888, G->time + E(E(G->self)->owner)->waitmin);
		// sound (self, ad_CHAN_VOICE, self.owner.noise, self.owner.volume, ad_ATTN_STATIC);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->owner)->noise)), E(E(G->self)->owner)->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:438
void ad_trigger_teleport_use ()
{
	QCPP_ENTERF(10858, 3);
	int ad_teledest_ent;
	// if (other.ad_teledest > 0) {
	if (E(G->other)->ad_teledest > 0.0f)
	{
		// ad_teledest_ent = find (world, targetname, self.target);
		ad_teledest_ent = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// while(ad_teledest_ent) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_teledest_ent) break;
			// if (ad_teledest_ent.ad_teledest == other.ad_teledest) {
			if (E(ad_teledest_ent)->ad_teledest == E(G->other)->ad_teledest)
			{
				// self.goalentity = ad_teledest_ent;
				QSETI(G->self, fld::goalentity, 510912, ad_teledest_ent);
				// ad_teledest_ent = world;
				ad_teledest_ent = G->world;
				// else ad_teledest_ent = find(ad_teledest_ent, targetname, self.target);
				continue;
			}
			ad_teledest_ent = QBUILTINI(qb::find, ad_teledest_ent, fld::targetname, QF(E(G->self)->target));
		}
		// }
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 510928, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_DISABLE) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_OFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
	}
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 510946, G->time + 0.200000003f);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 510948, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:478
void ad_trigger_teleport_on ()
{
	QCPP_ENTERF(10859, 5);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 510951, G->TRUE_);
	// self.state = ad_STATE_ON;
	QSETF(G->self, fld::state, 510953, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:487
void ad_trigger_teleport_off ()
{
	QCPP_ENTERF(10860, 5);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 510956, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 510958, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:494
void ad_trigger_teleport_debug ()
{
	QCPP_ENTERF(10861, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;  // Entity state blocked
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_debuglvl < 1) return;    // Check for debug mode
	if (E(G->self)->ad_debuglvl < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.goalentity) return;    // Always need target
	if (!E(G->self)->goalentity)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.alpha) return;      // Alpha set already
	if (E(G->self)->alpha != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.alpha = self.ad_waitmin3;
	QSETF(G->self, fld::alpha, 510978, E(G->self)->ad_waitmin3);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (self.goalentity.ad_bsporigin) {
	if (E(E(G->self)->goalentity)->ad_bsporigin != 0.0f)
	{
		// self.goalentity.alpha = self.ad_waitmin3;
		QSETF(E(G->self)->goalentity, fld::alpha, 510993, E(G->self)->ad_waitmin3);
		// setmodel (self.goalentity, self.goalentity.mdl);
		QBUILTIN(qb::setmodel, QF(E(G->self)->goalentity), QF(E(E(G->self)->goalentity)->mdl));
		// setsize(self.goalentity, self.goalentity.ad_bbmins, self.goalentity.ad_bbmaxs);
		QBUILTIN(qb::setsize, QF(E(G->self)->goalentity), E(E(G->self)->goalentity)->ad_bbmins, E(E(G->self)->goalentity)->ad_bbmaxs);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:515
void ad_trigger_teleport_touch ()
{
	QCPP_ENTERF(10862, 4);
	float t0, t1;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;  // Entity off/disabled?
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return; // Trigger once?
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) return;  // Waiting for trigger?
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.goalentity) return;    // Always need target
	if (!E(G->self)->goalentity)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_TELEPLAYER && !(other.flags & ad_FL_CLIENT)) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1 || other.solid != ad_SOLID_SLIDEBOX) {
	t0 = E(G->other)->health < 1.0f;
	if (!QI(t0))
	{
		t1 = E(G->other)->solid != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// if (!(self.spawnflags & ad_TRIG_TELEPROJECTILE)) return;
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			QCPP_LEAVE(); return;
		}
		// if (!ad_CheckZeroVector(self.movedir)) {
	}
	t0 = qc::ad_CheckZeroVector(E(G->self)->movedir);
	if (!QI(t0))
	{
		// if (!other.health) self.pos1 = vectoangles(other.velocity);
		if (!QI(E(G->other)->health))
		{
			QBUILTIN(qb::vectoangles, E(G->other)->velocity);
			QSETV3(G->self, fld::pos1, 511051, QV(OFS_RETURN));
			// else self.pos1 = other.angles;
		}
		else
		{
			QSETV3(G->self, fld::pos1, 511055, E(G->other)->angles);
			// makevectors (self.pos1);
		}
		QBUILTIN(qb::makevectors, E(G->self)->pos1);
		// self.ideal_yaw = self.movedir * v_forward;
		QSETF(G->self, fld::ideal_yaw, 511061, qdot(E(G->self)->movedir, G->v_forward));
		// if (self.ideal_yaw < 0) return;
		if (E(G->self)->ideal_yaw < 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.goalentity.target != "") {
	}
	if (QI(QCPP_SNE(E(E(G->self)->goalentity)->target, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.goalentity.target, other); // Fire all targets
		qc::ad_trigger_strs(QI(QF(E(E(G->self)->goalentity)->target)), G->other);
		// if (self.ad_wait2 < 0) self.goalentity.target = "";// only work once
		if (E(G->self)->ad_wait2 < 0.0f)
		{
			QSETI(E(G->self)->goalentity, fld::target, 511079, QSTR(53425, ""));
		}
		// ad_SUB_UseTargets ();
	}
	qc::ad_SUB_UseTargets();
	// self.pos1 = other.origin;
	QSETV3(G->self, fld::pos1, 511083, E(G->other)->origin);
	// if (self.goalentity.ad_bsporigin) self.pos2 = self.goalentity.oldorigin;
	if (E(E(G->self)->goalentity)->ad_bsporigin != 0.0f)
	{
		v0 = E(E(G->self)->goalentity)->oldorigin;
		QSETV3(G->self, fld::pos2, 511091, v0);
		// else self.pos2 = self.goalentity.origin;
	}
	else
	{
		v0 = E(E(G->self)->goalentity)->origin;
		QSETV3(G->self, fld::pos2, 511096, v0);
		// self.ad_dest0 = ad_vectormod(other.angles);
	}
	QSETV(OFS_RETURN, qc::ad_vectormod(E(G->other)->angles));
	QSETV3(G->self, fld::ad_dest0, 511100, QV(OFS_RETURN));
	// if (self.spawnflags & ad_TRIG_TELEINSTANT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (!ad_CheckZeroVector(self.goalentity.mangle)) {
		t0 = qc::ad_CheckZeroVector(E(E(G->self)->goalentity)->mangle);
		if (!QI(t0))
		{
			// if (other.flags & ad_FL_CLIENT || other.flags & ad_FL_MONSTER) {
			t0 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
			t1 = t0 != 0.0f;
			if (!QI(t1))
			{
				t1 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
			}
			if (t0 || t1)
			{
				// self.ad_pos4 = self.oldorigin - self.pos1;
				QSETV3(G->self, fld::ad_pos4, 511122, E(G->self)->oldorigin - E(G->self)->pos1);
				// self.dest1 = ad_vectormod(self.goalentity.mangle);
				QSETV(OFS_RETURN, qc::ad_vectormod(E(E(G->self)->goalentity)->mangle));
				QSETV3(G->self, fld::dest1, 511127, QV(OFS_RETURN));
				// self.ad_pos5 = ad_mathlib_vectorotateZ(self.ad_pos4, self.dest1_y);
				QSETV(OFS_RETURN, qc::ad_mathlib_vectorotateZ(E(G->self)->ad_pos4, E(G->self)->dest1.y));
				QSETV3(G->self, fld::ad_pos5, 511132, QV(OFS_RETURN));
				// self.pos2 = self.pos2 - self.ad_pos5;
				QSETV3(G->self, fld::pos2, 511137, E(G->self)->pos2 - E(G->self)->ad_pos5);
				// other.angles_y = ad_anglemod(other.angles_y + self.dest1_y);
				F(OFS_RETURN) = qc::ad_anglemod(E(G->other)->angles.y + E(G->self)->dest1.y);
				QSETF(G->other, fld::angles_y, 511143, F(OFS_RETURN));
				// makevectors(other.angles);
				QBUILTIN(qb::makevectors, E(G->other)->angles);
				// self.t_length = vlen(other.velocity);
				F(OFS_RETURN) = qbi::vlen(E(G->other)->velocity);
				QSETF(G->self, fld::t_length, 511149, F(OFS_RETURN));
				// other.velocity = v_forward * self.t_length;
				v0 = G->v_forward * E(G->self)->t_length;
				QSETV3(G->other, fld::velocity_x, 511153, v0);
				// if (other.flags & ad_FL_CLIENT) {
				if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
				{
					// other.fixangle = 1;     // turn this way immediately
					QSETF(G->other, fld::fixangle, 511159, 1.0f);
					// other.teleport_time = time + 0.7; // Special state for engine
					QSETF(G->other, fld::teleport_time, 511162, G->time + 0.699999988f);
					// other.v_angle_y = other.angles_y;
					QSETF(G->other, fld::v_angle_y, 511165, E(G->other)->angles.y);
					// other.v_angle_z = 0;   // Stop any camera twisting
					QSETF(G->other, fld::v_angle_z, 511167, 0.0f);
					// other.angles = other.v_angle; // sync model/cam angles
					QSETV3(G->other, fld::angles, 511170, E(G->other)->v_angle);
				}
				// else {
				// self.ad_pos4 = self.oldorigin - self.pos1;
			}
			else
			{
				QSETV3(G->self, fld::ad_pos4, 511176, E(G->self)->oldorigin - E(G->self)->pos1);
				// self.dest1 = ad_vectormod(self.goalentity.mangle);
				QSETV(OFS_RETURN, qc::ad_vectormod(E(E(G->self)->goalentity)->mangle));
				QSETV3(G->self, fld::dest1, 511181, QV(OFS_RETURN));
				// self.dest1_z = 0;
				QSETF(G->self, fld::dest1_z, 511183, 0.0f);
				// self.ad_pos5 = ad_mathlib_vectorotateZ(self.ad_pos4, self.dest1_y);
				QSETV(OFS_RETURN, qc::ad_mathlib_vectorotateZ(E(G->self)->ad_pos4, E(G->self)->dest1.y));
				QSETV3(G->self, fld::ad_pos5, 511188, QV(OFS_RETURN));
				// self.ad_pos6 = ad_mathlib_vectorotateY(self.ad_pos5, self.dest1_x);
				QSETV(OFS_RETURN, qc::ad_mathlib_vectorotateY(E(G->self)->ad_pos5, E(G->self)->dest1.x));
				QSETV3(G->self, fld::ad_pos6, 511193, QV(OFS_RETURN));
				// self.pos2 = self.pos2 - self.ad_pos6;
				QSETV3(G->self, fld::pos2, 511198, E(G->self)->pos2 - E(G->self)->ad_pos6);
				// if (self.ad_telefixangle) other.angles = self.dest1;
				if (E(G->self)->ad_telefixangle != 0.0f)
				{
					QSETV3(G->other, fld::angles, 511204, E(G->self)->dest1);
					// else other.angles = ad_vectormod(other.angles + self.dest1);
				}
				else
				{
					QSETV(OFS_RETURN, qc::ad_vectormod(E(G->other)->angles + E(G->self)->dest1));
					QSETV3(G->other, fld::angles, 511211, QV(OFS_RETURN));
					// self.ad_pos5 = other.angles;
				}
				QSETV3(G->self, fld::ad_pos5, 511214, E(G->other)->angles);
				// if (self.dest1_x == 0) self.ad_pos5_x = -self.ad_pos5_x;
				if (E(G->self)->dest1.x == 0.0f)
				{
					QSETF(G->self, fld::ad_pos5, 511221, 0.0f - E(G->self)->ad_pos5.x);
				}
				// makevectors(self.ad_pos5);
				QBUILTIN(qb::makevectors, E(G->self)->ad_pos5);
				// self.t_length = vlen(other.velocity);
				F(OFS_RETURN) = qbi::vlen(E(G->other)->velocity);
				QSETF(G->self, fld::t_length, 511227, F(OFS_RETURN));
				// other.velocity = v_forward * self.t_length;
				v0 = G->v_forward * E(G->self)->t_length;
				QSETV3(G->other, fld::velocity_x, 511231, v0);
				// else {
				// self.ad_pos4 = self.oldorigin - self.pos1;
			}
		}
		else
		{
			QSETV3(G->self, fld::ad_pos4, 511237, E(G->self)->oldorigin - E(G->self)->pos1);
			// self.pos2 = self.pos2 - self.ad_pos4;
			QSETV3(G->self, fld::pos2, 511242, E(G->self)->pos2 - E(G->self)->ad_pos4);
			// else {
			// other.angles = ad_vectormod(self.goalentity.mangle);
		}
	}
	else
	{
		QSETV(OFS_RETURN, qc::ad_vectormod(E(E(G->self)->goalentity)->mangle));
		QSETV3(G->other, fld::angles, 511248, QV(OFS_RETURN));
		// makevectors(other.angles);
		QBUILTIN(qb::makevectors, E(G->other)->angles);
		// if (other.flags & ad_FL_CLIENT) {
		if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// other.fixangle = 1;     // turn this way immediately
			QSETF(G->other, fld::fixangle, 511256, 1.0f);
			// other.teleport_time = time + 0.7; // Special state for engine
			QSETF(G->other, fld::teleport_time, 511259, G->time + 0.699999988f);
			// other.velocity = v_forward * self.speed;
			v0 = G->v_forward * E(G->self)->speed;
			QSETV3(G->other, fld::velocity_x, 511263, v0);
			// else if (other.flags & ad_FL_MONSTER && vlen(other.velocity)!=0) {
		}
		else
		{
			t0 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = qbi::vlen(E(G->other)->velocity) != 0.0f;
			}
			if (t0 && t1)
			{
				// other.velocity = v_forward * self.speed;
				v0 = G->v_forward * E(G->self)->speed;
				QSETV3(G->other, fld::velocity_x, 511277, v0);
				// else if (self.spawnflags & ad_TRIG_TELEPROJECTILE) {
			}
			else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				// self.pos2 = self.pos2 - self.goalentity.view_ofs;
				v0 = E(G->self)->pos2 - E(E(G->self)->goalentity)->view_ofs;
				QSETV3(G->self, fld::pos2, 511288, v0);
				// if (!ad_CheckZeroVector(self.goalentity.movedir))
				t0 = qc::ad_CheckZeroVector(E(E(G->self)->goalentity)->movedir);
				if (!QI(t0))
				{
					// other.velocity = self.goalentity.movedir * self.speed;
					v0 = E(E(G->self)->goalentity)->movedir;
					v0 = v0 * E(G->self)->speed;
					QSETV3(G->other, fld::velocity_x, 511299, v0);
					// else other.velocity = v_forward * self.speed;
				}
				else
				{
					v0 = G->v_forward * E(G->self)->speed;
					QSETV3(G->other, fld::velocity_x, 511304, v0);
					// if (self.goalentity.mangle_x == 90 || self.goalentity.mangle_x == 270)
				}
				if (E(E(G->self)->goalentity)->mangle.x == 90.0f || E(E(G->self)->goalentity)->mangle.x == 270.0f)
				{
					// other.angles_x = -other.angles_x;
					QSETF(G->other, fld::angles, 511317, 0.0f - E(G->other)->angles.x);
				}
				// else if (!other.health) {
			}
			else if (!QI(E(G->other)->health))
			{
				// other.velocity = (v_forward * other.velocity_x) + (v_forward * other.velocity_y);
				v0 = G->v_forward * E(G->other)->velocity.x;
				v0 = v0 + (G->v_forward * E(G->other)->velocity.y);
				QSETV3(G->other, fld::velocity_x, 511327, v0);
			}
			// if (self.ad_debuglvl > 0) {
		}
	}
	if (E(G->self)->ad_debuglvl > 0.0f)
	{
		// ad_trigger_teleport_debug();
		qc::ad_trigger_teleport_debug();
		// if (self.ad_debuglvl == 1) {
		if (E(G->self)->ad_debuglvl == 1.0f)
		{
			// ad_spawn_marker(self.pos1, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->pos1, G->cVR_OffHand);
			// ad_spawn_marker(self.pos2, ad_SPNMARK_BLUE);
			qc::ad_spawn_marker(E(G->self)->pos2, G->TRUE_);
			// else if (self.ad_debuglvl >= 2) {
		}
		else if (E(G->self)->ad_debuglvl >= 2.0f)
		{
			// makevectors(self.ad_dest0);
			QBUILTIN(qb::makevectors, E(G->self)->ad_dest0);
			// self.ad_pos5 = -v_forward * 32;
			QSETV3(G->self, fld::ad_pos5, 511350, (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward) * 32.0f);
			// ad_spawn_arrow(self.pos1 + self.ad_pos5, self.ad_dest0, ad_SPNMARK_YELLOW);
			qc::ad_spawn_arrow(E(G->self)->pos1 + E(G->self)->ad_pos5, E(G->self)->ad_dest0, G->cVR_OffHand);
			// self.ad_pos6 = vectoangles(other.velocity);
			QBUILTIN(qb::vectoangles, E(G->other)->velocity);
			QSETV3(G->self, fld::ad_pos6, 511361, QV(OFS_RETURN));
			// ad_spawn_arrow(self.pos2, self.ad_pos6, ad_SPNMARK_YELLOW);
			qc::ad_spawn_arrow(E(G->self)->pos2, E(G->self)->ad_pos6, G->cVR_OffHand);
		}
		// if (self.ad_debuglvl > 2) {
		if (E(G->self)->ad_debuglvl > 2.0f)
		{
			// dprint("Org ("); dprint(vtos(self.ad_dest0));
			QBUILTIN(qb::dprint, QSTR(68289, "Org ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->ad_dest0));
			// dprint(") New ("); dprint(vtos(other.angles));
			QBUILTIN(qb::dprint, QSTR(68290, ") New ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->other)->angles));
			// dprint(") Dest ("); dprint(vtos(self.goalentity.mangle));
			QBUILTIN(qb::dprint, QSTR(68291, ") Dest ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(E(G->self)->goalentity)->mangle));
			// dprint(")\n");
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		}
		// if (self.spawnflags & ad_TRIG_TELEPROJECTILE && !other.health) {
	}
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(G->other)->health;
	}
	if (t0 && t1)
	{
		// other.owner = self;
		QSETI(G->other, fld::owner, 511399, G->self);
		// if (other.ad_classgroup == ad_CG_PROJROCKETS && !self.ad_no_trackondeath)
		t0 = E(G->other)->ad_classgroup == G->ad_PARTICLE_STYLE_SRING;
		if (QI(t0))
		{
			t1 = !E(G->self)->ad_no_trackondeath;
		}
		if (t0 && t1)
		{
			// other.ad_no_trackondeath = ad_NEGATIVE;
			QSETF(G->other, fld::ad_no_trackondeath, 511408, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		}
		// makevectors(other.angles);
	}
	QBUILTIN(qb::makevectors, E(G->other)->angles);
	// self.ad_pos3 = self.pos2 + (32 * v_forward);
	QSETV3(G->self, fld::ad_pos3, 511415, E(G->self)->pos2 + (32.0f * G->v_forward));
	// if (!(self.spawnflags & ad_TRIG_NOTELESOUNDFX) && self.ad_telefxtimer < time) {
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	if (QI(t0))
	{
		t1 = E(G->self)->ad_telefxtimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_telefxtimer = time + self.ad_waitmin2;
		QSETF(G->self, fld::ad_telefxtimer, 511427, G->time + E(G->self)->ad_waitmin2);
		// ad_spawn_tfog (self.pos1);
		qc::ad_spawn_tfog(E(G->self)->pos1);
		// ad_spawn_tfog (self.ad_pos3);
		qc::ad_spawn_tfog(E(G->self)->ad_pos3);
	}
	// ad_spawn_tdeath(self.pos2, other);
	qc::ad_spawn_tdeath(E(G->self)->pos2, G->other);
	// other.origin = self.pos2;
	QSETV3(G->other, fld::origin_x, 511437, E(G->self)->pos2);
	// setorigin (other, other.origin);
	QBUILTIN(qb::setorigin, G->other, E(G->other)->origin);
	// other.flags = other.flags - (other.flags & ad_FL_ONGROUND);
	t0 = E(G->other)->flags - (float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->other, fld::flags, 511446, t0);
	// self.dmg = ad_trigger_dmgquery();
	F(OFS_RETURN) = qc::ad_trigger_dmgquery();
	QSETF(G->self, fld::dmg, 511449, F(OFS_RETURN));
	// if (self.dmg > 0) ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	if (E(G->self)->dmg > 0.0f)
	{
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
	}
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 511463, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:819
void ad_trigger_teleport_setup ()
{
	QCPP_ENTERF(10863, 4);
	// self.goalentity = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::goalentity, 511472, I(OFS_RETURN));
	// if (!self.goalentity) {
	if (!E(G->self)->goalentity)
	{
		// dprint("\b[TRIG_TELEPORT]\b Cannot find target\n");
		QBUILTIN(qb::dprint, QSTR(68292, "............... Cannot find target\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_TELEINSTANT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.goalentity.ad_classtype != ad_CT_MISCTELINSTANT) {
		if (E(E(G->self)->goalentity)->ad_classtype != G->ad_CT_MISCTELINSTANT)
		{
			// dprint("\b[TRIG_TELEPORT]\b Wrong Entity (");
			QBUILTIN(qb::dprint, QSTR(68293, "............... Wrong Entity ("));
			// dprint(self.goalentity.classname); dprint(")\n");
			QBUILTIN(qb::dprint, QF(E(E(G->self)->goalentity)->classname));
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		}
		// else {
		// if (self.goalentity.ad_classtype != ad_CT_MISCTELEPORT) {
	}
	else if (E(E(G->self)->goalentity)->ad_classtype != G->ad_CT_MISCTELEPORT)
	{
		// dprint("\b[TRIG_TELEPORT]\b Wrong Entity (");
		QBUILTIN(qb::dprint, QSTR(68293, "............... Wrong Entity ("));
		// dprint(self.goalentity.classname); dprint(")\n");
		QBUILTIN(qb::dprint, QF(E(E(G->self)->goalentity)->classname));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
	}
	// ad_trigger_teleport_debug();
	qc::ad_trigger_teleport_debug();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:853
void ad_trigger_teleport ()
{
	QCPP_ENTERF(10864, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGTELEPORT;
	QSETF(G->self, fld::ad_classtype, 511523, G->ad_CT_TRIGTELEPORT);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 511525, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 511530, QV(OFS_RETURN));
	// if (self.noise == "") self.noise = "ambience/hum1.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 511535, QSTR(56864, "ambience/hum1.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// ad_trigger_bmodel_volume(0.5);
	qc::ad_trigger_bmodel_volume(0.5f);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_TELEPORT]\b Missing target\n");
		QBUILTIN(qb::dprint, QSTR(68294, "............... Missing target\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 511555, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// if (self.speed <= 0) self.speed = 300;
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 511560, 300.0f);
	}
	// if (self.ad_waitmin2 <= 0) self.ad_waitmin2 = 0.2;
	if (E(G->self)->ad_waitmin2 <= 0.0f)
	{
		QSETF(G->self, fld::ad_waitmin2, 511565, 0.200000003f);
	}
	// if (self.ad_waitmin3 <= 0) self.ad_waitmin3 = 0.75;
	if (E(G->self)->ad_waitmin3 <= 0.0f)
	{
		QSETF(G->self, fld::ad_waitmin3, 511570, 0.75f);
	}
	// if (self.ad_wait2 <= 0) self.ad_wait2 = -1;
	if (E(G->self)->ad_wait2 <= 0.0f)
	{
		QSETF(G->self, fld::ad_wait2, 511575, -1.0f);
	}
	// if (self.waitmin <= 0.1) self.waitmin = 3.622;
	if (E(G->self)->waitmin <= 0.100000001f)
	{
		QSETF(G->self, fld::waitmin, 511580, 3.62199998f);
	}
	// ad_trigger_dmgsetup(0);
	qc::ad_trigger_dmgsetup(0.0f);
	// self.touch = ad_trigger_teleport_touch;
	QSETI(G->self, fld::touch, 511584, G->ad_trigger_teleport_touch);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 511586, G->TRUE_);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.ad_estate_on = ad_trigger_teleport_on;
	QSETI(G->self, fld::ad_estate_on, 511592, G->ad_trigger_teleport_on);
	// self.ad_estate_off = ad_trigger_teleport_off;
	QSETI(G->self, fld::ad_estate_off, 511594, G->ad_trigger_teleport_off);
	// self.ad_estate_use = ad_trigger_teleport_use;
	QSETI(G->self, fld::ad_estate_use, 511596, G->ad_trigger_teleport_use);
	// self.use = ad_entity_state_use;
	QSETI(G->self, fld::use, 511598, G->ad_entity_state_use);
	// if (self.spawnflags & ad_TRIG_TELEALWAYSON) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// else if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// else if (self.targetname != "") self.ad_estate_off();
	}
	else if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QCALLD(E(G->self)->ad_estate_off);
		// else self.ad_estate_on();
	}
	else
	{
		QCALLD(E(G->self)->ad_estate_on);
		// if ( !(self.spawnflags & ad_TRIG_TELESILENT) ) {
	}
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 511626, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 511629, G->self);
		// self.ad_attachment.ad_estate = -1;
		QSETF(E(G->self)->ad_attachment, fld::ad_estate, 511632, -1.0f);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 511635, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 511638, 0.0f);
		// setorigin(self.ad_attachment, self.oldorigin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->oldorigin);
		// self.ad_attachment.nextthink = time + 1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 511645, G->time + 1.0f);
		// self.ad_attachment.think = ad_trigger_teleport_sound;
		QSETI(E(G->self)->ad_attachment, fld::think, 511648, G->ad_trigger_teleport_sound);
	}
	// self.think = ad_trigger_teleport_setup;
	QSETI(G->self, fld::think, 511650, G->ad_trigger_teleport_setup);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 511653, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:951
void ad_trigger_changelevel_finish ()
{
	QCPP_ENTERF(10865, 3);
	// ad_intermission_running = 1;
	G->ad_intermission_running = 1.0f;
	// if (deathmatch) ad_intermission_exittime = time + 5;
	if (G->deathmatch != 0.0f)
	{
		G->ad_intermission_exittime = G->time + 5.0f;
		// else ad_intermission_exittime = time + 2;
	}
	else
	{
		G->ad_intermission_exittime = G->time + 2.0f;
		// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);  // Update CD track
	}
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte (ad_MSG_ALL, ad_SVC_UPDATESTAT); // Update stats, total kills etc
	qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte (ad_MSG_ALL, ad_SVC_UPDATESTAT); // Update twice?
	qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_StartIntermissionCamera();    // Setup intermission camera(s)
	qc::ad_StartIntermissionCamera();
	// WriteByte (ad_MSG_ALL, ad_SVC_INTERMISSION); // Start intermission (lock movement)
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_NAILGUN_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:967
void ad_trigger_changelevel_fire ()
{
	QCPP_ENTERF(10866, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(self.ad_bmodel_act.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if ( self.ad_bmodel_act.health < 1 ) return;
	if (E(E(G->self)->ad_bmodel_act)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 511690, G->ad_LARGE_TIMER);
	// ad_ResetPowerSystem(self.ad_bmodel_act,0,ad_FALSE);
	qc::ad_ResetPowerSystem(QI(QF(E(G->self)->ad_bmodel_act)), 0.0f, G->cVR_OffHand);
	// ad_ResetDebuffSystem(self.ad_bmodel_act);
	qc::ad_ResetDebuffSystem(QI(QF(E(G->self)->ad_bmodel_act)));
	// if (!ad_CheckZeroVector(self.ad_mapvar_update))
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_mapvar_update);
	if (!QI(t0))
	{
		// ad_mapvar_range(self.ad_mapvar_update);
		qc::ad_mapvar_range(E(G->self)->ad_mapvar_update);
	}
	// ad_rnd_ResetRandomSeed(ad_RND_NORESETCHLVL);
	qc::ad_rnd_ResetRandomSeed(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// if (self.spawnflags & ad_TRIG_CMAPRESETINV) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// dprint("\b[CHANGELVL]\b Resetting client inventory!\n");
		QBUILTIN(qb::dprint, QSTR(68296, "........... Resetting client inventory!\n"));
		// self.ad_bmodel_act.health = ad_HEAL_PLAYMAX;
		QSETF(E(G->self)->ad_bmodel_act, fld::health, 511713, G->VR_SHOVE_MINSPEED_);
		// self.ad_bmodel_act.armortype = self.ad_bmodel_act.armorvalue = 0;
		t0 = QF(E(G->self)->ad_bmodel_act);
		QSETF(E(G->self)->ad_bmodel_act, fld::armorvalue, 511717, 0.0f);
		QSETF(QI(t0), fld::armortype, 511719, 0.0f);
		// self.ad_bmodel_act.ammo_shells = ad_DEF_SHELLS;
		QSETF(E(G->self)->ad_bmodel_act, fld::ammo_shells, 511722, G->IID_ROCKETS_);
		// self.ad_bmodel_act.ammo_nails = self.ad_bmodel_act.ammo_rockets = self.ad_bmodel_act.ammo_cells = 0;
		t0 = QF(E(G->self)->ad_bmodel_act);
		t1 = E(G->self)->ad_bmodel_act;
		QSETF(E(G->self)->ad_bmodel_act, fld::ammo_cells, 511727, 0.0f);
		QSETF(t1, fld::ammo_rockets, 511729, 0.0f);
		QSETF(QI(t0), fld::ammo_nails, 511731, 0.0f);
		// self.ad_bmodel_act.items = ad_IT_SHOTGUN | ad_IT_AXE;
		QSETF(E(G->self)->ad_bmodel_act, fld::items, 511734, 4097.0f);
		// self.ad_bmodel_act.ad_moditems = 0;
		QSETF(E(G->self)->ad_bmodel_act, fld::ad_moditems, 511737, 0.0f);
		// self.ad_bmodel_act.weapon = ad_IT_SHOTGUN;
		t1 = QCPP_ADDRESS(E(G->self)->ad_bmodel_act, fld::weapon, 511740);
		QCPP_STOREP(t1, QI(G->TRUE_));
	}
	// if ((cvar("noexit") == 1) || ((cvar("noexit") == 2) && (mapname != "start"))) {
	t0 = QBUILTINF(qb::cvar, QSTR(51095, "noexit")) == 1.0f;
	if (!QI(t0))
	{
		t1 = QI(QBUILTINF(qb::cvar, QSTR(51095, "noexit")) == 2.0f);
		t1 = QI(QF(t1) && QCPP_SNE(G->mapname, QSTR(54065, "start")));
	}
	if (t0 || QF(t1))
	{
		// ad_T_Damage (self.ad_bmodel_act, self, self, ad_MEGADEATH, ad_NOARMOR); return;
		qc::ad_T_Damage(QI(QF(E(G->self)->ad_bmodel_act)), G->self, G->self, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
		QCPP_LEAVE(); return;
	}
	// if (coop || deathmatch) {
	if (G->coop || G->deathmatch)
	{
		// bprint (self.ad_bmodel_act.netname);
		QBUILTIN(qb::bprint, QF(E(E(G->self)->ad_bmodel_act)->netname));
		// bprint (" exited the level\n");
		QBUILTIN(qb::bprint, QSTR(56531, " exited the level\n"));
	}
	// if (self.ad_startspawn2 < 1 && self.ad_startspawn2 > 7) self.ad_startspawn2 = 0;
	t0 = E(G->self)->ad_startspawn2 < 1.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_startspawn2 > 7.0f);
	}
	if (t0 && QF(t1))
	{
		QSETF(G->self, fld::ad_startspawn2, 511775, 0.0f);
	}
	// ad_update_configflag(ad_SVR_SPAWN_BIT1, floor( (self.ad_startspawn2 & 1) / 1) );
	F(OFS_RETURN) = qbi::floor((float)((int)E(G->self)->ad_startspawn2 & (int)1.0f));
	qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, F(OFS_RETURN));
	// ad_update_configflag(ad_SVR_SPAWN_BIT2, floor( (self.ad_startspawn2 & 2) / 2) );
	F(OFS_RETURN) = qbi::floor((float)((int)E(G->self)->ad_startspawn2 & (int)2.0f) / 2.0f);
	qc::ad_update_configflag(G->FL_MONSTER_, F(OFS_RETURN));
	// ad_update_configflag(ad_SVR_SPAWN_BIT3, floor( (self.ad_startspawn2 & 4) / 4) );
	F(OFS_RETURN) = qbi::floor((float)((int)E(G->self)->ad_startspawn2 & (int)4.0f) / 4.0f);
	qc::ad_update_configflag(G->QVR_VRBITS0_OFFHAND_RELOADING_, F(OFS_RETURN));
	// if (world.model == "maps/ad_tears.bsp") self.map = "start";
	if (QCPP_SEQ(E(G->world)->model, QSTR(68297, "maps/ad_tears.bsp")))
	{
		QSETI(G->self, fld::map, 511800, QSTR(54065, "start"));
	}
	// if (self.map) ad_nextmap = self.map;
	if (E(G->self)->map)
	{
		G->ad_nextmap = E(G->self)->map;
	}
	// ad_SUB_UseTargets ();
	qc::ad_SUB_UseTargets();
	// if ( (self.spawnflags & ad_TRIG_CMAPNOPAUSE) && (deathmatch == 0) ) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	if (t0 && (G->deathmatch == 0.0f))
	{
		// ad_GotoNextMap();
		qc::ad_GotoNextMap();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = ad_trigger_changelevel_finish;
	QSETI(G->self, fld::think, 511814, G->ad_trigger_changelevel_finish);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 511817, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1034
void ad_trigger_changelevel_setup ()
{
	QCPP_ENTERF(10867, 3);
	// if (!self.map) self.map = mapname;
	if (QCPP_SNOT(E(G->self)->map))
	{
		QSETI(G->self, fld::map, 511823, G->mapname);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1042
void ad_changelevel_touch ()
{
	QCPP_ENTERF(10868, 1);
	// void() ad_changelevel_touch = { ad_trigger_changelevel_fire();};
	QCPP_CALL(511826, 0, qct::ad_trigger_changelevel_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1046
void ad_trigger_changelevel ()
{
	QCPP_ENTERF(10869, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGLEVEL;
	QSETF(G->self, fld::ad_classtype, 511832, G->ad_CT_TRIGLEVEL);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 511834, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 511840, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 511846, t0);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 511851, G->ad_entity_state_use);
	}
	// self.ad_estate_fire = ad_trigger_changelevel_fire;
	QSETI(G->self, fld::ad_estate_fire, 511853, G->ad_trigger_changelevel_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// self.think = ad_trigger_changelevel_setup;
	QSETI(G->self, fld::think, 511856, G->ad_trigger_changelevel_setup);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 511859, G->time + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1086
void ad_trigger_setskill_fire ()
{
	QCPP_ENTERF(10870, 3);
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// VR_AD_SetSkill(stof(self.message));
	qc::VR_AD_SetSkill(QBUILTINF(qb::stof, QF(E(G->self)->message)));
	// if (self.wait > 0) {
	if (E(G->self)->wait > 0.0f)
	{
		// self.ad_attack_finished = time + self.wait;
		QSETF(G->self, fld::ad_attack_finished, 511875, G->time + E(G->self)->wait);
		// self.nextthink = self.ad_attack_finished;
		QSETF(G->self, fld::nextthink, 511878, E(G->self)->ad_attack_finished);
		// self.think = self.ad_estate_on;
		QSETI(G->self, fld::think, 511881, E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 511884, G->ad_LARGE_TIMER);
	// self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1108
void ad_trigger_setskill ()
{
	QCPP_ENTERF(10871, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGSKILLS;
	QSETF(G->self, fld::ad_classtype, 511897, G->ad_CT_TRIGSKILLS);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 511899, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (!self.wait) self.wait = 1;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 511904, 1.0f);
	}
	// if (self.message == "") self.message = "0";
	if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
	{
		QSETI(G->self, fld::message, 511909, QSTR(53525, "0"));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 511915, t0);
	// self.ad_estate_fire = ad_trigger_setskill_fire;
	QSETI(G->self, fld::ad_estate_fire, 511917, G->ad_trigger_setskill_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1153
void ad_trigger_rune_fire ()
{
	QCPP_ENTERF(10872, 3);
	float t0;
	int t1;
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + self.waitmin;
	t1 = QCPP_ADDRESS(G->self, fld::ad_attack_finished, 511927);
	QCPP_STOREP(t1, QI(G->time + E(G->self)->waitmin));
	// if (self.target) {
	if (E(G->self)->target)
	{
		// if ((ad_query_configflag(ad_SVR_RUNE_ALL) & self.ad_customkey) == self.ad_customkey) {
		F(OFS_RETURN) = qc::ad_query_configflag(G->VR_GRAB_AMMO_POUCH_);
		if ((float)((int)F(OFS_RETURN) & (int)E(G->self)->ad_customkey) == E(G->self)->ad_customkey)
		{
			// ad_trigger_strs(self.target, self.ad_bmodel_act);
			qc::ad_trigger_strs(QI(QF(E(G->self)->target)), QI(QF(E(G->self)->ad_bmodel_act)));
			// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
			if (E(G->self)->wait < 0.0f)
			{
				QSETF(G->self, fld::ad_attack_finished, 511944, G->ad_LARGE_TIMER);
			}
			// else {
			// if (ad_query_configflag(self.ad_customkey & ad_SVR_RUNE_KEY1) == ad_SVR_RUNE_KEY1 && self.noise1 != "") {
		}
	}
	else
	{
		F(OFS_RETURN) = qc::ad_query_configflag((float)((int)E(G->self)->ad_customkey & (int)G->TRUE_));
		t0 = F(OFS_RETURN) == G->TRUE_;
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, "")));
		}
		if (t0 && QF(t1))
		{
			// ad_trigger_strs(self.noise1, self.ad_bmodel_act);
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise1)), QI(QF(E(G->self)->ad_bmodel_act)));
			// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
			if (E(G->self)->wait < 0.0f)
			{
				QSETF(G->self, fld::ad_attack_finished, 511962, G->ad_LARGE_TIMER);
			}
			// if (ad_query_configflag(self.ad_customkey & ad_SVR_RUNE_KEY2) == ad_SVR_RUNE_KEY2 && self.noise2 != "") {
		}
		F(OFS_RETURN) = qc::ad_query_configflag((float)((int)E(G->self)->ad_customkey & (int)G->VR_ATT_DAGGER_));
		t0 = F(OFS_RETURN) == G->VR_ATT_DAGGER_;
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, "")));
		}
		if (t0 && QF(t1))
		{
			// ad_trigger_strs(self.noise2, self.ad_bmodel_act);
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise2)), QI(QF(E(G->self)->ad_bmodel_act)));
			// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
			if (E(G->self)->wait < 0.0f)
			{
				QSETF(G->self, fld::ad_attack_finished, 511979, G->ad_LARGE_TIMER);
			}
			// if (ad_query_configflag(self.ad_customkey & ad_SVR_RUNE_KEY3) == ad_SVR_RUNE_KEY3 && self.noise3 != "") {
		}
		F(OFS_RETURN) = qc::ad_query_configflag((float)((int)E(G->self)->ad_customkey & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(G->self)->noise3, QSTR(53425, "")));
		}
		if (t0 && QF(t1))
		{
			// ad_trigger_strs(self.noise3, self.ad_bmodel_act);
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise3)), QI(QF(E(G->self)->ad_bmodel_act)));
			// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
			if (E(G->self)->wait < 0.0f)
			{
				QSETF(G->self, fld::ad_attack_finished, 511996, G->ad_LARGE_TIMER);
			}
			// if (ad_query_configflag(self.ad_customkey & ad_SVR_RUNE_KEY4) == ad_SVR_RUNE_KEY4 && self.noise4 != "") {
		}
		F(OFS_RETURN) = qc::ad_query_configflag((float)((int)E(G->self)->ad_customkey & (int)G->FL_CLIENT_));
		t0 = F(OFS_RETURN) == G->FL_CLIENT_;
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(G->self)->noise4, QSTR(53425, "")));
		}
		if (t0 && QF(t1))
		{
			// ad_trigger_strs(self.noise4, self.ad_bmodel_act);
			qc::ad_trigger_strs(QI(QF(E(G->self)->noise4)), QI(QF(E(G->self)->ad_bmodel_act)));
			// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
			if (E(G->self)->wait < 0.0f)
			{
				QSETF(G->self, fld::ad_attack_finished, 512013, G->ad_LARGE_TIMER);
			}
			// if (self.ad_attack_finished == ad_LARGE_TIMER) self.ad_estate_off();
		}
	}
	if (E(G->self)->ad_attack_finished == G->ad_LARGE_TIMER)
	{
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1196
void ad_trigger_rune ()
{
	QCPP_ENTERF(10873, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGRUNES;
	QSETF(G->self, fld::ad_classtype, 512025, G->ad_CT_TRIGRUNES);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 512027, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.waitmin <=0) self.waitmin = 1;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 512033, 1.0f);
	}
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH;
	QSETF(G->self, fld::spawnflags, 512037, (float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 512043, t0);
	// self.ad_customkey = self.spawnflags & ad_SVR_RUNE_ALL;
	QSETF(G->self, fld::ad_customkey, 512047, (float)((int)E(G->self)->spawnflags & (int)G->VR_GRAB_AMMO_POUCH_));
	// if (self.ad_customkey == 0) {
	if (E(G->self)->ad_customkey == 0.0f)
	{
		// dprint("\b[TRIG_RUNE]\b No runes setup!\n");
		QBUILTIN(qb::dprint, QSTR(68298, "........... No runes setup!\n"));
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 512056, QV(OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_estate_fire = ad_trigger_rune_fire;
	QSETI(G->self, fld::ad_estate_fire, 512064, G->ad_trigger_rune_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1246
void ad_trigger_push_fire ()
{
	QCPP_ENTERF(10874, 4);
	float t0, t1;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_trigger_check_body(self.ad_bmodel_act,ad_DEAD_EXPLODE)) return;
	t0 = qc::ad_trigger_check_body(QI(QF(E(G->self)->ad_bmodel_act)), G->AID_LAVA_NAILS_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_PUSHNOMONSTER && self.ad_bmodel_act.flags & ad_FL_MONSTER) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.ad_angletarget = self.target;
		t1 = QF(QCPP_ADDRESS(G->self, fld::ad_angletarget, 512097));
		QCPP_STOREP(QI(t1), E(G->self)->target);
		// ad_TargetMovedir(self, ad_FALSE);
		qc::ad_TargetMovedir(G->self, G->cVR_OffHand);
	}
	// if (self.ad_bmodel_act.ad_classtype == ad_CT_PROJ_GL ||
	t0 = E(E(G->self)->ad_bmodel_act)->ad_classtype == G->VR_EF_HEALTH_;
	if (!QI(t0))
	{
		// self.ad_bmodel_act.ad_classtype == ad_CT_PROJ_GLMON ||
		t1 = E(E(G->self)->ad_bmodel_act)->ad_classtype == G->ad_CT_PROJ_GLMON;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// self.ad_bmodel_act.ad_classtype == ad_CT_PROJ_MEGG)
		t1 = E(E(G->self)->ad_bmodel_act)->ad_classtype == G->ad_CT_PROJ_MEGG;
	}
	if (t0 || t1)
	{
		// self.ad_bmodel_act.velocity = self.speed * self.movedir * 10;
		v0 = (E(G->self)->speed * E(G->self)->movedir) * 10.0f;
		QSETV3(E(G->self)->ad_bmodel_act, fld::velocity_x, 512121, v0);
		// else if (self.ad_bmodel_act.health > 0) {
	}
	else if (E(E(G->self)->ad_bmodel_act)->health > 0.0f)
	{
		// self.ad_bmodel_act.velocity = self.speed * self.movedir * 10;
		v0 = (E(G->self)->speed * E(G->self)->movedir) * 10.0f;
		QSETV3(E(G->self)->ad_bmodel_act, fld::velocity_x, 512133, v0);
		// if (self.ad_bmodel_act.ad_classtype == ad_CT_PLAYER) {
		if (E(E(G->self)->ad_bmodel_act)->ad_classtype == G->AID_PLASMA_)
		{
			// if (self.ad_bmodel_act.ad_fly_sound < time) {
			if (E(E(G->self)->ad_bmodel_act)->ad_fly_sound < G->time)
			{
				// self.ad_bmodel_act.ad_fly_sound = time + 1.5;
				QSETF(E(G->self)->ad_bmodel_act, fld::ad_fly_sound, 512145, G->time + 1.5f);
				// sound (self.ad_bmodel_act, ad_CHAN_AUTO, self.noise, self.volume, ad_ATTN_NORM);
				qc::sound(QI(QF(E(G->self)->ad_bmodel_act)), G->cVR_OffHand, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
			}
			// if (self.wait < 0) {
		}
	}
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 512156, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1289
void ad_trigger_push_touch ()
{
	QCPP_ENTERF(10875, 3);
	// void() ad_trigger_push_touch = { self.ad_bmodel_act = other; ad_trigger_push_fire(); }
	QSETI(G->self, fld::ad_bmodel_act, 512161, G->other);
	qc::ad_trigger_push_fire();
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1293
void ad_trigger_push ()
{
	QCPP_ENTERF(10876, 1);
	float t0;
	int t1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGPUSH;
	QSETF(G->self, fld::ad_classtype, 512169, G->ad_CT_TRIGPUSH);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 512171, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (!self.speed) self.speed = 1000;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 512176, 1000.0f);
	}
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	t1 = QCPP_ADDRESS(G->self, fld::spawnflags, 512181);
	QCPP_STOREP(t1, QI((float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	// if ( !(self.spawnflags & ad_TRIG_PUSHSILENT) && self.noise == "")
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// self.noise = "ambience/windfly.wav";
		QSETI(G->self, fld::noise, 512191, QSTR(56865, "ambience/windfly.wav"));
	}
	// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 512196, G->ad_SOUND_EMPTY);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// if (self.spawnflags & ad_TRIG_PUSHONCE) self.wait = -1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::wait, 512206, -1.0f);
	}
	// self.ad_estate_fire = ad_trigger_push_fire;
	QSETI(G->self, fld::ad_estate_fire, 512208, G->ad_trigger_push_fire);
	// self.touch = ad_trigger_bmodel_anytouch;
	QSETI(G->self, fld::touch, 512210, G->ad_trigger_bmodel_anytouch);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1325
void ad_trigger_conveyor ()
{
	QCPP_ENTERF(10877, 2);
	// void() ad_trigger_conveyor = { remove(self); };
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(512215, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1366
void ad_trigger_ladder_fire ()
{
	QCPP_ENTERF(10878, 2);
	float ad_fvel, ad_srv_upspeed, ad_ladpos, ad_ladspd, t1;
	int t2;
	glm::vec3 ad_vel, v0;
	// if (VR_AD_LadderManual(self.ad_bmodel_act)) return;
	t1 = qc::VR_AD_LadderManual(QI(QF(E(G->self)->ad_bmodel_act))) != 0.0f;
	if (QI(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(self.ad_bmodel_act.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if ( self.ad_bmodel_act.health < 1 ) return;
	if (E(E(G->self)->ad_bmodel_act)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.waterlevel > 1) return;
	if (E(E(G->self)->ad_bmodel_act)->waterlevel > 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.flags & ad_FL_WATERJUMP) return;
	if ((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.ad_blockladder > time) return;
	if (E(E(G->self)->ad_bmodel_act)->ad_blockladder > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_bmodel_act.ad_entladder = self;
	QSETI(E(G->self)->ad_bmodel_act, fld::ad_entladder, 512254, G->self);
	// if (self.spawnflags & ad_TRIG_LADDERVELOCITY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// makevectors (self.ad_bmodel_act.angles);
		QBUILTIN(qb::makevectors, E(E(G->self)->ad_bmodel_act)->angles);
		// if ( (v_forward*self.movedir)< -0.5 ) return;
		if (qdot(G->v_forward, E(G->self)->movedir) < -0.5f)
		{
			QCPP_LEAVE(); return;
		}
		// ad_ladpos = self.ad_bmodel_act.origin_z + self.ad_bmodel_act.mins_z;
		ad_ladpos = E(E(G->self)->ad_bmodel_act)->origin.z + E(E(G->self)->ad_bmodel_act)->mins.z;
		// if (ad_ladpos > self.absmax_z-self.lip) return;
		if (ad_ladpos > (E(G->self)->absmax.z - E(G->self)->lip))
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_bmodel_act.ad_onladder = ad_LADDER_VEL;
		QSETF(E(G->self)->ad_bmodel_act, fld::ad_onladder, 512280, G->VR_ATT_DAGGER_);
		// self.ad_bmodel_act.velocity_z = 0;
		QSETF(E(G->self)->ad_bmodel_act, fld::velocity_z, 512283, 0.0f);
		// if (v_right*self.ad_bmodel_act.velocity > self.pos2_x) {
		if (qdot(G->v_right, E(E(G->self)->ad_bmodel_act)->velocity) > E(G->self)->pos2.x)
		{
			// self.ad_bmodel_act.velocity = v_right*self.pos1_x;
			v0 = G->v_right * E(G->self)->pos1.x;
			QSETV3(E(G->self)->ad_bmodel_act, fld::velocity_x, 512294, v0);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (v_right*self.ad_bmodel_act.velocity < -self.pos2_x) {
		if (qdot(G->v_right, E(E(G->self)->ad_bmodel_act)->velocity) < (0.0f - E(G->self)->pos2.x))
		{
			// self.ad_bmodel_act.velocity = -v_right*self.pos1_x;
			v0 = (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_right) * E(G->self)->pos1.x;
			QSETV3(E(G->self)->ad_bmodel_act, fld::velocity_x, 512308, v0);
			// return;
			QCPP_LEAVE(); return;
		}
		// ad_fvel = v_forward * self.ad_bmodel_act.velocity;
		ad_fvel = qdot(G->v_forward, E(E(G->self)->ad_bmodel_act)->velocity);
		// ad_vel = '0 0 0';// Our new velocity
		ad_vel = glm::vec3(0.0f, 0.0f, 0.0f);
		// if (self.ad_bmodel_act.v_angle_x <= self.pos2_y && ad_fvel>0 ) {
		t1 = E(E(G->self)->ad_bmodel_act)->v_angle.x <= E(G->self)->pos2.y;
		if (t1 && (ad_fvel > 0.0f))
		{
			// self.ad_bmodel_act.flags = self.ad_bmodel_act.flags - (self.ad_bmodel_act.flags & ad_FL_ONGROUND);
			t2 = QI(E(E(G->self)->ad_bmodel_act)->flags - (float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_ONGROUND_));
			QSETF(E(G->self)->ad_bmodel_act, fld::flags, 512329, QF(t2));
			// ad_vel_z = fabs(self.ad_bmodel_act.v_angle_x)*self.pos1_y;
			ad_vel.z = qbi::fabs(E(E(G->self)->ad_bmodel_act)->v_angle.x) * E(G->self)->pos1.y;
			// if (ad_vel_z < self.pos2_z) ad_vel_z = self.pos2_z;
			if (ad_vel.z < E(G->self)->pos2.z)
			{
				ad_vel.z = E(G->self)->pos2.z;
			}
			// else if ( self.ad_bmodel_act.v_angle_x >= self.pos2_y && ad_fvel<0 ) {
		}
		else
		{
			t1 = E(E(G->self)->ad_bmodel_act)->v_angle.x >= E(G->self)->pos2.y;
			if (t1 && (ad_fvel < 0.0f))
			{
				// self.ad_bmodel_act.flags = self.ad_bmodel_act.flags - (self.ad_bmodel_act.flags & ad_FL_ONGROUND);
				t2 = QI(E(E(G->self)->ad_bmodel_act)->flags - (float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_ONGROUND_));
				QSETF(E(G->self)->ad_bmodel_act, fld::flags, 512355, QF(t2));
				// ad_vel_z = self.ad_bmodel_act.v_angle_x*self.pos1_z;
				ad_vel.z = E(E(G->self)->ad_bmodel_act)->v_angle.x * E(G->self)->pos1.z;
				// else if (self.ad_bmodel_act.v_angle_x <= self.pos2_y && ad_fvel<0 ) {
			}
			else
			{
				t1 = E(E(G->self)->ad_bmodel_act)->v_angle.x <= E(G->self)->pos2.y;
				if (t1 && (ad_fvel < 0.0f))
				{
					// ad_vel = ad_vel + self.movedir*self.distance;
					ad_vel = ad_vel + (E(G->self)->movedir * E(G->self)->distance);
					// ad_vel_z = fabs(self.ad_bmodel_act.v_angle_x)*-self.pos1_y;
					ad_vel.z = qbi::fabs(E(E(G->self)->ad_bmodel_act)->v_angle.x) * (0.0f - E(G->self)->pos1.y);
					// if (ad_vel_z > -self.pos2_z) ad_vel_z = -self.pos2_z;
					if (ad_vel.z > (0.0f - E(G->self)->pos2.z))
					{
						ad_vel.z = 0.0f - E(G->self)->pos2.z;
					}
					// else if ( self.ad_bmodel_act.v_angle_x >= self.pos2_y && ad_fvel>0 ) {
				}
				else
				{
					t1 = E(E(G->self)->ad_bmodel_act)->v_angle.x >= E(G->self)->pos2.y;
					if (t1 && (ad_fvel > 0.0f))
					{
						// ad_vel = ad_vel - self.movedir*self.distance;
						ad_vel = ad_vel - (E(G->self)->movedir * E(G->self)->distance);
						// ad_vel_z = self.ad_bmodel_act.v_angle_x*-self.pos1_z;
						ad_vel.z = E(E(G->self)->ad_bmodel_act)->v_angle.x * (0.0f - E(G->self)->pos1.z);
						// else {
						// if (ad_vel_z < self.height) ad_vel_z = self.height;
					}
					else if (ad_vel.z < E(G->self)->height)
					{
						ad_vel.z = E(G->self)->height;
					}
					// ad_srv_upspeed = cvar("cl_upspeed");
				}
			}
		}
		ad_srv_upspeed = QBUILTINF(qb::cvar, QSTR(68299, "cl_upspeed"));
		// if (ad_vel_z > ad_srv_upspeed) ad_vel_z = ad_srv_upspeed;
		if (ad_vel.z > ad_srv_upspeed)
		{
			ad_vel.z = ad_srv_upspeed;
			// else if (ad_vel_z < -1*ad_srv_upspeed) ad_vel_z = -1*ad_srv_upspeed;
		}
		else if (ad_vel.z < (-1.0f * ad_srv_upspeed))
		{
			ad_vel.z = -1.0f * ad_srv_upspeed;
		}
		// self.ad_bmodel_act.velocity = ad_vel;
		QSETV3(E(G->self)->ad_bmodel_act, fld::velocity_x, 512419, ad_vel);
		// ad_ladpos = self.ad_bmodel_act.origin_z + self.ad_bmodel_act.maxs_z + 8;
		ad_ladpos = (E(E(G->self)->ad_bmodel_act)->origin.z + E(E(G->self)->ad_bmodel_act)->maxs.z) + 8.0f;
		// if (ad_ladpos >= self.absmax_z) self.ad_bmodel_act.ad_distladder = 0;
		if (ad_ladpos >= E(G->self)->absmax.z)
		{
			QSETF(E(G->self)->ad_bmodel_act, fld::ad_distladder, 512431, 0.0f);
		}
		// ad_ladpos = (self.ad_bmodel_act.origin_z + self.ad_bmodel_act.mins_z) - 8;
		ad_ladpos = (E(E(G->self)->ad_bmodel_act)->origin.z + E(E(G->self)->ad_bmodel_act)->mins.z) - 8.0f;
		// if (ad_ladpos <= self.absmin_z) self.ad_bmodel_act.ad_distladder = 0;
		if (ad_ladpos <= E(G->self)->absmin.z)
		{
			QSETF(E(G->self)->ad_bmodel_act, fld::ad_distladder, 512443, 0.0f);
		}
		// ad_ladspd = vlen(self.ad_bmodel_act.origin - self.ad_bmodel_act.ad_orgladder);
		v0 = E(E(G->self)->ad_bmodel_act)->origin;
		ad_ladspd = qbi::vlen(v0 - E(E(G->self)->ad_bmodel_act)->ad_orgladder);
		// self.ad_bmodel_act.ad_distladder = self.ad_bmodel_act.ad_distladder + ad_ladspd;
		QSETF(E(G->self)->ad_bmodel_act, fld::ad_distladder, 512456, E(E(G->self)->ad_bmodel_act)->ad_distladder + ad_ladspd);
		// if (self.ad_bmodel_act.ad_distladder > self.yaw_speed) {
		if (E(E(G->self)->ad_bmodel_act)->ad_distladder > E(G->self)->yaw_speed)
		{
			// ad_Client_LadderSounds(self.ad_bmodel_act);
			qc::ad_Client_LadderSounds(QI(QF(E(G->self)->ad_bmodel_act)));
			// self.ad_bmodel_act.ad_distladder = 0;
			QSETF(E(G->self)->ad_bmodel_act, fld::ad_distladder, 512466, 0.0f);
		}
		// self.ad_bmodel_act.ad_orgladder = self.ad_bmodel_act.origin;
		v0 = E(E(G->self)->ad_bmodel_act)->origin;
		QSETV3(E(G->self)->ad_bmodel_act, fld::ad_orgladder, 512471, v0);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_bmodel_act.ad_onladder = ad_LADDER_JUMP;
	QSETF(E(G->self)->ad_bmodel_act, fld::ad_onladder, 512475, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1504
void ad_trigger_ladder ()
{
	QCPP_ENTERF(10879, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGLADDER;
	QSETF(G->self, fld::ad_classtype, 512482, G->ad_CT_TRIGLADDER);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 512484, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (ad_developer > 0) {
	if (G->ad_developer > 0.0f)
	{
		// self.oldorigin = ad_bmodel_origin(self) - (self.movedir*40);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 512494, QV(OFS_RETURN) - (E(G->self)->movedir * 40.0f));
		// self.finalangle = vectoangles(self.movedir);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		QSETV3(G->self, fld::finalangle, 512498, QV(OFS_RETURN));
		// ad_spawn_arrow(self.oldorigin, self.finalangle, 0);
		qc::ad_spawn_arrow(E(G->self)->oldorigin, E(G->self)->finalangle, 0.0f);
	}
	// if (!self.sounds) self.sounds = 2;
	if (!QI(E(G->self)->sounds))
	{
		QSETF(G->self, fld::sounds, 512506, 2.0f);
	}
	// if (self.sounds == 1) {    // Metal
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 1:
		// if(!self.waitmin) self.waitmin = 0.45;
		if (!QI(E(G->self)->waitmin))
		{
			QSETF(G->self, fld::waitmin, 512513, 0.449999988f);
		}
		// self.noise1 = "player/ladmetal1.wav";
		QSETI(G->self, fld::noise1, 512515, QSTR(68300, "player/ladmetal1.wav"));
		// self.noise2 = "player/ladmetal2.wav";
		QSETI(G->self, fld::noise2, 512517, QSTR(68301, "player/ladmetal2.wav"));
		// self.noise3 = "player/ladmetal3.wav";
		QSETI(G->self, fld::noise3, 512519, QSTR(68302, "player/ladmetal3.wav"));
		// self.noise4 = "player/ladmetal4.wav";
		QSETI(G->self, fld::noise4, 512521, QSTR(68303, "player/ladmetal4.wav"));
		// else if (self.sounds == 2) {  // Wood
		break;
	case 2:
		// if(!self.waitmin) self.waitmin = 0.4;
		if (!QI(E(G->self)->waitmin))
		{
			QSETF(G->self, fld::waitmin, 512529, 0.400000006f);
		}
		// self.noise1 = "player/ladwood1.wav";
		QSETI(G->self, fld::noise1, 512531, QSTR(68304, "player/ladwood1.wav"));
		// self.noise2 = "player/ladwood2.wav";
		QSETI(G->self, fld::noise2, 512533, QSTR(68305, "player/ladwood2.wav"));
		// self.noise3 = "player/ladwood3.wav";
		QSETI(G->self, fld::noise3, 512535, QSTR(68306, "player/ladwood3.wav"));
		// self.noise4 = "player/ladwood4.wav";
		QSETI(G->self, fld::noise4, 512537, QSTR(68307, "player/ladwood4.wav"));
		// else if (self.sounds == 3) {  // Old Rope
		break;
	case 3:
		// if(!self.waitmin) self.waitmin = 0.7;
		if (!QI(E(G->self)->waitmin))
		{
			QSETF(G->self, fld::waitmin, 512545, 0.699999988f);
		}
		// self.noise1 = "player/ladrope1.wav";
		QSETI(G->self, fld::noise1, 512547, QSTR(68308, "player/ladrope1.wav"));
		// self.noise2 = "player/ladrope2.wav";
		QSETI(G->self, fld::noise2, 512549, QSTR(68309, "player/ladrope2.wav"));
		// self.noise3 = "player/ladrope3.wav";
		QSETI(G->self, fld::noise3, 512551, QSTR(68310, "player/ladrope3.wav"));
		// self.noise4 = "player/ladrope4.wav";
		QSETI(G->self, fld::noise4, 512553, QSTR(68311, "player/ladrope4.wav"));
		// else {
		// if (!self.waitmin) self.waitmin = 0.5;
		break;
	default:
		if (!QI(E(G->self)->waitmin))
		{
			QSETF(G->self, fld::waitmin, 512558, 0.5f);
		}
		// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 512563, G->ad_SOUND_EMPTY);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 512568, G->ad_SOUND_EMPTY);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise3, 512573, G->ad_SOUND_EMPTY);
		}
		// if (self.noise4 == "") self.noise4 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise4, 512578, G->ad_SOUND_EMPTY);
		}
		// precache_sound(self.noise1);
		break;
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound(self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound(self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// precache_sound(self.noise4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise4));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// if (self.speed <= 0) self.speed = 160;
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 512593, 160.0f);
	}
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 512598, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 512604, t0);
	// if (self.spawnflags & ad_TRIG_LADDERVELOCITY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.yaw_speed <= 0) self.yaw_speed = 60;
		if (E(G->self)->yaw_speed <= 0.0f)
		{
			QSETF(G->self, fld::yaw_speed, 512613, 60.0f);
		}
		// if (self.distance <= 0) self.distance = 0.35;
		if (E(G->self)->distance <= 0.0f)
		{
			QSETF(G->self, fld::distance, 512618, 0.349999994f);
		}
		// if (self.lip <= 0) self.lip = 8;
		if (E(G->self)->lip <= 0.0f)
		{
			QSETF(G->self, fld::lip, 512623, 8.0f);
		}
		// if (self.height <= 0) self.height = 11.2;
		if (E(G->self)->height <= 0.0f)
		{
			QSETF(G->self, fld::height, 512628, 11.1999998f);
		}
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '2.5 6 4';
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::pos1, 512634, glm::vec3(2.5f, 6.0f, 4.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '25 15 90';
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::pos2, 512640, glm::vec3(25.0f, 15.0f, 90.0f));
		}
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_LADDERFTESKIN);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
		QSETF(G->self, fld::spawnflags, 512646, t0);
		// else if (self.spawnflags & ad_TRIG_LADDERFTESKIN) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_LADDERVELOCITY);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QSETF(G->self, fld::spawnflags, 512657, t0);
		// self.skin = -16;
		QSETF(G->self, fld::skin, 512659, -16.0f);
	}
	// self.ad_estate_fire = ad_trigger_ladder_fire;
	QSETI(G->self, fld::ad_estate_fire, 512661, G->ad_trigger_ladder_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// VR_AD_LadderSpawned();
	qc::VR_AD_LadderSpawned();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1619
void ad_player_fallspeed_reset ()
{
	QCPP_ENTERF(10880, 7);
	// ad_map_jumpheight = ad_DEF_JUMPHEIGHT;
	G->ad_map_jumpheight = G->ad_DEF_JUMPHEIGHT;
	// ad_map_fallspeedlow = ad_DEF_FALLSPEEDLOW;
	G->ad_map_fallspeedlow = G->ad_MON_NEVERGIB;
	// ad_map_fallspeedhigh = ad_DEF_FALLSPEEDHIGH;
	G->ad_map_fallspeedhigh = G->ad_DEF_FALLSPEEDHIGH;
	// ad_map_falldmg = ad_DEF_FALLDMG;
	G->ad_map_falldmg = G->AID_LAVA_NAILS_;
	// ad_map_falldmgwater = ad_DEF_FALLDMGWATER;
	G->ad_map_falldmgwater = G->cVR_OffHand;
	// ad_map_fallspeeddebug = ad_FALSE;
	G->ad_map_fallspeeddebug = G->cVR_OffHand;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1630
void ad_player_fallspeed_setup ()
{
	QCPP_ENTERF(10881, 3);
	// if (self.ad_jump_height > 0) ad_map_jumpheight = self.ad_jump_height;
	if (E(G->self)->ad_jump_height > 0.0f)
	{
		G->ad_map_jumpheight = E(G->self)->ad_jump_height;
	}
	// if (self.ad_fall_speedlow > 0)
	if (E(G->self)->ad_fall_speedlow > 0.0f)
	{
		// dprint("\b[WORLD]\b LOW Player Fall Speed must be negative\n");
		QBUILTIN(qb::dprint, QSTR(68319, "....... LOW Player Fall Speed must be negative\n"));
		// else if (self.ad_fall_speedlow < 0) ad_map_fallspeedlow = self.ad_fall_speedlow;
	}
	else if (E(G->self)->ad_fall_speedlow < 0.0f)
	{
		G->ad_map_fallspeedlow = E(G->self)->ad_fall_speedlow;
	}
	// if (self.ad_fall_speedhigh > 0)
	if (E(G->self)->ad_fall_speedhigh > 0.0f)
	{
		// dprint("\b[WORLD]\b HIGH Player Fall Speed must be negative\n");
		QBUILTIN(qb::dprint, QSTR(68320, "....... HIGH Player Fall Speed must be negative\n"));
		// else if (self.ad_fall_speedhigh < 0) {
	}
	else if (E(G->self)->ad_fall_speedhigh < 0.0f)
	{
		// if (self.ad_fall_speedhigh < self.ad_fall_speedlow)
		if (E(G->self)->ad_fall_speedhigh < E(G->self)->ad_fall_speedlow)
		{
			// ad_map_fallspeedhigh = self.ad_fall_speedhigh;
			G->ad_map_fallspeedhigh = E(G->self)->ad_fall_speedhigh;
			// else
			// dprint("\b[WORLD]\b Player Fall Speed HIGH must be less than LOW\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(68321, "....... Player Fall Speed HIGH must be less than LOW\n"));
			// if (self.ad_fall_dmg < 0) ad_map_falldmg = 0;
		}
	}
	if (E(G->self)->ad_fall_dmg < 0.0f)
	{
		G->ad_map_falldmg = 0.0f;
		// else if (self.ad_fall_dmg > 0) ad_map_falldmg = self.ad_fall_dmg;
	}
	else if (E(G->self)->ad_fall_dmg > 0.0f)
	{
		G->ad_map_falldmg = E(G->self)->ad_fall_dmg;
	}
	// if (self.ad_fall_dmgwater < 0) ad_map_falldmgwater = 0;
	if (E(G->self)->ad_fall_dmgwater < 0.0f)
	{
		G->ad_map_falldmgwater = 0.0f;
		// else if (self.ad_fall_dmgwater > 0) ad_map_falldmgwater = self.ad_fall_dmgwater;
	}
	else if (E(G->self)->ad_fall_dmgwater > 0.0f)
	{
		G->ad_map_falldmgwater = E(G->self)->ad_fall_dmgwater;
	}
	// if (self.ad_fall_speeddebug < 0) ad_map_fallspeeddebug = 0;
	if (E(G->self)->ad_fall_speeddebug < 0.0f)
	{
		G->ad_map_fallspeeddebug = 0.0f;
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_fall_speeddebug > 0) ad_map_fallspeeddebug = ad_TRUE;
	if (E(G->self)->ad_fall_speeddebug > 0.0f)
	{
		G->ad_map_fallspeeddebug = G->TRUE_;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1670
void ad_trigger_fallspeed_fire ()
{
	QCPP_ENTERF(10882, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// ad_player_fallspeed_setup();
	qc::ad_player_fallspeed_setup();
	// if (self.message != "" && ad_activator.flags & ad_FL_CLIENT)
	t0 = QCPP_SNE(E(G->self)->message, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = (float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// ad_centerprint (ad_activator, self.message);
		qc::ad_centerprint(G->ad_activator, QI(QF(E(G->self)->message)));
	}
	// if (self.noise != "")
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		// sound (ad_activator, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->ad_activator, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// if (self.target != "")
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.target, ad_activator);
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->ad_activator);
	}
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 512770, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_finished = time + self.wait;
	QSETF(G->self, fld::ad_attack_finished, 512777, G->time + E(G->self)->wait);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1701
void ad_trigger_fallspeed ()
{
	QCPP_ENTERF(10883, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// self.ad_classtype = ad_CR_TRIGFALLSPEED;
	QSETF(G->self, fld::ad_classtype, 512789, G->ad_CR_TRIGFALLSPEED);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 512791, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 512797, G->ad_entity_state_use);
	}
	// self.ad_estate_fire = ad_trigger_fallspeed_fire;
	QSETI(G->self, fld::ad_estate_fire, 512799, G->ad_trigger_fallspeed_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1738
void ad_trigger_maxhp_fire ()
{
	QCPP_ENTERF(10884, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_playent;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.waitmin = ad_FALSE;
	QSETF(G->self, fld::waitmin, 512812, 0.0f);
	// ad_playent = find(world, classname, "player");
	ad_playent = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (ad_playent) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_playent) break;
		// if ( (self.count & ad_HP_EASY && ad_skill == ad_SKILL_EASY) ||
		t0 = (float)((int)E(G->self)->count & (int)G->TRUE_);
		t1 = G->ad_skill == G->cVR_OffHand;
		t0 = t0 && t1;
		if (!QI(t0))
		{
			// (self.count & ad_HP_NORMAL && ad_skill == ad_SKILL_NORMAL) ||
			t1 = (float)((int)E(G->self)->count & (int)G->VR_ATT_DAGGER_);
			t1 = t1 && (G->ad_skill == G->TRUE_);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (self.count & ad_HP_HARD && ad_skill == ad_SKILL_HARD) ||
			t1 = (float)((int)E(G->self)->count & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			t1 = t1 && (G->ad_skill == G->VR_ATT_DAGGER_);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (self.count & ad_HP_NIGHTMARE && ad_skill >= ad_SKILL_NIGHTMARE) ) {
			t1 = (float)((int)E(G->self)->count & (int)G->FL_CLIENT_);
			t1 = t1 && (G->ad_skill >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		if (t0 || t1)
		{
			// self.waitmin = ad_TRUE;
			QSETF(G->self, fld::waitmin, 512847, G->TRUE_);
			// if (self.max_health > 0) ad_playent.max_health = self.max_health;
			if (E(G->self)->max_health > 0.0f)
			{
				QSETF(ad_playent, fld::max_health, 512853, E(G->self)->max_health);
			}
			// if (self.ad_mega_health > 0) ad_playent.ad_mega_health = self.ad_mega_health;
			if (E(G->self)->ad_mega_health > 0.0f)
			{
				QSETF(ad_playent, fld::ad_mega_health, 512859, E(G->self)->ad_mega_health);
			}
			// if (ad_playent.health > ad_playent.max_health) {
			t1 = E(ad_playent)->max_health;
			if (E(ad_playent)->health > t1)
			{
				// ad_T_Damage(ad_playent, world, world, 1, ad_NOARMOR);
				qc::ad_T_Damage(ad_playent, G->world, G->world, 1.0f, G->VR_ATT_DAGGER_);
				// ad_playent.health = ad_playent.max_health;
				t1 = QF(QCPP_ADDRESS(ad_playent, fld::health, 512872));
				QCPP_STOREP(QI(t1), QI(E(ad_playent)->max_health));
			}
			// ad_playent = find(ad_playent, classname, "player");
		}
		ad_playent = QBUILTINI(qb::find, ad_playent, fld::classname, QSTR(53483, "player"));
	}
	// }
	// if (self.waitmin == ad_FALSE) return;
	if (E(G->self)->waitmin == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.message != "" && ad_activator.flags & ad_FL_CLIENT)
	t0 = QCPP_SNE(E(G->self)->message, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = (float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// ad_centerprint (ad_activator, self.message);
		qc::ad_centerprint(G->ad_activator, QI(QF(E(G->self)->message)));
	}
	// if (self.noise != "")
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		// sound (ad_activator, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->ad_activator, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// if (self.target != "")
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.target, ad_activator);
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->ad_activator);
	}
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 512912, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_finished = time + self.wait;
	QSETF(G->self, fld::ad_attack_finished, 512919, G->time + E(G->self)->wait);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1798
void ad_trigger_maxhp ()
{
	QCPP_ENTERF(10885, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// self.ad_classtype = ad_CR_TRIGMAXHP;
	QSETF(G->self, fld::ad_classtype, 512931, G->ad_CR_TRIGMAXHP);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 512933, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.max_health <= 0) self.max_health = 0;
	if (E(G->self)->max_health <= 0.0f)
	{
		QSETF(G->self, fld::max_health, 512939, 0.0f);
	}
	// if (self.ad_mega_health <= 0) self.ad_mega_health = 0;
	if (E(G->self)->ad_mega_health <= 0.0f)
	{
		QSETF(G->self, fld::ad_mega_health, 512944, 0.0f);
	}
	// if (self.count <= 0) self.count = 15;
	if (E(G->self)->count <= 0.0f)
	{
		QSETF(G->self, fld::count, 512949, 15.0f);
	}
	// self.spawnflags = self.spawnflags | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 512953, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 512958, G->ad_entity_state_use);
	}
	// self.ad_estate_fire = ad_trigger_maxhp_fire;
	QSETI(G->self, fld::ad_estate_fire, 512960, G->ad_trigger_maxhp_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1846
float ad_trigger_gravity_exceptions (int ad_gcheck)
{
	QCPP_ENTERF(10886, 4);
	float t0, t1;
	// if (self.spawnflags & ad_TRIG_GRAVITYMONONLY &&
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		// !(ad_gcheck.flags & ad_FL_MONSTER)) return ad_FALSE;
		t1 = !(float)((int)E(ad_gcheck)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		return QRET(0.0f);
	}
	// if (self.spawnflags & ad_TRIG_GRAVITYPLAYONLY &&
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		// !(ad_gcheck.flags & ad_FL_CLIENT)) return ad_FALSE;
		t1 = !(float)((int)E(ad_gcheck)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		return QRET(0.0f);
	}
	// return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_triggers.qc:1861
void ad_trigger_gravity_fire ()
{
	QCPP_ENTERF(10887, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_ent_list;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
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
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == ad_CT_WORLD) return;
	if (E(G->other)->ad_classtype == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.lip = ad_FALSE;
	QSETF(G->self, fld::lip, 513006, 0.0f);
	// if (self.spawnflags & ad_TRIG_GRAVITYSERVER) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.height = cvar("sv_gravity");
		QBUILTIN(qb::cvar, QSTR(51111, "sv_gravity"));
		QSETF(G->self, fld::height, 513014, F(OFS_RETURN));
		// if (self.height != self.count) {
		t1 = E(G->self)->count;
		if (E(G->self)->height != t1)
		{
			// if (ad_trigger_gravity_exceptions(other)) {
			t0 = qc::ad_trigger_gravity_exceptions(G->other) != 0.0f;
			if (QI(t0))
			{
				// cvar_set("sv_gravity", ftos(self.count));
				QBUILTIN(qb::ftos, E(G->self)->count);
				QBUILTIN(qb::cvar_set, QSTR(51111, "sv_gravity"), F(OFS_RETURN));
				// if (other.flags & ad_FL_CLIENT)
				if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
				{
					// sprint(other, "\n\n\n\n\n");
					qc::sprint(G->other, QSTR(68322, "\n\n\n\n\n"));
					// else if (ad_client_ent.flags & ad_FL_CLIENT)
				}
				else if ((float)((int)E(G->ad_client_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
				{
					// sprint(ad_client_ent, "\n\n\n\n\n");
					qc::sprint(G->ad_client_ent, QSTR(68322, "\n\n\n\n\n"));
				}
				// ad_map_gravity = self.count;
				G->ad_map_gravity = E(G->self)->count;
				// self.lip = ad_TRUE;
				QSETF(G->self, fld::lip, 513045, G->TRUE_);
			}
			// else {
			// if (self.target != "") {
		}
	}
	else
	{
		if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
		{
			// ad_ent_list = find(world, targetname, self.target);
			ad_ent_list = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
			// while(ad_ent_list) {
			for (;;)
			{
				QCPP_LOOP(1);
				if (!ad_ent_list) goto s513142;
				// if (ad_trigger_gravity_exceptions(ad_ent_list)) {
				t0 = qc::ad_trigger_gravity_exceptions(ad_ent_list) != 0.0f;
				if (QI(t0))
				{
					// if (ad_ent_list.flags & ad_FL_CLIENT) {
					if ((float)((int)E(ad_ent_list)->flags & (int)G->FL_CLIENT_) != 0.0f)
					{
						// if (ad_ent_list.ad_onladder) ad_ent_list.ad_oldgravity = self.count;
						if (E(ad_ent_list)->ad_onladder != 0.0f)
						{
							t1 = QF(QCPP_ADDRESS(ad_ent_list, fld::ad_oldgravity, 513069));
							QCPP_STOREP(QI(t1), QI(E(G->self)->count));
							// else ad_ent_list.ad_oldgravity = ad_ent_list.gravity = self.count;
						}
						else
						{
							t0 = E(G->self)->count;
							QSETF(ad_ent_list, fld::gravity, 513073, t0);
							t1 = QF(QCPP_ADDRESS(ad_ent_list, fld::ad_oldgravity, 513075));
							QCPP_STOREP(QI(t1), QI(t0));
							// else {
							// ad_ent_list.gravity = self.count;
						}
					}
					else
					{
						t1 = QF(QCPP_ADDRESS(ad_ent_list, fld::gravity, 513079));
						QCPP_STOREP(QI(t1), QI(E(G->self)->count));
						// self.lip = ad_TRUE;
					}
					QSETF(G->self, fld::lip, 513081, G->TRUE_);
				}
				// ad_ent_list = find(ad_ent_list, targetname, self.target);
				ad_ent_list = QBUILTINI(qb::find, ad_ent_list, fld::targetname, QF(E(G->self)->target));
			}
			// }
		}
		// if (ad_trigger_gravity_exceptions(other)) {
		t0 = qc::ad_trigger_gravity_exceptions(G->other) != 0.0f;
		if (QI(t0))
		{
			// if (other.gravity != self.count) {
			t1 = E(G->self)->count;
			if (E(G->other)->gravity != t1)
			{
				// if (!self.ad_nodebuginfo) {
				if (!QI(E(G->self)->ad_nodebuginfo))
				{
					// dprint("Entity ("); dprint(other.classname);
					QBUILTIN(qb::dprint, QSTR(68323, "Entity ("));
					QBUILTIN(qb::dprint, QF(E(G->other)->classname));
					// dprint(") Grav Old ("); dprint(ftos(other.gravity));
					QBUILTIN(qb::dprint, QSTR(68324, ") Grav Old ("));
					QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->other)->gravity));
				}
				// if (other.flags & ad_FL_CLIENT) {
				if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
				{
					// if (other.ad_onladder) other.ad_oldgravity = self.count;
					if (E(G->other)->ad_onladder != 0.0f)
					{
						t1 = QF(QCPP_ADDRESS(G->other, fld::ad_oldgravity, 513118));
						QCPP_STOREP(QI(t1), QI(E(G->self)->count));
						// else other.ad_oldgravity = other.gravity = self.count;
					}
					else
					{
						t0 = E(G->self)->count;
						QSETF(G->other, fld::gravity, 513122, t0);
						t1 = QF(QCPP_ADDRESS(G->other, fld::ad_oldgravity, 513124));
						QCPP_STOREP(QI(t1), QI(t0));
						// else {
						// other.gravity = self.count;
					}
				}
				else
				{
					t1 = QF(QCPP_ADDRESS(G->other, fld::gravity, 513128));
					QCPP_STOREP(QI(t1), QI(E(G->self)->count));
					// if (!self.ad_nodebuginfo) {
				}
				if (!QI(E(G->self)->ad_nodebuginfo))
				{
					// dprint(") = New ("); dprint(ftos(other.gravity));
					QBUILTIN(qb::dprint, QSTR(68325, ") = New ("));
					QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->other)->gravity));
					// dprint(")\n");
					QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
				}
				// self.lip = ad_TRUE;
				QSETF(G->self, fld::lip, 513140, G->TRUE_);
			}
			// if (self.lip) {
		}
	}
s513142:
	if (E(G->self)->lip != 0.0f)
	{
		// if (self.ad_target2 != "" && self.ad_pain_finished < time) {
		t0 = QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = E(G->self)->ad_pain_finished < G->time;
		}
		if (t0 && t1)
		{
			// self.ad_pain_finished = time + self.ad_waitmin2;
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_pain_finished, 513154));
			QCPP_STOREP(QI(t1), QI(G->time + E(G->self)->ad_waitmin2));
			// ad_trigger_strs(self.ad_target2, other);
			qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->other);
		}
		// if (self.noise2 != "" && self.lefty < time) {
		t0 = QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = E(G->self)->lefty < G->time;
		}
		if (t0 && t1)
		{
			// self.lefty = time + self.waitmin;
			QSETF(G->self, fld::lefty, 513168, G->time + E(G->self)->waitmin);
			// sound (ad_activator, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
			qc::sound(G->ad_activator, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
		}
		// if (self.wait < 0) {
	}
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 513179, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:1998
void ad_trigger_gravity ()
{
	QCPP_ENTERF(10888, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGGRAVITY;
	QSETF(G->self, fld::ad_classtype, 513192, G->ad_CT_TRIGGRAVITY);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 513194, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.noise2 != "") precache_sound(self.noise2);
	if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	}
	// self.lefty = self.ad_pain_finished = self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 513202, 0.0f);
	QSETF(G->self, fld::ad_pain_finished, 513204, 0.0f);
	QSETF(G->self, fld::lefty, 513206, 0.0f);
	// if (self.spawnflags & ad_TRIG_GRAVITYRESET) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_GRAVITYSERVER);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		QSETF(G->self, fld::spawnflags, 513216, t0);
		// self.count = 1;
		QSETF(G->self, fld::count, 513218, 1.0f);
	}
	// if (self.spawnflags & ad_TRIG_GRAVITYPLAYONLY)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
		QSETF(G->self, fld::spawnflags, 513228, t0);
		// else self.spawnflags = self.spawnflags | ad_TRIG_MONSTERS;
	}
	else
	{
		QSETF(G->self, fld::spawnflags, 513233, (float)((int)E(G->self)->spawnflags | (int)G->FL_MONSTER_));
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 513238, G->ad_entity_state_use);
	}
	// self.ad_estate_fire = ad_trigger_gravity_fire;
	QSETI(G->self, fld::ad_estate_fire, 513240, G->ad_trigger_gravity_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2064
void ad_trigger_velocity_fire ()
{
	QCPP_ENTERF(10889, 4);
	float t0, t1;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_VELEXCEPTION) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_GRAB_AMMO_POUCH_) != 0.0f)
	{
		// self.state = ad_FALSE;
		QSETF(G->self, fld::state, 513257, 0.0f);
		// if (self.spawnflags & ad_TRIG_VELPLAYER && self.ad_bmodel_act.flags & ad_FL_CLIENT) self.state = ad_TRUE;
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_);
		}
		if (t0 && t1)
		{
			QSETF(G->self, fld::state, 513268, G->TRUE_);
		}
		// if (self.spawnflags & ad_TRIG_VELMONSTER && self.ad_bmodel_act.flags & ad_FL_MONSTER) self.state = ad_TRUE;
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			QSETF(G->self, fld::state, 513279, G->TRUE_);
		}
		// if (self.spawnflags & ad_TRIG_VELGRENADE && self.ad_bmodel_act.ad_classgroup == ad_CG_PROJGRENADES) self.state = ad_TRUE;
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(E(G->self)->ad_bmodel_act)->ad_classgroup == G->ad_CG_PROJGRENADES;
		}
		if (t0 && t1)
		{
			QSETF(G->self, fld::state, 513290, G->TRUE_);
		}
		// if (self.spawnflags & ad_TRIG_VELROCKET && self.ad_bmodel_act.ad_classgroup == ad_CG_PROJROCKETS) self.state = ad_TRUE;
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(E(G->self)->ad_bmodel_act)->ad_classgroup == G->ad_PARTICLE_STYLE_SRING;
		}
		if (t0 && t1)
		{
			QSETF(G->self, fld::state, 513301, G->TRUE_);
		}
		// if (self.state == ad_FALSE) {
		if (E(G->self)->state == G->cVR_OffHand)
		{
			// if (self.ad_pain_finished < time) {
			if (E(G->self)->ad_pain_finished < G->time)
			{
				// self.ad_pain_finished = time + self.ad_waitmin2;
				QSETF(G->self, fld::ad_pain_finished, 513311, G->time + E(G->self)->ad_waitmin2);
				// if (self.ad_message2 != "") {
				if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
				{
					// self.enemy = world;
					QSETI(G->self, fld::enemy, 513316, G->world);
					// if (self.ad_bmodel_act.flags & ad_FL_CLIENT) self.enemy = self.ad_bmodel_act;
					if ((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_) != 0.0f)
					{
						QSETI(G->self, fld::enemy, 513324, E(G->self)->ad_bmodel_act);
						// else if (self.ad_bmodel_act.owner.flags & ad_FL_CLIENT) self.enemy = self.ad_bmodel_act.owner;
					}
					else if ((float)((int)E(E(E(G->self)->ad_bmodel_act)->owner)->flags & (int)G->FL_CLIENT_) != 0.0f)
					{
						QSETI(G->self, fld::enemy, 513335, E(E(G->self)->ad_bmodel_act)->owner);
						// else self.enemy = ad_client_ent;
					}
					else
					{
						QSETI(G->self, fld::enemy, 513338, G->ad_client_ent);
						// if (!self.enemy) dprint("\b[TRIG_VEL]\b No client for centerprint!");
					}
					if (!E(G->self)->enemy)
					{
						QBUILTIN(qb::dprint, QSTR(68326, ".......... No client for centerprint!"));
						// else ad_centerprint(self.enemy, self.ad_message2);
					}
					else
					{
						qc::ad_centerprint(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->ad_message2)));
						// if (self.ad_target2 != "")
					}
				}
				if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
				{
					// ad_trigger_strs(self.ad_target2, self.ad_bmodel_act);
					qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), QI(QF(E(G->self)->ad_bmodel_act)));
				}
				// return;
			}
			QCPP_LEAVE(); return;
		}
		// ad_TargetMovedir(self, ad_FALSE);
	}
	qc::ad_TargetMovedir(G->self, G->cVR_OffHand);
	// if (ad_CheckZeroVector(self.movedir) == ad_FALSE) {
	F(OFS_RETURN) = qc::ad_CheckZeroVector(E(G->self)->movedir);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// self.ad_pos4 = vectoangles(self.ad_bmodel_act.velocity);
		QBUILTIN(qb::vectoangles, E(E(G->self)->ad_bmodel_act)->velocity);
		QSETV3(G->self, fld::ad_pos4, 513365, QV(OFS_RETURN));
		// makevectors (self.ad_pos4);
		QBUILTIN(qb::makevectors, E(G->self)->ad_pos4);
		// self.ad_pos5 = v_forward;
		QSETV3(G->self, fld::ad_pos5, 513369, G->v_forward);
		// self.ad_pos6 = vectoangles(self.movedir);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		QSETV3(G->self, fld::ad_pos6, 513373, QV(OFS_RETURN));
		// makevectors (self.ad_pos6);
		QBUILTIN(qb::makevectors, E(G->self)->ad_pos6);
		// if (self.ad_attack_timer < time) {
		if (E(G->self)->ad_attack_timer < G->time)
		{
			// self.ad_attack_timer = time + 0.5;
			QSETF(G->self, fld::ad_attack_timer, 513381, G->time + 0.5f);
			// ad_spawn_arrow(self.ad_bmodel_act.origin, self.ad_pos4, 0);
			qc::ad_spawn_arrow(E(E(G->self)->ad_bmodel_act)->origin, E(G->self)->ad_pos4, 0.0f);
			// ad_spawn_arrow(self.ad_bmodel_act.origin, self.ad_pos6, 4);
			qc::ad_spawn_arrow(E(E(G->self)->ad_bmodel_act)->origin, E(G->self)->ad_pos6, 4.0f);
		}
		// self.lip = v_forward * self.ad_pos5;
		QSETF(G->self, fld::lip, 513395, qdot(G->v_forward, E(G->self)->ad_pos5));
		// if (self.lip < self.ideal_yaw) return;
		if (E(G->self)->lip < E(G->self)->ideal_yaw)
		{
			QCPP_LEAVE(); return;
		}
		// self.pos1 = self.ad_bmodel_act.origin;
	}
	v0 = E(E(G->self)->ad_bmodel_act)->origin;
	QSETV3(G->self, fld::pos1, 513404, v0);
	// self.pos2 = self.ad_bmodel_act.velocity;
	v0 = E(E(G->self)->ad_bmodel_act)->velocity;
	QSETV3(G->self, fld::pos2, 513408, v0);
	// self.ad_pos3 = self.pos1 + self.pos2;
	QSETV3(G->self, fld::ad_pos3, 513413, E(G->self)->pos1 + E(G->self)->pos2);
	// self.t_length = vlen(self.ad_pos3 - self.pos1);
	F(OFS_RETURN) = qbi::vlen(E(G->self)->ad_pos3 - E(G->self)->pos1);
	QSETF(G->self, fld::t_length, 513419, F(OFS_RETURN));
	// if (self.t_length > self.speed) {
	if (E(G->self)->t_length > E(G->self)->speed)
	{
		// if (self.message != "") {
		if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
		{
			// self.enemy = world;
			QSETI(G->self, fld::enemy, 513428, G->world);
			// if (self.ad_bmodel_act.flags & ad_FL_CLIENT) self.enemy = self.ad_bmodel_act;
			if ((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				QSETI(G->self, fld::enemy, 513436, E(G->self)->ad_bmodel_act);
				// else if (self.ad_bmodel_act.owner.flags & ad_FL_CLIENT) self.enemy = self.ad_bmodel_act.owner;
			}
			else if ((float)((int)E(E(E(G->self)->ad_bmodel_act)->owner)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				QSETI(G->self, fld::enemy, 513447, E(E(G->self)->ad_bmodel_act)->owner);
				// else self.enemy = ad_client_ent;
			}
			else
			{
				QSETI(G->self, fld::enemy, 513450, G->ad_client_ent);
				// if (!self.enemy) dprint("\b[TRIG_VEL]\b No client for centerprint!");
			}
			if (!E(G->self)->enemy)
			{
				QBUILTIN(qb::dprint, QSTR(68326, ".......... No client for centerprint!"));
				// else ad_centerprint(self.enemy, self.message);
			}
			else
			{
				qc::ad_centerprint(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->message)));
				// if (self.target != "") ad_trigger_strs(self.target, self.ad_bmodel_act);
			}
		}
		if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->target)), QI(QF(E(G->self)->ad_bmodel_act)));
		}
		// if (self.spawnflags & ad_TRIG_VELGRENADE && self.ad_bmodel_act.ad_classgroup == ad_CG_PROJGRENADES && self.dmg_take) {
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(E(G->self)->ad_bmodel_act)->ad_classgroup == G->ad_CG_PROJGRENADES;
		}
		t0 = t0 && t1;
		if (t0 && E(G->self)->dmg_take)
		{
			// self.ad_bmodel_act.think = ad_Explode_Grenade;
			QSETI(E(G->self)->ad_bmodel_act, fld::think, 513478, G->ad_Explode_Grenade);
			// self.ad_bmodel_act.nextthink = time;
			QSETF(E(G->self)->ad_bmodel_act, fld::nextthink, 513481, G->time);
		}
		// if (self.wait < 0) {
		if (E(G->self)->wait < 0.0f)
		{
			// self.ad_attack_finished = ad_LARGE_TIMER;
			QSETF(G->self, fld::ad_attack_finished, 513486, G->ad_LARGE_TIMER);
			// self.ad_estate_off();
			QCALLD(E(G->self)->ad_estate_off);
			// };
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_finished = time + self.waitmin;
		QSETF(G->self, fld::ad_attack_finished, 513493, G->time + E(G->self)->waitmin);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2183
void ad_trigger_velocity_setup ()
{
	QCPP_ENTERF(10890, 7);
	// self.ad_estate_fire = ad_trigger_velocity_fire;
	QSETI(G->self, fld::ad_estate_fire, 513496, G->ad_trigger_velocity_fire);
	// self.touch = ad_trigger_bmodel_anytouch;
	QSETI(G->self, fld::touch, 513498, G->ad_trigger_bmodel_anytouch);
	// self.delay = 0; // Reset delay variable
	QSETF(G->self, fld::delay, 513500, 0.0f);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2194
void ad_trigger_velocity ()
{
	QCPP_ENTERF(10891, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGVELOCITY;
	QSETF(G->self, fld::ad_classtype, 513508, G->ad_CT_TRIGVELOCITY);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 513510, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 513516, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// if (self.waitmin <= 0) self.waitmin = 1;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 513521, 1.0f);
	}
	// if (self.ad_waitmin2 <= 0) self.ad_waitmin2 = 1;
	if (E(G->self)->ad_waitmin2 <= 0.0f)
	{
		QSETF(G->self, fld::ad_waitmin2, 513526, 1.0f);
	}
	// if (!self.speed) self.speed = 500;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 513530, 500.0f);
	}
	// if (self.ideal_yaw <= 0) self.ideal_yaw = 0.3;
	if (E(G->self)->ideal_yaw <= 0.0f)
	{
		QSETF(G->self, fld::ideal_yaw, 513535, 0.300000012f);
	}
	// if (self.ideal_yaw > 1) self.ideal_yaw = 1;
	if (E(G->self)->ideal_yaw > 1.0f)
	{
		QSETF(G->self, fld::ideal_yaw, 513540, 1.0f);
	}
	// if (self.delay == 0) self.delay = 1;
	if (E(G->self)->delay == 0.0f)
	{
		QSETF(G->self, fld::delay, 513545, 1.0f);
	}
	// if (self.delay > 0) {
	if (E(G->self)->delay > 0.0f)
	{
		// self.think = ad_trigger_velocity_setup;
		QSETI(G->self, fld::think, 513550, G->ad_trigger_velocity_setup);
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 513554, G->time + E(G->self)->delay);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_trigger_velocity_setup();
	qc::ad_trigger_velocity_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2248
void ad_trigger_takeartifact_fire ()
{
	QCPP_ENTERF(10892, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_inv_artifact, t0;
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.ad_bmodel_act.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.health < 1) return;
	if (E(E(G->self)->ad_bmodel_act)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_inv_artifact = ad_FALSE;
	ad_inv_artifact = G->cVR_OffHand;
	// if (self.spawnflags & ad_TRIG_TAKEARTID) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if ((self.ad_bmodel_act.items & ad_IT_INVISIBILITY) ||
		t0 = (float)((int)E(E(G->self)->ad_bmodel_act)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			// (self.ad_bmodel_act.items & ad_IT_INVULNERABILITY) ||
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (self.ad_bmodel_act.items & ad_IT_SUIT) ||
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (self.ad_bmodel_act.items & ad_IT_QUAD)) {
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
		}
		if (t0 || t1)
		{
			// ad_inv_artifact = ad_TRUE;
			ad_inv_artifact = G->TRUE_;
			// ad_ResetPowerInvRing(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerInvRing(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
			// ad_ResetPowerPent(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerPent(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
			// ad_ResetPowerEnvSuit(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerEnvSuit(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
			// ad_ResetPowerQuad(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerQuad(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
		}
		// if (self.spawnflags & ad_TRIG_TAKEARTAD) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if ((self.ad_bmodel_act.ad_moditems & ad_IT_ARTSHARP) ||
		t0 = (float)((int)E(E(G->self)->ad_bmodel_act)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			// (self.ad_bmodel_act.ad_moditems & ad_IT_ARTPIERCE)) {
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
		}
		if (t0 || t1)
		{
			// ad_inv_artifact = ad_TRUE;
			ad_inv_artifact = G->TRUE_;
			// ad_ResetPowerSharp(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerSharp(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
			// ad_ResetPowerPiercer(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerPiercer(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
		}
		// if (self.spawnflags & ad_TRIG_TAKEARTVANIA) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if ((self.ad_bmodel_act.ad_moditems & ad_IT_ARTLAVASHIELD) ||
		t0 = (float)((int)E(E(G->self)->ad_bmodel_act)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			// (self.ad_bmodel_act.ad_moditems & ad_IT_ARTAIRTANK) ||
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (self.ad_bmodel_act.ad_moditems & ad_IT_ARTBLASTBELT) ||
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// (self.ad_bmodel_act.ad_moditems & ad_IT_ARTJUMPBOOTS)) {
			t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
		}
		if (t0 || t1)
		{
			// ad_inv_artifact = ad_TRUE;
			ad_inv_artifact = G->TRUE_;
			// ad_ResetPowerLavaShield(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerLavaShield(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
			// ad_ResetPowerAirTank(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerAirTank(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
			// ad_ResetPowerBlastbelt(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerBlastbelt(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
			// ad_ResetPowerJumpBoots(self.ad_bmodel_act, self.waitmin);
			qc::ad_ResetPowerJumpBoots(QI(QF(E(G->self)->ad_bmodel_act)), E(G->self)->waitmin);
		}
		// if (ad_inv_artifact) {
	}
	if (ad_inv_artifact != 0.0f)
	{
		// ad_activator = self.ad_bmodel_act;
		G->ad_activator = E(G->self)->ad_bmodel_act;
		// ad_SUB_UseTargets();
		qc::ad_SUB_UseTargets();
		// if (self.distance < time && self.noise != "") {
		if (E(G->self)->distance < G->time && QCPP_SNE(E(G->self)->noise, QSTR(53425, "")))
		{
			// self.distance = time + self.ad_waitmin3;
			QSETF(G->self, fld::distance, 513682, G->time + E(G->self)->ad_waitmin3);
			// sound (ad_activator, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
			qc::sound(G->ad_activator, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		}
		// if (self.wait < 0) {
		if (E(G->self)->wait < 0.0f)
		{
			// self.ad_attack_finished = ad_LARGE_TIMER;
			QSETF(G->self, fld::ad_attack_finished, 513693, G->ad_LARGE_TIMER);
			// self.ad_estate_off();
			QCALLD(E(G->self)->ad_estate_off);
			// };
			QCPP_LEAVE(); return;
		}
		// else self.ad_attack_finished = time + self.ad_waitmin2;
		QSETF(G->self, fld::ad_attack_finished, 513700, G->time + E(G->self)->ad_waitmin2);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2319
void ad_trigger_takeartifact ()
{
	QCPP_ENTERF(10893, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGTAKEART;
	QSETF(G->self, fld::ad_classtype, 513711, G->ad_CT_TRIGTAKEART);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 513713, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.sounds <= 0) self.sounds = 4; // Default = silence
	if (E(G->self)->sounds <= 0.0f)
	{
		QSETF(G->self, fld::sounds, 513719, 4.0f);
	}
	// ad_trigger_bmodel_sounds();    // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (self.waitmin <= 0) self.waitmin = 0;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 513725, 0.0f);
	}
	// if (self.ad_waitmin2 < 0.1) self.ad_waitmin2 = 0.1;
	if (E(G->self)->ad_waitmin2 < 0.100000001f)
	{
		QSETF(G->self, fld::ad_waitmin2, 513730, 0.100000001f);
	}
	// if (self.ad_waitmin3 < 0.1) self.ad_waitmin3 = 1;
	if (E(G->self)->ad_waitmin3 < 0.100000001f)
	{
		QSETF(G->self, fld::ad_waitmin3, 513735, 1.0f);
	}
	// if (!(self.spawnflags & ad_TRIG_TAKEARTALL))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_GRAB_GRENADE_POUCH_)))
	{
		// self.spawnflags = self.spawnflags | ad_TRIG_TAKEARTALL;
		QSETF(G->self, fld::spawnflags, 513742, (float)((int)E(G->self)->spawnflags | (int)G->VR_GRAB_GRENADE_POUCH_));
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 513748, t0);
	// self.spawnflags = self.spawnflags | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 513752, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// self.ad_estate_fire = ad_trigger_takeartifact_fire;
	QSETI(G->self, fld::ad_estate_fire, 513754, G->ad_trigger_takeartifact_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2377
void ad_trigger_giveitem_fire ()
{
	QCPP_ENTERF(10894, 3);
	float t0;
	int ad_stemp;
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.ad_bmodel_act.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.health < 1) return;
	if (E(E(G->self)->ad_bmodel_act)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.target == "") return;
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QCPP_LEAVE(); return;
	}
	// ad_stemp = self; ad_activator = self.ad_bmodel_act;
	ad_stemp = G->self;
	G->ad_activator = E(G->self)->ad_bmodel_act;
	// if (self.noise != "") sound (ad_activator, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		qc::sound(G->ad_activator, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// if (self.message != "") ad_centerprint (ad_activator, self.message);
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		qc::ad_centerprint(G->ad_activator, QI(QF(E(G->self)->message)));
	}
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::enemy, 513797, I(OFS_RETURN));
	// while(self.enemy) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->enemy) break;
		// if (self.enemy.flags & ad_FL_ITEM) {
		if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			// if (self.enemy.spawnflags & ad_ENT_STARTOFF) {
			if ((float)((int)E(E(G->self)->enemy)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// if (self.enemy.ad_touch2 != ad_SUB_Null) {
				if (E(E(G->self)->enemy)->ad_touch2 != G->ad_SUB_Null)
				{
					// other = self.ad_bmodel_act;
					G->other = E(G->self)->ad_bmodel_act;
					// ad_activator = self.ad_bmodel_act;
					G->ad_activator = E(G->self)->ad_bmodel_act;
					// self = self.enemy;
					G->self = E(G->self)->enemy;
					// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_RESPAWN);
					t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
					QSETF(G->self, fld::spawnflags, 513822, t0);
					// self.ad_respawn_time = -1;
					QSETF(G->self, fld::ad_respawn_time, 513824, -1.0f);
					// self.ad_respawn_trig = ad_FALSE;
					QSETF(G->self, fld::ad_respawn_trig, 513826, 0.0f);
					// self.spawnflags = self.spawnflags | ad_ITEM_FLOATING;
					QSETF(G->self, fld::spawnflags, 513830, (float)((int)E(G->self)->spawnflags | (int)G->FL_MONSTER_));
					// if (ad_stemp.sounds != 4) self.noise = ad_SOUND_EMPTY;
					if (E(ad_stemp)->sounds != 4.0f)
					{
						QSETI(G->self, fld::noise, 513835, G->ad_SOUND_EMPTY);
					}
					// self.ad_touch2 ();
					QCALLD(E(G->self)->ad_touch2);
					// self = ad_stemp;
					G->self = ad_stemp;
				}
				// self.enemy = find (self.enemy, targetname, self.target);
			}
		}
		QBUILTIN(qb::find, QF(E(G->self)->enemy), fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::enemy, 513844, I(OFS_RETURN));
	}
	// }
	// if (self.ad_target2 != "")
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.ad_target2, self.ad_bmodel_act);
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), QI(QF(E(G->self)->ad_bmodel_act)));
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 513853, G->ad_LARGE_TIMER);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2437
void ad_trigger_giveitems ()
{
	QCPP_ENTERF(10895, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGGIVEITEM;
	QSETF(G->self, fld::ad_classtype, 513864, G->ad_CT_TRIGGIVEITEM);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 513866, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.sounds == 0) self.sounds = 4; // Default = silence
	if (E(G->self)->sounds == 0.0f)
	{
		QSETF(G->self, fld::sounds, 513872, 4.0f);
	}
	// ad_trigger_bmodel_sounds();    // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// self.wait = -1;
	QSETF(G->self, fld::wait, 513875, -1.0f);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 513881, t0);
	// self.spawnflags = self.spawnflags | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 513885, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// self.ad_estate_fire = ad_trigger_giveitem_fire;
	QSETI(G->self, fld::ad_estate_fire, 513887, G->ad_trigger_giveitem_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2479
void ad_trigger_fog_fire ()
{
	QCPP_ENTERF(10896, 4);
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_fog_active) {
	if (!QI(G->ad_fog_active))
	{
		// if (self.ad_pain_finished < time) {
		if (E(G->self)->ad_pain_finished < G->time)
		{
			// dprint("\b[FOG]\b Missing density + colour on worldspawn!\n");
			QBUILTIN(qb::dprint, QSTR(68327, "..... Missing density + colour on worldspawn!\n"));
			// dprint("\b[FOG]\b First fog blend requires worldspawn setup\n");
			QBUILTIN(qb::dprint, QSTR(68328, "..... First fog blend requires worldspawn setup\n"));
		}
		// self.ad_pain_finished = time + 1;
		QSETF(G->self, fld::ad_pain_finished, 513909, G->time + 1.0f);
	}
	// if (self.lefty > 0) {
	if (E(G->self)->lefty > 0.0f)
	{
		// if (self.lefty == 2) self.fog_density = random()*10;
		if (E(G->self)->lefty == 2.0f)
		{
			t0 = qbi::random() * 10.0f;
			QSETF(G->self, fld::fog_density, 513919, t0);
			// else self.fog_density = random();
		}
		else
		{
			F(OFS_RETURN) = qbi::random();
			QSETF(G->self, fld::fog_density, 513923, F(OFS_RETURN));
			// self.ad_fog_colour_x = random();
		}
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::ad_fog_colour_x, 513926, F(OFS_RETURN));
		// self.ad_fog_colour_y = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::ad_fog_colour_y, 513929, F(OFS_RETURN));
		// self.ad_fog_colour_z = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::ad_fog_colour_z, 513932, F(OFS_RETURN));
		// self.speed = 1 + random()*4;
		t0 = qbi::random() * 4.0f;
		QSETF(G->self, fld::speed, 513937, 1.0f + t0);
		// if (ad_developer > 0) {
		if (G->ad_developer > 0.0f)
		{
			// dprint("[FOG] DRGB (");
			QBUILTIN(qb::dprint, QSTR(68329, "[FOG] DRGB ("));
			// ad_lftos(self.owner, self.fog_density, 2,3, ad_BUFFER_DPRINT); dprint(")(");
			qc::ad_lftos(QI(QF(E(G->self)->owner)), E(G->self)->fog_density, 2.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			QBUILTIN(qb::dprint, QSTR(67234, ")("));
			// ad_lftos(self.owner, self.ad_fog_colour_x, 1,3, ad_BUFFER_DPRINT); dprint(" ");
			qc::ad_lftos(QI(QF(E(G->self)->owner)), E(G->self)->ad_fog_colour.x, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			QBUILTIN(qb::dprint, QSTR(53739, " "));
			// ad_lftos(self.owner, self.ad_fog_colour_y, 1,3, ad_BUFFER_DPRINT); dprint(" ");
			qc::ad_lftos(QI(QF(E(G->self)->owner)), E(G->self)->ad_fog_colour.y, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			QBUILTIN(qb::dprint, QSTR(53739, " "));
			// ad_lftos(self.owner, self.ad_fog_colour_z, 1,3, ad_BUFFER_DPRINT); dprint(")\n");
			qc::ad_lftos(QI(QF(E(G->self)->owner)), E(G->self)->ad_fog_colour.z, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		}
		// ad_fade_fog(self.fog_density, self.ad_fog_colour, self.speed);
	}
	qc::ad_fade_fog(E(G->self)->fog_density, E(G->self)->ad_fog_colour, E(G->self)->speed);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.wait > 0) {
	if (E(G->self)->wait > 0.0f)
	{
		// if (self.wait < self.speed) self.wait = self.speed + 0.1;
		if (E(G->self)->wait < E(G->self)->speed)
		{
			QSETF(G->self, fld::wait, 513989, E(G->self)->speed + 0.100000001f);
		}
		// self.ad_attack_finished = time + self.wait;
		QSETF(G->self, fld::ad_attack_finished, 513993, G->time + E(G->self)->wait);
		// self.nextthink = self.ad_attack_finished;
		QSETF(G->self, fld::nextthink, 513996, E(G->self)->ad_attack_finished);
		// self.think = self.ad_estate_on;
		QSETI(G->self, fld::think, 513999, E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 514002, G->ad_LARGE_TIMER);
	// self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2536
void ad_trigger_fog_waitforcontrol ()
{
	QCPP_ENTERF(10897, 2);
	float t0;
	// if (ad_fog_control && ad_fog_active) {
	if (QF(G->ad_fog_control) && G->ad_fog_active)
	{
		// self.ad_estate_fire = ad_trigger_fog_fire;
		QSETI(G->self, fld::ad_estate_fire, 514009, G->ad_trigger_fog_fire);
		// ad_trigger_bmodel_setup();
		qc::ad_trigger_bmodel_setup();
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_trigger_fog_waitforcontrol;
	QSETI(G->self, fld::think, 514013, G->ad_trigger_fog_waitforcontrol);
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 514018, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2550
void ad_trigger_fog ()
{
	QCPP_ENTERF(10898, 1);
	float t0, t1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGFOG;
	QSETF(G->self, fld::ad_classtype, 514029, G->ad_CT_TRIGFOG);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 514031, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.speed == 0) self.speed = 2;
	if (E(G->self)->speed == 0.0f)
	{
		QSETF(G->self, fld::speed, 514037, 2.0f);
	}
	// if (self.speed < ad_FADEFOG_TIME) self.speed = ad_FADEFOG_TIME;
	if (E(G->self)->speed < G->VR_MELEE_FREE_GRIP_)
	{
		QSETF(G->self, fld::speed, 514042, G->VR_MELEE_FREE_GRIP_);
	}
	// if (self.wait == 0) self.wait = 2;
	if (E(G->self)->wait == 0.0f)
	{
		QSETF(G->self, fld::wait, 514047, 2.0f);
	}
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 514049, 0.0f);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 514055));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (self.fog_density == -10) self.lefty = 1;  // Density 0-1
	if (E(G->self)->fog_density == -10.0f)
	{
		QSETF(G->self, fld::lefty, 514060, 1.0f);
		// else if (self.fog_density == -20) self.lefty = 2; // Density 0-10
	}
	else if (E(G->self)->fog_density == -20.0f)
	{
		QSETF(G->self, fld::lefty, 514066, 2.0f);
		// else self.lefty = 0;
	}
	else
	{
		QSETF(G->self, fld::lefty, 514069, 0.0f);
		// if (self.fog_density < 0) self.fog_density = 0;
	}
	if (E(G->self)->fog_density < 0.0f)
	{
		QSETF(G->self, fld::fog_density, 514074, 0.0f);
		// else if (self.fog_density == 0) self.fog_density = ad_DEF_FOGDEN;
	}
	else if (E(G->self)->fog_density == 0.0f)
	{
		QSETF(G->self, fld::fog_density, 514080, G->VR_MELEE_RELOAD_FROM_);
	}
	// if (self.ad_fog_colour_x < 0 || self.ad_fog_colour_y < 0 || self.ad_fog_colour_z < 0)
	t0 = E(G->self)->ad_fog_colour.x < 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_fog_colour.y < 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_fog_colour.z < 0.0f;
	}
	if (t0 || t1)
	{
		// self.ad_fog_colour = '0 0 0';
		QSETV3(G->self, fld::ad_fog_colour_x, 514093, glm::vec3(0.0f, 0.0f, 0.0f));
		// else if (ad_CheckZeroVector(self.ad_fog_colour)) self.ad_fog_colour = ad_DEF_FOGCOL;
	}
	else
	{
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_fog_colour) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::ad_fog_colour_x, 514100, G->ad_DEF_FOGCOL);
		}
		// ad_trigger_fog_waitforcontrol();
	}
	qc::ad_trigger_fog_waitforcontrol();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2601
void ad_trigger_skyfog_fire ()
{
	QCPP_ENTERF(10899, 4);
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_skyfog_active) {
	if (!QI(G->ad_skyfog_active))
	{
		// if (self.ad_pain_finished < time) {
		if (E(G->self)->ad_pain_finished < G->time)
		{
			// dprint("\b[SKYFOG]\b Missing density on worldspawn!\n");
			QBUILTIN(qb::dprint, QSTR(68330, "........ Missing density on worldspawn!\n"));
			// dprint("\b[SKYFOG]\b First fog blend requires worldspawn setup\n");
			QBUILTIN(qb::dprint, QSTR(68331, "........ First fog blend requires worldspawn setup\n"));
		}
		// self.ad_pain_finished = time + 1;
		QSETF(G->self, fld::ad_pain_finished, 514122, G->time + 1.0f);
	}
	// if (self.lefty > 0) {
	if (E(G->self)->lefty > 0.0f)
	{
		// self.ad_skyfog_density = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::ad_skyfog_density, 514128, F(OFS_RETURN));
		// self.speed = 1 + random();
		t0 = 1.0f + qbi::random();
		QSETF(G->self, fld::speed, 514132, t0);
		// if (ad_developer > 0) {
		if (G->ad_developer > 0.0f)
		{
			// dprint("[SKYFOG] Density (");
			QBUILTIN(qb::dprint, QSTR(68332, "[SKYFOG] Density ("));
			// ad_lftos(self.owner, self.ad_skyfog_density, 1,3, ad_BUFFER_DPRINT); dprint(")\n");
			qc::ad_lftos(QI(QF(E(G->self)->owner)), E(G->self)->ad_skyfog_density, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		}
		// ad_fade_skyfog(self.ad_skyfog_density, self.speed);
	}
	qc::ad_fade_skyfog(E(G->self)->ad_skyfog_density, E(G->self)->speed);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.wait > 0) {
	if (E(G->self)->wait > 0.0f)
	{
		// if (self.wait < self.speed) self.wait = self.speed + 0.1;
		if (E(G->self)->wait < E(G->self)->speed)
		{
			QSETF(G->self, fld::wait, 514159, E(G->self)->speed + 0.100000001f);
		}
		// self.ad_attack_finished = time + self.wait;
		QSETF(G->self, fld::ad_attack_finished, 514163, G->time + E(G->self)->wait);
		// self.nextthink = self.ad_attack_finished;
		QSETF(G->self, fld::nextthink, 514166, E(G->self)->ad_attack_finished);
		// self.think = self.ad_estate_on;
		QSETI(G->self, fld::think, 514169, E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 514172, G->ad_LARGE_TIMER);
	// self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2650
void ad_trigger_skyfog_waitforcontrol ()
{
	QCPP_ENTERF(10900, 2);
	float t0;
	// if (ad_skyfog_control && ad_skyfog_active) {
	if (QF(G->ad_skyfog_control) && G->ad_skyfog_active)
	{
		// self.ad_estate_fire = ad_trigger_skyfog_fire;
		QSETI(G->self, fld::ad_estate_fire, 514179, G->ad_trigger_skyfog_fire);
		// ad_trigger_bmodel_setup();
		qc::ad_trigger_bmodel_setup();
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_trigger_skyfog_waitforcontrol;
	QSETI(G->self, fld::think, 514183, G->ad_trigger_skyfog_waitforcontrol);
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 514188, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2664
void ad_trigger_skyfog ()
{
	QCPP_ENTERF(10901, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_notouch()) return; // NO touch + NO targetname!
	t0 = qc::ad_check_bmodel_notouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGSKYFOG;
	QSETF(G->self, fld::ad_classtype, 514199, G->ad_CT_TRIGSKYFOG);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 514201, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.speed == 0) self.speed = 2;
	if (E(G->self)->speed == 0.0f)
	{
		QSETF(G->self, fld::speed, 514207, 2.0f);
	}
	// if (self.speed < ad_FADEFOG_TIME) self.speed = ad_FADEFOG_TIME;
	if (E(G->self)->speed < G->VR_MELEE_FREE_GRIP_)
	{
		QSETF(G->self, fld::speed, 514212, G->VR_MELEE_FREE_GRIP_);
	}
	// if (self.wait == 0) self.wait = 2;
	if (E(G->self)->wait == 0.0f)
	{
		QSETF(G->self, fld::wait, 514217, 2.0f);
	}
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 514219, 0.0f);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_MONSTERS);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::spawnflags, 514225, t0);
	// if (self.ad_skyfog_density == -10) self.lefty = 1; // Density 0-1
	if (E(G->self)->ad_skyfog_density == -10.0f)
	{
		QSETF(G->self, fld::lefty, 514230, 1.0f);
		// else self.lefty = 0;
	}
	else
	{
		QSETF(G->self, fld::lefty, 514233, 0.0f);
		// if (self.ad_skyfog_density < 0) self.ad_skyfog_density = 0;
	}
	if (E(G->self)->ad_skyfog_density < 0.0f)
	{
		QSETF(G->self, fld::ad_skyfog_density, 514238, 0.0f);
		// else if (self.ad_skyfog_density == 0) self.ad_skyfog_density = ad_DEF_SKYFOGDEN;
	}
	else if (E(G->self)->ad_skyfog_density == 0.0f)
	{
		QSETF(G->self, fld::ad_skyfog_density, 514244, G->cVR_Forcegrab_AfterFoe);
	}
	// ad_trigger_skyfog_waitforcontrol();
	qc::ad_trigger_skyfog_waitforcontrol();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2708
void ad_trigger_monsternojump_fire ()
{
	QCPP_ENTERF(10902, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.ad_bmodel_act.flags & ad_FL_MONSTER)) return;
	if (!QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_MONSTER_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise1 != "") {
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		// if (self.ad_bmodel_act.classname != self.noise1) return;
		if (QI(QCPP_SNE(E(E(G->self)->ad_bmodel_act)->classname, E(G->self)->noise1)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.target != "") {
	}
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.target, ad_activator);
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->ad_activator);
		// self.target = "";
		QSETI(G->self, fld::target, 514277, QSTR(53425, ""));
	}
	// self.ad_bmodel_act.jump_flag = time + self.delay;
	QSETF(E(G->self)->ad_bmodel_act, fld::jump_flag, 514282, G->time + E(G->self)->delay);
	// self.ad_attack_finished = time + self.waitmin;
	QSETF(G->self, fld::ad_attack_finished, 514286, G->time + E(G->self)->waitmin);
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 514291, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2742
void ad_trigger_monsternojump ()
{
	QCPP_ENTERF(10903, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGNOJUMP;
	QSETF(G->self, fld::ad_classtype, 514300, G->ad_CT_TRIGNOJUMP);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 514302, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (!self.delay) self.delay = 0.5;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 514307, 0.5f);
	}
	// if (!self.waitmin) self.waitmin = 0.1;
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 514311, 0.100000001f);
	}
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 514316, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// self.ad_estate_fire = ad_trigger_monsternojump_fire;
	QSETI(G->self, fld::ad_estate_fire, 514318, G->ad_trigger_monsternojump_fire);
	// self.touch = ad_trigger_bmodel_anytouch;
	QSETI(G->self, fld::touch, 514320, G->ad_trigger_bmodel_anytouch);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2763
void ad_trigger_nomonjump ()
{
	QCPP_ENTERF(10904, 1);
	// void() ad_trigger_nomonjump = { ad_trigger_monsternojump(); };
	QCPP_CALL(514324, 0, qct::ad_trigger_monsternojump);
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2779
void ad_trigger_monsterdrop_use ()
{
	QCPP_ENTERF(10905, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.target == "") return;
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_oldenemy = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::ad_oldenemy, 514343, I(OFS_RETURN));
	// while (self.ad_oldenemy) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->ad_oldenemy) break;
		// if (self.ad_oldenemy.flags & ad_FL_MONSTER) {
		if ((float)((int)E(E(G->self)->ad_oldenemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (!(self.ad_oldenemy.flags & (ad_FL_FLY || ad_FL_SWIM))) {
			if (!QI((float)((int)E(E(G->self)->ad_oldenemy)->flags & (int)1.0f)))
			{
				// if (self.ad_oldenemy.flags & ad_FL_ONGROUND) {
				if ((float)((int)E(E(G->self)->ad_oldenemy)->flags & (int)G->FL_ONGROUND_) != 0.0f)
				{
					// self.ad_oldenemy.flags = self.ad_oldenemy.flags - ad_FL_ONGROUND;
					QSETF(E(G->self)->ad_oldenemy, fld::flags, 514365, E(E(G->self)->ad_oldenemy)->flags - G->FL_ONGROUND_);
					// self.ad_oldenemy.velocity_z = self.height;
					QSETF(E(G->self)->ad_oldenemy, fld::velocity_z, 514369, E(G->self)->height);
				}
				// self.ad_oldenemy = find(self.ad_oldenemy, targetname, self.target);
			}
		}
		QBUILTIN(qb::find, QF(E(G->self)->ad_oldenemy), fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::ad_oldenemy, 514375, I(OFS_RETURN));
	}
	// }
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 514381, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2811
void ad_trigger_monsterdrop ()
{
	QCPP_ENTERF(10906, 5);
	// self.ad_classtype = ad_CT_TRIGMONDROP;
	QSETF(G->self, fld::ad_classtype, 514386, G->ad_CT_TRIGMONDROP);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 514388, G->ad_CG_TARGETS);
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
	// if (!self.height) self.height = 50;
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 514400, 50.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 514405, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monsterdrop_use;
	QSETI(G->self, fld::ad_estate_use, 514407, G->ad_trigger_monsterdrop_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 514409, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2851
void ad_trigger_monsterjump_fire ()
{
	QCPP_ENTERF(10907, 4);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.ad_spawnstatue) return;
	if (E(E(G->self)->ad_bmodel_act)->ad_spawnstatue != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.jump_flag > time) return;
	if (E(E(G->self)->ad_bmodel_act)->jump_flag > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.ad_bodyonflr == ad_MON_ONFLR) return;
	if (QCPP_SEQ(E(E(G->self)->ad_bmodel_act)->ad_bodyonflr, G->ad_MON_ONFLR))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.ad_ignore_monjump > 0) return;
	if (E(E(G->self)->ad_bmodel_act)->ad_ignore_monjump > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_CheckZeroVector(self.ad_movedir2)) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_movedir2);
	if (!QI(t0))
	{
		// makevectors (self.ad_bmodel_act.angles);
		QBUILTIN(qb::makevectors, E(E(G->self)->ad_bmodel_act)->angles);
		// if (v_forward * self.ad_movedir2 < 0) return;
		if (qdot(G->v_forward, E(G->self)->ad_movedir2) < 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (!(self.ad_bmodel_act.flags & ad_FL_MONSTER)) return;
	}
	if (!QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_MONSTER_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.spawnflags & ad_TRIG_MONJUMPFLY) && self.ad_bmodel_act.flags & ad_FL_FLY) return;
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (QI(t0))
	{
		t1 = QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->TRUE_));
	}
	if (t0 && QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.spawnflags & ad_TRIG_MONJUMPSWIM) && self.ad_bmodel_act.flags & ad_FL_SWIM) return;
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (QI(t0))
	{
		t1 = QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->VR_ATT_DAGGER_));
	}
	if (t0 && QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise1 != "") {
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		// if (self.ad_bmodel_act.classname != self.noise1) return;
		t1 = E(G->self)->noise1;
		if (QI(QCPP_SNE(E(E(G->self)->ad_bmodel_act)->classname, t1)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_bmodel_act.ad_classtype == ad_CT_MONDROLE && !self.ad_bmodel_act.ad_attack_rage) return;
		t0 = E(E(G->self)->ad_bmodel_act)->ad_classtype == G->ad_CT_MONDROLE;
		if (QI(t0))
		{
			t1 = QI(!E(E(G->self)->ad_bmodel_act)->ad_attack_rage);
		}
		if (t0 && QF(t1))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.target != "") {
	}
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.target, ad_activator);
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->ad_activator);
		// self.target = "";
		QSETI(G->self, fld::target, 514503, QSTR(53425, ""));
	}
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, ad_activator);
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->ad_activator);
	}
	// if (self.ad_bmodel_act.flags & ad_FL_FLY || self.ad_bmodel_act.flags & ad_FL_SWIM) {
	t0 = (float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->TRUE_);
	t1 = QI(t0 != 0.0f);
	if (!t1)
	{
		t1 = QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->VR_ATT_DAGGER_));
	}
	if (t0 || QF(t1))
	{
		// self.ad_bmodel_act.velocity = self.movedir * self.speed;
		v0 = E(G->self)->movedir * E(G->self)->speed;
		QSETV3(E(G->self)->ad_bmodel_act, fld::velocity_x, 514525, v0);
		// else {
		// self.ad_bmodel_act.velocity_x = self.movedir_x * self.speed;
	}
	else
	{
		t1 = QI(E(G->self)->movedir.x * E(G->self)->speed);
		QSETF(E(G->self)->ad_bmodel_act, fld::velocity_x, 514532, QF(t1));
		// self.ad_bmodel_act.velocity_y = self.movedir_y * self.speed;
		t1 = QI(E(G->self)->movedir.y * E(G->self)->speed);
		QSETF(E(G->self)->ad_bmodel_act, fld::velocity_y, 514538, QF(t1));
		// if (self.ad_bmodel_act.flags & ad_FL_ONGROUND ) {
		if ((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.ad_bmodel_act.flags = self.ad_bmodel_act.flags - ad_FL_ONGROUND;
			QSETF(E(G->self)->ad_bmodel_act, fld::flags, 514549, E(E(G->self)->ad_bmodel_act)->flags - G->FL_ONGROUND_);
			// self.ad_bmodel_act.velocity_z = self.height;
			QSETF(E(G->self)->ad_bmodel_act, fld::velocity_z, 514553, E(G->self)->height);
		}
		// if (self.wait < 0) {
	}
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 514558, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2916
void ad_trigger_monsterjump ()
{
	QCPP_ENTERF(10908, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGMONJUMP;
	QSETF(G->self, fld::ad_classtype, 514567, G->ad_CT_TRIGMONJUMP);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 514569, G->ad_CG_TRIGGERS);
	// if (!ad_CheckZeroVector(self.mangle)) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->mangle);
	if (!QI(t0))
	{
		// makevectors (self.mangle);
		QBUILTIN(qb::makevectors, E(G->self)->mangle);
		// self.ad_movedir2 = v_forward;
		QSETV3(G->self, fld::ad_movedir2, 514577, G->v_forward);
		// else self.ad_movedir2 = '0 0 0';
	}
	else
	{
		QSETV3(G->self, fld::ad_movedir2, 514580, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (self.angles_y == 0) self.angles_y = 360;
	}
	if (E(G->self)->angles.y == 0.0f)
	{
		QSETF(G->self, fld::angles_y, 514585, 360.0f);
	}
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (!self.speed) self.speed = 200;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 514590, 200.0f);
	}
	// if (!self.height) self.height = 200;
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 514594, 200.0f);
	}
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 514599, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// self.ad_estate_fire = ad_trigger_monsterjump_fire;
	QSETI(G->self, fld::ad_estate_fire, 514601, G->ad_trigger_monsterjump_fire);
	// self.touch = ad_trigger_bmodel_anytouch;
	QSETI(G->self, fld::touch, 514603, G->ad_trigger_bmodel_anytouch);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.ad_angletarget = self.target;
		QSETI(G->self, fld::ad_angletarget, 514610, E(G->self)->target);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::nextthink, 514615, t0);
		// self.think = ad_TargetMovedirReturn;
		QSETI(G->self, fld::think, 514617, G->ad_TargetMovedirReturn);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2954
void ad_trigger_drolejump ()
{
	QCPP_ENTERF(10909, 3);
	// self.noise1 = "monster_drole";
	QSETI(G->self, fld::noise1, 514620, QSTR(57104, "monster_drole"));
	// ad_trigger_monsterjump();
	qc::ad_trigger_monsterjump();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:2975
void ad_trigger_monsterturret_fire ()
{
	QCPP_ENTERF(10910, 4);
	float t0;
	int ad_tself;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return; // trigger_once functionality
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.ad_bmodel_act.flags & ad_FL_MONSTER)) return; // ONLY Monsters!
	if (!QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_MONSTER_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.health < 1) return;  // Dead things cannot be turrets!
	if (E(E(G->self)->ad_bmodel_act)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.ad_movespeed < 0) return; // Already a turret!?!
	if (E(E(G->self)->ad_bmodel_act)->ad_movespeed < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_bmodel_act.enemy) return;   // This is a combat node only
	if (!E(E(G->self)->ad_bmodel_act)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.ad_turretactive) return; // Already using a turret position
	if (E(E(G->self)->ad_bmodel_act)->ad_turretactive)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_bmodel_act.ad_th_missile) return; // Only works if got range attack
	if (!E(E(G->self)->ad_bmodel_act)->ad_th_missile)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise1 != "") { if (self.noise1 != self.ad_bmodel_act.classname) return; }
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		if (QI(QCPP_SNE(E(G->self)->noise1, E(E(G->self)->ad_bmodel_act)->classname)))
		{
			QCPP_LEAVE(); return;
		}
		// ad_tself = self;
	}
	ad_tself = G->self;
	// self = self.ad_bmodel_act; other = ad_tself;
	G->self = E(G->self)->ad_bmodel_act;
	G->other = ad_tself;
	// if (ad_visible(self.enemy) && ad_infront(self.enemy)) {
	t0 = qc::ad_visible(QI(QF(E(G->self)->enemy)));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(E(G->self)->enemy)));
	}
	if (t0 && F(OFS_RETURN))
	{
		// self.ad_turretactive = other;
		QSETI(G->self, fld::ad_turretactive, 514681, G->other);
	}
	// self = ad_tself;
	G->self = ad_tself;
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 514687, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3010
void ad_trigger_monsterturret ()
{
	QCPP_ENTERF(10911, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGMONTURRET;
	QSETF(G->self, fld::ad_classtype, 514696, G->ad_CT_TRIGMONTURRET);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 514698, G->ad_CG_TRIGGERS);
	// if (self.angles_y == 0) self.angles_y = 360;
	if (E(G->self)->angles.y == 0.0f)
	{
		QSETF(G->self, fld::angles_y, 514703, 360.0f);
	}
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.count < 0) self.count = -1;
	if (E(G->self)->count < 0.0f)
	{
		QSETF(G->self, fld::count, 514709, -1.0f);
		// else if (self.count == 0 || self.count > 1) self.count = 0.25;
	}
	else
	{
		if (E(G->self)->count == 0.0f || E(G->self)->count > 1.0f)
		{
			QSETF(G->self, fld::count, 514719, 0.25f);
		}
		// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	}
	QSETF(G->self, fld::spawnflags, 514724, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// self.ad_estate_fire = ad_trigger_monsterturret_fire;
	QSETI(G->self, fld::ad_estate_fire, 514726, G->ad_trigger_monsterturret_fire);
	// self.touch = ad_trigger_bmodel_anytouch;
	QSETI(G->self, fld::touch, 514728, G->ad_trigger_bmodel_anytouch);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3055
void ad_trigger_hurt_fire ()
{
	QCPP_ENTERF(10912, 3);
	float t0, t1;
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.takedamage == ad_DAMAGE_NO) return;
	if (E(E(G->self)->ad_bmodel_act)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_HURTMONSTER && !(self.ad_bmodel_act.flags & ad_FL_MONSTER)) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_HURTFALLING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (!(self.ad_bmodel_act.flags & ad_FL_MONSTER) &&
		t0 = !(float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_MONSTER_);
		if (QI(t0))
		{
			// !(self.ad_bmodel_act.flags & ad_FL_CLIENT)) return;
			t1 = !(float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_);
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_bmodel_act.flags & ad_FL_ONGROUND) return;
		if ((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_bmodel_act.health < 1) return;
		if (E(E(G->self)->ad_bmodel_act)->health < 1.0f)
		{
			QCPP_LEAVE(); return;
		}
		// if (fabs(self.ad_bmodel_act.velocity_z) < self.speed) return;
		if (qbi::fabs(E(E(G->self)->ad_bmodel_act)->velocity.z) < E(G->self)->speed)
		{
			QCPP_LEAVE(); return;
		}
		// if (ad_trigger_check_body(self.ad_bmodel_act,ad_DEAD_EXPLODE)) return;
	}
	t0 = qc::ad_trigger_check_body(QI(QF(E(G->self)->ad_bmodel_act)), G->AID_LAVA_NAILS_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_bmodel_act.flags & ad_FL_CLIENT && self.ad_bmodel_act.flags & ad_FL_GODMODE) return;
	t0 = (float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + self.wait;
	QSETF(G->self, fld::ad_attack_finished, 514805, G->time + E(G->self)->wait);
	// self.dmg = ad_trigger_dmgquery();
	F(OFS_RETURN) = qc::ad_trigger_dmgquery();
	QSETF(G->self, fld::dmg, 514808, F(OFS_RETURN));
	// ad_T_Damage (self.ad_bmodel_act, self, self, self.dmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->ad_bmodel_act)), G->self, G->self, E(G->self)->dmg, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3088
void ad_trigger_hurt_on ()
{
	QCPP_ENTERF(10913, 8);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 514817, G->TRUE_);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 514819, G->TRUE_);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// ad_trigger_spawn_bubbles();
	qc::ad_trigger_spawn_bubbles();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3099
void ad_trigger_hurt ()
{
	QCPP_ENTERF(10914, 1);
	float t0, t1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_bmodel_modver()) return; // Check mod version correct
	t0 = qc::ad_check_bmodel_modver() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGHURT;
	QSETF(G->self, fld::ad_classtype, 514835, G->ad_CT_TRIGHURT);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 514837, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// ad_trigger_dmgsetup(5); // Setup default dmg
	qc::ad_trigger_dmgsetup(5.0f);
	// if (self.wait <= 0) self.wait = 1;
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 514845, 1.0f);
	}
	// if (self.spawnflags & ad_TRIG_SPAWNBUBBLES) ad_trigger_setup_bubbles();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_trigger_setup_bubbles();
	}
	// if (self.spawnflags & ad_TRIG_HURTFALLING && self.speed < 1) self.speed = 300;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->speed < 1.0f;
	}
	if (t0 && t1)
	{
		QSETF(G->self, fld::speed, 514860, 300.0f);
	}
	// self.spawnflags = self.spawnflags | ad_TRIG_ALWAYTOUCH | ad_TRIG_NODAMAGE;
	QSETF(G->self, fld::spawnflags, 514865, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 514870, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_trigger_hurt_on;
	QSETI(G->self, fld::ad_estate_on, 514872, G->ad_trigger_hurt_on);
	// self.ad_estate_off = ad_trigger_bmodel_off;
	QSETI(G->self, fld::ad_estate_off, 514874, G->ad_trigger_bmodel_off);
	// self.ad_estate_disable = ad_trigger_bmodel_disable;
	QSETI(G->self, fld::ad_estate_disable, 514876, G->ad_trigger_bmodel_disable);
	// if (self.dmg > 0) {
	if (E(G->self)->dmg > 0.0f)
	{
		// self.ad_estate_fire = ad_trigger_hurt_fire;
		QSETI(G->self, fld::ad_estate_fire, 514881, G->ad_trigger_hurt_fire);
		// self.touch = ad_trigger_bmodel_anytouch;
		QSETI(G->self, fld::touch, 514883, G->ad_trigger_bmodel_anytouch);
	}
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

// ad/ad_triggers.qc:3162
void ad_trigger_heal_touch ()
{
	QCPP_ENTERF(10915, 4);
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;  // Function off/disabled
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return; // Touch blocked (temporary)
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return; // Only works with clients
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1 ) return;    // Cannot heal, target is dead
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;    // Run out of health
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + self.wait;
	QSETF(G->self, fld::ad_attack_finished, 514918, G->time + E(G->self)->wait);
	// if (!ad_T_Heal(other, self.healamount, 0)) return;
	t0 = qc::ad_T_Heal(G->other, E(G->self)->healamount, 0.0f);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// sound (other, ad_CHAN_BODY, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	// if (self.max_health > 0) self.health = self.health - self.healamount;
	if (E(G->self)->max_health > 0.0f)
	{
		t0 = E(G->self)->health - E(G->self)->healamount;
		QSETF(G->self, fld::health, 514939, t0);
	}
	// if (self.health < 1) {
	if (E(G->self)->health < 1.0f)
	{
		// if (self.lip < 2) ad_centerprint (other, self.ad_message2);
		if (E(G->self)->lip < 2.0f)
		{
			qc::ad_centerprint(G->other, QI(QF(E(G->self)->ad_message2)));
		}
		// if (self.ad_target2 != "") {ad_trigger_strs(self.ad_target2, other);self.ad_target2 = "";}
		if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->other);
			QSETI(G->self, fld::ad_target2, 514956, QSTR(53425, ""));
		}
		// ad_entity_state_off();
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.target != "") {ad_trigger_strs(self.target, other);self.target = "";}
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->other);
		QSETI(G->self, fld::target, 514966, QSTR(53425, ""));
	}
	// if (!self.lip) ad_centerprint (other, self.message);
	if (!QI(E(G->self)->lip))
	{
		qc::ad_centerprint(G->other, QI(QF(E(G->self)->message)));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3199
void ad_trigger_heal_on ()
{
	QCPP_ENTERF(10916, 3);
	// if (self.health > 0) {
	if (E(G->self)->health > 0.0f)
	{
		// self.ad_estate = ad_ESTATE_ON;
		QSETF(G->self, fld::ad_estate, 514977, G->TRUE_);
		// self.solid = ad_SOLID_TRIGGER;
		QSETF(G->self, fld::solid, 514979, G->TRUE_);
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// ad_trigger_spawn_bubbles();
		qc::ad_trigger_spawn_bubbles();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3212
void ad_trigger_heal_reset ()
{
	QCPP_ENTERF(10917, 3);
	// if (self.max_health > 0) {
	if (E(G->self)->max_health > 0.0f)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 514991, E(G->self)->max_health);
		// if (self.noise1 != "") self.target = self.noise1;
		if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
		{
			QSETI(G->self, fld::target, 514997, E(G->self)->noise1);
		}
		// if (self.noise2 != "") self.ad_target2 = self.noise2;
		if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
		{
			QSETI(G->self, fld::ad_target2, 515003, E(G->self)->noise2);
		}
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3224
void ad_trigger_heal ()
{
	QCPP_ENTERF(10918, 1);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGHEAL;
	QSETF(G->self, fld::ad_classtype, 515012, G->ad_CT_TRIGHEAL);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 515014, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (self.sounds == 2) self.noise = ad_SOUND_HEAL25;
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 2:
		QSETI(G->self, fld::noise, 515020, G->ad_SOUND_HEAL25);
		// else if (self.sounds == 3) self.noise = ad_SOUND_HEAL100;
		break;
	case 3:
		QSETI(G->self, fld::noise, 515026, G->ad_SOUND_HEAL100);
		// else if (self.sounds == 4) self.noise = ad_SOUND_RESPAWN;
		break;
	case 4:
		QSETI(G->self, fld::noise, 515032, G->ad_SOUND_RESPAWN);
		// else if (self.sounds == 5 && self.noise == "") self.noise = ad_SOUND_HEAL15;
		break;
	default:
		t0 = E(G->self)->sounds == 5.0f;
		if (QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")));
		}
		if (t0 && QF(t1))
		{
			QSETI(G->self, fld::noise, 515042, G->ad_SOUND_HEAL15);
			// else self.noise = ad_SOUND_HEAL15;
		}
		else
		{
			QSETI(G->self, fld::noise, 515045, G->ad_SOUND_HEAL15);
			// precache_sound(self.noise);
		}
		break;
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// if (self.spawnflags & ad_TRIG_SPAWNBUBBLES) ad_trigger_setup_bubbles();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_trigger_setup_bubbles();
	}
	// if (!self.wait) self.wait = 1;     // Default trigger time
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 515058, 1.0f);
	}
	// if (self.healamount < 1) self.healamount = 10; // Quantity to heal each touch trigger
	if (E(G->self)->healamount < 1.0f)
	{
		QSETF(G->self, fld::healamount, 515063, 10.0f);
	}
	// if (!self.max_health) self.max_health = 50;  // Default max healing
	if (!QI(E(G->self)->max_health))
	{
		QSETF(G->self, fld::max_health, 515067, 50.0f);
	}
	// if (self.max_health > 0 && self.max_health < self.healamount)
	t0 = E(G->self)->max_health > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->max_health < E(G->self)->healamount);
	}
	if (t0 && QF(t1))
	{
		// self.healamount = self.max_health;
		QSETF(G->self, fld::healamount, 515078, E(G->self)->max_health);
	}
	// if (self.max_health < 0) self.health = 100;  // max < 0 = Infinite healing
	if (E(G->self)->max_health < 0.0f)
	{
		QSETF(G->self, fld::health, 515083, 100.0f);
		// else self.health = self.max_health;    // Reset total ready
	}
	else
	{
		QSETF(G->self, fld::health, 515087, E(G->self)->max_health);
		// if (!self.message) self.message = "You feel the effects of the healing pool";
	}
	if (QCPP_SNOT(E(G->self)->message))
	{
		QSETI(G->self, fld::message, 515092, QSTR(68333, "You feel the effects of the healing pool"));
	}
	// if (!self.ad_message2) self.ad_message2 = "The Healing Pool has expired!";
	if (QCPP_SNOT(E(G->self)->ad_message2))
	{
		QSETI(G->self, fld::ad_message2, 515097, QSTR(68334, "The Healing Pool has expired!"));
	}
	// if (self.target != "" ) self.noise1 = self.target;
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::noise1, 515103, E(G->self)->target);
	}
	// if (self.ad_target2 != "" ) self.noise2 = self.ad_target2;
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::noise2, 515109, E(G->self)->ad_target2);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 515114, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_trigger_heal_on;
	QSETI(G->self, fld::ad_estate_on, 515116, G->ad_trigger_heal_on);
	// self.ad_estate_off = ad_trigger_bmodel_off;
	QSETI(G->self, fld::ad_estate_off, 515118, G->ad_trigger_bmodel_off);
	// self.ad_estate_disable = ad_trigger_bmodel_disable;
	QSETI(G->self, fld::ad_estate_disable, 515120, G->ad_trigger_bmodel_disable);
	// self.ad_estate_reset = ad_trigger_heal_reset;
	QSETI(G->self, fld::ad_estate_reset, 515122, G->ad_trigger_heal_reset);
	// self.touch = ad_trigger_heal_touch;
	QSETI(G->self, fld::touch, 515124, G->ad_trigger_heal_touch);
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

// ad/ad_triggers.qc:3294
void ad_trigger_tsound_touch ()
{
	QCPP_ENTERF(10919, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;  // Function off/disabled
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return; // Touch blocked (temporary)
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return; // Only works with clients
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1 ) return;    // other is dead
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_touchedliquid < time)
	if (E(G->other)->ad_touchedliquid < G->time)
	{
		// sound (other, ad_CHAN_BODY, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// other.ad_touchedliquid = time + 0.1;
	QSETF(G->other, fld::ad_touchedliquid, 515163, G->time + 0.100000001f);
	// other.ad_touchedsound = self.noise1;
	QSETI(G->other, fld::ad_touchedsound, 515166, E(G->self)->noise1);
	// self.ad_attack_finished = time + 0.05;
	QSETF(G->self, fld::ad_attack_finished, 515169, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3309
void ad_trigger_tsound_on ()
{
	QCPP_ENTERF(10920, 22);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 515176, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 515178, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 515180, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 515182, G->TRUE_);
	// self.origin = self.oldorigin;
	QSETV3(G->self, fld::origin_x, 515185, E(G->self)->oldorigin);
	// self.alpha = self.ad_water_alpha;
	QSETF(G->self, fld::alpha, 515188, E(G->self)->ad_water_alpha);
	// if (self.spawnflags & ad_TRIG_TSOUNDWGEO) setmodel (self, self.mdl);
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3323
void ad_trigger_tsound_fade ()
{
	QCPP_ENTERF(10921, 25);
	float t0;
	// self.lip = self.speed - ((time - self.ltime) / self.speed);
	t0 = E(G->self)->speed - ((G->time - E(G->self)->ltime) / E(G->self)->speed);
	QSETF(G->self, fld::lip, 515204, t0);
	// self.alpha = self.lip * (self.ad_water_alpha / self.speed);
	t0 = E(G->self)->lip * (E(G->self)->ad_water_alpha / E(G->self)->speed);
	QSETF(G->self, fld::alpha, 515211, t0);
	// self.origin_z = self.origin_z - (self.speed * self.yaw_speed);
	t0 = E(G->self)->origin.z - (E(G->self)->speed * E(G->self)->yaw_speed);
	QSETF(G->self, fld::origin_z, 515218, t0);
	// if (self.alpha <= 0) {
	if (E(G->self)->alpha <= 0.0f)
	{
		// self.alpha = 0.01;
		QSETF(G->self, fld::alpha, 515223, 0.00999999978f);
		// self.modelindex = 0;  // Make sure no model
		QSETF(G->self, fld::modelindex, 515225, 0.0f);
		// self.model = "";
		QSETI(G->self, fld::model, 515227, QSTR(53425, ""));
		// self.ad_estate = ad_ESTATE_OFF;
		QSETF(G->self, fld::ad_estate, 515229, G->VR_ATT_DAGGER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + ad_FADEMODEL_TIME;
	QSETF(G->self, fld::nextthink, 515233, G->time + G->ad_FADEMODEL_TIME);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3344
void ad_trigger_tsound_drain ()
{
	QCPP_ENTERF(10922, 8);
	// { sound(self, ad_CHAN_AUTO, self.owner.noise2, self.owner.volume, ad_ATTN_NORM); };
	qc::sound(G->self, G->cVR_OffHand, QI(QF(E(E(G->self)->owner)->noise2)), E(E(G->self)->owner)->volume, G->TRUE_);
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3348
void ad_trigger_tsound_disable ()
{
	QCPP_ENTERF(10923, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 515250, 0.0f);
	// self.ad_estate = ad_ESTATE_DISABLE;
	QSETF(G->self, fld::ad_estate, 515252, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.spawnflags & ad_TRIG_TSOUNDDRAIN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.ltime = time;
		QSETF(G->self, fld::ltime, 515258, G->time);
		// self.think = ad_trigger_tsound_fade;
		QSETI(G->self, fld::think, 515260, G->ad_trigger_tsound_fade);
		// self.nextthink = time + ad_FADEMODEL_TIME;
		QSETF(G->self, fld::nextthink, 515263, G->time + G->ad_FADEMODEL_TIME);
		// self.ad_sound_emitter.think = ad_trigger_tsound_drain;
		QSETI(E(G->self)->ad_sound_emitter, fld::think, 515266, G->ad_trigger_tsound_drain);
		// self.ad_sound_emitter.nextthink = time + self.super_time;
		QSETF(E(G->self)->ad_sound_emitter, fld::nextthink, 515271, G->time + E(G->self)->super_time);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3367
void ad_trigger_tsound_syncalpha ()
{
	QCPP_ENTERF(10924, 3);
	// if (self.ad_water_alpha > 0) self.alpha = self.ad_water_alpha;
	if (E(G->self)->ad_water_alpha > 0.0f)
	{
		QSETF(G->self, fld::alpha, 515278, E(G->self)->ad_water_alpha);
		// else if (ad_liquid_alpha > 0) self.alpha = ad_liquid_alpha;
	}
	else if (G->ad_liquid_alpha > 0.0f)
	{
		QSETF(G->self, fld::alpha, 515283, G->ad_liquid_alpha);
		// else self.alpha = 1;
	}
	else
	{
		QSETF(G->self, fld::alpha, 515286, 1.0f);
		// self.ad_water_alpha = self.alpha;
	}
	QSETF(G->self, fld::ad_water_alpha, 515289, E(G->self)->alpha);
	// if (!(self.spawnflags & ad_ENT_STARTOFF)) self.ad_estate_on();
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		QCALLD(E(G->self)->ad_estate_on);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3379
void ad_trigger_touchsound ()
{
	QCPP_ENTERF(10925, 1);
	float t0;
	glm::vec3 v0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGTSOUND;
	QSETF(G->self, fld::ad_classtype, 515301, G->ad_CT_TRIGTSOUND);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 515303, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (!self.speed) self.speed = 1.5;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 515308, 1.5f);
	}
	// if (!self.yaw_speed) self.yaw_speed = 0.05;
	if (!QI(E(G->self)->yaw_speed))
	{
		QSETF(G->self, fld::yaw_speed, 515312, 0.0500000007f);
	}
	// if (self.super_time < 0.1) self.super_time = 0.1;
	if (E(G->self)->super_time < 0.100000001f)
	{
		QSETF(G->self, fld::super_time, 515317, 0.100000001f);
	}
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 515319, 0.0f);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 515322, E(G->self)->origin);
	// if (self.sounds < 1) self.sounds = 1;
	if (E(G->self)->sounds < 1.0f)
	{
		QSETF(G->self, fld::sounds, 515327, 1.0f);
	}
	// if (self.sounds == 1) {
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 1:
		// if (self.noise == "") self.noise = "player/inh2o.wav";
		if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise, 515335, QSTR(56566, "player/inh2o.wav"));
		}
		// if (self.noise1 == "") self.noise1 = "misc/outwater.wav";
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 515340, QSTR(56564, "misc/outwater.wav"));
		}
		// else if (self.sounds == 2) {
		break;
	case 2:
		// if (self.noise == "") self.noise = "player/slimbrn2.wav";
		if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise, 515349, QSTR(56567, "player/slimbrn2.wav"));
		}
		// if (self.noise1 == "") self.noise1 = "misc/outwater.wav";
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 515354, QSTR(56564, "misc/outwater.wav"));
		}
		// else if (self.sounds == 3) {
		break;
	case 3:
		// if (self.noise == "") self.noise = "player/inlava.wav";
		if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise, 515363, QSTR(56565, "player/inlava.wav"));
		}
		// if (self.noise1 == "") self.noise1 = "misc/outwater.wav";
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 515368, QSTR(56564, "misc/outwater.wav"));
		}
		// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
		break;
	}
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 515373, G->ad_SOUND_EMPTY);
	}
	// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise1, 515378, G->ad_SOUND_EMPTY);
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// if (self.spawnflags & ad_TRIG_TSOUNDDRAIN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.noise2 == "") self.noise2 = "ambience/liquid_drain.wav";
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 515393, QSTR(68335, "ambience/liquid_drain.wav"));
		}
		// precache_sound(self.noise2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
		// self.ad_sound_emitter = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_sound_emitter, 515398, I(OFS_RETURN));
		// self.ad_sound_emitter.owner = self;
		QSETI(E(G->self)->ad_sound_emitter, fld::owner, 515401, G->self);
		// self.ad_sound_emitter.origin = ad_bmodel_origin(self) + '0 0 32';
		t0 = QF(E(G->self)->ad_sound_emitter);
		v0 = qc::ad_bmodel_origin(G->self) + glm::vec3(0.0f, 0.0f, 32.0f);
		QSETV3(QI(t0), fld::origin_x, 515407, v0);
		// self.ad_sound_emitter.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_sound_emitter, fld::solid, 515410, 0.0f);
		// self.ad_sound_emitter.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_sound_emitter, fld::movetype, 515413, 0.0f);
		// setmodel(self.ad_sound_emitter, ad_MODEL_EMPTY);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_sound_emitter), G->ad_MODEL_EMPTY);
		// setorigin(self.ad_sound_emitter, self.ad_sound_emitter.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_sound_emitter), E(E(G->self)->ad_sound_emitter)->origin);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 515425, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_trigger_tsound_on;
	QSETI(G->self, fld::ad_estate_on, 515427, G->ad_trigger_tsound_on);
	// self.ad_estate_off = ad_trigger_bmodel_off;
	QSETI(G->self, fld::ad_estate_off, 515429, G->ad_trigger_bmodel_off);
	// self.ad_estate_disable = ad_trigger_tsound_disable;
	QSETI(G->self, fld::ad_estate_disable, 515431, G->ad_trigger_tsound_disable);
	// self.touch = ad_trigger_tsound_touch;
	QSETI(G->self, fld::touch, 515433, G->ad_trigger_tsound_touch);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
	}
	// self.think = ad_trigger_tsound_syncalpha;
	QSETI(G->self, fld::think, 515441, G->ad_trigger_tsound_syncalpha);
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 515446, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3463
void ad_trigger_void_touch ()
{
	QCPP_ENTERF(10926, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == ad_CT_PARTICLE) return;
	if (E(G->other)->ad_classtype == G->GH_HOLD_SPEED_)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classgroup == ad_CG_PROJHAZARD) {
	if (E(G->other)->ad_classgroup == G->ad_CG_PROJHAZARD)
	{
		// ad_HazardProjectile_Finished(other); return; }
		qc::ad_HazardProjectile_Finished(G->other);
		QCPP_LEAVE(); return;
	}
	// if (ad_trigger_check_body(other,ad_DEAD_REMOVE)) return;
	t0 = qc::ad_trigger_check_body(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_VOIDNOCLIENT && other.flags & ad_FL_CLIENT) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_VOIDNOMONSTER && other.flags & ad_FL_MONSTER) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_VOIDNOAMMO) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (other.ad_classgroup == ad_CG_PROJALL) return;
		if (E(G->other)->ad_classgroup == G->ad_CG_PROJALL)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_PROJSHELLS) return;
		if (E(G->other)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_PROJNAILS) return;
		if (E(G->other)->ad_classgroup == G->ad_CG_PROJNAILS)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_PROJROCKETS) return; // Rocket+Homing
		if (E(G->other)->ad_classgroup == G->ad_PARTICLE_STYLE_SRING)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_PROJGRENADES) return;
		if (E(G->other)->ad_classgroup == G->ad_CG_PROJGRENADES)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_PROJCELLS) return;
		if (E(G->other)->ad_classgroup == G->ad_PARTICLE_STYLE_QUAD)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.spawnflags & ad_TRIG_VOIDNOGG && other.ad_classgroup == ad_CG_MINIONEGG) return;
	}
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->other)->ad_classgroup == G->ad_CG_MINIONEGG;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_VOIDNOTEMP && other.ad_classgroup == ad_CG_TEMPENT) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->other)->ad_classgroup == G->ad_CG_TEMPENT;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_VOIDNOITEM) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (other.ad_classgroup == ad_CG_WEAPON) return;
		if (E(G->other)->ad_classgroup == G->VR_THROW_MISSILE_SPEED_)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_AMMOITEM) return;
		if (E(G->other)->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_ARMOR) return;
		if (E(G->other)->ad_classgroup == G->ad_CG_ARMOR)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_KEY) return;
		if (E(G->other)->ad_classgroup == G->VR_GRENSHOT_KNOCK_MIN_)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_RUNE) return;
		if (E(G->other)->ad_classgroup == G->ad_CG_RUNE)
		{
			QCPP_LEAVE(); return;
		}
		// else if (other.ad_classgroup == ad_CG_ARTIFACT) return;
		if (E(G->other)->ad_classgroup == G->VR_BUZZ_FLING_)
		{
			QCPP_LEAVE(); return;
		}
		// other.ad_touchedvoid = ad_TRUE;
	}
	QSETF(G->other, fld::ad_touchedvoid, 515562, G->TRUE_);
	// if (other.flags & ad_FL_CLIENT || other.flags & ad_FL_MONSTER)
	t0 = (float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 || t1)
	{
		// ad_T_Damage (other, self, self, other.health+8, ad_NOARMOR);
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->other)->health + 8.0f, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classgroup == ad_CG_PROJALL) ad_entity_remove(other,0.1);
	if (E(G->other)->ad_classgroup == G->ad_CG_PROJALL)
	{
		qc::ad_entity_remove(G->other, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_PROJSHELLS) ad_entity_remove(other,0.1);
	if (E(G->other)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT)
	{
		qc::ad_entity_remove(G->other, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_PROJNAILS) ad_entity_remove(other,0.1);
	if (E(G->other)->ad_classgroup == G->ad_CG_PROJNAILS)
	{
		qc::ad_entity_remove(G->other, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_PROJROCKETS) ad_entity_remove(other,0.1);
	if (E(G->other)->ad_classgroup == G->ad_PARTICLE_STYLE_SRING)
	{
		qc::ad_entity_remove(G->other, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_PROJGRENADES) ad_entity_remove(other,0.1);
	if (E(G->other)->ad_classgroup == G->ad_CG_PROJGRENADES)
	{
		qc::ad_entity_remove(G->other, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_PROJCELLS) ad_entity_remove(other,0.1);
	if (E(G->other)->ad_classgroup == G->ad_PARTICLE_STYLE_QUAD)
	{
		qc::ad_entity_remove(G->other, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_MINIONEGG) ad_entity_remove(other,0.1);
	if (E(G->other)->ad_classgroup == G->ad_CG_MINIONEGG)
	{
		qc::ad_entity_remove(G->other, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_TEMPENT) ad_entity_remove(other,0.1);
	if (E(G->other)->ad_classgroup == G->ad_CG_TEMPENT)
	{
		qc::ad_entity_remove(G->other, 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_WEAPON) ad_entity_hide(other);
	if (E(G->other)->ad_classgroup == G->VR_THROW_MISSILE_SPEED_)
	{
		qc::ad_entity_hide(G->other);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_AMMOITEM) {
	if (E(G->other)->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
	{
		// ad_entity_hide(other);
		qc::ad_entity_hide(G->other);
		// if (other.ad_attachment) ad_entity_hide(other.ad_attachment);
		if (!E(G->other)->ad_attachment) goto s515688;
		qc::ad_entity_hide(QI(QF(E(G->other)->ad_attachment)));
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_ARMOR) ad_entity_hide(other);
	if (E(G->other)->ad_classgroup == G->ad_CG_ARMOR)
	{
		qc::ad_entity_hide(G->other);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_KEY) ad_entity_hide(other);
	if (E(G->other)->ad_classgroup == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		qc::ad_entity_hide(G->other);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_RUNE) ad_entity_hide(other);
	if (E(G->other)->ad_classgroup == G->ad_CG_RUNE)
	{
		qc::ad_entity_hide(G->other);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_ARTIFACT) ad_entity_hide(other);
	if (E(G->other)->ad_classgroup == G->VR_BUZZ_FLING_)
	{
		qc::ad_entity_hide(G->other);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_MISCENT) ad_entity_hide(other);
	if (E(G->other)->ad_classgroup == G->ad_CT_PARTICLEEMIT)
	{
		qc::ad_entity_hide(G->other);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (other.ad_classgroup == ad_CG_BREAKABLE) ad_entity_hide(other);
	if (E(G->other)->ad_classgroup == G->ad_CG_BREAKABLE)
	{
		qc::ad_entity_hide(G->other);
	}
	// };
s515688:
	QCPP_LEAVE(); return;
}

// ad/ad_triggers.qc:3531
void ad_trigger_void ()
{
	QCPP_ENTERF(10927, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_TRIGVOID;
	QSETF(G->self, fld::ad_classtype, 515693, G->ad_CT_TRIGVOID);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 515695, G->ad_CG_TRIGGERS);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 515705, G->ad_entity_state_use);
	}
	// self.touch = ad_trigger_void_touch;
	QSETI(G->self, fld::touch, 515707, G->ad_trigger_void_touch);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 515713, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 515716, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_trigger_check_body ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_trigger_check_body (I(OFS_PARM0), F(OFS_PARM1));
}
void ad_trigger_dmgsetup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_dmgsetup (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_trigger_dmgquery ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_trigger_dmgquery ();
}
void ad_trigger_setup_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_setup_bubbles ();
	QCPP_DONEG();
}
void ad_trigger_remove_bubble ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_remove_bubble ();
	QCPP_DONEG();
}
void ad_trigger_update_bubble ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_update_bubble ();
	QCPP_DONEG();
}
void ad_trigger_spawn_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_spawn_bubbles ();
	QCPP_DONEG();
}
void ad_trigger_multiple ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_multiple ();
	QCPP_DONEG();
}
void ad_trigger_once ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_once ();
	QCPP_DONEG();
}
void ad_trigger_secret ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_secret ();
	QCPP_DONEG();
}
void ad_trigger_teleport_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_teleport_sound ();
	QCPP_DONEG();
}
void ad_trigger_teleport_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_teleport_use ();
	QCPP_DONEG();
}
void ad_trigger_teleport_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_teleport_on ();
	QCPP_DONEG();
}
void ad_trigger_teleport_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_teleport_off ();
	QCPP_DONEG();
}
void ad_trigger_teleport_debug ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_teleport_debug ();
	QCPP_DONEG();
}
void ad_trigger_teleport_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_teleport_touch ();
	QCPP_DONEG();
}
void ad_trigger_teleport_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_teleport_setup ();
	QCPP_DONEG();
}
void ad_trigger_teleport ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_teleport ();
	QCPP_DONEG();
}
void ad_trigger_changelevel_finish ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_changelevel_finish ();
	QCPP_DONEG();
}
void ad_trigger_changelevel_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_changelevel_fire ();
	QCPP_DONEG();
}
void ad_trigger_changelevel_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_changelevel_setup ();
	QCPP_DONEG();
}
void ad_changelevel_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_changelevel_touch ();
	QCPP_DONEG();
}
void ad_trigger_changelevel ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_changelevel ();
	QCPP_DONEG();
}
void ad_trigger_setskill_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_setskill_fire ();
	QCPP_DONEG();
}
void ad_trigger_setskill ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_setskill ();
	QCPP_DONEG();
}
void ad_trigger_rune_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_rune_fire ();
	QCPP_DONEG();
}
void ad_trigger_rune ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_rune ();
	QCPP_DONEG();
}
void ad_trigger_push_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_push_fire ();
	QCPP_DONEG();
}
void ad_trigger_push_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_push_touch ();
	QCPP_DONEG();
}
void ad_trigger_push ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_push ();
	QCPP_DONEG();
}
void ad_trigger_conveyor ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_conveyor ();
	QCPP_DONEG();
}
void ad_trigger_ladder_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_ladder_fire ();
	QCPP_DONEG();
}
void ad_trigger_ladder ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_ladder ();
	QCPP_DONEG();
}
void ad_player_fallspeed_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_fallspeed_reset ();
	QCPP_DONEG();
}
void ad_player_fallspeed_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_fallspeed_setup ();
	QCPP_DONEG();
}
void ad_trigger_fallspeed_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_fallspeed_fire ();
	QCPP_DONEG();
}
void ad_trigger_fallspeed ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_fallspeed ();
	QCPP_DONEG();
}
void ad_trigger_maxhp_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_maxhp_fire ();
	QCPP_DONEG();
}
void ad_trigger_maxhp ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_maxhp ();
	QCPP_DONEG();
}
void ad_trigger_gravity_exceptions ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_trigger_gravity_exceptions (I(OFS_PARM0));
}
void ad_trigger_gravity_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_gravity_fire ();
	QCPP_DONEG();
}
void ad_trigger_gravity ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_gravity ();
	QCPP_DONEG();
}
void ad_trigger_velocity_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_velocity_fire ();
	QCPP_DONEG();
}
void ad_trigger_velocity_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_velocity_setup ();
	QCPP_DONEG();
}
void ad_trigger_velocity ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_velocity ();
	QCPP_DONEG();
}
void ad_trigger_takeartifact_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_takeartifact_fire ();
	QCPP_DONEG();
}
void ad_trigger_takeartifact ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_takeartifact ();
	QCPP_DONEG();
}
void ad_trigger_giveitem_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_giveitem_fire ();
	QCPP_DONEG();
}
void ad_trigger_giveitems ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_giveitems ();
	QCPP_DONEG();
}
void ad_trigger_fog_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_fog_fire ();
	QCPP_DONEG();
}
void ad_trigger_fog_waitforcontrol ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_fog_waitforcontrol ();
	QCPP_DONEG();
}
void ad_trigger_fog ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_fog ();
	QCPP_DONEG();
}
void ad_trigger_skyfog_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_skyfog_fire ();
	QCPP_DONEG();
}
void ad_trigger_skyfog_waitforcontrol ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_skyfog_waitforcontrol ();
	QCPP_DONEG();
}
void ad_trigger_skyfog ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_skyfog ();
	QCPP_DONEG();
}
void ad_trigger_monsternojump_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsternojump_fire ();
	QCPP_DONEG();
}
void ad_trigger_monsternojump ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsternojump ();
	QCPP_DONEG();
}
void ad_trigger_nomonjump ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_nomonjump ();
	QCPP_DONEG();
}
void ad_trigger_monsterdrop_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterdrop_use ();
	QCPP_DONEG();
}
void ad_trigger_monsterdrop ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterdrop ();
	QCPP_DONEG();
}
void ad_trigger_monsterjump_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterjump_fire ();
	QCPP_DONEG();
}
void ad_trigger_monsterjump ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterjump ();
	QCPP_DONEG();
}
void ad_trigger_drolejump ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_drolejump ();
	QCPP_DONEG();
}
void ad_trigger_monsterturret_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterturret_fire ();
	QCPP_DONEG();
}
void ad_trigger_monsterturret ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterturret ();
	QCPP_DONEG();
}
void ad_trigger_hurt_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_hurt_fire ();
	QCPP_DONEG();
}
void ad_trigger_hurt_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_hurt_on ();
	QCPP_DONEG();
}
void ad_trigger_hurt ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_hurt ();
	QCPP_DONEG();
}
void ad_trigger_heal_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_heal_touch ();
	QCPP_DONEG();
}
void ad_trigger_heal_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_heal_on ();
	QCPP_DONEG();
}
void ad_trigger_heal_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_heal_reset ();
	QCPP_DONEG();
}
void ad_trigger_heal ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_heal ();
	QCPP_DONEG();
}
void ad_trigger_tsound_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_tsound_touch ();
	QCPP_DONEG();
}
void ad_trigger_tsound_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_tsound_on ();
	QCPP_DONEG();
}
void ad_trigger_tsound_fade ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_tsound_fade ();
	QCPP_DONEG();
}
void ad_trigger_tsound_drain ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_tsound_drain ();
	QCPP_DONEG();
}
void ad_trigger_tsound_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_tsound_disable ();
	QCPP_DONEG();
}
void ad_trigger_tsound_syncalpha ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_tsound_syncalpha ();
	QCPP_DONEG();
}
void ad_trigger_touchsound ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_touchsound ();
	QCPP_DONEG();
}
void ad_trigger_void_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_void_touch ();
	QCPP_DONEG();
}
void ad_trigger_void ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_void ();
	QCPP_DONEG();
}
} // namespace qct
