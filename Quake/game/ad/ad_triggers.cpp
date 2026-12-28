// ad_triggers.cpp -- the game code of QuakeC's ad/ad_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_levelexit.h" // (VR_LevelExitFade)
#include "decls/ad_triggers.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_triggers.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int ad_dmgskill_x = 3233;
constexpr int ad_dmgskill_y = 3234;
constexpr int ad_dmgskill_z = 3235;
constexpr int oldorigin = 13;
constexpr int oldorigin_z = 15;
constexpr int velocity_y = 17;
constexpr int velocity_x = 16;
constexpr int velocity_z = 18;
constexpr int classname = 28;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int spawnflags = 89;
constexpr int targetname = 91;
constexpr int pos1 = 530;
constexpr int ideal_yaw = 85;
constexpr int ad_dest0 = 3052;
constexpr int dest1 = 505;
constexpr int ad_pos5 = 3081;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
constexpr int v_angle_z = 72;
constexpr int angles = 19;
constexpr int dest1_z = 507;
constexpr int ad_pos6 = 3084;
constexpr int ad_attack_finished = 3034;
constexpr int health = 48;
constexpr int weapon = 50;
constexpr int ad_angletarget = 3525;
constexpr int finalangle = 524;
constexpr int ad_oldgravity = 3100;
constexpr int gravity = 2784;
constexpr int ad_pain_finished = 3035;
constexpr int ad_fog_colour_x = 3156;
constexpr int ad_fog_colour_y = 3157;
constexpr int ad_fog_colour_z = 3158;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_trigger_check_body = 10847;
constexpr int ad_trigger_dmgsetup = 10848;
constexpr int ad_trigger_dmgquery = 10849;
constexpr int ad_trigger_setup_bubbles = 10850;
constexpr int ad_trigger_remove_bubble = 10851;
constexpr int ad_trigger_update_bubble = 10852;
constexpr int ad_trigger_spawn_bubbles = 10853;
constexpr int ad_trigger_multiple = 10854;
constexpr int ad_trigger_once = 10855;
constexpr int ad_trigger_secret = 10856;
constexpr int ad_trigger_teleport_sound = 10857;
constexpr int ad_trigger_teleport_use = 10858;
constexpr int ad_trigger_teleport_on = 10859;
constexpr int ad_trigger_teleport_off = 10860;
constexpr int ad_trigger_teleport_debug = 10861;
constexpr int ad_trigger_teleport_touch = 10862;
constexpr int ad_trigger_teleport_setup = 10863;
constexpr int ad_trigger_teleport = 10864;
constexpr int ad_trigger_changelevel_finish = 10865;
constexpr int ad_trigger_changelevel_fire = 10866;
constexpr int ad_trigger_changelevel_setup = 10867;
constexpr int ad_changelevel_touch = 10868;
constexpr int ad_trigger_changelevel = 10869;
constexpr int ad_trigger_setskill_fire = 10870;
constexpr int ad_trigger_setskill = 10871;
constexpr int ad_trigger_rune_fire = 10872;
constexpr int ad_trigger_rune = 10873;
constexpr int ad_trigger_push_fire = 10874;
constexpr int ad_trigger_push_touch = 10875;
constexpr int ad_trigger_push = 10876;
constexpr int ad_trigger_conveyor = 10877;
constexpr int ad_trigger_ladder_fire = 10878;
constexpr int ad_trigger_ladder = 10879;
constexpr int ad_player_fallspeed_reset = 10880;
constexpr int ad_player_fallspeed_setup = 10881;
constexpr int ad_trigger_fallspeed_fire = 10882;
constexpr int ad_trigger_fallspeed = 10883;
constexpr int ad_trigger_maxhp_fire = 10884;
constexpr int ad_trigger_maxhp = 10885;
constexpr int ad_trigger_gravity_exceptions = 10886;
constexpr int ad_trigger_gravity_fire = 10887;
constexpr int ad_trigger_gravity = 10888;
constexpr int ad_trigger_velocity_fire = 10889;
constexpr int ad_trigger_velocity_setup = 10890;
constexpr int ad_trigger_velocity = 10891;
constexpr int ad_trigger_takeartifact_fire = 10892;
constexpr int ad_trigger_takeartifact = 10893;
constexpr int ad_trigger_giveitem_fire = 10894;
constexpr int ad_trigger_giveitems = 10895;
constexpr int ad_trigger_fog_fire = 10896;
constexpr int ad_trigger_fog_waitforcontrol = 10897;
constexpr int ad_trigger_fog = 10898;
constexpr int ad_trigger_skyfog_fire = 10899;
constexpr int ad_trigger_skyfog_waitforcontrol = 10900;
constexpr int ad_trigger_skyfog = 10901;
constexpr int ad_trigger_monsternojump_fire = 10902;
constexpr int ad_trigger_monsternojump = 10903;
constexpr int ad_trigger_nomonjump = 10904;
constexpr int ad_trigger_monsterdrop_use = 10905;
constexpr int ad_trigger_monsterdrop = 10906;
constexpr int ad_trigger_monsterjump_fire = 10907;
constexpr int ad_trigger_monsterjump = 10908;
constexpr int ad_trigger_drolejump = 10909;
constexpr int ad_trigger_monsterturret_fire = 10910;
constexpr int ad_trigger_monsterturret = 10911;
constexpr int ad_trigger_hurt_fire = 10912;
constexpr int ad_trigger_hurt_on = 10913;
constexpr int ad_trigger_hurt = 10914;
constexpr int ad_trigger_heal_touch = 10915;
constexpr int ad_trigger_heal_on = 10916;
constexpr int ad_trigger_heal_reset = 10917;
constexpr int ad_trigger_heal = 10918;
constexpr int ad_trigger_tsound_touch = 10919;
constexpr int ad_trigger_tsound_on = 10920;
constexpr int ad_trigger_tsound_fade = 10921;
constexpr int ad_trigger_tsound_drain = 10922;
constexpr int ad_trigger_tsound_disable = 10923;
constexpr int ad_trigger_tsound_syncalpha = 10924;
constexpr int ad_trigger_touchsound = 10925;
constexpr int ad_trigger_void_touch = 10926;
constexpr int ad_trigger_void = 10927;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_TargetMovedirReturn = 9734;
constexpr int ad_entity_state_use = 9790;
constexpr int ad_Explode_Grenade = 10249;
constexpr int ad_trigger_bmodel_anytouch = 10829;
constexpr int ad_trigger_bmodel_off = 10834;
constexpr int ad_trigger_bmodel_disable = 10835;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_hum1_wav {56864}; // "ambience/hum1.wav"
constexpr game::StrImm ambience_liquid_drain_wav {68335}; // "ambience/liquid_drain.wav"
constexpr game::StrImm ambience_windfly_wav {56865}; // "ambience/windfly.wav"
constexpr game::StrImm cannot_find_target_nl {68292}; // "............... Cannot find target\n"
constexpr game::StrImm cl_upspeed {68299}; // "cl_upspeed"
constexpr game::StrImm dest {68291}; // ") Dest ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm entity {68323}; // "Entity ("
constexpr game::StrImm exited_the_level_nl {56531}; // " exited the level\n"
constexpr game::StrImm first_fog_blend_requires_worldspawn {68328}; // "..... First fog blend requires worldspawn setup\n"
constexpr game::StrImm first_fog_blend_requires_worldspawn_2 {68331}; // "........ First fog blend requires worldspawn setup\n"
constexpr game::StrImm fog_drgb {68329}; // "[FOG] DRGB ("
constexpr game::StrImm grav_old {68324}; // ") Grav Old ("
constexpr game::StrImm high_player_fall_speed_must_be {68320}; // "....... HIGH Player Fall Speed must be negative\n"
constexpr game::StrImm low_player_fall_speed_must_be {68319}; // "....... LOW Player Fall Speed must be negative\n"
constexpr game::StrImm maps_ad_tears_bsp {68297}; // "maps/ad_tears.bsp"
constexpr game::StrImm misc_bubble {68288}; // "misc_bubble"
constexpr game::StrImm misc_outwater_wav {56564}; // "misc/outwater.wav"
constexpr game::StrImm missing_density_colour_on_worldspawn_nl {68327}; // "..... Missing density + colour on worldspawn!\n"
constexpr game::StrImm missing_density_on_worldspawn_nl {68330}; // "........ Missing density on worldspawn!\n"
constexpr game::StrImm missing_target_nl {68294}; // "............... Missing target\n"
constexpr game::StrImm monster_drole {57104}; // "monster_drole"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm new_ {68290}; // ") New ("
constexpr game::StrImm new__2 {68325}; // ") = New ("
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nl_nl_nl_nl_nl {68322}; // "\n\n\n\n\n"
constexpr game::StrImm no_client_for_centerprint {68326}; // ".......... No client for centerprint!"
constexpr game::StrImm no_runes_setup_nl {68298}; // "........... No runes setup!\n"
constexpr game::StrImm noexit {51095}; // "noexit"
constexpr game::StrImm org {68289}; // "Org ("
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_fall_speed_high_must_be {68321}; // "....... Player Fall Speed HIGH must be less than LOW\n"
constexpr game::StrImm player_inh2o_wav {56566}; // "player/inh2o.wav"
constexpr game::StrImm player_inlava_wav {56565}; // "player/inlava.wav"
constexpr game::StrImm player_ladmetal1_wav {68300}; // "player/ladmetal1.wav"
constexpr game::StrImm player_ladmetal2_wav {68301}; // "player/ladmetal2.wav"
constexpr game::StrImm player_ladmetal3_wav {68302}; // "player/ladmetal3.wav"
constexpr game::StrImm player_ladmetal4_wav {68303}; // "player/ladmetal4.wav"
constexpr game::StrImm player_ladrope1_wav {68308}; // "player/ladrope1.wav"
constexpr game::StrImm player_ladrope2_wav {68309}; // "player/ladrope2.wav"
constexpr game::StrImm player_ladrope3_wav {68310}; // "player/ladrope3.wav"
constexpr game::StrImm player_ladrope4_wav {68311}; // "player/ladrope4.wav"
constexpr game::StrImm player_ladwood1_wav {68304}; // "player/ladwood1.wav"
constexpr game::StrImm player_ladwood2_wav {68305}; // "player/ladwood2.wav"
constexpr game::StrImm player_ladwood3_wav {68306}; // "player/ladwood3.wav"
constexpr game::StrImm player_ladwood4_wav {68307}; // "player/ladwood4.wav"
constexpr game::StrImm player_slimbrn2_wav {56567}; // "player/slimbrn2.wav"
constexpr game::StrImm progs_s_bubble_blue1_spr {67469}; // "progs/s_bubble_blue1.spr"
constexpr game::StrImm progs_s_bubble_blue2_spr {68286}; // "progs/s_bubble_blue2.spr"
constexpr game::StrImm progs_s_bubble_brnd1_spr {68276}; // "progs/s_bubble_brnd1.spr"
constexpr game::StrImm progs_s_bubble_brnd2_spr {68278}; // "progs/s_bubble_brnd2.spr"
constexpr game::StrImm progs_s_bubble_brnl1_spr {68280}; // "progs/s_bubble_brnl1.spr"
constexpr game::StrImm progs_s_bubble_brnl2_spr {68283}; // "progs/s_bubble_brnl2.spr"
constexpr game::StrImm progs_s_bubble_grey_spr {68275}; // "progs/s_bubble_grey.spr"
constexpr game::StrImm progs_s_bubble_grn1_spr {68277}; // "progs/s_bubble_grn1.spr"
constexpr game::StrImm progs_s_bubble_grn2_spr {68284}; // "progs/s_bubble_grn2.spr"
constexpr game::StrImm progs_s_bubble_pinkyel_spr {68279}; // "progs/s_bubble_pinkyel.spr"
constexpr game::StrImm progs_s_bubble_purp1_spr {68281}; // "progs/s_bubble_purp1.spr"
constexpr game::StrImm progs_s_bubble_purp2_spr {68282}; // "progs/s_bubble_purp2.spr"
constexpr game::StrImm progs_s_bubble_red1_spr {67470}; // "progs/s_bubble_red1.spr"
constexpr game::StrImm progs_s_bubble_red2_spr {68287}; // "progs/s_bubble_red2.spr"
constexpr game::StrImm progs_s_bubble_yellow_spr {68285}; // "progs/s_bubble_yellow.spr"
constexpr game::StrImm resetting_client_inventory_nl {68296}; // "........... Resetting client inventory!\n"
constexpr game::StrImm rp_lp {67234}; // ")("
constexpr game::StrImm skyfog_density {68332}; // "[SKYFOG] Density ("
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm sv_gravity {51111}; // "sv_gravity"
constexpr game::StrImm the_healing_pool_has_expired {68334}; // "The Healing Pool has expired!"
constexpr game::StrImm wrong_entity {68293}; // "............... Wrong Entity ("
constexpr game::StrImm you_feel_the_effects_of_the {68333}; // "You feel the effects of the healing pool"
constexpr game::StrImm you_found_a_secret_area {56848}; // "You found a secret area!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_triggers.qc:57
float ad_trigger_check_body (Ent ad_body_ent, float ad_body_death)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_check_body);
	if ((float)((int)E (ad_body_ent)->flags & (int)qk::FL_MONSTER) && (E (ad_body_ent)->deadflag == qk::DEAD_DEAD))
	{
		ad_body_ent.set (&qfields::deadflag, ad_body_death);
		ad_body_ent.set (&qfields::ad_touchedvoid, 1.0f);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_triggers.qc:70
void ad_trigger_dmgsetup (Ent self, float ad_dmgdef)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_dmgsetup);
	if (self->dmg < 0.0f)
	{
		self.set (&qfields::dmg, 0.0f);
	}
	else if (self->dmg == 0.0f)
	{
		self.set (&qfields::dmg, ad_dmgdef);
	}
	// Skill 0
	if (self->ad_dmgskill.x < 0.0f)
	{
		QSETF (self, fld::ad_dmgskill_x, 510392, 0.0f);
	}
	// Skill 1
	if (self->ad_dmgskill.y < 0.0f)
	{
		QSETF (self, fld::ad_dmgskill_y, 510397, 0.0f);
	}
	// Skill 2+3
	if (self->ad_dmgskill.z < 0.0f)
	{
		QSETF (self, fld::ad_dmgskill_z, 510402, 0.0f);
	}
	if (qc::ad_CheckZeroVector (self->ad_dmgskill) != 0.0f)
	{
		float t0 = self->dmg;
		QSETF (self, fld::ad_dmgskill_z, 510409, t0);
		QSETF (self, fld::ad_dmgskill_y, 510411, t0);
		QSETF (self, fld::ad_dmgskill_x, 510413, t0);
	}
}

// ad/ad_triggers.qc:88
float ad_trigger_dmgquery (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_dmgquery);
	if (G->ad_skill == qk::ad_SKILL_EASY)
	{
		return self->ad_dmgskill.x;
	}
	if (G->ad_skill == qk::ad_SKILL_NORMAL)
	{
		return self->ad_dmgskill.y;
	}
	return self->ad_dmgskill.z;
}

