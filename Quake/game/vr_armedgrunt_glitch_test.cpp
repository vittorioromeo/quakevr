// vr_armedgrunt_glitch_test.cpp -- the game code of QuakeC's vr_armedgrunt_glitch_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_glitch_test.h"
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
constexpr int flags = 76;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGG_Set = 20897;
constexpr int VR_AGG_TargetPain = 20898;
constexpr int VR_AGG_TargetDie = 20899;
constexpr int VR_AGG_Target = 20900;
constexpr int VR_AGG_State = 20901;
constexpr int VR_AGG_CloseEnd = 20902;
constexpr int VR_AGG_Close = 20903;
constexpr int VR_AGG_Next = 20904;
constexpr int VR_AGTest_Glitch = 20905;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm agglitch_close_all_gun_frames_g {72713}; // "agglitch close: all: gun frames %g, up worst %.1f deg, ov..."
constexpr game::StrImm agglitch_close_s_gun_frames_g {72705}; // "agglitch close: %s: gun frames %g, up worst %.1f deg, ove..."
constexpr game::StrImm agglitch_done {72717}; // "agglitch: done"
constexpr game::StrImm agglitch_shots_g_g_turned_onto {72716}; // "agglitch: shots %g, %g turned onto their gun's drawn line..."
constexpr game::StrImm agglitch_subject_g_s {72710}; // "agglitch: subject %g: %s"
constexpr game::StrImm aim {72701}; // "aim"
constexpr game::StrImm carry {72702}; // "carry"
constexpr game::StrImm close {72707}; // "close "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fire {55238}; // "fire"
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm pain {72475}; // "pain"
constexpr game::StrImm parry {53815}; // "parry"
constexpr game::StrImm parry_raised_g_shoving_g_disarms {72706}; // ", parry raised %g, shoving %g, disarms %g"
constexpr game::StrImm pickup {53914}; // "pickup"
constexpr game::StrImm punch_g {72698}; // "punch %g"
constexpr game::StrImm qmark {55948}; // "?"
constexpr game::StrImm reload {54733}; // "reload"
constexpr game::StrImm run {70903}; // "run"
constexpr game::StrImm s {72704}; // "+%s"
constexpr game::StrImm s_s_s {72703}; // "%s %s%s"
constexpr game::StrImm saw_thrust {72700}; // "saw thrust"
constexpr game::StrImm shove {54550}; // "shove"
constexpr game::StrImm swing_g {72699}; // "swing %g"
constexpr game::StrImm the_glitch_finder {72712}; // "the glitch finder"
constexpr game::StrImm the_glitch_finder_s_target {72697}; // "the glitch finder's target"
constexpr game::StrImm vr_agarms_cost_nl {72714}; // "vr_agarms_cost\n"
constexpr game::StrImm vr_agg_target {72696}; // "vr_agg_target"
constexpr game::StrImm vr_agglitch_ent {72709}; // "vr_agglitch_ent"
constexpr game::StrImm vr_agglitch_report_agglitch_nl {72715}; // "vr_agglitch_report agglitch\n"
constexpr game::StrImm vr_agglitch_state {72711}; // "vr_agglitch_state"
constexpr game::StrImm vr_agglitch_subject {72708}; // "vr_agglitch_subject"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_glitch_test.qc:49
float VR_AGG_Set (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Set);
	// vr_agt_weapon2 = 0;
	G->vr_agt_weapon2 = 0.0f;
	// if(s == 0) { return -1; }
	if (s == 0.0f)
	{
		return -1.0f;
	}
	// if(s == 1) { return WID_SWORD; }
	if (s == 1.0f)
	{
		return 13.0f;
	}
	// if(s == 2) { return WID_AXE; }
	if (s == 2.0f)
	{
		return 2.0f;
	}
	// if(s == 3) { return WID_SHOTGUN; }
	if (s == 3.0f)
	{
		return 4.0f;
	}
	// if(s == 4) { return WID_SUPER_SHOTGUN; }
	if (s == 4.0f)
	{
		return 5.0f;
	}
	// if(s == 5) { return WID_NAILGUN; }
	if (s == 5.0f)
	{
		return 6.0f;
	}
	// if(s == 6) { return WID_ROCKET_LAUNCHER; }
	if (s == 6.0f)
	{
		return 10.0f;
	}
	// if(s == 7) { return WID_LIGHTNING; }
	if (s == 7.0f)
	{
		return 11.0f;
	}
	// if(s == 8) { return WID_CHAINSAW; }
	if (s == 8.0f)
	{
		return 14.0f;
	}
	// if(s == 9) { vr_agt_weapon2 = WID_SHOTGUN; return WID_SHOTGUN; }
	if (s == 9.0f)
	{
		G->vr_agt_weapon2 = 4.0f;
		return 4.0f;
	}
	// if(s == 10) { vr_agt_weapon2 = WID_AXE; return WID_AXE; }
	if (s == 10.0f)
	{
		G->vr_agt_weapon2 = 2.0f;
		return 2.0f;
	}
	// if(s == 11) { return WID_MJOLNIR; }
	if (s == 11.0f)
	{
		return 3.0f;
	}
	// return WID_NAILPISTOL; // (archive/ROUND22.md, "Armed humanoids' shoulders": run with a nail pistol, its arm by the torso)
	return 29.0f;
}

