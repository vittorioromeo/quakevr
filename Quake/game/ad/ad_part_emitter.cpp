// ad_part_emitter.cpp -- the game code of QuakeC's ad/ad_part_emitter.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "gview/ad/ad_part_emitter.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
constexpr int makevectors = 2;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int precache_model = 19;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int particle = 42;
constexpr int particleeffectnum = 9676;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_part_emitter.qc:9
float ad_misc_particle_style (int ad_pe_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_style, 1);
	float t0;
	int t1;
	glm::vec3 v0;
	// ad_pe_ent.ad_start_delay = 1 + (random()*2); // Particle emitter start delay (default)
	t0 = qbi::random() * 2.0f;
	t1 = QCPP_ADDRESS(ad_pe_ent, fld::ad_start_delay, 462025);
	QCPP_STOREP(t1, QI(1.0f + t0));
	// ad_pe_ent.ad_spr_frame = 1;     // Use all sprite frames (Light/Dark)
	Ent (ad_pe_ent).set (&qfields::ad_spr_frame, 1.0f);
	// ad_pe_ent.ad_dpp_name = "";     // DP particle effect name
	Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (QSTR(53425, "")));
	// ad_pe_ent.ad_dpp_wait = 0.1;     // Defautlt timer
	Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 0.100000001f);
	// ad_pe_ent.ad_dpp_rnd = 1;      // Random time multiplier
	Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 1.0f);
	// ad_pe_ent.ad_dpp_vel = '0 0 0';    // Velocity direction of particles
	Ent (ad_pe_ent).set (&qfields::ad_dpp_vel, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_pe_ent.ad_part_movetype = ad_MOVETYPE_NOCLIP;
	Ent (ad_pe_ent).set (&qfields::ad_part_movetype, G->FL_CLIENT_);
	// if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_PORTAL) {
	if (E(ad_pe_ent)->ad_part_style == G->MOVETYPE_BOUNCE_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_GREY));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_spr_frame = 3;     // Dark frames
		Ent (ad_pe_ent).set (&qfields::ad_spr_frame, 3.0f);
		// ad_pe_ent.ad_part_limit = 100;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 100.0f);
		// ad_pe_ent.ad_part_life = 3;     // Long life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 3.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';    // No change
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL;
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// if (ad_pe_ent.angles_y == -1) {
		if (E(ad_pe_ent)->angles.y == -1.0f)
		{
			// ad_pe_ent.ad_part_vel = '0 0 20';   // UP direction
			Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 20.0f));
			// ad_pe_ent.ad_dpp_name = ad_DPP_PORTALUP;  // particles flying up
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PORTALUP));
			// else if (ad_pe_ent.angles_y == -2) {
		}
		else if (E(ad_pe_ent)->angles.y == -2.0f)
		{
			// ad_pe_ent.ad_part_vel = '0 0 -20';  // DOWN direction
			Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, -20.0f));
			// ad_pe_ent.ad_dpp_name = ad_DPP_PORTALDOWN; // smoke falling down
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PORTALDOWN));
			// else {
			// if (ad_pe_ent.angles_y == 90 || ad_pe_ent.angles_y == 270) {
		}
		else
		{
			t0 = E(ad_pe_ent)->angles.y == 90.0f;
			if (!QI(t0))
			{
				t1 = QI(E(ad_pe_ent)->angles.y == 270.0f);
			}
			if (t0 || QF(t1))
			{
				// if (!ad_pe_ent.ad_part_vol) ad_pe_ent.ad_part_vol = '32 0 48'; // Volume (X/Y/Z)
				if (qvnot(E(ad_pe_ent)->ad_part_vol))
				{
					Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(32.0f, 0.0f, 48.0f));
				}
				// ad_pe_ent.ad_dpp_name = ad_DPP_PORTALSIDE;
				Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PORTALSIDE));
				// else {
				// if (!ad_pe_ent.ad_part_vol) ad_pe_ent.ad_part_vol = '0 32 48'; // Volume (X/Y/Z)
			}
			else
			{
				if (qvnot(E(ad_pe_ent)->ad_part_vol))
				{
					Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(0.0f, 32.0f, 48.0f));
				}
				// ad_pe_ent.ad_dpp_name = ad_DPP_PORTALFRONT;  // default direction
				Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PORTALFRONT));
				// makevectors(ad_pe_ent.angles);
			}
			QBUILTIN(qb::makevectors, E(ad_pe_ent)->angles);
			// ad_pe_ent.ad_part_vel = v_forward * 20;   // Slow speed away from portal
			Ent (ad_pe_ent).set (&qfields::ad_part_vel, G->v_forward * 20.0f);
			// if (!ad_pe_ent.ad_part_velrand) ad_pe_ent.ad_part_velrand = '10 10 4'; // More X/Y wobble
		}
		if (qvnot(E(ad_pe_ent)->ad_part_velrand))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(10.0f, 10.0f, 4.0f));
		}
		// if (!ad_pe_ent.ad_wakeup_dist) ad_pe_ent.ad_wakeup_dist = 768; // Mid range distance
		if (!QI(E(ad_pe_ent)->ad_wakeup_dist))
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		}
		// ad_pe_ent.ad_wakeup_timer = 4;       // High timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 4.0f);
		// if (!ad_pe_ent.ad_spawn_base) ad_pe_ent.ad_spawn_base = 0.1; // Fast Spawn rate
		if (!QI(E(ad_pe_ent)->ad_spawn_base))
		{
			Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		}
		// if (!ad_pe_ent.ad_spawn_rand) ad_pe_ent.ad_spawn_rand = 0.1; // Spawn rate randomness
		if (!QI(E(ad_pe_ent)->ad_spawn_rand))
		{
			Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.100000001f);
		}
		// ad_pe_ent.ad_dpp_vel = normalize(ad_pe_ent.ad_part_vel);  // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(E(ad_pe_ent)->ad_part_vel));
		Ent (ad_pe_ent).set (&qfields::ad_dpp_vel, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_JUMPPAD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_GRAB_AMMO_POUCH_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_GREY));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 100;   // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 100.0f);
		// ad_pe_ent.ad_part_life = 3;    // Long life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 3.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // Start below emitter origin
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Always go upwards
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_vel = '0 0 32';   // UP direction
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 32.0f));
		// ad_pe_ent.ad_part_velrand = '8 8 0';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(8.0f, 8.0f, 0.0f));
		// ad_pe_ent.ad_part_vol = '24 24 0';  // Volume around circle pad
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(24.0f, 24.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // inside circle volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 1024;   // Long range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 1024.0f);
		// ad_pe_ent.ad_wakeup_timer = 2;   // High timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 2.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Average Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.05;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0500000007f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_JUMPPAD;  // streaming up
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_JUMPPAD));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FCIRCLE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_MELEE_JUMP_)
	{
		// if (ad_pe_ent.ad_pemit_source.ad_spr_color == 2) {
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_color == 2.0f)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_BLUE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_BLUE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
			// ad_pe_ent.ad_dpp_name = ad_DPP_BFCIRCLE;  // Circular floor pattern
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BFCIRCLE));
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
			// ad_pe_ent.ad_spr_name2 = ad_PART_TORCH2;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_TORCH2));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_dpp_name = ad_DPP_FCIRCLE;  // Circular floor pattern
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FCIRCLE));
			// ad_pe_ent.ad_part_limit = 64;    // High Amount of particles
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 64.0f);
		// ad_pe_ent.ad_part_life = 5;    // Long life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 5.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 1';   // Slightly off floor
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 1.0f));
		// ad_pe_ent.ad_part_vel = '0 0 12';   // Slowly move upwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 0.0f));
		// if (ad_CheckZeroVector(ad_pe_ent.ad_pemit_source.ad_part_vol)) ad_pe_ent.ad_part_vol = '56 17 0';
		t0 = qc::ad_CheckZeroVector(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vol) != 0.0f;
		if (QI(t0))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(56.0f, 17.0f, 0.0f));
		}
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_RANDCIRCLE;
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->VR_ATT_DAGGER_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 0.5;   // 4x timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 0.5f);
		// if (!ad_pe_ent.ad_pemit_source.ad_spawn_base) ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_spawn_base))
		{
			Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		}
		// if (!ad_pe_ent.ad_pemit_source.ad_spawn_rand) ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_spawn_rand))
		{
			Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.200000003f);
		}
		// ad_pe_ent.ad_dpp_rnd = 0.2;    // Random time multiplier
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 0.200000003f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FFIELD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->IID_ROCKETS_)
	{
		// if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_YELLOW) {
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->TRUE_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_YELLOW;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_YELLOW));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_YELLOW;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_YELLOW));
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTY;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTY));
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_GREEN) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->VR_ATT_DAGGER_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_LGREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_LGREEN));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREEN));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_GREEN));
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTG;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTG));
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_RED) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_RED;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_RED));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_RED;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_RED));
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTR;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTR));
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_BLUE) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->FL_CLIENT_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_BLUE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_BLUE));
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTB;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTB));
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_PURPLE) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_PURP;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_PURP));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_PURP;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_PURP));
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTP;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTP));
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_FIRE) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->FL_MONSTER_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_GREY));
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTY;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTY));
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_WHITE;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_WHITE));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_GREY));
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTW;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FFIELDPARTW));
			// ad_pe_ent.ad_spr_frame = 0;
		}
		Ent (ad_pe_ent).set (&qfields::ad_spr_frame, 0.0f);
		// if (!ad_pe_ent.ad_pemit_source.ad_part_limit) ad_pe_ent.ad_part_limit = 25;
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_limit))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_limit, 25.0f);
			// else ad_pe_ent.ad_part_limit = ad_pe_ent.ad_pemit_source.ad_part_limit;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_limit, E(E(ad_pe_ent)->ad_pemit_source)->ad_part_limit);
			// if (!ad_pe_ent.ad_pemit_source.ad_part_life) ad_pe_ent.ad_part_life = 2;
		}
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_life))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
			// else ad_pe_ent.ad_part_life = ad_pe_ent.ad_pemit_source.ad_part_life;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_life, E(E(ad_pe_ent)->ad_pemit_source)->ad_part_life);
			// if (!ad_pe_ent.ad_pemit_source.ad_part_ofs) ad_pe_ent.ad_part_ofs = '0 0 0';
		}
		if (qvnot(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_ofs))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
			// else ad_pe_ent.ad_part_ofs = ad_pe_ent.ad_pemit_source.ad_part_ofs;
		}
		else
		{
			v0 = E(E(ad_pe_ent)->ad_pemit_source)->ad_part_ofs;
			Ent (ad_pe_ent).set (&qfields::ad_part_ofs, v0);
			// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL;
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// if (!ad_pe_ent.ad_part_velrand) ad_pe_ent.ad_part_velrand = '4 4 4';
		if (qvnot(E(ad_pe_ent)->ad_part_velrand))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 4.0f));
		}
		// if (ad_CheckZeroVector(ad_pe_ent.ad_pemit_source.ad_part_vol)) ad_pe_ent.ad_part_vol = '8 8 8';
		t0 = qc::ad_CheckZeroVector(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vol) != 0.0f;
		if (QI(t0))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(8.0f, 8.0f, 8.0f));
			// else ad_pe_ent.ad_part_vol = ad_pe_ent.ad_pemit_source.ad_part_vol;
		}
		else
		{
			v0 = E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vol;
			Ent (ad_pe_ent).set (&qfields::ad_part_vol, v0);
			// if (ad_CheckZeroVector(ad_pe_ent.ad_pemit_source.ad_part_vel)) ad_pe_ent.ad_part_vel = '0 0 4';
		}
		t0 = qc::ad_CheckZeroVector(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vel) != 0.0f;
		if (QI(t0))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 4.0f));
			// else ad_pe_ent.ad_part_vel = ad_pe_ent.ad_pemit_source.ad_part_vel;
		}
		else
		{
			v0 = E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vel;
			Ent (ad_pe_ent).set (&qfields::ad_part_vel, v0);
			// if (!ad_pe_ent.ad_pemit_source.ad_wakeup_dist) ad_pe_ent.ad_wakeup_dist = 768; // Mid range distance
		}
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist))
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		}
		// ad_pe_ent.ad_wakeup_timer = 4;       // High timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 4.0f);
		// if (!ad_pe_ent.ad_pemit_source.ad_spawn_base) ad_pe_ent.ad_spawn_base = 0.05; // Fast Spawn rate
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_spawn_base))
		{
			Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.0500000007f);
		}
		// if (ad_pe_ent.ad_spawn_base < 0.01) ad_pe_ent.ad_spawn_base = 0.01;   // Need minimum
		if (E(ad_pe_ent)->ad_spawn_base < 0.00999999978f)
		{
			Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.00999999978f);
		}
		// if (!ad_pe_ent.ad_pemit_source.ad_spawn_rand) ad_pe_ent.ad_spawn_rand = 0.1; // Spawn rate randomness
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_spawn_rand))
		{
			Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.100000001f);
		}
		// ad_pe_ent.ad_dpp_vel = ad_pe_ent.ad_part_vel;
		Ent (ad_pe_ent).set (&qfields::ad_dpp_vel, E(ad_pe_ent)->ad_part_vel);
		// ad_pe_ent.ad_dpp_wait = 0.01;
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 0.00999999978f);
		// ad_pe_ent.ad_dpp_rnd = 0.1;
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 0.100000001f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BOOK) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->MG3_BASE_HEALTH_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_BOOKRUNE1;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_BOOKRUNE1));
		// ad_pe_ent.ad_spr_name2 = ad_PART_BOOKRUNE2;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_BOOKRUNE2));
		// if (random()<0.5) ad_pe_ent.ad_spr_name3 = ad_PART_BOOKRUNE1;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_BOOKRUNE1));
			// else ad_pe_ent.ad_spr_name3 = ad_PART_BOOKRUNE2;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_BOOKRUNE2));
			// ad_pe_ent.ad_part_limit = 3;    // Very Low
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 3.0f);
		// ad_pe_ent.ad_part_life = 7;    // Long Life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 7.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 10';   // Top of Book
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Fly up
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_velrot = 45;   // Velocity rotation - y + random(y)
		Ent (ad_pe_ent).set (&qfields::ad_part_velrot, 45.0f);
		// ad_pe_ent.ad_part_vol = '1 1 0';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Close range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 8;   // High timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 8.0f);
		// ad_pe_ent.ad_spawn_base = 2;    // Slow (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 2.0f);
		// ad_pe_ent.ad_spawn_rand = 1;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 1.0f);
		// if (ad_pe_ent.ad_pemit_source.style == ad_MISCBOOK_BLUE) ad_pe_ent.ad_dpp_name = ad_DPP_BOOKBLUE;
		if (E(E(ad_pe_ent)->ad_pemit_source)->style == G->VR_ATT_DAGGER_)
		{
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BOOKBLUE));
			// else if (ad_pe_ent.ad_pemit_source.style == ad_MISCBOOK_RED) ad_pe_ent.ad_dpp_name = ad_DPP_BOOKRED;
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BOOKRED));
			// else ad_pe_ent.ad_dpp_name = ad_DPP_BOOKGOLD;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BOOKGOLD));
			// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		}
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 1.0f);
		// ad_pe_ent.ad_dpp_rnd = 2;     // Long pause
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 2.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_OPENBOOK) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_BMODTYPE_BRICK6)
	{
		// if (random()<0.5) ad_pe_ent.ad_spr_name1 = ad_PART_BOOKRUNE1;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_BOOKRUNE1));
			// else ad_pe_ent.ad_spr_name1 = ad_PART_BOOKRUNE2;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_BOOKRUNE2));
			// if (ad_pe_ent.ad_pemit_source.style == ad_MISCBOOK_BLUE) {
		}
		if (E(E(ad_pe_ent)->ad_pemit_source)->style == G->VR_ATT_DAGGER_)
		{
			// if (random() < 0.5) ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
				// else ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_BLUE;
			}
			else
			{
				Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_BLUE));
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_WHITE;
			}
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_WHITE));
			// ad_pe_ent.ad_dpp_name = ad_DPP_OPENBOOKBLUE;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_OPENBOOKBLUE));
			// else if (ad_pe_ent.ad_pemit_source.style == ad_MISCBOOK_RED) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (random() < 0.5) ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
				// else ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_RED;
			}
			else
			{
				Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_RED));
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			}
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_dpp_name = ad_DPP_OPENBOOKRED;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_OPENBOOKRED));
			// else {
			// if (random() < 0.5) ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_YELLOW;
		}
		else
		{
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_YELLOW));
				// else ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_YELLOW;
			}
			else
			{
				Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_YELLOW));
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			}
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_dpp_name = ad_DPP_OPENBOOKGOLD;
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_OPENBOOKGOLD));
			// ad_pe_ent.ad_part_limit = 30;    // Average
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 30.0f);
		// ad_pe_ent.ad_part_life = 7;    // Long Life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 7.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 4';   // Pages of Book
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 4.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Fly up
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_velrot = 45;   // Velocity rotation - y + random(y)
		Ent (ad_pe_ent).set (&qfields::ad_part_velrot, 45.0f);
		// ad_pe_ent.ad_part_vol = '8 8 0';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(8.0f, 8.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Close range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 4;   // High timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 4.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast (particles)
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.3;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.300000012f);
		// ad_pe_ent.ad_dpp_wait = 0.5;    // Fast timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 0.5f);
		// ad_pe_ent.ad_dpp_rnd = 2;     // Long pause
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 2.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_ELECTRIC) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_ELECTRIC)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
		// ad_pe_ent.ad_part_limit = 100;   // Maximum particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 100.0f);
		// ad_pe_ent.ad_part_life = 1;    // Short Lifetime
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 1.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_vel = '50 0 0';   // Speed of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(50.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_velrand = '0 0 16';  // Vertical wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vol = '8 8 8';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(8.0f, 8.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 0.2;   // Small change on distance timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 0.200000003f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_ELECTRIC;  // directional particle stream
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ELECTRIC));
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 0.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FLAMET) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_ARC_SETTLE_)
	{
		// ad_pe_ent.ad_start_delay = 3 + (random()*8);
		t0 = qbi::random() * 8.0f;
		Ent (ad_pe_ent).set (&qfields::ad_start_delay, 3.0f + t0);
		// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;  // Embers - Red/Yellow
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_part_limit = 8;    // Minimal amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 8.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short Life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 12';   // Top of wood
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Fly up
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_vol = '1 1 0';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// if (ad_pe_ent.ad_pemit_source.ad_wakeup_dist < 1) ad_pe_ent.ad_wakeup_dist = 384;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 384.0f);
			// else ad_pe_ent.ad_wakeup_dist = ad_pe_ent.ad_pemit_source.ad_wakeup_dist;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
			// if (ad_pe_ent.ad_pemit_source.ad_wakeup_timer < 1) ad_pe_ent.ad_wakeup_timer = 8;
		}
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 8.0f);
			// else ad_pe_ent.ad_wakeup_timer = ad_pe_ent.ad_pemit_source.ad_wakeup_timer;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// ad_pe_ent.ad_spawn_base = 0.25;   // Spawn rate base (runs all the time)
		}
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.25f);
		// ad_pe_ent.ad_spawn_rand = 0.25;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.25f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_FLAMET;  // smoke and particles floating up
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FLAMET));
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FLAMES) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_FLAMES)
	{
		// ad_pe_ent.ad_start_delay = 3 + (random()*8);
		t0 = qbi::random() * 8.0f;
		Ent (ad_pe_ent).set (&qfields::ad_start_delay, 3.0f + t0);
		// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;  // Embers - Red/Yellow
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_part_limit = 8;    // Minimal amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 8.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short Life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // Bottom of flame
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Fly up
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_vol = '1 1 0';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// if (ad_pe_ent.ad_pemit_source.ad_wakeup_dist < 1) ad_pe_ent.ad_wakeup_dist = 384;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 384.0f);
			// else ad_pe_ent.ad_wakeup_dist = ad_pe_ent.ad_pemit_source.ad_wakeup_dist;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
			// if (ad_pe_ent.ad_pemit_source.ad_wakeup_timer < 1) ad_pe_ent.ad_wakeup_timer = 6;
		}
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 6.0f);
			// else ad_pe_ent.ad_wakeup_timer = ad_pe_ent.ad_pemit_source.ad_wakeup_timer;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// ad_pe_ent.ad_spawn_base = 0.25;   // Spawn rate base (runs all the time)
		}
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.25f);
		// ad_pe_ent.ad_spawn_rand = 0.25;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.25f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_FLAMES;  // smoke and particles floating up
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FLAMES));
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FLAMEL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_PROP_BREAK_HEALTH_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_TORCH1));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_part_limit = 100;   // Large amount of active particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 100.0f);
		// if (ad_pe_ent.ad_pemit_source.ad_part_life < 1) ad_pe_ent.ad_part_life = 8;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_part_life < 1.0f)
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_life, 8.0f);
			// else ad_pe_ent.ad_part_life = ad_pe_ent.ad_pemit_source.ad_part_life;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_life, E(E(ad_pe_ent)->ad_pemit_source)->ad_part_life);
			// ad_pe_ent.ad_part_ofs = '0 0 0';   // Bottom of flame
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_vel = '0 0 12';   // Fly up
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_vol = '4 4 0';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// if (ad_pe_ent.ad_pemit_source.ad_wakeup_dist < 1) ad_pe_ent.ad_wakeup_dist = 768;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
			// else ad_pe_ent.ad_wakeup_dist = ad_pe_ent.ad_pemit_source.ad_wakeup_dist;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
			// if (ad_pe_ent.ad_pemit_source.ad_wakeup_timer < 1) ad_pe_ent.ad_wakeup_timer = 1;
		}
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
			// else ad_pe_ent.ad_wakeup_timer = ad_pe_ent.ad_pemit_source.ad_wakeup_timer;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// ad_pe_ent.ad_spawn_base = 0.05;   // Frequent (runs all the time)
		}
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_FLAMEL;  // smoke and particles floating up
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_FLAMEL));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SKILL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->MIN_CHARMER_DISTANCE_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_RED));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_RED));
		// ad_pe_ent.ad_part_limit = 35;    // Maximum particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Long life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors(ad_pe_ent.ad_pemit_source.angles);
		QBUILTIN(qb::makevectors, E(E(ad_pe_ent)->ad_pemit_source)->angles);
		// ad_pe_ent.ad_part_vel = v_forward * 10; // Slow speed away from skill column
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, G->v_forward * 10.0f);
		// ad_pe_ent.ad_part_vol = '4 4 4';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(4.0f, 4.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Volume wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Small change on distance timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.200000003f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_SKILLPILLAR; // Directional particle stream
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SKILLPILLAR));
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 0.0f);
		// ad_pe_ent.ad_dpp_vel = normalize(v_forward); // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		Ent (ad_pe_ent).set (&qfields::ad_dpp_vel, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BSKILL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_BSKILL)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
		// ad_pe_ent.ad_part_limit = 35;    // Maximum particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Long life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors(ad_pe_ent.ad_pemit_source.angles);
		QBUILTIN(qb::makevectors, E(E(ad_pe_ent)->ad_pemit_source)->angles);
		// ad_pe_ent.ad_part_vel = v_forward * 10; // Slow speed away from skill column
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, G->v_forward * 10.0f);
		// ad_pe_ent.ad_part_vol = '4 4 4';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(4.0f, 4.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Volume wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Small change on distance timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.200000003f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_BSKILLPILLAR; // Directional particle stream
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BSKILLPILLAR));
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 0.0f);
		// ad_pe_ent.ad_dpp_vel = normalize(v_forward); // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		Ent (ad_pe_ent).set (&qfields::ad_dpp_vel, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_GSKILL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_GSKILL)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
		// ad_pe_ent.ad_part_limit = 35;    // Maximum particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Long life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors(ad_pe_ent.ad_pemit_source.angles);
		QBUILTIN(qb::makevectors, E(E(ad_pe_ent)->ad_pemit_source)->angles);
		// ad_pe_ent.ad_part_vel = v_forward * 10; // Slow speed away from skill column
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, G->v_forward * 10.0f);
		// ad_pe_ent.ad_part_vol = '4 4 4';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(4.0f, 4.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Volume wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Small change on distance timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.200000003f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_GSKILLPILLAR; // Directional particle stream
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_GSKILLPILLAR));
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 0.0f);
		// ad_pe_ent.ad_dpp_vel = normalize(v_forward); // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		Ent (ad_pe_ent).set (&qfields::ad_dpp_vel, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_PSKILL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_PSKILL)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_PURP));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_PURP));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_PURP));
		// ad_pe_ent.ad_part_limit = 35;    // Maximum particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Long life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors(ad_pe_ent.ad_pemit_source.angles);
		QBUILTIN(qb::makevectors, E(E(ad_pe_ent)->ad_pemit_source)->angles);
		// ad_pe_ent.ad_part_vel = v_forward * 10; // Slow speed away from skill column
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, G->v_forward * 10.0f);
		// ad_pe_ent.ad_part_vol = '4 4 4';   // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(4.0f, 4.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Volume wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Small change on distance timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.200000003f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_PSKILLPILLAR; // Directional particle stream
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PSKILLPILLAR));
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 0.0f);
		// ad_pe_ent.ad_dpp_vel = normalize(v_forward); // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		Ent (ad_pe_ent).set (&qfields::ad_dpp_vel, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_ALTAR) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_ALTAR)
	{
		// if (ad_pe_ent.ad_pemit_source.cnt == 1) {
		if (E(E(ad_pe_ent)->ad_pemit_source)->cnt == 1.0f)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_GREY));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_dpp_name = ad_DPP_ALTARGREY; // floating upwards
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ALTARGREY));
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_RED;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_RED));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_RED;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_RED));
			// ad_pe_ent.ad_dpp_name = ad_DPP_ALTARRED;  // floating upwards
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ALTARRED));
			// ad_pe_ent.ad_part_limit = 100;   // Maximum particles
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 100.0f);
		// ad_pe_ent.ad_part_life = 5;    // Long life
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 5.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (ad_CheckZeroVector(ad_pe_ent.ad_pemit_source.ad_part_vel)) ad_pe_ent.ad_part_vel = '0 0 12';
		t0 = qc::ad_CheckZeroVector(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vel) != 0.0f;
		if (QI(t0))
		{
			Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 12.0f));
		}
		// ad_pe_ent.ad_part_velrand = '4 4 12';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 12.0f));
		// ad_pe_ent.ad_part_vol = '64 64 0';  // Volume (X/Y/Z)
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(64.0f, 64.0f, 0.0f));
		// if (ad_pe_ent.ad_pemit_source.t_length > 0)
		if (E(E(ad_pe_ent)->ad_pemit_source)->t_length > 0.0f)
		{
			// ad_pe_ent.ad_part_vol_x = ad_pe_ent.ad_pemit_source.t_length;
			QSETF(ad_pe_ent, fld::ad_part_vol, 462988, E(E(ad_pe_ent)->ad_pemit_source)->t_length);
		}
		// if (ad_pe_ent.ad_pemit_source.t_width > 0)
		if (E(E(ad_pe_ent)->ad_pemit_source)->t_width > 0.0f)
		{
			// ad_pe_ent.ad_part_vol_y = ad_pe_ent.ad_pemit_source.t_width;
			QSETF(ad_pe_ent, fld::ad_part_vol_y, 462996, E(E(ad_pe_ent)->ad_pemit_source)->t_width);
		}
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Close range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 4;   // High timer
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 4.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.100000001f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SMOKE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_TD_FROM_)
	{
		// ad_pe_ent.ad_dpp_only = ad_TRUE;
		Ent (ad_pe_ent).set (&qfields::ad_dpp_only, G->TRUE_);
		// if (ad_pe_ent.ad_pemit_source.ad_exactskin == 0) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEGREY1;
		switch (qcpp_case(E(E(ad_pe_ent)->ad_pemit_source)->ad_exactskin))
		{
		case 0:
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEGREY1));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 1) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEGREY2;
			break;
		case 1:
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEGREY2));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 2) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEWHITE;
			break;
		case 2:
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEWHITE));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 3) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKETOXIC;
			break;
		case 3:
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKETOXIC));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 4) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEGREEN;
			break;
		case 4:
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEGREEN));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 5) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEPURPLE;
			break;
		case 5:
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEPURPLE));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 6) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKERED;
			break;
		case 6:
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKERED));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 7) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEFIRE;
			break;
		case 7:
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_VELSMOKEFIRE));
			break;
		}
		// ad_pe_ent.ad_dpp_rnd = ad_pe_ent.ad_pemit_source.delay;
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, E(E(ad_pe_ent)->ad_pemit_source)->delay);
		// ad_pe_ent.ad_dpp_wait = ad_pe_ent.ad_pemit_source.wait;
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, E(E(ad_pe_ent)->ad_pemit_source)->wait);
		// ad_pe_ent.ad_dpp_vel = ad_pe_ent.ad_pemit_source.movedir * ad_pe_ent.ad_pemit_source.height;
		v0 = E(E(ad_pe_ent)->ad_pemit_source)->movedir;
		v0 = v0 * E(E(ad_pe_ent)->ad_pemit_source)->height;
		Ent (ad_pe_ent).set (&qfields::ad_dpp_vel, v0);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_RESPAWN) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_SHOVE_MINSPEED_)
	{
		// ad_pe_ent.ad_start_delay = 0.1;   // Particle emitter start delay
		Ent (ad_pe_ent).set (&qfields::ad_start_delay, 0.100000001f);
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_YELLOW;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_YELLOW));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 25;    // Variable, depends on spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 25.0f);
		// ad_pe_ent.ad_part_life = 1;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 1.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 1';   // Custom for each item
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 1.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Slowly move upwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_vol = '16 16 0';  // Flat base of model
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(16.0f, 16.0f, 0.0f));
		// if (ad_pe_ent.ad_pemit_source.ad_bbmaxs_x > 0) ad_pe_ent.ad_part_vol_x = ad_pe_ent.ad_pemit_source.ad_bbmaxs_x;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.x > 0.0f)
		{
			QSETF(ad_pe_ent, fld::ad_part_vol, 463112, E(E(ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.x);
		}
		// if (ad_pe_ent.ad_pemit_source.ad_bbmaxs_y > 0) ad_pe_ent.ad_part_vol_y = ad_pe_ent.ad_pemit_source.ad_bbmaxs_y;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.y > 0.0f)
		{
			QSETF(ad_pe_ent, fld::ad_part_vol_y, 463120, E(E(ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.y);
		}
		// ad_pe_ent.ad_part_velrand = '4 4 6';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 6.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_RESPAWN;  // Particles floating up, starts slow
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_RESPAWN));
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		Ent (ad_pe_ent).set (&qfields::ad_dpp_rnd, 0.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_MEGAH) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_MEGAH)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 3.5;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 3.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to the top of the key
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '12 12 4';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(12.0f, 12.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '0 0 8';  // Slight wobble
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(0.0f, 0.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_MEGAH;  // Particles drifting out from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_MEGAH));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_ARMOR) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->BOT_PARRY_NEAR_)
	{
		// if (ad_pe_ent.ad_pemit_source.items & ad_IT_ARMOR1) {
		if ((float)((int)E(E(ad_pe_ent)->ad_pemit_source)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_LGREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_LGREEN));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_LGREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_LGREEN));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
			// ad_pe_ent.ad_dpp_name = ad_DPP_ARMOR1; // Green particles + smoke
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ARMOR1));
			// else if (ad_pe_ent.ad_pemit_source.items & ad_IT_ARMOR2) {
		}
		else if ((float)((int)E(E(ad_pe_ent)->ad_pemit_source)->items & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// if (ad_pe_ent.ad_pemit_source.spawnflags & ad_ARMOR_BLUE) {
			if ((float)((int)E(E(ad_pe_ent)->ad_pemit_source)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
				Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
				// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
				Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
				Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
				// ad_pe_ent.ad_dpp_name = ad_DPP_ARMOR2BLUE;// Blue particles + smoke
				Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ARMOR2BLUE));
				// else {
				// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_YELLOW;
			}
			else
			{
				Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_YELLOW));
				// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_YELLOW;
				Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_YELLOW));
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
				Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
				// ad_pe_ent.ad_dpp_name = ad_DPP_ARMOR2; // Yellow particles + smoke
				Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ARMOR2));
				// else {
				// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_RED;
			}
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_RED));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_RED;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTMED_RED));
			// ad_pe_ent.ad_dpp_name = ad_DPP_ARMOR3; // Red particles + smoke
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_ARMOR3));
			// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 2.75;   // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.75f);
		// ad_pe_ent.ad_part_ofs = '0 0 24';   // Move up to middle of Suit
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 24.0f));
		// ad_pe_ent.ad_part_vel = '6 6 4';   // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(6.0f, 6.0f, 4.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.200000003f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYSILVER) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->TOOCLOSE_CHARMER_DISTANCE_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_BLUE));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYSILVER; // Blue particles from top of key
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYSILVER));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYGOLD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_KEYGOLD)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYGOLD;  // Yellow particles from top of key
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYGOLD));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYRED) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_KEYRED)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_RED));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYRED;  // Red particles from top of key
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYRED));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYGREEN) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_KEYGREEN)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYGREEN;  // Green particles from top of key
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYGREEN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYPURPLE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_HANDGUARD_MAIN_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_PURP));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_PURP));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_PURP));
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYPURPLE; // Purple particles from top of key
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYPURPLE));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYWHITE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_KEYWHITE)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREY));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYWHITE;  // White particles from top of key
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_KEYWHITE));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SIGIL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_SA_BEHIND_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_PURP));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_PURP));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_PURP));
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 1.5;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 1.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center of sigil
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '8 8 16';   // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(8.0f, 8.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_SIGIL;  // Purple particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SIGIL));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BACKPACK) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_BACKPACK)
	{
		// if (ad_pe_ent.ad_pemit_source.ad_exactskin == 1) {
		switch (qcpp_case(E(E(ad_pe_ent)->ad_pemit_source)->ad_exactskin))
		{
		case 1:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREEN));
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKG; // Green
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKG));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 2) {
			break;
		case 2:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKB; // Blue
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKB));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 3) {
			break;
		case 3:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_RED;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_RED));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKR; // Red
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKR));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 4) {
			break;
		case 4:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_GOLD));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKY; // Yellow
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKY));
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 5) {
			break;
		case 5:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKG; // Green
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACKG));
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_GREY;
			break;
		default:
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_GREY));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACK;  // Default Grey/White
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BACKPACK));
			// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
			break;
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 12';   // Middle of pack
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SUIT) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->MAX_CHARMER_DISTANCE_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 2.75;   // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.75f);
		// ad_pe_ent.ad_part_ofs = '0 0 28';   // Move up to belt of Suit (chest=32)
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 28.0f));
		// ad_pe_ent.ad_part_vel = '8 8 3';   // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(8.0f, 8.0f, 3.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_SUIT;   // Green/Yellow particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SUIT));
		// ad_pe_ent.ad_dpp_wait = 0.5;    // Slow timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 0.5f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_PENT) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_PENT)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_RED));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 2.5;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center of Pent
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '12 12 12';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(12.0f, 12.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_PENT;   // Red/Gold particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PENT));
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SRING) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_SRING)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_YELLOW;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_YELLOW));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 35;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 6';   // Move up to the top of the amulet
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 6.0f));
		// ad_pe_ent.ad_part_vel = '8 8 3';   // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(8.0f, 8.0f, 3.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 -12'; // Move downwards
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, -12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_SRING;  // White/Gold particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SRING));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_QUAD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_QUAD)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 1.5;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 1.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center of quad
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '10 10 16';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(10.0f, 10.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_QUAD;   // Blue/White particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_QUAD));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_TOMEOFP) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_YELLOW;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_YELLOW));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Lower part of book
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 -4';  // Move downward
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, -4.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.05;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0500000007f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_TOMEOFP;  // Yellow particles
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TOMEOFP));
		// ad_pe_ent.ad_dpp_wait = 0.5;    // Slow timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 0.5f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SHARP) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->QVR_CFX_INTO_GUN_)
	{
		// if (ad_pe_ent.ad_pemit_source.ad_exactskin == 1) {
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_exactskin == 1.0f)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREEN));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_GREEN));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_YELLOW));
			// ad_pe_ent.ad_dpp_name = ad_DPP_SHARPG; // Green particles from center
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SHARPG));
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_PURP;
		}
		else
		{
			Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_PURP));
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_PURP;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_PURP));
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
			Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
			// ad_pe_ent.ad_dpp_name = ad_DPP_SHARP; // Purple particles from center
			Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_SHARP));
			// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		}
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 1.5;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 1.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '10 10 16';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(10.0f, 10.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_PIERCE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_THROW_MISSILE_SPEED_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_PURP));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_PURP;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_PURP));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 1.5;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 1.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '8 8 4';   // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(8.0f, 8.0f, 4.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_PIERCE;  // Purple particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_PIERCE));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_LAVASHIELD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_WALLTORCH_KNOCK_SPEED_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_RED));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 3;    // Medium life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 3.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to middle of shield
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Slight wobble as moving up
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_vol = '8 8 16';   // Tall volume
		Ent (ad_pe_ent).set (&qfields::ad_part_vol, glm::vec3(8.0f, 8.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Volume
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_LAVASHIELD; // Particles drifting out from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_LAVASHIELD));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_AIRTANK) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_DEF_JUMPHEIGHT)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_BLUE));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 2.75;   // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.75f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to mouth piece
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '8 8 3';   // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(8.0f, 8.0f, 3.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_AIRTANK;  // Blue/White particles raising up
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_AIRTANK));
		// ad_pe_ent.ad_dpp_wait = 0.5;    // Slow timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 0.5f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BLASTBELT) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_BLASTBELT)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_BLUE));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 2.5;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 8';   // Move up to center of Belt
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 8.0f));
		// ad_pe_ent.ad_part_vel = '12 12 12';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(12.0f, 12.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_BLASTBELT; // Blue/Silver particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BLASTBELT));
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BLASTBELT2) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_BLASTBELT2)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_GREY));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTMED_RED));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 75.0f);
		// ad_pe_ent.ad_part_life = 2.5;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 8';   // Move up to center of Belt
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 8.0f));
		// ad_pe_ent.ad_part_vel = '12 12 12';  // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(12.0f, 12.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_BLASTBELT2; // Red/Yellow particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_BLASTBELT2));
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		Ent (ad_pe_ent).set (&qfields::ad_dpp_wait, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_JUMPBOOTS) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_JUMPBOOTS)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_YELLOW;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTSML_YELLOW));
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		Ent (ad_pe_ent).set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_GOLD));
		// ad_pe_ent.ad_part_limit = 35;    // High Amount of particles
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		Ent (ad_pe_ent).set (&qfields::ad_part_life, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 6';   // Move up to the top of the boots
		Ent (ad_pe_ent).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 6.0f));
		// ad_pe_ent.ad_part_vel = '8 8 3';   // Speed of particles outwards
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(8.0f, 8.0f, 3.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 -12'; // Move downwards
		Ent (ad_pe_ent).set (&qfields::ad_part_velbase, glm::vec3(0.0f, 0.0f, -12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		Ent (ad_pe_ent).set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_JBOOTS;  // White/Gold particles from center
		Ent (ad_pe_ent).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_JBOOTS));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_WEATHER) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->AID_LAVA_NAILS_)
	{
		// ad_pe_ent.ad_part_limit = ad_pe_ent.ad_pemit_source.count;
		Ent (ad_pe_ent).set (&qfields::ad_part_limit, E(E(ad_pe_ent)->ad_pemit_source)->count);
		// ad_pe_ent.ad_part_vel = '0 0 0';
		Ent (ad_pe_ent).set (&qfields::ad_part_vel, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_vel_z = ad_pe_ent.ad_pemit_source.speed;
		QSETF(ad_pe_ent, fld::ad_part_vel_z, 463962, E(E(ad_pe_ent)->ad_pemit_source)->speed);
		// ad_pe_ent.ad_part_velrand = ad_pe_ent.ad_pemit_source.v_angle;
		v0 = E(E(ad_pe_ent)->ad_pemit_source)->v_angle;
		Ent (ad_pe_ent).set (&qfields::ad_part_velrand, v0);
		// ad_pe_ent.ad_wakeup_dist = ad_pe_ent.ad_pemit_source.ad_wakeup_dist;
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_dist, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
		// ad_pe_ent.ad_wakeup_timer = ad_pe_ent.ad_pemit_source.ad_wakeup_timer;
		Ent (ad_pe_ent).set (&qfields::ad_wakeup_timer, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Default timer
		Ent (ad_pe_ent).set (&qfields::ad_spawn_base, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // No spawn rate randomness
		Ent (ad_pe_ent).set (&qfields::ad_spawn_rand, 0.0f);
		// else {
		// dprint("\b[PEMITTER]\b Style no ("); dprint(ftos(ad_pe_ent.ad_part_style));
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67522, ".......... Style no ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_pe_ent)->ad_part_style));
		// dprint(") not valid!\n");
		QBUILTIN(qb::dprint, QSTR(67523, ") not valid!\n"));
		// ad_pe_ent.ad_part_style = ad_PARTICLE_STYLE_EMPTY; // empty definition
		Ent (ad_pe_ent).set (&qfields::ad_part_style, 0.0f);
		// ad_spawn_marker(ad_pe_ent.origin, ad_SPNMARK_YELLOW);// Visual problem
		qc::ad_spawn_marker(E(ad_pe_ent)->origin, G->cVR_OffHand);
		// return ad_pe_ent.ad_part_style;
	}
	return E(ad_pe_ent)->ad_part_style;
}

// ad/ad_part_emitter.qc:1025
void ad_misc_particle_off (int ad_pe_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_off, 3);
	// if (ad_pe_ent.ad_classtype != ad_CT_PARTICLEEMIT) return;
	if (E(ad_pe_ent)->ad_classtype != G->ad_CT_PARTICLEEMIT)
	{
		return;
	}
	// if (ad_pe_ent.state == ad_STATE_OFF) return;
	if (E(ad_pe_ent)->state == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (ad_pe_ent.state == ad_STATE_SETUP) {
	if (E(ad_pe_ent)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// ad_pe_ent.spawnflags = ad_PARTICLE_START_OFF;
		Ent (ad_pe_ent).set (&qfields::spawnflags, G->TRUE_);
		// return;
		return;
	}
	// ad_pe_ent.state = ad_STATE_OFF;
	Ent (ad_pe_ent).set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_pe_ent.ad_estate = ad_ESTATE_OFF;
	Ent (ad_pe_ent).set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FCIRCLE) {
	if (E(ad_pe_ent)->ad_part_style == G->VR_MELEE_JUMP_)
	{
		// ad_particle_ring(ad_pe_ent.origin, '0 0 4', '4 4 16', ad_pe_ent.ad_part_vol_x+8, ad_pe_ent.ad_part_limit, ad_pe_ent.ad_part_life, 4 );
		qc::ad_particle_ring(E(ad_pe_ent)->origin, glm::vec3(0.0f, 0.0f, 4.0f), glm::vec3(4.0f, 4.0f, 16.0f), E(ad_pe_ent)->ad_part_vol.x + 8.0f, E(ad_pe_ent)->ad_part_limit, E(ad_pe_ent)->ad_part_life, 4.0f);
		// ad_particle_ring(ad_pe_ent.origin, '0 0 4', '0 0 12', ad_pe_ent.ad_part_vol_x-4, ad_pe_ent.ad_part_limit, ad_pe_ent.ad_part_life, 1 );
		qc::ad_particle_ring(E(ad_pe_ent)->origin, glm::vec3(0.0f, 0.0f, 4.0f), glm::vec3(0.0f, 0.0f, 12.0f), E(ad_pe_ent)->ad_part_vol.x + -4.0f, E(ad_pe_ent)->ad_part_limit, E(ad_pe_ent)->ad_part_life, 1.0f);
	}
	// };
}

// ad/ad_part_emitter.qc:1046
void ad_misc_particle_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_use, 2);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		return;
	}
	// if (self.state == ad_STATE_SETUP) {
	if (self->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.spawnflags & ad_PARTICLE_START_ON) self.spawnflags = ad_PARTICLE_START_OFF;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			self.set (&qfields::spawnflags, G->TRUE_);
			// return;
			return;
		}
		// else self.spawnflags = ad_PARTICLE_START_ON;
		self.set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
		// return;
		return;
	}
	// if (self.ad_part_style == ad_PARTICLE_STYLE_EMPTY) return;
	if (self->ad_part_style == G->cVR_OffHand)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		self.set (&qfields::state, G->TRUE_);
		// self.ad_estate = ad_ESTATE_ON;
		self.set (&qfields::ad_estate, G->TRUE_);
		// if ((ad_ext_dppart || self.ad_dpp_only) && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE
		t0 = G->ad_ext_dppart || self->ad_dpp_only;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
			t1 = F(OFS_RETURN) == G->cVR_OffHand;
		}
		t0 = t0 && t1;
		// && world.ad_sprite_particles == ad_FALSE) {
		if (QI(t0))
		{
			t1 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// if (self.ad_part_style == ad_PARTICLE_STYLE_FCIRCLE) ad_emitdpp_fcircle();
			if (self->ad_part_style == G->VR_MELEE_JUMP_)
			{
				qc::ad_emitdpp_fcircle();
				// else if (self.ad_part_style == ad_PARTICLE_STYLE_WEATHER) {
				goto s464109;
			}
			if (self->ad_part_style == G->AID_LAVA_NAILS_)
			{
				// if (!ad_ext_dpsnow || !ad_ext_dprain) return;
				if ((!G->ad_ext_dpsnow) || (!G->ad_ext_dprain))
				{
					return;
				}
				// ad_emitepp_weather();
				qc::ad_emitepp_weather();
				// else ad_emitdpp_particle();
				goto s464109;
			}
			qc::ad_emitdpp_particle();
			// else {
			goto s464109;
		}
		// if (self.ad_part_style == ad_PARTICLE_STYLE_WEATHER) return;
		if (self->ad_part_style == G->AID_LAVA_NAILS_)
		{
			return;
		}
		// else ad_emit_particle();
		qc::ad_emit_particle();
		// };
		return;
	}
	// ad_spawn_arrow(self.origin,'-90 0 0',0);
	qc::ad_spawn_arrow(self->origin, glm::vec3(-90.0f, 0.0f, 0.0f), 0.0f);
	// ad_misc_particle_off(self);
	qc::ad_misc_particle_off(G->self.ofs ());
	// };
