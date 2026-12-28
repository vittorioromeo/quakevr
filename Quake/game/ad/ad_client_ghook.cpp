// ad_client_ghook.cpp -- the game code of QuakeC's ad/ad_client_ghook.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_ghook.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int velocity = 16;
constexpr int mdl = 496;
constexpr int ad_gh_dmg_x = 3606;
constexpr int ad_gh_dmg_y = 3607;
constexpr int ad_gh_dmg_z = 3608;
constexpr int ad_pain_finished = 3035;
constexpr int punchangle_x = 25;
constexpr int ad_gh_searchstr = 3582;
constexpr int targetname = 91;
constexpr int oldorigin = 13;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_GrappleHook_Distance = 10374;
constexpr int ad_GrappleHook_MisFire = 10375;
constexpr int ad_GrappleHook_Beam = 10376;
constexpr int ad_GrappleHook_Reset = 10377;
constexpr int ad_GrappleHook_ResetNoParm = 10378;
constexpr int ad_GrappleHook_DebugCreate = 10379;
constexpr int ad_GrappleHook_DebugUpdate = 10380;
constexpr int ad_GrappleHook_Display = 10381;
constexpr int ad_GrappleHook_Setup = 10382;
constexpr int ad_GrappleHook_Thinking = 10383;
constexpr int ad_GrappleHook_Touch = 10384;
constexpr int ad_W_FireGrapple = 10385;
constexpr int ad_GrappleHook_Client = 10386;
constexpr int ad_func_ghook_impact = 10387;
constexpr int ad_func_ghook_count = 10388;
constexpr int ad_func_ghook_bbox = 10389;
constexpr int ad_func_ghook_trigger = 10390;
constexpr int ad_func_ghook_touch = 10391;
constexpr int ad_func_ghook_think = 10392;
constexpr int ad_func_ghook_setup = 10393;
constexpr int ad_func_ghook_on = 10394;
constexpr int ad_func_ghook_off = 10395;
constexpr int ad_func_grapplehook = 10396;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boost {67791}; // "BOOST"
constexpr game::StrImm d_boost_chain {67820}; // "D Boost chain   "
constexpr game::StrImm d_early_pull {67795}; // "D Early Pull    "
constexpr game::StrImm d_hook_speed {67799}; // "D Hook Speed    "
constexpr game::StrImm d_jump_chain {67818}; // "D Jump chain    "
constexpr game::StrImm d_linear_chain {67816}; // "D Linear chain  "
constexpr game::StrImm d_max_distance {67797}; // "D Max Distance  "
constexpr game::StrImm d_min_beam {67805}; // "D Min Beam      "
constexpr game::StrImm d_min_distance {67803}; // "D Min Distance  "
constexpr game::StrImm d_monster_dmg {67809}; // "D Monster Dmg   "
constexpr game::StrImm d_move_monster {67822}; // "D Move monster  "
constexpr game::StrImm d_move_style {67788}; // "D Move Style    "
constexpr game::StrImm d_player_dmg {67807}; // "D Player Dmg    "
constexpr game::StrImm d_pull_speed {67801}; // "D Pull Speed    "
constexpr game::StrImm d_world_dmg {67811}; // "D World Dmg     "
constexpr game::StrImm debug_markers {67815}; // "- Debug Markers "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_hooks {67813}; // "- Func Hooks    "
constexpr game::StrImm ghookproj {67824}; // "ghookproj"
constexpr game::StrImm line {67790}; // " LINE"
constexpr game::StrImm line_nl {67793}; // "  LINE\n"
constexpr game::StrImm nl {67149}; // "-----------------------------------\n"
constexpr game::StrImm nl_2 {67787}; // ".................................\n"
constexpr game::StrImm nl_3 {53510}; // "\n"
constexpr game::StrImm nl_4 {67814}; // "     -\n"
constexpr game::StrImm nl_nl {67786}; // "\n.................................\n"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm trick {67792}; // "TRICK"
constexpr game::StrImm w_boost_chain {67821}; // "W Boost chain   "
constexpr game::StrImm w_early_pull {67796}; // "W Early Pull    "
constexpr game::StrImm w_func_gh_only_yes_nl {67794}; // "W Func GH Only    YES    --\n"
constexpr game::StrImm w_hook_speed {67800}; // "W Hook Speed    "
constexpr game::StrImm w_jump_chain {67819}; // "W Jump chain    "
constexpr game::StrImm w_linear_chain {67817}; // "W Linear chain  "
constexpr game::StrImm w_max_distance {67798}; // "W Max Distance  "
constexpr game::StrImm w_min_beam {67806}; // "W Min Beam      "
constexpr game::StrImm w_min_distance {67804}; // "W Min Distance  "
constexpr game::StrImm w_monster_dmg {67810}; // "W Monster Dmg   "
constexpr game::StrImm w_move_monster {67823}; // "W Move monster  "
constexpr game::StrImm w_move_style {67789}; // "W Move Style    "
constexpr game::StrImm w_player_dmg {67808}; // "W Player Dmg    "
constexpr game::StrImm w_pull_speed {67802}; // "W Pull Speed    "
constexpr game::StrImm w_world_dmg {67812}; // "W World Dmg     "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client_ghook.qc:96
void ad_GrappleHook_Distance (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Distance);
	if (!self->ad_hookent)
	{
		return;
	}
	self.set (&qfields::ad_gh_hookdist, qbi::vlen (E (self->ad_hookent)->origin - self->origin));
}

// ad/ad_client_ghook.qc:103
void ad_GrappleHook_MisFire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_MisFire);
	if (self->ad_gh_misfire < G->time)
	{
		qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_MISFIRE), 1.0f, qk::ATTN_NORM);
		self.set (&qfields::ad_gh_misfire, G->time + qk::ad_GHC_TIMEMISFIRE);
	}
}

// ad/ad_client_ghook.qc:115
void ad_GrappleHook_Beam (Ent ad_beamhook, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Beam);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_BEAM);
	qc::WriteEntity (to::everyoneLossy (), ad_beamhook);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteCoord (to::everyoneLossy (), E (ad_beamhook)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (ad_beamhook)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (ad_beamhook)->origin.z);
	qc::WriteCoord (to::everyoneLossy (), E (ad_targ)->origin.x + E (ad_beamhook)->ad_meleeoffset.x);
	qc::WriteCoord (to::everyoneLossy (), E (ad_targ)->origin.y + E (ad_beamhook)->ad_meleeoffset.y);
	qc::WriteCoord (to::everyoneLossy (), E (ad_targ)->origin.z + E (ad_beamhook)->ad_meleeoffset.z);
}

