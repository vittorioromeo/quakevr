// cu_utility.cpp -- the game code of QuakeC's copper/cu_utility.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_utility.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_bprint2 = 21775;
constexpr int cu_bprint3 = 21776;
constexpr int cu_bprint4 = 21777;
constexpr int cu_bprint5 = 21778;
constexpr int cu_dprint2 = 21779;
constexpr int cu_dprint3 = 21780;
constexpr int cu_dprint4 = 21781;
constexpr int cu_dprint5 = 21782;
constexpr int cu_centerprintlocal = 21783;
constexpr int cu_centerprintall = 21784;
constexpr int cu_centerprintothers = 21785;
constexpr int cu_sprint_to_others = 21786;
constexpr int cu_sprint2_to_others = 21787;
constexpr int cu_sprint3_to_others = 21788;
constexpr int cu_sprint4_to_others = 21789;
constexpr int cu_sprint5_to_others = 21790;
constexpr int cu_bprint_int = 21791;
constexpr int cu_has_invis = 21792;
constexpr int cu_has_quad = 21793;
constexpr int cu_has_invuln = 21794;
constexpr int cu_has_biosuit = 21795;
constexpr int cu_findradiusplus = 21796;
constexpr int cu_findalltargets = 21797;
constexpr int cu_findalltargeters = 21798;
constexpr int cu_findunlocked = 21799;
constexpr int cu_findunlockedtarget = 21800;
constexpr int cu_precache_sound_safe = 21801;
constexpr int cu_precache_sound2_safe = 21802;
constexpr int cu_precache_model_safe = 21803;
constexpr int cu_precache_model2_safe = 21804;
constexpr int cu_precache_model3 = 21805;
constexpr int cu_precache_sound3 = 21806;
constexpr int cu_localtime = 21807;
constexpr int cu_zeroconvert = 21808;
constexpr int cu_zeroconvertdefault = 21809;
constexpr int cu_zeroconvertdefault_saturate = 21810;
constexpr int cu_playercount_convert = 21811;
constexpr int cu_BoundsCenter = 21812;
constexpr int cu_BoundsAngleSize = 21814;
constexpr int cu_BoundsTouching = 21815;
constexpr int cu_EntitiesTouching = 21816;
constexpr int cu_PlaneTest = 21818;
constexpr int cu_BoxPlaneTest = 21819;
constexpr int cu_stuffcmd_digit = 21821;
constexpr int cu_stuffcmd_int = 21822;
constexpr int cu_stuffcmd_float = 21823;
constexpr int cu_dprint_digit = 21824;
constexpr int cu_dprint_int = 21825;
constexpr int cu_dprint_float = 21826;
constexpr int cu_dprint_vector = 21827;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm colon_space {73796}; // ": "
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm dot {58847}; // "."
constexpr game::StrImm lp_space {75655}; // "( "
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm n5 {60847}; // "5"
constexpr game::StrImm n6 {56385}; // "6"
constexpr game::StrImm n7 {58852}; // "7"
constexpr game::StrImm n8 {56223}; // "8"
constexpr game::StrImm n9 {62970}; // "9"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm space_rp {75656}; // " )"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_utility.qc:7
void cu_bprint2 (Str cu_s, Str cu_ss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint2);
	game::bprint (cu_s, cu_ss);
}

// copper/cu_utility.qc:9
void cu_bprint3 (Str cu_s, Str cu_ss, Str cu_sss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint3);
	game::bprint (cu_s, cu_ss, cu_sss);
}

// copper/cu_utility.qc:11
void cu_bprint4 (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint4);
	game::bprint (cu_s, cu_ss, cu_sss, cu_ssss);
}

// copper/cu_utility.qc:13
void cu_bprint5 (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss, Str cu_sssss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint5);
	game::bprint (cu_s, cu_ss, cu_sss, cu_ssss, cu_sssss);
}

// copper/cu_utility.qc:16
void cu_dprint2 (Str cu_s, Str cu_ss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint2);
	game::dprint (cu_s, cu_ss);
}

// copper/cu_utility.qc:18
void cu_dprint3 (Str cu_s, Str cu_ss, Str cu_sss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint3);
	game::dprint (cu_s, cu_ss, cu_sss);
}

