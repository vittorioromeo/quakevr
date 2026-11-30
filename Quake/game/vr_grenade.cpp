// vr_grenade.cpp -- the game code of QuakeC's vr_grenade.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_grenade.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_pouch_tried = 1840;
} // namespace fld
namespace qb
{
constexpr int drawnbounds = 202;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int particle2 = 67;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int findradius = 20;
constexpr int substring = 62;
constexpr int haptic = 71;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int carrypouch = 123;
constexpr int remove = 14;
constexpr int traceline = 15;
constexpr int atan2 = 64;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Grenade_Fuse = 1297;
constexpr int VR_GrenShot_Is = 1298;
constexpr int VR_GrenShot_Update = 1299;
constexpr int VR_GrenShot_Make = 1300;
constexpr int VR_GrenShot_Spent = 1301;
constexpr int VR_GrenShot_Boom = 1302;
constexpr int VR_GrenShot_SetOff = 1303;
constexpr int VR_GrenShot_BlowSetsOff = 1304;
constexpr int VR_GrenShot_Knock = 1305;
constexpr int VR_GrenShot_Damage = 1306;
constexpr int VR_Grenade_On = 1307;
constexpr int VR_Grenade_Light = 1308;
constexpr int VR_Grenade_Sparks = 1309;
constexpr int VR_Grenade_Relight = 1310;
constexpr int VR_Grenade_Setup = 1311;
constexpr int VR_Grenade_Make = 1312;
constexpr int VR_Grenade_Detach = 1313;
constexpr int VR_Grenade_Explode = 1314;
constexpr int VR_Grenade_BounceSound = 1315;
constexpr int VR_Grenade_OnBody = 1316;
constexpr int VR_Grenade_Spent = 1317;
constexpr int VR_Grenade_Touch = 1318;
constexpr int VR_Grenade_Caught = 1319;
constexpr int VR_Grenade_Is = 1320;
constexpr int VR_Grenade_Return = 1321;
constexpr int VR_Grenade_PalmDir = 1322;
constexpr int VR_Grenade_HandCatches = 1323;
constexpr int VR_Grenade_Take = 1324;
constexpr int VR_Grenade_TrapHold = 1325;
constexpr int VR_Grenade_Trap = 1326;
constexpr int VR_Grenade_TrapTick = 1327;
constexpr int VR_Grenade_Meet = 1328;
constexpr int VR_Grenade_InFlight = 1329;
constexpr int VR_Grenade_Catchable = 1330;
constexpr int VR_Grenade_CatchCheck = 1331;
constexpr int VR_Grenade_HandTouch = 1332;
constexpr int VR_Grenade_Released = 1333;
constexpr int VR_Grenade_Cue = 1334;
constexpr int VR_Grenade_Think = 1335;
constexpr int VR_HandGrenade_Ammo = 1336;
constexpr int VR_HandGrenade_MaxAmmo = 1337;
constexpr int VR_HandGrenade_AmmoBack = 1338;
constexpr int VR_HandGrenade_WantsMulti = 1339;
constexpr int VR_HandGrenade_Armed = 1340;
constexpr int VR_HandGrenade_Unarmed = 1341;
constexpr int VR_HandGrenade_AtPouch = 1342;
constexpr int VR_HandGrenade_Haptic = 1343;
constexpr int VR_HandGrenade_AmmoChanged = 1344;
constexpr int VR_HandGrenade_Model = 1345;
constexpr int VR_HandGrenade_Look = 1346;
constexpr int VR_HandGrenade_GoLive = 1347;
constexpr int VR_HandGrenade_Arm = 1348;
constexpr int VR_HandGrenade_Make = 1349;
constexpr int VR_HandGrenade_Mine = 1350;
constexpr int VR_HandGrenade_Take = 1351;
constexpr int VR_HandGrenade_LetGo = 1352;
constexpr int VR_HandGrenade_Trigger = 1353;
constexpr int VR_HandGrenade_LevelEnd = 1354;
constexpr int VR_HandGrenade_PouchHandEmpty = 1355;
constexpr int VR_HandGrenade_GrabCandidate = 1356;
constexpr int VR_HandGrenade_HandFrame = 1357;
constexpr int VR_Lob_Clear = 1358;
constexpr int VR_Lob_Velocity = 1359;
constexpr int VR_Lob_Aim = 1360;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_grenade.qc:109
float VR_Grenade_Fuse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Fuse, 2);
	// return min(5, max(1, cvar_hget(cvarh_vr_grenade_fuse)));
	F(OFS_PARM0) = G->cvarh_vr_grenade_fuse;
	QCPP_BUILTIN(123952, 1, 241); // cvar_hget
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(123955, 2, 58); // max
	F(OFS_PARM0) = 5.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(123958, 2, 57); // min
	return F(OFS_RETURN);
}

// vr_grenade.qc:137
float VR_GrenShot_Is (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Is, 3);
	float t0, t1;
	// return g.vr_shootnade && !g.vr_shot_off;
	t0 = E(g_)->vr_shootnade;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(g_)->vr_shot_off;
	}
	return t0 && t1;
}

// vr_grenade.qc:144
void VR_GrenShot_Update (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Update, 2);
	float t1 = F(79356); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_GrenShot_Is(g) || !cvar_hget(cvarh_vr_grenade_shoot) || g.carry_player != world || g.vr_gren_trap != world ||
	t0 = !qc::VR_GrenShot_Is(g_);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_grenade_shoot);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(g_)->carry_player != G->world;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(g_)->vr_gren_trap != G->world;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// g.solid == SOLID_NOT)
		t1 = E(g_)->solid == G->cVR_OffHand;
	}
	if (t0 || t1)
	{
		// g.takedamage = DAMAGE_NO;
		Ent (g_).set (&qfields::takedamage, 0.0f);
		// g.vr_shot_radius = 0;
		Ent (g_).set (&qfields::vr_shot_radius, 0.0f);
		// return;
		return;
	}
	// g.takedamage = DAMAGE_YES; // (not DAMAGE_AIM: no autoaim at it, and Quake's grenades bounce off it)
	Ent (g_).set (&qfields::takedamage, G->TRUE_);
	// g.health = 1; // (what some touches test: Hipnotic's laser)
	Ent (g_).set (&qfields::health, 1.0f);
	// g.vr_shot_radius = max(0.5, g.vr_shot_half + max(0, cvar_hget(cvarh_vr_grenade_shoot_pad)));
	t0 = E(g_)->vr_shot_half;
	t0 = t0 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_grenade_shoot_pad));
	F(OFS_RETURN) = qbi::max_(0.5f, t0);
	Ent (g_).set (&qfields::vr_shot_radius, F(OFS_RETURN));
	// };
}

// vr_grenade.qc:159
void VR_GrenShot_Make (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Make, 3);
	int t0;
	glm::vec3 lo, hi;
	// vector lo = drawnbounds(g, 0); // (as drawn: vr_grenade_scale)
	lo = QBUILTINV(qb::drawnbounds, g_, 0.0f);
	// vector hi = drawnbounds(g, 1);
	hi = QBUILTINV(qb::drawnbounds, g_, 1.0f);
	// g.vr_shootnade = TRUE;
	Ent (g_).set (&qfields::vr_shootnade, G->TRUE_);
	// g.vr_shot_off = FALSE;
	Ent (g_).set (&qfields::vr_shot_off, 0.0f);
	// g.vr_shot_half = max(hi_x - lo_x, max(hi_y - lo_y, hi_z - lo_z)) * 0.5;
	t0 = QI(hi.x - lo.x);
	t0 = QI(qbi::max_(QF(t0), qbi::max_(hi.y - lo.y, hi.z - lo.z)) * 0.5f);
	Ent (g_).set (&qfields::vr_shot_half, QF(t0));
	// g.vr_shot_ownfrom = time + VR_GRENSHOT_OWN_GRACE;
	Ent (g_).set (&qfields::vr_shot_ownfrom, G->time + G->VR_PARRY_ROCK_);
	// dprint(sprintf("grenade: %s (%s) drawn %v\n", g.classname, g.model, hi - lo)); // (its size as drawn: vr_grenade_scale)
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54621, "grenade: %s (%s) drawn %v\n"), E(g_)->classname.bits (), E(g_)->model.bits (), hi - lo));
	// VR_GrenShot_Update(g);
	qc::VR_GrenShot_Update(g_);
	// };
}

// vr_grenade.qc:172
void VR_GrenShot_Spent (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Spent, 4);
	// g.vr_shot_off = TRUE;
	Ent (g_).set (&qfields::vr_shot_off, G->TRUE_);
	// VR_GrenShot_Update(g);
	qc::VR_GrenShot_Update(g_);
	// };
}

// vr_grenade.qc:179
void VR_GrenShot_Boom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Boom, 6);
	// dprint(sprintf("grenade: %s goes off at %v (%s's)\n", self.classname, self.origin, self.owner.classname));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54622, "grenade: %s goes off at %v (%s's)\n"), E(G->self)->classname.bits (), E(G->self)->origin, E(E(G->self)->owner)->classname.bits ()));
	// self.think = self.vr_shot_boom;
	game::self ().set (&qfields::think, E(G->self)->vr_shot_boom);
	// self.think();
	QCALLD(E(G->self)->think);
	// };
}

// vr_grenade.qc:188
void VR_GrenShot_SetOff (int g_, int xBy, float xDelay, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_SetOff, 2);
	float ternary, t0, t1;
	int fuse;
	// VR_GrenShot_Spent(g);
	qc::VR_GrenShot_Spent(g_);
	// if(xBy != world && xBy != g && (xBy.flags & (FL_CLIENT | FL_MONSTER)))
	t1 = xBy != g_;
	t0 = (xBy != G->world.ofs ()) && t1;
	if (QI(t0))
	{
		t1 = (float)((int)E(xBy)->flags & (int)40.0f);
	}
	if (t0 && t1)
	{
		// g.owner = xBy;
		Ent (g_).set (&qfields::owner, Ent (xBy));
	}
	// string fuse = "a dud";
	fuse = QSTR(54623, "a dud");
	// if(!g.vr_hgren || g.vr_hgren_armed)
	if ((!E(g_)->vr_hgren) || E(g_)->vr_hgren_armed)
	{
		// fuse = sprintf("%.2f s before its fuse", (g.vr_grenade ? g.vr_gren_fuse : g.nextthink) - time);
		if (E(g_)->vr_grenade != 0.0f)
		{
			ternary = E(g_)->vr_gren_fuse;
		}
		else
		{
			ternary = E(g_)->nextthink;
		}
		fuse = QBUILTINI(qb::sprintf, QSTR(54624, "%.2f s before its fuse"), ternary - G->time);
	}
	// g.origin, g.owner.classname, fuse, vlen(g.velocity)));
	t0 = E(g_)->owner.bits ();
	F(OFS_RETURN) = qbi::vlen(E(g_)->velocity);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54625, "grenade: %s set off by %s (%s) at %v, %s's (%s, %.0f u/s)\n"), E(g_)->classname.bits (), E(xBy)->classname.bits (), xHow, E(g_)->origin, E(QI(t0))->classname.bits (), fuse, F(OFS_RETURN)));
	// if(g.vr_grenade)
	if (E(g_)->vr_grenade != 0.0f)
	{
		// if(g.vr_hgren && !g.vr_hgren_armed)
		t0 = E(g_)->vr_hgren;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !E(g_)->vr_hgren_armed;
		}
		if (t0 && t1)
		{
			// g.vr_hgren_armed = TRUE; // (a dud: no pin, no fuse; it goes off all the same)
			Ent (g_).set (&qfields::vr_hgren_armed, G->TRUE_);
			// VR_HandGrenade_GoLive(g);
			qc::VR_HandGrenade_GoLive(g_);
		}
		// g.vr_gren_fuse = time + xDelay; // (its tick: VR_Grenade_Think)
		Ent (g_).set (&qfields::vr_gren_fuse, G->time + xDelay);
		// vr_gren_fuse_last = max(vr_gren_fuse_last, g.vr_gren_fuse);
		G->vr_gren_fuse_last = qbi::max_(G->vr_gren_fuse_last, E(g_)->vr_gren_fuse);
		// return;
		return;
	}
	// g.vr_shot_boom = g.think; // (Quake's grenade: its think is its blast)
	Ent (g_).set (&qfields::vr_shot_boom, E(g_)->think);
	// if(g.vr_ammo_boom)
	if (E(g_)->vr_ammo_boom)
	{
		// g.vr_shot_boom = g.vr_ammo_boom; // (a launcher's round lying about: its think is its fading; vr_reload.qc)
		Ent (g_).set (&qfields::vr_shot_boom, E(g_)->vr_ammo_boom);
	}
	// g.think = VR_GrenShot_Boom;
	Ent (g_).set (&qfields::think, G->VR_GrenShot_Boom);
	// g.nextthink = time + xDelay;
	Ent (g_).set (&qfields::nextthink, G->time + xDelay);
	// };
}

// vr_grenade.qc:236
float VR_GrenShot_BlowSetsOff (float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_BlowSetsOff, 2);
	float hand, heavy, need, ternary, least, t0, t1;
	int b;
	// if(vr_grenshot_saw)
	if (G->vr_grenshot_saw != 0.0f)
	{
		// vr_grenshot_why = "a running chainsaw";
		G->vr_grenshot_why = game::Str (QSTR(54626, "a running chainsaw"));
		// return TRUE;
		return G->TRUE_;
	}
	// float hand = hit_hand;
	hand = G->hit_hand;
	// if(hand != cVR_MainHand && hand != cVR_OffHand)
	t1 = hand != G->cVR_OffHand;
	if ((hand != G->TRUE_) && t1)
	{
		// vr_grenshot_why = "not a hand's blow";
		G->vr_grenshot_why = game::Str (QSTR(54627, "not a hand's blow"));
		// return FALSE;
		return 0.0f;
	}
	// entity b = VR_Blow(hand);
	b = qc::VR_Blow(hand);
	// float heavy = ((b.mh_thing == VR_MTHING_SWORD || b.mh_thing == VR_MTHING_AXE || b.mh_thing == VR_MTHING_CLUB ||
	t0 = E(b)->mh_thing == G->TRUE_;
	if (!QI(t0))
	{
		t1 = E(b)->mh_thing == G->VR_ATT_DAGGER_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(b)->mh_thing == G->AID_LAVA_NAILS_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// b.mh_thing == VR_MTHING_SAW || b.mh_thing == VR_MTHING_CROWBAR) && b.mh_kind != VR_MKIND_POMMEL);
		t1 = E(b)->mh_thing == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(b)->mh_thing == G->AID_PLASMA_;
	}
	heavy = (t0 || t1) && E(b)->mh_kind != G->VR_ATT_DAGGER_;
	// float need = max(0, cvar_hget(heavy ? cvarh_vr_grenade_melee_speed_weapon : cvarh_vr_grenade_melee_speed));
	if (heavy != 0.0f)
	{
		ternary = G->cvarh_vr_grenade_melee_speed_weapon;
	}
	else
	{
		ternary = G->cvarh_vr_grenade_melee_speed;
	}
	need = qbi::max_(0.0f, qbi::cvar_hget(ternary));
	// float least = max(0, cvar_hget(cvarh_vr_grenade_melee_damage));
	least = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_grenade_melee_damage));
	// vr_grenshot_why = sprintf("%.1f m/s of %.1f, %.1f damage of %.1f", b.mh_speed, need, damage, least);
	G->vr_grenshot_why = game::Str (QBUILTINI(qb::sprintf, QSTR(54628, "%.1f m/s of %.1f, %.1f damage of %.1f"), E(b)->mh_speed, need, damage, least));
	// return b.mh_speed >= need && damage >= least;
	return (E(b)->mh_speed >= need) && (damage >= least);
}

