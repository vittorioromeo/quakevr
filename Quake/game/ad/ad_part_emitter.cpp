// ad_part_emitter.cpp -- the game code of QuakeC's ad/ad_part_emitter.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "gview/ad/ad_part_emitter.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int ad_start_delay = 3712;
constexpr int ad_part_vol = 3765;
constexpr int ad_part_vol_y = 3766;
constexpr int ad_part_vel_z = 3760;
constexpr int targetname = 91;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int pos1_y = 531;
constexpr int ad_pos3_x = 3075;
constexpr int ad_pos3_y = 3076;
constexpr int ad_pos3_z = 3077;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_misc_particle_style = 10052;
constexpr int ad_misc_particle_off = 10053;
constexpr int ad_misc_particle_use = 10054;
constexpr int ad_misc_particle_on = 10055;
constexpr int ad_misc_particle_update = 10056;
constexpr int ad_misc_particle_switch_on = 10057;
constexpr int ad_misc_particle_switch_off = 10058;
constexpr int ad_misc_particle_switch_disable = 10059;
constexpr int ad_misc_particle_finishsetup = 10060;
constexpr int ad_misc_particle_delay = 10061;
constexpr int ad_misc_particletemplate = 10062;
constexpr int ad_misc_particle_copytemplate = 10063;
constexpr int ad_misc_particle_setup = 10064;
constexpr int ad_spawn_pemitter = 10065;
constexpr int ad_misc_particle = 10066;
constexpr int ad_misc_particle_burst_use = 10067;
constexpr int ad_misc_particle_burst_setup = 10068;
constexpr int ad_misc_particle_burst = 10069;
constexpr int ad_misc_weather = 10070;
constexpr int ad_Default_ParticleTrail = 10071;
constexpr int ad_Custom_ParticleTrail = 10072;
constexpr int ad_misc_particle_trail_on = 10073;
constexpr int ad_misc_particle_trail_reset = 10074;
constexpr int ad_misc_particle_trail_off = 10075;
constexpr int ad_misc_particle_trail_disable = 10076;
constexpr int ad_misc_particle_trail = 10077;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm altar {67549}; // "ALTAR"
constexpr game::StrImm armor1 {67529}; // "ARMOR1"
constexpr game::StrImm armor2 {67530}; // "ARMOR2"
constexpr game::StrImm armor3 {67531}; // "ARMOR3"
constexpr game::StrImm book {67532}; // "BOOK"
constexpr game::StrImm bskill {67551}; // "BSKILL"
constexpr game::StrImm electric {67533}; // "ELECTRIC"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm error_updating_emitter {67527}; // "............... Error updating emitter!"
constexpr game::StrImm fcircle {67534}; // "FCIRCLE"
constexpr game::StrImm flamel {67536}; // "FLAMEL"
constexpr game::StrImm flames {67535}; // "FLAMES"
constexpr game::StrImm gskill {67552}; // "GSKILL"
constexpr game::StrImm jumppad {67546}; // "JUMPPAD"
constexpr game::StrImm keygold {67537}; // "KEYGOLD"
constexpr game::StrImm keygreen {67540}; // "KEYGREEN"
constexpr game::StrImm keypurple {67541}; // "KEYPURPLE"
constexpr game::StrImm keyred {67539}; // "KEYRED"
constexpr game::StrImm keysilver {67538}; // "KEYSILVER"
constexpr game::StrImm keywhite {67542}; // "KEYWHITE"
constexpr game::StrImm megah {67543}; // "MEGAH"
constexpr game::StrImm missing_particle_style_nl {67556}; // "............... Missing particle style!\n"
constexpr game::StrImm missing_target_template_nl {67528}; // "............... Missing target template!\n"
constexpr game::StrImm not_valid_nl {67523}; // ") not valid!\n"
constexpr game::StrImm pent {67544}; // "PENT"
constexpr game::StrImm portal {67545}; // "PORTAL"
constexpr game::StrImm pskill {67553}; // "PSKILL"
constexpr game::StrImm quad {67547}; // "QUAD"
constexpr game::StrImm sigil {67548}; // "SIGIL"
constexpr game::StrImm skill {67550}; // "SKILL"
constexpr game::StrImm sring {67554}; // "SRING"
constexpr game::StrImm style_no {67522}; // ".......... Style no ("
constexpr game::StrImm suit {67555}; // "SUIT"
constexpr game::StrImm target_entity_is_missing_nl {67570}; // "............ target entity is missing!\n"
constexpr game::StrImm target_entity_not_valid_nl {67571}; // "............ target entity not valid!\n"
constexpr game::StrImm tr_rocket {67569}; // "TR_ROCKET"
constexpr game::StrImm type_and_colour_missing_nl {67572}; // "............ type and colour missing!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_part_emitter.qc:9
float ad_misc_particle_style (Ent ad_pe_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_style);
	// Particle emitter start delay (default)
	QSETF (ad_pe_ent, fld::ad_start_delay, 462025, 1.0f + (qbi::random () * 2.0f));
	// Use all sprite frames (Light/Dark)
	ad_pe_ent.set (&qfields::ad_spr_frame, 1.0f);
	// DP particle effect name
	ad_pe_ent.set (&qfields::ad_dpp_name, qstr::empty);
	// Defautlt timer
	ad_pe_ent.set (&qfields::ad_dpp_wait, 0.100000001f);
	// Random time multiplier
	ad_pe_ent.set (&qfields::ad_dpp_rnd, 1.0f);
	// Velocity direction of particles
	ad_pe_ent.set (&qfields::ad_dpp_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
	ad_pe_ent.set (&qfields::ad_part_movetype, qk::MOVETYPE_NOCLIP);
	if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_PORTAL)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_WHITE));
		// Dark frames
		ad_pe_ent.set (&qfields::ad_spr_frame, 3.0f);
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 100.0f);
		// Long life time
		ad_pe_ent.set (&qfields::ad_part_life, 3.0f);
		// No change
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL;
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		if (E (ad_pe_ent)->angles.y == -1.0f)
		{
			// UP direction
			ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 20.0f));
			// particles flying up
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PORTALUP));
		}
		else if (E (ad_pe_ent)->angles.y == -2.0f)
		{
			// DOWN direction
			ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, -20.0f));
			// smoke falling down
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PORTALDOWN));
		}
		else
		{
			if ((E (ad_pe_ent)->angles.y == 90.0f) || (E (ad_pe_ent)->angles.y == 270.0f))
			{
				// Volume (X/Y/Z)
				if (qvnot (E (ad_pe_ent)->ad_part_vol))
				{
					ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (32.0f, 0.0f, 48.0f));
				}
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PORTALSIDE));
				// Volume (X/Y/Z)
			}
			else
			{
				if (qvnot (E (ad_pe_ent)->ad_part_vol))
				{
					ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (0.0f, 32.0f, 48.0f));
				}
				// default direction
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PORTALFRONT));
			}
			bi::makevectors (E (ad_pe_ent)->angles);
			// Slow speed away from portal
			ad_pe_ent.set (&qfields::ad_part_vel, G->v_forward * 20.0f);
			// More X/Y wobble
		}
		if (qvnot (E (ad_pe_ent)->ad_part_velrand))
		{
			ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (10.0f, 10.0f, 4.0f));
		}
		// Mid range distance
		if (!QI (E (ad_pe_ent)->ad_wakeup_dist))
		{
			ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		}
		// High timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 4.0f);
		// Fast Spawn rate
		if (!QI (E (ad_pe_ent)->ad_spawn_base))
		{
			ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		}
		// Spawn rate randomness
		if (!QI (E (ad_pe_ent)->ad_spawn_rand))
		{
			ad_pe_ent.set (&qfields::ad_spawn_rand, 0.100000001f);
		}
		// Particle direction
		ad_pe_ent.set (&qfields::ad_dpp_vel, qbi::normalize (E (ad_pe_ent)->ad_part_vel));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_JUMPPAD)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 100.0f);
		// Long life time
		ad_pe_ent.set (&qfields::ad_part_life, 3.0f);
		// Start below emitter origin
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// Always go upwards
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, 12.0f));
		// UP direction
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 32.0f));
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (8.0f, 8.0f, 0.0f));
		// Volume around circle pad
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (24.0f, 24.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // inside circle volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Long range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 1024.0f);
		// High timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 2.0f);
		// Average Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.0500000007f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0500000007f);
		// streaming up
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_JUMPPAD));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_FCIRCLE)
	{
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_spr_color == 2.0f)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
			// Circular floor pattern
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BFCIRCLE));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_TORCH2));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			// Circular floor pattern
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FCIRCLE));
			// High Amount of particles
		}
		ad_pe_ent.set (&qfields::ad_part_limit, 64.0f);
		// Long life time
		ad_pe_ent.set (&qfields::ad_part_life, 5.0f);
		// Slightly off floor
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 1.0f));
		// Slowly move upwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 0.0f));
		if (qc::ad_CheckZeroVector (E (E (ad_pe_ent)->ad_pemit_source)->ad_part_vol) != 0.0f)
		{
			ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (56.0f, 17.0f, 0.0f));
		}
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_RANDCIRCLE);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// 4x timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 0.5f);
		// Fast Spawn rate
		if (!QI (E (E (ad_pe_ent)->ad_pemit_source)->ad_spawn_base))
		{
			ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		}
		// Spawn rate randomness
		if (!QI (E (E (ad_pe_ent)->ad_pemit_source)->ad_spawn_rand))
		{
			ad_pe_ent.set (&qfields::ad_spawn_rand, 0.200000003f);
		}
		// Random time multiplier
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 0.200000003f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_FFIELD)
	{
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_spr_frame == qk::ad_PARTICLE_BURST_YELLOW)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GOLD));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_YELLOW));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_YELLOW));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTY));
		}
		else if (E (E (ad_pe_ent)->ad_pemit_source)->ad_spr_frame == qk::ad_PARTICLE_BURST_GREEN)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_LGREEN));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREEN));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_GREEN));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTG));
		}
		else if (E (E (ad_pe_ent)->ad_pemit_source)->ad_spr_frame == qk::ad_PARTICLE_BURST_RED)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_RED));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_RED));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTR));
		}
		else if (E (E (ad_pe_ent)->ad_pemit_source)->ad_spr_frame == qk::ad_PARTICLE_BURST_BLUE)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_BLUE));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTB));
		}
		else if (E (E (ad_pe_ent)->ad_pemit_source)->ad_spr_frame == qk::ad_PARTICLE_BURST_PURPLE)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_PURP));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_PURP));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTP));
		}
		else if (E (E (ad_pe_ent)->ad_pemit_source)->ad_spr_frame == qk::ad_PARTICLE_BURST_FIRE)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_GREY));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTY));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_WHITE));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_GREY));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTW));
		}
		ad_pe_ent.set (&qfields::ad_spr_frame, 0.0f);
		if (!QI (E (E (ad_pe_ent)->ad_pemit_source)->ad_part_limit))
		{
			ad_pe_ent.set (&qfields::ad_part_limit, 25.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_part_limit, E (E (ad_pe_ent)->ad_pemit_source)->ad_part_limit);
		}
		if (!QI (E (E (ad_pe_ent)->ad_pemit_source)->ad_part_life))
		{
			ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_part_life, E (E (ad_pe_ent)->ad_pemit_source)->ad_part_life);
		}
		if (qvnot (E (E (ad_pe_ent)->ad_pemit_source)->ad_part_ofs))
		{
			ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_part_ofs, E (E (ad_pe_ent)->ad_pemit_source)->ad_part_ofs);
			// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL;
		}
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		if (qvnot (E (ad_pe_ent)->ad_part_velrand))
		{
			ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 4.0f));
		}
		if (qc::ad_CheckZeroVector (E (E (ad_pe_ent)->ad_pemit_source)->ad_part_vol) != 0.0f)
		{
			ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (8.0f, 8.0f, 8.0f));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_part_vol, E (E (ad_pe_ent)->ad_pemit_source)->ad_part_vol);
		}
		if (qc::ad_CheckZeroVector (E (E (ad_pe_ent)->ad_pemit_source)->ad_part_vel) != 0.0f)
		{
			ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 4.0f));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_part_vel, E (E (ad_pe_ent)->ad_pemit_source)->ad_part_vel);
			// Mid range distance
		}
		if (!QI (E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist))
		{
			ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		}
		// High timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 4.0f);
		// Fast Spawn rate
		if (!QI (E (E (ad_pe_ent)->ad_pemit_source)->ad_spawn_base))
		{
			ad_pe_ent.set (&qfields::ad_spawn_base, 0.0500000007f);
		}
		// Need minimum
		if (E (ad_pe_ent)->ad_spawn_base < 0.00999999978f)
		{
			ad_pe_ent.set (&qfields::ad_spawn_base, 0.00999999978f);
		}
		// Spawn rate randomness
		if (!QI (E (E (ad_pe_ent)->ad_pemit_source)->ad_spawn_rand))
		{
			ad_pe_ent.set (&qfields::ad_spawn_rand, 0.100000001f);
		}
		ad_pe_ent.set (&qfields::ad_dpp_vel, E (ad_pe_ent)->ad_part_vel);
		ad_pe_ent.set (&qfields::ad_dpp_wait, 0.00999999978f);
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 0.100000001f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_BOOK)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_BOOKRUNE1));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_BOOKRUNE2));
		if (qbi::random () < 0.5f)
		{
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_BOOKRUNE1));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_BOOKRUNE2));
			// Very Low
		}
		ad_pe_ent.set (&qfields::ad_part_limit, 3.0f);
		// Long Life
		ad_pe_ent.set (&qfields::ad_part_life, 7.0f);
		// Top of Book
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 10.0f));
		// Fly up
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 10.0f));
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 0.0f));
		// Velocity rotation - y + random(y)
		ad_pe_ent.set (&qfields::ad_part_velrot, 45.0f);
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Close range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// High timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 8.0f);
		// Slow (runs all the time)
		ad_pe_ent.set (&qfields::ad_spawn_base, 2.0f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 1.0f);
		if (E (E (ad_pe_ent)->ad_pemit_source)->style == qk::ad_MISCBOOK_BLUE)
		{
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BOOKBLUE));
		}
		else if (E (E (ad_pe_ent)->ad_pemit_source)->style == qk::ad_MISCBOOK_RED)
		{
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BOOKRED));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BOOKGOLD));
			// Slow timer
		}
		ad_pe_ent.set (&qfields::ad_dpp_wait, 1.0f);
		// Long pause
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 2.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_OPENBOOK)
	{
		if (qbi::random () < 0.5f)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_BOOKRUNE1));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_BOOKRUNE2));
		}
		if (E (E (ad_pe_ent)->ad_pemit_source)->style == qk::ad_MISCBOOK_BLUE)
		{
			if (qbi::random () < 0.5f)
			{
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
			}
			else
			{
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_BLUE));
			}
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_WHITE));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_OPENBOOKBLUE));
		}
		else if (E (E (ad_pe_ent)->ad_pemit_source)->style == qk::ad_MISCBOOK_RED)
		{
			if (qbi::random () < 0.5f)
			{
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
			}
			else
			{
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_RED));
			}
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_OPENBOOKRED));
		}
		else
		{
			if (qbi::random () < 0.5f)
			{
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_YELLOW));
			}
			else
			{
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_YELLOW));
			}
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_OPENBOOKGOLD));
			// Average
		}
		ad_pe_ent.set (&qfields::ad_part_limit, 30.0f);
		// Long Life
		ad_pe_ent.set (&qfields::ad_part_life, 7.0f);
		// Pages of Book
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 4.0f));
		// Fly up
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 10.0f));
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 0.0f));
		// Velocity rotation - y + random(y)
		ad_pe_ent.set (&qfields::ad_part_velrot, 45.0f);
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (8.0f, 8.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Close range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// High timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 4.0f);
		// Fast (particles)
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.300000012f);
		// Fast timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 0.5f);
		// Long pause
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 2.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_ELECTRIC)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
		// Maximum particles
		ad_pe_ent.set (&qfields::ad_part_limit, 100.0f);
		// Short Lifetime
		ad_pe_ent.set (&qfields::ad_part_life, 1.0f);
		// center of target object
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// Speed of particles
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (50.0f, 0.0f, 0.0f));
		// Vertical wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (8.0f, 8.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Long range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Small change on distance timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 0.200000003f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.00999999978f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// directional particle stream
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ELECTRIC));
		// NO Random time multiplier
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 0.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_FLAMET)
	{
		ad_pe_ent.set (&qfields::ad_start_delay, 3.0f + (qbi::random () * 8.0f));
		// Embers - Red/Yellow
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// Minimal amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 8.0f);
		// Short Life
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Top of wood
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Fly up
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 10.0f));
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 0.0f));
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_wakeup_dist, 384.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_wakeup_dist, E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
		}
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_wakeup_timer, 8.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_wakeup_timer, E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// Spawn rate base (runs all the time)
		}
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.25f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.25f);
		// smoke and particles floating up
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FLAMET));
		// Slow timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 1.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_FLAMES)
	{
		ad_pe_ent.set (&qfields::ad_start_delay, 3.0f + (qbi::random () * 8.0f));
		// Embers - Red/Yellow
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// Minimal amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 8.0f);
		// Short Life
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Bottom of flame
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// Fly up
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 10.0f));
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 0.0f));
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_wakeup_dist, 384.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_wakeup_dist, E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
		}
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_wakeup_timer, 6.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_wakeup_timer, E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// Spawn rate base (runs all the time)
		}
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.25f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.25f);
		// smoke and particles floating up
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FLAMES));
		// Slow timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 1.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_FLAMEL)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// Large amount of active particles
		ad_pe_ent.set (&qfields::ad_part_limit, 100.0f);
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_part_life < 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_part_life, 8.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_part_life, E (E (ad_pe_ent)->ad_pemit_source)->ad_part_life);
			// Bottom of flame
		}
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// Fly up
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 0.0f));
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_wakeup_dist, E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
		}
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_wakeup_timer, E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// Frequent (runs all the time)
		}
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.0500000007f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.100000001f);
		// smoke and particles floating up
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FLAMEL));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_SKILL)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_RED));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_RED));
		// Maximum particles
		ad_pe_ent.set (&qfields::ad_part_limit, 35.0f);
		// Long life
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// center of target object
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::makevectors (E (E (ad_pe_ent)->ad_pemit_source)->angles);
		// Slow speed away from skill column
		ad_pe_ent.set (&qfields::ad_part_vel, G->v_forward * 10.0f);
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (4.0f, 4.0f, 4.0f));
		// Volume wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Long range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Small change on distance timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.00999999978f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.200000003f);
		// Directional particle stream
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SKILLPILLAR));
		// NO Random time multiplier
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 0.0f);
		// Particle direction
		ad_pe_ent.set (&qfields::ad_dpp_vel, qbi::normalize (G->v_forward));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_BSKILL)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
		// Maximum particles
		ad_pe_ent.set (&qfields::ad_part_limit, 35.0f);
		// Long life
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// center of target object
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::makevectors (E (E (ad_pe_ent)->ad_pemit_source)->angles);
		// Slow speed away from skill column
		ad_pe_ent.set (&qfields::ad_part_vel, G->v_forward * 10.0f);
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (4.0f, 4.0f, 4.0f));
		// Volume wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Long range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Small change on distance timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.00999999978f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.200000003f);
		// Directional particle stream
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BSKILLPILLAR));
		// NO Random time multiplier
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 0.0f);
		// Particle direction
		ad_pe_ent.set (&qfields::ad_dpp_vel, qbi::normalize (G->v_forward));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_GSKILL)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
		// Maximum particles
		ad_pe_ent.set (&qfields::ad_part_limit, 35.0f);
		// Long life
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// center of target object
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::makevectors (E (E (ad_pe_ent)->ad_pemit_source)->angles);
		// Slow speed away from skill column
		ad_pe_ent.set (&qfields::ad_part_vel, G->v_forward * 10.0f);
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (4.0f, 4.0f, 4.0f));
		// Volume wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Long range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Small change on distance timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.00999999978f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.200000003f);
		// Directional particle stream
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_GSKILLPILLAR));
		// NO Random time multiplier
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 0.0f);
		// Particle direction
		ad_pe_ent.set (&qfields::ad_dpp_vel, qbi::normalize (G->v_forward));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_PSKILL)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_PURP));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_PURP));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_PURP));
		// Maximum particles
		ad_pe_ent.set (&qfields::ad_part_limit, 35.0f);
		// Long life
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// center of target object
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::makevectors (E (E (ad_pe_ent)->ad_pemit_source)->angles);
		// Slow speed away from skill column
		ad_pe_ent.set (&qfields::ad_part_vel, G->v_forward * 10.0f);
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (4.0f, 4.0f, 4.0f));
		// Volume wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Long range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Small change on distance timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.00999999978f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.200000003f);
		// Directional particle stream
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PSKILLPILLAR));
		// NO Random time multiplier
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 0.0f);
		// Particle direction
		ad_pe_ent.set (&qfields::ad_dpp_vel, qbi::normalize (G->v_forward));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_ALTAR)
	{
		if (E (E (ad_pe_ent)->ad_pemit_source)->cnt == 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_GREY));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			// floating upwards
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ALTARGREY));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_RED));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_RED));
			// floating upwards
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ALTARRED));
			// Maximum particles
		}
		ad_pe_ent.set (&qfields::ad_part_limit, 100.0f);
		// Long life
		ad_pe_ent.set (&qfields::ad_part_life, 5.0f);
		// center of target object
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (qc::ad_CheckZeroVector (E (E (ad_pe_ent)->ad_pemit_source)->ad_part_vel) != 0.0f)
		{
			ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 12.0f));
		}
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 12.0f));
		// Volume (X/Y/Z)
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (64.0f, 64.0f, 0.0f));
		if (E (E (ad_pe_ent)->ad_pemit_source)->t_length > 0.0f)
		{
			QSETF (ad_pe_ent, fld::ad_part_vol, 462988, E (E (ad_pe_ent)->ad_pemit_source)->t_length);
		}
		if (E (E (ad_pe_ent)->ad_pemit_source)->t_width > 0.0f)
		{
			QSETF (ad_pe_ent, fld::ad_part_vol_y, 462996, E (E (ad_pe_ent)->ad_pemit_source)->t_width);
		}
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Close range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// High timer
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 4.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.100000001f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_SMOKE)
	{
		ad_pe_ent.set (&qfields::ad_dpp_only, 1.0f);
		switch (qcpp_case (E (E (ad_pe_ent)->ad_pemit_source)->ad_exactskin))
		{
			case 0:
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEGREY1));
				break;
			case 1:
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEGREY2));
				break;
			case 2:
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEWHITE));
				break;
			case 3:
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKETOXIC));
				break;
			case 4:
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEGREEN));
				break;
			case 5:
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEPURPLE));
				break;
			case 6:
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKERED));
				break;
			case 7:
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEFIRE));
				break;
		}
		ad_pe_ent.set (&qfields::ad_dpp_rnd, E (E (ad_pe_ent)->ad_pemit_source)->delay);
		ad_pe_ent.set (&qfields::ad_dpp_wait, E (E (ad_pe_ent)->ad_pemit_source)->wait);
		ad_pe_ent.set (&qfields::ad_dpp_vel,
		               E (E (ad_pe_ent)->ad_pemit_source)->movedir * E (E (ad_pe_ent)->ad_pemit_source)->height);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_RESPAWN)
	{
		// Particle emitter start delay
		ad_pe_ent.set (&qfields::ad_start_delay, 0.100000001f);
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_YELLOW));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// Variable, depends on spawn rate
		ad_pe_ent.set (&qfields::ad_part_limit, 25.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 1.0f);
		// Custom for each item
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 1.0f));
		// Slowly move upwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 10.0f));
		// Flat base of model
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (16.0f, 16.0f, 0.0f));
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.x > 0.0f)
		{
			QSETF (ad_pe_ent, fld::ad_part_vol, 463112, E (E (ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.x);
		}
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.y > 0.0f)
		{
			QSETF (ad_pe_ent, fld::ad_part_vol_y, 463120, E (E (ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.y);
		}
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 6.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.0500000007f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Particles floating up, starts slow
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_RESPAWN));
		// NO Random time multiplier
		ad_pe_ent.set (&qfields::ad_dpp_rnd, 0.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_MEGAH)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_WHITE));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 3.5f);
		// Move up to the top of the key
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (12.0f, 12.0f, 4.0f));
		// Slight wobble
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (0.0f, 0.0f, 8.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.0500000007f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.100000001f);
		// Particles drifting out from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_MEGAH));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_ARMOR)
	{
		if ((float)((int)E (E (ad_pe_ent)->ad_pemit_source)->items & (int)qk::IT_ARMOR1) != 0.0f)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_LGREEN));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_LGREEN));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
			// Green particles + smoke
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ARMOR1));
		}
		else if ((float)((int)E (E (ad_pe_ent)->ad_pemit_source)->items & (int)qk::IT_ARMOR2) != 0.0f)
		{
			if ((float)((int)E (E (ad_pe_ent)->ad_pemit_source)->spawnflags & (int)qk::ad_ARMOR_BLUE) != 0.0f)
			{
				ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
				ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
				// Blue particles + smoke
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ARMOR2BLUE));
			}
			else
			{
				ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_YELLOW));
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_YELLOW));
				ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
				// Yellow particles + smoke
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ARMOR2));
			}
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_RED));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_RED));
			// Red particles + smoke
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ARMOR3));
			// High Amount of particles
		}
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.75f);
		// Move up to middle of Suit
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (6.0f, 6.0f, 4.0f));
		// Move upwards
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.200000003f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_KEYSILVER)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_BLUE));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Move up to the top of the key
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (16.0f, 16.0f, 8.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Blue particles from top of key
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYSILVER));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_KEYGOLD)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GOLD));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Move up to the top of the key
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (16.0f, 16.0f, 8.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Yellow particles from top of key
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYGOLD));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_KEYRED)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_RED));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Move up to the top of the key
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (16.0f, 16.0f, 8.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Red particles from top of key
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYRED));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_KEYGREEN)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Move up to the top of the key
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (16.0f, 16.0f, 8.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Green particles from top of key
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYGREEN));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_KEYPURPLE)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_PURP));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_PURP));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_PURP));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Move up to the top of the key
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (16.0f, 16.0f, 8.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Purple particles from top of key
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYPURPLE));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_KEYWHITE)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_WHITE));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Move up to the top of the key
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (16.0f, 16.0f, 8.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// White particles from top of key
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYWHITE));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_SIGIL)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_PURP));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_PURP));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_PURP));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 1.5f);
		// Move up to center of sigil
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (8.0f, 8.0f, 16.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Purple particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SIGIL));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_BACKPACK)
	{
		switch (qcpp_case (E (E (ad_pe_ent)->ad_pemit_source)->ad_exactskin))
		{
			case 1:
				ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
				ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREEN));
				// Green
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKG));
				break;
			case 2:
				ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
				ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
				// Blue
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKB));
				break;
			case 3:
				ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_RED));
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
				ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
				// Red
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKR));
				break;
			case 4:
				ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GOLD));
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
				ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
				// Yellow
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKY));
				break;
			case 5:
				ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
				ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
				// Green
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKG));
				break;
			default:
				ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_GREY));
				ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
				ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
				// Default Grey/White
				ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACK));
				// High Amount of particles
				break;
		}
		ad_pe_ent.set (&qfields::ad_part_limit, 50.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Middle of pack
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (16.0f, 16.0f, 8.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_SUIT)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.75f);
		// Move up to belt of Suit (chest=32)
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 28.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (8.0f, 8.0f, 3.0f));
		// Move upwards
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Green/Yellow particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SUIT));
		// Slow timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 0.5f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_PENT)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_RED));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.5f);
		// Move up to center of Pent
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (12.0f, 12.0f, 12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Red/Gold particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PENT));
		// Slow timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 1.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_SRING)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_YELLOW));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 35.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Move up to the top of the amulet
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 6.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (8.0f, 8.0f, 3.0f));
		// Move downwards
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, -12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.100000001f);
		// White/Gold particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SRING));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_QUAD)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 1.5f);
		// Move up to center of quad
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (10.0f, 10.0f, 16.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Blue/White particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_QUAD));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_TOMEOFP)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GOLD));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_YELLOW));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Lower part of book
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (16.0f, 16.0f, 8.0f));
		// Move downward
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, -4.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.0500000007f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0500000007f);
		// Yellow particles
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TOMEOFP));
		// Slow timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 0.5f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_SHARP)
	{
		if (E (E (ad_pe_ent)->ad_pemit_source)->ad_exactskin == 1.0f)
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
			// Green particles from center
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SHARPG));
		}
		else
		{
			ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_PURP));
			ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_PURP));
			ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
			// Purple particles from center
			ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SHARP));
			// High Amount of particles
		}
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 1.5f);
		// Move up to center
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (10.0f, 10.0f, 16.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_PIERCE)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_PURP));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_PURP));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 1.5f);
		// Move up to center
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (8.0f, 8.0f, 4.0f));
		// Move upwards
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Purple particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PIERCE));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_LAVASHIELD)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_RED));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Medium life time
		ad_pe_ent.set (&qfields::ad_part_life, 3.0f);
		// Move up to middle of shield
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
		// Move upwards
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Slight wobble as moving up
		ad_pe_ent.set (&qfields::ad_part_velrand, glm::vec3 (4.0f, 4.0f, 8.0f));
		// Tall volume
		ad_pe_ent.set (&qfields::ad_part_vol, glm::vec3 (8.0f, 8.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Volume
		ad_pe_ent.set (&qfields::ad_part_veltype, 0.0f);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.0500000007f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.100000001f);
		// Particles drifting out from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_LAVASHIELD));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_AIRTANK)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_WHITE));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.75f);
		// Move up to mouth piece
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 20.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (8.0f, 8.0f, 3.0f));
		// Move upwards
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, 12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Blue/White particles raising up
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_AIRTANK));
		// Slow timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 0.5f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_BLASTBELT)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.5f);
		// Move up to center of Belt
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (12.0f, 12.0f, 12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Blue/Silver particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BLASTBELT));
		// Slow timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 1.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_BLASTBELT2)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 75.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.5f);
		// Move up to center of Belt
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (12.0f, 12.0f, 12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
		// Red/Yellow particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BLASTBELT2));
		// Slow timer
		ad_pe_ent.set (&qfields::ad_dpp_wait, 1.0f);
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_JUMPBOOTS)
	{
		ad_pe_ent.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_YELLOW));
		ad_pe_ent.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		ad_pe_ent.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// High Amount of particles
		ad_pe_ent.set (&qfields::ad_part_limit, 35.0f);
		// Short life time
		ad_pe_ent.set (&qfields::ad_part_life, 2.0f);
		// Move up to the top of the boots
		ad_pe_ent.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 6.0f));
		// Speed of particles outwards
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (8.0f, 8.0f, 3.0f));
		// Move downwards
		ad_pe_ent.set (&qfields::ad_part_velbase, glm::vec3 (0.0f, 0.0f, -12.0f));
		// Explosion
		ad_pe_ent.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
		// Mid range distance
		ad_pe_ent.set (&qfields::ad_wakeup_dist, 768.0f);
		// Medium timer (runs all the time)
		ad_pe_ent.set (&qfields::ad_wakeup_timer, 1.0f);
		// Fast Spawn rate
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// Spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.100000001f);
		// White/Gold particles from center
		ad_pe_ent.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_JBOOTS));
	}
	else if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_WEATHER)
	{
		ad_pe_ent.set (&qfields::ad_part_limit, E (E (ad_pe_ent)->ad_pemit_source)->count);
		ad_pe_ent.set (&qfields::ad_part_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (ad_pe_ent, fld::ad_part_vel_z, 463962, E (E (ad_pe_ent)->ad_pemit_source)->speed);
		ad_pe_ent.set (&qfields::ad_part_velrand, E (E (ad_pe_ent)->ad_pemit_source)->v_angle);
		ad_pe_ent.set (&qfields::ad_wakeup_dist, E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
		ad_pe_ent.set (&qfields::ad_wakeup_timer, E (E (ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
		// Default timer
		ad_pe_ent.set (&qfields::ad_spawn_base, 0.100000001f);
		// No spawn rate randomness
		ad_pe_ent.set (&qfields::ad_spawn_rand, 0.0f);
	}
	else
	{
		game::dprint (qstr::style_no, E (ad_pe_ent)->ad_part_style, qstr::not_valid_nl);
		// empty definition
		ad_pe_ent.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_EMPTY);
		// Visual problem
		qc::ad_spawn_marker (E (ad_pe_ent)->origin, qk::ad_SPNMARK_YELLOW);
	}
	return E (ad_pe_ent)->ad_part_style;
}

// ad/ad_part_emitter.qc:1025
void ad_misc_particle_off (Ent self, Ent ad_pe_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_off);
	if (E (ad_pe_ent)->ad_classtype != qk::ad_CT_PARTICLEEMIT)
	{
		return;
	}
	if (E (ad_pe_ent)->state == qk::ad_STATE_OFF)
	{
		return;
	}
	if (E (ad_pe_ent)->state == qk::ad_STATE_SETUP)
	{
		ad_pe_ent.set (&qfields::spawnflags, qk::ad_PARTICLE_START_OFF);
		return;
	}
	ad_pe_ent.set (&qfields::state, qk::ad_STATE_OFF);
	ad_pe_ent.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_FCIRCLE)
	{
		qc::ad_particle_ring (self,
		                      E (ad_pe_ent)->origin,
		                      glm::vec3 (0.0f, 0.0f, 4.0f),
		                      glm::vec3 (4.0f, 4.0f, 16.0f),
		                      E (ad_pe_ent)->ad_part_vol.x + 8.0f,
		                      E (ad_pe_ent)->ad_part_limit,
		                      E (ad_pe_ent)->ad_part_life,
		                      4.0f);
		qc::ad_particle_ring (self,
		                      E (ad_pe_ent)->origin,
		                      glm::vec3 (0.0f, 0.0f, 4.0f),
		                      glm::vec3 (0.0f, 0.0f, 12.0f),
		                      E (ad_pe_ent)->ad_part_vol.x + -4.0f,
		                      E (ad_pe_ent)->ad_part_limit,
		                      E (ad_pe_ent)->ad_part_life,
		                      1.0f);
	}
}

// ad/ad_part_emitter.qc:1046
void ad_misc_particle_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_use);
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	if (self->state == qk::ad_STATE_SETUP)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_PARTICLE_START_ON) != 0.0f)
		{
			self.set (&qfields::spawnflags, qk::ad_PARTICLE_START_OFF);
			return;
		}
		self.set (&qfields::spawnflags, qk::ad_PARTICLE_START_ON);
		return;
	}
	if (self->ad_part_style == qk::ad_PARTICLE_STYLE_EMPTY)
	{
		return;
	}
	if (self->state == qk::ad_STATE_OFF)
	{
		self.set (&qfields::state, qk::ad_STATE_ON);
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
		if ((G->ad_ext_dppart || self->ad_dpp_only) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f) &&
		    (E (G->world)->ad_sprite_particles == 0.0f))
		{
			if (self->ad_part_style == qk::ad_PARTICLE_STYLE_FCIRCLE)
			{
				qc::ad_emitdpp_fcircle (self);
				return;
			}
			if (self->ad_part_style == qk::ad_PARTICLE_STYLE_WEATHER)
			{
				if ((!G->ad_ext_dpsnow) || (!G->ad_ext_dprain))
				{
					return;
				}
				qc::ad_emitepp_weather (self);
				return;
			}
			qc::ad_emitdpp_particle (self);
			return;
		}
		if (self->ad_part_style == qk::ad_PARTICLE_STYLE_WEATHER)
		{
			return;
		}
		qc::ad_emit_particle (self);
		return;
	}
	qc::ad_spawn_arrow (self->origin, glm::vec3 (-90.0f, 0.0f, 0.0f), 0.0f);
	qc::ad_misc_particle_off (self, self);
}

