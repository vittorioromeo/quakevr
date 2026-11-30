// rogue_teamplay.cpp -- the game code of QuakeC's rogue_teamplay.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_teamplay.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int frags = 49;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int ftos = 23;
constexpr int bprint = 21;
constexpr int findradius = 20;
constexpr int spawn = 13;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int objerror = 10;
constexpr int droptofloor = 30;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_teamplay.qc:109
int GetCTFTeam (float Team)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GetCTFTeam, 2);
	// if(Team == TEAM1) return ".........";
	if (Team == G->AID_LAVA_NAILS_)
	{
		return QSTR(62690, ".........");
	}
	// else if(Team == TEAM2) return "............";
	if (Team == G->VR_GRAB_GRENADE_POUCH_)
	{
		return QSTR(62691, "............");
	}
	// else if(Team == TEAM3) return "............";
	if (Team == G->TRUE_)
	{
		return QSTR(62691, "............");
	}
	// return "UNKNOWN";
	return QSTR(62692, "UNKNOWN");
}

// rogue_teamplay.qc:126
float TeamArmorDam (int targ, int, int attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamArmorDam, 2);
	float t1;
	bool t0;
	// if(teamplay <= 0)
	if (G->teamplay <= 0.0f)
	{
		// return TRUE;    // PGM bug? fix
		return G->TRUE_;
	}
	// if((teamplay == TEAM_CTF ||
	// teamplay == TEAM_CTF_ONEFLAG ||
	t0 = (G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->AID_LAVA_NAILS_);
	// teamplay == TEAM_CTF_ALT) &&
	t1 = G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	t0 = t0 || t1;
	if (t0)
	{
		// attacker.steam == targ.steam &&
		t1 = E(attacker)->steam == E(targ)->steam;
	}
	t0 = t0 && t1;
	// attacker != targ &&
	t1 = attacker != targ;
	t0 = t0 && t1;
	if (t0)
	{
		// !(cvar_hget(cvarh_gamecfg) & GAMECFG_TEAM_ARMOR_DMG)) {
		t1 = !(float)((int)qbi::cvar_hget(G->cvarh_gamecfg) & (int)G->VR_ATT_DAGGER_);
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// rogue_teamplay.qc:152
float TeamHealthDam (int targ, int, int attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamHealthDam, 2);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	bool t0;
	// if(teamplay <= 0)
	if (G->teamplay <= 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(teamplay == TEAM_NORMAL_NODAMAGE && attacker.steam == targ.steam)
	if (G->teamplay == G->TRUE_ && E(attacker)->steam == E(targ)->steam)
	{
		// return FALSE;
		return 0.0f;
	}
	// if((teamplay == TEAM_CTF ||
	// teamplay == TEAM_CTF_ONEFLAG ||
	t0 = (G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->AID_LAVA_NAILS_);
	// teamplay == TEAM_CTF_ALT) &&
	t1 = G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	t0 = t0 || t1;
	if (t0)
	{
		// attacker.steam == targ.steam &&
		t1 = E(attacker)->steam == E(targ)->steam;
	}
	t0 = t0 && t1;
	// attacker != targ &&
	t1 = attacker != targ;
	t0 = t0 && t1;
	if (t0)
	{
		// !(cvar_hget(cvarh_gamecfg) & GAMECFG_TEAM_HEALTH_DMG)) {
		t1 = !(float)((int)qbi::cvar_hget(G->cvarh_gamecfg) & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// rogue_teamplay.qc:173
void TeamResetCarrier (int who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamResetCarrier, 2);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float t0, t2;
	int head;
	// if(teamplay >= TEAM_CTF &&
	t0 = G->teamplay >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		// (who.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2))) {
		t1 = (float)((int)E(who)->ctf_flags & (int)3.0f);
	}
	if (t0 && t1)
	{
		// head = VR_Player();
		head = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// while (head != world) {
		for (;;)
		{
			frame.loop (2);
			if (!(head != G->world.ofs ())) break;
			// if(teamplay == TEAM_CTF_ONEFLAG ||
			t0 = G->teamplay == G->AID_LAVA_NAILS_;
			if (!QI(t0))
			{
				// ((who.ctf_flags & CTF_FLAG_TEAM1) && head.steam == TEAM1) ||
				t1 = (float)((int)E(who)->ctf_flags & (int)G->TRUE_);
				t2 = t1 != 0.0f;
				if (QI(t2))
				{
					t2 = E(head)->steam == G->AID_LAVA_NAILS_;
				}
				t1 = t1 && t2;
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				// ((who.ctf_flags & CTF_FLAG_TEAM2) && head.steam == TEAM2))
				t1 = (float)((int)E(who)->ctf_flags & (int)G->VR_ATT_DAGGER_);
				t2 = t1 != 0.0f;
				if (QI(t2))
				{
					t2 = E(head)->steam == G->VR_GRAB_GRENADE_POUCH_;
				}
				t1 = t1 && t2;
			}
			if (t0 || t1)
			{
				// head.ctf_lasthurtcarrier = -10;
				Ent (head).set (&qfields::ctf_lasthurtcarrier, -10.0f);
			}
			// head = VR_NextPlayer(head);
			head = QBUILTINI(qb::find, head, fld::classname, QSTR(53483, "player"));
		}
		// }
	}
	// };
}

// rogue_teamplay.qc:196
void TeamAssists (int targ, int attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamAssists, 4);
	float t2 = F(86377); // (read before written on a path: the VM's slot)
	float flag_radius, flag_carrier_radius, t0, t1;
	int s, head;
	// if((targ.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2)) &&
	t0 = (float)((int)E(targ)->ctf_flags & (int)3.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		// targ.steam != attacker.steam) {
		t2 = E(attacker)->steam;
		t1 = E(targ)->steam != t2;
	}
	if (t0 && t1)
	{
		// attacker.ctf_lastfraggedcarrier = time;
		Ent (attacker).set (&qfields::ctf_lastfraggedcarrier, G->time);
		// if(targ.ctf_flagsince + CTF_CARRIER_FLAG_SINCE_TIMEOUT > time) {
		if ((E(targ)->ctf_flagsince + G->VR_ATT_DAGGER_) > G->time)
		{
			// sprint(attacker, "Enemy flag carrier killed, no bonus\n");
			qc::sprint(attacker, QSTR(62693, "Enemy flag carrier killed, no bonus\n"));
			// } else {
			// attacker.frags = attacker.frags + CTF_FRAG_CARRIER_BONUS;
		}
		else
		{
			t1 = QF(QCPP_ADDRESS(attacker, fld::frags, 391076));
			QCPP_STOREP(QI(t1), QI(E(attacker)->frags + G->VR_ATT_DAGGER_));
			// sprint(attacker, "Enemy flag carrier killed: ");
			qc::sprint(attacker, QSTR(62694, "Enemy flag carrier killed: "));
			// s = ftos(CTF_FRAG_CARRIER_BONUS);
			s = QBUILTINI(qb::ftos, G->VR_ATT_DAGGER_);
			// sprint(attacker, s);
			qc::sprint(attacker, s);
			// sprint(attacker, " bonus frags\n");
			qc::sprint(attacker, QSTR(62695, " bonus frags\n"));
			// flag_radius = 0;
		}
	}
	flag_radius = 0.0f;
	// flag_carrier_radius = 0;
	flag_carrier_radius = 0.0f;
	// s = GetCTFTeam(attacker.steam);
	s = qc::GetCTFTeam(E(attacker)->steam);
	// if((targ.ctf_lasthurtcarrier + CTF_CARRIER_DANGER_PROTECT_TIMEOUT > time) &&
	t0 = (E(targ)->ctf_lasthurtcarrier + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) > G->time;
	if (QI(t0))
	{
		// !(attacker.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2))) {
		t1 = !(float)((int)E(attacker)->ctf_flags & (int)3.0f);
	}
	if (t0 && t1)
	{
		// attacker.frags = attacker.frags + CTF_CARRIER_DANGER_PROTECT_BONUS;
		t1 = QF(QCPP_ADDRESS(attacker, fld::frags, 391106));
		QCPP_STOREP(QI(t1), QI(E(attacker)->frags + G->VR_ATT_DAGGER_));
		// flag_carrier_radius = 1;
		flag_carrier_radius = 1.0f;
		// bprint(attacker.netname);
		QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
		// bprint(" defends ");
		QBUILTIN(qb::bprint, QSTR(62696, " defends "));
		// bprint(s);
		QBUILTIN(qb::bprint, s);
		// bprint("'s flag carrier against an agressive enemy\n");
		QBUILTIN(qb::bprint, QSTR(62697, "'s flag carrier against an agressive enemy\n"));
	}
	// head = findradius(attacker.origin, CTF_ATTACKER_PROTECT_RADIUS);
	head = QBUILTINI(qb::findradius, E(attacker)->origin, G->GH_HOLD_SPEED_);
	// while (head) {
	for (;;)
	{
		frame.loop (1);
		if (!head) break;
		// if(head.classname == "player") {
		if (QCPP_SEQ(E(head)->classname, QSTR(53483, "player")))
		{
			// if((head.steam == attacker.steam) &&
			t1 = E(attacker)->steam;
			t0 = E(head)->steam == t1;
			if (QI(t0))
			{
				// (head.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2)) &&
				t1 = (float)((int)E(head)->ctf_flags & (int)3.0f);
			}
			t0 = t0 && t1;
			// (head != attacker) && // self defense
			t0 = t0 && (head != attacker);
			// (!flag_carrier_radius)) {
			t1 = !flag_carrier_radius;
			if (t0 && t1)
			{
				// attacker.frags = attacker.frags + CTF_CARRIER_PROTECT_BONUS;
				t1 = QF(QCPP_ADDRESS(attacker, fld::frags, 391139));
				QCPP_STOREP(QI(t1), QI(E(attacker)->frags + G->TRUE_));
				// flag_carrier_radius = 1;
				flag_carrier_radius = 1.0f;
				// bprint(attacker.netname);
				QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
				// bprint(" defends ");
				QBUILTIN(qb::bprint, QSTR(62696, " defends "));
				// bprint(s);
				QBUILTIN(qb::bprint, s);
				// bprint("'s flag carrier\n");
				QBUILTIN(qb::bprint, QSTR(62698, "'s flag carrier\n"));
			}
			// if((attacker.steam == TEAM1 && head.classname == "item_flag_team1") ||
		}
		t0 = E(attacker)->steam == G->AID_LAVA_NAILS_;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(head)->classname, QSTR(62699, "item_flag_team1"));
		}
		t0 = t0 && t1;
		if (!QI(t0))
		{
			// (attacker.steam == TEAM2 && head.classname == "item_flag_team2") ||
			t1 = E(attacker)->steam == G->VR_GRAB_GRENADE_POUCH_;
			if (QI(t1))
			{
				t2 = QCPP_SEQ(E(head)->classname, QSTR(62700, "item_flag_team2"));
			}
			t1 = t1 && t2;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// head.classname == "item_flag") {  // one flag mode
			t1 = QCPP_SEQ(E(head)->classname, QSTR(62701, "item_flag"));
		}
		if (t0 || t1)
		{
			// attacker.frags = attacker.frags + CTF_FLAG_DEFENSE_BONUS;
			t1 = QF(QCPP_ADDRESS(attacker, fld::frags, 391171));
			QCPP_STOREP(QI(t1), QI(E(attacker)->frags + G->TRUE_));
			// flag_radius = 1;
			flag_radius = 1.0f;
			// bprint(attacker.netname);
			QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
			// bprint(" defends the");
			QBUILTIN(qb::bprint, QSTR(62702, " defends the"));
			// if(teamplay != TEAM_CTF_ONEFLAG) {
			if (G->teamplay != G->AID_LAVA_NAILS_)
			{
				// bprint(" ");
				QBUILTIN(qb::bprint, QSTR(53739, " "));
				// bprint(s);
				QBUILTIN(qb::bprint, s);
			}
			// bprint(" flag\n");
			QBUILTIN(qb::bprint, QSTR(62703, " flag\n"));
		}
		// head = head.chain;
		head = E(head)->chain.ofs ();
	}
	// }
	// head = findradius(targ.origin, CTF_TARGET_PROTECT_RADIUS);
	head = QBUILTINI(qb::findradius, E(targ)->origin, G->GH_HOLD_SPEED_);
	// while (head) {
	for (;;)
	{
		frame.loop (1);
		if (!head) break;
		// if(head.classname == "player") {
		if (QCPP_SEQ(E(head)->classname, QSTR(53483, "player")))
		{
			// if((head.steam == attacker.steam) &&
			t1 = E(attacker)->steam;
			t0 = E(head)->steam == t1;
			if (QI(t0))
			{
				// (head.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2)) &&
				t1 = (float)((int)E(head)->ctf_flags & (int)3.0f);
			}
			t0 = t0 && t1;
			// (head != attacker) &&
			t0 = t0 && (head != attacker);
			// (!flag_carrier_radius)) { // prevents redundant points awarded
			t1 = !flag_carrier_radius;
			if (t0 && t1)
			{
				// attacker.frags = attacker.frags + CTF_CARRIER_PROTECT_BONUS;
				t1 = QF(QCPP_ADDRESS(attacker, fld::frags, 391210));
				QCPP_STOREP(QI(t1), QI(E(attacker)->frags + G->TRUE_));
				// flag_carrier_radius = 1;
				flag_carrier_radius = 1.0f;
				// bprint(attacker.netname);
				QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
				// bprint(" defends ");
				QBUILTIN(qb::bprint, QSTR(62696, " defends "));
				// bprint(s);
				QBUILTIN(qb::bprint, s);
				// bprint("'s flag carrier\n");
				QBUILTIN(qb::bprint, QSTR(62698, "'s flag carrier\n"));
			}
			// if(((attacker.steam == TEAM1 && head.classname == "item_flag_team1") ||
		}
		t0 = E(attacker)->steam == G->AID_LAVA_NAILS_;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(head)->classname, QSTR(62699, "item_flag_team1"));
		}
		t0 = t0 && t1;
		if (!QI(t0))
		{
			// (attacker.steam == TEAM2 && head.classname == "item_flag_team2") ||
			t1 = E(attacker)->steam == G->VR_GRAB_GRENADE_POUCH_;
			if (QI(t1))
			{
				t2 = QCPP_SEQ(E(head)->classname, QSTR(62700, "item_flag_team2"));
			}
			t1 = t1 && t2;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			// head.classname == "item_flag") &&  // one flag mode
			t1 = QCPP_SEQ(E(head)->classname, QSTR(62701, "item_flag"));
		}
		t0 = t0 || t1;
		// (!flag_radius)) { // prevents redundant points awarded
		t1 = !flag_radius;
		if (t0 && t1)
		{
			// attacker.frags = attacker.frags + CTF_FLAG_DEFENSE_BONUS;
			t1 = QF(QCPP_ADDRESS(attacker, fld::frags, 391244));
			QCPP_STOREP(QI(t1), QI(E(attacker)->frags + G->TRUE_));
			// flag_radius = 1;
			flag_radius = 1.0f;
			// bprint(attacker.netname);
			QBUILTIN(qb::bprint, E(attacker)->netname.bits ());
			// bprint(" defends the");
			QBUILTIN(qb::bprint, QSTR(62702, " defends the"));
			// if(teamplay != TEAM_CTF_ONEFLAG) {
			if (G->teamplay != G->AID_LAVA_NAILS_)
			{
				// bprint(" ");
				QBUILTIN(qb::bprint, QSTR(53739, " "));
				// bprint(s);
				QBUILTIN(qb::bprint, s);
			}
			// bprint(" flag\n");
			QBUILTIN(qb::bprint, QSTR(62703, " flag\n"));
		}
		// head = head.chain;
		head = E(head)->chain.ofs ();
	}
	// }
	// };
}

