// vr_mg3_test.cpp -- the game code of QuakeC's vr_mg3_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "gview/vr_mg3_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int flags = 76;
constexpr int MG3_T_want = 2732;
constexpr int aggro_target = 703;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_T_Report = 4748;
constexpr int MG3_T_Caps = 4749;
constexpr int MG3_T_IsUpgrade = 4750;
constexpr int MG3_T_Collect = 4751;
constexpr int MG3_T_Sink = 4752;
constexpr int MG3_T_SinkCount = 4753;
constexpr int MG3_T_Spawn = 4754;
constexpr int MG3_T_Touch = 4755;
constexpr int MG3_T_Use = 4756;
constexpr int MG3_T_TriggersLate = 4757;
constexpr int MG3_T_Triggers = 4758;
constexpr int MG3_T_RepeatersLate = 4759;
constexpr int MG3_T_Repeaters = 4760;
constexpr int MG3_T_KeysLate = 4761;
constexpr int MG3_T_Keys = 4762;
constexpr int MG3_T_Take = 4763;
constexpr int MG3_T_LavaHurts = 4764;
constexpr int MG3_T_Items = 4765;
constexpr int MG3_T_Runes = 4766;
constexpr int MG3_T_DoorOpen = 4767;
constexpr int MG3_T_HubLate = 4768;
constexpr int MG3_T_Hub = 4769;
constexpr int MG3_T_RuneReport = 4770;
constexpr int MG3_T_Named = 4771;
constexpr int MG3_T_Skill = 4772;
constexpr int MG3_T_SkillButtons = 4773;
constexpr int MG3_T_Holster = 4774;
constexpr int MG3_T_SeedLoadout = 4775;
constexpr int MG3_T_CheckLoadout = 4776;
constexpr int MG3_T_BNDamage = 4777;
constexpr int MG3_T_RouteReport = 4778;
constexpr int MG3_T_RouteMap = 4779;
constexpr int MG3_T_RouteWalk = 4780;
constexpr int MG3_T_RouteFrame = 4781;
constexpr int MG3_T_PressButton = 4782;
constexpr int MG3_T_KillMonster = 4783;
constexpr int MG3_T_RuneState = 4784;
constexpr int MG3_T_Sacrifices = 4785;
constexpr int MG3_TestFrame = 4786;
constexpr int VR_PickupObj_Handtouch = 826;
constexpr int trigger_multiple = 2644;
constexpr int MG3_armor_shard_touch = 2747;
constexpr int MG3_ItemSpawn = 2758;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_test.qc:4
void MG3_T_Report ()
{
	QCPP_FN (MG3_T_Report);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	bi::dprint (bi::sprintf (QS ("mg3test: report map %s worldtype %g skill %g serverflags %g\n"),
	                         G->mapname,
	                         E (G->world)->worldtype,
	                         G->skill,
	                         G->serverflags));
	bi::dprint (bi::sprintf (QS ("mg3test: masks live %g %g %g %g %g bloody %g"),
	                         G->MG3_upgrade_health,
	                         G->MG3_upgrade_shells,
	                         G->MG3_upgrade_nails,
	                         G->MG3_upgrade_rockets,
	                         G->MG3_upgrade_cells,
	                         G->MG3_bloody));
	bi::dprint (
	    bi::sprintf (QS (" start %g %g %g %g %g bloody %g\n"), G->parm51, G->parm52, G->parm53, G->parm54, G->parm55, G->parm56));
	if (!p)
	{
		return;
	}
	bi::dprint (bi::sprintf (QS ("mg3test: player health %g max %g armor %g items %g\n"),
	                         E (p)->health,
	                         E (p)->max_health,
	                         E (p)->armorvalue,
	                         E (p)->items));
	bi::dprint (bi::sprintf (QS ("mg3test: ammo shells %g nails %g rockets %g cells %g\n"),
	                         E (p)->ammo_shells,
	                         E (p)->ammo_nails,
	                         E (p)->ammo_rockets,
	                         E (p)->ammo_cells));
	bi::dprint (bi::sprintf (QS ("mg3test: hands %g/%g holsters %g %g %g"),
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (p)->holsterweapon0,
	                         E (p)->holsterweapon1,
	                         E (p)->holsterweapon2));
	bi::dprint (bi::sprintf (QS (" %g %g %g\n"), E (p)->holsterweapon3, E (p)->holsterweapon4, E (p)->holsterweapon5));
}

// vr_mg3_test.qc:17
void MG3_T_Caps ()
{
	QCPP_FN (MG3_T_Caps);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	float mh = qc::VR_MaxHealth (Ent (p));
	float mega = qc::VR_MegaHealthCap (Ent (p));
	float s = qc::VR_MaxAmmo (Ent (p), qk::AID_SHELLS);
	float n = qc::VR_MaxAmmo (Ent (p), qk::AID_NAILS);
	float r = qc::VR_MaxAmmo (Ent (p), qk::AID_ROCKETS);
	float c = qc::VR_MaxAmmo (Ent (p), qk::AID_CELLS);
	// dprint(sprintf("mg3test: caps campaign %g skill %g dm %g health %g max_health %g mega %g", cvar_hget(cvarh_vr_campaign), skill, deathmatch, mh, p.max_health, me
	bi::dprint (bi::sprintf (QS ("mg3test: caps campaign %g skill %g dm %g health %g max_health %g mega %g"),
	                         qbi::cvar_hget (G->cvarh_vr_campaign),
	                         G->skill,
	                         G->deathmatch,
	                         mh,
	                         E (p)->max_health,
	                         mega));
	bi::dprint (bi::sprintf (QS (" shells %g nails %g rockets %g cells %g"), s, n, r, c));
	float t0 = qc::VR_MaxAmmo (Ent (p), qk::AID_LAVA_NAILS);
	float t1 = qc::VR_MaxAmmo (Ent (p), qk::AID_MULTI_ROCKETS);
	bi::dprint (bi::sprintf (QS (" lava %g multi %g plasma %g\n"), t0, t1, qc::VR_MaxAmmo (Ent (p), qk::AID_PLASMA)));
	qc::VR_Test_Begin (QS ("mg3test"));
	qc::VR_Test_Check (float (E (p)->max_health == mh), QS ("the player's max_health is its capacity"));
	Ent (p).set (&qfields::ammo_cells, 1000.0f);
	Ent (p).set (&qfields::ammo_rockets, 1000.0f);
	Ent (p).set (&qfields::ammo_nails, 1000.0f);
	Ent (p).set (&qfields::ammo_shells, 1000.0f);
	Ent (p).set (&qfields::ammo_plasma, 1000.0f);
	Ent (p).set (&qfields::ammo_multi_rockets, 1000.0f);
	Ent (p).set (&qfields::ammo_lava_nails, 1000.0f);
	G->other = Ent (p);
	qc::bound_other_ammo ();
	bi::dprint (bi::sprintf (QS ("mg3test: bounded shells %g nails %g rockets %g cells %g"),
	                         E (p)->ammo_shells,
	                         E (p)->ammo_nails,
	                         E (p)->ammo_rockets,
	                         E (p)->ammo_cells));
	bi::dprint (
	    bi::sprintf (QS (" lava %g multi %g plasma %g\n"), E (p)->ammo_lava_nails, E (p)->ammo_multi_rockets, E (p)->ammo_plasma));
	qc::VR_Test_Check (float ((E (p)->ammo_shells == s) && (E (p)->ammo_nails == n) && (E (p)->ammo_rockets == r) &&
	                          (E (p)->ammo_cells == c)),
	                   QS ("bound_other_ammo caps at the capacities"));
	Ent (p).set (&qfields::health, 1.0f);
	G->other = Ent (p);
	qc::T_Heal (Ent (p), 1000.0f, 0.0f);
	float healed = E (p)->health;
	qc::T_Heal (Ent (p), 1000.0f, 1.0f);
	bi::dprint (bi::sprintf (QS ("mg3test: healed %g mega %g\n"), healed, E (p)->health));
	qc::VR_Test_Check (float (healed == mh), QS ("ordinary healing stops at the capacity"));
	qc::VR_Test_Check (float (E (p)->health == mega), QS ("megahealth stops at the mega cap"));
	qc::VR_Test_VerdictPart (QS ("caps"));
}

// vr_mg3_test.qc:40
float MG3_T_IsUpgrade (Str c)
{
	QCPP_FN (MG3_T_IsUpgrade);
	return QCPP_SEQ (c, QS ("item_upgrade_health")) || QCPP_SEQ (c, QS ("item_upgrade_shells")) ||
	       QCPP_SEQ (c, QS ("item_upgrade_nails")) || QCPP_SEQ (c, QS ("item_upgrade_rockets")) ||
	       QCPP_SEQ (c, QS ("item_upgrade_cells"));
}

