// vr_reload.cpp -- the game code of QuakeC's vr_reload.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_reload.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_reload.h"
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
constexpr int vr_pouch_kind = 1862;
constexpr int vr_reload_sec = 1853;
constexpr int vr_reload_tried = 1873;
constexpr int vr_ammo_passing = 1851;
constexpr int vr_ammo_pass = 1849;
constexpr int vr_pouch_touch = 1906;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int haptic = 71;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int find = 17;
constexpr int setmodel = 4;
constexpr int drawnbounds = 202;
constexpr int setsize = 5;
constexpr int propvalue = 118;
constexpr int modelbounds = 201;
constexpr int particle2 = 67;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int atan2 = 64;
constexpr int carryfrontpouch = 124;
constexpr int ftos = 23;
constexpr int shapenearest = 204;
constexpr int ejectcasings = 75;
constexpr int loadportof = 205;
constexpr int collectfx = 319;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Reload_Precache = 1361;
constexpr int VR_Reload_Immersive = 1362;
constexpr int VR_Reload_ImmersiveFor = 1363;
constexpr int VR_Reload_ImmersiveForInst = 1364;
constexpr int VR_Reload_UsesMag = 1365;
constexpr int VR_Reload_IsFront = 1366;
constexpr int VR_Reload_ManualForInst = 1367;
constexpr int VR_Reload_ManualFor = 1368;
constexpr int VR_Reload_ManualInHand = 1369;
constexpr int VR_Reload_SsgIsOpen = 1370;
constexpr int VR_Reload_SsgBreaks = 1371;
constexpr int VR_Reload_SsgSpentOf = 1372;
constexpr int VR_Reload_SsgFired = 1373;
constexpr int VR_Reload_MagModel = 1374;
constexpr int VR_Reload_MagIn = 1375;
constexpr int VR_Reload_AmmoFor = 1376;
constexpr int VR_Reload_AmmoByMag = 1377;
constexpr int VR_Reload_KindAid = 1378;
constexpr int VR_Reload_GunTakesAid = 1379;
constexpr int VR_Reload_TakeKind = 1380;
constexpr int VR_Reload_PouchLeftHalf = 1381;
constexpr int VR_Reload_HasMagBox = 1382;
constexpr int VR_Reload_MagBoxPos = 1383;
constexpr int VR_Reload_MagBoxUp = 1384;
constexpr int VR_Reload_MagDist = 1385;
constexpr int VR_Reload_MagLineDist = 1386;
constexpr int VR_Reload_Haptic = 1387;
constexpr int VR_Reload_Sound = 1388;
constexpr int VR_Reload_ShellInSound = 1389;
constexpr int VR_Reload_SecondShellThink = 1390;
constexpr int VR_Reload_ShellsIn = 1391;
constexpr int VR_Reload_Log = 1392;
constexpr int VR_Reload_AmmoChanged = 1393;
constexpr int VR_Reload_IsRound = 1394;
constexpr int VR_Reload_MagEmpty = 1395;
constexpr int VR_Reload_NextRound = 1396;
constexpr int VR_Reload_Desc = 1397;
constexpr int VR_Reload_AtPouch = 1398;
constexpr int VR_Reload_MagNailFrame = 1399;
constexpr int VR_Reload_SetModel = 1400;
constexpr int VR_Reload_IsSpentMag = 1401;
constexpr int VR_Reload_RefundFits = 1402;
constexpr int VR_Reload_Refund = 1403;
constexpr int VR_Reload_RoundUse = 1404;
constexpr int VR_Reload_Impact = 1405;
constexpr int VR_Reload_Lose = 1406;
constexpr int VR_Reload_CellSparks = 1407;
constexpr int VR_Reload_SmokerName = 1408;
constexpr int VR_Reload_CellSpent = 1409;
constexpr int VR_Reload_CellSmoke = 1410;
constexpr int VR_Reload_RoundThink = 1411;
constexpr int VR_Reload_MakeRoom = 1412;
constexpr int VR_Reload_RoundBoom = 1413;
constexpr int VR_Reload_MakeRound = 1414;
constexpr int VR_Reload_MarkFresh = 1415;
constexpr int VR_Reload_SeatedMagAngles = 1416;
constexpr int VR_Reload_MagOutWay = 1417;
constexpr int VR_Reload_MagFly = 1418;
constexpr int VR_Reload_Eject = 1419;
constexpr int VR_Reload_MagOutVel = 1420;
constexpr int VR_Reload_MagOutRelease = 1421;
constexpr int VR_Reload_MagOutStart = 1422;
constexpr int VR_Reload_EjectOut = 1423;
constexpr int VR_Reload_MagOutFrame = 1424;
constexpr int VR_Reload_SeatMagInto = 1425;
constexpr int VR_Reload_SeatMag = 1426;
constexpr int VR_Reload_PortRadius = 1427;
constexpr int VR_Reload_PortRadiusOf = 1428;
constexpr int VR_Reload_PortRadiusIn = 1429;
constexpr int VR_Reload_MagRadius = 1430;
constexpr int VR_Reload_MagRef = 1431;
constexpr int VR_Reload_MagFits = 1432;
constexpr int VR_Reload_MagAtWell = 1433;
constexpr int VR_Reload_KindOf = 1434;
constexpr int VR_Reload_Corded = 1435;
constexpr int VR_Reload_PlayerFrame = 1436;
constexpr int VR_Reload_PouchKind = 1437;
constexpr int VR_Reload_Take = 1438;
constexpr int VR_Reload_LetGo = 1439;
constexpr int VR_Reload_IsAmmoBox = 1440;
constexpr int VR_Reload_PouchTakesBox = 1441;
constexpr int VR_Reload_HitFrame = 1442;
constexpr int VR_Reload_SnapRate = 1443;
constexpr int VR_Reload_MagFrame = 1444;
constexpr int VR_Reload_SsgSetToggled = 1445;
constexpr int VR_Reload_SsgBreak = 1446;
constexpr int VR_Reload_SsgClose = 1447;
constexpr int VR_Reload_SsgHit = 1448;
constexpr int VR_Reload_SsgFrame = 1449;
constexpr int VR_Reload_GrabCandidate = 1450;
constexpr int VR_Reload_SsgFrameWhere = 1451;
constexpr int VR_Reload_HandFrame = 1452;
constexpr int VR_Reload_RoundRef = 1453;
constexpr int VR_Reload_FrontFits = 1454;
constexpr int VR_Reload_FrontLiesWithin = 1455;
constexpr int VR_Reload_FrontLies = 1456;
constexpr int VR_Reload_LoadInto = 1457;
constexpr int VR_Reload_Load = 1458;
constexpr int VR_Reload_HeldFrame = 1459;
constexpr int VR_Reload_RoundAxis = 1460;
constexpr int VR_Reload_LooseFits = 1461;
constexpr int VR_Reload_LooseDist = 1462;
constexpr int VR_Reload_FreshLeft = 1463;
constexpr int VR_Reload_LooseFrame = 1464;
constexpr int VR_Reload_PouchDist = 1465;
constexpr int VR_Reload_PouchCatchFrame = 1466;
constexpr int VR_Reload_PouchOn = 1467;
constexpr int VR_Reload_PouchContact = 1468;
constexpr int VR_Reload_PouchMagCount = 1469;
constexpr int VR_Reload_PouchMagTop = 1470;
constexpr int VR_Reload_PouchMagDist = 1471;
constexpr int VR_Reload_PouchReach = 1472;
constexpr int VR_Reload_PouchNearHand = 1473;
constexpr int VR_Reload_PouchCos = 1474;
constexpr int VR_Reload_PouchFrame = 1475;
constexpr int VR_Reload_PropAmmoFor = 1476;
constexpr int VR_Reload_PropTakes = 1477;
constexpr int VR_Reload_PropRoom = 1478;
constexpr int VR_Reload_PropLies = 1479;
constexpr int VR_Reload_PropSlide = 1480;
constexpr int VR_Reload_IntoProp = 1481;
constexpr int VR_Reload_PropRound = 1482;
constexpr int VR_Reload_PropsFrame = 1483;
constexpr int VR_Reload_LevelEnd = 1484;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_reload.qc:114
void VR_Reload_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Precache, 2);
	// precache_model(VR_RELOAD_SHELL);
	I(OFS_PARM0) = G->VR_RELOAD_SHELL_;
	QCPP_BUILTIN(126780, 1, 19); // precache_model
	// precache_model(VR_RELOAD_PAIR);
	I(OFS_PARM0) = G->VR_RELOAD_PAIR_;
	QCPP_BUILTIN(126782, 1, 19); // precache_model
	// precache_model("progs/vr_mag_nail.mdl"); // the magazines (make_mags.py)
	I(OFS_PARM0) = QSTR(54696, "progs/vr_mag_nail.mdl");
	QCPP_BUILTIN(126784, 1, 19); // precache_model
	// precache_model("progs/vr_mag_snail.mdl");
	I(OFS_PARM0) = QSTR(54697, "progs/vr_mag_snail.mdl");
	QCPP_BUILTIN(126786, 1, 19); // precache_model
	// precache_model("progs/vr_mag_light.mdl");
	I(OFS_PARM0) = QSTR(54698, "progs/vr_mag_light.mdl");
	QCPP_BUILTIN(126788, 1, 19); // precache_model
	// precache_model("progs/vr_mag_npistol.mdl"); // the nail pistol's (make_nailpistol_mags.py)
	I(OFS_PARM0) = QSTR(54699, "progs/vr_mag_npistol.mdl");
	QCPP_BUILTIN(126790, 1, 19); // precache_model
	// precache_model(VR_RELOAD_ROCKET); // the launchers' rounds (make_rounds.py)
	I(OFS_PARM0) = G->VR_RELOAD_ROCKET_;
	QCPP_BUILTIN(126792, 1, 19); // precache_model
	// precache_model(VR_RELOAD_GRENADE);
	I(OFS_PARM0) = G->VR_RELOAD_GRENADE_;
	QCPP_BUILTIN(126794, 1, 19); // precache_model
	// precache_model(VR_RELOAD_MULTI);
	I(OFS_PARM0) = G->VR_RELOAD_MULTI_;
	QCPP_BUILTIN(126796, 1, 19); // precache_model
	// precache_model(VR_RELOAD_PROX);
	I(OFS_PARM0) = G->VR_RELOAD_PROX_;
	QCPP_BUILTIN(126798, 1, 19); // precache_model
	// precache_sound("vr/reload_mag_in.wav");  // a magazine seated
	I(OFS_PARM0) = QSTR(54700, "vr/reload_mag_in.wav");
	QCPP_BUILTIN(126800, 1, 18); // precache_sound
	// precache_sound("vr/reload_mag_out.wav"); // and released
	I(OFS_PARM0) = QSTR(54701, "vr/reload_mag_out.wav");
	QCPP_BUILTIN(126802, 1, 18); // precache_sound
	// precache_sound("vr/reload_pouch.wav");    // a round taken from the pouch, or put back
	I(OFS_PARM0) = QSTR(54702, "vr/reload_pouch.wav");
	QCPP_BUILTIN(126804, 1, 18); // precache_sound
	// precache_sound("vr/reload_shell_in.wav");   // a shell pushed into the port: three takes (recorded,
	I(OFS_PARM0) = QSTR(54703, "vr/reload_shell_in.wav");
	QCPP_BUILTIN(126806, 1, 18); // precache_sound
	// precache_sound("vr/reload_shell_in_2.wav"); // make_reload_shell_sounds.py), one picked at random per insert
	I(OFS_PARM0) = QSTR(54704, "vr/reload_shell_in_2.wav");
	QCPP_BUILTIN(126808, 1, 18); // precache_sound
	// precache_sound("vr/reload_shell_in_3.wav");
	I(OFS_PARM0) = QSTR(54705, "vr/reload_shell_in_3.wav");
	QCPP_BUILTIN(126810, 1, 18); // precache_sound
	// precache_sound("vr/reload_empty.wav");    // the pouch found empty
	I(OFS_PARM0) = QSTR(54706, "vr/reload_empty.wav");
	QCPP_BUILTIN(126812, 1, 18); // precache_sound
	// precache_sound("vr/reload_blocked.wav");  // a shell held to a full shotgun: the gate won't open
	I(OFS_PARM0) = QSTR(54707, "vr/reload_blocked.wav");
	QCPP_BUILTIN(126814, 1, 18); // precache_sound
	// precache_sound("vr/reload_full.wav");     // the last shell in: the tube full
	I(OFS_PARM0) = QSTR(54708, "vr/reload_full.wav");
	QCPP_BUILTIN(126816, 1, 18); // precache_sound
	// precache_sound("vr/pack_full.wav");       // a box put away while full up of it (vr_carry.qc VR_Carry_FullCue)
	I(OFS_PARM0) = QSTR(54265, "vr/pack_full.wav");
	QCPP_BUILTIN(126818, 1, 18); // precache_sound
	// precache_sound("vr/reload_ssg_open.wav");  // the super shotgun broken open (make_reload_ssg_sounds.py),
	I(OFS_PARM0) = QSTR(54709, "vr/reload_ssg_open.wav");
	QCPP_BUILTIN(126820, 1, 18); // precache_sound
	// precache_sound("vr/reload_ssg_eject.wav"); // its shells thrown out (make_sounds.py),
	I(OFS_PARM0) = QSTR(54710, "vr/reload_ssg_eject.wav");
	QCPP_BUILTIN(126822, 1, 18); // precache_sound
	// precache_sound("vr/reload_ssg_close.wav"); // and snapped shut
	I(OFS_PARM0) = QSTR(54711, "vr/reload_ssg_close.wav");
	QCPP_BUILTIN(126824, 1, 18); // precache_sound
	// precache_sound("gunclick.wav");            // fired open: the dry click
	I(OFS_PARM0) = QSTR(54712, "gunclick.wav");
	QCPP_BUILTIN(126826, 1, 18); // precache_sound
	// precache_sound("vr/shell_tink1.wav");     // a round knocking about (the spent shells' tinks)
	I(OFS_PARM0) = QSTR(54713, "vr/shell_tink1.wav");
	QCPP_BUILTIN(126828, 1, 18); // precache_sound
	// precache_sound("vr/shell_tink2.wav");
	I(OFS_PARM0) = QSTR(54714, "vr/shell_tink2.wav");
	QCPP_BUILTIN(126830, 1, 18); // precache_sound
	// precache_sound("vr/shell_tink3.wav");
	I(OFS_PARM0) = QSTR(54715, "vr/shell_tink3.wav");
	QCPP_BUILTIN(126832, 1, 18); // precache_sound
	// };
}

// vr_reload.qc:150
float VR_Reload_Immersive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Immersive, 1);
	float t1 = F(79471); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_Reload_BestMode() == QVR_RELOADMODE_IMMERSIVE && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
	F(OFS_RETURN) = qc::VR_Reload_BestMode();
	t0 = F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::getWeaponMode();
		t1 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	return t0 && t1;
}

// vr_reload.qc:156
float VR_Reload_ImmersiveFor (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ImmersiveFor, 2);
	float t1 = F(79471); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_Reload_ModeOf(xWeapon) == QVR_RELOADMODE_IMMERSIVE && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
	F(OFS_RETURN) = qc::VR_Reload_ModeOf(xWeapon);
	t0 = F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::getWeaponMode();
		t1 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	return t0 && t1;
}

// vr_reload.qc:162
float VR_Reload_ImmersiveForInst (float xWeapon, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ImmersiveForInst, 3);
	float t1 = F(79471); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_Reload_ModeOfInst(xWeapon, xInst) == QVR_RELOADMODE_IMMERSIVE && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
	F(OFS_RETURN) = qc::VR_Reload_ModeOfInst(xWeapon, xInst);
	t0 = F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::getWeaponMode();
		t1 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	return t0 && t1;
}

// vr_reload.qc:168
float VR_Reload_UsesMag (float xWeapon)
{
	const FnFrame frame (fnum::VR_Reload_UsesMag, 8);
	float t0;
	// return xWeapon == WID_NAILGUN || xWeapon == WID_SUPER_NAILGUN || xWeapon == WID_LIGHTNING || xWeapon == WID_NAILPISTOL;
	t0 = (xWeapon == 6.0f) || (xWeapon == 7.0f);
	t0 = t0 || (xWeapon == 11.0f);
	return t0 || (xWeapon == 29.0f);
}

// vr_reload.qc:174
float VR_Reload_IsFront (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IsFront, 6);
	float t0;
	// return (xWeapon == WID_GRENADE_LAUNCHER || xWeapon == WID_PROXIMITY_GUN || xWeapon == WID_ROCKET_LAUNCHER) &&
	t0 = (xWeapon == 8.0f) || (xWeapon == 9.0f);
	t0 = t0 || (xWeapon == 10.0f);
	if (QI(t0))
	{
		// cvar_hget(cvarh_vr_reload_front);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_front);
	}
	return t0 && F(OFS_RETURN);
}

// vr_reload.qc:182
float VR_Reload_ManualForInst (float xWeapon, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ManualForInst, 3);
	float t3 = F(77504); // (read before written on a path: the VM's slot)
	float t0;
	bool t1, t2;
	// return VR_Reload_ImmersiveForInst(xWeapon, xInst) && (xWeapon == WID_SHOTGUN || VR_Reload_UsesMag(xWeapon) ||
	t0 = qc::VR_Reload_ImmersiveForInst(xWeapon, xInst);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = xWeapon == 4.0f;
		if (!t1)
		{
			F(OFS_RETURN) = qc::VR_Reload_UsesMag(xWeapon);
		}
		// xWeapon == WID_REVOLVER || // (its cylinder swung out, a shell at a time: vr_revolver.qc)
		t2 = xWeapon == 31.0f;
		t1 = (t1 || F(OFS_RETURN)) || t2;
		if (!t1)
		{
			// VR_Reload_IsFront(xWeapon) || (xWeapon == WID_SUPER_SHOTGUN && (AD_Widowmaker(xInst) || cvar_hget(cvarh_vr_reload_ssg_break))));
			F(OFS_RETURN) = qc::VR_Reload_IsFront(xWeapon);
		}
		t1 = t1 || F(OFS_RETURN);
		if (!t1)
		{
			t2 = xWeapon == 5.0f;
			if (t2)
			{
				t3 = qc::AD_Widowmaker(xInst);
				if (!(t3 != 0.0f))
				{
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_ssg_break);
				}
				t3 = t3 || F(OFS_RETURN);
			}
			t2 = t2 && t3;
		}
		t1 = t1 || t2;
	}
	return t0 && t1;
}

// vr_reload.qc:191
float VR_Reload_ManualFor (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ManualFor, 3);
	// return VR_Reload_ManualForInst(xWeapon, world);
	return qc::VR_Reload_ManualForInst(xWeapon, G->world.ofs ());
}

// vr_reload.qc:206
float VR_Reload_ManualInHand (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ManualInHand, 2);
	float t0, t4;
	// if(VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay(p) != 0.0f;
	if (QI(t0))
	{
		// return VR_FlatReload_ProcIn(p, xHand);
		return qc::VR_FlatReload_ProcIn(p, xHand);
	}
	// return VR_Reload_ManualForInst(VRGetEntWeapon(p, xHand), VRGetEntWeaponInst(p, xHand));
	t4 = (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand));
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, xHand);
	return qc::VR_Reload_ManualForInst(t4, QI(F(OFS_RETURN)));
}

// vr_reload.qc:220
float VR_Reload_SsgIsOpen (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgIsOpen, 9);
	float t9 = F(79483); // (read before written on a path: the VM's slot)
	float t4, t5;
	// return VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && (VR_Reload_ManualInHand(p, xHand) || VR_FlatReload_SsgBreaks(p, xHand)) &&
	t5 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	t4 = ((E(p)->weapon * (xHand != G->cVR_OffHand)) + t5) == 5.0f;
	if (QI(t4))
	{
		t5 = qc::VR_Reload_ManualInHand(p, xHand);
		if (!(t5 != 0.0f))
		{
			F(OFS_RETURN) = qc::VR_FlatReload_SsgBreaks(p, xHand);
		}
		t5 = t5 || F(OFS_RETURN);
	}
	t4 = t4 && t5;
	if (QI(t4))
	{
		// (VRGetEntWeaponFlags(p, xHand) & QVR_WPNFLAG_SSG_OPEN) && !AD_WidowmakerIn(p, xHand);
		t9 = (float)((int)((E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->FL_MONSTER_);
	}
	t4 = t4 && t9;
	if (QI(t4))
	{
		t9 = !qc::AD_WidowmakerIn(p, xHand);
	}
	return t4 && t9;
}

// vr_reload.qc:227
float VR_Reload_SsgBreaks (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgBreaks, 9);
	float t4, t5;
	// return VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && VR_Reload_ManualInHand(p, xHand) && !AD_WidowmakerIn(p, xHand);
	t5 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	t4 = ((E(p)->weapon * (xHand != G->cVR_OffHand)) + t5) == 5.0f && qc::VR_Reload_ManualInHand(p, xHand);
	if (QI(t4))
	{
		t5 = !qc::AD_WidowmakerIn(p, xHand);
	}
	return t4 && t5;
}

// vr_reload.qc:233
float VR_Reload_SsgSpentOf (float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgSpentOf, 3);
	// return floor((xFlags & QVR_WPNFLAG_SSG_SPENT) / QVR_WPNFLAG_SSG_SPENT_ONE);
	return qbi::floor((float)((int)xFlags & (int)G->QVR_WPNFLAG_SSG_SPENT_) / G->QVR_VRBITS0_OFFHAND_RELOADING_);
}

// vr_reload.qc:240
void VR_Reload_SsgFired (float xHand, float xCount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgFired, 3);
	const Ent self = game::self ();
	float f, spent, t4;
	// if(!VR_Reload_SsgBreaks(self, xHand) && !VR_FlatReload_SsgBreaks(self, xHand))
	if (!qc::VR_Reload_SsgBreaks(G->self.ofs (), xHand) && !qc::VR_FlatReload_SsgBreaks(G->self.ofs (), xHand))
	{
		// return;
		return;
	}
	// float f = VRGetEntWeaponFlags(self, xHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// float spent = min(2, VR_Reload_SsgSpentOf(f) + xCount);
	t4 = qc::VR_Reload_SsgSpentOf(f) + xCount;
	spent = qbi::min_(2.0f, t4);
	// VRSetEntWeaponFlags(self, xHand, (f - (f & QVR_WPNFLAG_SSG_SPENT)) | (spent * QVR_WPNFLAG_SSG_SPENT_ONE));
	qc::VRSetEntWeaponFlags(G->self.ofs (), xHand, (float)((int)(f - (float)((int)f & (int)G->QVR_WPNFLAG_SSG_SPENT_)) | (int)(spent * G->QVR_VRBITS0_OFFHAND_RELOADING_)));
	// self.vr_ssg_fired = time;
	self.set (&qfields::vr_ssg_fired, G->time);
	// };
}

// vr_reload.qc:253
int VR_Reload_MagModel (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagModel, 2);
	// if(xWeapon == WID_SUPER_NAILGUN)
	if (xWeapon == 7.0f)
	{
		// return "progs/vr_mag_snail.mdl";
		return QSTR(54697, "progs/vr_mag_snail.mdl");
	}
	// if(xWeapon == WID_LIGHTNING)
	if (xWeapon == 11.0f)
	{
		// return "progs/vr_mag_light.mdl";
		return QSTR(54698, "progs/vr_mag_light.mdl");
	}
	// if(xWeapon == WID_NAILPISTOL)
	if (xWeapon == 29.0f)
	{
		// return "progs/vr_mag_npistol.mdl"; // (make_nailpistol_mags.py)
		return QSTR(54699, "progs/vr_mag_npistol.mdl");
	}
	// return "progs/vr_mag_nail.mdl";
	return QSTR(54696, "progs/vr_mag_nail.mdl");
}

// vr_reload.qc:272
float VR_Reload_MagIn (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagIn, 17);
	float w, f, t8, t9;
	// float w = VRGetEntWeapon(p, xHand);
	w = (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand));
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// return p.ishuman && !VR_FlatPlay(p) && VR_Reload_ImmersiveForInst(w, VRGetEntWeaponInst(p, xHand)) && VR_Reload_UsesMag(w) &&
	t8 = E(p)->ishuman;
	t9 = t8 != 0.0f;
	if (QI(t9))
	{
		t9 = !qc::VR_FlatPlay(p);
	}
	t8 = t8 && t9;
	if (QI(t8))
	{
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, xHand);
		F(OFS_RETURN) = qc::VR_Reload_ImmersiveForInst(w, QI(F(OFS_RETURN)));
	}
	t8 = (t8 && F(OFS_RETURN)) && qc::VR_Reload_UsesMag(w);
	if (QI(t8))
	{
		// !(f & QVR_WPNFLAG_NOMAG);
		t9 = !(float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	return t8 && t9;
}

// vr_reload.qc:282
float VR_Reload_AmmoFor (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_AmmoFor, 10);
	float w, t5;
	// float w = VRGetEntWeapon(p, xHand);
	t5 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	w = (E(p)->weapon * (xHand != G->cVR_OffHand)) + t5;
	// if(!p.ishuman || !VR_Reload_ManualInHand(p, xHand))
	if (!E(p)->ishuman || !qc::VR_Reload_ManualInHand(p, xHand))
	{
		// return -1;
		return -1.0f;
	}
	// return WeaponIdToAmmoId(w, VRGetEntWeaponFlags(p, xHand));
	return qc::WeaponIdToAmmoId(w, (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand)));
}

// vr_reload.qc:306
float VR_Reload_AmmoByMag (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_AmmoByMag, 3);
	float other;
	int was;
	// if(!p.ishuman || VR_FlatPlay(p) || !VR_Reload_ManualInHand(p, xHand))
	if ((!E(p)->ishuman || qc::VR_FlatPlay(p)) || !qc::VR_Reload_ManualInHand(p, xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// float other = VR_HasOtherAmmo(xHand);
	other = qc::VR_HasOtherAmmo(xHand);
	// self = was;
	G->self = Ent (was);
	// return other;
	return other;
}

// vr_reload.qc:320
float VR_Reload_KindAid (int p, float xHand, float xAdvanced)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_KindAid, 18);
	float f, ternary, t10;
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
	f = f - (float)((int)f & (int)G->TRUE_);
	// return WeaponIdToAmmoId(VRGetEntWeapon(p, xHand), xAdvanced ? f | QVR_WPNFLAG_USE_SECONDARY_AMMO : f);
	t10 = (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand));
	if (xAdvanced != 0.0f)
	{
		ternary = (float)((int)f | (int)G->TRUE_);
	}
	else
	{
		ternary = f;
	}
	return qc::WeaponIdToAmmoId(t10, ternary);
}

// vr_reload.qc:331
float VR_Reload_GunTakesAid (int p, float xHand, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_GunTakesAid, 4);
	float own, t5;
	// vr_reload_mixed = FALSE;
	G->vr_reload_mixed = G->cVR_OffHand;
	// float own = VR_Reload_AmmoFor(p, xHand);
	own = qc::VR_Reload_AmmoFor(p, xHand);
	// if(own < 0)
	if (own < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(own == xAid)
	if (own == xAid)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(!VR_Reload_AmmoByMag(p, xHand) || (VR_Reload_KindAid(p, xHand, FALSE) != xAid && VR_Reload_KindAid(p, xHand, TRUE) != xAid))
	if (!qc::VR_Reload_AmmoByMag(p, xHand) || (qc::VR_Reload_KindAid(p, xHand, G->cVR_OffHand) != xAid && qc::VR_Reload_KindAid(p, xHand, G->TRUE_) != xAid))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Reload_UsesMag(VRGetEntWeapon(p, xHand)) && VRGetEntWeaponClip(p, xHand) > 0)
	t5 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	if (!qc::VR_Reload_UsesMag((E(p)->weapon * (xHand != G->cVR_OffHand)) + t5) && qc::VRGetEntWeaponClip(p, xHand) > 0.0f)
	{
		// vr_reload_mixed = TRUE; // (rounds of the other kind in its tube: fire or eject them first)
		G->vr_reload_mixed = G->TRUE_;
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:359
void VR_Reload_TakeKind (float xHand, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TakeKind, 3);
	const Ent self = game::self ();
	float adv, f, ternary;
	int ternary_77504;
	// if(VR_Reload_AmmoFor(self, xHand) == xAid || !VR_Reload_AmmoByMag(self, xHand))
	if (qc::VR_Reload_AmmoFor(G->self.ofs (), xHand) == xAid || !qc::VR_Reload_AmmoByMag(G->self.ofs (), xHand))
	{
		// return;
		return;
	}
	// float adv = VR_Reload_KindAid(self, xHand, TRUE) == xAid;
	adv = qc::VR_Reload_KindAid(G->self.ofs (), xHand, G->TRUE_) == xAid;
	// if(!adv && VR_Reload_KindAid(self, xHand, FALSE) != xAid)
	if (!adv && qc::VR_Reload_KindAid(G->self.ofs (), xHand, G->cVR_OffHand) != xAid)
	{
		// return;
		return;
	}
	// float f = VRGetEntWeaponFlags(self, xHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
	f = f - (float)((int)f & (int)G->TRUE_);
	// VRSetEntWeaponFlags(self, xHand, adv ? f | QVR_WPNFLAG_USE_SECONDARY_AMMO : f);
	if (adv != 0.0f)
	{
		ternary = (float)((int)f | (int)G->TRUE_);
	}
	else
	{
		ternary = f;
	}
	qc::VRSetEntWeaponFlags(G->self.ofs (), xHand, ternary);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor(xHand);
	// VR_Reload_Log(sprintf("hand %g's gun takes the round's kind: it fires %s now", xHand, adv ? "its other ammo" :
	if (adv != 0.0f)
	{
		ternary_77504 = QSTR(54717, "its other ammo");
		// "its own ammo")); // (vr_ammomags_test.qc)
	}
	else
	{
		ternary_77504 = QSTR(54718, "its own ammo");
	}
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54716, "hand %g's gun takes the round's kind: it fires %s now"), xHand, ternary_77504)));
	// };
}

// vr_reload.qc:380
float VR_Reload_PouchLeftHalf (int p, glm::vec3 xPoint)
{
	const FnFrame frame (fnum::VR_Reload_PouchLeftHalf, 6);
	// return (xPoint - p.ammopouchpos) * p.ammopouchy > 0;
	return qdot(xPoint - E(p)->ammopouchpos, E(p)->ammopouchy) > 0.0f;
}

namespace
{
// pouch (his note e1m1_2026-11-30_17-17-46): a gun whose ammo follows the rounds loaded (VR_Reload_AmmoByMag, two kinds
// by magazine: the nail pistol's, the nailguns' plain and lava) splits the pouch in halves only while p carries both
// kinds; with one, the usual layout of that one. 0: the plain kind (or none at all), 1: the other kind alone, 2: both,
// the halves (plain right, the other left).
float reloadPouchKinds (int p, float xHand)
{
	const float plain = VR_AmmoUtil_GetAmmoCountByAmmoId(p, VR_Reload_KindAid(p, xHand, 0.0f));
	const float other = VR_AmmoUtil_GetAmmoCountByAmmoId(p, VR_Reload_KindAid(p, xHand, 1.0f));
	if (other < 1.0f)
	{
		return 0.0f;
	}
	return plain < 1.0f ? 1.0f : 2.0f;
}

// The kind (TRUE: the other) a by-magazine gun in xHand takes from the pouch at xPoint: its half when split, else the
// one kind carried.
float reloadPouchOtherKindAt (int p, float xHand, glm::vec3 xPoint)
{
	const float kinds = reloadPouchKinds(p, xHand);
	if (kinds == 2.0f)
	{
		return VR_Reload_PouchLeftHalf(p, xPoint);
	}
	return kinds == 1.0f ? 1.0f : 0.0f;
}
} // namespace

// vr_reload.qc:387
float VR_Reload_HasMagBox (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_HasMagBox, 2);
	glm::vec3 ternary;
	// return VR_HAND_FIELD(p, xHand, magboxx, offmagboxx) != '0 0 0';
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->magboxx;
	}
	else
	{
		ternary = E(p)->offmagboxx;
	}
	return qvne(ternary, glm::vec3(0.0f, 0.0f, 0.0f));
}

// vr_reload.qc:392
glm::vec3 VR_Reload_MagBoxPos (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagBoxPos, 2);
	glm::vec3 ternary;
	// return VR_HAND_FIELD(p, xHand, magboxpos, offmagboxpos);
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->magboxpos;
		return ternary;
	}
	ternary = E(p)->offmagboxpos;
	return ternary;
}

// vr_reload.qc:398
glm::vec3 VR_Reload_MagBoxUp (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagBoxUp, 2);
	glm::vec3 ternary;
	// return VR_HAND_FIELD(p, xHand, magboxx, offmagboxx);
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->magboxx;
		return ternary;
	}
	ternary = E(p)->offmagboxx;
	return ternary;
}

// vr_reload.qc:404
float VR_Reload_MagDist (int p, float xHand, glm::vec3 xPoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagDist, 3);
	float i, len2, t0;
	glm::vec3 ternary, c, d, nearest, a, ternary_77520, ternary_77523, ternary_77526, ternary_77529, ternary_77532, v0;
	// if(!VR_Reload_HasMagBox(p, xHand))
	t0 = qc::VR_Reload_HasMagBox(p, xHand);
	if (!QI(t0))
	{
		// return vlen(xPoint - VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos));
		if (xHand == G->TRUE_)
		{
			ternary = E(p)->loadportpos;
		}
		else
		{
			ternary = E(p)->offloadportpos;
		}
		return qbi::vlen(xPoint - ternary);
	}
	// vector c = VR_Reload_MagBoxPos(p, xHand);
	c = qc::VR_Reload_MagBoxPos(p, xHand);
	// vector d = xPoint - c;
	d = xPoint - c;
	// vector nearest = c;
	nearest = c;
	// for(float i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 3.0f)) break;
		// vector a = i == 0 ? VR_HAND_FIELD(p, xHand, magboxx, offmagboxx)
		if (i == 0.0f)
		{
			if (xHand == G->TRUE_)
			{
				ternary_77520 = E(p)->magboxx;
			}
			else
			{
				ternary_77520 = E(p)->offmagboxx;
			}
			ternary_77523 = ternary_77520;
			// : i == 1 ? VR_HAND_FIELD(p, xHand, magboxy, offmagboxy)
		}
		else
		{
			if (i == 1.0f)
			{
				if (xHand == G->TRUE_)
				{
					ternary_77526 = E(p)->magboxy;
				}
				else
				{
					ternary_77526 = E(p)->offmagboxy;
				}
				ternary_77529 = ternary_77526;
				// : VR_HAND_FIELD(p, xHand, magboxz, offmagboxz);
			}
			else
			{
				if (xHand == G->TRUE_)
				{
					ternary_77532 = E(p)->magboxz;
				}
				else
				{
					ternary_77532 = E(p)->offmagboxz;
				}
				ternary_77529 = ternary_77532;
			}
			ternary_77523 = ternary_77529;
		}
		a = ternary_77523;
		// float len2 = a * a;
		len2 = qdot(a, a);
		// if(len2 > 0)
		if (len2 > 0.0f)
		{
			// nearest = nearest + a * max(-1, min(1, (d * a) / len2));
			v0 = a * qbi::max_(-1.0f, qbi::min_(1.0f, qdot(d, a) / len2));
			nearest = nearest + v0;
		}
		// }
		i = i + 1.0f;
	}
	// return vlen(xPoint - nearest);
	return qbi::vlen(xPoint - nearest);
}

// vr_reload.qc:428
float VR_Reload_MagLineDist (int p, float xHand, glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagLineDist, 2);
	float n, best, i;
	// float n = max(1, min(24, ceil(vlen(xTo - xFrom))));
	F(OFS_RETURN) = qbi::ceil(qbi::vlen(xTo - xFrom));
	n = qbi::max_(1.0f, qbi::min_(24.0f, F(OFS_RETURN)));
	// float best = 999999;
	best = 999999.0f;
	// for(float i = 0; i <= n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i <= n)) break;
		// best = min(best, VR_Reload_MagDist(p, xHand, xFrom + (xTo - xFrom) * (i / n)));
		F(OFS_RETURN) = qc::VR_Reload_MagDist(p, xHand, xFrom + ((xTo - xFrom) * (i / n)));
		best = qbi::min_(best, F(OFS_RETURN));
		// }
		i = i + 1.0f;
	}
	// return best;
	return best;
}

// vr_reload.qc:442
void VR_Reload_Haptic (int p, float xHand, float xDuration, float xFrequency, float xAmplitude)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Haptic, 2);
	float k;
	int oldSelf;
	// float k = cvar_hget(cvarh_vr_reload_haptics);
	k = qbi::cvar_hget(G->cvarh_vr_reload_haptics);
	// if(!p.ishuman || k <= 0)
	if ((!E(p)->ishuman) || (k <= 0.0f))
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// haptic(xHand, 0.0, xDuration, xFrequency, min(1, xAmplitude * k));
	F(OFS_RETURN) = qbi::min_(1.0f, xAmplitude * k);
	QBUILTIN(qb::haptic, xHand, 0.0f, xDuration, xFrequency, F(OFS_RETURN));
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_reload.qc:455
void VR_Reload_Sound (int e, float xChannel, int xSample, float xVolume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Sound, 2);
	float v;
	// float v = xVolume * cvar_hget(cvarh_vr_reload_volume);
	v = xVolume * qbi::cvar_hget(G->cvarh_vr_reload_volume);
	// if(v > 0)
	if (v > 0.0f)
	{
		// VR_SoundVaried(e, xChannel, xSample, min(1, v), ATTN_NORM);
		F(OFS_RETURN) = qbi::min_(1.0f, v);
		qc::VR_SoundVaried(e, xChannel, xSample, F(OFS_RETURN), G->TRUE_);
	}
	// };
}

// vr_reload.qc:466
int VR_Reload_ShellInSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ShellInSound, 1);
	float k;
	int ternary, ternary_77501;
	// float k = floor(random() * 3);
	k = qbi::floor(qbi::random() * 3.0f);
	// return k < 1 ? "vr/reload_shell_in.wav" : (k < 2 ? "vr/reload_shell_in_2.wav" : "vr/reload_shell_in_3.wav");
	if (k < 1.0f)
	{
		ternary = QSTR(54703, "vr/reload_shell_in.wav");
		return ternary;
	}
	if (k < 2.0f)
	{
		ternary_77501 = QSTR(54704, "vr/reload_shell_in_2.wav");
	}
	else
	{
		ternary_77501 = QSTR(54705, "vr/reload_shell_in_3.wav");
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_reload.qc:474
void VR_Reload_SecondShellThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SecondShellThink, 3);
	const Ent self = game::self ();
	float v, t0, t1, t2;
	// float v = self.cnt * cvar_hget(cvarh_vr_reload_volume);
	t0 = self->cnt;
	v = t0 * qbi::cvar_hget(G->cvarh_vr_reload_volume);
	// if(self.owner && v > 0)
	if (self->owner.bits () && (v > 0.0f))
	{
		// sound_pitch(self.owner, CHAN_AUTO, VR_Reload_ShellInSound(), min(1, v), ATTN_NORM, 103 + crandom() * 3);
		I(OFS_RETURN) = qc::VR_Reload_ShellInSound();
		t0 = F(OFS_RETURN);
		t1 = qbi::min_(1.0f, v);
		t2 = qc::crandom() * 3.0f;
		qc::sound_pitch(QI(self->owner.bits ()), G->cVR_OffHand, QI(t0), t1, G->TRUE_, 103.0f + t2);
		// if(cvar_hget(cvarh_vr_reload_debug))
		t0 = qbi::cvar_hget(G->cvarh_vr_reload_debug) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("reload: the second shell's sound (%.2f volume)\n", v));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54719, "reload: the second shell's sound (%.2f volume)\n"), v));
		}
		// remove(self);
	}
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_reload.qc:491
void VR_Reload_ShellsIn (int e, float xChannel, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ShellsIn, 1);
	float t0;
	int s, t1;
	// VR_Reload_Sound(e, xChannel, VR_Reload_ShellInSound(), 1);
	I(OFS_RETURN) = qc::VR_Reload_ShellInSound();
	qc::VR_Reload_Sound(e, xChannel, QI(F(OFS_RETURN)), 1.0f);
	// if(n < 2)
	if (n < 2.0f)
	{
		// return;
		return;
	}
	// entity s = spawn();
	s = QBUILTINI(qb::spawn);
	// s.classname = "vr_reload_shell2";
	Ent (s).set (&qfields::classname, game::Str (QSTR(54720, "vr_reload_shell2")));
	// s.owner = e;
	Ent (s).set (&qfields::owner, Ent (e));
	// s.cnt = 0.8 + random() * 0.15;
	t0 = qbi::random() * 0.150000006f;
	Ent (s).set (&qfields::cnt, 0.800000012f + t0);
	// s.think = VR_Reload_SecondShellThink;
	Ent (s).set (&qfields::think, G->VR_Reload_SecondShellThink);
	// s.nextthink = time + 0.07 + random() * 0.02;
	t0 = G->time + 0.0700000003f;
	t1 = QI(qbi::random() * 0.0199999996f);
	t0 = t0 + QF(t1);
	Ent (s).set (&qfields::nextthink, t0);
	// };
}

