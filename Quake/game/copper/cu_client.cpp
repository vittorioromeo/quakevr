// cu_client.cpp -- the game code of QuakeC's copper/cu_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int items = 58;
constexpr int cu_lifetime_finished = 4342;
constexpr int classname = 28;
constexpr int frags = 49;
constexpr int cu_svflags = 4308;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0, t1;
	int cu_pl;
	// if(cu_reset_flag)
	if (G->cu_reset_flag != 0.0f)
	{
		// setspawnparms(self);
		qc::setspawnparms (G->self);
		// return;
		return;
	}
	// if (self.health <= 0)
	if (E (G->self)->health <= 0.0f)
	{
		// cu_SetNewParms ();
		qc::cu_SetNewParms ();
		// return;
		return;
	}
	// self.items = self.items - (self.items & (
	// ) );
	t0 = E (G->self)->items - (float)((int)E (G->self)->items & (int)8257536.0f);
	t1 = QF (QCPP_ADDRESS (G->self, fld::items, 795394));
	QCPP_STOREP (QI (t1), QI (t0));
	// if (coop == 1)
	if (G->coop == 1.0f)
	{
		// cu_pl = nextent(world);
		cu_pl = bi::nextent (G->world).ofs ();
		// while (cu_pl.flags & cu_FL_CLIENT)
		for (;;)
		{
			frame.loop ();
			if (!((float)((int)E (cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f))
				break;
			// self.items |= cu_pl.items & cu_IT_WEAPONS;
			t0 = (float)((int)E (G->self)->items | (int)(float)((int)E (cu_pl)->items & (int)G->cu_IT_WEAPONS));
			t1 = QF (QCPP_ADDRESS (G->self, fld::items, 795409));
			QCPP_STOREP (QI (t1), QI (t0));
			// cu_pl = nextent(cu_pl);
			cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
		}
		// }
	}
	// self.health = cu_min(self.health, self.max_health);
	F (OFS_RETURN) = qc::cu_min (E (G->self)->health, E (G->self)->max_health);
	game::self ().set (&qfields::health, F (OFS_RETURN));
	// if (cu_skill == 3) // nightmare players get just enough not to crater
	if (G->cu_skill == 3.0f)
	{
		// self.health = cu_max(self.health, 10);
		F (OFS_RETURN) = qc::cu_max (E (G->self)->health, 10.0f);
		game::self ().set (&qfields::health, F (OFS_RETURN));
		// else
		// self.health = cu_max(self.health, 50);
	}
	else
	{
		F (OFS_RETURN) = qc::cu_max (E (G->self)->health, 50.0f);
		game::self ().set (&qfields::health, F (OFS_RETURN));
		// parm1 = self.items;
	}
	G->parm1 = E (G->self)->items;
	// parm2 = self.health;
	G->parm2 = E (G->self)->health;
	// parm3 = self.armorvalue;
	G->parm3 = E (G->self)->armorvalue;
	// if (cu_skill < 2 && self.ammo_shells < 25 && self.ammo_nails < 50)
	t0 = G->cu_skill < 2.0f;
	if (QI (t0))
	{
		t1 = E (G->self)->ammo_shells < 25.0f;
	}
	if ((t0 && t1) && E (G->self)->ammo_nails < 50.0f)
	{
		// parm4 = cu_max(self.ammo_shells, floor((50 - self.ammo_nails) / 2));
		G->parm4 = qc::cu_max (E (G->self)->ammo_shells, qbi::floor ((50.0f - E (G->self)->ammo_nails) / 2.0f));
		// else
		// parm4 = self.ammo_shells;
	}
	else
	{
		G->parm4 = E (G->self)->ammo_shells;
		// parm5 = self.ammo_nails;
	}
	G->parm5 = E (G->self)->ammo_nails;
	// parm6 = self.ammo_rockets;
	G->parm6 = E (G->self)->ammo_rockets;
	// parm7 = self.ammo_cells;
	G->parm7 = E (G->self)->ammo_cells;
	// parm8 = self.weapon;
	G->parm8 = E (G->self)->weapon;
	// parm9 = self.armortype;
	G->parm9 = E (G->self)->armortype;
	// }
}

// copper/cu_client.qc:76
void cu_SetNewParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SetNewParms);
	// parm1 = cu_IT_SHOTGUN | cu_IT_AXE;
	G->parm1 = 4097.0f;
	// parm2 = 100;
	G->parm2 = 100.0f;
	// parm4 = 25;
	G->parm4 = 25.0f;
	// parm8 = cu_IT_SHOTGUN;
	G->parm8 = G->TRUE_;
	// parm3 = 0;
	G->parm3 = 0.0f;
	// parm5 = 0;
	G->parm5 = 0.0f;
	// parm6 = 0;
	G->parm6 = 0.0f;
	// parm7 = 0;
	G->parm7 = 0.0f;
	// parm9 = 0;
	G->parm9 = 0.0f;
	// }
}

// copper/cu_client.qc:93
void cu_SetCoopParms (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SetCoopParms);
	// parm1 = self.items & cu_IT_WEAPONS;
	G->parm1 = (float)((int)self->items & (int)G->cu_IT_WEAPONS);
	// parm2 = 100;
	G->parm2 = 100.0f;
	// parm4 = cu_max(25,self.ammo_shells);
	G->parm4 = qc::cu_max (25.0f, self->ammo_shells);
	// if (parm1 & cu_IT_SUPER_SHOTGUN)
	if ((float)((int)G->parm1 & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// parm8 = cu_IT_SUPER_SHOTGUN;
		G->parm8 = G->VR_ATT_DAGGER_;
		// else
		// parm8 = cu_IT_SHOTGUN;
	}
	else
	{
		G->parm8 = G->TRUE_;
		// parm3 = 0;
	}
	G->parm3 = 0.0f;
	// parm5 = self.ammo_nails;
	G->parm5 = self->ammo_nails;
	// parm6 = 0;
	G->parm6 = 0.0f;
	// parm7 = 0;
	G->parm7 = 0.0f;
	// parm9 = 0;
	G->parm9 = 0.0f;
	// }
}

// copper/cu_client.qc:111
void cu_DecodeLevelParms (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DecodeLevelParms);
	int t0;
	// if (world.model == "maps/start.bsp")
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_start_bsp))
	{
		// cu_SetNewParms ();  // take away all stuff on starting new episode
		qc::cu_SetNewParms ();
	}
	// self.items = parm1;
	self.set (&qfields::items, G->parm1);
	// self.health = parm2;
	self.set (&qfields::health, G->parm2);
	// self.armorvalue = parm3;
	self.set (&qfields::armorvalue, G->parm3);
	// self.ammo_shells = parm4;
	self.set (&qfields::ammo_shells, G->parm4);
	// self.ammo_nails = parm5;
	self.set (&qfields::ammo_nails, G->parm5);
	// self.ammo_rockets = parm6;
	self.set (&qfields::ammo_rockets, G->parm6);
	// self.ammo_cells = parm7;
	self.set (&qfields::ammo_cells, G->parm7);
	// self.armortype = parm9;
	self.set (&qfields::armortype, G->parm9);
	// if (!cu_W_Select(parm8))
	t0 = QI (qc::cu_W_Select (self, G->parm8));
	if (!t0)
	{
		// cu_W_SelectBestWeapon();
		qc::cu_W_SelectBestWeapon (self);
	}
	// cu_armor_set_type(self);
	qc::cu_armor_set_type (self);
	// }
}

// copper/cu_client.qc:135
void cu_autosave (Ent, Str)
{
	const FnFrame frame (fnum::cu_autosave);
	// VR_CU_Autosave(); // QVR: our autosave (vr_copper_bridge.qc), not a save over a named slot
	qc::VR_CU_Autosave ();
	// }
}

// copper/cu_client.qc:165
Ent cu_get_closest_client (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_get_closest_client);
	float cu_close, cu_dist;
	int cu_best = I (77371); // (read before written on a path: the VM's slot)
	int cu_next;
	// if (coop == 0 || cu_clients == 1)
	if ((G->coop == 0.0f) || (G->cu_clients == 1.0f))
	{
		// return nextent(world);
		return bi::nextent (G->world);
	}
	// cu_close = cu_A_SHITLOAD;
	cu_close = G->cu_A_SHITLOAD;
	// cu_next = nextent(world);
	cu_next = bi::nextent (G->world).ofs ();
	// while (cu_next.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E (cu_next)->flags & (int)G->FL_CLIENT_) != 0.0f))
			break;
		// cu_dist = vlen(self.origin - cu_next.origin);
		cu_dist = qbi::vlen (self->origin - E (cu_next)->origin);
		// if (cu_dist < cu_close)
		if (cu_dist < cu_close)
		{
			// cu_best = cu_next;
			cu_best = cu_next;
			// cu_close = cu_dist;
			cu_close = cu_dist;
		}
		// cu_next = nextent(cu_next);
		cu_next = bi::nextent (Ent (cu_next)).ofs ();
	}
	// }
	// return cu_best;
	return Ent (cu_best);
}

