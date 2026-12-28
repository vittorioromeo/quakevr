// rogue_teamplay.cpp -- the game code of QuakeC's rogue_teamplay.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_teamplay.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int frags = 49;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int GetCTFTeam = 8149;
constexpr int TeamArmorDam = 8150;
constexpr int TeamHealthDam = 8151;
constexpr int TeamResetCarrier = 8152;
constexpr int TeamAssists = 8153;
constexpr int TeamColorIsLegal = 8154;
constexpr int TeamSetSkin = 8155;
constexpr int TeamCheckTeam = 8156;
constexpr int TeamCheckLock = 8157;
constexpr int Team_weapon_touch = 8159;
constexpr int RegenFlag = 8161;
constexpr int TeamReturnFlag = 8162;
constexpr int TeamRegenFlags = 8163;
constexpr int TeamDropFlag = 8164;
constexpr int TeamDropFlagOfPlayer = 8165;
constexpr int TeamFlagTouch = 8166;
constexpr int TeamFlagBaseTouch = 8167;
constexpr int TeamFlagThink = 8168;
constexpr int place_flag = 8170;
constexpr int place_flagbase = 8171;
constexpr int item_flag_team1 = 8172;
constexpr int item_flag_team2 = 8173;
constexpr int item_flag = 8174;
constexpr int info_player_team1 = 8175;
constexpr int info_player_team2 = 8176;
constexpr int TeamSetUpdate = 8177;
constexpr int TeamCheckUpdate = 8178;
constexpr int func_ctf_wall = 8179;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm and_ {62787}; // " and "
constexpr game::StrImm bonus_frags_nl {62695}; // " bonus frags\n"
constexpr game::StrImm color {62706}; // "color "
constexpr game::StrImm comma_space {54021}; // ", "
constexpr game::StrImm defends {62696}; // " defends "
constexpr game::StrImm defends_the {62702}; // " defends the"
constexpr game::StrImm disconnect_nl {62708}; // "disconnect\n"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {62690}; // "........."
constexpr game::StrImm dot_dot_dot_dot_dot_dot_2 {62691}; // "............"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enemy_flag_carrier_killed {62694}; // "Enemy flag carrier killed: "
constexpr game::StrImm enemy_flag_carrier_killed_no_bonus {62693}; // "Enemy flag carrier killed, no bonus\n"
constexpr game::StrImm enemy_flag_has_been_returned_to {62715}; // "Enemy flag has been returned to base!\n"
constexpr game::StrImm flag_fell_out_of_level_at {62777}; // "Flag fell out of level at "
constexpr game::StrImm flag_has_been_returned_to_base {62712}; // "......... flag has been returned to base!\n"
constexpr game::StrImm flag_has_been_returned_to_base_2 {62713}; // "............ flag has been returned to base!\n"
constexpr game::StrImm flag_in_invalid_state_nl {62748}; // "Flag in invalid state\n"
constexpr game::StrImm flag_nl {62703}; // " flag\n"
constexpr game::StrImm flag_was_captured_nl {62729}; // "............ flag was captured!\n"
constexpr game::StrImm flag_was_captured_nl_2 {62730}; // "......... flag was captured!\n"
constexpr game::StrImm flagbase_fell_out_of_level_at {62778}; // "Flagbase fell out of level at "
constexpr game::StrImm gets_an_assist_for_fragging_the {62735}; // " gets an assist for fragging the flag carrier!\n"
constexpr game::StrImm gets_an_assist_for_returning_the {62733}; // " gets an assist for returning the ......... flag!\n"
constexpr game::StrImm gets_an_assist_for_returning_the_2 {62734}; // " gets an assist for returning the ............ flag!\n"
constexpr game::StrImm has_bad_color_sense_nl {62709}; // " has bad color sense\n"
constexpr game::StrImm item_flag {62701}; // "item_flag"
constexpr game::StrImm item_flag_team1 {62699}; // "item_flag_team1"
constexpr game::StrImm item_flag_team2 {62700}; // "item_flag_team2"
constexpr game::StrImm item_flagbase {62784}; // "item_flagbase"
constexpr game::StrImm item_flagbase_team1 {62780}; // "item_flagbase_team1"
constexpr game::StrImm item_flagbase_team2 {62782}; // "item_flagbase_team2"
constexpr game::StrImm items_itembk2_wav {53877}; // "items/itembk2.wav"
constexpr game::StrImm misc_flagcap_wav {62728}; // "misc/flagcap.wav"
constexpr game::StrImm misc_flagret_wav {62781}; // "misc/flagret.wav"
constexpr game::StrImm misc_flagtk_wav {62779}; // "misc/flagtk.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_nl {62724}; // "......... ......... ......... ............\n\n.............."
constexpr game::StrImm nl_nl_2 {62738}; // "......... ......... ......... ............... .............."
constexpr game::StrImm nl_nl_3 {62739}; // "......... ......... ......... ............... .............."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm points_nl {62786}; // " points!\n"
constexpr game::StrImm progs_ctfbase_mdl {53459}; // "progs/ctfbase.mdl"
constexpr game::StrImm progs_ctfmodel_mdl {53460}; // "progs/ctfmodel.mdl"
constexpr game::StrImm progs_flag_mdl {62783}; // "progs/flag.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm s_flag_carrier_against_an_agressive {62697}; // "'s flag carrier against an agressive enemy\n"
constexpr game::StrImm s_flag_carrier_nl {62698}; // "'s flag carrier\n"
constexpr game::StrImm some_flag_has_been_returned_to {62714}; // "Some flag has been returned to base!\n"
constexpr game::StrImm sound_misc_flagcap_wav {53461}; // "sound/misc/flagcap.wav"
constexpr game::StrImm sound_misc_flagret_wav {53462}; // "sound/misc/flagret.wav"
constexpr game::StrImm sound_misc_flagtk_wav {53463}; // "sound/misc/flagtk.wav"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm team_has_the_flag_nl {62743}; // "............ team has the ......... flag!\n"
constexpr game::StrImm team_has_the_flag_nl_2 {62744}; // "......... team has the ............ flag!\n"
constexpr game::StrImm team_has_the_flag_nl_3 {62745}; // "............ team has the ............ flag!\n"
constexpr game::StrImm team_is_leading_by {62785}; // " team is leading by "
constexpr game::StrImm team_nl {62705}; // " team.\n"
constexpr game::StrImm teams_are_tied_with {62788}; // " teams are tied with "
constexpr game::StrImm the_enemy_flag_was_captured_nl {62747}; // "The enemy flag was captured!\n"
constexpr game::StrImm the_flag_has_been_returned_nl {62711}; // "The flag has been returned!\n"
constexpr game::StrImm the_flag_has_been_taken_nl {62725}; // "The flag has been taken!\n"
constexpr game::StrImm the_flag_nl {62717}; // " ............ the flag!\n"
constexpr game::StrImm the_flag_nl_2 {62718}; // " ............ the ......... flag!\n"
constexpr game::StrImm the_flag_nl_3 {62719}; // " ............ the ............ flag!\n"
constexpr game::StrImm the_flag_nl_4 {62723}; // " ......... the flag!\n"
constexpr game::StrImm the_flag_nl_5 {62726}; // " ........................ the ............ flag!\n"
constexpr game::StrImm the_flag_nl_6 {62727}; // " ........................ the ......... flag!\n"
constexpr game::StrImm the_flag_nl_7 {62736}; // " ......... the ......... flag!\n"
constexpr game::StrImm the_flag_nl_8 {62737}; // " ......... the ............ flag!\n"
constexpr game::StrImm the_flag_nl_9 {62746}; // " ........................ the flag!\n"
constexpr game::StrImm unknown {62692}; // "UNKNOWN"
constexpr game::StrImm you_cannot_change_teams_nl {62710}; // "You cannot change teams.\n"
constexpr game::StrImm you_have_been_assigned_to {62704}; // "You have been assigned to "
constexpr game::StrImm you_were_told_you_can_t {62707}; // "You were told you can't change teams.\nGo play color game..."
constexpr game::StrImm your_flag_has_been_returned_to {62716}; // "Your flag has been returned to base!\n"
constexpr game::StrImm your_flag_has_been_taken_nl {62740}; // "Your flag has been taken!\n"
constexpr game::StrImm your_flag_was_captured_nl {62731}; // "Your flag was captured!\n"
constexpr game::StrImm your_team_captured_the_flag_nl {62732}; // "Your team captured the flag!\n"
constexpr game::StrImm your_team_has_the_flag_nl {62741}; // "Your team has the ......... flag!\n"
constexpr game::StrImm your_team_has_the_flag_nl_2 {62742}; // "Your team has the ............ flag!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// rogue_teamplay.qc:109
Str GetCTFTeam (float Team)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GetCTFTeam);
	// if(Team == TEAM1) return ".........";
	if (Team == qk::TEAM1)
	{
		return qstr::dot_dot_dot_dot_dot_dot;
	}
	// else if(Team == TEAM2) return "............";
	if (Team == qk::TEAM2)
	{
		return qstr::dot_dot_dot_dot_dot_dot_2;
	}
	// else if(Team == TEAM3) return "............";
	if (Team == qk::TEAM3)
	{
		return qstr::dot_dot_dot_dot_dot_dot_2;
	}
	return qstr::unknown;
}

