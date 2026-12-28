// vr_armedgrunt_posecat_test.cpp -- the game code of QuakeC's vr_armedgrunt_posecat_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedgrunt_posecat_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agpc_rp0 = 46283;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGPC_Want = 21591;
constexpr int VR_AGPC_Code = 21592;
constexpr int VR_AGPC_Name = 21593;
constexpr int VR_AGPC_Class = 21594;
constexpr int VR_AGPC_Rp = 21595;
constexpr int VR_AGPC_KeyCmd = 21596;
constexpr int VR_AGPC_PistolAim = 21597;
constexpr int VR_AGPC_Frame = 21598;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm agcat_g_weapons_x_kinds {75186}; // "agcat: %g weapons x kinds"
constexpr game::StrImm agcat_key_reset_the_grunt_s {75195}; // "agcat key: reset, the grunt's nail pistol %v (was %v)"
constexpr game::StrImm agcat_key_s_s_moved_v {75192}; // "agcat key: %s %s moved %v (pistol %g)"
constexpr game::StrImm agcat_key_the_pistol_aim_key {75190}; // "agcat key: the Pistol Aim key never set (timed out)"
constexpr game::StrImm agcat_key_the_pistol_aim_key_2 {75193}; // "agcat key: the Pistol Aim key 5 forward: %g holders moved..."
constexpr game::StrImm agcat_override_grunt_nail_pistol_rifle {
    75198}; // "agcat override: grunt nail pistol Rifle -> %g (enforcer's..."
constexpr game::StrImm agcat_s_s_g_class_g {75184}; // "agcat %s %s (%g): class %g, want %g"
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm g_g_g {75183}; // " %g %g %g"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm plasma_gun {68118}; // "Plasma Gun"
constexpr game::StrImm vr_agrunt_pose_key_g {75182}; // "vr_agrunt_pose_key %g"
constexpr game::StrImm vr_agrunt_pose_key_g_reset {75194}; // "vr_agrunt_pose_key %g reset\n"
constexpr game::StrImm vr_agrunt_posecat_enforcer_rocket {75197}; // "vr_agrunt_posecat_enforcer_rocket"
constexpr game::StrImm vr_agrunt_posecat_grunt_nailpistol {75196}; // "vr_agrunt_posecat_grunt_nailpistol"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm widowmaker {70372}; // "Widowmaker"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_armedgrunt_posecat_test.qc:12
float VR_AGPC_Want (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPC_Want);
	bool t0;
	// (rigsplit: one-handed melee by weapon)
	// if(code == WID_AXE) { return VR_AGK_AXE; }
	if (code == 2.0f)
	{
		return 24.0f;
	}
	// if(code == WID_SWORD || code == WID_CROWBAR) { return VR_AGK_SWORD; }
	if ((code == 13.0f) || (code == 17.0f))
	{
		return 23.0f;
	}
	// if(code == WID_MJOLNIR || code == WID_SUPERAXE) { return VR_AGK_MELEE2; }
	if ((code == 3.0f) || (code == 18.0f))
	{
		return 3.0f;
	}
	// if(code == WID_CHAINSAW) { return VR_AGK_SAW; }
	if (code == 14.0f)
	{
		return 4.0f;
	}
	// if(code == WID_NAILPISTOL || code == WID_REVOLVER || code == WID_FLAREGUN) { return VR_AGK_PISTOL; }
	t0 = (code == 29.0f) || (code == 31.0f);
	if (t0 || (code == 30.0f))
	{
		return 17.0f;
	}
	// if(code == WID_ROCKET_LAUNCHER || code == WID_ADROCKET) { return VR_AGK_PISTOL + 1; } // a shoulder launcher
	if ((code == 10.0f) || (code == 20.0f))
	{
		return 18.0f;
	}
	// if(code == WID_ADPYRO || code == WID_ADFUMIGATOR) { return VR_AGK_PISTOL + 2; }       // a sprayer
	if ((code == 26.0f) || (code == 27.0f))
	{
		return 19.0f;
	}
	// if(code == WID_LASER_CANNON) { return VR_AGK_PISTOL + 3; }
	if (code == 12.0f)
	{
		return 20.0f;
	}
	// if(code == VR_AG_CODE_WIDOWMAKER) { return VR_AGK_WIDOWMAKER; }
	if (code == qk::VR_AG_CODE_WIDOWMAKER)
	{
		return 21.0f;
	}
	// return VR_AGK_GUN; // (the rifles)
	return 1.0f;
}

