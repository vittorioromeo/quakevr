// ad_client_power.cpp -- the game code of QuakeC's ad/ad_client_power.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "game_texts.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_power.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_client_power.qc:13
void ad_ResetPowerInvRing (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerInvRing);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::items, E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)qk::IT_INVISIBILITY));
		ad_targ.set (&qfields::ad_invisible_time, 0.0f);
		ad_targ.set (&qfields::ad_invisible_finished, 0.0f);
		ad_targ.set (&qfields::modelindex, G->ad_modelindex_player);
		ad_targ.set (&qfields::frame, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
	{
		if (E (ad_targ)->ad_invisible_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_invisible_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_invisible_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:33
void ad_ResetPowerPent (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerPent);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::items, E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)qk::IT_INVULNERABILITY));
		ad_targ.set (&qfields::ad_invincible_time, 0.0f);
		ad_targ.set (&qfields::ad_invincible_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->items & (int)qk::IT_INVULNERABILITY) != 0.0f)
	{
		if (E (ad_targ)->ad_invincible_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_invincible_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_invincible_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:50
void ad_ResetPowerEnvSuit (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerEnvSuit);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::items, E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)qk::IT_SUIT));
		ad_targ.set (&qfields::ad_rad_time, 0.0f);
		ad_targ.set (&qfields::ad_radsuit_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->items & (int)qk::IT_SUIT) != 0.0f)
	{
		if (E (ad_targ)->ad_radsuit_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_radsuit_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_rad_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:67
void ad_ResetPowerQuad (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerQuad);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::super_time, 0.0f);
		ad_targ.set (&qfields::super_damage_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->items & (int)qk::IT_QUAD) != 0.0f)
	{
		if (E (ad_targ)->super_damage_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::super_damage_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::super_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:87
void ad_ResetPowerSharp (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerSharp);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::ad_moditems,
		             E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTSHARP));
		ad_targ.set (&qfields::ad_sharpshoot_time, 0.0f);
		ad_targ.set (&qfields::ad_sharpshoot_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTSHARP) != 0.0f)
	{
		if (E (ad_targ)->ad_sharpshoot_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_sharpshoot_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_sharpshoot_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:104
void ad_ResetPowerPiercer (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerPiercer);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::ad_moditems,
		             E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTPIERCE));
		ad_targ.set (&qfields::ad_nailpiercer_time, 0.0f);
		ad_targ.set (&qfields::ad_nailpiercer_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTPIERCE) != 0.0f)
	{
		if (E (ad_targ)->ad_nailpiercer_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_nailpiercer_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_nailpiercer_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:121
void ad_ResetPowerLavaShield (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerLavaShield);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::ad_moditems,
		             E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD));
		ad_targ.set (&qfields::ad_lavashield_time, 0.0f);
		ad_targ.set (&qfields::ad_lavashield_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD) != 0.0f)
	{
		if (E (ad_targ)->ad_lavashield_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_lavashield_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_lavashield_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:138
void ad_ResetPowerAirTank (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerAirTank);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::ad_moditems,
		             E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTAIRTANK));
		ad_targ.set (&qfields::ad_airtank_time, 0.0f);
		ad_targ.set (&qfields::ad_airtank_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTAIRTANK) != 0.0f)
	{
		if (E (ad_targ)->ad_airtank_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_airtank_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_airtank_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:155
void ad_ResetPowerBlastbelt (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerBlastbelt);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::ad_moditems,
		             E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT));
		ad_targ.set (&qfields::ad_blastbelt_time, 0.0f);
		ad_targ.set (&qfields::ad_blastbelt_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT) != 0.0f)
	{
		if (E (ad_targ)->ad_blastbelt_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_blastbelt_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_blastbelt_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:172
void ad_ResetPowerJumpBoots (Ent ad_targ, float ad_powtimer)
{
	QCPP_FN (ad_ResetPowerJumpBoots);
	if (ad_powtimer == 0.0f)
	{
		ad_targ.set (&qfields::ad_moditems,
		             E (ad_targ)->ad_moditems - (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS));
		ad_targ.set (&qfields::ad_jumpboots_time, 0.0f);
		ad_targ.set (&qfields::ad_jumpboots_finished, 0.0f);
		return;
	}
	if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS) != 0.0f)
	{
		if (E (ad_targ)->ad_jumpboots_finished > (G->time + ad_powtimer))
		{
			ad_targ.set (&qfields::ad_jumpboots_finished, G->time + ad_powtimer);
			ad_targ.set (&qfields::ad_jumpboots_time, 1.0f);
		}
	}
}