// vr_grenade.qc:261
void VR_GrenShot_Knock (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Knock, 6);
	const Ent self = game::self ();
	float hand, speed, want, ternary, t1, t2;
	int b;
	glm::vec3 v, v0;
	// float hand = hit_hand;
	hand = G->hit_hand;
	// vector v = '0 0 0';
	v = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(hand == cVR_MainHand || hand == cVR_OffHand)
	t2 = hand == G->cVR_OffHand;
	if ((hand == G->TRUE_) || t2)
	{
		// entity b = VR_Blow(hand);
		b = qc::VR_Blow(hand);
		// v = b.mh_vfar;
		v = E(b)->mh_vfar;
		// if(b.mh_kind == VR_MKIND_POMMEL || b.mh_kind == VR_MKIND_PUNCH)
		if (E(b)->mh_kind == G->VR_ATT_DAGGER_ || E(b)->mh_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// v = b.mh_vgrip;
			v = E(b)->mh_vgrip;
		}
		// v = VR_Blow_ToWorld(v) * VRMetersToUnits() + self.velocity;
		v0 = qc::VR_Blow_ToWorld(v);
		v0 = v0 * qc::VRMetersToUnits();
		v = v0 + self->velocity;
		// else
		// v = hit_dir * VR_GRENSHOT_KNOCK_MIN;
	}
	else
	{
		v = G->hit_dir * G->VR_GRENSHOT_KNOCK_MIN_;
		// float speed = vlen(v);
	}
	speed = qbi::vlen(v);
	// if(speed < 1)
	if (speed < 1.0f)
	{
		// v = g.origin - self.origin; // (no way known: away from you)
		v = E(g_)->origin - self->origin;
		// speed = 1;
		speed = 1.0f;
	}
	// float want = min(VR_BAT_MAX_SPEED, max(VR_GRENSHOT_KNOCK_MIN, speed));
	want = qbi::min_(G->CHARMED_RADIUS_, qbi::max_(G->VR_GRENSHOT_KNOCK_MIN_, speed));
	// v = v * (want / max(1, vlen(v)));
	t1 = want / qbi::max_(1.0f, qbi::vlen(v));
	v = v * t1;
	// if((g.flags & FL_ONGROUND) && v_z < want * VR_GRENSHOT_KNOCK_LIFT)
	t1 = (float)((int)E(g_)->flags & (int)G->FL_ONGROUND_);
	t2 = t1 != 0.0f;
	if (QI(t2))
	{
		t2 = v.z < (want * G->VR_COUNTER_PULSE_EVERY_);
	}
	if (t1 && t2)
	{
		// v_z = want * VR_GRENSHOT_KNOCK_LIFT;
		v.z = want * G->VR_COUNTER_PULSE_EVERY_;
	}
	// dprint(sprintf("grenade: %s batted by a blow (%s): %.0f u/s\n", g.classname, vr_grenshot_why, vlen(v)));
	F(OFS_RETURN) = qbi::vlen(v);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54629, "grenade: %s batted by a blow (%s): %.0f u/s\n"), E(g_)->classname.bits (), G->vr_grenshot_why, F(OFS_RETURN)));
	// VR_Deflect_Send(g, v, hand < 0 ? cVR_MainHand : hand, "blow");
	if (hand < 0.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = hand;
	}
	qc::VR_Deflect_Send(g_, v, ternary, QSTR(54630, "blow"));
	// };
}

// vr_grenade.qc:299
float VR_GrenShot_Damage (int targ, int inflictor, int attacker, float damage, float xMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenShot_Damage, 2);
	float t1 = F(79356); // (read before written on a path: the VM's slot)
	float delay, t0;
	int how;
	// if(!VR_GrenShot_Is(targ) || !targ.takedamage || targ.solid == SOLID_NOT || inflictor == targ || damage <= 0)
	t0 = !qc::VR_GrenShot_Is(targ);
	if (!QI(t0))
	{
		t1 = !E(targ)->takedamage;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(targ)->solid == G->cVR_OffHand;
	}
	t0 = t0 || t1;
	t0 = t0 || (inflictor == targ);
	if (t0 || (damage <= 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(xMelee)
	if (xMelee != 0.0f)
	{
		// if(!cvar_hget(cvarh_vr_grenade_shoot_melee))
		t0 = qbi::cvar_hget(G->cvarh_vr_grenade_shoot_melee);
		if (!QI(t0))
		{
			// return FALSE;
			return 0.0f;
		}
		// if(!VR_GrenShot_BlowSetsOff(damage))
		t0 = qc::VR_GrenShot_BlowSetsOff(damage);
		if (!QI(t0))
		{
			// if(time < targ.vr_deflect_time + VR_GRENSHOT_BATTED)
			if (G->time < (E(targ)->vr_deflect_time + G->VR_BLADE_FROM_CLUB_))
			{
				// return FALSE; // (this swing batted it already)
				return 0.0f;
			}
			// if(cvar_hget(cvarh_vr_deflect) && vlen(targ.velocity) >= VR_GREN_FLYING && VR_Deflect_IsProjectile(targ))
			t0 = qbi::cvar_hget(G->cvarh_vr_deflect);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = qbi::vlen(E(targ)->velocity) >= G->MIN_CHARMER_DISTANCE_;
			}
			if ((t0 && t1) && qc::VR_Deflect_IsProjectile(targ))
			{
				// targ.classname, vr_grenshot_why));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54631, "grenade: %s in flight met by a blow (%s): batted by the swin..."), E(targ)->classname.bits (), G->vr_grenshot_why));
				// return FALSE; // (VR_Deflect bats it this frame; an empty hand catches it)
				return 0.0f;
			}
			// if(attacker.flags & FL_CLIENT)
			if ((float)((int)E(attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// VR_GrenShot_Knock(targ);
				qc::VR_GrenShot_Knock(targ);
			}
			// return FALSE;
			return 0.0f;
		}
		// string how = "a hit";
	}
	how = QSTR(54632, "a hit");
	// float delay = 0;
	delay = 0.0f;
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// how = sprintf("a blast, %s's", inflictor.classname);
		how = QBUILTINI(qb::sprintf, QSTR(54633, "a blast, %s's"), E(inflictor)->classname.bits ());
		// delay = VR_GRENSHOT_CHAIN;
		delay = G->VR_GRENSHOT_CHAIN_;
		// else if(xMelee)
	}
	else if (xMelee != 0.0f)
	{
		// how = sprintf("a blow: %s", vr_grenshot_why);
		how = QBUILTINI(qb::sprintf, QSTR(54634, "a blow: %s"), G->vr_grenshot_why);
		// else if(inflictor != attacker)
	}
	else if (inflictor != attacker)
	{
		// how = inflictor.classname;
		how = E(inflictor)->classname.id ();
	}
	// VR_Highlight_GrenShot(targ, attacker, how);
	qc::VR_Highlight_GrenShot(targ, attacker, how);
	// VR_GrenShot_SetOff(targ, attacker, delay, how);
	qc::VR_GrenShot_SetOff(targ, attacker, delay, how);
	// return TRUE;
	return G->TRUE_;
}

// vr_grenade.qc:351
float VR_Grenade_On (float xPlayers)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_On, 2);
	float mode;
	// float mode = cvar_hget(cvarh_vr_grenade_catch);
	mode = qbi::cvar_hget(G->cvarh_vr_grenade_catch);
	// if(xPlayers)
	if (xPlayers != 0.0f)
	{
		// return mode >= 2;
		return mode >= 2.0f;
	}
	// return mode >= 1;
	return mode >= 1.0f;
}

// vr_grenade.qc:365
void VR_Grenade_Light (int g_, float xNewFuse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Light, 2);
	float t0;
	// if(xNewFuse || g.vr_gren_full <= 0)
	t0 = xNewFuse != 0.0f;
	if (!QI(t0))
	{
		t0 = E(g_)->vr_gren_full <= 0.0f;
	}
	if (xNewFuse || t0)
	{
		// g.vr_gren_full = max(0.1, g.vr_gren_fuse - time);
		F(OFS_RETURN) = qbi::max_(0.100000001f, E(g_)->vr_gren_fuse - G->time);
		Ent (g_).set (&qfields::vr_gren_full, F(OFS_RETURN));
	}
	// g.vr_gren_ticknext = time + 0.15;
	Ent (g_).set (&qfields::vr_gren_ticknext, G->time + 0.150000006f);
	// g.vr_gren_sparknext = time + 0.06;
	Ent (g_).set (&qfields::vr_gren_sparknext, G->time + 0.0599999987f);
	// if(!g.vr_gren_lit)
	if (!QI(E(g_)->vr_gren_lit))
	{
		// g.vr_gren_lit = TRUE;
		Ent (g_).set (&qfields::vr_gren_lit, G->TRUE_);
		// sound(g, CHAN_BODY, "vr/grenade_fuse.wav", 1, ATTN_NORM);
		qc::sound(g_, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(54635, "vr/grenade_fuse.wav"), 1.0f, G->TRUE_);
	}
	// };
}

// vr_grenade.qc:381
void VR_Grenade_Sparks (int g_, float xCount, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Sparks, 8);
	// particle2(g.origin + '0 0 2', '0 0 1' * xSpeed, QVR_PARTICLE_PRESET_SPARKS, xCount);
	QBUILTIN(qb::particle2, E(g_)->origin + glm::vec3(0.0f, 0.0f, 2.0f), glm::vec3(0.0f, 0.0f, 1.0f) * xSpeed, G->AID_LAVA_NAILS_, xCount);
	// };
}

// vr_grenade.qc:389
void VR_Grenade_Relight (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Relight, 1);
	// g.vr_gren_fuse = time + VR_Grenade_Fuse();
	F(OFS_RETURN) = qc::VR_Grenade_Fuse();
	Ent (g_).set (&qfields::vr_gren_fuse, G->time + F(OFS_RETURN));
	// vr_gren_fuse_last = max(vr_gren_fuse_last, g.vr_gren_fuse);
	G->vr_gren_fuse_last = qbi::max_(G->vr_gren_fuse_last, E(g_)->vr_gren_fuse);
	// g.vr_gren_set = TRUE;
	Ent (g_).set (&qfields::vr_gren_set, G->TRUE_);
	// g.vr_gren_free = FALSE;
	Ent (g_).set (&qfields::vr_gren_free, 0.0f);
	// g.vr_gren_lit = FALSE; // (VR_Grenade_Light plays the fizz again on CHAN_BODY: the old one is replaced)
	Ent (g_).set (&qfields::vr_gren_lit, 0.0f);
	// VR_Grenade_Light(g, TRUE);
	qc::VR_Grenade_Light(g_, G->TRUE_);
	// vr_gren_rearms++;
	G->vr_gren_rearms = G->vr_gren_rearms + 1.0f;
	// sound_pitch(g, CHAN_ITEM, "vr/grenade_pin.wav", 0.5, ATTN_NORM, 150);
	qc::sound_pitch(g_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(54639, "vr/grenade_pin.wav"), 0.5f, G->TRUE_, 150.0f);
	// VR_Grenade_Sparks(g, 12, 90);
	qc::VR_Grenade_Sparks(g_, 12.0f, 90.0f);
	// };
}

// vr_grenade.qc:404
void VR_Grenade_Setup (int g_, int xBoom, float xFuse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Setup, 12);
	int t0;
	glm::vec3 v0;
	// g.vr_grenade = TRUE;
	Ent (g_).set (&qfields::vr_grenade, G->TRUE_);
	// g.vr_gren_boom = xBoom;
	Ent (g_).set (&qfields::vr_gren_boom, game::Fn (xBoom));
	// g.vr_gren_boom0 = xBoom;
	Ent (g_).set (&qfields::vr_gren_boom0, game::Fn (xBoom));
	// g.vr_gren_fuse = time + xFuse;
	Ent (g_).set (&qfields::vr_gren_fuse, G->time + xFuse);
	// vr_gren_fuse_last = max(vr_gren_fuse_last, g.vr_gren_fuse);
	G->vr_gren_fuse_last = qbi::max_(G->vr_gren_fuse_last, E(g_)->vr_gren_fuse);
	// if(xFuse > 0 && cvar_hget(cvarh_vr_grenade_countdown))
	t0 = QI(xFuse > 0.0f);
	if (t0)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_grenade_countdown);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// VR_Grenade_Light(g, TRUE); // (a launcher's or a monster's: its countdown as a hand grenade's)
		qc::VR_Grenade_Light(g_, G->TRUE_);
	}
	// g.vr_gren_made = time;
	Ent (g_).set (&qfields::vr_gren_made, G->time);
	// g.vr_gren_thrower = g.owner;
	Ent (g_).set (&qfields::vr_gren_thrower, E(g_)->owner);
	// setsize(g, drawnbounds(g, 0), drawnbounds(g, 1));
	QBUILTIN(qb::drawnbounds, g_, 0.0f);
	v0 = QV(OFS_RETURN);
	QBUILTIN(qb::drawnbounds, g_, 1.0f);
	QBUILTIN(qb::setsize, g_, v0, QV(OFS_RETURN));
	// g.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (g_).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// g.vr_gren_touch = g.touch;
	Ent (g_).set (&qfields::vr_gren_touch, E(g_)->touch);
	// g.touch = VR_Grenade_Touch;
	Ent (g_).set (&qfields::touch, G->VR_Grenade_Touch);
	// g.flags = g.flags | FL_FORCEGRABBABLE;
	Ent (g_).set (&qfields::flags, (float)((int)E(g_)->flags | (int)G->FL_FORCEGRABBABLE_));
	// g.handtouch = SUB_Null; // nothing to take: VR_Carry_Setup keeps it as carry_use
	Ent (g_).set (&qfields::handtouch, G->SUB_Null);
	// g.throwhit = QVR_THROWHIT_HIT;
	Ent (g_).set (&qfields::throwhit, G->TRUE_);
	// SetThrownWeaponDealDamage(g, FALSE);
	qc::SetThrownWeaponDealDamage(g_, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(g, FALSE);
	qc::SetThrownWeaponDisappearOnHit(g_, G->cVR_OffHand);
	// VR_Carry_Setup(g); // (a rigid body: vr_rigid)
	qc::VR_Carry_Setup(g_);
	// g.vr_spin = VRThrowSpinCapped(g.avelocity * 0.0174533); // Quake's tumble, in radians
	QSETV(OFS_RETURN, qc::VRThrowSpinCapped(E(g_)->avelocity * 0.0174532998f));
	Ent (g_).set (&qfields::vr_spin, QV(OFS_RETURN));
	// g.avelocity = '0 0 0';
	Ent (g_).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.vr_gren_lastvel = g.velocity;
	Ent (g_).set (&qfields::vr_gren_lastvel, E(g_)->velocity);
	// g.vr_gren_lastorg = g.origin;
	Ent (g_).set (&qfields::vr_gren_lastorg, E(g_)->origin);
	// g.think = VR_Grenade_Think;
	Ent (g_).set (&qfields::think, G->VR_Grenade_Think);
	// g.nextthink = time;
	Ent (g_).set (&qfields::nextthink, G->time);
	// setorigin(g, g.origin);
	QBUILTIN(qb::setorigin, g_, E(g_)->origin);
	// };
}

// vr_grenade.qc:440
void VR_Grenade_Make (int g_, int xBoom, float xFuse, float xPlayers)
{
	const FnFrame frame (fnum::VR_Grenade_Make, 2);
	bool t0;
	// if(VR_Grenade_On(xPlayers))
	t0 = qc::VR_Grenade_On(xPlayers) != 0.0f;
	if (t0)
	{
		// VR_Grenade_Setup(g, xBoom, xFuse);
		qc::VR_Grenade_Setup(g_, xBoom, xFuse);
	}
	// VR_GrenShot_Make(g); // (caught or not, a shot sets it off: vr_grenade_shoot)
	qc::VR_GrenShot_Make(g_);
	// VR_Proj_Mark(g); // (a projectile: it meets a knocked-down body and goes off on it, as on one standing: weapons.qc)
	qc::VR_Proj_Mark(g_);
	// };
}

