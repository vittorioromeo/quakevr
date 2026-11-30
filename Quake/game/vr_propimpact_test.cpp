// vr_propimpact_test.cpp -- the game code of QuakeC's vr_propimpact_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_propimpact_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int strcat = 9630;
constexpr int propvalue = 118;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int find = 17;
constexpr int weaponvalue = 125;
constexpr int weightdamage = 129;
constexpr int ragdolllimbs = 184;
constexpr int vectoyaw = 12;
constexpr int localcmd = 39;
constexpr int pow = 59;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PropImp_StandInDie = 19806;
constexpr int VR_PropImp_Broken = 19807;
constexpr int VR_PropImp_Spawn = 19808;
constexpr int VR_PropImp_Name = 19809;
constexpr int VR_PropImp_Done = 19810;
constexpr int VR_PropImp_Blow = 19811;
constexpr int VR_PropImp_Touch = 19812;
constexpr int VR_PropImp_FindWall = 19813;
constexpr int VR_PropImp_Smash = 19814;
constexpr int VR_PropImp_Thrown = 19815;
constexpr int VR_PropImp_ADStandIn = 19816;
constexpr int VR_PropImp_ThrowMult = 19817;
constexpr int VR_PropImp_Run = 19818;
constexpr int VR_PropImp_LightName = 19819;
constexpr int VR_PropImp_LightMake = 19820;
constexpr int VR_PropImp_LightStep = 19821;
constexpr int VR_PropImp_BlastStep = 19822;
constexpr int VR_PropImp_FtSpeed = 19823;
constexpr int VR_PropImp_FtClear = 19824;
constexpr int VR_PropImp_FtStep = 19825;
constexpr int VR_PropImp_FhSpeed = 19826;
constexpr int VR_PropImp_FhFlail = 19827;
constexpr int VR_PropImp_FhRemake = 19828;
constexpr int VR_PropImp_FhClear = 19829;
constexpr int VR_PropImp_FhStep = 19830;
constexpr int VR_PropImp_MtClear = 19831;
constexpr int VR_PropImp_MtStep = 19832;
constexpr int VR_GT_PropName = 19833;
constexpr int VR_GT_PropMass = 19834;
constexpr int VR_GT_WeaponName = 19835;
constexpr int VR_GT_WeaponDamage = 19836;
constexpr int VR_GT_Row = 19837;
constexpr int VR_GT_MakeProp = 19838;
constexpr int VR_GT_Clear = 19839;
constexpr int VR_GT_Deliver = 19840;
constexpr int VR_GT_Step = 19841;
constexpr int VR_PropImp_HpClear = 19842;
constexpr int VR_PropImp_HpXyz = 19843;
constexpr int VR_PropImp_HpStep = 19844;
constexpr int VR_PropImp_TestFrame = 19845;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_propimpact_test.qc:13
void VR_PropImp_StandInDie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_StandInDie, 4);
	const Ent self = game::self ();
	// vr_propimp_dead = TRUE;
	G->vr_propimp_dead = G->TRUE_;
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// };
}

// vr_propimpact_test.qc:19
float VR_PropImp_Broken (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Broken, 2);
	float t1 = F(86981); // (read before written on a path: the VM's slot)
	float t0;
	// return vr_propimp_dead || e.takedamage == DAMAGE_NO || e.health <= 0 || e.classname == "explo_box" ||
	t0 = G->vr_propimp_dead != 0.0f;
	if (!QI(t0))
	{
		t0 = E(e)->takedamage == G->cVR_OffHand;
	}
	t0 = G->vr_propimp_dead || t0;
	if (!QI(t0))
	{
		t1 = E(e)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = QCPP_SEQ(E(e)->classname, QSTR(55113, "explo_box"));
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// e.classname == "vr_crate_broken";
		t1 = QCPP_SEQ(E(e)->classname, QSTR(55118, "vr_crate_broken"));
	}
	return t0 || t1;
}

// vr_propimpact_test.qc:26
int VR_PropImp_Spawn (float xWhat, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Spawn, 3);
	float t0;
	int e, os;
	// vr_propimp_dead = FALSE;
	G->vr_propimp_dead = G->cVR_OffHand;
	// if(xWhat == 0)
	if (xWhat == 0.0f)
	{
		// e = VR_Crate_TestSpawn(xAt, 1, 0, FALSE);
		e = qc::VR_Crate_TestSpawn(xAt, 1.0f, 0.0f, G->cVR_OffHand);
		// e.flags = e.flags - (e.flags & FL_ONGROUND);
		t0 = E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_);
		Ent (e).set (&qfields::flags, t0);
		// return e;
		return e;
	}
	// entity os = self;
	os = G->self.ofs ();
	// if(xWhat == 1)
	if (xWhat == 1.0f)
	{
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// setorigin(self, xAt - '16 16 0'); // (a box's origin is its corner)
		QBUILTIN(qb::setorigin, G->self, xAt - glm::vec3(16.0f, 16.0f, 0.0f));
		// misc_explobox();
		qc::misc_explobox();
		// e = self;
		e = G->self.ofs ();
		// self = os;
		G->self = Ent (os);
		// return e;
		return e;
	}
	// e = spawn();
	e = QBUILTINI(qb::spawn);
	// if(xWhat == 2)
	if (xWhat == 2.0f)
	{
		// setmodel(e, "progs/vr_plank1.mdl");
		QBUILTIN(qb::setmodel, e, QSTR(55093, "progs/vr_plank1.mdl"));
		// setorigin(e, xAt + '0 0 16');
		QBUILTIN(qb::setorigin, e, xAt + glm::vec3(0.0f, 0.0f, 16.0f));
		// VR_CratePiece_Setup(e);
		qc::VR_CratePiece_Setup(e);
		// e.takedamage = DAMAGE_YES; // (armed now, not in a moment)
		Ent (e).set (&qfields::takedamage, G->TRUE_);
		// return e;
		return e;
	}
	// e.classname = "breakablewallwithrubble";
	Ent (e).set (&qfields::classname, game::Str (QSTR(54300, "breakablewallwithrubble")));
	// e.solid = SOLID_BBOX;
	Ent (e).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setsize(e, '-16 -16 0', '16 16 32');
	QBUILTIN(qb::setsize, e, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// setorigin(e, xAt);
	QBUILTIN(qb::setorigin, e, xAt);
	// e.health = 10;
	Ent (e).set (&qfields::health, 10.0f);
	// e.takedamage = DAMAGE_YES;
	Ent (e).set (&qfields::takedamage, G->TRUE_);
	// e.th_die = VR_PropImp_StandInDie;
	Ent (e).set (&qfields::th_die, G->VR_PropImp_StandInDie);
	// return e;
	return e;
}

// vr_propimpact_test.qc:65
int VR_PropImp_Name (float xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Name, 2);
	int ternary, ternary_77501, ternary_77502;
	// return xWhat == 0 ? "small crate" : (xWhat == 1 ? "explosive box" : (xWhat == 2 ? "crate piece" : "rubble wall"));
	if (xWhat == 0.0f)
	{
		ternary = QSTR(71116, "small crate");
		return ternary;
	}
	if (xWhat == 1.0f)
	{
		ternary_77501 = QSTR(71117, "explosive box");
	}
	else
	{
		if (xWhat == 2.0f)
		{
			ternary_77502 = QSTR(61252, "crate piece");
		}
		else
		{
			ternary_77502 = QSTR(71118, "rubble wall");
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_propimpact_test.qc:71
void VR_PropImp_Done (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Done, 2);
	float t0;
	// if(!VR_PropImp_Broken(e))
	t0 = qc::VR_PropImp_Broken(e);
	if (!QI(t0))
	{
		// VR_Carry_Forget(e);
		qc::VR_Carry_Forget(e);
		// remove(e);
		QBUILTIN(qb::remove, e);
	}
	// };
}

// vr_propimpact_test.qc:81
void VR_PropImp_Blow (int e, int xName, float xMult, float xHeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Blow, 2);
	float s0, st0, c0, x0, bs, h0, dmg, t0;
	int b, ternary, ternary_77515, t1;
	glm::vec3 mid;
	// entity b = VR_Blow(cVR_OffHand);
	b = qc::VR_Blow(G->cVR_OffHand);
	// float s0 = b.mh_speed;
	s0 = E(b)->mh_speed;
	// float st0 = b.mh_strength;
	st0 = E(b)->mh_strength;
	// float c0 = b.mh_counter;
	c0 = E(b)->mh_counter;
	// float x0 = b.mh_exhaust;
	x0 = E(b)->mh_exhaust;
	// float bs = VR_Prop_BreakSpeed(e, VR_Prop_Kind(e));
	F(OFS_RETURN) = qc::VR_Prop_Kind(e);
	bs = qc::VR_Prop_BreakSpeed(e, F(OFS_RETURN));
	// float h0 = e.health;
	h0 = E(e)->health;
	// b.mh_speed = bs * xMult;
	Ent (b).set (&qfields::mh_speed, bs * xMult);
	// b.mh_strength = 1;
	Ent (b).set (&qfields::mh_strength, 1.0f);
	// b.mh_counter = 0;
	Ent (b).set (&qfields::mh_counter, 0.0f);
	// b.mh_exhaust = 0;
	Ent (b).set (&qfields::mh_exhaust, 0.0f);
	// float dmg = cvar_hget(cvarh_vr_dmg_fist) * cvar_hget(cvarh_vr_melee_dmg_multiplier) * VRMeleeDmgQuadMult() * xHeft * xHeft;
	t0 = qbi::cvar_hget(G->cvarh_vr_dmg_fist);
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_melee_dmg_multiplier);
	t0 = t0 * qc::VRMeleeDmgQuadMult();
	dmg = (t0 * xHeft) * xHeft;
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E(e)->absmin + E(e)->absmax) * 0.5f;
	// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_OffHand, mid, normalize(mid - self.origin));
	QSETV(OFS_RETURN, qbi::normalize(mid - E(G->self)->origin));
	qc::VR_Hit_Begin(G->TRUE_, G->cVR_OffHand, mid, QV(OFS_RETURN));
	// vr_melee_blowhand = cVR_OffHand + 1; // (as PlayerVRMeleeImpl's blow)
	G->vr_melee_blowhand = 1.0f;
	// T_Damage_VRMelee(e, self, self, dmg);
	qc::T_Damage_VRMelee(e, G->self.ofs (), G->self.ofs (), dmg);
	// vr_melee_blowhand = 0;
	G->vr_melee_blowhand = 0.0f;
	// VR_Hit_End();
	qc::VR_Hit_End();
	// b.mh_speed = s0;
	Ent (b).set (&qfields::mh_speed, s0);
	// b.mh_strength = st0;
	Ent (b).set (&qfields::mh_strength, st0);
	// b.mh_counter = c0;
	Ent (b).set (&qfields::mh_counter, c0);
	// b.mh_exhaust = x0;
	Ent (b).set (&qfields::mh_exhaust, x0);
	// bs * xMult, xHeft, h0, e.health, VR_PropImp_Broken(e) ? "broken" : (e.health < h0 ? "damaged" : "unhurt")));
	t0 = bs * xMult;
	t1 = QI(qc::VR_PropImp_Broken(e) != 0.0f);
	if (t1)
	{
		ternary = QSTR(54309, "broken");
	}
	else
	{
		if (E(e)->health < h0)
		{
			ternary_77515 = QSTR(71120, "damaged");
		}
		else
		{
			ternary_77515 = QSTR(54299, "unhurt");
		}
		ternary = ternary_77515;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71119, "propimpact: %s: a blow at %.2fx (%.2f m/s, heft %.2f): healt..."), xName, xMult, t0, xHeft, h0, E(e)->health, ternary));
	// };
}

// vr_propimpact_test.qc:110
void VR_PropImp_Touch (int e, float xMult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Touch, 4);
	float bs, h0, t0, t1;
	int ternary, ternary_77507;
	glm::vec3 oldVel, v0;
	// vector oldVel = self.offhandvel;
	oldVel = E(G->self)->offhandvel;
	// float bs = VR_Prop_BreakSpeed(e, VR_PROPK_PIECE);
	bs = qc::VR_Prop_BreakSpeed(e, G->VR_ATT_DAGGER_);
	// float h0 = e.health;
	h0 = E(e)->health;
	// self.offhandvel = '0 0 1' * (bs * xMult);
	v0 = glm::vec3(0.0f, 0.0f, 1.0f) * (bs * xMult);
	game::self ().set (&qfields::offhandvel, v0);
	// VR_CratePiece_Struck(self, cVR_OffHand, e);
	qc::VR_CratePiece_Struck(G->self.ofs (), G->cVR_OffHand, e);
	// self.offhandvel = oldVel;
	game::self ().set (&qfields::offhandvel, oldVel);
	// bs * xMult, h0, e.health, VR_PropImp_Broken(e) ? "broken" : (e.health < h0 ? "damaged" : "unhurt (pushed)")));
	t0 = bs * xMult;
	t1 = qc::VR_PropImp_Broken(e) != 0.0f;
	if (QI(t1))
	{
		ternary = QSTR(54309, "broken");
	}
	else
	{
		if (E(e)->health < h0)
		{
			ternary_77507 = QSTR(71120, "damaged");
		}
		else
		{
			ternary_77507 = QSTR(71122, "unhurt (pushed)");
		}
		ternary = ternary_77507;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71121, "propimpact: crate piece: the hand's touch at %.2fx (%.2f m/s..."), xMult, t0, h0, E(e)->health, ternary));
	// };
}

// vr_propimpact_test.qc:125
float VR_PropImp_FindWall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FindWall, 4);
	const Ent self = game::self ();
	float bestFrac, yaw;
	glm::vec3 eye;
	// float bestFrac = 2;
	bestFrac = 2.0f;
	// vector eye = self.origin + '0 0 16';
	eye = self->origin + glm::vec3(0.0f, 0.0f, 16.0f);
	// for(float yaw = 0; yaw < 360; yaw = yaw + 90)
	yaw = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(yaw < 360.0f)) break;
		// makevectors('0 1 0' * yaw);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * yaw);
		// traceline(eye, eye + v_forward * 400, TRUE, self);
		QBUILTIN(qb::traceline, eye, eye + (G->v_forward * 400.0f), G->TRUE_, G->self);
		// if(trace_fraction < bestFrac && !trace_startsolid)
		if ((G->trace_fraction < bestFrac) && (!G->trace_startsolid))
		{
			// bestFrac = trace_fraction;
			bestFrac = G->trace_fraction;
			// vr_propimp_walldir = v_forward;
			G->vr_propimp_walldir = G->v_forward;
		}
		// }
		yaw = yaw + 90.0f;
	}
	// vr_propimp_wall = eye + vr_propimp_walldir * (400 * bestFrac);
	G->vr_propimp_wall = eye + (G->vr_propimp_walldir * (400.0f * bestFrac));
	// return bestFrac < 1;
	return bestFrac < 1.0f;
}

// vr_propimpact_test.qc:145
void VR_PropImp_Smash (int e, int xName, float xMult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Smash, 1);
	float m2u, bs, h0, held, clear, spd, broken, ternary;
	int t4 = I(86981); // (read before written on a path: the VM's slot)
	int ternary_77522, ternary_77523, t3;
	glm::vec3 dir, mid, half, oldVel, v0;
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// float bs = VR_Prop_BreakSpeed(e, VR_Prop_Kind(e));
	F(OFS_RETURN) = qc::VR_Prop_Kind(e);
	bs = qc::VR_Prop_BreakSpeed(e, F(OFS_RETURN));
	// float h0 = e.health;
	h0 = E(e)->health;
	// vector dir = vr_propimp_walldir;
	dir = G->vr_propimp_walldir;
	// VR_Carry_Start(self, cVR_OffHand, e);
	qc::VR_Carry_Start(G->self.ofs (), G->cVR_OffHand, e);
	// float held = e.carry_player == self;
	held = E(e)->carry_player == G->self;
	// vector mid = (e.absmin + e.absmax) * 0.5 - e.origin;
	v0 = (E(e)->absmin + E(e)->absmax) * 0.5f;
	mid = v0 - E(e)->origin;
	// vector half = (e.maxs - e.mins) * 0.5;
	half = (E(e)->maxs - E(e)->mins) * 0.5f;
	// float clear = max(1, min(half_x, min(half_y, half_z)));
	F(OFS_RETURN) = qbi::min_(half.y, half.z);
	clear = qbi::max_(1.0f, qbi::min_(half.x, F(OFS_RETURN)));
	// setorigin(e, vr_propimp_wall - dir * (clear + 4) - mid);
	QBUILTIN(qb::setorigin, e, (G->vr_propimp_wall - (dir * (clear + 4.0f))) - mid);
	// float spd = bs * xMult;
	spd = bs * xMult;
	// e.velocity = dir * (spd * m2u);
	v0 = dir * (spd * m2u);
	Ent (e).set (&qfields::velocity, v0);
	// vector oldVel = self.offhandvel;
	oldVel = E(G->self)->offhandvel;
	// self.offhandvel = dir * spd;
	game::self ().set (&qfields::offhandvel, dir * spd);
	// VR_Carry_Follow(e, e.origin + dir * 10);
	qc::VR_Carry_Follow(e, E(e)->origin + (dir * 10.0f));
	// self.offhandvel = oldVel;
	game::self ().set (&qfields::offhandvel, oldVel);
	// float broken = VR_PropImp_Broken(e);
	broken = qc::VR_PropImp_Broken(e);
	// held, xMult, spd, h0, broken ? 0 : e.health, broken ? "broken" : (e.health < h0 ? "damaged" : "unhurt")));
	if (broken != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = E(e)->health;
	}
	if (broken != 0.0f)
	{
		ternary_77522 = QSTR(54309, "broken");
	}
	else
	{
		if (E(e)->health < h0)
		{
			ternary_77523 = QSTR(71120, "damaged");
		}
		else
		{
			ternary_77523 = QSTR(54299, "unhurt");
		}
		ternary_77522 = ternary_77523;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71123, "propimpact: %s: held %d, smashed into the wall at %.2fx (%.2..."), xName, held, xMult, spd, h0, ternary, ternary_77522));
	// if(!broken && e.carry_player == self)
	t3 = QI(!broken);
	if (t3)
	{
		t4 = QI(E(e)->carry_player == G->self);
	}
	if (QF(t3) && QF(t4))
	{
		// VR_Carry_Forget(e);
		qc::VR_Carry_Forget(e);
	}
	// };
}

// vr_propimpact_test.qc:173
void VR_PropImp_Thrown (int e, int xName, float xSpeed, float xThrown)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Thrown, 3);
	float h0, broken, ternary_77507;
	int os, ternary, ternary_77508, ternary_77509;
	// float h0 = e.health;
	h0 = E(e)->health;
	// if(xThrown)
	if (xThrown != 0.0f)
	{
		// e.carry_thrown = time;
		Ent (e).set (&qfields::carry_thrown, G->time);
		// e.carry_letgo = self;
		Ent (e).set (&qfields::carry_letgo, G->self);
	}
	// entity os = self;
	os = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// other = world;
	G->other = G->world;
	// e.vr_impact(xSpeed);
	QCALLD(E(e)->vr_impact, xSpeed);
	// self = os;
	G->self = Ent (os);
	// float broken = VR_PropImp_Broken(e);
	broken = qc::VR_PropImp_Broken(e);
	// xThrown ? "thrown" : "dropped", xSpeed, h0, broken ? 0 : e.health, broken ? "broken" : (e.health < h0 ? "damaged" : "unhurt")));
	if (xThrown != 0.0f)
	{
		ternary = QSTR(55241, "thrown");
	}
	else
	{
		ternary = QSTR(57357, "dropped");
	}
	if (broken != 0.0f)
	{
		ternary_77507 = 0.0f;
	}
	else
	{
		ternary_77507 = E(e)->health;
	}
	if (broken != 0.0f)
	{
		ternary_77508 = QSTR(54309, "broken");
	}
	else
	{
		if (E(e)->health < h0)
		{
			ternary_77509 = QSTR(71120, "damaged");
		}
		else
		{
			ternary_77509 = QSTR(54299, "unhurt");
		}
		ternary_77508 = ternary_77509;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71124, "propimpact: %s: %s, hit the wall at %.1f m/s: health %.1f ->..."), xName, ternary, xSpeed, h0, ternary_77507, ternary_77508));
	// };
}

