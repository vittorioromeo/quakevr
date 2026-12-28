// vr_impacts_test.cpp -- the game code of QuakeC's vr_impacts_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ImpTest_Target = 4688;
constexpr int VR_ImpTest_One = 4689;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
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


// vr_impacts_test.qc:16
Ent VR_ImpTest_Target (float i, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ImpTest_Target);
	int ternary, ternary_77505, ternary_77506, ternary_77507, ternary_77508;
	if (i == 0.0f)
	{
		return G->world;
	}
	int e = bi::spawn ().ofs ();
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
	if (i == 6.0f)
	{
		Ent (e).set (&qfields::vr_shootnade, 1.0f);
	}
	Ent (e).set (&qfields::takedamage, qk::DAMAGE_YES);
	bi::setorigin (Ent (e), xAt);
	return Ent (e);
}

// vr_impacts_test.qc:37
void VR_ImpTest_One (float k, Ent t, glm::vec3 at, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ImpTest_One);
	glm::vec3 dir = qbi::normalize (at - E (xFrom)->origin);
	G->vr_imptest_calls = G->vr_imptest_calls + 1.0f;
	bi::bprint (bi::sprintf (qstr::imptest_ladder_g_on_s_nl, k, t == G->world ? qstr::world.id () : E (t)->classname.id ()));
	int oself = G->self.ofs ();
	if (k == 1.0f)
	{
		qc::ClearMultiDamage ();
		G->trace_ent = t;
		G->trace_endpos = at;
		G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - dir;
		qc::TraceAttack (12.0f, dir);
		qc::ClearMultiDamage ();
		return;
	}
	if (k == 2.0f)
	{
		int m = bi::spawn ().ofs ();
		Ent (m).set (&qfields::classname, qstr::vr_imptest_nail);
		bi::setorigin (Ent (m), at - (dir * 4.0f));
		Ent (m).set (&qfields::velocity, dir * 1000.0f);
		G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - dir;
		G->self = Ent (m);
		G->other = t;
		qc::spawn_touchblood (game::self (), 9.0f);
		G->self = Ent (oself);
		bi::remove (Ent (m));
		return;
	}
	if (k == 3.0f)
	{
		qc::VR_HitBlood (t, at, dir * -200.0f, 20.0f);
		return;
	}
	if (k == 4.0f)
	{
		float fl = qc::VR_HitNonFlesh (t, at, dir, 15.0f);
		bi::bprint (bi::sprintf (qstr::imptest_nonflesh_g_nl, fl));
		return;
	}
	if (k == 5.0f)
	{
		qc::VR_HitBloodSplash (t, at, 25.0f);
		return;
	}
	if (k == 6.0f)
	{
		qc::VR_Blunt_HitLayer (xFrom, qk::CHAN_AUTO, t);
		return;
	}
	if (k == 7.0f)
	{
		float t0 = qc::VR_Melee_HitSoundOn (game::self (), t, qstr::player_axhit1_wav, 1.0f).bits ();
		bi::bprint (bi::sprintf (qstr::imptest_melee_sound_blade_s_blunt,
		                         t0,
		                         qc::VR_Melee_HitSoundOn (game::self (), t, qstr::fisthit_wav, 0.0f).bits ()));
		return;
	}
	if (k == 8.0f)
	{
		qc::VR_Saw_HitFx (t, qc::VR_MaterialOf (t), at, 4.0f, 1.0f);
	}
}

