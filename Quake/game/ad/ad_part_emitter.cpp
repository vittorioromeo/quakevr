// ad_part_emitter.cpp -- the game code of QuakeC's ad/ad_part_emitter.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int ad_start_delay = 3712;
constexpr int ad_spr_frame = 3747;
constexpr int ad_dpp_name = 3714;
constexpr int ad_dpp_wait = 3715;
constexpr int ad_dpp_rnd = 3716;
constexpr int ad_dpp_vel = 3717;
constexpr int ad_part_movetype = 3769;
constexpr int ad_spr_name1 = 3744;
constexpr int ad_spr_name2 = 3745;
constexpr int ad_spr_name3 = 3746;
constexpr int ad_part_limit = 3749;
constexpr int ad_part_life = 3750;
constexpr int ad_part_ofs = 3751;
constexpr int ad_part_veltype = 3754;
constexpr int ad_part_vel = 3758;
constexpr int ad_part_vol = 3765;
constexpr int ad_part_velrand = 3761;
constexpr int ad_wakeup_dist = 3770;
constexpr int ad_wakeup_timer = 3771;
constexpr int ad_spawn_base = 3772;
constexpr int ad_spawn_rand = 3773;
constexpr int ad_part_velbase = 3755;
constexpr int ad_part_velrot = 3764;
constexpr int ad_part_vol_y = 3766;
constexpr int ad_dpp_only = 3713;
constexpr int ad_part_vel_z = 3760;
constexpr int ad_part_style = 3709;
constexpr int spawnflags = 89;
constexpr int state = 529;
constexpr int ad_estate = 3338;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_circular_angle = 3768;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_disable = 3341;
constexpr int ad_estate_use = 3342;
constexpr int targetname = 91;
constexpr int ad_pemit_target = 3706;
constexpr int target = 90;
constexpr int ad_classtype = 3226;
constexpr int owner = 95;
constexpr int ad_pemit_source = 3705;
constexpr int ad_entno_unique = 3264;
constexpr int origin = 10;
constexpr int ad_part_static = 3707;
constexpr int angles = 19;
constexpr int items = 58;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_pausetime = 3063;
constexpr int count = 527;
constexpr int health = 48;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int oldorigin = 13;
constexpr int solid = 9;
constexpr int speed = 470;
constexpr int ad_attack_speed = 3422;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int pos1_z = 532;
constexpr int pos1_y = 531;
constexpr int ad_pos3_x = 3075;
constexpr int ad_pos3_y = 3076;
constexpr int ad_pos3_z = 3077;
constexpr int ad_part_chance = 3774;
constexpr int ad_part_base = 3775;
constexpr int ad_part_rand = 3776;
constexpr int ad_part_trstyle = 3722;
constexpr int ad_part_qccol1 = 3727;
constexpr int ad_part_qccol2 = 3728;
constexpr int ad_part_qcorigin = 3732;
constexpr int ad_part_qcdir = 3724;
constexpr int frame = 30;
constexpr int ad_part_qcgrowtimer = 3730;
constexpr int ad_part_sectimer = 3735;
constexpr int ad_movetarget = 3064;
constexpr int ad_part_qctarget = 3731;
constexpr int ad_traileffectnum = 3660;
constexpr int effects = 32;
constexpr int ad_part_qctrail = 3721;
constexpr int ad_poisonous = 3098;
constexpr int ad_attack_finished = 3034;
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
} // namespace

