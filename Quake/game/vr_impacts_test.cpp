// vr_impacts_test.cpp -- the game code of QuakeC's vr_impacts_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_impacts_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int parm0 = 4;
constexpr int cvarh_vr_impact_qc_test = 2802;
constexpr int parm1 = 7;
constexpr int world = 30;
constexpr int classname = 188;
constexpr int parm2 = 10;
constexpr int cvarh_vr_debug_impacts = 2153;
constexpr int v_forward = 59;
constexpr int v_right = 65;
constexpr int VR_IMPTEST_TARGETS_ = 636;
constexpr int return_ = 1;
constexpr int vr_imptest_calls = 18265;
constexpr int parm3 = 13;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int origin = 10;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ImpTest_Target = 4688;
constexpr int VR_ImpTest_One = 4689;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm imptest_ladder_g_on_s_nl {61288}; // "imptest: ladder %g on %s\n"
constexpr game::StrImm imptest_melee_sound_blade_s_blunt {61291}; // "imptest: melee sound blade %s, blunt %s\n"
constexpr game::StrImm imptest_nonflesh_g_nl {61290}; // "imptest: nonflesh %g\n"
constexpr game::StrImm light_torch_small_walltorch {55270}; // "light_torch_small_walltorch"
constexpr game::StrImm misc_explobox {55114}; // "misc_explobox"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm n0 {45497}; // "0"
constexpr game::StrImm n1 {45459}; // "1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_axhit1_wav {61173}; // "player/axhit1.wav"
constexpr game::StrImm vr_crate_piece {55119}; // "vr_crate_piece"
constexpr game::StrImm vr_debug_impacts {51815}; // "vr_debug_impacts"
constexpr game::StrImm vr_impact_qc_test {52464}; // "vr_impact_qc_test"
constexpr game::StrImm vr_imptest_flesh {61286}; // "vr_imptest_flesh"
constexpr game::StrImm vr_imptest_grenade {61287}; // "vr_imptest_grenade"
constexpr game::StrImm vr_imptest_nail {61289}; // "vr_imptest_nail"
constexpr game::StrImm world {58106}; // "world"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_impacts_test.qc:112
void ArraySet_spots (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24929);
	constexpr int l_spots = 77515;
	// vector spots[7];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 7.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					QSETV (l_spots, value___);
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					QSETV (l_spots + 3, value___);
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					QSETV (l_spots + 6, value___);
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				QSETV (l_spots + 9, value___);
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				QSETV (l_spots + 12, value___);
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				QSETV (l_spots + 15, value___);
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				QSETV (l_spots + 18, value___);
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_impacts_test.qc:112
void ArrayGet_spots (float __indexg)
{
	QCPP_ENTERF (24930);
	constexpr int l_spots = 77515;
	// vector spots[7];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_spots);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_spots + 3);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_spots + 6);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (l_spots + 9);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_spots + 12);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_spots + 15);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_spots + 18);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 7.0f));
	QCPP_RETURNG (l_spots + 18);
	return;
}

