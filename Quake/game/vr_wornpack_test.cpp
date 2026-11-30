// vr_wornpack_test.cpp -- the game code of QuakeC's vr_wornpack_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_wornpack_test.h"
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
constexpr int angles_y = 20;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int strcat = 9630;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int nextent = 41;
constexpr int canragdoll = 159;
constexpr int sprintf = 65;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int limbpiece = 187;
constexpr int traceline = 15;
constexpr int ragdollbone = 176;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int isragdoll = 149;
constexpr int localcmd = 39;
constexpr int weapondrawnpose = 95;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WPT_FitNow = 20821;
constexpr int VR_WPT_FitCvar = 20822;
constexpr int VR_WPT_SpawnKind = 20823;
constexpr int VR_WPT_Spawn = 20824;
constexpr int VR_WPT_Loose = 20825;
constexpr int VR_WPT_Hit = 20826;
constexpr int VR_WPT_End = 20827;
constexpr int VR_WPT_KnockDown = 20828;
constexpr int VR_WPT_Begin = 20829;
constexpr int VR_WPT_Shot = 20830;
constexpr int VR_WPT_Standing = 20831;
constexpr int VR_WPT_Down = 20832;
constexpr int VR_WPT_Deaths = 20833;
constexpr int VR_WPT_Gibbed = 20834;
constexpr int VR_WPT_HandsOnPack = 20835;
constexpr int VR_WPT_HandsBack = 20836;
constexpr int VR_WPL_End = 20837;
constexpr int VR_WPL_Begin = 20838;
constexpr int VR_WPL_Track = 20839;
constexpr int VR_WPL_Standing = 20840;
constexpr int VR_WPL_Down = 20841;
constexpr int VR_WPL_Others = 20842;
constexpr int VR_WPB_Begin = 20843;
constexpr int VR_WPB_Frame = 20844;
constexpr int VR_WPR_Run = 20845;
constexpr int VR_WPT_Eyeshot = 20846;
constexpr int VR_WPP_Begin = 20847;
constexpr int VR_WPP_Frame = 20848;
constexpr int VR_WornPack_TestFrame = 20849;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_wornpack_test.qc:26
float VR_WPT_FitNow (float grunt, float knight, float dknight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_FitNow, 2);
	float ternary, ternary_77503;
	// return cvar_hget(vr_wpt_kind == VR_AM_KNIGHT ? knight : (vr_wpt_kind == VR_AM_DKNIGHT ? dknight : grunt));
	if (G->vr_wpt_kind == G->VR_ATT_DAGGER_)
	{
		ternary = knight;
	}
	else
	{
		if (G->vr_wpt_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			ternary_77503 = dknight;
		}
		else
		{
			ternary_77503 = grunt;
		}
		ternary = ternary_77503;
	}
	return qbi::cvar_hget(ternary);
}

// vr_wornpack_test.qc:32
int VR_WPT_FitCvar (int which)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_FitCvar, 2);
	int ternary, ternary_77501;
	// return strcat(vr_wpt_kind == VR_AM_KNIGHT ? "vr_worn_backpack_knight_" : (vr_wpt_kind == VR_AM_DKNIGHT ? "vr_worn_backpack_dknight_" :
	if (G->vr_wpt_kind == G->VR_ATT_DAGGER_)
	{
		ternary = QSTR(72501, "vr_worn_backpack_knight_");
	}
	else
	{
		if (G->vr_wpt_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			ternary_77501 = QSTR(72502, "vr_worn_backpack_dknight_");
			// "vr_worn_backpack_grunt_"), which);
		}
		else
		{
			ternary_77501 = QSTR(72503, "vr_worn_backpack_grunt_");
		}
		ternary = ternary_77501;
	}
	return QBUILTINI(qb::strcat, ternary, which);
}

// vr_wornpack_test.qc:49
int VR_WPT_SpawnKind (int p, float kind, float wid, float side, float ahead, float away)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_SpawnKind, 2);
	float ternary, t1, t2;
	int oldself, g_;
	glm::vec3 fw, v0;
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize(fw);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, p.origin + fw * ahead + v_right * side);
	v0 = E(p)->origin + (fw * ahead);
	QBUILTIN(qb::setorigin, G->self, v0 + (G->v_right * side));
	// self.angles_y = vectoyaw(p.origin - self.origin) + (away ? 180 : 0);
	QBUILTIN(qb::vectoyaw, E(p)->origin - E(G->self)->origin);
	t2 = F(OFS_RETURN);
	if (away != 0.0f)
	{
		ternary = 180.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	t1 = t2 + ternary;
	QSETF(G->self, fld::angles_y, 702476, t1);
	// self.weapon = wid;
	game::self ().set (&qfields::weapon, wid);
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn(kind);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// g.vr_ar_type = 0;
	Ent (g_).set (&qfields::vr_ar_type, 0.0f);
	// g.vr_ar_mask = 0;
	Ent (g_).set (&qfields::vr_ar_mask, 0.0f);
	// g.health = 1000;
	Ent (g_).set (&qfields::health, 1000.0f);
	// return g;
	return g_;
}

// vr_wornpack_test.qc:70
int VR_WPT_Spawn (int p, float wid, float side, float ahead, float away)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Spawn, 7);
	// return VR_WPT_SpawnKind(p, vr_wpt_kind, wid, side, ahead, away);
	return qc::VR_WPT_SpawnKind(p, G->vr_wpt_kind, wid, side, ahead, away);
}

// vr_wornpack_test.qc:76
float VR_WPT_Loose ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Loose, 3);
	float n;
	int t1 = I(87690); // (read before written on a path: the VM's slot)
	int e, t0;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n = n + (e.model == "progs/backpack.mdl" && e.classname != "vr_wornpack");
		t0 = QI(QCPP_SEQ(E(e)->model, QSTR(54033, "progs/backpack.mdl")));
		if (t0)
		{
			t1 = QI(QCPP_SNE(E(e)->classname, QSTR(58772, "vr_wornpack")));
		}
		n = n + (QF(t0) && QF(t1));
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return n;
	return n;
}

// vr_wornpack_test.qc:89
void VR_WPT_Hit (int g_, int p, glm::vec3 at, float d)
{
	const FnFrame frame (fnum::VR_WPT_Hit, 4);
	// VR_Hit_SetZone(g, 0, at);
	qc::VR_Hit_SetZone(g_, 0.0f, at);
	// T_Damage(g, p, p, d);
	qc::T_Damage(g_, p, p, d);
	// };
}

// vr_wornpack_test.qc:95
void VR_WPT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_End, 2);
	// cvar_set("vr_worn_backpack_pool", ftos(vr_wpt_old_pool));
	F(OFS_PARM0) = G->vr_wpt_old_pool;
	QCPP_BUILTIN(702527, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(53417, "vr_worn_backpack_pool");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(702530, 2, 49); // cvar_set
	// cvar_set("vr_worn_backpack_hit_roll", ftos(vr_wpt_old_roll));
	F(OFS_PARM0) = G->vr_wpt_old_roll;
	QCPP_BUILTIN(702532, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(53407, "vr_worn_backpack_hit_roll");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(702535, 2, 49); // cvar_set
	// localcmd("-graboff\n");
	I(OFS_PARM0) = QSTR(59096, "-graboff\n");
	QCPP_BUILTIN(702537, 1, 39); // localcmd
	// cvar_set("vr_worn_backpack_hit_roll", ftos(vr_wpt_old_chance));
	F(OFS_PARM0) = G->vr_wpt_old_chance;
	QCPP_BUILTIN(702539, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(53407, "vr_worn_backpack_hit_roll");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(702542, 2, 49); // cvar_set
	// cvar_set("vr_worn_backpack_hit_ref", ftos(vr_wpt_old_ref));
	F(OFS_PARM0) = G->vr_wpt_old_ref;
	QCPP_BUILTIN(702544, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(53406, "vr_worn_backpack_hit_ref");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(702547, 2, 49); // cvar_set
	// cvar_set("vr_worn_backpack_debug", ftos(vr_wpt_old_debug));
	F(OFS_PARM0) = G->vr_wpt_old_debug;
	QCPP_BUILTIN(702549, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(53397, "vr_worn_backpack_debug");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(702552, 2, 49); // cvar_set
	// cvar_set("vr_mock_hand_to_absolute", "0");
	I(OFS_PARM0) = QSTR(72504, "vr_mock_hand_to_absolute");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(702555, 2, 49); // cvar_set
	// localcmd("-grabmain\n");
	I(OFS_PARM0) = QSTR(59186, "-grabmain\n");
	QCPP_BUILTIN(702557, 1, 39); // localcmd
	// vr_wpt_state = 0;
	G->vr_wpt_state = 0.0f;
	// VR_Test_Verdict();
	QCPP_CALL(702559, 0, qct::VR_Test_Verdict);
	// };
}

// vr_wornpack_test.qc:109
void VR_WPT_KnockDown (int g_, int p, float speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_KnockDown, 2);
	glm::vec3 away, v0;
	// if(!canragdoll(g) || !VR_Knockdown_MakeRoom(g))
	if (!QBUILTINF(qb::canragdoll, g_) || !qc::VR_Knockdown_MakeRoom(g_))
	{
		// VR_Test_Check(FALSE, sprintf("%s can be knocked down", g.netname));
		QBUILTIN(qb::sprintf, QSTR(72505, "%s can be knocked down"), E(g_)->netname.bits ());
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// return;
		return;
	}
	// vector away = g.origin - p.origin;
	away = E(g_)->origin - E(p)->origin;
	// away_z = 0;
	away.z = 0.0f;
	// g.velocity = normalize(away) * speed + '0 0 40';
	v0 = qbi::normalize(away) * speed;
	Ent (g_).set (&qfields::velocity, v0 + glm::vec3(0.0f, 0.0f, 40.0f));
	// VR_Knockdown_Start(g);
	qc::VR_Knockdown_Start(g_);
	// };
}

// vr_wornpack_test.qc:122
void VR_WPT_Begin (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Begin, 2);
	// VR_Test_Begin("wornpack");
	qc::VR_Test_Begin(QSTR(72506, "wornpack"));
	// vr_wpt_old_chance = cvar_hget(cvarh_vr_worn_backpack_hit_roll);
	G->vr_wpt_old_chance = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_roll);
	// vr_wpt_old_pool = cvar_hget(cvarh_vr_worn_backpack_pool);
	G->vr_wpt_old_pool = qbi::cvar_hget(G->cvarh_vr_worn_backpack_pool);
	// vr_wpt_old_roll = vr_wpt_old_chance;
	G->vr_wpt_old_roll = G->vr_wpt_old_chance;
	// vr_wpt_old_ref = cvar_hget(cvarh_vr_worn_backpack_hit_ref);
	G->vr_wpt_old_ref = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_ref);
	// vr_wpt_old_debug = cvar_hget(cvarh_vr_worn_backpack_debug);
	G->vr_wpt_old_debug = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug);
	// cvar_set("vr_worn_backpack_debug", ftos(max(1, vr_wpt_old_debug)));
	QBUILTIN(qb::ftos, qbi::max_(1.0f, G->vr_wpt_old_debug));
	QBUILTIN(qb::cvar_set, QSTR(53397, "vr_worn_backpack_debug"), F(OFS_RETURN));
	// vr_wpt_e = VR_WPT_SpawnKind(p, VR_AM_ENFORCER, WID_SHOTGUN, 60, 120, FALSE); // (the loot's control: an enforcer drops its own)
	G->vr_wpt_e = Ent (qc::VR_WPT_SpawnKind(p, G->TRUE_, 4.0f, 60.0f, 120.0f, G->cVR_OffHand));
	// cvar_set("vr_worn_backpack_pool", "30");
	QBUILTIN(qb::cvar_set, QSTR(53417, "vr_worn_backpack_pool"), QSTR(60446, "30"));
	// cvar_set("vr_worn_backpack_hit_roll", "0");
	QBUILTIN(qb::cvar_set, QSTR(53407, "vr_worn_backpack_hit_roll"), QSTR(53525, "0"));
	// vr_wpt_a = VR_WPT_Spawn(p, WID_SHOTGUN, -60, 120, TRUE);
	G->vr_wpt_a = Ent (qc::VR_WPT_Spawn(p, 4.0f, -60.0f, 120.0f, G->TRUE_));
	// vr_wpt_b = VR_WPT_Spawn(p, WID_SHOTGUN, 35, 70, FALSE);
	G->vr_wpt_b = Ent (qc::VR_WPT_Spawn(p, 4.0f, 35.0f, 70.0f, G->cVR_OffHand));
	// vr_wpt_c = VR_WPT_Spawn(p, WID_SHOTGUN, 25, 150, FALSE);
	G->vr_wpt_c = Ent (qc::VR_WPT_Spawn(p, 4.0f, 25.0f, 150.0f, G->cVR_OffHand));
	// vr_wpt_d = VR_WPT_Spawn(p, WID_SHOTGUN, 0, 200, FALSE);
	G->vr_wpt_d = Ent (qc::VR_WPT_Spawn(p, 4.0f, 0.0f, 200.0f, G->cVR_OffHand));
	// vr_wpt_f = VR_WPT_Spawn(p, WID_SHOTGUN, 90, 200, FALSE);
	G->vr_wpt_f = Ent (qc::VR_WPT_Spawn(p, 4.0f, 90.0f, 200.0f, G->cVR_OffHand));
	// vr_wpt_g = VR_WPT_Spawn(p, WID_NAILGUN, -50, 40, TRUE);
	G->vr_wpt_g = Ent (qc::VR_WPT_Spawn(p, 6.0f, -50.0f, 40.0f, G->TRUE_));
	// vr_wpt_sm = VR_WPT_Spawn(p, WID_NAILGUN, -85, 70, TRUE);
	G->vr_wpt_sm = Ent (qc::VR_WPT_Spawn(p, 6.0f, -85.0f, 70.0f, G->TRUE_));
	// vr_wpt_s = VR_WPT_Spawn(p, WID_SWORD, 100, 100, FALSE);
	G->vr_wpt_s = Ent (qc::VR_WPT_Spawn(p, 13.0f, 100.0f, 100.0f, G->cVR_OffHand));
	// vr_wpt_u = VR_WPT_Spawn(p, -1, -30, 180, FALSE);
	G->vr_wpt_u = Ent (qc::VR_WPT_Spawn(p, -1.0f, -30.0f, 180.0f, G->cVR_OffHand));
	// vr_wpt_f.netname = "F";
	Ent (G->vr_wpt_f).set (&qfields::netname, game::Str (QSTR(56274, "F")));
	// vr_wpt_a.netname = "A";
	Ent (G->vr_wpt_a).set (&qfields::netname, game::Str (QSTR(56272, "A")));
	// vr_wpt_b.netname = "B";
	Ent (G->vr_wpt_b).set (&qfields::netname, game::Str (QSTR(72507, "B")));
	// vr_wpt_c.netname = "C";
	Ent (G->vr_wpt_c).set (&qfields::netname, game::Str (QSTR(72508, "C")));
	// vr_wpt_d.netname = "D";
	Ent (G->vr_wpt_d).set (&qfields::netname, game::Str (QSTR(72509, "D")));
	// vr_wpt_e.netname = "E";
	Ent (G->vr_wpt_e).set (&qfields::netname, game::Str (QSTR(60574, "E")));
	// vr_wpt_g.netname = "G";
	Ent (G->vr_wpt_g).set (&qfields::netname, game::Str (QSTR(72510, "G")));
	// vr_wpt_sm.netname = "M";
	Ent (G->vr_wpt_sm).set (&qfields::netname, game::Str (QSTR(72511, "M")));
	// vr_wpt_s.netname = "S";
	Ent (G->vr_wpt_s).set (&qfields::netname, game::Str (QSTR(56271, "S")));
	// vr_wpt_u.netname = "U";
	Ent (G->vr_wpt_u).set (&qfields::netname, game::Str (QSTR(72512, "U")));
	// vr_wpt_state = 2;
	G->vr_wpt_state = 2.0f;
	// };
}