s464109:
}

// ad/ad_part_emitter.qc:1091
void ad_misc_particle_on (int ad_pe_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_on, 3);
	// if (ad_pe_ent.ad_classtype != ad_CT_PARTICLEEMIT) return;
	if (E(ad_pe_ent)->ad_classtype != G->ad_CT_PARTICLEEMIT)
	{
		return;
	}
	// if (ad_pe_ent.state == ad_STATE_ON) return;
	if (E(ad_pe_ent)->state == G->TRUE_)
	{
		return;
	}
	// if (ad_pe_ent.state == ad_STATE_SETUP) {
	if (E(ad_pe_ent)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// ad_pe_ent.spawnflags = ad_PARTICLE_START_ON;
		Ent (ad_pe_ent).set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
		// return;
		return;
	}
	// ad_pe_ent.state = ad_STATE_OFF;
	Ent (ad_pe_ent).set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_pe_ent.think = ad_misc_particle_use;
	Ent (ad_pe_ent).set (&qfields::think, G->ad_misc_particle_use);
	// ad_pe_ent.nextthink = time + ad_TIME_MINTICK;
	Ent (ad_pe_ent).set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// };
}

// ad/ad_part_emitter.qc:1108
void ad_misc_particle_update (int ad_pe_ent, float ad_partemit_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_update, 3);
	// if (ad_pe_ent.ad_classtype != ad_CT_PARTICLEEMIT) return;
	if (E(ad_pe_ent)->ad_classtype != G->ad_CT_PARTICLEEMIT)
	{
		return;
	}
	// if (ad_pe_ent.state == ad_STATE_SETUP) return;
	if (E(ad_pe_ent)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return;
	}
	// if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_EMPTY) return;
	if (E(ad_pe_ent)->ad_part_style == G->cVR_OffHand)
	{
		return;
	}
	// ad_pe_ent.ad_part_style = ad_partemit_style;
	Ent (ad_pe_ent).set (&qfields::ad_part_style, ad_partemit_style);
	// if (ad_misc_particle_style(ad_pe_ent) == ad_FALSE)
	F(OFS_RETURN) = qc::ad_misc_particle_style(ad_pe_ent);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// dprint("\b[MISC_PARTICLE]\b Error updating emitter!");
		QBUILTIN(qb::dprint, QSTR(67527, "............... Error updating emitter!"));
	}
	// };
}

