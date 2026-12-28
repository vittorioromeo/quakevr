// vr_ad_bridge_test.cpp -- the game code of QuakeC's vr_ad_bridge_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// Tests (QVR_TESTS: not in a release, QVR_NO_TESTS), but for AD_HasMelee, AD_HasMissile and AD_IsBoss, which the
// release keeps (Show Melee Arcs, Show Aim Cones).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_misc.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_ad_bridge_test.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
#ifdef QVR_TESTS
constexpr int classname = 28;
constexpr int wi_adup = 716;
#endif
} // namespace fld
namespace qb
{
#ifdef QVR_TESTS
#endif
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_Test = 19484;
constexpr int AD_TestWaiting = 19485;
constexpr int AD_HasMelee = 19486;
constexpr int AD_HasMissile = 19487;
constexpr int AD_IsBoss = 19488;
constexpr int AD_TestWake = 19489;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm adtest_ad_s_pellets_g_shadow {70407}; // "adtest: AD's pellets %g, Shadow Axe x%g\n"
constexpr game::StrImm adtest_camera_s_started_at_v {70398}; // "adtest: camera %s started at %v\n"
constexpr game::StrImm adtest_cinematic_g_active_g_player {70409}; // "adtest: cinematic %g active %g player movetype %g solid %..."
constexpr game::StrImm adtest_no_misc_camera_with_a {70397}; // "adtest: no misc_camera with a targetname here\n"
constexpr game::StrImm adtest_owned_shotgun_g_nailgun_g {70405}; // "adtest: owned shotgun %g nailgun %g rocket launcher %g ax..."
constexpr game::StrImm adtest_plasma_gun_s_shot_sound {70408}; // "adtest: Plasma Gun's shot sound %s (AD's data mounted %g)\n"
constexpr game::StrImm adtest_s_fired_g_projectiles_reserve {70406}; // "adtest: %s fired %g projectiles; reserve shells %g -> %g,..."
constexpr game::StrImm adtest_s_s_put_at_v {70399}; // "adtest: %s (%s) put at %v\n"
constexpr game::StrImm adtest_slots_after_g_g_g {70404}; // "adtest: slots after %g %g | %g %g %g "
constexpr game::StrImm adtest_slots_before_g_g_g {70402}; // "adtest: slots before %g %g | %g %g %g "
constexpr game::StrImm adtest_upgrades_main_hand_s_g {70400}; // "adtest: upgrades: main hand %s (%g), off hand %s (%g), "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g_g_g_nl {70403}; // "%g %g %g\n"
constexpr game::StrImm misc_camera {68503}; // "misc_camera"
constexpr game::StrImm packed_with_the_holsters_g_player {70401}; // "packed with the holsters' %g; player's own %g\n"
constexpr game::StrImm plasma_gun {68118}; // "Plasma Gun"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm proj_bullet {67631}; // "proj_bullet"
constexpr game::StrImm weapon_upgrade_ssg {68122}; // "weapon_upgrade_ssg"
constexpr game::StrImm widowmaker {70372}; // "Widowmaker"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

#ifdef QVR_TESTS
// vr_ad_bridge_test.qc:8
void AD_Test (float request)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Test);
	float wid, ternary, shells, cells, before, after, t0, t2, t3, t6;
	int p, cam, oself, oother, oself5, oself_77506, e, ternary_77514, t7;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(request >= 10)
	if (request >= 10.0f)
	{
		// AD_RulesTest(request, p); // (the follow-ups' tests, any map: vr_ad_player.qc)
		qc::AD_RulesTest (request, Ent (p));
		// return;
		return;
	}
	// if(request == 1)
	t0 = request == 1.0f;
	if (QI (t0))
	{
		// entity cam = find(world, classname, "misc_camera");
		cam = bi::find (G->world, fld::classname, qstr::misc_camera).ofs ();
		// while(cam && cam.targetname == "") cam = find(cam, classname, "misc_camera");
		for (;;)
		{
			frame.loop ();
			if (cam)
			{
				t0 = QCPP_SEQ (E (cam)->targetname, qstr::empty);
			}
			t0 = QF (cam) && t0;
			if (!QI (t0))
				break;
			cam = bi::find (Ent (cam), fld::classname, qstr::misc_camera).ofs ();
		}
		// if(!cam || !p)
		if (QCPP_ENOT (cam) || QCPP_ENOT (p))
		{
			// bprint("adtest: no misc_camera with a targetname here\n");
			bi::bprint (qstr::adtest_no_misc_camera_with_a);
			// return;
			return;
		}
		// entity oself = self, oother = other;
		oself = G->self.ofs ();
		oother = G->other.ofs ();
		// self = cam;
		G->self = Ent (cam);
		// other = p;
		G->other = Ent (p);
		// ad_activator = p;
		G->ad_activator = Ent (p);
		// ad_misc_camera_use();
		qc::ad_misc_camera_use (game::self ());
		// self = oself;
		G->self = Ent (oself);
		// other = oother;
		G->other = Ent (oother);
		// bprint(sprintf("adtest: camera %s started at %v\n", cam.targetname, cam.origin));
		bi::bprint (bi::sprintf (qstr::adtest_camera_s_started_at_v, E (cam)->targetname.bits (), E (cam)->origin));
		// return;
		return;
	}
	// if(request == 5)
	if (request == 5.0f)
	{
		// entity oself5 = self;
		oself5 = G->self.ofs ();
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// self.classname = "weapon_upgrade_ssg";
		game::self ().set (&qfields::classname, qstr::weapon_upgrade_ssg);
		// setorigin(self, p.origin + v_forward * 48);
		bi::setorigin (G->self, E (p)->origin + (G->v_forward * 48.0f));
		// weapon_upgrade_ssg();
		qc::weapon_upgrade_ssg (game::self ());
		// bprint(sprintf("adtest: %s (%s) put at %v\n", self.classname, self.netname, self.origin));
		bi::bprint (bi::sprintf (qstr::adtest_s_s_put_at_v,
		                         E (G->self)->classname.bits (),
		                         E (G->self)->netname.bits (),
		                         E (G->self)->origin));
		// self = oself5;
		G->self = Ent (oself5);
		// return;
		return;
	}
	// if(request == 6)
	if (request == 6.0f)
	{
		// bprint(sprintf("adtest: upgrades: main hand %s (%g), off hand %s (%g), ", WeaponIdToWeaponName(VRGetEntWeapon(p, cVR_MainHand)),
		t0 = E (p)->weapon;
		// AD_UpgradeCode(p.weaponinst), WeaponIdToWeaponName(VRGetEntWeapon(p, cVR_OffHand)), AD_UpgradeCode(p.weaponinst2)));
		t2 = qc::WeaponIdToWeaponName (t0 + (E (p)->weapon2 * 0.0f)).bits ();
		t3 = qc::AD_UpgradeCode (E (p)->weaponinst);
		t6 = E (p)->weapon2;
		t7 = QI (qc::WeaponIdToWeaponName ((E (p)->weapon * 0.0f) + t6).bits ());
		F (OFS_RETURN) = qc::AD_UpgradeCode (E (p)->weaponinst2);
		bi::bprint (bi::sprintf (qstr::adtest_upgrades_main_hand_s_g, t2, t3, t7, F (OFS_RETURN)));
		// bprint(sprintf("packed with the holsters' %g; player's own %g\n", AD_PackWeaponUpgrades(p),
		F (OFS_RETURN) = qc::AD_PackWeaponUpgrades (Ent (p));
		// p.ad_moditems & (ad_IT_UPGRADE_AXE | ad_IT_UPGRADE_SSG | ad_IT_UPGRADE_LG)));
		bi::bprint (bi::sprintf (qstr::packed_with_the_holsters_g_player,
		                         F (OFS_RETURN),
		                         (float)((int)E (p)->ad_moditems & (int)4162.0f)));
		// return;
		return;
	}
	// if(request == 8 || request == 9)
	if ((request == 8.0f) || (request == 9.0f))
	{
		// entity os8 = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// SetChangeParms();
			qc::SetChangeParms ();
			// self = os8;
		}
		// bprint(sprintf("adtest: slots before %g %g | %g %g %g ", parm8, parm10, parm11, parm12, parm13));
		bi::bprint (bi::sprintf (qstr::adtest_slots_before_g_g_g, G->parm8, G->parm10, G->parm11, G->parm12, G->parm13));
		// bprint(sprintf("%g %g %g\n", parm14, parm15, parm16));
		bi::bprint (bi::sprintf (qstr::g_g_g_nl, G->parm14, G->parm15, G->parm16));
		// if(request == 8) AD_WorldWeaponKeysWith(ad_IT_NAILGUN | ad_IT_ROCKET_LAUNCHER, ad_IT_SHOTGUN, FALSE);
		if (request == 8.0f)
		{
			qc::AD_WorldWeaponKeysWith (36.0f, qk::IT_SHOTGUN, 0.0f);
			// else AD_WorldWeaponKeysWith(0, 0, TRUE);
		}
		else
		{
			qc::AD_WorldWeaponKeysWith (0.0f, 0.0f, 1.0f);
			// bprint(sprintf("adtest: slots after %g %g | %g %g %g ", parm8, parm10, parm11, parm12, parm13));
		}
		bi::bprint (bi::sprintf (qstr::adtest_slots_after_g_g_g, G->parm8, G->parm10, G->parm11, G->parm12, G->parm13));
		// bprint(sprintf("%g %g %g\n", parm14, parm15, parm16));
		bi::bprint (bi::sprintf (qstr::g_g_g_nl, G->parm14, G->parm15, G->parm16));
		// bprint(sprintf("adtest: owned shotgun %g nailgun %g rocket launcher %g axe %g\n", (parm1 & IT_SHOTGUN) != 0,
		// (parm1 & IT_NAILGUN) != 0, (parm1 & IT_ROCKET_LAUNCHER) != 0, (parm1 & IT_AXE) != 0));
		bi::bprint (bi::sprintf (qstr::adtest_owned_shotgun_g_nailgun_g,
		                         float ((float)((int)G->parm1 & (int)qk::IT_SHOTGUN) != 0.0f),
		                         float ((float)((int)G->parm1 & (int)qk::IT_NAILGUN) != 0.0f),
		                         float ((float)((int)G->parm1 & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f),
		                         float ((float)((int)G->parm1 & (int)qk::IT_AXE) != 0.0f)));
		// return;
		return;
	}
	// if(request == 7)
	if (request == 7.0f)
	{
		// p.ad_moditems = p.ad_moditems | ad_IT_UPGRADE_AXE | ad_IT_UPGRADE_SSG | ad_IT_UPGRADE_LG;
		Ent (p).set (&qfields::ad_moditems,
		             (float)((int)(float)((int)(float)((int)E (p)->ad_moditems | (int)qk::ad_IT_UPGRADE_AXE) |
		                                  (int)qk::ad_IT_UPGRADE_SSG) |
		                     (int)qk::ad_IT_UPGRADE_LG));
		// AD_UpgradesToWeapons(p);
		qc::AD_UpgradesToWeapons (Ent (p));
		// AD_Test(6);
		qc::AD_Test (6.0f);
		// return;
		return;
	}
	// if(request == 3 || request == 4)
	if ((request == 3.0f) || (request == 4.0f))
	{
		// entity oself = self;
		oself_77506 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// float wid = request == 3 ? WID_SUPER_SHOTGUN : WID_LIGHTNING;
		if (request == 3.0f)
		{
			ternary = 5.0f;
		}
		else
		{
			ternary = 11.0f;
		}
		wid = ternary;
		// p.ammo_shells = 50;
		Ent (p).set (&qfields::ammo_shells, 50.0f);
		// p.ammo_cells = 50;
		Ent (p).set (&qfields::ammo_cells, 50.0f);
		// VRGiveEntWeapon(p, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (wid);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, wid, 0.0f, F (OFS_RETURN));
		// p.weaponinst.wi_adup = AD_UpgradeFor(wid); // (that weapon upgraded)
		t2 = E (p)->weaponinst.bits ();
		F (OFS_RETURN) = qc::AD_UpgradeFor (wid);
		t3 = QF (QCPP_ADDRESS (QI (t2), fld::wi_adup, 619433));
		QCPP_STOREP (QI (t3), I (OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		// float shells = p.ammo_shells, cells = p.ammo_cells;
		shells = E (p)->ammo_shells;
		cells = E (p)->ammo_cells;
		// float before = 0, after = 0;
		before = 0.0f;
		after = 0.0f;
		// for(e = nextent(world); e; e = nextent(e)) if(e.classname == "proj_bullet" || e.ad_classtype == ad_CT_PROJ_PLASMA) before++;
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			t2 = QCPP_SEQ (E (e)->classname, qstr::proj_bullet);
			if (!QI (t2))
			{
				t3 = E (e)->ad_classtype == qk::ad_CT_PROJ_PLASMA;
			}
			if (t2 || t3)
			{
				before = before + 1.0f;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// if(request == 3) W_FireSuperShotgun(cVR_MainHand);
		if (request == 3.0f)
		{
			qc::W_FireSuperShotgun (qk::cVR_MainHand);
			// else AD_FirePlasma(cVR_MainHand);
		}
		else
		{
			qc::AD_FirePlasma (game::self (), qk::cVR_MainHand);
			// for(e = nextent(world); e; e = nextent(e)) if(e.classname == "proj_bullet" || e.ad_classtype == ad_CT_PROJ_PLASMA) after++;
		}
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			t2 = QCPP_SEQ (E (e)->classname, qstr::proj_bullet);
			if (!QI (t2))
			{
				t3 = E (e)->ad_classtype == qk::ad_CT_PROJ_PLASMA;
			}
			if (t2 || t3)
			{
				after = after + 1.0f;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// request == 3 ? "Widowmaker" : "Plasma Gun", after - before, shells, p.ammo_shells, cells, p.ammo_cells,
		if (request == 3.0f)
		{
			ternary_77514 = qstr::widowmaker.id ();
		}
		else
		{
			ternary_77514 = qstr::plasma_gun.id ();
		}
		t2 = after - before;
		// VRGetEntWeaponClip(p, cVR_MainHand)));
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
		bi::bprint (bi::sprintf (qstr::adtest_s_fired_g_projectiles_reserve,
		                         ternary_77514,
		                         t2,
		                         shells,
		                         E (p)->ammo_shells,
		                         cells,
		                         E (p)->ammo_cells,
		                         F (OFS_RETURN)));
		// bprint(sprintf("adtest: AD's pellets %g, Shadow Axe x%g\n", AD_Pellets(p), AD_AxeScale(cVR_MainHand)));
		t2 = qc::AD_Pellets (Ent (p));
		bi::bprint (bi::sprintf (qstr::adtest_ad_s_pellets_g_shadow, t2, qc::AD_AxeScale (qk::cVR_MainHand)));
		// if(request == 4)
		if (request == 4.0f)
		{
			// bprint(sprintf("adtest: Plasma Gun's shot sound %s (AD's data mounted %g)\n", AD_PlasmaFireSound(),
			// cvar_hget(cvarh_vr_ad_mounted)));
			t2 = qc::AD_PlasmaFireSound ().bits ();
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
			bi::bprint (bi::sprintf (qstr::adtest_plasma_gun_s_shot_sound, t2, F (OFS_RETURN)));
		}
		// self = oself;
		G->self = Ent (oself_77506);
		// return;
		return;
	}
	// ad_cinematic_running, ad_cam_active, p.movetype, p.solid, p.takedamage, p.origin, p.health));
	bi::bprint (bi::sprintf (qstr::adtest_cinematic_g_active_g_player,
	                         G->ad_cinematic_running,
	                         G->ad_cam_active,
	                         E (p)->movetype,
	                         E (p)->solid,
	                         E (p)->takedamage,
	                         E (p)->origin,
	                         E (p)->health));
	// };
}
#endif

#ifdef QVR_TESTS
// vr_ad_bridge_test.qc:119
float AD_TestWaiting (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TestWaiting);
	// ad_monster_start sets FL_MONSTER before installing the trigger. Its use function
	// identifies a waiting monster even with that flag set. Only ad_monster_spawn
	// replaces the empty model (or developer marker) with the animated monster.
	return qc::AD_Run (e) && (e->use == G->ad_monster_spawn || e->use == G->ad_monster_spawndelay);
}
#endif

// vr_ad_bridge_test.qc:127
float AD_HasMelee (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HasMelee);
	float t0;
	// return AD_Run(e) && e.ad_th_melee;
	t0 = qc::AD_Run (e);
	return t0 && E (e)->ad_th_melee.bits ();
}

// vr_ad_bridge_test.qc:133
float AD_HasMissile (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HasMissile);
	float t0;
	// return AD_Run(e) && e.ad_th_missile;
	t0 = qc::AD_Run (e);
	return t0 && E (e)->ad_th_missile.bits ();
}