// vr_mg3_test.qc:46
void MG3_T_Collect ()
{
	QCPP_FN (MG3_T_Collect);
	float t1;
	int t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	float flag = qc::MG3_UpgradeFlag ();
	float h0 = qc::VR_MaxHealth (Ent (p));
	float s0 = qc::VR_MaxAmmo (Ent (p), qk::AID_SHELLS);
	float n0 = qc::VR_MaxAmmo (Ent (p), qk::AID_NAILS);
	float r0 = qc::VR_MaxAmmo (Ent (p), qk::AID_ROCKETS);
	float c0 = qc::VR_MaxAmmo (Ent (p), qk::AID_CELLS);
	float hadH = (float)((int)G->MG3_upgrade_health & (int)flag);
	float hadS = (float)((int)G->MG3_upgrade_shells & (int)flag);
	float hadN = (float)((int)G->MG3_upgrade_nails & (int)flag);
	float hadR = (float)((int)G->MG3_upgrade_rockets & (int)flag);
	float hadC = (float)((int)G->MG3_upgrade_cells & (int)flag);
	float found = 0.0f;
	float taken = 0.0f;
	float faded = 0.0f;
	float kinds = 0.0f;
	Ent (p).set (&qfields::health, 1.0f);
	Ent (p).set (&qfields::ammo_cells, 0.0f);
	Ent (p).set (&qfields::ammo_rockets, 0.0f);
	Ent (p).set (&qfields::ammo_nails, 0.0f);
	Ent (p).set (&qfields::ammo_shells, 0.0f);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::nextent (Ent (e)).ofs ();
		t0 = QI (qc::MG3_T_IsUpgrade (E (e)->classname));
		t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (E (e)->model, G->string_null);
		}
		if (QF (t0) && t1)
		{
			found = found + 1.0f;
			if (E (e)->alpha == 0.600000024f)
			{
				faded = faded + 1.0f;
			}
			// (1 health, 2 shells ... 16 cells)
			float bit = 1.0f;
			float k = E (e)->MG3_upgrade_kind;
			while (frame.turn () && (k > 0.0f))
			{
				bit = bit * 2.0f;
				k = k + -1.0f;
			}
			kinds = (float)((int)kinds | (int)bit);
			G->self = Ent (e);
			G->other = Ent (p);
			if (E (G->self)->carry_use)
			{
				QCALLD (E (G->self)->carry_use);
			}
			else
			{
				QCALLD (E (G->self)->handtouch);
			}
			if (QCPP_SEQ (E (e)->model, G->string_null))
			{
				taken = taken + 1.0f;
			}
		}
		e = nx;
	}
	bi::dprint (bi::sprintf (QS ("mg3test: upgrades on %s flag %g: %g found, %g taken, %g faded (kinds %g)\n"),
	                         G->mapname,
	                         flag,
	                         found,
	                         taken,
	                         faded,
	                         kinds));
	qc::MG3_T_Report ();
	// dprint(sprintf("mg3test: caps health %g shells %g nails %g rockets %g", VR_MaxHealth(p), VR_MaxAmmo(p, AID_SHELLS), VR_MaxAmmo(p, AID_NAILS), VR_MaxAmmo(p, AID_
	t0 = QI (qc::VR_MaxHealth (Ent (p)));
	t1 = qc::VR_MaxAmmo (Ent (p), qk::AID_SHELLS);
	float t2 = qc::VR_MaxAmmo (Ent (p), qk::AID_NAILS);
	bi::dprint (
	    bi::sprintf (QS ("mg3test: caps health %g shells %g nails %g rockets %g"), t0, t1, t2, qc::VR_MaxAmmo (Ent (p), 3.0f)));
	bi::dprint (
	    bi::sprintf (QS (" cells %g (before %g %g %g %g %g)\n"), qc::VR_MaxAmmo (Ent (p), qk::AID_CELLS), h0, s0, n0, r0, c0));
	qc::VR_Test_Begin (QS ("mg3test"));
	qc::VR_Test_Check (float ((found > 0.0f) && (taken == found)), QS ("every upgrade is taken by its pickup"));
	if ((float)((int)kinds & (int)1.0f) != 0.0f)
	{
		qc::VR_Test_Check ((float)((int)G->MG3_upgrade_health & (int)flag), QS ("the health mask has the map's bit"));
		t1 = qc::VR_MaxHealth (Ent (p));
		t0 = QI (t1 == (h0 + (hadH != 0.0f ? 0.0f : 10.0f)));
		if (t0)
		{
			t1 = E (p)->max_health;
			t1 = t1 == qc::VR_MaxHealth (Ent (p));
		}
		qc::VR_Test_Check (float (QF (t0) && t1), QS ("health capacity +10 once"));
		int ternary_77520 = hadH != 0.0f ? QI (E (p)->health == 1.0f) : QI (E (p)->health == E (p)->max_health);
		qc::VR_Test_Check (QF (ternary_77520), QS ("health filled to the new capacity (a known upgrade: none)"));
	}
	// if(kinds & 2) VR_Test_Check(VR_MaxAmmo(p, AID_SHELLS) == s0 + (hadS ? 0 : 10) && p.ammo_shells == (hadS ? 0 : VR_MaxAmmo(p, AID_SHELLS)), "shells +10 once, fill
	if ((float)((int)kinds & (int)2.0f) != 0.0f)
	{
		t1 = qc::VR_MaxAmmo (Ent (p), qk::AID_SHELLS);
		t0 = QI (t1 == (s0 + (hadS != 0.0f ? 0.0f : 10.0f)));
		if (t0)
		{
			t1 = E (p)->ammo_shells;
			t1 = t1 == (hadS != 0.0f ? 0.0f : qc::VR_MaxAmmo (Ent (p), qk::AID_SHELLS));
		}
		qc::VR_Test_Check (float (QF (t0) && t1), QS ("shells +10 once, filled"));
	}
	// if(kinds & 4) VR_Test_Check(VR_MaxAmmo(p, AID_NAILS) == n0 + (hadN ? 0 : 10) && p.ammo_nails == (hadN ? 0 : VR_MaxAmmo(p, AID_NAILS)), "nails +10 once, filled")
	if ((float)((int)kinds & (int)4.0f) != 0.0f)
	{
		t1 = qc::VR_MaxAmmo (Ent (p), qk::AID_NAILS);
		t0 = QI (t1 == (n0 + (hadN != 0.0f ? 0.0f : 10.0f)));
		if (t0)
		{
			t1 = E (p)->ammo_nails;
			t1 = t1 == (hadN != 0.0f ? 0.0f : qc::VR_MaxAmmo (Ent (p), qk::AID_NAILS));
		}
		qc::VR_Test_Check (float (QF (t0) && t1), QS ("nails +10 once, filled"));
	}
	// if(kinds & 8) VR_Test_Check(VR_MaxAmmo(p, AID_ROCKETS) == r0 + (hadR ? 0 : 10) && p.ammo_rockets == (hadR ? 0 : VR_MaxAmmo(p, AID_ROCKETS)), "rockets +10 once,
	if ((float)((int)kinds & (int)8.0f) != 0.0f)
	{
		t1 = qc::VR_MaxAmmo (Ent (p), qk::AID_ROCKETS);
		t0 = QI (t1 == (r0 + (hadR != 0.0f ? 0.0f : 10.0f)));
		if (t0)
		{
			t1 = E (p)->ammo_rockets;
			t1 = t1 == (hadR != 0.0f ? 0.0f : qc::VR_MaxAmmo (Ent (p), qk::AID_ROCKETS));
		}
		qc::VR_Test_Check (float (QF (t0) && t1), QS ("rockets +10 once, filled"));
	}
	// if(kinds & 16) VR_Test_Check(VR_MaxAmmo(p, AID_CELLS) == c0 + (hadC ? 0 : 10) && p.ammo_cells == (hadC ? 0 : VR_MaxAmmo(p, AID_CELLS)), "cells +10 once, filled"
	if ((float)((int)kinds & (int)16.0f) != 0.0f)
	{
		t1 = qc::VR_MaxAmmo (Ent (p), qk::AID_CELLS);
		t0 = QI (t1 == (c0 + (hadC != 0.0f ? 0.0f : 10.0f)));
		if (t0)
		{
			t1 = E (p)->ammo_cells;
			t1 = t1 == (hadC != 0.0f ? 0.0f : qc::VR_MaxAmmo (Ent (p), qk::AID_CELLS));
		}
		qc::VR_Test_Check (float (QF (t0) && t1), QS ("cells +10 once, filled"));
	}
	qc::VR_Test_VerdictPart (QS ("upgrades"));
}

// vr_mg3_test.qc:96
Ent MG3_T_Sink (Str tname)
{
	const FnFrame frame (fnum::MG3_T_Sink);
	return qc::MG_T_NewSink (tname);
}

// vr_mg3_test.qc:97
float MG3_T_SinkCount (Str tname)
{
	QCPP_FN (MG3_T_SinkCount);
	float ternary;
	int e = bi::find (G->world, fld::targetname, tname).ofs ();
	if (e)
	{
		ternary = E (e)->cnt;
		return ternary;
	}
	ternary = -1.0f;
	return ternary;
}

// vr_mg3_test.qc:98
Ent MG3_T_Spawn (Str cls_)
{
	QCPP_FN (MG3_T_Spawn);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, cls_);
	// far below the map: nothing touches it by itself
	bi::setorigin (Ent (e), E (G->MG3_T_player)->origin + glm::vec3 (0.0f, 0.0f, -4096.0f));
	return Ent (e);
}

// vr_mg3_test.qc:103
void MG3_T_Touch (Ent e)
{
	QCPP_FN (MG3_T_Touch);
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	G->self = e;
	G->other = G->MG3_T_player;
	G->activator = G->MG3_T_player;
	QCALLD (E (e)->touch);
	G->self = Ent (os);
	G->other = Ent (oo);
}

// vr_mg3_test.qc:104
void MG3_T_Use (Ent e)
{
	QCPP_FN (MG3_T_Use);
	const SelfScope selfScope (e);
	G->activator = G->MG3_T_player;
	QCALLD (E (e)->use);
}

// vr_mg3_test.qc:105
void MG3_T_TriggersLate (Ent self)
{
	QCPP_FN (MG3_T_TriggersLate);
	int p = G->MG3_T_player.ofs ();
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (QS ("mg3tt_always")) == 1.0f),
	                   QS ("trigger_always fired its target once after load"));
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (QS ("mg3tt_multi")) == 2.0f),
	                   QS ("multitouch: first touch, then emptied"));
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (QS ("mg3tt_multi16")) == 1.0f),
	                   QS ("multitouch IGNORE_FIRST_TOUCH: emptied only"));
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (QS ("mg3tt_multi64")) == 0.0f),
	                   QS ("multitouch REQUIRE_ONGROUND: an airborne player does nothing"));
	qc::VR_Test_Check (float (QCPP_ENOT (bi::find (G->world, fld::classname, QS ("mg3tt_repeater")).ofs ()) &&
	                          ((G->MG3_explosion_blasts - G->MG3_T_blasts0) == 3.0f)),
	                   QS ("explosion repeater: count 3 blasts, then gone"));
	qc::VR_Test_Check (float (E (p)->super_damage_finished <= G->time),
	                   QS ("the quad of trigger_quad ends after leaving it"));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
	Ent (p).set (&qfields::health, G->MG3_T_health0);
	qc::VR_Test_VerdictPart (QS ("triggers"));
	bi::remove (self);
}

