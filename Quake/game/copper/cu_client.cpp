// cu_client.cpp -- the game code of QuakeC's copper/cu_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_player.h"
#include "decls/copper_cu_t.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_client.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int items = 58;
constexpr int cu_lifetime_finished = 4342;
constexpr int classname = 28;
constexpr int frags = 49;
constexpr int cu_svflags = 4308;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_SetChangeParms = 22148;
constexpr int cu_SetNewParms = 22149;
constexpr int cu_SetCoopParms = 22150;
constexpr int cu_DecodeLevelParms = 22151;
constexpr int cu_autosave = 22152;
constexpr int cu_get_closest_client = 22153;
constexpr int cu_get_next_client = 22154;
constexpr int cu_TransferKeys = 22155;
constexpr int cu_set_respawn_delay = 22156;
constexpr int cu_clear_respawning_flag_do = 22157;
constexpr int cu_clear_respawning_flag = 22158;
constexpr int cu_restart = 22159;
constexpr int cu_respawn = 22160;
constexpr int cu_NextCoopStart = 22161;
constexpr int cu_SelectSpawnPoint = 22162;
constexpr int cu_PutClientInServer = 22163;
constexpr int cu_NextLevel = 22164;
constexpr int cu_IntermissionThink = 22167;
constexpr int cu_PlayerDeathThink = 22168;
constexpr int cu_WaterTest = 22170;
constexpr int cu_ClientObituary = 22175;
constexpr int cu_info_player_start = 22176;
constexpr int cu_info_player_start2 = 22177;
constexpr int cu_info_player_start_test = 22178;
constexpr int cu_testplayerstart = 22179;
constexpr int cu_info_player_deathmatch = 22180;
constexpr int cu_coop_lock = 22181;
constexpr int cu_coop_enable = 22182;
constexpr int cu_info_player_coop = 22183;
constexpr int cu_SUB_Null = 21828;
constexpr int cu_player_stand1 = 22184;
constexpr int cu_player_pain = 22248;
constexpr int cu_PlayerDie = 22254;
constexpr int cu_execute_changelevel = 22486;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm accepts {56626}; // " accepts "
constexpr game::StrImm all_players_have_died_nl {75874}; // "All players have died\n"
constexpr game::StrImm ate_2_loads_of {56618}; // " ate 2 loads of "
constexpr game::StrImm ate_a_lavaball_nl {56609}; // " ate a lavaball\n"
constexpr game::StrImm becomes_bored_with_life_nl {56637}; // " becomes bored with life\n"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm blew_up_nl {56668}; // " blew up\n"
constexpr game::StrImm burst_into_flames_nl {56682}; // " burst into flames\n"
constexpr game::StrImm can_t_exist_on_slime_alone {56680}; // " can't exist on slime alone\n"
constexpr game::StrImm changelevel {75876}; // "changelevel "
constexpr game::StrImm checks_their_glasses_nl {75908}; // " checks their glasses\n"
constexpr game::StrImm chewed_on {56616}; // " chewed on "
constexpr game::StrImm cratered_nl {75912}; // " cratered\n"
constexpr game::StrImm died_nl {56685}; // " died\n"
constexpr game::StrImm discharges_into_the_water_nl {75905}; // " discharges into the water\n"
constexpr game::StrImm e1m1 {56156}; // "e1m1"
constexpr game::StrImm e2m1 {56556}; // "e2m1"
constexpr game::StrImm e3m1 {56557}; // "e3m1"
constexpr game::StrImm e4m1 {56558}; // "e4m1"
constexpr game::StrImm eats {56622}; // " eats "
constexpr game::StrImm everyone_is_dead {75878}; // "Everyone is dead!"
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm explobox {75710}; // "explobox"
constexpr game::StrImm fell_to_their_death_nl {75913}; // " fell to their death\n"
constexpr game::StrImm fireball {55310}; // "fireball"
constexpr game::StrImm from {75872}; // " from "
constexpr game::StrImm func_void {75708}; // "func_void"
constexpr game::StrImm gets_a_frag_for_the_other {56641}; // " gets a frag for the other team\n"
constexpr game::StrImm got_the_chop_from {75910}; // " got the chop from "
constexpr game::StrImm gulped_a_load_of_slime_nl {56679}; // " gulped a load of slime\n"
constexpr game::StrImm info_player_coop {55342}; // "info_player_coop"
constexpr game::StrImm info_player_coop_notyet {75915}; // "info_player_coop_notyet"
constexpr game::StrImm info_player_deathmatch {56544}; // "info_player_deathmatch"
constexpr game::StrImm info_player_start {56503}; // "info_player_start"
constexpr game::StrImm info_player_start2 {56550}; // "info_player_start2"
constexpr game::StrImm info_player_start_test {75893}; // "info_player_start_test"
constexpr game::StrImm is_down {75902}; // " is down!"
constexpr game::StrImm is_down_nl_there_s_no {75901}; // " is down -\nthere's no one left but you!"
constexpr game::StrImm is_no_rocket_surgeon_nl {75907}; // " is no rocket surgeon\n"
constexpr game::StrImm loses_another_friend_nl {56642}; // " loses another friend\n"
constexpr game::StrImm maps_start_bsp {53881}; // "maps/start.bsp"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm mows_down_a_teammate_nl {56639}; // " mows down a teammate\n"
constexpr game::StrImm n5_seconds_added_to_respawn_delay {75873}; // "5 seconds added to respawn delay\n"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_eyes_mdl {56552}; // "progs/eyes.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm r_skyfog {75895}; // "r_skyfog"
constexpr game::StrImm registered {51097}; // "registered"
constexpr game::StrImm respawned_nl {75890}; // " respawned\n"
constexpr game::StrImm respawning_flag_cleared_nl {75875}; // "RESPAWNING flag cleared\n"
constexpr game::StrImm rides {56624}; // " rides "
constexpr game::StrImm rocket_jumps_into_the_next_world {75906}; // " rocket-jumps into the next world\n"
constexpr game::StrImm s {54571}; // "s"
constexpr game::StrImm s_boomstick_nl {56617}; // "'s boomstick\n"
constexpr game::StrImm s_buckshot_nl {56619}; // "'s buckshot\n"
constexpr game::StrImm s_discharge_nl {56652}; // "'s discharge\n"
constexpr game::StrImm s_grenade_nl {56651}; // "'s grenade\n"
constexpr game::StrImm s_pineapple_nl {56623}; // "'s pineapple\n"
constexpr game::StrImm s_rocket_nl {56625}; // "'s rocket\n"
constexpr game::StrImm s_shaft_nl {56627}; // "'s shaft\n"
constexpr game::StrImm s_telefrag_nl {56632}; // "'s telefrag\n"
constexpr game::StrImm satan_s_power_deflects {56631}; // "Satan's power deflects "
constexpr game::StrImm selectspawnpoint_no_info_player_start_on {75894}; // "SelectSpawnPoint: no info_player_start on level"
constexpr game::StrImm selectspawnpoint_no_info_player_start_or {
    75892}; // "SelectSpawnPoint: no info_player_start or info_player_coo..."
