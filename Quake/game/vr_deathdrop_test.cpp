// vr_deathdrop_test.cpp -- the game code of QuakeC's vr_deathdrop_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr_ad.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_deathdrop_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_ddt_uid = 23815;
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DDT_Holster = 9640;
constexpr int VR_DDT_Weapon = 9641;
constexpr int VR_DDT_Flags = 9642;
constexpr int VR_DDT_Arm = 9643;
constexpr int VR_DDT_KillAndCheck = 9644;
constexpr int VR_DeathDropTest_Run = 9645;
constexpr int VR_DeathDropTest_Frame = 9646;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_client_slot_free_for_a {64256}; // "a client slot free for a bot (maxplayers 2 or more)"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm deathdrops {64276}; // "deathdrops"
constexpr game::StrImm deathdrops_s_slot_g_prop_g {64274}; // "deathdrops: %s slot %g: prop %g weapon %g flags %g\n"
constexpr game::StrImm deathmatch_or_coop_a_death_drops {64277}; // "deathmatch or coop (a death drops the weapons)"
constexpr game::StrImm holster_g {55898}; // "holster %g"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_s_from_s_dropped_as {64273}; // "%s: %s from %s dropped as itself, its own record (#%g)"
constexpr game::StrImm s_the_dead_one_s_records {64275}; // "%s: the dead one's records moved to the drops (none left ..."
constexpr game::StrImm s_the_shotgun_from_s_dropped {64272}; // "%s: the shotgun from %s dropped with its magazine (3 roun..."
constexpr game::StrImm the_bot {64278}; // "the bot"
constexpr game::StrImm the_dagger {60243}; // "the dagger"
constexpr game::StrImm the_knight_s_sword {60242}; // "the knight's sword"
constexpr game::StrImm the_main_hand {58470}; // "the main hand"
constexpr game::StrImm the_off_hand {58471}; // "the off hand"
constexpr game::StrImm the_player {64279}; // "the player"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_dm_test {51903}; // "vr_dm_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_deathdrop_test.qc:11
void ArraySet_vr_ddt_uid (float indexs___, float value___)
{
	QCPP_ENTERF (24956);
	// float vr_ddt_uid[8]; // the eight weapons' record ids, by slot (0, 1: the hands; 2..7: the holsters)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_ddt_uid[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_ddt_uid[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_ddt_uid[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_ddt_uid[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_ddt_uid[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_ddt_uid[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_ddt_uid[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_ddt_uid[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_deathdrop_test.qc:11
void ArrayGet_vr_ddt_uid (float __indexg)
{
	QCPP_ENTERF (24957);
	// float vr_ddt_uid[8]; // the eight weapons' record ids, by slot (0, 1: the hands; 2..7: the holsters)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_ddt_uid);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_ddt_uid + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_ddt_uid + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_ddt_uid + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_ddt_uid + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_ddt_uid + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_ddt_uid + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_ddt_uid + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_ddt_uid + 7);
	return;
}


// vr_deathdrop_test.qc:15
float VR_DDT_Holster (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DDT_Holster);
	// if(s == 2) { return QVR_HS_LEFT_SHOULDER_HOLSTER; }
	if (s == 2.0f)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(s == 3) { return QVR_HS_RIGHT_SHOULDER_HOLSTER; }
	if (s == 3.0f)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(s == 4) { return QVR_HS_LEFT_HIP_HOLSTER; }
	if (s == 4.0f)
	{
		return G->AID_LAVA_NAILS_;
	}
	// if(s == 5) { return QVR_HS_RIGHT_HIP_HOLSTER; }
	if (s == 5.0f)
	{
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(s == 6) { return QVR_HS_LEFT_UPPER_HOLSTER; }
	if (s == 6.0f)
	{
		return G->FL_CLIENT_;
	}
	// return QVR_HS_RIGHT_UPPER_HOLSTER;
	return G->QVR_HS_RIGHT_UPPER_HOLSTER_;
}

// vr_deathdrop_test.qc:26
float VR_DDT_Weapon (float s)
{
	const FnFrame frame (fnum::VR_DDT_Weapon);
	float ternary;
	// return s == 6 ? WID_SHOTGUN : WID_SWORD;
	if (s == 6.0f)
	{
		ternary = 4.0f;
		return ternary;
	}
	ternary = 13.0f;
	return ternary;
}

// vr_deathdrop_test.qc:32
float VR_DDT_Flags (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DDT_Flags);
	// if(s >= 6) { return 0; }
	if (s >= 6.0f)
	{
		return 0.0f;
	}
	// if(s == 1) { return VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) | QVR_WPNFLAG_REVGRIP; }
	if (s == 1.0f)
	{
		F (OFS_RETURN) = qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
		return (float)((int)F (OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	// return VR_ADMelee_Flags(VR_SWORDKIND_DAGGER);
	return qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
}

// vr_deathdrop_test.qc:40
void VR_DDT_Arm (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DDT_Arm);
	float s, hs, wid, ternary;
	int oself, r;
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = p;
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SWORD, VR_DDT_Flags(0), 0);
	F (OFS_RETURN) = qc::VR_DDT_Flags (0.0f);
	qc::VRGiveEntWeapon (p, G->TRUE_, 13.0f, F (OFS_RETURN), 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_SWORD, VR_DDT_Flags(1), 0);
	F (OFS_RETURN) = qc::VR_DDT_Flags (1.0f);
	qc::VRGiveEntWeapon (p, G->cVR_OffHand, 13.0f, F (OFS_RETURN), 0.0f);
	// vr_ddt_uid[0] = p.weaponinst.wi_uid;
	G->vr_ddt_uid[0] = E (E (p)->weaponinst)->wi_uid;
	// vr_ddt_uid[1] = p.weaponinst2.wi_uid;
	G->vr_ddt_uid[1] = E (E (p)->weaponinst2)->wi_uid;
	// float s = 2;
	s = 2.0f;
	// while(s < 8)
	for (;;)
	{
		frame.loop ();
		if (!(s < 8.0f))
			break;
		// float hs = VR_DDT_Holster(s);
		hs = qc::VR_DDT_Holster (s);
		// float wid = VR_DDT_Weapon(s);
		wid = qc::VR_DDT_Weapon (s);
		// entity r = WeaponInst_New(wid == WID_SHOTGUN ? 3 : 0); // (the shotgun's magazine: 3 rounds, not a full one)
		if (wid == 4.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		r = qc::WeaponInst_New (ternary).ofs ();
		// setHolsterWeapon(hs, wid);
		qc::setHolsterWeapon (game::self (), hs, wid);
		// setHolsterWeaponFlags(hs, VR_DDT_Flags(s));
		qc::setHolsterWeaponFlags (game::self (), hs, qc::VR_DDT_Flags (s));
		// setHolsterWeaponModel(hs, WeaponIdToModel(wid, VR_DDT_Flags(s)));
		F (OFS_RETURN) = qc::VR_DDT_Flags (s);
		I (OFS_RETURN) = qc::WeaponIdToModel (wid, F (OFS_RETURN)).id ();
		qc::setHolsterWeaponModel (game::self (), hs, game::Str (QI (F (OFS_RETURN))));
		// VRSetEntHolsterWeaponInst(p, hs, r);
		qc::VRSetEntHolsterWeaponInst (p, hs, Ent (r));
		// vr_ddt_uid[s] = r.wi_uid;
		qc::ArraySet_vr_ddt_uid (s, E (r)->wi_uid);
		// s = s + 1;
		s = s + 1.0f;
	}
	// }
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_deathdrop_test.qc:65
void VR_DDT_KillAndCheck (Ent p, game::Str who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DDT_KillAndCheck);
	float s, want, rev;
	int t1 = I (77513); // (read before written on a path: the VM's slot)
	int w, hit, from, ternary, ternary_77507, what, ternary_77511, t0;
	// VR_DDT_Arm(p);
	qc::VR_DDT_Arm (p);
	// entity oself = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// p.health = 0;
		p.set (&qfields::health, 0.0f);
		// PlayerDie();
		qc::PlayerDie ();
		// self = oself;
	}
	// float s = 0;
	s = 0.0f;
	// while(s < 8)
	for (;;)
	{
		frame.loop ();
		if (!(s < 8.0f))
			break;
		// entity w = find(world, classname, "thrown_weapon");
		w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		// entity hit = world;
		hit = G->world.ofs ();
		// while(w)
		for (;;)
		{
			frame.loop ();
			if (!w)
				break;
			// if(w.vr_drop_born == time && w.weaponinst.wi_uid == vr_ddt_uid[s])
			t0 = QI (E (w)->vr_drop_born == G->time);
			if (t0)
			{
				t1 = QI (E (E (w)->weaponinst)->wi_uid);
				t1 = QI (QF (t1) == (qc::ArrayGet_vr_ddt_uid (s), F (OFS_RETURN)));
			}
			if (QF (t0) && QF (t1))
			{
				// hit = w;
				hit = w;
			}
			// w = find(w, classname, "thrown_weapon");
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// }
		// string from = s == 0 ? "the main hand" : (s == 1 ? "the off hand" : sprintf("holster %g", VR_DDT_Holster(s)));
		if (s == 0.0f)
		{
			ternary = qstr::the_main_hand.id ();
		}
		else
		{
			if (s == 1.0f)
			{
				ternary_77507 = qstr::the_off_hand.id ();
			}
			else
			{
				F (OFS_RETURN) = qc::VR_DDT_Holster (s);
				ternary_77507 = bi::sprintf (qstr::holster_g, F (OFS_RETURN)).id ();
			}
			ternary = ternary_77507;
		}
		from = ternary;
		// if(VR_DDT_Weapon(s) == WID_SHOTGUN)
		t0 = QI (qc::VR_DDT_Weapon (s) == 4.0f);
		if (t0)
		{
			// VR_Test_Check(hit != world && hit.weapon == WID_SHOTGUN && hit.weaponinst.wi_clip == 3,
			t0 = QI (hit != G->world.ofs ());
			if (t0)
			{
				t1 = QI (E (hit)->weapon == 4.0f);
			}
			t0 = QI (QF (t0) && QF (t1));
			if (t0)
			{
				t1 = QI (E (E (hit)->weaponinst)->wi_clip == 3.0f);
			}
			t0 = QI (QF (t0) && QF (t1));
			// sprintf("%s: the shotgun from %s dropped with its magazine (3 rounds, record #%g)", who, from, vr_ddt_uid[s]));
			qc::ArrayGet_vr_ddt_uid (s);
			bi::sprintf (qstr::s_the_shotgun_from_s_dropped, who, from, F (OFS_RETURN));
			qc::VR_Test_Check (QF (t0), game::Str (QI (F (OFS_RETURN))));
			// s = s + 1;
			s = s + 1.0f;
			// continue;
			continue;
		}
		// float want = VR_ADMelee_Kind(VR_DDT_Flags(s));
		want = qc::VR_ADMelee_Kind (qc::VR_DDT_Flags (s));
		// float rev = (VR_DDT_Flags(s) & QVR_WPNFLAG_REVGRIP) != 0;
		F (OFS_RETURN) = qc::VR_DDT_Flags (s);
		rev = (float)((int)F (OFS_RETURN) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
		// string what = want == VR_SWORDKIND_DAGGER ? "the dagger" : "the knight's sword";
		if (want == G->IID_EMPATHY_SHIELDS_)
		{
			ternary_77511 = qstr::the_dagger.id ();
		}
		else
		{
			ternary_77511 = qstr::the_knight_s_sword.id ();
		}
		what = ternary_77511;
		// VR_Test_Check(hit != world && hit.weapon == WID_SWORD && VR_ADMelee_Kind(hit.weaponflags) == want &&
		t0 = QI (hit != G->world.ofs ());
		if (t0)
		{
			t1 = QI (E (hit)->weapon == 13.0f);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (qc::VR_ADMelee_Kind (E (hit)->weaponflags) == want);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			// ((hit.weaponflags & QVR_WPNFLAG_REVGRIP) != 0) == rev,
			t1 = QI (((float)((int)E (hit)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f) == rev);
		}
		t0 = QI (QF (t0) && QF (t1));
		// sprintf("%s: %s from %s dropped as itself, its own record (#%g)", who, what, from, vr_ddt_uid[s]));
		qc::ArrayGet_vr_ddt_uid (s);
		bi::sprintf (qstr::s_s_from_s_dropped_as, who, what, from, F (OFS_RETURN));
		qc::VR_Test_Check (QF (t0), game::Str (QI (F (OFS_RETURN))));
		// if(hit == world || VR_ADMelee_Kind(hit.weaponflags) != want)
		t0 = QI (hit == G->world.ofs ());
		if (!t0)
		{
			t1 = QI (qc::VR_ADMelee_Kind (E (hit)->weaponflags) != want);
		}
		if (QF (t0) || QF (t1))
		{
			// bprint(sprintf("deathdrops: %s slot %g: prop %g weapon %g flags %g\n", who, s, hit != world, hit.weapon,
			// hit.weaponflags));
			bi::bprint (bi::sprintf (qstr::deathdrops_s_slot_g_prop_g,
			                         who,
			                         s,
			                         float (hit != G->world.ofs ()),
			                         E (hit)->weapon,
			                         E (hit)->weaponflags));
		}
		// s = s + 1;
		s = s + 1.0f;
	}
	// }
	// VR_Test_Check(!p.weaponinst && !p.weaponinst2 && !p.holsterweaponinst0 && !p.holsterweaponinst1 &&
	t0 = QI (QCPP_ENOT (E (p)->weaponinst));
	if (t0)
	{
		t1 = QI (QCPP_ENOT (E (p)->weaponinst2));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_ENOT (E (p)->holsterweaponinst0));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_ENOT (E (p)->holsterweaponinst1));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		// !p.holsterweaponinst2 && !p.holsterweaponinst3 && !p.holsterweaponinst4 && !p.holsterweaponinst5,
		t1 = QI (QCPP_ENOT (E (p)->holsterweaponinst2));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_ENOT (E (p)->holsterweaponinst3));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_ENOT (E (p)->holsterweaponinst4));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_ENOT (E (p)->holsterweaponinst5));
	}
	t0 = QI (QF (t0) && QF (t1));
	// sprintf("%s: the dead one's records moved to the drops (none left on him)", who));
	bi::sprintf (qstr::s_the_dead_one_s_records, who);
	qc::VR_Test_Check (QF (t0), game::Str (QI (F (OFS_RETURN))));
	// };
}

