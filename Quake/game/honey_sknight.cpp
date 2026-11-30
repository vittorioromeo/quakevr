// honey_sknight.cpp -- the game code of QuakeC's honey_sknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "gview/honey_sknight.h"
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int sknight_spears_do = 8407;
constexpr int sknight_spears_do_if = 8408;
constexpr int sknight_spears_do_if_not = 8409;
constexpr int IS_PARENTED = 8410;
constexpr int getSpearOffset = 8411;
constexpr int sknight_reset_spears_think2 = 8412;
constexpr int sknight_reset_spears_think = 8413;
constexpr int sknight_reset_spears = 8414;
constexpr int sknight_move_spears_think = 8415;
constexpr int sknight_move_spears = 8416;
constexpr int sknight_getNextSpearPos = 8417;
constexpr int sknight_spears_orbit = 8418;
constexpr int sknight_star_attack_end_think = 8419;
constexpr int sknight_star_attack_end = 8420;
constexpr int sknight_star_attack_begin_think = 8421;
constexpr int sknight_star_attack_begin = 8422;
constexpr int sknight_setup_spears = 8423;
constexpr int sknight_die = 8424;
constexpr int monster_sknight = 8425;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_sknight.qc:37
void sknight_spears_do (int call)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spears_do, 5);
	int oself;
	// oself = self;
	oself = G->self.ofs ();
	// self = find(world, classname, "spear");
	G->self = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(59881, "spear")));
	// while(self){
	for (;;)
	{
		frame.loop (1);
		if (!G->self) break;
		// call();
		QCALLD(call);
		// self = find(self, classname, "spear");
		G->self = Ent (QBUILTINI(qb::find, G->self, fld::classname, QSTR(59881, "spear")));
	}
	// }
	// self = oself;
	G->self = Ent (oself);
	// };
}

// honey_sknight.qc:50
void sknight_spears_do_if (int conditional, int call)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spears_do_if, 4);
	int spear, oself;
	bool t0;
	// spear = find(world, classname, "spear");
	spear = QBUILTINI(qb::find, G->world, fld::classname, QSTR(59881, "spear"));
	// oself = self;
	oself = G->self.ofs ();
	// while(spear){
	for (;;)
	{
		frame.loop (1);
		if (!spear) break;
		// self = spear;
		G->self = Ent (spear);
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
	G->self = Ent (oself);
	// };
}

// honey_sknight.qc:66
void sknight_spears_do_if_not (int conditional, int call)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spears_do_if_not, 4);
	int spear, oself;
	// spear = find(world, classname, "spear");
	spear = QBUILTINI(qb::find, G->world, fld::classname, QSTR(59881, "spear"));
	// oself = self;
	oself = G->self.ofs ();
	// while(spear){
	for (;;)
	{
		frame.loop (1);
		if (!spear) break;
		// self = spear;
		G->self = Ent (spear);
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
	G->self = Ent (oself);
	// };
}

// honey_sknight.qc:82
float IS_PARENTED_ ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::IS_PARENTED, 3);
	const Ent self = game::self ();
	int t0;
	// return (self.classname == "spear") && (self.flags = SPEAR_STATE_PARENTED);
	t0 = QI(QCPP_SEQ(self->classname, QSTR(59881, "spear")));
	if (t0)
	{
		self.set (&qfields::flags, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	return QF(t0) && G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// honey_sknight.qc:90
glm::vec3 getSpearOffset (glm::vec3 o, glm::vec3 a, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getSpearOffset, 3);
	glm::vec3 dir;
	// a_x = a_x * -1; //Why?
	a.x = a.x * -1.0f;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// dir = normalize(v_forward) * d;
	dir = qbi::normalize(G->v_forward) * d;
	// return o + dir;
	return o + dir;
}

// honey_sknight.qc:107
void sknight_reset_spears_think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_reset_spears_think2, 10);
	const Ent self = game::self ();
	glm::vec3 d;
	// d = self.owner.origin + self.pos1;
	d = E(self->owner)->origin + self->pos1;
	// SUB_CalcMoveRotateTime(d, SKNIGHT_MOVETIME / 4 , self.pos2, SUB_Null);
	qc::SUB_CalcMoveRotateTime(d, G->SKNIGHT_MOVETIME_ / 4.0f, self->pos2, G->SUB_Null.num ());
	// }
}

