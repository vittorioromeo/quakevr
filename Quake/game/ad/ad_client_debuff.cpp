// ad_client_debuff.cpp -- the game code of QuakeC's ad/ad_client_debuff.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_client_debuff.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int ad_burning_qty = 3896;
constexpr int ad_burning_time = 3895;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_ResetDebuffScreen = 10346;
constexpr int ad_ResetDebuffBurning = 10347;
constexpr int ad_ResetDebuffRotting = 10348;
constexpr int ad_ResetDebuffPoisoned = 10349;
constexpr int ad_ResetDebuffBleeding = 10350;
constexpr int ad_ResetDebuffSystem = 10351;
constexpr int ad_ClientDeBuff = 10352;
constexpr int ad_BleedDeBuff = 10353;
constexpr int ad_RotDeBuff = 10354;
constexpr int ad_BurnDeBuff = 10355;
constexpr int ad_PoisonDeBuff = 10356;
constexpr int ad_ApplyFireDmg = 10357;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player_pain1_wav {56805}; // "player/pain1.wav"
constexpr game::StrImm player_pain2_wav {56806}; // "player/pain2.wav"
constexpr game::StrImm player_pain3_wav {56807}; // "player/pain3.wav"
constexpr game::StrImm player_pain4_wav {56808}; // "player/pain4.wav"
constexpr game::StrImm player_pain5_wav {56809}; // "player/pain5.wav"
constexpr game::StrImm player_pain6_wav {56810}; // "player/pain6.wav"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm v_cshift {67775}; // "v_cshift "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_client_debuff.qc:62
void ad_ResetDebuffScreen (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetDebuffScreen);
	ad_targ.set (&qfields::ad_cshift_upd, 0.0f);
	ad_targ.set (&qfields::ad_cshift_time, qk::ad_LARGE_TIMER);
	qc::VR_AD_Tint (ad_targ, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	ad_targ.set (&qfields::ad_cshift_col, glm::vec3 (0.0f, 0.0f, 0.0f));
	ad_targ.set (&qfields::ad_cshift_den, 0.0f);
}

// ad/ad_client_debuff.qc:71
void ad_ResetDebuffBurning (Ent ad_targ)
{
	const FnFrame frame (fnum::ad_ResetDebuffBurning);
	ad_targ.set (&qfields::ad_burning_qty, 0.0f);
	ad_targ.set (&qfields::ad_burning, 0.0f);
}

// ad/ad_client_debuff.qc:73
void ad_ResetDebuffRotting (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetDebuffRotting);
	ad_targ.set (&qfields::ad_rotting, 0.0f);
	if (E (ad_targ)->health > E (ad_targ)->max_health)
	{
		ad_targ.set (&qfields::health, E (ad_targ)->max_health);
	}
	ad_targ.set (&qfields::items, E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)qk::IT_SUPERHEALTH));
}

// ad/ad_client_debuff.qc:81
void ad_ResetDebuffPoisoned (Ent ad_targ)
{
	const FnFrame frame (fnum::ad_ResetDebuffPoisoned);
	ad_targ.set (&qfields::ad_poisoned_qty, 0.0f);
	ad_targ.set (&qfields::ad_poisoned, 0.0f);
}

// ad/ad_client_debuff.qc:84
void ad_ResetDebuffBleeding (Ent ad_targ)
{
	const FnFrame frame (fnum::ad_ResetDebuffBleeding);
	ad_targ.set (&qfields::ad_bleeding_qty, 0.0f);
	ad_targ.set (&qfields::ad_bleeding, 0.0f);
}

// ad/ad_client_debuff.qc:88
void ad_ResetDebuffSystem (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ResetDebuffSystem);
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	qc::ad_ResetDebuffScreen (ad_targ);
	qc::ad_ResetDebuffBurning (ad_targ);
	qc::ad_ResetDebuffPoisoned (ad_targ);
	qc::ad_ResetDebuffBleeding (ad_targ);
}