// ad/ad_part_emitter.qc:1120
void ad_misc_particle_switch_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_switch_on, 2);
	// void() ad_misc_particle_switch_on = { ad_misc_particle_on(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_CALL(464154, 1, qct::ad_misc_particle_on);
}

// ad/ad_part_emitter.qc:1121
void ad_misc_particle_switch_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_switch_off, 2);
	// void() ad_misc_particle_switch_off = { ad_misc_particle_off(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_CALL(464157, 1, qct::ad_misc_particle_off);
}

// ad/ad_part_emitter.qc:1122
void ad_misc_particle_switch_disable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_switch_disable, 3);
	const Ent self = game::self ();
	// void() ad_misc_particle_switch_disable = { self.state = ad_STATE_OFF; };
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
}

// ad/ad_part_emitter.qc:1126
void ad_misc_particle_finishsetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_finishsetup, 3);
	const Ent self = game::self ();
	// if (self.ad_part_style != ad_PARTICLE_STYLE_EMPTY) {
	if (self->ad_part_style != G->cVR_OffHand)
	{
		// self.ad_circular_angle = 0;  // Starting circular angle
		self.set (&qfields::ad_circular_angle, 0.0f);
		// self.state = ad_STATE_OFF;   // Initial state
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
		// self.ad_estate = ad_ESTATE_OFF;
		self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		// if (self.targetname != "") self.use = ad_entity_state_use;
		if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
		{
			self.set (&qfields::use, G->ad_entity_state_use);
			// else self.use = ad_misc_particle_use;
		}
		else
		{
			self.set (&qfields::use, G->ad_misc_particle_use);
			// self.ad_estate_on = ad_misc_particle_switch_on;
		}
		self.set (&qfields::ad_estate_on, G->ad_misc_particle_switch_on);
		// self.ad_estate_off = ad_misc_particle_switch_off;
		self.set (&qfields::ad_estate_off, G->ad_misc_particle_switch_off);
		// self.ad_estate_disable = ad_misc_particle_switch_disable;
		self.set (&qfields::ad_estate_disable, G->ad_misc_particle_switch_disable);
		// self.ad_estate_use = ad_misc_particle_use;
		self.set (&qfields::ad_estate_use, G->ad_misc_particle_use);
		// if (self.spawnflags & ad_PARTICLE_START_ON) ad_misc_particle_use();
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::ad_misc_particle_use();
		}
		// };
	}
}