// rogue_teamplay.qc:126
float TeamArmorDam (Ent targ, Ent, Ent attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamArmorDam);
	if (G->teamplay <= 0.0f)
	{
		// PGM bug? fix
		return 1.0f;
	}
	if (((G->teamplay == qk::TEAM_CTF) || (G->teamplay == qk::TEAM_CTF_ONEFLAG) || (G->teamplay == qk::TEAM_CTF_ALT)) &&
	    (E (attacker)->steam == E (targ)->steam) && (attacker != targ) &&
	    !(float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)qk::GAMECFG_TEAM_ARMOR_DMG))
	{
		return 0.0f;
	}
	return 1.0f;
}

// rogue_teamplay.qc:152
float TeamHealthDam (Ent targ, Ent, Ent attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamHealthDam);
	if (G->teamplay <= 0.0f)
	{
		return 1.0f;
	}
	if (G->teamplay == qk::TEAM_NORMAL_NODAMAGE && E (attacker)->steam == E (targ)->steam)
	{
		return 0.0f;
	}
	if (((G->teamplay == qk::TEAM_CTF) || (G->teamplay == qk::TEAM_CTF_ONEFLAG) || (G->teamplay == qk::TEAM_CTF_ALT)) &&
	    (E (attacker)->steam == E (targ)->steam) && (attacker != targ) &&
	    !(float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)qk::GAMECFG_TEAM_HEALTH_DMG))
	{
		return 0.0f;
	}
	return 1.0f;
}

// rogue_teamplay.qc:173
void TeamResetCarrier (Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamResetCarrier);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0 = G->teamplay >= qk::TEAM_CTF;
	if (QI (t0))
	{
		// (who.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2))) {
		t1 = (float)((int)E (who)->ctf_flags & (int)3.0f);
	}
	if (t0 && t1)
	{
		int head = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && (head != G->world.ofs ()))
		{
			t0 = G->teamplay == qk::TEAM_CTF_ONEFLAG;
			if (!QI (t0))
			{
				t1 = (float)((int)E (who)->ctf_flags & (int)qk::CTF_FLAG_TEAM1) && (E (head)->steam == qk::TEAM1);
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = (float)((int)E (who)->ctf_flags & (int)qk::CTF_FLAG_TEAM2) && (E (head)->steam == qk::TEAM2);
			}
			if (t0 || t1)
			{
				Ent (head).set (&qfields::ctf_lasthurtcarrier, -10.0f);
			}
			head = bi::find (Ent (head), fld::classname, qstr::player).ofs ();
		}
	}
}

// rogue_teamplay.qc:196
void TeamAssists (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamAssists);
	int s;
	// if((targ.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2)) &&
	float t0 = (float)((int)E (targ)->ctf_flags & (int)3.0f);
	float t1 = (t0 != 0.0f) && (E (targ)->steam != E (attacker)->steam);
	if (t0 && t1)
	{
		attacker.set (&qfields::ctf_lastfraggedcarrier, G->time);
		if ((E (targ)->ctf_flagsince + qk::CTF_CARRIER_FLAG_SINCE_TIMEOUT) > G->time)
		{
			qc::sprint (attacker, qstr::enemy_flag_carrier_killed_no_bonus);
		}
		else
		{
			t1 = QF (QCPP_ADDRESS (attacker, fld::frags, 391076));
			QCPP_STOREP (QI (t1), QI (E (attacker)->frags + qk::CTF_FRAG_CARRIER_BONUS));
			qc::sprint (attacker, qstr::enemy_flag_carrier_killed);
			s = bi::ftos (qk::CTF_FRAG_CARRIER_BONUS).id ();
			qc::sprint (attacker, Str (s));
			qc::sprint (attacker, qstr::bonus_frags_nl);
		}
	}
	float flag_radius = 0.0f;
	float flag_carrier_radius = 0.0f;
	s = qc::GetCTFTeam (E (attacker)->steam).id ();
	t0 = (E (targ)->ctf_lasthurtcarrier + qk::CTF_CARRIER_DANGER_PROTECT_TIMEOUT) > G->time;
	if (QI (t0))
	{
		// !(attacker.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2))) {
		t1 = !(float)((int)E (attacker)->ctf_flags & (int)3.0f);
	}
	if (t0 && t1)
	{
		t1 = QF (QCPP_ADDRESS (attacker, fld::frags, 391106));
		QCPP_STOREP (QI (t1), QI (E (attacker)->frags + qk::CTF_CARRIER_DANGER_PROTECT_BONUS));
		flag_carrier_radius = 1.0f;
		bi::bprint (E (attacker)->netname);
		bi::bprint (qstr::defends);
		bi::bprint (Str (s));
		bi::bprint (qstr::s_flag_carrier_against_an_agressive);
	}
	RadiusList inRange (E (attacker)->origin, qk::CTF_ATTACKER_PROTECT_RADIUS);
	int head = inRange.next ();
	while (frame.turn () && head)
	{
		if (QCPP_SEQ (E (head)->classname, qstr::player))
		{
			// (head.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2)) &&
			// self defense
			t0 = (E (head)->steam == E (attacker)->steam) && (float)((int)E (head)->ctf_flags & (int)3.0f) &&
			     (head != attacker.ofs ());
			t1 = !flag_carrier_radius;
			if (t0 && t1)
			{
				t1 = QF (QCPP_ADDRESS (attacker, fld::frags, 391139));
				QCPP_STOREP (QI (t1), QI (E (attacker)->frags + qk::CTF_CARRIER_PROTECT_BONUS));
				flag_carrier_radius = 1.0f;
				bi::bprint (E (attacker)->netname);
				bi::bprint (qstr::defends);
				bi::bprint (Str (s));
				bi::bprint (qstr::s_flag_carrier_nl);
			}
		}
		t0 = E (attacker)->steam == qk::TEAM1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (head)->classname, qstr::item_flag_team1);
		}
		t0 = t0 && t1;
		if (!QI (t0))
		{
			t1 = (E (attacker)->steam == qk::TEAM2) && QCPP_SEQ (E (head)->classname, qstr::item_flag_team2);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			// one flag mode
			t1 = QCPP_SEQ (E (head)->classname, qstr::item_flag);
		}
		if (t0 || t1)
		{
			t1 = QF (QCPP_ADDRESS (attacker, fld::frags, 391171));
			QCPP_STOREP (QI (t1), QI (E (attacker)->frags + qk::CTF_FLAG_DEFENSE_BONUS));
			flag_radius = 1.0f;
			bi::bprint (E (attacker)->netname);
			bi::bprint (qstr::defends_the);
			if (G->teamplay != qk::TEAM_CTF_ONEFLAG)
			{
				bi::bprint (qstr::space);
				bi::bprint (Str (s));
			}
			bi::bprint (qstr::flag_nl);
		}
		head = inRange.next ();
	}
	RadiusList inRange2 (E (targ)->origin, qk::CTF_TARGET_PROTECT_RADIUS);
	head = inRange2.next ();
	while (frame.turn () && head)
	{
		if (QCPP_SEQ (E (head)->classname, qstr::player))
		{
			// (head.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2)) &&
			// prevents redundant points awarded
			if ((E (head)->steam == E (attacker)->steam) && (float)((int)E (head)->ctf_flags & (int)3.0f) &&
			    (head != attacker.ofs ()) && !flag_carrier_radius)
			{
				QSETF (attacker, fld::frags, 391210, E (attacker)->frags + qk::CTF_CARRIER_PROTECT_BONUS);
				flag_carrier_radius = 1.0f;
				bi::bprint (E (attacker)->netname);
				bi::bprint (qstr::defends);
				bi::bprint (Str (s));
				bi::bprint (qstr::s_flag_carrier_nl);
			}
			// if(((attacker.steam == TEAM1 && head.classname == "item_flag_team1") ||
		}
		// one flag mode
		// prevents redundant points awarded
		if ((((E (attacker)->steam == qk::TEAM1) && QCPP_SEQ (E (head)->classname, qstr::item_flag_team1)) ||
		     ((E (attacker)->steam == qk::TEAM2) && QCPP_SEQ (E (head)->classname, qstr::item_flag_team2)) ||
		     QCPP_SEQ (E (head)->classname, qstr::item_flag)) &&
		    !flag_radius)
		{
			QSETF (attacker, fld::frags, 391244, E (attacker)->frags + qk::CTF_FLAG_DEFENSE_BONUS);
			flag_radius = 1.0f;
			bi::bprint (E (attacker)->netname);
			bi::bprint (qstr::defends_the);
			if (G->teamplay != qk::TEAM_CTF_ONEFLAG)
			{
				bi::bprint (qstr::space);
				bi::bprint (Str (s));
			}
			bi::bprint (qstr::flag_nl);
		}
		head = inRange2.next ();
	}
}