namespace qc
{

// ad/ad_part_emitter.qc:9
float ad_misc_particle_style (int ad_pe_ent)
{
	QCPP_ENTERF(10052, 1);
	float t0;
	int t1;
	glm::vec3 v0;
	// ad_pe_ent.ad_start_delay = 1 + (random()*2); // Particle emitter start delay (default)
	t0 = qbi::random() * 2.0f;
	t1 = QCPP_ADDRESS(ad_pe_ent, fld::ad_start_delay, 462016);
	QCPP_STOREP(t1, QI(1.0f + t0));
	// ad_pe_ent.ad_spr_frame = 1;     // Use all sprite frames (Light/Dark)
	QSETF(ad_pe_ent, fld::ad_spr_frame, 462018, 1.0f);
	// ad_pe_ent.ad_dpp_name = "";     // DP particle effect name
	QSETI(ad_pe_ent, fld::ad_dpp_name, 462020, QSTR(53418, ""));
	// ad_pe_ent.ad_dpp_wait = 0.1;     // Defautlt timer
	QSETF(ad_pe_ent, fld::ad_dpp_wait, 462022, 0.100000001f);
	// ad_pe_ent.ad_dpp_rnd = 1;      // Random time multiplier
	QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462024, 1.0f);
	// ad_pe_ent.ad_dpp_vel = '0 0 0';    // Velocity direction of particles
	QSETV3(ad_pe_ent, fld::ad_dpp_vel, 462026, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_pe_ent.ad_part_movetype = ad_MOVETYPE_NOCLIP;
	QSETF(ad_pe_ent, fld::ad_part_movetype, 462028, G->FL_CLIENT_);
	// if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_PORTAL) {
	if (E(ad_pe_ent)->ad_part_style == G->MOVETYPE_BOUNCE_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462033, G->ad_PART_DOTMED_GREY);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462035, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462037, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_spr_frame = 3;     // Dark frames
		QSETF(ad_pe_ent, fld::ad_spr_frame, 462039, 3.0f);
		// ad_pe_ent.ad_part_limit = 100;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462041, 100.0f);
		// ad_pe_ent.ad_part_life = 3;     // Long life time
		QSETF(ad_pe_ent, fld::ad_part_life, 462043, 3.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';    // No change
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462045, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL;
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462047, 0.0f);
		// if (ad_pe_ent.angles_y == -1) {
		if (E(ad_pe_ent)->angles.y == -1.0f)
		{
			// ad_pe_ent.ad_part_vel = '0 0 20';   // UP direction
			QSETV3(ad_pe_ent, fld::ad_part_vel, 462052, glm::vec3(0.0f, 0.0f, 20.0f));
			// ad_pe_ent.ad_dpp_name = ad_DPP_PORTALUP;  // particles flying up
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462054, G->ad_DPP_PORTALUP);
			// else if (ad_pe_ent.angles_y == -2) {
		}
		else if (E(ad_pe_ent)->angles.y == -2.0f)
		{
			// ad_pe_ent.ad_part_vel = '0 0 -20';  // DOWN direction
			QSETV3(ad_pe_ent, fld::ad_part_vel, 462060, glm::vec3(0.0f, 0.0f, -20.0f));
			// ad_pe_ent.ad_dpp_name = ad_DPP_PORTALDOWN; // smoke falling down
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462062, G->ad_DPP_PORTALDOWN);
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
					QSETV3(ad_pe_ent, fld::ad_part_vol, 462075, glm::vec3(32.0f, 0.0f, 48.0f));
				}
				// ad_pe_ent.ad_dpp_name = ad_DPP_PORTALSIDE;
				QSETI(ad_pe_ent, fld::ad_dpp_name, 462077, G->ad_DPP_PORTALSIDE);
				// else {
				// if (!ad_pe_ent.ad_part_vol) ad_pe_ent.ad_part_vol = '0 32 48'; // Volume (X/Y/Z)
			}
			else
			{
				if (qvnot(E(ad_pe_ent)->ad_part_vol))
				{
					QSETV3(ad_pe_ent, fld::ad_part_vol, 462083, glm::vec3(0.0f, 32.0f, 48.0f));
				}
				// ad_pe_ent.ad_dpp_name = ad_DPP_PORTALFRONT;  // default direction
				QSETI(ad_pe_ent, fld::ad_dpp_name, 462085, G->ad_DPP_PORTALFRONT);
				// makevectors(ad_pe_ent.angles);
			}
			QBUILTIN(qb::makevectors, E(ad_pe_ent)->angles);
			// ad_pe_ent.ad_part_vel = v_forward * 20;   // Slow speed away from portal
			QSETV3(ad_pe_ent, fld::ad_part_vel, 462090, G->v_forward * 20.0f);
			// if (!ad_pe_ent.ad_part_velrand) ad_pe_ent.ad_part_velrand = '10 10 4'; // More X/Y wobble
		}
		if (qvnot(E(ad_pe_ent)->ad_part_velrand))
		{
			QSETV3(ad_pe_ent, fld::ad_part_velrand, 462095, glm::vec3(10.0f, 10.0f, 4.0f));
		}
		// if (!ad_pe_ent.ad_wakeup_dist) ad_pe_ent.ad_wakeup_dist = 768; // Mid range distance
		if (!QI(E(ad_pe_ent)->ad_wakeup_dist))
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462099, 768.0f);
		}
		// ad_pe_ent.ad_wakeup_timer = 4;       // High timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462101, 4.0f);
		// if (!ad_pe_ent.ad_spawn_base) ad_pe_ent.ad_spawn_base = 0.1; // Fast Spawn rate
		if (!QI(E(ad_pe_ent)->ad_spawn_base))
		{
			QSETF(ad_pe_ent, fld::ad_spawn_base, 462105, 0.100000001f);
		}
		// if (!ad_pe_ent.ad_spawn_rand) ad_pe_ent.ad_spawn_rand = 0.1; // Spawn rate randomness
		if (!QI(E(ad_pe_ent)->ad_spawn_rand))
		{
			QSETF(ad_pe_ent, fld::ad_spawn_rand, 462109, 0.100000001f);
		}
		// ad_pe_ent.ad_dpp_vel = normalize(ad_pe_ent.ad_part_vel);  // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(E(ad_pe_ent)->ad_part_vel));
		QSETV3(ad_pe_ent, fld::ad_dpp_vel, 462113, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_JUMPPAD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_GRAB_AMMO_POUCH_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462119, G->ad_PART_DOTMED_GREY);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462121, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462123, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 100;   // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462125, 100.0f);
		// ad_pe_ent.ad_part_life = 3;    // Long life time
		QSETF(ad_pe_ent, fld::ad_part_life, 462127, 3.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // Start below emitter origin
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462129, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Always go upwards
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 462131, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_vel = '0 0 32';   // UP direction
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462133, glm::vec3(0.0f, 0.0f, 32.0f));
		// ad_pe_ent.ad_part_velrand = '8 8 0';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462135, glm::vec3(8.0f, 8.0f, 0.0f));
		// ad_pe_ent.ad_part_vol = '24 24 0';  // Volume around circle pad
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462137, glm::vec3(24.0f, 24.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // inside circle volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462139, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 1024;   // Long range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462141, 1024.0f);
		// ad_pe_ent.ad_wakeup_timer = 2;   // High timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462143, 2.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Average Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462145, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.05;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462147, 0.0500000007f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_JUMPPAD;  // streaming up
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462149, G->ad_DPP_JUMPPAD);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FCIRCLE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_MELEE_JUMP_)
	{
		// if (ad_pe_ent.ad_pemit_source.ad_spr_color == 2) {
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_color == 2.0f)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_BLUE;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462159, G->ad_PART_DOTMED_BLUE);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462161, G->ad_PART_DOTSML_WHITE);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_BLUE;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462163, G->ad_PART_DOTSML_BLUE);
			// ad_pe_ent.ad_dpp_name = ad_DPP_BFCIRCLE;  // Circular floor pattern
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462165, G->ad_DPP_BFCIRCLE);
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;
		}
		else
		{
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462168, G->ad_PART_TORCH1);
			// ad_pe_ent.ad_spr_name2 = ad_PART_TORCH2;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462170, G->ad_PART_TORCH2);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462172, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_dpp_name = ad_DPP_FCIRCLE;  // Circular floor pattern
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462174, G->ad_DPP_FCIRCLE);
			// ad_pe_ent.ad_part_limit = 64;    // High Amount of particles
		}
		QSETF(ad_pe_ent, fld::ad_part_limit, 462176, 64.0f);
		// ad_pe_ent.ad_part_life = 5;    // Long life time
		QSETF(ad_pe_ent, fld::ad_part_life, 462178, 5.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 1';   // Slightly off floor
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462180, glm::vec3(0.0f, 0.0f, 1.0f));
		// ad_pe_ent.ad_part_vel = '0 0 12';   // Slowly move upwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462182, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462184, glm::vec3(4.0f, 4.0f, 0.0f));
		// if (ad_CheckZeroVector(ad_pe_ent.ad_pemit_source.ad_part_vol)) ad_pe_ent.ad_part_vol = '56 17 0';
		t0 = qc::ad_CheckZeroVector(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vol) != 0.0f;
		if (QI(t0))
		{
			QSETV3(ad_pe_ent, fld::ad_part_vol, 462191, glm::vec3(56.0f, 17.0f, 0.0f));
		}
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_RANDCIRCLE;
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462193, G->VR_ATT_DAGGER_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462195, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 0.5;   // 4x timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462197, 0.5f);
		// if (!ad_pe_ent.ad_pemit_source.ad_spawn_base) ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_spawn_base))
		{
			QSETF(ad_pe_ent, fld::ad_spawn_base, 462202, 0.100000001f);
		}
		// if (!ad_pe_ent.ad_pemit_source.ad_spawn_rand) ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_spawn_rand))
		{
			QSETF(ad_pe_ent, fld::ad_spawn_rand, 462207, 0.200000003f);
		}
		// ad_pe_ent.ad_dpp_rnd = 0.2;    // Random time multiplier
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462209, 0.200000003f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FFIELD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->IID_ROCKETS_)
	{
		// if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_YELLOW) {
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->TRUE_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462219, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_YELLOW;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462221, G->ad_PART_DOTSML_YELLOW);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_YELLOW;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462223, G->ad_PART_DOTMED_YELLOW);
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTY;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462225, G->ad_DPP_FFIELDPARTY);
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_GREEN) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->VR_ATT_DAGGER_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_LGREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462232, G->ad_PART_DOTSML_LGREEN);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462234, G->ad_PART_DOTSML_GREEN);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462236, G->ad_PART_DOTMED_GREEN);
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTG;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462238, G->ad_DPP_FFIELDPARTG);
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_RED) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462245, G->ad_PART_DOTSML_GREY);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_RED;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462247, G->ad_PART_DOTSML_RED);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_RED;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462249, G->ad_PART_DOTMED_RED);
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTR;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462251, G->ad_DPP_FFIELDPARTR);
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_BLUE) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->FL_CLIENT_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462258, G->ad_PART_DOTSML_BLUE);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462260, G->ad_PART_DOTSML_GREY);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_BLUE;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462262, G->ad_PART_DOTMED_BLUE);
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTB;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462264, G->ad_DPP_FFIELDPARTB);
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_PURPLE) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_PURP;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462271, G->ad_PART_DOTSML_PURP);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462273, G->ad_PART_DOTSML_GREY);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_PURP;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462275, G->ad_PART_DOTMED_PURP);
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTP;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462277, G->ad_DPP_FFIELDPARTP);
			// else if (ad_pe_ent.ad_pemit_source.ad_spr_frame == ad_PARTICLE_BURST_FIRE) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->ad_spr_frame == G->FL_MONSTER_)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462284, G->ad_PART_TORCH1);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462286, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462288, G->ad_PART_DOTMED_GREY);
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTY;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462290, G->ad_DPP_FFIELDPARTY);
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_WHITE;
		}
		else
		{
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462293, G->ad_PART_DOTSML_WHITE);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462295, G->ad_PART_DOTSML_GREY);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462297, G->ad_PART_DOTMED_GREY);
			// ad_pe_ent.ad_dpp_name = ad_DPP_FFIELDPARTW;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462299, G->ad_DPP_FFIELDPARTW);
			// ad_pe_ent.ad_spr_frame = 0;
		}
		QSETF(ad_pe_ent, fld::ad_spr_frame, 462301, 0.0f);
		// if (!ad_pe_ent.ad_pemit_source.ad_part_limit) ad_pe_ent.ad_part_limit = 25;
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_limit))
		{
			QSETF(ad_pe_ent, fld::ad_part_limit, 462306, 25.0f);
			// else ad_pe_ent.ad_part_limit = ad_pe_ent.ad_pemit_source.ad_part_limit;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_part_limit, 462311, E(E(ad_pe_ent)->ad_pemit_source)->ad_part_limit);
			// if (!ad_pe_ent.ad_pemit_source.ad_part_life) ad_pe_ent.ad_part_life = 2;
		}
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_life))
		{
			QSETF(ad_pe_ent, fld::ad_part_life, 462316, 2.0f);
			// else ad_pe_ent.ad_part_life = ad_pe_ent.ad_pemit_source.ad_part_life;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_part_life, 462321, E(E(ad_pe_ent)->ad_pemit_source)->ad_part_life);
			// if (!ad_pe_ent.ad_pemit_source.ad_part_ofs) ad_pe_ent.ad_part_ofs = '0 0 0';
		}
		if (qvnot(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_ofs))
		{
			QSETV3(ad_pe_ent, fld::ad_part_ofs, 462327, glm::vec3(0.0f, 0.0f, 0.0f));
			// else ad_pe_ent.ad_part_ofs = ad_pe_ent.ad_pemit_source.ad_part_ofs;
		}
		else
		{
			v0 = E(E(ad_pe_ent)->ad_pemit_source)->ad_part_ofs;
			QSETV3(ad_pe_ent, fld::ad_part_ofs, 462332, v0);
			// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL;
		}
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462334, 0.0f);
		// if (!ad_pe_ent.ad_part_velrand) ad_pe_ent.ad_part_velrand = '4 4 4';
		if (qvnot(E(ad_pe_ent)->ad_part_velrand))
		{
			QSETV3(ad_pe_ent, fld::ad_part_velrand, 462339, glm::vec3(4.0f, 4.0f, 4.0f));
		}
		// if (ad_CheckZeroVector(ad_pe_ent.ad_pemit_source.ad_part_vol)) ad_pe_ent.ad_part_vol = '8 8 8';
		t0 = qc::ad_CheckZeroVector(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vol) != 0.0f;
		if (QI(t0))
		{
			QSETV3(ad_pe_ent, fld::ad_part_vol, 462346, glm::vec3(8.0f, 8.0f, 8.0f));
			// else ad_pe_ent.ad_part_vol = ad_pe_ent.ad_pemit_source.ad_part_vol;
		}
		else
		{
			v0 = E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vol;
			QSETV3(ad_pe_ent, fld::ad_part_vol, 462351, v0);
			// if (ad_CheckZeroVector(ad_pe_ent.ad_pemit_source.ad_part_vel)) ad_pe_ent.ad_part_vel = '0 0 4';
		}
		t0 = qc::ad_CheckZeroVector(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vel) != 0.0f;
		if (QI(t0))
		{
			QSETV3(ad_pe_ent, fld::ad_part_vel, 462358, glm::vec3(0.0f, 0.0f, 4.0f));
			// else ad_pe_ent.ad_part_vel = ad_pe_ent.ad_pemit_source.ad_part_vel;
		}
		else
		{
			v0 = E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vel;
			QSETV3(ad_pe_ent, fld::ad_part_vel, 462363, v0);
			// if (!ad_pe_ent.ad_pemit_source.ad_wakeup_dist) ad_pe_ent.ad_wakeup_dist = 768; // Mid range distance
		}
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist))
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462368, 768.0f);
		}
		// ad_pe_ent.ad_wakeup_timer = 4;       // High timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462370, 4.0f);
		// if (!ad_pe_ent.ad_pemit_source.ad_spawn_base) ad_pe_ent.ad_spawn_base = 0.05; // Fast Spawn rate
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_spawn_base))
		{
			QSETF(ad_pe_ent, fld::ad_spawn_base, 462375, 0.0500000007f);
		}
		// if (ad_pe_ent.ad_spawn_base < 0.01) ad_pe_ent.ad_spawn_base = 0.01;   // Need minimum
		if (E(ad_pe_ent)->ad_spawn_base < 0.00999999978f)
		{
			QSETF(ad_pe_ent, fld::ad_spawn_base, 462380, 0.00999999978f);
		}
		// if (!ad_pe_ent.ad_pemit_source.ad_spawn_rand) ad_pe_ent.ad_spawn_rand = 0.1; // Spawn rate randomness
		if (!QI(E(E(ad_pe_ent)->ad_pemit_source)->ad_spawn_rand))
		{
			QSETF(ad_pe_ent, fld::ad_spawn_rand, 462385, 0.100000001f);
		}
		// ad_pe_ent.ad_dpp_vel = ad_pe_ent.ad_part_vel;
		QSETV3(ad_pe_ent, fld::ad_dpp_vel, 462388, E(ad_pe_ent)->ad_part_vel);
		// ad_pe_ent.ad_dpp_wait = 0.01;
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 462390, 0.00999999978f);
		// ad_pe_ent.ad_dpp_rnd = 0.1;
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462392, 0.100000001f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BOOK) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->MG3_BASE_HEALTH_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_BOOKRUNE1;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462398, G->ad_PART_BOOKRUNE1);
		// ad_pe_ent.ad_spr_name2 = ad_PART_BOOKRUNE2;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462400, G->ad_PART_BOOKRUNE2);
		// if (random()<0.5) ad_pe_ent.ad_spr_name3 = ad_PART_BOOKRUNE1;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462405, G->ad_PART_BOOKRUNE1);
			// else ad_pe_ent.ad_spr_name3 = ad_PART_BOOKRUNE2;
		}
		else
		{
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462408, G->ad_PART_BOOKRUNE2);
			// ad_pe_ent.ad_part_limit = 3;    // Very Low
		}
		QSETF(ad_pe_ent, fld::ad_part_limit, 462410, 3.0f);
		// ad_pe_ent.ad_part_life = 7;    // Long Life
		QSETF(ad_pe_ent, fld::ad_part_life, 462412, 7.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 10';   // Top of Book
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462414, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Fly up
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462416, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462418, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_velrot = 45;   // Velocity rotation - y + random(y)
		QSETF(ad_pe_ent, fld::ad_part_velrot, 462420, 45.0f);
		// ad_pe_ent.ad_part_vol = '1 1 0';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462422, glm::vec3(1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462424, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Close range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462426, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 8;   // High timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462428, 8.0f);
		// ad_pe_ent.ad_spawn_base = 2;    // Slow (runs all the time)
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462430, 2.0f);
		// ad_pe_ent.ad_spawn_rand = 1;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462432, 1.0f);
		// if (ad_pe_ent.ad_pemit_source.style == ad_MISCBOOK_BLUE) ad_pe_ent.ad_dpp_name = ad_DPP_BOOKBLUE;
		if (E(E(ad_pe_ent)->ad_pemit_source)->style == G->VR_ATT_DAGGER_)
		{
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462438, G->ad_DPP_BOOKBLUE);
			// else if (ad_pe_ent.ad_pemit_source.style == ad_MISCBOOK_RED) ad_pe_ent.ad_dpp_name = ad_DPP_BOOKRED;
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462445, G->ad_DPP_BOOKRED);
			// else ad_pe_ent.ad_dpp_name = ad_DPP_BOOKGOLD;
		}
		else
		{
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462448, G->ad_DPP_BOOKGOLD);
			// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		}
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 462450, 1.0f);
		// ad_pe_ent.ad_dpp_rnd = 2;     // Long pause
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462452, 2.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_OPENBOOK) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_BMODTYPE_BRICK6)
	{
		// if (random()<0.5) ad_pe_ent.ad_spr_name1 = ad_PART_BOOKRUNE1;
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462461, G->ad_PART_BOOKRUNE1);
			// else ad_pe_ent.ad_spr_name1 = ad_PART_BOOKRUNE2;
		}
		else
		{
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462464, G->ad_PART_BOOKRUNE2);
			// if (ad_pe_ent.ad_pemit_source.style == ad_MISCBOOK_BLUE) {
		}
		if (E(E(ad_pe_ent)->ad_pemit_source)->style == G->VR_ATT_DAGGER_)
		{
			// if (random() < 0.5) ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(ad_pe_ent, fld::ad_spr_name2, 462473, G->ad_PART_DOTMED_BLUE);
				// else ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_BLUE;
			}
			else
			{
				QSETI(ad_pe_ent, fld::ad_spr_name2, 462476, G->ad_PART_DOTSML_BLUE);
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_WHITE;
			}
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462478, G->ad_PART_DOTSML_WHITE);
			// ad_pe_ent.ad_dpp_name = ad_DPP_OPENBOOKBLUE;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462480, G->ad_DPP_OPENBOOKBLUE);
			// else if (ad_pe_ent.ad_pemit_source.style == ad_MISCBOOK_RED) {
		}
		else if (E(E(ad_pe_ent)->ad_pemit_source)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (random() < 0.5) ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(ad_pe_ent, fld::ad_spr_name2, 462490, G->ad_PART_DOTMED_RED);
				// else ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_RED;
			}
			else
			{
				QSETI(ad_pe_ent, fld::ad_spr_name2, 462493, G->ad_PART_DOTSML_RED);
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			}
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462495, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_dpp_name = ad_DPP_OPENBOOKRED;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462497, G->ad_DPP_OPENBOOKRED);
			// else {
			// if (random() < 0.5) ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_YELLOW;
		}
		else
		{
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETI(ad_pe_ent, fld::ad_spr_name2, 462503, G->ad_PART_DOTMED_YELLOW);
				// else ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_YELLOW;
			}
			else
			{
				QSETI(ad_pe_ent, fld::ad_spr_name2, 462506, G->ad_PART_DOTSML_YELLOW);
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			}
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462508, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_dpp_name = ad_DPP_OPENBOOKGOLD;
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462510, G->ad_DPP_OPENBOOKGOLD);
			// ad_pe_ent.ad_part_limit = 30;    // Average
		}
		QSETF(ad_pe_ent, fld::ad_part_limit, 462512, 30.0f);
		// ad_pe_ent.ad_part_life = 7;    // Long Life
		QSETF(ad_pe_ent, fld::ad_part_life, 462514, 7.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 4';   // Pages of Book
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462516, glm::vec3(0.0f, 0.0f, 4.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Fly up
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462518, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462520, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_velrot = 45;   // Velocity rotation - y + random(y)
		QSETF(ad_pe_ent, fld::ad_part_velrot, 462522, 45.0f);
		// ad_pe_ent.ad_part_vol = '8 8 0';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462524, glm::vec3(8.0f, 8.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462526, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Close range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462528, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 4;   // High timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462530, 4.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast (particles)
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462532, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.3;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462534, 0.300000012f);
		// ad_pe_ent.ad_dpp_wait = 0.5;    // Fast timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 462536, 0.5f);
		// ad_pe_ent.ad_dpp_rnd = 2;     // Long pause
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462538, 2.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_ELECTRIC) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_ELECTRIC)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462544, G->ad_PART_DOTMED_BLUE);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462546, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462548, G->ad_PART_DOTSML_BLUE);
		// ad_pe_ent.ad_part_limit = 100;   // Maximum particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462550, 100.0f);
		// ad_pe_ent.ad_part_life = 1;    // Short Lifetime
		QSETF(ad_pe_ent, fld::ad_part_life, 462552, 1.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462554, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_vel = '50 0 0';   // Speed of particles
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462556, glm::vec3(50.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_velrand = '0 0 16';  // Vertical wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462558, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vol = '8 8 8';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462560, glm::vec3(8.0f, 8.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462562, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462564, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 0.2;   // Small change on distance timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462566, 0.200000003f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462568, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462570, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_ELECTRIC;  // directional particle stream
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462572, G->ad_DPP_ELECTRIC);
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462574, 0.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FLAMET) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_ARC_SETTLE_)
	{
		// ad_pe_ent.ad_start_delay = 3 + (random()*8);
		t0 = qbi::random() * 8.0f;
		QSETF(ad_pe_ent, fld::ad_start_delay, 462583, 3.0f + t0);
		// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;  // Embers - Red/Yellow
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462585, G->ad_PART_TORCH1);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462587, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462589, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_part_limit = 8;    // Minimal amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462591, 8.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short Life
		QSETF(ad_pe_ent, fld::ad_part_life, 462593, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 12';   // Top of wood
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462595, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Fly up
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462597, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462599, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_vol = '1 1 0';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462601, glm::vec3(1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462603, 0.0f);
		// if (ad_pe_ent.ad_pemit_source.ad_wakeup_dist < 1) ad_pe_ent.ad_wakeup_dist = 384;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462609, 384.0f);
			// else ad_pe_ent.ad_wakeup_dist = ad_pe_ent.ad_pemit_source.ad_wakeup_dist;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462614, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
			// if (ad_pe_ent.ad_pemit_source.ad_wakeup_timer < 1) ad_pe_ent.ad_wakeup_timer = 8;
		}
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462620, 8.0f);
			// else ad_pe_ent.ad_wakeup_timer = ad_pe_ent.ad_pemit_source.ad_wakeup_timer;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462625, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// ad_pe_ent.ad_spawn_base = 0.25;   // Spawn rate base (runs all the time)
		}
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462627, 0.25f);
		// ad_pe_ent.ad_spawn_rand = 0.25;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462629, 0.25f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_FLAMET;  // smoke and particles floating up
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462631, G->ad_DPP_FLAMET);
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 462633, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FLAMES) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_FLAMES)
	{
		// ad_pe_ent.ad_start_delay = 3 + (random()*8);
		t0 = qbi::random() * 8.0f;
		QSETF(ad_pe_ent, fld::ad_start_delay, 462642, 3.0f + t0);
		// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;  // Embers - Red/Yellow
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462644, G->ad_PART_TORCH1);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462646, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462648, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_part_limit = 8;    // Minimal amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462650, 8.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short Life
		QSETF(ad_pe_ent, fld::ad_part_life, 462652, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // Bottom of flame
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462654, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Fly up
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462656, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462658, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_vol = '1 1 0';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462660, glm::vec3(1.0f, 1.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462662, 0.0f);
		// if (ad_pe_ent.ad_pemit_source.ad_wakeup_dist < 1) ad_pe_ent.ad_wakeup_dist = 384;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462668, 384.0f);
			// else ad_pe_ent.ad_wakeup_dist = ad_pe_ent.ad_pemit_source.ad_wakeup_dist;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462673, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
			// if (ad_pe_ent.ad_pemit_source.ad_wakeup_timer < 1) ad_pe_ent.ad_wakeup_timer = 6;
		}
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462679, 6.0f);
			// else ad_pe_ent.ad_wakeup_timer = ad_pe_ent.ad_pemit_source.ad_wakeup_timer;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462684, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// ad_pe_ent.ad_spawn_base = 0.25;   // Spawn rate base (runs all the time)
		}
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462686, 0.25f);
		// ad_pe_ent.ad_spawn_rand = 0.25;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462688, 0.25f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_FLAMES;  // smoke and particles floating up
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462690, G->ad_DPP_FLAMES);
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 462692, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FLAMEL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_PROP_BREAK_HEALTH_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_TORCH1;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462698, G->ad_PART_TORCH1);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462700, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462702, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_part_limit = 100;   // Large amount of active particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462704, 100.0f);
		// if (ad_pe_ent.ad_pemit_source.ad_part_life < 1) ad_pe_ent.ad_part_life = 8;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_part_life < 1.0f)
		{
			QSETF(ad_pe_ent, fld::ad_part_life, 462710, 8.0f);
			// else ad_pe_ent.ad_part_life = ad_pe_ent.ad_pemit_source.ad_part_life;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_part_life, 462715, E(E(ad_pe_ent)->ad_pemit_source)->ad_part_life);
			// ad_pe_ent.ad_part_ofs = '0 0 0';   // Bottom of flame
		}
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462717, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_vel = '0 0 12';   // Fly up
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462719, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 0';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462721, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_vol = '4 4 0';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462723, glm::vec3(4.0f, 4.0f, 0.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462725, 0.0f);
		// if (ad_pe_ent.ad_pemit_source.ad_wakeup_dist < 1) ad_pe_ent.ad_wakeup_dist = 768;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist < 1.0f)
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462731, 768.0f);
			// else ad_pe_ent.ad_wakeup_dist = ad_pe_ent.ad_pemit_source.ad_wakeup_dist;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462736, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
			// if (ad_pe_ent.ad_pemit_source.ad_wakeup_timer < 1) ad_pe_ent.ad_wakeup_timer = 1;
		}
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer < 1.0f)
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462742, 1.0f);
			// else ad_pe_ent.ad_wakeup_timer = ad_pe_ent.ad_pemit_source.ad_wakeup_timer;
		}
		else
		{
			QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462747, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
			// ad_pe_ent.ad_spawn_base = 0.05;   // Frequent (runs all the time)
		}
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462749, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462751, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_FLAMEL;  // smoke and particles floating up
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462753, G->ad_DPP_FLAMEL);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SKILL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->MIN_CHARMER_DISTANCE_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462759, G->ad_PART_DOTMED_RED);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462761, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462763, G->ad_PART_DOTSML_RED);
		// ad_pe_ent.ad_part_limit = 35;    // Maximum particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462765, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Long life
		QSETF(ad_pe_ent, fld::ad_part_life, 462767, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462769, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors(ad_pe_ent.ad_pemit_source.angles);
		QBUILTIN(qb::makevectors, E(E(ad_pe_ent)->ad_pemit_source)->angles);
		// ad_pe_ent.ad_part_vel = v_forward * 10; // Slow speed away from skill column
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462775, G->v_forward * 10.0f);
		// ad_pe_ent.ad_part_vol = '4 4 4';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462777, glm::vec3(4.0f, 4.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Volume wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462779, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462781, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462783, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Small change on distance timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462785, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462787, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462789, 0.200000003f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_SKILLPILLAR; // Directional particle stream
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462791, G->ad_DPP_SKILLPILLAR);
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462793, 0.0f);
		// ad_pe_ent.ad_dpp_vel = normalize(v_forward); // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		QSETV3(ad_pe_ent, fld::ad_dpp_vel, 462797, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BSKILL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_BSKILL)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462803, G->ad_PART_DOTMED_BLUE);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462805, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462807, G->ad_PART_DOTSML_BLUE);
		// ad_pe_ent.ad_part_limit = 35;    // Maximum particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462809, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Long life
		QSETF(ad_pe_ent, fld::ad_part_life, 462811, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462813, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors(ad_pe_ent.ad_pemit_source.angles);
		QBUILTIN(qb::makevectors, E(E(ad_pe_ent)->ad_pemit_source)->angles);
		// ad_pe_ent.ad_part_vel = v_forward * 10; // Slow speed away from skill column
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462819, G->v_forward * 10.0f);
		// ad_pe_ent.ad_part_vol = '4 4 4';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462821, glm::vec3(4.0f, 4.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Volume wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462823, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462825, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462827, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Small change on distance timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462829, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462831, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462833, 0.200000003f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_BSKILLPILLAR; // Directional particle stream
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462835, G->ad_DPP_BSKILLPILLAR);
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462837, 0.0f);
		// ad_pe_ent.ad_dpp_vel = normalize(v_forward); // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		QSETV3(ad_pe_ent, fld::ad_dpp_vel, 462841, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_GSKILL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_GSKILL)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462847, G->ad_PART_DOTSML_GREEN);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462849, G->ad_PART_DOTMED_GREEN);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462851, G->ad_PART_DOTSML_YELLOW);
		// ad_pe_ent.ad_part_limit = 35;    // Maximum particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462853, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Long life
		QSETF(ad_pe_ent, fld::ad_part_life, 462855, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462857, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors(ad_pe_ent.ad_pemit_source.angles);
		QBUILTIN(qb::makevectors, E(E(ad_pe_ent)->ad_pemit_source)->angles);
		// ad_pe_ent.ad_part_vel = v_forward * 10; // Slow speed away from skill column
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462863, G->v_forward * 10.0f);
		// ad_pe_ent.ad_part_vol = '4 4 4';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462865, glm::vec3(4.0f, 4.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Volume wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462867, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462869, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462871, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Small change on distance timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462873, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462875, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462877, 0.200000003f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_GSKILLPILLAR; // Directional particle stream
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462879, G->ad_DPP_GSKILLPILLAR);
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462881, 0.0f);
		// ad_pe_ent.ad_dpp_vel = normalize(v_forward); // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		QSETV3(ad_pe_ent, fld::ad_dpp_vel, 462885, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_PSKILL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_PSKILL)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 462891, G->ad_PART_DOTSML_PURP);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 462893, G->ad_PART_DOTMED_PURP);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 462895, G->ad_PART_DOTSML_PURP);
		// ad_pe_ent.ad_part_limit = 35;    // Maximum particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 462897, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Long life
		QSETF(ad_pe_ent, fld::ad_part_life, 462899, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462901, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors(ad_pe_ent.ad_pemit_source.angles);
		QBUILTIN(qb::makevectors, E(E(ad_pe_ent)->ad_pemit_source)->angles);
		// ad_pe_ent.ad_part_vel = v_forward * 10; // Slow speed away from skill column
		QSETV3(ad_pe_ent, fld::ad_part_vel, 462907, G->v_forward * 10.0f);
		// ad_pe_ent.ad_part_vol = '4 4 4';   // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462909, glm::vec3(4.0f, 4.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Volume wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462911, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462913, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Long range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462915, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Small change on distance timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462917, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.01;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462919, 0.00999999978f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462921, 0.200000003f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_PSKILLPILLAR; // Directional particle stream
		QSETI(ad_pe_ent, fld::ad_dpp_name, 462923, G->ad_DPP_PSKILLPILLAR);
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 462925, 0.0f);
		// ad_pe_ent.ad_dpp_vel = normalize(v_forward); // Particle direction
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		QSETV3(ad_pe_ent, fld::ad_dpp_vel, 462929, QV(OFS_RETURN));
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_ALTAR) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_ALTAR)
	{
		// if (ad_pe_ent.ad_pemit_source.cnt == 1) {
		if (E(E(ad_pe_ent)->ad_pemit_source)->cnt == 1.0f)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462939, G->ad_PART_DOTMED_GREY);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462941, G->ad_PART_DOTSML_WHITE);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462943, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_dpp_name = ad_DPP_ALTARGREY; // floating upwards
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462945, G->ad_DPP_ALTARGREY);
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_RED;
		}
		else
		{
			QSETI(ad_pe_ent, fld::ad_spr_name1, 462948, G->ad_PART_DOTMED_RED);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 462950, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_RED;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 462952, G->ad_PART_DOTSML_RED);
			// ad_pe_ent.ad_dpp_name = ad_DPP_ALTARRED;  // floating upwards
			QSETI(ad_pe_ent, fld::ad_dpp_name, 462954, G->ad_DPP_ALTARRED);
			// ad_pe_ent.ad_part_limit = 100;   // Maximum particles
		}
		QSETF(ad_pe_ent, fld::ad_part_limit, 462956, 100.0f);
		// ad_pe_ent.ad_part_life = 5;    // Long life
		QSETF(ad_pe_ent, fld::ad_part_life, 462958, 5.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 0';   // center of target object
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 462960, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (ad_CheckZeroVector(ad_pe_ent.ad_pemit_source.ad_part_vel)) ad_pe_ent.ad_part_vel = '0 0 12';
		t0 = qc::ad_CheckZeroVector(E(E(ad_pe_ent)->ad_pemit_source)->ad_part_vel) != 0.0f;
		if (QI(t0))
		{
			QSETV3(ad_pe_ent, fld::ad_part_vel, 462967, glm::vec3(0.0f, 0.0f, 12.0f));
		}
		// ad_pe_ent.ad_part_velrand = '4 4 12';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 462969, glm::vec3(4.0f, 4.0f, 12.0f));
		// ad_pe_ent.ad_part_vol = '64 64 0';  // Volume (X/Y/Z)
		QSETV3(ad_pe_ent, fld::ad_part_vol, 462971, glm::vec3(64.0f, 64.0f, 0.0f));
		// if (ad_pe_ent.ad_pemit_source.t_length > 0)
		if (E(E(ad_pe_ent)->ad_pemit_source)->t_length > 0.0f)
		{
			// ad_pe_ent.ad_part_vol_x = ad_pe_ent.ad_pemit_source.t_length;
			QSETF(ad_pe_ent, fld::ad_part_vol, 462979, E(E(ad_pe_ent)->ad_pemit_source)->t_length);
		}
		// if (ad_pe_ent.ad_pemit_source.t_width > 0)
		if (E(E(ad_pe_ent)->ad_pemit_source)->t_width > 0.0f)
		{
			// ad_pe_ent.ad_part_vol_y = ad_pe_ent.ad_pemit_source.t_width;
			QSETF(ad_pe_ent, fld::ad_part_vol_y, 462987, E(E(ad_pe_ent)->ad_pemit_source)->t_width);
		}
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 462989, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Close range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 462991, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 4;   // High timer
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 462993, 4.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 462995, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 462997, 0.100000001f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SMOKE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_TD_FROM_)
	{
		// ad_pe_ent.ad_dpp_only = ad_TRUE;
		QSETF(ad_pe_ent, fld::ad_dpp_only, 463003, G->TRUE_);
		// if (ad_pe_ent.ad_pemit_source.ad_exactskin == 0) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEGREY1;
		switch (qcpp_case(E(E(ad_pe_ent)->ad_pemit_source)->ad_exactskin))
		{
		case 0:
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463009, G->ad_DPP_VELSMOKEGREY1);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 1) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEGREY2;
			break;
		case 1:
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463016, G->ad_DPP_VELSMOKEGREY2);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 2) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEWHITE;
			break;
		case 2:
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463023, G->ad_DPP_VELSMOKEWHITE);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 3) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKETOXIC;
			break;
		case 3:
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463030, G->ad_DPP_VELSMOKETOXIC);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 4) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEGREEN;
			break;
		case 4:
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463037, G->ad_DPP_VELSMOKEGREEN);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 5) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEPURPLE;
			break;
		case 5:
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463044, G->ad_DPP_VELSMOKEPURPLE);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 6) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKERED;
			break;
		case 6:
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463051, G->ad_DPP_VELSMOKERED);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 7) ad_pe_ent.ad_dpp_name = ad_DPP_VELSMOKEFIRE;
			break;
		case 7:
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463058, G->ad_DPP_VELSMOKEFIRE);
			break;
		}
		// ad_pe_ent.ad_dpp_rnd = ad_pe_ent.ad_pemit_source.delay;
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 463062, E(E(ad_pe_ent)->ad_pemit_source)->delay);
		// ad_pe_ent.ad_dpp_wait = ad_pe_ent.ad_pemit_source.wait;
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 463066, E(E(ad_pe_ent)->ad_pemit_source)->wait);
		// ad_pe_ent.ad_dpp_vel = ad_pe_ent.ad_pemit_source.movedir * ad_pe_ent.ad_pemit_source.height;
		v0 = E(E(ad_pe_ent)->ad_pemit_source)->movedir;
		v0 = v0 * E(E(ad_pe_ent)->ad_pemit_source)->height;
		QSETV3(ad_pe_ent, fld::ad_dpp_vel, 463073, v0);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_RESPAWN) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_SHOVE_MINSPEED_)
	{
		// ad_pe_ent.ad_start_delay = 0.1;   // Particle emitter start delay
		QSETF(ad_pe_ent, fld::ad_start_delay, 463079, 0.100000001f);
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_YELLOW;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463081, G->ad_PART_DOTSML_YELLOW);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463083, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463085, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 25;    // Variable, depends on spawn rate
		QSETF(ad_pe_ent, fld::ad_part_limit, 463087, 25.0f);
		// ad_pe_ent.ad_part_life = 1;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463089, 1.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 1';   // Custom for each item
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463091, glm::vec3(0.0f, 0.0f, 1.0f));
		// ad_pe_ent.ad_part_vel = '0 0 10';   // Slowly move upwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463093, glm::vec3(0.0f, 0.0f, 10.0f));
		// ad_pe_ent.ad_part_vol = '16 16 0';  // Flat base of model
		QSETV3(ad_pe_ent, fld::ad_part_vol, 463095, glm::vec3(16.0f, 16.0f, 0.0f));
		// if (ad_pe_ent.ad_pemit_source.ad_bbmaxs_x > 0) ad_pe_ent.ad_part_vol_x = ad_pe_ent.ad_pemit_source.ad_bbmaxs_x;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.x > 0.0f)
		{
			QSETF(ad_pe_ent, fld::ad_part_vol, 463103, E(E(ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.x);
		}
		// if (ad_pe_ent.ad_pemit_source.ad_bbmaxs_y > 0) ad_pe_ent.ad_part_vol_y = ad_pe_ent.ad_pemit_source.ad_bbmaxs_y;
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.y > 0.0f)
		{
			QSETF(ad_pe_ent, fld::ad_part_vol_y, 463111, E(E(ad_pe_ent)->ad_pemit_source)->ad_bbmaxs.y);
		}
		// ad_pe_ent.ad_part_velrand = '4 4 6';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 463113, glm::vec3(4.0f, 4.0f, 6.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Inside volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463115, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463117, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463119, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463121, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463123, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_RESPAWN;  // Particles floating up, starts slow
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463125, G->ad_DPP_RESPAWN);
		// ad_pe_ent.ad_dpp_rnd = 0;     // NO Random time multiplier
		QSETF(ad_pe_ent, fld::ad_dpp_rnd, 463127, 0.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_MEGAH) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_MEGAH)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463133, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463135, G->ad_PART_DOTMED_RED);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463137, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463139, 75.0f);
		// ad_pe_ent.ad_part_life = 3.5;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463141, 3.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to the top of the key
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463143, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '12 12 4';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463145, glm::vec3(12.0f, 12.0f, 4.0f));
		// ad_pe_ent.ad_part_velrand = '0 0 8';  // Slight wobble
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 463147, glm::vec3(0.0f, 0.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463149, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463151, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463153, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463155, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463157, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_MEGAH;  // Particles drifting out from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463159, G->ad_DPP_MEGAH);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_ARMOR) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->BOT_PARRY_NEAR_)
	{
		// if (ad_pe_ent.ad_pemit_source.items & ad_IT_ARMOR1) {
		if ((float)((int)E(E(ad_pe_ent)->ad_pemit_source)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_LGREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463170, G->ad_PART_DOTSML_LGREEN);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_LGREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463172, G->ad_PART_DOTMED_LGREEN);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463174, G->ad_PART_DOTSML_GREY);
			// ad_pe_ent.ad_dpp_name = ad_DPP_ARMOR1; // Green particles + smoke
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463176, G->ad_DPP_ARMOR1);
			// else if (ad_pe_ent.ad_pemit_source.items & ad_IT_ARMOR2) {
		}
		else if ((float)((int)E(E(ad_pe_ent)->ad_pemit_source)->items & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// if (ad_pe_ent.ad_pemit_source.spawnflags & ad_ARMOR_BLUE) {
			if ((float)((int)E(E(ad_pe_ent)->ad_pemit_source)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
				QSETI(ad_pe_ent, fld::ad_spr_name1, 463189, G->ad_PART_DOTSML_BLUE);
				// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
				QSETI(ad_pe_ent, fld::ad_spr_name2, 463191, G->ad_PART_DOTMED_BLUE);
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
				QSETI(ad_pe_ent, fld::ad_spr_name3, 463193, G->ad_PART_DOTSML_GREY);
				// ad_pe_ent.ad_dpp_name = ad_DPP_ARMOR2BLUE;// Blue particles + smoke
				QSETI(ad_pe_ent, fld::ad_dpp_name, 463195, G->ad_DPP_ARMOR2BLUE);
				// else {
				// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_YELLOW;
			}
			else
			{
				QSETI(ad_pe_ent, fld::ad_spr_name1, 463198, G->ad_PART_DOTSML_YELLOW);
				// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_YELLOW;
				QSETI(ad_pe_ent, fld::ad_spr_name2, 463200, G->ad_PART_DOTMED_YELLOW);
				// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
				QSETI(ad_pe_ent, fld::ad_spr_name3, 463202, G->ad_PART_DOTSML_GOLD);
				// ad_pe_ent.ad_dpp_name = ad_DPP_ARMOR2; // Yellow particles + smoke
				QSETI(ad_pe_ent, fld::ad_dpp_name, 463204, G->ad_DPP_ARMOR2);
				// else {
				// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_RED;
			}
		}
		else
		{
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463207, G->ad_PART_DOTSML_RED);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463209, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTMED_RED;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463211, G->ad_PART_DOTMED_RED);
			// ad_pe_ent.ad_dpp_name = ad_DPP_ARMOR3; // Red particles + smoke
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463213, G->ad_DPP_ARMOR3);
			// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		}
		QSETF(ad_pe_ent, fld::ad_part_limit, 463215, 50.0f);
		// ad_pe_ent.ad_part_life = 2.75;   // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463217, 2.75f);
		// ad_pe_ent.ad_part_ofs = '0 0 24';   // Move up to middle of Suit
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463219, glm::vec3(0.0f, 0.0f, 24.0f));
		// ad_pe_ent.ad_part_vel = '6 6 4';   // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463221, glm::vec3(6.0f, 6.0f, 4.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 463223, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463225, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463227, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463229, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463231, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.2;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463233, 0.200000003f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYSILVER) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->TOOCLOSE_CHARMER_DISTANCE_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463239, G->ad_PART_DOTSML_BLUE);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463241, G->ad_PART_DOTSML_BLUE);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463243, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463245, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463247, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463249, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463251, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463253, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463255, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463257, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463259, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463261, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYSILVER; // Blue particles from top of key
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463263, G->ad_DPP_KEYSILVER);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYGOLD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_KEYGOLD)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463269, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463271, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463273, G->ad_PART_DOTSML_YELLOW);
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463275, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463277, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463279, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463281, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463283, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463285, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463287, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463289, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463291, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYGOLD;  // Yellow particles from top of key
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463293, G->ad_DPP_KEYGOLD);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYRED) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_KEYRED)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463299, G->ad_PART_DOTSML_RED);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463301, G->ad_PART_DOTMED_RED);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463303, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463305, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463307, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463309, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463311, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463313, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463315, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463317, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463319, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463321, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYRED;  // Red particles from top of key
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463323, G->ad_DPP_KEYRED);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYGREEN) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_KEYGREEN)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463329, G->ad_PART_DOTSML_GREEN);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463331, G->ad_PART_DOTMED_GREEN);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463333, G->ad_PART_DOTSML_YELLOW);
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463335, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463337, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463339, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463341, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463343, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463345, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463347, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463349, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463351, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYGREEN;  // Green particles from top of key
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463353, G->ad_DPP_KEYGREEN);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYPURPLE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_HANDGUARD_MAIN_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463359, G->ad_PART_DOTSML_PURP);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463361, G->ad_PART_DOTMED_PURP);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463363, G->ad_PART_DOTSML_PURP);
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463365, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463367, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463369, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463371, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463373, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463375, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463377, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463379, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463381, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYPURPLE; // Purple particles from top of key
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463383, G->ad_DPP_KEYPURPLE);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_KEYWHITE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_KEYWHITE)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463389, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463391, G->ad_PART_DOTMED_GREY);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463393, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463395, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463397, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to the top of the key
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463399, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463401, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463403, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463405, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463407, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463409, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463411, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_KEYWHITE;  // White particles from top of key
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463413, G->ad_DPP_KEYWHITE);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SIGIL) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_SA_BEHIND_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463419, G->ad_PART_DOTMED_PURP);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463421, G->ad_PART_DOTSML_PURP);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463423, G->ad_PART_DOTSML_PURP);
		// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463425, 50.0f);
		// ad_pe_ent.ad_part_life = 1.5;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463427, 1.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center of sigil
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463429, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '8 8 16';   // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463431, glm::vec3(8.0f, 8.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463433, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463435, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463437, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463439, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463441, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_SIGIL;  // Purple particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463443, G->ad_DPP_SIGIL);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BACKPACK) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_BACKPACK)
	{
		// if (ad_pe_ent.ad_pemit_source.ad_exactskin == 1) {
		switch (qcpp_case(E(E(ad_pe_ent)->ad_pemit_source)->ad_exactskin))
		{
		case 1:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463453, G->ad_PART_DOTSML_GREEN);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463455, G->ad_PART_DOTMED_GREEN);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463457, G->ad_PART_DOTSML_GREEN);
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKG; // Green
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463459, G->ad_DPP_BACKPACKG);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 2) {
			break;
		case 2:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463466, G->ad_PART_DOTSML_BLUE);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463468, G->ad_PART_DOTMED_BLUE);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463470, G->ad_PART_DOTSML_GREY);
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKB; // Blue
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463472, G->ad_DPP_BACKPACKB);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 3) {
			break;
		case 3:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_RED;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463479, G->ad_PART_DOTSML_RED);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463481, G->ad_PART_DOTMED_RED);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463483, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKR; // Red
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463485, G->ad_DPP_BACKPACKR);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 4) {
			break;
		case 4:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463492, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_GOLD;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463494, G->ad_PART_DOTSML_GOLD);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463496, G->ad_PART_DOTSML_YELLOW);
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKY; // Yellow
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463498, G->ad_DPP_BACKPACKY);
			// else if (ad_pe_ent.ad_pemit_source.ad_exactskin == 5) {
			break;
		case 5:
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463505, G->ad_PART_DOTSML_GREEN);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463507, G->ad_PART_DOTMED_GREEN);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463509, G->ad_PART_DOTSML_YELLOW);
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACKG; // Green
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463511, G->ad_DPP_BACKPACKG);
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_GREY;
			break;
		default:
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463514, G->ad_PART_DOTMED_GREY);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463516, G->ad_PART_DOTSML_WHITE);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463518, G->ad_PART_DOTSML_GREY);
			// ad_pe_ent.ad_dpp_name = ad_DPP_BACKPACK;  // Default Grey/White
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463520, G->ad_DPP_BACKPACK);
			// ad_pe_ent.ad_part_limit = 50;    // High Amount of particles
			break;
		}
		QSETF(ad_pe_ent, fld::ad_part_limit, 463522, 50.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463524, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 12';   // Middle of pack
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463526, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463528, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463530, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463532, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463534, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463536, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463538, 0.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SUIT) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->MAX_CHARMER_DISTANCE_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463544, G->ad_PART_DOTSML_GREEN);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463546, G->ad_PART_DOTMED_GREEN);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463548, G->ad_PART_DOTSML_YELLOW);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463550, 75.0f);
		// ad_pe_ent.ad_part_life = 2.75;   // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463552, 2.75f);
		// ad_pe_ent.ad_part_ofs = '0 0 28';   // Move up to belt of Suit (chest=32)
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463554, glm::vec3(0.0f, 0.0f, 28.0f));
		// ad_pe_ent.ad_part_vel = '8 8 3';   // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463556, glm::vec3(8.0f, 8.0f, 3.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 463558, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463560, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463562, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463564, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463566, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463568, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_SUIT;   // Green/Yellow particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463570, G->ad_DPP_SUIT);
		// ad_pe_ent.ad_dpp_wait = 0.5;    // Slow timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 463572, 0.5f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_PENT) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_PENT)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463578, G->ad_PART_DOTSML_RED);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463580, G->ad_PART_DOTMED_RED);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463582, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463584, 75.0f);
		// ad_pe_ent.ad_part_life = 2.5;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463586, 2.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center of Pent
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463588, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '12 12 12';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463590, glm::vec3(12.0f, 12.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463592, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463594, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463596, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463598, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463600, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_PENT;   // Red/Gold particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463602, G->ad_DPP_PENT);
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 463604, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SRING) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_SRING)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_YELLOW;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463610, G->ad_PART_DOTSML_YELLOW);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463612, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463614, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 35;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463616, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463618, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 6';   // Move up to the top of the amulet
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463620, glm::vec3(0.0f, 0.0f, 6.0f));
		// ad_pe_ent.ad_part_vel = '8 8 3';   // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463622, glm::vec3(8.0f, 8.0f, 3.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 -12'; // Move downwards
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 463624, glm::vec3(0.0f, 0.0f, -12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463626, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463628, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463630, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463632, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463634, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_SRING;  // White/Gold particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463636, G->ad_DPP_SRING);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_QUAD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_QUAD)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463642, G->ad_PART_DOTMED_BLUE);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463644, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463646, G->ad_PART_DOTSML_BLUE);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463648, 75.0f);
		// ad_pe_ent.ad_part_life = 1.5;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463650, 1.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center of quad
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463652, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '10 10 16';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463654, glm::vec3(10.0f, 10.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463656, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463658, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463660, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463662, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463664, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_QUAD;   // Blue/White particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463666, G->ad_DPP_QUAD);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_TOMEOFP) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463672, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_YELLOW;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463674, G->ad_PART_DOTSML_YELLOW);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463676, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463678, 75.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463680, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Lower part of book
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463682, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '16 16 8';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463684, glm::vec3(16.0f, 16.0f, 8.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 -4';  // Move downward
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 463686, glm::vec3(0.0f, 0.0f, -4.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463688, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463690, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463692, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463694, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.05;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463696, 0.0500000007f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_TOMEOFP;  // Yellow particles
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463698, G->ad_DPP_TOMEOFP);
		// ad_pe_ent.ad_dpp_wait = 0.5;    // Slow timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 463700, 0.5f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_SHARP) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->QVR_CFX_INTO_GUN_)
	{
		// if (ad_pe_ent.ad_pemit_source.ad_exactskin == 1) {
		if (E(E(ad_pe_ent)->ad_pemit_source)->ad_exactskin == 1.0f)
		{
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463710, G->ad_PART_DOTSML_GREEN);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_GREEN;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463712, G->ad_PART_DOTMED_GREEN);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_YELLOW;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463714, G->ad_PART_DOTSML_YELLOW);
			// ad_pe_ent.ad_dpp_name = ad_DPP_SHARPG; // Green particles from center
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463716, G->ad_DPP_SHARPG);
			// else {
			// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_PURP;
		}
		else
		{
			QSETI(ad_pe_ent, fld::ad_spr_name1, 463719, G->ad_PART_DOTMED_PURP);
			// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_PURP;
			QSETI(ad_pe_ent, fld::ad_spr_name2, 463721, G->ad_PART_DOTSML_PURP);
			// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
			QSETI(ad_pe_ent, fld::ad_spr_name3, 463723, G->ad_PART_DOTSML_GREY);
			// ad_pe_ent.ad_dpp_name = ad_DPP_SHARP; // Purple particles from center
			QSETI(ad_pe_ent, fld::ad_dpp_name, 463725, G->ad_DPP_SHARP);
			// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		}
		QSETF(ad_pe_ent, fld::ad_part_limit, 463727, 75.0f);
		// ad_pe_ent.ad_part_life = 1.5;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463729, 1.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463731, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '10 10 16';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463733, glm::vec3(10.0f, 10.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463735, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463737, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463739, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463741, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463743, 0.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_PIERCE) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_THROW_MISSILE_SPEED_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTMED_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463749, G->ad_PART_DOTMED_PURP);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_PURP;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463751, G->ad_PART_DOTSML_PURP);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463753, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463755, 75.0f);
		// ad_pe_ent.ad_part_life = 1.5;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463757, 1.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to center
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463759, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_vel = '8 8 4';   // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463761, glm::vec3(8.0f, 8.0f, 4.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 463763, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463765, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463767, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463769, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463771, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463773, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_PIERCE;  // Purple particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463775, G->ad_DPP_PIERCE);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_LAVASHIELD) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->VR_WALLTORCH_KNOCK_SPEED_)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463781, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463783, G->ad_PART_DOTMED_RED);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463785, G->ad_PART_DOTSML_RED);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463787, 75.0f);
		// ad_pe_ent.ad_part_life = 3;    // Medium life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463789, 3.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 16';   // Move up to middle of shield
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463791, glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 463793, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_velrand = '4 4 8';  // Slight wobble as moving up
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 463795, glm::vec3(4.0f, 4.0f, 8.0f));
		// ad_pe_ent.ad_part_vol = '8 8 16';   // Tall volume
		QSETV3(ad_pe_ent, fld::ad_part_vol, 463797, glm::vec3(8.0f, 8.0f, 16.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_VOL; // Volume
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463799, 0.0f);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463801, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463803, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.05;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463805, 0.0500000007f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463807, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_LAVASHIELD; // Particles drifting out from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463809, G->ad_DPP_LAVASHIELD);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_AIRTANK) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_DEF_JUMPHEIGHT)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463815, G->ad_PART_DOTSML_BLUE);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463817, G->ad_PART_DOTMED_BLUE);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463819, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463821, 75.0f);
		// ad_pe_ent.ad_part_life = 2.75;   // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463823, 2.75f);
		// ad_pe_ent.ad_part_ofs = '0 0 20';   // Move up to mouth piece
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463825, glm::vec3(0.0f, 0.0f, 20.0f));
		// ad_pe_ent.ad_part_vel = '8 8 3';   // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463827, glm::vec3(8.0f, 8.0f, 3.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 12';  // Move upwards
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 463829, glm::vec3(0.0f, 0.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463831, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463833, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463835, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463837, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463839, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_AIRTANK;  // Blue/White particles raising up
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463841, G->ad_DPP_AIRTANK);
		// ad_pe_ent.ad_dpp_wait = 0.5;    // Slow timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 463843, 0.5f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BLASTBELT) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_BLASTBELT)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463849, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_BLUE;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463851, G->ad_PART_DOTMED_BLUE);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463853, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463855, 75.0f);
		// ad_pe_ent.ad_part_life = 2.5;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463857, 2.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 8';   // Move up to center of Belt
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463859, glm::vec3(0.0f, 0.0f, 8.0f));
		// ad_pe_ent.ad_part_vel = '12 12 12';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463861, glm::vec3(12.0f, 12.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463863, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463865, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463867, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463869, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463871, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_BLASTBELT; // Blue/Silver particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463873, G->ad_DPP_BLASTBELT);
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 463875, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_BLASTBELT2) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_BLASTBELT2)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_GREY;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463881, G->ad_PART_DOTSML_GREY);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTMED_RED;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463883, G->ad_PART_DOTMED_RED);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463885, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 75;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463887, 75.0f);
		// ad_pe_ent.ad_part_life = 2.5;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463889, 2.5f);
		// ad_pe_ent.ad_part_ofs = '0 0 8';   // Move up to center of Belt
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463891, glm::vec3(0.0f, 0.0f, 8.0f));
		// ad_pe_ent.ad_part_vel = '12 12 12';  // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463893, glm::vec3(12.0f, 12.0f, 12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463895, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463897, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463899, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463901, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463903, 0.0f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_BLASTBELT2; // Red/Yellow particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463905, G->ad_DPP_BLASTBELT2);
		// ad_pe_ent.ad_dpp_wait = 1;    // Slow timer
		QSETF(ad_pe_ent, fld::ad_dpp_wait, 463907, 1.0f);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_JUMPBOOTS) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->ad_PARTICLE_STYLE_JUMPBOOTS)
	{
		// ad_pe_ent.ad_spr_name1 = ad_PART_DOTSML_YELLOW;
		QSETI(ad_pe_ent, fld::ad_spr_name1, 463913, G->ad_PART_DOTSML_YELLOW);
		// ad_pe_ent.ad_spr_name2 = ad_PART_DOTSML_WHITE;
		QSETI(ad_pe_ent, fld::ad_spr_name2, 463915, G->ad_PART_DOTSML_WHITE);
		// ad_pe_ent.ad_spr_name3 = ad_PART_DOTSML_GOLD;
		QSETI(ad_pe_ent, fld::ad_spr_name3, 463917, G->ad_PART_DOTSML_GOLD);
		// ad_pe_ent.ad_part_limit = 35;    // High Amount of particles
		QSETF(ad_pe_ent, fld::ad_part_limit, 463919, 35.0f);
		// ad_pe_ent.ad_part_life = 2;    // Short life time
		QSETF(ad_pe_ent, fld::ad_part_life, 463921, 2.0f);
		// ad_pe_ent.ad_part_ofs = '0 0 6';   // Move up to the top of the boots
		QSETV3(ad_pe_ent, fld::ad_part_ofs, 463923, glm::vec3(0.0f, 0.0f, 6.0f));
		// ad_pe_ent.ad_part_vel = '8 8 3';   // Speed of particles outwards
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463925, glm::vec3(8.0f, 8.0f, 3.0f));
		// ad_pe_ent.ad_part_velbase = '0 0 -12'; // Move downwards
		QSETV3(ad_pe_ent, fld::ad_part_velbase, 463927, glm::vec3(0.0f, 0.0f, -12.0f));
		// ad_pe_ent.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER; // Explosion
		QSETF(ad_pe_ent, fld::ad_part_veltype, 463929, G->AID_LAVA_NAILS_);
		// ad_pe_ent.ad_wakeup_dist = 768;   // Mid range distance
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463931, 768.0f);
		// ad_pe_ent.ad_wakeup_timer = 1;   // Medium timer (runs all the time)
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463933, 1.0f);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Fast Spawn rate
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463935, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0.1;   // Spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463937, 0.100000001f);
		// ad_pe_ent.ad_dpp_name = ad_DPP_JBOOTS;  // White/Gold particles from center
		QSETI(ad_pe_ent, fld::ad_dpp_name, 463939, G->ad_DPP_JBOOTS);
		// else if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_WEATHER) {
	}
	else if (E(ad_pe_ent)->ad_part_style == G->AID_LAVA_NAILS_)
	{
		// ad_pe_ent.ad_part_limit = ad_pe_ent.ad_pemit_source.count;
		QSETF(ad_pe_ent, fld::ad_part_limit, 463947, E(E(ad_pe_ent)->ad_pemit_source)->count);
		// ad_pe_ent.ad_part_vel = '0 0 0';
		QSETV3(ad_pe_ent, fld::ad_part_vel, 463949, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_ent.ad_part_vel_z = ad_pe_ent.ad_pemit_source.speed;
		QSETF(ad_pe_ent, fld::ad_part_vel_z, 463953, E(E(ad_pe_ent)->ad_pemit_source)->speed);
		// ad_pe_ent.ad_part_velrand = ad_pe_ent.ad_pemit_source.v_angle;
		v0 = E(E(ad_pe_ent)->ad_pemit_source)->v_angle;
		QSETV3(ad_pe_ent, fld::ad_part_velrand, 463957, v0);
		// ad_pe_ent.ad_wakeup_dist = ad_pe_ent.ad_pemit_source.ad_wakeup_dist;
		QSETF(ad_pe_ent, fld::ad_wakeup_dist, 463961, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_dist);
		// ad_pe_ent.ad_wakeup_timer = ad_pe_ent.ad_pemit_source.ad_wakeup_timer;
		QSETF(ad_pe_ent, fld::ad_wakeup_timer, 463965, E(E(ad_pe_ent)->ad_pemit_source)->ad_wakeup_timer);
		// ad_pe_ent.ad_spawn_base = 0.1;   // Default timer
		QSETF(ad_pe_ent, fld::ad_spawn_base, 463967, 0.100000001f);
		// ad_pe_ent.ad_spawn_rand = 0;    // No spawn rate randomness
		QSETF(ad_pe_ent, fld::ad_spawn_rand, 463969, 0.0f);
		// else {
		// dprint("\b[PEMITTER]\b Style no ("); dprint(ftos(ad_pe_ent.ad_part_style));
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67515, ".......... Style no ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_pe_ent)->ad_part_style));
		// dprint(") not valid!\n");
		QBUILTIN(qb::dprint, QSTR(67516, ") not valid!\n"));
		// ad_pe_ent.ad_part_style = ad_PARTICLE_STYLE_EMPTY; // empty definition
		QSETF(ad_pe_ent, fld::ad_part_style, 463980, 0.0f);
		// ad_spawn_marker(ad_pe_ent.origin, ad_SPNMARK_YELLOW);// Visual problem
		qc::ad_spawn_marker(E(ad_pe_ent)->origin, G->cVR_OffHand);
		// return ad_pe_ent.ad_part_style;
	}
	return QRET(E(ad_pe_ent)->ad_part_style);
}