// ad/ad_part_emitter.qc:1149
void ad_misc_particle_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_delay, 3);
	const Ent self = game::self ();
	int t0;
	// if (self.target != "") self.ad_pemit_target = find(world, targetname, self.target);
	if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
	{
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::ad_pemit_target, Ent (I(OFS_RETURN)));
	}
	// if (!self.ad_pemit_target) self.target = "";
	if (!self->ad_pemit_target)
	{
		self.set (&qfields::target, game::Str (QSTR(53425, "")));
	}
	// if (!self.ad_start_delay) self.ad_start_delay = 1 + (random()*2);
	if (!QI(self->ad_start_delay))
	{
		t0 = QI(qbi::random() * 2.0f);
		self.set (&qfields::ad_start_delay, 1.0f + QF(t0));
	}
	// self.nextthink = time + self.ad_start_delay;
	self.set (&qfields::nextthink, G->time + self->ad_start_delay);
	// self.think = ad_misc_particle_finishsetup;
	self.set (&qfields::think, G->ad_misc_particle_finishsetup);
	// };
}

// ad/ad_part_emitter.qc:1160
void ad_misc_particletemplate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particletemplate, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_PARTICLETEMP;
	self.set (&qfields::ad_classtype, G->VR_BAT_MIN_SPEED_);
	// if (self.ad_spr_name1 != "") precache_model(self.ad_spr_name1);
	if (QI(QCPP_SNE(self->ad_spr_name1, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_model, self->ad_spr_name1.bits ());
	}
	// if (self.ad_spr_name2 != "") precache_model(self.ad_spr_name2);
	if (QI(QCPP_SNE(self->ad_spr_name2, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_model, self->ad_spr_name2.bits ());
	}
	// if (self.ad_spr_name3 != "") precache_model(self.ad_spr_name3);
	if (QI(QCPP_SNE(self->ad_spr_name3, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_model, self->ad_spr_name3.bits ());
	}
	// };
}

// ad/ad_part_emitter.qc:1170
void ad_misc_particle_copytemplate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_copytemplate, 4);
	const Ent self = game::self ();
	int ad_fdest;
	glm::vec3 v0;
	// ad_fdest = find (world, targetname, self.ad_target2);
	ad_fdest = QBUILTINI(qb::find, G->world, fld::targetname, self->ad_target2.bits ());
	// while(ad_fdest) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_fdest) break;
		// if (ad_fdest.ad_classtype == ad_CT_PARTICLETEMP) {
		if (E(ad_fdest)->ad_classtype == G->VR_BAT_MIN_SPEED_)
		{
			// self.owner = ad_fdest;
			self.set (&qfields::owner, Ent (ad_fdest));
			// ad_fdest = world;
			ad_fdest = G->world.ofs ();
			// else ad_fdest = find(ad_fdest, targetname, self.ad_target2);
			continue;
		}
		ad_fdest = QBUILTINI(qb::find, ad_fdest, fld::targetname, self->ad_target2.bits ());
	}
	// }
	// if (!self.owner) {
	if (!self->owner)
	{
		// dprint("\b[MISC_PARTICLE]\b Missing target template!\n");
		QBUILTIN(qb::dprint, QSTR(67528, "............... Missing target template!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// self.ad_part_style = ad_PARTICLE_STYLE_CUSTOM;
	self.set (&qfields::ad_part_style, G->TRUE_);
	// if (self.owner.ad_spr_name1) self.ad_spr_name1 = self.owner.ad_spr_name1;
	if (E(self->owner)->ad_spr_name1.id ())
	{
		self.set (&qfields::ad_spr_name1, E(self->owner)->ad_spr_name1);
		// else self.ad_spr_name1 = ad_PART_DOTMED_BLUE;
	}
	else
	{
		self.set (&qfields::ad_spr_name1, game::Str (G->ad_PART_DOTMED_BLUE));
		// if (self.owner.ad_spr_name2) self.ad_spr_name2 = self.owner.ad_spr_name2;
	}
	if (E(self->owner)->ad_spr_name2.id ())
	{
		self.set (&qfields::ad_spr_name2, E(self->owner)->ad_spr_name2);
		// else self.ad_spr_name2 = ad_PART_DOTSML_WHITE;
	}
	else
	{
		self.set (&qfields::ad_spr_name2, game::Str (G->ad_PART_DOTSML_WHITE));
		// if (self.owner.ad_spr_name3) self.ad_spr_name3 = self.owner.ad_spr_name3;
	}
	if (E(self->owner)->ad_spr_name3.id ())
	{
		self.set (&qfields::ad_spr_name3, E(self->owner)->ad_spr_name3);
		// else self.ad_spr_name3 = ad_PART_DOTSML_BLUE;
	}
	else
	{
		self.set (&qfields::ad_spr_name3, game::Str (G->ad_PART_DOTSML_BLUE));
		// if (self.owner.ad_part_movetype) self.ad_part_movetype = self.owner.ad_part_movetype;
	}
	if (E(self->owner)->ad_part_movetype != 0.0f)
	{
		self.set (&qfields::ad_part_movetype, E(self->owner)->ad_part_movetype);
		// else self.ad_part_movetype = ad_MOVETYPE_NOCLIP;
	}
	else
	{
		self.set (&qfields::ad_part_movetype, G->FL_CLIENT_);
		// if (self.owner.ad_part_limit) self.ad_part_limit = self.owner.ad_part_limit;
	}
	if (E(self->owner)->ad_part_limit != 0.0f)
	{
		self.set (&qfields::ad_part_limit, E(self->owner)->ad_part_limit);
		// else self.ad_part_limit = 25;
	}
	else
	{
		self.set (&qfields::ad_part_limit, 25.0f);
		// if (self.owner.ad_part_life) self.ad_part_life = self.owner.ad_part_life;
	}
	if (E(self->owner)->ad_part_life != 0.0f)
	{
		self.set (&qfields::ad_part_life, E(self->owner)->ad_part_life);
		// else self.ad_part_life = 1;
	}
	else
	{
		self.set (&qfields::ad_part_life, 1.0f);
		// if (self.owner.ad_part_ofs) self.ad_part_ofs = self.owner.ad_part_ofs;
	}
	if (!qvnot(E(self->owner)->ad_part_ofs))
	{
		v0 = E(self->owner)->ad_part_ofs;
		self.set (&qfields::ad_part_ofs, v0);
		// else self.ad_part_ofs = '0 0 0';
	}
	else
	{
		self.set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (self.owner.ad_part_veltype) self.ad_part_veltype = self.owner.ad_part_veltype;
	}
	if (E(self->owner)->ad_part_veltype != 0.0f)
	{
		self.set (&qfields::ad_part_veltype, E(self->owner)->ad_part_veltype);
		// else self.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER;
	}
	else
	{
		self.set (&qfields::ad_part_veltype, G->AID_LAVA_NAILS_);
		// if (self.owner.ad_part_vel) self.ad_part_vel = self.owner.ad_part_vel;
	}
	if (!qvnot(E(self->owner)->ad_part_vel))
	{
		v0 = E(self->owner)->ad_part_vel;
		self.set (&qfields::ad_part_vel, v0);
	}
	// if (self.owner.ad_part_velbase) self.ad_part_velbase = self.owner.ad_part_velbase;
	if (!qvnot(E(self->owner)->ad_part_velbase))
	{
		v0 = E(self->owner)->ad_part_velbase;
		self.set (&qfields::ad_part_velbase, v0);
	}
	// if (self.owner.ad_part_velrand) self.ad_part_velrand = self.owner.ad_part_velrand;
	if (!qvnot(E(self->owner)->ad_part_velrand))
	{
		v0 = E(self->owner)->ad_part_velrand;
		self.set (&qfields::ad_part_velrand, v0);
	}
	// if (self.owner.ad_part_velrot) self.ad_part_velrot = self.owner.ad_part_velrot;
	if (E(self->owner)->ad_part_velrot != 0.0f)
	{
		self.set (&qfields::ad_part_velrot, E(self->owner)->ad_part_velrot);
	}
	// if (self.owner.ad_part_vol) self.ad_part_vol = self.owner.ad_part_vol;
	if (!qvnot(E(self->owner)->ad_part_vol))
	{
		v0 = E(self->owner)->ad_part_vol;
		self.set (&qfields::ad_part_vol, v0);
	}
	// if (self.owner.ad_wakeup_dist) self.ad_wakeup_dist = self.owner.ad_wakeup_dist;
	if (E(self->owner)->ad_wakeup_dist != 0.0f)
	{
		self.set (&qfields::ad_wakeup_dist, E(self->owner)->ad_wakeup_dist);
		// else self.ad_wakeup_dist = 1024;
	}
	else
	{
		self.set (&qfields::ad_wakeup_dist, 1024.0f);
		// if (self.owner.ad_wakeup_timer) self.ad_wakeup_timer = self.owner.ad_wakeup_timer;
	}
	if (E(self->owner)->ad_wakeup_timer != 0.0f)
	{
		self.set (&qfields::ad_wakeup_timer, E(self->owner)->ad_wakeup_timer);
		// else self.ad_wakeup_timer = 1;
	}
	else
	{
		self.set (&qfields::ad_wakeup_timer, 1.0f);
		// if (self.ad_wakeup_timer < ad_TIME_MINTICK) self.ad_wakeup_timer = ad_TIME_MINTICK;
	}
	if (self->ad_wakeup_timer < G->ad_FADEMODEL_TIME)
	{
		self.set (&qfields::ad_wakeup_timer, G->ad_FADEMODEL_TIME);
	}
	// if (self.owner.ad_spawn_base) self.ad_spawn_base = self.owner.ad_spawn_base;
	if (E(self->owner)->ad_spawn_base != 0.0f)
	{
		self.set (&qfields::ad_spawn_base, E(self->owner)->ad_spawn_base);
		// else self.ad_spawn_base = 0.1;
	}
	else
	{
		self.set (&qfields::ad_spawn_base, 0.100000001f);
		// if (self.ad_spawn_base < ad_TIME_MINTICK) self.ad_spawn_base = ad_TIME_MINTICK;
	}
	if (self->ad_spawn_base < G->ad_FADEMODEL_TIME)
	{
		self.set (&qfields::ad_spawn_base, G->ad_FADEMODEL_TIME);
	}
	// if (self.owner.ad_spawn_rand) self.ad_spawn_rand = self.owner.ad_spawn_rand;
	if (E(self->owner)->ad_spawn_rand != 0.0f)
	{
		self.set (&qfields::ad_spawn_rand, E(self->owner)->ad_spawn_rand);
		// else self.ad_spawn_rand = 0;
	}
	else
	{
		self.set (&qfields::ad_spawn_rand, 0.0f);
		// if (self.owner.ad_dpp_name) self.ad_dpp_name = self.owner.ad_dpp_name;
	}
	if (E(self->owner)->ad_dpp_name.id ())
	{
		self.set (&qfields::ad_dpp_name, E(self->owner)->ad_dpp_name);
		// else self.ad_dpp_name = "";
	}
	else
	{
		self.set (&qfields::ad_dpp_name, game::Str (QSTR(53425, "")));
		// if (self.owner.ad_dpp_wait) self.ad_dpp_wait = self.owner.ad_dpp_wait;
	}
	if (E(self->owner)->ad_dpp_wait != 0.0f)
	{
		self.set (&qfields::ad_dpp_wait, E(self->owner)->ad_dpp_wait);
		// else self.ad_dpp_wait = 0.1;
	}
	else
	{
		self.set (&qfields::ad_dpp_wait, 0.100000001f);
		// if (self.ad_dpp_wait < ad_TIME_MINTICK) self.ad_dpp_wait = ad_TIME_MINTICK;
	}
	if (self->ad_dpp_wait < G->ad_FADEMODEL_TIME)
	{
		self.set (&qfields::ad_dpp_wait, G->ad_FADEMODEL_TIME);
	}
	// if (self.owner.ad_dpp_rnd) self.ad_dpp_rnd = self.owner.ad_dpp_rnd;
	if (E(self->owner)->ad_dpp_rnd != 0.0f)
	{
		self.set (&qfields::ad_dpp_rnd, E(self->owner)->ad_dpp_rnd);
		// else self.ad_dpp_rnd = 0;
	}
	else
	{
		self.set (&qfields::ad_dpp_rnd, 0.0f);
		// if (self.owner.ad_dpp_vel) self.ad_dpp_vel = self.owner.ad_dpp_vel;
	}
	if (!qvnot(E(self->owner)->ad_dpp_vel))
	{
		v0 = E(self->owner)->ad_dpp_vel;
		self.set (&qfields::ad_dpp_vel, v0);
		// else self.ad_dpp_vel = '0 0 0';
	}
	else
	{
		self.set (&qfields::ad_dpp_vel, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_misc_particle_delay();
	}
	qc::ad_misc_particle_delay();
	// };
}

// ad/ad_part_emitter.qc:1248
void ad_misc_particle_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_setup, 2);
	// if (ad_misc_particle_style(self) != ad_PARTICLE_STYLE_EMPTY)
	F(OFS_RETURN) = qc::ad_misc_particle_style(G->self.ofs ());
	if (F(OFS_RETURN) != G->cVR_OffHand)
	{
		// ad_misc_particle_delay();
		qc::ad_misc_particle_delay();
	}
	// };
}

// ad/ad_part_emitter.qc:1262
int ad_spawn_pemitter (int ad_pe_source, int ad_pe_target, float ad_pe_style, float ad_pe_spawnf)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spawn_pemitter, 1);
	int ad_new_pe, t0;
	// ad_new_pe = spawn();
	ad_new_pe = QBUILTINI(qb::spawn);
	// ad_new_pe.ad_classtype = ad_CT_PARTICLEEMIT;
	Ent (ad_new_pe).set (&qfields::ad_classtype, G->ad_CT_PARTICLEEMIT);
	// ad_new_pe.state = ad_STATE_SETUP;
	Ent (ad_new_pe).set (&qfields::state, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_new_pe.ad_pemit_source = ad_pe_source;
	Ent (ad_new_pe).set (&qfields::ad_pemit_source, Ent (ad_pe_source));
	// if (ad_pe_source != ad_pe_target) ad_new_pe.ad_pemit_target = ad_pe_target;
	if (ad_pe_source != ad_pe_target)
	{
		Ent (ad_new_pe).set (&qfields::ad_pemit_target, Ent (ad_pe_target));
	}
	// ad_gen_unique_no(ad_pe_source);
	qc::ad_gen_unique_no(ad_pe_source);
	// ad_new_pe.ad_entno_unique = ad_pe_source.ad_entno_unique;
	Ent (ad_new_pe).set (&qfields::ad_entno_unique, E(ad_pe_source)->ad_entno_unique);
	// if (ad_pe_source.ad_bsporigin) ad_new_pe.origin = ad_bmodel_origin(ad_pe_source);
	if (E(ad_pe_source)->ad_bsporigin != 0.0f)
	{
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(ad_pe_source));
		Ent (ad_new_pe).set (&qfields::origin, QV(OFS_RETURN));
		// else ad_new_pe.origin = ad_pe_source.origin;
	}
	else
	{
		Ent (ad_new_pe).set (&qfields::origin, E(ad_pe_source)->origin);
		// if (ad_pe_source.ad_part_static == ad_TRUE) {
	}
	if (E(ad_pe_source)->ad_part_static == G->TRUE_)
	{
		// ad_new_pe.ad_part_static = ad_pe_source.ad_part_static;
		Ent (ad_new_pe).set (&qfields::ad_part_static, E(ad_pe_source)->ad_part_static);
		// ad_new_pe.ad_pemit_source = ad_new_pe;
		Ent (ad_new_pe).set (&qfields::ad_pemit_source, Ent (ad_new_pe));
		// ad_new_pe.ad_pemit_target = world;
		Ent (ad_new_pe).set (&qfields::ad_pemit_target, G->world);
	}
	// setorigin(ad_new_pe, ad_new_pe.origin);
	QBUILTIN(qb::setorigin, ad_new_pe, E(ad_new_pe)->origin);
	// ad_new_pe.ad_part_style = ad_pe_style;  // must use global defs
	Ent (ad_new_pe).set (&qfields::ad_part_style, ad_pe_style);
	// ad_new_pe.spawnflags = ad_pe_spawnf;  // spawnflags are parameters
	Ent (ad_new_pe).set (&qfields::spawnflags, ad_pe_spawnf);
	// ad_new_pe.angles = ad_pe_source.angles; // Copy over any angle params
	Ent (ad_new_pe).set (&qfields::angles, E(ad_pe_source)->angles);
	// ad_new_pe.think = ad_misc_particle_setup;
	Ent (ad_new_pe).set (&qfields::think, G->ad_misc_particle_setup);
	// ad_new_pe.nextthink = time + 0.1 + random();
	t0 = QI(G->time + 0.100000001f);
	t0 = QI(QF(t0) + qbi::random());
	Ent (ad_new_pe).set (&qfields::nextthink, QF(t0));
	// return ad_new_pe;
	return ad_new_pe;
}