// vr_impacts_test.qc:111
void ArraySet_targets (float indexs___, int value___)
{
	QCPP_ENTERF (24931);
	constexpr int l_targets = 77508;
	// entity targets[7];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 7.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					I (l_targets) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					I (l_targets + 1) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					I (l_targets + 2) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				I (l_targets + 3) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				I (l_targets + 4) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				I (l_targets + 5) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				I (l_targets + 6) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_impacts_test.qc:111
void ArrayGet_targets (float __indexg)
{
	QCPP_ENTERF (24932);
	constexpr int l_targets = 77508;
	// entity targets[7];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_targets);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_targets + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_targets + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (l_targets + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_targets + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_targets + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_targets + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 7.0f));
	QCPP_RETURNG (l_targets + 6);
	return;
}

// vr_impacts_test.qc:112
void ArrayGet_spots_24933 (float __indexg)
{
	QCPP_ENTERF (24933);
	constexpr int l_spots = 77515;
	// vector spots[7];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_spots);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_spots + 3);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_spots + 6);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (l_spots + 9);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_spots + 12);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_spots + 15);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_spots + 18);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 7.0f));
	QCPP_RETURNG (l_spots + 18);
	return;
}

// vr_impacts_test.qc:111
void ArrayGet_targets_24934 (float __indexg)
{
	QCPP_ENTERF (24934);
	constexpr int l_targets = 77508;
	// entity targets[7];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_targets);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_targets + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_targets + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (l_targets + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_targets + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_targets + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_targets + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 7.0f));
	QCPP_RETURNG (l_targets + 6);
	return;
}


// vr_impacts_test.qc:16
Ent VR_ImpTest_Target (float i, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ImpTest_Target);
	int e, ternary, ternary_77505, ternary_77506, ternary_77507, ternary_77508;
	// if(i == 0)
	if (i == 0.0f)
	{
		// return world;
		return G->world;
	}
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = i == 1 ? "vr_crate_piece" : (i == 2 ? "misc_explobox" : (i == 3 ? "vr_imptest_flesh" :
	if (i == 1.0f)
	{
		ternary = qstr::vr_crate_piece.id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77505 = qstr::misc_explobox.id ();
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77506 = qstr::vr_imptest_flesh.id ();
				// (i == 4 ? "monster_knight" : (i == 5 ? "light_torch_small_walltorch" : "vr_imptest_grenade"))));
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77507 = qstr::monster_knight.id ();
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77508 = qstr::light_torch_small_walltorch.id ();
					}
					else
					{
						ternary_77508 = qstr::vr_imptest_grenade.id ();
					}
					ternary_77507 = ternary_77508;
				}
				ternary_77506 = ternary_77507;
			}
			ternary_77505 = ternary_77506;
		}
		ternary = ternary_77505;
	}
	Ent (e).set (&qfields::classname, game::Str (ternary));
	// if(i == 6)
	if (i == 6.0f)
	{
		// e.vr_shootnade = 1;
		Ent (e).set (&qfields::vr_shootnade, 1.0f);
	}
	// e.takedamage = DAMAGE_YES;
	Ent (e).set (&qfields::takedamage, G->TRUE_);
	// setorigin(e, xAt);
	bi::setorigin (Ent (e), xAt);
	// return e;
	return Ent (e);
}