// copper/cu_client.qc:187
Ent cu_get_next_client (Ent cu_start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_get_next_client);
	int cu_next;
	// cu_next = nextent(cu_start);
	cu_next = bi::nextent (cu_start).ofs ();
	// if ((cu_next.flags & cu_FL_CLIENT) == 0)
	if ((float)((int)E (cu_next)->flags & (int)G->FL_CLIENT_) == 0.0f)
	{
		// cu_next = nextent(world);
		cu_next = bi::nextent (G->world).ofs ();
	}
	// return cu_next;
	return Ent (cu_next);
}

// copper/cu_client.qc:208
float cu_TransferKeys (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_TransferKeys);
	float cu_silver, cu_gold, cu_give, t0;
	int cu_recipient;
	// if (!coop) return cu_TRUE;
	if (!QI (G->coop))
	{
		return G->TRUE_;
	}
	// cu_silver = cu_key_count_silver(self);
	cu_silver = qc::cu_key_count_silver (self);
	// cu_gold = cu_key_count_gold(self);
	cu_gold = qc::cu_key_count_gold (self);
	// if (!cu_silver && !cu_gold)
	if ((!cu_silver) && (!cu_gold))
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_recipient = cu_get_next_client(self);
	cu_recipient = qc::cu_get_next_client (self).ofs ();
	// while (cu_recipient != self)
	for (;;)
	{
		frame.loop ();
		if (!(cu_recipient != self.ofs ()))
			break;
		// if (cu_silver > 0)
		if (cu_silver > 0.0f)
		{
			// cu_give = 16 - cu_key_count_silver(cu_recipient);
			cu_give = 16.0f - qc::cu_key_count_silver (Ent (cu_recipient));
			// cu_give = cu_min(cu_give, cu_silver);
			cu_give = qc::cu_min (cu_give, cu_silver);
			// if (cu_give)
			if (cu_give != 0.0f)
			{
				// if (cu_recipient.items & cu_IT_KEY1)
				if ((float)((int)E (cu_recipient)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
				{
					// cu_recipient.worldtype += cu_give;
					Ent (cu_recipient).set (&qfields::worldtype, E (cu_recipient)->worldtype + cu_give);
					// else
					// cu_recipient.items |= cu_IT_KEY1;
				}
				else
				{
					Ent (cu_recipient)
					    .set (&qfields::items, (float)((int)E (cu_recipient)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
					// cu_recipient.worldtype += cu_give - 1;
					t0 = E (cu_recipient)->worldtype + (cu_give - 1.0f);
					Ent (cu_recipient).set (&qfields::worldtype, t0);
					// cu_silver -= cu_give;
				}
				cu_silver = cu_silver - cu_give;
				// cu_key_take_silvers(self, cu_give);
				qc::cu_key_take_silvers (self, cu_give);
				// sprint(cu_recipient, "You got ");
				qc::sprint (Ent (cu_recipient), qstr::you_got);
				// if (cu_give > 1)
				if (cu_give > 1.0f)
				{
					// sprint(cu_recipient, ftos(cu_give));
					qc::sprint (Ent (cu_recipient), Str (QI (bi::ftos (cu_give).bits ())));
					// cu_key_sprint_name(cu_recipient, cu_FALSE);
					qc::cu_key_sprint_name (Ent (cu_recipient), G->cVR_OffHand);
					// sprint(cu_recipient, "s");
					qc::sprint (Ent (cu_recipient), qstr::s);
					// else
					// sprint(cu_recipient, "the");
				}
				else
				{
					qc::sprint (Ent (cu_recipient), qstr::the);
					// cu_key_sprint_name(cu_recipient, cu_FALSE);
					qc::cu_key_sprint_name (Ent (cu_recipient), G->cVR_OffHand);
					// sprint(cu_recipient, " from ");
				}
				qc::sprint (Ent (cu_recipient), qstr::from);
				// sprint(cu_recipient, self.netname);
				qc::sprint (Ent (cu_recipient), self->netname);
				// sprint(cu_recipient, "\n");
				qc::sprint (Ent (cu_recipient), qstr::nl);
				// stuffcmd(cu_recipient, "bf\n");
				qc::stuffcmd (Ent (cu_recipient), qstr::bf_nl);
				// sound (cu_recipient, cu_CHAN_ITEM, cu_key_sound(), 1, cu_ATTN_NORM);
				I (OFS_RETURN) = qc::cu_key_sound ().id ();
				qc::sound (Ent (cu_recipient), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
			}
			// if (cu_gold > 0)
		}
		if (cu_gold > 0.0f)
		{
			// cu_give = 16 - cu_key_count_gold(cu_recipient);
			cu_give = 16.0f - qc::cu_key_count_gold (Ent (cu_recipient));
			// cu_give = cu_min(cu_give, cu_gold);
			cu_give = qc::cu_min (cu_give, cu_gold);
			// if (cu_give)
			if (cu_give != 0.0f)
			{
				// if (cu_recipient.items & cu_IT_KEY2)
				if ((float)((int)E (cu_recipient)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
				{
					// cu_recipient.worldtype += cu_give * 16;
					t0 = E (cu_recipient)->worldtype + (cu_give * 16.0f);
					Ent (cu_recipient).set (&qfields::worldtype, t0);
					// else
					// cu_recipient.items |= cu_IT_KEY2;
				}
				else
				{
					Ent (cu_recipient)
					    .set (&qfields::items, (float)((int)E (cu_recipient)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
					// cu_recipient.worldtype += (cu_give - 1) * 16;
					t0 = E (cu_recipient)->worldtype + ((cu_give - 1.0f) * 16.0f);
					Ent (cu_recipient).set (&qfields::worldtype, t0);
					// cu_gold -= cu_give;
				}
				cu_gold = cu_gold - cu_give;
				// cu_key_take_golds(self, cu_give);
				qc::cu_key_take_golds (self, cu_give);
				// sprint(cu_recipient, "You got ");
				qc::sprint (Ent (cu_recipient), qstr::you_got);
				// if (cu_give > 1)
				if (cu_give > 1.0f)
				{
					// sprint(cu_recipient, ftos(cu_give));
					qc::sprint (Ent (cu_recipient), Str (QI (bi::ftos (cu_give).bits ())));
					// cu_key_sprint_name(cu_recipient, cu_TRUE);
					qc::cu_key_sprint_name (Ent (cu_recipient), G->TRUE_);
					// sprint(cu_recipient, "s");
					qc::sprint (Ent (cu_recipient), qstr::s);
					// else
					// sprint(cu_recipient, "the");
				}
				else
				{
					qc::sprint (Ent (cu_recipient), qstr::the);
					// cu_key_sprint_name(cu_recipient, cu_TRUE);
					qc::cu_key_sprint_name (Ent (cu_recipient), G->TRUE_);
					// sprint(cu_recipient, " from ");
				}
				qc::sprint (Ent (cu_recipient), qstr::from);
				// sprint(cu_recipient, self.netname);
				qc::sprint (Ent (cu_recipient), self->netname);
				// sprint(cu_recipient, "\n");
				qc::sprint (Ent (cu_recipient), qstr::nl);
				// stuffcmd(cu_recipient, "bf\n");
				qc::stuffcmd (Ent (cu_recipient), qstr::bf_nl);
				// sound (cu_recipient, cu_CHAN_ITEM, cu_key_sound(), 1, cu_ATTN_NORM);
				I (OFS_RETURN) = qc::cu_key_sound ().id ();
				qc::sound (Ent (cu_recipient), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
			}
			// if (!cu_silver && !cu_gold)
		}
		if ((!cu_silver) && (!cu_gold))
		{
			// self.worldtype = 0;
			self.set (&qfields::worldtype, 0.0f);
			// self.items = cu_not(self.items, cu_IT_KEY1|cu_IT_KEY2);
			self.set (&qfields::items, qc::cu_not (self->items, 393216.0f));
			// return cu_TRUE;
			return G->TRUE_;
		}
		// cu_recipient = cu_get_next_client(cu_recipient);
		cu_recipient = qc::cu_get_next_client (Ent (cu_recipient)).ofs ();
	}
	// }
	// self.worldtype = cu_silver + cu_gold * 16;
	self.set (&qfields::worldtype, cu_silver + (cu_gold * 16.0f));
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_client.qc:326
void cu_set_respawn_delay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_set_respawn_delay);
	// self.cu_lifetime_finished = time + 1;
	self.set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	// if (coop != 1 || cu_gameover || mapname == "start") return;
	if (((G->coop != 1.0f) || G->cu_gameover) || QCPP_SEQ (G->mapname, qstr::start))
	{
		return;
	}
	// if (cu_clientsAlive)
	if (G->cu_clientsAlive != 0.0f)
	{
		// bprint ("5 seconds added to respawn delay\n");
		bi::bprint (qstr::n5_seconds_added_to_respawn_delay);
		// cu_coop_time = cu_max(time + 6, cu_coop_time + 5);
		G->cu_coop_time = qc::cu_max (G->time + 6.0f, G->cu_coop_time + 5.0f);
		// }
		return;
	}
	// bprint ("All players have died\n");
	bi::bprint (qstr::all_players_have_died_nl);
	// cu_coop_time = time + 2;
	G->cu_coop_time = G->time + 2.0f;
	// }
}

// copper/cu_client.qc:345
void cu_clear_respawning_flag_do (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_clear_respawning_flag_do);
	// dprint("RESPAWNING flag cleared\n");
	bi::dprint (qstr::respawning_flag_cleared_nl);
	// serverflags = cu_not(serverflags, cu_SVFL_RESPAWNING);
	G->serverflags = qc::cu_not (G->serverflags, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// remove(self);
	bi::remove (self);
	// }
}

// copper/cu_client.qc:352
void cu_clear_respawning_flag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_clear_respawning_flag);
	int cu_e;
	// entity cu_e = spawn();
	cu_e = bi::spawn ().ofs ();
	// cu_e.think = cu_clear_respawning_flag_do;
	Ent (cu_e).set (&qfields::think, G->cu_clear_respawning_flag_do);
	// cu_e.nextthink = 2;
	Ent (cu_e).set (&qfields::nextthink, 2.0f);
	// }
}

// copper/cu_client.qc:360
void cu_restart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_restart);
	// serverflags = cu_startingserverflags | cu_SVFL_RESPAWNING; // notify starting autosaves not to autosave
	G->serverflags = (float)((int)G->cu_startingserverflags | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// cu_reset_flag = cu_TRUE;   // request a reset to the parms
	G->cu_reset_flag = G->TRUE_;
	// localcmd("changelevel "); // "change" to the same level
	bi::localcmd (qstr::changelevel);
	// localcmd(mapname);
	bi::localcmd (G->mapname);
	// localcmd("\n");
	bi::localcmd (qstr::nl);
	// }
}

// copper/cu_client.qc:374
void cu_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_respawn);
	float t0;
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// cu_CopyToBodyQueue (self);
		qc::cu_CopyToBodyQueue (G->self);
		// cu_SetNewParms ();
		qc::cu_SetNewParms ();
		// cu_PutClientInServer ();
		qc::cu_PutClientInServer ();
		// return;
		return;
	}
	// if (coop)
	if (G->coop != 0.0f)
	{
		// if (coop == 1 && mapname != "start")
		if ((G->coop == 1.0f) && QCPP_SNE (G->mapname, qstr::start))
		{
			// if (cu_gameover)
			if (G->cu_gameover != 0.0f)
			{
				// centerprint(self, "You didn't make it!");
				qc::centerprint (G->self, qstr::you_didn_t_make_it);
				// sound (self, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_STATIC);
				qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// return;
				return;
			}
			// if (!cu_clientsAlive)
			if (!QI (G->cu_clientsAlive))
			{
				// if (time < cu_coop_time) // timer was bumped by 5 more, wait 2
				if (G->time < G->cu_coop_time)
				{
					// centerprint(self, "Everyone is dead!");
					qc::centerprint (G->self, qstr::everyone_is_dead);
					// sound (self, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_STATIC);
					qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// return;
					return;
				}
				// cu_restart();
				qc::cu_restart ();
				// return;
				return;
			}
			// if (time < cu_coop_time)
			if (G->time < G->cu_coop_time)
			{
				// if (self.cu_nextmovesound < time) // don't spam it
				if (E (G->self)->cu_nextmovesound < G->time)
				{
					// self.cu_nextmovesound = time + 1;
					game::self ().set (&qfields::cu_nextmovesound, G->time + 1.0f);
					// switch(ceil(cu_coop_time - time))
					t0 = qbi::ceil (G->cu_coop_time - G->time);
					goto s795897;
					// centerprint(self, "You can respawn in \b10\b seconds"); break;
				s795853:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds);
					goto s795918;
					// centerprint(self, "You can respawn in \b9\b seconds"); break;
				s795857:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_2);
					goto s795918;
					// centerprint(self, "You can respawn in \b8\b seconds"); break;
				s795861:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_3);
					goto s795918;
					// centerprint(self, "You can respawn in \b7\b seconds"); break;
				s795865:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_4);
					goto s795918;
					// centerprint(self, "You can respawn in \b6\b seconds"); break;
				s795869:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_5);
					goto s795918;
					// centerprint(self, "You can respawn in \b5\b seconds"); break;
				s795873:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_6);
					goto s795918;
					// centerprint(self, "You can respawn in \b4\b seconds"); break;
				s795877:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_7);
					goto s795918;
					// centerprint(self, "You can respawn in \b3\b seconds"); break;
				s795881:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_8);
					goto s795918;
					// centerprint(self, "You can respawn in \b2\b seconds"); break;
				s795885:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_seconds_9);
					goto s795918;
					// centerprint(self, "You can respawn in \b1\b second!"); break;
				s795889:
					frame.loop ();
					qc::centerprint (G->self, qstr::you_can_respawn_in_second);
					goto s795918;
					// centerprint(self, "You cannot respawn yet");
					for (;;)
					{
						frame.loop ();
						qc::centerprint (G->self, qstr::you_cannot_respawn_yet);
						// }
						break;
						// switch(ceil(cu_coop_time - time))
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
					// sound (self, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_STATIC);
				s795918:
					qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				}
				// return;
				return;
			}
			// cu_CopyToBodyQueue (self);
		}
		qc::cu_CopyToBodyQueue (G->self);
		// if (coop == 1)
		if (G->coop == 1.0f)
		{
			// cu_bprint2(self.netname, " respawned\n");
			qc::cu_bprint2 (Str (QI (E (G->self)->netname.bits ())), qstr::respawned_nl);
			// cu_SetCoopParms();  // lose ammo, keep weapons
			qc::cu_SetCoopParms (game::self ());
			// else
			// setspawnparms (self); // old 'respawn however you started the level' rules
		}
		else
		{
			qc::setspawnparms (G->self);
			// cu_PutClientInServer ();
		}
		qc::cu_PutClientInServer ();
		// return;
		return;
	}
	// cu_restart();
	qc::cu_restart ();
	// }
}

