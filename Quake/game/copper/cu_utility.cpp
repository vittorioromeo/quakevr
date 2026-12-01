// cu_utility.cpp -- the game code of QuakeC's copper/cu_utility.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_utility.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
} // namespace fld
namespace qb
{
} // namespace qb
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
using game::FnFrame;
using game::Ent;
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
	// { bprint(cu_s); bprint(cu_ss); }
	bi::bprint (cu_s);
	bi::bprint (cu_ss);
}

// copper/cu_utility.qc:9
void cu_bprint3 (Str cu_s, Str cu_ss, Str cu_sss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint3);
	// { bprint(cu_s); bprint(cu_ss); bprint(cu_sss); }
	bi::bprint (cu_s);
	bi::bprint (cu_ss);
	bi::bprint (cu_sss);
}

// copper/cu_utility.qc:11
void cu_bprint4 (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint4);
	// { bprint(cu_s); bprint(cu_ss); bprint(cu_sss); bprint(cu_ssss); }
	bi::bprint (cu_s);
	bi::bprint (cu_ss);
	bi::bprint (cu_sss);
	bi::bprint (cu_ssss);
}

// copper/cu_utility.qc:13
void cu_bprint5 (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss, Str cu_sssss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint5);
	// { bprint(cu_s); bprint(cu_ss); bprint(cu_sss); bprint(cu_ssss); bprint(cu_sssss); }
	bi::bprint (cu_s);
	bi::bprint (cu_ss);
	bi::bprint (cu_sss);
	bi::bprint (cu_ssss);
	bi::bprint (cu_sssss);
}

// copper/cu_utility.qc:16
void cu_dprint2 (Str cu_s, Str cu_ss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint2);
	// { dprint(cu_s); dprint(cu_ss); }
	bi::dprint (cu_s);
	bi::dprint (cu_ss);
}

// copper/cu_utility.qc:18
void cu_dprint3 (Str cu_s, Str cu_ss, Str cu_sss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint3);
	// { dprint(cu_s); dprint(cu_ss); dprint(cu_sss); }
	bi::dprint (cu_s);
	bi::dprint (cu_ss);
	bi::dprint (cu_sss);
}

// copper/cu_utility.qc:20
void cu_dprint4 (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint4);
	// { dprint(cu_s); dprint(cu_ss); dprint(cu_sss); dprint(cu_ssss); }
	bi::dprint (cu_s);
	bi::dprint (cu_ss);
	bi::dprint (cu_sss);
	bi::dprint (cu_ssss);
}

// copper/cu_utility.qc:22
void cu_dprint5 (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss, Str cu_sssss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint5);
	// { dprint(cu_s); dprint(cu_ss); dprint(cu_sss); dprint(cu_ssss); dprint(cu_sssss); }
	bi::dprint (cu_s);
	bi::dprint (cu_ss);
	bi::dprint (cu_sss);
	bi::dprint (cu_ssss);
	bi::dprint (cu_sssss);
}

// copper/cu_utility.qc:26
void cu_centerprintlocal (Ent cu_who, Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_centerprintlocal);
	int cu_e;
	glm::vec3 cu_dir;
	// cu_e = nextent(world);
	cu_e = bi::nextent (G->world).ofs ();
	// while (cu_e.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E(cu_e)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_e == cu_who)
		if (cu_e == cu_who.ofs ())
		{
			// centerprint(cu_e, cu_s);
			qc::centerprint(Ent (cu_e), cu_s);
			// else
			// cu_dir = cu_e.origin - cu_who.origin;
		}
		else
		{
			cu_dir = E(cu_e)->origin - E(cu_who)->origin;
			// cu_dir = normalize(cu_dir);
			cu_dir = qbi::normalize(cu_dir);
			// traceline(cu_who.origin, cu_who.origin + cu_dir * 500, cu_TRUE, cu_who);
			bi::traceline (E(cu_who)->origin, E(cu_who)->origin + (cu_dir * 500.0f), G->TRUE_, cu_who);
			// if (trace_ent == cu_e)
			if (G->trace_ent.ofs () == cu_e)
			{
				// centerprint(cu_e, cu_s);
				qc::centerprint(Ent (cu_e), cu_s);
			}
			// cu_e = nextent(cu_e);
		}
		cu_e = bi::nextent (Ent (cu_e)).ofs ();
	}
	// }
	// }
}

// copper/cu_utility.qc:50
void cu_centerprintall (Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_centerprintall);
	int cu_e;
	// cu_e = nextent(world);
	cu_e = bi::nextent (G->world).ofs ();
	// while (cu_e.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E(cu_e)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// centerprint(cu_e, cu_s);
		qc::centerprint(Ent (cu_e), cu_s);
		// cu_e = nextent(cu_e);
		cu_e = bi::nextent (Ent (cu_e)).ofs ();
	}
	// }
	// }
}

// copper/cu_utility.qc:62
void cu_centerprintothers (Str cu_s, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_centerprintothers);
	int cu_e;
	// cu_e = nextent(world);
	cu_e = bi::nextent (G->world).ofs ();
	// while (cu_e.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E(cu_e)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_e != cu_excl)
		if (cu_e != cu_excl.ofs ())
		{
			// centerprint(cu_e, cu_s);
			qc::centerprint(Ent (cu_e), cu_s);
		}
		// cu_e = nextent(cu_e);
		cu_e = bi::nextent (Ent (cu_e)).ofs ();
	}
	// }
	// }
}

// copper/cu_utility.qc:78
void cu_sprint_to_others (Str cu_s, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint_to_others);
	int cu_pl;
	// if (!coop) return;
	if (!QI(G->coop))
	{
		return;
	}
	// entity cu_pl = nextent(world);
	cu_pl = bi::nextent (G->world).ofs ();
	// while (cu_pl.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_pl != cu_excl)
		if (cu_pl != cu_excl.ofs ())
		{
			// sprint(cu_pl, cu_s);
			qc::sprint(Ent (cu_pl), cu_s);
		}
		// cu_pl = nextent(cu_pl);
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
	// }
	// }
}

// copper/cu_utility.qc:91
void cu_sprint2_to_others (Str cu_s, Str cu_ss, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint2_to_others);
	int cu_pl;
	// if (!coop) return;
	if (!QI(G->coop))
	{
		return;
	}
	// entity cu_pl = nextent(world);
	cu_pl = bi::nextent (G->world).ofs ();
	// while (cu_pl.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_pl != cu_excl)
		if (cu_pl != cu_excl.ofs ())
		{
			// sprint(cu_pl, cu_s);
			qc::sprint(Ent (cu_pl), cu_s);
			// sprint(cu_pl, cu_ss);
			qc::sprint(Ent (cu_pl), cu_ss);
		}
		// cu_pl = nextent(cu_pl);
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
	// }
	// }
}

// copper/cu_utility.qc:107
void cu_sprint3_to_others (Str cu_s, Str cu_ss, Str cu_sss, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint3_to_others);
	int cu_pl;
	// if (!coop) return;
	if (!QI(G->coop))
	{
		return;
	}
	// entity cu_pl = nextent(world);
	cu_pl = bi::nextent (G->world).ofs ();
	// while (cu_pl.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_pl != cu_excl)
		if (cu_pl != cu_excl.ofs ())
		{
			// sprint(cu_pl, cu_s);
			qc::sprint(Ent (cu_pl), cu_s);
			// sprint(cu_pl, cu_ss);
			qc::sprint(Ent (cu_pl), cu_ss);
			// sprint(cu_pl, cu_sss);
			qc::sprint(Ent (cu_pl), cu_sss);
		}
		// cu_pl = nextent(cu_pl);
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
	// }
	// }
}