// rogue_teamplay.qc:340
float TeamColorIsLegal (float color)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamColorIsLegal);
	if (G->teamplay < qk::TEAM_CTF)
	{
		if (color > 0.0f)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if ((G->teamplay == qk::TEAM_CTF) || (G->teamplay == qk::TEAM_CTF_ONEFLAG))
	{
		if ((color == qk::TEAM1) || (color == qk::TEAM2))
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if (G->teamplay == qk::TEAM_CTF_ALT)
	{
		if ((color == qk::TEAM1) || (color == qk::TEAM2) || (color == qk::TEAM3))
		{
			return 1.0f;
		}
		return 0.0f;
	}
	return 1.0f;
}

// rogue_teamplay.qc:370
void TeamSetSkin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamSetSkin);
	self.set (&qfields::skin, 0.0f);
	if (G->deathmatch != 0.0f)
	{
		if (G->teamplay >= qk::TEAM_CTF)
		{
			self.set (&qfields::skin, 1.0f);
		}
	}
}

// rogue_teamplay.qc:410
void TeamCheckTeam (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamCheckTeam);
	if ((self->steam >= 0.0f) || (G->teamplay < qk::TEAM_CTF))
	{
		if (qc::TeamColorIsLegal (self->team) != 0.0f)
		{
			self.set (&qfields::steam, self->team);
			qc::TeamSetSkin (self);
			return;
		}
	}
	float team1count = 0.0f;
	float team2count = 0.0f;
	float team3count = 0.0f;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if (p != self.ofs ())
		{
			if (E (p)->steam == qk::TEAM1)
			{
				team1count = team1count + 1.0f;
			}
			else if (E (p)->steam == qk::TEAM2)
			{
				team2count = team2count + 1.0f;
			}
			else if (E (p)->steam == qk::TEAM3)
			{
				team3count = team3count + 1.0f;
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	float newcolor = qk::TEAM1;
	float t = team1count;
	if (team2count < t || (team2count == t && qbi::random () < 0.5f))
	{
		newcolor = qk::TEAM2;
		t = team2count;
	}
	// grey team only gets half as many players
	team3count = team3count * 2.0f;
	if ((G->teamplay == qk::TEAM_CTF_ALT) && (team3count < t))
	{
		newcolor = qk::TEAM3;
		t = team3count;
	}
	self.set (&qfields::ctf_flags, (float)((int)self->ctf_flags | (int)qk::CTF_FLAG_STUFF_COLOR));
	int n = qc::GetCTFTeam (newcolor).id ();
	qc::sprint (self, qstr::you_have_been_assigned_to);
	qc::sprint (self, Str (n));
	qc::sprint (self, qstr::team_nl);
	// Remember what team we're on
	self.set (&qfields::steam, newcolor);
	self.set (&qfields::team, newcolor);
	qc::TeamSetSkin (self);
}

// rogue_teamplay.qc:479
void TeamCheckLock ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamCheckLock);
	float n, t0, t1;
	int s;
	t1 = G->teamplay < qk::TEAM_CTF;
	if ((!G->deathmatch) || t1)
	{
		game::self ().set (&qfields::steam, E (G->self)->team);
		return;
	}
	if ((float)((int)E (G->self)->ctf_flags & (int)qk::CTF_FLAG_STUFF_COLOR) != 0.0f)
	{
		game::self ().set (&qfields::ctf_flags, E (G->self)->ctf_flags - qk::CTF_FLAG_STUFF_COLOR);
		qc::stuffcmd (G->self, qstr::color);
		n = E (G->self)->steam - 1.0f;
		s = bi::ftos (n).id ();
		qc::stuffcmd (G->self, Str (s));
		qc::stuffcmd (G->self, qstr::nl);
		qc::TeamSetSkin (game::self ());
		return;
	}
	t0 = !qc::TeamColorIsLegal (E (G->self)->team);
	if (QI (t0))
	{
		t1 = E (G->self)->team == E (G->self)->steam;
	}
	if (t0 && t1)
	{
		// full reset
		game::self ().set (&qfields::steam, -1.0f);
	}
	if (E (G->self)->team != E (G->self)->steam)
	{
		if (E (G->self)->steam >= 0.0f)
		{
			t0 = qc::TeamColorIsLegal (E (G->self)->steam) != 0.0f;
			if (QI (t0))
			{
				if (QI ((float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)qk::GAMECFG_ALLOW_CHG)))
					goto s391494;
				if (E (G->self)->suicide_count > 3.0f)
				{
					qc::sprint (G->self, qstr::you_were_told_you_can_t);
					qc::stuffcmd (G->self, qstr::disconnect_nl);
					game::bprint (E (G->self)->netname, qstr::has_bad_color_sense_nl);
				}
				if (E (G->self)->ctf_killed != 1.0f)
				{
					game::self ().set (&qfields::ctf_killed, 2.0f);
				}
				// Kill the player
				qc::T_Damage (G->self, G->self, G->self, 1000.0f);
				game::self ().set (&qfields::suicide_count, E (G->self)->suicide_count + 1.0f);
				qc::sprint (G->self, qstr::you_cannot_change_teams_nl);
				qc::stuffcmd (G->self, qstr::color);
				n = E (G->self)->steam - 1.0f;
				s = bi::ftos (n).id ();
				qc::stuffcmd (G->self, Str (s));
				qc::stuffcmd (G->self, qstr::nl);
				game::self ().set (&qfields::team, E (G->self)->steam);
				return;
			}
			game::self ().set (&qfields::steam, -50.0f);
		}
	s391494:
		if (E (G->self)->steam > 0.0f)
		{
			if (E (G->self)->ctf_killed != 1.0f)
			{
				game::self ().set (&qfields::ctf_killed, 2.0f);
			}
			// Kill the player
			qc::T_Damage (G->self, G->self, G->self, 1000.0f);
		}
		// Zero out frags
		game::self ().set (&qfields::frags, 0.0f);
		// re-assignment
		qc::TeamCheckTeam (game::self ());
	}
}