// vr_impacts_test.qc:37
void VR_ImpTest_One (float k, Ent t, glm::vec3 at, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ImpTest_One);
	float fl, t0;
	int ternary, oself, m;
	glm::vec3 dir;
	// vector dir = normalize(at - xFrom.origin);
	dir = qbi::normalize (at - E (xFrom)->origin);
	// vr_imptest_calls++;
	G->vr_imptest_calls = G->vr_imptest_calls + 1.0f;
	// bprint(sprintf("imptest: ladder %g on %s\n", k, t == world ? "world" : t.classname));
	if (t == G->world)
	{
		ternary = qstr::world.id ();
	}
	else
	{
		ternary = E (t)->classname.id ();
	}
	bi::bprint (bi::sprintf (qstr::imptest_ladder_g_on_s_nl, k, ternary));
	// entity oself = self;
	oself = G->self.ofs ();
	// if(k == 1)
	if (k == 1.0f)
	{
		// ClearMultiDamage();
		qc::ClearMultiDamage ();
		// trace_ent = t;
		G->trace_ent = t;
		// trace_endpos = at;
		G->trace_endpos = at;
		// trace_plane_normal = -dir;
		G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - dir;
		// TraceAttack(12, dir);
		qc::TraceAttack (12.0f, dir);
		// ClearMultiDamage();
		qc::ClearMultiDamage ();
		// };
		return;
	}
	// else if(k == 2)
	if (k == 2.0f)
	{
		// entity m = spawn();
		m = bi::spawn ().ofs ();
		// m.classname = "vr_imptest_nail";
		Ent (m).set (&qfields::classname, qstr::vr_imptest_nail);
		// setorigin(m, at - dir * 4);
		bi::setorigin (Ent (m), at - (dir * 4.0f));
		// m.velocity = dir * 1000;
		Ent (m).set (&qfields::velocity, dir * 1000.0f);
		// trace_plane_normal = -dir;
		G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - dir;
		// self = m;
		G->self = Ent (m);
		// other = t;
		G->other = t;
		// spawn_touchblood(9);
		qc::spawn_touchblood (game::self (), 9.0f);
		// self = oself;
		G->self = Ent (oself);
		// remove(m);
		bi::remove (Ent (m));
		// };
		return;
	}
	// else if(k == 3)
	if (k == 3.0f)
	{
		// VR_HitBlood(t, at, dir * -200, 20);
		qc::VR_HitBlood (t, at, dir * -200.0f, 20.0f);
		// };
		return;
	}
	// else if(k == 4)
	if (k == 4.0f)
	{
		// float fl = VR_HitNonFlesh(t, at, dir, 15);
		fl = qc::VR_HitNonFlesh (t, at, dir, 15.0f);
		// bprint(sprintf("imptest: nonflesh %g\n", fl));
		bi::bprint (bi::sprintf (qstr::imptest_nonflesh_g_nl, fl));
		// };
		return;
	}
	// else if(k == 5)
	if (k == 5.0f)
	{
		// VR_HitBloodSplash(t, at, 25);
		qc::VR_HitBloodSplash (t, at, 25.0f);
		// };
		return;
	}
	// else if(k == 6)
	if (k == 6.0f)
	{
		// VR_Blunt_HitLayer(xFrom, CHAN_AUTO, t);
		qc::VR_Blunt_HitLayer (xFrom, G->cVR_OffHand, t);
		// };
		return;
	}
	// else if(k == 7)
	if (k == 7.0f)
	{
		// bprint(sprintf("imptest: melee sound blade %s, blunt %s\n", VR_Melee_HitSoundOn(t, "player/axhit1.wav", TRUE),
		// VR_Melee_HitSoundOn(t, "fisthit.wav", FALSE)));
		t0 = qc::VR_Melee_HitSoundOn (game::self (), t, qstr::player_axhit1_wav, G->TRUE_).bits ();
		bi::bprint (bi::sprintf (qstr::imptest_melee_sound_blade_s_blunt,
		                         t0,
		                         qc::VR_Melee_HitSoundOn (game::self (), t, qstr::fisthit_wav, G->cVR_OffHand).bits ()));
		// };
		return;
	}
	// else if(k == 8)
	if (k == 8.0f)
	{
		// VR_Saw_HitFx(t, VR_MaterialOf(t), at, 4, 1);
		qc::VR_Saw_HitFx (t, qc::VR_MaterialOf (t), at, 4.0f, 1.0f);
	}
	// };
}

