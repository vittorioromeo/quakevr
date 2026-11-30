// vr_humrepl_test.cpp -- the game code of QuakeC's vr_humrepl_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/ad_mon_dcrossbow.h"
#include "decls/ad_mon_dguard.h"
#include "decls/ad_mon_enforcer.h"
#include "decls/ad_mon_pyro.h"
#include "decls/ad_mon_soldier.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_humrepl_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int parm0 = 4;
constexpr int world = 30;
constexpr int parm1 = 7;
constexpr int vr_humt_row = 51063;
constexpr int parm2 = 10;
constexpr int v_forward = 59;
constexpr int v_right = 65;
constexpr int self = 28;
constexpr int parm3 = 13;
constexpr int parm4 = 16;
constexpr int parm5 = 19;
constexpr int VR_HUM_CAT_EXPLOSIVE_ = 617;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int weapon = 50;
constexpr int vr_humt_row = 4385;
constexpr int angles_y = 20;
constexpr int vr_ag_prop = 867;
constexpr int vr_ag_prop2 = 882;
constexpr int vr_wp_pack = 1006;
constexpr int origin = 10;
constexpr int vr_humt_yaw = 4386;
constexpr int vr_wp_worn = 1005;
constexpr int alpha = 662;
constexpr int vr_ag = 863;
constexpr int vr_hum_look = 981;
constexpr int vr_ag_kind = 864;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int vr_humo_prop = 4387;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int nextent = 41;
constexpr int localcmd = 39;
constexpr int remove = 14;
constexpr int strzone = 66;
constexpr int cvar_set = 49;
constexpr int makevectors = 2;
constexpr int findflags = 304;
constexpr int anglemod = 283;
constexpr int bprint = 21;
constexpr int find = 17;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int vectoyaw = 12;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_HUMT_Used = 24738;
constexpr int VR_HUMT_Spawn = 24739;
constexpr int VR_HUMT_Cat = 24740;
constexpr int VR_HUMT_Looks = 24741;
constexpr int VR_HUMT_ClientThink = 24742;
constexpr int VR_HUM_Test = 24743;
constexpr int VR_HUM_LineupTurn = 24744;
constexpr int VR_HUM_Lineup = 24746;
constexpr int VR_HUM_CensusNow = 24747;
constexpr int VR_HUM_CensusThink = 24748;
constexpr int VR_HUM_Census = 24749;
constexpr int VR_HUMO_Ours = 24750;
constexpr int VR_HUMO_Theirs = 24751;
constexpr int VR_HUMO_Prop = 24752;
constexpr int VR_HUM_Overlay = 24753;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_humrepl_test.qc:254
void ArrayGet_w (float __indexg)
{
	QCPP_ENTERF(25217, 2);
	constexpr int l_w = 77505;
	// float w[5];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(l_w); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(l_w + 1); return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG(l_w + 2); return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(l_w + 3); return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(l_w + 4); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 5.0f));
	QCPP_RETURNG(l_w + 4); return;
}


// vr_humrepl_test.qc:13
void VR_HUMT_Used ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_Used, 2);
	// void() VR_HUMT_Used = { vr_humt_used = vr_humt_used + 1; };
	G->vr_humt_used = G->vr_humt_used + 1.0f;
}

// vr_humrepl_test.qc:17
int VR_HUMT_Spawn (float v, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_Spawn, 2);
	int os, e;
	// entity os = self;
	os = G->self.ofs ();
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = VR_HUM_ClassName(v);
	I(OFS_RETURN) = qc::VR_HUM_ClassName(v);
	Ent (e).set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// setorigin(e, at);
	QBUILTIN(qb::setorigin, e, at);
	// self = e;
	G->self = Ent (e);
	// if(v == VR_HUM_V_ROCKET)          { ad_monster_army_rocket(); }
	if (v == G->TRUE_)
	{
		qc::ad_monster_army_rocket();
		// else if(v == VR_HUM_V_GRENADE)    { ad_monster_army_grenade(); }
	}
	else if (v == G->VR_ATT_DAGGER_)
	{
		qc::ad_monster_army_grenade();
		// else if(v == VR_HUM_V_PLASMA)     { ad_monster_army_plasma(); }
	}
	else if (v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_monster_army_plasma();
		// else if(v == VR_HUM_V_DEFENDER)   { ad_monster_defender(); }
	}
	else if (v == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_monster_defender();
		// else if(v == VR_HUM_V_ELIMINATOR) { ad_monster_eliminator(); }
	}
	else if (v == G->AID_LAVA_NAILS_)
	{
		qc::ad_monster_eliminator();
		// else if(v == VR_HUM_V_PYRO)       { ad_monster_pyro(); }
	}
	else if (v == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		qc::ad_monster_pyro();
		// else if(v == VR_HUM_V_FUMIGATOR)  { ad_monster_fumigator(); }
	}
	else if (v == G->AID_PLASMA_)
	{
		qc::ad_monster_fumigator();
		// else if(v == VR_HUM_V_DGUARD)     { ad_monster_dguard(); }
	}
	else if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		qc::ad_monster_dguard();
		// else                              { ad_monster_dcrossbow(); }
	}
	else
	{
		qc::ad_monster_dcrossbow();
		// self = os;
	}
	G->self = Ent (os);
	// return e;
	return e;
}

// vr_humrepl_test.qc:38
float VR_HUMT_Cat (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_Cat, 4);
	// if(v == VR_HUM_V_ROCKET || v == VR_HUM_V_GRENADE) { return VR_HUM_CAT_EXPLOSIVE; }
	if ((v == G->TRUE_) || (v == G->VR_ATT_DAGGER_))
	{
		return G->TRUE_;
	}
	// if(v == VR_HUM_V_PLASMA || v == VR_HUM_V_ELIMINATOR) { return VR_HUM_CAT_ENERGY; }
	if ((v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (v == G->AID_LAVA_NAILS_))
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(v == VR_HUM_V_PYRO) { return VR_HUM_CAT_FLAME; }
	if (v == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(v == VR_HUM_V_FUMIGATOR) { return VR_HUM_CAT_POISON; }
	if (v == G->AID_PLASMA_)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// return VR_HUM_CAT_SHELLS; // (the defender's shotgun, the crossbow)
	return G->AID_LAVA_NAILS_;
}

// vr_humrepl_test.qc:48
float VR_HUMT_Looks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_Looks, 3);
	float n, ternary, t0, t1;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n = n + ((e.vr_ag && e.vr_hum_look > 0) ? 1 : 0);
		t0 = E(e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->vr_hum_look > 0.0f;
		}
		if (t0 && t1)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return n;
	return n;
}