// rogue_teamplay.qc:746
void Team_weapon_touch ()
{
	const FnFrame frame (fnum::Team_weapon_touch);
}

// rogue_teamplay.qc:904
void RegenFlag (Ent flg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RegenFlag);
	flg.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	flg.set (&qfields::solid, qk::SOLID_TRIGGER);
	// play respawn sound
	qc::sound (flg, qk::CHAN_VOICE, qstr::items_itembk2_wav, 1.0f, qk::ATTN_NORM);
	bi::setorigin (flg, E (flg)->oldorigin);
	flg.set (&qfields::angles, E (flg)->mangle);
	// it's at home base
	flg.set (&qfields::cnt, qk::FLAG_AT_BASE);
	flg.set (&qfields::owner, G->world);
}

// rogue_teamplay.qc:915
void TeamReturnFlag (Ent flg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamReturnFlag);
	qc::RegenFlag (flg);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (p != G->world.ofs ()))
	{
		// one flag mode?
		if (G->teamplay == qk::TEAM_CTF_ONEFLAG)
		{
			qc::centerprint (Ent (p), qstr::the_flag_has_been_returned_nl);
		}
		else if (G->teamplay == qk::TEAM_CTF_ALT)
		{
			if (E (flg)->team == qk::TEAM1)
			{
				// centerprint(p, "......... flag has been returned to base!\n");
				qc::centerprint (Ent (p), qstr::flag_has_been_returned_to_base);
			}
			else if (E (flg)->team == qk::TEAM2)
			{
				// centerprint(p, "............ flag has been returned to base!\n");
				qc::centerprint (Ent (p), qstr::flag_has_been_returned_to_base_2);
			}
			else
			{
				qc::centerprint (Ent (p), qstr::some_flag_has_been_returned_to);
			}
		}
		else if (E (p)->steam != E (flg)->team)
		{
			qc::centerprint (Ent (p), qstr::enemy_flag_has_been_returned_to);
		}
		else if (E (p)->steam == E (flg)->team)
		{
			qc::centerprint (Ent (p), qstr::your_flag_has_been_returned_to);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// rogue_teamplay.qc:944
void TeamRegenFlags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamRegenFlags);
	int f;
	if (G->teamplay == qk::TEAM_CTF_ONEFLAG)
	{
		f = bi::find (G->world, fld::classname, qstr::item_flag).ofs ();
		if (f != G->world.ofs ())
		{
			qc::RegenFlag (Ent (f));
		}
		return;
	}
	f = bi::find (G->world, fld::classname, qstr::item_flag_team1).ofs ();
	if (f != G->world.ofs ())
	{
		qc::RegenFlag (Ent (f));
	}
	f = bi::find (G->world, fld::classname, qstr::item_flag_team2).ofs ();
	if (f != G->world.ofs ())
	{
		qc::RegenFlag (Ent (f));
	}
}

// rogue_teamplay.qc:963
void TeamDropFlag (Ent flg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamDropFlag);
	int p = E (flg)->owner.ofs ();
	bi::bprint (E (p)->netname);
	if (G->teamplay == qk::TEAM_CTF_ONEFLAG)
	{
		// bprint(" ............ the flag!\n");
		bi::bprint (qstr::the_flag_nl);
	}
	else if (E (flg)->team == qk::TEAM1)
	{
		// bprint(" ............ the ......... flag!\n"); // red
		bi::bprint (qstr::the_flag_nl_2);
		// bprint(" ............ the ............ flag!\n"); // blue
	}
	else
	{
		bi::bprint (qstr::the_flag_nl_3);
	}
	bi::setorigin (flg, E (p)->origin - glm::vec3 (0.0f, 0.0f, 24.0f));
	flg.set (&qfields::cnt, qk::FLAG_DROPPED);
	QSETF (flg, fld::velocity_z, 391694, 300.0f);
	QSETF (flg, fld::velocity, 391696, 0.0f);
	QSETF (flg, fld::velocity_y, 391698, 0.0f);
	flg.set (&qfields::flags, qk::FL_ITEM);
	flg.set (&qfields::solid, qk::SOLID_TRIGGER);
	flg.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	bi::setsize (flg, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 74.0f));
	flg.set (&qfields::super_time, G->time + qk::CTF_FLAG_RETURN_TIME);
}

// rogue_teamplay.qc:992
void TeamDropFlagOfPlayer (Ent player)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamDropFlagOfPlayer);
	int kn;
	if (G->teamplay == qk::TEAM_CTF_ONEFLAG && (float)((int)E (player)->ctf_flags & (int)qk::CTF_FLAG_FLAG))
	{
		kn = qstr::item_flag.id ();
	}
	else if ((float)((int)E (player)->ctf_flags & (int)qk::CTF_FLAG_TEAM1) != 0.0f)
	{
		kn = qstr::item_flag_team1.id ();
	}
	else if ((float)((int)E (player)->ctf_flags & (int)qk::CTF_FLAG_TEAM2) != 0.0f)
	{
		kn = qstr::item_flag_team2.id ();
		// doesn't have a flg
	}
	else
	{
		return;
	}
	// (player.ctf_flags & (CTF_FLAG_FLAG | CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
	player.set (&qfields::ctf_flags, E (player)->ctf_flags - (float)((int)E (player)->ctf_flags & (int)3.0f));
	int e = bi::find (G->world, fld::classname, Str (kn)).ofs ();
	if (e != G->world.ofs ())
	{
		qc::TeamDropFlag (Ent (e));
	}
}

