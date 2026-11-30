// ad_misc.cpp -- the game code of QuakeC's ad/ad_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_misc.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int lefty = 471;
constexpr int nextthink = 46;
constexpr int angles_y = 20;
constexpr int origin_z = 12;
constexpr int angles = 19;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int classname = 28;
constexpr int height = 536;
constexpr int pos2 = 533;
constexpr int ad_pos3_z = 3077;
constexpr int targetname = 91;
constexpr int dest1 = 505;
constexpr int movedir = 96;
constexpr int punchangle_x = 25;
constexpr int dest2_x = 508;
constexpr int dest2_y = 509;
constexpr int dest2_z = 510;
constexpr int ad_color_x = 3662;
constexpr int t_length = 500;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_misc_ebox_0 = 11122;
constexpr int ad_misc_explod_delay = 11123;
constexpr int ad_misc_explod_fire = 11124;
constexpr int ad_misc_explobox_use = 11125;
constexpr int ad_misc_explobox_on = 11126;
constexpr int ad_misc_explobox_off = 11127;
constexpr int ad_misc_explobox_setup = 11128;
constexpr int ad_misc_explobox = 11129;
constexpr int ad_misc_explobox2 = 11130;
constexpr int ad_func_explobox = 11131;
constexpr int ad_barrel_explode = 11132;
constexpr int ad_misc_lavaball_reset = 11133;
constexpr int ad_misc_lavaball_touch = 11134;
constexpr int ad_misc_lavaball_fly = 11135;
constexpr int ad_misc_lavaball_on = 11136;
constexpr int ad_misc_fireball = 11137;
constexpr int ad_misc_gibfountain_fly = 11138;
constexpr int ad_misc_gibfountain_on = 11139;
constexpr int ad_misc_gibfountain = 11140;
constexpr int ad_misc_bubble_remove = 11141;
constexpr int ad_misc_bubble_split = 11142;
constexpr int ad_misc_bubble_bob = 11143;
constexpr int ad_misc_bubble_spawn = 11144;
constexpr int ad_make_bubbles = 11145;
constexpr int ad_misc_bubble_on = 11146;
constexpr int ad_air_bubbles = 11147;
constexpr int ad_misc_drip_reset = 11148;
constexpr int ad_s_splash1 = 11149;
constexpr int ad_s_splash2 = 11150;
constexpr int ad_s_splash3 = 11151;
constexpr int ad_s_splash4 = 11152;
constexpr int ad_s_splash5 = 11153;
constexpr int ad_s_splash6 = 11154;
constexpr int ad_misc_drip_touch = 11155;
constexpr int ad_misc_drip_water = 11156;
constexpr int ad_misc_drip_spawn = 11157;
constexpr int ad_misc_drip_on = 11158;
constexpr int ad_misc_drip = 11159;
constexpr int ad_fx_drip = 11160;
constexpr int ad_misc_smoke_model = 11161;
constexpr int ad_misc_smoke_on = 11162;
constexpr int ad_misc_smoke_off = 11163;
constexpr int ad_misc_smoke_setup = 11164;
constexpr int ad_misc_smoke = 11165;
constexpr int ad_misc_sparks_fade1 = 11166;
constexpr int ad_misc_sparks_fade2 = 11167;
constexpr int ad_misc_sparks_fade3 = 11168;
constexpr int ad_misc_sparks_fade4 = 11169;
constexpr int ad_misc_spark_switchoff = 11170;
constexpr int ad_misc_spark_spawn = 11171;
constexpr int ad_misc_spark_on = 11172;
constexpr int ad_misc_spark = 11173;
constexpr int ad_misc_shake_think = 11174;
constexpr int ad_misc_shake_on = 11175;
constexpr int ad_misc_shake = 11176;
constexpr int ad_info_screenshake = 11177;
constexpr int ad_misc_marshlight_move = 11178;
constexpr int ad_misc_marshlight_spawn = 11179;
constexpr int ad_misc_marshlight_on = 11180;
constexpr int ad_misc_marshlight_off = 11181;
constexpr int ad_misc_marshlight = 11182;
constexpr int ad_light_marsh = 11183;
constexpr int ad_misc_deadbody_on = 11184;
constexpr int ad_misc_deadbody_off = 11185;
constexpr int ad_misc_deadbody_setup = 11186;
constexpr int ad_misc_player = 11187;
constexpr int ad_misc_demon = 11188;
constexpr int ad_misc_dknight = 11189;
constexpr int ad_misc_builtineffects_fire = 11190;
constexpr int ad_misc_builtineffects_use = 11191;
constexpr int ad_misc_builtineffects_reset = 11192;
constexpr int ad_misc_builtineffects_setup = 11193;
constexpr int ad_misc_builtineffects = 11194;
constexpr int ad_misc_corpse_die = 11195;
constexpr int ad_misc_corpse_pain = 11196;
constexpr int ad_misc_corpse_on = 11197;
constexpr int ad_misc_corpse_off = 11198;
constexpr int ad_misc_corpse_setup = 11199;
constexpr int ad_corpse_crucified1 = 11200;
constexpr int ad_corpse_crucified2 = 11201;
constexpr int ad_corpse_impaled_back1 = 11202;
constexpr int ad_corpse_impaled_back2 = 11203;
constexpr int ad_corpse_impaled_back3 = 11204;
constexpr int ad_corpse_impaled_front1 = 11205;
constexpr int ad_corpse_impaled_front2 = 11206;
constexpr int ad_corpse_impaled_front3 = 11207;
constexpr int ad_corpse_impaled_horizontal1 = 11208;
constexpr int ad_corpse_impaled_horizontal2 = 11209;
constexpr int ad_corpse_impaled_horizontal3 = 11210;
constexpr int ad_corpse_impaled_horizontal4 = 11211;
constexpr int ad_corpse_impaled_vertical1 = 11212;
constexpr int ad_corpse_impaled_vertical2 = 11213;
constexpr int ad_corpse_impaled_vertical3 = 11214;
constexpr int ad_corpse_lynched1 = 11215;
constexpr int ad_corpse_lynched2 = 11216;
constexpr int ad_corpse_lynched3 = 11217;
constexpr int ad_corpse_flayed1 = 11218;
constexpr int ad_corpse_flayed2 = 11219;
constexpr int ad_corpse_flayed3 = 11220;
constexpr int ad_corpse_flayed4 = 11221;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_misc.qc:75
void ad_misc_ebox_0 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_ebox_0, 4);
	const Ent self = game::self ();
	float t0;
	// void() ad_misc_ebox_0 = [0, ad_misc_ebox_0] {
	QCPP_STATE(0.0f, G->ad_misc_ebox_0);
	// if (self.ad_attack_finished < time) {
	if (self->ad_attack_finished < G->time)
	{
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// self.skin = self.lefty + (self.ad_skin_override * 2);
		t0 = self->lefty + (self->ad_skin_override * 2.0f);
		self.set (&qfields::skin, t0);
		// self.nextthink = time + ad_MODEL_ANIM_SPEED;
		self.set (&qfields::nextthink, G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_misc.qc:85
void ad_misc_explod_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explod_delay, 6);
	float t0;
	// ad_T_RadiusDamage (self, self, self.dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage(G->self.ofs (), G->self.ofs (), E(G->self)->dmg, G->world.ofs (), G->FL_CLIENT_);
	// ad_particle_explode(self.origin, 50+random()*50, 1, self.ad_part_style, ad_PARTICLE_BURST_UPWARD);
	t0 = qbi::random() * 50.0f;
	qc::ad_particle_explode(E(G->self)->origin, 50.0f + t0, 1.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// sound (self, ad_CHAN_WEAPON, self.noise, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	// particle (self.origin, '0 0 0', 0, 255);
	QBUILTIN(qb::particle, E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, 255.0f);
	// if (self.target != "") ad_trigger_strs(self.target, other);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(E(G->self)->target.bits ()), G->other.ofs ());
	}
	// self.origin = self.origin + '0 0 32';
	game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f));
	// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.origin, ad_SOUND_REXP3);
	qc::ad_SpawnExplosion(G->TRUE_, E(G->self)->origin, G->ad_SOUND_REXP3);
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self.ofs ());
	// };
}

// ad/ad_misc.qc:109
void ad_misc_explod_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explod_fire, 3);
	const Ent self = game::self ();
	float t0;
	int ad_ent_explode;
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_attack_finished = time + ad_LARGE_TIMER;
	self.set (&qfields::ad_attack_finished, G->time + G->ad_LARGE_TIMER);
	// if (self.ad_bsporigin) self.oldorigin = ad_bmodel_origin(self);
	if (self->ad_bsporigin != 0.0f)
	{
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
		self.set (&qfields::oldorigin, QV(OFS_RETURN));
		// else self.oldorigin = self.origin;
	}
	else
	{
		self.set (&qfields::oldorigin, self->origin);
		// self.ad_estate_off();
	}
	QCALLD(self->ad_estate_off);
	// ad_ent_explode = spawn();
	ad_ent_explode = QBUILTINI(qb::spawn);
	// setorigin(ad_ent_explode, self.oldorigin);
	QBUILTIN(qb::setorigin, ad_ent_explode, self->oldorigin);
	// ad_ent_explode.noise = self.noise;
	Ent (ad_ent_explode).set (&qfields::noise, self->noise);
	// ad_ent_explode.dmg = self.dmg;
	Ent (ad_ent_explode).set (&qfields::dmg, self->dmg);
	// ad_ent_explode.think = ad_misc_explod_delay;
	Ent (ad_ent_explode).set (&qfields::think, G->ad_misc_explod_delay);
	// ad_ent_explode.nextthink = 0.01 + random()*0.1;
	t0 = qbi::random() * 0.100000001f;
	Ent (ad_ent_explode).set (&qfields::nextthink, 0.00999999978f + t0);
	// };
}

// ad/ad_misc.qc:136
void ad_misc_explobox_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox_use, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		game::self ().set (&qfields::spawnflags, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// else ad_misc_explod_fire();
	qc::ad_misc_explod_fire();
	// };
}

// ad/ad_misc.qc:148
void ad_misc_explobox_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox_on, 3);
	const Ent self = game::self ();
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.ad_bsporigin) {
	if (self->ad_bsporigin != 0.0f)
	{
		// self.solid = ad_SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// else {
		// self.solid = ad_SOLID_BBOX;
	}
	else
	{
		self.set (&qfields::solid, G->VR_ATT_DAGGER_);
		// self.movetype = ad_MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// setmodel (self, self.mdl);
	}
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// self.skin = self.ad_skin_override*2;
	self.set (&qfields::skin, self->ad_skin_override * 2.0f);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.ad_th_die = ad_misc_explod_fire;
	self.set (&qfields::ad_th_die, G->ad_misc_explod_fire);
	// self.takedamage = ad_DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_misc_ebox_0;
	self.set (&qfields::think, G->ad_misc_ebox_0);
	// };
}

// ad/ad_misc.qc:176
void ad_misc_explobox_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox_off, 15);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.modelindex = 0;   // Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";    // hide model
	self.set (&qfields::model, game::Str (QSTR(53425, "")));
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_th_die = ad_SUB_Null;
	self.set (&qfields::ad_th_die, G->ad_SUB_Null);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_misc.qc:188
void ad_misc_explobox_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox_setup, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.noise == "") self.noise = ad_SOUND_REXP3;
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, E(G->self)->noise.bits ());
	// self.ad_classtype = ad_CT_EXPLO_BOX;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_EXPLO_BOX);
	// self.ad_classgroup = ad_CG_MISCENT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// if (self.health < 1) self.health = 15;  // ID def = 20
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 15.0f);
	}
	// if (!self.dmg) self.dmg = 160;
	if (!QI(E(G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, 160.0f);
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
		game::self ().set (&qfields::ad_skin_override, 0.0f);
	}
	// if (self.ad_skin_override == 2) self.ad_part_style = ad_PARTICLE_BURST_BLUE;
	if (E(G->self)->ad_skin_override == 2.0f)
	{
		game::self ().set (&qfields::ad_part_style, G->FL_CLIENT_);
		// else if (self.ad_skin_override == 3) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
	}
	else if (E(G->self)->ad_skin_override == 3.0f)
	{
		game::self ().set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
		// else self.ad_part_style = ad_PARTICLE_BURST_WHITE;
	}
	else
	{
		game::self ().set (&qfields::ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (self.ad_bsporigin) {
	}
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		// self.mdl = self.model;  // Save model for later
		game::self ().set (&qfields::mdl, E(G->self)->model);
		// setmodel (self, self.mdl); // set size and link into world
		QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
		// self.ad_bbmins = self.mins; // Save bmodel bounds for later
		game::self ().set (&qfields::ad_bbmins, E(G->self)->mins);
		// self.ad_bbmaxs = self.maxs;
		game::self ().set (&qfields::ad_bbmaxs, E(G->self)->maxs);
		// else {
		// if (!ad_query_configflag(ad_SVR_ITEMOFFSET)) {
	}
	else
	{
		t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_));
		if (!t0)
		{
			// self.oldorigin = self.origin + '16 16 0';
			game::self ().set (&qfields::oldorigin, E(G->self)->origin + glm::vec3(16.0f, 16.0f, 0.0f));
			// setorigin(self, self.oldorigin);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
		}
		// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
		if (E(G->self)->angles.y <= 0.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
			QSETF(G->self, fld::angles_y, 525763, F(OFS_RETURN));
		}
		// if( !(self.spawnflags & ad_ITEM_FLOATING) ) {
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_)))
		{
			// setmodel (self, self.mdl);
			QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
			// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
			QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
			// self.solid = ad_SOLID_BBOX;
			game::self ().set (&qfields::solid, G->VR_ATT_DAGGER_);
			// self.movetype = ad_MOVETYPE_TOSS;
			game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// self.origin_z = self.origin_z + 6;
			QSETF(G->self, fld::origin_z, 525781, E(G->self)->origin.z + 6.0f);
			// droptofloor();
			QBUILTIN(qb::droptofloor);
			// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
			QBUILTIN(qb::pointcontents, E(G->self)->origin);
			if (F(OFS_RETURN) == G->CONTENT_SOLID_)
			{
				// dprint ("\n\b[ExplBox]\b "); dprint (self.classname);
				QBUILTIN(qb::dprint, QSTR(68429, "\n......... "));
				QBUILTIN(qb::dprint, E(G->self)->classname.bits ());
				// dprint (" stuck at ("); dprint (vtos(self.origin)); dprint (")\n");
				QBUILTIN(qb::dprint, QSTR(68097, " stuck at ("));
				QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
				QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
				// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
				qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
				// remove(self);
				QBUILTIN(qb::remove, G->self);
				// return;
				return;
			}
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_explobox_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_explobox_on);
	// self.ad_estate_off = ad_misc_explobox_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_misc_explobox_off);
	// self.ad_estate_use = ad_misc_explobox_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_misc_explobox_use);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_misc.qc:256
void ad_misc_explobox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox, 4);
	// self.mdl = "progs/explode_box1.mdl"; // maps/b_explob.bsp
	game::self ().set (&qfields::mdl, game::Str (QSTR(68430, "progs/explode_box1.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// self.ad_bbmins = '-16 -16 0';
	game::self ().set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, 0.0f));
	// self.ad_bbmaxs = '16 16 64';
	game::self ().set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 64.0f));
	// ad_misc_explobox_setup();
	qc::ad_misc_explobox_setup();
	// };
}

// ad/ad_misc.qc:265
void ad_misc_explobox2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox2, 4);
	// self.mdl = "progs/explode_box2.mdl"; // maps/b_explob2.bsp
	game::self ().set (&qfields::mdl, game::Str (QSTR(68431, "progs/explode_box2.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// self.ad_bbmins = '-16 -16 0';
	game::self ().set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, 0.0f));
	// self.ad_bbmaxs = '16 16 32';
	game::self ().set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 32.0f));
	// ad_misc_explobox_setup();
	qc::ad_misc_explobox_setup();
	// };
}

// ad/ad_misc.qc:275
void ad_func_explobox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_explobox, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.mdl = self.model;    // Brushwork version
	game::self ().set (&qfields::mdl, E(G->self)->model);
	// self.ad_bsporigin = ad_TRUE;    // bmodel object
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';    // Make sure no angle twist
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_skin_override = 0;    // Only bsp skins
	game::self ().set (&qfields::ad_skin_override, 0.0f);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ITEM_FLOATING);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	game::self ().set (&qfields::spawnflags, t0);
	// ad_misc_explobox_setup();
	qc::ad_misc_explobox_setup();
	// };
}

