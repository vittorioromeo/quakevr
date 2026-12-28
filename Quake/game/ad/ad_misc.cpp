// ad_misc.cpp -- the game code of QuakeC's ad/ad_misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/base.h"
#include "decls/vr_carry.h"
#include "gview/ad/ad_misc.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "../vr_radiuslist.h"

namespace
{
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
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss1_out1_wav {61922}; // "boss1/out1.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm misc_drip1_wav {68434}; // "misc/drip1.wav"
constexpr game::StrImm misc_drip2_wav {68435}; // "misc/drip2.wav"
constexpr game::StrImm misc_drip3_wav {68436}; // "misc/drip3.wav"
constexpr game::StrImm misc_gibf_fire1_wav {68432}; // "misc/gibf_fire1.wav"
constexpr game::StrImm misc_gibf_fire2_wav {68433}; // "misc/gibf_fire2.wav"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_r_tele2_wav {56855}; // "misc/r_tele2.wav"
constexpr game::StrImm misc_r_tele3_wav {56856}; // "misc/r_tele3.wav"
constexpr game::StrImm misc_r_tele4_wav {53948}; // "misc/r_tele4.wav"
constexpr game::StrImm misc_r_tele5_wav {56857}; // "misc/r_tele5.wav"
constexpr game::StrImm misc_rumbleloop_wav {68441}; // "misc/rumbleloop.wav"
constexpr game::StrImm misc_rumbleoff_wav {68442}; // "misc/rumbleoff.wav"
constexpr game::StrImm misc_spark_wav {68440}; // "misc/spark.wav"
constexpr game::StrImm missing_target_for_lightning_nl {68457}; // ".............. Missing target for lightning\n"
constexpr game::StrImm nl {68429}; // "\n......... "
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_corpse_flay_mdl {68484}; // "progs/corpse_flay.mdl"
constexpr game::StrImm progs_corpse_imp_mdl {68458}; // "progs/corpse_imp.mdl"
constexpr game::StrImm progs_corpse_lynch_mdl {68471}; // "progs/corpse_lynch.mdl"
constexpr game::StrImm progs_explode_box1_mdl {68430}; // "progs/explode_box1.mdl"
constexpr game::StrImm progs_explode_box2_mdl {68431}; // "progs/explode_box2.mdl"
constexpr game::StrImm progs_gib_2_mdl {67574}; // "progs/gib_2.mdl"
constexpr game::StrImm progs_gib_3_mdl {67323}; // "progs/gib_3.mdl"
constexpr game::StrImm progs_gib_5_mdl {67322}; // "progs/gib_5.mdl"
constexpr game::StrImm progs_gib_dmclaw1_mdl {68451}; // "progs/gib_dmclaw1.mdl"
constexpr game::StrImm progs_gib_dmclaw2_mdl {68452}; // "progs/gib_dmclaw2.mdl"
constexpr game::StrImm progs_gib_dmleg1_mdl {68448}; // "progs/gib_dmleg1.mdl"
constexpr game::StrImm progs_gib_dmleg2_mdl {68449}; // "progs/gib_dmleg2.mdl"
constexpr game::StrImm progs_gib_dmtail_mdl {68450}; // "progs/gib_dmtail.mdl"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_gib_soldfoot1_mdl {68443}; // "progs/gib_soldfoot1.mdl"
constexpr game::StrImm progs_gib_soldfoot2_mdl {68444}; // "progs/gib_soldfoot2.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm progs_h_dknight_mdl {58022}; // "progs/h_dknight.mdl"
constexpr game::StrImm progs_h_soldier_mdl {58023}; // "progs/h_soldier.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_misc_player_mdl {68445}; // "progs/misc_player.mdl"
constexpr game::StrImm progs_misc_smoke_mdl {68438}; // "progs/misc_smoke.mdl"
constexpr game::StrImm progs_misc_spark_mdl {68439}; // "progs/misc_spark.mdl"
constexpr game::StrImm progs_mon_demon_mdl {68447}; // "progs/mon_demon.mdl"
constexpr game::StrImm progs_mon_dknight_mdl {68453}; // "progs/mon_dknight.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_w_dknightsword_mdl {68454}; // "progs/w_dknightsword.mdl"
constexpr game::StrImm progs_w_soldiergun_mdl {68446}; // "progs/w_soldiergun.mdl"
constexpr game::StrImm spawned_inside_liquid_nl {68437}; // ".......... Spawned inside liquid!\n"
constexpr game::StrImm stuck_at {68097}; // " stuck at ("
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_misc.qc:75
static void ad_misc_ebox_0_act (Ent self)
{
	QCPP_VM ();
	if (self->ad_attack_finished < G->time)
	{
		self.set (&qfields::lefty, 1.0f - self->lefty);
		self.set (&qfields::skin, self->lefty + (self->ad_skin_override * 2.0f));
		self.set (&qfields::nextthink, G->time + qk::ad_MODEL_ANIM_SPEED);
	}
}

// ad/ad_misc.qc:85
void ad_misc_explod_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explod_delay);
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->dmg, G->world, qk::ad_DAMAGEALL);
	qc::ad_particle_explode (game::self (),
	                         E (G->self)->origin,
	                         50.0f + (qbi::random () * 50.0f),
	                         1.0f,
	                         E (G->self)->ad_part_style,
	                         qk::ad_PARTICLE_BURST_UPWARD);
	qc::sound (G->self, qk::CHAN_WEAPON, game::Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	bi::particle (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 255.0f);
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		qc::ad_trigger_strs (game::Str (QI (E (G->self)->target.bits ())), G->other);
	}
	game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_SMALL, E (G->self)->origin, game::Str (G->ad_SOUND_REXP3));
	qc::ad_entity_hide (G->self);
}

// ad/ad_misc.qc:109
void ad_misc_explod_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explod_fire);
	const Ent self = game::self ();
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + qk::ad_LARGE_TIMER);
	if (self->ad_bsporigin != 0.0f)
	{
		self.set (&qfields::oldorigin, qc::ad_bmodel_origin (G->self));
	}
	else
	{
		self.set (&qfields::oldorigin, self->origin);
	}
	QCALLD (self->ad_estate_off);
	int ad_ent_explode = bi::spawn ().ofs ();
	bi::setorigin (Ent (ad_ent_explode), self->oldorigin);
	Ent (ad_ent_explode).set (&qfields::noise, self->noise);
	Ent (ad_ent_explode).set (&qfields::dmg, self->dmg);
	Ent (ad_ent_explode).set (&qfields::think, game::Fn (fnum::ad_misc_explod_delay));
	Ent (ad_ent_explode).set (&qfields::nextthink, 0.00999999978f + (qbi::random () * 0.100000001f));
}

// ad/ad_misc.qc:136
void ad_misc_explobox_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - qk::ad_ENT_STARTOFF);
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	qc::ad_misc_explod_fire ();
}

// ad/ad_misc.qc:148
void ad_misc_explobox_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox_on);
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->ad_bsporigin != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_BSP);
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_BBOX);
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	}
	bi::setmodel (self, self->mdl);
	self.set (&qfields::skin, self->ad_skin_override * 2.0f);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_misc_explod_fire));
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_ebox_0));
	// VR: a model box (not a floating one) is a loose prop as id1's (misc.cpp VR_Explobox_Setup: pushed, carried, thrown,
	// blown up by a hard hit; vr_explobox_physics). A brush box (ad_func_explobox) stays: its estate toggles swap its model.
	if (self->ad_bsporigin == 0.0f && !((int)self->spawnflags & 32)) // (ad_ITEM_FLOATING)
	{
		// as heavy as id1's box per its volume (id1's maps/b_explob.bsp, 32 x 32 x 64: quakevr/data/props.txt's 80.5 kg)
		const glm::vec3 size = self->ad_bbmaxs - self->ad_bbmins;
		self.set (&qfields::vr_prop_mass, 80.5f * (size.x * size.y * size.z) / (32.0f * 32.0f * 64.0f));
		qc::VR_Explobox_Setup (self);
	}
}

// ad/ad_misc.qc:176
void ad_misc_explobox_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// VR: a loose prop (ad_misc_explobox_on) hidden or blown up: out of the hands, still (as id1's barrel_explode)
	if (self->vr_rigid != 0.0f)
	{
		qc::VR_Carry_Forget (self);
		self.set (&qfields::movetype, 0.0f); // MOVETYPE_NONE
		self.set (&qfields::velocity, glm::vec3 (0.0f));
		self.set (&qfields::vr_rigid, 0.0f); // (no body: VR_Explobox_Setup makes it again when it comes back on)
	}
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// hide model
	self.set (&qfields::model, qstr::empty);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_misc.qc:188
void ad_misc_explobox_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox_setup);
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
	}
	bi::precache_sound (E (G->self)->noise);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_EXPLO_BOX);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	// ID def = 20
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 15.0f);
	}
	if (!QI (E (G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, 160.0f);
	}
	if ((E (G->self)->ad_skin_override < 1.0f) || (E (G->self)->ad_skin_override > qk::ad_MISC_EXPLBOX_MAX))
	{
		game::self ().set (&qfields::ad_skin_override, 0.0f);
	}
	if (E (G->self)->ad_skin_override == 2.0f)
	{
		game::self ().set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_BLUE);
	}
	else if (E (G->self)->ad_skin_override == 3.0f)
	{
		game::self ().set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_GREEN);
	}
	else
	{
		game::self ().set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_WHITE);
	}
	if (E (G->self)->ad_bsporigin != 0.0f)
	{
		// Save model for later
		game::self ().set (&qfields::mdl, E (G->self)->model);
		// set size and link into world
		bi::setmodel (G->self, E (G->self)->mdl);
		// Save bmodel bounds for later
		game::self ().set (&qfields::ad_bbmins, E (G->self)->mins);
		game::self ().set (&qfields::ad_bbmaxs, E (G->self)->maxs);
	}
	else
	{
		if (!QI (qc::ad_query_configflag (qk::ad_SVR_ITEMOFFSET)))
		{
			game::self ().set (&qfields::oldorigin, E (G->self)->origin + glm::vec3 (16.0f, 16.0f, 0.0f));
			bi::setorigin (G->self, E (G->self)->oldorigin);
		}
		if (E (G->self)->angles.y <= 0.0f)
		{
			QSETF (G->self, fld::angles_y, 525763, qbi::rint (qbi::random () * 359.0f));
		}
		if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_FLOATING)))
		{
			bi::setmodel (G->self, E (G->self)->mdl);
			bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
			game::self ().set (&qfields::solid, qk::SOLID_BBOX);
			game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
			QSETF (G->self, fld::origin_z, 525781, E (G->self)->origin.z + 6.0f);
			bi::droptofloor ();
			if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SOLID)
			{
				bi::dprint (qstr::nl);
				bi::dprint (E (G->self)->classname);
				bi::dprint (qstr::stuck_at);
				bi::dprint (bi::vtos (E (G->self)->origin));
				bi::dprint (qstr::nl_2);
				qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
				bi::remove (G->self);
				return;
			}
		}
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_explobox_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_misc_explobox_off));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_misc_explobox_use));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_misc.qc:256
void ad_misc_explobox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox);
	// maps/b_explob.bsp
	game::self ().set (&qfields::mdl, qstr::progs_explode_box1_mdl);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, 0.0f));
	game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 64.0f));
	qc::ad_misc_explobox_setup ();
}