// vr_armedgrunt_posecat_test.qc:27
float VR_AGPC_Code (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPC_Code);
	float ternary;
	// if(i < 2) { return i == 0 ? WID_AXE : WID_MJOLNIR; }
	if (i < 2.0f)
	{
		if (i == 0.0f)
		{
			ternary = 2.0f;
			return ternary;
		}
		ternary = 3.0f;
		return ternary;
	}
	// if(i <= 15) { return WID_SHOTGUN + (i - 2); }        // 4..17: shotgun .. crowbar
	if (i <= 15.0f)
	{
		return 4.0f + (i - 2.0f);
	}
	// if(i == 16) { return WID_SUPERAXE; }
	if (i == 16.0f)
	{
		return 18.0f;
	}
	// if(i <= 20) { return WID_ADROCKET + (i - 17); }      // 20..23
	if (i <= 20.0f)
	{
		return 20.0f + (i - 17.0f);
	}
	// if(i <= 27) { return WID_ADCENTURION + (i - 21); }   // 25..31
	if (i <= 27.0f)
	{
		return 25.0f + (i - 21.0f);
	}
	// if(i == 28) { return VR_AG_CODE_WIDOWMAKER; }
	if (i == 28.0f)
	{
		return qk::VR_AG_CODE_WIDOWMAKER;
	}
	// if(i == 29) { return VR_AG_CODE_PLASMAGUN; }
	if (i == 29.0f)
	{
		return qk::VR_AG_CODE_PLASMAGUN;
	}
	// return -1;
	return -1.0f;
}

// vr_armedgrunt_posecat_test.qc:39
Str VR_AGPC_Name (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPC_Name);
	// if(code == VR_AG_CODE_WIDOWMAKER) { return "Widowmaker"; }
	if (code == qk::VR_AG_CODE_WIDOWMAKER)
	{
		return qstr::widowmaker;
	}
	// if(code == VR_AG_CODE_PLASMAGUN) { return "Plasma Gun"; }
	if (code == qk::VR_AG_CODE_PLASMAGUN)
	{
		return qstr::plasma_gun;
	}
	// return WeaponNameOf(code, 0);
	return qc::WeaponNameOf (code, 0.0f);
}

// vr_armedgrunt_posecat_test.qc:50
float VR_AGPC_Class (float kind, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPC_Class);
	float ternary;
	glm::vec3 h;
	// vr_agpc_g.vr_ag_kind = kind;
	G->vr_agpc_g.set (&qfields::vr_ag_kind, kind);
	// if(code > 100)
	if (code > 100.0f)
	{
		// vector h = weapondrawnpose(world, kind * 1000 + code, 24);
		h = bi::weapondrawnpose (G->world, (kind * 1000.0f) + code, 24.0f);
		// return h_z ? h_z : VR_AGK_GUN;
		if (h.z != 0.0f)
		{
			ternary = h.z;
			return ternary;
		}
		ternary = 1.0f;
		return ternary;
	}
	// vr_agpc_p.weapon = code;
	G->vr_agpc_p.set (&qfields::weapon, code);
	// return VR_AGK_Class(vr_agpc_g, vr_agpc_p);
	return qc::VR_AGK_Class (G->vr_agpc_g, G->vr_agpc_p);
}

