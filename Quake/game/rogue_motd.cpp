// rogue_motd.cpp -- the game code of QuakeC's rogue_motd.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/frikbot.h"
#include "gview/rogue_motd.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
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
using game::FnFrame;
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_motd.qc:9
void MOTD_ (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MOTD);
	int tp;
	// if(self.motd_count < 5) {
	if (self->motd_count < 5.0f)
	{
		// if(teamplay > 3 && teamplay < 7)
		if ((G->teamplay > 3.0f) && (G->teamplay < 7.0f))
		{
			// tp = ftos(teamplay);
			tp = bi::ftos (G->teamplay).id ();
			// stuffcmd(self, "teamplay ");
			qc::stuffcmd(self, qstr::teamplay);
			// stuffcmd(self, tp);
			qc::stuffcmd(self, game::Str (tp));
			// stuffcmd(self, "\n");
			qc::stuffcmd(self, qstr::nl);
		}
		// self.motd_time = time + 1;
		self.set (&qfields::motd_time, G->time + 1.0f);
		// self.motd_count = self.motd_count + 1;
		self.set (&qfields::motd_count, self->motd_count + 1.0f);
		// if(teamplay == TEAM_DMATCH_TAG)
		if (G->teamplay == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nDeathmatch Tag!\n");
			qc::centerprint(self, qstr::welcome_to_nl_the_dissolution_of);
			// return;
			return;
		}
		// else if(teamplay == TEAM_CTF)
		if (G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if(self.steam == TEAM1)
			if (self->steam == G->AID_LAVA_NAILS_)
			{
				// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n\nYou are ......... team!\n");
				qc::centerprint(self, qstr::welcome_to_nl_the_dissolution_of_2);
				// else
				goto s384984;
			}
			// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n\nYou are ............ team!\n");
			qc::centerprint(self, qstr::welcome_to_nl_the_dissolution_of_3);
			// return;
			return;
		}
		// else if(teamplay == TEAM_CTF_ONEFLAG)
		if (G->teamplay == G->AID_LAVA_NAILS_)
		{
			// if(self.steam == TEAM1)
			if (self->steam == G->AID_LAVA_NAILS_)
			{
				// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(One Flag Mode)\n\nYou are ......... team!\n");
				qc::centerprint(self, qstr::welcome_to_nl_the_dissolution_of_4);
				// else
				goto s384984;
			}
			// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(One Flag Mode)\n\nYou are ............ team!\n");
			qc::centerprint(self, qstr::welcome_to_nl_the_dissolution_of_5);
			// return;
			return;
		}
		// else if(teamplay == TEAM_CTF_ALT)
		if (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// if(self.steam == TEAM1)
			if (self->steam == G->AID_LAVA_NAILS_)
			{
				// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(Three Team Mode)\n\nYou are ......... team!\n");
				qc::centerprint(self, qstr::welcome_to_nl_the_dissolution_of_6);
				// return;
				return;
			}
			// else if(self.steam == TEAM2)
			if (self->steam == G->VR_GRAB_GRENADE_POUCH_)
			{
				// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(Three Team Mode)\n\nYou are ............ team!\n");
				qc::centerprint(self, qstr::welcome_to_nl_the_dissolution_of_7);
				// return;
				return;
			}
			// centerprint(self, "Welcome to\nThe Dissolution of Eternity!\nBy Rogue Entertainment\n\nCAPTURE THE FLAG!\n(Three Team Mode)\n\nYou are ............ team!\n");
			qc::centerprint(self, qstr::welcome_to_nl_the_dissolution_of_7);
		}
		// return;
s384984:
		return;
	}
	// self.motd_time = 0;
	self.set (&qfields::motd_time, 0.0f);
	// };
}

// rogue_motd.qc:53
void CheckMOTD (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckMOTD);
	// if(self.motd_time)
	if (self->motd_time != 0.0f)
	{
		// if(self.motd_time < time)
		if (self->motd_time < G->time)
		{
			// MOTD();
			qc::MOTD_(self);
		}
		// };
	}
}

// rogue_motd.qc:63
void SetMOTD (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetMOTD);
	// self.motd_time = time + 3;
	self.set (&qfields::motd_time, G->time + 3.0f);
	// if(teamplay == 3)
	if (G->teamplay == 3.0f)
	{
		// self.motd_count = 2;
		self.set (&qfields::motd_count, 2.0f);
		// };
		return;
	}
	// self.motd_count = 0;
	self.set (&qfields::motd_count, 0.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MOTD_ ()
{
	float *const qg = qcvm->globals;
	qc::MOTD_ (game::self ());
	QCPP_DONEG();
}
void CheckMOTD ()
{
	float *const qg = qcvm->globals;
	qc::CheckMOTD (game::self ());
	QCPP_DONEG();
}
void SetMOTD ()
{
	float *const qg = qcvm->globals;
	qc::SetMOTD (game::self ());
	QCPP_DONEG();
}
} // namespace qct