// vr_humrepl_test.qc:60
void VR_HUMT_ClientThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_ClientThink, 4);
	float timedOut, killed, known, t0, t1;
	int r, ternary, ternary_77504;
	// float timedOut = time > self.ltime;
	timedOut = G->time > E(G->self)->ltime;
	// entity r = self.enemy;
	r = E(G->self)->enemy.ofs ();
	// if(r)
	if (r)
	{
		// if(r.takedamage == DAMAGE_NO && !timedOut)
		t1 = !timedOut;
		if ((E(r)->takedamage == G->cVR_OffHand) && t1)
		{
			// self.nextthink = time;
			game::self ().set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// vr_humt_used = 0;
		G->vr_humt_used = 0.0f;
		// float killed = killed_monsters;
		killed = G->killed_monsters;
		// T_Damage(r, self.owner, self.owner, 5000);
		qc::T_Damage(r, QI(E(G->self)->owner.bits ()), QI(E(G->self)->owner.bits ()), 5000.0f);
		// VR_Test_Check(vr_humt_used == 1 && killed_monsters == killed + 1, sprintf("a rocket soldier's death fired its target (%g) and counted (%g -> %g)%s",
		t0 = G->vr_humt_used == 1.0f && G->killed_monsters == (killed + 1.0f);
		// vr_humt_used, killed, killed_monsters, timedOut ? ": timed out waiting for it to be up" : ""));
		if (timedOut != 0.0f)
		{
			ternary = QSTR(76530, ": timed out waiting for it to be up");
		}
		else
		{
			ternary = QSTR(53425, "");
		}
		QBUILTIN(qb::sprintf, QSTR(76529, "a rocket soldier's death fired its target (%g) and counted (..."), G->vr_humt_used, killed, G->killed_monsters, ternary);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
	}
	// float known = cvar_hget(cvarh_vr_humlook_known);
	known = qbi::cvar_hget(G->cvarh_vr_humlook_known);
	// if(known >= self.cnt || timedOut)
	if ((known >= E(G->self)->cnt) || timedOut)
	{
		// VR_Test_Check(known >= self.cnt, sprintf("the client knows %g looks (the armed ones with a look: %g)%s", known,
		t0 = known >= E(G->self)->cnt;
		// self.cnt, timedOut ? ": timed out" : ""));
		if (timedOut != 0.0f)
		{
			ternary_77504 = QSTR(76532, ": timed out");
		}
		else
		{
			ternary_77504 = QSTR(53425, "");
		}
		QBUILTIN(qb::sprintf, QSTR(76531, "the client knows %g looks (the armed ones with a look: %g)%s"), known, E(G->self)->cnt, ternary_77504);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmd("vr_humlook_info\n");
		QBUILTIN(qb::localcmd, QSTR(76533, "vr_humlook_info\n"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.nextthink = time; // (the next frame: the reliable messages come with it)
	game::self ().set (&qfields::nextthink, G->time);
	// };
}

// vr_humrepl_test.qc:92
void VR_HUM_Test (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Test, 3);
	float v, before, kind, wid, look, ternary, wantPack, t0, t1, t2, t3;
	int keep, e, relay, r, off, dg, xb, os, g1, g2, g4, g3, pk, it, w;
	glm::vec3 hf, hr, at;
	// VR_Test_BeginFlags("humrepl", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76534, "humrepl"), G->TRUE_);
	// if(!AD_Rules())
	t0 = qc::AD_Rules();
	if (!QI(t0))
	{
		// VR_Test_Check(FALSE, "AD's rules (run in an AD map, or e1m1 in the AD campaign)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(76535, "AD's rules (run in an AD map, or e1m1 in the AD campaign)"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// cvar_hget(cvarh_vr_agrunt_repl), cvar_hget(cvarh_vr_agrunt_repl_ad), cvar_hget(cvarh_vr_agrunt_repl_variants),
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_repl);
	t1 = qbi::cvar_hget(G->cvarh_vr_agrunt_repl_ad);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_repl_variants);
	// cvar_hget(cvarh_vr_agknight), cvar_hget(cvarh_vr_agrunt_repl_crossbow)));
	t2 = F(OFS_RETURN);
	t3 = qbi::cvar_hget(G->cvarh_vr_agknight);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_repl_crossbow);
	keep = QBUILTINI(qb::strzone, QBUILTINF(qb::sprintf, QSTR(76536, "vr_agrunt_repl %g;vr_agrunt_repl_ad %g;vr_agrunt_repl_varian..."), t0, t1, t2, t3, F(OFS_RETURN)));
	// cvar_set("vr_agrunt_repl", "1");
	QBUILTIN(qb::cvar_set, QSTR(51372, "vr_agrunt_repl"), QSTR(54853, "1"));
	// cvar_set("vr_agrunt_repl_ad", "1");
	QBUILTIN(qb::cvar_set, QSTR(51373, "vr_agrunt_repl_ad"), QSTR(54853, "1"));
	// cvar_set("vr_agrunt_repl_variants", "1");
	QBUILTIN(qb::cvar_set, QSTR(51389, "vr_agrunt_repl_variants"), QSTR(54853, "1"));
	// cvar_set("vr_agknight", "1");
	QBUILTIN(qb::cvar_set, QSTR(51215, "vr_agknight"), QSTR(54853, "1"));
	// cvar_set("vr_agrunt_repl_crossbow", "1"); // (its own switch, on by default since adknights; on for the rows below)
	QBUILTIN(qb::cvar_set, QSTR(51375, "vr_agrunt_repl_crossbow"), QSTR(54853, "1"));
	// cvar_set("vr_agrunt_repl_dguard", "1");
	QBUILTIN(qb::cvar_set, QSTR(51376, "vr_agrunt_repl_dguard"), QSTR(54853, "1"));
	// makevectors([0, p.v_angle_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_angle.y);
	// vector hf = v_forward; // (kept: each spawn makes its own vectors)
	hf = G->v_forward;
	// vector hr = v_right;
	hr = G->v_right;
	// vector at = p.origin + hf * 200;
	at = E(p)->origin + (hf * 200.0f);
	// for(v = 1; v < VR_HUM_V_COUNT; v++)
	v = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(v < G->MOVETYPE_BOUNCE_)) break;
		// float before = total_monsters;
		before = G->total_monsters;
		// entity e = VR_HUMT_Spawn(v, at + hr * (v - 4.5) * 56);
		e = qc::VR_HUMT_Spawn(v, at + ((hr * (v - 4.5f)) * 56.0f));
		// float kind = VR_HUM_Row(v);
		kind = qc::VR_HUM_Row(v);
		// VR_AG_Decode(VR_HUM_Weapon(v));
		qc::VR_AG_Decode(qc::VR_HUM_Weapon(v));
		// float wid = vr_ag_dec_wid;
		wid = G->vr_ag_dec_wid;
		// VR_Test_Check(e.vr_ag && e.vr_ag_kind == kind && e.vr_hum_variant == v, sprintf("%s: an armed row %g (want %g, armed %g)",
		t0 = E(e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->vr_ag_kind == kind;
		}
		t0 = (t0 && t1) && E(e)->vr_hum_variant == v;
		// VR_HUM_ClassName(v), e.vr_ag_kind, kind, e.vr_ag));
		I(OFS_RETURN) = qc::VR_HUM_ClassName(v);
		QBUILTIN(qb::sprintf, QSTR(76537, "%s: an armed row %g (want %g, armed %g)"), F(OFS_RETURN), E(e)->vr_ag_kind, kind, E(e)->vr_ag);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(e.vr_ag_wid == wid && e.vr_ag_prop != world, sprintf("%s: holds %g (want %g)", VR_HUM_ClassName(v), e.vr_ag_wid, wid));
		t0 = E(e)->vr_ag_wid == wid && E(e)->vr_ag_prop != G->world;
		I(OFS_RETURN) = qc::VR_HUM_ClassName(v);
		QBUILTIN(qb::sprintf, QSTR(76538, "%s: holds %g (want %g)"), F(OFS_RETURN), E(e)->vr_ag_wid, wid);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(e.health == VR_HUM_Health(v), sprintf("%s: health %g (want %g)", VR_HUM_ClassName(v), e.health, VR_HUM_Health(v)));
		t0 = E(e)->health;
		t0 = t0 == qc::VR_HUM_Health(v);
		I(OFS_RETURN) = qc::VR_HUM_ClassName(v);
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_HUM_Health(v);
		QBUILTIN(qb::sprintf, QSTR(76539, "%s: health %g (want %g)"), t1, E(e)->health, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float look = kind < VR_AM_DGUARD ? kind * 16 + VR_HUMT_Cat(v) : 0; // (AD's armed knights: AD's skins)
		if (kind < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			t0 = kind * 16.0f;
			ternary = t0 + qc::VR_HUMT_Cat(v);
		}
		else
		{
			ternary = 0.0f;
		}
		look = ternary;
		// VR_Test_Check(e.vr_hum_look == look, sprintf("%s: look %g (want %g)", VR_HUM_ClassName(v), e.vr_hum_look, look));
		t0 = E(e)->vr_hum_look == look;
		I(OFS_RETURN) = qc::VR_HUM_ClassName(v);
		QBUILTIN(qb::sprintf, QSTR(76540, "%s: look %g (want %g)"), F(OFS_RETURN), E(e)->vr_hum_look, look);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_AM_Row(kind);
		qc::VR_AM_Row(kind);
		// VR_Test_Check(e.model == vr_am_model, sprintf("%s: model %s (want %s)", VR_HUM_ClassName(v), e.model, vr_am_model));
		t0 = QCPP_SEQ(E(e)->model, G->vr_am_model);
		I(OFS_RETURN) = qc::VR_HUM_ClassName(v);
		QBUILTIN(qb::sprintf, QSTR(76541, "%s: model %s (want %s)"), F(OFS_RETURN), E(e)->model.bits (), G->vr_am_model);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(v == VR_HUM_V_DGUARD)
		if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// VR_Test_Check(VR_ADMelee_Kind(e.vr_ag_wflags) == VR_ADMELEE_DGUARD, sprintf("monster_dguard: its sword's kind %g (want %g)",
			F(OFS_RETURN) = qc::VR_ADMelee_Kind(E(e)->vr_ag_wflags);
			t0 = F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// VR_ADMelee_Kind(e.vr_ag_wflags), VR_ADMELEE_DGUARD));
			F(OFS_RETURN) = qc::VR_ADMelee_Kind(E(e)->vr_ag_wflags);
			QBUILTIN(qb::sprintf, QSTR(76542, "monster_dguard: its sword's kind %g (want %g)"), F(OFS_RETURN), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		}
		// VR_Test_Check(total_monsters == before + 1, sprintf("%s: counted once (%g -> %g)", VR_HUM_ClassName(v), before, total_monsters));
		t0 = G->total_monsters == (before + 1.0f);
		I(OFS_RETURN) = qc::VR_HUM_ClassName(v);
		QBUILTIN(qb::sprintf, QSTR(76543, "%s: counted once (%g -> %g)"), F(OFS_RETURN), before, G->total_monsters);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// }
		v = v + 1.0f;
	}
	// entity relay = spawn();
	relay = QBUILTINI(qb::spawn);
	// relay.targetname = "vr_humt_relay";
	Ent (relay).set (&qfields::targetname, game::Str (QSTR(76544, "vr_humt_relay")));
	// relay.use = VR_HUMT_Used;
	Ent (relay).set (&qfields::use, G->VR_HUMT_Used);
	// entity r = VR_HUMT_Spawn(VR_HUM_V_ROCKET, at + hf * 96);
	r = qc::VR_HUMT_Spawn(G->TRUE_, at + (hf * 96.0f));
	// r.target = "vr_humt_relay";
	Ent (r).set (&qfields::target, game::Str (QSTR(76544, "vr_humt_relay")));
	// cvar_set("vr_agrunt_repl_variants", "0");
	QBUILTIN(qb::cvar_set, QSTR(51389, "vr_agrunt_repl_variants"), QSTR(53525, "0"));
	// entity off = VR_HUMT_Spawn(VR_HUM_V_PLASMA, at + hf * 160);
	off = qc::VR_HUMT_Spawn(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, at + (hf * 160.0f));
	// cvar_set("vr_agrunt_repl_variants", "1");
	QBUILTIN(qb::cvar_set, QSTR(51389, "vr_agrunt_repl_variants"), QSTR(54853, "1"));
	// VR_Test_Check(!off.vr_ag && off.classname == "monster_army_plasma", sprintf("off: the plasma soldier AD's (%s, armed %g)",
	t0 = !E(off)->vr_ag;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(E(off)->classname, QSTR(57090, "monster_army_plasma"));
	}
	t0 = t0 && t1;
	// off.classname, off.vr_ag));
	QBUILTIN(qb::sprintf, QSTR(76545, "off: the plasma soldier AD's (%s, armed %g)"), E(off)->classname.bits (), E(off)->vr_ag);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_agrunt_repl_dguard", "0");
	QBUILTIN(qb::cvar_set, QSTR(51376, "vr_agrunt_repl_dguard"), QSTR(53525, "0"));
	// entity dg = VR_HUMT_Spawn(VR_HUM_V_DGUARD, at + hf * 160 - hr * 64);
	dg = qc::VR_HUMT_Spawn(G->QVR_HS_RIGHT_UPPER_HOLSTER_, (at + (hf * 160.0f)) - (hr * 64.0f));
	// cvar_set("vr_agrunt_repl_dguard", "1");
	QBUILTIN(qb::cvar_set, QSTR(51376, "vr_agrunt_repl_dguard"), QSTR(54853, "1"));
	// VR_Test_Check(!dg.vr_ag && dg.classname == "monster_dguard", sprintf("dguard off: the death guard AD's (%s, armed %g)",
	t0 = !E(dg)->vr_ag;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(E(dg)->classname, QSTR(57079, "monster_dguard"));
	}
	t0 = t0 && t1;
	// dg.classname, dg.vr_ag));
	QBUILTIN(qb::sprintf, QSTR(76546, "dguard off: the death guard AD's (%s, armed %g)"), E(dg)->classname.bits (), E(dg)->vr_ag);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_agrunt_repl_crossbow", "0");
	QBUILTIN(qb::cvar_set, QSTR(51375, "vr_agrunt_repl_crossbow"), QSTR(53525, "0"));
	// entity xb = VR_HUMT_Spawn(VR_HUM_V_CROSSBOW, at + hf * 160 + hr * 64);
	xb = qc::VR_HUMT_Spawn(G->FL_CLIENT_, (at + (hf * 160.0f)) + (hr * 64.0f));
	// cvar_set("vr_agrunt_repl_crossbow", "1");
	QBUILTIN(qb::cvar_set, QSTR(51375, "vr_agrunt_repl_crossbow"), QSTR(54853, "1"));
	// VR_Test_Check(!xb.vr_ag && xb.classname == "monster_dcrossbow", sprintf("crossbow off: the crossbow knight AD's (%s, armed %g)",
	t0 = !E(xb)->vr_ag;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(E(xb)->classname, QSTR(57078, "monster_dcrossbow"));
	}
	t0 = t0 && t1;
	// xb.classname, xb.vr_ag));
	QBUILTIN(qb::sprintf, QSTR(76547, "crossbow off: the crossbow knight AD's (%s, armed %g)"), E(xb)->classname.bits (), E(xb)->vr_ag);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity os = self;
	os = G->self.ofs ();
	// entity g1 = spawn();
	g1 = QBUILTINI(qb::spawn);
	// setorigin(g1, at - hf * 60);
	QBUILTIN(qb::setorigin, g1, at - (hf * 60.0f));
	// g1.weapon = WID_ROCKET_LAUNCHER;
	Ent (g1).set (&qfields::weapon, 10.0f);
	// self = g1;
	G->self = Ent (g1);
	// monster_vr_grunt();
	qc::monster_vr_grunt();
	// entity g2 = spawn();
	g2 = QBUILTINI(qb::spawn);
	// setorigin(g2, at - hf * 60 + hr * 60);
	QBUILTIN(qb::setorigin, g2, (at - (hf * 60.0f)) + (hr * 60.0f));
	// g2.weapon = WID_NAILGUN;
	Ent (g2).set (&qfields::weapon, 6.0f);
	// self = g2;
	G->self = Ent (g2);
	// monster_vr_enforcer();
	qc::monster_vr_enforcer();
	// self = os;
	G->self = Ent (os);
	// VR_Test_Check(g1.vr_hum_look == VR_AM_GRUNT * 16 + VR_HUM_CAT_EXPLOSIVE, sprintf("a grunt with a rocket launcher: look %g", g1.vr_hum_look));
	t0 = E(g1)->vr_hum_look == 1.0f;
	QBUILTIN(qb::sprintf, QSTR(76548, "a grunt with a rocket launcher: look %g"), E(g1)->vr_hum_look);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(g2.vr_hum_look == VR_AM_ENFORCER * 16 + VR_HUM_CAT_NAILS, sprintf("an enforcer with a nailgun: look %g", g2.vr_hum_look));
	t0 = E(g2)->vr_hum_look == 22.0f;
	QBUILTIN(qb::sprintf, QSTR(76549, "an enforcer with a nailgun: look %g"), E(g2)->vr_hum_look);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(g1.vr_wp_pack != world, "the rocket grunt wears a pack (its look the engine's from its wearer)");
	qc::VR_Test_Check(float(E(g1)->vr_wp_pack != G->world), QSTR(76550, "the rocket grunt wears a pack (its look the engine's from it..."));
	// entity g4 = spawn();
	g4 = QBUILTINI(qb::spawn);
	// setorigin(g4, at - hf * 120);
	QBUILTIN(qb::setorigin, g4, at - (hf * 120.0f));
	// g4.weapon = WID_ENFRIFLE;
	Ent (g4).set (&qfields::weapon, 16.0f);
	// self = g4;
	G->self = Ent (g4);
	// monster_vr_enforcer();
	qc::monster_vr_enforcer();
	// self = os;
	G->self = Ent (os);
	// VR_Test_Check(g4.vr_hum_look == VR_AM_ENFORCER * 16 + VR_HUM_CAT_ENERGY, sprintf("an enforcer with its laser rifle: look %g (want %g)",
	t0 = E(g4)->vr_hum_look == 18.0f;
	// g4.vr_hum_look, VR_AM_ENFORCER * 16 + VR_HUM_CAT_ENERGY));
	QBUILTIN(qb::sprintf, QSTR(76551, "an enforcer with its laser rifle: look %g (want %g)"), E(g4)->vr_hum_look, 18.0f);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity g3 = spawn();
	g3 = QBUILTINI(qb::spawn);
	// setorigin(g3, at - hf * 60 - hr * 60);
	QBUILTIN(qb::setorigin, g3, (at - (hf * 60.0f)) - (hr * 60.0f));
	// g3.weapon = WID_LIGHTNING;
	Ent (g3).set (&qfields::weapon, 11.0f);
	// self = g3;
	G->self = Ent (g3);
	// monster_vr_enforcer();
	qc::monster_vr_enforcer();
	// self.ammo_cells = 10;
	game::self ().set (&qfields::ammo_cells, 10.0f);
	// DropBackpack();
	qc::DropBackpack();
	// self = os;
	G->self = Ent (os);
	// entity pk = world;
	pk = G->world.ofs ();
	// entity it = nextent(world);
	it = QBUILTINI(qb::nextent, G->world);
	// while(it)
	for (;;)
	{
		frame.loop (1);
		if (!it) break;
		// if(it.model == "progs/backpack.mdl" && it.vr_monster_drop == time && vlen(it.origin - g3.origin) < 40)
		t0 = QCPP_SEQ(E(it)->model, QSTR(54033, "progs/backpack.mdl"));
		if (QI(t0))
		{
			t1 = E(it)->vr_monster_drop == G->time;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = qbi::vlen(E(it)->origin - E(g3)->origin) < 40.0f;
		}
		if (t0 && t1)
		{
			// pk = it;
			pk = it;
		}
		// it = nextent(it);
		it = QBUILTINI(qb::nextent, it);
	}
	// }
	// float wantPack = VR_AM_ENFORCER * 16 + VR_HUM_CAT_ENERGY + 4096;
	wantPack = 4114.0f;
	// VR_Test_Check(g3.vr_hum_look == VR_AM_ENFORCER * 16 + VR_HUM_CAT_ENERGY && pk != world && pk.vr_hum_look == wantPack,
	t1 = pk != G->world.ofs ();
	t0 = ((E(g3)->vr_hum_look == 18.0f) && t1) && E(pk)->vr_hum_look == wantPack;
	// sprintf("a thunderbolt enforcer's dropped pack: look %g (want %g; its body %g)", pk.vr_hum_look, wantPack, g3.vr_hum_look));
	QBUILTIN(qb::sprintf, QSTR(76553, "a thunderbolt enforcer's dropped pack: look %g (want %g; its..."), E(pk)->vr_hum_look, wantPack, E(g3)->vr_hum_look);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// localcmd(keep); // (the settings as they were)
	QBUILTIN(qb::localcmd, keep);
	// entity w = spawn();
	w = QBUILTINI(qb::spawn);
	// w.classname = "vr_humt_wait";
	Ent (w).set (&qfields::classname, game::Str (QSTR(76554, "vr_humt_wait")));
	// w.cnt = VR_HUMT_Looks() - 1; // (less the rocket soldier killed first: its corpse keeps its look, but it may be gibbed)
	t0 = qc::VR_HUMT_Looks() - 1.0f;
	Ent (w).set (&qfields::cnt, t0);
	// w.enemy = r;
	Ent (w).set (&qfields::enemy, Ent (r));
	// w.owner = p;
	Ent (w).set (&qfields::owner, Ent (p));
	// w.ltime = time + 3;
	Ent (w).set (&qfields::ltime, G->time + 3.0f);
	// w.think = VR_HUMT_ClientThink;
	Ent (w).set (&qfields::think, G->VR_HUMT_ClientThink);
	// w.nextthink = time;
	Ent (w).set (&qfields::nextthink, G->time);
	// };
}