// ad/ad_misc.qc:291
void ad_barrel_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_barrel_explode, 1);
	const Ent self = game::self ();
	int t0, t1;
	// self.enemy = spawn();
	QBUILTIN(qb::spawn);
	self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// setorigin(self.enemy, self.origin+'0 0 32');
	QBUILTIN(qb::setorigin, self->enemy.bits (), self->origin + glm::vec3(0.0f, 0.0f, 32.0f));
	// self.enemy.noise = ad_SOUND_REXP3;
	Ent (self->enemy).set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
	// self.enemy.dmg = 160;
	Ent (self->enemy).set (&qfields::dmg, 160.0f);
	// self.enemy.think = ad_misc_explod_delay;
	Ent (self->enemy).set (&qfields::think, G->ad_misc_explod_delay);
	// self.enemy.nextthink = 0.01 + random()*0.1;
	t0 = self->enemy.ofs ();
	t1 = QI(qbi::random() * 0.100000001f);
	Ent (t0).set (&qfields::nextthink, 0.00999999978f + QF(t1));
	// };
}

// ad/ad_misc.qc:319
void ad_misc_lavaball_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_lavaball_reset, 16);
	const Ent self = game::self ();
	int t0;
	// self.touch = ad_SUB_Null;
	self.set (&qfields::touch, G->ad_SUB_Null);
	// self.flags = 0;
	self.set (&qfields::flags, 0.0f);
	// self.modelindex = 0;   // Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";    // Hide model
	self.set (&qfields::model, game::Str (QSTR(53425, "")));
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.velocity = self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = time + self.delay + (random() * self.wait);
	t0 = QI(G->time + self->delay);
	F(OFS_RETURN) = qbi::random();
	t0 = QI(QF(t0) + (F(OFS_RETURN) * self->wait));
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_misc_lavaball_fly;
	self.set (&qfields::think, G->ad_misc_lavaball_fly);
	// };
}

// ad/ad_misc.qc:334
void ad_misc_lavaball_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_lavaball_touch, 5);
	float t1;
	int t0;
	// self.touch = ad_SUB_Null;
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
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
			qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTLSHIELD3, 0.5f, G->TRUE_);
			// else ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
		}
		else
		{
			qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg, G->TRUE_);
			// ad_misc_lavaball_reset();
		}
	}
	qc::ad_misc_lavaball_reset();
	// };
}

// ad/ad_misc.qc:349
void ad_misc_lavaball_fly ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_lavaball_fly, 4);
	const Ent self = game::self ();
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setorigin (self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, self->oldorigin);
	// self.flags = 0;
	self.set (&qfields::flags, 0.0f);
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = ad_MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// self.velocity_x = (random() * 100) - 50;
		t0 = qbi::random() * 100.0f;
		QSETF(G->self, fld::velocity, 525978, t0 - 50.0f);
		// self.velocity_y = (random() * 100) - 50;
		t0 = qbi::random() * 100.0f;
		QSETF(G->self, fld::velocity_y, 525983, t0 - 50.0f);
		// self.velocity_z = self.speed + (random() * 200);
		t0 = self->speed;
		t1 = QI(qbi::random() * 200.0f);
		t0 = t0 + QF(t1);
		QSETF(G->self, fld::velocity_z, 525989, t0);
		// else {
		// ad_TargetMovedir(self, ad_FALSE);
	}
	else
	{
		qc::ad_TargetMovedir(G->self.ofs (), G->cVR_OffHand);
		// self.velocity = self.movedir * (self.speed + (random() * 200));
		v0 = self->movedir;
		t0 = self->speed;
		t1 = QI(qbi::random() * 200.0f);
		v0 = v0 * (t0 + QF(t1));
		self.set (&qfields::velocity, v0);
		// self.velocity = self.velocity + (v_right * ((random() * 100) - 50));
		v0 = self->velocity;
		t0 = qbi::random() * 100.0f;
		v0 = v0 + (G->v_right * (t0 - 50.0f));
		self.set (&qfields::velocity, v0);
		// self.nextthink = time + self.wait; // Random time start
	}
	self.set (&qfields::nextthink, G->time + self->wait);
	// self.think = ad_misc_lavaball_reset;
	self.set (&qfields::think, G->ad_misc_lavaball_reset);
	// self.touch = ad_misc_lavaball_touch;
	self.set (&qfields::touch, G->ad_misc_lavaball_touch);
	// };
}

// ad/ad_misc.qc:383
void ad_misc_lavaball_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_lavaball_on, 5);
	const Ent self = game::self ();
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.nextthink = time + self.delay + (random() * self.wait);
	t0 = QI(G->time + self->delay);
	F(OFS_RETURN) = qbi::random();
	t0 = QI(QF(t0) + (F(OFS_RETURN) * self->wait));
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_misc_lavaball_fly;
	self.set (&qfields::think, G->ad_misc_lavaball_fly);
	// };
}

// ad/ad_misc.qc:391
void ad_misc_fireball ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_fireball, 4);
	// if (self.spawnflags & ad_MISC_FBALLSLIME) self.mdl = ad_MODEL_PROJ_SLIME;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_SLIME));
		// else self.mdl = ad_MODEL_PROJ_LAVA;
	}
	else
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_LAVA));
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// self.ad_classtype = ad_CT_FIREBALL;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FIREBALL);
	// self.ad_classgroup = ad_CG_MISCENT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.oldorigin = self.origin;
	game::self ().set (&qfields::oldorigin, E(G->self)->origin);
	// if (self.speed <= 0) self.speed = 1000;
	if (E(G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 1000.0f);
	}
	// if (self.dmg <= 0) self.dmg = 20;
	if (E(G->self)->dmg <= 0.0f)
	{
		game::self ().set (&qfields::dmg, 20.0f);
	}
	// if (self.wait <= 0) self.wait = 5;
	if (E(G->self)->wait <= 0.0f)
	{
		game::self ().set (&qfields::wait, 5.0f);
	}
	// if (self.delay <= 0) self.delay = 3;
	if (E(G->self)->delay <= 0.0f)
	{
		game::self ().set (&qfields::delay, 3.0f);
	}
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// if (self.angles_y == 0) self.angles = '0 -1 0';
		if (E(G->self)->angles.y == 0.0f)
		{
			game::self ().set (&qfields::angles, glm::vec3(0.0f, -1.0f, 0.0f));
		}
		// ad_SetMovedir();
		qc::ad_SetMovedir();
		// else self.ad_angletarget = self.target;
	}
	else
	{
		game::self ().set (&qfields::ad_angletarget, E(G->self)->target);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_lavaball_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_lavaball_on);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
}

// ad/ad_misc.qc:471
void ad_misc_gibfountain_fly ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_gibfountain_fly, 4);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.lefty = rint(self.count + random()*self.cnt);
	t0 = self->count;
	F(OFS_RETURN) = qbi::random();
	t1 = F(OFS_RETURN) * self->cnt;
	F(OFS_RETURN) = qbi::rint(t0 + t1);
	self.set (&qfields::lefty, F(OFS_RETURN));
	// while (self.lefty > 0) {
	for (;;)
	{
		frame.loop (3);
		if (!(self->lefty > 0.0f)) break;
		// if (self.pos1_z) {
		if (self->pos1.z != 0.0f)
		{
			// self.lip = random();
			F(OFS_RETURN) = qbi::random();
			self.set (&qfields::lip, F(OFS_RETURN));
			// if (self.lip < 0.3) self.aflag = 13;
			if (self->lip < 0.300000012f)
			{
				self.set (&qfields::aflag, 13.0f);
				// else if (self.lip < 0.6) self.aflag = 12;
			}
			else if (self->lip < 0.600000024f)
			{
				self.set (&qfields::aflag, 12.0f);
				// else self.aflag = 11;
			}
			else
			{
				self.set (&qfields::aflag, 11.0f);
				// else if (self.pos1_y) {
			}
		}
		else if (self->pos1.y != 0.0f)
		{
			// if (random() < 0.5) self.aflag = 12;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				self.set (&qfields::aflag, 12.0f);
				// else self.aflag = 11;
			}
			else
			{
				self.set (&qfields::aflag, 11.0f);
				// else if (self.pos1_x) self.aflag = 11;
			}
		}
		else if (self->pos1.x != 0.0f)
		{
			self.set (&qfields::aflag, 11.0f);
			// else {
			// if (self.style == 0) self.aflag = rint(1 + random()*4);
		}
		else if (self->style == 0.0f)
		{
			t0 = qbi::random() * 4.0f;
			F(OFS_RETURN) = qbi::rint(1.0f + t0);
			self.set (&qfields::aflag, F(OFS_RETURN));
			// else self.aflag = self.style;
		}
		else
		{
			self.set (&qfields::aflag, self->style);
			// ad_ThrowGib(self.aflag, 1);
		}
		qc::ad_ThrowGib(self->aflag, 1.0f);
		// self.lefty = self.lefty -1;
		t1 = QF(QCPP_ADDRESS(G->self, fld::lefty, 526172));
		QCPP_STOREP(QI(t1), QI(self->lefty + -1.0f));
	}
	// }
	// if (self.noise1 != "" && random() < 0.5)
	t0 = QCPP_SNE(self->noise1, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = qbi::random() < 0.5f;
	}
	if (t0 && t1)
	{
		// sound (self, ad_CHAN_VOICE, self.noise1, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
		// self.nextthink = time + self.delay + (random() * self.wait);
	}
	t0 = G->time + self->delay;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * self->wait);
	self.set (&qfields::nextthink, t0);
	// self.think = ad_misc_gibfountain_fly;
	self.set (&qfields::think, G->ad_misc_gibfountain_fly);
	// };
}

// ad/ad_misc.qc:509
void ad_misc_gibfountain_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_gibfountain_on, 11);
	const Ent self = game::self ();
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = QI(self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	self.set (&qfields::spawnflags, QF(t0));
	// if (self.lip) {
	if (self->lip != 0.0f)
	{
		// self.lip = ad_FALSE; // Once only
		self.set (&qfields::lip, 0.0f);
		// if (self.target != "") ad_TargetMovedir(self, ad_FALSE);
		if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
		{
			qc::ad_TargetMovedir(G->self.ofs (), G->cVR_OffHand);
		}
		// ad_spawn_arrow(self.origin, vectoangles(self.movedir), 0);
		QBUILTIN(qb::vectoangles, self->movedir);
		qc::ad_spawn_arrow(self->origin, QV(OFS_RETURN), 0.0f);
	}
	// ad_misc_gibfountain_fly();
	qc::ad_misc_gibfountain_fly();
	// };
}

// ad/ad_misc.qc:526
void ad_misc_gibfountain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_gibfountain, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_gibtype == ad_GIBTYPE_STONE) {
	if (self->ad_gibtype == G->TRUE_)
	{
		// if (!ad_gibstone) ad_precache_stonegibs(); }
		if (!QI(G->ad_gibstone))
		{
			qc::ad_precache_stonegibs();
		}
		// else if (self.ad_gibtype == ad_GIBTYPE_POISON) {
	}
	else if (self->ad_gibtype == G->MOVETYPE_BOUNCE_)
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
		self.set (&qfields::ad_gibtype, 0.0f);
		// self.pos1 = '0 0 0'; // Reset
	}
	self.set (&qfields::pos1, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.ad_gib1mdl != "") {
	if (QI(QCPP_SNE(self->ad_gib1mdl, QSTR(53425, ""))))
	{
		// precache_model(self.ad_gib1mdl);
		QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
		// if (self.ad_gib1skin < 1) self.ad_gib1skin = 0;
		if (self->ad_gib1skin < 1.0f)
		{
			self.set (&qfields::ad_gib1skin, 0.0f);
		}
		// if (self.ad_gib1frame < 1) self.ad_gib1frame = 0;
		if (self->ad_gib1frame < 1.0f)
		{
			self.set (&qfields::ad_gib1frame, 0.0f);
		}
		// if (!(ad_check_gibsound(self.ad_gib1sound))) self.ad_gib1sound = 0;
		t0 = qc::ad_check_gibsound(self->ad_gib1sound);
		if (!QI(t0))
		{
			self.set (&qfields::ad_gib1sound, 0.0f);
		}
		// self.pos1_x = ad_TRUE;
		QSETF(G->self, fld::pos1, 526270, G->TRUE_);
		// if (self.ad_gib2mdl != "") {
		if (QI(QCPP_SNE(self->ad_gib2mdl, QSTR(53425, ""))))
		{
			// precache_model(self.ad_gib2mdl);
			QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
			// if (self.ad_gib2skin < 1) self.ad_gib2skin = 0;
			if (self->ad_gib2skin < 1.0f)
			{
				self.set (&qfields::ad_gib2skin, 0.0f);
			}
			// if (self.ad_gib2frame < 1) self.ad_gib2frame = 0;
			if (self->ad_gib2frame < 1.0f)
			{
				self.set (&qfields::ad_gib2frame, 0.0f);
			}
			// if (!(ad_check_gibsound(self.ad_gib2sound))) self.ad_gib2sound = 0;
			t0 = qc::ad_check_gibsound(self->ad_gib2sound);
			if (!QI(t0))
			{
				self.set (&qfields::ad_gib2sound, 0.0f);
			}
			// self.pos1_y = ad_TRUE;
			QSETF(G->self, fld::pos1_y, 526293, G->TRUE_);
			// if (self.ad_gib3mdl != "") {
			if (QI(QCPP_SNE(self->ad_gib3mdl, QSTR(53425, ""))))
			{
				// precache_model(self.ad_gib3mdl);
				QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
				// if (self.ad_gib3skin < 1) self.ad_gib3skin = 0;
				if (self->ad_gib3skin < 1.0f)
				{
					self.set (&qfields::ad_gib3skin, 0.0f);
				}
				// if (self.ad_gib3frame < 1) self.ad_gib3frame = 0;
				if (self->ad_gib3frame < 1.0f)
				{
					self.set (&qfields::ad_gib3frame, 0.0f);
				}
				// if (!(ad_check_gibsound(self.ad_gib3sound))) self.ad_gib3sound = 0;
				t0 = qc::ad_check_gibsound(self->ad_gib3sound);
				if (!QI(t0))
				{
					self.set (&qfields::ad_gib3sound, 0.0f);
				}
				// self.pos1_z = ad_TRUE;
				QSETF(G->self, fld::pos1_z, 526316, G->TRUE_);
			}
			// if (self.sounds < 1) self.sounds = 1;
		}
	}
	if (self->sounds < 1.0f)
	{
		self.set (&qfields::sounds, 1.0f);
	}
	// if (self.sounds == 1) {
	if (self->sounds == 1.0f)
	{
		// self.noise = "misc/gibf_fire1.wav";
		self.set (&qfields::noise, game::Str (QSTR(68432, "misc/gibf_fire1.wav")));
		// self.noise1 = "misc/gibf_fire2.wav";
		self.set (&qfields::noise1, game::Str (QSTR(68433, "misc/gibf_fire2.wav")));
		// else if (self.sounds == 4) {
	}
	else if (self->sounds == 4.0f)
	{
		// self.noise = "misc/null.wav";
		self.set (&qfields::noise, game::Str (QSTR(54326, "misc/null.wav")));
		// self.noise1 = "misc/null.wav";
		self.set (&qfields::noise1, game::Str (QSTR(54326, "misc/null.wav")));
	}
	// if (self.noise != "") precache_sound (self.noise);
	if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, self->noise.bits ());
	}
	// if (self.noise1 != "") precache_sound (self.noise1);
	if (QI(QCPP_SNE(self->noise1, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, self->noise1.bits ());
	}
	// if (self.ad_gib1soundx != "") precache_sound (self.ad_gib1soundx);
	if (QI(QCPP_SNE(self->ad_gib1soundx, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, self->ad_gib1soundx.bits ());
	}
	// if (self.ad_gib2soundx != "") precache_sound (self.ad_gib2soundx);
	if (QI(QCPP_SNE(self->ad_gib2soundx, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, self->ad_gib2soundx.bits ());
	}
	// if (self.ad_gib3soundx != "") precache_sound (self.ad_gib3soundx);
	if (QI(QCPP_SNE(self->ad_gib3soundx, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, self->ad_gib3soundx.bits ());
	}
	// self.ad_classtype = ad_CT_MISCGIBF;
	self.set (&qfields::ad_classtype, G->ad_CT_MISCGIBF);
	// self.ad_classgroup = ad_CG_MISCENT;
	self.set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.max_health = ad_MON_GIBTARGET;
	self.set (&qfields::max_health, G->CONTENT_LAVA_);
	// if (self.wait <= 0) self.wait = 5;
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 5.0f);
	}
	// if (self.delay <= 0) self.delay = 3;
	if (self->delay <= 0.0f)
	{
		self.set (&qfields::delay, 3.0f);
	}
	// if (self.waitmin <= 0) self.waitmin = 0.5;
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 0.5f);
	}
	// if (self.style < 1 || self.style > 9) self.style = 0;
	if (self->style < 1.0f || self->style > 9.0f)
	{
		self.set (&qfields::style, 0.0f);
	}
	// if (self.count < 1) self.count = 1;
	if (self->count < 1.0f)
	{
		self.set (&qfields::count, 1.0f);
	}
	// if (self.cnt < 1) self.cnt = 0;
	if (self->cnt < 1.0f)
	{
		self.set (&qfields::cnt, 0.0f);
	}
	// if (self.speed <= 0) self.speed = 600;
	if (self->speed <= 0.0f)
	{
		self.set (&qfields::speed, 600.0f);
	}
	// if (ad_CheckZeroVector(self.ad_gibvel)) self.ad_gibvel = '200 100 0';
	t0 = qc::ad_CheckZeroVector(self->ad_gibvel) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::ad_gibvel, glm::vec3(200.0f, 100.0f, 0.0f));
	}
	// if (ad_CheckZeroVector(self.angles)) {
	t0 = qc::ad_CheckZeroVector(self->angles) != 0.0f;
	if (QI(t0))
	{
		// self.angles = '0 -1 0';
		self.set (&qfields::angles, glm::vec3(0.0f, -1.0f, 0.0f));
		// if (self.target == "") self.target = self.ad_angletarget;
		if (QCPP_SEQ(self->target, QSTR(53425, "")))
		{
			self.set (&qfields::target, self->ad_angletarget);
			// else self.ad_angletarget = self.target;
		}
		else
		{
			self.set (&qfields::ad_angletarget, self->target);
			// ad_SetMovedir();
		}
	}
	qc::ad_SetMovedir();
	// self.lefty = self.lip = ad_TRUE;
	self.set (&qfields::lip, G->TRUE_);
	self.set (&qfields::lefty, G->TRUE_);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_gibfountain_on;
	self.set (&qfields::ad_estate_on, G->ad_misc_gibfountain_on);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// self.nextthink = time + self.waitmin + (self.waitmin * random());
	t0 = G->time + self->waitmin;
	t1 = self->waitmin;
	t1 = t1 * qbi::random();
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// self.think = self.ad_estate_on;
	self.set (&qfields::think, self->ad_estate_on);
	// };
}