// ad/ad_part_emitter.qc:1091
void ad_misc_particle_on (Ent ad_pe_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_on);
	if (E (ad_pe_ent)->ad_classtype != qk::ad_CT_PARTICLEEMIT)
	{
		return;
	}
	if (E (ad_pe_ent)->state == qk::ad_STATE_ON)
	{
		return;
	}
	if (E (ad_pe_ent)->state == qk::ad_STATE_SETUP)
	{
		ad_pe_ent.set (&qfields::spawnflags, qk::ad_PARTICLE_START_ON);
		return;
	}
	ad_pe_ent.set (&qfields::state, qk::ad_STATE_OFF);
	ad_pe_ent.set (&qfields::think, game::Fn (fnum::ad_misc_particle_use));
	// ad_pe_ent.nextthink = time + ad_TIME_MINTICK;
	ad_pe_ent.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// ad/ad_part_emitter.qc:1108
void ad_misc_particle_update (Ent ad_pe_ent, float ad_partemit_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_update);
	if (E (ad_pe_ent)->ad_classtype != qk::ad_CT_PARTICLEEMIT)
	{
		return;
	}
	if (E (ad_pe_ent)->state == qk::ad_STATE_SETUP)
	{
		return;
	}
	if (E (ad_pe_ent)->ad_part_style == qk::ad_PARTICLE_STYLE_EMPTY)
	{
		return;
	}
	ad_pe_ent.set (&qfields::ad_part_style, ad_partemit_style);
	if (qc::ad_misc_particle_style (ad_pe_ent) == 0.0f)
	{
		bi::dprint (qstr::error_updating_emitter);
	}
}