// ad/ad_client_ghook.qc:133
void ad_GrappleHook_Reset (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Reset);
	if (E (ad_targ)->ad_classtype != qk::ad_CT_GHOOKPROJ)
	{
		return;
	}
	E (ad_targ)->owner.set (&qfields::ad_gh_onhook, 0.0f);
	E (ad_targ)->owner.set (&qfields::ad_gh_hookout, 0.0f);
	E (ad_targ)->owner.set (&qfields::ad_gh_pullchain, 0.0f);
	if (E (E (ad_targ)->owner)->ad_gh_blockhook < G->time)
	{
		E (ad_targ)->owner.set (&qfields::ad_gh_blockhook, G->time + qk::ad_GHC_TIMERESET);
	}
	E (ad_targ)->owner.set (&qfields::ad_gh_debugafter, qk::ad_GHC_DEBUGAFTER);
	bi::setmodel (ad_targ, qstr::empty);
	bi::setsize (ad_targ, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (ad_targ, E (E (ad_targ)->owner)->origin);
	ad_targ.set (&qfields::movetype, qk::MOVETYPE_NONE);
	ad_targ.set (&qfields::solid, qk::SOLID_NOT);
	// ad_targ.frame = ad_GH_PROJOPEN; ad_targ.skin = 0;
	ad_targ.set (&qfields::frame, 0.0f);
	ad_targ.set (&qfields::skin, 0.0f);
	ad_targ.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	ad_targ.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	ad_targ.set (&qfields::flags, 0.0f);
	ad_targ.set (&qfields::effects, 0.0f);
	ad_targ.set (&qfields::ad_attack_finished, 0.0f);
}

// ad/ad_client_ghook.qc:159
void ad_GrappleHook_ResetNoParm (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_ResetNoParm);
	qc::ad_GrappleHook_Reset (self);
}

// ad/ad_client_ghook.qc:167
void ad_GrappleHook_DebugCreate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_DebugCreate);
	if (qc::ad_query_configflag (qk::ad_SVR_DEVHELPER) != 0.0f)
	{
		return;
	}
	if (G->ad_developer == 0.0f)
	{
		return;
	}
	if (self->ad_gh_debugmove < 1.0f)
	{
		return;
	}
	if (self->ad_hookchain)
	{
		return;
	}
	float ad_debugloop = 0.0f;
	int ad_hook_prev = G->world.ofs ();
	int ad_hook_first = G->world.ofs ();
	int ad_hookdiam = G->world.ofs ();
	while (frame.turn () && (ad_debugloop < self->ad_gh_debugmove))
	{
		ad_hookdiam = bi::spawn ().ofs ();
		Ent (ad_hookdiam).set (&qfields::ad_classtype, qk::ad_CT_DEVMARKER);
		Ent (ad_hookdiam).set (&qfields::movetype, qk::MOVETYPE_NONE);
		Ent (ad_hookdiam).set (&qfields::solid, qk::SOLID_NOT);
		bi::setmodel (Ent (ad_hookdiam), Str (G->ad_MODEL_BROKEN));
		glm::vec3 v0 = self->origin;
		v0 = v0 + qc::ad_vecrand (8.0f, 8.0f, 1.0f);
		bi::setorigin (Ent (ad_hookdiam), v0);
		bi::setsize (Ent (ad_hookdiam), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// Just setup
		Ent (ad_hookdiam).set (&qfields::skin, qk::ad_SPNMARK_RED);
		Ent (ad_hookdiam).set (&qfields::frame, 0.0f);
		// Sanity check for debug
		Ent (ad_hookdiam).set (&qfields::count, ad_debugloop);
		if (G->ad_engine == qk::ad_ENG_DPEXT)
		{
			Ent (ad_hookdiam).set (&qfields::effects, E (ad_hookdiam)->effects + qk::ad_EF_NOSHADOW);
		}
		if (ad_hook_first == G->world.ofs ())
		{
			ad_hook_first = ad_hookdiam;
		}
		if (ad_hook_prev == G->world.ofs ())
		{
			ad_hook_prev = ad_hookdiam;
		}
		Ent (ad_hook_prev).set (&qfields::ad_hookchain, Ent (ad_hookdiam));
		ad_hook_prev = ad_hookdiam;
		ad_debugloop = ad_debugloop + 1.0f;
	}
	Ent (ad_hookdiam).set (&qfields::ad_hookchain, Ent (ad_hook_first));
	self.set (&qfields::ad_hookchain, Ent (ad_hook_first));
}

// ad/ad_client_ghook.qc:215
void ad_GrappleHook_DebugUpdate (Ent self, float ad_markskin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_DebugUpdate);
	if (qc::ad_query_configflag (qk::ad_SVR_DEVHELPER) != 0.0f)
	{
		return;
	}
	if (G->ad_developer == 0.0f)
	{
		return;
	}
	if (!self->ad_hookchain)
	{
		return;
	}
	if (ad_markskin < qk::ad_SPNMARK_YELLOW)
	{
		ad_markskin = qk::ad_SPNMARK_YELLOW;
	}
	if (ad_markskin > qk::ad_SPNMARK_WHITE)
	{
		ad_markskin = qk::ad_SPNMARK_WHITE;
	}
	self->ad_hookchain.set (&qfields::skin, ad_markskin);
	bi::setorigin (self->ad_hookchain, self->origin);
	self.set (&qfields::ad_hookchain, E (self->ad_hookchain)->ad_hookchain);
}

