// rogue_newitems.cpp -- the game code of QuakeC's rogue_newitems.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int mdl = 496;
constexpr int solid = 9;
constexpr int model = 29;
constexpr int shield_time = 2792;
constexpr int shield_finished = 2790;
constexpr int antigrav_time = 2793;
constexpr int antigrav_finished = 2791;
constexpr int gravity = 2784;
constexpr int handtouch = 120;
constexpr int noise = 101;
constexpr int netname = 74;
constexpr int vr_itemId = 119;
} // namespace fld
namespace qb
{
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// rogue_newitems.qc:6
void newitems_touch ()
{
	QCPP_ENTERF(7929, 3);
	int t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53476, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.classname == "item_sphere")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(62430, "item_sphere")))
	{
		// if(VR_ItemUtil_EntHasItem(other, IID_V_SPHERE))
		t0 = QI(qc::VR_ItemUtil_EntHasItem(G->other, G->IID_V_SPHERE_) != 0.0f);
		if (t0)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// item_taken = TRUE; // (itemTouch fires its targets: Rogue's own call here fired them a second time)
	}
	G->item_taken = G->TRUE_;
	// sprint(other, "You got the ");
	qc::sprint(G->other, QSTR(53923, "You got the "));
	// sprint(other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint(other,"\n");
	qc::sprint(G->other, QSTR(53503, "\n"));
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// if(self.classname == "item_random_powerup")
		if (QCPP_SEQ(E(G->self)->classname, QSTR(53989, "item_random_powerup")))
		{
			// self.nextthink = time + 60;
			QSETF(G->self, fld::nextthink, 387222, G->time + 60.0f);
			// self.think = random_regen;
			QSETI(G->self, fld::think, 387224, G->random_regen);
			// else if(self.classname == "item_sphere")
		}
		else if (QCPP_SEQ(E(G->self)->classname, QSTR(62430, "item_sphere")))
		{
			// self.mdl = self.model;
			QSETI(G->self, fld::mdl, 387231, E(G->self)->model);
			// self.nextthink = time + 60*3;
			QSETF(G->self, fld::nextthink, 387234, G->time + 180.0f);
			// self.think = SUB_regen;
			QSETI(G->self, fld::think, 387236, G->SUB_regen);
			// else
			// self.mdl = self.model;
		}
		else
		{
			QSETI(G->self, fld::mdl, 387240, E(G->self)->model);
			// self.nextthink = time + 60;
			QSETF(G->self, fld::nextthink, 387243, G->time + 60.0f);
			// self.think = SUB_regen;
			QSETI(G->self, fld::think, 387245, G->SUB_regen);
			// sound(other, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		}
	}
	qc::sound(G->other, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53890, "bf\n"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 387256, 0.0f);
	// if(self.classname != "item_sphere")
	if (QI(QCPP_SNE(E(G->self)->classname, QSTR(62430, "item_sphere"))))
	{
		// VR_ItemUtil_EntAddItem(other, self.vr_itemId);
		qc::VR_ItemUtil_EntAddItem(G->other, E(G->self)->vr_itemId);
	}
	// self.model = string_null;
	QSETI(G->self, fld::model, 387264, G->string_null);
	// if(self.netname == "Power Shield")
	if (QCPP_SEQ(E(G->self)->netname, QSTR(62431, "Power Shield")))
	{
		// other.shield_time = 1;
		QSETF(G->other, fld::shield_time, 387269, 1.0f);
		// other.shield_finished = time + 30;
		QSETF(G->other, fld::shield_finished, 387272, G->time + 30.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.netname == "Anti-Grav Belt")
	if (QCPP_SEQ(E(G->self)->netname, QSTR(62432, "Anti-Grav Belt")))
	{
		// other.antigrav_time = 1;
		QSETF(G->other, fld::antigrav_time, 387278, 1.0f);
		// other.antigrav_finished = time + 45;
		QSETF(G->other, fld::antigrav_finished, 387281, G->time + 45.0f);
		// other.gravity = 0.25;
		QSETF(G->other, fld::gravity, 387283, 0.25f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "item_sphere")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(62430, "item_sphere")))
	{
		// VR_ItemUtil_EntAddItem(other, IID_V_SPHERE);
		qc::VR_ItemUtil_EntAddItem(G->other, G->IID_V_SPHERE_);
		// sphere_spawn();
		qc::sphere_spawn();
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_powerup_shield (0 .5 .8) (-16 -16 -24) (16 16 32)
The shield upgrade
*/
// rogue_newitems.qc:83
void item_powerup_shield ()
{
	QCPP_ENTERF(7930, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/p_shield.mdl", "progs/shield.mdl", "sound/shield/fadeout.wav", "sound/shield/hit.wav") && VR_Has4("sound/shield/pickup.w
	t0 = qc::VR_Has4(QSTR(53433, "progs/p_shield.mdl"), QSTR(53432, "progs/shield.mdl"), QSTR(53436, "sound/shield/fadeout.wav"), QSTR(53434, "sound/shield/hit.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53435, "sound/shield/pickup.wav"), QSTR(53418, ""), QSTR(53418, ""), QSTR(53418, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62298, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.handtouch = newitems_touch;
	QSETI(G->self, fld::handtouch, 387313, G->newitems_touch);
	// precache_model("progs/shield.mdl");
	QBUILTIN(qb::precache_model, QSTR(53432, "progs/shield.mdl"));
	// precache_model("progs/p_shield.mdl");
	QBUILTIN(qb::precache_model, QSTR(53433, "progs/p_shield.mdl"));
	// precache_sound("shield/pickup.wav");
	QBUILTIN(qb::precache_sound, QSTR(62433, "shield/pickup.wav"));
	// precache_sound("shield/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(61175, "shield/hit.wav"));
	// precache_sound("shield/fadeout.wav");
	QBUILTIN(qb::precache_sound, QSTR(56578, "shield/fadeout.wav"));
	// self.noise = "shield/pickup.wav";
	QSETI(G->self, fld::noise, 387325, QSTR(62433, "shield/pickup.wav"));
	// setmodel(self, "progs/shield.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53432, "progs/shield.mdl"));
	// self.netname = "Power Shield";
	QSETI(G->self, fld::netname, 387330, QSTR(62431, "Power Shield"));
	// self.vr_itemId = IID_SHIELD;
	QSETF(G->self, fld::vr_itemId, 387332, G->IID_SHIELD_);
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_powerup_belt (0 .5 .8) (-16 -16 -24) (16 16 32)
The anti-grav belt
*/
// rogue_newitems.qc:105
void item_powerup_belt ()
{
	QCPP_ENTERF(7931, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/beltup.mdl", "sound/belt/fadeout.wav", "sound/belt/pickup.wav", "sound/belt/use.wav"), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53437, "progs/beltup.mdl"), QSTR(53440, "sound/belt/fadeout.wav"), QSTR(53439, "sound/belt/pickup.wav"), QSTR(53438, "sound/belt/use.wav")), QSTR(62298, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.handtouch = newitems_touch;
	QSETI(G->self, fld::handtouch, 387351, G->newitems_touch);
	// precache_model("progs/beltup.mdl");
	QBUILTIN(qb::precache_model, QSTR(53437, "progs/beltup.mdl"));
	// precache_sound("belt/pickup.wav");
	QBUILTIN(qb::precache_sound, QSTR(62434, "belt/pickup.wav"));
	// precache_sound("belt/use.wav");
	QBUILTIN(qb::precache_sound, QSTR(56569, "belt/use.wav"));
	// precache_sound("belt/fadeout.wav");
	QBUILTIN(qb::precache_sound, QSTR(56581, "belt/fadeout.wav"));
	// self.noise = "belt/pickup.wav";
	QSETI(G->self, fld::noise, 387361, QSTR(62434, "belt/pickup.wav"));
	// setmodel(self, "progs/beltup.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53437, "progs/beltup.mdl"));
	// self.netname = "Anti-Grav Belt";
	QSETI(G->self, fld::netname, 387366, QSTR(62432, "Anti-Grav Belt"));
	// self.vr_itemId = IID_ANTIGRAV;
	QSETF(G->self, fld::vr_itemId, 387368, G->IID_ANTIGRAV_);
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void newitems_touch ()
{
	float *const qg = qcvm->globals;
	qc::newitems_touch ();
	QCPP_DONEG();
}
void item_powerup_shield ()
{
	float *const qg = qcvm->globals;
	qc::item_powerup_shield ();
	QCPP_DONEG();
}
void item_powerup_belt ()
{
	float *const qg = qcvm->globals;
	qc::item_powerup_belt ();
	QCPP_DONEG();
}
} // namespace qct