// ad/ad_part_emitter.qc:1120
void ad_misc_particle_switch_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_switch_on);
	qc::ad_misc_particle_on (self);
}

// ad/ad_part_emitter.qc:1121
void ad_misc_particle_switch_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_switch_off);
	qc::ad_misc_particle_off (self, self);
}

// ad/ad_part_emitter.qc:1122
void ad_misc_particle_switch_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_switch_disable);
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_part_emitter.qc:1126
void ad_misc_particle_finishsetup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_finishsetup);
	if (self->ad_part_style != qk::ad_PARTICLE_STYLE_EMPTY)
	{
		// Starting circular angle
		self.set (&qfields::ad_circular_angle, 0.0f);
		// Initial state
		self.set (&qfields::state, qk::ad_STATE_OFF);
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		if (QI (QCPP_SNE (self->targetname, qstr::empty)))
		{
			self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
		}
		else
		{
			self.set (&qfields::use, game::Fn (fnum::ad_misc_particle_use));
		}
		self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_particle_switch_on));
		self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_misc_particle_switch_off));
		self.set (&qfields::ad_estate_disable, game::Fn (fnum::ad_misc_particle_switch_disable));
		self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_misc_particle_use));
		if ((float)((int)self->spawnflags & (int)qk::ad_PARTICLE_START_ON) != 0.0f)
		{
			qc::ad_misc_particle_use (self);
		}
	}
}