// ad/ad_triggers.qc:100
void ad_trigger_setup_bubbles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_setup_bubbles);
	switch (qcpp_case (self->style))
	{
		case 1:
			self.set (&qfields::mdl, qstr::progs_s_bubble_grey_spr);
			break;
		case 2:
			self.set (&qfields::mdl, qstr::progs_s_bubble_brnd1_spr);
			break;
		case 4:
			self.set (&qfields::mdl, qstr::progs_s_bubble_grn1_spr);
			break;
		case 5:
			self.set (&qfields::mdl, qstr::progs_s_bubble_red1_spr);
			break;
		case 6:
			self.set (&qfields::mdl, qstr::progs_s_bubble_brnd2_spr);
			break;
		case 7:
			self.set (&qfields::mdl, qstr::progs_s_bubble_pinkyel_spr);
			break;
		case 8:
			self.set (&qfields::mdl, qstr::progs_s_bubble_brnl1_spr);
			break;
		case 9:
			self.set (&qfields::mdl, qstr::progs_s_bubble_purp1_spr);
			break;
		case 10:
			self.set (&qfields::mdl, qstr::progs_s_bubble_purp2_spr);
			break;
		case 11:
			self.set (&qfields::mdl, qstr::progs_s_bubble_brnl2_spr);
			break;
		case 12:
			self.set (&qfields::mdl, qstr::progs_s_bubble_grn2_spr);
			break;
		case 13:
			self.set (&qfields::mdl, qstr::progs_s_bubble_yellow_spr);
			break;
		case 14:
			self.set (&qfields::mdl, qstr::progs_s_bubble_blue2_spr);
			break;
		case 15:
			self.set (&qfields::mdl, qstr::progs_s_bubble_red2_spr);
			break;
		default:
			self.set (&qfields::mdl, qstr::progs_s_bubble_blue1_spr);
			break;
	}
	bi::precache_model (self->mdl);
	// Reset counters
	self.set (&qfields::ad_bubble_count, 0.0f);
	self.set (&qfields::waitmin, 0.0f);
	// max active bubbles
	if (!QI (self->count))
	{
		self.set (&qfields::count, 5.0f);
	}
	if (!QI (self->height))
	{
		self.set (&qfields::height, self->size.z);
	}
	// min top of volume
	if (self->height < 64.0f)
	{
		self.set (&qfields::height, 64.0f);
	}
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
	QSETF (self, fld::oldorigin_z, 510537, self->mins.z);
	self.set (&qfields::t_width, self->size.x / 2.0f);
	self.set (&qfields::t_length, self->size.y / 2.0f);
	if (self->yaw_speed <= 0.0f)
	{
		self.set (&qfields::yaw_speed, 0.5f);
	}
}

// ad/ad_triggers.qc:136
void ad_trigger_remove_bubble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_remove_bubble);
	// Touching self, do nothing
	if (G->other == self->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	if (E (self->owner)->ad_bubble_count > 0.0f)
	{
		self->owner.set (&qfields::ad_bubble_count, E (self->owner)->ad_bubble_count - 1.0f);
	}
	bi::remove (self);
}

// ad/ad_triggers.qc:148
void ad_trigger_update_bubble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_update_bubble);
	float t0;
	int t1;
	self.set (&qfields::lefty, qbi::fabs (self->origin.z - E (self->owner)->oldorigin.z));
	if (self->lefty > E (self->owner)->height)
	{
		qc::ad_trigger_remove_bubble (self);
		return;
	}
	QSETF (self, fld::velocity_y, 510590, 0.0f);
	QSETF (self, fld::velocity_x, 510592, 0.0f);
	if (qbi::random () < 0.5f)
	{
		t0 = self->velocity.x;
		t1 = QI (qc::ad_crandom () * 4.0f);
		QSETF (self, fld::velocity_x, 510601, t0 + QF (t1));
	}
	else
	{
		t0 = self->velocity.y;
		t1 = QI (qc::ad_crandom () * 4.0f);
		QSETF (self, fld::velocity_y, 510608, t0 + QF (t1));
	}
	QSETF (self, fld::velocity_z, 510613, self->velocity.z + qbi::random ());
	self.set (&qfields::nextthink, (G->time + 0.5f) + (qbi::random () * 0.5f));
	if (self->count < 15.0f)
	{
		self.set (&qfields::count, self->count + 1.0f);
		return;
	}
	qc::ad_trigger_remove_bubble (self);
}

// ad/ad_triggers.qc:172
void ad_trigger_spawn_bubbles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_spawn_bubbles);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_TRIG_SPAWNBUBBLES)))
	{
		return;
	}
	if (self->ad_bubble_count < self->count)
	{
		self.set (&qfields::ad_bubble_count, self->ad_bubble_count + 1.0f);
		int ad_bubble = bi::spawn ().ofs ();
		Ent (ad_bubble).set (&qfields::owner, self);
		Ent (ad_bubble).set (&qfields::classname, qstr::misc_bubble);
		Ent (ad_bubble).set (&qfields::ad_classtype, qk::ad_CT_BUBBLE);
		Ent (ad_bubble).set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
		Ent (ad_bubble).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		Ent (ad_bubble).set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setmodel (Ent (ad_bubble), self->mdl);
		// Light/dark colours
		Ent (ad_bubble).set (&qfields::frame, qbi::rint (qbi::random () * 3.0f));
		bi::setsize (Ent (ad_bubble), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		float t0 = self->oldorigin.x;
		float t90 = qc::ad_crandom ();
		QSETF (ad_bubble, fld::origin_x, 510679, t0 + (t90 * self->t_width));
		t0 = self->oldorigin.y;
		float t91 = qc::ad_crandom ();
		QSETF (ad_bubble, fld::origin_y, 510686, t0 + (t91 * self->t_length));
		QSETF (ad_bubble, fld::origin_z, 510689, self->oldorigin.z);
		bi::setorigin (Ent (ad_bubble), E (ad_bubble)->origin);
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 5.0f, 1.0f));
		QSETV3 (ad_bubble, fld::velocity_x, 510698, QV (OFS_RETURN));
		QSETF (ad_bubble, fld::velocity_z, 510703, 10.0f + (qbi::random () * 15.0f));
		Ent (ad_bubble).set (&qfields::count, qbi::rint (qbi::random () * 4.0f));
		Ent (ad_bubble).set (&qfields::nextthink, (G->time + 0.5f) + (qbi::random () * 0.5f));
		Ent (ad_bubble).set (&qfields::think, game::Fn (fnum::ad_trigger_update_bubble));
		Ent (ad_bubble).set (&qfields::touch, game::Fn (fnum::ad_trigger_remove_bubble));
	}
	self.set (&qfields::think, game::Fn (fnum::ad_trigger_spawn_bubbles));
	self.set (&qfields::nextthink, (G->time + self->yaw_speed) + (qbi::random () * self->yaw_speed));
}

// ad/ad_triggers.qc:234
void ad_trigger_multiple ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_multiple);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	// Check mod version correct
	if (qc::ad_check_bmodel_modver (game::self ()) != 0.0f)
	{
		return;
	}
	// Precache any sounds
	qc::ad_trigger_bmodel_sounds (game::self ());
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGMULTI);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 0.200000003f);
	}
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:276
void ad_trigger_once ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_once);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	// Check mod version correct
	if (qc::ad_check_bmodel_modver (game::self ()) != 0.0f)
	{
		return;
	}
	// Precache any sounds
	qc::ad_trigger_bmodel_sounds (game::self ());
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGONCE);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	game::self ().set (&qfields::wait, -1.0f);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_INVIEW) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_ENT_STARTOFF));
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	}
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:320
void ad_trigger_secret ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_secret);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	if (E (G->self)->sounds == 0.0f)
	{
		game::self ().set (&qfields::sounds, 1.0f);
	}
	// Precache any sounds
	qc::ad_trigger_bmodel_sounds (game::self ());
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGSECRET);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	// Trigger ONCE
	game::self ().set (&qfields::wait, -1.0f);
	// Save XYZ location
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 510814, QV (OFS_RETURN));
	// Add 1 secret
	game::self ().set (&qfields::count, 1.0f);
	G->total_secrets = G->total_secrets + E (G->self)->count;
	if (QCPP_SNOT (E (G->self)->message))
	{
		game::self ().set (&qfields::message, qstr::you_found_a_secret_area);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_SECRETNOMSG) != 0.0f)
	{
		game::self ().set (&qfields::message, qstr::empty);
	}
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:383
void ad_trigger_teleport_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_teleport_sound);
	if (!self->owner)
	{
		qc::sound (self, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
		return;
	}
	if (E (self->owner)->ad_attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_trigger_teleport_sound));
	if (E (self->owner)->ad_estate != self->ad_estate)
	{
		self.set (&qfields::ad_estate, E (self->owner)->ad_estate);
		if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			qc::sound (self, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
			self.set (&qfields::ad_fly_sound, qk::ad_LARGE_TIMER);
		}
		else
		{
			self.set (&qfields::ad_fly_sound, 0.0f);
		}
	}
	if (self->ad_fly_sound < G->time)
	{
		self.set (&qfields::ad_fly_sound, G->time + E (self->owner)->waitmin);
		qc::sound (self, qk::CHAN_VOICE, Str (QI (E (self->owner)->noise.bits ())), E (self->owner)->volume, qk::ATTN_STATIC);
	}
}

// ad/ad_triggers.qc:438
void ad_trigger_teleport_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_teleport_use);
	if (E (G->other)->ad_teledest > 0.0f)
	{
		int ad_teledest_ent = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
		while (frame.turn () && ad_teledest_ent)
		{
			if (E (ad_teledest_ent)->ad_teledest == E (G->other)->ad_teledest)
			{
				game::self ().set (&qfields::goalentity, Ent (ad_teledest_ent));
				ad_teledest_ent = G->world.ofs ();
				continue;
			}
			ad_teledest_ent = bi::find (Ent (ad_teledest_ent), fld::targetname, E (G->self)->target).ofs ();
		}
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - qk::ad_ENT_STARTOFF);
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_DISABLE) != 0.0f)
	{
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_OFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
	}
	G->force_retouch = 2.0f;
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_triggers.qc:478
void ad_trigger_teleport_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_teleport_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_ON);
}

// ad/ad_triggers.qc:487
void ad_trigger_teleport_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_teleport_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_triggers.qc:494
void ad_trigger_teleport_debug (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_teleport_debug);
	// Entity state blocked
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// Check for debug mode
	if (self->ad_debuglvl < 1.0f)
	{
		return;
	}
	// Always need target
	if (!self->goalentity)
	{
		return;
	}
	// Alpha set already
	if (self->alpha != 0.0f)
	{
		return;
	}
	self.set (&qfields::alpha, self->ad_waitmin3);
	bi::setmodel (self, self->mdl);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	if (E (self->goalentity)->ad_bsporigin != 0.0f)
	{
		self->goalentity.set (&qfields::alpha, self->ad_waitmin3);
		bi::setmodel (self->goalentity, E (self->goalentity)->mdl);
		bi::setsize (self->goalentity, E (self->goalentity)->ad_bbmins, E (self->goalentity)->ad_bbmaxs);
	}
}