// copper/cu_utility.qc:20
void cu_dprint4 (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint4);
	game::dprint (cu_s, cu_ss, cu_sss, cu_ssss);
}

// copper/cu_utility.qc:22
void cu_dprint5 (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss, Str cu_sssss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint5);
	game::dprint (cu_s, cu_ss, cu_sss, cu_ssss, cu_sssss);
}

// copper/cu_utility.qc:26
void cu_centerprintlocal (Ent cu_who, Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_centerprintlocal);
	int cu_e = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_e)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		if (cu_e == cu_who.ofs ())
		{
			qc::centerprint (Ent (cu_e), cu_s);
		}
		else
		{
			glm::vec3 cu_dir = E (cu_e)->origin - E (cu_who)->origin;
			cu_dir = qbi::normalize (cu_dir);
			bi::traceline (E (cu_who)->origin, E (cu_who)->origin + (cu_dir * 500.0f), 1.0f, cu_who);
			if (G->trace_ent.ofs () == cu_e)
			{
				qc::centerprint (Ent (cu_e), cu_s);
			}
		}
		cu_e = bi::nextent (Ent (cu_e)).ofs ();
	}
}

// copper/cu_utility.qc:50
void cu_centerprintall (Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_centerprintall);
	int cu_e = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_e)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		qc::centerprint (Ent (cu_e), cu_s);
		cu_e = bi::nextent (Ent (cu_e)).ofs ();
	}
}

// copper/cu_utility.qc:62
void cu_centerprintothers (Str cu_s, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_centerprintothers);
	int cu_e = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_e)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		if (cu_e != cu_excl.ofs ())
		{
			qc::centerprint (Ent (cu_e), cu_s);
		}
		cu_e = bi::nextent (Ent (cu_e)).ofs ();
	}
}

// copper/cu_utility.qc:78
void cu_sprint_to_others (Str cu_s, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint_to_others);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_pl = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		if (cu_pl != cu_excl.ofs ())
		{
			qc::sprint (Ent (cu_pl), cu_s);
		}
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
}

// copper/cu_utility.qc:91
void cu_sprint2_to_others (Str cu_s, Str cu_ss, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint2_to_others);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_pl = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		if (cu_pl != cu_excl.ofs ())
		{
			qc::sprint (Ent (cu_pl), cu_s);
			qc::sprint (Ent (cu_pl), cu_ss);
		}
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
}

// copper/cu_utility.qc:107
void cu_sprint3_to_others (Str cu_s, Str cu_ss, Str cu_sss, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint3_to_others);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_pl = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		if (cu_pl != cu_excl.ofs ())
		{
			qc::sprint (Ent (cu_pl), cu_s);
			qc::sprint (Ent (cu_pl), cu_ss);
			qc::sprint (Ent (cu_pl), cu_sss);
		}
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
}

// copper/cu_utility.qc:124
void cu_sprint4_to_others (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint4_to_others);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_pl = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		if (cu_pl != cu_excl.ofs ())
		{
			qc::sprint (Ent (cu_pl), cu_s);
			qc::sprint (Ent (cu_pl), cu_ss);
			qc::sprint (Ent (cu_pl), cu_sss);
			qc::sprint (Ent (cu_pl), cu_ssss);
		}
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
}

// copper/cu_utility.qc:142
void cu_sprint5_to_others (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss, Str cu_sssss, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint5_to_others);
	if (!QI (G->coop))
	{
		return;
	}
	int cu_pl = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		if (cu_pl != cu_excl.ofs ())
		{
			qc::sprint (Ent (cu_pl), cu_s);
			qc::sprint (Ent (cu_pl), cu_ss);
			qc::sprint (Ent (cu_pl), cu_sss);
			qc::sprint (Ent (cu_pl), cu_ssss);
			qc::sprint (Ent (cu_pl), cu_sssss);
		}
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
}