// ad/ad_part_emitter.qc:1149
void ad_misc_particle_delay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_delay);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::ad_pemit_target, bi::find (G->world, fld::targetname, self->target));
	}
	if (!self->ad_pemit_target)
	{
		self.set (&qfields::target, qstr::empty);
	}
	if (!QI (self->ad_start_delay))
	{
		self.set (&qfields::ad_start_delay, 1.0f + (qbi::random () * 2.0f));
	}
	self.set (&qfields::nextthink, G->time + self->ad_start_delay);
	self.set (&qfields::think, game::Fn (fnum::ad_misc_particle_finishsetup));
}

// ad/ad_part_emitter.qc:1160
void ad_misc_particletemplate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particletemplate);
	self.set (&qfields::ad_classtype, qk::ad_CT_PARTICLETEMP);
	if (QI (QCPP_SNE (self->ad_spr_name1, qstr::empty)))
	{
		bi::precache_model (self->ad_spr_name1);
	}
	if (QI (QCPP_SNE (self->ad_spr_name2, qstr::empty)))
	{
		bi::precache_model (self->ad_spr_name2);
	}
	if (QI (QCPP_SNE (self->ad_spr_name3, qstr::empty)))
	{
		bi::precache_model (self->ad_spr_name3);
	}
}

// ad/ad_part_emitter.qc:1170
void ad_misc_particle_copytemplate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_copytemplate);
	glm::vec3 v0;
	int ad_fdest = bi::find (G->world, fld::targetname, self->ad_target2).ofs ();
	while (frame.turn () && ad_fdest)
	{
		if (E (ad_fdest)->ad_classtype == qk::ad_CT_PARTICLETEMP)
		{
			self.set (&qfields::owner, Ent (ad_fdest));
			ad_fdest = G->world.ofs ();
			continue;
		}
		ad_fdest = bi::find (Ent (ad_fdest), fld::targetname, self->ad_target2).ofs ();
	}
	if (!self->owner)
	{
		bi::dprint (qstr::missing_target_template_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		return;
	}
	self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_CUSTOM);
	if (E (self->owner)->ad_spr_name1.id ())
	{
		self.set (&qfields::ad_spr_name1, E (self->owner)->ad_spr_name1);
	}
	else
	{
		self.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
	}
	if (E (self->owner)->ad_spr_name2.id ())
	{
		self.set (&qfields::ad_spr_name2, E (self->owner)->ad_spr_name2);
	}
	else
	{
		self.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
	}
	if (E (self->owner)->ad_spr_name3.id ())
	{
		self.set (&qfields::ad_spr_name3, E (self->owner)->ad_spr_name3);
	}
	else
	{
		self.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
	}
	if (E (self->owner)->ad_part_movetype != 0.0f)
	{
		self.set (&qfields::ad_part_movetype, E (self->owner)->ad_part_movetype);
	}
	else
	{
		self.set (&qfields::ad_part_movetype, qk::MOVETYPE_NOCLIP);
	}
	if (E (self->owner)->ad_part_limit != 0.0f)
	{
		self.set (&qfields::ad_part_limit, E (self->owner)->ad_part_limit);
	}
	else
	{
		self.set (&qfields::ad_part_limit, 25.0f);
	}
	if (E (self->owner)->ad_part_life != 0.0f)
	{
		self.set (&qfields::ad_part_life, E (self->owner)->ad_part_life);
	}
	else
	{
		self.set (&qfields::ad_part_life, 1.0f);
	}
	if (!qvnot (E (self->owner)->ad_part_ofs))
	{
		v0 = E (self->owner)->ad_part_ofs;
		self.set (&qfields::ad_part_ofs, v0);
	}
	else
	{
		self.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (E (self->owner)->ad_part_veltype != 0.0f)
	{
		self.set (&qfields::ad_part_veltype, E (self->owner)->ad_part_veltype);
	}
	else
	{
		self.set (&qfields::ad_part_veltype, qk::ad_PARTICLE_ORIGIN_CENTER);
	}
	if (!qvnot (E (self->owner)->ad_part_vel))
	{
		v0 = E (self->owner)->ad_part_vel;
		self.set (&qfields::ad_part_vel, v0);
	}
	if (!qvnot (E (self->owner)->ad_part_velbase))
	{
		v0 = E (self->owner)->ad_part_velbase;
		self.set (&qfields::ad_part_velbase, v0);
	}
	if (!qvnot (E (self->owner)->ad_part_velrand))
	{
		v0 = E (self->owner)->ad_part_velrand;
		self.set (&qfields::ad_part_velrand, v0);
	}
	if (E (self->owner)->ad_part_velrot != 0.0f)
	{
		self.set (&qfields::ad_part_velrot, E (self->owner)->ad_part_velrot);
	}
	if (!qvnot (E (self->owner)->ad_part_vol))
	{
		v0 = E (self->owner)->ad_part_vol;
		self.set (&qfields::ad_part_vol, v0);
	}
	if (E (self->owner)->ad_wakeup_dist != 0.0f)
	{
		self.set (&qfields::ad_wakeup_dist, E (self->owner)->ad_wakeup_dist);
	}
	else
	{
		self.set (&qfields::ad_wakeup_dist, 1024.0f);
	}
	if (E (self->owner)->ad_wakeup_timer != 0.0f)
	{
		self.set (&qfields::ad_wakeup_timer, E (self->owner)->ad_wakeup_timer);
	}
	else
	{
		self.set (&qfields::ad_wakeup_timer, 1.0f);
		// if (self.ad_wakeup_timer < ad_TIME_MINTICK) self.ad_wakeup_timer = ad_TIME_MINTICK;
	}
	if (self->ad_wakeup_timer < 0.00999999978f)
	{
		self.set (&qfields::ad_wakeup_timer, 0.00999999978f);
	}
	if (E (self->owner)->ad_spawn_base != 0.0f)
	{
		self.set (&qfields::ad_spawn_base, E (self->owner)->ad_spawn_base);
	}
	else
	{
		self.set (&qfields::ad_spawn_base, 0.100000001f);
		// if (self.ad_spawn_base < ad_TIME_MINTICK) self.ad_spawn_base = ad_TIME_MINTICK;
	}
	if (self->ad_spawn_base < 0.00999999978f)
	{
		self.set (&qfields::ad_spawn_base, 0.00999999978f);
	}
	if (E (self->owner)->ad_spawn_rand != 0.0f)
	{
		self.set (&qfields::ad_spawn_rand, E (self->owner)->ad_spawn_rand);
	}
	else
	{
		self.set (&qfields::ad_spawn_rand, 0.0f);
	}
	if (E (self->owner)->ad_dpp_name.id ())
	{
		self.set (&qfields::ad_dpp_name, E (self->owner)->ad_dpp_name);
	}
	else
	{
		self.set (&qfields::ad_dpp_name, qstr::empty);
	}
	if (E (self->owner)->ad_dpp_wait != 0.0f)
	{
		self.set (&qfields::ad_dpp_wait, E (self->owner)->ad_dpp_wait);
	}
	else
	{
		self.set (&qfields::ad_dpp_wait, 0.100000001f);
		// if (self.ad_dpp_wait < ad_TIME_MINTICK) self.ad_dpp_wait = ad_TIME_MINTICK;
	}
	if (self->ad_dpp_wait < 0.00999999978f)
	{
		self.set (&qfields::ad_dpp_wait, 0.00999999978f);
	}
	if (E (self->owner)->ad_dpp_rnd != 0.0f)
	{
		self.set (&qfields::ad_dpp_rnd, E (self->owner)->ad_dpp_rnd);
	}
	else
	{
		self.set (&qfields::ad_dpp_rnd, 0.0f);
	}
	if (!qvnot (E (self->owner)->ad_dpp_vel))
	{
		v0 = E (self->owner)->ad_dpp_vel;
		self.set (&qfields::ad_dpp_vel, v0);
	}
	else
	{
		self.set (&qfields::ad_dpp_vel, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	qc::ad_misc_particle_delay (self);
}

// ad/ad_part_emitter.qc:1248
void ad_misc_particle_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_setup);
	if (qc::ad_misc_particle_style (self) != qk::ad_PARTICLE_STYLE_EMPTY)
	{
		qc::ad_misc_particle_delay (self);
	}
}