// ad/ad_triggers.qc:515
void ad_trigger_teleport_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_teleport_touch);
	// Entity off/disabled?
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// Trigger once?
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// Waiting for trigger?
	if (E (G->self)->state == qk::ad_STATE_OFF)
	{
		return;
	}
	// Always need target
	if (!E (G->self)->goalentity)
	{
		return;
	}
	float t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TELEPLAYER);
	if (t0 && (t0 != 0.0f) && !(float)((int)E (G->other)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	if ((E (G->other)->health < 1.0f) || (E (G->other)->solid != qk::SOLID_SLIDEBOX))
	{
		if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TELEPROJECTILE)))
		{
			return;
		}
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->self)->movedir)))
	{
		if (!QI (E (G->other)->health))
		{
			bi::vectoangles (E (G->other)->velocity);
			QSETV3 (G->self, fld::pos1, 511051, QV (OFS_RETURN));
		}
		else
		{
			game::self ().set (&qfields::pos1, E (G->other)->angles);
		}
		bi::makevectors (E (G->self)->pos1);
		QSETF (G->self, fld::ideal_yaw, 511061, qdot (E (G->self)->movedir, G->v_forward));
		if (E (G->self)->ideal_yaw < 0.0f)
		{
			return;
		}
	}
	if (QI (QCPP_SNE (E (E (G->self)->goalentity)->target, qstr::empty)))
	{
		// Fire all targets
		qc::ad_trigger_strs (Str (QI (E (E (G->self)->goalentity)->target.bits ())), G->other);
		// only work once
		if (E (G->self)->ad_wait2 < 0.0f)
		{
			Ent (E (G->self)->goalentity).set (&qfields::target, qstr::empty);
		}
	}
	qc::ad_SUB_UseTargets ();
	game::self ().set (&qfields::pos1, E (G->other)->origin);
	if (E (E (G->self)->goalentity)->ad_bsporigin != 0.0f)
	{
		game::self ().set (&qfields::pos2, E (E (G->self)->goalentity)->oldorigin);
	}
	else
	{
		game::self ().set (&qfields::pos2, E (E (G->self)->goalentity)->origin);
	}
	QSETV (OFS_RETURN, qc::ad_vectormod (E (G->other)->angles));
	QSETV3 (G->self, fld::ad_dest0, 511100, QV (OFS_RETURN));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TELEINSTANT) != 0.0f)
	{
		if (!QI (qc::ad_CheckZeroVector (E (E (G->self)->goalentity)->mangle)))
		{
			t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
			float t1 = t0 != 0.0f;
			if (!QI (t1))
			{
				t1 = (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER);
			}
			if (t0 || t1)
			{
				game::self ().set (&qfields::ad_pos4, E (G->self)->oldorigin - E (G->self)->pos1);
				QSETV (OFS_RETURN, qc::ad_vectormod (E (E (G->self)->goalentity)->mangle));
				QSETV3 (G->self, fld::dest1, 511127, QV (OFS_RETURN));
				QSETV (OFS_RETURN, qc::ad_mathlib_vectorotateZ (E (G->self)->ad_pos4, E (G->self)->dest1.y));
				QSETV3 (G->self, fld::ad_pos5, 511132, QV (OFS_RETURN));
				game::self ().set (&qfields::pos2, E (G->self)->pos2 - E (G->self)->ad_pos5);
				F (OFS_RETURN) = qc::ad_anglemod (E (G->other)->angles.y + E (G->self)->dest1.y);
				QSETF (G->other, fld::angles_y, 511143, F (OFS_RETURN));
				bi::makevectors (E (G->other)->angles);
				game::self ().set (&qfields::t_length, qbi::vlen (E (G->other)->velocity));
				QSETV3 (G->other, fld::velocity_x, 511153, G->v_forward * E (G->self)->t_length);
				if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
				{
					// turn this way immediately
					G->other.set (&qfields::fixangle, 1.0f);
					// Special state for engine
					G->other.set (&qfields::teleport_time, G->time + 0.699999988f);
					QSETF (G->other, fld::v_angle_y, 511165, E (G->other)->angles.y);
					// Stop any camera twisting
					QSETF (G->other, fld::v_angle_z, 511167, 0.0f);
					// sync model/cam angles
					G->other.set (&qfields::angles, E (G->other)->v_angle);
				}
			}
			else
			{
				game::self ().set (&qfields::ad_pos4, E (G->self)->oldorigin - E (G->self)->pos1);
				QSETV (OFS_RETURN, qc::ad_vectormod (E (E (G->self)->goalentity)->mangle));
				QSETV3 (G->self, fld::dest1, 511181, QV (OFS_RETURN));
				QSETF (G->self, fld::dest1_z, 511183, 0.0f);
				QSETV (OFS_RETURN, qc::ad_mathlib_vectorotateZ (E (G->self)->ad_pos4, E (G->self)->dest1.y));
				QSETV3 (G->self, fld::ad_pos5, 511188, QV (OFS_RETURN));
				QSETV (OFS_RETURN, qc::ad_mathlib_vectorotateY (E (G->self)->ad_pos5, E (G->self)->dest1.x));
				QSETV3 (G->self, fld::ad_pos6, 511193, QV (OFS_RETURN));
				game::self ().set (&qfields::pos2, E (G->self)->pos2 - E (G->self)->ad_pos6);
				if (E (G->self)->ad_telefixangle != 0.0f)
				{
					G->other.set (&qfields::angles, E (G->self)->dest1);
				}
				else
				{
					QSETV (OFS_RETURN, qc::ad_vectormod (E (G->other)->angles + E (G->self)->dest1));
					QSETV3 (G->other, fld::angles, 511211, QV (OFS_RETURN));
				}
				game::self ().set (&qfields::ad_pos5, E (G->other)->angles);
				if (E (G->self)->dest1.x == 0.0f)
				{
					QSETF (G->self, fld::ad_pos5, 511221, 0.0f - E (G->self)->ad_pos5.x);
				}
				bi::makevectors (E (G->self)->ad_pos5);
				game::self ().set (&qfields::t_length, qbi::vlen (E (G->other)->velocity));
				QSETV3 (G->other, fld::velocity_x, 511231, G->v_forward * E (G->self)->t_length);
			}
		}
		else
		{
			game::self ().set (&qfields::ad_pos4, E (G->self)->oldorigin - E (G->self)->pos1);
			game::self ().set (&qfields::pos2, E (G->self)->pos2 - E (G->self)->ad_pos4);
		}
	}
	else
	{
		QSETV (OFS_RETURN, qc::ad_vectormod (E (E (G->self)->goalentity)->mangle));
		QSETV3 (G->other, fld::angles, 511248, QV (OFS_RETURN));
		bi::makevectors (E (G->other)->angles);
		if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			// turn this way immediately
			G->other.set (&qfields::fixangle, 1.0f);
			// Special state for engine
			G->other.set (&qfields::teleport_time, G->time + 0.699999988f);
			QSETV3 (G->other, fld::velocity_x, 511263, G->v_forward * E (G->self)->speed);
		}
		else
		{
			if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) && (qbi::vlen (E (G->other)->velocity) != 0.0f))
			{
				QSETV3 (G->other, fld::velocity_x, 511277, G->v_forward * E (G->self)->speed);
			}
			else if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TELEPROJECTILE) != 0.0f)
			{
				game::self ().set (&qfields::pos2, E (G->self)->pos2 - E (E (G->self)->goalentity)->view_ofs);
				if (!QI (qc::ad_CheckZeroVector (E (E (G->self)->goalentity)->movedir)))
				{
					QSETV3 (G->other, fld::velocity_x, 511299, E (E (G->self)->goalentity)->movedir * E (G->self)->speed);
				}
				else
				{
					QSETV3 (G->other, fld::velocity_x, 511304, G->v_forward * E (G->self)->speed);
				}
				if (E (E (G->self)->goalentity)->mangle.x == 90.0f || E (E (G->self)->goalentity)->mangle.x == 270.0f)
				{
					QSETF (G->other, fld::angles, 511317, 0.0f - E (G->other)->angles.x);
				}
			}
			else if (!QI (E (G->other)->health))
			{
				QSETV3 (G->other,
				        fld::velocity_x,
				        511327,
				        (G->v_forward * E (G->other)->velocity.x) + (G->v_forward * E (G->other)->velocity.y));
			}
		}
	}
	if (E (G->self)->ad_debuglvl > 0.0f)
	{
		qc::ad_trigger_teleport_debug (game::self ());
		if (E (G->self)->ad_debuglvl == 1.0f)
		{
			qc::ad_spawn_marker (E (G->self)->pos1, qk::ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker (E (G->self)->pos2, qk::ad_SPNMARK_BLUE);
		}
		else if (E (G->self)->ad_debuglvl >= 2.0f)
		{
			bi::makevectors (E (G->self)->ad_dest0);
			game::self ().set (&qfields::ad_pos5, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward) * 32.0f);
			qc::ad_spawn_arrow (E (G->self)->pos1 + E (G->self)->ad_pos5, E (G->self)->ad_dest0, qk::ad_SPNMARK_YELLOW);
			bi::vectoangles (E (G->other)->velocity);
			QSETV3 (G->self, fld::ad_pos6, 511361, QV (OFS_RETURN));
			qc::ad_spawn_arrow (E (G->self)->pos2, E (G->self)->ad_pos6, qk::ad_SPNMARK_YELLOW);
		}
		if (E (G->self)->ad_debuglvl > 2.0f)
		{
			game::dprint (qstr::org,
			              E (G->self)->ad_dest0,
			              qstr::new_,
			              E (G->other)->angles,
			              qstr::dest,
			              E (E (G->self)->goalentity)->mangle,
			              qstr::nl);
		}
	}
	t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TELEPROJECTILE);
	if (t0 && (t0 != 0.0f) && !E (G->other)->health)
	{
		G->other.set (&qfields::owner, G->self);
		if ((E (G->other)->ad_classgroup == qk::ad_CG_PROJROCKETS) && !E (G->self)->ad_no_trackondeath)
		{
			G->other.set (&qfields::ad_no_trackondeath, qk::ad_NEGATIVE);
		}
	}
	bi::makevectors (E (G->other)->angles);
	game::self ().set (&qfields::ad_pos3, E (G->self)->pos2 + (32.0f * G->v_forward));
	if (!(float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_NOTELESOUNDFX) && (E (G->self)->ad_telefxtimer < G->time))
	{
		game::self ().set (&qfields::ad_telefxtimer, G->time + E (G->self)->ad_waitmin2);
		qc::ad_spawn_tfog (E (G->self)->pos1);
		qc::ad_spawn_tfog (E (G->self)->ad_pos3);
	}
	qc::ad_spawn_tdeath (E (G->self)->pos2, G->other);
	QSETV3 (G->other, fld::origin_x, 511437, E (G->self)->pos2);
	bi::setorigin (G->other, E (G->other)->origin);
	G->other.set (&qfields::flags, E (G->other)->flags - (float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND));
	float t90 = qc::ad_trigger_dmgquery (game::self ());
	game::self ().set (&qfields::dmg, t90);
	if (E (G->self)->dmg > 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
	}
	if (E (G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (E (G->self)->ad_estate_off);
	}
}

// ad/ad_triggers.qc:819
void ad_trigger_teleport_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_teleport_setup);
	self.set (&qfields::goalentity, bi::find (G->world, fld::targetname, self->target));
	if (!self->goalentity)
	{
		bi::dprint (qstr::cannot_find_target_nl);
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (self);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_TELEINSTANT) != 0.0f)
	{
		if (E (self->goalentity)->ad_classtype != qk::ad_CT_MISCTELINSTANT)
		{
			game::dprint (qstr::wrong_entity, E (self->goalentity)->classname, qstr::nl);
			qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		}
	}
	else if (E (self->goalentity)->ad_classtype != qk::ad_CT_MISCTELEPORT)
	{
		game::dprint (qstr::wrong_entity, E (self->goalentity)->classname, qstr::nl);
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
	}
	qc::ad_trigger_teleport_debug (self);
}

// ad/ad_triggers.qc:853
void ad_trigger_teleport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_teleport);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGTELEPORT);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 511530, QV (OFS_RETURN));
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_hum1_wav);
	}
	bi::precache_sound (E (G->self)->noise);
	qc::ad_trigger_bmodel_volume (game::self (), 0.5f);
	if (QCPP_SEQ (E (G->self)->target, qstr::empty))
	{
		bi::dprint (qstr::missing_target_nl);
		qc::ad_spawn_marker (E (G->self)->oldorigin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) |
	                           (int)qk::ad_TRIG_NODAMAGE));
	if (E (G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 300.0f);
	}
	if (E (G->self)->ad_waitmin2 <= 0.0f)
	{
		game::self ().set (&qfields::ad_waitmin2, 0.200000003f);
	}
	if (E (G->self)->ad_waitmin3 <= 0.0f)
	{
		game::self ().set (&qfields::ad_waitmin3, 0.75f);
	}
	if (E (G->self)->ad_wait2 <= 0.0f)
	{
		game::self ().set (&qfields::ad_wait2, -1.0f);
	}
	if (E (G->self)->waitmin <= 0.100000001f)
	{
		game::self ().set (&qfields::waitmin, 3.62199998f);
	}
	qc::ad_trigger_dmgsetup (game::self (), 0.0f);
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_teleport_touch));
	game::self ().set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_trigger_teleport_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_trigger_teleport_off));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_teleport_use));
	game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TELEALWAYSON) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
	}
	else if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		QCALLD (E (G->self)->ad_estate_off);
	}
	else
	{
		QCALLD (E (G->self)->ad_estate_on);
	}
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TELESILENT)))
	{
		game::self ().set (&qfields::ad_attachment, bi::spawn ());
		Ent (E (G->self)->ad_attachment).set (&qfields::owner, G->self);
		Ent (E (G->self)->ad_attachment).set (&qfields::ad_estate, -1.0f);
		Ent (E (G->self)->ad_attachment).set (&qfields::movetype, qk::MOVETYPE_NONE);
		Ent (E (G->self)->ad_attachment).set (&qfields::solid, qk::SOLID_NOT);
		bi::setorigin (E (G->self)->ad_attachment, E (G->self)->oldorigin);
		Ent (E (G->self)->ad_attachment).set (&qfields::nextthink, G->time + 1.0f);
		Ent (E (G->self)->ad_attachment).set (&qfields::think, game::Fn (fnum::ad_trigger_teleport_sound));
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_trigger_teleport_setup));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_triggers.qc:951
void ad_trigger_changelevel_finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_changelevel_finish);
	G->ad_intermission_running = 1.0f;
	if (G->deathmatch != 0.0f)
	{
		G->ad_intermission_exittime = G->time + 5.0f;
	}
	else
	{
		G->ad_intermission_exittime = G->time + 2.0f;
		// Update CD track
	}
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	// Update stats, total kills etc
	qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
	// Update twice?
	qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
	// Setup intermission camera(s)
	qc::ad_StartIntermissionCamera ();
	// Start intermission (lock movement)
	qc::WriteByte (to::everyone (), qk::SVC_INTERMISSION);
}

// ad/ad_triggers.qc:967
void ad_trigger_changelevel_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_changelevel_fire);
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI ((float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (E (G->self)->ad_bmodel_act)->health < 1.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	qc::ad_ResetPowerSystem (Ent (QI (E (G->self)->ad_bmodel_act.bits ())), 0.0f, 0.0f);
	qc::ad_ResetDebuffSystem (Ent (QI (E (G->self)->ad_bmodel_act.bits ())));
	if (!QI (qc::ad_CheckZeroVector (E (G->self)->ad_mapvar_update)))
	{
		qc::ad_mapvar_range (E (G->self)->ad_mapvar_update);
	}
	qc::ad_rnd_ResetRandomSeed (game::self (), qk::ad_RND_NORESETCHLVL);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_CMAPRESETINV) != 0.0f)
	{
		bi::dprint (qstr::resetting_client_inventory_nl);
		Ent (E (G->self)->ad_bmodel_act).set (&qfields::health, qk::ad_HEAL_PLAYMAX);
		float t0 = E (G->self)->ad_bmodel_act.bits ();
		Ent (E (G->self)->ad_bmodel_act).set (&qfields::armorvalue, 0.0f);
		Ent (QI (t0)).set (&qfields::armortype, 0.0f);
		Ent (E (G->self)->ad_bmodel_act).set (&qfields::ammo_shells, qk::ad_DEF_SHELLS);
		t0 = E (G->self)->ad_bmodel_act.bits ();
		int t1 = E (G->self)->ad_bmodel_act.ofs ();
		Ent (E (G->self)->ad_bmodel_act).set (&qfields::ammo_cells, 0.0f);
		Ent (t1).set (&qfields::ammo_rockets, 0.0f);
		Ent (QI (t0)).set (&qfields::ammo_nails, 0.0f);
		// self.ad_bmodel_act.items = ad_IT_SHOTGUN | ad_IT_AXE;
		Ent (E (G->self)->ad_bmodel_act).set (&qfields::items, 4097.0f);
		Ent (E (G->self)->ad_bmodel_act).set (&qfields::ad_moditems, 0.0f);
		QSETF (E (G->self)->ad_bmodel_act, fld::weapon, 511740, qk::IT_SHOTGUN);
	}
	if ((bi::cvar (qstr::noexit) == 1.0f) || ((bi::cvar (qstr::noexit) == 2.0f) && QCPP_SNE (G->mapname, qstr::start)))
	{
		qc::ad_T_Damage (Ent (QI (E (G->self)->ad_bmodel_act.bits ())), G->self, G->self, qk::ad_MEGADEATH, qk::ad_NOARMOR);
		return;
	}
	if (G->coop || G->deathmatch)
	{
		bi::bprint (E (E (G->self)->ad_bmodel_act)->netname);
		bi::bprint (qstr::exited_the_level_nl);
	}
	if ((E (G->self)->ad_startspawn2 < 1.0f) && (E (G->self)->ad_startspawn2 > 7.0f))
	{
		game::self ().set (&qfields::ad_startspawn2, 0.0f);
	}
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT1, qbi::floor ((float)((int)E (G->self)->ad_startspawn2 & (int)1.0f)));
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT2,
	                          qbi::floor ((float)((int)E (G->self)->ad_startspawn2 & (int)2.0f) / 2.0f));
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT3,
	                          qbi::floor ((float)((int)E (G->self)->ad_startspawn2 & (int)4.0f) / 4.0f));
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_ad_tears_bsp))
	{
		game::self ().set (&qfields::map, qstr::start);
	}
	if (E (G->self)->map.id ())
	{
		G->ad_nextmap = E (G->self)->map;
	}
	qc::ad_SUB_UseTargets ();
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_CMAPNOPAUSE) && (G->deathmatch == 0.0f))
	{
		qc::ad_GotoNextMap ();
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_trigger_changelevel_finish));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f + VR_LevelExitFade ()); // (the view covered first)
}

