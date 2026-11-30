// cu_item_health_armor.cpp -- the game code of QuakeC's copper/cu_item_health_armor.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_health_armor.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_health_touch = 21982;
constexpr int cu_item_health_go = 21983;
constexpr int cu_item_health = 21984;
constexpr int cu_armor_set_type = 21985;
constexpr int cu_armor_give = 21986;
constexpr int cu_armor_touch = 21987;
constexpr int cu_StartArmor = 21988;
constexpr int cu_item_armor1 = 21989;
constexpr int cu_item_armor2 = 21990;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_item_health_armor.qc:18
void cu_health_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_health_touch, 1);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	int cu_pl;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		return;
	}
	// if (!cu_T_Heal(other, self.healamount, (self.spawnflags & cu_ITEM_HEALTH_MEGA)))
	t0 = qc::cu_T_Heal(G->other.ofs (), self->healamount, (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_));
	if (!QI(t0))
	{
		// return;
		return;
	}
	// if (coop == 1 && self.spawnflags & cu_ITEM_HEALTH_MEGA)
	t0 = G->coop == 1.0f;
	if (QI(t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	}
	if (t0 && t1)
	{
		// cu_pl = cu_get_next_client(other);
		cu_pl = qc::cu_get_next_client(G->other.ofs ());
		// while (cu_pl != other)
		for (;;)
		{
			frame.loop (2);
			if (!(cu_pl != G->other.ofs ())) break;
			// if (cu_T_Heal(cu_pl, 100, cu_FALSE))
			t0 = qc::cu_T_Heal(cu_pl, 100.0f, G->cVR_OffHand) != 0.0f;
			if (QI(t0))
			{
				// sprint(cu_pl, "You were restored by ");
				qc::sprint(cu_pl, QSTR(75727, "You were restored by "));
				// sprint(cu_pl, other.netname);
				qc::sprint(cu_pl, QI(E(G->other)->netname.bits ()));
				// sprint(cu_pl, "'s Megahealth\n");
				qc::sprint(cu_pl, QSTR(75728, "'s Megahealth\n"));
				// sound(cu_pl, cu_CHAN_ITEM, self.noise, 1, cu_ATTN_NORM);
				qc::sound(cu_pl, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
			}
			// cu_pl = cu_get_next_client(cu_pl);
			cu_pl = qc::cu_get_next_client(cu_pl);
		}
		// }
	}
	// sound(other, cu_CHAN_ITEM, self.noise, 1, cu_ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// cu_ItemTouched();
	qc::cu_ItemTouched();
	// }
}

// copper/cu_item_health_armor.qc:55
void cu_item_health_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_health_go, 8);
	const Ent self = game::self ();
	// self.touch = cu_health_touch;
	self.set (&qfields::touch, G->cu_health_touch);
	// self.cu_type = "health";
	self.set (&qfields::cu_type, game::Str (QSTR(58767, "health")));
	// if (self.spawnflags & cu_ITEM_HEALTH_ROTTEN)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setmodel(self, "progs/m_h15.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75729, "progs/m_h15.mdl"));
		// self.noise = "items/r_item1.wav";
		self.set (&qfields::noise, game::Str (QSTR(53884, "items/r_item1.wav")));
		// self.healamount = 15;
		self.set (&qfields::healamount, 15.0f);
		// else if (self.spawnflags & cu_ITEM_HEALTH_MEGA)
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setmodel(self, "progs/m_h100.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75730, "progs/m_h100.mdl"));
		// self.noise = "items/r_item2.wav";
		self.set (&qfields::noise, game::Str (QSTR(53889, "items/r_item2.wav")));
		// self.healamount = 100;
		self.set (&qfields::healamount, 100.0f);
		// else
		// setmodel(self, "progs/m_h25.mdl");
	}
	else
	{
		QBUILTIN(qb::setmodel, G->self, QSTR(75731, "progs/m_h25.mdl"));
		// self.noise = "items/health1.wav";
		self.set (&qfields::noise, game::Str (QSTR(53894, "items/health1.wav")));
		// self.healamount = 25;
		self.set (&qfields::healamount, 25.0f);
		// setsize (self, '0 0 0', '32 32 56');
	}
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 56.0f));
	// if (deathmatch == 1 || deathmatch == 3)
	if ((G->deathmatch == 1.0f) || (G->deathmatch == 3.0f))
	{
		// if (self.spawnflags & cu_ITEM_HEALTH_MEGA)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.wait = 40;
			self.set (&qfields::wait, 40.0f);
			// else
			// self.wait = 20;
		}
		else
		{
			self.set (&qfields::wait, 20.0f);
			// cu_StartItem ();
		}
	}
	qc::cu_StartItem();
	// }
}