// vr_armedgrunt_posecat_test.qc:63
glm::vec3 VR_AGPC_Rp (float kind, float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPC_Rp);
	float ternary, cls_;
	// vr_agpc_g.vr_ag_kind = kind;
	G->vr_agpc_g.set (&qfields::vr_ag_kind, kind);
	// vr_agpc_g.vr_ag_aimw = 1;
	G->vr_agpc_g.set (&qfields::vr_ag_aimw, 1.0f);
	// vr_agpc_p.weapon = code > 100 ? WID_SUPER_SHOTGUN : code; // (an upgrade: its class asked by code below)
	if (code > 100.0f)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = code;
	}
	G->vr_agpc_p.set (&qfields::weapon, ternary);
	// float cls = VR_AGPC_Class(kind, code);
	cls_ = qc::VR_AGPC_Class (kind, code);
	// if(code > 100)
	if (code > 100.0f)
	{
		// return weapondrawnpose(world, kind * VR_AGK_KIND + cls * 1000 + 10, 11); // (the Aim key's own)
		return bi::weapondrawnpose (G->world, ((kind * 100000.0f) + (cls_ * 1000.0f)) + 10.0f, 11.0f);
	}
	// VR_AGK_Keys(vr_agpc_g, vr_agpc_p);
	qc::VR_AGK_Keys (G->vr_agpc_g, G->vr_agpc_p);
	// return vr_agk_rp;
	return G->vr_agk_rp;
}

// vr_armedgrunt_posecat_test.qc:78
Str VR_AGPC_KeyCmd (float code, glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPC_KeyCmd);
	float part;
	int s;
	glm::vec3 v;
	// string s = sprintf("vr_agrunt_pose_key %g", code);
	s = bi::sprintf (qstr::vr_agrunt_pose_key_g, code).id ();
	// for(float part = 11; part <= 17; part++)
	part = 11.0f;
	for (;;)
	{
		frame.loop ();
		if (!(part <= 17.0f))
			break;
		// vector v = weapondrawnpose(world, code, part);
		v = bi::weapondrawnpose (G->world, code, part);
		// if(part == 11) { v = v + d; }
		if (part == 11.0f)
		{
			v = v + d;
		}
		// s = strcat(s, sprintf(" %g %g %g", v_x, v_y, v_z));
		bi::sprintf (qstr::g_g_g, v.x, v.y, v.z);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		// }
		part = part + 1.0f;
	}
	// return strcat(s, "\n");
	return bi::strcat (Str (s), qstr::nl);
}

// vr_armedgrunt_posecat_test.qc:95
float VR_AGPC_PistolAim (float kind)
{
	const FnFrame frame (fnum::VR_AGPC_PistolAim);
	// float(float kind) VR_AGPC_PistolAim = { return kind * VR_AGK_KIND + VR_AGK_PISTOL * 1000 + 10; };
	return ((kind * 100000.0f) + 17000.0f) + 10.0f;
}

