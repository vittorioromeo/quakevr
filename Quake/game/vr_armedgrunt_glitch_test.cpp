// vr_armedgrunt_glitch_test.cpp -- the game code of QuakeC's vr_armedgrunt_glitch_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_glitch_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int flags = 76;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
} // namespace fld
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
	QCPP_FN (VR_AGG_Set);
	G->vr_agt_weapon2 = 0.0f;
	if (s == 0.0f)
	{
		return -1.0f;
	}
	if (s == 1.0f)
	{
		return WID_SWORD;
	}
	if (s == 2.0f)
	{
		return WID_AXE;
	}
	if (s == 3.0f)
	{
		return WID_SHOTGUN;
	}
	if (s == 4.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	if (s == 5.0f)
	{
		return WID_NAILGUN;
	}
	if (s == 6.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	if (s == 7.0f)
	{
		return WID_LIGHTNING;
	}
	if (s == 8.0f)
	{
		return WID_CHAINSAW;
	}
	if (s == 9.0f)
	{
		G->vr_agt_weapon2 = WID_SHOTGUN;
		return WID_SHOTGUN;
	}
	if (s == 10.0f)
	{
		G->vr_agt_weapon2 = WID_AXE;
		return WID_AXE;
	}
	if (s == 11.0f)
	{
		return WID_MJOLNIR;
	}
	// (archive/ROUND22.md, "Armed humanoids' shoulders": run with a nail pistol, its arm by the torso)
	return WID_NAILPISTOL;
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
	QCPP_FN (VR_AGG_Target);
	if (!G->vr_agg_tgt)
	{
		G->vr_agg_tgt = Ent (bi::spawn ().ofs ());
		G->vr_agg_tgt.set (&qfields::classname, QS ("vr_agg_target"));
		G->vr_agg_tgt.set (&qfields::netname, QS ("the glitch finder's target"));
		G->vr_agg_tgt.set (&qfields::solid, qk::SOLID_BBOX);
		G->vr_agg_tgt.set (&qfields::movetype, qk::MOVETYPE_NONE);
		G->vr_agg_tgt.set (&qfields::takedamage, qk::DAMAGE_AIM);
		G->vr_agg_tgt.set (&qfields::th_pain, game::Fn (fnum::VR_AGG_TargetPain));
		G->vr_agg_tgt.set (&qfields::th_die, game::Fn (fnum::VR_AGG_TargetDie));
		G->vr_agg_tgt.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
		bi::setsize (G->vr_agg_tgt, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	}
	G->vr_agg_tgt.set (&qfields::health, 100000.0f);
	return G->vr_agg_tgt;
}

// vr_armedgrunt_glitch_test.qc:89
Str VR_AGG_State (Ent g_)
{
	QCPP_FN (VR_AGG_State);
	if (E (g_)->vr_ag_act == qk::VR_AGP_PUNCH)
	{
		return bi::sprintf (QS ("punch %g"), E (g_)->vr_ag_act_kind);
	}
	if (E (g_)->vr_ag_act == qk::VR_AGP_SWING)
	{
		return bi::sprintf (QS ("swing %g"), E (g_)->vr_ag_act_kind);
	}
	if (E (g_)->vr_ag_act == qk::VR_AGP_SAW)
	{
		return QS ("saw thrust");
	}
	if (G->time < G->vr_agg_pain)
	{
		return QS ("pain");
	}
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	float t0 = (G->vr_agg_knocked != 0.0f) && QCPP_ENOT (E (g_)->vr_ag_prop);
	if ((G->vr_agg_knocked && t0) ||
	    (E (g_)->frame >= G->vr_am_f_take && E (g_)->frame < (G->vr_am_f_take + (G->vr_am_n_take * 2.0f))))
	{
		return QS ("pickup");
	}
	float rlt = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_agrunt_reload_time));
	if (E (g_)->vr_agp_rl_at > 0.0f && (G->time - E (g_)->vr_agp_rl_at) <= rlt)
	{
		return QS ("reload");
	}
	if (E (g_)->vr_ag_kick_at > 0.0f && (G->time - E (g_)->vr_ag_kick_at) < 0.25f)
	{
		return QS ("fire");
	}
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	if (E (g_)->frame >= G->vr_am_f_run && E (g_)->frame < (G->vr_am_f_run + 8.0f))
	{
		return QS ("run");
	}
	if (qvne (E (g_)->vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return QS ("aim");
	}
	return QS ("carry");
}

// vr_armedgrunt_glitch_test.qc:107
void VR_AGG_CloseEnd (Ent g_)
{
	QCPP_FN (VR_AGG_CloseEnd);
	float t0;
	int ternary_77504, ternary_77505;
	if (!QI (G->vr_agg_closed))
	{
		return;
	}
	G->vr_agg_closed = 0.0f;
	float dis = g_ ? E (g_)->vr_ag_disarms - G->vr_agg_cdis : 0.0f;
	if (g_)
	{
		I (OFS_RETURN) = qc::VR_AM_UiKindName (E (g_)->vr_ag_kind).id ();
		float t1 = F (OFS_RETURN);
		int ternary_77503 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("fists").id ();
		if (E (g_)->vr_ag_prop2)
		{
			t0 = bi::sprintf (QS ("+%s"), E (E (g_)->vr_ag_prop2)->netname.bits ()).bits ();
			ternary_77504 = QI (t0);
		}
		else
		{
			ternary_77504 = QS ("").id ();
		}
		t0 = bi::sprintf (QS ("%s %s%s"), t1, ternary_77503, ternary_77504).bits ();
		ternary_77505 = QI (t0);
	}
	else
	{
		ternary_77505 = QS ("?").id ();
	}
	int sub = ternary_77505;
	bi::sprintf (QS ("agglitch close: %s: gun frames %g, up worst %.1f deg, over 45 deg %g, muzzle over its head %g"),
	             sub,
	             G->vr_agg_cn,
	             G->vr_agg_cup,
	             G->vr_agg_cup45,
	             G->vr_agg_chead);
	t0 = F (OFS_RETURN);
	bi::sprintf (QS (", parry raised %g, shoving %g, disarms %g"), G->vr_agg_cpar, G->vr_agg_cshove, dis);
	qc::VR_AGT_Print (Str (QI (bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).bits ())));
	G->vr_agg_tn = G->vr_agg_tn + G->vr_agg_cn;
	G->vr_agg_tup45 = G->vr_agg_tup45 + G->vr_agg_cup45;
	G->vr_agg_thead = G->vr_agg_thead + G->vr_agg_chead;
	G->vr_agg_tpar = G->vr_agg_tpar + G->vr_agg_cpar;
	G->vr_agg_tdis = G->vr_agg_tdis + dis;
	G->vr_agg_tup = qbi::max_ (G->vr_agg_tup, G->vr_agg_cup);
}