// ad/ad_client_ghook.qc:235
void ad_GrappleHook_Display (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Display);
	if (!self->ad_hookent)
	{
		return;
	}
	game::dprint (qstr::nl_nl, qstr::nl, qstr::nl_2);
	if (self->ad_gh_hookstyle == qk::ad_GHC_HOOKSTYLE)
	{
		bi::dprint (qstr::d_move_style);
	}
	else
	{
		bi::dprint (qstr::w_move_style);
	}
	if (self->ad_gh_hookstyle == qk::ad_GNC_HOOKLINE)
	{
		bi::dprint (qstr::line);
	}
	else if (self->ad_gh_hookstyle == qk::ad_GNC_HOOKBOOST)
	{
		bi::dprint (qstr::boost);
	}
	else if (self->ad_gh_hookstyle == qk::ad_GNC_HOOKTRICK)
	{
		bi::dprint (qstr::trick);
	}
	// if (ad_GHC_HOOKSTYLE == ad_GNC_HOOKLINE) dprint("  LINE\n");
	bi::dprint (qstr::line_nl);
	if (self->ad_gh_funchookonly == 1.0f)
	{
		bi::dprint (qstr::w_func_gh_only_yes_nl);
	}
	if (self->ad_gh_hookearly == qk::ad_GHC_HOOKEARLY)
	{
		bi::dprint (qstr::d_early_pull);
	}
	else
	{
		bi::dprint (qstr::w_early_pull);
	}
	qc::ad_lftos (self, self->ad_gh_hookearly, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_HOOKEARLY, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_3);
	if (E (self->ad_hookent)->ad_gh_maxdist == qk::ad_GHC_MAXDIST)
	{
		bi::dprint (qstr::d_max_distance);
	}
	else
	{
		bi::dprint (qstr::w_max_distance);
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_maxdist, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_MAXDIST, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_3);
	if (E (self->ad_hookent)->ad_gh_hookspeed == qk::ad_GHC_HOOKSPEED)
	{
		bi::dprint (qstr::d_hook_speed);
	}
	else
	{
		bi::dprint (qstr::w_hook_speed);
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_hookspeed, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_HOOKSPEED, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	self->ad_hookent.set (&qfields::ad_gh_timetravel,
	                      E (self->ad_hookent)->ad_gh_maxdist / E (self->ad_hookent)->ad_gh_hookspeed);
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_timetravel, 2.0f, 2.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_3);
	if (E (self->ad_hookent)->ad_gh_pullspeed == qk::ad_GHC_PULLSPEED)
	{
		bi::dprint (qstr::d_pull_speed);
	}
	else
	{
		bi::dprint (qstr::w_pull_speed);
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_pullspeed, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_PULLSPEED, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_3);
	if (E (self->ad_hookent)->ad_gh_mindist == qk::ad_GHC_MINDIST)
	{
		bi::dprint (qstr::d_min_distance);
	}
	else
	{
		bi::dprint (qstr::w_min_distance);
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_mindist, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_MINDIST, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_3);
	if (E (self->ad_hookent)->ad_gh_minbeam == qk::ad_GHC_MINBEAM)
	{
		bi::dprint (qstr::d_min_beam);
	}
	else
	{
		bi::dprint (qstr::w_min_beam);
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_minbeam, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_MINBEAM, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_3);
	if (E (self->ad_hookent)->ad_gh_dmg.x == qk::ad_GHC_DMGPLAYER)
	{
		bi::dprint (qstr::d_player_dmg);
	}
	else
	{
		bi::dprint (qstr::w_player_dmg);
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_dmg.x, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_DMGPLAYER, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_3);
	if (E (self->ad_hookent)->ad_gh_dmg.y == qk::ad_GHC_DMGMONSTER)
	{
		bi::dprint (qstr::d_monster_dmg);
	}
	else
	{
		bi::dprint (qstr::w_monster_dmg);
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_dmg.y, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_DMGMONSTER, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_3);
	if (E (self->ad_hookent)->ad_gh_dmg.z == qk::ad_GHC_DMGWORLD)
	{
		bi::dprint (qstr::d_world_dmg);
	}
	else
	{
		bi::dprint (qstr::w_world_dmg);
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_dmg.z, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::space);
	qc::ad_lftos (self, qk::ad_GHC_DMGWORLD, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	game::dprint (qstr::nl_3, qstr::func_hooks);
	float ad_trigtotal = qc::ad_func_ghook_count ();
	qc::ad_lftos (self, ad_trigtotal, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	game::dprint (qstr::nl_4, qstr::debug_markers);
	qc::ad_lftos (self, self->ad_gh_debugmove, 5.0f, 0.0f, qk::ad_BUFFER_DPRINT);
	bi::dprint (qstr::nl_4);
	if (qveq (E (self->ad_hookent)->ad_gh_linechain, qk::ad_GHC_LINECHAIN))
	{
		bi::dprint (qstr::d_linear_chain);
	}
	else
	{
		bi::dprint (qstr::w_linear_chain);
	}
	game::dprint (E (self->ad_hookent)->ad_gh_linechain, qstr::nl_3);
	if (qveq (E (self->ad_hookent)->ad_gh_jumpchain, qk::ad_GHC_JUMPCHAIN))
	{
		bi::dprint (qstr::d_jump_chain);
	}
	else
	{
		bi::dprint (qstr::w_jump_chain);
	}
	game::dprint (E (self->ad_hookent)->ad_gh_jumpchain, qstr::nl_3);
	if (qveq (E (self->ad_hookent)->ad_gh_boostchain, qk::ad_GHC_BOOSTCHAIN))
	{
		bi::dprint (qstr::d_boost_chain);
	}
	else
	{
		bi::dprint (qstr::w_boost_chain);
	}
	game::dprint (E (self->ad_hookent)->ad_gh_boostchain, qstr::nl_3);
	if (qveq (E (self->ad_hookent)->ad_gh_movemonster, qk::ad_GNC_MOVEMONS))
	{
		bi::dprint (qstr::d_move_monster);
	}
	else
	{
		bi::dprint (qstr::w_move_monster);
	}
	game::dprint (E (self->ad_hookent)->ad_gh_movemonster, qstr::nl_3, qstr::nl);
}

// ad/ad_client_ghook.qc:348
void ad_GrappleHook_Setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Setup);
	self.set (&qfields::ad_hookent, bi::spawn ());
	self->ad_hookent.set (&qfields::owner, self);
	self->ad_hookent.set (&qfields::classname, qstr::ghookproj);
	self->ad_hookent.set (&qfields::ad_classtype, qk::ad_CT_GHOOKPROJ);
	self->ad_hookent.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_GHOOK));
	self->ad_hookent.set (&qfields::ad_meleeoffset, glm::vec3 (0.0f, 0.0f, 8.0f));
	if (E (G->world)->ad_gh_hookstyle == qk::ad_GNC_HOOKBOOST)
	{
		self.set (&qfields::ad_gh_hookstyle, qk::ad_GNC_HOOKBOOST);
	}
	else if (E (G->world)->ad_gh_hookstyle == qk::ad_GNC_HOOKTRICK)
	{
		self.set (&qfields::ad_gh_hookstyle, qk::ad_GNC_HOOKTRICK);
	}
	else
	{
		self.set (&qfields::ad_gh_hookstyle, qk::ad_GHC_HOOKSTYLE);
	}
	if (E (G->world)->ad_gh_hookearly > 0.0f)
	{
		self.set (&qfields::ad_gh_hookearly, E (G->world)->ad_gh_hookearly);
	}
	else
	{
		self.set (&qfields::ad_gh_hookearly, qk::ad_GHC_HOOKEARLY);
	}
	if (self->ad_gh_hookearly < 0.0f)
	{
		self.set (&qfields::ad_gh_hookearly, 0.0f);
	}
	else if (self->ad_gh_hookearly > qk::ad_GHC_MAXSPEED)
	{
		self.set (&qfields::ad_gh_hookearly, qk::ad_GHC_MAXSPEED);
	}
	if (E (G->world)->ad_gh_funchookonly > 0.0f)
	{
		self.set (&qfields::ad_gh_funchookonly, 1.0f);
	}
	else
	{
		self.set (&qfields::ad_gh_funchookonly, 0.0f);
	}
	if (E (G->world)->ad_gh_maxdist > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_maxdist, E (G->world)->ad_gh_maxdist);
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_maxdist, qk::ad_GHC_MAXDIST);
	}
	if (E (G->world)->ad_gh_hookspeed > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_hookspeed, E (G->world)->ad_gh_hookspeed);
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_hookspeed, qk::ad_GHC_HOOKSPEED);
	}
	if (E (self->ad_hookent)->ad_gh_hookspeed < 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_hookspeed, 0.0f);
	}
	else if (E (self->ad_hookent)->ad_gh_hookspeed > qk::ad_GHC_MAXSPEED)
	{
		self->ad_hookent.set (&qfields::ad_gh_hookspeed, qk::ad_GHC_MAXSPEED);
	}
	self->ad_hookent.set (&qfields::ad_gh_timetravel,
	                      E (self->ad_hookent)->ad_gh_maxdist / E (self->ad_hookent)->ad_gh_hookspeed);
	if (E (G->world)->ad_gh_pullspeed > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_pullspeed, E (G->world)->ad_gh_pullspeed);
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_pullspeed, qk::ad_GHC_PULLSPEED);
	}
	if (E (self->ad_hookent)->ad_gh_pullspeed < 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_pullspeed, 0.0f);
	}
	else if (E (self->ad_hookent)->ad_gh_pullspeed > qk::ad_GHC_MAXSPEED)
	{
		self->ad_hookent.set (&qfields::ad_gh_pullspeed, qk::ad_GHC_MAXSPEED);
	}
	if (E (G->world)->ad_gh_mindist > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_mindist, E (G->world)->ad_gh_mindist);
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_mindist, qk::ad_GHC_MINDIST);
	}
	if (E (self->ad_hookent)->ad_gh_mindist > E (self->ad_hookent)->ad_gh_pullspeed)
	{
		self->ad_hookent.set (&qfields::ad_gh_mindist, E (self->ad_hookent)->ad_gh_pullspeed);
	}
	if (E (G->world)->ad_gh_minbeam > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_minbeam, E (G->world)->ad_gh_minbeam);
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_minbeam, qk::ad_GHC_MINBEAM);
	}
	if (E (self->ad_hookent)->ad_gh_minbeam < 20.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_minbeam, 20.0f);
	}
	if (E (G->world)->ad_gh_dmg.x > 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_x, 486731, E (G->world)->ad_gh_dmg.x);
	}
	else
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_x, 486735, qk::ad_GHC_DMGPLAYER);
	}
	if (E (self->ad_hookent)->ad_gh_dmg.x < 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_x, 486742, 0.0f);
	}
	if (E (G->world)->ad_gh_dmg.y > 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_y, 486749, E (G->world)->ad_gh_dmg.y);
	}
	else
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_y, 486753, qk::ad_GHC_DMGMONSTER);
	}
	if (E (self->ad_hookent)->ad_gh_dmg.y < 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_y, 486760, 0.0f);
	}
	if (E (G->world)->ad_gh_dmg.z > 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_z, 486767, E (G->world)->ad_gh_dmg.z);
	}
	else
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_z, 486771, qk::ad_GHC_DMGWORLD);
	}
	if (E (self->ad_hookent)->ad_gh_dmg.z < 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_z, 486778, 0.0f);
	}
	if (E (G->world)->ad_gh_debugmove > 0.0f)
	{
		self.set (&qfields::ad_gh_debugmove, E (G->world)->ad_gh_debugmove);
	}
	else if (E (G->world)->ad_gh_debugmove < 0.0f)
	{
		self.set (&qfields::ad_gh_debugmove, qk::ad_GHC_DEBUGMARKS);
		// Default = OFF
	}
	else
	{
		self.set (&qfields::ad_gh_debugmove, 0.0f);
	}
	if (self->ad_gh_debugmove > qk::ad_GHC_DEBUGMARKS)
	{
		self.set (&qfields::ad_gh_debugmove, qk::ad_GHC_DEBUGMARKS);
	}
	if (!QI (qc::ad_CheckZeroVector (E (E (G->world)->ad_hookent)->ad_gh_linechain)))
	{
		self->ad_hookent.set (&qfields::ad_gh_linechain, E (E (G->world)->ad_hookent)->ad_gh_linechain);
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_linechain, qk::ad_GHC_LINECHAIN);
	}
	if (!QI (qc::ad_CheckZeroVector (E (E (G->world)->ad_hookent)->ad_gh_jumpchain)))
	{
		self->ad_hookent.set (&qfields::ad_gh_jumpchain, E (E (G->world)->ad_hookent)->ad_gh_jumpchain);
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_jumpchain, qk::ad_GHC_JUMPCHAIN);
	}
	if (!QI (qc::ad_CheckZeroVector (E (E (G->world)->ad_hookent)->ad_gh_boostchain)))
	{
		self->ad_hookent.set (&qfields::ad_gh_boostchain, E (E (G->world)->ad_hookent)->ad_gh_boostchain);
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_boostchain, qk::ad_GHC_BOOSTCHAIN);
	}
	if (!QI (qc::ad_CheckZeroVector (E (E (G->world)->ad_hookent)->ad_gh_movemonster)))
	{
		self->ad_hookent.set (&qfields::ad_gh_movemonster, E (E (G->world)->ad_hookent)->ad_gh_movemonster);
		return;
	}
	self->ad_hookent.set (&qfields::ad_gh_movemonster, qk::ad_GNC_MOVEMONS);
}