// vr_wornpack_test.qc:157
void VR_WPT_Shot (int g_, int p, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Shot, 3);
	float t1 = F(87690); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 mid;
	// makevectors([0, g.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
	// vector mid = limbpiece(g, 0, 22);
	mid = QBUILTINV(qb::limbpiece, g_, 0.0f, 22.0f);
	// traceline(mid - v_forward * 24, mid + v_forward * 20, MOVE_HITMODEL, p);
	QBUILTIN(qb::traceline, mid - (G->v_forward * 24.0f), mid + (G->v_forward * 20.0f), G->FL_ONGROUND_, p);
	// VR_Test_Check(trace_ent == g && ragdollbone(g, trace_endpos, QVR_WORNPACK_AT) <= VR_WP_SHOT_REACH,
	t0 = G->trace_ent.ofs () == g_;
	if (QI(t0))
	{
		QBUILTIN(qb::ragdollbone, g_, G->trace_endpos, G->QVR_WORNPACK_AT_);
		t1 = F(OFS_RETURN) <= G->VR_MELEE_RELOAD_FROM_;
	}
	t0 = t0 && t1;
	// ragdollbone(g, trace_endpos, QVR_WORNPACK_AT)));
	QBUILTIN(qb::ragdollbone, g_, G->trace_endpos, G->QVR_WORNPACK_AT_);
	QBUILTIN(qb::sprintf, QSTR(72513, "a shot from behind meets %s's pack (met %s, %.2f units off i..."), E(g_)->netname.bits (), E(G->trace_ent)->classname.bits (), F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Hit_SetZone(g, 0, trace_endpos);
	qc::VR_Hit_SetZone(g_, 0.0f, G->trace_endpos);
	// VR_Hit_BeginAs(QVR_HITKIND_SHOT, FALSE);
	qc::VR_Hit_BeginAs(G->AID_LAVA_NAILS_, G->cVR_OffHand);
	// T_Damage(g, p, p, d);
	qc::T_Damage(g_, p, p, d);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// };
}

// vr_wornpack_test.qc:172
void VR_WPT_Standing (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Standing, 3);
	float t0 = F(77562); // (read before written on a path: the VM's slot)
	float back, up, rear, up0, otherWas, ternary_77516, upWas, upOther, upMine, r0, s0, fitYaw, fitPitch, dyaw, onIn, offOut, bad, y, near_, k, onPack, wrong, ternary_77549, dmg0, d1, d2, rg, t10;
	int t1 = I(77563); // (read before written on a path: the VM's slot)
	int a, pk, upName, otherName, ternary, ternary_77548, blast, sm;
	glm::vec3 mid, packExt, atOther, atMine, sz, st, en, smid, v0;
	// entity a = vr_wpt_a;
	a = G->vr_wpt_a.ofs ();
	// entity pk = a.vr_wp_pack;
	pk = E(a)->vr_wp_pack.ofs ();
	// VR_Test_Check(pk && a.vr_wp_worn == 1 && pk.model == "progs/backpack.mdl" && pk.vr_wp_state == VR_WP_WORN &&
	if (pk)
	{
		t0 = E(a)->vr_wp_worn == 1.0f;
	}
	t0 = QF(pk) && t0;
	if (QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(pk)->model, QSTR(54033, "progs/backpack.mdl")));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(pk)->vr_wp_state == G->TRUE_);
	}
	t0 = t0 && QF(t1);
	// a.vr_wp_had && !vr_wpt_s.vr_wp_pack && !vr_wpt_u.vr_wp_pack && !vr_wpt_s.vr_wp_worn && !vr_wpt_u.vr_wp_worn &&
	t1 = QI(E(a)->vr_wp_had);
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(QCPP_ENOT(E(G->vr_wpt_s)->vr_wp_pack));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(QCPP_ENOT(E(G->vr_wpt_u)->vr_wp_pack));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!E(G->vr_wpt_s)->vr_wp_worn);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!E(G->vr_wpt_u)->vr_wp_worn);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// !vr_wpt_s.vr_wp_had && !vr_wpt_u.vr_wp_had, sprintf("A (a gun) wears a pack (worn %g, state %g); S (a sword) and U (its fists) none", a.vr_wp_worn, pk.vr_wp_sta
		t1 = QI(!E(G->vr_wpt_s)->vr_wp_had);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!E(G->vr_wpt_u)->vr_wp_had);
	}
	t0 = t0 && QF(t1);
	QBUILTIN(qb::sprintf, QSTR(72514, "A (a gun) wears a pack (worn %g, state %g); S (a sword) and ..."), E(a)->vr_wp_worn, E(pk)->vr_wp_state);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// vector mid = limbpiece(a, 0, 22);
	mid = QBUILTINV(qb::limbpiece, a, 0.0f, 22.0f);
	// makevectors([0, a.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(a)->angles.y);
	// float back = (mid - a.origin) * v_forward;
	back = qdot(mid - E(a)->origin, G->v_forward);
	// float up = mid_z - a.origin_z;
	up = mid.z - E(a)->origin.z;
	// vector packExt = limbpiece(a, 0, 23);
	packExt = QBUILTINV(qb::limbpiece, a, 0.0f, 23.0f);
	// float rear = back - fabs(v_forward_x) * packExt_x - fabs(v_forward_y) * packExt_y;
	t0 = qbi::fabs(G->v_forward.x) * packExt.x;
	t0 = back - t0;
	t1 = QI(qbi::fabs(G->v_forward.y) * packExt.y);
	rear = t0 - QF(t1);
	// VR_Test_Check(rear < -4 && rear > -24 && up > 4 && up < 30 && vlen(pk.origin - limbpiece(a, 0, 20)) < 3,
	t0 = (rear < -4.0f) && (rear > -24.0f);
	t0 = t0 && (up > 4.0f);
	t1 = QI(up < 30.0f);
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		v0 = E(pk)->origin;
		t1 = QI(qbi::vlen(v0 - QBUILTINV(qb::limbpiece, a, 0.0f, 20.0f)) < 3.0f);
	}
	t0 = t0 && QF(t1);
	// vlen(pk.origin - limbpiece(a, 0, 20))));
	v0 = E(pk)->origin;
	F(OFS_RETURN) = qbi::vlen(v0 - QBUILTINV(qb::limbpiece, a, 0.0f, 20.0f));
	QBUILTIN(qb::sprintf, QSTR(72515, "on its back: its rear %.1f units behind its middle (its own ..."), rear, back, up, F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(pk.solid == SOLID_NOT && !(pk.flags & FL_FORCEGRABBABLE) && !(pk.flags & FL_ITEM) &&
	t0 = E(pk)->solid == G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = QI(!(float)((int)E(pk)->flags & (int)G->FL_FORCEGRABBABLE_));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!(float)((int)E(pk)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// pk.handtouch != VR_Carry_Handtouch, "not takeable from the living (not touchable, not force-grabbable)");
		t1 = QI(E(pk)->handtouch != G->VR_Carry_Handtouch);
	}
	qc::VR_Test_Check(float(t0 && QF(t1)), QSTR(72516, "not takeable from the living (not touchable, not force-grabb..."));
	// float up0 = mid_z;
	up0 = mid.z;
	// string upName = VR_WPT_FitCvar("z");
	upName = qc::VR_WPT_FitCvar(QSTR(55421, "z"));
	// string otherName = vr_wpt_kind == VR_AM_KNIGHT ? "vr_worn_backpack_grunt_z" : "vr_worn_backpack_knight_z";
	if (G->vr_wpt_kind == G->VR_ATT_DAGGER_)
	{
		ternary = QSTR(53405, "vr_worn_backpack_grunt_z");
	}
	else
	{
		ternary = QSTR(53412, "vr_worn_backpack_knight_z");
	}
	otherName = ternary;
	// float otherWas = vr_wpt_kind == VR_AM_KNIGHT ? cvar_hget(cvarh_vr_worn_backpack_grunt_z) : cvar_hget(cvarh_vr_worn_backpack_knight_z);
	if (G->vr_wpt_kind == G->VR_ATT_DAGGER_)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_grunt_z);
		ternary_77516 = t0;
	}
	else
	{
		ternary_77516 = qbi::cvar_hget(G->cvarh_vr_worn_backpack_knight_z);
	}
	otherWas = ternary_77516;
	// float upWas = VR_WPT_FitNow(cvarh_vr_worn_backpack_grunt_z, cvarh_vr_worn_backpack_knight_z, cvarh_vr_worn_backpack_dknight_z);
	upWas = qc::VR_WPT_FitNow(G->cvarh_vr_worn_backpack_grunt_z, G->cvarh_vr_worn_backpack_knight_z, G->cvarh_vr_worn_backpack_dknight_z);
	// cvar_set(otherName, ftos(otherWas + 5));
	QBUILTIN(qb::ftos, otherWas + 5.0f);
	QBUILTIN(qb::cvar_set, otherName, F(OFS_RETURN));
	// vector atOther = limbpiece(a, 0, 22);
	atOther = QBUILTINV(qb::limbpiece, a, 0.0f, 22.0f);
	// float upOther = atOther_z;
	upOther = atOther.z;
	// cvar_set(otherName, ftos(otherWas));
	QBUILTIN(qb::ftos, otherWas);
	QBUILTIN(qb::cvar_set, otherName, F(OFS_RETURN));
	// cvar_set(upName, ftos(upWas + 4));
	QBUILTIN(qb::ftos, upWas + 4.0f);
	QBUILTIN(qb::cvar_set, upName, F(OFS_RETURN));
	// vector atMine = limbpiece(a, 0, 22);
	atMine = QBUILTINV(qb::limbpiece, a, 0.0f, 22.0f);
	// float upMine = atMine_z;
	upMine = atMine.z;
	// cvar_set(upName, ftos(upWas));
	QBUILTIN(qb::ftos, upWas);
	QBUILTIN(qb::cvar_set, upName, F(OFS_RETURN));
	// VR_Test_Check(fabs(upOther - up0) < 0.01 && upMine - up0 > 3 && upMine - up0 < 5, sprintf("its kind's Up 4 moves the pack %.2f up at once; another kind's 5 move
	t0 = qbi::fabs(upOther - up0) < 0.00999999978f;
	if (QI(t0))
	{
		t1 = QI((upMine - up0) > 3.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI((upMine - up0) < 5.0f);
	}
	t0 = t0 && QF(t1);
	// upMine - up0, upOther - up0));
	QBUILTIN(qb::sprintf, QSTR(72517, "its kind's Up 4 moves the pack %.2f up at once; another kind..."), upMine - up0, upOther - up0);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float r0 = a.vr_ag_reserve;
	r0 = E(a)->vr_ag_reserve;
	// float s0 = a.ammo_shells;
	s0 = E(a)->ammo_shells;
	// VR_WPT_Hit(a, p, a.origin + v_forward * 12 + '0 0 18', 10);
	qc::VR_WPT_Hit(a, p, (E(a)->origin + (G->v_forward * 12.0f)) + glm::vec3(0.0f, 0.0f, 18.0f), 10.0f);
	// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN, sprintf("a hit on its chest leaves the pack on (%g units from it)",
	t0 = E(pk)->vr_wp_state == G->TRUE_;
	// ragdollbone(a, a.origin + v_forward * 12 + '0 0 18', QVR_WORNPACK_AT)));
	QBUILTIN(qb::ragdollbone, a, (E(a)->origin + (G->v_forward * 12.0f)) + glm::vec3(0.0f, 0.0f, 18.0f), G->QVR_WORNPACK_AT_);
	QBUILTIN(qb::sprintf, QSTR(72518, "a hit on its chest leaves the pack on (%g units from it)"), F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float fitYaw = VR_WPT_FitNow(cvarh_vr_worn_backpack_grunt_yaw, cvarh_vr_worn_backpack_knight_yaw, cvarh_vr_worn_backpack_dknight_yaw);
	fitYaw = qc::VR_WPT_FitNow(G->cvarh_vr_worn_backpack_grunt_yaw, G->cvarh_vr_worn_backpack_knight_yaw, G->cvarh_vr_worn_backpack_dknight_yaw);
	// float fitPitch = VR_WPT_FitNow(cvarh_vr_worn_backpack_grunt_pitch, cvarh_vr_worn_backpack_knight_pitch, cvarh_vr_worn_backpack_dknight_pitch);
	fitPitch = qc::VR_WPT_FitNow(G->cvarh_vr_worn_backpack_grunt_pitch, G->cvarh_vr_worn_backpack_knight_pitch, G->cvarh_vr_worn_backpack_dknight_pitch);
	// float dyaw = pk.angles_y - a.angles_y - fitYaw;
	t1 = QI(E(a)->angles.y);
	dyaw = (E(pk)->angles.y - QF(t1)) - fitYaw;
	// dyaw = dyaw - 360 * floor((dyaw + 180) / 360);
	t0 = 360.0f * qbi::floor((dyaw + 180.0f) / 360.0f);
	dyaw = dyaw - t0;
	// vector sz = pk.maxs - pk.mins;
	sz = E(pk)->maxs - E(pk)->mins;
	// VR_Test_Check(fabs(dyaw) < 25 && fabs(pk.angles_x) < 30 + fabs(fitPitch) && fabs(pk.angles_z) < 25 && pk.vr_wp_state == VR_WP_WORN,
	t0 = qbi::fabs(dyaw) < 25.0f;
	if (QI(t0))
	{
		t1 = QI(qbi::fabs(E(pk)->angles.x));
		t10 = 30.0f + qbi::fabs(fitPitch);
		t1 = QI(QF(t1) < t10);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(qbi::fabs(E(pk)->angles.z) < 25.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(pk)->vr_wp_state == G->TRUE_);
	}
	t0 = t0 && QF(t1);
	// pk.angles_x, fitPitch, pk.angles_z));
	QBUILTIN(qb::sprintf, QSTR(72519, "on its back as its fit says, turned with it: yaw %.1f off it..."), dyaw, fitYaw, E(pk)->angles.x, fitPitch, E(pk)->angles.z);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(sz_x < 17 && sz_y < 17 && sz_z < 20 && sz_z > 10, sprintf("its box round its model as turned: %.1f x %.1f x %.1f",
	t0 = (sz.x < 17.0f) && (sz.y < 17.0f);
	t0 = t0 && (sz.z < 20.0f);
	t1 = QI(sz.z > 10.0f);
	t0 = t0 && QF(t1);
	// sz_x, sz_y, sz_z));
	QBUILTIN(qb::sprintf, QSTR(72520, "its box round its model as turned: %.1f x %.1f x %.1f"), sz.x, sz.y, sz.z);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float onIn = 0;
	onIn = 0.0f;
	// float offOut = 0;
	offOut = 0.0f;
	// float bad = 0;
	bad = 0.0f;
	// float y = -14;
	y = -14.0f;
	// makevectors([0, a.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(a)->angles.y);
	// while(y <= 14)
	for (;;)
	{
		frame.loop (2);
		if (!(y <= 14.0f)) break;
		// vector st = mid - v_forward * 60 + v_right * y;
		st = (mid - (G->v_forward * 60.0f)) + (G->v_right * y);
		// vector en = mid + v_forward * 60 + v_right * y;
		en = (mid + (G->v_forward * 60.0f)) + (G->v_right * y);
		// float near = 99;
		near_ = 99.0f;
		// float k = 0;
		k = 0.0f;
		// while(k <= 120)
		for (;;)
		{
			frame.loop (2);
			if (!(k <= 120.0f)) break;
			// near = min(near, ragdollbone(a, st + v_forward * k, QVR_WORNPACK_AT));
			QBUILTIN(qb::ragdollbone, a, st + (G->v_forward * k), G->QVR_WORNPACK_AT_);
			near_ = qbi::min_(near_, F(OFS_RETURN));
			// k = k + 0.5;
			k = k + 0.5f;
		}
		// }
		// traceline(st, en, MOVE_HITMODEL, p);
		QBUILTIN(qb::traceline, st, en, G->FL_ONGROUND_, p);
		// float onPack = trace_ent == a && ragdollbone(a, trace_endpos, QVR_WORNPACK_AT) <= VR_WP_SHOT_REACH;
		t0 = G->trace_ent.ofs () == a;
		if (QI(t0))
		{
			QBUILTIN(qb::ragdollbone, a, G->trace_endpos, G->QVR_WORNPACK_AT_);
			t1 = QI(F(OFS_RETURN) <= G->VR_MELEE_RELOAD_FROM_);
		}
		onPack = t0 && QF(t1);
		// float wrong = (near <= 0) ? !onPack : ((near > 0.6) ? onPack : FALSE);
		if (near_ <= 0.0f)
		{
			ternary_77548 = QI(!onPack);
		}
		else
		{
			if (near_ > 0.600000024f)
			{
				ternary_77549 = onPack;
			}
			else
			{
				ternary_77549 = G->cVR_OffHand;
			}
			ternary_77548 = QI(ternary_77549);
		}
		wrong = QF(ternary_77548);
		// if(wrong)
		if (wrong != 0.0f)
		{
			// ragdollbone(a, trace_endpos, QVR_WORNPACK_AT)));
			QBUILTIN(qb::ragdollbone, a, G->trace_endpos, G->QVR_WORNPACK_AT_);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(72521, "wornpack: shot %g units across: %.2f from the box, met %s %...."), y, near_, E(G->trace_ent)->classname.bits (), F(OFS_RETURN)));
		}
		// if(near <= 0)
		if (near_ <= 0.0f)
		{
			// onIn = onIn + onPack;
			onIn = onIn + onPack;
			// bad = bad + !onPack;
			bad = bad + (!onPack);
			// else if(near > 0.6)
		}
		else if (near_ > 0.600000024f)
		{
			// offOut = offOut + !onPack;
			offOut = offOut + (!onPack);
			// bad = bad + onPack;
			bad = bad + onPack;
		}
		// y = y + 1;
		y = y + 1.0f;
	}
	// }
	// VR_Test_Check(bad == 0 && onIn >= 6, sprintf("shots across it meet the pack's box only: %g on it, %g past it, %g wrong", onIn,
	t1 = QI(onIn >= 6.0f);
	t0 = (bad == 0.0f) && QF(t1);
	// offOut, bad));
	QBUILTIN(qb::sprintf, QSTR(72522, "shots across it meet the pack's box only: %g on it, %g past ..."), onIn, offOut, bad);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// vr_wpt_rips0 = vr_wp_rips;
	G->vr_wpt_rips0 = G->vr_wp_rips;
	// a.enemy = world;
	Ent (a).set (&qfields::enemy, G->world);
	// float dmg0 = pk.vr_wp_dmg;
	dmg0 = E(pk)->vr_wp_dmg;
	// pk.vr_wp_dmg = 0;
	Ent (pk).set (&qfields::vr_wp_dmg, 0.0f);
	// VR_WPT_Hit(a, p, mid, 12);
	qc::VR_WPT_Hit(a, p, mid, 12.0f);
	// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN && pk.vr_wp_dmg >= 12 && pk.vr_wp_dmg == vr_wp_hit_counted && a.enemy == p,
	t0 = E(pk)->vr_wp_state == G->TRUE_;
	if (QI(t0))
	{
		t1 = QI(E(pk)->vr_wp_dmg >= 12.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(pk)->vr_wp_dmg == G->vr_wp_hit_counted);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(a)->enemy.ofs () == p);
	}
	t0 = t0 && QF(t1);
	// dmg0, a.enemy.classname));
	QBUILTIN(qb::sprintf, QSTR(72523, "a hit of 12 on the pack counts its damage (%g of 30; %g befo..."), E(pk)->vr_wp_dmg, dmg0, E(E(a)->enemy)->classname.bits ());
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float d1 = pk.vr_wp_dmg;
	d1 = E(pk)->vr_wp_dmg;
	// entity blast = spawn();
	blast = QBUILTINI(qb::spawn);
	// setorigin(blast, a.origin + v_right * 40);
	QBUILTIN(qb::setorigin, blast, E(a)->origin + (G->v_right * 40.0f));
	// VR_Hit_BeginAs(QVR_HITKIND_SPLASH, FALSE);
	qc::VR_Hit_BeginAs(G->QVR_HS_RIGHT_HIP_HOLSTER_, G->cVR_OffHand);
	// T_Damage(a, blast, p, 8);
	qc::T_Damage(a, blast, p, 8.0f);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// float d2 = pk.vr_wp_dmg;
	d2 = E(pk)->vr_wp_dmg;
	// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN && d2 > d1 && d2 < 30, sprintf("an explosion's damage counts (%g of 30)", d2));
	t0 = (E(pk)->vr_wp_state == G->TRUE_) && (d2 > d1);
	t1 = QI(d2 < 30.0f);
	t0 = t0 && QF(t1);
	QBUILTIN(qb::sprintf, QSTR(72524, "an explosion's damage counts (%g of 30)"), d2);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// blast.classname = "vr_adpoison";
	Ent (blast).set (&qfields::classname, game::Str (QSTR(70635, "vr_adpoison")));
	// T_Damage(a, blast, p, 10);
	qc::T_Damage(a, blast, p, 10.0f);
	// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN && pk.vr_wp_dmg == d2, sprintf("poison doesn't (%g of 30)", pk.vr_wp_dmg));
	t0 = E(pk)->vr_wp_state == G->TRUE_;
	if (QI(t0))
	{
		t1 = QI(E(pk)->vr_wp_dmg == d2);
	}
	t0 = t0 && QF(t1);
	QBUILTIN(qb::sprintf, QSTR(72525, "poison doesn't (%g of 30)"), E(pk)->vr_wp_dmg);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// blast.classname = "vr_adflame";
	Ent (blast).set (&qfields::classname, game::Str (QSTR(70654, "vr_adflame")));
	// VR_Hit_BeginAs(-1, TRUE);
	qc::VR_Hit_BeginAs(-1.0f, G->TRUE_);
	// T_Damage(a, blast, p, 10);
	qc::T_Damage(a, blast, p, 10.0f);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// remove(blast);
	QBUILTIN(qb::remove, blast);
	// VR_Test_Check(pk.vr_wp_state == VR_WP_OFF && vr_wp_rips == vr_wpt_rips0 + 1 && vr_wp_rip_why == "fire" &&
	t0 = E(pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = QI(G->vr_wp_rips == (G->vr_wpt_rips0 + 1.0f));
	}
	t0 = t0 && QF(t1);
	t0 = t0 && QCPP_SEQ(G->vr_wp_rip_why, QSTR(55238, "fire"));
	// vr_wp_rip_sound == VR_WP_RIP_SOUND && a.vr_wp_worn == 0 && (pk.flags & FL_FORCEGRABBABLE),
	t1 = QI(QCPP_SEQ(G->vr_wp_rip_sound, G->VR_WP_RIP_SOUND_));
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(a)->vr_wp_worn == 0.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI((float)((int)E(pk)->flags & (int)G->FL_FORCEGRABBABLE_));
	}
	t0 = t0 && QF(t1);
	// sprintf("the flamethrower's fire takes it to the pool: torn off (%s, %g), takeable now", vr_wp_rip_why, pk.vr_wp_dmg));
	QBUILTIN(qb::sprintf, QSTR(72526, "the flamethrower's fire takes it to the pool: torn off (%s, ..."), G->vr_wp_rip_why, E(pk)->vr_wp_dmg);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(r0 > 0 && a.vr_ag_reserve == 0 && pk.ammo_shells >= r0 + s0, sprintf("its spare rounds went with it: reserve %g -> %g, the pack's shells %g",
	t0 = r0 > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(a)->vr_ag_reserve == 0.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(pk)->ammo_shells >= (r0 + s0));
	}
	t0 = t0 && QF(t1);
	// r0, a.vr_ag_reserve, pk.ammo_shells));
	QBUILTIN(qb::sprintf, QSTR(72527, "its spare rounds went with it: reserve %g -> %g, the pack's ..."), r0, E(a)->vr_ag_reserve, E(pk)->ammo_shells);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float rg = vr_wpt_g.vr_ag_reserve;
	rg = E(G->vr_wpt_g)->vr_ag_reserve;
	// VR_WPT_Shot(vr_wpt_g, p, 35);
	qc::VR_WPT_Shot(G->vr_wpt_g.ofs (), p, 35.0f);
	// VR_Test_Check(vr_wpt_g.vr_wp_pack.vr_wp_state == VR_WP_OFF && vr_wp_rip_why == "hit" && vr_wp_rip_sound == VR_WP_RIP_SOUND &&
	t0 = (E(E(G->vr_wpt_g)->vr_wp_pack)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && QCPP_SEQ(G->vr_wp_rip_why, QSTR(53771, "hit"));
	t1 = QI(QCPP_SEQ(G->vr_wp_rip_sound, G->VR_WP_RIP_SOUND_));
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// vr_wpt_g.vr_ag_reserve == 0 && vr_wpt_g.vr_wp_pack.ammo_nails >= rg, sprintf("a shot of 35 on it takes G's pack off (%s; its reserve %g in it: nails %g)",
		t1 = QI(E(G->vr_wpt_g)->vr_ag_reserve == 0.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(E(G->vr_wpt_g)->vr_wp_pack)->ammo_nails >= rg);
	}
	t0 = t0 && QF(t1);
	// vr_wp_rip_why, rg, vr_wpt_g.vr_wp_pack.ammo_nails));
	QBUILTIN(qb::sprintf, QSTR(72528, "a shot of 35 on it takes G's pack off (%s; its reserve %g in..."), G->vr_wp_rip_why, rg, E(E(G->vr_wpt_g)->vr_wp_pack)->ammo_nails);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity sm = vr_wpt_sm;
	sm = G->vr_wpt_sm.ofs ();
	// makevectors([0, sm.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(sm)->angles.y);
	// vector smid = limbpiece(sm, 0, 22);
	smid = QBUILTINV(qb::limbpiece, sm, 0.0f, 22.0f);
	// VR_Hit_SetZone(sm, 0, smid);
	qc::VR_Hit_SetZone(sm, 0.0f, smid);
	// VR_Hit_BeginAs(QVR_HITKIND_MELEE, TRUE);
	qc::VR_Hit_BeginAs(G->TRUE_, G->TRUE_);
	// T_Damage(sm, p, p, 35);
	qc::T_Damage(sm, p, p, 35.0f);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// VR_Test_Check(sm.vr_wp_pack.vr_wp_state == VR_WP_OFF && vr_wp_rip_why == "hit", sprintf("a melee blow of 35 on it takes M's pack off (%s)", vr_wp_rip_why));
	t0 = (E(E(sm)->vr_wp_pack)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && QCPP_SEQ(G->vr_wp_rip_why, QSTR(53771, "hit"));
	QBUILTIN(qb::sprintf, QSTR(72529, "a melee blow of 35 on it takes M's pack off (%s)"), G->vr_wp_rip_why);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// vr_wpt_b0 = limbpiece(vr_wpt_b, 0, 22);
	G->vr_wpt_b0 = QBUILTINV(qb::limbpiece, G->vr_wpt_b, 0.0f, 22.0f);
	// VR_WPT_KnockDown(vr_wpt_b, p, 60);
	qc::VR_WPT_KnockDown(G->vr_wpt_b.ofs (), p, 60.0f);
	// VR_WPT_KnockDown(vr_wpt_c, p, 60);
	qc::VR_WPT_KnockDown(G->vr_wpt_c.ofs (), p, 60.0f);
	// vr_wpt_frames = 0;
	G->vr_wpt_frames = 0.0f;
	// vr_wpt_state = 3;
	G->vr_wpt_state = 3.0f;
	// };
}

