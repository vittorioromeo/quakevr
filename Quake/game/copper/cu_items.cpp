// cu_items.cpp -- the game code of QuakeC's copper/cu_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int spawnflags = 89;
constexpr int wait = 511;
constexpr int think = 44;
constexpr int alpha = 662;
constexpr int model = 29;
constexpr int use = 43;
constexpr int cu_cnt = 4334;
constexpr int nextthink = 46;
constexpr int cu_attack_finished = 4290;
constexpr int count = 527;
constexpr int angles_y = 20;
constexpr int origin_z = 12;
constexpr int cu_type = 4339;
constexpr int wad = 456;
constexpr int targetname = 91;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int items = 58;
constexpr int armorvalue = 82;
constexpr int cu_invisible_finished = 4300;
constexpr int cu_invisible_time = 4298;
constexpr int cu_invincible_finished = 4297;
constexpr int cu_invincible_time = 4295;
constexpr int cu_radsuit_finished = 4305;
constexpr int cu_rad_time = 4304;
constexpr int cu_super_damage_finished = 4303;
constexpr int cu_super_time = 4301;
constexpr int effects = 32;
constexpr int health = 48;
constexpr int armortype = 81;
constexpr int worldtype = 458;
constexpr int cu_length = 4330;
constexpr int deathtype = 495;
constexpr int delay = 512;
constexpr int target = 90;
} // namespace fld
namespace qb
{
constexpr int particle = 42;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int droptofloor = 30;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int spawn = 13;
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_items.qc:36
void cu_ItemFall ()
{
	QCPP_ENTERF(21955, 3);
	float t0;
	// if (!(self.flags & cu_FL_ITEM)) return;
	if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)))
	{
		QCPP_LEAVE(); return;
	}
	// self.flags &~= cu_FL_ONGROUND;
	t0 = E(G->self)->flags;
	t0 = t0 - (float)((int)t0 & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 788188, t0);
	// self.solid = cu_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 788190, G->TRUE_);
	// self.movetype = cu_MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 788192, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = '0 0 1';
	QSETV3(G->self, fld::velocity, 788194, glm::vec3(0.0f, 0.0f, 1.0f));
	// self.spawnflags &~= cu_ITEM_SUSPENDED;
	t0 = E(G->self)->spawnflags;
	t0 = t0 - (float)((int)t0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::spawnflags, 788199, t0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:57
void cu_ItemUse ()
{
	QCPP_ENTERF(21956, 3);
	// if (self.wait > 0)
	if (E(G->self)->wait > 0.0f)
	{
		// self.wait = 0;
		QSETF(G->self, fld::wait, 788205, 0.0f);
		// self.think = cu_SUB_Remove; // if nextthink is in the future, don't respawn again
		QSETI(G->self, fld::think, 788207, G->cu_SUB_Remove);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.alpha = 1;
	QSETF(G->self, fld::alpha, 788210, 1.0f);
	// cu_ItemSpawn();
	qc::cu_ItemSpawn();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:76
void cu_ItemPiff ()
{
	QCPP_ENTERF(21957, 2);
	glm::vec3 cu_org;
	// cu_org = cu_BoundsCenter(self);
	cu_org = qc::cu_BoundsCenter(G->self);
	// cu_org_z = self.absmin_z + 12;
	cu_org.z = E(G->self)->absmin.z + 12.0f;
	// if (self.items & (cu_IT_POWERUPS | cu_IT_WEAPONS | cu_IT_KEY1 | cu_IT_KEY2))
	if ((float)((int)E(G->self)->items & (int)8261759.0f) != 0.0f)
	{
		// cu_org_z += 20;
		cu_org.z = cu_org.z + 20.0f;
	}
	// particle(cu_org, '8 8 0', 8, 16);
	QBUILTIN(qb::particle, cu_org, glm::vec3(8.0f, 8.0f, 0.0f), 8.0f, 16.0f);
	// particle(cu_org, '8 -8 0', 8, 16);
	QBUILTIN(qb::particle, cu_org, glm::vec3(8.0f, -8.0f, 0.0f), 8.0f, 16.0f);
	// particle(cu_org, '-8 8 0', 8, 16);
	QBUILTIN(qb::particle, cu_org, glm::vec3(-8.0f, 8.0f, 0.0f), 8.0f, 16.0f);
	// particle(cu_org, '-8 -8 0', 8, 16);
	QBUILTIN(qb::particle, cu_org, glm::vec3(-8.0f, -8.0f, 0.0f), 8.0f, 16.0f);
	// sound (self, cu_CHAN_VOICE, "items/itembk2.wav", 1, cu_ATTN_NORM); // play respawn sound
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53877, "items/itembk2.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:96
void cu_ItemSpawn ()
{
	QCPP_ENTERF(21958, 3);
	// if (self.solid == cu_SOLID_TRIGGER)
	if (E(G->self)->solid == G->TRUE_)
	{
		// return; // already spawned
		QCPP_LEAVE(); return;
	}
	// self.model = self.wad;  // restore original model
	QSETI(G->self, fld::model, 788256, E(G->self)->wad);
	// self.solid = cu_SOLID_TRIGGER; // allow it to be touched again
	QSETF(G->self, fld::solid, 788258, G->TRUE_);
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// cu_ItemPiff();
	qc::cu_ItemPiff();
	// if (self.wait)
	if (E(G->self)->wait != 0.0f)
	{
		// self.use = cu_ItemUse;
		QSETI(G->self, fld::use, 788267, G->cu_ItemUse);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:116
void cu_SUB_regen ()
{
	QCPP_ENTERF(21959, 1);
	// void() cu_SUB_regen = {cu_ItemSpawn();}
	QCPP_CALL(788270, 0, qct::cu_ItemSpawn);
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:124
void cu_ItemDespawnBlink ()
{
	QCPP_ENTERF(21960, 7);
	// self.cu_cnt += 1;
	QSETF(G->self, fld::cu_cnt, 788274, E(G->self)->cu_cnt + 1.0f);
	// if (self.cu_cnt == 10)
	if (E(G->self)->cu_cnt == 10.0f)
	{
		// cu_SUB_Remove();
		qc::cu_SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.alpha == 1)
	if (E(G->self)->alpha == 1.0f)
	{
		// self.alpha = 0.25;
		QSETF(G->self, fld::alpha, 788284, 0.25f);
		// else
		// self.alpha = 1;
	}
	else
	{
		QSETF(G->self, fld::alpha, 788287, 1.0f);
		// self.nextthink = time + 0.25;
	}
	QSETF(G->self, fld::nextthink, 788290, G->time + 0.25f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:144
void cu_ItemPrespawnFlicker ()
{
	QCPP_ENTERF(21961, 3);
	float t0;
	// if (time >= self.cu_attack_finished)
	if (G->time >= E(G->self)->cu_attack_finished)
	{
		// self.alpha = 1;
		QSETF(G->self, fld::alpha, 788296, 1.0f);
		// cu_ItemSpawn();
		qc::cu_ItemSpawn();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.alpha = (0.5 - cu_mod(self.cu_attack_finished - time, 0.5));
	t0 = 0.5f - qc::cu_mod(E(G->self)->cu_attack_finished - G->time, 0.5f);
	QSETF(G->self, fld::alpha, 788305, t0);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 788308, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:165
void cu_ItemPrespawn ()
{
	QCPP_ENTERF(21962, 6);
	// self.model = self.wad;  // restore original model
	QSETI(G->self, fld::model, 788312, E(G->self)->wad);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.think = cu_ItemPrespawnFlicker;
	QSETI(G->self, fld::think, 788317, G->cu_ItemPrespawnFlicker);
	// cu_ItemPrespawnFlicker();
	qc::cu_ItemPrespawnFlicker();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:179
void cu_ItemTouched ()
{
	QCPP_ENTERF(21963, 3);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (self.wait > 0)
	if (E(G->self)->wait > 0.0f)
	{
		// self.alpha = 0.2;
		QSETF(G->self, fld::alpha, 788324, 0.200000003f);
		// self.solid = cu_SOLID_NOT;
		QSETF(G->self, fld::solid, 788326, 0.0f);
		// self.think = cu_ItemPrespawn;
		QSETI(G->self, fld::think, 788328, G->cu_ItemPrespawn);
		// self.cu_attack_finished = time + self.wait;
		QSETF(G->self, fld::cu_attack_finished, 788332, G->time + E(G->self)->wait);
		// self.nextthink = self.cu_attack_finished - 2.45;
		QSETF(G->self, fld::nextthink, 788336, E(G->self)->cu_attack_finished - 2.45000005f);
		// else if (self.wait < 0 || self.use == cu_ItemSpawn || self.use == cu_SUB_regen) // maintain old respawn hacks
	}
	else
	{
		t0 = E(G->self)->wait < 0.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->use == G->cu_ItemSpawn);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->use == G->cu_SUB_regen);
		}
		if (t0 || QF(t1))
		{
			// self.model = cu_string_null;
			QSETI(G->self, fld::model, 788350, G->cu_string_null);
			// self.solid = cu_SOLID_NOT;
			QSETF(G->self, fld::solid, 788352, 0.0f);
			// if (self.use != cu_SUB_regen)
			if (E(G->self)->use != G->cu_SUB_regen)
			{
				// self.use = cu_ItemUse;
				QSETI(G->self, fld::use, 788357, G->cu_ItemUse);
			}
			// else
			// cu_SUB_RemoveSoon();
		}
		else
		{
			qc::cu_SUB_RemoveSoon();
			// cu_playercount_convert(count);
		}
	}
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)  // only respawn 'count' more times
	if (E(G->self)->count > 0.0f)
	{
		// self.count = self.count - 1;
		QSETF(G->self, fld::count, 788368, E(G->self)->count - 1.0f);
		// if (self.count == 0)
		if (E(G->self)->count == 0.0f)
		{
			// cu_SUB_RemoveSoon(); // can't remove during c touch/movement code
			qc::cu_SUB_RemoveSoon();
		}
		// cu_activator = other;
	}
	G->cu_activator = G->other;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:226
void cu_ItemRotateAndSize ()
{
	QCPP_ENTERF(21964, 3);
	float t0;
	glm::vec3 cu_expand = QV(77337); // (read before written on a path: the VM's slot)
	glm::vec3 cu_offset;
	// if (self.mins != '0 0 0')
	if (qvne(E(G->self)->mins, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return; // not a silly corner-bbox item
		QCPP_LEAVE(); return;
	}
	// if (self.ideal_yaw)
	if (E(G->self)->ideal_yaw != 0.0f)
	{
		// self.angles_y = cu_crandom() * 90;
		t0 = qc::cu_crandom() * 90.0f;
		QSETF(G->self, fld::angles_y, 788386, t0);
	}
	// cu_offset = '16 16 0';
	cu_offset = glm::vec3(16.0f, 16.0f, 0.0f);
	// setorigin(self, self.origin + cu_offset);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + cu_offset);
	// setsize(self, self.mins - cu_offset - cu_expand, self.maxs - cu_offset + cu_expand);
	QBUILTIN(qb::setsize, G->self, (E(G->self)->mins - cu_offset) - cu_expand, (E(G->self)->maxs - cu_offset) + cu_expand);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:291
void cu_ItemDrop ()
{
	QCPP_ENTERF(21965, 10);
	float cu_oldz;
	int t0, t1;
	// self.movetype = cu_MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 788405, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 788407, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.origin_z = self.origin_z + 6;
	t1 = QCPP_ADDRESS(G->self, fld::origin_z, 788411);
	QCPP_STOREP(t1, QI(E(G->self)->origin.z + 6.0f));
	// cu_oldz = self.origin_z;
	cu_oldz = E(G->self)->origin.z;
	// if (!droptofloor())
	t0 = QI(QBUILTINF(qb::droptofloor));
	if (!t0)
	{
		// cu_dprint4(self.classname," fell out of level at ",vtos(self.origin),"\n");
		QBUILTIN(qb::vtos, E(G->self)->origin);
		qc::cu_dprint4(QI(QF(E(G->self)->classname)), QSTR(75720, " fell out of level at "), QI(F(OFS_RETURN)), QSTR(53510, "\n"));
		// if (self.classname == "item_sigil" || self.classname == "item_key1" || self.classname == "item_key2")
		t0 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(53882, "item_sigil")));
		if (!t0)
		{
			t1 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(56869, "item_key1")));
		}
		t0 = QI(QF(t0) || QF(t1));
		if (!t0)
		{
			t1 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(56870, "item_key2")));
		}
		if (QF(t0) || QF(t1))
		{
			// self.origin_z = cu_oldz;
			QSETF(G->self, fld::origin_z, 788435, cu_oldz);
			// setorigin(self, self.origin); // relink
			QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
			// }
			QCPP_LEAVE(); return;
		}
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:320
void cu_ItemPlace ()
{
	QCPP_ENTERF(21966, 5);
	float t0;
	// self.flags |= cu_FL_ITEM;  // make extra wide
	QSETF(G->self, fld::flags, 788446, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
	// if (cu_SUB_VerifyTriggerable())
	t0 = qc::cu_SUB_VerifyTriggerable() != 0.0f;
	if (QI(t0))
	{
		// self.solid = cu_SOLID_NOT;
		QSETF(G->self, fld::solid, 788451, 0.0f);
		// self.model = cu_string_null;
		QSETI(G->self, fld::model, 788453, G->cu_string_null);
		// self.use = cu_ItemSpawn;
		QSETI(G->self, fld::use, 788455, G->cu_ItemSpawn);
		// else
		// self.solid = cu_SOLID_TRIGGER;
	}
	else
	{
		QSETF(G->self, fld::solid, 788458, G->TRUE_);
		// cu_SUB_ChangeModel(self,self.wad);
		qc::cu_SUB_ChangeModel(G->self, QI(QF(E(G->self)->wad)));
		// if (self.use != cu_SUB_regen) // map hack back compat
		if (E(G->self)->use != G->cu_SUB_regen)
		{
			// self.use = cu_ItemUse;
			QSETI(G->self, fld::use, 788466, G->cu_ItemUse);
		}
		// if (self.spawnflags & cu_ITEM_SUSPENDED)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = cu_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 788472, 0.0f);
		// else
		// cu_ItemDrop();
	}
	else
	{
		qc::cu_ItemDrop();
		// cu_ItemRotateAndSize(); // must do this after item_drop, droptofloor is picky about the weird things we do
	}
	qc::cu_ItemRotateAndSize();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:350
void cu_PlaceItem ()
{
	QCPP_ENTERF(21967, 1);
	// void() cu_PlaceItem = {cu_ItemPlace();}
	QCPP_CALL(788478, 0, qct::cu_ItemPlace);
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:360
void cu_StartItem ()
{
	QCPP_ENTERF(21968, 1);
	float t0;
	int t1;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.cu_type)
	if (QCPP_SNOT(E(G->self)->cu_type))
	{
		// self.cu_type = "item";
		QSETI(G->self, fld::cu_type, 788487, QSTR(75721, "item"));
	}
	// self.wad = self.model;  // so it can be restored on respawn
	QSETI(G->self, fld::wad, 788490, E(G->self)->model);
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 788492, G->cu_string_null);
	// self.nextthink = time + 0.2 + random() * 0.1; // spread thinks to not ram quake to death with sub_verifytriggerable checks
	t0 = G->time + 0.200000003f;
	t1 = QI(qbi::random() * 0.100000001f);
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::nextthink, 788498, t0);
	// self.think = cu_ItemPlace;
	QSETI(G->self, fld::think, 788500, G->cu_ItemPlace);
	// cu_ammo_total += self.ammo_shells * cu_DEBUG_DMG_PER_SHELL +
	// self.ammo_cells * cu_DEBUG_DMG_PER_CELL +
	t0 = (E(G->self)->ammo_shells * G->IID_NAILS_) + (E(G->self)->ammo_cells * G->IID_LAVA_NAILGUN_);
	// self.ammo_nails * cu_DEBUG_DMG_PER_NAIL;
	G->cu_ammo_total = G->cu_ammo_total + (t0 + (E(G->self)->ammo_nails * G->QVR_HS_RIGHT_UPPER_HOLSTER_));
	// cu_num_rockets += self.ammo_rockets;
	G->cu_num_rockets = G->cu_num_rockets + E(G->self)->ammo_rockets;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:392
void cu_target_drop_do (int cu_tname)
{
	QCPP_ENTERF(21969, 2);
	int cu_t;
	// if (cu_tname == cu_string_null)
	if (QCPP_SEQ(cu_tname, G->cu_string_null))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_t = world;
	cu_t = G->world;
	// cu_t = find (cu_t, targetname, cu_tname);
s788518:
	QCPP_LOOP(4);
	cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, cu_tname);
	// if (!cu_t) break;
	if (!cu_t)
	{
		// }
		QCPP_LEAVE(); return;
	}
	// if (!(cu_t.flags & cu_FL_ITEM)) continue;
	if (!QI((float)((int)E(cu_t)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)))
	{
		// cu_SUB_CallAsSelf(cu_ItemFall, cu_t);
	}
	else
	{
		qc::cu_SUB_CallAsSelf(G->cu_ItemFall, cu_t);
		// } while (cu_t);
	}
	if (cu_t) goto s788518;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:409
void cu_target_drop_use ()
{
	QCPP_ENTERF(21970, 2);
	// cu_target_drop_do(self.target);
	F(OFS_PARM0) = QF(E(G->self)->target);
	QCPP_CALL(788535, 1, qct::cu_target_drop_do);
	// cu_target_drop_do(self.cu_target2);
	F(OFS_PARM0) = QF(E(G->self)->cu_target2);
	QCPP_CALL(788537, 1, qct::cu_target_drop_do);
	// cu_target_drop_do(self.cu_target3);
	F(OFS_PARM0) = QF(E(G->self)->cu_target3);
	QCPP_CALL(788539, 1, qct::cu_target_drop_do);
	// cu_target_drop_do(self.cu_target4);
	F(OFS_PARM0) = QF(E(G->self)->cu_target4);
	QCPP_CALL(788541, 1, qct::cu_target_drop_do);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_drop (0.75 0.25 0) (-16 -16 -16) (16 16 16) ?
Causes all targeted items which are SUSPENDED to drop when triggered.
*/
// copper/cu_items.qc:430
void cu_target_drop ()
{
	QCPP_ENTERF(21971, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = cu_target_drop_use;
	QSETI(G->self, fld::use, 788547, G->cu_target_drop_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:496
void cu_target_items_setweapon (int cu_e)
{
	QCPP_ENTERF(21972, 5);
	int cu_tgi;
	// entity cu_tgi = self;
	cu_tgi = G->self;
	// self = cu_e;
	G->self = cu_e;
	// if (cu_tgi.weapon)
	if (E(cu_tgi)->weapon != 0.0f)
	{
		// cu_W_Select(cu_tgi.weapon);
		qc::cu_W_Select(E(cu_tgi)->weapon);
	}
	// if (!(self.weapon & self.items))
	if (!QI((float)((int)E(G->self)->weapon & (int)E(G->self)->items)))
	{
		// cu_W_SelectBestWeapon();
		qc::cu_W_SelectBestWeapon();
	}
	// self = cu_tgi;
	G->self = cu_tgi;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:509
void cu_target_items_giveinv_min (int cu_e)
{
	QCPP_ENTERF(21973, 3);
	float cu_arm, t0, t1;
	// if (self.health && self.health > cu_e.health)
	t0 = E(G->self)->health;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->health > E(cu_e)->health;
	}
	if (t0 && t1)
	{
		// cu_T_Heal(cu_e, (self.health - cu_e.health), cu_TRUE);
		qc::cu_T_Heal(cu_e, E(G->self)->health - E(cu_e)->health, G->TRUE_);
	}
	// float cu_arm = cu_zeroconvert(self.armorvalue);
	cu_arm = qc::cu_zeroconvert(E(G->self)->armorvalue);
	// if (cu_arm > cu_e.armorvalue)
	if (cu_arm > E(cu_e)->armorvalue)
	{
		// cu_armor_give(cu_e, cu_arm, self.armortype, cu_TRUE);
		qc::cu_armor_give(cu_e, cu_arm, E(G->self)->armortype, G->TRUE_);
	}
	// if (self.ammo_shells) cu_e.ammo_shells = cu_max(cu_e.ammo_shells, cu_zeroconvert(self.ammo_shells));
	if (E(G->self)->ammo_shells != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_shells);
		F(OFS_RETURN) = qc::cu_max(E(cu_e)->ammo_shells, F(OFS_RETURN));
		QSETF(cu_e, fld::ammo_shells, 788598, F(OFS_RETURN));
	}
	// if (self.ammo_nails) cu_e.ammo_nails =  cu_max(cu_e.ammo_nails, cu_zeroconvert(self.ammo_nails));
	if (E(G->self)->ammo_nails != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_nails);
		F(OFS_RETURN) = qc::cu_max(E(cu_e)->ammo_nails, F(OFS_RETURN));
		QSETF(cu_e, fld::ammo_nails, 788608, F(OFS_RETURN));
	}
	// if (self.ammo_rockets) cu_e.ammo_rockets = cu_max(cu_e.ammo_rockets, cu_zeroconvert(self.ammo_rockets));
	if (E(G->self)->ammo_rockets != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_rockets);
		F(OFS_RETURN) = qc::cu_max(E(cu_e)->ammo_rockets, F(OFS_RETURN));
		QSETF(cu_e, fld::ammo_rockets, 788618, F(OFS_RETURN));
	}
	// if (self.ammo_cells) cu_e.ammo_cells =  cu_max(cu_e.ammo_cells, cu_zeroconvert(self.ammo_cells));
	if (E(G->self)->ammo_cells != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_cells);
		F(OFS_RETURN) = qc::cu_max(E(cu_e)->ammo_cells, F(OFS_RETURN));
		QSETF(cu_e, fld::ammo_cells, 788628, F(OFS_RETURN));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:524
void cu_target_items_giveinv (int cu_e)
{
	QCPP_ENTERF(21974, 4);
	float cu_it, t0;
	// if (self.spawnflags & cu_SPAWN_TGTITEMS_MIN)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// cu_target_items_giveinv_min(cu_e);
		qc::cu_target_items_giveinv_min(cu_e);
		// else
		// if (self.health)
	}
	else
	{
		if (E(G->self)->health != 0.0f)
		{
			// cu_T_Heal(cu_e, self.health, cu_TRUE);
			qc::cu_T_Heal(cu_e, E(G->self)->health, G->TRUE_);
		}
		// if (self.armorvalue)
		if (E(G->self)->armorvalue != 0.0f)
		{
			// cu_armor_give(cu_e, cu_zeroconvert(self.armorvalue), self.armortype, cu_FALSE);
			F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->armorvalue);
			qc::cu_armor_give(cu_e, F(OFS_RETURN), E(G->self)->armortype, G->cVR_OffHand);
		}
		// if (self.ammo_shells) cu_e.ammo_shells += cu_zeroconvert(self.ammo_shells);
		if (E(G->self)->ammo_shells != 0.0f)
		{
			F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_shells);
			QSETF(cu_e, fld::ammo_shells, 788662, E(cu_e)->ammo_shells + F(OFS_RETURN));
		}
		// if (self.ammo_nails) cu_e.ammo_nails += cu_zeroconvert(self.ammo_nails);
		if (E(G->self)->ammo_nails != 0.0f)
		{
			F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_nails);
			QSETF(cu_e, fld::ammo_nails, 788671, E(cu_e)->ammo_nails + F(OFS_RETURN));
		}
		// if (self.ammo_rockets) cu_e.ammo_rockets += cu_zeroconvert(self.ammo_rockets);
		if (E(G->self)->ammo_rockets != 0.0f)
		{
			F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_rockets);
			QSETF(cu_e, fld::ammo_rockets, 788680, E(cu_e)->ammo_rockets + F(OFS_RETURN));
		}
		// if (self.ammo_cells) cu_e.ammo_cells += cu_zeroconvert(self.ammo_cells);
		if (E(G->self)->ammo_cells != 0.0f)
		{
			F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_cells);
			QSETF(cu_e, fld::ammo_cells, 788689, E(cu_e)->ammo_cells + F(OFS_RETURN));
		}
		// cu_bound_ammo(cu_e);
	}
	qc::cu_bound_ammo(cu_e);
	// if (self.cu_svflags)
	if (E(G->self)->cu_jump_flag != 0.0f)
	{
		// serverflags |= cu_zeroconvert(self.cu_svflags);
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->cu_jump_flag);
		G->serverflags = (float)((int)G->serverflags | (int)F(OFS_RETURN));
	}
	// if (self.items)
	if (E(G->self)->items != 0.0f)
	{
		// float cu_it = cu_zeroconvert(self.items);
		cu_it = qc::cu_zeroconvert(E(G->self)->items);
		// if (cu_it & cu_IT_WEAPONS)
		if ((float)((int)cu_it & (int)G->cu_IT_WEAPONS) != 0.0f)
		{
			// cu_e.items |= cu_it & cu_IT_WEAPONS;
			t0 = (float)((int)E(cu_e)->items | (int)(float)((int)cu_it & (int)G->cu_IT_WEAPONS));
			QSETF(cu_e, fld::items, 788711, t0);
		}
		// if (cu_it & cu_IT_INVISIBILITY)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// cu_powerup_invisibility(cu_e, self.cu_length);
			qc::cu_powerup_invisibility(cu_e, E(G->self)->cu_length);
		}
		// if (cu_it & cu_IT_INVULNERABILITY)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
		{
			// cu_powerup_invulnerability(cu_e, self.cu_length);
			qc::cu_powerup_invulnerability(cu_e, E(G->self)->cu_length);
		}
		// if (cu_it & cu_IT_SUIT)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// cu_powerup_envirosuit(cu_e, self.cu_length);
			qc::cu_powerup_envirosuit(cu_e, E(G->self)->cu_length);
		}
		// if (cu_it & cu_IT_QUAD)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// cu_powerup_super_damage(cu_e, self.cu_length);
			qc::cu_powerup_super_damage(cu_e, E(G->self)->cu_length);
		}
		// if (cu_it & cu_IT_KEY1)
		if ((float)((int)cu_it & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
		{
			// cu_key_give_silver(cu_e);
			qc::cu_key_give_silver(cu_e);
		}
		// if (cu_it & cu_IT_KEY2)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// cu_key_give_gold(cu_e);
			qc::cu_key_give_gold(cu_e);
		}
		// cu_target_items_setweapon(cu_e);
		qc::cu_target_items_setweapon(cu_e);
	}
	// cu_SUB_CallAsSelf(cu_W_ResetWeaponState, cu_e);
	qc::cu_SUB_CallAsSelf(G->cu_W_ResetWeaponState, cu_e);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:575
float cu_target_items_testinv (int cu_e)
{
	QCPP_ENTERF(21975, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_sf, cu_it, t0;
	// if (self.health > 0 && self.health > cu_e.health) return cu_FALSE;
	if (E(G->self)->health > 0.0f && E(G->self)->health > E(cu_e)->health)
	{
		return QRET(0.0f);
	}
	// if (self.armorvalue && self.armorvalue > cu_e.armorvalue) return cu_FALSE;
	t0 = E(G->self)->armorvalue;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->armorvalue > E(cu_e)->armorvalue;
	}
	if (t0 && t1)
	{
		return QRET(0.0f);
	}
	// if (self.armortype && self.armortype > cu_e.armortype) return cu_FALSE;
	t0 = E(G->self)->armortype;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->armortype > E(cu_e)->armortype;
	}
	if (t0 && t1)
	{
		return QRET(0.0f);
	}
	// if (self.cu_svflags)
	if (E(G->self)->cu_jump_flag != 0.0f)
	{
		// float cu_sf = cu_zeroconvert(self.cu_svflags);
		cu_sf = qc::cu_zeroconvert(E(G->self)->cu_jump_flag);
		// if ((cu_sf & serverflags) != cu_sf) return cu_FALSE;
		if ((float)((int)cu_sf & (int)G->serverflags) != cu_sf)
		{
			return QRET(0.0f);
		}
		// if (self.ammo_shells && self.ammo_shells > cu_e.ammo_shells) return cu_FALSE;
	}
	t0 = E(G->self)->ammo_shells;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->ammo_shells > E(cu_e)->ammo_shells;
	}
	if (t0 && t1)
	{
		return QRET(0.0f);
	}
	// if (self.ammo_nails && self.ammo_nails > cu_e.ammo_nails) return cu_FALSE;
	t0 = E(G->self)->ammo_nails;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->ammo_nails > E(cu_e)->ammo_nails;
	}
	if (t0 && t1)
	{
		return QRET(0.0f);
	}
	// if (self.ammo_rockets && self.ammo_rockets > cu_e.ammo_rockets) return cu_FALSE;
	t0 = E(G->self)->ammo_rockets;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->ammo_rockets > E(cu_e)->ammo_rockets;
	}
	if (t0 && t1)
	{
		return QRET(0.0f);
	}
	// if (self.ammo_cells && self.ammo_cells > cu_e.ammo_cells) return cu_FALSE;
	t0 = E(G->self)->ammo_cells;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->ammo_cells > E(cu_e)->ammo_cells;
	}
	if (t0 && t1)
	{
		return QRET(0.0f);
	}
	// if (self.items)
	if (E(G->self)->items != 0.0f)
	{
		// float cu_it = cu_zeroconvert(self.items);
		cu_it = qc::cu_zeroconvert(E(G->self)->items);
		// if ((cu_it & cu_e.items) != cu_it) return cu_FALSE;
		if ((float)((int)cu_it & (int)E(cu_e)->items) != cu_it)
		{
			return QRET(0.0f);
		}
		// return cu_TRUE;
	}
	return QRET(G->TRUE_);
}