// copper/cu_client.qc:470
Ent cu_NextCoopStart (Ent cu_spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_NextCoopStart);
	int cu_next;
	// cu_next = find(cu_spot, classname, "info_player_coop");
	cu_next = bi::find (cu_spot, fld::classname, qstr::info_player_coop).ofs ();
	// if (cu_next == world)
	if (cu_next == G->world.ofs ())
	{
		// cu_next = find (world, classname, "info_player_coop");
		cu_next = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	}
	// return cu_next;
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
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// cu_spot = cu_lastspawn;
		cu_spot = G->cu_lastspawn.ofs ();
		// cu_pcount = ceil(random() * 4);
		cu_pcount = qbi::ceil (qbi::random () * 4.0f);
		// while (cu_pcount)
		for (;;)
		{
			frame.loop ();
			if (!(cu_pcount != 0.0f))
				break;
			// cu_pcount--;
			cu_pcount = cu_pcount + -1.0f;
			// cu_spot = find(cu_spot, classname, "info_player_deathmatch");
			cu_spot = bi::find (Ent (cu_spot), fld::classname, qstr::info_player_deathmatch).ofs ();
			// if (cu_spot == world)
			if (cu_spot == G->world.ofs ())
			{
				// cu_spot = find(world, classname, "info_player_deathmatch");
				cu_spot = bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs ();
			}
			// if (cu_spot == world)
			if (!(cu_spot == G->world.ofs ()))
				continue;
			// error("This map does not support deathmatch! (no spawn points)\n");
			bi::error (qstr::this_map_does_not_support_deathmatch);
		}
		// }
		// cu_lastspawn = cu_spot;
		G->cu_lastspawn = Ent (cu_spot);
		// return cu_spot;
		return Ent (cu_spot);
	}
	// if (coop)
	if (G->coop != 0.0f)
	{
		// cu_lastspawn = cu_NextCoopStart(cu_lastspawn);
		G->cu_lastspawn = qc::cu_NextCoopStart (G->cu_lastspawn);
		// cu_spot = cu_lastspawn;
		cu_spot = G->cu_lastspawn.ofs ();
		// if (!cu_teleport_check_for_client(cu_spot))
	s795988:
		frame.loop ();
		t0 = qc::cu_teleport_check_for_client (self, Ent (cu_spot));
		if (!QI (t0))
		{
			// break;
			// cu_spot = cu_NextCoopStart(cu_spot);
		}
		else
		{
			cu_spot = qc::cu_NextCoopStart (Ent (cu_spot)).ofs ();
			// } while (cu_spot != cu_lastspawn && cu_spot != world);
			if ((cu_spot != G->cu_lastspawn.ofs ()) && (cu_spot != G->world.ofs ()))
				goto s795988;
			// if (!cu_spot)
		}
		if (!cu_spot)
		{
			// cu_spot = find(world, classname, "info_player_start");
			cu_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
		}
		// if (!cu_spot)
		if (!cu_spot)
		{
			// error ("SelectSpawnPoint: no info_player_start or info_player_coop on level");
			bi::error (qstr::selectspawnpoint_no_info_player_start_or);
		}
		// cu_lastspawn = cu_spot;
		G->cu_lastspawn = Ent (cu_spot);
		// return cu_lastspawn;
		return G->cu_lastspawn;
	}
	// cu_spot = find (world, classname, "info_player_start_test");
	cu_spot = bi::find (G->world, fld::classname, qstr::info_player_start_test).ofs ();
	// if (cu_spot)
	if (cu_spot)
	{
		// return cu_spot;
		return Ent (cu_spot);
	}
	// if (serverflags) // return with a rune to start
	if (G->serverflags != 0.0f)
	{
		// cu_spot = world;
		cu_spot = G->world.ofs ();
		// cu_spot = find (cu_spot, classname, "info_player_start2");
	s796021:
		frame.loop ();
		cu_spot = bi::find (Ent (cu_spot), fld::classname, qstr::info_player_start2).ofs ();
		// if (!cu_spot) break;
		if (!cu_spot)
		{
			// if (cu_spot.style == 1 && ((cu_spot.cu_svflags & serverflags) == cu_spot.cu_svflags))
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
				// break;
				// else if (cu_spot.style == 2 && ((cu_spot.cu_svflags & serverflags) == 0))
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
					// break;
					// else if (cu_spot.style == 0 && ((cu_spot.cu_svflags & serverflags) != 0))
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
					// break;
					// if (cu_spot)
				}
			}
		}
		if (cu_spot)
		{
			// return cu_spot;
			return Ent (cu_spot);
		}
		// cu_spot = find (world, classname, "info_player_start");
	}
	cu_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	// if (!cu_spot)
	if (!cu_spot)
	{
		// error ("SelectSpawnPoint: no info_player_start on level");
		bi::error (qstr::selectspawnpoint_no_info_player_start_on);
	}
	// return cu_spot;
	return Ent (cu_spot);
}

