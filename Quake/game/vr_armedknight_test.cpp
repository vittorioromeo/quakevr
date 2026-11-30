// vr_armedknight_test.cpp -- the game code of QuakeC's vr_armedknight_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_mg3.h"
#include "gview/vr_armedknight_test.h"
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
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int sprintf = 65;
constexpr int cvar = 38;
constexpr int cvar_set = 49;
constexpr int remove = 14;
constexpr int findradius = 20;
constexpr int ftos = 23;
constexpr int nextent = 41;
constexpr int bprint = 21;
constexpr int substring = 62;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AKNT_Dk = 21222;
constexpr int VR_AKNT_Flag = 21223;
constexpr int VR_AKNT_Name = 21224;
constexpr int VR_AKNT_Spells = 21225;
constexpr int VR_AKNT_Spawn = 21226;
constexpr int VR_AKNT_Lying = 21227;
constexpr int VR_AKNT_Disarm = 21228;
constexpr int VR_AKNT_Frame = 21229;
constexpr int VR_KMT_TargetUse = 21230;
constexpr int VR_KMT_IsKnight = 21231;
constexpr int VR_KMT_Armed = 21232;
constexpr int VR_KMT_ExpectArmed = 21233;
constexpr int VR_KMT_Census = 21234;
constexpr int VR_KMT_SpawnArmed = 21235;
constexpr int VR_KMT_TargetKnight = 21236;
constexpr int VR_KMT_Deferred = 21237;
constexpr int VR_KMT_Nearest = 21238;
constexpr int VR_KMT_Lying = 21239;
constexpr int VR_KMT_OnlyGuns = 21240;
constexpr int VR_KMT_Rest = 21241;
constexpr int VR_KMT_Infight = 21242;
constexpr int VR_KMT_DisarmGun = 21243;
constexpr int VR_KMT_Frame = 21244;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedknight_test.qc:28
float VR_AKNT_Dk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Dk, 2);
	// float() VR_AKNT_Dk = { return rint(cvar_hget(cvarh_vr_agrunt_test_kind)) == VR_AM_DKNIGHT; };
	F(OFS_RETURN) = qbi::rint(qbi::cvar_hget(G->cvarh_vr_agrunt_test_kind));
	return F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_armedknight_test.qc:29
int VR_AKNT_Flag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Flag, 1);
	int ternary;
	bool t0;
	// string() VR_AKNT_Flag = { return VR_AKNT_Dk() ? "vr_agdknight" : "vr_agknight"; };
	t0 = qc::VR_AKNT_Dk() != 0.0f;
	if (t0)
	{
		ternary = QSTR(51213, "vr_agdknight");
		return ternary;
	}
	ternary = QSTR(51215, "vr_agknight");
	return ternary;
}

// vr_armedknight_test.qc:30
int VR_AKNT_Name ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Name, 1);
	int ternary;
	bool t0;
	// string() VR_AKNT_Name = { return VR_AKNT_Dk() ? "death knight" : "knight"; };
	t0 = qc::VR_AKNT_Dk() != 0.0f;
	if (t0)
	{
		ternary = QSTR(59054, "death knight");
		return ternary;
	}
	ternary = QSTR(55675, "knight");
	return ternary;
}

// vr_armedknight_test.qc:34
float VR_AKNT_Spells (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Spells, 5);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "knightspike");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55222, "knightspike"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n = n + (e.owner == g);
		n = n + (E(e)->owner.ofs () == g_);
		// e = find(e, classname, "knightspike");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(55222, "knightspike"));
	}
	// }
	// return n;
	return n;
}

// vr_armedknight_test.qc:47
int VR_AKNT_Spawn (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Spawn, 3);
	float t1;
	int p, oldself, ternary, g_;
	glm::vec3 fw, at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize(fw);
	// traceline(p.origin, p.origin + fw * dist, TRUE, p);
	QBUILTIN(qb::traceline, E(p)->origin, E(p)->origin + (fw * dist), G->TRUE_, p);
	// vector at = trace_endpos - fw * 24;
	at = G->trace_endpos - (fw * 24.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// self.classname = VR_AKNT_Dk() ? "monster_hell_knight" : "monster_knight";
	t1 = qc::VR_AKNT_Dk() != 0.0f;
	if (QI(t1))
	{
		ternary = QSTR(53638, "monster_hell_knight");
	}
	else
	{
		ternary = QSTR(53524, "monster_knight");
	}
	game::self ().set (&qfields::classname, game::Str (ternary));
	// setorigin(self, at);
	QBUILTIN(qb::setorigin, G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	QBUILTIN(qb::vectoyaw, E(p)->origin - at);
	QSETF(G->self, fld::angles_y, 740045, F(OFS_RETURN));
	// if(VR_AKNT_Dk())
	t1 = qc::VR_AKNT_Dk() != 0.0f;
	if (QI(t1))
	{
		// monster_hell_knight();
		qc::monster_hell_knight();
		// else
		// monster_knight();
	}
	else
	{
		qc::monster_knight();
		// entity g = self;
	}
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return g_;
}

// vr_armedknight_test.qc:75
float VR_AKNT_Lying (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Lying, 5);
	float n;
	int e;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(vlen(e.origin - at) < 200) // (a dying one throws it 150 away)
		t0 = qbi::vlen(E(e)->origin - at) < 200.0f;
		if (t0)
		{
			// n = n + 1;
			n = n + 1.0f;
		}
		// e = find(e, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// }
	// return n;
	return n;
}

// vr_armedknight_test.qc:91
void VR_AKNT_Disarm (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Disarm, 11);
	float t2 = F(87718); // (read before written on a path: the VM's slot)
	int p, t0, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// p.health = 100;
	Ent (p).set (&qfields::health, 100.0f);
	// p.flags = p.flags | FL_NOTARGET;
	Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// g.enemy = world;
	Ent (g_).set (&qfields::enemy, G->world);
	// makevectors(g.angles);
	QBUILTIN(qb::makevectors, E(g_)->angles);
	// VR_AG_Disarm(g, v_right, 120, "test 95");
	qc::VR_AG_Disarm(g_, G->v_right, 120.0f, QSTR(73797, "test 95"));
	// VR_AKNT_Lying(g.origin)), !g.vr_ag_prop && VR_AKNT_Lying(g.origin) == 1);
	F(OFS_RETURN) = qc::VR_AKNT_Lying(E(g_)->origin);
	QBUILTIN(qb::sprintf, QSTR(73798, "knight disarm: empty-handed (%g), its sword lying by it (%g)"), E(g_)->vr_ag_wid, F(OFS_RETURN));
	t0 = QI(QCPP_ENOT(E(g_)->vr_ag_prop));
	t1 = QI(F(OFS_RETURN));
	if (t0)
	{
		t2 = qc::VR_AKNT_Lying(E(g_)->origin) == 1.0f;
	}
	qc::VR_AGT_Check(t1, float(QF(t0) && t2));
	// vr_aknt_case = 3;
	G->vr_aknt_case = 3.0f;
	// vr_aknt_t0 = time;
	G->vr_aknt_t0 = G->time;
	// };
}