// honey_sknight.qc:116
void sknight_reset_spears_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_reset_spears_think, 8);
	const Ent self = game::self ();
	glm::vec3 d;
	// d = self.owner.origin + self.pos1;
	d = E(self->owner)->origin + self->pos1;
	// d = getSpearOffset(d, self.pos2, -192);
	d = qc::getSpearOffset(d, self->pos2, -192.0f);
	// SUB_CalcMoveSpline(d, self.pos2, 3 * SKNIGHT_MOVETIME / 4, 192, '0 0 0', sknight_reset_spears_think2);
	qc::SUB_CalcMoveSpline(d, self->pos2, (3.0f * G->SKNIGHT_MOVETIME_) / 4.0f, 192.0f, glm::vec3(0.0f, 0.0f, 0.0f), G->sknight_reset_spears_think2.num ());
	// }
}

// honey_sknight.qc:129
void sknight_reset_spears (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_reset_spears, 3);
	// SKNIGHT_MOVETIME = t;
	G->SKNIGHT_MOVETIME_ = t;
	// sknight_spears_do(sknight_reset_spears_think);
	qc::sknight_spears_do(G->sknight_reset_spears_think.num ());
	// }
}

// honey_sknight.qc:139
void sknight_move_spears_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_move_spears_think, 9);
	const Ent self = game::self ();
	glm::vec3 d;
	// d = self.origin + self.owner.dest;
	d = self->origin + E(self->owner)->dest;
	// SUB_CalcMoveRotate(d, SKNIGHT_SPEED, self.angles, SUB_Null);
	qc::SUB_CalcMoveRotate(d, G->VR_THROW_MISSILE_SPEED_, self->angles, G->SUB_Null.num ());
	// }
}

// honey_sknight.qc:146
void sknight_move_spears (glm::vec3 offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_move_spears, 4);
	const Ent self = game::self ();
	// self.dest = offset;
	self.set (&qfields::dest, offset);
	// sknight_spears_do(sknight_move_spears_think);
	qc::sknight_spears_do(G->sknight_move_spears_think.num ());
	// }
}

// honey_sknight.qc:156
glm::vec3 sknight_getNextSpearPos (glm::vec3 center, glm::vec3 ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_getNextSpearPos, 2);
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
	return org + center;
}

// honey_sknight.qc:171
void sknight_spears_orbit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spears_orbit, 11);
	const Ent self = game::self ();
	glm::vec3 center, ang, nOrg;
	// ang = '0 0 0';
	ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// ang_y = ((self.cnt / SKNIGHT_NUMSPEARS) *360) + (time * SKNIGHT_SPEED);
	ang.y = ((self->cnt / G->QVR_PARTICLE_PRESET_BATTERYSMOKE_) * 360.0f) + (G->time * G->VR_THROW_MISSILE_SPEED_);
	// center = self.owner.origin;
	center = E(self->owner)->origin;
	// nOrg = sknight_getNextSpearPos(center, ang);
	nOrg = qc::sknight_getNextSpearPos(center, ang);
	// ang_y = ang_y - 90;
	ang.y = ang.y - 90.0f;
	// ang_z = 90;
	ang.z = 90.0f;
	// SUB_CalcMoveRotateTime(nOrg, 0.1, ang, sknight_spears_orbit);
	qc::SUB_CalcMoveRotateTime(nOrg, 0.100000001f, ang, G->sknight_spears_orbit.num ());
	// }
}

// honey_sknight.qc:188
void sknight_star_attack_end_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_star_attack_end_think, 7);
	const Ent self = game::self ();
	[[maybe_unused]] glm::vec3 ang;
	glm::vec3 dir;
	// ang = self.angles;
	ang = self->angles;
	// dir = self.origin - self.owner.origin;
	dir = self->origin - E(self->owner)->origin;
	// dir = normalize(dir);
	dir = qbi::normalize(dir);
	// dir = dir * 384;
	dir = dir * 384.0f;
	// dir = dir + self.owner.origin;
	dir = dir + E(self->owner)->origin;
	// SUB_CalcMoveRotate(dir, SKNIGHT_SPEED, self.angles, SUB_Null);
	qc::SUB_CalcMoveRotate(dir, G->VR_THROW_MISSILE_SPEED_, self->angles, G->SUB_Null.num ());
	// }
}

// honey_sknight.qc:203
void sknight_star_attack_end ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_star_attack_end, 2);
	const Ent self = game::self ();
	// sknight_spears_do(sknight_star_attack_end_think);
	qc::sknight_spears_do(G->sknight_star_attack_end_think.num ());
	// self.state = SK_STATE_DOWN;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// }
}