constexpr game::StrImm sleeps_with_the_fishes_nl {56677}; // " sleeps with the fishes\n"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm sucks_it_down_nl {56678}; // " sucks it down\n"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
constexpr game::StrImm the {68194}; // "the"
constexpr game::StrImm this_map_does_not_support_deathmatch {75891}; // "This map does not support deathmatch! (no spawn points)\n"
constexpr game::StrImm trap_shooter {56606}; // "trap_shooter"
constexpr game::StrImm trap_spikeshooter {56608}; // "trap_spikeshooter"
constexpr game::StrImm tried_to_leave_nl {56610}; // " tried to leave\n"
constexpr game::StrImm tries_to_put_the_pin_back {56634}; // " tries to put the pin back in\n"
constexpr game::StrImm trigger_changelevel {55380}; // "trigger_changelevel"
constexpr game::StrImm trigger_void {75903}; // "trigger_void"
constexpr game::StrImm turned_into_hot_slag_nl {56683}; // " turned into hot slag\n"
constexpr game::StrImm visits_the_volcano_god_nl {56684}; // " visits the Volcano God\n"
constexpr game::StrImm was_axe_murdered_by {75909}; // " was axe-murdered by "
constexpr game::StrImm was_gibbed_by {56650}; // " was gibbed by "
constexpr game::StrImm was_lost_to_the_void_nl {75904}; // " was lost to the void\n"
constexpr game::StrImm was_nailed_by {56620}; // " was nailed by "
constexpr game::StrImm was_punctured_by {56621}; // " was punctured by "
constexpr game::StrImm was_spiked_nl {56607}; // " was spiked\n"
constexpr game::StrImm was_squished_nl {56669}; // " was squished\n"
constexpr game::StrImm was_telefragged_by {56629}; // " was telefragged by "
constexpr game::StrImm was_uninsured_nl {75911}; // " was uninsured\n"
constexpr game::StrImm you_can_respawn_in_second {75888}; // "You can respawn in . second!"
constexpr game::StrImm you_can_respawn_in_seconds {75879}; // "You can respawn in .. seconds"
constexpr game::StrImm you_can_respawn_in_seconds_2 {75880}; // "You can respawn in . seconds"
constexpr game::StrImm you_can_respawn_in_seconds_3 {75881}; // "You can respawn in . seconds"
constexpr game::StrImm you_can_respawn_in_seconds_4 {75882}; // "You can respawn in . seconds"
constexpr game::StrImm you_can_respawn_in_seconds_5 {75883}; // "You can respawn in . seconds"
constexpr game::StrImm you_can_respawn_in_seconds_6 {75884}; // "You can respawn in . seconds"
constexpr game::StrImm you_can_respawn_in_seconds_7 {75885}; // "You can respawn in . seconds"
constexpr game::StrImm you_can_respawn_in_seconds_8 {75886}; // "You can respawn in . seconds"
constexpr game::StrImm you_can_respawn_in_seconds_9 {75887}; // "You can respawn in . seconds"
constexpr game::StrImm you_cannot_respawn_yet {75889}; // "You cannot respawn yet"
constexpr game::StrImm you_didn_t_make_it {75877}; // "You didn't make it!"
constexpr game::StrImm you_got {53995}; // "You got "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_client.qc:15
void cu_SetChangeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SetChangeParms);
	if (G->cu_reset_flag != 0.0f)
	{
		qc::setspawnparms (G->self);
		return;
	}
	if (E (G->self)->health <= 0.0f)
	{
		qc::cu_SetNewParms ();
		return;
	}
	QSETF (G->self, fld::items, 795394, E (G->self)->items - (float)((int)E (G->self)->items & (int)8257536.0f));
	if (G->coop == 1.0f)
	{
		int cu_pl = bi::nextent (G->world).ofs ();
		while (frame.turn () && ((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f))
		{
			QSETF (G->self,
			       fld::items,
			       795409,
			       (float)((int)E (G->self)->items | (int)(float)((int)E (cu_pl)->items & (int)qk::cu_IT_WEAPONS)));
			cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
		}
	}
	float t90 = qc::cu_min (E (G->self)->health, E (G->self)->max_health);
	game::self ().set (&qfields::health, t90);
	// nightmare players get just enough not to crater
	if (G->cu_skill == 3.0f)
	{
		float t91 = qc::cu_max (E (G->self)->health, 10.0f);
		game::self ().set (&qfields::health, t91);
	}
	else
	{
		float t92 = qc::cu_max (E (G->self)->health, 50.0f);
		game::self ().set (&qfields::health, t92);
	}
	G->parm1 = E (G->self)->items;
	G->parm2 = E (G->self)->health;
	G->parm3 = E (G->self)->armorvalue;
	if (((G->cu_skill < 2.0f) && (E (G->self)->ammo_shells < 25.0f)) && E (G->self)->ammo_nails < 50.0f)
	{
		G->parm4 = qc::cu_max (E (G->self)->ammo_shells, qbi::floor ((50.0f - E (G->self)->ammo_nails) / 2.0f));
	}
	else
	{
		G->parm4 = E (G->self)->ammo_shells;
	}
	G->parm5 = E (G->self)->ammo_nails;
	G->parm6 = E (G->self)->ammo_rockets;
	G->parm7 = E (G->self)->ammo_cells;
	G->parm8 = E (G->self)->weapon;
	G->parm9 = E (G->self)->armortype;
}

// copper/cu_client.qc:76
void cu_SetNewParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SetNewParms);
	// parm1 = cu_IT_SHOTGUN | cu_IT_AXE;
	G->parm1 = 4097.0f;
	G->parm2 = 100.0f;
	G->parm4 = 25.0f;
	G->parm8 = qk::IT_SHOTGUN;
	G->parm3 = 0.0f;
	G->parm5 = 0.0f;
	G->parm6 = 0.0f;
	G->parm7 = 0.0f;
	G->parm9 = 0.0f;
}

// copper/cu_client.qc:93
void cu_SetCoopParms (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SetCoopParms);
	G->parm1 = (float)((int)self->items & (int)qk::cu_IT_WEAPONS);
	G->parm2 = 100.0f;
	G->parm4 = qc::cu_max (25.0f, self->ammo_shells);
	if ((float)((int)G->parm1 & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
	{
		G->parm8 = qk::IT_SUPER_SHOTGUN;
	}
	else
	{
		G->parm8 = qk::IT_SHOTGUN;
	}
	G->parm3 = 0.0f;
	G->parm5 = self->ammo_nails;
	G->parm6 = 0.0f;
	G->parm7 = 0.0f;
	G->parm9 = 0.0f;
}

// copper/cu_client.qc:111
void cu_DecodeLevelParms (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DecodeLevelParms);
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_start_bsp))
	{
		// take away all stuff on starting new episode
		qc::cu_SetNewParms ();
	}
	self.set (&qfields::items, G->parm1);
	self.set (&qfields::health, G->parm2);
	self.set (&qfields::armorvalue, G->parm3);
	self.set (&qfields::ammo_shells, G->parm4);
	self.set (&qfields::ammo_nails, G->parm5);
	self.set (&qfields::ammo_rockets, G->parm6);
	self.set (&qfields::ammo_cells, G->parm7);
	self.set (&qfields::armortype, G->parm9);
	if (!QI (qc::cu_W_Select (self, G->parm8)))
	{
		qc::cu_W_SelectBestWeapon (self);
	}
	qc::cu_armor_set_type (self);
}