// copper/cu_client.qc:576
void cu_PutClientInServer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PutClientInServer);
	int cu_spot, t0, t1;
	glm::vec3 v0;
	// cu_spot = cu_SelectSpawnPoint();
	cu_spot = qc::cu_SelectSpawnPoint (game::self ()).ofs ();
	// self.classname = "player";
	game::self ().set (&qfields::classname, qstr::player);
	// self.max_health = 100;
	game::self ().set (&qfields::max_health, 100.0f);
	// self.health = self.max_health;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// self.takedamage = cu_DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_WALK;
	game::self ().set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.cu_show_hostile = 0;
	game::self ().set (&qfields::cu_show_hostile, 0.0f);
	// self.flags = cu_FL_CLIENT;
	game::self ().set (&qfields::flags, G->FL_CLIENT_);
	// self.cu_customflags = 0;
	game::self ().set (&qfields::cu_customflags, 0.0f);
	// self.cu_air_finished = time + 12;
	game::self ().set (&qfields::cu_air_finished, G->time + 12.0f);
	// self.dmg = 0;     // initial water damage
	game::self ().set (&qfields::dmg, 0.0f);
	// self.cu_super_damage_finished = 0;
	game::self ().set (&qfields::cu_super_damage_finished, 0.0f);
	// self.cu_radsuit_finished = 0;
	game::self ().set (&qfields::cu_radsuit_finished, 0.0f);
	// self.cu_invisible_finished = 0;
	game::self ().set (&qfields::cu_invisible_finished, 0.0f);
	// self.cu_notrace = 0; // fix for dying with the ring
	game::self ().set (&qfields::cu_notrace, 0.0f);
	// self.cu_invincible_finished = 0;
	game::self ().set (&qfields::cu_invincible_finished, 0.0f);
	// self.cu_invincible_time = 0;
	game::self ().set (&qfields::cu_invincible_time, 0.0f);
	// self.effects = 0;
	game::self ().set (&qfields::effects, 0.0f);
	// self.enemy = world;
	game::self ().set (&qfields::enemy, G->world);
	// cu_DecodeLevelParms();
	qc::cu_DecodeLevelParms (game::self ());
	// cu_SetChangeParms();
	qc::cu_SetChangeParms ();
	// cu_W_ResetWeaponState();
	qc::cu_W_ResetWeaponState (game::self ());
	// self.worldtype = (self.worldtype & 255) + world.worldtype * 256;
	t0 = QI ((float)((int)E (G->self)->worldtype & (int)255.0f) + (E (G->world)->worldtype * 256.0f));
	game::self ().set (&qfields::worldtype, QF (t0));
	// if (self.worldtype & 15) self.items |= cu_IT_KEY1;
	if ((float)((int)E (G->self)->worldtype & (int)15.0f) != 0.0f)
	{
		game::self ().set (&qfields::items, (float)((int)E (G->self)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
	}
	// if (self.worldtype & 240) self.items |= cu_IT_KEY2;
	if ((float)((int)E (G->self)->worldtype & (int)240.0f) != 0.0f)
	{
		game::self ().set (&qfields::items, (float)((int)E (G->self)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
	}
	// self.cu_attack_finished = time;
	game::self ().set (&qfields::cu_attack_finished, G->time);
	// self.cu_th_pain = cu_player_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_player_pain);
	// self.cu_th_die = cu_PlayerDie;
	game::self ().set (&qfields::cu_th_die, G->cu_PlayerDie);
	// self.deadflag = cu_DEAD_NO;
	game::self ().set (&qfields::deadflag, 0.0f);
	// cu_clientsAlive += 1;
	G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
	// self.pausetime = 0;
	game::self ().set (&qfields::pausetime, 0.0f);
	// self.dmg_take = 0;
	game::self ().set (&qfields::dmg_take, 0.0f);
	// self.dmg_save = 0;
	game::self ().set (&qfields::dmg_save, 0.0f);
	// self.dmg_inflictor = world;
	game::self ().set (&qfields::dmg_inflictor, G->world);
	// self.velocity = cu_VEC_ORIGIN;
	game::self ().set (&qfields::velocity, G->VEC_ORIGIN_);
	// self.origin = cu_spot.origin + '0 0 1';
	game::self ().set (&qfields::origin, E (cu_spot)->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
	// self.v_angle = self.angles = cu_spot.angles;
	v0 = E (cu_spot)->angles;
	game::self ().set (&qfields::angles, v0);
	game::self ().set (&qfields::v_angle, v0);
	// self.fixangle = cu_TRUE;  // turn this way immediately
	game::self ().set (&qfields::fixangle, G->TRUE_);
	// self.cu_attack_finished = time + 0.1; // don't shoot on the first frame if we clicked to spawn
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.100000001f);
	// if (cu_spot.fog_density != -1 || cu_spot.fog_color || cu_spot.cu_fog_sky != -1)
	v0 = E (cu_spot)->fog_color;
	t1 = QI (qdot (v0, v0));
	t0 = QI ((E (cu_spot)->fog_density != -1.0f) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (cu_spot)->cu_fog_sky != -1.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// cu_fog_save(self, cu_spot.fog_density, cu_spot.fog_color, cu_spot.cu_fog_sky);
		qc::cu_fog_save (G->self, E (cu_spot)->fog_density, E (cu_spot)->fog_color, E (cu_spot)->cu_fog_sky);
		// else if (world.fog_density != -1 || world.fog_color || world.cu_fog_sky != -1)
	}
	else
	{
		v0 = E (G->world)->fog_color;
		t1 = QI (qdot (v0, v0));
		t0 = QI ((E (G->world)->fog_density != -1.0f) || QF (t1));
		if (!t0)
		{
			t1 = QI (E (G->world)->cu_fog_sky != -1.0f);
		}
		if (QF (t0) || QF (t1))
		{
			// cu_fog_save(self, world.fog_density, world.fog_color, world.cu_fog_sky);
			qc::cu_fog_save (G->self, E (G->world)->fog_density, E (G->world)->fog_color, E (G->world)->cu_fog_sky);
			// else
			// cu_fog_save(self, -1, '0 0 0', -1);
		}
		else
		{
			qc::cu_fog_save (G->self, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f);
			// if (self.cu_fog_sky == -1)
		}
	}
	if (E (G->self)->cu_fog_sky == -1.0f)
	{
		// self.cu_fog_sky = cvar("r_skyfog");
		game::self ().set (&qfields::cu_fog_sky, bi::cvar (qstr::r_skyfog));
	}
	// cu_initCleanup = 2;
	G->cu_initCleanup = 2.0f;
	// setmodel (self, "progs/eyes.mdl");
	bi::setmodel (G->self, qstr::progs_eyes_mdl);
	// cu_modelindex_eyes = self.modelindex;
	G->cu_modelindex_eyes = E (G->self)->modelindex;
	// setmodel (self, "progs/player.mdl");
	bi::setmodel (G->self, qstr::progs_player_mdl);
	// cu_modelindex_player = self.modelindex;
	G->cu_modelindex_player = E (G->self)->modelindex;
	// setsize (self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	bi::setsize (G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.view_ofs = '0 0 22';
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	// cu_player_stand1();
	game::playFrame (G->cu_player_stand1);
	// cu_activator = self;
	G->cu_activator = G->self;
	// cu_SUB_UseEntTargets(cu_spot);
	qc::cu_SUB_UseEntTargets (Ent (cu_spot));
	// if (serverflags & cu_SVFL_RESPAWNING) cu_clear_respawning_flag();
	if ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		qc::cu_clear_respawning_flag ();
	}
	// if (coop)
	if (G->coop != 0.0f)
	{
		// if (cu_teleport_check_for_client(cu_spot))
		t0 = QI (qc::cu_teleport_check_for_client (game::self (), Ent (cu_spot)) != 0.0f);
		if (t0)
		{
			// cu_teleport_enter_limbo(self, cu_spot, cu_TRUE, cu_TRUE);
			qc::cu_teleport_enter_limbo (G->self, Ent (cu_spot), G->TRUE_, G->TRUE_);
			// return;
			return;
		}
		// cu_teleport_flash();
		qc::cu_teleport_flash (game::self ());
		// else if (deathmatch)
	}
	else if (G->deathmatch != 0.0f)
	{
		// cu_teleport_flash();
		qc::cu_teleport_flash (game::self ());
	}
	// cu_spawn_tdeath (self.origin, self);
	qc::cu_spawn_tdeath (E (G->self)->origin, G->self);
	// }
}

// copper/cu_client.qc:700
void cu_NextLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_NextLevel);
	float t0;
	int cu_o;
	// if (mapname == "start")
	if (QCPP_SEQ (G->mapname, qstr::start))
	{
		// if (!cvar("registered"))
		t0 = bi::cvar (qstr::registered);
		if (!QI (t0))
		{
			// mapname = "e1m1";
			G->mapname = qstr::e1m1;
			// else if (!(serverflags & cu_SVFL_EPISODE1))
		}
		else if (!QI ((float)((int)G->serverflags & (int)G->TRUE_)))
		{
			// mapname = "e1m1";
			G->mapname = qstr::e1m1;
			// serverflags = serverflags | cu_SVFL_EPISODE1;
			G->serverflags = (float)((int)G->serverflags | (int)G->TRUE_);
			// else if (!(serverflags & cu_SVFL_EPISODE2))
		}
		else if (!QI ((float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_)))
		{
			// mapname = "e2m1";
			G->mapname = qstr::e2m1;
			// serverflags = serverflags | cu_SVFL_EPISODE2;
			G->serverflags = (float)((int)G->serverflags | (int)G->VR_ATT_DAGGER_);
			// else if (!(serverflags & cu_SVFL_EPISODE3))
		}
		else if (!QI ((float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
		{
			// mapname = "e3m1";
			G->mapname = qstr::e3m1;
			// serverflags = serverflags | cu_SVFL_EPISODE3;
			G->serverflags = (float)((int)G->serverflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (!(serverflags & cu_SVFL_EPISODE4))
		}
		else if (!QI ((float)((int)G->serverflags & (int)G->FL_CLIENT_)))
		{
			// mapname = "e4m1";
			G->mapname = qstr::e4m1;
			// serverflags = serverflags - 7; // cycle back to 1
			G->serverflags = G->serverflags - 7.0f;
		}
		// cu_o = spawn();
		cu_o = bi::spawn ().ofs ();
		// cu_o.map = mapname;
		Ent (cu_o).set (&qfields::map, G->mapname);
		// else
		// cu_o = find(world, classname, "trigger_changelevel");
	}
	else
	{
		cu_o = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
		// if (!cu_o)
		if (!cu_o)
		{
			// mapname = "start";
			G->mapname = qstr::start;
			// cu_o = spawn();
			cu_o = bi::spawn ().ofs ();
			// cu_o.map = mapname;
			Ent (cu_o).set (&qfields::map, G->mapname);
		}
		// cu_nextmap = cu_o.map;
	}
	G->cu_nextmap = E (cu_o)->map;
	// cu_gameover = cu_TRUE;
	G->cu_gameover = G->TRUE_;
	// if (cu_o.nextthink < time)
	if (E (cu_o)->nextthink < G->time)
	{
		// cu_o.think = cu_execute_changelevel;
		Ent (cu_o).set (&qfields::think, G->cu_execute_changelevel);
		// cu_o.nextthink = time + 0.1;
		Ent (cu_o).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// copper/cu_client.qc:846
void cu_IntermissionThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_IntermissionThink);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	self.set (&qfields::flags, qc::cu_not (self->flags, G->FL_ONGROUND_));
	// if (self.impulse)
	if (self->impulse != 0.0f)
	{
		// if (self.cu_attack_finished < time)
		if (self->cu_attack_finished < G->time)
		{
			// if (self.impulse == 10 || self.impulse == 14)
			t0 = QI (self->impulse == 10.0f);
			if (!t0)
			{
				t1 = self->impulse == 14.0f;
			}
			if (QF (t0) || t1)
			{
				// cu_move_player_to_next_intermission();
				qc::cu_move_player_to_next_intermission (self);
				// self.cu_attack_finished = time + 0.2;
				self.set (&qfields::cu_attack_finished, G->time + 0.200000003f);
				// self.cu_lifetime_finished = time + 12;
				t1 = QF (QCPP_ADDRESS (self, fld::cu_lifetime_finished, 796424));
				QCPP_STOREP (QI (t1), QI (G->time + 12.0f));
				// else if (self.impulse == 12 || self.impulse == 13)
			}
			else
			{
				t0 = QI (self->impulse == 12.0f);
				if (!t0)
				{
					t1 = self->impulse == 13.0f;
				}
				if (QF (t0) || t1)
				{
					// cu_move_player_to_previous_intermission();
					qc::cu_move_player_to_previous_intermission (self);
					// self.cu_attack_finished = time + 0.2;
					self.set (&qfields::cu_attack_finished, G->time + 0.200000003f);
					// self.cu_lifetime_finished = time + 12;
					t1 = QF (QCPP_ADDRESS (self, fld::cu_lifetime_finished, 796439));
					QCPP_STOREP (QI (t1), QI (G->time + 12.0f));
				}
				// self.impulse = 0;
			}
		}
		self.set (&qfields::impulse, 0.0f);
	}
	// if (!cu_intermission) return;
	if (!QI (G->cu_intermission))
	{
		return;
	}
	// else if (time > self.cu_lifetime_finished)
	if (G->time > self->cu_lifetime_finished)
	{
		// cu_move_player_to_next_intermission();
		qc::cu_move_player_to_next_intermission (self);
		// self.cu_lifetime_finished = time + 6;
		t1 = QF (QCPP_ADDRESS (self, fld::cu_lifetime_finished, 796450));
		QCPP_STOREP (QI (t1), QI (G->time + 6.0f));
	}
	// if (time < cu_intermission_exittime)
	if (G->time < G->cu_intermission_exittime)
	{
		// return;
		return;
	}
	// if (!self.button0 && !self.button1 && !self.button2) {
	t0 = QI (!self->button0);
	if (t0)
	{
		t1 = !self->button1;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !self->button2;
	}
	if (QF (t0) && t1)
	{
		// if (self.wait) cu_ExitIntermission ();
		if (self->wait != 0.0f)
		{
			qc::cu_ExitIntermission ();
		}
		// self.wait = 0;
		self.set (&qfields::wait, 0.0f);
		// return;
		return;
	}
	// self.wait = 1;
	self.set (&qfields::wait, 1.0f);
	// }
}

// copper/cu_client.qc:905
void cu_PlayerDeathThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PlayerDeathThink);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_forward, t0;
	glm::vec3 v0;
	// if ((self.flags & cu_FL_ONGROUND))
	if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// cu_forward = vlen (self.velocity);
		cu_forward = qbi::vlen (E (G->self)->velocity);
		// cu_forward = cu_forward - 20;
		cu_forward = cu_forward - 20.0f;
		// if (cu_forward <= 0)
		if (cu_forward <= 0.0f)
		{
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// else
			// self.velocity = cu_forward * normalize(self.velocity);
		}
		else
		{
			v0 = cu_forward * qbi::normalize (E (G->self)->velocity);
			game::self ().set (&qfields::velocity, v0);
			// if (self.movetype != cu_MOVETYPE_NOCLIP && self.movetype != cu_MOVETYPE_TOSS)
		}
	}
	if (E (G->self)->movetype != G->FL_CLIENT_ && E (G->self)->movetype != G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.movetype = cu_MOVETYPE_TOSS;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if (self.flags & cu_FL_GODMODE && self.deadflag)
	t0 = (float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = E (G->self)->deadflag;
	if (t0 && t1)
	{
		// cu_CopyToBodyQueue (self);
		qc::cu_CopyToBodyQueue (G->self);
		// self.health = self.max_health;
		game::self ().set (&qfields::health, E (G->self)->max_health);
		// self.deadflag = cu_DEAD_NO;
		game::self ().set (&qfields::deadflag, 0.0f);
		// cu_clientsAlive += 1;
		G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
		// self.takedamage = cu_DAMAGE_AIM;
		game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// self.cu_air_finished = time + 12;
		game::self ().set (&qfields::cu_air_finished, G->time + 12.0f);
		// self.dmg = 0;     // initial water damage
		game::self ().set (&qfields::dmg, 0.0f);
		// self.movetype = cu_MOVETYPE_WALK;
		game::self ().set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.solid = cu_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// setsize (self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
		bi::setsize (G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
		// self.flags = cu_FL_CLIENT;
		game::self ().set (&qfields::flags, G->FL_CLIENT_);
		// self.cu_customflags = 0;
		game::self ().set (&qfields::cu_customflags, 0.0f);
		// self.effects = 0;
		game::self ().set (&qfields::effects, 0.0f);
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
		// self.cu_show_hostile = 0;
		game::self ().set (&qfields::cu_show_hostile, 0.0f);
		// self.cu_attack_finished = time + 0.1; // don't shoot on the first frame if we clicked to spawn
		game::self ().set (&qfields::cu_attack_finished, G->time + 0.100000001f);
		// cu_teleport_flash();
		qc::cu_teleport_flash (game::self ());
		// cu_spawn_tdeath (self.origin, self);
		qc::cu_spawn_tdeath (E (G->self)->origin, G->self);
		// self.view_ofs = '0 0 22';
		game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
		// self.modelindex = cu_modelindex_player;
		game::self ().set (&qfields::modelindex, G->cu_modelindex_player);
		// cu_player_stand1();
		game::playFrame (G->cu_player_stand1);
		// cu_W_ResetWeaponState();
		qc::cu_W_ResetWeaponState (game::self ());
		// return;
		return;
	}
	// if (time < self.cu_lifetime_finished) return;
	if (G->time < E (G->self)->cu_lifetime_finished)
	{
		return;
	}
	// if (!self.button0 && !self.button1 && !self.button2) {
	t0 = !E (G->self)->button0;
	if (QI (t0))
	{
		t1 = !E (G->self)->button1;
	}
	if ((t0 && t1) && !E (G->self)->button2)
	{
		// if (self.wait)
		if (E (G->self)->wait != 0.0f)
		{
			// cu_respawn();
			qc::cu_respawn ();
		}
		// self.wait = 0;
		game::self ().set (&qfields::wait, 0.0f);
		// return;
		return;
	}
	// self.wait = 1;
	game::self ().set (&qfields::wait, 1.0f);
	// }
}

// copper/cu_client.qc:1038
glm::vec3 cu_WaterTest (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_WaterTest);
	float cu_wl, cu_wt, cu_wp;
	glm::vec3 cu_waist;
	// if (self.movetype == cu_MOVETYPE_NOCLIP)
	if (self->movetype == G->FL_CLIENT_)
	{
		// return cu_VEC_ORIGIN;
		return G->VEC_ORIGIN_;
	}
	// float cu_wl = 0;
	cu_wl = 0.0f;
	// float cu_wt = 0;
	cu_wt = 0.0f;
	// cu_waist = self.origin;
	cu_waist = self->origin;
	// cu_waist_z += (self.mins_z + self.maxs_z) * 0.5;
	cu_waist.z = cu_waist.z + ((self->mins.z + self->maxs.z) * 0.5f);
	// cu_wp = pointcontents(cu_waist);
	cu_wp = bi::pointcontents (cu_waist);
	// if (cu_wp < -2 && cu_wp > -6)
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		// cu_wl += 1;
		cu_wl = cu_wl + 1.0f;
		// cu_wt = cu_min(cu_wt,cu_wp);
		cu_wt = qc::cu_min (cu_wt, cu_wp);
	}
	// cu_wp = pointcontents(self.origin + self.mins);
	cu_wp = bi::pointcontents (self->origin + self->mins);
	// if (cu_wp < -2 && cu_wp > -6)
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		// cu_wl += 1;
		cu_wl = cu_wl + 1.0f;
		// cu_wt = cu_min(cu_wt,cu_wp);
		cu_wt = qc::cu_min (cu_wt, cu_wp);
	}
	// cu_wp = pointcontents(self.origin + self.maxs);
	cu_wp = bi::pointcontents (self->origin + self->maxs);
	// if (cu_wp < -2 && cu_wp > -6)
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		// cu_wl += 1;
		cu_wl = cu_wl + 1.0f;
		// cu_wt = cu_min(cu_wt,cu_wp);
		cu_wt = qc::cu_min (cu_wt, cu_wp);
	}
	// cu_wp = pointcontents(self.origin + self.view_ofs);
	cu_wp = bi::pointcontents (self->origin + self->view_ofs);
	// if (cu_wp < -2 && cu_wp > -6)
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		// cu_wl += 1;
		cu_wl = cu_wl + 1.0f;
		// cu_wt = cu_min(cu_wt,cu_wp);
		cu_wt = qc::cu_min (cu_wt, cu_wp);
	}
	// return cu_Vector(cu_min(3,cu_wl),cu_wt,0);
	return qc::cu_Vector (qc::cu_min (3.0f, cu_wl), cu_wt, 0.0f);
}

