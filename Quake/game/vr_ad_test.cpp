// vr_ad_test.cpp -- the game code of QuakeC's vr_ad_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/dwell.h"
#include "decls/items.h"
#include "decls/orig_mon_hknight.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int ad_mega_health = 3195;
constexpr int flags = 76;
constexpr int vrbits0 = 343;
constexpr int health = 48;
constexpr int touchinghand = 344;
constexpr int mainhand_hotspot = 214;
constexpr int ad_moditems = 3188;
constexpr int ad_resist_nails = 3622;
constexpr int ad_classtype = 3226;
constexpr int wi_adup = 716;
constexpr int spawnflags = 89;
constexpr int enemy = 75;
constexpr int weapon = 50;
constexpr int count = 527;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int speed = 470;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_run = 3025;
constexpr int takedamage = 59;
constexpr int air_finished = 493;
constexpr int velocity = 16;
constexpr int ideal_yaw = 85;
constexpr int mdl = 496;
constexpr int skin = 31;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_rockets = 3623;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int getsurfacenearpoint = 9673;
constexpr int getsurfacetexture = 9674;
constexpr int pointcontents = 36;
constexpr int strncasecmp = 9679;
constexpr int bitshift = 9663;
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
constexpr int te_explosion2 = 9681;
constexpr int te_particlerain = 9682;
constexpr int te_particlesnow = 9683;
constexpr int addstat = 9662;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int vectoyaw = 12;
constexpr int find = 17;
constexpr int localcmd = 39;
} // namespace qb
} // namespace