// ad/ad_client_power.qc:189
void ad_ResetPowerSystem (Ent ad_targ, float ad_powtimer, float ad_novania)
{
	QCPP_FN (ad_ResetPowerSystem);
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	ad_targ.set (&qfields::effects, 0.0f);
	qc::ad_ResetPowerInvRing (ad_targ, ad_powtimer);
	qc::ad_ResetPowerPent (ad_targ, ad_powtimer);
	qc::ad_ResetPowerEnvSuit (ad_targ, ad_powtimer);
	qc::ad_ResetPowerQuad (ad_targ, ad_powtimer);
	qc::ad_ResetPowerSharp (ad_targ, ad_powtimer);
	qc::ad_ResetPowerPiercer (ad_targ, ad_powtimer);
	if (ad_novania != 0.0f)
	{
		qc::ad_ResetPowerLavaShield (ad_targ, ad_powtimer);
		qc::ad_ResetPowerAirTank (ad_targ, ad_powtimer);
		qc::ad_ResetPowerBlastbelt (ad_targ, ad_powtimer);
		qc::ad_ResetPowerJumpBoots (ad_targ, ad_powtimer);
	}
}

// ad/ad_client_power.qc:211
void ad_PlayLavaShieldSound (Ent ad_targ)
{
	QCPP_FN (ad_PlayLavaShieldSound);
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	ad_targ.set (&qfields::ad_air_finished, G->time + qk::ad_WATER_AIR);
	if (E (ad_targ)->ad_lavashield_sound < G->time)
	{
		if (E (ad_targ)->ad_lavashield_volume > 0.0f)
		{
			ad_targ.set (&qfields::volume, (0.5f + (qbi::random () * 0.5f)) * E (ad_targ)->ad_lavashield_volume);
			if (E (ad_targ)->volume > 1.0f)
			{
				ad_targ.set (&qfields::volume, 1.0f);
			}
			qc::sound (ad_targ, qk::CHAN_ITEM, QS (qk::ad_SOUND_ARTLSHIELD3), E (ad_targ)->volume, qk::ATTN_NORM);
		}
		ad_targ.set (&qfields::ad_lavashield_sound, G->time + 2.0f);
	}
}

// ad/ad_client_power.qc:231
void ad_PlayBlastBeltSound (Ent ad_targ)
{
	QCPP_FN (ad_PlayBlastBeltSound);
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (ad_targ)->ad_blastbelt_sound < G->time)
	{
		if (E (ad_targ)->ad_blastbelt_volume > 0.0f)
		{
			ad_targ.set (&qfields::volume, (0.5f + (qbi::random () * 0.5f)) * E (ad_targ)->ad_blastbelt_volume);
			if (E (ad_targ)->volume > 1.0f)
			{
				ad_targ.set (&qfields::volume, 1.0f);
			}
			qc::sound (ad_targ, qk::CHAN_ITEM, QS (qk::ad_SOUND_ARTBLASTBELT3), E (ad_targ)->volume, qk::ATTN_NORM);
		}
		ad_targ.set (&qfields::ad_blastbelt_sound, G->time + 2.0f);
	}
}

// ad/ad_client_power.qc:249
void ad_PlayPentagramSound (Ent ad_targ)
{
	QCPP_FN (ad_PlayPentagramSound);
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (ad_targ)->ad_invincible_sound < G->time)
	{
		qc::sound (ad_targ, qk::CHAN_ITEM, QS (qk::ad_SOUND_ARTPENT3), 1.0f, qk::ATTN_NORM);
		ad_targ.set (&qfields::ad_invincible_sound, G->time + 2.0f);
	}
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