// copper/cu_client.qc:1529
void cu_ClientObituary (Ent self, float cu_dmgtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ClientObituary);
	float cu_rnum, t0, t1;
	int cu_deathstring = I (77376); // (read before written on a path: the VM's slot)
	int cu_deathstring2 = I (77377); // (read before written on a path: the VM's slot)
	int cu_attacker, cu_e;
	// cu_rnum = random();
	cu_rnum = qbi::random ();
	// entity cu_attacker = self.enemy;
	cu_attacker = self->enemy.ofs ();
	// if (coop == 1 && mapname != "start")
	t1 = QCPP_SNE (G->mapname, qstr::start);
	if ((G->coop == 1.0f) && t1)
	{
		// cu_e = nextent(world);
		cu_e = bi::nextent (G->world).ofs ();
		// while (cu_e.flags & cu_FL_CLIENT)
		for (;;)
		{
			frame.loop ();
			if (!((float)((int)E (cu_e)->flags & (int)G->FL_CLIENT_) != 0.0f))
				break;
			// if (cu_e != self)
			if (cu_e != self.ofs ())
			{
				// if (cu_clientsAlive == 1)
				if (G->cu_clientsAlive == 1.0f)
				{
					// cu_centerprint2(cu_e, self.netname, " is down -\nthere's no one left but you!");
					bi::cu_centerprint2 (cu_e, self->netname.bits (), qstr::is_down_nl_there_s_no.id ());
					// else
					// cu_centerprint2(cu_e, self.netname, " is down!");
				}
				else
				{
					bi::cu_centerprint2 (cu_e, self->netname.bits (), qstr::is_down.id ());
					// cu_e = nextent(cu_e);
				}
			}
			cu_e = bi::nextent (Ent (cu_e)).ofs ();
		}
		// }
	}
	// if (self.dmg_inflictor.cu_type == "explobox")
	if (QCPP_SEQ (E (self->dmg_inflictor)->cu_type, qstr::explobox))
	{
		// bprint(self.netname);
		bi::bprint (self->netname);
		// bprint(" ");
		bi::bprint (qstr::space);
		// bprint(self.dmg_inflictor.deathtype);
		bi::bprint (E (self->dmg_inflictor)->deathtype);
		// bprint("\n");
		bi::bprint (qstr::nl);
		// return;
		return;
	}
	// if (cu_attacker.deathtype != cu_string_null && cu_attacker.classname != "player" )
	t0 = QCPP_SNE (E (cu_attacker)->deathtype, G->cu_string_null);
	if (QI (t0))
	{
		t1 = QCPP_SNE (E (cu_attacker)->classname, qstr::player);
	}
	if (t0 && t1)
	{
		// bprint(self.netname);
		bi::bprint (self->netname);
		// bprint(" ");
		bi::bprint (qstr::space);
		// bprint(cu_attacker.deathtype);
		bi::bprint (E (cu_attacker)->deathtype);
		// bprint("\n");
		bi::bprint (qstr::nl);
		// if (deathmatch && (cu_attacker.classname == "trigger_void" || cu_attacker.classname == "func_void"))
		t0 = G->deathmatch != 0.0f;
		if (QI (t0))
		{
			t0 = QCPP_SEQ (E (cu_attacker)->classname, qstr::trigger_void);
			if (!QI (t0))
			{
				t1 = QCPP_SEQ (E (cu_attacker)->classname, qstr::func_void);
			}
			t0 = t0 || t1;
		}
		if (G->deathmatch && t0)
		{
			// self.frags = self.frags - 1;
			self.set (&qfields::frags, self->frags - 1.0f);
		}
		// return;
		return;
	}
	// if (cu_attacker.classname == "teledeath")
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::teledeath))
	{
		// bprint (self.netname);
		bi::bprint (self->netname);
		// bprint (" was telefragged by ");
		bi::bprint (qstr::was_telefragged_by);
		// bprint (cu_attacker.owner.netname);
		bi::bprint (E (E (cu_attacker)->owner)->netname);
		// bprint ("\n");
		bi::bprint (qstr::nl);
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// cu_attacker.owner.frags = cu_attacker.owner.frags + 1;
			E (cu_attacker)->owner.set (&qfields::frags, E (E (cu_attacker)->owner)->frags + 1.0f);
		}
		// return;
		return;
	}
	// if (cu_attacker.classname == "trigger_void" || cu_attacker.classname == "func_void")
	t0 = QCPP_SEQ (E (cu_attacker)->classname, qstr::trigger_void);
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (cu_attacker)->classname, qstr::func_void);
	}
	if (t0 || t1)
	{
		// bprint (self.netname);
		bi::bprint (self->netname);
		// bprint (" was lost to the void\n");
		bi::bprint (qstr::was_lost_to_the_void_nl);
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// self.frags = self.frags - 1;
			self.set (&qfields::frags, self->frags - 1.0f);
		}
		// return;
		return;
	}
	// if (cu_attacker.classname == "teledeath2")
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::teledeath2))
	{
		// bprint ("Satan's power deflects ");
		bi::bprint (qstr::satan_s_power_deflects);
		// bprint (self.netname);
		bi::bprint (self->netname);
		// bprint ("'s telefrag\n");
		bi::bprint (qstr::s_telefrag_nl);
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// self.frags = self.frags - 1;
			self.set (&qfields::frags, self->frags - 1.0f);
		}
		// return;
		return;
	}
	// if (cu_attacker.classname == "player")
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::player))
	{
		// if (self == cu_attacker)
		if (self.ofs () == cu_attacker)
		{
			// cu_attacker.frags = cu_attacker.frags - 1;
			t1 = QF (QCPP_ADDRESS (cu_attacker, fld::frags, 797496));
			QCPP_STOREP (QI (t1), QI (E (cu_attacker)->frags - 1.0f));
			// bprint (self.netname);
			bi::bprint (self->netname);
			// if (self.weapon == cu_IT_LIGHTNING && self.waterlevel >= cu_WL_WAIST)
			t0 = self->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_;
			if (QI (t0))
			{
				t1 = self->waterlevel >= G->VR_ATT_DAGGER_;
			}
			if (t0 && t1)
			{
				// bprint (" discharges into the water\n");
				bi::bprint (qstr::discharges_into_the_water_nl);
				// return;
				return;
			}
			// if (self.weapon == cu_IT_GRENADE_LAUNCHER)
			if (self->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
			{
				// bprint (" tries to put the pin back in\n");
				bi::bprint (qstr::tries_to_put_the_pin_back);
				// return;
				return;
			}
			// else if (self.weapon == cu_IT_ROCKET_LAUNCHER)
			if (self->weapon == G->FL_MONSTER_)
			{
				// if (random() < 0.5)
				t0 = qbi::random () < 0.5f;
				if (QI (t0))
				{
					// bprint (" rocket-jumps into the next world\n");
					bi::bprint (qstr::rocket_jumps_into_the_next_world);
					// else
					return;
				}
				// bprint (" is no rocket surgeon\n");
				bi::bprint (qstr::is_no_rocket_surgeon_nl);
				// return;
				return;
			}
			// else if (self.dmg_inflictor.deathtype != cu_string_null)
			if (QI (QCPP_SNE (E (self->dmg_inflictor)->deathtype, G->cu_string_null)))
			{
				// bprint(" ");
				bi::bprint (qstr::space);
				// bprint(self.dmg_inflictor.deathtype);
				bi::bprint (E (self->dmg_inflictor)->deathtype);
				// bprint("\n");
				bi::bprint (qstr::nl);
				// return;
				return;
			}
			// bprint (" becomes bored with life\n");
			bi::bprint (qstr::becomes_bored_with_life_nl);
			// return;
			return;
		}
		// if ( (teamplay == 2) && (self.team > 0) && (self.team == cu_attacker.team) )
		t0 = G->teamplay == 2.0f;
		if (QI (t0))
		{
			t1 = self->team > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = self->team == E (cu_attacker)->team;
		}
		if (t0 && t1)
		{
			// if (cu_rnum < 0.25)
			if (cu_rnum < 0.25f)
			{
				// cu_deathstring = " mows down a teammate\n";
				cu_deathstring = qstr::mows_down_a_teammate_nl.id ();
				// else if (cu_rnum < 0.50)
			}
			else if (cu_rnum < 0.5f)
			{
				// cu_deathstring = " checks their glasses\n";
				cu_deathstring = qstr::checks_their_glasses_nl.id ();
				// else if (cu_rnum < 0.75)
			}
			else if (cu_rnum < 0.75f)
			{
				// cu_deathstring = " gets a frag for the other team\n";
				cu_deathstring = qstr::gets_a_frag_for_the_other.id ();
				// else
				// cu_deathstring = " loses another friend\n";
			}
			else
			{
				cu_deathstring = qstr::loses_another_friend_nl.id ();
				// bprint (cu_attacker.netname);
			}
			bi::bprint (E (cu_attacker)->netname);
			// bprint (cu_deathstring);
			bi::bprint (Str (cu_deathstring));
			// if (deathmatch)
			if (G->deathmatch != 0.0f)
			{
				// cu_attacker.frags = cu_attacker.frags - 1;
				Ent (cu_attacker).set (&qfields::frags, E (cu_attacker)->frags - 1.0f);
			}
			// return;
			return;
		}
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// cu_attacker.frags = cu_attacker.frags + 1;
			Ent (cu_attacker).set (&qfields::frags, E (cu_attacker)->frags + 1.0f);
		}
		// cu_rnum = cu_attacker.weapon;
		cu_rnum = E (cu_attacker)->weapon;
		// if (cu_rnum == cu_IT_AXE)
		if (cu_rnum == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
		{
			// if (random() < 0.5)
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// cu_deathstring = " was axe-murdered by ";
				cu_deathstring = qstr::was_axe_murdered_by.id ();
				// else
				// cu_deathstring = " got the chop from ";
			}
			else
			{
				cu_deathstring = qstr::got_the_chop_from.id ();
				// cu_deathstring2 = "\n";
			}
			cu_deathstring2 = qstr::nl.id ();
		}
		// if (cu_rnum == cu_IT_SHOTGUN)
		if (cu_rnum == G->TRUE_)
		{
			// cu_deathstring = " chewed on ";
			cu_deathstring = qstr::chewed_on.id ();
			// cu_deathstring2 = "'s boomstick\n";
			cu_deathstring2 = qstr::s_boomstick_nl.id ();
		}
		// if (cu_rnum == cu_IT_SUPER_SHOTGUN)
		if (cu_rnum == G->VR_ATT_DAGGER_)
		{
			// cu_deathstring = " ate 2 loads of ";
			cu_deathstring = qstr::ate_2_loads_of.id ();
			// cu_deathstring2 = "'s buckshot\n";
			cu_deathstring2 = qstr::s_buckshot_nl.id ();
		}
		// if (cu_rnum == cu_IT_NAILGUN)
		if (cu_rnum == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// cu_deathstring = " was nailed by ";
			cu_deathstring = qstr::was_nailed_by.id ();
			// cu_deathstring2 = "\n";
			cu_deathstring2 = qstr::nl.id ();
		}
		// if (cu_rnum == cu_IT_SUPER_NAILGUN)
		if (cu_rnum == G->FL_CLIENT_)
		{
			// cu_deathstring = " was punctured by ";
			cu_deathstring = qstr::was_punctured_by.id ();
			// cu_deathstring2 = "\n";
			cu_deathstring2 = qstr::nl.id ();
		}
		// if (cu_rnum == cu_IT_GRENADE_LAUNCHER)
		if (cu_rnum == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// cu_deathstring = " eats ";
			cu_deathstring = qstr::eats.id ();
			// cu_deathstring2 = "'s pineapple\n";
			cu_deathstring2 = qstr::s_pineapple_nl.id ();
			// if (self.health < -40)
			if (self->health < -40.0f)
			{
				// cu_deathstring = " was gibbed by ";
				cu_deathstring = qstr::was_gibbed_by.id ();
				// cu_deathstring2 = "'s grenade\n";
				cu_deathstring2 = qstr::s_grenade_nl.id ();
			}
			// if (cu_rnum == cu_IT_ROCKET_LAUNCHER)
		}
		if (cu_rnum == G->FL_MONSTER_)
		{
			// cu_deathstring = " rides ";
			cu_deathstring = qstr::rides.id ();
			// cu_deathstring2 = "'s rocket\n";
			cu_deathstring2 = qstr::s_rocket_nl.id ();
			// if (self.health < -40)
			if (self->health < -40.0f)
			{
				// cu_deathstring = " was gibbed by ";
				cu_deathstring = qstr::was_gibbed_by.id ();
				// cu_deathstring2 = "'s rocket\n" ;
				cu_deathstring2 = qstr::s_rocket_nl.id ();
			}
			// if (cu_rnum == cu_IT_LIGHTNING)
		}
		if (cu_rnum == G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// cu_deathstring = " accepts ";
			cu_deathstring = qstr::accepts.id ();
			// if (cu_attacker.waterlevel >= cu_WL_WAIST)
			if (E (cu_attacker)->waterlevel >= G->VR_ATT_DAGGER_)
			{
				// cu_deathstring2 = "'s discharge\n";
				cu_deathstring2 = qstr::s_discharge_nl.id ();
				// else
				// cu_deathstring2 = "'s shaft\n";
			}
			else
			{
				cu_deathstring2 = qstr::s_shaft_nl.id ();
				// bprint (self.netname);
			}
		}
		bi::bprint (self->netname);
		// bprint (cu_deathstring);
		bi::bprint (Str (cu_deathstring));
		// bprint (cu_attacker.netname);
		bi::bprint (E (cu_attacker)->netname);
		// bprint (cu_deathstring2);
		bi::bprint (Str (cu_deathstring2));
		// return;
		return;
	}
	// bprint (self.netname);
	bi::bprint (self->netname);
	// if (cu_attacker.flags & cu_FL_MONSTER)
	if ((float)((int)E (cu_attacker)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// bprint (" was uninsured\n");
		bi::bprint (qstr::was_uninsured_nl);
		// return;
		return;
	}
	// if (cu_attacker.classname == "explo_box")
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::explo_box))
	{
		// bprint (" blew up\n");
		bi::bprint (qstr::blew_up_nl);
		// return;
		return;
	}
	// if (cu_attacker.solid == cu_SOLID_BSP && cu_attacker != world || (cu_dmgtype & cu_DMGTYPE_CRUSH) )
	t0 = (E (cu_attacker)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (cu_attacker != G->world.ofs ());
	t1 = (float)((int)cu_dmgtype & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (t0 || t1)
	{
		// bprint (" was squished\n");
		bi::bprint (qstr::was_squished_nl);
		// return;
		return;
	}
	// if (cu_attacker.classname == "trap_shooter" || cu_attacker.classname == "trap_spikeshooter")
	t0 = QCPP_SEQ (E (cu_attacker)->classname, qstr::trap_shooter);
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (cu_attacker)->classname, qstr::trap_spikeshooter);
	}
	if (t0 || t1)
	{
		// bprint (" was spiked\n");
		bi::bprint (qstr::was_spiked_nl);
		// return;
		return;
	}
	// if (cu_attacker.classname == "fireball")
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::fireball))
	{
		// bprint (" ate a lavaball\n");
		bi::bprint (qstr::ate_a_lavaball_nl);
		// return;
		return;
	}
	// if (cu_attacker.classname == "trigger_changelevel")
	if (QCPP_SEQ (E (cu_attacker)->classname, qstr::trigger_changelevel))
	{
		// bprint (" tried to leave\n");
		bi::bprint (qstr::tried_to_leave_nl);
		// return;
		return;
	}
	// if (cu_dmgtype & cu_DMGTYPE_DROWNING)
	if ((float)((int)cu_dmgtype & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// bprint (" sleeps with the fishes\n");
			bi::bprint (qstr::sleeps_with_the_fishes_nl);
			// return;
			return;
		}
		// bprint (" sucks it down\n");
		bi::bprint (qstr::sucks_it_down_nl);
		// return;
		return;
	}
	// else if (cu_dmgtype & cu_DMGTYPE_SLIME)
	if ((float)((int)cu_dmgtype & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// bprint (" gulped a load of slime\n");
			bi::bprint (qstr::gulped_a_load_of_slime_nl);
			// return;
			return;
		}
		// bprint (" can't exist on slime alone\n");
		bi::bprint (qstr::can_t_exist_on_slime_alone);
		// return;
		return;
	}
	// else if (cu_dmgtype & cu_DMGTYPE_LAVA)
	if ((float)((int)cu_dmgtype & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// if (self.waterlevel < cu_WL_EYES)
		if (self->waterlevel < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// bprint (" burst into flames\n");
			bi::bprint (qstr::burst_into_flames_nl);
			// return;
			return;
		}
		// if (random() < 0.5)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// bprint (" turned into hot slag\n");
			bi::bprint (qstr::turned_into_hot_slag_nl);
			// return;
			return;
		}
		// bprint (" visits the Volcano God\n");
		bi::bprint (qstr::visits_the_volcano_god_nl);
		// return;
		return;
	}
	// else if (cu_dmgtype & cu_DMGTYPE_FALLING)
	if ((float)((int)cu_dmgtype & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// bprint (" cratered\n");
			bi::bprint (qstr::cratered_nl);
			// return;
			return;
		}
		// bprint (" fell to their death\n");
		bi::bprint (qstr::fell_to_their_death_nl);
		// return;
		return;
	}
	// bprint (" died\n");
	bi::bprint (qstr::died_nl);
	// }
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
	// setsize(self,cu_VEC_HULL_MIN,cu_VEC_HULL_MAX); // for telefrag testing
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys (self);
	// }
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
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// setsize(self,cu_VEC_HULL_MIN,cu_VEC_HULL_MAX); // for telefrag testing
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys (self);
	// if (!self.cu_svflags)
	if (!QI (self->cu_jump_flag))
	{
		// self.cu_svflags = 2097151; // all bits up to 21
		QSETF (self, fld::cu_svflags, 797769, 2097151.0f);
	}
	// if (self.style < 0 || self.style > 2)
	t0 = QI (self->style < 0.0f);
	if (!t0)
	{
		t1 = self->style > 2.0f;
	}
	if (QF (t0) || t1)
	{
		// self.style = 0;
		self.set (&qfields::style, 0.0f);
	}
	// }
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
	// if (!(self.spawnflags & 1))
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys (self);
	// }
}