// vr_propimpact_test.qc:192
void VR_PropImp_ADStandIn (glm::vec3 xAt, float xStyle, float xHealth, int xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_ADStandIn, 1);
	float kind, t1;
	int e, t0;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// setorigin(e, xAt);
	QBUILTIN(qb::setorigin, e, xAt);
	// e.ad_classgroup = ad_CG_BREAKABLE;
	Ent (e).set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// e.ad_classtype = ad_CT_FUNCBREAKMDL;
	Ent (e).set (&qfields::ad_classtype, G->ad_CT_FUNCBREAKMDL);
	// e.style = xStyle;
	Ent (e).set (&qfields::style, xStyle);
	// e.health = xHealth;
	Ent (e).set (&qfields::health, xHealth);
	// e.takedamage = DAMAGE_YES;
	Ent (e).set (&qfields::takedamage, G->TRUE_);
	// float kind = VR_Prop_Kind(e);
	kind = qc::VR_Prop_Kind(e);
	// xStyle, xHealth, VR_Prop_KindName(kind), VR_Prop_BreakSpeed(e, kind), VR_Prop_Wear(e, kind, 0.4, "test")));
	I(OFS_RETURN) = qc::VR_Prop_KindName(kind);
	t0 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qc::VR_Prop_BreakSpeed(e, kind);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Prop_Wear(e, kind, 0.400000006f, QSTR(54850, "test"));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71125, "propimpact: %s (AD, style %g, health %g): kind %s, break spe..."), xName, xStyle, xHealth, t0, t1, F(OFS_RETURN)));
	// bprint(sprintf("0.75x %.1f, 1.2x %.1f\n", VR_Prop_Wear(e, kind, 0.75, "test"), VR_Prop_Wear(e, kind, 1.2, "test")));
	F(OFS_RETURN) = qc::VR_Prop_Wear(e, kind, 0.75f, QSTR(54850, "test"));
	t0 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qc::VR_Prop_Wear(e, kind, 1.20000005f, QSTR(54850, "test"));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71126, "0.75x %.1f, 1.2x %.1f\n"), t0, F(OFS_RETURN)));
	// remove(e);
	QBUILTIN(qb::remove, e);
	// };
}

// vr_propimpact_test.qc:209
float VR_PropImp_ThrowMult (float r)
{
	const FnFrame frame (fnum::VR_PropImp_ThrowMult, 2);
	float ternary;
	// if(r == 0)
	if (r == 0.0f)
	{
		// return 0.6;
		return 0.600000024f;
	}
	// if(r == 1)
	if (r == 1.0f)
	{
		// return 0.85;
		return 0.850000024f;
	}
	// if(r == 3)
	if (r == 3.0f)
	{
		// return 0.9;
		return 0.899999976f;
	}
	// if(r == 5)
	if (r == 5.0f)
	{
		// return 0.4;
		return 0.400000006f;
	}
	// if(r == 6)
	if (r == 6.0f)
	{
		// return 0.75;
		return 0.75f;
	}
	// return r == 8 ? 1.5 : 1.1;
	if (r == 8.0f)
	{
		ternary = 1.5f;
		return ternary;
	}
	ternary = 1.10000002f;
	return ternary;
}

// vr_propimpact_test.qc:234
void VR_PropImp_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Run, 3);
	float t1 = F(86981); // (read before written on a path: the VM's slot)
	float k, j, ternary, ternary_77507, ternary_77508, t, ternary_77511, ternary_77512, s, what, ternary_77515, ternary_77516, ternary_77518, ci, ei, pi, r, kindT, ternary_77524, ternary_77525, base, ternary_77527, ternary_77528, t0;
	int name, e, p, h, q;
	glm::vec3 at;
	// makevectors('0 1 0' * self.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
	// vector at = self.origin + v_forward * 96 + '0 0 -24';
	at = (E(G->self)->origin + (G->v_forward * 96.0f)) + glm::vec3(0.0f, 0.0f, -24.0f);
	// for(float k = 0; k < 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 4.0f)) break;
		// string name = VR_PropImp_Name(k);
		name = qc::VR_PropImp_Name(k);
		// entity e = VR_PropImp_Spawn(k, at);
		e = qc::VR_PropImp_Spawn(k, at);
		// bprint(sprintf("propimpact: %s: kind %s, health %g, break speed %.2f m/s\n", name, VR_Prop_KindName(VR_Prop_Kind(e)),
		I(OFS_RETURN) = qc::VR_Prop_KindName(qc::VR_Prop_Kind(e));
		// e.health, VR_Prop_BreakSpeed(e, VR_Prop_Kind(e))));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_Prop_Kind(e);
		F(OFS_RETURN) = qc::VR_Prop_BreakSpeed(e, F(OFS_RETURN));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71127, "propimpact: %s: kind %s, health %g, break speed %.2f m/s\n"), name, t0, E(e)->health, F(OFS_RETURN)));
		// VR_PropImp_Done(e);
		qc::VR_PropImp_Done(e);
		// for(float j = 0; j < 4; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(j < 4.0f)) break;
			// e = VR_PropImp_Spawn(k, at);
			e = qc::VR_PropImp_Spawn(k, at);
			// VR_PropImp_Blow(e, name, j == 0 ? 0.4 : (j == 2 ? 1.2 : 0.75), j == 3 ? sqrt(2) : 1);
			if (j == 0.0f)
			{
				ternary = 0.400000006f;
			}
			else
			{
				if (j == 2.0f)
				{
					ternary_77507 = 1.20000005f;
				}
				else
				{
					ternary_77507 = 0.75f;
				}
				ternary = ternary_77507;
			}
			if (j == 3.0f)
			{
				ternary_77508 = 1.41421354f;
			}
			else
			{
				ternary_77508 = 1.0f;
			}
			qc::VR_PropImp_Blow(e, name, ternary, ternary_77508);
			// VR_PropImp_Done(e);
			qc::VR_PropImp_Done(e);
			// }
			j = j + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// for(float t = 0; t < 3; t++)
	t = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(t < 3.0f)) break;
		// entity p = VR_PropImp_Spawn(2, at);
		p = qc::VR_PropImp_Spawn(2.0f, at);
		// VR_PropImp_Touch(p, t == 0 ? 0.5 : (t == 1 ? 0.9 : 1.2));
		if (t == 0.0f)
		{
			ternary_77511 = 0.5f;
		}
		else
		{
			if (t == 1.0f)
			{
				ternary_77512 = 0.899999976f;
			}
			else
			{
				ternary_77512 = 1.20000005f;
			}
			ternary_77511 = ternary_77512;
		}
		qc::VR_PropImp_Touch(p, ternary_77511);
		// VR_PropImp_Done(p);
		qc::VR_PropImp_Done(p);
		// }
		t = t + 1.0f;
	}
	// if(!VR_PropImp_FindWall() || !VRIsHandEmpty(self, cVR_OffHand))
	t0 = !qc::VR_PropImp_FindWall();
	if (!QI(t0))
	{
		t1 = !qc::VRIsHandEmpty(G->self.ofs (), G->cVR_OffHand);
	}
	if (t0 || t1)
	{
		// bprint("propimpact: no wall within 400 units, or the off hand is full\n");
		QBUILTIN(qb::bprint, QSTR(71129, "propimpact: no wall within 400 units, or the off hand is ful..."));
		// else
		// for(float s = 0; s < 4; s++)
	}
	else
	{
		s = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(s < 4.0f)) break;
			// float what = s < 2 ? 0 : (s == 2 ? 1 : 2);
			if (s < 2.0f)
			{
				ternary_77515 = 0.0f;
			}
			else
			{
				if (s == 2.0f)
				{
					ternary_77516 = 1.0f;
				}
				else
				{
					ternary_77516 = 2.0f;
				}
				ternary_77515 = ternary_77516;
			}
			what = ternary_77515;
			// entity h = VR_PropImp_Spawn(what, vr_propimp_wall - vr_propimp_walldir * 48);
			h = qc::VR_PropImp_Spawn(what, G->vr_propimp_wall - (G->vr_propimp_walldir * 48.0f));
			// VR_PropImp_Smash(h, VR_PropImp_Name(what), s == 1 ? 0.75 : 2);
			I(OFS_RETURN) = qc::VR_PropImp_Name(what);
			t1 = F(OFS_RETURN);
			if (s == 1.0f)
			{
				ternary_77518 = 0.75f;
			}
			else
			{
				ternary_77518 = 2.0f;
			}
			qc::VR_PropImp_Smash(h, QI(t1), ternary_77518);
			// VR_PropImp_Done(h);
			qc::VR_PropImp_Done(h);
			// }
			s = s + 1.0f;
		}
		// float ci = cvar_hget(cvarh_vr_crate_impact);
	}
	ci = qbi::cvar_hget(G->cvarh_vr_crate_impact);
	// float ei = cvar_hget(cvarh_vr_explobox_impact);
	ei = qbi::cvar_hget(G->cvarh_vr_explobox_impact);
	// float pi = cvar_hget(cvarh_vr_crate_piece_impact);
	pi = qbi::cvar_hget(G->cvarh_vr_crate_piece_impact);
	// for(float r = 0; r < 9; r++)
	r = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(r < 9.0f)) break;
		// float kindT = r < 3 ? 0 : (r < 5 ? 1 : 2);
		if (r < 3.0f)
		{
			ternary_77524 = 0.0f;
		}
		else
		{
			if (r < 5.0f)
			{
				ternary_77525 = 1.0f;
			}
			else
			{
				ternary_77525 = 2.0f;
			}
			ternary_77524 = ternary_77525;
		}
		kindT = ternary_77524;
		// float base = kindT == 0 ? ci : (kindT == 1 ? ei : pi);
		if (kindT == 0.0f)
		{
			ternary_77527 = ci;
		}
		else
		{
			if (kindT == 1.0f)
			{
				ternary_77528 = ei;
			}
			else
			{
				ternary_77528 = pi;
			}
			ternary_77527 = ternary_77528;
		}
		base = ternary_77527;
		// entity q = VR_PropImp_Spawn(kindT, at);
		q = qc::VR_PropImp_Spawn(kindT, at);
		// VR_PropImp_Thrown(q, VR_PropImp_Name(kindT), base * VR_PropImp_ThrowMult(r), r != 8);
		I(OFS_RETURN) = qc::VR_PropImp_Name(kindT);
		t0 = F(OFS_RETURN);
		t1 = base * qc::VR_PropImp_ThrowMult(r);
		qc::VR_PropImp_Thrown(q, QI(t0), t1, float(r != 8.0f));
		// VR_PropImp_Done(q);
		qc::VR_PropImp_Done(q);
		// }
		r = r + 1.0f;
	}
	// VR_PropImp_ADStandIn(at, ad_BTYPE_CERAMIC, 1, "vase");
	qc::VR_PropImp_ADStandIn(at, G->QVR_HS_RIGHT_UPPER_HOLSTER_, 1.0f, QSTR(71130, "vase"));
	// VR_PropImp_ADStandIn(at, ad_BTYPE_GLASS, 20, "window");
	qc::VR_PropImp_ADStandIn(at, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 20.0f, QSTR(71131, "window"));
	// VR_PropImp_ADStandIn(at, ad_BTYPE_WOOD, 75, "wooden");
	qc::VR_PropImp_ADStandIn(at, G->VR_ATT_DAGGER_, 75.0f, QSTR(71132, "wooden"));
	// VR_PropImp_ADStandIn(at, ad_BTYPE_METAL, 200, "metal");
	qc::VR_PropImp_ADStandIn(at, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 200.0f, QSTR(54306, "metal"));
	// bprint("propimpact: done\n");
	QBUILTIN(qb::bprint, QSTR(71133, "propimpact: done\n"));
	// };
}

// vr_propimpact_test.qc:309
int VR_PropImp_LightName (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_LightName, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	// return k == 0 ? "nail magazine" : (k == 1 ? "super nail magazine" : (k == 2 ? "cell" : (k == 3 ? "shell" : "small crate")));
	if (k == 0.0f)
	{
		ternary = QSTR(71134, "nail magazine");
		return ternary;
	}
	if (k == 1.0f)
	{
		ternary_77501 = QSTR(71135, "super nail magazine");
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77502 = QSTR(54737, "cell");
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77503 = QSTR(71136, "shell");
			}
			else
			{
				ternary_77503 = QSTR(71116, "small crate");
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_propimpact_test.qc:315
int VR_PropImp_LightMake (float k, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_LightMake, 2);
	float wid, ternary, ternary_77506, ternary_77507, aid, ternary_77509, ternary_77510, ternary_77511, t0;
	int c;
	// if(k == 4)
	if (k == 4.0f)
	{
		// entity c = VR_Crate_TestSpawn(xAt, 1, 0, FALSE);
		c = qc::VR_Crate_TestSpawn(xAt, 1.0f, 0.0f, G->cVR_OffHand);
		// c.flags = c.flags - (c.flags & FL_ONGROUND);
		t0 = E(c)->flags - (float)((int)E(c)->flags & (int)G->FL_ONGROUND_);
		Ent (c).set (&qfields::flags, t0);
		// return c;
		return c;
	}
	// float wid = k == 0 ? WID_NAILGUN : (k == 1 ? WID_SUPER_NAILGUN : (k == 2 ? WID_LIGHTNING : 0));
	if (k == 0.0f)
	{
		ternary = 6.0f;
	}
	else
	{
		if (k == 1.0f)
		{
			ternary_77506 = 7.0f;
		}
		else
		{
			if (k == 2.0f)
			{
				ternary_77507 = 11.0f;
			}
			else
			{
				ternary_77507 = 0.0f;
			}
			ternary_77506 = ternary_77507;
		}
		ternary = ternary_77506;
	}
	wid = ternary;
	// float aid = k == 2 ? AID_CELLS : (k == 3 ? AID_SHELLS : AID_NAILS);
	if (k == 2.0f)
	{
		ternary_77509 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	else
	{
		if (k == 3.0f)
		{
			ternary_77510 = G->TRUE_;
		}
		else
		{
			ternary_77510 = G->VR_ATT_DAGGER_;
		}
		ternary_77509 = ternary_77510;
	}
	aid = ternary_77509;
	// return VR_Reload_MakeRound(wid, aid, k == 3 ? 1 : 20, xAt, '0 0 0');
	if (k == 3.0f)
	{
		ternary_77511 = 1.0f;
	}
	else
	{
		ternary_77511 = 20.0f;
	}
	return qc::VR_Reload_MakeRound(wid, aid, ternary_77511, xAt, glm::vec3(0.0f, 0.0f, 0.0f));
}

// vr_propimpact_test.qc:329
void VR_PropImp_LightStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_LightStep, 2);
	const Ent self = game::self ();
	float k, gone, h, ternary, t0, t1;
	int ternary_77506, t;
	glm::vec3 at, mid, from, v0;
	// float k = floor(vr_propimp_lt_step / 3);
	k = qbi::floor(G->vr_propimp_lt_step / 3.0f);
	// makevectors('0 1 0' * self.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	// vector at = self.origin + v_forward * 112 + '0 0 -24';
	at = (self->origin + (G->v_forward * 112.0f)) + glm::vec3(0.0f, 0.0f, -24.0f);
	// if(vr_propimp_lt_thing != world)
	if (G->vr_propimp_lt_thing != G->world)
	{
		// float gone = vr_propimp_lt_crate == world || VR_PropImp_Broken(vr_propimp_lt_crate);
		gone = G->vr_propimp_lt_crate == G->world || qc::VR_PropImp_Broken(G->vr_propimp_lt_crate.ofs ());
		// float h = gone ? 0 : vr_propimp_lt_crate.health;
		if (gone != 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = E(G->vr_propimp_lt_crate)->health;
		}
		h = ternary;
		// VR_PropImp_LightName(floor((vr_propimp_lt_step - 1) / 3)), vr_propimp_lt_mass,
		I(OFS_RETURN) = qc::VR_PropImp_LightName(qbi::floor((G->vr_propimp_lt_step - 1.0f) / 3.0f));
		// mod(vr_propimp_lt_step - 1, 3) + 1, vr_propimp_lt_speed),
		t0 = F(OFS_RETURN);
		t1 = qc::mod(G->vr_propimp_lt_step - 1.0f, 3.0f) + 1.0f;
		QBUILTIN(qb::sprintf, QSTR(71137, "lightthrow: %s (%.2f kg) throw %g at %g m/s: "), t0, G->vr_propimp_lt_mass, t1, G->VR_GRAB_GRENADE_POUCH_);
		// gone ? ", broken" : "")));
		t1 = F(OFS_RETURN);
		if (gone != 0.0f)
		{
			ternary_77506 = QSTR(71139, ", broken");
		}
		else
		{
			ternary_77506 = QSTR(53425, "");
		}
		QBUILTIN(qb::sprintf, QSTR(71138, "its throw damage %.1f; crate health %.1f -> %.1f%s\n"), G->vr_propimp_lt_dmg, G->vr_propimp_lt_h0, h, ternary_77506);
		QBUILTIN(qb::bprint, QBUILTINF(qb::strcat, t1, F(OFS_RETURN)));
		// if(vr_propimp_lt_step > 12)
		if (G->vr_propimp_lt_step > 12.0f)
		{
			// VR_PropImp_Done(vr_propimp_lt_thing); // (a crate: unless it broke too)
			qc::VR_PropImp_Done(G->vr_propimp_lt_thing.ofs ());
			// else if(vr_propimp_lt_thing.modelindex)
		}
		else if (E(G->vr_propimp_lt_thing)->modelindex != 0.0f)
		{
			// VR_Carry_Forget(vr_propimp_lt_thing);
			qc::VR_Carry_Forget(G->vr_propimp_lt_thing.ofs ());
			// remove(vr_propimp_lt_thing);
			QBUILTIN(qb::remove, G->vr_propimp_lt_thing);
		}
		// vr_propimp_lt_thing = world;
	}
	G->vr_propimp_lt_thing = G->world;
	// if(vr_propimp_lt_step >= 15)
	if (G->vr_propimp_lt_step >= 15.0f)
	{
		// bprint("lightthrow: done\n");
		QBUILTIN(qb::bprint, QSTR(71140, "lightthrow: done\n"));
		// vr_propimp_lt_next = 0;
		G->vr_propimp_lt_next = 0.0f;
		// return;
		return;
	}
	// if(mod(vr_propimp_lt_step, 3) == 0 || vr_propimp_lt_crate == world ||
	t0 = qc::mod(G->vr_propimp_lt_step, 3.0f) == 0.0f;
	t1 = G->vr_propimp_lt_crate == G->world;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// VR_PropImp_Broken(vr_propimp_lt_crate))
		F(OFS_RETURN) = qc::VR_PropImp_Broken(G->vr_propimp_lt_crate.ofs ());
	}
	if (t0 || F(OFS_RETURN))
	{
		// if(vr_propimp_lt_crate != world && !VR_PropImp_Broken(vr_propimp_lt_crate))
		if (G->vr_propimp_lt_crate != G->world && !qc::VR_PropImp_Broken(G->vr_propimp_lt_crate.ofs ()))
		{
			// VR_PropImp_Done(vr_propimp_lt_crate);
			qc::VR_PropImp_Done(G->vr_propimp_lt_crate.ofs ());
		}
		// vr_propimp_lt_crate = VR_Crate_TestSpawn(at, 1, 0, FALSE);
		G->vr_propimp_lt_crate = Ent (qc::VR_Crate_TestSpawn(at, 1.0f, 0.0f, G->cVR_OffHand));
	}
	// vector mid = (vr_propimp_lt_crate.absmin + vr_propimp_lt_crate.absmax) * 0.5;
	mid = (E(G->vr_propimp_lt_crate)->absmin + E(G->vr_propimp_lt_crate)->absmax) * 0.5f;
	// vector from = mid - v_forward * 56;
	from = mid - (G->v_forward * 56.0f);
	// entity t = VR_PropImp_LightMake(k, from);
	t = qc::VR_PropImp_LightMake(k, from);
	// vr_propimp_lt_h0 = vr_propimp_lt_crate.health;
	G->vr_propimp_lt_h0 = E(G->vr_propimp_lt_crate)->health;
	// t.carry_player = self; // (let go of by this player's hand: VR_Carry_Loose)
	Ent (t).set (&qfields::carry_player, G->self);
	// VR_Carry_Loose(t);
	qc::VR_Carry_Loose(t);
	// t.vr_spin = '0 0 0';
	Ent (t).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// VR_Carry_Throw(t, v_forward * vr_propimp_lt_speed * VRMetersToUnits());
	v0 = G->v_forward * G->VR_GRAB_GRENADE_POUCH_;
	v0 = v0 * qc::VRMetersToUnits();
	qc::VR_Carry_Throw(t, v0);
	// vr_propimp_lt_mass = propvalue(t, "mass");
	G->vr_propimp_lt_mass = QBUILTINF(qb::propvalue, t, QSTR(54238, "mass"));
	// vr_propimp_lt_dmg = VR_Thrown_Damage(t, vr_propimp_lt_speed * VRMetersToUnits()); // (what it deals what it hits)
	F(OFS_RETURN) = qc::VRMetersToUnits();
	G->vr_propimp_lt_dmg = qc::VR_Thrown_Damage(t, G->VR_GRAB_GRENADE_POUCH_ * F(OFS_RETURN));
	// vr_propimp_lt_thing = t;
	G->vr_propimp_lt_thing = Ent (t);
	// vr_propimp_lt_step++;
	G->vr_propimp_lt_step = G->vr_propimp_lt_step + 1.0f;
	// vr_propimp_lt_next = time + 1;
	G->vr_propimp_lt_next = G->time + 1.0f;
	// };
}