// ad/ad_part_emitter.qc:1262
Ent ad_spawn_pemitter (Ent ad_pe_source, Ent ad_pe_target, float ad_pe_style, float ad_pe_spawnf)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spawn_pemitter);
	int ad_new_pe = bi::spawn ().ofs ();
	Ent (ad_new_pe).set (&qfields::ad_classtype, qk::ad_CT_PARTICLEEMIT);
	Ent (ad_new_pe).set (&qfields::state, qk::ad_STATE_SETUP);
	Ent (ad_new_pe).set (&qfields::ad_pemit_source, ad_pe_source);
	if (ad_pe_source != ad_pe_target)
	{
		Ent (ad_new_pe).set (&qfields::ad_pemit_target, ad_pe_target);
	}
	qc::ad_gen_unique_no (ad_pe_source);
	Ent (ad_new_pe).set (&qfields::ad_entno_unique, E (ad_pe_source)->ad_entno_unique);
	if (E (ad_pe_source)->ad_bsporigin != 0.0f)
	{
		Ent (ad_new_pe).set (&qfields::origin, qc::ad_bmodel_origin (ad_pe_source));
	}
	else
	{
		Ent (ad_new_pe).set (&qfields::origin, E (ad_pe_source)->origin);
	}
	if (E (ad_pe_source)->ad_part_static == 1.0f)
	{
		Ent (ad_new_pe).set (&qfields::ad_part_static, E (ad_pe_source)->ad_part_static);
		Ent (ad_new_pe).set (&qfields::ad_pemit_source, Ent (ad_new_pe));
		Ent (ad_new_pe).set (&qfields::ad_pemit_target, G->world);
	}
	bi::setorigin (Ent (ad_new_pe), E (ad_new_pe)->origin);
	// must use global defs
	Ent (ad_new_pe).set (&qfields::ad_part_style, ad_pe_style);
	// spawnflags are parameters
	Ent (ad_new_pe).set (&qfields::spawnflags, ad_pe_spawnf);
	// Copy over any angle params
	Ent (ad_new_pe).set (&qfields::angles, E (ad_pe_source)->angles);
	Ent (ad_new_pe).set (&qfields::think, game::Fn (fnum::ad_misc_particle_setup));
	Ent (ad_new_pe).set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
	return Ent (ad_new_pe);
}