// vr_grenade.qc:451
void VR_Grenade_Detach (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Detach, 3);
	int p;
	// entity p = g.carry_player;
	p = E(g_)->carry_player.ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// VR_Hand_ReleaseThing(p, g, "went off");
	qc::VR_Hand_ReleaseThing(p, g_, QSTR(54640, "went off"));
	// g.carry_player = world;
	Ent (g_).set (&qfields::carry_player, G->world);
	// g.carry_2h = FALSE;
	Ent (g_).set (&qfields::carry_2h, 0.0f);
	// };
}

// vr_grenade.qc:464
void VR_Grenade_Explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Explode, 3);
	int holder;
	// entity holder = self.carry_player;
	holder = E(G->self)->carry_player.ofs ();
	// if(holder != world)
	if (holder != G->world.ofs ())
	{
		// VR_Grenade_Detach(self);
		qc::VR_Grenade_Detach(G->self.ofs ());
		// if(self.vr_gren_thrower.flags & FL_MONSTER)
		if ((float)((int)E(E(G->self)->vr_gren_thrower)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// self.owner = self.vr_gren_thrower; // (the player's own attack would be halved and scaled by Self Damage)
			game::self ().set (&qfields::owner, E(G->self)->vr_gren_thrower);
			// self.vr_gren_boom = self.vr_gren_boom0; // (the thrower's own blast, even if it was returned once)
			game::self ().set (&qfields::vr_gren_boom, E(G->self)->vr_gren_boom0);
		}
		// dprint(sprintf("grenade: %s went off in %s's hand at %v\n", self.classname, holder.netname, self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54641, "grenade: %s went off in %s's hand at %v\n"), E(G->self)->classname.bits (), E(holder)->netname.bits (), E(G->self)->origin));
		// else
		// dprint(sprintf("grenade: %s goes off at %v (%s's)\n", self.classname, self.origin, self.owner.classname));
	}
	else
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54622, "grenade: %s goes off at %v (%s's)\n"), E(G->self)->classname.bits (), E(G->self)->origin, E(E(G->self)->owner)->classname.bits ()));
		// VR_Grenade_Spent(self);
	}
	qc::VR_Grenade_Spent(G->self.ofs ());
	// self.movetype = MOVETYPE_NONE; // (not falling out of the hand)
	game::self ().set (&qfields::movetype, 0.0f);
	// self.vr_gren_boom();
	QCALLD(E(G->self)->vr_gren_boom);
	// if(holder != world)
	if (holder != G->world.ofs ())
	{
		// dprint(sprintf("grenade: %s has %g health left\n", holder.netname, holder.health));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54642, "grenade: %s has %g health left\n"), E(holder)->netname.bits (), E(holder)->health));
	}
	// };
}

// vr_grenade.qc:491
void VR_Grenade_BounceSound (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_BounceSound, 3);
	const Ent self = game::self ();
	// if(time < self.vr_gren_bouncenext)
	if (G->time < self->vr_gren_bouncenext)
	{
		// return;
		return;
	}
	// self.vr_gren_bouncenext = time + 0.08;
	self.set (&qfields::vr_gren_bouncenext, G->time + 0.0799999982f);
	// sound(self, CHAN_VOICE, "weapons/bounce.wav", min(1, 0.25 + xSpeed / 400), ATTN_NORM);
	F(OFS_RETURN) = qbi::min_(1.0f, 0.25f + (xSpeed / 400.0f));
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54643, "weapons/bounce.wav"), F(OFS_RETURN), G->TRUE_);
	// self.vr_gren_bounces = self.vr_gren_bounces + 1;
	self.set (&qfields::vr_gren_bounces, self->vr_gren_bounces + 1.0f);
	// if(self.vr_gren_bounces == 1)
	if (self->vr_gren_bounces == 1.0f)
	{
		// dprint(sprintf("grenade: %s first bounces at %v, %.0f u/s\n", self.classname, self.origin, xSpeed));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54644, "grenade: %s first bounces at %v, %.0f u/s\n"), self->classname.bits (), self->origin, xSpeed));
	}
	// };
}

// vr_grenade.qc:509
float VR_Grenade_OnBody (int xWho)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_OnBody, 4);
	const Ent self = game::self ();
	float t1 = F(77505); // (read before written on a path: the VM's slot)
	float r, t0;
	glm::vec3 d, v0;
	// if(!(xWho.flags & FL_CLIENT) || !xWho.ishuman || !VRHandsTracked(xWho))
	t0 = !(float)((int)E(xWho)->flags & (int)G->FL_CLIENT_);
	if (!QI(t0))
	{
		t1 = !E(xWho)->ishuman;
	}
	if ((t0 || t1) || !(!(!(float)((int)E(xWho)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vector d = self.origin + (self.mins + self.maxs) * 0.5 - xWho.origin;
	v0 = self->origin + ((self->mins + self->maxs) * 0.5f);
	d = v0 - E(xWho)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// float r = max(1, cvar_hget(cvarh_vr_box3d_player_radius)) * 0.01 * VRMetersToUnits() + self.maxs_x + VR_GREN_BODY_MARGIN;
	t0 = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_box3d_player_radius)) * 0.00999999978f;
	t0 = t0 * qc::VRMetersToUnits();
	r = (t0 + self->maxs.x) + G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// return vlen(d) <= r;
	t0 = qbi::vlen(d) <= r;
	return t0;
}

// vr_grenade.qc:522
void VR_Grenade_Spent (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Spent, 22);
	int t0;
	// g.vr_gren_fuse = 0;
	Ent (g_).set (&qfields::vr_gren_fuse, 0.0f);
	// g.vr_gren_lit = FALSE;
	Ent (g_).set (&qfields::vr_gren_lit, 0.0f);
	// g.vr_gren_free = FALSE;
	Ent (g_).set (&qfields::vr_gren_free, 0.0f);
	// g.vr_rigid = 0;
	Ent (g_).set (&qfields::vr_rigid, 0.0f);
	// g.vr_spin = '0 0 0';
	Ent (g_).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.flags = g.flags - (g.flags & FL_FORCEGRABBABLE);
	t0 = QI(E(g_)->flags - (float)((int)E(g_)->flags & (int)G->FL_FORCEGRABBABLE_));
	Ent (g_).set (&qfields::flags, QF(t0));
	// g.handtouch = SUB_Null;
	Ent (g_).set (&qfields::handtouch, G->SUB_Null);
	// g.vr_wpntouch = SUB_Null;
	Ent (g_).set (&qfields::vr_wpntouch, G->SUB_Null);
	// VR_GrenShot_Spent(g);
	qc::VR_GrenShot_Spent(g_);
	// };
}

// vr_grenade.qc:537
void VR_Grenade_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Touch, 2);
	float fuse, oldFlags, t0, t1;
	// if(VR_OwnerSpared(other) || self.carry_player != world || !self.vr_gren_fuse || self.vr_gren_trap != world)
	t0 = qc::VR_OwnerSpared(G->other.ofs ());
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->self)->carry_player != G->world;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !E(G->self)->vr_gren_fuse;
	}
	if ((t0 || t1) || E(G->self)->vr_gren_trap != G->world)
	{
		// return;
		return;
	}
	// if(other.takedamage != DAMAGE_AIM)
	if (E(G->other)->takedamage != G->VR_ATT_DAGGER_)
	{
		// self.vr_gren_touch(); // (a bounce off a door, a lift, another prop: its sound)
		QCALLD(E(G->self)->vr_gren_touch);
		// return;
		return;
	}
	// if(!VR_Grenade_OnBody(other))
	t0 = qc::VR_Grenade_OnBody(G->other.ofs ());
	if (!QI(t0))
	{
		// return; // (in a VR player's box, but by the hands: to be caught)
		return;
	}
	// dprint(sprintf("grenade: %s hits %s at %v\n", self.classname, other.classname, self.origin));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54645, "grenade: %s hits %s at %v\n"), E(G->self)->classname.bits (), E(G->other)->classname.bits (), E(G->self)->origin));
	// float fuse = self.vr_gren_fuse;
	fuse = E(G->self)->vr_gren_fuse;
	// float oldFlags = self.flags;
	oldFlags = E(G->self)->flags;
	// VR_Grenade_Spent(self);
	qc::VR_Grenade_Spent(G->self.ofs ());
	// self.vr_gren_touch();
	QCALLD(E(G->self)->vr_gren_touch);
	// if(self.touch == VR_Grenade_Touch)
	if (E(G->self)->touch == G->VR_Grenade_Touch)
	{
		// self.vr_gren_fuse = fuse;
		game::self ().set (&qfields::vr_gren_fuse, fuse);
		// vr_gren_fuse_last = max(vr_gren_fuse_last, self.vr_gren_fuse);
		G->vr_gren_fuse_last = qbi::max_(G->vr_gren_fuse_last, E(G->self)->vr_gren_fuse);
		// self.vr_rigid = 1;
		game::self ().set (&qfields::vr_rigid, 1.0f);
		// self.flags = oldFlags;
		game::self ().set (&qfields::flags, oldFlags);
		// self.handtouch = VR_Carry_Handtouch;
		game::self ().set (&qfields::handtouch, G->VR_Carry_Handtouch);
		// self.vr_wpntouch = VR_Carry_Weapontouch;
		game::self ().set (&qfields::vr_wpntouch, G->VR_Carry_Weapontouch);
		// self.vr_shot_off = FALSE; // (shots meet it again: VR_GrenShot_Update at its tick)
		game::self ().set (&qfields::vr_shot_off, 0.0f);
	}
	// };
}

// vr_grenade.qc:571
void VR_Grenade_Caught ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Caught, 5);
	const Ent self = game::self ();
	float hand, left, newFuse, fuse;
	int t1 = I(79371); // (read before written on a path: the VM's slot)
	int p, t0;
	// entity p = self.carry_player;
	p = self->carry_player.ofs ();
	// float hand = cVR_MainHand;
	hand = G->TRUE_;
	// if(p.offhand_held == self && p.mainhand_held != self)
	t0 = QI(E(p)->offhand_held == G->self);
	if (t0)
	{
		t1 = QI(E(p)->mainhand_held != G->self);
	}
	if (QF(t0) && QF(t1))
	{
		// hand = cVR_OffHand;
		hand = G->cVR_OffHand;
	}
	// if(!VR_HandGrenade_Armed(self))
	t0 = QI(qc::VR_HandGrenade_Armed(G->self.ofs ()));
	if (!t0)
	{
		// dprint(sprintf("grenade: an unarmed hand grenade in hand %g\n", hand));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54646, "grenade: an unarmed hand grenade in hand %g\n"), hand));
		// return; // (no fuse to set: its pin, VR_HandGrenade_Arm)
		return;
	}
	// if(self.vr_gren_lit && self.vr_gren_free)
	t0 = QI(self->vr_gren_lit);
	if (QF(t0) && self->vr_gren_free)
	{
		// dprint(sprintf("grenade: caught lit in hand %g, the fuse %.2f s -> restarted\n", hand, self.vr_gren_fuse - time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54647, "grenade: caught lit in hand %g, the fuse %.2f s -> restarted..."), hand, self->vr_gren_fuse - G->time));
		// VR_Grenade_Relight(self);
		qc::VR_Grenade_Relight(G->self.ofs ());
		// return;
		return;
	}
	// float left = self.vr_gren_fuse - time;
	left = self->vr_gren_fuse - G->time;
	// float newFuse = !self.vr_gren_set || cvar_hget(cvarh_vr_grenade_fuse_regrab);
	t0 = QI(!self->vr_gren_set);
	if (!t0)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_grenade_fuse_regrab);
	}
	newFuse = QF(t0) || F(OFS_RETURN);
	// if(newFuse)
	if (newFuse != 0.0f)
	{
		// float fuse = min(5, max(1, cvar_hget(cvarh_vr_grenade_held_fuse)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_grenade_held_fuse);
		fuse = qbi::min_(5.0f, qbi::max_(1.0f, F(OFS_RETURN)));
		// self.vr_gren_fuse = max(self.vr_gren_fuse, time + fuse);
		F(OFS_RETURN) = qbi::max_(self->vr_gren_fuse, G->time + fuse);
		self.set (&qfields::vr_gren_fuse, F(OFS_RETURN));
		// vr_gren_fuse_last = max(vr_gren_fuse_last, self.vr_gren_fuse);
		G->vr_gren_fuse_last = qbi::max_(G->vr_gren_fuse_last, self->vr_gren_fuse);
		// self.vr_gren_set = TRUE;
		self.set (&qfields::vr_gren_set, G->TRUE_);
		// dprint(sprintf("grenade: caught in hand %g, the fuse %.2f s -> %.2f s\n", hand, left, self.vr_gren_fuse - time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54648, "grenade: caught in hand %g, the fuse %.2f s -> %.2f s\n"), hand, left, self->vr_gren_fuse - G->time));
		// else
		// dprint(sprintf("grenade: caught again in hand %g, the fuse left at %.2f s\n", hand, left));
	}
	else
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54649, "grenade: caught again in hand %g, the fuse left at %.2f s\n"), hand, left));
		// VR_Grenade_Light(self, newFuse);
	}
	qc::VR_Grenade_Light(G->self.ofs (), newFuse);
	// };
}

// vr_grenade.qc:609
float VR_Grenade_Is (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Is, 3);
	float t0, t1;
	// return e.vr_grenade || e.think == OgreGrenadeExplode || e.think == MultiGrenadeExplode;
	t0 = E(e)->vr_grenade;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(e)->think == G->OgreGrenadeExplode;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(e)->think == G->MultiGrenadeExplode;
	}
	return t0 || t1;
}

// vr_grenade.qc:620
void VR_Grenade_Return (int g_, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Return, 2);
	float t0;
	// if(!cvar_hget(cvarh_vr_grenade_return_full) || g.vr_gren_returned)
	t0 = !qbi::cvar_hget(G->cvarh_vr_grenade_return_full);
	if (t0 || E(g_)->vr_gren_returned)
	{
		// return;
		return;
	}
	// if(g.vr_grenade)
	if (E(g_)->vr_grenade != 0.0f)
	{
		// if(g.vr_gren_boom != OgreGrenadeExplode)
		if (E(g_)->vr_gren_boom != G->OgreGrenadeExplode)
		{
			// return;
			return;
		}
		// g.vr_gren_boom = GrenadeExplode;
		Ent (g_).set (&qfields::vr_gren_boom, G->GrenadeExplode);
		// g.vr_gren_touch = GrenadeTouch;
		Ent (g_).set (&qfields::vr_gren_touch, G->GrenadeTouch);
		// else if(g.think == OgreGrenadeExplode)
	}
	else if (E(g_)->think == G->OgreGrenadeExplode)
	{
		// g.think = GrenadeExplode; // (Quake's grenade, vr_grenade_catch 0: its fuse and touch)
		Ent (g_).set (&qfields::think, G->GrenadeExplode);
		// g.touch = GrenadeTouch;
		Ent (g_).set (&qfields::touch, G->GrenadeTouch);
		// else
		// return;
	}
	else
	{
		return;
		// g.vr_gren_returned = TRUE;
	}
	Ent (g_).set (&qfields::vr_gren_returned, G->TRUE_);
	// g.classname, xHow));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54650, "grenade: %s %s: goes off as your launcher's (120 damage, 160..."), E(g_)->classname.bits (), xHow));
	// };
}

// vr_grenade.qc:650
glm::vec3 VR_Grenade_PalmDir (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_PalmDir, 11);
	glm::vec3 oldForward, oldRight, oldUp, palm, ternary;
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// makevectors(VRGetEntHandRot(p, xHand));
	QBUILTIN(qb::makevectors, (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand)));
	// vector palm = xHand == cVR_MainHand ? v_right * -1 : v_right; // (cVR_MainHand: the right controller)
	if (xHand == G->TRUE_)
	{
		ternary = G->v_right * -1.0f;
	}
	else
	{
		ternary = G->v_right;
	}
	palm = ternary;
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// return palm;
	return palm;
}