// ad/ad_part_emitter.qc:1304
void ad_misc_particle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle, 4);
	const Ent self = game::self ();
	float t0;
	// if (self.spawnflags & ad_ENT_STARTOFF) self.spawnflags = ad_PARTICLE_START_OFF;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::spawnflags, G->TRUE_);
		// else self.spawnflags = ad_PARTICLE_START_ON;
	}
	else
	{
		self.set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
		// self.ad_classtype = ad_CT_PARTICLEEMIT;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_PARTICLEEMIT);
	// self.ad_pemit_source = self;
	self.set (&qfields::ad_pemit_source, G->self);
	// ad_gen_unique_no(self);
	qc::ad_gen_unique_no(G->self.ofs ());
	// self.state = ad_STATE_SETUP;
	self.set (&qfields::state, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// if (self.targetname != "") self.use = ad_misc_particle_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_misc_particle_use);
	}
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(self->ad_target2, QSTR(53425, ""))))
	{
		// self.nextthink = time + 0.1 + random();
		t0 = G->time + 0.100000001f;
		t0 = t0 + qbi::random();
		self.set (&qfields::nextthink, t0);
		// self.think = ad_misc_particle_copytemplate;
		self.set (&qfields::think, G->ad_misc_particle_copytemplate);
		// return;
		return;
	}
	// if (self.message == "ARMOR1") { self.ad_part_style = ad_PARTICLE_STYLE_ARMOR; self.items = ad_IT_ARMOR1; }
	if (QCPP_SEQ(self->message, QSTR(67529, "ARMOR1")))
	{
		self.set (&qfields::ad_part_style, G->BOT_PARRY_NEAR_);
		self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		// else if (self.message == "ARMOR2") { self.ad_part_style = ad_PARTICLE_STYLE_ARMOR; self.items = ad_IT_ARMOR2; }
	}
	else if (QCPP_SEQ(self->message, QSTR(67530, "ARMOR2")))
	{
		self.set (&qfields::ad_part_style, G->BOT_PARRY_NEAR_);
		self.set (&qfields::items, G->QVR_VRBITS0_HANDSTRACKED_);
		// else if (self.message == "ARMOR3") { self.ad_part_style = ad_PARTICLE_STYLE_ARMOR; self.items = ad_IT_ARMOR3; }
	}
	else if (QCPP_SEQ(self->message, QSTR(67531, "ARMOR3")))
	{
		self.set (&qfields::ad_part_style, G->BOT_PARRY_NEAR_);
		self.set (&qfields::items, G->FL_FORCEGRABBABLE_);
		// else if (self.message == "BOOK") self.ad_part_style = ad_PARTICLE_STYLE_BOOK;
	}
	else if (QCPP_SEQ(self->message, QSTR(67532, "BOOK")))
	{
		self.set (&qfields::ad_part_style, G->MG3_BASE_HEALTH_);
		// else if (self.message == "ELECTRIC") self.ad_part_style = ad_PARTICLE_STYLE_ELECTRIC;
	}
	else if (QCPP_SEQ(self->message, QSTR(67533, "ELECTRIC")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_ELECTRIC);
		// else if (self.message == "FCIRCLE") self.ad_part_style = ad_PARTICLE_STYLE_FCIRCLE;
	}
	else if (QCPP_SEQ(self->message, QSTR(67534, "FCIRCLE")))
	{
		self.set (&qfields::ad_part_style, G->VR_MELEE_JUMP_);
		// else if (self.message == "FLAMES") self.ad_part_style = ad_PARTICLE_STYLE_FLAMES;
	}
	else if (QCPP_SEQ(self->message, QSTR(67535, "FLAMES")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_FLAMES);
		// else if (self.message == "FLAMEL") self.ad_part_style = ad_PARTICLE_STYLE_FLAMEL;
	}
	else if (QCPP_SEQ(self->message, QSTR(67536, "FLAMEL")))
	{
		self.set (&qfields::ad_part_style, G->VR_PROP_BREAK_HEALTH_);
		// else if (self.message == "KEYGOLD") self.ad_part_style = ad_PARTICLE_STYLE_KEYGOLD;
	}
	else if (QCPP_SEQ(self->message, QSTR(67537, "KEYGOLD")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_KEYGOLD);
		// else if (self.message == "KEYSILVER") self.ad_part_style = ad_PARTICLE_STYLE_KEYSILVER;
	}
	else if (QCPP_SEQ(self->message, QSTR(67538, "KEYSILVER")))
	{
		self.set (&qfields::ad_part_style, G->TOOCLOSE_CHARMER_DISTANCE_);
		// else if (self.message == "KEYRED") self.ad_part_style = ad_PARTICLE_STYLE_KEYRED;
	}
	else if (QCPP_SEQ(self->message, QSTR(67539, "KEYRED")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_KEYRED);
		// else if (self.message == "KEYGREEN") self.ad_part_style = ad_PARTICLE_STYLE_KEYGREEN;
	}
	else if (QCPP_SEQ(self->message, QSTR(67540, "KEYGREEN")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_KEYGREEN);
		// else if (self.message == "KEYPURPLE") self.ad_part_style = ad_PARTICLE_STYLE_KEYPURPLE;
	}
	else if (QCPP_SEQ(self->message, QSTR(67541, "KEYPURPLE")))
	{
		self.set (&qfields::ad_part_style, G->VR_HANDGUARD_MAIN_);
		// else if (self.message == "KEYWHITE") self.ad_part_style = ad_PARTICLE_STYLE_KEYWHITE;
	}
	else if (QCPP_SEQ(self->message, QSTR(67542, "KEYWHITE")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_KEYWHITE);
		// else if (self.message == "MEGAH") self.ad_part_style = ad_PARTICLE_STYLE_MEGAH;
	}
	else if (QCPP_SEQ(self->message, QSTR(67543, "MEGAH")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_MEGAH);
		// else if (self.message == "PENT") self.ad_part_style = ad_PARTICLE_STYLE_PENT;
	}
	else if (QCPP_SEQ(self->message, QSTR(67544, "PENT")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_PENT);
		// else if (self.message == "PORTAL") self.ad_part_style = ad_PARTICLE_STYLE_PORTAL;
	}
	else if (QCPP_SEQ(self->message, QSTR(67545, "PORTAL")))
	{
		self.set (&qfields::ad_part_style, G->MOVETYPE_BOUNCE_);
		// else if (self.message == "JUMPPAD") self.ad_part_style = ad_PARTICLE_STYLE_JUMPPAD;
	}
	else if (QCPP_SEQ(self->message, QSTR(67546, "JUMPPAD")))
	{
		self.set (&qfields::ad_part_style, G->VR_GRAB_AMMO_POUCH_);
		// else if (self.message == "QUAD") self.ad_part_style = ad_PARTICLE_STYLE_QUAD;
	}
	else if (QCPP_SEQ(self->message, QSTR(67547, "QUAD")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_QUAD);
		// else if (self.message == "SIGIL") self.ad_part_style = ad_PARTICLE_STYLE_SIGIL;
	}
	else if (QCPP_SEQ(self->message, QSTR(67548, "SIGIL")))
	{
		self.set (&qfields::ad_part_style, G->VR_SA_BEHIND_);
		// else if (self.message == "ALTAR") self.ad_part_style = ad_PARTICLE_STYLE_ALTAR;
	}
	else if (QCPP_SEQ(self->message, QSTR(67549, "ALTAR")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_ALTAR);
		// else if (self.message == "SKILL") self.ad_part_style = ad_PARTICLE_STYLE_SKILL;
	}
	else if (QCPP_SEQ(self->message, QSTR(67550, "SKILL")))
	{
		self.set (&qfields::ad_part_style, G->MIN_CHARMER_DISTANCE_);
		// else if (self.message == "BSKILL") self.ad_part_style = ad_PARTICLE_STYLE_BSKILL;
	}
	else if (QCPP_SEQ(self->message, QSTR(67551, "BSKILL")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_BSKILL);
		// else if (self.message == "GSKILL") self.ad_part_style = ad_PARTICLE_STYLE_GSKILL;
	}
	else if (QCPP_SEQ(self->message, QSTR(67552, "GSKILL")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_GSKILL);
		// else if (self.message == "PSKILL") self.ad_part_style = ad_PARTICLE_STYLE_PSKILL;
	}
	else if (QCPP_SEQ(self->message, QSTR(67553, "PSKILL")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_PSKILL);
		// else if (self.message == "SRING") self.ad_part_style = ad_PARTICLE_STYLE_SRING;
	}
	else if (QCPP_SEQ(self->message, QSTR(67554, "SRING")))
	{
		self.set (&qfields::ad_part_style, G->ad_PARTICLE_STYLE_SRING);
		// else if (self.message == "SUIT") self.ad_part_style = ad_PARTICLE_STYLE_SUIT;
	}
	else if (QCPP_SEQ(self->message, QSTR(67555, "SUIT")))
	{
		self.set (&qfields::ad_part_style, G->MAX_CHARMER_DISTANCE_);
		// else {
		// dprint("\b[MISC_PARTICLE]\b Missing particle style!\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67556, "............... Missing particle style!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// return;
		return;
		// self.nextthink = time + 0.1 + random();
	}
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	self.set (&qfields::nextthink, t0);
	// self.think = ad_misc_particle_setup;
	self.set (&qfields::think, G->ad_misc_particle_setup);
	// };
}

