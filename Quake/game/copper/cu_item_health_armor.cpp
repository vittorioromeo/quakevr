// cu_item_health_armor.cpp -- the game code of QuakeC's copper/cu_item_health_armor.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm armor {75732}; // "armor"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm health {58767}; // "health"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm items_health1_wav {53894}; // "items/health1.wav"
constexpr game::StrImm items_r_item1_wav {53884}; // "items/r_item1.wav"
constexpr game::StrImm items_r_item2_wav {53889}; // "items/r_item2.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_armor_mdl {53922}; // "progs/armor.mdl"
constexpr game::StrImm progs_m_h100_mdl {75730}; // "progs/m_h100.mdl"
constexpr game::StrImm progs_m_h15_mdl {75729}; // "progs/m_h15.mdl"
constexpr game::StrImm progs_m_h25_mdl {75731}; // "progs/m_h25.mdl"
constexpr game::StrImm s_megahealth_nl {75728}; // "'s Megahealth\n"
constexpr game::StrImm you_got_armor_nl {53899}; // "You got armor\n"
constexpr game::StrImm you_were_restored_by {75727}; // "You were restored by "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_health_armor.qc:18
void cu_health_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_health_touch);
	const Ent self = game::self ();
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	int cu_pl;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// if (!cu_T_Heal(other, self.healamount, (self.spawnflags & cu_ITEM_HEALTH_MEGA)))
	t0 = qc::cu_T_Heal (G->other, self->healamount, (float)((int)self->spawnflags & (int)qk::cu_ITEM_HEALTH_MEGA));
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if (coop == 1 && self.spawnflags & cu_ITEM_HEALTH_MEGA)
	t0 = G->coop == 1.0f;
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::cu_ITEM_HEALTH_MEGA);
	}
	if (t0 && t1)
	{
		// cu_pl = cu_get_next_client(other);
		cu_pl = qc::cu_get_next_client (G->other).ofs ();
		// while (cu_pl != other)
		for (;;)
		{
			frame.loop ();
			if (!(cu_pl != G->other.ofs ()))
				break;
			// if (cu_T_Heal(cu_pl, 100, cu_FALSE))
			t0 = qc::cu_T_Heal (Ent (cu_pl), 100.0f, 0.0f) != 0.0f;
			if (QI (t0))
			{
				// sprint(cu_pl, "You were restored by ");
				qc::sprint (Ent (cu_pl), qstr::you_were_restored_by);
				// sprint(cu_pl, other.netname);
				qc::sprint (Ent (cu_pl), game::Str (QI (E (G->other)->netname.bits ())));
				// sprint(cu_pl, "'s Megahealth\n");
				qc::sprint (Ent (cu_pl), qstr::s_megahealth_nl);
				// sound(cu_pl, cu_CHAN_ITEM, self.noise, 1, cu_ATTN_NORM);
				qc::sound (Ent (cu_pl), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->noise, 1.0f, qk::ATTN_NORM);
			}
			// cu_pl = cu_get_next_client(cu_pl);
			cu_pl = qc::cu_get_next_client (Ent (cu_pl)).ofs ();
		}
		// }
	}
	// sound(other, cu_CHAN_ITEM, self.noise, 1, cu_ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->noise, 1.0f, qk::ATTN_NORM);
	// cu_ItemTouched();
	qc::cu_ItemTouched ();
	// }
}