// ad/ad_misc.qc:265
void ad_misc_explobox2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_explobox2);
	// maps/b_explob2.bsp
	game::self ().set (&qfields::mdl, qstr::progs_explode_box2_mdl);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, 0.0f));
	game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::ad_misc_explobox_setup ();
}

// ad/ad_misc.qc:275
void ad_func_explobox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_explobox);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// Brushwork version
	game::self ().set (&qfields::mdl, E (G->self)->model);
	// bmodel object
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	// Make sure no angle twist
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Only bsp skins
	game::self ().set (&qfields::ad_skin_override, 0.0f);
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_FLOATING));
	qc::ad_misc_explobox_setup ();
}

// ad/ad_misc.qc:291
void ad_barrel_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_barrel_explode);
	self.set (&qfields::enemy, bi::spawn ());
	bi::setorigin (self->enemy, self->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
	self->enemy.set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
	self->enemy.set (&qfields::dmg, 160.0f);
	self->enemy.set (&qfields::think, game::Fn (fnum::ad_misc_explod_delay));
	int t0 = self->enemy.ofs ();
	Ent (t0).set (&qfields::nextthink, 0.00999999978f + (qbi::random () * 0.100000001f));
}

// ad/ad_misc.qc:319
void ad_misc_lavaball_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_lavaball_reset);
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::flags, 0.0f);
	// Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// Hide model
	self.set (&qfields::model, qstr::empty);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::nextthink, (G->time + self->delay) + (qbi::random () * self->wait));
	self.set (&qfields::think, game::Fn (fnum::ad_misc_lavaball_fly));
}

// ad/ad_misc.qc:334
void ad_misc_lavaball_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_lavaball_touch);
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	if (E (G->other)->takedamage != 0.0f)
	{
		int t0 = QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT));
		float t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD);
		}
		if (QF (t0) && t1)
		{
			qc::sound (G->other, qk::CHAN_ITEM, game::Str (G->ad_SOUND_ARTLSHIELD3), 0.5f, qk::ATTN_NORM);
		}
		else
		{
			qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
		}
	}
	qc::ad_misc_lavaball_reset (game::self ());
}

// ad/ad_misc.qc:349
void ad_misc_lavaball_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_lavaball_fly);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	bi::setmodel (self, self->mdl);
	bi::setorigin (self, self->oldorigin);
	self.set (&qfields::flags, 0.0f);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		QSETF (self, fld::velocity, 525978, (qbi::random () * 100.0f) - 50.0f);
		QSETF (self, fld::velocity_y, 525983, (qbi::random () * 100.0f) - 50.0f);
		QSETF (self, fld::velocity_z, 525989, self->speed + (qbi::random () * 200.0f));
	}
	else
	{
		qc::ad_TargetMovedir (self, self, 0.0f);
		self.set (&qfields::velocity, self->movedir * (self->speed + (qbi::random () * 200.0f)));
		self.set (&qfields::velocity, self->velocity + (G->v_right * ((qbi::random () * 100.0f) - 50.0f)));
		// Random time start
	}
	self.set (&qfields::nextthink, G->time + self->wait);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_lavaball_reset));
	self.set (&qfields::touch, game::Fn (fnum::ad_misc_lavaball_touch));
}

// ad/ad_misc.qc:383
void ad_misc_lavaball_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_lavaball_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::nextthink, (G->time + self->delay) + (qbi::random () * self->wait));
	self.set (&qfields::think, game::Fn (fnum::ad_misc_lavaball_fly));
}

// ad/ad_misc.qc:391
void ad_misc_fireball ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_fireball);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_FBALLSLIME) != 0.0f)
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_SLIME));
	}
	else
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_LAVA));
	}
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FIREBALL);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	if (E (G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 1000.0f);
	}
	if (E (G->self)->dmg <= 0.0f)
	{
		game::self ().set (&qfields::dmg, 20.0f);
	}
	if (E (G->self)->wait <= 0.0f)
	{
		game::self ().set (&qfields::wait, 5.0f);
	}
	if (E (G->self)->delay <= 0.0f)
	{
		game::self ().set (&qfields::delay, 3.0f);
	}
	if (QCPP_SEQ (E (G->self)->target, qstr::empty))
	{
		if (E (G->self)->angles.y == 0.0f)
		{
			game::self ().set (&qfields::angles, glm::vec3 (0.0f, -1.0f, 0.0f));
		}
		qc::ad_SetMovedir (game::self ());
	}
	else
	{
		game::self ().set (&qfields::ad_angletarget, E (G->self)->target);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_lavaball_on));
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_misc.qc:471
void ad_misc_gibfountain_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_gibfountain_fly);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::lefty, qbi::rint (self->count + (qbi::random () * self->cnt)));
	while (frame.turn () && (self->lefty > 0.0f))
	{
		if (self->pos1.z != 0.0f)
		{
			self.set (&qfields::lip, qbi::random ());
			if (self->lip < 0.300000012f)
			{
				self.set (&qfields::aflag, 13.0f);
			}
			else if (self->lip < 0.600000024f)
			{
				self.set (&qfields::aflag, 12.0f);
			}
			else
			{
				self.set (&qfields::aflag, 11.0f);
			}
		}
		else if (self->pos1.y != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				self.set (&qfields::aflag, 12.0f);
			}
			else
			{
				self.set (&qfields::aflag, 11.0f);
			}
		}
		else if (self->pos1.x != 0.0f)
		{
			self.set (&qfields::aflag, 11.0f);
		}
		else if (self->style == 0.0f)
		{
			self.set (&qfields::aflag, qbi::rint (1.0f + (qbi::random () * 4.0f)));
		}
		else
		{
			self.set (&qfields::aflag, self->style);
		}
		qc::ad_ThrowGib (self, self->aflag, 1.0f);
		QSETF (self, fld::lefty, 526172, self->lefty + -1.0f);
	}
	if (QCPP_SNE (self->noise1, qstr::empty) && (qbi::random () < 0.5f))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::nextthink, (G->time + self->delay) + (qbi::random () * self->wait));
	self.set (&qfields::think, game::Fn (fnum::ad_misc_gibfountain_fly));
}

// ad/ad_misc.qc:509
void ad_misc_gibfountain_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_gibfountain_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	if (self->lip != 0.0f)
	{
		// Once only
		self.set (&qfields::lip, 0.0f);
		if (QI (QCPP_SNE (self->target, qstr::empty)))
		{
			qc::ad_TargetMovedir (self, self, 0.0f);
		}
		qc::ad_spawn_arrow (self->origin, bi::vectoangles (self->movedir), 0.0f);
	}
	qc::ad_misc_gibfountain_fly (self);
}

