// rogue_random.cpp -- the game code of QuakeC's rogue_random.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int touch = 42;
constexpr int th_die = 468;
constexpr int handtouch = 120;
constexpr int noise = 101;
constexpr int netname = 74;
constexpr int vr_itemId = 119;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// rogue_random.qc:13
void random_pick_type ()
{
	QCPP_ENTERF(7994, 1);
	float randItem;
	int pickup, ternary;
	// randItem = random();
	randItem = qbi::random();
	// self.touch = powerup_touch;
	QSETI(G->self, fld::touch, 389084, G->powerup_touch);
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// void() pickup = randItem < 0.4 ? newitems_touch : powerup_touch;
	if (randItem < 0.400000006f)
	{
		ternary = G->newitems_touch;
	}
	else
	{
		ternary = G->powerup_touch;
	}
	pickup = ternary;
	// if(self.handtouch == itemTouch)
	if (E(G->self)->handtouch == G->itemTouch)
	{
		// self.th_die = pickup;
		QSETI(G->self, fld::th_die, 389099, pickup);
		// else
		// self.handtouch = pickup;
	}
	else
	{
		QSETI(G->self, fld::handtouch, 389102, pickup);
		// if(randItem < 0.2)
	}
	if (randItem < 0.200000003f)
	{
		// self.noise = "shield/pickup.wav";
		QSETI(G->self, fld::noise, 389106, QSTR(62440, "shield/pickup.wav"));
		// setmodel(self, "progs/shield.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53439, "progs/shield.mdl"));
		// self.netname = "Power Shield";
		QSETI(G->self, fld::netname, 389111, QSTR(62438, "Power Shield"));
		// self.vr_itemId = IID_SHIELD;
		QSETF(G->self, fld::vr_itemId, 389113, G->IID_SHIELD_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(randItem < 0.4)
	if (randItem < 0.400000006f)
	{
		// self.noise = "belt/pickup.wav";
		QSETI(G->self, fld::noise, 389118, QSTR(62441, "belt/pickup.wav"));
		// setmodel(self, "progs/beltup.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53444, "progs/beltup.mdl"));
		// self.netname = "Anti-Grav Belt";
		QSETI(G->self, fld::netname, 389123, QSTR(62439, "Anti-Grav Belt"));
		// self.vr_itemId = IID_ANTIGRAV;
		QSETF(G->self, fld::vr_itemId, 389125, G->IID_ANTIGRAV_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(randItem < 0.6)
	if (randItem < 0.600000024f)
	{
		// self.noise = "items/protect.wav";
		QSETI(G->self, fld::noise, 389130, QSTR(54003, "items/protect.wav"));
		// setmodel(self, "progs/invulner.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(54002, "progs/invulner.mdl"));
		// self.classname = "item_artifact_invulnerability";
		QSETI(G->self, fld::classname, 389135, QSTR(53997, "item_artifact_invulnerability"));
		// self.netname = "Pentagram of Protection";
		QSETI(G->self, fld::netname, 389137, QSTR(54005, "Pentagram of Protection"));
		// self.vr_itemId = IID_INVULNERABILITY;
		QSETF(G->self, fld::vr_itemId, 389139, G->FL_CLIENT_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(randItem < 0.8)
	if (randItem < 0.800000012f)
	{
		// self.noise = "items/inv1.wav";
		QSETI(G->self, fld::noise, 389144, QSTR(54011, "items/inv1.wav"));
		// setmodel(self, "progs/invisibl.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(54010, "progs/invisibl.mdl"));
		// self.classname = "item_artifact_invisibility";
		QSETI(G->self, fld::classname, 389149, QSTR(53998, "item_artifact_invisibility"));
		// self.netname = "Ring of Shadows";
		QSETI(G->self, fld::netname, 389151, QSTR(54014, "Ring of Shadows"));
		// self.vr_itemId = IID_INVISIBILITY;
		QSETF(G->self, fld::vr_itemId, 389153, G->AID_PLASMA_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.noise = "items/damage.wav";
	QSETI(G->self, fld::noise, 389156, QSTR(54016, "items/damage.wav"));
	// setmodel(self, "progs/quaddama.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54015, "progs/quaddama.mdl"));
	// self.classname = "item_artifact_super_damage";
	QSETI(G->self, fld::classname, 389161, QSTR(54001, "item_artifact_super_damage"));
	// self.netname = "Quad Damage";
	QSETI(G->self, fld::netname, 389163, QSTR(54018, "Quad Damage"));
	// self.vr_itemId = IID_QUAD;
	QSETF(G->self, fld::vr_itemId, 389165, G->MOVETYPE_BOUNCE_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_random_powerup (0 .5 .8) (-16 -16 -24) (16 16 32)
The Random Box!

Contains a random powerup.
*/
// rogue_random.qc:80
void item_random_powerup ()
{
	QCPP_ENTERF(7995, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/beltup.mdl", "progs/p_shield.mdl", "progs/shield.mdl", "sound/belt/fadeout.wav") && VR_Has4("sound/belt/pickup.wav", "so
	t0 = qc::VR_Has4(QSTR(53444, "progs/beltup.mdl"), QSTR(53440, "progs/p_shield.mdl"), QSTR(53439, "progs/shield.mdl"), QSTR(53447, "sound/belt/fadeout.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53446, "sound/belt/pickup.wav"), QSTR(53445, "sound/belt/use.wav"), QSTR(62635, "sound/items/damage.wav"), QSTR(62636, "sound/items/damage2.wav"));
	}
	t0 = ((t0 && F(OFS_RETURN)) && qc::VR_Has4(QSTR(62637, "sound/items/damage3.wav"), QSTR(62638, "sound/items/inv1.wav"), QSTR(62639, "sound/items/inv2.wav"), QSTR(62640, "sound/items/inv3.wav"))) && qc::VR_Has4(QSTR(62641, "sound/items/protect.wav"), QSTR(62642, "sound/items/protect2.wav"), QSTR(62643, "sound/items/protect3.wav"), QSTR(53443, "sound/shield/fadeout.wav"));
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53441, "sound/shield/hit.wav"), QSTR(53442, "sound/shield/pickup.wav"), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!deathmatch && !vr_spawn_live) // VR: a map's in deathmatch only; the toolgun's anywhere
	if ((!G->deathmatch) && (!G->vr_spawn_live))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/shield.mdl");
	QBUILTIN(qb::precache_model, QSTR(53439, "progs/shield.mdl"));
	// precache_model("progs/p_shield.mdl");
	QBUILTIN(qb::precache_model, QSTR(53440, "progs/p_shield.mdl"));
	// precache_model("progs/beltup.mdl");
	QBUILTIN(qb::precache_model, QSTR(53444, "progs/beltup.mdl"));
	// precache_model("progs/invulner.mdl");
	QBUILTIN(qb::precache_model, QSTR(54002, "progs/invulner.mdl"));
	// precache_model("progs/invisibl.mdl");
	QBUILTIN(qb::precache_model, QSTR(54010, "progs/invisibl.mdl"));
	// precache_model("progs/quaddama.mdl");
	QBUILTIN(qb::precache_model, QSTR(54015, "progs/quaddama.mdl"));
	// precache_sound("items/inv1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54011, "items/inv1.wav"));
	// precache_sound("items/inv2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54012, "items/inv2.wav"));
	// precache_sound("items/inv3.wav");
	QBUILTIN(qb::precache_sound, QSTR(54013, "items/inv3.wav"));
	// precache_sound("items/protect.wav");
	QBUILTIN(qb::precache_sound, QSTR(54003, "items/protect.wav"));
	// precache_sound("items/protect2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54004, "items/protect2.wav"));
	// precache_sound("items/protect3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53769, "items/protect3.wav"));
	// precache_sound("items/damage.wav");
	QBUILTIN(qb::precache_sound, QSTR(54016, "items/damage.wav"));
	// precache_sound("items/damage2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54017, "items/damage2.wav"));
	// precache_sound("items/damage3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53834, "items/damage3.wav"));
	// precache_sound("belt/pickup.wav");
	QBUILTIN(qb::precache_sound, QSTR(62441, "belt/pickup.wav"));
	// precache_sound("belt/use.wav");
	QBUILTIN(qb::precache_sound, QSTR(56576, "belt/use.wav"));
	// precache_sound("belt/fadeout.wav");
	QBUILTIN(qb::precache_sound, QSTR(56588, "belt/fadeout.wav"));
	// precache_sound("shield/pickup.wav");
	QBUILTIN(qb::precache_sound, QSTR(62440, "shield/pickup.wav"));
	// precache_sound("shield/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(61182, "shield/hit.wav"));
	// precache_sound("shield/fadeout.wav");
	QBUILTIN(qb::precache_sound, QSTR(56585, "shield/fadeout.wav"));
	// random_pick_type();
	qc::random_pick_type();
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}

// rogue_random.qc:120
void random_regen ()
{
	QCPP_ENTERF(7996, 1);
	// random_pick_type();
	QCPP_CALL(389260, 0, qct::random_pick_type);
	// SUB_regen();
	QCPP_CALL(389261, 0, qct::SUB_regen);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void random_pick_type ()
{
	float *const qg = qcvm->globals;
	qc::random_pick_type ();
	QCPP_DONEG();
}
void item_random_powerup ()
{
	float *const qg = qcvm->globals;
	qc::item_random_powerup ();
	QCPP_DONEG();
}
void random_regen ()
{
	float *const qg = qcvm->globals;
	qc::random_regen ();
	QCPP_DONEG();
}
} // namespace qct