// vr_reload.qc:506
void VR_Reload_Log (int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Log, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_reload_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_reload_debug) != 0.0f;
	if (t0)
	{
		// dprint(sprintf("reload: %s\n", xWhat));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54721, "reload: %s\n"), xWhat));
	}
	// };
}

// vr_reload.qc:515
void VR_Reload_AmmoChanged (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_AmmoChanged, 3);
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

// vr_reload.qc:526
float VR_Reload_IsRound (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IsRound, 3);
	int t1 = I(79523); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == VR_RELOAD_CLASS || e.classname == VR_RELOAD_MAGCLASS || e.classname == VR_RELOAD_FRONTCLASS;
	t0 = QI(QCPP_SEQ(E(e)->classname, G->VR_RELOAD_CLASS_));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, G->VR_RELOAD_MAGCLASS_));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, G->VR_RELOAD_FRONTCLASS_));
	}
	return QF(t0) || QF(t1);
}

// vr_reload.qc:532
float VR_Reload_MagEmpty (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagEmpty, 3);
	float t1 = F(79523); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == VR_RELOAD_MAGCLASS && e.vr_ammo_count <= 0;
	t0 = QI(QCPP_SEQ(E(e)->classname, G->VR_RELOAD_MAGCLASS_));
	if (t0)
	{
		t1 = E(e)->vr_ammo_count <= 0.0f;
	}
	return QF(t0) && t1;
}

// vr_reload.qc:539
int VR_Reload_NextRound (int xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_NextRound, 3);
	int t1 = I(79523); // (read before written on a path: the VM's slot)
	int e;
	bool t0;
	// entity e = world;
	e = G->world.ofs ();
	// if(xFrom == world || xFrom.classname == VR_RELOAD_CLASS)
	t0 = xFrom == G->world.ofs ();
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(xFrom)->classname, G->VR_RELOAD_CLASS_));
	}
	if (t0 || QF(t1))
	{
		// e = find(xFrom, classname, VR_RELOAD_CLASS);
		e = QBUILTINI(qb::find, xFrom, fld::classname, G->VR_RELOAD_CLASS_);
		// if(e)
		if (e)
		{
			// return e;
			return e;
		}
		// xFrom = world;
		xFrom = G->world.ofs ();
	}
	// if(xFrom == world || xFrom.classname == VR_RELOAD_MAGCLASS)
	t0 = xFrom == G->world.ofs ();
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(xFrom)->classname, G->VR_RELOAD_MAGCLASS_));
	}
	if (t0 || QF(t1))
	{
		// e = find(xFrom, classname, VR_RELOAD_MAGCLASS);
		e = QBUILTINI(qb::find, xFrom, fld::classname, G->VR_RELOAD_MAGCLASS_);
		// if(e)
		if (e)
		{
			// return e;
			return e;
		}
		// xFrom = world;
		xFrom = G->world.ofs ();
	}
	// return find(xFrom, classname, VR_RELOAD_FRONTCLASS);
	return QBUILTINI(qb::find, xFrom, fld::classname, G->VR_RELOAD_FRONTCLASS_);
}

// vr_reload.qc:564
int VR_Reload_Desc (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Desc, 3);
	int ternary, ternary_77501, ternary_77502;
	// if(r.vr_ammo_wid)
	if (E(r)->vr_ammo_wid != 0.0f)
	{
		// return sprintf("a magazine of %g", r.vr_ammo_count);
		return QBUILTINI(qb::sprintf, QSTR(54722, "a magazine of %g"), E(r)->vr_ammo_count);
	}
	// if(r.vr_ammo_front == WID_ROCKET_LAUNCHER)
	if (E(r)->vr_ammo_front == 10.0f)
	{
		// return r.vr_ammo_aid == AID_MULTI_ROCKETS ? "a multi-rocket" : "a rocket";
		if (E(r)->vr_ammo_aid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			ternary = QSTR(54723, "a multi-rocket");
			return ternary;
		}
		ternary = QSTR(54724, "a rocket");
		return ternary;
	}
	// if(r.vr_ammo_front == WID_GRENADE_LAUNCHER)
	if (E(r)->vr_ammo_front == 8.0f)
	{
		// return r.vr_ammo_aid == AID_MULTI_ROCKETS ? "a multi-grenade" : "a grenade";
		if (E(r)->vr_ammo_aid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			ternary_77501 = QSTR(54725, "a multi-grenade");
			return ternary_77501;
		}
		ternary_77501 = QSTR(54726, "a grenade");
		return ternary_77501;
	}
	// if(r.vr_ammo_front == WID_PROXIMITY_GUN)
	if (E(r)->vr_ammo_front == 9.0f)
	{
		// return "a proximity grenade";
		return QSTR(54727, "a proximity grenade");
	}
	// return r.vr_ammo_count >= 2 ? "2 shells" : "a shell";
	if (E(r)->vr_ammo_count >= 2.0f)
	{
		ternary_77502 = QSTR(54728, "2 shells");
		return ternary_77502;
	}
	ternary_77502 = QSTR(54729, "a shell");
	return ternary_77502;
}

// vr_reload.qc:586
float VR_Reload_AtPouch (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_AtPouch, 1);
	float ternary, t0;
	bool t1;
	// return VR_Reload_Immersive() &&
	// VR_HAND_FIELD(p, xHand, mainhand_hotspot, offhand_hotspot) == QVR_HS_AMMO_POUCH;
	t0 = qc::VR_Reload_Immersive();
	t1 = t0 != 0.0f;
	if (t1)
	{
		if (xHand == G->TRUE_)
		{
			ternary = E(p)->mainhand_hotspot;
		}
		else
		{
			ternary = E(p)->offhand_hotspot;
		}
		t1 = ternary == G->IID_EMPATHY_SHIELDS_;
	}
	return t0 && t1;
}

// vr_reload.qc:595
float VR_Reload_MagNailFrame (float xWeapon, float xCount)
{
	const FnFrame frame (fnum::VR_Reload_MagNailFrame, 6);
	bool t0;
	// if(xWeapon != WID_NAILGUN && xWeapon != WID_SUPER_NAILGUN && xWeapon != WID_NAILPISTOL)
	t0 = (xWeapon != 6.0f) && (xWeapon != 7.0f);
	if (t0 && (xWeapon != 29.0f))
	{
		// return 0;
		return 0.0f;
	}
	// if(xCount >= 2)
	if (xCount >= 2.0f)
	{
		// return 0;
		return 0.0f;
	}
	// if(xCount >= 1)
	if (xCount >= 1.0f)
	{
		// return 1;
		return 1.0f;
	}
	// return 2;
	return 2.0f;
}

// vr_reload.qc:614
void VR_Reload_SetModel (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SetModel, 3);
	float k;
	int ternary, ternary_77502;
	glm::vec3 lo, hi, v0, v1;
	// if(r.vr_ammo_front)
	if (E(r)->vr_ammo_front != 0.0f)
	{
		// setmodel(r, r.vr_ammo_front == WID_ROCKET_LAUNCHER ? VR_RELOAD_ROCKET :
		if (E(r)->vr_ammo_front == 10.0f)
		{
			ternary = G->VR_RELOAD_ROCKET_;
			// VR_HandGrenade_Model(r.vr_ammo_front == WID_PROXIMITY_GUN, r.vr_ammo_aid == AID_MULTI_ROCKETS));
		}
		else
		{
			ternary = qc::VR_HandGrenade_Model(float(E(r)->vr_ammo_front == 9.0f), float(E(r)->vr_ammo_aid == G->QVR_HS_RIGHT_HIP_HOLSTER_));
		}
		QBUILTIN(qb::setmodel, r, ternary);
		// setsize(r, drawnbounds(r, 0), drawnbounds(r, 1));
		QBUILTIN(qb::drawnbounds, r, 0.0f);
		v0 = QV(OFS_RETURN);
		QBUILTIN(qb::drawnbounds, r, 1.0f);
		QBUILTIN(qb::setsize, r, v0, QV(OFS_RETURN));
		// return;
		return;
	}
	// if(r.vr_ammo_wid)
	if (E(r)->vr_ammo_wid != 0.0f)
	{
		// setmodel(r, VR_Reload_MagModel(r.vr_ammo_wid));
		I(OFS_RETURN) = qc::VR_Reload_MagModel(E(r)->vr_ammo_wid);
		QBUILTIN(qb::setmodel, r, F(OFS_RETURN));
		// r.frame = VR_Reload_MagNailFrame(r.vr_ammo_wid, r.vr_ammo_count);
		F(OFS_RETURN) = qc::VR_Reload_MagNailFrame(E(r)->vr_ammo_wid, E(r)->vr_ammo_count);
		Ent (r).set (&qfields::frame, F(OFS_RETURN));
		// r.vr_ammo_cap = WeaponIdToBaseClipSize(r.vr_ammo_wid); // (how full it is, for its loot beam: vr_lootbeams.cpp)
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(E(r)->vr_ammo_wid);
		Ent (r).set (&qfields::vr_ammo_cap, F(OFS_RETURN));
		// float k = propvalue(r, "size"); // (its prop slot's Size, as drawn: the model's own bounds were twice the drawn magazine)
		k = QBUILTINF(qb::propvalue, r, QSTR(54730, "size"));
		// if(k <= 0)
		if (k <= 0.0f)
		{
			// k = 1;
			k = 1.0f;
		}
		// setsize(r, modelbounds(r, 0) * k, modelbounds(r, 1) * k);
		v0 = QBUILTINV(qb::modelbounds, r, 0.0f) * k;
		v1 = QBUILTINV(qb::modelbounds, r, 1.0f) * k;
		QBUILTIN(qb::setsize, r, v0, v1);
		// return;
		return;
	}
	// setmodel(r, r.vr_ammo_count >= 2 ? VR_RELOAD_PAIR : VR_RELOAD_SHELL);
	if (E(r)->vr_ammo_count >= 2.0f)
	{
		ternary_77502 = G->VR_RELOAD_PAIR_;
	}
	else
	{
		ternary_77502 = G->VR_RELOAD_SHELL_;
	}
	QBUILTIN(qb::setmodel, r, ternary_77502);
	// vector lo = modelbounds(r, 0);
	lo = QBUILTINV(qb::modelbounds, r, 0.0f);
	// vector hi = modelbounds(r, 1);
	hi = QBUILTINV(qb::modelbounds, r, 1.0f);
	// setsize(r, lo * 1.25, hi * 1.25); // (its prop slot's Size: as the spent shells are drawn)
	QBUILTIN(qb::setsize, r, lo * 1.25f, hi * 1.25f);
	// };
}

// vr_reload.qc:644
float VR_Reload_IsSpentMag (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IsSpentMag, 3);
	float t0, t1;
	// return r.vr_ammo_wid && r.vr_ammo_count <= 0;
	t0 = E(r)->vr_ammo_wid;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(r)->vr_ammo_count <= 0.0f;
	}
	return t0 && t1;
}

// vr_reload.qc:650
float VR_Reload_RefundFits (int p, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RefundFits, 3);
	float t0;
	// return VR_AmmoUtil_GetAmmoCountByAmmoId(p, r.vr_ammo_aid) + r.vr_ammo_count <= VR_MaxAmmo(p, r.vr_ammo_aid);
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(p, E(r)->vr_ammo_aid);
	t0 = F(OFS_RETURN) + E(r)->vr_ammo_count;
	t0 = t0 <= qc::VR_MaxAmmo(p, E(r)->vr_ammo_aid);
	return t0;
}

// vr_reload.qc:657
float VR_Reload_Refund (int p, int r, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Refund, 2);
	float t0, t3;
	// if(VR_Reload_IsSpentMag(r))
	t0 = qc::VR_Reload_IsSpentMag(r) != 0.0f;
	if (QI(t0))
	{
		// VR_Reload_Log(sprintf("%s is spent: not back in the pouch, it falls (hand %g)", VR_Reload_Desc(r), xHand));
		I(OFS_RETURN) = qc::VR_Reload_Desc(r);
		qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54731, "%s is spent: not back in the pouch, it falls (hand %g)"), F(OFS_RETURN), xHand)));
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Reload_RefundFits(p, r))
	t0 = qc::VR_Reload_RefundFits(p, r);
	if (!QI(t0))
	{
		// VR_Reload_Haptic(p, xHand, 0.12, 30, 0.8);
		qc::VR_Reload_Haptic(p, xHand, 0.119999997f, 30.0f, 0.800000012f);
		// VR_Reload_Log("the pouch is full: the round stays out");
		qc::VR_Reload_Log(QSTR(54732, "the pouch is full: the round stays out"));
		// return FALSE;
		return 0.0f;
	}
	// VR_AmmoUtil_AddAmmoCountByAmmoId(p, r.vr_ammo_aid, r.vr_ammo_count);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId(p, E(r)->vr_ammo_aid, E(r)->vr_ammo_count);
	// VR_Reload_AmmoChanged(p);
	qc::VR_Reload_AmmoChanged(p);
	// if(r.carry_player != world)
	if (E(r)->carry_player != G->world)
	{
		// VR_Hand_Release(r.carry_player, xHand, "reload");
		qc::VR_Hand_Release(QI(E(r)->carry_player.bits ()), xHand, QSTR(54733, "reload"));
		// r.carry_player = world;
		Ent (r).set (&qfields::carry_player, G->world);
	}
	// VR_Reload_Sound(p, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.6);
	qc::VR_Reload_Sound(p, (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54702, "vr/reload_pouch.wav"), 0.600000024f);
	// VR_Reload_Haptic(p, xHand, 0.08, 90, 0.6);
	qc::VR_Reload_Haptic(p, xHand, 0.0799999982f, 90.0f, 0.600000024f);
	// VR_Reload_Log(sprintf("%s back in the pouch (hand %g): %g left", VR_Reload_Desc(r), xHand,
	I(OFS_RETURN) = qc::VR_Reload_Desc(r);
	// VR_AmmoUtil_GetAmmoCountByAmmoId(p, r.vr_ammo_aid)));
	t3 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(p, E(r)->vr_ammo_aid);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54734, "%s back in the pouch (hand %g): %g left"), t3, xHand, F(OFS_RETURN))));
	// remove(r);
	QBUILTIN(qb::remove, r);
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:687
void VR_Reload_RoundUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundUse, 3);
	const Ent self = game::self ();
	float t1 = F(79526); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || !other.ishuman)
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = !E(G->other)->ishuman;
	}
	if (QF(t0) || t1)
	{
		// return;
		return;
	}
	// VR_Reload_Refund(other, self, self.handtouch_hand);
	qc::VR_Reload_Refund(G->other.ofs (), G->self.ofs (), self->handtouch_hand);
	// };
}

// vr_reload.qc:698
void VR_Reload_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Impact, 7);
	const Ent self = game::self ();
	float k, t0, t1;
	int ternary, ternary_77502;
	// if(self.vr_ammo_wid || self.vr_ammo_front || xSpeed < 0.6 || time < self.vr_ammo_tink + 0.12)
	t0 = self->vr_ammo_wid;
	t0 = t0 || self->vr_ammo_front;
	t1 = xSpeed < 0.600000024f;
	if ((t0 || t1) || G->time < (self->vr_ammo_tink + 0.119999997f))
	{
		// return;
		return;
	}
	// self.vr_ammo_tink = time;
	self.set (&qfields::vr_ammo_tink, G->time);
	// float k = floor(random() * 3);
	k = qbi::floor(qbi::random() * 3.0f);
	// sound(self, CHAN_AUTO, k < 1 ? "vr/shell_tink1.wav" : (k < 2 ? "vr/shell_tink2.wav" : "vr/shell_tink3.wav"),
	if (k < 1.0f)
	{
		ternary = QSTR(54713, "vr/shell_tink1.wav");
	}
	else
	{
		if (k < 2.0f)
		{
			ternary_77502 = QSTR(54714, "vr/shell_tink2.wav");
		}
		else
		{
			ternary_77502 = QSTR(54715, "vr/shell_tink3.wav");
		}
		ternary = ternary_77502;
		// min(1, (0.25 + xSpeed * 0.15) * cvar_hget(cvarh_vr_reload_volume)), ATTN_STATIC);
	}
	t0 = 0.25f + (xSpeed * 0.150000006f);
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_reload_volume);
	F(OFS_RETURN) = qbi::min_(1.0f, t0);
	qc::sound(G->self.ofs (), G->cVR_OffHand, ternary, F(OFS_RETURN), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_reload.qc:711
void VR_Reload_Lose (int r, int xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Lose, 2);
	// VR_Reload_Log(sprintf("%s lost (%s)", VR_Reload_Desc(r), xWhy));
	I(OFS_RETURN) = qc::VR_Reload_Desc(r);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54735, "%s lost (%s)"), F(OFS_RETURN), xWhy)));
	// remove(r);
	QBUILTIN(qb::remove, r);
	// };
}

// vr_reload.qc:722
void VR_Reload_CellSparks (int p, float xHand, int r, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_CellSparks, 2);
	float t1 = F(79526); // (read before written on a path: the VM's slot)
	float n;
	glm::vec3 at, ternary;
	// float n = cvar_hget(cvarh_vr_reload_battery_sparks);
	n = qbi::cvar_hget(G->cvarh_vr_reload_battery_sparks);
	// if(n <= 0 || r.vr_ammo_wid != WID_LIGHTNING)
	if (n <= 0.0f || E(r)->vr_ammo_wid != 11.0f)
	{
		// return;
		return;
	}
	// vector at = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->loadportpos;
	}
	else
	{
		ternary = E(p)->offloadportpos;
	}
	at = ternary;
	// if(vlen(at - VRGetEntHandPos(p, xHand)) > 64)
	t1 = qbi::vlen(at - ((E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand)))) > 64.0f;
	if (QI(t1))
	{
		// at = VR_Reload_MagRef(r);
		at = qc::VR_Reload_MagRef(r);
	}
	// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_CONTACTSPARKS, n);
	QBUILTIN(qb::particle2, at, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_PARTICLE_PRESET_CONTACTSPARKS_, n);
	// VR_Reload_Log(sprintf("the cell's contact sparks (%s): %g", xHow, n));
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54736, "the cell's contact sparks (%s): %g"), xHow, n)));
	// };
}

// vr_reload.qc:740
int VR_Reload_SmokerName (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SmokerName, 3);
	int ternary;
	// return r.vr_ammo_wid == WID_LIGHTNING ? "cell" : "lava nail magazine";
	if (E(r)->vr_ammo_wid == 11.0f)
	{
		ternary = QSTR(54737, "cell");
		return ternary;
	}
	ternary = QSTR(54738, "lava nail magazine");
	return ternary;
}

// vr_reload.qc:748
void VR_Reload_CellSpent (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_CellSpent, 2);
	float t1 = F(79527); // (read before written on a path: the VM's slot)
	float t, t0, t2;
	// float t = cvar_hget(cvarh_vr_reload_battery_smoke_time);
	t = qbi::cvar_hget(G->cvarh_vr_reload_battery_smoke_time);
	// if(!(r.vr_ammo_wid == WID_LIGHTNING || (r.vr_ammo_wid && r.vr_ammo_aid == AID_LAVA_NAILS)) || r.vr_ammo_count > 0 ||
	t0 = E(r)->vr_ammo_wid == 11.0f;
	if (!QI(t0))
	{
		t1 = E(r)->vr_ammo_wid;
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(r)->vr_ammo_aid == G->AID_LAVA_NAILS_;
		}
		t1 = t1 && t2;
	}
	t0 = !(t0 || t1) || E(r)->vr_ammo_count > 0.0f;
	// t <= 0)
	if (t0 || (t <= 0.0f))
	{
		// return;
		return;
	}
	// r.vr_ammo_smoke = time + t;
	Ent (r).set (&qfields::vr_ammo_smoke, G->time + t);
	// r.vr_ammo_puffs = 0;
	Ent (r).set (&qfields::vr_ammo_puffs, 0.0f);
	// r.vr_ammo_smoke_from = time;
	Ent (r).set (&qfields::vr_ammo_smoke_from, G->time);
	// r.nextthink = time + 0.05;
	Ent (r).set (&qfields::nextthink, G->time + 0.0500000007f);
	// VR_Reload_Log(sprintf("a spent %s smoking for %g s", VR_Reload_SmokerName(r), t));
	I(OFS_RETURN) = qc::VR_Reload_SmokerName(r);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54739, "a spent %s smoking for %g s"), F(OFS_RETURN), t)));
	// };
}

// vr_reload.qc:763
void VR_Reload_CellSmoke (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_CellSmoke, 2);
	float t, t0, t2;
	int ternary;
	// if(!r.vr_ammo_smoke)
	if (!QI(E(r)->vr_ammo_smoke))
	{
		// return;
		return;
	}
	// float t = max(0.1, cvar_hget(cvarh_vr_reload_battery_smoke_time));
	t = qbi::max_(0.100000001f, qbi::cvar_hget(G->cvarh_vr_reload_battery_smoke_time));
	// if(time >= r.vr_ammo_smoke)
	if (G->time >= E(r)->vr_ammo_smoke)
	{
		// VR_Reload_Log(sprintf("the spent %s stopped smoking after %.1f s: %g wisps%s", VR_Reload_SmokerName(r),
		I(OFS_RETURN) = qc::VR_Reload_SmokerName(r);
		// time - r.vr_ammo_smoke_from, r.vr_ammo_puffs, r.carry_player != world ? " (held)" : ""));
		t0 = G->time - E(r)->vr_ammo_smoke_from;
		t2 = F(OFS_RETURN);
		if (E(r)->carry_player != G->world)
		{
			ternary = QSTR(54741, " (held)");
		}
		else
		{
			ternary = QSTR(53425, "");
		}
		qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54740, "the spent %s stopped smoking after %.1f s: %g wisps%s"), t2, t0, E(r)->vr_ammo_puffs, ternary)));
		// r.vr_ammo_smoke = 0;
		Ent (r).set (&qfields::vr_ammo_smoke, 0.0f);
		// return;
		return;
	}
	// if(random() < 0.35 + 0.65 * (r.vr_ammo_smoke - time) / t)
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < (0.349999994f + ((0.649999976f * (E(r)->vr_ammo_smoke - G->time)) / t)))
	{
		// particle2(VR_Reload_MagRef(r), '0 0 0', QVR_PARTICLE_PRESET_BATTERYSMOKE, 1);
		QSETV(OFS_PARM0, qc::VR_Reload_MagRef(r));
		QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
		F(OFS_PARM2) = G->QVR_PARTICLE_PRESET_BATTERYSMOKE_;
		F(OFS_PARM3) = 1.0f;
		QCPP_BUILTIN(128022, 4, 67); // particle2
		// r.vr_ammo_puffs = r.vr_ammo_puffs + 1;
		Ent (r).set (&qfields::vr_ammo_puffs, E(r)->vr_ammo_puffs + 1.0f);
	}
	// };
}

// vr_reload.qc:786
void VR_Reload_RoundThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundThink, 2);
	const Ent self = game::self ();
	float t1 = F(77502); // (read before written on a path: the VM's slot)
	float t2 = F(79537); // (read before written on a path: the VM's slot)
	float life, ternary, t0;
	// VR_Reload_CellSmoke(self);
	qc::VR_Reload_CellSmoke(G->self.ofs ());
	// if(self.vr_shootnade)
	if (self->vr_shootnade != 0.0f)
	{
		// VR_GrenShot_Update(self); // (a launcher's round: shots meet it lying about, not in a hand)
		qc::VR_GrenShot_Update(G->self.ofs ());
	}
	// float life = cvar_hget(cvarh_vr_reload_loose_time);
	life = qbi::cvar_hget(G->cvarh_vr_reload_loose_time);
	// if(self.carry_player != world || (!(self.flags & FL_ONGROUND) && vlen(self.velocity) > 1))
	t0 = self->carry_player != G->world;
	if (!QI(t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_ONGROUND_);
		if (QI(t1))
		{
			t2 = qbi::vlen(self->velocity) > 1.0f;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// self.vr_ammo_born = time;
		self.set (&qfields::vr_ammo_born, G->time);
	}
	// if(self.carry_player != world || life <= 0 || time < self.vr_ammo_born + life)
	t1 = life <= 0.0f;
	t0 = (self->carry_player != G->world) || t1;
	if (!QI(t0))
	{
		t1 = G->time < (self->vr_ammo_born + life);
	}
	if (t0 || t1)
	{
		// self.alpha = 0;
		self.set (&qfields::alpha, 0.0f);
		// self.nextthink = time + ((self.vr_ammo_smoke || self.vr_shootnade) ? 0.1 : 0.25);
		t0 = self->vr_ammo_smoke;
		if (t0 || self->vr_shootnade)
		{
			ternary = 0.100000001f;
		}
		else
		{
			ternary = 0.25f;
		}
		self.set (&qfields::nextthink, G->time + ternary);
		// return;
		return;
	}
	// if(!self.alpha)
	if (!QI(self->alpha))
	{
		// self.alpha = 1;
		self.set (&qfields::alpha, 1.0f);
	}
	// self.alpha = self.alpha - 0.05;
	self.set (&qfields::alpha, self->alpha - 0.0500000007f);
	// if(self.alpha <= 0.05)
	if (self->alpha <= 0.0500000007f)
	{
		// VR_Reload_Lose(self, "faded away");
		qc::VR_Reload_Lose(G->self.ofs (), QSTR(54742, "faded away"));
		// return;
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_reload.qc:819
void VR_Reload_MakeRoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MakeRoom, 2);
	float t1 = F(79527); // (read before written on a path: the VM's slot)
	float most, n;
	int e, oldest, t0;
	// float most = max(1, cvar_hget(cvarh_vr_reload_loose_max));
	most = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_reload_loose_max));
	// float n = 0;
	n = 0.0f;
	// entity e = VR_Reload_NextRound(world);
	e = qc::VR_Reload_NextRound(G->world.ofs ());
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.carry_player == world)
		if (E(e)->carry_player == G->world)
		{
			// n++;
			n = n + 1.0f;
		}
		// e = VR_Reload_NextRound(e);
		e = qc::VR_Reload_NextRound(e);
	}
	// }
	// while(n >= most)
	for (;;)
	{
		frame.loop (2);
		if (!(n >= most)) break;
		// entity oldest = world;
		oldest = G->world.ofs ();
		// e = VR_Reload_NextRound(world);
		e = qc::VR_Reload_NextRound(G->world.ofs ());
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.carry_player == world && (oldest == world || e.vr_ammo_born < oldest.vr_ammo_born))
			t0 = QI(E(e)->carry_player == G->world);
			if (t0)
			{
				t1 = oldest == G->world.ofs () || E(e)->vr_ammo_born < E(oldest)->vr_ammo_born;
			}
			if (QF(t0) && t1)
			{
				// oldest = e;
				oldest = e;
			}
			// e = VR_Reload_NextRound(e);
			e = qc::VR_Reload_NextRound(e);
		}
		// }
		// if(oldest == world)
		if (oldest == G->world.ofs ())
		{
			// return;
			return;
		}
		// VR_Reload_Lose(oldest, "too many lying about");
		qc::VR_Reload_Lose(oldest, QSTR(54743, "too many lying about"));
		// n--;
		n = n + -1.0f;
	}
	// }
	// };
}

// vr_reload.qc:855
void VR_Reload_RoundBoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundBoom, 3);
	float ternary, t0;
	int p;
	// entity p = self.carry_player;
	p = E(G->self)->carry_player.ofs ();
	// if(p != world)
	if (p != G->world.ofs ())
	{
		// VR_Hand_Release(p, p.mainhand_held == self ? cVR_MainHand : cVR_OffHand, "reload");
		if (E(p)->mainhand_held == G->self)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		qc::VR_Hand_Release(p, ternary, QSTR(54733, "reload"));
		// self.carry_player = world;
		game::self ().set (&qfields::carry_player, G->world);
	}
	// VR_Reload_Log(sprintf("%s set off at %v (%s's)", VR_Reload_Desc(self), self.origin, self.owner.classname));
	I(OFS_RETURN) = qc::VR_Reload_Desc(G->self.ofs ());
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54744, "%s set off at %v (%s's)"), F(OFS_RETURN), E(G->self)->origin, E(E(G->self)->owner)->classname.bits ())));
	// self.classname = "vr_ammo_spent"; // (no longer a round: VR_Reload_NextRound; nor taken while it goes off)
	game::self ().set (&qfields::classname, game::Str (QSTR(54745, "vr_ammo_spent")));
	// self.flags = self.flags - (self.flags & (FL_FORCEGRABBABLE | FL_EASYHANDTOUCH));
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)40960.0f);
	game::self ().set (&qfields::flags, t0);
	// self.handtouch = SUB_Null;
	game::self ().set (&qfields::handtouch, G->SUB_Null);
	// self.carry_use = SUB_Null;
	game::self ().set (&qfields::carry_use, G->SUB_Null);
	// self.movetype = MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// GrenadeExplode();
	qc::GrenadeExplode();
	// };
}

// vr_reload.qc:877
int VR_Reload_MakeRound (float xWid, float xAid, float xCount, glm::vec3 xOrg, glm::vec3 xAngles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MakeRound, 3);
	float front, ternary_77512, t0;
	int r, ternary, ternary_77511;
	// float front = vr_reload_make_front;
	front = G->vr_reload_make_front;
	// vr_reload_make_front = 0;
	G->vr_reload_make_front = 0.0f;
	// VR_Reload_MakeRoom();
	qc::VR_Reload_MakeRoom();
	// if(front == WID_GRENADE_LAUNCHER || front == WID_PROXIMITY_GUN)
	if ((front == 8.0f) || (front == 9.0f))
	{
		// return VR_HandGrenade_Make(world, front, xAid, xOrg, xAngles);
		return qc::VR_HandGrenade_Make(G->world.ofs (), front, xAid, xOrg, xAngles);
	}
	// entity r = spawn();
	r = QBUILTINI(qb::spawn);
	// r.classname = xWid ? VR_RELOAD_MAGCLASS : (front ? VR_RELOAD_FRONTCLASS : VR_RELOAD_CLASS);
	if (xWid != 0.0f)
	{
		ternary = G->VR_RELOAD_MAGCLASS_;
	}
	else
	{
		if (front != 0.0f)
		{
			ternary_77511 = G->VR_RELOAD_FRONTCLASS_;
		}
		else
		{
			ternary_77511 = G->VR_RELOAD_CLASS_;
		}
		ternary = ternary_77511;
	}
	Ent (r).set (&qfields::classname, game::Str (ternary));
	// r.vr_ammo_wid = xWid;
	Ent (r).set (&qfields::vr_ammo_wid, xWid);
	// r.vr_ammo_front = front;
	Ent (r).set (&qfields::vr_ammo_front, front);
	// r.vr_ammo_aid = xAid;
	Ent (r).set (&qfields::vr_ammo_aid, xAid);
	// r.vr_ammo_count = xCount;
	Ent (r).set (&qfields::vr_ammo_count, xCount);
	// VR_Reload_SetModel(r);
	qc::VR_Reload_SetModel(r);
	// r.skin = (xWid && (xAid == AID_LAVA_NAILS || xAid == AID_PLASMA)) ? 1 : 0; // (the lava nails' and plasma's look)
	t0 = xWid != 0.0f;
	if (QI(t0))
	{
		t0 = (xAid == G->AID_LAVA_NAILS_) || (xAid == G->AID_PLASMA_);
	}
	if (xWid && t0)
	{
		ternary_77512 = 1.0f;
	}
	else
	{
		ternary_77512 = 0.0f;
	}
	Ent (r).set (&qfields::skin, ternary_77512);
	// if(front && xAid == AID_MULTI_ROCKETS)
	if (front && (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// r.skin = 1; // (the multi-rocket's: the grenades are VR_HandGrenade_Make's)
		Ent (r).set (&qfields::skin, 1.0f);
	}
	// setorigin(r, xOrg);
	QBUILTIN(qb::setorigin, r, xOrg);
	// r.angles = xAngles;
	Ent (r).set (&qfields::angles, xAngles);
	// r.movetype = MOVETYPE_TOSS;
	Ent (r).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// r.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (r).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// r.flags = r.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
	Ent (r).set (&qfields::flags, (float)((int)(float)((int)E(r)->flags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// r.handtouch = VR_Reload_RoundUse; // (VR_Carry_Setup keeps it as carry_use: its pickup)
	Ent (r).set (&qfields::handtouch, G->VR_Reload_RoundUse);
	// if(xWid)
	if (xWid != 0.0f)
	{
		// r.touch = forcegrabbable_touch;
		Ent (r).set (&qfields::touch, G->forcegrabbable_touch);
		// r.throwhit = QVR_THROWHIT_HIT;
		Ent (r).set (&qfields::throwhit, G->TRUE_);
		// else
		// r.touch = SUB_Null;
	}
	else
	{
		Ent (r).set (&qfields::touch, G->SUB_Null);
		// r.throwhit = QVR_THROWHIT_NEVER_HIT; // (a shell or a launcher's round thrown hurts nothing)
		Ent (r).set (&qfields::throwhit, 0.0f);
		// r.owner = world;
	}
	Ent (r).set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(r, FALSE);
	qc::SetThrownWeaponDealDamage(r, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(r, FALSE);
	qc::SetThrownWeaponDisappearOnHit(r, G->cVR_OffHand);
	// VR_Carry_Setup(r);
	qc::VR_Carry_Setup(r);
	// r.vr_impact = VR_Reload_Impact;
	Ent (r).set (&qfields::vr_impact, G->VR_Reload_Impact);
	// r.vr_ammo_born = time;
	Ent (r).set (&qfields::vr_ammo_born, G->time);
	// r.think = VR_Reload_RoundThink;
	Ent (r).set (&qfields::think, G->VR_Reload_RoundThink);
	// r.nextthink = time + 0.25;
	Ent (r).set (&qfields::nextthink, G->time + 0.25f);
	// if(front)
	if (front != 0.0f)
	{
		// r.vr_ammo_boom = VR_Reload_RoundBoom;
		Ent (r).set (&qfields::vr_ammo_boom, G->VR_Reload_RoundBoom);
		// VR_GrenShot_Make(r);
		qc::VR_GrenShot_Make(r);
		// VR_GrenShot_Update(r);
		qc::VR_GrenShot_Update(r);
		// r.nextthink = time + 0.1;
		Ent (r).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// return r;
	return r;
}

// vr_reload.qc:943
void VR_Reload_MarkFresh (int r, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MarkFresh, 7);
	// r.vr_ammo_fresh = TRUE;
	Ent (r).set (&qfields::vr_ammo_fresh, G->TRUE_);
	// r.vr_ammo_fresh_at = time;
	Ent (r).set (&qfields::vr_ammo_fresh_at, G->time);
	// r.vr_ammo_fresh_from = p;
	Ent (r).set (&qfields::vr_ammo_fresh_from, Ent (p));
	// };
}

// vr_reload.qc:954
glm::vec3 VR_Reload_SeatedMagAngles (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SeatedMagAngles, 3);
	float t0;
	glm::vec3 up, fwd, ternary, a;
	// if(!VR_Reload_HasMagBox(p, xHand))
	t0 = qc::VR_Reload_HasMagBox(p, xHand);
	if (!QI(t0))
	{
		// return VRGetEntHandRot(p, xHand);
		return (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand));
	}
	// vector up = normalize(VR_Reload_MagBoxUp(p, xHand));
	up = qbi::normalize(qc::VR_Reload_MagBoxUp(p, xHand));
	// vector fwd = VR_HAND_FIELD(p, xHand, magboxy, offmagboxy);
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->magboxy;
	}
	else
	{
		ternary = E(p)->offmagboxy;
	}
	fwd = ternary;
	// if(VRGetEntWeapon(p, xHand) != WID_SUPER_NAILGUN)
	if (((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand))) != 7.0f)
	{
		// fwd = -fwd;
		fwd = glm::vec3(0.0f, 0.0f, 0.0f) - fwd;
	}
	// fwd = normalize(fwd - up * (fwd * up));
	fwd = qbi::normalize(fwd - (up * qdot(fwd, up)));
	// if(fwd == '0 0 0' || up == '0 0 0')
	if (qveq(fwd, glm::vec3(0.0f, 0.0f, 0.0f)) || qveq(up, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return VRGetEntHandRot(p, xHand);
		return (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand));
	}
	// vector a = vectoangles(fwd); // (a model's pitch: up positive)
	a = QBUILTINV(qb::vectoangles, fwd);
	// makevectors('-1 0 0' * a_x + '0 1 0' * a_y);
	QBUILTIN(qb::makevectors, (glm::vec3(-1.0f, 0.0f, 0.0f) * a.x) + (glm::vec3(0.0f, 1.0f, 0.0f) * a.y));
	// a_z = atan2(up * v_right, up * v_up) * 57.29578;
	a.z = QBUILTINF(qb::atan2, qdot(up, G->v_right), qdot(up, G->v_up)) * 57.2957802f;
	// return a;
	return a;
}

// vr_reload.qc:979
glm::vec3 VR_Reload_MagOutWay (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutWay, 3);
	float t0;
	glm::vec3 v0;
	// if(VR_Reload_HasMagBox(p, xHand))
	t0 = qc::VR_Reload_HasMagBox(p, xHand) != 0.0f;
	if (QI(t0))
	{
		// return -normalize(VR_Reload_MagBoxUp(p, xHand));
		v0 = glm::vec3(0.0f, 0.0f, 0.0f) - qbi::normalize(qc::VR_Reload_MagBoxUp(p, xHand));
		return v0;
	}
	// makevectors(VRGetEntHandRot(p, xHand));
	QBUILTIN(qb::makevectors, (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand)));
	// return -v_up;
	return glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up;
}

// The motion `p` carries what leaves his guns with (the shared helper: a magazine out, a live round thrown out, flat and
// VR alike): his own velocity, plus a mover's he stands on (a lift, a train: MOVETYPE_PUSH moves him by his origin, not
// his velocity). The hands' velocity (.handvel) is relative to him; this makes it the world's (his words 2026-12-01:
// "Magazines ejected during flatscreen reload animations do not seem to carry the player's movement as momentum").
glm::vec3 VR_Reload_CarrierVel (int p)
{
	QCPP_VM ();
	glm::vec3 v = E(p)->velocity;
	const Ent ground = E(p)->groundentity;
	if (((int)E(p)->flags & (int)G->FL_ONGROUND_) && ground != G->world && ground->movetype == 7.0f) // MOVETYPE_PUSH
	{
		v = v + ground->velocity;
	}
	return v;
}