// copper/cu_client.qc:135
void cu_autosave (Ent, Str)
{
	const FnFrame frame (fnum::cu_autosave);
	// QVR: our autosave (vr_copper_bridge.qc), not a save over a named slot
	qc::VR_CU_Autosave ();
}

// copper/cu_client.qc:165
Ent cu_get_closest_client (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_get_closest_client);
	int cu_best = I (77371); // (read before written on a path: the VM's slot)
	if ((G->coop == 0.0f) || (G->cu_clients == 1.0f))
	{
		return bi::nextent (G->world);
	}
	float cu_close = qk::cu_A_SHITLOAD;
	int cu_next = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_next)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		float cu_dist = qbi::vlen (self->origin - E (cu_next)->origin);
		if (cu_dist < cu_close)
		{
			cu_best = cu_next;
			cu_close = cu_dist;
		}
		cu_next = bi::nextent (Ent (cu_next)).ofs ();
	}
	return Ent (cu_best);
}

// copper/cu_client.qc:187
Ent cu_get_next_client (Ent cu_start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_get_next_client);
	int cu_next = bi::nextent (cu_start).ofs ();
	if ((float)((int)E (cu_next)->flags & (int)qk::FL_CLIENT) == 0.0f)
	{
		cu_next = bi::nextent (G->world).ofs ();
	}
	return Ent (cu_next);
}

// copper/cu_client.qc:208
float cu_TransferKeys (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_TransferKeys);
	float cu_give;
	if (!QI (G->coop))
	{
		return 1.0f;
	}
	float cu_silver = qc::cu_key_count_silver (self);
	float cu_gold = qc::cu_key_count_gold (self);
	if ((!cu_silver) && (!cu_gold))
	{
		return 1.0f;
	}
	int cu_recipient = qc::cu_get_next_client (self).ofs ();
	while (frame.turn () && (cu_recipient != self.ofs ()))
	{
		if (cu_silver > 0.0f)
		{
			cu_give = 16.0f - qc::cu_key_count_silver (Ent (cu_recipient));
			cu_give = qc::cu_min (cu_give, cu_silver);
			if (cu_give != 0.0f)
			{
				if ((float)((int)E (cu_recipient)->items & (int)qk::IT_KEY1) != 0.0f)
				{
					Ent (cu_recipient).set (&qfields::worldtype, E (cu_recipient)->worldtype + cu_give);
				}
				else
				{
					Ent (cu_recipient).set (&qfields::items, (float)((int)E (cu_recipient)->items | (int)qk::IT_KEY1));
					Ent (cu_recipient).set (&qfields::worldtype, E (cu_recipient)->worldtype + (cu_give - 1.0f));
				}
				cu_silver = cu_silver - cu_give;
				qc::cu_key_take_silvers (self, cu_give);
				qc::sprint (Ent (cu_recipient), qstr::you_got);
				if (cu_give > 1.0f)
				{
					qc::sprint (Ent (cu_recipient), Str (QI (bi::ftos (cu_give).bits ())));
					qc::cu_key_sprint_name (Ent (cu_recipient), 0.0f);
					qc::sprint (Ent (cu_recipient), qstr::s);
				}
				else
				{
					qc::sprint (Ent (cu_recipient), qstr::the);
					qc::cu_key_sprint_name (Ent (cu_recipient), 0.0f);
				}
				qc::sprint (Ent (cu_recipient), qstr::from);
				qc::sprint (Ent (cu_recipient), self->netname);
				qc::sprint (Ent (cu_recipient), qstr::nl);
				qc::stuffcmd (Ent (cu_recipient), qstr::bf_nl);
				qc::sound (Ent (cu_recipient), qk::CHAN_ITEM, qc::cu_key_sound (), 1.0f, qk::ATTN_NORM);
			}
		}
		if (cu_gold > 0.0f)
		{
			cu_give = 16.0f - qc::cu_key_count_gold (Ent (cu_recipient));
			cu_give = qc::cu_min (cu_give, cu_gold);
			if (cu_give != 0.0f)
			{
				if ((float)((int)E (cu_recipient)->items & (int)qk::IT_KEY2) != 0.0f)
				{
					Ent (cu_recipient).set (&qfields::worldtype, E (cu_recipient)->worldtype + (cu_give * 16.0f));
				}
				else
				{
					Ent (cu_recipient).set (&qfields::items, (float)((int)E (cu_recipient)->items | (int)qk::IT_KEY2));
					Ent (cu_recipient).set (&qfields::worldtype, E (cu_recipient)->worldtype + ((cu_give - 1.0f) * 16.0f));
				}
				cu_gold = cu_gold - cu_give;
				qc::cu_key_take_golds (self, cu_give);
				qc::sprint (Ent (cu_recipient), qstr::you_got);
				if (cu_give > 1.0f)
				{
					qc::sprint (Ent (cu_recipient), Str (QI (bi::ftos (cu_give).bits ())));
					qc::cu_key_sprint_name (Ent (cu_recipient), 1.0f);
					qc::sprint (Ent (cu_recipient), qstr::s);
				}
				else
				{
					qc::sprint (Ent (cu_recipient), qstr::the);
					qc::cu_key_sprint_name (Ent (cu_recipient), 1.0f);
				}
				qc::sprint (Ent (cu_recipient), qstr::from);
				qc::sprint (Ent (cu_recipient), self->netname);
				qc::sprint (Ent (cu_recipient), qstr::nl);
				qc::stuffcmd (Ent (cu_recipient), qstr::bf_nl);
				qc::sound (Ent (cu_recipient), qk::CHAN_ITEM, qc::cu_key_sound (), 1.0f, qk::ATTN_NORM);
			}
		}
		if ((!cu_silver) && (!cu_gold))
		{
			self.set (&qfields::worldtype, 0.0f);
			// self.items = cu_not(self.items, cu_IT_KEY1|cu_IT_KEY2);
			self.set (&qfields::items, qc::cu_not (self->items, 393216.0f));
			return 1.0f;
		}
		cu_recipient = qc::cu_get_next_client (Ent (cu_recipient)).ofs ();
	}
	self.set (&qfields::worldtype, cu_silver + (cu_gold * 16.0f));
	return 0.0f;
}