// ad/ad_part_emitter.qc:1368
void ad_misc_particle_burst_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_burst_use, 9);
	const Ent self = game::self ();
	// ad_particle_explode(self.origin+self.ad_part_ofs, self.count, self.ad_part_life, self.ad_part_style, self.ad_part_movetype);
	qc::ad_particle_explode(self->origin + self->ad_part_ofs, self->count, self->ad_part_life, self->ad_part_style, self->ad_part_movetype);
	// if (self.waitmin > 0) {
	if (self->waitmin > 0.0f)
	{
		// if (self.ad_pausetime == 0) {
		if (self->ad_pausetime == 0.0f)
		{
			// if (!self.ad_waitmin2) self.ad_waitmin2 = 0.1;
			if (!QI(self->ad_waitmin2))
			{
				self.set (&qfields::ad_waitmin2, 0.100000001f);
			}
			// self.ad_pausetime = time + self.waitmin;
			self.set (&qfields::ad_pausetime, G->time + self->waitmin);
		}
		// if (self.ad_pausetime > time) {
		if (self->ad_pausetime > G->time)
		{
			// self.think = ad_misc_particle_burst_use;
			self.set (&qfields::think, G->ad_misc_particle_burst_use);
			// self.nextthink = time + self.ad_waitmin2;
			self.set (&qfields::nextthink, G->time + self->ad_waitmin2);
			// };
			return;
		}
		// else self.ad_pausetime = 0;
		self.set (&qfields::ad_pausetime, 0.0f);
	}
	// };
}