// rogue_teamplay.qc:1017
void TeamFlagTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamFlagTouch);
	int p;
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	if (E (G->other)->team != E (G->other)->steam)
	{
		// something is fishy, somebody is playing with colors
		return;
	}
	if (E (G->self)->cnt == qk::FLAG_CARRIED)
	{
		// huh?
		return;
	}
	if (G->teamplay == qk::TEAM_CTF_ONEFLAG)
	{
		// bprint(" ......... the flag!\n");
		game::bprint (E (G->other)->netname, qstr::the_flag_nl_4);
		// centerprint(other, "......... ......... ......... ............\n\n............ ...... ...... ............... ............\n");
		qc::centerprint (G->other, qstr::nl_nl);
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
		G->other.set (&qfields::ctf_flags, (float)((int)E (G->other)->ctf_flags | (int)qk::CTF_FLAG_FLAG));
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)E (G->self)->items));
		G->other.set (&qfields::ctf_flagsince, G->time);
		game::self ().set (&qfields::cnt, qk::FLAG_CARRIED);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::owner, G->other);
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && (p != G->world.ofs ()))
		{
			if (p != G->other.ofs ())
			{
				qc::centerprint (Ent (p), qstr::the_flag_has_been_taken_nl);
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		return;
	}
	if ((G->teamplay != qk::TEAM_CTF) && (G->teamplay != qk::TEAM_CTF_ALT))
	{
		// odd, but ignore it
		return;
	}
	if (E (G->self)->team == E (G->other)->steam)
	{
		if (E (G->self)->cnt == qk::FLAG_AT_BASE)
		{
			if (((E (G->self)->team == qk::TEAM1) && (float)((int)E (G->other)->ctf_flags & (int)qk::CTF_FLAG_TEAM2)) ||
			    (E (G->self)->team == qk::TEAM2 && (float)((int)E (G->other)->ctf_flags & (int)qk::CTF_FLAG_TEAM1)))
			{
				bi::bprint (E (G->other)->netname);
				if (E (G->other)->team == qk::TEAM1)
				{
					// bprint(" ........................ the ............ flag!\n"); // blue
					bi::bprint (qstr::the_flag_nl_5);
					// bprint(" ........................ the ......... flag!\n"); // red
				}
				else
				{
					bi::bprint (qstr::the_flag_nl_6);
					// other.items = other.items - (other.items & (IT_KEY1 | IT_KEY2));
				}
				G->other.set (&qfields::items, E (G->other)->items - (float)((int)E (G->other)->items & (int)393216.0f));
				qc::sound (G->other, qk::CHAN_VOICE, qstr::misc_flagcap_wav, 1.0f, qk::ATTN_NONE);
				G->other.set (&qfields::frags, E (G->other)->frags + qk::CTF_CAPTURE_BONUS);
				p = bi::find (G->world, fld::classname, qstr::player).ofs ();
				while (frame.turn () && (p != G->world.ofs ()))
				{
					G->self = Ent (p);
					if ((E (G->self)->team == E (G->other)->team) && (G->self != G->other))
					{
						game::self ().set (&qfields::frags, E (G->self)->frags + qk::CTF_TEAM_BONUS);
					}
					if (E (G->self)->team != E (G->other)->team)
					{
						if (E (G->self)->team == qk::TEAM3)
						{
							if (E (G->other)->team == qk::TEAM1)
							{
								// centerprint(self, "............ flag was captured!\n");
								qc::centerprint (G->self, qstr::flag_was_captured_nl);
								// centerprint(self, "......... flag was captured!\n");
							}
							else
							{
								qc::centerprint (G->self, qstr::flag_was_captured_nl_2);
							}
						}
						else
						{
							qc::centerprint (G->self, qstr::your_flag_was_captured_nl);
						}
						game::self ().set (&qfields::ctf_lasthurtcarrier, -5.0f);
					}
					else if (E (G->self)->team == E (G->other)->team)
					{
						qc::centerprint (G->self, qstr::your_team_captured_the_flag_nl);
						if ((E (G->self)->ctf_lastreturnedflag + qk::CTF_RETURN_FLAG_ASSIST_TIMEOUT) > G->time)
						{
							bi::bprint (E (G->self)->netname);
							if (E (G->self)->team == qk::TEAM1)
							{
								// bprint(" gets an assist for returning the ......... flag!\n");
								bi::bprint (qstr::gets_an_assist_for_returning_the);
								// bprint(" gets an assist for returning the ............ flag!\n");
							}
							else
							{
								bi::bprint (qstr::gets_an_assist_for_returning_the_2);
							}
							game::self ().set (&qfields::frags, E (G->self)->frags + qk::CTF_RETURN_FLAG_ASSIST_BONUS);
						}
						if ((E (G->self)->ctf_lastfraggedcarrier + qk::CTF_FRAG_CARRIER_ASSIST_TIMEOUT) > G->time)
						{
							game::bprint (E (G->self)->netname, qstr::gets_an_assist_for_fragging_the);
							game::self ().set (&qfields::frags, E (G->self)->frags + qk::CTF_FRAG_CARRIER_ASSIST_BONUS);
						}
					}
					// (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
					game::self ().set (&qfields::ctf_flags,
					                   E (G->self)->ctf_flags - (float)((int)E (G->self)->ctf_flags & (int)3.0f));
					p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
				}
				qc::TeamRegenFlags ();
				return;
			}
			// its at home base already
			return;
		}
		bi::bprint (E (G->other)->netname);
		if (E (G->other)->team == qk::TEAM1)
		{
			// bprint(" ........................ the ......... flag!\n"); // red
			bi::bprint (qstr::the_flag_nl_6);
			// bprint(" ........................ the ............ flag!\n"); // blue
		}
		else
		{
			bi::bprint (qstr::the_flag_nl_5);
		}
		G->other.set (&qfields::frags, E (G->other)->frags + qk::CTF_RECOVERY_BONUS);
		G->other.set (&qfields::ctf_lastreturnedflag, G->time);
		qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
		qc::TeamReturnFlag (G->self);
		return;
	}
	// if(other.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2))
	if ((float)((int)E (G->other)->ctf_flags & (int)3.0f) != 0.0f)
	{
		return;
	}
	bi::bprint (E (G->other)->netname);
	if (E (G->self)->team == qk::TEAM1)
	{
		// bprint(" ......... the ......... flag!\n"); // red
		bi::bprint (qstr::the_flag_nl_7);
		// bprint(" ......... the ............ flag!\n"); // blue
	}
	else
	{
		bi::bprint (qstr::the_flag_nl_8);
		// other.frags = other.frags + CTF_FLAG_BONUS;
	}
	G->other.set (&qfields::frags, E (G->other)->frags);
	if (E (G->other)->team == qk::TEAM3)
	{
		// centerprint(other, "......... ......... ......... ............... ............\n\n.................. ...... ...... ......... ............... ............\n");
		qc::centerprint (G->other, qstr::nl_nl_2);
		// centerprint(other, "......... ......... ......... ............... ............\n\n.................. ...... ............\n");
	}
	else
	{
		qc::centerprint (G->other, qstr::nl_nl_3);
	}
	qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	if (E (G->self)->team == qk::TEAM1)
	{
		G->other.set (&qfields::ctf_flags, (float)((int)E (G->other)->ctf_flags | (int)qk::CTF_FLAG_TEAM1));
	}
	else
	{
		G->other.set (&qfields::ctf_flags, (float)((int)E (G->other)->ctf_flags | (int)qk::CTF_FLAG_TEAM2));
	}
	G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)E (G->self)->items));
	G->other.set (&qfields::ctf_flagsince, G->time);
	game::self ().set (&qfields::cnt, qk::FLAG_CARRIED);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::owner, G->other);
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (p != G->world.ofs ()))
	{
		if (p != G->other.ofs ())
		{
			if (E (p)->steam == E (G->self)->team)
			{
				qc::centerprint (Ent (p), qstr::your_flag_has_been_taken_nl);
			}
			else if (E (p)->steam == E (G->other)->team)
			{
				if (E (G->self)->team == qk::TEAM1)
				{
					// centerprint(p, "Your team has the ......... flag!\n");    // Red Flag
					qc::centerprint (Ent (p), qstr::your_team_has_the_flag_nl);
					// centerprint(p, "Your team has the ............ flag!\n");    // Blue Flag
				}
				else
				{
					qc::centerprint (Ent (p), qstr::your_team_has_the_flag_nl_2);
				}
			}
			else if (E (G->self)->team == qk::TEAM1)
			{
				if (E (G->other)->steam == qk::TEAM2)
				{
					// centerprint(p, "............ team has the ......... flag!\n"); // Blue has red
					qc::centerprint (Ent (p), qstr::team_has_the_flag_nl);
					// must be team3
					// centerprint(p, "............ team has the ......... flag!\n"); // grey has red
				}
				else
				{
					qc::centerprint (Ent (p), qstr::team_has_the_flag_nl);
				}
			}
			else if (E (G->other)->steam == qk::TEAM1)
			{
				// centerprint(p, "......... team has the ............ flag!\n"); // red has blue
				qc::centerprint (Ent (p), qstr::team_has_the_flag_nl_2);
				// must be team3
				// centerprint(p, "............ team has the ............ flag!\n");// grey has blue
			}
			else
			{
				qc::centerprint (Ent (p), qstr::team_has_the_flag_nl_3);
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// rogue_teamplay.qc:1222
void TeamFlagBaseTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamFlagBaseTouch);
	int p, f;
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	if (E (G->other)->team != E (G->other)->steam)
	{
		// something is fishy, somebody is playing with colors
		return;
	}
	if (G->teamplay == qk::TEAM_CTF_ONEFLAG)
	{
		if ((((E (G->self)->team == qk::TEAM1) && (E (G->other)->steam == qk::TEAM2)) ||
		     ((E (G->self)->team == qk::TEAM2) && (E (G->other)->steam == qk::TEAM1))) &&
		    (float)((int)E (G->other)->ctf_flags & (int)qk::CTF_FLAG_FLAG))
		{
			bi::bprint (E (G->other)->netname);
			// bprint(" ........................ the flag!\n"); // blue
			bi::bprint (qstr::the_flag_nl_9);
			// other.items = other.items - (other.items & (IT_KEY1 | IT_KEY2));
			G->other.set (&qfields::items, E (G->other)->items - (float)((int)E (G->other)->items & (int)393216.0f));
			qc::sound (G->other, qk::CHAN_VOICE, qstr::misc_flagcap_wav, 1.0f, qk::ATTN_NONE);
			G->other.set (&qfields::frags, E (G->other)->frags + qk::CTF_CAPTURE_BONUS);
			p = bi::find (G->world, fld::classname, qstr::player).ofs ();
			while (frame.turn () && (p != G->world.ofs ()))
			{
				G->self = Ent (p);
				if ((E (G->self)->team == E (G->other)->team) && (G->self != G->other))
				{
					game::self ().set (&qfields::frags, E (G->self)->frags + qk::CTF_TEAM_BONUS);
				}
				if (E (G->self)->team != E (G->other)->team)
				{
					game::self ().set (&qfields::ctf_lasthurtcarrier, -5.0f);
				}
				else if (E (G->self)->team == E (G->other)->team)
				{
					if ((E (G->self)->ctf_lastfraggedcarrier + qk::CTF_FRAG_CARRIER_ASSIST_TIMEOUT) > G->time)
					{
						bi::bprint (E (G->self)->netname);
						bi::bprint (qstr::gets_an_assist_for_fragging_the);
						game::self ().set (&qfields::frags, E (G->self)->frags + qk::CTF_FRAG_CARRIER_ASSIST_BONUS);
					}
				}
				game::self ().set (&qfields::ctf_flags,
				                   E (G->self)->ctf_flags - (float)((int)E (G->self)->ctf_flags & (int)qk::CTF_FLAG_FLAG));
				p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
			}
			qc::TeamRegenFlags ();
			return;
		}
	}
	if ((G->teamplay != qk::TEAM_CTF_ALT) || (E (G->other)->steam != qk::TEAM3))
	{
		return;
	}
	int t0 = QI ((float)((int)E (G->other)->ctf_flags & (int)qk::CTF_FLAG_TEAM1));
	float t1 = (QF (t0) != 0.0f) && (E (G->self)->team == qk::TEAM2);
	if ((QF (t0) && t1) ||
	    ((float)((int)E (G->other)->ctf_flags & (int)qk::CTF_FLAG_TEAM2) && (E (G->self)->team == qk::TEAM1)))
	{
		bi::bprint (E (G->other)->netname);
		if (E (G->self)->team == qk::TEAM1)
		{
			// bprint(" ........................ the ............ flag!\n"); // blue
			bi::bprint (qstr::the_flag_nl_5);
			// bprint(" ........................ the ......... flag!\n"); // red
		}
		else
		{
			bi::bprint (qstr::the_flag_nl_6);
			// other.items = other.items - (other.items & (IT_KEY1 | IT_KEY2));
		}
		G->other.set (&qfields::items, E (G->other)->items - (float)((int)E (G->other)->items & (int)393216.0f));
		qc::sound (G->other, qk::CHAN_VOICE, qstr::misc_flagcap_wav, 1.0f, qk::ATTN_NONE);
		G->other.set (&qfields::frags, E (G->other)->frags + qk::CTF_ALT_CAPTURE_BONUS);
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && (p != G->world.ofs ()))
		{
			G->self = Ent (p);
			if ((E (G->self)->team == E (G->other)->team) && (G->self != G->other))
			{
				game::self ().set (&qfields::frags, E (G->self)->frags + qk::CTF_ALT_TEAM_BONUS);
			}
			if (E (G->self)->team != E (G->other)->team)
			{
				if ((float)((int)E (G->other)->ctf_flags & (int)qk::CTF_FLAG_TEAM1) && (E (G->self)->team == qk::TEAM1))
				{
					qc::centerprint (G->self, qstr::your_flag_was_captured_nl);
				}
				else
				{
					if ((float)((int)E (G->other)->ctf_flags & (int)qk::CTF_FLAG_TEAM2) && (E (G->self)->team == qk::TEAM2))
					{
						qc::centerprint (G->self, qstr::the_enemy_flag_was_captured_nl);
					}
				}
				game::self ().set (&qfields::ctf_lasthurtcarrier, -5.0f);
			}
			else if (E (G->self)->team == E (G->other)->team)
			{
				qc::centerprint (G->self, qstr::your_team_captured_the_flag_nl);
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		if ((float)((int)E (G->other)->ctf_flags & (int)qk::CTF_FLAG_TEAM1) != 0.0f)
		{
			f = bi::find (G->world, fld::classname, qstr::item_flag_team1).ofs ();
			if (f != G->world.ofs ())
			{
				qc::RegenFlag (Ent (f));
			}
			// must be flag2
		}
		else
		{
			f = bi::find (G->world, fld::classname, qstr::item_flag_team2).ofs ();
			if (f != G->world.ofs ())
			{
				qc::RegenFlag (Ent (f));
			}
		}
		// (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
		G->other.set (&qfields::ctf_flags, E (G->other)->ctf_flags - (float)((int)E (G->other)->ctf_flags & (int)3.0f));
		return;
	}
}

// rogue_teamplay.qc:1332
void TeamFlagThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamFlagThink);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->cnt == qk::FLAG_AT_BASE)
	{
		// just sitting around waiting to be picked up
		return;
	}
	if (self->cnt == qk::FLAG_DROPPED)
	{
		if ((G->time - self->super_time) > qk::CTF_FLAG_RETURN_TIME)
		{
			qc::TeamReturnFlag (self);
		}
		return;
	}
	if (self->cnt != qk::FLAG_CARRIED)
	{
		bi::objerror (qstr::flag_in_invalid_state_nl);
	}
	int e = self->owner.ofs ();
	if (QCPP_SNE (E (e)->classname, qstr::player) || E (e)->deadflag)
	{
		qc::TeamDropFlag (self);
		return;
	}
	if ((G->teamplay == qk::TEAM_CTF_ONEFLAG) && !(float)((int)E (e)->ctf_flags & (int)qk::CTF_FLAG_FLAG))
	{
		qc::TeamDropFlag (self);
		return;
	}
	if ((!(float)((int)E (e)->ctf_flags & (int)qk::CTF_FLAG_TEAM1) && (self->team == qk::TEAM1)) ||
	    (!(float)((int)E (e)->ctf_flags & (int)qk::CTF_FLAG_TEAM2) && (self->team == qk::TEAM2)))
	{
		qc::TeamDropFlag (self);
		return;
	}
	bi::makevectors (E (e)->angles);
	glm::vec3 v = G->v_forward;
	// reverse z component
	v.z = -1.0f * v.z;
	float f = 14.0f;
	if ((E (self->owner)->frame >= 29.0f) && (E (self->owner)->frame <= 40.0f))
	{
		// axpain
		if ((E (self->owner)->frame >= 29.0f) && (E (self->owner)->frame <= 34.0f))
		{
			switch (qcpp_case (E (self->owner)->frame))
			{
				case 29:
					f = f + 2.0f;
					break;
				case 30:
					f = f + 8.0f;
					break;
				case 31:
					f = f + 12.0f;
					break;
				case 32:
					f = f + 11.0f;
					break;
				case 33:
					f = f + 10.0f;
					break;
				case 34:
					f = f + 4.0f;
					break;
			}
			// pain
		}
		else
		{
			if ((E (self->owner)->frame >= 35.0f) && (E (self->owner)->frame <= 40.0f))
			{
				switch (qcpp_case (E (self->owner)->frame))
				{
					case 35:
						f = f + 2.0f;
						break;
					case 36:
						f = f + 10.0f;
						break;
					case 37:
						f = f + 10.0f;
						break;
					case 38:
						f = f + 8.0f;
						break;
					case 39:
						f = f + 4.0f;
						break;
					case 40:
						f = f + 2.0f;
						break;
				}
			}
		}
	}
	else
	{
		if ((E (self->owner)->frame >= 103.0f) && (E (self->owner)->frame <= 118.0f))
		{
			// nailattack
			if ((E (self->owner)->frame >= 103.0f) && (E (self->owner)->frame <= 104.0f))
			{
				f = f + 6.0f;
				// light
			}
			else
			{
				if ((E (self->owner)->frame >= 105.0f) && (E (self->owner)->frame <= 106.0f))
				{
					f = f + 6.0f;
					// rocketattack
				}
				else
				{
					if ((E (self->owner)->frame >= 107.0f) && (E (self->owner)->frame <= 112.0f))
					{
						f = f + 7.0f;
						// shotattack
					}
					else
					{
						if ((E (self->owner)->frame >= 112.0f) && (E (self->owner)->frame <= 118.0f))
						{
							f = f + 7.0f;
						}
					}
				}
			}
		}
	}
	self.set (&qfields::origin, ((E (e)->origin + glm::vec3 (0.0f, 0.0f, -16.0f)) - (f * v)) + (G->v_right * 22.0f));
	self.set (&qfields::angles, E (e)->angles + glm::vec3 (0.0f, 0.0f, -45.0f));
	bi::setorigin (self, self->origin);
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// rogue_teamplay.qc:1550
void place_flag (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::place_flag);
	// so it can be restored on respawn
	self.set (&qfields::mdl, self->model);
	// make extra wide
	self.set (&qfields::flags, qk::FL_ITEM);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (self, fld::origin_z, 392932, self->origin.z + 6.0f);
	self.set (&qfields::think, game::Fn (fnum::TeamFlagThink));
	self.set (&qfields::touch, game::Fn (fnum::TeamFlagTouch));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::cnt, qk::FLAG_AT_BASE);
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_DIMLIGHT));
	if (!QI (bi::droptofloor ()))
	{
		game::dprint (qstr::flag_fell_out_of_level_at, self->origin, qstr::nl);
		bi::remove (self);
		return;
	}
	// save for flag return
	self.set (&qfields::oldorigin, self->origin);
}

