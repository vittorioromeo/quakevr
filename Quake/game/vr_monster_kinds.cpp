// vr_monster_kinds.cpp -- the game code of QuakeC's vr_monster_kinds.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_monster_kinds.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_MONSTER_KINDS_ = 12481;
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
constexpr int VR_MonsterKind_Row = 2962;
constexpr int VR_MonsterKind_DataHere = 2963;
constexpr int VR_MonsterKinds_Helper = 2964;
constexpr int VR_MonsterKinds_Unclassified = 2965;
constexpr int VR_MonsterKinds_AllClassified = 2966;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad {57158}; // "ad_"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster {57159}; // "monster_"
constexpr game::StrImm monster_add_to_counter {57136}; // "monster_add_to_counter"
constexpr game::StrImm monster_base_enforcer {57157}; // "monster_base_enforcer"
constexpr game::StrImm monster_bbox {57142}; // "monster_bbox"
constexpr game::StrImm monster_check_gib {57143}; // "monster_check_gib"
constexpr game::StrImm monster_check_remove_corpse {57138}; // "monster_check_remove_corpse"
constexpr game::StrImm monster_deadbody_check {57144}; // "monster_deadbody_check"
constexpr game::StrImm monster_death_postcheck {57145}; // "monster_death_postcheck"
constexpr game::StrImm monster_death_precheck {57146}; // "monster_death_precheck"
constexpr game::StrImm monster_death_use {57139}; // "monster_death_use"
constexpr game::StrImm monster_eidolon_wavetrig {57154}; // "monster_eidolon_wavetrig"
constexpr game::StrImm monster_gibrandomizer {57156}; // "monster_gibrandomizer"
constexpr game::StrImm monster_icegolem_wavetrig {57155}; // "monster_icegolem_wavetrig"
constexpr game::StrImm monster_idle_sound {57147}; // "monster_idle_sound"
constexpr game::StrImm monster_kinds_s_is_not_classified {57160}; // "monster kinds: %s is not classified: a kind row of vr_mon..."
constexpr game::StrImm monster_liquid_check {57148}; // "monster_liquid_check"
constexpr game::StrImm monster_ogre_real {57140}; // "monster_ogre_real"
constexpr game::StrImm monster_sightsound {57149}; // "monster_sightsound"
constexpr game::StrImm monster_spawn {57150}; // "monster_spawn"
constexpr game::StrImm monster_spawndelay {57151}; // "monster_spawndelay"
constexpr game::StrImm monster_spawnflag_remove_corpse {57135}; // "monster_SPAWNFLAG_REMOVE_CORPSE"
constexpr game::StrImm monster_start {57152}; // "monster_start"
constexpr game::StrImm monster_targets {57153}; // "monster_targets"
constexpr game::StrImm monster_throwgib {57141}; // "monster_ThrowGib"
constexpr game::StrImm monster_use {57137}; // "monster_use"
constexpr game::StrImm precache {57134}; // "_precache"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_monster_kinds.qc:153
float VR_MonsterKind_Row (Str xCls)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonsterKind_Row);
	float i, ternary, t0;
	// for(float i = 0; i < VR_MONSTER_KINDS_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 129.0f))
			break;
		// if(VR_MONSTER_KINDS[i].cls == xCls) { return VR_MONSTER_KINDS[i].tier > 0 ? i : -1; }
		t0 = QCPP_SEQ (I (g::VR_MONSTER_KINDS_ + game::arrayIndex (i * 7.0f, 903)), xCls);
		if (QI (t0))
		{
			t0 = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((i * 7.0f) + 3.0f, 903)) > 0.0f;
			if (QI (t0))
			{
				ternary = i;
				return ternary;
			}
			ternary = -1.0f;
			return ternary;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_monster_kinds.qc:164
float VR_MonsterKind_DataHere (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonsterKind_DataHere);
	// return VR_Has(VR_MONSTER_KINDS[xRow].probe);
	return qc::VR_Has (Str (QI (F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((xRow * 7.0f) + 6.0f, 903)))));
}

