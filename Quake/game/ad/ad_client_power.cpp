// ad_client_power.cpp -- the game code of QuakeC's ad/ad_client_power.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int items = 58;
constexpr int ad_invisible_time = 3041;
constexpr int ad_invisible_finished = 3037;
constexpr int modelindex = 0;
constexpr int frame = 30;
constexpr int ad_invincible_time = 3039;
constexpr int ad_invincible_finished = 3036;
constexpr int ad_rad_time = 3044;
constexpr int ad_radsuit_finished = 3038;
constexpr int super_time = 485;
constexpr int super_damage_finished = 479;
constexpr int ad_moditems = 3188;
constexpr int ad_sharpshoot_time = 3655;
constexpr int ad_sharpshoot_finished = 3654;
constexpr int ad_nailpiercer_time = 3658;
constexpr int ad_nailpiercer_finished = 3657;
constexpr int ad_lavashield_time = 3630;
constexpr int ad_lavashield_finished = 3629;
constexpr int ad_airtank_time = 3634;
constexpr int ad_airtank_finished = 3633;
constexpr int ad_blastbelt_time = 3642;
constexpr int ad_blastbelt_finished = 3641;
constexpr int ad_jumpboots_time = 3646;
constexpr int ad_jumpboots_finished = 3645;
constexpr int effects = 32;
constexpr int ad_air_finished = 3049;
constexpr int volume = 540;
constexpr int ad_lavashield_sound = 3631;
constexpr int ad_blastbelt_sound = 3643;
constexpr int ad_invincible_sound = 3040;
constexpr int ad_invisible_sound = 3042;
constexpr int ad_airtank_bubbles = 3638;
constexpr int ad_airtank_sound = 3635;
constexpr int ad_airtank_level = 3637;
constexpr int ad_airtank_silent = 3636;
} // namespace fld
namespace qb
{
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_client_power.qc:13
void ad_ResetPowerInvRing (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10358, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_INVISIBILITY);
		t0 = E(ad_targ)->items - (float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
		QSETF(ad_targ, fld::items, 484955, t0);
		// ad_targ.ad_invisible_finished = ad_targ.ad_invisible_time = 0;
		QSETF(ad_targ, fld::ad_invisible_time, 484957, 0.0f);
		QSETF(ad_targ, fld::ad_invisible_finished, 484959, 0.0f);
		// ad_targ.modelindex = ad_modelindex_player;
		QSETF(ad_targ, fld::modelindex, 484961, G->ad_modelindex_player);
		// ad_targ.frame = 0;
		QSETF(ad_targ, fld::frame, 484963, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.items & ad_IT_INVISIBILITY) {
	if ((float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		// if (ad_targ.ad_invisible_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_invisible_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_invisible_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_invisible_finished, 484975, G->time + ad_powtimer);
			// ad_targ.ad_invisible_time = 1;
			QSETF(ad_targ, fld::ad_invisible_time, 484977, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:33
void ad_ResetPowerPent (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10359, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_INVULNERABILITY);
		t0 = E(ad_targ)->items - (float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
		QSETF(ad_targ, fld::items, 484986, t0);
		// ad_targ.ad_invincible_finished = ad_targ.ad_invincible_time = 0;
		QSETF(ad_targ, fld::ad_invincible_time, 484988, 0.0f);
		QSETF(ad_targ, fld::ad_invincible_finished, 484990, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.items & ad_IT_INVULNERABILITY) {
	if ((float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
	{
		// if (ad_targ.ad_invincible_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_invincible_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_invincible_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_invincible_finished, 485002, G->time + ad_powtimer);
			// ad_targ.ad_invincible_time = 1;
			QSETF(ad_targ, fld::ad_invincible_time, 485004, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:50
void ad_ResetPowerEnvSuit (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10360, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_SUIT);
		t0 = E(ad_targ)->items - (float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
		QSETF(ad_targ, fld::items, 485013, t0);
		// ad_targ.ad_radsuit_finished = ad_targ.ad_rad_time = 0;
		QSETF(ad_targ, fld::ad_rad_time, 485015, 0.0f);
		QSETF(ad_targ, fld::ad_radsuit_finished, 485017, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.items & ad_IT_SUIT) {
	if ((float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		// if (ad_targ.ad_radsuit_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_radsuit_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_radsuit_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_radsuit_finished, 485029, G->time + ad_powtimer);
			// ad_targ.ad_rad_time = 1;
			QSETF(ad_targ, fld::ad_rad_time, 485031, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:67
void ad_ResetPowerQuad (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10361, 2);
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.super_damage_finished = ad_targ.super_time = 0;
		QSETF(ad_targ, fld::super_time, 485036, 0.0f);
		QSETF(ad_targ, fld::super_damage_finished, 485038, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.items & ad_IT_QUAD) {
	if ((float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
	{
		// if (ad_targ.super_damage_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->super_damage_finished > (G->time + ad_powtimer))
		{
			// ad_targ.super_damage_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::super_damage_finished, 485050, G->time + ad_powtimer);
			// ad_targ.super_time = 1;
			QSETF(ad_targ, fld::super_time, 485052, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:81
void ad_ResetPowerQuadItem (int ad_targ)
{
	QCPP_ENTERF(10362, 7);
	float t0;
	// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_QUAD);
	t0 = E(ad_targ)->items - (float)((int)E(ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	QSETF(ad_targ, fld::items, 485059, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:87
void ad_ResetPowerSharp (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10363, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTSHARP);
		t0 = E(ad_targ)->ad_moditems - (float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
		QSETF(ad_targ, fld::ad_moditems, 485068, t0);
		// ad_targ.ad_sharpshoot_finished = ad_targ.ad_sharpshoot_time = 0;
		QSETF(ad_targ, fld::ad_sharpshoot_time, 485070, 0.0f);
		QSETF(ad_targ, fld::ad_sharpshoot_finished, 485072, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTSHARP) {
	if ((float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		// if (ad_targ.ad_sharpshoot_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_sharpshoot_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_sharpshoot_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_sharpshoot_finished, 485084, G->time + ad_powtimer);
			// ad_targ.ad_sharpshoot_time = 1;
			QSETF(ad_targ, fld::ad_sharpshoot_time, 485086, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:104
void ad_ResetPowerPiercer (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10364, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTPIERCE);
		t0 = E(ad_targ)->ad_moditems - (float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
		QSETF(ad_targ, fld::ad_moditems, 485095, t0);
		// ad_targ.ad_nailpiercer_finished = ad_targ.ad_nailpiercer_time = 0;
		QSETF(ad_targ, fld::ad_nailpiercer_time, 485097, 0.0f);
		QSETF(ad_targ, fld::ad_nailpiercer_finished, 485099, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTPIERCE) {
	if ((float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
	{
		// if (ad_targ.ad_nailpiercer_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_nailpiercer_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_nailpiercer_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_nailpiercer_finished, 485111, G->time + ad_powtimer);
			// ad_targ.ad_nailpiercer_time = 1;
			QSETF(ad_targ, fld::ad_nailpiercer_time, 485113, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:121
void ad_ResetPowerLavaShield (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10365, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTLAVASHIELD);
		t0 = E(ad_targ)->ad_moditems - (float)((int)E(ad_targ)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		QSETF(ad_targ, fld::ad_moditems, 485122, t0);
		// ad_targ.ad_lavashield_finished = ad_targ.ad_lavashield_time = 0;
		QSETF(ad_targ, fld::ad_lavashield_time, 485124, 0.0f);
		QSETF(ad_targ, fld::ad_lavashield_finished, 485126, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTLAVASHIELD) {
	if ((float)((int)E(ad_targ)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// if (ad_targ.ad_lavashield_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_lavashield_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_lavashield_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_lavashield_finished, 485138, G->time + ad_powtimer);
			// ad_targ.ad_lavashield_time = 1;
			QSETF(ad_targ, fld::ad_lavashield_time, 485140, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:138
void ad_ResetPowerAirTank (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10366, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTAIRTANK);
		t0 = E(ad_targ)->ad_moditems - (float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_);
		QSETF(ad_targ, fld::ad_moditems, 485149, t0);
		// ad_targ.ad_airtank_finished = ad_targ.ad_airtank_time = 0;
		QSETF(ad_targ, fld::ad_airtank_time, 485151, 0.0f);
		QSETF(ad_targ, fld::ad_airtank_finished, 485153, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTAIRTANK) {
	if ((float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		// if (ad_targ.ad_airtank_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_airtank_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_airtank_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_airtank_finished, 485165, G->time + ad_powtimer);
			// ad_targ.ad_airtank_time = 1;
			QSETF(ad_targ, fld::ad_airtank_time, 485167, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:155
void ad_ResetPowerBlastbelt (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10367, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTBLASTBELT);
		t0 = E(ad_targ)->ad_moditems - (float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
		QSETF(ad_targ, fld::ad_moditems, 485176, t0);
		// ad_targ.ad_blastbelt_finished = ad_targ.ad_blastbelt_time = 0;
		QSETF(ad_targ, fld::ad_blastbelt_time, 485178, 0.0f);
		QSETF(ad_targ, fld::ad_blastbelt_finished, 485180, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTBLASTBELT) {
	if ((float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		// if (ad_targ.ad_blastbelt_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_blastbelt_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_blastbelt_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_blastbelt_finished, 485192, G->time + ad_powtimer);
			// ad_targ.ad_blastbelt_time = 1;
			QSETF(ad_targ, fld::ad_blastbelt_time, 485194, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:172
void ad_ResetPowerJumpBoots (int ad_targ, float ad_powtimer)
{
	QCPP_ENTERF(10368, 2);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTJUMPBOOTS);
		t0 = E(ad_targ)->ad_moditems - (float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
		QSETF(ad_targ, fld::ad_moditems, 485203, t0);
		// ad_targ.ad_jumpboots_finished = ad_targ.ad_jumpboots_time = 0;
		QSETF(ad_targ, fld::ad_jumpboots_time, 485205, 0.0f);
		QSETF(ad_targ, fld::ad_jumpboots_finished, 485207, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTJUMPBOOTS) {
	if ((float)((int)E(ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
	{
		// if (ad_targ.ad_jumpboots_finished > (time + ad_powtimer) ) {
		if (E(ad_targ)->ad_jumpboots_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_jumpboots_finished = time + ad_powtimer;
			QSETF(ad_targ, fld::ad_jumpboots_finished, 485219, G->time + ad_powtimer);
			// ad_targ.ad_jumpboots_time = 1;
			QSETF(ad_targ, fld::ad_jumpboots_time, 485221, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:189
void ad_ResetPowerSystem (int ad_targ, float ad_powtimer, float ad_novania)
{
	QCPP_ENTERF(10369, 3);
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.effects = 0;
	QSETF(ad_targ, fld::effects, 485228, 0.0f);
	// ad_ResetPowerInvRing(ad_targ, ad_powtimer);
	qc::ad_ResetPowerInvRing(ad_targ, ad_powtimer);
	// ad_ResetPowerPent(ad_targ, ad_powtimer);
	qc::ad_ResetPowerPent(ad_targ, ad_powtimer);
	// ad_ResetPowerEnvSuit(ad_targ, ad_powtimer);
	qc::ad_ResetPowerEnvSuit(ad_targ, ad_powtimer);
	// ad_ResetPowerQuad(ad_targ, ad_powtimer);
	qc::ad_ResetPowerQuad(ad_targ, ad_powtimer);
	// ad_ResetPowerSharp(ad_targ, ad_powtimer);
	qc::ad_ResetPowerSharp(ad_targ, ad_powtimer);
	// ad_ResetPowerPiercer(ad_targ, ad_powtimer);
	qc::ad_ResetPowerPiercer(ad_targ, ad_powtimer);
	// if (ad_novania) {
	if (ad_novania != 0.0f)
	{
		// ad_ResetPowerLavaShield(ad_targ, ad_powtimer);
		qc::ad_ResetPowerLavaShield(ad_targ, ad_powtimer);
		// ad_ResetPowerAirTank(ad_targ, ad_powtimer);
		qc::ad_ResetPowerAirTank(ad_targ, ad_powtimer);
		// ad_ResetPowerBlastbelt(ad_targ, ad_powtimer);
		qc::ad_ResetPowerBlastbelt(ad_targ, ad_powtimer);
		// ad_ResetPowerJumpBoots(ad_targ, ad_powtimer);
		qc::ad_ResetPowerJumpBoots(ad_targ, ad_powtimer);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:211
void ad_PlayLavaShieldSound (int ad_targ)
{
	QCPP_ENTERF(10370, 3);
	float t0;
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.ad_air_finished = time + ad_WATER_AIR;
	QSETF(ad_targ, fld::ad_air_finished, 485268, G->time + G->IID_EMPATHY_SHIELDS_);
	// if (ad_targ.ad_lavashield_sound < time) {
	if (E(ad_targ)->ad_lavashield_sound < G->time)
	{
		// if (ad_targ.ad_lavashield_volume > 0) {
		if (E(ad_targ)->ad_lavashield_volume > 0.0f)
		{
			// ad_targ.volume = (0.5 + random() * 0.5) * ad_targ.ad_lavashield_volume;
			t0 = qbi::random() * 0.5f;
			t0 = (0.5f + t0) * E(ad_targ)->ad_lavashield_volume;
			QSETF(ad_targ, fld::volume, 485281, t0);
			// if (ad_targ.volume > 1) ad_targ.volume = 1;
			if (E(ad_targ)->volume > 1.0f)
			{
				QSETF(ad_targ, fld::volume, 485286, 1.0f);
			}
			// sound (ad_targ, ad_CHAN_ITEM, ad_SOUND_ARTLSHIELD3, ad_targ.volume, ad_ATTN_NORM);
			qc::sound(ad_targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTLSHIELD3, E(ad_targ)->volume, G->TRUE_);
		}
		// ad_targ.ad_lavashield_sound = time + 2;
		QSETF(ad_targ, fld::ad_lavashield_sound, 485295, G->time + 2.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:231
void ad_PlayBlastBeltSound (int ad_targ)
{
	QCPP_ENTERF(10371, 3);
	float t0;
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_blastbelt_sound < time) {
	if (E(ad_targ)->ad_blastbelt_sound < G->time)
	{
		// if (ad_targ.ad_blastbelt_volume > 0) {
		if (E(ad_targ)->ad_blastbelt_volume > 0.0f)
		{
			// ad_targ.volume = (0.5 + random() * 0.5) * ad_targ.ad_blastbelt_volume;
			t0 = qbi::random() * 0.5f;
			t0 = (0.5f + t0) * E(ad_targ)->ad_blastbelt_volume;
			QSETF(ad_targ, fld::volume, 485313, t0);
			// if (ad_targ.volume > 1) ad_targ.volume = 1;
			if (E(ad_targ)->volume > 1.0f)
			{
				QSETF(ad_targ, fld::volume, 485318, 1.0f);
			}
			// sound (ad_targ, ad_CHAN_ITEM, ad_SOUND_ARTBLASTBELT3, ad_targ.volume, ad_ATTN_NORM);
			qc::sound(ad_targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTBLASTBELT3, E(ad_targ)->volume, G->TRUE_);
		}
		// ad_targ.ad_blastbelt_sound = time + 2;
		QSETF(ad_targ, fld::ad_blastbelt_sound, 485327, G->time + 2.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:249
void ad_PlayPentagramSound (int ad_targ)
{
	QCPP_ENTERF(10372, 3);
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_invincible_sound < time) {
	if (E(ad_targ)->ad_invincible_sound < G->time)
	{
		// sound (ad_targ, ad_CHAN_ITEM, ad_SOUND_ARTPENT3, 1, ad_ATTN_NORM);
		qc::sound(ad_targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTPENT3, 1.0f, G->TRUE_);
		// ad_targ.ad_invincible_sound = time + 2;
		QSETF(ad_targ, fld::ad_invincible_sound, 485344, G->time + 2.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_power.qc:262
void ad_ClientPowerups ()
{
	QCPP_ENTERF(10373, 3);
	float t0;
	int t1 = I(86457); // (read before written on a path: the VM's slot)
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_invisible_finished > 0) {
	if (E(G->self)->ad_invisible_finished > 0.0f)
	{
		// if (self.ad_invisible_sound < time) {
		if (E(G->self)->ad_invisible_sound < G->time)
		{
			// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTINV3, 0.5, ad_ATTN_IDLE);
			qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTINV3, 0.5f, G->VR_ATT_DAGGER_);
			// self.ad_invisible_sound = time + ((random() * 3) + 1);
			t0 = qbi::random() * 3.0f;
			QSETF(G->self, fld::ad_invisible_sound, 485373, G->time + (t0 + 1.0f));
		}
		// if (self.ad_invisible_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->ad_invisible_finished < QF(t1))
		{
			// if (self.ad_invisible_time == 1) {
			if (E(G->self)->ad_invisible_time == 1.0f)
			{
				// sprint (self, "Ring of Shadows magic is fading\n");
				qc::sprint(G->self, QSTR(56570, "Ring of Shadows magic is fading\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTINV2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTINV2, 1.0f, G->TRUE_);
				// self.ad_invisible_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_invisible_time, 485395);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.ad_invisible_time < time) {
			if (E(G->self)->ad_invisible_time < G->time)
			{
				// self.ad_invisible_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_invisible_time, 485401);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.ad_invisible_finished < time) ad_ResetPowerInvRing(self,0);
		}
		if (E(G->self)->ad_invisible_finished < G->time)
		{
			qc::ad_ResetPowerInvRing(G->self, 0.0f);
			// else {
			// self.modelindex = ad_modelindex_eyes;
		}
		else
		{
			QSETF(G->self, fld::modelindex, 485413, G->ad_modelindex_eyes);
			// self.frame = 0;
			QSETF(G->self, fld::frame, 485415, 0.0f);
			// if (self.ad_radsuit_finished > 0) {
		}
	}
	if (E(G->self)->ad_radsuit_finished > 0.0f)
	{
		// self.ad_air_finished = time + ad_WATER_AIR; // don't drown
		QSETF(G->self, fld::ad_air_finished, 485421, G->time + G->IID_EMPATHY_SHIELDS_);
		// if (self.ad_radsuit_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->ad_radsuit_finished < QF(t1))
		{
			// if (self.ad_rad_time == 1) {
			if (E(G->self)->ad_rad_time == 1.0f)
			{
				// sprint (self, "Air supply in Biosuit expiring!\n");
				qc::sprint(G->self, QSTR(67770, "Air supply in Biosuit expiring!\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTSUIT2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTSUIT2, 1.0f, G->TRUE_);
				// self.ad_rad_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_rad_time, 485443);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.ad_rad_time < time) {
			if (E(G->self)->ad_rad_time < G->time)
			{
				// self.ad_rad_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_rad_time, 485449);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.ad_radsuit_finished < time) ad_ResetPowerEnvSuit(self,0);
		}
		if (E(G->self)->ad_radsuit_finished < G->time)
		{
			qc::ad_ResetPowerEnvSuit(G->self, 0.0f);
		}
		// if (self.ad_invincible_finished > 0) {
	}
	if (E(G->self)->ad_invincible_finished > 0.0f)
	{
		// if (self.ad_invincible_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->ad_invincible_finished < QF(t1))
		{
			// if (self.ad_invincible_time == 1) {
			if (E(G->self)->ad_invincible_time == 1.0f)
			{
				// sprint (self, "Protection is almost burned out!\n");
				qc::sprint(G->self, QSTR(67771, "Protection is almost burned out!\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTPENT2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTPENT2, 1.0f, G->TRUE_);
				// self.ad_invincible_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_invincible_time, 485483);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.ad_invincible_time < time) {
			if (E(G->self)->ad_invincible_time < G->time)
			{
				// self.ad_invincible_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_invincible_time, 485489);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.ad_invincible_finished < time) ad_ResetPowerPent(self,0);
		}
		if (E(G->self)->ad_invincible_finished < G->time)
		{
			qc::ad_ResetPowerPent(G->self, 0.0f);
		}
		// if (self.super_damage_finished > 0) {
	}
	if (E(G->self)->super_damage_finished > 0.0f)
	{
		// if (self.super_damage_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->super_damage_finished < QF(t1))
		{
			// if (self.super_time == 1) {
			if (E(G->self)->super_time == 1.0f)
			{
				// sprint (self, "Quad Damage is wearing off!\n");
				qc::sprint(G->self, QSTR(67772, "Quad Damage is wearing off!\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTQUAD2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTQUAD2, 1.0f, G->TRUE_);
				// self.super_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::super_time, 485523);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.super_time < time) {
			if (E(G->self)->super_time < G->time)
			{
				// self.super_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::super_time, 485529);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.super_damage_finished < time) ad_ResetPowerQuad(self,0);
		}
		if (E(G->self)->super_damage_finished < G->time)
		{
			qc::ad_ResetPowerQuad(G->self, 0.0f);
		}
		// if (self.ad_lavashield_finished > 0) {
	}
	if (E(G->self)->ad_lavashield_finished > 0.0f)
	{
		// if (self.ad_lavashield_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->ad_lavashield_finished < QF(t1))
		{
			// if (self.ad_lavashield_time == 1) {
			if (E(G->self)->ad_lavashield_time == 1.0f)
			{
				// sprint (self, "Aegis is falling apart!\n");
				qc::sprint(G->self, QSTR(67773, "Aegis is falling apart!\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTLSHIELD2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTLSHIELD2, 1.0f, G->TRUE_);
				// self.ad_lavashield_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_lavashield_time, 485563);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.ad_lavashield_time < time) {
			if (E(G->self)->ad_lavashield_time < G->time)
			{
				// self.ad_lavashield_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_lavashield_time, 485569);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.ad_lavashield_finished < time) ad_ResetPowerLavaShield(self,0);
		}
		if (E(G->self)->ad_lavashield_finished < G->time)
		{
			qc::ad_ResetPowerLavaShield(G->self, 0.0f);
		}
		// if (self.ad_airtank_finished > 0 || self.ad_airtank_finished == -1) {
	}
	t0 = E(G->self)->ad_airtank_finished > 0.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_airtank_finished == -1.0f);
	}
	if (t0 || QF(t1))
	{
		// self.ad_air_finished = time + 12;  // don't drown
		QSETF(G->self, fld::ad_air_finished, 485588, G->time + 12.0f);
		// if (self.waterlevel == 3) {
		if (E(G->self)->waterlevel == 3.0f)
		{
			// if (self.ad_airtank_bubbles < time) {
			if (E(G->self)->ad_airtank_bubbles < G->time)
			{
				// self.ad_airtank_bubbles = time + 0.5 + random();
				t0 = G->time + 0.5f;
				t0 = t0 + qbi::random();
				QSETF(G->self, fld::ad_airtank_bubbles, 485599, t0);
				// ad_particle_debuff(self.origin, 16, rint(10+random()*40), ad_PARTICLE_BURST_BLUE);
				t0 = qbi::random() * 40.0f;
				F(OFS_RETURN) = qbi::rint(10.0f + t0);
				qc::ad_particle_debuff(E(G->self)->origin, 16.0f, F(OFS_RETURN), G->FL_CLIENT_);
			}
			// if (self.ad_airtank_level != self.waterlevel) {
		}
		t1 = QI(E(G->self)->waterlevel);
		if (E(G->self)->ad_airtank_level != QF(t1))
		{
			// if (self.ad_airtank_level > 2 && self.waterlevel < 3)
			t0 = E(G->self)->ad_airtank_level > 2.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->waterlevel < 3.0f);
			}
			if (t0 && QF(t1))
			{
				// self.ad_airtank_sound = 0;
				QSETF(G->self, fld::ad_airtank_sound, 485621, 0.0f);
				// else if (self.ad_airtank_level < 3 && self.waterlevel > 2)
			}
			else
			{
				t0 = E(G->self)->ad_airtank_level < 3.0f;
				if (QI(t0))
				{
					t1 = QI(E(G->self)->waterlevel > 2.0f);
				}
				if (t0 && QF(t1))
				{
					// self.ad_airtank_sound = 0;
					QSETF(G->self, fld::ad_airtank_sound, 485631, 0.0f);
				}
				// self.ad_airtank_level = self.waterlevel;
			}
			t1 = QCPP_ADDRESS(G->self, fld::ad_airtank_level, 485634);
			QCPP_STOREP(t1, QI(E(G->self)->waterlevel));
		}
		// if (self.ad_airtank_sound < time && self.ad_airtank_silent == ad_FALSE) {
		t0 = E(G->self)->ad_airtank_sound < G->time;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_airtank_silent == G->cVR_OffHand);
		}
		if (t0 && QF(t1))
		{
			// if (self.waterlevel == 3) {
			if (E(G->self)->waterlevel == 3.0f)
			{
				// if (self.ad_airtank_volume > 0) {
				if (E(G->self)->ad_airtank_volume > 0.0f)
				{
					// self.volume = (0.5 + random() * 0.5) * self.ad_airtank_volume;
					t0 = qbi::random() * 0.5f;
					t0 = (0.5f + t0) * E(G->self)->ad_airtank_volume;
					QSETF(G->self, fld::volume, 485654, t0);
					// if (self.volume > 1) self.volume = 1;
					if (E(G->self)->volume > 1.0f)
					{
						QSETF(G->self, fld::volume, 485659, 1.0f);
					}
					// sound (self, ad_CHAN_ITEM, ad_SOUND_ARTAIRTANK3, self.volume, ad_ATTN_IDLE);
					qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTAIRTANK3, E(G->self)->volume, G->VR_ATT_DAGGER_);
				}
				// self.ad_airtank_sound = time + 4;
				t1 = QCPP_ADDRESS(G->self, fld::ad_airtank_sound, 485668);
				QCPP_STOREP(t1, QI(G->time + 4.0f));
				// else {
				// if (!self.ad_airtank_outwater) {
			}
			else if (!QI(E(G->self)->ad_airtank_outwater))
			{
				// if (self.ad_airtank_volume > 0) {
				if (E(G->self)->ad_airtank_volume > 0.0f)
				{
					// self.volume = (0.3 + random() * 0.3) * self.ad_airtank_volume;
					t0 = qbi::random() * 0.300000012f;
					t0 = (0.300000012f + t0) * E(G->self)->ad_airtank_volume;
					QSETF(G->self, fld::volume, 485681, t0);
					// if (self.volume > 1) self.volume = 1;
					if (E(G->self)->volume > 1.0f)
					{
						QSETF(G->self, fld::volume, 485686, 1.0f);
					}
					// sound (self, ad_CHAN_ITEM, ad_SOUND_ARTAIRTANK3B, self.volume, ad_ATTN_IDLE);
					qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTAIRTANK3B, E(G->self)->volume, G->VR_ATT_DAGGER_);
				}
				// self.ad_airtank_sound = time + 3 + random();
				t0 = G->time + 3.0f;
				t0 = t0 + qbi::random();
				t1 = QCPP_ADDRESS(G->self, fld::ad_airtank_sound, 485697);
				QCPP_STOREP(t1, QI(t0));
			}
			// if (self.ad_airtank_finished > -1) {
		}
		if (E(G->self)->ad_airtank_finished > -1.0f)
		{
			// if (self.ad_airtank_finished < time + ad_PWR_FADING) {
			t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			if (E(G->self)->ad_airtank_finished < QF(t1))
			{
				// self.ad_airtank_sound = time + 4; // Stop breathing sound
				t1 = QCPP_ADDRESS(G->self, fld::ad_airtank_sound, 485707);
				QCPP_STOREP(t1, QI(G->time + 4.0f));
				// self.ad_airtank_silent = ad_FALSE; // Reset sound suppression
				QSETF(G->self, fld::ad_airtank_silent, 485709, 0.0f);
				// if (self.ad_airtank_time == 1) {
				if (E(G->self)->ad_airtank_time == 1.0f)
				{
					// sprint (self, "Air supply in Tanks is expiring\n");
					qc::sprint(G->self, QSTR(67774, "Air supply in Tanks is expiring\n"));
					// stuffcmd (self, "bf\n");
					qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
					// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTAIRTANK2, 1, ad_ATTN_NORM);
					qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTAIRTANK2, 1.0f, G->TRUE_);
					// self.ad_airtank_time = time + 1;
					t1 = QCPP_ADDRESS(G->self, fld::ad_airtank_time, 485727);
					QCPP_STOREP(t1, QI(G->time + 1.0f));
				}
				// if (self.ad_airtank_time < time) {
				if (E(G->self)->ad_airtank_time < G->time)
				{
					// self.ad_airtank_time = time + 1;
					t1 = QCPP_ADDRESS(G->self, fld::ad_airtank_time, 485733);
					QCPP_STOREP(t1, QI(G->time + 1.0f));
					// stuffcmd (self, "bf\n");
					qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				}
				// if (self.ad_airtank_finished < time) ad_ResetPowerAirTank(self,0);
			}
			if (E(G->self)->ad_airtank_finished < G->time)
			{
				qc::ad_ResetPowerAirTank(G->self, 0.0f);
			}
			// if (self.ad_blastbelt_finished > 0) {
		}
	}
	if (E(G->self)->ad_blastbelt_finished > 0.0f)
	{
		// if (self.ad_blastbelt_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->ad_blastbelt_finished < QF(t1))
		{
			// if (self.ad_blastbelt_time == 1) {
			if (E(G->self)->ad_blastbelt_time == 1.0f)
			{
				// sprint (self, "Blast belt is failing\n");
				qc::sprint(G->self, QSTR(67775, "Blast belt is failing\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTBLASTBELT2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTBLASTBELT2, 1.0f, G->TRUE_);
				// self.ad_blastbelt_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_blastbelt_time, 485767);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.ad_blastbelt_time < time) {
			if (E(G->self)->ad_blastbelt_time < G->time)
			{
				// self.ad_blastbelt_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_blastbelt_time, 485773);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.ad_blastbelt_finished < time) ad_ResetPowerBlastbelt(self,0);
		}
		if (E(G->self)->ad_blastbelt_finished < G->time)
		{
			qc::ad_ResetPowerBlastbelt(G->self, 0.0f);
		}
		// if (self.ad_jumpboots_finished > 0) {
	}
	if (E(G->self)->ad_jumpboots_finished > 0.0f)
	{
		// if (self.ad_jumpboots_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->ad_jumpboots_finished < QF(t1))
		{
			// if (self.ad_jumpboots_time == 1) {
			if (E(G->self)->ad_jumpboots_time == 1.0f)
			{
				// sprint (self, "Jump Boots are wearing off\n");
				qc::sprint(G->self, QSTR(67776, "Jump Boots are wearing off\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTJUMPBOOTS2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTJUMPBOOTS2, 1.0f, G->TRUE_);
				// self.ad_jumpboots_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_jumpboots_time, 485807);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.ad_jumpboots_time < time) {
			if (E(G->self)->ad_jumpboots_time < G->time)
			{
				// self.ad_jumpboots_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_jumpboots_time, 485813);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.ad_jumpboots_finished < time) ad_ResetPowerJumpBoots(self,0);
		}
		if (E(G->self)->ad_jumpboots_finished < G->time)
		{
			qc::ad_ResetPowerJumpBoots(G->self, 0.0f);
		}
		// if (self.ad_sharpshoot_finished > 0) {
	}
	if (E(G->self)->ad_sharpshoot_finished > 0.0f)
	{
		// if (self.ad_sharpshoot_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->ad_sharpshoot_finished < QF(t1))
		{
			// if (self.ad_sharpshoot_time == 1) {
			if (E(G->self)->ad_sharpshoot_time == 1.0f)
			{
				// sprint (self, "Sharpshooter has almost gone\n");
				qc::sprint(G->self, QSTR(67777, "Sharpshooter has almost gone\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTSHARP2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTSHARP2, 1.0f, G->TRUE_);
				// self.ad_sharpshoot_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_sharpshoot_time, 485847);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.ad_sharpshoot_time < time) {
			if (E(G->self)->ad_sharpshoot_time < G->time)
			{
				// self.ad_sharpshoot_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_sharpshoot_time, 485853);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.ad_sharpshoot_finished < time) ad_ResetPowerSharp(self,0);
		}
		if (E(G->self)->ad_sharpshoot_finished < G->time)
		{
			qc::ad_ResetPowerSharp(G->self, 0.0f);
		}
		// if (self.ad_nailpiercer_finished > 0) {
	}
	if (E(G->self)->ad_nailpiercer_finished > 0.0f)
	{
		// if (self.ad_nailpiercer_finished < time + ad_PWR_FADING) {
		t1 = QI(G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (E(G->self)->ad_nailpiercer_finished < QF(t1))
		{
			// if (self.ad_nailpiercer_time == 1) {
			if (E(G->self)->ad_nailpiercer_time == 1.0f)
			{
				// sprint (self, "Nail Piercer is wearing off\n");
				qc::sprint(G->self, QSTR(67778, "Nail Piercer is wearing off\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTNAILP2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, G->ad_SOUND_ARTNAILP2, 1.0f, G->TRUE_);
				// self.ad_nailpiercer_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_nailpiercer_time, 485887);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
			}
			// if (self.ad_nailpiercer_time < time) {
			if (E(G->self)->ad_nailpiercer_time < G->time)
			{
				// self.ad_nailpiercer_time = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::ad_nailpiercer_time, 485893);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53890, "bf\n"));
			}
			// if (self.ad_nailpiercer_finished < time) ad_ResetPowerPiercer(self,0);
		}
		if (E(G->self)->ad_nailpiercer_finished < G->time)
		{
			qc::ad_ResetPowerPiercer(G->self, 0.0f);
		}
		// if (self.super_damage_finished == 0 && self.ad_sharpshoot_finished == 0
	}
	t0 = E(G->self)->super_damage_finished == 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_sharpshoot_finished == 0.0f);
	}
	t0 = t0 && QF(t1);
	// && self.ad_nailpiercer_finished == 0)
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_nailpiercer_finished == 0.0f);
	}
	if (t0 && QF(t1))
	{
		// ad_ResetPowerQuadItem(self);
		qc::ad_ResetPowerQuadItem(G->self);
	}
	// if (self.super_damage_finished > 0 || self.ad_invincible_finished > 0 ||
	t0 = E(G->self)->super_damage_finished > 0.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_invincible_finished > 0.0f);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		// self.ad_sharpshoot_finished > 0 || self.ad_nailpiercer_finished > 0) {
		t1 = QI(E(G->self)->ad_sharpshoot_finished > 0.0f);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_nailpiercer_finished > 0.0f);
	}
	if (t0 || QF(t1))
	{
		// self.effects = self.effects | ad_EF_DIMLIGHT;
		QSETF(G->self, fld::effects, 485934, (float)((int)E(G->self)->effects | (int)G->FL_CLIENT_));
		// };
		QCPP_LEAVE(); return;
	}
	// else self.effects = self.effects - (self.effects & ad_EF_DIMLIGHT);
	t0 = E(G->self)->effects - (float)((int)E(G->self)->effects & (int)G->FL_CLIENT_);
	QSETF(G->self, fld::effects, 485941, t0);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ResetPowerInvRing ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerInvRing (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerPent ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerPent (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerEnvSuit ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerEnvSuit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerQuad ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerQuad (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerQuadItem ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerQuadItem (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ResetPowerSharp ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerSharp (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerPiercer ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerPiercer (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerLavaShield ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerLavaShield (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerAirTank ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerAirTank (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerBlastbelt ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerBlastbelt (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerJumpBoots ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerJumpBoots (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ResetPowerSystem ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetPowerSystem (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_PlayLavaShieldSound ()
{
	float *const qg = qcvm->globals;
	qc::ad_PlayLavaShieldSound (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_PlayBlastBeltSound ()
{
	float *const qg = qcvm->globals;
	qc::ad_PlayBlastBeltSound (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_PlayPentagramSound ()
{
	float *const qg = qcvm->globals;
	qc::ad_PlayPentagramSound (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ClientPowerups ()
{
	float *const qg = qcvm->globals;
	qc::ad_ClientPowerups ();
	QCPP_DONEG();
}
} // namespace qct