// vr_humrepl_test.qc:229
void VR_HUM_LineupTurn (int, float, float, float turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_LineupTurn, 4);
	int e;
	// entity e = findflags(world, vr_humt_row, 1);
	e = QBUILTINI(qb::findflags, G->world, fld::vr_humt_row, 1.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// e.angles_y = anglemod(e.vr_humt_yaw + turn);
		QBUILTIN(qb::anglemod, E(e)->vr_humt_yaw + turn);
		QSETF(e, fld::angles_y, 839478, F(OFS_RETURN));
		// e.ideal_yaw = e.angles_y;
		Ent (e).set (&qfields::ideal_yaw, E(e)->angles.y);
		// e = findflags(e, vr_humt_row, 1);
		e = QBUILTINI(qb::findflags, e, fld::vr_humt_row, 1.0f);
	}
	// }
	// };
}

// vr_humrepl_test.qc:240
void VR_HUM_LineupKind (int p0, float p1, float p2, float p3)
{
	qcvm_t *const vm = qcvm;
	float *const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	qcpp_parm (qg, OFS_PARM2, p2);
	qcpp_parm (qg, OFS_PARM3, p3);
	QCCpp_EnterFn (vm, 24745);
	constexpr int l_e = 77503;
	constexpr int l_return = 1;
	constexpr int l_next = 77504;
	constexpr int l_w = 77505;
	constexpr int l_ternary = 77510;
	constexpr int l_ternary_77511 = 77511;
	constexpr int l_p = 77499;
	constexpr int l_fw = 77512;
	constexpr int l_rt = 77515;
	constexpr int l_os = 77518;
	constexpr int l_made = 77519;
	constexpr int l_i = 77520;
	constexpr int l_g = 77521;
	constexpr int l_kind = 77500;
	constexpr int l_opts = 77501;
	constexpr int l_ternary_77522 = 77522;
	constexpr int l_pk = 77523;
	constexpr int l_turn = 77502;
	// entity e = findflags(world, vr_humt_row, 1);
	QCPP_COUNT(4, 839490);
	I(g::parm0) = I(g::world);
	I(g::parm1) = I(g::vr_humt_row);
	F(g::parm2) = 1.0f;
	QCPP_BUILTIN(839493, 3, 304); // findflags
	QCPP_COUNT(1, 839494);
	I(l_e) = I(l_return);
	// while(e)
	for (;;)
	{
		QCPP_COUNT(1, 839495);
		if (!I(l_e)) break;
		// entity next = findflags(e, vr_humt_row, 1);
		QCPP_COUNT(4, 839496);
		I(g::parm0) = I(l_e);
		I(g::parm1) = I(g::vr_humt_row);
		F(g::parm2) = 1.0f;
		QCPP_BUILTIN(839499, 3, 304); // findflags
		QCPP_COUNT(3, 839500);
		I(l_next) = I(l_return);
		// VR_AGR_Unmake(e.vr_ag_prop);
		I(g::parm0) = QCPP_LOAD(I(l_e), fld::vr_ag_prop);
		QCPP_CALL(839502, 1, qct::VR_AGR_Unmake);
		// VR_AGR_Unmake(e.vr_ag_prop2);
		QCPP_COUNT(2, 839503);
		I(g::parm0) = QCPP_LOAD(I(l_e), fld::vr_ag_prop2);
		QCPP_CALL(839504, 1, qct::VR_AGR_Unmake);
		// if(e.vr_wp_pack)
		QCPP_COUNT(2, 839505);
		I(88023) = QCPP_LOAD(I(l_e), fld::vr_wp_pack);
		if (I(88023))
		{
			// remove(e.vr_wp_pack);
			QCPP_COUNT(2, 839507);
			I(g::parm0) = QCPP_LOAD(I(l_e), fld::vr_wp_pack);
			QCPP_BUILTIN(839508, 1, 14); // remove
		}
		// remove(e);
		QCPP_COUNT(2, 839509);
		I(g::parm0) = I(l_e);
		QCPP_BUILTIN(839510, 1, 14); // remove
		// e = next;
		QCPP_COUNT(2, 839511);
		I(l_e) = I(l_next);
	}
	// }
	// w[0] = WID_SHOTGUN;
	QCPP_COUNT(4, 839513);
	F(l_w) = 4.0f;
	// w[1] = WID_ROCKET_LAUNCHER;
	F(l_w + 1) = 10.0f;
	// w[2] = WID_LIGHTNING;
	F(l_w + 2) = 11.0f;
	// w[3] = VR_ADGun_Available() ? WID_ADPYRO : WID_FLAREGUN; // (without AD's data: the flare gun, flame too)
	QCPP_CALL(839516, 0, qct::VR_ADGun_Available);
	QCPP_COUNT(2, 839517);
	F(88023) = F(l_return) != 0.0f;
	if (I(88023))
	{
		QCPP_COUNT(2, 839519);
		F(l_ternary) = 26.0f;
	}
	else
	{
		QCPP_COUNT(1, 839521);
		F(l_ternary) = 30.0f;
	}
	QCPP_COUNT(2, 839522);
	I(l_w + 3) = I(l_ternary);
	// w[4] = VR_ADGun_Available() ? WID_ADFUMIGATOR : WID_SUPER_NAILGUN; // (... nails: as it is)
	QCPP_CALL(839523, 0, qct::VR_ADGun_Available);
	QCPP_COUNT(2, 839524);
	F(88023) = F(l_return) != 0.0f;
	if (I(88023))
	{
		QCPP_COUNT(2, 839526);
		F(l_ternary_77511) = 27.0f;
	}
	else
	{
		QCPP_COUNT(1, 839528);
		F(l_ternary_77511) = 7.0f;
	}
	QCPP_COUNT(4, 839529);
	I(l_w + 4) = I(l_ternary_77511);
	// makevectors([0, p.angles_y, 0]); // (its body's yaw: the view's in the tests' mock headset)
	I(88023) = QCPP_LOAD(I(l_p), fld::angles_y);
	QCPP_MULVF(g::parm0, 53614, 88023);
	QCPP_BUILTIN(839532, 1, 2); // makevectors
	// vector fw = v_forward; // (kept: each spawn makes its own vectors)
	QCPP_COUNT(5, 839533);
	QCPP_VSTORE(l_fw, g::v_forward);
	// vector rt = v_right;
	QCPP_VSTORE(l_rt, g::v_right);
	// entity os = self;
	I(l_os) = I(g::self);
	// float made = 0;
	F(l_made) = 0.0f;
	// for(i = 0; i < 5; i++)
	F(l_i) = 0.0f;
	for (;;)
	{
		QCPP_COUNT(2, 839538);
		F(88023) = F(l_i) < 5.0f;
		if (!I(88023)) break;
		// entity g = spawn();
		QCPP_COUNT(1, 839540);
		QCPP_BUILTIN(839540, 0, 13); // spawn
		QCPP_COUNT(11, 839541);
		I(l_g) = I(l_return);
		// setorigin(g, p.origin + fw * 170 + rt * (i - 2) * 64); // (64 apart: one's held-out gun arm clear of the next)
		QCPP_LOADV(88007, I(l_p), fld::origin);
		QCPP_MULVF(88010, l_fw, 24809);
		QCPP_VADD(88007, 88007, 88010);
		F(88023) = F(l_i) - 2.0f;
		QCPP_MULVF(88010, l_rt, 88023);
		QCPP_MULVF(88010, 88010, 623);
		QCPP_VADD(88007, 88007, 88010);
		I(g::parm0) = I(l_g);
		QCPP_VSTORE(g::parm1, 88007);
		QCPP_BUILTIN(839551, 2, 3); // setorigin
		// g.angles_y = vectoyaw(p.origin - g.origin);
		QCPP_COUNT(4, 839552);
		QCPP_LOADV(88007, I(l_p), fld::origin);
		QCPP_LOADV(88010, I(l_g), fld::origin);
		QCPP_VSUB(g::parm0, 88007, 88010);
		QCPP_BUILTIN(839555, 1, 12); // vectoyaw
		QCPP_COUNT(4, 839556);
		I(88023) = QCPP_ADDRESS(I(l_g), fld::angles_y, 839556);
		QCPP_STOREP(I(88023), I(l_return));
		// g.weapon = w[i];
		I(g::parm0) = I(l_i);
		QCPP_CALL(839559, 1, qct::ArrayGet_w);
		QCPP_COUNT(5, 839560);
		I(88023) = QCPP_ADDRESS(I(l_g), fld::weapon, 839560);
		QCPP_STOREP(I(88023), I(l_return));
		// self = g;
		I(g::self) = I(l_g);
		// VR_AM_Spawn(kind);
		I(g::parm0) = I(l_kind);
		QCPP_CALL(839564, 1, qct::VR_AM_Spawn);
		// self = os;
		QCPP_COUNT(11, 839565);
		I(g::self) = I(l_os);
		// g.vr_humt_row = 1;
		I(88023) = QCPP_ADDRESS(I(l_g), fld::vr_humt_row, 839566);
		QCPP_STOREP(I(88023), I(617));
		// g.vr_humt_yaw = g.angles_y;
		I(88023) = QCPP_LOAD(I(l_g), fld::angles_y);
		I(88024) = QCPP_ADDRESS(I(l_g), fld::vr_humt_yaw, 839569);
		QCPP_STOREP(I(88024), I(88023));
		// if((opts & 1) && g.vr_wp_pack)
		F(88023) = (float)((int)F(l_opts) & (int)F(617));
		F(88024) = F(88023) != 0.0f;
		I(88024) = QCPP_LOAD(I(l_g), fld::vr_wp_pack);
		F(88023) = F(88023) && F(88024);
		if (I(88023))
		{
			// remove(g.vr_wp_pack);
			QCPP_COUNT(2, 839576);
			I(g::parm0) = QCPP_LOAD(I(l_g), fld::vr_wp_pack);
			QCPP_BUILTIN(839577, 1, 14); // remove
			// g.vr_wp_pack = world;
			QCPP_COUNT(4, 839578);
			I(88023) = QCPP_ADDRESS(I(l_g), fld::vr_wp_pack, 839578);
			QCPP_STOREP(I(88023), I(g::world));
			// g.vr_wp_worn = 0;
			I(88023) = QCPP_ADDRESS(I(l_g), fld::vr_wp_worn, 839580);
			QCPP_STOREP(I(88023), I(616));
		}
		// if(opts & 2)
		QCPP_COUNT(3, 839582);
		F(88023) = (float)((int)F(l_opts) & (int)F(618));
		F(88023) = F(88023) != 0.0f;
		if (I(88023))
		{
			// VR_AgArmor_Give(g, 0, 0);
			QCPP_COUNT(4, 839585);
			I(g::parm0) = I(l_g);
			F(g::parm1) = 0.0f;
			F(g::parm2) = 0.0f;
			QCPP_CALL(839588, 3, qct::VR_AgArmor_Give);
		}
		// if(opts & 4)
		QCPP_COUNT(3, 839589);
		F(88023) = (float)((int)F(l_opts) & (int)F(619));
		F(88023) = F(88023) != 0.0f;
		if (I(88023))
		{
			// if(g.vr_ag_prop) { g.vr_ag_prop.alpha = 0.001; } // (drawn not at all: ENTALPHA_ZERO; held as before)
			QCPP_COUNT(2, 839592);
			I(88023) = QCPP_LOAD(I(l_g), fld::vr_ag_prop);
			if (I(88023))
			{
				QCPP_COUNT(3, 839594);
				I(88023) = QCPP_LOAD(I(l_g), fld::vr_ag_prop);
				I(88024) = QCPP_ADDRESS(I(88023), fld::alpha, 839595);
				QCPP_STOREP(I(88024), I(54186));
			}
			// if(g.vr_ag_prop2) { g.vr_ag_prop2.alpha = 0.001; }
			QCPP_COUNT(2, 839597);
			I(88023) = QCPP_LOAD(I(l_g), fld::vr_ag_prop2);
			if (I(88023))
			{
				QCPP_COUNT(3, 839599);
				I(88023) = QCPP_LOAD(I(l_g), fld::vr_ag_prop2);
				I(88024) = QCPP_ADDRESS(I(88023), fld::alpha, 839600);
				QCPP_STOREP(I(88024), I(54186));
			}
			// made = made + (g.vr_ag ? 1 : 0);
		}
		QCPP_COUNT(3, 839602);
		I(88023) = QCPP_LOAD(I(l_g), fld::vr_ag);
		F(88023) = F(88023) != 0.0f;
		if (I(88023))
		{
			QCPP_COUNT(2, 839605);
			F(l_ternary_77522) = 1.0f;
		}
		else
		{
			QCPP_COUNT(1, 839607);
			F(l_ternary_77522) = 0.0f;
		}
		QCPP_COUNT(8, 839608);
		F(l_made) = F(l_made) + F(l_ternary_77522);
		// bprint(sprintf("humlineup: %g at %v (you %v), armed %g, look %g\n", i, g.origin, p.origin, g.vr_ag, g.vr_hum_look));
		QCPP_LOADV(g::parm2, I(l_g), fld::origin);
		QCPP_LOADV(g::parm3, I(l_p), fld::origin);
		I(g::parm4) = QCPP_LOAD(I(l_g), fld::vr_ag);
		I(g::parm5) = QCPP_LOAD(I(l_g), fld::vr_hum_look);
		I(g::parm0) = PR_SetEngineString ("humlineup: %g at %v (you %v), armed %g, look %g\n");
		I(g::parm1) = I(l_i);
		QCPP_BUILTIN(839615, 6, 65); // sprintf
		QCPP_COUNT(2, 839616);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(839617, 1, 21); // bprint
		// }
		QCPP_COUNT(2, 839618);
		F(l_i) = F(l_i) + 1.0f;
	}
	// if(opts & 8)
	QCPP_COUNT(3, 839620);
	F(88023) = (float)((int)F(l_opts) & (int)F(620));
	F(88023) = F(88023) != 0.0f;
	if (I(88023))
	{
		// precache_model("progs/backpack.mdl");
		QCPP_COUNT(2, 839623);
		I(g::parm0) = QSTR(54033, "progs/backpack.mdl");
		QCPP_BUILTIN(839624, 1, 19); // precache_model
		// entity pk = spawn();
		QCPP_COUNT(1, 839625);
		QCPP_BUILTIN(839625, 0, 13); // spawn
		QCPP_COUNT(6, 839626);
		I(l_pk) = I(l_return);
		// pk.classname = "vr_humt_pack";
		I(88023) = QCPP_ADDRESS(I(l_pk), fld::classname, 839627);
		QCPP_STOREP(I(88023), I(76557)); // "vr_humt_pack"
		// setmodel(pk, "progs/backpack.mdl");
		I(g::parm0) = I(l_pk);
		I(g::parm1) = QSTR(54033, "progs/backpack.mdl");
		QCPP_BUILTIN(839631, 2, 4); // setmodel
		// pk.vr_ag_kind = kind;
		QCPP_COUNT(4, 839632);
		I(88023) = QCPP_ADDRESS(I(l_pk), fld::vr_ag_kind, 839632);
		QCPP_STOREP(I(88023), I(l_kind));
		// VR_WP_Size(pk);
		I(g::parm0) = I(l_pk);
		QCPP_CALL(839635, 1, qct::VR_WP_Size);
		// pk.solid = SOLID_NOT;
		QCPP_COUNT(13, 839636);
		I(88023) = QCPP_ADDRESS(I(l_pk), fld::solid, 839636);
		QCPP_STOREP(I(88023), I(616));
		// pk.movetype = MOVETYPE_NONE;
		I(88023) = QCPP_ADDRESS(I(l_pk), fld::movetype, 839638);
		QCPP_STOREP(I(88023), I(616));
		// setorigin(pk, p.origin + fw * 110 + rt * 96 - '0 0 8'); // (before the row's right half: in a flat view's field too)
		QCPP_LOADV(88007, I(l_p), fld::origin);
		QCPP_MULVF(88010, l_fw, 23730);
		QCPP_VADD(88007, 88007, 88010);
		QCPP_MULVF(88010, l_rt, 1263);
		QCPP_VADD(88007, 88007, 88010);
		QCPP_VSUB(88007, 88007, 54943);
		I(g::parm0) = I(l_pk);
		QCPP_VSTORE(g::parm1, 88007);
		QCPP_BUILTIN(839648, 2, 3); // setorigin
		// pk.angles_y = vectoyaw(p.origin - pk.origin) + 180; // (its back to you: the side a wearer shows)
		QCPP_COUNT(4, 839649);
		QCPP_LOADV(88007, I(l_p), fld::origin);
		QCPP_LOADV(88010, I(l_pk), fld::origin);
		QCPP_VSUB(g::parm0, 88007, 88010);
		QCPP_BUILTIN(839652, 1, 12); // vectoyaw
		QCPP_COUNT(16, 839653);
		F(88023) = F(l_return) + 180.0f;
		I(88024) = QCPP_ADDRESS(I(l_pk), fld::angles_y, 839654);
		QCPP_STOREP(I(88024), I(88023));
		// pk.vr_humt_yaw = pk.angles_y;
		I(88023) = QCPP_LOAD(I(l_pk), fld::angles_y);
		I(88024) = QCPP_ADDRESS(I(l_pk), fld::vr_humt_yaw, 839657);
		QCPP_STOREP(I(88024), I(88023));
		// pk.vr_hum_look = kind * 16 + VR_HUM_CAT_EXPLOSIVE + 4096; // (its own look: a worn pack's, its wearer's + 4096)
		F(88023) = F(l_kind) * 16.0f;
		F(88023) = F(88023) + F(g::VR_HUM_CAT_EXPLOSIVE_);
		F(88023) = F(88023) + 4096.0f;
		I(88024) = QCPP_ADDRESS(I(l_pk), fld::vr_hum_look, 839662);
		QCPP_STOREP(I(88024), I(88023));
		// pk.vr_humt_row = 1;
		I(88023) = QCPP_ADDRESS(I(l_pk), fld::vr_humt_row, 839664);
		QCPP_STOREP(I(88023), I(617));
		// bprint(sprintf("humlineup: a pack on its stand at %v\n", pk.origin));
		QCPP_LOADV(g::parm1, I(l_pk), fld::origin);
		I(g::parm0) = PR_SetEngineString ("humlineup: a pack on its stand at %v\n");
		QCPP_BUILTIN(839668, 2, 65); // sprintf
		QCPP_COUNT(2, 839669);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(839670, 1, 21); // bprint
	}
	// if(opts & 16)
	QCPP_COUNT(3, 839671);
	F(88023) = (float)((int)F(l_opts) & (int)F(621));
	F(88023) = F(88023) != 0.0f;
	if (I(88023))
	{
		// VR_HUM_LineupTurn(p, kind, opts, turn);
		QCPP_COUNT(5, 839674);
		I(g::parm0) = I(l_p);
		I(g::parm1) = I(l_kind);
		I(g::parm2) = I(l_opts);
		I(g::parm3) = I(l_turn);
		QCPP_CALL(839678, 4, qct::VR_HUM_LineupTurn);
	}
	// bprint(sprintf("humlineup: row %g: %g made\n", kind, made));
	QCPP_COUNT(4, 839679);
	I(g::parm0) = PR_SetEngineString ("humlineup: row %g: %g made\n");
	I(g::parm1) = I(l_kind);
	I(g::parm2) = I(l_made);
	QCPP_BUILTIN(839682, 3, 65); // sprintf
	QCPP_COUNT(2, 839683);
	I(g::parm0) = I(l_return);
	QCPP_BUILTIN(839684, 1, 21); // bprint
	// };
	QCPP_COUNT(1, 839685);
	QCPP_RETURN(0, 839685); return;
}