// ad/ad_client_ghook.qc:452
void ad_GrappleHook_Thinking (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Thinking);
	glm::vec3 v0;
	if ((self->enemy != G->world) && (float)((int)E (self->enemy)->ad_estate & (int)qk::ad_ESTATE_BLOCK))
	{
		qc::ad_GrappleHook_Reset (self);
		return;
	}
	if (E (self->enemy)->solid == qk::SOLID_SLIDEBOX)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		v0 = E (self->enemy)->origin;
		v0 = v0 + E (self->enemy)->mins;
		bi::setorigin (self, v0 + (E (self->enemy)->size * 0.5f));
	}
	else
	{
		v0 = E (self->enemy)->velocity;
		self.set (&qfields::velocity, v0);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_GrappleHook_Thinking));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_client_ghook.qc:475
void ad_GrappleHook_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Touch);
	if (qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f)
	{
		qc::ad_GrappleHook_Reset (G->self);
		return;
	}
	// Touching self, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + qk::ad_LARGE_TIMER);
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (E (G->other)->ad_classtype == qk::ad_CT_PLAYER)
	{
		Ent (E (G->self)->owner).set (&qfields::ad_gh_blockhook, G->time + qk::ad_GHC_TIMEOUT);
		if (G->coop == 0.0f)
		{
			qc::sound (Ent (QI (E (G->self)->owner.bits ())), qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_FLESH), 1.0f, qk::ATTN_NORM);
			qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->ad_gh_dmg.x, qk::ad_DAMARMOR);
			qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->ad_gh_dmg.x);
		}
		qc::ad_GrappleHook_Reset (G->self);
		return;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		Ent (E (G->self)->owner).set (&qfields::ad_gh_blockhook, G->time + qk::ad_GHC_TIMEOUT);
		if ((E (G->other)->ad_bossflag == 1.0f) || (E (G->other)->health < 1.0f) || !E (G->other)->takedamage)
		{
			qc::ad_GrappleHook_Reset (G->self);
			return;
		}
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		if (E (G->other)->ad_classgroup == qk::ad_CG_STONE)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_STONE), 1.0f, qk::ATTN_NORM);
			qc::ad_GrappleHook_Reset (G->self);
			return;
		}
		qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_FLESH), 1.0f, qk::ATTN_NORM);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->ad_gh_dmg.y, qk::ad_DAMARMOR);
		qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->ad_gh_dmg.x * 2.0f);
		if ((E (G->other)->ad_attack_state == qk::ad_AS_TURRET) || (E (G->other)->ad_movespeed < 0.0f) ||
		    (E (G->other)->ad_tetherlock == 1.0f))
		{
			qc::ad_GrappleHook_Reset (G->self);
			return;
		}
		if (E (G->other)->ad_classmove == qk::ad_MON_MOVEWALK)
		{
			bi::makevectors (E (G->self)->angles);
			glm::vec3 ad_pushmonster = E (G->self)->ad_gh_movemonster * (1.0f + (qbi::random () * 0.200000003f));
			QSETV (OFS_RETURN, qc::ad_attack_vector (ad_pushmonster));
			QSETV3 (G->other, fld::velocity, 487048, QV (OFS_RETURN));
			G->other.set (&qfields::flags, E (G->other)->flags - (float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND));
		}
		qc::ad_GrappleHook_Reset (G->self);
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_STONE), 1.0f, qk::ATTN_NORM);
	if (E (G->other)->takedamage != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->ad_gh_dmg.z, qk::ad_DAMARMOR);
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	Ent (E (G->self)->owner).set (&qfields::ad_gh_onhook, 1.0f);
	Ent (E (G->self)->owner)
	    .set (&qfields::flags,
	          E (E (G->self)->owner)->flags - (float)((int)E (E (G->self)->owner)->flags & (int)qk::FL_ONGROUND));
	game::self ().set (&qfields::dest1, E (E (G->self)->owner)->origin);
	game::self ().set (&qfields::dest2, E (G->self)->origin);
	game::self ().set (&qfields::enemy, G->other);
	game::self ().set (&qfields::frame, qk::ad_GH_PROJCLOSED);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_GrappleHook_Thinking));
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_client_ghook.qc:604
void ad_W_FireGrapple (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireGrapple);
	glm::vec3 ad_dir, ad_dirangles;
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	if (self->ad_gh_hookout == 1.0f)
	{
		return;
	}
	if (self->ad_gh_blockhook > G->time)
	{
		return;
	}
	if (!self->ad_hookent)
	{
		qc::ad_GrappleHook_Setup (self);
		qc::ad_GrappleHook_Display (self);
		qc::ad_GrappleHook_DebugCreate (self);
	}
	bi::makevectors (self->v_angle);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (E (self->ad_hookent)->ad_meleeoffset);
	glm::vec3 ad_dest = ad_org + (G->v_forward * (E (self->ad_hookent)->ad_gh_maxdist + 128.0f));
	qc::ad_func_ghook_bbox (1.0f);
	bi::traceline (ad_org, ad_dest, 0.0f, self);
	qc::ad_func_ghook_bbox (0.0f);
	float ad_dist = qbi::vlen (G->trace_endpos - ad_org);
	if (qc::ad_check_skycontent (self, G->trace_endpos) || (ad_dist > E (self->ad_hookent)->ad_gh_maxdist))
	{
		qc::ad_GrappleHook_MisFire (self);
		return;
	}
	if (E (G->trace_ent)->ad_classtype == qk::ad_CT_FUNCHOOK)
	{
		if ((float)((int)E (G->trace_ent)->spawnflags & (int)qk::ad_FUNC_GHOOKBLOCK) != 0.0f)
		{
			qc::ad_func_ghook_impact (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward, 1.0f);
			qc::ad_func_ghook_trigger (G->trace_ent, self, qk::ad_GH_FUNCBLOCK);
			qc::ad_GrappleHook_MisFire (self);
			return;
		}
		qc::ad_func_ghook_trigger (G->trace_ent, self, qk::ad_GH_FUNCUSED);
		self.set (&qfields::ad_gh_funchook, 1.0f);
		ad_dest = E (G->trace_ent)->oldorigin;
		ad_dirangles = bi::vectoangles (ad_dest - self->origin);
		ad_dirangles.x = 0.0f - ad_dirangles.x;
		bi::makevectors (ad_dirangles);
		ad_dir = G->v_forward * E (self->ad_hookent)->ad_gh_hookspeed;
	}
	else
	{
		if (self->ad_gh_funchookonly == 1.0f)
		{
			qc::ad_func_ghook_impact (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward, 1.0f);
			qc::ad_func_ghook_trigger (G->trace_ent, self, qk::ad_GH_FUNCBLOCK);
			qc::ad_GrappleHook_MisFire (self);
			return;
		}
		self.set (&qfields::ad_gh_funchook, 0.0f);
		bi::makevectors (self->v_angle);
		ad_dest = ad_org + (G->v_forward * E (self->ad_hookent)->ad_gh_maxdist);
		ad_dir = G->v_forward * E (self->ad_hookent)->ad_gh_hookspeed;
		ad_dirangles = bi::vectoangles (G->v_forward);
	}
	bi::traceline (ad_org, ad_dest, 1.0f, self);
	self->ad_hookent.set (&qfields::dest1, self->origin);
	self->ad_hookent.set (&qfields::dest2, G->trace_endpos);
	if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		self.set (&qfields::ad_gh_hookearly, 0.0f);
	}
	// Grapple is firing
	self.set (&qfields::ad_gh_hookout, 1.0f);
	// Still firing forward
	self.set (&qfields::ad_gh_onhook, 0.0f);
	// Pull on client system
	self.set (&qfields::ad_gh_pullchain, 1.0f);
	// First marker active
	self->ad_hookent.set (&qfields::ad_pain_finished, -1.0f);
	QSETF (self, fld::punchangle_x, 487266, -2.0f);
	float t1 = self->ad_hookent.bits ();
	Ent (QI (t1)).set (&qfields::volume, 0.5f + (qbi::random () * 0.5f));
	qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_GHOOKFIRE), E (self->ad_hookent)->volume, qk::ATTN_NORM);
	self->ad_hookent.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	self->ad_hookent.set (&qfields::solid, qk::SOLID_BBOX);
	bi::setmodel (self->ad_hookent, E (self->ad_hookent)->mdl);
	bi::setsize (self->ad_hookent, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self->ad_hookent.set (&qfields::frame, qk::ad_GH_PROJFLYING);
	bi::setorigin (self->ad_hookent, ad_org);
	self->ad_hookent.set (&qfields::velocity, ad_dir);
	self->ad_hookent.set (&qfields::angles, ad_dirangles);
	self->ad_hookent.set (&qfields::flags, 0.0f);
	self->ad_hookent.set (&qfields::touch, game::Fn (fnum::ad_GrappleHook_Touch));
	self->ad_hookent.set (&qfields::nextthink, G->time + E (self->ad_hookent)->ad_gh_timetravel);
	self->ad_hookent.set (&qfields::think, game::Fn (fnum::ad_GrappleHook_ResetNoParm));
}