// copper/cu_utility.qc:162
float cu_bprint_int (float cu_in)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint_int);
	cu_in = qbi::floor (cu_in);
	if (cu_in <= 0.0f)
	{
		return 0.0f;
	}
	float cu_digit = cu_in - qc::cu_bprint_int (cu_in / 10.0f);
	switch (qcpp_case (cu_digit))
	{
		case 9:
			bi::bprint (qstr::n9);
			break;
		case 8:
			bi::bprint (qstr::n8);
			break;
		case 7:
			bi::bprint (qstr::n7);
			break;
		case 6:
			bi::bprint (qstr::n6);
			break;
		case 5:
			bi::bprint (qstr::n5);
			break;
		case 4:
			bi::bprint (qstr::n4);
			break;
		case 3:
			bi::bprint (qstr::n3);
			break;
		case 2:
			bi::bprint (qstr::n2);
			break;
		case 1:
			bi::bprint (qstr::n1);
			break;
		case 0:
			bi::bprint (qstr::n0);
			break;
	}
	return cu_in * 10.0f;
}

// copper/cu_utility.qc:198
float cu_has_invis (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_has_invis);
	return (float)((int)E (cu_who)->items & (int)qk::IT_INVISIBILITY) || (E (cu_who)->cu_invisible_finished > G->time);
}

// copper/cu_utility.qc:199
float cu_has_quad (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_has_quad);
	return (float)((int)E (cu_who)->items & (int)qk::IT_QUAD) || (E (cu_who)->cu_super_damage_finished > G->time);
}

// copper/cu_utility.qc:200
float cu_has_invuln (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_has_invuln);
	return (float)((int)E (cu_who)->items & (int)qk::IT_INVULNERABILITY) || (E (cu_who)->cu_invincible_finished > G->time);
}

// copper/cu_utility.qc:201
float cu_has_biosuit (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_has_biosuit);
	return (float)((int)E (cu_who)->items & (int)qk::IT_SUIT) || (E (cu_who)->cu_radsuit_finished > G->time);
}

// copper/cu_utility.qc:207
Ent cu_findradiusplus (glm::vec3 cu_point, float cu_rad, int cu_fld, Str cu_match)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findradiusplus);
	int cu_prev = G->world.ofs ();
	int cu_head = bi::find (G->world, cu_fld, cu_match).ofs ();
	float cu_found = 0.0f;
	while (frame.turn () && cu_head)
	{
		if (qbi::vlen (cu_point - E (cu_head)->origin) <= cu_rad)
		{
			Ent (cu_head).set (&qfields::chain, Ent (cu_prev));
			cu_prev = cu_head;
			cu_found = cu_found + 1.0f;
		}
		cu_head = bi::find (Ent (cu_head), cu_fld, cu_match).ofs ();
	}
	return Ent (cu_prev);
}

// copper/cu_utility.qc:232
Ent cu_findalltargets (Ent cu_src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findalltargets);
	int cu_head = G->world.ofs ();
	int cu_f = G->world.ofs ();
	int cu_prev = G->world.ofs ();
	if (QI (QCPP_SNE (E (cu_src)->target, G->cu_string_null)))
	{
		cu_f = bi::find (G->world, fld::targetname, E (cu_src)->target).ofs ();
		while (frame.turn () && cu_f)
		{
			// mark the start location
			if (!cu_head)
			{
				cu_head = cu_f;
			}
			if (cu_prev)
			{
				// connect the end of the chain
				Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
			}
			cu_prev = cu_f;
			cu_f = bi::find (Ent (cu_f), fld::targetname, E (cu_src)->target).ofs ();
		}
	}
	if (QI (QCPP_SNE (E (cu_src)->cu_target2, G->cu_string_null)))
	{
		cu_f = bi::find (G->world, fld::targetname, E (cu_src)->cu_target2).ofs ();
		while (frame.turn () && cu_f)
		{
			if (!cu_head)
			{
				cu_head = cu_f;
			}
			if (cu_prev)
			{
				Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
			}
			cu_prev = cu_f;
			cu_f = bi::find (Ent (cu_f), fld::targetname, E (cu_src)->cu_target2).ofs ();
		}
	}
	if (QI (QCPP_SNE (E (cu_src)->cu_target3, G->cu_string_null)))
	{
		cu_f = bi::find (G->world, fld::targetname, E (cu_src)->cu_target3).ofs ();
		while (frame.turn () && cu_f)
		{
			if (!cu_head)
			{
				cu_head = cu_f;
			}
			if (cu_prev)
			{
				Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
			}
			cu_prev = cu_f;
			cu_f = bi::find (Ent (cu_f), fld::targetname, E (cu_src)->cu_target3).ofs ();
		}
	}
	if (QI (QCPP_SNE (E (cu_src)->cu_target4, G->cu_string_null)))
	{
		cu_f = bi::find (G->world, fld::targetname, E (cu_src)->cu_target4).ofs ();
		while (frame.turn () && cu_f)
		{
			if (!cu_head)
			{
				cu_head = cu_f;
			}
			if (cu_prev)
			{
				Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
			}
			cu_prev = cu_f;
			cu_f = bi::find (Ent (cu_f), fld::targetname, E (cu_src)->cu_target4).ofs ();
		}
	}
	// don't link to stale chains
	Ent (cu_prev).set (&qfields::chain, G->world);
	return Ent (cu_head);
}

