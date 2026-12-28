// rogue_runes.cpp -- the game code of QuakeC's rogue_runes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/frikbot.h"
#include "decls/vr_util.h"
#include "gview/rogue_runes.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int velocity_z = 18;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int RuneTouch = 7997;
constexpr int RuneSpawnPoint = 7998;
constexpr int RuneRespawn = 7999;
constexpr int SpawnRune = 8000;
constexpr int DropRune = 8001;
constexpr int DoSpawnRunes = 8002;
constexpr int SpawnRunes = 8003;
constexpr int RuneApplyEarth = 8004;
constexpr int RuneApplyBlackNoise = 8005;
constexpr int RuneApplyBlack = 8006;
constexpr int RuneApplyHell = 8007;
constexpr int VR_HasteActive = 8008;
constexpr int VR_Haste_FullAuto = 8009;
constexpr int VR_Haste_FramePace = 8010;
constexpr int RuneApplyElder = 8011;
constexpr int RuneHasElder = 8012;
constexpr int RunePrecache = 8013;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm black_magic_nl_nl_strength {62646}; // "Black Magic\n\nSTRENGTH"
constexpr game::StrImm earth_magic_nl_nl_resistance {62645}; // "Earth Magic\n\nRESISTANCE"
constexpr game::StrImm edler_magic_nl_nl_regeneration {62648}; // "Edler Magic\n\nRegeneration"
constexpr game::StrImm hell_magic_nl_nl_haste {62647}; // "Hell Magic\n\nHASTE"
constexpr game::StrImm info_player_deathmatch {56544}; // "info_player_deathmatch"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_end1_mdl {53990}; // "progs/end1.mdl"
constexpr game::StrImm progs_end2_mdl {53991}; // "progs/end2.mdl"
constexpr game::StrImm progs_end3_mdl {53992}; // "progs/end3.mdl"
constexpr game::StrImm progs_end4_mdl {53993}; // "progs/end4.mdl"
constexpr game::StrImm runes_end1_wav {62325}; // "runes/end1.wav"
constexpr game::StrImm runes_end2_wav {62649}; // "runes/end2.wav"
constexpr game::StrImm runes_end3_wav {62650}; // "runes/end3.wav"
constexpr game::StrImm runes_end4_wav {62651}; // "runes/end4.wav"
constexpr game::StrImm weapons_pkup_wav {53931}; // "weapons/pkup.wav"
constexpr game::StrImm you_already_have_a_rune_nl {62644}; // "You already have a rune\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_runes.qc:22
void RuneTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneTouch);
	if (QCPP_SNE (E (G->other)->classname, qstr::player) || (E (G->other)->health <= 0.0f))
	{
		return;
	}
	if (E (G->other)->rune != 0.0f)
	{
		if (E (G->other)->runetime < G->time)
		{
			qc::centerprint (G->other, qstr::you_already_have_a_rune_nl);
		}
		G->other.set (&qfields::runetime, G->time + 5.0f);
		return;
	}
	G->other.set (&qfields::rune, (float)((int)E (G->other)->rune | (int)self->rune));
	qc::VR_SoundVaried (G->other, qk::CHAN_ITEM, qstr::weapons_pkup_wav, 1.0f, qk::ATTN_NORM);
	if ((float)((int)self->rune & (int)qk::ITEM_RUNE1) != 0.0f)
	{
		qc::centerprint (G->other, qstr::earth_magic_nl_nl_resistance);
	}
	else if ((float)((int)self->rune & (int)qk::ITEM_RUNE2) != 0.0f)
	{
		qc::centerprint (G->other, qstr::black_magic_nl_nl_strength);
	}
	else if ((float)((int)self->rune & (int)qk::ITEM_RUNE3) != 0.0f)
	{
		qc::centerprint (G->other, qstr::hell_magic_nl_nl_haste);
	}
	else if ((float)((int)self->rune & (int)qk::ITEM_RUNE4) != 0.0f)
	{
		qc::centerprint (G->other, qstr::edler_magic_nl_nl_regeneration);
	}
	bi::remove (self);
}

// rogue_runes.qc:49
Ent RuneSpawnPoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneSpawnPoint);
	do
	{
		frame.loop ();
		G->rune_spawn_spot = Ent (bi::find (G->rune_spawn_spot, fld::classname, qstr::info_player_deathmatch).ofs ());
	} while (!(G->rune_spawn_spot != G->world));
	return G->rune_spawn_spot;
}