// vr_armedgrunt_glitch_test.qc:66
void VR_AGG_TargetPain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::VR_AGG_TargetPain);
	// void(entity attacker, float damage) VR_AGG_TargetPain = { self.health = 100000; };
	self.set (&qfields::health, 100000.0f);
}

// vr_armedgrunt_glitch_test.qc:67
void VR_AGG_TargetDie (Ent self)
{
	const FnFrame frame (fnum::VR_AGG_TargetDie);
	// void() VR_AGG_TargetDie = { self.health = 100000; };
	self.set (&qfields::health, 100000.0f);
}

// vr_armedgrunt_glitch_test.qc:70
Ent VR_AGG_Target ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Target);
	// if(!vr_agg_tgt)
	if (!G->vr_agg_tgt)
	{
		// vr_agg_tgt = spawn();
		G->vr_agg_tgt = Ent (bi::spawn ().ofs ());
		// vr_agg_tgt.classname = "vr_agg_target";
		G->vr_agg_tgt.set (&qfields::classname, qstr::vr_agg_target);
		// vr_agg_tgt.netname = "the glitch finder's target";
		G->vr_agg_tgt.set (&qfields::netname, qstr::the_glitch_finder_s_target);
		// vr_agg_tgt.solid = SOLID_BBOX;
		G->vr_agg_tgt.set (&qfields::solid, G->VR_ATT_DAGGER_);
		// vr_agg_tgt.movetype = MOVETYPE_NONE;
		G->vr_agg_tgt.set (&qfields::movetype, 0.0f);
		// vr_agg_tgt.takedamage = DAMAGE_AIM;
		G->vr_agg_tgt.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// vr_agg_tgt.th_pain = VR_AGG_TargetPain;
		G->vr_agg_tgt.set (&qfields::th_pain, G->VR_AGG_TargetPain);
		// vr_agg_tgt.th_die = VR_AGG_TargetDie;
		G->vr_agg_tgt.set (&qfields::th_die, G->VR_AGG_TargetDie);
		// vr_agg_tgt.view_ofs = '0 0 22';
		G->vr_agg_tgt.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
		// setsize(vr_agg_tgt, '-16 -16 -24', '16 16 32');
		bi::setsize (G->vr_agg_tgt, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	}
	// vr_agg_tgt.health = 100000;
	G->vr_agg_tgt.set (&qfields::health, 100000.0f);
	// return vr_agg_tgt;
	return G->vr_agg_tgt;
}

// vr_armedgrunt_glitch_test.qc:89
Str VR_AGG_State (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_State);
	float rlt, t0;
	// if(g.vr_ag_act == VR_AGP_PUNCH) { return sprintf("punch %g", g.vr_ag_act_kind); }
	if (E (g_)->vr_ag_act == G->TRUE_)
	{
		return bi::sprintf (qstr::punch_g, E (g_)->vr_ag_act_kind);
	}
	// if(g.vr_ag_act == VR_AGP_SWING) { return sprintf("swing %g", g.vr_ag_act_kind); }
	if (E (g_)->vr_ag_act == G->VR_ATT_DAGGER_)
	{
		return bi::sprintf (qstr::swing_g, E (g_)->vr_ag_act_kind);
	}
	// if(g.vr_ag_act == VR_AGP_SAW) { return "saw thrust"; }
	if (E (g_)->vr_ag_act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::saw_thrust;
	}
	// if(time < vr_agg_pain) { return "pain"; }
	if (G->time < G->vr_agg_pain)
	{
		return qstr::pain;
	}
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// if((vr_agg_knocked && !g.vr_ag_prop) || (g.frame >= vr_am_f_take && g.frame < vr_am_f_take + vr_am_n_take * 2)) { return "pickup"; }
	t0 = G->vr_agg_knocked != 0.0f;
	if (QI (t0))
	{
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
	}
	if ((G->vr_agg_knocked && t0) ||
	    (E (g_)->frame >= G->vr_am_f_take && E (g_)->frame < (G->vr_am_f_take + (G->vr_am_n_take * 2.0f))))
	{
		return qstr::pickup;
	}
	// float rlt = max(0.1, cvar_hget(cvarh_vr_agrunt_reload_time));
	rlt = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_agrunt_reload_time));
	// if(g.vr_agp_rl_at > 0 && time - g.vr_agp_rl_at <= rlt) { return "reload"; }
	if (E (g_)->vr_agp_rl_at > 0.0f && (G->time - E (g_)->vr_agp_rl_at) <= rlt)
	{
		return qstr::reload;
	}
	// if(g.vr_ag_kick_at > 0 && time - g.vr_ag_kick_at < 0.25) { return "fire"; }
	if (E (g_)->vr_ag_kick_at > 0.0f && (G->time - E (g_)->vr_ag_kick_at) < 0.25f)
	{
		return qstr::fire;
	}
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// if(g.frame >= vr_am_f_run && g.frame < vr_am_f_run + 8) { return "run"; }
	if (E (g_)->frame >= G->vr_am_f_run && E (g_)->frame < (G->vr_am_f_run + 8.0f))
	{
		return qstr::run;
	}
	// if(g.vr_ag_aim != '0 0 0') { return "aim"; }
	if (qvne (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return qstr::aim;
	}
	// return "carry";
	return qstr::carry;
}