/*cu:QUAKED item_health (0 .5 .5) (0 0 0) (32 32 24) SMALL MEGA SUSPENDED 
Health box. Normally gives 25 points.

Flags:
"mega" will add 100 health, then rot you down to your maximum health limit, one point per second
"small" gives 15 points

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_health_armor.qc:129
void cu_item_health ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_health, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.spawnflags & cu_ITEM_HEALTH_MEGA)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// cu_precache_model_safe("progs/m_h100.mdl");
		qc::cu_precache_model_safe(QSTR(75730, "progs/m_h100.mdl"));
		// cu_precache_sound_safe("items/r_item2.wav");
		qc::cu_precache_sound_safe(QSTR(53889, "items/r_item2.wav"));
		// else if (self.spawnflags & cu_ITEM_HEALTH_ROTTEN)
	}
	else if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_precache_model_safe("progs/m_h15.mdl");
		qc::cu_precache_model_safe(QSTR(75729, "progs/m_h15.mdl"));
		// cu_precache_sound_safe("items/r_item1.wav");
		qc::cu_precache_sound_safe(QSTR(53884, "items/r_item1.wav"));
		// else
		// cu_precache_model_safe("progs/m_h25.mdl");
	}
	else
	{
		qc::cu_precache_model_safe(QSTR(75731, "progs/m_h25.mdl"));
		// cu_precache_sound_safe("items/health1.wav");
		qc::cu_precache_sound_safe(QSTR(53894, "items/health1.wav"));
		// cu_item_health_go();
	}
	qc::cu_item_health_go();
	// }
}

// copper/cu_item_health_armor.qc:175
void cu_armor_set_type (int cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_armor_set_type, 3);
	// if (cu_e.classname != "player")
	if (QI(QCPP_SNE(E(cu_e)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// cu_e.items = cu_not(cu_e.items, (cu_IT_ARMOR1 | cu_IT_ARMOR2 | cu_IT_ARMOR3));
	F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, 57344.0f);
	Ent (cu_e).set (&qfields::items, F(OFS_RETURN));
	// if (!cu_e.armorvalue)
	if (!QI(E(cu_e)->armorvalue))
	{
		// cu_e.armortype = 0.0;
		Ent (cu_e).set (&qfields::armortype, 0.0f);
		// return;
		return;
	}
	// if (cu_e.armortype < cu_ARMORTYPE_YELLOW)
	if (E(cu_e)->armortype < G->cVR_Forcegrab_AfterFoe)
	{
		// cu_e.items |= cu_IT_ARMOR1;
		Ent (cu_e).set (&qfields::items, (float)((int)E(cu_e)->items | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
		// else if (cu_e.armortype < cu_ARMORTYPE_RED)
	}
	else if (E(cu_e)->armortype < G->VR_SLAP_RADIAL_)
	{
		// cu_e.items |= cu_IT_ARMOR2;
		Ent (cu_e).set (&qfields::items, (float)((int)E(cu_e)->items | (int)G->QVR_VRBITS0_HANDSTRACKED_));
		// else
		// cu_e.items |= cu_IT_ARMOR3;
	}
	else
	{
		Ent (cu_e).set (&qfields::items, (float)((int)E(cu_e)->items | (int)G->FL_FORCEGRABBABLE_));
		// cu_e.armorvalue = cu_min(cu_e.armorvalue, 500);
	}
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->armorvalue, 500.0f);
	Ent (cu_e).set (&qfields::armorvalue, F(OFS_RETURN));
	// }
}

// copper/cu_item_health_armor.qc:203
float cu_armor_give (int cu_e, float cu_amt, float cu_absorb, float cu_replace)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_armor_give, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_amt)
	if (!QI(cu_amt))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_replace)
	if (cu_replace != 0.0f)
	{
		// if (cu_absorb < cu_e.armortype)
		if (cu_absorb < E(cu_e)->armortype)
		{
			// if (cu_absorb == cu_ARMORTYPE_GREEN && cu_e.armortype == cu_ARMORTYPE_RED && cu_e.armorvalue > 40)
			t0 = cu_absorb == G->VR_BLADE_FROM_CLUB_;
			if (QI(t0))
			{
				t1 = E(cu_e)->armortype == G->VR_SLAP_RADIAL_;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(cu_e)->armorvalue > 40.0f;
			}
			if (t0 && t1)
			{
				// return cu_FALSE;
				return 0.0f;
			}
			// if (cu_absorb == cu_ARMORTYPE_GREEN && cu_e.armortype == cu_ARMORTYPE_YELLOW && cu_e.armorvalue > 60)
			t0 = cu_absorb == G->VR_BLADE_FROM_CLUB_;
			if (QI(t0))
			{
				t1 = E(cu_e)->armortype == G->cVR_Forcegrab_AfterFoe;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(cu_e)->armorvalue > 60.0f;
			}
			if (t0 && t1)
			{
				// return cu_FALSE;
				return 0.0f;
			}
			// if (cu_absorb == cu_ARMORTYPE_YELLOW && cu_e.armortype == cu_ARMORTYPE_RED && cu_e.armorvalue > 100)
			t0 = cu_absorb == G->cVR_Forcegrab_AfterFoe;
			if (QI(t0))
			{
				t1 = E(cu_e)->armortype == G->VR_SLAP_RADIAL_;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(cu_e)->armorvalue > 100.0f;
			}
			if (!(t0 && t1)) goto s789657;
			// return cu_FALSE;
			return 0.0f;
		}
		// else if (cu_absorb == cu_e.armortype)
		if (cu_absorb == E(cu_e)->armortype)
		{
			// if (cu_amt <= cu_e.armorvalue)
			if (!(cu_amt <= E(cu_e)->armorvalue)) goto s789657;
			// return cu_FALSE;
			return 0.0f;
		}
		// if (cu_amt < cu_e.armorvalue)
		if (cu_amt < E(cu_e)->armorvalue)
		{
			// if (cu_absorb == cu_ARMORTYPE_RED && cu_e.armortype == cu_ARMORTYPE_GREEN)
			t0 = cu_absorb == G->VR_SLAP_RADIAL_;
			if (QI(t0))
			{
				t1 = E(cu_e)->armortype == G->VR_BLADE_FROM_CLUB_;
			}
			if (t0 && t1)
			{
				// cu_amt = floor((cu_amt * 3 + cu_e.armorvalue) / 4); // keep 1/4 of the excess
				cu_amt = qbi::floor(((cu_amt * 3.0f) + E(cu_e)->armorvalue) / 4.0f);
				// else
				// cu_amt = floor((cu_amt + cu_e.armorvalue) / 2);  // keep 1/2 if it
			}
			else
			{
				cu_amt = qbi::floor((cu_amt + E(cu_e)->armorvalue) / 2.0f);
				// cu_e.armorvalue = cu_amt;
			}
		}
s789657:
		Ent (cu_e).set (&qfields::armorvalue, cu_amt);
		// cu_e.armortype = cu_absorb;
		Ent (cu_e).set (&qfields::armortype, cu_absorb);
		// else
		// if (cu_absorb > cu_e.armortype)
	}
	else
	{
		if (cu_absorb > E(cu_e)->armortype)
		{
			// cu_e.armortype = cu_absorb;
			Ent (cu_e).set (&qfields::armortype, cu_absorb);
			// else if (cu_e.armortype == 0)
		}
		else if (E(cu_e)->armortype == 0.0f)
		{
			// cu_e.armortype = cu_ARMORTYPE_GREEN;
			Ent (cu_e).set (&qfields::armortype, G->VR_BLADE_FROM_CLUB_);
		}
		// cu_e.armorvalue += cu_amt;
		Ent (cu_e).set (&qfields::armorvalue, E(cu_e)->armorvalue + cu_amt);
		// cu_armor_set_type(cu_e);
	}
	qc::cu_armor_set_type(cu_e);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_item_health_armor.qc:266
void cu_armor_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_armor_touch, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		return;
	}
	// if (!cu_armor_give(other, self.armorvalue, self.armortype, cu_TRUE))
	t0 = qc::cu_armor_give(G->other.ofs (), self->armorvalue, self->armortype, G->TRUE_);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// sound(other, cu_CHAN_ITEM, "items/armor1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53900, "items/armor1.wav"), 1.0f, G->TRUE_);
	// sprint(other, "You got armor\n");
	qc::sprint(G->other.ofs (), QSTR(53899, "You got armor\n"));
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// cu_ItemTouched();
	qc::cu_ItemTouched();
	// }
}

// copper/cu_item_health_armor.qc:287
void cu_StartArmor (float cu_skn, float cu_amt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_StartArmor, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.skin = cu_skn;
	self.set (&qfields::skin, cu_skn);
	// self.armorvalue = cu_amt;
	self.set (&qfields::armorvalue, cu_amt);
	// if (cu_skn == 2)
	if (cu_skn == 2.0f)
	{
		// self.armortype = cu_ARMORTYPE_RED;
		self.set (&qfields::armortype, G->VR_SLAP_RADIAL_);
		// else if (cu_skn == 1)
	}
	else if (cu_skn == 1.0f)
	{
		// self.armortype = cu_ARMORTYPE_YELLOW;
		self.set (&qfields::armortype, G->cVR_Forcegrab_AfterFoe);
		// else
		// self.armortype = cu_ARMORTYPE_GREEN;
	}
	else
	{
		self.set (&qfields::armortype, G->VR_BLADE_FROM_CLUB_);
		// self.touch = cu_armor_touch;
	}
	self.set (&qfields::touch, G->cu_armor_touch);
	// self.cu_type = "armor";
	self.set (&qfields::cu_type, game::Str (QSTR(75732, "armor")));
	// cu_precache_model_safe ("progs/armor.mdl");
	qc::cu_precache_model_safe(QSTR(53922, "progs/armor.mdl"));
	// setmodel (self, "progs/armor.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53922, "progs/armor.mdl"));
	// if (deathmatch == 1 || deathmatch == 3)
	if ((G->deathmatch == 1.0f) || (G->deathmatch == 3.0f))
	{
		// self.wait = 20;
		self.set (&qfields::wait, 20.0f);
	}
	// setsize (self, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
}

/*cu:QUAKED item_armor1 (0 .5 .5) (-16 -16 0) (16 16 32) ? ? SUSPENDED
Green armor, gives 100 points.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_health_armor.qc:325
void cu_item_armor1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_armor1, 3);
	// void() cu_item_armor1 = { cu_StartArmor(0,100); }
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 100.0f;
	QCPP_CALL(789749, 2, qct::cu_StartArmor);
}

/*cu:QUAKED item_armor2 (0 .5 .5) (-16 -16 0) (16 16 32) ? ? SUSPENDED
Yellow armor, gives 150 points.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_health_armor.qc:340
void cu_item_armor2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_armor2, 3);
	// void() cu_item_armor2 = { cu_StartArmor(1,150); }
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 150.0f;
	QCPP_CALL(789753, 2, qct::cu_StartArmor);
}

/*cu:QUAKED item_armorInv (0 .5 .5) (-16 -16 0) (16 16 32) ? ? SUSPENDED
Red armor, gives 200 armor points.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_health_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_health_touch ();
	QCPP_DONEG();
}
void cu_item_health_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_health_go ();
	QCPP_DONEG();
}
void cu_item_health ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_health ();
	QCPP_DONEG();
}
void cu_armor_set_type ()
{
	float *const qg = qcvm->globals;
	qc::cu_armor_set_type (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_armor_give ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_armor_give (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void cu_armor_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_armor_touch ();
	QCPP_DONEG();
}
void cu_StartArmor ()
{
	float *const qg = qcvm->globals;
	qc::cu_StartArmor (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_item_armor1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_armor1 ();
	QCPP_DONEG();
}
void cu_item_armor2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_armor2 ();
	QCPP_DONEG();
}
} // namespace qct