// ad/ad_client_debuff.qc:102
void ad_ClientDeBuff ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientDeBuff);
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if ((G->ad_intermission_running > 0.0f) || (E (G->self)->health < 1.0f))
	{
		qc::ad_ResetDebuffSystem (G->self);
		return;
	}
	if (E (G->self)->ad_burning != 0.0f)
	{
		if (E (G->self)->ad_burning_time < G->time)
		{
			if (E (G->self)->ad_burning_qty > 0.0f)
			{
				QSETF (G->self, fld::ad_burning_time, 484330, G->time + 1.0f);
				if (!E (G->self)->ad_bleeding && !E (G->self)->ad_poisoned)
				{
					if (E (G->self)->ad_debuff_sound < G->time)
					{
						game::self ().set (&qfields::ad_debuff_sound, G->time + 1.0f);
					}
					// Update screen colour
					game::self ().set (&qfields::ad_cshift_upd, 1.0f);
					// Update striaght away
					game::self ().set (&qfields::ad_cshift_time, -1.0f);
					game::self ().set (&qfields::ad_cshift_col, qk::ad_DEBUFF_BURN_COL);
					game::self ().set (&qfields::ad_cshift_den, qk::ad_DEBUFF_BURN_DEN);
					game::self ().set (&qfields::ad_cshift_step, qk::ad_DEBUFF_BURN_STEP);
				}
				game::self ().set (&qfields::ad_debuff_qty, qk::ad_DEBUFF_BURN_DMG);
				if (E (G->self)->ad_burning_qty < E (G->self)->ad_debuff_qty)
				{
					game::self ().set (&qfields::ad_debuff_qty, E (G->self)->ad_burning_qty);
				}
				QSETF (G->self, fld::ad_burning_qty, 484367, E (G->self)->ad_burning_qty - E (G->self)->ad_debuff_qty);
				qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->ad_debuff_qty, qk::ad_NOARMOR);
			}
		}
		if ((E (G->self)->waterlevel >= 2.0f) || (E (G->self)->ad_burning_qty < 1.0f))
		{
			qc::ad_ResetDebuffBurning (G->self);
		}
	}
	if (E (G->self)->ad_poisoned != 0.0f)
	{
		if (E (G->self)->ad_poisoned_time < G->time)
		{
			if (E (G->self)->ad_poisoned_qty > 0.0f)
			{
				game::self ().set (&qfields::ad_poisoned_time, G->time + 1.0f);
				if (!QI (E (G->self)->ad_bleeding))
				{
					if (E (G->self)->ad_debuff_sound < G->time)
					{
						game::self ().set (&qfields::ad_debuff_sound, G->time + 1.0f);
					}
					// Update screen colour
					game::self ().set (&qfields::ad_cshift_upd, 1.0f);
					// Update striaght away
					game::self ().set (&qfields::ad_cshift_time, -1.0f);
					game::self ().set (&qfields::ad_cshift_col, qk::ad_DEBUFF_POISON_COL);
					game::self ().set (&qfields::ad_cshift_den, qk::ad_DEBUFF_POISON_DEN);
					game::self ().set (&qfields::ad_cshift_step, qk::ad_DEBUFF_POISON_STEP);
				}
				game::self ().set (&qfields::ad_debuff_qty, qk::ad_DEBUFF_POISON_DMG);
				if (E (G->self)->ad_poisoned_qty < E (G->self)->ad_debuff_qty)
				{
					game::self ().set (&qfields::ad_debuff_qty, E (G->self)->ad_poisoned_qty);
				}
				game::self ().set (&qfields::ad_poisoned_qty, E (G->self)->ad_poisoned_qty - E (G->self)->ad_debuff_qty);
				qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->ad_debuff_qty, qk::ad_NOARMOR);
			}
		}
		if (E (G->self)->ad_poisoned_qty < 1.0f)
		{
			qc::ad_ResetDebuffPoisoned (G->self);
		}
	}
	if (E (G->self)->ad_bleeding != 0.0f)
	{
		if (E (G->self)->ad_bleeding_time < G->time)
		{
			if (E (G->self)->ad_bleeding_qty > 0.0f)
			{
				game::self ().set (&qfields::ad_bleeding_time, G->time + 1.0f);
				if (E (G->self)->ad_debuff_sound < G->time)
				{
					game::self ().set (&qfields::ad_debuff_sound, G->time + 1.0f);
				}
				// Update screen colour
				game::self ().set (&qfields::ad_cshift_upd, 1.0f);
				// Update striaght away
				game::self ().set (&qfields::ad_cshift_time, -1.0f);
				game::self ().set (&qfields::ad_cshift_col, qk::ad_DEBUFF_BLEED_COL);
				game::self ().set (&qfields::ad_cshift_den, qk::ad_DEBUFF_BLEED_DEN);
				game::self ().set (&qfields::ad_cshift_step, qk::ad_DEBUFF_BLEED_STEP);
				if (E (G->self)->ad_bleeding_qty < G->ad_map_bleedingdmg.y)
				{
					game::self ().set (&qfields::ad_debuff_qty, E (G->self)->ad_bleeding_qty);
				}
				else
				{
					game::self ().set (&qfields::ad_debuff_qty, G->ad_map_bleedingdmg.y);
				}
				game::self ().set (&qfields::ad_bleeding_qty, E (G->self)->ad_bleeding_qty - E (G->self)->ad_debuff_qty);
				game::self ().set (&qfields::health, E (G->self)->health + E (G->self)->ad_debuff_qty);
				if (E (G->self)->health > E (G->self)->max_health)
				{
					game::self ().set (&qfields::health, E (G->self)->max_health);
				}
			}
		}
		if ((E (G->self)->health >= E (G->self)->max_health) || (E (G->self)->ad_bleeding_qty < 1.0f))
		{
			qc::ad_ResetDebuffBleeding (G->self);
		}
	}
	if (E (G->self)->ad_rotting != 0.0f)
	{
		if (E (G->self)->ad_rotting_time < G->time)
		{
			if (E (G->self)->health > E (G->self)->max_health)
			{
				game::self ().set (&qfields::ad_rotting_time, G->time + 1.0f);
				game::self ().set (&qfields::health, E (G->self)->health - E (G->self)->ad_rotting_qty);
			}
		}
		if (E (G->self)->health <= E (G->self)->max_health)
		{
			qc::ad_ResetDebuffRotting (G->self);
		}
	}
	if (G->ad_cinematic_running != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_cshift_upd != 0.0f)
	{
		if (E (G->self)->ad_debuff_sound > G->time)
		{
			// Reset
			game::self ().set (&qfields::ad_debuff_sound, -1.0f);
			if ((float)((int)E (G->self)->flags & (int)qk::FL_GODMODE) || (E (G->self)->ad_invincible_finished >= G->time))
			{
				qc::ad_PlayPentagramSound (G->self);
			}
			else if (E (G->self)->ad_bleeding != 0.0f)
			{
				qc::sound (G->self, qk::CHAN_VOICE, game::Str (G->ad_SOUND_HEARTBEAT), 1.0f, qk::ATTN_IDLE);
			}
			else if (E (G->self)->ad_poisoned != 0.0f)
			{
				if (qbi::random () < 0.5f)
				{
					qc::sound (G->self, qk::CHAN_VOICE, qstr::player_pain2_wav, 1.0f, qk::ATTN_IDLE);
				}
				else
				{
					qc::sound (G->self, qk::CHAN_VOICE, qstr::player_pain3_wav, 1.0f, qk::ATTN_IDLE);
				}
			}
			else if (E (G->self)->ad_burning != 0.0f)
			{
				if (qbi::random () < 0.5f)
				{
					qc::sound (G->self, qk::CHAN_VOICE, qstr::player_pain1_wav, 1.0f, qk::ATTN_IDLE);
				}
				else
				{
					qc::sound (G->self, qk::CHAN_VOICE, qstr::player_pain4_wav, 1.0f, qk::ATTN_IDLE);
				}
			}
		}
		if (!(E (G->self)->ad_cshift_time < G->time))
		{
			return;
		}
		if (E (G->self)->ad_bleeding != 0.0f)
		{
			qc::ad_particle_debuff (game::self (),
			                        E (G->self)->origin,
			                        16.0f,
			                        qbi::rint (1.0f + (qbi::random () * 4.0f)),
			                        qk::ad_PARTICLE_BURST_RED);
		}
		else if (E (G->self)->ad_poisoned != 0.0f)
		{
			qc::ad_particle_debuff (game::self (),
			                        E (G->self)->origin,
			                        16.0f,
			                        qbi::rint (1.0f + (qbi::random () * 4.0f)),
			                        qk::ad_PARTICLE_BURST_GREEN);
		}
		else if (E (G->self)->ad_burning != 0.0f)
		{
			qc::ad_particle_debuff (game::self (),
			                        E (G->self)->origin,
			                        16.0f,
			                        qbi::rint (1.0f + (qbi::random () * 4.0f)),
			                        qk::ad_PARTICLE_BURST_YELLOW);
		}
		game::self ().set (&qfields::ad_cshift_den, E (G->self)->ad_cshift_den - E (G->self)->ad_cshift_step);
		if (E (G->self)->ad_cshift_den < 1.0f)
		{
			qc::ad_ResetDebuffScreen (G->self);
			return;
		}
		game::self ().set (&qfields::ad_cshift_time, G->time + 0.100000001f);
		if (!((float)((int)E (G->self)->items & (int)qk::ad_ALL_ITARTIFACTS) == 0.0f))
		{
			return;
		}
		if (qc::VR_AD_Tint (G->self, E (G->self)->ad_cshift_col, E (G->self)->ad_cshift_den, 0.0f) != 0.0f)
		{
			return;
		}
		qc::stuffcmd (G->self, qstr::v_cshift);
		qc::stuffcmd (G->self, game::Str (QI (bi::ftos (qbi::rint (E (G->self)->ad_cshift_col.x)).bits ())));
		qc::stuffcmd (G->self, qstr::space);
		qc::stuffcmd (G->self, game::Str (QI (bi::ftos (qbi::rint (E (G->self)->ad_cshift_col.y)).bits ())));
		qc::stuffcmd (G->self, qstr::space);
		qc::stuffcmd (G->self, game::Str (QI (bi::ftos (qbi::rint (E (G->self)->ad_cshift_col.z)).bits ())));
		qc::stuffcmd (G->self, qstr::space);
		qc::stuffcmd (G->self, game::Str (QI (bi::ftos (qbi::rint (E (G->self)->ad_cshift_den)).bits ())));
		qc::stuffcmd (G->self, qstr::nl);
		return;
	}
	if (E (G->self)->ad_cshift_time < G->time)
	{
		qc::ad_ResetDebuffScreen (G->self);
	}
}

