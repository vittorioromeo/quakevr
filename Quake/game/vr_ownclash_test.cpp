// vr_ownclash_test.cpp -- the game code of QuakeC's vr_ownclash_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_ownclash_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int mh_pp = 6507;
constexpr int mh_cp = 6534;
} // namespace g
namespace fld
{
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int cvar_set = 49;
constexpr int sprintf = 65;
constexpr int strstrofs = 9680;
constexpr int ftos = 23;
constexpr int localcmd = 39;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Clash_TestLay = 21036;
constexpr int VR_Clash_TestCase = 21037;
constexpr int VR_Clash_TestAll = 21038;
constexpr int VR_Clash_E2EPlace = 21039;
constexpr int VR_Clash_E2EGap = 21040;
constexpr int VR_Clash_E2EFrame = 21041;
constexpr int VR_Clash_TestFrame = 21042;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_ownclash_test.qc:15
void VR_Clash_TestLay (float xMain, float xOff, float xSpeed, float xRest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_TestLay, 4);
	const Ent self = game::self ();
	float r, d, z0, ternary, t0;
	int b;
	glm::vec3 o, v0;
	// vector o = self.origin + '0 0 20';
	o = self->origin + glm::vec3(0.0f, 0.0f, 20.0f);
	// float r = VR_Clash_Radius(VR_Clash_MatOf(xMain)) + VR_Clash_Radius(VR_Clash_MatOf(xOff));
	F(OFS_RETURN) = qc::VR_Clash_Radius(qc::VR_Clash_MatOf(xMain));
	t0 = F(OFS_RETURN);
	r = t0 + qc::VR_Clash_Radius(qc::VR_Clash_MatOf(xOff));
	// float d = xSpeed * VRMetersToUnits() * VR_CLASH_TEST_DT;
	t0 = xSpeed * qc::VRMetersToUnits();
	d = t0 * G->VR_CLASH_TEST_DT_;
	// float z0 = xRest ? r * 0.5 : r + d * 0.5;
	if (xRest != 0.0f)
	{
		ternary = r * 0.5f;
	}
	else
	{
		ternary = r + (d * 0.5f);
	}
	z0 = ternary;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// b.mh_thing = xMain;
	Ent (b).set (&qfields::mh_thing, xMain);
	// b.mh_n = 2;
	Ent (b).set (&qfields::mh_n, 2.0f);
	// b.mh_fresh = TRUE;
	Ent (b).set (&qfields::mh_fresh, G->TRUE_);
	// b.mh_dt = VR_CLASH_TEST_DT;
	Ent (b).set (&qfields::mh_dt, G->VR_CLASH_TEST_DT_);
	// b.mh_pp[0] = o + '40 -20 0' + '0 0 1' * z0;
	QSETV3(b, fld::mh_pp, 721887, (o + glm::vec3(40.0f, -20.0f, 0.0f)) + (glm::vec3(0.0f, 0.0f, 1.0f) * z0));
	// b.mh_pp[1] = o + '40 20 0' + '0 0 1' * z0;
	QSETV3(b, I(g::mh_pp + 3), 721892, (o + glm::vec3(40.0f, 20.0f, 0.0f)) + (glm::vec3(0.0f, 0.0f, 1.0f) * z0));
	// b.mh_cp[0] = o + '40 -20 0' + '0 0 1' * (z0 - d);
	v0 = (o + glm::vec3(40.0f, -20.0f, 0.0f)) + (glm::vec3(0.0f, 0.0f, 1.0f) * (z0 - d));
	QSETV3(b, fld::mh_cp, 721898, v0);
	// b.mh_cp[1] = o + '40 20 0' + '0 0 1' * (z0 - d);
	v0 = (o + glm::vec3(40.0f, 20.0f, 0.0f)) + (glm::vec3(0.0f, 0.0f, 1.0f) * (z0 - d));
	QSETV3(b, I(g::mh_cp + 3), 721904, v0);
	// b = VR_Blow(cVR_OffHand);
	b = qc::VR_Blow(G->cVR_OffHand);
	// b.mh_thing = xOff;
	Ent (b).set (&qfields::mh_thing, xOff);
	// b.mh_n = 2;
	Ent (b).set (&qfields::mh_n, 2.0f);
	// b.mh_fresh = TRUE;
	Ent (b).set (&qfields::mh_fresh, G->TRUE_);
	// b.mh_dt = VR_CLASH_TEST_DT;
	Ent (b).set (&qfields::mh_dt, G->VR_CLASH_TEST_DT_);
	// b.mh_pp[0] = o + '20 0 0';
	QSETV3(b, fld::mh_pp, 721918, o + glm::vec3(20.0f, 0.0f, 0.0f));
	// b.mh_pp[1] = o + '60 0 0';
	QSETV3(b, I(g::mh_pp + 3), 721921, o + glm::vec3(60.0f, 0.0f, 0.0f));
	// b.mh_cp[0] = b.mh_pp[0];
	QSETV3(b, fld::mh_cp, 721924, E(b)->mh_pp_0_);
	// b.mh_cp[1] = b.mh_pp[1];
	QSETV3(b, I(g::mh_cp + 3), 721927, QCPP_LOADV3(b, I(g::mh_pp + 3)));
	// vr_clash_test_at = o + '40 0 0' + '0 0 0.5' * r;
	G->vr_clash_test_at = (o + glm::vec3(40.0f, 0.0f, 0.0f)) + (glm::vec3(0.0f, 0.0f, 0.5f) * r);
	// };
}