// vr_monster_kinds.qc:170
float VR_MonsterKinds_Helper (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonsterKinds_Helper);
	float n, t0;
	// float n = strlen(xName);
	n = bi::strlen (xName);
	// if(n > 9 && substring(xName, n - 9, 9) == "_precache") return TRUE;
	if (n > 9.0f && QCPP_SEQ (bi::substring (xName, n - 9.0f, 9.0f).id (), qstr::precache))
	{
		return G->TRUE_;
	}
	// return xName == "monster_SPAWNFLAG_REMOVE_CORPSE" || xName == "monster_add_to_counter" || xName == "monster_use" ||
	t0 = QCPP_SEQ (xName, qstr::monster_spawnflag_remove_corpse) || QCPP_SEQ (xName, qstr::monster_add_to_counter);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_use);
	// xName == "monster_check_remove_corpse" || xName == "monster_death_use" || xName == "monster_ogre_real" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_check_remove_corpse);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_death_use);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_ogre_real);
	// xName == "monster_ThrowGib" || xName == "monster_bbox" || xName == "monster_check_gib" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_throwgib);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_bbox);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_check_gib);
	// xName == "monster_deadbody_check" || xName == "monster_death_postcheck" || xName == "monster_death_precheck" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_deadbody_check);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_death_postcheck);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_death_precheck);
	// xName == "monster_idle_sound" || xName == "monster_liquid_check" || xName == "monster_sightsound" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_idle_sound);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_liquid_check);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_sightsound);
	// xName == "monster_spawn" || xName == "monster_spawndelay" || xName == "monster_start" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_spawn);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_spawndelay);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_start);
	// xName == "monster_targets" || xName == "monster_eidolon_wavetrig" || xName == "monster_icegolem_wavetrig" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_targets);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_eidolon_wavetrig);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_icegolem_wavetrig);
	// xName == "monster_gibrandomizer" || xName == "monster_base_enforcer";
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_gibrandomizer);
	return t0 || QCPP_SEQ (xName, qstr::monster_base_enforcer);
}

// vr_monster_kinds.qc:186
float VR_MonsterKinds_Unclassified ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonsterKinds_Unclassified);
	float n, f, found, i, t0;
	int name;
	// float n = 0;
	n = 0.0f;
	// for(float f = 1; f < 1000000; f++)
	f = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(f < 1000000.0f))
			break;
		// string name = functionname(f);
		name = bi::functionname (f).id ();
		// if(name == "") break;
		if (QCPP_SEQ (name, qstr::empty))
		{
			// return n;
			return n;
		}
		// if(substring(name, 0, 3) == "ad_") name = substring(name, 3, -1);
		t0 = QCPP_SEQ (bi::substring (Str (name), 0.0f, 3.0f).id (), qstr::ad);
		if (QI (t0))
		{
			name = bi::substring (Str (name), 3.0f, -1.0f).id ();
		}
		// if(substring(name, 0, 8) != "monster_" || VR_MonsterKinds_Helper(name)) continue;
		t0 = QCPP_SNE (bi::substring (Str (name), 0.0f, 8.0f).id (), qstr::monster);
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VR_MonsterKinds_Helper (Str (name));
		}
		if (t0 || F (OFS_RETURN))
		{
			// float found = FALSE;
		}
		else
		{
			found = 0.0f;
			// for(float i = 0; i < VR_MONSTER_KINDS_N && !found; i++) { found = VR_MONSTER_KINDS[i].cls == name; }
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!((i < 129.0f) && (!found)))
					break;
				found = QCPP_SEQ (I (g::VR_MONSTER_KINDS_ + game::arrayIndex (i * 7.0f, 903)), name);
				i = i + 1.0f;
			}
			// if(!found)
			if (!QI (found))
			{
				// n++;
				n = n + 1.0f;
				// name));
				bi::dprint (bi::sprintf (qstr::monster_kinds_s_is_not_classified, name));
			}
			// }
		}
		f = f + 1.0f;
	}
	// return n;
	return n;
}

// vr_monster_kinds.qc:207
float VR_MonsterKinds_AllClassified ()
{
	const FnFrame frame (fnum::VR_MonsterKinds_AllClassified);
	float t0;
	// float() VR_MonsterKinds_AllClassified = { return !VR_MonsterKinds_Unclassified(); };
	t0 = !qc::VR_MonsterKinds_Unclassified ();
	return t0;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MonsterKind_Row ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKind_Row (Str (I (OFS_PARM0)));
}
void VR_MonsterKind_DataHere ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKind_DataHere (F (OFS_PARM0));
}
void VR_MonsterKinds_Helper ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKinds_Helper (Str (I (OFS_PARM0)));
}
void VR_MonsterKinds_Unclassified ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKinds_Unclassified ();
}
void VR_MonsterKinds_AllClassified ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKinds_AllClassified ();
}
} // namespace qct