namespace qc
{

// vr_ad_test.qc:22
int AD_TestSpawn (int xClass, int xSpawn, glm::vec3 xAt)
{
	QCPP_ENTERF(19532, 2);
	int os, e;
	// entity os = self;
	os = G->self;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = xClass;
	QSETI(e, fld::classname, 621860, xClass);
	// setorigin(e, xAt);
	QBUILTIN(qb::setorigin, e, xAt);
	// self = e;
	G->self = e;
	// xSpawn();
	QCALLD(xSpawn);
	// self = os;
	G->self = os;
	// return e;
	return QRET(e);
}

// vr_ad_test.qc:35
void AD_TestTouch (int e, int p)
{
	QCPP_ENTERF(19533, 6);
	int os, oo;
	// entity os = self, oo = other;
	os = G->self;
	oo = G->other;
	// self = e;
	G->self = e;
	// other = p;
	G->other = p;
	// e.ad_touch2();
	QCALLD(E(e)->ad_touch2);
	// self = os;
	G->self = os;
	// other = oo;
	G->other = oo;
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_test.qc:44
void AD_TestPelletPain (int, int, float)
{
	QCPP_ENTERF(19534, 1);
	// void(entity inflictor, entity attacker, float damage) AD_TestPelletPain = {};
	QCPP_LEAVE(); return;
}

// vr_ad_test.qc:48
void AD_TestPelletReport ()
{
	QCPP_ENTERF(19535, 10);
	// 10000 - self.enemy.health, self.enemy.model));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70449, "adhits: wid %g distance %g damage %g model %s\n"), E(G->self)->weapon, E(G->self)->speed, 10000.0f - E(E(G->self)->enemy)->health, QF(E(E(G->self)->enemy)->model)));
	// remove(self.enemy);
	QBUILTIN(qb::remove, QF(E(G->self)->enemy));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_test.qc:57
void AD_MenuAmmoReport ()
{
	QCPP_ENTERF(19536, 8);
	int box;
	// entity box = self.enemy;
	box = E(G->self)->enemy;
	// self.weapon, self.count, box.model, box.aflag, box.vr_rigid));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70450, "admenu-ammo: kind %g big %g model %s count %g rigid %g\n"), E(G->self)->weapon, E(G->self)->count, QF(E(box)->model), E(box)->aflag, E(box)->vr_rigid));
	// bprint(sprintf("admenu-box: bounds %v..%v origin %v\n", box.mins, box.maxs, box.origin));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70451, "admenu-box: bounds %v..%v origin %v\n"), E(box)->mins, E(box)->maxs, E(box)->origin));
	// remove(box);
	QBUILTIN(qb::remove, box);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_test.qc:74
void AD_HealthItemsTest (float request, int p)
{
	QCPP_ENTERF(19537, 4);
	float clip, savedbits, savedhotspot, savedflags, k, eligible, amount, held, t0;
	int os, oo, e, ternary, a;
	// entity os = self, oo = other;
	os = G->self;
	oo = G->other;
	// if(request == 142)
	if (request == 142.0f)
	{
		// p.ad_mega_health = 0;
		QSETF(p, fld::ad_mega_health, 621922, 0.0f);
		// bprint(sprintf("adhealth: cap cleared %g health %g\n", p.ad_mega_health, p.health));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70452, "adhealth: cap cleared %g health %g\n"), E(p)->ad_mega_health, E(p)->health));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 144)
	if (request == 144.0f)
	{
		// float clip = VRGetEntWeaponClip(p, cVR_MainHand);
		clip = qc::VRGetEntWeaponClip(p, G->TRUE_);
		// vr_ad_test_clip, clip, clip < vr_ad_test_clip, p.origin_z - vr_ad_test_z, p.health, p.deadflag));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70453, "adhealth: after attack and jump: clip %g -> %g (fired %g), r..."), G->vr_ad_test_clip, clip, float(clip < G->vr_ad_test_clip), E(p)->origin.z - G->vr_ad_test_z, E(p)->health, E(p)->deadflag));
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint(sprintf("adhealth: cap now %g (Quake VR's %g)\n", p.ad_mega_health, VR_MegaHealthCap(p)));
	F(OFS_RETURN) = qc::VR_MegaHealthCap(p);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70454, "adhealth: cap now %g (Quake VR's %g)\n"), E(p)->ad_mega_health, F(OFS_RETURN)));
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// float savedbits = p.vrbits0, savedhotspot = p.mainhand_hotspot, savedflags = p.flags;
	savedbits = E(p)->vrbits0;
	savedhotspot = E(p)->mainhand_hotspot;
	savedflags = E(p)->flags;
	// p.flags -= p.flags & FL_NOTARGET;
	t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	QSETF(p, fld::flags, 621968, t0);
	// p.vrbits0 |= QVR_VRBITS0_HANDSTRACKED;
	QSETF(p, fld::vrbits0, 621972, (float)((int)E(p)->vrbits0 | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	// float k = 0;
	k = 0.0f;
	// while(k < 2)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(k < 2.0f)) break;
		// entity e = spawn();
		e = QBUILTINI(qb::spawn);
		// e.classname = k == 0 ? "item_healthvial" : "item_healthgem";
		if (k == 0.0f)
		{
			ternary = QSTR(70455, "item_healthvial");
		}
		else
		{
			ternary = QSTR(70456, "item_healthgem");
		}
		QSETI(e, fld::classname, 621984, ternary);
		// setorigin(e, p.origin + v_forward * 48);
		QBUILTIN(qb::setorigin, e, E(p)->origin + (G->v_forward * 48.0f));
		// self = e;
		G->self = e;
		// if(k == 0) item_healthvial(); else item_healthgem();
		if (k == 0.0f)
		{
			qc::item_healthvial();
		}
		else
		{
			qc::item_healthgem();
			// VRPlaceItemNow();
		}
		qc::VRPlaceItemNow();
		// self = p;
		G->self = p;
		// float eligible = VR_Forcegrab_IsEligible(e);
		eligible = qc::VR_Forcegrab_IsEligible(e);
		// float amount = e.healamount;
		amount = E(e)->healamount;
		// e.size));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70457, "adhealth: %s drawn x%g (model_scale %v), box %v\n"), QF(E(e)->classname), E(e)->vr_pickup_scale, E(e)->model_scale, E(e)->size));
		// p.health = 50;
		QSETF(p, fld::health, 622012, 50.0f);
		// setorigin(e, VRGetEntHandPos(p, cVR_MainHand));
		QBUILTIN(qb::setorigin, e, (E(p)->handpos * 1.0f) + (E(p)->offhandpos * 0.0f));
		// p.touchinghand = cVR_MainHand;
		QSETF(p, fld::touchinghand, 622022, G->TRUE_);
		// VRSetMainHandGrabbingBit(p, TRUE); VRSetMainHandPrevGrabbingBit(p, FALSE);
		qc::VRSetMainHandGrabbingBit(p, G->TRUE_);
		qc::VRSetMainHandPrevGrabbingBit(p, G->cVR_OffHand);
		// forcegrabCatching = TRUE;
		G->forcegrabCatching = G->TRUE_;
		// self = e; other = p; e.handtouch();
		G->self = e;
		G->other = p;
		QCALLD(E(e)->handtouch);
		// forcegrabCatching = FALSE;
		G->forcegrabCatching = G->cVR_OffHand;
		// float held = VR_Carry_Held(p, cVR_MainHand) == e;
		held = qc::VR_Carry_Held(p, G->TRUE_) == e;
		// VRSetMainHandGrabbingBit(p, FALSE);
		qc::VRSetMainHandGrabbingBit(p, G->cVR_OffHand);
		// p.mainhand_hotspot = QVR_HS_RIGHT_SHOULDER_HOLSTER;
		QSETF(p, fld::mainhand_hotspot, 622043, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self = p; VR_Carry_HandFrame(cVR_MainHand);
		G->self = p;
		qc::VR_Carry_HandFrame(G->TRUE_);
		// e.classname, (e.flags & FL_FORCEGRABBABLE) != 0, eligible, held,
		// p.health, amount, e.model == string_null));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70458, "adhealth: %s grabbable %g eligible %g held %g -> health %g (..."), QF(E(e)->classname), float((float)((int)E(e)->flags & (int)G->FL_FORCEGRABBABLE_) != 0.0f), eligible, held, E(p)->health, amount, float(QCPP_SEQ(E(e)->model, G->string_null))));
		// k = k + 1;
		k = k + 1.0f;
	}
	// }
	// p.mainhand_hotspot = savedhotspot;
	QSETF(p, fld::mainhand_hotspot, 622066, savedhotspot);
	// p.vrbits0 = savedbits;
	QSETF(p, fld::vrbits0, 622068, savedbits);
	// p.flags = savedflags;
	QSETF(p, fld::flags, 622070, savedflags);
	// entity a = AD_TestSpawn("item_healthvial", ad_item_healthvial, p.origin + v_forward * 48);
	a = qc::AD_TestSpawn(QSTR(70455, "item_healthvial"), G->ad_item_healthvial, E(p)->origin + (G->v_forward * 48.0f));
	// p.health = 50;
	QSETF(p, fld::health, 622080, 50.0f);
	// AD_TestTouch(a, p);
	qc::AD_TestTouch(a, p);
	// bprint(sprintf("adhealth: AD's own vial: health %g (+%g)\n", p.health, a.healamount));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70459, "adhealth: AD's own vial: health %g (+%g)\n"), E(p)->health, E(a)->healamount));
	// remove(a);
	QBUILTIN(qb::remove, a);
	// p.health = 100;
	QSETF(p, fld::health, 622093, 100.0f);
	// self = p;
	G->self = p;
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, WeaponIdToBaseClipSize(WID_SHOTGUN));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(4.0f);
	qc::VRGiveEntWeapon(p, G->TRUE_, 4.0f, 0.0f, F(OFS_RETURN));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// vr_ad_test_clip = VRGetEntWeaponClip(p, cVR_MainHand);
	G->vr_ad_test_clip = qc::VRGetEntWeaponClip(p, G->TRUE_);
	// vr_ad_test_z = p.origin_z;
	G->vr_ad_test_z = E(p)->origin.z;
	// bprint(sprintf("adhealth: shotgun clip %g at height %g\n", vr_ad_test_clip, vr_ad_test_z));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70460, "adhealth: shotgun clip %g at height %g\n"), G->vr_ad_test_clip, G->vr_ad_test_z));
	// self = os; other = oo;
	G->self = os;
	G->other = oo;
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_test.qc:148
void AD_BuiltinsCheck (int xWhat, float xOk, int xDetail)
{
	QCPP_ENTERF(19538, 2);
	int ternary;
	// if(xOk) vr_adb_pass = vr_adb_pass + 1;
	if (xOk != 0.0f)
	{
		G->vr_adb_pass = G->vr_adb_pass + 1.0f;
		// else vr_adb_fail = vr_adb_fail + 1;
	}
	else
	{
		G->vr_adb_fail = G->vr_adb_fail + 1.0f;
		// bprint(sprintf("adbuiltins: %s %s: %s\n", xOk ? "PASS" : "FAIL", xWhat, xDetail));
	}
	if (xOk != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70461, "adbuiltins: %s %s: %s\n"), ternary, xWhat, xDetail));
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_test.qc:154
void AD_BuiltinsCheckF (int xWhat, float xGot, float xWant)
{
	QCPP_ENTERF(19539, 5);
	float t0;
	// AD_BuiltinsCheck(xWhat, xGot == xWant, sprintf("%g (want %g)", xGot, xWant));
	t0 = xGot == xWant;
	QBUILTIN(qb::sprintf, QSTR(70462, "%g (want %g)"), xGot, xWant);
	qc::AD_BuiltinsCheck(xWhat, t0, QI(F(OFS_RETURN)));
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_test.qc:160
int AD_BuiltinsSurface (int xWhat, glm::vec3 xFrom, glm::vec3 xDir, int p)
{
	QCPP_ENTERF(19540, 7);
	float s, sky, t0, t1;
	int tex;
	// traceline(xFrom, xFrom + xDir * 4096, TRUE, p);
	QBUILTIN(qb::traceline, xFrom, xFrom + (xDir * 4096.0f), G->TRUE_, p);
	// float s = getsurfacenearpoint(world, trace_endpos);
	s = QBUILTINF(qb::getsurfacenearpoint, G->world, G->trace_endpos);
	// string tex = getsurfacetexture(world, s);
	tex = QBUILTINI(qb::getsurfacetexture, G->world, s);
	// float sky = pointcontents(trace_endpos + xDir * 2) == CONTENT_SKY;
	QBUILTIN(qb::pointcontents, G->trace_endpos + (xDir * 2.0f));
	sky = F(OFS_RETURN) == G->CONTENT_SKY_;
	// AD_BuiltinsCheck(sprintf("%s surface found", xWhat), s >= 0 && tex != "",
	QBUILTIN(qb::sprintf, QSTR(70463, "%s surface found"), xWhat);
	t1 = F(OFS_RETURN);
	t0 = (s >= 0.0f) && QCPP_SNE(tex, QSTR(53425, ""));
	// sprintf("surface %g \"%s\" at %v (fraction %g)", s, tex, trace_endpos, trace_fraction));
	QBUILTIN(qb::sprintf, QSTR(70464, "surface %g \"%s\" at %v (fraction %g)"), s, tex, G->trace_endpos, G->trace_fraction);
	qc::AD_BuiltinsCheck(QI(t1), t0, QI(F(OFS_RETURN)));
	// AD_BuiltinsCheck(sprintf("%s sky test agrees with pointcontents", xWhat), (strncasecmp(tex, "SKY", 3) == 0) == sky,
	QBUILTIN(qb::sprintf, QSTR(70465, "%s sky test agrees with pointcontents"), xWhat);
	t0 = F(OFS_RETURN);
	t1 = QBUILTINF(qb::strncasecmp, tex, QSTR(66938, "SKY"), 3.0f) == 0.0f;
	t1 = t1 == sky;
	// sprintf("sky contents %g", sky));
	QBUILTIN(qb::sprintf, QSTR(70466, "sky contents %g"), sky);
	qc::AD_BuiltinsCheck(QI(t0), t1, QI(F(OFS_RETURN)));
	// return tex;
	return QRET(tex);
}

// vr_ad_test.qc:173
float AD_BuiltinsShift (float xNumber, float xQuantity)
{
	QCPP_ENTERF(19541, 3);
	// return bitshift(xNumber, xQuantity);
	return QRET(QBUILTINF(qb::bitshift, xNumber, xQuantity));
}

// vr_ad_test.qc:178
void AD_BuiltinsTest (int p)
{
	QCPP_ENTERF(19542, 5);
	float i, s, t0;
	int floor, wall, up, sky;
	glm::vec3 o;
	// vr_adb_pass = vr_adb_fail = 0;
	G->vr_adb_fail = 0.0f;
	G->vr_adb_pass = 0.0f;
	// AD_BuiltinsCheckF("bitshift 1 << 4", AD_BuiltinsShift(1, 4), 16);
	F(OFS_RETURN) = qc::AD_BuiltinsShift(1.0f, 4.0f);
	qc::AD_BuiltinsCheckF(QSTR(70467, "bitshift 1 << 4"), F(OFS_RETURN), 16.0f);
	// AD_BuiltinsCheckF("bitshift 256 >> 4", AD_BuiltinsShift(256, -4), 16);
	F(OFS_RETURN) = qc::AD_BuiltinsShift(256.0f, -4.0f);
	qc::AD_BuiltinsCheckF(QSTR(70468, "bitshift 256 >> 4"), F(OFS_RETURN), 16.0f);
	// AD_BuiltinsCheckF("bitshift -16 >> 2", AD_BuiltinsShift(-16, -2), -4);
	F(OFS_RETURN) = qc::AD_BuiltinsShift(-16.0f, -2.0f);
	qc::AD_BuiltinsCheckF(QSTR(70469, "bitshift -16 >> 2"), F(OFS_RETURN), -4.0f);
	// AD_BuiltinsCheckF("bitshift by 0", AD_BuiltinsShift(3, 0), 3);
	F(OFS_RETURN) = qc::AD_BuiltinsShift(3.0f, 0.0f);
	qc::AD_BuiltinsCheckF(QSTR(70470, "bitshift by 0"), F(OFS_RETURN), 3.0f);
	// AD_BuiltinsCheckF("bitshift 1 << 23", AD_BuiltinsShift(1, 23), 8388608);
	F(OFS_RETURN) = qc::AD_BuiltinsShift(1.0f, 23.0f);
	qc::AD_BuiltinsCheckF(QSTR(70471, "bitshift 1 << 23"), F(OFS_RETURN), 8388608.0f);
	// AD_BuiltinsCheckF("bitshift truncates", AD_BuiltinsShift(5.9, 1), 10);
	F(OFS_RETURN) = qc::AD_BuiltinsShift(5.9000001f, 1.0f);
	qc::AD_BuiltinsCheckF(QSTR(70472, "bitshift truncates"), F(OFS_RETURN), 10.0f);
	// AD_BuiltinsCheckF("bitshift by 40", AD_BuiltinsShift(1, 40), 0);
	F(OFS_RETURN) = qc::AD_BuiltinsShift(1.0f, 40.0f);
	qc::AD_BuiltinsCheckF(QSTR(70474, "bitshift by 40"), F(OFS_RETURN), 0.0f);
	// AD_BuiltinsCheckF("bitshift -1 >> 40", AD_BuiltinsShift(-1, -40), -1);
	F(OFS_RETURN) = qc::AD_BuiltinsShift(-1.0f, -40.0f);
	qc::AD_BuiltinsCheckF(QSTR(70475, "bitshift -1 >> 40"), F(OFS_RETURN), -1.0f);
	// AD_BuiltinsCheckF("strncasecmp sky1 / SKY 3", strncasecmp("sky1", "SKY", 3), 0);
	QBUILTIN(qb::strncasecmp, QSTR(70477, "sky1"), QSTR(66938, "SKY"), 3.0f);
	qc::AD_BuiltinsCheckF(QSTR(70476, "strncasecmp sky1 / SKY 3"), F(OFS_RETURN), 0.0f);
	// AD_BuiltinsCheckF("strncasecmp skz / sky 3", strncasecmp("skz", "sky", 3), 1);
	QBUILTIN(qb::strncasecmp, QSTR(70479, "skz"), QSTR(70480, "sky"), 3.0f);
	qc::AD_BuiltinsCheckF(QSTR(70478, "strncasecmp skz / sky 3"), F(OFS_RETURN), 1.0f);
	// AD_BuiltinsCheckF("strncasecmp abc / abd 2", strncasecmp("abc", "abd", 2), 0);
	QBUILTIN(qb::strncasecmp, QSTR(55054, "abc"), QSTR(70482, "abd"), 2.0f);
	qc::AD_BuiltinsCheckF(QSTR(70481, "strncasecmp abc / abd 2"), F(OFS_RETURN), 0.0f);
	// AD_BuiltinsCheckF("strncasecmp abc / abd 3", strncasecmp("abc", "abd", 3), -1);
	QBUILTIN(qb::strncasecmp, QSTR(55054, "abc"), QSTR(70482, "abd"), 3.0f);
	qc::AD_BuiltinsCheckF(QSTR(70483, "strncasecmp abc / abd 3"), F(OFS_RETURN), -1.0f);
	// AD_BuiltinsCheckF("strncasecmp ab / abc 3", strncasecmp("ab", "abc", 3), -1);
	QBUILTIN(qb::strncasecmp, QSTR(58840, "ab"), QSTR(55054, "abc"), 3.0f);
	qc::AD_BuiltinsCheckF(QSTR(70484, "strncasecmp ab / abc 3"), F(OFS_RETURN), -1.0f);
	// AD_BuiltinsCheckF("strncasecmp len 0", strncasecmp("a", "b", 0), 0);
	QBUILTIN(qb::strncasecmp, QSTR(55407, "a"), QSTR(55408, "b"), 0.0f);
	qc::AD_BuiltinsCheckF(QSTR(70485, "strncasecmp len 0"), F(OFS_RETURN), 0.0f);
	// AD_BuiltinsCheckF("strncasecmp empty / empty", strncasecmp("", "", 3), 0);
	QBUILTIN(qb::strncasecmp, QSTR(53425, ""), QSTR(53425, ""), 3.0f);
	qc::AD_BuiltinsCheckF(QSTR(70486, "strncasecmp empty / empty"), F(OFS_RETURN), 0.0f);
	// AD_BuiltinsCheckF("strncasecmp *water / sky", strncasecmp("*water1", "SKY", 3), -1);
	QBUILTIN(qb::strncasecmp, QSTR(70488, "*water1"), QSTR(66938, "SKY"), 3.0f);
	qc::AD_BuiltinsCheckF(QSTR(70487, "strncasecmp *water / sky"), F(OFS_RETURN), -1.0f);
	// AD_BuiltinsCheckF("particleeffectnum TE_EXPLOSION", particleeffectnum("TE_EXPLOSION"), 1);
	QBUILTIN(qb::particleeffectnum, QSTR(67467, "TE_EXPLOSION"));
	qc::AD_BuiltinsCheckF(QSTR(70489, "particleeffectnum TE_EXPLOSION"), F(OFS_RETURN), 1.0f);
	// AD_BuiltinsCheckF("particleeffectnum te_teleport", particleeffectnum("te_teleport"), 8);
	QBUILTIN(qb::particleeffectnum, QSTR(70491, "te_teleport"));
	qc::AD_BuiltinsCheckF(QSTR(70490, "particleeffectnum te_teleport"), F(OFS_RETURN), 8.0f);
	// AD_BuiltinsCheckF("particleeffectnum TE_PLASMA (AD's effectinfo)", particleeffectnum("TE_PLASMA"), 0);
	QBUILTIN(qb::particleeffectnum, QSTR(67468, "TE_PLASMA"));
	qc::AD_BuiltinsCheckF(QSTR(70492, "particleeffectnum TE_PLASMA (AD's effectinfo)"), F(OFS_RETURN), 0.0f);
	// AD_BuiltinsCheckF("particleeffectnum empty", particleeffectnum(""), 0);
	QBUILTIN(qb::particleeffectnum, QSTR(53425, ""));
	qc::AD_BuiltinsCheckF(QSTR(70493, "particleeffectnum empty"), F(OFS_RETURN), 0.0f);
	// vector o = p.origin + '0 0 64';
	o = E(p)->origin + glm::vec3(0.0f, 0.0f, 64.0f);
	// for(i = 0; i <= 9; i++) pointparticles(i, o, '0 0 1', 2);
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i <= 9.0f)) break;
		QBUILTIN(qb::pointparticles, i, o, glm::vec3(0.0f, 0.0f, 1.0f), 2.0f);
		i = i + 1.0f;
	}
	// pointparticles(particleeffectnum("TE_GUNSHOT"), o);
	QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, QSTR(70494, "TE_GUNSHOT")), o);
	// pointparticles(particleeffectnum("TE_SPIKE"), o, '0 0 0', 0);
	QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, QSTR(70495, "TE_SPIKE")), o, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f);
	// te_explosion2(o, 192, 8);
	QBUILTIN(qb::te_explosion2, o, 192.0f, 8.0f);
	// te_explosion2(o, 192, 0);
	QBUILTIN(qb::te_explosion2, o, 192.0f, 0.0f);
	// te_particlerain(o - '64 64 64', o + '64 64 64', '0 0 -800', 100, 15);
	QBUILTIN(qb::te_particlerain, o - glm::vec3(64.0f, 64.0f, 64.0f), o + glm::vec3(64.0f, 64.0f, 64.0f), glm::vec3(0.0f, 0.0f, -800.0f), 100.0f, 15.0f);
	// te_particlesnow(o - '64 64 64', o + '64 64 64', '0 0 -40', 100, 15);
	QBUILTIN(qb::te_particlesnow, o - glm::vec3(64.0f, 64.0f, 64.0f), o + glm::vec3(64.0f, 64.0f, 64.0f), glm::vec3(0.0f, 0.0f, -40.0f), 100.0f, 15.0f);
	// addstat(-1, ad_EV_FLOAT, ad_moditems);
	QBUILTIN(qb::addstat, -1.0f, G->VR_ATT_DAGGER_, fld::ad_moditems);
	// AD_BuiltinsCheck("effects sent", TRUE, "pointparticles 0-9, te_explosion2, te_particlerain/snow, addstat");
	qc::AD_BuiltinsCheck(QSTR(70499, "effects sent"), G->TRUE_, QSTR(70500, "pointparticles 0-9, te_explosion2, te_particlerain/snow, add..."));
	// makevectors([0, p.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// string floor = AD_BuiltinsSurface("floor", p.origin, '0 0 -1', p);
	floor = qc::AD_BuiltinsSurface(QSTR(61084, "floor"), E(p)->origin, glm::vec3(0.0f, 0.0f, -1.0f), p);
	// string wall = AD_BuiltinsSurface("wall", p.origin, v_forward, p);
	wall = qc::AD_BuiltinsSurface(QSTR(61087, "wall"), E(p)->origin, G->v_forward, p);
	// string up = AD_BuiltinsSurface("up", p.origin, '0 0 1', p);
	up = qc::AD_BuiltinsSurface(QSTR(54791, "up"), E(p)->origin, glm::vec3(0.0f, 0.0f, 1.0f), p);
	// if(mapname == "e1m1") // (the faces a brute-force search of e1m1.bsp finds nearest: 5048, 4024, 5036)
	if (QCPP_SEQ(G->mapname, QSTR(56156, "e1m1")))
	{
		// AD_BuiltinsCheck("e1m1 floor texture", floor == "+0slipbot", floor);
		qc::AD_BuiltinsCheck(QSTR(70501, "e1m1 floor texture"), float(QCPP_SEQ(floor, QSTR(70502, "+0slipbot"))), floor);
		// AD_BuiltinsCheck("e1m1 wall texture", wall == "tech08_1", wall);
		qc::AD_BuiltinsCheck(QSTR(70503, "e1m1 wall texture"), float(QCPP_SEQ(wall, QSTR(70504, "tech08_1"))), wall);
		// AD_BuiltinsCheck("e1m1 up texture", up == "tech04_3", up);
		qc::AD_BuiltinsCheck(QSTR(70505, "e1m1 up texture"), float(QCPP_SEQ(up, QSTR(70506, "tech04_3"))), up);
		// float s = getsurfacenearpoint(world, '160 2824 236');
		s = QBUILTINF(qb::getsurfacenearpoint, G->world, glm::vec3(160.0f, 2824.0f, 236.0f));
		// string sky = getsurfacetexture(world, s);
		sky = QBUILTINI(qb::getsurfacetexture, G->world, s);
		// AD_BuiltinsCheck("e1m1 sky face", s == 335 && strncasecmp(sky, "SKY", 3) == 0, sprintf("surface %g \"%s\"", s, sky));
		t0 = s == 335.0f && QBUILTINF(qb::strncasecmp, sky, QSTR(66938, "SKY"), 3.0f) == 0.0f;
		QBUILTIN(qb::sprintf, QSTR(70512, "surface %g \"%s\""), s, sky);
		qc::AD_BuiltinsCheck(QSTR(70510, "e1m1 sky face"), t0, QI(F(OFS_RETURN)));
	}
	// AD_BuiltinsCheckF("getsurfacenearpoint on the player (no brush model)", getsurfacenearpoint(p, p.origin), -1);
	QBUILTIN(qb::getsurfacenearpoint, p, E(p)->origin);
	qc::AD_BuiltinsCheckF(QSTR(70513, "getsurfacenearpoint on the player (no brush model)"), F(OFS_RETURN), -1.0f);
	// AD_BuiltinsCheck("getsurfacetexture -1", getsurfacetexture(world, -1) == "", getsurfacetexture(world, -1));
	t0 = QCPP_SEQ(QBUILTINI(qb::getsurfacetexture, G->world, -1.0f), QSTR(53425, ""));
	QBUILTIN(qb::getsurfacetexture, G->world, -1.0f);
	qc::AD_BuiltinsCheck(QSTR(70514, "getsurfacetexture -1"), t0, QI(F(OFS_RETURN)));
	// AD_BuiltinsCheck("getsurfacetexture past the last", getsurfacetexture(world, 1000000) == "", getsurfacetexture(world, 1000000));
	t0 = QCPP_SEQ(QBUILTINI(qb::getsurfacetexture, G->world, 1000000.0f), QSTR(53425, ""));
	QBUILTIN(qb::getsurfacetexture, G->world, 1000000.0f);
	qc::AD_BuiltinsCheck(QSTR(70515, "getsurfacetexture past the last"), t0, QI(F(OFS_RETURN)));
	// bprint(sprintf("adbuiltins: %d passed, %d failed\n", vr_adb_pass, vr_adb_fail));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70516, "adbuiltins: %d passed, %d failed\n"), G->vr_adb_pass, G->vr_adb_fail));
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_test.qc:237
void AD_RulesTest (float request, int p)
{
	QCPP_ENTERF(19543, 4);
	float kind, big, wid, ternary, ternary_77515, distance, ternary_77525, ternary_77526, ternary_77527, scope, wid_77541, h0, a0, beltHealth, beltArmor, beltPush, bareHealth, air, jump1, jump2, h, dShot, dNail, dBlow, dRocket, dBolt, adOne, ourOne, axe, s4, e4, n_77583, t0, t1, t2, t3, t4, t5, t6, t7;
	int os, mainBefore, offBefore, standIn, upInst, box, report, g_, report_77524, g1, k1, k2, r1, offModel, model, boom, n, k, pyro, claw, g__77568, nail, rocket, standIn_77577, first, l, mon, item, art;
	glm::vec3 ahead, dir, muzzle, ternary_77528, at, sg, ssg, v0, flat, mid, v0_77595;
	// if(request >= 142 && request <= 144) { AD_HealthItemsTest(request, p); return; } // AD's health vials and gems
	if ((request >= 142.0f) && (request <= 144.0f))
	{
		qc::AD_HealthItemsTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 61 && request <= 64) { AD_WorldTest(request, p); return; } // AD support
	if ((request >= 61.0f) && (request <= 64.0f))
	{
		qc::AD_WorldTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 150 && request <= 164) { AD_GunTest(request, p); return; } // the fuelled guns' tanks lying about: vr_ad_enemyguns_test.qc (161-164: bursting)
	if ((request >= 150.0f) && (request <= 164.0f))
	{
		qc::AD_GunTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 191 && request <= 197) { AD_GunTest(request, p); return; } // the hose cut: vr_ad_enemyguns_test.qc
	if ((request >= 191.0f) && (request <= 197.0f))
	{
		qc::AD_GunTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request == 184) { AD_GunTest(request, p); return; } // the crossbow in your main hand: vr_ad_enemyguns_test.qc
	if (request == 184.0f)
	{
		qc::AD_GunTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request == 200) { DW_BossTest(p); return; } // the map's Dwell boss fought through its phases: dwell/dw_test.qc
	if (request == 200.0f)
	{
		qc::DW_BossTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 201 && request <= 208) { DW_WeaponsTest(p, request); return; } // Dwell's weapons kept and fired, their models: dwell/dw_test.qc
	if ((request >= 201.0f) && (request <= 208.0f))
	{
		qc::DW_WeaponsTest(p, request);
		QCPP_LEAVE(); return;
	}
	// if(request == 210) { DW_RingHitTest(p); return; } // the Sculptor's ring hit, its hole not: dwell/dw_test.qc
	if (request == 210.0f)
	{
		qc::DW_RingHitTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 215) { DW_KamiTest(p); return; } // the Kamikaze chases, bursts near, its explosion drawn: dwell/dw_test.qc
	if (request == 215.0f)
	{
		qc::DW_KamiTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 217) { DW_LanceTest(p); return; } // the Crystal Lance as a lance, and as the pistol: dwell/dw_test.qc
	if (request == 217.0f)
	{
		qc::DW_LanceTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 224) { DW_ChargeTest(p); return; } // the Crystal Lance's charged shot: dwell/dw_test.qc
	if (request == 224.0f)
	{
		qc::DW_ChargeTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 225) { DW_PushTest(p); return; } // the Crystal Lance's beam moves a crate and a ragdoll: dwell/dw_test.qc
	if (request == 225.0f)
	{
		qc::DW_PushTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 226) { DW_CoexistTest(p); return; } // the Crystal Lance and AD's Plasma Gun side by side: dwell/dw_test.qc
	if (request == 226.0f)
	{
		qc::DW_CoexistTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 235) { WeaponIdentTest(p); return; } // weaponident: every pair of weapons sharing a weapon id stays itself
	if (request == 235.0f)
	{
		qc::WeaponIdentTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 236) { WeaponIdentLay(p); return; } // weaponident's aid: every weapon sharing a weapon id laid for him
	if (request == 236.0f)
	{
		qc::WeaponIdentLay(p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 231 && request <= 234) { DW_OwnedTests(p, request); return; } // variants owned per player: dwell/dw_test.qc
	if ((request >= 231.0f) && (request <= 234.0f))
	{
		qc::DW_OwnedTests(p, request);
		QCPP_LEAVE(); return;
	}
	// if(request == 218) { DW_RotaryTest(p); return; } // the Rotary Shotgun as a gauntlet, its shell port: dwell/dw_test.qc
	if (request == 218.0f)
	{
		qc::DW_RotaryTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 216) { DW_StuckTest(p); return; } // d2end: the Sculptor puts a player out of its box: dwell/dw_test.qc
	if (request == 216.0f)
	{
		qc::DW_StuckTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 214) { DW_GateTest(p); return; } // Dwell's start: runes placed open walkable gates: dwell/dw_test.qc
	if (request == 214.0f)
	{
		qc::DW_GateTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 213) { DW_PickupTest(p); return; } // Dwell's pickups taken, the toolgun's Dwell and bloody props: dwell/dw_test.qc
	if (request == 213.0f)
	{
		qc::DW_PickupTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 211) { VR_Quoth_Test(p); return; } // Quoth's targetname2 and spawners: vr_quoth_test.qc
	if (request == 211.0f)
	{
		qc::VR_Quoth_Test(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 212) { VR_Quoth_Play(p); return; } // a Quoth map's flow driven to its last stage: vr_quoth_test.qc
	if (request == 212.0f)
	{
		qc::VR_Quoth_Play(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 223) { VR_Quoth_FieldTest(p); return; } // kellbase1's energy field: drawn, monsters keep off it: vr_quoth_test.qc
	if (request == 223.0f)
	{
		qc::VR_Quoth_FieldTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 219) { VR_HUM_Test(p); return; } // AD's and Quoth's humanoid variants armed, their looks: vr_humrepl_test.qc
	if (request == 219.0f)
	{
		qc::VR_HUM_Test(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 220) { VR_HUM_Census(); return; } // the map's variants census (one line): vr_humrepl_test.qc
	if (request == 220.0f)
	{
		qc::VR_HUM_Census();
		QCPP_LEAVE(); return;
	}
	// if(request == 221) { VR_HUM_Lineup(p); return; } // a row of armed humanoids, one per recolour (scratch1 the row): vr_humrepl_test.qc
	if (request == 221.0f)
	{
		qc::VR_HUM_Lineup(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 222) { VR_HUM_Overlay(p); return; } // an AD humanoid model beside and over its nearest armed row's (scratch1 the pair): vr_humrepl_test.qc
	if (request == 222.0f)
	{
		qc::VR_HUM_Overlay(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 209) { VR_RN_Test(p); return; } // the ruleset's numbers through our touches: vr_rules_test.qc
	if (request == 209.0f)
	{
		qc::VR_RN_Test(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 199) { VR_Rules_PathCornerTest(p); return; } // our monsters on AD's and Copper's path_corners, the th_* guard: vr_rules_test.qc
	if (request == 199.0f)
	{
		qc::VR_Rules_PathCornerTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request == 183) { AD_PelletMatTest(p); return; } // AD's projectile pellets into a tank, a crate, a grunt: vr_ad_shots_test.qc
	if (request == 183.0f)
	{
		qc::AD_PelletMatTest(p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 175 && request <= 182) { AD_GunTest(request, p); return; } // the tanks' burst field, armed monsters' tanks (182: their loops on death), no blood:
	if ((request >= 175.0f) && (request <= 182.0f))
	{
		qc::AD_GunTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 70 && request <= 102) { AD_GunTest(request, p); return; } // AD guns: vr_ad_enemyguns.qc (102: Freddie gibbed drops his super nailgun; 91: the fla
	if ((request >= 70.0f) && (request <= 102.0f))
	{
		qc::AD_GunTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 110 && request <= 129) { AD_MeleeTest(request, p); return; } // AD melee weapons: vr_ad_melee.qc (126 the fury's curve, 127 the holsters, 128-129 
	if ((request >= 110.0f) && (request <= 129.0f))
	{
		qc::AD_MeleeTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 131 && request <= 139) { AD_MeleeTest(request, p); return; } // the four monster swords: vr_ad_melee.qc (131-134 killed and swung, 135 the holster
	if ((request >= 131.0f) && (request <= 139.0f))
	{
		qc::AD_MeleeTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 145 && request <= 147) { AD_MeleeTest(request, p); return; } // the death sergeant's flail: vr_ad_melee.qc (145 killed and taken, 146 in the main 
	if ((request >= 145.0f) && (request <= 147.0f))
	{
		qc::AD_MeleeTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 165 && request <= 170) { AD_MeleeTest(request, p); return; } // the flail lying about with its head: vr_ad_melee.qc VR_FlailHead_Test
	if ((request >= 165.0f) && (request <= 170.0f))
	{
		qc::AD_MeleeTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 171 && request <= 174) { AD_MeleeTest(request, p); return; } // flatparry2: the fury's, the judicator's sword, the hammer, the mace alone in the m
	if ((request >= 171.0f) && (request <= 174.0f))
	{
		qc::AD_MeleeTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if((request >= 103 && request <= 106) || request == 140 || request == 141 || request == 148 || request == 149) { AD_UpgradesTest(request, p); return; } // the u
	t0 = (request >= 103.0f) && (request <= 106.0f);
	t0 = t0 || (request == 140.0f);
	t0 = t0 || (request == 141.0f);
	t0 = t0 || (request == 148.0f);
	if (t0 || (request == 149.0f))
	{
		qc::AD_UpgradesTest(request, p);
		QCPP_LEAVE(); return;
	}
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// vector ahead = p.origin + v_forward * 64;
	ahead = E(p)->origin + (G->v_forward * 64.0f);
	// entity os = self;
	os = G->self;
	// if(request == 66)
	if (request == 66.0f)
	{
		// ad_trig_skybox = "adgreensky";
		G->ad_trig_skybox = QSTR(70517, "adgreensky");
		// VR_AD_Skybox(p);
		qc::VR_AD_Skybox(p);
		// VR_AD_SkyFog(p, 0.3);
		qc::VR_AD_SkyFog(p, 0.300000012f);
		// bprint(sprintf("adrules: sky %s sent %g, sky fog field %g\n", ad_trig_skybox, vr_ad_skysent, p.vr_ad_skyfog));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70518, "adrules: sky %s sent %g, sky fog field %g\n"), G->ad_trig_skybox, G->vr_ad_skysent, E(p)->vr_ad_skyfog));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 65)
	if (request == 65.0f)
	{
		// string mainBefore = p.weaponmodel, offBefore = p.weaponmodel2;
		mainBefore = E(p)->weaponmodel;
		offBefore = E(p)->weaponmodel2;
		// entity standIn = spawn();
		standIn = QBUILTINI(qb::spawn);
		// standIn.ad_moditems = ad_IT_UPGRADE_AXE | ad_IT_UPGRADE_SSG | ad_IT_UPGRADE_LG;
		QSETF(standIn, fld::ad_moditems, 622764, 4162.0f);
		// standIn.ad_resist_nails = 0.5;
		QSETF(standIn, fld::ad_resist_nails, 622766, 0.5f);
		// standIn.ad_classtype = ad_CT_MONARMY;
		QSETF(standIn, fld::ad_classtype, 622768, G->VR_DUMMY_HEALTH_);
		// standIn.flags = FL_MONSTER;
		QSETF(standIn, fld::flags, 622770, G->FL_MONSTER_);
		// entity upInst = spawn(); // (an axe's record with the Shadow Axe: the upgrades are the weapons')
		upInst = QBUILTINI(qb::spawn);
		// upInst.wi_adup = ad_IT_UPGRADE_AXE;
		QSETF(upInst, fld::wi_adup, 622774, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// AD_Rules(), cvar_hget(cvarh_vr_ad_mounted), VR_AD_FeatureScope(cvar_hget(cvarh_vr_ad_ammo_models)),
		F(OFS_RETURN) = qc::AD_Rules();
		t0 = F(OFS_RETURN);
		t1 = qbi::cvar_hget(G->cvarh_vr_ad_mounted);
		F(OFS_RETURN) = qc::VR_AD_FeatureScope(qbi::cvar_hget(G->cvarh_vr_ad_ammo_models));
		// VR_AD_FeatureScope(cvar_hget(cvarh_vr_ad_resistance)), VR_AD_FeatureScope(AD_UpgradeScope()), AD_ProjectileRules()));
		t2 = F(OFS_RETURN);
		t3 = qc::VR_AD_FeatureScope(qbi::cvar_hget(G->cvarh_vr_ad_resistance));
		t4 = qc::VR_AD_FeatureScope(qc::AD_UpgradeScope());
		F(OFS_RETURN) = qc::AD_ProjectileRules();
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70519, "admenu: map %g mounted %g ammo %g resistance %g upgrades %g ..."), t0, t1, t2, t3, t4, F(OFS_RETURN)));
		// bprint(sprintf("admenu-speed: player %g enemy %g\n", cvar_hget(cvarh_vr_ad_pellet_speed), VR_AD_PelletSpeed(standIn, 1000)));
		t0 = qbi::cvar_hget(G->cvarh_vr_ad_pellet_speed);
		F(OFS_RETURN) = qc::VR_AD_PelletSpeed(standIn, 1000.0f);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70520, "admenu-speed: player %g enemy %g\n"), t0, F(OFS_RETURN)));
		// bprint(sprintf("admenu-rules: resist %g importedDamage %g upgrade %g\n", AD_Resists(standIn),
		F(OFS_RETURN) = qc::AD_Resists(standIn);
		// ad_Resist_Damage(standIn, ad_IT_NAILS, 10), AD_WeaponUpgraded(standIn, upInst, ad_IT_UPGRADE_AXE)));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::ad_Resist_Damage(standIn, G->FL_ONGROUND_, 10.0f);
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::AD_WeaponUpgraded(standIn, upInst, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70521, "admenu-rules: resist %g importedDamage %g upgrade %g\n"), t0, t1, F(OFS_RETURN)));
		// remove(standIn);
		QBUILTIN(qb::remove, standIn);
		// remove(upInst);
		QBUILTIN(qb::remove, upInst);
		// float kind = 0;
		kind = 0.0f;
		// while(kind < 4)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(kind < 4.0f)) break;
			// float big = 0;
			big = 0.0f;
			// while(big < 2)
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(big < 2.0f)) break;
				// entity box = spawn();
				box = QBUILTINI(qb::spawn);
				// self = box;
				G->self = box;
				// box.spawnflags = big;
				QSETF(box, fld::spawnflags, 622850, big);
				// setorigin(box, p.origin + '0 0 64'); // The player's verified floor; narrow AD corridors cannot fit a sideways row.
				QBUILTIN(qb::setorigin, box, E(p)->origin + glm::vec3(0.0f, 0.0f, 64.0f));
				// if(kind == 0) item_shells();
				switch (qcpp_case(kind))
				{
				case 0:
					qc::item_shells();
					// else if(kind == 1) item_spikes();
					break;
				case 1:
					qc::item_spikes();
					// else if(kind == 2) item_rockets();
					break;
				case 2:
					qc::item_rockets();
					// else item_cells();
					break;
				default:
					qc::item_cells();
					// entity report = spawn();
					break;
				}
				report = QBUILTINI(qb::spawn);
				// report.enemy = box;
				QSETI(report, fld::enemy, 622872, box);
				// report.weapon = kind;
				QSETF(report, fld::weapon, 622874, kind);
				// report.count = big;
				QSETF(report, fld::count, 622876, big);
				// report.think = AD_MenuAmmoReport;
				QSETI(report, fld::think, 622878, G->AD_MenuAmmoReport);
				// report.nextthink = time + 0.9;
				QSETF(report, fld::nextthink, 622881, G->time + 0.899999976f);
				// big = big + 1;
				big = big + 1.0f;
			}
			// }
			// kind = kind + 1;
			kind = kind + 1.0f;
		}
		// }
		// self = os;
		G->self = os;
		// bprint(sprintf("admenu-hands: main %g off %g %s %s\n", p.weaponmodel == mainBefore,
		// p.weaponmodel2 == offBefore, p.weaponmodel, p.weaponmodel2));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70522, "admenu-hands: main %g off %g %s %s\n"), float(QCPP_SEQ(E(p)->weaponmodel, mainBefore)), float(QCPP_SEQ(E(p)->weaponmodel2, offBefore)), QF(E(p)->weaponmodel), QF(E(p)->weaponmodel2)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 130) { AD_ProjHitTest(request, p); return; } // every projectile's one path: vr_projhit_test.qc
	if (request == 130.0f)
	{
		qc::AD_ProjHitTest(request, p);
		QCPP_LEAVE(); return;
	}
	// if(request >= 50 && request <= 60)
	if ((request >= 50.0f) && (request <= 60.0f))
	{
		// AD_ShotsTest(request, p);
		qc::AD_ShotsTest(request, p);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request >= 40 && request <= 42)
	if ((request >= 40.0f) && (request <= 42.0f))
	{
		// self = p;
		G->self = p;
		// float wid = request == 40 ? WID_SHOTGUN : (request == 41 ? WID_SUPER_SHOTGUN : WID_GRUNTGUN);
		if (request == 40.0f)
		{
			ternary = 4.0f;
		}
		else
		{
			if (request == 41.0f)
			{
				ternary_77515 = 5.0f;
			}
			else
			{
				ternary_77515 = 15.0f;
			}
			ternary = ternary_77515;
		}
		wid = ternary;
		// VRGiveEntWeapon(p, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(wid);
		qc::VRGiveEntWeapon(p, G->TRUE_, wid, 0.0f, F(OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor(G->TRUE_);
		// vector dir = v_forward;
		dir = G->v_forward;
		// dir_z = 0;
		dir.z = 0.0f;
		// dir = normalize(dir);
		dir = qbi::normalize(dir);
		// vector muzzle = p.origin + dir * 32 + '0 0 24';
		muzzle = (E(p)->origin + (dir * 32.0f)) + glm::vec3(0.0f, 0.0f, 24.0f);
		// float distance = cvar_hget(cvarh_scratch1);
		distance = qbi::cvar_hget(G->cvarh_scratch1);
		// if(distance <= 0) distance = 128;
		if (distance <= 0.0f)
		{
			distance = 128.0f;
		}
		// entity g = AD_TestSpawn("monster_army", ad_monster_army, muzzle + dir * distance);
		g_ = qc::AD_TestSpawn(QSTR(53651, "monster_army"), G->ad_monster_army, muzzle + (dir * distance));
		// setmodel(g, g.mdl);
		QBUILTIN(qb::setmodel, g_, QF(E(g_)->mdl));
		// setsize(g, '-16 -16 -24', '16 16 32');
		QBUILTIN(qb::setsize, g_, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
		// g.solid = SOLID_SLIDEBOX;
		QSETF(g_, fld::solid, 622970, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// g.movetype = MOVETYPE_NONE;
		QSETF(g_, fld::movetype, 622972, 0.0f);
		// g.health = 10000;
		QSETF(g_, fld::health, 622974, 10000.0f);
		// g.think = SUB_Null;
		QSETI(g_, fld::think, 622976, G->SUB_Null);
		// g.nextthink = -1;
		QSETF(g_, fld::nextthink, 622978, -1.0f);
		// entity report = spawn();
		report_77524 = QBUILTINI(qb::spawn);
		// report.enemy = g;
		QSETI(report_77524, fld::enemy, 622982, g_);
		// report.weapon = wid;
		QSETF(report_77524, fld::weapon, 622984, wid);
		// report.speed = distance;
		QSETF(report_77524, fld::speed, 622986, distance);
		// report.think = AD_TestPelletReport;
		QSETI(report_77524, fld::think, 622988, G->AD_TestPelletReport);
		// report.nextthink = time + 0.8;
		QSETF(report_77524, fld::nextthink, 622991, G->time + 0.800000012f);
		// g.ad_th_pain = AD_TestPelletPain;
		QSETI(g_, fld::ad_th_pain, 622993, G->AD_TestPelletPain);
		// g.ad_th_run = g.ad_th_stand = g.ad_th_walk = g.ad_th_missile = SUB_Null;
		QSETI(g_, fld::ad_th_missile, 622995, G->SUB_Null);
		QSETI(g_, fld::ad_th_walk, 622997, G->SUB_Null);
		QSETI(g_, fld::ad_th_stand, 622999, G->SUB_Null);
		QSETI(g_, fld::ad_th_run, 623001, G->SUB_Null);
		// g.takedamage = DAMAGE_AIM;
		QSETF(g_, fld::takedamage, 623003, G->VR_ATT_DAGGER_);
		// g.weapon = wid;
		QSETF(g_, fld::weapon, 623005, wid);
		// g.speed = distance;
		QSETF(g_, fld::speed, 623007, distance);
		// setorigin(g, g.origin);
		QBUILTIN(qb::setorigin, g_, E(g_)->origin);
		// traceline(muzzle, muzzle + dir * distance, MOVE_HITMODEL, p);
		QBUILTIN(qb::traceline, muzzle, muzzle + (dir * distance), G->FL_ONGROUND_, p);
		// dir, trace_fraction, trace_ent.classname, g.solid, g.flags));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70523, "adhits: source %v target %v dir %v trace %g %s solid %g flag..."), muzzle, E(g_)->origin, dir, G->trace_fraction, QF(E(G->trace_ent)->classname), E(g_)->solid, E(g_)->flags));
		// vr_pellet_damage = wid == WID_GRUNTGUN ? cvar_hget(cvarh_vr_gruntgun_damage) : 4;
		if (wid == 15.0f)
		{
			t0 = qbi::cvar_hget(G->cvarh_vr_gruntgun_damage);
			ternary_77525 = t0;
		}
		else
		{
			ternary_77525 = 4.0f;
		}
		G->vr_pellet_damage = ternary_77525;
		// AD_FirePellets(cVR_MainHand, wid == WID_GRUNTGUN ? 1 : (wid == WID_SHOTGUN ? 6 : 14), dir,
		if (wid == 15.0f)
		{
			ternary_77526 = 1.0f;
		}
		else
		{
			if (wid == 4.0f)
			{
				ternary_77527 = 6.0f;
			}
			else
			{
				ternary_77527 = 14.0f;
			}
			ternary_77526 = ternary_77527;
			// wid == WID_GRUNTGUN ? VR_BURST_SPREAD : '0.01 0.01 0', muzzle);
		}
		if (wid == 15.0f)
		{
			ternary_77528 = G->VR_BURST_SPREAD_;
		}
		else
		{
			ternary_77528 = glm::vec3(0.00999999978f, 0.00999999978f, 0.0f);
		}
		qc::AD_FirePellets(G->TRUE_, ternary_77526, dir, ternary_77528, muzzle);
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// self = os;
		G->self = os;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 198)
	if (request == 198.0f)
	{
		// VR_Test_BeginFlags("adrepl", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(70524, "adrepl"), G->TRUE_);
		// makevectors([0, p.v_angle_y, 0]);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_angle.y);
		// vector at = p.origin + v_forward * 160;
		at = E(p)->origin + (G->v_forward * 160.0f);
		// float scope = VR_AGR_InScope();
		scope = qc::VR_AGR_InScope();
		// VR_Test_Check(scope && vr_agr_made > 0, sprintf("the map's own grunts replaced (AD rules %g, campaign %g, in scope %g, %g made)",
		t0 = scope && (G->vr_agr_made > 0.0f);
		// AD_Rules(), cvar_hget(cvarh_vr_campaign), scope, vr_agr_made));
		F(OFS_RETURN) = qc::AD_Rules();
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_campaign);
		QBUILTIN(qb::sprintf, QSTR(70525, "the map's own grunts replaced (AD rules %g, campaign %g, in ..."), t1, F(OFS_RETURN), scope, G->vr_agr_made);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity g1 = AD_TestSpawn("monster_army", monster_army, at);
		g1 = qc::AD_TestSpawn(QSTR(53651, "monster_army"), G->monster_army, at);
		// VR_Test_Check(g1.vr_ag, "a plain monster_army armed");
		qc::VR_Test_Check(E(g1)->vr_ag, QSTR(70526, "a plain monster_army armed"));
		// entity k1 = AD_TestSpawn("monster_hell_knight", monster_hell_knight, at + v_right * 80);
		k1 = qc::AD_TestSpawn(QSTR(53638, "monster_hell_knight"), G->monster_hell_knight, at + (G->v_right * 80.0f));
		// VR_Test_Check(k1.vr_ag || !cvar_hget(cvarh_vr_agdknight), "a plain monster_hell_knight armed");
		t0 = E(k1)->vr_ag;
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			t1 = !qbi::cvar_hget(G->cvarh_vr_agdknight);
		}
		qc::VR_Test_Check(float(t0 || t1), QSTR(70527, "a plain monster_hell_knight armed"));
		// entity k2 = spawn();
		k2 = QBUILTINI(qb::spawn);
		// k2.classname = "monster_hell_knight";
		QSETI(k2, fld::classname, 623118, QSTR(53638, "monster_hell_knight"));
		// k2.spawnflags = 8192; // (AD's MON_POINT_KNIGHT)
		QSETF(k2, fld::spawnflags, 623120, 8192.0f);
		// setorigin(k2, at - v_right * 80);
		QBUILTIN(qb::setorigin, k2, at - (G->v_right * 80.0f));
		// self = k2;
		G->self = k2;
		// monster_hell_knight();
		qc::monster_hell_knight();
		// self = os;
		G->self = os;
		// VR_Test_Check(!k2.vr_ag, "AD's point knight (spawnflags 8192) skipped");
		qc::VR_Test_Check(float(!E(k2)->vr_ag), QSTR(70528, "AD's point knight (spawnflags 8192) skipped"));
		// entity r1 = AD_TestSpawn("monster_army_rocket", ad_monster_army_rocket, at + v_forward * 80);
		r1 = qc::AD_TestSpawn(QSTR(57089, "monster_army_rocket"), G->ad_monster_army_rocket, at + (G->v_forward * 80.0f));
		// VR_Test_Check((r1.vr_ag != 0) == (cvar_hget(cvarh_vr_agrunt_repl_variants) != 0),
		t0 = E(r1)->vr_ag != 0.0f;
		t1 = qbi::cvar_hget(G->cvarh_vr_agrunt_repl_variants) != 0.0f;
		t0 = t0 == t1;
		// sprintf("AD's rocket soldier (monster_army_rocket) armed as vr_agrunt_repl_variants says (%g)", r1.vr_ag));
		QBUILTIN(qb::sprintf, QSTR(70529, "AD's rocket soldier (monster_army_rocket) armed as vr_agrunt..."), E(r1)->vr_ag);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 44)
	if (request == 44.0f)
	{
		// self = p;
		G->self = p;
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 6);
		qc::VRGiveEntWeapon(p, G->TRUE_, 4.0f, 0.0f, 6.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor(G->TRUE_);
		// VRGiveEntWeapon(p, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 2);
		qc::VRGiveEntWeapon(p, G->cVR_OffHand, 5.0f, 0.0f, 2.0f);
		// W_SetCurrentAmmoFor(cVR_OffHand);
		qc::W_SetCurrentAmmoFor(G->cVR_OffHand);
		// string offModel = p.weaponmodel2;
		offModel = E(p)->weaponmodel2;
		// string model = p.weaponmodel;
		model = E(p)->weaponmodel;
		// float wid = p.weapon;
		wid_77541 = E(p)->weapon;
		// ad_W_SetCurrentAmmo(p);
		qc::ad_W_SetCurrentAmmo(p);
		// bprint(sprintf("adhits: ammo update wid %g -> %g model %s -> %s\n", wid, p.weapon, model, p.weaponmodel));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70530, "adhits: ammo update wid %g -> %g model %s -> %s\n"), wid_77541, E(p)->weapon, model, QF(E(p)->weaponmodel)));
		// bprint(sprintf("adhits: off hand wid %g model %s -> %s\n", p.weapon2, offModel, p.weaponmodel2));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70531, "adhits: off hand wid %g model %s -> %s\n"), E(p)->weapon2, offModel, QF(E(p)->weaponmodel2)));
		// self = os;
		G->self = os;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 10)
	if (request == 10.0f)
	{
		// AD_TestTouch(AD_TestSpawn("item_artifact_lavashield", ad_item_artifact_lavashield, ahead), p);
		qc::AD_TestTouch(QI(QF(qc::AD_TestSpawn(QSTR(70532, "item_artifact_lavashield"), G->ad_item_artifact_lavashield, ahead))), p);
		// AD_TestTouch(AD_TestSpawn("item_artifact_airtank", ad_item_artifact_airtank, ahead), p);
		qc::AD_TestTouch(QI(QF(qc::AD_TestSpawn(QSTR(70533, "item_artifact_airtank"), G->ad_item_artifact_airtank, ahead))), p);
		// AD_TestTouch(AD_TestSpawn("item_artifact_blastbelt", ad_item_artifact_blastbelt, ahead), p);
		qc::AD_TestTouch(QI(QF(qc::AD_TestSpawn(QSTR(70534, "item_artifact_blastbelt"), G->ad_item_artifact_blastbelt, ahead))), p);
		// AD_TestTouch(AD_TestSpawn("item_artifact_jumpboots", ad_item_artifact_jumpboots, ahead), p);
		qc::AD_TestTouch(QI(QF(qc::AD_TestSpawn(QSTR(70535, "item_artifact_jumpboots"), G->ad_item_artifact_jumpboots, ahead))), p);
		// AD_TestTouch(AD_TestSpawn("item_artifact_sharp_shooter", ad_item_artifact_sharp_shooter, ahead), p);
		qc::AD_TestTouch(QI(QF(qc::AD_TestSpawn(QSTR(70536, "item_artifact_sharp_shooter"), G->ad_item_artifact_sharp_shooter, ahead))), p);
		// self = p;
		G->self = p;
		// AD_ArtifactsTick();
		qc::AD_ArtifactsTick();
		// self = os;
		G->self = os;
		// p.ad_moditems & (ad_IT_ARTLAVASHIELD | ad_IT_ARTAIRTANK | ad_IT_ARTBLASTBELT | ad_IT_ARTJUMPBOOTS | ad_IT_ARTSHARP | ad_IT_ARTPIERCE),
		// p.vr_ad_hud, p.vr_ad_hudtime, (p.items & IT_QUAD) != 0, p.ad_sharpshoot_finished - time,
		// p.ad_jumpboots_airmax, p.ad_jumpboots_height));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70537, "adrules: artifacts moditems %g hud %g time %g quad %g sharp ..."), (float)((int)E(p)->ad_moditems & (int)8257536.0f), E(p)->vr_ad_hud, E(p)->vr_ad_hudtime, float((float)((int)E(p)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f), E(p)->ad_sharpshoot_finished - G->time, E(p)->ad_jumpboots_airmax, E(p)->ad_jumpboots_height));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 11)
	if (request == 11.0f)
	{
		// self = p;
		G->self = p;
		// vector sg = AD_SharpSpread('0.04 0.04 0');
		sg = qc::AD_SharpSpread(glm::vec3(0.0399999991f, 0.0399999991f, 0.0f));
		// vector ssg = AD_SharpSpread('0.14 0.08 0');
		ssg = qc::AD_SharpSpread(glm::vec3(0.140000001f, 0.0799999982f, 0.0f));
		// self = os;
		G->self = os;
		// entity boom = spawn();
		boom = QBUILTINI(qb::spawn);
		// setorigin(boom, p.origin + v_forward * 32);
		QBUILTIN(qb::setorigin, boom, E(p)->origin + (G->v_forward * 32.0f));
		// float h0 = p.health, a0 = p.armorvalue;
		h0 = E(p)->health;
		a0 = E(p)->armorvalue;
		// vector v0 = p.velocity;
		v0 = E(p)->velocity;
		// T_RadiusDamage(boom, world, 40, world);
		qc::T_RadiusDamage(boom, G->world, 40.0f, G->world);
		// float beltHealth = p.health - h0, beltArmor = p.armorvalue - a0, beltPush = vlen(p.velocity - v0);
		beltHealth = E(p)->health - h0;
		beltArmor = E(p)->armorvalue - a0;
		beltPush = qbi::vlen(E(p)->velocity - v0);
		// ad_ResetPowerBlastbelt(p, 0);
		qc::ad_ResetPowerBlastbelt(p, 0.0f);
		// h0 = p.health;
		h0 = E(p)->health;
		// T_RadiusDamage(boom, world, 40, world);
		qc::T_RadiusDamage(boom, G->world, 40.0f, G->world);
		// float bareHealth = p.health - h0;
		bareHealth = E(p)->health - h0;
		// remove(boom);
		QBUILTIN(qb::remove, boom);
		// p.air_finished = time;
		QSETF(p, fld::air_finished, 623302, G->time);
		// self = p;
		G->self = p;
		// AD_ArtifactsTick();
		qc::AD_ArtifactsTick();
		// float air = p.air_finished - time;
		air = E(p)->air_finished - G->time;
		// p.flags = (p.flags - (p.flags & FL_ONGROUND)) | FL_JUMPRELEASED;
		t0 = (float)((int)(E(p)->flags - (float)((int)E(p)->flags & (int)G->FL_ONGROUND_)) | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		QSETF(p, fld::flags, 623313, t0);
		// p.velocity = '0 0 0';
		QSETV3(p, fld::velocity, 623315, glm::vec3(0.0f, 0.0f, 0.0f));
		// AD_JumpBoots();
		qc::AD_JumpBoots();
		// float jump1 = p.velocity_z;
		jump1 = E(p)->velocity.z;
		// p.flags = p.flags | FL_JUMPRELEASED;
		QSETF(p, fld::flags, 623321, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// p.velocity = '0 0 0';
		QSETV3(p, fld::velocity, 623323, glm::vec3(0.0f, 0.0f, 0.0f));
		// AD_JumpBoots();
		qc::AD_JumpBoots();
		// float jump2 = p.velocity_z;
		jump2 = E(p)->velocity.z;
		// self = os;
		G->self = os;
		// beltArmor, beltPush, bareHealth));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70538, "adrules: effects sharp %v %v belt health %g armour %g push %..."), sg, ssg, beltHealth, beltArmor, beltPush, bareHealth));
		// bprint(sprintf(" lava %g air %.0f jumps %g %g\n", AD_LavaShieldOn(p), air, jump1, jump2));
		F(OFS_RETURN) = qc::AD_LavaShieldOn(p);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70539, " lava %g air %.0f jumps %g %g\n"), F(OFS_RETURN), air, jump1, jump2));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 12)
	if (request == 12.0f)
	{
		// ad_ResetPowerSharp(p, 0);
		qc::ad_ResetPowerSharp(p, 0.0f);
		// AD_TestTouch(AD_TestSpawn("item_artifact_nail_piercer", ad_item_artifact_nail_piercer, ahead), p);
		qc::AD_TestTouch(QI(QF(qc::AD_TestSpawn(QSTR(70540, "item_artifact_nail_piercer"), G->ad_item_artifact_nail_piercer, ahead))), p);
		// vector flat = v_forward;
		flat = G->v_forward;
		// flat_z = 0;
		flat.z = 0.0f;
		// flat = normalize(flat);
		flat = qbi::normalize(flat);
		// vr_ad_test_a = AD_TestSpawn("monster_army", monster_army, p.origin + flat * 96);
		G->vr_ad_test_a = qc::AD_TestSpawn(QSTR(53651, "monster_army"), G->monster_army, E(p)->origin + (flat * 96.0f));
		// vr_ad_test_b = AD_TestSpawn("monster_army", monster_army, p.origin + flat * 168);
		G->vr_ad_test_b = qc::AD_TestSpawn(QSTR(53651, "monster_army"), G->monster_army, E(p)->origin + (flat * 168.0f));
		// vr_ad_test_a.ideal_yaw = vr_ad_test_b.ideal_yaw = vectoyaw(flat * -1);
		QBUILTIN(qb::vectoyaw, flat * -1.0f);
		QSETF(G->vr_ad_test_b, fld::ideal_yaw, 623384, F(OFS_RETURN));
		QSETF(G->vr_ad_test_a, fld::ideal_yaw, 623386, F(OFS_RETURN));
		// vr_ad_test_a.takedamage = vr_ad_test_b.takedamage = DAMAGE_AIM;
		QSETF(G->vr_ad_test_b, fld::takedamage, 623388, G->VR_ATT_DAGGER_);
		QSETF(G->vr_ad_test_a, fld::takedamage, 623390, G->VR_ATT_DAGGER_);
		// self = p;
		G->self = p;
		// entity n = launch_spike(p.origin + flat * 40, flat);
		n = qc::launch_spike(E(p)->origin + (flat * 40.0f), flat);
		// self = os;
		G->self = os;
		// n.velocity = flat * 1000;
		QSETV3(n, fld::velocity, 623401, flat * 1000.0f);
		// bprint(sprintf("adrules: piercer %g grunts %g %g fired\n", (p.ad_moditems & ad_IT_ARTPIERCE) != 0,
		// vr_ad_test_a.health, vr_ad_test_b.health));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70541, "adrules: piercer %g grunts %g %g fired\n"), float((float)((int)E(p)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f), E(G->vr_ad_test_a)->health, E(G->vr_ad_test_b)->health));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 13)
	if (request == 13.0f)
	{
		// bprint(sprintf("adrules: pierced grunts %g %g\n", vr_ad_test_a.health, vr_ad_test_b.health));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70542, "adrules: pierced grunts %g %g\n"), E(G->vr_ad_test_a)->health, E(G->vr_ad_test_b)->health));
		// vr_ad_test_a.health = vr_ad_test_b.health = -1;
		QSETF(G->vr_ad_test_b, fld::health, 623422, -1.0f);
		QSETF(G->vr_ad_test_a, fld::health, 623424, -1.0f);
		// VR_Scene_Remove(vr_ad_test_a);
		qc::VR_Scene_Remove(G->vr_ad_test_a);
		// VR_Scene_Remove(vr_ad_test_b);
		qc::VR_Scene_Remove(G->vr_ad_test_b);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 20)
	if (request == 20.0f)
	{
		// entity k = spawn();
		k = QBUILTINI(qb::spawn);
		// k.classname = "item_keyx";
		QSETI(k, fld::classname, 623435, QSTR(70543, "item_keyx"));
		// k.mdl = "progs/w_g_key.mdl";
		QSETI(k, fld::mdl, 623437, QSTR(53982, "progs/w_g_key.mdl"));
		// k.spawnflags = ad_ITEM_CKEY1;
		QSETF(k, fld::spawnflags, 623439, G->TRUE_);
		// k.skin = 2;
		QSETF(k, fld::skin, 623441, 2.0f);
		// setorigin(k, ahead);
		QBUILTIN(qb::setorigin, k, ahead);
		// self = k;
		G->self = k;
		// ad_item_keyx();
		qc::ad_item_keyx();
		// self = os;
		G->self = os;
		// AD_TestTouch(k, p);
		qc::AD_TestTouch(k, p);
		// self = p;
		G->self = p;
		// AD_ArtifactsTick();
		qc::AD_ArtifactsTick();
		// self = os;
		G->self = os;
		// bprint(sprintf("adrules: custom key %g name %s hud %g keys %g\n", (p.ad_moditems & ad_IT_CKEY1) != 0,
		// p.ad_ckeyname1, p.vr_ad_hud & 7680, p.vr_ad_hudkeys));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70544, "adrules: custom key %g name %s hud %g keys %g\n"), float((float)((int)E(p)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f), QF(E(p)->ad_ckeyname1), (float)((int)E(p)->vr_ad_hud & (int)7680.0f), E(p)->vr_ad_hudkeys));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 14)
	if (request == 14.0f)
	{
		// entity pyro = spawn();
		pyro = QBUILTINI(qb::spawn);
		// pyro.classname = "ad_test_pyro";
		QSETI(pyro, fld::classname, 623473, QSTR(70546, "ad_test_pyro"));
		// self = pyro;
		G->self = pyro;
		// ad_BurnDeBuff(p);
		qc::ad_BurnDeBuff(p);
		// self = os;
		G->self = os;
		// remove(pyro);
		QBUILTIN(qb::remove, pyro);
		// vr_ad_test_health = p.health;
		G->vr_ad_test_health = E(p)->health;
		// bprint(sprintf("adrules: burning %g ad %g for %.1f s; ad counters %g %g\n", AD_Burning(p),
		F(OFS_RETURN) = qc::AD_Burning(p);
		// p.burn_fire.vr_ad_burn, p.burn_fire.burn_end - time, p.ad_burning, p.ad_burning_qty));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70547, "adrules: burning %g ad %g for %.1f s; ad counters %g %g\n"), F(OFS_RETURN), E(E(p)->burn_fire)->vr_ad_burn, E(E(p)->burn_fire)->burn_end - G->time, E(p)->ad_burning, E(p)->ad_burning_qty));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 15)
	if (request == 15.0f)
	{
		// bprint(sprintf("adrules: burnt %g health lost; burning %g hud %g\n", vr_ad_test_health - p.health, AD_Burning(p),
		t0 = G->vr_ad_test_health - E(p)->health;
		F(OFS_RETURN) = qc::AD_Burning(p);
		// p.vr_ad_hud));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70548, "adrules: burnt %g health lost; burning %g hud %g\n"), t0, F(OFS_RETURN), E(p)->vr_ad_hud));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 16)
	if (request == 16.0f)
	{
		// ad_PoisonDeBuff(p);
		qc::ad_PoisonDeBuff(p);
		// vr_ad_test_health = p.health;
		G->vr_ad_test_health = E(p)->health;
		// bprint(sprintf("adrules: poisoned %g for %g\n", p.ad_poisoned, p.ad_poisoned_qty));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70549, "adrules: poisoned %g for %g\n"), E(p)->ad_poisoned, E(p)->ad_poisoned_qty));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 17)
	if (request == 17.0f)
	{
		// bprint(sprintf("adrules: poison %g health lost; poisoned %g hud %g\n", vr_ad_test_health - p.health,
		// p.ad_poisoned, p.vr_ad_hud));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70550, "adrules: poison %g health lost; poisoned %g hud %g\n"), G->vr_ad_test_health - E(p)->health, E(p)->ad_poisoned, E(p)->vr_ad_hud));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 18)
	if (request == 18.0f)
	{
		// vr_ad_test_health = p.health;
		G->vr_ad_test_health = E(p)->health;
		// entity claw = spawn();
		claw = QBUILTINI(qb::spawn);
		// self = claw;
		G->self = claw;
		// ad_BleedDeBuff(p);
		qc::ad_BleedDeBuff(p);
		// self = os;
		G->self = os;
		// remove(claw);
		QBUILTIN(qb::remove, claw);
		// p.health, p.ad_bleeding_qty));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70551, "adrules: bleeding %g health %g -> %g, %g to come back\n"), E(p)->ad_bleeding, G->vr_ad_test_health, E(p)->health, E(p)->ad_bleeding_qty));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 19)
	if (request == 19.0f)
	{
		// p.ad_bleeding, p.vr_ad_hud));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70552, "adrules: bled health %g (was %g); bleeding %g hud %g\n"), E(p)->health, G->vr_ad_test_health, E(p)->ad_bleeding, E(p)->vr_ad_hud));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 21)
	if (request == 21.0f)
	{
		// entity g = AD_TestSpawn("monster_army", monster_army, ahead);
		g__77568 = qc::AD_TestSpawn(QSTR(53651, "monster_army"), G->monster_army, ahead);
		// g.health = 200;
		QSETF(g__77568, fld::health, 623574, 200.0f);
		// g.takedamage = DAMAGE_AIM;
		QSETF(g__77568, fld::takedamage, 623576, G->VR_ATT_DAGGER_);
		// g.ad_resist_shells = 0.5;
		QSETF(g__77568, fld::ad_resist_shells, 623578, 0.5f);
		// g.ad_resist_nails = 1;
		QSETF(g__77568, fld::ad_resist_nails, 623580, 1.0f);
		// g.ad_resist_rockets = -0.5;
		QSETF(g__77568, fld::ad_resist_rockets, 623582, -0.5f);
		// entity nail = spawn();
		nail = QBUILTINI(qb::spawn);
		// nail.classname = "spike";
		QSETI(nail, fld::classname, 623586, QSTR(55218, "spike"));
		// entity rocket = spawn();
		rocket = QBUILTINI(qb::spawn);
		// rocket.classname = "missile";
		QSETI(rocket, fld::classname, 623590, QSTR(55215, "missile"));
		// float h = g.health;
		h = E(g__77568)->health;
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', v_forward);
		qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f), G->v_forward);
		// T_Damage(g, p, p, 10);
		qc::T_Damage(g__77568, p, p, 10.0f);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// float dShot = h - g.health;
		dShot = h - E(g__77568)->health;
		// h = g.health;
		h = E(g__77568)->health;
		// T_Damage(g, nail, p, 10);
		qc::T_Damage(g__77568, nail, p, 10.0f);
		// float dNail = h - g.health;
		dNail = h - E(g__77568)->health;
		// h = g.health;
		h = E(g__77568)->health;
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, '0 0 0', v_forward);
		qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f), G->v_forward);
		// T_Damage(g, p, p, 10);
		qc::T_Damage(g__77568, p, p, 10.0f);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// float dBlow = h - g.health;
		dBlow = h - E(g__77568)->health;
		// h = g.health;
		h = E(g__77568)->health;
		// T_Damage(g, rocket, p, 10);
		qc::T_Damage(g__77568, rocket, p, 10.0f);
		// float dRocket = h - g.health;
		dRocket = h - E(g__77568)->health;
		// h = g.health;
		h = E(g__77568)->health;
		// vr_ad_ammo = AD_AMMO_CELLS;
		G->vr_ad_ammo = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// T_Damage(g, p, p, 10);
		qc::T_Damage(g__77568, p, p, 10.0f);
		// vr_ad_ammo = 0;
		G->vr_ad_ammo = 0.0f;
		// float dBolt = h - g.health;
		dBolt = h - E(g__77568)->health;
		// entity standIn = spawn();
		standIn_77577 = QBUILTINI(qb::spawn);
		// standIn.ad_classtype = ad_CT_MONDKNIGHT;
		QSETF(standIn_77577, fld::ad_classtype, 623648, G->ad_CT_MONDKNIGHT);
		// standIn.ad_resist_nails = 0.5;
		QSETF(standIn_77577, fld::ad_resist_nails, 623650, 0.5f);
		// float adOne = AD_Resist(standIn, nail, p, 10, FALSE);
		adOne = qc::AD_Resist(standIn_77577, nail, p, 10.0f, G->cVR_OffHand);
		// standIn.ad_classtype = 0;
		QSETF(standIn_77577, fld::ad_classtype, 623659, 0.0f);
		// float ourOne = AD_Resist(standIn, nail, p, 10, FALSE);
		ourOne = qc::AD_Resist(standIn_77577, nail, p, 10.0f, G->cVR_OffHand);
		// bprint(sprintf("adrules: resist rules %g shot %g nail %g blow %g rocket %g bolt %g;", AD_Rules(),
		F(OFS_RETURN) = qc::AD_Rules();
		// dShot, dNail, dBlow, dRocket, dBolt));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70553, "adrules: resist rules %g shot %g nail %g blow %g rocket %g b..."), F(OFS_RETURN), dShot, dNail, dBlow, dRocket, dBolt));
		// bprint(sprintf(" AD's %g ours %g\n", adOne, ourOne));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70554, " AD's %g ours %g\n"), adOne, ourOne));
		// remove(nail);
		QBUILTIN(qb::remove, nail);
		// remove(rocket);
		QBUILTIN(qb::remove, rocket);
		// remove(standIn);
		QBUILTIN(qb::remove, standIn_77577);
		// g.health = -1;
		QSETF(g__77568, fld::health, 623691, -1.0f);
		// VR_Scene_Remove(g);
		qc::VR_Scene_Remove(g__77568);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 22)
	if (request == 22.0f)
	{
		// self = p;
		G->self = p;
		// float axe = AD_AxeScale(cVR_MainHand);
		axe = qc::AD_AxeScale(G->TRUE_);
		// self = os;
		G->self = os;
		// bprint(sprintf("adrules: evil %g on %g cvar %g skill %g adskill %g", AD_Evil(), vr_ad_evil_on, cvar_hget(cvarh_vr_ad_evil),
		F(OFS_RETURN) = qc::AD_Evil();
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_ad_evil);
		// skill, ad_skill));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70555, "adrules: evil %g on %g cvar %g skill %g adskill %g"), t0, G->vr_ad_evil_on, F(OFS_RETURN), G->skill, G->ad_skill));
		// bprint(sprintf(" health %g/%g mega %g axe %g\n", p.health, p.max_health, VR_MegaHealthCap(p), axe));
		F(OFS_RETURN) = qc::VR_MegaHealthCap(p);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70556, " health %g/%g mega %g axe %g\n"), E(p)->health, E(p)->max_health, F(OFS_RETURN), axe));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 23)
	if (request == 23.0f)
	{
		// VR_AD_SetSkill(4);
		qc::VR_AD_SetSkill(4.0f);
		// float s4 = cvar_hget(cvarh_skill), e4 = cvar_hget(cvarh_vr_ad_evil);
		s4 = qbi::cvar_hget(G->cvarh_skill);
		e4 = qbi::cvar_hget(G->cvarh_vr_ad_evil);
		// VR_AD_SetSkill(1);
		qc::VR_AD_SetSkill(1.0f);
		// bprint(sprintf("adrules: setskill 4 -> skill %g evil %g; 1 -> skill %g evil %g\n", s4, e4, cvar_hget(cvarh_skill),
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_skill);
		// cvar_hget(cvarh_vr_ad_evil)));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_ad_evil);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70557, "adrules: setskill 4 -> skill %g evil %g; 1 -> skill %g evil ..."), s4, e4, t0, F(OFS_RETURN)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 24)
	if (request == 24.0f)
	{
		// float n = 0;
		n_77583 = 0.0f;
		// entity first = world;
		first = G->world;
		// for(entity l = find(world, classname, "trigger_ladder"); l; l = find(l, classname, "trigger_ladder"))
		l = QBUILTINI(qb::find, G->world, fld::classname, QSTR(70438, "trigger_ladder"));
		for (;;)
		{
			QCPP_LOOP(1);
			if (!l) break;
			// n = n + 1;
			n_77583 = n_77583 + 1.0f;
			// if(!first) first = l;
			if (!first)
			{
				first = l;
			}
			// }
			l = QBUILTINI(qb::find, l, fld::classname, QSTR(70438, "trigger_ladder"));
		}
		// if(!first)
		if (!first)
		{
			// bprint("adrules: ladders 0\n");
			QBUILTIN(qb::bprint, QSTR(70558, "adrules: ladders 0\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// vector mid = (first.absmin + first.absmax) * 0.5;
		mid = (E(first)->absmin + E(first)->absmax) * 0.5f;
		// first.vr_climb_ladder, first.solid));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70559, "adrules: ladders %g first %v..%v climbable %g solid %g\n"), n_77583, E(first)->absmin, E(first)->absmax, E(first)->vr_climb_ladder, E(first)->solid));
		// localcmd(sprintf("vr_climb_try %g %g %g main\n", mid_x, mid_y, mid_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(70560, "vr_climb_try %g %g %g main\n"), mid.x, mid.y, mid.z));
		// localcmd(sprintf("vr_climb_try %g %g %g main\n", mid_x, mid_y, first.absmax_z + 64));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(70560, "vr_climb_try %g %g %g main\n"), mid.x, mid.y, E(first)->absmax.z + 64.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 27)
	if (request == 27.0f)
	{
		// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED), p.view_ofs, VR_SightOfs(p), VR_AD_ViewOfs(p), p.headpos - p.origin));
		t3 = !(!(float)((int)E(p)->vrbits0 & (int)8388608.0f));
		QSETV(OFS_RETURN, qc::VR_SightOfs(p));
		v0_77595 = QV(OFS_RETURN);
		QSETV(OFS_RETURN, qc::VR_AD_ViewOfs(p));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70561, "adrules: sight crouched %g view_ofs %v ours %v AD's %v head ..."), t3, E(p)->view_ofs, v0_77595, QV(OFS_RETURN), E(p)->headpos - E(p)->origin));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 26)
	if (request == 26.0f)
	{
		// entity mon = spawn();
		mon = QBUILTINI(qb::spawn);
		// mon.spawnflags = 64 | 128 | 32;
		QSETF(mon, fld::spawnflags, 623834, 224.0f);
		// entity item = spawn();
		item = QBUILTINI(qb::spawn);
		// item.spawnflags = 16 | 64;
		QSETF(item, fld::spawnflags, 623838, 80.0f);
		// entity art = spawn();
		art = QBUILTINI(qb::spawn);
		// art.spawnflags = 16;
		QSETF(art, fld::spawnflags, 623842, 16.0f);
		// art.ad_classtype = ad_CT_ARTJUMPBOOTS;
		QSETF(art, fld::ad_classtype, 623844, G->ad_CT_ARTJUMPBOOTS);
		// VR_Ruleset(), VR_OtherFlags(), VR_SF_Has(mon, VR_SF_MON_DELAYED), VR_SF_Has(mon, VR_SF_MON_ANGRY),
		t0 = qc::VR_Ruleset();
		F(OFS_RETURN) = qc::VR_OtherFlags();
		t3 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_SF_Has(mon, G->TRUE_);
		t4 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_SF_Has(mon, G->VR_ATT_DAGGER_);
		// VR_SF_Has(mon, VR_SF_MON_NOSPAWNFX), VR_SF_Has(item, VR_SF_ITEM_RESPAWN), VR_SF_Has(item, VR_SF_STARTOFF)));
		t5 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_SF_Has(mon, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		t6 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_SF_Has(item, G->AID_LAVA_NAILS_);
		t7 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_SF_Has(item, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70562, "adrules: spawnflags map %g other %g; ours delayed %g angry %..."), t0, t3, t4, t5, t6, t7, F(OFS_RETURN)));
		// bprint(sprintf(" AD's artifact %g respawn %g\n", VR_SF_Ruleset(art), VR_SF_Has(art, VR_SF_ITEM_RESPAWN)));
		F(OFS_RETURN) = qc::VR_SF_Ruleset(art);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_SF_Has(art, G->AID_LAVA_NAILS_);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70563, " AD's artifact %g respawn %g\n"), t0, F(OFS_RETURN)));
		// remove(mon);
		QBUILTIN(qb::remove, mon);
		// remove(item);
		QBUILTIN(qb::remove, item);
		// remove(art);
		QBUILTIN(qb::remove, art);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(request == 25)
	if (request == 25.0f)
	{
		// (p.flags & FL_ONGROUND) != 0, p.velocity, p.handpos, p.offhandpos));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70564, "adrules: player at %v onground %g velocity %v hands %v %v\n"), E(p)->origin, float((float)((int)E(p)->flags & (int)G->FL_ONGROUND_) != 0.0f), E(p)->velocity, E(p)->handpos, E(p)->offhandpos));
		// bprint(sprintf("adrules: eyes view_ofs %v head %v crouched %g box %v..%v\n", p.view_ofs, p.headpos - p.origin,
		// VRHasBit(p.vrbits0, QVR_VRBITS0_CROUCHED), p.mins, p.maxs));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70565, "adrules: eyes view_ofs %v head %v crouched %g box %v..%v\n"), E(p)->view_ofs, E(p)->headpos - E(p)->origin, float(!(!(float)((int)E(p)->vrbits0 & (int)8388608.0f))), E(p)->mins, E(p)->maxs));
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint(sprintf("adrules: unknown test %g\n", request));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70566, "adrules: unknown test %g\n"), request));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void AD_TestSpawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::AD_TestSpawn (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2));
}
void AD_TestTouch ()
{
	float *const qg = qcvm->globals;
	qc::AD_TestTouch (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void AD_TestPelletPain ()
{
	float *const qg = qcvm->globals;
	qc::AD_TestPelletPain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void AD_TestPelletReport ()
{
	float *const qg = qcvm->globals;
	qc::AD_TestPelletReport ();
	QCPP_DONEG();
}
void AD_MenuAmmoReport ()
{
	float *const qg = qcvm->globals;
	qc::AD_MenuAmmoReport ();
	QCPP_DONEG();
}
void AD_HealthItemsTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_HealthItemsTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void AD_BuiltinsCheck ()
{
	float *const qg = qcvm->globals;
	qc::AD_BuiltinsCheck (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void AD_BuiltinsCheckF ()
{
	float *const qg = qcvm->globals;
	qc::AD_BuiltinsCheckF (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void AD_BuiltinsSurface ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::AD_BuiltinsSurface (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), I(OFS_PARM3));
}
void AD_BuiltinsShift ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::AD_BuiltinsShift (F(OFS_PARM0), F(OFS_PARM1));
}
void AD_BuiltinsTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_BuiltinsTest (I(OFS_PARM0));
	QCPP_DONEG();
}
void AD_RulesTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_RulesTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