// copper/cu_client.qc:326
void cu_set_respawn_delay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_set_respawn_delay);
	self.set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	if (((G->coop != 1.0f) || G->cu_gameover) || QCPP_SEQ (G->mapname, qstr::start))
	{
		return;
	}
	if (G->cu_clientsAlive != 0.0f)
	{
		bi::bprint (qstr::n5_seconds_added_to_respawn_delay);
		G->cu_coop_time = qc::cu_max (G->time + 6.0f, G->cu_coop_time + 5.0f);
		return;
	}
	bi::bprint (qstr::all_players_have_died_nl);
	G->cu_coop_time = G->time + 2.0f;
}

// copper/cu_client.qc:345
void cu_clear_respawning_flag_do (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_clear_respawning_flag_do);
	bi::dprint (qstr::respawning_flag_cleared_nl);
	G->serverflags = qc::cu_not (G->serverflags, qk::cu_SVFL_RESPAWNING);
	bi::remove (self);
}

// copper/cu_client.qc:352
void cu_clear_respawning_flag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_clear_respawning_flag);
	int cu_e = bi::spawn ().ofs ();
	Ent (cu_e).set (&qfields::think, game::Fn (fnum::cu_clear_respawning_flag_do));
	Ent (cu_e).set (&qfields::nextthink, 2.0f);
}

// copper/cu_client.qc:360
void cu_restart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_restart);
	// notify starting autosaves not to autosave
	G->serverflags = (float)((int)G->cu_startingserverflags | (int)qk::cu_SVFL_RESPAWNING);
	// request a reset to the parms
	G->cu_reset_flag = 1.0f;
	// "change" to the same level
	bi::localcmd (qstr::changelevel);
	bi::localcmd (G->mapname);
	bi::localcmd (qstr::nl);
}

// copper/cu_client.qc:374
void cu_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_respawn);
	float t0;
	if (G->deathmatch != 0.0f)
	{
		qc::cu_CopyToBodyQueue (G->self);
		qc::cu_SetNewParms ();
		qc::cu_PutClientInServer ();
		return;
	}
	if (G->coop != 0.0f)
	{
		if ((G->coop == 1.0f) && QCPP_SNE (G->mapname, qstr::start))
		{
			if (G->cu_gameover != 0.0f)
			{
				qc::centerprint (G->self, qstr::you_didn_t_make_it);
				qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_STATIC);
				return;
			}
			if (!QI (G->cu_clientsAlive))
			{
				// timer was bumped by 5 more, wait 2
				if (G->time < G->cu_coop_time)
				{
					qc::centerprint (G->self, qstr::everyone_is_dead);
					qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_STATIC);
					return;
				}
				qc::cu_restart ();
				return;
			}
			if (G->time < G->cu_coop_time)
			{
				// don't spam it
				if (E (G->self)->cu_nextmovesound < G->time)
				{
					game::self ().set (&qfields::cu_nextmovesound, G->time + 1.0f);
					t0 = qbi::ceil (G->cu_coop_time - G->time);
					goto s795897;
				s795853:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds);
					goto s795918;
				s795857:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_2);
					goto s795918;
				s795861:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_3);
					goto s795918;
				s795865:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_4);
					goto s795918;
				s795869:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_5);
					goto s795918;
				s795873:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_6);
					goto s795918;
				s795877:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_7);
					goto s795918;
				s795881:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_8);
					goto s795918;
				s795885:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_9);
					goto s795918;
				s795889:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_second);
					goto s795918;
					for (;;)
					{
						frame.loop ();
						qc::centerprint (G->self, qstr::you_cannot_respawn_yet);
						break;
					s795897:
						if (t0 == 10.0f)
							goto s795853;
						if (t0 == 9.0f)
							goto s795857;
						if (t0 == 8.0f)
							goto s795861;
						if (t0 == 7.0f)
							goto s795865;
						if (t0 == 6.0f)
							goto s795869;
						if (t0 == 5.0f)
							goto s795873;
						if (t0 == 4.0f)
							goto s795877;
						if (t0 == 3.0f)
							goto s795881;
						if (t0 == 2.0f)
							goto s795885;
						if (t0 == 1.0f)
							goto s795889;
					}
				s795918:
					qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_STATIC);
				}
				return;
			}
		}
		qc::cu_CopyToBodyQueue (G->self);
		if (G->coop == 1.0f)
		{
			qc::cu_bprint2 (Str (QI (E (G->self)->netname.bits ())), qstr::respawned_nl);
			// lose ammo, keep weapons
			qc::cu_SetCoopParms (game::self ());
			// old 'respawn however you started the level' rules
		}
		else
		{
			qc::setspawnparms (G->self);
		}
		qc::cu_PutClientInServer ();
		return;
	}
	qc::cu_restart ();
}

// copper/cu_client.qc:470
Ent cu_NextCoopStart (Ent cu_spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_NextCoopStart);
	int cu_next = bi::find (cu_spot, fld::classname, qstr::info_player_coop).ofs ();
	if (cu_next == G->world.ofs ())
	{
		cu_next = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	}
	return Ent (cu_next);
}

// copper/cu_client.qc:486
Ent cu_SelectSpawnPoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SelectSpawnPoint);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_pcount, t0;
	int cu_spot;
	if (G->deathmatch != 0.0f)
	{
		cu_spot = G->cu_lastspawn.ofs ();
		cu_pcount = qbi::ceil (qbi::random () * 4.0f);
		for (;;)
		{
			frame.loop ();
			if (!(cu_pcount != 0.0f))
				break;
			cu_pcount = cu_pcount + -1.0f;
			cu_spot = bi::find (Ent (cu_spot), fld::classname, qstr::info_player_deathmatch).ofs ();
			if (cu_spot == G->world.ofs ())
			{
				cu_spot = bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs ();
			}
			if (!(cu_spot == G->world.ofs ()))
				continue;
			bi::error (qstr::this_map_does_not_support_deathmatch);
		}
		G->cu_lastspawn = Ent (cu_spot);
		return Ent (cu_spot);
	}
	if (G->coop != 0.0f)
	{
		G->cu_lastspawn = qc::cu_NextCoopStart (G->cu_lastspawn);
		cu_spot = G->cu_lastspawn.ofs ();
	s795988:
		frame.loop ();
		t0 = qc::cu_teleport_check_for_client (self, Ent (cu_spot));
		if (!QI (t0))
		{
		}
		else
		{
			cu_spot = qc::cu_NextCoopStart (Ent (cu_spot)).ofs ();
			if ((cu_spot != G->cu_lastspawn.ofs ()) && (cu_spot != G->world.ofs ()))
				goto s795988;
		}
		if (!cu_spot)
		{
			cu_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
		}
		if (!cu_spot)
		{
			bi::error (qstr::selectspawnpoint_no_info_player_start_or);
		}
		G->cu_lastspawn = Ent (cu_spot);
		return G->cu_lastspawn;
	}
	cu_spot = bi::find (G->world, fld::classname, qstr::info_player_start_test).ofs ();
	if (cu_spot)
	{
		return Ent (cu_spot);
	}
	// return with a rune to start
	if (G->serverflags != 0.0f)
	{
		cu_spot = G->world.ofs ();
	s796021:
		frame.loop ();
		cu_spot = bi::find (Ent (cu_spot), fld::classname, qstr::info_player_start2).ofs ();
		if (!cu_spot)
		{
		}
		else
		{
			t0 = E (cu_spot)->style == 1.0f;
			if (QI (t0))
			{
				t1 = (float)((int)E (cu_spot)->cu_jump_flag & (int)G->serverflags) == E (cu_spot)->cu_jump_flag;
			}
			if (t0 && t1)
			{
			}
			else
			{
				t0 = E (cu_spot)->style == 2.0f;
				if (QI (t0))
				{
					t1 = (float)((int)E (cu_spot)->cu_jump_flag & (int)G->serverflags) == 0.0f;
				}
				if (t0 && t1)
				{
				}
				else
				{
					t0 = E (cu_spot)->style == 0.0f;
					if (QI (t0))
					{
						t1 = (float)((int)E (cu_spot)->cu_jump_flag & (int)G->serverflags) != 0.0f;
					}
					if (!(t0 && t1))
						goto s796021;
				}
			}
		}
		if (cu_spot)
		{
			return Ent (cu_spot);
		}
	}
	cu_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	if (!cu_spot)
	{
		bi::error (qstr::selectspawnpoint_no_info_player_start_on);
	}
	return Ent (cu_spot);
}