// vr_propimpact_test.qc:396
void VR_PropImp_BlastStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_BlastStep, 3);
	float gone, ternary_77507, ternary_77508, ternary_77510;
	int ternary, ternary_77504, ternary_77505, ternary_77506, boom;
	glm::vec3 at, v0;
	// makevectors('0 1 0' * self.v_viewangle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
	// vector at = self.origin + v_forward * 128 + '0 0 -24';
	at = (E(G->self)->origin + (G->v_forward * 128.0f)) + glm::vec3(0.0f, 0.0f, -24.0f);
	// if(vr_propimp_bl_crate != world)
	if (G->vr_propimp_bl_crate != G->world)
	{
		// float gone = VR_PropImp_Broken(vr_propimp_bl_crate);
		gone = qc::VR_PropImp_Broken(G->vr_propimp_bl_crate.ofs ());
		// vr_propimp_bl_step == 1 ? "AD's" : (vr_propimp_bl_step == 3 ? "AD's plasma (20)" :
		if (G->vr_propimp_bl_step == 1.0f)
		{
			ternary = QSTR(71142, "AD's");
		}
		else
		{
			if (G->vr_propimp_bl_step == 3.0f)
			{
				ternary_77504 = QSTR(71143, "AD's plasma (20)");
				// (vr_propimp_bl_step == 4 ? "Quake's 20 (plasma's before)" : "Quake's")),
			}
			else
			{
				if (G->vr_propimp_bl_step == 4.0f)
				{
					ternary_77505 = QSTR(71144, "Quake's 20 (plasma's before)");
				}
				else
				{
					ternary_77505 = QSTR(71145, "Quake's");
				}
				ternary_77504 = ternary_77505;
			}
			ternary = ternary_77504;
			// gone ? "broken" : "whole", gone ? 0 : vlen(vr_propimp_bl_crate.velocity), gone ? 0 : vlen(vr_propimp_bl_crate.origin - vr_propimp_bl_org)));
		}
		if (gone != 0.0f)
		{
			ternary_77506 = QSTR(54309, "broken");
		}
		else
		{
			ternary_77506 = QSTR(71146, "whole");
		}
		if (gone != 0.0f)
		{
			ternary_77507 = 0.0f;
		}
		else
		{
			ternary_77507 = qbi::vlen(E(G->vr_propimp_bl_crate)->velocity);
		}
		if (gone != 0.0f)
		{
			ternary_77508 = 0.0f;
		}
		else
		{
			ternary_77508 = qbi::vlen(E(G->vr_propimp_bl_crate)->origin - G->vr_propimp_bl_org);
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71141, "blastpush: %s blast: the crate %s, its speed %.0f u/s, moved..."), ternary, ternary_77506, ternary_77507, ternary_77508));
		// VR_PropImp_Done(vr_propimp_bl_crate);
		qc::VR_PropImp_Done(G->vr_propimp_bl_crate.ofs ());
		// vr_propimp_bl_crate = world;
		G->vr_propimp_bl_crate = G->world;
	}
	// if(vr_propimp_bl_step >= 4)
	if (G->vr_propimp_bl_step >= 4.0f)
	{
		// bprint("blastpush: done\n");
		QBUILTIN(qb::bprint, QSTR(71147, "blastpush: done\n"));
		// vr_propimp_bl_next = 0;
		G->vr_propimp_bl_next = 0.0f;
		// return;
		return;
	}
	// if(!vr_propimp_bl_pending)
	if (!G->vr_propimp_bl_pending)
	{
		// vr_propimp_bl_pending = VR_Crate_TestSpawn(at, 1, 0, FALSE);
		G->vr_propimp_bl_pending = Ent (qc::VR_Crate_TestSpawn(at, 1.0f, 0.0f, G->cVR_OffHand));
		// vr_propimp_bl_pending.health = 1000; // (thrown, not broken)
		Ent (G->vr_propimp_bl_pending).set (&qfields::health, 1000.0f);
		// vr_propimp_bl_next = time + 0.5;
		G->vr_propimp_bl_next = G->time + 0.5f;
		// return;
		return;
	}
	// vr_propimp_bl_crate = vr_propimp_bl_pending;
	G->vr_propimp_bl_crate = G->vr_propimp_bl_pending;
	// vr_propimp_bl_pending = world;
	G->vr_propimp_bl_pending = G->world;
	// vr_propimp_bl_org = vr_propimp_bl_crate.origin;
	G->vr_propimp_bl_org = E(G->vr_propimp_bl_crate)->origin;
	// entity boom = spawn();
	boom = QBUILTINI(qb::spawn);
	// setorigin(boom, (vr_propimp_bl_crate.absmin + vr_propimp_bl_crate.absmax) * 0.5 - v_forward * 48);
	v0 = (E(G->vr_propimp_bl_crate)->absmin + E(G->vr_propimp_bl_crate)->absmax) * 0.5f;
	QBUILTIN(qb::setorigin, boom, v0 - (G->v_forward * 48.0f));
	// if(vr_propimp_bl_step == 0)
	if (G->vr_propimp_bl_step == 0.0f)
	{
		// ad_T_RadiusDamage(boom, self, 60, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(boom, G->self.ofs (), 60.0f, G->world.ofs (), G->FL_CLIENT_);
		// else if(vr_propimp_bl_step == 2)
	}
	else if (G->vr_propimp_bl_step == 2.0f)
	{
		// boom.ad_classtype = ad_CT_PROJ_PLASMA;
		Ent (boom).set (&qfields::ad_classtype, G->ad_CT_PROJ_PLASMA);
		// ad_T_RadiusDamage(boom, self, 20, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(boom, G->self.ofs (), 20.0f, G->world.ofs (), G->FL_CLIENT_);
		// else
		// T_RadiusDamage(boom, self, vr_propimp_bl_step == 3 ? 20 : 60, world);
	}
	else
	{
		if (G->vr_propimp_bl_step == 3.0f)
		{
			ternary_77510 = 20.0f;
		}
		else
		{
			ternary_77510 = 60.0f;
		}
		qc::T_RadiusDamage(boom, G->self.ofs (), ternary_77510, G->world.ofs ());
		// remove(boom);
	}
	QBUILTIN(qb::remove, boom);
	// vr_propimp_bl_step++;
	G->vr_propimp_bl_step = G->vr_propimp_bl_step + 1.0f;
	// vr_propimp_bl_next = time + 0.25;
	G->vr_propimp_bl_next = G->time + 0.25f;
	// };
}

// vr_propimpact_test.qc:470
float VR_PropImp_FtSpeed (float c)
{
	const FnFrame frame (fnum::VR_PropImp_FtSpeed, 2);
	float t0;
	// float(float c) VR_PropImp_FtSpeed = { return 10 + 3 * mod(floor(c / 2), 3); };
	t0 = 3.0f * qc::mod(qbi::floor(c / 2.0f), 3.0f);
	return 10.0f + t0;
}

// vr_propimpact_test.qc:473
void VR_PropImp_FtClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FtClear, 4);
	// if(vr_propimp_ft_mon != world && vr_propimp_ft_mon.modelindex)
	if ((G->vr_propimp_ft_mon != G->world) && E(G->vr_propimp_ft_mon)->modelindex)
	{
		// remove(vr_propimp_ft_mon);
		QBUILTIN(qb::remove, G->vr_propimp_ft_mon);
	}
	// if(vr_propimp_ft_gun != world && vr_propimp_ft_gun.modelindex)
	if ((G->vr_propimp_ft_gun != G->world) && E(G->vr_propimp_ft_gun)->modelindex)
	{
		// remove(vr_propimp_ft_gun); // (its tank goes with it: VR_FuelTank_Think)
		QBUILTIN(qb::remove, G->vr_propimp_ft_gun);
		// else if(vr_propimp_ft_prop != world && vr_propimp_ft_prop.modelindex)
	}
	else if ((G->vr_propimp_ft_prop != G->world) && E(G->vr_propimp_ft_prop)->modelindex)
	{
		// VR_Carry_Forget(vr_propimp_ft_prop);
		qc::VR_Carry_Forget(G->vr_propimp_ft_prop.ofs ());
		// remove(vr_propimp_ft_prop);
		QBUILTIN(qb::remove, G->vr_propimp_ft_prop);
	}
	// vr_propimp_ft_mon = world;
	G->vr_propimp_ft_mon = G->world;
	// vr_propimp_ft_gun = world;
	G->vr_propimp_ft_gun = G->world;
	// vr_propimp_ft_prop = world;
	G->vr_propimp_ft_prop = G->world;
	// };
}

// vr_propimpact_test.qc:494
void VR_PropImp_FtStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FtStep, 4);
	float t3 = F(86994); // (read before written on a path: the VM's slot)
	float c, tank, ogre, speed, hurt, dmg, ternary_77519, ternary_77520, whole, ratio, ternary_77528, ok, t0;
	int t1 = I(77534); // (read before written on a path: the VM's slot)
	int at, oself, ternary, m, t, ternary_77522, ternary_77523, ternary_77524, ternary_77525, ternary_77526, ternary_77530, ternary_77531, ternary_77532;
	glm::vec3 fwd, mid, from, v0;
	// float c = vr_propimp_ft_case;
	c = G->vr_propimp_ft_case;
	// float tank = mod(c, 2) == 0;
	tank = qc::mod(c, 2.0f) == 0.0f;
	// float ogre = c >= 6;
	ogre = c >= 6.0f;
	// float speed = VR_PropImp_FtSpeed(c);
	speed = qc::VR_PropImp_FtSpeed(c);
	// entity at = vr_propimp_ft_at; // (where you stood at the start: you may be pushed about)
	at = G->vr_propimp_ft_at.ofs ();
	// makevectors('0 1 0' * at.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(at)->angles.y);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// if(vr_propimp_ft_phase == 0)
	if (G->vr_propimp_ft_phase == 0.0f)
	{
		// oself = self;
		oself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// self.classname = ogre ? "monster_ogre" : "monster_army";
		if (ogre != 0.0f)
		{
			ternary = QSTR(53624, "monster_ogre");
		}
		else
		{
			ternary = QSTR(53651, "monster_army");
		}
		game::self ().set (&qfields::classname, game::Str (ternary));
		// setorigin(self, at.origin + fwd * 200);
		QBUILTIN(qb::setorigin, G->self, E(at)->origin + (fwd * 200.0f));
		// self.angles_y = at.angles_y + 180;
		QSETF(G->self, fld::angles_y, 646474, E(at)->angles.y + 180.0f);
		// if(ogre) { monster_ogre(); } else { monster_army(); }
		if (ogre != 0.0f)
		{
			qc::monster_ogre();
		}
		else
		{
			qc::monster_army();
			// vr_propimp_ft_mon = self;
		}
		G->vr_propimp_ft_mon = G->self;
		// self = oself;
		G->self = Ent (oself);
		// if(tank)
		if (tank != 0.0f)
		{
			// vr_propimp_ft_gun = VR_ADWeapons_Make(at, 318, 130); // (a flamethrower lying with its tank)
			G->vr_propimp_ft_gun = Ent (qc::VR_ADWeapons_Make(at, 318.0f, 130.0f));
			// vr_propimp_ft_prop = VR_FuelTank_Of(vr_propimp_ft_gun);
			G->vr_propimp_ft_prop = Ent (qc::VR_FuelTank_Of(G->vr_propimp_ft_gun.ofs ()));
		}
		// vr_propimp_ft_phase = 1;
		G->vr_propimp_ft_phase = 1.0f;
		// vr_propimp_ft_frames = 0;
		G->vr_propimp_ft_frames = 0.0f;
		// return;
		return;
	}
	// vr_propimp_ft_frames++;
	G->vr_propimp_ft_frames = G->vr_propimp_ft_frames + 1.0f;
	// entity m = vr_propimp_ft_mon;
	m = G->vr_propimp_ft_mon.ofs ();
	// entity t = vr_propimp_ft_prop;
	t = G->vr_propimp_ft_prop.ofs ();
	// if(vr_propimp_ft_phase == 1)
	if (G->vr_propimp_ft_phase == 1.0f)
	{
		// if(vr_propimp_ft_frames < VR_PROPIMP_FT_SETTLE)
		if (G->vr_propimp_ft_frames < G->IID_LAVA_NAILS_)
		{
			// return;
			return;
		}
		// vector mid = (m.absmin + m.absmax) * 0.5;
		mid = (E(m)->absmin + E(m)->absmax) * 0.5f;
		// vector from = mid - fwd * (m.maxs_x + 40); // (40 units clear of its face)
		from = mid - (fwd * (E(m)->maxs.x + 40.0f));
		// from_z = m.absmin_z + 20; // (both as high: a small crate's middle, a little over the floor)
		from.z = E(m)->absmin.z + 20.0f;
		// if(tank)
		if (tank != 0.0f)
		{
			// if(t == world)
			if (t == G->world.ofs ())
			{
				// bprint("fueltankhit: no tank made with the flamethrower\n");
				QBUILTIN(qb::bprint, QSTR(71148, "fueltankhit: no tank made with the flamethrower\n"));
				// vr_propimp_ft_tankdmg = -1;
				G->vr_propimp_ft_tankdmg = -1.0f;
				// vr_propimp_ft_tankok = FALSE;
				G->vr_propimp_ft_tankok = G->cVR_OffHand;
				// vr_propimp_ft_phase = 3;
				G->vr_propimp_ft_phase = 3.0f;
				// return;
				return;
			}
			// VR_Carry_Start(self, cVR_MainHand, t);
			qc::VR_Carry_Start(G->self.ofs (), G->TRUE_, t);
			// VR_Carry_Forget(t);
			qc::VR_Carry_Forget(t);
			// t.carry_player = self;
			Ent (t).set (&qfields::carry_player, G->self);
			// setorigin(t, from);
			QBUILTIN(qb::setorigin, t, from);
			// VR_Carry_Loose(t);
			qc::VR_Carry_Loose(t);
			// else
			// t = VR_Crate_TestSpawn(from, 1, 0, FALSE);
		}
		else
		{
			t = qc::VR_Crate_TestSpawn(from, 1.0f, 0.0f, G->cVR_OffHand);
			// setorigin(t, t.origin + '0 0 4'); // (off the floor: it would slide on it)
			QBUILTIN(qb::setorigin, t, E(t)->origin + glm::vec3(0.0f, 0.0f, 4.0f));
			// t.flags = t.flags - (t.flags & FL_ONGROUND);
			t0 = E(t)->flags - (float)((int)E(t)->flags & (int)G->FL_ONGROUND_);
			Ent (t).set (&qfields::flags, t0);
			// t.vr_prop_mass = max(0.2, cvar_hget(cvarh_vr_adgun_tank_mass)); // (as heavy as the tank)
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_adgun_tank_mass);
			F(OFS_RETURN) = qbi::max_(0.200000003f, F(OFS_RETURN));
			Ent (t).set (&qfields::vr_prop_mass, F(OFS_RETURN));
			// t.carry_player = self;
			Ent (t).set (&qfields::carry_player, G->self);
			// VR_Carry_Loose(t);
			qc::VR_Carry_Loose(t);
			// vr_propimp_ft_prop = t;
			G->vr_propimp_ft_prop = Ent (t);
			// t.vr_spin = '0 0 0';
		}
		Ent (t).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
		// t.angles = '0 0 0';
		Ent (t).set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
		// m.health = 1000;
		Ent (m).set (&qfields::health, 1000.0f);
		// vr_propimp_ft_h0 = m.health;
		G->vr_propimp_ft_h0 = E(m)->health;
		// vr_propimp_ft_bursts = vr_fueltank_bursts;
		G->vr_propimp_ft_bursts = G->vr_fueltank_bursts;
		// VR_Carry_Throw(t, fwd * speed * VRMetersToUnits());
		v0 = fwd * speed;
		v0 = v0 * qc::VRMetersToUnits();
		qc::VR_Carry_Throw(t, v0);
		// dprint(sprintf("fueltankhit: thrown from %v (box %v %v), the monster's middle %v\n", t.origin, t.mins, t.maxs, mid));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(71149, "fueltankhit: thrown from %v (box %v %v), the monster's middl..."), E(t)->origin, E(t)->mins, E(t)->maxs, mid));
		// vr_propimp_ft_phase = 2;
		G->vr_propimp_ft_phase = 2.0f;
		// vr_propimp_ft_frames = 0;
		G->vr_propimp_ft_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_propimp_ft_phase == 2)
	if (G->vr_propimp_ft_phase == 2.0f)
	{
		// float hurt = m.health < vr_propimp_ft_h0;
		hurt = E(m)->health < G->vr_propimp_ft_h0;
		// if(!hurt && t.throwhit == QVR_THROWHIT_NEVER_HIT && vr_propimp_ft_frames < VR_PROPIMP_FT_GIVEUP)
		t0 = !hurt;
		if (QI(t0))
		{
			t1 = QI(E(t)->throwhit == G->cVR_OffHand);
		}
		t0 = t0 && QF(t1);
		t1 = QI(G->vr_propimp_ft_frames < G->VR_PROPIMP_FT_GIVEUP_);
		if (t0 && QF(t1))
		{
			// return;
			return;
		}
		// float dmg = hurt ? vr_propimp_ft_h0 - m.health : (vr_propimp_ft_frames >= VR_PROPIMP_FT_GIVEUP ? -1 : 0);
		if (hurt != 0.0f)
		{
			ternary_77519 = G->vr_propimp_ft_h0 - E(m)->health;
		}
		else
		{
			if (G->vr_propimp_ft_frames >= G->VR_PROPIMP_FT_GIVEUP_)
			{
				ternary_77520 = -1.0f;
			}
			else
			{
				ternary_77520 = 0.0f;
			}
			ternary_77519 = ternary_77520;
		}
		dmg = ternary_77519;
		// float whole = !tank || (t.modelindex && t.health == t.max_health && vr_fueltank_bursts == vr_propimp_ft_bursts);
		t0 = !tank;
		if (!QI(t0))
		{
			t1 = QI(E(t)->modelindex);
			t3 = QF(t1) != 0.0f;
			if (QI(t3))
			{
				t3 = E(t)->health == E(t)->max_health;
			}
			t1 = QI(QF(t1) && t3);
			t3 = G->vr_fueltank_bursts == G->vr_propimp_ft_bursts;
			t1 = QI(QF(t1) && t3);
		}
		whole = t0 || QF(t1);
		// bprint(strcat(sprintf("fueltankhit: %s (%.1f kg) at %g m/s into the %s: ", tank ? "fuel tank" : "small crate",
		if (tank != 0.0f)
		{
			ternary_77522 = QSTR(70616, "fuel tank");
		}
		else
		{
			ternary_77522 = QSTR(71116, "small crate");
			// propvalue(t, "mass"), speed, ogre ? "ogre" : "grunt"),
		}
		QBUILTIN(qb::propvalue, t, QSTR(54238, "mass"));
		t1 = QI(F(OFS_RETURN));
		if (ogre != 0.0f)
		{
			ternary_77523 = QSTR(55674, "ogre");
		}
		else
		{
			ternary_77523 = QSTR(55662, "grunt");
		}
		QBUILTIN(qb::sprintf, QSTR(71150, "fueltankhit: %s (%.1f kg) at %g m/s into the %s: "), ternary_77522, t1, speed, ternary_77523);
		// strcat(sprintf("%s after %g frames%s", dmg < 0 ? "no hit" : sprintf("%.1f damage", dmg), vr_propimp_ft_frames,
		t1 = QI(F(OFS_RETURN));
		if (dmg < 0.0f)
		{
			ternary_77524 = QSTR(71152, "no hit");
		}
		else
		{
			ternary_77524 = QBUILTINI(qb::sprintf, QSTR(71153, "%.1f damage"), dmg);
			// tank ? (whole ? ", the tank whole" : ", the tank hurt or burst") : ""),
		}
		if (tank != 0.0f)
		{
			if (whole != 0.0f)
			{
				ternary_77525 = QSTR(71154, ", the tank whole");
			}
			else
			{
				ternary_77525 = QSTR(71155, ", the tank hurt or burst");
			}
			ternary_77526 = ternary_77525;
		}
		else
		{
			ternary_77526 = QSTR(53425, "");
		}
		QBUILTIN(qb::sprintf, QSTR(71151, "%s after %g frames%s"), ternary_77524, G->vr_propimp_ft_frames, ternary_77526);
		// sprintf(" (it at %v, the monster's middle %v)\n", t.origin, (m.absmin + m.absmax) * 0.5))));
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::sprintf, QSTR(71156, " (it at %v, the monster's middle %v)\n"), E(t)->origin, (E(m)->absmin + E(m)->absmax) * 0.5f);
		QBUILTIN(qb::strcat, t0, F(OFS_RETURN));
		QBUILTIN(qb::bprint, QBUILTINF(qb::strcat, t1, F(OFS_RETURN)));
		// if(tank)
		if (tank != 0.0f)
		{
			// vr_propimp_ft_tankdmg = dmg;
			G->vr_propimp_ft_tankdmg = dmg;
			// vr_propimp_ft_tankok = whole;
			G->vr_propimp_ft_tankok = whole;
			// else
			// float ratio = dmg > 0 ? vr_propimp_ft_tankdmg / dmg : 0;
		}
		else
		{
			if (dmg > 0.0f)
			{
				ternary_77528 = G->vr_propimp_ft_tankdmg / dmg;
			}
			else
			{
				ternary_77528 = 0.0f;
			}
			ratio = ternary_77528;
			// float ok = vr_propimp_ft_tankdmg > 0 && vr_propimp_ft_tankok && (dmg <= 0 || (ratio >= 0.3 && ratio <= 3));
			t0 = (G->vr_propimp_ft_tankdmg > 0.0f) && G->vr_propimp_ft_tankok;
			if (QI(t0))
			{
				t1 = QI(dmg <= 0.0f);
				if (!t1)
				{
					t3 = (ratio >= 0.300000012f) && (ratio <= 3.0f);
				}
				t1 = QI(QF(t1) || t3);
			}
			ok = t0 && QF(t1);
			// bprint(sprintf("fueltankhit: %s at %g m/s: tank %.1f, crate %.1f (x%.2f%s): %s\n", ogre ? "ogre" : "grunt", speed,
			if (ogre != 0.0f)
			{
				ternary_77530 = QSTR(55674, "ogre");
			}
			else
			{
				ternary_77530 = QSTR(55662, "grunt");
				// vr_propimp_ft_tankdmg, dmg, ratio, dmg > 0 ? "" : ", the crate missed", ok ? "passed" : "FAILED"));
			}
			if (dmg > 0.0f)
			{
				ternary_77531 = QSTR(53425, "");
			}
			else
			{
				ternary_77531 = QSTR(71158, ", the crate missed");
			}
			if (ok != 0.0f)
			{
				ternary_77532 = QSTR(71159, "passed");
			}
			else
			{
				ternary_77532 = QSTR(71160, "FAILED");
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71157, "fueltankhit: %s at %g m/s: tank %.1f, crate %.1f (x%.2f%s): ..."), ternary_77530, speed, G->vr_propimp_ft_tankdmg, dmg, ratio, ternary_77531, ternary_77532));
			// VR_Test_Count(ok);
			qc::VR_Test_Count(ok);
			// vr_propimp_ft_phase = 3;
		}
		G->vr_propimp_ft_phase = 3.0f;
	}
	// VR_PropImp_FtClear();
	qc::VR_PropImp_FtClear();
	// vr_propimp_ft_case++;
	G->vr_propimp_ft_case = G->vr_propimp_ft_case + 1.0f;
	// vr_propimp_ft_phase = 0;
	G->vr_propimp_ft_phase = 0.0f;
	// if(vr_propimp_ft_case >= 12)
	if (G->vr_propimp_ft_case >= 12.0f)
	{
		// vr_propimp_ft_on = FALSE;
		G->vr_propimp_ft_on = G->cVR_OffHand;
		// cvar_set("vr_adgun_tank_rope", ftos(vr_propimp_ft_rope));
		QBUILTIN(qb::ftos, G->vr_propimp_ft_rope);
		QBUILTIN(qb::cvar_set, QSTR(51174, "vr_adgun_tank_rope"), F(OFS_RETURN));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
	}
	// };
}