// rogue_teamplay.qc:340
float TeamColorIsLegal (float color)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamColorIsLegal, 2);
	bool t0;
	// if(teamplay < TEAM_CTF) {
	if (G->teamplay < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if(color > 0)
		if (color > 0.0f)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// return FALSE;
		return 0.0f;
	}
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ONEFLAG)
	if ((G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->AID_LAVA_NAILS_))
	{
		// if(color == TEAM1 || color == TEAM2)
		if ((color == G->AID_LAVA_NAILS_) || (color == G->VR_GRAB_GRENADE_POUCH_))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// return FALSE;
		return 0.0f;
	}
	// if(teamplay == TEAM_CTF_ALT)
	if (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// if(color == TEAM1 || color == TEAM2 || color == TEAM3)
		t0 = (color == G->AID_LAVA_NAILS_) || (color == G->VR_GRAB_GRENADE_POUCH_);
		if (t0 || (color == G->TRUE_))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// rogue_teamplay.qc:370
void TeamSetSkin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamSetSkin, 4);
	const Ent self = game::self ();
	// self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// if(teamplay >= TEAM_CTF)
		if (G->teamplay >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// self.skin = 1;
			self.set (&qfields::skin, 1.0f);
		}
		// };
	}
}

// rogue_teamplay.qc:410
void TeamCheckTeam ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamCheckTeam, 5);
	const Ent self = game::self ();
	float team1count, team2count, team3count, newcolor, t, t0, t1;
	int p, n;
	// if(self.steam >= 0 || teamplay < TEAM_CTF) {
	t1 = G->teamplay < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if ((self->steam >= 0.0f) || t1)
	{
		// if(TeamColorIsLegal(self.team)) {
		t0 = qc::TeamColorIsLegal(self->team) != 0.0f;
		if (QI(t0))
		{
			// self.steam = self.team;
			self.set (&qfields::steam, self->team);
			// TeamSetSkin();
			qc::TeamSetSkin();
			// return;
			return;
		}
		// team1count = 0;
	}
	team1count = 0.0f;
	// team2count = 0;
	team2count = 0.0f;
	// team3count = 0;
	team3count = 0.0f;
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p) {
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// if(p != self) {
		if (p != G->self.ofs ())
		{
			// if(p.steam == TEAM1)
			if (E(p)->steam == G->AID_LAVA_NAILS_)
			{
				// team1count = team1count + 1;
				team1count = team1count + 1.0f;
				// else if(p.steam == TEAM2)
			}
			else if (E(p)->steam == G->VR_GRAB_GRENADE_POUCH_)
			{
				// team2count = team2count + 1;
				team2count = team2count + 1.0f;
				// else if(p.steam == TEAM3)
			}
			else if (E(p)->steam == G->TRUE_)
			{
				// team3count = team3count + 1;
				team3count = team3count + 1.0f;
			}
			// p = VR_NextPlayer(p);
		}
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// newcolor = TEAM1;
	newcolor = G->AID_LAVA_NAILS_;
	// t = team1count;
	t = team1count;
	// if(team2count < t || (team2count == t && random() < 0.5)) {
	if (team2count < t || (team2count == t && qbi::random() < 0.5f))
	{
		// newcolor = TEAM2;
		newcolor = G->VR_GRAB_GRENADE_POUCH_;
		// t = team2count;
		t = team2count;
	}
	// team3count = team3count * 2; // grey team only gets half as many players
	team3count = team3count * 2.0f;
	// if(teamplay == TEAM_CTF_ALT && team3count < t) {
	if ((G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_) && (team3count < t))
	{
		// newcolor = TEAM3;
		newcolor = G->TRUE_;
		// t = team3count;
		t = team3count;
	}
	// self.ctf_flags = self.ctf_flags | CTF_FLAG_STUFF_COLOR;
	self.set (&qfields::ctf_flags, (float)((int)self->ctf_flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// n = GetCTFTeam(newcolor);
	n = qc::GetCTFTeam(newcolor);
	// sprint(self, "You have been assigned to ");
	qc::sprint(G->self.ofs (), QSTR(62704, "You have been assigned to "));
	// sprint(self, n);
	qc::sprint(G->self.ofs (), n);
	// sprint(self, " team.\n");
	qc::sprint(G->self.ofs (), QSTR(62705, " team.\n"));
	// self.steam = newcolor;      // Remember what team we're on
	self.set (&qfields::steam, newcolor);
	// self.team = newcolor;
	self.set (&qfields::team, newcolor);
	// TeamSetSkin();
	qc::TeamSetSkin();
	// };
}

// rogue_teamplay.qc:479
void TeamCheckLock ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamCheckLock, 4);
	float n, t0, t1;
	int s;
	// if(!deathmatch || teamplay < TEAM_CTF) {
	t1 = G->teamplay < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if ((!G->deathmatch) || t1)
	{
		// self.steam = self.team;
		game::self ().set (&qfields::steam, E(G->self)->team);
		// return;
		return;
	}
	// if(self.ctf_flags & CTF_FLAG_STUFF_COLOR) {
	if ((float)((int)E(G->self)->ctf_flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ctf_flags = self.ctf_flags - CTF_FLAG_STUFF_COLOR;
		game::self ().set (&qfields::ctf_flags, E(G->self)->ctf_flags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// stuffcmd(self, "color ");
		qc::stuffcmd(G->self.ofs (), QSTR(62706, "color "));
		// n = self.steam - 1;
		n = E(G->self)->steam - 1.0f;
		// s = ftos(n);
		s = QBUILTINI(qb::ftos, n);
		// stuffcmd(self, s);
		qc::stuffcmd(G->self.ofs (), s);
		// stuffcmd(self, "\n");
		qc::stuffcmd(G->self.ofs (), QSTR(53510, "\n"));
		// TeamSetSkin();
		qc::TeamSetSkin();
		// return;
		return;
	}
	// if(!TeamColorIsLegal(self.team) && self.team == self.steam)
	t0 = !qc::TeamColorIsLegal(E(G->self)->team);
	if (QI(t0))
	{
		t1 = E(G->self)->team == E(G->self)->steam;
	}
	if (t0 && t1)
	{
		// self.steam = -1; // full reset
		game::self ().set (&qfields::steam, -1.0f);
	}
	// if(self.team != self.steam) {
	if (E(G->self)->team != E(G->self)->steam)
	{
		// if(self.steam >= 0) {
		if (E(G->self)->steam >= 0.0f)
		{
			// if(TeamColorIsLegal(self.steam)) {
			t0 = qc::TeamColorIsLegal(E(G->self)->steam) != 0.0f;
			if (QI(t0))
			{
				// if(!(cvar_hget(cvarh_gamecfg) & GAMECFG_ALLOW_CHG)) {
				if (QI((float)((int)qbi::cvar_hget(G->cvarh_gamecfg) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) goto s391494;
				// if(self.suicide_count > 3) {
				if (E(G->self)->suicide_count > 3.0f)
				{
					// sprint(self, "You were told you can't change teams.\nGo play color games somewhere else.\n");
					qc::sprint(G->self.ofs (), QSTR(62707, "You were told you can't change teams.\nGo play color games so..."));
					// stuffcmd(self, "disconnect\n");
					qc::stuffcmd(G->self.ofs (), QSTR(62708, "disconnect\n"));
					// bprint(self.netname);
					QBUILTIN(qb::bprint, E(G->self)->netname.bits ());
					// bprint(" has bad color sense\n");
					QBUILTIN(qb::bprint, QSTR(62709, " has bad color sense\n"));
				}
				// if(self.ctf_killed != 1)
				if (E(G->self)->ctf_killed != 1.0f)
				{
					// self.ctf_killed = 2;
					game::self ().set (&qfields::ctf_killed, 2.0f);
				}
				// T_Damage(self,self,self,1000);  // Kill the player
				qc::T_Damage(G->self.ofs (), G->self.ofs (), G->self.ofs (), 1000.0f);
				// self.suicide_count = self.suicide_count + 1;
				game::self ().set (&qfields::suicide_count, E(G->self)->suicide_count + 1.0f);
				// sprint(self, "You cannot change teams.\n");
				qc::sprint(G->self.ofs (), QSTR(62710, "You cannot change teams.\n"));
				// stuffcmd(self, "color ");
				qc::stuffcmd(G->self.ofs (), QSTR(62706, "color "));
				// n = self.steam - 1;
				n = E(G->self)->steam - 1.0f;
				// s = ftos(n);
				s = QBUILTINI(qb::ftos, n);
				// stuffcmd(self, s);
				qc::stuffcmd(G->self.ofs (), s);
				// stuffcmd(self, "\n");
				qc::stuffcmd(G->self.ofs (), QSTR(53510, "\n"));
				// self.team = self.steam;
				game::self ().set (&qfields::team, E(G->self)->steam);
				// return;
				return;
			}
			// self.steam = -50;
			game::self ().set (&qfields::steam, -50.0f);
		}
		// if(self.steam > 0) {
s391494:
		if (E(G->self)->steam > 0.0f)
		{
			// if(self.ctf_killed != 1)
			if (E(G->self)->ctf_killed != 1.0f)
			{
				// self.ctf_killed = 2;
				game::self ().set (&qfields::ctf_killed, 2.0f);
			}
			// T_Damage(self,self,self,1000);  // Kill the player
			qc::T_Damage(G->self.ofs (), G->self.ofs (), G->self.ofs (), 1000.0f);
		}
		// self.frags = 0;                 // Zero out frags
		game::self ().set (&qfields::frags, 0.0f);
		// TeamCheckTeam(); // re-assignment
		qc::TeamCheckTeam();
	}
	// };
}

// rogue_teamplay.qc:746
void Team_weapon_touch ()
{
	const FnFrame frame (fnum::Team_weapon_touch, 1);
	// };
}

// rogue_teamplay.qc:904
void RegenFlag (int flg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::RegenFlag, 10);
	// flg.movetype = MOVETYPE_TOSS;
	Ent (flg).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// flg.solid = SOLID_TRIGGER;
	Ent (flg).set (&qfields::solid, G->TRUE_);
	// sound(flg, CHAN_VOICE, "items/itembk2.wav", 1, ATTN_NORM);    // play respawn sound
	qc::sound(flg, G->VR_ATT_DAGGER_, QSTR(53877, "items/itembk2.wav"), 1.0f, G->TRUE_);
	// setorigin(flg, flg.oldorigin);
	QBUILTIN(qb::setorigin, flg, E(flg)->oldorigin);
	// flg.angles = flg.mangle;
	Ent (flg).set (&qfields::angles, E(flg)->mangle);
	// flg.cnt = FLAG_AT_BASE; // it's at home base
	Ent (flg).set (&qfields::cnt, 0.0f);
	// flg.owner = world;
	Ent (flg).set (&qfields::owner, G->world);
	// };
}

// rogue_teamplay.qc:915
void TeamReturnFlag (int flg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamReturnFlag, 2);
	int p;
	// RegenFlag(flg);
	qc::RegenFlag(flg);
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (p != world) {
	for (;;)
	{
		frame.loop (2);
		if (!(p != G->world.ofs ())) break;
		// if(teamplay == TEAM_CTF_ONEFLAG) // one flag mode?
		if (G->teamplay == G->AID_LAVA_NAILS_)
		{
			// centerprint(p, "The flag has been returned!\n");
			qc::centerprint(p, QSTR(62711, "The flag has been returned!\n"));
			// else {
			// if(teamplay == TEAM_CTF_ALT) {
		}
		else if (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// if(flg.team == TEAM1)
			if (E(flg)->team == G->AID_LAVA_NAILS_)
			{
				// centerprint(p, "......... flag has been returned to base!\n");
				qc::centerprint(p, QSTR(62712, "......... flag has been returned to base!\n"));
				// else if(flg.team == TEAM2)
			}
			else if (E(flg)->team == G->VR_GRAB_GRENADE_POUCH_)
			{
				// centerprint(p, "............ flag has been returned to base!\n");
				qc::centerprint(p, QSTR(62713, "............ flag has been returned to base!\n"));
				// else
				// centerprint(p, "Some flag has been returned to base!\n");
			}
			else
			{
				qc::centerprint(p, QSTR(62714, "Some flag has been returned to base!\n"));
				// } else {
				// if(p.steam != flg.team)
			}
		}
		else if (E(p)->steam != E(flg)->team)
		{
			// centerprint(p, "Enemy flag has been returned to base!\n");
			qc::centerprint(p, QSTR(62715, "Enemy flag has been returned to base!\n"));
			// else if(p.steam == flg.team)
		}
		else if (E(p)->steam == E(flg)->team)
		{
			// centerprint(p, "Your flag has been returned to base!\n");
			qc::centerprint(p, QSTR(62716, "Your flag has been returned to base!\n"));
		}
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// };
}

// rogue_teamplay.qc:944
void TeamRegenFlags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamRegenFlags, 2);
	int f;
	// if(teamplay == TEAM_CTF_ONEFLAG) {
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// f = find(world, classname, "item_flag");
		f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62701, "item_flag"));
		// if(f != world)
		if (f != G->world.ofs ())
		{
			// RegenFlag(f);
			qc::RegenFlag(f);
		}
		// return;
		return;
	}
	// f = find(world, classname, "item_flag_team1");
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62699, "item_flag_team1"));
	// if(f != world)
	if (f != G->world.ofs ())
	{
		// RegenFlag(f);
		qc::RegenFlag(f);
	}
	// f = find(world, classname, "item_flag_team2");
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62700, "item_flag_team2"));
	// if(f != world)
	if (f != G->world.ofs ())
	{
		// RegenFlag(f);
		qc::RegenFlag(f);
	}
	// };
}