// copper/cu_client.qc:576
void cu_PutClientInServer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PutClientInServer);
	int cu_spot = qc::cu_SelectSpawnPoint (game::self ()).ofs ();
	game::self ().set (&qfields::classname, qstr::player);
	game::self ().set (&qfields::max_health, 100.0f);
	game::self ().set (&qfields::health, E (G->self)->max_health);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_WALK);
	game::self ().set (&qfields::cu_show_hostile, 0.0f);
	game::self ().set (&qfields::flags, qk::FL_CLIENT);
	game::self ().set (&qfields::cu_customflags, 0.0f);
	game::self ().set (&qfields::cu_air_finished, G->time + 12.0f);
	// initial water damage
	game::self ().set (&qfields::dmg, 0.0f);
	game::self ().set (&qfields::cu_super_damage_finished, 0.0f);
	game::self ().set (&qfields::cu_radsuit_finished, 0.0f);
	game::self ().set (&qfields::cu_invisible_finished, 0.0f);
	// fix for dying with the ring
	game::self ().set (&qfields::cu_notrace, 0.0f);
	game::self ().set (&qfields::cu_invincible_finished, 0.0f);
	game::self ().set (&qfields::cu_invincible_time, 0.0f);
	game::self ().set (&qfields::effects, 0.0f);
	game::self ().set (&qfields::enemy, G->world);
	qc::cu_DecodeLevelParms (game::self ());
	qc::cu_SetChangeParms ();
	qc::cu_W_ResetWeaponState (game::self ());
	game::self ().set (&qfields::worldtype,
	                   (float)((int)E (G->self)->worldtype & (int)255.0f) + (E (G->world)->worldtype * 256.0f));
	if ((float)((int)E (G->self)->worldtype & (int)15.0f) != 0.0f)
	{
		game::self ().set (&qfields::items, (float)((int)E (G->self)->items | (int)qk::IT_KEY1));
	}
	if ((float)((int)E (G->self)->worldtype & (int)240.0f) != 0.0f)
	{
		game::self ().set (&qfields::items, (float)((int)E (G->self)->items | (int)qk::IT_KEY2));
	}
	game::self ().set (&qfields::cu_attack_finished, G->time);
	game::self ().set (&qfields::cu_th_pain, game::Fn (fnum::cu_player_pain));
	game::self ().set (&qfields::cu_th_die, game::Fn (fnum::cu_PlayerDie));
	game::self ().set (&qfields::deadflag, qk::DEAD_NO);
	G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
	game::self ().set (&qfields::pausetime, 0.0f);
	game::self ().set (&qfields::dmg_take, 0.0f);
	game::self ().set (&qfields::dmg_save, 0.0f);
	game::self ().set (&qfields::dmg_inflictor, G->world);
	game::self ().set (&qfields::velocity, qk::VEC_ORIGIN);
	game::self ().set (&qfields::origin, E (cu_spot)->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
	glm::vec3 v0 = E (cu_spot)->angles;
	game::self ().set (&qfields::angles, v0);
	game::self ().set (&qfields::v_angle, v0);
	// turn this way immediately
	game::self ().set (&qfields::fixangle, 1.0f);
	// don't shoot on the first frame if we clicked to spawn
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.100000001f);
	v0 = E (cu_spot)->fog_color;
	int t1 = QI (qdot (v0, v0));
	if ((E (cu_spot)->fog_density != -1.0f) || QF (t1) || (E (cu_spot)->cu_fog_sky != -1.0f))
	{
		qc::cu_fog_save (G->self, E (cu_spot)->fog_density, E (cu_spot)->fog_color, E (cu_spot)->cu_fog_sky);
	}
	else
	{
		v0 = E (G->world)->fog_color;
		t1 = QI (qdot (v0, v0));
		if ((E (G->world)->fog_density != -1.0f) || QF (t1) || (E (G->world)->cu_fog_sky != -1.0f))
		{
			qc::cu_fog_save (G->self, E (G->world)->fog_density, E (G->world)->fog_color, E (G->world)->cu_fog_sky);
		}
		else
		{
			qc::cu_fog_save (G->self, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f);
		}
	}
	if (E (G->self)->cu_fog_sky == -1.0f)
	{
		game::self ().set (&qfields::cu_fog_sky, bi::cvar (qstr::r_skyfog));
	}
	G->cu_initCleanup = 2.0f;
	bi::setmodel (G->self, qstr::progs_eyes_mdl);
	G->cu_modelindex_eyes = E (G->self)->modelindex;
	bi::setmodel (G->self, qstr::progs_player_mdl);
	G->cu_modelindex_player = E (G->self)->modelindex;
	bi::setsize (G->self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	game::playFrame (game::Fn (fnum::cu_player_stand1));
	G->cu_activator = G->self;
	qc::cu_SUB_UseEntTargets (Ent (cu_spot));
	if ((float)((int)G->serverflags & (int)qk::cu_SVFL_RESPAWNING) != 0.0f)
	{
		qc::cu_clear_respawning_flag ();
	}
	if (G->coop != 0.0f)
	{
		if (qc::cu_teleport_check_for_client (game::self (), Ent (cu_spot)) != 0.0f)
		{
			qc::cu_teleport_enter_limbo (G->self, Ent (cu_spot), 1.0f, 1.0f);
			return;
		}
		qc::cu_teleport_flash (game::self ());
	}
	else if (G->deathmatch != 0.0f)
	{
		qc::cu_teleport_flash (game::self ());
	}
	qc::cu_spawn_tdeath (E (G->self)->origin, G->self);
}