// vr_propimpact_test.qc:650
float VR_PropImp_FhSpeed (float c)
{
	const FnFrame frame (fnum::VR_PropImp_FhSpeed, 2);
	float ternary, t0;
	// float(float c) VR_PropImp_FhSpeed = { return c < 6 ? 13 + 3 * floor(c / 2) : 13; };
	if (c < 6.0f)
	{
		t0 = 3.0f * qbi::floor(c / 2.0f);
		ternary = 13.0f + t0;
		return ternary;
	}
	ternary = 13.0f;
	return ternary;
}

// vr_propimpact_test.qc:654
int VR_PropImp_FhFlail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FhFlail, 4);
	float t0, t1;
	int w;
	// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
	w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!w) break;
		// if(VR_FlailHead_IsFlail(w) && w.vr_drop_born == time)
		t0 = qc::VR_FlailHead_IsFlail(w);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(w)->vr_drop_born == G->time;
		}
		if (t0 && t1)
		{
			// return w;
			return w;
		}
		// }
		w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return world;
	return G->world.ofs ();
}

// vr_propimpact_test.qc:667
int VR_PropImp_FhRemake (int w, int xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FhRemake, 2);
	int h;
	// entity h = VR_FlailHead_Of(w);
	h = qc::VR_FlailHead_Of(w);
	// if(h)
	if (h)
	{
		// w.vr_fuellink = world;
		Ent (w).set (&qfields::vr_fuellink, G->world);
		// remove(h);
		QBUILTIN(qb::remove, h);
	}
	// VR_FlailHead_Attach(w, xFrom);
	qc::VR_FlailHead_Attach(w, xFrom);
	// return VR_FlailHead_Of(w);
	return qc::VR_FlailHead_Of(w);
}

// vr_propimpact_test.qc:679
void VR_PropImp_FhClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FhClear, 4);
	// if(vr_propimp_fh_mon != world && vr_propimp_fh_mon.modelindex)
	if ((G->vr_propimp_fh_mon != G->world) && E(G->vr_propimp_fh_mon)->modelindex)
	{
		// remove(vr_propimp_fh_mon);
		QBUILTIN(qb::remove, G->vr_propimp_fh_mon);
	}
	// if(vr_propimp_fh_gun != world && vr_propimp_fh_gun.modelindex)
	if ((G->vr_propimp_fh_gun != G->world) && E(G->vr_propimp_fh_gun)->modelindex)
	{
		// remove(vr_propimp_fh_gun); // (its head goes with it: VR_FlailHead_Think)
		QBUILTIN(qb::remove, G->vr_propimp_fh_gun);
		// else if(vr_propimp_fh_prop != world && vr_propimp_fh_prop.modelindex)
	}
	else if ((G->vr_propimp_fh_prop != G->world) && E(G->vr_propimp_fh_prop)->modelindex)
	{
		// VR_Carry_Forget(vr_propimp_fh_prop);
		qc::VR_Carry_Forget(G->vr_propimp_fh_prop.ofs ());
		// remove(vr_propimp_fh_prop);
		QBUILTIN(qb::remove, G->vr_propimp_fh_prop);
	}
	// vr_propimp_fh_mon = world;
	G->vr_propimp_fh_mon = G->world;
	// vr_propimp_fh_gun = world;
	G->vr_propimp_fh_gun = G->world;
	// vr_propimp_fh_prop = world;
	G->vr_propimp_fh_prop = G->world;
	// };
}

// vr_propimpact_test.qc:700
void VR_PropImp_FhStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FhStep, 3);
	float t2 = F(86981); // (read before written on a path: the VM's slot)
	float c, crate, onYou, speed, m2u, ternary, ternary_77534, dmg, spared, ok, ratio, ternary_77546, t0;
	int at, oself, m, target, ternary_77515, t, w, ternary_77533, ternary_77535, what, ternary_77539, how, ternary_77541, into, ternary_77543, ternary_77547, ternary_77548, ternary_77549;
	glm::vec3 fwd, right, mid, ternary_77521, from, ternary_77527, vel, v0;
	// float c = vr_propimp_fh_case;
	c = G->vr_propimp_fh_case;
	// float crate = (c < 6 && mod(c, 2) == 1);
	t0 = c < 6.0f;
	if (QI(t0))
	{
		t2 = qc::mod(c, 2.0f) == 1.0f;
	}
	crate = t0 && t2;
	// float onYou = (c == 7);
	onYou = c == 7.0f;
	// float speed = VR_PropImp_FhSpeed(c);
	speed = qc::VR_PropImp_FhSpeed(c);
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// entity at = vr_propimp_fh_at;
	at = G->vr_propimp_fh_at.ofs ();
	// makevectors('0 1 0' * at.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(at)->angles.y);
	// vector fwd = v_forward, right = v_right;
	fwd = G->v_forward;
	right = G->v_right;
	// if(vr_propimp_fh_phase == 0)
	if (G->vr_propimp_fh_phase == 0.0f)
	{
		// if(!onYou)
		if (!QI(onYou))
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = spawn();
			G->self = Ent (QBUILTINI(qb::spawn));
			// self.classname = "monster_army";
			game::self ().set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
			// setorigin(self, at.origin + fwd * 200);
			QBUILTIN(qb::setorigin, G->self, E(at)->origin + (fwd * 200.0f));
			// self.angles_y = at.angles_y + 180;
			QSETF(G->self, fld::angles_y, 646860, E(at)->angles.y + 180.0f);
			// monster_army();
			qc::monster_army();
			// vr_propimp_fh_mon = self;
			G->vr_propimp_fh_mon = G->self;
			// self = oself;
			G->self = Ent (oself);
		}
		// if(!crate)
		if (!QI(crate))
		{
			// VR_ADWeapons_Make(at, 346, onYou ? 60 : 130); // (the death sergeant's flail lying with its head)
			if (onYou != 0.0f)
			{
				ternary = 60.0f;
			}
			else
			{
				ternary = 130.0f;
			}
			qc::VR_ADWeapons_Make(at, 346.0f, ternary);
			// vr_propimp_fh_gun = VR_PropImp_FhFlail();
			G->vr_propimp_fh_gun = Ent (qc::VR_PropImp_FhFlail());
			// vr_propimp_fh_prop = VR_FlailHead_Of(vr_propimp_fh_gun);
			G->vr_propimp_fh_prop = Ent (qc::VR_FlailHead_Of(G->vr_propimp_fh_gun.ofs ()));
		}
		// vr_propimp_fh_phase = 1;
		G->vr_propimp_fh_phase = 1.0f;
		// vr_propimp_fh_frames = 0;
		G->vr_propimp_fh_frames = 0.0f;
		// return;
		return;
	}
	// vr_propimp_fh_frames++;
	G->vr_propimp_fh_frames = G->vr_propimp_fh_frames + 1.0f;
	// entity m = vr_propimp_fh_mon;
	m = G->vr_propimp_fh_mon.ofs ();
	// entity target = onYou ? self : m;
	if (onYou != 0.0f)
	{
		ternary_77515 = G->self.ofs ();
	}
	else
	{
		ternary_77515 = m;
	}
	target = ternary_77515;
	// entity t = vr_propimp_fh_prop;
	t = G->vr_propimp_fh_prop.ofs ();
	// entity w = vr_propimp_fh_gun;
	w = G->vr_propimp_fh_gun.ofs ();
	// if(vr_propimp_fh_phase == 1)
	if (G->vr_propimp_fh_phase == 1.0f)
	{
		// if(vr_propimp_fh_frames < VR_PROPIMP_FT_SETTLE)
		if (G->vr_propimp_fh_frames < G->IID_LAVA_NAILS_)
		{
			// return;
			return;
		}
		// vector mid = onYou ? self.origin + '0 0 8' : (m.absmin + m.absmax) * 0.5;
		if (onYou != 0.0f)
		{
			ternary_77521 = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 8.0f);
		}
		else
		{
			ternary_77521 = (E(m)->absmin + E(m)->absmax) * 0.5f;
		}
		mid = ternary_77521;
		// vector from = onYou ? self.origin + fwd * (self.maxs_x + 40) + '0 0 8' : mid - fwd * (m.maxs_x + 40);
		if (onYou != 0.0f)
		{
			ternary_77527 = (E(G->self)->origin + (fwd * (E(G->self)->maxs.x + 40.0f))) + glm::vec3(0.0f, 0.0f, 8.0f);
		}
		else
		{
			ternary_77527 = mid - (fwd * (E(m)->maxs.x + 40.0f));
		}
		from = ternary_77527;
		// if(!onYou)
		if (!QI(onYou))
		{
			// from_z = m.absmin_z + 20;
			from.z = E(m)->absmin.z + 20.0f;
		}
		// if(!crate && (w == world || t == world))
		t0 = !crate;
		if (QI(t0))
		{
			t2 = (w == G->world.ofs ()) || (t == G->world.ofs ());
		}
		if (t0 && t2)
		{
			// bprint(sprintf("flailhead_hit: case %g: no flail or head made (AD mounted?)\n", c));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71161, "flailhead_hit: case %g: no flail or head made (AD mounted?)\n"), c));
			// vr_test_fail++;
			G->vr_test_fail = G->vr_test_fail + 1.0f;
			// vr_propimp_fh_phase = 3;
			G->vr_propimp_fh_phase = 3.0f;
			// return;
			return;
		}
		// vector vel = fwd * speed * m2u;
		vel = (fwd * speed) * m2u;
		// if(crate)
		if (crate != 0.0f)
		{
			// t = VR_Crate_TestSpawn(from, 1, 0, FALSE);
			t = qc::VR_Crate_TestSpawn(from, 1.0f, 0.0f, G->cVR_OffHand);
			// setorigin(t, t.origin + '0 0 4');
			QBUILTIN(qb::setorigin, t, E(t)->origin + glm::vec3(0.0f, 0.0f, 4.0f));
			// t.flags = t.flags - (t.flags & FL_ONGROUND);
			t0 = E(t)->flags - (float)((int)E(t)->flags & (int)G->FL_ONGROUND_);
			Ent (t).set (&qfields::flags, t0);
			// t.vr_prop_mass = max(0.2, cvar_hget(cvarh_vr_flail_mass)); // (as heavy as the head)
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flail_mass);
			F(OFS_RETURN) = qbi::max_(0.200000003f, F(OFS_RETURN));
			Ent (t).set (&qfields::vr_prop_mass, F(OFS_RETURN));
			// vr_propimp_fh_prop = t;
			G->vr_propimp_fh_prop = Ent (t);
			// else if(c == 7)
		}
		else if (c == 7.0f)
		{
			// setorigin(w, self.origin + right * 48 + fwd * 24);
			v0 = E(G->self)->origin + (right * 48.0f);
			QBUILTIN(qb::setorigin, w, v0 + (fwd * 24.0f));
			// vel = -vel;
			vel = glm::vec3(0.0f, 0.0f, 0.0f) - vel;
			// self.vr_flail_head = from; // (where the engine left your hand's head, flying back at you)
			game::self ().set (&qfields::vr_flail_head, from);
			// self.vr_flail_headvel = vel;
			game::self ().set (&qfields::vr_flail_headvel, vel);
			// t = VR_PropImp_FhRemake(w, self);
			t = qc::VR_PropImp_FhRemake(w, G->self.ofs ());
			// vr_propimp_fh_prop = t;
			G->vr_propimp_fh_prop = Ent (t);
			// else if(c >= 8)
		}
		else if (c >= 8.0f)
		{
			// setorigin(w, m.origin + right * 4 + '0 0 8'); // (the handle at its feet: dropped)
			QBUILTIN(qb::setorigin, w, (E(m)->origin + (right * 4.0f)) + glm::vec3(0.0f, 0.0f, 8.0f));
			// t = VR_PropImp_FhRemake(w, c == 9 ? m : world); // (9 its drop: its grace; 8 none: the control)
			if (c == 9.0f)
			{
				ternary_77533 = m;
			}
			else
			{
				ternary_77533 = G->world.ofs ();
			}
			t = qc::VR_PropImp_FhRemake(w, ternary_77533);
			// vr_propimp_fh_prop = t;
			G->vr_propimp_fh_prop = Ent (t);
			// vel = normalize(mid - t.origin) * speed * m2u;
			v0 = qbi::normalize(mid - E(t)->origin) * speed;
			vel = v0 * m2u;
			// else
			// setorigin(t, from);
		}
		else
		{
			QBUILTIN(qb::setorigin, t, from);
			// if(t == world)
		}
		if (t == G->world.ofs ())
		{
			// bprint(sprintf("flailhead_hit: case %g: no head made again\n", c));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71162, "flailhead_hit: case %g: no head made again\n"), c));
			// vr_test_fail++;
			G->vr_test_fail = G->vr_test_fail + 1.0f;
			// vr_propimp_fh_phase = 3;
			G->vr_propimp_fh_phase = 3.0f;
			// return;
			return;
		}
		// t.vr_spin = '0 0 0';
		Ent (t).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
		// if(c == 6)
		if (c == 6.0f)
		{
			// VR_Carry_Start(self, cVR_MainHand, t);
			qc::VR_Carry_Start(G->self.ofs (), G->TRUE_, t);
			// VR_Carry_Forget(t);
			qc::VR_Carry_Forget(t);
			// t.carry_player = self;
			Ent (t).set (&qfields::carry_player, G->self);
			// VR_Carry_Loose(t);
			qc::VR_Carry_Loose(t);
			// VR_Carry_Throw(t, vel);
			qc::VR_Carry_Throw(t, vel);
			// else
			// t.velocity = vel; // (flung: no hand's throw)
		}
		else
		{
			Ent (t).set (&qfields::velocity, vel);
			// target.health = 1000;
		}
		Ent (target).set (&qfields::health, 1000.0f);
		// vr_propimp_fh_h0 = target.health;
		G->vr_propimp_fh_h0 = E(target)->health;
		// vr_propimp_fh_mass = t.vr_prop_mass > 0 ? t.vr_prop_mass : propvalue(t, "mass");
		if (E(t)->vr_prop_mass > 0.0f)
		{
			ternary_77534 = E(t)->vr_prop_mass;
		}
		else
		{
			ternary_77534 = QBUILTINF(qb::propvalue, t, QSTR(54238, "mass"));
		}
		G->vr_propimp_fh_mass = ternary_77534;
		// vr_propimp_fh_last = target.health;
		G->vr_propimp_fh_last = E(target)->health;
		// vr_propimp_fh_hits = 0;
		G->vr_propimp_fh_hits = 0.0f;
		// vr_propimp_fh_first = -1;
		G->vr_propimp_fh_first = -1.0f;
		// vr_propimp_fh_spared0 = vr_flailhead_spared;
		G->vr_propimp_fh_spared0 = G->vr_flailhead_spared;
		// dprint(sprintf("flailhead_hit: case %g from %v at %v, the target's middle %v\n", c, t.origin, vel, mid));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(71163, "flailhead_hit: case %g from %v at %v, the target's middle %v..."), c, E(t)->origin, vel, mid));
		// vr_propimp_fh_phase = 2;
		G->vr_propimp_fh_phase = 2.0f;
		// vr_propimp_fh_frames = 0;
		G->vr_propimp_fh_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_propimp_fh_phase == 2)
	if (G->vr_propimp_fh_phase == 2.0f)
	{
		// if(target.health < vr_propimp_fh_last)
		if (E(target)->health < G->vr_propimp_fh_last)
		{
			// vr_propimp_fh_hits++;
			G->vr_propimp_fh_hits = G->vr_propimp_fh_hits + 1.0f;
			// if(vr_propimp_fh_first < 0)
			if (G->vr_propimp_fh_first < 0.0f)
			{
				// vr_propimp_fh_first = vr_propimp_fh_frames;
				G->vr_propimp_fh_first = G->vr_propimp_fh_frames;
			}
			// vr_propimp_fh_last = target.health;
		}
		G->vr_propimp_fh_last = E(target)->health;
		// if(vr_propimp_fh_first >= 0 ? vr_propimp_fh_frames < vr_propimp_fh_first + VR_PROPIMP_FH_AFTER :
		if (G->vr_propimp_fh_first >= 0.0f)
		{
			ternary_77535 = QI(G->vr_propimp_fh_frames < (G->vr_propimp_fh_first + G->VR_ARC_SETTLE_));
			// vr_propimp_fh_frames < VR_PROPIMP_FH_GIVEUP)
		}
		else
		{
			ternary_77535 = QI(G->vr_propimp_fh_frames < G->VR_PROPIMP_FT_GIVEUP_);
		}
		if (ternary_77535)
		{
			// return;
			return;
		}
		// float dmg = vr_propimp_fh_h0 - target.health;
		dmg = G->vr_propimp_fh_h0 - E(target)->health;
		// float spared = vr_flailhead_spared - vr_propimp_fh_spared0;
		spared = G->vr_flailhead_spared - G->vr_propimp_fh_spared0;
		// string what = crate ? "small crate" : "flail head";
		if (crate != 0.0f)
		{
			ternary_77539 = QSTR(71116, "small crate");
		}
		else
		{
			ternary_77539 = QSTR(70820, "flail head");
		}
		what = ternary_77539;
		// string how = c == 6 ? "thrown" : "flung";
		if (c == 6.0f)
		{
			ternary_77541 = QSTR(55241, "thrown");
		}
		else
		{
			ternary_77541 = QSTR(71164, "flung");
		}
		how = ternary_77541;
		// string into = onYou ? "you" : "a grunt";
		if (onYou != 0.0f)
		{
			ternary_77543 = QSTR(55862, "you");
		}
		else
		{
			ternary_77543 = QSTR(71165, "a grunt");
		}
		into = ternary_77543;
		// if(c == 7) { what = "your hand's flail head"; }
		if (c == 7.0f)
		{
			what = QSTR(71166, "your hand's flail head");
		}
		// if(c == 9) { what = "its own dropped flail head"; }
		if (c == 9.0f)
		{
			what = QSTR(71167, "its own dropped flail head");
		}
		// bprint(sprintf("flailhead_hit: %s (%.1f kg) %s at %g m/s into %s", what, vr_propimp_fh_mass, how, speed, into));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71168, "flailhead_hit: %s (%.1f kg) %s at %g m/s into %s"), what, G->vr_propimp_fh_mass, how, speed, into));
		// bprint(sprintf(": %.1f damage, %g hits, %g spared\n", dmg, vr_propimp_fh_hits, spared));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71169, ": %.1f damage, %g hits, %g spared\n"), dmg, G->vr_propimp_fh_hits, spared));
		// float ok = -1;
		ok = -1.0f;
		// if(c < 6 && !crate)
		if ((c < 6.0f) && (!crate))
		{
			// vr_propimp_fh_headdmg = dmg;
			G->vr_propimp_fh_headdmg = dmg;
			// vr_propimp_fh_headhits = vr_propimp_fh_hits;
			G->vr_propimp_fh_headhits = G->vr_propimp_fh_hits;
			// else if(crate)
		}
		else if (crate != 0.0f)
		{
			// float ratio = dmg > 0 ? vr_propimp_fh_headdmg / dmg : 0;
			if (dmg > 0.0f)
			{
				ternary_77546 = G->vr_propimp_fh_headdmg / dmg;
			}
			else
			{
				ternary_77546 = 0.0f;
			}
			ratio = ternary_77546;
			// ok = (vr_propimp_fh_headdmg > 0 && vr_propimp_fh_headhits == 1 && (dmg <= 0 || (ratio >= 0.3 && ratio <= 3)));
			t2 = G->vr_propimp_fh_headhits == 1.0f;
			ok = ((G->vr_propimp_fh_headdmg > 0.0f) && t2) && (dmg <= 0.0f || ((ratio >= 0.300000012f) && (ratio <= 3.0f)));
			// vr_propimp_fh_headdmg, vr_propimp_fh_headhits, dmg, ratio, dmg > 0 ? "" : ", the crate missed",
			if (dmg > 0.0f)
			{
				ternary_77547 = QSTR(53425, "");
			}
			else
			{
				ternary_77547 = QSTR(71158, ", the crate missed");
				// ok ? "passed" : "FAILED"));
			}
			if (ok != 0.0f)
			{
				ternary_77548 = QSTR(71159, "passed");
			}
			else
			{
				ternary_77548 = QSTR(71160, "FAILED");
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71170, "flailhead_hit: flung at %g m/s: head %.1f (%g hits), crate %..."), speed, G->vr_propimp_fh_headdmg, G->vr_propimp_fh_headhits, dmg, ratio, ternary_77547, ternary_77548));
			// else if(c == 6 || c == 8)
		}
		else if ((c == 6.0f) || (c == 8.0f))
		{
			// ok = (dmg > 0 && vr_propimp_fh_hits == 1);
			ok = (dmg > 0.0f) && (G->vr_propimp_fh_hits == 1.0f);
			// else
			// ok = dmg <= 0;
		}
		else
		{
			ok = dmg <= 0.0f;
			// if(ok >= 0)
		}
		if (ok >= 0.0f)
		{
			// if(!crate)
			if (!QI(crate))
			{
				// bprint(sprintf("flailhead_hit: case %g: %s\n", c, ok ? "passed" : "FAILED"));
				if (ok != 0.0f)
				{
					ternary_77549 = QSTR(71159, "passed");
				}
				else
				{
					ternary_77549 = QSTR(71160, "FAILED");
				}
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71171, "flailhead_hit: case %g: %s\n"), c, ternary_77549));
			}
			// VR_Test_Count(ok);
			qc::VR_Test_Count(ok);
		}
		// vr_propimp_fh_phase = 3;
		G->vr_propimp_fh_phase = 3.0f;
	}
	// if(onYou)
	if (onYou != 0.0f)
	{
		// self.health = vr_propimp_fh_health;
		game::self ().set (&qfields::health, G->vr_propimp_fh_health);
	}
	// VR_PropImp_FhClear();
	qc::VR_PropImp_FhClear();
	// vr_propimp_fh_case++;
	G->vr_propimp_fh_case = G->vr_propimp_fh_case + 1.0f;
	// vr_propimp_fh_phase = 0;
	G->vr_propimp_fh_phase = 0.0f;
	// if(vr_propimp_fh_case >= 10)
	if (G->vr_propimp_fh_case >= 10.0f)
	{
		// vr_propimp_fh_on = FALSE;
		G->vr_propimp_fh_on = G->cVR_OffHand;
		// cvar_set("vr_flail_chain", ftos(vr_propimp_fh_chain));
		QBUILTIN(qb::ftos, G->vr_propimp_fh_chain);
		QBUILTIN(qb::cvar_set, QSTR(52163, "vr_flail_chain"), F(OFS_RETURN));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
	}
	// };
}