// copper/cu_utility.qc:297
Ent cu_findalltargeters (Ent cu_dst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findalltargeters);
	if (QCPP_SEQ (E (cu_dst)->targetname, G->cu_string_null))
	{
		return G->world;
	}
	int cu_head = G->world.ofs ();
	int cu_f = G->world.ofs ();
	int cu_prev = G->world.ofs ();
	cu_f = bi::find (G->world, fld::target, E (cu_dst)->targetname).ofs ();
	while (frame.turn () && cu_f)
	{
		// mark the start location
		if (!cu_head)
		{
			cu_head = cu_f;
		}
		if (cu_prev)
		{
			// connect the end of the chain
			Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
		}
		cu_prev = cu_f;
		cu_f = bi::find (Ent (cu_f), fld::target, E (cu_dst)->targetname).ofs ();
	}
	cu_f = bi::find (G->world, fld::cu_target2, E (cu_dst)->targetname).ofs ();
	while (frame.turn () && cu_f)
	{
		if (!cu_head)
		{
			cu_head = cu_f;
		}
		if (cu_prev)
		{
			Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
		}
		cu_prev = cu_f;
		cu_f = bi::find (Ent (cu_f), fld::cu_target2, E (cu_dst)->targetname).ofs ();
	}
	cu_f = bi::find (G->world, fld::cu_target3, E (cu_dst)->targetname).ofs ();
	while (frame.turn () && cu_f)
	{
		if (!cu_head)
		{
			cu_head = cu_f;
		}
		if (cu_prev)
		{
			Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
		}
		cu_prev = cu_f;
		cu_f = bi::find (Ent (cu_f), fld::cu_target3, E (cu_dst)->targetname).ofs ();
	}
	cu_f = bi::find (G->world, fld::cu_target4, E (cu_dst)->targetname).ofs ();
	while (frame.turn () && cu_f)
	{
		if (!cu_head)
		{
			cu_head = cu_f;
		}
		if (cu_prev)
		{
			Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
		}
		cu_prev = cu_f;
		cu_f = bi::find (Ent (cu_f), fld::cu_target4, E (cu_dst)->targetname).ofs ();
	}
	// don't link to stale chains
	Ent (cu_prev).set (&qfields::chain, G->world);
	return Ent (cu_head);
}

// copper/cu_utility.qc:351
Ent cu_findunlocked (Ent cu_start, int cu_fld, Str cu_match)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findunlocked);
	[[maybe_unused]] float cu_found;
	cu_found = 0.0f;
	int cu_head = bi::find (cu_start, cu_fld, cu_match).ofs ();
	while (frame.turn () && cu_head)
	{
		if (!QI ((float)((int)E (cu_head)->cu_customflags & (int)qk::cu_CFL_LOCKED)))
		{
			return Ent (cu_head);
		}
		cu_head = bi::find (Ent (cu_head), cu_fld, cu_match).ofs ();
	}
	return Ent (cu_head);
}