// ad/ad_client_ghook.qc:762
void ad_GrappleHook_Client (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Client);
	float ad_chainlen, ad_f1;
	glm::vec3 ad_playervec, ad_chainvec, ad_chainnorm, ad_newvel, ad_boostsidevec, v0;
	if (!QI ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK)))
	{
		return;
	}
	if (E (self->ad_hookent)->ad_classtype != qk::ad_CT_GHOOKPROJ)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		qc::ad_GrappleHook_Reset (self->ad_hookent);
		return;
	}
	if (self->weapon != qk::IT_AXE)
	{
		qc::ad_GrappleHook_Reset (self->ad_hookent);
		return;
	}
	qc::ad_GrappleHook_Distance (self);
	if ((self->ad_gh_debugmove > 0.0f) && (E (self->ad_hookent)->ad_pain_finished < G->time))
	{
		if ((self->ad_gh_hookout == 1.0f) || (self->ad_gh_debugafter > 0.0f))
		{
			if (E (self->ad_hookent)->ad_pain_finished < 0.0f)
			{
				qc::ad_GrappleHook_DebugUpdate (self, qk::ad_GHC_DEBUGSTART);
			}
			else if (self->ad_gh_debugafter > 0.0f)
			{
				qc::ad_GrappleHook_DebugUpdate (self, qk::ad_GHC_DEBUGLETGO);
			}
			else if (self->ad_gh_hookdist <= E (self->ad_hookent)->ad_gh_mindist)
			{
				qc::ad_GrappleHook_DebugUpdate (self, qk::ad_GHC_DEBUGCLOSE);
			}
			else
			{
				qc::ad_GrappleHook_DebugUpdate (self, qk::ad_GHC_DEBUGCHAIN);
				// self.ad_hookent.ad_pain_finished = time + ad_GHC_DEBUGTIMER;
			}
			QSETF (self->ad_hookent, fld::ad_pain_finished, 487385, G->time + 0.0500000007f);
			if (self->ad_gh_debugafter > 0.0f)
			{
				self.set (&qfields::ad_gh_debugafter, self->ad_gh_debugafter - 1.0f);
			}
		}
	}
	if (((self->ad_gh_onhook == 1.0f) && self->button2) ||
	    ((self->ad_gh_onhook == 0.0f) && (self->ad_gh_hookearly > 0.0f) && self->button2))
	{
		bi::makevectors (self->angles);
		v0 = self->velocity;
		self.set (&qfields::velocity, v0 + qc::ad_attack_vector (E (self->ad_hookent)->ad_gh_jumpchain));
		self.set (&qfields::button2, 0.0f);
		qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_PLAYER_JUMP), 1.0f, qk::ATTN_NORM);
		self.set (&qfields::ad_gh_blockhook, G->time + qk::ad_GHC_TIMEOUT);
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS) != 0.0f)
		{
			self.set (&qfields::ad_jumpboots_onground, 1.0f);
		}
		qc::ad_GrappleHook_Reset (self->ad_hookent);
		return;
	}
	if (self->ad_gh_hookout == 0.0f)
	{
		return;
	}
	if (((self->ad_gh_onhook == 0.0f) && (self->ad_gh_hookearly == 0.0f)) ||
	    ((self->ad_gh_onhook == 0.0f) && (self->ad_gh_hookearly > 0.0f) && (self->ad_gh_hookdist < self->ad_gh_hookearly)))
	{
		qc::ad_GrappleHook_Beam (self->ad_hookent, self);
		return;
	}
	if (self->ad_gh_onhook == 1.0f)
	{
		if (!self->button0 && (self->ad_gh_hookstyle == qk::ad_GNC_HOOKTRICK))
		{
			qc::ad_GrappleHook_Reset (self->ad_hookent);
			return;
		}
		if (!self->button0 || (self->teleport_time > G->time))
		{
			qc::ad_GrappleHook_Reset (self->ad_hookent);
			return;
		}
	}
	if (self->ad_gh_pullchain == 1.0f)
	{
		if (self->ad_gh_hookstyle == qk::ad_GNC_HOOKLINE)
		{
			bi::makevectors (self->v_angle);
			v0 = self->origin;
			ad_playervec = v0 + qc::ad_attack_vector (E (self->ad_hookent)->ad_gh_linechain);
			ad_chainvec = E (self->ad_hookent)->origin - ad_playervec;
			ad_chainlen = qbi::vlen (ad_chainvec);
			ad_chainnorm = qbi::normalize (ad_chainvec);
			if (ad_chainlen <= E (self->ad_hookent)->ad_gh_mindist)
			{
				if (self->ad_gh_funchook == 1.0f)
				{
					ad_newvel = self->velocity;
				}
				else
				{
					ad_newvel = ad_chainnorm * (ad_chainlen * (E (self->ad_hookent)->ad_gh_mindist * 0.100000001f));
				}
			}
			else
			{
				ad_newvel = ad_chainnorm * E (self->ad_hookent)->ad_gh_pullspeed;
			}
			self.set (&qfields::velocity, ad_newvel);
		}
		else if (self->ad_gh_hookstyle == qk::ad_GNC_HOOKBOOST)
		{
			ad_chainlen = qbi::vlen (E (self->ad_hookent)->dest1 - E (self->ad_hookent)->dest2);
			float ad_boostlen = qbi::vlen (E (self->ad_hookent)->dest1 - self->origin);
			ad_chainnorm = qbi::normalize (E (self->ad_hookent)->origin - self->origin);
			float ad_boostperc = ad_boostlen / ad_chainlen;
			bi::makevectors (self->angles);
			glm::vec3 ad_boostforvec = G->v_forward * ((1.0f - ad_boostperc) * E (self->ad_hookent)->ad_gh_boostchain.x);
			glm::vec3 ad_boostupvec = G->v_up * (ad_boostperc * E (self->ad_hookent)->ad_gh_boostchain.z);
			if (self->v_angle.x > 0.0f)
			{
				ad_boostupvec = glm::vec3 (0.0f, 0.0f, 0.0f) - ad_boostupvec;
			}
			ad_newvel = ad_chainnorm * E (self->ad_hookent)->ad_gh_pullspeed;
			float ad_rightang = qc::ad_targangle (self, self->ad_hookent, 180.0f, 0.0f);
			// if (ad_rightang < (180-ad_GHC_SIDEANGLE) || ad_rightang > (180+ad_GHC_SIDEANGLE) ) {
			if ((ad_rightang < 160.0f) || (ad_rightang > 200.0f))
			{
				ad_boostsidevec = G->v_right * ((1.0f - ad_boostperc) * E (self->ad_hookent)->ad_gh_boostchain.y);
				// reversed
				if (ad_rightang > 180.0f)
				{
					ad_boostsidevec = glm::vec3 (0.0f, 0.0f, 0.0f) - ad_boostsidevec;
				}
				ad_newvel = ad_chainnorm * (E (self->ad_hookent)->ad_gh_pullspeed * (0.25f + (ad_boostperc * 0.75f)));
			}
			else
			{
				ad_boostsidevec = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			if (self->ad_gh_hookdist <= E (self->ad_hookent)->ad_gh_mindist)
			{
				if (self->ad_gh_funchook == 1.0f)
				{
					ad_newvel = self->velocity;
				}
				else
				{
					ad_newvel = ad_newvel + (ad_boostupvec * 0.5f);
				}
			}
			else
			{
				ad_newvel = ((ad_newvel + ad_boostforvec) + ad_boostupvec) + ad_boostsidevec;
			}
			self.set (&qfields::velocity, ad_newvel);
		}
		else if (self->ad_gh_hookstyle == qk::ad_GNC_HOOKTRICK)
		{
			ad_chainvec = E (self->ad_hookent)->origin - self->origin;
			ad_chainlen = qbi::vlen (ad_chainvec);
			ad_chainnorm = qbi::normalize (ad_chainvec);
			float ad_fixedlen = ad_chainlen;
			if (ad_chainlen == ad_fixedlen)
			{
				ad_playervec = ad_chainvec * (qdot (self->velocity, ad_chainvec) / qdot (ad_chainvec, ad_chainvec));
				float ad_f2 = (ad_chainlen - ad_fixedlen) * 5.0f;
				if (qdot (self->velocity, ad_chainvec) < 0.0f)
				{
					if (ad_chainlen > (ad_fixedlen + 25.0f))
					{
						self.set (&qfields::velocity, self->velocity - ad_playervec);
					}
					ad_f1 = ad_f2;
					// if player's velocity heading is towards the hook
				}
				else
				{
					if (qbi::vlen (ad_playervec) < ad_f2)
					{
						ad_f1 = ad_f2 - qbi::vlen (ad_playervec);
					}
					else
					{
						ad_f1 = 0.0f;
					}
				}
			}
			else
			{
				ad_f1 = 0.0f;
			}
			self.set (&qfields::velocity, self->velocity + (qbi::normalize (ad_chainvec) * ad_f1));
		}
	}
	if (self->ad_gh_hookdist > E (self->ad_hookent)->ad_gh_minbeam)
	{
		qc::ad_GrappleHook_Beam (self->ad_hookent, self);
	}
}