// copper/cu_item_health_armor.qc:55
void cu_item_health_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_health_go);
	// self.touch = cu_health_touch;
	self.set (&qfields::touch, G->cu_health_touch);
	// self.cu_type = "health";
	self.set (&qfields::cu_type, qstr::health);
	// if (self.spawnflags & cu_ITEM_HEALTH_ROTTEN)
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_HEALTH_ROTTEN) != 0.0f)
	{
		// setmodel(self, "progs/m_h15.mdl");
		bi::setmodel (self, qstr::progs_m_h15_mdl);
		// self.noise = "items/r_item1.wav";
		self.set (&qfields::noise, qstr::items_r_item1_wav);
		// self.healamount = 15;
		self.set (&qfields::healamount, 15.0f);
		// else if (self.spawnflags & cu_ITEM_HEALTH_MEGA)
	}
	else if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_HEALTH_MEGA) != 0.0f)
	{
		// setmodel(self, "progs/m_h100.mdl");
		bi::setmodel (self, qstr::progs_m_h100_mdl);
		// self.noise = "items/r_item2.wav";
		self.set (&qfields::noise, qstr::items_r_item2_wav);
		// self.healamount = 100;
		self.set (&qfields::healamount, 100.0f);
		// else
		// setmodel(self, "progs/m_h25.mdl");
	}
	else
	{
		bi::setmodel (self, qstr::progs_m_h25_mdl);
		// self.noise = "items/health1.wav";
		self.set (&qfields::noise, qstr::items_health1_wav);
		// self.healamount = 25;
		self.set (&qfields::healamount, 25.0f);
		// setsize (self, '0 0 0', '32 32 56');
	}
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 56.0f));
	// if (deathmatch == 1 || deathmatch == 3)
	if ((G->deathmatch == 1.0f) || (G->deathmatch == 3.0f))
	{
		// if (self.spawnflags & cu_ITEM_HEALTH_MEGA)
		if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_HEALTH_MEGA) != 0.0f)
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
	qc::cu_StartItem (self);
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
void cu_item_health (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_health);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.spawnflags & cu_ITEM_HEALTH_MEGA)
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_HEALTH_MEGA) != 0.0f)
	{
		// cu_precache_model_safe("progs/m_h100.mdl");
		qc::cu_precache_model_safe (self, qstr::progs_m_h100_mdl);
		// cu_precache_sound_safe("items/r_item2.wav");
		qc::cu_precache_sound_safe (qstr::items_r_item2_wav);
		// else if (self.spawnflags & cu_ITEM_HEALTH_ROTTEN)
	}
	else if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_HEALTH_ROTTEN) != 0.0f)
	{
		// cu_precache_model_safe("progs/m_h15.mdl");
		qc::cu_precache_model_safe (self, qstr::progs_m_h15_mdl);
		// cu_precache_sound_safe("items/r_item1.wav");
		qc::cu_precache_sound_safe (qstr::items_r_item1_wav);
		// else
		// cu_precache_model_safe("progs/m_h25.mdl");
	}
	else
	{
		qc::cu_precache_model_safe (self, qstr::progs_m_h25_mdl);
		// cu_precache_sound_safe("items/health1.wav");
		qc::cu_precache_sound_safe (qstr::items_health1_wav);
		// cu_item_health_go();
	}
	qc::cu_item_health_go (self);
	// }
}

