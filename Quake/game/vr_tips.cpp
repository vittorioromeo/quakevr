// vr_tips.cpp -- the game code of QuakeC's vr_tips.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "gview/vr_tips.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int classname = 28;
constexpr int tip_targetname = 654;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Tip_FollowTarget = 2294;
constexpr int VR_Tip_Retry = 2295;
constexpr int VR_Tip_Flags = 2296;
constexpr int VR_Tip_Use = 2297;
constexpr int VR_Tips_Grabbed = 2298;
constexpr int VR_Tips_Reapply = 2299;
constexpr int func_vr_tip = 2300;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm func_vr_tip {56487}; // "func_vr_tip"
constexpr game::StrImm func_vr_tip_at_v_its {56486}; // "func_vr_tip at %v: its targetname \"%s\" names a %s, whic..."
constexpr game::StrImm func_vr_tip_no_message_nl {56489}; // "func_vr_tip: no message\n"
constexpr game::StrImm tips_s_taken_in_a_hand {56488}; // "tips: %s taken in a hand: tip \"%s\" on it\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_tips.qc:22
Ent VR_Tip_FollowTarget (Ent tip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tip_FollowTarget);
	if (QCPP_SEQ (E (tip)->target, I (616)))
	{
		return G->world;
	}
	return bi::find (G->world, fld::targetname, E (tip)->target);
}

// vr_tips.qc:34
void VR_Tip_Retry (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tip_Retry);
	int e;
	if (QI (QCPP_SNE (self->target, I (616))))
	{
		e = qc::VR_Tip_FollowTarget (self).ofs ();
		if (e != G->world.ofs ())
		{
			bi::vr_tip_setentity (self->tiphandle, Ent (e));
		}
		return;
	}
	e = bi::find (G->world, fld::targetname, self->tip_targetname).ofs ();
	if (e != G->world.ofs ())
	{
		bi::dprint (bi::sprintf (qstr::func_vr_tip_at_v_its,
		                         self->origin,
		                         self->tip_targetname.bits (),
		                         E (e)->classname.bits (),
		                         self->tip_targetname.bits ()));
	}
}

// vr_tips.qc:53
float VR_Tip_Flags (Ent xTip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tip_Flags);
	float flags = 0.0f;
	if ((float)((int)E (xTip)->spawnflags & (int)1.0f) != 0.0f)
	{
		flags = flags + qk::QVR_TIP_REPEAT;
	}
	if ((float)((int)E (xTip)->spawnflags & (int)2.0f) != 0.0f)
	{
		flags = flags + qk::QVR_TIP_HOLOGRAM;
	}
	if ((float)((int)E (xTip)->spawnflags & (int)4.0f) != 0.0f)
	{
		flags = flags + qk::QVR_TIP_ANYANGLE;
	}
	// OFF, HEADSET (tipcut): tips::Off, tips::VrOnly
	if ((float)((int)E (xTip)->spawnflags & 32) != 0.0f)
	{
		flags = flags + 16.0f;
	}
	if ((float)((int)E (xTip)->spawnflags & 64) != 0.0f)
	{
		flags = flags + 32.0f;
	}
	// if((xTip.spawnflags & (VR_TIP_TRIGGERED | VR_TIP_GRABBED)) && !xTip.tip_on)
	if ((float)((int)E (xTip)->spawnflags & (int)24.0f) && !E (xTip)->tip_on)
	{
		flags = flags + qk::QVR_TIP_WAITING;
	}
	return flags;
}

// vr_tips.qc:68
void VR_Tip_Use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tip_Use);
	if (self->tip_on != 0.0f)
	{
		return;
	}
	self.set (&qfields::tip_on, 1.0f);
	float t90 = qc::VR_Tip_Flags (self);
	bi::vr_tip_setflags (self->tiphandle, t90);
}

// vr_tips.qc:80
void VR_Tips_Grabbed (Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tips_Grabbed);
	if (E (xThing)->tip_grabbed || QCPP_SEQ (E (xThing)->targetname, I (616)))
	{
		return;
	}
	xThing.set (&qfields::tip_grabbed, 1.0f);
	int oself = G->self.ofs ();
	int e = bi::find (G->world, fld::classname, qstr::func_vr_tip).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->spawnflags & (int)qk::VR_TIP_GRABBED);
		if (t0 && (t0 != 0.0f) && !E (e)->tip_on && QCPP_SEQ (E (e)->target, E (xThing)->targetname))
		{
			bi::dprint (bi::sprintf (qstr::tips_s_taken_in_a_hand, E (xThing)->classname.bits (), E (e)->tipname.bits ()));
			// (before its flags: on it as it shows)
			bi::vr_tip_setentity (E (e)->tiphandle, xThing);
			G->self = Ent (e);
			qc::VR_Tip_Use (game::self ());
		}
		e = bi::find (Ent (e), fld::classname, qstr::func_vr_tip).ofs ();
	}
	G->self = Ent (oself);
}

// vr_tips.qc:101
void VR_Tips_Reapply ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tips_Reapply);
	int e, t;
	e = bi::find (G->world, fld::classname, qstr::func_vr_tip).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		if (!QI (E (e)->tip_on))
		{
		}
		else
		{
			if ((float)((int)E (e)->spawnflags & (int)qk::VR_TIP_GRABBED) != 0.0f)
			{
				t = qc::VR_Tip_FollowTarget (Ent (e)).ofs ();
				if (t == G->world.ofs ())
				{
					goto s178717;
				}
				bi::vr_tip_setentity (E (e)->tiphandle, Ent (t));
			}
			F (OFS_RETURN) = qc::VR_Tip_Flags (Ent (e));
			bi::vr_tip_setflags (E (e)->tiphandle, F (OFS_RETURN));
		}
	s178717:
		e = bi::find (Ent (e), fld::classname, qstr::func_vr_tip).ofs ();
	}
}