// vr_armedgrunt_glitch_test.qc:107
void VR_AGG_CloseEnd (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_CloseEnd);
	float dis, ternary, t0, t1;
	int sub, ternary_77503, ternary_77504, ternary_77505;
	// if(!vr_agg_closed)
	if (!QI (G->vr_agg_closed))
	{
		// return;
		return;
	}
	// vr_agg_closed = 0;
	G->vr_agg_closed = 0.0f;
	// float dis = g ? g.vr_ag_disarms - vr_agg_cdis : 0;
	if (g_)
	{
		ternary = E (g_)->vr_ag_disarms - G->vr_agg_cdis;
	}
	else
	{
		ternary = 0.0f;
	}
	dis = ternary;
	// string sub = g ? sprintf("%s %s%s", VR_AM_UiKindName(g.vr_ag_kind), g.vr_ag_prop ? g.vr_ag_prop.netname : "fists",
	if (g_)
	{
		I (OFS_RETURN) = qc::VR_AM_UiKindName (E (g_)->vr_ag_kind).id ();
		t1 = F (OFS_RETURN);
		if (E (g_)->vr_ag_prop)
		{
			ternary_77503 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77503 = qstr::fists.id ();
			// g.vr_ag_prop2 ? sprintf("+%s", g.vr_ag_prop2.netname) : "") : "?";
		}
		if (E (g_)->vr_ag_prop2)
		{
			t0 = bi::sprintf (qstr::s, E (E (g_)->vr_ag_prop2)->netname.bits ()).bits ();
			ternary_77504 = QI (t0);
		}
		else
		{
			ternary_77504 = qstr::empty.id ();
		}
		t0 = bi::sprintf (qstr::s_s_s, t1, ternary_77503, ternary_77504).bits ();
		ternary_77505 = QI (t0);
	}
	else
	{
		ternary_77505 = qstr::qmark.id ();
	}
	sub = ternary_77505;
	// sub, vr_agg_cn, vr_agg_cup, vr_agg_cup45, vr_agg_chead),
	bi::sprintf (qstr::agglitch_close_s_gun_frames_g, sub, G->vr_agg_cn, G->vr_agg_cup, G->vr_agg_cup45, G->vr_agg_chead);
	// sprintf(", parry raised %g, shoving %g, disarms %g", vr_agg_cpar, vr_agg_cshove, dis)));
	t0 = F (OFS_RETURN);
	bi::sprintf (qstr::parry_raised_g_shoving_g_disarms, G->vr_agg_cpar, G->vr_agg_cshove, dis);
	qc::VR_AGT_Print (Str (QI (bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).bits ())));
	// vr_agg_tn = vr_agg_tn + vr_agg_cn;
	G->vr_agg_tn = G->vr_agg_tn + G->vr_agg_cn;
	// vr_agg_tup45 = vr_agg_tup45 + vr_agg_cup45;
	G->vr_agg_tup45 = G->vr_agg_tup45 + G->vr_agg_cup45;
	// vr_agg_thead = vr_agg_thead + vr_agg_chead;
	G->vr_agg_thead = G->vr_agg_thead + G->vr_agg_chead;
	// vr_agg_tpar = vr_agg_tpar + vr_agg_cpar;
	G->vr_agg_tpar = G->vr_agg_tpar + G->vr_agg_cpar;
	// vr_agg_tdis = vr_agg_tdis + dis;
	G->vr_agg_tdis = G->vr_agg_tdis + dis;
	// vr_agg_tup = max(vr_agg_tup, vr_agg_cup);
	G->vr_agg_tup = qbi::max_ (G->vr_agg_tup, G->vr_agg_cup);
	// };
}