// ad/ad_misc.qc:646
void ad_misc_bubble_remove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_remove, 4);
	const Ent self = game::self ();
	// if (other.ad_classtype == self.ad_classtype) return;
	if (E(G->other)->ad_classtype == self->ad_classtype)
	{
		return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// ad/ad_misc.qc:653
void ad_misc_bubble_split ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_split, 1);
	const Ent self = game::self ();
	int ad_bubble;
	// ad_bubble = spawn();
	ad_bubble = QBUILTINI(qb::spawn);
	// ad_bubble.classname = self.classname;
	Ent (ad_bubble).set (&qfields::classname, self->classname);
	// ad_bubble.ad_classtype = ad_CT_BUBBLE;
	Ent (ad_bubble).set (&qfields::ad_classtype, G->ad_CT_BUBBLE);
	// ad_bubble.ad_classgroup = ad_CG_TEMPENT;
	Ent (ad_bubble).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// setmodel (ad_bubble, self.mdl);
	QBUILTIN(qb::setmodel, ad_bubble, self->mdl.bits ());
	// setorigin (ad_bubble, self.origin);
	QBUILTIN(qb::setorigin, ad_bubble, self->origin);
	// ad_bubble.movetype = ad_MOVETYPE_NOCLIP;
	Ent (ad_bubble).set (&qfields::movetype, G->FL_CLIENT_);
	// ad_bubble.solid = ad_SOLID_NOT;
	Ent (ad_bubble).set (&qfields::solid, 0.0f);
	// ad_bubble.velocity = self.velocity;
	Ent (ad_bubble).set (&qfields::velocity, self->velocity);
	// ad_bubble.nextthink = time + 0.5;
	Ent (ad_bubble).set (&qfields::nextthink, G->time + 0.5f);
	// ad_bubble.think = ad_misc_bubble_bob;
	Ent (ad_bubble).set (&qfields::think, G->ad_misc_bubble_bob);
	// ad_bubble.touch = ad_misc_bubble_remove;
	Ent (ad_bubble).set (&qfields::touch, G->ad_misc_bubble_remove);
	// ad_bubble.frame = 1;
	Ent (ad_bubble).set (&qfields::frame, 1.0f);
	// ad_bubble.cnt = 10;
	Ent (ad_bubble).set (&qfields::cnt, 10.0f);
	// setsize (ad_bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, ad_bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.frame = 1;  // Smaller bubble
	self.set (&qfields::frame, 1.0f);
	// self.cnt = 10;
	self.set (&qfields::cnt, 10.0f);
	// if (self.waterlevel != 3) remove (self);
	if (self->waterlevel != 3.0f)
	{
		QBUILTIN(qb::remove, G->self);
	}
	// };
}

// ad/ad_misc.qc:680
void ad_misc_bubble_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_bob, 7);
	const Ent self = game::self ();
	float ad_rnd1, ad_rnd2, ad_rnd3, t0;
	int t1;
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if (self.cnt == 4) ad_misc_bubble_split();
	if (self->cnt == 4.0f)
	{
		qc::ad_misc_bubble_split();
	}
	// if (self.cnt == 20) { remove(self); return; }
	if (self->cnt == 20.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// ad_rnd1 = self.velocity_x + (-10 + (random() * 20));
	t0 = self->velocity.x;
	t1 = QI(qbi::random() * 20.0f);
	ad_rnd1 = t0 + (-10.0f + QF(t1));
	// ad_rnd2 = self.velocity_y + (-10 + (random() * 20));
	t0 = self->velocity.y;
	t1 = QI(qbi::random() * 20.0f);
	ad_rnd2 = t0 + (-10.0f + QF(t1));
	// ad_rnd3 = self.velocity_z + 10 + random() * 10;
	t0 = self->velocity.z + 10.0f;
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
	QSETF(G->self, fld::velocity, 526562, ad_rnd1);
	// self.velocity_y = ad_rnd2;
	QSETF(G->self, fld::velocity_y, 526564, ad_rnd2);
	// self.velocity_z = ad_rnd3;
	QSETF(G->self, fld::velocity_z, 526566, ad_rnd3);
	// self.nextthink = time + 0.5;
	self.set (&qfields::nextthink, G->time + 0.5f);
	// self.think = ad_misc_bubble_bob;
	self.set (&qfields::think, G->ad_misc_bubble_bob);
	// };
}

// ad/ad_misc.qc:710
void ad_misc_bubble_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_spawn, 4);
	const Ent self = game::self ();
	int ad_bubble;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// ad_bubble = spawn();
	ad_bubble = QBUILTINI(qb::spawn);
	// ad_bubble.classname = self.classname;
	Ent (ad_bubble).set (&qfields::classname, self->classname);
	// ad_bubble.ad_classtype = ad_CT_BUBBLE;
	Ent (ad_bubble).set (&qfields::ad_classtype, G->ad_CT_BUBBLE);
	// ad_bubble.ad_classgroup = ad_CG_TEMPENT;
	Ent (ad_bubble).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// ad_bubble.owner = self;
	Ent (ad_bubble).set (&qfields::owner, G->self);
	// setmodel (ad_bubble, self.mdl);
	QBUILTIN(qb::setmodel, ad_bubble, self->mdl.bits ());
	// setorigin (ad_bubble, self.origin);
	QBUILTIN(qb::setorigin, ad_bubble, self->origin);
	// ad_bubble.movetype = ad_MOVETYPE_NOCLIP;
	Ent (ad_bubble).set (&qfields::movetype, G->FL_CLIENT_);
	// ad_bubble.solid = ad_SOLID_NOT;
	Ent (ad_bubble).set (&qfields::solid, 0.0f);
	// ad_bubble.velocity = '0 0 15';
	Ent (ad_bubble).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 15.0f));
	// ad_bubble.nextthink = time + 0.5;
	Ent (ad_bubble).set (&qfields::nextthink, G->time + 0.5f);
	// ad_bubble.think = ad_misc_bubble_bob;
	Ent (ad_bubble).set (&qfields::think, G->ad_misc_bubble_bob);
	// ad_bubble.touch = ad_misc_bubble_remove;
	Ent (ad_bubble).set (&qfields::touch, G->ad_misc_bubble_remove);
	// ad_bubble.frame = ad_bubble.cnt = 0;
	Ent (ad_bubble).set (&qfields::cnt, 0.0f);
	Ent (ad_bubble).set (&qfields::frame, 0.0f);
	// setsize (ad_bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, ad_bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.nextthink = time + random() + 0.5;
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::nextthink, (G->time + F(OFS_RETURN)) + 0.5f);
	// self.think = ad_misc_bubble_spawn;
	self.set (&qfields::think, G->ad_misc_bubble_spawn);
	// };
}

// ad/ad_misc.qc:735
void ad_make_bubbles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_make_bubbles, 3);
	const Ent self = game::self ();
	// self.mdl = ad_SBUBBLE_DROWN;
	self.set (&qfields::mdl, game::Str (G->ad_SBUBBLE_DROWN));
	// ad_misc_bubble_spawn();
	qc::ad_misc_bubble_spawn();
	// };
}

// ad/ad_misc.qc:742
void ad_misc_bubble_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_on, 4);
	const Ent self = game::self ();
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.nextthink = time + 1 + random();
	t0 = QI(G->time + 1.0f);
	t0 = QI(QF(t0) + qbi::random());
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_misc_bubble_spawn;
	self.set (&qfields::think, G->ad_misc_bubble_spawn);
	// };
}

// ad/ad_misc.qc:750
void ad_air_bubbles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_air_bubbles, 2);
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.mdl = ad_SBUBBLE_DROWN;
	game::self ().set (&qfields::mdl, game::Str (G->ad_SBUBBLE_DROWN));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// if (self.style > 0) ad_trigger_setup_bubbles();
	if (E(G->self)->style > 0.0f)
	{
		qc::ad_trigger_setup_bubbles();
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_bubble_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_bubble_on);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
}

// ad/ad_misc.qc:787
void ad_misc_drip_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_reset, 9);
	const Ent self = game::self ();
	int t0;
	// self.touch = ad_SUB_Null;
	self.set (&qfields::touch, G->ad_SUB_Null);
	// self.frame = self.flags = 0;
	self.set (&qfields::flags, 0.0f);
	self.set (&qfields::frame, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.velocity = self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = time + random() + self.wait;
	F(OFS_RETURN) = qbi::random();
	t0 = QI((G->time + F(OFS_RETURN)) + self->wait);
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_misc_drip_spawn;
	self.set (&qfields::think, G->ad_misc_drip_spawn);
	// };
}

// ad/ad_misc.qc:801
void ad_s_splash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_splash1, 5);
	const Ent self = game::self ();
	// void() ad_s_splash1 = [0, ad_s_splash2] {self.nextthink = time+0.05;};
	QCPP_STATE(0.0f, G->ad_s_splash2);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:802
void ad_s_splash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_splash2, 5);
	const Ent self = game::self ();
	// void() ad_s_splash2 = [1, ad_s_splash3] {self.nextthink = time+0.05;};
	QCPP_STATE(1.0f, G->ad_s_splash3);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:803
void ad_s_splash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_splash3, 5);
	const Ent self = game::self ();
	// void() ad_s_splash3 = [2, ad_s_splash4] {self.nextthink = time+0.05;};
	QCPP_STATE(2.0f, G->ad_s_splash4);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:804
void ad_s_splash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_splash4, 5);
	const Ent self = game::self ();
	// void() ad_s_splash4 = [3, ad_s_splash5] {self.nextthink = time+0.05;};
	QCPP_STATE(3.0f, G->ad_s_splash5);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:805
void ad_s_splash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_splash5, 5);
	const Ent self = game::self ();
	// void() ad_s_splash5 = [4, ad_s_splash6] {self.nextthink = time+0.05;};
	QCPP_STATE(4.0f, G->ad_s_splash6);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:806
void ad_s_splash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_splash6, 5);
	const Ent self = game::self ();
	// void() ad_s_splash6 = [5, ad_misc_drip_reset] {self.nextthink = time+0.05;};
	QCPP_STATE(5.0f, G->ad_misc_drip_reset);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:810
void ad_misc_drip_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_touch, 9);
	const Ent self = game::self ();
	int t0, t1;
	glm::vec3 v0;
	// self.touch = ad_SUB_Null;
	self.set (&qfields::touch, G->ad_SUB_Null);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.cnt) self.origin = self.pos1;
	if (self->cnt != 0.0f)
	{
		self.set (&qfields::origin, self->pos1);
	}
	// setorigin(self, self.origin + '0 0 12');
	QBUILTIN(qb::setorigin, G->self, self->origin + glm::vec3(0.0f, 0.0f, 12.0f));
	// if (!(self.spawnflags & ad_MISC_DRIPSILENT)) {
	if (!QI((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// self.lip = random() * 3;
		t0 = QI(qbi::random() * 3.0f);
		self.set (&qfields::lip, QF(t0));
		// if (self.lip < 1) sound (self, ad_CHAN_AUTO, self.noise1, 1, ad_ATTN_STATIC);
		if (self->lip < 1.0f)
		{
			qc::sound(G->self.ofs (), G->cVR_OffHand, QI(self->noise1.bits ()), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else if (self.lip < 2) sound (self, ad_CHAN_AUTO, self.noise2, 1, ad_ATTN_STATIC);
		}
		else if (self->lip < 2.0f)
		{
			qc::sound(G->self.ofs (), G->cVR_OffHand, QI(self->noise2.bits ()), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else sound (self, ad_CHAN_AUTO, self.noise3, 1, ad_ATTN_STATIC);
		}
		else
		{
			qc::sound(G->self.ofs (), G->cVR_OffHand, QI(self->noise3.bits ()), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// particle (self.origin+'0 0 1', '0 0 0.5', self.aflag+random()*4, 5+random()*5);
		}
	}
	v0 = self->origin + glm::vec3(0.0f, 0.0f, 1.0f);
	t0 = QI(self->aflag);
	t1 = QI(qbi::random() * 4.0f);
	t0 = QI(QF(t0) + QF(t1));
	t1 = QI(qbi::random() * 5.0f);
	QBUILTIN(qb::particle, v0, glm::vec3(0.0f, 0.0f, 0.5f), t0, 5.0f + QF(t1));
	// setmodel (self, self.ad_headmdl);
	QBUILTIN(qb::setmodel, G->self, self->ad_headmdl.bits ());
	// ad_s_splash1();
	qc::ad_s_splash1();
	// };
}

// ad/ad_misc.qc:837
void ad_misc_drip_water ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_water, 3);
	const Ent self = game::self ();
	// if (self.ad_attack_finished < time) ad_misc_drip_reset();
	if (self->ad_attack_finished < G->time)
	{
		qc::ad_misc_drip_reset();
	}
	// if (self.origin_z < self.pos1_z) ad_misc_drip_touch();
	if (self->origin.z < self->pos1.z)
	{
		qc::ad_misc_drip_touch();
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_misc.qc:848
void ad_misc_drip_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_spawn, 4);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (!self.enemy) self.enemy = find(world, classname, "player");
	if (!self->enemy)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	}
	// if ( !(self.enemy.flags & ad_FL_CLIENT) ) {
	if (!QI((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_)))
	{
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = ad_misc_drip_spawn;
		self.set (&qfields::think, G->ad_misc_drip_spawn);
		// return;
		return;
	}
	// if (ad_range_distance(self.enemy, ad_TRUE) > self.ad_wakeup_dist) {
	F(OFS_RETURN) = qc::ad_range_distance(QI(self->enemy.bits ()), G->TRUE_);
	if (F(OFS_RETURN) > self->ad_wakeup_dist)
	{
		// self.nextthink = time + random() + self.wait;
		F(OFS_RETURN) = qbi::random();
		t0 = (G->time + F(OFS_RETURN)) + self->wait;
		self.set (&qfields::nextthink, t0);
		// self.think = ad_misc_drip_spawn;
		self.set (&qfields::think, G->ad_misc_drip_spawn);
		// return;
		return;
	}
	// setorigin (self, self.oldorigin);
	QBUILTIN(qb::setorigin, G->self, self->oldorigin);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// if (self.cnt) self.movetype = ad_MOVETYPE_NOCLIP;
	if (self->cnt != 0.0f)
	{
		self.set (&qfields::movetype, G->FL_CLIENT_);
		// else self.movetype = ad_MOVETYPE_FLY;
	}
	else
	{
		self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	}
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.velocity_z = -ad_map_gravity;
	QSETF(G->self, fld::velocity_z, 526868, 0.0f - G->ad_map_gravity);
	// self.think = ad_misc_drip_reset;
	self.set (&qfields::think, G->ad_misc_drip_reset);
	// self.nextthink = time + 3;
	self.set (&qfields::nextthink, G->time + 3.0f);
	// self.touch = ad_misc_drip_touch;
	self.set (&qfields::touch, G->ad_misc_drip_touch);
	// if (self.cnt) {
	if (self->cnt != 0.0f)
	{
		// self.ad_attack_finished = self.nextthink;
		self.set (&qfields::ad_attack_finished, self->nextthink);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = ad_misc_drip_water;
		self.set (&qfields::think, G->ad_misc_drip_water);
	}
	// };
}

// ad/ad_misc.qc:891
void ad_misc_drip_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_on, 3);
	const Ent self = game::self ();
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.nextthink = time + random() + self.wait;
	F(OFS_RETURN) = qbi::random();
	t0 = QI((G->time + F(OFS_RETURN)) + self->wait);
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_misc_drip_spawn;
	self.set (&qfields::think, G->ad_misc_drip_spawn);
	// };
}