// copper/cu_utility.qc:124
void cu_sprint4_to_others (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint4_to_others);
	int cu_pl;
	// if (!coop) return;
	if (!QI(G->coop))
	{
		return;
	}
	// entity cu_pl = nextent(world);
	cu_pl = bi::nextent (G->world).ofs ();
	// while (cu_pl.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_pl != cu_excl)
		if (cu_pl != cu_excl.ofs ())
		{
			// sprint(cu_pl, cu_s);
			qc::sprint(Ent (cu_pl), cu_s);
			// sprint(cu_pl, cu_ss);
			qc::sprint(Ent (cu_pl), cu_ss);
			// sprint(cu_pl, cu_sss);
			qc::sprint(Ent (cu_pl), cu_sss);
			// sprint(cu_pl, cu_ssss);
			qc::sprint(Ent (cu_pl), cu_ssss);
		}
		// cu_pl = nextent(cu_pl);
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
	// }
	// }
}

// copper/cu_utility.qc:142
void cu_sprint5_to_others (Str cu_s, Str cu_ss, Str cu_sss, Str cu_ssss, Str cu_sssss, Ent cu_excl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sprint5_to_others);
	int cu_pl;
	// if (!coop) return;
	if (!QI(G->coop))
	{
		return;
	}
	// entity cu_pl = nextent(world);
	cu_pl = bi::nextent (G->world).ofs ();
	// while (cu_pl.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// if (cu_pl != cu_excl)
		if (cu_pl != cu_excl.ofs ())
		{
			// sprint(cu_pl, cu_s);
			qc::sprint(Ent (cu_pl), cu_s);
			// sprint(cu_pl, cu_ss);
			qc::sprint(Ent (cu_pl), cu_ss);
			// sprint(cu_pl, cu_sss);
			qc::sprint(Ent (cu_pl), cu_sss);
			// sprint(cu_pl, cu_ssss);
			qc::sprint(Ent (cu_pl), cu_ssss);
			// sprint(cu_pl, cu_sssss);
			qc::sprint(Ent (cu_pl), cu_sssss);
		}
		// cu_pl = nextent(cu_pl);
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
	// }
	// }
}

// copper/cu_utility.qc:162
float cu_bprint_int (float cu_in)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bprint_int);
	float cu_digit;
	// cu_in = floor(cu_in);
	cu_in = qbi::floor(cu_in);
	// if (cu_in <= 0) return 0;
	if (cu_in <= 0.0f)
	{
		return 0.0f;
	}
	// cu_digit = cu_in - cu_bprint_int(cu_in / 10);
	cu_digit = cu_in - qc::cu_bprint_int(cu_in / 10.0f);
	// switch(cu_digit) {
	goto s782731;
	// bprint("9"); break;
s782701:
	frame.loop ();
	bi::bprint (qstr::n9);
	goto s782751;
	// bprint("8"); break;
s782704:
	frame.loop ();
	bi::bprint (qstr::n8);
	goto s782751;
	// bprint("7"); break;
s782707:
	frame.loop ();
	bi::bprint (qstr::n7);
	goto s782751;
	// bprint("6"); break;
s782710:
	frame.loop ();
	bi::bprint (qstr::n6);
	goto s782751;
	// bprint("5"); break;
s782713:
	frame.loop ();
	bi::bprint (qstr::n5);
	goto s782751;
	// bprint("4"); break;
s782716:
	frame.loop ();
	bi::bprint (qstr::n4);
	goto s782751;
	// bprint("3"); break;
s782719:
	frame.loop ();
	bi::bprint (qstr::n3);
	goto s782751;
	// bprint("2"); break;
s782722:
	frame.loop ();
	bi::bprint (qstr::n2);
	goto s782751;
	// bprint("1"); break;
s782725:
	frame.loop ();
	bi::bprint (qstr::n1);
	goto s782751;
	// bprint("0"); break;
s782728:
	frame.loop ();
	bi::bprint (qstr::n0);
	goto s782751;
	// switch(cu_digit) {
s782731:
	if (cu_digit == 9.0f) goto s782701;
	if (cu_digit == 8.0f) goto s782704;
	if (cu_digit == 7.0f) goto s782707;
	if (cu_digit == 6.0f) goto s782710;
	if (cu_digit == 5.0f) goto s782713;
	if (cu_digit == 4.0f) goto s782716;
	if (cu_digit == 3.0f) goto s782719;
	if (cu_digit == 2.0f) goto s782722;
	if (cu_digit == 1.0f) goto s782725;
	if (!(cu_digit != 0.0f)) goto s782728;
	// return cu_in * 10;
s782751:
	return cu_in * 10.0f;
}

// copper/cu_utility.qc:198
float cu_has_invis (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_has_invis);
	float t0, t1;
	// float(entity cu_who) cu_has_invis = { return (cu_who.items & cu_IT_INVISIBILITY || cu_who.cu_invisible_finished > time); }
	t0 = (float)((int)E(cu_who)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(cu_who)->cu_invisible_finished > G->time;
	}
	return t0 || t1;
}

// copper/cu_utility.qc:199
float cu_has_quad (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_has_quad);
	float t0, t1;
	// float(entity cu_who) cu_has_quad = { return (cu_who.items & cu_IT_QUAD || cu_who.cu_super_damage_finished > time); }
	t0 = (float)((int)E(cu_who)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(cu_who)->cu_super_damage_finished > G->time;
	}
	return t0 || t1;
}

// copper/cu_utility.qc:200
float cu_has_invuln (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_has_invuln);
	float t0, t1;
	// float(entity cu_who) cu_has_invuln = { return (cu_who.items & cu_IT_INVULNERABILITY || cu_who.cu_invincible_finished > time); }
	t0 = (float)((int)E(cu_who)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(cu_who)->cu_invincible_finished > G->time;
	}
	return t0 || t1;
}

// copper/cu_utility.qc:201
float cu_has_biosuit (Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_has_biosuit);
	float t0, t1;
	// float(entity cu_who) cu_has_biosuit = { return (cu_who.items & cu_IT_SUIT || cu_who.cu_radsuit_finished > time); }
	t0 = (float)((int)E(cu_who)->items & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(cu_who)->cu_radsuit_finished > G->time;
	}
	return t0 || t1;
}

// copper/cu_utility.qc:207
Ent cu_findradiusplus (glm::vec3 cu_point, float cu_rad, int cu_fld, Str cu_match)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findradiusplus);
	float cu_found, t0;
	int cu_head, cu_prev;
	// cu_prev = world;
	cu_prev = G->world.ofs ();
	// cu_head = find(world, cu_fld, cu_match);
	cu_head = bi::find (G->world, cu_fld, cu_match).ofs ();
	// float cu_found = 0;
	cu_found = 0.0f;
	// while(cu_head)
	for (;;)
	{
		frame.loop ();
		if (!cu_head) break;
		// if ( vlen(cu_point - cu_head.origin) <= cu_rad )
		t0 = qbi::vlen(cu_point - E(cu_head)->origin) <= cu_rad;
		if (QI(t0))
		{
			// cu_head.chain = cu_prev;
			Ent (cu_head).set (&qfields::chain, Ent (cu_prev));
			// cu_prev = cu_head;
			cu_prev = cu_head;
			// cu_found += 1;
			cu_found = cu_found + 1.0f;
		}
		// cu_head = find(cu_head, cu_fld, cu_match);
		cu_head = bi::find (Ent (cu_head), cu_fld, cu_match).ofs ();
	}
	// }
	// return cu_prev;
	return Ent (cu_prev);
}