// vr_armedgrunt_glitch_test.qc:130
Str VR_AGG_Close (Ent g_)
{
	QCPP_FN (VR_AGG_Close);
	int p = G->vr_agt_player.ofs ();
	float s = (G->time - G->vr_agg_at) - qk::VR_AGG_CLOSE_AT;
	if (!QI (G->vr_agg_closed))
	{
		G->vr_agg_closed = 1.0f;
		G->vr_agg_cshove = 0.0f;
		G->vr_agg_cpar = 0.0f;
		G->vr_agg_chead = 0.0f;
		G->vr_agg_cup45 = 0.0f;
		G->vr_agg_cup = 0.0f;
		G->vr_agg_cn = 0.0f;
		G->vr_agg_cdis = E (g_)->vr_ag_disarms;
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		QSETF (p, fld::flags, 708206, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		qc::VR_AGT_Hunt (g_);
	}
	if (E (g_)->enemy.ofs () != p && E (g_)->health > 0.0f)
	{
		qc::VR_AGT_Hunt (g_);
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + (30.0f * qbi::sin (s * 0.600000024f))));
	glm::vec3 at = E (g_)->origin + (G->v_forward * (26.0f + (8.0f * qbi::sin (s * 1.29999995f))));
	at.z = E (g_)->origin.z;
	bi::setorigin (Ent (p), at);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::vectoyaw (E (g_)->origin - at);
	QSETF (p, fld::angles_y, 708242, F (OFS_RETURN));
	QSETF (p, fld::v_angle_y, 708245, E (p)->angles.y);
	Ent (p).set (&qfields::fixangle, 1.0f);
	Ent (p).set (&qfields::health, qbi::max_ (E (p)->health, 500.0f));
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	int st = qc::VR_AGG_State (g_).id ();
	if ((E (g_)->frame >= G->vr_am_f_shove) && (E (g_)->frame < (G->vr_am_f_shove + 6.0f)))
	{
		st = QS ("shove").id ();
		G->vr_agg_cshove = G->vr_agg_cshove + 1.0f;
	}
	if (E (g_)->vr_agpar_w > 0.5f)
	{
		st = QS ("parry").id ();
		G->vr_agg_cpar = G->vr_agg_cpar + 1.0f;
	}
	int w = E (g_)->vr_ag_prop.ofs ();
	float c = w ? qc::VR_AG_Class (E (w)->weapon) : VR_AG_CLASS_FISTS;
	// if(w && c != VR_AG_CLASS_FISTS && c != VR_AG_CLASS_MELEE && s > 0.4)
	if ((QF (w) && (c != 0.0f)) && (c != 1.0f) && (s > 0.400000006f))
	{
		qc::VR_AG_WeaponLine (Ent (w));
		glm::vec3 d = qbi::normalize (G->vr_ag_wb - G->vr_ag_wa);
		glm::vec3 va = bi::vectoangles (d);
		float up = va.x;
		up = up > 180.0f ? up - 360.0f : up;
		G->vr_agg_cn = G->vr_agg_cn + 1.0f;
		G->vr_agg_cup = qbi::max_ (G->vr_agg_cup, up);
		G->vr_agg_cup45 = G->vr_agg_cup45 + (up > 45.0f ? 1.0f : 0.0f);
		G->vr_agg_chead = G->vr_agg_chead + (G->vr_ag_wb.z > ((E (g_)->origin.z + E (g_)->maxs.z) - 6.0f) ? 1.0f : 0.0f);
	}
	return bi::strcat (QS ("close "), Str (st));
}