// vr_reload.qc:990
void VR_Reload_MagFly (int p, float xHand, int r, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagFly, 9);
	int t0;
	glm::vec3 v0;
	// r.velocity = xVel; (plus the motion he carries: VR_Reload_CarrierVel)
	Ent (r).set (&qfields::velocity, xVel + qc::VR_Reload_CarrierVel(p));
	// r.vr_ammo_ejected_by = p; // (falling into his pouch, it's collected: VR_Reload_PouchCatchFrame)
	Ent (r).set (&qfields::vr_ammo_ejected_by, Ent (p));
	// r.vr_ammo_ejected_hand = xHand;
	Ent (r).set (&qfields::vr_ammo_ejected_hand, xHand);
	// VR_Reload_MarkFresh(r, p); // (not back in by contact until it has left the wells: VR_Reload_LooseFrame)
	qc::VR_Reload_MarkFresh(r, p);
	// r.avelocity = '0 0 1' * (crandom() * 200) + '1 0 0' * (crandom() * 300);
	t0 = QI(qc::crandom() * 200.0f);
	v0 = glm::vec3(0.0f, 0.0f, 1.0f) * QF(t0);
	t0 = QI(qc::crandom() * 300.0f);
	v0 = v0 + (glm::vec3(1.0f, 0.0f, 0.0f) * QF(t0));
	Ent (r).set (&qfields::avelocity, v0);
	// r.flags = r.flags - (r.flags & FL_ONGROUND);
	t0 = QI(E(r)->flags - (float)((int)E(r)->flags & (int)G->FL_ONGROUND_));
	Ent (r).set (&qfields::flags, QF(t0));
	// };
}

// vr_reload.qc:1003
int VR_Reload_Eject (int p, float xHand, glm::vec3 xVel, float xInto, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Eject, 17);
	float w, f, n, asSeated, asHand, t8, t9, t12, t13, t15, t19;
	int r, how;
	glm::vec3 well, ternary, seatedAs, seatedUp, aim, v10, v12, v15, v16;
	// float w = VRGetEntWeapon(p, xHand);
	w = (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand));
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// float n = VRGetEntWeaponClip(p, xHand);
	n = qc::VRGetEntWeaponClip(p, xHand);
	// vector well = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary = E(p)->loadportpos;
	}
	else
	{
		ternary = E(p)->offloadportpos;
	}
	well = ternary;
	// if(VR_Reload_HasMagBox(p, xHand))
	t8 = qc::VR_Reload_HasMagBox(p, xHand) != 0.0f;
	if (QI(t8))
	{
		// well = VR_Reload_MagBoxPos(p, xHand); // (where it was: its middle, the round's origin)
		well = qc::VR_Reload_MagBoxPos(p, xHand);
	}
	// if(vlen(well - VRGetEntHandPos(p, xHand)) > 64)
	t9 = qbi::vlen(well - ((E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand)))) > 64.0f;
	if (QI(t9))
	{
		// well = VRGetEntHandPos(p, xHand); // (no port reported: a bot's, a test's)
		well = (E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand));
	}
	// vector seatedAs = VR_Reload_SeatedMagAngles(p, xHand);
	seatedAs = qc::VR_Reload_SeatedMagAngles(p, xHand);
	// entity r = VR_Reload_MakeRound(w, WeaponIdToAmmoId(w, f), n, well, seatedAs);
	F(OFS_RETURN) = qc::WeaponIdToAmmoId(w, f);
	r = qc::VR_Reload_MakeRound(w, F(OFS_RETURN), n, well, seatedAs);
	// VRSetEntWeaponClip(p, xHand, 0);
	qc::VRSetEntWeaponClip(p, xHand, 0.0f);
	// VRSetEntWeaponFlags(p, xHand, f | QVR_WPNFLAG_NOMAG);
	qc::VRSetEntWeaponFlags(p, xHand, (float)((int)f | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// VR_Reload_AmmoChanged(p);
	qc::VR_Reload_AmmoChanged(p);
	// VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_mag_out.wav", 1);
	qc::VR_Reload_Sound(p, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(54701, "vr/reload_mag_out.wav"), 1.0f);
	// VR_Reload_Haptic(p, xHand, 0.06, 120, 0.7);
	qc::VR_Reload_Haptic(p, xHand, 0.0599999987f, 120.0f, 0.699999988f);
	// if(xInto >= 0)
	if (xInto >= 0.0f)
	{
		// vr_carry_quiet = TRUE;
		G->vr_carry_quiet = G->TRUE_;
		// VR_Carry_Start(p, xInto, r);
		qc::VR_Carry_Start(p, xInto, r);
		// vr_carry_quiet = FALSE;
		G->vr_carry_quiet = G->cVR_OffHand;
		// VR_Reload_MarkFresh(r, p);
		qc::VR_Reload_MarkFresh(r, p);
		// VR_Reload_Haptic(p, xInto, 0.1, 90, 0.8);
		qc::VR_Reload_Haptic(p, xInto, 0.100000001f, 90.0f, 0.800000012f);
		// else
		// VR_Reload_MagFly(p, xHand, r, xVel);
	}
	else
	{
		qc::VR_Reload_MagFly(p, xHand, r, xVel);
		// string how = "";
	}
	how = QSTR(53425, "");
	// if(VR_Reload_HasMagBox(p, xHand) && cvar_hget(cvarh_vr_reload_debug) >= 1)
	t12 = qc::VR_Reload_HasMagBox(p, xHand);
	t13 = t12 != 0.0f;
	if (QI(t13))
	{
		t13 = qbi::cvar_hget(G->cvarh_vr_reload_debug) >= 1.0f;
	}
	if (t12 && t13)
	{
		// vector seatedUp = normalize(VR_Reload_MagBoxUp(p, xHand));
		seatedUp = qbi::normalize(qc::VR_Reload_MagBoxUp(p, xHand));
		// float asSeated = VR_Reload_RoundAxis(r) * seatedUp;
		asSeated = qdot(qc::VR_Reload_RoundAxis(r), seatedUp);
		// r.angles = VRGetEntHandRot(p, xHand);
		v10 = (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand));
		Ent (r).set (&qfields::angles, v10);
		// float asHand = VR_Reload_RoundAxis(r) * seatedUp;
		asHand = qdot(qc::VR_Reload_RoundAxis(r), seatedUp);
		// r.angles = seatedAs;
		Ent (r).set (&qfields::angles, seatedAs);
		// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
		t13 = qbi::cvar_hget(G->cvarh_vr_reload_debug) >= 2.0f;
		if (QI(t13))
		{
			// makevectors(VRGetEntHandRot(p, xHand));
			QBUILTIN(qb::makevectors, (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand)));
			// vector aim = v_forward;
			aim = G->v_forward;
			// makevectors('-1 0 0' * seatedAs_x + '0 1 0' * seatedAs_y + '0 0 1' * seatedAs_z);
			v12 = (glm::vec3(-1.0f, 0.0f, 0.0f) * seatedAs.x) + (glm::vec3(0.0f, 1.0f, 0.0f) * seatedAs.y);
			QBUILTIN(qb::makevectors, v12 + (glm::vec3(0.0f, 0.0f, 1.0f) * seatedAs.z));
			// VRGetEntHandRot(p, xHand), v_forward * aim));
			v16 = (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54747, "reload: seated %v, the hand %v: its front along the hand's a..."), seatedAs, v16, qdot(G->v_forward, aim)));
		}
		// "along the way out of the well", asSeated, asHand, vlen(xVel), xVel_z, normalize(xVel) *
		F(OFS_RETURN) = qbi::vlen(xVel);
		t15 = F(OFS_RETURN);
		QSETV(OFS_RETURN, qbi::normalize(xVel));
		// VR_Reload_MagOutWay(p, xHand));
		v15 = QV(OFS_RETURN);
		t19 = qdot(v15, qc::VR_Reload_MagOutWay(p, xHand));
		how = QBUILTINI(qb::sprintf, QSTR(54748, ": its feed end along the seated one's %.2f (the hand's way %..."), asSeated, asHand, t15, xVel.z, t19);
	}
	// VR_Anim_Event(p, "mag_out", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event(p, QSTR(54749, "mag_out"), xHand, xHow);
	// VR_Reload_Log(sprintf("%s out of the gun (hand %g, %s)%s", VR_Reload_Desc(r), xHand, xHow, how));
	I(OFS_RETURN) = qc::VR_Reload_Desc(r);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54750, "%s out of the gun (hand %g, %s)%s"), F(OFS_RETURN), xHand, xHow, how)));
	// VR_Reload_CellSparks(p, xHand, r, "taken out");
	qc::VR_Reload_CellSparks(p, xHand, r, QSTR(54751, "taken out"));
	// VR_Reload_CellSpent(r);
	qc::VR_Reload_CellSpent(r);
	// return r;
	return r;
}

// vr_reload.qc:1090
glm::vec3 VR_Reload_MagOutVel (int p, float xHand, glm::vec3 xOut)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutVel, 2);
	float pop, most, t1;
	glm::vec3 hand, v3, v4;
	// float pop = max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_speed));
	pop = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_nailpistol_mag_eject_speed));
	// vector hand = VRGetEntHandVel(p, xHand) * VRMetersToUnits() * max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_hand));
	v4 = (E(p)->handvel * float(xHand != G->cVR_OffHand)) + (E(p)->offhandvel * float(xHand == G->cVR_OffHand));
	v3 = v4 * qc::VRMetersToUnits();
	hand = v3 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_nailpistol_mag_eject_hand));
	// float most = pop * vr_reload_out_hand_most;
	most = pop * G->vr_reload_out_hand_most;
	// if(vlen(hand) > most)
	t1 = qbi::vlen(hand) > most;
	if (QI(t1))
	{
		// hand = normalize(hand) * most;
		hand = qbi::normalize(hand) * most;
	}
	// return xOut * pop + hand;
	return (xOut * pop) + hand;
}

// vr_reload.qc:1103
void VR_Reload_MagOutRelease (int p, float xHand, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutRelease, 2);
	float bit, ternary, ternary_77515, ternary_77516, t2, t3, t4;
	int ternary_77513, r;
	glm::vec3 at, as, way, vel, v9;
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
	// if(!(p.vr_mag_out & bit))
	if (!QI((float)((int)E(p)->vr_mag_out & (int)bit)))
	{
		// return;
		return;
	}
	// p.vr_mag_out = p.vr_mag_out - bit;
	Ent (p).set (&qfields::vr_mag_out, E(p)->vr_mag_out - bit);
	// vector at = VRGetEntHandPos(p, xHand);
	at = (E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand));
	// vector as = VRGetEntHandRot(p, xHand);
	as = (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand));
	// makevectors(as);
	QBUILTIN(qb::makevectors, as);
	// vector way = -v_up;
	way = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up;
	// if(VRGetEntWeaponInst(p, xHand) == VR_HAND_FIELD(p, xHand, vr_mag_out_inst1, vr_mag_out_inst0) &&
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, xHand);
	t3 = F(OFS_RETURN);
	if (xHand == G->TRUE_)
	{
		ternary_77513 = E(p)->vr_mag_out_inst1.ofs ();
	}
	else
	{
		ternary_77513 = E(p)->vr_mag_out_inst0.ofs ();
	}
	t2 = QI(t3) == ternary_77513;
	if (QI(t2))
	{
		// VR_Reload_HasMagBox(p, xHand) && vlen(VR_Reload_MagBoxPos(p, xHand) - at) <= 64)
		F(OFS_RETURN) = qc::VR_Reload_HasMagBox(p, xHand);
	}
	if ((t2 && F(OFS_RETURN)) && qbi::vlen(qc::VR_Reload_MagBoxPos(p, xHand) - at) <= 64.0f)
	{
		// at = VR_Reload_MagBoxPos(p, xHand);
		at = qc::VR_Reload_MagBoxPos(p, xHand);
		// as = VR_Reload_SeatedMagAngles(p, xHand);
		as = qc::VR_Reload_SeatedMagAngles(p, xHand);
		// way = -normalize(VR_Reload_MagBoxUp(p, xHand));
		way = glm::vec3(0.0f, 0.0f, 0.0f) - qbi::normalize(qc::VR_Reload_MagBoxUp(p, xHand));
	}
	// entity r = VR_Reload_MakeRound(WID_NAILPISTOL, VR_HAND_FIELD(p, xHand, vr_mag_out_aid1, vr_mag_out_aid0),
	if (xHand == G->TRUE_)
	{
		ternary_77515 = E(p)->vr_mag_out_aid1;
	}
	else
	{
		ternary_77515 = E(p)->vr_mag_out_aid0;
		// VR_HAND_FIELD(p, xHand, vr_mag_out_n1, vr_mag_out_n0), at, as);
	}
	if (xHand == G->TRUE_)
	{
		ternary_77516 = E(p)->vr_mag_out_n1;
	}
	else
	{
		ternary_77516 = E(p)->vr_mag_out_n0;
	}
	r = qc::VR_Reload_MakeRound(29.0f, ternary_77515, ternary_77516, at, as);
	// vector vel = VR_Reload_MagOutVel(p, xHand, way);
	vel = qc::VR_Reload_MagOutVel(p, xHand, way);
	// VR_Reload_MagFly(p, xHand, r, vel);
	qc::VR_Reload_MagFly(p, xHand, r, vel);
	// vr_reload_out_r = r;
	G->vr_reload_out_r = Ent (r);
	// vr_reload_out_at = at;
	G->vr_reload_out_at = at;
	// vr_reload_out_way = way;
	G->vr_reload_out_way = way;
	// vr_reload_out_vel = vel;
	G->vr_reload_out_vel = vel;
	// vr_reload_out_hand = VRGetEntHandVel(p, xHand) * VRMetersToUnits();
	v9 = (E(p)->handvel * float(xHand != G->cVR_OffHand)) + (E(p)->offhandvel * float(xHand == G->cVR_OffHand));
	G->vr_reload_out_hand = v9 * qc::VRMetersToUnits();
	// VR_Anim_Event(p, "mag_out", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event(p, QSTR(54749, "mag_out"), xHand, xHow);
	// VR_Reload_Log(sprintf("%s out of the gun (hand %g, %s): out along its way at %.0f u/s, %.0f u/s in all", VR_Reload_Desc(r), xHand,
	I(OFS_RETURN) = qc::VR_Reload_Desc(r);
	// xHow, vel * way, vlen(vel)));
	t3 = qdot(vel, way);
	t4 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::vlen(vel);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54752, "%s out of the gun (hand %g, %s): out along its way at %.0f u..."), t4, xHand, xHow, t3, F(OFS_RETURN))));
	// VR_Reload_CellSpent(r);
	qc::VR_Reload_CellSpent(r);
	// };
}

// vr_reload.qc:1139
void VR_Reload_MagOutStart (int p, float xHand, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutStart, 2);
	float bit, ternary, f, n, aid, at;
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
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// float n = VRGetEntWeaponClip(p, xHand);
	n = qc::VRGetEntWeaponClip(p, xHand);
	// float aid = WeaponIdToAmmoId(VRGetEntWeapon(p, xHand), f);
	aid = qc::WeaponIdToAmmoId((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand)), f);
	// float at = time + max(0, cvar_hget(cvarh_vr_nailpistol_mag_eject_time));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_nailpistol_mag_eject_time);
	at = G->time + qbi::max_(0.0f, F(OFS_RETURN));
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// p.vr_mag_out_at1 = at;
		Ent (p).set (&qfields::vr_mag_out_at1, at);
		// p.vr_mag_out_n1 = n;
		Ent (p).set (&qfields::vr_mag_out_n1, n);
		// p.vr_mag_out_aid1 = aid;
		Ent (p).set (&qfields::vr_mag_out_aid1, aid);
		// p.vr_mag_out_inst1 = VRGetEntWeaponInst(p, xHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, xHand);
		Ent (p).set (&qfields::vr_mag_out_inst1, Ent (I(OFS_RETURN)));
		// else
		// p.vr_mag_out_at0 = at;
	}
	else
	{
		Ent (p).set (&qfields::vr_mag_out_at0, at);
		// p.vr_mag_out_n0 = n;
		Ent (p).set (&qfields::vr_mag_out_n0, n);
		// p.vr_mag_out_aid0 = aid;
		Ent (p).set (&qfields::vr_mag_out_aid0, aid);
		// p.vr_mag_out_inst0 = VRGetEntWeaponInst(p, xHand);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, xHand);
		Ent (p).set (&qfields::vr_mag_out_inst0, Ent (I(OFS_RETURN)));
		// p.vr_mag_out = p.vr_mag_out | bit;
	}
	Ent (p).set (&qfields::vr_mag_out, (float)((int)E(p)->vr_mag_out | (int)bit));
	// VRSetEntWeaponClip(p, xHand, 0);
	qc::VRSetEntWeaponClip(p, xHand, 0.0f);
	// VRSetEntWeaponFlags(p, xHand, f | QVR_WPNFLAG_NOMAG);
	qc::VRSetEntWeaponFlags(p, xHand, (float)((int)f | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// VR_Reload_AmmoChanged(p);
	qc::VR_Reload_AmmoChanged(p);
	// VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_mag_out.wav", 1);
	qc::VR_Reload_Sound(p, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(54701, "vr/reload_mag_out.wav"), 1.0f);
	// VR_Reload_Haptic(p, xHand, 0.06, 120, 0.7);
	qc::VR_Reload_Haptic(p, xHand, 0.0599999987f, 120.0f, 0.699999988f);
	// if(at <= time)
	if (at <= G->time)
	{
		// VR_Reload_MagOutRelease(p, xHand, xHow);
		qc::VR_Reload_MagOutRelease(p, xHand, xHow);
	}
	// };
}

// vr_reload.qc:1176
void VR_Reload_EjectOut (int p, float xHand, float xPush, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_EjectOut, 9);
	glm::vec3 out, v3, v4;
	// if(VRGetEntWeapon(p, xHand) == WID_NAILPISTOL)
	if (((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand))) == 29.0f)
	{
		// VR_Reload_MagOutStart(p, xHand, xHow);
		qc::VR_Reload_MagOutStart(p, xHand, xHow);
		// return;
		return;
	}
	// vector out = VR_Reload_MagOutWay(p, xHand);
	out = qc::VR_Reload_MagOutWay(p, xHand);
	// out_z = min(-0.35, out_z);
	out.z = qbi::min_(-0.349999994f, out.z);
	// VR_Reload_Eject(p, xHand, VRGetEntHandVel(p, xHand) * VRMetersToUnits() + normalize(out) * xPush, -1, xHow);
	v4 = (E(p)->handvel * float(xHand != G->cVR_OffHand)) + (E(p)->offhandvel * float(xHand == G->cVR_OffHand));
	v3 = v4 * qc::VRMetersToUnits();
	v4 = qbi::normalize(out) * xPush;
	qc::VR_Reload_Eject(p, xHand, v3 + v4, -1.0f, xHow);
	// };
}

// vr_reload.qc:1189
void VR_Reload_MagOutFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagOutFrame, 2);
	const Ent self = game::self ();
	float h, hand, ternary, ternary_77502, ternary_77504, t0, t1;
	int ternary_77503;
	// if(!self.vr_mag_out)
	if (!QI(self->vr_mag_out))
	{
		// return;
		return;
	}
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// float hand = h ? cVR_OffHand : cVR_MainHand;
		if (h != 0.0f)
		{
			ternary = G->cVR_OffHand;
		}
		else
		{
			ternary = G->TRUE_;
		}
		hand = ternary;
		// if(self.vr_mag_out & (hand == cVR_MainHand ? 2 : 1))
		t0 = self->vr_mag_out;
		t1 = hand == G->TRUE_;
		if (QI(t1))
		{
			ternary_77502 = 2.0f;
		}
		else
		{
			ternary_77502 = 1.0f;
		}
		if ((float)((int)t0 & (int)ternary_77502) != 0.0f)
		{
			// if(self.health <= 0 || !self.ishuman)
			t0 = self->health <= 0.0f;
			if (!QI(t0))
			{
				t1 = !self->ishuman;
			}
			if (t0 || t1)
			{
				// VR_Reload_MagOutRelease(self, hand, "its player dead");
				qc::VR_Reload_MagOutRelease(G->self.ofs (), hand, QSTR(54753, "its player dead"));
				// else if(VRGetEntWeaponInst(self, hand) != VR_HAND_FIELD(self, hand, vr_mag_out_inst1, vr_mag_out_inst0))
			}
			else
			{
				I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), hand);
				t1 = F(OFS_RETURN);
				if (hand == G->TRUE_)
				{
					ternary_77503 = self->vr_mag_out_inst1.ofs ();
				}
				else
				{
					ternary_77503 = self->vr_mag_out_inst0.ofs ();
				}
				if (QI(t1) != ternary_77503)
				{
					// VR_Reload_MagOutRelease(self, hand, "its gun gone from the hand");
					qc::VR_Reload_MagOutRelease(G->self.ofs (), hand, QSTR(54754, "its gun gone from the hand"));
					// else if(time >= VR_HAND_FIELD(self, hand, vr_mag_out_at1, vr_mag_out_at0))
				}
				else
				{
					if (hand == G->TRUE_)
					{
						ternary_77504 = self->vr_mag_out_at1;
					}
					else
					{
						ternary_77504 = self->vr_mag_out_at0;
					}
					if (G->time >= ternary_77504)
					{
						// VR_Reload_MagOutRelease(self, hand, "the button");
						qc::VR_Reload_MagOutRelease(G->self.ofs (), hand, QSTR(54755, "the button"));
					}
					// }
				}
			}
		}
		h = h + 1.0f;
	}
	// };
}

// vr_reload.qc:1218
void VR_Reload_SeatMagInto (float xGunHand, int r, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SeatMagInto, 9);
	const Ent self = game::self ();
	float gunHand, xHand, over, t2, t8, t12, t13;
	int ternary, ternary_77506, ternary_77507;
	// float gunHand = xGunHand;
	gunHand = xGunHand;
	// float xHand = VRGetOtherHand(gunHand);
	xHand = (G->cVR_OffHand * (gunHand != G->cVR_OffHand)) + (gunHand == G->cVR_OffHand);
	// VR_Reload_MagOutRelease(self, gunHand, "a new one seated"); // (the last one still sliding out: gone first)
	qc::VR_Reload_MagOutRelease(G->self.ofs (), gunHand, QSTR(54756, "a new one seated"));
	// VR_Reload_TakeKind(gunHand, r.vr_ammo_aid); // (ammomags: a lava nails' magazine makes it fire lava nails)
	qc::VR_Reload_TakeKind(gunHand, E(r)->vr_ammo_aid);
	// float over = r.vr_ammo_count - VR_ClipSizeIn(self, gunHand);
	t2 = E(r)->vr_ammo_count;
	over = t2 - qc::VR_ClipSizeIn(G->self.ofs (), gunHand);
	// if(over > 0)
	if (over > 0.0f)
	{
		// r.vr_ammo_count = r.vr_ammo_count - over;
		Ent (r).set (&qfields::vr_ammo_count, E(r)->vr_ammo_count - over);
		// VR_AmmoUtil_AddAmmoCountByAmmoId(self, r.vr_ammo_aid, over);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId(G->self.ofs (), E(r)->vr_ammo_aid, over);
	}
	// VRSetEntWeaponClip(self, gunHand, r.vr_ammo_count);
	qc::VRSetEntWeaponClip(G->self.ofs (), gunHand, E(r)->vr_ammo_count);
	// VRSetEntWeaponFlags(self, gunHand, VRGetEntWeaponFlags(self, gunHand) - (VRGetEntWeaponFlags(self, gunHand) &
	t8 = (self->weaponflags * (gunHand != G->cVR_OffHand)) + (self->weaponflags2 * (gunHand == G->cVR_OffHand));
	// QVR_WPNFLAG_NOMAG));
	qc::VRSetEntWeaponFlags(G->self.ofs (), gunHand, t8 - (float)((int)((self->weaponflags * (gunHand != G->cVR_OffHand)) + (self->weaponflags2 * (gunHand == G->cVR_OffHand))) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// if(xHeld)
	if (xHeld != 0.0f)
	{
		// VR_Hand_Release(self, xHand, "reload");
		qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54733, "reload"));
		// r.carry_player = world;
		Ent (r).set (&qfields::carry_player, G->world);
	}
	// if(gunHand == cVR_MainHand)
	if (gunHand == G->TRUE_)
	{
		// self.vr_mag_seated1 = time;
		self.set (&qfields::vr_mag_seated1, G->time);
		// else
		// self.vr_mag_seated0 = time;
	}
	else
	{
		self.set (&qfields::vr_mag_seated0, G->time);
		// VR_Reload_AmmoChanged(self);
	}
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_mag_in.wav", 1);
	qc::VR_Reload_Sound(G->self.ofs (), (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)), QSTR(54700, "vr/reload_mag_in.wav"), 1.0f);
	// if(xHeld)
	if (xHeld != 0.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.06, 150, 0.9);
		qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0599999987f, 150.0f, 0.899999976f);
		// if(!cvar_hget(cvarh_vr_reload_mag_release))
		t12 = qbi::cvar_hget(G->cvarh_vr_reload_mag_release);
		if (!QI(t12))
		{
			// VR_Hand_Busy(self, xHand, VR_HOLD_MAGREHOLD, world, "seated");
			qc::VR_Hand_Busy(G->self.ofs (), xHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_, G->world.ofs (), QSTR(54757, "seated"));
		}
		// VR_Reload_Haptic(self, gunHand, 0.1, 60, 0.9);
	}
	qc::VR_Reload_Haptic(G->self.ofs (), gunHand, 0.100000001f, 60.0f, 0.899999976f);
	// VR_Anim_Event(self, "mag_in", gunHand, xHeld ? "held" : "contact"); // (the animation recorder's: vr_animrec.cpp)
	if (xHeld != 0.0f)
	{
		ternary = QSTR(54759, "held");
	}
	else
	{
		ternary = QSTR(54760, "contact");
	}
	qc::VR_Anim_Event(G->self.ofs (), QSTR(54758, "mag_in"), gunHand, ternary);
	// VR_Reload_Log(sprintf("%s seated (hand %g%s): the gun holds %g", VR_Reload_Desc(r), gunHand,
	I(OFS_RETURN) = qc::VR_Reload_Desc(r);
	// xHeld ? "" : (vr_reload_by_pouch ? ", from the pouch" : ", a loose one by contact"), r.vr_ammo_count));
	t13 = F(OFS_RETURN);
	if (xHeld != 0.0f)
	{
		ternary_77506 = QSTR(53425, "");
	}
	else
	{
		if (G->vr_reload_by_pouch != 0.0f)
		{
			ternary_77507 = QSTR(54762, ", from the pouch");
		}
		else
		{
			ternary_77507 = QSTR(54763, ", a loose one by contact");
		}
		ternary_77506 = ternary_77507;
	}
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54761, "%s seated (hand %g%s): the gun holds %g"), t13, gunHand, ternary_77506, E(r)->vr_ammo_count)));
	// VR_Reload_CellSparks(self, gunHand, r, "seated");
	qc::VR_Reload_CellSparks(G->self.ofs (), gunHand, r, QSTR(54757, "seated"));
	// remove(r);
	QBUILTIN(qb::remove, r);
	// };
}

// vr_reload.qc:1267
void VR_Reload_SeatMag (float xHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SeatMag, 7);
	// VR_Reload_SeatMagInto(VRGetOtherHand(xHand), r, TRUE);
	qc::VR_Reload_SeatMagInto((G->cVR_OffHand * (xHand != G->cVR_OffHand)) + float(xHand == G->cVR_OffHand), r, G->TRUE_);
	// };
}

// vr_reload.qc:1273
float VR_Reload_PortRadius (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PortRadius, 2);
	// if(xWeapon == WID_SUPER_SHOTGUN)
	if (xWeapon == 5.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_sshot_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_sshot_radius);
	}
	// if(xWeapon == WID_NAILGUN)
	if (xWeapon == 6.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_nail_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_nail_radius);
	}
	// if(xWeapon == WID_SUPER_NAILGUN)
	if (xWeapon == 7.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_snail_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_snail_radius);
	}
	// if(xWeapon == WID_LIGHTNING)
	if (xWeapon == 11.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_light_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_light_radius);
	}
	// if(xWeapon == WID_NAILPISTOL)
	if (xWeapon == 29.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_npistol_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_npistol_radius);
	}
	// if(xWeapon == WID_REVOLVER)
	if (xWeapon == 31.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_revolver_radius); // (its cylinder's back face)
		return qbi::cvar_hget(G->cvarh_vr_reload_port_revolver_radius);
	}
	// if(xWeapon == WID_GRENADE_LAUNCHER)
	if (xWeapon == 8.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_gl_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_gl_radius);
	}
	// if(xWeapon == WID_PROXIMITY_GUN)
	if (xWeapon == 9.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_prox_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_prox_radius);
	}
	// if(xWeapon == WID_ROCKET_LAUNCHER)
	if (xWeapon == 10.0f)
	{
		// return cvar_hget(cvarh_vr_reload_port_rl_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_rl_radius);
	}
	// return cvar_hget(cvarh_vr_reload_port_shot_radius);
	return qbi::cvar_hget(G->cvarh_vr_reload_port_shot_radius);
}

// vr_reload.qc:1315
float VR_Reload_PortRadiusOf (float xWeapon, int xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PortRadiusOf, 2);
	// if(xWeapon == WID_SUPER_SHOTGUN && AD_Widowmaker(xInst))
	if (xWeapon == 5.0f && qc::AD_Widowmaker(xInst))
	{
		// return cvar_hget(cvarh_vr_reload_port_widow_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_widow_radius);
	}
	// if(xWeapon == WID_LIGHTNING && AD_PlasmaGunInst(xInst))
	if (xWeapon == 11.0f && qc::AD_PlasmaGunInst(xInst))
	{
		// return cvar_hget(cvarh_vr_reload_port_adplasma_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_port_adplasma_radius);
	}
	// return VR_Reload_PortRadius(xWeapon);
	return qc::VR_Reload_PortRadius(xWeapon);
}

// vr_reload.qc:1329
float VR_Reload_PortRadiusIn (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PortRadiusIn, 10);
	float t4;
	// return VR_Reload_PortRadiusOf(VRGetEntWeapon(p, xHand), VRGetEntWeaponInst(p, xHand));
	t4 = (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand));
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, xHand);
	return qc::VR_Reload_PortRadiusOf(t4, QI(F(OFS_RETURN)));
}

// vr_reload.qc:1335
float VR_Reload_MagRadius (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagRadius, 2);
	// if(xWid == WID_NAILGUN)
	if (xWid == 6.0f)
	{
		// return cvar_hget(cvarh_vr_reload_mag_nail_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_mag_nail_radius);
	}
	// if(xWid == WID_SUPER_NAILGUN)
	if (xWid == 7.0f)
	{
		// return cvar_hget(cvarh_vr_reload_mag_snail_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_mag_snail_radius);
	}
	// if(xWid == WID_LIGHTNING)
	if (xWid == 11.0f)
	{
		// return cvar_hget(cvarh_vr_reload_mag_light_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_mag_light_radius);
	}
	// if(xWid == WID_NAILPISTOL)
	if (xWid == 29.0f)
	{
		// return cvar_hget(cvarh_vr_reload_mag_npistol_radius);
		return qbi::cvar_hget(G->cvarh_vr_reload_mag_npistol_radius);
	}
	// return 0;
	return 0.0f;
}

// vr_reload.qc:1359
glm::vec3 VR_Reload_MagRef (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagRef, 5);
	float top, k;
	glm::vec3 off, v0, v1;
	// float top = 3.3;
	top = 3.29999995f;
	// vector off = '0 0 0';
	off = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(r.vr_ammo_wid == WID_SUPER_NAILGUN)
	switch (qcpp_case(E(r)->vr_ammo_wid))
	{
	case 7:
		// top = 4.7;
		top = 4.69999981f;
		// off = cvar_hget(cvarh_vr_reload_mag_snail_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_snail_y) * '0 1 0' +
		v0 = qbi::cvar_hget(G->cvarh_vr_reload_mag_snail_x) * glm::vec3(1.0f, 0.0f, 0.0f);
		v1 = qbi::cvar_hget(G->cvarh_vr_reload_mag_snail_y) * glm::vec3(0.0f, 1.0f, 0.0f);
		v0 = v0 + v1;
		// cvar_hget(cvarh_vr_reload_mag_snail_z) * '0 0 1';
		v1 = qbi::cvar_hget(G->cvarh_vr_reload_mag_snail_z) * glm::vec3(0.0f, 0.0f, 1.0f);
		off = v0 + v1;
		// else if(r.vr_ammo_wid == WID_LIGHTNING)
		break;
	case 11:
		// top = 3.6;
		top = 3.5999999f;
		// off = cvar_hget(cvarh_vr_reload_mag_light_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_light_y) * '0 1 0' +
		v0 = qbi::cvar_hget(G->cvarh_vr_reload_mag_light_x) * glm::vec3(1.0f, 0.0f, 0.0f);
		v1 = qbi::cvar_hget(G->cvarh_vr_reload_mag_light_y) * glm::vec3(0.0f, 1.0f, 0.0f);
		v0 = v0 + v1;
		// cvar_hget(cvarh_vr_reload_mag_light_z) * '0 0 1';
		v1 = qbi::cvar_hget(G->cvarh_vr_reload_mag_light_z) * glm::vec3(0.0f, 0.0f, 1.0f);
		off = v0 + v1;
		// else if(r.vr_ammo_wid == WID_NAILPISTOL)
		break;
	case 29:
		// top = 2.76; // (make_nailpistol_mags.py: its body's top; the nails peek 0.3 over it)
		top = 2.75999999f;
		// off = cvar_hget(cvarh_vr_reload_mag_npistol_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_npistol_y) * '0 1 0' +
		v0 = qbi::cvar_hget(G->cvarh_vr_reload_mag_npistol_x) * glm::vec3(1.0f, 0.0f, 0.0f);
		v1 = qbi::cvar_hget(G->cvarh_vr_reload_mag_npistol_y) * glm::vec3(0.0f, 1.0f, 0.0f);
		v0 = v0 + v1;
		// cvar_hget(cvarh_vr_reload_mag_npistol_z) * '0 0 1';
		v1 = qbi::cvar_hget(G->cvarh_vr_reload_mag_npistol_z) * glm::vec3(0.0f, 0.0f, 1.0f);
		off = v0 + v1;
		// else
		// off = cvar_hget(cvarh_vr_reload_mag_nail_x) * '1 0 0' + cvar_hget(cvarh_vr_reload_mag_nail_y) * '0 1 0' +
		break;
	default:
		v0 = qbi::cvar_hget(G->cvarh_vr_reload_mag_nail_x) * glm::vec3(1.0f, 0.0f, 0.0f);
		v1 = qbi::cvar_hget(G->cvarh_vr_reload_mag_nail_y) * glm::vec3(0.0f, 1.0f, 0.0f);
		v0 = v0 + v1;
		// cvar_hget(cvarh_vr_reload_mag_nail_z) * '0 0 1';
		v1 = qbi::cvar_hget(G->cvarh_vr_reload_mag_nail_z) * glm::vec3(0.0f, 0.0f, 1.0f);
		off = v0 + v1;
		// float k = propvalue(r, "size");
		break;
	}
	k = QBUILTINF(qb::propvalue, r, QSTR(54730, "size"));
	// if(k <= 0)
	if (k <= 0.0f)
	{
		// k = 1;
		k = 1.0f;
	}
	// makevectors('-1 0 0' * r.angles_x + '0 1 0' * r.angles_y + '0 0 1' * r.angles_z); // (a model's pitch is the other way)
	v0 = glm::vec3(-1.0f, 0.0f, 0.0f) * E(r)->angles.x;
	v0 = v0 + (glm::vec3(0.0f, 1.0f, 0.0f) * E(r)->angles.y);
	QBUILTIN(qb::makevectors, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(r)->angles.z));
	// return r.origin + (v_forward * off_x - v_right * off_y + v_up * (top + off_z)) * k;
	v1 = (G->v_forward * off.x) - (G->v_right * off.y);
	return E(r)->origin + ((v1 + (G->v_up * (top + off.z))) * k);
}

// vr_reload.qc:1396
float VR_Reload_MagFits (int p, float xHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagFits, 3);
	float t5 = F(79716); // (read before written on a path: the VM's slot)
	float t0, t7;
	// return r.vr_ammo_wid && VRGetEntWeapon(p, xHand) == r.vr_ammo_wid &&
	t0 = E(r)->vr_ammo_wid;
	if (t0 != 0.0f)
	{
		t7 = (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand));
		t5 = t7 == E(r)->vr_ammo_wid;
	}
	t0 = t0 && t5;
	if (QI(t0))
	{
		// VR_Reload_GunTakesAid(p, xHand, r.vr_ammo_aid);
		F(OFS_RETURN) = qc::VR_Reload_GunTakesAid(p, xHand, E(r)->vr_ammo_aid);
	}
	return t0 && F(OFS_RETURN);
}

// vr_reload.qc:1405
float VR_Reload_MagAtWell (float xHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagAtWell, 7);
	float gunHand, t2;
	// float gunHand = VRGetOtherHand(xHand);
	gunHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// if(!VR_Reload_MagIn(self, gunHand))
	t2 = qc::VR_Reload_MagIn(G->self.ofs (), gunHand);
	if (!QI(t2))
	{
		// VR_Reload_SeatMag(xHand, r);
		qc::VR_Reload_SeatMag(xHand, r);
		// return TRUE;
		return G->TRUE_;
	}
	// if(!r.vr_ammo_full)
	if (!QI(E(r)->vr_ammo_full))
	{
		// r.vr_ammo_full = TRUE;
		Ent (r).set (&qfields::vr_ammo_full, G->TRUE_);
		// VR_Reload_Haptic(self, xHand, 0.05, 40, 0.5); // (a magazine in already: knock it out)
		qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0500000007f, 40.0f, 0.5f);
	}
	// return FALSE;
	return 0.0f;
}

// vr_reload.qc:1430
float VR_Reload_KindOf (float xWeapon, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_KindOf, 7);
	float aid;
	bool t0;
	// vr_reload_kind_wid = 0;
	G->vr_reload_kind_wid = 0.0f;
	// vr_reload_kind_front = 0;
	G->vr_reload_kind_front = 0.0f;
	// vr_reload_kind_slug = FALSE;
	G->vr_reload_kind_slug = G->cVR_OffHand;
	// if(xWeapon == WID_FIST || xWeapon == WID_GRAPPLE)
	if ((xWeapon == 0.0f) || (xWeapon == 1.0f))
	{
		// return -1;
		return -1.0f;
	}
	// float aid = WeaponIdToAmmoId(xWeapon, xFlags);
	aid = qc::WeaponIdToAmmoId(xWeapon, xFlags);
	// if(aid == AID_SHELLS)
	if (aid == G->TRUE_)
	{
		// vr_reload_kind_slug = xWeapon == WID_REVOLVER;
		G->vr_reload_kind_slug = xWeapon == 31.0f;
		// return aid; // (the shotgun, the super shotgun, the grunts' shotgun: shells, by hand into the shotgun)
		return aid;
	}
	// if(VR_Reload_UsesMag(xWeapon))
	t0 = qc::VR_Reload_UsesMag(xWeapon) != 0.0f;
	if (t0)
	{
		// vr_reload_kind_wid = xWeapon;
		G->vr_reload_kind_wid = xWeapon;
		// return aid;
		return aid;
	}
	// if(VR_Reload_IsFront(xWeapon))
	t0 = qc::VR_Reload_IsFront(xWeapon) != 0.0f;
	if (t0)
	{
		// vr_reload_kind_front = xWeapon; // (its ammo mode's: the rockets, or the multi-rockets)
		G->vr_reload_kind_front = xWeapon;
		// return aid;
		return aid;
	}
	// return -1;
	return -1.0f;
}