// vr_mg3_test.qc:117
void MG3_T_Triggers ()
{
	QCPP_FN (MG3_T_Triggers);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (QS ("mg3test"));
	int t4 = QCPP_ADDRESS (p, fld::flags, 348545);
	QCPP_STOREP (t4, QI ((float)((int)E (p)->flags | (int)qk::FL_GODMODE)));
	G->MG3_T_health0 = E (p)->health;
	glm::vec3 keep = E (p)->origin;
	float n = 0.0f;
	float moved = 0.0f;
	float open = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("trigger_teleport_silent")).ofs ();
	while (frame.turn () && e)
	{
		glm::vec3 c = (E (e)->absmin + E (e)->absmax) * 0.5f;
		bi::setorigin (Ent (p), c);
		qc::MG3_T_Touch (Ent (e));
		float want = c.z + E (e)->height;
		if (E (e)->height < 0.0f)
		{
			want = want + 1.0f;
		}
		n = n + 1.0f;
		t0 = E (p)->origin.z == want;
		if (QI (t0))
		{
			t4 = QI (E (p)->origin.x == c.x);
		}
		t0 = t0 && QF (t4);
		if (QI (t0))
		{
			t4 = QI (E (p)->origin.y == c.y);
		}
		if (t0 && QF (t4))
		{
			moved = moved + 1.0f;
		}
		if (bi::pointcontents (E (p)->origin) != qk::CONTENT_SOLID)
		{
			open = open + 1.0f;
		}
		else
		{
			bi::dprint (bi::sprintf (QS ("mg3test: silent teleport at %v lands in solid at %v\n"), c, E (p)->origin));
		}
		e = bi::find (Ent (e), fld::classname, QS ("trigger_teleport_silent")).ofs ();
	}
	bi::setorigin (Ent (p), keep);
	bi::dprint (
	    bi::sprintf (QS ("mg3test: %g silent teleports, %g moved by their height, %g land in the open\n"), n, moved, open));
	if (n != 0.0f)
	{
		t4 = QI (open == n);
		qc::VR_Test_Check (float ((moved == n) && QF (t4)),
		                   QS ("every silent teleport moves the player by its height into the open"));
	}
	float rn = 0.0f;
	float rok = 0.0f;
	float toggles = 0.0f;
	e = bi::find (G->world, fld::classname, QS ("trigger_door_relay")).ofs ();
	while (frame.turn () && e)
	{
		int t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
		while (frame.turn () && t)
		{
			// unchanged
			t4 = QCPP_ADDRESS (t, fld::MG3_T_want, 348638);
			QCPP_STOREP (t4, QI (10.0f + E (t)->state));
			t0 = QCPP_SEQ (E (t)->classname, QS ("door"));
			if (!QI (t0))
			{
				t4 = QI (QCPP_SEQ (E (t)->classname, QS ("func_door")));
			}
			t0 = t0 || QF (t4);
			if (!QI (t0))
			{
				t4 = QI (QCPP_SEQ (E (t)->classname, QS ("func_button")));
			}
			if (t0 || QF (t4))
			{
				t0 = E (t)->state == qk::STATE_TOP;
				if (!QI (t0))
				{
					t4 = QI (E (t)->state == qk::STATE_UP);
				}
				t0 = t0 || QF (t4);
				if (QI (t0))
				{
					t4 = QI (!(float)((int)E (e)->spawnflags & (int)1.0f));
				}
				if (t0 && QF (t4))
				{
					Ent (t).set (&qfields::MG3_T_want, 1.0f);
				}
				t0 = E (t)->state == qk::STATE_BOTTOM;
				if (!QI (t0))
				{
					t4 = QI (E (t)->state == qk::STATE_DOWN);
				}
				t0 = t0 || QF (t4);
				if (QI (t0))
				{
					t4 = QI (!(float)((int)E (e)->spawnflags & (int)2.0f));
				}
				if (t0 && QF (t4))
				{
					Ent (t).set (&qfields::MG3_T_want, 2.0f);
				}
			}
			t = bi::find (Ent (t), fld::targetname, E (e)->target).ofs ();
		}
		qc::MG3_T_Use (Ent (e));
		float good = 1.0f;
		t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
		while (frame.turn () && t)
		{
			t0 = E (t)->MG3_T_want == 1.0f;
			if (QI (t0))
			{
				t4 = QI (E (t)->state != qk::STATE_DOWN);
			}
			t0 = t0 && QF (t4);
			if (QI (t0))
			{
				t4 = QI (E (t)->state != qk::STATE_BOTTOM);
			}
			if (t0 && QF (t4))
			{
				good = 0.0f;
			}
			t0 = E (t)->MG3_T_want == 2.0f;
			if (QI (t0))
			{
				t4 = QI (E (t)->state != qk::STATE_UP);
			}
			t0 = t0 && QF (t4);
			if (QI (t0))
			{
				t4 = QI (E (t)->state != qk::STATE_TOP);
			}
			if (t0 && QF (t4))
			{
				good = 0.0f;
			}
			t0 = E (t)->MG3_T_want >= 10.0f;
			if (QI (t0))
			{
				t4 = QI (E (t)->state != (E (t)->MG3_T_want - 10.0f));
			}
			if (t0 && QF (t4))
			{
				good = 0.0f;
			}
			t0 = E (t)->MG3_T_want == 1.0f;
			if (!QI (t0))
			{
				t4 = QI (E (t)->MG3_T_want == 2.0f);
			}
			if (t0 || QF (t4))
			{
				toggles = toggles + 1.0f;
			}
			if (!QI (good))
			{
				bi::dprint (bi::sprintf (QS ("mg3test: door relay %s: %s state %g (want %g)\n"),
				                         E (e)->target.bits (),
				                         E (t)->classname.bits (),
				                         E (t)->state,
				                         E (t)->MG3_T_want));
			}
			t = bi::find (Ent (t), fld::targetname, E (e)->target).ofs ();
		}
		rn = rn + 1.0f;
		if (good != 0.0f)
		{
			rok = rok + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("trigger_door_relay")).ofs ();
	}
	bi::dprint (
	    bi::sprintf (QS ("mg3test: %g door relays, %g toggled their targets (%g doors and buttons moved)\n"), rn, rok, toggles));
	if (rn != 0.0f)
	{
		qc::VR_Test_Check (float (rok == rn), QS ("every door relay toggles its doors and buttons by state"));
	}
	int os = G->self.ofs ();
	qc::MG3_T_Sink (QS ("mg3tt_always"));
	e = qc::MG3_T_Spawn (QS ("mg3tt")).ofs ();
	Ent (e).set (&qfields::target, QS ("mg3tt_always"));
	G->self = Ent (e);
	qc::trigger_always (game::self ());
	G->self = Ent (os);
	qc::MG3_T_Sink (QS ("mg3tt_multi"));
	qc::MG3_T_Sink (QS ("mg3tt_multi16"));
	qc::MG3_T_Sink (QS ("mg3tt_multi64"));
	e = qc::MG3_T_Spawn (QS ("mg3tt")).ofs ();
	Ent (e).set (&qfields::target, QS ("mg3tt_multi"));
	G->self = Ent (e);
	qc::trigger_multitouch (game::self ());
	G->self = Ent (os);
	qc::MG3_T_Touch (Ent (e));
	qc::MG3_T_Touch (Ent (e));
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (QS ("mg3tt_multi")) == 1.0f),
	                   QS ("multitouch fires once on the first touch"));
	e = qc::MG3_T_Spawn (QS ("mg3tt")).ofs ();
	Ent (e).set (&qfields::target, QS ("mg3tt_multi16"));
	Ent (e).set (&qfields::spawnflags, 16.0f);
	G->self = Ent (e);
	qc::trigger_multitouch (game::self ());
	G->self = Ent (os);
	qc::MG3_T_Touch (Ent (e));
	float pf = E (p)->flags;
	QSETF (p, fld::flags, 348824, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND));
	e = qc::MG3_T_Spawn (QS ("mg3tt")).ofs ();
	Ent (e).set (&qfields::target, QS ("mg3tt_multi64"));
	Ent (e).set (&qfields::spawnflags, 80.0f);
	G->self = Ent (e);
	qc::trigger_multitouch (game::self ());
	G->self = Ent (os);
	qc::MG3_T_Touch (Ent (e));
	Ent (p).set (&qfields::flags, pf);
	e = qc::MG3_T_Spawn (QS ("mg3tt")).ofs ();
	Ent (e).set (&qfields::dmg, 5.0f);
	G->self = Ent (e);
	qc::trigger_heal (game::self ());
	G->self = Ent (os);
	Ent (p).set (&qfields::health, 10.0f);
	qc::MG3_T_Touch (Ent (e));
	float h1 = E (p)->health;
	qc::MG3_T_Touch (Ent (e));
	qc::VR_Test_Check (float ((h1 == 15.0f) && (E (p)->health == 15.0f)), QS ("trigger_heal heals dmg once per wait"));
	e = qc::MG3_T_Spawn (QS ("trigger_music")).ofs ();
	Ent (e).set (&qfields::targetname, QS ("mg3tt_music"));
	Ent (e).set (&qfields::style, E (G->world)->sounds == 7.0f ? 8.0f : 7.0f);
	G->self = Ent (e);
	qc::trigger_music (game::self ());
	G->self = Ent (os);
	qc::MG3_T_Use (Ent (e));
	qc::VR_Test_Check (float ((E (e)->sounds == E (e)->style) && (E (e)->style != E (G->world)->sounds)),
	                   QS ("trigger_music switches to its style"));
	e = qc::MG3_T_Spawn (QS ("mg3tt")).ofs ();
	G->self = Ent (e);
	qc::trigger_quad (game::self ());
	G->self = Ent (os);
	qc::MG3_T_Touch (Ent (e));
	qc::VR_Test_Check (float (qc::VR_ItemUtil_EntHasItem (Ent (p), qk::IID_QUAD) && (E (p)->super_damage_finished > G->time)),
	                   QS ("trigger_quad gives quad inside"));
	qc::MG3_T_Sink (QS ("mg3tt_group"));
	int d1 = qc::MG3_T_Spawn (QS ("mg3tt_door")).ofs ();
	int d2 = qc::MG3_T_Spawn (QS ("mg3tt_door")).ofs ();
	Ent (d2).set (&qfields::category, QS ("mg3tt_cat"));
	Ent (d1).set (&qfields::category, QS ("mg3tt_cat"));
	Ent (d1).set (&qfields::state, qk::STATE_TOP);
	Ent (d2).set (&qfields::state, qk::STATE_BOTTOM);
	Ent (d1).set (&qfields::goal_state, qk::STATE_TOP);
	Ent (d2).set (&qfields::goal_state, qk::STATE_TOP);
	e = qc::MG3_T_Spawn (QS ("mg3tt")).ofs ();
	Ent (e).set (&qfields::category, QS ("mg3tt_cat"));
	Ent (e).set (&qfields::target, QS ("mg3tt_group"));
	G->self = Ent (e);
	qc::trigger_doorgroup_relay (game::self ());
	G->self = Ent (os);
	qc::MG3_T_Use (Ent (e));
	float g1 = qc::MG3_T_SinkCount (QS ("mg3tt_group"));
	Ent (d2).set (&qfields::state, qk::STATE_UP);
	qc::MG3_T_Use (Ent (e));
	qc::VR_Test_Check (float ((g1 == 0.0f) && (qc::MG3_T_SinkCount (QS ("mg3tt_group")) == 1.0f)),
	                   QS ("doorgroup relay fires only with every door at its goal"));
	G->MG3_T_blasts0 = G->MG3_explosion_blasts;
	e = qc::MG3_T_Spawn (QS ("mg3tt_repeater")).ofs ();
	Ent (e).set (&qfields::spawnflags, 4.0f);
	Ent (e).set (&qfields::count, 3.0f);
	Ent (e).set (&qfields::wait, 0.100000001f);
	G->self = Ent (e);
	qc::trigger_explosion_repeater (game::self ());
	G->self = Ent (os);
	qc::MG3_T_Use (Ent (e));
	t0 = G->MG3_explosion_blasts - G->MG3_T_blasts0;
	qc::VR_Test_Check (float (t0 == 1.0f), QS ("explosion repeater blasts at once without a delay"));
	int m = bi::nextent (G->world).ofs ();
	while (frame.turn ())
	{
		if (m)
		{
			t0 = !((float)((int)E (m)->flags & (int)qk::FL_MONSTER) && (E (m)->health > 0.0f));
		}
		t0 = QF (m) && t0;
		if (!QI (t0))
			break;
		m = bi::nextent (Ent (m)).ofs ();
	}
	if (m)
	{
		int mt = E (m)->targetname.id ();
		Ent (m).set (&qfields::targetname, QS ("mg3tt_victim"));
		e = qc::MG3_T_Spawn (QS ("mg3tt")).ofs ();
		Ent (e).set (&qfields::targetname, QS ("mg3tt_kill"));
		Ent (e).set (&qfields::target, QS ("mg3tt_victim"));
		G->self = Ent (e);
		qc::trigger_relay_killmonster (game::self ());
		G->self = Ent (os);
		qc::MG3_T_Use (Ent (e));
		qc::VR_Test_Check (float (E (m)->health <= 0.0f), QS ("trigger_relay_killmonster kills its target"));
		Ent (m).set (&qfields::targetname, game::Str (mt));
	}
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::think, game::Fn (fnum::MG3_T_TriggersLate));
	Ent (e).set (&qfields::nextthink, G->time + 0.5f);
}

// vr_mg3_test.qc:213
void MG3_T_RepeatersLate (Ent self)
{
	QCPP_FN (MG3_T_RepeatersLate);
	float left = 0.0f;
	float fired = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("trigger_explosion_repeater")).ofs ();
	while (frame.turn () && e)
	{
		left = left + 1.0f;
		if (E (e)->MG3_explosions > 0.0f)
		{
			fired = fired + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("trigger_explosion_repeater")).ofs ();
	}
	float done = G->MG3_T_reps - left;
	bi::dprint (
	    bi::sprintf (QS ("mg3test: repeaters %g used, %g done and gone, %g still going (%g of them fired), blasts %g (counts sum %g)\n"),
	                 G->MG3_T_reps,
	                 done,
	                 left,
	                 fired,
	                 G->MG3_explosion_blasts - G->MG3_T_blasts0,
	                 G->MG3_T_repcount));
	qc::VR_Test_Begin (QS ("mg3test"));
	qc::VR_Test_Check (float ((G->MG3_T_reps > 0.0f) && ((done + fired) == G->MG3_T_reps)), QS ("every repeater fired"));
	qc::VR_Test_Check (float ((G->MG3_T_repcount == 0.0f) ||
	                          ((G->MG3_explosion_blasts - G->MG3_T_blasts0) >= G->MG3_T_repcount)),
	                   QS ("counted repeaters blasted their counts"));
	G->MG3_T_player.set (&qfields::flags,
	                     E (G->MG3_T_player)->flags - (float)((int)E (G->MG3_T_player)->flags & (int)qk::FL_GODMODE));
	qc::VR_Test_VerdictPart (QS ("repeaters"));
	bi::remove (self);
}

// vr_mg3_test.qc:227
void MG3_T_Repeaters ()
{
	QCPP_FN (MG3_T_Repeaters);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	G->MG3_T_player = Ent (p);
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	G->MG3_T_blasts0 = G->MG3_explosion_blasts;
	G->MG3_T_repcount = 0.0f;
	G->MG3_T_reps = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("trigger_explosion_repeater")).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, QS ("trigger_explosion_repeater")).ofs ();
		G->MG3_T_reps = G->MG3_T_reps + 1.0f;
		if ((float)((int)E (e)->spawnflags & (int)4.0f) != 0.0f)
		{
			G->MG3_T_repcount = G->MG3_T_repcount + E (e)->count;
		}
		qc::MG3_T_Use (Ent (e));
		e = nx;
	}
	bi::dprint (bi::sprintf (QS ("mg3test: used %g explosion repeaters\n"), G->MG3_T_reps));
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::think, game::Fn (fnum::MG3_T_RepeatersLate));
	Ent (e).set (&qfields::nextthink, G->time + 20.0f);
}