// vr_propimpact_test.qc:912
void VR_PropImp_MtClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_MtClear, 4);
	// if(vr_propimp_mt_mon != world && vr_propimp_mt_mon.modelindex)
	if ((G->vr_propimp_mt_mon != G->world) && E(G->vr_propimp_mt_mon)->modelindex)
	{
		// remove(vr_propimp_mt_mon);
		QBUILTIN(qb::remove, G->vr_propimp_mt_mon);
	}
	// if(vr_propimp_mt_mag != world && vr_propimp_mt_mag.modelindex)
	if ((G->vr_propimp_mt_mag != G->world) && E(G->vr_propimp_mt_mag)->modelindex)
	{
		// VR_Carry_Forget(vr_propimp_mt_mag);
		qc::VR_Carry_Forget(G->vr_propimp_mt_mag.ofs ());
		// remove(vr_propimp_mt_mag);
		QBUILTIN(qb::remove, G->vr_propimp_mt_mag);
	}
	// vr_propimp_mt_mon = world;
	G->vr_propimp_mt_mon = G->world;
	// vr_propimp_mt_mag = world;
	G->vr_propimp_mt_mag = G->world;
	// };
}

// vr_propimpact_test.qc:928
void VR_PropImp_MtStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_MtStep, 4);
	float c, ternary, ternary_77513, ternary_77514, hurt, dmg, flinch, pain, ok, t0;
	int t1 = I(77522); // (read before written on a path: the VM's slot)
	int oself, m, t, ternary_77520;
	glm::vec3 fwd, mid, from, v0;
	// float c = vr_propimp_mt_case;
	c = G->vr_propimp_mt_case;
	// makevectors('0 1 0' * vr_propimp_mt_at.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->vr_propimp_mt_at)->angles.y);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// if(vr_propimp_mt_phase == 0)
	if (G->vr_propimp_mt_phase == 0.0f)
	{
		// oself = self;
		oself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// self.classname = "monster_army";
		game::self ().set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
		// setorigin(self, vr_propimp_mt_at.origin + fwd * 200);
		QBUILTIN(qb::setorigin, G->self, E(G->vr_propimp_mt_at)->origin + (fwd * 200.0f));
		// self.angles_y = vr_propimp_mt_at.angles_y + 180;
		QSETF(G->self, fld::angles_y, 647267, E(G->vr_propimp_mt_at)->angles.y + 180.0f);
		// monster_army();
		qc::monster_army();
		// vr_propimp_mt_mon = self;
		G->vr_propimp_mt_mon = G->self;
		// self = oself;
		G->self = Ent (oself);
		// vr_propimp_mt_phase = 1;
		G->vr_propimp_mt_phase = 1.0f;
		// vr_propimp_mt_frames = 0;
		G->vr_propimp_mt_frames = 0.0f;
		// return;
		return;
	}
	// vr_propimp_mt_frames++;
	G->vr_propimp_mt_frames = G->vr_propimp_mt_frames + 1.0f;
	// entity m = vr_propimp_mt_mon;
	m = G->vr_propimp_mt_mon.ofs ();
	// entity t = vr_propimp_mt_mag;
	t = G->vr_propimp_mt_mag.ofs ();
	// if(vr_propimp_mt_phase == 1)
	if (G->vr_propimp_mt_phase == 1.0f)
	{
		// if(vr_propimp_mt_frames < VR_PROPIMP_FT_SETTLE)
		if (G->vr_propimp_mt_frames < G->IID_LAVA_NAILS_)
		{
			// return;
			return;
		}
		// vector mid = (m.absmin + m.absmax) * 0.5;
		mid = (E(m)->absmin + E(m)->absmax) * 0.5f;
		// vector from = mid - fwd * (m.maxs_x + 40);
		from = mid - (fwd * (E(m)->maxs.x + 40.0f));
		// t = VR_Reload_MakeRound(c == 0 ? WID_NAILGUN : (c == 1 ? WID_SUPER_NAILGUN : WID_LIGHTNING),
		if (c == 0.0f)
		{
			ternary = 6.0f;
		}
		else
		{
			if (c == 1.0f)
			{
				ternary_77513 = 7.0f;
			}
			else
			{
				ternary_77513 = 11.0f;
			}
			ternary = ternary_77513;
			// c == 2 ? AID_CELLS : AID_NAILS, 20, from, '0 0 0');
		}
		if (c == 2.0f)
		{
			ternary_77514 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		else
		{
			ternary_77514 = G->VR_ATT_DAGGER_;
		}
		t = qc::VR_Reload_MakeRound(ternary, ternary_77514, 20.0f, from, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_propimp_mt_mag = t;
		G->vr_propimp_mt_mag = Ent (t);
		// t.carry_player = self; // (let go of by this player's hand: VR_Carry_Loose)
		Ent (t).set (&qfields::carry_player, G->self);
		// VR_Carry_Loose(t);
		qc::VR_Carry_Loose(t);
		// t.vr_spin = '0 0 0';
		Ent (t).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_propimp_mt_h0 = m.health;
		G->vr_propimp_mt_h0 = E(m)->health;
		// VR_Carry_Throw(t, fwd * VR_PROPIMP_MT_SPEED * VRMetersToUnits());
		v0 = fwd * G->VR_GRAB_GRENADE_POUCH_;
		v0 = v0 * qc::VRMetersToUnits();
		qc::VR_Carry_Throw(t, v0);
		// vr_propimp_mt_phase = 2;
		G->vr_propimp_mt_phase = 2.0f;
		// vr_propimp_mt_frames = 0;
		G->vr_propimp_mt_frames = 0.0f;
		// return;
		return;
	}
	// float hurt = m.health < vr_propimp_mt_h0;
	hurt = E(m)->health < G->vr_propimp_mt_h0;
	// if(!hurt && t.throwhit == QVR_THROWHIT_NEVER_HIT && vr_propimp_mt_frames < VR_PROPIMP_FT_GIVEUP)
	t0 = !hurt;
	if (QI(t0))
	{
		t1 = QI(E(t)->throwhit == G->cVR_OffHand);
	}
	t0 = t0 && QF(t1);
	if (t0 && (G->vr_propimp_mt_frames < G->VR_PROPIMP_FT_GIVEUP_))
	{
		// return;
		return;
	}
	// float dmg = vr_propimp_mt_h0 - m.health;
	dmg = G->vr_propimp_mt_h0 - E(m)->health;
	// float flinch = m.vr_hr_until > time;
	flinch = E(m)->vr_hr_until > G->time;
	// float pain = max(0, m.pain_finished - time);
	pain = qbi::max_(0.0f, E(m)->pain_finished - G->time);
	// float ok = dmg >= 0.5 && dmg <= 2 && (flinch || pain > 0);
	t1 = QI(dmg <= 2.0f);
	t0 = (dmg >= 0.5f) && QF(t1);
	if (QI(t0))
	{
		t1 = QI(flinch || (pain > 0.0f));
	}
	ok = t0 && QF(t1);
	// bprint(strcat(sprintf("magthrow: %s (%.2f kg, Throw Damage x%.2f) at %g m/s into a grunt: ", t.model, propvalue(t, "mass"),
	QBUILTIN(qb::propvalue, t, QSTR(54238, "mass"));
	// propvalue(t, "throw_dmg"), VR_PROPIMP_MT_SPEED),
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::propvalue, t, QSTR(54241, "throw_dmg"));
	QBUILTIN(qb::sprintf, QSTR(71172, "magthrow: %s (%.2f kg, Throw Damage x%.2f) at %g m/s into a ..."), E(t)->model.bits (), t0, F(OFS_RETURN), G->VR_GRAB_GRENADE_POUCH_);
	// ok ? "passed" : "FAILED")));
	t1 = QI(F(OFS_RETURN));
	if (ok != 0.0f)
	{
		ternary_77520 = QSTR(71159, "passed");
	}
	else
	{
		ternary_77520 = QSTR(71160, "FAILED");
	}
	QBUILTIN(qb::sprintf, QSTR(71173, "%.1f damage after %g frames; flinch %g, pain for %.2f s: %s\n"), dmg, G->vr_propimp_mt_frames, flinch, pain, ternary_77520);
	QBUILTIN(qb::bprint, QBUILTINF(qb::strcat, t1, F(OFS_RETURN)));
	// VR_Test_Count(ok);
	qc::VR_Test_Count(ok);
	// VR_PropImp_MtClear();
	qc::VR_PropImp_MtClear();
	// vr_propimp_mt_case++;
	G->vr_propimp_mt_case = G->vr_propimp_mt_case + 1.0f;
	// vr_propimp_mt_phase = 0;
	G->vr_propimp_mt_phase = 0.0f;
	// if(vr_propimp_mt_case >= 3)
	if (G->vr_propimp_mt_case >= 3.0f)
	{
		// vr_propimp_mt_on = FALSE;
		G->vr_propimp_mt_on = G->cVR_OffHand;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
	}
	// };
}