// copper/cu_utility.qc:365
Ent cu_findunlockedtarget (Ent cu_e, Ent cu_start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findunlockedtarget);
	int cu_head = G->world.ofs ();
	if (QI (QCPP_SNE (E (cu_e)->target, G->cu_string_null)))
	{
		cu_head = qc::cu_findunlocked (cu_start, fld::targetname, E (cu_e)->target).ofs ();
	}
	if (cu_head)
	{
		return Ent (cu_head);
	}
	if (QI (QCPP_SNE (E (cu_e)->cu_target2, G->cu_string_null)))
	{
		cu_head = qc::cu_findunlocked (cu_start, fld::targetname, E (cu_e)->cu_target2).ofs ();
	}
	if (cu_head)
	{
		return Ent (cu_head);
	}
	if (QI (QCPP_SNE (E (cu_e)->cu_target3, G->cu_string_null)))
	{
		cu_head = qc::cu_findunlocked (cu_start, fld::targetname, E (cu_e)->cu_target3).ofs ();
	}
	if (cu_head)
	{
		return Ent (cu_head);
	}
	if (QI (QCPP_SNE (E (cu_e)->cu_target4, G->cu_string_null)))
	{
		return qc::cu_findunlocked (cu_start, fld::targetname, E (cu_e)->cu_target4);
	}
	return G->world;
}

// copper/cu_utility.qc:388
Str cu_precache_sound_safe (Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_sound_safe);
	if (G->cu_framecount || QCPP_SEQ (cu_s, G->cu_string_null))
	{
		return G->cu_string_null;
	}
	return bi::precache_sound (cu_s);
}

// copper/cu_utility.qc:393
Str cu_precache_sound2_safe (Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_sound2_safe);
	if (G->cu_framecount || QCPP_SEQ (cu_s, G->cu_string_null))
	{
		return G->cu_string_null;
	}
	return bi::precache_sound2 (cu_s);
}

// copper/cu_utility.qc:409
void cu_precache_model_safe (Ent self, Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_model_safe);
	if (G->cu_framecount != 0.0f)
	{
		return;
	}
	if (QCPP_SNE (cu_s, G->cu_string_null) && !self->modelindex)
	{
		bi::precache_model (cu_s);
	}
}

// copper/cu_utility.qc:415
void cu_precache_model2_safe (Ent self, Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_model2_safe);
	if (G->cu_framecount != 0.0f)
	{
		return;
	}
	if (QCPP_SNE (cu_s, G->cu_string_null) && !self->modelindex)
	{
		bi::precache_model2 (cu_s);
	}
}

// copper/cu_utility.qc:427
void cu_precache_model3 (Ent self, Str cu_s)
{
	const FnFrame frame (fnum::cu_precache_model3);
	qc::cu_precache_model2_safe (self, cu_s);
}

// copper/cu_utility.qc:428
void cu_precache_sound3 (Str cu_s)
{
	const FnFrame frame (fnum::cu_precache_sound3);
	qc::cu_precache_sound2_safe (cu_s);
}

// copper/cu_utility.qc:435
float cu_localtime (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_localtime);
	if (E (cu_e)->solid == qk::SOLID_BSP || E (cu_e)->movetype == qk::MOVETYPE_PUSH)
	{
		return E (cu_e)->ltime;
	}
	return G->time;
}

// copper/cu_utility.qc:443
float cu_zeroconvert (float cu_in)
{
	const FnFrame frame (fnum::cu_zeroconvert);
	if (cu_in == -1.0f)
	{
		return 0.0f;
	}
	return cu_in;
}

// copper/cu_utility.qc:448
float cu_zeroconvertdefault (float cu_in, float cu_def)
{
	const FnFrame frame (fnum::cu_zeroconvertdefault);
	if (cu_in == -1.0f)
	{
		return 0.0f;
	}
	if (cu_in == 0.0f)
	{
		return cu_def;
	}
	return cu_in;
}

// copper/cu_utility.qc:454
float cu_zeroconvertdefault_saturate (float cu_in, float cu_def)
{
	const FnFrame frame (fnum::cu_zeroconvertdefault_saturate);
	if (cu_in == 0.0f)
	{
		return cu_def;
	}
	return qc::cu_saturate (cu_in);
}