// vr_mg3_test.qc:251
void MG3_T_KeysLate (Ent self)
{
	QCPP_FN (MG3_T_KeysLate);
	int p = G->MG3_T_player.ofs ();
	if (G->MG3_T_aggro_m)
	{
		float woken = 0.0f;
		int b = bi::find (G->world, fld::targetname, G->MG3_T_aggro_name).ofs ();
		while (frame.turn () && b)
		{
			if (E (b)->MG3_T_mark && E (b)->enemy.bits ())
			{
				woken = woken + 1.0f;
			}
			b = bi::find (Ent (b), fld::targetname, G->MG3_T_aggro_name).ofs ();
		}
		float on = qbi::cvar_hget (G->cvarh_vr_mg3_aggro_groups);
		bi::dprint (bi::sprintf (QS ("mg3test: aggro %s (groups %g): %g of %g named woke\n"),
		                         G->MG3_T_aggro_name,
		                         on,
		                         woken,
		                         G->MG3_T_aggro_n));
		if (on != 0.0f)
		{
			qc::VR_Test_Check (float ((woken == G->MG3_T_aggro_n) &&
			                          QCPP_ENOT (bi::find (G->world, fld::aggro_target, G->MG3_T_aggro_name).ofs ())),
			                   QS ("the aggro group wakes together, its key cleared"));
		}
		else
		{
			qc::VR_Test_Check (float (woken == 0.0f), QS ("aggro groups off (upstream): nothing else wakes"));
		}
	}
	if (G->MG3_T_lore)
	{
		qc::VR_Test_Check (float (E (p)->MG3_lore_clear == 0.0f), QS ("the lore text is cleared after the dwell"));
	}
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
	Ent (p).set (&qfields::health, G->MG3_T_health0);
	qc::VR_Test_VerdictPart (QS ("keys"));
	bi::remove (self);
}

// vr_mg3_test.qc:267
void MG3_T_Keys ()
{
	QCPP_FN (MG3_T_Keys);
	int r, t1;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (QS ("mg3test"));
	float t0 = (float)((int)E (p)->flags | (int)qk::FL_GODMODE);
	QSETF (p, fld::flags, 349209, t0);
	G->MG3_T_health0 = E (p)->health;
	int m = bi::nextent (G->world).ofs ();
	while (frame.turn () && m)
	{
		t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER) && (E (m)->health > 0.0f) &&
		     QCPP_SNE (E (m)->health_target, G->string_null);
		if (QI (t0))
		{
			r = bi::find (G->world, fld::targetname, E (m)->health_target).ofs ();
			if (r)
			{
				t0 = QCPP_SEQ (E (r)->classname, QS ("trigger_health_relay"));
			}
			t0 = QF (r) && t0;
			if (QI (t0))
			{
				break;
			}
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	if (m)
	{
		float relays = 0.0f;
		r = bi::find (G->world, fld::targetname, E (m)->health_target).ofs ();
		while (frame.turn () && r)
		{
			if (QCPP_SEQ (E (r)->classname, QS ("trigger_health_relay")))
			{
				relays = relays + 1.0f;
				Ent (r).set (&qfields::target, QS ("mg3tt_health"));
			}
			r = bi::find (Ent (r), fld::targetname, E (m)->health_target).ofs ();
		}
		qc::MG3_T_Sink (QS ("mg3tt_health"));
		float full = E (m)->max_health;
		// dprint(sprintf("mg3test: %s health %g/%g health_target %s (%g relays, fraction %g)\n", m.classname, m.health, full, m.health_target, relays, find(world, targetn
		bi::find (G->world, fld::targetname, E (m)->health_target);
		bi::dprint (bi::sprintf (QS ("mg3test: %s health %g/%g health_target %s (%g relays, fraction %g)\n"),
		                         E (m)->classname.bits (),
		                         E (m)->health,
		                         full,
		                         E (m)->health_target.bits (),
		                         relays,
		                         E (I (OFS_RETURN))->health));
		float due = 0.0f;
		float hits = 0.0f;
		float bad = 0.0f;
		float early = 0.0f;
		while (frame.turn ())
		{
			t0 = E (m)->health > (full * 0.300000012f);
			t1 = QI (hits < 40.0f);
			if (!(t0 && QF (t1)))
				break;
			float pre = E (m)->health / full;
			r = bi::find (G->world, fld::targetname, E (m)->health_target).ofs ();
			while (frame.turn () && r)
			{
				t0 = QCPP_SEQ (E (r)->classname, QS ("trigger_health_relay"));
				if (QI (t0))
				{
					t1 = QI (pre < E (r)->health);
				}
				if (t0 && QF (t1))
				{
					due = due + 1.0f;
				}
				r = bi::find (Ent (r), fld::targetname, E (m)->health_target).ofs ();
			}
			qc::T_Damage (Ent (m), Ent (p), Ent (p), full * 0.0500000007f);
			float fired = qc::MG3_T_SinkCount (QS ("mg3tt_health"));
			if (fired != due)
			{
				bad = bad + 1.0f;
			}
			if (fired > due)
			{
				early = early + 1.0f;
			}
			hits = hits + 1.0f;
		}
		// dprint(sprintf("mg3test: %g hits of 5%%: relays fired %g (due %g), %g hits off, %g early; health now %g\n", hits, MG3_T_SinkCount("mg3tt_health"), due, bad, ear
		F (OFS_RETURN) = qc::MG3_T_SinkCount (QS ("mg3tt_health"));
		bi::dprint (
		    bi::sprintf (QS ("mg3test: %g hits of 5%%: relays fired %g (due %g), %g hits off, %g early; health now %g\n"),
		                 hits,
		                 F (OFS_RETURN),
		                 due,
		                 bad,
		                 early,
		                 E (m)->health));
		qc::VR_Test_Check (float (bad == 0.0f),
		                   QS ("each relay fires on the first hit taken below its fraction (the health before the blow), not before"));
		t0 = (due == relays) && (qc::MG3_T_SinkCount (QS ("mg3tt_health")) == relays);
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (bi::find (G->world, fld::targetname, E (m)->health_target).ofs ()));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), QS ("each relay fires once, then is gone"));
	}
	else
	{
		bi::dprint (QS ("mg3test: no monster with a health_target relay here\n"));
	}
	G->MG3_T_aggro_m = G->world;
	m = bi::nextent (G->world).ofs ();
	while (frame.turn ())
	{
		if (m)
		{
			t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER) && (E (m)->health > 0.0f) &&
			     QCPP_ENOT (E (m)->enemy) && QCPP_SNE (E (m)->aggro_target, G->string_null);
			if (QI (t0))
			{
				bi::find (G->world, fld::targetname, E (m)->aggro_target);
			}
			t0 = !(t0 && F (OFS_RETURN));
		}
		t0 = QF (m) && t0;
		if (!QI (t0))
			break;
		m = bi::nextent (Ent (m)).ofs ();
	}
	if (m)
	{
		G->MG3_T_aggro_m = Ent (m);
		G->MG3_T_aggro_name = E (m)->aggro_target;
		G->MG3_T_aggro_n = 0.0f;
		int b = bi::find (G->world, fld::targetname, E (m)->aggro_target).ofs ();
		while (frame.turn () && b)
		{
			t0 = (b != m) && QCPP_ENOT (E (b)->enemy);
			t1 = E (b)->use.num ();
			if (t0 && QF (t1))
			{
				Ent (b).set (&qfields::MG3_T_mark, 1.0f);
				G->MG3_T_aggro_n = G->MG3_T_aggro_n + 1.0f;
			}
			b = bi::find (Ent (b), fld::targetname, E (m)->aggro_target).ofs ();
		}
		const SelfScope selfScope {Ent (m)};
		game::self ().set (&qfields::enemy, Ent (p));
		qc::FoundTarget (game::self ());
	}
	else
	{
		bi::dprint (QS ("mg3test: no sleeping monster with an aggro_target here\n"));
	}
	G->MG3_T_lore = Ent (bi::find (G->world, fld::classname, QS ("trigger_lore")).ofs ());
	if (G->MG3_T_lore)
	{
		bi::dprint (bi::sprintf (QS ("mg3test: lore %s\n"), E (G->MG3_T_lore)->message.bits ()));
		qc::MG3_T_Touch (G->MG3_T_lore);
		qc::VR_Test_Check (float ((E (p)->MG3_lore_clear > G->time) && (E (p)->MG3_lore_next > G->time)),
		                   QS ("touching a lore shows its text"));
	}
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::think, game::Fn (fnum::MG3_T_KeysLate));
	Ent (e).set (&qfields::nextthink, (G->time + qk::MG3_LORE_DWELL) + 0.5f);
}

// vr_mg3_test.qc:329
Ent MG3_T_Take (Ent e)
{
	QCPP_FN (MG3_T_Take);
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	G->self = e;
	G->other = G->MG3_T_player;
	if (E (G->self)->carry_use)
	{
		QCALLD (E (G->self)->carry_use);
	}
	else
	{
		QCALLD (E (G->self)->handtouch);
	}
	G->self = Ent (os);
	G->other = Ent (oo);
	return e;
}

// vr_mg3_test.qc:336
float MG3_T_LavaHurts (Ent p)
{
	QCPP_FN (MG3_T_LavaHurts);
	int os = G->self.ofs ();
	p.set (&qfields::health, 100.0f);
	p.set (&qfields::dmgtime, 0.0f);
	p.set (&qfields::watertype, qk::CONTENT_LAVA);
	p.set (&qfields::waterlevel, 3.0f);
	p.set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_INWATER));
	G->self = p;
	qc::WaterMove ();
	float h = E (p)->health;
	p.set (&qfields::dmgtime, 0.0f);
	p.set (&qfields::watertype, qk::CONTENT_SLIME);
	qc::WaterMove ();
	float h2 = E (p)->health;
	p.set (&qfields::watertype, qk::CONTENT_EMPTY);
	p.set (&qfields::waterlevel, 0.0f);
	p.set (&qfields::dmgtime, 0.0f);
	G->self = Ent (os);
	return (h < 100.0f) + (2.0f * (h2 < h));
}