// copper/cu_client.qc:700
void cu_NextLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_NextLevel);
	int cu_o;
	if (QCPP_SEQ (G->mapname, qstr::start))
	{
		if (!QI (bi::cvar (qstr::registered)))
		{
			G->mapname = qstr::e1m1;
		}
		else if (!QI ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE1)))
		{
			G->mapname = qstr::e1m1;
			G->serverflags = (float)((int)G->serverflags | (int)qk::cu_SVFL_EPISODE1);
		}
		else if (!QI ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE2)))
		{
			G->mapname = qstr::e2m1;
			G->serverflags = (float)((int)G->serverflags | (int)qk::cu_SVFL_EPISODE2);
		}
		else if (!QI ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE3)))
		{
			G->mapname = qstr::e3m1;
			G->serverflags = (float)((int)G->serverflags | (int)qk::cu_SVFL_EPISODE3);
		}
		else if (!QI ((float)((int)G->serverflags & (int)qk::cu_SVFL_EPISODE4)))
		{
			G->mapname = qstr::e4m1;
			// cycle back to 1
			G->serverflags = G->serverflags - 7.0f;
		}
		cu_o = bi::spawn ().ofs ();
		Ent (cu_o).set (&qfields::map, G->mapname);
	}
	else
	{
		cu_o = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
		if (!cu_o)
		{
			G->mapname = qstr::start;
			cu_o = bi::spawn ().ofs ();
			Ent (cu_o).set (&qfields::map, G->mapname);
		}
	}
	G->cu_nextmap = E (cu_o)->map;
	G->cu_gameover = 1.0f;
	if (E (cu_o)->nextthink < G->time)
	{
		Ent (cu_o).set (&qfields::think, game::Fn (fnum::cu_execute_changelevel));
		Ent (cu_o).set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// copper/cu_client.qc:846
void cu_IntermissionThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_IntermissionThink);
	self.set (&qfields::flags, qc::cu_not (self->flags, qk::FL_ONGROUND));
	if (self->impulse != 0.0f)
	{
		if (self->cu_attack_finished < G->time)
		{
			if ((self->impulse == 10.0f) || (self->impulse == 14.0f))
			{
				qc::cu_move_player_to_next_intermission (self);
				self.set (&qfields::cu_attack_finished, G->time + 0.200000003f);
				QSETF (self, fld::cu_lifetime_finished, 796424, G->time + 12.0f);
			}
			else
			{
				if ((self->impulse == 12.0f) || (self->impulse == 13.0f))
				{
					qc::cu_move_player_to_previous_intermission (self);
					self.set (&qfields::cu_attack_finished, G->time + 0.200000003f);
					QSETF (self, fld::cu_lifetime_finished, 796439, G->time + 12.0f);
				}
			}
		}
		self.set (&qfields::impulse, 0.0f);
	}
	if (!QI (G->cu_intermission))
	{
		return;
	}
	if (G->time > self->cu_lifetime_finished)
	{
		qc::cu_move_player_to_next_intermission (self);
		QSETF (self, fld::cu_lifetime_finished, 796450, G->time + 6.0f);
	}
	if (G->time < G->cu_intermission_exittime)
	{
		return;
	}
	if (!self->button0 && !self->button1 && !self->button2)
	{
		if (self->wait != 0.0f)
		{
			qc::cu_ExitIntermission ();
		}
		self.set (&qfields::wait, 0.0f);
		return;
	}
	self.set (&qfields::wait, 1.0f);
}

// copper/cu_client.qc:905
void cu_PlayerDeathThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PlayerDeathThink);
	if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		float cu_forward = qbi::vlen (E (G->self)->velocity);
		cu_forward = cu_forward - 20.0f;
		if (cu_forward <= 0.0f)
		{
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		else
		{
			game::self ().set (&qfields::velocity, cu_forward * qbi::normalize (E (G->self)->velocity));
		}
	}
	if (E (G->self)->movetype != qk::MOVETYPE_NOCLIP && E (G->self)->movetype != qk::MOVETYPE_TOSS)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
	}
	if (((float)((int)E (G->self)->flags & (int)qk::FL_GODMODE)) && E (G->self)->deadflag)
	{
		qc::cu_CopyToBodyQueue (G->self);
		game::self ().set (&qfields::health, E (G->self)->max_health);
		game::self ().set (&qfields::deadflag, qk::DEAD_NO);
		G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
		game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
		game::self ().set (&qfields::cu_air_finished, G->time + 12.0f);
		// initial water damage
		game::self ().set (&qfields::dmg, 0.0f);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_WALK);
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		bi::setsize (G->self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
		game::self ().set (&qfields::flags, qk::FL_CLIENT);
		game::self ().set (&qfields::cu_customflags, 0.0f);
		game::self ().set (&qfields::effects, 0.0f);
		game::self ().set (&qfields::enemy, G->world);
		game::self ().set (&qfields::cu_show_hostile, 0.0f);
		// don't shoot on the first frame if we clicked to spawn
		game::self ().set (&qfields::cu_attack_finished, G->time + 0.100000001f);
		qc::cu_teleport_flash (game::self ());
		qc::cu_spawn_tdeath (E (G->self)->origin, G->self);
		game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
		game::self ().set (&qfields::modelindex, G->cu_modelindex_player);
		game::playFrame (game::Fn (fnum::cu_player_stand1));
		qc::cu_W_ResetWeaponState (game::self ());
		return;
	}
	if (G->time < E (G->self)->cu_lifetime_finished)
	{
		return;
	}
	if ((!E (G->self)->button0 && !E (G->self)->button1) && !E (G->self)->button2)
	{
		if (E (G->self)->wait != 0.0f)
		{
			qc::cu_respawn ();
		}
		game::self ().set (&qfields::wait, 0.0f);
		return;
	}
	game::self ().set (&qfields::wait, 1.0f);
}

// copper/cu_client.qc:1038
glm::vec3 cu_WaterTest (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_WaterTest);
	if (self->movetype == qk::MOVETYPE_NOCLIP)
	{
		return qk::VEC_ORIGIN;
	}
	float cu_wl = 0.0f;
	float cu_wt = 0.0f;
	glm::vec3 cu_waist = self->origin;
	cu_waist.z = cu_waist.z + ((self->mins.z + self->maxs.z) * 0.5f);
	float cu_wp = bi::pointcontents (cu_waist);
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		cu_wl = cu_wl + 1.0f;
		cu_wt = qc::cu_min (cu_wt, cu_wp);
	}
	cu_wp = bi::pointcontents (self->origin + self->mins);
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		cu_wl = cu_wl + 1.0f;
		cu_wt = qc::cu_min (cu_wt, cu_wp);
	}
	cu_wp = bi::pointcontents (self->origin + self->maxs);
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		cu_wl = cu_wl + 1.0f;
		cu_wt = qc::cu_min (cu_wt, cu_wp);
	}
	cu_wp = bi::pointcontents (self->origin + self->view_ofs);
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		cu_wl = cu_wl + 1.0f;
		cu_wt = qc::cu_min (cu_wt, cu_wp);
	}
	return qc::cu_Vector (qc::cu_min (3.0f, cu_wl), cu_wt, 0.0f);
}

