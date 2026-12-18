// vr_humscheme_test.cpp -- nailgrey's test (vr_agrunt_test 276), hand-written C++: every armed humanoid's recolour goes
// by its weapon's ammo class (his 2026-12-04: "shotgun -> regular, nails -> grey, cells -> blue, rockets -> red, poison ->
// green, flame -> orange"; vr_humrepl.cpp VR_HUM_Category, quakevr/humlook.txt, archive/ROUND26.md "nailgrey").
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS). Ends on `agtest: test 276 over`.
//   the categories: VR_HUM_Category of every ranged weapon id (AD's and the mission packs' too, no spawn needed)
//   phases 0-3: a row of grunts, enforcers, knights, death knights, one per weapon (the shotguns, the nailguns, the nail
//     pistol, the launchers, the thunderbolt, the flare gun; AD's flamethrower and poison sprayer with AD's data), no
//     elites: each armed, its look's category its weapon's; then vr_humlook_schemetest (the client's drawn dye, its
//     skins' and packs' texels): each body's clothes and worn pack read as its category's scheme
//   phase 4: an elite of each kind with a nail weapon: its clothes the elite row's (dyetest's), its pack still grey
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_humscheme_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/cvars/vr_cvars_test.hpp"
#include "../vr/cvars/vr_cvars_misc_h.hpp"
#include "../vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kPhases = 5;
constexpr int kMaxRow = 12;
constexpr int kMsgs = 16;
constexpr int kWaitFrames = 360; // frames a row may take to be armed and known to the client (a safety net: FAIL)
constexpr int kSettleFrames = 8; // ... at least (their worn packs' looks come with their wearers')
constexpr int kAttrElite = 2; // (VR_ATTR_ELITE)

// The weapon ids' categories (VR_HUM_CAT_*: 1 explosive, 2 energy, 3 flame, 4 poison, 5 shells, 6 nails).
struct WidCat
{
	int wid;
	int cat;
};
constexpr WidCat kCats[] = {
    {WID_SHOTGUN, 5},          {WID_SUPER_SHOTGUN, 5}, {WID_ADDEFENDER, 5},      {WID_ADCROSSBOW, 5},
    {WID_REVOLVER, 5},         {WID_NAILGUN, 6},       {WID_SUPER_NAILGUN, 6},   {WID_NAILPISTOL, 6},
    {WID_GRENADE_LAUNCHER, 1}, {WID_PROXIMITY_GUN, 1}, {WID_ROCKET_LAUNCHER, 1}, {WID_ADROCKET, 1},
    {WID_ADGRENADE, 1},        {WID_LIGHTNING, 2},     {WID_LASER_CANNON, 2},    {WID_MJOLNIR, 2},
    {WID_ADPLASMA, 2},         {WID_ADCENTURION, 2},   {WID_ENFRIFLE, 2},        {WID_ADPYRO, 3},
    {WID_FLAREGUN, 3},         {WID_ADFUMIGATOR, 4},
};
// A row's weapons (phases 0-3): every nail weapon, a shotgun, and one of each other scheme (AD's two with AD's data).
constexpr int kRow[] = {WID_SHOTGUN,
                        WID_SUPER_SHOTGUN,
                        WID_NAILGUN,
                        WID_SUPER_NAILGUN,
                        WID_NAILPISTOL,
                        WID_GRENADE_LAUNCHER,
                        WID_ROCKET_LAUNCHER,
                        WID_LIGHTNING,
                        WID_FLAREGUN,
                        WID_ADPYRO,
                        WID_ADFUMIGATOR};
constexpr int kElite[4] = {WID_NAILGUN, WID_SUPER_NAILGUN, WID_NAILPISTOL, WID_NAILGUN};
const char* const kKinds[4] = {"grunt", "enforcer", "knight", "death knight"};

struct HumScheme
{
	int phase;
	int step;
	int frames;
	int n; // the row's size
	Ent row[kMaxRow] {};
	int wid[kMaxRow];
	float keepElite; // vr_elite_spawn_chance as it was
	float keepFlags; // the player's flags
	char msgs[kMsgs][300];
	int msg;
};
HumScheme hs;

int CategoryOf (int wid)
{
	for (const WidCat& c : kCats)
		if (c.wid == wid)
			return c.cat;
	return 0;
}

