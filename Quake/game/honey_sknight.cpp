// honey_sknight.cpp -- the game code of QuakeC's honey_sknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
constexpr int dest = 502;
constexpr int state = 529;
constexpr int cnt = 519;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int owner = 95;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_melee = 466;
constexpr int th_missile = 465;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// honey_sknight.qc:37
void sknight_spears_do (int call)
{
	QCPP_ENTERF(8407, 5);
	int oself;
	// oself = self;
	oself = G->self;
	// self = find(world, classname, "spear");
	G->self = QBUILTINI(qb::find, G->world, fld::classname, QSTR(59881, "spear"));
	// while(self){
	for (;;)
	{
		QCPP_LOOP(1);
		if (!G->self) break;
		// call();
		QCALLD(call);
		// self = find(self, classname, "spear");
		G->self = QBUILTINI(qb::find, G->self, fld::classname, QSTR(59881, "spear"));
	}
	// }
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:50
void sknight_spears_do_if (int conditional, int call)
{
	QCPP_ENTERF(8408, 4);
	int spear, oself;
	bool t0;
	// spear = find(world, classname, "spear");
	spear = QBUILTINI(qb::find, G->world, fld::classname, QSTR(59881, "spear"));
	// oself = self;
	oself = G->self;
	// while(spear){
	for (;;)
	{
		QCPP_LOOP(1);
		if (!spear) break;
		// self = spear;
		G->self = spear;
		// if(conditional()){
		t0 = QCALLDF(conditional) != 0.0f;
		if (t0)
		{
			// call();
			QCALLD(call);
		}
		// spear = find(spear, classname, "spear");
		spear = QBUILTINI(qb::find, spear, fld::classname, QSTR(59881, "spear"));
	}
	// }
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:66
void sknight_spears_do_if_not (int conditional, int call)
{
	QCPP_ENTERF(8409, 4);
	int spear, oself;
	// spear = find(world, classname, "spear");
	spear = QBUILTINI(qb::find, G->world, fld::classname, QSTR(59881, "spear"));
	// oself = self;
	oself = G->self;
	// while(spear){
	for (;;)
	{
		QCPP_LOOP(1);
		if (!spear) break;
		// self = spear;
		G->self = spear;
		// if(conditional() == FALSE){
		QCALLD(conditional);
		if (F(OFS_RETURN) == G->cVR_OffHand)
		{
			// call();
			QCALLD(call);
		}
		// spear = find(spear, classname, "spear");
		spear = QBUILTINI(qb::find, spear, fld::classname, QSTR(59881, "spear"));
	}
	// }
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:82
float IS_PARENTED_ ()
{
	QCPP_ENTERF(8410, 3);
	int t0;
	// return (self.classname == "spear") && (self.flags = SPEAR_STATE_PARENTED);
	t0 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(59881, "spear")));
	if (t0)
	{
		QSETF(G->self, fld::flags, 398826, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	return QRET(QF(t0) && G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// honey_sknight.qc:90
glm::vec3 getSpearOffset (glm::vec3 o, glm::vec3 a, float d)
{
	QCPP_ENTERF(8411, 3);
	glm::vec3 dir;
	// a_x = a_x * -1; //Why?
	a.x = a.x * -1.0f;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// dir = normalize(v_forward) * d;
	dir = qbi::normalize(G->v_forward) * d;
	// return o + dir;
	return QRET(o + dir);
}

// honey_sknight.qc:107
void sknight_reset_spears_think2 ()
{
	QCPP_ENTERF(8412, 10);
	glm::vec3 d;
	// d = self.owner.origin + self.pos1;
	d = E(E(G->self)->owner)->origin + E(G->self)->pos1;
	// SUB_CalcMoveRotateTime(d, SKNIGHT_MOVETIME / 4 , self.pos2, SUB_Null);
	qc::SUB_CalcMoveRotateTime(d, G->SKNIGHT_MOVETIME_ / 4.0f, E(G->self)->pos2, G->SUB_Null);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:116
void sknight_reset_spears_think ()
{
	QCPP_ENTERF(8413, 8);
	glm::vec3 d;
	// d = self.owner.origin + self.pos1;
	d = E(E(G->self)->owner)->origin + E(G->self)->pos1;
	// d = getSpearOffset(d, self.pos2, -192);
	d = qc::getSpearOffset(d, E(G->self)->pos2, -192.0f);
	// SUB_CalcMoveSpline(d, self.pos2, 3 * SKNIGHT_MOVETIME / 4, 192, '0 0 0', sknight_reset_spears_think2);
	qc::SUB_CalcMoveSpline(d, E(G->self)->pos2, (3.0f * G->SKNIGHT_MOVETIME_) / 4.0f, 192.0f, glm::vec3(0.0f, 0.0f, 0.0f), G->sknight_reset_spears_think2);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:129
void sknight_reset_spears (float t)
{
	QCPP_ENTERF(8414, 3);
	// SKNIGHT_MOVETIME = t;
	G->SKNIGHT_MOVETIME_ = t;
	// sknight_spears_do(sknight_reset_spears_think);
	qc::sknight_spears_do(G->sknight_reset_spears_think);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:139
void sknight_move_spears_think ()
{
	QCPP_ENTERF(8415, 9);
	glm::vec3 d;
	// d = self.origin + self.owner.dest;
	d = E(G->self)->origin + E(E(G->self)->owner)->dest;
	// SUB_CalcMoveRotate(d, SKNIGHT_SPEED, self.angles, SUB_Null);
	qc::SUB_CalcMoveRotate(d, G->VR_THROW_MISSILE_SPEED_, E(G->self)->angles, G->SUB_Null);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:146
void sknight_move_spears (glm::vec3 offset)
{
	QCPP_ENTERF(8416, 4);
	// self.dest = offset;
	QSETV3(G->self, fld::dest, 398882, offset);
	// sknight_spears_do(sknight_move_spears_think);
	qc::sknight_spears_do(G->sknight_move_spears_think);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:156
glm::vec3 sknight_getNextSpearPos (glm::vec3 center, glm::vec3 ang)
{
	QCPP_ENTERF(8417, 2);
	glm::vec3 vx, vy, org;
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// org = center;
	org = center;
	// vx = (v_forward * SKNIGHT_RADIUS);
	vx = G->v_forward * G->QVR_VRBITS0_OFFHAND_RELOADING_;
	// vy = (v_right   * SKNIGHT_RADIUS);
	vy = G->v_right * G->QVR_VRBITS0_OFFHAND_RELOADING_;
	// org = vx + vy;// + vz;
	org = vx + vy;
	// return org + center;
	return QRET(org + center);
}

// honey_sknight.qc:171
void sknight_spears_orbit ()
{
	QCPP_ENTERF(8418, 11);
	glm::vec3 center, ang, nOrg;
	// ang = '0 0 0';
	ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// ang_y = ((self.cnt / SKNIGHT_NUMSPEARS) *360) + (time * SKNIGHT_SPEED);
	ang.y = ((E(G->self)->cnt / G->QVR_PARTICLE_PRESET_BATTERYSMOKE_) * 360.0f) + (G->time * G->VR_THROW_MISSILE_SPEED_);
	// center = self.owner.origin;
	center = E(E(G->self)->owner)->origin;
	// nOrg = sknight_getNextSpearPos(center, ang);
	nOrg = qc::sknight_getNextSpearPos(center, ang);
	// ang_y = ang_y - 90;
	ang.y = ang.y - 90.0f;
	// ang_z = 90;
	ang.z = 90.0f;
	// SUB_CalcMoveRotateTime(nOrg, 0.1, ang, sknight_spears_orbit);
	qc::SUB_CalcMoveRotateTime(nOrg, 0.100000001f, ang, G->sknight_spears_orbit);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:188
void sknight_star_attack_end_think ()
{
	QCPP_ENTERF(8419, 7);
	[[maybe_unused]] glm::vec3 ang;
	glm::vec3 dir;
	// ang = self.angles;
	ang = E(G->self)->angles;
	// dir = self.origin - self.owner.origin;
	dir = E(G->self)->origin - E(E(G->self)->owner)->origin;
	// dir = normalize(dir);
	dir = qbi::normalize(dir);
	// dir = dir * 384;
	dir = dir * 384.0f;
	// dir = dir + self.owner.origin;
	dir = dir + E(E(G->self)->owner)->origin;
	// SUB_CalcMoveRotate(dir, SKNIGHT_SPEED, self.angles, SUB_Null);
	qc::SUB_CalcMoveRotate(dir, G->VR_THROW_MISSILE_SPEED_, E(G->self)->angles, G->SUB_Null);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:203
void sknight_star_attack_end ()
{
	QCPP_ENTERF(8420, 2);
	// sknight_spears_do(sknight_star_attack_end_think);
	qc::sknight_spears_do(G->sknight_star_attack_end_think);
	// self.state = SK_STATE_DOWN;
	QSETF(G->self, fld::state, 398935, G->VR_ATT_DAGGER_);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:209
void sknight_star_attack_begin_think ()
{
	QCPP_ENTERF(8421, 12);
	glm::vec3 center, ang, nOrg;
	// ang = '0 0 0';
	ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// ang_y = ((self.cnt / SKNIGHT_NUMSPEARS) *360) + ((time + 0.9) * SKNIGHT_SPEED);
	ang.y = ((E(G->self)->cnt / G->QVR_PARTICLE_PRESET_BATTERYSMOKE_) * 360.0f) + ((G->time + 0.899999976f) * G->VR_THROW_MISSILE_SPEED_);
	// center = self.owner.origin;
	center = E(E(G->self)->owner)->origin;
	// nOrg = sknight_getNextSpearPos(center, ang);
	nOrg = qc::sknight_getNextSpearPos(center, ang);
	// ang_y = ang_y - 90;
	ang.y = ang.y - 90.0f;
	// ang_z = 90;
	ang.z = 90.0f;
	// SUB_CalcMoveRotateTime(nOrg, 1, ang, sknight_spears_orbit);
	qc::SUB_CalcMoveRotateTime(nOrg, 1.0f, ang, G->sknight_spears_orbit);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:223
void sknight_star_attack_begin ()
{
	QCPP_ENTERF(8422, 2);
	// sknight_spears_do(sknight_star_attack_begin_think);
	qc::sknight_spears_do(G->sknight_star_attack_begin_think);
	// self.state = SK_STATE_SATTACK;
	QSETF(G->self, fld::state, 398961, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:232
void sknight_setup_spears (int sknight)
{
	QCPP_ENTERF(8423, 2);
	float i;
	int spear;
	[[maybe_unused]] glm::vec3 dOrg;
	// dOrg = sknight.origin;
	dOrg = E(sknight)->origin;
	// i = 0;
	i = 0.0f;
	// while(i < SKNIGHT_NUMSPEARS){
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < G->QVR_PARTICLE_PRESET_BATTERYSMOKE_)) break;
		// spear = spawn();
		spear = QBUILTINI(qb::spawn);
		// spear.classname = "spear";
		QSETI(spear, fld::classname, 398970, QSTR(59881, "spear"));
		// spear.cnt = i;
		QSETF(spear, fld::cnt, 398972, i);
		// spear.solid = SOLID_NOT;
		QSETF(spear, fld::solid, 398974, 0.0f);
		// spear.movetype = MOVETYPE_NOCLIP;
		QSETF(spear, fld::movetype, 398976, G->FL_CLIENT_);
		// spear.owner = sknight;
		QSETI(spear, fld::owner, 398978, sknight);
		// spear.flags = SPEAR_STATE_PARENTED;
		QSETF(spear, fld::flags, 398980, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// setmodel(spear, "progs/spear.mdl");
		QBUILTIN(qb::setmodel, spear, QSTR(62961, "progs/spear.mdl"));
		// setsize(spear, '-1 -1 -34', '1 1 37');
		QBUILTIN(qb::setsize, spear, glm::vec3(-1.0f, -1.0f, -34.0f), glm::vec3(1.0f, 1.0f, 37.0f));
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// sknight_spears_do(sknight_spearpos_init);
	qc::sknight_spears_do(G->sknight_spearpos_init);
	// sknight_reset_spears(0.2);
	qc::sknight_reset_spears(0.200000003f);
	// };
	QCPP_LEAVE(); return;
}

// honey_sknight.qc:266
void sknight_die ()
{
	QCPP_ENTERF(8424, 3);
	// if(self.health < -40)
	if (E(G->self)->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_hellkn.mdl", self.health);
		qc::ThrowHead(QSTR(53710, "progs/h_hellkn.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// }else{
		// sound(self, CHAN_VOICE, "hknight/death1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55562, "hknight/death1.wav"), 1.0f, G->TRUE_);
		// self.think = SUB_Null;
	}
	QSETI(G->self, fld::think, 399024, G->SUB_Null);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 399026, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_sknight (1 0 0) (-16 -16 -24) (16 16 40)
    Only one per level please!
*/
// honey_sknight.qc:288
void monster_sknight ()
{
	QCPP_ENTERF(8425, 2);
	float t0, t1;
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model2("progs/hknight.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55472, "progs/hknight.mdl"));
	// precache_model2("progs/k_spike.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55560, "progs/k_spike.mdl"));
	// precache_model2("progs/h_hellkn.mdl");
	QBUILTIN(qb::precache_model2, QSTR(53710, "progs/h_hellkn.mdl"));
	// precache_model2("progs/spear.mdl");
	QBUILTIN(qb::precache_model2, QSTR(62961, "progs/spear.mdl"));
	// precache_model2("progs/s_light.spr");
	QBUILTIN(qb::precache_model2, QSTR(56718, "progs/s_light.spr"));
	// precache_model2("progs/s_bubble.spr");
	QBUILTIN(qb::precache_model2, QSTR(56742, "progs/s_bubble.spr"));
	// precache_sound2("hknight/attack1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55561, "hknight/attack1.wav"));
	// precache_sound2("hknight/death1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55562, "hknight/death1.wav"));
	// precache_sound2("hknight/pain1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55563, "hknight/pain1.wav"));
	// precache_sound2("hknight/sight1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53639, "hknight/sight1.wav"));
	// precache_sound("hknight/hit.wav");        // used by C code, so don't sound2
	QBUILTIN(qb::precache_sound, QSTR(55564, "hknight/hit.wav"));
	// precache_sound2("hknight/slash1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55565, "hknight/slash1.wav"));
	// precache_sound2("hknight/idle.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55566, "hknight/idle.wav"));
	// precache_sound2("hknight/grunt.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55567, "hknight/grunt.wav"));
	// precache_sound("knight/sword1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54513, "knight/sword1.wav"));
	// precache_sound("knight/sword2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54237, "knight/sword2.wav"));
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE && !self.cnt){
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(G->self)->cnt;
	}
	if (t0 && t1)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 399074, -1.0f);
	}
	// self.health = 250;
	QSETF(G->self, fld::health, 399076, 250.0f);
	// self.th_stand = hknight_stand1;
	QSETI(G->self, fld::th_stand, 399078, G->hknight_stand1);
	// self.th_walk = SUB_Null;
	QSETI(G->self, fld::th_walk, 399080, G->SUB_Null);
	// self.th_run = hknight_run1;
	QSETI(G->self, fld::th_run, 399082, G->hknight_run1);
	// self.th_melee = SUB_Null;
	QSETI(G->self, fld::th_melee, 399084, G->SUB_Null);
	// self.th_missile = hknight_magicc1;
	QSETI(G->self, fld::th_missile, 399086, G->hknight_magicc1);
	// self.th_pain = SUB_NullPain;
	QSETI(G->self, fld::th_pain, 399088, G->SUB_NullPain);
	// self.th_die = hknight_die;
	QSETI(G->self, fld::th_die, 399090, G->hknight_die);
	// self.state = SK_STATE_SLEEPING;
	QSETF(G->self, fld::state, 399092, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// sknight_setup_spears(self);
	qc::sknight_setup_spears(G->self);
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 399096, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(self.targetname != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->targetname, I(616))))
	{
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// self.movetype = MOVETYPE_STEP;
		QSETF(G->self, fld::movetype, 399102, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.use = flymonster_start;
		QSETI(G->self, fld::use, 399104, G->flymonster_start);
		// else
		// flymonster_start();
	}
	else
	{
		qc::flymonster_start();
		// setmodel(self, "progs/hknight.mdl");
	}
	QBUILTIN(qb::setmodel, G->self, QSTR(55472, "progs/hknight.mdl"));
	// setsize(self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void sknight_spears_do ()
{
	float *const qg = qcvm->globals;
	qc::sknight_spears_do (I(OFS_PARM0));
	QCPP_DONEG();
}
void sknight_spears_do_if ()
{
	float *const qg = qcvm->globals;
	qc::sknight_spears_do_if (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void sknight_spears_do_if_not ()
{
	float *const qg = qcvm->globals;
	qc::sknight_spears_do_if_not (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void IS_PARENTED_ ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::IS_PARENTED_ ();
}
void getSpearOffset ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::getSpearOffset (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void sknight_reset_spears_think2 ()
{
	float *const qg = qcvm->globals;
	qc::sknight_reset_spears_think2 ();
	QCPP_DONEG();
}
void sknight_reset_spears_think ()
{
	float *const qg = qcvm->globals;
	qc::sknight_reset_spears_think ();
	QCPP_DONEG();
}
void sknight_reset_spears ()
{
	float *const qg = qcvm->globals;
	qc::sknight_reset_spears (F(OFS_PARM0));
	QCPP_DONEG();
}
void sknight_move_spears_think ()
{
	float *const qg = qcvm->globals;
	qc::sknight_move_spears_think ();
	QCPP_DONEG();
}
void sknight_move_spears ()
{
	float *const qg = qcvm->globals;
	qc::sknight_move_spears (QV(OFS_PARM0));
	QCPP_DONEG();
}
void sknight_getNextSpearPos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::sknight_getNextSpearPos (QV(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void sknight_spears_orbit ()
{
	float *const qg = qcvm->globals;
	qc::sknight_spears_orbit ();
	QCPP_DONEG();
}
void sknight_star_attack_end_think ()
{
	float *const qg = qcvm->globals;
	qc::sknight_star_attack_end_think ();
	QCPP_DONEG();
}
void sknight_star_attack_end ()
{
	float *const qg = qcvm->globals;
	qc::sknight_star_attack_end ();
	QCPP_DONEG();
}
void sknight_star_attack_begin_think ()
{
	float *const qg = qcvm->globals;
	qc::sknight_star_attack_begin_think ();
	QCPP_DONEG();
}
void sknight_star_attack_begin ()
{
	float *const qg = qcvm->globals;
	qc::sknight_star_attack_begin ();
	QCPP_DONEG();
}
void sknight_setup_spears ()
{
	float *const qg = qcvm->globals;
	qc::sknight_setup_spears (I(OFS_PARM0));
	QCPP_DONEG();
}
void sknight_die ()
{
	float *const qg = qcvm->globals;
	qc::sknight_die ();
	QCPP_DONEG();
}
void monster_sknight ()
{
	float *const qg = qcvm->globals;
	qc::monster_sknight ();
	QCPP_DONEG();
}
} // namespace qct