// vr_grenade.qc:672
float VR_Grenade_HandCatches (float xHand, int b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_HandCatches, 3);
	const Ent self = game::self ();
	float t4 = F(79381); // (read before written on a path: the VM's slot)
	float t0;
	// if(!self.ishuman || self.health <= 0 || !VRHandsTracked(self))
	if ((!self->ishuman || self->health <= 0.0f) || !(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_FlatPlay(self) && time > self.vr_flatcatch_until)
	t0 = qc::VR_FlatPlay(G->self.ofs ());
	t4 = t0 != 0.0f;
	if (QI(t4))
	{
		t4 = G->time > self->vr_flatcatch_until;
	}
	if (t0 && t4)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Melee_Thing(self, xHand) != VR_MTHING_FIST || !VR_Hand_Free(self, xHand, 0))
	F(OFS_RETURN) = qc::VR_Melee_Thing(G->self.ofs (), xHand);
	if (F(OFS_RETURN) != G->cVR_OffHand || !qc::VR_Hand_Free(G->self.ofs (), xHand, 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_FlatThrow_Guides(self, xHand)) // (flat play: the free hand guiding the other's throw: flatthrow2)
	t0 = qc::VR_FlatThrow_Guides(G->self.ofs (), xHand) != 0.0f;
	if (QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(b.mh_pushing || (time <= self.vr_bashdef_until && (self.vr_bashdef_hand == xHand || self.vr_bashdef_hand < 0)))
	t0 = E(b)->mh_pushing;
	t4 = t0 != 0.0f;
	if (!QI(t4))
	{
		t4 = G->time <= self->vr_bashdef_until && (self->vr_bashdef_hand == xHand || self->vr_bashdef_hand < 0.0f);
	}
	if (t0 || t4)
	{
		// return FALSE;
		return 0.0f;
	}
	// return vlen(b.mh_vfar) < VR_Deflect_Need(b);
	t0 = qbi::vlen(E(b)->mh_vfar);
	t0 = t0 < qc::VR_Deflect_Need(b);
	return t0;
}

// vr_grenade.qc:699
void VR_Grenade_Take (int p, float xHand, int g_, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Take, 2);
	// vlen(g.velocity)));
	F(OFS_RETURN) = qbi::vlen(E(g_)->velocity);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54651, "grenade: %s caught in flight by hand %g (%s), at %.0f u/s\n"), E(g_)->classname.bits (), xHand, xHow, F(OFS_RETURN)));
	// g.vr_gren_trap = world;
	Ent (g_).set (&qfields::vr_gren_trap, G->world);
	// VR_Carry_Start(p, xHand, g);
	qc::VR_Carry_Start(p, xHand, g_);
	// };
}

// vr_grenade.qc:708
void VR_Grenade_TrapHold (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_TrapHold, 12);
	float h;
	int p;
	glm::vec3 at, v4, v6, v7;
	// entity p = g.vr_gren_trap;
	p = E(g_)->vr_gren_trap.ofs ();
	// float h = g.vr_gren_trap_hand;
	h = E(g_)->vr_gren_trap_hand;
	// vector at = VRGetEntHandPos(p, h) + VR_Grenade_PalmDir(p, h) * (VR_GREN_PALM + g.maxs_x);
	v4 = (E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand));
	QSETV(OFS_RETURN, qc::VR_Grenade_PalmDir(p, h));
	at = v4 + (QV(OFS_RETURN) * (G->VR_MELEE_GUN_LAND_ + E(g_)->maxs.x));
	// setorigin(g, at - (g.mins + g.maxs) * 0.5);
	QBUILTIN(qb::setorigin, g_, at - ((E(g_)->mins + E(g_)->maxs) * 0.5f));
	// g.velocity = VRGetEntHandVel(p, h) * VRMetersToUnits();
	v6 = (E(p)->handvel * float(h != G->cVR_OffHand)) + (E(p)->offhandvel * float(h == G->cVR_OffHand));
	v7 = v6 * qc::VRMetersToUnits();
	Ent (g_).set (&qfields::velocity, v7);
	// };
}

// vr_grenade.qc:720
float VR_Grenade_Trap (float xHand, int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Trap, 2);
	float window, t0, t1;
	glm::vec3 palm;
	// float window = min(1, max(0, cvar_hget(cvarh_vr_grenade_catch_window)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_grenade_catch_window);
	window = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
	// if(window <= 0)
	if (window <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector palm = VR_Grenade_PalmDir(self, xHand);
	palm = qc::VR_Grenade_PalmDir(G->self.ofs (), xHand);
	// if(palm * normalize(g.velocity * -1) < VR_GREN_PALM_FACING)
	t0 = qdot(palm, qbi::normalize(E(g_)->velocity * -1.0f));
	if (t0 < G->VR_CARRY_GRIP_WINDOW_)
	{
		// return FALSE; // (the edge or back of the hand: it flies on)
		return 0.0f;
	}
	// g.classname, xHand, vlen(g.velocity), palm * normalize(g.velocity * -1), window));
	t0 = qbi::vlen(E(g_)->velocity);
	t1 = qdot(palm, qbi::normalize(E(g_)->velocity * -1.0f));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54652, "grenade: %s stopped by the open palm of hand %g at %.0f u/s ..."), E(g_)->classname.bits (), xHand, t0, t1, window));
	// g.vr_gren_trap = self;
	Ent (g_).set (&qfields::vr_gren_trap, G->self);
	// g.vr_gren_trap_hand = xHand;
	Ent (g_).set (&qfields::vr_gren_trap_hand, xHand);
	// g.vr_gren_trap_time = time;
	Ent (g_).set (&qfields::vr_gren_trap_time, G->time);
	// g.vr_gren_trap_until = time + window;
	Ent (g_).set (&qfields::vr_gren_trap_until, G->time + window);
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// g.flags = g.flags - (g.flags & FL_ONGROUND);
	t0 = E(g_)->flags - (float)((int)E(g_)->flags & (int)G->FL_ONGROUND_);
	Ent (g_).set (&qfields::flags, t0);
	// VR_Grenade_TrapHold(g);
	qc::VR_Grenade_TrapHold(g_);
	// sound(g, CHAN_VOICE, "weapons/bounce.wav", 0.35, ATTN_NORM); // (a soft slap into the palm)
	qc::sound(g_, G->VR_ATT_DAGGER_, QSTR(54643, "weapons/bounce.wav"), 0.349999994f, G->TRUE_);
	// VR_Haptic_GrenadeTrap(xHand);
	qc::VR_Haptic_GrenadeTrap(xHand);
	// return TRUE;
	return G->TRUE_;
}

// vr_grenade.qc:748
float VR_Grenade_TrapTick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_TrapTick, 5);
	const Ent self = game::self ();
	float t1 = F(79383); // (read before written on a path: the VM's slot)
	float t13 = F(79413); // (read before written on a path: the VM's slot)
	float h, lost, t0;
	int p;
	glm::vec3 v3, v4;
	// entity p = self.vr_gren_trap;
	p = self->vr_gren_trap.ofs ();
	// float h = self.vr_gren_trap_hand;
	h = self->vr_gren_trap_hand;
	// float lost = p.health <= 0 || !VRIsHandEmpty(p, h);
	t0 = E(p)->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = !qc::VRIsHandEmpty(p, h);
	}
	lost = t0 || t1;
	// if(!lost && VR_HandGrabUtil_IsHandGrabbing(p, h))
	t0 = !lost;
	if (QI(t0))
	{
		t1 = E(p)->vrbits0;
		t13 = ((!(!(float)((int)t1 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
	}
	if (t0 && t13)
	{
		// VR_Grenade_Take(p, h, self, sprintf("the palm's grip, %.2f s after it met it", time - self.vr_gren_trap_time));
		QBUILTIN(qb::sprintf, QSTR(54653, "the palm's grip, %.2f s after it met it"), G->time - self->vr_gren_trap_time);
		qc::VR_Grenade_Take(p, h, G->self.ofs (), QI(F(OFS_RETURN)));
		// return FALSE;
		return 0.0f;
	}
	// if(!lost && time <= self.vr_gren_trap_until)
	if (!lost && G->time <= self->vr_gren_trap_until)
	{
		// VR_Grenade_TrapHold(self);
		qc::VR_Grenade_TrapHold(G->self.ofs ());
		// return TRUE;
		return G->TRUE_;
	}
	// self.vr_gren_trap = world;
	self.set (&qfields::vr_gren_trap, G->world);
	// VR_Carry_Loose(self); // (a rigid body again: movetype, solid, vr_rigid)
	qc::VR_Carry_Loose(G->self.ofs ());
	// self.velocity = VRGetEntHandVel(p, h) * VRMetersToUnits();
	v3 = (E(p)->handvel * float(h != G->cVR_OffHand)) + (E(p)->offhandvel * float(h == G->cVR_OffHand));
	v4 = v3 * qc::VRMetersToUnits();
	self.set (&qfields::velocity, v4);
	// time - self.vr_gren_trap_time));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54654, "grenade: %s drops from the open hand %g (no grip in %.2f s)\n"), self->classname.bits (), h, G->time - self->vr_gren_trap_time));
	// return FALSE;
	return 0.0f;
}

// vr_grenade.qc:774
float VR_Grenade_Meet (float xHand, int g_, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Meet, 15);
	const Ent self = game::self ();
	// if(VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	if ((((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))) != 0.0f)
	{
		// VR_Grenade_Take(self, xHand, g, xHow);
		qc::VR_Grenade_Take(G->self.ofs (), xHand, g_, xHow);
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Grenade_Trap(xHand, g);
	return qc::VR_Grenade_Trap(xHand, g_);
}

// vr_grenade.qc:785
float VR_Grenade_InFlight (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_InFlight, 5);
	float t0, t1;
	// return g.vr_grenade && g.vr_gren_fuse && g.carry_player == world && vlen(g.velocity) >= VR_GREN_FLYING;
	t0 = E(g_)->vr_grenade;
	t1 = E(g_)->vr_gren_fuse;
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(g_)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qbi::vlen(E(g_)->velocity) >= G->MIN_CHARMER_DISTANCE_;
	}
	return t0 && t1;
}

// vr_grenade.qc:791
float VR_Grenade_Catchable (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Catchable, 3);
	float t0, t1;
	// return g.vr_grenade && g.vr_gren_fuse > time && g.carry_player == world && g.vr_gren_trap == world &&
	t0 = E(g_)->vr_grenade;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(g_)->vr_gren_fuse > G->time;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(g_)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(g_)->vr_gren_trap == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// time - g.vr_gren_made >= VR_GREN_CATCH_AGE && vlen(g.velocity) >= VR_GREN_FLYING;
		t1 = (G->time - E(g_)->vr_gren_made) >= G->VR_CARRY_GRIP_WINDOW_;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qbi::vlen(E(g_)->velocity) >= G->MIN_CHARMER_DISTANCE_;
	}
	return t0 && t1;
}

// vr_grenade.qc:800
void VR_Grenade_CatchCheck (float xHand, int b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_CatchCheck, 2);
	const Ent self = game::self ();
	float t1 = F(77512); // (read before written on a path: the VM's slot)
	float reach, dt, d;
	int g_;
	glm::vec3 palm, mid, v4;
	// if(time >= vr_gren_fuse_last) // (no fuse burning anywhere: nothing to catch)
	if (G->time >= G->vr_gren_fuse_last)
	{
		// return;
		return;
	}
	// if(!VR_Grenade_On(FALSE) || !VR_Grenade_HandCatches(xHand, b))
	if (!qc::VR_Grenade_On(G->cVR_OffHand) || !qc::VR_Grenade_HandCatches(xHand, b))
	{
		// return;
		return;
	}
	// vector palm = VRGetHandPos(xHand) + VR_Grenade_PalmDir(self, xHand) * VR_GREN_PALM;
	v4 = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	QSETV(OFS_RETURN, qc::VR_Grenade_PalmDir(G->self.ofs (), xHand));
	palm = v4 + (QV(OFS_RETURN) * G->VR_MELEE_GUN_LAND_);
	// float reach = max(0, cvar_hget(cvarh_vr_grenade_catch_radius)) * 0.01 * VRMetersToUnits();
	t1 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_grenade_catch_radius)) * 0.00999999978f;
	reach = t1 * qc::VRMetersToUnits();
	// float dt = max(frametime, 0.011);
	dt = qbi::max_(G->frametime, 0.0109999999f);
	// for(entity g = findradius(palm, 160); g; g = g.chain)
	g_ = QBUILTINI(qb::findradius, palm, 160.0f);
	for (;;)
	{
		frame.loop (1);
		if (!g_) break;
		// if(!VR_Grenade_Catchable(g))
		t1 = qc::VR_Grenade_Catchable(g_);
		if (!QI(t1))
		{
			// continue;
			// vector mid = g.origin + (g.mins + g.maxs) * 0.5;
		}
		else
		{
			mid = E(g_)->origin + ((E(g_)->mins + E(g_)->maxs) * 0.5f);
			// float d = VR_SegmentDistance(mid - g.velocity * dt, mid + g.velocity * (dt * 0.5), palm, palm);
			d = qc::VR_SegmentDistanceEps(mid - (E(g_)->velocity * dt), mid + (E(g_)->velocity * (dt * 0.5f)), palm, palm, 9.99999975e-05f, 9.99999975e-05f);
			// if(d <= reach + g.maxs_x)
			if (d <= (reach + E(g_)->maxs.x))
			{
				// if(VR_Grenade_Meet(xHand, g, sprintf("the palm's reach, %.1f units off", d)))
				QBUILTIN(qb::sprintf, QSTR(54655, "the palm's reach, %.1f units off"), d);
				t1 = qc::VR_Grenade_Meet(xHand, g_, QI(F(OFS_RETURN))) != 0.0f;
				if (QI(t1))
				{
					// return;
					return;
				}
				// }
			}
		}
		g_ = E(g_)->chain.ofs ();
	}
	// };
}