// ad/ad_misc.qc:526
void ad_misc_gibfountain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_gibfountain);
	const Ent self = game::self ();
	if (self->ad_gibtype == qk::ad_GIBTYPE_STONE)
	{
		if (!QI (G->ad_gibstone))
		{
			qc::ad_precache_stonegibs ();
		}
	}
	else if (self->ad_gibtype == qk::ad_GIBTYPE_POISON)
	{
		if (!QI (G->ad_gibpoison))
		{
			qc::ad_precache_poisongibs ();
		}
		// Default=Blood
	}
	else
	{
		self.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_BLOOD);
		// Reset
	}
	self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (QI (QCPP_SNE (self->ad_gib1mdl, qstr::empty)))
	{
		bi::precache_model (self->ad_gib1mdl);
		if (self->ad_gib1skin < 1.0f)
		{
			self.set (&qfields::ad_gib1skin, 0.0f);
		}
		if (self->ad_gib1frame < 1.0f)
		{
			self.set (&qfields::ad_gib1frame, 0.0f);
		}
		if (!QI (qc::ad_check_gibsound (self->ad_gib1sound)))
		{
			self.set (&qfields::ad_gib1sound, 0.0f);
		}
		QSETF (G->self, fld::pos1, 526270, 1.0f);
		if (QI (QCPP_SNE (self->ad_gib2mdl, qstr::empty)))
		{
			bi::precache_model (self->ad_gib2mdl);
			if (self->ad_gib2skin < 1.0f)
			{
				self.set (&qfields::ad_gib2skin, 0.0f);
			}
			if (self->ad_gib2frame < 1.0f)
			{
				self.set (&qfields::ad_gib2frame, 0.0f);
			}
			if (!QI (qc::ad_check_gibsound (self->ad_gib2sound)))
			{
				self.set (&qfields::ad_gib2sound, 0.0f);
			}
			QSETF (G->self, fld::pos1_y, 526293, 1.0f);
			if (QI (QCPP_SNE (self->ad_gib3mdl, qstr::empty)))
			{
				bi::precache_model (self->ad_gib3mdl);
				if (self->ad_gib3skin < 1.0f)
				{
					self.set (&qfields::ad_gib3skin, 0.0f);
				}
				if (self->ad_gib3frame < 1.0f)
				{
					self.set (&qfields::ad_gib3frame, 0.0f);
				}
				if (!QI (qc::ad_check_gibsound (self->ad_gib3sound)))
				{
					self.set (&qfields::ad_gib3sound, 0.0f);
				}
				QSETF (G->self, fld::pos1_z, 526316, 1.0f);
			}
		}
	}
	if (self->sounds < 1.0f)
	{
		self.set (&qfields::sounds, 1.0f);
	}
	if (self->sounds == 1.0f)
	{
		self.set (&qfields::noise, qstr::misc_gibf_fire1_wav);
		self.set (&qfields::noise1, qstr::misc_gibf_fire2_wav);
	}
	else if (self->sounds == 4.0f)
	{
		self.set (&qfields::noise, qstr::misc_null_wav);
		self.set (&qfields::noise1, qstr::misc_null_wav);
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		bi::precache_sound (self->noise);
	}
	if (QI (QCPP_SNE (self->noise1, qstr::empty)))
	{
		bi::precache_sound (self->noise1);
	}
	if (QI (QCPP_SNE (self->ad_gib1soundx, qstr::empty)))
	{
		bi::precache_sound (self->ad_gib1soundx);
	}
	if (QI (QCPP_SNE (self->ad_gib2soundx, qstr::empty)))
	{
		bi::precache_sound (self->ad_gib2soundx);
	}
	if (QI (QCPP_SNE (self->ad_gib3soundx, qstr::empty)))
	{
		bi::precache_sound (self->ad_gib3soundx);
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCGIBF);
	self.set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	self.set (&qfields::max_health, qk::ad_MON_GIBTARGET);
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 5.0f);
	}
	if (self->delay <= 0.0f)
	{
		self.set (&qfields::delay, 3.0f);
	}
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 0.5f);
	}
	if (self->style < 1.0f || self->style > 9.0f)
	{
		self.set (&qfields::style, 0.0f);
	}
	if (self->count < 1.0f)
	{
		self.set (&qfields::count, 1.0f);
	}
	if (self->cnt < 1.0f)
	{
		self.set (&qfields::cnt, 0.0f);
	}
	if (self->speed <= 0.0f)
	{
		self.set (&qfields::speed, 600.0f);
	}
	if (qc::ad_CheckZeroVector (self->ad_gibvel) != 0.0f)
	{
		self.set (&qfields::ad_gibvel, glm::vec3 (200.0f, 100.0f, 0.0f));
	}
	if (qc::ad_CheckZeroVector (self->angles) != 0.0f)
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, -1.0f, 0.0f));
		if (QCPP_SEQ (self->target, qstr::empty))
		{
			self.set (&qfields::target, self->ad_angletarget);
		}
		else
		{
			self.set (&qfields::ad_angletarget, self->target);
		}
	}
	qc::ad_SetMovedir (self);
	self.set (&qfields::lip, 1.0f);
	self.set (&qfields::lefty, 1.0f);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_gibfountain_on));
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	self.set (&qfields::nextthink, (G->time + self->waitmin) + (self->waitmin * qbi::random ()));
	self.set (&qfields::think, self->ad_estate_on);
}

// ad/ad_misc.qc:646
void ad_misc_bubble_remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_remove);
	if (E (G->other)->ad_classtype == self->ad_classtype)
	{
		return;
	}
	bi::remove (self);
}

// ad/ad_misc.qc:653
void ad_misc_bubble_split (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_split);
	int ad_bubble = bi::spawn ().ofs ();
	Ent (ad_bubble).set (&qfields::classname, self->classname);
	Ent (ad_bubble).set (&qfields::ad_classtype, qk::ad_CT_BUBBLE);
	Ent (ad_bubble).set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	bi::setmodel (Ent (ad_bubble), self->mdl);
	bi::setorigin (Ent (ad_bubble), self->origin);
	Ent (ad_bubble).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (ad_bubble).set (&qfields::solid, qk::SOLID_NOT);
	Ent (ad_bubble).set (&qfields::velocity, self->velocity);
	Ent (ad_bubble).set (&qfields::nextthink, G->time + 0.5f);
	Ent (ad_bubble).set (&qfields::think, game::Fn (fnum::ad_misc_bubble_bob));
	Ent (ad_bubble).set (&qfields::touch, game::Fn (fnum::ad_misc_bubble_remove));
	Ent (ad_bubble).set (&qfields::frame, 1.0f);
	Ent (ad_bubble).set (&qfields::cnt, 10.0f);
	bi::setsize (Ent (ad_bubble), glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// Smaller bubble
	self.set (&qfields::frame, 1.0f);
	self.set (&qfields::cnt, 10.0f);
	if (self->waterlevel != 3.0f)
	{
		bi::remove (self);
	}
}

// ad/ad_misc.qc:680
void ad_misc_bubble_bob (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_bob);
	self.set (&qfields::cnt, self->cnt + 1.0f);
	if (self->cnt == 4.0f)
	{
		qc::ad_misc_bubble_split (self);
	}
	if (self->cnt == 20.0f)
	{
		bi::remove (self);
		return;
	}
	float ad_rnd1 = self->velocity.x + (-10.0f + (qbi::random () * 20.0f));
	float ad_rnd2 = self->velocity.y + (-10.0f + (qbi::random () * 20.0f));
	float ad_rnd3 = (self->velocity.z + 10.0f) + (qbi::random () * 10.0f);
	if (ad_rnd1 > 10.0f)
	{
		ad_rnd1 = 5.0f;
	}
	if (ad_rnd1 < -10.0f)
	{
		ad_rnd1 = -5.0f;
	}
	if (ad_rnd2 > 10.0f)
	{
		ad_rnd2 = 5.0f;
	}
	if (ad_rnd2 < -10.0f)
	{
		ad_rnd2 = -5.0f;
	}
	if (ad_rnd3 < 10.0f)
	{
		ad_rnd3 = 15.0f;
	}
	if (ad_rnd3 > 30.0f)
	{
		ad_rnd3 = 25.0f;
	}
	QSETF (self, fld::velocity, 526562, ad_rnd1);
	QSETF (self, fld::velocity_y, 526564, ad_rnd2);
	QSETF (self, fld::velocity_z, 526566, ad_rnd3);
	self.set (&qfields::nextthink, G->time + 0.5f);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_bubble_bob));
}

// ad/ad_misc.qc:710
void ad_misc_bubble_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_spawn);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	int ad_bubble = bi::spawn ().ofs ();
	Ent (ad_bubble).set (&qfields::classname, self->classname);
	Ent (ad_bubble).set (&qfields::ad_classtype, qk::ad_CT_BUBBLE);
	Ent (ad_bubble).set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	Ent (ad_bubble).set (&qfields::owner, self);
	bi::setmodel (Ent (ad_bubble), self->mdl);
	bi::setorigin (Ent (ad_bubble), self->origin);
	Ent (ad_bubble).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (ad_bubble).set (&qfields::solid, qk::SOLID_NOT);
	Ent (ad_bubble).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 15.0f));
	Ent (ad_bubble).set (&qfields::nextthink, G->time + 0.5f);
	Ent (ad_bubble).set (&qfields::think, game::Fn (fnum::ad_misc_bubble_bob));
	Ent (ad_bubble).set (&qfields::touch, game::Fn (fnum::ad_misc_bubble_remove));
	Ent (ad_bubble).set (&qfields::cnt, 0.0f);
	Ent (ad_bubble).set (&qfields::frame, 0.0f);
	bi::setsize (Ent (ad_bubble), glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	self.set (&qfields::nextthink, (G->time + qbi::random ()) + 0.5f);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_bubble_spawn));
}

// ad/ad_misc.qc:735
void ad_make_bubbles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_make_bubbles);
	self.set (&qfields::mdl, game::Str (G->ad_SBUBBLE_DROWN));
	qc::ad_misc_bubble_spawn (self);
}

// ad/ad_misc.qc:742
void ad_misc_bubble_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bubble_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::nextthink, (G->time + 1.0f) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::ad_misc_bubble_spawn));
}

// ad/ad_misc.qc:750
void ad_air_bubbles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_air_bubbles);
	if (G->deathmatch != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::mdl, game::Str (G->ad_SBUBBLE_DROWN));
	bi::precache_model (E (G->self)->mdl);
	if (E (G->self)->style > 0.0f)
	{
		qc::ad_trigger_setup_bubbles (game::self ());
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_bubble_on));
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_misc.qc:787
void ad_misc_drip_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_reset);
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::flags, 0.0f);
	self.set (&qfields::frame, 0.0f);
	bi::setmodel (self, qstr::empty);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::nextthink, (G->time + qbi::random ()) + self->wait);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_drip_spawn));
}

// ad/ad_misc.qc:810
void ad_misc_drip_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_touch);
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->cnt != 0.0f)
	{
		self.set (&qfields::origin, self->pos1);
	}
	bi::setorigin (self, self->origin + glm::vec3 (0.0f, 0.0f, 12.0f));
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_MISC_DRIPSILENT)))
	{
		self.set (&qfields::lip, qbi::random () * 3.0f);
		if (self->lip < 1.0f)
		{
			qc::sound (self, qk::CHAN_AUTO, self->noise1, 1.0f, qk::ATTN_STATIC);
		}
		else if (self->lip < 2.0f)
		{
			qc::sound (self, qk::CHAN_AUTO, self->noise2, 1.0f, qk::ATTN_STATIC);
		}
		else
		{
			qc::sound (self, qk::CHAN_AUTO, self->noise3, 1.0f, qk::ATTN_STATIC);
		}
	}
	glm::vec3 v0 = self->origin + glm::vec3 (0.0f, 0.0f, 1.0f);
	int t0 = QI (self->aflag);
	t0 = QI (QF (t0) + (qbi::random () * 4.0f));
	bi::particle (v0, glm::vec3 (0.0f, 0.0f, 0.5f), QF (t0), 5.0f + (qbi::random () * 5.0f));
	bi::setmodel (self, self->ad_headmdl);
	game::playFrame (game::Fn (fnum::ad_s_splash1), self);
}