// vr_wornpack_test.qc:319
void VR_WPT_Down (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Down, 5);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float moved, t0;
	int b, c;
	// entity b = vr_wpt_b;
	b = G->vr_wpt_b.ofs ();
	// entity c = vr_wpt_c;
	c = G->vr_wpt_c.ofs ();
	// vr_wpt_frames = vr_wpt_frames + 1;
	G->vr_wpt_frames = G->vr_wpt_frames + 1.0f;
	// if(vr_wpt_frames == 1)
	if (G->vr_wpt_frames == 1.0f)
	{
		// VR_Test_Check(isragdoll(b) && ragdollbone(b, '0 0 0', QVR_WORNPACK) == 1,
		t0 = QBUILTINF(qb::isragdoll, b);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = QBUILTINF(qb::ragdollbone, b, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_WORNPACK_) == 1.0f;
		}
		t0 = t0 && t1;
		// sprintf("B a ragdoll (%g) with the pack's box on its chest (%g)", isragdoll(b), ragdollbone(b, '0 0 0', QVR_WORNPACK)));
		QBUILTIN(qb::isragdoll, b);
		t1 = F(OFS_RETURN);
		QBUILTIN(qb::ragdollbone, b, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_WORNPACK_);
		QBUILTIN(qb::sprintf, QSTR(72530, "B a ragdoll (%g) with the pack's box on its chest (%g)"), t1, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float moved = vlen(limbpiece(b, 0, 22) - vr_wpt_b0);
		QBUILTIN(qb::limbpiece, b, 0.0f, 22.0f);
		moved = qbi::vlen(QV(OFS_RETURN) - G->vr_wpt_b0);
		// VR_Test_Check(moved < 6, sprintf("the ragdoll's pack where the standing one's was (%.1f units)", moved));
		t0 = moved < 6.0f;
		QBUILTIN(qb::sprintf, QSTR(72531, "the ragdoll's pack where the standing one's was (%.1f units)"), moved);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// return;
		return;
	}
	// if(vr_wpt_frames < 36)
	if (G->vr_wpt_frames < 36.0f)
	{
		// return; // (half a second down)
		return;
	}
	// VR_Test_Check(b.vr_wp_pack.vr_wp_state == VR_WP_WORN && ragdollbone(b, '0 0 0', QVR_WORNPACK) == 1,
	t0 = E(E(b)->vr_wp_pack)->vr_wp_state == G->TRUE_;
	if (QI(t0))
	{
		t1 = QBUILTINF(qb::ragdollbone, b, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_WORNPACK_) == 1.0f;
	}
	// "kept through a mild knockdown");
	qc::VR_Test_Check(float(t0 && t1), QSTR(72532, "kept through a mild knockdown"));
	// VR_RagImpact_Hit(c, limbpiece(c, 0, 22), 4, 20, 4, 0, '0 0 -1');
	QBUILTIN(qb::limbpiece, c, 0.0f, 22.0f);
	qc::VR_RagImpact_Hit(c, QV(OFS_RETURN), 4.0f, 20.0f, 4.0f, 0.0f, glm::vec3(0.0f, 0.0f, -1.0f));
	// VR_Test_Check(c.vr_wp_pack.vr_wp_state == VR_WP_WORN, "kept through a mild landing (4 m/s)");
	qc::VR_Test_Check(float(E(E(c)->vr_wp_pack)->vr_wp_state == G->TRUE_), QSTR(72533, "kept through a mild landing (4 m/s)"));
	// VR_RagImpact_Hit(c, limbpiece(c, 0, 22), 12, 20, 12, 0, '0 0 -1');
	QBUILTIN(qb::limbpiece, c, 0.0f, 22.0f);
	qc::VR_RagImpact_Hit(c, QV(OFS_RETURN), 12.0f, 20.0f, 12.0f, 0.0f, glm::vec3(0.0f, 0.0f, -1.0f));
	// VR_Test_Check(c.vr_wp_pack.vr_wp_state == VR_WP_OFF && vr_wp_rip_why == "landing" && ragdollbone(c, '0 0 0', QVR_WORNPACK) == 0,
	t1 = QCPP_SEQ(G->vr_wp_rip_why, QSTR(72214, "landing"));
	t0 = ((E(E(c)->vr_wp_pack)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && t1) && QBUILTINF(qb::ragdollbone, c, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_WORNPACK_) == 0.0f;
	// sprintf("torn off by a hard landing (12 m/s: %s), its box off the ragdoll", vr_wp_rip_why));
	QBUILTIN(qb::sprintf, QSTR(72534, "torn off by a hard landing (12 m/s: %s), its box off the rag..."), G->vr_wp_rip_why);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// vr_wpt_loose0 = VR_WPT_Loose();
	G->vr_wpt_loose0 = qc::VR_WPT_Loose();
	// vr_wp_deathloots = 0;
	G->vr_wp_deathloots = 0.0f;
	// vr_wpt_d.health = 1;
	Ent (G->vr_wpt_d).set (&qfields::health, 1.0f);
	// vr_wpt_e.health = 1;
	Ent (G->vr_wpt_e).set (&qfields::health, 1.0f);
	// vr_wpt_s.health = 1;
	Ent (G->vr_wpt_s).set (&qfields::health, 1.0f);
	// vr_wpt_u.health = 1;
	Ent (G->vr_wpt_u).set (&qfields::health, 1.0f);
	// T_Damage(vr_wpt_d, p, p, 20);
	qc::T_Damage(G->vr_wpt_d.ofs (), p, p, 20.0f);
	// T_Damage(vr_wpt_e, p, p, 20);
	qc::T_Damage(G->vr_wpt_e.ofs (), p, p, 20.0f);
	// T_Damage(vr_wpt_s, p, p, 20);
	qc::T_Damage(G->vr_wpt_s.ofs (), p, p, 20.0f);
	// T_Damage(vr_wpt_u, p, p, 20);
	qc::T_Damage(G->vr_wpt_u.ofs (), p, p, 20.0f);
	// vr_wpt_until = time + 5;
	G->vr_wpt_until = G->time + 5.0f;
	// vr_wpt_state = 7;
	G->vr_wpt_state = 7.0f;
	// };
}