// ad/ad_triggers.qc:1034
void ad_trigger_changelevel_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_changelevel_setup);
	if (QCPP_SNOT (self->map))
	{
		self.set (&qfields::map, G->mapname);
	}
}

// ad/ad_triggers.qc:1042
void ad_changelevel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_changelevel_touch);
	qc::ad_trigger_changelevel_fire ();
}

// ad/ad_triggers.qc:1046
void ad_trigger_changelevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_changelevel);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGLEVEL);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) |
	                           (int)qk::ad_TRIG_NODAMAGE));
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_changelevel_fire));
	qc::ad_trigger_bmodel_setup ();
	game::self ().set (&qfields::think, game::Fn (fnum::ad_trigger_changelevel_setup));
	game::self ().set (&qfields::nextthink, G->time + 1.0f);
}

// ad/ad_triggers.qc:1086
void ad_trigger_setskill_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_setskill_fire);
	const Ent self = game::self ();
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	qc::VR_AD_SetSkill (bi::stof (self->message));
	if (self->wait > 0.0f)
	{
		self.set (&qfields::ad_attack_finished, G->time + self->wait);
		self.set (&qfields::nextthink, self->ad_attack_finished);
		self.set (&qfields::think, self->ad_estate_on);
		return;
	}
	self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	QCALLD (self->ad_estate_off);
}

// ad/ad_triggers.qc:1108
void ad_trigger_setskill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_setskill);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGSKILLS);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	if (QCPP_SEQ (E (G->self)->message, qstr::empty))
	{
		game::self ().set (&qfields::message, qstr::n0);
	}
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_setskill_fire));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:1153
void ad_trigger_rune_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_rune_fire);
	const Ent self = game::self ();
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	QSETF (G->self, fld::ad_attack_finished, 511927, G->time + self->waitmin);
	if (self->target.id ())
	{
		float t90 = qc::ad_query_configflag (qk::ad_SVR_RUNE_ALL);
		if ((float)((int)t90 & (int)self->ad_customkey) == self->ad_customkey)
		{
			qc::ad_trigger_strs (self->target, self->ad_bmodel_act);
			if (self->wait < 0.0f)
			{
				self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
			}
		}
	}
	else
	{
		float t91 = qc::ad_query_configflag ((float)((int)self->ad_customkey & (int)qk::ad_SVR_RUNE_KEY1));
		if ((t91 == qk::ad_SVR_RUNE_KEY1) && QCPP_SNE (self->noise1, qstr::empty))
		{
			qc::ad_trigger_strs (self->noise1, self->ad_bmodel_act);
			if (self->wait < 0.0f)
			{
				self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
			}
		}
		float t92 = qc::ad_query_configflag ((float)((int)self->ad_customkey & (int)qk::ad_SVR_RUNE_KEY2));
		if ((t92 == qk::ad_SVR_RUNE_KEY2) && QCPP_SNE (self->noise2, qstr::empty))
		{
			qc::ad_trigger_strs (self->noise2, self->ad_bmodel_act);
			if (self->wait < 0.0f)
			{
				self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
			}
		}
		float t93 = qc::ad_query_configflag ((float)((int)self->ad_customkey & (int)qk::ad_SVR_RUNE_KEY3));
		if ((t93 == qk::ad_SVR_RUNE_KEY3) && QCPP_SNE (self->noise3, qstr::empty))
		{
			qc::ad_trigger_strs (self->noise3, self->ad_bmodel_act);
			if (self->wait < 0.0f)
			{
				self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
			}
		}
		float t94 = qc::ad_query_configflag ((float)((int)self->ad_customkey & (int)qk::ad_SVR_RUNE_KEY4));
		if ((t94 == qk::ad_SVR_RUNE_KEY4) && QCPP_SNE (self->noise4, qstr::empty))
		{
			qc::ad_trigger_strs (self->noise4, self->ad_bmodel_act);
			if (self->wait < 0.0f)
			{
				self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
			}
		}
	}
	if (self->ad_attack_finished == qk::ad_LARGE_TIMER)
	{
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_triggers.qc:1196
void ad_trigger_rune ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_rune);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGRUNES);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (E (G->self)->waitmin <= 0.0f)
	{
		game::self ().set (&qfields::waitmin, 1.0f);
	}
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH));
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	game::self ().set (&qfields::ad_customkey, (float)((int)E (G->self)->spawnflags & (int)qk::ad_SVR_RUNE_ALL));
	if (E (G->self)->ad_customkey == 0.0f)
	{
		bi::dprint (qstr::no_runes_setup_nl);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 512056, QV (OFS_RETURN));
		qc::ad_spawn_marker (E (G->self)->oldorigin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_rune_fire));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:1246
void ad_trigger_push_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_push_fire);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (qc::ad_trigger_check_body (self->ad_bmodel_act, qk::ad_DEAD_EXPLODE) != 0.0f)
	{
		return;
	}
	float t0 = (float)((int)self->spawnflags & (int)qk::ad_TRIG_PUSHNOMONSTER);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_MONSTER);
	}
	if (t0 && t1)
	{
		return;
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		t1 = QF (QCPP_ADDRESS (G->self, fld::ad_angletarget, 512097));
		QCPP_STOREP (QI (t1), self->target);
		qc::ad_TargetMovedir (self, G->self, 0.0f);
	}
	if ((E (self->ad_bmodel_act)->ad_classtype == qk::ad_CT_PROJ_GL) ||
	    (E (self->ad_bmodel_act)->ad_classtype == qk::ad_CT_PROJ_GLMON) ||
	    (E (self->ad_bmodel_act)->ad_classtype == qk::ad_CT_PROJ_MEGG))
	{
		QSETV3 (self->ad_bmodel_act, fld::velocity_x, 512121, (self->speed * self->movedir) * 10.0f);
	}
	else if (E (self->ad_bmodel_act)->health > 0.0f)
	{
		QSETV3 (self->ad_bmodel_act, fld::velocity_x, 512133, (self->speed * self->movedir) * 10.0f);
		if (E (self->ad_bmodel_act)->ad_classtype == qk::ad_CT_PLAYER)
		{
			if (E (self->ad_bmodel_act)->ad_fly_sound < G->time)
			{
				self->ad_bmodel_act.set (&qfields::ad_fly_sound, G->time + 1.5f);
				qc::sound (self->ad_bmodel_act, qk::CHAN_AUTO, self->noise, self->volume, qk::ATTN_NORM);
			}
		}
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_triggers.qc:1289
void ad_trigger_push_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_push_touch);
	const Ent self = game::self ();
	self.set (&qfields::ad_bmodel_act, G->other);
	qc::ad_trigger_push_fire ();
}

// ad/ad_triggers.qc:1293
void ad_trigger_push ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_push);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGPUSH);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 1000.0f);
	}
	QSETF (G->self,
	       fld::spawnflags,
	       512181,
	       (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) | (int)qk::ad_TRIG_NODAMAGE));
	if (!(float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_PUSHSILENT) && QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_windfly_wav);
	}
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	bi::precache_sound (E (G->self)->noise);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_PUSHONCE) != 0.0f)
	{
		game::self ().set (&qfields::wait, -1.0f);
	}
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_push_fire));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_bmodel_anytouch));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:1325
void ad_trigger_conveyor (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_conveyor);
	bi::remove (self);
}

// ad/ad_triggers.qc:1366
void ad_trigger_ladder_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_ladder_fire);
	if (qc::VR_AD_LadderManual (self->ad_bmodel_act) != 0.0f)
	{
		return;
	}
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (self->ad_bmodel_act)->health < 1.0f)
	{
		return;
	}
	if (E (self->ad_bmodel_act)->waterlevel > 1.0f)
	{
		return;
	}
	if ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_WATERJUMP) != 0.0f)
	{
		return;
	}
	if (E (self->ad_bmodel_act)->ad_blockladder > G->time)
	{
		return;
	}
	self->ad_bmodel_act.set (&qfields::ad_entladder, self);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_LADDERVELOCITY) != 0.0f)
	{
		bi::makevectors (E (self->ad_bmodel_act)->angles);
		if (qdot (G->v_forward, self->movedir) < -0.5f)
		{
			return;
		}
		float ad_ladpos = E (self->ad_bmodel_act)->origin.z + E (self->ad_bmodel_act)->mins.z;
		if (ad_ladpos > (self->absmax.z - self->lip))
		{
			return;
		}
		self->ad_bmodel_act.set (&qfields::ad_onladder, qk::ad_LADDER_VEL);
		QSETF (self->ad_bmodel_act, fld::velocity_z, 512283, 0.0f);
		if (qdot (G->v_right, E (self->ad_bmodel_act)->velocity) > self->pos2.x)
		{
			QSETV3 (self->ad_bmodel_act, fld::velocity_x, 512294, G->v_right * self->pos1.x);
			return;
		}
		if (qdot (G->v_right, E (self->ad_bmodel_act)->velocity) < (0.0f - self->pos2.x))
		{
			QSETV3 (self->ad_bmodel_act,
			        fld::velocity_x,
			        512308,
			        (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right) * self->pos1.x);
			return;
		}
		float ad_fvel = qdot (G->v_forward, E (self->ad_bmodel_act)->velocity);
		// Our new velocity
		glm::vec3 ad_vel = glm::vec3 (0.0f, 0.0f, 0.0f);
		if ((E (self->ad_bmodel_act)->v_angle.x <= self->pos2.y) && (ad_fvel > 0.0f))
		{
			self->ad_bmodel_act.set (&qfields::flags,
			                         E (self->ad_bmodel_act)->flags -
			                             (float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_ONGROUND));
			ad_vel.z = qbi::fabs (E (self->ad_bmodel_act)->v_angle.x) * self->pos1.y;
			if (ad_vel.z < self->pos2.z)
			{
				ad_vel.z = self->pos2.z;
			}
		}
		else
		{
			if ((E (self->ad_bmodel_act)->v_angle.x >= self->pos2.y) && (ad_fvel < 0.0f))
			{
				self->ad_bmodel_act.set (&qfields::flags,
				                         E (self->ad_bmodel_act)->flags -
				                             (float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_ONGROUND));
				ad_vel.z = E (self->ad_bmodel_act)->v_angle.x * self->pos1.z;
			}
			else
			{
				if ((E (self->ad_bmodel_act)->v_angle.x <= self->pos2.y) && (ad_fvel < 0.0f))
				{
					ad_vel = ad_vel + (self->movedir * self->distance);
					ad_vel.z = qbi::fabs (E (self->ad_bmodel_act)->v_angle.x) * (0.0f - self->pos1.y);
					if (ad_vel.z > (0.0f - self->pos2.z))
					{
						ad_vel.z = 0.0f - self->pos2.z;
					}
				}
				else
				{
					if ((E (self->ad_bmodel_act)->v_angle.x >= self->pos2.y) && (ad_fvel > 0.0f))
					{
						ad_vel = ad_vel - (self->movedir * self->distance);
						ad_vel.z = E (self->ad_bmodel_act)->v_angle.x * (0.0f - self->pos1.z);
					}
					else if (ad_vel.z < self->height)
					{
						ad_vel.z = self->height;
					}
				}
			}
		}
		float ad_srv_upspeed = bi::cvar (qstr::cl_upspeed);
		if (ad_vel.z > ad_srv_upspeed)
		{
			ad_vel.z = ad_srv_upspeed;
		}
		else if (ad_vel.z < (-1.0f * ad_srv_upspeed))
		{
			ad_vel.z = -1.0f * ad_srv_upspeed;
		}
		QSETV3 (self->ad_bmodel_act, fld::velocity_x, 512419, ad_vel);
		ad_ladpos = (E (self->ad_bmodel_act)->origin.z + E (self->ad_bmodel_act)->maxs.z) + 8.0f;
		if (ad_ladpos >= self->absmax.z)
		{
			self->ad_bmodel_act.set (&qfields::ad_distladder, 0.0f);
		}
		ad_ladpos = (E (self->ad_bmodel_act)->origin.z + E (self->ad_bmodel_act)->mins.z) - 8.0f;
		if (ad_ladpos <= self->absmin.z)
		{
			self->ad_bmodel_act.set (&qfields::ad_distladder, 0.0f);
		}
		float ad_ladspd = qbi::vlen (E (self->ad_bmodel_act)->origin - E (self->ad_bmodel_act)->ad_orgladder);
		self->ad_bmodel_act.set (&qfields::ad_distladder, E (self->ad_bmodel_act)->ad_distladder + ad_ladspd);
		if (E (self->ad_bmodel_act)->ad_distladder > self->yaw_speed)
		{
			qc::ad_Client_LadderSounds (self->ad_bmodel_act);
			self->ad_bmodel_act.set (&qfields::ad_distladder, 0.0f);
		}
		self->ad_bmodel_act.set (&qfields::ad_orgladder, E (self->ad_bmodel_act)->origin);
		return;
	}
	self->ad_bmodel_act.set (&qfields::ad_onladder, qk::ad_LADDER_JUMP);
}