// vr_impacts_test.qc:94
void VR_ImpTest_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QCCpp_EnterFn (vm, 4690);
	constexpr int l_spots = 77515;
	constexpr int l_targets = 77508;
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
	I (g::parm0) = I (g::cvarh_vr_impact_qc_test);
	QCPP_BUILTIN (342884, 1, 241); // cvar_hget
	I (l_ask) = I (l_return);
	if (!I (l_ask))
	{
		QCPP_RETURN (0, 342887);
		return;
	}
	I (g::parm0) = qstr::vr_impact_qc_test.id ();
	I (g::parm1) = qstr::n0.id ();
	QCPP_BUILTIN (342890, 2, 49); // cvar_set
	I (g::parm0) = I (g::world);
	I (g::parm1) = I (g::classname);
	I (g::parm2) = qstr::player.id ();
	QCPP_BUILTIN (342894, 3, 17); // find
	I (l_p) = I (l_return);
	F (l_locked_8383) = I (l_p) == I (g::world);
	if (I (l_locked_8383))
	{
		QCPP_RETURN (0, 342898);
		return;
	}
	I (g::parm0) = I (g::cvarh_vr_debug_impacts);
	QCPP_BUILTIN (342900, 1, 241); // cvar_hget
	I (l_dbg) = I (l_return);
	I (g::parm0) = qstr::vr_debug_impacts.id ();
	I (g::parm1) = qstr::n1.id ();
	QCPP_BUILTIN (342904, 2, 49); // cvar_set
	I (l_locked_8383) = QCPP_LOAD (I (l_p), fld::angles_y);
	QCPP_MULVF (g::parm0, 53614, l_locked_8383);
	QCPP_BUILTIN (342907, 1, 2); // makevectors
	QCPP_VSTORE (l_fwd, g::v_forward);
	QCPP_VSTORE (l_right, g::v_right);
	// for(i = 0; i < VR_IMPTEST_TARGETS; i++)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_8383) = F (l_i) < F (g::VR_IMPTEST_TARGETS_);
		if (!I (l_locked_8383))
			break;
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
		QSETV (l_spots + game::arrayIndex (F (OFS_PARM0), 7) * 3, QV (OFS_PARM1));
		F (l_locked_8383) = F (l_i) * 3.0f;
		F (g::parm0) = F (l_locked_8383) / 3.0f;
		QSETV (OFS_RETURN, QV (l_spots + game::arrayIndex (F (OFS_PARM0), 7) * 3));
		I (g::parm0) = I (l_i);
		QCPP_VSTORE (g::parm1, l_return);
		QCPP_CALL (342930, 2, game::entry<qc::VR_ImpTest_Target>);
		I (g::parm0) = I (l_i);
		I (g::parm1) = I (g::return_);
		I (l_locked_8383) = I (g::return_);
		I (l_targets + game::arrayIndex (F (OFS_PARM0), 7)) = I (OFS_PARM1);
		F (l_i) = F (l_i) + 1.0f;
	}
	F (g::vr_imptest_calls) = 0.0f;
	F (l_k) = 1.0f;
	for (;;)
	{
		F (l_locked_8383) = F (l_k) <= 8.0f;
		if (!I (l_locked_8383))
			break;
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
				I (l_locked_8383) = QCPP_LOAD (I (l_p), fld::angles_y);
				QCPP_MULVF (g::parm0, 53614, l_locked_8383);
				QCPP_BUILTIN (342950, 1, 2); // makevectors
				I (g::parm0) = I (l_i);
				I (OFS_RETURN) = I (l_targets + game::arrayIndex (F (OFS_PARM0), 7));
				F (l_locked_8383) = F (l_i) * 3.0f;
				F (g::parm0) = F (l_locked_8383) / 3.0f;
				I (l_locked_8383) = I (g::return_);
				QSETV (OFS_RETURN, QV (l_spots + game::arrayIndex (F (OFS_PARM0), 7) * 3));
				I (g::parm0) = I (l_k);
				I (g::parm1) = I (l_locked_8383);
				QCPP_VSTORE (g::parm2, l_return);
				I (g::parm3) = I (l_p);
				QCPP_CALL (342961, 4, game::entry<qc::VR_ImpTest_One>);
				F (l_i) = F (l_i) + 1.0f;
			}
		}
		F (l_k) = F (l_k) + 1.0f;
	}
	// for(i = 1; i < VR_IMPTEST_TARGETS; i++)
	F (l_i) = 1.0f;
	for (;;)
	{
		F (l_locked_8383) = F (l_i) < F (g::VR_IMPTEST_TARGETS_);
		if (!I (l_locked_8383))
			break;
		I (g::parm0) = I (l_i);
		I (OFS_RETURN) = I (l_targets + game::arrayIndex (F (OFS_PARM0), 7));
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (342972, 1, 14); // remove
		F (l_i) = F (l_i) + 1.0f;
	}
	I (g::parm0) = I (l_dbg);
	QCPP_BUILTIN (342976, 1, 23); // ftos
	I (g::parm0) = qstr::vr_debug_impacts.id ();
	I (g::parm1) = I (l_return);
	QCPP_BUILTIN (342979, 2, 49); // cvar_set
	I (g::parm0) = PR_SetEngineString ("imptest: %g calls\n");
	I (g::parm1) = I (g::vr_imptest_calls);
	QCPP_BUILTIN (342982, 2, 65); // sprintf
	I (g::parm0) = I (l_return);
	QCPP_BUILTIN (342984, 1, 21); // bprint
	QCPP_RETURN (0, 342985);
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