// vr_reload.qc:1460
float VR_Reload_Corded (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Corded, 2);
	// if(xWeapon == WID_LASER_CANNON)
	if (xWeapon == 12.0f)
	{
		// return cvar_hget(cvarh_vr_cellcord_laser);
		return qbi::cvar_hget(G->cvarh_vr_cellcord_laser);
	}
	// if(xWeapon == WID_MJOLNIR)
	if (xWeapon == 3.0f)
	{
		// return cvar_hget(cvarh_vr_cellcord_hammer);
		return qbi::cvar_hget(G->cvarh_vr_cellcord_hammer);
	}
	// if(xWeapon == WID_SUPERAXE)
	if (xWeapon == 18.0f)
	{
		// return cvar_hget(cvarh_vr_cellcord_superaxe);
		return qbi::cvar_hget(G->cvarh_vr_cellcord_superaxe);
	}
	// return FALSE;
	return 0.0f;
}

// vr_reload.qc:1483
void VR_Reload_PlayerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PlayerFrame, 1);
	const Ent self = game::self ();
	float t16 = F(77535); // (read before written on a path: the VM's slot)
	float corded, near_, ternary, split, h, hand, ternary_77505, ternary_77506, f, byMag, byMagKinds, aid, ternary_77510, w, ternary_77512, ternary_77513, ternary_77514, ternary_77515, ternary_77516, ternary_77517, ternary_77518, t0, t2, t5, t15;
	int t6;
	// VR_Reload_MagOutFrame();
	qc::VR_Reload_MagOutFrame();
	// float corded = FALSE;
	corded = 0.0f;
	// if(self.ishuman && VR_Reload_Immersive())
	t0 = self->ishuman;
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Reload_Immersive();
	}
	if (t0 && F(OFS_RETURN))
	{
		// corded = (VR_Reload_Corded(VRGetEntWeapon(self, cVR_MainHand)) || VR_Reload_Corded(VRGetEntWeapon(self, cVR_OffHand)));
		t0 = self->weapon;
		t2 = qc::VR_Reload_Corded(t0 + (self->weapon2 * 0.0f));
		if (!(t2 != 0.0f))
		{
			t5 = self->weapon2;
			F(OFS_RETURN) = qc::VR_Reload_Corded((self->weapon * 0.0f) + t5);
		}
		corded = t2 || F(OFS_RETURN);
		// corded = (corded || (cvar_hget(cvarh_vr_cellcord_lance) && (DW_LanceHeld(cVR_MainHand) || DW_LanceHeld(cVR_OffHand))));
		t2 = corded != 0.0f;
		if (!QI(t2))
		{
			t2 = qbi::cvar_hget(G->cvarh_vr_cellcord_lance);
			t6 = QI(t2 != 0.0f);
			if (t6)
			{
				t6 = QI(qc::DW_LanceHeld(G->TRUE_));
				if (!(QF(t6) != 0.0f))
				{
					F(OFS_RETURN) = qc::DW_LanceHeld(G->cVR_OffHand);
				}
				t6 = QI(QF(t6) || F(OFS_RETURN));
			}
			t2 = t2 && QF(t6);
		}
		corded = corded || t2;
	}
	// if(corded)
	if (corded != 0.0f)
	{
		// self.vr_pouch_aid = AID_CELLS;
		self.set (&qfields::vr_pouch_aid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.vr_pouch_wid = WID_LIGHTNING;
		self.set (&qfields::vr_pouch_wid, 11.0f);
		// self.vr_pouch_front = 0;
		self.set (&qfields::vr_pouch_front, 0.0f);
		// self.vr_pouch_slug = FALSE;
		self.set (&qfields::vr_pouch_slug, 0.0f);
	}
	// float near = corded ? -1 : VR_Reload_PouchNearHand();
	if (corded != 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = qc::VR_Reload_PouchNearHand();
	}
	near_ = ternary;
	// float split = -1; // (ammomags: the hand whose gun's two kinds split the pouch in halves; -1 none)
	split = -1.0f;
	// for(float h = 0; h < 2 && !corded; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (4);
		if (!((h < 2.0f) && (!corded))) break;
		// float hand = h ? cVR_OffHand : cVR_MainHand;
		if (h != 0.0f)
		{
			ternary_77505 = G->cVR_OffHand;
		}
		else
		{
			ternary_77505 = G->TRUE_;
		}
		hand = ternary_77505;
		// if(near >= 0)
		if (near_ >= 0.0f)
		{
			// hand = h ? VRGetOtherHand(near) : near;
			if (h != 0.0f)
			{
				ternary_77506 = (G->cVR_OffHand * (near_ != G->cVR_OffHand)) + (near_ == G->cVR_OffHand);
			}
			else
			{
				ternary_77506 = near_;
			}
			hand = ternary_77506;
		}
		// float f = VRGetEntWeaponFlags(self, hand);
		f = (self->weaponflags * (hand != G->cVR_OffHand)) + (self->weaponflags2 * (hand == G->cVR_OffHand));
		// float byMag = VR_Reload_AmmoByMag(self, hand);
		byMag = qc::VR_Reload_AmmoByMag(G->self.ofs (), hand);
		byMagKinds = 0.0f;
		// if(byMag)
		if (byMag != 0.0f)
		{
			// f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO); // (the right half's: its basic kind)
			f = f - (float)((int)f & (int)G->TRUE_);
			// (pouch: halves only with both kinds carried; the other kind alone fills the pouch as usual)
			byMagKinds = reloadPouchKinds(G->self.ofs (), hand);
			if (byMagKinds == 1.0f)
			{
				f = (float)((int)f | (int)G->TRUE_);
			}
		}
		// float aid = VR_Reload_KindOf(VRGetEntWeapon(self, hand), f);
		aid = qc::VR_Reload_KindOf((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand)), f);
		// if(aid >= 0 && self.ishuman && (VR_Reload_Immersive() || VR_FlatReload_ProcIn(self, hand)))
		t16 = self->ishuman;
		t15 = (aid >= 0.0f) && t16;
		if (QI(t15))
		{
			t16 = qc::VR_Reload_Immersive();
			if (!(t16 != 0.0f))
			{
				F(OFS_RETURN) = qc::VR_FlatReload_ProcIn(G->self.ofs (), hand);
			}
			t16 = t16 || F(OFS_RETURN);
		}
		if (t15 && t16)
		{
			// self.vr_pouch_aid = aid;
			self.set (&qfields::vr_pouch_aid, aid);
			// self.vr_pouch_wid = vr_reload_kind_wid;
			self.set (&qfields::vr_pouch_wid, G->vr_reload_kind_wid);
			// self.vr_pouch_front = vr_reload_kind_front;
			self.set (&qfields::vr_pouch_front, G->vr_reload_kind_front);
			// self.vr_pouch_slug = vr_reload_kind_slug;
			self.set (&qfields::vr_pouch_slug, G->vr_reload_kind_slug);
			// split = byMag ? hand : -1; (pouch: and both kinds carried)
			if (byMag != 0.0f && byMagKinds == 2.0f)
			{
				ternary_77510 = hand;
			}
			else
			{
				ternary_77510 = -1.0f;
			}
			split = ternary_77510;
			// break;
			break;
		}
		// }
		h = h + 1.0f;
	}
	// if(!self.vr_pouch_aid)
	if (!QI(self->vr_pouch_aid))
	{
		// self.vr_pouch_aid = AID_SHELLS;
		self.set (&qfields::vr_pouch_aid, G->TRUE_);
		// self.vr_pouch_wid = 0;
		self.set (&qfields::vr_pouch_wid, 0.0f);
		// self.vr_pouch_front = 0;
		self.set (&qfields::vr_pouch_front, 0.0f);
		// self.vr_pouch_slug = FALSE;
		self.set (&qfields::vr_pouch_slug, 0.0f);
	}
	// float w = self.vr_pouch_wid;
	w = self->vr_pouch_wid;
	// self.vr_pouch_kind = w == WID_NAILGUN ? 2 : (w == WID_SUPER_NAILGUN ? 3 : (w == WID_LIGHTNING ? 4 : 1));
	if (w == 6.0f)
	{
		ternary_77512 = 2.0f;
	}
	else
	{
		if (w == 7.0f)
		{
			ternary_77513 = 3.0f;
		}
		else
		{
			if (w == 11.0f)
			{
				ternary_77514 = 4.0f;
			}
			else
			{
				ternary_77514 = 1.0f;
			}
			ternary_77513 = ternary_77514;
		}
		ternary_77512 = ternary_77513;
	}
	self.set (&qfields::vr_pouch_kind, ternary_77512);
	// if(w == WID_NAILPISTOL)
	if (w == 29.0f)
	{
		// self.vr_pouch_kind = 2 + 16; // (a nailgun's kind, its 16 the nail pistol's magazines: vr_pouchitems.cpp)
		self.set (&qfields::vr_pouch_kind, 18.0f);
	}
	// w = self.vr_pouch_front;
	w = self->vr_pouch_front;
	// if(w)
	if (w != 0.0f)
	{
		// self.vr_pouch_kind = w == WID_ROCKET_LAUNCHER ? 5 : (w == WID_GRENADE_LAUNCHER ? 6 : 7);
		if (w == 10.0f)
		{
			ternary_77515 = 5.0f;
		}
		else
		{
			if (w == 8.0f)
			{
				ternary_77516 = 6.0f;
			}
			else
			{
				ternary_77516 = 7.0f;
			}
			ternary_77515 = ternary_77516;
		}
		self.set (&qfields::vr_pouch_kind, ternary_77515);
	}
	// if(self.vr_pouch_aid == AID_LAVA_NAILS || self.vr_pouch_aid == AID_PLASMA || self.vr_pouch_aid == AID_MULTI_ROCKETS ||
	t15 = self->vr_pouch_aid == G->AID_LAVA_NAILS_;
	if (!QI(t15))
	{
		t16 = self->vr_pouch_aid == G->AID_PLASMA_;
	}
	t15 = t15 || t16;
	if (!QI(t15))
	{
		t16 = self->vr_pouch_aid == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t15 = t15 || t16;
	if (!QI(t15))
	{
		// (self.vr_pouch_kind == 1 && self.vr_pouch_slug))
		t16 = (self->vr_pouch_kind == 1.0f) && self->vr_pouch_slug;
	}
	if (t15 || t16)
	{
		// self.vr_pouch_kind = self.vr_pouch_kind + 8; // (the clients draw them glowing, or the multi-rounds: skin 1)
		t16 = QF(QCPP_ADDRESS(G->self, fld::vr_pouch_kind, 129643));
		QCPP_STOREP(QI(t16), QI(self->vr_pouch_kind + 8.0f));
	}
	// self.vr_pouch_count = VR_AmmoUtil_GetAmmoCountByAmmoId(self, self.vr_pouch_aid);
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), self->vr_pouch_aid);
	self.set (&qfields::vr_pouch_count, F(OFS_RETURN));
	// self.vr_pouch_kind2 = 0;
	self.set (&qfields::vr_pouch_kind2, 0.0f);
	// self.vr_pouch_count2 = 0;
	self.set (&qfields::vr_pouch_count2, 0.0f);
	// if(split >= 0 && !(self.vr_pouch_kind & 8))
	if (split >= 0.0f && !(float)((int)self->vr_pouch_kind & (int)8.0f))
	{
		// self.vr_pouch_kind2 = self.vr_pouch_kind + 8;
		self.set (&qfields::vr_pouch_kind2, self->vr_pouch_kind + 8.0f);
		// self.vr_pouch_count2 = VR_AmmoUtil_GetAmmoCountByAmmoId(self, VR_Reload_KindAid(self, split, TRUE));
		F(OFS_RETURN) = qc::VR_Reload_KindAid(G->self.ofs (), split, G->TRUE_);
		F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), F(OFS_RETURN));
		self.set (&qfields::vr_pouch_count2, F(OFS_RETURN));
	}
	// self.vr_ammomag = (VR_Reload_AmmoByMag(self, cVR_OffHand) ? 1 : 0) + (VR_Reload_AmmoByMag(self, cVR_MainHand) ? 2 : 0);
	t15 = qc::VR_Reload_AmmoByMag(G->self.ofs (), G->cVR_OffHand) != 0.0f;
	if (QI(t15))
	{
		ternary_77517 = 1.0f;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	t15 = qc::VR_Reload_AmmoByMag(G->self.ofs (), G->TRUE_) != 0.0f;
	if (QI(t15))
	{
		ternary_77518 = 2.0f;
	}
	else
	{
		ternary_77518 = 0.0f;
	}
	self.set (&qfields::vr_ammomag, ternary_77517 + ternary_77518);
	// };
}

// vr_reload.qc:1571
float VR_Reload_PouchKind (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchKind, 14);
	const Ent self = game::self ();
	float other, f, aid, ternary, t6, t7;
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float f = VRGetEntWeaponFlags(self, other);
	f = (self->weaponflags * (other != G->cVR_OffHand)) + (self->weaponflags2 * (other == G->cVR_OffHand));
	// if(VR_Reload_AmmoByMag(self, other))
	t6 = qc::VR_Reload_AmmoByMag(G->self.ofs (), other) != 0.0f;
	if (QI(t6))
	{
		// f = f - (f & QVR_WPNFLAG_USE_SECONDARY_AMMO);
		f = f - (float)((int)f & (int)G->TRUE_);
		// if(VR_Reload_PouchLeftHalf(self, VRGetEntHandPos(self, xHand))) (pouch: its half when split, else the kind carried)
		t7 = reloadPouchOtherKindAt(G->self.ofs (), other, (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand))) != 0.0f;
		if (QI(t7))
		{
			// f = f | QVR_WPNFLAG_USE_SECONDARY_AMMO;
			f = (float)((int)f | (int)G->TRUE_);
		}
		// float aid = VR_Reload_KindOf(VRGetEntWeapon(self, other), f);
	}
	aid = qc::VR_Reload_KindOf((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand)), f);
	// if(aid >= 0) // (held by its handle or carried anywhere on it)
	if (aid >= 0.0f)
	{
		// return aid;
		return aid;
	}
	// vr_reload_kind_wid = self.vr_pouch_wid;
	G->vr_reload_kind_wid = self->vr_pouch_wid;
	// vr_reload_kind_front = self.vr_pouch_front;
	G->vr_reload_kind_front = self->vr_pouch_front;
	// vr_reload_kind_slug = self.vr_pouch_slug;
	G->vr_reload_kind_slug = self->vr_pouch_slug;
	// return self.vr_pouch_aid ? self.vr_pouch_aid : AID_SHELLS;
	if (self->vr_pouch_aid != 0.0f)
	{
		ternary = self->vr_pouch_aid;
		return ternary;
	}
	ternary = G->TRUE_;
	return ternary;
}

// vr_reload.qc:1599
void VR_Reload_Take (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Take, 2);
	const Ent self = game::self ();
	float t1 = F(77532); // (read before written on a path: the VM's slot)
	float t32 = F(77563); // (read before written on a path: the VM's slot)
	float aid, w, front, slug, have, ssg, revolver, pairs, ternary, n, ternary_77510, widowRoom, gunHand, gf, free, ternary_77515, other, ternary_77517, t0, t8, t15, t19, t27, t39, t41, t45;
	int r, ternary_77519, ternary_77520, ternary_77521;
	glm::vec3 v4;
	// float aid = VR_Reload_PouchKind(xHand);
	aid = qc::VR_Reload_PouchKind(xHand);
	// float w = vr_reload_kind_wid;
	w = G->vr_reload_kind_wid;
	// float front = vr_reload_kind_front;
	front = G->vr_reload_kind_front;
	// float slug = vr_reload_kind_slug;
	slug = G->vr_reload_kind_slug;
	// if(aid < 0 || !(VR_Reload_Immersive() || vr_flatreload_proc_go))
	t0 = aid < 0.0f;
	if (!QI(t0))
	{
		t1 = qc::VR_Reload_Immersive();
		t1 = !(t1 || G->vr_flatreload_proc_go);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float have = VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
	have = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
	// if(have < 1)
	if (have < 1.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.12, 30, 0.8);
		qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.119999997f, 30.0f, 0.800000012f);
		// VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_empty.wav", 0.8);
		qc::VR_Reload_Sound(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54706, "vr/reload_empty.wav"), 0.800000012f);
		// VR_Reload_Log("the pouch is empty");
		qc::VR_Reload_Log(QSTR(54768, "the pouch is empty"));
		// return;
		return;
	}
	// float ssg = VR_Reload_SsgBreaks(self, VRGetOtherHand(xHand));
	ssg = qc::VR_Reload_SsgBreaks(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	// float revolver = VRGetEntWeapon(self, VRGetOtherHand(xHand)) == WID_REVOLVER &&
	t8 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	t8 = ((self->weapon * (t8 != G->cVR_OffHand)) + (self->weapon2 * (t8 == G->cVR_OffHand))) == 31.0f;
	if (QI(t8))
	{
		// VR_Reload_ManualInHand(self, VRGetOtherHand(xHand));
		F(OFS_RETURN) = qc::VR_Reload_ManualInHand(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	}
	revolver = t8 && F(OFS_RETURN);
	// float pairs = revolver ? cvar_hget(cvarh_vr_revolver_shell_pairs) : (cvar_hget(cvarh_vr_reload_shell_pairs) || ssg);
	if (revolver != 0.0f)
	{
		t8 = qbi::cvar_hget(G->cvarh_vr_revolver_shell_pairs);
		ternary = t8;
	}
	else
	{
		t8 = qbi::cvar_hget(G->cvarh_vr_reload_shell_pairs);
		ternary = t8 || ssg;
	}
	pairs = ternary;
	// float n = (pairs && have >= 2) ? 2 : 1;
	if (pairs && (have >= 2.0f))
	{
		ternary_77510 = 2.0f;
	}
	else
	{
		ternary_77510 = 1.0f;
	}
	n = ternary_77510;
	// if(AD_WidowmakerIn(self, VRGetOtherHand(xHand)) && VR_Reload_ManualInHand(self, VRGetOtherHand(xHand)))
	t15 = qc::AD_WidowmakerIn(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	if (t15 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Reload_ManualInHand(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	}
	if (t15 && F(OFS_RETURN))
	{
		// float widowRoom = VR_ClipSizeIn(self, VRGetOtherHand(xHand)) - VRGetEntWeaponClip(self, VRGetOtherHand(xHand));
		t19 = qc::VR_ClipSizeIn(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		widowRoom = t19 - qc::VRGetEntWeaponClip(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		// n = max(1, min(have, min(max(1, widowRoom), max(1, rint(cvar_hget(cvarh_vr_ad_widowmaker_handful))))));
		t19 = qbi::max_(1.0f, widowRoom);
		F(OFS_RETURN) = qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_handful));
		F(OFS_RETURN) = qbi::max_(1.0f, F(OFS_RETURN));
		F(OFS_RETURN) = qbi::min_(t19, F(OFS_RETURN));
		n = qbi::max_(1.0f, qbi::min_(have, F(OFS_RETURN)));
	}
	// if(ssg)
	if (ssg != 0.0f)
	{
		// float gunHand = VRGetOtherHand(xHand);
		gunHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		// float gf = VRGetEntWeaponFlags(self, gunHand);
		gf = (self->weaponflags * (gunHand != G->cVR_OffHand)) + (self->weaponflags2 * (gunHand == G->cVR_OffHand));
		// float free = 2 - VRGetEntWeaponClip(self, gunHand) - ((gf & QVR_WPNFLAG_SSG_OPEN) ? 0 : VR_Reload_SsgSpentOf(gf));
		t27 = 2.0f - qc::VRGetEntWeaponClip(G->self.ofs (), gunHand);
		if ((float)((int)gf & (int)G->FL_MONSTER_) != 0.0f)
		{
			ternary_77515 = 0.0f;
		}
		else
		{
			ternary_77515 = qc::VR_Reload_SsgSpentOf(gf);
		}
		free = t27 - ternary_77515;
		// if(free == 1)
		if (free == 1.0f)
		{
			// n = 1;
			n = 1.0f;
		}
		// else if(n == 2 && aid == AID_SHELLS && VR_Reload_ManualInHand(self, VRGetOtherHand(xHand)) &&
	}
	else
	{
		t27 = ((n == 2.0f) && (aid == G->TRUE_)) && qc::VR_Reload_ManualInHand(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		if (QI(t27))
		{
			// VR_ClipSizeIn(self, VRGetOtherHand(xHand)) - VRGetEntWeaponClip(self, VRGetOtherHand(xHand)) < 2)
			t32 = qc::VR_ClipSizeIn(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
			t32 = t32 - qc::VRGetEntWeaponClip(G->self.ofs (), (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
			t32 = t32 < 2.0f;
		}
		if (t27 && t32)
		{
			// n = 1; // (one place left in the gun's tube, or none: a single shell, not a pair)
			n = 1.0f;
		}
		// if(w)
	}
	if (w != 0.0f)
	{
		// float other = VRGetOtherHand(xHand);
		other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		// n = min(VRGetEntWeapon(self, other) == w ? VR_ClipSizeIn(self, other) : WeaponIdToBaseClipSize(w), have);
		if (((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) == w)
		{
			t39 = qc::VR_ClipSizeIn(G->self.ofs (), other);
			ternary_77517 = t39;
		}
		else
		{
			ternary_77517 = qc::WeaponIdToBaseClipSize(w);
		}
		n = qbi::min_(ternary_77517, have);
	}
	// if(front)
	if (front != 0.0f)
	{
		// n = 1; // (a launcher's round: one at a time)
		n = 1.0f;
		// vr_reload_make_front = front;
		G->vr_reload_make_front = front;
	}
	// entity r = VR_Reload_MakeRound(w, aid, n, VRGetEntHandPos(self, xHand), VRGetEntHandRot(self, xHand));
	v4 = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	r = qc::VR_Reload_MakeRound(w, aid, n, v4, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)));
	// if(slug && !w && !front && aid == AID_SHELLS)
	t41 = (slug && (!w)) && (!front);
	if (t41 && (aid == G->TRUE_))
	{
		// r.skin = 1; // (for the heavy revolver: its blue slug, as in its chambers)
		Ent (r).set (&qfields::skin, 1.0f);
	}
	// VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, n);
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId(G->self.ofs (), aid, n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// vr_carry_quiet = TRUE; // (the pouch's own sound)
	G->vr_carry_quiet = G->TRUE_;
	// VR_Carry_Start(self, xHand, r);
	qc::VR_Carry_Start(G->self.ofs (), xHand, r);
	// vr_carry_quiet = FALSE;
	G->vr_carry_quiet = G->cVR_OffHand;
	// if(r.vr_shootnade)
	if (E(r)->vr_shootnade != 0.0f)
	{
		// VR_GrenShot_Update(r); // (in a hand: no shot meets it)
		qc::VR_GrenShot_Update(r);
	}
	// if(front)
	if (front != 0.0f)
	{
		// r.carry_offset = carryfrontpouch(r, VRGetEntHandRot(self, xHand), r.carry_offset);
		QBUILTIN(qb::carryfrontpouch, r, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)), E(r)->carry_offset);
		Ent (r).set (&qfields::carry_offset, QV(OFS_RETURN));
	}
	// VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.9);
	qc::VR_Reload_Sound(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54702, "vr/reload_pouch.wav"), 0.899999976f);
	// VR_Reload_Haptic(self, xHand, 0.07, 120, 0.7);
	qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0700000003f, 120.0f, 0.699999988f);
	// VR_Anim_Event(self, "pouch_take", xHand, ftos(n)); // (the animation recorder's: vr_animrec.cpp)
	QBUILTIN(qb::ftos, n);
	qc::VR_Anim_Event(G->self.ofs (), QSTR(54769, "pouch_take"), xHand, QI(F(OFS_RETURN)));
	// VR_Reload_Log(sprintf("%s taken from the pouch by hand %g: %g left", (w || front) ? VR_Reload_Desc(r) : (n > 2 ?
	if (w || front)
	{
		t45 = QF(qc::VR_Reload_Desc(r));
		ternary_77519 = QI(t45);
	}
	else
	{
		if (n > 2.0f)
		{
			// sprintf("a handful of %g shells", n) : (n == 2 ? "a taped pair" : "a shell")), xHand,
			t45 = QBUILTINF(qb::sprintf, QSTR(54771, "a handful of %g shells"), n);
			ternary_77520 = QI(t45);
		}
		else
		{
			if (n == 2.0f)
			{
				ternary_77521 = QSTR(54772, "a taped pair");
			}
			else
			{
				ternary_77521 = QSTR(54729, "a shell");
			}
			ternary_77520 = ternary_77521;
		}
		ternary_77519 = ternary_77520;
		// VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
	}
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54770, "%s taken from the pouch by hand %g: %g left"), ternary_77519, xHand, F(OFS_RETURN))));
	// };
}

// vr_reload.qc:1689
float VR_Reload_LetGo (float xHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LetGo, 2);
	float t0;
	// if(!VR_Reload_IsRound(r) || !VR_Reload_AtPouch(self, xHand))
	if (!qc::VR_Reload_IsRound(r) || !qc::VR_Reload_AtPouch(G->self.ofs (), xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_CollectFx_Note(r);
	qc::VR_CollectFx_Note(r);
	// if(!VR_Reload_Refund(self, r, xHand))
	t0 = qc::VR_Reload_Refund(G->self.ofs (), r, xHand);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_CollectFx_Send(xHand, r, QVR_HS_AMMO_POUCH); // (drawn going in: vr_collect_fx)
	qc::VR_CollectFx_Send(xHand, r, G->IID_EMPATHY_SHIELDS_);
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:1705
float VR_Reload_IsAmmoBox (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IsAmmoBox, 15);
	float t0, t1;
	int c;
	// string c = e.classname;
	c = E(e)->classname.id ();
	// return c == "item_shells" || c == "item_spikes" || c == "item_rockets" || c == "item_cells" ||
	t0 = QCPP_SEQ(c, QSTR(51081, "item_shells")) || QCPP_SEQ(c, QSTR(51082, "item_spikes"));
	t0 = t0 || QCPP_SEQ(c, QSTR(51083, "item_rockets"));
	t0 = t0 || QCPP_SEQ(c, QSTR(51087, "item_cells"));
	// c == "item_lava_spikes" || c == "item_multi_rockets" || c == "item_plasma" ||
	t0 = t0 || QCPP_SEQ(c, QSTR(51084, "item_lava_spikes"));
	t0 = t0 || QCPP_SEQ(c, QSTR(51085, "item_multi_rockets"));
	t1 = QCPP_SEQ(c, QSTR(51086, "item_plasma"));
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// e.carry_use == ammo_touch || e.carry_use == MGH_horde_ammo_touch;
		t1 = E(e)->carry_use == G->ammo_touch;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(e)->carry_use == G->MGH_horde_ammo_touch;
	}
	return t0 || t1;
}

// vr_reload.qc:1716
float VR_Reload_PouchTakesBox (float xHand, int box)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchTakesBox, 3);
	// if(!VR_Reload_AtPouch(self, xHand) || !VR_Reload_IsAmmoBox(box))
	if (!qc::VR_Reload_AtPouch(G->self.ofs (), xHand) || !qc::VR_Reload_IsAmmoBox(box))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Carry_Take(xHand, box);
	qc::VR_Carry_Take(xHand, box);
	// if(box.model == string_null)
	if (QCPP_SEQ(E(box)->model, G->string_null))
	{
		// VR_Reload_Sound(self, VRGetHandChannel(xHand), "vr/reload_pouch.wav", 0.8);
		qc::VR_Reload_Sound(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54702, "vr/reload_pouch.wav"), 0.800000012f);
		// VR_Reload_Haptic(self, xHand, 0.08, 90, 0.7);
		qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0799999982f, 90.0f, 0.699999988f);
		// VR_Reload_Log(sprintf("an ammo box into the pouch (hand %g)", xHand));
		qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54773, "an ammo box into the pouch (hand %g)"), xHand)));
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Carry_FullCue(xHand, box); // (full up: it drops there, not a miss of the pouch)
	qc::VR_Carry_FullCue(xHand, box);
	// VR_Hand_Release(self, xHand, "reload");
	qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54733, "reload"));
	// VR_Carry_Loose(box);
	qc::VR_Carry_Loose(box);
	// box.velocity = '0 0 0';
	Ent (box).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:1744
void VR_Reload_HitFrame (float xGunHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_HitFrame, 6);
	const Ent self = game::self ();
	float t3 = F(77540); // (read before written on a path: the VM's slot)
	float t7 = F(77544); // (read before written on a path: the VM's slot)
	float other, seated, ternary, ternary_77503, ternary_77504, d, t2, t8, t11, t13, t14, t15;
	int held;
	glm::vec3 at, m0, ternary_77513, m1, ternary_77519, rel, ternary_77525, v3, v7, v12, v13;
	// float other = VRGetOtherHand(xGunHand);
	other = (G->cVR_OffHand * (xGunHand != G->cVR_OffHand)) + (xGunHand == G->cVR_OffHand);
	// float seated = VR_HAND_FIELD(self, xGunHand, vr_mag_seated1, vr_mag_seated0);
	if (xGunHand == G->TRUE_)
	{
		ternary = self->vr_mag_seated1;
	}
	else
	{
		ternary = self->vr_mag_seated0;
	}
	seated = ternary;
	// if(!VR_Reload_MagIn(self, xGunHand) || (self.vr_mag_pull & (other == cVR_MainHand ? 2 : 1)) ||
	t2 = !qc::VR_Reload_MagIn(G->self.ofs (), xGunHand);
	if (!QI(t2))
	{
		t3 = self->vr_mag_pull;
		if (other == G->TRUE_)
		{
			ternary_77503 = 2.0f;
		}
		else
		{
			ternary_77503 = 1.0f;
		}
		t3 = (float)((int)t3 & (int)ternary_77503);
	}
	t2 = t2 || t3;
	if (!QI(t2))
	{
		// time < seated + 0.5 || (VRGetEntWeapon(self, xGunHand) == WID_NAILPISTOL && !cvar_hget(cvarh_vr_nailpistol_mag_pull)))
		t3 = G->time < (seated + 0.5f);
	}
	t2 = t2 || t3;
	if (!QI(t2))
	{
		t8 = self->weapon2 * (xGunHand == G->cVR_OffHand);
		t7 = ((self->weapon * (xGunHand != G->cVR_OffHand)) + t8) == 29.0f && !qbi::cvar_hget(G->cvarh_vr_nailpistol_mag_pull);
	}
	if (t2 || t7)
	{
		// return;
		return;
	}
	// if(VRIsHandEmpty(self, other) && VR_HandGrabUtil_StartedHandGrabbing(self, other) &&
	t2 = qc::VRIsHandEmpty(G->self.ofs (), other);
	t7 = t2 != 0.0f;
	if (QI(t7))
	{
		F(OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing(G->self.ofs (), other);
	}
	t2 = t2 && F(OFS_RETURN);
	// VR_HAND_FIELD(self, other, mainhand_hotspot, offhand_hotspot) == QVR_HS_MAGAZINE)
	if (QI(t2))
	{
		if (other == G->TRUE_)
		{
			ternary_77504 = self->mainhand_hotspot;
		}
		else
		{
			ternary_77504 = self->offhand_hotspot;
		}
		t7 = ternary_77504 == G->IID_HORN_OF_CONJURING_;
	}
	if (t2 && t7)
	{
		// return; // (taking hold of it, not hitting it: VR_Reload_MagFrame)
		return;
	}
	// vector at = VRGetEntHandPos(self, other);
	at = (self->handpos * float(other != G->cVR_OffHand)) + (self->offhandpos * float(other == G->cVR_OffHand));
	// float d = VR_Reload_MagDist(self, xGunHand, at);
	d = qc::VR_Reload_MagDist(G->self.ofs (), xGunHand, at);
	// entity held = VR_Carry_Held(self, other);
	held = qc::VR_Carry_Held(G->self.ofs (), other);
	// if(held != world && held.vr_ammo_wid)
	if ((held != G->world.ofs ()) && E(held)->vr_ammo_wid)
	{
		// d = min(d, VR_Reload_MagDist(self, xGunHand, held.origin));
		F(OFS_RETURN) = qc::VR_Reload_MagDist(G->self.ofs (), xGunHand, E(held)->origin);
		d = qbi::min_(d, F(OFS_RETURN));
		// d = min(d, VR_Reload_MagDist(self, xGunHand, VR_Reload_MagRef(held)));
		QSETV(OFS_RETURN, qc::VR_Reload_MagRef(held));
		F(OFS_RETURN) = qc::VR_Reload_MagDist(G->self.ofs (), xGunHand, QV(OFS_RETURN));
		d = qbi::min_(d, F(OFS_RETURN));
		// else if(held != world)
	}
	else if (held != G->world.ofs ())
	{
		// vector m0 = VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos);
		if (xGunHand == G->TRUE_)
		{
			ternary_77513 = self->loadportpos;
		}
		else
		{
			ternary_77513 = self->offloadportpos;
		}
		m0 = ternary_77513;
		// vector m1 = m0;
		m1 = m0;
		// if(VR_Reload_HasMagBox(self, xGunHand))
		t7 = qc::VR_Reload_HasMagBox(G->self.ofs (), xGunHand) != 0.0f;
		if (QI(t7))
		{
			// m0 = VR_Reload_MagBoxPos(self, xGunHand) - VR_Reload_MagBoxUp(self, xGunHand);
			QSETV(OFS_RETURN, qc::VR_Reload_MagBoxPos(G->self.ofs (), xGunHand));
			v3 = QV(OFS_RETURN);
			m0 = v3 - qc::VR_Reload_MagBoxUp(G->self.ofs (), xGunHand);
			// m1 = VR_Reload_MagBoxPos(self, xGunHand) + VR_Reload_MagBoxUp(self, xGunHand);
			QSETV(OFS_RETURN, qc::VR_Reload_MagBoxPos(G->self.ofs (), xGunHand));
			v3 = QV(OFS_RETURN);
			m1 = v3 + qc::VR_Reload_MagBoxUp(G->self.ofs (), xGunHand);
		}
		// d = min(d, VR_Reload_MagDist(self, xGunHand, shapenearest(held, m0, m1)));
		QBUILTIN(qb::shapenearest, held, m0, m1);
		F(OFS_RETURN) = qc::VR_Reload_MagDist(G->self.ofs (), xGunHand, QV(OFS_RETURN));
		d = qbi::min_(d, F(OFS_RETURN));
	}
	// if(VRGetEntWeapon(self, other) != WID_FIST)
	if (((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) != 0.0f)
	{
		// d = min(d, VR_Reload_MagLineDist(self, xGunHand, at, VR_HAND_FIELD(self, other, muzzlepos, offmuzzlepos)));
		if (other == G->TRUE_)
		{
			ternary_77519 = self->muzzlepos;
		}
		else
		{
			ternary_77519 = self->offmuzzlepos;
		}
		F(OFS_RETURN) = qc::VR_Reload_MagLineDist(G->self.ofs (), xGunHand, at, ternary_77519);
		d = qbi::min_(d, F(OFS_RETURN));
	}
	// if(d > cvar_hget(cvarh_vr_reload_hit_reach))
	t11 = d > qbi::cvar_hget(G->cvarh_vr_reload_hit_reach);
	if (QI(t11))
	{
		// return;
		return;
	}
	// vector rel = VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand);
	v7 = (self->handvel * float(other != G->cVR_OffHand)) + (self->offhandvel * float(other == G->cVR_OffHand));
	rel = v7 - ((self->handvel * float(xGunHand != G->cVR_OffHand)) + (self->offhandvel * float(xGunHand == G->cVR_OffHand)));
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
	t13 = qbi::cvar_hget(G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI(t13))
	{
		// vlen(rel), d, cvar_hget(cvarh_vr_reload_bump_speed)));
		t13 = qbi::vlen(rel);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_bump_speed);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54774, "reload: a hit on the magazine at %.2f m/s, %.1f units from i..."), t13, d, F(OFS_RETURN)));
	}
	// if(vlen(rel) < cvar_hget(cvarh_vr_reload_bump_speed))
	t13 = qbi::vlen(rel);
	t13 = t13 < qbi::cvar_hget(G->cvarh_vr_reload_bump_speed);
	if (QI(t13))
	{
		// return;
		return;
	}
	// VR_Reload_Eject(self, xGunHand, VRGetEntHandVel(self, xGunHand) * VRMetersToUnits() + normalize(rel) *
	v13 = (self->handvel * float(xGunHand != G->cVR_OffHand)) + (self->offhandvel * float(xGunHand == G->cVR_OffHand));
	v12 = v13 * qc::VRMetersToUnits();
	QSETV(OFS_RETURN, qbi::normalize(rel));
	// (vlen(rel) * 0.7 * VRMetersToUnits()) + '0 0 40', -1, sprintf("knocked out by a hit at %.2f m/s, %.1f units from it, %.1f from its top",
	v13 = QV(OFS_RETURN);
	t14 = qbi::vlen(rel) * 0.699999988f;
	t14 = t14 * qc::VRMetersToUnits();
	v12 = (v12 + (v13 * t14)) + glm::vec3(0.0f, 0.0f, 40.0f);
	// vlen(rel), d, vlen(at - VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos))));
	t15 = qbi::vlen(rel);
	if (xGunHand == G->TRUE_)
	{
		ternary_77525 = self->loadportpos;
	}
	else
	{
		ternary_77525 = self->offloadportpos;
	}
	F(OFS_RETURN) = qbi::vlen(at - ternary_77525);
	QBUILTIN(qb::sprintf, QSTR(54775, "knocked out by a hit at %.2f m/s, %.1f units from it, %.1f f..."), t15, d, F(OFS_RETURN));
	qc::VR_Reload_Eject(G->self.ofs (), xGunHand, v12, -1.0f, QI(F(OFS_RETURN)));
	// if(held != world && held.vr_ammo_wid)
	if ((held != G->world.ofs ()) && E(held)->vr_ammo_wid)
	{
		// VR_Reload_MarkFresh(held, self); // (the bump: it seats once brought back to the well)
		qc::VR_Reload_MarkFresh(held, G->self.ofs ());
	}
	// VR_Reload_Haptic(self, other, 0.06, 90, 0.8);
	qc::VR_Reload_Haptic(G->self.ofs (), other, 0.0599999987f, 90.0f, 0.800000012f);
	// };
}