// ad/ad_part_emitter.qc:1304
void ad_misc_particle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle);
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::spawnflags, qk::ad_PARTICLE_START_OFF);
	}
	else
	{
		self.set (&qfields::spawnflags, qk::ad_PARTICLE_START_ON);
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_PARTICLEEMIT);
	self.set (&qfields::ad_pemit_source, self);
	qc::ad_gen_unique_no (self);
	self.set (&qfields::state, qk::ad_STATE_SETUP);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_misc_particle_use));
	}
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
		self.set (&qfields::think, game::Fn (fnum::ad_misc_particle_copytemplate));
		return;
	}
	if (QCPP_SEQ (self->message, qstr::armor1))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_ARMOR);
		self.set (&qfields::items, qk::IT_ARMOR1);
	}
	else if (QCPP_SEQ (self->message, qstr::armor2))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_ARMOR);
		self.set (&qfields::items, qk::IT_ARMOR2);
	}
	else if (QCPP_SEQ (self->message, qstr::armor3))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_ARMOR);
		self.set (&qfields::items, qk::IT_ARMOR3);
	}
	else if (QCPP_SEQ (self->message, qstr::book))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_BOOK);
	}
	else if (QCPP_SEQ (self->message, qstr::electric))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_ELECTRIC);
	}
	else if (QCPP_SEQ (self->message, qstr::fcircle))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_FCIRCLE);
	}
	else if (QCPP_SEQ (self->message, qstr::flames))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_FLAMES);
	}
	else if (QCPP_SEQ (self->message, qstr::flamel))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_FLAMEL);
	}
	else if (QCPP_SEQ (self->message, qstr::keygold))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_KEYGOLD);
	}
	else if (QCPP_SEQ (self->message, qstr::keysilver))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_KEYSILVER);
	}
	else if (QCPP_SEQ (self->message, qstr::keyred))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_KEYRED);
	}
	else if (QCPP_SEQ (self->message, qstr::keygreen))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_KEYGREEN);
	}
	else if (QCPP_SEQ (self->message, qstr::keypurple))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_KEYPURPLE);
	}
	else if (QCPP_SEQ (self->message, qstr::keywhite))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_KEYWHITE);
	}
	else if (QCPP_SEQ (self->message, qstr::megah))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_MEGAH);
	}
	else if (QCPP_SEQ (self->message, qstr::pent))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_PENT);
	}
	else if (QCPP_SEQ (self->message, qstr::portal))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_PORTAL);
	}
	else if (QCPP_SEQ (self->message, qstr::jumppad))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_JUMPPAD);
	}
	else if (QCPP_SEQ (self->message, qstr::quad))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_QUAD);
	}
	else if (QCPP_SEQ (self->message, qstr::sigil))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_SIGIL);
	}
	else if (QCPP_SEQ (self->message, qstr::altar))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_ALTAR);
	}
	else if (QCPP_SEQ (self->message, qstr::skill))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_SKILL);
	}
	else if (QCPP_SEQ (self->message, qstr::bskill))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_BSKILL);
	}
	else if (QCPP_SEQ (self->message, qstr::gskill))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_GSKILL);
	}
	else if (QCPP_SEQ (self->message, qstr::pskill))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_PSKILL);
	}
	else if (QCPP_SEQ (self->message, qstr::sring))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_SRING);
	}
	else if (QCPP_SEQ (self->message, qstr::suit))
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_SUIT);
	}
	else
	{
		bi::dprint (qstr::missing_particle_style_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		return;
	}
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::ad_misc_particle_setup));
}