// rogue_teamplay.qc:963
void TeamDropFlag (int flg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamDropFlag, 3);
	int p;
	// p = flg.owner;
	p = E(flg)->owner.ofs ();
	// bprint(p.netname);
	QBUILTIN(qb::bprint, E(p)->netname.bits ());
	// if(teamplay == TEAM_CTF_ONEFLAG)
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// bprint(" ............ the flag!\n");
		QBUILTIN(qb::bprint, QSTR(62717, " ............ the flag!\n"));
		// else {
		// if(flg.team == TEAM1)
	}
	else if (E(flg)->team == G->AID_LAVA_NAILS_)
	{
		// bprint(" ............ the ......... flag!\n"); // red
		QBUILTIN(qb::bprint, QSTR(62718, " ............ the ......... flag!\n"));
		// else
		// bprint(" ............ the ............ flag!\n"); // blue
	}
	else
	{
		QBUILTIN(qb::bprint, QSTR(62719, " ............ the ............ flag!\n"));
		// setorigin(flg, p.origin - '0 0 24');
	}
	QBUILTIN(qb::setorigin, flg, E(p)->origin - glm::vec3(0.0f, 0.0f, 24.0f));
	// flg.cnt = FLAG_DROPPED;
	Ent (flg).set (&qfields::cnt, G->VR_ATT_DAGGER_);
	// flg.velocity_z = 300;
	QSETF(flg, fld::velocity_z, 391694, 300.0f);
	// flg.velocity_x = 0;
	QSETF(flg, fld::velocity, 391696, 0.0f);
	// flg.velocity_y = 0;
	QSETF(flg, fld::velocity_y, 391698, 0.0f);
	// flg.flags = FL_ITEM;
	Ent (flg).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// flg.solid = SOLID_TRIGGER;
	Ent (flg).set (&qfields::solid, G->TRUE_);
	// flg.movetype = MOVETYPE_TOSS;
	Ent (flg).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setsize(flg, '-16 -16 0', '16 16 74');
	QBUILTIN(qb::setsize, flg, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 74.0f));
	// flg.super_time = time + CTF_FLAG_RETURN_TIME;
	Ent (flg).set (&qfields::super_time, G->time + G->IID_ANTIGRAV_);
	// };
}

// rogue_teamplay.qc:992
void TeamDropFlagOfPlayer (int player)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamDropFlagOfPlayer, 2);
	float t0;
	int kn, e;
	// if(teamplay == TEAM_CTF_ONEFLAG && (player.ctf_flags & CTF_FLAG_FLAG))
	if (G->teamplay == G->AID_LAVA_NAILS_ && (float)((int)E(player)->ctf_flags & (int)G->TRUE_))
	{
		// kn = "item_flag";
		kn = QSTR(62701, "item_flag");
		// else if(player.ctf_flags & CTF_FLAG_TEAM1)
	}
	else if ((float)((int)E(player)->ctf_flags & (int)G->TRUE_) != 0.0f)
	{
		// kn = "item_flag_team1";
		kn = QSTR(62699, "item_flag_team1");
		// else if(player.ctf_flags & CTF_FLAG_TEAM2)
	}
	else if ((float)((int)E(player)->ctf_flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// kn = "item_flag_team2";
		kn = QSTR(62700, "item_flag_team2");
		// else
		// return; // doesn't have a flg
	}
	else
	{
		return;
		// player.ctf_flags = player.ctf_flags -
	}
	// (player.ctf_flags & (CTF_FLAG_FLAG | CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
	t0 = E(player)->ctf_flags - (float)((int)E(player)->ctf_flags & (int)3.0f);
	Ent (player).set (&qfields::ctf_flags, t0);
	// e = find(world, classname, kn);
	e = QBUILTINI(qb::find, G->world, fld::classname, kn);
	// if(e != world)
	if (e != G->world.ofs ())
	{
		// TeamDropFlag(e);
		qc::TeamDropFlag(e);
	}
	// };
}