// vr_propimpact_test.qc:1032
int VR_GT_PropName (float xPk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_PropName, 2);
	int ternary, ternary_77501;
	// return xPk == 0 ? "barrel" : (xPk == 1 ? "small crate" : "large crate");
	if (xPk == 0.0f)
	{
		ternary = QSTR(61311, "barrel");
		return ternary;
	}
	if (xPk == 1.0f)
	{
		ternary_77501 = QSTR(71116, "small crate");
	}
	else
	{
		ternary_77501 = QSTR(71174, "large crate");
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_propimpact_test.qc:1037
float VR_GT_PropMass (float xPk)
{
	const FnFrame frame (fnum::VR_GT_PropMass, 2);
	float ternary, ternary_77501;
	// return xPk == 0 ? 30 : (xPk == 1 ? 40 : 65); // (props.txt; printed by the row against VR_Thrown_Mass)
	if (xPk == 0.0f)
	{
		ternary = 30.0f;
		return ternary;
	}
	if (xPk == 1.0f)
	{
		ternary_77501 = 40.0f;
	}
	else
	{
		ternary_77501 = 65.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_propimpact_test.qc:1042
int VR_GT_WeaponName (float xW)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_WeaponName, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	// return xW == 0 ? "fist" : (xW == 1 ? "axe" : (xW == 2 ? "crowbar" : (xW == 3 ? "knight's sword" : "war hammer")));
	if (xW == 0.0f)
	{
		ternary = QSTR(57738, "fist");
		return ternary;
	}
	if (xW == 1.0f)
	{
		ternary_77501 = QSTR(59883, "axe");
	}
	else
	{
		if (xW == 2.0f)
		{
			ternary_77502 = QSTR(57739, "crowbar");
		}
		else
		{
			if (xW == 3.0f)
			{
				ternary_77503 = QSTR(59826, "knight's sword");
			}
			else
			{
				ternary_77503 = QSTR(71175, "war hammer");
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_propimpact_test.qc:1048
float VR_GT_WeaponDamage (float xW)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_WeaponDamage, 2);
	float base, ternary_77506, ternary_77507, ternary_77508, ternary_77509, t0;
	int model, ternary, ternary_77502, ternary_77503, ternary_77504;
	// string model = xW == 0 ? "progs/hand.mdl" : (xW == 1 ? "progs/v_axe.mdl" : (xW == 2 ? "progs/v_crowbar.mdl" :
	if (xW == 0.0f)
	{
		ternary = QSTR(54083, "progs/hand.mdl");
	}
	else
	{
		if (xW == 1.0f)
		{
			ternary_77502 = QSTR(54087, "progs/v_axe.mdl");
		}
		else
		{
			if (xW == 2.0f)
			{
				ternary_77503 = QSTR(54135, "progs/v_crowbar.mdl");
				// (xW == 3 ? "progs/v_ksword.mdl" : "progs/v_hammer.mdl")));
			}
			else
			{
				if (xW == 3.0f)
				{
					ternary_77504 = QSTR(53589, "progs/v_ksword.mdl");
				}
				else
				{
					ternary_77504 = QSTR(54090, "progs/v_hammer.mdl");
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	model = ternary;
	// float base = xW == 0 ? cvar_hget(cvarh_vr_dmg_fist) * cvar_hget(cvarh_vr_melee_punch_mult) :
	if (xW == 0.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_dmg_fist);
		ternary_77506 = t0 * qbi::cvar_hget(G->cvarh_vr_melee_punch_mult);
		// (xW == 1 ? cvar_hget(cvarh_vr_dmg_axe) : (xW == 2 ? cvar_hget(cvarh_vr_crowbar_damage) :
	}
	else
	{
		if (xW == 1.0f)
		{
			t0 = qbi::cvar_hget(G->cvarh_vr_dmg_axe);
			ternary_77507 = t0;
		}
		else
		{
			if (xW == 2.0f)
			{
				t0 = qbi::cvar_hget(G->cvarh_vr_crowbar_damage);
				ternary_77508 = t0;
				// (xW == 3 ? 30 * cvar_hget(cvarh_vr_sword_damage_mult) :
			}
			else
			{
				if (xW == 3.0f)
				{
					ternary_77509 = 30.0f * qbi::cvar_hget(G->cvarh_vr_sword_damage_mult);
					// 30 * cvar_hget(cvarh_vr_sword_damage_mult) * cvar_hget(cvarh_vr_admelee_heavy_damage))));
				}
				else
				{
					t0 = 30.0f * qbi::cvar_hget(G->cvarh_vr_sword_damage_mult);
					ternary_77509 = t0 * qbi::cvar_hget(G->cvarh_vr_admelee_heavy_damage);
				}
				ternary_77508 = ternary_77509;
			}
			ternary_77507 = ternary_77508;
		}
		ternary_77506 = ternary_77507;
	}
	base = ternary_77506;
	// return base * weaponvalue(model, "w_meleedmg") * weightdamage(weaponvalue(model, "w_mass")) *
	t0 = base * QBUILTINF(qb::weaponvalue, model, QSTR(54356, "w_meleedmg"));
	t0 = t0 * QBUILTINF(qb::weightdamage, QBUILTINF(qb::weaponvalue, model, QSTR(54222, "w_mass")));
	// cvar_hget(cvarh_vr_melee_dmg_multiplier);
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_melee_dmg_multiplier);
	return t0;
}

// vr_propimpact_test.qc:1061
float VR_GT_Row (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_Row, 6);
	float w, s, strength, ternary, ternary_77504, ternary_77505, ternary_77506, qw, qs, ternary_77514, t, ternary_77516, i, ternary_77518, ternary_77519, ternary_77520, ternary_77521, f, ternary_77524, ternary_77525, by, ternary_77527, t0, t1;
	int how, ternary_77508, ternary_77509, ternary_77510, ternary_77511, ternary_77522;
	// vr_gt_quad = FALSE;
	G->vr_gt_quad = G->cVR_OffHand;
	// vr_gt_dmg = 0;
	G->vr_gt_dmg = 0.0f;
	// vr_gt_hands = 1;
	G->vr_gt_hands = 1.0f;
	// vr_gt_speed = 0;
	G->vr_gt_speed = 0.0f;
	// if(n < VR_GT_MELEE_ROWS)
	if (n < G->IID_ROCKETS_)
	{
		// float w = floor(n / 5);
		w = qbi::floor(n / 5.0f);
		// float s = mod(n, 5);
		s = qc::mod(n, 5.0f);
		// float strength = s == 0 ? 0.75 : (s == 1 ? 1 : (s == 2 ? 1.75 : (s == 3 ? 2.25 : 2.25 * cvar_hget(cvarh_vr_counter_damage))));
		if (s == 0.0f)
		{
			ternary = 0.75f;
		}
		else
		{
			if (s == 1.0f)
			{
				ternary_77504 = 1.0f;
			}
			else
			{
				if (s == 2.0f)
				{
					ternary_77505 = 1.75f;
				}
				else
				{
					if (s == 3.0f)
					{
						ternary_77506 = 2.25f;
					}
					else
					{
						ternary_77506 = 2.25f * qbi::cvar_hget(G->cvarh_vr_counter_damage);
					}
					ternary_77505 = ternary_77506;
				}
				ternary_77504 = ternary_77505;
			}
			ternary = ternary_77504;
		}
		strength = ternary;
		// string how = s == 0 ? "light" : (s == 1 ? "firm" : (s == 2 ? "hardest" : (s == 3 ? "hardest at the head" : "a counter, hardest at the head")));
		if (s == 0.0f)
		{
			ternary_77508 = QSTR(56715, "light");
		}
		else
		{
			if (s == 1.0f)
			{
				ternary_77509 = QSTR(71176, "firm");
			}
			else
			{
				if (s == 2.0f)
				{
					ternary_77510 = QSTR(71177, "hardest");
				}
				else
				{
					if (s == 3.0f)
					{
						ternary_77511 = QSTR(71178, "hardest at the head");
					}
					else
					{
						ternary_77511 = QSTR(71179, "a counter, hardest at the head");
					}
					ternary_77510 = ternary_77511;
				}
				ternary_77509 = ternary_77510;
			}
			ternary_77508 = ternary_77509;
		}
		how = ternary_77508;
		// vr_gt_kind = 0;
		G->vr_gt_kind = 0.0f;
		// vr_gt_dmg = VR_GT_WeaponDamage(w) * strength;
		G->vr_gt_dmg = qc::VR_GT_WeaponDamage(w) * strength;
		// vr_gt_name = sprintf("%s, %s (x%.2f)", VR_GT_WeaponName(w), how, strength);
		I(OFS_RETURN) = qc::VR_GT_WeaponName(w);
		G->vr_gt_name = game::Str (QBUILTINI(qb::sprintf, QSTR(71180, "%s, %s (x%.2f)"), F(OFS_RETURN), how, strength));
		// return TRUE;
		return G->TRUE_;
	}
	// n = n - VR_GT_MELEE_ROWS;
	n = n - G->IID_ROCKETS_;
	// if(n < VR_GT_QUAD_ROWS)
	if (n < G->MOVETYPE_BOUNCE_)
	{
		// float qw = floor(n / 2);
		qw = qbi::floor(n / 2.0f);
		// float qs = mod(n, 2) ? 1.75 : 1;
		t0 = qc::mod(n, 2.0f) != 0.0f;
		if (QI(t0))
		{
			ternary_77514 = 1.75f;
		}
		else
		{
			ternary_77514 = 1.0f;
		}
		qs = ternary_77514;
		// vr_gt_kind = 0;
		G->vr_gt_kind = 0.0f;
		// vr_gt_quad = TRUE;
		G->vr_gt_quad = G->TRUE_;
		// vr_gt_dmg = VR_GT_WeaponDamage(qw) * qs * cvar_hget(cvarh_vr_quad_melee_damage);
		t0 = qc::VR_GT_WeaponDamage(qw) * qs;
		G->vr_gt_dmg = t0 * qbi::cvar_hget(G->cvarh_vr_quad_melee_damage);
		// vr_gt_name = sprintf("%s under Quad (x%.2f)", VR_GT_WeaponName(qw), qs);
		I(OFS_RETURN) = qc::VR_GT_WeaponName(qw);
		G->vr_gt_name = game::Str (QBUILTINI(qb::sprintf, QSTR(71181, "%s under Quad (x%.2f)"), F(OFS_RETURN), qs));
		// return TRUE;
		return G->TRUE_;
	}
	// n = n - VR_GT_QUAD_ROWS;
	n = n - G->MOVETYPE_BOUNCE_;
	// if(n < VR_GT_THROW_ROWS)
	if (n < G->IID_LAVA_NAILGUN_)
	{
		// vr_gt_kind = 1;
		G->vr_gt_kind = 1.0f;
		// vr_gt_pk = floor(n / 10);
		G->vr_gt_pk = qbi::floor(n / 10.0f);
		// float t = mod(n, 10);
		t = qc::mod(n, 10.0f);
		// vr_gt_hands = t >= 5 ? 2 : 1;
		if (t >= 5.0f)
		{
			ternary_77516 = 2.0f;
		}
		else
		{
			ternary_77516 = 1.0f;
		}
		G->vr_gt_hands = ternary_77516;
		// float i = mod(t, 5);
		i = qc::mod(t, 5.0f);
		// vr_gt_speed = i == 0 ? 3 : (i == 1 ? 5 : (i == 2 ? 7 : (i == 3 ? 9 : 12)));
		if (i == 0.0f)
		{
			ternary_77518 = 3.0f;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77519 = 5.0f;
			}
			else
			{
				if (i == 2.0f)
				{
					ternary_77520 = 7.0f;
				}
				else
				{
					if (i == 3.0f)
					{
						ternary_77521 = 9.0f;
					}
					else
					{
						ternary_77521 = 12.0f;
					}
					ternary_77520 = ternary_77521;
				}
				ternary_77519 = ternary_77520;
			}
			ternary_77518 = ternary_77519;
		}
		G->vr_gt_speed = ternary_77518;
		// vr_gt_name = sprintf("%s thrown, %g hand%s, %g m/s", VR_GT_PropName(vr_gt_pk), vr_gt_hands, vr_gt_hands > 1 ? "s" : "", vr_gt_speed);
		I(OFS_RETURN) = qc::VR_GT_PropName(G->vr_gt_pk);
		t1 = F(OFS_RETURN);
		if (G->vr_gt_hands > 1.0f)
		{
			ternary_77522 = QSTR(54571, "s");
		}
		else
		{
			ternary_77522 = QSTR(53425, "");
		}
		G->vr_gt_name = game::Str (QBUILTINI(qb::sprintf, QSTR(71182, "%s thrown, %g hand%s, %g m/s"), t1, G->vr_gt_hands, ternary_77522, G->vr_gt_speed));
		// return TRUE;
		return G->TRUE_;
	}
	// n = n - VR_GT_THROW_ROWS;
	n = n - G->IID_LAVA_NAILGUN_;
	// if(n < VR_GT_FLUNG_ROWS)
	if (n < G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// vr_gt_kind = 2;
		G->vr_gt_kind = 2.0f;
		// vr_gt_pk = floor(n / 3);
		G->vr_gt_pk = qbi::floor(n / 3.0f);
		// float f = mod(n, 3);
		f = qc::mod(n, 3.0f);
		// vr_gt_speed = f == 0 ? 8 : (f == 1 ? 12 : 20);
		if (f == 0.0f)
		{
			ternary_77524 = 8.0f;
		}
		else
		{
			if (f == 1.0f)
			{
				ternary_77525 = 12.0f;
			}
			else
			{
				ternary_77525 = 20.0f;
			}
			ternary_77524 = ternary_77525;
		}
		G->vr_gt_speed = ternary_77524;
		// vr_gt_name = sprintf("%s falling or flung, %g m/s", VR_GT_PropName(vr_gt_pk), vr_gt_speed);
		I(OFS_RETURN) = qc::VR_GT_PropName(G->vr_gt_pk);
		G->vr_gt_name = game::Str (QBUILTINI(qb::sprintf, QSTR(71183, "%s falling or flung, %g m/s"), F(OFS_RETURN), G->vr_gt_speed));
		// return TRUE;
		return G->TRUE_;
	}
	// n = n - VR_GT_FLUNG_ROWS;
	n = n - G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	// if(n < VR_GT_BODY_ROWS)
	if (n < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// vr_gt_kind = 3;
		G->vr_gt_kind = 3.0f;
		// vr_gt_pk = n;
		G->vr_gt_pk = n;
		// vr_gt_hands = 2;
		G->vr_gt_hands = 2.0f;
		// vr_gt_speed = 7;
		G->vr_gt_speed = 7.0f;
		// vr_gt_name = sprintf("%s thrown onto a body just killed, 2 hands, 7 m/s", VR_GT_PropName(n));
		I(OFS_RETURN) = qc::VR_GT_PropName(n);
		G->vr_gt_name = game::Str (QBUILTINI(qb::sprintf, QSTR(71184, "%s thrown onto a body just killed, 2 hands, 7 m/s"), F(OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// n = n - VR_GT_BODY_ROWS;
	n = n - G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// if(n < VR_GT_SLAM_ROWS)
	if (n < G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// vr_gt_kind = 4;
		G->vr_gt_kind = 4.0f;
		// vr_gt_pk = floor(n / 2);
		G->vr_gt_pk = qbi::floor(n / 2.0f);
		// float by = mod(n, 2) ? 2 : 1;
		t0 = qc::mod(n, 2.0f) != 0.0f;
		if (QI(t0))
		{
			ternary_77527 = 2.0f;
		}
		else
		{
			ternary_77527 = 1.0f;
		}
		by = ternary_77527;
		// vr_gt_dmg = cvar_hget(cvarh_vr_dmg_fist) * cvar_hget(cvarh_vr_carry_melee_mult) * weightdamage(VR_GT_PropMass(vr_gt_pk)) *
		t0 = qbi::cvar_hget(G->cvarh_vr_dmg_fist);
		t0 = t0 * qbi::cvar_hget(G->cvarh_vr_carry_melee_mult);
		t0 = t0 * QBUILTINF(qb::weightdamage, qc::VR_GT_PropMass(G->vr_gt_pk));
		// cvar_hget(cvarh_vr_melee_dmg_multiplier) * by * cvar_hget(cvarh_vr_carry_slam_damage);
		t0 = t0 * qbi::cvar_hget(G->cvarh_vr_melee_dmg_multiplier);
		t0 = t0 * by;
		G->vr_gt_dmg = t0 * qbi::cvar_hget(G->cvarh_vr_carry_slam_damage);
		// vr_gt_name = sprintf("%s slammed down (speed x%g)", VR_GT_PropName(vr_gt_pk), by);
		I(OFS_RETURN) = qc::VR_GT_PropName(G->vr_gt_pk);
		G->vr_gt_name = game::Str (QBUILTINI(qb::sprintf, QSTR(71185, "%s slammed down (speed x%g)"), F(OFS_RETURN), by));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_propimpact_test.qc:1136
int VR_GT_MakeProp (float xPk, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_MakeProp, 2);
	float t0;
	int c, os, b;
	// if(xPk > 0)
	if (xPk > 0.0f)
	{
		// entity c = VR_Crate_TestSpawn(xAt, xPk, 0, FALSE);
		c = qc::VR_Crate_TestSpawn(xAt, xPk, 0.0f, G->cVR_OffHand);
		// c.flags = c.flags - (c.flags & FL_ONGROUND);
		t0 = E(c)->flags - (float)((int)E(c)->flags & (int)G->FL_ONGROUND_);
		Ent (c).set (&qfields::flags, t0);
		// return c;
		return c;
	}
	// entity os = self;
	os = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, xAt);
	QBUILTIN(qb::setorigin, G->self, xAt);
	// vr_barrel();
	qc::vr_barrel();
	// entity b = self;
	b = G->self.ofs ();
	// self = os;
	G->self = Ent (os);
	// b.flags = b.flags - (b.flags & FL_ONGROUND);
	t0 = E(b)->flags - (float)((int)E(b)->flags & (int)G->FL_ONGROUND_);
	Ent (b).set (&qfields::flags, t0);
	// return b;
	return b;
}

// vr_propimpact_test.qc:1154
void VR_GT_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_Clear, 4);
	// if(vr_gt_prop != world && vr_gt_prop.modelindex)
	if ((G->vr_gt_prop != G->world) && E(G->vr_gt_prop)->modelindex)
	{
		// VR_Carry_Forget(vr_gt_prop);
		qc::VR_Carry_Forget(G->vr_gt_prop.ofs ());
		// remove(vr_gt_prop);
		QBUILTIN(qb::remove, G->vr_gt_prop);
	}
	// if(vr_gt_mon != world && vr_gt_mon.modelindex)
	if ((G->vr_gt_mon != G->world) && E(G->vr_gt_mon)->modelindex)
	{
		// remove(vr_gt_mon);
		QBUILTIN(qb::remove, G->vr_gt_mon);
	}
	// vr_gt_prop = world;
	G->vr_gt_prop = G->world;
	// vr_gt_mon = world;
	G->vr_gt_mon = G->world;
	// };
}

// vr_propimpact_test.qc:1170
float VR_GT_Deliver (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_Deliver, 5);
	float mean, m2u, least, t0;
	int pr, os, oo, t1;
	glm::vec3 dir, ternary, v0;
	// float mean = vr_gt_dmg;
	mean = G->vr_gt_dmg;
	// vector dir = normalize(m.origin - self.origin);
	dir = qbi::normalize(E(m)->origin - E(G->self)->origin);
	// if(vr_gt_kind == 0)
	if (G->vr_gt_kind == 0.0f)
	{
		// if(vr_gt_quad)
		if (G->vr_gt_quad != 0.0f)
		{
			// self.super_damage_finished = time + 1;
			game::self ().set (&qfields::super_damage_finished, G->time + 1.0f);
			// mean = mean * 4;
			mean = mean * 4.0f;
		}
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, m.origin, dir);
		qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, E(m)->origin, dir);
		// T_DamageImpl(m, self, self, vr_gt_dmg, 1);
		qc::T_DamageImpl(m, G->self.ofs (), G->self.ofs (), G->vr_gt_dmg, 1.0f);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// self.super_damage_finished = 0;
		game::self ().set (&qfields::super_damage_finished, 0.0f);
		// return mean;
		return mean;
	}
	// entity pr = VR_GT_MakeProp(vr_gt_pk, m.origin + (vr_gt_kind == 2 ? '0 0 80' : '0 0 8'));
	v0 = E(m)->origin;
	if (G->vr_gt_kind == 2.0f)
	{
		ternary = glm::vec3(0.0f, 0.0f, 80.0f);
	}
	else
	{
		ternary = glm::vec3(0.0f, 0.0f, 8.0f);
	}
	pr = qc::VR_GT_MakeProp(G->vr_gt_pk, v0 + ternary);
	// if(vr_gt_kind != 2)
	if (G->vr_gt_kind != 2.0f)
	{
		// setorigin(pr, m.origin - dir * (16 + vlen(pr.maxs - pr.mins) * 0.4) - '0 0 1' * ((pr.maxs_z + pr.mins_z) * 0.5 - 12));
		v0 = E(m)->origin;
		t0 = qbi::vlen(E(pr)->maxs - E(pr)->mins) * 0.400000006f;
		v0 = v0 - (dir * (16.0f + t0));
		QBUILTIN(qb::setorigin, pr, v0 - (glm::vec3(0.0f, 0.0f, 1.0f) * (((E(pr)->maxs.z + E(pr)->mins.z) * 0.5f) - 12.0f)));
	}
	// vr_gt_prop = pr;
	G->vr_gt_prop = Ent (pr);
	// if(vr_gt_kind == 4)
	if (G->vr_gt_kind == 4.0f)
	{
		// pr.carry_player = self; // (still in the hands as it lands: VR_Crate_SlamFrame)
		Ent (pr).set (&qfields::carry_player, G->self);
		// T_Damage(m, pr, self, vr_gt_dmg);
		qc::T_Damage(m, pr, G->self.ofs (), G->vr_gt_dmg);
		// pr.carry_player = world;
		Ent (pr).set (&qfields::carry_player, G->world);
		// return mean;
		return mean;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// if(vr_gt_kind == 2)
	if (G->vr_gt_kind == 2.0f)
	{
		// pr.throwhit = QVR_THROWHIT_HIT;
		Ent (pr).set (&qfields::throwhit, G->TRUE_);
		// pr.owner = world;
		Ent (pr).set (&qfields::owner, G->world);
		// pr.velocity = '0 0 -1' * vr_gt_speed * m2u;
		Ent (pr).set (&qfields::velocity, (glm::vec3(0.0f, 0.0f, -1.0f) * G->vr_gt_speed) * m2u);
		// pr.carry_letgo = self;
		Ent (pr).set (&qfields::carry_letgo, G->self);
		// pr.carry_letgo_time = time;
		Ent (pr).set (&qfields::carry_letgo_time, G->time);
		// float least = max(1, cvar_hget(cvarh_vr_prop_impact_min_speed) * m2u);
		t0 = qbi::cvar_hget(G->cvarh_vr_prop_impact_min_speed) * m2u;
		least = qbi::max_(1.0f, t0);
		// mean = cvar_hget(cvarh_vr_carry_throw_damage) * propvalue(pr, "throw_dmg") * cvar_hget(cvarh_vr_prop_impact_mult) *
		t0 = qbi::cvar_hget(G->cvarh_vr_carry_throw_damage);
		t0 = t0 * QBUILTINF(qb::propvalue, pr, QSTR(54241, "throw_dmg"));
		t0 = t0 * qbi::cvar_hget(G->cvarh_vr_prop_impact_mult);
		// min(vr_gt_speed * m2u / least, cvar_hget(cvarh_vr_prop_impact_speed_max)) * VR_Prop_ImpactWeight(VR_Thrown_Mass(pr));
		t1 = QI((G->vr_gt_speed * m2u) / least);
		t0 = t0 * qbi::min_(QF(t1), qbi::cvar_hget(G->cvarh_vr_prop_impact_speed_max));
		mean = t0 * qc::VR_Prop_ImpactWeight(qc::VR_Thrown_Mass(pr));
		// else
		// pr.throwhit = QVR_THROWHIT_NEVER_HIT;
	}
	else
	{
		Ent (pr).set (&qfields::throwhit, 0.0f);
		// pr.owner = self;
		Ent (pr).set (&qfields::owner, G->self);
		// pr.carry_thrown = time;
		Ent (pr).set (&qfields::carry_thrown, G->time);
		// pr.throwdmgspeed = VR_Throw_DmgSpeed();
		F(OFS_RETURN) = qc::VR_Throw_DmgSpeed();
		Ent (pr).set (&qfields::throwdmgspeed, F(OFS_RETURN));
		// pr.vr_throw_2h = vr_gt_hands > 1;
		Ent (pr).set (&qfields::vr_throw_2h, G->vr_gt_hands > 1.0f);
		// SetThrownWeaponBaseDamage(pr, cvar_hget(cvarh_vr_carry_throw_damage));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_carry_throw_damage);
		qc::SetThrownWeaponBaseDamage(pr, F(OFS_RETURN));
		// pr.velocity = dir * vr_gt_speed * m2u;
		Ent (pr).set (&qfields::velocity, (dir * G->vr_gt_speed) * m2u);
		// mean = VR_Thrown_Damage(pr, vr_gt_speed * m2u);
		mean = qc::VR_Thrown_Damage(pr, G->vr_gt_speed * m2u);
		// entity os = self;
	}
	os = G->self.ofs ();
	// entity oo = other;
	oo = G->other.ofs ();
	// self = pr;
	G->self = Ent (pr);
	// other = m;
	G->other = Ent (m);
	// VR_SolidProp_Impact(vr_gt_speed);
	qc::VR_SolidProp_Impact(G->vr_gt_speed);
	// self = os;
	G->self = Ent (os);
	// other = oo;
	G->other = Ent (oo);
	// return mean;
	return mean;
}

// vr_propimpact_test.qc:1240
void VR_GT_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_Step, 4);
	float t2 = F(86994); // (read before written on a path: the VM's slot)
	float ternary, gibbed, limbs, ternary_77504, t0;
	int m, oself, fate, ternary_77506, ternary_77507, ternary_77508, ternary_77509, t1;
	// entity m = vr_gt_mon;
	m = G->vr_gt_mon.ofs ();
	// vr_gt_frames++;
	G->vr_gt_frames = G->vr_gt_frames + 1.0f;
	// if(vr_gt_phase == 0)
	if (G->vr_gt_phase == 0.0f)
	{
		// VR_GT_Clear();
		qc::VR_GT_Clear();
		// if(!VR_GT_Row(vr_gt_row))
		t0 = qc::VR_GT_Row(G->vr_gt_row);
		if (!QI(t0))
		{
			// vr_gt_on = FALSE;
			G->vr_gt_on = G->cVR_OffHand;
			// VR_Test_Check(vr_gt_gibbed_throw == 0, sprintf("an ordinary throw, fall or fling of a barrel or a crate never gibs (%g of %g did)", vr_gt_gibbed_throw, vr_gt_ro
			t0 = G->vr_gt_gibbed_throw == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(71186, "an ordinary throw, fall or fling of a barrel or a crate neve..."), G->vr_gt_gibbed_throw, G->vr_gt_rows_throw);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_gt_gibbed_light == 0, sprintf("a fist's, axe's or crowbar's blow to the body never gibs at full health or wounded (%g of %g did)", vr_gt_gibbed
			t0 = G->vr_gt_gibbed_light == 0.0f;
			QBUILTIN(qb::sprintf, QSTR(71187, "a fist's, axe's or crowbar's blow to the body never gibs at ..."), G->vr_gt_gibbed_light, G->vr_gt_rows_light);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_gt_gibbed_quad > 0, sprintf("Quad still gibs (%g of %g)", vr_gt_gibbed_quad, vr_gt_rows_quad));
			t0 = G->vr_gt_gibbed_quad > 0.0f;
			QBUILTIN(qb::sprintf, QSTR(71188, "Quad still gibs (%g of %g)"), G->vr_gt_gibbed_quad, G->vr_gt_rows_quad);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_gt_gibbed_top > 0, sprintf("the very strongest blows still gib (%g of %g)", vr_gt_gibbed_top, vr_gt_rows_top));
			t0 = G->vr_gt_gibbed_top > 0.0f;
			QBUILTIN(qb::sprintf, QSTR(71189, "the very strongest blows still gib (%g of %g)"), G->vr_gt_gibbed_top, G->vr_gt_rows_top);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// return;
			return;
		}
		// entity oself = self;
		oself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// self.classname = "monster_army";
		game::self ().set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
		// setorigin(self, vr_gt_at);
		QBUILTIN(qb::setorigin, G->self, G->vr_gt_at);
		// self.angles_y = oself.angles_y + 180;
		QSETF(G->self, fld::angles_y, 648021, E(oself)->angles.y + 180.0f);
		// monster_army();
		qc::monster_army();
		// vr_gt_mon = self;
		G->vr_gt_mon = G->self;
		// self = oself;
		G->self = Ent (oself);
		// vr_gt_phase = 1;
		G->vr_gt_phase = 1.0f;
		// vr_gt_frames = 0;
		G->vr_gt_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_gt_phase == 1) // (armed by its start: walkmonster_start's think)
	if (G->vr_gt_phase == 1.0f)
	{
		// if(m.takedamage == DAMAGE_NO)
		if (E(m)->takedamage == G->cVR_OffHand)
		{
			// if(vr_gt_frames > 120)
			if (G->vr_gt_frames > 120.0f)
			{
				// VR_Test_Check(FALSE, sprintf("timed out waiting for a grunt, row %g", vr_gt_row));
				QBUILTIN(qb::sprintf, QSTR(71190, "timed out waiting for a grunt, row %g"), G->vr_gt_row);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// vr_gt_phase = 0;
				G->vr_gt_phase = 0.0f;
				// vr_gt_row++;
				G->vr_gt_row = G->vr_gt_row + 1.0f;
			}
			// return;
			return;
		}
		// m.vr_ar_type = 0; // (its armour's own rules apart: vr_agarmor.qc)
		Ent (m).set (&qfields::vr_ar_type, 0.0f);
		// m.armorvalue = 0;
		Ent (m).set (&qfields::armorvalue, 0.0f);
		// m.health = vr_gt_hurt ? 15 : 30;
		if (G->vr_gt_hurt != 0.0f)
		{
			ternary = 15.0f;
		}
		else
		{
			ternary = 30.0f;
		}
		Ent (m).set (&qfields::health, ternary);
		// vr_gt_was = m.health;
		G->vr_gt_was = E(m)->health;
		// if(vr_gt_kind == 3)
		if (G->vr_gt_kind == 3.0f)
		{
			// T_Damage(m, self, self, m.health + 2); // (killed whole; the body's hit next)
			qc::T_Damage(m, G->self.ofs (), G->self.ofs (), E(m)->health + 2.0f);
			// vr_gt_phase = 2;
			G->vr_gt_phase = 2.0f;
			// vr_gt_frames = 0;
			G->vr_gt_frames = 0.0f;
			// return;
			return;
		}
		// vr_gt_mean = VR_GT_Deliver(m);
		G->vr_gt_mean = qc::VR_GT_Deliver(m);
		// vr_gt_phase = 3;
		G->vr_gt_phase = 3.0f;
		// vr_gt_frames = 0;
		G->vr_gt_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_gt_phase == 2) // (a body just killed: hittable again)
	if (G->vr_gt_phase == 2.0f)
	{
		// if(m.vr_gib || (m.takedamage != DAMAGE_NO && (m.vr_corpse == 2 || m.vr_corpse_dying)) || vr_gt_frames > 240)
		t0 = E(m)->vr_gib;
		t1 = QI(t0 != 0.0f);
		if (!t1)
		{
			t1 = QI(E(m)->takedamage != G->cVR_OffHand);
			if (t1)
			{
				t2 = (E(m)->vr_corpse == 2.0f) || E(m)->vr_corpse_dying;
			}
			t1 = QI(QF(t1) && t2);
		}
		t0 = t0 || QF(t1);
		if (t0 || (G->vr_gt_frames > 240.0f))
		{
			// vr_gt_mean = VR_GT_Deliver(m);
			G->vr_gt_mean = qc::VR_GT_Deliver(m);
			// vr_gt_phase = 3;
			G->vr_gt_phase = 3.0f;
			// vr_gt_frames = 0;
			G->vr_gt_frames = 0.0f;
		}
		// return;
		return;
	}
	// if(vr_gt_frames < 3)
	if (G->vr_gt_frames < 3.0f)
	{
		// return;
		return;
	}
	// float gibbed = m.vr_gib || m.modelindex == 0;
	t0 = E(m)->vr_gib;
	t1 = QI(t0 != 0.0f);
	if (!t1)
	{
		t1 = QI(E(m)->modelindex == 0.0f);
	}
	gibbed = t0 || QF(t1);
	// float limbs = (m.modelindex && !m.vr_gib) ? (ragdolllimbs(m, 2) & 2047) : 0;
	t0 = E(m)->modelindex;
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(!E(m)->vr_gib);
	}
	if (t0 && QF(t1))
	{
		ternary_77504 = (float)((int)QBUILTINF(qb::ragdolllimbs, m, 2.0f) & (int)2047.0f);
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	limbs = ternary_77504;
	// string fate = gibbed ? "GIBBED" : (m.vr_headless ? "dead, head popped" : (limbs ? "dead, a limb popped" :
	if (gibbed != 0.0f)
	{
		ternary_77506 = QSTR(71191, "GIBBED");
	}
	else
	{
		if (E(m)->vr_headless != 0.0f)
		{
			ternary_77507 = QSTR(71192, "dead, head popped");
		}
		else
		{
			if (limbs != 0.0f)
			{
				ternary_77508 = QSTR(71193, "dead, a limb popped");
				// (m.health <= 0 ? "dead, whole" : "alive")));
			}
			else
			{
				if (E(m)->health <= 0.0f)
				{
					ternary_77509 = QSTR(71194, "dead, whole");
				}
				else
				{
					ternary_77509 = QSTR(56219, "alive");
				}
				ternary_77508 = ternary_77509;
			}
			ternary_77507 = ternary_77508;
		}
		ternary_77506 = ternary_77507;
	}
	fate = ternary_77506;
	// m.model, m.vr_gib));
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(71195, "gibtable: hp %g | %s | %.1f damage | health %.0f | %s | %s %..."), G->vr_gt_was, G->vr_gt_name, G->vr_gt_mean, E(m)->health, fate, E(m)->model.bits (), E(m)->vr_gib)));
	// if(gibbed)
	if (gibbed != 0.0f)
	{
		// if(vr_gt_kind == 1 || vr_gt_kind == 2 || vr_gt_kind == 3) { vr_gt_gibbed_throw++; }
		t0 = (G->vr_gt_kind == 1.0f) || (G->vr_gt_kind == 2.0f);
		if (t0 || (G->vr_gt_kind == 3.0f))
		{
			G->vr_gt_gibbed_throw = G->vr_gt_gibbed_throw + 1.0f;
			// else if(vr_gt_quad) { vr_gt_gibbed_quad++; }
		}
		else if (G->vr_gt_quad != 0.0f)
		{
			G->vr_gt_gibbed_quad = G->vr_gt_gibbed_quad + 1.0f;
			// else if(vr_gt_kind == 0 && vr_gt_row < 15 && mod(vr_gt_row, 5) <= 2) { vr_gt_gibbed_light++; }
		}
		else
		{
			t1 = QI(G->vr_gt_row < 15.0f);
			t0 = (G->vr_gt_kind == 0.0f) && QF(t1);
			if (QI(t0))
			{
				t1 = QI(qc::mod(G->vr_gt_row, 5.0f) <= 2.0f);
			}
			if (t0 && QF(t1))
			{
				G->vr_gt_gibbed_light = G->vr_gt_gibbed_light + 1.0f;
				// else if(vr_gt_kind == 0 && vr_gt_row >= 15 && mod(vr_gt_row, 5) >= 3) { vr_gt_gibbed_top++; }
			}
			else
			{
				t1 = QI(G->vr_gt_row >= 15.0f);
				t0 = (G->vr_gt_kind == 0.0f) && QF(t1);
				if (QI(t0))
				{
					t1 = QI(qc::mod(G->vr_gt_row, 5.0f) >= 3.0f);
				}
				if (t0 && QF(t1))
				{
					G->vr_gt_gibbed_top = G->vr_gt_gibbed_top + 1.0f;
				}
				// if(vr_gt_kind == 1 || vr_gt_kind == 2 || vr_gt_kind == 3) { vr_gt_rows_throw++; }
			}
		}
	}
	t0 = (G->vr_gt_kind == 1.0f) || (G->vr_gt_kind == 2.0f);
	if (t0 || (G->vr_gt_kind == 3.0f))
	{
		G->vr_gt_rows_throw = G->vr_gt_rows_throw + 1.0f;
		// else if(vr_gt_quad) { vr_gt_rows_quad++; }
	}
	else if (G->vr_gt_quad != 0.0f)
	{
		G->vr_gt_rows_quad = G->vr_gt_rows_quad + 1.0f;
		// else if(vr_gt_kind == 0 && vr_gt_row < 15 && mod(vr_gt_row, 5) <= 2) { vr_gt_rows_light++; }
	}
	else
	{
		t1 = QI(G->vr_gt_row < 15.0f);
		t0 = (G->vr_gt_kind == 0.0f) && QF(t1);
		if (QI(t0))
		{
			t1 = QI(qc::mod(G->vr_gt_row, 5.0f) <= 2.0f);
		}
		if (t0 && QF(t1))
		{
			G->vr_gt_rows_light = G->vr_gt_rows_light + 1.0f;
			// else if(vr_gt_kind == 0 && vr_gt_row >= 15 && mod(vr_gt_row, 5) >= 3) { vr_gt_rows_top++; }
		}
		else
		{
			t1 = QI(G->vr_gt_row >= 15.0f);
			t0 = (G->vr_gt_kind == 0.0f) && QF(t1);
			if (QI(t0))
			{
				t1 = QI(qc::mod(G->vr_gt_row, 5.0f) >= 3.0f);
			}
			if (t0 && QF(t1))
			{
				G->vr_gt_rows_top = G->vr_gt_rows_top + 1.0f;
			}
			// vr_gt_phase = 0;
		}
	}
	G->vr_gt_phase = 0.0f;
	// vr_gt_hurt = !vr_gt_hurt;
	G->vr_gt_hurt = !G->vr_gt_hurt;
	// if(!vr_gt_hurt)
	if (!QI(G->vr_gt_hurt))
	{
		// vr_gt_row++;
		G->vr_gt_row = G->vr_gt_row + 1.0f;
	}
	// };
}