// ad/ad_misc.qc:899
void ad_misc_drip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip, 4);
	float t0;
	// if (self.spawnflags & ad_MISC_DRIPBLOOD) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.mdl = ad_SBLOOD_DRIP;
		game::self ().set (&qfields::mdl, game::Str (G->ad_SBLOOD_DRIP));
		// self.ad_headmdl = ad_SBLOOD_SPLASH;
		game::self ().set (&qfields::ad_headmdl, game::Str (G->ad_SBLOOD_SPLASH));
		// self.aflag = 64;
		game::self ().set (&qfields::aflag, 64.0f);
		// else if (self.spawnflags & ad_MISC_DRIPSLIME) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.mdl = ad_SSLIME_DRIP;
		game::self ().set (&qfields::mdl, game::Str (G->ad_SSLIME_DRIP));
		// self.ad_headmdl = ad_SSLIME_SPLASH;
		game::self ().set (&qfields::ad_headmdl, game::Str (G->ad_SSLIME_SPLASH));
		// self.aflag = 48;
		game::self ().set (&qfields::aflag, 48.0f);
		// else {
		// self.mdl = ad_SWATER_DRIP;
	}
	else
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_SWATER_DRIP));
		// self.ad_headmdl = ad_SWATER_SPLASH;
		game::self ().set (&qfields::ad_headmdl, game::Str (G->ad_SWATER_SPLASH));
		// self.aflag = 0;
		game::self ().set (&qfields::aflag, 0.0f);
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// self.noise1 = "misc/drip1.wav";
	game::self ().set (&qfields::noise1, game::Str (QSTR(68434, "misc/drip1.wav")));
	// self.noise2 = "misc/drip2.wav";
	game::self ().set (&qfields::noise2, game::Str (QSTR(68435, "misc/drip2.wav")));
	// self.noise3 = "misc/drip3.wav";
	game::self ().set (&qfields::noise3, game::Str (QSTR(68436, "misc/drip3.wav")));
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, E(G->self)->noise1.bits ());
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, E(G->self)->noise2.bits ());
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, E(G->self)->noise3.bits ());
	// if (self.wait <= 0) self.wait = 3;
	if (E(G->self)->wait <= 0.0f)
	{
		game::self ().set (&qfields::wait, 3.0f);
	}
	// if (self.ad_wakeup_dist <= 0) self.ad_wakeup_dist = 1024;
	if (E(G->self)->ad_wakeup_dist <= 0.0f)
	{
		game::self ().set (&qfields::ad_wakeup_dist, 1024.0f);
	}
	// self.ad_classtype = ad_CT_MISCDRIP;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MISCDRIP);
	// self.ad_classgroup = ad_CG_MISCENT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.height = pointcontents(self.origin);
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	game::self ().set (&qfields::height, F(OFS_RETURN));
	// if (self.height < ad_CONTENT_SOLID) {
	if (E(G->self)->height < G->CONTENT_SOLID_)
	{
		// dprint ("\b[MISCDRIP]\b Spawned inside liquid!\n");
		QBUILTIN(qb::dprint, QSTR(68437, ".......... Spawned inside liquid!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// else if (self.height == ad_CONTENT_SOLID) {
	if (E(G->self)->height == G->CONTENT_SOLID_)
	{
		// self.origin_z = self.origin_z - 2;
		QSETF(G->self, fld::origin_z, 526986, E(G->self)->origin.z - 2.0f);
	}
	// self.oldorigin = self.origin;
	game::self ().set (&qfields::oldorigin, E(G->self)->origin);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.pos1 = self.origin;
	game::self ().set (&qfields::pos1, E(G->self)->origin);
	// traceline (self.pos1, self.pos1 + '0 0 -4096', ad_TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->pos1, E(G->self)->pos1 + glm::vec3(0.0f, 0.0f, -4096.0f), G->TRUE_, G->self);
	// self.pos2 = trace_endpos;
	game::self ().set (&qfields::pos2, G->trace_endpos);
	// self.count = 8;
	game::self ().set (&qfields::count, 8.0f);
	// if (trace_inwater) self.cnt = ad_TRUE;
	if (G->trace_inwater != 0.0f)
	{
		game::self ().set (&qfields::cnt, G->TRUE_);
		// else self.count = 0;
	}
	else
	{
		game::self ().set (&qfields::count, 0.0f);
		// while (self.count > 0) {
	}
	for (;;)
	{
		frame.loop (3);
		if (!(E(G->self)->count > 0.0f)) break;
		// if (fabs(self.pos2_z-self.pos1_z) < 8) self.count = 0;
		t0 = qbi::fabs(E(G->self)->pos2.z - E(G->self)->pos1.z) < 8.0f;
		if (QI(t0))
		{
			game::self ().set (&qfields::count, 0.0f);
		}
		// self.ad_pos3 = self.pos1;
		game::self ().set (&qfields::ad_pos3, E(G->self)->pos1);
		// self.ad_pos3_z = self.pos1_z + ((self.pos2_z - self.pos1_z)*0.5);
		t0 = E(G->self)->pos1.z + ((E(G->self)->pos2.z - E(G->self)->pos1.z) * 0.5f);
		QSETF(G->self, fld::ad_pos3_z, 527035, t0);
		// traceline (self.pos1, self.ad_pos3, ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->pos1, E(G->self)->ad_pos3, G->TRUE_, G->self);
		// if (trace_inwater) self.pos2 = self.ad_pos3;
		if (G->trace_inwater != 0.0f)
		{
			game::self ().set (&qfields::pos2, E(G->self)->ad_pos3);
			// else self.pos1 = self.ad_pos3;
		}
		else
		{
			game::self ().set (&qfields::pos1, E(G->self)->ad_pos3);
			// self.count = self.count - 1;
		}
		game::self ().set (&qfields::count, E(G->self)->count - 1.0f);
	}
	// }
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_drip_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_drip_on);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
}

// ad/ad_misc.qc:989
void ad_fx_drip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fx_drip, 1);
	// void() ad_fx_drip = { ad_misc_drip(); };
	QCPP_CALL(527071, 0, qct::ad_misc_drip);
}

// ad/ad_misc.qc:1028
void ad_misc_smoke_model ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke_model, 7);
	const Ent self = game::self ();
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// if (self.count > 59) self.count = 0;
	if (self->count > 59.0f)
	{
		self.set (&qfields::count, 0.0f);
	}
	// self.frame = self.count;
	self.set (&qfields::frame, self->count);
	// self.think = ad_misc_smoke_model;
	self.set (&qfields::think, G->ad_misc_smoke_model);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_misc.qc:1037
void ad_misc_smoke_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke_on, 4);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_on(QI(self->ad_part_emitter.bits ()));
	}
	// if (self.mdl != "") {
	if (QI(QCPP_SNE(self->mdl, QSTR(53425, ""))))
	{
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
		// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.skin = self.ad_exactskin;
		self.set (&qfields::skin, self->ad_exactskin);
		// self.count = rint(random()*59);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 59.0f);
		self.set (&qfields::count, F(OFS_RETURN));
		// ad_misc_smoke_model();
		qc::ad_misc_smoke_model();
	}
	// };
}

// ad/ad_misc.qc:1055
void ad_misc_smoke_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke_off, 5);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (self.mdl != "") {
	if (QI(QCPP_SNE(self->mdl, QSTR(53425, ""))))
	{
		// self.modelindex = 0; // Make sure no model
		self.set (&qfields::modelindex, 0.0f);
		// self.model = "";  // Hide model
		self.set (&qfields::model, game::Str (QSTR(53425, "")));
	}
	// };
}

// ad/ad_misc.qc:1066
void ad_misc_smoke_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke_setup, 3);
	glm::vec3 v0;
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// if (!self.ad_movetarget)
		if (!E(G->self)->ad_movetarget)
		{
			// self.ad_movetarget = find(world, targetname, self.target);
			QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->target.bits ());
			game::self ().set (&qfields::ad_movetarget, Ent (I(OFS_RETURN)));
		}
		// if (self.ad_movetarget) {
		if (E(G->self)->ad_movetarget)
		{
			// if (self.ad_movetarget.ad_bsporigin) self.dest1 = ad_bmodel_origin(self.ad_movetarget);
			if (E(E(G->self)->ad_movetarget)->ad_bsporigin != 0.0f)
			{
				QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(E(G->self)->ad_movetarget.bits ())));
				QSETV3(G->self, fld::dest1, 527146, QV(OFS_RETURN));
				// else self.dest1 = self.ad_movetarget.origin;
			}
			else
			{
				v0 = E(E(G->self)->ad_movetarget)->origin;
				game::self ().set (&qfields::dest1, v0);
				// self.movedir = normalize(self.dest1 - self.origin);
			}
			QSETV(OFS_RETURN, qbi::normalize(E(G->self)->dest1 - E(G->self)->origin));
			QSETV3(G->self, fld::movedir, 527157, QV(OFS_RETURN));
			// self.angles = vectoangles(self.movedir);
			QBUILTIN(qb::vectoangles, E(G->self)->movedir);
			QSETV3(G->self, fld::angles, 527161, QV(OFS_RETURN));
			// self.angles_y = self.angles_y + 180;
			QSETF(G->self, fld::angles_y, 527165, E(G->self)->angles.y + 180.0f);
			// if (self.ad_part_emitter) self.ad_part_emitter.ad_dpp_vel = self.movedir*self.height;
			if (E(G->self)->ad_part_emitter)
			{
				v0 = E(G->self)->movedir * E(G->self)->height;
				Ent (E(G->self)->ad_part_emitter).set (&qfields::ad_dpp_vel, v0);
			}
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_smoke_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_smoke_on);
	// self.ad_estate_off = ad_misc_smoke_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_misc_smoke_off);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
}

// ad/ad_misc.qc:1095
void ad_misc_smoke ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke, 4);
	const Ent self = game::self ();
	int t0, t1;
	// self.mdl = "progs/misc_smoke.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(68438, "progs/misc_smoke.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.ad_classtype = ad_CT_MISCSMOKE;
	self.set (&qfields::ad_classtype, G->ad_CT_MISCSMOKE);
	// self.ad_classgroup = ad_CG_MISCENT;
	self.set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (!self.ad_exactskin) self.ad_exactskin = 0; // Default = 0
	if (!QI(self->ad_exactskin))
	{
		self.set (&qfields::ad_exactskin, 0.0f);
	}
	// if (self.wait < 0.1) self.wait = 0.1;
	if (self->wait < 0.100000001f)
	{
		self.set (&qfields::wait, 0.100000001f);
	}
	// if (self.delay <= 0) self.delay = 0.1;
	if (self->delay <= 0.0f)
	{
		self.set (&qfields::delay, 0.100000001f);
	}
	// if (self.height <= 0) self.height = 0.5 + random()*0.5;
	if (self->height <= 0.0f)
	{
		t0 = QI(qbi::random() * 0.5f);
		self.set (&qfields::height, 0.5f + QF(t0));
	}
	// if (ad_engine == ad_ENG_DPEXT) {
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		// self.effects = self.effects + ad_EF_NOSHADOW;
		self.set (&qfields::effects, self->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// else {
		// if (!self.alpha) self.alpha = 0.5+random()*0.25;
	}
	else if (!QI(self->alpha))
	{
		t0 = QI(qbi::random() * 0.25f);
		self.set (&qfields::alpha, 0.5f + QF(t0));
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.movedir = v_up;
	self.set (&qfields::movedir, G->v_up);
	// if (ad_CheckZeroVector(self.angles)) self.angles_y = rint(random()*360);
	t0 = QI(qc::ad_CheckZeroVector(self->angles) != 0.0f);
	if (t0)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->self, fld::angles_y, 527251, F(OFS_RETURN));
	}
	// if (ad_ext_dppart) {
	if (G->ad_ext_dppart != 0.0f)
	{
		// if (self.spawnflags & ad_MISC_SMOKENODPMDL) self.mdl = "";
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			self.set (&qfields::mdl, game::Str (QSTR(53425, "")));
		}
		// if (ad_query_configflag(ad_SVR_PARTICLES) && !(self.spawnflags & ad_MISC_SMOKENODPFX) ) {
		t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		t1 = QI(QF(t0) != 0.0f);
		if (t1)
		{
			t1 = QI(!(float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		if (QF(t0) && QF(t1))
		{
			// self.ad_part_active = ad_PARTICLE_STYLE_SMOKE;
			self.set (&qfields::ad_part_active, G->VR_TD_FROM_);
			// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF))
			if ((float)((int)self->spawnflags & (int)65.0f) != 0.0f)
			{
				// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_OFF);
				I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self.ofs (), G->self.ofs (), self->ad_part_active, G->TRUE_);
				self.set (&qfields::ad_part_emitter, Ent (I(OFS_RETURN)));
				// else self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, ad_PARTICLE_START_ON);
			}
			else
			{
				I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self.ofs (), G->self.ofs (), self->ad_part_active, G->VR_ATT_DAGGER_);
				self.set (&qfields::ad_part_emitter, Ent (I(OFS_RETURN)));
				// else {
				// if (self.spawnflags & ad_MISC_SMOKENOQSMDL) self.mdl = "";
			}
		}
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (QSTR(53425, "")));
	}
	// self.nextthink = time + 0.1 + (rint(random()*10) * 0.1);
	t0 = QI(G->time + 0.100000001f);
	t1 = QI(qbi::rint(qbi::random() * 10.0f) * 0.100000001f);
	t0 = QI(QF(t0) + QF(t1));
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_misc_smoke_setup;
	self.set (&qfields::think, G->ad_misc_smoke_setup);
	// };
}

// ad/ad_misc.qc:1176
void ad_misc_sparks_fade1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_sparks_fade1, 7);
	const Ent self = game::self ();
	// void() ad_misc_sparks_fade1 = [0, ad_misc_sparks_fade2] {self.alpha = 0.8; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_misc_sparks_fade2);
	self.set (&qfields::alpha, 0.800000012f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:1177
void ad_misc_sparks_fade2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_sparks_fade2, 7);
	const Ent self = game::self ();
	// void() ad_misc_sparks_fade2 = [0, ad_misc_sparks_fade3] {self.alpha = 0.6; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_misc_sparks_fade3);
	self.set (&qfields::alpha, 0.600000024f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:1178
void ad_misc_sparks_fade3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_sparks_fade3, 7);
	const Ent self = game::self ();
	// void() ad_misc_sparks_fade3 = [0, ad_misc_sparks_fade4] {self.alpha = 0.4; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_misc_sparks_fade4);
	self.set (&qfields::alpha, 0.400000006f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:1179
void ad_misc_sparks_fade4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_sparks_fade4, 7);
	const Ent self = game::self ();
	// void() ad_misc_sparks_fade4 = [0, ad_SUB_Remove] {self.alpha = 0.2; self.nextthink = time + 0.05;};
	QCPP_STATE(0.0f, G->ad_SUB_Remove);
	self.set (&qfields::alpha, 0.200000003f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:1184
void ad_misc_spark_switchoff ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_spark_switchoff, 1);
	const Ent self = game::self ();
	float t0;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.wait > 0) {
	if (self->wait > 0.0f)
	{
		// self.think = ad_misc_spark_spawn;
		self.set (&qfields::think, G->ad_misc_spark_spawn);
		// self.nextthink = time + self.wait + (random()*self.wait);
		t0 = G->time + self->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * self->wait);
		self.set (&qfields::nextthink, t0);
	}
	// }
}