// honey_sknight.qc:209
void sknight_star_attack_begin_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_star_attack_begin_think, 12);
	const Ent self = game::self ();
	glm::vec3 center, ang, nOrg;
	// ang = '0 0 0';
	ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// ang_y = ((self.cnt / SKNIGHT_NUMSPEARS) *360) + ((time + 0.9) * SKNIGHT_SPEED);
	ang.y = ((self->cnt / G->QVR_PARTICLE_PRESET_BATTERYSMOKE_) * 360.0f) + ((G->time + 0.899999976f) * G->VR_THROW_MISSILE_SPEED_);
	// center = self.owner.origin;
	center = E(self->owner)->origin;
	// nOrg = sknight_getNextSpearPos(center, ang);
	nOrg = qc::sknight_getNextSpearPos(center, ang);
	// ang_y = ang_y - 90;
	ang.y = ang.y - 90.0f;
	// ang_z = 90;
	ang.z = 90.0f;
	// SUB_CalcMoveRotateTime(nOrg, 1, ang, sknight_spears_orbit);
	qc::SUB_CalcMoveRotateTime(nOrg, 1.0f, ang, G->sknight_spears_orbit.num ());
	// }
}

// honey_sknight.qc:223
void sknight_star_attack_begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_star_attack_begin, 2);
	const Ent self = game::self ();
	// sknight_spears_do(sknight_star_attack_begin_think);
	qc::sknight_spears_do(G->sknight_star_attack_begin_think.num ());
	// self.state = SK_STATE_SATTACK;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
}

// honey_sknight.qc:232
void sknight_setup_spears (int sknight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_setup_spears, 2);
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
		frame.loop (2);
		if (!(i < G->QVR_PARTICLE_PRESET_BATTERYSMOKE_)) break;
		// spear = spawn();
		spear = QBUILTINI(qb::spawn);
		// spear.classname = "spear";
		Ent (spear).set (&qfields::classname, game::Str (QSTR(59881, "spear")));
		// spear.cnt = i;
		Ent (spear).set (&qfields::cnt, i);
		// spear.solid = SOLID_NOT;
		Ent (spear).set (&qfields::solid, 0.0f);
		// spear.movetype = MOVETYPE_NOCLIP;
		Ent (spear).set (&qfields::movetype, G->FL_CLIENT_);
		// spear.owner = sknight;
		Ent (spear).set (&qfields::owner, Ent (sknight));
		// spear.flags = SPEAR_STATE_PARENTED;
		Ent (spear).set (&qfields::flags, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// setmodel(spear, "progs/spear.mdl");
		QBUILTIN(qb::setmodel, spear, QSTR(62961, "progs/spear.mdl"));
		// setsize(spear, '-1 -1 -34', '1 1 37');
		QBUILTIN(qb::setsize, spear, glm::vec3(-1.0f, -1.0f, -34.0f), glm::vec3(1.0f, 1.0f, 37.0f));
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// sknight_spears_do(sknight_spearpos_init);
	qc::sknight_spears_do(G->sknight_spearpos_init.num ());
	// sknight_reset_spears(0.2);
	qc::sknight_reset_spears(0.200000003f);
	// };
}

// honey_sknight.qc:266
void sknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_die, 3);
	const Ent self = game::self ();
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_hellkn.mdl", self.health);
		qc::ThrowHead(QSTR(53710, "progs/h_hellkn.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), self->health);
		// }else{
		// sound(self, CHAN_VOICE, "hknight/death1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55562, "hknight/death1.wav"), 1.0f, G->TRUE_);
		// self.think = SUB_Null;
	}
	self.set (&qfields::think, G->SUB_Null);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// };
}

/*QUAKED monster_sknight (1 0 0) (-16 -16 -24) (16 16 40)
    Only one per level please!
*/
// honey_sknight.qc:288
void monster_sknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_sknight, 2);
	const Ent self = game::self ();
	float t0, t1;
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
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
	t0 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !self->cnt;
	}
	if (t0 && t1)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 250;
	self.set (&qfields::health, 250.0f);
	// self.th_stand = hknight_stand1;
	self.set (&qfields::th_stand, G->hknight_stand1);
	// self.th_walk = SUB_Null;
	self.set (&qfields::th_walk, G->SUB_Null);
	// self.th_run = hknight_run1;
	self.set (&qfields::th_run, G->hknight_run1);
	// self.th_melee = SUB_Null;
	self.set (&qfields::th_melee, G->SUB_Null);
	// self.th_missile = hknight_magicc1;
	self.set (&qfields::th_missile, G->hknight_magicc1);
	// self.th_pain = SUB_NullPain;
	self.set (&qfields::th_pain, G->SUB_NullPain);
	// self.th_die = hknight_die;
	self.set (&qfields::th_die, G->hknight_die);
	// self.state = SK_STATE_SLEEPING;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// sknight_setup_spears(self);
	qc::sknight_setup_spears(G->self.ofs ());
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(self.targetname != NULLSTR)
	if (QI(QCPP_SNE(self->targetname, I(616))))
	{
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// self.movetype = MOVETYPE_STEP;
		self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.use = flymonster_start;
		self.set (&qfields::use, G->flymonster_start);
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
