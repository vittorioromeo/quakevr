// cu_misc.cpp -- the game code of QuakeC's copper/cu_misc.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int frame = 30;
constexpr int state = 529;
constexpr int nextthink = 46;
constexpr int modelindex = 0;
constexpr int think = 44;
constexpr int cu_oldstyle = 4279;
constexpr int angles = 19;
constexpr int angles_y = 20;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int speed = 470;
constexpr int use = 43;
constexpr int count = 527;
constexpr int targetname = 91;
constexpr int cu_strength = 4341;
constexpr int healamount = 1085;
constexpr int lip = 528;
constexpr int cu_cnt = 4334;
constexpr int classname = 28;
constexpr int cu_pain_finished = 4291;
constexpr int enemy = 75;
constexpr int spawnflags = 89;
constexpr int message = 99;
constexpr int touch = 42;
constexpr int dmg = 518;
constexpr int wait = 511;
constexpr int mangle = 497;
constexpr int movedir = 96;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int makestatic = 47;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int bprint = 21;
constexpr int dprint = 22;
constexpr int precache_sound2 = 52;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

/*cu:QUAKED info_null (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for spotlights, etc. Not present in game.
*/
// copper/cu_misc.qc:14
void cu_info_null ()
{
	QCPP_ENTERF(22606, 2);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(808861, 1, 14); // remove
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED info_notnull (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for lighting. Present in game.
*/
// copper/cu_misc.qc:32
void cu_info_notnull ()
{
	QCPP_ENTERF(22607, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:55
void cu_misc_model_animate ()
{
	QCPP_ENTERF(22608, 3);
	float t2;
	int t3;
	glm::vec3 cu_anim;
	// if (self.state) cu_anim = self.pos2;
	if (E(G->self)->state != 0.0f)
	{
		cu_anim = E(G->self)->pos2;
		// else cu_anim = self.pos1;
	}
	else
	{
		cu_anim = E(G->self)->pos1;
		// self.frame += 1;
	}
	QSETF(G->self, fld::frame, 808876, E(G->self)->frame + 1.0f);
	// if (self.frame > cu_anim_z)
	if (E(G->self)->frame > cu_anim.z)
	{
		// self.frame = cu_anim_x;
		QSETF(G->self, fld::frame, 808881, cu_anim.x);
		// if (self.spawnflags & cu_SPAWN_MODEL_ANIMONCE && !self.state)
		t2 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t3 = QI(t2 != 0.0f);
		if (t3)
		{
			t3 = QI(!E(G->self)->state);
		}
		if (t2 && QF(t3))
		{
			// self.state = !self.state;
			QSETF(G->self, fld::state, 808893, !E(G->self)->state);
			// self.frame = self.pos1_y;
			QSETF(G->self, fld::frame, 808896, E(G->self)->pos1.y);
			// self.nextthink = time + self.speed;
			QSETF(G->self, fld::nextthink, 808900, G->time + E(G->self)->speed);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + self.speed;
	}
	QSETF(G->self, fld::nextthink, 808905, G->time + E(G->self)->speed);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:76
void cu_misc_model_use ()
{
	QCPP_ENTERF(22609, 8);
	// self.state = !self.state;
	QSETF(G->self, fld::state, 808910, !E(G->self)->state);
	// if (self.spawnflags & cu_SPAWN_MODEL_TOGGLEVIS)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.state)
		if (E(G->self)->state != 0.0f)
		{
			// self.modelindex = self.cu_oldstyle;
			QSETF(G->self, fld::modelindex, 808920, E(G->self)->cu_oldstyle);
			// setmodel (self, self.model);
			QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
			// setsize(self, '-16 -16 -16', '16 16 16');
			QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
			// if (self.pos1)
			if (qvnot(E(G->self)->pos1)) goto s808963;
			// self.nextthink = time + self.speed;
			QSETF(G->self, fld::nextthink, 808934, G->time + E(G->self)->speed);
			// self.think = cu_misc_model_animate;
			QSETI(G->self, fld::think, 808936, G->cu_misc_model_animate);
			// else
			goto s808963;
		}
		// self.cu_oldstyle = self.modelindex;
		QSETF(G->self, fld::cu_oldstyle, 808940, E(G->self)->modelindex);
		// self.modelindex = 0;
		QSETF(G->self, fld::modelindex, 808942, 0.0f);
		// self.nextthink = 0;
		QSETF(G->self, fld::nextthink, 808944, 0.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// if (self.state)
	if (E(G->self)->state != 0.0f)
	{
		// self.frame = self.pos2_y;
		QSETF(G->self, fld::frame, 808951, E(G->self)->pos2.y);
		// else
		// self.frame = self.pos1_y;
	}
	else
	{
		QSETF(G->self, fld::frame, 808955, E(G->self)->pos1.y);
		// self.nextthink = time + self.speed;
	}
	QSETF(G->self, fld::nextthink, 808959, G->time + E(G->self)->speed);
	// self.think = cu_misc_model_animate;
	QSETI(G->self, fld::think, 808961, G->cu_misc_model_animate);
	// }
s808963:
	QCPP_LEAVE(); return;
}

/*cu:QUAKED misc_model (0.6 0.7 0.8) (-8 -8 -8) (8 8 8) TOGGLE_VIS START_INVIS ANIM_ONCE
Display a model. Will not be solid! Use clip to block players/monsters, or a func_wall made of skip to block weapons.

"model" filename of model to stand in for this entity. can be a bsp or an mdl. 
"mangle" exact orientation of the model, values are 'pitch yaw roll', positive pitch is down
"frame" frame of model (0-ordinal)
"skin" skin index on model (0-ordinal)
"pos1" override frame with an animation (firstframe startframe lastframe)
"pos2" if triggerable, second animation to toggle to (firstframe startframe lastframe)
"ideal_yaw" randomly select yaw angle (for quickly scattering props)

TOGGLE_VIS show/hide when triggered
START_INVIS start hidden
ANIM_ONCE if second triggered animation, will play once when triggered (instead of switching loops)

dead player.mdl frame reference because we both know that's what you want:
axdeth: 49 (on back (with axe (duh)))
deatha: 60 (on face)
deathb: 69 (sat)
deathc: 84 (also on face)
deathd: 93 (also on face but arms under forehead as if sad)
deathe: 102 (on side)
*/
// copper/cu_misc.qc:162
void cu_misc_model ()
{
	QCPP_ENTERF(22610, 1);
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe(self.model);
	qc::cu_precache_model_safe(QI(QF(E(G->self)->model)));
	// if (self.mangle != '0 0 0')
	if (qvne(E(G->self)->mangle, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.angles = self.mangle;
		QSETV3(G->self, fld::angles, 808974, E(G->self)->mangle);
		// else if (self.angles != '0 0 0')
	}
	else if (qvne(E(G->self)->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// if (self.angles == '0 -1 0')
		if (qveq(E(G->self)->angles, glm::vec3(0.0f, -1.0f, 0.0f)))
		{
			// self.angles = '-90 0 0';
			QSETV3(G->self, fld::angles, 808983, glm::vec3(-90.0f, 0.0f, 0.0f));
			// else if (self.angles == '0 -2 0')
		}
		else if (qveq(E(G->self)->angles, glm::vec3(0.0f, -2.0f, 0.0f)))
		{
			// self.angles = '90 0 0';
			QSETV3(G->self, fld::angles, 808989, glm::vec3(90.0f, 0.0f, 0.0f));
		}
		// if (self.ideal_yaw)
	}
	if (E(G->self)->ideal_yaw != 0.0f)
	{
		// self.angles_y = random()*360;
		t0 = qbi::random() * 360.0f;
		t1 = QCPP_ADDRESS(G->self, fld::angles_y, 808996);
		QCPP_STOREP(t1, QI(t0));
	}
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setsize(self, '-16 -16 -16', '16 16 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 809005, 0.0f);
	// if (self.avelocity != cu_VEC_ORIGIN)
	if (qvne(E(G->self)->avelocity, G->VEC_ORIGIN_))
	{
		// self.movetype = cu_MOVETYPE_FLY;
		QSETF(G->self, fld::movetype, 809010, G->AID_LAVA_NAILS_);
	}
	// if (self.targetname == cu_string_null && !self.impulse && !self.pos1 && self.avelocity == cu_VEC_ORIGIN)
	t0 = QCPP_SEQ(E(G->self)->targetname, G->cu_string_null);
	if (QI(t0))
	{
		t1 = QI(!E(G->self)->impulse);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(qvnot(E(G->self)->pos1));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(qveq(E(G->self)->avelocity, G->VEC_ORIGIN_));
	}
	if (t0 && QF(t1))
	{
		// makestatic(self);
		QBUILTIN(qb::makestatic, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 0.1;
		QSETF(G->self, fld::speed, 809032, 0.100000001f);
	}
	// if (self.targetname != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->targetname, G->cu_string_null)))
	{
		// self.use = cu_misc_model_use;
		QSETI(G->self, fld::use, 809037, G->cu_misc_model_use);
		// if (self.spawnflags & cu_SPAWN_MODEL_STARTINVIS)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.cu_oldstyle = self.modelindex;
			QSETF(G->self, fld::cu_oldstyle, 809044, E(G->self)->modelindex);
			// self.modelindex = 0;
			QSETF(G->self, fld::modelindex, 809046, 0.0f);
			// self.state = 0;
			QSETF(G->self, fld::state, 809048, 0.0f);
			// else
			// self.state = 1;
		}
		else
		{
			QSETF(G->self, fld::state, 809051, 1.0f);
			// if (self.pos1)
		}
	}
	if (!qvnot(E(G->self)->pos1))
	{
		// self.frame = self.pos1_y;
		QSETF(G->self, fld::frame, 809057, E(G->self)->pos1.y);
		// self.think = cu_misc_model_animate;
		QSETI(G->self, fld::think, 809059, G->cu_misc_model_animate);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 809062, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:222
void cu_target_heal_setmax ()
{
	QCPP_ENTERF(22611, 3);
	float t0;
	// if (self.max_health)
	if (E(G->self)->max_health != 0.0f)
	{
		// self.count = self.max_health - cu_activator.health;
		t0 = E(G->self)->max_health - E(G->cu_activator)->health;
		QSETF(G->self, fld::count, 809071, t0);
		// else
		// self.count = cu_activator.max_health - cu_activator.health;
	}
	else
	{
		t0 = E(G->cu_activator)->max_health - E(G->cu_activator)->health;
		QSETF(G->self, fld::count, 809077, t0);
		// if (self.cu_strength > 0)
	}
	if (E(G->self)->cu_strength > 0.0f)
	{
		// self.count = ceil(self.count * self.cu_strength);
		F(OFS_RETURN) = qbi::ceil(E(G->self)->count * E(G->self)->cu_strength);
		QSETF(G->self, fld::count, 809086, F(OFS_RETURN));
	}
	// self.count = cu_max(self.lip, self.count);
	F(OFS_RETURN) = qc::cu_max(E(G->self)->lip, E(G->self)->count);
	QSETF(G->self, fld::count, 809091, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:233
void cu_target_heal_do ()
{
	QCPP_ENTERF(22612, 3);
	float cu_h, t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_tgt;
	// if (self.count > 0)
	if (E(G->self)->count > 0.0f)
	{
		// cu_h = cu_min(self.healamount, self.count); // only heal for what's left if we're almost dry
		cu_h = qc::cu_min(E(G->self)->healamount, E(G->self)->count);
		// else
		// cu_h = self.healamount;
	}
	else
	{
		cu_h = E(G->self)->healamount;
		// if (self.target == cu_string_null &&
	}
	t0 = QCPP_SEQ(E(G->self)->target, G->cu_string_null);
	if (QI(t0))
	{
		// self.cu_target2 == cu_string_null &&
		t1 = QI(QCPP_SEQ(E(G->self)->cu_target2, G->cu_string_null));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// self.cu_target3 == cu_string_null &&
		t1 = QI(QCPP_SEQ(E(G->self)->cu_target3, G->cu_string_null));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// self.cu_target4 == cu_string_null)
		t1 = QI(QCPP_SEQ(E(G->self)->cu_target4, G->cu_string_null));
	}
	if (t0 && QF(t1))
	{
		// cu_tgt = cu_activator;
		cu_tgt = G->cu_activator;
		// if ((self.spawnflags & 2) && cu_tgt.classname != "player")
		t0 = (float)((int)E(G->self)->spawnflags & (int)2.0f);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(QCPP_SNE(E(cu_tgt)->classname, QSTR(53483, "player")));
		}
		if (t0 && QF(t1))
		{
			// return; // player only
			QCPP_LEAVE(); return;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal(cu_tgt, cu_h, (float)((int)E(G->self)->spawnflags & (int)1.0f));
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->count > 0.0f);
		}
		if (t0 && QF(t1))
		{
			// self.count -= cu_h;
			QSETF(G->self, fld::count, 809143, E(G->self)->count - cu_h);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target == cu_string_null) return;
	if (QCPP_SEQ(E(G->self)->target, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_tgt = world; while(1) {
	cu_tgt = G->world;
	// cu_tgt = find(cu_tgt,targetname,self.target); if (!cu_tgt) break;
	for (;;)
	{
		QCPP_LOOP(4);
		cu_tgt = QBUILTINI(qb::find, cu_tgt, fld::targetname, QF(E(G->self)->target));
		if (!cu_tgt)
		{
			break;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal(cu_tgt, cu_h, (float)((int)E(G->self)->spawnflags & (int)1.0f));
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->count > 0.0f);
		}
		if (!(t0 && QF(t1))) continue;
		// self.count -= cu_h;
		QSETF(G->self, fld::count, 809173, E(G->self)->count - cu_h);
	}
	// }
	// if (self.cu_target2 == cu_string_null) return;
	if (QCPP_SEQ(E(G->self)->cu_target2, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_tgt = world; while(1) {
	cu_tgt = G->world;
	// cu_tgt = find(cu_tgt,targetname,self.cu_target2); if (!cu_tgt) break;
	for (;;)
	{
		QCPP_LOOP(4);
		cu_tgt = QBUILTINI(qb::find, cu_tgt, fld::targetname, QF(E(G->self)->cu_target2));
		if (!cu_tgt)
		{
			break;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal(cu_tgt, cu_h, (float)((int)E(G->self)->spawnflags & (int)1.0f));
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->count > 0.0f);
		}
		if (!(t0 && QF(t1))) continue;
		// self.count -= cu_h;
		QSETF(G->self, fld::count, 809203, E(G->self)->count - cu_h);
	}
	// }
	// if (self.cu_target3 == cu_string_null) return;
	if (QCPP_SEQ(E(G->self)->cu_target3, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_tgt = world; while(1) {
	cu_tgt = G->world;
	// cu_tgt = find(cu_tgt,targetname,self.cu_target3); if (!cu_tgt) break;
	for (;;)
	{
		QCPP_LOOP(4);
		cu_tgt = QBUILTINI(qb::find, cu_tgt, fld::targetname, QF(E(G->self)->cu_target3));
		if (!cu_tgt)
		{
			break;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal(cu_tgt, cu_h, (float)((int)E(G->self)->spawnflags & (int)1.0f));
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->count > 0.0f);
		}
		if (!(t0 && QF(t1))) continue;
		// self.count -= cu_h;
		QSETF(G->self, fld::count, 809233, E(G->self)->count - cu_h);
	}
	// }
	// if (self.cu_target4 == cu_string_null) return;
	if (QCPP_SEQ(E(G->self)->cu_target4, G->cu_string_null))
	{
		QCPP_LEAVE(); return;
	}
	// cu_tgt = world; while(1) {
	cu_tgt = G->world;
	// cu_tgt = find(cu_tgt,targetname,self.cu_target4); if (!cu_tgt) break;
	for (;;)
	{
		QCPP_LOOP(4);
		cu_tgt = QBUILTINI(qb::find, cu_tgt, fld::targetname, QF(E(G->self)->cu_target4));
		if (!cu_tgt)
		{
			// }
			QCPP_LEAVE(); return;
		}
		// if (cu_T_Heal(cu_tgt, cu_h, (self.spawnflags & 1)) && self.count > 0)
		t0 = qc::cu_T_Heal(cu_tgt, cu_h, (float)((int)E(G->self)->spawnflags & (int)1.0f));
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(G->self)->count > 0.0f);
		}
		if (!(t0 && QF(t1))) continue;
		// self.count -= cu_h;
		QSETF(G->self, fld::count, 809263, E(G->self)->count - cu_h);
	}
	// }
}

// copper/cu_misc.qc:285
void cu_target_heal_use ()
{
	QCPP_ENTERF(22613, 4);
	float t0, t1;
	// if (self.cu_customflags & cu_CFL_LOCKED)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.count == 0)
	if (E(G->self)->count == 0.0f)
	{
		// return; // we're dry
		QCPP_LEAVE(); return;
	}
	// cu_playercount_convert(cu_strength);
	qc::cu_playercount_convert(fld::cu_strength);
	// if (!self.state)
	if (!QI(E(G->self)->state))
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 809280, 1.0f);
		// if ((self.spawnflags & 8) && cu_activator.health >= 0 && cu_activator.max_health)
		t0 = (float)((int)E(G->self)->spawnflags & (int)8.0f);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->cu_activator)->health >= 0.0f;
		}
		t0 = t0 && t1;
		if (t0 && E(G->cu_activator)->max_health)
		{
			// cu_target_heal_setmax();
			qc::cu_target_heal_setmax();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_target_heal_do();
	qc::cu_target_heal_do();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_heal (0.75 0.25 0) (-8 -8 -8) (8 8 8) OVERHEAL PLAYER_ONLY TRIGGER_FIRST AUTO_AMT
Heals activator for 'healamount' when triggered. Use for healing pools, first aid dispensers, etc.
If it has any targets, it heals them instead, even doors and buttons. This will not reset 'dead' doors or buttons with a wait of -1.

Spawnflags:
OVERHEAL	will ignore target's max_health when healing
PLAYER_ONLY	will ignore any targets or activators which aren't clients
TRIGGER_FIRST	will treat its first trigger as an activation, then work normally after
AUTO_AMT	if trigger_first, will choose 'count' based on how much health the activator needs when first triggered, for dirty lazy automatic game balance

Keyvalues:
"healamount" amount to heal per use, default 5
"count" expire after healing this much in total, default -1 (never)
"strength" count will be multiplied by this much, default 1. -4 for the number of players.
  "lip" if auto, never set count less than this much, defaults to healamount
  "max_health" if auto, never set count to heal *target* above this much
*/
// copper/cu_misc.qc:349
void cu_target_heal ()
{
	QCPP_ENTERF(22614, 3);
	// if (self.healamount <= 0)
	if (E(G->self)->healamount <= 0.0f)
	{
		// self.healamount = 5;
		QSETF(G->self, fld::healamount, 809299, 5.0f);
	}
	// if (!self.count)
	if (!QI(E(G->self)->count))
	{
		// self.count = -1;
		QSETF(G->self, fld::count, 809303, -1.0f);
	}
	// if (!(self.spawnflags & 4))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)4.0f)))
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 809308, 1.0f);
	}
	// if (!self.cu_strength)
	if (!QI(E(G->self)->cu_strength))
	{
		// self.cu_strength = 1;
		QSETF(G->self, fld::cu_strength, 809312, 1.0f);
	}
	// if (self.spawnflags & 8)
	if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		// if (!self.lip) self.lip = self.healamount;
		if (!QI(E(G->self)->lip))
		{
			QSETF(G->self, fld::lip, 809321, E(G->self)->healamount);
		}
		// self.use = cu_target_heal_use;
	}
	QSETI(G->self, fld::use, 809323, G->cu_target_heal_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:371
void cu_target_kill_remove (int cu_t)
{
	QCPP_ENTERF(22615, 4);
	float t0, t1;
	// if ((self.spawnflags & 1) == 0)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) == 0.0f)
	{
		// cu_RemoveTarget(cu_t);
		qc::cu_RemoveTarget(cu_t);
		// return;
		QCPP_LEAVE(); return;
	}
	// if ((cu_t.flags & cu_FL_MONSTER) && (cu_t.deadflag == cu_DEAD_NO))
	t0 = (float)((int)E(cu_t)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(cu_t)->deadflag == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// cu_T_Damage(cu_t, cu_activator, self, cu_t.health + 20, cu_DMGTYPE_SCRIPT);
		qc::cu_T_Damage(cu_t, G->cu_activator, G->self, E(cu_t)->health + 20.0f, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_t.cu_customflags & cu_CFL_SPAWNER)
	if ((float)((int)E(cu_t)->cu_customflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// while (cu_t.count > 0)
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(cu_t)->count > 0.0f)) break;
			// killed_monsters = killed_monsters + 1;
			G->killed_monsters = G->killed_monsters + 1.0f;
			// WriteByte (cu_MSG_ALL, cu_SVC_KILLEDMONSTER);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
			// cu_t.count -= 1;
			QSETF(cu_t, fld::count, 809363, E(cu_t)->count - 1.0f);
		}
		// }
		// remove(cu_t);
		QBUILTIN(qb::remove, cu_t);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_RemoveTarget(cu_t);
	qc::cu_RemoveTarget(cu_t);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:398
void cu_target_kill_rando ()
{
	QCPP_ENTERF(22616, 1);
	float cu_randy, t0, t1;
	int cu_t;
	// cu_SUB_CountTargets();
	qc::cu_SUB_CountTargets();
	// self.cu_cnt += self.frags;
	t0 = E(G->self)->cu_cnt + E(G->self)->frags;
	t1 = QF(QCPP_ADDRESS(G->self, fld::cu_cnt, 809376));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (!self.cu_cnt) return;
	if (!QI(E(G->self)->cu_cnt))
	{
		QCPP_LEAVE(); return;
	}
	// cu_randy = ceil( random() * self.cu_cnt );
	F(OFS_RETURN) = qbi::random();
	cu_randy = qbi::ceil(F(OFS_RETURN) * E(G->self)->cu_cnt);
	// cu_t = world;
	cu_t = G->world;
	// if (self.target != cu_string_null) while ( cu_randy > 0 )
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cu_randy > 0.0f)) break;
			// cu_t = find (cu_t, targetname, self.target);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->target));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// if (!cu_t && self.cu_target2 != cu_string_null) while ( cu_randy > 0 )
	t0 = QCPP_ENOT(cu_t);
	if (QI(t0))
	{
		t1 = QCPP_SNE(E(G->self)->cu_target2, G->cu_string_null);
	}
	if (t0 && t1)
	{
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cu_randy > 0.0f)) break;
			// cu_t = find (cu_t, targetname, self.cu_target2);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->cu_target2));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// if (!cu_t && self.cu_target3 != cu_string_null) while ( cu_randy > 0 )
	t0 = QCPP_ENOT(cu_t);
	if (QI(t0))
	{
		t1 = QCPP_SNE(E(G->self)->cu_target3, G->cu_string_null);
	}
	if (t0 && t1)
	{
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cu_randy > 0.0f)) break;
			// cu_t = find (cu_t, targetname, self.cu_target3);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->cu_target3));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// if (!cu_t && self.cu_target4 != cu_string_null) while ( cu_randy > 0 )
	t0 = QCPP_ENOT(cu_t);
	if (QI(t0))
	{
		t1 = QCPP_SNE(E(G->self)->cu_target4, G->cu_string_null);
	}
	if (t0 && t1)
	{
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cu_randy > 0.0f)) break;
			// cu_t = find (cu_t, targetname, self.cu_target4);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->cu_target4));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// if (!cu_t && self.killtarget != cu_string_null) while ( cu_randy > 0 )
	t0 = QCPP_ENOT(cu_t);
	if (QI(t0))
	{
		t1 = QCPP_SNE(E(G->self)->killtarget, G->cu_string_null);
	}
	if (t0 && t1)
	{
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cu_randy > 0.0f)) break;
			// cu_t = find (cu_t, targetname, self.killtarget);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->killtarget));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_randy = cu_randy - 1;
			cu_randy = cu_randy - 1.0f;
		}
		// }
	}
	// cu_target_kill_remove(cu_t);
	qc::cu_target_kill_remove(cu_t);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:445
void cu_target_kill_go ()
{
	QCPP_ENTERF(22617, 4);
	int cu_t;
	// if (self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_target_kill_rando();
		qc::cu_target_kill_rando();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target != cu_string_null) {
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world;
		// cu_t = find(cu_t, targetname, self.target);
		for (;;)
		{
			QCPP_LOOP(4);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->target));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove(cu_t);
		}
		// } while ( 1 );
	}
	// if (self.cu_target2 != cu_string_null) {
	if (QI(QCPP_SNE(E(G->self)->cu_target2, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world;
		// cu_t = find(cu_t, targetname, self.cu_target2);
		for (;;)
		{
			QCPP_LOOP(4);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->cu_target2));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove(cu_t);
		}
		// } while ( 1 );
	}
	// if (self.cu_target3 != cu_string_null) {
	if (QI(QCPP_SNE(E(G->self)->cu_target3, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world;
		// cu_t = find(cu_t, targetname, self.cu_target3);
		for (;;)
		{
			QCPP_LOOP(4);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->cu_target3));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove(cu_t);
		}
		// } while ( 1 );
	}
	// if (self.cu_target4 != cu_string_null) {
	if (QI(QCPP_SNE(E(G->self)->cu_target4, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world;
		// cu_t = find(cu_t, targetname, self.cu_target4);
		for (;;)
		{
			QCPP_LOOP(4);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->cu_target4));
			// if (!cu_t) break;
			if (!cu_t)
			{
				break;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove(cu_t);
		}
		// } while ( 1 );
	}
	// if (self.killtarget != cu_string_null) {
	if (QI(QCPP_SNE(E(G->self)->killtarget, G->cu_string_null)))
	{
		// cu_t = world;
		cu_t = G->world;
		// cu_t = find(cu_t, targetname, self.killtarget);
		for (;;)
		{
			QCPP_LOOP(4);
			cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, QF(E(G->self)->killtarget));
			// if (!cu_t) break;
			if (!cu_t)
			{
				// }
				QCPP_LEAVE(); return;
			}
			// cu_target_kill_remove (cu_t);
			qc::cu_target_kill_remove(cu_t);
		}
		// } while ( 1 );
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:498
void cu_target_kill_use ()
{
	QCPP_ENTERF(22618, 2);
	int cu_killer;
	// if (!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// cu_target_kill_go();
		qc::cu_target_kill_go();
		// return;
		QCPP_LEAVE(); return;
	}
	// entity cu_killer = spawn();
	cu_killer = QBUILTINI(qb::spawn);
	// cu_SUB_CopyTargets(cu_killer);
	qc::cu_SUB_CopyTargets(cu_killer);
	// cu_killer.think = cu_target_kill_go;
	QSETI(cu_killer, fld::think, 809557, G->cu_target_kill_go);
	// cu_killer.nextthink = time + self.delay;
	QSETF(cu_killer, fld::nextthink, 809561, G->time + E(G->self)->delay);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_kill (0.75 0.5 0) (-8 -8 -8) (8 8 8) MURDER RANDOM
Kills ALL of its targets (1-4) as well as killtargets when triggered. for targets you really don't like.

"delay" wait before killing

MURDER	monsters are damaged to death, and spawners will credit unspawned kills
RANDOM	randomly kill only one target out of all of them
*/
// copper/cu_misc.qc:534
void cu_target_kill ()
{
	QCPP_ENTERF(22619, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = cu_target_kill_use;
	QSETI(G->self, fld::use, 809568, G->cu_target_kill_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:542
void cu_toggle_autosave ()
{
	QCPP_ENTERF(22620, 2);
	float cu_printed;
	int cu_e;
	// entity cu_e = world;
	cu_e = G->world;
	// float cu_printed = cu_FALSE;
	cu_printed = 0.0f;
	// cu_e = find(cu_e, classname, "target_autosave");
s809573:
	QCPP_LOOP(4);
	cu_e = QBUILTINI(qb::find, cu_e, fld::classname, QSTR(76004, "target_autosave"));
	// if (!cu_e) break;
	if (!cu_e)
	{
		// }
		QCPP_LEAVE(); return;
	}
	// if (cu_e.use == cu_target_autosave_use)
	if (E(cu_e)->use == G->cu_target_autosave_use)
	{
		// cu_e.use = cu_SUB_Null;
		QSETI(cu_e, fld::use, 809583, G->cu_SUB_Null);
		// if (!cu_printed)
		if (!QI(cu_printed))
		{
			// bprint("Autosaves disabled\n");
			QBUILTIN(qb::bprint, QSTR(76005, "Autosaves disabled\n"));
			// cu_printed = cu_TRUE;
			cu_printed = G->TRUE_;
		}
		// } else {
		// cu_e.use = cu_target_autosave_use;
	}
	else
	{
		QSETI(cu_e, fld::use, 809590, G->cu_target_autosave_use);
		// if (!cu_printed)
		if (!QI(cu_printed))
		{
			// bprint("Autosaves reenabled\n");
			QBUILTIN(qb::bprint, QSTR(76006, "Autosaves reenabled\n"));
			// cu_printed = cu_TRUE;
			cu_printed = G->TRUE_;
		}
		// } while (cu_e != world);
	}
	if (cu_e != G->world) goto s809573;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:570
void cu_target_autosave_use ()
{
	QCPP_ENTERF(22621, 3);
	// if (time < self.cu_pain_finished)
	if (G->time < E(G->self)->cu_pain_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_pain_finished = time + 0.5; // fix for juzley double autosaving, the numpty
	QSETF(G->self, fld::cu_pain_finished, 809604, G->time + 0.5f);
	// if (self.enemy)
	if (E(G->self)->enemy)
	{
		// cu_activator = self.enemy;
		G->cu_activator = E(G->self)->enemy;
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 809609, G->world);
	}
	// if (cu_activator.classname != "player") return;
	if (QI(QCPP_SNE(E(G->cu_activator)->classname, QSTR(53483, "player"))))
	{
		QCPP_LEAVE(); return;
	}
	// if (time < 2) // make sure an autosave fired from a player start doesn't happen too early
	if (G->time < 2.0f)
	{
		// if (serverflags & cu_SVFL_RESPAWNING)
		if ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
		{
			// dprint("RESPAWNING flag set, skipping autosave\n");
			QBUILTIN(qb::dprint, QSTR(76007, "RESPAWNING flag set, skipping autosave\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// self.enemy = cu_activator;
		QSETI(G->self, fld::enemy, 809623, G->cu_activator);
		// self.think = cu_target_autosave_use;
		QSETI(G->self, fld::think, 809625, G->cu_target_autosave_use);
		// self.nextthink = 2;
		QSETF(G->self, fld::nextthink, 809627, 2.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(cu_activator, cu_CHAN_VOICE, "misc/sav.wav", 1.0, cu_ATTN_NORM);
	qc::sound(G->cu_activator, G->VR_ATT_DAGGER_, QSTR(76008, "misc/sav.wav"), 1.0f, G->TRUE_);
	// cu_autosave(cu_activator, self.message);
	qc::cu_autosave(G->cu_activator, QI(QF(E(G->self)->message)));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_autosave (1 .0 .5) (-8 -8 -8) (8 8 8)
Saves the game when triggered by a player. Never appears in multiplayer. 
the bprint tends to stomp any other prints on screen in most quake clients, so use a delayed trigger_relay if you fire this from an important pickup/trigger_counter/something else that puts text on screen more important than the autosave blurb.

Keys:
"message" change save file name, defaults to 'auto'
*/
// copper/cu_misc.qc:613
void cu_target_autosave ()
{
	QCPP_ENTERF(22622, 2);
	float t0;
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWN_COOPONLY) | cu_SPAWN_NOTCOOP;
	F(OFS_RETURN) = qc::cu_not(E(G->self)->spawnflags, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	QSETF(G->self, fld::spawnflags, 809649, (float)((int)F(OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.message == cu_string_null)
	if (QCPP_SEQ(E(G->self)->message, G->cu_string_null))
	{
		// self.message = "auto";
		QSETI(G->self, fld::message, 809658, QSTR(57321, "auto"));
	}
	// precache_sound2("misc/sav.wav");
	QBUILTIN(qb::precache_sound2, QSTR(76008, "misc/sav.wav"));
	// self.use = cu_target_autosave_use;
	QSETI(G->self, fld::use, 809662, G->cu_target_autosave_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:637
void cu_lavaball_touch ()
{
	QCPP_ENTERF(22623, 1);
	float t0;
	// if (cu_CheckProjectilePassthru()) return cu_FALSE;
	t0 = qc::cu_CheckProjectilePassthru() != 0.0f;
	if (QI(t0))
	{
		I(OFS_RETURN) = I(616); QCPP_LEAVE(); return;
	}
	// if (other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// sound (self, cu_CHAN_WEAPON, "zombie/z_hit.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self, G->TRUE_, QSTR(55623, "zombie/z_hit.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// cu_T_Damage (other, self, self, self.dmg, cu_DMGTYPE_LAVA);
		qc::cu_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_DONE(); return;
}

// copper/cu_misc.qc:648
void cu_lavaball_fly ()
{
	QCPP_ENTERF(22624, 4);
	int cu_fireball;
	glm::vec3 cu_vel;
	// cu_vel = self.movedir * self.speed;
	cu_vel = E(G->self)->movedir * E(G->self)->speed;
	// cu_vel_x += cu_crandom() * self.mangle_x;
	F(OFS_RETURN) = qc::cu_crandom();
	cu_vel.x = cu_vel.x + (F(OFS_RETURN) * E(G->self)->mangle.x);
	// cu_vel_y += cu_crandom() * self.mangle_y;
	F(OFS_RETURN) = qc::cu_crandom();
	cu_vel.y = cu_vel.y + (F(OFS_RETURN) * E(G->self)->mangle.y);
	// cu_vel_z += cu_crandom() * self.mangle_z;
	F(OFS_RETURN) = qc::cu_crandom();
	cu_vel.z = cu_vel.z + (F(OFS_RETURN) * E(G->self)->mangle.z);
	// cu_fireball = cu_launch_lavamissile(self.origin, cu_vel);
	cu_fireball = qc::cu_launch_lavamissile(E(G->self)->origin, cu_vel);
	// cu_fireball.movetype = cu_MOVETYPE_TOSS;
	QSETF(cu_fireball, fld::movetype, 809706, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// cu_fireball.classname = "fireball";
	QSETI(cu_fireball, fld::classname, 809708, QSTR(55310, "fireball"));
	// if (!(self.spawnflags & 4))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)4.0f)))
	{
		// cu_fireball.touch = cu_lavaball_touch;
		QSETI(cu_fireball, fld::touch, 809713, G->cu_lavaball_touch);
	}
	// cu_fireball.dmg = self.dmg;
	QSETF(cu_fireball, fld::dmg, 809716, E(G->self)->dmg);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:667
void cu_lavaball_toggle ()
{
	QCPP_ENTERF(22625, 6);
	float t0;
	// self.state = !self.state;
	QSETF(G->self, fld::state, 809721, !E(G->self)->state);
	// if (!self.state)
	if (!QI(E(G->self)->state))
	{
		// self.nextthink = 0;
		QSETF(G->self, fld::nextthink, 809725, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = cu_lavaball_idle;
	QSETI(G->self, fld::think, 809728, G->cu_lavaball_idle);
	// self.nextthink = time + self.delay + random() * self.cu_rand;
	t0 = G->time + E(G->self)->delay;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->healamount);
	QSETF(G->self, fld::nextthink, 809736, t0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:679
void cu_lavaball_use ()
{
	QCPP_ENTERF(22626, 3);
	float t0;
	// self.nextthink = time + self.delay + random() * self.cu_rand;
	t0 = G->time + E(G->self)->delay;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->healamount);
	QSETF(G->self, fld::nextthink, 809745, t0);
	// self.think = cu_lavaball_fly;
	QSETI(G->self, fld::think, 809747, G->cu_lavaball_fly);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:685
void cu_lavaball_idle ()
{
	QCPP_ENTERF(22627, 1);
	float t0;
	// cu_lavaball_fly();
	qc::cu_lavaball_fly();
	// self.nextthink = time + self.wait + random() * self.cu_rand;
	t0 = G->time + E(G->self)->wait;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->healamount);
	QSETF(G->self, fld::nextthink, 809757, t0);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED misc_fireball (0 .5 .8) (-8 -8 -8) (8 8 8) START_OFF BURST EXPLODE
Lavaball Launcher.
Fires randomly. Trigger to turn on/off. 

"wait" min pause between balls
"rand" max extra pause between balls (total pause is 'wait' + 'rand' * random())
"speed" launch velocity, defaults to 1000
"movedir" launch direction, defaults to straight up (0 0 1)
"mangle" amount of randomness to apply to velocity (x, y, z)
"dmg" damage on contact, default 20

Spawnflags
START_OFF start off
BURST fires "delay" seconds after being triggered
EXPLODE blow up on contact, does 'dmg' damage (default 20)
*/
// copper/cu_misc.qc:725
void cu_misc_fireball ()
{
	QCPP_ENTERF(22628, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_model ("progs/lavaball.mdl");
	QBUILTIN(qb::precache_model, QSTR(56721, "progs/lavaball.mdl"));
	// self.classname = "fireball";
	QSETI(G->self, fld::classname, 809766, QSTR(55310, "fireball"));
	// self.wait = cu_zeroconvertdefault(self.wait, 3);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->wait, 3.0f);
	QSETF(G->self, fld::wait, 809771, F(OFS_RETURN));
	// self.cu_rand = cu_zeroconvertdefault(self.cu_rand, 5);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->healamount, 5.0f);
	QSETF(G->self, fld::healamount, 809776, F(OFS_RETURN));
	// self.dmg = cu_zeroconvertdefault(self.dmg, 20);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 20.0f);
	QSETF(G->self, fld::dmg, 809781, F(OFS_RETURN));
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ(E(G->self)->targetname, G->cu_string_null))
	{
		// self.think = cu_lavaball_idle;
		QSETI(G->self, fld::think, 809786, G->cu_lavaball_idle);
		// self.nextthink = time + self.delay + (random() * self.cu_rand);
		t0 = G->time + E(G->self)->delay;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->healamount);
		QSETF(G->self, fld::nextthink, 809794, t0);
		// else // targeted
		// if (self.spawnflags & 2) // fire on trigger
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.use = cu_lavaball_use;
		QSETI(G->self, fld::use, 809801, G->cu_lavaball_use);
		// else      // toggle on trigger
		// self.state = (self.spawnflags & 1);
	}
	else
	{
		QSETF(G->self, fld::state, 809806, (float)((int)E(G->self)->spawnflags & (int)1.0f));
		// self.use = cu_lavaball_toggle;
		QSETI(G->self, fld::use, 809808, G->cu_lavaball_toggle);
		// cu_lavaball_toggle();
		qc::cu_lavaball_toggle();
		// if (self.mangle == cu_VEC_ORIGIN)
	}
	if (qveq(E(G->self)->mangle, G->VEC_ORIGIN_))
	{
		// self.mangle = '50 50 100';
		QSETV3(G->self, fld::mangle, 809814, glm::vec3(50.0f, 50.0f, 100.0f));
	}
	// if (self.movedir == cu_VEC_ORIGIN)
	if (qveq(E(G->self)->movedir, G->VEC_ORIGIN_))
	{
		// self.movedir = '0 0 1';
		QSETV3(G->self, fld::movedir, 809819, glm::vec3(0.0f, 0.0f, 1.0f));
		// else
		// self.movedir = normalize(self.movedir);
	}
	else
	{
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->movedir));
		QSETV3(G->self, fld::movedir, 809824, QV(OFS_RETURN));
		// self.speed = cu_zeroconvertdefault(self.speed, 1000);
	}
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->speed, 1000.0f);
	QSETF(G->self, fld::speed, 809829, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:768
void cu_target_multiprint_use ()
{
	QCPP_ENTERF(22629, 3);
	// if ( self.message != cu_string_null )
	if (QI(QCPP_SNE(E(G->self)->message, G->cu_string_null)))
	{
		// cu_SUB_PrintMessage();
		qc::cu_SUB_PrintMessage();
		// if (!(self.spawnflags & 1))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
		{
			// sound (cu_activator, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_NORM);
			qc::sound(G->cu_activator, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
		}
		// self.message = self.noise;
		QSETI(G->self, fld::message, 809846, E(G->self)->noise);
		// self.noise = self.noise1;
		QSETI(G->self, fld::noise, 809849, E(G->self)->noise1);
		// self.noise1 = self.noise2;
		QSETI(G->self, fld::noise1, 809852, E(G->self)->noise2);
		// self.noise2 = self.noise3;
		QSETI(G->self, fld::noise2, 809855, E(G->self)->noise3);
		// self.noise3 = self.noise4;
		QSETI(G->self, fld::noise3, 809858, E(G->self)->noise4);
		// self.noise4 = cu_string_null;
		QSETI(G->self, fld::noise4, 809860, G->cu_string_null);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_multiprint (.5 .5 .5) (-8 -8 -8) (8 8 8) SILENT
This entity will print a different string every time it's triggered.  Prints "message", 
"noise", "noise1", "noise2", "noise3", then "noise4."  Once all strings are used up, it will 
fire its targets instead (so several of these can be chained if you really need that 
many prints in a row).

SILENT: Don't play the beep wav when triggered.
*/
// copper/cu_misc.qc:823
void cu_target_multiprint ()
{
	QCPP_ENTERF(22630, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = cu_target_multiprint_use;
	QSETI(G->self, fld::use, 809869, G->cu_target_multiprint_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:840
void cu_viewthing ()
{
	QCPP_ENTERF(22631, 6);
	// self.movetype = cu_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 809872, 0.0f);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 809874, 0.0f);
	// precache_model ("progs/player.mdl");
	QBUILTIN(qb::precache_model, QSTR(55482, "progs/player.mdl"));
	// setmodel (self, "progs/player.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55482, "progs/player.mdl"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_misc.qc:853
void cu_noclass ()
{
	QCPP_ENTERF(22632, 2);
	// cu_dprint3("noclass spawned at",vtos(self.origin),"\n");
	QSETV(OFS_PARM0, E(G->self)->origin);
	QCPP_BUILTIN(809883, 1, 24); // vtos
	I(OFS_PARM0) = QSTR(53878, "noclass spawned at");
	F(OFS_PARM1) = F(OFS_RETURN);
	I(OFS_PARM2) = QSTR(53510, "\n");
	QCPP_CALL(809887, 3, qct::cu_dprint3);
	// remove (self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(809889, 1, 14); // remove
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_info_null ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_null ();
	QCPP_DONEG();
}
void cu_info_notnull ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_notnull ();
	QCPP_DONEG();
}
void cu_misc_model_animate ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_model_animate ();
	QCPP_DONEG();
}
void cu_misc_model_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_model_use ();
	QCPP_DONEG();
}
void cu_misc_model ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_model ();
	QCPP_DONEG();
}
void cu_target_heal_setmax ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_heal_setmax ();
	QCPP_DONEG();
}
void cu_target_heal_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_heal_do ();
	QCPP_DONEG();
}
void cu_target_heal_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_heal_use ();
	QCPP_DONEG();
}
void cu_target_heal ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_heal ();
	QCPP_DONEG();
}
void cu_target_kill_remove ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_kill_remove (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_kill_rando ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_kill_rando ();
	QCPP_DONEG();
}
void cu_target_kill_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_kill_go ();
	QCPP_DONEG();
}
void cu_target_kill_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_kill_use ();
	QCPP_DONEG();
}
void cu_target_kill ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_kill ();
	QCPP_DONEG();
}
void cu_toggle_autosave ()
{
	float *const qg = qcvm->globals;
	qc::cu_toggle_autosave ();
	QCPP_DONEG();
}
void cu_target_autosave_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_autosave_use ();
	QCPP_DONEG();
}
void cu_target_autosave ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_autosave ();
	QCPP_DONEG();
}
void cu_lavaball_touch ()
{
	qc::cu_lavaball_touch ();
}
void cu_lavaball_fly ()
{
	float *const qg = qcvm->globals;
	qc::cu_lavaball_fly ();
	QCPP_DONEG();
}
void cu_lavaball_toggle ()
{
	float *const qg = qcvm->globals;
	qc::cu_lavaball_toggle ();
	QCPP_DONEG();
}
void cu_lavaball_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_lavaball_use ();
	QCPP_DONEG();
}
void cu_lavaball_idle ()
{
	float *const qg = qcvm->globals;
	qc::cu_lavaball_idle ();
	QCPP_DONEG();
}
void cu_misc_fireball ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_fireball ();
	QCPP_DONEG();
}
void cu_target_multiprint_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_multiprint_use ();
	QCPP_DONEG();
}
void cu_target_multiprint ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_multiprint ();
	QCPP_DONEG();
}
void cu_viewthing ()
{
	float *const qg = qcvm->globals;
	qc::cu_viewthing ();
	QCPP_DONEG();
}
void cu_noclass ()
{
	float *const qg = qcvm->globals;
	qc::cu_noclass ();
	QCPP_DONEG();
}
} // namespace qct

// The entities documented here whose spawn functions are elsewhere (TrenchBroom: fgdgen.py).
/*cu:QUAKED misc_external_map (0.6 0.7 0.8) (-4 -4 -4) (4 4 4)

"_external_map"				Specifies the filename of the .map to import.
"_external_map_classname"	What entity you want the external map to turn in to. You can use internal qbsp entity types such as "func_detail", or a regular bmodel classname like "func_wall" or "func_door".
"_external_map_angles"		Rotation for the prefab, "pitch yaw roll" format. Negative pitch is UP.
"_external_map_angle"		Short version of "_external_map_angles" for when you want to specify just a yaw rotation.
"_external_map_scale"		Scale factor for the prefab, defaults to 1. Either specify a single value or three scales, "x y z".
*/
