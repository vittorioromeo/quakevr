// vr_foegrab.cpp -- the game code of QuakeC's vr_foegrab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr_foegrab_notice.h"
#include "decls/base.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "console.h"
#include "q_items.h"
#include "decls/vr.h"
#include "decls/vr_grapple.h"
#include "decls/vr_stealth.h"
#include "gview/vr_foegrab.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_foegrab.qc:15
float VR_FoeGrab_Size (Ent m)
{
	QCPP_FN (VR_FoeGrab_Size);
	int c = E (m)->classname.id ();
	if (QCPP_SEQ (c, QS ("monster_shalrath")) || QCPP_SEQ (c, QS ("monster_super_wrath")))
	{
		// (a vore stands as tall as an ogre, and roots itself)
		return 2.0f;
	}
	float mass = qc::VR_Grapple_MonsterMass (m);
	if (mass <= 150.0f)
	{
		return 0.0f;
	}
	if (mass <= 300.0f)
	{
		return 1.0f;
	}
	return 2.0f;
}

// vr_foegrab.qc:59
// A hand on a limb is direct contact, including when a second player picks up a
// downed monster. Preserve an existing fight, a dummy and a charmed ally.
void noticeHolder (Ent m, Ent player)
{
	QCPP_VM ();
	if (!m || !player || m->health <= 0.f || player->health <= 0.f || m->enemy != G->world || m->charmed ||
	    qc::VR_IsDummy (m) || (!m->th_run.bits () && !qc::VR_Stealth_AD (m)))
		return;
	if (qc::VR_Stealth_Applies (m))
		qc::VR_Stealth_Log (m, QS ("touched (held)"));
	if (qvr::vr_foegrab_debug.value)
		Con_Printf ("foegrab: waking %d on contact with player %d\n", NUM_FOR_EDICT (m.ed ()), NUM_FOR_EDICT (player.ed ()));
	// Use the usual alert for a visible player. Direct contact still gives away a
	// hidden grabber to this monster, without relaying the sighting. AD's normal
	// alert replaces think, so also keep the local path on a downed AD enemy.
	const bool ad = qc::VR_Stealth_AD (m) != 0.f;
	if (((int)player->flags & FL_NOTARGET) == 0 && !((int)player->items & IT_INVISIBILITY) && !(ad && m->vr_knockdown))
	{
		qc::VR_Stealth_Spot (m, player);
		return;
	}
	// Never flip the player's flag or broadcast a sight/stealth alert to other
	// monsters. HuntTarget already preserves a knockdown's think and recovery.
	const game::SelfScope asMonster (m);
	m.set (&qfields::enemy, player);
	m.set (&qfields::stl_state, 0.f);
	m.set (&qfields::stl_meter, 0.f);
	m.set (&qfields::stl_relay, 0.f);
	if (ad)
	{
		qc::ad_monster_sightsound (m);
		if (!m->vr_knockdown)
			qc::ad_HuntTarget (m);
		return;
	}
	qc::SightSound (m);
	qc::HuntTarget (m);
}

float VR_FoeGrab_Taken (Ent m, float xHand, float)
{
	QCPP_FN (VR_FoeGrab_Taken);
	qc::VR_Haptic_GrabFoe (xHand);
	noticeHolder (m, G->self);
	return 0.f;
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