// vr_armedknight_test.qc:105
void VR_AKNT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Frame, 5);
	float t, ternary_77503, d, ternary_77506, ahead, out, ternary_77520, er, cd, k, least, most, early, now, again, t0, t1;
	int t2 = I(77536); // (read before written on a path: the VM's slot)
	int p, g_, ternary, ternary_77504, ternary_77507, ternary_77511, ternary_77521, e;
	glm::vec3 dir, mid, tw, v0;
	bool t5;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = time - vr_aknt_t0;
	t = G->time - G->vr_aknt_t0;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_aknt_case == 0)
		if (G->vr_aknt_case == 0.0f)
		{
			// vr_aknt_home = p.origin;
			G->vr_aknt_home = E(p)->origin;
			// vr_aknt_flag0 = cvar(VR_AKNT_Flag());
			G->vr_aknt_flag0 = QBUILTINF(qb::cvar, QF(qc::VR_AKNT_Flag()));
			// VR_AGT_ClearWeapons();
			qc::VR_AGT_ClearWeapons();
			// cvar_set(VR_AKNT_Flag(), "0");
			QBUILTIN(qb::cvar_set, QF(qc::VR_AKNT_Flag()), QSTR(53525, "0"));
			// g = VR_AKNT_Spawn(90);
			g_ = qc::VR_AKNT_Spawn(90.0f);
			// VR_AGT_Check(sprintf("%s off: a plain one (armed %g, model %s)", VR_AKNT_Name(), g.vr_ag, g.model),
			I(OFS_RETURN) = qc::VR_AKNT_Name();
			QBUILTIN(qb::sprintf, QSTR(73799, "%s off: a plain one (armed %g, model %s)"), F(OFS_RETURN), E(g_)->vr_ag, E(g_)->model.bits ());
			// !g.vr_ag && g.model == (VR_AKNT_Dk() ? "progs/hknight.mdl" : "progs/knight.mdl"));
			t0 = !E(g_)->vr_ag;
			t1 = F(OFS_RETURN);
			if (QI(t0))
			{
				t2 = E(g_)->model.id ();
				t5 = qc::VR_AKNT_Dk() != 0.0f;
				if (t5)
				{
					ternary = QSTR(55472, "progs/hknight.mdl");
				}
				else
				{
					ternary = QSTR(55473, "progs/knight.mdl");
				}
				t2 = QI(QCPP_SEQ(t2, ternary));
			}
			qc::VR_AGT_Check(QI(t1), float(t0 && QF(t2)));
			// remove(g);
			QBUILTIN(qb::remove, g_);
			// cvar_set(VR_AKNT_Flag(), "1");
			QBUILTIN(qb::cvar_set, QF(qc::VR_AKNT_Flag()), QSTR(54853, "1"));
			// p.flags = p.flags | FL_NOTARGET;
			Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// vr_agt_grunt = g = VR_AKNT_Spawn(90);
			I(OFS_RETURN) = qc::VR_AKNT_Spawn(90.0f);
			g_ = I(OFS_RETURN);
			G->vr_agt_grunt = Ent (I(OFS_RETURN));
			// VR_AGT_Check(sprintf("%s on: armed (%g), kind %g, model %s, a sword (%g)", VR_AKNT_Name(), g.vr_ag,
			I(OFS_RETURN) = qc::VR_AKNT_Name();
			// g.vr_ag_kind, g.model, g.vr_ag_wid), g.vr_ag &&
			QBUILTIN(qb::sprintf, QSTR(73800, "%s on: armed (%g), kind %g, model %s, a sword (%g)"), F(OFS_RETURN), E(g_)->vr_ag, E(g_)->vr_ag_kind, E(g_)->model.bits (), E(g_)->vr_ag_wid);
			t0 = E(g_)->vr_ag;
			t1 = F(OFS_RETURN);
			t2 = QI(t0 != 0.0f);
			if (t2)
			{
				// g.vr_ag_kind == (VR_AKNT_Dk() ? VR_AM_DKNIGHT : VR_AM_KNIGHT) &&
				t2 = QI(E(g_)->vr_ag_kind);
				t5 = qc::VR_AKNT_Dk() != 0.0f;
				if (t5)
				{
					ternary_77503 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				else
				{
					ternary_77503 = G->VR_ATT_DAGGER_;
				}
				t2 = QI(QF(t2) == ternary_77503);
			}
			t0 = t0 && QF(t2);
			if (QI(t0))
			{
				// g.model == (VR_AKNT_Dk() ? "progs/vrhknight.mdl" : "progs/vrknight.mdl") &&
				t2 = E(g_)->model.id ();
				t5 = qc::VR_AKNT_Dk() != 0.0f;
				if (t5)
				{
					ternary_77504 = QSTR(57945, "progs/vrhknight.mdl");
				}
				else
				{
					ternary_77504 = QSTR(57934, "progs/vrknight.mdl");
				}
				t2 = QI(QCPP_SEQ(t2, ternary_77504));
			}
			t0 = t0 && QF(t2);
			if (QI(t0))
			{
				// g.vr_ag_wid == WID_SWORD && g.vr_ag_prop != world);
				t2 = QI(E(g_)->vr_ag_wid == 13.0f);
			}
			t0 = t0 && QF(t2);
			if (QI(t0))
			{
				t2 = QI(E(g_)->vr_ag_prop != G->world);
			}
			qc::VR_AGT_Check(QI(t1), float(t0 && QF(t2)));
			// vr_aknt_case = 1;
			G->vr_aknt_case = 1.0f;
			// vr_aknt_t0 = time;
			G->vr_aknt_t0 = G->time;
			// vr_agt_step = 1;
			G->vr_agt_step = 1.0f;
		}
		// return;
		return;
	}
	// if(vr_aknt_case == 1)
	if (G->vr_aknt_case == 1.0f)
	{
		// if(t < 0.5)
		if (t < 0.5f)
		{
			// return; // (its pose sent, its sword placed)
			return;
		}
		// float d = g.vr_ag_prop ? vlen(g.vr_ag_prop.origin - VR_AM_Hand(g)) : 999;
		if (E(g_)->vr_ag_prop)
		{
			v0 = E(E(g_)->vr_ag_prop)->origin;
			t0 = qbi::vlen(v0 - qc::VR_AM_Hand(g_));
			ternary_77506 = t0;
		}
		else
		{
			ternary_77506 = 999.0f;
		}
		d = ternary_77506;
		// VR_AGT_Check(sprintf("knight spawn: its sword %.1f from its hand", d), d < 16);
		QBUILTIN(qb::sprintf, QSTR(73801, "knight spawn: its sword %.1f from its hand"), d);
		qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(d < 16.0f));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// p.health = 1000;
		Ent (p).set (&qfields::health, 1000.0f);
		// vr_aknt_hp = p.health;
		G->vr_aknt_hp = E(p)->health;
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt(g_);
		// vr_aknt_case = 2;
		G->vr_aknt_case = 2.0f;
		// vr_aknt_t0 = time;
		G->vr_aknt_t0 = G->time;
		// return;
		return;
	}
	// if(vr_aknt_case == 2)
	if (G->vr_aknt_case == 2.0f)
	{
		// if(p.health < vr_aknt_hp || t > 15)
		if ((E(p)->health < G->vr_aknt_hp) || (t > 15.0f))
		{
			// VR_AGT_Check(sprintf("knight swing: hurt you %g in %.1f s%s, holding %g", vr_aknt_hp - p.health, t,
			t0 = G->vr_aknt_hp - E(p)->health;
			// t > 15 ? " (timed out)" : "", g.vr_ag_wid), p.health < vr_aknt_hp && g.vr_ag_wid == WID_SWORD);
			if (t > 15.0f)
			{
				ternary_77507 = QSTR(61011, " (timed out)");
			}
			else
			{
				ternary_77507 = QSTR(53425, "");
			}
			QBUILTIN(qb::sprintf, QSTR(73802, "knight swing: hurt you %g in %.1f s%s, holding %g"), t0, t, ternary_77507, E(g_)->vr_ag_wid);
			t0 = E(p)->health < G->vr_aknt_hp;
			t1 = F(OFS_RETURN);
			if (QI(t0))
			{
				t2 = QI(E(g_)->vr_ag_wid == 13.0f);
			}
			qc::VR_AGT_Check(QI(t1), float(t0 && QF(t2)));
			// if(VR_AKNT_Dk())
			t0 = qc::VR_AKNT_Dk() != 0.0f;
			if (QI(t0))
			{
				// vector dir = normalize(g.origin - p.origin);
				dir = qbi::normalize(E(g_)->origin - E(p)->origin);
				// dir_z = 0;
				dir.z = 0.0f;
				// traceline(g.origin, g.origin + dir * 360, TRUE, g);
				QBUILTIN(qb::traceline, E(g_)->origin, E(g_)->origin + (dir * 360.0f), G->TRUE_, g_);
				// setorigin(g, trace_endpos - dir * 32);
				QBUILTIN(qb::setorigin, g_, G->trace_endpos - (dir * 32.0f));
				// g.angles_y = vectoyaw(p.origin - g.origin);
				QBUILTIN(qb::vectoyaw, E(p)->origin - E(g_)->origin);
				QSETF(g_, fld::angles_y, 740309, F(OFS_RETURN));
				// p.health = 1000;
				Ent (p).set (&qfields::health, 1000.0f);
				// vr_aknt_case = 6;
				G->vr_aknt_case = 6.0f;
				// vr_aknt_t0 = time;
				G->vr_aknt_t0 = G->time;
				// return;
				return;
			}
			// VR_AKNT_Disarm(g);
			qc::VR_AKNT_Disarm(g_);
		}
		// return;
		return;
	}
	// if(vr_aknt_case == 6)
	if (G->vr_aknt_case == 6.0f)
	{
		// if(VR_AKNT_Spells(g) > 0 || t > 15)
		t0 = qc::VR_AKNT_Spells(g_) > 0.0f;
		if (t0 || (t > 15.0f))
		{
			// VR_AKNT_Spells(g), vlen(g.origin - p.origin), t, t > 15 ? " (timed out)" : "", g.vr_ag_wid),
			F(OFS_RETURN) = qc::VR_AKNT_Spells(g_);
			t0 = F(OFS_RETURN);
			t2 = QI(qbi::vlen(E(g_)->origin - E(p)->origin));
			if (t > 15.0f)
			{
				ternary_77511 = QSTR(61011, " (timed out)");
			}
			else
			{
				ternary_77511 = QSTR(53425, "");
			}
			QBUILTIN(qb::sprintf, QSTR(73803, "death knight spell: cast %g fireballs at %.0f in %.1f s%s, h..."), t0, t2, t, ternary_77511, E(g_)->vr_ag_wid);
			// VR_AKNT_Spells(g) > 0 && g.vr_ag_wid == WID_SWORD && g.vr_ag_prop != world);
			t0 = F(OFS_RETURN);
			t1 = qc::VR_AKNT_Spells(g_) > 0.0f;
			if (QI(t1))
			{
				t2 = QI(E(g_)->vr_ag_wid == 13.0f);
			}
			t1 = t1 && QF(t2);
			if (QI(t1))
			{
				t2 = QI(E(g_)->vr_ag_prop != G->world);
			}
			qc::VR_AGT_Check(QI(t0), float(t1 && QF(t2)));
			// vector mid = g.origin + (g.mins + g.maxs) * 0.5;
			mid = E(g_)->origin + ((E(g_)->mins + E(g_)->maxs) * 0.5f);
			// vector tw = p.origin - g.origin;
			tw = E(p)->origin - E(g_)->origin;
			// tw_z = 0;
			tw.z = 0.0f;
			// float ahead = (vr_am_cast_org - mid) * normalize(tw);
			v0 = G->vr_am_cast_org - mid;
			ahead = qdot(v0, qbi::normalize(tw));
			// float out = vr_am_cast_grip != '0 0 0' ? vlen(vr_am_cast_org - vr_am_cast_grip) : 0;
			if (qvne(G->vr_am_cast_grip, glm::vec3(0.0f, 0.0f, 0.0f)))
			{
				t0 = qbi::vlen(G->vr_am_cast_org - G->vr_am_cast_grip);
				ternary_77520 = t0;
			}
			else
			{
				ternary_77520 = 0.0f;
			}
			out = ternary_77520;
			// "his middle, %g fireballs", vr_am_cast_by, out, ahead, vr_am_cast_shots),
			QBUILTIN(qb::sprintf, QSTR(73804, "death knight spell from his off hand's palm: by %g, %.1f fro..."), G->vr_am_cast_by, out, ahead, G->vr_am_cast_shots);
			// vr_am_casts > 0 && vr_am_cast_by == 4 && out > 8 && ahead > 8);
			t0 = (G->vr_am_casts > 0.0f) && (G->vr_am_cast_by == 4.0f);
			t0 = t0 && (out > 8.0f);
			qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(t0 && (ahead > 8.0f)));
			// VR_AKNT_Disarm(g);
			qc::VR_AKNT_Disarm(g_);
		}
		// return;
		return;
	}
	// if(vr_aknt_case == 3)
	if (G->vr_aknt_case == 3.0f)
	{
		// if(g.vr_ag_prop || t > 15)
		if (E(g_)->vr_ag_prop.bits () || (t > 15.0f))
		{
			// VR_AGT_Check(sprintf("knight re-arm: took up %g in %.1f s%s", g.vr_ag_wid, t, t > 15 ? " (timed out)" : ""),
			if (t > 15.0f)
			{
				ternary_77521 = QSTR(61011, " (timed out)");
			}
			else
			{
				ternary_77521 = QSTR(53425, "");
			}
			QBUILTIN(qb::sprintf, QSTR(73805, "knight re-arm: took up %g in %.1f s%s"), E(g_)->vr_ag_wid, t, ternary_77521);
			// g.vr_ag_wid == WID_SWORD);
			qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(E(g_)->vr_ag_wid == 13.0f));
			// T_Damage(g, p, p, g.health + 10); // (dies, not gibbed)
			qc::T_Damage(g_, p, p, E(g_)->health + 10.0f);
			// vr_aknt_case = 4;
			G->vr_aknt_case = 4.0f;
			// vr_aknt_t0 = time;
			G->vr_aknt_t0 = G->time;
		}
		// return;
		return;
	}
	// if(vr_aknt_case == 4)
	if (G->vr_aknt_case == 4.0f)
	{
		// if(g.health > 0 && t < 5)
		if ((E(g_)->health > 0.0f) && (t < 5.0f))
		{
			// T_Damage(g, p, p, g.health + 10); // (its armour, rolled by the skill, took some of the blow)
			qc::T_Damage(g_, p, p, E(g_)->health + 10.0f);
			// vr_aknt_t0 = time;
			G->vr_aknt_t0 = G->time;
			// return;
			return;
		}
		// if(t < 0.3)
		if (t < 0.300000012f)
		{
			// if(g.health > 0)
			if (E(g_)->health > 0.0f)
			{
				// T_Damage(g, p, p, g.health + 10);
				qc::T_Damage(g_, p, p, E(g_)->health + 10.0f);
			}
			// return;
			return;
		}
		// VR_AGT_Check(sprintf("knight death: its sword fell once (%g lying), dead (%g)", VR_AKNT_Lying(g.origin),
		F(OFS_RETURN) = qc::VR_AKNT_Lying(E(g_)->origin);
		// g.health), VR_AKNT_Lying(g.origin) == 1 && g.health <= 0);
		QBUILTIN(qb::sprintf, QSTR(73806, "knight death: its sword fell once (%g lying), dead (%g)"), F(OFS_RETURN), E(g_)->health);
		t0 = F(OFS_RETURN);
		t1 = qc::VR_AKNT_Lying(E(g_)->origin) == 1.0f;
		if (QI(t1))
		{
			t2 = QI(E(g_)->health <= 0.0f);
		}
		qc::VR_AGT_Check(QI(t0), float(t1 && QF(t2)));
		// if(VR_AKNT_Lying(g.origin) != 1)
		t0 = qc::VR_AKNT_Lying(E(g_)->origin) != 1.0f;
		if (QI(t0))
		{
			// entity e = findradius(g.origin, 300);
			e = QBUILTINI(qb::findradius, E(g_)->origin, 300.0f);
			// while(e)
			for (;;)
			{
				frame.loop (1);
				if (!e) break;
				// VR_AGT_Print(sprintf("  near: %s %s %.0f", e.classname, e.model, vlen(e.origin - g.origin)));
				F(OFS_RETURN) = qbi::vlen(E(e)->origin - E(g_)->origin);
				qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73807, "  near: %s %s %.0f"), E(e)->classname.bits (), E(e)->model.bits (), F(OFS_RETURN))));
				// e = e.chain;
				e = E(e)->chain.ofs ();
			}
			// }
		}
		// if(VR_AKNT_Dk())
		t0 = qc::VR_AKNT_Dk() != 0.0f;
		if (QI(t0))
		{
			// float er = enemy_range;
			er = G->enemy_range;
			// enemy_range = RANGE_MID;
			G->enemy_range = G->VR_ATT_DAGGER_;
			// float cd = max(1, cvar_hget(cvarh_vr_agdknight_cast_cooldown));
			cd = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_agdknight_cast_cooldown));
			// float least = 999999;
			least = 999999.0f;
			// float most = -1;
			most = -1.0f;
			// float early = 0;
			early = 0.0f;
			// for(k = 0; k < 500; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(k < 500.0f)) break;
				// g.vr_ag_cast_ready = 0;
				Ent (g_).set (&qfields::vr_ag_cast_ready, 0.0f);
				// early = early + VR_AM_GunCasts(g);
				early = early + qc::VR_AM_GunCasts(g_);
				// least = min(least, g.vr_ag_cast_ready - time);
				least = qbi::min_(least, E(g_)->vr_ag_cast_ready - G->time);
				// most = max(most, g.vr_ag_cast_ready - time);
				most = qbi::max_(most, E(g_)->vr_ag_cast_ready - G->time);
				// }
				k = k + 1.0f;
			}
			// least, most, cd, early), least >= 0 && most <= cd && least < 0.1 * cd && most > 0.9 * cd && early <= 5);
			QBUILTIN(qb::sprintf, QSTR(73808, "death knight with a gun: a fresh one's first cast %.2f..%.2f..."), least, most, cd, early);
			t1 = F(OFS_RETURN);
			t2 = QI(most <= cd);
			t0 = (least >= 0.0f) && QF(t2);
			if (QI(t0))
			{
				t2 = QI(least < (0.100000001f * cd));
			}
			t0 = t0 && QF(t2);
			if (QI(t0))
			{
				t2 = QI(most > (0.899999976f * cd));
			}
			t0 = t0 && QF(t2);
			t2 = QI(early <= 5.0f);
			qc::VR_AGT_Check(QI(t1), float(t0 && QF(t2)));
			// g.vr_ag_cast_ready = time;
			Ent (g_).set (&qfields::vr_ag_cast_ready, G->time);
			// float now = VR_AM_GunCasts(g);
			now = qc::VR_AM_GunCasts(g_);
			// float again = VR_AM_GunCasts(g);
			again = qc::VR_AM_GunCasts(g_);
			// now, again, g.vr_ag_cast_ready - time), now && !again && fabs(g.vr_ag_cast_ready - time - cd) < 0.01);
			t0 = QBUILTINF(qb::sprintf, QSTR(73809, "death knight with a gun: ready he casts (%g), then fires the..."), now, again, E(g_)->vr_ag_cast_ready - G->time);
			t1 = now && (!again);
			if (QI(t1))
			{
				t2 = QI(qbi::fabs((E(g_)->vr_ag_cast_ready - G->time) - cd) < 0.00999999978f);
			}
			qc::VR_AGT_Check(QI(t0), float(t1 && QF(t2)));
			// enemy_range = er;
			G->enemy_range = er;
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons();
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// setorigin(p, vr_aknt_home);
		QBUILTIN(qb::setorigin, p, G->vr_aknt_home);
		// cvar_set(VR_AKNT_Flag(), ftos(vr_aknt_flag0));
		I(OFS_RETURN) = qc::VR_AKNT_Flag();
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::ftos, G->vr_aknt_flag0);
		QBUILTIN(qb::cvar_set, t0, F(OFS_RETURN));
		// vr_aknt_case = 0;
		G->vr_aknt_case = 0.0f;
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	}
	// };
}