// ad/ad_client_ghook.qc:1002
void ad_func_ghook_impact (glm::vec3 ad_org, glm::vec3 ad_dir, float ad_part_qty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_impact);
	float ad_loop_count = 0.0f;
	float ad_part_col = 4.0f;
	while (frame.turn () && (ad_loop_count < 4.0f))
	{
		bi::particle (ad_org, ad_dir, ad_part_col + qbi::rint (qbi::random () * 7.0f), ad_part_qty);
		ad_loop_count = ad_loop_count + 1.0f;
	}
}

// ad/ad_client_ghook.qc:1014
float ad_func_ghook_count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_count);
	float ad_hookcount = 0.0f;
	int ad_funcent = bi::find (G->world, fld::ad_gh_searchstr, Str (G->ad_GHC_SEARCHSTR)).ofs ();
	while (frame.turn () && ad_funcent)
	{
		if (E (ad_funcent)->ad_classtype == qk::ad_CT_FUNCHOOK)
		{
			ad_hookcount = ad_hookcount + 1.0f;
		}
		ad_funcent = bi::find (Ent (ad_funcent), fld::ad_gh_searchstr, Str (G->ad_GHC_SEARCHSTR)).ofs ();
	}
	return ad_hookcount;
}

// ad/ad_client_ghook.qc:1033
void ad_func_ghook_bbox (float ad_switchbbox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_bbox);
	int ad_funcent = bi::find (G->world, fld::ad_gh_searchstr, Str (G->ad_GHC_SEARCHSTR)).ofs ();
	while (frame.turn () && ad_funcent)
	{
		if (E (ad_funcent)->ad_classtype == qk::ad_CT_FUNCHOOK)
		{
			if ((float)((int)E (ad_funcent)->ad_estate & (int)qk::ad_ESTATE_ON) != 0.0f)
			{
				if (!QI ((float)((int)E (ad_funcent)->spawnflags & (int)qk::ad_FUNC_GHOOKSOLID)))
				{
					if (ad_switchbbox != 0.0f)
					{
						Ent (ad_funcent).set (&qfields::solid, qk::SOLID_BBOX);
						bi::setsize (Ent (ad_funcent), E (ad_funcent)->ad_bbmins, E (ad_funcent)->ad_bbmaxs);
					}
					else
					{
						Ent (ad_funcent).set (&qfields::solid, qk::SOLID_NOT);
						if (!QI ((float)((int)E (ad_funcent)->spawnflags & (int)qk::ad_FUNC_GHOOKDISPLAY)))
						{
							bi::setsize (Ent (ad_funcent), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
						}
					}
				}
			}
		}
		ad_funcent = bi::find (Ent (ad_funcent), fld::ad_gh_searchstr, Str (G->ad_GHC_SEARCHSTR)).ofs ();
	}
}