// vr_grenade.qc:834
float VR_Grenade_HandTouch (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_HandTouch, 3);
	float t1 = F(79403); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I(79404); // (read before written on a path: the VM's slot)
	int g_;
	// if(!self.vr_grenade || !self.vr_gren_fuse || (vlen(self.velocity) < VR_GREN_FLYING && self.vr_gren_trap == world))
	t0 = !E(G->self)->vr_grenade;
	if (!QI(t0))
	{
		t1 = !E(G->self)->vr_gren_fuse;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = qbi::vlen(E(G->self)->velocity) < G->MIN_CHARMER_DISTANCE_;
		if (QI(t1))
		{
			t2 = QI(E(G->self)->vr_gren_trap == G->world);
		}
		t1 = t1 && QF(t2);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Grenade_Catchable(self))
	t0 = qc::VR_Grenade_Catchable(G->self.ofs ());
	if (!QI(t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// entity g = self;
	g_ = G->self.ofs ();
	// self = xPlayer;
	G->self = Ent (xPlayer);
	// if(VR_Grenade_HandCatches(xHand, VR_Blow(xHand)))
	I(OFS_RETURN) = qc::VR_Blow(xHand);
	t0 = qc::VR_Grenade_HandCatches(xHand, QI(F(OFS_RETURN))) != 0.0f;
	if (QI(t0))
	{
		// VR_Grenade_Meet(xHand, g, "touched");
		qc::VR_Grenade_Meet(xHand, g_, QSTR(54656, "touched"));
	}
	// self = g;
	G->self = Ent (g_);
	// return TRUE;
	return G->TRUE_;
}

// vr_grenade.qc:855
void VR_Grenade_Released (int xBox, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Released, 2);
	float t0;
	// if(!xBox.vr_grenade)
	if (!QI(E(xBox)->vr_grenade))
	{
		// return;
		return;
	}
	// if(!VR_HandGrenade_Armed(xBox))
	t0 = qc::VR_HandGrenade_Armed(xBox);
	if (!QI(t0))
	{
		// if(cvar_hget(cvarh_vr_handgrenade_arm) == 1)
		t0 = qbi::cvar_hget(G->cvarh_vr_handgrenade_arm) == 1.0f;
		if (QI(t0))
		{
			// VR_HandGrenade_Arm(xBox, xHand, "the lever flies off as it leaves the hand");
			qc::VR_HandGrenade_Arm(xBox, xHand, QSTR(54657, "the lever flies off as it leaves the hand"));
			// else
			// dprint("grenade: a hand grenade let go of unarmed: a dud (take it again to arm it, or put it in the pouch)\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(54658, "grenade: a hand grenade let go of unarmed: a dud (take it ag..."));
			// xBox.owner = self;
		}
	}
	Ent (xBox).set (&qfields::owner, G->self);
	// xBox.vr_gren_made = time; // (not caught again by the hand it leaves)
	Ent (xBox).set (&qfields::vr_gren_made, G->time);
	// xBox.vr_shot_ownfrom = time + VR_GRENSHOT_OWN_GRACE; // (nor shot by you as it leaves the hand)
	Ent (xBox).set (&qfields::vr_shot_ownfrom, G->time + G->VR_PARRY_ROCK_);
	// SetThrownWeaponDealDamage(xBox, FALSE); // (it hurts by going off, not as a thrown box)
	qc::SetThrownWeaponDealDamage(xBox, G->cVR_OffHand);
	// if(VR_HandGrenade_Armed(xBox))
	t0 = qc::VR_HandGrenade_Armed(xBox) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("grenade: let go of at %v (%.0f u/s), %.2f s left\n", xBox.velocity, vlen(xBox.velocity),
		F(OFS_RETURN) = qbi::vlen(E(xBox)->velocity);
		// xBox.vr_gren_fuse - time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54659, "grenade: let go of at %v (%.0f u/s), %.2f s left\n"), E(xBox)->velocity, F(OFS_RETURN), E(xBox)->vr_gren_fuse - G->time));
		// else
		// dprint(sprintf("grenade: let go of at %v (%.0f u/s), unarmed\n", xBox.velocity, vlen(xBox.velocity)));
	}
	else
	{
		F(OFS_RETURN) = qbi::vlen(E(xBox)->velocity);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54660, "grenade: let go of at %v (%.0f u/s), unarmed\n"), E(xBox)->velocity, F(OFS_RETURN)));
		// if(vlen(xBox.velocity) >= VR_GREN_FLYING)
	}
	if (qbi::vlen(E(xBox)->velocity) >= G->MIN_CHARMER_DISTANCE_)
	{
		// VR_Grenade_Return(xBox, "thrown back"); // (thrown; dropped, it keeps its thrower's blast)
		qc::VR_Grenade_Return(xBox, QSTR(54661, "thrown back"));
	}
	// if(xBox.vr_hgren_prox && xBox.vr_hgren_armed)
	t0 = E(xBox)->vr_hgren_prox;
	if (t0 && E(xBox)->vr_hgren_armed)
	{
		// VR_HandGrenade_Mine(xBox, self);
		qc::VR_HandGrenade_Mine(xBox, G->self.ofs ());
	}
	// };
}

// vr_grenade.qc:896
void VR_Grenade_Cue (float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Cue, 3);
	float left, full, gap, t0, t1;
	int p, oldSelf;
	// if(self.vr_gren_set && time >= self.vr_gren_sparknext) // (sparks once a hand set its fuse: not a launcher's in flight)
	t0 = E(G->self)->vr_gren_set;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = G->time >= E(G->self)->vr_gren_sparknext;
	}
	if (t0 && t1)
	{
		// self.vr_gren_sparknext = time + 0.06;
		game::self ().set (&qfields::vr_gren_sparknext, G->time + 0.0599999987f);
		// VR_Grenade_Sparks(self, 2, 60);
		qc::VR_Grenade_Sparks(G->self.ofs (), 2.0f, 60.0f);
	}
	// if(time < self.vr_gren_ticknext)
	if (G->time < E(G->self)->vr_gren_ticknext)
	{
		// return;
		return;
	}
	// float left = self.vr_gren_fuse - time;
	left = E(G->self)->vr_gren_fuse - G->time;
	// float full = max(0.1, self.vr_gren_full); // (its fuse when lit: the ticks quicken over it, whatever its length)
	full = qbi::max_(0.100000001f, E(G->self)->vr_gren_full);
	// vr_gren_ticks++;
	G->vr_gren_ticks = G->vr_gren_ticks + 1.0f;
	// float gap = VR_GREN_TICK_FAST + (VR_GREN_TICK_SLOW - VR_GREN_TICK_FAST) * min(1, max(0, left / full));
	t0 = 0.420000017f * qbi::min_(1.0f, qbi::max_(0.0f, left / full));
	gap = G->VR_BASH_GAP_ + t0;
	// self.vr_gren_ticknext = time + gap;
	game::self ().set (&qfields::vr_gren_ticknext, G->time + gap);
	// sound(self, CHAN_AUTO, "vr/grenade_tick.wav", 0.8, ATTN_NORM);
	qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(54663, "vr/grenade_tick.wav"), 0.800000012f, G->TRUE_);
	// if(xHeld && self.carry_player.ishuman)
	t0 = xHeld != 0.0f;
	if (QI(t0))
	{
		t0 = E(E(G->self)->carry_player)->ishuman;
	}
	if (xHeld && t0)
	{
		// entity p = self.carry_player;
		p = E(G->self)->carry_player.ofs ();
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// if(p.mainhand_held == oldSelf)
		if (E(p)->mainhand_held.ofs () == oldSelf)
		{
			// VR_Haptic_GrenadeTick(cVR_MainHand);
			qc::VR_Haptic_GrenadeTick(G->TRUE_);
		}
		// if(p.offhand_held == oldSelf)
		if (E(p)->offhand_held.ofs () == oldSelf)
		{
			// VR_Haptic_GrenadeTick(cVR_OffHand);
			qc::VR_Haptic_GrenadeTick(G->cVR_OffHand);
		}
		// self = oldSelf;
		G->self = Ent (oldSelf);
	}
	// };
}

// vr_grenade.qc:931
void VR_Grenade_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grenade_Think, 6);
	float t2 = F(79403); // (read before written on a path: the VM's slot)
	float held, wasHeld, moved;
	int t0;
	glm::vec3 dv;
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// float held = self.carry_player != world;
	held = E(G->self)->carry_player != G->world;
	// if(held && !self.vr_gren_held)
	t0 = QI(held != 0.0f);
	if (t0)
	{
		t0 = QI(!E(G->self)->vr_gren_held);
	}
	if (held && QF(t0))
	{
		// VR_Grenade_Caught();
		qc::VR_Grenade_Caught();
	}
	// float wasHeld = self.vr_gren_held;
	wasHeld = E(G->self)->vr_gren_held;
	// self.vr_gren_held = held;
	game::self ().set (&qfields::vr_gren_held, held);
	// VR_GrenShot_Update(self); // (not in a hand or a palm)
	qc::VR_GrenShot_Update(G->self.ofs ());
	// if(time >= self.vr_gren_fuse && VR_HandGrenade_Armed(self) && (self.vr_gren_fuse > 0 || !self.vr_hgren_prox))
	t0 = QI(G->time >= E(G->self)->vr_gren_fuse);
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_HandGrenade_Armed(G->self.ofs ());
	}
	t0 = QI(QF(t0) && F(OFS_RETURN));
	if (t0)
	{
		t2 = E(G->self)->vr_gren_fuse > 0.0f || !E(G->self)->vr_hgren_prox;
	}
	if (QF(t0) && t2)
	{
		// VR_Grenade_Explode();
		qc::VR_Grenade_Explode();
		// return;
		return;
	}
	// if(self.vr_gren_trap != world && VR_Grenade_TrapTick())
	t0 = QI(E(G->self)->vr_gren_trap != G->world);
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_Grenade_TrapTick();
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// self.vr_gren_lastvel = self.velocity;
		game::self ().set (&qfields::vr_gren_lastvel, E(G->self)->velocity);
		// self.vr_gren_lastorg = self.origin;
		game::self ().set (&qfields::vr_gren_lastorg, E(G->self)->origin);
		// return; // (in an open palm)
		return;
	}
	// if(self.vr_gren_lit)
	if (E(G->self)->vr_gren_lit != 0.0f)
	{
		// if(!held)
		if (!QI(held))
		{
			// self.vr_gren_free = TRUE;
			game::self ().set (&qfields::vr_gren_free, G->TRUE_);
		}
		// VR_Grenade_Cue(held);
		qc::VR_Grenade_Cue(held);
	}
	// float moved = vlen(self.origin - self.vr_gren_lastorg);
	moved = qbi::vlen(E(G->self)->origin - E(G->self)->vr_gren_lastorg);
	// if(!held && !wasHeld && frametime > 0 && time - self.vr_deflect_time > 0.05 &&
	t0 = QI((!held) && (!wasHeld));
	t2 = G->frametime > 0.0f;
	t0 = QI(QF(t0) && t2);
	if (t0)
	{
		t2 = (G->time - E(G->self)->vr_deflect_time) > 0.0500000007f;
	}
	t0 = QI(QF(t0) && t2);
	if (t0)
	{
		// moved < vlen(self.vr_gren_lastvel) * frametime * 2 + 16)
		t2 = moved < (((qbi::vlen(E(G->self)->vr_gren_lastvel) * G->frametime) * 2.0f) + 16.0f);
	}
	if (QF(t0) && t2)
	{
		// vector dv = self.velocity - self.vr_gren_lastvel;
		dv = E(G->self)->velocity - E(G->self)->vr_gren_lastvel;
		// dv_z = dv_z + VR_Deflect_Gravity(self) * frametime;
		F(OFS_RETURN) = qc::VR_Deflect_Gravity(G->self.ofs ());
		dv.z = dv.z + (F(OFS_RETURN) * G->frametime);
		// if(vlen(dv) > VR_GREN_BOUNCE && dv * self.vr_gren_lastvel < 0 && substring(self.model, 0, 15) != "progs/vr_round_")
		t0 = QI(qbi::vlen(dv) > G->VR_GREN_BOUNCE_);
		if (t0)
		{
			t2 = qdot(dv, E(G->self)->vr_gren_lastvel) < 0.0f;
		}
		t0 = QI(QF(t0) && t2);
		if (t0)
		{
			t2 = QCPP_SNE(QBUILTINI(qb::substring, E(G->self)->model.bits (), 0.0f, 15.0f), QSTR(54664, "progs/vr_round_"));
		}
		if (QF(t0) && t2)
		{
			// VR_Grenade_BounceSound(vlen(dv));
			qc::VR_Grenade_BounceSound(qbi::vlen(dv));
		}
		// self.vr_gren_lastvel = self.velocity;
	}
	game::self ().set (&qfields::vr_gren_lastvel, E(G->self)->velocity);
	// self.vr_gren_lastorg = self.origin;
	game::self ().set (&qfields::vr_gren_lastorg, E(G->self)->origin);
	// };
}

// vr_grenade.qc:997
float VR_HandGrenade_Ammo (int p, int g_)
{
	const FnFrame frame (fnum::VR_HandGrenade_Ammo, 3);
	float ternary;
	// return g.vr_hgren_multi ? p.ammo_multi_rockets : p.ammo_rockets;
	if (E(g_)->vr_hgren_multi != 0.0f)
	{
		ternary = E(p)->ammo_multi_rockets;
		return ternary;
	}
	ternary = E(p)->ammo_rockets;
	return ternary;
}

// vr_grenade.qc:1003
float VR_HandGrenade_MaxAmmo (int p, int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_MaxAmmo, 3);
	float ternary;
	// return VR_MaxAmmo(p, g.vr_hgren_multi ? AID_MULTI_ROCKETS : AID_ROCKETS);
	if (E(g_)->vr_hgren_multi != 0.0f)
	{
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	else
	{
		ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	return qc::VR_MaxAmmo(p, ternary);
}

// vr_grenade.qc:1009
void VR_HandGrenade_AmmoBack (int p, int g_)
{
	const FnFrame frame (fnum::VR_HandGrenade_AmmoBack, 3);
	// if(g.vr_hgren_multi)
	if (E(g_)->vr_hgren_multi != 0.0f)
	{
		// p.ammo_multi_rockets = p.ammo_multi_rockets + 1;
		Ent (p).set (&qfields::ammo_multi_rockets, E(p)->ammo_multi_rockets + 1.0f);
		// };
		return;
	}
	// p.ammo_rockets = p.ammo_rockets + 1;
	Ent (p).set (&qfields::ammo_rockets, E(p)->ammo_rockets + 1.0f);
	// };
}

// vr_grenade.qc:1022
float VR_HandGrenade_WantsMulti (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_WantsMulti, 2);
	float ternary;
	// return VRHasBit(p.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY);
	if (xHand == G->TRUE_)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_SECONDARY_;
	}
	else
	{
		ternary = G->QVR_VRBITS0_OFFHAND_SECONDARY_;
	}
	return !(!(float)((int)E(p)->vrbits0 & (int)ternary));
}

// vr_grenade.qc:1028
float VR_HandGrenade_Armed (int g_)
{
	const FnFrame frame (fnum::VR_HandGrenade_Armed, 5);
	// return !g.vr_hgren || g.vr_hgren_armed;
	return (!E(g_)->vr_hgren) || E(g_)->vr_hgren_armed;
}

// vr_grenade.qc:1034
float VR_HandGrenade_Unarmed (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Unarmed, 3);
	float t0, t1;
	// return g.vr_hgren && !g.vr_hgren_armed;
	t0 = E(g_)->vr_hgren;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(g_)->vr_hgren_armed;
	}
	return t0 && t1;
}

// vr_grenade.qc:1040
float VR_HandGrenade_AtPouch (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_AtPouch, 2);
	float ternary, t0;
	// if(!cvar_hget(cvarh_vr_handgrenade))
	t0 = qbi::cvar_hget(G->cvarh_vr_handgrenade);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_HAND_FIELD(p, xHand, mainhand_hotspot, offhand_hotspot) == QVR_HS_GRENADE_POUCH;
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->mainhand_hotspot;
	}
	else
	{
		ternary = E(p)->offhand_hotspot;
	}
	return ternary == G->IID_WETSUIT_;
}

// vr_grenade.qc:1050
void VR_HandGrenade_Haptic (int p, float xHand, float xDuration, float xFrequency, float xAmplitude)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Haptic, 2);
	int oldSelf;
	// if(!p.ishuman)
	if (!QI(E(p)->ishuman))
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// haptic(xHand, 0.0, xDuration, xFrequency, xAmplitude);
	QBUILTIN(qb::haptic, xHand, 0.0f, xDuration, xFrequency, xAmplitude);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_grenade.qc:1063
void VR_HandGrenade_AmmoChanged (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_AmmoChanged, 3);
	int oldSelf;
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_grenade.qc:1074
int VR_HandGrenade_Model (float xProx, float xMulti)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Model, 2);
	int ternary, ternary_77502;
	// return xProx ? VR_RELOAD_PROX : (xMulti ? VR_RELOAD_MULTI : VR_RELOAD_GRENADE);
	if (xProx != 0.0f)
	{
		ternary = G->VR_RELOAD_PROX_;
		return ternary;
	}
	if (xMulti != 0.0f)
	{
		ternary_77502 = G->VR_RELOAD_MULTI_;
	}
	else
	{
		ternary_77502 = G->VR_RELOAD_GRENADE_;
	}
	ternary = ternary_77502;
	return ternary;
}