// vr_wornpack_test.qc:359
void VR_WPT_Deaths (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Deaths, 3);
	float t1 = F(87690); // (read before written on a path: the VM's slot)
	float loose, t0;
	int d, pk;
	// entity d = vr_wpt_d;
	d = G->vr_wpt_d.ofs ();
	// entity pk = d.vr_wp_pack;
	pk = E(d)->vr_wp_pack.ofs ();
	// float loose = VR_WPT_Loose();
	loose = qc::VR_WPT_Loose();
	// if((vr_wp_deathloots < 1 || loose < vr_wpt_loose0 + 1 || vr_wpt_s.solid != SOLID_NOT || vr_wpt_u.solid != SOLID_NOT) && time < vr_wpt_until)
	t0 = G->vr_wp_deathloots < 1.0f;
	if (!QI(t0))
	{
		t1 = loose < (G->vr_wpt_loose0 + 1.0f);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->vr_wpt_s)->solid != G->cVR_OffHand;
	}
	t0 = (t0 || t1) || E(G->vr_wpt_u)->solid != G->cVR_OffHand;
	t1 = G->time < G->vr_wpt_until;
	if (t0 && t1)
	{
		// return;
		return;
	}
	// VR_Test_Check(vr_wp_deathloots == 1 && loose == vr_wpt_loose0 + 1, sprintf("killed: the wearer drops no other backpack, sword's and fists' none, the control one
	t0 = G->vr_wp_deathloots == 1.0f;
	if (QI(t0))
	{
		t1 = loose == (G->vr_wpt_loose0 + 1.0f);
	}
	t0 = t0 && t1;
	// vr_wpt_loose0, loose));
	QBUILTIN(qb::sprintf, QSTR(72535, "killed: the wearer drops no other backpack, sword's and fist..."), G->vr_wpt_loose0, loose);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(pk.vr_wp_state == VR_WP_DEAD && (pk.flags & FL_FORCEGRABBABLE) && pk.handtouch == VR_Carry_Handtouch &&
	t0 = E(pk)->vr_wp_state == G->VR_ATT_DAGGER_;
	if (QI(t0))
	{
		t1 = (float)((int)E(pk)->flags & (int)G->FL_FORCEGRABBABLE_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(pk)->handtouch == G->VR_Carry_Handtouch;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// pk.ammo_shells > 0, sprintf("its pack still on, takeable now, its loot in it (shells %g)", pk.ammo_shells));
		t1 = E(pk)->ammo_shells > 0.0f;
	}
	t0 = t0 && t1;
	QBUILTIN(qb::sprintf, QSTR(72536, "its pack still on, takeable now, its loot in it (shells %g)"), E(pk)->ammo_shells);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Carry_Start(p, cVR_OffHand, pk);
	qc::VR_Carry_Start(p, G->cVR_OffHand, pk);
	// VR_Test_Check(pk.vr_wp_state == VR_WP_OFF && vr_wp_rip_why == "taken" && d.vr_wp_worn == 0 && p.offhand_held == pk,
	t1 = QCPP_SEQ(G->vr_wp_rip_why, QSTR(57365, "taken"));
	t0 = (E(pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && t1;
	if (QI(t0))
	{
		t1 = E(d)->vr_wp_worn == 0.0f;
	}
	t0 = (t0 && t1) && E(p)->offhand_held.ofs () == pk;
	// sprintf("taken: off its back into the hand (%s)", vr_wp_rip_why));
	QBUILTIN(qb::sprintf, QSTR(72537, "taken: off its back into the hand (%s)"), G->vr_wp_rip_why);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// vr_wpt_f.health = 1;
	Ent (G->vr_wpt_f).set (&qfields::health, 1.0f);
	// T_Damage(vr_wpt_f, p, p, 200);
	qc::T_Damage(G->vr_wpt_f.ofs (), p, p, 200.0f);
	// localcmd("-graboff\n");
	QBUILTIN(qb::localcmd, QSTR(59096, "-graboff\n"));
	// vr_wpt_frames = 0;
	G->vr_wpt_frames = 0.0f;
	// vr_wpt_state = 8;
	G->vr_wpt_state = 8.0f;
	// };
}

// vr_wornpack_test.qc:384
void VR_WPT_Gibbed (int)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Gibbed, 4);
	float t1 = F(87690); // (read before written on a path: the VM's slot)
	int ternary, t0;
	// VR_Test_Check(vr_wpt_f.vr_wp_pack.vr_wp_state == VR_WP_OFF && vr_wpt_f.vr_wp_worn == 0,
	t0 = QI(E(E(G->vr_wpt_f)->vr_wp_pack)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (t0)
	{
		t1 = E(G->vr_wpt_f)->vr_wp_worn == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	// sprintf("gibbed: its pack comes off (%s)", vr_wpt_f.vr_wp_pack.vr_wp_state == VR_WP_OFF ? vr_wp_rip_why : "on"));
	if (E(E(G->vr_wpt_f)->vr_wp_pack)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		ternary = G->vr_wp_rip_why.id ();
	}
	else
	{
		ternary = QSTR(58909, "on");
	}
	QBUILTIN(qb::sprintf, QSTR(72538, "gibbed: its pack comes off (%s)"), ternary);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_WPT_End();
	qc::VR_WPT_End();
	// };
}

// vr_wornpack_test.qc:392
void VR_WPT_HandsOnPack (int, int g_, float two)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_HandsOnPack, 3);
	glm::vec3 side, ternary;
	// makevectors([0, g.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
	// vr_wpt_hand = limbpiece(g, 0, 22) - v_forward * 3; // (by its outer face: the fist closing on the pack from behind)
	QBUILTIN(qb::limbpiece, g_, 0.0f, 22.0f);
	G->vr_wpt_hand = QV(OFS_RETURN) - (G->v_forward * 3.0f);
	// vector side = two ? v_right * 2 : '0 0 0';
	if (two != 0.0f)
	{
		ternary = G->v_right * 2.0f;
	}
	else
	{
		ternary = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	side = ternary;
	// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", vr_wpt_hand_x + side_x, vr_wpt_hand_y + side_y, vr_wpt_hand_z));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(55019, "vr_mock_hand_to main %g %g %g\n"), G->vr_wpt_hand.x + side.x, G->vr_wpt_hand.y + side.y, G->vr_wpt_hand.z));
	// if(two)
	if (two != 0.0f)
	{
		// localcmd(sprintf("vr_mock_hand_to off %g %g %g\n", vr_wpt_hand_x - side_x, vr_wpt_hand_y - side_y, vr_wpt_hand_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60099, "vr_mock_hand_to off %g %g %g\n"), G->vr_wpt_hand.x - side.x, G->vr_wpt_hand.y - side.y, G->vr_wpt_hand.z));
	}
	// };
}

// vr_wornpack_test.qc:405
void VR_WPT_HandsBack (float step, float two)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_HandsBack, 4);
	glm::vec3 side, ternary;
	// vr_wpt_hand = vr_wpt_hand + vr_wpt_pull * step;
	G->vr_wpt_hand = G->vr_wpt_hand + (G->vr_wpt_pull * step);
	// makevectors([0, vectoyaw(vr_wpt_pull), 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * QBUILTINF(qb::vectoyaw, G->vr_wpt_pull));
	// vector side = two ? v_right * 2 : '0 0 0';
	if (two != 0.0f)
	{
		ternary = G->v_right * 2.0f;
	}
	else
	{
		ternary = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	side = ternary;
	// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", vr_wpt_hand_x + side_x, vr_wpt_hand_y + side_y, vr_wpt_hand_z));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(55019, "vr_mock_hand_to main %g %g %g\n"), G->vr_wpt_hand.x + side.x, G->vr_wpt_hand.y + side.y, G->vr_wpt_hand.z));
	// if(two)
	if (two != 0.0f)
	{
		// localcmd(sprintf("vr_mock_hand_to off %g %g %g\n", vr_wpt_hand_x - side_x, vr_wpt_hand_y - side_y, vr_wpt_hand_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60099, "vr_mock_hand_to off %g %g %g\n"), G->vr_wpt_hand.x - side.x, G->vr_wpt_hand.y - side.y, G->vr_wpt_hand.z));
	}
	// };
}

// vr_wornpack_test.qc:427
void VR_WPL_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPL_End, 2);
	// localcmd("-grabmain\n");
	I(OFS_PARM0) = QSTR(59186, "-grabmain\n");
	QCPP_BUILTIN(703694, 1, 39); // localcmd
	// VR_WPT_End();
	QCPP_CALL(703695, 0, qct::VR_WPT_End);
	// };
}

// vr_wornpack_test.qc:433
void VR_WPL_Begin (int)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPL_Begin, 2);
	// VR_Test_Begin("wornpull");
	qc::VR_Test_Begin(QSTR(72539, "wornpull"));
	// vr_wpt_old_chance = cvar_hget(cvarh_vr_worn_backpack_hit_roll);
	G->vr_wpt_old_chance = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_roll);
	// vr_wpt_old_pool = cvar_hget(cvarh_vr_worn_backpack_pool);
	G->vr_wpt_old_pool = qbi::cvar_hget(G->cvarh_vr_worn_backpack_pool);
	// vr_wpt_old_roll = vr_wpt_old_chance;
	G->vr_wpt_old_roll = G->vr_wpt_old_chance;
	// vr_wpt_old_ref = cvar_hget(cvarh_vr_worn_backpack_hit_ref);
	G->vr_wpt_old_ref = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_ref);
	// vr_wpt_old_debug = cvar_hget(cvarh_vr_worn_backpack_debug);
	G->vr_wpt_old_debug = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug);
	// cvar_set("vr_worn_backpack_debug", ftos(max(1, vr_wpt_old_debug)));
	QBUILTIN(qb::ftos, qbi::max_(1.0f, G->vr_wpt_old_debug));
	QBUILTIN(qb::cvar_set, QSTR(53397, "vr_worn_backpack_debug"), F(OFS_RETURN));
	// cvar_set("vr_worn_backpack_pool", "30");
	QBUILTIN(qb::cvar_set, QSTR(53417, "vr_worn_backpack_pool"), QSTR(60446, "30"));
	// cvar_set("vr_worn_backpack_hit_roll", "0");
	QBUILTIN(qb::cvar_set, QSTR(53407, "vr_worn_backpack_hit_roll"), QSTR(53525, "0"));
	// cvar_set("vr_mock_hand_to_absolute", "1");
	QBUILTIN(qb::cvar_set, QSTR(72504, "vr_mock_hand_to_absolute"), QSTR(54853, "1"));
	// vr_wpt_rips0 = vr_wp_rips;
	G->vr_wpt_rips0 = G->vr_wp_rips;
	// vr_wpt_frames = 0;
	G->vr_wpt_frames = 0.0f;
	// vr_wpt_state = 20;
	G->vr_wpt_state = 20.0f;
	// };
}

// vr_wornpack_test.qc:452
void VR_WPL_Track (int g_, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPL_Track, 4);
	float d, ternary;
	// float d = ragdollbone(g, '9 0 0', QVR_WORNPACK);
	d = QBUILTINF(qb::ragdollbone, g_, glm::vec3(9.0f, 0.0f, 0.0f), G->QVR_WORNPACK_);
	// vr_wpt_gapmax = max(vr_wpt_gapmax, d < 0 ? 99 : fabs(d - vr_wpt_d0));
	if (d < 0.0f)
	{
		ternary = 99.0f;
	}
	else
	{
		ternary = qbi::fabs(d - G->vr_wpt_d0);
	}
	G->vr_wpt_gapmax = qbi::max_(G->vr_wpt_gapmax, ternary);
	// if(p.mainhand_held == g && ragdollbone(g, [2, 1, cVR_MainHand], QVR_WORNPACK) < 0)
	if (E(p)->mainhand_held.ofs () == g_ && QBUILTINF(qb::ragdollbone, g_, glm::vec3(2.0f, 1.0f, 1.0f), G->QVR_WORNPACK_) < 0.0f)
	{
		// vr_wpt_off = vr_wpt_off + 1;
		G->vr_wpt_off = G->vr_wpt_off + 1.0f;
	}
	// };
}