// copper/cu_client.qc:1921
void cu_testplayerstart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_testplayerstart);
	// void() cu_testplayerstart = {cu_info_player_start_test();} // back compat with old editors that use regioned compiles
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
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys (self);
	// }
}

// copper/cu_client.qc:1940
void cu_coop_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_coop_lock);
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// self.classname = "info_player_coop";
		self.set (&qfields::classname, qstr::info_player_coop);
		// }
		return;
	}
	// self.classname = "info_player_coop_notyet";
	self.set (&qfields::classname, qstr::info_player_coop_notyet);
	// }
}

// copper/cu_client.qc:1948
void cu_coop_enable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_coop_enable);
	// self.classname = "info_player_coop";
	self.set (&qfields::classname, qstr::info_player_coop);
	// self.use = cu_SUB_Null;
	self.set (&qfields::use, G->cu_SUB_Null);
	// }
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
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.classname = "info_player_coop_notyet";
		self.set (&qfields::classname, qstr::info_player_coop_notyet);
		// self.use = cu_coop_enable;
		self.set (&qfields::use, G->cu_coop_enable);
	}
	// self.cu_lock = cu_coop_lock;
	self.set (&qfields::cu_lock, G->cu_coop_lock);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys (self);
	// setsize(self,cu_VEC_HULL_MIN,cu_VEC_HULL_MAX); // for telefrag testing
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_SetChangeParms ()
{
	float* const qg = qcvm->globals;
	qc::cu_SetChangeParms ();
	QCPP_DONEG ();
}
void cu_SetNewParms ()
{
	float* const qg = qcvm->globals;
	qc::cu_SetNewParms ();
	QCPP_DONEG ();
}
void cu_SetCoopParms ()
{
	float* const qg = qcvm->globals;
	qc::cu_SetCoopParms (game::self ());
	QCPP_DONEG ();
}
void cu_DecodeLevelParms ()
{
	float* const qg = qcvm->globals;
	qc::cu_DecodeLevelParms (game::self ());
	QCPP_DONEG ();
}
void cu_autosave ()
{
	float* const qg = qcvm->globals;
	qc::cu_autosave (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void cu_get_closest_client ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_get_closest_client (game::self ()).ofs ();
}
void cu_get_next_client ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_get_next_client (Ent (I (OFS_PARM0))).ofs ();
}
void cu_TransferKeys ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_TransferKeys (game::self ());
}
void cu_set_respawn_delay ()
{
	float* const qg = qcvm->globals;
	qc::cu_set_respawn_delay (game::self ());
	QCPP_DONEG ();
}
void cu_clear_respawning_flag_do ()
{
	float* const qg = qcvm->globals;
	qc::cu_clear_respawning_flag_do (game::self ());
	QCPP_DONEG ();
}
void cu_clear_respawning_flag ()
{
	float* const qg = qcvm->globals;
	qc::cu_clear_respawning_flag ();
	QCPP_DONEG ();
}
void cu_restart ()
{
	float* const qg = qcvm->globals;
	qc::cu_restart ();
	QCPP_DONEG ();
}
void cu_respawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_respawn ();
	QCPP_DONEG ();
}
void cu_NextCoopStart ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_NextCoopStart (Ent (I (OFS_PARM0))).ofs ();
}
void cu_SelectSpawnPoint ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_SelectSpawnPoint (game::self ()).ofs ();
}
void cu_PutClientInServer ()
{
	float* const qg = qcvm->globals;
	qc::cu_PutClientInServer ();
	QCPP_DONEG ();
}
void cu_NextLevel ()
{
	float* const qg = qcvm->globals;
	qc::cu_NextLevel ();
	QCPP_DONEG ();
}
void cu_IntermissionThink ()
{
	float* const qg = qcvm->globals;
	qc::cu_IntermissionThink (game::self ());
	QCPP_DONEG ();
}
void cu_PlayerDeathThink ()
{
	float* const qg = qcvm->globals;
	qc::cu_PlayerDeathThink ();
	QCPP_DONEG ();
}
void cu_WaterTest ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_WaterTest (game::self ());
	QSETV (OFS_RETURN, r);
}
void cu_ClientObituary ()
{
	float* const qg = qcvm->globals;
	qc::cu_ClientObituary (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_info_player_start ()
{
	float* const qg = qcvm->globals;
	qc::cu_info_player_start (game::self ());
	QCPP_DONEG ();
}
void cu_info_player_start2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_info_player_start2 (game::self ());
	QCPP_DONEG ();
}
void cu_info_player_start_test ()
{
	float* const qg = qcvm->globals;
	qc::cu_info_player_start_test (game::self ());
	QCPP_DONEG ();
}
void cu_testplayerstart ()
{
	float* const qg = qcvm->globals;
	qc::cu_testplayerstart (game::self ());
	QCPP_DONEG ();
}
void cu_info_player_deathmatch ()
{
	float* const qg = qcvm->globals;
	qc::cu_info_player_deathmatch (game::self ());
	QCPP_DONEG ();
}
void cu_coop_lock ()
{
	float* const qg = qcvm->globals;
	qc::cu_coop_lock (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_coop_enable ()
{
	float* const qg = qcvm->globals;
	qc::cu_coop_enable (game::self ());
	QCPP_DONEG ();
}
void cu_info_player_coop ()
{
	float* const qg = qcvm->globals;
	qc::cu_info_player_coop (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