// vr_reload.qc:1828
float VR_Reload_SnapRate (float xHand, float xGunHand, float xStart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SnapRate, 8);
	const Ent self = game::self ();
	float t4 = F(79892); // (read before written on a path: the VM's slot)
	float main_, t0, ternary, c, angle, rate, ternary_77538, t3;
	glm::vec3 gf, gr, gu, f, u, f0, ternary_77523, u0, ternary_77529, turn, v6, v7;
	// makevectors(VRGetEntHandRot(self, xGunHand));
	QBUILTIN(qb::makevectors, (self->handrot * float(xGunHand != G->cVR_OffHand)) + (self->offhandrot * float(xGunHand == G->cVR_OffHand)));
	// vector gf = v_forward;
	gf = G->v_forward;
	// vector gr = v_right;
	gr = G->v_right;
	// vector gu = v_up;
	gu = G->v_up;
	// makevectors(VRGetEntHandRot(self, xHand));
	QBUILTIN(qb::makevectors, (self->handrot * float(xHand != G->cVR_OffHand)) + (self->offhandrot * float(xHand == G->cVR_OffHand)));
	// vector f = (v_forward * gf) * '1 0 0' + (v_forward * gr) * '0 1 0' + (v_forward * gu) * '0 0 1';
	v6 = qdot(G->v_forward, gf) * glm::vec3(1.0f, 0.0f, 0.0f);
	v6 = v6 + (qdot(G->v_forward, gr) * glm::vec3(0.0f, 1.0f, 0.0f));
	f = v6 + (qdot(G->v_forward, gu) * glm::vec3(0.0f, 0.0f, 1.0f));
	// vector u = (v_up * gf) * '1 0 0' + (v_up * gr) * '0 1 0' + (v_up * gu) * '0 0 1';
	v6 = qdot(G->v_up, gf) * glm::vec3(1.0f, 0.0f, 0.0f);
	v6 = v6 + (qdot(G->v_up, gr) * glm::vec3(0.0f, 1.0f, 0.0f));
	u = v6 + (qdot(G->v_up, gu) * glm::vec3(0.0f, 0.0f, 1.0f));
	// float main = xHand == cVR_MainHand;
	main_ = xHand == G->TRUE_;
	// float t0 = main ? self.vr_mag_snap_t1 : self.vr_mag_snap_t0;
	if (main_ != 0.0f)
	{
		ternary = self->vr_mag_snap_t1;
	}
	else
	{
		ternary = self->vr_mag_snap_t0;
	}
	t0 = ternary;
	// if(xStart || t0 > time || time - t0 > 1)
	t3 = xStart || (t0 > G->time);
	if (!QI(t3))
	{
		t4 = (G->time - t0) > 1.0f;
	}
	if (t3 || t4)
	{
		// t0 = time;
		t0 = G->time;
		// else if(time - t0 >= vr_reload_snap_window)
	}
	else if ((G->time - t0) >= G->VR_SWISH_LEAST_)
	{
		// vector f0 = main ? self.vr_mag_snap_f1 : self.vr_mag_snap_f0;
		if (main_ != 0.0f)
		{
			ternary_77523 = self->vr_mag_snap_f1;
		}
		else
		{
			ternary_77523 = self->vr_mag_snap_f0;
		}
		f0 = ternary_77523;
		// vector u0 = main ? self.vr_mag_snap_u1 : self.vr_mag_snap_u0;
		if (main_ != 0.0f)
		{
			ternary_77529 = self->vr_mag_snap_u1;
		}
		else
		{
			ternary_77529 = self->vr_mag_snap_u0;
		}
		u0 = ternary_77529;
		// float c = ((f * f0) + (u * u0) + (f * f0) * (u * u0) - (f * u0) * (u * f0) - 1) * 0.5;
		t3 = qdot(f, f0) + qdot(u, u0);
		t3 = t3 + (qdot(f, f0) * qdot(u, u0));
		c = ((t3 - (qdot(f, u0) * qdot(u, f0))) - 1.0f) * 0.5f;
		// c = max(-1, min(1, c));
		c = qbi::max_(-1.0f, qbi::min_(1.0f, c));
		// vector turn = vectoangles(c * '1 0 0' + sqrt(max(0, 1 - c * c)) * '0 1 0');
		v6 = c * glm::vec3(1.0f, 0.0f, 0.0f);
		v7 = qbi::sqrt(qbi::max_(0.0f, 1.0f - (c * c))) * glm::vec3(0.0f, 1.0f, 0.0f);
		turn = QBUILTINV(qb::vectoangles, v6 + v7);
		// float angle = turn_y;
		angle = turn.y;
		// float rate = angle / (time - t0);
		rate = angle / (G->time - t0);
		// if(main)
		if (main_ != 0.0f)
		{
			// self.vr_mag_snap_rate1 = rate;
			self.set (&qfields::vr_mag_snap_rate1, rate);
			// else
			// self.vr_mag_snap_rate0 = rate;
		}
		else
		{
			self.set (&qfields::vr_mag_snap_rate0, rate);
			// t0 = time;
		}
		t0 = G->time;
		// else
		// return main ? self.vr_mag_snap_rate1 : self.vr_mag_snap_rate0; // (inside the window: its last)
	}
	else
	{
		if (main_ != 0.0f)
		{
			ternary_77538 = self->vr_mag_snap_rate1;
			return ternary_77538;
		}
		ternary_77538 = self->vr_mag_snap_rate0;
		return ternary_77538;
		// if(main)
	}
	if (main_ != 0.0f)
	{
		// self.vr_mag_snap_f1 = f;
		self.set (&qfields::vr_mag_snap_f1, f);
		// self.vr_mag_snap_u1 = u;
		self.set (&qfields::vr_mag_snap_u1, u);
		// self.vr_mag_snap_t1 = t0;
		self.set (&qfields::vr_mag_snap_t1, t0);
		// if(xStart)
		if (xStart != 0.0f)
		{
			// self.vr_mag_snap_rate1 = 0;
			self.set (&qfields::vr_mag_snap_rate1, 0.0f);
		}
		// return self.vr_mag_snap_rate1;
		return self->vr_mag_snap_rate1;
	}
	// self.vr_mag_snap_f0 = f;
	self.set (&qfields::vr_mag_snap_f0, f);
	// self.vr_mag_snap_u0 = u;
	self.set (&qfields::vr_mag_snap_u0, u);
	// self.vr_mag_snap_t0 = t0;
	self.set (&qfields::vr_mag_snap_t0, t0);
	// if(xStart)
	if (xStart != 0.0f)
	{
		// self.vr_mag_snap_rate0 = 0;
		self.set (&qfields::vr_mag_snap_rate0, 0.0f);
	}
	// return self.vr_mag_snap_rate0;
	return self->vr_mag_snap_rate0;
}

// vr_reload.qc:1896
void VR_Reload_MagFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagFrame, 2);
	const Ent self = game::self ();
	float bit, ternary, secBit, ternary_77503, sec, secWas, gunHand, grabbing, rehold, ternary_77509, apart, on, ternary_77512, speed, snap, further, ternary_77530, t0, t3, t4, t5, t9, t10, t11, t13, t14;
	int ternary_77513, ternary_77514, why;
	glm::vec3 rel, out, ternary_77521, ternary_77524, v4, v13, v19;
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
	// float secBit = xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY;
	if (xHand == G->TRUE_)
	{
		ternary_77503 = G->QVR_VRBITS0_MAINHAND_SECONDARY_;
	}
	else
	{
		ternary_77503 = G->QVR_VRBITS0_OFFHAND_SECONDARY_;
	}
	secBit = ternary_77503;
	// float sec = VRHasBit(self.vrbits0, secBit);
	sec = !(!(float)((int)self->vrbits0 & (int)secBit));
	// float secWas = (self.vr_reload_sec & bit) != 0;
	secWas = (float)((int)self->vr_reload_sec & (int)bit) != 0.0f;
	// self.vr_reload_sec = self.vr_reload_sec - (self.vr_reload_sec & bit);
	t0 = self->vr_reload_sec - (float)((int)self->vr_reload_sec & (int)bit);
	t3 = QF(QCPP_ADDRESS(G->self, fld::vr_reload_sec, 130642));
	QCPP_STOREP(QI(t3), QI(t0));
	// if(sec)
	if (sec != 0.0f)
	{
		// self.vr_reload_sec = self.vr_reload_sec | bit;
		t3 = QF(QCPP_ADDRESS(G->self, fld::vr_reload_sec, 130648));
		QCPP_STOREP(QI(t3), QI((float)((int)self->vr_reload_sec | (int)bit)));
	}
	// if(self.health <= 0 || !self.ishuman)
	if (self->health <= 0.0f || !self->ishuman)
	{
		// self.vr_mag_pull = 0;
		self.set (&qfields::vr_mag_pull, 0.0f);
		// VR_Hand_Unbusy(self, cVR_OffHand, VR_HOLD_MAGREHOLD, "dead");
		qc::VR_Hand_Unbusy(G->self.ofs (), G->cVR_OffHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_, QSTR(54776, "dead"));
		// VR_Hand_Unbusy(self, cVR_MainHand, VR_HOLD_MAGREHOLD, "dead");
		qc::VR_Hand_Unbusy(G->self.ofs (), G->TRUE_, G->QVR_HS_RIGHT_UPPER_HOLSTER_, QSTR(54776, "dead"));
		// return;
		return;
	}
	// if(sec && !secWas && cvar_hget(cvarh_vr_reload_eject_button) && VR_Reload_MagIn(self, xHand))
	if (((sec && (!secWas)) && qbi::cvar_hget(G->cvarh_vr_reload_eject_button)) && qc::VR_Reload_MagIn(G->self.ofs (), xHand))
	{
		// VR_Reload_EjectOut(self, xHand, 40, "the button");
		qc::VR_Reload_EjectOut(G->self.ofs (), xHand, 40.0f, QSTR(54755, "the button"));
	}
	// VR_Reload_HitFrame(xHand);
	qc::VR_Reload_HitFrame(xHand);
	// float gunHand = VRGetOtherHand(xHand);
	gunHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float grabbing = VR_HandGrabUtil_IsHandGrabbing(self, xHand);
	t5 = (float)((int)self->vrbits0 & (int)G->FL_CLIENT_);
	t9 = (!(!t5)) * (xHand != G->cVR_OffHand);
	grabbing = t9 + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand));
	// float rehold = VR_Hand_Kind(self, xHand) == VR_HOLD_MAGREHOLD;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77509 = self->vr_hold_kind_off;
	}
	else
	{
		ternary_77509 = self->vr_hold_kind_main;
	}
	rehold = ternary_77509 == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	// VR_Hand_Unbusy(self, xHand, VR_HOLD_MAGREHOLD, "pull frame");
	qc::VR_Hand_Unbusy(G->self.ofs (), xHand, G->QVR_HS_RIGHT_UPPER_HOLSTER_, QSTR(54777, "pull frame"));
	// if(!grabbing || !VR_Reload_MagIn(self, gunHand) ||
	t4 = !grabbing || !qc::VR_Reload_MagIn(G->self.ofs (), gunHand);
	if (!QI(t4))
	{
		// (VRGetEntWeapon(self, gunHand) == WID_NAILPISTOL && !cvar_hget(cvarh_vr_nailpistol_mag_pull)))
		t10 = self->weapon2 * (gunHand == G->cVR_OffHand);
		t9 = ((self->weapon * (gunHand != G->cVR_OffHand)) + t10) == 29.0f;
		if (QI(t9))
		{
			t10 = !qbi::cvar_hget(G->cvarh_vr_nailpistol_mag_pull);
		}
		t9 = t9 && t10;
	}
	if (t4 || t9)
	{
		// self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
		t4 = self->vr_mag_pull - (float)((int)self->vr_mag_pull & (int)bit);
		self.set (&qfields::vr_mag_pull, t4);
		// return;
		return;
	}
	// float apart = vlen(VRGetEntHandPos(self, xHand) - VRGetEntHandPos(self, gunHand));
	v4 = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
	apart = qbi::vlen(v4 - ((self->handpos * float(gunHand != G->cVR_OffHand)) + (self->offhandpos * float(gunHand == G->cVR_OffHand))));
	// if(!(self.vr_mag_pull & bit))
	if (!QI((float)((int)self->vr_mag_pull & (int)bit)))
	{
		// float on = VR_Reload_HasMagBox(self, gunHand)
		// ? VR_HAND_FIELD(self, xHand, mainhand_hotspot, offhand_hotspot) == QVR_HS_MAGAZINE
		t10 = qc::VR_Reload_HasMagBox(G->self.ofs (), gunHand) != 0.0f;
		if (QI(t10))
		{
			if (xHand == G->TRUE_)
			{
				ternary_77512 = self->mainhand_hotspot;
			}
			else
			{
				ternary_77512 = self->offhand_hotspot;
			}
			ternary_77513 = QI(ternary_77512 == G->IID_HORN_OF_CONJURING_);
			// : VR_Reload_MagDist(self, gunHand, VRGetEntHandPos(self, xHand)) <= cvar_hget(cvarh_vr_reload_pull_reach);
		}
		else
		{
			F(OFS_RETURN) = qc::VR_Reload_MagDist(G->self.ofs (), gunHand, (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand)));
			t11 = F(OFS_RETURN);
			ternary_77513 = QI(t11 <= qbi::cvar_hget(G->cvarh_vr_reload_pull_reach));
		}
		on = QF(ternary_77513);
		// if(((VR_HandGrabUtil_StartedHandGrabbing(self, xHand) && on) || rehold) && VR_Hand_Free(self, xHand, 0))
		t11 = qc::VR_HandGrabUtil_StartedHandGrabbing(G->self.ofs (), xHand);
		if (((t11 && on) || rehold) && qc::VR_Hand_Free(G->self.ofs (), xHand, 0.0f))
		{
			// self.vr_mag_pull = self.vr_mag_pull | bit;
			self.set (&qfields::vr_mag_pull, (float)((int)self->vr_mag_pull | (int)bit));
			// if(xHand == cVR_MainHand)
			if (xHand == G->TRUE_)
			{
				// self.vr_mag_pull_apart1 = apart;
				self.set (&qfields::vr_mag_pull_apart1, apart);
				// else
				// self.vr_mag_pull_apart0 = apart;
			}
			else
			{
				self.set (&qfields::vr_mag_pull_apart0, apart);
				// VR_Reload_SnapRate(xHand, gunHand, TRUE);
			}
			qc::VR_Reload_SnapRate(xHand, gunHand, G->TRUE_);
			// VR_Reload_Haptic(self, xHand, 0.04, 140, 0.4);
			qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0399999991f, 140.0f, 0.400000006f);
			// rehold ? " (still gripping it as it seated)" : ""));
			if (rehold != 0.0f)
			{
				ternary_77514 = QSTR(54779, " (still gripping it as it seated)");
			}
			else
			{
				ternary_77514 = QSTR(53425, "");
			}
			qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54778, "hand %g holds the magazine of the gun in hand %g%s"), xHand, gunHand, ternary_77514)));
		}
		// return;
		return;
	}
	// if(!VRIsHandEmpty(self, xHand))
	t11 = qc::VRIsHandEmpty(G->self.ofs (), xHand);
	if (!QI(t11))
	{
		// self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
		t11 = self->vr_mag_pull - (float)((int)self->vr_mag_pull & (int)bit);
		self.set (&qfields::vr_mag_pull, t11);
		// return;
		return;
	}
	// vector rel = VRGetEntHandVel(self, xHand) - VRGetEntHandVel(self, gunHand);
	v13 = (self->handvel * float(xHand != G->cVR_OffHand)) + (self->offhandvel * float(xHand == G->cVR_OffHand));
	rel = v13 - ((self->handvel * float(gunHand != G->cVR_OffHand)) + (self->offhandvel * float(gunHand == G->cVR_OffHand)));
	// vector out = VR_Reload_HasMagBox(self, gunHand)
	// ? normalize(-VR_Reload_MagBoxUp(self, gunHand))
	t13 = qc::VR_Reload_HasMagBox(G->self.ofs (), gunHand) != 0.0f;
	if (QI(t13))
	{
		v13 = qbi::normalize(glm::vec3(0.0f, 0.0f, 0.0f) - qc::VR_Reload_MagBoxUp(G->self.ofs (), gunHand));
		ternary_77521 = v13;
		// : normalize(VRGetEntHandPos(self, xHand) - VR_HAND_FIELD(self, gunHand, loadportpos, offloadportpos));
	}
	else
	{
		v19 = (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand));
		if (gunHand == G->TRUE_)
		{
			ternary_77524 = self->loadportpos;
		}
		else
		{
			ternary_77524 = self->offloadportpos;
		}
		ternary_77521 = qbi::normalize(v19 - ternary_77524);
	}
	out = ternary_77521;
	// float speed = rel * out;
	speed = qdot(rel, out);
	// float snap = VR_Reload_SnapRate(xHand, gunHand, FALSE);
	snap = qc::VR_Reload_SnapRate(xHand, gunHand, G->cVR_OffHand);
	// float further = apart - VR_HAND_FIELD(self, xHand, vr_mag_pull_apart1, vr_mag_pull_apart0);
	if (xHand == G->TRUE_)
	{
		ternary_77530 = self->vr_mag_pull_apart1;
	}
	else
	{
		ternary_77530 = self->vr_mag_pull_apart0;
	}
	further = apart - ternary_77530;
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
	t14 = qbi::cvar_hget(G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI(t14))
	{
		// speed, snap, further));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54780, "reload: holding the magazine: pulled at %.2f m/s, the wrist ..."), speed, snap, further));
	}
	// string why = "";
	why = QSTR(53425, "");
	// if(speed >= cvar_hget(cvarh_vr_reload_pull_speed))
	t14 = speed >= qbi::cvar_hget(G->cvarh_vr_reload_pull_speed);
	if (QI(t14))
	{
		// why = sprintf("pulled off at %.2f m/s", speed);
		why = QBUILTINI(qb::sprintf, QSTR(54781, "pulled off at %.2f m/s"), speed);
		// else if(snap >= cvar_hget(cvarh_vr_reload_pull_snap))
	}
	else
	{
		t14 = snap >= qbi::cvar_hget(G->cvarh_vr_reload_pull_snap);
		if (QI(t14))
		{
			// why = sprintf("snapped off at %.0f deg/s", snap);
			why = QBUILTINI(qb::sprintf, QSTR(54782, "snapped off at %.0f deg/s"), snap);
			// else if(further >= cvar_hget(cvarh_vr_reload_pull_apart))
		}
		else
		{
			t14 = further >= qbi::cvar_hget(G->cvarh_vr_reload_pull_apart);
			if (QI(t14))
			{
				// why = sprintf("the hands %.1f units further apart", further);
				why = QBUILTINI(qb::sprintf, QSTR(54783, "the hands %.1f units further apart"), further);
			}
			// if(why != "")
		}
	}
	if (QI(QCPP_SNE(why, QSTR(53425, ""))))
	{
		// self.vr_mag_pull = self.vr_mag_pull - (self.vr_mag_pull & bit);
		t14 = self->vr_mag_pull - (float)((int)self->vr_mag_pull & (int)bit);
		self.set (&qfields::vr_mag_pull, t14);
		// VR_Reload_Eject(self, gunHand, '0 0 0', xHand, why);
		qc::VR_Reload_Eject(G->self.ofs (), gunHand, glm::vec3(0.0f, 0.0f, 0.0f), xHand, why);
	}
	// };
}

// vr_reload.qc:2001
void VR_Reload_SsgSetToggled (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgSetToggled, 2);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// p.vr_ssg_toggled_main = time;
		Ent (p).set (&qfields::vr_ssg_toggled_main, G->time);
		// };
		return;
	}
	// p.vr_ssg_toggled = time;
	Ent (p).set (&qfields::vr_ssg_toggled, G->time);
	// };
}

// vr_reload.qc:2022
void VR_Reload_SsgBreak (int p, float xHand, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgBreak, 9);
	float f, spent, live, kept, ternary, i, side, ternary_77516, t7, t11, t12;
	int oself, r, ternary_77518;
	glm::vec3 at, ternary_77511, v15, v16;
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// float spent = VR_Reload_SsgSpentOf(f);
	spent = qc::VR_Reload_SsgSpentOf(f);
	// float live = VRGetEntWeaponClip(p, xHand);
	live = qc::VRGetEntWeaponClip(p, xHand);
	// float kept = vr_ssg_keep_live ? live : 0; // (VR_FlatReload_ProcOpen: kept in)
	if (G->vr_ssg_keep_live != 0.0f)
	{
		ternary = live;
	}
	else
	{
		ternary = 0.0f;
	}
	kept = ternary;
	// live = live - kept;
	live = live - kept;
	// VRSetEntWeaponFlags(p, xHand, (f - (f & QVR_WPNFLAG_SSG_SPENT)) | QVR_WPNFLAG_SSG_OPEN);
	qc::VRSetEntWeaponFlags(p, xHand, (float)((int)(f - (float)((int)f & (int)G->QVR_WPNFLAG_SSG_SPENT_)) | (int)G->FL_MONSTER_));
	// VRSetEntWeaponClip(p, xHand, kept);
	qc::VRSetEntWeaponClip(p, xHand, kept);
	// VR_Reload_AmmoChanged(p);
	qc::VR_Reload_AmmoChanged(p);
	// VR_Reload_SsgSetToggled(p, xHand);
	qc::VR_Reload_SsgSetToggled(p, xHand);
	// VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_ssg_open.wav", 1);
	qc::VR_Reload_Sound(p, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(54709, "vr/reload_ssg_open.wav"), 1.0f);
	// VR_Reload_Haptic(p, xHand, 0.08, 60, 0.9);
	qc::VR_Reload_Haptic(p, xHand, 0.0799999982f, 60.0f, 0.899999976f);
	// if(spent + live > 0)
	if ((spent + live) > 0.0f)
	{
		// VR_Reload_Sound(p, CHAN_AUTO, "vr/reload_ssg_eject.wav", 0.9);
		qc::VR_Reload_Sound(p, G->cVR_OffHand, QSTR(54710, "vr/reload_ssg_eject.wav"), 0.899999976f);
		// VR_Reload_Haptic(p, xHand, 0.05, 140, 0.6);
		qc::VR_Reload_Haptic(p, xHand, 0.0500000007f, 140.0f, 0.600000024f);
	}
	// if(spent > 0)
	if (spent > 0.0f)
	{
		// entity oself = self;
		oself = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// if(vr_ssg_eject_after_open)
		if (G->vr_ssg_eject_after_open != 0.0f)
		{
			// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, spent, max(0, cvar_hget(cvarh_vr_flat_ssg_eject_delay)),
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_ssg_eject_delay);
			F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
			// QVR_EJECT_AFTER_OPEN);
			QBUILTIN(qb::ejectcasings, xHand, G->cVR_OffHand, spent, F(OFS_RETURN), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else
			// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, spent, 0.08, 0);
		}
		else
		{
			QBUILTIN(qb::ejectcasings, xHand, G->cVR_OffHand, spent, 0.0799999982f, 0.0f);
			// self = oself;
		}
		G->self = Ent (oself);
	}
	// vector at = VR_HAND_FIELD(p, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary_77511 = E(p)->loadportpos;
	}
	else
	{
		ternary_77511 = E(p)->offloadportpos;
	}
	at = ternary_77511;
	// if(vlen(at - VRGetEntHandPos(p, xHand)) > 64)
	t7 = qbi::vlen(at - ((E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand)))) > 64.0f;
	if (QI(t7))
	{
		// at = VRGetEntHandPos(p, xHand); // (no port reported: a bot's, a test's)
		at = (E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand));
	}
	// makevectors(VRGetEntHandRot(p, xHand));
	QBUILTIN(qb::makevectors, (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand)));
	// for(float i = 0; i < live; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < live)) break;
		// float side = i ? -1 : 1;
		if (i != 0.0f)
		{
			ternary_77516 = -1.0f;
		}
		else
		{
			ternary_77516 = 1.0f;
		}
		side = ternary_77516;
		// entity r = VR_Reload_MakeRound(0, AID_SHELLS, 1, at + v_right * side * 1.2, VRGetEntHandRot(p, xHand));
		r = qc::VR_Reload_MakeRound(0.0f, G->TRUE_, 1.0f, at + ((G->v_right * side) * 1.20000005f), (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand)));
		// VR_Reload_MarkFresh(r, p); // (not back in by contact until it has left the breech)
		qc::VR_Reload_MarkFresh(r, p);
		// r.velocity = VRGetEntHandVel(p, xHand) * VRMetersToUnits() - v_forward * 70 + v_up * 90 + v_right * side * 25;
		v16 = (E(p)->handvel * float(xHand != G->cVR_OffHand)) + (E(p)->offhandvel * float(xHand == G->cVR_OffHand));
		v15 = (v16 * qc::VRMetersToUnits()) + qc::VR_Reload_CarrierVel(p); // (+ the motion he carries)
		v15 = v15 - (G->v_forward * 70.0f);
		v15 = v15 + (G->v_up * 90.0f);
		Ent (r).set (&qfields::velocity, v15 + ((G->v_right * side) * 25.0f));
		// r.avelocity = '0 1 0' * (crandom() * 400) + '1 0 0' * (crandom() * 300);
		t11 = qc::crandom() * 400.0f;
		v15 = glm::vec3(0.0f, 1.0f, 0.0f) * t11;
		t11 = qc::crandom() * 300.0f;
		v15 = v15 + (glm::vec3(1.0f, 0.0f, 0.0f) * t11);
		Ent (r).set (&qfields::avelocity, v15);
		// r.flags = r.flags - (r.flags & FL_ONGROUND);
		t11 = E(r)->flags - (float)((int)E(r)->flags & (int)G->FL_ONGROUND_);
		Ent (r).set (&qfields::flags, t11);
		// }
		i = i + 1.0f;
	}
	// VR_Anim_Event(p, "break_open", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event(p, QSTR(54784, "break_open"), xHand, xHow);
	// spent, live, (p.vr_ssg_fired && time - p.vr_ssg_fired < 5) ? sprintf(", %.2f s after its last shot",
	t11 = E(p)->vr_ssg_fired;
	t12 = t11 != 0.0f;
	if (QI(t12))
	{
		t12 = (G->time - E(p)->vr_ssg_fired) < 5.0f;
	}
	if (t11 && t12)
	{
		// time - p.vr_ssg_fired) : ""));
		t11 = QBUILTINF(qb::sprintf, QSTR(54786, ", %.2f s after its last shot"), G->time - E(p)->vr_ssg_fired);
		ternary_77518 = QI(t11);
	}
	else
	{
		ternary_77518 = QSTR(53425, "");
	}
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54785, "the super shotgun (hand %g) broken open by %s: %g spent and ..."), xHand, xHow, spent, live, ternary_77518)));
	// };
}

// vr_reload.qc:2078
void VR_Reload_SsgClose (int p, float xHand, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgClose, 13);
	float f, t10, t11;
	int heldRound;
	// float f = VRGetEntWeaponFlags(p, xHand);
	f = (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// VRSetEntWeaponFlags(p, xHand, f - (f & QVR_WPNFLAG_SSG_OPEN));
	qc::VRSetEntWeaponFlags(p, xHand, f - (float)((int)f & (int)G->FL_MONSTER_));
	// VR_Reload_SsgSetToggled(p, xHand);
	qc::VR_Reload_SsgSetToggled(p, xHand);
	// VR_Reload_Sound(p, VRGetGunChannel(xHand), "vr/reload_ssg_close.wav", 1);
	qc::VR_Reload_Sound(p, (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(54711, "vr/reload_ssg_close.wav"), 1.0f);
	// VR_Reload_Haptic(p, xHand, 0.1, 55, 1);
	qc::VR_Reload_Haptic(p, xHand, 0.100000001f, 55.0f, 1.0f);
	// entity heldRound = VR_Carry_Held(p, VRGetOtherHand(xHand));
	heldRound = qc::VR_Carry_Held(p, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	// if(VRIsHandEmpty(p, VRGetOtherHand(xHand)) || (heldRound != world && VR_Reload_IsRound(heldRound)))
	t10 = qc::VRIsHandEmpty(p, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	t11 = t10 != 0.0f;
	if (!QI(t11))
	{
		t11 = heldRound != G->world.ofs () && qc::VR_Reload_IsRound(heldRound);
	}
	if (t10 || t11)
	{
		// VR_Reload_Haptic(p, VRGetOtherHand(xHand), 0.06, 80, 0.6);
		qc::VR_Reload_Haptic(p, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand), 0.0599999987f, 80.0f, 0.600000024f);
	}
	// VR_Anim_Event(p, "close", xHand, xHow); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event(p, QSTR(54787, "close"), xHand, xHow);
	// xHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, xHand);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54788, "the super shotgun (hand %g) closed by %s: %g loaded"), xHand, xHow, F(OFS_RETURN))));
	// };
}

// vr_reload.qc:2109
float VR_Reload_SsgHit (float xGunHand, float xSide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgHit, 6);
	const Ent self = game::self ();
	float t4 = F(77579); // (read before written on a path: the VM's slot)
	float t5 = F(77592); // (read before written on a path: the VM's slot)
	float other, ternary, a, len, d, side, round, t, k, reach, speed, along, off, need, ternary_77561, most, ternary_77563, t2, t6, t11, t13, t15, t16;
	int held, ternary_77564, ternary_77565;
	glm::vec3 b, ternary_77506, m, ternary_77512, up, dir, p0, p1, q, ternary_77538, om, ternary_77544, rel, want, ternary_77554, v6, v13, v16, v19, v27;
	// float other = VRGetOtherHand(xGunHand);
	other = (G->cVR_OffHand * (xGunHand != G->cVR_OffHand)) + (xGunHand == G->cVR_OffHand);
	// if(VR_Hand_Kind(self, other) == VR_HOLD_SSGGRIP)
	if (other == G->cVR_OffHand)
	{
		ternary = self->vr_hold_kind_off;
	}
	else
	{
		ternary = self->vr_hold_kind_main;
	}
	if (ternary == G->FL_CLIENT_)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(time < self.vr_ssg_loaded + cvar_hget(cvarh_vr_reload_ssg_hit_after_load))
	t2 = self->vr_ssg_loaded;
	t2 = t2 + qbi::cvar_hget(G->cvarh_vr_reload_ssg_hit_after_load);
	if (G->time < t2)
	{
		// return FALSE; // (the hand that just loaded it, drawing back: as long as the slide-in, vr_reload_insert_time)
		return 0.0f;
	}
	// vector b = VR_HAND_FIELD(self, xGunHand, loadportpos, offloadportpos);
	if (xGunHand == G->TRUE_)
	{
		ternary_77506 = self->loadportpos;
	}
	else
	{
		ternary_77506 = self->offloadportpos;
	}
	b = ternary_77506;
	// vector m = VR_HAND_FIELD(self, xGunHand, muzzlepos, offmuzzlepos);
	if (xGunHand == G->TRUE_)
	{
		ternary_77512 = self->muzzlepos;
	}
	else
	{
		ternary_77512 = self->offmuzzlepos;
	}
	m = ternary_77512;
	// if(vlen(b - VRGetEntHandPos(self, xGunHand)) > 64 || vlen(m - b) < 1)
	if (qbi::vlen(b - ((self->handpos * float(xGunHand != G->cVR_OffHand)) + (self->offhandpos * float(xGunHand == G->cVR_OffHand)))) > 64.0f || qbi::vlen(m - b) < 1.0f)
	{
		// return FALSE; // (no port or muzzle reported: a bot's, a test's)
		return 0.0f;
	}
	// makevectors(VRGetEntHandRot(self, xGunHand));
	QBUILTIN(qb::makevectors, (self->handrot * float(xGunHand != G->cVR_OffHand)) + (self->offhandrot * float(xGunHand == G->cVR_OffHand)));
	// vector up = v_up;
	up = G->v_up;
	// vector dir = normalize(m - b);
	dir = qbi::normalize(m - b);
	// if(xSide > 0)
	if (xSide > 0.0f)
	{
		// float a = cvar_hget(cvarh_vr_reload_ssg_open_angle) / 57.2958;
		a = qbi::cvar_hget(G->cvarh_vr_reload_ssg_open_angle) / 57.2957993f;
		// dir = normalize(v_forward * cos(a) - v_up * sin(a));
		v6 = G->v_forward * qbi::cos(a);
		dir = qbi::normalize(v6 - (G->v_up * qbi::sin(a)));
	}
	// float len = vlen(m - b);
	len = qbi::vlen(m - b);
	// vector p0 = b + dir * (len * 0.6);
	p0 = b + (dir * (len * 0.600000024f));
	// vector p1 = b + dir * len;
	p1 = b + (dir * len);
	// float d = 100000;
	d = 100000.0f;
	// float side = 0; // (where the nearest was: above the barrels (> 0) or under them, by the gun's up)
	side = 0.0f;
	// entity held = VR_Carry_Held(self, other);
	held = qc::VR_Carry_Held(G->self.ofs (), other);
	// float round = held != world && VR_Reload_IsRound(held);
	round = held != G->world.ofs () && qc::VR_Reload_IsRound(held);
	// if(round && xSide > 0 &&
	t4 = round && (xSide > 0.0f);
	if (QI(t4))
	{
		// vlen(VR_Reload_RoundRef(held) - b) <= VR_Reload_PortRadius(WID_SUPER_SHOTGUN) + VR_Reload_MagRadius(held.vr_ammo_wid))
		F(OFS_RETURN) = qbi::vlen(qc::VR_Reload_RoundRef(held) - b);
		t5 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_Reload_PortRadius(5.0f);
		t6 = F(OFS_RETURN);
		t6 = t6 + qc::VR_Reload_MagRadius(E(held)->vr_ammo_wid);
		t5 = t5 <= t6;
	}
	if (t4 && t5)
	{
		// return FALSE; // (open, a shell or a pair in its chambers' reach: it loads, not a hit)
		return 0.0f;
	}
	// vector q = '0 0 0';
	q = glm::vec3(0.0f, 0.0f, 0.0f);
	// for(k = 0; k < 5; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 5.0f)) break;
		// if(k == 0)
		if (k == 0.0f)
		{
			// q = (held != world && !round) ? shapenearest(held, p0, p1) : VRGetEntHandPos(self, other); // (a round: the fist's)
			if ((held != G->world.ofs ()) && (!round))
			{
				v6 = QBUILTINV(qb::shapenearest, held, p0, p1);
				ternary_77538 = v6;
			}
			else
			{
				ternary_77538 = (self->handpos * float(other != G->cVR_OffHand)) + (self->offhandpos * float(other == G->cVR_OffHand));
			}
			q = ternary_77538;
			// else if(VRGetEntWeapon(self, other) != WID_FIST)
		}
		else
		{
			if (!(((self->weapon * (other != G->cVR_OffHand)) + (self->weapon2 * (other == G->cVR_OffHand))) != 0.0f)) break;
			// vector om = VR_HAND_FIELD(self, other, muzzlepos, offmuzzlepos);
			if (other == G->TRUE_)
			{
				ternary_77544 = self->muzzlepos;
			}
			else
			{
				ternary_77544 = self->offmuzzlepos;
			}
			om = ternary_77544;
			// q = VRGetEntHandPos(self, other) + (om - VRGetEntHandPos(self, other)) * (k / 4);
			v13 = (self->handpos * float(other != G->cVR_OffHand)) + (self->offhandpos * float(other == G->cVR_OffHand));
			v16 = om - ((self->handpos * float(other != G->cVR_OffHand)) + (self->offhandpos * float(other == G->cVR_OffHand)));
			q = v13 + (v16 * (k / 4.0f));
			// else
			// t = max(0, min(1, ((q - p0) * (p1 - p0)) / max(0.001, (p1 - p0) * (p1 - p0))));
		}
		t11 = qdot(q - p0, p1 - p0);
		t11 = t11 / qbi::max_(0.00100000005f, qdot(p1 - p0, p1 - p0));
		t = qbi::max_(0.0f, qbi::min_(1.0f, t11));
		// if(vlen(p0 + (p1 - p0) * t - q) < d)
		t11 = qbi::vlen((p0 + ((p1 - p0) * t)) - q) < d;
		if (QI(t11))
		{
			// d = vlen(p0 + (p1 - p0) * t - q);
			d = qbi::vlen((p0 + ((p1 - p0) * t)) - q);
			// side = (q - (VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand)) * (VRMetersToUnits() * 0.05) -
			v19 = (self->handvel * float(other != G->cVR_OffHand)) + (self->offhandvel * float(other == G->cVR_OffHand));
			v19 = v19 - ((self->handvel * float(xGunHand != G->cVR_OffHand)) + (self->offhandvel * float(xGunHand == G->cVR_OffHand)));
			t13 = qc::VRMetersToUnits() * 0.0500000007f;
			// (p0 + (p1 - p0) * t)) * up;
			side = qdot((q - (v19 * t13)) - (p0 + ((p1 - p0) * t)), up);
		}
		// }
		k = k + 1.0f;
	}
	// float reach = cvar_hget(cvarh_vr_reload_ssg_hit_reach);
	reach = qbi::cvar_hget(G->cvarh_vr_reload_ssg_hit_reach);
	// if(d > reach)
	if (d > reach)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector rel = VRGetEntHandVel(self, other) - VRGetEntHandVel(self, xGunHand);
	v27 = (self->handvel * float(other != G->cVR_OffHand)) + (self->offhandvel * float(other == G->cVR_OffHand));
	rel = v27 - ((self->handvel * float(xGunHand != G->cVR_OffHand)) + (self->offhandvel * float(xGunHand == G->cVR_OffHand)));
	// vector want = xSide < 0 ? -up : up;
	if (xSide < 0.0f)
	{
		ternary_77554 = glm::vec3(0.0f, 0.0f, 0.0f) - up;
	}
	else
	{
		ternary_77554 = up;
	}
	want = ternary_77554;
	// float speed = vlen(rel);
	speed = qbi::vlen(rel);
	// float along = rel * want;
	along = qdot(rel, want);
	// float off = atan2(vlen(rel - want * along), along) * 57.2958;
	off = QBUILTINF(qb::atan2, qbi::vlen(rel - (want * along)), along) * 57.2957993f;
	// float need = cvar_hget(xSide < 0 ? cvarh_vr_reload_ssg_hit_open_speed : cvarh_vr_reload_ssg_hit_close_speed);
	if (xSide < 0.0f)
	{
		ternary_77561 = G->cvarh_vr_reload_ssg_hit_open_speed;
	}
	else
	{
		ternary_77561 = G->cvarh_vr_reload_ssg_hit_close_speed;
	}
	need = qbi::cvar_hget(ternary_77561);
	// float most = cvar_hget(xSide < 0 ? cvarh_vr_reload_ssg_hit_open_angle : cvarh_vr_reload_ssg_hit_close_angle);
	if (xSide < 0.0f)
	{
		ternary_77563 = G->cvarh_vr_reload_ssg_hit_open_angle;
	}
	else
	{
		ternary_77563 = G->cvarh_vr_reload_ssg_hit_close_angle;
	}
	most = qbi::cvar_hget(ternary_77563);
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
	t15 = qbi::cvar_hget(G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI(t15))
	{
		// speed, off, xSide < 0 ? "down" : "up", d));
		if (xSide < 0.0f)
		{
			ternary_77564 = QSTR(54440, "down");
		}
		else
		{
			ternary_77564 = QSTR(54791, "up");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54790, "reload: a hit on the super shotgun's barrels at %.2f m/s, %...."), speed, off, ternary_77564, d));
	}
	// if(speed < need || off > most || side * xSide > 0)
	t16 = off > most;
	if (((speed < need) || t16) || (side * xSide) > 0.0f)
	{
		// return FALSE; // (too slow, from the side, or from the other side: going away)
		return 0.0f;
	}
	// vr_ssg_hitdesc = sprintf("a hit from %s at %.2f m/s (%.0f deg off)", xSide < 0 ? "above" : "below", speed, off);
	if (xSide < 0.0f)
	{
		ternary_77565 = QSTR(54793, "above");
	}
	else
	{
		ternary_77565 = QSTR(54794, "below");
	}
	G->vr_ssg_hitdesc = game::Str (QBUILTINI(qb::sprintf, QSTR(54792, "a hit from %s at %.2f m/s (%.0f deg off)"), ternary_77565, speed, off));
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:2206
void VR_Reload_SsgFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgFrame, 2);
	const Ent self = game::self ();
	float t14 = F(77532); // (read before written on a path: the VM's slot)
	float t15 = F(77533); // (read before written on a path: the VM's slot)
	float bit, ternary, other, holding, flick, pry, sec, ternary_77507, flickEdge, pryEdge, secEdge, ternary_77511, ternary_77512, ternary_77513, f, toggled, ternary_77516, flicks, t2, t8, t9, t11, t19, t20;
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
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float holding = VRIsHandEmpty(self, other) && VR_HandGrabUtil_IsHandGrabbing(self, other);
	t2 = qc::VRIsHandEmpty(G->self.ofs (), other);
	if (t2 != 0.0f)
	{
		t14 = (!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (other == G->cVR_OffHand);
		t15 = ((!(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_))) * (other != G->cVR_OffHand)) + t14;
	}
	holding = t2 && t15;
	// float flick = VR_HandGrabUtil_IsHandReloadFlicking(self, xHand);
	t11 = !(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	flick = ((!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))) * (xHand != G->cVR_OffHand)) + (t11 * (xHand == G->cVR_OffHand));
	// float pry = holding && VR_HandGrabUtil_IsHandReloadFlicking(self, other);
	if (holding != 0.0f)
	{
		t11 = !(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		t14 = ((!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))) * (other != G->cVR_OffHand)) + (t11 * (other == G->cVR_OffHand));
	}
	pry = holding && t14;
	// float sec = VRHasBit(self.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_SECONDARY : QVR_VRBITS0_OFFHAND_SECONDARY);
	if (xHand == G->TRUE_)
	{
		ternary_77507 = G->QVR_VRBITS0_MAINHAND_SECONDARY_;
	}
	else
	{
		ternary_77507 = G->QVR_VRBITS0_OFFHAND_SECONDARY_;
	}
	sec = !(!(float)((int)self->vrbits0 & (int)ternary_77507));
	// float flickEdge = flick && !(self.vr_ssg_flick & bit);
	t2 = flick != 0.0f;
	if (QI(t2))
	{
		t2 = !(float)((int)self->vr_ssg_flick & (int)bit);
	}
	flickEdge = flick && t2;
	// float pryEdge = pry && !(self.vr_ssg_pry & bit);
	t2 = pry != 0.0f;
	if (QI(t2))
	{
		t2 = !(float)((int)self->vr_ssg_pry & (int)bit);
	}
	pryEdge = pry && t2;
	// float secEdge = sec && !(self.vr_ssg_sec & bit);
	t2 = sec != 0.0f;
	if (QI(t2))
	{
		t2 = !(float)((int)self->vr_ssg_sec & (int)bit);
	}
	secEdge = sec && t2;
	// self.vr_ssg_flick = (self.vr_ssg_flick - (self.vr_ssg_flick & bit)) | (flick ? bit : 0);
	t2 = self->vr_ssg_flick - (float)((int)self->vr_ssg_flick & (int)bit);
	if (flick != 0.0f)
	{
		ternary_77511 = bit;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	self.set (&qfields::vr_ssg_flick, (float)((int)t2 | (int)ternary_77511));
	// self.vr_ssg_pry = (self.vr_ssg_pry - (self.vr_ssg_pry & bit)) | (pry ? bit : 0);
	t2 = self->vr_ssg_pry - (float)((int)self->vr_ssg_pry & (int)bit);
	if (pry != 0.0f)
	{
		ternary_77512 = bit;
	}
	else
	{
		ternary_77512 = 0.0f;
	}
	self.set (&qfields::vr_ssg_pry, (float)((int)t2 | (int)ternary_77512));
	// self.vr_ssg_sec = (self.vr_ssg_sec - (self.vr_ssg_sec & bit)) | (sec ? bit : 0);
	t2 = self->vr_ssg_sec - (float)((int)self->vr_ssg_sec & (int)bit);
	if (sec != 0.0f)
	{
		ternary_77513 = bit;
	}
	else
	{
		ternary_77513 = 0.0f;
	}
	self.set (&qfields::vr_ssg_sec, (float)((int)t2 | (int)ternary_77513));
	// float f = VRGetEntWeaponFlags(self, xHand);
	t9 = self->weaponflags2 * (xHand == G->cVR_OffHand);
	f = (self->weaponflags * (xHand != G->cVR_OffHand)) + t9;
	// if(!VR_Reload_SsgBreaks(self, xHand) || self.health <= 0 || !self.ishuman || (f & QVR_WPNFLAG_FOREGRIP_CARRIED))
	t8 = !qc::VR_Reload_SsgBreaks(G->self.ofs (), xHand);
	if (!QI(t8))
	{
		t9 = self->health <= 0.0f;
	}
	t8 = (t8 || t9) || !self->ishuman;
	if (t8 || (float)((int)f & (int)G->VR_ATT_DAGGER_))
	{
		// VR_Hand_Unbusy(self, other, VR_HOLD_SSGGRIP, "ssg");
		qc::VR_Hand_Unbusy(G->self.ofs (), other, G->FL_CLIENT_, QSTR(54795, "ssg"));
		// return;
		return;
	}
	// if(holding && VRGet2HAiming(self))
	if (holding != 0.0f)
	{
		t11 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
	}
	if (holding && t11)
	{
		// VR_Hand_Busy(self, other, VR_HOLD_SSGGRIP, world, "ssg");
		qc::VR_Hand_Busy(G->self.ofs (), other, G->FL_CLIENT_, G->world.ofs (), QSTR(54795, "ssg"));
		// else if(!holding)
	}
	else if (!QI(holding))
	{
		// VR_Hand_Unbusy(self, other, VR_HOLD_SSGGRIP, "ssg");
		qc::VR_Hand_Unbusy(G->self.ofs (), other, G->FL_CLIENT_, QSTR(54795, "ssg"));
	}
	// float toggled = VR_HAND_FIELD(self, xHand, vr_ssg_toggled_main, vr_ssg_toggled);
	if (xHand == G->TRUE_)
	{
		ternary_77516 = self->vr_ssg_toggled_main;
	}
	else
	{
		ternary_77516 = self->vr_ssg_toggled;
	}
	toggled = ternary_77516;
	// if(time < toggled + 0.35)
	if (G->time < (toggled + 0.349999994f))
	{
		// return;
		return;
	}
	// float flicks = VRIsWeaponReloadFlickingEnabledFor(self, xHand);
	flicks = qc::VRIsWeaponReloadFlickingEnabledFor(G->self.ofs (), xHand);
	// if(!(f & QVR_WPNFLAG_SSG_OPEN))
	if (!QI((float)((int)f & (int)G->FL_MONSTER_)))
	{
		// if(VRGetWeaponFrame(xHand) != 0)
		if (((self->weaponframe * (xHand != G->cVR_OffHand)) + (self->weaponframe2 * (xHand == G->cVR_OffHand))) != 0.0f)
		{
			// if(flickEdge || pryEdge || secEdge)
			if ((flickEdge || pryEdge) || secEdge)
			{
				// VRGetWeaponFrame(xHand)));
				qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54796, "the super shotgun (hand %g) is still firing (frame %g): not ..."), xHand, (self->weaponframe * (xHand != G->cVR_OffHand)) + (self->weaponframe2 * (xHand == G->cVR_OffHand)))));
			}
			// return;
			return;
		}
		// if(flickEdge && flicks && cvar_hget(cvarh_vr_reload_ssg_open_flick))
		if ((flickEdge && flicks) && qbi::cvar_hget(G->cvarh_vr_reload_ssg_open_flick))
		{
			// VR_Reload_SsgBreak(self, xHand, "a flick");
			qc::VR_Reload_SsgBreak(G->self.ofs (), xHand, QSTR(54797, "a flick"));
			// return;
			return;
		}
		// else if(pryEdge && cvar_hget(cvarh_vr_reload_ssg_pry))
		if (pryEdge != 0.0f)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_ssg_pry);
		}
		if (pryEdge && F(OFS_RETURN))
		{
			// VR_Reload_SsgBreak(self, xHand, "the pry");
			qc::VR_Reload_SsgBreak(G->self.ofs (), xHand, QSTR(54798, "the pry"));
			// return;
			return;
		}
		// else if(secEdge && cvar_hget(cvarh_vr_reload_ssg_open_button))
		if (secEdge != 0.0f)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_ssg_open_button);
		}
		if (secEdge && F(OFS_RETURN))
		{
			// VR_Reload_SsgBreak(self, xHand, "the button");
			qc::VR_Reload_SsgBreak(G->self.ofs (), xHand, QSTR(54755, "the button"));
			// return;
			return;
		}
		// else if(cvar_hget(cvarh_vr_reload_ssg_open_hit) && VR_Reload_SsgHit(xHand, -1))
		t19 = qbi::cvar_hget(G->cvarh_vr_reload_ssg_open_hit);
		if (t19 != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_Reload_SsgHit(xHand, -1.0f);
		}
		if (t19 && F(OFS_RETURN))
		{
			// VR_Reload_SsgBreak(self, xHand, vr_ssg_hitdesc);
			qc::VR_Reload_SsgBreak(G->self.ofs (), xHand, G->vr_ssg_hitdesc.id ());
		}
		// return;
		return;
	}
	// if(flickEdge && flicks && cvar_hget(cvarh_vr_reload_ssg_close_flick))
	if ((flickEdge && flicks) && qbi::cvar_hget(G->cvarh_vr_reload_ssg_close_flick))
	{
		// VR_Reload_SsgClose(self, xHand, "a flick");
		qc::VR_Reload_SsgClose(G->self.ofs (), xHand, QSTR(54797, "a flick"));
		// };
		return;
	}
	// else if(pryEdge && cvar_hget(cvarh_vr_reload_ssg_close_pry))
	if (pryEdge != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_ssg_close_pry);
	}
	if (pryEdge && F(OFS_RETURN))
	{
		// VR_Reload_SsgClose(self, xHand, "the barrels lifted");
		qc::VR_Reload_SsgClose(G->self.ofs (), xHand, QSTR(54799, "the barrels lifted"));
		// };
		return;
	}
	// else if(secEdge && cvar_hget(cvarh_vr_reload_ssg_close_button))
	if (secEdge != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_ssg_close_button);
	}
	if (secEdge && F(OFS_RETURN))
	{
		// VR_Reload_SsgClose(self, xHand, "the button");
		qc::VR_Reload_SsgClose(G->self.ofs (), xHand, QSTR(54755, "the button"));
		// };
		return;
	}
	// else if(cvar_hget(cvarh_vr_reload_ssg_close_hit) && VR_Reload_SsgHit(xHand, 1))
	t19 = qbi::cvar_hget(G->cvarh_vr_reload_ssg_close_hit);
	if (t19 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Reload_SsgHit(xHand, 1.0f);
	}
	if (t19 && F(OFS_RETURN))
	{
		// VR_Reload_SsgClose(self, xHand, vr_ssg_hitdesc);
		qc::VR_Reload_SsgClose(G->self.ofs (), xHand, G->vr_ssg_hitdesc.id ());
		// };
		return;
	}
	// else if(cvar_hget(cvarh_vr_reload_ssg_close_auto) && VRGetEntWeaponClip(self, xHand) >= 2 &&
	t19 = qbi::cvar_hget(G->cvarh_vr_reload_ssg_close_auto);
	t20 = t19 != 0.0f;
	if (QI(t20))
	{
		t20 = qc::VRGetEntWeaponClip(G->self.ofs (), xHand) >= 2.0f;
	}
	t19 = t19 && t20;
	if (QI(t19))
	{
		// time >= toggled + 0.3)
		t20 = G->time >= (toggled + 0.300000012f);
	}
	if (t19 && t20)
	{
		// VR_Reload_SsgClose(self, xHand, "itself (both loaded)");
		qc::VR_Reload_SsgClose(G->self.ofs (), xHand, QSTR(54800, "itself (both loaded)"));
	}
	// };
}