void Check (bool ok, const char* text)
{
	char* const what = hs.msgs[hs.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (what, sizeof hs.msgs[0], "%s", text);
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

void SetCvar (const char* name, float v)
{
	char* val = hs.msgs[hs.msg++ % kMsgs];
	snprintf (val, sizeof hs.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Localcmd (const char* text)
{
	char* const cmd = hs.msgs[hs.msg++ % kMsgs];
	snprintf (cmd, sizeof hs.msgs[0], "%s", text);
	bi::localcmd (Str (PR_SetEngineString (cmd)));
}

void RemoveRow ()
{
	for (int i = 0; i < hs.n; i++)
	{
		const Ent g = hs.row[i];
		if (!g)
			continue;
		if (E (g)->vr_wp_pack)
			bi::remove (E (g)->vr_wp_pack);
		qc::VR_AGT_Remove (g);
		hs.row[i] = Ent ();
	}
	hs.n = 0;
}
} // namespace

namespace qc
{

void VR_HUMS_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const bool ad = qc::VR_ADGun_Available () != 0.0f;
	char line[300];

	if (hs.step == 0)
	{
		if (hs.phase == 0)
		{
			hs.keepElite = qbi::cvar_hget (G->cvarh_vr_elite_spawn_chance);
			hs.keepFlags = E (p)->flags;
			SetCvar ("vr_elite_spawn_chance", 0.0f);
			// (fr_foes: the settings reset, as resetall and a batch's next case do: the Texture Studio's sliders at their
			// defaults must not be laid into the row they show, the grunt's explosive clothes, whose dye then was none)
			Localcmd (
			    "reset vr_humstudio_r;reset vr_humstudio_g;reset vr_humstudio_b;reset vr_humstudio_strength;"
			    "reset vr_humstudio_light;reset vr_humstudio_tint\n");
		}
		if (hs.phase >= kPhases)
		{
			SetCvar ("vr_elite_spawn_chance", hs.keepElite);
			E (p)->flags = hs.keepFlags;
			SetCvar ("vr_agrunt_test", 0.0f);
			hs.phase = 0;
			return;
		}
		E (p)->flags = (float)((int)E (p)->flags | 64 | 128); // (FL_NOTARGET: they stand; FL_GODMODE)
		G->vr_att_dist = 230.0f;
		hs.n = 0;
		if (hs.phase < 4)
		{
			for (const int w : kRow)
				if (ad || (w != WID_ADPYRO && w != WID_ADFUMIGATOR))
					hs.wid[hs.n++] = w;
			for (int i = 0; i < hs.n; i++)
				hs.row[i] = qc::VR_ATT_Spawn ((float)hs.phase, (float)hs.wid[i], (i - (hs.n - 1) * 0.5f) * 44.0f, 0.0f);
		}
		else
		{
			for (int k = 0; k < 4; k++)
			{
				hs.wid[k] = kElite[k];
				hs.row[k] = qc::VR_ATT_Spawn ((float)k, (float)kElite[k], (k - 1.5f) * 60.0f, (float)kAttrElite);
			}
			hs.n = 4;
		}
		G->vr_att_dist = 0.0f;
		if (hs.phase == 0 && hs.n > 0 && hs.row[0])
		{
			// (the categories, every ranged weapon id: AD's and the mission packs' too; the grunt's own kind for "own")
			int bad = 0;
			int firstBad = -1, firstGot = 0;
			for (const WidCat& c : kCats)
			{
				const int got = (int)qc::VR_HUM_Category (hs.row[0], (float)c.wid, 0.0f);
				if (got != c.cat && bad++ == 0)
				{
					firstBad = c.wid;
					firstGot = got;
				}
			}
			snprintf (line,
			          sizeof line,
			          "humscheme: every ranged weapon's category (%d ids; wrong %d: the first weapon %d, category %d)",
			          (int)(sizeof kCats / sizeof kCats[0]),
			          bad,
			          firstBad,
			          firstGot);
			Check (bad == 0, line);
		}
		hs.frames = 0;
		hs.step = 1;
		return;
	}
	if (hs.step == 1)
	{
		// (armed, and their looks known to the client: each body's and its worn pack's)
		int armed = 0, packs = 0;
		for (int i = 0; i < hs.n; i++)
		{
			armed += hs.row[i] && E (hs.row[i])->vr_ag != 0.0f ? 1 : 0;
			packs += hs.row[i] && E (hs.row[i])->vr_wp_pack ? 1 : 0;
		}
		hs.frames++;
		const bool ready = armed == hs.n && qvr::vr_humlook_known.value >= (float)(hs.n + packs);
		if ((!ready || hs.frames < kSettleFrames) && hs.frames < kWaitFrames)
			return;
		for (int i = 0; i < hs.n; i++)
		{
			const Ent g = hs.row[i];
			const int look = g ? (int)E (g)->vr_hum_look : 0;
			const int want = CategoryOf (hs.wid[i]);
			const bool elite = (look & 8192) != 0;
			const int kind = hs.phase < 4 ? hs.phase : i;
			const bool ok = g && E (g)->vr_ag != 0.0f && look > 0 && (look & 15) == want &&
			                ((look & 4095) >> 4) == kind && elite == (hs.phase == 4);
			snprintf (line,
			          sizeof line,
			          "humscheme: %s%s with weapon %d: look %d (category %d, want %d), armed %g, a pack %d%s",
			          hs.phase == 4 ? "an elite " : "a ",
			          kKinds[kind],
			          hs.wid[i],
			          look,
			          look & 15,
			          want,
			          g ? E (g)->vr_ag : 0.0f,
			          g && E (g)->vr_wp_pack ? 1 : 0,
			          ready ? "" : ": timed out waiting for the row (armed, the client's looks)");
			Check (ok, line);
		}
		SetCvar ("vr_test_humlook_scheme", -1.0f);
		snprintf (line, sizeof line, "vr_humlook_schemetest %d\n", hs.n);
		Localcmd (line);
		hs.frames = 0;
		hs.step = 2;
		return;
	}
	// step 2: the client's drawn dye read (vr_humlook_schemetest sets its failures)
	hs.frames++;
	const float fails = qvr::vr_test_humlook_scheme.value;
	if (fails < 0.0f && hs.frames < kWaitFrames)
		return;
	snprintf (line,
	          sizeof line,
	          "humscheme: phase %d (%s): every clothes and pack drawn in its weapon's scheme (vr_humlook_schemetest: %g "
	          "failed; -1 not run)",
	          hs.phase,
	          hs.phase < 4 ? kKinds[hs.phase] : "elites with nail weapons",
	          fails);
	Check (fails == 0.0f, line);
	RemoveRow ();
	hs.phase++;
	hs.step = 0;
}

} // namespace qc

#endif