/*QUAKED func_vr_tip (0.2 0.7 0.9) (-8 -8 -8) (8 8 8) REPEAT HOLOGRAM ANYANGLE TRIGGERED GRABBED OFF HEADSET
Quake VR: a tip for new players, placed by hand. A small CRT screen floating near the player, with a cable to what it
is about, shown when he comes within `distance` of it: the first time only, unless REPEAT or the map's worldspawn
_vr_tips_repeat (the worldspawn's _vr_tips_reset_on_start: once in each play of the map from its start). "message": its text (\n starts a new line). "distance": how near in units (0: the player's own
setting). "target": another entity's targetname â the tip follows that entity, live, instead of staying at its own
origin. "targetname": only the tip's own name (when it has no tipname): nothing finds the tip by it, and it is not what
the tip follows (a map made when it was gets a developer warning). "tipname": names this tip (its name in
tips_seen.txt; use it when two tips follow the same thing, or to try it with vr_tips_test). "tip_size": its text
size (0: the player's setting). "tip_delay": seconds he must stay near before it shows (0: at once; -1 or unset: the
player's setting; with TRIGGERED: seconds after it was fired). REPEAT: shown every time he comes near. HOLOGRAM: in the wrist gadget's hologram instead of the
floating screen. ANYANGLE: shown even out of the view angle or hidden from his eyes. TRIGGERED: not shown until its "targetname" is
fired (a monster's death, a crate broken...); then as any tip (the tutorial's "take its rifle"). GRABBED: not shown
until a hand takes what it follows (its target: an item's targetname, a vr_crate's contents_name), then on it at once
(set ANYANGLE and "tip_delay" 0 with it); gone with it (the tutorial's keycard: keep it, don't carry it to the door).
A fired or grabbed tip takes over from the one showing. OFF: never shown by itself (vr_tips_test shows it; kept in
the map so that a save's entities hold). HEADSET: not in flat-screen play.
*/
// vr_tips.qc:134
void func_vr_tip (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_tip);
	if (QCPP_SEQ (self->message, I (616)))
	{
		bi::dprint (qstr::func_vr_tip_no_message_nl);
		bi::remove (self);
		return;
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	float flags = qc::VR_Tip_Flags (self);
	float h = bi::vr_tip_make ();
	self.set (&qfields::tiphandle, h);
	bi::vr_tip_settext (h, self->message);
	bi::vr_tip_setpos (h, self->origin);
	bi::vr_tip_setflags (h, flags);
	if (QI (QCPP_SNE (self->tipname, I (616))))
	{
		bi::vr_tip_setname (h, self->tipname);
	}
	else if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		bi::vr_tip_setname (h, self->targetname);
	}
	// if(self.spawnflags & (VR_TIP_TRIGGERED | VR_TIP_GRABBED))
	if ((float)((int)self->spawnflags & (int)24.0f) != 0.0f)
	{
		if ((float)((int)self->spawnflags & (int)qk::VR_TIP_TRIGGERED) != 0.0f)
		{
			self.set (&qfields::use, game::Fn (fnum::VR_Tip_Use));
		}
		if (self->distance != 0.0f)
		{
			bi::vr_tip_setdistance (h, self->distance);
		}
		if (self->tip_size != 0.0f)
		{
			bi::vr_tip_setsize (h, self->tip_size);
		}
		if (QCPP_SNE (self->tip_delay, I (616)) && (bi::stof (self->tip_delay) >= 0.0f))
		{
			bi::stof (self->tip_delay);
			bi::vr_tip_setdelay (h, F (OFS_RETURN));
		}
		int t = qc::VR_Tip_FollowTarget (self).ofs ();
		if (t != G->world.ofs ())
		{
			bi::vr_tip_setentity (h, Ent (t));
			return;
		}
		if (QI (QCPP_SNE (self->target, I (616))))
		{
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			self.set (&qfields::think, game::Fn (fnum::VR_Tip_Retry));
		}
		return;
	}
	float t1 = QF (QCPP_ADDRESS (self, fld::tip_targetname, 178819));
	QCPP_STOREP (QI (t1), self->targetname);
	self.set (&qfields::targetname, game::Str (I (616)));
	if (self->distance != 0.0f)
	{
		bi::vr_tip_setdistance (h, self->distance);
	}
	if (self->tip_size != 0.0f)
	{
		bi::vr_tip_setsize (h, self->tip_size);
	}
	if (QCPP_SNE (self->tip_delay, I (616)) && (bi::stof (self->tip_delay) >= 0.0f))
	{
		bi::stof (self->tip_delay);
		bi::vr_tip_setdelay (h, F (OFS_RETURN));
	}
	int e = qc::VR_Tip_FollowTarget (self).ofs ();
	if (e != G->world.ofs ())
	{
		bi::vr_tip_setentity (h, Ent (e));
		return;
	}
	if (QCPP_SNE (self->target, I (616)) || QCPP_SNE (self->tip_targetname, I (616)))
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		self.set (&qfields::think, game::Fn (fnum::VR_Tip_Retry));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