// ad/ad_misc.qc:1199
void ad_misc_spark_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_spark_spawn, 4);
	const Ent self = game::self ();
	float ad_loopvar, t0, t1;
	int ad_spark;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.fixangle > 0) {
	if (self->fixangle > 0.0f)
	{
		// self.angles = '0 0 0';
		self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles_y = rint(random()*360);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 360.0f);
		QSETF(G->self, fld::angles_y, 527371, F(OFS_RETURN));
		// makevectors (self.angles);
		QBUILTIN(qb::makevectors, self->angles);
		// self.movedir = v_forward;
		self.set (&qfields::movedir, G->v_forward);
	}
	// ad_loopvar = (0.5 + random()*0.5)*self.cnt;
	t0 = qbi::random() * 0.5f;
	ad_loopvar = (0.5f + t0) * self->cnt;
	// while (ad_loopvar > 0) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_loopvar > 0.0f)) break;
		// ad_spark = spawn();
		ad_spark = QBUILTINI(qb::spawn);
		// ad_spark.ad_classtype = ad_CT_TEMPSPARK;
		Ent (ad_spark).set (&qfields::ad_classtype, G->ad_CT_TEMPSPARK);
		// ad_spark.ad_classgroup = ad_CG_TEMPENT;
		Ent (ad_spark).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
		// ad_spark.owner = self;
		Ent (ad_spark).set (&qfields::owner, G->self);
		// ad_spark.movetype = ad_MOVETYPE_BOUNCE;
		Ent (ad_spark).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
		// ad_spark.solid = ad_SOLID_TRIGGER;
		Ent (ad_spark).set (&qfields::solid, G->TRUE_);
		// setmodel (ad_spark, self.mdl);
		QBUILTIN(qb::setmodel, ad_spark, self->mdl.bits ());
		// setorigin (ad_spark, self.origin);
		QBUILTIN(qb::setorigin, ad_spark, self->origin);
		// setsize (ad_spark, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, ad_spark, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_spark.gravity = 0.3;
		Ent (ad_spark).set (&qfields::gravity, 0.300000012f);
		// ad_spark.velocity = ad_vecrand(0,self.height,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, self->height, G->TRUE_));
		Ent (ad_spark).set (&qfields::velocity, QV(OFS_RETURN));
		// ad_spark.velocity = ad_spark.velocity + (self.movedir * self.speed);
		v0 = E(ad_spark)->velocity + (self->movedir * self->speed);
		Ent (ad_spark).set (&qfields::velocity, v0);
		// ad_spark.avelocity = '300 300 300';
		Ent (ad_spark).set (&qfields::avelocity, glm::vec3(300.0f, 300.0f, 300.0f));
		// ad_spark.nextthink = time + 0.5 + 1.5*random();
		t0 = G->time + 0.5f;
		t1 = 1.5f * qbi::random();
		t0 = t0 + t1;
		Ent (ad_spark).set (&qfields::nextthink, t0);
		// ad_spark.think = ad_misc_sparks_fade1;
		Ent (ad_spark).set (&qfields::think, G->ad_misc_sparks_fade1);
		// if (ad_engine == ad_ENG_DPEXT) ad_spark.effects = ad_spark.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			Ent (ad_spark).set (&qfields::effects, E(ad_spark)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// if (random() < 0.33) ad_spark.skin = 0;
		t0 = qbi::random() < 0.330000013f;
		if (QI(t0))
		{
			Ent (ad_spark).set (&qfields::skin, 0.0f);
			// else if (random() < 0.5) ad_spark.skin = 1;
		}
		else
		{
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				Ent (ad_spark).set (&qfields::skin, 1.0f);
				// else ad_spark.skin = 2;
			}
			else
			{
				Ent (ad_spark).set (&qfields::skin, 2.0f);
				// if (self.spawnflags & ad_MISC_SPARKBLUE) ad_spark.skin = ad_spark.skin + 3;
			}
		}
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			Ent (ad_spark).set (&qfields::skin, E(ad_spark)->skin + 3.0f);
			// else if (self.spawnflags & ad_MISC_SPARKPALE) ad_spark.skin = ad_spark.skin + 6;
		}
		else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			Ent (ad_spark).set (&qfields::skin, E(ad_spark)->skin + 6.0f);
			// else if (self.spawnflags & ad_MISC_SPARKRED) ad_spark.skin = ad_spark.skin + 9;
		}
		else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			Ent (ad_spark).set (&qfields::skin, E(ad_spark)->skin + 9.0f);
		}
		// ad_loopvar = ad_loopvar - 1;
		ad_loopvar = ad_loopvar - 1.0f;
	}
	// }
	// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, self.volume, self.distance);
	if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), self->volume, self->distance);
	}
	// if (self.target) {
	if (self->target.id ())
	{
		// ad_SUB_UseTargets();
		qc::ad_SUB_UseTargets();
		// self.nextthink = time + 0.1 + random() * 0.2;
		t0 = G->time + 0.100000001f;
		t1 = qbi::random() * 0.200000003f;
		t0 = t0 + t1;
		self.set (&qfields::nextthink, t0);
		// self.think = ad_misc_spark_switchoff;
		self.set (&qfields::think, G->ad_misc_spark_switchoff);
		// };
		return;
	}
	// if (self.wait > 0) {
	if (self->wait > 0.0f)
	{
		// self.nextthink = time + 0.2 + self.wait + (random()*self.wait);
		t0 = (G->time + 0.200000003f) + self->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * self->wait);
		self.set (&qfields::nextthink, t0);
		// self.think = ad_misc_spark_spawn;
		self.set (&qfields::think, G->ad_misc_spark_spawn);
	}
	// };
}

// ad/ad_misc.qc:1270
void ad_misc_spark_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_spark_on, 4);
	const Ent self = game::self ();
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.nextthink = time + 0.1 + random();
	t0 = QI(G->time + 0.100000001f);
	t0 = QI(QF(t0) + qbi::random());
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_misc_spark_spawn;
	self.set (&qfields::think, G->ad_misc_spark_spawn);
	// };
}

// ad/ad_misc.qc:1278
void ad_misc_spark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_spark, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.mdl = "progs/misc_spark.mdl";
	game::self ().set (&qfields::mdl, game::Str (QSTR(68439, "progs/misc_spark.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// if (self.sounds == 1) self.noise = "misc/spark.wav";
	if (E(G->self)->sounds == 1.0f)
	{
		game::self ().set (&qfields::noise, game::Str (QSTR(68440, "misc/spark.wav")));
	}
	// if (self.noise != "") precache_sound (self.noise);
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, E(G->self)->noise.bits ());
	}
	// if (self.distance < 0.1 || self.distance > ad_ATTN_STATIC) self.distance = ad_ATTN_STATIC;
	t0 = QI(E(G->self)->distance < 0.100000001f);
	if (!t0)
	{
		t1 = E(G->self)->distance > G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) || t1)
	{
		game::self ().set (&qfields::distance, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// if (self.volume < 0.1 || self.volume > 1) self.volume = 1;
	t0 = QI(E(G->self)->volume < 0.100000001f);
	if (!t0)
	{
		t1 = E(G->self)->volume > 1.0f;
	}
	if (QF(t0) || t1)
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	// self.ad_classtype = ad_CT_MISCSPARK;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MISCSPARK);
	// self.ad_classgroup = ad_CG_MISCENT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (!self.wait) self.wait = 2;  // -1 = spark once and turn off
	if (!QI(E(G->self)->wait))
	{
		game::self ().set (&qfields::wait, 2.0f);
	}
	// if (!self.cnt) self.cnt = 16;
	if (!QI(E(G->self)->cnt))
	{
		game::self ().set (&qfields::cnt, 16.0f);
	}
	// if (!self.speed) self.speed = 40;
	if (!QI(E(G->self)->speed))
	{
		game::self ().set (&qfields::speed, 40.0f);
	}
	// if (!self.height) self.height = 20;
	if (!QI(E(G->self)->height))
	{
		game::self ().set (&qfields::height, 20.0f);
	}
	// self.ad_estate = ad_ESTATE_OFF;
	game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (ad_CheckZeroVector(self.angles)) self.angles = '0 360 0';
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->angles) != 0.0f);
	if (t0)
	{
		game::self ().set (&qfields::angles, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// self.mangle = self.angles;
	game::self ().set (&qfields::mangle, E(G->self)->angles);
	// ad_SetMovedir();
	qc::ad_SetMovedir();
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_spark_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_spark_on);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
}

// ad/ad_misc.qc:1333
void ad_misc_shake_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_shake_think, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_d, t0;
	int ad_plyr;
	// if (self.ad_attack_finished < time || self.ad_estate & ad_ESTATE_BLOCK) {
	t0 = self->ad_attack_finished < G->time;
	if (!QI(t0))
	{
		t1 = (float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	if (t0 || t1)
	{
		// if (self.noise2) sound (self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
		if (self->noise2.id ())
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), 1.0f, G->TRUE_);
		}
		// if (self.ad_estate == ad_ESTATE_ON) self.ad_estate = ad_ESTATE_OFF;
		if (self->ad_estate == G->TRUE_)
		{
			self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		}
		// return;
		return;
	}
	// ad_plyr = findradius(self.origin, self.count);
	ad_plyr = QBUILTINI(qb::findradius, self->origin, self->count);
	// while(ad_plyr) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_plyr) break;
		// if (ad_plyr.flags & ad_FL_CLIENT) {
		if ((float)((int)E(ad_plyr)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_d = vlen(self.origin - ad_plyr.origin);
			ad_d = qbi::vlen(self->origin - E(ad_plyr)->origin);
			// ad_d = (self.count - ad_d)/self.count;
			ad_d = (self->count - ad_d) / self->count;
			// if (ad_d > 0) {
			if (ad_d > 0.0f)
			{
				// ad_plyr.punchangle_x = -1 * (random() + (0.025*self.dmg*ad_d));
				F(OFS_RETURN) = qbi::random();
				QSETF(ad_plyr, fld::punchangle_x, 527655, -1.0f * (F(OFS_RETURN) + ((0.0250000004f * self->dmg) * ad_d)));
				// if (ad_plyr.flags & ad_FL_ONGROUND && !(self.spawnflags & ad_MISC_SHAKEVIEWONLY)) {
				t0 = (float)((int)E(ad_plyr)->flags & (int)G->FL_ONGROUND_);
				t1 = t0 != 0.0f;
				if (QI(t1))
				{
					t1 = !(float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
				}
				if (t0 && t1)
				{
					// ad_d = self.dmg*ad_d;
					ad_d = self->dmg * ad_d;
					// ad_plyr.velocity_x = ad_plyr.velocity_x + (random()*ad_d*2 - ad_d);
					t0 = E(ad_plyr)->velocity.x;
					t1 = qbi::random() * ad_d;
					t0 = t0 + ((t1 * 2.0f) - ad_d);
					QSETF(ad_plyr, fld::velocity, 527674, t0);
					// ad_plyr.velocity_y = ad_plyr.velocity_y + (random()*ad_d*2 - ad_d);
					t0 = E(ad_plyr)->velocity.y;
					t1 = qbi::random() * ad_d;
					t0 = t0 + ((t1 * 2.0f) - ad_d);
					QSETF(ad_plyr, fld::velocity_y, 527682, t0);
					// ad_plyr.velocity_z = ad_plyr.velocity_z + (random()*ad_d);
					t0 = E(ad_plyr)->velocity.z;
					t1 = qbi::random() * ad_d;
					t0 = t0 + t1;
					QSETF(ad_plyr, fld::velocity_z, 527688, t0);
				}
				// ad_plyr = ad_plyr.chain;
			}
		}
		ad_plyr = E(ad_plyr)->chain.ofs ();
	}
	// }
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_misc_shake_think;
	self.set (&qfields::think, G->ad_misc_shake_think);
	// };
}

// ad/ad_misc.qc:1378
void ad_misc_shake_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_shake_on, 4);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.noise1) sound (self, ad_CHAN_VOICE, self.noise1, 1, ad_ATTN_NORM);
	if (self->noise1.id ())
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
	}
	// self.ad_attack_finished = time + self.wait;
	self.set (&qfields::ad_attack_finished, G->time + self->wait);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_misc_shake_think;
	self.set (&qfields::think, G->ad_misc_shake_think);
	// };
}

// ad/ad_misc.qc:1392
void ad_misc_shake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_shake, 3);
	const Ent self = game::self ();
	// if (self.sounds == 1) {
	if (self->sounds == 1.0f)
	{
		// self.noise1 = "misc/rumbleloop.wav";
		self.set (&qfields::noise1, game::Str (QSTR(68441, "misc/rumbleloop.wav")));
		// self.noise2 = "misc/rumbleoff.wav";
		self.set (&qfields::noise2, game::Str (QSTR(68442, "misc/rumbleoff.wav")));
		// else {
		// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
	}
	else
	{
		if (QCPP_SEQ(self->noise1, QSTR(53425, "")))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(self->noise2, QSTR(53425, "")))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
		}
		// precache_sound (self.noise1);
	}
	QBUILTIN(qb::precache_sound, self->noise1.bits ());
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, self->noise2.bits ());
	// self.ad_classtype = ad_CT_MISCSHAKE;
	self.set (&qfields::ad_classtype, G->ad_CT_MISCSHAKE);
	// self.ad_classgroup = ad_CG_MISCENT;
	self.set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// if (!self.dmg) self.dmg = 120;
	if (!QI(self->dmg))
	{
		self.set (&qfields::dmg, 120.0f);
	}
	// if (self.count <= 0) self.count = 200;
	if (self->count <= 0.0f)
	{
		self.set (&qfields::count, 200.0f);
	}
	// if (self.wait <= 0) self.wait = 2;
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 2.0f);
	}
	// self.ad_attack_finished = 0;
	self.set (&qfields::ad_attack_finished, 0.0f);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_shake_on;
	self.set (&qfields::ad_estate_on, G->ad_misc_shake_on);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_misc.qc:1419
void ad_info_screenshake ()
{
	const FnFrame frame (fnum::ad_info_screenshake, 4);
	const Ent self = game::self ();
	// void() ad_info_screenshake = { self.wait = self.ltime; ad_misc_shake(); };
	self.set (&qfields::wait, self->ltime);
	qc::ad_misc_shake();
}

// ad/ad_misc.qc:1451
void ad_misc_marshlight_move ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight_move, 3);
	const Ent self = game::self ();
	float t0, t1;
	glm::vec3 v0;
	// if (self.ad_attack_finished < time) { remove(self); return; }
	if (self->ad_attack_finished < G->time)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) {
	if ((float)((int)E(self->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		// if (self.ad_attack_finished == ad_LARGE_TIMER) {
		if (self->ad_attack_finished == G->ad_LARGE_TIMER)
		{
			// self.ad_attack_finished = time + random() + random()*2;
			F(OFS_RETURN) = qbi::random();
			t0 = G->time + F(OFS_RETURN);
			t1 = qbi::random() * 2.0f;
			t0 = t0 + t1;
			self.set (&qfields::ad_attack_finished, t0);
		}
		// self.think = ad_misc_marshlight_move;
	}
	self.set (&qfields::think, G->ad_misc_marshlight_move);
	// self.nextthink = time + self.owner.speed;
	t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 527801));
	QCPP_STOREP(QI(t1), QI(G->time + E(self->owner)->speed));
	// if (self.lefty > 1) self.lefty = self.lefty - 0.15;
	if (self->lefty > 1.0f)
	{
		t1 = QF(QCPP_ADDRESS(G->self, fld::lefty, 527808));
		QCPP_STOREP(QI(t1), QI(self->lefty - 0.150000006f));
	}
	// if (self.lefty < 1) self.lefty = 1;
	if (self->lefty < 1.0f)
	{
		self.set (&qfields::lefty, 1.0f);
	}
	// self.pos1 = (self.owner.origin - self.origin) * 0.2;
	v0 = (E(self->owner)->origin - self->origin) * 0.200000003f;
	self.set (&qfields::pos1, v0);
	// self.pos2 = self.velocity * 0.8;
	self.set (&qfields::pos2, self->velocity * 0.800000012f);
	// self.velocity = self.pos2 + self.pos1;
	self.set (&qfields::velocity, self->pos2 + self->pos1);
	// if ( (random() < 0.03) && (self.ltime < time) ) {
	t0 = qbi::random() < 0.0299999993f;
	if (QI(t0))
	{
		t1 = self->ltime < G->time;
	}
	if (t0 && t1)
	{
		// self.ltime = time + self.owner.waitmin; // Reset timer
		self.set (&qfields::ltime, G->time + E(self->owner)->waitmin);
		// self.lefty = self.owner.ad_waitmin2;  // Reset velocity
		self.set (&qfields::lefty, E(self->owner)->ad_waitmin2);
	}
	// self.velocity = normalize(self.velocity);
	QSETV(OFS_RETURN, qbi::normalize(self->velocity));
	self.set (&qfields::velocity, QV(OFS_RETURN));
	// self.velocity = self.velocity * (20 + (random()*8) * self.lefty);
	v0 = self->velocity;
	t0 = qbi::random() * 8.0f;
	v0 = v0 * (20.0f + (t0 * self->lefty));
	self.set (&qfields::velocity, v0);
	// if (self.owner.pos1_z == -1) {
	if (E(self->owner)->pos1.z == -1.0f)
	{
		// self.height = self.height + self.lip;
		t0 = self->height + self->lip;
		t1 = QF(QCPP_ADDRESS(G->self, fld::height, 527867));
		QCPP_STOREP(QI(t1), QI(t0));
		// if (self.lip == 1 && self.height > self.owner.pos1_y)
		if (self->lip == 1.0f && self->height > E(self->owner)->pos1.y)
		{
			// self.height = self.owner.pos1_x;
			self.set (&qfields::height, E(self->owner)->pos1.x);
			// else if (self.lip == -1 && self.height < self.owner.pos1_x)
		}
		else
		{
			if (self->lip == -1.0f && self->height < E(self->owner)->pos1.x)
			{
				// self.height = self.owner.pos1_y;
				self.set (&qfields::height, E(self->owner)->pos1.y);
			}
			// if (self.height < self.owner.pos1_x || self.height > self.owner.pos1_y)
		}
		t1 = E(self->owner)->pos1.x;
		t0 = self->height < t1;
		if (!QI(t0))
		{
			t1 = self->height > E(self->owner)->pos1.y;
		}
		if (t0 || t1)
		{
			// self.height = self.owner.pos1_x + (rint( random() * fabs(self.owner.pos1_y - self.owner.pos1_x) ) );
			t0 = E(self->owner)->pos1.x;
			F(OFS_RETURN) = qbi::random();
			F(OFS_PARM0) = E(self->owner)->pos1.y - E(self->owner)->pos1.x;
			t1 = F(OFS_RETURN);
			QCPP_BUILTIN(527916, 1, 37); // fabs
			t0 = t0 + qbi::rint(t1 * F(OFS_RETURN));
			self.set (&qfields::height, t0);
		}
		// self.frame = self.height;
		self.set (&qfields::frame, self->height);
	}
	// };
}