// vr_mg3_test.qc:344
void MG3_T_Items ()
{
	QCPP_FN (MG3_T_Items);
	float t2 = F (86274); // (read before written on a path: the VM's slot)
	float good;
	int t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (QS ("mg3test"));
	glm::vec3 keep = E (p)->origin;
	float n = 0.0f;
	float hidden = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("item_armor_shard")).ofs ();
	if (e)
	{
		qc::VR_ItemUtil_EntDelItem (Ent (p), qk::IID_ARMOR1);
		qc::VR_ItemUtil_EntDelItem (Ent (p), qk::IID_ARMOR2);
		qc::VR_ItemUtil_EntDelItem (Ent (p), qk::IID_ARMOR3);
		Ent (p).set (&qfields::armortype, 0.0f);
		Ent (p).set (&qfields::armorvalue, 0.0f);
		if (qc::VR_PickupObj_Enabled (Ent (e)) != 0.0f)
		{
			qc::VR_Test_Check (float ((E (e)->vr_pickup_obj == qk::QVR_PICKUPOBJ_ARMOUR) && E (e)->vr_wearable &&
			                          (float)((int)E (e)->flags & (int)qk::FL_FORCEGRABBABLE) &&
			                          (E (e)->handtouch == game::Fn (fnum::VR_PickupObj_Handtouch))),
			                   QS ("a shard is an armour object (force-grabbable, worn or put in a holster or pouch)"));
		}
		qc::MG3_T_Take (Ent (e));
		n = n + 1.0f;
		qc::VR_Test_Check (float ((E (p)->armorvalue == 5.0f) && (E (p)->armortype == 0.300000012f) &&
		                          qc::VR_ItemUtil_EntHasItem (Ent (p), qk::IID_ARMOR1) &&
		                          QCPP_SEQ (E (e)->model, G->string_null)),
		                   QS ("a shard: 5 green armour"));
		e = bi::find (Ent (e), fld::classname, QS ("item_armor_shard")).ofs ();
		while (frame.turn () && e)
		{
			if (QCPP_SEQ (E (e)->model, G->string_null))
			{
				hidden = hidden + 1.0f;
			}
			else
			{
				qc::MG3_T_Take (Ent (e));
				n = n + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("item_armor_shard")).ofs ();
		}
		bi::dprint (bi::sprintf (QS ("mg3test: %g shards taken (%g hidden), armour %g type %g\n"),
		                         n,
		                         hidden,
		                         E (p)->armorvalue,
		                         E (p)->armortype));
		t0 = QI (E (p)->armorvalue);
		t2 = 5.0f * n;
		qc::VR_Test_Check (float (QF (t0) == qbi::min_ (200.0f, t2)), QS ("shards add 5 each, up to 200"));
		qc::VR_ItemUtil_EntDelItem (Ent (p), qk::IID_ARMOR1);
		qc::VR_ItemUtil_EntAddItem (Ent (p), qk::IID_ARMOR2);
		Ent (p).set (&qfields::armortype, 0.600000024f);
		Ent (p).set (&qfields::armorvalue, 150.0f);
		e = bi::spawn ().ofs ();
		bi::setorigin (Ent (e), E (p)->origin);
		G->self = Ent (e);
		qc::item_armor_shard (game::self ());
		G->self = Ent (p);
		if (E (e)->handtouch == game::Fn (fnum::MG3_armor_shard_touch))
		{
			G->self = Ent (e);
			G->other = Ent (p);
			qc::MG3_armor_shard_touch ();
			G->self = Ent (p);
		}
		t0 = QI (E (p)->armorvalue == 155.0f);
		if (t0)
		{
			t2 = E (p)->armortype == 0.600000024f;
		}
		qc::VR_Test_Check (float (QF (t0) && t2 && qc::VR_ItemUtil_EntHasItem (Ent (p), qk::IID_ARMOR2)),
		                   QS ("a shard on yellow armour adds 5, keeps yellow"));
	}
	float rn = 0.0f;
	float rok = 0.0f;
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = QI (QCPP_SEQ (E (e)->classname, QS ("item_draught_insight")));
		if (!t0)
		{
			t2 = QCPP_SEQ (E (e)->classname, QS ("item_draught_stupor"));
		}
		t0 = QI (QF (t0) || t2);
		if (t0)
		{
			t2 = QCPP_SNE (E (e)->model, G->string_null);
		}
		if (QF (t0) && t2)
		{
			bi::setorigin (Ent (p), E (e)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
			Ent (p).set (&qfields::health, 100.0f);
			glm::vec3 from = E (p)->origin;
			int dest = G->world.ofs ();
			t0 = QI ((float)((int)E (e)->spawnflags & (int)1.0f));
			t2 = QF (t0) != 0.0f;
			if (QI (t2))
			{
				t2 = QCPP_SNE (E (e)->target, G->string_null);
			}
			if (QF (t0) && t2)
			{
				dest = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			}
			qc::MG3_T_Take (Ent (e));
			if (dest)
			{
				good = qveq (E (p)->origin, E (dest)->origin);
			}
			else
			{
				float wantz = from.z + E (e)->height;
				if (E (e)->height < 0.0f)
				{
					wantz = wantz + 1.0f;
				}
				t0 = QI (E (p)->origin.z == wantz);
				if (t0)
				{
					t2 = bi::pointcontents (E (p)->origin) != qk::CONTENT_SOLID;
				}
				good = QF (t0) && t2;
			}
			bi::dprint (bi::sprintf (QS ("mg3test: %s height %g%s: %v -> %v %s\n"),
			                         E (e)->classname.bits (),
			                         E (e)->height,
			                         dest ? QS (" (to its target)").id () : QS ("").id (),
			                         from,
			                         E (p)->origin,
			                         good != 0.0f ? QS ("ok").id () : QS ("WRONG").id ()));
			rn = rn + 1.0f;
			if (good != 0.0f)
			{
				rok = rok + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::setorigin (Ent (p), keep);
	t0 = QI (rn != 0.0f);
	if (t0)
	{
		qc::VR_Test_Check (float (rn == rok), QS ("every draught moves the player by its height or to its destination"));
	}
	e = bi::find (G->world, fld::classname, QS ("item_artifact_lavasuit")).ofs ();
	while (frame.turn ())
	{
		if (e)
		{
			t0 = QI (QCPP_SEQ (E (e)->model, G->string_null));
		}
		t0 = QI (QF (e) && QF (t0));
		if (!t0)
			break;
		e = bi::find (Ent (e), fld::classname, QS ("item_artifact_lavasuit")).ofs ();
	}
	if (e)
	{
		float before = qc::MG3_T_LavaHurts (Ent (p));
		qc::MG3_T_Take (Ent (e));
		float t30 = E (p)->lavasuit_finished - G->time;
		float during = qc::MG3_T_LavaHurts (Ent (p));
		Ent (p).set (&qfields::lavasuit_finished, G->time - 1.0f);
		{
			const SelfScope selfScope {Ent (p)};
			qc::CheckPowerups (game::self ());
		}
		float after = qc::MG3_T_LavaHurts (Ent (p));
		// dprint(sprintf("mg3test: lava suit %g s; lava/slime hurt (1 lava, 2 slime) before %g, wearing %g, worn out %g; respawns %g\n", t30, before, during, after, e.wai
		bi::dprint (
		    bi::sprintf (QS ("mg3test: lava suit %g s; lava/slime hurt (1 lava, 2 slime) before %g, wearing %g, worn out %g; respawns %g\n"),
		                 t30,
		                 before,
		                 during,
		                 after,
		                 E (e)->wait));
		t0 = QI ((t30 == 30.0f) && (before == 3.0f) && (during == 0.0f));
		t2 = after == 3.0f;
		t0 = QI (QF (t0) && t2);
		if (t0)
		{
			t2 = !E (p)->lavasuit_finished;
		}
		qc::VR_Test_Check (float (QF (t0) && t2), QS ("the lava suit: 30 s without lava or slime damage"));
		t0 = QI (QCPP_SEQ (E (e)->model, G->string_null));
		if (t0)
		{
			t2 = !E (e)->wait || E (e)->nextthink2 > G->time;
		}
		qc::VR_Test_Check (float (QF (t0) && t2), QS ("taken; with a wait it comes back"));
	}
	e = bi::find (G->world, fld::classname, QS ("item_head_hellknight")).ofs ();
	if (e)
	{
		int kt = E (e)->killtarget.id ();
		float sf = G->serverflags;
		bi::cvar_set (QS ("vr_mg3_bn_discovered"), QS ("0"));
		qc::MG3_T_Take (Ent (e));
		// dprint(sprintf("mg3test: head taken: serverflags %g -> %g skill %g discovered %g\n", sf, serverflags, cvar_hget(cvarh_skill), cvar_hget(cvarh_vr_mg3_bn_discover
		bi::dprint (bi::sprintf (QS ("mg3test: head taken: serverflags %g -> %g skill %g discovered %g\n"),
		                         sf,
		                         G->serverflags,
		                         QI (qbi::cvar_hget (G->cvarh_skill)),
		                         qbi::cvar_hget (G->cvarh_vr_mg3_bn_discovered)));
		// VR_Test_Check((serverflags & (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED)) == (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED) && cvar_hget(cvarh_skill) == 3, "the head t
		t0 = QI ((float)((int)G->serverflags & (int)192.0f) == 192.0f);
		if (t0)
		{
			t2 = qbi::cvar_hget (G->cvarh_skill) == 3.0f;
		}
		qc::VR_Test_Check (float (QF (t0) && t2), QS ("the head turns Bloody Nightmare on"));
		qc::VR_Test_Check (float (qbi::cvar_hget (G->cvarh_vr_mg3_bn_discovered) == 1.0f),
		                   QS ("and discovers it for good (the menu)"));
		t0 = QI (QCPP_SEQ (kt, G->string_null));
		if (!t0)
		{
			t2 = QCPP_ENOT (bi::find (G->world, fld::targetname, Str (kt)).ofs ());
		}
		qc::VR_Test_Check (float (QF (t0) || t2), QS ("its killtarget is gone"));
	}
	else
	{
		e = bi::find (G->world, fld::classname, QS ("item_health")).ofs ();
		float megas = 0.0f;
		while (frame.turn () && e)
		{
			if ((float)((int)E (e)->spawnflags & (int)qk::H_MEGA) != 0.0f)
			{
				megas = megas + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("item_health")).ofs ();
		}
		bi::dprint (bi::sprintf (QS ("mg3test: no head here (serverflags %g); megahealths %g\n"), G->serverflags, megas));
	}
	float hid = 0.0f;
	e = bi::nextent (G->world).ofs ();
	int first = G->world.ofs ();
	while (frame.turn () && e)
	{
		t0 = QI (E (e)->use == game::Fn (fnum::MG3_ItemSpawn));
		if (t0)
		{
			t2 = QCPP_SEQ (E (e)->model, G->string_null);
		}
		if (QF (t0) && t2)
		{
			hid = hid + 1.0f;
			if (!first)
			{
				first = e;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::dprint (bi::sprintf (QS ("mg3test: %g items wait for a trigger\n"), hid));
	if (first)
	{
		{
			const SelfScope selfScope2 {Ent (first)};
			QCALLD (E (first)->use);
		}
		qc::VR_Test_Check (float (QCPP_SNE (E (first)->model, G->string_null) && (E (first)->solid == qk::SOLID_TRIGGER)),
		                   QS ("a trigger-brought item appears when used"));
	}
	Ent (p).set (&qfields::health, 100.0f);
	qc::VR_Test_VerdictPart (QS ("items"));
}

// vr_mg3_test.qc:441
void MG3_T_Runes ()
{
	QCPP_FN (MG3_T_Runes);
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (QS ("mg3test"));
	float sf = G->serverflags;
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("item_sigil")).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (QCPP_SEQ (E (e)->model, G->string_null));
		if (t0)
		{
			t1 = QI (E (e)->use == game::Fn (fnum::MG3_ItemSpawn));
		}
		if (QF (t0) && QF (t1))
		{
			const SelfScope selfScope {Ent (e)};
			QCALLD (E (e)->use);
		}
		if (QI (QCPP_SNE (E (e)->model, G->string_null)))
		{
			float bit = E (e)->style;
			qc::MG3_T_Take (Ent (e));
			n = n + 1.0f;
			t1 = QI ((float)((int)G->serverflags & (int)bit));
			qc::VR_Test_Check (float (QCPP_SEQ (E (e)->model, G->string_null) && QF (t1)), QS ("a rune taken sets its bit"));
		}
		e = bi::find (Ent (e), fld::classname, QS ("item_sigil")).ofs ();
	}
	float t90 = qc::MG3_RuneCount ();
	bi::dprint (bi::sprintf (QS ("mg3test: %g runes taken: serverflags %g -> %g (runes %g)\n"), n, sf, G->serverflags, t90));
	qc::VR_Test_VerdictPart (QS ("runes"));
}

// vr_mg3_test.qc:458
float MG3_T_DoorOpen (Str door)
{
	QCPP_FN (MG3_T_DoorOpen);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float open = 0.0f;
	float all = 0.0f;
	int d = bi::find (G->world, fld::targetname, door).ofs ();
	while (frame.turn () && d)
	{
		if (QCPP_SEQ (E (d)->classname, QS ("door")))
		{
			all = all + 1.0f;
			int t0 = QI (E (d)->state == qk::STATE_TOP);
			if (!t0)
			{
				t1 = E (d)->state == qk::STATE_UP;
			}
			if (QF (t0) || t1)
			{
				open = open + 1.0f;
			}
		}
		d = bi::find (Ent (d), fld::targetname, door).ofs ();
	}
	if (!QI (all))
	{
		return -1.0f;
	}
	return open == all;
}

// vr_mg3_test.qc:465
void MG3_T_HubLate (Ent self)
{
	QCPP_FN (MG3_T_HubLate);
	qc::VR_Test_Begin (QS ("mg3test"));
	float r1 = qc::MG3_T_DoorOpen (QS ("rune_1"));
	float r2 = qc::MG3_T_DoorOpen (QS ("rune_2"));
	float r3 = qc::MG3_T_DoorOpen (QS ("rune_3"));
	float r4 = qc::MG3_T_DoorOpen (QS ("rune_4"));
	float ex = qc::MG3_T_DoorOpen (QS ("exit"));
	float t90 = qc::MG3_RuneCount ();
	bi::dprint (bi::sprintf (QS ("mg3test: hub with serverflags %g (%g runes): rune doors %g %g %g %g, exit %g\n"),
	                         G->serverflags,
	                         t90,
	                         r1,
	                         r2,
	                         r3,
	                         r4,
	                         ex));
	// VR_Test_Check(r1 == !!(serverflags & 1) && r2 == !!(serverflags & 2) && r3 == !!(serverflags & 4) && r4 == !!(serverflags & 8), "each rune's doors open with tha
	qc::VR_Test_Check (float ((r1 == (!(!(float)((int)G->serverflags & (int)1.0f)))) &&
	                          (r2 == (!(!(float)((int)G->serverflags & (int)2.0f)))) &&
	                          (r3 == (!(!(float)((int)G->serverflags & (int)4.0f)))) &&
	                          (r4 == (!(!(float)((int)G->serverflags & (int)8.0f))))),
	                   QS ("each rune's doors open with that rune only"));
	qc::VR_Test_Check (float (ex == float (qc::MG3_RuneCount () == 4.0f)), QS ("the exit opens with all four runes only"));
	qc::VR_Test_VerdictPart (QS ("hub"));
	bi::remove (self);
}

// vr_mg3_test.qc:475
void MG3_T_Hub ()
{
	QCPP_FN (MG3_T_Hub);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	G->MG3_T_player = Ent (p);
	qc::MG_T_Fire (QS ("runecheck"), Ent (p));
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::think, game::Fn (fnum::MG3_T_HubLate));
	Ent (e).set (&qfields::nextthink, G->time + 6.0f);
}

// vr_mg3_test.qc:481
void MG3_T_RuneReport ()
{
	QCPP_FN (MG3_T_RuneReport);
	float mon = 0.0f;
	float items = 0.0f;
	float inter = 0.0f;
	float corpses = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && !E (e)->vr_corpse_placed) || E (e)->MG_deferred)
		{
			mon = mon + 1.0f;
		}
		else if ((float)((int)E (e)->flags & (int)qk::FL_ITEM) != 0.0f)
		{
			items = items + 1.0f;
		}
		if (QCPP_SEQ (E (e)->classname, QS ("info_intermission")))
		{
			inter = inter + 1.0f;
		}
		// (a placed body: vr_mg_corpses.qc)
		if (QCPP_SEQ (E (e)->classname, QS ("misc_corpse")) || E (e)->vr_corpse_placed)
		{
			corpses = corpses + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// dprint(sprintf("mg3test: %s with %g runes: %g monsters, %g items, %g intermission views, %g corpses (total_monsters %g)\n", mapname, MG3_RuneCount(), mon, items
	float t90 = qc::MG3_RuneCount ();
	bi::dprint (
	    bi::sprintf (QS ("mg3test: %s with %g runes: %g monsters, %g items, %g intermission views, %g corpses (total_monsters %g)\n"),
	                 G->mapname,
	                 t90,
	                 mon,
	                 items,
	                 inter,
	                 corpses,
	                 G->total_monsters));
}

// vr_mg3_test.qc:499
float MG3_T_Named (Str tname)
{
	QCPP_FN (MG3_T_Named);
	return !QCPP_ENOT (bi::find (G->world, fld::targetname, tname).ofs ());
}

// vr_mg3_test.qc:500
void MG3_T_Skill (Str msg)
{
	QCPP_FN (MG3_T_Skill);
	int t0 = I (86271); // (read before written on a path: the VM's slot)
	int b = bi::find (G->world, fld::classname, QS ("trigger_relay_setskill")).ofs ();
	while (frame.turn ())
	{
		if (b)
		{
			t0 = QI (QCPP_SNE (E (b)->message, msg));
		}
		t0 = QI (QF (b) && QF (t0));
		if (!t0)
			break;
		b = bi::find (Ent (b), fld::classname, QS ("trigger_relay_setskill")).ofs ();
	}
	if (b)
	{
		qc::MG3_T_Use (Ent (b));
	}
}

// vr_mg3_test.qc:505
void MG3_T_SkillButtons ()
{
	QCPP_FN (MG3_T_SkillButtons);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (QS ("mg3test"));
	float t0 = qc::MG3_T_Named (QS ("head"));
	float t1 = qc::MG3_T_Named (QS ("bn_button"));
	float t2 = qc::MG3_T_Named (QS ("buttons"));
	float t90 = qc::MG3_T_Named (QS ("ng"));
	bi::dprint (
	    bi::sprintf (QS ("mg3test: hub serverflags %g: head %g bn_button %g buttons %g ng %g\n"), G->serverflags, t0, t1, t2, t90));
	if (!QI (bi::find (G->world, fld::classname, QS ("trigger_relay_setskill")).bits ()))
	{
		bi::dprint (QS ("mg3test: no skill buttons here\n"));
		return;
	}
	bi::cvar_set (QS ("vr_mg3_bn_discovered"), QS ("0"));
	qc::MG3_T_Skill (QS ("4"));
	// VR_Test_Check((serverflags & (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED)) == (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED) && cvar_hget(cvarh_skill) == 3 && cvar_hget
	qc::VR_Test_Check (float (((float)((int)G->serverflags & (int)192.0f) == 192.0f) &&
	                          (qbi::cvar_hget (G->cvarh_skill) == 3.0f) &&
	                          (qbi::cvar_hget (G->cvarh_vr_mg3_bn_discovered) == 1.0f)),
	                   QS ("skill 4: Bloody Nightmare on and found, skill 3"));
	qc::MG3_T_Skill (QS ("1"));
	// VR_Test_Check(!(serverflags & MG3_SF_BN_ACTIVE) && (serverflags & MG3_SF_BN_DISCOVERED) && cvar_hget(cvarh_skill) == 1, "skill 1: Bloody Nightmare off, skill 1"
	t1 = (float)((int)G->serverflags & (int)qk::MG3_SF_BN_DISCOVERED);
	qc::VR_Test_Check (float ((!(float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE)) && t1 &&
	                          (qbi::cvar_hget (G->cvarh_skill) == 1.0f)),
	                   QS ("skill 1: Bloody Nightmare off, skill 1"));
	qc::MG3_T_Skill (QS ("4"));
	qc::VR_Test_Check (float ((float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE) &&
	                          (qbi::cvar_hget (G->cvarh_skill) == 3.0f)),
	                   QS ("skill 4 again: on"));
	qc::VR_Test_VerdictPart (QS ("skill"));
}

// vr_mg3_test.qc:520
void MG3_T_Holster (Ent p, float slot, float wid)
{
	const FnFrame frame (fnum::MG3_T_Holster);
	int wi = qc::WeaponInst_Carried (wid, 1.0f, 0.0f).ofs ();
	int m = qc::WeaponIdToModel (wid, 0.0f).id ();
	if (slot == 0.0f)
	{
		p.set (&qfields::holsterweapon0, wid);
		p.set (&qfields::holsterweaponflags0, 0.0f);
		p.set (&qfields::holsterweaponinst0, Ent (wi));
		p.set (&qfields::holsterweaponmodel0, game::Str (m));
	}
	if (slot == 1.0f)
	{
		p.set (&qfields::holsterweapon1, wid);
		p.set (&qfields::holsterweaponflags1, 0.0f);
		p.set (&qfields::holsterweaponinst1, Ent (wi));
		p.set (&qfields::holsterweaponmodel1, game::Str (m));
	}
	if (slot == 2.0f)
	{
		p.set (&qfields::holsterweapon2, wid);
		p.set (&qfields::holsterweaponflags2, 0.0f);
		p.set (&qfields::holsterweaponinst2, Ent (wi));
		p.set (&qfields::holsterweaponmodel2, game::Str (m));
	}
	if (slot == 3.0f)
	{
		p.set (&qfields::holsterweapon3, wid);
		p.set (&qfields::holsterweaponflags3, 0.0f);
		p.set (&qfields::holsterweaponinst3, Ent (wi));
		p.set (&qfields::holsterweaponmodel3, game::Str (m));
	}
	if (slot == 4.0f)
	{
		p.set (&qfields::holsterweapon4, wid);
		p.set (&qfields::holsterweaponflags4, 0.0f);
		p.set (&qfields::holsterweaponinst4, Ent (wi));
		p.set (&qfields::holsterweaponmodel4, game::Str (m));
	}
	if (slot == 5.0f)
	{
		p.set (&qfields::holsterweapon5, wid);
		p.set (&qfields::holsterweaponflags5, 0.0f);
		p.set (&qfields::holsterweaponinst5, Ent (wi));
		p.set (&qfields::holsterweaponmodel5, game::Str (m));
	}
}

// vr_mg3_test.qc:530
void MG3_T_SeedLoadout ()
{
	QCPP_FN (MG3_T_SeedLoadout);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_Holster(p, 0, WID_SUPER_SHOTGUN); MG3_T_Holster(p, 1, WID_LIGHTNING); MG3_T_Holster(p, 2, WID_FIST);
	qc::MG3_T_Holster (Ent (p), 0.0f, WID_SUPER_SHOTGUN);
	qc::MG3_T_Holster (Ent (p), 1.0f, WID_LIGHTNING);
	qc::MG3_T_Holster (Ent (p), 2.0f, 0.0f);
	// MG3_T_Holster(p, 3, WID_SWORD); MG3_T_Holster(p, 4, WID_SHOTGUN); MG3_T_Holster(p, 5, WID_MJOLNIR);
	qc::MG3_T_Holster (Ent (p), 3.0f, WID_SWORD);
	qc::MG3_T_Holster (Ent (p), 4.0f, 4.0f);
	qc::MG3_T_Holster (Ent (p), 5.0f, 3.0f);
	Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)qk::IT_ARMOR2));
	Ent (p).set (&qfields::armortype, 0.600000024f);
	Ent (p).set (&qfields::armorvalue, 120.0f);
	Ent (p).set (&qfields::ammo_shells, 40.0f);
	Ent (p).set (&qfields::ammo_nails, 50.0f);
	Ent (p).set (&qfields::ammo_rockets, 10.0f);
	Ent (p).set (&qfields::ammo_cells, 30.0f);
	bi::dprint (QS ("mg3test: seeded holsters 5 11 0 13 4 3 (hands empty), yellow armour 120, ammo 40 50 10 30\n"));
}