// vr_humrepl_test.qc:320
void VR_HUM_Lineup (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Lineup, 2);
	// VR_HUM_LineupKind(p, rint(cvar_hget(cvarh_scratch1)), 0, 0);
	F(OFS_RETURN) = qbi::rint(qbi::cvar_hget(G->cvarh_scratch1));
	qc::VR_HUM_LineupKind(p, F(OFS_RETURN), 0.0f, 0.0f);
	// };
}

// vr_humrepl_test.qc:325
void VR_HUM_CensusNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_CensusNow, 4);
	float armed, left, ternary, v, ternary_77504, t0, t1;
	int e;
	// float armed = 0;
	armed = 0.0f;
	// float left = 0;
	left = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// armed = armed + ((e.vr_ag && (e.flags & FL_MONSTER)) ? 1 : 0);
		t0 = E(e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		armed = armed + ternary;
		// for(v = 1; v < VR_HUM_V_COUNT; v++)
		v = 1.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(v < G->MOVETYPE_BOUNCE_)) break;
			// left = left + (e.classname == VR_HUM_ClassName(v) ? 1 : 0);
			t0 = E(e)->classname.bits ();
			t0 = QCPP_SEQ(QI(t0), qc::VR_HUM_ClassName(v));
			if (QI(t0))
			{
				ternary_77504 = 1.0f;
			}
			else
			{
				ternary_77504 = 0.0f;
			}
			left = left + ternary_77504;
			// }
			v = v + 1.0f;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// bprint(sprintf("humcensus: %s monsters %g armed %g variants %g left %g\n", mapname, total_monsters, armed, vr_hum_made, left));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76560, "humcensus: %s monsters %g armed %g variants %g left %g\n"), G->mapname, G->total_monsters, armed, G->vr_hum_made, left));
	// bprint("humcensus: done\n");
	QBUILTIN(qb::bprint, QSTR(76561, "humcensus: done\n"));
	// };
}