// copper/cu_utility.qc:232
Ent cu_findalltargets (Ent cu_src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findalltargets);
	int cu_head, cu_f, cu_prev;
	// cu_head = world;
	cu_head = G->world.ofs ();
	// cu_f = world;
	cu_f = G->world.ofs ();
	// cu_prev = world;
	cu_prev = G->world.ofs ();
	// if (cu_src.target != cu_string_null)
	if (QI(QCPP_SNE(E(cu_src)->target, G->cu_string_null)))
	{
		// cu_f = find(world, targetname, cu_src.target);
		cu_f = bi::find (G->world, fld::targetname, E(cu_src)->target).ofs ();
		// while(cu_f)
		for (;;)
		{
			frame.loop ();
			if (!cu_f) break;
			// if (!cu_head) cu_head = cu_f; // mark the start location
			if (!cu_head)
			{
				cu_head = cu_f;
			}
			// if (cu_prev)
			if (cu_prev)
			{
				// cu_prev.chain = cu_f;  // connect the end of the chain
				Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
			}
			// cu_prev = cu_f;
			cu_prev = cu_f;
			// cu_f = find(cu_f, targetname, cu_src.target);
			cu_f = bi::find (Ent (cu_f), fld::targetname, E(cu_src)->target).ofs ();
		}
		// }
	}
	// if (cu_src.cu_target2 != cu_string_null)
	if (QI(QCPP_SNE(E(cu_src)->cu_target2, G->cu_string_null)))
	{
		// cu_f = find(world, targetname, cu_src.cu_target2);
		cu_f = bi::find (G->world, fld::targetname, E(cu_src)->cu_target2).ofs ();
		// while(cu_f)
		for (;;)
		{
			frame.loop ();
			if (!cu_f) break;
			// if (!cu_head) cu_head = cu_f;
			if (!cu_head)
			{
				cu_head = cu_f;
			}
			// if (cu_prev)
			if (cu_prev)
			{
				// cu_prev.chain = cu_f;
				Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
			}
			// cu_prev = cu_f;
			cu_prev = cu_f;
			// cu_f = find(cu_f, targetname, cu_src.cu_target2);
			cu_f = bi::find (Ent (cu_f), fld::targetname, E(cu_src)->cu_target2).ofs ();
		}
		// }
	}
	// if (cu_src.cu_target3 != cu_string_null)
	if (QI(QCPP_SNE(E(cu_src)->cu_target3, G->cu_string_null)))
	{
		// cu_f = find(world, targetname, cu_src.cu_target3);
		cu_f = bi::find (G->world, fld::targetname, E(cu_src)->cu_target3).ofs ();
		// while(cu_f)
		for (;;)
		{
			frame.loop ();
			if (!cu_f) break;
			// if (!cu_head) cu_head = cu_f;
			if (!cu_head)
			{
				cu_head = cu_f;
			}
			// if (cu_prev)
			if (cu_prev)
			{
				// cu_prev.chain = cu_f;
				Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
			}
			// cu_prev = cu_f;
			cu_prev = cu_f;
			// cu_f = find(cu_f, targetname, cu_src.cu_target3);
			cu_f = bi::find (Ent (cu_f), fld::targetname, E(cu_src)->cu_target3).ofs ();
		}
		// }
	}
	// if (cu_src.cu_target4 != cu_string_null)
	if (QI(QCPP_SNE(E(cu_src)->cu_target4, G->cu_string_null)))
	{
		// cu_f = find(world, targetname, cu_src.cu_target4);
		cu_f = bi::find (G->world, fld::targetname, E(cu_src)->cu_target4).ofs ();
		// while(cu_f)
		for (;;)
		{
			frame.loop ();
			if (!cu_f) break;
			// if (!cu_head) cu_head = cu_f;
			if (!cu_head)
			{
				cu_head = cu_f;
			}
			// if (cu_prev)
			if (cu_prev)
			{
				// cu_prev.chain = cu_f;
				Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
			}
			// cu_prev = cu_f;
			cu_prev = cu_f;
			// cu_f = find(cu_f, targetname, cu_src.cu_target4);
			cu_f = bi::find (Ent (cu_f), fld::targetname, E(cu_src)->cu_target4).ofs ();
		}
		// }
	}
	// cu_prev.chain = world; // don't link to stale chains
	Ent (cu_prev).set (&qfields::chain, G->world);
	// return cu_head;
	return Ent (cu_head);
}

// copper/cu_utility.qc:297
Ent cu_findalltargeters (Ent cu_dst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findalltargeters);
	int cu_head, cu_f, cu_prev;
	// if (cu_dst.targetname == cu_string_null)
	if (QCPP_SEQ(E(cu_dst)->targetname, G->cu_string_null))
	{
		// return world;
		return G->world;
	}
	// cu_head = world;
	cu_head = G->world.ofs ();
	// cu_f = world;
	cu_f = G->world.ofs ();
	// cu_prev = world;
	cu_prev = G->world.ofs ();
	// cu_f = find(world, target, cu_dst.targetname);
	cu_f = bi::find (G->world, fld::target, E(cu_dst)->targetname).ofs ();
	// while(cu_f)
	for (;;)
	{
		frame.loop ();
		if (!cu_f) break;
		// if (!cu_head) cu_head = cu_f; // mark the start location
		if (!cu_head)
		{
			cu_head = cu_f;
		}
		// if (cu_prev)
		if (cu_prev)
		{
			// cu_prev.chain = cu_f;  // connect the end of the chain
			Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
		}
		// cu_prev = cu_f;
		cu_prev = cu_f;
		// cu_f = find(cu_f, target, cu_dst.targetname);
		cu_f = bi::find (Ent (cu_f), fld::target, E(cu_dst)->targetname).ofs ();
	}
	// }
	// cu_f = find(world, cu_target2, cu_dst.targetname);
	cu_f = bi::find (G->world, fld::cu_target2, E(cu_dst)->targetname).ofs ();
	// while(cu_f)
	for (;;)
	{
		frame.loop ();
		if (!cu_f) break;
		// if (!cu_head) cu_head = cu_f;
		if (!cu_head)
		{
			cu_head = cu_f;
		}
		// if (cu_prev)
		if (cu_prev)
		{
			// cu_prev.chain = cu_f;
			Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
		}
		// cu_prev = cu_f;
		cu_prev = cu_f;
		// cu_f = find(cu_f, cu_target2, cu_dst.targetname);
		cu_f = bi::find (Ent (cu_f), fld::cu_target2, E(cu_dst)->targetname).ofs ();
	}
	// }
	// cu_f = find(world, cu_target3, cu_dst.targetname);
	cu_f = bi::find (G->world, fld::cu_target3, E(cu_dst)->targetname).ofs ();
	// while(cu_f)
	for (;;)
	{
		frame.loop ();
		if (!cu_f) break;
		// if (!cu_head) cu_head = cu_f;
		if (!cu_head)
		{
			cu_head = cu_f;
		}
		// if (cu_prev)
		if (cu_prev)
		{
			// cu_prev.chain = cu_f;
			Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
		}
		// cu_prev = cu_f;
		cu_prev = cu_f;
		// cu_f = find(cu_f, cu_target3, cu_dst.targetname);
		cu_f = bi::find (Ent (cu_f), fld::cu_target3, E(cu_dst)->targetname).ofs ();
	}
	// }
	// cu_f = find(world, cu_target4, cu_dst.targetname);
	cu_f = bi::find (G->world, fld::cu_target4, E(cu_dst)->targetname).ofs ();
	// while(cu_f)
	for (;;)
	{
		frame.loop ();
		if (!cu_f) break;
		// if (!cu_head) cu_head = cu_f;
		if (!cu_head)
		{
			cu_head = cu_f;
		}
		// if (cu_prev)
		if (cu_prev)
		{
			// cu_prev.chain = cu_f;
			Ent (cu_prev).set (&qfields::chain, Ent (cu_f));
		}
		// cu_prev = cu_f;
		cu_prev = cu_f;
		// cu_f = find(cu_f, cu_target4, cu_dst.targetname);
		cu_f = bi::find (Ent (cu_f), fld::cu_target4, E(cu_dst)->targetname).ofs ();
	}
	// }
	// cu_prev.chain = world; // don't link to stale chains
	Ent (cu_prev).set (&qfields::chain, G->world);
	// return cu_head;
	return Ent (cu_head);
}