// vr_grenade.qc:1081
void VR_HandGrenade_Look (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Look, 3);
	float ternary;
	// g.skin = g.vr_hgren_armed ? 0 : VR_HGREN_SKIN_UNARMED;
	if (E(g_)->vr_hgren_armed != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = G->TRUE_;
	}
	Ent (g_).set (&qfields::skin, ternary);
	// };
}

// vr_grenade.qc:1088
void VR_HandGrenade_GoLive (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_GoLive, 3);
	int ternary, ternary_77501;
	// g.classname = g.vr_hgren_prox ? "proximity_grenade" : (g.vr_hgren_multi ? "MultiGrenade" : "grenade");
	if (E(g_)->vr_hgren_prox != 0.0f)
	{
		ternary = QSTR(54665, "proximity_grenade");
	}
	else
	{
		if (E(g_)->vr_hgren_multi != 0.0f)
		{
			ternary_77501 = QSTR(54666, "MultiGrenade");
		}
		else
		{
			ternary_77501 = QSTR(53559, "grenade");
		}
		ternary = ternary_77501;
	}
	Ent (g_).set (&qfields::classname, game::Str (ternary));
	// g.vr_ammo_pass = 0; // (no longer passing through a gun to its muzzle: VR_Reload_LooseFrame)
	Ent (g_).set (&qfields::vr_ammo_pass, 0.0f);
	// VR_HandGrenade_Look(g);
	qc::VR_HandGrenade_Look(g_);
	// VR_Hand_Rekind(g); // (held: the hand's kind a grenade's now, no longer a round's: vr_carry.qc)
	qc::VR_Hand_Rekind(g_);
	// };
}

// vr_grenade.qc:1100
void VR_HandGrenade_Arm (int g_, float xHand, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Arm, 1);
	float fuse;
	int t0;
	// float fuse = VR_Grenade_Fuse(); // (the launcher's and the ogre's: from the pin, or the release, to the blast)
	fuse = qc::VR_Grenade_Fuse();
	// g.vr_hgren_armed = TRUE;
	Ent (g_).set (&qfields::vr_hgren_armed, G->TRUE_);
	// VR_HandGrenade_GoLive(g); // the live grenade's look: its lit band, and its smoke trail
	qc::VR_HandGrenade_GoLive(g_);
	// if(cvar_hget(cvarh_vr_handgrenade_arm) != 1)
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_handgrenade_arm) != 1.0f);
	if (t0)
	{
		// sound(g, CHAN_AUTO, "vr/grenade_pin.wav", 1, ATTN_NORM);
		qc::sound(g_, G->cVR_OffHand, QSTR(54639, "vr/grenade_pin.wav"), 1.0f, G->TRUE_);
	}
	// particle2(g.origin + '0 0 2', '0 0 90', QVR_PARTICLE_PRESET_SPARKS, 6);
	QBUILTIN(qb::particle2, E(g_)->origin + glm::vec3(0.0f, 0.0f, 2.0f), glm::vec3(0.0f, 0.0f, 90.0f), G->AID_LAVA_NAILS_, 6.0f);
	// if(g.carry_player != world)
	if (E(g_)->carry_player != G->world)
	{
		// VR_HandGrenade_Haptic(g.carry_player, xHand, 0.08, 180, 0.7);
		qc::VR_HandGrenade_Haptic(QI(E(g_)->carry_player.bits ()), xHand, 0.0799999982f, 180.0f, 0.699999988f);
	}
	// if(g.vr_hgren_prox)
	if (E(g_)->vr_hgren_prox != 0.0f)
	{
		// g.vr_gren_fuse = 0; // (no fuse: VR_Grenade_Think)
		Ent (g_).set (&qfields::vr_gren_fuse, 0.0f);
		// dprint(sprintf("grenade: proximity grenade armed (%s): a mine once let go of\n", xHow));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54670, "grenade: proximity grenade armed (%s): a mine once let go of..."), xHow));
		// return;
		return;
	}
	// g.vr_gren_fuse = time + fuse;
	Ent (g_).set (&qfields::vr_gren_fuse, G->time + fuse);
	// vr_gren_fuse_last = max(vr_gren_fuse_last, g.vr_gren_fuse);
	G->vr_gren_fuse_last = qbi::max_(G->vr_gren_fuse_last, E(g_)->vr_gren_fuse);
	// g.vr_gren_set = TRUE; // (the pin set it: a catch doesn't, unless Fuse Resets Every Catch)
	Ent (g_).set (&qfields::vr_gren_set, G->TRUE_);
	// VR_Grenade_Light(g, TRUE);
	qc::VR_Grenade_Light(g_, G->TRUE_);
	// dprint(sprintf("grenade: hand grenade armed (%s): goes off in %.2f s\n", xHow, fuse));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54671, "grenade: hand grenade armed (%s): goes off in %.2f s\n"), xHow, fuse));
	// };
}

// vr_grenade.qc:1135
int VR_HandGrenade_Make (int p, float xFront, float xAid, glm::vec3 xOrg, glm::vec3 xAngles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Make, 5);
	float prox, multi, ternary_77515, ternary_77516;
	int g_, ternary;
	glm::vec3 a, v0;
	// float prox = xFront == WID_PROXIMITY_GUN;
	prox = xFront == 9.0f;
	// float multi = !prox && xAid == AID_MULTI_ROCKETS;
	multi = (!prox) && (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// g.classname = VR_RELOAD_FRONTCLASS;
	Ent (g_).set (&qfields::classname, game::Str (G->VR_RELOAD_FRONTCLASS_));
	// g.owner = p;
	Ent (g_).set (&qfields::owner, Ent (p));
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_BBOX;
	Ent (g_).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setmodel(g, VR_HandGrenade_Model(prox, multi));
	I(OFS_RETURN) = qc::VR_HandGrenade_Model(prox, multi);
	QBUILTIN(qb::setmodel, g_, F(OFS_RETURN));
	// setsize(g, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, g_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(g, xOrg);
	QBUILTIN(qb::setorigin, g_, xOrg);
	// g.angles = xAngles;
	Ent (g_).set (&qfields::angles, xAngles);
	// if(multi)
	if (multi != 0.0f)
	{
		// makevectors('-1 0 0' * xAngles_x + '0 1 0' * xAngles_y + '0 0 1' * xAngles_z); // (a model's pitch is the other way)
		v0 = (glm::vec3(-1.0f, 0.0f, 0.0f) * xAngles.x) + (glm::vec3(0.0f, 1.0f, 0.0f) * xAngles.y);
		QBUILTIN(qb::makevectors, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * xAngles.z));
		// vector a = VR_AxeStick_Angles(v_up * -1, v_forward);
		a = qc::VR_AxeStick_Angles(G->v_up * -1.0f, G->v_forward);
		// g.angles = '-1 0 0' * a_x + '0 1 0' * a_y + '0 0 1' * a_z;
		v0 = (glm::vec3(-1.0f, 0.0f, 0.0f) * a.x) + (glm::vec3(0.0f, 1.0f, 0.0f) * a.y);
		Ent (g_).set (&qfields::angles, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * a.z));
	}
	// g.vr_hgren_multi = multi;
	Ent (g_).set (&qfields::vr_hgren_multi, multi);
	// g.vr_hgren_prox = prox;
	Ent (g_).set (&qfields::vr_hgren_prox, prox);
	// if(multi)
	if (multi != 0.0f)
	{
		// g.touch = MultiGrenadeTouch; // (rogue's: a launcher's grenade on what it hits, its cluster on its fuse)
		Ent (g_).set (&qfields::touch, G->MultiGrenadeTouch);
		// VR_Grenade_Setup(g, MultiGrenadeExplode, 0);
		qc::VR_Grenade_Setup(g_, G->MultiGrenadeExplode.num (), 0.0f);
		// else
		// g.touch = prox ? SUB_Null : GrenadeTouch; // (a proximity grenade: a mine once armed and let go of)
	}
	else
	{
		if (prox != 0.0f)
		{
			ternary = G->SUB_Null.num ();
		}
		else
		{
			ternary = G->GrenadeTouch.num ();
		}
		Ent (g_).set (&qfields::touch, game::Fn (ternary));
		// VR_Grenade_Setup(g, GrenadeExplode, 0);
		qc::VR_Grenade_Setup(g_, G->GrenadeExplode.num (), 0.0f);
		// g.flags = g.flags | FL_EASYHANDTOUCH; // (a small round lying about: as the shells)
	}
	Ent (g_).set (&qfields::flags, (float)((int)E(g_)->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// g.vr_hgren = TRUE;
	Ent (g_).set (&qfields::vr_hgren, G->TRUE_);
	// g.vr_gren_fuse = 0; // (the pin: VR_HandGrenade_Arm)
	Ent (g_).set (&qfields::vr_gren_fuse, 0.0f);
	// g.vr_ammo_front = prox ? WID_PROXIMITY_GUN : WID_GRENADE_LAUNCHER;
	if (prox != 0.0f)
	{
		ternary_77515 = 9.0f;
	}
	else
	{
		ternary_77515 = 8.0f;
	}
	Ent (g_).set (&qfields::vr_ammo_front, ternary_77515);
	// g.vr_ammo_aid = multi ? AID_MULTI_ROCKETS : AID_ROCKETS;
	if (multi != 0.0f)
	{
		ternary_77516 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	else
	{
		ternary_77516 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	Ent (g_).set (&qfields::vr_ammo_aid, ternary_77516);
	// g.vr_ammo_count = 1;
	Ent (g_).set (&qfields::vr_ammo_count, 1.0f);
	// g.vr_ammo_born = time;
	Ent (g_).set (&qfields::vr_ammo_born, G->time);
	// VR_HandGrenade_Look(g); // muted, no smoke trail, until it is armed
	qc::VR_HandGrenade_Look(g_);
	// VR_GrenShot_Make(g);
	qc::VR_GrenShot_Make(g_);
	// return g;
	return g_;
}

// vr_grenade.qc:1183
void VR_HandGrenade_Mine (int g_, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Mine, 2);
	float t1;
	int t0;
	// VR_Grenade_Spent(g);
	qc::VR_Grenade_Spent(g_);
	// g.vr_grenade = FALSE;
	Ent (g_).set (&qfields::vr_grenade, 0.0f);
	// g.flags = g.flags - (g.flags & FL_EASYHANDTOUCH);
	t0 = QI(E(g_)->flags - (float)((int)E(g_)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	Ent (g_).set (&qfields::flags, QF(t0));
	// g.carry_use = SUB_Null;
	Ent (g_).set (&qfields::carry_use, G->SUB_Null);
	// g.classname = "proximity_grenade";
	Ent (g_).set (&qfields::classname, game::Str (QSTR(54665, "proximity_grenade")));
	// g.movetype = MOVETYPE_TOSS;
	Ent (g_).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// g.solid = SOLID_BBOX;
	Ent (g_).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setsize(g, '-1 -1 -1', '1 1 1');
	QBUILTIN(qb::setsize, g_, glm::vec3(-1.0f, -1.0f, -1.0f), glm::vec3(1.0f, 1.0f, 1.0f));
	// g.owner = p;
	Ent (g_).set (&qfields::owner, Ent (p));
	// g.lastvictim = p;
	Ent (g_).set (&qfields::lastvictim, Ent (p));
	// g.takedamage = DAMAGE_NO;
	Ent (g_).set (&qfields::takedamage, 0.0f);
	// g.health = 5;
	Ent (g_).set (&qfields::health, 5.0f);
	// g.state = 0;
	Ent (g_).set (&qfields::state, 0.0f);
	// g.avelocity = '100 600 100';
	Ent (g_).set (&qfields::avelocity, glm::vec3(100.0f, 600.0f, 100.0f));
	// g.touch = ProximityGrenadeTouch;
	Ent (g_).set (&qfields::touch, G->ProximityGrenadeTouch);
	// g.think = ProximityBomb;
	Ent (g_).set (&qfields::think, G->ProximityBomb);
	// g.nextthink = time + 2;
	Ent (g_).set (&qfields::nextthink, G->time + 2.0f);
	// g.delay = time + 15 + 10 * random();
	t0 = QI(G->time + 15.0f);
	t1 = 10.0f * qbi::random();
	t0 = QI(QF(t0) + t1);
	Ent (g_).set (&qfields::delay, QF(t0));
	// g.th_die = ProximityGrenadeExplode;
	Ent (g_).set (&qfields::th_die, G->ProximityGrenadeExplode);
	// NumProximityGrenades = NumProximityGrenades + 1;
	G->NumProximityGrenades = G->NumProximityGrenades + 1.0f;
	// dprint(sprintf("grenade: the proximity grenade let go of armed at %v (%.0f u/s): a mine\n", g.origin, vlen(g.velocity)));
	F(OFS_RETURN) = qbi::vlen(E(g_)->velocity);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54675, "grenade: the proximity grenade let go of armed at %v (%.0f u..."), E(g_)->origin, F(OFS_RETURN)));
	// };
}

// vr_grenade.qc:1221
void VR_HandGrenade_Take (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Take, 16);
	const Ent self = game::self ();
	float t11 = F(77532); // (read before written on a path: the VM's slot)
	float front, aid, other, ow, wantsMulti, want, t6, t7, t17;
	int ternary, p, g_, ternary_77509, ternary_77510, ternary_77511;
	glm::vec3 v4;
	// float front = WID_GRENADE_LAUNCHER;
	front = 8.0f;
	// float aid = AID_ROCKETS;
	aid = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float ow = VRGetEntWeapon(self, other);
	t7 = self->weapon2 * (other == G->cVR_OffHand);
	ow = (self->weapon * (other != G->cVR_OffHand)) + t7;
	// float wantsMulti = VR_HandGrenade_WantsMulti(self, xHand);
	wantsMulti = qc::VR_HandGrenade_WantsMulti(G->self.ofs (), xHand);
	// float want = self.vr_hgren_want;
	want = self->vr_hgren_want;
	// self.vr_hgren_want = 0;
	self.set (&qfields::vr_hgren_want, 0.0f);
	// if(want)
	if (want != 0.0f)
	{
		// wantsMulti = FALSE;
		wantsMulti = G->cVR_OffHand;
		// if(want == VR_HGREN_WANT_MULTI && self.ammo_multi_rockets >= 1)
		t6 = want == G->VR_ATT_DAGGER_;
		if (QI(t6))
		{
			t7 = self->ammo_multi_rockets >= 1.0f;
		}
		if (t6 && t7)
		{
			// aid = AID_MULTI_ROCKETS;
			aid = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			// else if(want == VR_HGREN_WANT_MULTI)
		}
		else
		{
			if (want == G->VR_ATT_DAGGER_)
			{
				// VR_HandGrenade_Haptic(self, xHand, 0.12, 30, 0.8);
				qc::VR_HandGrenade_Haptic(G->self.ofs (), xHand, 0.119999997f, 30.0f, 0.800000012f);
				// dprint("grenade: the pouch has no multi-grenade (no multi-rockets)\n");
				QBUILTIN(qb::dprint, QSTR(54676, "grenade: the pouch has no multi-grenade (no multi-rockets)\n"));
				// return;
				return;
			}
			// else if(ow == WID_PROXIMITY_GUN)
			if (ow == 9.0f)
			{
				// front = WID_PROXIMITY_GUN;
				front = 9.0f;
			}
			// else if(wantsMulti)
		}
	}
	else if (wantsMulti != 0.0f)
	{
		// if(self.ammo_multi_rockets >= 1)
		if (self->ammo_multi_rockets >= 1.0f)
		{
			// aid = AID_MULTI_ROCKETS;
			aid = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			// else if(VR_WeaponUtil_EntHasWeapon(self, WID_PROXIMITY_GUN))
		}
		else
		{
			t6 = qc::VR_WeaponUtil_EntHasWeapon(G->self.ofs (), 9.0f) != 0.0f;
			if (QI(t6))
			{
				// front = WID_PROXIMITY_GUN;
				front = 9.0f;
			}
			// else if(ow == WID_PROXIMITY_GUN)
		}
	}
	else if (ow == 9.0f)
	{
		// front = WID_PROXIMITY_GUN;
		front = 9.0f;
		// else if(ow == WID_GRENADE_LAUNCHER && WeaponIdToAmmoId(ow, VRGetEntWeaponFlags(self, other)) == AID_MULTI_ROCKETS &&
	}
	else
	{
		t6 = ow == 8.0f;
		if (QI(t6))
		{
			F(OFS_RETURN) = qc::WeaponIdToAmmoId(ow, (self->weaponflags * (other != G->cVR_OffHand)) + (self->weaponflags2 * (other == G->cVR_OffHand)));
			t11 = F(OFS_RETURN) == G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		t6 = t6 && t11;
		if (QI(t6))
		{
			// self.ammo_multi_rockets >= 1)
			t11 = self->ammo_multi_rockets >= 1.0f;
		}
		if (t6 && t11)
		{
			// aid = AID_MULTI_ROCKETS;
			aid = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		// if(aid == AID_ROCKETS && self.ammo_rockets < 1)
	}
	if (aid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && self->ammo_rockets < 1.0f)
	{
		// VR_HandGrenade_Haptic(self, xHand, 0.12, 30, 0.8);
		qc::VR_HandGrenade_Haptic(G->self.ofs (), xHand, 0.119999997f, 30.0f, 0.800000012f);
		// dprint(wantsMulti ? "grenade: the pouch is empty (no multi-rockets, no rockets)\n" :
		if (wantsMulti != 0.0f)
		{
			ternary = QSTR(54677, "grenade: the pouch is empty (no multi-rockets, no rockets)\n");
			// "grenade: the pouch is empty (no rockets)\n");
		}
		else
		{
			ternary = QSTR(54678, "grenade: the pouch is empty (no rockets)\n");
		}
		QBUILTIN(qb::dprint, ternary);
		// return;
		return;
	}
	// if(wantsMulti && aid != AID_MULTI_ROCKETS && front != WID_PROXIMITY_GUN)
	if ((wantsMulti && (aid != G->QVR_HS_RIGHT_HIP_HOLSTER_)) && (front != 9.0f))
	{
		// dprint("grenade: no multi-rockets: a grenade instead\n");
		QBUILTIN(qb::dprint, QSTR(54679, "grenade: no multi-rockets: a grenade instead\n"));
	}
	// entity p = self;
	p = G->self.ofs ();
	// entity g = VR_HandGrenade_Make(p, front, aid, VRGetEntHandPos(p, xHand), VRGetEntHandRot(p, xHand));
	v4 = (E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand));
	g_ = qc::VR_HandGrenade_Make(p, front, aid, v4, (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand)));
	// VR_AmmoUtil_DelAmmoCountByAmmoId(p, aid, 1);
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId(p, aid, 1.0f);
	// VR_HandGrenade_AmmoChanged(p);
	qc::VR_HandGrenade_AmmoChanged(p);
	// vr_carry_quiet = TRUE; // (the pouch's own sound)
	G->vr_carry_quiet = G->TRUE_;
	// VR_Carry_Start(p, xHand, g);
	qc::VR_Carry_Start(p, xHand, g_);
	// vr_carry_quiet = FALSE;
	G->vr_carry_quiet = G->cVR_OffHand;
	// VR_GrenShot_Update(g); // (in a hand: no shot meets it)
	qc::VR_GrenShot_Update(g_);
	// g.carry_offset = carrypouch(g, VRGetEntHandRot(p, xHand), g.carry_offset);
	QBUILTIN(qb::carrypouch, g_, (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand)), E(g_)->carry_offset);
	Ent (g_).set (&qfields::carry_offset, QV(OFS_RETURN));
	// sound(p, VRGetHandChannel(xHand), "vr/grenade_pouch.wav", 0.9, ATTN_NORM);
	qc::sound(p, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54680, "vr/grenade_pouch.wav"), 0.899999976f, G->TRUE_);
	// VR_HandGrenade_Haptic(p, xHand, 0.1, 90, 0.8);
	qc::VR_HandGrenade_Haptic(p, xHand, 0.100000001f, 90.0f, 0.800000012f);
	// dprint(sprintf("grenade: hand %s taken from the pouch by hand %g, %g %s left\n", g.vr_hgren_prox ? "proximity grenade" :
	if (E(g_)->vr_hgren_prox != 0.0f)
	{
		ternary_77509 = QSTR(54682, "proximity grenade");
		// (g.vr_hgren_multi ? "multi-grenade" : "grenade"), xHand, VR_HandGrenade_Ammo(p, g),
	}
	else
	{
		if (E(g_)->vr_hgren_multi != 0.0f)
		{
			ternary_77510 = QSTR(54683, "multi-grenade");
		}
		else
		{
			ternary_77510 = QSTR(53559, "grenade");
		}
		ternary_77509 = ternary_77510;
	}
	F(OFS_RETURN) = qc::VR_HandGrenade_Ammo(p, g_);
	// g.vr_hgren_multi ? "multi-rockets" : "rockets"));
	t17 = F(OFS_RETURN);
	if (E(g_)->vr_hgren_multi != 0.0f)
	{
		ternary_77511 = QSTR(54684, "multi-rockets");
	}
	else
	{
		ternary_77511 = QSTR(54058, "rockets");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54681, "grenade: hand %s taken from the pouch by hand %g, %g %s left..."), ternary_77509, xHand, t17, ternary_77511));
	// };
}