// vr_armedgrunt_glitch_test.qc:130
Str VR_AGG_Close (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Close);
	float t3 = F (87690); // (read before written on a path: the VM's slot)
	float s, c, ternary, up, ternary_77516, ternary_77517, ternary_77518, t0;
	int p, st, w;
	glm::vec3 at, d, va, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// float s = time - vr_agg_at - VR_AGG_CLOSE_AT;
	s = (G->time - G->vr_agg_at) - G->IID_HORN_OF_CONJURING_;
	// if(!vr_agg_closed)
	if (!QI (G->vr_agg_closed))
	{
		// vr_agg_closed = 1;
		G->vr_agg_closed = 1.0f;
		// vr_agg_cn = vr_agg_cup = vr_agg_cup45 = vr_agg_chead = vr_agg_cpar = vr_agg_cshove = 0;
		G->vr_agg_cshove = 0.0f;
		G->vr_agg_cpar = 0.0f;
		G->vr_agg_chead = 0.0f;
		G->vr_agg_cup45 = 0.0f;
		G->vr_agg_cup = 0.0f;
		G->vr_agg_cn = 0.0f;
		// vr_agg_cdis = g.vr_ag_disarms;
		G->vr_agg_cdis = E (g_)->vr_ag_disarms;
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// p.flags = p.flags | FL_GODMODE;
		t3 = QF (QCPP_ADDRESS (p, fld::flags, 708206));
		QCPP_STOREP (QI (t3), QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (g_);
	}
	// if(g.enemy != p && g.health > 0)
	if (E (g_)->enemy.ofs () != p && E (g_)->health > 0.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (g_);
	}
	// makevectors([0, g.angles_y + 30 * sin(s * 0.6), 0]);
	t0 = E (g_)->angles.y;
	t3 = 30.0f * qbi::sin (s * 0.600000024f);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (t0 + t3));
	// vector at = g.origin + v_forward * (26 + 8 * sin(s * 1.3));
	v0 = E (g_)->origin;
	t0 = 8.0f * qbi::sin (s * 1.29999995f);
	at = v0 + (G->v_forward * (26.0f + t0));
	// at_z = g.origin_z;
	at.z = E (g_)->origin.z;
	// setorigin(p, at);
	bi::setorigin (Ent (p), at);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// p.angles_y = vectoyaw(g.origin - at);
	bi::vectoyaw (E (g_)->origin - at);
	QSETF (p, fld::angles_y, 708242, F (OFS_RETURN));
	// p.v_angle_y = p.angles_y;
	t3 = QF (QCPP_ADDRESS (p, fld::v_angle_y, 708245));
	QCPP_STOREP (QI (t3), QI (E (p)->angles.y));
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, G->TRUE_);
	// p.health = max(p.health, 500);
	Ent (p).set (&qfields::health, qbi::max_ (E (p)->health, 500.0f));
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// string st = VR_AGG_State(g);
	st = qc::VR_AGG_State (g_).id ();
	// if(g.frame >= vr_am_f_shove && g.frame < vr_am_f_shove + 6)
	t0 = E (g_)->frame >= G->vr_am_f_shove;
	if (QI (t0))
	{
		t3 = E (g_)->frame < (G->vr_am_f_shove + 6.0f);
	}
	if (t0 && t3)
	{
		// st = "shove";
		st = qstr::shove.id ();
		// vr_agg_cshove = vr_agg_cshove + 1;
		G->vr_agg_cshove = G->vr_agg_cshove + 1.0f;
	}
	// if(g.vr_agpar_w > 0.5)
	if (E (g_)->vr_agpar_w > 0.5f)
	{
		// st = "parry";
		st = qstr::parry.id ();
		// vr_agg_cpar = vr_agg_cpar + 1;
		G->vr_agg_cpar = G->vr_agg_cpar + 1.0f;
	}
	// entity w = g.vr_ag_prop;
	w = E (g_)->vr_ag_prop.ofs ();
	// float c = w ? VR_AG_Class(w.weapon) : VR_AG_CLASS_FISTS;
	if (w)
	{
		t0 = qc::VR_AG_Class (E (w)->weapon);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	c = ternary;
	// if(w && c != VR_AG_CLASS_FISTS && c != VR_AG_CLASS_MELEE && s > 0.4)
	t0 = (QF (w) && (c != 0.0f)) && (c != 1.0f);
	if (t0 && (s > 0.400000006f))
	{
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine (Ent (w));
		// vector d = normalize(vr_ag_wb - vr_ag_wa);
		d = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
		// vector va = vectoangles(d);
		va = bi::vectoangles (d);
		// float up = va_x;
		up = va.x;
		// up = up > 180 ? up - 360 : up;
		if (up > 180.0f)
		{
			ternary_77516 = up - 360.0f;
		}
		else
		{
			ternary_77516 = up;
		}
		up = ternary_77516;
		// vr_agg_cn = vr_agg_cn + 1;
		G->vr_agg_cn = G->vr_agg_cn + 1.0f;
		// vr_agg_cup = max(vr_agg_cup, up);
		G->vr_agg_cup = qbi::max_ (G->vr_agg_cup, up);
		// vr_agg_cup45 = vr_agg_cup45 + (up > 45 ? 1 : 0);
		if (up > 45.0f)
		{
			ternary_77517 = 1.0f;
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		G->vr_agg_cup45 = G->vr_agg_cup45 + ternary_77517;
		// vr_agg_chead = vr_agg_chead + (vr_ag_wb_z > g.origin_z + g.maxs_z - 6 ? 1 : 0);
		if (G->vr_ag_wb.z > ((E (g_)->origin.z + E (g_)->maxs.z) - 6.0f))
		{
			ternary_77518 = 1.0f;
		}
		else
		{
			ternary_77518 = 0.0f;
		}
		G->vr_agg_chead = G->vr_agg_chead + ternary_77518;
	}
	// return strcat("close ", st);
	return bi::strcat (qstr::close, Str (st));
}

// vr_armedgrunt_glitch_test.qc:187
void VR_AGG_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGG_Next);
	float kind, set, w1, ternary;
	int t2 = I (87689); // (read before written on a path: the VM's slot)
	int p, g_, tg, sub, ternary_77508, ternary_77509, t0;
	glm::vec3 num;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// VR_AGG_CloseEnd(vr_agt_grunt);
	qc::VR_AGG_CloseEnd (G->vr_agt_grunt);
	// if(vr_agt_grunt && vr_agt_grunt.classname != "") { VR_AGT_Remove(vr_agt_grunt); }
	if (G->vr_agt_grunt)
	{
		t2 = QI (QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty));
	}
	if (G->vr_agt_grunt.bits () && QF (t2))
	{
		qc::VR_AGT_Remove (G->vr_agt_grunt);
	}
	// p.flags = p.flags | FL_NOTARGET;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// p.flags = p.flags - (p.flags & FL_GODMODE);
	t2 = QI (E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	Ent (p).set (&qfields::flags, QF (t2));
	// if(vr_agt_step > 0)
	if (G->vr_agt_step > 0.0f)
	{
		// setorigin(p, vr_agg_home); // (back where it began: the next is spawned ahead of you)
		bi::setorigin (Ent (p), G->vr_agg_home);
		// p.angles_y = p.v_angle_y = vr_agg_homeyaw;
		QSETF (p, fld::v_angle_y, 708355, G->vr_agg_homeyaw);
		QSETF (p, fld::angles_y, 708357, G->vr_agg_homeyaw);
		// p.fixangle = TRUE;
		Ent (p).set (&qfields::fixangle, G->TRUE_);
	}
	// VR_AGT_ClearWeapons();
	qc::VR_AGT_ClearWeapons ();
	// float kind = floor(vr_agg_i / VR_AGG_SETS);
	kind = qbi::floor (G->vr_agg_i / G->IID_HORN_OF_CONJURING_);
	// float set = vr_agg_i - kind * VR_AGG_SETS;
	set = G->vr_agg_i - (kind * G->IID_HORN_OF_CONJURING_);
	// cvar_set("vr_agrunt_test_kind", ftos(kind));
	bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (kind).bits ())));
	// float w1 = VR_AGG_Set(set);
	w1 = qc::VR_AGG_Set (set);
	// entity g = VR_AGT_Spawn(w1, 300);
	g_ = qc::VR_AGT_Spawn (w1, 300.0f).ofs ();
	// vr_agt_weapon2 = 0;
	G->vr_agt_weapon2 = 0.0f;
	// vr_agt_grunt = g;
	G->vr_agt_grunt = Ent (g_);
	// g.health = 1000;
	Ent (g_).set (&qfields::health, 1000.0f);
	// g.max_health = 1000;
	Ent (g_).set (&qfields::max_health, 1000.0f);
	// vr_agg_centre = g.origin;
	G->vr_agg_centre = E (g_)->origin;
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// traceline(g.origin, g.origin + v_forward * 650, TRUE, g);
	bi::traceline (E (g_)->origin, E (g_)->origin + (G->v_forward * 650.0f), G->TRUE_, Ent (g_));
	// vr_agg_far = trace_endpos - v_forward * 40;
	G->vr_agg_far = G->trace_endpos - (G->v_forward * 40.0f);
	// entity tg = VR_AGG_Target();
	tg = qc::VR_AGG_Target ().ofs ();
	// setorigin(tg, vr_agg_centre + v_forward * 220);
	bi::setorigin (Ent (tg), G->vr_agg_centre + (G->v_forward * 220.0f));
	// entity oldself = self;
	// self = g;
	{
		const SelfScope selfScope {Ent (g_)};
		// self.enemy = tg;
		game::self ().set (&qfields::enemy, Ent (tg));
		// FoundTarget();
		qc::FoundTarget (game::self ());
		// self = oldself;
	}
	// vr_agg_at = cvar_hget(cvarh_temp1) == 1 ? time - VR_AGG_CLOSE_AT : time;
	t2 = QI (qbi::cvar_hget (G->cvarh_temp1) == 1.0f);
	if (t2)
	{
		ternary = G->time - G->IID_HORN_OF_CONJURING_;
	}
	else
	{
		ternary = G->time;
	}
	G->vr_agg_at = ternary;
	// vr_agg_pain = 0;
	G->vr_agg_pain = 0.0f;
	// vr_agg_hits = 0;
	G->vr_agg_hits = 0.0f;
	// vr_agg_knocked = 0;
	G->vr_agg_knocked = 0.0f;
	// string sub = sprintf("%s %s%s", VR_AM_UiKindName(g.vr_ag_kind), g.vr_ag_prop ? g.vr_ag_prop.netname : "fists",
	t0 = QI (qc::VR_AM_UiKindName (E (g_)->vr_ag_kind).bits ());
	if (E (g_)->vr_ag_prop)
	{
		ternary_77508 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77508 = qstr::fists.id ();
		// g.vr_ag_prop2 ? sprintf("+%s", g.vr_ag_prop2.netname) : "");
	}
	if (E (g_)->vr_ag_prop2)
	{
		t2 = QI (bi::sprintf (qstr::s, E (E (g_)->vr_ag_prop2)->netname.bits ()).bits ());
		ternary_77509 = t2;
	}
	else
	{
		ternary_77509 = qstr::empty.id ();
	}
	sub = bi::sprintf (qstr::s_s_s, t0, ternary_77508, ternary_77509).id ();
	// cvar_set("vr_agglitch_subject", sub);
	bi::cvar_set (qstr::vr_agglitch_subject, Str (sub));
	// vector num = weapondrawnpose(g, 0, 20); // (its entity number)
	num = bi::weapondrawnpose (Ent (g_), 0.0f, 20.0f);
	// cvar_set("vr_agglitch_ent", ftos(num_x));
	bi::cvar_set (qstr::vr_agglitch_ent, Str (QI (bi::ftos (num.x).bits ())));
	// VR_AGT_Print(sprintf("agglitch: subject %g: %s", vr_agg_i, sub));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::agglitch_subject_g_s, G->vr_agg_i, sub).bits ())));
	// };
}