// rogue_runes.qc:60
void RuneRespawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneRespawn);
	int spot = qc::RuneSpawnPoint ().ofs ();
	bi::setorigin (self, E (spot)->origin);
	QSETF (self, fld::velocity_z, 389344, 300.0f);
	QSETF (self, fld::velocity_x, 389349, -300.0f + (qbi::random () * 600.0f));
	QSETF (self, fld::velocity_y, 389354, -300.0f + (qbi::random () * 600.0f));
	self.set (&qfields::nextthink, G->time + 120.0f);
}

// rogue_runes.qc:74
void SpawnRune (float r, Ent spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnRune);
	if (spot == G->world)
	{
		spot = qc::RuneSpawnPoint ();
	}
	int item = bi::spawn ().ofs ();
	bi::setorigin (Ent (item), E (spot)->origin);
	Ent (item).set (&qfields::rune, r);
	QSETF (item, fld::velocity_z, 389371, 300.0f);
	QSETF (item, fld::velocity_x, 389376, -300.0f + (qbi::random () * 600.0f));
	QSETF (item, fld::velocity_y, 389381, -300.0f + (qbi::random () * 600.0f));
	Ent (item).set (&qfields::flags, qk::FL_ITEM);
	Ent (item).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (item).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	if ((float)((int)r & (int)qk::ITEM_RUNE1) != 0.0f)
	{
		bi::setmodel (Ent (item), qstr::progs_end1_mdl);
	}
	else if ((float)((int)r & (int)qk::ITEM_RUNE2) != 0.0f)
	{
		bi::setmodel (Ent (item), qstr::progs_end2_mdl);
	}
	else if ((float)((int)r & (int)qk::ITEM_RUNE3) != 0.0f)
	{
		bi::setmodel (Ent (item), qstr::progs_end3_mdl);
	}
	else if ((float)((int)r & (int)qk::ITEM_RUNE4) != 0.0f)
	{
		bi::setmodel (Ent (item), qstr::progs_end4_mdl);
	}
	bi::setsize (Ent (item), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	Ent (item).set (&qfields::touch, game::Fn (fnum::RuneTouch));
	// remove after 2 minutes
	Ent (item).set (&qfields::nextthink, G->time + 120.0f);
	Ent (item).set (&qfields::think, game::Fn (fnum::RuneRespawn));
}

// rogue_runes.qc:110
void DropRune (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DropRune);
	if ((float)((int)self->rune & (int)qk::ITEM_RUNE1) != 0.0f)
	{
		qc::SpawnRune (qk::ITEM_RUNE1, self);
	}
	if ((float)((int)self->rune & (int)qk::ITEM_RUNE2) != 0.0f)
	{
		qc::SpawnRune (qk::ITEM_RUNE2, self);
	}
	if ((float)((int)self->rune & (int)qk::ITEM_RUNE3) != 0.0f)
	{
		qc::SpawnRune (qk::ITEM_RUNE3, self);
	}
	if ((float)((int)self->rune & (int)qk::ITEM_RUNE4) != 0.0f)
	{
		qc::SpawnRune (qk::ITEM_RUNE4, self);
	}
	self.set (&qfields::rune, 0.0f);
}

// rogue_runes.qc:123
void DoSpawnRunes (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoSpawnRunes);
	bi::remove (self);
	qc::SpawnRune (qk::ITEM_RUNE1, G->world);
	qc::SpawnRune (qk::ITEM_RUNE2, G->world);
	qc::SpawnRune (qk::ITEM_RUNE3, G->world);
	qc::SpawnRune (qk::ITEM_RUNE4, G->world);
}

// rogue_runes.qc:133
void SpawnRunes ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnRunes);
	if ((!G->deathmatch || !(float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)qk::GAMECFG_ENABLE_RUNES)) || G->runespawn)
	{
		return;
	}
	G->runespawn = 1.0f;
	int spawner = bi::spawn ().ofs ();
	Ent (spawner).set (&qfields::think, game::Fn (fnum::DoSpawnRunes));
	Ent (spawner).set (&qfields::nextthink, G->time + 0.100000001f);
}

