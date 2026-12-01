// rogue_runes.cpp -- the game code of QuakeC's rogue_runes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/frikbot.h"
#include "decls/vr_util.h"
#include "gview/rogue_runes.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int velocity_z = 18;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0)
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// if(other.rune) {
	if (E (G->other)->rune != 0.0f)
	{
		// if(other.runetime < time)
		if (E (G->other)->runetime < G->time)
		{
			// centerprint(other, "You already have a rune\n");
			qc::centerprint (G->other, qstr::you_already_have_a_rune_nl);
		}
		// other.runetime = time + 5;
		G->other.set (&qfields::runetime, G->time + 5.0f);
		// return;
		return;
	}
	// other.rune = other.rune | self.rune;
	t0 = QI ((float)((int)E (G->other)->rune | (int)self->rune));
	G->other.set (&qfields::rune, QF (t0));
	// VR_SoundVaried(other, CHAN_ITEM, "weapons/pkup.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::weapons_pkup_wav, 1.0f, G->TRUE_);
	// if(self.rune & ITEM_RUNE1)
	if ((float)((int)self->rune & (int)G->TRUE_) != 0.0f)
	{
		// centerprint(other, "Earth Magic\n\nRESISTANCE");
		qc::centerprint (G->other, qstr::earth_magic_nl_nl_resistance);
		// else if(self.rune & ITEM_RUNE2)
	}
	else if ((float)((int)self->rune & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// centerprint(other, "Black Magic\n\nSTRENGTH");
		qc::centerprint (G->other, qstr::black_magic_nl_nl_strength);
		// else if(self.rune & ITEM_RUNE3)
	}
	else if ((float)((int)self->rune & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// centerprint(other, "Hell Magic\n\nHASTE");
		qc::centerprint (G->other, qstr::hell_magic_nl_nl_haste);
		// else if(self.rune & ITEM_RUNE4)
	}
	else if ((float)((int)self->rune & (int)G->FL_CLIENT_) != 0.0f)
	{
		// centerprint(other, "Edler Magic\n\nRegeneration");
		qc::centerprint (G->other, qstr::edler_magic_nl_nl_regeneration);
	}
	// remove(self);
	bi::remove (self);
	// };
}

// rogue_runes.qc:49
Ent RuneSpawnPoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneSpawnPoint);
	// "info_player_deathmatch");
	do
	{
		frame.loop ();
		G->rune_spawn_spot = Ent (bi::find (G->rune_spawn_spot, fld::classname, qstr::info_player_deathmatch).ofs ());
		// if(rune_spawn_spot != world)
	} while (!(G->rune_spawn_spot != G->world));
	// return rune_spawn_spot;
	return G->rune_spawn_spot;
}

// rogue_runes.qc:60
void RuneRespawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneRespawn);
	int spot, t0;
	// spot = RuneSpawnPoint();
	spot = qc::RuneSpawnPoint ().ofs ();
	// setorigin(self, spot.origin);
	bi::setorigin (self, E (spot)->origin);
	// self.velocity_z = 300;
	QSETF (self, fld::velocity_z, 389344, 300.0f);
	// self.velocity_x = -300 + (random() * 600);
	t0 = QI (qbi::random () * 600.0f);
	QSETF (self, fld::velocity_x, 389349, -300.0f + QF (t0));
	// self.velocity_y = -300 + (random() * 600);
	t0 = QI (qbi::random () * 600.0f);
	QSETF (self, fld::velocity_y, 389354, -300.0f + QF (t0));
	// self.nextthink = time + 120;
	self.set (&qfields::nextthink, G->time + 120.0f);
	// };
}