// vr_ad_bridge_test.qc:139
float AD_IsBoss (Ent e)
{
	const FnFrame frame (fnum::AD_IsBoss);
	float t0;
	// return AD_Run(e) && e.ad_bossflag;
	t0 = qc::AD_Run (e);
	return t0 && E (e)->ad_bossflag;
}

#ifdef QVR_TESTS
// vr_ad_bridge_test.qc:146
float AD_TestWake (Ent self, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TestWake);
	float t0;
	int t1 = I (86613); // (read before written on a path: the VM's slot)
	// if(!AD_Run(self) || !self.ad_th_run)
	t0 = !qc::AD_Run (self);
	if (!QI (t0))
	{
		t1 = QI (!(self->ad_th_run));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// A spawn delayed by sight, space or the opening of the map still owns its think.
	// Starting the AI now would cancel that spawn and animate the developer marker.
	if (self->think == G->ad_monster_spawn)
		return 0.0f;
	// self.enemy = p;
	self.set (&qfields::enemy, p);
	// ad_FoundTarget();
	qc::ad_FoundTarget (self);
	// return TRUE;
	return 1.0f;
}
#endif
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
#ifdef QVR_TESTS
void AD_Test ()
{
	float* const qg = qcvm->globals;
	qc::AD_Test (F (OFS_PARM0));
	QCPP_DONEG ();
}
void AD_TestWaiting ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_TestWaiting (Ent (I (OFS_PARM0)));
}
#endif
void AD_HasMelee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_HasMelee (Ent (I (OFS_PARM0)));
}
void AD_HasMissile ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_HasMissile (Ent (I (OFS_PARM0)));
}
void AD_IsBoss ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_IsBoss (Ent (I (OFS_PARM0)));
}
#ifdef QVR_TESTS
void AD_TestWake ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_TestWake (game::self (), Ent (I (OFS_PARM0)));
}
#endif
} // namespace qct