// ad/ad_part_emitter.qc:1388
void ad_misc_particle_burst_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_burst_setup, 2);
	const Ent self = game::self ();
	float t0;
	// if (!self.ad_pemit_tcount) self.count = 20;
	if (!QI(self->ad_pemit_tcount))
	{
		self.set (&qfields::count, 20.0f);
	}
	// if (!self.ad_part_life) self.ad_part_life = 2;
	if (!QI(self->ad_part_life))
	{
		self.set (&qfields::ad_part_life, 2.0f);
	}
	// if (ad_CheckZeroVector(self.ad_part_ofs)) self.ad_part_ofs = '0 0 0';
	t0 = qc::ad_CheckZeroVector(self->ad_part_ofs) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if (self.ad_part_style == 1) self.ad_part_style = ad_PARTICLE_BURST_YELLOW;
	switch (qcpp_case(self->ad_part_style))
	{
	case 1:
		self.set (&qfields::ad_part_style, G->TRUE_);
		// else if (self.ad_part_style == 2) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
		break;
	case 2:
		self.set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
		// else if (self.ad_part_style == 3) self.ad_part_style = ad_PARTICLE_BURST_RED;
		break;
	case 3:
		self.set (&qfields::ad_part_style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.ad_part_style == 4) self.ad_part_style = ad_PARTICLE_BURST_BLUE;
		break;
	case 4:
		self.set (&qfields::ad_part_style, G->FL_CLIENT_);
		// else if (self.ad_part_style == 5) self.ad_part_style = ad_PARTICLE_BURST_PURPLE;
		break;
	case 5:
		self.set (&qfields::ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// else if (self.ad_part_style == 6) self.ad_part_style = ad_PARTICLE_BURST_FIRE;
		break;
	case 6:
		self.set (&qfields::ad_part_style, G->FL_MONSTER_);
		// else self.ad_part_style = ad_PARTICLE_BURST_WHITE;
		break;
	default:
		self.set (&qfields::ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (self.ad_part_movetype == 3) self.ad_part_movetype = ad_PARTICLE_BURST_UPWARD;
		break;
	}
	if (self->ad_part_movetype == 3.0f)
	{
		self.set (&qfields::ad_part_movetype, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		// };
		return;
	}
	// else if (self.ad_part_movetype == 4) self.ad_part_movetype = ad_PARTICLE_BURST_SHOCKWAVE;
	if (self->ad_part_movetype == 4.0f)
	{
		self.set (&qfields::ad_part_movetype, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// };
		return;
	}
	// else if (self.ad_part_movetype == 5) self.ad_part_movetype = ad_PARTICLE_BURST_SKULLUP;
	if (self->ad_part_movetype == 5.0f)
	{
		self.set (&qfields::ad_part_movetype, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		// };
		return;
	}
	// else if (self.ad_part_movetype == 6) self.ad_part_movetype = ad_PARTICLE_BURST_LOSTUP;
	if (self->ad_part_movetype == 6.0f)
	{
		self.set (&qfields::ad_part_movetype, G->QVR_VRBITS0_HANDSTRACKED_);
		// };
		return;
	}
	// else if (self.ad_part_movetype == 7) self.ad_part_movetype = ad_PARTICLE_BURST_MINOTAUR;
	if (self->ad_part_movetype == 7.0f)
	{
		self.set (&qfields::ad_part_movetype, G->FL_FORCEGRABBABLE_);
		// };
		return;
	}
	// else self.ad_part_movetype = ad_PARTICLE_BURST_CENTER;
	self.set (&qfields::ad_part_movetype, G->FL_ONGROUND_);
	// };
}

// ad/ad_part_emitter.qc:1414
void ad_misc_particle_burst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_burst, 7);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_PARTICLEEMIT;
	self.set (&qfields::ad_classtype, G->ad_CT_PARTICLEEMIT);
	// self.ad_pemit_source = self;
	self.set (&qfields::ad_pemit_source, G->self);
	// self.health = ad_LARGE_TIMER;
	self.set (&qfields::health, G->ad_LARGE_TIMER);
	// ad_misc_particle_burst_setup();
	qc::ad_misc_particle_burst_setup();
	// self.use = ad_misc_particle_burst_use;
	self.set (&qfields::use, G->ad_misc_particle_burst_use);
	// };
}

// ad/ad_part_emitter.qc:1426
void ad_misc_weather ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_weather, 4);
	const Ent self = game::self ();
	float t0;
	// if (self.spawnflags & ad_ENT_STARTOFF)
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_PARTICLE_START_OFF;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
		// else self.spawnflags = self.spawnflags | ad_PARTICLE_START_ON;
	}
	else
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// self.ad_classtype = ad_CT_PARTICLEEMIT;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_PARTICLEEMIT);
	// self.ad_part_style = ad_PARTICLE_STYLE_WEATHER;
	self.set (&qfields::ad_part_style, G->AID_LAVA_NAILS_);
	// self.ad_pemit_source = self;
	self.set (&qfields::ad_pemit_source, G->self);
	// ad_gen_unique_no(self);
	qc::ad_gen_unique_no(G->self.ofs ());
	// self.state = ad_STATE_SETUP;
	self.set (&qfields::state, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_InitTrigger();
	qc::ad_InitTrigger();
	// self.ad_bbmins = self.mins;
	self.set (&qfields::ad_bbmins, self->mins);
	// self.ad_bbmaxs = self.maxs;
	self.set (&qfields::ad_bbmaxs, self->maxs);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
	self.set (&qfields::oldorigin, QV(OFS_RETURN));
	// ad_spawn_marker(self.oldorigin,0);
	qc::ad_spawn_marker(self->oldorigin, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if (!self.count)
	if (!QI(self->count))
	{
		// self.count = rint((vlen(self.ad_bbmaxs - self.ad_bbmins)*0.1));
		F(OFS_RETURN) = qbi::rint(qbi::vlen(self->ad_bbmaxs - self->ad_bbmins) * 0.100000001f);
		self.set (&qfields::count, F(OFS_RETURN));
	}
	// if (!self.speed) self.speed = 30;
	if (!QI(self->speed))
	{
		self.set (&qfields::speed, 30.0f);
	}
	// self.ad_attack_speed = time + self.speed + (random()*self.speed);
	t0 = G->time + self->speed;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * self->speed);
	self.set (&qfields::ad_attack_speed, t0);
	// if (self.spawnflags & ad_PARTICLE_WEATHER_SNOW) {
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '8 15 0'; // Mostly white
		t0 = qc::ad_CheckZeroVector(self->pos1) != 0.0f;
		if (QI(t0))
		{
			self.set (&qfields::pos1, glm::vec3(8.0f, 15.0f, 0.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '100 100 -100';
		t0 = qc::ad_CheckZeroVector(self->pos2) != 0.0f;
		if (QI(t0))
		{
			self.set (&qfields::pos2, glm::vec3(100.0f, 100.0f, -100.0f));
		}
		// else {
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '1 15 0'; // grey->white
	}
	else
	{
		t0 = qc::ad_CheckZeroVector(self->pos1) != 0.0f;
		if (QI(t0))
		{
			self.set (&qfields::pos1, glm::vec3(1.0f, 15.0f, 0.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '100 100 -500';
		t0 = qc::ad_CheckZeroVector(self->pos2) != 0.0f;
		if (QI(t0))
		{
			self.set (&qfields::pos2, glm::vec3(100.0f, 100.0f, -500.0f));
		}
		// if (self.pos1_x > self.pos1_y) {
	}
	if (self->pos1.x > self->pos1.y)
	{
		// self.pos1_z = self.pos1_x;
		QSETF(G->self, fld::pos1_z, 464999, self->pos1.x);
		// self.pos1_x = self.pos1_y;
		QSETF(G->self, fld::pos1, 465002, self->pos1.y);
		// self.pos1_y = self.pos1_z;
		QSETF(G->self, fld::pos1_y, 465005, self->pos1.z);
	}
	// self.pos1_z = rint(self.pos1_y - self.pos1_x);
	F(OFS_RETURN) = qbi::rint(self->pos1.y - self->pos1.x);
	QSETF(G->self, fld::pos1_z, 465011, F(OFS_RETURN));
	// if (self.pos1_z < 1) self.pos1_z = 1;
	if (self->pos1.z < 1.0f)
	{
		QSETF(G->self, fld::pos1_z, 465016, 1.0f);
	}
	// self.ad_pos3_x = ad_crandom() * self.pos2_x;
	F(OFS_RETURN) = qc::ad_crandom();
	QSETF(G->self, fld::ad_pos3_x, 465021, F(OFS_RETURN) * self->pos2.x);
	// self.ad_pos3_y = ad_crandom() * self.pos2_y;
	F(OFS_RETURN) = qc::ad_crandom();
	QSETF(G->self, fld::ad_pos3_y, 465026, F(OFS_RETURN) * self->pos2.y);
	// self.ad_pos3_z = self.pos2_z;
	QSETF(G->self, fld::ad_pos3_z, 465029, self->pos2.z);
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	self.set (&qfields::nextthink, t0);
	// self.think = ad_misc_particle_setup;
	self.set (&qfields::think, G->ad_misc_particle_setup);
	// };
}

// ad/ad_part_emitter.qc:1501
void ad_Default_ParticleTrail (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Default_ParticleTrail, 3);
	float t0;
	// if (ad_targ.ad_part_chance <= 0) ad_targ.ad_part_chance = 0.2;
	if (E(ad_targ)->ad_part_chance <= 0.0f)
	{
		Ent (ad_targ).set (&qfields::ad_part_chance, 0.200000003f);
	}
	// if (ad_CheckZeroVector(ad_targ.ad_part_ofs)) ad_targ.ad_part_ofs = '0 0 2';
	t0 = qc::ad_CheckZeroVector(E(ad_targ)->ad_part_ofs) != 0.0f;
	if (QI(t0))
	{
		Ent (ad_targ).set (&qfields::ad_part_ofs, glm::vec3(0.0f, 0.0f, 2.0f));
	}
	// if (ad_targ.ad_part_base <= 0) ad_targ.ad_part_base = 1;
	if (E(ad_targ)->ad_part_base <= 0.0f)
	{
		Ent (ad_targ).set (&qfields::ad_part_base, 1.0f);
	}
	// if (ad_targ.ad_part_rand <= 0) ad_targ.ad_part_rand = 1;
	if (E(ad_targ)->ad_part_rand <= 0.0f)
	{
		Ent (ad_targ).set (&qfields::ad_part_rand, 1.0f);
	}
	// if (ad_targ.ad_part_life <= 0) ad_targ.ad_part_life = 2;
	if (E(ad_targ)->ad_part_life <= 0.0f)
	{
		Ent (ad_targ).set (&qfields::ad_part_life, 2.0f);
	}
	// if (ad_targ.ad_part_trstyle <= 0) ad_targ.ad_part_trstyle = ad_PARTICLE_TRAIL_YELLOW;
	if (E(ad_targ)->ad_part_trstyle <= 0.0f)
	{
		Ent (ad_targ).set (&qfields::ad_part_trstyle, G->TRUE_);
		// else if (ad_targ.ad_poisonous) ad_targ.ad_part_trstyle = ad_PARTICLE_TRAIL_POISON;
	}
	else if (E(ad_targ)->ad_poisonous != 0.0f)
	{
		Ent (ad_targ).set (&qfields::ad_part_trstyle, G->IID_WETSUIT_);
	}
	// if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_YELLOW) {
	if (E(ad_targ)->ad_part_trstyle == G->TRUE_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_YELLOW;
		Ent (ad_targ).set (&qfields::ad_part_style, G->TRUE_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTY;
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTY));
		// ad_targ.ad_part_qccol1 = 104; // Skin/Yellow (96+8)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 104.0f);
		// ad_targ.ad_part_qccol2 = 198; // Bright Yellow (192+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 198.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_GREEN) {
	if (E(ad_targ)->ad_part_trstyle == G->VR_ATT_DAGGER_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_GREEN;
		Ent (ad_targ).set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTG;
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTG));
		// ad_targ.ad_part_qccol1 = 56; // Swampy green (48+8)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 56.0f);
		// ad_targ.ad_part_qccol2 = 182; // Light green (176+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 182.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_RED) {
	if (E(ad_targ)->ad_part_trstyle == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_RED;
		Ent (ad_targ).set (&qfields::ad_part_style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTR;
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTR));
		// ad_targ.ad_part_qccol1 = 72; // Dark red (64+8)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 72.0f);
		// ad_targ.ad_part_qccol2 = 230; // Light red (224+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 230.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_BLUE) {
	if (E(ad_targ)->ad_part_trstyle == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_BLUE;
		Ent (ad_targ).set (&qfields::ad_part_style, G->FL_CLIENT_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTB;
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTB));
		// ad_targ.ad_part_qccol1 = 40; // Silver (32+8)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 40.0f);
		// ad_targ.ad_part_qccol2 = 214; // Dark blue (208+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 214.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_PURPLE) {
	if (E(ad_targ)->ad_part_trstyle == G->AID_LAVA_NAILS_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_PURPLE;
		Ent (ad_targ).set (&qfields::ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTP;
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTP));
		// ad_targ.ad_part_qccol1 = 136; // Mauve (128+8)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 136.0f);
		// ad_targ.ad_part_qccol2 = 150; // Purple (144+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 150.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_FIRE) {
	if (E(ad_targ)->ad_part_trstyle == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_RED;
		Ent (ad_targ).set (&qfields::ad_part_style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_targ.ad_dpp_name = "TR_ROCKET";
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (QSTR(67569, "TR_ROCKET")));
		// ad_targ.ad_part_qccol1 = 70; // Light red (64+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 70.0f);
		// ad_targ.ad_part_qccol2 = 104; // Skin/Yellow (96+8)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 104.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_WHITE) {
	if (E(ad_targ)->ad_part_trstyle == G->AID_PLASMA_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_WHITE;
		Ent (ad_targ).set (&qfields::ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTW;
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTW));
		// ad_targ.ad_part_qccol1 = 2; // Dark Grey (0+2)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 2.0f);
		// ad_targ.ad_part_qccol2 = 6; // Light Grey (0+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 6.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_PLASMA) {
	if (E(ad_targ)->ad_part_trstyle == G->MOVETYPE_BOUNCE_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_BLUE;
		Ent (ad_targ).set (&qfields::ad_part_style, G->FL_CLIENT_);
		// ad_targ.ad_dpp_name = ad_DPP_TRPLASMA;
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRPLASMA));
		// ad_targ.ad_part_qccol1 = 40; // Silver (32+8)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 40.0f);
		// ad_targ.ad_part_qccol2 = 198; // Bright Yellow (192+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 198.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_POISON) {
	if (E(ad_targ)->ad_part_trstyle == G->IID_WETSUIT_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_GREEN;
		Ent (ad_targ).set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
		// ad_targ.ad_dpp_name = ad_DPP_TRPOISON;
		Ent (ad_targ).set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRPOISON));
		// ad_targ.ad_part_qccol1 = 56; // Swampy green (48+8)
		Ent (ad_targ).set (&qfields::ad_part_qccol1, 56.0f);
		// ad_targ.ad_part_qccol2 = 182; // Light green (176+6)
		Ent (ad_targ).set (&qfields::ad_part_qccol2, 182.0f);
	}
	// };
}

// ad/ad_part_emitter.qc:1572
void ad_Custom_ParticleTrail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Custom_ParticleTrail, 4);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_part_col, t0;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished < time) { ad_HazardProjectile_Finished(self); return; }
	if (self->ad_attack_finished < G->time)
	{
		qc::ad_HazardProjectile_Finished(G->self.ofs ());
		return;
	}
	// if (self.ad_part_qctrail == ad_TRUE) {
	if (self->ad_part_qctrail == G->TRUE_)
	{
		// if (self.ad_part_qccol1 <= 0) self.ad_part_qccol1 = 40; // Silver
		if (self->ad_part_qccol1 <= 0.0f)
		{
			self.set (&qfields::ad_part_qccol1, 40.0f);
		}
		// if (self.ad_part_qccol2 <= 0) self.ad_part_qccol2 = 198; // Dark blue
		if (self->ad_part_qccol2 <= 0.0f)
		{
			self.set (&qfields::ad_part_qccol2, 198.0f);
		}
		// if (!ad_ext_dppart && random() < 0.5) {
		t0 = !G->ad_ext_dppart;
		if (QI(t0))
		{
			t1 = qbi::random() < 0.5f;
		}
		if (t0 && t1)
		{
			// if (!self.ad_part_qctarget) self.ad_part_qcorigin = self.origin;
			if (!self->ad_part_qctarget)
			{
				self.set (&qfields::ad_part_qcorigin, self->origin);
				// else self.ad_part_qcorigin = self.ad_part_qctarget.origin;
			}
			else
			{
				v0 = E(self->ad_part_qctarget)->origin;
				self.set (&qfields::ad_part_qcorigin, v0);
				// if (self.ad_part_qcorigin != self.oldorigin) {
			}
			if (qvne(self->ad_part_qcorigin, self->oldorigin))
			{
				// self.ad_part_qcdir = ad_crandom() * '1 1 1';
				v0 = qc::ad_crandom() * glm::vec3(1.0f, 1.0f, 1.0f);
				self.set (&qfields::ad_part_qcdir, v0);
				// ad_part_col = self.ad_part_qccol1 + rint(random()*8);
				t0 = self->ad_part_qccol1;
				ad_part_col = t0 + qbi::rint(qbi::random() * 8.0f);
				// particle (self.ad_part_qcorigin, self.ad_part_qcdir, ad_part_col, 4 + rint(random()*4) );
				t0 = 4.0f + qbi::rint(qbi::random() * 4.0f);
				QBUILTIN(qb::particle, self->ad_part_qcorigin, self->ad_part_qcdir, ad_part_col, t0);
				// ad_part_col = self.ad_part_qccol2 + rint(random()*4);
				t0 = self->ad_part_qccol2;
				ad_part_col = t0 + qbi::rint(qbi::random() * 4.0f);
				// particle (self.ad_part_qcorigin, self.ad_part_qcdir, ad_part_col, 2 + rint(random()*2) );
				t0 = 2.0f + qbi::rint(qbi::random() * 2.0f);
				QBUILTIN(qb::particle, self->ad_part_qcorigin, self->ad_part_qcdir, ad_part_col, t0);
			}
			// if (self.ad_part_qcgrow && self.ad_part_qcgrowtimer < time) {
		}
		t0 = self->ad_part_qcgrow;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = self->ad_part_qcgrowtimer < G->time;
		}
		if (t0 && t1)
		{
			// self.frame = self.frame + 1;
			self.set (&qfields::frame, self->frame + 1.0f);
			// if (self.frame < 6) self.ad_part_qcgrowtimer = time + 0.1;
			if (self->frame < 6.0f)
			{
				self.set (&qfields::ad_part_qcgrowtimer, G->time + 0.100000001f);
				// else self.frame = 6;
			}
			else
			{
				self.set (&qfields::frame, 6.0f);
				// if (self.ad_part_sectimer < time) {
			}
		}
		if (self->ad_part_sectimer < G->time)
		{
			// self.ad_part_sectimer = time + 0.2;
			self.set (&qfields::ad_part_sectimer, G->time + 0.200000003f);
			// if (self.ad_part_secfunc) self.ad_part_secfunc();
			if (self->ad_part_secfunc)
			{
				QCALLD(self->ad_part_secfunc);
			}
			// self.oldorigin = self.ad_part_qcorigin;
		}
		self.set (&qfields::oldorigin, self->ad_part_qcorigin);
		// self.think = ad_Custom_ParticleTrail;
		self.set (&qfields::think, G->ad_Custom_ParticleTrail);
		// self.nextthink = time + 0.02;
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		// };
		return;
	}
	// if (random() < self.ad_part_chance)
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < self->ad_part_chance)
	{
		// ad_particle_explode(self.origin+self.ad_part_ofs, self.ad_part_base+random()*self.ad_part_rand, self.ad_part_life+random(), self.ad_part_style, 0);
		v0 = self->origin + self->ad_part_ofs;
		t0 = self->ad_part_base;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * self->ad_part_rand);
		t1 = self->ad_part_life;
		t1 = t1 + qbi::random();
		qc::ad_particle_explode(v0, t0, t1, self->ad_part_style, 0.0f);
	}
	// self.think = ad_Custom_ParticleTrail;
	self.set (&qfields::think, G->ad_Custom_ParticleTrail);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_part_emitter.qc:1637