// vr_armedknight_test.qc:302
void VR_KMT_TargetUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_TargetUse, 6);
	// vr_kmt_fired = vr_kmt_fired + 1;
	G->vr_kmt_fired = G->vr_kmt_fired + 1.0f;
	// self.use = vr_kmt_keep.use;
	game::self ().set (&qfields::use, E(G->vr_kmt_keep)->use);
	// self.use();
	QCALLD(E(G->self)->use);
	// };
}

// vr_armedknight_test.qc:308
float VR_KMT_IsKnight (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_IsKnight, 3);
	int t1 = I(87717); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity e) VR_KMT_IsKnight = { return e.classname == "monster_knight" || e.classname == "monster_hell_knight"; };
	t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(53524, "monster_knight")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(53638, "monster_hell_knight")));
	}
	return QF(t0) || QF(t1);
}

// vr_armedknight_test.qc:309
float VR_KMT_Armed (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Armed, 3);
	float ternary;
	// float(entity e) VR_KMT_Armed = { return e.vr_ag ? TRUE : FALSE; };
	if (E(e)->vr_ag != 0.0f)
	{
		ternary = G->TRUE_;
		return ternary;
	}
	ternary = G->cVR_OffHand;
	return ternary;
}

// vr_armedknight_test.qc:312
float VR_KMT_ExpectArmed (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_ExpectArmed, 3);
	float ternary, t1;
	int t0;
	// if(!cvar_hget(e.classname == "monster_knight" ? cvarh_vr_agknight : cvarh_vr_agdknight) ||
	if (QCPP_SEQ(E(e)->classname, QSTR(53524, "monster_knight")))
	{
		ternary = G->cvarh_vr_agknight;
	}
	else
	{
		ternary = G->cvarh_vr_agdknight;
	}
	t0 = QI(!qbi::cvar_hget(ternary));
	// e.vr_mg3_infected || !VR_AGR_InScope() || VR_AGR_ADVariant(e))
	t1 = E(e)->vr_mg3_infected;
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = !qc::VR_AGR_InScope();
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		F(OFS_RETURN) = qc::VR_AGR_ADVariant(e);
	}
	if (QF(t0) || F(OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_OtherFlags() || !(e.spawnflags & (2 | SPAWNFLAG_TRIGGER_SPAWN | SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE));
	t0 = QI(qc::VR_OtherFlags());
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = !(float)((int)E(e)->spawnflags & (int)49154.0f);
	}
	return QF(t0) || t1;
}