// rogue_teamplay.qc:1574
void place_flagbase (Ent flg, Str cname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::place_flagbase);
	G->teamplay = qbi::cvar_hget (G->cvarh_teamplay);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	game::self ().set (&qfields::classname, cname);
	bi::setorigin (G->self, E (flg)->origin);
	game::self ().set (&qfields::angles, E (flg)->angles);
	bi::precache_model (qstr::progs_ctfbase_mdl);
	bi::setmodel (G->self, qstr::progs_ctfbase_mdl);
	game::self ().set (&qfields::skin, E (flg)->skin);
	game::self ().set (&qfields::team, E (flg)->team);
	bi::setsize (G->self, glm::vec3 (-8.0f, -8.0f, 0.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// make extra wide
	game::self ().set (&qfields::flags, qk::FL_ITEM);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (G->self, fld::origin_z, 393005, E (G->self)->origin.z + 6.0f);
	if ((G->teamplay == qk::TEAM_CTF_ONEFLAG) || (G->teamplay == qk::TEAM_CTF_ALT))
	{
		game::self ().set (&qfields::solid, qk::SOLID_TRIGGER);
		game::self ().set (&qfields::touch, game::Fn (fnum::TeamFlagBaseTouch));
	}
	else
	{
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
	}
	if (!QI (bi::droptofloor ()))
	{
		game::dprint (qstr::flagbase_fell_out_of_level_at, E (G->self)->origin, qstr::nl);
		bi::remove (G->self);
		G->self = Ent (oself);
		return;
	}
	G->self = Ent (oself);
}

/*QUAKED item_flag_team1 (0 .5 .8) (-8 -8 -32) (8 8 24)
red team flag
Only appears in CTF teamplay

The flag waves 90 degrees off from the entity angle. If
you want the flag to point at 180, set then entity angle
to 90.
*/
// rogue_teamplay.qc:1620
void item_flag_team1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_flag_team1);
	const Ent self = game::self ();
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/ctfbase.mdl", "progs/ctfmodel.mdl", "sound/misc/flagcap.wav", "sound/misc/flagret.wav") && VR_Has4("sound/misc/flagtk.wa
	float t0 = qc::VR_Has4 (qstr::progs_ctfbase_mdl,
	                        qstr::progs_ctfmodel_mdl,
	                        qstr::sound_misc_flagcap_wav,
	                        qstr::sound_misc_flagret_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_misc_flagtk_wav, qstr::empty, qstr::empty, qstr::empty);
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue)))
	{
		return;
	}
	if (!QI (G->deathmatch))
	{
		bi::remove (G->self);
		return;
	}
	G->teamplay = qbi::cvar_hget (G->cvarh_teamplay);
	if (G->teamplay == qk::TEAM_CTF_ONEFLAG)
	{
		// flag taken
		bi::precache_sound (qstr::misc_flagtk_wav);
		// flag capture
		bi::precache_sound (qstr::misc_flagcap_wav);
		self.set (&qfields::skin, 0.0f);
		self.set (&qfields::team, qk::TEAM1);
		qc::place_flagbase (G->self, qstr::item_flagbase_team1);
		bi::remove (G->self);
		return;
	}
	if ((G->teamplay == qk::TEAM_CTF) || (G->teamplay == qk::TEAM_CTF_ALT))
	{
		self.set (&qfields::team, qk::TEAM1);
		self.set (&qfields::items, qk::IT_KEY2);
		bi::precache_model (qstr::progs_ctfmodel_mdl);
		bi::setmodel (G->self, qstr::progs_ctfmodel_mdl);
		self.set (&qfields::skin, 0.0f);
		// flag taken
		bi::precache_sound (qstr::misc_flagtk_wav);
		// flag capture
		bi::precache_sound (qstr::misc_flagcap_wav);
		// flag return
		bi::precache_sound (qstr::misc_flagret_wav);
		self.set (&qfields::noise, qstr::misc_flagtk_wav);
		self.set (&qfields::noise1, qstr::misc_flagret_wav);
		bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 74.0f));
		// items start after other solids
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		self.set (&qfields::think, game::Fn (fnum::place_flag));
		qc::place_flagbase (G->self, qstr::item_flagbase_team1);
		return;
	}
	// not teamplay or deathmatch
	bi::remove (G->self);
}