// vr_deathdrop_test.qc:113
void VR_DeathDropTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDropTest_Run);
	float f;
	int pl, bot;
	// entity pl = self;
	pl = G->self.ofs ();
	// VR_Test_BeginFlags("deathdrops", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::deathdrops, G->TRUE_);
	// VR_Test_Check(deathmatch || coop, "deathmatch or coop (a death drops the weapons)");
	qc::VR_Test_Check (float (G->deathmatch || G->coop), qstr::deathmatch_or_coop_a_death_drops);
	// float f = ClientNextAvailable();
	f = qc::ClientNextAvailable ();
	// VR_Test_Check(f != -1, "a client slot free for a bot (maxplayers 2 or more)");
	qc::VR_Test_Check (float (f != -1.0f), qstr::a_client_slot_free_for_a);
	// if(f != -1)
	if (f != -1.0f)
	{
		// BotConnect(0, 0, 1);
		qc::BotConnect (0.0f, 0.0f, 1.0f);
		// entity bot = GetClientEntity(f);
		bot = qc::GetClientEntity (f).ofs ();
		// VR_DDT_KillAndCheck(bot, "the bot");
		qc::VR_DDT_KillAndCheck (Ent (bot), qstr::the_bot);
	}
	// VR_DDT_KillAndCheck(pl, "the player");
	qc::VR_DDT_KillAndCheck (Ent (pl), qstr::the_player);
	// self = pl;
	G->self = Ent (pl);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_deathdrop_test.qc:131