void ad_misc_particle_trail_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_trail_on, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// if (self.ad_part_style == 0) ad_Default_ParticleTrail(self);
	if (self->ad_part_style == 0.0f)
	{
		qc::ad_Default_ParticleTrail(G->self.ofs ());
	}
	// if (!self.ad_part_qctarget) {
	if (!self->ad_part_qctarget)
	{
		// if (self.target == "") {
		if (QCPP_SEQ(self->target, QSTR(53425, "")))
		{
			// dprint("\b[PART_TRAIL]\b target entity is missing!\n");
			QBUILTIN(qb::dprint, QSTR(67570, "............ target entity is missing!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
			// ad_entity_hide(self);
			qc::ad_entity_hide(G->self.ofs ());
			// return;
			return;
		}
		// self.ad_movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::ad_movetarget, Ent (I(OFS_RETURN)));
		// if (self.ad_movetarget) self.ad_part_qctarget = self.ad_movetarget;
		if (self->ad_movetarget)
		{
			self.set (&qfields::ad_part_qctarget, self->ad_movetarget);
			// else {
			// dprint("\b[PART_TRAIL]\b target entity not valid!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67571, "............ target entity not valid!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
			// ad_entity_hide(self);
			qc::ad_entity_hide(G->self.ofs ());
			// return;
			return;
			// self.ad_estate = ad_ESTATE_ON;
		}
	}
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (ad_ext_dppart && self.ad_dpp_name != "") {
	t0 = G->ad_ext_dppart != 0.0f;
	if (QI(t0))
	{
		t0 = QCPP_SNE(self->ad_dpp_name, QSTR(53425, ""));
	}
	if (G->ad_ext_dppart && t0)
	{
		// self.ad_part_qctarget.ad_traileffectnum = particleeffectnum(self.ad_dpp_name);
		t0 = self->ad_part_qctarget.bits ();
		QBUILTIN(qb::particleeffectnum, self->ad_dpp_name.bits ());
		Ent (QI(t0)).set (&qfields::ad_traileffectnum, F(OFS_RETURN));
		// self.ad_part_qctarget.effects = 0;
		Ent (self->ad_part_qctarget).set (&qfields::effects, 0.0f);
		// };
		return;
	}
	// self.think = ad_Custom_ParticleTrail;
	self.set (&qfields::think, G->ad_Custom_ParticleTrail);
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// ad/ad_part_emitter.qc:1686
void ad_misc_particle_trail_reset ()
{
	const FnFrame frame (fnum::ad_misc_particle_trail_reset, 2);
	const Ent self = game::self ();
	// if (self.ad_part_qctarget) self.ad_part_qctarget.ad_traileffectnum = 0;
	if (self->ad_part_qctarget)
	{
		Ent (self->ad_part_qctarget).set (&qfields::ad_traileffectnum, 0.0f);
		// };
		return;
	}
	// else self.ad_traileffectnum = 0;
	self.set (&qfields::ad_traileffectnum, 0.0f);
	// };
}

// ad/ad_part_emitter.qc:1694
void ad_misc_particle_trail_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_trail_off, 3);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// ad_misc_particle_trail_reset();
	qc::ad_misc_particle_trail_reset();
	// };
}

// ad/ad_part_emitter.qc:1701
void ad_misc_particle_trail_disable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_trail_disable, 3);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_DISABLE;
	self.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_misc_particle_trail_reset();
	qc::ad_misc_particle_trail_reset();
	// };
}

// ad/ad_part_emitter.qc:1708
void ad_misc_particle_trail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_particle_trail, 7);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_PARTICLEEMIT;
	self.set (&qfields::ad_classtype, G->ad_CT_PARTICLEEMIT);
	// self.ad_pemit_source = self;
	self.set (&qfields::ad_pemit_source, G->self);
	// if (self.ad_part_style < ad_PARTICLE_TRAIL_YELLOW ||
	t0 = QI(self->ad_part_style < G->TRUE_);
	if (!t0)
	{
		// self.ad_part_style > ad_PARTICLE_TRAIL_WHITE) {
		t1 = self->ad_part_style > G->AID_PLASMA_;
	}
	if (QF(t0) || t1)
	{
		// dprint("\b[PART_TRAIL]\b type and colour missing!\n");
		QBUILTIN(qb::dprint, QSTR(67572, "............ type and colour missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// return;
		return;
	}
	// self.ad_part_qctrail = ad_TRUE;
	self.set (&qfields::ad_part_qctrail, G->TRUE_);
	// self.ad_part_trstyle = self.ad_part_style;
	self.set (&qfields::ad_part_trstyle, self->ad_part_style);
	// self.ad_part_style = 0;
	self.set (&qfields::ad_part_style, 0.0f);
	// self.ad_poisonous = ad_FALSE;
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_part_sectimer = ad_LARGE_TIMER;
	self.set (&qfields::ad_part_sectimer, G->ad_LARGE_TIMER);
	// self.ad_attack_finished = ad_LARGE_TIMER;
	self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_particle_trail_on;
	self.set (&qfields::ad_estate_on, G->ad_misc_particle_trail_on);
	// self.ad_estate_off = ad_misc_particle_trail_off;
	self.set (&qfields::ad_estate_off, G->ad_misc_particle_trail_off);
	// self.ad_estate_disable = ad_misc_particle_trail_disable;
	self.set (&qfields::ad_estate_disable, G->ad_misc_particle_trail_disable);
	// self.ad_estate_use = ad_misc_particle_trail_on;
	self.set (&qfields::ad_estate_use, G->ad_misc_particle_trail_on);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// self.think = self.ad_estate_on;
	self.set (&qfields::think, self->ad_estate_on);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_misc_particle_style ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_misc_particle_style (I(OFS_PARM0));
}
void ad_misc_particle_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_off (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_misc_particle_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_use ();
	QCPP_DONEG();
}
void ad_misc_particle_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_on (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_misc_particle_update ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_update (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_misc_particle_switch_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_switch_on ();
	QCPP_DONEG();
}
void ad_misc_particle_switch_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_switch_off ();
	QCPP_DONEG();
}
void ad_misc_particle_switch_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_switch_disable ();
	QCPP_DONEG();
}
void ad_misc_particle_finishsetup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_finishsetup ();
	QCPP_DONEG();
}
void ad_misc_particle_delay ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_delay ();
	QCPP_DONEG();
}
void ad_misc_particletemplate ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particletemplate ();
	QCPP_DONEG();
}
void ad_misc_particle_copytemplate ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_copytemplate ();
	QCPP_DONEG();
}
void ad_misc_particle_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_setup ();
	QCPP_DONEG();
}
void ad_spawn_pemitter ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_spawn_pemitter (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void ad_misc_particle ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle ();
	QCPP_DONEG();
}
void ad_misc_particle_burst_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_burst_use ();
	QCPP_DONEG();
}
void ad_misc_particle_burst_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_burst_setup ();
	QCPP_DONEG();
}
void ad_misc_particle_burst ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_burst ();
	QCPP_DONEG();
}
void ad_misc_weather ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_weather ();
	QCPP_DONEG();
}
void ad_Default_ParticleTrail ()
{
	float *const qg = qcvm->globals;
	qc::ad_Default_ParticleTrail (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Custom_ParticleTrail ()
{
	float *const qg = qcvm->globals;
	qc::ad_Custom_ParticleTrail ();
	QCPP_DONEG();
}
void ad_misc_particle_trail_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_trail_on ();
	QCPP_DONEG();
}
void ad_misc_particle_trail_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_trail_reset ();
	QCPP_DONEG();
}
void ad_misc_particle_trail_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_trail_off ();
	QCPP_DONEG();
}
void ad_misc_particle_trail_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_trail_disable ();
	QCPP_DONEG();
}
void ad_misc_particle_trail ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_particle_trail ();
	QCPP_DONEG();
}
} // namespace qct