// copper/cu_utility.qc:461
void cu_playercount_convert (Ent self, int cu_fld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_playercount_convert);
	if (QCPP_LOADF (self, cu_fld) != -4.0f)
	{
		return;
	}
	if (!QI (G->coop))
	{
		QSETF (self, cu_fld, 783117, 1.0f);
		return;
	}
	if (G->cu_clients <= 4.0f)
	{
		QSETF (self, cu_fld, 783122, G->cu_clients);
		return;
	}
	if (G->cu_clients >= 20.0f)
	{
		// hard cap of 10 @ 20 players
		QSETF (self, cu_fld, 783127, 10.0f);
		return;
	}
	if (G->cu_clients >= 16.0f)
	{
		QSETF (self, cu_fld, 783132, 9.0f);
		return;
	}
	if (G->cu_clients >= 12.0f)
	{
		QSETF (self, cu_fld, 783137, 8.0f);
		return;
	}
	if (G->cu_clients >= 10.0f)
	{
		QSETF (self, cu_fld, 783142, 7.0f);
		return;
	}
	if (G->cu_clients >= 8.0f)
	{
		QSETF (self, cu_fld, 783147, 6.0f);
		return;
	}
	if (G->cu_clients >= 6.0f)
	{
		QSETF (self, cu_fld, 783152, 5.0f);
	}
}

// copper/cu_utility.qc:499
glm::vec3 cu_BoundsCenter (Ent cu_e)
{
	const FnFrame frame (fnum::cu_BoundsCenter);
	return E (cu_e)->origin + (0.5f * (E (cu_e)->mins + E (cu_e)->maxs));
}

// copper/cu_utility.qc:513
float cu_BoundsAngleSize (glm::vec3 cu_v, glm::vec3 cu_s)
{
	const FnFrame frame (fnum::cu_BoundsAngleSize);
	return qbi::fabs (qdot (cu_v, cu_s));
}

// copper/cu_utility.qc:539
float cu_BoundsTouching (glm::vec3 cu_e1mins, glm::vec3 cu_e1maxs, glm::vec3 cu_e2mins, glm::vec3 cu_e2maxs, float cu_pad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BoundsTouching);
	if (cu_e1mins.x > (cu_e2maxs.x + cu_pad))
	{
		return 0.0f;
	}
	if (cu_e1mins.y > (cu_e2maxs.y + cu_pad))
	{
		return 0.0f;
	}
	if (cu_e1mins.z > (cu_e2maxs.z + cu_pad))
	{
		return 0.0f;
	}
	if (cu_e1maxs.x < (cu_e2mins.x - cu_pad))
	{
		return 0.0f;
	}
	if (cu_e1maxs.y < (cu_e2mins.y - cu_pad))
	{
		return 0.0f;
	}
	if (cu_e1maxs.z < (cu_e2mins.z - cu_pad))
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_utility.qc:551
float cu_EntitiesTouching (Ent cu_e1, Ent cu_e2)
{
	const FnFrame frame (fnum::cu_EntitiesTouching);
	return qc::cu_BoundsTouching (E (cu_e1)->absmin, E (cu_e1)->absmax, E (cu_e2)->absmin, E (cu_e2)->absmax, 0.0f);
}

// copper/cu_utility.qc:567
float cu_PlaneTest (glm::vec3 cu_planeN, float cu_planeD, glm::vec3 cu_point)
{
	const FnFrame frame (fnum::cu_PlaneTest);
	return qdot (cu_point, cu_planeN) - cu_planeD;
}