// copper/cu_utility.qc:351
Ent cu_findunlocked (Ent cu_start, int cu_fld, Str cu_match)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findunlocked);
	[[maybe_unused]] float cu_found;
	int cu_head;
	// float cu_found = cu_FALSE;
	cu_found = 0.0f;
	// cu_head = find(cu_start, cu_fld, cu_match);
	cu_head = bi::find (cu_start, cu_fld, cu_match).ofs ();
	// while (cu_head)
	for (;;)
	{
		frame.loop ();
		if (!cu_head) break;
		// if (!(cu_head.cu_customflags & cu_CFL_LOCKED))
		if (!QI((float)((int)E(cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			// return cu_head;
			return Ent (cu_head);
		}
		// cu_head = find(cu_head, cu_fld, cu_match);
		cu_head = bi::find (Ent (cu_head), cu_fld, cu_match).ofs ();
	}
	// }
	// return cu_head;
	return Ent (cu_head);
}

// copper/cu_utility.qc:365
Ent cu_findunlockedtarget (Ent cu_e, Ent cu_start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_findunlockedtarget);
	int cu_head;
	// entity cu_head = world;
	cu_head = G->world.ofs ();
	// if (cu_e.target != cu_string_null)
	if (QI(QCPP_SNE(E(cu_e)->target, G->cu_string_null)))
	{
		// cu_head = cu_findunlocked(cu_start, targetname, cu_e.target);
		cu_head = qc::cu_findunlocked(cu_start, fld::targetname, E(cu_e)->target).ofs ();
	}
	// if (cu_head) return cu_head;
	if (cu_head)
	{
		return Ent (cu_head);
	}
	// if (cu_e.cu_target2 != cu_string_null)
	if (QI(QCPP_SNE(E(cu_e)->cu_target2, G->cu_string_null)))
	{
		// cu_head = cu_findunlocked(cu_start, targetname, cu_e.cu_target2);
		cu_head = qc::cu_findunlocked(cu_start, fld::targetname, E(cu_e)->cu_target2).ofs ();
	}
	// if (cu_head) return cu_head;
	if (cu_head)
	{
		return Ent (cu_head);
	}
	// if (cu_e.cu_target3 != cu_string_null)
	if (QI(QCPP_SNE(E(cu_e)->cu_target3, G->cu_string_null)))
	{
		// cu_head = cu_findunlocked(cu_start, targetname, cu_e.cu_target3);
		cu_head = qc::cu_findunlocked(cu_start, fld::targetname, E(cu_e)->cu_target3).ofs ();
	}
	// if (cu_head) return cu_head;
	if (cu_head)
	{
		return Ent (cu_head);
	}
	// if (cu_e.cu_target4 != cu_string_null)
	if (QI(QCPP_SNE(E(cu_e)->cu_target4, G->cu_string_null)))
	{
		// return cu_findunlocked(cu_start, targetname, cu_e.cu_target4);
		return qc::cu_findunlocked(cu_start, fld::targetname, E(cu_e)->cu_target4);
	}
	// return world;
	return G->world;
}

// copper/cu_utility.qc:388
Str cu_precache_sound_safe (Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_sound_safe);
	// if (cu_framecount || cu_s == cu_string_null) return cu_string_null;
	if (G->cu_framecount || QCPP_SEQ(cu_s, G->cu_string_null))
	{
		return G->cu_string_null;
	}
	// return precache_sound(cu_s);
	return bi::precache_sound (cu_s);
}

// copper/cu_utility.qc:393
Str cu_precache_sound2_safe (Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_sound2_safe);
	// if (cu_framecount || cu_s == cu_string_null) return cu_string_null;
	if (G->cu_framecount || QCPP_SEQ(cu_s, G->cu_string_null))
	{
		return G->cu_string_null;
	}
	// return precache_sound2(cu_s);
	return bi::precache_sound2 (cu_s);
}

// copper/cu_utility.qc:409
void cu_precache_model_safe (Ent self, Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_model_safe);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (cu_framecount) return;
	if (G->cu_framecount != 0.0f)
	{
		return;
	}
	// if (cu_s != cu_string_null && !self.modelindex)
	t0 = QCPP_SNE(cu_s, G->cu_string_null);
	if (QI(t0))
	{
		t1 = !self->modelindex;
	}
	if (t0 && t1)
	{
		// precache_model(cu_s);
		bi::precache_model (cu_s);
	}
	// }
}

// copper/cu_utility.qc:415
void cu_precache_model2_safe (Ent self, Str cu_s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_precache_model2_safe);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (cu_framecount) return;
	if (G->cu_framecount != 0.0f)
	{
		return;
	}
	// if (cu_s != cu_string_null && !self.modelindex)
	t0 = QCPP_SNE(cu_s, G->cu_string_null);
	if (QI(t0))
	{
		t1 = !self->modelindex;
	}
	if (t0 && t1)
	{
		// precache_model2(cu_s);
		bi::precache_model2 (cu_s);
	}
	// }
}

// copper/cu_utility.qc:427
void cu_precache_model3 (Ent self, Str cu_s)
{
	const FnFrame frame (fnum::cu_precache_model3);
	// void(string cu_s) cu_precache_model3 = { cu_precache_model2_safe(cu_s); }
	qc::cu_precache_model2_safe(self, cu_s);
}

// copper/cu_utility.qc:428
void cu_precache_sound3 (Str cu_s)
{
	const FnFrame frame (fnum::cu_precache_sound3);
	// void(string cu_s) cu_precache_sound3 = { cu_precache_sound2_safe(cu_s); }
	qc::cu_precache_sound2_safe(cu_s);
}

// copper/cu_utility.qc:435
float cu_localtime (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_localtime);
	// if (cu_e.solid == cu_SOLID_BSP || cu_e.movetype == cu_MOVETYPE_PUSH)
	if (E(cu_e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E(cu_e)->movetype == G->AID_PLASMA_)
	{
		// return cu_e.ltime;
		return E(cu_e)->ltime;
	}
	// return time;
	return G->time;
}