// ad/ad_triggers.qc:1504
void ad_trigger_ladder ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_ladder);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGLADDER);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (G->ad_developer > 0.0f)
	{
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 512494, QV (OFS_RETURN) - (E (G->self)->movedir * 40.0f));
		bi::vectoangles (E (G->self)->movedir);
		QSETV3 (G->self, fld::finalangle, 512498, QV (OFS_RETURN));
		qc::ad_spawn_arrow (E (G->self)->oldorigin, E (G->self)->finalangle, 0.0f);
	}
	if (!QI (E (G->self)->sounds))
	{
		game::self ().set (&qfields::sounds, 2.0f);
	}
	// Metal
	switch (qcpp_case (E (G->self)->sounds))
	{
		case 1:
			if (!QI (E (G->self)->waitmin))
			{
				game::self ().set (&qfields::waitmin, 0.449999988f);
			}
			game::self ().set (&qfields::noise1, qstr::player_ladmetal1_wav);
			game::self ().set (&qfields::noise2, qstr::player_ladmetal2_wav);
			game::self ().set (&qfields::noise3, qstr::player_ladmetal3_wav);
			game::self ().set (&qfields::noise4, qstr::player_ladmetal4_wav);
			// Wood
			break;
		case 2:
			if (!QI (E (G->self)->waitmin))
			{
				game::self ().set (&qfields::waitmin, 0.400000006f);
			}
			game::self ().set (&qfields::noise1, qstr::player_ladwood1_wav);
			game::self ().set (&qfields::noise2, qstr::player_ladwood2_wav);
			game::self ().set (&qfields::noise3, qstr::player_ladwood3_wav);
			game::self ().set (&qfields::noise4, qstr::player_ladwood4_wav);
			// Old Rope
			break;
		case 3:
			if (!QI (E (G->self)->waitmin))
			{
				game::self ().set (&qfields::waitmin, 0.699999988f);
			}
			game::self ().set (&qfields::noise1, qstr::player_ladrope1_wav);
			game::self ().set (&qfields::noise2, qstr::player_ladrope2_wav);
			game::self ().set (&qfields::noise3, qstr::player_ladrope3_wav);
			game::self ().set (&qfields::noise4, qstr::player_ladrope4_wav);
			break;
		default:
			if (!QI (E (G->self)->waitmin))
			{
				game::self ().set (&qfields::waitmin, 0.5f);
			}
			if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
			{
				game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
			}
			if (QCPP_SEQ (E (G->self)->noise2, qstr::empty))
			{
				game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
			}
			if (QCPP_SEQ (E (G->self)->noise3, qstr::empty))
			{
				game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_EMPTY));
			}
			if (QCPP_SEQ (E (G->self)->noise4, qstr::empty))
			{
				game::self ().set (&qfields::noise4, game::Str (G->ad_SOUND_EMPTY));
			}
			break;
	}
	bi::precache_sound (E (G->self)->noise1);
	bi::precache_sound (E (G->self)->noise2);
	bi::precache_sound (E (G->self)->noise3);
	bi::precache_sound (E (G->self)->noise4);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	if (E (G->self)->speed <= 0.0f)
	{
		game::self ().set (&qfields::speed, 160.0f);
	}
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) |
	                           (int)qk::ad_TRIG_NODAMAGE));
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_LADDERVELOCITY) != 0.0f)
	{
		if (E (G->self)->yaw_speed <= 0.0f)
		{
			game::self ().set (&qfields::yaw_speed, 60.0f);
		}
		if (E (G->self)->distance <= 0.0f)
		{
			game::self ().set (&qfields::distance, 0.349999994f);
		}
		if (E (G->self)->lip <= 0.0f)
		{
			game::self ().set (&qfields::lip, 8.0f);
		}
		if (E (G->self)->height <= 0.0f)
		{
			game::self ().set (&qfields::height, 11.1999998f);
		}
		if (qc::ad_CheckZeroVector (E (G->self)->pos1) != 0.0f)
		{
			game::self ().set (&qfields::pos1, glm::vec3 (2.5f, 6.0f, 4.0f));
		}
		if (qc::ad_CheckZeroVector (E (G->self)->pos2) != 0.0f)
		{
			game::self ().set (&qfields::pos2, glm::vec3 (25.0f, 15.0f, 90.0f));
		}
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_LADDERFTESKIN));
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_LADDERFTESKIN) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_LADDERVELOCITY));
		game::self ().set (&qfields::skin, -16.0f);
	}
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_ladder_fire));
	qc::ad_trigger_bmodel_setup ();
	qc::VR_AD_LadderSpawned (game::self ());
}

// ad/ad_triggers.qc:1619
void ad_player_fallspeed_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_fallspeed_reset);
	G->ad_map_jumpheight = qk::ad_DEF_JUMPHEIGHT;
	G->ad_map_fallspeedlow = qk::ad_DEF_FALLSPEEDLOW;
	G->ad_map_fallspeedhigh = qk::ad_DEF_FALLSPEEDHIGH;
	G->ad_map_falldmg = qk::ad_DEF_FALLDMG;
	G->ad_map_falldmgwater = qk::ad_DEF_FALLDMGWATER;
	G->ad_map_fallspeeddebug = 0.0f;
}

// ad/ad_triggers.qc:1630
void ad_player_fallspeed_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_fallspeed_setup);
	if (self->ad_jump_height > 0.0f)
	{
		G->ad_map_jumpheight = self->ad_jump_height;
	}
	if (self->ad_fall_speedlow > 0.0f)
	{
		bi::dprint (qstr::low_player_fall_speed_must_be);
	}
	else if (self->ad_fall_speedlow < 0.0f)
	{
		G->ad_map_fallspeedlow = self->ad_fall_speedlow;
	}
	if (self->ad_fall_speedhigh > 0.0f)
	{
		bi::dprint (qstr::high_player_fall_speed_must_be);
	}
	else if (self->ad_fall_speedhigh < 0.0f)
	{
		if (self->ad_fall_speedhigh < self->ad_fall_speedlow)
		{
			G->ad_map_fallspeedhigh = self->ad_fall_speedhigh;
		}
		else
		{
			bi::dprint (qstr::player_fall_speed_high_must_be);
		}
	}
	if (self->ad_fall_dmg < 0.0f)
	{
		G->ad_map_falldmg = 0.0f;
	}
	else if (self->ad_fall_dmg > 0.0f)
	{
		G->ad_map_falldmg = self->ad_fall_dmg;
	}
	if (self->ad_fall_dmgwater < 0.0f)
	{
		G->ad_map_falldmgwater = 0.0f;
	}
	else if (self->ad_fall_dmgwater > 0.0f)
	{
		G->ad_map_falldmgwater = self->ad_fall_dmgwater;
	}
	if (self->ad_fall_speeddebug < 0.0f)
	{
		G->ad_map_fallspeeddebug = 0.0f;
		return;
	}
	if (self->ad_fall_speeddebug > 0.0f)
	{
		G->ad_map_fallspeeddebug = 1.0f;
	}
}

// ad/ad_triggers.qc:1670
void ad_trigger_fallspeed_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_fallspeed_fire);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	qc::ad_player_fallspeed_setup (self);
	if (QCPP_SNE (self->message, qstr::empty) && (float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT))
	{
		qc::ad_centerprint (G->ad_activator, self->message);
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		qc::sound (G->ad_activator, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		qc::ad_trigger_strs (self->target, G->ad_activator);
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (self->ad_estate_off);
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + self->wait);
}

// ad/ad_triggers.qc:1701
void ad_trigger_fallspeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_fallspeed);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	// Precache any sounds
	qc::ad_trigger_bmodel_sounds (game::self ());
	game::self ().set (&qfields::ad_classtype, qk::ad_CR_TRIGFALLSPEED);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_fallspeed_fire));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:1738
void ad_trigger_maxhp_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_maxhp_fire);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	game::self ().set (&qfields::waitmin, 0.0f);
	int ad_playent = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && ad_playent)
	{
		if (((float)((int)E (G->self)->count & (int)qk::ad_HP_EASY) && (G->ad_skill == qk::ad_SKILL_EASY)) ||
		    ((float)((int)E (G->self)->count & (int)qk::ad_HP_NORMAL) && (G->ad_skill == qk::ad_SKILL_NORMAL)) ||
		    ((float)((int)E (G->self)->count & (int)qk::ad_HP_HARD) && (G->ad_skill == qk::ad_SKILL_HARD)) ||
		    ((float)((int)E (G->self)->count & (int)qk::ad_HP_NIGHTMARE) && (G->ad_skill >= qk::ad_SKILL_NIGHTMARE)))
		{
			game::self ().set (&qfields::waitmin, 1.0f);
			if (E (G->self)->max_health > 0.0f)
			{
				Ent (ad_playent).set (&qfields::max_health, E (G->self)->max_health);
			}
			if (E (G->self)->ad_mega_health > 0.0f)
			{
				Ent (ad_playent).set (&qfields::ad_mega_health, E (G->self)->ad_mega_health);
			}
			if (E (ad_playent)->health > E (ad_playent)->max_health)
			{
				qc::ad_T_Damage (Ent (ad_playent), G->world, G->world, 1.0f, qk::ad_NOARMOR);
				QSETF (ad_playent, fld::health, 512872, E (ad_playent)->max_health);
			}
		}
		ad_playent = bi::find (Ent (ad_playent), fld::classname, qstr::player).ofs ();
	}
	if (E (G->self)->waitmin == 0.0f)
	{
		return;
	}
	if (QCPP_SNE (E (G->self)->message, qstr::empty) && (float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT))
	{
		qc::ad_centerprint (G->ad_activator, Str (QI (E (G->self)->message.bits ())));
	}
	if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		qc::sound (G->ad_activator, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	}
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		qc::ad_trigger_strs (Str (QI (E (G->self)->target.bits ())), G->ad_activator);
	}
	if (E (G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + E (G->self)->wait);
}

// ad/ad_triggers.qc:1798
void ad_trigger_maxhp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_maxhp);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	// Precache any sounds
	qc::ad_trigger_bmodel_sounds (game::self ());
	game::self ().set (&qfields::ad_classtype, qk::ad_CR_TRIGMAXHP);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (E (G->self)->max_health <= 0.0f)
	{
		game::self ().set (&qfields::max_health, 0.0f);
	}
	if (E (G->self)->ad_mega_health <= 0.0f)
	{
		game::self ().set (&qfields::ad_mega_health, 0.0f);
	}
	if (E (G->self)->count <= 0.0f)
	{
		game::self ().set (&qfields::count, 15.0f);
	}
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_NODAMAGE));
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_maxhp_fire));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:1846
float ad_trigger_gravity_exceptions (Ent self, Ent ad_gcheck)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_gravity_exceptions);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_GRAVITYMONONLY) &&
	    !(float)((int)E (ad_gcheck)->flags & (int)qk::FL_MONSTER))
	{
		return 0.0f;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_GRAVITYPLAYONLY) &&
	    !(float)((int)E (ad_gcheck)->flags & (int)qk::FL_CLIENT))
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_triggers.qc:1861
void ad_trigger_gravity_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_gravity_fire);
	const Ent self = game::self ();
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_ent_list;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (G->other == self->owner)
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (G->other)->ad_classtype == qk::ad_CT_WORLD)
	{
		return;
	}
	self.set (&qfields::lip, 0.0f);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_GRAVITYSERVER) != 0.0f)
	{
		self.set (&qfields::height, bi::cvar (qstr::sv_gravity));
		t1 = self->count;
		if (self->height != t1)
		{
			t0 = qc::ad_trigger_gravity_exceptions (self, G->other) != 0.0f;
			if (QI (t0))
			{
				bi::cvar_set (qstr::sv_gravity, Str (QI (bi::ftos (self->count).bits ())));
				if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
				{
					qc::sprint (G->other, qstr::nl_nl_nl_nl_nl);
				}
				else if ((float)((int)E (G->ad_client_ent)->flags & (int)qk::FL_CLIENT) != 0.0f)
				{
					qc::sprint (G->ad_client_ent, qstr::nl_nl_nl_nl_nl);
				}
				G->ad_map_gravity = self->count;
				self.set (&qfields::lip, 1.0f);
			}
		}
	}
	else
	{
		if (QI (QCPP_SNE (self->target, qstr::empty)))
		{
			ad_ent_list = bi::find (G->world, fld::targetname, self->target).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!ad_ent_list)
					goto s513142;
				t0 = qc::ad_trigger_gravity_exceptions (self, Ent (ad_ent_list)) != 0.0f;
				if (QI (t0))
				{
					if ((float)((int)E (ad_ent_list)->flags & (int)qk::FL_CLIENT) != 0.0f)
					{
						if (E (ad_ent_list)->ad_onladder != 0.0f)
						{
							t1 = QF (QCPP_ADDRESS (ad_ent_list, fld::ad_oldgravity, 513069));
							QCPP_STOREP (QI (t1), QI (self->count));
						}
						else
						{
							t0 = self->count;
							Ent (ad_ent_list).set (&qfields::gravity, t0);
							t1 = QF (QCPP_ADDRESS (ad_ent_list, fld::ad_oldgravity, 513075));
							QCPP_STOREP (QI (t1), QI (t0));
						}
					}
					else
					{
						t1 = QF (QCPP_ADDRESS (ad_ent_list, fld::gravity, 513079));
						QCPP_STOREP (QI (t1), QI (self->count));
					}
					self.set (&qfields::lip, 1.0f);
				}
				ad_ent_list = bi::find (Ent (ad_ent_list), fld::targetname, self->target).ofs ();
			}
		}
		t0 = qc::ad_trigger_gravity_exceptions (self, G->other) != 0.0f;
		if (QI (t0))
		{
			t1 = self->count;
			if (E (G->other)->gravity != t1)
			{
				if (!QI (self->ad_nodebuginfo))
				{
					bi::dprint (qstr::entity);
					bi::dprint (E (G->other)->classname);
					bi::dprint (qstr::grav_old);
					bi::dprint (bi::ftos (E (G->other)->gravity));
				}
				if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
				{
					if (E (G->other)->ad_onladder != 0.0f)
					{
						t1 = QF (QCPP_ADDRESS (G->other, fld::ad_oldgravity, 513118));
						QCPP_STOREP (QI (t1), QI (self->count));
					}
					else
					{
						t0 = self->count;
						G->other.set (&qfields::gravity, t0);
						t1 = QF (QCPP_ADDRESS (G->other, fld::ad_oldgravity, 513124));
						QCPP_STOREP (QI (t1), QI (t0));
					}
				}
				else
				{
					t1 = QF (QCPP_ADDRESS (G->other, fld::gravity, 513128));
					QCPP_STOREP (QI (t1), QI (self->count));
				}
				if (!QI (self->ad_nodebuginfo))
				{
					bi::dprint (qstr::new__2);
					bi::dprint (bi::ftos (E (G->other)->gravity));
					bi::dprint (qstr::nl);
				}
				self.set (&qfields::lip, 1.0f);
			}
		}
	}