// vr_propimpact_test.qc:1356
void VR_PropImp_HpClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_HpClear, 4);
	// if(vr_propimp_hp_crate != world && vr_propimp_hp_crate.modelindex)
	if ((G->vr_propimp_hp_crate != G->world) && E(G->vr_propimp_hp_crate)->modelindex)
	{
		// remove(vr_propimp_hp_crate);
		QBUILTIN(qb::remove, G->vr_propimp_hp_crate);
	}
	// vr_propimp_hp_crate = world;
	G->vr_propimp_hp_crate = G->world;
	// };
}

// vr_propimpact_test.qc:1364
int VR_PropImp_HpXyz (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_HpXyz, 5);
	// string(vector v) VR_PropImp_HpXyz = { return sprintf("%g %g %g", v_x, v_y, v_z); };
	return QBUILTINI(qb::sprintf, QSTR(71196, "%g %g %g"), v.x, v.y, v.z);
}

// vr_propimpact_test.qc:1368
void VR_PropImp_HpStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_HpStep, 3);
	const Ent self = game::self ();
	float c, group, hug, near_, gap, ternary_77511, z, ternary_77516, dmg, ternary_77518, hugged, inside, control, t0, t5;
	int t, ternary_77519, ternary_77520;
	glm::vec3 fwd, ternary, at, v0;
	// float c = vr_propimp_hp_case;
	c = G->vr_propimp_hp_case;
	// float group = floor(c / 4); // 0 hugging, the fist off it; 1 hugging, the fist in it; 2 the control
	group = qbi::floor(c / 4.0f);
	// float hug = group < 2;
	hug = group < 2.0f;
	// entity t = vr_propimp_hp_crate;
	t = G->vr_propimp_hp_crate.ofs ();
	// vector fwd = vr_propimp_hp_fwd;
	fwd = G->vr_propimp_hp_fwd;
	// if(vr_propimp_hp_phase == 0)
	if (G->vr_propimp_hp_phase == 0.0f)
	{
		// if(mod(c, 4) == 0 || t == world || !t.modelindex)
		t0 = qc::mod(c, 4.0f) == 0.0f;
		t5 = t == G->world.ofs ();
		if ((t0 || t5) || !E(t)->modelindex)
		{
			// VR_PropImp_HpClear();
			qc::VR_PropImp_HpClear();
			// t = VR_Crate_TestSpawn(self.origin + fwd * 64, 2, 0, FALSE);
			t = qc::VR_Crate_TestSpawn(self->origin + (fwd * 64.0f), 2.0f, 0.0f, G->cVR_OffHand);
			// vr_propimp_hp_crate = t;
			G->vr_propimp_hp_crate = Ent (t);
		}
		// float near = fabs(fwd * (fwd_x + fwd_y < 0 ? t.maxs : t.mins));
		if ((fwd.x + fwd.y) < 0.0f)
		{
			ternary = E(t)->maxs;
		}
		else
		{
			ternary = E(t)->mins;
		}
		near_ = qbi::fabs(qdot(fwd, ternary));
		// float gap = 0.25 + (hug ? 0 : 6);
		if (hug != 0.0f)
		{
			ternary_77511 = 0.0f;
		}
		else
		{
			ternary_77511 = 6.0f;
		}
		gap = 0.25f + ternary_77511;
		// vector at = self.origin + fwd * (self.maxs_x + near + gap);
		at = self->origin + (fwd * ((self->maxs.x + near_) + gap));
		// traceline(at + '0 0 8', at - '0 0 256', TRUE, t);
		QBUILTIN(qb::traceline, at + glm::vec3(0.0f, 0.0f, 8.0f), at - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, t);
		// setorigin(t, [at_x, at_y, trace_endpos_z - t.mins_z + 0.05]);
		v0.x = at.x;
		v0.y = at.y;
		v0.z = (G->trace_endpos.z - E(t)->mins.z) + 0.0500000007f;
		QBUILTIN(qb::setorigin, t, v0);
		// t.velocity = '0 0 0';
		Ent (t).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// makevectors('0 1 0' * vectoyaw(fwd));
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * QBUILTINF(qb::vectoyaw, fwd));
		// float z = min(self.origin_z + 12, t.origin_z + t.maxs_z - 10);
		z = qbi::min_(self->origin.z + 12.0f, (E(t)->origin.z + E(t)->maxs.z) - 10.0f);
		// vr_propimp_hp_from = [self.origin_x, self.origin_y, z] + fwd * (self.maxs_x + gap - (group == 1 ? -1 : 5)) + v_right * 6;
		v0.x = self->origin.x;
		v0.y = self->origin.y;
		v0.z = z;
		t0 = self->maxs.x + gap;
		if (group == 1.0f)
		{
			ternary_77516 = -1.0f;
		}
		else
		{
			ternary_77516 = 5.0f;
		}
		v0 = v0 + (fwd * (t0 - ternary_77516));
		G->vr_propimp_hp_from = v0 + (G->v_right * 6.0f);
		// vr_propimp_hp_to = vr_propimp_hp_from + fwd * 26;
		G->vr_propimp_hp_to = G->vr_propimp_hp_from + (fwd * 26.0f);
		// VR_PropImp_HpXyz(vr_propimp_hp_from)));
		I(OFS_RETURN) = qc::VR_PropImp_HpXyz(G->vr_propimp_hp_from);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(71197, "vr_mock_hand_glide 0\nvr_mock_hand_to main %s\nvr_mock_button ..."), F(OFS_RETURN)));
		// t.maxs, self.origin, vr_propimp_hp_from, vr_propimp_hp_to));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(71198, "hugpunch: case %g, the crate at %v (box %v %v), his %v, the ..."), c, E(t)->origin, E(t)->mins, E(t)->maxs, self->origin, G->vr_propimp_hp_from, G->vr_propimp_hp_to));
		// vr_propimp_hp_phase = 1;
		G->vr_propimp_hp_phase = 1.0f;
		// vr_propimp_hp_frames = 0;
		G->vr_propimp_hp_frames = 0.0f;
		// return;
		return;
	}
	// vr_propimp_hp_frames++;
	G->vr_propimp_hp_frames = G->vr_propimp_hp_frames + 1.0f;
	// if(vr_propimp_hp_phase == 1)
	if (G->vr_propimp_hp_phase == 1.0f)
	{
		// if(vr_propimp_hp_frames < VR_PROPIMP_HP_SETTLE)
		if (G->vr_propimp_hp_frames < G->IID_NAILS_)
		{
			// return;
			return;
		}
		// vr_propimp_hp_h0 = t.health;
		G->vr_propimp_hp_h0 = E(t)->health;
		// localcmd(sprintf("vr_mock_hand_glide 0.1\nvr_mock_hand_to main %s\n", VR_PropImp_HpXyz(vr_propimp_hp_to)));
		I(OFS_RETURN) = qc::VR_PropImp_HpXyz(G->vr_propimp_hp_to);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(71199, "vr_mock_hand_glide 0.1\nvr_mock_hand_to main %s\n"), F(OFS_RETURN)));
		// vr_propimp_hp_phase = 2;
		G->vr_propimp_hp_phase = 2.0f;
		// vr_propimp_hp_frames = 0;
		G->vr_propimp_hp_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_propimp_hp_phase == 2)
	if (G->vr_propimp_hp_phase == 2.0f)
	{
		// if(vr_propimp_hp_frames < VR_PROPIMP_HP_PUNCH)
		if (G->vr_propimp_hp_frames < G->IID_LAVA_NAILGUN_)
		{
			// return;
			return;
		}
		// float dmg = vr_propimp_hp_h0 - (t.modelindex ? t.health : 0);
		if (E(t)->modelindex != 0.0f)
		{
			ternary_77518 = E(t)->health;
		}
		else
		{
			ternary_77518 = 0.0f;
		}
		dmg = G->vr_propimp_hp_h0 - ternary_77518;
		// bprint(sprintf("hugpunch: %s punch %g: damage %g\n", group == 0 ? "hugging" : (group == 1 ? "hugging, from in it," : "control"),
		if (group == 0.0f)
		{
			ternary_77519 = QSTR(71201, "hugging");
		}
		else
		{
			if (group == 1.0f)
			{
				ternary_77520 = QSTR(71202, "hugging, from in it,");
			}
			else
			{
				ternary_77520 = QSTR(71203, "control");
			}
			ternary_77519 = ternary_77520;
			// mod(c, 4) + 1, dmg));
		}
		t0 = qc::mod(c, 4.0f) + 1.0f;
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71200, "hugpunch: %s punch %g: damage %g\n"), ternary_77519, t0, dmg));
		// if(dmg > 0)
		if (dmg > 0.0f)
		{
			// vr_propimp_hp_hits = vr_propimp_hp_hits + pow(16, group);
			QBUILTIN(qb::pow, 16.0f, group);
			G->vr_propimp_hp_hits = G->vr_propimp_hp_hits + F(OFS_RETURN);
		}
		// localcmd(sprintf("vr_mock_hand_glide 0.4\nvr_mock_hand_to main %s\n", VR_PropImp_HpXyz(vr_propimp_hp_from)));
		I(OFS_RETURN) = qc::VR_PropImp_HpXyz(G->vr_propimp_hp_from);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(71204, "vr_mock_hand_glide 0.4\nvr_mock_hand_to main %s\n"), F(OFS_RETURN)));
		// vr_propimp_hp_phase = 3;
		G->vr_propimp_hp_phase = 3.0f;
		// vr_propimp_hp_frames = 0;
		G->vr_propimp_hp_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_propimp_hp_frames < VR_PROPIMP_HP_BACK)
	if (G->vr_propimp_hp_frames < G->IID_ANTIGRAV_)
	{
		// return;
		return;
	}
	// vr_propimp_hp_case++;
	G->vr_propimp_hp_case = G->vr_propimp_hp_case + 1.0f;
	// vr_propimp_hp_phase = 0;
	G->vr_propimp_hp_phase = 0.0f;
	// if(vr_propimp_hp_case < 12)
	if (G->vr_propimp_hp_case < 12.0f)
	{
		// return;
		return;
	}
	// float hugged = mod(vr_propimp_hp_hits, 16);
	hugged = qc::mod(G->vr_propimp_hp_hits, 16.0f);
	// float inside = mod(floor(vr_propimp_hp_hits / 16), 16);
	inside = qc::mod(qbi::floor(G->vr_propimp_hp_hits / 16.0f), 16.0f);
	// float control = floor(vr_propimp_hp_hits / 256);
	control = qbi::floor(G->vr_propimp_hp_hits / 256.0f);
	// VR_Test_Check(hugged == 4, sprintf("hugging the crate: %g of 4 punches land", hugged));
	t0 = hugged == 4.0f;
	QBUILTIN(qb::sprintf, QSTR(71205, "hugging the crate: %g of 4 punches land"), hugged);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(inside == 4, sprintf("hugging it, each punch from 3 units in: %g of 4 land", inside));
	t0 = inside == 4.0f;
	QBUILTIN(qb::sprintf, QSTR(71206, "hugging it, each punch from 3 units in: %g of 4 land"), inside);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(control == 4, sprintf("the crate 6 units off: %g of 4 punches land", control));
	t0 = control == 4.0f;
	QBUILTIN(qb::sprintf, QSTR(71207, "the crate 6 units off: %g of 4 punches land"), control);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_PropImp_HpClear();
	qc::VR_PropImp_HpClear();
	// localcmd("vr_mock_hand_glide 0\nvr_mock_button main grip 0\n");
	QBUILTIN(qb::localcmd, QSTR(71208, "vr_mock_hand_glide 0\nvr_mock_button main grip 0\n"));
	// vr_propimp_hp_on = FALSE;
	G->vr_propimp_hp_on = G->cVR_OffHand;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_propimpact_test.qc:1459