// copper/cu_items.qc:602
float cu_target_items_takeinv (int cu_e)
{
	QCPP_ENTERF(21976, 3);
	float cu_sf, cu_it, t0;
	// if (!(self.spawnflags & cu_SPAWN_TGTITEMS_MIN))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// if (!cu_target_items_testinv(cu_e)) return cu_FALSE;
		t0 = qc::cu_target_items_testinv(cu_e);
		if (!QI(t0))
		{
			return QRET(0.0f);
		}
		// if (self.armorvalue)
	}
	if (E(G->self)->armorvalue != 0.0f)
	{
		// cu_e.armorvalue = cu_max(0, cu_e.armorvalue - self.armorvalue);
		F(OFS_RETURN) = qc::cu_max(0.0f, E(cu_e)->armorvalue - E(G->self)->armorvalue);
		QSETF(cu_e, fld::armorvalue, 788855, F(OFS_RETURN));
		// cu_armor_set_type(cu_e);
		qc::cu_armor_set_type(cu_e);
	}
	// if (self.health > 0)
	if (E(G->self)->health > 0.0f)
	{
		// cu_T_Damage(cu_e, self, cu_activator, cu_min(cu_e.health, self.health), cu_DMGTYPE_SCRIPT | cu_DMGTYPE_NOARMOR);
		F(OFS_RETURN) = qc::cu_min(E(cu_e)->health, E(G->self)->health);
		qc::cu_T_Damage(cu_e, G->self, G->cu_activator, F(OFS_RETURN), 2052.0f);
		// if (cu_e.health <= 0)
		if (E(cu_e)->health <= 0.0f)
		{
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// if (self.cu_svflags)
	}
	if (E(G->self)->cu_jump_flag != 0.0f)
	{
		// float cu_sf = cu_zeroconvert(self.cu_svflags);
		cu_sf = qc::cu_zeroconvert(E(G->self)->cu_jump_flag);
		// serverflags = cu_not(serverflags, cu_sf);
		G->serverflags = qc::cu_not(G->serverflags, cu_sf);
	}
	// if (self.ammo_shells)
	if (E(G->self)->ammo_shells != 0.0f)
	{
		// cu_e.ammo_shells = cu_max(0, cu_e.ammo_shells - cu_zeroconvert(self.ammo_shells));
		t0 = E(cu_e)->ammo_shells;
		t0 = t0 - qc::cu_zeroconvert(E(G->self)->ammo_shells);
		F(OFS_RETURN) = qc::cu_max(0.0f, t0);
		QSETF(cu_e, fld::ammo_shells, 788895, F(OFS_RETURN));
	}
	// if (self.ammo_nails)
	if (E(G->self)->ammo_nails != 0.0f)
	{
		// cu_e.ammo_nails = cu_max(0, cu_e.ammo_nails - cu_zeroconvert(self.ammo_nails));
		t0 = E(cu_e)->ammo_nails;
		t0 = t0 - qc::cu_zeroconvert(E(G->self)->ammo_nails);
		F(OFS_RETURN) = qc::cu_max(0.0f, t0);
		QSETF(cu_e, fld::ammo_nails, 788907, F(OFS_RETURN));
	}
	// if (self.ammo_rockets)
	if (E(G->self)->ammo_rockets != 0.0f)
	{
		// cu_e.ammo_rockets = cu_max(0, cu_e.ammo_rockets - cu_zeroconvert(self.ammo_rockets));
		t0 = E(cu_e)->ammo_rockets;
		t0 = t0 - qc::cu_zeroconvert(E(G->self)->ammo_rockets);
		F(OFS_RETURN) = qc::cu_max(0.0f, t0);
		QSETF(cu_e, fld::ammo_rockets, 788919, F(OFS_RETURN));
	}
	// if (self.ammo_cells)
	if (E(G->self)->ammo_cells != 0.0f)
	{
		// cu_e.ammo_cells = cu_max(0, cu_e.ammo_cells - cu_zeroconvert(self.ammo_cells));
		t0 = E(cu_e)->ammo_cells;
		t0 = t0 - qc::cu_zeroconvert(E(G->self)->ammo_cells);
		F(OFS_RETURN) = qc::cu_max(0.0f, t0);
		QSETF(cu_e, fld::ammo_cells, 788931, F(OFS_RETURN));
	}
	// if (self.items)
	if (E(G->self)->items != 0.0f)
	{
		// float cu_it = cu_zeroconvert(self.items);
		cu_it = qc::cu_zeroconvert(E(G->self)->items);
		// if (cu_it & cu_IT_WEAPONS)
		if ((float)((int)cu_it & (int)G->cu_IT_WEAPONS) != 0.0f)
		{
			// cu_e.items = cu_not(cu_e.items, cu_it & cu_IT_WEAPONS);
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, (float)((int)cu_it & (int)G->cu_IT_WEAPONS));
			QSETF(cu_e, fld::items, 788946, F(OFS_RETURN));
		}
		// if (cu_it & cu_IT_INVISIBILITY)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// cu_e.items = cu_not(cu_e.items, cu_it & cu_IT_INVISIBILITY);
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, (float)((int)cu_it & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			QSETF(cu_e, fld::items, 788955, F(OFS_RETURN));
			// cu_e.cu_invisible_finished = 0;
			QSETF(cu_e, fld::cu_invisible_finished, 788957, 0.0f);
			// cu_e.cu_invisible_time = 0;
			QSETF(cu_e, fld::cu_invisible_time, 788959, 0.0f);
		}
		// if (cu_it & cu_IT_INVULNERABILITY)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
		{
			// cu_e.items = cu_not(cu_e.items, cu_it & cu_IT_INVULNERABILITY);
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, (float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
			QSETF(cu_e, fld::items, 788968, F(OFS_RETURN));
			// cu_e.cu_invincible_finished = 0;
			QSETF(cu_e, fld::cu_invincible_finished, 788970, 0.0f);
			// cu_e.cu_invincible_time = 0;
			QSETF(cu_e, fld::cu_invincible_time, 788972, 0.0f);
		}
		// if (cu_it & cu_IT_SUIT)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// cu_e.items = cu_not(cu_e.items, cu_it & cu_IT_SUIT);
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, (float)((int)cu_it & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			QSETF(cu_e, fld::items, 788981, F(OFS_RETURN));
			// cu_e.cu_radsuit_finished = 0;
			QSETF(cu_e, fld::cu_radsuit_finished, 788983, 0.0f);
			// cu_e.cu_rad_time = 0;
			QSETF(cu_e, fld::cu_rad_time, 788985, 0.0f);
		}
		// if (cu_it & cu_IT_QUAD)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// cu_e.items = cu_not(cu_e.items, cu_it & cu_IT_QUAD);
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, (float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
			QSETF(cu_e, fld::items, 788994, F(OFS_RETURN));
			// cu_e.cu_super_damage_finished = 0;
			QSETF(cu_e, fld::cu_super_damage_finished, 788996, 0.0f);
			// cu_e.cu_super_time = 0;
			QSETF(cu_e, fld::cu_super_time, 788998, 0.0f);
		}
		// if (!(cu_e.items & (cu_IT_INVISIBILITY | cu_IT_INVULNERABILITY | cu_IT_QUAD)))
		if (!QI((float)((int)E(cu_e)->items & (int)5767168.0f)))
		{
			// cu_e.effects = cu_not(cu_e.effects, cu_EF_DIMLIGHT);
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->effects, G->FL_CLIENT_);
			QSETF(cu_e, fld::effects, 789006, F(OFS_RETURN));
		}
		// if (cu_it & cu_IT_KEY1)
		if ((float)((int)cu_it & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
		{
			// cu_key_take_silver(cu_e);
			qc::cu_key_take_silver(cu_e);
		}
		// if (cu_it & cu_IT_KEY2)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// cu_key_take_gold(cu_e);
			qc::cu_key_take_gold(cu_e);
		}
		// cu_target_items_setweapon(cu_e);
	}
	qc::cu_target_items_setweapon(cu_e);
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_items.qc:698
void cu_target_items_setinv (int cu_e)
{
	QCPP_ENTERF(21977, 3);
	float cu_it, t0;
	int t1;
	// if (self.health > 0)
	if (E(G->self)->health > 0.0f)
	{
		// cu_e.health = self.health;
		QSETF(cu_e, fld::health, 789025, E(G->self)->health);
	}
	// if (self.armorvalue)
	if (E(G->self)->armorvalue != 0.0f)
	{
		// cu_e.armorvalue = cu_zeroconvert(self.armorvalue);
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->armorvalue);
		QSETF(cu_e, fld::armorvalue, 789032, F(OFS_RETURN));
		// if (self.armortype)
		if (E(G->self)->armortype != 0.0f)
		{
			// cu_e.armortype = self.armortype;
			QSETF(cu_e, fld::armortype, 789038, E(G->self)->armortype);
			// else // value but no type: assume a color from amount given
			// if (self.armorvalue > 150)
		}
		else if (E(G->self)->armorvalue > 150.0f)
		{
			// cu_e.armortype = cu_ARMORTYPE_RED;
			QSETF(cu_e, fld::armortype, 789044, G->VR_SLAP_RADIAL_);
			// else if (self.armorvalue > 100)
		}
		else if (E(G->self)->armorvalue > 100.0f)
		{
			// cu_e.armortype = cu_ARMORTYPE_YELLOW;
			QSETF(cu_e, fld::armortype, 789050, G->cVR_Forcegrab_AfterFoe);
			// else
			// cu_e.armortype = cu_ARMORTYPE_GREEN;
		}
		else
		{
			QSETF(cu_e, fld::armortype, 789053, G->VR_BLADE_FROM_CLUB_);
			// cu_armor_set_type(cu_e);
		}
		qc::cu_armor_set_type(cu_e);
		// else if (self.armortype && cu_e.armorvalue) // type but not value: override color on player
	}
	else
	{
		t0 = E(G->self)->armortype;
		if (t0 && E(cu_e)->armorvalue)
		{
			// cu_e.armortype = self.armortype;
			QSETF(cu_e, fld::armortype, 789064, E(G->self)->armortype);
			// cu_armor_set_type(cu_e);
			qc::cu_armor_set_type(cu_e);
		}
		// if (self.cu_svflags)
	}
	if (E(G->self)->cu_jump_flag != 0.0f)
	{
		// serverflags = cu_zeroconvert(self.cu_svflags);
		G->serverflags = qc::cu_zeroconvert(E(G->self)->cu_jump_flag);
	}
	// if (self.ammo_shells) cu_e.ammo_shells = cu_zeroconvert(self.ammo_shells);
	if (E(G->self)->ammo_shells != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_shells);
		QSETF(cu_e, fld::ammo_shells, 789079, F(OFS_RETURN));
	}
	// if (self.ammo_nails) cu_e.ammo_nails = cu_zeroconvert(self.ammo_nails);
	if (E(G->self)->ammo_nails != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_nails);
		QSETF(cu_e, fld::ammo_nails, 789086, F(OFS_RETURN));
	}
	// if (self.ammo_rockets) cu_e.ammo_rockets = cu_zeroconvert(self.ammo_rockets);
	if (E(G->self)->ammo_rockets != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_rockets);
		QSETF(cu_e, fld::ammo_rockets, 789093, F(OFS_RETURN));
	}
	// if (self.ammo_cells) cu_e.ammo_cells = cu_zeroconvert(self.ammo_cells);
	if (E(G->self)->ammo_cells != 0.0f)
	{
		F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->ammo_cells);
		QSETF(cu_e, fld::ammo_cells, 789100, F(OFS_RETURN));
	}
	// cu_bound_ammo(cu_e);
	qc::cu_bound_ammo(cu_e);
	// if (self.items)
	if (E(G->self)->items != 0.0f)
	{
		// float cu_it = cu_zeroconvert(self.items);
		cu_it = qc::cu_zeroconvert(E(G->self)->items);
		// if (cu_it & cu_IT_WEAPONS || self.items == -1)
		t0 = (float)((int)cu_it & (int)G->cu_IT_WEAPONS);
		t1 = QI(t0 != 0.0f);
		if (!t1)
		{
			t1 = QI(E(G->self)->items == -1.0f);
		}
		if (t0 || QF(t1))
		{
			// cu_e.items = cu_not(cu_e.items, cu_IT_WEAPONS) + (cu_it & cu_IT_WEAPONS);
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, G->cu_IT_WEAPONS);
			QSETF(cu_e, fld::items, 789122, F(OFS_RETURN) + (float)((int)cu_it & (int)G->cu_IT_WEAPONS));
		}
		// if (cu_it & cu_IT_INVISIBILITY)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			// cu_powerup_invisibility(cu_e, self.cu_length);
			qc::cu_powerup_invisibility(cu_e, E(G->self)->cu_length);
			// else
			// cu_e.items = cu_not(cu_e.items, cu_IT_INVISIBILITY);
		}
		else
		{
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
			QSETF(cu_e, fld::items, 789134, F(OFS_RETURN));
			// cu_e.cu_invisible_finished = 0;
			QSETF(cu_e, fld::cu_invisible_finished, 789136, 0.0f);
			// cu_e.cu_invisible_time = 0;
			QSETF(cu_e, fld::cu_invisible_time, 789138, 0.0f);
			// if (cu_it & cu_IT_INVULNERABILITY)
		}
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
		{
			// cu_powerup_invulnerability(cu_e, self.cu_length);
			qc::cu_powerup_invulnerability(cu_e, E(G->self)->cu_length);
			// else
			// cu_e.items = cu_not(cu_e.items, cu_IT_INVULNERABILITY);
		}
		else
		{
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
			QSETF(cu_e, fld::items, 789150, F(OFS_RETURN));
			// cu_e.cu_invincible_finished = 0;
			QSETF(cu_e, fld::cu_invincible_finished, 789152, 0.0f);
			// cu_e.cu_invincible_time = 0;
			QSETF(cu_e, fld::cu_invincible_time, 789154, 0.0f);
			// if (cu_it & cu_IT_SUIT)
		}
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// cu_powerup_envirosuit(cu_e, self.cu_length);
			qc::cu_powerup_envirosuit(cu_e, E(G->self)->cu_length);
			// else
			// cu_e.items = cu_not(cu_e.items, cu_IT_SUIT);
		}
		else
		{
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, G->QVR_VRBITS0_OFFHAND_PRIMARY_);
			QSETF(cu_e, fld::items, 789166, F(OFS_RETURN));
			// cu_e.cu_radsuit_finished = 0;
			QSETF(cu_e, fld::cu_radsuit_finished, 789168, 0.0f);
			// cu_e.cu_rad_time = 0;
			QSETF(cu_e, fld::cu_rad_time, 789170, 0.0f);
			// if (cu_it & cu_IT_QUAD)
		}
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
		{
			// cu_powerup_super_damage(cu_e, self.cu_length);
			qc::cu_powerup_super_damage(cu_e, E(G->self)->cu_length);
			// else
			// cu_e.items = cu_not(cu_e.items, cu_IT_QUAD);
		}
		else
		{
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
			QSETF(cu_e, fld::items, 789182, F(OFS_RETURN));
			// cu_e.cu_super_damage_finished = 0;
			QSETF(cu_e, fld::cu_super_damage_finished, 789184, 0.0f);
			// cu_e.cu_super_time = 0;
			QSETF(cu_e, fld::cu_super_time, 789186, 0.0f);
			// if (!(cu_e.items & (cu_IT_INVISIBILITY | cu_IT_INVULNERABILITY | cu_IT_QUAD)))
		}
		if (!QI((float)((int)E(cu_e)->items & (int)5767168.0f)))
		{
			// cu_e.effects = cu_not(cu_e.effects, cu_EF_DIMLIGHT);
			F(OFS_RETURN) = qc::cu_not(E(cu_e)->effects, G->FL_CLIENT_);
			QSETF(cu_e, fld::effects, 789194, F(OFS_RETURN));
		}
		// cu_e.items = cu_not(cu_e.items, cu_IT_KEY1 | cu_IT_KEY2);
		F(OFS_RETURN) = qc::cu_not(E(cu_e)->items, 393216.0f);
		QSETF(cu_e, fld::items, 789199, F(OFS_RETURN));
		// cu_e.worldtype = 0;
		QSETF(cu_e, fld::worldtype, 789201, 0.0f);
		// if (cu_it & cu_IT_KEY1)
		if ((float)((int)cu_it & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
		{
			// cu_key_give_silver(cu_e);
			qc::cu_key_give_silver(cu_e);
		}
		// if (cu_it & cu_IT_KEY2)
		if ((float)((int)cu_it & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// cu_key_give_gold(cu_e);
			qc::cu_key_give_gold(cu_e);
		}
		// cu_target_items_setweapon(cu_e);
		qc::cu_target_items_setweapon(cu_e);
	}
	// cu_SUB_CallAsSelf(cu_W_ResetWeaponState, cu_e);
	qc::cu_SUB_CallAsSelf(G->cu_W_ResetWeaponState, cu_e);
	// if (self.health < 0)
	if (E(G->self)->health < 0.0f)
	{
		// cu_T_Damage(cu_e, self, cu_activator, cu_e.health, cu_DMGTYPE_SCRIPT | cu_DMGTYPE_NOARMOR);
		qc::cu_T_Damage(cu_e, G->self, G->cu_activator, E(cu_e)->health, 2052.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:802
void cu_target_items_use ()
{
	QCPP_ENTERF(21978, 1);
	int cu_act, t0;
	// entity cu_act = cu_SUB_PlayerizeActivator();
	cu_act = qc::cu_SUB_PlayerizeActivator();
	// if (cu_act.classname != "player") return;
	if (QI(QCPP_SNE(E(cu_act)->classname, QSTR(53483, "player"))))
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_act.health <= 0) return;
	if (E(cu_act)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_SPAWN_TGTITEMS_OVERRIDE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// cu_target_items_setinv(cu_act);
		qc::cu_target_items_setinv(cu_act);
		// else if (self.spawnflags & cu_SPAWN_TGTITEMS_TEST)
	}
	else
	{
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// if (cu_target_items_testinv(cu_act) != !!(self.spawnflags & cu_SPAWN_TGTITEMS_TAKE))
			F(OFS_RETURN) = qc::cu_target_items_testinv(cu_act);
			if (F(OFS_RETURN) != (!(!(float)((int)E(G->self)->spawnflags & (int)G->TRUE_))))
			{
				// cu_activator = cu_act;
				G->cu_activator = cu_act;
				// cu_SUB_UseTargetsSilent();
				qc::cu_SUB_UseTargetsSilent();
				// else
				goto s789279;
			}
			// cu_SUB_PrintMessage();
			qc::cu_SUB_PrintMessage();
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (self.spawnflags & cu_SPAWN_TGTITEMS_TAKE)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// if (cu_target_items_takeinv(cu_act))
			t0 = QI(qc::cu_target_items_takeinv(cu_act) != 0.0f);
			if (t0)
			{
				// cu_activator = cu_act;
				G->cu_activator = cu_act;
				// cu_SUB_UseTargetsSilent();
				qc::cu_SUB_UseTargetsSilent();
				// else
				goto s789279;
			}
			// cu_SUB_PrintMessage();
			qc::cu_SUB_PrintMessage();
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_target_items_giveinv(cu_act);
		qc::cu_target_items_giveinv(cu_act);
		// if (self.spawnflags & cu_SPAWN_TGTITEMS_FLASH)
	}
s789279:
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// stuffcmd(cu_act, "bf\n");
		qc::stuffcmd(cu_act, QSTR(53897, "bf\n"));
	}
	// if (self.noise != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
	{
		// sound (cu_act, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
		qc::sound(cu_act, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// cu_activator = cu_act;
	G->cu_activator = cu_act;
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_items (0.75 0.25 0) (-8 -8 -8) (8 8 8) TAKE OVERRIDE FLASH TEST MINIMUM
Gives weapons, ammo, items, health, armor, and/or runes to the activating player when triggered. 

Keyvalues:
"ammo_shells" number of shells player should receive - same for _cells, _rockets, and _nails
"health" health (will overheal beyond 100)
"armorvalue" armor (protection color scales automatically)
"armortype" armor strength (0.3+ green, 0.5+ yellow, 0.7+ red)
"weapon" item bitflag (not impulse number!) of the weapon the player should swap to (if he has it)
"items" bitmask of what items the player should get (see below for reference)
"svflags" bitmask of serverflags to alter (1/2/4/8 are the episode runes, 16+ are invisible)
"length" length of powerup time in seconds if any are given (default 30)
"noise" wav file to play on activator

Spawnflags:
FLASH: flash the recipient's screen when triggered, defaults to being stealthy
MINIMUM: for numeric amounts, give the player enough to have a minimum of the amount specified
TAKE: subtract specified inventory amounts instead of adding
  - subtracting enough health WILL kill the player
  - will fire its targets if all items can be successfully taken
  - will print "message" and take nothing instead
  - TAKE with MINIMUM will skip the test and take whatever it can, firing no targets either way
OVERRIDE: force the player's inventory to all specified amounts (mainly useful triggered from spawnpoints), specify -1 for any keyvalue to force a 0 (-1 does not work for health)
TEST: behaves like TAKE, but doesn't take anything 
  - fires targets if activator has the matching inventory
  - prints "message" if not
  - TEST with TAKE will reverse the test (fire if player doesn't have)
  - beware of how this interacts with triggers: it will only test the first client to touch a trigger in coop unless it has ALL_CLIENTS set

Item Bitmask Reference:
	SG	= 1		SSG	= 2
	NG	= 4		SNG	= 8
	GL	= 16	RL	= 32
	LG	= 64	Axe	= 4096
	
	Silver	= 131072
	Gold	= 262144
	Ring	= 524288
	Pent	= 1048576
	Biosuit	= 2097152
	Quad	= 4194304
*/
// copper/cu_items.qc:937
void cu_target_items ()
{
	QCPP_ENTERF(21979, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = cu_target_items_use;
	QSETI(G->self, fld::use, 789301, G->cu_target_items_use);
	// if (self.cu_length <= 0)
	if (E(G->self)->cu_length <= 0.0f)
	{
		// self.cu_length = 30;
		QSETF(G->self, fld::cu_length, 789306, 30.0f);
	}
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "had their life removed";
		QSETI(G->self, fld::deathtype, 789311, QSTR(75724, "had their life removed"));
	}
	// if (self.items > 0)
	if (E(G->self)->items > 0.0f)
	{
		// cu_IT_ARMOR1 | cu_IT_ARMOR2 | cu_IT_ARMOR3 );
		F(OFS_RETURN) = qc::cu_not(E(G->self)->items, 61184.0f);
		QSETF(G->self, fld::items, 789319, F(OFS_RETURN));
	}
	// if (self.armortype >= cu_ARMORTYPE_RED)
	if (E(G->self)->armortype >= G->VR_SLAP_RADIAL_)
	{
		// self.armortype = cu_ARMORTYPE_RED;
		QSETF(G->self, fld::armortype, 789324, G->VR_SLAP_RADIAL_);
		// else if (self.armortype >= cu_ARMORTYPE_YELLOW)
	}
	else if (E(G->self)->armortype >= G->cVR_Forcegrab_AfterFoe)
	{
		// self.armortype = cu_ARMORTYPE_YELLOW;
		QSETF(G->self, fld::armortype, 789330, G->cVR_Forcegrab_AfterFoe);
		// else if (self.armortype >= cu_ARMORTYPE_GREEN)
	}
	else if (E(G->self)->armortype >= G->VR_BLADE_FROM_CLUB_)
	{
		// self.armortype = cu_ARMORTYPE_GREEN;
		QSETF(G->self, fld::armortype, 789336, G->VR_BLADE_FROM_CLUB_);
		// else
		// self.armortype = 0;
	}
	else
	{
		QSETF(G->self, fld::armortype, 789339, 0.0f);
		// if (self.noise != cu_string_null)
	}
	if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
	{
		// cu_precache_sound_safe(self.noise);
		qc::cu_precache_sound_safe(QI(QF(E(G->self)->noise)));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:977
void cu_target_give ()
{
	QCPP_ENTERF(21980, 1);
	// void() cu_target_give = {cu_target_items();}
	QCPP_CALL(789347, 0, qct::cu_target_items);
	QCPP_LEAVE(); return;
}

// copper/cu_items.qc:983
void cu_trigger_inventory ()
{
	QCPP_ENTERF(21981, 2);
	float cu_inv, t3;
	int cu_trig;
	glm::vec3 cu_bb;
	// dprint("trigger_inventory is deprecated; use an ALL_CLIENTS trigger with a target_items\n");
	QBUILTIN(qb::dprint, QSTR(75726, "trigger_inventory is deprecated; use an ALL_CLIENTS trigger ..."));
	// if(!cu_SUB_ShouldSpawn()) return;
	t3 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t3))
	{
		QCPP_LEAVE(); return;
	}
	// entity cu_trig = spawn();
	cu_trig = QBUILTINI(qb::spawn);
	// cu_trig.model = self.model;
	QSETI(cu_trig, fld::model, 789358, E(G->self)->model);
	// cu_trig.wait = self.wait;
	QSETF(cu_trig, fld::wait, 789361, E(G->self)->wait);
	// cu_trig.delay = self.delay;
	QSETF(cu_trig, fld::delay, 789364, E(G->self)->delay);
	// cu_trig.spawnflags = (self.spawnflags & cu_SPAWNFLAG_TRIGGER_FIRST) | cu_SPAWNFLAG_ALL_CLIENTS;
	QSETF(cu_trig, fld::spawnflags, 789369, (float)((int)(float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// cu_SUB_CallAsSelf(cu_trigger_multiple,cu_trig);
	qc::cu_SUB_CallAsSelf(G->cu_trigger_multiple, cu_trig);
	// cu_trig.targetname = self.targetname;
	QSETI(cu_trig, fld::targetname, 789375, E(G->self)->targetname);
	// vector cu_bb = cu_BoundsCenter(cu_trig);
	cu_bb = qc::cu_BoundsCenter(cu_trig);
	// cu_trig.target = ftos(fabs(cu_bb_x+cu_bb_y+cu_bb_z)); // we need a unique-ish targetname ...
	QBUILTIN(qb::ftos, qbi::fabs((cu_bb.x + cu_bb.y) + cu_bb.z));
	QSETI(cu_trig, fld::target, 789385, I(OFS_RETURN));
	// self.targetname = cu_trig.target;
	QSETI(G->self, fld::targetname, 789388, E(cu_trig)->target);
	// setorigin(self,cu_bb);
	QBUILTIN(qb::setorigin, G->self, cu_bb);
	// float cu_inv = !(self.spawnflags & 1);
	cu_inv = !(float)((int)E(G->self)->spawnflags & (int)1.0f);
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWN_NOTEASY - 1);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->spawnflags, 255.0f);
	QSETF(G->self, fld::spawnflags, 789399, F(OFS_RETURN));
	// self.spawnflags |= cu_SPAWN_TGTITEMS_TEST + (cu_SPAWN_TGTITEMS_TAKE * cu_inv);
	t3 = (float)((int)E(G->self)->spawnflags | (int)(G->FL_CLIENT_ + cu_inv));
	QSETF(G->self, fld::spawnflags, 789404, t3);
	// cu_target_items();
	qc::cu_target_items();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_ItemFall ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemFall ();
	QCPP_DONEG();
}
void cu_ItemUse ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemUse ();
	QCPP_DONEG();
}
void cu_ItemPiff ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemPiff ();
	QCPP_DONEG();
}
void cu_ItemSpawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemSpawn ();
	QCPP_DONEG();
}
void cu_SUB_regen ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_regen ();
	QCPP_DONEG();
}
void cu_ItemDespawnBlink ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemDespawnBlink ();
	QCPP_DONEG();
}
void cu_ItemPrespawnFlicker ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemPrespawnFlicker ();
	QCPP_DONEG();
}
void cu_ItemPrespawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemPrespawn ();
	QCPP_DONEG();
}
void cu_ItemTouched ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemTouched ();
	QCPP_DONEG();
}
void cu_ItemRotateAndSize ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemRotateAndSize ();
	QCPP_DONEG();
}
void cu_ItemDrop ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemDrop ();
	QCPP_DONEG();
}
void cu_ItemPlace ()
{
	float *const qg = qcvm->globals;
	qc::cu_ItemPlace ();
	QCPP_DONEG();
}
void cu_PlaceItem ()
{
	float *const qg = qcvm->globals;
	qc::cu_PlaceItem ();
	QCPP_DONEG();
}
void cu_StartItem ()
{
	float *const qg = qcvm->globals;
	qc::cu_StartItem ();
	QCPP_DONEG();
}
void cu_target_drop_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_drop_do (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_drop_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_drop_use ();
	QCPP_DONEG();
}
void cu_target_drop ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_drop ();
	QCPP_DONEG();
}
void cu_target_items_setweapon ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_items_setweapon (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_items_giveinv_min ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_items_giveinv_min (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_items_giveinv ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_items_giveinv (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_items_testinv ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_target_items_testinv (I(OFS_PARM0));
}
void cu_target_items_takeinv ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_target_items_takeinv (I(OFS_PARM0));
}
void cu_target_items_setinv ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_items_setinv (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_items_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_items_use ();
	QCPP_DONEG();
}
void cu_target_items ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_items ();
	QCPP_DONEG();
}
void cu_target_give ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_give ();
	QCPP_DONEG();
}
void cu_trigger_inventory ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_inventory ();
	QCPP_DONEG();
}
} // namespace qct