// ad/ad_misc.qc:837
void ad_misc_drip_water (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_water);
	if (self->ad_attack_finished < G->time)
	{
		qc::ad_misc_drip_reset (self);
	}
	if (self->origin.z < self->pos1.z)
	{
		qc::ad_misc_drip_touch (self);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_misc.qc:848
void ad_misc_drip_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_spawn);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!self->enemy)
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	}
	if (!QI ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT)))
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		self.set (&qfields::think, game::Fn (fnum::ad_misc_drip_spawn));
		return;
	}
	float t90 = qc::ad_range_distance (self, self->enemy, 1.0f);
	if (t90 > self->ad_wakeup_dist)
	{
		self.set (&qfields::nextthink, (G->time + qbi::random ()) + self->wait);
		self.set (&qfields::think, game::Fn (fnum::ad_misc_drip_spawn));
		return;
	}
	bi::setorigin (self, self->oldorigin);
	bi::setmodel (self, self->mdl);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	if (self->cnt != 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	}
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	QSETF (self, fld::velocity_z, 526868, 0.0f - G->ad_map_gravity);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_drip_reset));
	self.set (&qfields::nextthink, G->time + 3.0f);
	self.set (&qfields::touch, game::Fn (fnum::ad_misc_drip_touch));
	if (self->cnt != 0.0f)
	{
		self.set (&qfields::ad_attack_finished, self->nextthink);
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		self.set (&qfields::think, game::Fn (fnum::ad_misc_drip_water));
	}
}

// ad/ad_misc.qc:891
void ad_misc_drip_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::nextthink, (G->time + qbi::random ()) + self->wait);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_drip_spawn));
}

// ad/ad_misc.qc:899
void ad_misc_drip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_drip);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_DRIPBLOOD) != 0.0f)
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_SBLOOD_DRIP));
		game::self ().set (&qfields::ad_headmdl, game::Str (G->ad_SBLOOD_SPLASH));
		game::self ().set (&qfields::aflag, 64.0f);
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MISC_DRIPSLIME) != 0.0f)
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_SSLIME_DRIP));
		game::self ().set (&qfields::ad_headmdl, game::Str (G->ad_SSLIME_SPLASH));
		game::self ().set (&qfields::aflag, 48.0f);
	}
	else
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_SWATER_DRIP));
		game::self ().set (&qfields::ad_headmdl, game::Str (G->ad_SWATER_SPLASH));
		game::self ().set (&qfields::aflag, 0.0f);
	}
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	game::self ().set (&qfields::noise1, qstr::misc_drip1_wav);
	game::self ().set (&qfields::noise2, qstr::misc_drip2_wav);
	game::self ().set (&qfields::noise3, qstr::misc_drip3_wav);
	bi::precache_sound (E (G->self)->noise1);
	bi::precache_sound (E (G->self)->noise2);
	bi::precache_sound (E (G->self)->noise3);
	if (E (G->self)->wait <= 0.0f)
	{
		game::self ().set (&qfields::wait, 3.0f);
	}
	if (E (G->self)->ad_wakeup_dist <= 0.0f)
	{
		game::self ().set (&qfields::ad_wakeup_dist, 1024.0f);
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MISCDRIP);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	game::self ().set (&qfields::height, bi::pointcontents (E (G->self)->origin));
	if (E (G->self)->height < qk::CONTENT_SOLID)
	{
		bi::dprint (qstr::spawned_inside_liquid_nl);
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->height == qk::CONTENT_SOLID)
	{
		QSETF (G->self, fld::origin_z, 526986, E (G->self)->origin.z - 2.0f);
	}
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	bi::setorigin (G->self, E (G->self)->origin);
	game::self ().set (&qfields::pos1, E (G->self)->origin);
	bi::traceline (E (G->self)->pos1, E (G->self)->pos1 + glm::vec3 (0.0f, 0.0f, -4096.0f), 1.0f, G->self);
	game::self ().set (&qfields::pos2, G->trace_endpos);
	game::self ().set (&qfields::count, 8.0f);
	if (G->trace_inwater != 0.0f)
	{
		game::self ().set (&qfields::cnt, 1.0f);
	}
	else
	{
		game::self ().set (&qfields::count, 0.0f);
	}
	while (frame.turn () && (E (G->self)->count > 0.0f))
	{
		if (qbi::fabs (E (G->self)->pos2.z - E (G->self)->pos1.z) < 8.0f)
		{
			game::self ().set (&qfields::count, 0.0f);
		}
		game::self ().set (&qfields::ad_pos3, E (G->self)->pos1);
		QSETF (G->self, fld::ad_pos3_z, 527035, E (G->self)->pos1.z + ((E (G->self)->pos2.z - E (G->self)->pos1.z) * 0.5f));
		bi::traceline (E (G->self)->pos1, E (G->self)->ad_pos3, 1.0f, G->self);
		if (G->trace_inwater != 0.0f)
		{
			game::self ().set (&qfields::pos2, E (G->self)->ad_pos3);
		}
		else
		{
			game::self ().set (&qfields::pos1, E (G->self)->ad_pos3);
		}
		game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_drip_on));
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_misc.qc:989
void ad_fx_drip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fx_drip);
	qc::ad_misc_drip ();
}

// ad/ad_misc.qc:1028
void ad_misc_smoke_model (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke_model);
	self.set (&qfields::count, self->count + 1.0f);
	if (self->count > 59.0f)
	{
		self.set (&qfields::count, 0.0f);
	}
	self.set (&qfields::frame, self->count);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_smoke_model));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_misc.qc:1037
void ad_misc_smoke_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_on (self->ad_part_emitter);
	}
	if (QI (QCPP_SNE (self->mdl, qstr::empty)))
	{
		bi::setmodel (self, self->mdl);
		bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self.set (&qfields::skin, self->ad_exactskin);
		self.set (&qfields::count, qbi::rint (qbi::random () * 59.0f));
		qc::ad_misc_smoke_model (self);
	}
}

// ad/ad_misc.qc:1055
void ad_misc_smoke_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (QI (QCPP_SNE (self->mdl, qstr::empty)))
	{
		// Make sure no model
		self.set (&qfields::modelindex, 0.0f);
		// Hide model
		self.set (&qfields::model, qstr::empty);
	}
}

// ad/ad_misc.qc:1066
void ad_misc_smoke_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke_setup);
	glm::vec3 v0;
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		if (!E (G->self)->ad_movetarget)
		{
			game::self ().set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
		}
		if (E (G->self)->ad_movetarget)
		{
			if (E (E (G->self)->ad_movetarget)->ad_bsporigin != 0.0f)
			{
				QSETV (OFS_RETURN, qc::ad_bmodel_origin (Ent (QI (E (G->self)->ad_movetarget.bits ()))));
				QSETV3 (G->self, fld::dest1, 527146, QV (OFS_RETURN));
			}
			else
			{
				v0 = E (E (G->self)->ad_movetarget)->origin;
				game::self ().set (&qfields::dest1, v0);
			}
			QSETV (OFS_RETURN, qbi::normalize (E (G->self)->dest1 - E (G->self)->origin));
			QSETV3 (G->self, fld::movedir, 527157, QV (OFS_RETURN));
			bi::vectoangles (E (G->self)->movedir);
			QSETV3 (G->self, fld::angles, 527161, QV (OFS_RETURN));
			QSETF (G->self, fld::angles_y, 527165, E (G->self)->angles.y + 180.0f);
			if (E (G->self)->ad_part_emitter)
			{
				v0 = E (G->self)->movedir * E (G->self)->height;
				Ent (E (G->self)->ad_part_emitter).set (&qfields::ad_dpp_vel, v0);
			}
		}
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_smoke_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_misc_smoke_off));
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_misc.qc:1095
void ad_misc_smoke (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_smoke);
	self.set (&qfields::mdl, qstr::progs_misc_smoke_mdl);
	bi::precache_model (self->mdl);
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCSMOKE);
	self.set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	// No world interaction
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Default = 0
	if (!QI (self->ad_exactskin))
	{
		self.set (&qfields::ad_exactskin, 0.0f);
	}
	if (self->wait < 0.100000001f)
	{
		self.set (&qfields::wait, 0.100000001f);
	}
	if (self->delay <= 0.0f)
	{
		self.set (&qfields::delay, 0.100000001f);
	}
	if (self->height <= 0.0f)
	{
		self.set (&qfields::height, 0.5f + (qbi::random () * 0.5f));
	}
	if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		self.set (&qfields::effects, self->effects + qk::ad_EF_NOSHADOW);
	}
	else if (!QI (self->alpha))
	{
		self.set (&qfields::alpha, 0.5f + (qbi::random () * 0.25f));
	}
	bi::makevectors (self->angles);
	self.set (&qfields::movedir, G->v_up);
	if (qc::ad_CheckZeroVector (self->angles) != 0.0f)
	{
		QSETF (self, fld::angles_y, 527251, qbi::rint (qbi::random () * 360.0f));
	}
	if (G->ad_ext_dppart != 0.0f)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_MISC_SMOKENODPMDL) != 0.0f)
		{
			self.set (&qfields::mdl, qstr::empty);
		}
		if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) && !(float)((int)self->spawnflags & (int)qk::ad_MISC_SMOKENODPFX))
		{
			self.set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_SMOKE);
			// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF))
			if ((float)((int)self->spawnflags & (int)65.0f) != 0.0f)
			{
				self.set (&qfields::ad_part_emitter,
				          qc::ad_spawn_pemitter (self, self, self->ad_part_active, qk::ad_PARTICLE_START_OFF));
			}
			else
			{
				self.set (&qfields::ad_part_emitter,
				          qc::ad_spawn_pemitter (self, self, self->ad_part_active, qk::ad_PARTICLE_START_ON));
			}
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_SMOKENOQSMDL) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::empty);
	}
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::rint (qbi::random () * 10.0f) * 0.100000001f));
	self.set (&qfields::think, game::Fn (fnum::ad_misc_smoke_setup));
}

// ad/ad_misc.qc:1176
static void ad_misc_sparks_fade1_act (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::alpha, 0.800000012f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:1177
static void ad_misc_sparks_fade2_act (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::alpha, 0.600000024f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:1178
static void ad_misc_sparks_fade3_act (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::alpha, 0.400000006f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:1179
static void ad_misc_sparks_fade4_act (Ent self)
{
	QCPP_VM ();
	self.set (&qfields::alpha, 0.200000003f);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_misc.qc:1184
void ad_misc_spark_switchoff ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_spark_switchoff);
	const Ent self = game::self ();
	qc::ad_SUB_UseTargets ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->wait > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_misc_spark_spawn));
		self.set (&qfields::nextthink, (G->time + self->wait) + (qbi::random () * self->wait));
	}
}