// vr_armedgrunt_glitch_test.qc:233
void VR_AGTest_Glitch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_Glitch);
	float ternary, s, end, ternary_77505, a, ternary_77510, ternary_77511, ternary_77512, t0;
	int p, g_, tg, t1;
	glm::vec3 at, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agg_home = p.origin;
		G->vr_agg_home = E (p)->origin;
		// vr_agg_homeyaw = p.angles_y;
		G->vr_agg_homeyaw = E (p)->angles.y;
		// vr_agg_tn = vr_agg_tup45 = vr_agg_thead = vr_agg_tpar = vr_agg_tdis = vr_agg_tup = 0;
		G->vr_agg_tup = 0.0f;
		G->vr_agg_tdis = 0.0f;
		G->vr_agg_tpar = 0.0f;
		G->vr_agg_thead = 0.0f;
		G->vr_agg_tup45 = 0.0f;
		G->vr_agg_tn = 0.0f;
		// vr_agg_i = cvar_hget(cvarh_scratch2);
		G->vr_agg_i = qbi::cvar_hget (G->cvarh_scratch2);
		// vr_agg_last = cvar_hget(cvarh_scratch3) > 0 ? min(VR_AGG_SETS * VR_AM_ROWS - 1, cvar_hget(cvarh_scratch3)) : VR_AGG_COUNT - 1; // (scratch3 past 25: the other r
		t0 = qbi::cvar_hget (G->cvarh_scratch3) > 0.0f;
		if (QI (t0))
		{
			t0 = qbi::min_ (77.0f, qbi::cvar_hget (G->cvarh_scratch3));
			ternary = t0;
		}
		else
		{
			ternary = 25.0f;
		}
		G->vr_agg_last = ternary;
		// VR_AGG_Next();
		qc::VR_AGG_Next ();
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity tg = VR_AGG_Target();
	tg = qc::VR_AGG_Target ().ofs ();
	// float s = time - vr_agg_at;
	s = G->time - G->vr_agg_at;
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// float end = cvar_hget(cvarh_temp1) == 1 ? VR_AGG_CLOSE_AT + VR_AGG_CLOSE_LEN : VR_AGG_LEN;
		t0 = qbi::cvar_hget (G->cvarh_temp1) == 1.0f;
		if (QI (t0))
		{
			ternary_77505 = 20.0f;
		}
		else
		{
			ternary_77505 = G->IID_CELLS_;
		}
		end = ternary_77505;
		// if(s >= end || !g || g.classname == "" || g.health <= 0)
		t1 = QI (QCPP_ENOT (g_));
		t0 = (s >= end) || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (g_)->classname, qstr::empty));
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (g_)->health <= 0.0f);
		}
		if (t0 || QF (t1))
		{
			// vr_agg_i = vr_agg_i + 1;
			G->vr_agg_i = G->vr_agg_i + 1.0f;
			// if(vr_agg_i > vr_agg_last)
			if (G->vr_agg_i > G->vr_agg_last)
			{
				// vr_agt_step = 2;
				G->vr_agt_step = 2.0f;
				// return;
				return;
			}
			// VR_AGG_Next();
			qc::VR_AGG_Next ();
			// return;
			return;
		}
		// if(s >= VR_AGG_CLOSE_AT && s < VR_AGG_CLOSE_AT + VR_AGG_CLOSE_LEN)
		t1 = QI (s < 20.0f);
		if ((s >= G->IID_HORN_OF_CONJURING_) && QF (t1))
		{
			// setorigin(tg, vr_agg_far);
			bi::setorigin (Ent (tg), G->vr_agg_far);
			// cvar_set("vr_agglitch_state", VR_AGG_Close(g));
			bi::cvar_set (qstr::vr_agglitch_state, Str (QI (qc::VR_AGG_Close (Ent (g_)).bits ())));
			// return;
			return;
		}
		// if(s >= VR_AGG_CLOSE_AT)
		if (s >= G->IID_HORN_OF_CONJURING_)
		{
			// if(vr_agg_closed)
			if (G->vr_agg_closed != 0.0f)
			{
				// VR_AGG_CloseEnd(g);
				qc::VR_AGG_CloseEnd (Ent (g_));
				// p.flags = p.flags | FL_NOTARGET;
				Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
				// p.flags = p.flags - (p.flags & FL_GODMODE);
				t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
				t1 = QCPP_ADDRESS (p, fld::flags, 708563);
				QCPP_STOREP (t1, QI (t0));
				// setorigin(p, vr_agg_home);
				bi::setorigin (Ent (p), G->vr_agg_home);
			}
			// s = s - VR_AGG_CLOSE_LEN; // (the pain and the disarm after it, at their old times)
			s = s - G->AID_PLASMA_;
		}
		// if(s < 7)
		if (s < 7.0f)
		{
			// float a = s * (s < 3.5 ? 50 : -50) + (s < 3.5 ? 0 : 350);
			if (s < 3.5f)
			{
				ternary_77510 = 50.0f;
			}
			else
			{
				ternary_77510 = -50.0f;
			}
			t0 = s * ternary_77510;
			t1 = QI (s < 3.5f);
			if (t1)
			{
				ternary_77511 = 0.0f;
			}
			else
			{
				ternary_77511 = 350.0f;
			}
			a = t0 + ternary_77511;
			// makevectors([0, a, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			// at = vr_agg_centre + v_forward * 220 + '0 0 1' * (130 * sin(s * 0.9));
			v0 = G->vr_agg_centre + (G->v_forward * 220.0f);
			t0 = 130.0f * qbi::sin (s * 0.899999976f);
			at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * t0);
			// else if(s < 9.5)
		}
		else if (s < 9.5f)
		{
			// at = vr_agg_far;
			at = G->vr_agg_far;
			// else if(s < 13)
		}
		else if (s < 13.0f)
		{
			// makevectors([0, (s - 9.5) * 40, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * ((s - 9.5f) * 40.0f));
			// at = g.origin + v_forward * 44; // (within its reach: VR_AG_GRIP_REACH)
			at = E (g_)->origin + (G->v_forward * 44.0f);
			// else
			// makevectors([0, g.angles_y, 0]);
		}
		else
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			// at = g.origin + v_forward * (s < 15 ? 160 : 300);
			v0 = E (g_)->origin;
			if (s < 15.0f)
			{
				ternary_77512 = 160.0f;
			}
			else
			{
				ternary_77512 = 300.0f;
			}
			at = v0 + (G->v_forward * ternary_77512);
			// setorigin(tg, at);
		}
		bi::setorigin (Ent (tg), at);
		// if(g.enemy != tg && g.health > 0)
		t0 = E (g_)->enemy.ofs () != tg;
		if (QI (t0))
		{
			t1 = QI (E (g_)->health > 0.0f);
		}
		if (t0 && QF (t1))
		{
			// entity oldself = self;
			// self = g;
			const SelfScope selfScope {Ent (g_)};
			// self.enemy = tg;
			game::self ().set (&qfields::enemy, Ent (tg));
			// FoundTarget();
			qc::FoundTarget (game::self ());
			// self = oldself;
		}
		// if(s >= 13.2 && vr_agg_hits < 1 + floor((s - 13.2) / 0.7) && vr_agg_hits < 3)
		t0 = s >= 13.1999998f;
		if (QI (t0))
		{
			t1 = QI (1.0f + qbi::floor ((s - 13.1999998f) / 0.699999988f));
			t1 = QI (G->vr_agg_hits < QF (t1));
		}
		t0 = t0 && QF (t1);
		if (t0 && (G->vr_agg_hits < 3.0f))
		{
			// vr_agg_hits = vr_agg_hits + 1;
			G->vr_agg_hits = G->vr_agg_hits + 1.0f;
			// T_Damage(g, tg, tg, 3);
			qc::T_Damage (Ent (g_), Ent (tg), Ent (tg), 3.0f);
			// g.health = 1000;
			Ent (g_).set (&qfields::health, 1000.0f);
			// vr_agg_pain = time + 0.6;
			G->vr_agg_pain = G->time + 0.600000024f;
		}
		// if(s >= 15 && !vr_agg_knocked)
		if ((s >= 15.0f) && (!G->vr_agg_knocked))
		{
			// vr_agg_knocked = 1;
			G->vr_agg_knocked = 1.0f;
			// makevectors([0, g.angles_y + 60, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 60.0f));
			// VR_AG_Disarm(g, v_forward, 120, "the glitch finder");
			qc::VR_AG_Disarm (Ent (g_), G->v_forward, 120.0f, qstr::the_glitch_finder);
		}
		// cvar_set("vr_agglitch_state", VR_AGG_State(g));
		bi::cvar_set (qstr::vr_agglitch_state, Str (QI (qc::VR_AGG_State (Ent (g_)).bits ())));
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// VR_AGG_CloseEnd(vr_agt_grunt);
		qc::VR_AGG_CloseEnd (G->vr_agt_grunt);
		// vr_agg_tn, vr_agg_tup, vr_agg_tup45, vr_agg_thead, vr_agg_tpar, vr_agg_tdis));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::agglitch_close_all_gun_frames_g,
		                 G->vr_agg_tn,
		                 G->vr_agg_tup,
		                 G->vr_agg_tup45,
		                 G->vr_agg_thead,
		                 G->vr_agg_tpar,
		                 G->vr_agg_tdis)
		        .bits ())));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// setorigin(p, vr_agg_home);
		bi::setorigin (Ent (p), G->vr_agg_home);
		// if(vr_agt_grunt && vr_agt_grunt.classname != "") { VR_AGT_Remove(vr_agt_grunt); }
		if (G->vr_agt_grunt)
		{
			t0 = QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty);
		}
		if (G->vr_agt_grunt.bits () && t0)
		{
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		}
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// cvar_set("vr_agglitch_ent", "0");
		bi::cvar_set (qstr::vr_agglitch_ent, qstr::n0);
		// localcmd("vr_agarms_cost\n"); // (the arms' solves' time over the sweep: us per armed humanoid a frame)
		bi::localcmd (qstr::vr_agarms_cost_nl);
		// localcmd("vr_agglitch_report agglitch\n");
		bi::localcmd (qstr::vr_agglitch_report_agglitch_nl);
		// vr_ag_all_shots, vr_ag_drawn_shots, vr_ag_drawn_deg / max(1, vr_ag_drawn_shots)));
		F (OFS_RETURN) = qbi::max_ (1.0f, G->vr_ag_drawn_shots);
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::agglitch_shots_g_g_turned_onto,
		                                        G->vr_ag_all_shots,
		                                        G->vr_ag_drawn_shots,
		                                        G->vr_ag_drawn_deg / F (OFS_RETURN))
		                               .bits ())));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// VR_AGT_Print("agglitch: done");
		qc::VR_AGT_Print (qstr::agglitch_done);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGG_Set ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGG_Set (F (OFS_PARM0));
}
void VR_AGG_TargetPain ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGG_TargetPain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGG_TargetDie ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGG_TargetDie (game::self ());
	QCPP_DONEG ();
}
void VR_AGG_Target ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGG_Target ().ofs ();
}
void VR_AGG_State ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGG_State (Ent (I (OFS_PARM0))).id ();
}
void VR_AGG_CloseEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGG_CloseEnd (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGG_Close ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGG_Close (Ent (I (OFS_PARM0))).id ();
}
void VR_AGG_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGG_Next ();
	QCPP_DONEG ();
}
void VR_AGTest_Glitch ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Glitch ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