void VR_PropImp_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_TestFrame, 2);
	float ask, yaw, t0;
	int p, oself;
	glm::vec3 v0, v1, v2;
	// if(vr_gt_on)
	if (G->vr_gt_on != 0.0f)
	{
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(p != world)
		if (p != G->world.ofs ())
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// VR_GT_Step();
			qc::VR_GT_Step();
			// self = oself;
			G->self = Ent (oself);
		}
		// if(vr_propimp_ft_on)
	}
	if (G->vr_propimp_ft_on != 0.0f)
	{
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(p != world)
		if (p != G->world.ofs ())
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// VR_PropImp_FtStep();
			qc::VR_PropImp_FtStep();
			// self = oself;
			G->self = Ent (oself);
		}
		// if(vr_propimp_fh_on)
	}
	if (G->vr_propimp_fh_on != 0.0f)
	{
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(p != world)
		if (p != G->world.ofs ())
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// VR_PropImp_FhStep();
			qc::VR_PropImp_FhStep();
			// self = oself;
			G->self = Ent (oself);
		}
		// if(vr_propimp_mt_on)
	}
	if (G->vr_propimp_mt_on != 0.0f)
	{
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(p != world)
		if (p != G->world.ofs ())
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// VR_PropImp_MtStep();
			qc::VR_PropImp_MtStep();
			// self = oself;
			G->self = Ent (oself);
		}
		// if(vr_propimp_hp_on)
	}
	if (G->vr_propimp_hp_on != 0.0f)
	{
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(p != world)
		if (p != G->world.ofs ())
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// VR_PropImp_HpStep();
			qc::VR_PropImp_HpStep();
			// self = oself;
			G->self = Ent (oself);
		}
		// if(vr_propimp_bl_next && time >= vr_propimp_bl_next)
	}
	if (G->vr_propimp_bl_next && (G->time >= G->vr_propimp_bl_next))
	{
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(p != world)
		if (p != G->world.ofs ())
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// VR_PropImp_BlastStep();
			qc::VR_PropImp_BlastStep();
			// self = oself;
			G->self = Ent (oself);
		}
		// if(vr_propimp_lt_next && time >= vr_propimp_lt_next)
	}
	if (G->vr_propimp_lt_next && (G->time >= G->vr_propimp_lt_next))
	{
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(p != world)
		if (p != G->world.ofs ())
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// VR_PropImp_LightStep();
			qc::VR_PropImp_LightStep();
			// self = oself;
			G->self = Ent (oself);
		}
		// float ask = cvar_hget(cvarh_vr_prop_impact_test);
	}
	ask = qbi::cvar_hget(G->cvarh_vr_prop_impact_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_prop_impact_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(52832, "vr_prop_impact_test"), QSTR(53525, "0"));
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(ask == 2)
	switch (qcpp_case(ask))
	{
	case 2:
		// vr_propimp_lt_step = 0;
		G->vr_propimp_lt_step = 0.0f;
		// vr_propimp_lt_thing = world;
		G->vr_propimp_lt_thing = G->world;
		// vr_propimp_lt_crate = world;
		G->vr_propimp_lt_crate = G->world;
		// VR_PropImp_LightStep();
		qc::VR_PropImp_LightStep();
		// else if(ask == 7)
		break;
	case 7:
		// VR_Test_BeginFlags("gibtable", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(71209, "gibtable"), G->TRUE_);
		// vr_gt_on = TRUE;
		G->vr_gt_on = G->TRUE_;
		// vr_gt_row = 0;
		G->vr_gt_row = 0.0f;
		// vr_gt_hurt = FALSE;
		G->vr_gt_hurt = G->cVR_OffHand;
		// vr_gt_phase = 0;
		G->vr_gt_phase = 0.0f;
		// vr_gt_at = self.origin + normalize('1 0 0' * cos(self.angles_y * 0.0174533) + '0 1 0' * sin(self.angles_y * 0.0174533)) * 200;
		v0 = E(G->self)->origin;
		v1 = glm::vec3(1.0f, 0.0f, 0.0f) * qbi::cos(E(G->self)->angles.y * 0.0174532998f);
		v2 = glm::vec3(0.0f, 1.0f, 0.0f) * qbi::sin(E(G->self)->angles.y * 0.0174532998f);
		v1 = qbi::normalize(v1 + v2) * 200.0f;
		G->vr_gt_at = v0 + v1;
		// vr_gt_gibbed_throw = vr_gt_rows_throw = vr_gt_gibbed_light = vr_gt_rows_light = 0;
		G->vr_gt_rows_light = 0.0f;
		G->vr_gt_gibbed_light = 0.0f;
		G->vr_gt_rows_throw = 0.0f;
		G->vr_gt_gibbed_throw = 0.0f;
		// vr_gt_gibbed_quad = vr_gt_rows_quad = vr_gt_gibbed_top = vr_gt_rows_top = 0;
		G->vr_gt_rows_top = 0.0f;
		G->vr_gt_gibbed_top = 0.0f;
		G->vr_gt_rows_quad = 0.0f;
		G->vr_gt_gibbed_quad = 0.0f;
		// else if(ask == 4)
		break;
	case 4:
		// VR_PropImp_FtClear();
		qc::VR_PropImp_FtClear();
		// vr_propimp_ft_on = TRUE;
		G->vr_propimp_ft_on = G->TRUE_;
		// vr_propimp_ft_case = 0;
		G->vr_propimp_ft_case = 0.0f;
		// vr_propimp_ft_phase = 0;
		G->vr_propimp_ft_phase = 0.0f;
		// VR_Test_BeginFlags("fueltankhit", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(71210, "fueltankhit"), G->TRUE_);
		// if(!vr_propimp_ft_at)
		if (!G->vr_propimp_ft_at)
		{
			// vr_propimp_ft_at = spawn();
			G->vr_propimp_ft_at = Ent (QBUILTINI(qb::spawn));
			// vr_propimp_ft_at.classname = "vr_propimp_ft_at";
			Ent (G->vr_propimp_ft_at).set (&qfields::classname, game::Str (QSTR(71211, "vr_propimp_ft_at")));
		}
		// setorigin(vr_propimp_ft_at, self.origin);
		QBUILTIN(qb::setorigin, G->vr_propimp_ft_at, E(G->self)->origin);
		// vr_propimp_ft_at.angles = '0 1 0' * self.angles_y;
		v0 = glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->angles.y;
		Ent (G->vr_propimp_ft_at).set (&qfields::angles, v0);
		// vr_propimp_ft_rope = cvar_hget(cvarh_vr_adgun_tank_rope);
		G->vr_propimp_ft_rope = qbi::cvar_hget(G->cvarh_vr_adgun_tank_rope);
		// cvar_set("vr_adgun_tank_rope", "3");
		QBUILTIN(qb::cvar_set, QSTR(51174, "vr_adgun_tank_rope"), QSTR(54890, "3"));
		// else if(ask == 5)
		break;
	case 5:
		// VR_PropImp_FhClear();
		qc::VR_PropImp_FhClear();
		// vr_propimp_fh_on = TRUE;
		G->vr_propimp_fh_on = G->TRUE_;
		// vr_propimp_fh_case = 0;
		G->vr_propimp_fh_case = 0.0f;
		// vr_propimp_fh_phase = 0;
		G->vr_propimp_fh_phase = 0.0f;
		// VR_Test_BeginFlags("flailhead_hit", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(71212, "flailhead_hit"), G->TRUE_);
		// if(!vr_propimp_fh_at)
		if (!G->vr_propimp_fh_at)
		{
			// vr_propimp_fh_at = spawn();
			G->vr_propimp_fh_at = Ent (QBUILTINI(qb::spawn));
			// vr_propimp_fh_at.classname = "vr_propimp_fh_at";
			Ent (G->vr_propimp_fh_at).set (&qfields::classname, game::Str (QSTR(71213, "vr_propimp_fh_at")));
		}
		// setorigin(vr_propimp_fh_at, self.origin);
		QBUILTIN(qb::setorigin, G->vr_propimp_fh_at, E(G->self)->origin);
		// vr_propimp_fh_at.angles = '0 1 0' * self.angles_y;
		v0 = glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->angles.y;
		Ent (G->vr_propimp_fh_at).set (&qfields::angles, v0);
		// vr_propimp_fh_chain = cvar_hget(cvarh_vr_flail_chain);
		G->vr_propimp_fh_chain = qbi::cvar_hget(G->cvarh_vr_flail_chain);
		// vr_propimp_fh_health = self.health;
		G->vr_propimp_fh_health = E(G->self)->health;
		// cvar_set("vr_flail_chain", "2");
		QBUILTIN(qb::cvar_set, QSTR(52163, "vr_flail_chain"), QSTR(54925, "2"));
		// else if(ask == 8)
		break;
	case 8:
		// VR_PropImp_HpClear();
		qc::VR_PropImp_HpClear();
		// vr_propimp_hp_on = TRUE;
		G->vr_propimp_hp_on = G->TRUE_;
		// vr_propimp_hp_case = 0;
		G->vr_propimp_hp_case = 0.0f;
		// vr_propimp_hp_phase = 0;
		G->vr_propimp_hp_phase = 0.0f;
		// vr_propimp_hp_hits = 0;
		G->vr_propimp_hp_hits = 0.0f;
		// float yaw = rint(self.angles_y / 90) * 90;
		yaw = qbi::rint(E(G->self)->angles.y / 90.0f) * 90.0f;
		// makevectors('0 1 0' * yaw);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * yaw);
		// vr_propimp_hp_fwd = [rint(v_forward_x), rint(v_forward_y), 0];
		t0 = qbi::rint(G->v_forward.x);
		F(OFS_RETURN) = qbi::rint(G->v_forward.y);
		v0.x = t0;
		v0.y = F(OFS_RETURN);
		v0.z = 0.0f;
		G->vr_propimp_hp_fwd = v0;
		// VR_Test_BeginFlags("hugpunch", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(71214, "hugpunch"), G->TRUE_);
		// else if(ask == 6)
		break;
	case 6:
		// VR_PropImp_MtClear();
		qc::VR_PropImp_MtClear();
		// vr_propimp_mt_on = TRUE;
		G->vr_propimp_mt_on = G->TRUE_;
		// vr_propimp_mt_case = 0;
		G->vr_propimp_mt_case = 0.0f;
		// vr_propimp_mt_phase = 0;
		G->vr_propimp_mt_phase = 0.0f;
		// VR_Test_BeginFlags("magthrow", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(71215, "magthrow"), G->TRUE_);
		// if(!vr_propimp_mt_at)
		if (!G->vr_propimp_mt_at)
		{
			// vr_propimp_mt_at = spawn();
			G->vr_propimp_mt_at = Ent (QBUILTINI(qb::spawn));
			// vr_propimp_mt_at.classname = "vr_propimp_mt_at";
			Ent (G->vr_propimp_mt_at).set (&qfields::classname, game::Str (QSTR(71216, "vr_propimp_mt_at")));
		}
		// setorigin(vr_propimp_mt_at, self.origin);
		QBUILTIN(qb::setorigin, G->vr_propimp_mt_at, E(G->self)->origin);
		// vr_propimp_mt_at.angles = '0 1 0' * self.angles_y;
		v0 = glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->angles.y;
		Ent (G->vr_propimp_mt_at).set (&qfields::angles, v0);
		// else if(ask == 3)
		break;
	case 3:
		// vr_propimp_bl_step = 0;
		G->vr_propimp_bl_step = 0.0f;
		// vr_propimp_bl_crate = world;
		G->vr_propimp_bl_crate = G->world;
		// vr_propimp_bl_pending = world;
		G->vr_propimp_bl_pending = G->world;
		// VR_PropImp_BlastStep();
		qc::VR_PropImp_BlastStep();
		// else
		// VR_PropImp_Run();
		break;
	default:
		qc::VR_PropImp_Run();
		// self = oself;
		break;
	}
	G->self = Ent (oself);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PropImp_StandInDie ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_StandInDie ();
	QCPP_DONEG();
}
void VR_PropImp_Broken ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PropImp_Broken (I(OFS_PARM0));
}
void VR_PropImp_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PropImp_Spawn (F(OFS_PARM0), QV(OFS_PARM1));
}
void VR_PropImp_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PropImp_Name (F(OFS_PARM0));
}
void VR_PropImp_Done ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_Done (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PropImp_Blow ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_Blow (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_PropImp_Touch ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_Touch (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_PropImp_FindWall ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PropImp_FindWall ();
}
void VR_PropImp_Smash ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_Smash (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_PropImp_Thrown ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_Thrown (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_PropImp_ADStandIn ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_ADStandIn (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_PropImp_ThrowMult ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PropImp_ThrowMult (F(OFS_PARM0));
}
void VR_PropImp_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_Run ();
	QCPP_DONEG();
}
void VR_PropImp_LightName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PropImp_LightName (F(OFS_PARM0));
}
void VR_PropImp_LightMake ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PropImp_LightMake (F(OFS_PARM0), QV(OFS_PARM1));
}
void VR_PropImp_LightStep ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_LightStep ();
	QCPP_DONEG();
}
void VR_PropImp_BlastStep ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_BlastStep ();
	QCPP_DONEG();
}
void VR_PropImp_FtSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PropImp_FtSpeed (F(OFS_PARM0));
}
void VR_PropImp_FtClear ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_FtClear ();
	QCPP_DONEG();
}
void VR_PropImp_FtStep ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_FtStep ();
	QCPP_DONEG();
}
void VR_PropImp_FhSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PropImp_FhSpeed (F(OFS_PARM0));
}
void VR_PropImp_FhFlail ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PropImp_FhFlail ();
}
void VR_PropImp_FhRemake ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PropImp_FhRemake (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_PropImp_FhClear ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_FhClear ();
	QCPP_DONEG();
}
void VR_PropImp_FhStep ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_FhStep ();
	QCPP_DONEG();
}
void VR_PropImp_MtClear ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_MtClear ();
	QCPP_DONEG();
}
void VR_PropImp_MtStep ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_MtStep ();
	QCPP_DONEG();
}
void VR_GT_PropName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_GT_PropName (F(OFS_PARM0));
}
void VR_GT_PropMass ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GT_PropMass (F(OFS_PARM0));
}
void VR_GT_WeaponName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_GT_WeaponName (F(OFS_PARM0));
}
void VR_GT_WeaponDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GT_WeaponDamage (F(OFS_PARM0));
}
void VR_GT_Row ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GT_Row (F(OFS_PARM0));
}
void VR_GT_MakeProp ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_GT_MakeProp (F(OFS_PARM0), QV(OFS_PARM1));
}
void VR_GT_Clear ()
{
	float *const qg = qcvm->globals;
	qc::VR_GT_Clear ();
	QCPP_DONEG();
}
void VR_GT_Deliver ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GT_Deliver (I(OFS_PARM0));
}
void VR_GT_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_GT_Step ();
	QCPP_DONEG();
}
void VR_PropImp_HpClear ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_HpClear ();
	QCPP_DONEG();
}
void VR_PropImp_HpXyz ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PropImp_HpXyz (QV(OFS_PARM0));
}
void VR_PropImp_HpStep ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_HpStep ();
	QCPP_DONEG();
}
void VR_PropImp_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PropImp_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