// ad/ad_misc.qc:1199
void ad_misc_spark_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_spark_spawn);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->fixangle > 0.0f)
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (G->self, fld::angles_y, 527371, qbi::rint (qbi::random () * 360.0f));
		bi::makevectors (self->angles);
		self.set (&qfields::movedir, G->v_forward);
	}
	float ad_loopvar = (0.5f + (qbi::random () * 0.5f)) * self->cnt;
	while (frame.turn () && (ad_loopvar > 0.0f))
	{
		int ad_spark = bi::spawn ().ofs ();
		Ent (ad_spark).set (&qfields::ad_classtype, qk::ad_CT_TEMPSPARK);
		Ent (ad_spark).set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
		Ent (ad_spark).set (&qfields::owner, G->self);
		Ent (ad_spark).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		Ent (ad_spark).set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setmodel (Ent (ad_spark), self->mdl);
		bi::setorigin (Ent (ad_spark), self->origin);
		bi::setsize (Ent (ad_spark), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		Ent (ad_spark).set (&qfields::gravity, 0.300000012f);
		Ent (ad_spark).set (&qfields::velocity, qc::ad_vecrand (0.0f, self->height, 1.0f));
		Ent (ad_spark).set (&qfields::velocity, E (ad_spark)->velocity + (self->movedir * self->speed));
		Ent (ad_spark).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
		Ent (ad_spark).set (&qfields::nextthink, (G->time + 0.5f) + (1.5f * qbi::random ()));
		Ent (ad_spark).set (&qfields::think, game::Fn (fnum::ad_misc_sparks_fade1));
		if (G->ad_engine == qk::ad_ENG_DPEXT)
		{
			Ent (ad_spark).set (&qfields::effects, E (ad_spark)->effects + qk::ad_EF_NOSHADOW);
		}
		if (qbi::random () < 0.330000013f)
		{
			Ent (ad_spark).set (&qfields::skin, 0.0f);
		}
		else
		{
			if (qbi::random () < 0.5f)
			{
				Ent (ad_spark).set (&qfields::skin, 1.0f);
			}
			else
			{
				Ent (ad_spark).set (&qfields::skin, 2.0f);
			}
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_MISC_SPARKBLUE) != 0.0f)
		{
			Ent (ad_spark).set (&qfields::skin, E (ad_spark)->skin + 3.0f);
		}
		else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_SPARKPALE) != 0.0f)
		{
			Ent (ad_spark).set (&qfields::skin, E (ad_spark)->skin + 6.0f);
		}
		else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_SPARKRED) != 0.0f)
		{
			Ent (ad_spark).set (&qfields::skin, E (ad_spark)->skin + 9.0f);
		}
		ad_loopvar = ad_loopvar - 1.0f;
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, self->noise, self->volume, self->distance);
	}
	if (self->target.id ())
	{
		qc::ad_SUB_UseTargets ();
		self.set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.200000003f));
		self.set (&qfields::think, game::Fn (fnum::ad_misc_spark_switchoff));
		return;
	}
	if (self->wait > 0.0f)
	{
		self.set (&qfields::nextthink, ((G->time + 0.200000003f) + self->wait) + (qbi::random () * self->wait));
		self.set (&qfields::think, game::Fn (fnum::ad_misc_spark_spawn));
	}
}

// ad/ad_misc.qc:1270
void ad_misc_spark_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_spark_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::ad_misc_spark_spawn));
}

// ad/ad_misc.qc:1278
void ad_misc_spark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_spark);
	game::self ().set (&qfields::mdl, qstr::progs_misc_spark_mdl);
	bi::precache_model (E (G->self)->mdl);
	if (E (G->self)->sounds == 1.0f)
	{
		game::self ().set (&qfields::noise, qstr::misc_spark_wav);
	}
	if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise);
	}
	if ((E (G->self)->distance < 0.100000001f) || (E (G->self)->distance > qk::ATTN_STATIC))
	{
		game::self ().set (&qfields::distance, qk::ATTN_STATIC);
	}
	if ((E (G->self)->volume < 0.100000001f) || (E (G->self)->volume > 1.0f))
	{
		game::self ().set (&qfields::volume, 1.0f);
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MISCSPARK);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	// No world interaction
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	// -1 = spark once and turn off
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 2.0f);
	}
	if (!QI (E (G->self)->cnt))
	{
		game::self ().set (&qfields::cnt, 16.0f);
	}
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 40.0f);
	}
	if (!QI (E (G->self)->height))
	{
		game::self ().set (&qfields::height, 20.0f);
	}
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (qc::ad_CheckZeroVector (E (G->self)->angles) != 0.0f)
	{
		game::self ().set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
	}
	game::self ().set (&qfields::mangle, E (G->self)->angles);
	qc::ad_SetMovedir (game::self ());
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_spark_on));
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_misc.qc:1333
void ad_misc_shake_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_shake_think);
	if ((self->ad_attack_finished < G->time) || (float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK))
	{
		if (self->noise2.id ())
		{
			qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
		}
		if (self->ad_estate == qk::ad_ESTATE_ON)
		{
			self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		}
		return;
	}
	RadiusList inRange (self->origin, self->count);
	int ad_plyr = inRange.next ();
	while (frame.turn () && ad_plyr)
	{
		if ((float)((int)E (ad_plyr)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			float ad_d = qbi::vlen (self->origin - E (ad_plyr)->origin);
			ad_d = (self->count - ad_d) / self->count;
			if (ad_d > 0.0f)
			{
				QSETF (ad_plyr, fld::punchangle_x, 527655, -1.0f * (qbi::random () + ((0.0250000004f * self->dmg) * ad_d)));
				if ((float)((int)E (ad_plyr)->flags & (int)qk::FL_ONGROUND) &&
				    !(float)((int)self->spawnflags & (int)qk::ad_MISC_SHAKEVIEWONLY))
				{
					ad_d = self->dmg * ad_d;
					QSETF (ad_plyr, fld::velocity, 527674, E (ad_plyr)->velocity.x + (((qbi::random () * ad_d) * 2.0f) - ad_d));
					QSETF (ad_plyr,
					       fld::velocity_y,
					       527682,
					       E (ad_plyr)->velocity.y + (((qbi::random () * ad_d) * 2.0f) - ad_d));
					QSETF (ad_plyr, fld::velocity_z, 527688, E (ad_plyr)->velocity.z + (qbi::random () * ad_d));
				}
			}
		}
		ad_plyr = inRange.next ();
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_shake_think));
}

// ad/ad_misc.qc:1378
void ad_misc_shake_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_shake_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->noise1.id ())
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::ad_attack_finished, G->time + self->wait);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_shake_think));
}

// ad/ad_misc.qc:1392
void ad_misc_shake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_shake);
	if (self->sounds == 1.0f)
	{
		self.set (&qfields::noise1, qstr::misc_rumbleloop_wav);
		self.set (&qfields::noise2, qstr::misc_rumbleoff_wav);
	}
	else
	{
		if (QCPP_SEQ (self->noise1, qstr::empty))
		{
			self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
		}
	}
	bi::precache_sound (self->noise1);
	bi::precache_sound (self->noise2);
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCSHAKE);
	self.set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 120.0f);
	}
	if (self->count <= 0.0f)
	{
		self.set (&qfields::count, 200.0f);
	}
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 2.0f);
	}
	self.set (&qfields::ad_attack_finished, 0.0f);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_shake_on));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
}

// ad/ad_misc.qc:1419
void ad_info_screenshake (Ent self)
{
	const FnFrame frame (fnum::ad_info_screenshake);
	self.set (&qfields::wait, self->ltime);
	qc::ad_misc_shake (self);
}

// ad/ad_misc.qc:1451
void ad_misc_marshlight_move (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight_move);
	float t0;
	if (self->ad_attack_finished < G->time)
	{
		bi::remove (self);
		return;
	}
	if ((float)((int)E (self->owner)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		if (self->ad_attack_finished == qk::ad_LARGE_TIMER)
		{
			t0 = G->time + qbi::random ();
			self.set (&qfields::ad_attack_finished, t0 + (qbi::random () * 2.0f));
		}
	}
	self.set (&qfields::think, game::Fn (fnum::ad_misc_marshlight_move));
	QSETF (self, fld::nextthink, 527801, G->time + E (self->owner)->speed);
	if (self->lefty > 1.0f)
	{
		QSETF (self, fld::lefty, 527808, self->lefty - 0.150000006f);
	}
	if (self->lefty < 1.0f)
	{
		self.set (&qfields::lefty, 1.0f);
	}
	self.set (&qfields::pos1, (E (self->owner)->origin - self->origin) * 0.200000003f);
	self.set (&qfields::pos2, self->velocity * 0.800000012f);
	self.set (&qfields::velocity, self->pos2 + self->pos1);
	if ((qbi::random () < 0.0299999993f) && (self->ltime < G->time))
	{
		// Reset timer
		self.set (&qfields::ltime, G->time + E (self->owner)->waitmin);
		// Reset velocity
		self.set (&qfields::lefty, E (self->owner)->ad_waitmin2);
	}
	self.set (&qfields::velocity, qbi::normalize (self->velocity));
	self.set (&qfields::velocity, self->velocity * (20.0f + ((qbi::random () * 8.0f) * self->lefty)));
	if (E (self->owner)->pos1.z == -1.0f)
	{
		QSETF (self, fld::height, 527867, self->height + self->lip);
		if (self->lip == 1.0f && self->height > E (self->owner)->pos1.y)
		{
			self.set (&qfields::height, E (self->owner)->pos1.x);
		}
		else
		{
			if (self->lip == -1.0f && self->height < E (self->owner)->pos1.x)
			{
				self.set (&qfields::height, E (self->owner)->pos1.y);
			}
		}
		if ((self->height < E (self->owner)->pos1.x) || (self->height > E (self->owner)->pos1.y))
		{
			t0 = E (self->owner)->pos1.x;
			F (OFS_RETURN) = qbi::random ();
			F (OFS_PARM0) = E (self->owner)->pos1.y - E (self->owner)->pos1.x;
			float t1 = F (OFS_RETURN);
			QCPP_BUILTIN (527916, 1, 37); // fabs
			self.set (&qfields::height, t0 + qbi::rint (t1 * F (OFS_RETURN)));
		}
		self.set (&qfields::frame, self->height);
	}
}