s513142:
	if (self->lip != 0.0f)
	{
		t0 = QCPP_SNE (self->ad_target2, qstr::empty);
		if (QI (t0))
		{
			t1 = self->ad_pain_finished < G->time;
		}
		if (t0 && t1)
		{
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_pain_finished, 513154));
			QCPP_STOREP (QI (t1), QI (G->time + self->ad_waitmin2));
			qc::ad_trigger_strs (self->ad_target2, G->other);
		}
		t0 = QCPP_SNE (self->noise2, qstr::empty);
		if (QI (t0))
		{
			t1 = self->lefty < G->time;
		}
		if (t0 && t1)
		{
			self.set (&qfields::lefty, G->time + self->waitmin);
			qc::sound (G->ad_activator, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
		}
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_triggers.qc:1998
void ad_trigger_gravity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_gravity);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGGRAVITY);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise2);
	}
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	game::self ().set (&qfields::ad_pain_finished, 0.0f);
	game::self ().set (&qfields::lefty, 0.0f);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_GRAVITYRESET) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_GRAVITYSERVER));
		game::self ().set (&qfields::count, 1.0f);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_GRAVITYPLAYONLY) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags,
		                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	}
	else
	{
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_MONSTERS));
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_gravity_fire));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:2064
void ad_trigger_velocity_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_velocity_fire);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_VELEXCEPTION) != 0.0f)
	{
		self.set (&qfields::state, 0.0f);
		float t0 = (float)((int)self->spawnflags & (int)qk::ad_TRIG_VELPLAYER);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_CLIENT);
		}
		if (t0 && t1)
		{
			self.set (&qfields::state, 1.0f);
		}
		t0 = (float)((int)self->spawnflags & (int)qk::ad_TRIG_VELMONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_MONSTER);
		}
		if (t0 && t1)
		{
			self.set (&qfields::state, 1.0f);
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_VELGRENADE) &&
		    (E (self->ad_bmodel_act)->ad_classgroup == qk::ad_CG_PROJGRENADES))
		{
			self.set (&qfields::state, 1.0f);
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_VELROCKET) &&
		    (E (self->ad_bmodel_act)->ad_classgroup == qk::ad_CG_PROJROCKETS))
		{
			self.set (&qfields::state, 1.0f);
		}
		if (self->state == 0.0f)
		{
			if (self->ad_pain_finished < G->time)
			{
				self.set (&qfields::ad_pain_finished, G->time + self->ad_waitmin2);
				if (QI (QCPP_SNE (self->ad_message2, qstr::empty)))
				{
					self.set (&qfields::enemy, G->world);
					if ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_CLIENT) != 0.0f)
					{
						self.set (&qfields::enemy, self->ad_bmodel_act);
					}
					else if ((float)((int)E (E (self->ad_bmodel_act)->owner)->flags & (int)qk::FL_CLIENT) != 0.0f)
					{
						self.set (&qfields::enemy, E (self->ad_bmodel_act)->owner);
					}
					else
					{
						self.set (&qfields::enemy, G->ad_client_ent);
					}
					if (!self->enemy)
					{
						bi::dprint (qstr::no_client_for_centerprint);
					}
					else
					{
						qc::ad_centerprint (self->enemy, self->ad_message2);
					}
				}
				if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
				{
					qc::ad_trigger_strs (self->ad_target2, self->ad_bmodel_act);
				}
			}
			return;
		}
	}
	qc::ad_TargetMovedir (self, G->self, 0.0f);
	if (qc::ad_CheckZeroVector (self->movedir) == 0.0f)
	{
		self.set (&qfields::ad_pos4, bi::vectoangles (E (self->ad_bmodel_act)->velocity));
		bi::makevectors (self->ad_pos4);
		self.set (&qfields::ad_pos5, G->v_forward);
		self.set (&qfields::ad_pos6, bi::vectoangles (self->movedir));
		bi::makevectors (self->ad_pos6);
		if (self->ad_attack_timer < G->time)
		{
			self.set (&qfields::ad_attack_timer, G->time + 0.5f);
			qc::ad_spawn_arrow (E (self->ad_bmodel_act)->origin, self->ad_pos4, 0.0f);
			qc::ad_spawn_arrow (E (self->ad_bmodel_act)->origin, self->ad_pos6, 4.0f);
		}
		self.set (&qfields::lip, qdot (G->v_forward, self->ad_pos5));
		if (self->lip < self->ideal_yaw)
		{
			return;
		}
	}
	self.set (&qfields::pos1, E (self->ad_bmodel_act)->origin);
	self.set (&qfields::pos2, E (self->ad_bmodel_act)->velocity);
	self.set (&qfields::ad_pos3, self->pos1 + self->pos2);
	self.set (&qfields::t_length, qbi::vlen (self->ad_pos3 - self->pos1));
	if (self->t_length > self->speed)
	{
		if (QI (QCPP_SNE (self->message, qstr::empty)))
		{
			self.set (&qfields::enemy, G->world);
			if ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				self.set (&qfields::enemy, self->ad_bmodel_act);
			}
			else if ((float)((int)E (E (self->ad_bmodel_act)->owner)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				self.set (&qfields::enemy, E (self->ad_bmodel_act)->owner);
			}
			else
			{
				self.set (&qfields::enemy, G->ad_client_ent);
			}
			if (!self->enemy)
			{
				bi::dprint (qstr::no_client_for_centerprint);
			}
			else
			{
				qc::ad_centerprint (self->enemy, self->message);
			}
		}
		if (QI (QCPP_SNE (self->target, qstr::empty)))
		{
			qc::ad_trigger_strs (self->target, self->ad_bmodel_act);
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_VELGRENADE) &&
		    (E (self->ad_bmodel_act)->ad_classgroup == qk::ad_CG_PROJGRENADES) && self->dmg_take)
		{
			self->ad_bmodel_act.set (&qfields::think, game::Fn (fnum::ad_Explode_Grenade));
			self->ad_bmodel_act.set (&qfields::nextthink, G->time);
		}
		if (self->wait < 0.0f)
		{
			self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
			QCALLD (self->ad_estate_off);
			return;
		}
		self.set (&qfields::ad_attack_finished, G->time + self->waitmin);
	}
}

// ad/ad_triggers.qc:2183
void ad_trigger_velocity_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_velocity_setup);
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_velocity_fire));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_bmodel_anytouch));
	// Reset delay variable
	game::self ().set (&qfields::delay, 0.0f);
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:2194
void ad_trigger_velocity ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_velocity);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGVELOCITY);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) |
	                           (int)qk::ad_TRIG_NODAMAGE));
	if (E (G->self)->waitmin <= 0.0f)
	{
		game::self ().set (&qfields::waitmin, 1.0f);
	}
	if (E (G->self)->ad_waitmin2 <= 0.0f)
	{
		game::self ().set (&qfields::ad_waitmin2, 1.0f);
	}
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 500.0f);
	}
	if (E (G->self)->ideal_yaw <= 0.0f)
	{
		game::self ().set (&qfields::ideal_yaw, 0.300000012f);
	}
	if (E (G->self)->ideal_yaw > 1.0f)
	{
		game::self ().set (&qfields::ideal_yaw, 1.0f);
	}
	if (E (G->self)->delay == 0.0f)
	{
		game::self ().set (&qfields::delay, 1.0f);
	}
	if (E (G->self)->delay > 0.0f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_trigger_velocity_setup));
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		return;
	}
	qc::ad_trigger_velocity_setup ();
}

// ad/ad_triggers.qc:2248
void ad_trigger_takeartifact_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_takeartifact_fire);
	const Ent self = game::self ();
	float t1;
	float t0;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (self->ad_bmodel_act)->health < 1.0f)
	{
		return;
	}
	float ad_inv_artifact = 0.0f;
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_TAKEARTID) != 0.0f)
	{
		t0 = (float)((int)E (self->ad_bmodel_act)->items & (int)qk::IT_INVISIBILITY);
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = (float)((int)E (self->ad_bmodel_act)->items & (int)qk::IT_INVULNERABILITY);
		}
		if (t0 || t1 || (float)((int)E (self->ad_bmodel_act)->items & (int)qk::IT_SUIT) ||
		    (float)((int)E (self->ad_bmodel_act)->items & (int)qk::IT_QUAD))
		{
			ad_inv_artifact = 1.0f;
			qc::ad_ResetPowerInvRing (self->ad_bmodel_act, self->waitmin);
			qc::ad_ResetPowerPent (self->ad_bmodel_act, self->waitmin);
			qc::ad_ResetPowerEnvSuit (self->ad_bmodel_act, self->waitmin);
			qc::ad_ResetPowerQuad (self->ad_bmodel_act, self->waitmin);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_TAKEARTAD) != 0.0f)
	{
		t0 = (float)((int)E (self->ad_bmodel_act)->ad_moditems & (int)qk::ad_IT_ARTSHARP);
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = (float)((int)E (self->ad_bmodel_act)->ad_moditems & (int)qk::ad_IT_ARTPIERCE);
		}
		if (t0 || t1)
		{
			ad_inv_artifact = 1.0f;
			qc::ad_ResetPowerSharp (self->ad_bmodel_act, self->waitmin);
			qc::ad_ResetPowerPiercer (self->ad_bmodel_act, self->waitmin);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_TAKEARTVANIA) != 0.0f)
	{
		t0 = (float)((int)E (self->ad_bmodel_act)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD);
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = (float)((int)E (self->ad_bmodel_act)->ad_moditems & (int)qk::ad_IT_ARTAIRTANK);
		}
		if (t0 || t1 || (float)((int)E (self->ad_bmodel_act)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT) ||
		    (float)((int)E (self->ad_bmodel_act)->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS))
		{
			ad_inv_artifact = 1.0f;
			qc::ad_ResetPowerLavaShield (self->ad_bmodel_act, self->waitmin);
			qc::ad_ResetPowerAirTank (self->ad_bmodel_act, self->waitmin);
			qc::ad_ResetPowerBlastbelt (self->ad_bmodel_act, self->waitmin);
			qc::ad_ResetPowerJumpBoots (self->ad_bmodel_act, self->waitmin);
		}
	}
	if (ad_inv_artifact != 0.0f)
	{
		G->ad_activator = self->ad_bmodel_act;
		qc::ad_SUB_UseTargets ();
		if (self->distance < G->time && QCPP_SNE (self->noise, qstr::empty))
		{
			self.set (&qfields::distance, G->time + self->ad_waitmin3);
			qc::sound (G->ad_activator, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
		}
		if (self->wait < 0.0f)
		{
			self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
			QCALLD (self->ad_estate_off);
			return;
		}
		self.set (&qfields::ad_attack_finished, G->time + self->ad_waitmin2);
	}
}

// ad/ad_triggers.qc:2319
void ad_trigger_takeartifact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_takeartifact);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGTAKEART);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	// Default = silence
	if (E (G->self)->sounds <= 0.0f)
	{
		game::self ().set (&qfields::sounds, 4.0f);
	}
	// Precache any sounds
	qc::ad_trigger_bmodel_sounds (game::self ());
	if (E (G->self)->waitmin <= 0.0f)
	{
		game::self ().set (&qfields::waitmin, 0.0f);
	}
	if (E (G->self)->ad_waitmin2 < 0.100000001f)
	{
		game::self ().set (&qfields::ad_waitmin2, 0.100000001f);
	}
	if (E (G->self)->ad_waitmin3 < 0.100000001f)
	{
		game::self ().set (&qfields::ad_waitmin3, 1.0f);
	}
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_TAKEARTALL)))
	{
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_TAKEARTALL));
	}
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_NODAMAGE));
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_takeartifact_fire));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:2377
void ad_trigger_giveitem_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_giveitem_fire);
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI ((float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (E (G->self)->ad_bmodel_act)->health < 1.0f)
	{
		return;
	}
	if (QCPP_SEQ (E (G->self)->target, qstr::empty))
	{
		return;
	}
	int ad_stemp = G->self.ofs ();
	G->ad_activator = E (G->self)->ad_bmodel_act;
	if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		qc::sound (G->ad_activator, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	}
	if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
	{
		qc::ad_centerprint (G->ad_activator, Str (QI (E (G->self)->message.bits ())));
	}
	game::self ().set (&qfields::enemy, bi::find (G->world, fld::targetname, E (G->self)->target));
	while (frame.turn () && E (G->self)->enemy)
	{
		if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_ITEM) != 0.0f)
		{
			if ((float)((int)E (E (G->self)->enemy)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
			{
				if (E (E (G->self)->enemy)->ad_touch2 != game::Fn (fnum::ad_SUB_Null))
				{
					G->other = E (G->self)->ad_bmodel_act;
					G->ad_activator = E (G->self)->ad_bmodel_act;
					G->self = E (G->self)->enemy;
					game::self ().set (&qfields::spawnflags,
					                   E (G->self)->spawnflags -
					                       (float)((int)E (G->self)->spawnflags & (int)qk::ad_ITEM_RESPAWN));
					game::self ().set (&qfields::ad_respawn_time, -1.0f);
					game::self ().set (&qfields::ad_respawn_trig, 0.0f);
					game::self ().set (&qfields::spawnflags,
					                   (float)((int)E (G->self)->spawnflags | (int)qk::ad_ITEM_FLOATING));
					if (E (ad_stemp)->sounds != 4.0f)
					{
						game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
					}
					QCALLD (E (G->self)->ad_touch2);
					G->self = Ent (ad_stemp);
				}
			}
		}
		game::self ().set (&qfields::enemy, bi::find (E (G->self)->enemy, fld::targetname, E (G->self)->target));
	}
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (Str (QI (E (G->self)->ad_target2.bits ())), Ent (QI (E (G->self)->ad_bmodel_act.bits ())));
	}
	game::self ().set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
}

// ad/ad_triggers.qc:2437
void ad_trigger_giveitems ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_giveitems);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGGIVEITEM);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	// Default = silence
	if (E (G->self)->sounds == 0.0f)
	{
		game::self ().set (&qfields::sounds, 4.0f);
	}
	// Precache any sounds
	qc::ad_trigger_bmodel_sounds (game::self ());
	game::self ().set (&qfields::wait, -1.0f);
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_NODAMAGE));
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_giveitem_fire));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:2479
void ad_trigger_fog_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_fog_fire);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI (G->ad_fog_active))
	{
		if (self->ad_pain_finished < G->time)
		{
			game::dprint (qstr::missing_density_colour_on_worldspawn_nl, qstr::first_fog_blend_requires_worldspawn);
		}
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	}
	if (self->lefty > 0.0f)
	{
		if (self->lefty == 2.0f)
		{
			self.set (&qfields::fog_density, qbi::random () * 10.0f);
		}
		else
		{
			self.set (&qfields::fog_density, qbi::random ());
		}
		QSETF (G->self, fld::ad_fog_colour_x, 513926, qbi::random ());
		QSETF (G->self, fld::ad_fog_colour_y, 513929, qbi::random ());
		QSETF (G->self, fld::ad_fog_colour_z, 513932, qbi::random ());
		self.set (&qfields::speed, 1.0f + (qbi::random () * 4.0f));
		if (G->ad_developer > 0.0f)
		{
			bi::dprint (qstr::fog_drgb);
			qc::ad_lftos (self->owner, self->fog_density, 2.0f, 3.0f, qk::ad_BUFFER_DPRINT);
			bi::dprint (qstr::rp_lp);
			qc::ad_lftos (self->owner, self->ad_fog_colour.x, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
			bi::dprint (qstr::space);
			qc::ad_lftos (self->owner, self->ad_fog_colour.y, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
			bi::dprint (qstr::space);
			qc::ad_lftos (self->owner, self->ad_fog_colour.z, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
			bi::dprint (qstr::nl);
		}
	}
	qc::ad_fade_fog (self->fog_density, self->ad_fog_colour, self->speed);
	qc::ad_SUB_UseTargets ();
	if (self->wait > 0.0f)
	{
		if (self->wait < self->speed)
		{
			self.set (&qfields::wait, self->speed + 0.100000001f);
		}
		self.set (&qfields::ad_attack_finished, G->time + self->wait);
		self.set (&qfields::nextthink, self->ad_attack_finished);
		self.set (&qfields::think, self->ad_estate_on);
		return;
	}
	self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	QCALLD (self->ad_estate_off);
}

// ad/ad_triggers.qc:2536
void ad_trigger_fog_waitforcontrol ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_fog_waitforcontrol);
	if (G->ad_fog_control.bits () && G->ad_fog_active)
	{
		game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_fog_fire));
		qc::ad_trigger_bmodel_setup ();
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_trigger_fog_waitforcontrol));
	game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
}