// ad/ad_client_debuff.qc:299
void ad_BleedDeBuff (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BleedDeBuff);
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (ad_targ)->health <= qk::ad_DEBUFF_BLEED_MIN)
	{
		return;
	}
	if (E (ad_targ)->ad_bleeding == 1.0f)
	{
		qc::ad_T_Damage (ad_targ, G->self, G->self, qk::ad_DEBUFF_BLEED_MIN, qk::ad_DAMARMOR);
		return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) {
	if ((float)((int)E (ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		qc::ad_T_Damage (ad_targ, G->self, G->self, qk::ad_DEBUFF_BLEED_DMG, qk::ad_DAMARMOR);
		return;
	}
	ad_targ.set (&qfields::ad_bleeding, 1.0f);
	ad_targ.set (&qfields::ad_bleeding_time, G->time + G->ad_map_bleedingdmg.z);
	float ad_pain_type = qbi::rint (qbi::random () * 3.0f);
	// if (ad_pain_type < 1) sound (ad_targ, ad_CHAN_VOICE, "player/pain4.wav", 1, ad_ATTN_NORM);
	if (ad_pain_type < 1.0f)
	{
		qc::sound (ad_targ, qk::CHAN_VOICE, qstr::player_pain4_wav, 1.0f, 1.0f);
	}
	else if (ad_pain_type < 2.0f)
	{
		qc::sound (ad_targ, qk::CHAN_VOICE, qstr::player_pain5_wav, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (ad_targ, qk::CHAN_VOICE, qstr::player_pain6_wav, 1.0f, qk::ATTN_NORM);
	}
	ad_targ.set (&qfields::ad_bleeding_qty, E (ad_targ)->health);
	if (E (ad_targ)->ad_bleeding_qty > E (ad_targ)->max_health)
	{
		ad_targ.set (&qfields::ad_bleeding_qty, E (ad_targ)->max_health);
	}
	ad_targ.set (&qfields::health, qbi::rint (E (ad_targ)->ad_bleeding_qty * G->ad_map_bleedingdmg.x));
	ad_targ.set (&qfields::ad_bleeding_qty, E (ad_targ)->ad_bleeding_qty - E (ad_targ)->health);
	// Update screen colour
	ad_targ.set (&qfields::ad_cshift_upd, 1.0f);
	// Update striaght away
	ad_targ.set (&qfields::ad_cshift_time, -1.0f);
	ad_targ.set (&qfields::ad_cshift_col, qk::ad_DEBUFF_START_BLEED_COL);
	ad_targ.set (&qfields::ad_cshift_den, qk::ad_DEBUFF_START_BLEED_DEN);
	ad_targ.set (&qfields::ad_cshift_step, qk::ad_DEBUFF_START_BLEED_STEP);
}

// ad/ad_client_debuff.qc:344
void ad_RotDeBuff (Ent ad_targ, float ad_rotoverride)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_RotDeBuff);
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) == 0.0f)
	{
		return;
	}
	ad_targ.set (&qfields::ad_rotting, 1.0f);
	if (ad_rotoverride <= 1.0f)
	{
		ad_targ.set (&qfields::ad_rotting_qty, 1.0f);
	}
	else
	{
		ad_targ.set (&qfields::ad_rotting_qty, ad_rotoverride);
	}
	ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_SUPERHEALTH));
	ad_targ.set (&qfields::ad_rotting_time, G->time + 5.0f);
}