// rogue_teamplay.qc:1017
void TeamFlagTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamFlagTouch, 3);
	float t1;
	int p, t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(other.team != other.steam)
	if (E(G->other)->team != E(G->other)->steam)
	{
		// return; // something is fishy, somebody is playing with colors
		return;
	}
	// if(self.cnt == FLAG_CARRIED)
	if (E(G->self)->cnt == G->TRUE_)
	{
		// return; // huh?
		return;
	}
	// if(teamplay == TEAM_CTF_ONEFLAG) {
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// bprint(other.netname);
		QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
		// bprint(" ......... the flag!\n");
		QBUILTIN(qb::bprint, QSTR(62723, " ......... the flag!\n"));
		// centerprint(other, "......... ......... ......... ............\n\n............ ...... ...... ............... ............\n");
		qc::centerprint(G->other.ofs (), QSTR(62724, "......... ......... ......... ............\n\n............ ......"));
		// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
		// other.ctf_flags = other.ctf_flags | CTF_FLAG_FLAG;
		Ent (G->other).set (&qfields::ctf_flags, (float)((int)E(G->other)->ctf_flags | (int)G->TRUE_));
		// other.items = other.items | self.items;
		t0 = QI((float)((int)E(G->other)->items | (int)E(G->self)->items));
		Ent (G->other).set (&qfields::items, QF(t0));
		// other.ctf_flagsince = time;
		Ent (G->other).set (&qfields::ctf_flagsince, G->time);
		// self.cnt = FLAG_CARRIED;
		game::self ().set (&qfields::cnt, G->TRUE_);
		// self.movetype = MOVETYPE_NOCLIP;
		game::self ().set (&qfields::movetype, G->FL_CLIENT_);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.owner = other;
		game::self ().set (&qfields::owner, G->other);
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// while (p != world) {
		for (;;)
		{
			frame.loop (2);
			if (!(p != G->world.ofs ())) break;
			// if(p != other)
			if (p != G->other.ofs ())
			{
				// centerprint(p, "The flag has been taken!\n");
				qc::centerprint(p, QSTR(62725, "The flag has been taken!\n"));
			}
			// p = VR_NextPlayer(p);
			p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
		}
		// }
		// return;
		return;
	}
	// if(teamplay != TEAM_CTF && teamplay != TEAM_CTF_ALT)
	if ((G->teamplay != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (G->teamplay != G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// return; // odd, but ignore it
		return;
	}
	// if(self.team == other.steam) {
	t1 = E(G->other)->steam;
	if (E(G->self)->team == t1)
	{
		// if(self.cnt == FLAG_AT_BASE) {
		if (E(G->self)->cnt == G->cVR_OffHand)
		{
			// if((self.team == TEAM1 && (other.ctf_flags & CTF_FLAG_TEAM2)) ||
			t0 = QI(E(G->self)->team == G->AID_LAVA_NAILS_);
			if (t0)
			{
				t1 = (float)((int)E(G->other)->ctf_flags & (int)G->VR_ATT_DAGGER_);
			}
			t0 = QI(QF(t0) && t1);
			if (!t0)
			{
				// (self.team == TEAM2 && (other.ctf_flags & CTF_FLAG_TEAM1))) {
				t1 = E(G->self)->team == G->VR_GRAB_GRENADE_POUCH_ && (float)((int)E(G->other)->ctf_flags & (int)G->TRUE_);
			}
			if (QF(t0) || t1)
			{
				// bprint(other.netname);
				QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
				// if(other.team == TEAM1)
				if (E(G->other)->team == G->AID_LAVA_NAILS_)
				{
					// bprint(" ........................ the ............ flag!\n"); // blue
					QBUILTIN(qb::bprint, QSTR(62726, " ........................ the ............ flag!\n"));
					// else
					// bprint(" ........................ the ......... flag!\n"); // red
				}
				else
				{
					QBUILTIN(qb::bprint, QSTR(62727, " ........................ the ......... flag!\n"));
					// other.items = other.items - (other.items & (IT_KEY1 | IT_KEY2));
				}
				t0 = QI(E(G->other)->items - (float)((int)E(G->other)->items & (int)393216.0f));
				Ent (G->other).set (&qfields::items, QF(t0));
				// sound(other, CHAN_VOICE, "misc/flagcap.wav", 1, ATTN_NONE);
				qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QSTR(62728, "misc/flagcap.wav"), 1.0f, G->cVR_OffHand);
				// other.frags = other.frags + CTF_CAPTURE_BONUS;
				Ent (G->other).set (&qfields::frags, E(G->other)->frags + G->VR_GRAB_AMMO_POUCH_);
				// p = VR_Player();
				p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
				// while (p != world) {
				for (;;)
				{
					frame.loop (2);
					if (!(p != G->world.ofs ())) break;
					// self = p;
					G->self = Ent (p);
					// if(self.team == other.team && self != other)
					t0 = QI(E(G->self)->team == E(G->other)->team);
					if (QF(t0) && (G->self != G->other))
					{
						// self.frags = self.frags + CTF_TEAM_BONUS;
						game::self ().set (&qfields::frags, E(G->self)->frags + G->MOVETYPE_BOUNCE_);
					}
					// if(self.team != other.team) {
					if (E(G->self)->team != E(G->other)->team)
					{
						// if(self.team == TEAM3)
						if (E(G->self)->team == G->TRUE_)
						{
							// if(other.team == TEAM1)
							if (E(G->other)->team == G->AID_LAVA_NAILS_)
							{
								// centerprint(self, "............ flag was captured!\n");
								qc::centerprint(G->self.ofs (), QSTR(62729, "............ flag was captured!\n"));
								// else
								// centerprint(self, "......... flag was captured!\n");
							}
							else
							{
								qc::centerprint(G->self.ofs (), QSTR(62730, "......... flag was captured!\n"));
								// else
								// centerprint(self, "Your flag was captured!\n");
							}
						}
						else
						{
							qc::centerprint(G->self.ofs (), QSTR(62731, "Your flag was captured!\n"));
							// self.ctf_lasthurtcarrier = -5;
						}
						game::self ().set (&qfields::ctf_lasthurtcarrier, -5.0f);
						// } else if(self.team == other.team) {
					}
					else if (E(G->self)->team == E(G->other)->team)
					{
						// centerprint(self, "Your team captured the flag!\n");
						qc::centerprint(G->self.ofs (), QSTR(62732, "Your team captured the flag!\n"));
						// if(self.ctf_lastreturnedflag + CTF_RETURN_FLAG_ASSIST_TIMEOUT > time) {
						if ((E(G->self)->ctf_lastreturnedflag + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) > G->time)
						{
							// bprint(self.netname);
							QBUILTIN(qb::bprint, E(G->self)->netname.bits ());
							// if(self.team == TEAM1)
							if (E(G->self)->team == G->AID_LAVA_NAILS_)
							{
								// bprint(" gets an assist for returning the ......... flag!\n");
								QBUILTIN(qb::bprint, QSTR(62733, " gets an assist for returning the ......... flag!\n"));
								// else
								// bprint(" gets an assist for returning the ............ flag!\n");
							}
							else
							{
								QBUILTIN(qb::bprint, QSTR(62734, " gets an assist for returning the ............ flag!\n"));
								// self.frags = self.frags + CTF_RETURN_FLAG_ASSIST_BONUS;
							}
							game::self ().set (&qfields::frags, E(G->self)->frags + G->TRUE_);
						}
						// if(self.ctf_lastfraggedcarrier + CTF_FRAG_CARRIER_ASSIST_TIMEOUT > time) {
						if ((E(G->self)->ctf_lastfraggedcarrier + G->QVR_HS_RIGHT_HIP_HOLSTER_) > G->time)
						{
							// bprint(self.netname);
							QBUILTIN(qb::bprint, E(G->self)->netname.bits ());
							// bprint(" gets an assist for fragging the flag carrier!\n");
							QBUILTIN(qb::bprint, QSTR(62735, " gets an assist for fragging the flag carrier!\n"));
							// self.frags = self.frags + CTF_FRAG_CARRIER_ASSIST_BONUS;
							game::self ().set (&qfields::frags, E(G->self)->frags + G->VR_ATT_DAGGER_);
						}
						// self.ctf_flags = self.ctf_flags - (self.ctf_flags &
					}
					// (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
					t0 = QI(E(G->self)->ctf_flags - (float)((int)E(G->self)->ctf_flags & (int)3.0f));
					game::self ().set (&qfields::ctf_flags, QF(t0));
					// p = VR_NextPlayer(p);
					p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
				}
				// }
				// TeamRegenFlags();
				qc::TeamRegenFlags();
				// return;
				return;
			}
			// return; // its at home base already
			return;
		}
		// bprint(other.netname);
		QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
		// if(other.team == TEAM1)
		if (E(G->other)->team == G->AID_LAVA_NAILS_)
		{
			// bprint(" ........................ the ......... flag!\n"); // red
			QBUILTIN(qb::bprint, QSTR(62727, " ........................ the ......... flag!\n"));
			// else
			// bprint(" ........................ the ............ flag!\n"); // blue
		}
		else
		{
			QBUILTIN(qb::bprint, QSTR(62726, " ........................ the ............ flag!\n"));
			// other.frags = other.frags + CTF_RECOVERY_BONUS;
		}
		Ent (G->other).set (&qfields::frags, E(G->other)->frags + G->TRUE_);
		// other.ctf_lastreturnedflag = time;
		Ent (G->other).set (&qfields::ctf_lastreturnedflag, G->time);
		// sound(other, CHAN_ITEM, self.noise1, 1, ATTN_NORM);
		qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise1.bits ()), 1.0f, G->TRUE_);
		// TeamReturnFlag(self);
		qc::TeamReturnFlag(G->self.ofs ());
		// return;
		return;
	}
	// if(other.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2))
	if ((float)((int)E(G->other)->ctf_flags & (int)3.0f) != 0.0f)
	{
		// return;
		return;
	}
	// bprint(other.netname);
	QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
	// if(self.team == TEAM1)
	if (E(G->self)->team == G->AID_LAVA_NAILS_)
	{
		// bprint(" ......... the ......... flag!\n"); // red
		QBUILTIN(qb::bprint, QSTR(62736, " ......... the ......... flag!\n"));
		// else
		// bprint(" ......... the ............ flag!\n"); // blue
	}
	else
	{
		QBUILTIN(qb::bprint, QSTR(62737, " ......... the ............ flag!\n"));
		// other.frags = other.frags + CTF_FLAG_BONUS;
	}
	Ent (G->other).set (&qfields::frags, E(G->other)->frags);
	// if(other.team == TEAM3) {
	if (E(G->other)->team == G->TRUE_)
	{
		// centerprint(other, "......... ......... ......... ............... ............\n\n.................. ...... ...... ......... ............... ............\n");
		qc::centerprint(G->other.ofs (), QSTR(62738, "......... ......... ......... ............... ............\n\n..."));
		// } else {
		// centerprint(other, "......... ......... ......... ............... ............\n\n.................. ...... ............\n");
	}
	else
	{
		qc::centerprint(G->other.ofs (), QSTR(62739, "......... ......... ......... ............... ............\n\n..."));
		// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	}
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	// if(self.team == TEAM1)
	if (E(G->self)->team == G->AID_LAVA_NAILS_)
	{
		// other.ctf_flags = other.ctf_flags | CTF_FLAG_TEAM1;
		Ent (G->other).set (&qfields::ctf_flags, (float)((int)E(G->other)->ctf_flags | (int)G->TRUE_));
		// else
		// other.ctf_flags = other.ctf_flags | CTF_FLAG_TEAM2;
	}
	else
	{
		Ent (G->other).set (&qfields::ctf_flags, (float)((int)E(G->other)->ctf_flags | (int)G->VR_ATT_DAGGER_));
		// other.items = other.items | self.items;
	}
	t0 = QI((float)((int)E(G->other)->items | (int)E(G->self)->items));
	Ent (G->other).set (&qfields::items, QF(t0));
	// other.ctf_flagsince = time;
	Ent (G->other).set (&qfields::ctf_flagsince, G->time);
	// self.cnt = FLAG_CARRIED;
	game::self ().set (&qfields::cnt, G->TRUE_);
	// self.movetype = MOVETYPE_NOCLIP;
	game::self ().set (&qfields::movetype, G->FL_CLIENT_);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.owner = other;
	game::self ().set (&qfields::owner, G->other);
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (p != world)
	for (;;)
	{
		frame.loop (2);
		if (!(p != G->world.ofs ())) break;
		// if(p != other)
		if (p != G->other.ofs ())
		{
			// if(p.steam == self.team)
			if (E(p)->steam == E(G->self)->team)
			{
				// centerprint(p, "Your flag has been taken!\n");
				qc::centerprint(p, QSTR(62740, "Your flag has been taken!\n"));
				// else if(p.steam == other.team)
			}
			else if (E(p)->steam == E(G->other)->team)
			{
				// if(self.team == TEAM1)
				if (E(G->self)->team == G->AID_LAVA_NAILS_)
				{
					// centerprint(p, "Your team has the ......... flag!\n");    // Red Flag
					qc::centerprint(p, QSTR(62741, "Your team has the ......... flag!\n"));
					// else
					// centerprint(p, "Your team has the ............ flag!\n");    // Blue Flag
				}
				else
				{
					qc::centerprint(p, QSTR(62742, "Your team has the ............ flag!\n"));
					// else
					// if(self.team == TEAM1)
				}
			}
			else if (E(G->self)->team == G->AID_LAVA_NAILS_)
			{
				// if(other.steam == TEAM2)
				if (E(G->other)->steam == G->VR_GRAB_GRENADE_POUCH_)
				{
					// centerprint(p, "............ team has the ......... flag!\n"); // Blue has red
					qc::centerprint(p, QSTR(62743, "............ team has the ......... flag!\n"));
					// else // must be team3
					// centerprint(p, "............ team has the ......... flag!\n"); // grey has red
				}
				else
				{
					qc::centerprint(p, QSTR(62743, "............ team has the ......... flag!\n"));
					// else
					// if(other.steam == TEAM1)
				}
			}
			else if (E(G->other)->steam == G->AID_LAVA_NAILS_)
			{
				// centerprint(p, "......... team has the ............ flag!\n"); // red has blue
				qc::centerprint(p, QSTR(62744, "......... team has the ............ flag!\n"));
				// else // must be team3
				// centerprint(p, "............ team has the ............ flag!\n");// grey has blue
			}
			else
			{
				qc::centerprint(p, QSTR(62745, "............ team has the ............ flag!\n"));
				// p = VR_NextPlayer(p);
			}
		}
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// };
}

// rogue_teamplay.qc:1222
void TeamFlagBaseTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamFlagBaseTouch, 3);
	float t2 = F(86377); // (read before written on a path: the VM's slot)
	float t1;
	int p, f, t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(other.team != other.steam)
	t1 = E(G->other)->steam;
	if (E(G->other)->team != t1)
	{
		// return; // something is fishy, somebody is playing with colors
		return;
	}
	// if(teamplay == TEAM_CTF_ONEFLAG) {
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// if(((self.team == TEAM1 && other.steam == TEAM2) ||
		t0 = QI(E(G->self)->team == G->AID_LAVA_NAILS_);
		if (t0)
		{
			t1 = E(G->other)->steam == G->VR_GRAB_GRENADE_POUCH_;
		}
		t0 = QI(QF(t0) && t1);
		if (!t0)
		{
			// (self.team == TEAM2 && other.steam == TEAM1)) &&
			t1 = E(G->self)->team == G->VR_GRAB_GRENADE_POUCH_;
			if (QI(t1))
			{
				t2 = E(G->other)->steam == G->AID_LAVA_NAILS_;
			}
			t1 = t1 && t2;
		}
		t0 = QI(QF(t0) || t1);
		if (t0)
		{
			// (other.ctf_flags & CTF_FLAG_FLAG)) {
			t1 = (float)((int)E(G->other)->ctf_flags & (int)G->TRUE_);
		}
		if (QF(t0) && t1)
		{
			// bprint(other.netname);
			QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
			// bprint(" ........................ the flag!\n"); // blue
			QBUILTIN(qb::bprint, QSTR(62746, " ........................ the flag!\n"));
			// other.items = other.items - (other.items & (IT_KEY1 | IT_KEY2));
			t0 = QI(E(G->other)->items - (float)((int)E(G->other)->items & (int)393216.0f));
			Ent (G->other).set (&qfields::items, QF(t0));
			// sound(other, CHAN_VOICE, "misc/flagcap.wav", 1, ATTN_NONE);
			qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QSTR(62728, "misc/flagcap.wav"), 1.0f, G->cVR_OffHand);
			// other.frags = other.frags + CTF_CAPTURE_BONUS;
			Ent (G->other).set (&qfields::frags, E(G->other)->frags + G->VR_GRAB_AMMO_POUCH_);
			// p = VR_Player();
			p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
			// while (p != world) {
			for (;;)
			{
				frame.loop (2);
				if (!(p != G->world.ofs ())) break;
				// self = p;
				G->self = Ent (p);
				// if(self.team == other.team && self != other)
				t0 = QI(E(G->self)->team == E(G->other)->team);
				if (QF(t0) && (G->self != G->other))
				{
					// self.frags = self.frags + CTF_TEAM_BONUS;
					game::self ().set (&qfields::frags, E(G->self)->frags + G->MOVETYPE_BOUNCE_);
				}
				// if(self.team != other.team) {
				if (E(G->self)->team != E(G->other)->team)
				{
					// self.ctf_lasthurtcarrier = -5;
					game::self ().set (&qfields::ctf_lasthurtcarrier, -5.0f);
					// } else if(self.team == other.team) {
				}
				else if (E(G->self)->team == E(G->other)->team)
				{
					// if(self.ctf_lastfraggedcarrier + CTF_FRAG_CARRIER_ASSIST_TIMEOUT > time) {
					if ((E(G->self)->ctf_lastfraggedcarrier + G->QVR_HS_RIGHT_HIP_HOLSTER_) > G->time)
					{
						// bprint(self.netname);
						QBUILTIN(qb::bprint, E(G->self)->netname.bits ());
						// bprint(" gets an assist for fragging the flag carrier!\n");
						QBUILTIN(qb::bprint, QSTR(62735, " gets an assist for fragging the flag carrier!\n"));
						// self.frags = self.frags + CTF_FRAG_CARRIER_ASSIST_BONUS;
						game::self ().set (&qfields::frags, E(G->self)->frags + G->VR_ATT_DAGGER_);
					}
					// self.ctf_flags = self.ctf_flags - (self.ctf_flags & CTF_FLAG_FLAG);
				}
				t0 = QI(E(G->self)->ctf_flags - (float)((int)E(G->self)->ctf_flags & (int)G->TRUE_));
				game::self ().set (&qfields::ctf_flags, QF(t0));
				// p = VR_NextPlayer(p);
				p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
			}
			// }
			// TeamRegenFlags();
			qc::TeamRegenFlags();
			// return;
			return;
		}
		// if(teamplay != TEAM_CTF_ALT || other.steam != TEAM3)
	}
	t0 = QI(G->teamplay != G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (!t0)
	{
		t1 = E(G->other)->steam != G->TRUE_;
	}
	if (QF(t0) || t1)
	{
		// return;
		return;
	}
	// if(((other.ctf_flags & CTF_FLAG_TEAM1) && (self.team == TEAM2)) ||
	t0 = QI((float)((int)E(G->other)->ctf_flags & (int)G->TRUE_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->team == G->VR_GRAB_GRENADE_POUCH_;
	}
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		// ((other.ctf_flags & CTF_FLAG_TEAM2) && (self.team == TEAM1))) {
		t1 = (float)((int)E(G->other)->ctf_flags & (int)G->VR_ATT_DAGGER_);
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(G->self)->team == G->AID_LAVA_NAILS_;
		}
		t1 = t1 && t2;
	}
	if (QF(t0) || t1)
	{
		// bprint(other.netname);
		QBUILTIN(qb::bprint, E(G->other)->netname.bits ());
		// if(self.team == TEAM1)
		if (E(G->self)->team == G->AID_LAVA_NAILS_)
		{
			// bprint(" ........................ the ............ flag!\n"); // blue
			QBUILTIN(qb::bprint, QSTR(62726, " ........................ the ............ flag!\n"));
			// else
			// bprint(" ........................ the ......... flag!\n"); // red
		}
		else
		{
			QBUILTIN(qb::bprint, QSTR(62727, " ........................ the ......... flag!\n"));
			// other.items = other.items - (other.items & (IT_KEY1 | IT_KEY2));
		}
		t0 = QI(E(G->other)->items - (float)((int)E(G->other)->items & (int)393216.0f));
		Ent (G->other).set (&qfields::items, QF(t0));
		// sound(other, CHAN_VOICE, "misc/flagcap.wav", 1, ATTN_NONE);
		qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QSTR(62728, "misc/flagcap.wav"), 1.0f, G->cVR_OffHand);
		// other.frags = other.frags + CTF_ALT_CAPTURE_BONUS;
		Ent (G->other).set (&qfields::frags, E(G->other)->frags + G->FL_CLIENT_);
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// while (p != world) {
		for (;;)
		{
			frame.loop (2);
			if (!(p != G->world.ofs ())) break;
			// self = p;
			G->self = Ent (p);
			// if(self.team == other.team && self != other)
			t0 = QI(E(G->self)->team == E(G->other)->team);
			if (QF(t0) && (G->self != G->other))
			{
				// self.frags = self.frags + CTF_ALT_TEAM_BONUS;
				game::self ().set (&qfields::frags, E(G->self)->frags + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			}
			// if(self.team != other.team) {
			if (E(G->self)->team != E(G->other)->team)
			{
				// if((other.ctf_flags & CTF_FLAG_TEAM1) && self.team == TEAM1)
				t0 = QI((float)((int)E(G->other)->ctf_flags & (int)G->TRUE_));
				t1 = QF(t0) != 0.0f;
				if (QI(t1))
				{
					t1 = E(G->self)->team == G->AID_LAVA_NAILS_;
				}
				if (QF(t0) && t1)
				{
					// centerprint(self, "Your flag was captured!\n");
					qc::centerprint(G->self.ofs (), QSTR(62731, "Your flag was captured!\n"));
					// else if((other.ctf_flags & CTF_FLAG_TEAM2) && self.team == TEAM2)
				}
				else
				{
					t0 = QI((float)((int)E(G->other)->ctf_flags & (int)G->VR_ATT_DAGGER_));
					t1 = QF(t0) != 0.0f;
					if (QI(t1))
					{
						t1 = E(G->self)->team == G->VR_GRAB_GRENADE_POUCH_;
					}
					if (QF(t0) && t1)
					{
						// centerprint(self, "The enemy flag was captured!\n");
						qc::centerprint(G->self.ofs (), QSTR(62747, "The enemy flag was captured!\n"));
					}
					// self.ctf_lasthurtcarrier = -5;
				}
				game::self ().set (&qfields::ctf_lasthurtcarrier, -5.0f);
				// } else if(self.team == other.team) {
			}
			else if (E(G->self)->team == E(G->other)->team)
			{
				// centerprint(self, "Your team captured the flag!\n");
				qc::centerprint(G->self.ofs (), QSTR(62732, "Your team captured the flag!\n"));
			}
			// p = VR_NextPlayer(p);
			p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
		}
		// }
		// if(other.ctf_flags & CTF_FLAG_TEAM1) {
		if ((float)((int)E(G->other)->ctf_flags & (int)G->TRUE_) != 0.0f)
		{
			// f = find(world, classname, "item_flag_team1");
			f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62699, "item_flag_team1"));
			// if(f != world)
			if (f != G->world.ofs ())
			{
				// RegenFlag(f);
				qc::RegenFlag(f);
			}
			// } else { // must be flag2
			// f = find(world, classname, "item_flag_team2");
		}
		else
		{
			f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62700, "item_flag_team2"));
			// if(f != world)
			if (f != G->world.ofs ())
			{
				// RegenFlag(f);
				qc::RegenFlag(f);
			}
			// other.ctf_flags = other.ctf_flags - (other.ctf_flags &
		}
		// (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
		t0 = QI(E(G->other)->ctf_flags - (float)((int)E(G->other)->ctf_flags & (int)3.0f));
		Ent (G->other).set (&qfields::ctf_flags, QF(t0));
		// return;
		return;
	}
	// };
}