// ad/ad_part_emitter.qc:1368
void ad_misc_particle_burst_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_burst_use);
	qc::ad_particle_explode (self,
	                         self->origin + self->ad_part_ofs,
	                         self->count,
	                         self->ad_part_life,
	                         self->ad_part_style,
	                         self->ad_part_movetype);
	if (self->waitmin > 0.0f)
	{
		if (self->ad_pausetime == 0.0f)
		{
			if (!QI (self->ad_waitmin2))
			{
				self.set (&qfields::ad_waitmin2, 0.100000001f);
			}
			self.set (&qfields::ad_pausetime, G->time + self->waitmin);
		}
		if (self->ad_pausetime > G->time)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_misc_particle_burst_use));
			self.set (&qfields::nextthink, G->time + self->ad_waitmin2);
			return;
		}
		self.set (&qfields::ad_pausetime, 0.0f);
	}
}

// ad/ad_part_emitter.qc:1388
void ad_misc_particle_burst_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_burst_setup);
	if (!QI (self->ad_pemit_tcount))
	{
		self.set (&qfields::count, 20.0f);
	}
	if (!QI (self->ad_part_life))
	{
		self.set (&qfields::ad_part_life, 2.0f);
	}
	if (qc::ad_CheckZeroVector (self->ad_part_ofs) != 0.0f)
	{
		self.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	switch (qcpp_case (self->ad_part_style))
	{
		case 1:
			self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_YELLOW);
			break;
		case 2:
			self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_GREEN);
			break;
		case 3:
			self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_RED);
			break;
		case 4:
			self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_BLUE);
			break;
		case 5:
			self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_PURPLE);
			break;
		case 6:
			self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_FIRE);
			break;
		default:
			self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_WHITE);
			break;
	}
	if (self->ad_part_movetype == 3.0f)
	{
		self.set (&qfields::ad_part_movetype, qk::ad_PARTICLE_BURST_UPWARD);
		return;
	}
	if (self->ad_part_movetype == 4.0f)
	{
		self.set (&qfields::ad_part_movetype, qk::ad_PARTICLE_BURST_SHOCKWAVE);
		return;
	}
	if (self->ad_part_movetype == 5.0f)
	{
		self.set (&qfields::ad_part_movetype, qk::ad_PARTICLE_BURST_SKULLUP);
		return;
	}
	if (self->ad_part_movetype == 6.0f)
	{
		self.set (&qfields::ad_part_movetype, qk::ad_PARTICLE_BURST_LOSTUP);
		return;
	}
	if (self->ad_part_movetype == 7.0f)
	{
		self.set (&qfields::ad_part_movetype, qk::ad_PARTICLE_BURST_MINOTAUR);
		return;
	}
	self.set (&qfields::ad_part_movetype, qk::ad_PARTICLE_BURST_CENTER);
}

// ad/ad_part_emitter.qc:1414
void ad_misc_particle_burst (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_burst);
	self.set (&qfields::ad_classtype, qk::ad_CT_PARTICLEEMIT);
	self.set (&qfields::ad_pemit_source, self);
	self.set (&qfields::health, qk::ad_LARGE_TIMER);
	qc::ad_misc_particle_burst_setup (self);
	self.set (&qfields::use, game::Fn (fnum::ad_misc_particle_burst_use));
}

// ad/ad_part_emitter.qc:1426
void ad_misc_weather (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_weather);
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PARTICLE_START_OFF));
	}
	else
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PARTICLE_START_ON));
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_PARTICLEEMIT);
	self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_WEATHER);
	self.set (&qfields::ad_pemit_source, self);
	qc::ad_gen_unique_no (self);
	self.set (&qfields::state, qk::ad_STATE_SETUP);
	qc::ad_InitTrigger (self);
	self.set (&qfields::ad_bbmins, self->mins);
	self.set (&qfields::ad_bbmaxs, self->maxs);
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
	qc::ad_spawn_marker (self->oldorigin, 0.0f);
	self.set (&qfields::solid, qk::SOLID_NOT);
	if (!QI (self->count))
	{
		self.set (&qfields::count, qbi::rint (qbi::vlen (self->ad_bbmaxs - self->ad_bbmins) * 0.100000001f));
	}
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 30.0f);
	}
	self.set (&qfields::ad_attack_speed, (G->time + self->speed) + (qbi::random () * self->speed));
	if ((float)((int)self->spawnflags & (int)qk::ad_PARTICLE_WEATHER_SNOW) != 0.0f)
	{
		// Mostly white
		if (qc::ad_CheckZeroVector (self->pos1) != 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (8.0f, 15.0f, 0.0f));
		}
		if (qc::ad_CheckZeroVector (self->pos2) != 0.0f)
		{
			self.set (&qfields::pos2, glm::vec3 (100.0f, 100.0f, -100.0f));
		}
		// grey->white
	}
	else
	{
		if (qc::ad_CheckZeroVector (self->pos1) != 0.0f)
		{
			self.set (&qfields::pos1, glm::vec3 (1.0f, 15.0f, 0.0f));
		}
		if (qc::ad_CheckZeroVector (self->pos2) != 0.0f)
		{
			self.set (&qfields::pos2, glm::vec3 (100.0f, 100.0f, -500.0f));
		}
	}
	if (self->pos1.x > self->pos1.y)
	{
		QSETF (self, fld::pos1_z, 464999, self->pos1.x);
		QSETF (self, fld::pos1, 465002, self->pos1.y);
		QSETF (self, fld::pos1_y, 465005, self->pos1.z);
	}
	QSETF (self, fld::pos1_z, 465011, qbi::rint (self->pos1.y - self->pos1.x));
	if (self->pos1.z < 1.0f)
	{
		QSETF (self, fld::pos1_z, 465016, 1.0f);
	}
	float t92 = qc::ad_crandom ();
	QSETF (self, fld::ad_pos3_x, 465021, t92 * self->pos2.x);
	float t93 = qc::ad_crandom ();
	QSETF (self, fld::ad_pos3_y, 465026, t93 * self->pos2.y);
	QSETF (self, fld::ad_pos3_z, 465029, self->pos2.z);
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::ad_misc_particle_setup));
}