// vr_armedknight_test.qc:322
void VR_KMT_Census (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Census, 11);
	float kn, dk, armed, kept, deferred, wrong, notsword, packs, guns, ternary, t0, t1;
	int e;
	// float kn = 0;
	kn = 0.0f;
	// float dk = 0;
	dk = 0.0f;
	// float armed = 0;
	armed = 0.0f;
	// float kept = 0;
	kept = 0.0f;
	// float deferred = 0;
	deferred = 0.0f;
	// float wrong = 0;
	wrong = 0.0f;
	// float notsword = 0;
	notsword = 0.0f;
	// float packs = 0;
	packs = 0.0f;
	// float guns = 0;
	guns = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_KMT_IsKnight(e) && !e.vr_corpse_placed) // (MG's authored bodies wear the names too: vr_mg_corpses.qc)
		t1 = qc::VR_KMT_IsKnight(e);
		t0 = t1 != 0.0f;
		if (QI(t0))
		{
			t0 = !E(e)->vr_corpse_placed;
		}
		if (t1 && t0)
		{
			// if(e.classname == "monster_knight") { kn = kn + 1; } else { dk = dk + 1; }
			if (QCPP_SEQ(E(e)->classname, QSTR(53524, "monster_knight")))
			{
				kn = kn + 1.0f;
			}
			else
			{
				dk = dk + 1.0f;
				// if(e.vr_ag) { armed = armed + 1; } else { kept = kept + 1; }
			}
			if (E(e)->vr_ag != 0.0f)
			{
				armed = armed + 1.0f;
			}
			else
			{
				kept = kept + 1.0f;
				// if(e.MG_deferred) { deferred = deferred + 1; }
			}
			if (E(e)->MG_deferred != 0.0f)
			{
				deferred = deferred + 1.0f;
			}
			// if(VR_KMT_Armed(e) != (t == 208 ? FALSE : VR_KMT_ExpectArmed(e)))
			F(OFS_RETURN) = qc::VR_KMT_Armed(e);
			t0 = F(OFS_RETURN);
			if (t == 208.0f)
			{
				ternary = G->cVR_OffHand;
			}
			else
			{
				ternary = qc::VR_KMT_ExpectArmed(e);
			}
			if (t0 != ternary)
			{
				// wrong = wrong + 1;
				wrong = wrong + 1.0f;
				// e.deadflag, e.spawnflags, e.model));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(73810, "knightmap: wrong: %s at %v health %g dead %g flags %g model ..."), E(e)->classname.bits (), E(e)->origin, E(e)->health, E(e)->deadflag, E(e)->spawnflags, E(e)->model.bits ()));
			}
			// if(e.vr_ag)
			if (E(e)->vr_ag != 0.0f)
			{
				// if(e.vr_ag_wid != WID_SWORD || !e.vr_ag_prop || e.vr_ag_prop2) { notsword = notsword + 1; }
				t1 = E(e)->vr_ag_wid != 13.0f;
				if (!QI(t1))
				{
					t0 = QCPP_ENOT(E(e)->vr_ag_prop);
				}
				t1 = t1 || t0;
				if (t1 || E(e)->vr_ag_prop2.bits ())
				{
					notsword = notsword + 1.0f;
				}
				// if(e.vr_wp_pack) { packs = packs + 1; }
				if (E(e)->vr_wp_pack)
				{
					packs = packs + 1.0f;
				}
				// if(VR_AM_Takes(e, WID_SHOTGUN)) { guns = guns + 1; }
				t1 = qc::VR_AM_Takes(e, 4.0f) != 0.0f;
				if (QI(t1))
				{
					guns = guns + 1.0f;
				}
				// e = nextent(e);
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// bprint(sprintf("knightmap: %s otherflags %g", mapname, VR_OtherFlags()));
	F(OFS_RETURN) = qc::VR_OtherFlags();
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(73811, "knightmap: %s otherflags %g"), G->mapname, F(OFS_RETURN)));
	// bprint(sprintf(" monsters %g knights %g dknights %g", total_monsters, kn, dk));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(73812, " monsters %g knights %g dknights %g"), G->total_monsters, kn, dk));
	// bprint(sprintf(" armed %g plain %g deferred %g wrong %g\n", armed, kept, deferred, wrong));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(73813, " armed %g plain %g deferred %g wrong %g\n"), armed, kept, deferred, wrong));
	// mapname, armed, kept, wrong, notsword, packs, guns), wrong == 0 && notsword == 0 && packs == 0 && guns == 0);
	QBUILTIN(qb::sprintf, QSTR(73814, "%s: armed by the rule (%g armed, %g plain, %g wrong), swords..."), G->mapname, armed, kept, wrong, notsword, packs, guns);
	t1 = (wrong == 0.0f) && (notsword == 0.0f);
	t1 = t1 && (packs == 0.0f);
	qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(t1 && (guns == 0.0f)));
	// };
}

// vr_armedknight_test.qc:364
int VR_KMT_SpawnArmed (float dk, float w, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_SpawnArmed, 2);
	int oldself, g_;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, at);
	QBUILTIN(qb::setorigin, G->self, at);
	// self.weapon = w;
	game::self ().set (&qfields::weapon, w);
	// if(dk) { monster_vr_hknight(); } else { monster_vr_knight(); }
	if (dk != 0.0f)
	{
		qc::monster_vr_hknight();
	}
	else
	{
		qc::monster_vr_knight();
		// entity g = self;
	}
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return g_;
}

// vr_armedknight_test.qc:377
int VR_KMT_TargetKnight (float armed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_TargetKnight, 2);
	float t0, t1;
	int e, t;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_KMT_IsKnight(e) && VR_KMT_Armed(e) == armed && e.health > 0 && !e.MG_deferred && e.target != "")
		t0 = qc::VR_KMT_IsKnight(e);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = qc::VR_KMT_Armed(e) == armed;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !E(e)->MG_deferred;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(e)->target, QSTR(53425, ""));
		}
		if (t0 && t1)
		{
			// entity t = find(world, targetname, e.target);
			t = QBUILTINI(qb::find, G->world, fld::targetname, E(e)->target.bits ());
			// if(t && t.use && t.classname != "path_corner")
			t0 = QF(t) && E(t)->use.bits ();
			if (QI(t0))
			{
				t1 = QCPP_SNE(E(t)->classname, QSTR(55363, "path_corner"));
			}
			if (t0 && t1)
			{
				// return e;
				return e;
			}
			// e = nextent(e);
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_armedknight_test.qc:396
int VR_KMT_Deferred ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Deferred, 2);
	float t0, t1;
	int e;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_KMT_IsKnight(e) && e.vr_ag && e.MG_deferred && e.health > 0)
		t0 = qc::VR_KMT_IsKnight(e);
		t0 = t0 && E(e)->vr_ag;
		t1 = E(e)->MG_deferred;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// return e;
			return e;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_armedknight_test.qc:411
int VR_KMT_Nearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Nearest, 4);
	float d, t0, t1;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float d = 99999;
	d = 99999.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_KMT_IsKnight(e) && e.vr_ag && e.health > 0 && !e.MG_deferred && e.vr_ag_prop && vlen(e.origin - vr_agt_player.origin) < d)
		t0 = qc::VR_KMT_IsKnight(e);
		t1 = E(e)->vr_ag;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = (t0 && t1) && !E(e)->MG_deferred;
		t1 = E(e)->vr_ag_prop.bits ();
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = qbi::vlen(E(e)->origin - E(G->vr_agt_player)->origin) < d;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// d = vlen(e.origin - vr_agt_player.origin);
			d = qbi::vlen(E(e)->origin - E(G->vr_agt_player)->origin);
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return best;
	return best;
}

// vr_armedknight_test.qc:429
int VR_KMT_Lying (float w, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Lying, 6);
	float d;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float d = 99999;
	d = 99999.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.weapon == w && vlen(e.origin - at) < d)
		if (E(e)->weapon == w && qbi::vlen(E(e)->origin - at) < d)
		{
			// best = e;
			best = e;
			// d = vlen(e.origin - at);
			d = qbi::vlen(E(e)->origin - at);
		}
		// e = find(e, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// }
	// return best;
	return best;
}