// copper/cu_utility.qc:443
float cu_zeroconvert (float cu_in)
{
	const FnFrame frame (fnum::cu_zeroconvert);
	// if (cu_in == -1) return 0;
	if (cu_in == -1.0f)
	{
		return 0.0f;
	}
	// return cu_in;
	return cu_in;
}

// copper/cu_utility.qc:448
float cu_zeroconvertdefault (float cu_in, float cu_def)
{
	const FnFrame frame (fnum::cu_zeroconvertdefault);
	// if (cu_in == -1) return 0;
	if (cu_in == -1.0f)
	{
		return 0.0f;
	}
	// if (cu_in == 0) return cu_def;
	if (cu_in == 0.0f)
	{
		return cu_def;
	}
	// return cu_in;
	return cu_in;
}

// copper/cu_utility.qc:454
float cu_zeroconvertdefault_saturate (float cu_in, float cu_def)
{
	const FnFrame frame (fnum::cu_zeroconvertdefault_saturate);
	// if (cu_in == 0) return cu_def;
	if (cu_in == 0.0f)
	{
		return cu_def;
	}
	// return cu_saturate(cu_in);
	return qc::cu_saturate(cu_in);
}

// copper/cu_utility.qc:461
void cu_playercount_convert (Ent self, int cu_fld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_playercount_convert);
	// if (self.cu_fld != -4) return;
	if (QCPP_LOADF(self, cu_fld) != -4.0f)
	{
		return;
	}
	// if (!coop)
	if (!QI(G->coop))
	{
		// self.cu_fld = 1;
		QSETF(self, cu_fld, 783117, 1.0f);
		// }
		return;
	}
	// if (cu_clients <= 4)
	if (G->cu_clients <= 4.0f)
	{
		// self.cu_fld = cu_clients;
		QSETF(self, cu_fld, 783122, G->cu_clients);
		// }
		return;
	}
	// else if (cu_clients >= 20)
	if (G->cu_clients >= 20.0f)
	{
		// self.cu_fld = 10; // hard cap of 10 @ 20 players
		QSETF(self, cu_fld, 783127, 10.0f);
		// }
		return;
	}
	// else if (cu_clients >= 16)
	if (G->cu_clients >= 16.0f)
	{
		// self.cu_fld = 9;
		QSETF(self, cu_fld, 783132, 9.0f);
		// }
		return;
	}
	// else if (cu_clients >= 12)
	if (G->cu_clients >= 12.0f)
	{
		// self.cu_fld = 8;
		QSETF(self, cu_fld, 783137, 8.0f);
		// }
		return;
	}
	// else if (cu_clients >= 10)
	if (G->cu_clients >= 10.0f)
	{
		// self.cu_fld = 7;
		QSETF(self, cu_fld, 783142, 7.0f);
		// }
		return;
	}
	// else if (cu_clients >= 8)
	if (G->cu_clients >= 8.0f)
	{
		// self.cu_fld = 6;
		QSETF(self, cu_fld, 783147, 6.0f);
		// }
		return;
	}
	// else if (cu_clients >= 6)
	if (G->cu_clients >= 6.0f)
	{
		// self.cu_fld = 5;
		QSETF(self, cu_fld, 783152, 5.0f);
	}
	// }
}

// copper/cu_utility.qc:499
glm::vec3 cu_BoundsCenter (Ent cu_e)
{
	const FnFrame frame (fnum::cu_BoundsCenter);
	// return cu_e.origin + 0.5 * ( cu_e.mins + cu_e.maxs );
	return E(cu_e)->origin + (0.5f * (E(cu_e)->mins + E(cu_e)->maxs));
}

// copper/cu_utility.qc:513
float cu_BoundsAngleSize (glm::vec3 cu_v, glm::vec3 cu_s)
{
	const FnFrame frame (fnum::cu_BoundsAngleSize);
	// return fabs(cu_v * cu_s);
	return qbi::fabs(qdot(cu_v, cu_s));
}