// rogue_teamplay.qc:1332
void TeamFlagThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamFlagThink, 6);
	const Ent self = game::self ();
	float t3 = F(86377); // (read before written on a path: the VM's slot)
	float f, t1;
	int e, t2;
	glm::vec3 v, v0;
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if(self.cnt == FLAG_AT_BASE)
	if (self->cnt == G->cVR_OffHand)
	{
		// return; // just sitting around waiting to be picked up
		return;
	}
	// if(self.cnt == FLAG_DROPPED) {
	if (self->cnt == G->VR_ATT_DAGGER_)
	{
		// if(time - self.super_time > CTF_FLAG_RETURN_TIME)
		if ((G->time - self->super_time) > G->IID_ANTIGRAV_)
		{
			// TeamReturnFlag(self);
			qc::TeamReturnFlag(G->self.ofs ());
		}
		// return;
		return;
	}
	// if(self.cnt != FLAG_CARRIED)
	if (self->cnt != G->TRUE_)
	{
		// objerror("Flag in invalid state\n");
		QBUILTIN(qb::objerror, QSTR(62748, "Flag in invalid state\n"));
	}
	// e = self.owner;
	e = self->owner.ofs ();
	// if(e.classname != "player" || e.deadflag) {
	t2 = QI(E(e)->deadflag);
	if (QCPP_SNE(E(e)->classname, QSTR(53483, "player")) || QF(t2))
	{
		// TeamDropFlag(self);
		qc::TeamDropFlag(G->self.ofs ());
		// return;
		return;
	}
	// if(teamplay == TEAM_CTF_ONEFLAG && !(e.ctf_flags & CTF_FLAG_FLAG)) {
	t1 = G->teamplay == G->AID_LAVA_NAILS_;
	if (QI(t1))
	{
		t2 = QI(!(float)((int)E(e)->ctf_flags & (int)G->TRUE_));
	}
	if (t1 && QF(t2))
	{
		// TeamDropFlag(self);
		qc::TeamDropFlag(G->self.ofs ());
		// return;
		return;
	}
	// if((!(e.ctf_flags & CTF_FLAG_TEAM1) && self.team == TEAM1) ||
	t1 = !(float)((int)E(e)->ctf_flags & (int)G->TRUE_);
	if (QI(t1))
	{
		t2 = QI(self->team == G->AID_LAVA_NAILS_);
	}
	t1 = t1 && QF(t2);
	if (!QI(t1))
	{
		// (!(e.ctf_flags & CTF_FLAG_TEAM2) && self.team == TEAM2)) {
		t2 = QI(!(float)((int)E(e)->ctf_flags & (int)G->VR_ATT_DAGGER_));
		if (t2)
		{
			t3 = self->team == G->VR_GRAB_GRENADE_POUCH_;
		}
		t2 = QI(QF(t2) && t3);
	}
	if (t1 || QF(t2))
	{
		// TeamDropFlag(self);
		qc::TeamDropFlag(G->self.ofs ());
		// return;
		return;
	}
	// makevectors(e.angles);
	QBUILTIN(qb::makevectors, E(e)->angles);
	// v = v_forward;
	v = G->v_forward;
	// v_z = (-1) * v_z; // reverse z component
	v.z = -1.0f * v.z;
	// f = 14;
	f = 14.0f;
	// if(self.owner.frame >= 29 && self.owner.frame <= 40) {
	t1 = E(self->owner)->frame >= 29.0f;
	if (QI(t1))
	{
		t2 = QI(E(self->owner)->frame <= 40.0f);
	}
	if (t1 && QF(t2))
	{
		// if(self.owner.frame >= 29 && self.owner.frame <= 34) { //axpain
		t1 = E(self->owner)->frame >= 29.0f;
		if (QI(t1))
		{
			t2 = QI(E(self->owner)->frame <= 34.0f);
		}
		if (t1 && QF(t2))
		{
			// if      (self.owner.frame == 29) f = f + 2;
			switch (qcpp_case(E(self->owner)->frame))
			{
			case 29:
				f = f + 2.0f;
				// else if(self.owner.frame == 30) f = f + 8;
				break;
			case 30:
				f = f + 8.0f;
				// else if(self.owner.frame == 31) f = f + 12;
				break;
			case 31:
				f = f + 12.0f;
				// else if(self.owner.frame == 32) f = f + 11;
				break;
			case 32:
				f = f + 11.0f;
				// else if(self.owner.frame == 33) f = f + 10;
				break;
			case 33:
				f = f + 10.0f;
				// else if(self.owner.frame == 34) f = f + 4;
				break;
			case 34:
				f = f + 4.0f;
				break;
			}
			// } else if(self.owner.frame >= 35 && self.owner.frame <= 40) { // pain
		}
		else
		{
			t1 = E(self->owner)->frame >= 35.0f;
			if (QI(t1))
			{
				t2 = QI(E(self->owner)->frame <= 40.0f);
			}
			if (t1 && QF(t2))
			{
				// if      (self.owner.frame == 35) f = f + 2;
				switch (qcpp_case(E(self->owner)->frame))
				{
				case 35:
					f = f + 2.0f;
					// else if(self.owner.frame == 36) f = f + 10;
					break;
				case 36:
					f = f + 10.0f;
					// else if(self.owner.frame == 37) f = f + 10;
					break;
				case 37:
					f = f + 10.0f;
					// else if(self.owner.frame == 38) f = f + 8;
					break;
				case 38:
					f = f + 8.0f;
					// else if(self.owner.frame == 39) f = f + 4;
					break;
				case 39:
					f = f + 4.0f;
					// else if(self.owner.frame == 40) f = f + 2;
					break;
				case 40:
					f = f + 2.0f;
					break;
				}
				// } else if(self.owner.frame >= 103 && self.owner.frame <= 118) {
			}
		}
	}
	else
	{
		t1 = E(self->owner)->frame >= 103.0f;
		if (QI(t1))
		{
			t2 = QI(E(self->owner)->frame <= 118.0f);
		}
		if (t1 && QF(t2))
		{
			// if      (self.owner.frame >= 103 && self.owner.frame <= 104) f = f + 6;  //nailattack
			t1 = E(self->owner)->frame >= 103.0f;
			if (QI(t1))
			{
				t2 = QI(E(self->owner)->frame <= 104.0f);
			}
			if (t1 && QF(t2))
			{
				f = f + 6.0f;
				// else if(self.owner.frame >= 105 && self.owner.frame <= 106) f = f + 6;  //light
			}
			else
			{
				t1 = E(self->owner)->frame >= 105.0f;
				if (QI(t1))
				{
					t2 = QI(E(self->owner)->frame <= 106.0f);
				}
				if (t1 && QF(t2))
				{
					f = f + 6.0f;
					// else if(self.owner.frame >= 107 && self.owner.frame <= 112) f = f + 7;  //rocketattack
				}
				else
				{
					t1 = E(self->owner)->frame >= 107.0f;
					if (QI(t1))
					{
						t2 = QI(E(self->owner)->frame <= 112.0f);
					}
					if (t1 && QF(t2))
					{
						f = f + 7.0f;
						// else if(self.owner.frame >= 112 && self.owner.frame <= 118) f = f + 7;  //shotattack
					}
					else
					{
						t1 = E(self->owner)->frame >= 112.0f;
						if (QI(t1))
						{
							t2 = QI(E(self->owner)->frame <= 118.0f);
						}
						if (t1 && QF(t2))
						{
							f = f + 7.0f;
						}
						// self.origin = e.origin + '0 0 -16' - f*v + v_right * 22;
					}
				}
			}
		}
	}
	v0 = (E(e)->origin + glm::vec3(0.0f, 0.0f, -16.0f)) - (f * v);
	self.set (&qfields::origin, v0 + (G->v_right * 22.0f));
	// self.angles = e.angles + '0 0 -45';
	self.set (&qfields::angles, E(e)->angles + glm::vec3(0.0f, 0.0f, -45.0f));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// rogue_teamplay.qc:1550