// copper/cu_item_health_armor.qc:175
void cu_armor_set_type (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_armor_set_type);
	// if (cu_e.classname != "player")
	if (QI (QCPP_SNE (E (cu_e)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// cu_e.items = cu_not(cu_e.items, (cu_IT_ARMOR1 | cu_IT_ARMOR2 | cu_IT_ARMOR3));
	cu_e.set (&qfields::items, qc::cu_not (E (cu_e)->items, 57344.0f));
	// if (!cu_e.armorvalue)
	if (!QI (E (cu_e)->armorvalue))
	{
		// cu_e.armortype = 0.0;
		cu_e.set (&qfields::armortype, 0.0f);
		// return;
		return;
	}
	// if (cu_e.armortype < cu_ARMORTYPE_YELLOW)
	if (E (cu_e)->armortype < qk::cu_ARMORTYPE_YELLOW)
	{
		// cu_e.items |= cu_IT_ARMOR1;
		cu_e.set (&qfields::items, (float)((int)E (cu_e)->items | (int)qk::IT_ARMOR1));
		// else if (cu_e.armortype < cu_ARMORTYPE_RED)
	}
	else if (E (cu_e)->armortype < qk::cu_ARMORTYPE_RED)
	{
		// cu_e.items |= cu_IT_ARMOR2;
		cu_e.set (&qfields::items, (float)((int)E (cu_e)->items | (int)qk::IT_ARMOR2));
		// else
		// cu_e.items |= cu_IT_ARMOR3;
	}
	else
	{
		cu_e.set (&qfields::items, (float)((int)E (cu_e)->items | (int)qk::IT_ARMOR3));
		// cu_e.armorvalue = cu_min(cu_e.armorvalue, 500);
	}
	cu_e.set (&qfields::armorvalue, qc::cu_min (E (cu_e)->armorvalue, 500.0f));
	// }
}

// copper/cu_item_health_armor.qc:203
float cu_armor_give (Ent cu_e, float cu_amt, float cu_absorb, float cu_replace)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_armor_give);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_amt)
	if (!QI (cu_amt))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_replace)
	if (cu_replace != 0.0f)
	{
		// if (cu_absorb < cu_e.armortype)
		if (cu_absorb < E (cu_e)->armortype)
		{
			// if (cu_absorb == cu_ARMORTYPE_GREEN && cu_e.armortype == cu_ARMORTYPE_RED && cu_e.armorvalue > 40)
			t0 = cu_absorb == qk::cu_ARMORTYPE_GREEN;
			if (QI (t0))
			{
				t1 = E (cu_e)->armortype == qk::cu_ARMORTYPE_RED;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (cu_e)->armorvalue > 40.0f;
			}
			if (t0 && t1)
			{
				// return cu_FALSE;
				return 0.0f;
			}
			// if (cu_absorb == cu_ARMORTYPE_GREEN && cu_e.armortype == cu_ARMORTYPE_YELLOW && cu_e.armorvalue > 60)
			t0 = cu_absorb == qk::cu_ARMORTYPE_GREEN;
			if (QI (t0))
			{
				t1 = E (cu_e)->armortype == qk::cu_ARMORTYPE_YELLOW;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (cu_e)->armorvalue > 60.0f;
			}
			if (t0 && t1)
			{
				// return cu_FALSE;
				return 0.0f;
			}
			// if (cu_absorb == cu_ARMORTYPE_YELLOW && cu_e.armortype == cu_ARMORTYPE_RED && cu_e.armorvalue > 100)
			t0 = cu_absorb == qk::cu_ARMORTYPE_YELLOW;
			if (QI (t0))
			{
				t1 = E (cu_e)->armortype == qk::cu_ARMORTYPE_RED;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (cu_e)->armorvalue > 100.0f;
			}
			if (!(t0 && t1))
				goto s789657;
			// return cu_FALSE;
			return 0.0f;
		}
		// else if (cu_absorb == cu_e.armortype)
		if (cu_absorb == E (cu_e)->armortype)
		{
			// if (cu_amt <= cu_e.armorvalue)
			if (!(cu_amt <= E (cu_e)->armorvalue))
				goto s789657;
			// return cu_FALSE;
			return 0.0f;
		}
		// if (cu_amt < cu_e.armorvalue)
		if (cu_amt < E (cu_e)->armorvalue)
		{
			// if (cu_absorb == cu_ARMORTYPE_RED && cu_e.armortype == cu_ARMORTYPE_GREEN)
			t0 = cu_absorb == qk::cu_ARMORTYPE_RED;
			if (QI (t0))
			{
				t1 = E (cu_e)->armortype == qk::cu_ARMORTYPE_GREEN;
			}
			if (t0 && t1)
			{
				// cu_amt = floor((cu_amt * 3 + cu_e.armorvalue) / 4); // keep 1/4 of the excess
				cu_amt = qbi::floor (((cu_amt * 3.0f) + E (cu_e)->armorvalue) / 4.0f);
				// else
				// cu_amt = floor((cu_amt + cu_e.armorvalue) / 2);  // keep 1/2 if it
			}
			else
			{
				cu_amt = qbi::floor ((cu_amt + E (cu_e)->armorvalue) / 2.0f);
				// cu_e.armorvalue = cu_amt;
			}
		}
	s789657:
		cu_e.set (&qfields::armorvalue, cu_amt);
		// cu_e.armortype = cu_absorb;
		cu_e.set (&qfields::armortype, cu_absorb);
		// else
		// if (cu_absorb > cu_e.armortype)
	}
	else
	{
		if (cu_absorb > E (cu_e)->armortype)
		{
			// cu_e.armortype = cu_absorb;
			cu_e.set (&qfields::armortype, cu_absorb);
			// else if (cu_e.armortype == 0)
		}
		else if (E (cu_e)->armortype == 0.0f)
		{
			// cu_e.armortype = cu_ARMORTYPE_GREEN;
			cu_e.set (&qfields::armortype, qk::cu_ARMORTYPE_GREEN);
		}
		// cu_e.armorvalue += cu_amt;
		cu_e.set (&qfields::armorvalue, E (cu_e)->armorvalue + cu_amt);
		// cu_armor_set_type(cu_e);
	}
	qc::cu_armor_set_type (cu_e);
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_item_health_armor.qc:266
void cu_armor_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_armor_touch);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	// if (!cu_armor_give(other, self.armorvalue, self.armortype, cu_TRUE))
	t0 = qc::cu_armor_give (G->other, self->armorvalue, self->armortype, 1.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// sound(other, cu_CHAN_ITEM, "items/armor1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_armor1_wav, 1.0f, qk::ATTN_NORM);
	// sprint(other, "You got armor\n");
	qc::sprint (G->other, qstr::you_got_armor_nl);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// cu_ItemTouched();
	qc::cu_ItemTouched ();
	// }
}