// rogue_runes.qc:74
void SpawnRune (float r, Ent spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnRune);
	float t0;
	int item;
	// if(spot == world)
	if (spot == G->world)
	{
		// spot = RuneSpawnPoint();
		spot = qc::RuneSpawnPoint ();
	}
	// item = spawn();
	item = bi::spawn ().ofs ();
	// setorigin(item, spot.origin);
	bi::setorigin (Ent (item), E (spot)->origin);
	// item.rune = r;
	Ent (item).set (&qfields::rune, r);
	// item.velocity_z = 300;
	QSETF (item, fld::velocity_z, 389371, 300.0f);
	// item.velocity_x = -300 + (random() * 600);
	t0 = qbi::random () * 600.0f;
	QSETF (item, fld::velocity_x, 389376, -300.0f + t0);
	// item.velocity_y = -300 + (random() * 600);
	t0 = qbi::random () * 600.0f;
	QSETF (item, fld::velocity_y, 389381, -300.0f + t0);
	// item.flags = FL_ITEM;
	Ent (item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.solid = SOLID_TRIGGER;
	Ent (item).set (&qfields::solid, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	Ent (item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if(r & ITEM_RUNE1)
	if ((float)((int)r & (int)G->TRUE_) != 0.0f)
	{
		// setmodel(item, "progs/end1.mdl");
		bi::setmodel (Ent (item), qstr::progs_end1_mdl);
		// else if(r & ITEM_RUNE2)
	}
	else if ((float)((int)r & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setmodel(item, "progs/end2.mdl");
		bi::setmodel (Ent (item), qstr::progs_end2_mdl);
		// else if(r & ITEM_RUNE3)
	}
	else if ((float)((int)r & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// setmodel(item, "progs/end3.mdl");
		bi::setmodel (Ent (item), qstr::progs_end3_mdl);
		// else if(r & ITEM_RUNE4)
	}
	else if ((float)((int)r & (int)G->FL_CLIENT_) != 0.0f)
	{
		// setmodel(item, "progs/end4.mdl");
		bi::setmodel (Ent (item), qstr::progs_end4_mdl);
	}
	// setsize(item, '-16 -16 0', '16 16 56');
	bi::setsize (Ent (item), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// item.touch = RuneTouch;
	Ent (item).set (&qfields::touch, G->RuneTouch);
	// item.nextthink = time + 120;    // remove after 2 minutes
	Ent (item).set (&qfields::nextthink, G->time + 120.0f);
	// item.think = RuneRespawn;
	Ent (item).set (&qfields::think, G->RuneRespawn);
	// };
}

// rogue_runes.qc:110
void DropRune (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DropRune);
	// if(self.rune & ITEM_RUNE1)
	if ((float)((int)self->rune & (int)G->TRUE_) != 0.0f)
	{
		// SpawnRune(ITEM_RUNE1, self);
		qc::SpawnRune (G->TRUE_, self);
	}
	// if(self.rune & ITEM_RUNE2)
	if ((float)((int)self->rune & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// SpawnRune(ITEM_RUNE2, self);
		qc::SpawnRune (G->VR_ATT_DAGGER_, self);
	}
	// if(self.rune & ITEM_RUNE3)
	if ((float)((int)self->rune & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// SpawnRune(ITEM_RUNE3, self);
		qc::SpawnRune (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, self);
	}
	// if(self.rune & ITEM_RUNE4)
	if ((float)((int)self->rune & (int)G->FL_CLIENT_) != 0.0f)
	{
		// SpawnRune(ITEM_RUNE4, self);
		qc::SpawnRune (G->FL_CLIENT_, self);
	}
	// self.rune = 0;
	self.set (&qfields::rune, 0.0f);
	// };
}

// rogue_runes.qc:123
void DoSpawnRunes (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoSpawnRunes);
	// remove(self);
	bi::remove (self);
	// SpawnRune(ITEM_RUNE1, world);
	qc::SpawnRune (G->TRUE_, G->world);
	// SpawnRune(ITEM_RUNE2, world);
	qc::SpawnRune (G->VR_ATT_DAGGER_, G->world);
	// SpawnRune(ITEM_RUNE3, world);
	qc::SpawnRune (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->world);
	// SpawnRune(ITEM_RUNE4, world);
	qc::SpawnRune (G->FL_CLIENT_, G->world);
	// };
}

// rogue_runes.qc:133
void SpawnRunes ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnRunes);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0;
	int spawner;
	// if(!deathmatch || !(cvar_hget(cvarh_gamecfg) & GAMECFG_ENABLE_RUNES) || runespawn)
	t0 = !G->deathmatch;
	if (!QI (t0))
	{
		t1 = !(float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)G->TRUE_);
	}
	if ((t0 || t1) || G->runespawn)
	{
		// return;
		return;
	}
	// runespawn = 1;
	G->runespawn = 1.0f;
	// spawner = spawn();
	spawner = bi::spawn ().ofs ();
	// spawner.think = DoSpawnRunes;
	Ent (spawner).set (&qfields::think, G->DoSpawnRunes);
	// spawner.nextthink = time + 0.1;
	Ent (spawner).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_runes.qc:146
float RuneApplyEarth (float damage, Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyEarth);
	// if(who.rune & ITEM_RUNE1) {
	if ((float)((int)E (who)->rune & (int)G->TRUE_) != 0.0f)
	{
		// if(who.rune1_last_noise_time < time) {
		if (E (who)->rune1_last_noise_time < G->time)
		{
			// sound(who, CHAN_ITEM, "runes/end1.wav", 1, ATTN_NORM);
			qc::sound (who, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::runes_end1_wav, 1.0f, G->TRUE_);
			// who.rune1_last_noise_time = time + 1.0;
			who.set (&qfields::rune1_last_noise_time, G->time + 1.0f);
		}
		// return damage/2;
		return damage / 2.0f;
	}
	// return damage;
	return damage;
}

// rogue_runes.qc:159
void RuneApplyBlackNoise (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyBlackNoise);
	// if(who.rune & ITEM_RUNE2)
	if ((float)((int)E (who)->rune & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if(who.rune2_last_noise_time < time) {
		if (E (who)->rune2_last_noise_time < G->time)
		{
			// sound(who, CHAN_ITEM, "runes/end2.wav", 1, ATTN_NORM);
			qc::sound (who, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::runes_end2_wav, 1.0f, G->TRUE_);
			// who.rune2_last_noise_time = time + 1.0;
			who.set (&qfields::rune2_last_noise_time, G->time + 1.0f);
		}
		// };
	}
}

// rogue_runes.qc:169
float RuneApplyBlack (float damage, Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyBlack);
	// if(who.rune & ITEM_RUNE2)
	if ((float)((int)E (who)->rune & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return damage*2;
		return damage * 2.0f;
	}
	// return damage;
	return damage;
}

// rogue_runes.qc:176
float RuneApplyHell (float tvalue, Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyHell);
	// if(who.dw_haste_finished > time) { tvalue = tvalue * 0.6; } // Dwell's Haste (dw_items.qc)
	if (E (who)->dw_haste_finished > G->time)
	{
		tvalue = tvalue * 0.600000024f;
	}
	// if(who.rune & ITEM_RUNE3) {
	if ((float)((int)E (who)->rune & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if(who.rune3_last_noise_time < time) {
		if (E (who)->rune3_last_noise_time < G->time)
		{
			// sound(who, CHAN_ITEM, "runes/end3.wav", 1, ATTN_NORM);
			qc::sound (who, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::runes_end3_wav, 1.0f, G->TRUE_);
			// who.rune3_last_noise_time = time + 1.0;
			who.set (&qfields::rune3_last_noise_time, G->time + 1.0f);
		}
		// return (tvalue * 2) / 3;
		return (tvalue * 2.0f) / 3.0f;
	}
	// return tvalue;
	return tvalue;
}

// rogue_runes.qc:191
float VR_HasteActive (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HasteActive);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0;
	// return who.dw_haste_finished > time || (who.rune & ITEM_RUNE3);
	t0 = E (who)->dw_haste_finished > G->time;
	if (!QI (t0))
	{
		t1 = (float)((int)E (who)->rune & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	return t0 || t1;
}

// rogue_runes.qc:199
float VR_Haste_FullAuto (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haste_FullAuto);
	float t0;
	// return cvar_hget(cvarh_vr_haste_full_auto) && VR_HasteActive(who);
	t0 = qbi::cvar_hget (G->cvarh_vr_haste_full_auto);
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
	float k, t0;
	// if(!VR_HasteActive(self))
	t0 = qc::VR_HasteActive (self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float k = RuneApplyHell(0.1, self);
	k = qc::RuneApplyHell (0.100000001f, self);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.nextthink2 = time + k;
		self.set (&qfields::nextthink2, G->time + k);
		// };
		return;
	}
	// self.nextthink = time + k;
	self.set (&qfields::nextthink, G->time + k);
	// };
}

// rogue_runes.qc:224
void RuneApplyElder (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneApplyElder);
	// if(who.rune & ITEM_RUNE4) {
	if ((float)((int)E (who)->rune & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if(who.rune4_last_regen_time < time && who.health < 100) {
		if (E (who)->rune4_last_regen_time < G->time && E (who)->health < 100.0f)
		{
			// sound(who, CHAN_ITEM, "runes/end4.wav", 1, ATTN_NORM);
			qc::sound (who, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::runes_end4_wav, 1.0f, G->TRUE_);
			// who.health = who.health + 5;
			who.set (&qfields::health, E (who)->health + 5.0f);
			// if(who.health > 100)
			if (E (who)->health > 100.0f)
			{
				// who.health = 100;
				who.set (&qfields::health, 100.0f);
			}
			// who.rune4_last_regen_time = time + 1.0;
			who.set (&qfields::rune4_last_regen_time, G->time + 1.0f);
		}
		// };
	}
}

// rogue_runes.qc:237
float RuneHasElder (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RuneHasElder);
	// if(who.rune & ITEM_RUNE4)
	if ((float)((int)E (who)->rune & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// rogue_runes.qc:244
void RunePrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::RunePrecache);
	float t0;
	// if(cvar_hget(cvarh_deathmatch))
	t0 = qbi::cvar_hget (G->cvarh_deathmatch) != 0.0f;
	if (QI (t0))
	{
		// if(cvar_hget(cvarh_gamecfg) & GAMECFG_ENABLE_RUNES) {
		if ((float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)G->TRUE_) != 0.0f)
		{
			// precache_model("progs/end1.mdl");
			bi::precache_model (qstr::progs_end1_mdl);
			// precache_model("progs/end2.mdl");
			bi::precache_model (qstr::progs_end2_mdl);
			// precache_model("progs/end3.mdl");
			bi::precache_model (qstr::progs_end3_mdl);
			// precache_model("progs/end4.mdl");
			bi::precache_model (qstr::progs_end4_mdl);
			// precache_sound("runes/end1.wav");
			bi::precache_sound (qstr::runes_end1_wav);
			// precache_sound("runes/end2.wav");
			bi::precache_sound (qstr::runes_end2_wav);
			// precache_sound("runes/end3.wav");
			bi::precache_sound (qstr::runes_end3_wav);
			// precache_sound("runes/end4.wav");
			bi::precache_sound (qstr::runes_end4_wav);
		}
		// };
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void RuneTouch ()
{
	float* const qg = qcvm->globals;
	qc::RuneTouch (game::self ());
	QCPP_DONEG ();
}
void RuneSpawnPoint ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::RuneSpawnPoint ().ofs ();
}
void RuneRespawn ()
{
	float* const qg = qcvm->globals;
	qc::RuneRespawn (game::self ());
	QCPP_DONEG ();
}
void SpawnRune ()
{
	float* const qg = qcvm->globals;
	qc::SpawnRune (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void DropRune ()
{
	float* const qg = qcvm->globals;
	qc::DropRune (game::self ());
	QCPP_DONEG ();
}
void DoSpawnRunes ()
{
	float* const qg = qcvm->globals;
	qc::DoSpawnRunes (game::self ());
	QCPP_DONEG ();
}
void SpawnRunes ()
{
	float* const qg = qcvm->globals;
	qc::SpawnRunes ();
	QCPP_DONEG ();
}
void RuneApplyEarth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::RuneApplyEarth (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void RuneApplyBlackNoise ()
{
	float* const qg = qcvm->globals;
	qc::RuneApplyBlackNoise (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void RuneApplyBlack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::RuneApplyBlack (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void RuneApplyHell ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::RuneApplyHell (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_HasteActive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HasteActive (Ent (I (OFS_PARM0)));
}
void VR_Haste_FullAuto ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Haste_FullAuto (Ent (I (OFS_PARM0)));
}
void VR_Haste_FramePace ()
{
	float* const qg = qcvm->globals;
	qc::VR_Haste_FramePace (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void RuneApplyElder ()
{
	float* const qg = qcvm->globals;
	qc::RuneApplyElder (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void RuneHasElder ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::RuneHasElder (Ent (I (OFS_PARM0)));
}
void RunePrecache ()
{
	float* const qg = qcvm->globals;
	qc::RunePrecache ();
	QCPP_DONEG ();
}
} // namespace qct