// vr_wornpack_test.qc:463
void VR_WPL_Standing (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPL_Standing, 5);
	float t1 = F(77514); // (read before written on a path: the VM's slot)
	float stiff, s0, s, f, swing, t0;
	int g_, pk;
	glm::vec3 went, flew;
	// vr_wpt_frames = vr_wpt_frames + 1;
	G->vr_wpt_frames = G->vr_wpt_frames + 1.0f;
	// entity g = vr_wpt_g;
	g_ = G->vr_wpt_g.ofs ();
	// entity pk = g.vr_wp_pack;
	pk = E(g_)->vr_wp_pack.ofs ();
	// float stiff = cvar_hget(cvarh_vr_worn_backpack_lift_stiffness);
	stiff = qbi::cvar_hget(G->cvarh_vr_worn_backpack_lift_stiffness);
	// if(vr_wpt_state == 20)
	if (G->vr_wpt_state == 20.0f)
	{
		// if(vr_wpt_frames == 1)
		if (G->vr_wpt_frames == 1.0f)
		{
			// g = VR_WPT_Spawn(p, WID_SHOTGUN, 0, 44, TRUE);
			g_ = qc::VR_WPT_Spawn(p, 4.0f, 0.0f, 44.0f, G->TRUE_);
			// g.netname = "G";
			Ent (g_).set (&qfields::netname, game::Str (QSTR(72510, "G")));
			// g.enemy = world;
			Ent (g_).set (&qfields::enemy, G->world);
			// vr_wpt_g = g;
			G->vr_wpt_g = Ent (g_);
			// return;
			return;
		}
		// VR_WPT_HandsOnPack(p, g, FALSE);
		qc::VR_WPT_HandsOnPack(p, g_, G->cVR_OffHand);
		// if(vr_wpt_frames < 4)
		if (G->vr_wpt_frames < 4.0f)
		{
			// return;
			return;
		}
		// if(vr_wpt_frames == 4)
		if (G->vr_wpt_frames == 4.0f)
		{
			// localcmd("+grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
			// return;
			return;
		}
		// float s0 = ragdollbone(g, [5, 1, cVR_MainHand], QVR_WORNPACK);
		s0 = QBUILTINF(qb::ragdollbone, g_, glm::vec3(5.0f, 1.0f, 1.0f), G->QVR_WORNPACK_);
		// if(s0 < 0 && vr_wpt_frames < 30)
		t1 = G->vr_wpt_frames < 30.0f;
		if ((s0 < 0.0f) && t1)
		{
			// return;
			return;
		}
		// VR_Test_Check(s0 >= 0 && pk.vr_wp_state == VR_WP_WORN && !isragdoll(g), sprintf("G's pack held by the hand while it stands (stretch %.1f units)", s0));
		t0 = s0 >= 0.0f;
		if (QI(t0))
		{
			t1 = E(pk)->vr_wp_state == G->TRUE_;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !QBUILTINF(qb::isragdoll, g_);
		}
		t0 = t0 && t1;
		QBUILTIN(qb::sprintf, QSTR(72546, "G's pack held by the hand while it stands (stretch %.1f unit..."), s0);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(s0 < 0)
		if (s0 < 0.0f)
		{
			// VR_WPL_End();
			qc::VR_WPL_End();
			// return;
			return;
		}
		// vr_wpt_pull = p.origin - g.origin;
		G->vr_wpt_pull = E(p)->origin - E(g_)->origin;
		// vr_wpt_pull_z = 0;
		G->vr_wpt_pull.z = 0.0f;
		// vr_wpt_pull = normalize(vr_wpt_pull);
		G->vr_wpt_pull = qbi::normalize(G->vr_wpt_pull);
		// vr_wpt_one = 0;
		G->vr_wpt_one = 0.0f;
		// vr_wpt_lifts0 = vr_wp_lifts;
		G->vr_wpt_lifts0 = G->vr_wp_lifts;
		// vr_wpt_frames = 0;
		G->vr_wpt_frames = 0.0f;
		// vr_wpt_state = 21;
		G->vr_wpt_state = 21.0f;
		// return;
		return;
	}
	// float s = ragdollbone(g, [5, 1, cVR_MainHand], QVR_WORNPACK);
	s = QBUILTINF(qb::ragdollbone, g_, glm::vec3(5.0f, 1.0f, 1.0f), G->QVR_WORNPACK_);
	// if(vr_wpt_state == 21)
	if (G->vr_wpt_state == 21.0f)
	{
		// if(vr_wpt_frames <= 18)
		if (G->vr_wpt_frames <= 18.0f)
		{
			// VR_WPT_HandsBack(4 / 18, FALSE); // (4 units back, then held there)
			qc::VR_WPT_HandsBack(0.222222224f, G->cVR_OffHand);
		}
		// vr_wpt_one = max(vr_wpt_one, s * stiff);
		G->vr_wpt_one = qbi::max_(G->vr_wpt_one, s * stiff);
		// if(vr_wpt_frames < 72)
		if (G->vr_wpt_frames < 72.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(!isragdoll(g) && pk.vr_wp_state == VR_WP_WORN && vr_wp_lifts == vr_wpt_lifts0 && vr_wp_rips == vr_wpt_rips0 && s >= 0,
		t0 = !QBUILTINF(qb::isragdoll, g_);
		if (QI(t0))
		{
			t1 = E(pk)->vr_wp_state == G->TRUE_;
		}
		t0 = t0 && t1;
		t0 = t0 && (G->vr_wp_lifts == G->vr_wpt_lifts0);
		t0 = t0 && (G->vr_wp_rips == G->vr_wpt_rips0);
		t0 = t0 && (s >= 0.0f);
		// cvar_hget(cvarh_vr_worn_backpack_lift_force)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_worn_backpack_lift_force);
		QBUILTIN(qb::sprintf, QSTR(72548, "a gentle pull (4 units back, at most %.0f N of %g) neither l..."), G->vr_wpt_one, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_wpt_frames = 0;
		G->vr_wpt_frames = 0.0f;
		// vr_wpt_state = 22;
		G->vr_wpt_state = 22.0f;
		// return;
		return;
	}
	// if(vr_wpt_state == 22)
	if (G->vr_wpt_state == 22.0f)
	{
		// if(vr_wp_lifts == vr_wpt_lifts0 && vr_wpt_frames < 108)
		if ((G->vr_wp_lifts == G->vr_wpt_lifts0) && (G->vr_wpt_frames < 108.0f))
		{
			// VR_WPT_HandsBack(1.5 * VRMetersToUnits() / 72, FALSE); // (1.5 m/s)
			t0 = 1.5f * qc::VRMetersToUnits();
			qc::VR_WPT_HandsBack(t0 / 72.0f, G->cVR_OffHand);
			// return;
			return;
		}
		// VR_Test_Check(vr_wp_lifts == vr_wpt_lifts0 + 1 && isragdoll(g) && g.vr_knockdown && g.health > 0,
		t0 = G->vr_wp_lifts == (G->vr_wpt_lifts0 + 1.0f);
		if (QI(t0))
		{
			QBUILTIN(qb::isragdoll, g_);
		}
		t1 = E(g_)->vr_knockdown;
		t0 = ((t0 && F(OFS_RETURN)) && t1) && E(g_)->health > 0.0f;
		// sprintf("a strong pull (1.5 m/s) lifts it after %.2f s at %.0f N (a ragdoll %g, knocked down %g)", vr_wpt_frames / 72,
		t1 = G->vr_wpt_frames / 72.0f;
		// vr_wp_lift_pull, isragdoll(g), g.vr_knockdown));
		QBUILTIN(qb::isragdoll, g_);
		QBUILTIN(qb::sprintf, QSTR(72549, "a strong pull (1.5 m/s) lifts it after %.2f s at %.0f N (a r..."), t1, G->vr_wp_lift_pull, F(OFS_RETURN), E(g_)->vr_knockdown);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float f = ragdollbone(g, [2, 1, cVR_MainHand], QVR_WORNPACK);
		f = QBUILTINF(qb::ragdollbone, g_, glm::vec3(2.0f, 1.0f, 1.0f), G->QVR_WORNPACK_);
		// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN && ragdollbone(g, '0 0 0', QVR_WORNPACK) == 1 && p.mainhand_held == g && f >= 0 &&
		t0 = E(pk)->vr_wp_state == G->TRUE_;
		if (QI(t0))
		{
			t1 = QBUILTINF(qb::ragdollbone, g_, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_WORNPACK_) == 1.0f;
		}
		t0 = (t0 && t1) && E(p)->mainhand_held.ofs () == g_;
		t0 = t0 && (f >= 0.0f);
		// vr_wp_rips == vr_wpt_rips0, sprintf("lifted: the pack still on its ragdoll's chest, the hand holding it by the pack (%.0f N; holds %s)", f,
		t0 = t0 && (G->vr_wp_rips == G->vr_wpt_rips0);
		// p.mainhand_held.classname));
		t1 = E(p)->mainhand_held.bits ();
		QBUILTIN(qb::sprintf, QSTR(72550, "lifted: the pack still on its ragdoll's chest, the hand hold..."), f, E(QI(t1))->classname.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(!isragdoll(g) || p.mainhand_held != g)
		t0 = !QBUILTINF(qb::isragdoll, g_);
		if (!QI(t0))
		{
			t1 = E(p)->mainhand_held.ofs () != g_;
		}
		if (t0 || t1)
		{
			// VR_WPL_End();
			qc::VR_WPL_End();
			// return;
			return;
		}
		// vr_wpt_d0 = ragdollbone(g, '9 0 0', QVR_WORNPACK);
		G->vr_wpt_d0 = QBUILTINF(qb::ragdollbone, g_, glm::vec3(9.0f, 0.0f, 0.0f), G->QVR_WORNPACK_);
		// vr_wpt_gapmax = 0;
		G->vr_wpt_gapmax = 0.0f;
		// vr_wpt_off = 0;
		G->vr_wpt_off = 0.0f;
		// vr_wpt_b0 = limbpiece(g, 0, 22);
		G->vr_wpt_b0 = QBUILTINV(qb::limbpiece, g_, 0.0f, 22.0f);
		// vr_wpt_frames = 0;
		G->vr_wpt_frames = 0.0f;
		// vr_wpt_state = 23;
		G->vr_wpt_state = 23.0f;
		// return;
		return;
	}
	// makevectors([0, vectoyaw(vr_wpt_pull), 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * QBUILTINF(qb::vectoyaw, G->vr_wpt_pull));
	// VR_WPL_Track(g, p);
	qc::VR_WPL_Track(g_, p);
	// if(vr_wpt_state == 23)
	if (G->vr_wpt_state == 23.0f)
	{
		// if(vr_wpt_frames <= 72)
		if (G->vr_wpt_frames <= 72.0f)
		{
			// vr_wpt_hand = vr_wpt_hand + v_right * (30 / 72) + '0 0 1' * (24 / 72); // (30 units aside and 24 up in a second: a death knight's feet off the floor)
			G->vr_wpt_hand = (G->vr_wpt_hand + (G->v_right * 0.416666657f)) + glm::vec3(0.0f, 0.0f, 0.333333343f);
			// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", vr_wpt_hand_x, vr_wpt_hand_y, vr_wpt_hand_z));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(55019, "vr_mock_hand_to main %g %g %g\n"), G->vr_wpt_hand.x, G->vr_wpt_hand.y, G->vr_wpt_hand.z));
			// return;
			return;
		}
		// vector went = limbpiece(g, 0, 22) - vr_wpt_b0;
		QBUILTIN(qb::limbpiece, g_, 0.0f, 22.0f);
		went = QV(OFS_RETURN) - G->vr_wpt_b0;
		// VR_Test_Check(went * v_right >= 15 && p.mainhand_held == g && vr_wpt_off == 0, sprintf("carried: it went %.1f of the hand's 30 units aside, %.1f of 24 up, held 
		t0 = qdot(went, G->v_right) >= 15.0f && E(p)->mainhand_held.ofs () == g_;
		t0 = t0 && (G->vr_wpt_off == 0.0f);
		// went * v_right, went_z, vr_wpt_off));
		QBUILTIN(qb::sprintf, QSTR(72555, "carried: it went %.1f of the hand's 30 units aside, %.1f of ..."), qdot(went, G->v_right), went.z, G->vr_wpt_off);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_wpt_b0 = limbpiece(g, 0, 22);
		G->vr_wpt_b0 = QBUILTINV(qb::limbpiece, g_, 0.0f, 22.0f);
		// vr_wpt_frames = 0;
		G->vr_wpt_frames = 0.0f;
		// vr_wpt_state = 24;
		G->vr_wpt_state = 24.0f;
		// return;
		return;
	}
	// if(vr_wpt_frames <= 10)
	if (G->vr_wpt_frames <= 10.0f)
	{
		// vr_wpt_hand = vr_wpt_hand - vr_wpt_pull * (4 * VRMetersToUnits() / 72) + '0 0 0.5';
		t0 = 4.0f * qc::VRMetersToUnits();
		G->vr_wpt_hand = (G->vr_wpt_hand - (G->vr_wpt_pull * (t0 / 72.0f))) + glm::vec3(0.0f, 0.0f, 0.5f);
		// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", vr_wpt_hand_x, vr_wpt_hand_y, vr_wpt_hand_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(55019, "vr_mock_hand_to main %g %g %g\n"), G->vr_wpt_hand.x, G->vr_wpt_hand.y, G->vr_wpt_hand.z));
		// if(vr_wpt_frames == 10)
		if (G->vr_wpt_frames == 10.0f)
		{
			// localcmd("-grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		}
		// return;
		return;
	}
	// if(vr_wpt_frames < 46)
	if (G->vr_wpt_frames < 46.0f)
	{
		// return;
		return;
	}
	// vector flew = limbpiece(g, 0, 22) - vr_wpt_b0;
	QBUILTIN(qb::limbpiece, g_, 0.0f, 22.0f);
	flew = QV(OFS_RETURN) - G->vr_wpt_b0;
	// float swing = 10 * 4 * VRMetersToUnits() / 72;
	t0 = 40.0f * qc::VRMetersToUnits();
	swing = t0 / 72.0f;
	// VR_Test_Check(flew * (vr_wpt_pull * -1) >= swing * 0.5 && p.mainhand_held != g, sprintf("thrown: it went %.1f units the way of the throw (the hand's swing %.1f)
	t1 = swing * 0.5f;
	t0 = qdot(flew, G->vr_wpt_pull * -1.0f) >= t1 && E(p)->mainhand_held.ofs () != g_;
	// flew * (vr_wpt_pull * -1), swing, p.mainhand_held.classname));
	t1 = qdot(flew, G->vr_wpt_pull * -1.0f);
	QBUILTIN(qb::sprintf, QSTR(72556, "thrown: it went %.1f units the way of the throw (the hand's ..."), t1, swing, E(E(p)->mainhand_held)->classname.bits ());
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_wpt_gapmax <= 3 && pk.vr_wp_state == VR_WP_WORN && vr_wp_rips == vr_wpt_rips0,
	t0 = G->vr_wpt_gapmax <= 3.0f && E(pk)->vr_wp_state == G->TRUE_;
	t0 = t0 && (G->vr_wp_rips == G->vr_wpt_rips0);
	// vr_wpt_d0, vr_wp_rips - vr_wpt_rips0));
	QBUILTIN(qb::sprintf, QSTR(72557, "the pack on its chest throughout: at most %.2f units off its..."), G->vr_wpt_gapmax, G->vr_wpt_d0, G->vr_wp_rips - G->vr_wpt_rips0);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// vr_wpt_frames = 0;
	G->vr_wpt_frames = 0.0f;
	// vr_wpt_state = 25;
	G->vr_wpt_state = 25.0f;
	// };
}

// vr_wornpack_test.qc:602
void VR_WPL_Down (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPL_Down, 5);
	float t1 = F(77514); // (read before written on a path: the VM's slot)
	float gap, f, t0;
	int b, pk;
	glm::vec3 out, at, away, v0;
	// vr_wpt_frames = vr_wpt_frames + 1;
	G->vr_wpt_frames = G->vr_wpt_frames + 1.0f;
	// entity b = vr_wpt_b;
	b = G->vr_wpt_b.ofs ();
	// entity pk = b.vr_wp_pack;
	pk = E(b)->vr_wp_pack.ofs ();
	// if(vr_wpt_state == 25)
	if (G->vr_wpt_state == 25.0f)
	{
		// if(vr_wpt_frames == 1)
		if (G->vr_wpt_frames == 1.0f)
		{
			// b = VR_WPT_Spawn(p, WID_SHOTGUN, 60, 90, FALSE); // (not where G was thrown)
			b = qc::VR_WPT_Spawn(p, 4.0f, 60.0f, 90.0f, G->cVR_OffHand);
			// b.netname = "B";
			Ent (b).set (&qfields::netname, game::Str (QSTR(72507, "B")));
			// vr_wpt_b = b;
			G->vr_wpt_b = Ent (b);
			// return;
			return;
		}
		// if(vr_wpt_frames == 2)
		if (G->vr_wpt_frames == 2.0f)
		{
			// VR_WPT_KnockDown(b, p, 40);
			qc::VR_WPT_KnockDown(b, p, 40.0f);
			// return;
			return;
		}
		// if(vr_wpt_frames == 38)
		if (G->vr_wpt_frames == 38.0f)
		{
			// vr_wpt_hand = limbpiece(b, 0, 22);
			G->vr_wpt_hand = QBUILTINV(qb::limbpiece, b, 0.0f, 22.0f);
			// vector out = p.origin - vr_wpt_hand;
			out = E(p)->origin - G->vr_wpt_hand;
			// out_z = 0;
			out.z = 0.0f;
			// vector at = vr_wpt_hand + normalize(out) * 20;
			v0 = qbi::normalize(out) * 20.0f;
			at = G->vr_wpt_hand + v0;
			// traceline(b.origin, b.origin - '0 0 256', TRUE, b);
			QBUILTIN(qb::traceline, E(b)->origin, E(b)->origin - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, b);
			// at_z = trace_endpos_z + 25; // (on its floor, as vr_wornpack_test 1's)
			at.z = G->trace_endpos.z + 25.0f;
			// setorigin(p, at);
			QBUILTIN(qb::setorigin, p, at);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// vr_wpt_until = 0;
			G->vr_wpt_until = 0.0f;
		}
		// if(vr_wpt_frames < 38)
		if (G->vr_wpt_frames < 38.0f)
		{
			// return;
			return;
		}
		// float gap = ragdollbone(b, p.handpos, QVR_WORNPACK_AT);
		gap = QBUILTINF(qb::ragdollbone, b, E(p)->handpos, G->QVR_WORNPACK_AT_);
		// if(!vr_wpt_until)
		if (!QI(G->vr_wpt_until))
		{
			// vr_wpt_hand = limbpiece(b, 0, 22);
			G->vr_wpt_hand = QBUILTINV(qb::limbpiece, b, 0.0f, 22.0f);
			// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", vr_wpt_hand_x, vr_wpt_hand_y, vr_wpt_hand_z));
			QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(55019, "vr_mock_hand_to main %g %g %g\n"), G->vr_wpt_hand.x, G->vr_wpt_hand.y, G->vr_wpt_hand.z));
			// if(gap < 0 || gap > 2)
			if ((gap < 0.0f) || (gap > 2.0f))
			{
				// if(vr_wpt_frames < 128)
				if (G->vr_wpt_frames < 128.0f)
				{
					// return;
					return;
				}
				// VR_Test_Check(FALSE, sprintf("the hand gets onto B's pack (%.1f units off; B a ragdoll %g)", gap, isragdoll(b)));
				QBUILTIN(qb::isragdoll, b);
				QBUILTIN(qb::sprintf, QSTR(72558, "the hand gets onto B's pack (%.1f units off; B a ragdoll %g)"), gap, F(OFS_RETURN));
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_WPL_End();
				qc::VR_WPL_End();
				// return;
				return;
			}
			// localcmd("+grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
			// vr_wpt_until = vr_wpt_frames;
			G->vr_wpt_until = G->vr_wpt_frames;
			// return;
			return;
		}
		// if(vr_wpt_frames < vr_wpt_until + 6)
		if (G->vr_wpt_frames < (G->vr_wpt_until + 6.0f))
		{
			// return;
			return;
		}
		// float f = ragdollbone(b, [2, 1, cVR_MainHand], QVR_WORNPACK);
		f = QBUILTINF(qb::ragdollbone, b, glm::vec3(2.0f, 1.0f, 1.0f), G->QVR_WORNPACK_);
		// VR_Test_Check(p.mainhand_held == b && f >= 0 && b.health > 0, sprintf("the hand holds knocked-down B by its pack (pull %.0f N)", f));
		t1 = f >= 0.0f;
		t0 = (E(p)->mainhand_held.ofs () == b) && t1;
		if (QI(t0))
		{
			t1 = E(b)->health > 0.0f;
		}
		t0 = t0 && t1;
		QBUILTIN(qb::sprintf, QSTR(72559, "the hand holds knocked-down B by its pack (pull %.0f N)"), f);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(f < 0)
		if (f < 0.0f)
		{
			// VR_WPL_End();
			qc::VR_WPL_End();
			// return;
			return;
		}
		// vr_wpt_lifts0 = vr_wp_lifts;
		G->vr_wpt_lifts0 = G->vr_wp_lifts;
		// pk.vr_wp_peak = 0;
		Ent (pk).set (&qfields::vr_wp_peak, 0.0f);
		// vr_wpt_frames = 0;
		G->vr_wpt_frames = 0.0f;
		// vr_wpt_state = 26;
		G->vr_wpt_state = 26.0f;
		// return;
		return;
	}
	// vector away = p.origin - b.origin;
	away = E(p)->origin - E(b)->origin;
	// away_z = 0;
	away.z = 0.0f;
	// away = normalize(away);
	away = qbi::normalize(away);
	// if(vr_wpt_state == 26)
	if (G->vr_wpt_state == 26.0f)
	{
		// vr_wpt_hand = vr_wpt_hand + away * 0.6; // (about 43 units/s: a slow drag)
		G->vr_wpt_hand = G->vr_wpt_hand + (away * 0.600000024f);
		// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", vr_wpt_hand_x, vr_wpt_hand_y, vr_wpt_hand_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(55019, "vr_mock_hand_to main %g %g %g\n"), G->vr_wpt_hand.x, G->vr_wpt_hand.y, G->vr_wpt_hand.z));
		// if(vr_wpt_frames < 48)
		if (G->vr_wpt_frames < 48.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN && p.mainhand_held == b && 1 &&
		t0 = E(pk)->vr_wp_state == G->TRUE_;
		if (QI(t0))
		{
			t1 = E(p)->mainhand_held.ofs () == b;
		}
		t0 = (t0 && t1) && 1.0f;
		// vr_wp_rips == vr_wpt_rips0, sprintf("B dragged slowly by the pack: kept (lifted %g; hardest pull %.0f N of %g)", vr_wp_lifts - vr_wpt_lifts0,
		t0 = t0 && (G->vr_wp_rips == G->vr_wpt_rips0);
		t1 = G->vr_wp_lifts - G->vr_wpt_lifts0;
		// pk.vr_wp_peak, cvar_hget(cvarh_vr_worn_backpack_lift_force)));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_worn_backpack_lift_force);
		QBUILTIN(qb::sprintf, QSTR(72560, "B dragged slowly by the pack: kept (lifted %g; hardest pull ..."), t1, E(pk)->vr_wp_peak, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_wpt_hand = vr_wpt_hand + away * 30 + '0 0 20';
		G->vr_wpt_hand = (G->vr_wpt_hand + (away * 30.0f)) + glm::vec3(0.0f, 0.0f, 20.0f);
		// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", vr_wpt_hand_x, vr_wpt_hand_y, vr_wpt_hand_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(55019, "vr_mock_hand_to main %g %g %g\n"), G->vr_wpt_hand.x, G->vr_wpt_hand.y, G->vr_wpt_hand.z));
		// vr_wpt_frames = 0;
		G->vr_wpt_frames = 0.0f;
		// vr_wpt_state = 27;
		G->vr_wpt_state = 27.0f;
		// return;
		return;
	}
	// if(vr_wp_lifts == vr_wpt_lifts0 && vr_wpt_frames < 36)
	t1 = G->vr_wpt_frames < 36.0f;
	if ((G->vr_wp_lifts == G->vr_wpt_lifts0) && t1)
	{
		// return;
		return;
	}
	// VR_Test_Check(vr_wp_lifts == vr_wpt_lifts0 + 1 && pk.vr_wp_state == VR_WP_WORN && ragdollbone(b, '0 0 0', QVR_WORNPACK) == 1 &&
	t0 = G->vr_wp_lifts == (G->vr_wpt_lifts0 + 1.0f);
	if (QI(t0))
	{
		t1 = E(pk)->vr_wp_state == G->TRUE_;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = QBUILTINF(qb::ragdollbone, b, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_WORNPACK_) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// p.mainhand_held == b && vr_wp_rips == vr_wpt_rips0, sprintf("B yanked: lifted by its pack at %.0f N (hardest %.0f), never torn (%g rips), still held",
		t1 = E(p)->mainhand_held.ofs () == b;
	}
	t0 = t0 && t1;
	t0 = t0 && (G->vr_wp_rips == G->vr_wpt_rips0);
	// vr_wp_lift_pull, pk.vr_wp_peak, vr_wp_rips - vr_wpt_rips0));
	QBUILTIN(qb::sprintf, QSTR(72561, "B yanked: lifted by its pack at %.0f N (hardest %.0f), never..."), G->vr_wp_lift_pull, E(pk)->vr_wp_peak, G->vr_wp_rips - G->vr_wpt_rips0);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// localcmd("-grabmain\n");
	QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
	// vr_wpt_frames = 0;
	G->vr_wpt_frames = 0.0f;
	// vr_wpt_state = 28;
	G->vr_wpt_state = 28.0f;
	// };
}

// vr_wornpack_test.qc:709
void VR_WPL_Others (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPL_Others, 3);
	float t1 = F(87690); // (read before written on a path: the VM's slot)
	float baked, t0;
	int pk, pd;
	// vr_wpt_frames = vr_wpt_frames + 1;
	G->vr_wpt_frames = G->vr_wpt_frames + 1.0f;
	// if(vr_wpt_frames == 1)
	if (G->vr_wpt_frames == 1.0f)
	{
		// vr_wpt_a = VR_WPT_Spawn(p, WID_SHOTGUN, -60, 120, TRUE);
		G->vr_wpt_a = Ent (qc::VR_WPT_Spawn(p, 4.0f, -60.0f, 120.0f, G->TRUE_));
		// vr_wpt_a.netname = "A";
		Ent (G->vr_wpt_a).set (&qfields::netname, game::Str (QSTR(56272, "A")));
		// vr_wpt_d = VR_WPT_Spawn(p, WID_SHOTGUN, 0, 200, FALSE);
		G->vr_wpt_d = Ent (qc::VR_WPT_Spawn(p, 4.0f, 0.0f, 200.0f, G->cVR_OffHand));
		// vr_wpt_d.netname = "D";
		Ent (G->vr_wpt_d).set (&qfields::netname, game::Str (QSTR(72509, "D")));
		// return;
		return;
	}
	// entity pk = vr_wpt_a.vr_wp_pack;
	pk = E(G->vr_wpt_a)->vr_wp_pack.ofs ();
	// entity pd = vr_wpt_d.vr_wp_pack;
	pd = E(G->vr_wpt_d)->vr_wp_pack.ofs ();
	// float baked = vr_wpt_kind == VR_AM_ENFORCER;
	baked = G->vr_wpt_kind == G->TRUE_;
	// if(vr_wpt_state == 28)
	if (G->vr_wpt_state == 28.0f)
	{
		// if(vr_wpt_frames < 3)
		if (G->vr_wpt_frames < 3.0f)
		{
			// return;
			return;
		}
		// vr_wpt_rips0 = vr_wp_rips;
		G->vr_wpt_rips0 = G->vr_wp_rips;
		// VR_WPT_Hit(vr_wpt_a, p, limbpiece(vr_wpt_a, 0, 22), 40);
		QBUILTIN(qb::limbpiece, G->vr_wpt_a, 0.0f, 22.0f);
		qc::VR_WPT_Hit(G->vr_wpt_a.ofs (), p, QV(OFS_RETURN), 40.0f);
		// if(baked)
		if (baked != 0.0f)
		{
			// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN && vr_wp_rips == vr_wpt_rips0, "a hit of 40 on A's model's pack takes nothing off");
			qc::VR_Test_Check(float(float(E(pk)->vr_wp_state == G->TRUE_) && float(G->vr_wp_rips == G->vr_wpt_rips0)), QSTR(72562, "a hit of 40 on A's model's pack takes nothing off"));
			// else
			// VR_Test_Check(pk.vr_wp_state == VR_WP_OFF && vr_wp_rips == vr_wpt_rips0 + 1, sprintf("a hit of 40 on A's pack still tears it off (%s)",
		}
		else
		{
			t0 = E(pk)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			if (QI(t0))
			{
				t1 = G->vr_wp_rips == (G->vr_wpt_rips0 + 1.0f);
			}
			t0 = t0 && t1;
			// vr_wp_rip_why));
			QBUILTIN(qb::sprintf, QSTR(72563, "a hit of 40 on A's pack still tears it off (%s)"), G->vr_wp_rip_why);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// vr_wpt_d.health = 1;
		}
		Ent (G->vr_wpt_d).set (&qfields::health, 1.0f);
		// T_Damage(vr_wpt_d, p, p, 20);
		qc::T_Damage(G->vr_wpt_d.ofs (), p, p, 20.0f);
		// vr_wpt_until = time + 2;
		G->vr_wpt_until = G->time + 2.0f;
		// vr_wpt_state = 29;
		G->vr_wpt_state = 29.0f;
		// return;
		return;
	}
	// if(baked)
	if (baked != 0.0f)
	{
		// if(vr_wpt_d.vr_wp_pack && time < vr_wpt_until)
		t1 = G->time < G->vr_wpt_until;
		if (E(G->vr_wpt_d)->vr_wp_pack.bits () && t1)
		{
			// return;
			return;
		}
		// VR_Test_Check(!vr_wpt_d.vr_wp_pack && !vr_wpt_d.vr_wp_worn, "a dead enforcer's lift zone is gone");
		t0 = QCPP_ENOT(E(G->vr_wpt_d)->vr_wp_pack);
		if (QI(t0))
		{
			t1 = !E(G->vr_wpt_d)->vr_wp_worn;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(72564, "a dead enforcer's lift zone is gone"));
		// VR_WPL_End();
		qc::VR_WPL_End();
		// return;
		return;
	}
	// if(pd.vr_wp_state != VR_WP_DEAD && time < vr_wpt_until)
	if ((E(pd)->vr_wp_state != G->VR_ATT_DAGGER_) && (G->time < G->vr_wpt_until))
	{
		// return;
		return;
	}
	// VR_Forcegrab_Launch(pd, cVR_OffHand);
	qc::VR_Forcegrab_Launch(pd, G->cVR_OffHand);
	// VR_Test_Check(pd.vr_wp_state == VR_WP_OFF && vr_wp_rip_why == "taken", sprintf("a dead one's pack force-grabbed still comes off (%s)", vr_wp_rip_why));
	t0 = (E(pd)->vr_wp_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && QCPP_SEQ(G->vr_wp_rip_why, QSTR(57365, "taken"));
	QBUILTIN(qb::sprintf, QSTR(72565, "a dead one's pack force-grabbed still comes off (%s)"), G->vr_wp_rip_why);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_WPL_End();
	qc::VR_WPL_End();
	// };
}

// vr_wornpack_test.qc:766
void VR_WPB_Begin (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPB_Begin, 2);
	// VR_Test_Begin("wornpack");
	qc::VR_Test_Begin(QSTR(72506, "wornpack"));
	// vr_wpt_old_chance = cvar_hget(cvarh_vr_worn_backpack_hit_roll);
	G->vr_wpt_old_chance = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_roll);
	// vr_wpt_old_pool = cvar_hget(cvarh_vr_worn_backpack_pool);
	G->vr_wpt_old_pool = qbi::cvar_hget(G->cvarh_vr_worn_backpack_pool);
	// vr_wpt_old_roll = vr_wpt_old_chance;
	G->vr_wpt_old_roll = G->vr_wpt_old_chance;
	// vr_wpt_old_ref = cvar_hget(cvarh_vr_worn_backpack_hit_ref);
	G->vr_wpt_old_ref = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_ref);
	// vr_wpt_old_debug = cvar_hget(cvarh_vr_worn_backpack_debug);
	G->vr_wpt_old_debug = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug);
	// cvar_set("vr_worn_backpack_pool", "30");
	QBUILTIN(qb::cvar_set, QSTR(53417, "vr_worn_backpack_pool"), QSTR(60446, "30"));
	// cvar_set("vr_worn_backpack_hit_roll", "1");
	QBUILTIN(qb::cvar_set, QSTR(53407, "vr_worn_backpack_hit_roll"), QSTR(54853, "1"));
	// vr_wpt_a = VR_WPT_SpawnKind(p, VR_AM_ENFORCER, WID_SHOTGUN, 0, 100, TRUE);
	G->vr_wpt_a = Ent (qc::VR_WPT_SpawnKind(p, G->TRUE_, 4.0f, 0.0f, 100.0f, G->TRUE_));
	// vr_wpt_s = VR_WPT_SpawnKind(p, VR_AM_ENFORCER, WID_SWORD, 90, 100, FALSE);
	G->vr_wpt_s = Ent (qc::VR_WPT_SpawnKind(p, G->TRUE_, 13.0f, 90.0f, 100.0f, G->cVR_OffHand));
	// vr_wpt_u = VR_WPT_SpawnKind(p, VR_AM_ENFORCER, -1, -90, 100, FALSE);
	G->vr_wpt_u = Ent (qc::VR_WPT_SpawnKind(p, G->TRUE_, -1.0f, -90.0f, 100.0f, G->cVR_OffHand));
	// vr_wpt_a.netname = "A";
	Ent (G->vr_wpt_a).set (&qfields::netname, game::Str (QSTR(56272, "A")));
	// vr_wpt_frames = 0;
	G->vr_wpt_frames = 0.0f;
	// vr_wpt_rips0 = vr_wp_rips;
	G->vr_wpt_rips0 = G->vr_wp_rips;
	// vr_wpt_state = 50;
	G->vr_wpt_state = 50.0f;
	// };
}