// vr_ownclash_test.qc:43
float VR_Clash_TestCase (float xMain, float xOff, float xSpeed, float xRest, float xKeepCool)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_TestCase, 5);
	const Ent self = game::self ();
	float was;
	// VR_Clash_TestLay(xMain, xOff, xSpeed, xRest);
	qc::VR_Clash_TestLay(xMain, xOff, xSpeed, xRest);
	// if(!xKeepCool)
	if (!QI(xKeepCool))
	{
		// self.vr_clash_next = 0;
		self.set (&qfields::vr_clash_next, 0.0f);
	}
	// float was = vr_clash_n;
	was = G->vr_clash_n;
	// vr_clash_snd = "";
	G->vr_clash_snd = game::Str (QSTR(53425, ""));
	// VR_Clash_Frame();
	qc::VR_Clash_Frame();
	// return vr_clash_n > was;
	return G->vr_clash_n > was;
}

// vr_ownclash_test.qc:56
void VR_Clash_TestAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_TestAll, 2);
	const Ent self = game::self ();
	float melee, ranged, need, sparks0, tinks0, slow0, hit, fastSparks, fastVol, t0;
	bool t1;
	// VR_Test_Begin("clashtest");
	qc::VR_Test_Begin(QSTR(73118, "clashtest"));
	// float melee = cvar_hget(cvarh_vr_clash_melee);
	melee = qbi::cvar_hget(G->cvarh_vr_clash_melee);
	// float ranged = cvar_hget(cvarh_vr_clash_ranged);
	ranged = qbi::cvar_hget(G->cvarh_vr_clash_ranged);
	// float need = cvar_hget(cvarh_vr_clash_speed);
	need = qbi::cvar_hget(G->cvarh_vr_clash_speed);
	// cvar_set("vr_clash_melee", "1");
	QBUILTIN(qb::cvar_set, QSTR(51723, "vr_clash_melee"), QSTR(54853, "1"));
	// cvar_set("vr_clash_ranged", "1");
	QBUILTIN(qb::cvar_set, QSTR(51724, "vr_clash_ranged"), QSTR(54853, "1"));
	// cvar_set("vr_clash_speed", "1.5");
	QBUILTIN(qb::cvar_set, QSTR(51726, "vr_clash_speed"), QSTR(56128, "1.5"));
	// sparks0 = vr_clash_nsparks;
	sparks0 = G->vr_clash_nsparks;
	// tinks0 = vr_clash_ntinks;
	tinks0 = G->vr_clash_ntinks;
	// float hit = VR_Clash_TestCase(VR_MTHING_SWORD, VR_MTHING_SWORD, 6, FALSE, FALSE);
	hit = qc::VR_Clash_TestCase(G->TRUE_, G->TRUE_, 6.0f, G->cVR_OffHand, G->cVR_OffHand);
	// VR_Test_Check(hit, sprintf("swords at 6 m/s clash (%.2f m/s measured)", vr_clash_spd));
	QBUILTIN(qb::sprintf, QSTR(73119, "swords at 6 m/s clash (%.2f m/s measured)"), G->vr_clash_spd);
	qc::VR_Test_Check(hit, QI(F(OFS_RETURN)));
	// VR_Test_Check(fabs(vr_clash_spd - 6) < 0.6, sprintf("its speed measured %.2f m/s, swung 6", vr_clash_spd));
	t0 = qbi::fabs(G->vr_clash_spd - 6.0f) < 0.600000024f;
	QBUILTIN(qb::sprintf, QSTR(73120, "its speed measured %.2f m/s, swung 6"), G->vr_clash_spd);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_clash_nsparks > sparks0 && vr_clash_sparked > 0, sprintf("swords spark (%.0f)", vr_clash_sparked));
	t0 = (G->vr_clash_nsparks > sparks0) && (G->vr_clash_sparked > 0.0f);
	QBUILTIN(qb::sprintf, QSTR(73121, "swords spark (%.0f)"), G->vr_clash_sparked);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_clash_ntinks > tinks0, "swords tink");
	qc::VR_Test_Check(float(G->vr_clash_ntinks > tinks0), QSTR(73122, "swords tink"));
	// VR_Test_Check(strstrofs(vr_clash_snd, "axhit", 0) >= 0, // (impactsound picks one of a set: its family's name)
	t0 = QBUILTINF(qb::strstrofs, G->vr_clash_snd, QSTR(73123, "axhit"), 0.0f) >= 0.0f;
	// sprintf("swords ring with the blade's clang (%s)", vr_clash_snd));
	QBUILTIN(qb::sprintf, QSTR(73124, "swords ring with the blade's clang (%s)"), G->vr_clash_snd);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vlen(vr_clash_x - vr_clash_test_at) < 2, sprintf("at the meeting point (%.2f units off)",
	t0 = qbi::vlen(G->vr_clash_x - G->vr_clash_test_at) < 2.0f;
	// vlen(vr_clash_x - vr_clash_test_at)));
	F(OFS_RETURN) = qbi::vlen(G->vr_clash_x - G->vr_clash_test_at);
	QBUILTIN(qb::sprintf, QSTR(73125, "at the meeting point (%.2f units off)"), F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float fastSparks = vr_clash_sparked;
	fastSparks = G->vr_clash_sparked;
	// float fastVol = vr_clash_vol;
	fastVol = G->vr_clash_vol;
	// VR_Test_Check(!VR_Clash_TestCase(VR_MTHING_SWORD, VR_MTHING_SWORD, 6, FALSE, TRUE), "none again within the cooldown");
	qc::VR_Test_Check(float(!qc::VR_Clash_TestCase(G->TRUE_, G->TRUE_, 6.0f, G->cVR_OffHand, G->TRUE_)), QSTR(73126, "none again within the cooldown"));
	// VR_Clash_TestCase(VR_MTHING_SWORD, VR_MTHING_SWORD, 2.5, FALSE, FALSE);
	qc::VR_Clash_TestCase(G->TRUE_, G->TRUE_, 2.5f, G->cVR_OffHand, G->cVR_OffHand);
	// VR_Test_Check(vr_clash_sparked > 0 && vr_clash_sparked < fastSparks && vr_clash_vol < fastVol,
	t0 = (G->vr_clash_sparked > 0.0f) && (G->vr_clash_sparked < fastSparks);
	t0 = t0 && (G->vr_clash_vol < fastVol);
	// vr_clash_vol, fastVol));
	QBUILTIN(qb::sprintf, QSTR(73127, "2.5 m/s: fewer sparks (%.0f, at 6 %.0f), quieter (%.2f, at 6..."), G->vr_clash_sparked, fastSparks, G->vr_clash_vol, fastVol);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// slow0 = vr_clash_slow;
	slow0 = G->vr_clash_slow;
	// VR_Test_Check(!VR_Clash_TestCase(VR_MTHING_SWORD, VR_MTHING_SWORD, 0.8, FALSE, FALSE), "swords at 0.8 m/s: none");
	qc::VR_Test_Check(float(!qc::VR_Clash_TestCase(G->TRUE_, G->TRUE_, 0.800000012f, G->cVR_OffHand, G->cVR_OffHand)), QSTR(73128, "swords at 0.8 m/s: none"));
	// VR_Test_Check(vr_clash_slow > slow0, "... counted as a meeting too slow");
	qc::VR_Test_Check(float(G->vr_clash_slow > slow0), QSTR(73129, "... counted as a meeting too slow"));
	// VR_Test_Check(!VR_Clash_TestCase(VR_MTHING_SWORD, VR_MTHING_SWORD, 6, TRUE, FALSE), "touching already: none");
	qc::VR_Test_Check(float(!qc::VR_Clash_TestCase(G->TRUE_, G->TRUE_, 6.0f, G->TRUE_, G->cVR_OffHand)), QSTR(73130, "touching already: none"));
	// sparks0 = vr_clash_nsparks;
	sparks0 = G->vr_clash_nsparks;
	// tinks0 = vr_clash_ntinks;
	tinks0 = G->vr_clash_ntinks;
	// hit = VR_Clash_TestCase(VR_MTHING_GUN, VR_MTHING_GUN, 6, FALSE, FALSE);
	hit = qc::VR_Clash_TestCase(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 6.0f, G->cVR_OffHand, G->cVR_OffHand);
	// VR_Test_Check(hit, "guns at 6 m/s clash");
	qc::VR_Test_Check(hit, QSTR(73131, "guns at 6 m/s clash"));
	// VR_Test_Check(vr_clash_nsparks == sparks0 && vr_clash_sparked == 0, "guns: no sparks");
	qc::VR_Test_Check(float(float(G->vr_clash_nsparks == sparks0) && float(G->vr_clash_sparked == 0.0f)), QSTR(73132, "guns: no sparks"));
	// VR_Test_Check(vr_clash_ntinks == tinks0, "guns: no tink");
	qc::VR_Test_Check(float(G->vr_clash_ntinks == tinks0), QSTR(73133, "guns: no tink"));
	// VR_Test_Check(strstrofs(vr_clash_snd, "metal_l", 0) >= 0,
	t0 = QBUILTINF(qb::strstrofs, G->vr_clash_snd, QSTR(73134, "metal_l"), 0.0f) >= 0.0f;
	// sprintf("guns: the dull light metal knock (%s)", vr_clash_snd));
	QBUILTIN(qb::sprintf, QSTR(73135, "guns: the dull light metal knock (%s)"), G->vr_clash_snd);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Clash_TestCase(VR_MTHING_SWORD, VR_MTHING_GUN, 6, FALSE, FALSE);
	qc::VR_Clash_TestCase(G->TRUE_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 6.0f, G->cVR_OffHand, G->cVR_OffHand);
	// VR_Test_Check(vr_clash_sparked > 0 && vr_clash_sparked < fastSparks, sprintf("sword on gun: fewer sparks (%.0f)",
	t1 = G->vr_clash_sparked < fastSparks;
	t0 = (G->vr_clash_sparked > 0.0f) && t1;
	// vr_clash_sparked));
	QBUILTIN(qb::sprintf, QSTR(73136, "sword on gun: fewer sparks (%.0f)"), G->vr_clash_sparked);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(strstrofs(vr_clash_snd, "metal_h", 0) >= 0,
	t0 = QBUILTINF(qb::strstrofs, G->vr_clash_snd, QSTR(71845, "metal_h"), 0.0f) >= 0.0f;
	// sprintf("sword on gun: the clank (%s)", vr_clash_snd));
	QBUILTIN(qb::sprintf, QSTR(73137, "sword on gun: the clank (%s)"), G->vr_clash_snd);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Clash_TestCase(VR_MTHING_CLUB, VR_MTHING_SWORD, 6, FALSE, FALSE);
	qc::VR_Clash_TestCase(G->AID_LAVA_NAILS_, G->TRUE_, 6.0f, G->cVR_OffHand, G->cVR_OffHand);
	// VR_Test_Check(vr_clash_sparked == 0 && strstrofs(vr_clash_snd, "wood_m", 0) >= 0,
	t0 = G->vr_clash_sparked == 0.0f && QBUILTINF(qb::strstrofs, G->vr_clash_snd, QSTR(73138, "wood_m"), 0.0f) >= 0.0f;
	// sprintf("club on sword: a thud, no sparks (%s)", vr_clash_snd));
	QBUILTIN(qb::sprintf, QSTR(73139, "club on sword: a thud, no sparks (%s)"), G->vr_clash_snd);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_clash_melee", "0");
	QBUILTIN(qb::cvar_set, QSTR(51723, "vr_clash_melee"), QSTR(53525, "0"));
	// VR_Test_Check(!VR_Clash_TestCase(VR_MTHING_SWORD, VR_MTHING_SWORD, 6, FALSE, FALSE), "melee off: swords none");
	qc::VR_Test_Check(float(!qc::VR_Clash_TestCase(G->TRUE_, G->TRUE_, 6.0f, G->cVR_OffHand, G->cVR_OffHand)), QSTR(73140, "melee off: swords none"));
	// cvar_set("vr_clash_melee", "1");
	QBUILTIN(qb::cvar_set, QSTR(51723, "vr_clash_melee"), QSTR(54853, "1"));
	// cvar_set("vr_clash_ranged", "0");
	QBUILTIN(qb::cvar_set, QSTR(51724, "vr_clash_ranged"), QSTR(53525, "0"));
	// VR_Test_Check(!VR_Clash_TestCase(VR_MTHING_GUN, VR_MTHING_GUN, 6, FALSE, FALSE), "ranged off: guns none");
	qc::VR_Test_Check(float(!qc::VR_Clash_TestCase(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 6.0f, G->cVR_OffHand, G->cVR_OffHand)), QSTR(73141, "ranged off: guns none"));
	// VR_Test_Check(!VR_Clash_TestCase(VR_MTHING_SWORD, VR_MTHING_GUN, 6, FALSE, FALSE), "ranged off: sword on gun none");
	qc::VR_Test_Check(float(!qc::VR_Clash_TestCase(G->TRUE_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 6.0f, G->cVR_OffHand, G->cVR_OffHand)), QSTR(73142, "ranged off: sword on gun none"));
	// cvar_set("vr_clash_ranged", "1");
	QBUILTIN(qb::cvar_set, QSTR(51724, "vr_clash_ranged"), QSTR(54853, "1"));
	// VR_Test_Check(!VR_Clash_TestCase(VR_MTHING_FIST, VR_MTHING_FIST, 6, FALSE, FALSE), "fists: none");
	qc::VR_Test_Check(float(!qc::VR_Clash_TestCase(G->cVR_OffHand, G->cVR_OffHand, 6.0f, G->cVR_OffHand, G->cVR_OffHand)), QSTR(73143, "fists: none"));
	// VR_Clash_Row(VR_Clash_MatOf(VR_MTHING_SWORD), VR_Clash_MatOfWid(WID_SWORD));
	F(OFS_RETURN) = qc::VR_Clash_MatOf(G->TRUE_);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Clash_MatOfWid(13.0f);
	qc::VR_Clash_Row(t0, F(OFS_RETURN));
	// VR_Test_Check(vr_clash_rsparks == 1 && vr_clash_rtink, "enemy: sword on its sword sparks and tinks");
	qc::VR_Test_Check(float(float(G->vr_clash_rsparks == 1.0f) && G->vr_clash_rtink), QSTR(73144, "enemy: sword on its sword sparks and tinks"));
	// VR_Clash_Row(VR_Clash_MatOf(VR_MTHING_GUN), VR_Clash_MatOfWid(WID_AXE));
	F(OFS_RETURN) = qc::VR_Clash_MatOf(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Clash_MatOfWid(2.0f);
	qc::VR_Clash_Row(t0, F(OFS_RETURN));
	// VR_Test_Check(vr_clash_rsparks > 0 && vr_clash_rsparks < 1 && !vr_clash_rtink, "enemy: gun on its axe fewer sparks");
	t0 = (G->vr_clash_rsparks > 0.0f) && (G->vr_clash_rsparks < 1.0f);
	qc::VR_Test_Check(float(t0 && float(!G->vr_clash_rtink)), QSTR(73145, "enemy: gun on its axe fewer sparks"));
	// VR_Clash_Row(VR_Clash_MatOf(VR_MTHING_FIST), VR_Clash_MatOfWid(WID_SWORD));
	F(OFS_RETURN) = qc::VR_Clash_MatOf(G->cVR_OffHand);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Clash_MatOfWid(13.0f);
	qc::VR_Clash_Row(t0, F(OFS_RETURN));
	// VR_Test_Check(vr_clash_rsparks == 0, "enemy: fist on its sword no sparks");
	qc::VR_Test_Check(float(G->vr_clash_rsparks == 0.0f), QSTR(73146, "enemy: fist on its sword no sparks"));
	// cvar_set("vr_clash_melee", ftos(melee));
	QBUILTIN(qb::ftos, melee);
	QBUILTIN(qb::cvar_set, QSTR(51723, "vr_clash_melee"), F(OFS_RETURN));
	// cvar_set("vr_clash_ranged", ftos(ranged));
	QBUILTIN(qb::ftos, ranged);
	QBUILTIN(qb::cvar_set, QSTR(51724, "vr_clash_ranged"), F(OFS_RETURN));
	// cvar_set("vr_clash_speed", ftos(need));
	QBUILTIN(qb::ftos, need);
	QBUILTIN(qb::cvar_set, QSTR(51726, "vr_clash_speed"), F(OFS_RETURN));
	// self.vr_clash_next = 0;
	self.set (&qfields::vr_clash_next, 0.0f);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_ownclash_test.qc:164
void VR_Clash_E2EPlace (float xAcross)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_E2EPlace, 4);
	// localcmd(sprintf("vr_mock_hand main %f 1.2 -0.42 0 40 0\n", 0.18 - xAcross));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73147, "vr_mock_hand main %f 1.2 -0.42 0 40 0\n"), 0.180000007f - xAcross));
	// localcmd("vr_mock_hand off -0.18 1.2 -0.42 0 -40 0\n");
	QBUILTIN(qb::localcmd, QSTR(73148, "vr_mock_hand off -0.18 1.2 -0.42 0 -40 0\n"));
	// };
}

// vr_ownclash_test.qc:171
float VR_Clash_E2EGap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_E2EGap, 2);
	[[maybe_unused]] float t2;
	[[maybe_unused]] float t3;
	[[maybe_unused]] float t5;
	[[maybe_unused]] float t6;
	float t0, t1, t4;
	int b0, b1;
	// entity b0 = VR_Blow(cVR_MainHand);
	b0 = qc::VR_Blow(G->TRUE_);
	// entity b1 = VR_Blow(cVR_OffHand);
	b1 = qc::VR_Blow(G->cVR_OffHand);
	// return VR_AG_SegDist(b0.mh_cp[0], b0.mh_cp[b0.mh_n - 1], b1.mh_cp[0], b1.mh_cp[b1.mh_n - 1]);
	t0 = (E(b0)->mh_n - 1.0f) * 3.0f;
	t1 = (qc::ArrayGet_mh_cp(t0), F(OFS_RETURN));
	t2 = (qc::ArrayGet_mh_cp(t0 + 1.0f), F(OFS_RETURN));
	t3 = (qc::ArrayGet_mh_cp(t0 + 2.0f), F(OFS_RETURN));
	t0 = (E(b1)->mh_n - 1.0f) * 3.0f;
	t4 = (qc::ArrayGet_mh_cp(t0), F(OFS_RETURN));
	t5 = (qc::ArrayGet_mh_cp(t0 + 1.0f), F(OFS_RETURN));
	t6 = (qc::ArrayGet_mh_cp(t0 + 2.0f), F(OFS_RETURN));
	return qc::VR_AG_SegDist(E(b0)->mh_cp_0_, QCPP_LOADV3(b0, QI(t1)), E(b1)->mh_cp_0_, QCPP_LOADV3(b1, QI(t4)));
}