// vr_mg3_test.qc:538
void MG3_T_CheckLoadout ()
{
	QCPP_FN (MG3_T_CheckLoadout);
	float ternary;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	qc::VR_Test_Begin (QS ("mg3test"));
	// dprint(sprintf("mg3test: loadout serverflags %g skill %g bloody %g: hands %g/%g holsters %g %g", serverflags, skill, MG3_bloody, p.weapon, p.weapon2, p.holsterw
	bi::dprint (bi::sprintf (QS ("mg3test: loadout serverflags %g skill %g bloody %g: hands %g/%g holsters %g %g"),
	                         G->serverflags,
	                         G->skill,
	                         G->MG3_bloody,
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (p)->holsterweapon0,
	                         E (p)->holsterweapon1));
	bi::dprint (bi::sprintf (QS (" %g %g %g %g items %g armour %g"),
	                         E (p)->holsterweapon2,
	                         E (p)->holsterweapon3,
	                         E (p)->holsterweapon4,
	                         E (p)->holsterweapon5,
	                         E (p)->items,
	                         E (p)->armorvalue));
	// (sprintf: 8 arguments at most)
	bi::dprint (
	    bi::sprintf (QS (" ammo %g %g %g %g\n"), E (p)->ammo_shells, E (p)->ammo_nails, E (p)->ammo_rockets, E (p)->ammo_cells));
	if (!QI ((float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE)))
	{
		bi::dprint (QS ("mg3test: not a Bloody Nightmare game: nothing stripped\n"));
		return;
	}
	// float ssg = (MG3_bloody & MG3_BLOODY_SSG) ? WID_SUPER_SHOTGUN : WID_FIST;
	if ((float)((int)G->MG3_bloody & (int)qk::MG3_BLOODY_SSG) != 0.0f)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	float ssg = ternary;
	// && p.holsterweapon4 == WID_SHOTGUN && p.holsterweapon5 == WID_MJOLNIR, "holsters: guns and sword gone, the axe back in its holster, shotgun and Super Axe kept")
	qc::VR_Test_Check (float ((E (p)->holsterweapon0 == ssg) && (E (p)->holsterweapon1 == WID_FIST) &&
	                          (E (p)->holsterweapon2 == WID_AXE) && (E (p)->holsterweapon3 == WID_FIST) &&
	                          (E (p)->holsterweapon4 == WID_SHOTGUN) && (E (p)->holsterweapon5 == WID_MJOLNIR)),
	                   QS ("holsters: guns and sword gone, the axe back in its holster, shotgun and Super Axe kept"));
	qc::VR_Test_Check (float ((float)((int)E (p)->items & (int)qk::IT_ARMOR2) && (E (p)->armorvalue == 120.0f) &&
	                          (E (p)->ammo_nails == 50.0f) && (E (p)->ammo_rockets == 10.0f)),
	                   QS ("armour and ammunition kept"));
	qc::VR_Test_VerdictPart (QS ("strip"));
}