// vr_armedknight_test.qc:448
void VR_KMT_OnlyGuns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_OnlyGuns, 4);
	int e, n;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity n = find(e, classname, "thrown_weapon");
		n = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		// if(e.weapon != WID_SHOTGUN)
		if (E(e)->weapon != 4.0f)
		{
			// remove(e);
			QBUILTIN(qb::remove, e);
		}
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_armedknight_test.qc:463
void VR_KMT_Rest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Rest, 4);
	float t0, t1;
	int t2 = I(77507); // (read before written on a path: the VM's slot)
	int p, g_, oldself;
	glm::vec3 at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors([0, p.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// traceline(p.origin, p.origin + v_forward * 220, TRUE, p);
	QBUILTIN(qb::traceline, E(p)->origin, E(p)->origin + (G->v_forward * 220.0f), G->TRUE_, p);
	// vector at = trace_endpos - v_forward * 48;
	at = G->trace_endpos - (G->v_forward * 48.0f);
	// entity g = VR_KMT_SpawnArmed(FALSE, WID_SHOTGUN, at + v_right * 40);
	g_ = qc::VR_KMT_SpawnArmed(G->cVR_OffHand, 4.0f, at + (G->v_right * 40.0f));
	// g.vr_ag_wid, g.vr_wp_pack != world, VR_AM_Takes(g, WID_SHOTGUN), cvar_hget(cvarh_vr_agknight_ranged_pickup)),
	t0 = E(g_)->vr_wp_pack != G->world;
	F(OFS_RETURN) = qc::VR_AM_Takes(g_, 4.0f);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agknight_ranged_pickup);
	QBUILTIN(qb::sprintf, QSTR(73815, "a knight spawned with a shotgun holds it (%g), wears the pac..."), E(g_)->vr_ag_wid, t0, t1, F(OFS_RETURN));
	// g.vr_ag_wid == WID_SHOTGUN && (g.vr_wp_pack != world || MG3_Campaign()) && VR_AM_Takes(g, WID_SHOTGUN));
	t0 = E(g_)->vr_ag_wid == 4.0f;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		t2 = QI(E(g_)->vr_wp_pack != G->world);
		if (!t2)
		{
			F(OFS_RETURN) = qc::MG3_Campaign();
		}
		t2 = QI(QF(t2) || F(OFS_RETURN));
	}
	t0 = t0 && QF(t2);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AM_Takes(g_, 4.0f);
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && F(OFS_RETURN)));
	// vr_kmt_gun1 = g;
	G->vr_kmt_gun1 = Ent (g_);
	// g.health = 2000; // (the map's own may fight them meanwhile: an Arcane Dimensions room's did)
	Ent (g_).set (&qfields::health, 2000.0f);
	// g = VR_KMT_SpawnArmed(TRUE, WID_SHOTGUN, at - v_right * 40);
	g_ = qc::VR_KMT_SpawnArmed(G->TRUE_, 4.0f, at - (G->v_right * 40.0f));
	// g.vr_ag_wid, g.vr_wp_pack != world, VR_AM_Takes(g, WID_SHOTGUN), cvar_hget(cvarh_vr_agknight_ranged_pickup)),
	t0 = E(g_)->vr_wp_pack != G->world;
	F(OFS_RETURN) = qc::VR_AM_Takes(g_, 4.0f);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agknight_ranged_pickup);
	QBUILTIN(qb::sprintf, QSTR(73816, "a death knight spawned with a shotgun holds it (%g), wears t..."), E(g_)->vr_ag_wid, t0, t1, F(OFS_RETURN));
	// g.vr_ag_wid == WID_SHOTGUN && (g.vr_wp_pack != world || MG3_Campaign()) && VR_AM_Takes(g, WID_SHOTGUN));
	t0 = E(g_)->vr_ag_wid == 4.0f;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		t2 = QI(E(g_)->vr_wp_pack != G->world);
		if (!t2)
		{
			F(OFS_RETURN) = qc::MG3_Campaign();
		}
		t2 = QI(QF(t2) || F(OFS_RETURN));
	}
	t0 = t0 && QF(t2);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AM_Takes(g_, 4.0f);
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && F(OFS_RETURN)));
	// vr_kmt_gun2 = g;
	G->vr_kmt_gun2 = Ent (g_);
	// g.health = 2000;
	Ent (g_).set (&qfields::health, 2000.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, at + '0 0 512');
	QBUILTIN(qb::setorigin, G->self, at + glm::vec3(0.0f, 0.0f, 512.0f));
	// self.classname = VR_ARENA_ClassName(AR_SP_KNIGHT);
	I(OFS_RETURN) = qc::VR_ARENA_ClassName(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	game::self ().set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_KNIGHT);
	qc::VR_ARENA_CallSpawn(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// VR_AGT_Check(sprintf("an arena wave's knight: armed %g, holds %g (the sword)", self.vr_ag, self.vr_ag_wid),
	QBUILTIN(qb::sprintf, QSTR(73817, "an arena wave's knight: armed %g, holds %g (the sword)"), E(G->self)->vr_ag, E(G->self)->vr_ag_wid);
	// self.vr_ag && self.vr_ag_wid == WID_SWORD);
	t0 = E(G->self)->vr_ag;
	t1 = F(OFS_RETURN);
	t2 = QI(t0 != 0.0f);
	if (t2)
	{
		t2 = QI(E(G->self)->vr_ag_wid == 13.0f);
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && QF(t2)));
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, at + '0 96 512');
	QBUILTIN(qb::setorigin, G->self, at + glm::vec3(0.0f, 96.0f, 512.0f));
	// self.classname = VR_ARENA_ClassName(AR_SP_HKNIGHT);
	I(OFS_RETURN) = qc::VR_ARENA_ClassName(G->AID_PLASMA_);
	game::self ().set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_HKNIGHT);
	qc::VR_ARENA_CallSpawn(G->AID_PLASMA_);
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// VR_AGT_Check(sprintf("an arena wave's death knight: armed %g, holds %g (the sword)", self.vr_ag, self.vr_ag_wid),
	QBUILTIN(qb::sprintf, QSTR(73821, "an arena wave's death knight: armed %g, holds %g (the sword)"), E(G->self)->vr_ag, E(G->self)->vr_ag_wid);
	// self.vr_ag && self.vr_ag_wid == WID_SWORD);
	t0 = E(G->self)->vr_ag;
	t1 = F(OFS_RETURN);
	t2 = QI(t0 != 0.0f);
	if (t2)
	{
		t2 = QI(E(G->self)->vr_ag_wid == 13.0f);
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && QF(t2)));
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, at + '0 192 512');
	QBUILTIN(qb::setorigin, G->self, at + glm::vec3(0.0f, 192.0f, 512.0f));
	// self.classname = VR_ARENA_ClassName(AR_SP_AKNIGHT);
	I(OFS_RETURN) = qc::VR_ARENA_ClassName(G->IID_WETSUIT_);
	game::self ().set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// self.weapon = WID_SHOTGUN;
	game::self ().set (&qfields::weapon, 4.0f);
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_AKNIGHT);
	qc::VR_ARENA_CallSpawn(G->IID_WETSUIT_);
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// VR_AGT_Check(sprintf("a wave's armed knight given a shotgun: holds %g, takes guns up (%g)", self.vr_ag_wid, VR_AM_Takes(self, WID_SHOTGUN)),
	F(OFS_RETURN) = qc::VR_AM_Takes(G->self.ofs (), 4.0f);
	QBUILTIN(qb::sprintf, QSTR(73825, "a wave's armed knight given a shotgun: holds %g, takes guns ..."), E(G->self)->vr_ag_wid, F(OFS_RETURN));
	// self.vr_ag_wid == WID_SHOTGUN && VR_AM_Takes(self, WID_SHOTGUN));
	t0 = E(G->self)->vr_ag_wid == 4.0f;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AM_Takes(G->self.ofs (), 4.0f);
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && F(OFS_RETURN)));
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, at + '0 288 512');
	QBUILTIN(qb::setorigin, G->self, at + glm::vec3(0.0f, 288.0f, 512.0f));
	// self.classname = VR_ARENA_ClassName(AR_SP_ADKNIGHT);
	I(OFS_RETURN) = qc::VR_ARENA_ClassName(G->IID_EMPATHY_SHIELDS_);
	game::self ().set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// self.weapon = WID_SHOTGUN;
	game::self ().set (&qfields::weapon, 4.0f);
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_ADKNIGHT);
	qc::VR_ARENA_CallSpawn(G->IID_EMPATHY_SHIELDS_);
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// VR_AGT_Check(sprintf("a wave's armed death knight given a shotgun: holds %g, takes guns up (%g)", self.vr_ag_wid, VR_AM_Takes(self, WID_SHOTGUN)),
	F(OFS_RETURN) = qc::VR_AM_Takes(G->self.ofs (), 4.0f);
	QBUILTIN(qb::sprintf, QSTR(73829, "a wave's armed death knight given a shotgun: holds %g, takes..."), E(G->self)->vr_ag_wid, F(OFS_RETURN));
	// self.vr_ag_wid == WID_SHOTGUN && VR_AM_Takes(self, WID_SHOTGUN));
	t0 = E(G->self)->vr_ag_wid == 4.0f;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AM_Takes(G->self.ofs (), 4.0f);
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && F(OFS_RETURN)));
	// self = oldself;
	G->self = Ent (oldself);
	// vr_kmt_k = VR_KMT_SpawnArmed(FALSE, 0, at);
	G->vr_kmt_k = Ent (qc::VR_KMT_SpawnArmed(G->cVR_OffHand, 0.0f, at));
	// vr_kmt_h = VR_KMT_SpawnArmed(FALSE, 0, at + v_forward * 40);
	G->vr_kmt_h = Ent (qc::VR_KMT_SpawnArmed(G->cVR_OffHand, 0.0f, at + (G->v_forward * 40.0f)));
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, at + v_right * 80);
	QBUILTIN(qb::setorigin, G->self, at + (G->v_right * 80.0f));
	// self.classname = "monster_ogre";
	game::self ().set (&qfields::classname, game::Str (QSTR(53624, "monster_ogre")));
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// monster_ogre();
	qc::monster_ogre();
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// vr_kmt_t = self;
	G->vr_kmt_t = G->self;
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_armedknight_test.qc:532
void VR_KMT_Infight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Infight, 8);
	float t2 = F(87718); // (read before written on a path: the VM's slot)
	float t1;
	int k1, k2, ogre, t0;
	// entity k1 = vr_kmt_k;
	k1 = G->vr_kmt_k.ofs ();
	// entity k2 = vr_kmt_h;
	k2 = G->vr_kmt_h.ofs ();
	// entity ogre = vr_kmt_t;
	ogre = G->vr_kmt_t.ofs ();
	// T_Damage(k1, k2, k2, 1);
	qc::T_Damage(k1, k2, k2, 1.0f);
	// VR_AGT_Check(sprintf("infighting: hurt by a knight, a knight stays off it (%g, enemy %s)", k1.health, k1.enemy.classname),
	QBUILTIN(qb::sprintf, QSTR(73830, "infighting: hurt by a knight, a knight stays off it (%g, ene..."), E(k1)->health, E(E(k1)->enemy)->classname.bits ());
	// k1.enemy != k2 && k1.health < 75);
	t0 = QI(E(k1)->enemy.ofs () != k2);
	t1 = F(OFS_RETURN);
	if (t0)
	{
		t2 = E(k1)->health < 75.0f;
	}
	qc::VR_AGT_Check(QI(t1), float(QF(t0) && t2));
	// T_Damage(k1, ogre, ogre, 1);
	qc::T_Damage(k1, ogre, ogre, 1.0f);
	// VR_AGT_Check(sprintf("infighting: hurt by an ogre, a knight turns on it (enemy %s)", k1.enemy.classname), k1.enemy == ogre);
	QBUILTIN(qb::sprintf, QSTR(73831, "infighting: hurt by an ogre, a knight turns on it (enemy %s)"), E(E(k1)->enemy)->classname.bits ());
	qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(E(k1)->enemy.ofs () == ogre));
	// VR_AGT_Check(sprintf("a knight spawned with its sword takes no gun up (%g)", VR_AM_Takes(k2, WID_SHOTGUN)), !VR_AM_Takes(k2, WID_SHOTGUN));
	F(OFS_RETURN) = qc::VR_AM_Takes(k2, 4.0f);
	QBUILTIN(qb::sprintf, QSTR(73832, "a knight spawned with its sword takes no gun up (%g)"), F(OFS_RETURN));
	t0 = QI(F(OFS_RETURN));
	t1 = !qc::VR_AM_Takes(k2, 4.0f);
	qc::VR_AGT_Check(t0, t1);
	// VR_AGT_Remove(k1); // (gone, with what they hold: nothing else to take up below)
	qc::VR_AGT_Remove(k1);
	// VR_AGT_Remove(k2);
	qc::VR_AGT_Remove(k2);
	// remove(ogre);
	QBUILTIN(qb::remove, ogre);
	// };
}