// vr_reload.qc:2306
float VR_Reload_GrabCandidate (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_GrabCandidate, 2);
	const Ent self = game::self ();
	float t1 = F(80152); // (read before written on a path: the VM's slot)
	float bit, ternary, aid, ternary_77503, t0;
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
	// if(!VR_Reload_AtPouch(self, xHand) || self.health <= 0 || !self.ishuman || (!deathmatch && time < self.vr_readytime))
	t0 = !qc::VR_Reload_AtPouch(G->self.ofs (), xHand);
	if (!QI(t0))
	{
		t1 = self->health <= 0.0f;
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
	// float aid = VR_Reload_Immersive() ? VR_Reload_PouchKind(xHand) : -1;
	t0 = qc::VR_Reload_Immersive() != 0.0f;
	if (QI(t0))
	{
		t0 = qc::VR_Reload_PouchKind(xHand);
		ternary_77503 = t0;
	}
	else
	{
		ternary_77503 = -1.0f;
	}
	aid = ternary_77503;
	// return VR_HandGrenade_PouchHandEmpty(self, xHand) && aid >= 0 && VR_HandGrabUtil_StartedHandGrabbing(self, xHand) &&
	t0 = qc::VR_HandGrenade_PouchHandEmpty(G->self.ofs (), xHand);
	t1 = aid >= 0.0f;
	t0 = (t0 && t1) && qc::VR_HandGrabUtil_StartedHandGrabbing(G->self.ofs (), xHand);
	if (QI(t0))
	{
		// !(self.vr_reload_tried & bit);
		t1 = !(float)((int)self->vr_reload_tried & (int)bit);
	}
	return t0 && t1;
}

// vr_reload.qc:2327
void VR_Reload_SsgFrameWhere (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgFrameWhere, 3);
	const Ent self = game::self ();
	float t1 = F(80152); // (read before written on a path: the VM's slot)
	float off, open, ternary_77521, t0;
	int prop;
	glm::vec3 pos, ternary, axis, ternary_77511, face, ternary_77517;
	// entity prop = VR_PropFire_Held(self, xHand);
	prop = qc::VR_PropFire_Held(G->self.ofs (), xHand);
	// if(prop == world)
	if (prop == G->world.ofs ())
	{
		// VR_Reload_SsgFrame(xHand);
		qc::VR_Reload_SsgFrame(xHand);
		// return;
		return;
	}
	// float off = xHand == cVR_OffHand;
	off = xHand == G->cVR_OffHand;
	// vector pos = off ? self.offloadportpos : self.loadportpos;
	if (off != 0.0f)
	{
		ternary = self->offloadportpos;
	}
	else
	{
		ternary = self->loadportpos;
	}
	pos = ternary;
	// vector axis = off ? self.offloadportaxis : self.loadportaxis;
	if (off != 0.0f)
	{
		ternary_77511 = self->offloadportaxis;
	}
	else
	{
		ternary_77511 = self->loadportaxis;
	}
	axis = ternary_77511;
	// vector face = off ? self.offloadportface : self.loadportface;
	if (off != 0.0f)
	{
		ternary_77517 = self->offloadportface;
	}
	else
	{
		ternary_77517 = self->loadportface;
	}
	face = ternary_77517;
	// float open = prop.weapon == WID_SUPER_SHOTGUN && (prop.weaponflags & QVR_WPNFLAG_SSG_OPEN);
	t0 = E(prop)->weapon == 5.0f;
	if (QI(t0))
	{
		t1 = (float)((int)E(prop)->weaponflags & (int)G->FL_MONSTER_);
	}
	open = t0 && t1;
	// VR_PropFire_Begin(prop, xHand);
	qc::VR_PropFire_Begin(prop, xHand);
	// if(loadportof(prop, open ? cvar_hget(cvarh_vr_reload_ssg_open_angle) : 0))
	if (open != 0.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_reload_ssg_open_angle);
		ternary_77521 = t0;
	}
	else
	{
		ternary_77521 = 0.0f;
	}
	t0 = QBUILTINF(qb::loadportof, prop, ternary_77521) != 0.0f;
	if (QI(t0))
	{
		// if(off)
		if (off != 0.0f)
		{
			// self.offloadportpos = prop.loadportpos;
			self.set (&qfields::offloadportpos, E(prop)->loadportpos);
			// self.offloadportaxis = prop.loadportaxis;
			self.set (&qfields::offloadportaxis, E(prop)->loadportaxis);
			// self.offloadportface = prop.loadportface;
			self.set (&qfields::offloadportface, E(prop)->loadportface);
			// else
			// self.loadportpos = prop.loadportpos;
		}
		else
		{
			self.set (&qfields::loadportpos, E(prop)->loadportpos);
			// self.loadportaxis = prop.loadportaxis;
			self.set (&qfields::loadportaxis, E(prop)->loadportaxis);
			// self.loadportface = prop.loadportface;
			self.set (&qfields::loadportface, E(prop)->loadportface);
			// VR_Reload_SsgFrame(xHand);
		}
	}
	qc::VR_Reload_SsgFrame(xHand);
	// if(off)
	if (off != 0.0f)
	{
		// self.offloadportpos = pos;
		self.set (&qfields::offloadportpos, pos);
		// self.offloadportaxis = axis;
		self.set (&qfields::offloadportaxis, axis);
		// self.offloadportface = face;
		self.set (&qfields::offloadportface, face);
		// else
		// self.loadportpos = pos;
	}
	else
	{
		self.set (&qfields::loadportpos, pos);
		// self.loadportaxis = axis;
		self.set (&qfields::loadportaxis, axis);
		// self.loadportface = face;
		self.set (&qfields::loadportface, face);
		// VR_PropFire_End(prop, xHand);
	}
	qc::VR_PropFire_End(prop, xHand);
	// };
}

// vr_reload.qc:2372
void VR_Reload_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_HandFrame, 2);
	const Ent self = game::self ();
	float bit, ternary, at, was, emptyHand, aid, ternary_77506, t0, t1, t2;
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
	// float at = VR_Reload_AtPouch(self, xHand) && self.health > 0;
	t0 = qc::VR_Reload_AtPouch(G->self.ofs (), xHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = self->health > 0.0f;
	}
	at = t0 && t1;
	// float was = (self.vr_reload_at & bit) != 0;
	was = (float)((int)self->vr_reload_at & (int)bit) != 0.0f;
	// self.vr_reload_at = self.vr_reload_at - (self.vr_reload_at & bit);
	t0 = self->vr_reload_at - (float)((int)self->vr_reload_at & (int)bit);
	self.set (&qfields::vr_reload_at, t0);
	// if(at)
	if (at != 0.0f)
	{
		// self.vr_reload_at = self.vr_reload_at | bit;
		self.set (&qfields::vr_reload_at, (float)((int)self->vr_reload_at | (int)bit));
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	t1 = (float)((int)self->vrbits0 & (int)G->FL_CLIENT_);
	t2 = !t1;
	if (!QI(((!t2) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// self.vr_reload_tried = self.vr_reload_tried - (self.vr_reload_tried & bit);
		t0 = self->vr_reload_tried - (float)((int)self->vr_reload_tried & (int)bit);
		t1 = QF(QCPP_ADDRESS(G->self, fld::vr_reload_tried, 132122));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// VR_Reload_MagFrame(xHand);
	qc::VR_Reload_MagFrame(xHand);
	// VR_Reload_SsgFrameWhere(xHand); // (a stuck gun the hand is on: where it is)
	qc::VR_Reload_SsgFrameWhere(xHand);
	// VR_Reload_LooseFrame(xHand);
	qc::VR_Reload_LooseFrame(xHand);
	// VR_Reload_PouchFrame(xHand);
	qc::VR_Reload_PouchFrame(xHand);
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// VR_Reload_PouchCatchFrame(); // (one pass a frame)
		qc::VR_Reload_PouchCatchFrame();
	}
	// if(!at || !self.ishuman || (!deathmatch && time < self.vr_readytime))
	t0 = !at;
	if (!QI(t0))
	{
		t1 = !self->ishuman;
	}
	if ((t0 || t1) || (!G->deathmatch && G->time < self->vr_readytime))
	{
		// return;
		return;
	}
	// float emptyHand = VR_HandGrenade_PouchHandEmpty(self, xHand);
	emptyHand = qc::VR_HandGrenade_PouchHandEmpty(G->self.ofs (), xHand);
	// float aid = VR_Reload_Immersive() ? VR_Reload_PouchKind(xHand) : -1;
	t0 = qc::VR_Reload_Immersive() != 0.0f;
	if (QI(t0))
	{
		t0 = qc::VR_Reload_PouchKind(xHand);
		ternary_77506 = t0;
	}
	else
	{
		ternary_77506 = -1.0f;
	}
	aid = ternary_77506;
	// if(!was)
	if (!QI(was))
	{
		// entity held = VR_Carry_Held(self, xHand);
		held = qc::VR_Carry_Held(G->self.ofs (), xHand);
		// if(emptyHand && aid >= 0 && VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid) >= 1)
		if ((emptyHand && (aid >= 0.0f)) && qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid) >= 1.0f)
		{
			// VR_Reload_Haptic(self, xHand, 0.04, 160, 0.35); // (as a holster with a gun in it)
			qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0399999991f, 160.0f, 0.349999994f);
			// else if(held != world && VR_Reload_IsRound(held))
		}
		else
		{
			if (held != G->world.ofs () && qc::VR_Reload_IsRound(held))
			{
				// VR_Reload_Haptic(self, xHand, 0.04, 160, 0.35); // (to put it back)
				qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0399999991f, 160.0f, 0.349999994f);
			}
			// if(VR_Grab_Answers(xHand, VR_GRAB_AMMO_POUCH))
		}
	}
	t0 = qc::VR_Grab_Answers(xHand, G->VR_GRAB_AMMO_POUCH_) != 0.0f;
	if (QI(t0))
	{
		// self.vr_reload_tried = self.vr_reload_tried | bit;
		self.set (&qfields::vr_reload_tried, (float)((int)self->vr_reload_tried | (int)bit));
		// VR_Reload_Take(xHand);
		qc::VR_Reload_Take(xHand);
	}
	// };
}

// vr_reload.qc:2426
glm::vec3 VR_Reload_RoundRef (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundRef, 3);
	float ternary, t2, t3;
	glm::vec3 lo, v0, v1;
	// if(r.vr_ammo_wid)
	if (E(r)->vr_ammo_wid != 0.0f)
	{
		// return VR_Reload_MagRef(r);
		return qc::VR_Reload_MagRef(r);
	}
	// if(r.vr_ammo_front && r.vr_ammo_front != WID_PROXIMITY_GUN)
	t2 = E(r)->vr_ammo_front;
	t3 = t2 != 0.0f;
	if (QI(t3))
	{
		t3 = E(r)->vr_ammo_front != 9.0f;
	}
	if (t2 && t3)
	{
		// vector lo = drawnbounds(r, 0); // (as drawn: a grenade at vr_grenade_scale)
		lo = QBUILTINV(qb::drawnbounds, r, 0.0f);
		// return r.origin + VR_Reload_RoundAxis(r) * (r.model == VR_RELOAD_MULTI ? lo_z : lo_x);
		v0 = E(r)->origin;
		QSETV(OFS_RETURN, qc::VR_Reload_RoundAxis(r));
		v1 = QV(OFS_RETURN);
		if (QCPP_SEQ(E(r)->model, G->VR_RELOAD_MULTI_))
		{
			ternary = lo.z;
		}
		else
		{
			ternary = lo.x;
		}
		return v0 + (v1 * ternary);
	}
	// return r.origin;
	return E(r)->origin;
}

// vr_reload.qc:2442
float VR_Reload_FrontFits (float xGunHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_FrontFits, 10);
	const Ent self = game::self ();
	float w, ternary, t4, t5;
	// float w = VRGetEntWeapon(self, xGunHand);
	w = (self->weapon * (xGunHand != G->cVR_OffHand)) + (self->weapon2 * (xGunHand == G->cVR_OffHand));
	// return r.vr_ammo_front == (VR_Reload_IsFront(w) ? w : 0);
	t4 = E(r)->vr_ammo_front;
	t5 = qc::VR_Reload_IsFront(w) != 0.0f;
	if (QI(t5))
	{
		ternary = w;
	}
	else
	{
		ternary = 0.0f;
	}
	return t4 == ternary;
}

// vr_reload.qc:2451
float VR_Reload_FrontLiesWithin (float xGunHand, int r, float xLoose)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_FrontLiesWithin, 3);
	const Ent self = game::self ();
	float most, t0;
	glm::vec3 way, ternary, v0;
	// if(!r.vr_ammo_front || r.vr_ammo_front == WID_PROXIMITY_GUN)
	if (!E(r)->vr_ammo_front || E(r)->vr_ammo_front == 9.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vector way = VR_HAND_FIELD(self, xGunHand, loadportaxis, offloadportaxis);
	if (xGunHand == G->TRUE_)
	{
		ternary = self->loadportaxis;
	}
	else
	{
		ternary = self->offloadportaxis;
	}
	way = ternary;
	// if(way == '0 0 0')
	if (qveq(way, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return FALSE; // (no axis from the engine: a bot's)
		return 0.0f;
	}
	// float most = cvar_hget(cvarh_vr_reload_front_angle);
	most = qbi::cvar_hget(G->cvarh_vr_reload_front_angle);
	// if(xLoose)
	if (xLoose != 0.0f)
	{
		// most = max(most, cvar_hget(cvarh_vr_reload_contact_angle));
		most = qbi::max_(most, qbi::cvar_hget(G->cvarh_vr_reload_contact_angle));
	}
	// most = max(0, min(89, most));
	F(OFS_RETURN) = qbi::min_(89.0f, most);
	most = qbi::max_(0.0f, F(OFS_RETURN));
	// return VR_Reload_RoundAxis(r) * normalize(way) >= cos(most * 0.0174533);
	QSETV(OFS_RETURN, qc::VR_Reload_RoundAxis(r));
	v0 = QV(OFS_RETURN);
	t0 = qdot(v0, qbi::normalize(way));
	t0 = t0 >= qbi::cos(most * 0.0174532998f);
	return t0;
}

// vr_reload.qc:2471
float VR_Reload_FrontLies (float xGunHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_FrontLies, 4);
	// return VR_Reload_FrontLiesWithin(xGunHand, r, FALSE);
	return qc::VR_Reload_FrontLiesWithin(xGunHand, r, G->cVR_OffHand);
}

// vr_reload.qc:2482
float VR_Reload_LoadInto (float xGunHand, int r, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LoadInto, 9);
	const Ent self = game::self ();
	float gunHand, xHand, w, clip, size, room, ternary, ternary_77509, n, t10, t11, t16;
	int ternary_77511;
	// if(VRGetEntWeapon(self, xGunHand) == WID_REVOLVER)
	if (((self->weapon * (xGunHand != G->cVR_OffHand)) + (self->weapon2 * (xGunHand == G->cVR_OffHand))) == 31.0f)
	{
		// return VR_Revolver_LoadInto(xGunHand, r, xHeld);
		return qc::VR_Revolver_LoadInto(xGunHand, r, xHeld);
	}
	// float gunHand = xGunHand;
	gunHand = xGunHand;
	// float xHand = VRGetOtherHand(gunHand);
	xHand = (G->cVR_OffHand * (gunHand != G->cVR_OffHand)) + (gunHand == G->cVR_OffHand);
	// float w = VRGetEntWeapon(self, gunHand);
	w = (self->weapon * (gunHand != G->cVR_OffHand)) + (self->weapon2 * (gunHand == G->cVR_OffHand));
	// float clip = VRGetEntWeaponClip(self, gunHand);
	clip = qc::VRGetEntWeaponClip(G->self.ofs (), gunHand);
	// float size = VR_ClipSizeIn(self, gunHand); // (AD support: the Widowmaker's tube)
	size = qc::VR_ClipSizeIn(G->self.ofs (), gunHand);
	// float room = size - clip;
	room = size - clip;
	// if(VR_Reload_SsgBreaks(self, gunHand) && !VR_Reload_SsgIsOpen(self, gunHand))
	t10 = qc::VR_Reload_SsgBreaks(G->self.ofs (), gunHand);
	t11 = t10 != 0.0f;
	if (QI(t11))
	{
		t11 = !qc::VR_Reload_SsgIsOpen(G->self.ofs (), gunHand);
	}
	if (t10 && t11)
	{
		// if(!r.vr_ammo_full)
		if (!QI(E(r)->vr_ammo_full))
		{
			// r.vr_ammo_full = TRUE;
			Ent (r).set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHeld ? xHand : gunHand, 0.06, 40, 0.6);
			if (xHeld != 0.0f)
			{
				ternary = xHand;
			}
			else
			{
				ternary = gunHand;
			}
			qc::VR_Reload_Haptic(G->self.ofs (), ternary, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound(G->self.ofs (), (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)), QSTR(54707, "vr/reload_blocked.wav"), 1.0f);
			// VR_Reload_Log("the super shotgun is shut: break it open first");
			qc::VR_Reload_Log(QSTR(54801, "the super shotgun is shut: break it open first"));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(room <= 0)
	if (room <= 0.0f)
	{
		// if(!r.vr_ammo_full)
		if (!QI(E(r)->vr_ammo_full))
		{
			// r.vr_ammo_full = TRUE;
			Ent (r).set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHeld ? xHand : gunHand, 0.06, 40, 0.6);
			if (xHeld != 0.0f)
			{
				ternary_77509 = xHand;
			}
			else
			{
				ternary_77509 = gunHand;
			}
			qc::VR_Reload_Haptic(G->self.ofs (), ternary_77509, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound(G->self.ofs (), (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)), QSTR(54707, "vr/reload_blocked.wav"), 1.0f);
			// VR_Reload_Log("the gun is full: the gate won't open");
			qc::VR_Reload_Log(QSTR(54802, "the gun is full: the gate won't open"));
		}
		// return FALSE;
		return 0.0f;
	}
	// VR_Reload_TakeKind(gunHand, r.vr_ammo_aid); // (ammomags: a multi-rocket into an empty launcher: it fires them now)
	qc::VR_Reload_TakeKind(gunHand, E(r)->vr_ammo_aid);
	// float n = min(r.vr_ammo_count, room);
	n = qbi::min_(E(r)->vr_ammo_count, room);
	// VRSetEntWeaponClip(self, gunHand, clip + n);
	qc::VRSetEntWeaponClip(G->self.ofs (), gunHand, clip + n);
	// r.vr_ammo_count = r.vr_ammo_count - n;
	Ent (r).set (&qfields::vr_ammo_count, E(r)->vr_ammo_count - n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// VR_Reload_ShellsIn(self, VRGetGunChannel(gunHand), n);
	qc::VR_Reload_ShellsIn(G->self.ofs (), (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)), n);
	// if(w == WID_SUPER_SHOTGUN)
	if (w == 5.0f)
	{
		// self.vr_ssg_loaded = time;
		self.set (&qfields::vr_ssg_loaded, G->time);
	}
	// if(xHeld)
	if (xHeld != 0.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.05, 160, 0.8); // the shell pushed home
		qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0500000007f, 160.0f, 0.800000012f);
	}
	// VR_Reload_Haptic(self, gunHand, 0.08, 70, 0.7);  // the gun taking it
	qc::VR_Reload_Haptic(G->self.ofs (), gunHand, 0.0799999982f, 70.0f, 0.699999988f);
	// VR_Anim_Event(self, "rounds_in", gunHand, ftos(n)); // (the animation recorder's: vr_animrec.cpp)
	QBUILTIN(qb::ftos, n);
	qc::VR_Anim_Event(G->self.ofs (), QSTR(54803, "rounds_in"), gunHand, QI(F(OFS_RETURN)));
	// xHeld ? "" : ", a loose round by contact", clip + n, size,
	if (xHeld != 0.0f)
	{
		ternary_77511 = QSTR(53425, "");
	}
	else
	{
		ternary_77511 = QSTR(54805, ", a loose round by contact");
	}
	t16 = clip + n;
	// VR_AmmoUtil_GetAmmoCountByAmmoId(self, r.vr_ammo_aid)));
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), E(r)->vr_ammo_aid);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54804, "%g into the gun (hand %g%s): its magazine %g of %g, %g in th..."), n, gunHand, ternary_77511, t16, size, F(OFS_RETURN))));
	// if(clip + n >= size)
	if ((clip + n) >= size)
	{
		// VR_Reload_Sound(self, CHAN_AUTO, "vr/reload_full.wav", 1);
		qc::VR_Reload_Sound(G->self.ofs (), G->cVR_OffHand, QSTR(54708, "vr/reload_full.wav"), 1.0f);
		// VR_Reload_Haptic(self, gunHand, 0.14, 50, 0.9);
		qc::VR_Reload_Haptic(G->self.ofs (), gunHand, 0.140000001f, 50.0f, 0.899999976f);
		// VR_Reload_Log("the gun is full now");
		qc::VR_Reload_Log(QSTR(54807, "the gun is full now"));
	}
	// if(r.vr_ammo_count <= 0)
	if (E(r)->vr_ammo_count <= 0.0f)
	{
		// collectfx(xHand, r, QVR_CFX_INTO_GUN, r.modelindex, r.origin, r.angles);
		QBUILTIN(qb::collectfx, xHand, r, G->QVR_CFX_INTO_GUN_, E(r)->modelindex, E(r)->origin, E(r)->angles);
		// if(xHeld)
		if (xHeld != 0.0f)
		{
			// VR_Hand_Release(self, xHand, "reload");
			qc::VR_Hand_Release(G->self.ofs (), xHand, QSTR(54733, "reload"));
			// r.carry_player = world;
			Ent (r).set (&qfields::carry_player, G->world);
		}
		// remove(r);
		QBUILTIN(qb::remove, r);
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Reload_SetModel(r); // (a pair's other shell, still in the fingers, or lying)
	qc::VR_Reload_SetModel(r);
	// collectfx(xHand, world, QVR_CFX_INTO_GUN, r.modelindex, r.origin, r.angles);
	QBUILTIN(qb::collectfx, xHand, G->world, G->QVR_CFX_INTO_GUN_, E(r)->modelindex, E(r)->origin, E(r)->angles);
	// return FALSE;
	return 0.0f;
}

// vr_reload.qc:2563
float VR_Reload_Load (float xHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Load, 7);
	// return VR_Reload_LoadInto(VRGetOtherHand(xHand), r, TRUE);
	return qc::VR_Reload_LoadInto((G->cVR_OffHand * (xHand != G->cVR_OffHand)) + float(xHand == G->cVR_OffHand), r, G->TRUE_);
}

// vr_reload.qc:2571
float VR_Reload_HeldFrame (float xHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_HeldFrame, 2);
	const Ent self = game::self ();
	float t4 = F(77531); // (read before written on a path: the VM's slot)
	float gunHand, mixed, d, leniency, waitFor, t0, t2, t3, t5, t7, t8;
	glm::vec3 port, ternary, ternary_77512, v0;
	// if(!VR_Reload_IsRound(r))
	t0 = qc::VR_Reload_IsRound(r);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float gunHand = VRGetOtherHand(xHand);
	gunHand = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float mixed = FALSE; // (ammomags: the other kind at a launcher with rounds in: a dull tap at its muzzle, below)
	mixed = 0.0f;
	// if(!VR_Reload_GunTakesAid(self, gunHand, r.vr_ammo_aid))
	t2 = qc::VR_Reload_GunTakesAid(G->self.ofs (), gunHand, E(r)->vr_ammo_aid);
	if (!QI(t2))
	{
		// if(!vr_reload_mixed)
		if (!QI(G->vr_reload_mixed))
		{
			// r.vr_ammo_full = FALSE;
			Ent (r).set (&qfields::vr_ammo_full, 0.0f);
			// return FALSE;
			return 0.0f;
		}
		// mixed = TRUE;
		mixed = G->TRUE_;
	}
	// if(r.vr_ammo_wid && !mixed && !VR_Reload_MagFits(self, gunHand, r))
	t2 = E(r)->vr_ammo_wid;
	t3 = !mixed;
	if ((t2 && t3) && !qc::VR_Reload_MagFits(G->self.ofs (), gunHand, r))
	{
		// r.vr_ammo_full = FALSE;
		Ent (r).set (&qfields::vr_ammo_full, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Reload_FrontFits(gunHand, r))
	t2 = qc::VR_Reload_FrontFits(gunHand, r);
	if (!QI(t2))
	{
		// r.vr_ammo_full = FALSE;
		Ent (r).set (&qfields::vr_ammo_full, 0.0f);
		// return FALSE; // (a launcher's round for another launcher)
		return 0.0f;
	}
	// vector port = VR_HAND_FIELD(self, gunHand, loadportpos, offloadportpos);
	if (gunHand == G->TRUE_)
	{
		ternary = self->loadportpos;
	}
	else
	{
		ternary = self->offloadportpos;
	}
	port = ternary;
	// float d = vlen(VR_Reload_RoundRef(r) - port);
	d = qbi::vlen(qc::VR_Reload_RoundRef(r) - port);
	// float leniency = VR_Reload_PortRadiusIn(self, gunHand) + VR_Reload_MagRadius(r.vr_ammo_wid);
	F(OFS_RETURN) = qc::VR_Reload_PortRadiusIn(G->self.ofs (), gunHand);
	t2 = F(OFS_RETURN);
	leniency = t2 + qc::VR_Reload_MagRadius(E(r)->vr_ammo_wid);
	// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
	t2 = qbi::cvar_hget(G->cvarh_vr_reload_debug) >= 2.0f;
	if (QI(t2))
	{
		// leniency, VR_Reload_RoundRef(r), port, r.origin, VRGetEntHandPos(self, xHand)));
		v0 = qc::VR_Reload_RoundRef(r);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54808, "reload: a held round %.1f units from the port (leniency %g):..."), d, leniency, v0, port, E(r)->origin, (self->handpos * float(xHand != G->cVR_OffHand)) + (self->offhandpos * float(xHand == G->cVR_OffHand))));
	}
	// float waitFor = cvar_hget(cvarh_vr_reload_reinsert_time);
	waitFor = qbi::cvar_hget(G->cvarh_vr_reload_reinsert_time);
	// if(d > leniency + max(0, cvar_hget(cvarh_vr_reload_reinsert_clearance)) ||
	t3 = leniency + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_reinsert_clearance));
	t3 = d > t3;
	if (!QI(t3))
	{
		// (r.vr_ammo_fresh && r.vr_ammo_wid && waitFor > 0 && time >= r.vr_ammo_fresh_at + waitFor))
		t4 = E(r)->vr_ammo_fresh;
		t4 = t4 && E(r)->vr_ammo_wid;
		t5 = waitFor > 0.0f;
		t4 = t4 && t5;
		if (QI(t4))
		{
			t5 = G->time >= (E(r)->vr_ammo_fresh_at + waitFor);
		}
		t4 = t4 && t5;
	}
	if (t3 || t4)
	{
		// r.vr_ammo_fresh = FALSE;
		Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
	}
	// if(d > leniency)
	if (d > leniency)
	{
		// r.vr_ammo_full = FALSE;
		Ent (r).set (&qfields::vr_ammo_full, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(mixed)
	if (mixed != 0.0f)
	{
		// if(!r.vr_ammo_full)
		if (!QI(E(r)->vr_ammo_full))
		{
			// r.vr_ammo_full = TRUE;
			Ent (r).set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHand, 0.06, 40, 0.6);
			qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound(G->self.ofs (), (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)), QSTR(54707, "vr/reload_blocked.wav"), 1.0f);
			// VR_Reload_Desc(r), VRGetEntWeaponClip(self, gunHand))); // (vr_ammomags_test.qc)
			I(OFS_RETURN) = qc::VR_Reload_Desc(r);
			t5 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), gunHand);
			qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54809, "%s refused: no mixed loads, the gun holds %g of its other ki..."), t5, F(OFS_RETURN))));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(r.vr_ammo_fresh)
	if (E(r)->vr_ammo_fresh != 0.0f)
	{
		// return FALSE; // (just pulled out: not back in until it has left the well)
		return 0.0f;
	}
	// if(r.vr_ammo_wid)
	if (E(r)->vr_ammo_wid != 0.0f)
	{
		// return VR_Reload_MagAtWell(xHand, r);
		return qc::VR_Reload_MagAtWell(xHand, r);
	}
	// if(!VR_Reload_FrontLies(gunHand, r))
	t5 = qc::VR_Reload_FrontLies(gunHand, r);
	if (!QI(t5))
	{
		// if(!r.vr_ammo_full)
		if (!QI(E(r)->vr_ammo_full))
		{
			// r.vr_ammo_full = TRUE;
			Ent (r).set (&qfields::vr_ammo_full, G->TRUE_);
			// VR_Reload_Haptic(self, xHand, 0.06, 40, 0.6);
			qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0599999987f, 40.0f, 0.600000024f);
			// VR_Reload_Sound(self, VRGetGunChannel(gunHand), "vr/reload_blocked.wav", 1);
			qc::VR_Reload_Sound(G->self.ofs (), (gunHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (gunHand == G->cVR_OffHand)), QSTR(54707, "vr/reload_blocked.wav"), 1.0f);
			// VR_Reload_Desc(r), VR_Reload_RoundAxis(r) * normalize(gunHand == cVR_MainHand ? self.loadportaxis :
			I(OFS_RETURN) = qc::VR_Reload_Desc(r);
			t7 = F(OFS_RETURN);
			QSETV(OFS_RETURN, qc::VR_Reload_RoundAxis(r));
			v0 = QV(OFS_RETURN);
			if (gunHand == G->TRUE_)
			{
				ternary_77512 = self->loadportaxis;
				// self.offloadportaxis)));
			}
			else
			{
				ternary_77512 = self->offloadportaxis;
			}
			t8 = qdot(v0, qbi::normalize(ternary_77512));
			qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54810, "%s the wrong way round: butt first into the muzzle (lying %...."), t7, t8)));
		}
		// return FALSE;
		return 0.0f;
	}
	// return VR_Reload_Load(xHand, r);
	return qc::VR_Reload_Load(xHand, r);
}