// copper/cu_utility.qc:572
float cu_BoxPlaneTest (glm::vec3 cu_planeN, float cu_planeD, glm::vec3 cu_mn, glm::vec3 cu_mx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BoxPlaneTest);
	float cu_outCount = 0.0f;
	QSETV (OFS_RETURN, qc::cu_Vector (cu_mn.x, cu_mn.y, cu_mn.z));
	if (qc::cu_PlaneTest (cu_planeN, cu_planeD, QV (OFS_RETURN)) <= 0.0f)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	QSETV (OFS_RETURN, qc::cu_Vector (cu_mx.x, cu_mn.y, cu_mn.z));
	if (qc::cu_PlaneTest (cu_planeN, cu_planeD, QV (OFS_RETURN)) <= 0.0f)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	QSETV (OFS_RETURN, qc::cu_Vector (cu_mn.x, cu_mx.y, cu_mn.z));
	if (qc::cu_PlaneTest (cu_planeN, cu_planeD, QV (OFS_RETURN)) <= 0.0f)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	QSETV (OFS_RETURN, qc::cu_Vector (cu_mx.x, cu_mx.y, cu_mn.z));
	if (qc::cu_PlaneTest (cu_planeN, cu_planeD, QV (OFS_RETURN)) <= 0.0f)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	QSETV (OFS_RETURN, qc::cu_Vector (cu_mn.x, cu_mn.y, cu_mx.z));
	if (qc::cu_PlaneTest (cu_planeN, cu_planeD, QV (OFS_RETURN)) <= 0.0f)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	QSETV (OFS_RETURN, qc::cu_Vector (cu_mx.x, cu_mn.y, cu_mx.z));
	if (qc::cu_PlaneTest (cu_planeN, cu_planeD, QV (OFS_RETURN)) <= 0.0f)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	QSETV (OFS_RETURN, qc::cu_Vector (cu_mn.x, cu_mx.y, cu_mx.z));
	if (qc::cu_PlaneTest (cu_planeN, cu_planeD, QV (OFS_RETURN)) <= 0.0f)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	QSETV (OFS_RETURN, qc::cu_Vector (cu_mx.x, cu_mx.y, cu_mx.z));
	if (qc::cu_PlaneTest (cu_planeN, cu_planeD, QV (OFS_RETURN)) <= 0.0f)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	game::dprint (qstr::colon_space, cu_outCount, qstr::space);
	return cu_outCount;
}

// copper/cu_utility.qc:668
void cu_stuffcmd_digit (Ent cu_client, float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_stuffcmd_digit);
	float cu_d = qbi::floor (cu_f);
	cu_d = qc::cu_mod (cu_d, 10.0f);
	if (cu_d == 0.0f)
	{
		qc::stuffcmd (cu_client, qstr::n0);
		return;
	}
	if (cu_d == 1.0f)
	{
		qc::stuffcmd (cu_client, qstr::n1);
		return;
	}
	if (cu_d == 2.0f)
	{
		qc::stuffcmd (cu_client, qstr::n2);
		return;
	}
	if (cu_d == 3.0f)
	{
		qc::stuffcmd (cu_client, qstr::n3);
		return;
	}
	if (cu_d == 4.0f)
	{
		qc::stuffcmd (cu_client, qstr::n4);
		return;
	}
	if (cu_d == 5.0f)
	{
		qc::stuffcmd (cu_client, qstr::n5);
		return;
	}
	if (cu_d == 6.0f)
	{
		qc::stuffcmd (cu_client, qstr::n6);
		return;
	}
	if (cu_d == 7.0f)
	{
		qc::stuffcmd (cu_client, qstr::n7);
		return;
	}
	if (cu_d == 8.0f)
	{
		qc::stuffcmd (cu_client, qstr::n8);
		return;
	}
	if (cu_d == 9.0f)
	{
		qc::stuffcmd (cu_client, qstr::n9);
	}
}

// copper/cu_utility.qc:697
void cu_stuffcmd_int (Ent cu_client, float cu_f, float cu_numdigits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_stuffcmd_int);
	float cu_tmp;
	if (cu_f == 0.0f)
	{
		qc::stuffcmd (cu_client, qstr::n0);
		return;
	}
	if (cu_f < 0.0f)
	{
		qc::stuffcmd (cu_client, qstr::dash);
		cu_f = qbi::fabs (cu_f);
	}
	if (cu_numdigits <= 0.0f)
	{
		cu_tmp = cu_f;
		cu_numdigits = 1.0f;
		while (frame.turn () && (cu_tmp >= 1.0f))
		{
			cu_tmp = cu_tmp / 10.0f;
			cu_numdigits = cu_numdigits * 10.0f;
		}
	}
	while (frame.turn () && (cu_numdigits > 1.0f))
	{
		cu_numdigits = cu_numdigits / 10.0f;
		cu_tmp = cu_f / cu_numdigits;
		qc::cu_stuffcmd_digit (cu_client, cu_tmp);
	}
}