// ad/ad_client_debuff.qc:363
void ad_BurnDeBuff (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BurnDeBuff);
	if (qc::VR_AD_BurnDebuff (self, ad_targ) != 0.0f)
	{
		return;
	}
	if (E (ad_targ)->ad_burning_qty > qk::ad_DEBUFF_BURN_MAX)
	{
		return;
	}
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) == 0.0f)
	{
		return;
	}
	if (E (ad_targ)->waterlevel >= 3.0f)
	{
		return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) return;
	if ((float)((int)E (ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		return;
	}
	if (!QI (E (ad_targ)->ad_burning))
	{
		ad_targ.set (&qfields::ad_burning, 1.0f);
		ad_targ.set (&qfields::ad_burning_time, -1.0f);
	}
	float ad_debuffqty = qbi::rint (((5.0f * G->ad_skill) + 3.0f) + (2.0f * qbi::random ()));
	ad_targ.set (&qfields::ad_burning_qty, E (ad_targ)->ad_burning_qty + ad_debuffqty);
	if (E (ad_targ)->ad_burning_qty > qk::ad_DEBUFF_BURN_MAX)
	{
		ad_targ.set (&qfields::ad_burning_qty, qk::ad_DEBUFF_BURN_MAX);
	}
	// Update screen colour
	ad_targ.set (&qfields::ad_cshift_upd, 1.0f);
	// Update striaght away
	ad_targ.set (&qfields::ad_cshift_time, -1.0f);
	ad_targ.set (&qfields::ad_cshift_col, qk::ad_DEBUFF_BURN_COL);
	ad_targ.set (&qfields::ad_cshift_den, qk::ad_DEBUFF_BURN_DEN);
	ad_targ.set (&qfields::ad_cshift_step, qk::ad_DEBUFF_BURN_STEP);
}

// ad/ad_client_debuff.qc:395
void ad_PoisonDeBuff (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PoisonDeBuff);
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) == 0.0f)
	{
		return;
	}
	// if (ad_targ.items & (ad_IT_INVULNERABILITY | ad_IT_SUIT)) return;
	if ((float)((int)E (ad_targ)->items & (int)3145728.0f) != 0.0f)
	{
		return;
	}
	// Only poison once
	if (E (ad_targ)->ad_poisoned != 0.0f)
	{
		return;
	}
	float ad_debuffqty = qbi::floor ((G->ad_skill + 3.0f) + (2.0f * qbi::random ()));
	if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTAIRTANK) != 0.0f)
	{
		ad_debuffqty = qbi::floor (ad_debuffqty * 0.5f);
	}
	if (ad_debuffqty > 0.0f)
	{
		ad_targ.set (&qfields::ad_poisoned, 1.0f);
		ad_targ.set (&qfields::ad_poisoned_time, -1.0f);
		ad_targ.set (&qfields::ad_poisoned_qty, ad_debuffqty);
		// Update screen colour
		ad_targ.set (&qfields::ad_cshift_upd, 1.0f);
		// Update striaght away
		ad_targ.set (&qfields::ad_cshift_time, -1.0f);
		ad_targ.set (&qfields::ad_cshift_col, qk::ad_DEBUFF_POISON_COL);
		ad_targ.set (&qfields::ad_cshift_den, qk::ad_DEBUFF_POISON_DEN);
		ad_targ.set (&qfields::ad_cshift_step, qk::ad_DEBUFF_POISON_STEP);
	}
}

// ad/ad_client_debuff.qc:425
void ad_ApplyFireDmg (Ent ad_targ, float ad_playdmg, float ad_mondmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ApplyFireDmg);
	float ad_firedamage;
	float ad_reduction = 0.200000003f + (G->ad_skill * 0.100000001f);
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		ad_firedamage = ad_mondmg;
	}
	else if ((float)((int)E (ad_targ)->items & (int)qk::IT_SUIT) != 0.0f)
	{
		ad_firedamage = qbi::rint (ad_playdmg * ad_reduction);
	}
	else
	{
		ad_firedamage = ad_playdmg;
	}
	qc::ad_T_Damage (ad_targ, G->self, Ent (QI (E (G->self)->owner.bits ())), ad_firedamage, qk::ad_NOARMOR);
	qc::ad_BurnDeBuff (game::self (), ad_targ);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