// vr_wornpack_test.qc:785
void VR_WPB_Frame (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPB_Frame, 5);
	float t1 = F(87690); // (read before written on a path: the VM's slot)
	float back, t0;
	int a, pk, blast;
	glm::vec3 mid;
	// vr_wpt_frames = vr_wpt_frames + 1;
	G->vr_wpt_frames = G->vr_wpt_frames + 1.0f;
	// entity a = vr_wpt_a;
	a = G->vr_wpt_a.ofs ();
	// entity pk = a.vr_wp_pack;
	pk = E(a)->vr_wp_pack.ofs ();
	// if(vr_wpt_state == 50)
	if (G->vr_wpt_state == 50.0f)
	{
		// if(vr_wpt_frames < 2)
		if (G->vr_wpt_frames < 2.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(pk && pk.vr_wp_baked && a.vr_wp_worn == 1 && pk.model == "" && !a.vr_wp_had && pk.solid == SOLID_NOT,
		t0 = QF(pk) && E(pk)->vr_wp_baked;
		if (QI(t0))
		{
			t1 = E(a)->vr_wp_worn == 1.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(pk)->model, QSTR(53425, ""));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !E(a)->vr_wp_had;
		}
		t0 = (t0 && t1) && E(pk)->solid == G->cVR_OffHand;
		// sprintf("A (a gun): a lift zone, nothing drawn (worn %g, its model '%s')", a.vr_wp_worn, pk.model));
		QBUILTIN(qb::sprintf, QSTR(72566, "A (a gun): a lift zone, nothing drawn (worn %g, its model '%..."), E(a)->vr_wp_worn, E(pk)->model.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_wpt_s.vr_wp_pack.vr_wp_baked && vr_wpt_u.vr_wp_pack.vr_wp_baked && vr_wpt_s.vr_wp_worn == 1 && vr_wpt_u.vr_wp_worn == 1 &&
		t0 = E(E(G->vr_wpt_s)->vr_wp_pack)->vr_wp_baked;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(E(G->vr_wpt_u)->vr_wp_pack)->vr_wp_baked;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(G->vr_wpt_s)->vr_wp_worn == 1.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(G->vr_wpt_u)->vr_wp_worn == 1.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// !vr_wpt_s.vr_wp_had && !vr_wpt_u.vr_wp_had, "a sword's and fists' enforcers: a lift zone too");
			t1 = !E(G->vr_wpt_s)->vr_wp_had;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !E(G->vr_wpt_u)->vr_wp_had;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(72567, "a sword's and fists' enforcers: a lift zone too"));
		// vector mid = limbpiece(a, 0, 22);
		mid = QBUILTINV(qb::limbpiece, a, 0.0f, 22.0f);
		// makevectors([0, a.angles_y, 0]);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(a)->angles.y);
		// float back = (mid - a.origin) * v_forward;
		back = qdot(mid - E(a)->origin, G->v_forward);
		// VR_Test_Check(back < -12 && back > -22, sprintf("the zone at the drawn pack, %.1f units behind its middle", back));
		t1 = back > -22.0f;
		t0 = (back < -12.0f) && t1;
		QBUILTIN(qb::sprintf, QSTR(72568, "the zone at the drawn pack, %.1f units behind its middle"), back);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Hit_SetZone(a, 0, mid);
		qc::VR_Hit_SetZone(a, 0.0f, mid);
		// VR_Hit_BeginAs(QVR_HITKIND_SHOT, FALSE);
		qc::VR_Hit_BeginAs(G->AID_LAVA_NAILS_, G->cVR_OffHand);
		// T_Damage(a, p, p, 60);
		qc::T_Damage(a, p, p, 60.0f);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// VR_Hit_SetZone(a, 0, mid);
		qc::VR_Hit_SetZone(a, 0.0f, mid);
		// VR_Hit_BeginAs(QVR_HITKIND_MELEE, TRUE);
		qc::VR_Hit_BeginAs(G->TRUE_, G->TRUE_);
		// T_Damage(a, p, p, 60);
		qc::T_Damage(a, p, p, 60.0f);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// entity blast = spawn();
		blast = QBUILTINI(qb::spawn);
		// setorigin(blast, a.origin + v_right * 40);
		QBUILTIN(qb::setorigin, blast, E(a)->origin + (G->v_right * 40.0f));
		// VR_Hit_BeginAs(QVR_HITKIND_SPLASH, FALSE);
		qc::VR_Hit_BeginAs(G->QVR_HS_RIGHT_HIP_HOLSTER_, G->cVR_OffHand);
		// T_Damage(a, blast, p, 60);
		qc::T_Damage(a, blast, p, 60.0f);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// remove(blast);
		QBUILTIN(qb::remove, blast);
		// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN && a.vr_wp_worn == 1 && vr_wp_rips == vr_wpt_rips0 && !pk.vr_wp_dmg,
		t0 = E(pk)->vr_wp_state == G->TRUE_ && E(a)->vr_wp_worn == 1.0f;
		t1 = G->vr_wp_rips == G->vr_wpt_rips0;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !E(pk)->vr_wp_dmg;
		}
		t0 = t0 && t1;
		// sprintf("a shot, a blow and a blast of 60: its zone stays, nothing counted (%g)", pk.vr_wp_dmg));
		QBUILTIN(qb::sprintf, QSTR(72569, "a shot, a blow and a blast of 60: its zone stays, nothing co..."), E(pk)->vr_wp_dmg);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_WPT_KnockDown(a, p, 60);
		qc::VR_WPT_KnockDown(a, p, 60.0f);
		// vr_wpt_frames = 0;
		G->vr_wpt_frames = 0.0f;
		// vr_wpt_state = 51;
		G->vr_wpt_state = 51.0f;
		// return;
		return;
	}
	// if(vr_wpt_state == 51)
	if (G->vr_wpt_state == 51.0f)
	{
		// if(vr_wpt_frames < 36)
		if (G->vr_wpt_frames < 36.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(isragdoll(a) && ragdollbone(a, '0 0 0', QVR_WORNPACK) == 1, "down: its ragdoll has the zone's box");
		t0 = QBUILTINF(qb::isragdoll, a);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = QBUILTINF(qb::ragdollbone, a, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_WORNPACK_) == 1.0f;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(72570, "down: its ragdoll has the zone's box"));
		// VR_RagImpact_Hit(a, limbpiece(a, 0, 22), 20, 20, 20, 0, '0 0 -1');
		QBUILTIN(qb::limbpiece, a, 0.0f, 22.0f);
		qc::VR_RagImpact_Hit(a, QV(OFS_RETURN), 20.0f, 20.0f, 20.0f, 0.0f, glm::vec3(0.0f, 0.0f, -1.0f));
		// VR_Test_Check(pk.vr_wp_state == VR_WP_WORN && a.vr_wp_worn == 1 && vr_wp_rips == vr_wpt_rips0, "a hard landing (20 m/s) takes nothing off");
		t0 = E(pk)->vr_wp_state == G->TRUE_ && E(a)->vr_wp_worn == 1.0f;
		qc::VR_Test_Check(float(t0 && float(G->vr_wp_rips == G->vr_wpt_rips0)), QSTR(72571, "a hard landing (20 m/s) takes nothing off"));
		// vr_wpt_loose0 = VR_WPT_Loose();
		G->vr_wpt_loose0 = qc::VR_WPT_Loose();
		// a.health = 1;
		Ent (a).set (&qfields::health, 1.0f);
		// T_Damage(a, p, p, 20);
		qc::T_Damage(a, p, p, 20.0f);
		// vr_wpt_until = time + 5;
		G->vr_wpt_until = G->time + 5.0f;
		// vr_wpt_state = 52;
		G->vr_wpt_state = 52.0f;
		// return;
		return;
	}
	// if(VR_WPT_Loose() < vr_wpt_loose0 + 1 && time < vr_wpt_until)
	F(OFS_RETURN) = qc::VR_WPT_Loose();
	t1 = G->time < G->vr_wpt_until;
	if ((F(OFS_RETURN) < (G->vr_wpt_loose0 + 1.0f)) && t1)
	{
		// return;
		return;
	}
	// VR_Test_Check(VR_WPT_Loose() == vr_wpt_loose0 + 1 && !a.vr_wp_worn, sprintf("killed: its own backpack dropped as before (loose %g -> %g), its zone gone",
	F(OFS_RETURN) = qc::VR_WPT_Loose();
	t0 = F(OFS_RETURN) == (G->vr_wpt_loose0 + 1.0f) && !E(a)->vr_wp_worn;
	// vr_wpt_loose0, VR_WPT_Loose()));
	F(OFS_RETURN) = qc::VR_WPT_Loose();
	QBUILTIN(qb::sprintf, QSTR(72572, "killed: its own backpack dropped as before (loose %g -> %g),..."), G->vr_wpt_loose0, F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_WPT_End();
	qc::VR_WPT_End();
	// };
}