// vr_mg3_test.qc:551
void MG3_T_BNDamage ()
{
	QCPP_FN (MG3_T_BNDamage);
	float t0 = F (86271); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	qc::VR_Test_Begin (QS ("mg3test"));
	int m = bi::nextent (G->world).ofs ();
	while (frame.turn ())
	{
		if (m)
		{
			t0 = !((float)((int)E (m)->flags & (int)qk::FL_MONSTER) && (E (m)->health > 100.0f) && E (m)->takedamage);
		}
		t0 = QF (m) && t0;
		if (!QI (t0))
			break;
		m = bi::nextent (Ent (m)).ofs ();
	}
	if (!m)
	{
		bi::dprint (QS ("mg3test: no monster for the damage check\n"));
		return;
	}
	float mh = E (m)->health;
	qc::T_Damage (Ent (m), Ent (p), Ent (p), 50.0f);
	float dealt = mh - E (m)->health;
	QSETF (p, fld::flags, 350533, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
	Ent (p).set (&qfields::health, 100.0f);
	Ent (p).set (&qfields::armorvalue, 0.0f);
	Ent (p).set (&qfields::armortype, 0.0f);
	qc::T_Damage (Ent (p), Ent (m), Ent (m), 10.0f);
	float taken = 100.0f - E (p)->health;
	Ent (p).set (&qfields::health, 100.0f);
	float bn = !(!(float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE));
	bi::dprint (bi::sprintf (QS ("mg3test: Bloody Nightmare %g: 50 on a %s deals %g; 10 from it takes %g\n"),
	                         bn,
	                         E (m)->classname.bits (),
	                         dealt,
	                         taken));
	qc::VR_Test_Check (float ((dealt == (bn != 0.0f ? 40.0f : 50.0f)) && (taken == (bn != 0.0f ? 12.0f : 10.0f))),
	                   QS ("Bloody Nightmare: 80% dealt, 120% taken (else 100%)"));
	qc::VR_Test_VerdictPart (QS ("damage"));
}

// vr_mg3_test.qc:574
void MG3_T_RouteReport ()
{
	QCPP_FN (MG3_T_RouteReport);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	// dprint(sprintf("mg3route: report map %s skill %g serverflags %g runes %g intermission %g\n", mapname, skill, serverflags, MG3_RuneCount(), intermission_running)
	float t90 = qc::MG3_RuneCount ();
	bi::dprint (bi::sprintf (QS ("mg3route: report map %s skill %g serverflags %g runes %g intermission %g\n"),
	                         G->mapname,
	                         G->skill,
	                         G->serverflags,
	                         t90,
	                         G->intermission_running));
	bi::dprint (bi::sprintf (QS ("mg3route: player health %g max %g armor %g shells %g nails %g rockets %g cells %g\n"),
	                         E (p)->health,
	                         E (p)->max_health,
	                         E (p)->armorvalue,
	                         E (p)->ammo_shells,
	                         E (p)->ammo_nails,
	                         E (p)->ammo_rockets,
	                         E (p)->ammo_cells));
	bi::dprint (bi::sprintf (QS ("mg3route: masks %g %g %g %g %g bloody %g"),
	                         G->MG3_upgrade_health,
	                         G->MG3_upgrade_shells,
	                         G->MG3_upgrade_nails,
	                         G->MG3_upgrade_rockets,
	                         G->MG3_upgrade_cells,
	                         G->MG3_bloody));
	// dprint(sprintf(" caps %g %g %g %g %g\n", VR_MaxHealth(p), VR_MaxAmmo(p, AID_SHELLS), VR_MaxAmmo(p, AID_NAILS), VR_MaxAmmo(p, AID_ROCKETS), VR_MaxAmmo(p, AID_CEL
	float t0 = qc::VR_MaxHealth (Ent (p));
	float t1 = qc::VR_MaxAmmo (Ent (p), qk::AID_SHELLS);
	float t2 = qc::VR_MaxAmmo (Ent (p), qk::AID_NAILS);
	float t3 = qc::VR_MaxAmmo (Ent (p), qk::AID_ROCKETS);
	bi::dprint (bi::sprintf (QS (" caps %g %g %g %g %g\n"), t0, t1, t2, t3, qc::VR_MaxAmmo (Ent (p), 4.0f)));
	bi::dprint (bi::sprintf (QS ("mg3route: hands %g/%g clips %g/%g ids %g/%g\n"),
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (E (p)->weaponinst)->wi_clip,
	                         E (E (p)->weaponinst2)->wi_clip,
	                         E (E (p)->weaponinst)->wi_uid,
	                         E (E (p)->weaponinst2)->wi_uid));
	bi::dprint (bi::sprintf (QS ("mg3route: holsters %g %g %g %g %g %g"),
	                         E (p)->holsterweapon0,
	                         E (p)->holsterweapon1,
	                         E (p)->holsterweapon2,
	                         E (p)->holsterweapon3,
	                         E (p)->holsterweapon4,
	                         E (p)->holsterweapon5));
	bi::dprint (bi::sprintf (QS (" clips %g %g %g %g %g %g"),
	                         E (E (p)->holsterweaponinst0)->wi_clip,
	                         E (E (p)->holsterweaponinst1)->wi_clip,
	                         E (E (p)->holsterweaponinst2)->wi_clip,
	                         E (E (p)->holsterweaponinst3)->wi_clip,
	                         E (E (p)->holsterweaponinst4)->wi_clip,
	                         E (E (p)->holsterweaponinst5)->wi_clip));
	bi::dprint (bi::sprintf (QS (" ids %g %g %g %g %g %g\n"),
	                         E (E (p)->holsterweaponinst0)->wi_uid,
	                         E (E (p)->holsterweaponinst1)->wi_uid,
	                         E (E (p)->holsterweaponinst2)->wi_uid,
	                         E (E (p)->holsterweaponinst3)->wi_uid,
	                         E (E (p)->holsterweaponinst4)->wi_uid,
	                         E (E (p)->holsterweaponinst5)->wi_uid));
}

// vr_mg3_test.qc:591
Str MG3_T_RouteMap (float i)
{
	QCPP_FN (MG3_T_RouteMap);
	if (i == 1.0f)
	{
		return QS ("start");
	}
	if (i == 2.0f)
	{
		return QS ("map1");
	}
	if (i == 3.0f)
	{
		return QS ("map2");
	}
	if (i == 4.0f)
	{
		return QS ("map2b");
	}
	if (i == 5.0f)
	{
		return QS ("map3");
	}
	if (i == 6.0f)
	{
		return QS ("map4");
	}
	if (i == 7.0f)
	{
		return QS ("map5");
	}
	if (i == 8.0f)
	{
		return QS ("map6");
	}
	if (i == 9.0f)
	{
		return QS ("map7");
	}
	if (i == 10.0f)
	{
		return QS ("map8");
	}
	if (i == 11.0f)
	{
		return QS ("hub");
	}
	if (i == 12.0f)
	{
		return QS ("secret1");
	}
	if (i == 13.0f)
	{
		return QS ("secret2");
	}
	if (i == 14.0f)
	{
		return QS ("secret3");
	}
	if (i == 15.0f)
	{
		return QS ("secret4");
	}
	if (i == 16.0f)
	{
		return QS ("secret5");
	}
	if (i == 17.0f)
	{
		return QS ("secret6");
	}
	if (i == 18.0f)
	{
		return QS ("boss");
	}
	if (i == 19.0f)
	{
		return QS ("boss2");
	}
	return QS ("");
}

// vr_mg3_test.qc:599
void MG3_T_RouteWalk (float m, float nth)
{
	QCPP_FN (MG3_T_RouteWalk);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!p)
	{
		return;
	}
	int dest = qc::MG3_T_RouteMap (m).id ();
	int cl_ = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
	float t0 = bi::strlen (Str (dest)) != 0.0f;
	if (QI (t0))
	{
		while (frame.turn ())
		{
			if (cl_)
			{
				t0 = QCPP_SNE (E (cl_)->map, dest);
			}
			t0 = QF (cl_) && t0;
			if (!QI (t0))
				break;
			cl_ = bi::find (Ent (cl_), fld::classname, QS ("trigger_changelevel")).ofs ();
		}
		t0 = QF (cl_) && (nth >= 1.0f);
		if (QI (t0))
		{
			cl_ = bi::find (Ent (cl_), fld::classname, QS ("trigger_changelevel")).ofs ();
			while (frame.turn ())
			{
				if (cl_)
				{
					t0 = QCPP_SNE (E (cl_)->map, dest);
				}
				t0 = QF (cl_) && t0;
				if (!QI (t0))
					break;
				cl_ = bi::find (Ent (cl_), fld::classname, QS ("trigger_changelevel")).ofs ();
			}
		}
	}
	if (!cl_)
	{
		bi::dprint (bi::sprintf (QS ("mg3route: walk %s no exit to %s\n"), G->mapname, dest));
		return;
	}
	bi::setorigin (Ent (p), qc::MG1_H_SpotIn (Ent (cl_), Ent (p)));
	if (!QI (G->MG1_H_spotfound))
	{
		Ent (p).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	}
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::dprint (
	    bi::sprintf (QS ("mg3route: walk %s -> %s fits %g\n"), G->mapname, E (cl_)->map.bits (), G->MG1_H_spotfound));
	qc::MG1_H_Presser ();
}

// vr_mg3_test.qc:616
void MG3_T_RouteFrame ()
{
	QCPP_FN (MG3_T_RouteFrame);
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_test);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if ((request >= 100.0f) && (request < 140.0f))
	{
		qc::MG3_T_RouteWalk (qbi::floor ((request - 100.0f) / 2.0f), (float)((int)(request - 100.0f) & (int)1.0f));
		return;
	}
	if (request == 31.0f)
	{
		qc::MG3_T_RouteReport ();
		return;
	}
	if (request == 32.0f)
	{
		// (vr_mg_hub_test.qc: hands' magazines 3/7, holsters' 1..6, health 73, shells 42)
		qc::MG1_H_Route (20.0f);
		qc::MG3_SetUpgradeMask (qk::MG3_UPGRADE_HEALTH, 5.0f);
		qc::MG3_SetUpgradeMask (qk::AID_SHELLS, 2.0f);
		qc::MG3_SetUpgradeMask (qk::AID_NAILS, 8192.0f);
		qc::MG3_SetUpgradeMask (qk::AID_ROCKETS, 16384.0f);
		qc::MG3_SetUpgradeMask (qk::AID_CELLS, 1.0f);
		if (p)
		{
			Ent (p).set (&qfields::max_health, qc::VR_MaxHealth (Ent (p)));
		}
		bi::dprint (QS ("mg3route: seeded equipment and masks 5 2 8192 16384 1\n"));
		return;
	}
	float t0 = (request >= 40.0f) && (request <= 43.0f);
	if (QI (t0))
	{
		int b = bi::find (G->world, fld::classname, QS ("trigger_setskill")).ofs ();
		while (frame.turn ())
		{
			if (b)
			{
				t0 = bi::stof (E (b)->message) != (request - 40.0f);
			}
			t0 = QF (b) && t0;
			if (!QI (t0))
				break;
			b = bi::find (Ent (b), fld::classname, QS ("trigger_setskill")).ofs ();
		}
		if (QF (b) && QF (p))
		{
			G->MG3_T_player = Ent (p);
			qc::MG3_T_Touch (Ent (b));
		}
		bi::dprint (bi::sprintf (QS ("mg3route: skill brush %g found %g: skill cvar %g\n"),
		                         request - 40.0f,
		                         float (!QCPP_ENOT (b)),
		                         qbi::cvar_hget (G->cvarh_skill)));
		return;
	}
	if ((request == 35.0f) && QF (p))
	{
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::T_Damage (Ent (p), G->world, G->world, E (p)->health + 1000.0f);
		bi::dprint (bi::sprintf (QS ("mg3route: died health %g deadflag %g\n"), E (p)->health, E (p)->deadflag));
		qc::MG1_H_Presser ();
		return;
	}
	if (request == 36.0f)
	{
		G->serverflags = (float)((int)G->serverflags | (int)qk::MG3_SF_RUNES);
		bi::dprint (bi::sprintf (QS ("mg3route: four runes given: serverflags %g\n"), G->serverflags));
		return;
	}
	if (request == 37.0f)
	{
		qc::MG1_H_Presser ();
		return;
	}
	if (request == 38.0f)
	{
		qc::MG1_H_Presser ();
		int pr = bi::find (G->world, fld::classname, QS ("mghub_presser")).ofs ();
		if (pr)
		{
			Ent (pr).set (&qfields::cnt, 1.0f);
		}
	}
}

