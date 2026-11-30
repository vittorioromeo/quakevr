// rogue_teamplay.cpp -- the game code of QuakeC's rogue_teamplay.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int ctf_lasthurtcarrier = 2836;
constexpr int ctf_lastfraggedcarrier = 2838;
constexpr int frags = 49;
constexpr int skin = 31;
constexpr int steam = 2831;
constexpr int ctf_flags = 2833;
constexpr int team = 78;
constexpr int ctf_killed = 2834;
constexpr int suicide_count = 2832;
constexpr int owner = 95;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int touch = 42;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int angles = 19;
constexpr int cnt = 519;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int super_time = 485;
constexpr int items = 58;
constexpr int ctf_flagsince = 2835;
constexpr int ctf_lastreturnedflag = 2837;
constexpr int origin = 10;
constexpr int mdl = 496;
constexpr int origin_z = 12;
constexpr int mangle = 497;
constexpr int effects = 32;
constexpr int oldorigin = 13;
constexpr int noise = 101;
constexpr int noise1 = 102;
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
} // namespace

namespace qc
{

// rogue_teamplay.qc:90
int GetTeamColor (float Team)
{
	QCPP_ENTERF(8148, 2);
	// if(Team == 1) return("White");
	if (Team == 1.0f)
	{
		return QRET(QSTR(62675, "White"));
	}
	// else if(Team == 2) return("Brown");
	if (Team == 2.0f)
	{
		return QRET(QSTR(62676, "Brown"));
	}
	// else if(Team == 3) return("Light blue");
	if (Team == 3.0f)
	{
		return QRET(QSTR(62677, "Light blue"));
	}
	// else if(Team == 4) return("Green");
	if (Team == 4.0f)
	{
		return QRET(QSTR(62678, "Green"));
	}
	// else if(Team == 5) return("Red");
	if (Team == 5.0f)
	{
		return QRET(QSTR(62679, "Red"));
	}
	// else if(Team == 6) return("Olive");
	if (Team == 6.0f)
	{
		return QRET(QSTR(62680, "Olive"));
	}
	// else if(Team == 7) return("Orange");
	if (Team == 7.0f)
	{
		return QRET(QSTR(62681, "Orange"));
	}
	// else if(Team == 8) return("Peech");
	if (Team == 8.0f)
	{
		return QRET(QSTR(62682, "Peech"));
	}
	// else if(Team == 9) return("Purple");
	if (Team == 9.0f)
	{
		return QRET(QSTR(62683, "Purple"));
	}
	// else if(Team == 10) return("Majenta");
	if (Team == 10.0f)
	{
		return QRET(QSTR(62684, "Majenta"));
	}
	// else if(Team == 11) return("Grey");
	if (Team == 11.0f)
	{
		return QRET(QSTR(62685, "Grey"));
	}
	// else if(Team == 12) return("Aqua");
	if (Team == 12.0f)
	{
		return QRET(QSTR(62686, "Aqua"));
	}
	// else if(Team == 13) return("Yellow");
	if (Team == 13.0f)
	{
		return QRET(QSTR(62687, "Yellow"));
	}
	// else if(Team == 14) return("Blue");
	if (Team == 14.0f)
	{
		return QRET(QSTR(62688, "Blue"));
	}
	// return "Unknown";
	return QRET(QSTR(62689, "Unknown"));
}

// rogue_teamplay.qc:109
int GetCTFTeam (float Team)
{
	QCPP_ENTERF(8149, 2);
	// if(Team == TEAM1) return ".........";
	if (Team == G->AID_LAVA_NAILS_)
	{
		return QRET(QSTR(62690, "........."));
	}
	// else if(Team == TEAM2) return "............";
	if (Team == G->VR_GRAB_GRENADE_POUCH_)
	{
		return QRET(QSTR(62691, "............"));
	}
	// else if(Team == TEAM3) return "............";
	if (Team == G->TRUE_)
	{
		return QRET(QSTR(62691, "............"));
	}
	// return "UNKNOWN";
	return QRET(QSTR(62692, "UNKNOWN"));
}

// rogue_teamplay.qc:126
float TeamArmorDam (int targ, int, int attacker, float)
{
	QCPP_ENTERF(8150, 2);
	float t1;
	bool t0;
	// if(teamplay <= 0)
	if (G->teamplay <= 0.0f)
	{
		// return TRUE;    // PGM bug? fix
		return QRET(G->TRUE_);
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
		return QRET(0.0f);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// rogue_teamplay.qc:152
float TeamHealthDam (int targ, int, int attacker, float)
{
	QCPP_ENTERF(8151, 2);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	bool t0;
	// if(teamplay <= 0)
	if (G->teamplay <= 0.0f)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(teamplay == TEAM_NORMAL_NODAMAGE && attacker.steam == targ.steam)
	if (G->teamplay == G->TRUE_ && E(attacker)->steam == E(targ)->steam)
	{
		// return FALSE;
		return QRET(0.0f);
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
		return QRET(0.0f);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// rogue_teamplay.qc:173
void TeamResetCarrier (int who)
{
	QCPP_ENTERF(8152, 2);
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
			QCPP_LOOP(2);
			if (!(head != G->world)) break;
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
				QSETF(head, fld::ctf_lasthurtcarrier, 391046, -10.0f);
			}
			// head = VR_NextPlayer(head);
			head = QBUILTINI(qb::find, head, fld::classname, QSTR(53483, "player"));
		}
		// }
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:196
void TeamAssists (int targ, int attacker)
{
	QCPP_ENTERF(8153, 4);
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
		QSETF(attacker, fld::ctf_lastfraggedcarrier, 391064, G->time);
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
		QBUILTIN(qb::bprint, QF(E(attacker)->netname));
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
		QCPP_LOOP(1);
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
				QBUILTIN(qb::bprint, QF(E(attacker)->netname));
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
			QBUILTIN(qb::bprint, QF(E(attacker)->netname));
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
		head = E(head)->chain;
	}
	// }
	// head = findradius(targ.origin, CTF_TARGET_PROTECT_RADIUS);
	head = QBUILTINI(qb::findradius, E(targ)->origin, G->GH_HOLD_SPEED_);
	// while (head) {
	for (;;)
	{
		QCPP_LOOP(1);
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
				QBUILTIN(qb::bprint, QF(E(attacker)->netname));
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
			QBUILTIN(qb::bprint, QF(E(attacker)->netname));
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
		head = E(head)->chain;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:340
float TeamColorIsLegal (float color)
{
	QCPP_ENTERF(8154, 2);
	bool t0;
	// if(teamplay < TEAM_CTF) {
	if (G->teamplay < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if(color > 0)
		if (color > 0.0f)
		{
			// return TRUE;
			return QRET(G->TRUE_);
		}
		// return FALSE;
		return QRET(0.0f);
	}
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ONEFLAG)
	if ((G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->AID_LAVA_NAILS_))
	{
		// if(color == TEAM1 || color == TEAM2)
		if ((color == G->AID_LAVA_NAILS_) || (color == G->VR_GRAB_GRENADE_POUCH_))
		{
			// return TRUE;
			return QRET(G->TRUE_);
		}
		// return FALSE;
		return QRET(0.0f);
	}
	// if(teamplay == TEAM_CTF_ALT)
	if (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// if(color == TEAM1 || color == TEAM2 || color == TEAM3)
		t0 = (color == G->AID_LAVA_NAILS_) || (color == G->VR_GRAB_GRENADE_POUCH_);
		if (t0 || (color == G->TRUE_))
		{
			// return TRUE;
			return QRET(G->TRUE_);
		}
		// return FALSE;
		return QRET(0.0f);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// rogue_teamplay.qc:370
void TeamSetSkin ()
{
	QCPP_ENTERF(8155, 4);
	// self.skin = 0;
	QSETF(G->self, fld::skin, 391289, 0.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// if(teamplay >= TEAM_CTF)
		if (G->teamplay >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// self.skin = 1;
			QSETF(G->self, fld::skin, 391295, 1.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:410
void TeamCheckTeam ()
{
	QCPP_ENTERF(8156, 5);
	float team1count, team2count, team3count, newcolor, t, t0, t1;
	int p, n;
	// if(self.steam >= 0 || teamplay < TEAM_CTF) {
	t1 = G->teamplay < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if ((E(G->self)->steam >= 0.0f) || t1)
	{
		// if(TeamColorIsLegal(self.team)) {
		t0 = qc::TeamColorIsLegal(E(G->self)->team) != 0.0f;
		if (QI(t0))
		{
			// self.steam = self.team;
			QSETF(G->self, fld::steam, 391308, E(G->self)->team);
			// TeamSetSkin();
			qc::TeamSetSkin();
			// return;
			QCPP_LEAVE(); return;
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
		QCPP_LOOP(1);
		if (!p) break;
		// if(p != self) {
		if (p != G->self)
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
	QSETF(G->self, fld::ctf_flags, 391365, (float)((int)E(G->self)->ctf_flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// n = GetCTFTeam(newcolor);
	n = qc::GetCTFTeam(newcolor);
	// sprint(self, "You have been assigned to ");
	qc::sprint(G->self, QSTR(62704, "You have been assigned to "));
	// sprint(self, n);
	qc::sprint(G->self, n);
	// sprint(self, " team.\n");
	qc::sprint(G->self, QSTR(62705, " team.\n"));
	// self.steam = newcolor;      // Remember what team we're on
	QSETF(G->self, fld::steam, 391379, newcolor);
	// self.team = newcolor;
	QSETF(G->self, fld::team, 391381, newcolor);
	// TeamSetSkin();
	qc::TeamSetSkin();
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:479
void TeamCheckLock ()
{
	QCPP_ENTERF(8157, 4);
	float n, t0, t1;
	int s;
	// if(!deathmatch || teamplay < TEAM_CTF) {
	t1 = G->teamplay < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if ((!G->deathmatch) || t1)
	{
		// self.steam = self.team;
		QSETF(G->self, fld::steam, 391390, E(G->self)->team);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.ctf_flags & CTF_FLAG_STUFF_COLOR) {
	if ((float)((int)E(G->self)->ctf_flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ctf_flags = self.ctf_flags - CTF_FLAG_STUFF_COLOR;
		QSETF(G->self, fld::ctf_flags, 391399, E(G->self)->ctf_flags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// stuffcmd(self, "color ");
		qc::stuffcmd(G->self, QSTR(62706, "color "));
		// n = self.steam - 1;
		n = E(G->self)->steam - 1.0f;
		// s = ftos(n);
		s = QBUILTINI(qb::ftos, n);
		// stuffcmd(self, s);
		qc::stuffcmd(G->self, s);
		// stuffcmd(self, "\n");
		qc::stuffcmd(G->self, QSTR(53510, "\n"));
		// TeamSetSkin();
		qc::TeamSetSkin();
		// return;
		QCPP_LEAVE(); return;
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
		QSETF(G->self, fld::steam, 391426, -1.0f);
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
					qc::sprint(G->self, QSTR(62707, "You were told you can't change teams.\nGo play color games so..."));
					// stuffcmd(self, "disconnect\n");
					qc::stuffcmd(G->self, QSTR(62708, "disconnect\n"));
					// bprint(self.netname);
					QBUILTIN(qb::bprint, QF(E(G->self)->netname));
					// bprint(" has bad color sense\n");
					QBUILTIN(qb::bprint, QSTR(62709, " has bad color sense\n"));
				}
				// if(self.ctf_killed != 1)
				if (E(G->self)->ctf_killed != 1.0f)
				{
					// self.ctf_killed = 2;
					QSETF(G->self, fld::ctf_killed, 391459, 2.0f);
				}
				// T_Damage(self,self,self,1000);  // Kill the player
				qc::T_Damage(G->self, G->self, G->self, 1000.0f);
				// self.suicide_count = self.suicide_count + 1;
				QSETF(G->self, fld::suicide_count, 391468, E(G->self)->suicide_count + 1.0f);
				// sprint(self, "You cannot change teams.\n");
				qc::sprint(G->self, QSTR(62710, "You cannot change teams.\n"));
				// stuffcmd(self, "color ");
				qc::stuffcmd(G->self, QSTR(62706, "color "));
				// n = self.steam - 1;
				n = E(G->self)->steam - 1.0f;
				// s = ftos(n);
				s = QBUILTINI(qb::ftos, n);
				// stuffcmd(self, s);
				qc::stuffcmd(G->self, s);
				// stuffcmd(self, "\n");
				qc::stuffcmd(G->self, QSTR(53510, "\n"));
				// self.team = self.steam;
				QSETF(G->self, fld::team, 391488, E(G->self)->steam);
				// return;
				QCPP_LEAVE(); return;
			}
			// self.steam = -50;
			QSETF(G->self, fld::steam, 391492, -50.0f);
		}
		// if(self.steam > 0) {
s391494:
		if (E(G->self)->steam > 0.0f)
		{
			// if(self.ctf_killed != 1)
			if (E(G->self)->ctf_killed != 1.0f)
			{
				// self.ctf_killed = 2;
				QSETF(G->self, fld::ctf_killed, 391500, 2.0f);
			}
			// T_Damage(self,self,self,1000);  // Kill the player
			qc::T_Damage(G->self, G->self, G->self, 1000.0f);
		}
		// self.frags = 0;                 // Zero out frags
		QSETF(G->self, fld::frags, 391507, 0.0f);
		// TeamCheckTeam(); // re-assignment
		qc::TeamCheckTeam();
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:556
void TossBackpack ()
{
	QCPP_ENTERF(8158, 3);
	int item;
	// if(self.currentammo <= 0)
	if (E(G->self)->currentammo <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(teamplay < 1)
	if (G->teamplay < 1.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// item = spawn();
	item = QBUILTINI(qb::spawn);
	// item.owner = self;
	QSETI(item, fld::owner, 391520, G->self);
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// setorigin(item, self.origin + '0 0 16');
	QBUILTIN(qb::setorigin, item, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f));
	// item.velocity = aim(self, 1000);
	QSETV(OFS_RETURN, qc::aim(G->self, 1000.0f));
	QSETV3(item, fld::velocity, 391532, QV(OFS_RETURN));
	// item.velocity = item.velocity * 500;
	QSETV3(item, fld::velocity, 391536, E(item)->velocity * 500.0f);
	// item.flags = FL_ITEM;
	QSETF(item, fld::flags, 391538, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.solid = SOLID_TRIGGER;
	QSETF(item, fld::solid, 391540, G->TRUE_);
	// item.movetype = MOVETYPE_BOUNCE;
	QSETF(item, fld::movetype, 391542, G->MOVETYPE_BOUNCE_);
	// setmodel(item, "progs/backpack.mdl");
	QBUILTIN(qb::setmodel, item, QSTR(54033, "progs/backpack.mdl"));
	// setsize(item, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, item, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// item.touch = BackpackTouch;
	QSETI(item, fld::touch, 391551, G->BackpackTouch);
	// item.nextthink = time + 120;    // remove after 2 minutes
	QSETF(item, fld::nextthink, 391554, G->time + 120.0f);
	// item.think = SUB_Remove;
	QSETI(item, fld::think, 391556, G->SUB_Remove);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:746
void Team_weapon_touch ()
{
	QCPP_ENTERF(8159, 1);
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:810
void TossWeapon ()
{
	QCPP_ENTERF(8160, 1);
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:904
void RegenFlag (int flg)
{
	QCPP_ENTERF(8161, 10);
	// flg.movetype = MOVETYPE_TOSS;
	QSETF(flg, fld::movetype, 391562, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// flg.solid = SOLID_TRIGGER;
	QSETF(flg, fld::solid, 391564, G->TRUE_);
	// sound(flg, CHAN_VOICE, "items/itembk2.wav", 1, ATTN_NORM);    // play respawn sound
	qc::sound(flg, G->VR_ATT_DAGGER_, QSTR(53877, "items/itembk2.wav"), 1.0f, G->TRUE_);
	// setorigin(flg, flg.oldorigin);
	QBUILTIN(qb::setorigin, flg, E(flg)->oldorigin);
	// flg.angles = flg.mangle;
	QSETV3(flg, fld::angles, 391576, E(flg)->mangle);
	// flg.cnt = FLAG_AT_BASE; // it's at home base
	QSETF(flg, fld::cnt, 391578, 0.0f);
	// flg.owner = world;
	QSETI(flg, fld::owner, 391580, G->world);
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:915
void TeamReturnFlag (int flg)
{
	QCPP_ENTERF(8162, 2);
	int p;
	// RegenFlag(flg);
	qc::RegenFlag(flg);
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (p != world) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(p != G->world)) break;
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
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:944
void TeamRegenFlags ()
{
	QCPP_ENTERF(8163, 2);
	int f;
	// if(teamplay == TEAM_CTF_ONEFLAG) {
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// f = find(world, classname, "item_flag");
		f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62701, "item_flag"));
		// if(f != world)
		if (f != G->world)
		{
			// RegenFlag(f);
			qc::RegenFlag(f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// f = find(world, classname, "item_flag_team1");
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62699, "item_flag_team1"));
	// if(f != world)
	if (f != G->world)
	{
		// RegenFlag(f);
		qc::RegenFlag(f);
	}
	// f = find(world, classname, "item_flag_team2");
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62700, "item_flag_team2"));
	// if(f != world)
	if (f != G->world)
	{
		// RegenFlag(f);
		qc::RegenFlag(f);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:963
void TeamDropFlag (int flg)
{
	QCPP_ENTERF(8164, 3);
	int p;
	// p = flg.owner;
	p = E(flg)->owner;
	// bprint(p.netname);
	QBUILTIN(qb::bprint, QF(E(p)->netname));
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
	QSETF(flg, fld::cnt, 391692, G->VR_ATT_DAGGER_);
	// flg.velocity_z = 300;
	QSETF(flg, fld::velocity_z, 391694, 300.0f);
	// flg.velocity_x = 0;
	QSETF(flg, fld::velocity, 391696, 0.0f);
	// flg.velocity_y = 0;
	QSETF(flg, fld::velocity_y, 391698, 0.0f);
	// flg.flags = FL_ITEM;
	QSETF(flg, fld::flags, 391700, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// flg.solid = SOLID_TRIGGER;
	QSETF(flg, fld::solid, 391702, G->TRUE_);
	// flg.movetype = MOVETYPE_TOSS;
	QSETF(flg, fld::movetype, 391704, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setsize(flg, '-16 -16 0', '16 16 74');
	QBUILTIN(qb::setsize, flg, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 74.0f));
	// flg.super_time = time + CTF_FLAG_RETURN_TIME;
	QSETF(flg, fld::super_time, 391711, G->time + G->IID_ANTIGRAV_);
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:992
void TeamDropFlagOfPlayer (int player)
{
	QCPP_ENTERF(8165, 2);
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
		QCPP_LEAVE(); return;
		// player.ctf_flags = player.ctf_flags -
	}
	// (player.ctf_flags & (CTF_FLAG_FLAG | CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
	t0 = E(player)->ctf_flags - (float)((int)E(player)->ctf_flags & (int)3.0f);
	QSETF(player, fld::ctf_flags, 391739, t0);
	// e = find(world, classname, kn);
	e = QBUILTINI(qb::find, G->world, fld::classname, kn);
	// if(e != world)
	if (e != G->world)
	{
		// TeamDropFlag(e);
		qc::TeamDropFlag(e);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:1017
void TeamFlagTouch ()
{
	QCPP_ENTERF(8166, 3);
	float t1;
	int p, t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.team != other.steam)
	if (E(G->other)->team != E(G->other)->steam)
	{
		// return; // something is fishy, somebody is playing with colors
		QCPP_LEAVE(); return;
	}
	// if(self.cnt == FLAG_CARRIED)
	if (E(G->self)->cnt == G->TRUE_)
	{
		// return; // huh?
		QCPP_LEAVE(); return;
	}
	// if(teamplay == TEAM_CTF_ONEFLAG) {
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// bprint(other.netname);
		QBUILTIN(qb::bprint, QF(E(G->other)->netname));
		// bprint(" ......... the flag!\n");
		QBUILTIN(qb::bprint, QSTR(62723, " ......... the flag!\n"));
		// centerprint(other, "......... ......... ......... ............\n\n............ ...... ...... ............... ............\n");
		qc::centerprint(G->other, QSTR(62724, "......... ......... ......... ............\n\n............ ......"));
		// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// other.ctf_flags = other.ctf_flags | CTF_FLAG_FLAG;
		QSETF(G->other, fld::ctf_flags, 391785, (float)((int)E(G->other)->ctf_flags | (int)G->TRUE_));
		// other.items = other.items | self.items;
		t0 = QI((float)((int)E(G->other)->items | (int)E(G->self)->items));
		QSETF(G->other, fld::items, 391790, QF(t0));
		// other.ctf_flagsince = time;
		QSETF(G->other, fld::ctf_flagsince, 391792, G->time);
		// self.cnt = FLAG_CARRIED;
		QSETF(G->self, fld::cnt, 391794, G->TRUE_);
		// self.movetype = MOVETYPE_NOCLIP;
		QSETF(G->self, fld::movetype, 391796, G->FL_CLIENT_);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 391798, 0.0f);
		// self.owner = other;
		QSETI(G->self, fld::owner, 391800, G->other);
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// while (p != world) {
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(p != G->world)) break;
			// if(p != other)
			if (p != G->other)
			{
				// centerprint(p, "The flag has been taken!\n");
				qc::centerprint(p, QSTR(62725, "The flag has been taken!\n"));
			}
			// p = VR_NextPlayer(p);
			p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
		}
		// }
		// return;
		QCPP_LEAVE(); return;
	}
	// if(teamplay != TEAM_CTF && teamplay != TEAM_CTF_ALT)
	if ((G->teamplay != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (G->teamplay != G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// return; // odd, but ignore it
		QCPP_LEAVE(); return;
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
				QBUILTIN(qb::bprint, QF(E(G->other)->netname));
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
				QSETF(G->other, fld::items, 391862, QF(t0));
				// sound(other, CHAN_VOICE, "misc/flagcap.wav", 1, ATTN_NONE);
				qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(62728, "misc/flagcap.wav"), 1.0f, G->cVR_OffHand);
				// other.frags = other.frags + CTF_CAPTURE_BONUS;
				QSETF(G->other, fld::frags, 391872, E(G->other)->frags + G->VR_GRAB_AMMO_POUCH_);
				// p = VR_Player();
				p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
				// while (p != world) {
				for (;;)
				{
					QCPP_LOOP(2);
					if (!(p != G->world)) break;
					// self = p;
					G->self = p;
					// if(self.team == other.team && self != other)
					t0 = QI(E(G->self)->team == E(G->other)->team);
					if (QF(t0) && (G->self != G->other))
					{
						// self.frags = self.frags + CTF_TEAM_BONUS;
						QSETF(G->self, fld::frags, 391890, E(G->self)->frags + G->MOVETYPE_BOUNCE_);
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
								qc::centerprint(G->self, QSTR(62729, "............ flag was captured!\n"));
								// else
								// centerprint(self, "......... flag was captured!\n");
							}
							else
							{
								qc::centerprint(G->self, QSTR(62730, "......... flag was captured!\n"));
								// else
								// centerprint(self, "Your flag was captured!\n");
							}
						}
						else
						{
							qc::centerprint(G->self, QSTR(62731, "Your flag was captured!\n"));
							// self.ctf_lasthurtcarrier = -5;
						}
						QSETF(G->self, fld::ctf_lasthurtcarrier, 391913, -5.0f);
						// } else if(self.team == other.team) {
					}
					else if (E(G->self)->team == E(G->other)->team)
					{
						// centerprint(self, "Your team captured the flag!\n");
						qc::centerprint(G->self, QSTR(62732, "Your team captured the flag!\n"));
						// if(self.ctf_lastreturnedflag + CTF_RETURN_FLAG_ASSIST_TIMEOUT > time) {
						if ((E(G->self)->ctf_lastreturnedflag + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) > G->time)
						{
							// bprint(self.netname);
							QBUILTIN(qb::bprint, QF(E(G->self)->netname));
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
							QSETF(G->self, fld::frags, 391939, E(G->self)->frags + G->TRUE_);
						}
						// if(self.ctf_lastfraggedcarrier + CTF_FRAG_CARRIER_ASSIST_TIMEOUT > time) {
						if ((E(G->self)->ctf_lastfraggedcarrier + G->QVR_HS_RIGHT_HIP_HOLSTER_) > G->time)
						{
							// bprint(self.netname);
							QBUILTIN(qb::bprint, QF(E(G->self)->netname));
							// bprint(" gets an assist for fragging the flag carrier!\n");
							QBUILTIN(qb::bprint, QSTR(62735, " gets an assist for fragging the flag carrier!\n"));
							// self.frags = self.frags + CTF_FRAG_CARRIER_ASSIST_BONUS;
							QSETF(G->self, fld::frags, 391951, E(G->self)->frags + G->VR_ATT_DAGGER_);
						}
						// self.ctf_flags = self.ctf_flags - (self.ctf_flags &
					}
					// (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
					t0 = QI(E(G->self)->ctf_flags - (float)((int)E(G->self)->ctf_flags & (int)3.0f));
					QSETF(G->self, fld::ctf_flags, 391957, QF(t0));
					// p = VR_NextPlayer(p);
					p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
				}
				// }
				// TeamRegenFlags();
				qc::TeamRegenFlags();
				// return;
				QCPP_LEAVE(); return;
			}
			// return; // its at home base already
			QCPP_LEAVE(); return;
		}
		// bprint(other.netname);
		QBUILTIN(qb::bprint, QF(E(G->other)->netname));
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
		QSETF(G->other, fld::frags, 391980, E(G->other)->frags + G->TRUE_);
		// other.ctf_lastreturnedflag = time;
		QSETF(G->other, fld::ctf_lastreturnedflag, 391982, G->time);
		// sound(other, CHAN_ITEM, self.noise1, 1, ATTN_NORM);
		qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
		// TeamReturnFlag(self);
		qc::TeamReturnFlag(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.ctf_flags & (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2))
	if ((float)((int)E(G->other)->ctf_flags & (int)3.0f) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint(other.netname);
	QBUILTIN(qb::bprint, QF(E(G->other)->netname));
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
	QSETF(G->other, fld::frags, 392009, E(G->other)->frags);
	// if(other.team == TEAM3) {
	if (E(G->other)->team == G->TRUE_)
	{
		// centerprint(other, "......... ......... ......... ............... ............\n\n.................. ...... ...... ......... ............... ............\n");
		qc::centerprint(G->other, QSTR(62738, "......... ......... ......... ............... ............\n\n..."));
		// } else {
		// centerprint(other, "......... ......... ......... ............... ............\n\n.................. ...... ............\n");
	}
	else
	{
		qc::centerprint(G->other, QSTR(62739, "......... ......... ......... ............... ............\n\n..."));
		// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	}
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// if(self.team == TEAM1)
	if (E(G->self)->team == G->AID_LAVA_NAILS_)
	{
		// other.ctf_flags = other.ctf_flags | CTF_FLAG_TEAM1;
		QSETF(G->other, fld::ctf_flags, 392032, (float)((int)E(G->other)->ctf_flags | (int)G->TRUE_));
		// else
		// other.ctf_flags = other.ctf_flags | CTF_FLAG_TEAM2;
	}
	else
	{
		QSETF(G->other, fld::ctf_flags, 392037, (float)((int)E(G->other)->ctf_flags | (int)G->VR_ATT_DAGGER_));
		// other.items = other.items | self.items;
	}
	t0 = QI((float)((int)E(G->other)->items | (int)E(G->self)->items));
	QSETF(G->other, fld::items, 392042, QF(t0));
	// other.ctf_flagsince = time;
	QSETF(G->other, fld::ctf_flagsince, 392044, G->time);
	// self.cnt = FLAG_CARRIED;
	QSETF(G->self, fld::cnt, 392046, G->TRUE_);
	// self.movetype = MOVETYPE_NOCLIP;
	QSETF(G->self, fld::movetype, 392048, G->FL_CLIENT_);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 392050, 0.0f);
	// self.owner = other;
	QSETI(G->self, fld::owner, 392052, G->other);
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (p != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(p != G->world)) break;
		// if(p != other)
		if (p != G->other)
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
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:1222
void TeamFlagBaseTouch ()
{
	QCPP_ENTERF(8167, 3);
	float t2 = F(86377); // (read before written on a path: the VM's slot)
	float t1;
	int p, f, t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.team != other.steam)
	t1 = E(G->other)->steam;
	if (E(G->other)->team != t1)
	{
		// return; // something is fishy, somebody is playing with colors
		QCPP_LEAVE(); return;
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
			QBUILTIN(qb::bprint, QF(E(G->other)->netname));
			// bprint(" ........................ the flag!\n"); // blue
			QBUILTIN(qb::bprint, QSTR(62746, " ........................ the flag!\n"));
			// other.items = other.items - (other.items & (IT_KEY1 | IT_KEY2));
			t0 = QI(E(G->other)->items - (float)((int)E(G->other)->items & (int)393216.0f));
			QSETF(G->other, fld::items, 392159, QF(t0));
			// sound(other, CHAN_VOICE, "misc/flagcap.wav", 1, ATTN_NONE);
			qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(62728, "misc/flagcap.wav"), 1.0f, G->cVR_OffHand);
			// other.frags = other.frags + CTF_CAPTURE_BONUS;
			QSETF(G->other, fld::frags, 392169, E(G->other)->frags + G->VR_GRAB_AMMO_POUCH_);
			// p = VR_Player();
			p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
			// while (p != world) {
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(p != G->world)) break;
				// self = p;
				G->self = p;
				// if(self.team == other.team && self != other)
				t0 = QI(E(G->self)->team == E(G->other)->team);
				if (QF(t0) && (G->self != G->other))
				{
					// self.frags = self.frags + CTF_TEAM_BONUS;
					QSETF(G->self, fld::frags, 392187, E(G->self)->frags + G->MOVETYPE_BOUNCE_);
				}
				// if(self.team != other.team) {
				if (E(G->self)->team != E(G->other)->team)
				{
					// self.ctf_lasthurtcarrier = -5;
					QSETF(G->self, fld::ctf_lasthurtcarrier, 392193, -5.0f);
					// } else if(self.team == other.team) {
				}
				else if (E(G->self)->team == E(G->other)->team)
				{
					// if(self.ctf_lastfraggedcarrier + CTF_FRAG_CARRIER_ASSIST_TIMEOUT > time) {
					if ((E(G->self)->ctf_lastfraggedcarrier + G->QVR_HS_RIGHT_HIP_HOLSTER_) > G->time)
					{
						// bprint(self.netname);
						QBUILTIN(qb::bprint, QF(E(G->self)->netname));
						// bprint(" gets an assist for fragging the flag carrier!\n");
						QBUILTIN(qb::bprint, QSTR(62735, " gets an assist for fragging the flag carrier!\n"));
						// self.frags = self.frags + CTF_FRAG_CARRIER_ASSIST_BONUS;
						QSETF(G->self, fld::frags, 392210, E(G->self)->frags + G->VR_ATT_DAGGER_);
					}
					// self.ctf_flags = self.ctf_flags - (self.ctf_flags & CTF_FLAG_FLAG);
				}
				t0 = QI(E(G->self)->ctf_flags - (float)((int)E(G->self)->ctf_flags & (int)G->TRUE_));
				QSETF(G->self, fld::ctf_flags, 392216, QF(t0));
				// p = VR_NextPlayer(p);
				p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
			}
			// }
			// TeamRegenFlags();
			qc::TeamRegenFlags();
			// return;
			QCPP_LEAVE(); return;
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
		QCPP_LEAVE(); return;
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
		QBUILTIN(qb::bprint, QF(E(G->other)->netname));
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
		QSETF(G->other, fld::items, 392264, QF(t0));
		// sound(other, CHAN_VOICE, "misc/flagcap.wav", 1, ATTN_NONE);
		qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(62728, "misc/flagcap.wav"), 1.0f, G->cVR_OffHand);
		// other.frags = other.frags + CTF_ALT_CAPTURE_BONUS;
		QSETF(G->other, fld::frags, 392274, E(G->other)->frags + G->FL_CLIENT_);
		// p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// while (p != world) {
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(p != G->world)) break;
			// self = p;
			G->self = p;
			// if(self.team == other.team && self != other)
			t0 = QI(E(G->self)->team == E(G->other)->team);
			if (QF(t0) && (G->self != G->other))
			{
				// self.frags = self.frags + CTF_ALT_TEAM_BONUS;
				QSETF(G->self, fld::frags, 392292, E(G->self)->frags + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
					qc::centerprint(G->self, QSTR(62731, "Your flag was captured!\n"));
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
						qc::centerprint(G->self, QSTR(62747, "The enemy flag was captured!\n"));
					}
					// self.ctf_lasthurtcarrier = -5;
				}
				QSETF(G->self, fld::ctf_lasthurtcarrier, 392321, -5.0f);
				// } else if(self.team == other.team) {
			}
			else if (E(G->self)->team == E(G->other)->team)
			{
				// centerprint(self, "Your team captured the flag!\n");
				qc::centerprint(G->self, QSTR(62732, "Your team captured the flag!\n"));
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
			if (f != G->world)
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
			if (f != G->world)
			{
				// RegenFlag(f);
				qc::RegenFlag(f);
			}
			// other.ctf_flags = other.ctf_flags - (other.ctf_flags &
		}
		// (CTF_FLAG_TEAM1 | CTF_FLAG_TEAM2));
		t0 = QI(E(G->other)->ctf_flags - (float)((int)E(G->other)->ctf_flags & (int)3.0f));
		QSETF(G->other, fld::ctf_flags, 392364, QF(t0));
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:1332
void TeamFlagThink ()
{
	QCPP_ENTERF(8168, 6);
	float t3 = F(86377); // (read before written on a path: the VM's slot)
	float f, t1;
	int e, t2;
	glm::vec3 v, v0;
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 392369, G->time + 0.100000001f);
	// if(self.cnt == FLAG_AT_BASE)
	if (E(G->self)->cnt == G->cVR_OffHand)
	{
		// return; // just sitting around waiting to be picked up
		QCPP_LEAVE(); return;
	}
	// if(self.cnt == FLAG_DROPPED) {
	if (E(G->self)->cnt == G->VR_ATT_DAGGER_)
	{
		// if(time - self.super_time > CTF_FLAG_RETURN_TIME)
		if ((G->time - E(G->self)->super_time) > G->IID_ANTIGRAV_)
		{
			// TeamReturnFlag(self);
			qc::TeamReturnFlag(G->self);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.cnt != FLAG_CARRIED)
	if (E(G->self)->cnt != G->TRUE_)
	{
		// objerror("Flag in invalid state\n");
		QBUILTIN(qb::objerror, QSTR(62748, "Flag in invalid state\n"));
	}
	// e = self.owner;
	e = E(G->self)->owner;
	// if(e.classname != "player" || e.deadflag) {
	t2 = QI(E(e)->deadflag);
	if (QCPP_SNE(E(e)->classname, QSTR(53483, "player")) || QF(t2))
	{
		// TeamDropFlag(self);
		qc::TeamDropFlag(G->self);
		// return;
		QCPP_LEAVE(); return;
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
		qc::TeamDropFlag(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if((!(e.ctf_flags & CTF_FLAG_TEAM1) && self.team == TEAM1) ||
	t1 = !(float)((int)E(e)->ctf_flags & (int)G->TRUE_);
	if (QI(t1))
	{
		t2 = QI(E(G->self)->team == G->AID_LAVA_NAILS_);
	}
	t1 = t1 && QF(t2);
	if (!QI(t1))
	{
		// (!(e.ctf_flags & CTF_FLAG_TEAM2) && self.team == TEAM2)) {
		t2 = QI(!(float)((int)E(e)->ctf_flags & (int)G->VR_ATT_DAGGER_));
		if (t2)
		{
			t3 = E(G->self)->team == G->VR_GRAB_GRENADE_POUCH_;
		}
		t2 = QI(QF(t2) && t3);
	}
	if (t1 || QF(t2))
	{
		// TeamDropFlag(self);
		qc::TeamDropFlag(G->self);
		// return;
		QCPP_LEAVE(); return;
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
	t1 = E(E(G->self)->owner)->frame >= 29.0f;
	if (QI(t1))
	{
		t2 = QI(E(E(G->self)->owner)->frame <= 40.0f);
	}
	if (t1 && QF(t2))
	{
		// if(self.owner.frame >= 29 && self.owner.frame <= 34) { //axpain
		t1 = E(E(G->self)->owner)->frame >= 29.0f;
		if (QI(t1))
		{
			t2 = QI(E(E(G->self)->owner)->frame <= 34.0f);
		}
		if (t1 && QF(t2))
		{
			// if      (self.owner.frame == 29) f = f + 2;
			switch (qcpp_case(E(E(G->self)->owner)->frame))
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
			t1 = E(E(G->self)->owner)->frame >= 35.0f;
			if (QI(t1))
			{
				t2 = QI(E(E(G->self)->owner)->frame <= 40.0f);
			}
			if (t1 && QF(t2))
			{
				// if      (self.owner.frame == 35) f = f + 2;
				switch (qcpp_case(E(E(G->self)->owner)->frame))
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
		t1 = E(E(G->self)->owner)->frame >= 103.0f;
		if (QI(t1))
		{
			t2 = QI(E(E(G->self)->owner)->frame <= 118.0f);
		}
		if (t1 && QF(t2))
		{
			// if      (self.owner.frame >= 103 && self.owner.frame <= 104) f = f + 6;  //nailattack
			t1 = E(E(G->self)->owner)->frame >= 103.0f;
			if (QI(t1))
			{
				t2 = QI(E(E(G->self)->owner)->frame <= 104.0f);
			}
			if (t1 && QF(t2))
			{
				f = f + 6.0f;
				// else if(self.owner.frame >= 105 && self.owner.frame <= 106) f = f + 6;  //light
			}
			else
			{
				t1 = E(E(G->self)->owner)->frame >= 105.0f;
				if (QI(t1))
				{
					t2 = QI(E(E(G->self)->owner)->frame <= 106.0f);
				}
				if (t1 && QF(t2))
				{
					f = f + 6.0f;
					// else if(self.owner.frame >= 107 && self.owner.frame <= 112) f = f + 7;  //rocketattack
				}
				else
				{
					t1 = E(E(G->self)->owner)->frame >= 107.0f;
					if (QI(t1))
					{
						t2 = QI(E(E(G->self)->owner)->frame <= 112.0f);
					}
					if (t1 && QF(t2))
					{
						f = f + 7.0f;
						// else if(self.owner.frame >= 112 && self.owner.frame <= 118) f = f + 7;  //shotattack
					}
					else
					{
						t1 = E(E(G->self)->owner)->frame >= 112.0f;
						if (QI(t1))
						{
							t2 = QI(E(E(G->self)->owner)->frame <= 118.0f);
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
	QSETV3(G->self, fld::origin, 392591, v0 + (G->v_right * 22.0f));
	// self.angles = e.angles + '0 0 -45';
	QSETV3(G->self, fld::angles, 392595, E(e)->angles + glm::vec3(0.0f, 0.0f, -45.0f));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 392601, G->time + 0.00999999978f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:1402
void TeamFlagStatusReport ()
{
	QCPP_ENTERF(8169, 1);
	float t0, t1;
	int flag1, flag2, p, n;
	// if(!deathmatch)
	if (!QI(G->deathmatch))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(teamplay != TEAM_CTF && teamplay != TEAM_CTF_ONEFLAG &&
	t0 = (G->teamplay != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (G->teamplay != G->AID_LAVA_NAILS_);
	// teamplay != TEAM_CTF_ALT) {
	t1 = G->teamplay != G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (t0 && t1)
	{
		// sprint(self, "Capture the Flag is not enabled.\n");
		qc::sprint(G->self, QSTR(62752, "Capture the Flag is not enabled.\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(teamplay == TEAM_CTF_ONEFLAG) {
	if (G->teamplay == G->AID_LAVA_NAILS_)
	{
		// flag1 = find(world, classname, "item_flag");
		flag1 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62701, "item_flag"));
		// if(flag1 == world)
		if (flag1 == G->world)
		{
			// sprint(self, "The flag is missing!\n");
			qc::sprint(G->self, QSTR(62753, "The flag is missing!\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(flag1.cnt == FLAG_AT_BASE)
		if (E(flag1)->cnt == G->cVR_OffHand)
		{
			// sprint(self, "The flag is at base!\n");
			qc::sprint(G->self, QSTR(62754, "The flag is at base!\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(flag1.cnt == FLAG_DROPPED)
		if (E(flag1)->cnt == G->VR_ATT_DAGGER_)
		{
			// sprint(self, "The flag is lying about!\n");
			qc::sprint(G->self, QSTR(62755, "The flag is lying about!\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(flag1.cnt == FLAG_CARRIED) {
		if (E(flag1)->cnt == G->TRUE_)
		{
			// if(flag1.owner == self)
			if (E(flag1)->owner == G->self)
			{
				// sprint(self, "You have the flag!\n");
				qc::sprint(G->self, QSTR(62756, "You have the flag!\n"));
				// else {
				goto s392674;
			}
			// sprint(self, flag1.owner.netname);
			qc::sprint(G->self, QI(QF(E(E(flag1)->owner)->netname)));
			// n = GetCTFTeam(flag1.owner.steam);
			n = qc::GetCTFTeam(E(E(flag1)->owner)->steam);
			// sprint(self, " of the ");
			qc::sprint(G->self, QSTR(62757, " of the "));
			// sprint(self, n);
			qc::sprint(G->self, n);
			// sprint(self, " team has the flag!\n");
			qc::sprint(G->self, QSTR(62758, " team has the flag!\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// sprint(self, "The flag is screwed up!\n");
		qc::sprint(G->self, QSTR(62759, "The flag is screwed up!\n"));
		// return;
s392674:
		QCPP_LEAVE(); return;
	}
	// if(teamplay == TEAM_CTF) {
	if (G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// flag1 = find(world,classname, "item_flag_team1");
		flag1 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62699, "item_flag_team1"));
		// flag2 = find(world,classname, "item_flag_team2");
		flag2 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62700, "item_flag_team2"));
		// if(self.team != TEAM1) {
		if (E(G->self)->team != G->AID_LAVA_NAILS_)
		{
			// p = flag1;
			p = flag1;
			// flag1 = flag2;
			flag1 = flag2;
			// flag2 = p;
			flag2 = p;
		}
		// if(flag1 != world && flag1.cnt == FLAG_CARRIED) {
		t0 = flag1 != G->world;
		if (QI(t0))
		{
			t1 = E(flag1)->cnt == G->TRUE_;
		}
		if (t0 && t1)
		{
			// sprint(self, flag1.owner.netname);
			qc::sprint(G->self, QI(QF(E(E(flag1)->owner)->netname)));
			// sprint(self, " has your flag. ");
			qc::sprint(G->self, QSTR(62760, " has your flag. "));
			// } else {
			// sprint(self, "Your flag is ");
		}
		else
		{
			qc::sprint(G->self, QSTR(62761, "Your flag is "));
			// if(flag1 == world)
			if (flag1 == G->world)
			{
				// sprint(self, "missing!\n");
				qc::sprint(G->self, QSTR(62762, "missing!\n"));
			}
			// if(flag1.cnt == FLAG_AT_BASE)
			if (E(flag1)->cnt == G->cVR_OffHand)
			{
				// sprint(self, "in your base.\n");
				qc::sprint(G->self, QSTR(62763, "in your base.\n"));
				// else if(flag1.cnt == FLAG_DROPPED)
			}
			else if (E(flag1)->cnt == G->VR_ATT_DAGGER_)
			{
				// sprint(self, "lying about.\n");
				qc::sprint(G->self, QSTR(62764, "lying about.\n"));
				// else
				// sprint(self, " corrupt.\n");
			}
			else
			{
				qc::sprint(G->self, QSTR(62765, " corrupt.\n"));
				// if(flag2 != world && flag2.cnt == FLAG_CARRIED) {
			}
		}
		t0 = flag2 != G->world;
		if (QI(t0))
		{
			t1 = E(flag2)->cnt == G->TRUE_;
		}
		if (t0 && t1)
		{
			// if(self == flag2.owner)
			if (G->self == E(flag2)->owner)
			{
				// sprint(self, "You have the enemy flag.\n");
				qc::sprint(G->self, QSTR(62766, "You have the enemy flag.\n"));
				// else {
				// sprint(self, flag2.owner.netname);
			}
			else
			{
				qc::sprint(G->self, QI(QF(E(E(flag2)->owner)->netname)));
				// sprint(self, " has the enemy flag.\n");
				qc::sprint(G->self, QSTR(62767, " has the enemy flag.\n"));
				// } else {
				// sprint(self, "The enemy flag is ");
			}
		}
		else
		{
			qc::sprint(G->self, QSTR(62768, "The enemy flag is "));
			// if(flag2 == world)
			if (flag2 == G->world)
			{
				// sprint(self, "missing!\n");
				qc::sprint(G->self, QSTR(62762, "missing!\n"));
			}
			// if(flag2.cnt == FLAG_AT_BASE)
			if (E(flag2)->cnt == G->cVR_OffHand)
			{
				// sprint(self, "in their base.\n");
				qc::sprint(G->self, QSTR(62769, "in their base.\n"));
				// else if(flag2.cnt == FLAG_DROPPED)
			}
			else if (E(flag2)->cnt == G->VR_ATT_DAGGER_)
			{
				// sprint(self, "lying about.\n");
				qc::sprint(G->self, QSTR(62764, "lying about.\n"));
				// else
				// sprint(self, " corrupt.\n");
			}
			else
			{
				qc::sprint(G->self, QSTR(62765, " corrupt.\n"));
				// if(teamplay == TEAM_CTF_ALT) {
			}
		}
	}
	if (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// flag1 = find(world,classname, "item_flag_team1");
		flag1 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62699, "item_flag_team1"));
		// flag2 = find(world,classname, "item_flag_team2");
		flag2 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62700, "item_flag_team2"));
		// if(flag1 != world && flag1.cnt == FLAG_CARRIED) {
		t0 = flag1 != G->world;
		if (QI(t0))
		{
			t1 = E(flag1)->cnt == G->TRUE_;
		}
		if (t0 && t1)
		{
			// if(flag1.owner == self)
			if (E(flag1)->owner == G->self)
			{
				// sprint(self, "You have the ......... flag!\n");
				qc::sprint(G->self, QSTR(62770, "You have the ......... flag!\n"));
				// else {
				// sprint(self, flag1.owner.netname);
			}
			else
			{
				qc::sprint(G->self, QI(QF(E(E(flag1)->owner)->netname)));
				// n = GetCTFTeam(flag1.owner.steam);
				n = qc::GetCTFTeam(E(E(flag1)->owner)->steam);
				// sprint(self, " of the ");
				qc::sprint(G->self, QSTR(62757, " of the "));
				// sprint(self, n);
				qc::sprint(G->self, n);
				// sprint(self, " team has the ......... flag.\n");
				qc::sprint(G->self, QSTR(62771, " team has the ......... flag.\n"));
				// } else {
				// if(self.steam == flag1.team)
			}
		}
		else
		{
			t1 = E(flag1)->team;
			if (E(G->self)->steam == t1)
			{
				// sprint(self, "Your flag is ");
				qc::sprint(G->self, QSTR(62761, "Your flag is "));
				// else
				// sprint(self, "......... flag is ");
			}
			else
			{
				qc::sprint(G->self, QSTR(62772, "......... flag is "));
				// if(flag1 == world)
			}
			if (flag1 == G->world)
			{
				// sprint(self, "missing!\n");
				qc::sprint(G->self, QSTR(62762, "missing!\n"));
			}
			// if(flag1.cnt == FLAG_AT_BASE)
			if (E(flag1)->cnt == G->cVR_OffHand)
			{
				// sprint(self, "at base.\n");
				qc::sprint(G->self, QSTR(62773, "at base.\n"));
				// else if(flag1.cnt == FLAG_DROPPED)
			}
			else if (E(flag1)->cnt == G->VR_ATT_DAGGER_)
			{
				// sprint(self, "lying about.\n");
				qc::sprint(G->self, QSTR(62764, "lying about.\n"));
				// else
				// sprint(self, " corrupt.\n");
			}
			else
			{
				qc::sprint(G->self, QSTR(62765, " corrupt.\n"));
				// if(flag2 != world && flag2.cnt == FLAG_CARRIED) {
			}
		}
		t0 = flag2 != G->world;
		if (QI(t0))
		{
			t1 = E(flag2)->cnt == G->TRUE_;
		}
		if (t0 && t1)
		{
			// if(flag2.owner == self)
			if (E(flag2)->owner == G->self)
			{
				// sprint(self, "You have the ............ flag.\n");
				qc::sprint(G->self, QSTR(62774, "You have the ............ flag.\n"));
				// else {
				goto s392918;
			}
			// sprint(self, flag2.owner.netname);
			qc::sprint(G->self, QI(QF(E(E(flag2)->owner)->netname)));
			// n = GetCTFTeam(flag2.owner.steam);
			n = qc::GetCTFTeam(E(E(flag2)->owner)->steam);
			// sprint(self, " of the ");
			qc::sprint(G->self, QSTR(62757, " of the "));
			// sprint(self, n);
			qc::sprint(G->self, n);
			// sprint(self, " team has the ............ flag.\n");
			qc::sprint(G->self, QSTR(62775, " team has the ............ flag.\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// if(self.steam == flag1.team)
		if (E(G->self)->steam == E(flag1)->team)
		{
			// sprint(self, "Your flag is ");
			qc::sprint(G->self, QSTR(62761, "Your flag is "));
			// else
			// sprint(self, "............ flag is ");
		}
		else
		{
			qc::sprint(G->self, QSTR(62776, "............ flag is "));
			// if(flag2 == world)
		}
		if (flag2 == G->world)
		{
			// sprint(self, "missing!\n");
			qc::sprint(G->self, QSTR(62762, "missing!\n"));
		}
		// if(flag2.cnt == FLAG_AT_BASE)
		if (E(flag2)->cnt == G->cVR_OffHand)
		{
			// sprint(self, "at base.\n");
			qc::sprint(G->self, QSTR(62773, "at base.\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if(flag2.cnt == FLAG_DROPPED)
		if (E(flag2)->cnt == G->VR_ATT_DAGGER_)
		{
			// sprint(self, "lying about.\n");
			qc::sprint(G->self, QSTR(62764, "lying about.\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// sprint(self, " corrupt.\n");
		qc::sprint(G->self, QSTR(62765, " corrupt.\n"));
	}
	// };
s392918:
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:1550
void place_flag ()
{
	QCPP_ENTERF(8170, 32);
	int t0;
	// self.mdl = self.model;        // so it can be restored on respawn
	QSETI(G->self, fld::mdl, 392920, E(G->self)->model);
	// self.flags = FL_ITEM;        // make extra wide
	QSETF(G->self, fld::flags, 392922, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 392924, G->TRUE_);
	// self.movetype = MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 392926, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 392928, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.origin_z = self.origin_z + 6;
	QSETF(G->self, fld::origin_z, 392932, E(G->self)->origin.z + 6.0f);
	// self.think = TeamFlagThink;
	QSETI(G->self, fld::think, 392934, G->TeamFlagThink);
	// self.touch = TeamFlagTouch;
	QSETI(G->self, fld::touch, 392936, G->TeamFlagTouch);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 392939, G->time + 0.100000001f);
	// self.cnt = FLAG_AT_BASE;
	QSETF(G->self, fld::cnt, 392941, 0.0f);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 392944, E(G->self)->angles);
	// self.effects = self.effects | EF_DIMLIGHT;
	QSETF(G->self, fld::effects, 392948, (float)((int)E(G->self)->effects | (int)G->FL_CLIENT_));
	// if(!droptofloor()) {
	t0 = QI(QBUILTINF(qb::droptofloor));
	if (!t0)
	{
		// dprint("Flag fell out of level at ");
		QBUILTIN(qb::dprint, QSTR(62777, "Flag fell out of level at "));
		// dprint(vtos(self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.oldorigin = self.origin; // save for flag return
	QSETV3(G->self, fld::oldorigin, 392965, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:1574
void place_flagbase (int flg, int cname)
{
	QCPP_ENTERF(8171, 2);
	int oself, t0;
	// teamplay = cvar_hget(cvarh_teamplay);
	G->teamplay = qbi::cvar_hget(G->cvarh_teamplay);
	// oself = self;
	oself = G->self;
	// self = spawn();
	G->self = QBUILTINI(qb::spawn);
	// self.classname = cname;
	QSETI(G->self, fld::classname, 392974, cname);
	// setorigin(self, flg.origin);
	QBUILTIN(qb::setorigin, G->self, E(flg)->origin);
	// self.angles = flg.angles;
	QSETV3(G->self, fld::angles, 392980, E(flg)->angles);
	// precache_model("progs/ctfbase.mdl");
	QBUILTIN(qb::precache_model, QSTR(53459, "progs/ctfbase.mdl"));
	// setmodel(self, "progs/ctfbase.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53459, "progs/ctfbase.mdl"));
	// self.skin = flg.skin;
	QSETF(G->self, fld::skin, 392988, E(flg)->skin);
	// self.team = flg.team;
	QSETF(G->self, fld::team, 392991, E(flg)->team);
	// setsize(self, '-8 -8 0', '8 8 8');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, 0.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.flags = FL_ITEM;        // make extra wide
	QSETF(G->self, fld::flags, 392997, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// self.movetype = MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 392999, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 393001, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.origin_z = self.origin_z + 6;
	QSETF(G->self, fld::origin_z, 393005, E(G->self)->origin.z + 6.0f);
	// if(teamplay == TEAM_CTF_ONEFLAG || teamplay == TEAM_CTF_ALT) {
	if ((G->teamplay == G->AID_LAVA_NAILS_) || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// self.solid = SOLID_TRIGGER;
		QSETF(G->self, fld::solid, 393011, G->TRUE_);
		// self.touch = TeamFlagBaseTouch;
		QSETI(G->self, fld::touch, 393013, G->TeamFlagBaseTouch);
		// } else
		// self.solid = SOLID_NOT;
	}
	else
	{
		QSETF(G->self, fld::solid, 393016, 0.0f);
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
		G->self = oself;
		// return;
		QCPP_LEAVE(); return;
	}
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(8172, 5);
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
		QCPP_LEAVE(); return;
	}
	// if(!deathmatch) {
	if (!QI(G->deathmatch))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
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
		QSETF(G->self, fld::skin, 393067, 0.0f);
		// self.team = TEAM1;
		QSETF(G->self, fld::team, 393069, G->AID_LAVA_NAILS_);
		// place_flagbase(self, "item_flagbase_team1");
		qc::place_flagbase(G->self, QSTR(62780, "item_flagbase_team1"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ALT) {
	if ((G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// self.team = TEAM1;
		QSETF(G->self, fld::team, 393081, G->AID_LAVA_NAILS_);
		// self.items = IT_KEY2;
		QSETF(G->self, fld::items, 393083, G->QVR_VRBITS0_MAINHAND_BUSY_);
		// precache_model("progs/ctfmodel.mdl");
		QBUILTIN(qb::precache_model, QSTR(53460, "progs/ctfmodel.mdl"));
		// setmodel(self, "progs/ctfmodel.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53460, "progs/ctfmodel.mdl"));
		// self.skin = 0;
		QSETF(G->self, fld::skin, 393090, 0.0f);
		// precache_sound("misc/flagtk.wav");        // flag taken
		QBUILTIN(qb::precache_sound, QSTR(62779, "misc/flagtk.wav"));
		// precache_sound("misc/flagcap.wav");    // flag capture
		QBUILTIN(qb::precache_sound, QSTR(62728, "misc/flagcap.wav"));
		// precache_sound("misc/flagret.wav");    // flag return
		QBUILTIN(qb::precache_sound, QSTR(62781, "misc/flagret.wav"));
		// self.noise = "misc/flagtk.wav";
		QSETI(G->self, fld::noise, 393098, QSTR(62779, "misc/flagtk.wav"));
		// self.noise1 = "misc/flagret.wav";
		QSETI(G->self, fld::noise1, 393100, QSTR(62781, "misc/flagret.wav"));
		// setsize(self, '-16 -16 0', '16 16 74');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 74.0f));
		// self.nextthink = time + 0.2;    // items start after other solids
		QSETF(G->self, fld::nextthink, 393107, G->time + 0.200000003f);
		// self.think = place_flag;
		QSETI(G->self, fld::think, 393109, G->place_flag);
		// place_flagbase(self, "item_flagbase_team1");
		qc::place_flagbase(G->self, QSTR(62780, "item_flagbase_team1"));
		// };
		QCPP_LEAVE(); return;
	}
	// remove(self); // not teamplay or deathmatch
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(8173, 5);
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
		QCPP_LEAVE(); return;
	}
	// if(!deathmatch) {
	if (!QI(G->deathmatch))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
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
		QSETF(G->self, fld::team, 393150, G->VR_GRAB_GRENADE_POUCH_);
		// self.skin = 1;
		QSETF(G->self, fld::skin, 393152, 1.0f);
		// place_flagbase(self, "item_flagbase_team2");
		qc::place_flagbase(G->self, QSTR(62782, "item_flagbase_team2"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ALT) {
	if ((G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// self.team = TEAM2;
		QSETF(G->self, fld::team, 393164, G->VR_GRAB_GRENADE_POUCH_);
		// self.items = IT_KEY1;
		QSETF(G->self, fld::items, 393166, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		// precache_model("progs/ctfmodel.mdl");
		QBUILTIN(qb::precache_model, QSTR(53460, "progs/ctfmodel.mdl"));
		// setmodel(self, "progs/ctfmodel.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53460, "progs/ctfmodel.mdl"));
		// self.skin = 1;
		QSETF(G->self, fld::skin, 393173, 1.0f);
		// precache_sound("misc/flagtk.wav");        // flag taken
		QBUILTIN(qb::precache_sound, QSTR(62779, "misc/flagtk.wav"));
		// precache_sound("misc/flagcap.wav");    // flag capture
		QBUILTIN(qb::precache_sound, QSTR(62728, "misc/flagcap.wav"));
		// precache_sound("misc/flagret.wav");    // flag return
		QBUILTIN(qb::precache_sound, QSTR(62781, "misc/flagret.wav"));
		// self.noise = "misc/flagtk.wav";
		QSETI(G->self, fld::noise, 393181, QSTR(62779, "misc/flagtk.wav"));
		// self.noise1 = "misc/flagret.wav";
		QSETI(G->self, fld::noise1, 393183, QSTR(62781, "misc/flagret.wav"));
		// setsize(self, '-16 -16 0', '16 16 74');
		QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 74.0f));
		// self.nextthink = time + 0.2;    // items start after other solids
		QSETF(G->self, fld::nextthink, 393190, G->time + 0.200000003f);
		// self.think = place_flag;
		QSETI(G->self, fld::think, 393192, G->place_flag);
		// place_flagbase(self, "item_flagbase_team2");
		qc::place_flagbase(G->self, QSTR(62782, "item_flagbase_team2"));
		// };
		QCPP_LEAVE(); return;
	}
	// remove(self); // not teamplay or deathmatch
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(8174, 5);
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
		QCPP_LEAVE(); return;
	}
	// if(cvar_hget(cvarh_teamplay) != TEAM_CTF_ONEFLAG) {
	if (qbi::cvar_hget(G->cvarh_teamplay) != G->AID_LAVA_NAILS_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.team = 0; // no team
	QSETF(G->self, fld::team, 393227, 0.0f);
	// self.items = IT_KEY1 | IT_KEY2;
	QSETF(G->self, fld::items, 393229, 393216.0f);
	// precache_model("progs/ctfmodel.mdl");        // PGM 01/18/97
	QBUILTIN(qb::precache_model, QSTR(53460, "progs/ctfmodel.mdl"));
	// setmodel(self, "progs/ctfmodel.mdl");    // PGM 01/18/97
	QBUILTIN(qb::setmodel, G->self, QSTR(53460, "progs/ctfmodel.mdl"));
	// self.skin = 2;
	QSETF(G->self, fld::skin, 393236, 2.0f);
	// precache_sound("misc/flagtk.wav");        // flag taken
	QBUILTIN(qb::precache_sound, QSTR(62779, "misc/flagtk.wav"));
	// precache_sound("misc/flagcap.wav");    // flag capture
	QBUILTIN(qb::precache_sound, QSTR(62728, "misc/flagcap.wav"));
	// precache_sound("misc/flagret.wav");    // flag return
	QBUILTIN(qb::precache_sound, QSTR(62781, "misc/flagret.wav"));
	// self.noise = "misc/flagtk.wav";
	QSETI(G->self, fld::noise, 393244, QSTR(62779, "misc/flagtk.wav"));
	// self.noise1 = "misc/flagret.wav";
	QSETI(G->self, fld::noise1, 393246, QSTR(62781, "misc/flagret.wav"));
	// setsize(self, '-16 -16 0', '16 16 74');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 74.0f));
	// self.nextthink = time + 0.2;    // items start after other solids
	QSETF(G->self, fld::nextthink, 393253, G->time + 0.200000003f);
	// self.think = place_flag;
	QSETI(G->self, fld::think, 393255, G->place_flag);
	// place_flagbase(self, "item_flagbase");
	qc::place_flagbase(G->self, QSTR(62784, "item_flagbase"));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_player_team1 (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for CTF games team 1.
*/
// rogue_teamplay.qc:1747
void info_player_team1 ()
{
	QCPP_ENTERF(8175, 1);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_player_team2 (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for CTF games team 2.
*/
// rogue_teamplay.qc:1755
void info_player_team2 ()
{
	QCPP_ENTERF(8176, 1);
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:1760
void TeamSetUpdate ()
{
	QCPP_ENTERF(8177, 2);
	// nextteamupdtime = time + CTF_UPDATE_TIME;
	G->nextteamupdtime = G->time + G->TOOCLOSE_CHARMER_DISTANCE_;
	// };
	QCPP_LEAVE(); return;
}

// rogue_teamplay.qc:1765
void TeamCheckUpdate ()
{
	QCPP_ENTERF(8178, 6);
	float total1, total2, total3, t0;
	int p, s, ts1, ts2, ts3;
	// if(nextteamupdtime > time || teamplay < 1 || !deathmatch)
	t0 = (G->nextteamupdtime > G->time) || (G->teamplay < 1.0f);
	if (t0 || (!G->deathmatch))
	{
		// return;
		QCPP_LEAVE(); return;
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
			QCPP_LOOP(2);
			if (!(p != G->world)) break;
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
			QCPP_LEAVE(); return;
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
				QCPP_LEAVE(); return;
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
				QCPP_LEAVE(); return;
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
				QCPP_LEAVE(); return;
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
				QCPP_LEAVE(); return;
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
				QCPP_LEAVE(); return;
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
				QCPP_LEAVE(); return;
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
	QCPP_LEAVE(); return;
}

/*QUAKED func_ctf_wall (0 .5 .8) ?
This is just a solid wall if not inhibitted
Only appears in CTF teamplay
*/
// rogue_teamplay.qc:1889
void func_ctf_wall ()
{
	QCPP_ENTERF(8179, 2);
	float t0;
	// teamplay = cvar_hget(cvarh_teamplay);
	G->teamplay = qbi::cvar_hget(G->cvarh_teamplay);
	// if(teamplay == TEAM_CTF || teamplay == TEAM_CTF_ONEFLAG ||
	t0 = (G->teamplay == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (G->teamplay == G->AID_LAVA_NAILS_);
	// teamplay == TEAM_CTF_ALT) {
	if (t0 || (G->teamplay == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// self.angles = '0 0 0';
		QSETV3(G->self, fld::angles, 393520, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.movetype = MOVETYPE_PUSH;    // so it doesn't get pushed by anything
		QSETF(G->self, fld::movetype, 393522, G->AID_PLASMA_);
		// self.solid = SOLID_BSP;
		QSETF(G->self, fld::solid, 393524, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel(self, self.model);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
		// };
		QCPP_LEAVE(); return;
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void GetTeamColor ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::GetTeamColor (F(OFS_PARM0));
}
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
void TossBackpack ()
{
	float *const qg = qcvm->globals;
	qc::TossBackpack ();
	QCPP_DONEG();
}
void Team_weapon_touch ()
{
	float *const qg = qcvm->globals;
	qc::Team_weapon_touch ();
	QCPP_DONEG();
}
void TossWeapon ()
{
	float *const qg = qcvm->globals;
	qc::TossWeapon ();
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
void TeamFlagStatusReport ()
{
	float *const qg = qcvm->globals;
	qc::TeamFlagStatusReport ();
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