// rogue_runes.qc:146
float RuneApplyEarth (float damage, Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyEarth);
	if ((float)((int)E (who)->rune & (int)qk::ITEM_RUNE1) != 0.0f)
	{
		if (E (who)->rune1_last_noise_time < G->time)
		{
			qc::sound (who, qk::CHAN_ITEM, qstr::runes_end1_wav, 1.0f, qk::ATTN_NORM);
			who.set (&qfields::rune1_last_noise_time, G->time + 1.0f);
		}
		return damage / 2.0f;
	}
	return damage;
}

// rogue_runes.qc:159
void RuneApplyBlackNoise (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyBlackNoise);
	if ((float)((int)E (who)->rune & (int)qk::ITEM_RUNE2) != 0.0f)
	{
		if (E (who)->rune2_last_noise_time < G->time)
		{
			qc::sound (who, qk::CHAN_ITEM, qstr::runes_end2_wav, 1.0f, qk::ATTN_NORM);
			who.set (&qfields::rune2_last_noise_time, G->time + 1.0f);
		}
	}
}

// rogue_runes.qc:169
float RuneApplyBlack (float damage, Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyBlack);
	if ((float)((int)E (who)->rune & (int)qk::ITEM_RUNE2) != 0.0f)
	{
		return damage * 2.0f;
	}
	return damage;
}

// rogue_runes.qc:176
float RuneApplyHell (float tvalue, Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyHell);
	// Dwell's Haste (dw_items.qc)
	if (E (who)->dw_haste_finished > G->time)
	{
		tvalue = tvalue * 0.600000024f;
	}
	if ((float)((int)E (who)->rune & (int)qk::ITEM_RUNE3) != 0.0f)
	{
		if (E (who)->rune3_last_noise_time < G->time)
		{
			qc::sound (who, qk::CHAN_ITEM, qstr::runes_end3_wav, 1.0f, qk::ATTN_NORM);
			who.set (&qfields::rune3_last_noise_time, G->time + 1.0f);
		}
		return (tvalue * 2.0f) / 3.0f;
	}
	return tvalue;
}

// rogue_runes.qc:191
float VR_HasteActive (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HasteActive);
	return (E (who)->dw_haste_finished > G->time) || (float)((int)E (who)->rune & (int)qk::ITEM_RUNE3);
}

// rogue_runes.qc:199
float VR_Haste_FullAuto (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haste_FullAuto);
	float t0 = qbi::cvar_hget (G->cvarh_vr_haste_full_auto);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_HasteActive (who);
	}
	return t0 && F (OFS_RETURN);
}

// rogue_runes.qc:207
void VR_Haste_FramePace (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haste_FramePace);
	if (!QI (qc::VR_HasteActive (self)))
	{
		return;
	}
	float k = qc::RuneApplyHell (0.100000001f, self);
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::nextthink2, G->time + k);
		return;
	}
	self.set (&qfields::nextthink, G->time + k);
}

// rogue_runes.qc:224
void RuneApplyElder (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyElder);
	if ((float)((int)E (who)->rune & (int)qk::ITEM_RUNE4) != 0.0f)
	{
		if (E (who)->rune4_last_regen_time < G->time && E (who)->health < 100.0f)
		{
			qc::sound (who, qk::CHAN_ITEM, qstr::runes_end4_wav, 1.0f, qk::ATTN_NORM);
			who.set (&qfields::health, E (who)->health + 5.0f);
			if (E (who)->health > 100.0f)
			{
				who.set (&qfields::health, 100.0f);
			}
			who.set (&qfields::rune4_last_regen_time, G->time + 1.0f);
		}
	}
}

// rogue_runes.qc:237
float RuneHasElder (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneHasElder);
	if ((float)((int)E (who)->rune & (int)qk::ITEM_RUNE4) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// rogue_runes.qc:244
void RunePrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::RunePrecache);
	if (qbi::cvar_hget (G->cvarh_deathmatch) != 0.0f)
	{
		if ((float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)qk::GAMECFG_ENABLE_RUNES) != 0.0f)
		{
			bi::precache_model (qstr::progs_end1_mdl);
			bi::precache_model (qstr::progs_end2_mdl);
			bi::precache_model (qstr::progs_end3_mdl);
			bi::precache_model (qstr::progs_end4_mdl);
			bi::precache_sound (qstr::runes_end1_wav);
			bi::precache_sound (qstr::runes_end2_wav);
			bi::precache_sound (qstr::runes_end3_wav);
			bi::precache_sound (qstr::runes_end4_wav);
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