/*QUAKED item_flag_team2 (0 .5 .8) (-8 -8 -32) (8 8 24)
blue team flag
Only appears in CTF teamplay

The flag waves 90 degrees off from the entity angle. If
you want the flag to point at 180, set then entity angle
to 90.
*/
// rogue_teamplay.qc:1669
void item_flag_team2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_flag_team2);
	const Ent self = game::self ();
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/ctfbase.mdl", "progs/ctfmodel.mdl", "sound/misc/flagcap.wav", "sound/misc/flagret.wav") && VR_Has4("sound/misc/flagtk.wa
	float t0 = qc::VR_Has4 (qstr::progs_ctfbase_mdl,
	                        qstr::progs_ctfmodel_mdl,
	                        qstr::sound_misc_flagcap_wav,
	                        qstr::sound_misc_flagret_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_misc_flagtk_wav, qstr::empty, qstr::empty, qstr::empty);
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue)))
	{
		return;
	}
	if (!QI (G->deathmatch))
	{
		bi::remove (G->self);
		return;
	}
	G->teamplay = qbi::cvar_hget (G->cvarh_teamplay);
	if (G->teamplay == qk::TEAM_CTF_ONEFLAG)
	{
		// flag taken
		bi::precache_sound (qstr::misc_flagtk_wav);
		// flag capture
		bi::precache_sound (qstr::misc_flagcap_wav);
		self.set (&qfields::team, qk::TEAM2);
		self.set (&qfields::skin, 1.0f);
		qc::place_flagbase (G->self, qstr::item_flagbase_team2);
		bi::remove (G->self);
		return;
	}
	if ((G->teamplay == qk::TEAM_CTF) || (G->teamplay == qk::TEAM_CTF_ALT))
	{
		self.set (&qfields::team, qk::TEAM2);
		self.set (&qfields::items, qk::IT_KEY1);
		bi::precache_model (qstr::progs_ctfmodel_mdl);
		bi::setmodel (G->self, qstr::progs_ctfmodel_mdl);
		self.set (&qfields::skin, 1.0f);
		// flag taken
		bi::precache_sound (qstr::misc_flagtk_wav);
		// flag capture
		bi::precache_sound (qstr::misc_flagcap_wav);
		// flag return
		bi::precache_sound (qstr::misc_flagret_wav);
		self.set (&qfields::noise, qstr::misc_flagtk_wav);
		self.set (&qfields::noise1, qstr::misc_flagret_wav);
		bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 74.0f));
		// items start after other solids
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		self.set (&qfields::think, game::Fn (fnum::place_flag));
		qc::place_flagbase (G->self, qstr::item_flagbase_team2);
		return;
	}
	// not teamplay or deathmatch
	bi::remove (G->self);
}