void VR_DeathDropTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDropTest_Frame);
	float ask;
	int oself;
	// float ask = cvar_hget(cvarh_vr_dm_test);
	ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	// if(ask == 21)
	if (ask == 21.0f)
	{
		// if(VR_Player() == world)
		if (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ())
		{
			// return; // (kept until the player is in)
			return;
		}
		// cvar_set("vr_dm_test", "0");
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		// entity oself = self;
		oself = G->self.ofs ();
		// self = VR_Player();
		G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// VR_DeathDropTest_Run();
		qc::VR_DeathDropTest_Run ();
		// self = oself;
		G->self = Ent (oself);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_ddt_uid ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ddt_uid (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_ddt_uid ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ddt_uid (F (OFS_PARM0));
}
void VR_DDT_Holster ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DDT_Holster (F (OFS_PARM0));
}
void VR_DDT_Weapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DDT_Weapon (F (OFS_PARM0));
}
void VR_DDT_Flags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DDT_Flags (F (OFS_PARM0));
}
void VR_DDT_Arm ()
{
	float* const qg = qcvm->globals;
	qc::VR_DDT_Arm (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DDT_KillAndCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_DDT_KillAndCheck (Ent (I (OFS_PARM0)), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_DeathDropTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeathDropTest_Run ();
	QCPP_DONEG ();
}
void VR_DeathDropTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeathDropTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