// copper/cu_utility.qc:737
void cu_stuffcmd_float (Ent cu_client, float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_stuffcmd_float);
	float cu_isNegative = 0.0f;
	if (cu_f == 0.0f)
	{
		qc::stuffcmd (cu_client, qstr::n0);
		return;
	}
	if (cu_f < 0.0f)
	{
		cu_isNegative = 1.0f;
		cu_f = qbi::fabs (cu_f);
	}
	float cu_intpart = qbi::floor (cu_f);
	if (cu_isNegative != 0.0f)
	{
		qc::stuffcmd (cu_client, qstr::dash);
	}
	qc::cu_stuffcmd_int (cu_client, cu_intpart, 0.0f);
	qc::stuffcmd (cu_client, qstr::dot);
	float cu_decpart = qc::cu_mod (cu_f, 1.0f);
	cu_decpart = cu_decpart * 10000.0f;
	qc::cu_stuffcmd_int (cu_client, cu_decpart, 10000.0f);
}

// copper/cu_utility.qc:781
void cu_dprint_digit (float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint_digit);
	float cu_d = qbi::floor (cu_f);
	cu_d = qc::cu_mod (cu_d, 10.0f);
	if (cu_d == 0.0f)
	{
		bi::dprint (qstr::n0);
		return;
	}
	if (cu_d == 1.0f)
	{
		bi::dprint (qstr::n1);
		return;
	}
	if (cu_d == 2.0f)
	{
		bi::dprint (qstr::n2);
		return;
	}
	if (cu_d == 3.0f)
	{
		bi::dprint (qstr::n3);
		return;
	}
	if (cu_d == 4.0f)
	{
		bi::dprint (qstr::n4);
		return;
	}
	if (cu_d == 5.0f)
	{
		bi::dprint (qstr::n5);
		return;
	}
	if (cu_d == 6.0f)
	{
		bi::dprint (qstr::n6);
		return;
	}
	if (cu_d == 7.0f)
	{
		bi::dprint (qstr::n7);
		return;
	}
	if (cu_d == 8.0f)
	{
		bi::dprint (qstr::n8);
		return;
	}
	if (cu_d == 9.0f)
	{
		bi::dprint (qstr::n9);
	}
}

// copper/cu_utility.qc:799
void cu_dprint_int (float cu_f, float cu_numdigits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint_int);
	float cu_tmp;
	if (cu_f == 0.0f)
	{
		bi::dprint (qstr::n0);
		return;
	}
	if (cu_f < 0.0f)
	{
		bi::dprint (qstr::dash);
		cu_f = qbi::fabs (cu_f);
	}
	if (cu_numdigits <= 0.0f)
	{
		cu_tmp = cu_f;
		cu_numdigits = 1.0f;
		while (frame.turn () && (cu_tmp >= 1.0f))
		{
			cu_tmp = cu_tmp / 10.0f;
			cu_numdigits = cu_numdigits * 10.0f;
		}
	}
	while (frame.turn () && (cu_numdigits > 1.0f))
	{
		cu_numdigits = cu_numdigits / 10.0f;
		cu_tmp = cu_f / cu_numdigits;
		qc::cu_dprint_digit (cu_tmp);
	}
}

// copper/cu_utility.qc:833
void cu_dprint_float (float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint_float);
	float cu_isNegative = 0.0f;
	if (cu_f == 0.0f)
	{
		bi::dprint (qstr::n0);
		return;
	}
	if (cu_f < 0.0f)
	{
		cu_isNegative = 1.0f;
		cu_f = qbi::fabs (cu_f);
	}
	float cu_intpart = qbi::floor (cu_f);
	if (cu_isNegative != 0.0f)
	{
		bi::dprint (qstr::dash);
	}
	qc::cu_dprint_int (cu_intpart, 0.0f);
	bi::dprint (qstr::dot);
	float cu_decpart = qc::cu_mod (cu_f, 1.0f);
	cu_decpart = cu_decpart * 10000.0f;
	qc::cu_dprint_int (cu_decpart, 10000.0f);
}

// copper/cu_utility.qc:867
void cu_dprint_vector (glm::vec3 cu_v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint_vector);
	bi::dprint (qstr::lp_space);
	qc::cu_dprint_float (cu_v.x);
	bi::dprint (qstr::space);
	qc::cu_dprint_float (cu_v.y);
	bi::dprint (qstr::space);
	qc::cu_dprint_float (cu_v.z);
	bi::dprint (qstr::space_rp);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