// ad/ad_misc.qc:1504
void ad_misc_marshlight_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight_spawn, 4);
	const Ent self = game::self ();
	float t0;
	int t1, t2;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.ad_movetarget = spawn();
	QBUILTIN(qb::spawn);
	self.set (&qfields::ad_movetarget, Ent (I(OFS_RETURN)));
	// self.ad_movetarget.classname = self.classname;
	Ent (self->ad_movetarget).set (&qfields::classname, self->classname);
	// self.ad_movetarget.ad_classtype = ad_CT_BUBBLE;
	Ent (self->ad_movetarget).set (&qfields::ad_classtype, G->ad_CT_BUBBLE);
	// self.ad_movetarget.ad_classgroup = ad_CG_TEMPENT;
	Ent (self->ad_movetarget).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// self.ad_movetarget.owner = self;
	Ent (self->ad_movetarget).set (&qfields::owner, G->self);
	// self.ad_movetarget.ad_attack_finished = ad_LARGE_TIMER;
	Ent (self->ad_movetarget).set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	// if (self.ad_bubble_count > 1) {
	if (self->ad_bubble_count > 1.0f)
	{
		// if (random() < 0.2) setmodel(self.ad_movetarget, self.ad_headmdl);
		t0 = qbi::random() < 0.200000003f;
		if (QI(t0))
		{
			QBUILTIN(qb::setmodel, self->ad_movetarget.bits (), self->ad_headmdl.bits ());
			// else setmodel(self.ad_movetarget, self.mdl);
		}
		else
		{
			QBUILTIN(qb::setmodel, self->ad_movetarget.bits (), self->mdl.bits ());
			// else setmodel(self.ad_movetarget, self.ad_headmdl);
		}
	}
	else
	{
		QBUILTIN(qb::setmodel, self->ad_movetarget.bits (), self->ad_headmdl.bits ());
		// self.ad_movetarget.movetype = ad_MOVETYPE_NOCLIP;
	}
	Ent (self->ad_movetarget).set (&qfields::movetype, G->FL_CLIENT_);
	// self.ad_movetarget.solid = ad_SOLID_NOT;
	Ent (self->ad_movetarget).set (&qfields::solid, 0.0f);
	// if (self.lefty) {
	if (self->lefty != 0.0f)
	{
		// self.ad_movetarget.frame = self.ad_color_x;
		Ent (self->ad_movetarget).set (&qfields::frame, self->ad_color.x);
		// self.ad_movetarget.skin = 0;
		Ent (self->ad_movetarget).set (&qfields::skin, 0.0f);
		// else {
		// self.ad_movetarget.frame = self.ad_movetarget.skin = 0;
	}
	else
	{
		t0 = self->ad_movetarget.bits ();
		Ent (self->ad_movetarget).set (&qfields::skin, 0.0f);
		Ent (QI(t0)).set (&qfields::frame, 0.0f);
		// if (self.pos1_x != self.pos1_y) {
		if (self->pos1.x != self->pos1.y)
		{
			// self.ad_movetarget.height = self.pos1_x + (rint( random() * fabs(self.pos1_y - self.pos1_x) ) );
			t0 = self->ad_movetarget.bits ();
			t1 = QI(self->pos1.x);
			F(OFS_RETURN) = qbi::random();
			F(OFS_PARM0) = self->pos1.y - self->pos1.x;
			t2 = QI(F(OFS_RETURN));
			QCPP_BUILTIN(528001, 1, 37); // fabs
			t1 = QI(QF(t1) + qbi::rint(QF(t2) * F(OFS_RETURN)));
			Ent (QI(t0)).set (&qfields::height, QF(t1));
			// self.ad_movetarget.frame = self.ad_movetarget.height;
			t1 = QI(E(self->ad_movetarget)->height);
			Ent (self->ad_movetarget).set (&qfields::frame, QF(t1));
			// if (self.pos1_z == -1 && self.lip == -2) {
			t0 = self->pos1.z == -1.0f;
			if (QI(t0))
			{
				t1 = QI(self->lip == -2.0f);
			}
			if (t0 && QF(t1))
			{
				// if (random() < 0.5) self.ad_movetarget.lip = -1;
				t0 = qbi::random() < 0.5f;
				if (QI(t0))
				{
					Ent (self->ad_movetarget).set (&qfields::lip, -1.0f);
					// else self.ad_movetarget.lip = 1;
				}
				else
				{
					Ent (self->ad_movetarget).set (&qfields::lip, 1.0f);
					// else self.ad_movetarget.lip = self.lip;
				}
			}
			else
			{
				Ent (self->ad_movetarget).set (&qfields::lip, self->lip);
				// else {
				// if (self.pos1_z >= 0) self.ad_movetarget.frame = self.pos1_z;
			}
		}
		else if (self->pos1.z >= 0.0f)
		{
			Ent (self->ad_movetarget).set (&qfields::frame, self->pos1.z);
		}
		// if (self.pos2_x != self.pos2_y) {
		if (self->pos2.x != self->pos2.y)
		{
			// self.ad_movetarget.skin = self.pos2_x + (rint( random() * fabs(self.pos2_y - self.pos2_x) ) );
			t0 = self->ad_movetarget.bits ();
			t1 = QI(self->pos2.x);
			F(OFS_RETURN) = qbi::random();
			F(OFS_PARM0) = self->pos2.y - self->pos2.x;
			t2 = QI(F(OFS_RETURN));
			QCPP_BUILTIN(528053, 1, 37); // fabs
			t1 = QI(QF(t1) + qbi::rint(QF(t2) * F(OFS_RETURN)));
			Ent (QI(t0)).set (&qfields::skin, QF(t1));
			// else {
			// if (self.pos2_z > 0) self.ad_movetarget.skin = self.pos2_z;
		}
		else if (self->pos2.z > 0.0f)
		{
			Ent (self->ad_movetarget).set (&qfields::skin, self->pos2.z);
		}
		// self.dest2_x = random() * self.finalangle_x;
	}
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::dest2_x, 528070, F(OFS_RETURN) * self->finalangle.x);
	// self.dest2_y = random() * self.finalangle_y;
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::dest2_y, 528075, F(OFS_RETURN) * self->finalangle.y);
	// self.dest2_z = random() * self.finalangle_z;
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::dest2_z, 528080, F(OFS_RETURN) * self->finalangle.z);
	// self.ad_movetarget.avelocity = self.ad_pos3 + self.dest2;
	Ent (self->ad_movetarget).set (&qfields::avelocity, self->ad_pos3 + self->dest2);
	// self.ad_movetarget.angles = ad_vecrand(180, 180, ad_FALSE);
	t0 = self->ad_movetarget.bits ();
	QSETV(OFS_RETURN, qc::ad_vecrand(180.0f, 180.0f, G->cVR_OffHand));
	QSETV3(QI(t0), fld::angles, 528093, QV(OFS_RETURN));
	// setsize (self.ad_movetarget, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, self->ad_movetarget.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_movetarget.origin = self.origin + ad_vecrand(0, self.distance, ad_TRUE);
	t0 = self->ad_movetarget.bits ();
	v0 = self->origin;
	v0 = v0 + qc::ad_vecrand(0.0f, self->distance, G->TRUE_);
	Ent (QI(t0)).set (&qfields::origin, v0);
	// setorigin(self.ad_movetarget, self.ad_movetarget.origin);
	QBUILTIN(qb::setorigin, self->ad_movetarget.bits (), E(self->ad_movetarget)->origin);
	// self.ad_movetarget.velocity = ad_vecrand(0, self.distance, ad_TRUE);
	t0 = self->ad_movetarget.bits ();
	QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, self->distance, G->TRUE_));
	QSETV3(QI(t0), fld::velocity, 528117, QV(OFS_RETURN));
	// self.ad_movetarget.nextthink = time + 0.1;
	Ent (self->ad_movetarget).set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_movetarget.think = ad_misc_marshlight_move;
	Ent (self->ad_movetarget).set (&qfields::think, G->ad_misc_marshlight_move);
	// self.ad_bubble_count =  self.ad_bubble_count + 1;
	self.set (&qfields::ad_bubble_count, self->ad_bubble_count + 1.0f);
	// if (self.ad_bubble_count < self.count) {
	if (self->ad_bubble_count < self->count)
	{
		// self.think = ad_misc_marshlight_spawn;
		self.set (&qfields::think, G->ad_misc_marshlight_spawn);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_misc.qc:1603
void ad_misc_marshlight_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight_on, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.ad_bubble_count = 0;
	self.set (&qfields::ad_bubble_count, 0.0f);
	// self.nextthink = time + 0.5 + random();
	t0 = G->time + 0.5f;
	t0 = t0 + qbi::random();
	self.set (&qfields::nextthink, t0);
	// self.think = ad_misc_marshlight_spawn;
	self.set (&qfields::think, G->ad_misc_marshlight_spawn);
	// };
}

// ad/ad_misc.qc:1615
void ad_misc_marshlight_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight_off, 5);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.ad_bubble_count = 0;
	self.set (&qfields::ad_bubble_count, 0.0f);
	// };
}

// ad/ad_misc.qc:1622
void ad_misc_marshlight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight, 3);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.mdl == "" && self.ad_headmdl == "") self.lefty = ad_TRUE;
	t0 = QI(QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53425, "")));
	}
	if (QF(t0) && QF(t1))
	{
		game::self ().set (&qfields::lefty, G->TRUE_);
	}
	// if (self.mdl == "") self.mdl = ad_SMARSH_SMALL;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_SMARSH_SMALL));
	}
	// if (self.ad_headmdl == "") self.ad_headmdl = ad_SMARSH_MED;
	if (QCPP_SEQ(E(G->self)->ad_headmdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::ad_headmdl, game::Str (G->ad_SMARSH_MED));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// self.ad_classtype = ad_CT_MISCMARSH;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MISCMARSH);
	// self.ad_classgroup = ad_CG_MISCENT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_color_x = rint(self.ad_color_x);
	F(OFS_RETURN) = qbi::rint(E(G->self)->ad_color.x);
	QSETF(G->self, fld::ad_color_x, 528198, F(OFS_RETURN));
	// if (self.ad_color_x < 0 || self.ad_color_x > 6) self.ad_color_x = 0;
	t0 = QI(E(G->self)->ad_color.x < 0.0f);
	if (!t0)
	{
		t1 = QI(E(G->self)->ad_color.x > 6.0f);
	}
	if (QF(t0) || QF(t1))
	{
		QSETF(G->self, fld::ad_color_x, 528207, 0.0f);
	}
	// self.ad_bubble_count = 0;      // Active Marsh lights
	game::self ().set (&qfields::ad_bubble_count, 0.0f);
	// if (self.count <= 0) self.count = 5;   // Maximum Marsh lights
	if (E(G->self)->count <= 0.0f)
	{
		game::self ().set (&qfields::count, 5.0f);
	}
	// if (self.waitmin < 1) self.waitmin = 6;  // Reset timer
	if (E(G->self)->waitmin < 1.0f)
	{
		game::self ().set (&qfields::waitmin, 6.0f);
	}
	// if (self.ad_waitmin2 < 1) self.ad_waitmin2 = 4.5; // Velocity Movement
	if (E(G->self)->ad_waitmin2 < 1.0f)
	{
		game::self ().set (&qfields::ad_waitmin2, 4.5f);
	}
	// if (self.distance < 1) self.distance = 20; // Starting distance
	if (E(G->self)->distance < 1.0f)
	{
		game::self ().set (&qfields::distance, 20.0f);
	}
	// if (self.speed <= 0) self.speed = 0.1;  // Animation speed
	if (E(G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 0.100000001f);
	}
	// if (self.lip <= -2) self.lip = -2;   // Randomly pick
	if (E(G->self)->lip <= -2.0f)
	{
		game::self ().set (&qfields::lip, -2.0f);
		// else if (self.lip >= 0) self.lip = 1;  // Def = forward (1)
	}
	else if (E(G->self)->lip >= 0.0f)
	{
		game::self ().set (&qfields::lip, 1.0f);
	}
	// self.pos1 = ad_CheckRangeVector(self.pos1);
	QSETV(OFS_RETURN, qc::ad_CheckRangeVector(E(G->self)->pos1));
	QSETV3(G->self, fld::pos1, 528249, QV(OFS_RETURN));
	// self.pos2 = ad_CheckRangeVector(self.pos2);
	QSETV(OFS_RETURN, qc::ad_CheckRangeVector(E(G->self)->pos2));
	QSETV3(G->self, fld::pos2, 528253, QV(OFS_RETURN));
	// if (self.pos1_x != self.pos1_y) {
	if (E(G->self)->pos1.x != E(G->self)->pos1.y)
	{
		// if (self.pos1_x > self.pos1_y) {
		if (E(G->self)->pos1.x > E(G->self)->pos1.y)
		{
			// self.ad_frame_box = self.pos1_x;
			game::self ().set (&qfields::ad_frame_box, E(G->self)->pos1.x);
			// self.pos1_x = self.pos1_y;
			QSETF(G->self, fld::pos1, 528267, E(G->self)->pos1.y);
			// self.pos1_y = self.ad_frame_box;
			QSETF(G->self, fld::pos1_y, 528270, E(G->self)->ad_frame_box);
		}
		// if (self.pos1_z <= -1) self.pos1_z = -1;
		if (E(G->self)->pos1.z <= -1.0f)
		{
			QSETF(G->self, fld::pos1_z, 528275, -1.0f);
			// else self.pos1_z = 0;
		}
		else
		{
			QSETF(G->self, fld::pos1_z, 528278, 0.0f);
			// if (self.targetname != "") self.use = ad_entity_state_use;
		}
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_marshlight_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_marshlight_on);
	// self.ad_estate_off = ad_misc_marshlight_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_misc_marshlight_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_misc.qc:1684
void ad_light_marsh ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_marsh, 1);
	// void() ad_light_marsh = { ad_misc_marshlight(); };
	QCPP_CALL(528299, 0, qct::ad_misc_marshlight);
}

// ad/ad_misc.qc:1737
void ad_misc_deadbody_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_deadbody_on, 3);
	const Ent self = game::self ();
	// if (self.ad_gibbed == ad_TRUE) return;
	if (self->ad_gibbed == G->TRUE_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_ON;   // Show entity
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self,self.mdl);   // Show model
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.ad_bodyonflr = ad_MON_ONFLR;   // Let Shadow Axe interact
	self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	// };
}