// vr_reload.qc:2668
glm::vec3 VR_Reload_RoundAxis (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_RoundAxis, 9);
	float t0, t1;
	glm::vec3 ternary, v0;
	// makevectors('-1 0 0' * r.angles_x + '0 1 0' * r.angles_y + '0 0 1' * r.angles_z); // (a model's pitch is the other way)
	v0 = glm::vec3(-1.0f, 0.0f, 0.0f) * E(r)->angles.x;
	v0 = v0 + (glm::vec3(0.0f, 1.0f, 0.0f) * E(r)->angles.y);
	QBUILTIN(qb::makevectors, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(r)->angles.z));
	// return (r.vr_ammo_wid || r.model == VR_RELOAD_MULTI) ? v_up : v_forward;
	t0 = E(r)->vr_ammo_wid;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = QCPP_SEQ(E(r)->model, G->VR_RELOAD_MULTI_);
	}
	if (t0 || t1)
	{
		ternary = G->v_up;
		return ternary;
	}
	ternary = G->v_forward;
	return ternary;
}

// vr_reload.qc:2678
float VR_Reload_LooseFits (float xGunHand, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LooseFits, 4);
	const Ent self = game::self ();
	float w, most, t0, t4, t5;
	glm::vec3 way, ternary, v0;
	bool t6;
	// if(!VR_Reload_GunTakesAid(self, xGunHand, r.vr_ammo_aid)) // (ammomags: either kind; a launcher's tube not mixed)
	t0 = qc::VR_Reload_GunTakesAid(G->self.ofs (), xGunHand, E(r)->vr_ammo_aid);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float w = VRGetEntWeapon(self, xGunHand);
	w = (self->weapon * (xGunHand != G->cVR_OffHand)) + (self->weapon2 * (xGunHand == G->cVR_OffHand));
	// if(r.vr_ammo_wid)
	if (E(r)->vr_ammo_wid != 0.0f)
	{
		// if(!VR_Reload_MagFits(self, xGunHand, r) || VR_Reload_MagIn(self, xGunHand))
		t4 = !qc::VR_Reload_MagFits(G->self.ofs (), xGunHand, r);
		if (!QI(t4))
		{
			F(OFS_RETURN) = qc::VR_Reload_MagIn(G->self.ofs (), xGunHand);
		}
		if (!(t4 || F(OFS_RETURN))) goto s132826;
		// return FALSE;
		return 0.0f;
	}
	// else if(VR_Reload_UsesMag(w) || VRGetEntWeaponClip(self, xGunHand) >= VR_ClipSizeIn(self, xGunHand) ||
	t4 = qc::VR_Reload_UsesMag(w);
	t5 = t4 != 0.0f;
	if (!QI(t5))
	{
		F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), xGunHand);
		t5 = F(OFS_RETURN);
		t5 = t5 >= qc::VR_ClipSizeIn(G->self.ofs (), xGunHand);
	}
	t4 = t4 || t5;
	if (!QI(t4))
	{
		// (VR_Reload_SsgBreaks(self, xGunHand) && !VR_Reload_SsgIsOpen(self, xGunHand)))
		t5 = qc::VR_Reload_SsgBreaks(G->self.ofs (), xGunHand);
		t6 = t5 != 0.0f;
		if (t6)
		{
			t6 = !qc::VR_Reload_SsgIsOpen(G->self.ofs (), xGunHand);
		}
		t5 = t5 && t6;
	}
	if (t4 || t5)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Reload_FrontFits(xGunHand, r))
s132826:
	t4 = qc::VR_Reload_FrontFits(xGunHand, r);
	if (!QI(t4))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(r.vr_ammo_front)
	if (E(r)->vr_ammo_front != 0.0f)
	{
		// return VR_Reload_FrontLiesWithin(xGunHand, r, TRUE); // (butt first; a proximity grenade any way round)
		return qc::VR_Reload_FrontLiesWithin(xGunHand, r, G->TRUE_);
	}
	// vector way = VR_HAND_FIELD(self, xGunHand, loadportaxis, offloadportaxis);
	if (xGunHand == G->TRUE_)
	{
		ternary = self->loadportaxis;
	}
	else
	{
		ternary = self->offloadportaxis;
	}
	way = ternary;
	// if(way == '0 0 0')
	if (qveq(way, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return FALSE; // (no axis from the engine: a bot's)
		return 0.0f;
	}
	// float most = max(0, min(89, cvar_hget(cvarh_vr_reload_contact_angle)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_contact_angle);
	F(OFS_RETURN) = qbi::min_(89.0f, F(OFS_RETURN));
	most = qbi::max_(0.0f, F(OFS_RETURN));
	// return VR_Reload_RoundAxis(r) * normalize(way) >= cos(most * 0.0174533);
	QSETV(OFS_RETURN, qc::VR_Reload_RoundAxis(r));
	v0 = QV(OFS_RETURN);
	t4 = qdot(v0, qbi::normalize(way));
	t4 = t4 >= qbi::cos(most * 0.0174532998f);
	return t4;
}

// vr_reload.qc:2716
float VR_Reload_LooseDist (int r, glm::vec3 xPort)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LooseDist, 2);
	float t;
	glm::vec3 b, ab, a;
	// vector b = VR_Reload_RoundRef(r);
	b = qc::VR_Reload_RoundRef(r);
	// vector ab = r.velocity * frametime;
	ab = E(r)->velocity * G->frametime;
	// vector a = b - ab;
	a = b - ab;
	// float t = 0;
	t = 0.0f;
	// if(ab * ab > 0.0001)
	if (qdot(ab, ab) > 9.99999975e-05f)
	{
		// t = max(0, min(1, ((xPort - a) * ab) / (ab * ab)));
		t = qbi::max_(0.0f, qbi::min_(1.0f, qdot(xPort - a, ab) / qdot(ab, ab)));
	}
	// return vlen(a + ab * t - xPort);
	return qbi::vlen((a + (ab * t)) - xPort);
}

// vr_reload.qc:2733
float VR_Reload_FreshLeft (int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_FreshLeft, 3);
	const Ent self = game::self ();
	float lenient, h, margin, t0;
	glm::vec3 port, ternary;
	// if(time < r.vr_ammo_fresh_at + max(0, cvar_hget(cvarh_vr_reload_eject_cooldown)))
	t0 = E(r)->vr_ammo_fresh_at;
	t0 = t0 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_eject_cooldown));
	if (G->time < t0)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(r.vr_ammo_fresh_from != self)
	if (E(r)->vr_ammo_fresh_from != G->self)
	{
		// return TRUE; // (another player's: the cooldown alone)
		return G->TRUE_;
	}
	// float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_contact_leniency));
	t0 = t0 * qc::VRMetersToUnits();
	lenient = t0 / 100.0f;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// if(VR_Reload_AmmoFor(self, h) >= 0)
		t0 = qc::VR_Reload_AmmoFor(G->self.ofs (), h) >= 0.0f;
		if (QI(t0))
		{
			// vector port = VR_HAND_FIELD(self, h, loadportpos, offloadportpos);
			if (h == G->TRUE_)
			{
				ternary = self->loadportpos;
			}
			else
			{
				ternary = self->offloadportpos;
			}
			port = ternary;
			// float margin = VR_Reload_PortRadiusIn(self, h) + VR_Reload_MagRadius(r.vr_ammo_wid) + 2 * lenient +
			F(OFS_RETURN) = qc::VR_Reload_PortRadiusIn(G->self.ofs (), h);
			t0 = F(OFS_RETURN);
			t0 = t0 + qc::VR_Reload_MagRadius(E(r)->vr_ammo_wid);
			t0 = t0 + (2.0f * lenient);
			// max(0, cvar_hget(cvarh_vr_reload_reinsert_clearance));
			margin = t0 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_reinsert_clearance));
			// if(vlen(VR_Reload_RoundRef(r) - port) <= margin)
			t0 = qbi::vlen(qc::VR_Reload_RoundRef(r) - port) <= margin;
			if (QI(t0))
			{
				// return FALSE;
				return 0.0f;
			}
			// }
		}
		h = h + 1.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:2766
void VR_Reload_LooseFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LooseFrame, 2);
	const Ent self = game::self ();
	float bit, ternary, on, radius, lenient, pass, gone, within, d, side, t0, t1;
	int r, next;
	glm::vec3 port, ternary_77506, face, ternary_77512, v0;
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
	// float on = cvar_hget(cvarh_vr_reload_contact) && self.ishuman && self.health > 0 &&
	t0 = qbi::cvar_hget(G->cvarh_vr_reload_contact);
	t1 = self->ishuman;
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = self->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_Reload_AmmoFor(self, xHand) >= 0;
		t1 = qc::VR_Reload_AmmoFor(G->self.ofs (), xHand) >= 0.0f;
	}
	on = t0 && t1;
	// if(!on && !(self.vr_ammo_passing & bit))
	if (!on && !(float)((int)self->vr_ammo_passing & (int)bit))
	{
		// return;
		return;
	}
	// self.vr_ammo_passing = self.vr_ammo_passing - (self.vr_ammo_passing & bit);
	t0 = self->vr_ammo_passing - (float)((int)self->vr_ammo_passing & (int)bit);
	t1 = QF(QCPP_ADDRESS(G->self, fld::vr_ammo_passing, 132990));
	QCPP_STOREP(QI(t1), QI(t0));
	// vector port = VR_HAND_FIELD(self, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary_77506 = self->loadportpos;
	}
	else
	{
		ternary_77506 = self->offloadportpos;
	}
	port = ternary_77506;
	// vector face = VR_HAND_FIELD(self, xHand, loadportface, offloadportface);
	if (xHand == G->TRUE_)
	{
		ternary_77512 = self->loadportface;
	}
	else
	{
		ternary_77512 = self->offloadportface;
	}
	face = ternary_77512;
	// float radius = VR_Reload_PortRadiusIn(self, xHand);
	radius = qc::VR_Reload_PortRadiusIn(G->self.ofs (), xHand);
	// float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_contact_leniency));
	t0 = t0 * qc::VRMetersToUnits();
	lenient = t0 / 100.0f;
	// entity r = VR_Reload_NextRound(world);
	r = qc::VR_Reload_NextRound(G->world.ofs ());
	// while(r)
	for (;;)
	{
		frame.loop (1);
		if (!r) break;
		// entity next = VR_Reload_NextRound(r);
		next = qc::VR_Reload_NextRound(r);
		// float pass = FALSE;
		pass = 0.0f;
		// float gone = FALSE;
		gone = 0.0f;
		// if(on && r.carry_player == world && r.fg_state != 1)
		t0 = on != 0.0f;
		if (QI(t0))
		{
			t0 = E(r)->carry_player == G->world;
		}
		t0 = on && t0;
		if (QI(t0))
		{
			t1 = E(r)->fg_state != 1.0f;
		}
		if (t0 && t1)
		{
			// float within = radius + VR_Reload_MagRadius(r.vr_ammo_wid) + lenient;
			t0 = radius + qc::VR_Reload_MagRadius(E(r)->vr_ammo_wid);
			within = t0 + lenient;
			// float d = VR_Reload_LooseDist(r, port);
			d = qc::VR_Reload_LooseDist(r, port);
			// float side = (VR_Reload_RoundRef(r) - port) * face;
			v0 = qc::VR_Reload_RoundRef(r) - port;
			side = qdot(v0, face);
			// if(r.vr_ammo_fresh && VR_Reload_FreshLeft(r))
			t0 = E(r)->vr_ammo_fresh;
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				F(OFS_RETURN) = qc::VR_Reload_FreshLeft(r);
			}
			if (t0 && F(OFS_RETURN))
			{
				// r.vr_ammo_fresh = FALSE;
				Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
			}
			// if(d <= within + lenient && side >= -0.5 * radius && !r.vr_ammo_fresh && VR_Reload_LooseFits(xHand, r))
			t0 = d <= (within + lenient);
			if (QI(t0))
			{
				t1 = side >= (-0.5f * radius);
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = !E(r)->vr_ammo_fresh;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_Reload_LooseFits(xHand, r);
			}
			if (t0 && F(OFS_RETURN))
			{
				// pass = TRUE;
				pass = G->TRUE_;
				// if(cvar_hget(cvarh_vr_reload_debug) >= 2)
				t0 = qbi::cvar_hget(G->cvarh_vr_reload_debug) >= 2.0f;
				if (QI(t0))
				{
					// "within %.1f)\n", VR_Reload_Desc(r), d, xHand, within, within + lenient));
					I(OFS_RETURN) = qc::VR_Reload_Desc(r);
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54811, "reload: %s lying loose %.1f units from the port of hand %g (..."), F(OFS_RETURN), d, xHand, within, within + lenient));
				}
				// if(d <= within)
				if (d <= within)
				{
					// if(r.vr_ammo_wid)
					if (E(r)->vr_ammo_wid != 0.0f)
					{
						// VR_Reload_SeatMagInto(xHand, r, FALSE);
						qc::VR_Reload_SeatMagInto(xHand, r, G->cVR_OffHand);
						// gone = TRUE;
						gone = G->TRUE_;
						// else
						// gone = VR_Reload_LoadInto(xHand, r, FALSE);
					}
					else
					{
						gone = qc::VR_Reload_LoadInto(xHand, r, G->cVR_OffHand);
						// if(!gone)
					}
				}
			}
		}
		if (!QI(gone))
		{
			// if(pass)
			if (pass != 0.0f)
			{
				// if(r.vr_ammo_passer != self)
				if (E(r)->vr_ammo_passer != G->self)
				{
					// r.vr_ammo_pass = 0;
					Ent (r).set (&qfields::vr_ammo_pass, 0.0f);
				}
				// r.vr_ammo_passer = self;
				Ent (r).set (&qfields::vr_ammo_passer, G->self);
				// r.vr_ammo_pass = r.vr_ammo_pass | bit;
				Ent (r).set (&qfields::vr_ammo_pass, (float)((int)E(r)->vr_ammo_pass | (int)bit));
				// self.vr_ammo_passing = self.vr_ammo_passing | bit;
				t1 = QF(QCPP_ADDRESS(G->self, fld::vr_ammo_passing, 133122));
				QCPP_STOREP(QI(t1), QI((float)((int)self->vr_ammo_passing | (int)bit)));
				// else if(r.vr_ammo_passer == self)
			}
			else if (E(r)->vr_ammo_passer == G->self)
			{
				// r.vr_ammo_pass = r.vr_ammo_pass - (r.vr_ammo_pass & bit);
				t0 = E(r)->vr_ammo_pass - (float)((int)E(r)->vr_ammo_pass & (int)bit);
				t1 = QF(QCPP_ADDRESS(r, fld::vr_ammo_pass, 133132));
				QCPP_STOREP(QI(t1), QI(t0));
			}
			// r = next;
		}
		r = next;
	}
	// }
	// };
}

// vr_reload.qc:2864
float VR_Reload_PouchDist (int p, glm::vec3 xPoint)
{
	const FnFrame frame (fnum::VR_Reload_PouchDist, 3);
	float i, len2;
	glm::vec3 c, d, nearest, a, ternary, ternary_77519, v0;
	// if(p.ammopouchz == '0 0 0')
	if (qveq(E(p)->ammopouchz, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return 999999;
		return 999999.0f;
	}
	// vector c = p.ammopouchpos;
	c = E(p)->ammopouchpos;
	// vector d = xPoint - c;
	d = xPoint - c;
	// vector nearest = c;
	nearest = c;
	// for(float i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 3.0f)) break;
		// vector a = i == 0 ? p.ammopouchx : (i == 1 ? p.ammopouchy : p.ammopouchz);
		if (i == 0.0f)
		{
			ternary = E(p)->ammopouchx;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77519 = E(p)->ammopouchy;
			}
			else
			{
				ternary_77519 = E(p)->ammopouchz;
			}
			ternary = ternary_77519;
		}
		a = ternary;
		// float len2 = a * a;
		len2 = qdot(a, a);
		// if(len2 > 0)
		if (len2 > 0.0f)
		{
			// nearest = nearest + a * max(-1, min(1, (d * a) / len2));
			v0 = a * qbi::max_(-1.0f, qbi::min_(1.0f, qdot(d, a) / len2));
			nearest = nearest + v0;
		}
		// }
		i = i + 1.0f;
	}
	// return vlen(xPoint - nearest);
	return qbi::vlen(xPoint - nearest);
}

// vr_reload.qc:2889
void VR_Reload_PouchCatchFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchCatchFrame, 2);
	const Ent self = game::self ();
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float reach, hand, t0, t2;
	int r, next;
	// if(!cvar_hget(cvarh_vr_reload_pouch_catch) || self.ammopouchz == '0 0 0' || self.health <= 0)
	t0 = !qbi::cvar_hget(G->cvarh_vr_reload_pouch_catch);
	if (!QI(t0))
	{
		t1 = qveq(self->ammopouchz, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = self->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float reach = max(0, cvar_hget(cvarh_vr_reload_pouch_catch_reach)) * VRMetersToUnits() / 100;
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_pouch_catch_reach));
	t0 = t0 * qc::VRMetersToUnits();
	reach = t0 / 100.0f;
	// entity r = find(world, classname, VR_RELOAD_MAGCLASS);
	r = QBUILTINI(qb::find, G->world, fld::classname, G->VR_RELOAD_MAGCLASS_);
	// while(r)
	for (;;)
	{
		frame.loop (1);
		if (!r) break;
		// entity next = find(r, classname, VR_RELOAD_MAGCLASS);
		next = QBUILTINI(qb::find, r, fld::classname, G->VR_RELOAD_MAGCLASS_);
		// if(r.vr_ammo_ejected_by == self)
		if (E(r)->vr_ammo_ejected_by == G->self)
		{
			// if(r.fg_state != 0 || (r.flags & FL_ONGROUND))
			t0 = E(r)->fg_state != 0.0f;
			if (!QI(t0))
			{
				t1 = (float)((int)E(r)->flags & (int)G->FL_ONGROUND_);
			}
			if (t0 || t1)
			{
				// r.vr_ammo_ejected_by = world;
				Ent (r).set (&qfields::vr_ammo_ejected_by, G->world);
				// else if(!VR_Reload_IsSpentMag(r) && r.velocity_z < 0 && VR_Reload_RefundFits(self, r) &&
			}
			else
			{
				t0 = !qc::VR_Reload_IsSpentMag(r);
				if (QI(t0))
				{
					t1 = E(r)->velocity.z < 0.0f;
				}
				t0 = (t0 && t1) && qc::VR_Reload_RefundFits(G->self.ofs (), r);
				if (QI(t0))
				{
					// VR_Reload_PouchDist(self, r.origin) <= VR_Reload_MagRadius(r.vr_ammo_wid) + reach)
					F(OFS_RETURN) = qc::VR_Reload_PouchDist(G->self.ofs (), E(r)->origin);
					t1 = F(OFS_RETURN);
					t2 = qc::VR_Reload_MagRadius(E(r)->vr_ammo_wid) + reach;
					t1 = t1 <= t2;
				}
				if (t0 && t1)
				{
					// float hand = r.vr_ammo_ejected_hand;
					hand = E(r)->vr_ammo_ejected_hand;
					// VR_CollectFx_Note(r);
					qc::VR_CollectFx_Note(r);
					// VR_Reload_Refund(self, r, hand);
					qc::VR_Reload_Refund(G->self.ofs (), r, hand);
					// VR_CollectFx_Send(hand, r, QVR_HS_AMMO_POUCH); // (drawn going in: vr_collect_fx)
					qc::VR_CollectFx_Send(hand, r, G->IID_EMPATHY_SHIELDS_);
				}
				// r = next;
			}
		}
		r = next;
	}
	// }
	// };
}

// vr_reload.qc:2920
float VR_Reload_PouchOn (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchOn, 2);
	// if(xWeapon == WID_SHOTGUN)
	if (xWeapon == 4.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_shot);
		return qbi::cvar_hget(G->cvarh_vr_reload_pouch_shot);
	}
	// if(xWeapon == WID_SUPER_SHOTGUN)
	if (xWeapon == 5.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_sshot);
		return qbi::cvar_hget(G->cvarh_vr_reload_pouch_sshot);
	}
	// if(xWeapon == WID_NAILGUN)
	if (xWeapon == 6.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_nail);
		return qbi::cvar_hget(G->cvarh_vr_reload_pouch_nail);
	}
	// if(xWeapon == WID_SUPER_NAILGUN)
	if (xWeapon == 7.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_snail);
		return qbi::cvar_hget(G->cvarh_vr_reload_pouch_snail);
	}
	// if(xWeapon == WID_LIGHTNING)
	if (xWeapon == 11.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_light);
		return qbi::cvar_hget(G->cvarh_vr_reload_pouch_light);
	}
	// if(xWeapon == WID_NAILPISTOL)
	if (xWeapon == 29.0f)
	{
		// return cvar_hget(cvarh_vr_reload_pouch_npistol);
		return qbi::cvar_hget(G->cvarh_vr_reload_pouch_npistol);
	}
	// return FALSE;
	return 0.0f;
}

// vr_reload.qc:2950
float VR_Reload_PouchContact (float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchContact, 2);
	float ternary, t0;
	// return max(0, cvar_hget(xWeapon == WID_SUPER_SHOTGUN ? cvarh_vr_reload_pouch_sshot_contact :
	if (xWeapon == 5.0f)
	{
		ternary = G->cvarh_vr_reload_pouch_sshot_contact;
		// cvarh_vr_reload_pouch_contact)) * VRMetersToUnits() / 100;
	}
	else
	{
		ternary = G->cvarh_vr_reload_pouch_contact;
	}
	t0 = qbi::max_(0.0f, qbi::cvar_hget(ternary));
	t0 = t0 * qc::VRMetersToUnits();
	return t0 / 100.0f;
}

// vr_reload.qc:2961
float VR_Reload_PouchMagCount (float xWeapon, float xHave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchMagCount, 2);
	float most, each, ternary, ternary_77504;
	// if(xHave <= 0 || !VR_Reload_UsesMag(xWeapon))
	if (xHave <= 0.0f || !qc::VR_Reload_UsesMag(xWeapon))
	{
		// return 0;
		return 0.0f;
	}
	// float most = max(1, min(6, floor(cvar_hget(cvarh_vr_ammo_pouch_mags_max))));
	F(OFS_RETURN) = qbi::floor(qbi::cvar_hget(G->cvarh_vr_ammo_pouch_mags_max));
	most = qbi::max_(1.0f, qbi::min_(6.0f, F(OFS_RETURN)));
	// float each = xWeapon == WID_NAILGUN ? 24 : (xWeapon == WID_NAILPISTOL ? 12 : 36); // (vr_pouchitems.cpp magsShown)
	if (xWeapon == 6.0f)
	{
		ternary = 24.0f;
	}
	else
	{
		if (xWeapon == 29.0f)
		{
			ternary_77504 = 12.0f;
		}
		else
		{
			ternary_77504 = 36.0f;
		}
		ternary = ternary_77504;
	}
	each = ternary;
	// return min(most, floor((xHave + each - 1) / each));
	F(OFS_RETURN) = qbi::floor(((xHave + each) - 1.0f) / each);
	return qbi::min_(most, F(OFS_RETURN));
}

// vr_reload.qc:2978
glm::vec3 VR_Reload_PouchMagTop (int p, float xWeapon, float xSlot, float xCount)
{
	const FnFrame frame (fnum::VR_Reload_PouchMagTop, 5);
	float cx, pitch, row, inRow, col, x, y;
	glm::vec3 v0;
	// float cx = 1.5895;
	cx = 1.58949995f;
	// float pitch = 2.228;
	pitch = 2.22799993f;
	// float row = 0.6155;
	row = 0.615499973f;
	// if(xWeapon == WID_SUPER_NAILGUN)
	switch (qcpp_case(xWeapon))
	{
	case 7:
		// pitch = 2.392;
		pitch = 2.39199996f;
		// row = 0.6045;
		row = 0.604499996f;
		// else if(xWeapon == WID_LIGHTNING)
		break;
	case 11:
		// cx = 1.83775;
		cx = 1.83774996f;
		// pitch = 1.825;
		pitch = 1.82500005f;
		// row = 0.78;
		row = 0.779999971f;
		// else if(xWeapon == WID_NAILPISTOL)
		break;
	case 29:
		// pitch = 1.886; // (its held width 1.726 and thickness 1.227 at Size 0.52: vr_pouchitems.cpp magFeet)
		pitch = 1.88600004f;
		// row = 0.6737;
		row = 0.673699975f;
		break;
	}
	// float inRow = xCount;
	inRow = xCount;
	// float col = xSlot;
	col = xSlot;
	// float x = cx;
	x = cx;
	// if(xCount > 3)
	if (xCount > 3.0f)
	{
		// if(xSlot < 3)
		if (xSlot < 3.0f)
		{
			// inRow = 3;
			inRow = 3.0f;
			// x = cx - row;
			x = cx - row;
			// else
			// inRow = xCount - 3;
		}
		else
		{
			inRow = xCount - 3.0f;
			// col = xSlot - 3;
			col = xSlot - 3.0f;
			// x = cx + row;
			x = cx + row;
			// float y = (col - (inRow - 1) * 0.5) * pitch;
		}
	}
	y = (col - ((inRow - 1.0f) * 0.5f)) * pitch;
	// return p.ammopouchpos + p.ammopouchz + p.ammopouchx * ((x - 1.8) / 1.6) + p.ammopouchy * (y / 3.6);
	v0 = E(p)->ammopouchpos + E(p)->ammopouchz;
	v0 = v0 + (E(p)->ammopouchx * ((x - 1.79999995f) / 1.60000002f));
	return v0 + (E(p)->ammopouchy * (y / 3.5999999f));
}

// vr_reload.qc:3028
float VR_Reload_PouchMagDist (int p, float xHand, glm::vec3 xPoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchMagDist, 11);
	float w, aid, n, best, j, h, across, m, t4, t5;
	glm::vec3 up, d;
	// vr_pouch_mag_slot = -1;
	G->vr_pouch_mag_slot = -1.0f;
	// float w = VRGetEntWeapon(p, xHand);
	t5 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	w = (E(p)->weapon * (xHand != G->cVR_OffHand)) + t5;
	// float aid = VR_Reload_AmmoFor(p, xHand);
	aid = qc::VR_Reload_AmmoFor(p, xHand);
	// if(!cvar_hget(cvarh_vr_reload_pouch_mag_slots) || !VR_Reload_UsesMag(w) || aid < 0 || p.ammopouchz == '0 0 0' ||
	t4 = !qbi::cvar_hget(G->cvarh_vr_reload_pouch_mag_slots) || !qc::VR_Reload_UsesMag(w);
	t5 = aid < 0.0f;
	t4 = t4 || t5;
	if (!QI(t4))
	{
		t5 = qveq(E(p)->ammopouchz, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	t4 = t4 || t5;
	if (!QI(t4))
	{
		// VR_Reload_AmmoByMag(p, xHand)) // (ammomags: a pouch in halves: its rounds' row, the half by the well's side)
		F(OFS_RETURN) = qc::VR_Reload_AmmoByMag(p, xHand);
		// (pouch: in halves only with both kinds carried; with one, its magazines drawn as usual, that kind's)
		if (F(OFS_RETURN) != 0.0f)
		{
			const float kinds = reloadPouchKinds(p, xHand);
			aid = qc::VR_Reload_KindAid(p, xHand, kinds == 1.0f ? 1.0f : 0.0f);
			F(OFS_RETURN) = kinds == 2.0f ? 1.0f : 0.0f;
		}
	}
	if (t4 || F(OFS_RETURN))
	{
		// return -1;
		return -1.0f;
	}
	// float n = VR_Reload_PouchMagCount(w, VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid));
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid);
	n = qc::VR_Reload_PouchMagCount(w, F(OFS_RETURN));
	// vr_pouch_mag_count = n;
	G->vr_pouch_mag_count = n;
	// vector up = normalize(p.ammopouchz);
	up = qbi::normalize(E(p)->ammopouchz);
	// float best = -1;
	best = -1.0f;
	// for(float j = 0; j < n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < n)) break;
		// vector d = xPoint - VR_Reload_PouchMagTop(p, w, j, n);
		d = xPoint - qc::VR_Reload_PouchMagTop(p, w, j, n);
		// float h = d * up;
		h = qdot(d, up);
		// float across = vlen(d - up * h);
		across = qbi::vlen(d - (up * h));
		// float m = max(across, fabs(h));
		m = qbi::max_(across, qbi::fabs(h));
		// if(best < 0 || m < best)
		if ((best < 0.0f) || (m < best))
		{
			// best = m;
			best = m;
			// vr_pouch_mag_slot = j;
			G->vr_pouch_mag_slot = j;
			// vr_pouch_mag_across = across;
			G->vr_pouch_mag_across = across;
			// vr_pouch_mag_up = h;
			G->vr_pouch_mag_up = h;
		}
		// }
		j = j + 1.0f;
	}
	// return best;
	return best;
}

// vr_reload.qc:3064
float VR_Reload_PouchReach (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchReach, 2);
	const Ent self = game::self ();
	float d, t0;
	glm::vec3 at, ternary;
	// vector at = VR_HAND_FIELD(self, xHand, loadportpos, offloadportpos);
	if (xHand == G->TRUE_)
	{
		ternary = self->loadportpos;
	}
	else
	{
		ternary = self->offloadportpos;
	}
	at = ternary;
	// float d = VR_Reload_PouchMagDist(self, xHand, at);
	d = qc::VR_Reload_PouchMagDist(G->self.ofs (), xHand, at);
	// if(d >= 0)
	if (d >= 0.0f)
	{
		// vr_pouch_contact = max(0, cvar_hget(cvarh_vr_reload_pouch_mag_contact)) * VRMetersToUnits() / 100;
		t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_pouch_mag_contact));
		t0 = t0 * qc::VRMetersToUnits();
		G->vr_pouch_contact = t0 / 100.0f;
		// return d;
		return d;
	}
	// vr_pouch_contact = VR_Reload_PouchContact(VRGetEntWeapon(self, xHand));
	G->vr_pouch_contact = qc::VR_Reload_PouchContact((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand)));
	// return VR_Reload_PouchDist(self, at);
	return qc::VR_Reload_PouchDist(G->self.ofs (), at);
}

// vr_reload.qc:3079
float VR_Reload_PouchNearHand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchNearHand, 3);
	const Ent self = game::self ();
	float t1 = F(77506); // (read before written on a path: the VM's slot)
	float clear, best, bestD, h, w, d, t0;
	// if(!self.ishuman || !VR_Reload_Immersive() || self.ammopouchz == '0 0 0')
	t0 = !self->ishuman;
	if (!QI(t0))
	{
		t1 = !qc::VR_Reload_Immersive();
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = qveq(self->ammopouchz, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	if (t0 || t1)
	{
		// return -1;
		return -1.0f;
	}
	// float clear = max(0, cvar_hget(cvarh_vr_reload_pouch_clearance)) * VRMetersToUnits() / 100;
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_pouch_clearance));
	t0 = t0 * qc::VRMetersToUnits();
	clear = t0 / 100.0f;
	// float best = -1;
	best = -1.0f;
	// float bestD = 999999;
	bestD = 999999.0f;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// float w = VRGetEntWeapon(self, h);
		w = (self->weapon * (h != G->cVR_OffHand)) + (self->weapon2 * (h == G->cVR_OffHand));
		// if(VR_Reload_AmmoFor(self, h) >= 0 && VR_Reload_PouchOn(w))
		if (qc::VR_Reload_AmmoFor(G->self.ofs (), h) >= 0.0f && qc::VR_Reload_PouchOn(w))
		{
			// float d = VR_Reload_PouchReach(h);
			d = qc::VR_Reload_PouchReach(h);
			// if(d <= vr_pouch_contact + clear && d < bestD)
			if ((d <= (G->vr_pouch_contact + clear)) && (d < bestD))
			{
				// best = h;
				best = h;
				// bestD = d;
				bestD = d;
			}
			// }
		}
		h = h + 1.0f;
	}
	// return best;
	return best;
}