// vr_wornpack_test.qc:852
void VR_WPR_Run (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPR_Run, 2);
	float t1 = F(87690); // (read before written on a path: the VM's slot)
	float dropG, dropE, t0;
	int g_, k, oldself, e;
	// VR_Test_Begin("wornpack");
	qc::VR_Test_Begin(QSTR(72506, "wornpack"));
	// vr_wpt_old_chance = cvar_hget(cvarh_vr_worn_backpack_hit_roll);
	G->vr_wpt_old_chance = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_roll);
	// vr_wpt_old_pool = cvar_hget(cvarh_vr_worn_backpack_pool);
	G->vr_wpt_old_pool = qbi::cvar_hget(G->cvarh_vr_worn_backpack_pool);
	// vr_wpt_old_roll = vr_wpt_old_chance;
	G->vr_wpt_old_roll = G->vr_wpt_old_chance;
	// vr_wpt_old_ref = cvar_hget(cvarh_vr_worn_backpack_hit_ref);
	G->vr_wpt_old_ref = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_ref);
	// vr_wpt_old_debug = cvar_hget(cvarh_vr_worn_backpack_debug);
	G->vr_wpt_old_debug = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug);
	// entity g = VR_WPT_SpawnKind(p, VR_AM_GRUNT, WID_SHOTGUN, 0, 120, FALSE);
	g_ = qc::VR_WPT_SpawnKind(p, G->cVR_OffHand, 4.0f, 0.0f, 120.0f, G->cVR_OffHand);
	// entity k = VR_WPT_SpawnKind(p, VR_AM_KNIGHT, WID_SWORD, 60, 120, FALSE);
	k = qc::VR_WPT_SpawnKind(p, G->VR_ATT_DAGGER_, 13.0f, 60.0f, 120.0f, G->cVR_OffHand);
	// VR_Test_Check(g.vr_wp_worn == 1 && !k.vr_wp_worn, "a gun's wears one, a sword's none");
	t0 = E(g_)->vr_wp_worn == 1.0f;
	if (QI(t0))
	{
		t1 = !E(k)->vr_wp_worn;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(72573, "a gun's wears one, a sword's none"));
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = g;
	G->self = Ent (g_);
	// VR_AGR_Unmake(self.vr_ag_prop);
	qc::VR_AGR_Unmake(QI(E(G->self)->vr_ag_prop.bits ()));
	// self.vr_ag_prop = world;
	game::self ().set (&qfields::vr_ag_prop, G->world);
	// self.vr_ag_wid = -1;
	game::self ().set (&qfields::vr_ag_wid, -1.0f);
	// self.vr_ag_wid = -1;
	game::self ().set (&qfields::vr_ag_wid, -1.0f);
	// self.vr_ag_prop = world;
	game::self ().set (&qfields::vr_ag_prop, G->world);
	// VR_AM_ArmAll(WID_SWORD, 0, world, 0, 0);
	qc::VR_AM_ArmAll(13.0f, 0.0f, G->world.ofs (), 0.0f, 0.0f);
	// VR_WP_Refit(self);
	qc::VR_WP_Refit(G->self.ofs ());
	// self = k;
	G->self = Ent (k);
	// VR_AGR_Unmake(self.vr_ag_prop);
	qc::VR_AGR_Unmake(QI(E(G->self)->vr_ag_prop.bits ()));
	// self.vr_ag_prop = world;
	game::self ().set (&qfields::vr_ag_prop, G->world);
	// self.vr_ag_wid = -1;
	game::self ().set (&qfields::vr_ag_wid, -1.0f);
	// VR_AM_ArmAll(WID_SHOTGUN, 0, world, 0, 0);
	qc::VR_AM_ArmAll(4.0f, 0.0f, G->world.ofs (), 0.0f, 0.0f);
	// VR_WP_Refit(self);
	qc::VR_WP_Refit(G->self.ofs ());
	// self = oldself;
	G->self = Ent (oldself);
	// VR_Test_Check(!g.vr_wp_pack && !g.vr_wp_worn && !g.vr_wp_had, "rolled a sword: its pack gone");
	t0 = QCPP_ENOT(E(g_)->vr_wp_pack);
	if (QI(t0))
	{
		t1 = !E(g_)->vr_wp_worn;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(g_)->vr_wp_had;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(72574, "rolled a sword: its pack gone"));
	// VR_Test_Check(k.vr_wp_pack && k.vr_wp_worn == 1 && k.vr_wp_had, "rolled a gun: it wears one");
	t0 = E(k)->vr_wp_pack.bits ();
	if (QI(t0))
	{
		t1 = E(k)->vr_wp_worn == 1.0f;
	}
	t0 = t0 && t1;
	qc::VR_Test_Check(float(t0 && E(k)->vr_wp_had), QSTR(72575, "rolled a gun: it wears one"));
	// entity e = VR_WPT_SpawnKind(p, VR_AM_ENFORCER, WID_SWORD, -60, 120, FALSE);
	e = qc::VR_WPT_SpawnKind(p, G->TRUE_, 13.0f, -60.0f, 120.0f, G->cVR_OffHand);
	// g.vr_agr = 1;
	Ent (g_).set (&qfields::vr_agr, 1.0f);
	// e.vr_agr = 1;
	Ent (e).set (&qfields::vr_agr, 1.0f);
	// self = g;
	G->self = Ent (g_);
	// float dropG = VR_AG_SoldierDrop();
	dropG = qc::VR_AG_SoldierDrop();
	// self = e;
	G->self = Ent (e);
	// float dropE = VR_AG_SoldierDrop();
	dropE = qc::VR_AG_SoldierDrop();
	// self = oldself;
	G->self = Ent (oldself);
	// VR_Test_Check(dropG && dropE, sprintf("a melee replacement's loot its own: grunt's %g, enforcer's %g", dropG, dropE));
	t0 = dropG && dropE;
	QBUILTIN(qb::sprintf, QSTR(72576, "a melee replacement's loot its own: grunt's %g, enforcer's %..."), dropG, dropE);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_WPT_End();
	qc::VR_WPT_End();
	// };
}

// vr_wornpack_test.qc:895
void VR_WPT_Eyeshot (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPT_Eyeshot, 2);
	float near_, ternary;
	int g1, g2, g3;
	// float near = vr_wpt_kind == VR_AM_DKNIGHT ? 96 : 64; // (he stands taller)
	if (G->vr_wpt_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		ternary = 96.0f;
	}
	else
	{
		ternary = 64.0f;
	}
	near_ = ternary;
	// entity g1 = VR_WPT_Spawn(p, WID_SHOTGUN, -24, near, TRUE);
	g1 = qc::VR_WPT_Spawn(p, 4.0f, -24.0f, near_, G->TRUE_);
	// entity g2 = VR_WPT_Spawn(p, WID_SHOTGUN, 24, near, FALSE);
	g2 = qc::VR_WPT_Spawn(p, 4.0f, 24.0f, near_, G->cVR_OffHand);
	// g2.angles_y = g2.angles_y + 90;
	QSETF(g2, fld::angles_y, 704848, E(g2)->angles.y + 90.0f);
	// entity g3 = VR_WPT_Spawn(p, WID_SHOTGUN, 60, 110, FALSE);
	g3 = qc::VR_WPT_Spawn(p, 4.0f, 60.0f, 110.0f, G->cVR_OffHand);
	// VR_WPT_KnockDown(g3, p, 40);
	qc::VR_WPT_KnockDown(g3, p, 40.0f);
	// g1.netname = g2.netname = g3.netname = "eyeshot";
	Ent (g3).set (&qfields::netname, game::Str (QSTR(72577, "eyeshot")));
	Ent (g2).set (&qfields::netname, game::Str (QSTR(72577, "eyeshot")));
	Ent (g1).set (&qfields::netname, game::Str (QSTR(72577, "eyeshot")));
	// };
}