void place_flag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::place_flag, 32);
	const Ent self = game::self ();
	int t0;
	// self.mdl = self.model;        // so it can be restored on respawn
	self.set (&qfields::mdl, self->model);
	// self.flags = FL_ITEM;        // make extra wide
	self.set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.origin_z = self.origin_z + 6;
	QSETF(G->self, fld::origin_z, 392932, self->origin.z + 6.0f);
	// self.think = TeamFlagThink;
	self.set (&qfields::think, G->TeamFlagThink);
	// self.touch = TeamFlagTouch;
	self.set (&qfields::touch, G->TeamFlagTouch);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.cnt = FLAG_AT_BASE;
	self.set (&qfields::cnt, 0.0f);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.effects = self.effects | EF_DIMLIGHT;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->FL_CLIENT_));
	// if(!droptofloor()) {
	t0 = QI(QBUILTINF(qb::droptofloor));
	if (!t0)
	{
		// dprint("Flag fell out of level at ");
		QBUILTIN(qb::dprint, QSTR(62777, "Flag fell out of level at "));
		// dprint(vtos(self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, self->origin));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.oldorigin = self.origin; // save for flag return
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// rogue_teamplay.qc:1574
void place_flagbase (int flg, int cname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::place_flagbase, 2);
	int oself, t0;
	// teamplay = cvar_hget(cvarh_teamplay);
	G->teamplay = qbi::cvar_hget(G->cvarh_teamplay);
	// oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// self.classname = cname;
	game::self ().set (&qfields::classname, game::Str (cname));
	// setorigin(self, flg.origin);
	QBUILTIN(qb::setorigin, G->self, E(flg)->origin);
	// self.angles = flg.angles;
	game::self ().set (&qfields::angles, E(flg)->angles);
	// precache_model("progs/ctfbase.mdl");
	QBUILTIN(qb::precache_model, QSTR(53459, "progs/ctfbase.mdl"));
	// setmodel(self, "progs/ctfbase.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53459, "progs/ctfbase.mdl"));
	// self.skin = flg.skin;
	game::self ().set (&qfields::skin, E(flg)->skin);
	// self.team = flg.team;
	game::self ().set (&qfields::team, E(flg)->team);
	// setsize(self, '-8 -8 0', '8 8 8');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, 0.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.flags = FL_ITEM;        // make extra wide
	game::self ().set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// self.movetype = MOVETYPE_TOSS;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.origin_z = self.origin_z + 6;
	QSETF(G->self, fld::origin_z, 393005, E(G->self)->origin.z + 6.0f);
	// if(teamplay == TEAM_CTF_ONEFLAG || teamplay == TEAM_CTF_ALT) {
	if ((G->teamplay == G->AID_LAVA_NAILS_) || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// self.solid = SOLID_TRIGGER;
		game::self ().set (&qfields::solid, G->TRUE_);
		// self.touch = TeamFlagBaseTouch;
		game::self ().set (&qfields::touch, G->TeamFlagBaseTouch);
		// } else
		// self.solid = SOLID_NOT;
	}
	else
	{
		game::self ().set (&qfields::solid, 0.0f);
		// if(!droptofloor()) {
	}
	t0 = QI(QBUILTINF(qb::droptofloor));
	if (!t0)
	{
		// dprint("Flagbase fell out of level at ");
		QBUILTIN(qb::dprint, QSTR(62778, "Flagbase fell out of level at "));
		// dprint(vtos(self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// self = oself;
		G->self = Ent (oself);
		// return;
		return;
	}
	// self = oself;
	G->self = Ent (oself);
	// };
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
	const FnFrame frame (fnum::item_flag_team1, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/ctfbase.mdl", "progs/ctfmodel.mdl", "sound/misc/flagcap.wav", "sound/misc/flagret.wav") && VR_Has4("sound/misc/flagtk.wa
	t0 = qc::VR_Has4(QSTR(53459, "progs/ctfbase.mdl"), QSTR(53460, "progs/ctfmodel.mdl"), QSTR(53461, "sound/misc/flagcap.wav"), QSTR(53462, "sound/misc/flagret.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53463, "sound/misc/flagtk.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// if(!deathmatch) {
	if (!QI(G->deathmatch))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// teamplay = cvar_hget(cvarh_teamplay);
	G->teamplay = qbi::cvar_hget(G->cvarh_teamplay);
	// if(teamplay == TEAM_CTF_ONEFLAG) {
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// precache_sound("misc/flagtk.wav");        // flag taken
		QBUILTIN(qb::precache_sound, QSTR(62779, "misc/flagtk.wav"));
		// precache_sound("misc/flagcap.wav");    // flag capture
		QBUILTIN(qb::precache_sound, QSTR(62728, "misc/flagcap.wav"));
		// self.skin = 0;
		self.set (&qfields::skin, 0.0f);
		// self.team = TEAM1;
		self.set (&qfields::team, G->AID_LAVA_NAILS_);
		// place_flagbase(self, "item_flagbase_team1");
		qc::place_flagbase(G->self.ofs (), QSTR(62780, "item_flagbase_team1"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ALT) {
	if ((G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// self.team = TEAM1;
		self.set (&qfields::team, G->AID_LAVA_NAILS_);
		// self.items = IT_KEY2;
		self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
		// precache_model("progs/ctfmodel.mdl");
		QBUILTIN(qb::precache_model, QSTR(53460, "progs/ctfmodel.mdl"));
		// setmodel(self, "progs/ctfmodel.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53460, "progs/ctfmodel.mdl"));
		// self.skin = 0;
		self.set (&qfields::skin, 0.0f);
		// precache_sound("misc/flagtk.wav");        // flag taken
		QBUILTIN(qb::precache_sound, QSTR(62779, "misc/flagtk.wav"));
		// precache_sound("misc/flagcap.wav");    // flag capture
		QBUILTIN(qb::precache_sound, QSTR(62728, "misc/flagcap.wav"));
		// precache_sound("misc/flagret.wav");    // flag return
		QBUILTIN(qb::precache_sound, QSTR(62781, "misc/flagret.wav"));
		// self.noise = "misc/flagtk.wav";
		self.set (&qfields::noise, game::Str (QSTR(62779, "misc/flagtk.wav")));
		// self.noise1 = "misc/flagret.wav";
		self.set (&qfields::noise1, game::Str (QSTR(62781, "misc/flagret.wav")));
		// setsize(self, '-16 -16 0', '16 16 74');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 74.0f));
		// self.nextthink = time + 0.2;    // items start after other solids
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		// self.think = place_flag;
		self.set (&qfields::think, G->place_flag);
		// place_flagbase(self, "item_flagbase_team1");
		qc::place_flagbase(G->self.ofs (), QSTR(62780, "item_flagbase_team1"));
		// };
		return;
	}
	// remove(self); // not teamplay or deathmatch
	QBUILTIN(qb::remove, G->self);
	// };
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
	const FnFrame frame (fnum::item_flag_team2, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/ctfbase.mdl", "progs/ctfmodel.mdl", "sound/misc/flagcap.wav", "sound/misc/flagret.wav") && VR_Has4("sound/misc/flagtk.wa
	t0 = qc::VR_Has4(QSTR(53459, "progs/ctfbase.mdl"), QSTR(53460, "progs/ctfmodel.mdl"), QSTR(53461, "sound/misc/flagcap.wav"), QSTR(53462, "sound/misc/flagret.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53463, "sound/misc/flagtk.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// if(!deathmatch) {
	if (!QI(G->deathmatch))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// teamplay = cvar_hget(cvarh_teamplay);
	G->teamplay = qbi::cvar_hget(G->cvarh_teamplay);
	// if(teamplay == TEAM_CTF_ONEFLAG) {
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// precache_sound("misc/flagtk.wav");        // flag taken
		QBUILTIN(qb::precache_sound, QSTR(62779, "misc/flagtk.wav"));
		// precache_sound("misc/flagcap.wav");    // flag capture
		QBUILTIN(qb::precache_sound, QSTR(62728, "misc/flagcap.wav"));
		// self.team = TEAM2;
		self.set (&qfields::team, G->VR_GRAB_GRENADE_POUCH_);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
		// place_flagbase(self, "item_flagbase_team2");
		qc::place_flagbase(G->self.ofs (), QSTR(62782, "item_flagbase_team2"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ALT) {
	if ((G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// self.team = TEAM2;
		self.set (&qfields::team, G->VR_GRAB_GRENADE_POUCH_);
		// self.items = IT_KEY1;
		self.set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		// precache_model("progs/ctfmodel.mdl");
		QBUILTIN(qb::precache_model, QSTR(53460, "progs/ctfmodel.mdl"));
		// setmodel(self, "progs/ctfmodel.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53460, "progs/ctfmodel.mdl"));
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
		// precache_sound("misc/flagtk.wav");        // flag taken
		QBUILTIN(qb::precache_sound, QSTR(62779, "misc/flagtk.wav"));
		// precache_sound("misc/flagcap.wav");    // flag capture
		QBUILTIN(qb::precache_sound, QSTR(62728, "misc/flagcap.wav"));
		// precache_sound("misc/flagret.wav");    // flag return
		QBUILTIN(qb::precache_sound, QSTR(62781, "misc/flagret.wav"));
		// self.noise = "misc/flagtk.wav";
		self.set (&qfields::noise, game::Str (QSTR(62779, "misc/flagtk.wav")));
		// self.noise1 = "misc/flagret.wav";
		self.set (&qfields::noise1, game::Str (QSTR(62781, "misc/flagret.wav")));
		// setsize(self, '-16 -16 0', '16 16 74');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 74.0f));
		// self.nextthink = time + 0.2;    // items start after other solids
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		// self.think = place_flag;
		self.set (&qfields::think, G->place_flag);
		// place_flagbase(self, "item_flagbase_team2");
		qc::place_flagbase(G->self.ofs (), QSTR(62782, "item_flagbase_team2"));
		// };
		return;
	}
	// remove(self); // not teamplay or deathmatch
	QBUILTIN(qb::remove, G->self);
	// };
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
	const FnFrame frame (fnum::item_flag, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/ctfbase.mdl", "progs/ctfmodel.mdl", "progs/flag.mdl", "sound/misc/flagcap.wav") && VR_Has4("sound/misc/flagret.wav", "so
	t0 = qc::VR_Has4(QSTR(53459, "progs/ctfbase.mdl"), QSTR(53460, "progs/ctfmodel.mdl"), QSTR(62783, "progs/flag.mdl"), QSTR(53461, "sound/misc/flagcap.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(53462, "sound/misc/flagret.wav"), QSTR(53463, "sound/misc/flagtk.wav"), QSTR(53425, ""), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// if(cvar_hget(cvarh_teamplay) != TEAM_CTF_ONEFLAG) {
	if (qbi::cvar_hget(G->cvarh_teamplay) != G->AID_LAVA_NAILS_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.team = 0; // no team
	self.set (&qfields::team, 0.0f);
	// self.items = IT_KEY1 | IT_KEY2;
	self.set (&qfields::items, 393216.0f);
	// precache_model("progs/ctfmodel.mdl");        // PGM 01/18/97
	QBUILTIN(qb::precache_model, QSTR(53460, "progs/ctfmodel.mdl"));
	// setmodel(self, "progs/ctfmodel.mdl");    // PGM 01/18/97
	QBUILTIN(qb::setmodel, G->self, QSTR(53460, "progs/ctfmodel.mdl"));
	// self.skin = 2;
	self.set (&qfields::skin, 2.0f);
	// precache_sound("misc/flagtk.wav");        // flag taken
	QBUILTIN(qb::precache_sound, QSTR(62779, "misc/flagtk.wav"));
	// precache_sound("misc/flagcap.wav");    // flag capture
	QBUILTIN(qb::precache_sound, QSTR(62728, "misc/flagcap.wav"));
	// precache_sound("misc/flagret.wav");    // flag return
	QBUILTIN(qb::precache_sound, QSTR(62781, "misc/flagret.wav"));
	// self.noise = "misc/flagtk.wav";
	self.set (&qfields::noise, game::Str (QSTR(62779, "misc/flagtk.wav")));
	// self.noise1 = "misc/flagret.wav";
	self.set (&qfields::noise1, game::Str (QSTR(62781, "misc/flagret.wav")));
	// setsize(self, '-16 -16 0', '16 16 74');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 74.0f));
	// self.nextthink = time + 0.2;    // items start after other solids
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// self.think = place_flag;
	self.set (&qfields::think, G->place_flag);
	// place_flagbase(self, "item_flagbase");
	qc::place_flagbase(G->self.ofs (), QSTR(62784, "item_flagbase"));
	// };
}

/*QUAKED info_player_team1 (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for CTF games team 1.
*/
// rogue_teamplay.qc:1747
void info_player_team1 ()
{
	const FnFrame frame (fnum::info_player_team1, 1);
	// };
}

/*QUAKED info_player_team2 (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for CTF games team 2.
*/
// rogue_teamplay.qc:1755
void info_player_team2 ()
{
	const FnFrame frame (fnum::info_player_team2, 1);
	// };
}

// rogue_teamplay.qc:1760
void TeamSetUpdate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamSetUpdate, 2);
	// nextteamupdtime = time + CTF_UPDATE_TIME;
	G->nextteamupdtime = G->time + G->TOOCLOSE_CHARMER_DISTANCE_;
	// };
}

// rogue_teamplay.qc:1765
void TeamCheckUpdate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeamCheckUpdate, 6);
	float total1, total2, total3, t0;
	int p, s, ts1, ts2, ts3;
	// if(nextteamupdtime > time || teamplay < 1 || !deathmatch)
	t0 = (G->nextteamupdtime > G->time) || (G->teamplay < 1.0f);
	if (t0 || (!G->deathmatch))
	{
		// return;
		return;
	}
	// TeamSetUpdate();
	qc::TeamSetUpdate();
	// total1 = total2 = total3 = 0;
	total3 = 0.0f;
	total2 = 0.0f;
	total1 = 0.0f;
	// ts1 = GetCTFTeam(TEAM1);
	ts1 = qc::GetCTFTeam(G->AID_LAVA_NAILS_);
	// ts2 = GetCTFTeam(TEAM2);
	ts2 = qc::GetCTFTeam(G->VR_GRAB_GRENADE_POUCH_);
	// ts3 = GetCTFTeam(TEAM3);
	ts3 = qc::GetCTFTeam(G->TRUE_);
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ALT || teamplay == TEAM_CTF_ONEFLAG) {
	t0 = (G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (t0 || (G->teamplay == G->AID_LAVA_NAILS_))
	{
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// while (p != world) {
		for (;;)
		{
			frame.loop (2);
			if (!(p != G->world.ofs ())) break;
			// if(p.steam == TEAM1)
			if (E(p)->steam == G->AID_LAVA_NAILS_)
			{
				// total1 = total1 + p.frags;
				total1 = total1 + E(p)->frags;
				// else if(p.steam == TEAM2)
			}
			else if (E(p)->steam == G->VR_GRAB_GRENADE_POUCH_)
			{
				// total2 = total2 + p.frags;
				total2 = total2 + E(p)->frags;
				// else if(p.steam == TEAM3)
			}
			else if (E(p)->steam == G->TRUE_)
			{
				// total3 = total3 + p.frags;
				total3 = total3 + E(p)->frags;
			}
			// p = VR_NextPlayer(p);
			p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
		}
		// }
		// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ONEFLAG) {
		if ((G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->AID_LAVA_NAILS_))
		{
			// if(total1 > total2) {
			if (total1 > total2)
			{
				// bprint(ts1);
				QBUILTIN(qb::bprint, ts1);
				// bprint(" team is leading by ");
				QBUILTIN(qb::bprint, QSTR(62785, " team is leading by "));
				// s = ftos(total1 - total2);
				s = QBUILTINI(qb::ftos, total1 - total2);
				// bprint(s);
				QBUILTIN(qb::bprint, s);
				// bprint(" points!\n");
				QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
				// } else if(total1 < total2) {
				goto s393510;
			}
			if (total1 < total2)
			{
				// bprint(ts2);
				QBUILTIN(qb::bprint, ts2);
				// bprint(" team is leading by ");
				QBUILTIN(qb::bprint, QSTR(62785, " team is leading by "));
				// s = ftos(total2 - total1);
				s = QBUILTINI(qb::ftos, total2 - total1);
				// bprint(s);
				QBUILTIN(qb::bprint, s);
				// bprint(" points!\n");
				QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
				// } else {
				goto s393510;
			}
			// bprint(ts1);
			QBUILTIN(qb::bprint, ts1);
			// bprint(" and ");
			QBUILTIN(qb::bprint, QSTR(62787, " and "));
			// bprint(ts2);
			QBUILTIN(qb::bprint, ts2);
			// bprint(" teams are tied with ");
			QBUILTIN(qb::bprint, QSTR(62788, " teams are tied with "));
			// s = ftos(total1);
			s = QBUILTINI(qb::ftos, total1);
			// bprint(s);
			QBUILTIN(qb::bprint, s);
			// bprint(" points!\n");
			QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
			// };
			return;
		}
		// } else if(teamplay == TEAM_CTF_ALT) {
		if (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// if(total1 > total2 && total1 > total3) {
			if ((total1 > total2) && (total1 > total3))
			{
				// bprint(ts1);
				QBUILTIN(qb::bprint, ts1);
				// bprint(" team is leading by ");
				QBUILTIN(qb::bprint, QSTR(62785, " team is leading by "));
				// if(total2 > total3)
				if (total2 > total3)
				{
					// s = ftos(total1 - total2);
					s = QBUILTINI(qb::ftos, total1 - total2);
					// else
					// s = ftos(total1 - total3);
				}
				else
				{
					s = QBUILTINI(qb::ftos, total1 - total3);
					// bprint(s);
				}
				QBUILTIN(qb::bprint, s);
				// bprint(" points!\n");
				QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
				// };
				return;
			}
			// } else if(total2 > total1 && total2 > total3) {
			if ((total2 > total1) && (total2 > total3))
			{
				// bprint(ts2);
				QBUILTIN(qb::bprint, ts2);
				// bprint(" team is leading by ");
				QBUILTIN(qb::bprint, QSTR(62785, " team is leading by "));
				// if(total1 > total3)
				if (total1 > total3)
				{
					// s = ftos(total2 - total1);
					s = QBUILTINI(qb::ftos, total2 - total1);
					// else
					// s = ftos(total2 - total3);
				}
				else
				{
					s = QBUILTINI(qb::ftos, total2 - total3);
					// bprint(s);
				}
				QBUILTIN(qb::bprint, s);
				// bprint(" points!\n");
				QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
				// };
				return;
			}
			// } else if(total3 > total1 && total3 > total2) {
			if ((total3 > total1) && (total3 > total2))
			{
				// bprint(ts3);
				QBUILTIN(qb::bprint, ts3);
				// bprint(" team is leading by ");
				QBUILTIN(qb::bprint, QSTR(62785, " team is leading by "));
				// if(total1 > total2)
				if (total1 > total2)
				{
					// s = ftos(total3 - total1);
					s = QBUILTINI(qb::ftos, total3 - total1);
					// else
					// s = ftos(total3 - total2);
				}
				else
				{
					s = QBUILTINI(qb::ftos, total3 - total2);
					// bprint(s);
				}
				QBUILTIN(qb::bprint, s);
				// bprint(" points!\n");
				QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
				// };
				return;
			}
			// } else if(total1 == total2) {
			if (total1 == total2)
			{
				// bprint(ts1);
				QBUILTIN(qb::bprint, ts1);
				// bprint(" and ");
				QBUILTIN(qb::bprint, QSTR(62787, " and "));
				// bprint(ts2);
				QBUILTIN(qb::bprint, ts2);
				// bprint(" teams are tied with ");
				QBUILTIN(qb::bprint, QSTR(62788, " teams are tied with "));
				// s = ftos(total1);
				s = QBUILTINI(qb::ftos, total1);
				// bprint(s);
				QBUILTIN(qb::bprint, s);
				// bprint(" points!\n");
				QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
				// };
				return;
			}
			// } else if(total3 == total2) {
			if (total3 == total2)
			{
				// bprint(ts2);
				QBUILTIN(qb::bprint, ts2);
				// bprint(" and ");
				QBUILTIN(qb::bprint, QSTR(62787, " and "));
				// bprint(ts3);
				QBUILTIN(qb::bprint, ts3);
				// bprint(" teams are tied with ");
				QBUILTIN(qb::bprint, QSTR(62788, " teams are tied with "));
				// s = ftos(total3);
				s = QBUILTINI(qb::ftos, total3);
				// bprint(s);
				QBUILTIN(qb::bprint, s);
				// bprint(" points!\n");
				QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
				// };
				return;
			}
			// } else if(total3 == total1) {
			if (total3 == total1)
			{
				// bprint(ts1);
				QBUILTIN(qb::bprint, ts1);
				// bprint(" and ");
				QBUILTIN(qb::bprint, QSTR(62787, " and "));
				// bprint(ts3);
				QBUILTIN(qb::bprint, ts3);
				// bprint(" teams are tied with ");
				QBUILTIN(qb::bprint, QSTR(62788, " teams are tied with "));
				// s = ftos(total1);
				s = QBUILTINI(qb::ftos, total1);
				// bprint(s);
				QBUILTIN(qb::bprint, s);
				// bprint(" points!\n");
				QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
				// };
				return;
			}
			// bprint(ts1);
			QBUILTIN(qb::bprint, ts1);
			// bprint(", ");
			QBUILTIN(qb::bprint, QSTR(54021, ", "));
			// bprint(ts2);
			QBUILTIN(qb::bprint, ts2);
			// bprint(" and ");
			QBUILTIN(qb::bprint, QSTR(62787, " and "));
			// bprint(ts3);
			QBUILTIN(qb::bprint, ts3);
			// bprint(" teams are tied with ");
			QBUILTIN(qb::bprint, QSTR(62788, " teams are tied with "));
			// s = ftos(total1);
			s = QBUILTINI(qb::ftos, total1);
			// bprint(s);
			QBUILTIN(qb::bprint, s);
			// bprint(" points!\n");
			QBUILTIN(qb::bprint, QSTR(62786, " points!\n"));
		}
		// };
	}
s393510:
}

/*QUAKED func_ctf_wall (0 .5 .8) ?
This is just a solid wall if not inhibitted
Only appears in CTF teamplay
*/
// rogue_teamplay.qc:1889
void func_ctf_wall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_ctf_wall, 2);
	const Ent self = game::self ();
	float t0;
	// teamplay = cvar_hget(cvarh_teamplay);
	G->teamplay = qbi::cvar_hget(G->cvarh_teamplay);
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ONEFLAG ||
	t0 = (G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->AID_LAVA_NAILS_);
	// teamplay == TEAM_CTF_ALT) {
	if (t0 || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// self.angles = '0 0 0';
		self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel(self, self.model);
		QBUILTIN(qb::setmodel, G->self, self->model.bits ());
		// };
		return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void GetCTFTeam ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::GetCTFTeam (F(OFS_PARM0));
}
void TeamArmorDam ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::TeamArmorDam (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void TeamHealthDam ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::TeamHealthDam (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void TeamResetCarrier ()
{
	float *const qg = qcvm->globals;
	qc::TeamResetCarrier (I(OFS_PARM0));
	QCPP_DONEG();
}
void TeamAssists ()
{
	float *const qg = qcvm->globals;
	qc::TeamAssists (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void TeamColorIsLegal ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::TeamColorIsLegal (F(OFS_PARM0));
}
void TeamSetSkin ()
{
	float *const qg = qcvm->globals;
	qc::TeamSetSkin ();
	QCPP_DONEG();
}
void TeamCheckTeam ()
{
	float *const qg = qcvm->globals;
	qc::TeamCheckTeam ();
	QCPP_DONEG();
}
void TeamCheckLock ()
{
	float *const qg = qcvm->globals;
	qc::TeamCheckLock ();
	QCPP_DONEG();
}
void Team_weapon_touch ()
{
	float *const qg = qcvm->globals;
	qc::Team_weapon_touch ();
	QCPP_DONEG();
}
void RegenFlag ()
{
	float *const qg = qcvm->globals;
	qc::RegenFlag (I(OFS_PARM0));
	QCPP_DONEG();
}
void TeamReturnFlag ()
{
	float *const qg = qcvm->globals;
	qc::TeamReturnFlag (I(OFS_PARM0));
	QCPP_DONEG();
}
void TeamRegenFlags ()
{
	float *const qg = qcvm->globals;
	qc::TeamRegenFlags ();
	QCPP_DONEG();
}
void TeamDropFlag ()
{
	float *const qg = qcvm->globals;
	qc::TeamDropFlag (I(OFS_PARM0));
	QCPP_DONEG();
}
void TeamDropFlagOfPlayer ()
{
	float *const qg = qcvm->globals;
	qc::TeamDropFlagOfPlayer (I(OFS_PARM0));
	QCPP_DONEG();
}
void TeamFlagTouch ()
{
	float *const qg = qcvm->globals;
	qc::TeamFlagTouch ();
	QCPP_DONEG();
}
void TeamFlagBaseTouch ()
{
	float *const qg = qcvm->globals;
	qc::TeamFlagBaseTouch ();
	QCPP_DONEG();
}
void TeamFlagThink ()
{
	float *const qg = qcvm->globals;
	qc::TeamFlagThink ();
	QCPP_DONEG();
}
void place_flag ()
{
	float *const qg = qcvm->globals;
	qc::place_flag ();
	QCPP_DONEG();
}
void place_flagbase ()
{
	float *const qg = qcvm->globals;
	qc::place_flagbase (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void item_flag_team1 ()
{
	float *const qg = qcvm->globals;
	qc::item_flag_team1 ();
	QCPP_DONEG();
}
void item_flag_team2 ()
{
	float *const qg = qcvm->globals;
	qc::item_flag_team2 ();
	QCPP_DONEG();
}
void item_flag ()
{
	float *const qg = qcvm->globals;
	qc::item_flag ();
	QCPP_DONEG();
}
void info_player_team1 ()
{
	float *const qg = qcvm->globals;
	qc::info_player_team1 ();
	QCPP_DONEG();
}
void info_player_team2 ()
{
	float *const qg = qcvm->globals;
	qc::info_player_team2 ();
	QCPP_DONEG();
}
void TeamSetUpdate ()
{
	float *const qg = qcvm->globals;
	qc::TeamSetUpdate ();
	QCPP_DONEG();
}
void TeamCheckUpdate ()
{
	float *const qg = qcvm->globals;
	qc::TeamCheckUpdate ();
	QCPP_DONEG();
}
void func_ctf_wall ()
{
	float *const qg = qcvm->globals;
	qc::func_ctf_wall ();
	QCPP_DONEG();
}
} // namespace qct
