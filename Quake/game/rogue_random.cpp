// rogue_random.cpp -- the game code of QuakeC's rogue_random.qc, as C++ (converted at the source switch, 2026-11-29:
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
	QSETI(G->self, fld::touch, 389075, G->powerup_touch);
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
		QSETI(G->self, fld::th_die, 389090, pickup);
		// else
		// self.handtouch = pickup;
	}
	else
	{
		QSETI(G->self, fld::handtouch, 389093, pickup);
		// if(randItem < 0.2)
	}
	if (randItem < 0.200000003f)
	{
		// self.noise = "shield/pickup.wav";
		QSETI(G->self, fld::noise, 389097, QSTR(62433, "shield/pickup.wav"));
		// setmodel(self, "progs/shield.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53432, "progs/shield.mdl"));
		// self.netname = "Power Shield";
		QSETI(G->self, fld::netname, 389102, QSTR(62431, "Power Shield"));
		// self.vr_itemId = IID_SHIELD;
		QSETF(G->self, fld::vr_itemId, 389104, G->IID_SHIELD_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(randItem < 0.4)
	if (randItem < 0.400000006f)
	{
		// self.noise = "belt/pickup.wav";
		QSETI(G->self, fld::noise, 389109, QSTR(62434, "belt/pickup.wav"));
		// setmodel(self, "progs/beltup.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53437, "progs/beltup.mdl"));
		// self.netname = "Anti-Grav Belt";
		QSETI(G->self, fld::netname, 389114, QSTR(62432, "Anti-Grav Belt"));
		// self.vr_itemId = IID_ANTIGRAV;
		QSETF(G->self, fld::vr_itemId, 389116, G->IID_ANTIGRAV_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(randItem < 0.6)
	if (randItem < 0.600000024f)
	{
		// self.noise = "items/protect.wav";
		QSETI(G->self, fld::noise, 389121, QSTR(53996, "items/protect.wav"));
		// setmodel(self, "progs/invulner.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53995, "progs/invulner.mdl"));
		// self.classname = "item_artifact_invulnerability";
		QSETI(G->self, fld::classname, 389126, QSTR(53990, "item_artifact_invulnerability"));
		// self.netname = "Pentagram of Protection";
		QSETI(G->self, fld::netname, 389128, QSTR(53998, "Pentagram of Protection"));
		// self.vr_itemId = IID_INVULNERABILITY;
		QSETF(G->self, fld::vr_itemId, 389130, G->FL_CLIENT_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(randItem < 0.8)
	if (randItem < 0.800000012f)
	{
		// self.noise = "items/inv1.wav";
		QSETI(G->self, fld::noise, 389135, QSTR(54004, "items/inv1.wav"));
		// setmodel(self, "progs/invisibl.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(54003, "progs/invisibl.mdl"));
		// self.classname = "item_artifact_invisibility";
		QSETI(G->self, fld::classname, 389140, QSTR(53991, "item_artifact_invisibility"));
		// self.netname = "Ring of Shadows";
		QSETI(G->self, fld::netname, 389142, QSTR(54007, "Ring of Shadows"));
		// self.vr_itemId = IID_INVISIBILITY;
		QSETF(G->self, fld::vr_itemId, 389144, G->AID_PLASMA_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.noise = "items/damage.wav";
	QSETI(G->self, fld::noise, 389147, QSTR(54009, "items/damage.wav"));
	// setmodel(self, "progs/quaddama.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54008, "progs/quaddama.mdl"));
	// self.classname = "item_artifact_super_damage";
	QSETI(G->self, fld::classname, 389152, QSTR(53994, "item_artifact_super_damage"));
	// self.netname = "Quad Damage";
	QSETI(G->self, fld::netname, 389154, QSTR(54011, "Quad Damage"));
	// self.vr_itemId = IID_QUAD;
	QSETF(G->self, fld::vr_itemId, 389156, G->MOVETYPE_BOUNCE_);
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
	t0 = qc::VR_Has4(QSTR(53437, "progs/beltup.mdl"), QSTR(53433, "progs/p_shield.mdl"), QSTR(53432, "progs/shield.mdl"), QSTR(53440, "sound/belt/fadeout.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53439, "sound/belt/pickup.wav"), QSTR(53438, "sound/belt/use.wav"), QSTR(62628, "sound/items/damage.wav"), QSTR(62629, "sound/items/damage2.wav"));
	}
	t0 = ((t0 && F(OFS_RETURN)) && qc::VR_Has4(QSTR(62630, "sound/items/damage3.wav"), QSTR(62631, "sound/items/inv1.wav"), QSTR(62632, "sound/items/inv2.wav"), QSTR(62633, "sound/items/inv3.wav"))) && qc::VR_Has4(QSTR(62634, "sound/items/protect.wav"), QSTR(62635, "sound/items/protect2.wav"), QSTR(62636, "sound/items/protect3.wav"), QSTR(53436, "sound/shield/fadeout.wav"));
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53434, "sound/shield/hit.wav"), QSTR(53435, "sound/shield/pickup.wav"), QSTR(53418, ""), QSTR(53418, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62298, "Rogue"));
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
	QBUILTIN(qb::precache_model, QSTR(53432, "progs/shield.mdl"));
	// precache_model("progs/p_shield.mdl");
	QBUILTIN(qb::precache_model, QSTR(53433, "progs/p_shield.mdl"));
	// precache_model("progs/beltup.mdl");
	QBUILTIN(qb::precache_model, QSTR(53437, "progs/beltup.mdl"));
	// precache_model("progs/invulner.mdl");
	QBUILTIN(qb::precache_model, QSTR(53995, "progs/invulner.mdl"));
	// precache_model("progs/invisibl.mdl");
	QBUILTIN(qb::precache_model, QSTR(54003, "progs/invisibl.mdl"));
	// precache_model("progs/quaddama.mdl");
	QBUILTIN(qb::precache_model, QSTR(54008, "progs/quaddama.mdl"));
	// precache_sound("items/inv1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54004, "items/inv1.wav"));
	// precache_sound("items/inv2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54005, "items/inv2.wav"));
	// precache_sound("items/inv3.wav");
	QBUILTIN(qb::precache_sound, QSTR(54006, "items/inv3.wav"));
	// precache_sound("items/protect.wav");
	QBUILTIN(qb::precache_sound, QSTR(53996, "items/protect.wav"));
	// precache_sound("items/protect2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53997, "items/protect2.wav"));
	// precache_sound("items/protect3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53762, "items/protect3.wav"));
	// precache_sound("items/damage.wav");
	QBUILTIN(qb::precache_sound, QSTR(54009, "items/damage.wav"));
	// precache_sound("items/damage2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54010, "items/damage2.wav"));
	// precache_sound("items/damage3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53827, "items/damage3.wav"));
	// precache_sound("belt/pickup.wav");
	QBUILTIN(qb::precache_sound, QSTR(62434, "belt/pickup.wav"));
	// precache_sound("belt/use.wav");
	QBUILTIN(qb::precache_sound, QSTR(56569, "belt/use.wav"));
	// precache_sound("belt/fadeout.wav");
	QBUILTIN(qb::precache_sound, QSTR(56581, "belt/fadeout.wav"));
	// precache_sound("shield/pickup.wav");
	QBUILTIN(qb::precache_sound, QSTR(62433, "shield/pickup.wav"));
	// precache_sound("shield/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(61175, "shield/hit.wav"));
	// precache_sound("shield/fadeout.wav");
	QBUILTIN(qb::precache_sound, QSTR(56578, "shield/fadeout.wav"));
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
	QCPP_CALL(389251, 0, qct::random_pick_type);
	// SUB_regen();
	QCPP_CALL(389252, 0, qct::SUB_regen);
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