// vr_armedgrunt_glitch_test.qc:187
void VR_AGG_Next ()
{
	QCPP_FN (VR_AGG_Next);
	int t2 = I (87689); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	qc::VR_AGG_CloseEnd (G->vr_agt_grunt);
	if (G->vr_agt_grunt)
	{
		t2 = QI (QCPP_SNE (E (G->vr_agt_grunt)->classname, QS ("")));
	}
	if (G->vr_agt_grunt.bits () && QF (t2))
	{
		qc::VR_AGT_Remove (G->vr_agt_grunt);
	}
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
	if (G->vr_agt_step > 0.0f)
	{
		// (back where it began: the next is spawned ahead of you)
		bi::setorigin (Ent (p), G->vr_agg_home);
		QSETF (p, fld::v_angle_y, 708355, G->vr_agg_homeyaw);
		QSETF (p, fld::angles_y, 708357, G->vr_agg_homeyaw);
		Ent (p).set (&qfields::fixangle, 1.0f);
	}
	qc::VR_AGT_ClearWeapons ();
	float kind = qbi::floor (G->vr_agg_i / qk::VR_AGG_SETS);
	float set = G->vr_agg_i - (kind * qk::VR_AGG_SETS);
	bi::cvar_set (QS ("vr_agrunt_test_kind"), Str (QI (bi::ftos (kind).bits ())));
	float w1 = qc::VR_AGG_Set (set);
	int g_ = qc::VR_AGT_Spawn (w1, 300.0f).ofs ();
	G->vr_agt_weapon2 = 0.0f;
	G->vr_agt_grunt = Ent (g_);
	Ent (g_).set (&qfields::health, 1000.0f);
	Ent (g_).set (&qfields::max_health, 1000.0f);
	G->vr_agg_centre = E (g_)->origin;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	bi::traceline (E (g_)->origin, E (g_)->origin + (G->v_forward * 650.0f), 1.0f, Ent (g_));
	G->vr_agg_far = G->trace_endpos - (G->v_forward * 40.0f);
	int tg = qc::VR_AGG_Target ().ofs ();
	bi::setorigin (Ent (tg), G->vr_agg_centre + (G->v_forward * 220.0f));
	{
		const SelfScope selfScope {Ent (g_)};
		game::self ().set (&qfields::enemy, Ent (tg));
		qc::FoundTarget (game::self ());
	}
	G->vr_agg_at = qbi::cvar_hget (G->cvarh_temp1) == 1.0f ? G->time - qk::VR_AGG_CLOSE_AT : G->time;
	G->vr_agg_pain = 0.0f;
	G->vr_agg_hits = 0.0f;
	G->vr_agg_knocked = 0.0f;
	int t0 = QI (qc::VR_AM_UiKindName (E (g_)->vr_ag_kind).bits ());
	int ternary_77508 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("fists").id ();
	int ternary_77509 = E (g_)->vr_ag_prop2
	                        ? QI (bi::sprintf (QS ("+%s"), E (E (g_)->vr_ag_prop2)->netname.bits ()).bits ())
	                        : QS ("").id ();
	int sub = bi::sprintf (QS ("%s %s%s"), t0, ternary_77508, ternary_77509).id ();
	bi::cvar_set (QS ("vr_agglitch_subject"), Str (sub));
	// (its entity number)
	glm::vec3 num = bi::weapondrawnpose (Ent (g_), 0.0f, 20.0f);
	bi::cvar_set (QS ("vr_agglitch_ent"), Str (QI (bi::ftos (num.x).bits ())));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("agglitch: subject %g: %s"), G->vr_agg_i, sub).bits ())));
}