// copper/cu_utility.qc:539
float cu_BoundsTouching (glm::vec3 cu_e1mins, glm::vec3 cu_e1maxs, glm::vec3 cu_e2mins, glm::vec3 cu_e2maxs, float cu_pad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BoundsTouching);
	// if (cu_e1mins_x > cu_e2maxs_x + cu_pad) return cu_FALSE;
	if (cu_e1mins.x > (cu_e2maxs.x + cu_pad))
	{
		return 0.0f;
	}
	// if (cu_e1mins_y > cu_e2maxs_y + cu_pad) return cu_FALSE;
	if (cu_e1mins.y > (cu_e2maxs.y + cu_pad))
	{
		return 0.0f;
	}
	// if (cu_e1mins_z > cu_e2maxs_z + cu_pad) return cu_FALSE;
	if (cu_e1mins.z > (cu_e2maxs.z + cu_pad))
	{
		return 0.0f;
	}
	// if (cu_e1maxs_x < cu_e2mins_x - cu_pad) return cu_FALSE;
	if (cu_e1maxs.x < (cu_e2mins.x - cu_pad))
	{
		return 0.0f;
	}
	// if (cu_e1maxs_y < cu_e2mins_y - cu_pad) return cu_FALSE;
	if (cu_e1maxs.y < (cu_e2mins.y - cu_pad))
	{
		return 0.0f;
	}
	// if (cu_e1maxs_z < cu_e2mins_z - cu_pad) return cu_FALSE;
	if (cu_e1maxs.z < (cu_e2mins.z - cu_pad))
	{
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_utility.qc:551
float cu_EntitiesTouching (Ent cu_e1, Ent cu_e2)
{
	const FnFrame frame (fnum::cu_EntitiesTouching);
	// return cu_BoundsTouching(cu_e1.absmin, cu_e1.absmax, cu_e2.absmin, cu_e2.absmax, 0);
	return qc::cu_BoundsTouching(E(cu_e1)->absmin, E(cu_e1)->absmax, E(cu_e2)->absmin, E(cu_e2)->absmax, 0.0f);
}

// copper/cu_utility.qc:567
float cu_PlaneTest (glm::vec3 cu_planeN, float cu_planeD, glm::vec3 cu_point)
{
	const FnFrame frame (fnum::cu_PlaneTest);
	// return cu_point * cu_planeN - cu_planeD;
	return qdot(cu_point, cu_planeN) - cu_planeD;
}

// copper/cu_utility.qc:572
float cu_BoxPlaneTest (glm::vec3 cu_planeN, float cu_planeD, glm::vec3 cu_mn, glm::vec3 cu_mx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BoxPlaneTest);
	float cu_outCount;
	bool t0;
	// cu_outCount = 0;
	cu_outCount = 0.0f;
	// if (cu_PlaneTest(cu_planeN, cu_planeD, cu_Vector(cu_mn_x, cu_mn_y, cu_mn_z)) <= 0) cu_outCount++;
	QSETV(OFS_RETURN, qc::cu_Vector(cu_mn.x, cu_mn.y, cu_mn.z));
	t0 = qc::cu_PlaneTest(cu_planeN, cu_planeD, QV(OFS_RETURN)) <= 0.0f;
	if (t0)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	// if (cu_PlaneTest(cu_planeN, cu_planeD, cu_Vector(cu_mx_x, cu_mn_y, cu_mn_z)) <= 0) cu_outCount++;
	QSETV(OFS_RETURN, qc::cu_Vector(cu_mx.x, cu_mn.y, cu_mn.z));
	t0 = qc::cu_PlaneTest(cu_planeN, cu_planeD, QV(OFS_RETURN)) <= 0.0f;
	if (t0)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	// if (cu_PlaneTest(cu_planeN, cu_planeD, cu_Vector(cu_mn_x, cu_mx_y, cu_mn_z)) <= 0) cu_outCount++;
	QSETV(OFS_RETURN, qc::cu_Vector(cu_mn.x, cu_mx.y, cu_mn.z));
	t0 = qc::cu_PlaneTest(cu_planeN, cu_planeD, QV(OFS_RETURN)) <= 0.0f;
	if (t0)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	// if (cu_PlaneTest(cu_planeN, cu_planeD, cu_Vector(cu_mx_x, cu_mx_y, cu_mn_z)) <= 0) cu_outCount++;
	QSETV(OFS_RETURN, qc::cu_Vector(cu_mx.x, cu_mx.y, cu_mn.z));
	t0 = qc::cu_PlaneTest(cu_planeN, cu_planeD, QV(OFS_RETURN)) <= 0.0f;
	if (t0)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	// if (cu_PlaneTest(cu_planeN, cu_planeD, cu_Vector(cu_mn_x, cu_mn_y, cu_mx_z)) <= 0) cu_outCount++;
	QSETV(OFS_RETURN, qc::cu_Vector(cu_mn.x, cu_mn.y, cu_mx.z));
	t0 = qc::cu_PlaneTest(cu_planeN, cu_planeD, QV(OFS_RETURN)) <= 0.0f;
	if (t0)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	// if (cu_PlaneTest(cu_planeN, cu_planeD, cu_Vector(cu_mx_x, cu_mn_y, cu_mx_z)) <= 0) cu_outCount++;
	QSETV(OFS_RETURN, qc::cu_Vector(cu_mx.x, cu_mn.y, cu_mx.z));
	t0 = qc::cu_PlaneTest(cu_planeN, cu_planeD, QV(OFS_RETURN)) <= 0.0f;
	if (t0)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	// if (cu_PlaneTest(cu_planeN, cu_planeD, cu_Vector(cu_mn_x, cu_mx_y, cu_mx_z)) <= 0) cu_outCount++;
	QSETV(OFS_RETURN, qc::cu_Vector(cu_mn.x, cu_mx.y, cu_mx.z));
	t0 = qc::cu_PlaneTest(cu_planeN, cu_planeD, QV(OFS_RETURN)) <= 0.0f;
	if (t0)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	// if (cu_PlaneTest(cu_planeN, cu_planeD, cu_Vector(cu_mx_x, cu_mx_y, cu_mx_z)) <= 0) cu_outCount++;
	QSETV(OFS_RETURN, qc::cu_Vector(cu_mx.x, cu_mx.y, cu_mx.z));
	t0 = qc::cu_PlaneTest(cu_planeN, cu_planeD, QV(OFS_RETURN)) <= 0.0f;
	if (t0)
	{
		cu_outCount = cu_outCount + 1.0f;
	}
	// dprint(": ");
	bi::dprint (qstr::colon_space);
	// dprint(ftos(cu_outCount));
	bi::dprint (bi::ftos (cu_outCount));
	// dprint(" ");
	bi::dprint (qstr::space);
	// return cu_outCount;
	return cu_outCount;
}

// copper/cu_utility.qc:668
void cu_stuffcmd_digit (Ent cu_client, float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_stuffcmd_digit);
	float cu_d;
	// cu_d = floor(cu_f);
	cu_d = qbi::floor(cu_f);
	// cu_d = cu_mod(cu_d, 10);
	cu_d = qc::cu_mod(cu_d, 10.0f);
	// if(cu_d == 0)
	if (cu_d == 0.0f)
	{
		// stuffcmd(cu_client, "0");
		qc::stuffcmd(cu_client, qstr::n0);
		// }
		return;
	}
	// else if(cu_d == 1)
	if (cu_d == 1.0f)
	{
		// stuffcmd(cu_client, "1");
		qc::stuffcmd(cu_client, qstr::n1);
		// }
		return;
	}
	// else if(cu_d == 2)
	if (cu_d == 2.0f)
	{
		// stuffcmd(cu_client, "2");
		qc::stuffcmd(cu_client, qstr::n2);
		// }
		return;
	}
	// else if(cu_d == 3)
	if (cu_d == 3.0f)
	{
		// stuffcmd(cu_client, "3");
		qc::stuffcmd(cu_client, qstr::n3);
		// }
		return;
	}
	// else if(cu_d == 4)
	if (cu_d == 4.0f)
	{
		// stuffcmd(cu_client, "4");
		qc::stuffcmd(cu_client, qstr::n4);
		// }
		return;
	}
	// else if(cu_d == 5)
	if (cu_d == 5.0f)
	{
		// stuffcmd(cu_client, "5");
		qc::stuffcmd(cu_client, qstr::n5);
		// }
		return;
	}
	// else if(cu_d == 6)
	if (cu_d == 6.0f)
	{
		// stuffcmd(cu_client, "6");
		qc::stuffcmd(cu_client, qstr::n6);
		// }
		return;
	}
	// else if(cu_d == 7)
	if (cu_d == 7.0f)
	{
		// stuffcmd(cu_client, "7");
		qc::stuffcmd(cu_client, qstr::n7);
		// }
		return;
	}
	// else if(cu_d == 8)
	if (cu_d == 8.0f)
	{
		// stuffcmd(cu_client, "8");
		qc::stuffcmd(cu_client, qstr::n8);
		// }
		return;
	}
	// else if(cu_d == 9)
	if (cu_d == 9.0f)
	{
		// stuffcmd(cu_client, "9");
		qc::stuffcmd(cu_client, qstr::n9);
	}
	// }
}

// copper/cu_utility.qc:697
void cu_stuffcmd_int (Ent cu_client, float cu_f, float cu_numdigits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_stuffcmd_int);
	float cu_tmp;
	// if(cu_f == 0)
	if (cu_f == 0.0f)
	{
		// stuffcmd( cu_client, "0");
		qc::stuffcmd(cu_client, qstr::n0);
		// return;
		return;
	}
	// if(cu_f < 0)
	if (cu_f < 0.0f)
	{
		// stuffcmd( cu_client, "-");
		qc::stuffcmd(cu_client, qstr::dash);
		// cu_f = fabs(cu_f);
		cu_f = qbi::fabs(cu_f);
	}
	// if(cu_numdigits <= 0)
	if (cu_numdigits <= 0.0f)
	{
		// cu_tmp = cu_f;
		cu_tmp = cu_f;
		// cu_numdigits = 1;
		cu_numdigits = 1.0f;
		// while(cu_tmp >= 1){
		for (;;)
		{
			frame.loop ();
			if (!(cu_tmp >= 1.0f)) break;
			// cu_tmp = cu_tmp / 10;
			cu_tmp = cu_tmp / 10.0f;
			// cu_numdigits = cu_numdigits * 10;
			cu_numdigits = cu_numdigits * 10.0f;
		}
		// }
	}
	// while( cu_numdigits > 1 )
	for (;;)
	{
		frame.loop ();
		if (!(cu_numdigits > 1.0f)) break;
		// cu_numdigits = cu_numdigits / 10;
		cu_numdigits = cu_numdigits / 10.0f;
		// cu_tmp = cu_f / cu_numdigits;
		cu_tmp = cu_f / cu_numdigits;
		// cu_stuffcmd_digit( cu_client, cu_tmp);
		qc::cu_stuffcmd_digit(cu_client, cu_tmp);
	}
	// }
	// }
}