// ad/ad_misc.qc:1750
void ad_misc_deadbody_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_deadbody_off, 3);
	const Ent self = game::self ();
	// if (self.ad_gibbed == ad_TRUE) return;
	if (self->ad_gibbed == G->TRUE_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_OFF;  // Hide entity
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self,"");    // Show model
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_bodyonflr = "";   // No Shadows Axe interaction
	self.set (&qfields::ad_bodyonflr, game::Str (QSTR(53425, "")));
	// };
}

// ad/ad_misc.qc:1763
void ad_misc_deadbody_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_deadbody_setup, 22);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_MISCMODEL;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MISCMODEL);
	// self.ad_classgroup = ad_CG_MISCENT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.oldorigin = self.origin;  // Store for later
	game::self ().set (&qfields::oldorigin, E(G->self)->origin);
	// self.takedamage = ad_DAMAGE_NO;  // No projectile interaction
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.deadflag = ad_DEAD_DEAD;   // Body is really dead!
	game::self ().set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.health = self.max_health = -1;
	game::self ().set (&qfields::max_health, -1.0f);
	game::self ().set (&qfields::health, -1.0f);
	// self.ad_blockudeath = ad_TRUE;   // Body is dead, no human death noise
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece!
	game::self ().set (&qfields::ad_gibbed, 0.0f);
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
		QSETF(G->self, fld::angles_y, 528370, F(OFS_RETURN));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_deadbody_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_deadbody_on);
	// self.ad_estate_off = ad_misc_deadbody_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_misc_deadbody_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
}

// ad/ad_misc.qc:1788
void ad_misc_player ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_player, 11);
	int t0;
	// self.mdl = "progs/player.mdl";    // Standard player model
	game::self ().set (&qfields::mdl, game::Str (QSTR(55482, "progs/player.mdl")));
	// self.ad_headmdl = "progs/h_soldier.mdl";  // Ugly monster mug
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(58023, "progs/h_soldier.mdl")));
	// self.ad_gib1mdl = "progs/gib_soldfoot1.mdl"; // Upright foot
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68443, "progs/gib_soldfoot1.mdl")));
	// self.ad_gib2mdl = "progs/gib_soldfoot2.mdl"; // Fallen down foot
	game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68444, "progs/gib_soldfoot2.mdl")));
	// if (self.fixangle) {
	if (E(G->self)->fixangle != 0.0f)
	{
		// self.mdl = "progs/misc_player.mdl";  // Custom model
		game::self ().set (&qfields::mdl, game::Str (QSTR(68445, "progs/misc_player.mdl")));
		// self.ad_gib3mdl = "progs/gib_5.mdl";  // Gib for precache
		game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(67322, "progs/gib_5.mdl")));
		// if (self.spawnflags & 2) self.frame = 1;
		if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 1.0f);
			// else if (self.spawnflags & 4) self.frame = 2;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 2.0f);
			// else if (self.spawnflags & 8) self.frame = 3;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 3.0f);
			// else if (self.spawnflags & 16) self.frame = 4;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 4.0f);
			// else if (self.spawnflags & 32) self.frame = 5;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)32.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 5.0f);
			// else self.frame = 0;
		}
		else
		{
			game::self ().set (&qfields::frame, 0.0f);
			// else {
			// self.mdl = "progs/player.mdl";   // Standard player model
		}
	}
	else
	{
		game::self ().set (&qfields::mdl, game::Str (QSTR(55482, "progs/player.mdl")));
		// self.ad_gib3mdl = "progs/w_soldiergun.mdl";// Unique weapon
		game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68446, "progs/w_soldiergun.mdl")));
		// self.ad_gib3sound = ad_GIB_IMPACT_WOOD;
		game::self ().set (&qfields::ad_gib3sound, G->VR_MELEE_JUMP_);
		// if (self.spawnflags & 1) self.frame = 49;
		if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 49.0f);
			// else if (self.spawnflags & 2) self.frame = 60;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 60.0f);
			// else if (self.spawnflags & 4) self.frame = 69;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 69.0f);
			// else if (self.spawnflags & 8) self.frame = 84;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 84.0f);
			// else if (self.spawnflags & 16) self.frame = 93;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 93.0f);
			// else if (self.spawnflags & 32) self.frame = 102;
		}
		else if ((float)((int)E(G->self)->spawnflags & (int)32.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 102.0f);
		}
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox();
	// if (self.ad_exactskin < 0) self.ad_exactskin = rint(0.5 + random()*7);
	if (E(G->self)->ad_exactskin < 0.0f)
	{
		t0 = QI(qbi::random() * 7.0f);
		F(OFS_RETURN) = qbi::rint(0.5f + QF(t0));
		game::self ().set (&qfields::ad_exactskin, F(OFS_RETURN));
	}
	// if (self.ad_exactskin > 7) self.ad_exactskin = 7;
	if (E(G->self)->ad_exactskin > 7.0f)
	{
		game::self ().set (&qfields::ad_exactskin, 7.0f);
	}
	// self.skin = self.ad_exactskin;
	game::self ().set (&qfields::skin, E(G->self)->ad_exactskin);
	// ad_misc_deadbody_setup();
	qc::ad_misc_deadbody_setup();
	// };
}

// ad/ad_misc.qc:1842
void ad_misc_demon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_demon, 16);
	int t0;
	// self.mdl = "progs/mon_demon.mdl";
	game::self ().set (&qfields::mdl, game::Str (QSTR(68447, "progs/mon_demon.mdl")));
	// self.ad_headmdl = "progs/h_demon.mdl";
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(53708, "progs/h_demon.mdl")));
	// self.ad_gib1mdl = "progs/gib_dmleg1.mdl";  // Left leg
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68448, "progs/gib_dmleg1.mdl")));
	// self.ad_gib2mdl = "progs/gib_dmleg2.mdl";  // Right leg
	game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68449, "progs/gib_dmleg2.mdl")));
	// self.ad_gib3mdl = "progs/gib_dmtail.mdl";  // Tail
	game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68450, "progs/gib_dmtail.mdl")));
	// self.ad_gib4mdl = "progs/gib_dmclaw1.mdl";  // Claw 1
	game::self ().set (&qfields::ad_gib4mdl, game::Str (QSTR(68451, "progs/gib_dmclaw1.mdl")));
	// self.ad_gib5mdl = "progs/gib_dmclaw2.mdl";  // Claw 2
	game::self ().set (&qfields::ad_gib5mdl, game::Str (QSTR(68452, "progs/gib_dmclaw2.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// precache_model (self.ad_gib4mdl);  // Always precache extra models
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib4mdl.bits ());
	// precache_model (self.ad_gib5mdl);  // regardless if picked or not
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib5mdl.bits ());
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		game::self ().set (&qfields::ad_gib1mdl, E(G->self)->ad_gib4mdl);
	}
	// if (random() < 0.5) self.ad_gib2mdl = self.ad_gib5mdl;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		game::self ().set (&qfields::ad_gib2mdl, E(G->self)->ad_gib5mdl);
	}
	// self.ad_gib4mdl = ""; self.ad_gib5mdl = "";
	game::self ().set (&qfields::ad_gib4mdl, game::Str (QSTR(53425, "")));
	game::self ().set (&qfields::ad_gib5mdl, game::Str (QSTR(53425, "")));
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox();
	// if (self.frame < 0) self.frame = 0;
	if (E(G->self)->frame < 0.0f)
	{
		game::self ().set (&qfields::frame, 0.0f);
	}
	// if (self.frame == 0) self.frame = 53;
	if (E(G->self)->frame == 0.0f)
	{
		game::self ().set (&qfields::frame, 53.0f);
	}
	// if (self.ad_exactskin < 0) {
	if (E(G->self)->ad_exactskin < 0.0f)
	{
		// if (random() < 0.5) self.ad_exactskin = 0;
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			game::self ().set (&qfields::ad_exactskin, 0.0f);
			// else self.ad_exactskin = 1;
		}
		else
		{
			game::self ().set (&qfields::ad_exactskin, 1.0f);
			// if (self.ad_exactskin > 1) self.ad_exactskin = 1;
		}
	}
	if (E(G->self)->ad_exactskin > 1.0f)
	{
		game::self ().set (&qfields::ad_exactskin, 1.0f);
	}
	// self.skin = self.ad_exactskin;
	game::self ().set (&qfields::skin, E(G->self)->ad_exactskin);
	// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = self.ad_exactskin;
	t0 = QI(E(G->self)->ad_exactskin);
	game::self ().set (&qfields::ad_gib3skin, QF(t0));
	game::self ().set (&qfields::ad_gib2skin, QF(t0));
	game::self ().set (&qfields::ad_gib1skin, QF(t0));
	// ad_misc_deadbody_setup();
	qc::ad_misc_deadbody_setup();
	// };
}

// ad/ad_misc.qc:1887
void ad_misc_dknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_dknight, 12);
	int t0;
	// self.mdl = "progs/mon_dknight.mdl";   // New Hell Knight
	game::self ().set (&qfields::mdl, game::Str (QSTR(68453, "progs/mon_dknight.mdl")));
	// self.ad_headmdl = "progs/h_dknight.mdl";
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(58022, "progs/h_dknight.mdl")));
	// self.ad_gib1mdl = "progs/w_dknightsword.mdl"; // Unique sword
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68454, "progs/w_dknightsword.mdl")));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68455, "progs/gib_knfoot_l.mdl")));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68456, "progs/gib_knfoot_r.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	game::self ().set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox();
	// if (self.frame < 0) self.frame = 0;
	if (E(G->self)->frame < 0.0f)
	{
		game::self ().set (&qfields::frame, 0.0f);
	}
	// if (self.frame == 0) self.frame = 243;
	if (E(G->self)->frame == 0.0f)
	{
		game::self ().set (&qfields::frame, 243.0f);
	}
	// if (self.ad_exactskin > 0) self.skin = self.ad_exactskin;
	if (E(G->self)->ad_exactskin > 0.0f)
	{
		game::self ().set (&qfields::skin, E(G->self)->ad_exactskin);
	}
	// ad_misc_deadbody_setup();
	qc::ad_misc_deadbody_setup();
	// };
}

// ad/ad_misc.qc:1938
void ad_misc_builtineffects_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects_fire, 4);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.state = ad_STATE_OFF;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.state == ad_STATE_OFF) return;
	if (self->state == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, self.count);
	qc::WriteByte(G->cVR_OffHand, self->count);
	// self.pos2 = self.origin;
	self.set (&qfields::pos2, self->origin);
	// if (self.count == ad_TE_LIGHTNING1 || self.count == ad_TE_LIGHTNING2 ||
	t0 = self->count == G->AID_LAVA_NAILS_;
	if (!QI(t0))
	{
		t1 = self->count == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// self.count == ad_TE_LIGHTNING3) {
		t1 = self->count == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// if (self.ad_movetarget.ad_bsporigin) self.pos1 = ad_bmodel_origin(self.ad_movetarget);
		if (E(self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(self->ad_movetarget.bits ())));
			self.set (&qfields::pos1, QV(OFS_RETURN));
			// else self.pos1 = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E(self->ad_movetarget)->origin;
			self.set (&qfields::pos1, v0);
			// self.pos2 = self.pos1 - self.origin;
		}
		self.set (&qfields::pos2, self->pos1 - self->origin);
		// self.t_width = vlen(self.pos2);
		F(OFS_RETURN) = qbi::vlen(self->pos2);
		self.set (&qfields::t_width, F(OFS_RETURN));
		// if (self.t_width > 30) self.t_length = floor(self.t_width / 30) * 30;
		if (self->t_width > 30.0f)
		{
			t0 = qbi::floor(self->t_width / 30.0f) * 30.0f;
			t1 = QF(QCPP_ADDRESS(G->self, fld::t_length, 528727));
			QCPP_STOREP(QI(t1), QI(t0));
			// else self.t_length = self.t_width;
		}
		else
		{
			t1 = QF(QCPP_ADDRESS(G->self, fld::t_length, 528731));
			QCPP_STOREP(QI(t1), QI(self->t_width));
			// self.pos2 = normalize(self.pos2);
		}
		QSETV(OFS_RETURN, qbi::normalize(self->pos2));
		self.set (&qfields::pos2, QV(OFS_RETURN));
		// self.pos2 = self.origin + (self.pos2 * self.t_length);
		v0 = self->origin + (self->pos2 * self->t_length);
		self.set (&qfields::pos2, v0);
		// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, self->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, self->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, self->origin.z);
	}
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_x);
	qc::WriteCoord(G->cVR_OffHand, self->pos2.x);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_y);
	qc::WriteCoord(G->cVR_OffHand, self->pos2.y);
	// WriteCoord (ad_MSG_BROADCAST, self.pos2_z);
	qc::WriteCoord(G->cVR_OffHand, self->pos2.z);
	// if (self.sounds != 4) {
	if (self->sounds != 4.0f)
	{
		// if (self.count == ad_TE_TELEPORT) {
		if (self->count == G->IID_WETSUIT_)
		{
			// self.lip = rint(random()*5);
			F(OFS_RETURN) = qbi::rint(qbi::random() * 5.0f);
			self.set (&qfields::lip, F(OFS_RETURN));
			// if (self.lip == 0) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele1.wav", 1, ad_ATTN_NORM);
			switch (qcpp_case(self->lip))
			{
			case 0:
				qc::sound(QI(self->ad_movetarget.bits ()), G->VR_ATT_DAGGER_, QSTR(56854, "misc/r_tele1.wav"), 1.0f, G->TRUE_);
				// else if (self.lip == 1) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele2.wav", 1, ad_ATTN_NORM);
				break;
			case 1:
				qc::sound(QI(self->ad_movetarget.bits ()), G->VR_ATT_DAGGER_, QSTR(56855, "misc/r_tele2.wav"), 1.0f, G->TRUE_);
				// else if (self.lip == 2) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele3.wav", 1, ad_ATTN_NORM);
				break;
			case 2:
				qc::sound(QI(self->ad_movetarget.bits ()), G->VR_ATT_DAGGER_, QSTR(56856, "misc/r_tele3.wav"), 1.0f, G->TRUE_);
				// else if (self.lip == 3) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele4.wav", 1, ad_ATTN_NORM);
				break;
			case 3:
				qc::sound(QI(self->ad_movetarget.bits ()), G->VR_ATT_DAGGER_, QSTR(53948, "misc/r_tele4.wav"), 1.0f, G->TRUE_);
				// else sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele5.wav", 1, ad_ATTN_NORM);
				break;
			default:
				qc::sound(QI(self->ad_movetarget.bits ()), G->VR_ATT_DAGGER_, QSTR(56857, "misc/r_tele5.wav"), 1.0f, G->TRUE_);
				// else if (self.count == ad_TE_LIGHTNING1 || self.count == ad_TE_LIGHTNING2 ||
				break;
			}
		}
		else
		{
			t0 = self->count == G->AID_LAVA_NAILS_;
			if (!QI(t0))
			{
				t1 = self->count == G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				// self.count == ad_TE_LIGHTNING3) {
				t1 = self->count == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
			}
			if (t0 || t1)
			{
				// if (self.waitmin < time) {
				if (self->waitmin < G->time)
				{
					// sound (self.ad_movetarget, ad_CHAN_WEAPON, "weapons/lhit.wav", 1, ad_ATTN_NORM);
					qc::sound(QI(self->ad_movetarget.bits ()), G->TRUE_, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
					// self.waitmin = time + 0.6;
					self.set (&qfields::waitmin, G->time + 0.600000024f);
				}
				// else if (self.count == ad_TE_LAVASPLASH)
			}
			else if (self->count == G->MOVETYPE_BOUNCE_)
			{
				// sound (self.ad_movetarget, ad_CHAN_BODY, "boss1/out1.wav", 1, ad_ATTN_NORM);
				qc::sound(QI(self->ad_movetarget.bits ()), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(61922, "boss1/out1.wav"), 1.0f, G->TRUE_);
				// else if (self.count == ad_TE_EXPLOSION || self.count == ad_TE_TAREXPLOSION)
			}
			else
			{
				t0 = self->count == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				if (!QI(t0))
				{
					t1 = self->count == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
				}
				if (t0 || t1)
				{
					// sound(self.ad_movetarget, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
					qc::sound(QI(self->ad_movetarget.bits ()), G->TRUE_, G->ad_SOUND_REXP3, 1.0f, G->TRUE_);
				}
				// if (self.wait > 0) {
			}
		}
	}
	if (self->wait > 0.0f)
	{
		// self.think = ad_misc_builtineffects_fire;
		self.set (&qfields::think, G->ad_misc_builtineffects_fire);
		// self.nextthink = time + self.wait + random()*self.delay;
		t0 = G->time + self->wait;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * self->delay);
		self.set (&qfields::nextthink, t0);
		// };
		return;
	}
	// else self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_misc.qc:2017