// vr_grenade.qc:1299
float VR_HandGrenade_LetGo (float xHand, int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_LetGo, 2);
	float t0, t4;
	int ternary, ternary_77502;
	// if(!VR_HandGrenade_Unarmed(g) || !VR_HandGrenade_AtPouch(self, xHand))
	if (!qc::VR_HandGrenade_Unarmed(g_) || !qc::VR_HandGrenade_AtPouch(G->self.ofs (), xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_HandGrenade_Ammo(self, g) + 1 > VR_HandGrenade_MaxAmmo(self, g))
	t0 = qc::VR_HandGrenade_Ammo(G->self.ofs (), g_) + 1.0f;
	t0 = t0 > qc::VR_HandGrenade_MaxAmmo(G->self.ofs (), g_);
	if (QI(t0))
	{
		// VR_HandGrenade_Haptic(self, xHand, 0.12, 30, 0.8);
		qc::VR_HandGrenade_Haptic(G->self.ofs (), xHand, 0.119999997f, 30.0f, 0.800000012f);
		// dprint("grenade: the pouch is full: the grenade drops\n");
		QBUILTIN(qb::dprint, QSTR(54685, "grenade: the pouch is full: the grenade drops\n"));
		// return FALSE;
		return 0.0f;
	}
	// VR_Hand_Release(self, xHand, "grenade");
	qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(53559, "grenade"));
	// g.carry_player = world;
	Ent (g_).set (&qfields::carry_player, G->world);
	// VR_HandGrenade_AmmoBack(self, g);
	qc::VR_HandGrenade_AmmoBack(G->self.ofs (), g_);
	// VR_HandGrenade_AmmoChanged(self);
	qc::VR_HandGrenade_AmmoChanged(G->self.ofs ());
	// sound(self, VRGetHandChannel(xHand), "vr/grenade_pouch.wav", 0.6, ATTN_NORM);
	qc::sound(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54680, "vr/grenade_pouch.wav"), 0.600000024f, G->TRUE_);
	// VR_HandGrenade_Haptic(self, xHand, 0.08, 90, 0.6);
	qc::VR_HandGrenade_Haptic(G->self.ofs (), xHand, 0.0799999982f, 90.0f, 0.600000024f);
	// VR_CollectFx_Note(g);
	qc::VR_CollectFx_Note(g_);
	// VR_CollectFx_Send(xHand, g, QVR_HS_GRENADE_POUCH); // (drawn going in: vr_collect_fx)
	qc::VR_CollectFx_Send(xHand, g_, G->IID_WETSUIT_);
	// dprint(sprintf("grenade: hand %s put back in the pouch by hand %g, %g %s\n", g.vr_hgren_multi ? "multi-grenade" :
	if (E(g_)->vr_hgren_multi != 0.0f)
	{
		ternary = QSTR(54683, "multi-grenade");
		// "grenade", xHand, VR_HandGrenade_Ammo(self, g), g.vr_hgren_multi ? "multi-rockets" : "rockets"));
	}
	else
	{
		ternary = QSTR(53559, "grenade");
	}
	F(OFS_RETURN) = qc::VR_HandGrenade_Ammo(G->self.ofs (), g_);
	t4 = F(OFS_RETURN);
	if (E(g_)->vr_hgren_multi != 0.0f)
	{
		ternary_77502 = QSTR(54684, "multi-rockets");
	}
	else
	{
		ternary_77502 = QSTR(54058, "rockets");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54686, "grenade: hand %s put back in the pouch by hand %g, %g %s\n"), ternary, xHand, t4, ternary_77502));
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// return TRUE;
	return G->TRUE_;
}

// vr_grenade.qc:1329
float VR_HandGrenade_Trigger (float xHand, int g_, float xPressed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_Trigger, 2);
	float t1 = F(79469); // (read before written on a path: the VM's slot)
	float t0;
	// if(!g.vr_hgren)
	if (!QI(E(g_)->vr_hgren))
	{
		// return VR_FlatPlay(self) && VR_FlatGrenade_Owns(g);
		t0 = qc::VR_FlatPlay(G->self.ofs ());
		if (t0 != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_FlatGrenade_Owns(g_);
		}
		return t0 && F(OFS_RETURN);
	}
	// if(xPressed && VR_HandGrenade_Unarmed(g) && cvar_hget(cvarh_vr_handgrenade_arm) != 1 && !VR_FlatPlay(self))
	if (xPressed != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_HandGrenade_Unarmed(g_);
	}
	t0 = xPressed && F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_handgrenade_arm) != 1.0f;
	}
	if ((t0 && t1) && !qc::VR_FlatPlay(G->self.ofs ()))
	{
		// VR_HandGrenade_Arm(g, xHand, "the pin pulled");
		qc::VR_HandGrenade_Arm(g_, xHand, QSTR(54687, "the pin pulled"));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_grenade.qc:1348
void VR_HandGrenade_LevelEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_LevelEnd, 1);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float h, hand, ternary, t0;
	int g_;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// float hand = h ? cVR_MainHand : cVR_OffHand;
		if (h != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// entity g = VR_Carry_Held(self, hand);
		g_ = qc::VR_Carry_Held(G->self.ofs (), hand);
		// if(g != world && VR_HandGrenade_Unarmed(g) && VR_HandGrenade_Ammo(self, g) < VR_HandGrenade_MaxAmmo(self, g))
		t0 = g_ != G->world.ofs () && qc::VR_HandGrenade_Unarmed(g_);
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_HandGrenade_Ammo(G->self.ofs (), g_);
			t1 = F(OFS_RETURN);
			t1 = t1 < qc::VR_HandGrenade_MaxAmmo(G->self.ofs (), g_);
		}
		if (t0 && t1)
		{
			// VR_HandGrenade_AmmoBack(self, g);
			qc::VR_HandGrenade_AmmoBack(G->self.ofs (), g_);
			// VR_Hand_Release(self, hand, "grenade");
			qc::VR_Hand_Release(G->self.ofs (), hand, QSTR(53559, "grenade"));
			// g.carry_player = world;
			Ent (g_).set (&qfields::carry_player, G->world);
			// remove(g);
			QBUILTIN(qb::remove, g_);
			// dprint("grenade: an unarmed hand grenade back in the pouch at the level's end\n");
			QBUILTIN(qb::dprint, QSTR(54688, "grenade: an unarmed hand grenade back in the pouch at the le..."));
		}
		// }
		h = h + 1.0f;
	}
	// };
}

// vr_grenade.qc:1367
float VR_HandGrenade_PouchHandEmpty (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_PouchHandEmpty, 2);
	float climbing, ternary, t2;
	// float climbing = VRHasBit(p.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_CLIMBING :
	if (xHand == G->TRUE_)
	{
		ternary = G->SPAWNFLAG_SF_SILENT_WAKEUP_;
		// QVR_VRBITS0_OFFHAND_CLIMBING);
	}
	else
	{
		ternary = G->FL_FORCEGRABBABLE_;
	}
	climbing = !(!(float)((int)E(p)->vrbits0 & (int)ternary));
	// return VR_Hand_Free(p, xHand, 0) && !climbing;
	t2 = qc::VR_Hand_Free(p, xHand, 0.0f);
	return t2 && (!climbing);
}

// vr_grenade.qc:1376
float VR_HandGrenade_GrabCandidate (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_GrabCandidate, 2);
	const Ent self = game::self ();
	float t1 = F(79471); // (read before written on a path: the VM's slot)
	float bit, ternary, t0;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// if(self.health <= 0 || !VR_HandGrenade_AtPouch(self, xHand) || !self.ishuman || (!deathmatch && time < self.vr_readytime))
	t0 = self->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = !qc::VR_HandGrenade_AtPouch(G->self.ofs (), xHand);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !self->ishuman;
	}
	if ((t0 || t1) || (!G->deathmatch && G->time < self->vr_readytime))
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_HandGrenade_PouchHandEmpty(self, xHand) && VR_HandGrabUtil_StartedHandGrabbing(self, xHand) &&
	t0 = qc::VR_HandGrenade_PouchHandEmpty(G->self.ofs (), xHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing(G->self.ofs (), xHand);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// !(self.vr_pouch_tried & bit);
		t1 = !(float)((int)self->vr_pouch_tried & (int)bit);
	}
	return t0 && t1;
}