// copper/cu_utility.qc:737
void cu_stuffcmd_float (Ent cu_client, float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_stuffcmd_float);
	float cu_intpart, cu_decpart, cu_isNegative;
	// cu_isNegative = cu_FALSE;
	cu_isNegative = G->cVR_OffHand;
	// if(cu_f == 0)
	if (cu_f == 0.0f)
	{
		// stuffcmd( cu_client, "0");
		qc::stuffcmd(cu_client, qstr::n0);
		// return;
		return;
	}
	// if(cu_f < 0)
	if (cu_f < 0.0f)
	{
		// cu_isNegative = cu_TRUE;
		cu_isNegative = G->TRUE_;
		// cu_f = fabs(cu_f);
		cu_f = qbi::fabs(cu_f);
	}
	// cu_intpart = floor(cu_f);
	cu_intpart = qbi::floor(cu_f);
	// if(cu_isNegative)
	if (cu_isNegative != 0.0f)
	{
		// stuffcmd( cu_client, "-");
		qc::stuffcmd(cu_client, qstr::dash);
	}
	// cu_stuffcmd_int( cu_client, cu_intpart, 0);
	qc::cu_stuffcmd_int(cu_client, cu_intpart, 0.0f);
	// stuffcmd( cu_client, ".");
	qc::stuffcmd(cu_client, qstr::dot);
	// cu_decpart = cu_mod( cu_f, 1);
	cu_decpart = qc::cu_mod(cu_f, 1.0f);
	// cu_decpart = cu_decpart * 10000;
	cu_decpart = cu_decpart * 10000.0f;
	// cu_stuffcmd_int( cu_client, cu_decpart, 10000);
	qc::cu_stuffcmd_int(cu_client, cu_decpart, 10000.0f);
	// }
}

// copper/cu_utility.qc:781
void cu_dprint_digit (float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint_digit);
	float cu_d;
	// cu_d = floor(cu_f);
	cu_d = qbi::floor(cu_f);
	// cu_d = cu_mod(cu_d, 10);
	cu_d = qc::cu_mod(cu_d, 10.0f);
	// if(cu_d == 0)  dprint("0");
	if (cu_d == 0.0f)
	{
		bi::dprint (qstr::n0);
		// }
		return;
	}
	// else if(cu_d == 1) dprint("1");
	if (cu_d == 1.0f)
	{
		bi::dprint (qstr::n1);
		// }
		return;
	}
	// else if(cu_d == 2) dprint("2");
	if (cu_d == 2.0f)
	{
		bi::dprint (qstr::n2);
		// }
		return;
	}
	// else if(cu_d == 3) dprint("3");
	if (cu_d == 3.0f)
	{
		bi::dprint (qstr::n3);
		// }
		return;
	}
	// else if(cu_d == 4) dprint("4");
	if (cu_d == 4.0f)
	{
		bi::dprint (qstr::n4);
		// }
		return;
	}
	// else if(cu_d == 5) dprint("5");
	if (cu_d == 5.0f)
	{
		bi::dprint (qstr::n5);
		// }
		return;
	}
	// else if(cu_d == 6) dprint("6");
	if (cu_d == 6.0f)
	{
		bi::dprint (qstr::n6);
		// }
		return;
	}
	// else if(cu_d == 7) dprint("7");
	if (cu_d == 7.0f)
	{
		bi::dprint (qstr::n7);
		// }
		return;
	}
	// else if(cu_d == 8) dprint("8");
	if (cu_d == 8.0f)
	{
		bi::dprint (qstr::n8);
		// }
		return;
	}
	// else if(cu_d == 9) dprint("9");
	if (cu_d == 9.0f)
	{
		bi::dprint (qstr::n9);
	}
	// }
}

// copper/cu_utility.qc:799
void cu_dprint_int (float cu_f, float cu_numdigits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint_int);
	float cu_tmp;
	// if(cu_f == 0)
	if (cu_f == 0.0f)
	{
		// dprint("0");
		bi::dprint (qstr::n0);
		// return;
		return;
	}
	// if(cu_f < 0)
	if (cu_f < 0.0f)
	{
		// dprint("-");
		bi::dprint (qstr::dash);
		// cu_f = fabs(cu_f);
		cu_f = qbi::fabs(cu_f);
	}
	// if(cu_numdigits <= 0)
	if (cu_numdigits <= 0.0f)
	{
		// cu_tmp = cu_f;
		cu_tmp = cu_f;
		// cu_numdigits = 1;
		cu_numdigits = 1.0f;
		// while(cu_tmp >= 1){
		for (;;)
		{
			frame.loop ();
			if (!(cu_tmp >= 1.0f)) break;
			// cu_tmp = cu_tmp / 10;
			cu_tmp = cu_tmp / 10.0f;
			// cu_numdigits = cu_numdigits * 10;
			cu_numdigits = cu_numdigits * 10.0f;
		}
		// }
	}
	// while( cu_numdigits > 1 )
	for (;;)
	{
		frame.loop ();
		if (!(cu_numdigits > 1.0f)) break;
		// cu_numdigits = cu_numdigits / 10;
		cu_numdigits = cu_numdigits / 10.0f;
		// cu_tmp = cu_f / cu_numdigits;
		cu_tmp = cu_f / cu_numdigits;
		// cu_dprint_digit( cu_tmp );
		qc::cu_dprint_digit(cu_tmp);
	}
	// }
	// }
}

// copper/cu_utility.qc:833
void cu_dprint_float (float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint_float);
	float cu_intpart, cu_decpart, cu_isNegative;
	// cu_isNegative = cu_FALSE;
	cu_isNegative = G->cVR_OffHand;
	// if(cu_f == 0)
	if (cu_f == 0.0f)
	{
		// dprint( "0");
		bi::dprint (qstr::n0);
		// return;
		return;
	}
	// if(cu_f < 0)
	if (cu_f < 0.0f)
	{
		// cu_isNegative = cu_TRUE;
		cu_isNegative = G->TRUE_;
		// cu_f = fabs(cu_f);
		cu_f = qbi::fabs(cu_f);
	}
	// cu_intpart = floor(cu_f);
	cu_intpart = qbi::floor(cu_f);
	// if(cu_isNegative)
	if (cu_isNegative != 0.0f)
	{
		// dprint( "-");
		bi::dprint (qstr::dash);
	}
	// cu_dprint_int( cu_intpart, 0);
	qc::cu_dprint_int(cu_intpart, 0.0f);
	// dprint(".");
	bi::dprint (qstr::dot);
	// cu_decpart = cu_mod( cu_f, 1);
	cu_decpart = qc::cu_mod(cu_f, 1.0f);
	// cu_decpart = cu_decpart * 10000;
	cu_decpart = cu_decpart * 10000.0f;
	// cu_dprint_int(cu_decpart, 10000);
	qc::cu_dprint_int(cu_decpart, 10000.0f);
	// }
}

