// rogue_motd.cpp -- the game code of QuakeC's rogue_motd.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/frikbot.h"
#include "gview/rogue_motd.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MOTD = 7702;
constexpr int CheckMOTD = 7703;
constexpr int SetMOTD = 7704;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm teamplay {62418}; // "teamplay "
constexpr game::StrImm welcome_to_nl_the_dissolution_of {62419}; // "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entert..."
constexpr game::StrImm welcome_to_nl_the_dissolution_of_2 {62420}; // "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entert..."
constexpr game::StrImm welcome_to_nl_the_dissolution_of_3 {62421}; // "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entert..."
constexpr game::StrImm welcome_to_nl_the_dissolution_of_4 {62422}; // "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entert..."
constexpr game::StrImm welcome_to_nl_the_dissolution_of_5 {62423}; // "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entert..."
constexpr game::StrImm welcome_to_nl_the_dissolution_of_6 {62424}; // "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entert..."
constexpr game::StrImm welcome_to_nl_the_dissolution_of_7 {62425}; // "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entert..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_motd.qc:9
void MOTD_ (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MOTD);
	if (self->motd_count < 5.0f)
	{
		if ((G->teamplay > 3.0f) && (G->teamplay < 7.0f))
		{
			int tp = bi::ftos (G->teamplay).id ();
			qc::stuffcmd (self, qstr::teamplay);
			qc::stuffcmd (self, game::Str (tp));
			qc::stuffcmd (self, qstr::nl);
		}
		self.set (&qfields::motd_time, G->time + 1.0f);
		self.set (&qfields::motd_count, self->motd_count + 1.0f);
		if (G->teamplay == qk::TEAM_DMATCH_TAG)
		{
			qc::centerprint (self, qstr::welcome_to_nl_the_dissolution_of);
			return;
		}
		if (G->teamplay == qk::TEAM_CTF)
		{
			if (self->steam == qk::TEAM1)
			{
				// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n\nYou are ......... team!\n");
				qc::centerprint (self, qstr::welcome_to_nl_the_dissolution_of_2);
				return;
			}
			// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n\nYou are ............ team!\n");
			qc::centerprint (self, qstr::welcome_to_nl_the_dissolution_of_3);
			return;
		}
		if (G->teamplay == qk::TEAM_CTF_ONEFLAG)
		{
			if (self->steam == qk::TEAM1)
			{
				// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(One Flag Mode)\n\nYou are ......... team!\n");
				qc::centerprint (self, qstr::welcome_to_nl_the_dissolution_of_4);
				return;
			}
			// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(One Flag Mode)\n\nYou are ............ team!\n");
			qc::centerprint (self, qstr::welcome_to_nl_the_dissolution_of_5);
			return;
		}
		if (G->teamplay == qk::TEAM_CTF_ALT)
		{
			if (self->steam == qk::TEAM1)
			{
				// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(Three Team Mode)\n\nYou are ......... team!\n");
				qc::centerprint (self, qstr::welcome_to_nl_the_dissolution_of_6);
				return;
			}
			if (self->steam == qk::TEAM2)
			{
				// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(Three Team Mode)\n\nYou are ............ team!\n");
				qc::centerprint (self, qstr::welcome_to_nl_the_dissolution_of_7);
				return;
			}
			// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(Three Team Mode)\n\nYou are ............ team!\n");
			qc::centerprint (self, qstr::welcome_to_nl_the_dissolution_of_7);
		}
		return;
	}
	self.set (&qfields::motd_time, 0.0f);
}

// rogue_motd.qc:53
void CheckMOTD (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckMOTD);
	if (self->motd_time != 0.0f)
	{
		if (self->motd_time < G->time)
		{
			qc::MOTD_ (self);
		}
	}
}

// rogue_motd.qc:63
void SetMOTD (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetMOTD);
	self.set (&qfields::motd_time, G->time + 3.0f);
	if (G->teamplay == 3.0f)
	{
		self.set (&qfields::motd_count, 2.0f);
		return;
	}
	self.set (&qfields::motd_count, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