// ad/ad_triggers.qc:2550
void ad_trigger_fog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_fog);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGFOG);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (E (G->self)->speed == 0.0f)
	{
		game::self ().set (&qfields::speed, 2.0f);
	}
	// if (self.speed < ad_FADEFOG_TIME) self.speed = ad_FADEFOG_TIME;
	if (E (G->self)->speed < 0.0500000007f)
	{
		game::self ().set (&qfields::speed, 0.0500000007f);
	}
	if (E (G->self)->wait == 0.0f)
	{
		game::self ().set (&qfields::wait, 2.0f);
	}
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	QSETF (G->self,
	       fld::spawnflags,
	       514055,
	       E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	// Density 0-1
	if (E (G->self)->fog_density == -10.0f)
	{
		game::self ().set (&qfields::lefty, 1.0f);
		// Density 0-10
	}
	else if (E (G->self)->fog_density == -20.0f)
	{
		game::self ().set (&qfields::lefty, 2.0f);
	}
	else
	{
		game::self ().set (&qfields::lefty, 0.0f);
	}
	if (E (G->self)->fog_density < 0.0f)
	{
		game::self ().set (&qfields::fog_density, 0.0f);
	}
	else if (E (G->self)->fog_density == 0.0f)
	{
		game::self ().set (&qfields::fog_density, qk::ad_DEF_FOGDEN);
	}
	if ((E (G->self)->ad_fog_colour.x < 0.0f) || (E (G->self)->ad_fog_colour.y < 0.0f) ||
	    (E (G->self)->ad_fog_colour.z < 0.0f))
	{
		QSETV3 (G->self, fld::ad_fog_colour_x, 514093, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else
	{
		if (qc::ad_CheckZeroVector (E (G->self)->ad_fog_colour) != 0.0f)
		{
			QSETV3 (G->self, fld::ad_fog_colour_x, 514100, qk::ad_DEF_FOGCOL);
		}
	}
	qc::ad_trigger_fog_waitforcontrol ();
}

// ad/ad_triggers.qc:2601
void ad_trigger_skyfog_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skyfog_fire);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI (G->ad_skyfog_active))
	{
		if (self->ad_pain_finished < G->time)
		{
			game::dprint (qstr::missing_density_on_worldspawn_nl, qstr::first_fog_blend_requires_worldspawn_2);
		}
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	}
	if (self->lefty > 0.0f)
	{
		self.set (&qfields::ad_skyfog_density, qbi::random ());
		self.set (&qfields::speed, 1.0f + qbi::random ());
		if (G->ad_developer > 0.0f)
		{
			bi::dprint (qstr::skyfog_density);
			qc::ad_lftos (self->owner, self->ad_skyfog_density, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
			bi::dprint (qstr::nl);
		}
	}
	qc::ad_fade_skyfog (self->ad_skyfog_density, self->speed);
	qc::ad_SUB_UseTargets ();
	if (self->wait > 0.0f)
	{
		if (self->wait < self->speed)
		{
			self.set (&qfields::wait, self->speed + 0.100000001f);
		}
		self.set (&qfields::ad_attack_finished, G->time + self->wait);
		self.set (&qfields::nextthink, self->ad_attack_finished);
		self.set (&qfields::think, self->ad_estate_on);
		return;
	}
	self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	QCALLD (self->ad_estate_off);
}

// ad/ad_triggers.qc:2650
void ad_trigger_skyfog_waitforcontrol ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skyfog_waitforcontrol);
	if (G->ad_skyfog_control.bits () && G->ad_skyfog_active)
	{
		game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_skyfog_fire));
		qc::ad_trigger_bmodel_setup ();
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_trigger_skyfog_waitforcontrol));
	game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
}

// ad/ad_triggers.qc:2664
void ad_trigger_skyfog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skyfog);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// NO touch + NO targetname!
	if (qc::ad_check_bmodel_notouch (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGSKYFOG);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (E (G->self)->speed == 0.0f)
	{
		game::self ().set (&qfields::speed, 2.0f);
	}
	// if (self.speed < ad_FADEFOG_TIME) self.speed = ad_FADEFOG_TIME;
	if (E (G->self)->speed < 0.0500000007f)
	{
		game::self ().set (&qfields::speed, 0.0500000007f);
	}
	if (E (G->self)->wait == 0.0f)
	{
		game::self ().set (&qfields::wait, 2.0f);
	}
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS));
	// Density 0-1
	if (E (G->self)->ad_skyfog_density == -10.0f)
	{
		game::self ().set (&qfields::lefty, 1.0f);
	}
	else
	{
		game::self ().set (&qfields::lefty, 0.0f);
	}
	if (E (G->self)->ad_skyfog_density < 0.0f)
	{
		game::self ().set (&qfields::ad_skyfog_density, 0.0f);
	}
	else if (E (G->self)->ad_skyfog_density == 0.0f)
	{
		game::self ().set (&qfields::ad_skyfog_density, qk::ad_DEF_SKYFOGDEN);
	}
	qc::ad_trigger_skyfog_waitforcontrol ();
}

// ad/ad_triggers.qc:2708
void ad_trigger_monsternojump_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsternojump_fire);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	if (QI (QCPP_SNE (self->noise1, qstr::empty)))
	{
		if (QI (QCPP_SNE (E (self->ad_bmodel_act)->classname, self->noise1)))
		{
			return;
		}
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		qc::ad_trigger_strs (self->target, G->ad_activator);
		self.set (&qfields::target, qstr::empty);
	}
	self->ad_bmodel_act.set (&qfields::jump_flag, G->time + self->delay);
	self.set (&qfields::ad_attack_finished, G->time + self->waitmin);
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_triggers.qc:2742
void ad_trigger_monsternojump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsternojump);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGNOJUMP);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	if (!QI (E (G->self)->delay))
	{
		game::self ().set (&qfields::delay, 0.5f);
	}
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 0.100000001f);
	}
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) |
	                           (int)qk::ad_TRIG_NODAMAGE));
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_monsternojump_fire));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_bmodel_anytouch));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:2763
void ad_trigger_nomonjump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_nomonjump);
	qc::ad_trigger_monsternojump ();
}

// ad/ad_triggers.qc:2779
void ad_trigger_monsterdrop_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterdrop_use);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		return;
	}
	self.set (&qfields::ad_oldenemy, bi::find (G->world, fld::targetname, self->target));
	while (frame.turn () && self->ad_oldenemy)
	{
		if ((float)((int)E (self->ad_oldenemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			// if (!(self.ad_oldenemy.flags & (ad_FL_FLY || ad_FL_SWIM))) {
			if (!QI ((float)((int)E (self->ad_oldenemy)->flags & (int)qk::FL_FLY)))
			{
				if ((float)((int)E (self->ad_oldenemy)->flags & (int)qk::FL_ONGROUND) != 0.0f)
				{
					self->ad_oldenemy.set (&qfields::flags, E (self->ad_oldenemy)->flags - qk::FL_ONGROUND);
					QSETF (self->ad_oldenemy, fld::velocity_z, 514369, self->height);
				}
			}
		}
		self.set (&qfields::ad_oldenemy, bi::find (self->ad_oldenemy, fld::targetname, self->target));
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_triggers.qc:2811
void ad_trigger_monsterdrop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterdrop);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGMONDROP);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TARGETS);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (!QI (self->height))
	{
		self.set (&qfields::height, 50.0f);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_monsterdrop_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_triggers.qc:2851
void ad_trigger_monsterjump_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterjump_fire);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (self->ad_bmodel_act)->ad_spawnstatue != 0.0f)
	{
		return;
	}
	if (E (self->ad_bmodel_act)->jump_flag > G->time)
	{
		return;
	}
	if (QCPP_SEQ (E (self->ad_bmodel_act)->ad_bodyonflr, G->ad_MON_ONFLR))
	{
		return;
	}
	if (E (self->ad_bmodel_act)->ad_ignore_monjump > 0.0f)
	{
		return;
	}
	if (!QI (qc::ad_CheckZeroVector (self->ad_movedir2)))
	{
		bi::makevectors (E (self->ad_bmodel_act)->angles);
		if (qdot (G->v_forward, self->ad_movedir2) < 0.0f)
		{
			return;
		}
	}
	if (!QI ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	if (!(float)((int)self->spawnflags & (int)qk::ad_TRIG_MONJUMPFLY) &&
	    (float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_FLY))
	{
		return;
	}
	if (!(float)((int)self->spawnflags & (int)qk::ad_TRIG_MONJUMPSWIM) &&
	    (float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_SWIM))
	{
		return;
	}
	if (QI (QCPP_SNE (self->noise1, qstr::empty)))
	{
		if (QI (QCPP_SNE (E (self->ad_bmodel_act)->classname, self->noise1.id ())))
		{
			return;
		}
		if ((E (self->ad_bmodel_act)->ad_classtype == qk::ad_CT_MONDROLE) && !E (self->ad_bmodel_act)->ad_attack_rage)
		{
			return;
		}
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		qc::ad_trigger_strs (self->target, G->ad_activator);
		self.set (&qfields::target, qstr::empty);
	}
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->ad_activator);
	}
	float t0 = (float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_FLY);
	int t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		t1 = QI ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_SWIM));
	}
	if (t0 || QF (t1))
	{
		QSETV3 (self->ad_bmodel_act, fld::velocity_x, 514525, self->movedir * self->speed);
	}
	else
	{
		QSETF (self->ad_bmodel_act, fld::velocity_x, 514532, self->movedir.x * self->speed);
		QSETF (self->ad_bmodel_act, fld::velocity_y, 514538, self->movedir.y * self->speed);
		if ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			self->ad_bmodel_act.set (&qfields::flags, E (self->ad_bmodel_act)->flags - qk::FL_ONGROUND);
			QSETF (self->ad_bmodel_act, fld::velocity_z, 514553, self->height);
		}
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_triggers.qc:2916
void ad_trigger_monsterjump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterjump);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGMONJUMP);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	if (!QI (qc::ad_CheckZeroVector (E (G->self)->mangle)))
	{
		bi::makevectors (E (G->self)->mangle);
		game::self ().set (&qfields::ad_movedir2, G->v_forward);
	}
	else
	{
		game::self ().set (&qfields::ad_movedir2, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (E (G->self)->angles.y == 0.0f)
	{
		QSETF (G->self, fld::angles_y, 514585, 360.0f);
	}
	qc::ad_InitTrigger (game::self ());
	if (!QI (E (G->self)->speed))
	{
		game::self ().set (&qfields::speed, 200.0f);
	}
	if (!QI (E (G->self)->height))
	{
		game::self ().set (&qfields::height, 200.0f);
	}
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) |
	                           (int)qk::ad_TRIG_NODAMAGE));
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_monsterjump_fire));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_bmodel_anytouch));
	qc::ad_trigger_bmodel_setup ();
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		game::self ().set (&qfields::ad_angletarget, E (G->self)->target);
		game::self ().set (&qfields::nextthink, (G->time + 1.0f) + qbi::random ());
		game::self ().set (&qfields::think, game::Fn (fnum::ad_TargetMovedirReturn));
	}
}

// ad/ad_triggers.qc:2954
void ad_trigger_drolejump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_drolejump);
	game::self ().set (&qfields::noise1, qstr::monster_drole);
	qc::ad_trigger_monsterjump ();
}

// ad/ad_triggers.qc:2975
void ad_trigger_monsterturret_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterturret_fire);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// trigger_once functionality
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// ONLY Monsters!
	if (!QI ((float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	// Dead things cannot be turrets!
	if (E (E (G->self)->ad_bmodel_act)->health < 1.0f)
	{
		return;
	}
	// Already a turret!?!
	if (E (E (G->self)->ad_bmodel_act)->ad_movespeed < 0.0f)
	{
		return;
	}
	// This is a combat node only
	if (!E (E (G->self)->ad_bmodel_act)->enemy)
	{
		return;
	}
	// Already using a turret position
	if (E (E (G->self)->ad_bmodel_act)->ad_turretactive)
	{
		return;
	}
	// Only works if got range attack
	if (!E (E (G->self)->ad_bmodel_act)->ad_th_missile)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
	{
		if (QI (QCPP_SNE (E (G->self)->noise1, E (E (G->self)->ad_bmodel_act)->classname)))
		{
			return;
		}
	}
	int ad_tself = G->self.ofs ();
	G->self = E (G->self)->ad_bmodel_act;
	G->other = Ent (ad_tself);
	float t0 = qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (t0 && F (OFS_RETURN))
	{
		game::self ().set (&qfields::ad_turretactive, G->other);
	}
	G->self = Ent (ad_tself);
	if (E (G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		QCALLD (E (G->self)->ad_estate_off);
	}
}

// ad/ad_triggers.qc:3010
void ad_trigger_monsterturret ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterturret);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGMONTURRET);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	if (E (G->self)->angles.y == 0.0f)
	{
		QSETF (G->self, fld::angles_y, 514703, 360.0f);
	}
	qc::ad_InitTrigger (game::self ());
	if (E (G->self)->count < 0.0f)
	{
		game::self ().set (&qfields::count, -1.0f);
	}
	else
	{
		if (E (G->self)->count == 0.0f || E (G->self)->count > 1.0f)
		{
			game::self ().set (&qfields::count, 0.25f);
		}
	}
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) |
	                           (int)qk::ad_TRIG_NODAMAGE));
	game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_monsterturret_fire));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_bmodel_anytouch));
	qc::ad_trigger_bmodel_setup ();
}

// ad/ad_triggers.qc:3055
void ad_trigger_hurt_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_hurt_fire);
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (E (G->self)->ad_bmodel_act)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	float t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_HURTMONSTER);
	if (t0 && (t0 != 0.0f) && !(float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_MONSTER))
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_HURTFALLING) != 0.0f)
	{
		if (!(float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_MONSTER) &&
		    !(float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_CLIENT))
		{
			return;
		}
		if ((float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			return;
		}
		if (E (E (G->self)->ad_bmodel_act)->health < 1.0f)
		{
			return;
		}
		if (qbi::fabs (E (E (G->self)->ad_bmodel_act)->velocity.z) < E (G->self)->speed)
		{
			return;
		}
	}
	if (qc::ad_trigger_check_body (Ent (QI (E (G->self)->ad_bmodel_act.bits ())), qk::ad_DEAD_EXPLODE) != 0.0f)
	{
		return;
	}
	t0 = (float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_CLIENT);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (E (G->self)->ad_bmodel_act)->flags & (int)qk::FL_GODMODE);
	}
	if (t0 && t1)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + E (G->self)->wait);
	float t90 = qc::ad_trigger_dmgquery (game::self ());
	game::self ().set (&qfields::dmg, t90);
	qc::ad_T_Damage (Ent (QI (E (G->self)->ad_bmodel_act.bits ())), G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
}

// ad/ad_triggers.qc:3088
void ad_trigger_hurt_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_hurt_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	qc::ad_trigger_spawn_bubbles (self);
}