// ad/ad_part_emitter.qc:1501
void ad_Default_ParticleTrail (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Default_ParticleTrail);
	if (E (ad_targ)->ad_part_chance <= 0.0f)
	{
		ad_targ.set (&qfields::ad_part_chance, 0.200000003f);
	}
	if (qc::ad_CheckZeroVector (E (ad_targ)->ad_part_ofs) != 0.0f)
	{
		ad_targ.set (&qfields::ad_part_ofs, glm::vec3 (0.0f, 0.0f, 2.0f));
	}
	if (E (ad_targ)->ad_part_base <= 0.0f)
	{
		ad_targ.set (&qfields::ad_part_base, 1.0f);
	}
	if (E (ad_targ)->ad_part_rand <= 0.0f)
	{
		ad_targ.set (&qfields::ad_part_rand, 1.0f);
	}
	if (E (ad_targ)->ad_part_life <= 0.0f)
	{
		ad_targ.set (&qfields::ad_part_life, 2.0f);
	}
	if (E (ad_targ)->ad_part_trstyle <= 0.0f)
	{
		ad_targ.set (&qfields::ad_part_trstyle, qk::ad_PARTICLE_TRAIL_YELLOW);
	}
	else if (E (ad_targ)->ad_poisonous != 0.0f)
	{
		ad_targ.set (&qfields::ad_part_trstyle, qk::ad_PARTICLE_TRAIL_POISON);
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_YELLOW)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_YELLOW);
		ad_targ.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTY));
		// Skin/Yellow (96+8)
		ad_targ.set (&qfields::ad_part_qccol1, 104.0f);
		// Bright Yellow (192+6)
		ad_targ.set (&qfields::ad_part_qccol2, 198.0f);
		return;
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_GREEN)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_GREEN);
		ad_targ.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTG));
		// Swampy green (48+8)
		ad_targ.set (&qfields::ad_part_qccol1, 56.0f);
		// Light green (176+6)
		ad_targ.set (&qfields::ad_part_qccol2, 182.0f);
		return;
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_RED)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_RED);
		ad_targ.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTR));
		// Dark red (64+8)
		ad_targ.set (&qfields::ad_part_qccol1, 72.0f);
		// Light red (224+6)
		ad_targ.set (&qfields::ad_part_qccol2, 230.0f);
		return;
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_BLUE)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_BLUE);
		ad_targ.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTB));
		// Silver (32+8)
		ad_targ.set (&qfields::ad_part_qccol1, 40.0f);
		// Dark blue (208+6)
		ad_targ.set (&qfields::ad_part_qccol2, 214.0f);
		return;
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_PURPLE)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_PURPLE);
		ad_targ.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTP));
		// Mauve (128+8)
		ad_targ.set (&qfields::ad_part_qccol1, 136.0f);
		// Purple (144+6)
		ad_targ.set (&qfields::ad_part_qccol2, 150.0f);
		return;
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_FIRE)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_RED);
		ad_targ.set (&qfields::ad_dpp_name, qstr::tr_rocket);
		// Light red (64+6)
		ad_targ.set (&qfields::ad_part_qccol1, 70.0f);
		// Skin/Yellow (96+8)
		ad_targ.set (&qfields::ad_part_qccol2, 104.0f);
		return;
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_WHITE)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_WHITE);
		ad_targ.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTW));
		// Dark Grey (0+2)
		ad_targ.set (&qfields::ad_part_qccol1, 2.0f);
		// Light Grey (0+6)
		ad_targ.set (&qfields::ad_part_qccol2, 6.0f);
		return;
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_PLASMA)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_BLUE);
		ad_targ.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRPLASMA));
		// Silver (32+8)
		ad_targ.set (&qfields::ad_part_qccol1, 40.0f);
		// Bright Yellow (192+6)
		ad_targ.set (&qfields::ad_part_qccol2, 198.0f);
		return;
	}
	if (E (ad_targ)->ad_part_trstyle == qk::ad_PARTICLE_TRAIL_POISON)
	{
		ad_targ.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_GREEN);
		ad_targ.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRPOISON));
		// Swampy green (48+8)
		ad_targ.set (&qfields::ad_part_qccol1, 56.0f);
		// Light green (176+6)
		ad_targ.set (&qfields::ad_part_qccol2, 182.0f);
	}
}

// ad/ad_part_emitter.qc:1572
void ad_Custom_ParticleTrail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Custom_ParticleTrail);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished < G->time)
	{
		qc::ad_HazardProjectile_Finished (G->self);
		return;
	}
	if (self->ad_part_qctrail == 1.0f)
	{
		// Silver
		if (self->ad_part_qccol1 <= 0.0f)
		{
			self.set (&qfields::ad_part_qccol1, 40.0f);
		}
		// Dark blue
		if (self->ad_part_qccol2 <= 0.0f)
		{
			self.set (&qfields::ad_part_qccol2, 198.0f);
		}
		if (!G->ad_ext_dppart && (qbi::random () < 0.5f))
		{
			if (!self->ad_part_qctarget)
			{
				self.set (&qfields::ad_part_qcorigin, self->origin);
			}
			else
			{
				self.set (&qfields::ad_part_qcorigin, E (self->ad_part_qctarget)->origin);
			}
			if (qvne (self->ad_part_qcorigin, self->oldorigin))
			{
				self.set (&qfields::ad_part_qcdir, qc::ad_crandom () * glm::vec3 (1.0f, 1.0f, 1.0f));
				float ad_part_col = self->ad_part_qccol1 + qbi::rint (qbi::random () * 8.0f);
				bi::particle (self->ad_part_qcorigin, self->ad_part_qcdir, ad_part_col, 4.0f + qbi::rint (qbi::random () * 4.0f));
				ad_part_col = self->ad_part_qccol2 + qbi::rint (qbi::random () * 4.0f);
				bi::particle (self->ad_part_qcorigin, self->ad_part_qcdir, ad_part_col, 2.0f + qbi::rint (qbi::random () * 2.0f));
			}
		}
		if (self->ad_part_qcgrow && (self->ad_part_qcgrowtimer < G->time))
		{
			self.set (&qfields::frame, self->frame + 1.0f);
			if (self->frame < 6.0f)
			{
				self.set (&qfields::ad_part_qcgrowtimer, G->time + 0.100000001f);
			}
			else
			{
				self.set (&qfields::frame, 6.0f);
			}
		}
		if (self->ad_part_sectimer < G->time)
		{
			self.set (&qfields::ad_part_sectimer, G->time + 0.200000003f);
			if (self->ad_part_secfunc)
			{
				QCALLD (self->ad_part_secfunc);
			}
		}
		self.set (&qfields::oldorigin, self->ad_part_qcorigin);
		self.set (&qfields::think, game::Fn (fnum::ad_Custom_ParticleTrail));
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		return;
	}
	if (qbi::random () < self->ad_part_chance)
	{
		glm::vec3 v0 = self->origin + self->ad_part_ofs;
		float t0 = self->ad_part_base;
		t0 = t0 + (qbi::random () * self->ad_part_rand);
		qc::ad_particle_explode (self, v0, t0, self->ad_part_life + qbi::random (), self->ad_part_style, 0.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_Custom_ParticleTrail));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_part_emitter.qc:1637
void ad_misc_particle_trail_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_trail_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	if (self->ad_part_style == 0.0f)
	{
		qc::ad_Default_ParticleTrail (self);
	}
	if (!self->ad_part_qctarget)
	{
		if (QCPP_SEQ (self->target, qstr::empty))
		{
			bi::dprint (qstr::target_entity_is_missing_nl);
			qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
			qc::ad_entity_hide (self);
			return;
		}
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->target));
		if (self->ad_movetarget)
		{
			self.set (&qfields::ad_part_qctarget, self->ad_movetarget);
		}
		else
		{
			bi::dprint (qstr::target_entity_not_valid_nl);
			qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
			qc::ad_entity_hide (self);
			return;
		}
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	float t0 = G->ad_ext_dppart != 0.0f;
	if (QI (t0))
	{
		t0 = QCPP_SNE (self->ad_dpp_name, qstr::empty);
	}
	if (G->ad_ext_dppart && t0)
	{
		t0 = self->ad_part_qctarget.bits ();
		bi::particleeffectnum (self->ad_dpp_name);
		Ent (QI (t0)).set (&qfields::ad_traileffectnum, F (OFS_RETURN));
		self->ad_part_qctarget.set (&qfields::effects, 0.0f);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_Custom_ParticleTrail));
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
}

// ad/ad_part_emitter.qc:1686
void ad_misc_particle_trail_reset (Ent self)
{
	const FnFrame frame (fnum::ad_misc_particle_trail_reset);
	if (self->ad_part_qctarget)
	{
		self->ad_part_qctarget.set (&qfields::ad_traileffectnum, 0.0f);
		return;
	}
	self.set (&qfields::ad_traileffectnum, 0.0f);
}

// ad/ad_part_emitter.qc:1694
void ad_misc_particle_trail_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_trail_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	qc::ad_misc_particle_trail_reset (self);
}

// ad/ad_part_emitter.qc:1701
void ad_misc_particle_trail_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_trail_disable);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
	qc::ad_misc_particle_trail_reset (self);
}

// ad/ad_part_emitter.qc:1708
void ad_misc_particle_trail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_trail);
	const Ent self = game::self ();
	self.set (&qfields::ad_classtype, qk::ad_CT_PARTICLEEMIT);
	self.set (&qfields::ad_pemit_source, G->self);
	if ((self->ad_part_style < qk::ad_PARTICLE_TRAIL_YELLOW) || (self->ad_part_style > qk::ad_PARTICLE_TRAIL_WHITE))
	{
		bi::dprint (qstr::type_and_colour_missing_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (G->self);
		return;
	}
	self.set (&qfields::ad_part_qctrail, 1.0f);
	self.set (&qfields::ad_part_trstyle, self->ad_part_style);
	self.set (&qfields::ad_part_style, 0.0f);
	self.set (&qfields::ad_poisonous, 0.0f);
	self.set (&qfields::ad_part_sectimer, qk::ad_LARGE_TIMER);
	self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_misc_particle_trail_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_misc_particle_trail_off));
	self.set (&qfields::ad_estate_disable, game::Fn (fnum::ad_misc_particle_trail_disable));
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_misc_particle_trail_on));
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	self.set (&qfields::think, self->ad_estate_on);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