// vr_humrepl_test.qc:346
void VR_HUM_CensusThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_CensusThink, 4);
	const Ent self = game::self ();
	// if(!VR_Player() && time < self.ltime)
	if (QCPP_ENOT(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"))) && G->time < self->ltime)
	{
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// if(self.cnt < 3) // (three frames more: its client's sign-on done, the lines reach its console)
	if (self->cnt < 3.0f)
	{
		// self.cnt = self.cnt + 1;
		self.set (&qfields::cnt, self->cnt + 1.0f);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// VR_HUM_CensusNow();
	qc::VR_HUM_CensusNow();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_humrepl_test.qc:363
void VR_HUM_Census ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Census, 1);
	int w;
	// entity w = spawn();
	w = QBUILTINI(qb::spawn);
	// w.classname = "vr_humt_census";
	Ent (w).set (&qfields::classname, game::Str (QSTR(76562, "vr_humt_census")));
	// w.ltime = time + 10;
	Ent (w).set (&qfields::ltime, G->time + 10.0f);
	// w.think = VR_HUM_CensusThink;
	Ent (w).set (&qfields::think, G->VR_HUM_CensusThink);
	// w.nextthink = time;
	Ent (w).set (&qfields::nextthink, G->time);
	// };
}

// vr_humrepl_test.qc:379
int VR_HUMO_Ours (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMO_Ours, 4);
	// if(k == 1 || k == 7) { return "progs/vrknight.mdl"; }
	if ((k == 1.0f) || (k == 7.0f))
	{
		return QSTR(57934, "progs/vrknight.mdl");
	}
	// if(k == 9) { return "progs/vrenforcer.mdl"; }
	if (k == 9.0f)
	{
		return QSTR(57901, "progs/vrenforcer.mdl");
	}
	// if(k == 11) { return "progs/vrgrunt.mdl"; }
	if (k == 11.0f)
	{
		return QSTR(57967, "progs/vrgrunt.mdl");
	}
	// return "progs/vrhknight.mdl";
	return QSTR(57945, "progs/vrhknight.mdl");
}

// vr_humrepl_test.qc:387
int VR_HUMO_Theirs (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMO_Theirs, 2);
	// if(k == 0) { return "progs/mon_dknight.mdl"; }
	if (k == 0.0f)
	{
		return QSTR(68453, "progs/mon_dknight.mdl");
	}
	// if(k == 1) { return "progs/mon_dguard.mdl"; }
	if (k == 1.0f)
	{
		return QSTR(68951, "progs/mon_dguard.mdl");
	}
	// if(k == 2) { return "progs/mon_dguardq.mdl"; }
	if (k == 2.0f)
	{
		return QSTR(68960, "progs/mon_dguardq.mdl");
	}
	// if(k == 3) { return "progs/mon_dsergeant.mdl"; }
	if (k == 3.0f)
	{
		return QSTR(69011, "progs/mon_dsergeant.mdl");
	}
	// if(k == 4) { return "progs/mon_dfury.mdl"; }
	if (k == 4.0f)
	{
		return QSTR(68935, "progs/mon_dfury.mdl");
	}
	// if(k == 5) { return "progs/mon_dlord.mdl"; }
	if (k == 5.0f)
	{
		return QSTR(68977, "progs/mon_dlord.mdl");
	}
	// if(k == 6) { return "progs/mon_hknight.mdl"; }
	if (k == 6.0f)
	{
		return QSTR(68581, "progs/mon_hknight.mdl");
	}
	// if(k == 7) { return "progs/mon_zombiek.mdl"; }
	if (k == 7.0f)
	{
		return QSTR(69696, "progs/mon_zombiek.mdl");
	}
	// if(k == 8) { return "progs/mon_justice.mdl"; }
	if (k == 8.0f)
	{
		return QSTR(70299, "progs/mon_justice.mdl");
	}
	// if(k == 9) { return "progs/mon_centurion.mdl"; }
	if (k == 9.0f)
	{
		return QSTR(68883, "progs/mon_centurion.mdl");
	}
	// if(k == 10) { return "progs/mon_judge.mdl"; }
	if (k == 10.0f)
	{
		return QSTR(70272, "progs/mon_judge.mdl");
	}
	// return "progs/mon_skullwiz.mdl";
	return QSTR(69532, "progs/mon_skullwiz.mdl");
}