// copper/cu_utility.qc:867
void cu_dprint_vector (glm::vec3 cu_v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dprint_vector);
	// dprint("( ");
	bi::dprint (qstr::lp_space);
	// cu_dprint_float(cu_v_x);
	qc::cu_dprint_float(cu_v.x);
	// dprint(" ");
	bi::dprint (qstr::space);
	// cu_dprint_float(cu_v_y);
	qc::cu_dprint_float(cu_v.y);
	// dprint(" ");
	bi::dprint (qstr::space);
	// cu_dprint_float(cu_v_z);
	qc::cu_dprint_float(cu_v.z);
	// dprint(" )");
	bi::dprint (qstr::space_rp);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_bprint2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_bprint2 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)));
	QCPP_DONEG();
}
void cu_bprint3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_bprint3 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)));
	QCPP_DONEG();
}
void cu_bprint4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_bprint4 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)), Str (I(OFS_PARM3)));
	QCPP_DONEG();
}
void cu_bprint5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_bprint5 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)), Str (I(OFS_PARM3)), Str (I(OFS_PARM4)));
	QCPP_DONEG();
}
void cu_dprint2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dprint2 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)));
	QCPP_DONEG();
}
void cu_dprint3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dprint3 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)));
	QCPP_DONEG();
}
void cu_dprint4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dprint4 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)), Str (I(OFS_PARM3)));
	QCPP_DONEG();
}
void cu_dprint5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dprint5 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)), Str (I(OFS_PARM3)), Str (I(OFS_PARM4)));
	QCPP_DONEG();
}
void cu_centerprintlocal ()
{
	float *const qg = qcvm->globals;
	qc::cu_centerprintlocal (Ent (I(OFS_PARM0)), Str (I(OFS_PARM1)));
	QCPP_DONEG();
}
void cu_centerprintall ()
{
	float *const qg = qcvm->globals;
	qc::cu_centerprintall (Str (I(OFS_PARM0)));
	QCPP_DONEG();
}
void cu_centerprintothers ()
{
	float *const qg = qcvm->globals;
	qc::cu_centerprintothers (Str (I(OFS_PARM0)), Ent (I(OFS_PARM1)));
	QCPP_DONEG();
}
void cu_sprint_to_others ()
{
	float *const qg = qcvm->globals;
	qc::cu_sprint_to_others (Str (I(OFS_PARM0)), Ent (I(OFS_PARM1)));
	QCPP_DONEG();
}
void cu_sprint2_to_others ()
{
	float *const qg = qcvm->globals;
	qc::cu_sprint2_to_others (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Ent (I(OFS_PARM2)));
	QCPP_DONEG();
}
void cu_sprint3_to_others ()
{
	float *const qg = qcvm->globals;
	qc::cu_sprint3_to_others (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)), Ent (I(OFS_PARM3)));
	QCPP_DONEG();
}
void cu_sprint4_to_others ()
{
	float *const qg = qcvm->globals;
	qc::cu_sprint4_to_others (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)), Str (I(OFS_PARM3)), Ent (I(OFS_PARM4)));
	QCPP_DONEG();
}
void cu_sprint5_to_others ()
{
	float *const qg = qcvm->globals;
	qc::cu_sprint5_to_others (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)), Str (I(OFS_PARM3)), Str (I(OFS_PARM4)), Ent (I(OFS_PARM5)));
	QCPP_DONEG();
}
void cu_bprint_int ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_bprint_int (F(OFS_PARM0));
}
void cu_has_invis ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_has_invis (Ent (I(OFS_PARM0)));
}
void cu_has_quad ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_has_quad (Ent (I(OFS_PARM0)));
}
void cu_has_invuln ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_has_invuln (Ent (I(OFS_PARM0)));
}
void cu_has_biosuit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_has_biosuit (Ent (I(OFS_PARM0)));
}
void cu_findradiusplus ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_findradiusplus (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), Str (I(OFS_PARM3))).ofs ();
}
void cu_findalltargets ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_findalltargets (Ent (I(OFS_PARM0))).ofs ();
}
void cu_findalltargeters ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_findalltargeters (Ent (I(OFS_PARM0))).ofs ();
}
void cu_findunlocked ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_findunlocked (Ent (I(OFS_PARM0)), I(OFS_PARM1), Str (I(OFS_PARM2))).ofs ();
}
void cu_findunlockedtarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_findunlockedtarget (Ent (I(OFS_PARM0)), Ent (I(OFS_PARM1))).ofs ();
}
void cu_precache_sound_safe ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_precache_sound_safe (Str (I(OFS_PARM0))).id ();
}
void cu_precache_sound2_safe ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_precache_sound2_safe (Str (I(OFS_PARM0))).id ();
}
void cu_precache_model_safe ()
{
	float *const qg = qcvm->globals;
	qc::cu_precache_model_safe (game::self (), Str (I(OFS_PARM0)));
	QCPP_DONEG();
}
void cu_precache_model2_safe ()
{
	float *const qg = qcvm->globals;
	qc::cu_precache_model2_safe (game::self (), Str (I(OFS_PARM0)));
	QCPP_DONEG();
}
void cu_precache_model3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_precache_model3 (game::self (), Str (I(OFS_PARM0)));
	QCPP_DONEG();
}
void cu_precache_sound3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_precache_sound3 (Str (I(OFS_PARM0)));
	QCPP_DONEG();
}
void cu_localtime ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_localtime (Ent (I(OFS_PARM0)));
}
void cu_zeroconvert ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_zeroconvert (F(OFS_PARM0));
}
void cu_zeroconvertdefault ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_zeroconvertdefault (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_zeroconvertdefault_saturate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_zeroconvertdefault_saturate (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_playercount_convert ()
{
	float *const qg = qcvm->globals;
	qc::cu_playercount_convert (game::self (), I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_BoundsCenter ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_BoundsCenter (Ent (I(OFS_PARM0)));
	QSETV(OFS_RETURN, r);
}
void cu_BoundsAngleSize ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_BoundsAngleSize (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_BoundsTouching ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_BoundsTouching (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), F(OFS_PARM4));
}
void cu_EntitiesTouching ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_EntitiesTouching (Ent (I(OFS_PARM0)), Ent (I(OFS_PARM1)));
}
void cu_PlaneTest ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_PlaneTest (QV(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
}
void cu_BoxPlaneTest ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_BoxPlaneTest (QV(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
}
void cu_stuffcmd_digit ()
{
	float *const qg = qcvm->globals;
	qc::cu_stuffcmd_digit (Ent (I(OFS_PARM0)), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_stuffcmd_int ()
{
	float *const qg = qcvm->globals;
	qc::cu_stuffcmd_int (Ent (I(OFS_PARM0)), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void cu_stuffcmd_float ()
{
	float *const qg = qcvm->globals;
	qc::cu_stuffcmd_float (Ent (I(OFS_PARM0)), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_dprint_digit ()
{
	float *const qg = qcvm->globals;
	qc::cu_dprint_digit (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_dprint_int ()
{
	float *const qg = qcvm->globals;
	qc::cu_dprint_int (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_dprint_float ()
{
	float *const qg = qcvm->globals;
	qc::cu_dprint_float (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_dprint_vector ()
{
	float *const qg = qcvm->globals;
	qc::cu_dprint_vector (QV(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