// vr_armedknight_test.qc:549
void VR_KMT_DisarmGun (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_DisarmGun, 2);
	// VR_AGT_Hunt(g);
	qc::VR_AGT_Hunt(g_);
	// vr_agt_player.flags = vr_agt_player.flags | FL_NOTARGET;
	Ent (G->vr_agt_player).set (&qfields::flags, (float)((int)E(G->vr_agt_player)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// g.enemy = world;
	Ent (g_).set (&qfields::enemy, G->world);
	// makevectors(g.angles);
	QBUILTIN(qb::makevectors, E(g_)->angles);
	// VR_AG_Disarm(g, v_right, 120, "test 206");
	qc::VR_AG_Disarm(g_, G->v_right, 120.0f, QSTR(73833, "test 206"));
	// VR_KMT_OnlyGuns();
	qc::VR_KMT_OnlyGuns();
	// };
}

// vr_armedknight_test.qc:559
void VR_KMT_Frame (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Frame, 4);
	float t2 = F(87718); // (read before written on a path: the VM's slot)
	float t3 = F(87719); // (read before written on a path: the VM's slot)
	float dt, ternary_77505, ternary_77510, ternary_77511, ternary_77512, t0;
	int t1 = I(77515); // (read before written on a path: the VM's slot)
	int p, oldself, ternary, lies, ternary_77506, ternary_77507, ternary_77508, lying, ternary_77513;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// float dt = time - vr_kmt_t0;
	dt = G->time - G->vr_kmt_t0;
	// if(vr_kmt_step == 0)
	if (G->vr_kmt_step == 0.0f)
	{
		// VR_KMT_Census(t);
		qc::VR_KMT_Census(t);
		// if(t == 207)
		if (t == 207.0f)
		{
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// return;
			return;
		}
		// vr_kmt_k = VR_KMT_TargetKnight(t == 206);
		G->vr_kmt_k = Ent (qc::VR_KMT_TargetKnight(float(t == 206.0f)));
		// if(!vr_kmt_k)
		if (!G->vr_kmt_k)
		{
			// VR_AGT_Print(sprintf("%s: none with a target that is no path: the kill not run", mapname));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73834, "%s: none with a target that is no path: the kill not run"), G->mapname)));
			// vr_kmt_step = 2;
			G->vr_kmt_step = 2.0f;
			// vr_kmt_t0 = time;
			G->vr_kmt_t0 = G->time;
			// return;
			return;
		}
		// vr_kmt_t = find(world, targetname, vr_kmt_k.target);
		G->vr_kmt_t = Ent (QBUILTINI(qb::find, G->world, fld::targetname, E(G->vr_kmt_k)->target.bits ()));
		// vr_kmt_keep = spawn();
		G->vr_kmt_keep = Ent (QBUILTINI(qb::spawn));
		// vr_kmt_keep.use = vr_kmt_t.use;
		Ent (G->vr_kmt_keep).set (&qfields::use, E(G->vr_kmt_t)->use);
		// vr_kmt_t.use = VR_KMT_TargetUse;
		Ent (G->vr_kmt_t).set (&qfields::use, G->VR_KMT_TargetUse);
		// vr_kmt_fired = 0;
		G->vr_kmt_fired = 0.0f;
		// vr_kmt_state0 = vr_kmt_t.state;
		G->vr_kmt_state0 = E(G->vr_kmt_t)->state;
		// vr_kmt_killed = killed_monsters;
		G->vr_kmt_killed = G->killed_monsters;
		// vr_kmt_k.health = 1;
		Ent (G->vr_kmt_k).set (&qfields::health, 1.0f);
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 1;
		G->vr_kmt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 1)
	if (G->vr_kmt_step == 1.0f)
	{
		// if(vr_kmt_k.health > 0 && dt < 5)
		if ((E(G->vr_kmt_k)->health > 0.0f) && (dt < 5.0f))
		{
			// T_Damage(vr_kmt_k, p, p, 30); // (its armour may take some)
			qc::T_Damage(G->vr_kmt_k.ofs (), p, p, 30.0f);
			// return;
			return;
		}
		// if(!vr_kmt_fired && dt < 5)
		if ((!G->vr_kmt_fired) && (dt < 5.0f))
		{
			// return; // (its target's use, a delay on it)
			return;
		}
		// vr_kmt_t.targetname, vr_kmt_t.classname, vr_kmt_state0, vr_kmt_t.state));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73835, "%s (armed %g) with target %s killed; its %s, state %g -> %g"), E(G->vr_kmt_k)->classname.bits (), E(G->vr_kmt_k)->vr_ag, E(G->vr_kmt_t)->targetname.bits (), E(G->vr_kmt_t)->classname.bits (), G->vr_kmt_state0, E(G->vr_kmt_t)->state)));
		// killed_monsters, vr_kmt_fired), killed_monsters == vr_kmt_killed + 1 && vr_kmt_fired >= 1 &&
		QBUILTIN(qb::sprintf, QSTR(73836, "the kill: counted (%g -> %g), its target used (%g times), a ..."), G->vr_kmt_killed, G->killed_monsters, G->vr_kmt_fired);
		t1 = QI(F(OFS_RETURN));
		t2 = G->vr_kmt_fired >= 1.0f;
		t0 = (G->killed_monsters == (G->vr_kmt_killed + 1.0f)) && t2;
		if (QI(t0))
		{
			// (vr_kmt_t.classname != "func_door" || vr_kmt_t.state != vr_kmt_state0));
			t2 = QCPP_SNE(E(G->vr_kmt_t)->classname, QSTR(56900, "func_door"));
			if (!QI(t2))
			{
				t3 = E(G->vr_kmt_t)->state != G->vr_kmt_state0;
			}
			t2 = t2 || t3;
		}
		qc::VR_AGT_Check(t1, float(t0 && t2));
		// if(t == 208)
		if (t == 208.0f)
		{
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// return;
			return;
		}
		// vr_kmt_step = 2;
		G->vr_kmt_step = 2.0f;
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_k = world;
		G->vr_kmt_k = G->world;
		// return;
		return;
	}
	// if(vr_kmt_step == 2) // (and 8: a deferred one woken first)
	if (G->vr_kmt_step == 2.0f)
	{
		// if(t == 208)
		if (t == 208.0f)
		{
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// return;
			return;
		}
		// vr_kmt_k = VR_KMT_Deferred();
		G->vr_kmt_k = Ent (qc::VR_KMT_Deferred());
		// if(vr_kmt_k)
		if (G->vr_kmt_k)
		{
			// entity oldself = self;
			oldself = G->self.ofs ();
			// self = vr_kmt_k;
			G->self = G->vr_kmt_k;
			// activator = p;
			G->activator = Ent (p);
			// self.use();
			QCALLD(E(G->self)->use);
			// self = oldself;
			G->self = Ent (oldself);
			// vr_kmt_t0 = time;
			G->vr_kmt_t0 = G->time;
			// vr_kmt_step = 8;
			G->vr_kmt_step = 8.0f;
			// return;
			return;
		}
		// vr_kmt_step = 9;
		G->vr_kmt_step = 9.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 8)
	if (G->vr_kmt_step == 8.0f)
	{
		// if(dt < 1 && !(vr_kmt_k.flags & FL_MONSTER && vr_kmt_k.takedamage != DAMAGE_NO))
		t0 = dt < 1.0f;
		if (QI(t0))
		{
			t1 = QI((float)((int)E(G->vr_kmt_k)->flags & (int)G->FL_MONSTER_));
			t2 = QF(t1) != 0.0f;
			if (QI(t2))
			{
				t2 = E(G->vr_kmt_k)->takedamage != G->cVR_OffHand;
			}
			t1 = QI(!(QF(t1) && t2));
		}
		if (t0 && QF(t1))
		{
			// return;
			return;
		}
		// vr_kmt_k.vr_ag_prop ? vr_kmt_k.vr_ag_prop.model : "none", vr_kmt_k.takedamage),
		if (E(G->vr_kmt_k)->vr_ag_prop)
		{
			ternary = E(E(G->vr_kmt_k)->vr_ag_prop)->model.id ();
		}
		else
		{
			ternary = QSTR(53498, "none");
		}
		QBUILTIN(qb::sprintf, QSTR(73837, "woken by its trigger: %s, model %s, its sword's model %s, ta..."), E(G->vr_kmt_k)->classname.bits (), E(G->vr_kmt_k)->model.bits (), ternary, E(G->vr_kmt_k)->takedamage);
		// !vr_kmt_k.MG_deferred && substring(vr_kmt_k.model, 0, 8) == "progs/vr" && vr_kmt_k.vr_ag_prop && vr_kmt_k.vr_ag_prop.model != "" &&
		t0 = !E(G->vr_kmt_k)->MG_deferred;
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t2 = QCPP_SEQ(QBUILTINI(qb::substring, E(G->vr_kmt_k)->model.bits (), 0.0f, 8.0f), QSTR(73838, "progs/vr"));
		}
		t0 = t0 && t2;
		t2 = E(G->vr_kmt_k)->vr_ag_prop.bits ();
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = QCPP_SNE(E(E(G->vr_kmt_k)->vr_ag_prop)->model, QSTR(53425, ""));
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			// vr_kmt_k.takedamage != DAMAGE_NO);
			t2 = E(G->vr_kmt_k)->takedamage != G->cVR_OffHand;
		}
		qc::VR_AGT_Check(t1, float(t0 && t2));
		// vr_kmt_step = 9;
		G->vr_kmt_step = 9.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 9)
	if (G->vr_kmt_step == 9.0f)
	{
		// vr_kmt_k = VR_KMT_Nearest();
		G->vr_kmt_k = Ent (qc::VR_KMT_Nearest());
		// if(!vr_kmt_k)
		if (!G->vr_kmt_k)
		{
			// VR_AGT_Check("a knight to try: none armed on this map", FALSE);
			qc::VR_AGT_Check(QSTR(73839, "a knight to try: none armed on this map"), G->cVR_OffHand);
			// vr_kmt_step = 6;
			G->vr_kmt_step = 6.0f;
			// return;
			return;
		}
		// makevectors(vr_kmt_k.angles);
		QBUILTIN(qb::makevectors, E(G->vr_kmt_k)->angles);
		// traceline(vr_kmt_k.origin, vr_kmt_k.origin + v_forward * 64, TRUE, vr_kmt_k);
		QBUILTIN(qb::traceline, E(G->vr_kmt_k)->origin, E(G->vr_kmt_k)->origin + (G->v_forward * 64.0f), G->TRUE_, G->vr_kmt_k);
		// vr_kmt_h = VR_KMT_SpawnArmed(FALSE, WID_SHOTGUN, trace_endpos - v_forward * 24);
		G->vr_kmt_h = Ent (qc::VR_KMT_SpawnArmed(G->cVR_OffHand, 4.0f, G->trace_endpos - (G->v_forward * 24.0f)));
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 3;
		G->vr_kmt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 3)
	if (G->vr_kmt_step == 3.0f)
	{
		// if(dt < 0.3)
		if (dt < 0.300000012f)
		{
			// return; // (its prop placed)
			return;
		}
		// if(vr_kmt_h.health > 0)
		if (E(G->vr_kmt_h)->health > 0.0f)
		{
			// T_Damage(vr_kmt_h, p, p, 5000);
			qc::T_Damage(G->vr_kmt_h.ofs (), p, p, 5000.0f);
		}
		// if(!VR_KMT_Lying(WID_SHOTGUN, vr_kmt_k.origin) && dt < 5)
		t0 = QCPP_ENOT(qc::VR_KMT_Lying(4.0f, E(G->vr_kmt_k)->origin));
		if (t0 && (dt < 5.0f))
		{
			// return;
			return;
		}
		// VR_AGT_Hunt(vr_kmt_k);
		qc::VR_AGT_Hunt(G->vr_kmt_k.ofs ());
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_kmt_k.enemy = world;
		Ent (G->vr_kmt_k).set (&qfields::enemy, G->world);
		// makevectors(vr_kmt_k.angles);
		QBUILTIN(qb::makevectors, E(G->vr_kmt_k)->angles);
		// VR_AG_Disarm(vr_kmt_k, v_right, 120, "test 206");
		qc::VR_AG_Disarm(G->vr_kmt_k.ofs (), G->v_right, 120.0f, QSTR(73833, "test 206"));
		// VR_KMT_OnlyGuns();
		qc::VR_KMT_OnlyGuns();
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 4;
		G->vr_kmt_step = 4.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 4)
	if (G->vr_kmt_step == 4.0f)
	{
		// if(dt < 8 && !vr_kmt_k.vr_ag_prop)
		t0 = dt < 8.0f;
		if (QI(t0))
		{
			t1 = QI(QCPP_ENOT(E(G->vr_kmt_k)->vr_ag_prop));
		}
		if (t0 && QF(t1))
		{
			// return;
			return;
		}
		// entity lies = VR_KMT_Lying(WID_SHOTGUN, vr_kmt_k.origin);
		lies = qc::VR_KMT_Lying(4.0f, E(G->vr_kmt_k)->origin);
		// lies ? vlen(lies.origin - vr_kmt_k.origin) : -1, dt, vr_kmt_k.vr_ag_pickups,
		if (lies)
		{
			t0 = qbi::vlen(E(lies)->origin - E(G->vr_kmt_k)->origin);
			ternary_77505 = t0;
		}
		else
		{
			ternary_77505 = -1.0f;
			// vr_kmt_k.vr_ag_prop ? vr_kmt_k.vr_ag_prop.netname : "nothing"),
		}
		if (E(G->vr_kmt_k)->vr_ag_prop)
		{
			ternary_77506 = E(E(G->vr_kmt_k)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77506 = QSTR(54842, "nothing");
		}
		QBUILTIN(qb::sprintf, QSTR(73840, "a map's knight, disarmed, leaves the gun %.0f away for %.1f ..."), ternary_77505, dt, E(G->vr_kmt_k)->vr_ag_pickups, ternary_77506);
		// lies != world && !vr_kmt_k.vr_ag_prop && vr_kmt_k.vr_ag_pickups == 0);
		t0 = lies != G->world.ofs ();
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t2 = QCPP_ENOT(E(G->vr_kmt_k)->vr_ag_prop);
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = E(G->vr_kmt_k)->vr_ag_pickups == 0.0f;
		}
		qc::VR_AGT_Check(t1, float(t0 && t2));
		// cvar_set("vr_agknight_ranged_pickup", "1");
		QBUILTIN(qb::cvar_set, QSTR(51216, "vr_agknight_ranged_pickup"), QSTR(54853, "1"));
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 5;
		G->vr_kmt_step = 5.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 5)
	if (G->vr_kmt_step == 5.0f)
	{
		// if((!vr_kmt_k.vr_ag_prop || vr_kmt_k.vr_ag_pickups < 1) && dt < 20)
		t0 = QCPP_ENOT(E(G->vr_kmt_k)->vr_ag_prop);
		if (!QI(t0))
		{
			t1 = QI(E(G->vr_kmt_k)->vr_ag_pickups < 1.0f);
		}
		t0 = t0 || QF(t1);
		if (t0 && (dt < 20.0f))
		{
			// return;
			return;
		}
		// vr_kmt_k.vr_ag_pickups, vr_kmt_k.vr_ag_prop ? vr_kmt_k.vr_ag_prop.netname : "nothing"),
		if (E(G->vr_kmt_k)->vr_ag_prop)
		{
			ternary_77507 = E(E(G->vr_kmt_k)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77507 = QSTR(54842, "nothing");
		}
		QBUILTIN(qb::sprintf, QSTR(73841, "control: with vr_agknight_ranged_pickup 1 it takes it in %.1..."), dt, E(G->vr_kmt_k)->vr_ag_pickups, ternary_77507);
		// vr_kmt_k.vr_ag_pickups >= 1 && vr_kmt_k.vr_ag_wid == WID_SHOTGUN);
		t0 = E(G->vr_kmt_k)->vr_ag_pickups >= 1.0f;
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t2 = E(G->vr_kmt_k)->vr_ag_wid == 4.0f;
		}
		qc::VR_AGT_Check(t1, float(t0 && t2));
		// cvar_set("vr_agknight_ranged_pickup", "0");
		QBUILTIN(qb::cvar_set, QSTR(51216, "vr_agknight_ranged_pickup"), QSTR(53525, "0"));
		// vr_kmt_step = 6;
		G->vr_kmt_step = 6.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 6)
	if (G->vr_kmt_step == 6.0f)
	{
		// VR_KMT_Rest();
		qc::VR_KMT_Rest();
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 7;
		G->vr_kmt_step = 7.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 7 && dt < 3 && !((vr_kmt_k.flags & FL_MONSTER) && (vr_kmt_k.takedamage != DAMAGE_NO) && (vr_kmt_t.flags & FL_MONSTER) &&
	t1 = QI(dt < 3.0f);
	t0 = (G->vr_kmt_step == 7.0f) && QF(t1);
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->vr_kmt_k)->flags & (int)G->FL_MONSTER_));
		t2 = QF(t1) != 0.0f;
		if (QI(t2))
		{
			t2 = E(G->vr_kmt_k)->takedamage != G->cVR_OffHand;
		}
		t1 = QI(QF(t1) && t2);
		if (t1)
		{
			t2 = (float)((int)E(G->vr_kmt_t)->flags & (int)G->FL_MONSTER_);
		}
		t1 = QI(QF(t1) && t2);
		if (t1)
		{
			// (vr_kmt_gun1.flags & FL_MONSTER) && (vr_kmt_gun2.flags & FL_MONSTER)))
			t2 = (float)((int)E(G->vr_kmt_gun1)->flags & (int)G->FL_MONSTER_);
		}
		t1 = QI(QF(t1) && t2);
		if (t1)
		{
			t2 = (float)((int)E(G->vr_kmt_gun2)->flags & (int)G->FL_MONSTER_);
		}
		t1 = QI(!(QF(t1) && t2));
	}
	if (t0 && QF(t1))
	{
		// return;
		return;
	}
	// if(vr_kmt_step == 7)
	if (G->vr_kmt_step == 7.0f)
	{
		// VR_KMT_Infight();
		qc::VR_KMT_Infight();
		// VR_KMT_DisarmGun(vr_kmt_gun1);
		qc::VR_KMT_DisarmGun(G->vr_kmt_gun1.ofs ());
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 10;
		G->vr_kmt_step = 10.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 10)
	if (G->vr_kmt_step == 10.0f)
	{
		// if((!vr_kmt_gun1.vr_ag_prop || vr_kmt_gun1.vr_ag_pickups < 1) && dt < 20)
		t0 = QCPP_ENOT(E(G->vr_kmt_gun1)->vr_ag_prop);
		if (!QI(t0))
		{
			t1 = QI(E(G->vr_kmt_gun1)->vr_ag_pickups < 1.0f);
		}
		t0 = t0 || QF(t1);
		if (t0 && (dt < 20.0f))
		{
			// return;
			return;
		}
		// cvar_hget(cvarh_vr_agknight_ranged_pickup), dt, vr_kmt_gun1.vr_ag_pickups, vr_kmt_gun1.vr_ag_prop ? vr_kmt_gun1.vr_ag_prop.netname : "nothing"),
		t1 = QI(qbi::cvar_hget(G->cvarh_vr_agknight_ranged_pickup));
		if (E(G->vr_kmt_gun1)->vr_ag_prop)
		{
			ternary_77508 = E(E(G->vr_kmt_gun1)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77508 = QSTR(54842, "nothing");
		}
		QBUILTIN(qb::sprintf, QSTR(73842, "the setting %g: a knight spawned with a shotgun, disarmed, t..."), t1, dt, E(G->vr_kmt_gun1)->vr_ag_pickups, ternary_77508);
		// vr_kmt_gun1.vr_ag_pickups >= 1 && vr_kmt_gun1.vr_ag_wid == WID_SHOTGUN);
		t0 = E(G->vr_kmt_gun1)->vr_ag_pickups >= 1.0f;
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t2 = E(G->vr_kmt_gun1)->vr_ag_wid == 4.0f;
		}
		qc::VR_AGT_Check(t1, float(t0 && t2));
		// T_Damage(vr_kmt_gun1, p, p, 9000);
		qc::T_Damage(G->vr_kmt_gun1.ofs (), p, p, 9000.0f);
		// VR_KMT_DisarmGun(vr_kmt_gun2);
		qc::VR_KMT_DisarmGun(G->vr_kmt_gun2.ofs ());
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 11;
		G->vr_kmt_step = 11.0f;
		// return;
		return;
	}
	// if((!vr_kmt_gun2.vr_ag_prop || vr_kmt_gun2.vr_ag_pickups < 1) && dt < 20)
	t0 = QCPP_ENOT(E(G->vr_kmt_gun2)->vr_ag_prop);
	if (!QI(t0))
	{
		t1 = QI(E(G->vr_kmt_gun2)->vr_ag_pickups < 1.0f);
	}
	t0 = t0 || QF(t1);
	if (t0 && (dt < 20.0f))
	{
		// return;
		return;
	}
	// entity lying = VR_KMT_Lying(WID_SHOTGUN, vr_kmt_gun2.origin);
	lying = qc::VR_KMT_Lying(4.0f, E(G->vr_kmt_gun2)->origin);
	// VR_AGT_Print(sprintf("death knight: a shotgun %.0f away (%.0f up), it reaches it %g, seek %s, health %g, frame %g", lying ? vlen(lying.origin - vr_kmt_gun2.orig
	if (lying)
	{
		t0 = qbi::vlen(E(lying)->origin - E(G->vr_kmt_gun2)->origin);
		ternary_77510 = t0;
	}
	else
	{
		ternary_77510 = -1.0f;
		// lying ? lying.origin_z - vr_kmt_gun2.origin_z : 0, lying ? VR_AG_Reachable(vr_kmt_gun2, lying) : 0, vr_kmt_gun2.vr_ag_seek.classname, vr_kmt_gun2.health, vr_kmt
	}
	if (lying)
	{
		ternary_77511 = E(lying)->origin.z - E(G->vr_kmt_gun2)->origin.z;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	if (lying)
	{
		t0 = qc::VR_AG_Reachable(G->vr_kmt_gun2.ofs (), lying);
		ternary_77512 = t0;
	}
	else
	{
		ternary_77512 = 0.0f;
	}
	qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73843, "death knight: a shotgun %.0f away (%.0f up), it reaches it %..."), ternary_77510, ternary_77511, ternary_77512, E(E(G->vr_kmt_gun2)->vr_ag_seek)->classname.bits (), E(G->vr_kmt_gun2)->health, E(G->vr_kmt_gun2)->frame)));
	// cvar_hget(cvarh_vr_agknight_ranged_pickup), dt, vr_kmt_gun2.vr_ag_pickups, vr_kmt_gun2.vr_ag_prop ? vr_kmt_gun2.vr_ag_prop.netname : "nothing"),
	t1 = QI(qbi::cvar_hget(G->cvarh_vr_agknight_ranged_pickup));
	if (E(G->vr_kmt_gun2)->vr_ag_prop)
	{
		ternary_77513 = E(E(G->vr_kmt_gun2)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77513 = QSTR(54842, "nothing");
	}
	QBUILTIN(qb::sprintf, QSTR(73844, "the setting %g: a death knight spawned with a shotgun, disar..."), t1, dt, E(G->vr_kmt_gun2)->vr_ag_pickups, ternary_77513);
	// vr_kmt_gun2.vr_ag_pickups >= 1 && vr_kmt_gun2.vr_ag_wid == WID_SHOTGUN);
	t0 = E(G->vr_kmt_gun2)->vr_ag_pickups >= 1.0f;
	t1 = QI(F(OFS_RETURN));
	if (QI(t0))
	{
		t2 = E(G->vr_kmt_gun2)->vr_ag_wid == 4.0f;
	}
	qc::VR_AGT_Check(t1, float(t0 && t2));
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AKNT_Dk ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AKNT_Dk ();
}
void VR_AKNT_Flag ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AKNT_Flag ();
}
void VR_AKNT_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AKNT_Name ();
}
void VR_AKNT_Spells ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AKNT_Spells (I(OFS_PARM0));
}
void VR_AKNT_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AKNT_Spawn (F(OFS_PARM0));
}
void VR_AKNT_Lying ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AKNT_Lying (QV(OFS_PARM0));
}
void VR_AKNT_Disarm ()
{
	float *const qg = qcvm->globals;
	qc::VR_AKNT_Disarm (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AKNT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AKNT_Frame ();
	QCPP_DONEG();
}
void VR_KMT_TargetUse ()
{
	float *const qg = qcvm->globals;
	qc::VR_KMT_TargetUse ();
	QCPP_DONEG();
}
void VR_KMT_IsKnight ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_KMT_IsKnight (I(OFS_PARM0));
}
void VR_KMT_Armed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_KMT_Armed (I(OFS_PARM0));
}
void VR_KMT_ExpectArmed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_KMT_ExpectArmed (I(OFS_PARM0));
}
void VR_KMT_Census ()
{
	float *const qg = qcvm->globals;
	qc::VR_KMT_Census (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_KMT_SpawnArmed ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_KMT_SpawnArmed (F(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
}
void VR_KMT_TargetKnight ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_KMT_TargetKnight (F(OFS_PARM0));
}
void VR_KMT_Deferred ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_KMT_Deferred ();
}
void VR_KMT_Nearest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_KMT_Nearest ();
}
void VR_KMT_Lying ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_KMT_Lying (F(OFS_PARM0), QV(OFS_PARM1));
}
void VR_KMT_OnlyGuns ()
{
	float *const qg = qcvm->globals;
	qc::VR_KMT_OnlyGuns ();
	QCPP_DONEG();
}
void VR_KMT_Rest ()
{
	float *const qg = qcvm->globals;
	qc::VR_KMT_Rest ();
	QCPP_DONEG();
}
void VR_KMT_Infight ()
{
	float *const qg = qcvm->globals;
	qc::VR_KMT_Infight ();
	QCPP_DONEG();
}
void VR_KMT_DisarmGun ()
{
	float *const qg = qcvm->globals;
	qc::VR_KMT_DisarmGun (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_KMT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_KMT_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