// ad/ad_misc.qc:1504
void ad_misc_marshlight_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight_spawn);
	float t0;
	int t1, t2;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_movetarget, bi::spawn ());
	self->ad_movetarget.set (&qfields::classname, self->classname);
	self->ad_movetarget.set (&qfields::ad_classtype, qk::ad_CT_BUBBLE);
	self->ad_movetarget.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	self->ad_movetarget.set (&qfields::owner, self);
	self->ad_movetarget.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	if (self->ad_bubble_count > 1.0f)
	{
		if (qbi::random () < 0.200000003f)
		{
			bi::setmodel (self->ad_movetarget, self->ad_headmdl);
		}
		else
		{
			bi::setmodel (self->ad_movetarget, self->mdl);
		}
	}
	else
	{
		bi::setmodel (self->ad_movetarget, self->ad_headmdl);
	}
	self->ad_movetarget.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	self->ad_movetarget.set (&qfields::solid, qk::SOLID_NOT);
	if (self->lefty != 0.0f)
	{
		self->ad_movetarget.set (&qfields::frame, self->ad_color.x);
		self->ad_movetarget.set (&qfields::skin, 0.0f);
	}
	else
	{
		t0 = self->ad_movetarget.bits ();
		self->ad_movetarget.set (&qfields::skin, 0.0f);
		Ent (QI (t0)).set (&qfields::frame, 0.0f);
		if (self->pos1.x != self->pos1.y)
		{
			t0 = self->ad_movetarget.bits ();
			t1 = QI (self->pos1.x);
			F (OFS_RETURN) = qbi::random ();
			F (OFS_PARM0) = self->pos1.y - self->pos1.x;
			t2 = QI (F (OFS_RETURN));
			QCPP_BUILTIN (528001, 1, 37); // fabs
			Ent (QI (t0)).set (&qfields::height, QF (t1) + qbi::rint (QF (t2) * F (OFS_RETURN)));
			self->ad_movetarget.set (&qfields::frame, E (self->ad_movetarget)->height);
			if ((self->pos1.z == -1.0f) && (self->lip == -2.0f))
			{
				if (qbi::random () < 0.5f)
				{
					self->ad_movetarget.set (&qfields::lip, -1.0f);
				}
				else
				{
					self->ad_movetarget.set (&qfields::lip, 1.0f);
				}
			}
			else
			{
				self->ad_movetarget.set (&qfields::lip, self->lip);
			}
		}
		else if (self->pos1.z >= 0.0f)
		{
			self->ad_movetarget.set (&qfields::frame, self->pos1.z);
		}
		if (self->pos2.x != self->pos2.y)
		{
			t0 = self->ad_movetarget.bits ();
			t1 = QI (self->pos2.x);
			F (OFS_RETURN) = qbi::random ();
			F (OFS_PARM0) = self->pos2.y - self->pos2.x;
			t2 = QI (F (OFS_RETURN));
			QCPP_BUILTIN (528053, 1, 37); // fabs
			Ent (QI (t0)).set (&qfields::skin, QF (t1) + qbi::rint (QF (t2) * F (OFS_RETURN)));
		}
		else if (self->pos2.z > 0.0f)
		{
			self->ad_movetarget.set (&qfields::skin, self->pos2.z);
		}
	}
	QSETF (self, fld::dest2_x, 528070, qbi::random () * self->finalangle.x);
	QSETF (self, fld::dest2_y, 528075, qbi::random () * self->finalangle.y);
	QSETF (self, fld::dest2_z, 528080, qbi::random () * self->finalangle.z);
	self->ad_movetarget.set (&qfields::avelocity, self->ad_pos3 + self->dest2);
	t0 = self->ad_movetarget.bits ();
	QSETV (OFS_RETURN, qc::ad_vecrand (180.0f, 180.0f, 0.0f));
	QSETV3 (QI (t0), fld::angles, 528093, QV (OFS_RETURN));
	bi::setsize (self->ad_movetarget, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	t0 = self->ad_movetarget.bits ();
	glm::vec3 v0 = self->origin;
	v0 = v0 + qc::ad_vecrand (0.0f, self->distance, 1.0f);
	Ent (QI (t0)).set (&qfields::origin, v0);
	bi::setorigin (self->ad_movetarget, E (self->ad_movetarget)->origin);
	t0 = self->ad_movetarget.bits ();
	QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, self->distance, 1.0f));
	QSETV3 (QI (t0), fld::velocity, 528117, QV (OFS_RETURN));
	self->ad_movetarget.set (&qfields::nextthink, G->time + 0.100000001f);
	self->ad_movetarget.set (&qfields::think, game::Fn (fnum::ad_misc_marshlight_move));
	self.set (&qfields::ad_bubble_count, self->ad_bubble_count + 1.0f);
	if (self->ad_bubble_count < self->count)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_misc_marshlight_spawn));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_misc.qc:1603
void ad_misc_marshlight_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::ad_bubble_count, 0.0f);
	self.set (&qfields::nextthink, (G->time + 0.5f) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::ad_misc_marshlight_spawn));
}

// ad/ad_misc.qc:1615
void ad_misc_marshlight_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::ad_bubble_count, 0.0f);
}

// ad/ad_misc.qc:1622
void ad_misc_marshlight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_marshlight);
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty) && QCPP_SEQ (E (G->self)->ad_headmdl, qstr::empty))
	{
		game::self ().set (&qfields::lefty, 1.0f);
	}
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_SMARSH_SMALL));
	}
	if (QCPP_SEQ (E (G->self)->ad_headmdl, qstr::empty))
	{
		game::self ().set (&qfields::ad_headmdl, game::Str (G->ad_SMARSH_MED));
	}
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MISCMARSH);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	QSETF (G->self, fld::ad_color_x, 528198, qbi::rint (E (G->self)->ad_color.x));
	if ((E (G->self)->ad_color.x < 0.0f) || (E (G->self)->ad_color.x > 6.0f))
	{
		QSETF (G->self, fld::ad_color_x, 528207, 0.0f);
	}
	// Active Marsh lights
	game::self ().set (&qfields::ad_bubble_count, 0.0f);
	// Maximum Marsh lights
	if (E (G->self)->count <= 0.0f)
	{
		game::self ().set (&qfields::count, 5.0f);
	}
	// Reset timer
	if (E (G->self)->waitmin < 1.0f)
	{
		game::self ().set (&qfields::waitmin, 6.0f);
	}
	// Velocity Movement
	if (E (G->self)->ad_waitmin2 < 1.0f)
	{
		game::self ().set (&qfields::ad_waitmin2, 4.5f);
	}
	// Starting distance
	if (E (G->self)->distance < 1.0f)
	{
		game::self ().set (&qfields::distance, 20.0f);
	}
	// Animation speed
	if (E (G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 0.100000001f);
	}
	// Randomly pick
	if (E (G->self)->lip <= -2.0f)
	{
		game::self ().set (&qfields::lip, -2.0f);
		// Def = forward (1)
	}
	else if (E (G->self)->lip >= 0.0f)
	{
		game::self ().set (&qfields::lip, 1.0f);
	}
	QSETV (OFS_RETURN, qc::ad_CheckRangeVector (E (G->self)->pos1));
	QSETV3 (G->self, fld::pos1, 528249, QV (OFS_RETURN));
	QSETV (OFS_RETURN, qc::ad_CheckRangeVector (E (G->self)->pos2));
	QSETV3 (G->self, fld::pos2, 528253, QV (OFS_RETURN));
	if (E (G->self)->pos1.x != E (G->self)->pos1.y)
	{
		if (E (G->self)->pos1.x > E (G->self)->pos1.y)
		{
			game::self ().set (&qfields::ad_frame_box, E (G->self)->pos1.x);
			QSETF (G->self, fld::pos1, 528267, E (G->self)->pos1.y);
			QSETF (G->self, fld::pos1_y, 528270, E (G->self)->ad_frame_box);
		}
		if (E (G->self)->pos1.z <= -1.0f)
		{
			QSETF (G->self, fld::pos1_z, 528275, -1.0f);
		}
		else
		{
			QSETF (G->self, fld::pos1_z, 528278, 0.0f);
		}
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_marshlight_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_misc_marshlight_off));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_misc.qc:1684
void ad_light_marsh ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_marsh);
	qc::ad_misc_marshlight ();
}

// ad/ad_misc.qc:1737
void ad_misc_deadbody_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_deadbody_on);
	if (self->ad_gibbed == 1.0f)
	{
		return;
	}
	// Show entity
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// No world interaction
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Show model
	bi::setmodel (self, self->mdl);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// Let Shadow Axe interact
	self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
}

// ad/ad_misc.qc:1750
void ad_misc_deadbody_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_deadbody_off);
	if (self->ad_gibbed == 1.0f)
	{
		return;
	}
	// Hide entity
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// No world interaction
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Show model
	bi::setmodel (self, qstr::empty);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// No Shadows Axe interaction
	self.set (&qfields::ad_bodyonflr, qstr::empty);
}