// vr_humrepl_test.qc:403
int VR_HUMO_Prop (int m, glm::vec3 at, float yaw, float a)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMO_Prop, 1);
	int e;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = "vr_humo_prop";
	Ent (e).set (&qfields::classname, game::Str (QSTR(76563, "vr_humo_prop")));
	// e.vr_humo_prop = 1;
	Ent (e).set (&qfields::vr_humo_prop, 1.0f);
	// precache_model(m);
	QBUILTIN(qb::precache_model, m);
	// setmodel(e, m);
	QBUILTIN(qb::setmodel, e, m);
	// setorigin(e, at);
	QBUILTIN(qb::setorigin, e, at);
	// e.solid = SOLID_NOT;
	Ent (e).set (&qfields::solid, 0.0f);
	// e.movetype = MOVETYPE_NONE;
	Ent (e).set (&qfields::movetype, 0.0f);
	// e.frame = 0;
	Ent (e).set (&qfields::frame, 0.0f);
	// e.angles_y = yaw;
	QSETF(e, fld::angles_y, 839848, yaw);
	// e.alpha = a;
	Ent (e).set (&qfields::alpha, a);
	// return e;
	return e;
}

// vr_humrepl_test.qc:419
void VR_HUM_Overlay (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Overlay, 4);
	float k, far_, ternary, gap, ternary_77514, face;
	int e, next, ours, theirs;
	glm::vec3 fw, rt, mid;
	// entity e = findflags(world, vr_humo_prop, 1);
	e = QBUILTINI(qb::findflags, G->world, fld::vr_humo_prop, 1.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next = findflags(e, vr_humo_prop, 1);
		next = QBUILTINI(qb::findflags, e, fld::vr_humo_prop, 1.0f);
		// remove(e);
		QBUILTIN(qb::remove, e);
		// e = next;
		e = next;
	}
	// }
	// float k = rint(cvar_hget(cvarh_scratch1));
	k = qbi::rint(qbi::cvar_hget(G->cvarh_scratch1));
	// if(k < 0 || k >= VR_HUMO_COUNT)
	if ((k < 0.0f) || (k >= G->IID_EMPATHY_SHIELDS_))
	{
		// bprint(sprintf("humoverlay: no pair %g (0..%g)\n", k, VR_HUMO_COUNT - 1));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76564, "humoverlay: no pair %g (0..%g)\n"), k, 11.0f));
		// return;
		return;
	}
	// string ours = VR_HUMO_Ours(k);
	ours = qc::VR_HUMO_Ours(k);
	// string theirs = VR_HUMO_Theirs(k);
	theirs = qc::VR_HUMO_Theirs(k);
	// makevectors([0, p.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// vector fw = v_forward;
	fw = G->v_forward;
	// vector rt = v_right;
	rt = G->v_right;
	// float far = k == 10 ? 210 : 140; // (the judicator twice our height)
	if (k == 10.0f)
	{
		ternary = 210.0f;
	}
	else
	{
		ternary = 140.0f;
	}
	far_ = ternary;
	// float gap = k == 10 ? 80 : 50;
	if (k == 10.0f)
	{
		ternary_77514 = 80.0f;
	}
	else
	{
		ternary_77514 = 50.0f;
	}
	gap = ternary_77514;
	// vector mid = p.origin + fw * far;
	mid = E(p)->origin + (fw * far_);
	// float face = vectoyaw(p.origin - mid);
	face = QBUILTINF(qb::vectoyaw, E(p)->origin - mid);
	// VR_HUMO_Prop(ours, mid - rt * gap * 1.5, face, 0);
	qc::VR_HUMO_Prop(ours, mid - ((rt * gap) * 1.5f), face, 0.0f);
	// VR_HUMO_Prop(ours, mid - rt * gap * 0.5, face, 0);
	qc::VR_HUMO_Prop(ours, mid - ((rt * gap) * 0.5f), face, 0.0f);
	// VR_HUMO_Prop(theirs, mid - rt * gap * 0.5, face, 0.45);
	qc::VR_HUMO_Prop(theirs, mid - ((rt * gap) * 0.5f), face, 0.449999988f);
	// VR_HUMO_Prop(theirs, mid + rt * gap * 0.5, face, 0);
	qc::VR_HUMO_Prop(theirs, mid + ((rt * gap) * 0.5f), face, 0.0f);
	// VR_HUMO_Prop(ours, mid + rt * gap * 1.5, face + 90, 0);
	qc::VR_HUMO_Prop(ours, mid + ((rt * gap) * 1.5f), face + 90.0f, 0.0f);
	// VR_HUMO_Prop(theirs, mid + rt * gap * 1.5, face + 90, 0.45);
	qc::VR_HUMO_Prop(theirs, mid + ((rt * gap) * 1.5f), face + 90.0f, 0.449999988f);
	// bprint(sprintf("humoverlay: pair %g: %s %s\n", k, ours, theirs));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76565, "humoverlay: pair %g: %s %s\n"), k, ours, theirs));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_w ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_w (F(OFS_PARM0));
}
void VR_HUMT_Used ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUMT_Used ();
	QCPP_DONEG();
}
void VR_HUMT_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HUMT_Spawn (F(OFS_PARM0), QV(OFS_PARM1));
}
void VR_HUMT_Cat ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HUMT_Cat (F(OFS_PARM0));
}
void VR_HUMT_Looks ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HUMT_Looks ();
}
void VR_HUMT_ClientThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUMT_ClientThink ();
	QCPP_DONEG();
}
void VR_HUM_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_Test (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HUM_LineupTurn ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_LineupTurn (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_HUM_LineupKind ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_LineupKind (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_HUM_Lineup ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_Lineup (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HUM_CensusNow ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_CensusNow ();
	QCPP_DONEG();
}
void VR_HUM_CensusThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_CensusThink ();
	QCPP_DONEG();
}
void VR_HUM_Census ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_Census ();
	QCPP_DONEG();
}
void VR_HUMO_Ours ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HUMO_Ours (F(OFS_PARM0));
}
void VR_HUMO_Theirs ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HUMO_Theirs (F(OFS_PARM0));
}
void VR_HUMO_Prop ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HUMO_Prop (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_HUM_Overlay ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_Overlay (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