void ad_misc_builtineffects_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects_use, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) self.state = ad_STATE_ON;
	if (self->state == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::state, G->TRUE_);
		// else self.state = ad_STATE_OFF;
	}
	else
	{
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
		// ad_misc_builtineffects_fire();
	}
	qc::ad_misc_builtineffects_fire();
	// };
}

// ad/ad_misc.qc:2030
void ad_misc_builtineffects_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects_reset, 3);
	const Ent self = game::self ();
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_misc.qc:2036
void ad_misc_builtineffects_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects_setup, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.target != "") self.ad_movetarget = find(world, targetname, self.target);
	if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
	{
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::ad_movetarget, Ent (I(OFS_RETURN)));
		// else self.ad_movetarget = self;
	}
	else
	{
		self.set (&qfields::ad_movetarget, G->self);
		// if ((self.count == ad_TE_LIGHTNING1 || self.count == ad_TE_LIGHTNING2 ||
	}
	t0 = QI(self->count == G->AID_LAVA_NAILS_);
	if (!t0)
	{
		t1 = self->count == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// self.count == ad_TE_LIGHTNING3) && !self.ad_movetarget) {
		t1 = self->count == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	t0 = QI(QF(t0) || t1);
	if (t0)
	{
		t1 = QCPP_ENOT(self->ad_movetarget);
	}
	if (QF(t0) && t1)
	{
		// dprint("\b[MISC_EFFECTS]\b Missing target for lightning\n");
		QBUILTIN(qb::dprint, QSTR(68457, ".............. Missing target for lightning\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_misc_builtineffects_use;
	self.set (&qfields::ad_estate_use, G->ad_misc_builtineffects_use);
	// self.ad_estate_reset = ad_misc_builtineffects_reset;
	self.set (&qfields::ad_estate_reset, G->ad_misc_builtineffects_reset);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_misc.qc:2060
void ad_misc_builtineffects ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.count == ad_TE_LAVASPLASH) precache_sound ("boss1/out1.wav");
	if (self->count == G->MOVETYPE_BOUNCE_)
	{
		QBUILTIN(qb::precache_sound, QSTR(61922, "boss1/out1.wav"));
	}
	// self.ad_classtype = ad_CT_PARTICLEEMIT;
	self.set (&qfields::ad_classtype, G->ad_CT_PARTICLEEMIT);
	// if (self.wait < 0) self.wait = 0;
	if (self->wait < 0.0f)
	{
		self.set (&qfields::wait, 0.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	// if (!self.count) self.count = 0; // def=TE_SPIKE
	if (!QI(self->count))
	{
		self.set (&qfields::count, 0.0f);
	}
	// self.think = ad_misc_builtineffects_setup;
	self.set (&qfields::think, G->ad_misc_builtineffects_setup);
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	self.set (&qfields::nextthink, t0);
	// };
}

// ad/ad_misc.qc:2112
void ad_misc_corpse_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_corpse_die, 18);
	// self.use = ad_SUB_Null;    // No triggers
	game::self ().set (&qfields::use, G->ad_SUB_Null);
	// self.ad_gibhealth = -1; self.health = -1; // Low damage velocity
	game::self ().set (&qfields::ad_gibhealth, -1.0f);
	game::self ().set (&qfields::health, -1.0f);
	// self.max_health = ad_MON_NOGIBVELOCITY; // low Z velocity
	game::self ().set (&qfields::max_health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.enemy = self.ad_activate;   // Attacker direction
	game::self ().set (&qfields::enemy, E(G->self)->ad_activate);
	// self.deadflag = ad_DEAD_DEAD;   // Its dead jim!
	game::self ().set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;     // Remove effects on death
	game::self ().set (&qfields::effects, 0.0f);
	// if (self.target != "") ad_trigger_strs(self.target, self.ad_activate);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(E(G->self)->target.bits ()), QI(E(G->self)->ad_activate.bits ()));
	}
	// ad_monster_ThrowGib();     // Throw gibs
	qc::ad_monster_ThrowGib();
	// };
}

// ad/ad_misc.qc:2126
void ad_misc_corpse_pain (int, int, float)
{
	const FnFrame frame (fnum::ad_misc_corpse_pain, 3);
	const Ent self = game::self ();
	// self.ad_pain_finished = -1;   // Quickly reset
	self.set (&qfields::ad_pain_finished, -1.0f);
	// };
}

// ad/ad_misc.qc:2132
void ad_misc_corpse_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_corpse_on, 3);
	const Ent self = game::self ();
	// if (self.ad_gibbed == ad_TRUE) return;
	if (self->ad_gibbed == G->TRUE_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_ON;   // Show entity
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.use = ad_SUB_Null;    // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.solid = ad_SOLID_BBOX;   // Interact with objects
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;  // Pretend to be a func mover
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self, self.mdl);   // Defined by corpse entity
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_bodyonflr = ad_MON_ONFLR;   // Let Shadow Axe interact
	self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	// self.velocity = '0 0 0';   // Make sure stationary
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;   // used to stop death re-triggering
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_th_pain = ad_misc_corpse_pain; // Reset pain timer
	self.set (&qfields::ad_th_pain, G->ad_misc_corpse_pain);
	// self.ad_th_die = ad_misc_corpse_die;  // Custom death
	self.set (&qfields::ad_th_die, G->ad_misc_corpse_die);
	// self.use = ad_misc_corpse_die;   // Trigger death
	self.set (&qfields::use, G->ad_misc_corpse_die);
	// };
}

// ad/ad_misc.qc:2157
void ad_misc_corpse_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_corpse_off, 3);
	const Ent self = game::self ();
	// if (self.ad_gibbed == ad_TRUE) return;
	if (self->ad_gibbed == G->TRUE_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_OFF;  // Hide entity
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// setmodel(self,"");    // Hide model
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_bodyonflr = "";   // No Shadows Axe interaction
	self.set (&qfields::ad_bodyonflr, game::Str (QSTR(53425, "")));
	// self.ad_th_die = ad_SUB_Null;   // No death
	self.set (&qfields::ad_th_die, G->ad_SUB_Null);
	// self.use = ad_SUB_Null;   // No triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// };
}

// ad/ad_misc.qc:2173
void ad_misc_corpse_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_corpse_setup, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.ad_gib1mdl == "") self.ad_gib1mdl = "progs/gib_5.mdl";
	if (QCPP_SEQ(E(G->self)->ad_gib1mdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(67322, "progs/gib_5.mdl")));
	}
	// self.ad_gib2mdl = "progs/gib_2.mdl"; // Torso
	game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(67574, "progs/gib_2.mdl")));
	// self.ad_gib3mdl = "progs/gib_3.mdl"; // Large Slice
	game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(67323, "progs/gib_3.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// self.ad_classtype = ad_CT_MISCMODEL;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MISCMODEL);
	// self.ad_classgroup = ad_CG_MISCENT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece!
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_gibhealth = -1;    // Very easy gib number
	game::self ().set (&qfields::ad_gibhealth, -1.0f);
	// self.view_ofs = '0 0 -24';   // Standard setup
	game::self ().set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, -24.0f));
	// self.ad_pain_flinch = 10;    // Always in pain
	game::self ().set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_nomonstercount = ad_TRUE;   // Don't include in initial total
	game::self ().set (&qfields::ad_nomonstercount, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // Body is dead, no human death noise
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// if (self.health == 0) self.health = self.max_health = 60;
	if (E(G->self)->health == 0.0f)
	{
		game::self ().set (&qfields::max_health, 60.0f);
		game::self ().set (&qfields::health, 60.0f);
	}
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(53425, "")));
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
		QSETF(G->self, fld::angles_y, 529128, F(OFS_RETURN));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_corpse_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_corpse_on);
	// self.ad_estate_off = ad_misc_corpse_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_misc_corpse_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
}

// ad/ad_misc.qc:2211
void ad_corpse_crucified1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_crucified1, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // crucified
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 9; self.skin = 7;
	game::self ().set (&qfields::frame, 9.0f);
	game::self ().set (&qfields::skin, 7.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 0';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2222
void ad_corpse_crucified2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_crucified2, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // crucified + headless
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 10; self.skin = 8;
	game::self ().set (&qfields::frame, 10.0f);
	game::self ().set (&qfields::skin, 8.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 0';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2233
void ad_corpse_impaled_back1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_back1, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in back + clothed
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 0; self.skin = 0;
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -32'; self.ad_bbmaxs = '12 12 0';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-12.0f, -12.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(12.0f, 12.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2244
void ad_corpse_impaled_back2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_back2, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in back
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 0; self.skin = 1;
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -32'; self.ad_bbmaxs = '12 12 0';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-12.0f, -12.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(12.0f, 12.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2255
void ad_corpse_impaled_back3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_back3, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in back + eaten
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 1; self.skin = 2;
	game::self ().set (&qfields::frame, 1.0f);
	game::self ().set (&qfields::skin, 2.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -24'; self.ad_bbmaxs = '12 12 0';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-12.0f, -12.0f, -24.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(12.0f, 12.0f, 0.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2267
void ad_corpse_impaled_front1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_front1, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in front + clothed
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 2; self.skin = 0;
	game::self ().set (&qfields::frame, 2.0f);
	game::self ().set (&qfields::skin, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -16'; self.ad_bbmaxs = '12 12 16';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-12.0f, -12.0f, -16.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(12.0f, 12.0f, 16.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2278
void ad_corpse_impaled_front2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_front2, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in front
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 2; self.skin = 1;
	game::self ().set (&qfields::frame, 2.0f);
	game::self ().set (&qfields::skin, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -16'; self.ad_bbmaxs = '12 12 16';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-12.0f, -12.0f, -16.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(12.0f, 12.0f, 16.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2289
void ad_corpse_impaled_front3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_front3, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled in front + eaten
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 3; self.skin = 3;
	game::self ().set (&qfields::frame, 3.0f);
	game::self ().set (&qfields::skin, 3.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-12 -12 -8'; self.ad_bbmaxs = '12 12 16';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-12.0f, -12.0f, -8.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(12.0f, 12.0f, 16.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2300
void ad_corpse_impaled_horizontal1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_horizontal1, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled horizontal + clothed
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 4; self.skin = 0;
	game::self ().set (&qfields::frame, 4.0f);
	game::self ().set (&qfields::skin, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 24';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2311
void ad_corpse_impaled_horizontal2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_horizontal2, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled horizontal
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 4; self.skin = 1;
	game::self ().set (&qfields::frame, 4.0f);
	game::self ().set (&qfields::skin, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 24';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2322
void ad_corpse_impaled_horizontal3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_horizontal3, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled horizontal + nibbled
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 5; self.skin = 4;
	game::self ().set (&qfields::frame, 5.0f);
	game::self ().set (&qfields::skin, 4.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -40'; self.ad_bbmaxs = '8 8 24';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2332
void ad_corpse_impaled_horizontal4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_horizontal4, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled horizontal + eaten
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 6; self.skin = 5;
	game::self ().set (&qfields::frame, 6.0f);
	game::self ().set (&qfields::skin, 5.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -32'; self.ad_bbmaxs = '8 8 16';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 16.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2343
void ad_corpse_impaled_vertical1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_vertical1, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled vertical + clothed
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 7; self.skin = 0;
	game::self ().set (&qfields::frame, 7.0f);
	game::self ().set (&qfields::skin, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -32'; self.ad_bbmaxs = '8 8 24';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2354
void ad_corpse_impaled_vertical2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_vertical2, 10);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled vertical
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 7; self.skin = 1;
	game::self ().set (&qfields::frame, 7.0f);
	game::self ().set (&qfields::skin, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -32'; self.ad_bbmaxs = '8 8 24';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2365
void ad_corpse_impaled_vertical3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_vertical3, 8);
	int t0;
	// self.mdl = "progs/corpse_imp.mdl"; // impaled vertical + eaten
	game::self ().set (&qfields::mdl, game::Str (QSTR(68458, "progs/corpse_imp.mdl")));
	// self.frame = 8; self.skin = 6;
	game::self ().set (&qfields::frame, 8.0f);
	game::self ().set (&qfields::skin, 6.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -32'; self.ad_bbmaxs = '8 8 24';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, 24.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2380
void ad_corpse_lynched1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_lynched1, 10);
	int t0;
	// self.mdl = "progs/corpse_lynch.mdl"; // lynched + clothed
	game::self ().set (&qfields::mdl, game::Str (QSTR(68471, "progs/corpse_lynch.mdl")));
	// self.frame = 0; self.skin = 0;
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -96'; self.ad_bbmaxs = '8 8 -40';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -96.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, -40.0f));
		// self.ad_gib_ofs = '0 0 -48';
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3(0.0f, 0.0f, -48.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2392
void ad_corpse_lynched2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_lynched2, 10);
	int t0;
	// self.mdl = "progs/corpse_lynch.mdl"; // lynched
	game::self ().set (&qfields::mdl, game::Str (QSTR(68471, "progs/corpse_lynch.mdl")));
	// self.frame = 0; self.skin = 1;
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -96'; self.ad_bbmaxs = '8 8 -40';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -96.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, -40.0f));
		// self.ad_gib_ofs = '0 0 -48';
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3(0.0f, 0.0f, -48.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2404
void ad_corpse_lynched3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_lynched3, 10);
	int t0;
	// self.mdl = "progs/corpse_lynch.mdl"; // lynched + eaten
	game::self ().set (&qfields::mdl, game::Str (QSTR(68471, "progs/corpse_lynch.mdl")));
	// self.frame = 1; self.skin = 2;
	game::self ().set (&qfields::frame, 1.0f);
	game::self ().set (&qfields::skin, 2.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -80'; self.ad_bbmaxs = '8 8 -40';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -80.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, -40.0f));
		// self.ad_gib_ofs = '0 0 -48';
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3(0.0f, 0.0f, -48.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2421
void ad_corpse_flayed1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_flayed1, 10);
	int t0;
	// self.mdl = "progs/corpse_flay.mdl"; // flayed + clothed
	game::self ().set (&qfields::mdl, game::Str (QSTR(68484, "progs/corpse_flay.mdl")));
	// self.frame = 0; self.skin = 0;
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 0.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -80'; self.ad_bbmaxs = '8 8 -16';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -80.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, -16.0f));
		// self.ad_gib_ofs = '0 0 -32';
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3(0.0f, 0.0f, -32.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2433
void ad_corpse_flayed2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_flayed2, 10);
	int t0;
	// self.mdl = "progs/corpse_flay.mdl"; // flayed
	game::self ().set (&qfields::mdl, game::Str (QSTR(68484, "progs/corpse_flay.mdl")));
	// self.frame = 0; self.skin = 1;
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -80'; self.ad_bbmaxs = '8 8 -16';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -80.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, -16.0f));
		// self.ad_gib_ofs = '0 0 -32';
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3(0.0f, 0.0f, -32.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2445
void ad_corpse_flayed3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_flayed3, 8);
	int t0;
	// self.mdl = "progs/corpse_flay.mdl"; // flayed + eaten
	game::self ().set (&qfields::mdl, game::Str (QSTR(68484, "progs/corpse_flay.mdl")));
	// self.frame = 2; self.skin = 2;
	game::self ().set (&qfields::frame, 2.0f);
	game::self ().set (&qfields::skin, 2.0f);
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -64'; self.ad_bbmaxs = '8 8 -16';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -64.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, -16.0f));
		// self.ad_gib_ofs = '0 0 -32';
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3(0.0f, 0.0f, -32.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
}

// ad/ad_misc.qc:2456
void ad_corpse_flayed4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_flayed4, 10);
	int t0;
	// self.mdl = "progs/corpse_flay.mdl"; // flayed + broken leg
	game::self ().set (&qfields::mdl, game::Str (QSTR(68484, "progs/corpse_flay.mdl")));
	// self.frame = 1; self.skin = 1;
	game::self ().set (&qfields::frame, 1.0f);
	game::self ().set (&qfields::skin, 1.0f);
	// self.ad_gib1mdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(53720, "progs/h_zombie.mdl")));
	// if (ad_CheckZeroVector(self.ad_bbmins)) {
	t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f);
	if (t0)
	{
		// self.ad_bbmins = '-8 -8 -80'; self.ad_bbmaxs = '8 8 -16';
		game::self ().set (&qfields::ad_bbmins, glm::vec3(-8.0f, -8.0f, -80.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3(8.0f, 8.0f, -16.0f));
		// self.ad_gib_ofs = '0 0 -32';
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3(0.0f, 0.0f, -32.0f));
	}
	// ad_misc_corpse_setup();
	qc::ad_misc_corpse_setup();
	// };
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