// ad/ad_client_ghook.qc:1065
void ad_func_ghook_trigger (Ent ad_targ, Ent ad_cltarg, float ad_trigtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_trigger);
	if (E (ad_targ)->ad_classtype != qk::ad_CT_FUNCHOOK)
	{
		return;
	}
	if (E (ad_targ)->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI ((float)((int)E (ad_cltarg)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (ad_trigtype == qk::ad_GH_FUNCUSED)
	{
		if (QCPP_SNE (E (ad_targ)->noise, qstr::empty) && E (ad_targ)->ad_sound_emitter.bits ())
		{
			qc::sound (E (ad_targ)->ad_sound_emitter, qk::CHAN_VOICE, E (ad_targ)->noise, E (ad_targ)->volume, qk::ATTN_NORM);
		}
		if (QI (QCPP_SNE (E (ad_targ)->message, qstr::empty)))
		{
			qc::ad_centerprint (ad_cltarg, E (ad_targ)->message);
		}
	}
	else if (ad_trigtype == qk::ad_GH_FUNCBLOCK)
	{
		if (QCPP_SNE (E (ad_targ)->noise2, qstr::empty) && E (ad_targ)->ad_sound_emitter.bits ())
		{
			qc::sound (E (ad_targ)->ad_sound_emitter, qk::CHAN_VOICE, E (ad_targ)->noise2, E (ad_targ)->volume, qk::ATTN_NORM);
		}
		if (QI (QCPP_SNE (E (ad_targ)->ad_message2, qstr::empty)))
		{
			qc::ad_centerprint (ad_cltarg, E (ad_targ)->ad_message2);
		}
	}
	else
	{
		return;
	}
	if (E (ad_targ)->wait < 0.0f)
	{
		ad_targ.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		return;
	}
	ad_targ.set (&qfields::ad_attack_finished, G->time + E (ad_targ)->wait);
}

// ad/ad_client_ghook.qc:1095
void ad_func_ghook_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_touch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	if (E (G->self)->ad_pain_finished < G->time)
	{
		if (QCPP_SNE (E (G->self)->noise1, qstr::empty) && (E (G->self)->ad_invincible_finished < G->time) &&
		    E (G->self)->ad_sound_emitter.bits ())
		{
			qc::sound (Ent (QI (E (G->self)->ad_sound_emitter.bits ())),
			           qk::CHAN_VOICE,
			           Str (QI (E (G->self)->noise1.bits ())),
			           E (G->self)->volume,
			           qk::ATTN_NORM);
			game::self ().set (&qfields::ad_invincible_finished, G->time + E (G->self)->waitmin);
		}
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
		game::self ().set (&qfields::ad_pain_finished, G->time + 0.100000001f);
	}
}

// ad/ad_client_ghook.qc:1111
void ad_func_ghook_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_think);
	if (self->ad_estate == qk::ad_ESTATE_BLOCK)
	{
		return;
	}
	self.set (&qfields::alpha, (self->height * 0.800000012f) + (self->alpha * (qbi::random () * 0.400000006f)));
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKSOLID) != 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_client_ghook.qc:1122
void ad_func_ghook_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_setup);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->ad_target2));
	}
	if (!self->ad_movetarget)
	{
		self.set (&qfields::ad_movetarget, self);
	}
	if (E (self->ad_movetarget)->ad_classtype != qk::ad_CT_FUNCHOOK)
	{
		if (E (self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self->ad_movetarget));
		}
		else
		{
			self.set (&qfields::oldorigin, E (self->ad_movetarget)->origin);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKALPHA) != 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_func_ghook_think));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_client_ghook.qc:1149