// vr_impacts_test.qc:94
void VR_ImpTest_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QCCpp_EnterFn (vm, 4690);
	constexpr int l_ask = 77499;
	constexpr int l_return = 1;
	constexpr int l_p = 77500;
	constexpr int l_locked_8383 = 77541;
	constexpr int l_dbg = 77501;
	constexpr int l_fwd = 77502;
	constexpr int l_right = 77505;
	constexpr int l_i = 77536;
	constexpr int l_locked_8360 = 77538;
	constexpr int l_k = 77537;
	// float ask = cvar_hget(cvarh_vr_impact_qc_test);
	I (g::parm0) = I (g::cvarh_vr_impact_qc_test);
	QCPP_BUILTIN (342884, 1, 241); // cvar_hget
	I (l_ask) = I (l_return);
	// if(!ask)
	if (!I (l_ask))
	{
		// return;
		QCPP_RETURN (0, 342887);
		return;
	}
	// cvar_set("vr_impact_qc_test", "0");
	I (g::parm0) = qstr::vr_impact_qc_test.id ();
	I (g::parm1) = qstr::n0.id ();
	QCPP_BUILTIN (342890, 2, 49); // cvar_set
	// entity p = VR_Player();
	I (g::parm0) = I (g::world);
	I (g::parm1) = I (g::classname);
	I (g::parm2) = qstr::player.id ();
	QCPP_BUILTIN (342894, 3, 17); // find
	I (l_p) = I (l_return);
	// if(p == world)
	F (l_locked_8383) = I (l_p) == I (g::world);
	if (I (l_locked_8383))
	{
		// return;
		QCPP_RETURN (0, 342898);
		return;
	}
	// float dbg = cvar_hget(cvarh_vr_debug_impacts);
	I (g::parm0) = I (g::cvarh_vr_debug_impacts);
	QCPP_BUILTIN (342900, 1, 241); // cvar_hget
	I (l_dbg) = I (l_return);
	// cvar_set("vr_debug_impacts", "1");
	I (g::parm0) = qstr::vr_debug_impacts.id ();
	I (g::parm1) = qstr::n1.id ();
	QCPP_BUILTIN (342904, 2, 49); // cvar_set
	// makevectors('0 1 0' * p.angles_y);
	I (l_locked_8383) = QCPP_LOAD (I (l_p), fld::angles_y);
	QCPP_MULVF (g::parm0, 53614, l_locked_8383);
	QCPP_BUILTIN (342907, 1, 2); // makevectors
	// vector fwd = v_forward;
	QCPP_VSTORE (l_fwd, g::v_forward);
	// vector right = v_right;
	QCPP_VSTORE (l_right, g::v_right);
	// for(i = 0; i < VR_IMPTEST_TARGETS; i++)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_8383) = F (l_i) < F (g::VR_IMPTEST_TARGETS_);
		if (!I (l_locked_8383))
			break;
		// spots[i] = p.origin + fwd * 96 + right * (i - 3) * 20 + '0 0 18';
		F (l_locked_8383) = F (l_i) * 3.0f;
		QCPP_LOADV (l_locked_8360, I (l_p), fld::origin);
		QCPP_MULVF (86227, l_fwd, 1263);
		QCPP_VADD (l_locked_8360, l_locked_8360, 86227);
		F (86250) = F (l_i) - 3.0f;
		QCPP_MULVF (86227, l_right, 86250);
		QCPP_MULVF (86227, 86227, 692);
		QCPP_VADD (l_locked_8360, l_locked_8360, 86227);
		QCPP_VADD (l_locked_8360, l_locked_8360, 55787);
		F (g::parm0) = F (l_locked_8383) / 3.0f;
		QCPP_VSTORE (g::parm1, l_locked_8360);
		QCPP_CALL (342924, 2, qct::ArraySet_spots);
		// targets[i] = VR_ImpTest_Target(i, spots[i]);
		F (l_locked_8383) = F (l_i) * 3.0f;
		F (g::parm0) = F (l_locked_8383) / 3.0f;
		QCPP_CALL (342927, 1, qct::ArrayGet_spots);
		I (g::parm0) = I (l_i);
		QCPP_VSTORE (g::parm1, l_return);
		QCPP_CALL (342930, 2, qct::VR_ImpTest_Target);
		I (g::parm0) = I (l_i);
		I (g::parm1) = I (g::return_);
		I (l_locked_8383) = I (g::return_);
		QCPP_CALL (342934, 2, qct::ArraySet_targets);
		// }
		F (l_i) = F (l_i) + 1.0f;
	}
	// vr_imptest_calls = 0;
	F (g::vr_imptest_calls) = 0.0f;
	// for(k = 1; k <= 8; k++)
	F (l_k) = 1.0f;
	for (;;)
	{
		F (l_locked_8383) = F (l_k) <= 8.0f;
		if (!I (l_locked_8383))
			break;
		// if(ask == 9 || ask == k)
		F (l_locked_8383) = F (l_ask) == 9.0f;
		F (86250) = F (l_ask) == F (l_k);
		F (l_locked_8383) = F (l_locked_8383) || F (86250);
		if (I (l_locked_8383))
		{
			// for(i = 0; i < VR_IMPTEST_TARGETS; i++)
			F (l_i) = 0.0f;
			for (;;)
			{
				F (l_locked_8383) = F (l_i) < F (g::VR_IMPTEST_TARGETS_);
				if (!I (l_locked_8383))
					break;
				// makevectors('0 1 0' * p.angles_y);
				I (l_locked_8383) = QCPP_LOAD (I (l_p), fld::angles_y);
				QCPP_MULVF (g::parm0, 53614, l_locked_8383);
				QCPP_BUILTIN (342950, 1, 2); // makevectors
				// VR_ImpTest_One(k, targets[i], spots[i], p);
				I (g::parm0) = I (l_i);
				QCPP_CALL (342952, 1, qct::ArrayGet_targets);
				F (l_locked_8383) = F (l_i) * 3.0f;
				F (g::parm0) = F (l_locked_8383) / 3.0f;
				I (l_locked_8383) = I (g::return_);
				QCPP_CALL (342956, 1, qct::ArrayGet_spots_24933);
				I (g::parm0) = I (l_k);
				I (g::parm1) = I (l_locked_8383);
				QCPP_VSTORE (g::parm2, l_return);
				I (g::parm3) = I (l_p);
				QCPP_CALL (342961, 4, qct::VR_ImpTest_One);
				// }
				F (l_i) = F (l_i) + 1.0f;
			}
		}
		// }
		F (l_k) = F (l_k) + 1.0f;
	}
	// for(i = 1; i < VR_IMPTEST_TARGETS; i++)
	F (l_i) = 1.0f;
	for (;;)
	{
		F (l_locked_8383) = F (l_i) < F (g::VR_IMPTEST_TARGETS_);
		if (!I (l_locked_8383))
			break;
		// remove(targets[i]);
		I (g::parm0) = I (l_i);
		QCPP_CALL (342970, 1, qct::ArrayGet_targets_24934);
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (342972, 1, 14); // remove
		// }
		F (l_i) = F (l_i) + 1.0f;
	}
	// cvar_set("vr_debug_impacts", ftos(dbg));
	I (g::parm0) = I (l_dbg);
	QCPP_BUILTIN (342976, 1, 23); // ftos
	I (g::parm0) = qstr::vr_debug_impacts.id ();
	I (g::parm1) = I (l_return);
	QCPP_BUILTIN (342979, 2, 49); // cvar_set
	// bprint(sprintf("imptest: %g calls\n", vr_imptest_calls));
	I (g::parm0) = PR_SetEngineString ("imptest: %g calls\n");
	I (g::parm1) = I (g::vr_imptest_calls);
	QCPP_BUILTIN (342982, 2, 65); // sprintf
	I (g::parm0) = I (l_return);
	QCPP_BUILTIN (342984, 1, 21); // bprint
	// };
	QCPP_RETURN (0, 342985);
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_spots ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_spots (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_spots ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_spots (F (OFS_PARM0));
}
void ArraySet_targets ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_targets (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_targets ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_targets (F (OFS_PARM0));
}
void ArrayGet_spots_24933 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_spots_24933 (F (OFS_PARM0));
}
void ArrayGet_targets_24934 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_targets_24934 (F (OFS_PARM0));
}
void VR_ImpTest_Target ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ImpTest_Target (F (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_ImpTest_One ()
{
	float* const qg = qcvm->globals;
	qc::VR_ImpTest_One (F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_ImpTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ImpTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