// vr_armedgrunt_glitch_test.qc:233
void VR_AGTest_Glitch ()
{
	QCPP_FN (VR_AGTest_Glitch);
	float t0;
	glm::vec3 at;
	int p = G->vr_agt_player.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_agg_home = E (p)->origin;
		G->vr_agg_homeyaw = E (p)->angles.y;
		G->vr_agg_tup = 0.0f;
		G->vr_agg_tdis = 0.0f;
		G->vr_agg_tpar = 0.0f;
		G->vr_agg_thead = 0.0f;
		G->vr_agg_tup45 = 0.0f;
		G->vr_agg_tn = 0.0f;
		G->vr_agg_i = qbi::cvar_hget (G->cvarh_scratch2);
		// vr_agg_last = cvar_hget(cvarh_scratch3) > 0 ? min(VR_AGG_SETS * VR_AM_ROWS - 1, cvar_hget(cvarh_scratch3)) : VR_AGG_COUNT - 1; // (scratch3 past 25: the other r
		G->vr_agg_last = qbi::cvar_hget (G->cvarh_scratch3) > 0.0f
		                     ? qbi::min_ (77.0f, qbi::cvar_hget (G->cvarh_scratch3))
		                     : 25.0f;
		qc::VR_AGG_Next ();
		G->vr_agt_step = 1.0f;
		return;
	}
	int g_ = G->vr_agt_grunt.ofs ();
	int tg = qc::VR_AGG_Target ().ofs ();
	float s = G->time - G->vr_agg_at;
	if (G->vr_agt_step == 1.0f)
	{
		// float end = cvar_hget(cvarh_temp1) == 1 ? VR_AGG_CLOSE_AT + VR_AGG_CLOSE_LEN : VR_AGG_LEN;
		float end = qbi::cvar_hget (G->cvarh_temp1) == 1.0f ? 20.0f : qk::VR_AGG_LEN;
		if ((s >= end) || QCPP_ENOT (g_) || QCPP_SEQ (E (g_)->classname, QS ("")) || (E (g_)->health <= 0.0f))
		{
			G->vr_agg_i = G->vr_agg_i + 1.0f;
			if (G->vr_agg_i > G->vr_agg_last)
			{
				G->vr_agt_step = 2.0f;
				return;
			}
			qc::VR_AGG_Next ();
			return;
		}
		// if(s >= VR_AGG_CLOSE_AT && s < VR_AGG_CLOSE_AT + VR_AGG_CLOSE_LEN)
		int t1 = QI (s < 20.0f);
		if ((s >= qk::VR_AGG_CLOSE_AT) && QF (t1))
		{
			bi::setorigin (Ent (tg), G->vr_agg_far);
			bi::cvar_set (QS ("vr_agglitch_state"), Str (QI (qc::VR_AGG_Close (Ent (g_)).bits ())));
			return;
		}
		if (s >= qk::VR_AGG_CLOSE_AT)
		{
			if (G->vr_agg_closed != 0.0f)
			{
				qc::VR_AGG_CloseEnd (Ent (g_));
				Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
				t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE);
				t1 = QCPP_ADDRESS (p, fld::flags, 708563);
				QCPP_STOREP (t1, QI (t0));
				bi::setorigin (Ent (p), G->vr_agg_home);
			}
			// (the pain and the disarm after it, at their old times)
			s = s - qk::VR_AGG_CLOSE_LEN;
		}
		if (s < 7.0f)
		{
			t0 = s * (s < 3.5f ? 50.0f : -50.0f);
			t1 = QI (s < 3.5f);
			float a = t0 + (t1 ? 0.0f : 350.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			at = (G->vr_agg_centre + (G->v_forward * 220.0f)) +
			     (glm::vec3 (0.0f, 0.0f, 1.0f) * (130.0f * qbi::sin (s * 0.899999976f)));
		}
		else if (s < 9.5f)
		{
			at = G->vr_agg_far;
		}
		else if (s < 13.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * ((s - 9.5f) * 40.0f));
			// (within its reach: VR_AG_GRIP_REACH)
			at = E (g_)->origin + (G->v_forward * 44.0f);
		}
		else
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			at = E (g_)->origin + (G->v_forward * (s < 15.0f ? 160.0f : 300.0f));
		}
		bi::setorigin (Ent (tg), at);
		t0 = E (g_)->enemy.ofs () != tg;
		if (QI (t0))
		{
			t1 = QI (E (g_)->health > 0.0f);
		}
		if (t0 && QF (t1))
		{
			const SelfScope selfScope {Ent (g_)};
			game::self ().set (&qfields::enemy, Ent (tg));
			qc::FoundTarget (game::self ());
		}
		t0 = s >= 13.1999998f;
		if (QI (t0))
		{
			t1 = QI (1.0f + qbi::floor ((s - 13.1999998f) / 0.699999988f));
			t1 = QI (G->vr_agg_hits < QF (t1));
		}
		if (t0 && QF (t1) && (G->vr_agg_hits < 3.0f))
		{
			G->vr_agg_hits = G->vr_agg_hits + 1.0f;
			qc::T_Damage (Ent (g_), Ent (tg), Ent (tg), 3.0f);
			Ent (g_).set (&qfields::health, 1000.0f);
			G->vr_agg_pain = G->time + 0.600000024f;
		}
		if ((s >= 15.0f) && (!G->vr_agg_knocked))
		{
			G->vr_agg_knocked = 1.0f;
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 60.0f));
			qc::VR_AG_Disarm (Ent (g_), G->v_forward, 120.0f, QS ("the glitch finder"));
		}
		bi::cvar_set (QS ("vr_agglitch_state"), Str (QI (qc::VR_AGG_State (Ent (g_)).bits ())));
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		qc::VR_AGG_CloseEnd (G->vr_agt_grunt);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("agglitch close: all: gun frames %g, up worst %.1f deg, over 45 deg %g, muzzle over its head %g, parry raised %g, disarms %g"),
		                 G->vr_agg_tn,
		                 G->vr_agg_tup,
		                 G->vr_agg_tup45,
		                 G->vr_agg_thead,
		                 G->vr_agg_tpar,
		                 G->vr_agg_tdis)
		        .bits ())));
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE);
		Ent (p).set (&qfields::flags, t0);
		bi::setorigin (Ent (p), G->vr_agg_home);
		if (G->vr_agt_grunt)
		{
			t0 = QCPP_SNE (E (G->vr_agt_grunt)->classname, QS (""));
		}
		if (G->vr_agt_grunt.bits () && t0)
		{
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		}
		G->vr_agt_grunt = G->world;
		bi::cvar_set (QS ("vr_agglitch_ent"), QS ("0"));
		// (the arms' solves' time over the sweep: us per armed humanoid a frame)
		bi::localcmd (QS ("vr_agarms_cost\n"));
		bi::localcmd (QS ("vr_agglitch_report agglitch\n"));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("agglitch: shots %g, %g turned onto their gun's drawn line (vr_agrunt_shot_drawn), %.2f deg each on average"),
		                 G->vr_ag_all_shots,
		                 G->vr_ag_drawn_shots,
		                 G->vr_ag_drawn_deg / qbi::max_ (1.0f, G->vr_ag_drawn_shots))
		        .bits ())));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		qc::VR_AGT_Print (QS ("agglitch: done"));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