void ad_func_ghook_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_on);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKSOLID) != 0.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::solid, qk::SOLID_BSP);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKDISPLAY) != 0.0f)
	{
		bi::setmodel (self, self->mdl);
		if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKSOLID) != 0.0f)
		{
			bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
		}
		if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_GHOOKALPHA) != 0.0f)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_func_ghook_think));
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			self.set (&qfields::ltime, G->time);
		}
	}
}

// ad/ad_client_ghook.qc:1187
void ad_func_ghook_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
}

// ad/ad_client_ghook.qc:1197
void ad_func_grapplehook ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_grapplehook);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCHOOK);
	game::self ().set (&qfields::ad_gh_searchstr, game::Str (G->ad_GHC_SEARCHSTR));
	// bmodel origin 0,0,0
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Save model for later
	int t1 = QCPP_ADDRESS (G->self, fld::mdl, 488008);
	QCPP_STOREP (t1, E (G->self)->model);
	// set size and link into world
	bi::setmodel (G->self, E (G->self)->mdl);
	// Save bmodel bounds for later
	game::self ().set (&qfields::ad_bbmins, E (G->self)->mins);
	game::self ().set (&qfields::ad_bbmaxs, E (G->self)->maxs);
	game::self ().set (&qfields::modelindex, 0.0f);
	// hide bmodel surface
	game::self ().set (&qfields::model, qstr::empty);
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 488029, QV (OFS_RETURN));
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	if (E (G->self)->wait == 0.0f)
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	if (E (G->self)->waitmin <= 0.0f)
	{
		game::self ().set (&qfields::waitmin, 1.0f);
	}
	qc::ad_trigger_bmodel_sounds (game::self ());
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise);
	}
	if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise1);
	}
	if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise2);
	}
	if (QCPP_SNE (E (G->self)->noise, qstr::empty) || QCPP_SNE (E (G->self)->noise1, qstr::empty) ||
	    QCPP_SNE (E (G->self)->noise2, qstr::empty))
	{
		game::self ().set (&qfields::ad_sound_emitter, bi::spawn ());
		bi::setorigin (E (G->self)->ad_sound_emitter, E (G->self)->oldorigin);
		Ent (E (G->self)->ad_sound_emitter).set (&qfields::ad_classtype, qk::ad_CT_SOUNDEMITTER);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_GHOOKALPHA) != 0.0f)
	{
		// Default transparent
		if (!QI (E (G->self)->alpha))
		{
			game::self ().set (&qfields::alpha, 0.5f);
		}
		// Used for think function
		game::self ().set (&qfields::height, E (G->self)->alpha);
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_FUNC_GHOOKDISPLAY));
	}
	if (E (G->self)->dmg > 0.0f)
	{
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_ghook_touch));
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_FUNC_GHOOKSOLID));
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_ghook_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_ghook_off));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		qc::ad_entity_state_off ();
	}
	else
	{
		qc::ad_entity_state_on ();
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_func_ghook_setup));
	game::self ().set (&qfields::nextthink, (G->time + 0.200000003f) + (qbi::random () * 0.300000012f));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