// copper/cu_item_health_armor.qc:287
void cu_StartArmor (Ent self, float cu_skn, float cu_amt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_StartArmor);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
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
		self.set (&qfields::armortype, qk::cu_ARMORTYPE_RED);
		// else if (cu_skn == 1)
	}
	else if (cu_skn == 1.0f)
	{
		// self.armortype = cu_ARMORTYPE_YELLOW;
		self.set (&qfields::armortype, qk::cu_ARMORTYPE_YELLOW);
		// else
		// self.armortype = cu_ARMORTYPE_GREEN;
	}
	else
	{
		self.set (&qfields::armortype, qk::cu_ARMORTYPE_GREEN);
		// self.touch = cu_armor_touch;
	}
	self.set (&qfields::touch, G->cu_armor_touch);
	// self.cu_type = "armor";
	self.set (&qfields::cu_type, qstr::armor);
	// cu_precache_model_safe ("progs/armor.mdl");
	qc::cu_precache_model_safe (self, qstr::progs_armor_mdl);
	// setmodel (self, "progs/armor.mdl");
	bi::setmodel (self, qstr::progs_armor_mdl);
	// if (deathmatch == 1 || deathmatch == 3)
	if ((G->deathmatch == 1.0f) || (G->deathmatch == 3.0f))
	{
		// self.wait = 20;
		self.set (&qfields::wait, 20.0f);
	}
	// setsize (self, '-16 -16 0', '16 16 56');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// cu_StartItem ();
	qc::cu_StartItem (self);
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
void cu_item_armor1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_armor1);
	// void() cu_item_armor1 = { cu_StartArmor(0,100); }
	qc::cu_StartArmor (self, 0.0f, 100.0f);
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
void cu_item_armor2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_armor2);
	// void() cu_item_armor2 = { cu_StartArmor(1,150); }
	qc::cu_StartArmor (self, 1.0f, 150.0f);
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
	float* const qg = qcvm->globals;
	qc::cu_health_touch ();
	QCPP_DONEG ();
}
void cu_item_health_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_health_go (game::self ());
	QCPP_DONEG ();
}
void cu_item_health ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_health (game::self ());
	QCPP_DONEG ();
}
void cu_armor_set_type ()
{
	float* const qg = qcvm->globals;
	qc::cu_armor_set_type (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_armor_give ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_armor_give (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void cu_armor_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_armor_touch ();
	QCPP_DONEG ();
}
void cu_StartArmor ()
{
	float* const qg = qcvm->globals;
	qc::cu_StartArmor (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_item_armor1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_armor1 (game::self ());
	QCPP_DONEG ();
}
void cu_item_armor2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_item_armor2 (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