// vr_armedgrunt_posecat_test.qc:98
void VR_AGPC_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPC_Frame);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float k, i, code, n, c, moved, wrong, pistol, ok, g1, e1, g0, e2, g2, t0;
	int ternary, ternary_77512, ternary_77513;
	glm::vec3 d, now, v0;
	// if(vr_agpc_step == 0)
	if (G->vr_agpc_step == 0.0f)
	{
		// vr_agpc_g = spawn();
		G->vr_agpc_g = Ent (bi::spawn ().ofs ());
		// vr_agpc_p = spawn();
		G->vr_agpc_p = Ent (bi::spawn ().ofs ());
		// vr_agpc_p.owner = vr_agpc_g;
		G->vr_agpc_p.set (&qfields::owner, G->vr_agpc_g);
		// float n = 0;
		n = 0.0f;
		// for(k = 0; k < VR_AM_GUN_KINDS; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < qk::VR_AM_GUN_KINDS))
				break;
			// for(i = 0; i < VR_AGPC_N; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < qk::VR_AGPC_N))
					break;
				// code = VR_AGPC_Code(i);
				code = qc::VR_AGPC_Code (i);
				// float c = VR_AGPC_Class(k, code);
				c = qc::VR_AGPC_Class (k, code);
				// VR_AGT_Check(sprintf("agcat %s %s (%g): class %g, want %g", k ? "enforcer" : "grunt", VR_AGPC_Name(code),
				if (k != 0.0f)
				{
					ternary = qstr::enforcer.id ();
				}
				else
				{
					ternary = qstr::grunt.id ();
				}
				I (OFS_RETURN) = qc::VR_AGPC_Name (code).id ();
				// code, c, VR_AGPC_Want(code)), c == VR_AGPC_Want(code));
				t0 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::VR_AGPC_Want (code);
				bi::sprintf (qstr::agcat_s_s_g_class_g, ternary, t0, code, c, F (OFS_RETURN));
				t0 = F (OFS_RETURN);
				t1 = c == qc::VR_AGPC_Want (code);
				qc::VR_AGT_Check (Str (QI (t0)), t1);
				// n++;
				n = n + 1.0f;
				// vr_agpc_rp0[k * 32 + i] = VR_AGPC_Rp(k, code);
				t0 = ((k * 32.0f) + i) * 3.0f;
				QSETV (OFS_RETURN, qc::VR_AGPC_Rp (k, code));
				game::ref (G->vr_agpc_rp0, t0 / 3.0f) = QV (OFS_RETURN);
				// }
				i = i + 1.0f;
			}
			// }
			k = k + 1.0f;
		}
		// VR_AGT_Print(sprintf("agcat: %g weapons x kinds", n));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::agcat_g_weapons_x_kinds, n).bits ())));
		// vr_agpc_want = weapondrawnpose(world, VR_AGPC_PistolAim(0), 11) + '5 0 0';
		F (OFS_RETURN) = qc::VR_AGPC_PistolAim (0.0f);
		G->vr_agpc_want = bi::weapondrawnpose (G->world, F (OFS_RETURN), 11.0f) + glm::vec3 (5.0f, 0.0f, 0.0f);
		// for(k = 0; k < VR_AM_GUN_KINDS; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < qk::VR_AM_GUN_KINDS))
				break;
			// localcmd(VR_AGPC_KeyCmd(VR_AGPC_PistolAim(k), '5 0 0'));
			bi::localcmd (Str (QI (qc::VR_AGPC_KeyCmd (qc::VR_AGPC_PistolAim (k), glm::vec3 (5.0f, 0.0f, 0.0f)).bits ())));
			// }
			k = k + 1.0f;
		}
		// vr_agpc_wait = 0;
		G->vr_agpc_wait = 0.0f;
		// vr_agpc_step = 1;
		G->vr_agpc_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agpc_step == 1)
	if (G->vr_agpc_step == 1.0f)
	{
		// if(vlen(weapondrawnpose(world, VR_AGPC_PistolAim(0), 11) - vr_agpc_want) > 0.01)
		F (OFS_RETURN) = qc::VR_AGPC_PistolAim (0.0f);
		bi::weapondrawnpose (G->world, F (OFS_RETURN), 11.0f);
		t0 = qbi::vlen (QV (OFS_RETURN) - G->vr_agpc_want) > 0.00999999978f;
		if (QI (t0))
		{
			// if(++vr_agpc_wait > 30)
			G->vr_agpc_wait = G->vr_agpc_wait + 1.0f;
			if (G->vr_agpc_wait > 30.0f)
			{
				// VR_AGT_Check("agcat key: the Pistol Aim key never set (timed out)", FALSE);
				qc::VR_AGT_Check (qstr::agcat_key_the_pistol_aim_key, 0.0f);
				// vr_agpc_step = 3;
				G->vr_agpc_step = 3.0f;
			}
			// return;
			return;
		}
		// float moved = 0;
		moved = 0.0f;
		// float wrong = 0;
		wrong = 0.0f;
		// for(k = 0; k < VR_AM_GUN_KINDS; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < qk::VR_AM_GUN_KINDS))
				break;
			// for(i = 0; i < VR_AGPC_N; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < qk::VR_AGPC_N))
					break;
				// code = VR_AGPC_Code(i);
				code = qc::VR_AGPC_Code (i);
				// vector d = VR_AGPC_Rp(k, code) - vr_agpc_rp0[k * 32 + i];
				QSETV (OFS_RETURN, qc::VR_AGPC_Rp (k, code));
				v0 = QV (OFS_RETURN);
				d = v0 - game::at (G->vr_agpc_rp0, (((k * 32.0f) + i) * 3.0f) / 3.0f);
				// float pistol = VR_AGPC_Want(code) == VR_AGK_PISTOL;
				pistol = qc::VR_AGPC_Want (code) == 17.0f;
				// float ok = pistol ? vlen(d - '5 0 0') < 0.01 : vlen(d) < 0.001;
				if (pistol != 0.0f)
				{
					ternary_77512 = QI (qbi::vlen (d - glm::vec3 (5.0f, 0.0f, 0.0f)) < 0.00999999978f);
				}
				else
				{
					ternary_77512 = QI (qbi::vlen (d) < 0.00100000005f);
				}
				ok = QF (ternary_77512);
				// moved = moved + (vlen(d) > 0.001);
				t0 = qbi::vlen (d) > 0.00100000005f;
				moved = moved + t0;
				// if(!ok)
				if (!QI (ok))
				{
					// wrong++;
					wrong = wrong + 1.0f;
					// VR_AGT_Print(sprintf("agcat key: %s %s moved %v (pistol %g)", k ? "enforcer" : "grunt",
					if (k != 0.0f)
					{
						ternary_77513 = qstr::enforcer.id ();
					}
					else
					{
						ternary_77513 = qstr::grunt.id ();
						// VR_AGPC_Name(code), d, pistol));
					}
					I (OFS_RETURN) = qc::VR_AGPC_Name (code).id ();
					qc::VR_AGT_Print (Str (QI (
					    bi::sprintf (qstr::agcat_key_s_s_moved_v, ternary_77513, F (OFS_RETURN), d, pistol).bits ())));
				}
				// }
				i = i + 1.0f;
			}
			// }
			k = k + 1.0f;
		}
		// moved, 3 * VR_AM_GUN_KINDS, wrong), moved == 3 * VR_AM_GUN_KINDS && !wrong);
		bi::sprintf (qstr::agcat_key_the_pistol_aim_key_2, moved, 6.0f, wrong);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((moved == 6.0f) && (!wrong)));
		// for(k = 0; k < VR_AM_GUN_KINDS; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < qk::VR_AM_GUN_KINDS))
				break;
			// localcmd(sprintf("vr_agrunt_pose_key %g reset\n", VR_AGPC_PistolAim(k)));
			F (OFS_RETURN) = qc::VR_AGPC_PistolAim (k);
			bi::localcmd (bi::sprintf (qstr::vr_agrunt_pose_key_g_reset, F (OFS_RETURN)));
			// }
			k = k + 1.0f;
		}
		// vr_agpc_wait = 0;
		G->vr_agpc_wait = 0.0f;
		// vr_agpc_step = 2;
		G->vr_agpc_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agpc_step == 2)
	if (G->vr_agpc_step == 2.0f)
	{
		// vector now = VR_AGPC_Rp(0, WID_NAILPISTOL); // (the nail pistol: i 25)
		now = qc::VR_AGPC_Rp (0.0f, 29.0f);
		// if(vlen(now - vr_agpc_rp0[25]) > 0.001 && ++vr_agpc_wait <= 30)
		t0 = qbi::vlen (now - G->vr_agpc_rp0[25]) > 0.00100000005f;
		if (QI (t0))
		{
			G->vr_agpc_wait = G->vr_agpc_wait + 1.0f;
			t1 = G->vr_agpc_wait <= 30.0f;
		}
		if (t0 && t1)
		{
			// return;
			return;
		}
		// VR_AGT_Check(sprintf("agcat key: reset, the grunt's nail pistol %v (was %v)", now, vr_agpc_rp0[25]),
		bi::sprintf (qstr::agcat_key_reset_the_grunt_s, now, G->vr_agpc_rp0[25]);
		// vlen(now - vr_agpc_rp0[25]) < 0.001);
		t0 = F (OFS_RETURN);
		t1 = qbi::vlen (now - G->vr_agpc_rp0[25]) < 0.00100000005f;
		qc::VR_AGT_Check (Str (QI (t0)), t1);
		// vr_agpc_step = 3;
		G->vr_agpc_step = 3.0f;
	}
	// cvar_set("vr_agrunt_posecat_grunt_nailpistol", "1");
	bi::cvar_set (qstr::vr_agrunt_posecat_grunt_nailpistol, qstr::n1);
	// float g1 = VR_AGPC_Class(0, WID_NAILPISTOL);
	g1 = qc::VR_AGPC_Class (0.0f, 29.0f);
	// float e1 = VR_AGPC_Class(1, WID_NAILPISTOL);
	e1 = qc::VR_AGPC_Class (1.0f, 29.0f);
	// cvar_set("vr_agrunt_posecat_grunt_nailpistol", "0");
	bi::cvar_set (qstr::vr_agrunt_posecat_grunt_nailpistol, qstr::n0);
	// float g0 = VR_AGPC_Class(0, WID_NAILPISTOL);
	g0 = qc::VR_AGPC_Class (0.0f, 29.0f);
	// cvar_set("vr_agrunt_posecat_enforcer_rocket", "4"); // (a sprayer)
	bi::cvar_set (qstr::vr_agrunt_posecat_enforcer_rocket, qstr::n4);
	// float e2 = VR_AGPC_Class(1, WID_ROCKET_LAUNCHER);
	e2 = qc::VR_AGPC_Class (1.0f, 10.0f);
	// float g2 = VR_AGPC_Class(0, WID_ROCKET_LAUNCHER);
	g2 = qc::VR_AGPC_Class (0.0f, 10.0f);
	// cvar_set("vr_agrunt_posecat_enforcer_rocket", "0");
	bi::cvar_set (qstr::vr_agrunt_posecat_enforcer_rocket, qstr::n0);
	// "Sprayer -> %g (grunt's %g)", g1, e1, g0, e2, g2), g1 == VR_AGK_GUN && e1 == VR_AGK_PISTOL && g0 == VR_AGK_PISTOL
	bi::sprintf (qstr::agcat_override_grunt_nail_pistol_rifle, g1, e1, g0, e2, g2);
	t0 = (g1 == 1.0f) && (e1 == 17.0f);
	t0 = t0 && (g0 == 17.0f);
	// && e2 == VR_AGK_PISTOL + 2 && g2 == VR_AGK_PISTOL + 1);
	t0 = t0 && (e2 == 19.0f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (g2 == 18.0f)));
	// remove(vr_agpc_g);
	bi::remove (G->vr_agpc_g);
	// remove(vr_agpc_p);
	bi::remove (G->vr_agpc_p);
	// vr_agpc_step = 0;
	G->vr_agpc_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGPC_Want ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPC_Want (F (OFS_PARM0));
}
void VR_AGPC_Code ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPC_Code (F (OFS_PARM0));
}
void VR_AGPC_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPC_Name (F (OFS_PARM0)).id ();
}
void VR_AGPC_Class ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPC_Class (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGPC_Rp ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGPC_Rp (F (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AGPC_KeyCmd ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPC_KeyCmd (F (OFS_PARM0), QV (OFS_PARM1)).id ();
}
void VR_AGPC_PistolAim ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPC_PistolAim (F (OFS_PARM0));
}
void VR_AGPC_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPC_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
