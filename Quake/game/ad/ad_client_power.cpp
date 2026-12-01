// ad_client_power.cpp -- the game code of QuakeC's ad/ad_client_power.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_power.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_invisible_time = 3041;
constexpr int ad_invincible_time = 3039;
constexpr int ad_rad_time = 3044;
constexpr int super_time = 485;
constexpr int ad_sharpshoot_time = 3655;
constexpr int ad_nailpiercer_time = 3658;
constexpr int ad_lavashield_time = 3630;
constexpr int ad_airtank_time = 3634;
constexpr int ad_blastbelt_time = 3642;
constexpr int ad_jumpboots_time = 3646;
constexpr int ad_airtank_sound = 3635;
constexpr int ad_airtank_level = 3637;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ResetPowerInvRing = 10358;
constexpr int ad_ResetPowerPent = 10359;
constexpr int ad_ResetPowerEnvSuit = 10360;
constexpr int ad_ResetPowerQuad = 10361;
constexpr int ad_ResetPowerQuadItem = 10362;
constexpr int ad_ResetPowerSharp = 10363;
constexpr int ad_ResetPowerPiercer = 10364;
constexpr int ad_ResetPowerLavaShield = 10365;
constexpr int ad_ResetPowerAirTank = 10366;
constexpr int ad_ResetPowerBlastbelt = 10367;
constexpr int ad_ResetPowerJumpBoots = 10368;
constexpr int ad_ResetPowerSystem = 10369;
constexpr int ad_PlayLavaShieldSound = 10370;
constexpr int ad_PlayBlastBeltSound = 10371;
constexpr int ad_PlayPentagramSound = 10372;
constexpr int ad_ClientPowerups = 10373;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm aegis_is_falling_apart_nl {67780}; // "Aegis is falling apart!\n"
constexpr game::StrImm air_supply_in_biosuit_expiring_nl {67777}; // "Air supply in Biosuit expiring!\n"
constexpr game::StrImm air_supply_in_tanks_is_expiring {67781}; // "Air supply in Tanks is expiring\n"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm blast_belt_is_failing_nl {67782}; // "Blast belt is failing\n"
constexpr game::StrImm jump_boots_are_wearing_off_nl {67783}; // "Jump Boots are wearing off\n"
constexpr game::StrImm nail_piercer_is_wearing_off_nl {67785}; // "Nail Piercer is wearing off\n"
constexpr game::StrImm protection_is_almost_burned_out_nl {67778}; // "Protection is almost burned out!\n"
constexpr game::StrImm quad_damage_is_wearing_off_nl {67779}; // "Quad Damage is wearing off!\n"
constexpr game::StrImm ring_of_shadows_magic_is_fading {56577}; // "Ring of Shadows magic is fading\n"
constexpr game::StrImm sharpshooter_has_almost_gone_nl {67784}; // "Sharpshooter has almost gone\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_client_power.qc:13
void ad_ResetPowerInvRing (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerInvRing);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_INVISIBILITY);
		t0 = E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
		ad_targ.set (&qfields::items, t0);
		// ad_targ.ad_invisible_finished = ad_targ.ad_invisible_time = 0;
		ad_targ.set (&qfields::ad_invisible_time, 0.0f);
		ad_targ.set (&qfields::ad_invisible_finished, 0.0f);
		// ad_targ.modelindex = ad_modelindex_player;
		ad_targ.set (&qfields::modelindex, G->ad_modelindex_player);
		// ad_targ.frame = 0;
		ad_targ.set (&qfields::frame, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.items & ad_IT_INVISIBILITY) {
	if ((float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		// if (ad_targ.ad_invisible_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_invisible_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_invisible_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_invisible_finished, G->time + ad_powtimer);
			// ad_targ.ad_invisible_time = 1;
			ad_targ.set (&qfields::ad_invisible_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:33
void ad_ResetPowerPent (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerPent);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_INVULNERABILITY);
		t0 = E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
		ad_targ.set (&qfields::items, t0);
		// ad_targ.ad_invincible_finished = ad_targ.ad_invincible_time = 0;
		ad_targ.set (&qfields::ad_invincible_time, 0.0f);
		ad_targ.set (&qfields::ad_invincible_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.items & ad_IT_INVULNERABILITY) {
	if ((float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
	{
		// if (ad_targ.ad_invincible_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_invincible_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_invincible_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_invincible_finished, G->time + ad_powtimer);
			// ad_targ.ad_invincible_time = 1;
			ad_targ.set (&qfields::ad_invincible_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:50
void ad_ResetPowerEnvSuit (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerEnvSuit);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_SUIT);
		t0 = E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
		ad_targ.set (&qfields::items, t0);
		// ad_targ.ad_radsuit_finished = ad_targ.ad_rad_time = 0;
		ad_targ.set (&qfields::ad_rad_time, 0.0f);
		ad_targ.set (&qfields::ad_radsuit_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.items & ad_IT_SUIT) {
	if ((float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		// if (ad_targ.ad_radsuit_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_radsuit_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_radsuit_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_radsuit_finished, G->time + ad_powtimer);
			// ad_targ.ad_rad_time = 1;
			ad_targ.set (&qfields::ad_rad_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:67
void ad_ResetPowerQuad (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerQuad);
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.super_damage_finished = ad_targ.super_time = 0;
		ad_targ.set (&qfields::super_time, 0.0f);
		ad_targ.set (&qfields::super_damage_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.items & ad_IT_QUAD) {
	if ((float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
	{
		// if (ad_targ.super_damage_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->super_damage_finished > (G->time + ad_powtimer))
		{
			// ad_targ.super_damage_finished = time + ad_powtimer;
			ad_targ.set (&qfields::super_damage_finished, G->time + ad_powtimer);
			// ad_targ.super_time = 1;
			ad_targ.set (&qfields::super_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:81
void ad_ResetPowerQuadItem (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerQuadItem);
	float t0;
	// ad_targ.items = ad_targ.items - (ad_targ.items & ad_IT_QUAD);
	t0 = E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	ad_targ.set (&qfields::items, t0);
	// };
}

// ad/ad_client_power.qc:87
void ad_ResetPowerSharp (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerSharp);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTSHARP);
		t0 = E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
		ad_targ.set (&qfields::ad_moditems, t0);
		// ad_targ.ad_sharpshoot_finished = ad_targ.ad_sharpshoot_time = 0;
		ad_targ.set (&qfields::ad_sharpshoot_time, 0.0f);
		ad_targ.set (&qfields::ad_sharpshoot_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTSHARP) {
	if ((float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		// if (ad_targ.ad_sharpshoot_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_sharpshoot_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_sharpshoot_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_sharpshoot_finished, G->time + ad_powtimer);
			// ad_targ.ad_sharpshoot_time = 1;
			ad_targ.set (&qfields::ad_sharpshoot_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:104
void ad_ResetPowerPiercer (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerPiercer);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTPIERCE);
		t0 = E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
		ad_targ.set (&qfields::ad_moditems, t0);
		// ad_targ.ad_nailpiercer_finished = ad_targ.ad_nailpiercer_time = 0;
		ad_targ.set (&qfields::ad_nailpiercer_time, 0.0f);
		ad_targ.set (&qfields::ad_nailpiercer_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTPIERCE) {
	if ((float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
	{
		// if (ad_targ.ad_nailpiercer_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_nailpiercer_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_nailpiercer_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_nailpiercer_finished, G->time + ad_powtimer);
			// ad_targ.ad_nailpiercer_time = 1;
			ad_targ.set (&qfields::ad_nailpiercer_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:121
void ad_ResetPowerLavaShield (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerLavaShield);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTLAVASHIELD);
		t0 = E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		ad_targ.set (&qfields::ad_moditems, t0);
		// ad_targ.ad_lavashield_finished = ad_targ.ad_lavashield_time = 0;
		ad_targ.set (&qfields::ad_lavashield_time, 0.0f);
		ad_targ.set (&qfields::ad_lavashield_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTLAVASHIELD) {
	if ((float)((int)E (ad_targ)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// if (ad_targ.ad_lavashield_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_lavashield_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_lavashield_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_lavashield_finished, G->time + ad_powtimer);
			// ad_targ.ad_lavashield_time = 1;
			ad_targ.set (&qfields::ad_lavashield_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:138
void ad_ResetPowerAirTank (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerAirTank);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTAIRTANK);
		t0 = E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_);
		ad_targ.set (&qfields::ad_moditems, t0);
		// ad_targ.ad_airtank_finished = ad_targ.ad_airtank_time = 0;
		ad_targ.set (&qfields::ad_airtank_time, 0.0f);
		ad_targ.set (&qfields::ad_airtank_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTAIRTANK) {
	if ((float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		// if (ad_targ.ad_airtank_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_airtank_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_airtank_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_airtank_finished, G->time + ad_powtimer);
			// ad_targ.ad_airtank_time = 1;
			ad_targ.set (&qfields::ad_airtank_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:155
void ad_ResetPowerBlastbelt (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerBlastbelt);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTBLASTBELT);
		t0 = E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
		ad_targ.set (&qfields::ad_moditems, t0);
		// ad_targ.ad_blastbelt_finished = ad_targ.ad_blastbelt_time = 0;
		ad_targ.set (&qfields::ad_blastbelt_time, 0.0f);
		ad_targ.set (&qfields::ad_blastbelt_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTBLASTBELT) {
	if ((float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		// if (ad_targ.ad_blastbelt_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_blastbelt_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_blastbelt_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_blastbelt_finished, G->time + ad_powtimer);
			// ad_targ.ad_blastbelt_time = 1;
			ad_targ.set (&qfields::ad_blastbelt_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:172
void ad_ResetPowerJumpBoots (Ent ad_targ, float ad_powtimer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerJumpBoots);
	float t0;
	// if (ad_powtimer == 0) {
	if (ad_powtimer == 0.0f)
	{
		// ad_targ.ad_moditems = ad_targ.ad_moditems - (ad_targ.ad_moditems & ad_IT_ARTJUMPBOOTS);
		t0 = E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
		ad_targ.set (&qfields::ad_moditems, t0);
		// ad_targ.ad_jumpboots_finished = ad_targ.ad_jumpboots_time = 0;
		ad_targ.set (&qfields::ad_jumpboots_time, 0.0f);
		ad_targ.set (&qfields::ad_jumpboots_finished, 0.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_moditems & ad_IT_ARTJUMPBOOTS) {
	if ((float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
	{
		// if (ad_targ.ad_jumpboots_finished > (time + ad_powtimer) ) {
		if (E (ad_targ)->ad_jumpboots_finished > (G->time + ad_powtimer))
		{
			// ad_targ.ad_jumpboots_finished = time + ad_powtimer;
			ad_targ.set (&qfields::ad_jumpboots_finished, G->time + ad_powtimer);
			// ad_targ.ad_jumpboots_time = 1;
			ad_targ.set (&qfields::ad_jumpboots_time, 1.0f);
		}
		// };
	}
}

// ad/ad_client_power.qc:189
void ad_ResetPowerSystem (Ent ad_targ, float ad_powtimer, float ad_novania)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetPowerSystem);
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// ad_targ.effects = 0;
	ad_targ.set (&qfields::effects, 0.0f);
	// ad_ResetPowerInvRing(ad_targ, ad_powtimer);
	qc::ad_ResetPowerInvRing (ad_targ, ad_powtimer);
	// ad_ResetPowerPent(ad_targ, ad_powtimer);
	qc::ad_ResetPowerPent (ad_targ, ad_powtimer);
	// ad_ResetPowerEnvSuit(ad_targ, ad_powtimer);
	qc::ad_ResetPowerEnvSuit (ad_targ, ad_powtimer);
	// ad_ResetPowerQuad(ad_targ, ad_powtimer);
	qc::ad_ResetPowerQuad (ad_targ, ad_powtimer);
	// ad_ResetPowerSharp(ad_targ, ad_powtimer);
	qc::ad_ResetPowerSharp (ad_targ, ad_powtimer);
	// ad_ResetPowerPiercer(ad_targ, ad_powtimer);
	qc::ad_ResetPowerPiercer (ad_targ, ad_powtimer);
	// if (ad_novania) {
	if (ad_novania != 0.0f)
	{
		// ad_ResetPowerLavaShield(ad_targ, ad_powtimer);
		qc::ad_ResetPowerLavaShield (ad_targ, ad_powtimer);
		// ad_ResetPowerAirTank(ad_targ, ad_powtimer);
		qc::ad_ResetPowerAirTank (ad_targ, ad_powtimer);
		// ad_ResetPowerBlastbelt(ad_targ, ad_powtimer);
		qc::ad_ResetPowerBlastbelt (ad_targ, ad_powtimer);
		// ad_ResetPowerJumpBoots(ad_targ, ad_powtimer);
		qc::ad_ResetPowerJumpBoots (ad_targ, ad_powtimer);
	}
	// };
}

// ad/ad_client_power.qc:211
void ad_PlayLavaShieldSound (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayLavaShieldSound);
	float t0;
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// ad_targ.ad_air_finished = time + ad_WATER_AIR;
	ad_targ.set (&qfields::ad_air_finished, G->time + G->IID_EMPATHY_SHIELDS_);
	// if (ad_targ.ad_lavashield_sound < time) {
	if (E (ad_targ)->ad_lavashield_sound < G->time)
	{
		// if (ad_targ.ad_lavashield_volume > 0) {
		if (E (ad_targ)->ad_lavashield_volume > 0.0f)
		{
			// ad_targ.volume = (0.5 + random() * 0.5) * ad_targ.ad_lavashield_volume;
			t0 = qbi::random () * 0.5f;
			t0 = (0.5f + t0) * E (ad_targ)->ad_lavashield_volume;
			ad_targ.set (&qfields::volume, t0);
			// if (ad_targ.volume > 1) ad_targ.volume = 1;
			if (E (ad_targ)->volume > 1.0f)
			{
				ad_targ.set (&qfields::volume, 1.0f);
			}
			// sound (ad_targ, ad_CHAN_ITEM, ad_SOUND_ARTLSHIELD3, ad_targ.volume, ad_ATTN_NORM);
			qc::sound (ad_targ,
			           G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
			           game::Str (G->ad_SOUND_ARTLSHIELD3),
			           E (ad_targ)->volume,
			           G->TRUE_);
		}
		// ad_targ.ad_lavashield_sound = time + 2;
		ad_targ.set (&qfields::ad_lavashield_sound, G->time + 2.0f);
	}
	// };
}

// ad/ad_client_power.qc:231
void ad_PlayBlastBeltSound (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayBlastBeltSound);
	float t0;
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_targ.ad_blastbelt_sound < time) {
	if (E (ad_targ)->ad_blastbelt_sound < G->time)
	{
		// if (ad_targ.ad_blastbelt_volume > 0) {
		if (E (ad_targ)->ad_blastbelt_volume > 0.0f)
		{
			// ad_targ.volume = (0.5 + random() * 0.5) * ad_targ.ad_blastbelt_volume;
			t0 = qbi::random () * 0.5f;
			t0 = (0.5f + t0) * E (ad_targ)->ad_blastbelt_volume;
			ad_targ.set (&qfields::volume, t0);
			// if (ad_targ.volume > 1) ad_targ.volume = 1;
			if (E (ad_targ)->volume > 1.0f)
			{
				ad_targ.set (&qfields::volume, 1.0f);
			}
			// sound (ad_targ, ad_CHAN_ITEM, ad_SOUND_ARTBLASTBELT3, ad_targ.volume, ad_ATTN_NORM);
			qc::sound (ad_targ,
			           G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
			           game::Str (G->ad_SOUND_ARTBLASTBELT3),
			           E (ad_targ)->volume,
			           G->TRUE_);
		}
		// ad_targ.ad_blastbelt_sound = time + 2;
		ad_targ.set (&qfields::ad_blastbelt_sound, G->time + 2.0f);
	}
	// };
}

// ad/ad_client_power.qc:249
void ad_PlayPentagramSound (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayPentagramSound);
	// if (!(ad_targ.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_targ.ad_invincible_sound < time) {
	if (E (ad_targ)->ad_invincible_sound < G->time)
	{
		// sound (ad_targ, ad_CHAN_ITEM, ad_SOUND_ARTPENT3, 1, ad_ATTN_NORM);
		qc::sound (ad_targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, game::Str (G->ad_SOUND_ARTPENT3), 1.0f, G->TRUE_);
		// ad_targ.ad_invincible_sound = time + 2;
		ad_targ.set (&qfields::ad_invincible_sound, G->time + 2.0f);
	}
	// };
}

// ad/ad_client_power.qc:262
void ad_ClientPowerups (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientPowerups);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// if (self.ad_invisible_finished > 0) {
	if (self->ad_invisible_finished > 0.0f)
	{
		// if (self.ad_invisible_sound < time) {
		if (self->ad_invisible_sound < G->time)
		{
			// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTINV3, 0.5, ad_ATTN_IDLE);
			qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTINV3), 0.5f, G->VR_ATT_DAGGER_);
			// self.ad_invisible_sound = time + ((random() * 3) + 1);
			t0 = qbi::random () * 3.0f;
			self.set (&qfields::ad_invisible_sound, G->time + (t0 + 1.0f));
		}
		// if (self.ad_invisible_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->ad_invisible_finished < QF (t1))
		{
			// if (self.ad_invisible_time == 1) {
			if (self->ad_invisible_time == 1.0f)
			{
				// sprint (self, "Ring of Shadows magic is fading\n");
				qc::sprint (self, qstr::ring_of_shadows_magic_is_fading);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTINV2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTINV2), 1.0f, G->TRUE_);
				// self.ad_invisible_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_invisible_time, 485404);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.ad_invisible_time < time) {
			if (self->ad_invisible_time < G->time)
			{
				// self.ad_invisible_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_invisible_time, 485410);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.ad_invisible_finished < time) ad_ResetPowerInvRing(self,0);
		}
		if (self->ad_invisible_finished < G->time)
		{
			qc::ad_ResetPowerInvRing (self, 0.0f);
			// else {
			// self.modelindex = ad_modelindex_eyes;
		}
		else
		{
			self.set (&qfields::modelindex, G->ad_modelindex_eyes);
			// self.frame = 0;
			self.set (&qfields::frame, 0.0f);
			// if (self.ad_radsuit_finished > 0) {
		}
	}
	if (self->ad_radsuit_finished > 0.0f)
	{
		// self.ad_air_finished = time + ad_WATER_AIR; // don't drown
		self.set (&qfields::ad_air_finished, G->time + G->IID_EMPATHY_SHIELDS_);
		// if (self.ad_radsuit_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->ad_radsuit_finished < QF (t1))
		{
			// if (self.ad_rad_time == 1) {
			if (self->ad_rad_time == 1.0f)
			{
				// sprint (self, "Air supply in Biosuit expiring!\n");
				qc::sprint (self, qstr::air_supply_in_biosuit_expiring_nl);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTSUIT2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTSUIT2), 1.0f, G->TRUE_);
				// self.ad_rad_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_rad_time, 485452);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.ad_rad_time < time) {
			if (self->ad_rad_time < G->time)
			{
				// self.ad_rad_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_rad_time, 485458);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.ad_radsuit_finished < time) ad_ResetPowerEnvSuit(self,0);
		}
		if (self->ad_radsuit_finished < G->time)
		{
			qc::ad_ResetPowerEnvSuit (self, 0.0f);
		}
		// if (self.ad_invincible_finished > 0) {
	}
	if (self->ad_invincible_finished > 0.0f)
	{
		// if (self.ad_invincible_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->ad_invincible_finished < QF (t1))
		{
			// if (self.ad_invincible_time == 1) {
			if (self->ad_invincible_time == 1.0f)
			{
				// sprint (self, "Protection is almost burned out!\n");
				qc::sprint (self, qstr::protection_is_almost_burned_out_nl);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTPENT2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTPENT2), 1.0f, G->TRUE_);
				// self.ad_invincible_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_invincible_time, 485492);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.ad_invincible_time < time) {
			if (self->ad_invincible_time < G->time)
			{
				// self.ad_invincible_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_invincible_time, 485498);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.ad_invincible_finished < time) ad_ResetPowerPent(self,0);
		}
		if (self->ad_invincible_finished < G->time)
		{
			qc::ad_ResetPowerPent (self, 0.0f);
		}
		// if (self.super_damage_finished > 0) {
	}
	if (self->super_damage_finished > 0.0f)
	{
		// if (self.super_damage_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->super_damage_finished < QF (t1))
		{
			// if (self.super_time == 1) {
			if (self->super_time == 1.0f)
			{
				// sprint (self, "Quad Damage is wearing off!\n");
				qc::sprint (self, qstr::quad_damage_is_wearing_off_nl);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTQUAD2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTQUAD2), 1.0f, G->TRUE_);
				// self.super_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::super_time, 485532);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.super_time < time) {
			if (self->super_time < G->time)
			{
				// self.super_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::super_time, 485538);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.super_damage_finished < time) ad_ResetPowerQuad(self,0);
		}
		if (self->super_damage_finished < G->time)
		{
			qc::ad_ResetPowerQuad (self, 0.0f);
		}
		// if (self.ad_lavashield_finished > 0) {
	}
	if (self->ad_lavashield_finished > 0.0f)
	{
		// if (self.ad_lavashield_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->ad_lavashield_finished < QF (t1))
		{
			// if (self.ad_lavashield_time == 1) {
			if (self->ad_lavashield_time == 1.0f)
			{
				// sprint (self, "Aegis is falling apart!\n");
				qc::sprint (self, qstr::aegis_is_falling_apart_nl);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTLSHIELD2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTLSHIELD2), 1.0f, G->TRUE_);
				// self.ad_lavashield_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_lavashield_time, 485572);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.ad_lavashield_time < time) {
			if (self->ad_lavashield_time < G->time)
			{
				// self.ad_lavashield_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_lavashield_time, 485578);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.ad_lavashield_finished < time) ad_ResetPowerLavaShield(self,0);
		}
		if (self->ad_lavashield_finished < G->time)
		{
			qc::ad_ResetPowerLavaShield (self, 0.0f);
		}
		// if (self.ad_airtank_finished > 0 || self.ad_airtank_finished == -1) {
	}
	t0 = self->ad_airtank_finished > 0.0f;
	if (!QI (t0))
	{
		t1 = QI (self->ad_airtank_finished == -1.0f);
	}
	if (t0 || QF (t1))
	{
		// self.ad_air_finished = time + 12;  // don't drown
		self.set (&qfields::ad_air_finished, G->time + 12.0f);
		// if (self.waterlevel == 3) {
		if (self->waterlevel == 3.0f)
		{
			// if (self.ad_airtank_bubbles < time) {
			if (self->ad_airtank_bubbles < G->time)
			{
				// self.ad_airtank_bubbles = time + 0.5 + random();
				t0 = G->time + 0.5f;
				t0 = t0 + qbi::random ();
				self.set (&qfields::ad_airtank_bubbles, t0);
				// ad_particle_debuff(self.origin, 16, rint(10+random()*40), ad_PARTICLE_BURST_BLUE);
				t0 = qbi::random () * 40.0f;
				qc::ad_particle_debuff (self, self->origin, 16.0f, qbi::rint (10.0f + t0), G->FL_CLIENT_);
			}
			// if (self.ad_airtank_level != self.waterlevel) {
		}
		t1 = QI (self->waterlevel);
		if (self->ad_airtank_level != QF (t1))
		{
			// if (self.ad_airtank_level > 2 && self.waterlevel < 3)
			t0 = self->ad_airtank_level > 2.0f;
			if (QI (t0))
			{
				t1 = QI (self->waterlevel < 3.0f);
			}
			if (t0 && QF (t1))
			{
				// self.ad_airtank_sound = 0;
				self.set (&qfields::ad_airtank_sound, 0.0f);
				// else if (self.ad_airtank_level < 3 && self.waterlevel > 2)
			}
			else
			{
				t0 = self->ad_airtank_level < 3.0f;
				if (QI (t0))
				{
					t1 = QI (self->waterlevel > 2.0f);
				}
				if (t0 && QF (t1))
				{
					// self.ad_airtank_sound = 0;
					self.set (&qfields::ad_airtank_sound, 0.0f);
				}
				// self.ad_airtank_level = self.waterlevel;
			}
			t1 = QCPP_ADDRESS (self, fld::ad_airtank_level, 485643);
			QCPP_STOREP (t1, QI (self->waterlevel));
		}
		// if (self.ad_airtank_sound < time && self.ad_airtank_silent == ad_FALSE) {
		t0 = self->ad_airtank_sound < G->time;
		if (QI (t0))
		{
			t1 = QI (self->ad_airtank_silent == G->cVR_OffHand);
		}
		if (t0 && QF (t1))
		{
			// if (self.waterlevel == 3) {
			if (self->waterlevel == 3.0f)
			{
				// if (self.ad_airtank_volume > 0) {
				if (self->ad_airtank_volume > 0.0f)
				{
					// self.volume = (0.5 + random() * 0.5) * self.ad_airtank_volume;
					t0 = qbi::random () * 0.5f;
					t0 = (0.5f + t0) * self->ad_airtank_volume;
					self.set (&qfields::volume, t0);
					// if (self.volume > 1) self.volume = 1;
					if (self->volume > 1.0f)
					{
						self.set (&qfields::volume, 1.0f);
					}
					// sound (self, ad_CHAN_ITEM, ad_SOUND_ARTAIRTANK3, self.volume, ad_ATTN_IDLE);
					qc::sound (self,
					           G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					           game::Str (G->ad_SOUND_ARTAIRTANK3),
					           self->volume,
					           G->VR_ATT_DAGGER_);
				}
				// self.ad_airtank_sound = time + 4;
				t1 = QCPP_ADDRESS (self, fld::ad_airtank_sound, 485677);
				QCPP_STOREP (t1, QI (G->time + 4.0f));
				// else {
				// if (!self.ad_airtank_outwater) {
			}
			else if (!QI (self->ad_airtank_outwater))
			{
				// if (self.ad_airtank_volume > 0) {
				if (self->ad_airtank_volume > 0.0f)
				{
					// self.volume = (0.3 + random() * 0.3) * self.ad_airtank_volume;
					t0 = qbi::random () * 0.300000012f;
					t0 = (0.300000012f + t0) * self->ad_airtank_volume;
					self.set (&qfields::volume, t0);
					// if (self.volume > 1) self.volume = 1;
					if (self->volume > 1.0f)
					{
						self.set (&qfields::volume, 1.0f);
					}
					// sound (self, ad_CHAN_ITEM, ad_SOUND_ARTAIRTANK3B, self.volume, ad_ATTN_IDLE);
					qc::sound (self,
					           G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					           game::Str (G->ad_SOUND_ARTAIRTANK3B),
					           self->volume,
					           G->VR_ATT_DAGGER_);
				}
				// self.ad_airtank_sound = time + 3 + random();
				t0 = G->time + 3.0f;
				t0 = t0 + qbi::random ();
				t1 = QCPP_ADDRESS (self, fld::ad_airtank_sound, 485706);
				QCPP_STOREP (t1, QI (t0));
			}
			// if (self.ad_airtank_finished > -1) {
		}
		if (self->ad_airtank_finished > -1.0f)
		{
			// if (self.ad_airtank_finished < time + ad_PWR_FADING) {
			t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			if (self->ad_airtank_finished < QF (t1))
			{
				// self.ad_airtank_sound = time + 4; // Stop breathing sound
				t1 = QCPP_ADDRESS (self, fld::ad_airtank_sound, 485716);
				QCPP_STOREP (t1, QI (G->time + 4.0f));
				// self.ad_airtank_silent = ad_FALSE; // Reset sound suppression
				self.set (&qfields::ad_airtank_silent, 0.0f);
				// if (self.ad_airtank_time == 1) {
				if (self->ad_airtank_time == 1.0f)
				{
					// sprint (self, "Air supply in Tanks is expiring\n");
					qc::sprint (self, qstr::air_supply_in_tanks_is_expiring);
					// stuffcmd (self, "bf\n");
					qc::stuffcmd (self, qstr::bf_nl);
					// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTAIRTANK2, 1, ad_ATTN_NORM);
					qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTAIRTANK2), 1.0f, G->TRUE_);
					// self.ad_airtank_time = time + 1;
					t1 = QCPP_ADDRESS (self, fld::ad_airtank_time, 485736);
					QCPP_STOREP (t1, QI (G->time + 1.0f));
				}
				// if (self.ad_airtank_time < time) {
				if (self->ad_airtank_time < G->time)
				{
					// self.ad_airtank_time = time + 1;
					t1 = QCPP_ADDRESS (self, fld::ad_airtank_time, 485742);
					QCPP_STOREP (t1, QI (G->time + 1.0f));
					// stuffcmd (self, "bf\n");
					qc::stuffcmd (self, qstr::bf_nl);
				}
				// if (self.ad_airtank_finished < time) ad_ResetPowerAirTank(self,0);
			}
			if (self->ad_airtank_finished < G->time)
			{
				qc::ad_ResetPowerAirTank (self, 0.0f);
			}
			// if (self.ad_blastbelt_finished > 0) {
		}
	}
	if (self->ad_blastbelt_finished > 0.0f)
	{
		// if (self.ad_blastbelt_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->ad_blastbelt_finished < QF (t1))
		{
			// if (self.ad_blastbelt_time == 1) {
			if (self->ad_blastbelt_time == 1.0f)
			{
				// sprint (self, "Blast belt is failing\n");
				qc::sprint (self, qstr::blast_belt_is_failing_nl);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTBLASTBELT2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTBLASTBELT2), 1.0f, G->TRUE_);
				// self.ad_blastbelt_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_blastbelt_time, 485776);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.ad_blastbelt_time < time) {
			if (self->ad_blastbelt_time < G->time)
			{
				// self.ad_blastbelt_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_blastbelt_time, 485782);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.ad_blastbelt_finished < time) ad_ResetPowerBlastbelt(self,0);
		}
		if (self->ad_blastbelt_finished < G->time)
		{
			qc::ad_ResetPowerBlastbelt (self, 0.0f);
		}
		// if (self.ad_jumpboots_finished > 0) {
	}
	if (self->ad_jumpboots_finished > 0.0f)
	{
		// if (self.ad_jumpboots_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->ad_jumpboots_finished < QF (t1))
		{
			// if (self.ad_jumpboots_time == 1) {
			if (self->ad_jumpboots_time == 1.0f)
			{
				// sprint (self, "Jump Boots are wearing off\n");
				qc::sprint (self, qstr::jump_boots_are_wearing_off_nl);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTJUMPBOOTS2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTJUMPBOOTS2), 1.0f, G->TRUE_);
				// self.ad_jumpboots_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_jumpboots_time, 485816);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.ad_jumpboots_time < time) {
			if (self->ad_jumpboots_time < G->time)
			{
				// self.ad_jumpboots_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_jumpboots_time, 485822);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.ad_jumpboots_finished < time) ad_ResetPowerJumpBoots(self,0);
		}
		if (self->ad_jumpboots_finished < G->time)
		{
			qc::ad_ResetPowerJumpBoots (self, 0.0f);
		}
		// if (self.ad_sharpshoot_finished > 0) {
	}
	if (self->ad_sharpshoot_finished > 0.0f)
	{
		// if (self.ad_sharpshoot_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->ad_sharpshoot_finished < QF (t1))
		{
			// if (self.ad_sharpshoot_time == 1) {
			if (self->ad_sharpshoot_time == 1.0f)
			{
				// sprint (self, "Sharpshooter has almost gone\n");
				qc::sprint (self, qstr::sharpshooter_has_almost_gone_nl);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTSHARP2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTSHARP2), 1.0f, G->TRUE_);
				// self.ad_sharpshoot_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_sharpshoot_time, 485856);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.ad_sharpshoot_time < time) {
			if (self->ad_sharpshoot_time < G->time)
			{
				// self.ad_sharpshoot_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_sharpshoot_time, 485862);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.ad_sharpshoot_finished < time) ad_ResetPowerSharp(self,0);
		}
		if (self->ad_sharpshoot_finished < G->time)
		{
			qc::ad_ResetPowerSharp (self, 0.0f);
		}
		// if (self.ad_nailpiercer_finished > 0) {
	}
	if (self->ad_nailpiercer_finished > 0.0f)
	{
		// if (self.ad_nailpiercer_finished < time + ad_PWR_FADING) {
		t1 = QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (self->ad_nailpiercer_finished < QF (t1))
		{
			// if (self.ad_nailpiercer_time == 1) {
			if (self->ad_nailpiercer_time == 1.0f)
			{
				// sprint (self, "Nail Piercer is wearing off\n");
				qc::sprint (self, qstr::nail_piercer_is_wearing_off_nl);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
				// sound (self, ad_CHAN_AUTO, ad_SOUND_ARTNAILP2, 1, ad_ATTN_NORM);
				qc::sound (self, G->cVR_OffHand, game::Str (G->ad_SOUND_ARTNAILP2), 1.0f, G->TRUE_);
				// self.ad_nailpiercer_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_nailpiercer_time, 485896);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
			}
			// if (self.ad_nailpiercer_time < time) {
			if (self->ad_nailpiercer_time < G->time)
			{
				// self.ad_nailpiercer_time = time + 1;
				t1 = QCPP_ADDRESS (self, fld::ad_nailpiercer_time, 485902);
				QCPP_STOREP (t1, QI (G->time + 1.0f));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd (self, qstr::bf_nl);
			}
			// if (self.ad_nailpiercer_finished < time) ad_ResetPowerPiercer(self,0);
		}
		if (self->ad_nailpiercer_finished < G->time)
		{
			qc::ad_ResetPowerPiercer (self, 0.0f);
		}
		// if (self.super_damage_finished == 0 && self.ad_sharpshoot_finished == 0
	}
	t0 = self->super_damage_finished == 0.0f;
	if (QI (t0))
	{
		t1 = QI (self->ad_sharpshoot_finished == 0.0f);
	}
	t0 = t0 && QF (t1);
	// && self.ad_nailpiercer_finished == 0)
	if (QI (t0))
	{
		t1 = QI (self->ad_nailpiercer_finished == 0.0f);
	}
	if (t0 && QF (t1))
	{
		// ad_ResetPowerQuadItem(self);
		qc::ad_ResetPowerQuadItem (self);
	}
	// if (self.super_damage_finished > 0 || self.ad_invincible_finished > 0 ||
	t0 = self->super_damage_finished > 0.0f;
	if (!QI (t0))
	{
		t1 = QI (self->ad_invincible_finished > 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// self.ad_sharpshoot_finished > 0 || self.ad_nailpiercer_finished > 0) {
		t1 = QI (self->ad_sharpshoot_finished > 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (self->ad_nailpiercer_finished > 0.0f);
	}
	if (t0 || QF (t1))
	{
		// self.effects = self.effects | ad_EF_DIMLIGHT;
		self.set (&qfields::effects, (float)((int)self->effects | (int)G->FL_CLIENT_));
		// };
		return;
	}
	// else self.effects = self.effects - (self.effects & ad_EF_DIMLIGHT);
	t0 = self->effects - (float)((int)self->effects & (int)G->FL_CLIENT_);
	self.set (&qfields::effects, t0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ResetPowerInvRing ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerInvRing (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerPent ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerPent (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerEnvSuit ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerEnvSuit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerQuad ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerQuad (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerQuadItem ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerQuadItem (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ResetPowerSharp ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerSharp (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerPiercer ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerPiercer (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerLavaShield ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerLavaShield (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerAirTank ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerAirTank (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerBlastbelt ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerBlastbelt (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerJumpBoots ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerJumpBoots (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_ResetPowerSystem ()
{
	float* const qg = qcvm->globals;
	qc::ad_ResetPowerSystem (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_PlayLavaShieldSound ()
{
	float* const qg = qcvm->globals;
	qc::ad_PlayLavaShieldSound (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_PlayBlastBeltSound ()
{
	float* const qg = qcvm->globals;
	qc::ad_PlayBlastBeltSound (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_PlayPentagramSound ()
{
	float* const qg = qcvm->globals;
	qc::ad_PlayPentagramSound (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ClientPowerups ()
{
	float* const qg = qcvm->globals;
	qc::ad_ClientPowerups (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
