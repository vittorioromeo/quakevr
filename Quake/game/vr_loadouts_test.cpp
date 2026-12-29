// vr_loadouts_test.cpp -- the loadout rules' test (vr_agrunt_test 295), hand-written C++: vr/vr_loadouts.cpp's file and
// pick, and vr_armedrepl.cpp's use of them. A test file: built only with the tests (QVR_TESTS). Its rules are set aside
// and put back; no file is written. Ends on `agtest: test 295 over`.
//   0 the file: a good one read, written and read again; a bad one's rules left out, each said with its line
//   1 the pick: the order, each condition, the hands, what pairs
//   2 no rules, or none that hits: the settings' picks; a seed set by hand deals the same in every run
//   3 the shipped ogre rules' odds on each skill, against the rules' own arithmetic
//   4.. a monster_ogre each shipped ogre rule gives its weapon to: held in its hand, fired (or its launcher, with a drill)
//   then one the map arms itself (no rule), and one no rule hits (its chainsaw and launcher)
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_bi.h"
#include "game_consts.h"
#include "vr_armedkinds.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_loadouts_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_loadouts.hpp"

#ifdef QVR_TESTS

	#include <math.h>
	#include <stdio.h>
	#include <string.h>

namespace
{
namespace bi = game::bi;
namespace lo = qvr::loadouts;
using game::Ent;
using game::Str;

constexpr int kMsgs = 12;
constexpr int kSync = 4; // the cases done in one frame
constexpr int kOgre = 6;
constexpr float kGiveUp = 14.0f; // s: a gun never fired fails, "timed out"

struct LoadoutsTest
{
	int cases; // the case running
	float t0; // its spawn
	float shots0; // its gun's shots then
	float ogres; // vr_agogre as it was
	float skill; // the game's as it was
	lo::Rules* rules; // the rules as they were (kept while the test runs)
	lo::Rules* shipped;
	char msgs[kMsgs][300];
	int msg;
};
LoadoutsTest lt;

char* Message ()
{
	return lt.msgs[lt.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
}

void SetCvar (const char* name, float v)
{
	char* const val = Message ();
	snprintf (val, sizeof lt.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Check (bool ok, const char* what)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

[[nodiscard]] int CodeOf (const char* key)
{
	return lo::weaponCode (lo::weaponOfKey (key));
}

[[nodiscard]] lo::Rule RuleOf (lo::Hand hand, const char* weapon, float chance)
{
	lo::Rule r;
	r.hand = hand;
	r.weapon = lo::weaponOfKey (weapon);
	r.chance = chance;
	return r;
}

// ---- 0: the file

const char* const kGood =
    "// a comment\n"
    "rule grunt { hand \"main\" weapon \"supershotgun\" chance \"25\" harder \"15\" eligible \"supershotgun\" }\n"
    "rule grunt { hand both weapon nailpistol chance 5.5 }\n"
    "rule ogre { hand \"melee\" weapon \"drill\" chance \"8\" harder \"-4\" owns \"rocket\" instead \"chainsaw\"\n"
    "  map_from \"2\" map_to \"5\" skill_from \"normal\" skill_to \"hard\" }\n"
    "rule ogre { hand \"sidearm\" weapon \"nailgun\" chance \"100\" instead \"none\" }\n";
const char* const kBad =
    "rule grunt { hand \"main\" weapon \"bfg\" chance \"25\" }\n" // 1: no such weapon
    "rule troll { hand \"main\" weapon \"nailgun\" chance \"25\" }\n" // 2: no such kind
    "rule ogre { hand \"left\" weapon \"nailgun\" chance \"25\" }\n" // 3: no such hand
    "rule ogre { hand \"main\" weapon \"nailgun\" chance \"125\" }\n" // 4: over 100
    "rule ogre { hand \"main\" weapon \"nailgun\" }\n" // 5: no chance
    "rule ogre { hand \"melee\" weapon \"nailgun\" chance \"5\" }\n" // 6: not a melee weapon
    "rule ogre { hand \"main\" weapon \"nailgun\" chance \"5\" moon \"full\" }\n" // 7: no such key
    "rule ogre { hand \"main\" weapon \"nailgun\" chance \"5\" map_from \"6\" map_to \"2\" }\n" // 8
    "nonsense\n" // 9
    "rule ogre { hand \"sidearm\" weapon \"rocket\" chance \"5\" }\n" // 10: good
    "rule ogre\n" // 11: no {, said at the next word (line 12)
    "rule ogre { hand \"sidearm\" weapon \"shotgun\" chance \"5\" }\n" // 12: good
    "rule ogre { hand \"main\" weapon \"nailgun\" chance \"5\"\n"; // 13: never closed, said at the end

void TestFile ()
{
	lo::Rules good, again, bad;
	za::Vector<za::String> said;
	const int goodProblems = lo::parse (kGood, "good", good);
	const int againProblems = lo::parse (lo::text (good).cStr (), "again", again);
	const bool counts = good.kinds[0].size () == 2 && good.kinds[kOgre].size () == 2;
	bool values = false;
	if (counts)
	{
		const lo::Rule &a = good.kinds[0][0], &b = good.kinds[0][1], &c = good.kinds[kOgre][0], &d = good.kinds[kOgre][1];
		values = a.hand == lo::Hand::Main && lo::weaponCode (a.weapon) == WID_SUPER_SHOTGUN && a.chance == 25.0f &&
		         a.harder == 15.0f && a.eligible == a.weapon && a.owns == lo::anyWeapon && a.instead == lo::anyWeapon &&
		         b.hand == lo::Hand::Both && b.chance == 5.5f && c.hand == lo::Hand::Melee && c.harder == -4.0f &&
		         lo::weaponCode (c.owns) == WID_ROCKET_LAUNCHER && lo::weaponCode (c.instead) == WID_CHAINSAW &&
		         c.mapFrom == 2 && c.mapTo == 5 && c.skillFrom == 1 && c.skillTo == 2 && d.instead == lo::emptyHanded;
	}
	char* what = Message ();
	snprintf (what,
	          sizeof lt.msgs[0],
	          "loadouts: a good file: %d problems, %d grunt and %d ogre rules, their values %s; written and read again: %d "
	          "problems, %s",
	          goodProblems,
	          (int)good.kinds[0].size (),
	          (int)good.kinds[kOgre].size (),
	          values ? "right" : "WRONG",
	          againProblems,
	          lo::same (good, again) ? "the same" : "DIFFERENT");
	Check (goodProblems == 0 && counts && values && againProblems == 0 && lo::same (good, again), what);

	const int problems = lo::parse (kBad, "bad", bad, &said);
	const int lines[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 14};
	constexpr int wanted = sizeof lines / sizeof lines[0];
	int right = 0;
	for (int i = 0; i < wanted && i < (int)said.size (); i++)
	{
		char start[16];
		snprintf (start, sizeof start, "bad:%d: ", lines[i]);
		right += strncmp (said[i].cStr (), start, strlen (start)) == 0;
	}
	what = Message ();
	snprintf (what,
	          sizeof lt.msgs[0],
	          "loadouts: a bad file: %d problems (of %d), %d at their lines, %d ogre rules left (of 2)",
	          problems,
	          wanted,
	          right,
	          (int)bad.kinds[kOgre].size ());
	Check (problems == wanted && right == wanted && bad.kinds[kOgre].size () == 2 && bad.kinds[0].empty (), what);
}

// ---- 1: the pick

[[nodiscard]] bool SomeEligible (int code)
{
	return code == WID_ROCKET_LAUNCHER;
}
[[nodiscard]] bool SomeOwned (int code)
{
	return code == WID_LIGHTNING;
}
[[nodiscard]] bool AnyHeld (int, int)
{
	return true;
}
[[nodiscard]] bool AnyPairs (int, int code, int code2)
{
	return code != WID_ROCKET_LAUNCHER && code2 != WID_ROCKET_LAUNCHER; // (as a big gun)
}

// What rules `a` (and `b`) give an ogre's {chainsaw, AD launcher}, or that pair on a different kind.
[[nodiscard]] lo::Loadout Applied (const lo::Rule& a, const lo::Rule* b, int skill, int map, int kind = kOgre)
{
	lo::Rules rules;
	rules.kinds[kind].pushBack (a);
	if (b)
	{
		rules.kinds[kind].pushBack (*b);
	}
	lo::set (rules);
	lo::Loadout got {.code = WID_CHAINSAW, .code2 = WID_ADGRENADE};
	lo::apply (kind,
	           {.skill = skill, .map = map, .eligible = SomeEligible, .owns = SomeOwned, .holds = AnyHeld, .pairs = AnyPairs},
	           12345,
	           got);
	return got;
}

void TestPick ()
{
	int bad = 0;
	const auto left = [&bad] (const lo::Rule& r, int skill, int map, bool hits)
	{ bad += (Applied (r, nullptr, skill, map).code2 == WID_NAILGUN) != hits; };
	lo::Rule r = RuleOf (lo::Hand::Sidearm, "nailgun", 100.0f);
	left (r, 0, 1, true);
	r.eligible = lo::weaponOfKey ("rocket");
	left (r, 0, 1, true);
	r.eligible = lo::weaponOfKey ("lightning");
	left (r, 0, 1, false);
	r.eligible = lo::anyWeapon;
	r.owns = lo::weaponOfKey ("lightning");
	left (r, 0, 1, true);
	r.owns = lo::weaponOfKey ("rocket");
	left (r, 0, 1, false);
	r.owns = lo::anyWeapon;
	r.instead = lo::weaponOfKey ("adgrenade");
	left (r, 0, 1, true);
	r.instead = lo::weaponOfKey ("grenade");
	left (r, 0, 1, true); // legacy ogre sidearm rules
	bad += Applied (r, nullptr, 0, 1, 0).code2 != WID_ADGRENADE; // grunt: still an exact match
	r.instead = lo::emptyHanded;
	left (r, 0, 1, false);
	r.instead = lo::anyWeapon;
	r.mapFrom = 3;
	r.mapTo = 4;
	left (r, 0, 2, false);
	left (r, 0, 3, true);
	left (r, 0, 4, true);
	left (r, 0, 5, false);
	left (r, 0, 0, false); // (a map with no number)
	r.mapFrom = r.mapTo = 0;
	r.skillFrom = 1;
	r.skillTo = 2;
	left (r, 0, 1, false);
	left (r, 1, 1, true);
	left (r, 2, 1, true);
	left (r, 3, 1, false);
	r = RuleOf (lo::Hand::Sidearm, "nailgun", 0.0f);
	left (r, 0, 1, false);
	r.harder = 100.0f;
	left (r, 3, 1, true); // (0 + 100 on Nightmare)
	left (r, 0, 1, false);

	// the order; a right hand's rule and a left one's; what does not pair
	const lo::Rule first = RuleOf (lo::Hand::Sidearm, "shotgun", 100.0f),
	               second = RuleOf (lo::Hand::Sidearm, "nailgun", 100.0f);
	const lo::Loadout order = Applied (first, &second, 0, 1);
	const lo::Rule drill = RuleOf (lo::Hand::Melee, "drill", 100.0f), rocket = RuleOf (lo::Hand::Sidearm, "rocket", 100.0f);
	const lo::Loadout hands = Applied (second, &drill, 0, 1), unpaired = Applied (rocket, &second, 0, 1);
	const lo::Loadout big = Applied (RuleOf (lo::Hand::Main, "rocket", 100.0f), nullptr, 0, 1);
	const lo::Loadout both = Applied (RuleOf (lo::Hand::Both, "nailgun", 100.0f), &first, 0, 1);
	const bool orders = order.code2 == WID_SHOTGUN && order.rule2 == 0 && order.code == WID_CHAINSAW && order.rule == -1;
	const bool handed = hands.code == CodeOf ("drill") && hands.code2 == WID_NAILGUN && hands.rule == 1 && hands.rule2 == 0;
	const bool paired = unpaired.code2 == WID_NAILGUN && big.code == WID_ROCKET_LAUNCHER && big.code2 == 0;
	const bool boths = both.code == WID_NAILGUN && both.code2 == WID_NAILGUN && both.rule == 0 && both.rule2 == 0;
	char* const what = Message ();
	snprintf (what,
	          sizeof lt.msgs[0],
	          "loadouts: the pick: %d of the conditions wrong; the first rule that hits %s, a rule for each hand %s, what pairs "
	          "%s, both hands %s",
	          bad,
	          orders ? "right" : "WRONG",
	          handed ? "right" : "WRONG",
	          paired ? "right" : "WRONG",
	          boths ? "right" : "WRONG");
	Check (bad == 0 && orders && handed && paired && boths, what);
}

// ---- 2: no rules

[[nodiscard]] uint32_t PicksHash (QG_VIEW* G, int kind)
{
	uint32_t h = 2166136261u;
	for (int i = 0; i < 100; i++)
	{
		qc::VR_AGR_Pick ((float)kind, glm::vec3 (float (i * 37), float (i * 911 % 4096), 64.0f));
		for (const float v : {G->vr_agr_code, G->vr_agr_code2, G->vr_agr_gunaxe, G->vr_agr_s1})
		{
			h = (h ^ (uint32_t)v) * 16777619u;
		}
	}
	return h;
}

void TestNoRules (QG_VIEW* G)
{
	lo::Rules never, always;
	for (int kind = 0; kind < lo::kindCount; kind++)
	{
		never.kinds[kind].pushBack (RuleOf (lo::Hand::Main, "nailgun", 0.0f));
		always.kinds[kind].pushBack (RuleOf (lo::Hand::Main, "nailgun", 100.0f));
	}
	int sameNever = 0, otherAlways = 0;
	uint32_t none[lo::kindCount];
	for (int kind = 0; kind < lo::kindCount; kind++)
	{
		lo::set ({});
		none[kind] = PicksHash (G, kind);
		lo::set (never);
		sameNever += PicksHash (G, kind) == none[kind];
		lo::set (always);
		otherAlways += PicksHash (G, kind) != none[kind];
	}
	lo::set ({});
	qc::VR_AGR_Pick (armed::ogre, glm::vec3 (1.0f, 2.0f, 3.0f));
	const bool ogre = G->vr_agr_code == WID_CHAINSAW && G->vr_agr_code2 == WID_ADGRENADE;
	char* what = Message ();
	snprintf (what,
	          sizeof lt.msgs[0],
	          "loadouts: no rule that hits: the settings' picks for %d of %d kinds (one that always hits: other for %d); an "
	          "ogre's %g and %g",
	          sameNever,
	          lo::kindCount,
	          otherAlways,
	          G->vr_agr_code,
	          G->vr_agr_code2);
	Check (sameNever == lo::kindCount && otherAlways == lo::kindCount && ogre, what);

	// The run's seed changes them; one set by hand does not let it.
	lo::set (*lt.shipped);
	const float content = G->vr_map_content_seed, set = qvr::vr_agrunt_repl_seed.value;
	uint32_t got[2][2];
	for (int hand = 0; hand < 2; hand++)
	{
		SetCvar ("vr_agrunt_repl_seed", hand ? 7.0f : 0.0f);
		for (int run = 0; run < 2; run++)
		{
			G->vr_map_content_seed = run ? 777.0f : 12345.0f;
			got[hand][run] = PicksHash (G, kOgre);
		}
	}
	G->vr_map_content_seed = content;
	SetCvar ("vr_agrunt_repl_seed", set);
	what = Message ();
	snprintf (what,
	          sizeof lt.msgs[0],
	          "loadouts: two runs' ogres %s; with vr_agrunt_repl_seed 7 %s",
	          got[0][0] != got[0][1] ? "differ" : "are THE SAME",
	          got[1][0] == got[1][1] ? "are the same" : "DIFFER");
	Check (got[0][0] != got[0][1] && got[1][0] == got[1][1], what);
}

// ---- 3: the odds

void TestOdds ()
{
	lo::set (*lt.shipped);
	constexpr int rolls = 4000;
	const za::Vector<lo::Rule>& rules = lo::of (kOgre);
	int stock[2][lo::skillCount];
	float worst = 0.0f;
	for (int arms = 0; arms < 2; arms++) // (all the weapons, none)
	{
		for (int skill = 0; skill < lo::skillCount; skill++)
		{
			lo::Odds odds;
			qc::VR_AGR_Odds (kOgre, skill, 7, arms ? lo::Arms::None : lo::Arms::All, rolls, odds);
			float right = 1.0f, left = 1.0f; // (the chance no rule before hit)
			for (int i = 0; i < (int)rules.size (); i++)
			{
				const lo::Rule& r = rules[i];
				const int eligible = r.eligible == lo::anyWeapon ? 0 : lo::weaponCode (r.eligible);
				const bool can = eligible == 0 || !arms || eligible == WID_SHOTGUN;
				float& rest = lo::leftHand (kOgre, r.hand) ? left : right;
				const float p = can ? lo::chanceOn (r, skill) / 100.0f : 0.0f;
				worst = fmaxf (worst, fabsf (odds.rule[i] / (float)rolls - rest * p));
				rest *= 1.0f - p;
			}
			stock[arms][skill] = odds.right[lo::weaponOfCode (WID_CHAINSAW)] * 100 / rolls;
			const int launcher = odds.left[lo::weaponOfCode (WID_ADGRENADE)] * 100 / rolls;
			worst = fmaxf (worst, fabsf (launcher / 100.0f - left));
			stock[arms][skill] = stock[arms][skill] * launcher / 100; // (both its own)
		}
	}
	char* const what = Message ();
	snprintf (what,
	          sizeof lt.msgs[0],
	          "loadouts: the shipped ogres: chainsaw and launcher %d %d %d %d%% Easy to Nightmare with every weapon, %d %d %d "
	          "%d%% with none; the worst odds %.1f%% off the rules'",
	          stock[0][0],
	          stock[0][1],
	          stock[0][2],
	          stock[0][3],
	          stock[1][0],
	          stock[1][1],
	          stock[1][2],
	          stock[1][3],
	          worst * 100.0f);
	bool falls = true;
	for (int skill = 1; skill < lo::skillCount; skill++)
	{
		falls = falls && stock[0][skill] < stock[0][skill - 1];
	}
	Check (!rules.empty () && worst < 0.025f && falls && stock[0][3] >= 50 && stock[1][3] < 100, what);
}

// A monster_ogre as a map's, `dist` ahead of the player; `mapWeapon`: the map's own `weapon`.
[[nodiscard]] Ent SpawnOgre (QG_VIEW* G, float dist, float mapWeapon)
{
	const Ent p = G->vr_agt_player, oldself = G->self;
	bi::makevectors (glm::vec3 (0.0f, E (p)->angles.y, 0.0f));
	const glm::vec3 fw = G->v_forward;
	bi::traceline (E (p)->origin, E (p)->origin + fw * dist, 1.0f, p);
	const glm::vec3 at = G->trace_endpos - fw * 40.0f;
	const Ent e = bi::spawn ();
	G->self = e;
	e.set (&qfields::classname, Str (PR_SetEngineString ("monster_ogre")));
	bi::setorigin (e, at);
	e.set (&qfields::angles, glm::vec3 (0.0f, E (p)->angles.y + 180.0f, 0.0f));
	e.set (&qfields::weapon, mapWeapon);
	qc::monster_ogre (e);
	G->self = oldself;
	return e;
}
} // namespace

namespace qc
{

void VR_AGLO_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const int c = lt.cases;
	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)
	if (c == 0 && !lt.rules)
	{
		lt.rules = new lo::Rules (lo::current ());
		lt.shipped = new lo::Rules;
		if (!lo::readFile (true, *lt.shipped))
		{
			Check (false, "loadouts: no data/loadouts_default.txt");
		}
		lt.ogres = qvr::vr_agogre.value;
		lt.skill = G->skill;
		SetCvar ("vr_agogre", 1.0f);
	}
	const za::Vector<lo::Rule>& shipped = lt.shipped->kinds[kOgre];
	const int given = (int)shipped.size (), k = c - kSync;
	if (c < kSync)
	{
		c == 0 ? TestFile () : c == 1 ? TestPick () : c == 2 ? TestNoRules (G) : TestOdds ();
		lt.cases++;
		return;
	}
	if (k >= given + 2)
	{
		lo::set (*lt.rules);
		delete lt.rules;
		delete lt.shipped;
		lt.rules = lt.shipped = nullptr;
		SetCvar ("vr_agogre", lt.ogres);
		SetCvar ("vr_agrunt_test", 0.0f);
		E (p)->flags = (float)((int)E (p)->flags & ~128);
		lt.cases = 0;
		return;
	}
	const lo::Rule* const rule = k < given ? &shipped[k] : nullptr;
	const bool left = rule && lo::leftHand (kOgre, rule->hand);
	if (G->vr_agt_step == 0.0f)
	{
		// Only this rule, always, whatever the map and the player; for the map's own weapon, all of them always.
		lo::Rules rules;
		for (int i = 0; i < given; i++)
		{
			if (i == k || k == given)
			{
				lo::Rule r = shipped[i];
				r.chance = 100.0f;
				r.harder = 0.0f;
				r.eligible = lo::anyWeapon;
				r.mapFrom = 0;
				rules.kinds[kOgre].pushBack (r);
			}
		}
		lo::set (rules);
		G->vr_agt_grunt = SpawnOgre (G, 440.0f, k == given ? (float)WID_LIGHTNING : 0.0f);
		lt.t0 = G->time;
		lt.shots0 = -1.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	const Ent g_ = G->vr_agt_grunt;
	// (.vr_ag_left: the hand its prop is in; with a saw in the right one, .vr_ag_prop is the gun in its left)
	const Ent one = E (g_)->vr_ag_prop, two = E (g_)->vr_ag_prop2;
	const bool swapped = one && E (one)->vr_ag_left != 0.0f;
	const Ent right = swapped ? two : one, other = swapped ? one : two;
	const Ent gun = other ? other : right;
	if (G->vr_agt_step == 1.0f)
	{
		if (G->time - lt.t0 < 0.5f)
		{
			return; // (it stands, armed)
		}
		lt.shots0 = E (gun)->vr_ag_total_shots;
		qc::VR_AGT_Hunt (g_);
		G->vr_agt_step = 2.0f;
		return;
	}
	const float shots = E (gun)->vr_ag_total_shots - lt.shots0;
	if (shots < 1.0f && G->time - lt.t0 < kGiveUp && E (g_)->health > 0.0f)
	{
		return;
	}
	(void)qc::VR_AG_Decode ((float)(rule ? lo::weaponCode (rule->weapon) : k == given ? WID_LIGHTNING : WID_CHAINSAW));
	const float wid = G->vr_ag_dec_wid, flags = G->vr_ag_dec_flags;
	const Ent hand = left ? other : right;
	const bool holds = hand && E (hand)->weapon == wid && E (hand)->weaponflags == flags && E (hand)->modelindex > 0.0f;
	// (the hand no rule gave: its own)
	const bool rest = k == given ? !other
	                  : left     ? right && E (right)->weapon == WID_CHAINSAW
	                             : other && E (other)->weapon == WID_ADGRENADE;
	char* const what = Message ();
	snprintf (what,
	          sizeof lt.msgs[0],
	          "loadouts: an ogre %s: %s: right %g (flags %g), left %g; %g shots in %.1f s%s",
	          rule         ? "by a rule"
	          : k == given ? "the map arms"
	                       : "no rule hits",
	          rule         ? lo::weaponTitle (rule->weapon)
	          : k == given ? "Lightning Gun"
	                       : "its own",
	          right ? E (right)->weapon : -1.0f,
	          right ? E (right)->weaponflags : -1.0f,
	          other ? E (other)->weapon : -1.0f,
	          shots,
	          G->time - lt.t0,
	          shots < 1.0f ? " (timed out)" : "");
	Check (E (g_)->vr_ag_kind == armed::ogre && holds && rest && shots >= 1.0f, what);
	if (!rule && k != given)
	{
		const float rounds = qbi::min_ (20.0f, qbi::max_ (1.0f, qbi::rint (qvr::vr_agogre_ammo.value)));
		Check (other && other->vr_ag_native && other->weaponinst && other->weaponinst->wi_clip == rounds,
		       "loadouts: ogre firing leaves the configured pickup charge intact");
		if (other)
		{
			const Ent inst = other->weaponinst;
			if (other != one)
				qc::VR_AG_Swap (g_);
			const Ent drop = qc::VR_AG_DropHeld (g_, glm::vec3 (0.0f));
			Check (drop && drop->weapon == WID_ADGRENADE && inst && drop->weaponinst == inst && inst->wi_clip == rounds,
			       "loadouts: disarming the ogre drops that same charged launcher");
			if (drop)
				bi::remove (drop);
		}
	}
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	lt.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