// ad/ad_misc.qc:1763
void ad_misc_deadbody_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_deadbody_setup);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MISCMODEL);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	// Store for later
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	// No projectile interaction
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	// Body is really dead!
	game::self ().set (&qfields::deadflag, qk::DEAD_DEAD);
	game::self ().set (&qfields::max_health, -1.0f);
	game::self ().set (&qfields::health, -1.0f);
	// Body is dead, no human death noise
	game::self ().set (&qfields::ad_blockudeath, 1.0f);
	// Still in one piece!
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	if ((E (G->self)->angles.y < 0.0f) || (E (G->self)->ideal_yaw > 0.0f))
	{
		QSETF (G->self, fld::angles_y, 528370, qbi::rint (qbi::random () * 360.0f));
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_deadbody_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_misc_deadbody_off));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_misc.qc:1788
void ad_misc_player ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_player);
	// Standard player model
	game::self ().set (&qfields::mdl, qstr::progs_player_mdl);
	// Ugly monster mug
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_soldier_mdl);
	// Upright foot
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_gib_soldfoot1_mdl);
	// Fallen down foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_soldfoot2_mdl);
	if (E (G->self)->fixangle != 0.0f)
	{
		// Custom model
		game::self ().set (&qfields::mdl, qstr::progs_misc_player_mdl);
		// Gib for precache
		game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_5_mdl);
		if ((float)((int)E (G->self)->spawnflags & (int)2.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 1.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)4.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 2.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)8.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 3.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)16.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 4.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)32.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 5.0f);
		}
		else
		{
			game::self ().set (&qfields::frame, 0.0f);
			// Standard player model
		}
	}
	else
	{
		game::self ().set (&qfields::mdl, qstr::progs_player_mdl);
		// Unique weapon
		game::self ().set (&qfields::ad_gib3mdl, qstr::progs_w_soldiergun_mdl);
		game::self ().set (&qfields::ad_gib3sound, qk::ad_GIB_IMPACT_WOOD);
		if ((float)((int)E (G->self)->spawnflags & (int)1.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 49.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)2.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 60.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)4.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 69.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)8.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 84.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)16.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 93.0f);
		}
		else if ((float)((int)E (G->self)->spawnflags & (int)32.0f) != 0.0f)
		{
			game::self ().set (&qfields::frame, 102.0f);
		}
	}
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
	}
	qc::ad_monster_bbox (game::self ());
	if (E (G->self)->ad_exactskin < 0.0f)
	{
		game::self ().set (&qfields::ad_exactskin, qbi::rint (0.5f + (qbi::random () * 7.0f)));
	}
	if (E (G->self)->ad_exactskin > 7.0f)
	{
		game::self ().set (&qfields::ad_exactskin, 7.0f);
	}
	game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	qc::ad_misc_deadbody_setup ();
}

// ad/ad_misc.qc:1842
void ad_misc_demon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_demon);
	game::self ().set (&qfields::mdl, qstr::progs_mon_demon_mdl);
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_demon_mdl);
	// Left leg
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_gib_dmleg1_mdl);
	// Right leg
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_dmleg2_mdl);
	// Tail
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_dmtail_mdl);
	// Claw 1
	game::self ().set (&qfields::ad_gib4mdl, qstr::progs_gib_dmclaw1_mdl);
	// Claw 2
	game::self ().set (&qfields::ad_gib5mdl, qstr::progs_gib_dmclaw2_mdl);
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// Always precache extra models
	bi::precache_model (E (G->self)->ad_gib4mdl);
	// regardless if picked or not
	bi::precache_model (E (G->self)->ad_gib5mdl);
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib1mdl, E (G->self)->ad_gib4mdl);
	}
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib2mdl, E (G->self)->ad_gib5mdl);
	}
	game::self ().set (&qfields::ad_gib4mdl, qstr::empty);
	game::self ().set (&qfields::ad_gib5mdl, qstr::empty);
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_WIDE);
	}
	qc::ad_monster_bbox (game::self ());
	if (E (G->self)->frame < 0.0f)
	{
		game::self ().set (&qfields::frame, 0.0f);
	}
	if (E (G->self)->frame == 0.0f)
	{
		game::self ().set (&qfields::frame, 53.0f);
	}
	if (E (G->self)->ad_exactskin < 0.0f)
	{
		if (qbi::random () < 0.5f)
		{
			game::self ().set (&qfields::ad_exactskin, 0.0f);
		}
		else
		{
			game::self ().set (&qfields::ad_exactskin, 1.0f);
		}
	}
	if (E (G->self)->ad_exactskin > 1.0f)
	{
		game::self ().set (&qfields::ad_exactskin, 1.0f);
	}
	game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	int t0 = QI (E (G->self)->ad_exactskin);
	game::self ().set (&qfields::ad_gib3skin, QF (t0));
	game::self ().set (&qfields::ad_gib2skin, QF (t0));
	game::self ().set (&qfields::ad_gib1skin, QF (t0));
	qc::ad_misc_deadbody_setup ();
}

// ad/ad_misc.qc:1887
void ad_misc_dknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_dknight);
	// New Hell Knight
	game::self ().set (&qfields::mdl, qstr::progs_mon_dknight_mdl);
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_dknight_mdl);
	// Unique sword
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_dknightsword_mdl);
	// left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// right foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	game::self ().set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_METALA);
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	qc::ad_monster_bbox (game::self ());
	if (E (G->self)->frame < 0.0f)
	{
		game::self ().set (&qfields::frame, 0.0f);
	}
	if (E (G->self)->frame == 0.0f)
	{
		game::self ().set (&qfields::frame, 243.0f);
	}
	if (E (G->self)->ad_exactskin > 0.0f)
	{
		game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	}
	qc::ad_misc_deadbody_setup ();
}

// ad/ad_misc.qc:1938
void ad_misc_builtineffects_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects_fire);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (self->state == qk::ad_STATE_OFF)
	{
		return;
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), self->count);
	self.set (&qfields::pos2, self->origin);
	if ((self->count == TE_LIGHTNING1) || (self->count == TE_LIGHTNING2) || (self->count == TE_LIGHTNING3))
	{
		if (E (self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::pos1, qc::ad_bmodel_origin (self->ad_movetarget));
		}
		else
		{
			self.set (&qfields::pos1, E (self->ad_movetarget)->origin);
		}
		self.set (&qfields::pos2, self->pos1 - self->origin);
		self.set (&qfields::t_width, qbi::vlen (self->pos2));
		if (self->t_width > 30.0f)
		{
			QSETF (self, fld::t_length, 528727, qbi::floor (self->t_width / 30.0f) * 30.0f);
		}
		else
		{
			QSETF (self, fld::t_length, 528731, self->t_width);
		}
		self.set (&qfields::pos2, qbi::normalize (self->pos2));
		self.set (&qfields::pos2, self->origin + (self->pos2 * self->t_length));
		qc::WriteEntity (to::everyoneLossy (), self);
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		qc::WriteCoord (to::everyoneLossy (), self->origin.x);
		qc::WriteCoord (to::everyoneLossy (), self->origin.y);
		qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	}
	qc::WriteCoord (to::everyoneLossy (), self->pos2.x);
	qc::WriteCoord (to::everyoneLossy (), self->pos2.y);
	qc::WriteCoord (to::everyoneLossy (), self->pos2.z);
	if (self->sounds != 4.0f)
	{
		if (self->count == TE_TELEPORT)
		{
			self.set (&qfields::lip, qbi::rint (qbi::random () * 5.0f));
			switch (qcpp_case (self->lip))
			{
				case 0:
					qc::sound (self->ad_movetarget, qk::CHAN_VOICE, qstr::misc_r_tele1_wav, 1.0f, qk::ATTN_NORM);
					// else if (self.lip == 1) sound (self.ad_movetarget, ad_CHAN_VOICE, "misc/r_tele2.wav", 1, ad_ATTN_NORM);
					break;
				case 1:
					qc::sound (self->ad_movetarget, qk::CHAN_VOICE, qstr::misc_r_tele2_wav, 1.0f, 1.0f);
					break;
				case 2:
					qc::sound (self->ad_movetarget, qk::CHAN_VOICE, qstr::misc_r_tele3_wav, 1.0f, qk::ATTN_NORM);
					break;
				case 3:
					qc::sound (self->ad_movetarget, qk::CHAN_VOICE, qstr::misc_r_tele4_wav, 1.0f, qk::ATTN_NORM);
					break;
				default:
					qc::sound (self->ad_movetarget, qk::CHAN_VOICE, qstr::misc_r_tele5_wav, 1.0f, qk::ATTN_NORM);
					// else if (self.count == ad_TE_LIGHTNING1 || self.count == ad_TE_LIGHTNING2 ||
					break;
			}
		}
		else
		{
			if ((self->count == TE_LIGHTNING1) || (self->count == TE_LIGHTNING2) || (self->count == TE_LIGHTNING3))
			{
				if (self->waitmin < G->time)
				{
					qc::sound (self->ad_movetarget, qk::CHAN_WEAPON, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
					self.set (&qfields::waitmin, G->time + 0.600000024f);
				}
			}
			else if (self->count == TE_LAVASPLASH)
			{
				qc::sound (self->ad_movetarget, qk::CHAN_BODY, qstr::boss1_out1_wav, 1.0f, qk::ATTN_NORM);
			}
			else
			{
				if ((self->count == TE_EXPLOSION) || (self->count == TE_TAREXPLOSION))
				{
					qc::sound (self->ad_movetarget, qk::CHAN_WEAPON, game::Str (G->ad_SOUND_REXP3), 1.0f, qk::ATTN_NORM);
				}
			}
		}
	}
	if (self->wait > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_misc_builtineffects_fire));
		self.set (&qfields::nextthink, (G->time + self->wait) + (qbi::random () * self->delay));
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_misc.qc:2017
void ad_misc_builtineffects_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects_use);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->state == qk::ad_STATE_OFF)
	{
		self.set (&qfields::state, qk::ad_STATE_ON);
	}
	else
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	qc::ad_misc_builtineffects_fire (self);
}

// ad/ad_misc.qc:2030
void ad_misc_builtineffects_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects_reset);
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_misc.qc:2036
void ad_misc_builtineffects_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects_setup);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->target));
	}
	else
	{
		self.set (&qfields::ad_movetarget, self);
		// if ((self.count == ad_TE_LIGHTNING1 || self.count == ad_TE_LIGHTNING2 ||
	}
	if (((self->count == TE_LIGHTNING1) || (self->count == TE_LIGHTNING2) || (self->count == TE_LIGHTNING3)) &&
	    QCPP_ENOT (self->ad_movetarget))
	{
		bi::dprint (qstr::missing_target_for_lightning_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_misc_builtineffects_use));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_misc_builtineffects_reset));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_misc.qc:2060
void ad_misc_builtineffects (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_builtineffects);
	if (self->count == TE_LAVASPLASH)
	{
		bi::precache_sound (qstr::boss1_out1_wav);
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_PARTICLEEMIT);
	if (self->wait < 0.0f)
	{
		self.set (&qfields::wait, 0.0f);
	}
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	// def=TE_SPIKE
	if (!QI (self->count))
	{
		self.set (&qfields::count, 0.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_misc_builtineffects_setup));
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
}