// vr_grenade.qc:1390
void VR_HandGrenade_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrenade_HandFrame, 2);
	const Ent self = game::self ();
	float bit, ternary, at, was, emptyHand, t0, t1, t2;
	int held;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// float at = VR_HandGrenade_AtPouch(self, xHand);
	at = qc::VR_HandGrenade_AtPouch(G->self.ofs (), xHand);
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// at = FALSE;
		at = G->cVR_OffHand;
	}
	// float was = (self.vr_pouch_at & bit) != 0;
	was = (float)((int)self->vr_pouch_at & (int)bit) != 0.0f;
	// self.vr_pouch_at = self.vr_pouch_at - (self.vr_pouch_at & bit);
	t0 = self->vr_pouch_at - (float)((int)self->vr_pouch_at & (int)bit);
	self.set (&qfields::vr_pouch_at, t0);
	// if(at)
	if (at != 0.0f)
	{
		// self.vr_pouch_at = self.vr_pouch_at | bit;
		self.set (&qfields::vr_pouch_at, (float)((int)self->vr_pouch_at | (int)bit));
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	t1 = (float)((int)self->vrbits0 & (int)G->FL_CLIENT_);
	t2 = !t1;
	if (!QI(((!t2) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// self.vr_pouch_tried = self.vr_pouch_tried - (self.vr_pouch_tried & bit);
		t0 = self->vr_pouch_tried - (float)((int)self->vr_pouch_tried & (int)bit);
		t1 = QF(QCPP_ADDRESS(G->self, fld::vr_pouch_tried, 126448));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// if(!at || !self.ishuman || (!deathmatch && time < self.vr_readytime))
	t0 = !at;
	if (!QI(t0))
	{
		t1 = !self->ishuman;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !G->deathmatch && G->time < self->vr_readytime;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float emptyHand = VR_HandGrenade_PouchHandEmpty(self, xHand);
	emptyHand = qc::VR_HandGrenade_PouchHandEmpty(G->self.ofs (), xHand);
	// if(!was)
	if (!QI(was))
	{
		// entity held = VR_Carry_Held(self, xHand);
		held = qc::VR_Carry_Held(G->self.ofs (), xHand);
		// if(emptyHand && (self.ammo_rockets >= 1 || self.ammo_multi_rockets >= 1))
		t0 = emptyHand != 0.0f;
		if (QI(t0))
		{
			t0 = self->ammo_rockets >= 1.0f || self->ammo_multi_rockets >= 1.0f;
		}
		if (emptyHand && t0)
		{
			// VR_HandGrenade_Haptic(self, xHand, 0.04, 160, 0.35); // (as a holster with a gun in it)
			qc::VR_HandGrenade_Haptic(G->self.ofs (), xHand, 0.0399999991f, 160.0f, 0.349999994f);
			// else if(held != world && VR_HandGrenade_Unarmed(held))
		}
		else
		{
			if (held != G->world.ofs () && qc::VR_HandGrenade_Unarmed(held))
			{
				// VR_HandGrenade_Haptic(self, xHand, 0.04, 160, 0.35); // (to put it back)
				qc::VR_HandGrenade_Haptic(G->self.ofs (), xHand, 0.0399999991f, 160.0f, 0.349999994f);
			}
			// if(VR_Grab_Answers(xHand, VR_GRAB_GRENADE_POUCH))
		}
	}
	t0 = qc::VR_Grab_Answers(xHand, G->VR_GRAB_GRENADE_POUCH_) != 0.0f;
	if (QI(t0))
	{
		// self.vr_pouch_tried = self.vr_pouch_tried | bit;
		self.set (&qfields::vr_pouch_tried, (float)((int)self->vr_pouch_tried | (int)bit));
		// VR_HandGrenade_Take(xHand);
		qc::VR_HandGrenade_Take(xHand);
	}
	// };
}

// vr_grenade.qc:1437
float VR_Lob_Clear (glm::vec3 xFrom, glm::vec3 xVel, float xG, float xTime, glm::vec3 xTo, int xSkip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lob_Clear, 2);
	float i, t, t0;
	glm::vec3 last, at;
	// vector last = xFrom;
	last = xFrom;
	// for(float i = 1; i <= VR_LOB_STEPS; ++i)
	i = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i <= G->MOVETYPE_BOUNCE_)) break;
		// float t = xTime * i / VR_LOB_STEPS;
		t = (xTime * i) / G->MOVETYPE_BOUNCE_;
		// vector at = xFrom + xVel * t - '0 0 0.5' * xG * t * t;
		at = (xFrom + (xVel * t)) - (((glm::vec3(0.0f, 0.0f, 0.5f) * xG) * t) * t);
		// traceline(last, at, TRUE, xSkip);
		QBUILTIN(qb::traceline, last, at, G->TRUE_, xSkip);
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// return vlen(trace_endpos - xTo) < 40; // (it hits the floor by the target: as good)
			t0 = qbi::vlen(G->trace_endpos - xTo) < 40.0f;
			return t0;
		}
		// last = at;
		last = at;
		// }
		i = i + 1.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_grenade.qc:1461
glm::vec3 VR_Lob_Velocity (glm::vec3 xFrom, glm::vec3 xTo, float xSpeed, int xSkip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lob_Velocity, 2);
	float g_, x, y, speed, v2, disc, angle, low, high, tlow, thigh, t0, t3;
	glm::vec3 d, flat, ahead, vlow, vhigh, v0;
	// float g = cvar_hget(cvarh_sv_gravity);
	g_ = qbi::cvar_hget(G->cvarh_sv_gravity);
	// vector d = xTo - xFrom;
	d = xTo - xFrom;
	// vector flat = d;
	flat = d;
	// flat_z = 0;
	flat.z = 0.0f;
	// float x = vlen(flat);
	x = qbi::vlen(flat);
	// float y = d_z;
	y = d.z;
	// float speed = xSpeed;
	speed = xSpeed;
	// vr_lob_how = 0;
	G->vr_lob_how = 0.0f;
	// vr_lob_time = 0;
	G->vr_lob_time = 0.0f;
	// vr_lob_speed = speed;
	G->vr_lob_speed = speed;
	// if(g <= 0 || x < 1)
	if ((g_ <= 0.0f) || (x < 1.0f))
	{
		// vr_lob_time = vlen(d) / max(1, speed);
		t0 = qbi::vlen(d);
		G->vr_lob_time = t0 / qbi::max_(1.0f, speed);
		// return normalize(d) * speed;
		v0 = qbi::normalize(d) * speed;
		return v0;
	}
	// vector ahead = flat * (1 / x);
	ahead = flat * (1.0f / x);
	// float v2 = speed * speed;
	v2 = speed * speed;
	// float disc = v2 * v2 - g * (g * x * x + 2 * y * v2);
	disc = (v2 * v2) - (g_ * (((g_ * x) * x) + ((2.0f * y) * v2)));
	// if(disc < 0)
	if (disc < 0.0f)
	{
		// speed = min(xSpeed * VR_LOB_HARDER, sqrt(g * (y + vlen(d))) * 1.03);
		t0 = xSpeed * G->VR_MELEE_CROWBAR_HOOK_;
		t3 = y + qbi::vlen(d);
		t3 = qbi::sqrt(g_ * t3) * 1.02999997f;
		speed = qbi::min_(t0, t3);
		// v2 = speed * speed;
		v2 = speed * speed;
		// disc = v2 * v2 - g * (g * x * x + 2 * y * v2);
		disc = (v2 * v2) - (g_ * (((g_ * x) * x) + ((2.0f * y) * v2)));
		// vr_lob_speed = speed;
		G->vr_lob_speed = speed;
	}
	// if(disc >= 0)
	if (disc >= 0.0f)
	{
		// float low = atan2(v2 - sqrt(disc), g * x);
		t0 = v2 - qbi::sqrt(disc);
		low = QBUILTINF(qb::atan2, t0, g_ * x);
		// float high = atan2(v2 + sqrt(disc), g * x);
		t0 = v2 + qbi::sqrt(disc);
		high = QBUILTINF(qb::atan2, t0, g_ * x);
		// angle = low;
		angle = low;
		// vector vlow = ahead * (speed * cos(low)) + '0 0 1' * (speed * sin(low));
		t0 = speed * qbi::cos(low);
		v0 = ahead * t0;
		t0 = speed * qbi::sin(low);
		vlow = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * t0);
		// float tlow = x / (speed * cos(low));
		t0 = speed * qbi::cos(low);
		tlow = x / t0;
		// if(!VR_Lob_Clear(xFrom, vlow, g, tlow, xTo, xSkip))
		t0 = qc::VR_Lob_Clear(xFrom, vlow, g_, tlow, xTo, xSkip);
		if (!QI(t0))
		{
			// vector vhigh = ahead * (speed * cos(high)) + '0 0 1' * (speed * sin(high));
			t0 = speed * qbi::cos(high);
			v0 = ahead * t0;
			t0 = speed * qbi::sin(high);
			vhigh = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * t0);
			// float thigh = x / max(1, speed * cos(high));
			t0 = speed * qbi::cos(high);
			thigh = x / qbi::max_(1.0f, t0);
			// if(VR_Lob_Clear(xFrom, vhigh, g, thigh, xTo, xSkip))
			t0 = qc::VR_Lob_Clear(xFrom, vhigh, g_, thigh, xTo, xSkip) != 0.0f;
			if (QI(t0))
			{
				// angle = high;
				angle = high;
				// vr_lob_how = 1;
				G->vr_lob_how = 1.0f;
			}
			// else
			// angle = 0.785398 + 0.5 * atan2(y, x); // (the furthest along the slope to it)
		}
	}
	else
	{
		t0 = 0.5f * QBUILTINF(qb::atan2, y, x);
		angle = 0.785398006f + t0;
		// vr_lob_how = 2;
		G->vr_lob_how = 2.0f;
		// vr_lob_time = x / max(1, speed * cos(angle));
	}
	t0 = speed * qbi::cos(angle);
	G->vr_lob_time = x / qbi::max_(1.0f, t0);
	// return ahead * (speed * cos(angle)) + '0 0 1' * (speed * sin(angle));
	t0 = speed * qbi::cos(angle);
	v0 = ahead * t0;
	t0 = speed * qbi::sin(angle);
	return v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * t0);
}

// vr_grenade.qc:1520
void VR_Lob_Aim (int xMissile, glm::vec3 xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lob_Aim, 3);
	const Ent self = game::self ();
	float t0, t1, t6;
	int e, how;
	glm::vec3 quake, at, vel, walk, flat;
	// entity e = self.enemy;
	e = self->enemy.ofs ();
	// if(!cvar_hget(cvarh_vr_ogre_aim_height) || e == world)
	t0 = !qbi::cvar_hget(G->cvarh_vr_ogre_aim_height);
	if (t0 || (e == G->world.ofs ()))
	{
		// return;
		return;
	}
	// vector quake = xMissile.velocity;
	quake = E(xMissile)->velocity;
	// vector at = VR_AI_Origin(e) + (e.mins + e.maxs) * 0.5;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(e));
	at = QV(OFS_RETURN) + ((E(e)->mins + E(e)->maxs) * 0.5f);
	// vector vel = VR_Lob_Velocity(xFrom, at, VR_LOB_SPEED, self);
	vel = qc::VR_Lob_Velocity(xFrom, at, G->VR_LOB_SPEED_, G->self.ofs ());
	// vector walk = VR_AI_Vector(e.velocity);
	walk = qc::VR_AI_Vector(E(e)->velocity);
	// walk_z = 0;
	walk.z = 0.0f;
	// if(vlen(walk) > 10 && vr_lob_time > 0)
	t0 = qbi::vlen(walk) > 10.0f;
	if (t0 && (G->vr_lob_time > 0.0f))
	{
		// vel = VR_Lob_Velocity(xFrom, at + walk * (vr_lob_time * VR_LOB_LEAD), VR_LOB_SPEED, self);
		vel = qc::VR_Lob_Velocity(xFrom, at + (walk * (G->vr_lob_time * G->VR_BLADE_FROM_CLUB_)), G->VR_LOB_SPEED_, G->self.ofs ());
	}
	// xMissile.velocity = vel;
	Ent (xMissile).set (&qfields::velocity, vel);
	// vector flat = at - xFrom;
	flat = at - xFrom;
	// flat_z = 0;
	flat.z = 0.0f;
	// string how = "the lower arc";
	how = QSTR(54691, "the lower arc");
	// if(vr_lob_how == 1)
	if (G->vr_lob_how == 1.0f)
	{
		// how = "the higher arc (a wall in the way)";
		how = QSTR(54692, "the higher arc (a wall in the way)");
		// else if(vr_lob_how == 2)
	}
	else if (G->vr_lob_how == 2.0f)
	{
		// how = "out of reach: the furthest";
		how = QSTR(54693, "out of reach: the furthest");
	}
	// vlen(flat), at_z - xFrom_z, how, atan2(vel_z, vlen(vel - '0 0 1' * vel_z)) * 57.29578, vr_lob_time));
	F(OFS_RETURN) = qbi::vlen(flat);
	t0 = at.z - xFrom.z;
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::vlen(vel - (glm::vec3(0.0f, 0.0f, 1.0f) * vel.z));
	t6 = QBUILTINF(qb::atan2, vel.z, F(OFS_RETURN)) * 57.2957802f;
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54694, "lob: %s at %s, %.0f across, %.0f up: %s, %.1f deg, %.2f s;"), self->classname.bits (), E(e)->classname.bits (), t1, t0, how, t6, G->vr_lob_time));
	// dprint(sprintf(" %.0f u/s %v (Quake's %v)\n", vr_lob_speed, vel, quake));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54695, " %.0f u/s %v (Quake's %v)\n"), G->vr_lob_speed, vel, quake));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Grenade_Fuse ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_Fuse ();
}
void VR_GrenShot_Is ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GrenShot_Is (I(OFS_PARM0));
}
void VR_GrenShot_Update ()
{
	float *const qg = qcvm->globals;
	qc::VR_GrenShot_Update (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_GrenShot_Make ()
{
	float *const qg = qcvm->globals;
	qc::VR_GrenShot_Make (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_GrenShot_Spent ()
{
	float *const qg = qcvm->globals;
	qc::VR_GrenShot_Spent (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_GrenShot_Boom ()
{
	float *const qg = qcvm->globals;
	qc::VR_GrenShot_Boom ();
	QCPP_DONEG();
}
void VR_GrenShot_SetOff ()
{
	float *const qg = qcvm->globals;
	qc::VR_GrenShot_SetOff (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_GrenShot_BlowSetsOff ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GrenShot_BlowSetsOff (F(OFS_PARM0));
}
void VR_GrenShot_Knock ()
{
	float *const qg = qcvm->globals;
	qc::VR_GrenShot_Knock (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_GrenShot_Damage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GrenShot_Damage (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_Grenade_On ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_On (F(OFS_PARM0));
}
void VR_Grenade_Light ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Light (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Grenade_Sparks ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Sparks (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Grenade_Relight ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Relight (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Grenade_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Setup (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Grenade_Make ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Make (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Grenade_Detach ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Detach (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Grenade_Explode ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Explode ();
	QCPP_DONEG();
}
void VR_Grenade_BounceSound ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_BounceSound (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Grenade_OnBody ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_OnBody (I(OFS_PARM0));
}
void VR_Grenade_Spent ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Spent (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Grenade_Touch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Touch ();
	QCPP_DONEG();
}
void VR_Grenade_Caught ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Caught ();
	QCPP_DONEG();
}
void VR_Grenade_Is ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_Is (I(OFS_PARM0));
}
void VR_Grenade_Return ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Return (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Grenade_PalmDir ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Grenade_PalmDir (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_Grenade_HandCatches ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_HandCatches (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Grenade_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Take (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Grenade_TrapHold ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_TrapHold (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Grenade_Trap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_Trap (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Grenade_TrapTick ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_TrapTick ();
}
void VR_Grenade_Meet ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_Meet (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
}
void VR_Grenade_InFlight ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_InFlight (I(OFS_PARM0));
}
void VR_Grenade_Catchable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_Catchable (I(OFS_PARM0));
}
void VR_Grenade_CatchCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_CatchCheck (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Grenade_HandTouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grenade_HandTouch (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Grenade_Released ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Released (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Grenade_Cue ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Cue (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Grenade_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_Grenade_Think ();
	QCPP_DONEG();
}
void VR_HandGrenade_Ammo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_Ammo (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_HandGrenade_MaxAmmo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_MaxAmmo (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_HandGrenade_AmmoBack ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_AmmoBack (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_HandGrenade_WantsMulti ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_WantsMulti (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrenade_Armed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_Armed (I(OFS_PARM0));
}
void VR_HandGrenade_Unarmed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_Unarmed (I(OFS_PARM0));
}
void VR_HandGrenade_AtPouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_AtPouch (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrenade_Haptic ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_Haptic (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_HandGrenade_AmmoChanged ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_AmmoChanged (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HandGrenade_Model ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HandGrenade_Model (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrenade_Look ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_Look (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HandGrenade_GoLive ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_GoLive (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HandGrenade_Arm ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_Arm (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_HandGrenade_Make ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HandGrenade_Make (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4));
}
void VR_HandGrenade_Mine ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_Mine (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_HandGrenade_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_Take (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HandGrenade_LetGo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_LetGo (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_HandGrenade_Trigger ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_Trigger (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_HandGrenade_LevelEnd ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_LevelEnd ();
	QCPP_DONEG();
}
void VR_HandGrenade_PouchHandEmpty ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_PouchHandEmpty (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrenade_GrabCandidate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrenade_GrabCandidate (F(OFS_PARM0));
}
void VR_HandGrenade_HandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrenade_HandFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Lob_Clear ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Lob_Clear (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4), I(OFS_PARM5));
}
void VR_Lob_Velocity ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Lob_Velocity (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QSETV(OFS_RETURN, r);
}
void VR_Lob_Aim ()
{
	float *const qg = qcvm->globals;
	qc::VR_Lob_Aim (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
