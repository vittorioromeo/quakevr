// rogue_runes.cpp -- the game code of QuakeC's rogue_runes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/frikbot.h"
#include "decls/vr_util.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int runetime = 2826;
constexpr int rune = 2825;
constexpr int classname = 28;
constexpr int velocity_z = 18;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int touch = 42;
constexpr int think = 44;
constexpr int rune1_last_noise_time = 2827;
constexpr int rune2_last_noise_time = 2828;
constexpr int rune3_last_noise_time = 2829;
constexpr int nextthink2 = 123;
constexpr int health = 48;
constexpr int rune4_last_regen_time = 2830;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// rogue_runes.qc:22
void RuneTouch ()
{
	QCPP_ENTERF(7997, 3);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0)
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	if (QF(t0) || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.rune) {
	if (E(G->other)->rune != 0.0f)
	{
		// if(other.runetime < time)
		if (E(G->other)->runetime < G->time)
		{
			// centerprint(other, "You already have a rune\n");
			qc::centerprint(G->other, QSTR(62644, "You already have a rune\n"));
		}
		// other.runetime = time + 5;
		QSETF(G->other, fld::runetime, 389281, G->time + 5.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// other.rune = other.rune | self.rune;
	t0 = QI((float)((int)E(G->other)->rune | (int)E(G->self)->rune));
	QSETF(G->other, fld::rune, 389287, QF(t0));
	// VR_SoundVaried(other, CHAN_ITEM, "weapons/pkup.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53931, "weapons/pkup.wav"), 1.0f, G->TRUE_);
	// if(self.rune & ITEM_RUNE1)
	if ((float)((int)E(G->self)->rune & (int)G->TRUE_) != 0.0f)
	{
		// centerprint(other, "Earth Magic\n\nRESISTANCE");
		qc::centerprint(G->other, QSTR(62645, "Earth Magic\n\nRESISTANCE"));
		// else if(self.rune & ITEM_RUNE2)
	}
	else if ((float)((int)E(G->self)->rune & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// centerprint(other, "Black Magic\n\nSTRENGTH");
		qc::centerprint(G->other, QSTR(62646, "Black Magic\n\nSTRENGTH"));
		// else if(self.rune & ITEM_RUNE3)
	}
	else if ((float)((int)E(G->self)->rune & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// centerprint(other, "Hell Magic\n\nHASTE");
		qc::centerprint(G->other, QSTR(62647, "Hell Magic\n\nHASTE"));
		// else if(self.rune & ITEM_RUNE4)
	}
	else if ((float)((int)E(G->self)->rune & (int)G->FL_CLIENT_) != 0.0f)
	{
		// centerprint(other, "Edler Magic\n\nRegeneration");
		qc::centerprint(G->other, QSTR(62648, "Edler Magic\n\nRegeneration"));
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:49
int RuneSpawnPoint ()
{
	QCPP_ENTERF(7998, 4);
	// "info_player_deathmatch");
s389329:
	QCPP_LOOP(4);
	G->rune_spawn_spot = QBUILTINI(qb::find, G->rune_spawn_spot, fld::classname, QSTR(56544, "info_player_deathmatch"));
	// if(rune_spawn_spot != world)
	if (!(G->rune_spawn_spot != G->world)) goto s389329;
	// return rune_spawn_spot;
	return QRET(G->rune_spawn_spot);
}

// rogue_runes.qc:60
void RuneRespawn ()
{
	QCPP_ENTERF(7999, 1);
	int spot, t0;
	// spot = RuneSpawnPoint();
	spot = qc::RuneSpawnPoint();
	// setorigin(self, spot.origin);
	QBUILTIN(qb::setorigin, G->self, E(spot)->origin);
	// self.velocity_z = 300;
	QSETF(G->self, fld::velocity_z, 389344, 300.0f);
	// self.velocity_x = -300 + (random() * 600);
	t0 = QI(qbi::random() * 600.0f);
	QSETF(G->self, fld::velocity_x, 389349, -300.0f + QF(t0));
	// self.velocity_y = -300 + (random() * 600);
	t0 = QI(qbi::random() * 600.0f);
	QSETF(G->self, fld::velocity_y, 389354, -300.0f + QF(t0));
	// self.nextthink = time + 120;
	QSETF(G->self, fld::nextthink, 389357, G->time + 120.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:74
void SpawnRune (float r, int spot)
{
	QCPP_ENTERF(8000, 2);
	float t0;
	int item;
	// if(spot == world)
	if (spot == G->world)
	{
		// spot = RuneSpawnPoint();
		spot = qc::RuneSpawnPoint();
	}
	// item = spawn();
	item = QBUILTINI(qb::spawn);
	// setorigin(item, spot.origin);
	QBUILTIN(qb::setorigin, item, E(spot)->origin);
	// item.rune = r;
	QSETF(item, fld::rune, 389369, r);
	// item.velocity_z = 300;
	QSETF(item, fld::velocity_z, 389371, 300.0f);
	// item.velocity_x = -300 + (random() * 600);
	t0 = qbi::random() * 600.0f;
	QSETF(item, fld::velocity_x, 389376, -300.0f + t0);
	// item.velocity_y = -300 + (random() * 600);
	t0 = qbi::random() * 600.0f;
	QSETF(item, fld::velocity_y, 389381, -300.0f + t0);
	// item.flags = FL_ITEM;
	QSETF(item, fld::flags, 389383, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.solid = SOLID_TRIGGER;
	QSETF(item, fld::solid, 389385, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	QSETF(item, fld::movetype, 389387, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if(r & ITEM_RUNE1)
	if ((float)((int)r & (int)G->TRUE_) != 0.0f)
	{
		// setmodel(item, "progs/end1.mdl");
		QBUILTIN(qb::setmodel, item, QSTR(53990, "progs/end1.mdl"));
		// else if(r & ITEM_RUNE2)
	}
	else if ((float)((int)r & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setmodel(item, "progs/end2.mdl");
		QBUILTIN(qb::setmodel, item, QSTR(53991, "progs/end2.mdl"));
		// else if(r & ITEM_RUNE3)
	}
	else if ((float)((int)r & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// setmodel(item, "progs/end3.mdl");
		QBUILTIN(qb::setmodel, item, QSTR(53992, "progs/end3.mdl"));
		// else if(r & ITEM_RUNE4)
	}
	else if ((float)((int)r & (int)G->FL_CLIENT_) != 0.0f)
	{
		// setmodel(item, "progs/end4.mdl");
		QBUILTIN(qb::setmodel, item, QSTR(53993, "progs/end4.mdl"));
	}
	// setsize(item, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, item, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// item.touch = RuneTouch;
	QSETI(item, fld::touch, 389420, G->RuneTouch);
	// item.nextthink = time + 120;    // remove after 2 minutes
	QSETF(item, fld::nextthink, 389423, G->time + 120.0f);
	// item.think = RuneRespawn;
	QSETI(item, fld::think, 389425, G->RuneRespawn);
	// };
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:110
void DropRune ()
{
	QCPP_ENTERF(8001, 4);
	// if(self.rune & ITEM_RUNE1)
	if ((float)((int)E(G->self)->rune & (int)G->TRUE_) != 0.0f)
	{
		// SpawnRune(ITEM_RUNE1, self);
		qc::SpawnRune(G->TRUE_, G->self);
	}
	// if(self.rune & ITEM_RUNE2)
	if ((float)((int)E(G->self)->rune & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// SpawnRune(ITEM_RUNE2, self);
		qc::SpawnRune(G->VR_ATT_DAGGER_, G->self);
	}
	// if(self.rune & ITEM_RUNE3)
	if ((float)((int)E(G->self)->rune & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// SpawnRune(ITEM_RUNE3, self);
		qc::SpawnRune(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->self);
	}
	// if(self.rune & ITEM_RUNE4)
	if ((float)((int)E(G->self)->rune & (int)G->FL_CLIENT_) != 0.0f)
	{
		// SpawnRune(ITEM_RUNE4, self);
		qc::SpawnRune(G->FL_CLIENT_, G->self);
	}
	// self.rune = 0;
	QSETF(G->self, fld::rune, 389456, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:123
void DoSpawnRunes ()
{
	QCPP_ENTERF(8002, 2);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(389460, 1, 14); // remove
	// SpawnRune(ITEM_RUNE1, world);
	F(OFS_PARM0) = G->TRUE_;
	I(OFS_PARM1) = G->world;
	QCPP_CALL(389463, 2, qct::SpawnRune);
	// SpawnRune(ITEM_RUNE2, world);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	I(OFS_PARM1) = G->world;
	QCPP_CALL(389466, 2, qct::SpawnRune);
	// SpawnRune(ITEM_RUNE3, world);
	F(OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM1) = G->world;
	QCPP_CALL(389469, 2, qct::SpawnRune);
	// SpawnRune(ITEM_RUNE4, world);
	F(OFS_PARM0) = G->FL_CLIENT_;
	I(OFS_PARM1) = G->world;
	QCPP_CALL(389472, 2, qct::SpawnRune);
	// };
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:133
void SpawnRunes ()
{
	QCPP_ENTERF(8003, 2);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float t0;
	int spawner;
	// if(!deathmatch || !(cvar_hget(cvarh_gamecfg) & GAMECFG_ENABLE_RUNES) || runespawn)
	t0 = !G->deathmatch;
	if (!QI(t0))
	{
		t1 = !(float)((int)qbi::cvar_hget(G->cvarh_gamecfg) & (int)G->TRUE_);
	}
	if ((t0 || t1) || G->runespawn)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// runespawn = 1;
	G->runespawn = 1.0f;
	// spawner = spawn();
	spawner = QBUILTINI(qb::spawn);
	// spawner.think = DoSpawnRunes;
	QSETI(spawner, fld::think, 389487, G->DoSpawnRunes);
	// spawner.nextthink = time + 0.1;
	QSETF(spawner, fld::nextthink, 389490, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:146
float RuneApplyEarth (float damage, int who)
{
	QCPP_ENTERF(8004, 4);
	// if(who.rune & ITEM_RUNE1) {
	if ((float)((int)E(who)->rune & (int)G->TRUE_) != 0.0f)
	{
		// if(who.rune1_last_noise_time < time) {
		if (E(who)->rune1_last_noise_time < G->time)
		{
			// sound(who, CHAN_ITEM, "runes/end1.wav", 1, ATTN_NORM);
			qc::sound(who, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(62325, "runes/end1.wav"), 1.0f, G->TRUE_);
			// who.rune1_last_noise_time = time + 1.0;
			QSETF(who, fld::rune1_last_noise_time, 389507, G->time + 1.0f);
		}
		// return damage/2;
		return QRET(damage / 2.0f);
	}
	// return damage;
	return QRET(damage);
}

// rogue_runes.qc:159
void RuneApplyBlackNoise (int who)
{
	QCPP_ENTERF(8005, 4);
	// if(who.rune & ITEM_RUNE2)
	if ((float)((int)E(who)->rune & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if(who.rune2_last_noise_time < time) {
		if (E(who)->rune2_last_noise_time < G->time)
		{
			// sound(who, CHAN_ITEM, "runes/end2.wav", 1, ATTN_NORM);
			qc::sound(who, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(62649, "runes/end2.wav"), 1.0f, G->TRUE_);
			// who.rune2_last_noise_time = time + 1.0;
			QSETF(who, fld::rune2_last_noise_time, 389526, G->time + 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:169
float RuneApplyBlack (float damage, int who)
{
	QCPP_ENTERF(8006, 4);
	// if(who.rune & ITEM_RUNE2)
	if ((float)((int)E(who)->rune & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return damage*2;
		return QRET(damage * 2.0f);
	}
	// return damage;
	return QRET(damage);
}

// rogue_runes.qc:176
float RuneApplyHell (float tvalue, int who)
{
	QCPP_ENTERF(8007, 3);
	// if(who.dw_haste_finished > time) { tvalue = tvalue * 0.6; } // Dwell's Haste (dw_items.qc)
	if (E(who)->dw_haste_finished > G->time)
	{
		tvalue = tvalue * 0.600000024f;
	}
	// if(who.rune & ITEM_RUNE3) {
	if ((float)((int)E(who)->rune & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if(who.rune3_last_noise_time < time) {
		if (E(who)->rune3_last_noise_time < G->time)
		{
			// sound(who, CHAN_ITEM, "runes/end3.wav", 1, ATTN_NORM);
			qc::sound(who, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(62650, "runes/end3.wav"), 1.0f, G->TRUE_);
			// who.rune3_last_noise_time = time + 1.0;
			QSETF(who, fld::rune3_last_noise_time, 389554, G->time + 1.0f);
		}
		// return (tvalue * 2) / 3;
		return QRET((tvalue * 2.0f) / 3.0f);
	}
	// return tvalue;
	return QRET(tvalue);
}

// rogue_runes.qc:191
float VR_HasteActive (int who)
{
	QCPP_ENTERF(8008, 3);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float t0;
	// return who.dw_haste_finished > time || (who.rune & ITEM_RUNE3);
	t0 = E(who)->dw_haste_finished > G->time;
	if (!QI(t0))
	{
		t1 = (float)((int)E(who)->rune & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	return QRET(t0 || t1);
}

// rogue_runes.qc:199
float VR_Haste_FullAuto (int who)
{
	QCPP_ENTERF(8009, 2);
	float t0;
	// return cvar_hget(cvarh_vr_haste_full_auto) && VR_HasteActive(who);
	t0 = qbi::cvar_hget(G->cvarh_vr_haste_full_auto);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_HasteActive(who);
	}
	return QRET(t0 && F(OFS_RETURN));
}

// rogue_runes.qc:207
void VR_Haste_FramePace (float xHand)
{
	QCPP_ENTERF(8010, 2);
	float k, t0;
	// if(!VR_HasteActive(self))
	t0 = qc::VR_HasteActive(G->self);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float k = RuneApplyHell(0.1, self);
	k = qc::RuneApplyHell(0.100000001f, G->self);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.nextthink2 = time + k;
		QSETF(G->self, fld::nextthink2, 389588, G->time + k);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + k;
	QSETF(G->self, fld::nextthink, 389592, G->time + k);
	// };
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:224
void RuneApplyElder (int who)
{
	QCPP_ENTERF(8011, 4);
	// if(who.rune & ITEM_RUNE4) {
	if ((float)((int)E(who)->rune & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if(who.rune4_last_regen_time < time && who.health < 100) {
		if (E(who)->rune4_last_regen_time < G->time && E(who)->health < 100.0f)
		{
			// sound(who, CHAN_ITEM, "runes/end4.wav", 1, ATTN_NORM);
			qc::sound(who, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(62651, "runes/end4.wav"), 1.0f, G->TRUE_);
			// who.health = who.health + 5;
			QSETF(who, fld::health, 389614, E(who)->health + 5.0f);
			// if(who.health > 100)
			if (E(who)->health > 100.0f)
			{
				// who.health = 100;
				QSETF(who, fld::health, 389619, 100.0f);
			}
			// who.rune4_last_regen_time = time + 1.0;
			QSETF(who, fld::rune4_last_regen_time, 389622, G->time + 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// rogue_runes.qc:237
float RuneHasElder (int who)
{
	QCPP_ENTERF(8012, 4);
	// if(who.rune & ITEM_RUNE4)
	if ((float)((int)E(who)->rune & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// rogue_runes.qc:244
void RunePrecache ()
{
	QCPP_ENTERF(8013, 2);
	float t0;
	// if(cvar_hget(cvarh_deathmatch))
	t0 = qbi::cvar_hget(G->cvarh_deathmatch) != 0.0f;
	if (QI(t0))
	{
		// if(cvar_hget(cvarh_gamecfg) & GAMECFG_ENABLE_RUNES) {
		if ((float)((int)qbi::cvar_hget(G->cvarh_gamecfg) & (int)G->TRUE_) != 0.0f)
		{
			// precache_model("progs/end1.mdl");
			QBUILTIN(qb::precache_model, QSTR(53990, "progs/end1.mdl"));
			// precache_model("progs/end2.mdl");
			QBUILTIN(qb::precache_model, QSTR(53991, "progs/end2.mdl"));
			// precache_model("progs/end3.mdl");
			QBUILTIN(qb::precache_model, QSTR(53992, "progs/end3.mdl"));
			// precache_model("progs/end4.mdl");
			QBUILTIN(qb::precache_model, QSTR(53993, "progs/end4.mdl"));
			// precache_sound("runes/end1.wav");
			QBUILTIN(qb::precache_sound, QSTR(62325, "runes/end1.wav"));
			// precache_sound("runes/end2.wav");
			QBUILTIN(qb::precache_sound, QSTR(62649, "runes/end2.wav"));
			// precache_sound("runes/end3.wav");
			QBUILTIN(qb::precache_sound, QSTR(62650, "runes/end3.wav"));
			// precache_sound("runes/end4.wav");
			QBUILTIN(qb::precache_sound, QSTR(62651, "runes/end4.wav"));
		}
		// };
	}
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void RuneTouch ()
{
	float *const qg = qcvm->globals;
	qc::RuneTouch ();
	QCPP_DONEG();
}
void RuneSpawnPoint ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::RuneSpawnPoint ();
}
void RuneRespawn ()
{
	float *const qg = qcvm->globals;
	qc::RuneRespawn ();
	QCPP_DONEG();
}
void SpawnRune ()
{
	float *const qg = qcvm->globals;
	qc::SpawnRune (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void DropRune ()
{
	float *const qg = qcvm->globals;
	qc::DropRune ();
	QCPP_DONEG();
}
void DoSpawnRunes ()
{
	float *const qg = qcvm->globals;
	qc::DoSpawnRunes ();
	QCPP_DONEG();
}
void SpawnRunes ()
{
	float *const qg = qcvm->globals;
	qc::SpawnRunes ();
	QCPP_DONEG();
}
void RuneApplyEarth ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::RuneApplyEarth (F(OFS_PARM0), I(OFS_PARM1));
}
void RuneApplyBlackNoise ()
{
	float *const qg = qcvm->globals;
	qc::RuneApplyBlackNoise (I(OFS_PARM0));
	QCPP_DONEG();
}
void RuneApplyBlack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::RuneApplyBlack (F(OFS_PARM0), I(OFS_PARM1));
}
void RuneApplyHell ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::RuneApplyHell (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_HasteActive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HasteActive (I(OFS_PARM0));
}
void VR_Haste_FullAuto ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Haste_FullAuto (I(OFS_PARM0));
}
void VR_Haste_FramePace ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haste_FramePace (F(OFS_PARM0));
	QCPP_DONEG();
}
void RuneApplyElder ()
{
	float *const qg = qcvm->globals;
	qc::RuneApplyElder (I(OFS_PARM0));
	QCPP_DONEG();
}
void RuneHasElder ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::RuneHasElder (I(OFS_PARM0));
}
void RunePrecache ()
{
	float *const qg = qcvm->globals;
	qc::RunePrecache ();
	QCPP_DONEG();
}
} // namespace qct