// vr_ownclash_test.qc:178
void VR_Clash_E2EFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_E2EFrame, 2);
	const Ent self = game::self ();
	float h, back, ternary, step, ternary_77503, across, t4, t5;
	// vr_clash_e2e_f = vr_clash_e2e_f + 1;
	G->vr_clash_e2e_f = G->vr_clash_e2e_f + 1.0f;
	// for(h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// if(VRGetEntWeapon(self, h) != WID_SWORD)
		if (((self->weapon * (h != G->cVR_OffHand)) + (self->weapon2 * (h == G->cVR_OffHand))) != 13.0f)
		{
			// VRGiveEntWeapon(self, h, WID_SWORD, 0, 0);
			qc::VRGiveEntWeapon(G->self.ofs (), h, 13.0f, 0.0f, 0.0f);
		}
		// }
		h = h + 1.0f;
	}
	// if(vr_clash_e2e == 1 || vr_clash_e2e == 3)
	t5 = G->vr_clash_e2e == 3.0f;
	if ((G->vr_clash_e2e == 1.0f) || t5)
	{
		// float back = vr_clash_e2e == 3 ? max(0, VR_CLASH_E2E_DROP - vr_clash_e2e_f * VR_CLASH_E2E_SLOW) : 0;
		if (G->vr_clash_e2e == 3.0f)
		{
			t4 = qbi::max_(0.0f, G->vr_reload_out_hand_most - (G->vr_clash_e2e_f * G->VR_CLASH_E2E_SLOW_));
			ternary = t4;
		}
		else
		{
			ternary = 0.0f;
		}
		back = ternary;
		// VR_Clash_E2EPlace(back);
		qc::VR_Clash_E2EPlace(back);
		// if(back > 0 || vr_clash_e2e_f < VR_CLASH_E2E_SETTLE)
		t5 = G->vr_clash_e2e_f < G->VR_MELEE_JUMP_;
		if ((back > 0.0f) || t5)
		{
			// return;
			return;
		}
		// VR_Test_Check(VR_Blow(cVR_MainHand).mh_thing == VR_MTHING_SWORD && VR_Blow(cVR_OffHand).mh_thing == VR_MTHING_SWORD,
		t4 = E(qc::VR_Blow(G->TRUE_))->mh_thing;
		t4 = t4 == G->TRUE_;
		if (QI(t4))
		{
			t5 = E(qc::VR_Blow(G->cVR_OffHand))->mh_thing;
			t5 = t5 == G->TRUE_;
		}
		// "two swords held");
		qc::VR_Test_Check(float(t4 && t5), QSTR(73149, "two swords held"));
		// VR_Test_Check(VR_Clash_E2EGap() > 4, sprintf("the blades apart before the swing (%.1f units)", VR_Clash_E2EGap()));
		t4 = qc::VR_Clash_E2EGap() > 4.0f;
		F(OFS_RETURN) = qc::VR_Clash_E2EGap();
		QBUILTIN(qb::sprintf, QSTR(73150, "the blades apart before the swing (%.1f units)"), F(OFS_RETURN));
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// vr_clash_e2e = vr_clash_e2e + 1;
		G->vr_clash_e2e = G->vr_clash_e2e + 1.0f;
		// vr_clash_e2e_f = 0;
		G->vr_clash_e2e_f = 0.0f;
		// vr_clash_e2e_n = vr_clash_n;
		G->vr_clash_e2e_n = G->vr_clash_n;
		// vr_clash_e2e_s = vr_clash_nsparks;
		G->vr_clash_e2e_s = G->vr_clash_nsparks;
		// vr_clash_e2e_slow = vr_clash_slow;
		G->vr_clash_e2e_slow = G->vr_clash_slow;
		// return;
		return;
	}
	// float step = vr_clash_e2e == 4 ? VR_CLASH_E2E_STEP : VR_CLASH_E2E_SLOW;
	if (G->vr_clash_e2e == 4.0f)
	{
		ternary_77503 = G->VR_MELEE_FREE_GRIP_;
	}
	else
	{
		ternary_77503 = G->VR_CLASH_E2E_SLOW_;
	}
	step = ternary_77503;
	// float across = min(VR_CLASH_E2E_DROP, vr_clash_e2e_f * step);
	across = qbi::min_(G->vr_reload_out_hand_most, G->vr_clash_e2e_f * step);
	// VR_Clash_E2EPlace(across);
	qc::VR_Clash_E2EPlace(across);
	// if(across < VR_CLASH_E2E_DROP || vr_clash_e2e_f < VR_CLASH_E2E_DROP / step + 4)
	t4 = across < G->vr_reload_out_hand_most;
	if (!QI(t4))
	{
		t5 = G->vr_clash_e2e_f < ((G->vr_reload_out_hand_most / step) + 4.0f);
	}
	if (t4 || t5)
	{
		// return; // (and a few frames more for the last pose to arrive)
		return;
	}
	// if(vr_clash_e2e == 2)
	if (G->vr_clash_e2e == 2.0f)
	{
		// VR_Test_Check(vr_clash_n == vr_clash_e2e_n, sprintf("the slow swing (%.2f m/s) made none (%g)",
		t4 = G->vr_clash_n == G->vr_clash_e2e_n;
		// VR_CLASH_E2E_SLOW * 72, vr_clash_n - vr_clash_e2e_n));
		QBUILTIN(qb::sprintf, QSTR(73151, "the slow swing (%.2f m/s) made none (%g)"), 0.576000035f, G->vr_clash_n - G->vr_clash_e2e_n);
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_clash_slow > vr_clash_e2e_slow, sprintf("... its meeting counted as too slow (the blades %.1f "
		t4 = G->vr_clash_slow > G->vr_clash_e2e_slow;
		// "units apart now)", VR_Clash_E2EGap()));
		F(OFS_RETURN) = qc::VR_Clash_E2EGap();
		QBUILTIN(qb::sprintf, QSTR(73153, "... its meeting counted as too slow (the blades %.1f units a..."), F(OFS_RETURN));
		qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
		// vr_clash_e2e = 3;
		G->vr_clash_e2e = 3.0f;
		// vr_clash_e2e_f = 0;
		G->vr_clash_e2e_f = 0.0f;
		// return;
		return;
	}
	// VR_Test_Check(vr_clash_n == vr_clash_e2e_n + 1, sprintf("the fast swing (%.1f m/s) clashed once (%g)",
	t4 = G->vr_clash_n == (G->vr_clash_e2e_n + 1.0f);
	// VR_CLASH_E2E_STEP * 72, vr_clash_n - vr_clash_e2e_n));
	QBUILTIN(qb::sprintf, QSTR(73154, "the fast swing (%.1f m/s) clashed once (%g)"), 3.60000014f, G->vr_clash_n - G->vr_clash_e2e_n);
	qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_clash_nsparks > vr_clash_e2e_s && vr_clash_ntinks > 0, sprintf("... with sparks (%.0f) and a tink, at "
	t4 = (G->vr_clash_nsparks > G->vr_clash_e2e_s) && (G->vr_clash_ntinks > 0.0f);
	// "%v, %.2f m/s", vr_clash_sparked, vr_clash_x, vr_clash_spd));
	QBUILTIN(qb::sprintf, QSTR(73156, "... with sparks (%.0f) and a tink, at %v, %.2f m/s"), G->vr_clash_sparked, G->vr_clash_x, G->vr_clash_spd);
	qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
	// vr_clash_e2e = 0;
	G->vr_clash_e2e = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_ownclash_test.qc:233
void VR_Clash_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_TestFrame, 2);
	float ask;
	int was, oldSelf;
	// if(vr_clash_e2e)
	if (G->vr_clash_e2e != 0.0f)
	{
		// entity was = self;
		was = G->self.ofs ();
		// self = VR_Player();
		G->self = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
		// if(self != world)
		if (G->self != G->world)
		{
			// VR_Clash_E2EFrame();
			qc::VR_Clash_E2EFrame();
		}
		// self = was;
		G->self = Ent (was);
		// return;
		return;
	}
	// float ask = cvar_hget(cvarh_vr_clash_test);
	ask = qbi::cvar_hget(G->cvarh_vr_clash_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = VR_Player();
	G->self = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
	// if(self == world || self.health <= 0)
	if (G->self == G->world || E(G->self)->health <= 0.0f)
	{
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// return; // (asked before the map: run once the player is in it)
		return;
	}
	// cvar_set("vr_clash_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51727, "vr_clash_test"), QSTR(53525, "0"));
	// if(ask == 1)
	if (ask == 1.0f)
	{
		// VR_Clash_TestAll();
		qc::VR_Clash_TestAll();
	}
	// if(ask == 2)
	if (ask == 2.0f)
	{
		// VR_Test_Begin("clashtest2");
		qc::VR_Test_Begin(QSTR(73157, "clashtest2"));
		// VRGiveEntWeapon(self, cVR_MainHand, WID_SWORD, 0, 0);
		qc::VRGiveEntWeapon(G->self.ofs (), G->TRUE_, 13.0f, 0.0f, 0.0f);
		// VRGiveEntWeapon(self, cVR_OffHand, WID_SWORD, 0, 0);
		qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 13.0f, 0.0f, 0.0f);
		// self.vr_clash_next = 0;
		game::self ().set (&qfields::vr_clash_next, 0.0f);
		// vr_clash_e2e = 1;
		G->vr_clash_e2e = 1.0f;
		// vr_clash_e2e_f = 0;
		G->vr_clash_e2e_f = 0.0f;
	}
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Clash_TestLay ()
{
	float *const qg = qcvm->globals;
	qc::VR_Clash_TestLay (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Clash_TestCase ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Clash_TestCase (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_Clash_TestAll ()
{
	float *const qg = qcvm->globals;
	qc::VR_Clash_TestAll ();
	QCPP_DONEG();
}
void VR_Clash_E2EPlace ()
{
	float *const qg = qcvm->globals;
	qc::VR_Clash_E2EPlace (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Clash_E2EGap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Clash_E2EGap ();
}
void VR_Clash_E2EFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Clash_E2EFrame ();
	QCPP_DONEG();
}
void VR_Clash_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Clash_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