// ad/ad_misc.qc:2112
void ad_misc_corpse_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_corpse_die);
	// No triggers
	game::self ().set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Low damage velocity
	game::self ().set (&qfields::ad_gibhealth, -1.0f);
	game::self ().set (&qfields::health, -1.0f);
	// low Z velocity
	game::self ().set (&qfields::max_health, qk::ad_MON_NOGIBVELOCITY);
	// Attacker direction
	game::self ().set (&qfields::enemy, E (G->self)->ad_activate);
	// Its dead jim!
	game::self ().set (&qfields::deadflag, qk::DEAD_DEAD);
	// Remove effects on death
	game::self ().set (&qfields::effects, 0.0f);
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		qc::ad_trigger_strs (game::Str (QI (E (G->self)->target.bits ())), Ent (QI (E (G->self)->ad_activate.bits ())));
	}
	// Throw gibs
	qc::ad_monster_ThrowGib ();
}

// ad/ad_misc.qc:2126
void ad_misc_corpse_pain (Ent self, Ent, Ent, float)
{
	const FnFrame frame (fnum::ad_misc_corpse_pain);
	// Quickly reset
	self.set (&qfields::ad_pain_finished, -1.0f);
}

// ad/ad_misc.qc:2132
void ad_misc_corpse_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_corpse_on);
	if (self->ad_gibbed == 1.0f)
	{
		return;
	}
	// Show entity
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// No more triggers
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Interact with objects
	self.set (&qfields::solid, qk::SOLID_BBOX);
	// Pretend to be a func mover
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Defined by corpse entity
	bi::setmodel (self, self->mdl);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	if (self->health < 0.0f)
	{
		return;
	}
	// Can receive damage
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// Let Shadow Axe interact
	self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	// Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// used to stop death re-triggering
	self.set (&qfields::deadflag, qk::DEAD_NO);
	// Reset pain timer
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_misc_corpse_pain));
	// Custom death
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_misc_corpse_die));
	// Trigger death
	self.set (&qfields::use, game::Fn (fnum::ad_misc_corpse_die));
}

// ad/ad_misc.qc:2157
void ad_misc_corpse_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_corpse_off);
	if (self->ad_gibbed == 1.0f)
	{
		return;
	}
	// Hide entity
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// No world interaction
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Hide model
	bi::setmodel (self, qstr::empty);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// No Shadows Axe interaction
	self.set (&qfields::ad_bodyonflr, qstr::empty);
	// No death
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_SUB_Null));
	// No triggers
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_misc.qc:2173
void ad_misc_corpse_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_corpse_setup);
	if (QCPP_SEQ (E (G->self)->ad_gib1mdl, qstr::empty))
	{
		game::self ().set (&qfields::ad_gib1mdl, qstr::progs_gib_5_mdl);
	}
	// Torso
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_2_mdl);
	// Large Slice
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_3_mdl);
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MISCMODEL);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_MISCENT);
	// Still in one piece!
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// Very easy gib number
	game::self ().set (&qfields::ad_gibhealth, -1.0f);
	// Standard setup
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, -24.0f));
	// Always in pain
	game::self ().set (&qfields::ad_pain_flinch, 10.0f);
	// Don't include in initial total
	game::self ().set (&qfields::ad_nomonstercount, 1.0f);
	// Body is dead, no human death noise
	game::self ().set (&qfields::ad_blockudeath, 1.0f);
	if (E (G->self)->health == 0.0f)
	{
		game::self ().set (&qfields::max_health, 60.0f);
		game::self ().set (&qfields::health, 60.0f);
	}
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib2mdl, qstr::empty);
	}
	if ((E (G->self)->angles.y < 0.0f) || (E (G->self)->ideal_yaw > 0.0f))
	{
		QSETF (G->self, fld::angles_y, 529128, qbi::rint (qbi::random () * 360.0f));
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_corpse_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_misc_corpse_off));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_misc.qc:2211
void ad_corpse_crucified1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_crucified1);
	// crucified
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 9.0f);
	game::self ().set (&qfields::skin, 7.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 0.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2222
void ad_corpse_crucified2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_crucified2);
	// crucified + headless
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 10.0f);
	game::self ().set (&qfields::skin, 8.0f);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 0.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2233
void ad_corpse_impaled_back1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_back1);
	// impaled in back + clothed
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 0.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-12.0f, -12.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (12.0f, 12.0f, 0.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2244
void ad_corpse_impaled_back2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_back2);
	// impaled in back
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-12.0f, -12.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (12.0f, 12.0f, 0.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2255
void ad_corpse_impaled_back3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_back3);
	// impaled in back + eaten
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 1.0f);
	game::self ().set (&qfields::skin, 2.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-12.0f, -12.0f, -24.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (12.0f, 12.0f, 0.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2267
void ad_corpse_impaled_front1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_front1);
	// impaled in front + clothed
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 2.0f);
	game::self ().set (&qfields::skin, 0.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-12.0f, -12.0f, -16.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (12.0f, 12.0f, 16.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2278
void ad_corpse_impaled_front2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_front2);
	// impaled in front
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 2.0f);
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-12.0f, -12.0f, -16.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (12.0f, 12.0f, 16.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2289
void ad_corpse_impaled_front3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_front3);
	// impaled in front + eaten
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 3.0f);
	game::self ().set (&qfields::skin, 3.0f);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-12.0f, -12.0f, -8.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (12.0f, 12.0f, 16.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2300
void ad_corpse_impaled_horizontal1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_horizontal1);
	// impaled horizontal + clothed
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 4.0f);
	game::self ().set (&qfields::skin, 0.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 24.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2311
void ad_corpse_impaled_horizontal2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_horizontal2);
	// impaled horizontal
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 4.0f);
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 24.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2322
void ad_corpse_impaled_horizontal3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_horizontal3);
	// impaled horizontal + nibbled
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 5.0f);
	game::self ().set (&qfields::skin, 4.0f);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -40.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 24.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2332
void ad_corpse_impaled_horizontal4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_horizontal4);
	// impaled horizontal + eaten
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 6.0f);
	game::self ().set (&qfields::skin, 5.0f);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 16.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2343
void ad_corpse_impaled_vertical1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_vertical1);
	// impaled vertical + clothed
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 7.0f);
	game::self ().set (&qfields::skin, 0.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 24.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2354
void ad_corpse_impaled_vertical2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_vertical2);
	// impaled vertical
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 7.0f);
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 24.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2365
void ad_corpse_impaled_vertical3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_impaled_vertical3);
	// impaled vertical + eaten
	game::self ().set (&qfields::mdl, qstr::progs_corpse_imp_mdl);
	game::self ().set (&qfields::frame, 8.0f);
	game::self ().set (&qfields::skin, 6.0f);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -32.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 24.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2380
void ad_corpse_lynched1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_lynched1);
	// lynched + clothed
	game::self ().set (&qfields::mdl, qstr::progs_corpse_lynch_mdl);
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 0.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -96.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, -40.0f));
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3 (0.0f, 0.0f, -48.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2392
void ad_corpse_lynched2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_lynched2);
	// lynched
	game::self ().set (&qfields::mdl, qstr::progs_corpse_lynch_mdl);
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -96.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, -40.0f));
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3 (0.0f, 0.0f, -48.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2404
void ad_corpse_lynched3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_lynched3);
	// lynched + eaten
	game::self ().set (&qfields::mdl, qstr::progs_corpse_lynch_mdl);
	game::self ().set (&qfields::frame, 1.0f);
	game::self ().set (&qfields::skin, 2.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -80.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, -40.0f));
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3 (0.0f, 0.0f, -48.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2421
void ad_corpse_flayed1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_flayed1);
	// flayed + clothed
	game::self ().set (&qfields::mdl, qstr::progs_corpse_flay_mdl);
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 0.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -80.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, -16.0f));
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3 (0.0f, 0.0f, -32.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2433
void ad_corpse_flayed2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_flayed2);
	// flayed
	game::self ().set (&qfields::mdl, qstr::progs_corpse_flay_mdl);
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -80.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, -16.0f));
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3 (0.0f, 0.0f, -32.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2445
void ad_corpse_flayed3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_flayed3);
	// flayed + eaten
	game::self ().set (&qfields::mdl, qstr::progs_corpse_flay_mdl);
	game::self ().set (&qfields::frame, 2.0f);
	game::self ().set (&qfields::skin, 2.0f);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -64.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, -16.0f));
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3 (0.0f, 0.0f, -32.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// ad/ad_misc.qc:2456
void ad_corpse_flayed4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_corpse_flayed4);
	// flayed + broken leg
	game::self ().set (&qfields::mdl, qstr::progs_corpse_flay_mdl);
	game::self ().set (&qfields::frame, 1.0f);
	game::self ().set (&qfields::skin, 1.0f);
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_h_zombie_mdl);
	if (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f)
	{
		game::self ().set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -80.0f));
		game::self ().set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, -16.0f));
		game::self ().set (&qfields::ad_gib_ofs, glm::vec3 (0.0f, 0.0f, -32.0f));
	}
	qc::ad_misc_corpse_setup ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_misc[] = {
	// ad/ad_misc.qc:75
	{fnum::ad_misc_ebox_0, 0, fnum::ad_misc_ebox_0, ad_misc_ebox_0_act},

	// ad/ad_misc.qc:801
	{fnum::ad_s_splash1, 0, fnum::ad_s_splash2, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_s_splash2, 1, fnum::ad_s_splash3, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_s_splash3, 2, fnum::ad_s_splash4, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_s_splash4, 3, fnum::ad_s_splash5, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_s_splash5, 4, fnum::ad_s_splash6, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_s_splash6, 5, fnum::ad_misc_drip_reset, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},

	// ad/ad_misc.qc:1176
	{fnum::ad_misc_sparks_fade1, 0, fnum::ad_misc_sparks_fade2, ad_misc_sparks_fade1_act},
	{fnum::ad_misc_sparks_fade2, 0, fnum::ad_misc_sparks_fade3, ad_misc_sparks_fade2_act},
	{fnum::ad_misc_sparks_fade3, 0, fnum::ad_misc_sparks_fade4, ad_misc_sparks_fade3_act},
	{fnum::ad_misc_sparks_fade4, 0, fnum::ad_SUB_Remove, ad_misc_sparks_fade4_act},
};
// clang-format on
extern const game::FrameTable ad_misc_frames {frames_ad_misc, (int)Q_COUNTOF (frames_ad_misc)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