// ad/ad_part_emitter.qc:1025
void ad_misc_particle_off (int ad_pe_ent)
{
	QCPP_ENTERF(10053, 3);
	// if (ad_pe_ent.ad_classtype != ad_CT_PARTICLEEMIT) return;
	if (E(ad_pe_ent)->ad_classtype != G->ad_CT_PARTICLEEMIT)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_pe_ent.state == ad_STATE_OFF) return;
	if (E(ad_pe_ent)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_pe_ent.state == ad_STATE_SETUP) {
	if (E(ad_pe_ent)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// ad_pe_ent.spawnflags = ad_PARTICLE_START_OFF;
		QSETF(ad_pe_ent, fld::spawnflags, 463998, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_pe_ent.state = ad_STATE_OFF;
	QSETF(ad_pe_ent, fld::state, 464001, G->VR_ATT_DAGGER_);
	// ad_pe_ent.ad_estate = ad_ESTATE_OFF;
	QSETF(ad_pe_ent, fld::ad_estate, 464003, G->VR_ATT_DAGGER_);
	// if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_FCIRCLE) {
	if (E(ad_pe_ent)->ad_part_style == G->VR_MELEE_JUMP_)
	{
		// ad_particle_ring(ad_pe_ent.origin, '0 0 4', '4 4 16', ad_pe_ent.ad_part_vol_x+8, ad_pe_ent.ad_part_limit, ad_pe_ent.ad_part_life, 4 );
		qc::ad_particle_ring(E(ad_pe_ent)->origin, glm::vec3(0.0f, 0.0f, 4.0f), glm::vec3(4.0f, 4.0f, 16.0f), E(ad_pe_ent)->ad_part_vol.x + 8.0f, E(ad_pe_ent)->ad_part_limit, E(ad_pe_ent)->ad_part_life, 4.0f);
		// ad_particle_ring(ad_pe_ent.origin, '0 0 4', '0 0 12', ad_pe_ent.ad_part_vol_x-4, ad_pe_ent.ad_part_limit, ad_pe_ent.ad_part_life, 1 );
		qc::ad_particle_ring(E(ad_pe_ent)->origin, glm::vec3(0.0f, 0.0f, 4.0f), glm::vec3(0.0f, 0.0f, 12.0f), E(ad_pe_ent)->ad_part_vol.x + -4.0f, E(ad_pe_ent)->ad_part_limit, E(ad_pe_ent)->ad_part_life, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1046
void ad_misc_particle_use ()
{
	QCPP_ENTERF(10054, 2);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_SETUP) {
	if (E(G->self)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.spawnflags & ad_PARTICLE_START_ON) self.spawnflags = ad_PARTICLE_START_OFF;
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETF(G->self, fld::spawnflags, 464041, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else self.spawnflags = ad_PARTICLE_START_ON;
		QSETF(G->self, fld::spawnflags, 464044, G->VR_ATT_DAGGER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_part_style == ad_PARTICLE_STYLE_EMPTY) return;
	if (E(G->self)->ad_part_style == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		QSETF(G->self, fld::state, 464054, G->TRUE_);
		// self.ad_estate = ad_ESTATE_ON;
		QSETF(G->self, fld::ad_estate, 464056, G->TRUE_);
		// if ((ad_ext_dppart || self.ad_dpp_only) && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE
		t0 = G->ad_ext_dppart || E(G->self)->ad_dpp_only;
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
			if (E(G->self)->ad_part_style == G->VR_MELEE_JUMP_)
			{
				qc::ad_emitdpp_fcircle();
				// else if (self.ad_part_style == ad_PARTICLE_STYLE_WEATHER) {
				goto s464100;
			}
			if (E(G->self)->ad_part_style == G->AID_LAVA_NAILS_)
			{
				// if (!ad_ext_dpsnow || !ad_ext_dprain) return;
				if ((!G->ad_ext_dpsnow) || (!G->ad_ext_dprain))
				{
					QCPP_LEAVE(); return;
				}
				// ad_emitepp_weather();
				qc::ad_emitepp_weather();
				// else ad_emitdpp_particle();
				goto s464100;
			}
			qc::ad_emitdpp_particle();
			// else {
			goto s464100;
		}
		// if (self.ad_part_style == ad_PARTICLE_STYLE_WEATHER) return;
		if (E(G->self)->ad_part_style == G->AID_LAVA_NAILS_)
		{
			QCPP_LEAVE(); return;
		}
		// else ad_emit_particle();
		qc::ad_emit_particle();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_spawn_arrow(self.origin,'-90 0 0',0);
	qc::ad_spawn_arrow(E(G->self)->origin, glm::vec3(-90.0f, 0.0f, 0.0f), 0.0f);
	// ad_misc_particle_off(self);
	qc::ad_misc_particle_off(G->self);
	// };
s464100:
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1091
void ad_misc_particle_on (int ad_pe_ent)
{
	QCPP_ENTERF(10055, 3);
	// if (ad_pe_ent.ad_classtype != ad_CT_PARTICLEEMIT) return;
	if (E(ad_pe_ent)->ad_classtype != G->ad_CT_PARTICLEEMIT)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_pe_ent.state == ad_STATE_ON) return;
	if (E(ad_pe_ent)->state == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_pe_ent.state == ad_STATE_SETUP) {
	if (E(ad_pe_ent)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// ad_pe_ent.spawnflags = ad_PARTICLE_START_ON;
		QSETF(ad_pe_ent, fld::spawnflags, 464112, G->VR_ATT_DAGGER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_pe_ent.state = ad_STATE_OFF;
	QSETF(ad_pe_ent, fld::state, 464115, G->VR_ATT_DAGGER_);
	// ad_pe_ent.think = ad_misc_particle_use;
	QSETI(ad_pe_ent, fld::think, 464117, G->ad_misc_particle_use);
	// ad_pe_ent.nextthink = time + ad_TIME_MINTICK;
	QSETF(ad_pe_ent, fld::nextthink, 464120, G->time + G->ad_FADEMODEL_TIME);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1108
void ad_misc_particle_update (int ad_pe_ent, float ad_partemit_style)
{
	QCPP_ENTERF(10056, 3);
	// if (ad_pe_ent.ad_classtype != ad_CT_PARTICLEEMIT) return;
	if (E(ad_pe_ent)->ad_classtype != G->ad_CT_PARTICLEEMIT)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_pe_ent.state == ad_STATE_SETUP) return;
	if (E(ad_pe_ent)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_pe_ent.ad_part_style == ad_PARTICLE_STYLE_EMPTY) return;
	if (E(ad_pe_ent)->ad_part_style == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// ad_pe_ent.ad_part_style = ad_partemit_style;
	QSETF(ad_pe_ent, fld::ad_part_style, 464135, ad_partemit_style);
	// if (ad_misc_particle_style(ad_pe_ent) == ad_FALSE)
	F(OFS_RETURN) = qc::ad_misc_particle_style(ad_pe_ent);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// dprint("\b[MISC_PARTICLE]\b Error updating emitter!");
		QBUILTIN(qb::dprint, QSTR(67520, "............... Error updating emitter!"));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1120
void ad_misc_particle_switch_on ()
{
	QCPP_ENTERF(10057, 2);
	// void() ad_misc_particle_switch_on = { ad_misc_particle_on(self); };
	I(OFS_PARM0) = G->self;
	QCPP_CALL(464145, 1, qct::ad_misc_particle_on);
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1121
void ad_misc_particle_switch_off ()
{
	QCPP_ENTERF(10058, 2);
	// void() ad_misc_particle_switch_off = { ad_misc_particle_off(self); };
	I(OFS_PARM0) = G->self;
	QCPP_CALL(464148, 1, qct::ad_misc_particle_off);
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1122
void ad_misc_particle_switch_disable ()
{
	QCPP_ENTERF(10059, 3);
	// void() ad_misc_particle_switch_disable = { self.state = ad_STATE_OFF; };
	QSETF(G->self, fld::state, 464150, G->VR_ATT_DAGGER_);
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1126
void ad_misc_particle_finishsetup ()
{
	QCPP_ENTERF(10060, 3);
	// if (self.ad_part_style != ad_PARTICLE_STYLE_EMPTY) {
	if (E(G->self)->ad_part_style != G->cVR_OffHand)
	{
		// self.ad_circular_angle = 0;  // Starting circular angle
		QSETF(G->self, fld::ad_circular_angle, 464156, 0.0f);
		// self.state = ad_STATE_OFF;   // Initial state
		QSETF(G->self, fld::state, 464158, G->VR_ATT_DAGGER_);
		// self.ad_estate = ad_ESTATE_OFF;
		QSETF(G->self, fld::ad_estate, 464160, G->VR_ATT_DAGGER_);
		// if (self.targetname != "") self.use = ad_entity_state_use;
		if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
		{
			QSETI(G->self, fld::use, 464165, G->ad_entity_state_use);
			// else self.use = ad_misc_particle_use;
		}
		else
		{
			QSETI(G->self, fld::use, 464168, G->ad_misc_particle_use);
			// self.ad_estate_on = ad_misc_particle_switch_on;
		}
		QSETI(G->self, fld::ad_estate_on, 464170, G->ad_misc_particle_switch_on);
		// self.ad_estate_off = ad_misc_particle_switch_off;
		QSETI(G->self, fld::ad_estate_off, 464172, G->ad_misc_particle_switch_off);
		// self.ad_estate_disable = ad_misc_particle_switch_disable;
		QSETI(G->self, fld::ad_estate_disable, 464174, G->ad_misc_particle_switch_disable);
		// self.ad_estate_use = ad_misc_particle_use;
		QSETI(G->self, fld::ad_estate_use, 464176, G->ad_misc_particle_use);
		// if (self.spawnflags & ad_PARTICLE_START_ON) ad_misc_particle_use();
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::ad_misc_particle_use();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1149
void ad_misc_particle_delay ()
{
	QCPP_ENTERF(10061, 3);
	int t0;
	// if (self.target != "") self.ad_pemit_target = find(world, targetname, self.target);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::ad_pemit_target, 464191, I(OFS_RETURN));
	}
	// if (!self.ad_pemit_target) self.target = "";
	if (!E(G->self)->ad_pemit_target)
	{
		QSETI(G->self, fld::target, 464195, QSTR(53418, ""));
	}
	// if (!self.ad_start_delay) self.ad_start_delay = 1 + (random()*2);
	if (!QI(E(G->self)->ad_start_delay))
	{
		t0 = QI(qbi::random() * 2.0f);
		QSETF(G->self, fld::ad_start_delay, 464202, 1.0f + QF(t0));
	}
	// self.nextthink = time + self.ad_start_delay;
	QSETF(G->self, fld::nextthink, 464206, G->time + E(G->self)->ad_start_delay);
	// self.think = ad_misc_particle_finishsetup;
	QSETI(G->self, fld::think, 464208, G->ad_misc_particle_finishsetup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1160
void ad_misc_particletemplate ()
{
	QCPP_ENTERF(10062, 5);
	// self.ad_classtype = ad_CT_PARTICLETEMP;
	QSETF(G->self, fld::ad_classtype, 464211, G->VR_BAT_MIN_SPEED_);
	// if (self.ad_spr_name1 != "") precache_model(self.ad_spr_name1);
	if (QI(QCPP_SNE(E(G->self)->ad_spr_name1, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_spr_name1));
	}
	// if (self.ad_spr_name2 != "") precache_model(self.ad_spr_name2);
	if (QI(QCPP_SNE(E(G->self)->ad_spr_name2, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_spr_name2));
	}
	// if (self.ad_spr_name3 != "") precache_model(self.ad_spr_name3);
	if (QI(QCPP_SNE(E(G->self)->ad_spr_name3, QSTR(53418, ""))))
	{
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_spr_name3));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1170
void ad_misc_particle_copytemplate ()
{
	QCPP_ENTERF(10063, 4);
	int ad_fdest;
	glm::vec3 v0;
	// ad_fdest = find (world, targetname, self.ad_target2);
	ad_fdest = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
	// while(ad_fdest) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_fdest) break;
		// if (ad_fdest.ad_classtype == ad_CT_PARTICLETEMP) {
		if (E(ad_fdest)->ad_classtype == G->VR_BAT_MIN_SPEED_)
		{
			// self.owner = ad_fdest;
			QSETI(G->self, fld::owner, 464238, ad_fdest);
			// ad_fdest = world;
			ad_fdest = G->world;
			// else ad_fdest = find(ad_fdest, targetname, self.ad_target2);
			continue;
		}
		ad_fdest = QBUILTINI(qb::find, ad_fdest, fld::targetname, QF(E(G->self)->ad_target2));
	}
	// }
	// if (!self.owner) {
	if (!E(G->self)->owner)
	{
		// dprint("\b[MISC_PARTICLE]\b Missing target template!\n");
		QBUILTIN(qb::dprint, QSTR(67521, "............... Missing target template!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_part_style = ad_PARTICLE_STYLE_CUSTOM;
	QSETF(G->self, fld::ad_part_style, 464256, G->TRUE_);
	// if (self.owner.ad_spr_name1) self.ad_spr_name1 = self.owner.ad_spr_name1;
	if (E(E(G->self)->owner)->ad_spr_name1)
	{
		QSETI(G->self, fld::ad_spr_name1, 464263, E(E(G->self)->owner)->ad_spr_name1);
		// else self.ad_spr_name1 = ad_PART_DOTMED_BLUE;
	}
	else
	{
		QSETI(G->self, fld::ad_spr_name1, 464266, G->ad_PART_DOTMED_BLUE);
		// if (self.owner.ad_spr_name2) self.ad_spr_name2 = self.owner.ad_spr_name2;
	}
	if (E(E(G->self)->owner)->ad_spr_name2)
	{
		QSETI(G->self, fld::ad_spr_name2, 464273, E(E(G->self)->owner)->ad_spr_name2);
		// else self.ad_spr_name2 = ad_PART_DOTSML_WHITE;
	}
	else
	{
		QSETI(G->self, fld::ad_spr_name2, 464276, G->ad_PART_DOTSML_WHITE);
		// if (self.owner.ad_spr_name3) self.ad_spr_name3 = self.owner.ad_spr_name3;
	}
	if (E(E(G->self)->owner)->ad_spr_name3)
	{
		QSETI(G->self, fld::ad_spr_name3, 464283, E(E(G->self)->owner)->ad_spr_name3);
		// else self.ad_spr_name3 = ad_PART_DOTSML_BLUE;
	}
	else
	{
		QSETI(G->self, fld::ad_spr_name3, 464286, G->ad_PART_DOTSML_BLUE);
		// if (self.owner.ad_part_movetype) self.ad_part_movetype = self.owner.ad_part_movetype;
	}
	if (E(E(G->self)->owner)->ad_part_movetype != 0.0f)
	{
		QSETF(G->self, fld::ad_part_movetype, 464294, E(E(G->self)->owner)->ad_part_movetype);
		// else self.ad_part_movetype = ad_MOVETYPE_NOCLIP;
	}
	else
	{
		QSETF(G->self, fld::ad_part_movetype, 464297, G->FL_CLIENT_);
		// if (self.owner.ad_part_limit) self.ad_part_limit = self.owner.ad_part_limit;
	}
	if (E(E(G->self)->owner)->ad_part_limit != 0.0f)
	{
		QSETF(G->self, fld::ad_part_limit, 464305, E(E(G->self)->owner)->ad_part_limit);
		// else self.ad_part_limit = 25;
	}
	else
	{
		QSETF(G->self, fld::ad_part_limit, 464308, 25.0f);
		// if (self.owner.ad_part_life) self.ad_part_life = self.owner.ad_part_life;
	}
	if (E(E(G->self)->owner)->ad_part_life != 0.0f)
	{
		QSETF(G->self, fld::ad_part_life, 464316, E(E(G->self)->owner)->ad_part_life);
		// else self.ad_part_life = 1;
	}
	else
	{
		QSETF(G->self, fld::ad_part_life, 464319, 1.0f);
		// if (self.owner.ad_part_ofs) self.ad_part_ofs = self.owner.ad_part_ofs;
	}
	if (!qvnot(E(E(G->self)->owner)->ad_part_ofs))
	{
		v0 = E(E(G->self)->owner)->ad_part_ofs;
		QSETV3(G->self, fld::ad_part_ofs, 464327, v0);
		// else self.ad_part_ofs = '0 0 0';
	}
	else
	{
		QSETV3(G->self, fld::ad_part_ofs, 464330, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (self.owner.ad_part_veltype) self.ad_part_veltype = self.owner.ad_part_veltype;
	}
	if (E(E(G->self)->owner)->ad_part_veltype != 0.0f)
	{
		QSETF(G->self, fld::ad_part_veltype, 464338, E(E(G->self)->owner)->ad_part_veltype);
		// else self.ad_part_veltype = ad_PARTICLE_ORIGIN_CENTER;
	}
	else
	{
		QSETF(G->self, fld::ad_part_veltype, 464341, G->AID_LAVA_NAILS_);
		// if (self.owner.ad_part_vel) self.ad_part_vel = self.owner.ad_part_vel;
	}
	if (!qvnot(E(E(G->self)->owner)->ad_part_vel))
	{
		v0 = E(E(G->self)->owner)->ad_part_vel;
		QSETV3(G->self, fld::ad_part_vel, 464349, v0);
	}
	// if (self.owner.ad_part_velbase) self.ad_part_velbase = self.owner.ad_part_velbase;
	if (!qvnot(E(E(G->self)->owner)->ad_part_velbase))
	{
		v0 = E(E(G->self)->owner)->ad_part_velbase;
		QSETV3(G->self, fld::ad_part_velbase, 464357, v0);
	}
	// if (self.owner.ad_part_velrand) self.ad_part_velrand = self.owner.ad_part_velrand;
	if (!qvnot(E(E(G->self)->owner)->ad_part_velrand))
	{
		v0 = E(E(G->self)->owner)->ad_part_velrand;
		QSETV3(G->self, fld::ad_part_velrand, 464365, v0);
	}
	// if (self.owner.ad_part_velrot) self.ad_part_velrot = self.owner.ad_part_velrot;
	if (E(E(G->self)->owner)->ad_part_velrot != 0.0f)
	{
		QSETF(G->self, fld::ad_part_velrot, 464373, E(E(G->self)->owner)->ad_part_velrot);
	}
	// if (self.owner.ad_part_vol) self.ad_part_vol = self.owner.ad_part_vol;
	if (!qvnot(E(E(G->self)->owner)->ad_part_vol))
	{
		v0 = E(E(G->self)->owner)->ad_part_vol;
		QSETV3(G->self, fld::ad_part_vol, 464381, v0);
	}
	// if (self.owner.ad_wakeup_dist) self.ad_wakeup_dist = self.owner.ad_wakeup_dist;
	if (E(E(G->self)->owner)->ad_wakeup_dist != 0.0f)
	{
		QSETF(G->self, fld::ad_wakeup_dist, 464389, E(E(G->self)->owner)->ad_wakeup_dist);
		// else self.ad_wakeup_dist = 1024;
	}
	else
	{
		QSETF(G->self, fld::ad_wakeup_dist, 464392, 1024.0f);
		// if (self.owner.ad_wakeup_timer) self.ad_wakeup_timer = self.owner.ad_wakeup_timer;
	}
	if (E(E(G->self)->owner)->ad_wakeup_timer != 0.0f)
	{
		QSETF(G->self, fld::ad_wakeup_timer, 464400, E(E(G->self)->owner)->ad_wakeup_timer);
		// else self.ad_wakeup_timer = 1;
	}
	else
	{
		QSETF(G->self, fld::ad_wakeup_timer, 464403, 1.0f);
		// if (self.ad_wakeup_timer < ad_TIME_MINTICK) self.ad_wakeup_timer = ad_TIME_MINTICK;
	}
	if (E(G->self)->ad_wakeup_timer < G->ad_FADEMODEL_TIME)
	{
		QSETF(G->self, fld::ad_wakeup_timer, 464408, G->ad_FADEMODEL_TIME);
	}
	// if (self.owner.ad_spawn_base) self.ad_spawn_base = self.owner.ad_spawn_base;
	if (E(E(G->self)->owner)->ad_spawn_base != 0.0f)
	{
		QSETF(G->self, fld::ad_spawn_base, 464416, E(E(G->self)->owner)->ad_spawn_base);
		// else self.ad_spawn_base = 0.1;
	}
	else
	{
		QSETF(G->self, fld::ad_spawn_base, 464419, 0.100000001f);
		// if (self.ad_spawn_base < ad_TIME_MINTICK) self.ad_spawn_base = ad_TIME_MINTICK;
	}
	if (E(G->self)->ad_spawn_base < G->ad_FADEMODEL_TIME)
	{
		QSETF(G->self, fld::ad_spawn_base, 464424, G->ad_FADEMODEL_TIME);
	}
	// if (self.owner.ad_spawn_rand) self.ad_spawn_rand = self.owner.ad_spawn_rand;
	if (E(E(G->self)->owner)->ad_spawn_rand != 0.0f)
	{
		QSETF(G->self, fld::ad_spawn_rand, 464432, E(E(G->self)->owner)->ad_spawn_rand);
		// else self.ad_spawn_rand = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_spawn_rand, 464435, 0.0f);
		// if (self.owner.ad_dpp_name) self.ad_dpp_name = self.owner.ad_dpp_name;
	}
	if (E(E(G->self)->owner)->ad_dpp_name)
	{
		QSETI(G->self, fld::ad_dpp_name, 464442, E(E(G->self)->owner)->ad_dpp_name);
		// else self.ad_dpp_name = "";
	}
	else
	{
		QSETI(G->self, fld::ad_dpp_name, 464445, QSTR(53418, ""));
		// if (self.owner.ad_dpp_wait) self.ad_dpp_wait = self.owner.ad_dpp_wait;
	}
	if (E(E(G->self)->owner)->ad_dpp_wait != 0.0f)
	{
		QSETF(G->self, fld::ad_dpp_wait, 464453, E(E(G->self)->owner)->ad_dpp_wait);
		// else self.ad_dpp_wait = 0.1;
	}
	else
	{
		QSETF(G->self, fld::ad_dpp_wait, 464456, 0.100000001f);
		// if (self.ad_dpp_wait < ad_TIME_MINTICK) self.ad_dpp_wait = ad_TIME_MINTICK;
	}
	if (E(G->self)->ad_dpp_wait < G->ad_FADEMODEL_TIME)
	{
		QSETF(G->self, fld::ad_dpp_wait, 464461, G->ad_FADEMODEL_TIME);
	}
	// if (self.owner.ad_dpp_rnd) self.ad_dpp_rnd = self.owner.ad_dpp_rnd;
	if (E(E(G->self)->owner)->ad_dpp_rnd != 0.0f)
	{
		QSETF(G->self, fld::ad_dpp_rnd, 464469, E(E(G->self)->owner)->ad_dpp_rnd);
		// else self.ad_dpp_rnd = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_dpp_rnd, 464472, 0.0f);
		// if (self.owner.ad_dpp_vel) self.ad_dpp_vel = self.owner.ad_dpp_vel;
	}
	if (!qvnot(E(E(G->self)->owner)->ad_dpp_vel))
	{
		v0 = E(E(G->self)->owner)->ad_dpp_vel;
		QSETV3(G->self, fld::ad_dpp_vel, 464480, v0);
		// else self.ad_dpp_vel = '0 0 0';
	}
	else
	{
		QSETV3(G->self, fld::ad_dpp_vel, 464483, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_misc_particle_delay();
	}
	qc::ad_misc_particle_delay();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1248
void ad_misc_particle_setup ()
{
	QCPP_ENTERF(10064, 2);
	// if (ad_misc_particle_style(self) != ad_PARTICLE_STYLE_EMPTY)
	F(OFS_RETURN) = qc::ad_misc_particle_style(G->self);
	if (F(OFS_RETURN) != G->cVR_OffHand)
	{
		// ad_misc_particle_delay();
		qc::ad_misc_particle_delay();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1262
int ad_spawn_pemitter (int ad_pe_source, int ad_pe_target, float ad_pe_style, float ad_pe_spawnf)
{
	QCPP_ENTERF(10065, 1);
	int ad_new_pe, t0;
	// ad_new_pe = spawn();
	ad_new_pe = QBUILTINI(qb::spawn);
	// ad_new_pe.ad_classtype = ad_CT_PARTICLEEMIT;
	QSETF(ad_new_pe, fld::ad_classtype, 464495, G->ad_CT_PARTICLEEMIT);
	// ad_new_pe.state = ad_STATE_SETUP;
	QSETF(ad_new_pe, fld::state, 464497, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_new_pe.ad_pemit_source = ad_pe_source;
	QSETI(ad_new_pe, fld::ad_pemit_source, 464499, ad_pe_source);
	// if (ad_pe_source != ad_pe_target) ad_new_pe.ad_pemit_target = ad_pe_target;
	if (ad_pe_source != ad_pe_target)
	{
		QSETI(ad_new_pe, fld::ad_pemit_target, 464503, ad_pe_target);
	}
	// ad_gen_unique_no(ad_pe_source);
	qc::ad_gen_unique_no(ad_pe_source);
	// ad_new_pe.ad_entno_unique = ad_pe_source.ad_entno_unique;
	QSETF(ad_new_pe, fld::ad_entno_unique, 464508, E(ad_pe_source)->ad_entno_unique);
	// if (ad_pe_source.ad_bsporigin) ad_new_pe.origin = ad_bmodel_origin(ad_pe_source);
	if (E(ad_pe_source)->ad_bsporigin != 0.0f)
	{
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(ad_pe_source));
		QSETV3(ad_new_pe, fld::origin, 464515, QV(OFS_RETURN));
		// else ad_new_pe.origin = ad_pe_source.origin;
	}
	else
	{
		QSETV3(ad_new_pe, fld::origin, 464519, E(ad_pe_source)->origin);
		// if (ad_pe_source.ad_part_static == ad_TRUE) {
	}
	if (E(ad_pe_source)->ad_part_static == G->TRUE_)
	{
		// ad_new_pe.ad_part_static = ad_pe_source.ad_part_static;
		QSETF(ad_new_pe, fld::ad_part_static, 464525, E(ad_pe_source)->ad_part_static);
		// ad_new_pe.ad_pemit_source = ad_new_pe;
		QSETI(ad_new_pe, fld::ad_pemit_source, 464527, ad_new_pe);
		// ad_new_pe.ad_pemit_target = world;
		QSETI(ad_new_pe, fld::ad_pemit_target, 464529, G->world);
	}
	// setorigin(ad_new_pe, ad_new_pe.origin);
	QBUILTIN(qb::setorigin, ad_new_pe, E(ad_new_pe)->origin);
	// ad_new_pe.ad_part_style = ad_pe_style;  // must use global defs
	QSETF(ad_new_pe, fld::ad_part_style, 464534, ad_pe_style);
	// ad_new_pe.spawnflags = ad_pe_spawnf;  // spawnflags are parameters
	QSETF(ad_new_pe, fld::spawnflags, 464536, ad_pe_spawnf);
	// ad_new_pe.angles = ad_pe_source.angles; // Copy over any angle params
	QSETV3(ad_new_pe, fld::angles, 464539, E(ad_pe_source)->angles);
	// ad_new_pe.think = ad_misc_particle_setup;
	QSETI(ad_new_pe, fld::think, 464541, G->ad_misc_particle_setup);
	// ad_new_pe.nextthink = time + 0.1 + random();
	t0 = QI(G->time + 0.100000001f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(ad_new_pe, fld::nextthink, 464546, QF(t0));
	// return ad_new_pe;
	return QRET(ad_new_pe);
}

// ad/ad_part_emitter.qc:1304
void ad_misc_particle ()
{
	QCPP_ENTERF(10066, 4);
	float t0;
	// if (self.spawnflags & ad_ENT_STARTOFF) self.spawnflags = ad_PARTICLE_START_OFF;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETF(G->self, fld::spawnflags, 464553, G->TRUE_);
		// else self.spawnflags = ad_PARTICLE_START_ON;
	}
	else
	{
		QSETF(G->self, fld::spawnflags, 464556, G->VR_ATT_DAGGER_);
		// self.ad_classtype = ad_CT_PARTICLEEMIT;
	}
	QSETF(G->self, fld::ad_classtype, 464558, G->ad_CT_PARTICLEEMIT);
	// self.ad_pemit_source = self;
	QSETI(G->self, fld::ad_pemit_source, 464560, G->self);
	// ad_gen_unique_no(self);
	qc::ad_gen_unique_no(G->self);
	// self.state = ad_STATE_SETUP;
	QSETF(G->self, fld::state, 464564, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// if (self.targetname != "") self.use = ad_misc_particle_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 464569, G->ad_misc_particle_use);
	}
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53418, ""))))
	{
		// self.nextthink = time + 0.1 + random();
		t0 = G->time + 0.100000001f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::nextthink, 464577, t0);
		// self.think = ad_misc_particle_copytemplate;
		QSETI(G->self, fld::think, 464579, G->ad_misc_particle_copytemplate);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.message == "ARMOR1") { self.ad_part_style = ad_PARTICLE_STYLE_ARMOR; self.items = ad_IT_ARMOR1; }
	if (QCPP_SEQ(E(G->self)->message, QSTR(67522, "ARMOR1")))
	{
		QSETF(G->self, fld::ad_part_style, 464585, G->BOT_PARRY_NEAR_);
		QSETF(G->self, fld::items, 464587, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		// else if (self.message == "ARMOR2") { self.ad_part_style = ad_PARTICLE_STYLE_ARMOR; self.items = ad_IT_ARMOR2; }
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67523, "ARMOR2")))
	{
		QSETF(G->self, fld::ad_part_style, 464593, G->BOT_PARRY_NEAR_);
		QSETF(G->self, fld::items, 464595, G->QVR_VRBITS0_HANDSTRACKED_);
		// else if (self.message == "ARMOR3") { self.ad_part_style = ad_PARTICLE_STYLE_ARMOR; self.items = ad_IT_ARMOR3; }
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67524, "ARMOR3")))
	{
		QSETF(G->self, fld::ad_part_style, 464601, G->BOT_PARRY_NEAR_);
		QSETF(G->self, fld::items, 464603, G->FL_FORCEGRABBABLE_);
		// else if (self.message == "BOOK") self.ad_part_style = ad_PARTICLE_STYLE_BOOK;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67525, "BOOK")))
	{
		QSETF(G->self, fld::ad_part_style, 464609, G->MG3_BASE_HEALTH_);
		// else if (self.message == "ELECTRIC") self.ad_part_style = ad_PARTICLE_STYLE_ELECTRIC;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67526, "ELECTRIC")))
	{
		QSETF(G->self, fld::ad_part_style, 464615, G->ad_PARTICLE_STYLE_ELECTRIC);
		// else if (self.message == "FCIRCLE") self.ad_part_style = ad_PARTICLE_STYLE_FCIRCLE;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67527, "FCIRCLE")))
	{
		QSETF(G->self, fld::ad_part_style, 464621, G->VR_MELEE_JUMP_);
		// else if (self.message == "FLAMES") self.ad_part_style = ad_PARTICLE_STYLE_FLAMES;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67528, "FLAMES")))
	{
		QSETF(G->self, fld::ad_part_style, 464627, G->ad_PARTICLE_STYLE_FLAMES);
		// else if (self.message == "FLAMEL") self.ad_part_style = ad_PARTICLE_STYLE_FLAMEL;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67529, "FLAMEL")))
	{
		QSETF(G->self, fld::ad_part_style, 464633, G->VR_PROP_BREAK_HEALTH_);
		// else if (self.message == "KEYGOLD") self.ad_part_style = ad_PARTICLE_STYLE_KEYGOLD;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67530, "KEYGOLD")))
	{
		QSETF(G->self, fld::ad_part_style, 464639, G->ad_PARTICLE_STYLE_KEYGOLD);
		// else if (self.message == "KEYSILVER") self.ad_part_style = ad_PARTICLE_STYLE_KEYSILVER;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67531, "KEYSILVER")))
	{
		QSETF(G->self, fld::ad_part_style, 464645, G->TOOCLOSE_CHARMER_DISTANCE_);
		// else if (self.message == "KEYRED") self.ad_part_style = ad_PARTICLE_STYLE_KEYRED;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67532, "KEYRED")))
	{
		QSETF(G->self, fld::ad_part_style, 464651, G->ad_PARTICLE_STYLE_KEYRED);
		// else if (self.message == "KEYGREEN") self.ad_part_style = ad_PARTICLE_STYLE_KEYGREEN;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67533, "KEYGREEN")))
	{
		QSETF(G->self, fld::ad_part_style, 464657, G->ad_PARTICLE_STYLE_KEYGREEN);
		// else if (self.message == "KEYPURPLE") self.ad_part_style = ad_PARTICLE_STYLE_KEYPURPLE;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67534, "KEYPURPLE")))
	{
		QSETF(G->self, fld::ad_part_style, 464663, G->VR_HANDGUARD_MAIN_);
		// else if (self.message == "KEYWHITE") self.ad_part_style = ad_PARTICLE_STYLE_KEYWHITE;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67535, "KEYWHITE")))
	{
		QSETF(G->self, fld::ad_part_style, 464669, G->ad_PARTICLE_STYLE_KEYWHITE);
		// else if (self.message == "MEGAH") self.ad_part_style = ad_PARTICLE_STYLE_MEGAH;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67536, "MEGAH")))
	{
		QSETF(G->self, fld::ad_part_style, 464675, G->ad_PARTICLE_STYLE_MEGAH);
		// else if (self.message == "PENT") self.ad_part_style = ad_PARTICLE_STYLE_PENT;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67537, "PENT")))
	{
		QSETF(G->self, fld::ad_part_style, 464681, G->ad_PARTICLE_STYLE_PENT);
		// else if (self.message == "PORTAL") self.ad_part_style = ad_PARTICLE_STYLE_PORTAL;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67538, "PORTAL")))
	{
		QSETF(G->self, fld::ad_part_style, 464687, G->MOVETYPE_BOUNCE_);
		// else if (self.message == "JUMPPAD") self.ad_part_style = ad_PARTICLE_STYLE_JUMPPAD;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67539, "JUMPPAD")))
	{
		QSETF(G->self, fld::ad_part_style, 464693, G->VR_GRAB_AMMO_POUCH_);
		// else if (self.message == "QUAD") self.ad_part_style = ad_PARTICLE_STYLE_QUAD;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67540, "QUAD")))
	{
		QSETF(G->self, fld::ad_part_style, 464699, G->ad_PARTICLE_STYLE_QUAD);
		// else if (self.message == "SIGIL") self.ad_part_style = ad_PARTICLE_STYLE_SIGIL;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67541, "SIGIL")))
	{
		QSETF(G->self, fld::ad_part_style, 464705, G->VR_SA_BEHIND_);
		// else if (self.message == "ALTAR") self.ad_part_style = ad_PARTICLE_STYLE_ALTAR;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67542, "ALTAR")))
	{
		QSETF(G->self, fld::ad_part_style, 464711, G->ad_PARTICLE_STYLE_ALTAR);
		// else if (self.message == "SKILL") self.ad_part_style = ad_PARTICLE_STYLE_SKILL;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67543, "SKILL")))
	{
		QSETF(G->self, fld::ad_part_style, 464717, G->MIN_CHARMER_DISTANCE_);
		// else if (self.message == "BSKILL") self.ad_part_style = ad_PARTICLE_STYLE_BSKILL;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67544, "BSKILL")))
	{
		QSETF(G->self, fld::ad_part_style, 464723, G->ad_PARTICLE_STYLE_BSKILL);
		// else if (self.message == "GSKILL") self.ad_part_style = ad_PARTICLE_STYLE_GSKILL;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67545, "GSKILL")))
	{
		QSETF(G->self, fld::ad_part_style, 464729, G->ad_PARTICLE_STYLE_GSKILL);
		// else if (self.message == "PSKILL") self.ad_part_style = ad_PARTICLE_STYLE_PSKILL;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67546, "PSKILL")))
	{
		QSETF(G->self, fld::ad_part_style, 464735, G->ad_PARTICLE_STYLE_PSKILL);
		// else if (self.message == "SRING") self.ad_part_style = ad_PARTICLE_STYLE_SRING;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67547, "SRING")))
	{
		QSETF(G->self, fld::ad_part_style, 464741, G->ad_PARTICLE_STYLE_SRING);
		// else if (self.message == "SUIT") self.ad_part_style = ad_PARTICLE_STYLE_SUIT;
	}
	else if (QCPP_SEQ(E(G->self)->message, QSTR(67548, "SUIT")))
	{
		QSETF(G->self, fld::ad_part_style, 464747, G->MAX_CHARMER_DISTANCE_);
		// else {
		// dprint("\b[MISC_PARTICLE]\b Missing particle style!\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67549, "............... Missing particle style!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
		// self.nextthink = time + 0.1 + random();
	}
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 464759, t0);
	// self.think = ad_misc_particle_setup;
	QSETI(G->self, fld::think, 464761, G->ad_misc_particle_setup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1368
void ad_misc_particle_burst_use ()
{
	QCPP_ENTERF(10067, 9);
	// ad_particle_explode(self.origin+self.ad_part_ofs, self.count, self.ad_part_life, self.ad_part_style, self.ad_part_movetype);
	qc::ad_particle_explode(E(G->self)->origin + E(G->self)->ad_part_ofs, E(G->self)->count, E(G->self)->ad_part_life, E(G->self)->ad_part_style, E(G->self)->ad_part_movetype);
	// if (self.waitmin > 0) {
	if (E(G->self)->waitmin > 0.0f)
	{
		// if (self.ad_pausetime == 0) {
		if (E(G->self)->ad_pausetime == 0.0f)
		{
			// if (!self.ad_waitmin2) self.ad_waitmin2 = 0.1;
			if (!QI(E(G->self)->ad_waitmin2))
			{
				QSETF(G->self, fld::ad_waitmin2, 464781, 0.100000001f);
			}
			// self.ad_pausetime = time + self.waitmin;
			QSETF(G->self, fld::ad_pausetime, 464785, G->time + E(G->self)->waitmin);
		}
		// if (self.ad_pausetime > time) {
		if (E(G->self)->ad_pausetime > G->time)
		{
			// self.think = ad_misc_particle_burst_use;
			QSETI(G->self, fld::think, 464790, G->ad_misc_particle_burst_use);
			// self.nextthink = time + self.ad_waitmin2;
			QSETF(G->self, fld::nextthink, 464794, G->time + E(G->self)->ad_waitmin2);
			// };
			QCPP_LEAVE(); return;
		}
		// else self.ad_pausetime = 0;
		QSETF(G->self, fld::ad_pausetime, 464797, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1388
void ad_misc_particle_burst_setup ()
{
	QCPP_ENTERF(10068, 2);
	float t0;
	// if (!self.ad_pemit_tcount) self.count = 20;
	if (!QI(E(G->self)->ad_pemit_tcount))
	{
		QSETF(G->self, fld::count, 464802, 20.0f);
	}
	// if (!self.ad_part_life) self.ad_part_life = 2;
	if (!QI(E(G->self)->ad_part_life))
	{
		QSETF(G->self, fld::ad_part_life, 464806, 2.0f);
	}
	// if (ad_CheckZeroVector(self.ad_part_ofs)) self.ad_part_ofs = '0 0 0';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_part_ofs) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_part_ofs, 464812, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// if (self.ad_part_style == 1) self.ad_part_style = ad_PARTICLE_BURST_YELLOW;
	switch (qcpp_case(E(G->self)->ad_part_style))
	{
	case 1:
		QSETF(G->self, fld::ad_part_style, 464817, G->TRUE_);
		// else if (self.ad_part_style == 2) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
		break;
	case 2:
		QSETF(G->self, fld::ad_part_style, 464823, G->VR_ATT_DAGGER_);
		// else if (self.ad_part_style == 3) self.ad_part_style = ad_PARTICLE_BURST_RED;
		break;
	case 3:
		QSETF(G->self, fld::ad_part_style, 464829, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.ad_part_style == 4) self.ad_part_style = ad_PARTICLE_BURST_BLUE;
		break;
	case 4:
		QSETF(G->self, fld::ad_part_style, 464835, G->FL_CLIENT_);
		// else if (self.ad_part_style == 5) self.ad_part_style = ad_PARTICLE_BURST_PURPLE;
		break;
	case 5:
		QSETF(G->self, fld::ad_part_style, 464841, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// else if (self.ad_part_style == 6) self.ad_part_style = ad_PARTICLE_BURST_FIRE;
		break;
	case 6:
		QSETF(G->self, fld::ad_part_style, 464847, G->FL_MONSTER_);
		// else self.ad_part_style = ad_PARTICLE_BURST_WHITE;
		break;
	default:
		QSETF(G->self, fld::ad_part_style, 464850, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (self.ad_part_movetype == 3) self.ad_part_movetype = ad_PARTICLE_BURST_UPWARD;
		break;
	}
	if (E(G->self)->ad_part_movetype == 3.0f)
	{
		QSETF(G->self, fld::ad_part_movetype, 464855, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_part_movetype == 4) self.ad_part_movetype = ad_PARTICLE_BURST_SHOCKWAVE;
	if (E(G->self)->ad_part_movetype == 4.0f)
	{
		QSETF(G->self, fld::ad_part_movetype, 464861, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_part_movetype == 5) self.ad_part_movetype = ad_PARTICLE_BURST_SKULLUP;
	if (E(G->self)->ad_part_movetype == 5.0f)
	{
		QSETF(G->self, fld::ad_part_movetype, 464867, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_part_movetype == 6) self.ad_part_movetype = ad_PARTICLE_BURST_LOSTUP;
	if (E(G->self)->ad_part_movetype == 6.0f)
	{
		QSETF(G->self, fld::ad_part_movetype, 464873, G->QVR_VRBITS0_HANDSTRACKED_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_part_movetype == 7) self.ad_part_movetype = ad_PARTICLE_BURST_MINOTAUR;
	if (E(G->self)->ad_part_movetype == 7.0f)
	{
		QSETF(G->self, fld::ad_part_movetype, 464879, G->FL_FORCEGRABBABLE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_part_movetype = ad_PARTICLE_BURST_CENTER;
	QSETF(G->self, fld::ad_part_movetype, 464882, G->FL_ONGROUND_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1414
void ad_misc_particle_burst ()
{
	QCPP_ENTERF(10069, 7);
	// self.ad_classtype = ad_CT_PARTICLEEMIT;
	QSETF(G->self, fld::ad_classtype, 464885, G->ad_CT_PARTICLEEMIT);
	// self.ad_pemit_source = self;
	QSETI(G->self, fld::ad_pemit_source, 464887, G->self);
	// self.health = ad_LARGE_TIMER;
	QSETF(G->self, fld::health, 464889, G->ad_LARGE_TIMER);
	// ad_misc_particle_burst_setup();
	qc::ad_misc_particle_burst_setup();
	// self.use = ad_misc_particle_burst_use;
	QSETI(G->self, fld::use, 464892, G->ad_misc_particle_burst_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1426
void ad_misc_weather ()
{
	QCPP_ENTERF(10070, 4);
	float t0;
	// if (self.spawnflags & ad_ENT_STARTOFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_PARTICLE_START_OFF;
		QSETF(G->self, fld::spawnflags, 464901, (float)((int)E(G->self)->spawnflags | (int)G->TRUE_));
		// else self.spawnflags = self.spawnflags | ad_PARTICLE_START_ON;
	}
	else
	{
		QSETF(G->self, fld::spawnflags, 464906, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		// self.ad_classtype = ad_CT_PARTICLEEMIT;
	}
	QSETF(G->self, fld::ad_classtype, 464908, G->ad_CT_PARTICLEEMIT);
	// self.ad_part_style = ad_PARTICLE_STYLE_WEATHER;
	QSETF(G->self, fld::ad_part_style, 464910, G->AID_LAVA_NAILS_);
	// self.ad_pemit_source = self;
	QSETI(G->self, fld::ad_pemit_source, 464912, G->self);
	// ad_gen_unique_no(self);
	qc::ad_gen_unique_no(G->self);
	// self.state = ad_STATE_SETUP;
	QSETF(G->self, fld::state, 464916, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_InitTrigger();
	qc::ad_InitTrigger();
	// self.ad_bbmins = self.mins;
	QSETV3(G->self, fld::ad_bbmins, 464920, E(G->self)->mins);
	// self.ad_bbmaxs = self.maxs;
	QSETV3(G->self, fld::ad_bbmaxs, 464923, E(G->self)->maxs);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 464927, QV(OFS_RETURN));
	// ad_spawn_marker(self.oldorigin,0);
	qc::ad_spawn_marker(E(G->self)->oldorigin, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 464932, 0.0f);
	// if (!self.count)
	if (!QI(E(G->self)->count))
	{
		// self.count = rint((vlen(self.ad_bbmaxs - self.ad_bbmins)*0.1));
		F(OFS_RETURN) = qbi::rint(qbi::vlen(E(G->self)->ad_bbmaxs - E(G->self)->ad_bbmins) * 0.100000001f);
		QSETF(G->self, fld::count, 464942, F(OFS_RETURN));
	}
	// if (!self.speed) self.speed = 30;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 464946, 30.0f);
	}
	// self.ad_attack_speed = time + self.speed + (random()*self.speed);
	t0 = G->time + E(G->self)->speed;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->speed);
	QSETF(G->self, fld::ad_attack_speed, 464954, t0);
	// if (self.spawnflags & ad_PARTICLE_WEATHER_SNOW) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '8 15 0'; // Mostly white
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::pos1, 464964, glm::vec3(8.0f, 15.0f, 0.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '100 100 -100';
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::pos2, 464970, glm::vec3(100.0f, 100.0f, -100.0f));
		}
		// else {
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '1 15 0'; // grey->white
	}
	else
	{
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::pos1, 464977, glm::vec3(1.0f, 15.0f, 0.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '100 100 -500';
		t0 = qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f;
		if (QI(t0))
		{
			QSETV3(G->self, fld::pos2, 464983, glm::vec3(100.0f, 100.0f, -500.0f));
		}
		// if (self.pos1_x > self.pos1_y) {
	}
	if (E(G->self)->pos1.x > E(G->self)->pos1.y)
	{
		// self.pos1_z = self.pos1_x;
		QSETF(G->self, fld::pos1_z, 464990, E(G->self)->pos1.x);
		// self.pos1_x = self.pos1_y;
		QSETF(G->self, fld::pos1, 464993, E(G->self)->pos1.y);
		// self.pos1_y = self.pos1_z;
		QSETF(G->self, fld::pos1_y, 464996, E(G->self)->pos1.z);
	}
	// self.pos1_z = rint(self.pos1_y - self.pos1_x);
	F(OFS_RETURN) = qbi::rint(E(G->self)->pos1.y - E(G->self)->pos1.x);
	QSETF(G->self, fld::pos1_z, 465002, F(OFS_RETURN));
	// if (self.pos1_z < 1) self.pos1_z = 1;
	if (E(G->self)->pos1.z < 1.0f)
	{
		QSETF(G->self, fld::pos1_z, 465007, 1.0f);
	}
	// self.ad_pos3_x = ad_crandom() * self.pos2_x;
	F(OFS_RETURN) = qc::ad_crandom();
	QSETF(G->self, fld::ad_pos3_x, 465012, F(OFS_RETURN) * E(G->self)->pos2.x);
	// self.ad_pos3_y = ad_crandom() * self.pos2_y;
	F(OFS_RETURN) = qc::ad_crandom();
	QSETF(G->self, fld::ad_pos3_y, 465017, F(OFS_RETURN) * E(G->self)->pos2.y);
	// self.ad_pos3_z = self.pos2_z;
	QSETF(G->self, fld::ad_pos3_z, 465020, E(G->self)->pos2.z);
	// self.nextthink = time + 0.1 + random();
	t0 = G->time + 0.100000001f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 465025, t0);
	// self.think = ad_misc_particle_setup;
	QSETI(G->self, fld::think, 465027, G->ad_misc_particle_setup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1501
void ad_Default_ParticleTrail (int ad_targ)
{
	QCPP_ENTERF(10071, 3);
	float t0;
	// if (ad_targ.ad_part_chance <= 0) ad_targ.ad_part_chance = 0.2;
	if (E(ad_targ)->ad_part_chance <= 0.0f)
	{
		QSETF(ad_targ, fld::ad_part_chance, 465033, 0.200000003f);
	}
	// if (ad_CheckZeroVector(ad_targ.ad_part_ofs)) ad_targ.ad_part_ofs = '0 0 2';
	t0 = qc::ad_CheckZeroVector(E(ad_targ)->ad_part_ofs) != 0.0f;
	if (QI(t0))
	{
		QSETV3(ad_targ, fld::ad_part_ofs, 465039, glm::vec3(0.0f, 0.0f, 2.0f));
	}
	// if (ad_targ.ad_part_base <= 0) ad_targ.ad_part_base = 1;
	if (E(ad_targ)->ad_part_base <= 0.0f)
	{
		QSETF(ad_targ, fld::ad_part_base, 465044, 1.0f);
	}
	// if (ad_targ.ad_part_rand <= 0) ad_targ.ad_part_rand = 1;
	if (E(ad_targ)->ad_part_rand <= 0.0f)
	{
		QSETF(ad_targ, fld::ad_part_rand, 465049, 1.0f);
	}
	// if (ad_targ.ad_part_life <= 0) ad_targ.ad_part_life = 2;
	if (E(ad_targ)->ad_part_life <= 0.0f)
	{
		QSETF(ad_targ, fld::ad_part_life, 465054, 2.0f);
	}
	// if (ad_targ.ad_part_trstyle <= 0) ad_targ.ad_part_trstyle = ad_PARTICLE_TRAIL_YELLOW;
	if (E(ad_targ)->ad_part_trstyle <= 0.0f)
	{
		QSETF(ad_targ, fld::ad_part_trstyle, 465059, G->TRUE_);
		// else if (ad_targ.ad_poisonous) ad_targ.ad_part_trstyle = ad_PARTICLE_TRAIL_POISON;
	}
	else if (E(ad_targ)->ad_poisonous != 0.0f)
	{
		QSETF(ad_targ, fld::ad_part_trstyle, 465065, G->IID_WETSUIT_);
	}
	// if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_YELLOW) {
	if (E(ad_targ)->ad_part_trstyle == G->TRUE_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_YELLOW;
		QSETF(ad_targ, fld::ad_part_style, 465070, G->TRUE_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTY;
		QSETI(ad_targ, fld::ad_dpp_name, 465072, G->ad_DPP_TRAILPARTY);
		// ad_targ.ad_part_qccol1 = 104; // Skin/Yellow (96+8)
		QSETF(ad_targ, fld::ad_part_qccol1, 465074, 104.0f);
		// ad_targ.ad_part_qccol2 = 198; // Bright Yellow (192+6)
		QSETF(ad_targ, fld::ad_part_qccol2, 465076, 198.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_GREEN) {
	if (E(ad_targ)->ad_part_trstyle == G->VR_ATT_DAGGER_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_GREEN;
		QSETF(ad_targ, fld::ad_part_style, 465082, G->VR_ATT_DAGGER_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTG;
		QSETI(ad_targ, fld::ad_dpp_name, 465084, G->ad_DPP_TRAILPARTG);
		// ad_targ.ad_part_qccol1 = 56; // Swampy green (48+8)
		QSETF(ad_targ, fld::ad_part_qccol1, 465086, 56.0f);
		// ad_targ.ad_part_qccol2 = 182; // Light green (176+6)
		QSETF(ad_targ, fld::ad_part_qccol2, 465088, 182.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_RED) {
	if (E(ad_targ)->ad_part_trstyle == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_RED;
		QSETF(ad_targ, fld::ad_part_style, 465094, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTR;
		QSETI(ad_targ, fld::ad_dpp_name, 465096, G->ad_DPP_TRAILPARTR);
		// ad_targ.ad_part_qccol1 = 72; // Dark red (64+8)
		QSETF(ad_targ, fld::ad_part_qccol1, 465098, 72.0f);
		// ad_targ.ad_part_qccol2 = 230; // Light red (224+6)
		QSETF(ad_targ, fld::ad_part_qccol2, 465100, 230.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_BLUE) {
	if (E(ad_targ)->ad_part_trstyle == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_BLUE;
		QSETF(ad_targ, fld::ad_part_style, 465106, G->FL_CLIENT_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTB;
		QSETI(ad_targ, fld::ad_dpp_name, 465108, G->ad_DPP_TRAILPARTB);
		// ad_targ.ad_part_qccol1 = 40; // Silver (32+8)
		QSETF(ad_targ, fld::ad_part_qccol1, 465110, 40.0f);
		// ad_targ.ad_part_qccol2 = 214; // Dark blue (208+6)
		QSETF(ad_targ, fld::ad_part_qccol2, 465112, 214.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_PURPLE) {
	if (E(ad_targ)->ad_part_trstyle == G->AID_LAVA_NAILS_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_PURPLE;
		QSETF(ad_targ, fld::ad_part_style, 465118, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTP;
		QSETI(ad_targ, fld::ad_dpp_name, 465120, G->ad_DPP_TRAILPARTP);
		// ad_targ.ad_part_qccol1 = 136; // Mauve (128+8)
		QSETF(ad_targ, fld::ad_part_qccol1, 465122, 136.0f);
		// ad_targ.ad_part_qccol2 = 150; // Purple (144+6)
		QSETF(ad_targ, fld::ad_part_qccol2, 465124, 150.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_FIRE) {
	if (E(ad_targ)->ad_part_trstyle == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_RED;
		QSETF(ad_targ, fld::ad_part_style, 465130, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_targ.ad_dpp_name = "TR_ROCKET";
		QSETI(ad_targ, fld::ad_dpp_name, 465132, QSTR(67562, "TR_ROCKET"));
		// ad_targ.ad_part_qccol1 = 70; // Light red (64+6)
		QSETF(ad_targ, fld::ad_part_qccol1, 465134, 70.0f);
		// ad_targ.ad_part_qccol2 = 104; // Skin/Yellow (96+8)
		QSETF(ad_targ, fld::ad_part_qccol2, 465136, 104.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_WHITE) {
	if (E(ad_targ)->ad_part_trstyle == G->AID_PLASMA_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_WHITE;
		QSETF(ad_targ, fld::ad_part_style, 465142, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// ad_targ.ad_dpp_name = ad_DPP_TRAILPARTW;
		QSETI(ad_targ, fld::ad_dpp_name, 465144, G->ad_DPP_TRAILPARTW);
		// ad_targ.ad_part_qccol1 = 2; // Dark Grey (0+2)
		QSETF(ad_targ, fld::ad_part_qccol1, 465146, 2.0f);
		// ad_targ.ad_part_qccol2 = 6; // Light Grey (0+6)
		QSETF(ad_targ, fld::ad_part_qccol2, 465148, 6.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_PLASMA) {
	if (E(ad_targ)->ad_part_trstyle == G->MOVETYPE_BOUNCE_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_BLUE;
		QSETF(ad_targ, fld::ad_part_style, 465154, G->FL_CLIENT_);
		// ad_targ.ad_dpp_name = ad_DPP_TRPLASMA;
		QSETI(ad_targ, fld::ad_dpp_name, 465156, G->ad_DPP_TRPLASMA);
		// ad_targ.ad_part_qccol1 = 40; // Silver (32+8)
		QSETF(ad_targ, fld::ad_part_qccol1, 465158, 40.0f);
		// ad_targ.ad_part_qccol2 = 198; // Bright Yellow (192+6)
		QSETF(ad_targ, fld::ad_part_qccol2, 465160, 198.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_part_trstyle == ad_PARTICLE_TRAIL_POISON) {
	if (E(ad_targ)->ad_part_trstyle == G->IID_WETSUIT_)
	{
		// ad_targ.ad_part_style = ad_PARTICLE_BURST_GREEN;
		QSETF(ad_targ, fld::ad_part_style, 465166, G->VR_ATT_DAGGER_);
		// ad_targ.ad_dpp_name = ad_DPP_TRPOISON;
		QSETI(ad_targ, fld::ad_dpp_name, 465168, G->ad_DPP_TRPOISON);
		// ad_targ.ad_part_qccol1 = 56; // Swampy green (48+8)
		QSETF(ad_targ, fld::ad_part_qccol1, 465170, 56.0f);
		// ad_targ.ad_part_qccol2 = 182; // Light green (176+6)
		QSETF(ad_targ, fld::ad_part_qccol2, 465172, 182.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1572
void ad_Custom_ParticleTrail ()
{
	QCPP_ENTERF(10072, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float ad_part_col, t0;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished < time) { ad_HazardProjectile_Finished(self); return; }
	if (E(G->self)->ad_attack_finished < G->time)
	{
		qc::ad_HazardProjectile_Finished(G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_part_qctrail == ad_TRUE) {
	if (E(G->self)->ad_part_qctrail == G->TRUE_)
	{
		// if (self.ad_part_qccol1 <= 0) self.ad_part_qccol1 = 40; // Silver
		if (E(G->self)->ad_part_qccol1 <= 0.0f)
		{
			QSETF(G->self, fld::ad_part_qccol1, 465192, 40.0f);
		}
		// if (self.ad_part_qccol2 <= 0) self.ad_part_qccol2 = 198; // Dark blue
		if (E(G->self)->ad_part_qccol2 <= 0.0f)
		{
			QSETF(G->self, fld::ad_part_qccol2, 465197, 198.0f);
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
			if (!E(G->self)->ad_part_qctarget)
			{
				QSETV3(G->self, fld::ad_part_qcorigin, 465208, E(G->self)->origin);
				// else self.ad_part_qcorigin = self.ad_part_qctarget.origin;
			}
			else
			{
				v0 = E(E(G->self)->ad_part_qctarget)->origin;
				QSETV3(G->self, fld::ad_part_qcorigin, 465213, v0);
				// if (self.ad_part_qcorigin != self.oldorigin) {
			}
			if (qvne(E(G->self)->ad_part_qcorigin, E(G->self)->oldorigin))
			{
				// self.ad_part_qcdir = ad_crandom() * '1 1 1';
				v0 = qc::ad_crandom() * glm::vec3(1.0f, 1.0f, 1.0f);
				QSETV3(G->self, fld::ad_part_qcdir, 465221, v0);
				// ad_part_col = self.ad_part_qccol1 + rint(random()*8);
				t0 = E(G->self)->ad_part_qccol1;
				ad_part_col = t0 + qbi::rint(qbi::random() * 8.0f);
				// particle (self.ad_part_qcorigin, self.ad_part_qcdir, ad_part_col, 4 + rint(random()*4) );
				t0 = 4.0f + qbi::rint(qbi::random() * 4.0f);
				QBUILTIN(qb::particle, E(G->self)->ad_part_qcorigin, E(G->self)->ad_part_qcdir, ad_part_col, t0);
				// ad_part_col = self.ad_part_qccol2 + rint(random()*4);
				t0 = E(G->self)->ad_part_qccol2;
				ad_part_col = t0 + qbi::rint(qbi::random() * 4.0f);
				// particle (self.ad_part_qcorigin, self.ad_part_qcdir, ad_part_col, 2 + rint(random()*2) );
				t0 = 2.0f + qbi::rint(qbi::random() * 2.0f);
				QBUILTIN(qb::particle, E(G->self)->ad_part_qcorigin, E(G->self)->ad_part_qcdir, ad_part_col, t0);
			}
			// if (self.ad_part_qcgrow && self.ad_part_qcgrowtimer < time) {
		}
		t0 = E(G->self)->ad_part_qcgrow;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->self)->ad_part_qcgrowtimer < G->time;
		}
		if (t0 && t1)
		{
			// self.frame = self.frame + 1;
			QSETF(G->self, fld::frame, 465260, E(G->self)->frame + 1.0f);
			// if (self.frame < 6) self.ad_part_qcgrowtimer = time + 0.1;
			if (E(G->self)->frame < 6.0f)
			{
				QSETF(G->self, fld::ad_part_qcgrowtimer, 465266, G->time + 0.100000001f);
				// else self.frame = 6;
			}
			else
			{
				QSETF(G->self, fld::frame, 465269, 6.0f);
				// if (self.ad_part_sectimer < time) {
			}
		}
		if (E(G->self)->ad_part_sectimer < G->time)
		{
			// self.ad_part_sectimer = time + 0.2;
			QSETF(G->self, fld::ad_part_sectimer, 465275, G->time + 0.200000003f);
			// if (self.ad_part_secfunc) self.ad_part_secfunc();
			if (E(G->self)->ad_part_secfunc)
			{
				QCALLD(E(G->self)->ad_part_secfunc);
			}
			// self.oldorigin = self.ad_part_qcorigin;
		}
		QSETV3(G->self, fld::oldorigin, 465282, E(G->self)->ad_part_qcorigin);
		// self.think = ad_Custom_ParticleTrail;
		QSETI(G->self, fld::think, 465284, G->ad_Custom_ParticleTrail);
		// self.nextthink = time + 0.02;
		QSETF(G->self, fld::nextthink, 465287, G->time + 0.0199999996f);
		// };
		QCPP_LEAVE(); return;
	}
	// if (random() < self.ad_part_chance)
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < E(G->self)->ad_part_chance)
	{
		// ad_particle_explode(self.origin+self.ad_part_ofs, self.ad_part_base+random()*self.ad_part_rand, self.ad_part_life+random(), self.ad_part_style, 0);
		v0 = E(G->self)->origin + E(G->self)->ad_part_ofs;
		t0 = E(G->self)->ad_part_base;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_part_rand);
		t1 = E(G->self)->ad_part_life;
		t1 = t1 + qbi::random();
		qc::ad_particle_explode(v0, t0, t1, E(G->self)->ad_part_style, 0.0f);
	}
	// self.think = ad_Custom_ParticleTrail;
	QSETI(G->self, fld::think, 465311, G->ad_Custom_ParticleTrail);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 465314, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1637
void ad_misc_particle_trail_on ()
{
	QCPP_ENTERF(10073, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_part_style == 0) ad_Default_ParticleTrail(self);
	if (E(G->self)->ad_part_style == 0.0f)
	{
		qc::ad_Default_ParticleTrail(G->self);
	}
	// if (!self.ad_part_qctarget) {
	if (!E(G->self)->ad_part_qctarget)
	{
		// if (self.target == "") {
		if (QCPP_SEQ(E(G->self)->target, QSTR(53418, "")))
		{
			// dprint("\b[PART_TRAIL]\b target entity is missing!\n");
			QBUILTIN(qb::dprint, QSTR(67563, "............ target entity is missing!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// ad_entity_hide(self);
			qc::ad_entity_hide(G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::ad_movetarget, 465343, I(OFS_RETURN));
		// if (self.ad_movetarget) self.ad_part_qctarget = self.ad_movetarget;
		if (E(G->self)->ad_movetarget)
		{
			QSETI(G->self, fld::ad_part_qctarget, 465348, E(G->self)->ad_movetarget);
			// else {
			// dprint("\b[PART_TRAIL]\b target entity not valid!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67564, "............ target entity not valid!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// ad_entity_hide(self);
			qc::ad_entity_hide(G->self);
			// return;
			QCPP_LEAVE(); return;
			// self.ad_estate = ad_ESTATE_ON;
		}
	}
	QSETF(G->self, fld::ad_estate, 465359, G->TRUE_);
	// if (ad_ext_dppart && self.ad_dpp_name != "") {
	t0 = G->ad_ext_dppart != 0.0f;
	if (QI(t0))
	{
		t0 = QCPP_SNE(E(G->self)->ad_dpp_name, QSTR(53418, ""));
	}
	if (G->ad_ext_dppart && t0)
	{
		// self.ad_part_qctarget.ad_traileffectnum = particleeffectnum(self.ad_dpp_name);
		t0 = QF(E(G->self)->ad_part_qctarget);
		QBUILTIN(qb::particleeffectnum, QF(E(G->self)->ad_dpp_name));
		QSETF(QI(t0), fld::ad_traileffectnum, 465370, F(OFS_RETURN));
		// self.ad_part_qctarget.effects = 0;
		QSETF(E(G->self)->ad_part_qctarget, fld::effects, 465373, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_Custom_ParticleTrail;
	QSETI(G->self, fld::think, 465376, G->ad_Custom_ParticleTrail);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 465379, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1686
void ad_misc_particle_trail_reset ()
{
	QCPP_ENTERF(10074, 2);
	// if (self.ad_part_qctarget) self.ad_part_qctarget.ad_traileffectnum = 0;
	if (E(G->self)->ad_part_qctarget)
	{
		QSETF(E(G->self)->ad_part_qctarget, fld::ad_traileffectnum, 465385, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_traileffectnum = 0;
	QSETF(G->self, fld::ad_traileffectnum, 465388, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1694
void ad_misc_particle_trail_off ()
{
	QCPP_ENTERF(10075, 3);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 465391, G->VR_ATT_DAGGER_);
	// ad_misc_particle_trail_reset();
	qc::ad_misc_particle_trail_reset();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1701
void ad_misc_particle_trail_disable ()
{
	QCPP_ENTERF(10076, 3);
	// self.ad_estate = ad_ESTATE_DISABLE;
	QSETF(G->self, fld::ad_estate, 465395, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_misc_particle_trail_reset();
	qc::ad_misc_particle_trail_reset();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_emitter.qc:1708
void ad_misc_particle_trail ()
{
	QCPP_ENTERF(10077, 7);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_PARTICLEEMIT;
	QSETF(G->self, fld::ad_classtype, 465399, G->ad_CT_PARTICLEEMIT);
	// self.ad_pemit_source = self;
	QSETI(G->self, fld::ad_pemit_source, 465401, G->self);
	// if (self.ad_part_style < ad_PARTICLE_TRAIL_YELLOW ||
	t0 = QI(E(G->self)->ad_part_style < G->TRUE_);
	if (!t0)
	{
		// self.ad_part_style > ad_PARTICLE_TRAIL_WHITE) {
		t1 = E(G->self)->ad_part_style > G->AID_PLASMA_;
	}
	if (QF(t0) || t1)
	{
		// dprint("\b[PART_TRAIL]\b type and colour missing!\n");
		QBUILTIN(qb::dprint, QSTR(67565, "............ type and colour missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_part_qctrail = ad_TRUE;
	QSETF(G->self, fld::ad_part_qctrail, 465418, G->TRUE_);
	// self.ad_part_trstyle = self.ad_part_style;
	QSETF(G->self, fld::ad_part_trstyle, 465421, E(G->self)->ad_part_style);
	// self.ad_part_style = 0;
	QSETF(G->self, fld::ad_part_style, 465423, 0.0f);
	// self.ad_poisonous = ad_FALSE;
	QSETF(G->self, fld::ad_poisonous, 465425, 0.0f);
	// self.ad_part_sectimer = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_part_sectimer, 465427, G->ad_LARGE_TIMER);
	// self.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 465429, G->ad_LARGE_TIMER);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 465434, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_misc_particle_trail_on;
	QSETI(G->self, fld::ad_estate_on, 465436, G->ad_misc_particle_trail_on);
	// self.ad_estate_off = ad_misc_particle_trail_off;
	QSETI(G->self, fld::ad_estate_off, 465438, G->ad_misc_particle_trail_off);
	// self.ad_estate_disable = ad_misc_particle_trail_disable;
	QSETI(G->self, fld::ad_estate_disable, 465440, G->ad_misc_particle_trail_disable);
	// self.ad_estate_use = ad_misc_particle_trail_on;
	QSETI(G->self, fld::ad_estate_use, 465442, G->ad_misc_particle_trail_on);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 465451, G->time + 0.200000003f);
	// self.think = self.ad_estate_on;
	QSETI(G->self, fld::think, 465454, E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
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