// vr_reload.qc:3107
float VR_Reload_PouchCos (float xHand, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchCos, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 up, way, ternary, ternary_77510, ternary_77513, ternary_77516, v0;
	// vector up = normalize(self.ammopouchz);
	up = qbi::normalize(self->ammopouchz);
	// vector way = VR_Reload_UsesMag(xWeapon) ? VR_HAND_FIELD(self, xHand, loadportaxis, offloadportaxis)
	t0 = qc::VR_Reload_UsesMag(xWeapon) != 0.0f;
	if (QI(t0))
	{
		if (xHand == G->TRUE_)
		{
			ternary = self->loadportaxis;
		}
		else
		{
			ternary = self->offloadportaxis;
		}
		ternary_77510 = ternary;
		// : VR_HAND_FIELD(self, xHand, loadportface, offloadportface);
	}
	else
	{
		if (xHand == G->TRUE_)
		{
			ternary_77513 = self->loadportface;
		}
		else
		{
			ternary_77513 = self->offloadportface;
		}
		ternary_77510 = ternary_77513;
	}
	way = ternary_77510;
	// if(way == '0 0 0')
	if (qveq(way, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// return -2;
		return -2.0f;
	}
	// return normalize(way) * (VR_Reload_UsesMag(xWeapon) ? up : up * -1);
	QSETV(OFS_RETURN, qbi::normalize(way));
	v0 = QV(OFS_RETURN);
	t0 = qc::VR_Reload_UsesMag(xWeapon) != 0.0f;
	if (QI(t0))
	{
		ternary_77516 = up;
	}
	else
	{
		ternary_77516 = up * -1.0f;
	}
	return qdot(v0, ternary_77516);
}

// vr_reload.qc:3120
void VR_Reload_PouchFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PouchFrame, 2);
	const Ent self = game::self ();
	float t6 = F(77540); // (read before written on a path: the VM's slot)
	float bit, ternary, w, aid, d, contact, slot, ssg, widow, mag, debug, hs, ternary_77512, clip, size, room, most, ternary_77520, ternary_77521, c, cm, have, n, ternary_77530, ternary_77531, t4, t5, t10, t11;
	int r, t, ternary_77533;
	glm::vec3 ternary_77516, top;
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
	// float w = VRGetEntWeapon(self, xHand);
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + t5;
	// float aid = VR_Reload_AmmoFor(self, xHand); // (-1: not immersive, a bot, a gun that isn't loaded by hand)
	aid = qc::VR_Reload_AmmoFor(G->self.ofs (), xHand);
	// if(aid < 0 || self.health <= 0 || !VR_Reload_PouchOn(w) || self.ammopouchz == '0 0 0')
	t4 = aid < 0.0f;
	if (!QI(t4))
	{
		t5 = self->health <= 0.0f;
	}
	t4 = t4 || t5;
	if (!QI(t4))
	{
		t5 = !qc::VR_Reload_PouchOn(w);
	}
	t4 = t4 || t5;
	if (!QI(t4))
	{
		t5 = qveq(self->ammopouchz, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	if (t4 || t5)
	{
		// self.vr_pouch_touch = self.vr_pouch_touch - (self.vr_pouch_touch & bit);
		t4 = self->vr_pouch_touch - (float)((int)self->vr_pouch_touch & (int)bit);
		self.set (&qfields::vr_pouch_touch, t4);
		// return;
		return;
	}
	// float d = VR_Reload_PouchReach(xHand);
	d = qc::VR_Reload_PouchReach(xHand);
	// float contact = vr_pouch_contact;
	contact = G->vr_pouch_contact;
	// float slot = vr_pouch_mag_slot; // (a magazine drawn in the pouch it is measured against; -1 the rounds' row)
	slot = G->vr_pouch_mag_slot;
	// if(d > contact +max(0, cvar_hget(cvarh_vr_reload_pouch_clearance)) * VRMetersToUnits() / 100)
	t4 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_pouch_clearance));
	t4 = t4 * qc::VRMetersToUnits();
	if (d > (contact + (t4 / 100.0f)))
	{
		// self.vr_pouch_touch = self.vr_pouch_touch - (self.vr_pouch_touch & bit); // (well away: the next touch counts)
		t4 = self->vr_pouch_touch - (float)((int)self->vr_pouch_touch & (int)bit);
		t5 = QF(QCPP_ADDRESS(G->self, fld::vr_pouch_touch, 133654));
		QCPP_STOREP(QI(t5), QI(t4));
	}
	// if(d > contact || (self.vr_pouch_touch & bit) || (!deathmatch && time < self.vr_readytime))
	t4 = d > contact;
	if (!QI(t4))
	{
		t5 = (float)((int)self->vr_pouch_touch & (int)bit);
	}
	t4 = t4 || t5;
	if (!QI(t4))
	{
		t5 = !G->deathmatch;
		if (QI(t5))
		{
			t6 = G->time < self->vr_readytime;
		}
		t5 = t5 && t6;
	}
	if (t4 || t5)
	{
		// return;
		return;
	}
	// float ssg = VR_Reload_SsgBreaks(self, xHand);
	ssg = qc::VR_Reload_SsgBreaks(G->self.ofs (), xHand);
	// float widow = AD_WidowmakerIn(self, xHand); // (AD support: its tube, a handful a touch)
	widow = qc::AD_WidowmakerIn(G->self.ofs (), xHand);
	// float mag = VR_Reload_UsesMag(w);
	mag = qc::VR_Reload_UsesMag(w);
	// float debug = cvar_hget(cvarh_vr_reload_debug);
	debug = qbi::cvar_hget(G->cvarh_vr_reload_debug);
	// float hs = VR_HAND_FIELD(self, xHand, mainhand_hotspot, offhand_hotspot);
	if (xHand == G->TRUE_)
	{
		ternary_77512 = self->mainhand_hotspot;
	}
	else
	{
		ternary_77512 = self->offhand_hotspot;
	}
	hs = ternary_77512;
	// if(hs == QVR_HS_LEFT_HIP_HOLSTER || hs == QVR_HS_RIGHT_HIP_HOLSTER || hs == QVR_HS_LEFT_SHOULDER_HOLSTER ||
	t4 = (hs == G->AID_LAVA_NAILS_) || (hs == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	t4 = t4 || (hs == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// hs == QVR_HS_RIGHT_SHOULDER_HOLSTER || hs == QVR_HS_LEFT_UPPER_HOLSTER || hs == QVR_HS_RIGHT_UPPER_HOLSTER)
	t4 = t4 || (hs == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t4 = t4 || (hs == G->FL_CLIENT_);
	t5 = hs == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	if (t4 || t5)
	{
		// if(debug >= 2)
		if (debug >= 2.0f)
		{
			// dprint(sprintf("reload: hand %g's gun at the pouch from a holster (%g): the holster wins\n", xHand, hs));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54821, "reload: hand %g's gun at the pouch from a holster (%g): the ..."), xHand, hs));
		}
		// return; // (holstering it beside the pouch: no reload)
		return;
	}
	// if(mag && VR_Reload_MagIn(self, xHand))
	if (mag != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Reload_MagIn(G->self.ofs (), xHand);
	}
	if (mag && F(OFS_RETURN))
	{
		// self.vr_pouch_touch = self.vr_pouch_touch | bit; // (a magazine in: nothing, until the gun has left the pouch)
		self.set (&qfields::vr_pouch_touch, (float)((int)self->vr_pouch_touch | (int)bit));
		// if(debug)
		if (debug != 0.0f)
		{
			// VR_Reload_Log(sprintf("hand %g's gun at the pouch with a magazine in: nothing", xHand));
			qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54822, "hand %g's gun at the pouch with a magazine in: nothing"), xHand)));
		}
		// return;
		return;
	}
	// float clip = VRGetEntWeaponClip(self, xHand);
	clip = qc::VRGetEntWeaponClip(G->self.ofs (), xHand);
	// float size = VR_ClipSizeIn(self, xHand);
	size = qc::VR_ClipSizeIn(G->self.ofs (), xHand);
	// float room = size - clip;
	room = size - clip;
	// if((ssg && !VR_Reload_SsgIsOpen(self, xHand)) || (!mag && room <= 0))
	t4 = ssg != 0.0f;
	if (QI(t4))
	{
		t4 = !qc::VR_Reload_SsgIsOpen(G->self.ofs (), xHand);
	}
	if ((ssg && t4) || ((!mag) && (room <= 0.0f)))
	{
		// return; // (shut, or full: nothing)
		return;
	}
	// if(mag && VR_Reload_AmmoByMag(self, xHand))
	if (mag != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Reload_AmmoByMag(G->self.ofs (), xHand);
	}
	if (mag && F(OFS_RETURN))
	{
		// offloadportpos)));
		if (xHand == G->TRUE_)
		{
			ternary_77516 = self->loadportpos;
		}
		else
		{
			ternary_77516 = self->offloadportpos;
		}
		F(OFS_RETURN) = reloadPouchOtherKindAt(G->self.ofs (), xHand, ternary_77516); // (pouch: its half when split)
		aid = qc::VR_Reload_KindAid(G->self.ofs (), xHand, F(OFS_RETURN));
	}
	// float most = cvar_hget(ssg ? cvarh_vr_reload_pouch_sshot_angle :
	if (ssg != 0.0f)
	{
		ternary_77520 = G->cvarh_vr_reload_pouch_sshot_angle;
		// (slot >= 0 ? cvarh_vr_reload_pouch_mag_angle : cvarh_vr_reload_pouch_angle));
	}
	else
	{
		if (slot >= 0.0f)
		{
			ternary_77521 = G->cvarh_vr_reload_pouch_mag_angle;
		}
		else
		{
			ternary_77521 = G->cvarh_vr_reload_pouch_angle;
		}
		ternary_77520 = ternary_77521;
	}
	most = qbi::cvar_hget(ternary_77520);
	// float c = VR_Reload_PouchCos(xHand, w);
	c = qc::VR_Reload_PouchCos(xHand, w);
	// float cm = 100 / VRMetersToUnits();
	cm = 100.0f / qc::VRMetersToUnits();
	// if(debug >= 2 && slot >= 0)
	t5 = slot >= 0.0f;
	if ((debug >= 2.0f) && t5)
	{
		// "(within %.1f), cosine %.2f along it\n", xHand, slot, vr_pouch_mag_across * cm, vr_pouch_mag_up * cm,
		t5 = G->vr_pouch_mag_up * cm;
		// contact * cm, c));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54823, "reload: hand %g's well at the pouch's magazine %g: %.1f cm a..."), xHand, slot, G->vr_pouch_mag_across * cm, t5, contact * cm, c));
	}
	// if(most < 180 && c < cos(max(0, most) * 0.0174533))
	if (most < 180.0f && c < qbi::cos(qbi::max_(0.0f, most) * 0.0174532998f))
	{
		// if(debug >= 2)
		if (debug >= 2.0f)
		{
			// "nothing\n", xHand, c, most));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54824, "reload: hand %g's gun at the pouch lying off its rounds (cos..."), xHand, c, most));
		}
		// return;
		return;
	}
	// self.vr_pouch_touch = self.vr_pouch_touch | bit;
	self.set (&qfields::vr_pouch_touch, (float)((int)self->vr_pouch_touch | (int)bit));
	// float have = VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
	have = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
	// if(have < 1)
	if (have < 1.0f)
	{
		// VR_Reload_Haptic(self, xHand, 0.12, 30, 0.8);
		qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.119999997f, 30.0f, 0.800000012f);
		// VR_Reload_Sound(self, VRGetGunChannel(xHand), "vr/reload_empty.wav", 0.8);
		qc::VR_Reload_Sound(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(54706, "vr/reload_empty.wav"), 0.800000012f);
		// VR_Reload_Log(sprintf("hand %g's gun at the pouch: the pouch is empty", xHand));
		qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54825, "hand %g's gun at the pouch: the pouch is empty"), xHand)));
		// return;
		return;
	}
	// vector top = self.ammopouchpos + self.ammopouchz; // (where its rounds' tops are; the magazine's own, one met)
	top = self->ammopouchpos + self->ammopouchz;
	// if(slot >= 0)
	if (slot >= 0.0f)
	{
		// top = VR_Reload_PouchMagTop(self, w, slot, vr_pouch_mag_count);
		top = qc::VR_Reload_PouchMagTop(G->self.ofs (), w, slot, G->vr_pouch_mag_count);
		// if(debug)
		if (debug != 0.0f)
		{
			// xHand, slot, vr_pouch_mag_across * cm, vr_pouch_mag_up * cm));
			qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54826, "hand %g's well met the pouch's magazine %g (%.1f cm across i..."), xHand, slot, G->vr_pouch_mag_across * cm, G->vr_pouch_mag_up * cm)));
		}
		// if(mag)
	}
	if (mag != 0.0f)
	{
		// entity r = spawn();
		r = QBUILTINI(qb::spawn);
		// r.classname = VR_RELOAD_MAGCLASS;
		Ent (r).set (&qfields::classname, game::Str (G->VR_RELOAD_MAGCLASS_));
		// r.vr_ammo_wid = w;
		Ent (r).set (&qfields::vr_ammo_wid, w);
		// r.vr_ammo_aid = aid;
		Ent (r).set (&qfields::vr_ammo_aid, aid);
		// r.vr_ammo_count = min(size, have); // (its own size: AD support, the Plasma Gun's cell holds fewer)
		F(OFS_RETURN) = qbi::min_(size, have);
		Ent (r).set (&qfields::vr_ammo_count, F(OFS_RETURN));
		// setorigin(r, top);
		QBUILTIN(qb::setorigin, r, top);
		// VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, r.vr_ammo_count);
		qc::VR_AmmoUtil_DelAmmoCountByAmmoId(G->self.ofs (), aid, E(r)->vr_ammo_count);
		// vr_reload_by_pouch = TRUE;
		G->vr_reload_by_pouch = G->TRUE_;
		// VR_Reload_SeatMagInto(xHand, r, FALSE);
		qc::VR_Reload_SeatMagInto(xHand, r, G->cVR_OffHand);
		// vr_reload_by_pouch = FALSE;
		G->vr_reload_by_pouch = G->cVR_OffHand;
		// return;
		return;
	}
	// float n = ssg ? min(room, have) : (widow ? min(min(room, have), max(1, rint(cvar_hget(cvarh_vr_ad_widowmaker_handful)))) : 1);
	if (ssg != 0.0f)
	{
		t6 = qbi::min_(room, have);
		ternary_77530 = t6;
	}
	else
	{
		if (widow != 0.0f)
		{
			t6 = qbi::min_(room, have);
			F(OFS_RETURN) = qbi::rint(qbi::cvar_hget(G->cvarh_vr_ad_widowmaker_handful));
			t6 = qbi::min_(t6, qbi::max_(1.0f, F(OFS_RETURN)));
			ternary_77531 = t6;
		}
		else
		{
			ternary_77531 = 1.0f;
		}
		ternary_77530 = ternary_77531;
	}
	n = ternary_77530;
	// VR_AmmoUtil_DelAmmoCountByAmmoId(self, aid, n);
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId(G->self.ofs (), aid, n);
	// VRSetEntWeaponClip(self, xHand, clip + n);
	qc::VRSetEntWeaponClip(G->self.ofs (), xHand, clip + n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// VR_Reload_ShellsIn(self, VRGetGunChannel(xHand), n);
	qc::VR_Reload_ShellsIn(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), n);
	// VR_Reload_Haptic(self, xHand, 0.08, 70, 0.7);
	qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.0799999982f, 70.0f, 0.699999988f);
	// if(ssg)
	if (ssg != 0.0f)
	{
		// self.vr_ssg_loaded = time;
		self.set (&qfields::vr_ssg_loaded, G->time);
	}
	// entity t = spawn(); // (only for the model's index: never sent)
	t = QBUILTINI(qb::spawn);
	// setmodel(t, n >= 2 ? VR_RELOAD_PAIR : VR_RELOAD_SHELL);
	if (n >= 2.0f)
	{
		ternary_77533 = G->VR_RELOAD_PAIR_;
	}
	else
	{
		ternary_77533 = G->VR_RELOAD_SHELL_;
	}
	QBUILTIN(qb::setmodel, t, ternary_77533);
	// collectfx(VRGetOtherHand(xHand), world, QVR_CFX_INTO_GUN, t.modelindex, top, vectoangles(self.ammopouchz * -1));
	t11 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	QBUILTIN(qb::vectoangles, self->ammopouchz * -1.0f);
	QBUILTIN(qb::collectfx, t11, G->world, G->QVR_CFX_INTO_GUN_, E(t)->modelindex, top, QV(OFS_RETURN));
	// remove(t);
	QBUILTIN(qb::remove, t);
	// VR_Anim_Event(self, "rounds_in", xHand, "from the pouch"); // (the animation recorder's: vr_animrec.cpp)
	qc::VR_Anim_Event(G->self.ofs (), QSTR(54803, "rounds_in"), xHand, QSTR(54827, "from the pouch"));
	// clip + n, size, VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid)));
	t10 = clip + n;
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
	qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54828, "%g into the gun (hand %g) from the pouch: its magazine %g of..."), n, xHand, t10, size, F(OFS_RETURN))));
	// if(clip + n >= size)
	if ((clip + n) >= size)
	{
		// VR_Reload_Sound(self, CHAN_AUTO, "vr/reload_full.wav", 1);
		qc::VR_Reload_Sound(G->self.ofs (), G->cVR_OffHand, QSTR(54708, "vr/reload_full.wav"), 1.0f);
		// VR_Reload_Haptic(self, xHand, 0.14, 50, 0.9);
		qc::VR_Reload_Haptic(G->self.ofs (), xHand, 0.140000001f, 50.0f, 0.899999976f);
		// VR_Reload_Log("the gun is full now");
		qc::VR_Reload_Log(QSTR(54807, "the gun is full now"));
	}
	// };
}

// vr_reload.qc:3278
float VR_Reload_PropAmmoFor (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropAmmoFor, 3);
	int t1 = I(80216); // (read before written on a path: the VM's slot)
	int t0;
	// if(g.classname != "thrown_weapon" || !g.weaponinst || !VR_Reload_ManualForInst(g.weapon, g.weaponinst))
	t0 = QI(QCPP_SNE(E(g_)->classname, QSTR(53762, "thrown_weapon")));
	if (!t0)
	{
		t1 = QI(QCPP_ENOT(E(g_)->weaponinst));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(!qc::VR_Reload_ManualForInst(E(g_)->weapon, QI(E(g_)->weaponinst.bits ())));
	}
	if (QF(t0) || QF(t1))
	{
		// return -1;
		return -1.0f;
	}
	// return WeaponIdToAmmoId(g.weapon, g.weaponflags);
	return qc::WeaponIdToAmmoId(E(g_)->weapon, E(g_)->weaponflags);
}

// vr_reload.qc:3288
float VR_Reload_PropTakes (int g_, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropTakes, 3);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float w, ternary, t0;
	bool t2;
	// float w = g.weapon;
	w = E(g_)->weapon;
	// if(VR_Reload_PropAmmoFor(g) != r.vr_ammo_aid || r.vr_ammo_front != (VR_Reload_IsFront(w) ? w : 0))
	F(OFS_RETURN) = qc::VR_Reload_PropAmmoFor(g_);
	t0 = F(OFS_RETURN) != E(r)->vr_ammo_aid;
	if (!QI(t0))
	{
		t1 = E(r)->vr_ammo_front;
		t2 = qc::VR_Reload_IsFront(w) != 0.0f;
		if (t2)
		{
			ternary = w;
		}
		else
		{
			ternary = 0.0f;
		}
		t1 = t1 != ternary;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(r.vr_ammo_wid)
	if (E(r)->vr_ammo_wid != 0.0f)
	{
		// return r.vr_ammo_wid == w;
		return E(r)->vr_ammo_wid == w;
	}
	// return !VR_Reload_UsesMag(w);
	t0 = !qc::VR_Reload_UsesMag(w);
	return t0;
}

// vr_reload.qc:3304
float VR_Reload_PropRoom (int g_, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropRoom, 4);
	float t1 = F(80216); // (read before written on a path: the VM's slot)
	float w, t0;
	// float w = g.weapon;
	w = E(g_)->weapon;
	// if(r.vr_ammo_wid)
	if (E(r)->vr_ammo_wid != 0.0f)
	{
		// return (g.weaponflags & QVR_WPNFLAG_NOMAG) != 0;
		return (float)((int)E(g_)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f;
	}
	// if(w == WID_REVOLVER)
	if (w == 31.0f)
	{
		// return FALSE; // (the heavy revolver lies shut: its cylinder swings out in the hand)
		return 0.0f;
	}
	// if(w == WID_SUPER_SHOTGUN && !(g.weaponflags & QVR_WPNFLAG_SSG_OPEN) && !AD_Widowmaker(g.weaponinst))
	t0 = w == 5.0f;
	if (QI(t0))
	{
		t1 = !(float)((int)E(g_)->weaponflags & (int)G->FL_MONSTER_);
	}
	if ((t0 && t1) && !qc::AD_Widowmaker(QI(E(g_)->weaponinst.bits ())))
	{
		// return FALSE;
		return 0.0f;
	}
	// return g.weaponinst.wi_clip < VR_ClipSizeOf(w, g.weaponinst);
	t0 = E(E(g_)->weaponinst)->wi_clip;
	t0 = t0 < qc::VR_ClipSizeOf(w, QI(E(g_)->weaponinst.bits ()));
	return t0;
}

// vr_reload.qc:3325
float VR_Reload_PropLies (int g_, int r, float xLoose)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropLies, 3);
	float t1 = F(80216); // (read before written on a path: the VM's slot)
	float most, ternary, t0;
	glm::vec3 v0;
	// if(r.vr_ammo_front == WID_PROXIMITY_GUN || (!r.vr_ammo_front && !xLoose))
	t0 = E(r)->vr_ammo_front == 9.0f;
	if (!QI(t0))
	{
		t1 = (!E(r)->vr_ammo_front) && (!xLoose);
	}
	if (t0 || t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float most = cvar_hget(cvarh_vr_reload_contact_angle);
	most = qbi::cvar_hget(G->cvarh_vr_reload_contact_angle);
	// if(r.vr_ammo_front)
	if (E(r)->vr_ammo_front != 0.0f)
	{
		// most = xLoose ? max(most, cvar_hget(cvarh_vr_reload_front_angle)) : cvar_hget(cvarh_vr_reload_front_angle);
		if (xLoose != 0.0f)
		{
			t0 = qbi::max_(most, qbi::cvar_hget(G->cvarh_vr_reload_front_angle));
			ternary = t0;
		}
		else
		{
			ternary = qbi::cvar_hget(G->cvarh_vr_reload_front_angle);
		}
		most = ternary;
	}
	// most = max(0, min(89, most));
	F(OFS_RETURN) = qbi::min_(89.0f, most);
	most = qbi::max_(0.0f, F(OFS_RETURN));
	// return VR_Reload_RoundAxis(r) * normalize(g.loadportaxis) >= cos(most * 0.0174533);
	QSETV(OFS_RETURN, qc::VR_Reload_RoundAxis(r));
	v0 = QV(OFS_RETURN);
	t0 = qdot(v0, qbi::normalize(E(g_)->loadportaxis));
	t0 = t0 >= qbi::cos(most * 0.0174532998f);
	return t0;
}

// vr_reload.qc:3345
void VR_Reload_PropSlide (int g_, int r, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropSlide, 3);
	// if(r.vr_ammo_wid)
	if (E(r)->vr_ammo_wid != 0.0f)
	{
		// return;
		return;
	}
	// collectfx(xHand, g, QVR_CFX_INTO_PROP, r.modelindex, r.origin, r.angles);
	QBUILTIN(qb::collectfx, xHand, g_, G->QVR_CFX_INTO_PROP_, E(r)->modelindex, E(r)->origin, E(r)->angles);
	// };
}

// vr_reload.qc:3356
float VR_Reload_IntoProp (int g_, int r, int xBy, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_IntoProp, 3);
	float w, n, clip, t0;
	int how, ternary;
	// float w = g.weapon;
	w = E(g_)->weapon;
	// float n = r.vr_ammo_count;
	n = E(r)->vr_ammo_count;
	// string how = xBy ? "from a hand" : "a loose round by contact";
	if (xBy)
	{
		ternary = QSTR(54829, "from a hand");
	}
	else
	{
		ternary = QSTR(54830, "a loose round by contact");
	}
	how = ternary;
	// if(r.vr_ammo_wid)
	t0 = E(r)->vr_ammo_wid != 0.0f;
	if (QI(t0))
	{
		// n = min(n, VR_ClipSizeOf(w, g.weaponinst));
		F(OFS_RETURN) = qc::VR_ClipSizeOf(w, QI(E(g_)->weaponinst.bits ()));
		n = qbi::min_(n, F(OFS_RETURN));
		// if(xBy && r.vr_ammo_count > n)
		if (xBy)
		{
			t0 = E(r)->vr_ammo_count > n;
		}
		if (QF(xBy) && t0)
		{
			// VR_AmmoUtil_AddAmmoCountByAmmoId(xBy, r.vr_ammo_aid, r.vr_ammo_count - n);
			qc::VR_AmmoUtil_AddAmmoCountByAmmoId(xBy, E(r)->vr_ammo_aid, E(r)->vr_ammo_count - n);
		}
		// g.weaponinst.wi_clip = n;
		Ent (E(g_)->weaponinst).set (&qfields::wi_clip, n);
		// g.weaponflags = g.weaponflags - (g.weaponflags & QVR_WPNFLAG_NOMAG);
		t0 = E(g_)->weaponflags - (float)((int)E(g_)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		Ent (g_).set (&qfields::weaponflags, t0);
		// VR_Reload_Sound(g, CHAN_AUTO, "vr/reload_mag_in.wav", 1);
		qc::VR_Reload_Sound(g_, G->cVR_OffHand, QSTR(54700, "vr/reload_mag_in.wav"), 1.0f);
		// VR_Reload_Log(sprintf("%s seated in the %s lying about (%s): it holds %g", VR_Reload_Desc(r), g.netname, how, n));
		I(OFS_RETURN) = qc::VR_Reload_Desc(r);
		qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54831, "%s seated in the %s lying about (%s): it holds %g"), F(OFS_RETURN), E(g_)->netname.bits (), how, n)));
		// r.vr_ammo_count = 0;
		Ent (r).set (&qfields::vr_ammo_count, 0.0f);
		// else
		// float clip = g.weaponinst.wi_clip;
	}
	else
	{
		clip = E(E(g_)->weaponinst)->wi_clip;
		// n = min(n, VR_ClipSizeOf(w, g.weaponinst) - clip);
		t0 = qc::VR_ClipSizeOf(w, QI(E(g_)->weaponinst.bits ())) - clip;
		n = qbi::min_(n, t0);
		// g.weaponinst.wi_clip = clip + n;
		Ent (E(g_)->weaponinst).set (&qfields::wi_clip, clip + n);
		// r.vr_ammo_count = r.vr_ammo_count - n;
		Ent (r).set (&qfields::vr_ammo_count, E(r)->vr_ammo_count - n);
		// VR_Reload_ShellsIn(g, CHAN_AUTO, n);
		qc::VR_Reload_ShellsIn(g_, G->cVR_OffHand, n);
		// VR_Reload_Log(sprintf("%g into the %s lying about (%s): its magazine %g of %g", n, g.netname, how, clip + n,
		t0 = clip + n;
		// VR_ClipSizeOf(w, g.weaponinst)));
		F(OFS_RETURN) = qc::VR_ClipSizeOf(w, QI(E(g_)->weaponinst.bits ()));
		qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54832, "%g into the %s lying about (%s): its magazine %g of %g"), n, E(g_)->netname.bits (), how, t0, F(OFS_RETURN))));
		// if(clip + n >= VR_ClipSizeOf(w, g.weaponinst))
		t0 = clip + n;
		t0 = t0 >= qc::VR_ClipSizeOf(w, QI(E(g_)->weaponinst.bits ()));
		if (QI(t0))
		{
			// VR_Reload_Sound(g, CHAN_AUTO, "vr/reload_full.wav", 1);
			qc::VR_Reload_Sound(g_, G->cVR_OffHand, QSTR(54708, "vr/reload_full.wav"), 1.0f);
		}
		// if(xBy)
	}
	if (xBy)
	{
		// VR_Reload_Haptic(xBy, xHand, 0.06, 150, 0.9); // (the round pushed home)
		qc::VR_Reload_Haptic(xBy, xHand, 0.0599999987f, 150.0f, 0.899999976f);
	}
	// if(r.vr_ammo_count > 0)
	if (E(r)->vr_ammo_count > 0.0f)
	{
		// VR_Reload_SetModel(r); // (a pair's other shell, still in the fingers, or lying)
		qc::VR_Reload_SetModel(r);
		// VR_Reload_PropSlide(g, r, xHand);
		qc::VR_Reload_PropSlide(g_, r, xHand);
		// return FALSE;
		return 0.0f;
	}
	// VR_Reload_PropSlide(g, r, xHand);
	qc::VR_Reload_PropSlide(g_, r, xHand);
	// if(xBy)
	if (xBy)
	{
		// VR_Hand_Release(xBy, xHand, "reload");
		qc::VR_Hand_Release(xBy, xHand, QSTR(54733, "reload"));
		// r.carry_player = world;
		Ent (r).set (&qfields::carry_player, G->world);
	}
	// remove(r);
	QBUILTIN(qb::remove, r);
	// return TRUE;
	return G->TRUE_;
}

// vr_reload.qc:3413
void VR_Reload_PropRound (int g_, int r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropRound, 4);
	float t1 = F(77512); // (read before written on a path: the VM's slot)
	float radius, within, d, hand, lenient, side;
	int p, t0;
	glm::vec3 port, v0;
	// vector port = g.loadportpos;
	port = E(g_)->loadportpos;
	// float radius = VR_Reload_PortRadiusOf(g.weapon, g.weaponinst);
	radius = qc::VR_Reload_PortRadiusOf(E(g_)->weapon, QI(E(g_)->weaponinst.bits ()));
	// float within = radius + VR_Reload_MagRadius(r.vr_ammo_wid);
	within = radius + qc::VR_Reload_MagRadius(E(r)->vr_ammo_wid);
	// if(r.carry_player)
	if (E(r)->carry_player)
	{
		// entity p = r.carry_player;
		p = E(r)->carry_player.ofs ();
		// float hand = -1;
		hand = -1.0f;
		// if(VR_Carry_Held(p, cVR_MainHand) == r)
		t0 = QI(qc::VR_Carry_Held(p, G->TRUE_) == r);
		if (t0)
		{
			// hand = cVR_MainHand;
			hand = G->TRUE_;
			// else if(VR_Carry_Held(p, cVR_OffHand) == r)
		}
		else
		{
			t0 = QI(qc::VR_Carry_Held(p, G->cVR_OffHand) == r);
			if (t0)
			{
				// hand = cVR_OffHand;
				hand = G->cVR_OffHand;
			}
			// if(hand < 0 || !p.ishuman || p.health <= 0 || !VR_Reload_PropTakes(g, r))
		}
		t0 = QI(hand < 0.0f);
		if (!t0)
		{
			t1 = !E(p)->ishuman;
		}
		t0 = QI(QF(t0) || t1);
		if (!t0)
		{
			t1 = E(p)->health <= 0.0f;
		}
		t0 = QI(QF(t0) || t1);
		if (!t0)
		{
			t1 = !qc::VR_Reload_PropTakes(g_, r);
		}
		if (QF(t0) || t1)
		{
			// return;
			return;
		}
		// d = vlen(VR_Reload_RoundRef(r) - port);
		d = qbi::vlen(qc::VR_Reload_RoundRef(r) - port);
		// if(d > within)
		if (d > within)
		{
			// if(r.vr_ammo_tapped == g)
			if (E(r)->vr_ammo_tapped.ofs () == g_)
			{
				// r.vr_ammo_tapped = world;
				Ent (r).set (&qfields::vr_ammo_tapped, G->world);
			}
			// return;
			return;
		}
		// if(!VR_Reload_PropRoom(g, r) || !VR_Reload_PropLies(g, r, FALSE))
		t0 = QI(!qc::VR_Reload_PropRoom(g_, r));
		if (!t0)
		{
			t1 = !qc::VR_Reload_PropLies(g_, r, G->cVR_OffHand);
		}
		if (QF(t0) || t1)
		{
			// if(r.vr_ammo_tapped != g)
			if (E(r)->vr_ammo_tapped.ofs () != g_)
			{
				// r.vr_ammo_tapped = g;
				Ent (r).set (&qfields::vr_ammo_tapped, Ent (g_));
				// VR_Reload_Haptic(p, hand, 0.06, 40, 0.6);
				qc::VR_Reload_Haptic(p, hand, 0.0599999987f, 40.0f, 0.600000024f);
				// VR_Reload_Sound(g, CHAN_AUTO, "vr/reload_blocked.wav", 1);
				qc::VR_Reload_Sound(g_, G->cVR_OffHand, QSTR(54707, "vr/reload_blocked.wav"), 1.0f);
				// "round)", VR_Reload_Desc(r), g.netname));
				I(OFS_RETURN) = qc::VR_Reload_Desc(r);
				qc::VR_Reload_Log(QI(QBUILTINF(qb::sprintf, QSTR(54833, "%s held at the %s lying about: it can't take it (full, shut,..."), F(OFS_RETURN), E(g_)->netname.bits ())));
			}
			// return;
			return;
		}
		// VR_Reload_IntoProp(g, r, p, hand);
		qc::VR_Reload_IntoProp(g_, r, p, hand);
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_reload_contact) || r.fg_state == 1 ||
	t0 = QI(!qbi::cvar_hget(G->cvarh_vr_reload_contact));
	if (!t0)
	{
		t1 = E(r)->fg_state == 1.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// time < r.vr_ammo_fresh_at + max(0, cvar_hget(cvarh_vr_reload_eject_cooldown)))
		t1 = E(r)->vr_ammo_fresh_at;
		t1 = t1 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_eject_cooldown));
		t1 = G->time < t1;
	}
	if (QF(t0) || t1)
	{
		// return; // (just out of a held gun: not into one lying under it at once)
		return;
	}
	// if(VR_Reload_PropAmmoFor(g) != r.vr_ammo_aid)
	F(OFS_RETURN) = qc::VR_Reload_PropAmmoFor(g_);
	if (F(OFS_RETURN) != E(r)->vr_ammo_aid)
	{
		// return; // (the wrong ammo: VR_Reload_PropTakes below would say no; skips the distance work)
		return;
	}
	// float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
	t0 = QI(qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_contact_leniency)));
	t0 = QI(QF(t0) * qc::VRMetersToUnits());
	lenient = QF(t0) / 100.0f;
	// d = VR_Reload_LooseDist(r, port);
	d = qc::VR_Reload_LooseDist(r, port);
	// float side = (VR_Reload_RoundRef(r) - port) * g.loadportface;
	v0 = qc::VR_Reload_RoundRef(r) - port;
	side = qdot(v0, E(g_)->loadportface);
	// if(d <= within + 2 * lenient && side >= -0.5 * radius && VR_Reload_PropTakes(g, r) && VR_Reload_PropRoom(g, r) &&
	t0 = QI(d <= (within + (2.0f * lenient)));
	if (t0)
	{
		t1 = side >= (-0.5f * radius);
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_Reload_PropTakes(g_, r);
	}
	t0 = QI(QF(t0) && F(OFS_RETURN));
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_Reload_PropRoom(g_, r);
	}
	t0 = QI(QF(t0) && F(OFS_RETURN));
	if (t0)
	{
		// VR_Reload_PropLies(g, r, TRUE))
		F(OFS_RETURN) = qc::VR_Reload_PropLies(g_, r, G->TRUE_);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// r.vr_ammo_passgun = g; // (through its collision, which may cover the port: the engine's preSolve)
		Ent (r).set (&qfields::vr_ammo_passgun, Ent (g_));
		// if(d <= within + lenient)
		if (d <= (within + lenient))
		{
			// VR_Reload_IntoProp(g, r, world, 0);
			qc::VR_Reload_IntoProp(g_, r, G->world.ofs (), 0.0f);
		}
		// };
	}
}

// vr_reload.qc:3484
void VR_Reload_PropsFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_PropsFrame, 2);
	float t1 = F(80216); // (read before written on a path: the VM's slot)
	float open, ssgOpen, ternary, t0;
	int r, g_, nextGun, next;
	// if(vr_reload_props_time == time)
	if (G->vr_reload_props_time == G->time)
	{
		// return;
		return;
	}
	// vr_reload_props_time = time;
	G->vr_reload_props_time = G->time;
	// entity r = VR_Reload_NextRound(world);
	r = qc::VR_Reload_NextRound(G->world.ofs ());
	// if(!r || !VR_Reload_Immersive())
	t0 = QCPP_ENOT(r);
	if (!QI(t0))
	{
		t1 = !qc::VR_Reload_Immersive();
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// while(r)
	for (;;)
	{
		frame.loop (1);
		if (!r) break;
		// r.vr_ammo_passgun = world; // (set again below while it is at one)
		Ent (r).set (&qfields::vr_ammo_passgun, G->world);
		// r = VR_Reload_NextRound(r);
		r = qc::VR_Reload_NextRound(r);
	}
	// }
	// float open = cvar_hget(cvarh_vr_reload_ssg_open_angle);
	open = qbi::cvar_hget(G->cvarh_vr_reload_ssg_open_angle);
	// entity g = find(world, classname, "thrown_weapon");
	g_ = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(g)
	for (;;)
	{
		frame.loop (1);
		if (!g_) break;
		// entity nextGun = find(g, classname, "thrown_weapon");
		nextGun = QBUILTINI(qb::find, g_, fld::classname, QSTR(53762, "thrown_weapon"));
		// float ssgOpen = g.weapon == WID_SUPER_SHOTGUN && (g.weaponflags & QVR_WPNFLAG_SSG_OPEN);
		t0 = E(g_)->weapon == 5.0f;
		if (QI(t0))
		{
			t1 = (float)((int)E(g_)->weaponflags & (int)G->FL_MONSTER_);
		}
		ssgOpen = t0 && t1;
		// if(VR_Reload_PropAmmoFor(g) >= 0 && loadportof(g, ssgOpen ? open : 0))
		t0 = qc::VR_Reload_PropAmmoFor(g_) >= 0.0f;
		if (QI(t0))
		{
			t1 = ssgOpen != 0.0f;
			if (QI(t1))
			{
				ternary = open;
			}
			else
			{
				ternary = 0.0f;
			}
			QBUILTIN(qb::loadportof, g_, ternary);
		}
		if (t0 && F(OFS_RETURN))
		{
			// r = VR_Reload_NextRound(world);
			r = qc::VR_Reload_NextRound(G->world.ofs ());
			// while(r)
			for (;;)
			{
				frame.loop (1);
				if (!r) break;
				// entity next = VR_Reload_NextRound(r);
				next = qc::VR_Reload_NextRound(r);
				// VR_Reload_PropRound(g, r);
				qc::VR_Reload_PropRound(g_, r);
				// r = next;
				r = next;
			}
			// }
		}
		// g = nextGun;
		g_ = nextGun;
	}
	// }
	// };
}

// vr_reload.qc:3523
void VR_Reload_LevelEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_LevelEnd, 1);
	float h, hand, ternary;
	int r;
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
		// entity r = VR_Carry_Held(self, hand);
		r = qc::VR_Carry_Held(G->self.ofs (), hand);
		// if(r != world && VR_Reload_IsRound(r))
		if (r != G->world.ofs () && qc::VR_Reload_IsRound(r))
		{
			// VR_Reload_Refund(self, r, hand);
			qc::VR_Reload_Refund(G->self.ofs (), r, hand);
		}
		// }
		h = h + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Reload_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Precache ();
	QCPP_DONEG();
}
void VR_Reload_Immersive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_Immersive ();
}
void VR_Reload_ImmersiveFor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_ImmersiveFor (F(OFS_PARM0));
}
void VR_Reload_ImmersiveForInst ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_ImmersiveForInst (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_UsesMag ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_UsesMag (F(OFS_PARM0));
}
void VR_Reload_IsFront ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_IsFront (F(OFS_PARM0));
}
void VR_Reload_ManualForInst ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_ManualForInst (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_ManualFor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_ManualFor (F(OFS_PARM0));
}
void VR_Reload_ManualInHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_ManualInHand (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_SsgIsOpen ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_SsgIsOpen (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_SsgBreaks ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_SsgBreaks (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_SsgSpentOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_SsgSpentOf (F(OFS_PARM0));
}
void VR_Reload_SsgFired ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SsgFired (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_MagModel ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_MagModel (F(OFS_PARM0));
}
void VR_Reload_MagIn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_MagIn (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_AmmoFor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_AmmoFor (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_AmmoByMag ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_AmmoByMag (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_KindAid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_KindAid (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Reload_GunTakesAid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_GunTakesAid (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Reload_TakeKind ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TakeKind (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_PouchLeftHalf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchLeftHalf (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Reload_HasMagBox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_HasMagBox (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_MagBoxPos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagBoxPos (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_MagBoxUp ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagBoxUp (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_MagDist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_MagDist (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
}
void VR_Reload_MagLineDist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_MagLineDist (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
}
void VR_Reload_Haptic ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Haptic (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Reload_Sound ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Sound (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Reload_ShellInSound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_ShellInSound ();
}
void VR_Reload_SecondShellThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SecondShellThink ();
	QCPP_DONEG();
}
void VR_Reload_ShellsIn ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_ShellsIn (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Reload_Log ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Log (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_AmmoChanged ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_AmmoChanged (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_IsRound ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_IsRound (I(OFS_PARM0));
}
void VR_Reload_MagEmpty ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_MagEmpty (I(OFS_PARM0));
}
void VR_Reload_NextRound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_NextRound (I(OFS_PARM0));
}
void VR_Reload_Desc ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_Desc (I(OFS_PARM0));
}
void VR_Reload_AtPouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_AtPouch (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_MagNailFrame ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_MagNailFrame (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_SetModel ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SetModel (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_IsSpentMag ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_IsSpentMag (I(OFS_PARM0));
}
void VR_Reload_RefundFits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_RefundFits (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_Refund ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_Refund (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Reload_RoundUse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_RoundUse ();
	QCPP_DONEG();
}
void VR_Reload_Impact ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Impact (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_Lose ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Lose (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_CellSparks ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_CellSparks (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Reload_SmokerName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_SmokerName (I(OFS_PARM0));
}
void VR_Reload_CellSpent ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_CellSpent (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_CellSmoke ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_CellSmoke (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_RoundThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_RoundThink ();
	QCPP_DONEG();
}
void VR_Reload_MakeRoom ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MakeRoom ();
	QCPP_DONEG();
}
void VR_Reload_RoundBoom ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_RoundBoom ();
	QCPP_DONEG();
}
void VR_Reload_MakeRound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_MakeRound (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4));
}
void VR_Reload_MarkFresh ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MarkFresh (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_SeatedMagAngles ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_SeatedMagAngles (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_MagOutWay ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagOutWay (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_MagFly ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MagFly (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), QV(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Reload_Eject ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_Eject (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
}
void VR_Reload_MagOutVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagOutVel (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_MagOutRelease ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MagOutRelease (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Reload_MagOutStart ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MagOutStart (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Reload_EjectOut ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_EjectOut (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Reload_MagOutFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MagOutFrame ();
	QCPP_DONEG();
}
void VR_Reload_SeatMagInto ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SeatMagInto (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Reload_SeatMag ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SeatMag (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_PortRadius ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PortRadius (F(OFS_PARM0));
}
void VR_Reload_PortRadiusOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PortRadiusOf (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_PortRadiusIn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PortRadiusIn (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_MagRadius ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_MagRadius (F(OFS_PARM0));
}
void VR_Reload_MagRef ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_MagRef (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_MagFits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_MagFits (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_Reload_MagAtWell ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_MagAtWell (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_KindOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_KindOf (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_Corded ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_Corded (F(OFS_PARM0));
}
void VR_Reload_PlayerFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_PlayerFrame ();
	QCPP_DONEG();
}
void VR_Reload_PouchKind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchKind (F(OFS_PARM0));
}
void VR_Reload_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Take (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_LetGo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_LetGo (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_IsAmmoBox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_IsAmmoBox (I(OFS_PARM0));
}
void VR_Reload_PouchTakesBox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchTakesBox (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_HitFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_HitFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_SnapRate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_SnapRate (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Reload_MagFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MagFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_SsgSetToggled ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SsgSetToggled (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_SsgBreak ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SsgBreak (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Reload_SsgClose ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SsgClose (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Reload_SsgHit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_SsgHit (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_SsgFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SsgFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_GrabCandidate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_GrabCandidate (F(OFS_PARM0));
}
void VR_Reload_SsgFrameWhere ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SsgFrameWhere (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_HandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_HandFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_RoundRef ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_RoundRef (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_FrontFits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_FrontFits (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_FrontLiesWithin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_FrontLiesWithin (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Reload_FrontLies ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_FrontLies (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_LoadInto ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_LoadInto (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Reload_Load ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_Load (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_HeldFrame ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_HeldFrame (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_RoundAxis ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_RoundAxis (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_LooseFits ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_LooseFits (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_LooseDist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_LooseDist (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Reload_FreshLeft ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_FreshLeft (I(OFS_PARM0));
}
void VR_Reload_LooseFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_LooseFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_PouchDist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchDist (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Reload_PouchCatchFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_PouchCatchFrame ();
	QCPP_DONEG();
}
void VR_Reload_PouchOn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchOn (F(OFS_PARM0));
}
void VR_Reload_PouchContact ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchContact (F(OFS_PARM0));
}
void VR_Reload_PouchMagCount ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchMagCount (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_PouchMagTop ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_PouchMagTop (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_PouchMagDist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchMagDist (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
}
void VR_Reload_PouchReach ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchReach (F(OFS_PARM0));
}
void VR_Reload_PouchNearHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchNearHand ();
}
void VR_Reload_PouchCos ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PouchCos (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Reload_PouchFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_PouchFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_PropAmmoFor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PropAmmoFor (I(OFS_PARM0));
}
void VR_Reload_PropTakes ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PropTakes (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_PropRoom ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PropRoom (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Reload_PropLies ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_PropLies (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_Reload_PropSlide ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_PropSlide (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Reload_IntoProp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_IntoProp (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void VR_Reload_PropRound ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_PropRound (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_PropsFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_PropsFrame ();
	QCPP_DONEG();
}
void VR_Reload_LevelEnd ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_LevelEnd ();
	QCPP_DONEG();
}
} // namespace qct