// copper/cu_client.qc:1529
void cu_ClientObituary (Ent self, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ClientObituary);
	int cu_deathstring = I (77376); // (read before written on a path: the VM's slot)
	int cu_deathstring2 = I (77377); // (read before written on a path: the VM's slot)
	float cu_rnum = qbi::random ();
	int cu_attacker = self->enemy.ofs ();
	float t1 = QCPP_SNE (G->mapname, qstr::start);
	if ((G->coop == 1.0f) && t1)
	{
		int cu_e = bi::nextent (G->world).ofs ();
		while (frame.turn () && ((float)((int)E (cu_e)->flags & (int)qk::FL_CLIENT) != 0.0f))
		{
			if (cu_e != self.ofs ())
			{
				if (G->cu_clientsAlive == 1.0f)
				{
					bi::cu_centerprint2 (cu_e, self->netname.bits (), qstr::is_down_nl_there_s_no.id ());
				}
				else
				{
					bi::cu_centerprint2 (cu_e, self->netname.bits (), qstr::is_down.id ());
				}
			}
			cu_e = bi::nextent (Ent (cu_e)).ofs ();
		}
	}
	if (QCPP_SEQ (E (self->dmg_inflictor)->cu_type, qstr::explobox))
	{
		bi::bprint (self->netname);
		bi::bprint (qstr::space);
		bi::bprint (E (self->dmg_inflictor)->deathtype);
		bi::bprint (qstr::nl);
		return;
	}
	if (QCPP_SNE (E (cu_attacker)->deathtype, G->cu_string_null) && QCPP_SNE (E (cu_attacker)->classname, qstr::player))
	{
		bi::bprint (self->netname);
		bi::bprint (qstr::space);
		bi::bprint (E (cu_attacker)->deathtype);
		bi::bprint (qstr::nl);
		float t0 = (G->deathmatch != 0.0f) && (QCPP_SEQ (E (cu_attacker)->classname, qstr::trigger_void) ||
		                                       QCPP_SEQ (E (cu_attacker)->classname, qstr::func_void));
		if (G->deathmatch && t0)
		{
			self.set (&qfields::frags, self->frags - 1.0f);
		}
		return;
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::teledeath))
	{
		bi::bprint (self->netname);
		bi::bprint (qstr::was_telefragged_by);
		bi::bprint (E (E (cu_attacker)->owner)->netname);
		bi::bprint (qstr::nl);
		if (G->deathmatch != 0.0f)
		{
			E (cu_attacker)->owner.set (&qfields::frags, E (E (cu_attacker)->owner)->frags + 1.0f);
		}
		return;
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::trigger_void) || QCPP_SEQ (E (cu_attacker)->classname, qstr::func_void))
	{
		bi::bprint (self->netname);
		bi::bprint (qstr::was_lost_to_the_void_nl);
		if (G->deathmatch != 0.0f)
		{
			self.set (&qfields::frags, self->frags - 1.0f);
		}
		return;
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::teledeath2))
	{
		bi::bprint (qstr::satan_s_power_deflects);
		bi::bprint (self->netname);
		bi::bprint (qstr::s_telefrag_nl);
		if (G->deathmatch != 0.0f)
		{
			self.set (&qfields::frags, self->frags - 1.0f);
		}
		return;
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::player))
	{
		if (self.ofs () == cu_attacker)
		{
			QSETF (cu_attacker, fld::frags, 797496, E (cu_attacker)->frags - 1.0f);
			bi::bprint (self->netname);
			if ((self->weapon == qk::IT_LIGHTNING) && (self->waterlevel >= qk::cu_WL_WAIST))
			{
				bi::bprint (qstr::discharges_into_the_water_nl);
				return;
			}
			if (self->weapon == qk::IT_GRENADE_LAUNCHER)
			{
				bi::bprint (qstr::tries_to_put_the_pin_back);
				return;
			}
			if (self->weapon == qk::IT_ROCKET_LAUNCHER)
			{
				if (qbi::random () < 0.5f)
				{
					bi::bprint (qstr::rocket_jumps_into_the_next_world);
					return;
				}
				bi::bprint (qstr::is_no_rocket_surgeon_nl);
				return;
			}
			if (QI (QCPP_SNE (E (self->dmg_inflictor)->deathtype, G->cu_string_null)))
			{
				bi::bprint (qstr::space);
				bi::bprint (E (self->dmg_inflictor)->deathtype);
				bi::bprint (qstr::nl);
				return;
			}
			bi::bprint (qstr::becomes_bored_with_life_nl);
			return;
		}
		if ((G->teamplay == 2.0f) && (self->team > 0.0f) && (self->team == E (cu_attacker)->team))
		{
			if (cu_rnum < 0.25f)
			{
				cu_deathstring = qstr::mows_down_a_teammate_nl.id ();
			}
			else if (cu_rnum < 0.5f)
			{
				cu_deathstring = qstr::checks_their_glasses_nl.id ();
			}
			else if (cu_rnum < 0.75f)
			{
				cu_deathstring = qstr::gets_a_frag_for_the_other.id ();
			}
			else
			{
				cu_deathstring = qstr::loses_another_friend_nl.id ();
			}
			bi::bprint (E (cu_attacker)->netname);
			bi::bprint (Str (cu_deathstring));
			if (G->deathmatch != 0.0f)
			{
				Ent (cu_attacker).set (&qfields::frags, E (cu_attacker)->frags - 1.0f);
			}
			return;
		}
		if (G->deathmatch != 0.0f)
		{
			Ent (cu_attacker).set (&qfields::frags, E (cu_attacker)->frags + 1.0f);
		}
		cu_rnum = E (cu_attacker)->weapon;
		if (cu_rnum == qk::IT_AXE)
		{
			if (qbi::random () < 0.5f)
			{
				cu_deathstring = qstr::was_axe_murdered_by.id ();
			}
			else
			{
				cu_deathstring = qstr::got_the_chop_from.id ();
			}
			cu_deathstring2 = qstr::nl.id ();
		}
		if (cu_rnum == qk::IT_SHOTGUN)
		{
			cu_deathstring = qstr::chewed_on.id ();
			cu_deathstring2 = qstr::s_boomstick_nl.id ();
		}
		if (cu_rnum == qk::IT_SUPER_SHOTGUN)
		{
			cu_deathstring = qstr::ate_2_loads_of.id ();
			cu_deathstring2 = qstr::s_buckshot_nl.id ();
		}
		if (cu_rnum == qk::IT_NAILGUN)
		{
			cu_deathstring = qstr::was_nailed_by.id ();
			cu_deathstring2 = qstr::nl.id ();
		}
		if (cu_rnum == qk::IT_SUPER_NAILGUN)
		{
			cu_deathstring = qstr::was_punctured_by.id ();
			cu_deathstring2 = qstr::nl.id ();
		}
		if (cu_rnum == qk::IT_GRENADE_LAUNCHER)
		{
			cu_deathstring = qstr::eats.id ();
			cu_deathstring2 = qstr::s_pineapple_nl.id ();
			if (self->health < -40.0f)
			{
				cu_deathstring = qstr::was_gibbed_by.id ();
				cu_deathstring2 = qstr::s_grenade_nl.id ();
			}
		}
		if (cu_rnum == qk::IT_ROCKET_LAUNCHER)
		{
			cu_deathstring = qstr::rides.id ();
			cu_deathstring2 = qstr::s_rocket_nl.id ();
			if (self->health < -40.0f)
			{
				cu_deathstring = qstr::was_gibbed_by.id ();
				cu_deathstring2 = qstr::s_rocket_nl.id ();
			}
		}
		if (cu_rnum == qk::IT_LIGHTNING)
		{
			cu_deathstring = qstr::accepts.id ();
			if (E (cu_attacker)->waterlevel >= qk::cu_WL_WAIST)
			{
				cu_deathstring2 = qstr::s_discharge_nl.id ();
			}
			else
			{
				cu_deathstring2 = qstr::s_shaft_nl.id ();
			}
		}
		bi::bprint (self->netname);
		bi::bprint (Str (cu_deathstring));
		bi::bprint (E (cu_attacker)->netname);
		bi::bprint (Str (cu_deathstring2));
		return;
	}
	bi::bprint (self->netname);
	if ((float)((int)E (cu_attacker)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		bi::bprint (qstr::was_uninsured_nl);
		return;
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::explo_box))
	{
		bi::bprint (qstr::blew_up_nl);
		return;
	}
	if (((E (cu_attacker)->solid == qk::SOLID_BSP) && (cu_attacker != G->world.ofs ())) ||
	    ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_CRUSH)))
	{
		bi::bprint (qstr::was_squished_nl);
		return;
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::trap_shooter) ||
	    QCPP_SEQ (E (cu_attacker)->classname, qstr::trap_spikeshooter))
	{
		bi::bprint (qstr::was_spiked_nl);
		return;
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::fireball))
	{
		bi::bprint (qstr::ate_a_lavaball_nl);
		return;
	}
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::trigger_changelevel))
	{
		bi::bprint (qstr::tried_to_leave_nl);
		return;
	}
	if ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_DROWNING) != 0.0f)
	{
		if (qbi::random () < 0.5f)
		{
			bi::bprint (qstr::sleeps_with_the_fishes_nl);
			return;
		}
		bi::bprint (qstr::sucks_it_down_nl);
		return;
	}
	if ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_SLIME) != 0.0f)
	{
		if (qbi::random () < 0.5f)
		{
			bi::bprint (qstr::gulped_a_load_of_slime_nl);
			return;
		}
		bi::bprint (qstr::can_t_exist_on_slime_alone);
		return;
	}
	if ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_LAVA) != 0.0f)
	{
		if (self->waterlevel < qk::cu_WL_EYES)
		{
			bi::bprint (qstr::burst_into_flames_nl);
			return;
		}
		if (qbi::random () < 0.5f)
		{
			bi::bprint (qstr::turned_into_hot_slag_nl);
			return;
		}
		bi::bprint (qstr::visits_the_volcano_god_nl);
		return;
	}
	if ((float)((int)cu_dmgtype & (int)qk::cu_DMGTYPE_FALLING) != 0.0f)
	{
		if (qbi::random () < 0.5f)
		{
			bi::bprint (qstr::cratered_nl);
			return;
		}
		bi::bprint (qstr::fell_to_their_death_nl);
		return;
	}
	bi::bprint (qstr::died_nl);
}