/*QUAKED item_flag (0 .5 .8) (-8 -8 -32) (8 8 24)
flag for OneTeam play.
Only appears in CTF teamplay

The flag waves 90 degrees off from the entity angle. If
you want the flag to point at 180, set then entity angle
to 90.
*/
// rogue_teamplay.qc:1718
void item_flag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_flag);
	const Ent self = game::self ();
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/ctfbase.mdl", "progs/ctfmodel.mdl", "progs/flag.mdl", "sound/misc/flagcap.wav") && VR_Has4("sound/misc/flagret.wav", "so
	float t0 = qc::VR_Has4 (qstr::progs_ctfbase_mdl, qstr::progs_ctfmodel_mdl, qstr::progs_flag_mdl, qstr::sound_misc_flagcap_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_misc_flagret_wav, qstr::sound_misc_flagtk_wav, qstr::empty, qstr::empty);
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue)))
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_teamplay) != qk::TEAM_CTF_ONEFLAG)
	{
		bi::remove (G->self);
		return;
	}
	// no team
	self.set (&qfields::team, 0.0f);
	// self.items = IT_KEY1 | IT_KEY2;
	self.set (&qfields::items, 393216.0f);
	// PGM 01/18/97
	bi::precache_model (qstr::progs_ctfmodel_mdl);
	// PGM 01/18/97
	bi::setmodel (G->self, qstr::progs_ctfmodel_mdl);
	self.set (&qfields::skin, 2.0f);
	// flag taken
	bi::precache_sound (qstr::misc_flagtk_wav);
	// flag capture
	bi::precache_sound (qstr::misc_flagcap_wav);
	// flag return
	bi::precache_sound (qstr::misc_flagret_wav);
	self.set (&qfields::noise, qstr::misc_flagtk_wav);
	self.set (&qfields::noise1, qstr::misc_flagret_wav);
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 74.0f));
	// items start after other solids
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	self.set (&qfields::think, game::Fn (fnum::place_flag));
	qc::place_flagbase (G->self, qstr::item_flagbase);
}

/*QUAKED info_player_team1 (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for CTF games team 1.
*/
// rogue_teamplay.qc:1747
void info_player_team1 ()
{
	const FnFrame frame (fnum::info_player_team1);
}

/*QUAKED info_player_team2 (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for CTF games team 2.
*/
// rogue_teamplay.qc:1755
void info_player_team2 ()
{
	const FnFrame frame (fnum::info_player_team2);
}

// rogue_teamplay.qc:1760
void TeamSetUpdate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamSetUpdate);
	G->nextteamupdtime = G->time + qk::CTF_UPDATE_TIME;
}

// rogue_teamplay.qc:1765
void TeamCheckUpdate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamCheckUpdate);
	int s;
	if ((G->nextteamupdtime > G->time) || (G->teamplay < 1.0f) || (!G->deathmatch))
	{
		return;
	}
	qc::TeamSetUpdate ();
	float total3 = 0.0f;
	float total2 = 0.0f;
	float total1 = 0.0f;
	int ts1 = qc::GetCTFTeam (qk::TEAM1).id ();
	int ts2 = qc::GetCTFTeam (qk::TEAM2).id ();
	int ts3 = qc::GetCTFTeam (qk::TEAM3).id ();
	if ((G->teamplay == qk::TEAM_CTF) || (G->teamplay == qk::TEAM_CTF_ALT) || (G->teamplay == qk::TEAM_CTF_ONEFLAG))
	{
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && (p != G->world.ofs ()))
		{
			if (E (p)->steam == qk::TEAM1)
			{
				total1 = total1 + E (p)->frags;
			}
			else if (E (p)->steam == qk::TEAM2)
			{
				total2 = total2 + E (p)->frags;
			}
			else if (E (p)->steam == qk::TEAM3)
			{
				total3 = total3 + E (p)->frags;
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		if ((G->teamplay == qk::TEAM_CTF) || (G->teamplay == qk::TEAM_CTF_ONEFLAG))
		{
			if (total1 > total2)
			{
				game::bprint (Str (ts1), qstr::team_is_leading_by);
				s = bi::ftos (total1 - total2).id ();
				game::bprint (Str (s), qstr::points_nl);
				return;
			}
			if (total1 < total2)
			{
				game::bprint (Str (ts2), qstr::team_is_leading_by);
				s = bi::ftos (total2 - total1).id ();
				game::bprint (Str (s), qstr::points_nl);
				return;
			}
			game::bprint (Str (ts1), qstr::and_, Str (ts2), qstr::teams_are_tied_with);
			s = bi::ftos (total1).id ();
			game::bprint (Str (s), qstr::points_nl);
			return;
		}
		if (G->teamplay == qk::TEAM_CTF_ALT)
		{
			if ((total1 > total2) && (total1 > total3))
			{
				game::bprint (Str (ts1), qstr::team_is_leading_by);
				if (total2 > total3)
				{
					s = bi::ftos (total1 - total2).id ();
				}
				else
				{
					s = bi::ftos (total1 - total3).id ();
				}
				game::bprint (Str (s), qstr::points_nl);
				return;
			}
			if ((total2 > total1) && (total2 > total3))
			{
				game::bprint (Str (ts2), qstr::team_is_leading_by);
				if (total1 > total3)
				{
					s = bi::ftos (total2 - total1).id ();
				}
				else
				{
					s = bi::ftos (total2 - total3).id ();
				}
				game::bprint (Str (s), qstr::points_nl);
				return;
			}
			if ((total3 > total1) && (total3 > total2))
			{
				game::bprint (Str (ts3), qstr::team_is_leading_by);
				if (total1 > total2)
				{
					s = bi::ftos (total3 - total1).id ();
				}
				else
				{
					s = bi::ftos (total3 - total2).id ();
				}
				game::bprint (Str (s), qstr::points_nl);
				return;
			}
			if (total1 == total2)
			{
				game::bprint (Str (ts1), qstr::and_, Str (ts2), qstr::teams_are_tied_with);
				s = bi::ftos (total1).id ();
				game::bprint (Str (s), qstr::points_nl);
				return;
			}
			if (total3 == total2)
			{
				game::bprint (Str (ts2), qstr::and_, Str (ts3), qstr::teams_are_tied_with);
				s = bi::ftos (total3).id ();
				game::bprint (Str (s), qstr::points_nl);
				return;
			}
			if (total3 == total1)
			{
				game::bprint (Str (ts1), qstr::and_, Str (ts3), qstr::teams_are_tied_with);
				s = bi::ftos (total1).id ();
				game::bprint (Str (s), qstr::points_nl);
				return;
			}
			game::bprint (Str (ts1), qstr::comma_space, Str (ts2), qstr::and_, Str (ts3), qstr::teams_are_tied_with);
			s = bi::ftos (total1).id ();
			game::bprint (Str (s), qstr::points_nl);
		}
	}
}

/*QUAKED func_ctf_wall (0 .5 .8) ?
This is just a solid wall if not inhibitted
Only appears in CTF teamplay
*/
// rogue_teamplay.qc:1889
void func_ctf_wall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_ctf_wall);
	G->teamplay = qbi::cvar_hget (G->cvarh_teamplay);
	if ((G->teamplay == qk::TEAM_CTF) || (G->teamplay == qk::TEAM_CTF_ONEFLAG) || (G->teamplay == qk::TEAM_CTF_ALT))
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		// so it doesn't get pushed by anything
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::solid, qk::SOLID_BSP);
		bi::setmodel (self, self->model);
		return;
	}
	bi::remove (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