// vr_mg3_test.qc:648
void MG3_T_PressButton (float k)
{
	QCPP_FN (MG3_T_PressButton);
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int b = bi::nextent (G->world).ofs ();
	float n = 0.0f;
	while (frame.turn () && b)
	{
		int t0 = QI (QCPP_SEQ (E (b)->classname, QS ("func_button")));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (b)->classname, QS ("func_axe_button")));
		}
		if (QF (t0) || QF (t1))
		{
			if (n == k)
			{
				break;
			}
			n = n + 1.0f;
		}
		b = bi::nextent (Ent (b)).ofs ();
	}
	if (QCPP_ENOT (b) || QCPP_ENOT (p))
	{
		bi::dprint (bi::sprintf (QS ("mg3btn: no button %g (%g buttons)\n"), k, n));
		return;
	}
	bi::dprint (bi::sprintf (QS ("mg3btn: press %g %s %s target %s killtarget %s health %g\n"),
	                         k,
	                         E (b)->classname.bits (),
	                         E (b)->model.bits (),
	                         E (b)->target.bits (),
	                         E (b)->killtarget.bits (),
	                         E (b)->health));
	G->MG3_T_player = Ent (p);
	if (E (b)->health > 0.0f)
	{
		qc::T_Damage (Ent (b), Ent (p), Ent (p), E (b)->health + 1.0f);
		return;
	}
	qc::MG3_T_Touch (Ent (b));
}

// vr_mg3_test.qc:668
void MG3_T_KillMonster (float k)
{
	QCPP_FN (MG3_T_KillMonster);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int m = bi::nextent (G->world).ofs ();
	float n = 0.0f;
	while (frame.turn () && m)
	{
		float t0 = QCPP_SEQ (bi::substring (E (m)->classname, 0.0f, 8.0f).id (), QS ("monster_"));
		if (QI (t0))
		{
			if (n == k)
			{
				break;
			}
			n = n + 1.0f;
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	if (QCPP_ENOT (m) || QCPP_ENOT (p))
	{
		bi::dprint (bi::sprintf (QS ("mg3kill: no monster %g (%g monsters)\n"), k, n));
		return;
	}
	bi::dprint (bi::sprintf (QS ("mg3kill: kill %g %s target %s health %g\n"),
	                         k,
	                         E (m)->classname.bits (),
	                         E (m)->target.bits (),
	                         E (m)->health));
	if (E (m)->health <= 0.0f)
	{
		return;
	}
	glm::vec3 kmid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	int bomb = bi::spawn ().ofs ();
	bi::setorigin (Ent (bomb), kmid);
	Ent (bomb).set (&qfields::owner, Ent (p));
	qc::T_RadiusDamage (Ent (bomb), Ent (p), 160.0f + (E (m)->health * 2.0f), G->world);
	bi::remove (Ent (bomb));
	bi::traceline (E (p)->origin, kmid, 1.0f, Ent (p));
	bi::dprint (bi::sprintf (QS ("mg3kill: killed %g health %g trace %g\n"), k, E (m)->health, G->trace_fraction));
}

// vr_mg3_test.qc:692
void MG3_T_RuneState ()
{
	QCPP_FN (MG3_T_RuneState);
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int e = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (e)
	{
		bi::dprint (bi::sprintf (QS ("mg3rune: player at %v\n"), E (e)->origin));
	}
	e = bi::find (G->world, fld::classname, QS ("item_sigil")).ofs ();
	while (frame.turn () && e)
	{
		bi::dprint (bi::sprintf (QS ("mg3rune: sigil %s %s solid %g modelindex %g\n"),
		                         E (e)->targetname.bits (),
		                         QI (QCPP_SNE (E (e)->model, G->string_null)) ? QS ("there").id () : QS ("hidden").id (),
		                         E (e)->solid,
		                         E (e)->modelindex));
		e = bi::find (Ent (e), fld::classname, QS ("item_sigil")).ofs ();
	}
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (QCPP_SEQ (E (e)->classname, QS ("trigger_once")));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, QS ("trigger_multiple")));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (t0)
		{
			t1 = QI (QCPP_SNE (E (e)->targetname, G->string_null));
		}
		if (QF (t0) && QF (t1))
		{
			bi::dprint (
			    bi::sprintf (QS ("mg3rune: trigger %s %s\n"),
			                 E (e)->targetname.bits (),
			                 E (e)->use == game::Fn (fnum::trigger_multiple) ? QS ("waiting").id () : QS ("armed").id ()));
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// vr_mg3_test.qc:708
void MG3_T_Sacrifices ()
{
	QCPP_FN (MG3_T_Sacrifices);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("misc_sacrifice")).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, QS ("misc_sacrifice")).ofs ();
		if (QI (QCPP_SNE (E (e)->targetname, QS ("rune_sacrifice"))))
		{
			int os = G->self.ofs ();
			int oa = G->activator.ofs ();
			G->self = Ent (e);
			G->activator = G->MG3_T_player;
			QCALLD (E (e)->use);
			G->self = Ent (os);
			G->activator = Ent (oa);
			n = n + 1.0f;
		}
		e = nx;
	}
	bi::dprint (bi::sprintf (QS ("mg3rune: %g sacrifices made\n"), n));
}

// vr_mg3_test.qc:723
void MG3_TestFrame ()
{
	QCPP_FN (MG3_TestFrame);
	int ip;
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_test);
	if (!QI (request))
	{
		return;
	}
	bool t1 = request <= 38.0f;
	if ((((request >= 31.0f) && t1) || ((request >= 40.0f) && (request <= 43.0f)) ||
	     ((request >= 100.0f) && (request < 140.0f))) &&
	    qc::MG3_Campaign ())
	{
		int ros = G->self.ofs ();
		int roo = G->other.ofs ();
		int roa = G->activator.ofs ();
		qc::MG3_T_RouteFrame ();
		G->self = Ent (ros);
		G->other = Ent (roo);
		G->activator = Ent (roa);
		bi::cvar_set (QS ("vr_mg3_test"), QS ("0"));
		return;
	}
	bi::cvar_set (QS ("vr_mg3_test"), QS ("0"));
	// any campaign
	if ((request == 4.0f) || (request == 6.0f) || (request == 7.0f))
	{
		int os = G->self.ofs ();
		int oo = G->other.ofs ();
		int oa = G->activator.ofs ();
		if (request == 4.0f)
		{
			qc::MG3_T_Caps ();
		}
		else if (request == 6.0f)
		{
			qc::MG3_T_Triggers ();
		}
		else
		{
			qc::MG3_T_Repeaters ();
		}
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
		return;
	}
	if (!QI (qc::MG3_Campaign ()))
	{
		bi::dprint (QS ("mg3test: Dawn of the Machine campaign required (Official Campaigns, or vr_campaign_native mg3)\n"));
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	if (request == 1.0f)
	{
		qc::MG3_T_Report ();
		// seed every slot with a distinct mask (map1, map3, map2b, secret6 bits...)
	}
	else if (request == 2.0f)
	{
		qc::MG3_SetUpgradeMask (qk::MG3_UPGRADE_HEALTH, 5.0f);
		qc::MG3_SetUpgradeMask (qk::AID_SHELLS, 2.0f);
		qc::MG3_SetUpgradeMask (qk::AID_NAILS, 8192.0f);
		// MG3_SetUpgradeMask(AID_ROCKETS, 16384); MG3_SetUpgradeMask(AID_CELLS, 1); MG3_SetBloodyBits(MG3_BLOODY_SG | MG3_BLOODY_SSG);
		qc::MG3_SetUpgradeMask (qk::AID_ROCKETS, 16384.0f);
		qc::MG3_SetUpgradeMask (qk::AID_CELLS, qk::MG3_BLOODY_SG);
		qc::MG3_SetBloodyBits (3.0f);
		bi::dprint (QS ("mg3test: seeded masks 5 2 8192 16384 1 bloody 3\n"));
		qc::MG3_T_Report ();
		// one more health bit this level (a death's restart takes it back: the level-start masks)
	}
	else if (request == 3.0f)
	{
		qc::MG3_SetUpgradeMask (qk::MG3_UPGRADE_HEALTH,
		                        (float)((int)qc::MG3_UpgradeMask (qk::MG3_UPGRADE_HEALTH) | (int)64.0f));
		bi::dprint (QS ("mg3test: added health bit 64\n"));
		qc::MG3_T_Report ();
	}
	else if (request == 5.0f)
	{
		qc::MG3_T_Collect ();
	}
	else if (request == 8.0f)
	{
		qc::MG3_T_Keys ();
	}
	else if (request == 9.0f)
	{
		qc::MG3_T_Items ();
	}
	else if (request == 10.0f)
	{
		qc::MG3_T_Runes ();
	}
	else if (request == 11.0f)
	{
		qc::MG3_T_Hub ();
	}
	else if (request == 12.0f)
	{
		qc::MG3_T_RuneReport ();
	}
	else if (request == 15.0f)
	{
		qc::MG3_T_SkillButtons ();
	}
	else if (request == 16.0f)
	{
		qc::MG3_T_SeedLoadout ();
	}
	else if (request == 17.0f)
	{
		qc::MG3_T_CheckLoadout ();
	}
	else if (request == 18.0f)
	{
		qc::MG3_T_BNDamage ();
		// walk into this map's first changelevel (its route)
	}
	else if (request == 13.0f)
	{
		int cl_ = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
		int pl = bi::find (G->world, fld::classname, QS ("player")).ofs ();
		if (QF (cl_) && QF (pl))
		{
			bi::dprint (bi::sprintf (QS ("mg3test: changelevel to %s\n"), E (cl_)->map.bits ()));
			G->MG3_T_player = Ent (pl);
			qc::MG3_T_Touch (Ent (cl_));
		}
		// Bloody Nightmare's new game (upstream impulse 223 + 224): its flags and skill 3
	}
	else if (request == 19.0f)
	{
		G->serverflags = (float)((int)(float)((int)(float)((int)G->serverflags | (int)qk::MG3_SF_BN_ACTIVE) |
		                                      (int)qk::MG3_SF_BN_DISCOVERED) |
		                         (int)qk::MG3_SF_BN_NEWGAME);
		bi::cvar_set (QS ("skill"), QS ("3"));
		G->skill = 3.0f;
		bi::dprint (bi::sprintf (QS ("mg3test: Bloody Nightmare new game: serverflags %g\n"), G->serverflags));
		// walk into the exit to secret2 (the hub's final one)
	}
	else
	{
		float t0 = request == 20.0f;
		if (QI (t0))
		{
			int cl2 = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
			while (frame.turn ())
			{
				if (cl2)
				{
					t0 = QCPP_SNE (E (cl2)->map, QS ("secret2"));
				}
				t0 = QF (cl2) && t0;
				if (!QI (t0))
					break;
				cl2 = bi::find (Ent (cl2), fld::classname, QS ("trigger_changelevel")).ofs ();
			}
			int pl2 = bi::find (G->world, fld::classname, QS ("player")).ofs ();
			if (QF (cl2) && QF (pl2))
			{
				G->MG3_T_player = Ent (pl2);
				qc::MG3_T_Touch (Ent (cl2));
				bi::dprint (bi::sprintf (QS ("mg3test: the exit to %s leads to %s\n"), E (cl2)->map.bits (), G->nextmap));
			}
		}
		else if (request == 21.0f)
		{
			bi::dprint (bi::sprintf (QS ("mg3test: Chthon beaten, serverflags %g\n"), G->serverflags));
			qc::MG3_BossEnding ();
		}
		else if (request == 22.0f)
		{
			bi::dprint (QS ("mg3test: Shub beaten\n"));
			qc::MG3_ShubEnding ();
		}
		else if ((request >= 200.0f) && (request < 300.0f))
		{
			qc::MG3_T_PressButton (request - 200.0f);
		}
		else if ((request >= 300.0f) && (request < 1300.0f))
		{
			qc::MG3_T_KillMonster (request - 300.0f);
		}
		else
		{
			switch (qcpp_case (request))
			{
				case 23:
					qc::MG3_T_RuneState ();
					break;
				case 24:
					G->MG3_T_player = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
					qc::MG3_T_Sacrifices ();
					// leave the intermission (a button press)
					break;
				case 14:
					ip = bi::find (G->world, fld::classname, QS ("player")).ofs ();
					bi::dprint (
					    bi::sprintf (QS ("mg3test: intermission %g, next map %s\n"), G->intermission_running, G->nextmap));
					if (G->intermission_running && QF (ip))
					{
						G->self = Ent (ip);
						qc::ExitIntermission ();
					}
					break;
				default:
					bi::dprint (bi::sprintf (QS ("mg3test: unknown request %g\n"), request));
					break;
			}
		}
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