/*cu:QUAKED info_player_start (1 0 0) (-16 -16 -24) (16 16 24) 
The normal starting point for a level. Only one is allowed. Will fire its targets when a player is spawned here, with player as activator.

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)
*/
// copper/cu_client.qc:1833
void cu_info_player_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_player_start);
	// for telefrag testing
	bi::setsize (self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	self.set (&qfields::mangle, self->angles);
	qc::cu_fog_fixKeys (self);
}

/*cu:QUAKED info_player_start2 (1 0 0) (-16 -16 -24) (16 16 24) 
Only used on start map for the return point from an episode. Will fire its targets when a player is spawned here, with player as activator.

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)
"svflags" set the bits for a specific set of runes/serverflags you want to test
"style" how to interpret svflags:
	0: player will spawn here if they have any of the runes in svflags
	1: player will only spawn here if they have all of them
	2: player will NOT spawn here if they have any of them
*/
// copper/cu_client.qc:1886
void cu_info_player_start2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_player_start2);
	// for telefrag testing
	bi::setsize (self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	self.set (&qfields::mangle, self->angles);
	qc::cu_fog_fixKeys (self);
	if (!QI (self->cu_jump_flag))
	{
		// all bits up to 21
		QSETF (self, fld::cu_svflags, 797769, 2097151.0f);
	}
	if ((self->style < 0.0f) || (self->style > 2.0f))
	{
		self.set (&qfields::style, 0.0f);
	}
}

/*cu:QUAKED info_player_start_test (1 0 0) (-16 -16 -24) (16 16 24) USE
Debug starting point for a level.  Overrides info_player_start if present and 'USE' is checked, does nothing if 'USE' is not checked. Will fire its targets when a player is spawned, here with player as activator.

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)
*/
// copper/cu_client.qc:1912
void cu_info_player_start_test (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_player_start_test);
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::mangle, self->angles);
	qc::cu_fog_fixKeys (self);
}

// copper/cu_client.qc:1921
void cu_testplayerstart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_testplayerstart);
	// back compat with old editors that use regioned compiles
	qc::cu_info_player_start_test (self);
}

/*cu:QUAKED info_player_deathmatch (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for deathmatch games

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)
*/
// copper/cu_client.qc:1933
void cu_info_player_deathmatch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_player_deathmatch);
	qc::cu_fog_fixKeys (self);
}

// copper/cu_client.qc:1940
void cu_coop_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_coop_lock);
	if (cu_unlock != 0.0f)
	{
		self.set (&qfields::classname, qstr::info_player_coop);
		return;
	}
	self.set (&qfields::classname, qstr::info_player_coop_notyet);
}

// copper/cu_client.qc:1948
void cu_coop_enable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_coop_enable);
	self.set (&qfields::classname, qstr::info_player_coop);
	self.set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
}

/*cu:QUAKED info_player_coop (1 0 1) (-16 -16 -24) (16 16 24) TRIGGER_FIRST
Potential spawning position(s) for coop games. Will fire its targets when a player is spawned here, with player as activator.

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)

TRIGGER_FIRST - this start won't be used to spawn coop players until triggered, so respawning players don't have to walk all the way back to the action
*/
// copper/cu_client.qc:1969
void cu_info_player_coop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_info_player_coop);
	self.set (&qfields::mangle, self->angles);
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::classname, qstr::info_player_coop_notyet);
		self.set (&qfields::use, game::Fn (fnum::cu_coop_enable));
	}
	self.set (&qfields::cu_lock, game::Fn (fnum::cu_coop_lock));
	qc::cu_fog_fixKeys (self);
	// for telefrag testing
	bi::setsize (self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