// ad/ad_triggers.qc:3099
void ad_trigger_hurt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_hurt);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// Check mod version correct
	if (qc::ad_check_bmodel_modver (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGHURT);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	// Setup default dmg
	qc::ad_trigger_dmgsetup (game::self (), 5.0f);
	if (E (G->self)->wait <= 0.0f)
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_SPAWNBUBBLES) != 0.0f)
	{
		qc::ad_trigger_setup_bubbles (game::self ());
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_HURTFALLING) && (E (G->self)->speed < 1.0f))
	{
		game::self ().set (&qfields::speed, 300.0f);
	}
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_ALWAYTOUCH) |
	                           (int)qk::ad_TRIG_NODAMAGE));
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_trigger_hurt_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_trigger_bmodel_off));
	game::self ().set (&qfields::ad_estate_disable, game::Fn (fnum::ad_trigger_bmodel_disable));
	if (E (G->self)->dmg > 0.0f)
	{
		game::self ().set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_hurt_fire));
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_bmodel_anytouch));
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_triggers.qc:3162
void ad_trigger_heal_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_heal_touch);
	const Ent self = game::self ();
	// Function off/disabled
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// Touch blocked (temporary)
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// Only works with clients
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	// Cannot heal, target is dead
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	// Run out of health
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + self->wait);
	if (!QI (qc::ad_T_Heal (G->other, self->healamount, 0.0f)))
	{
		return;
	}
	qc::sound (G->other, qk::CHAN_BODY, self->noise, self->volume, qk::ATTN_NORM);
	if (self->max_health > 0.0f)
	{
		self.set (&qfields::health, self->health - self->healamount);
	}
	if (self->health < 1.0f)
	{
		if (self->lip < 2.0f)
		{
			qc::ad_centerprint (G->other, self->ad_message2);
		}
		if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
		{
			qc::ad_trigger_strs (self->ad_target2, G->other);
			self.set (&qfields::ad_target2, qstr::empty);
		}
		qc::ad_entity_state_off ();
		return;
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		qc::ad_trigger_strs (self->target, G->other);
		self.set (&qfields::target, qstr::empty);
	}
	if (!QI (self->lip))
	{
		qc::ad_centerprint (G->other, self->message);
	}
}

// ad/ad_triggers.qc:3199
void ad_trigger_heal_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_heal_on);
	if (self->health > 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
		qc::ad_trigger_spawn_bubbles (self);
	}
}

// ad/ad_triggers.qc:3212
void ad_trigger_heal_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_heal_reset);
	if (E (G->self)->max_health > 0.0f)
	{
		game::self ().set (&qfields::health, E (G->self)->max_health);
		if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
		{
			game::self ().set (&qfields::target, E (G->self)->noise1);
		}
		if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
		{
			game::self ().set (&qfields::ad_target2, E (G->self)->noise2);
		}
		QCALLD (E (G->self)->ad_estate_on);
	}
}

// ad/ad_triggers.qc:3224
void ad_trigger_heal ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_heal);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_TRIGHEAL);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (game::self ());
	switch (qcpp_case (E (G->self)->sounds))
	{
		case 2:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL25));
			break;
		case 3:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL100));
			break;
		case 4:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_RESPAWN));
			break;
		default:
			if ((E (G->self)->sounds == 5.0f) && QCPP_SEQ (E (G->self)->noise, qstr::empty))
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL15));
			}
			else
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_HEAL15));
			}
			break;
	}
	bi::precache_sound (E (G->self)->noise);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_SPAWNBUBBLES) != 0.0f)
	{
		qc::ad_trigger_setup_bubbles (game::self ());
	}
	// Default trigger time
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	// Quantity to heal each touch trigger
	if (E (G->self)->healamount < 1.0f)
	{
		game::self ().set (&qfields::healamount, 10.0f);
	}
	// Default max healing
	if (!QI (E (G->self)->max_health))
	{
		game::self ().set (&qfields::max_health, 50.0f);
	}
	if ((E (G->self)->max_health > 0.0f) && (E (G->self)->max_health < E (G->self)->healamount))
	{
		game::self ().set (&qfields::healamount, E (G->self)->max_health);
	}
	// max < 0 = Infinite healing
	if (E (G->self)->max_health < 0.0f)
	{
		game::self ().set (&qfields::health, 100.0f);
		// Reset total ready
	}
	else
	{
		game::self ().set (&qfields::health, E (G->self)->max_health);
	}
	if (QCPP_SNOT (E (G->self)->message))
	{
		game::self ().set (&qfields::message, qstr::you_feel_the_effects_of_the);
	}
	if (QCPP_SNOT (E (G->self)->ad_message2))
	{
		game::self ().set (&qfields::ad_message2, qstr::the_healing_pool_has_expired);
	}
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		game::self ().set (&qfields::noise1, E (G->self)->target);
	}
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		game::self ().set (&qfields::noise2, E (G->self)->ad_target2);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_trigger_heal_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_trigger_bmodel_off));
	game::self ().set (&qfields::ad_estate_disable, game::Fn (fnum::ad_trigger_bmodel_disable));
	game::self ().set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trigger_heal_reset));
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_heal_touch));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_triggers.qc:3294
void ad_trigger_tsound_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_tsound_touch);
	// Function off/disabled
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// Touch blocked (temporary)
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// Only works with clients
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	// other is dead
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	if (E (G->other)->ad_touchedliquid < G->time)
	{
		qc::sound (G->other, qk::CHAN_BODY, self->noise, self->volume, qk::ATTN_NORM);
	}
	G->other.set (&qfields::ad_touchedliquid, G->time + 0.100000001f);
	G->other.set (&qfields::ad_touchedsound, self->noise1);
	self.set (&qfields::ad_attack_finished, G->time + 0.0500000007f);
}

// ad/ad_triggers.qc:3309
void ad_trigger_tsound_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_tsound_on);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	QSETV3 (self, fld::origin_x, 515185, self->oldorigin);
	self.set (&qfields::alpha, self->ad_water_alpha);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_TSOUNDWGEO) != 0.0f)
	{
		bi::setmodel (self, self->mdl);
	}
}

// ad/ad_triggers.qc:3323
void ad_trigger_tsound_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_tsound_fade);
	self.set (&qfields::lip, self->speed - ((G->time - self->ltime) / self->speed));
	self.set (&qfields::alpha, self->lip * (self->ad_water_alpha / self->speed));
	QSETF (self, fld::origin_z, 515218, self->origin.z - (self->speed * self->yaw_speed));
	if (self->alpha <= 0.0f)
	{
		self.set (&qfields::alpha, 0.00999999978f);
		// Make sure no model
		self.set (&qfields::modelindex, 0.0f);
		self.set (&qfields::model, qstr::empty);
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		return;
	}
	// self.nextthink = time + ad_FADEMODEL_TIME;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// ad/ad_triggers.qc:3344
void ad_trigger_tsound_drain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_tsound_drain);
	qc::sound (self, qk::CHAN_AUTO, Str (QI (E (self->owner)->noise2.bits ())), E (self->owner)->volume, qk::ATTN_NORM);
}

// ad/ad_triggers.qc:3348
void ad_trigger_tsound_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_tsound_disable);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_TSOUNDDRAIN) != 0.0f)
	{
		self.set (&qfields::ltime, G->time);
		self.set (&qfields::think, game::Fn (fnum::ad_trigger_tsound_fade));
		// self.nextthink = time + ad_FADEMODEL_TIME;
		self.set (&qfields::nextthink, G->time + 0.00999999978f);
		self->ad_sound_emitter.set (&qfields::think, game::Fn (fnum::ad_trigger_tsound_drain));
		self->ad_sound_emitter.set (&qfields::nextthink, G->time + self->super_time);
	}
}

// ad/ad_triggers.qc:3367
void ad_trigger_tsound_syncalpha ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_tsound_syncalpha);
	if (E (G->self)->ad_water_alpha > 0.0f)
	{
		game::self ().set (&qfields::alpha, E (G->self)->ad_water_alpha);
	}
	else if (G->ad_liquid_alpha > 0.0f)
	{
		game::self ().set (&qfields::alpha, G->ad_liquid_alpha);
	}
	else
	{
		game::self ().set (&qfields::alpha, 1.0f);
	}
	game::self ().set (&qfields::ad_water_alpha, E (G->self)->alpha);
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF)))
	{
		QCALLD (E (G->self)->ad_estate_on);
	}
}

// ad/ad_triggers.qc:3379
void ad_trigger_touchsound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_touchsound);
	const Ent self = game::self ();
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGTSOUND);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (self);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 1.5f);
	}
	if (!QI (self->yaw_speed))
	{
		self.set (&qfields::yaw_speed, 0.0500000007f);
	}
	if (self->super_time < 0.100000001f)
	{
		self.set (&qfields::super_time, 0.100000001f);
	}
	self.set (&qfields::ad_attack_finished, 0.0f);
	self.set (&qfields::oldorigin, self->origin);
	if (self->sounds < 1.0f)
	{
		self.set (&qfields::sounds, 1.0f);
	}
	switch (qcpp_case (self->sounds))
	{
		case 1:
			if (QCPP_SEQ (self->noise, qstr::empty))
			{
				self.set (&qfields::noise, qstr::player_inh2o_wav);
			}
			if (QCPP_SEQ (self->noise1, qstr::empty))
			{
				self.set (&qfields::noise1, qstr::misc_outwater_wav);
			}
			break;
		case 2:
			if (QCPP_SEQ (self->noise, qstr::empty))
			{
				self.set (&qfields::noise, qstr::player_slimbrn2_wav);
			}
			if (QCPP_SEQ (self->noise1, qstr::empty))
			{
				self.set (&qfields::noise1, qstr::misc_outwater_wav);
			}
			break;
		case 3:
			if (QCPP_SEQ (self->noise, qstr::empty))
			{
				self.set (&qfields::noise, qstr::player_inlava_wav);
			}
			if (QCPP_SEQ (self->noise1, qstr::empty))
			{
				self.set (&qfields::noise1, qstr::misc_outwater_wav);
			}
			break;
	}
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
	}
	if (QCPP_SEQ (self->noise1, qstr::empty))
	{
		self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
	}
	bi::precache_sound (self->noise);
	bi::precache_sound (self->noise1);
	qc::ad_trigger_bmodel_volume (self, 1.0f);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_TSOUNDDRAIN) != 0.0f)
	{
		if (QCPP_SEQ (self->noise2, qstr::empty))
		{
			self.set (&qfields::noise2, qstr::ambience_liquid_drain_wav);
		}
		bi::precache_sound (self->noise2);
		self.set (&qfields::ad_sound_emitter, bi::spawn ());
		self->ad_sound_emitter.set (&qfields::owner, G->self);
		float t0 = self->ad_sound_emitter.bits ();
		glm::vec3 v0 = qc::ad_bmodel_origin (G->self) + glm::vec3 (0.0f, 0.0f, 32.0f);
		QSETV3 (QI (t0), fld::origin_x, 515407, v0);
		self->ad_sound_emitter.set (&qfields::solid, qk::SOLID_NOT);
		self->ad_sound_emitter.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setmodel (self->ad_sound_emitter, Str (G->ad_MODEL_EMPTY));
		bi::setorigin (self->ad_sound_emitter, E (self->ad_sound_emitter)->origin);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_trigger_tsound_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_trigger_bmodel_off));
	self.set (&qfields::ad_estate_disable, game::Fn (fnum::ad_trigger_tsound_disable));
	self.set (&qfields::touch, game::Fn (fnum::ad_trigger_tsound_touch));
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (self->ad_estate_off);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_trigger_tsound_syncalpha));
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
}

// ad/ad_triggers.qc:3463
void ad_trigger_void_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_void_touch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->other)->ad_classtype == qk::ad_CT_PARTICLE)
	{
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_PROJHAZARD)
	{
		qc::ad_HazardProjectile_Finished (G->other);
		return;
	}
	if (qc::ad_trigger_check_body (G->other, qk::ad_DEAD_REMOVE) != 0.0f)
	{
		return;
	}
	float t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_VOIDNOCLIENT);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1)
	{
		return;
	}
	t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_VOIDNOMONSTER);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER);
	}
	if (t0 && t1)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_VOIDNOAMMO) != 0.0f)
	{
		if (E (G->other)->ad_classgroup == qk::ad_CG_PROJALL)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_PROJSHELLS)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_PROJNAILS)
		{
			return;
		}
		// Rocket+Homing
		if (E (G->other)->ad_classgroup == qk::ad_CG_PROJROCKETS)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_PROJGRENADES)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_PROJCELLS)
		{
			return;
		}
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_VOIDNOGG) &&
	    (E (G->other)->ad_classgroup == qk::ad_CG_MINIONEGG))
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_VOIDNOTEMP) &&
	    (E (G->other)->ad_classgroup == qk::ad_CG_TEMPENT))
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_VOIDNOITEM) != 0.0f)
	{
		if (E (G->other)->ad_classgroup == qk::ad_CG_WEAPON)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_AMMOITEM)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_ARMOR)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_KEY)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_RUNE)
		{
			return;
		}
		if (E (G->other)->ad_classgroup == qk::ad_CG_ARTIFACT)
		{
			return;
		}
	}
	G->other.set (&qfields::ad_touchedvoid, 1.0f);
	t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER);
	}
	if (t0 || t1)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->other)->health + 8.0f, qk::ad_NOARMOR);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_PROJALL)
	{
		qc::ad_entity_remove (G->other, 0.100000001f);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_PROJSHELLS)
	{
		qc::ad_entity_remove (G->other, 0.100000001f);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_PROJNAILS)
	{
		qc::ad_entity_remove (G->other, 0.100000001f);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_PROJROCKETS)
	{
		qc::ad_entity_remove (G->other, 0.100000001f);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_PROJGRENADES)
	{
		qc::ad_entity_remove (G->other, 0.100000001f);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_PROJCELLS)
	{
		qc::ad_entity_remove (G->other, 0.100000001f);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_MINIONEGG)
	{
		qc::ad_entity_remove (G->other, 0.100000001f);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_TEMPENT)
	{
		qc::ad_entity_remove (G->other, 0.100000001f);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_WEAPON)
	{
		qc::ad_entity_hide (G->other);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_AMMOITEM)
	{
		qc::ad_entity_hide (G->other);
		if (!E (G->other)->ad_attachment)
		{
			return;
		}
		qc::ad_entity_hide (Ent (QI (E (G->other)->ad_attachment.bits ())));
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_ARMOR)
	{
		qc::ad_entity_hide (G->other);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_KEY)
	{
		qc::ad_entity_hide (G->other);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_RUNE)
	{
		qc::ad_entity_hide (G->other);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_ARTIFACT)
	{
		qc::ad_entity_hide (G->other);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_MISCENT)
	{
		qc::ad_entity_hide (G->other);
		return;
	}
	if (E (G->other)->ad_classgroup == qk::ad_CG_BREAKABLE)
	{
		qc::ad_entity_hide (G->other);
	}
}

// ad/ad_triggers.qc:3531
void ad_trigger_void (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_void);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGVOID);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	qc::ad_InitTrigger (self);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::touch, game::Fn (fnum::ad_trigger_void_touch));
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