// vr_wornpack_test.qc:916
void VR_WPP_Begin (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPP_Begin, 2);
	// VR_Test_Begin("wornpack");
	qc::VR_Test_Begin(QSTR(72506, "wornpack"));
	// vr_wpt_old_chance = cvar_hget(cvarh_vr_worn_backpack_hit_roll);
	G->vr_wpt_old_chance = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_roll);
	// vr_wpt_old_pool = cvar_hget(cvarh_vr_worn_backpack_pool);
	G->vr_wpt_old_pool = qbi::cvar_hget(G->cvarh_vr_worn_backpack_pool);
	// vr_wpt_old_roll = vr_wpt_old_chance;
	G->vr_wpt_old_roll = G->vr_wpt_old_chance;
	// vr_wpt_old_ref = cvar_hget(cvarh_vr_worn_backpack_hit_ref);
	G->vr_wpt_old_ref = qbi::cvar_hget(G->cvarh_vr_worn_backpack_hit_ref);
	// vr_wpt_old_debug = cvar_hget(cvarh_vr_worn_backpack_debug);
	G->vr_wpt_old_debug = qbi::cvar_hget(G->cvarh_vr_worn_backpack_debug);
	// cvar_set("vr_worn_backpack_debug", ftos(max(1, vr_wpt_old_debug)));
	QBUILTIN(qb::ftos, qbi::max_(1.0f, G->vr_wpt_old_debug));
	QBUILTIN(qb::cvar_set, QSTR(53397, "vr_worn_backpack_debug"), F(OFS_RETURN));
	// cvar_set("vr_worn_backpack_pool", "30");
	QBUILTIN(qb::cvar_set, QSTR(53417, "vr_worn_backpack_pool"), QSTR(60446, "30"));
	// cvar_set("vr_worn_backpack_hit_roll", "0");
	QBUILTIN(qb::cvar_set, QSTR(53407, "vr_worn_backpack_hit_roll"), QSTR(53525, "0"));
	// cvar_set("vr_mock_hand_to_absolute", "1");
	QBUILTIN(qb::cvar_set, QSTR(72504, "vr_mock_hand_to_absolute"), QSTR(54853, "1"));
	// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
	Ent (p).set (&qfields::flags, (float)((int)(float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_));
	// p.weapon = WID_FIST; // (an empty main hand)
	Ent (p).set (&qfields::weapon, 0.0f);
	// p.weaponinst = world;
	Ent (p).set (&qfields::weaponinst, G->world);
	// p.weaponflags = 0;
	Ent (p).set (&qfields::weaponflags, 0.0f);
	// vr_wpt_a = world;
	G->vr_wpt_a = G->world;
	// vr_wpt_state = 40;
	G->vr_wpt_state = 40.0f;
	// vr_wpt_frames = 0;
	G->vr_wpt_frames = 0.0f;
	// };
}

// vr_wornpack_test.qc:938
void VR_WPP_Frame (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WPP_Frame, 6);
	float behind, f, glided, sm, t0;
	int ternary, g_;
	glm::vec3 pack, toYou, ternary_77511, th;
	// float behind = vr_wpt_state == 41;
	behind = G->vr_wpt_state == 41.0f;
	// vr_wpt_frames = vr_wpt_frames + 1;
	G->vr_wpt_frames = G->vr_wpt_frames + 1.0f;
	// float f = vr_wpt_frames;
	f = G->vr_wpt_frames;
	// float glided = 8 + ceil(vr_wpp_glide * 72) + 6; // (the glide's frames, and a few to settle)
	glided = 72.0f;
	// if(f == 1)
	if (f == 1.0f)
	{
		// if(vr_wpt_a)
		if (G->vr_wpt_a)
		{
			// remove(vr_wpt_a.vr_wp_pack); // (the one facing you gone: the next where it stood, in reach)
			QBUILTIN(qb::remove, E(G->vr_wpt_a)->vr_wp_pack.bits ());
			// remove(vr_wpt_a);
			QBUILTIN(qb::remove, G->vr_wpt_a);
		}
		// vr_wpt_a = VR_WPT_SpawnKind(p, VR_AM_GRUNT, -1, 0, 44, behind);
		G->vr_wpt_a = Ent (qc::VR_WPT_SpawnKind(p, G->cVR_OffHand, -1.0f, 0.0f, 44.0f, behind));
		// vr_wpt_a.vr_ag_main_wid = WID_SHOTGUN; // (its hands empty as this test's bodies always were: the pack by a gun stowed)
		Ent (G->vr_wpt_a).set (&qfields::vr_ag_main_wid, 4.0f);
		// VR_WP_Spawn(vr_wpt_a);
		qc::VR_WP_Spawn(G->vr_wpt_a.ofs ());
		// vr_wpt_a.netname = behind ? "its back to you" : "facing you";
		if (behind != 0.0f)
		{
			ternary = QSTR(72578, "its back to you");
		}
		else
		{
			ternary = QSTR(72579, "facing you");
		}
		Ent (G->vr_wpt_a).set (&qfields::netname, game::Str (ternary));
		// vr_wpt_a.enemy = world;
		Ent (G->vr_wpt_a).set (&qfields::enemy, G->world);
		// return;
		return;
	}
	// entity g = vr_wpt_a;
	g_ = G->vr_wpt_a.ofs ();
	// if(f == 3)
	if (f == 3.0f)
	{
		// makevectors([0, g.angles_y, 0]);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
		// vector pack = limbpiece(g, 0, 22);
		pack = QBUILTINV(qb::limbpiece, g_, 0.0f, 22.0f);
		// vector toYou = behind ? -v_forward : v_forward;
		if (behind != 0.0f)
		{
			ternary_77511 = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward;
		}
		else
		{
			ternary_77511 = G->v_forward;
		}
		toYou = ternary_77511;
		// vr_wpp_start = g.origin + toYou * 30;
		G->vr_wpp_start = E(g_)->origin + (toYou * 30.0f);
		// vr_wpp_start_z = pack_z;
		G->vr_wpp_start.z = pack.z;
		// vr_wpp_end = pack - v_forward * 3;
		G->vr_wpp_end = pack - (G->v_forward * 3.0f);
		// vr_wpp_start_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(72580, "vr_mock_hand_glide 0\nvr_mock_hand_to main %g %g %g\n"), G->vr_wpp_start.x, G->vr_wpp_start.y, G->vr_wpp_start.z));
		// return;
		return;
	}
	// if(f == 8)
	if (f == 8.0f)
	{
		// vr_wpp_end_z));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(72581, "vr_mock_hand_glide %g\nvr_mock_hand_to main %g %g %g\n"), G->VR_MELEE_RELOAD_DOWN_, G->vr_wpp_end.x, G->vr_wpp_end.y, G->vr_wpp_end.z));
		// return;
		return;
	}
	// if(f == glided)
	if (f == glided)
	{
		// vector th = weapondrawnpose(p, cVR_MainHand, 40);
		th = QBUILTINV(qb::weapondrawnpose, p, G->TRUE_, 40.0f);
		// if(behind)
		if (behind != 0.0f)
		{
			// VR_Test_Check(th_x == 0, sprintf("%s: the hand on its pack went into no body (%g; drawn %.1f units off)",
			t0 = th.x == 0.0f;
			// g.netname, th_x, th_y));
			QBUILTIN(qb::sprintf, QSTR(72582, "%s: the hand on its pack went into no body (%g; drawn %.1f u..."), E(g_)->netname.bits (), th.x, th.y);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(th_x > 0 && th_y > 10, sprintf("%s: the hand pushed through its body is drawn held out of it (in %g, "
		}
		else
		{
			t0 = (th.x > 0.0f) && (th.y > 10.0f);
			// "drawn %.1f units off the tracked hand)", g.netname, th_x, th_y));
			QBUILTIN(qb::sprintf, QSTR(72583, "%s: the hand pushed through its body is drawn held out of it..."), E(g_)->netname.bits (), th.x, th.y);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// localcmd("+grabmain\n");
		}
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// return;
		return;
	}
	// if(f < glided + 12)
	if (f < (glided + 12.0f))
	{
		// return;
		return;
	}
	// float sm = ragdollbone(g, [5, 1, cVR_MainHand], QVR_WORNPACK);
	sm = QBUILTINF(qb::ragdollbone, g_, glm::vec3(5.0f, 1.0f, 1.0f), G->QVR_WORNPACK_);
	// if(behind)
	if (behind != 0.0f)
	{
		// VR_Test_Check(sm >= 0 && g.vr_wp_worn == 1, sprintf("%s: the hand on its pack takes it (stretch %.1f, worn %g)",
		t0 = sm >= 0.0f && E(g_)->vr_wp_worn == 1.0f;
		// g.netname, sm, g.vr_wp_worn));
		QBUILTIN(qb::sprintf, QSTR(72584, "%s: the hand on its pack takes it (stretch %.1f, worn %g)"), E(g_)->netname.bits (), sm, E(g_)->vr_wp_worn);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// else
		// VR_Test_Check(sm < 0 && g.vr_wp_worn == 1, sprintf("%s: the hand pushed through its body doesn't take its pack "
	}
	else
	{
		t0 = sm < 0.0f && E(g_)->vr_wp_worn == 1.0f;
		// "(held %.1f, worn %g)", g.netname, sm, g.vr_wp_worn));
		QBUILTIN(qb::sprintf, QSTR(72585, "%s: the hand pushed through its body doesn't take its pack (..."), E(g_)->netname.bits (), sm, E(g_)->vr_wp_worn);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("-grabmain\nvr_mock_hand_glide 0\n");
	}
	QBUILTIN(qb::localcmd, QSTR(72586, "-grabmain\nvr_mock_hand_glide 0\n"));
	// if(behind)
	if (behind != 0.0f)
	{
		// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)192.0f);
		Ent (p).set (&qfields::flags, t0);
		// VR_WPT_End();
		qc::VR_WPT_End();
		// return;
		return;
	}
	// vr_wpt_state = 41;
	G->vr_wpt_state = 41.0f;
	// vr_wpt_frames = 0;
	G->vr_wpt_frames = 0.0f;
	// };
}

// vr_wornpack_test.qc:1021
void VR_WornPack_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WornPack_TestFrame, 4);
	float request, tens, ternary, ternary_77503, ternary_77504;
	int p;
	bool t0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(vr_wpt_state == 0)
	if (G->vr_wpt_state == 0.0f)
	{
		// float request = cvar_hget(cvarh_vr_wornpack_test);
		request = qbi::cvar_hget(G->cvarh_vr_wornpack_test);
		// if(!request || !p)
		if ((!request) || QCPP_ENOT(p))
		{
			// return;
			return;
		}
		// cvar_set("vr_wornpack_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(53423, "vr_wornpack_test"), QSTR(53525, "0"));
		// float tens = floor(request / 10);
		tens = qbi::floor(request / 10.0f);
		// vr_wpt_kind = tens == 1 ? VR_AM_KNIGHT : (tens == 2 ? VR_AM_DKNIGHT : (tens == 3 ? VR_AM_ENFORCER : VR_AM_GRUNT));
		if (tens == 1.0f)
		{
			ternary = G->VR_ATT_DAGGER_;
		}
		else
		{
			if (tens == 2.0f)
			{
				ternary_77503 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			else
			{
				if (tens == 3.0f)
				{
					ternary_77504 = G->TRUE_;
				}
				else
				{
					ternary_77504 = G->cVR_OffHand;
				}
				ternary_77503 = ternary_77504;
			}
			ternary = ternary_77503;
		}
		G->vr_wpt_kind = ternary;
		// if(request == 1 || request == 11 || request == 21)
		t0 = (request == 1.0f) || (request == 11.0f);
		if (t0 || (request == 21.0f))
		{
			// VR_WPT_Begin(p);
			qc::VR_WPT_Begin(p);
		}
		// if(request == 2 || request == 12 || request == 22)
		t0 = (request == 2.0f) || (request == 12.0f);
		if (t0 || (request == 22.0f))
		{
			// VR_WPT_Eyeshot(p);
			qc::VR_WPT_Eyeshot(p);
		}
		// if(request == 3 || request == 13 || request == 23 || request == 33)
		t0 = (request == 3.0f) || (request == 13.0f);
		t0 = t0 || (request == 23.0f);
		if (t0 || (request == 33.0f))
		{
			// VR_WPL_Begin(p);
			qc::VR_WPL_Begin(p);
		}
		// if(request == 4)
		if (request == 4.0f)
		{
			// VR_WPP_Begin(p);
			qc::VR_WPP_Begin(p);
		}
		// if(request == 5)
		if (request == 5.0f)
		{
			// VR_WPB_Begin(p);
			qc::VR_WPB_Begin(p);
		}
		// if(request == 6)
		if (request == 6.0f)
		{
			// VR_WPR_Run(p);
			qc::VR_WPR_Run(p);
		}
		// return;
		return;
	}
	// if(vr_wpt_state == 40 || vr_wpt_state == 41)
	if ((G->vr_wpt_state == 40.0f) || (G->vr_wpt_state == 41.0f))
	{
		// VR_WPP_Frame(p);
		qc::VR_WPP_Frame(p);
		// return;
		return;
	}
	// if(vr_wpt_state >= 50)
	if (G->vr_wpt_state >= 50.0f)
	{
		// VR_WPB_Frame(p);
		qc::VR_WPB_Frame(p);
		// return;
		return;
	}
	// if(vr_wpt_state >= 20 && vr_wpt_state <= 24)
	if ((G->vr_wpt_state >= 20.0f) && (G->vr_wpt_state <= 24.0f))
	{
		// VR_WPL_Standing(p);
		qc::VR_WPL_Standing(p);
		// return;
		return;
	}
	// if(vr_wpt_state >= 25 && vr_wpt_state <= 27)
	if ((G->vr_wpt_state >= 25.0f) && (G->vr_wpt_state <= 27.0f))
	{
		// VR_WPL_Down(p);
		qc::VR_WPL_Down(p);
		// return;
		return;
	}
	// if(vr_wpt_state >= 28)
	if (G->vr_wpt_state >= 28.0f)
	{
		// VR_WPL_Others(p);
		qc::VR_WPL_Others(p);
		// return;
		return;
	}
	// if(vr_wpt_state == 2)
	if (G->vr_wpt_state == 2.0f)
	{
		// VR_WPT_Standing(p);
		qc::VR_WPT_Standing(p);
		// return;
		return;
	}
	// if(vr_wpt_state == 3)
	if (G->vr_wpt_state == 3.0f)
	{
		// VR_WPT_Down(p);
		qc::VR_WPT_Down(p);
		// return;
		return;
	}
	// if(vr_wpt_state == 7)
	if (G->vr_wpt_state == 7.0f)
	{
		// VR_WPT_Deaths(p);
		qc::VR_WPT_Deaths(p);
		// return;
		return;
	}
	// if(vr_wpt_state == 8)
	if (G->vr_wpt_state == 8.0f)
	{
		// VR_WPT_Gibbed(p);
		qc::VR_WPT_Gibbed(p);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_WPT_FitNow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WPT_FitNow (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_WPT_FitCvar ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_WPT_FitCvar (I(OFS_PARM0));
}
void VR_WPT_SpawnKind ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_WPT_SpawnKind (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
}
void VR_WPT_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_WPT_Spawn (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_WPT_Loose ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WPT_Loose ();
}
void VR_WPT_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_Hit (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_WPT_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_End ();
	QCPP_DONEG();
}
void VR_WPT_KnockDown ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_KnockDown (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_WPT_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_Begin (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPT_Shot ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_Shot (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_WPT_Standing ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_Standing (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPT_Down ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_Down (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPT_Deaths ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_Deaths (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPT_Gibbed ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_Gibbed (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPT_HandsOnPack ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_HandsOnPack (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_WPT_HandsBack ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_HandsBack (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WPL_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPL_End ();
	QCPP_DONEG();
}
void VR_WPL_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPL_Begin (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPL_Track ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPL_Track (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_WPL_Standing ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPL_Standing (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPL_Down ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPL_Down (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPL_Others ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPL_Others (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPB_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPB_Begin (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPB_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPB_Frame (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPR_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPR_Run (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPT_Eyeshot ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPT_Eyeshot (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPP_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPP_Begin (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WPP_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_WPP_Frame (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WornPack_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_WornPack_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
