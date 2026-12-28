// buttons.cpp -- the game code of QuakeC's buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "console.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "vr/vr_hubchoice.hpp"
#include "vr/vr_levelexit.h" // (VR_LevelExitButton)
#include "vr/vr_box3d.hpp"
#include "vr/vr_flatkick.hpp"
#include "vr/vr_flatlegsweep.hpp"
#include "vr/vr_flatpress.hpp" // (flathandpress2: flatpress::claims, VR_Button_PressBy)
#include "vr/vr_move.hpp"
#include "vr/vr_server.hpp"
#include "decls/base.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/rogue.h"
#include "decls/rogue_dragon.h"
#include "decls/rogue_morph.h"
#include "decls/rogue_mummy.h"
#include "decls/rogue_s.h"
#include "decls/rogue_wrath.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/buttons.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int state = 529;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PrecacheOwnModel = 2243;
constexpr int VRButtonPressHaptic = 2244;
constexpr int button_done = 2246;
constexpr int button_return = 2247;
constexpr int button_blocked = 2248;
constexpr int button_campaign_unavailable = 2249;
constexpr int button_campaign_unavailable_text = 2250;
constexpr int button_fire = 2251;
constexpr int button_use = 2252;
constexpr int button_touch = 2253;
constexpr int button_handtouch = 2254;
constexpr int button_wpntouch = 2255;
constexpr int VR_Buttons_List = 2256;
constexpr int VR_Seg_Slab = 2257;
constexpr int VR_SegmentMeetsBox = 2258;
constexpr int VR_Button_Pressable = 2259;
constexpr int VR_Button_PressBy = 2260;
constexpr int VR_Buttons_PropFrame = 2261;
constexpr int VR_Buttons_WeaponFrame = 2262;
constexpr int VR_Button_Thrown = 2263;
constexpr int VR_Button_PressedBy = 2264;
constexpr int button_touch_any = 2265;
constexpr int button_killed = 2266;
constexpr int func_button = 2267;
constexpr int func_particle_emitter_think = 2268;
constexpr int func_particle_emitter = 2269;
constexpr int func_worldtext_banner_think = 2270;
constexpr int VR_WorldTextUtil_GetPageStringCharStartIdx = 2271;
constexpr int VR_WorldTextUtil_SetPageStringCharStartIdx = 2272;
constexpr int VR_WorldTextUtil_InitializePages = 2273;
constexpr int func_worldtext_banner = 2274;
constexpr int func_weapon_dispenser_use = 2275;
constexpr int func_weapon_dispenser = 2276;
constexpr int VR_WeaponGrabbable_Lowest = 2277;
constexpr int VR_WeaponGrabbable_Clear = 2278;
constexpr int VR_WeaponGrabbable_Make = 2279;
constexpr int func_weapon_grabbable = 2280;
constexpr int VR_WeaponClass_Spawn = 2281;
constexpr int weapon_axe = 2282;
constexpr int weapon_knight_sword = 2283;
constexpr int weapon_hknight_sword = 2284;
constexpr int weapon_dagger = 2285;
constexpr int weapon_spear = 2286;
constexpr int weapon_chainsaw = 2287;
constexpr int weapon_gruntgun = 2288;
constexpr int weapon_enfrifle = 2289;
constexpr int VR_EnemyDispenser_Model = 2290;
constexpr int VR_EnemyDispenser_Spawn = 2291;
constexpr int func_enemy_dispenser_use = 2292;
constexpr int func_enemy_dispenser = 2293;
constexpr int VR_Carry_Handtouch = 1073;
constexpr int button_wait = 2245;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// buttons.qc:8
void VR_PrecacheOwnModel (Ent self)
{
	QCPP_FN (VR_PrecacheOwnModel);
	if (bi::strlen (self->model) > 0.0f && QCPP_SNE (bi::substring (self->model, 0.0f, 1.0f).id (), QS ("*")))
	{
		bi::precache_model (self->model);
	}
}

// buttons.qc:16
void VRButtonPressHaptic (Ent entPlayer)
{
	QCPP_FN (VRButtonPressHaptic);
	if (!QI (E (entPlayer)->ishuman))
	{
		return;
	}
	const SelfScope selfScope (entPlayer);
	if (qc::VRIsTouchingHandFake (entPlayer) != 0.0f)
	{
		bi::haptic (0.0f, 0.0f, 0.300000012f, 75.0f, 1.0f);
		bi::haptic (1.0f, 0.0f, 0.300000012f, 75.0f, 1.0f);
	}
	else
	{
		bi::haptic (qc::VRGetTouchingHand (entPlayer), 0.0f, 0.300000012f, 75.0f, 1.0f);
	}
}

// buttons.qc:38
void button_wait ()
{
	QCPP_ENTERF (2245);
	QSETF (G->self, fld::state, 176482, qk::STATE_TOP);
	QSETF (G->self, fld::nextthink, 176487, E (G->self)->ltime + E (G->self)->wait);
	QSETI (G->self, fld::think, 176489, game::Fn (fnum::button_return));
	G->activator = E (G->self)->enemy;
	qc::SUB_UseTargets ();
	// use alternate textures
	QSETF (G->self, fld::frame, 176493, 1.0f);
	if (qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) != 0.0f)
	{
		bi::dprint (bi::sprintf (QS ("button: %s in, frame %.0f, by %s\n"),
		                         E (G->self)->model.bits (),
		                         E (G->self)->frame,
		                         E (E (G->self)->enemy)->classname.bits ()));
	}
	QCPP_LEAVE ();
	return;
}

// buttons.qc:52
void button_done (Ent self)
{
	QCPP_FN (button_done);
	self.set (&qfields::state, qk::STATE_BOTTOM);
}

// buttons.qc:57
void button_return (Ent self)
{
	QCPP_FN (button_return);
	glm::vec3 porg;
	porg.x = self->absmin.x + ((self->absmax.x - self->absmin.x) / 2.0f);
	porg.y = self->absmin.y + ((self->absmax.y - self->absmin.y) / 2.0f);
	porg.z = self->absmin.z + ((self->absmax.z - self->absmin.z) / 2.0f);
	bi::particle2 (porg, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 64.0f);
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::SUB_CalcMove (self, self->pos1, self->speed, game::Fn (fnum::button_done));
	// use normal textures
	self.set (&qfields::frame, 0.0f);
	if (self->health != 0.0f)
	{
		// can be shot again
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
}

// buttons.qc:76
void button_blocked ()
{
	const FnFrame frame (fnum::button_blocked);
}

// buttons.qc:87
float button_campaign_unavailable (Ent self)
{
	QCPP_FN (button_campaign_unavailable);
	if (self->buttonEffect != 3.0f)
	{
		return 0.0f;
	}
	int prefix = bi::substring (self->targetname, 0.0f, 28.0f).id ();
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 1; ")))
	{
		return float (!qc::VR_Pack_Hipnotic ());
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 2; ")))
	{
		return float (!qc::VR_Pack_Rogue ());
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 3; ")))
	{
		return float (qbi::cvar_hget (G->cvarh_vr_dopa_status) != 1.0f);
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 4; ")))
	{
		return float (qbi::cvar_hget (G->cvarh_vr_mg1_status) != 1.0f);
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 5; ")))
	{
		return float (qbi::cvar_hget (G->cvarh_vr_mg3_status) != 1.0f);
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 6; ")))
	{
		return float (qbi::cvar_hget (G->cvarh_vr_ad_status) != 1.0f);
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 7; ")))
	{
		return float (qbi::cvar_hget (G->cvarh_vr_dwell_status) != 1.0f);
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 8; ")))
	{
		return float (qbi::cvar_hget (G->cvarh_vr_quoth_status) != 1.0f);
	}
	return 0.0f;
}

// buttons.qc:103
Str button_campaign_unavailable_text (Ent self)
{
	QCPP_FN (button_campaign_unavailable_text);
	int prefix = bi::substring (self->targetname, 0.0f, 28.0f).id ();
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 6; ")))
	{
		return QS ("Arcane Dimensions is not installed.\nOfficial Campaigns says what it needs.");
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 7; ")))
	{
		return QS ("Dwell is not installed.\nOfficial Campaigns says what it needs.");
	}
	if (QCPP_SEQ (prefix, QS ("vr_activestartpaknameidx 8; ")))
	{
		return QS ("Quoth is not installed.\nOfficial Campaigns says what it needs.");
	}
	return QS ("Campaign unavailable. Restore its owned data; Quake is available.");
}

// A headset's button ("{vronly}" first in its label: the hub's VR Calibration) never answers a player on a flat screen.
static bool buttonRefuses (Ent self, Ent player)
{
	return qvr::flatpress::refuses (NUM_FOR_EDICT (PROG_TO_EDICT (player.ofs ())),
	                                NUM_FOR_EDICT (PROG_TO_EDICT (self.ofs ())));
}

// buttons.qc:112
void button_fire (Ent self)
{
	QCPP_FN (button_fire);
	if ((self->buttonEffect == 3.0f) && !(float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	if (buttonRefuses (self, self->enemy))
	{
		return;
	}
	// AD support: preserve AD targets and states
	if (qc::VR_AD_ButtonFire (self) != 0.0f)
	{
		return;
	}
	if (qc::button_campaign_unavailable (self) != 0.0f)
	{
		if (QCPP_SEQ (E (self->enemy)->classname, QS ("player")))
		{
			int t90 = qc::button_campaign_unavailable_text (self).id ();
			qc::centerprint (self->enemy, Str (t90));
		}
		return;
	}
	if ((self->state == qk::STATE_UP) || (self->state == qk::STATE_TOP) || (self->state == qk::STATE_DISABLED))
	{
		return;
	}
	if (qc::MG1_Campaign () && QCPP_SEQ (self->classname, QS ("mge2m2_electrode_button")))
	{
		if (self->MG1_electrode_pressed != 0.0f)
		{
			return;
		}
		qc::MG1_ElectrodePressed (self);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) != 0.0f)
	{
		float t0 = self->enemy.bits ();
		int ternary = QI (QCPP_SNE (G->vr_button_how, I (616))) ? G->vr_button_how.id () : QS ("used or shot").id ();
		bi::dprint (bi::sprintf (QS ("button: %s (target \"%s\") pressed by %s: %s\n"),
		                         self->model.bits (),
		                         self->target.bits (),
		                         E (QI (t0))->classname.bits (),
		                         ternary));
		if (QCPP_SEQ (E (self->enemy)->classname, QS ("player")))
		{
			float h = qc::VRGetTouchingHand (self->enemy);
			glm::vec3 hp = h == qk::cVR_OffHand ? E (self->enemy)->offhandpos : E (self->enemy)->handpos;
			t0 = qbi::vlen (hp - qc::realorigin (self));
			QSETV (OFS_RETURN, qc::realorigin (self));
			QSETV (OFS_PARM0, hp - E (self->enemy)->origin);
			glm::vec3 v0 = QV (OFS_RETURN);
			QCPP_BUILTIN (176715, 1, 11); // vlen
			bi::dprint (
			    bi::sprintf (QS ("button:   hand %g at %v, %.0f from the button's middle %v, %.0f from the player %v (time %.2f)\n"),
			                 h,
			                 hp,
			                 t0,
			                 v0,
			                 F (OFS_RETURN),
			                 E (self->enemy)->origin,
			                 G->time));
		}
	}
	G->vr_button_how = game::Str (QI (0.0f));
	QSETV (OFS_PARM0, qc::realorigin (self));
	QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
	F (OFS_PARM2) = qk::QVR_PARTICLE_PRESET_SPARKS;
	F (OFS_PARM3) = 64.0f;
	QCPP_BUILTIN (176735, 4, 67); // particle2
	if (qc::MG_WorldCampaign () && self->items)
	{
		qc::sound (self, qk::CHAN_ITEM, self->noise4, 1.0f, qk::ATTN_NORM);
		if (qc::MGH_Active () != 0.0f)
		{
			qc::MGH_horde_key_spend (self->items);
		}
		if (!QI ((float)((int)self->spawnflags & (int)32.0f)))
		{
			self.set (&qfields::items, 0.0f);
		}
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::button_wait));
	// Test
	if (self->buttonEffect == 1.0f)
	{
		bi::bprint (QS ("EFFECTS BUTTON!"));
		return;
	}
	// Tutorial button
	if (self->buttonEffect == 2.0f)
	{
		bi::bprint (QS ("Congratulations! You have hands.\n"));
		return;
	}
	// Command button
	if (self->buttonEffect == 3.0f)
	{
		VR_LevelExitButton (); // (a map it starts comes through the fade)
		bi::localcmd (self->targetname);
	}
}

// buttons.qc:185
void button_use (Ent self)
{
	QCPP_FN (button_use);
	self.set (&qfields::enemy, G->activator);
	qc::button_fire (self);
}

// buttons.qc:191
void button_touch ()
{
	QCPP_FN (button_touch);
	const Ent self = game::self ();
	// AD support
	if (qc::VR_AD_ButtonTouch () != 0.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->other)->classname, QS ("player"))))
	{
		return;
	}
	if (((self->state == qk::STATE_UP) || (self->state == qk::STATE_TOP)) || self->state == qk::STATE_DISABLED)
	{
		G->vr_button_how = game::Str (QI (0.0f));
		return;
	}
	if (!QI (qc::MG_ButtonCanTouch (self, G->other)) || buttonRefuses (self, G->other))
	{
		return;
	}
	qc::VRButtonPressHaptic (G->other);
	self.set (&qfields::enemy, G->other);
	qc::button_fire (self);
}

// buttons.qc:219
void button_handtouch ()
{
	QCPP_FN (button_handtouch);
	int ternary;
	if (QCPP_SEQ (E (G->other)->classname, QS ("player")))
	{
		if (qc::VRIsTouchingHandFake (G->other) != 0.0f)
		{
			ternary = QS ("the body (hands not tracked)").id ();
		}
		else
		{
			float t90 = qc::VRGetTouchingHand (G->other);
			ternary = bi::sprintf (QS ("hand %g"), t90).id ();
		}
		G->vr_button_how = game::Str (ternary);
	}
	qc::button_touch ();
}

// buttons.qc:229
void button_wpntouch ()
{
	QCPP_FN (button_wpntouch);
	if (QCPP_SEQ (E (G->other)->classname, QS ("player")))
	{
		float t90 = qc::VRGetTouchingHand (G->other);
		G->vr_button_how = game::Str (bi::sprintf (QS ("the line from hand %g to its muzzle"), t90).id ());
	}
	qc::button_touch ();
}

// buttons.qc:246
void VR_Buttons_List ()
{
	QCPP_FN (VR_Buttons_List);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	G->vr_buttons = G->world;
	int b = bi::nextent (G->world).ofs ();
	while (frame.turn () && (b != G->world.ofs ()))
	{
		float t0 = QCPP_SNE (E (b)->classname, QS ("func_button"));
		if (QI (t0))
		{
			t1 = !(qc::MG1_Campaign () && QCPP_SEQ (E (b)->classname, QS ("mge2m2_electrode_button")));
		}
		if (t0 && t1)
		{
			b = bi::nextent (Ent (b)).ofs ();
			continue;
		}
		if (E (b)->vr_wpntouch == game::Fn (fnum::button_wpntouch))
		{
			Ent (b).set (&qfields::vr_button_next, G->vr_buttons);
			G->vr_buttons = Ent (b);
		}
		b = bi::nextent (Ent (b)).ofs ();
	}
	G->vr_buttons_listed = 1.0f;
}

// buttons.qc:266
float VR_Seg_Slab (float xA, float xD, float xLo, float xHi)
{
	QCPP_FN (VR_Seg_Slab);
	if (qbi::fabs (xD) < 0.00100000005f)
	{
		return (xA >= xLo) && (xA <= xHi);
	}
	float ta = (xLo - xA) / xD;
	float tb = (xHi - xA) / xD;
	G->vr_seg_t0 = qbi::max_ (G->vr_seg_t0, qbi::min_ (ta, tb));
	G->vr_seg_t1 = qbi::min_ (G->vr_seg_t1, qbi::max_ (ta, tb));
	return G->vr_seg_t0 <= G->vr_seg_t1;
}

// buttons.qc:279
float VR_SegmentMeetsBox (glm::vec3 xA, glm::vec3 xB, float xR, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_FN (VR_SegmentMeetsBox);
	glm::vec3 d = xB - xA;
	glm::vec3 r = glm::vec3 (1.0f, 1.0f, 1.0f) * xR;
	xLo = xLo - r;
	xHi = xHi + r;
	G->vr_seg_t0 = 0.0f;
	G->vr_seg_t1 = 1.0f;
	if (!QI (qc::VR_Seg_Slab (xA.x, d.x, xLo.x, xHi.x)))
	{
		return 0.0f;
	}
	if (!QI (qc::VR_Seg_Slab (xA.y, d.y, xLo.y, xHi.y)))
	{
		return 0.0f;
	}
	return qc::VR_Seg_Slab (xA.z, d.z, xLo.z, xHi.z);
}

// buttons.qc:299
float VR_Button_Pressable (Ent xButton)
{
	QCPP_FN (VR_Button_Pressable);
	// AD support: an AD button its map has disabled (vr_ad_bridge.qc)
	if (!QI (qc::VR_AD_ButtonEnabled (xButton)))
	{
		return 0.0f;
	}
	return (E (xButton)->solid == qk::SOLID_BSP) && (E (xButton)->vr_wpntouch == game::Fn (fnum::button_wpntouch)) &&
	       (E (xButton)->state != qk::STATE_UP) && (E (xButton)->state != qk::STATE_TOP) &&
	       (E (xButton)->state != qk::STATE_DISABLED);
}

// buttons.qc:307. Hand -1: a foot (no buzz in a hand).
void VR_Button_PressBy (Ent xPlayer, float xHand, Ent xButton)
{
	QCPP_FN (VR_Button_PressBy);
	const bool foot = xHand < 0.0f;
	// (flathandpress2: a weapon or a prop never presses a wall button a flat hand reaches for: the hand's touch does. A kick
	// at it is meant.)
	if ((!foot && qvr::flatpress::claims (NUM_FOR_EDICT (PROG_TO_EDICT (xPlayer.ofs ())),
	                                      NUM_FOR_EDICT (PROG_TO_EDICT (xButton.ofs ())))) ||
	    buttonRefuses (xButton, xPlayer))
	{
		return;
	}
	// the buzz's hand (VRButtonPressHaptic)
	if (!foot)
	{
		xPlayer.set (&qfields::touchinghand, xHand);
	}
	int oself = G->self.ofs ();
	G->self = xButton;
	if (!QI (qc::MG_ButtonCanTouch (game::self (), xPlayer)))
	{
		G->self = Ent (oself);
		return;
	}
	game::self ().set (&qfields::enemy, xPlayer);
	if (!foot)
	{
		qc::VRButtonPressHaptic (xPlayer);
	}
	qc::button_fire (game::self ());
	G->self = Ent (oself);
}

// buttons.qc:322
void VR_Buttons_PropFrame (Ent xPlayer, float xHand)
{
	QCPP_FN (VR_Buttons_PropFrame);
	int held = qc::VR_Carry_Held (xPlayer, xHand).ofs ();
	// (held in both: once)
	if ((held == G->world.ofs ()) || ((xHand == qk::cVR_OffHand) && (held == E (xPlayer)->mainhand_held.ofs ())))
	{
		return;
	}
	float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_button_prop_reach)) * 0.00999999978f;
	float reach = t0 * qc::VRMetersToUnits ();
	if (qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) >= 2.0f)
	{
		bi::dprint (bi::sprintf (QS ("button: hand %g holds %s, box %v to %v, reach %.1f\n"),
		                         xHand,
		                         E (held)->classname.bits (),
		                         E (held)->absmin,
		                         E (held)->absmax,
		                         reach));
	}
	int b = G->vr_buttons.ofs ();
	while (frame.turn () && (b != G->world.ofs ()))
	{
		if (!QI (qc::VR_Button_Pressable (Ent (b))))
		{
		}
		else
		{
			glm::vec3 lo = E (b)->origin + E (b)->mins;
			glm::vec3 hi = E (b)->origin + E (b)->maxs;
			float meets = bi::heldbox (Ent (held), lo, hi, reach);
			int how = QS ("shape").id ();
			if (meets < 0.0f)
			{
				how = QS ("box").id ();
				float overlaps = (E (held)->absmin.x <= (hi.x + reach)) && (E (held)->absmax.x >= (lo.x - reach)) &&
				                 (E (held)->absmin.y <= (hi.y + reach)) && (E (held)->absmax.y >= (lo.y - reach)) &&
				                 (E (held)->absmin.z <= (hi.z + reach)) && (E (held)->absmax.z >= (lo.z - reach));
				meets = overlaps;
			}
			if (meets > 0.0f)
			{
				G->vr_button_how = game::Str (
				    bi::sprintf (QS ("the %s held in hand %g (its %s)"), E (held)->classname.bits (), xHand, how).id ());
				qc::VR_Button_PressBy (xPlayer, xHand, Ent (b));
			}
		}
		b = E (b)->vr_button_next.ofs ();
	}
}

// buttons.qc:367
void VR_Buttons_WeaponFrame ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: VR_Buttons_WeaponFrame");
	QCPP_FN (VR_Buttons_WeaponFrame);
	const Ent self = game::self ();
	float t4 = F (80717); // (read before written on a path: the VM's slot)
	if (!QI (G->vr_buttons_listed))
	{
		qc::VR_Buttons_List ();
	}
	float t0 = G->vr_buttons == G->world;
	if (!QI (t0))
	{
		t4 = !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)));
	}
	if (t0 || t4)
	{
		return;
	}
	float props = qbi::cvar_hget (G->cvarh_vr_button_prop);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_button_weapon_reach)) * 0.00999999978f;
	float reach = t0 * qc::VRMetersToUnits ();
	int p = G->self.ofs ();
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		if (props != 0.0f)
		{
			qc::VR_Buttons_PropFrame (Ent (p), h);
		}
		float thing = qc::VR_Melee_Thing (Ent (p), h);
		t0 = !qc::VR_Melee_HoldsWeapon (thing);
		if (!QI (t0))
		{
			t4 = !qc::VR_Melee_Line (Ent (p), h, thing);
		}
		if (t0 || t4)
		{
		}
		else
		{
			glm::vec3 lineNear = G->vr_mline_near;
			glm::vec3 lineFar = G->vr_mline_far;
			if (qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) >= 2.0f)
			{
				bi::dprint (
				    bi::sprintf (QS ("button: hand %g weapon line %v to %v, reach %.1f\n"), h, lineNear, lineFar, reach));
			}
			int b = G->vr_buttons.ofs ();
			while (frame.turn () && (b != G->world.ofs ()))
			{
				t0 = !qc::VR_Button_Pressable (Ent (b));
				if (!QI (t0))
				{
					t4 = !qc::VR_SegmentMeetsBox (lineNear,
					                              lineFar,
					                              reach,
					                              E (b)->origin + E (b)->mins,
					                              E (b)->origin + E (b)->maxs);
				}
				if (t0 || t4)
				{
				}
				else
				{
					G->vr_button_how = game::Str (
					    bi::sprintf (QS ("the weapon in hand %g (all of it: %v to %v)"), h, lineNear, lineFar).id ());
					qc::VR_Button_PressBy (Ent (p), h, Ent (b));
				}
				b = E (b)->vr_button_next.ofs ();
			}
		}
		h = h + 1.0f;
	}
}

// ---- the feet (footpress) ----

// The first listed button (VR_Buttons_List), the list made again if a button was spawned since.
static Ent firstButton ()
{
	QCPP_VM ();
	if (!QI (G->vr_buttons_listed))
	{
		qc::VR_Buttons_List ();
	}
	return Ent (G->vr_buttons.ofs ());
}

// Every server frame: a tracked boot (vr_slimelegs.cpp) that touches a button presses it, as a hand's touch does. Not the
// walk animation's legs (VrLegs::own).
void VR_Buttons_FeetFrame (Ent player)
{
	QCPP_VM ();
	const auto* move = qvr::server::clientMove (player.ed ());
	if (!move || player->health <= 0.0f || !(move->legs.own (0) || move->legs.own (1)))
	{
		return;
	}
	constexpr float legReach = 64.0f; // units: no boot is further out of the player's box
	const bool told = qbi::cvar_hget (G->cvarh_vr_debug_wallbuttons) >= 2.0f;
	Ent next (0);
	for (Ent b = firstButton (); b.ofs () != G->world.ofs (); b = next)
	{
		next = Ent (E (b)->vr_button_next.ofs ());
		const glm::vec3 lo = E (b)->origin + E (b)->mins;
		const glm::vec3 hi = E (b)->origin + E (b)->maxs;
		if (glm::any (glm::lessThan (hi, E (player)->absmin - legReach)) ||
		    glm::any (glm::greaterThan (lo, E (player)->absmax + legReach)) || !QI (qc::VR_Button_Pressable (b)))
		{
			continue;
		}
		for (int side = 0; side < 2; side++)
		{
			const float gap = qvr::box3d::bootGap (player.ed (), side, lo, hi);
			if (told && gap >= 0.0f)
			{
				Con_Printf ("button: %s boot %.1f units from %d\n", side ? "right" : "left", gap, NUM_FOR_EDICT (b.ed ()));
			}
			if (gap == 0.0f)
			{
				G->vr_button_how = game::Str::engine (side ? "the right boot" : "the left boot");
				qc::VR_Button_PressBy (player, -1.0f, b);
				break;
			}
		}
	}
}

// A kick's, a sweep's or a stomp's foot on its way `from`..`to`: the buttons it meets are pressed, as far as the first
// wall or prop it meets.
void VR_Buttons_FootStrike (Ent player, glm::vec3 from, glm::vec3 to)
{
	QCPP_VM ();
	constexpr float shoe = 4.0f; // units: half a shoe's width (a tracked strike's push: flatkick::pushPhysical)
	const auto met = qvr::flatkick::contact (player.ed (), from, to, shoe);
	const glm::vec3 end = met.hit ? met.point : to;
	Ent next (0);
	for (Ent b = firstButton (); b.ofs () != G->world.ofs (); b = next)
	{
		next = Ent (E (b)->vr_button_next.ofs ());
		if (QI (qc::VR_Button_Pressable (b)) &&
		    QI (qc::VR_SegmentMeetsBox (from, end, shoe, E (b)->origin + E (b)->mins, E (b)->origin + E (b)->maxs)))
		{
			G->vr_button_how = game::Str::engine ("a kick");
			qc::VR_Button_PressBy (player, -1.0f, b);
		}
	}
}

// A leg sweep: the kick key's all along its arc, a tracked one where the foot was (his boot does the rest).
void VR_Buttons_FootSweep (Ent player)
{
	QCPP_VM ();
	if (const auto leg = qvr::flatkick::physical (player.ed ()); leg.active)
	{
		qc::VR_Buttons_FootStrike (player, leg.from, leg.to);
		return;
	}
	constexpr int steps = 8;
	glm::vec3 from, to;
	for (int i = 0; i <= steps && qvr::flatlegsweep::legAt (player.ed (), float (i) / steps, from, to); i++)
	{
		qc::VR_Buttons_FootStrike (player, from, to);
	}
}

// buttons.qc:415
float VR_Button_Thrown (Ent xThing)
{
	QCPP_FN (VR_Button_Thrown);
	if (E (xThing)->vr_sgib || QCPP_SEQ (E (xThing)->classname, QS ("vr_smallgib")))
	{
		return 0.0f;
	}
	// if((xThing.flags & (FL_CLIENT | FL_MONSTER)) || xThing.movetype == MOVETYPE_FLYMISSILE ||
	if (((float)((int)E (xThing)->flags & (int)40.0f) || (E (xThing)->movetype == qk::MOVETYPE_FLYMISSILE) ||
	     (E (xThing)->movetype == qk::MOVETYPE_BOUNCEMISSILE)) ||
	    E (xThing)->movetype == qk::MOVETYPE_FLY)
	{
		return 0.0f;
	}
	return QCPP_SEQ (E (xThing)->classname, QS ("thrown_weapon")) || E (xThing)->vr_rigid ||
	       (E (xThing)->handtouch == game::Fn (fnum::VR_Carry_Handtouch));
}

// buttons.qc:433
float VR_Button_PressedBy (Ent self, Ent xThing)
{
	QCPP_FN (VR_Button_PressedBy);
	float t2 = F (77506); // (read before written on a path: the VM's slot)
	if ((!qbi::cvar_hget (G->cvarh_vr_monsters_press_buttons) || (float)((int)E (xThing)->flags & (int)qk::FL_CLIENT) ||
	     (self->state == qk::STATE_UP) || (self->state == qk::STATE_TOP)) ||
	    self->state == qk::STATE_DISABLED)
	{
		return 0.0f;
	}
	glm::vec3 dir = qbi::normalize (self->movedir);
	if (dir.z >= -0.699999988f)
	{
		// (a wall button: a hand's, or a thing thrown at it: VR_Button_Thrown)
		return 0.0f;
	}
	float t0 = (float)((int)E (xThing)->flags & (int)qk::FL_MONSTER);
	float t1 = (t0 != 0.0f) && (E (xThing)->health > 0.0f);
	float monster = t0 && t1;
	t0 = !monster;
	if (QI (t0))
	{
		t1 = !qc::VR_Button_Thrown (xThing);
		if (!QI (t1))
		{
			t2 = qc::VR_Thrown_Mass (xThing);
			t2 = t2 < qbi::cvar_hget (G->cvarh_vr_monsters_press_buttons_mass);
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		return 0.0f;
	}
	if (!QI (qc::MG_ButtonCanTouch (self, xThing)))
	{
		return 0.0f;
	}
	G->vr_button_how = game::Str (bi::sprintf (QS ("%s on it"), E (xThing)->classname.bits ()).id ());
	self.set (&qfields::enemy, xThing);
	qc::button_fire (self);
	return 1.0f;
}

// buttons.qc:459
void button_touch_any ()
{
	QCPP_FN (button_touch_any);
	const Ent self = game::self ();
	if (QCPP_SEQ (E (G->other)->classname, QS ("player")))
	{
		glm::vec3 dir = qbi::normalize (self->movedir);
		if (dir.z < -0.699999988f)
		{
			G->vr_button_how = QS ("stepped on");
			qc::button_touch ();
		}
		return;
	}
	if (qc::VR_Button_PressedBy (self, G->other) != 0.0f)
	{
		return;
	}
	if (!qbi::cvar_hget (G->cvarh_vr_button_throw) || !qc::VR_Button_Thrown (G->other))
	{
		return;
	}
	float speed = qbi::vlen (E (G->other)->velocity);
	if ((speed < qbi::cvar_hget (G->cvarh_vr_button_throw_speed)) || (self->state == qk::STATE_UP) ||
	    (self->state == qk::STATE_TOP) || (self->state == qk::STATE_DISABLED))
	{
		return;
	}
	int who = G->other.ofs ();
	if ((float)((int)E (E (G->other)->owner)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		who = E (G->other)->owner.ofs ();
	}
	else if ((float)((int)E (E (G->other)->carry_letgo)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		who = E (G->other)->carry_letgo.ofs ();
	}
	if (!QI (qc::MG_ButtonCanTouch (self, Ent (who))))
	{
		return;
	}
	G->vr_button_how = game::Str (
	    bi::sprintf (QS ("%s thrown at it, %.0f u/s"), E (G->other)->classname.bits (), speed).id ());
	self.set (&qfields::enemy, Ent (who));
	qc::button_fire (self);
}

// buttons.qc:504
void button_killed (Ent self)
{
	QCPP_FN (button_killed);
	self.set (&qfields::enemy, G->damage_attacker);
	self.set (&qfields::health, self->max_health);
	// wil be reset upon return
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	qc::button_fire (self);
}

/*QUAKED func_button (0 .5 .8) ?
When a button is touched, it moves some distance in the direction of it's angle, triggers all of it's targets, waits some time, then returns to it's original position where it can be triggered again.

"angle"        determines the opening direction
"target"    all entities with a matching targetname will be used
"speed"        override the default 40 speed
"wait"        override the default 1 second wait (-1 = never return)
"lip"        override the default 4 pixel lip remaining at end of move
"health"    if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
"buttonEffect" // VR
0) normal button
N) code button
*/
// buttons.qc:531
void func_button (Ent self)
{
	QCPP_FN (func_button);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		qc::MG_ButtonInit (self);
	}
	if (((self->buttonEffect == 3.0f) && QCPP_SEQ (bi::substring (self->targetname, 0.0f, 11.0f).id (), QS ("vr_continue"))) &&
	    !qbi::cvar_hget (G->cvarh_vr_continue_available))
	{
		bi::remove (self);
		return;
	}
	const bool unavailable = qc::button_campaign_unavailable (self) != 0.0f;
	if (unavailable)
	{
		// ("{off}" first: the label greyed, the hub's button its embers out: vr_msgtokens.hpp, vr_hubmark.hpp; a cut
		// label is greyed alone: hubtext)
		self.set (&qfields::worldtext,
		          self->worldtext_look != 0.0f
		              ? bi::strcat (game::Str::engine ("{off}"), self->worldtext)
		              : bi::strcat (game::Str::engine ("{off}"), self->worldtext, QS ("\n(unavailable)")));
	}
	switch (qcpp_case (self->sounds))
	{
		case 0:
			bi::precache_sound (QS ("buttons/airbut1.wav"));
			self.set (&qfields::noise, QS ("buttons/airbut1.wav"));
			break;
		case 1:
			bi::precache_sound (QS ("buttons/switch21.wav"));
			self.set (&qfields::noise, QS ("buttons/switch21.wav"));
			break;
		case 2:
			bi::precache_sound (QS ("buttons/switch02.wav"));
			self.set (&qfields::noise, QS ("buttons/switch02.wav"));
			break;
		case 3:
			bi::precache_sound (QS ("buttons/switch04.wav"));
			self.set (&qfields::noise, QS ("buttons/switch04.wav"));
			break;
	}
	float mgExplicitMove = qc::MG_ExplicitMoveDir (self);
	qc::SetMovedir (self);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	qc::VR_PrecacheOwnModel (self);
	bi::setmodel (self, self->model);
	self.set (&qfields::blocked, game::Fn (fnum::button_blocked));
	self.set (&qfields::use, game::Fn (fnum::button_use));
	if (self->health != 0.0f)
	{
		self.set (&qfields::max_health, self->health);
		self.set (&qfields::th_die, game::Fn (fnum::button_killed));
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	else
	{
		self.set (&qfields::touch, game::Fn (fnum::button_touch_any));
		self.set (&qfields::handtouch, game::Fn (fnum::button_handtouch));
		self.set (&qfields::vr_wpntouch, game::Fn (fnum::button_wpntouch));
		G->vr_buttons_listed = 0.0f; // (one spawned later is pressed as the map's own are)
	}
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 40.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 1.0f);
	}
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 4.0f);
	}
	if (!qc::MG_WorldCampaign () && self->items)
	{
		QSETF (self, fld::flags, 177484, (float)((int)self->flags | (int)qk::FL_SPECIFICDAMAGE));
	}
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::pos1, self->origin);
	if (mgExplicitMove != 0.0f)
	{
		self.set (&qfields::pos2, self->pos1 + self->movedir);
	}
	else
	{
		self.set (&qfields::pos2,
		          self->pos1 + (self->movedir * (qbi::fabs (qdot (self->movedir, self->size)) - self->lip)));
	}
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::START_DISABLED))
	{
		qc::button_disable (self);
	}
	if (QI (QCPP_SNE (self->worldtext, I (616))))
	{
		glm::vec3 dir = self->movedir;
		glm::vec3 ang = bi::vectoangles (dir);
		float sc = self->worldtext_scale != 0.0f ? self->worldtext_scale : 1.0f;
		float rows = 1.0f;
		float n = bi::strlen (self->worldtext);
		float i = 0.0f;
		while (frame.turn () && (i < n))
		{
			if (bi::str2chr (self->worldtext, i) == 10.0f)
			{
				rows = rows + 1.0f;
			}
			i = i + 1.0f;
		}
		float half = (8.0f * sc) * ((rows * 0.5f) + 1.20000005f);
		float up = 12.0f;
		if (self->size.z < 24.0f)
		{
			up = ((self->size.z * 0.5f) + 2.0f) + half;
		}
		self.set (&qfields::vr_button_label_top, (up + half) - (self->size.z * 0.5f));
		float wth = bi::worldtext_hmake ();
		bi::worldtext_hsettext (wth, self->worldtext);
		bi::worldtext_hsetpos (wth, (qc::realorigin (self) + (glm::vec3 (0.0f, 0.0f, 1.0f) * up)) - (dir * 6.0f));
		bi::worldtext_hsetangles (wth, ang);
		bi::worldtext_hsethalign (wth, self->worldtext_halign);
		if (self->worldtext_scale != 0.0f)
		{
			bi::worldtext_hsetscale (wth, self->worldtext_scale);
		}
		self.set (&qfields::vr_label, wth + 1.0f);
		if (self->worldtext_look != 0.0f) // hubtext: cut into the plate the map has for it
		{
			if (self->worldtext_at != glm::vec3 (0.0f, 0.0f, 0.0f))
			{
				bi::worldtext_hsetpos (wth, self->worldtext_at);
				self.set (&qfields::vr_button_label_top,
				          (self->worldtext_at.z + (self->worldtext_box.y * 0.5f)) - qc::realorigin (self).z -
				              (self->size.z * 0.5f));
			}
			qc::VR_Button_LabelGrey (self, unavailable);
		}
	}
}

// hubtext: button `self`'s cut label (worldtext_look) greyed out, as one that can't be used, or as it was. (A screen's: nothing.)
void VR_Button_LabelGrey (Ent self, bool grey)
{
	QCPP_VM ();
	if (self->vr_label != 0.0f && self->worldtext_look != 0.0f)
	{
		bi::worldtext_hsetlook (self->vr_label - 1.0f, self->worldtext_look, grey ? 1.0f : 0.0f, self->worldtext_box);
	}
}

// hubselect: the campaign hub button `b` chooses for the teleporter (its command starts "vr_activestartpaknameidx N";
// 100 Arena Mode), -1 for any other button.
static int buttonChoice (Ent b)
{
	constexpr const char* command = "vr_activestartpaknameidx ";
	const char* does = b->targetname.c_str ();
	const int length = Q_strlen (command);
	return b->buttonEffect == 3.0f && !Q_strncmp (does, command, length) ? Q_atoi (does + length) : -1;
}

// hubselect: the hub's chosen campaign's button stays in, glowing yellow, until another is chosen (by its button, the
// menu, a game played): then it comes out and the new one goes in. Held in its pressed state it is no button to press:
// no hand reaches for it, nothing sounds. Every server frame (StartFrame); nothing on other maps.
void VR_Buttons_ChoiceFrame ()
{
	constexpr float stateTop = 0.0f, stateBottom = 1.0f, stateUp = 2.0f;
	const int chosen = qvr::hubmark::chosenHere ();
	if (chosen < 0)
	{
		return;
	}
	QCPP_VM ();
	if (!QI (G->vr_buttons_listed))
	{
		qc::VR_Buttons_List ();
	}
	for (int n = G->vr_buttons.ofs (); n != G->world.ofs (); n = E (n)->vr_button_next.ofs ())
	{
		const Ent b = Ent (n);
		const int choice = buttonChoice (b);
		if (choice < 0)
		{
			continue;
		}
		if (choice == chosen && !QI (qc::button_campaign_unavailable (b)))
		{
			if (b->state == stateBottom && G->time < 1.5f) // the map's start, nobody in yet: in from the first look
			{
				bi::setorigin (b, b->pos2);
				b.set (&qfields::state, stateTop);
				b.set (&qfields::frame, 1.0f);
				b.set (&qfields::nextthink, 0.0f);
			}
			else if (b->state == stateBottom)
			{
				b.set (&qfields::state, stateUp);
				qc::SUB_CalcMove (b, b->pos2, b->speed, game::Fn (fnum::button_wait));
			}
			else if (b->state == stateTop && b->nextthink != 0.0f) // (pressed: button_wait would send it out again)
			{
				b.set (&qfields::nextthink, 0.0f);
			}
		}
		else if (b->state == stateTop && b->nextthink == 0.0f)
		{
			qc::button_return (b);
		}
	}
}

// buttons.qc:652
void func_particle_emitter_think (Ent self)
{
	QCPP_FN (func_particle_emitter_think);
	bi::particle2 (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_BIGSMOKE, 1.0f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// buttons.qc:658
void func_particle_emitter (Ent self)
{
	QCPP_FN (func_particle_emitter);
	self.set (&qfields::think, game::Fn (fnum::func_particle_emitter_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// buttons.qc:664
void func_worldtext_banner_think (Ent self)
{
	QCPP_FN (func_worldtext_banner_think);
	float startIdx, endIdx;
	float wth = self->weapon;
	float len = self->t_length;
	float nPages = self->lip;
	// On first page
	if (self->state == 0.0f)
	{
		startIdx = 0.0f;
		endIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (self, 0.0f);
		// On last page
	}
	else if (self->state == (nPages - 1.0f))
	{
		startIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (self, self->state - 1.0f) + 1.0f;
		endIdx = len;
	}
	else
	{
		startIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (self, self->state - 1.0f) + 1.0f;
		endIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (self, self->state);
	}
	int newText = bi::substring (self->worldtext, startIdx, endIdx - startIdx).id ();
	bi::worldtext_hsettext (wth, Str (newText));
	self.set (&qfields::state, self->state + 1.0f);
	if (self->state == nPages)
	{
		self.set (&qfields::state, 0.0f);
	}
	self.set (&qfields::nextthink, G->time + (self->speed * (endIdx - startIdx)));
}

// buttons.qc:702
float VR_WorldTextUtil_GetPageStringCharStartIdx (Ent xEntWorldText, float xPageIdx)
{
	QCPP_FN (VR_WorldTextUtil_GetPageStringCharStartIdx);
	if (!(xPageIdx >= 0.0f))
	{
		bi::bprint (QS (
		    "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharStartIdx' at 703\nExpression is false: 'xPageIdx >= 0'\n"));
	}
	if (!(xPageIdx < 6.0f))
	{
		bi::bprint (QS (
		    "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharStartIdx' at 704\nExpression is false: 'xPageIdx < 6'\n"));
	}
	if (!(xPageIdx < E (xEntWorldText)->lip))
	{
		bi::bprint (QS (
		    "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharStartIdx' at 705\nExpression is false: 'xPageIdx < xEntWorldText.lip'\n"));
	}
	float t0 = QCPP_LOADF (xEntWorldText, game::at (G->holsterhover, xPageIdx));
	return t0;
}

// buttons.qc:712
void VR_WorldTextUtil_SetPageStringCharStartIdx (Ent xEntWorldText, float xPageIdx, float xCharStartIdx)
{
	QCPP_FN (VR_WorldTextUtil_SetPageStringCharStartIdx);
	if (!(xPageIdx >= 0.0f))
	{
		bi::bprint (QS (
		    "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharStartIdx' at 713\nExpression is false: 'xPageIdx >= 0'\n"));
	}
	if (!(xPageIdx < 6.0f))
	{
		bi::bprint (QS (
		    "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharStartIdx' at 714\nExpression is false: 'xPageIdx < 6'\n"));
	}
	if (!(xPageIdx < E (xEntWorldText)->lip))
	{
		bi::bprint (QS (
		    "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharStartIdx' at 715\nExpression is false: 'xPageIdx < xEntWorldText.lip'\n"));
	}
	int t90 = game::at (G->holsterhover, xPageIdx);
	QSETF (xEntWorldText, t90, 177700, xCharStartIdx);
}

// buttons.qc:722
float VR_WorldTextUtil_InitializePages (Ent xEntWorldText)
{
	QCPP_FN (VR_WorldTextUtil_InitializePages);
	int s = E (xEntWorldText)->worldtext.id ();
	// // button and multiple button
	if (!QI (QCPP_SNE (s, I (616))))
	{
		bi::bprint (
		    QS ("Assertion failure!\n'VR_WorldTextUtil_InitializePages' at 724\nExpression is false: 's != NULLSTR'\n"));
	}
	float nSeps = 0.0f;
	float len = E (xEntWorldText)->t_length;
	float i = 0.0f;
	while (frame.turn () && (i < len))
	{
		if (bi::str2chr (Str (s), i) == 36.0f)
		{
			qc::VR_WorldTextUtil_SetPageStringCharStartIdx (xEntWorldText, nSeps, i);
			nSeps = nSeps + 1.0f;
		}
		i = i + 1.0f;
	}
	return nSeps + 1.0f;
}

// buttons.qc:747
void func_worldtext_banner (Ent self)
{
	QCPP_FN (func_worldtext_banner);

	//
	// self.movetype = MOVETYPE_NONE;
	if (!((self->worldtext_halign == 0.0f) || (self->worldtext_halign == 1.0f) || (self->worldtext_halign == 2.0f)))
	{
		bi::bprint (QS (
		    "Assertion failure!\n'func_worldtext_banner' at 750\nExpression is false: 'self.worldtext_halign == 0 ||\n           self.worldtext_halign == 1 ||\n           self.worldtext_halign == 2'\n"));
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, self->model);
	if (QCPP_SEQ (self->worldtext, I (616)))
	{
		return;
	}
	self.set (&qfields::t_length, bi::strlen (self->worldtext));
	// Current page
	self.set (&qfields::state, 0.0f);
	// Number of pages
	self.set (&qfields::lip, qc::VR_WorldTextUtil_InitializePages (self));
	float wth = bi::worldtext_hmake ();
	self.set (&qfields::weapon, wth);
	bi::worldtext_hsetpos (wth, qc::realorigin (self));
	bi::worldtext_hsetangles (wth, self->angles + glm::vec3 (0.0f, 180.0f, 0.0f));
	bi::worldtext_hsethalign (wth, self->worldtext_halign);
	if (self->worldtext_scale != 0.0f)
	{
		bi::worldtext_hsetscale (wth, self->worldtext_scale);
	}
	if (self->worldtext_look != 0.0f) // hubtext: cut into what is behind it
	{
		bi::worldtext_hsetlook (wth, self->worldtext_look, 0.0f, self->worldtext_box);
	}
	if (self->lip > 1.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::func_worldtext_banner_think));
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		return;
	}
	bi::worldtext_hsettext (wth, self->worldtext);
}

// buttons.qc:793
void func_weapon_dispenser_use ()
{
	QCPP_FN (func_weapon_dispenser_use);
	const Ent self = game::self ();
	// WeaponInst_New(WeaponIdToBaseClipSize(self.weapon)) /* a new one, loaded ./,
	float t0 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (self->weapon)).bits ();
	glm::vec3 v0 = qc::randomVec (180.0f);
	QSETV (OFS_RETURN, qc::randomVec (20.0f));
	QSETV (OFS_RETURN, qc::LegacyThrowSpin (glm::vec3 (0.0f, 0.0f, 0.0f), QV (OFS_RETURN)));
	glm::vec3 v1 = QV (OFS_RETURN);
	float t90 = qc::WeaponIdToThrowDamage (self->weapon);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	QCALL (qc::CreateThrownWeapon, G->self, self->weapon, 0.0f, t0, self->origin, v0, glm::vec3 (0.0f, 0.0f, 0.0f), v1);
}

// buttons.qc:805
void func_weapon_dispenser (Ent self)
{
	QCPP_FN (func_weapon_dispenser);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, self->model);
	self.set (&qfields::use, game::Fn (fnum::func_weapon_dispenser_use));
}

// buttons.qc:827
float VR_WeaponGrabbable_Lowest (Ent w)
{
	QCPP_FN (VR_WeaponGrabbable_Lowest);
	glm::vec3 dlo = bi::drawnbounds (w, 0.0f);
	glm::vec3 dhi = bi::drawnbounds (w, 1.0f);
	glm::vec3 v0 = glm::vec3 (-1.0f, 0.0f, 0.0f) * E (w)->angles.x;
	bi::makevectors (
	    (v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (w)->angles.y)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (w)->angles.z));
	float lo = 100000.0f;
	float c = 0.0f;
	while (frame.turn () && (c < 8.0f))
	{
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * ((float)((int)c & (int)1.0f) != 0.0f ? dhi.x : dlo.x);
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * ((float)((int)c & (int)2.0f) != 0.0f ? dhi.y : dlo.y));
		glm::vec3 k = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ((float)((int)c & (int)4.0f) != 0.0f ? dhi.z : dlo.z));
		lo = qbi::min_ (lo, ((G->v_forward.z * k.x) - (G->v_right.z * k.y)) + (G->v_up.z * k.z));
		c = c + 1.0f;
	}
	return lo;
}

// buttons.qc:844
void VR_WeaponGrabbable_Clear (Ent w)
{
	QCPP_FN (VR_WeaponGrabbable_Clear);
	float lo = qc::VR_WeaponGrabbable_Lowest (w);
	bi::traceline (E (w)->origin, E (w)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (lo - 8.0f)), 1.0f, w);
	if ((G->trace_fraction >= 1.0f) || G->trace_startsolid)
	{
		return;
	}
	float lift = (G->trace_endpos.z + 1.0f) - (E (w)->origin.z + lo);
	if (lift > 0.0f)
	{
		bi::setorigin (w, E (w)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * lift));
	}
}

// buttons.qc:859
Ent VR_WeaponGrabbable_Make (Ent xSpawner)
{
	QCPP_FN (VR_WeaponGrabbable_Make);
	glm::vec3 rot = (float)((int)E (xSpawner)->spawnflags & (int)qk::WEAPON_GRABBABLE_AS_PLACED) != 0.0f
	                    ? E (xSpawner)->angles
	                    : qc::randomVec (180.0f);
	// AD support: an AD soldier's gun (20..27): its model and sounds (vr_ad_enemyguns.qc)
	qc::VR_ADGun_Placed (E (xSpawner)->weapon);
	// AD support: an AD melee weapon (vr_ad_melee.qc)
	qc::VR_ADMelee_Placed (E (xSpawner)->weapon, E (xSpawner)->weaponflags);
	// a new one, loaded
	int inst = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (E (xSpawner)->weapon)).ofs ();
	// AD support: an upgrade's prop (the toolgun)
	Ent (inst).set (&qfields::wi_adup, G->vr_grab_adup);
	// Dwell's weapons: a variant's prop (the toolgun; dw_items.qc DW_WeaponProp)
	Ent (inst).set (&qfields::wi_dwvar, G->vr_grab_dwvar);
	if (E (inst)->wi_dwvar != 0.0f)
	{
		Ent (inst).set (&qfields::wi_adup, 0.0f);
	}
	// (the Widowmaker's: its whole tube, not the super shotgun's 2)
	Ent (inst).set (&qfields::wi_clip, qc::VR_ClipSizeOf (game::self (), E (xSpawner)->weapon, Ent (inst)));
	float t90 = qc::WeaponIdToThrowDamage (E (xSpawner)->weapon);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	int w = QCALLI (qc::CreateThrownWeapon,
	                xSpawner,
	                E (xSpawner)->weapon,
	                E (xSpawner)->weaponflags,
	                inst,
	                E (xSpawner)->origin,
	                rot,
	                glm::vec3 (0.0f, 0.0f, 0.0f),
	                glm::vec3 (0.0f, 0.0f, 0.0f));
	G->vr_grab_made = Ent (w);
	Ent (w).set (&qfields::vr_grab_by_handle,
	             (float)((int)E (xSpawner)->spawnflags & (int)qk::WEAPON_GRABBABLE_BY_HANDLE) != 0.0f ? 1.0f : 0.0f);
	if (w)
	{
		qc::VR_WeaponGrabbable_Clear (Ent (w));
	}
	return Ent (w);
}

/*QUAKED func_weapon_grabbable (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A weapon lying about (Quake VR): "weapon" its id, "weaponflags" its flags. It falls from its origin and settles on its
shape. AS_PLACED: it lies as "angles" turn it (none: any way). BY_HANDLE: a hand closing anywhere on it takes it by its
handle, ready to use (never carried by one of its hotspots).
*/
// buttons.qc:892
void func_weapon_grabbable (Ent self)
{
	QCPP_FN (func_weapon_grabbable);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	if (QI (QCPP_SNE (self->model, I (616))))
	{
		bi::precache_model (self->model);
	}
	self.set (&qfields::model, game::Str (I (616)));
	bi::setmodel (self, Str (QI (0.0f)));
	qc::VR_WeaponGrabbable_Make (self);
}

// buttons.qc:909
void VR_WeaponClass_Spawn (Ent self, float xWid, float xFlags)
{
	QCPP_FN (VR_WeaponClass_Spawn);
	if (!QI (qc::VR_Pack_WeaponAvailable (xWid)))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::weapon, xWid);
	self.set (&qfields::weaponflags, xFlags);
	// (the weapon's; the spawner itself draws nothing)
	bi::precache_model (Str (QI (qc::WeaponIdToModel (xWid, xFlags).bits ())));
	qc::func_weapon_grabbable (self);
}

/*QUAKED weapon_axe (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
The axe lying ready to be picked up (Quake VR): a melee weapon. It falls from its origin and settles on the floor, a
physics object as func_weapon_grabbable's weapons (the same as one with weapon 2). In an Arcane Dimensions map AD's
own axe pickup spawns instead. AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:922
void weapon_axe (Ent self)
{
	QCPP_FN (weapon_axe);
	qc::VR_WeaponClass_Spawn (self, WID_AXE, 0.0f);
}

/*QUAKED weapon_knight_sword (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A knight's sword lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its origin and
settles on the floor (func_weapon_grabbable with weapon 13). AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:927
void weapon_knight_sword (Ent self)
{
	QCPP_FN (weapon_knight_sword);
	qc::VR_WeaponClass_Spawn (self, WID_SWORD, 0.0f);
}

/*QUAKED weapon_hknight_sword (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A death knight's sword lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its
origin and settles on the floor (func_weapon_grabbable with weapon 13, weaponflags 1). AS_PLACED: it lies as "angles"
turn it (none: any way).
*/
// buttons.qc:933
void weapon_hknight_sword (Ent self)
{
	QCPP_FN (weapon_hknight_sword);
	qc::VR_WeaponClass_Spawn (self, WID_SWORD, qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
}

/*QUAKED weapon_dagger (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A dagger lying ready to be picked up (Quake VR): a short one-handed blade, the knight's sword's kind (it swings, stabs,
sticks in and is thrown as a sword does). It falls from its origin and settles on the floor (func_weapon_grabbable with
weapon 13, weaponflags 3072). AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:939
void weapon_dagger (Ent self)
{
	QCPP_FN (weapon_dagger);
	// (tutfix3: the flags as the call returns them; the conversion read a stale OFS_RETURN, 0, so a dagger spawned as a
	// knight's sword and vrtutorial's dagger restock, seeing no dagger, made one every 6 seconds)
	qc::VR_WeaponClass_Spawn (self, WID_SWORD, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER));
}

/*QUAKED weapon_spear (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A spear lying ready to be picked up (Quake VR): an ash shaft with a steel head, held as a pole weapon as the Crystal Lance
is (the other hand anywhere on it); it thrusts, sticks in by its point, is thrown point first and uses no ammo. It falls
from its origin and settles on the floor (func_weapon_grabbable with weapon 13, weaponflags 3328). AS_PLACED: it lies as
"angles" turn it (none: any way).
*/
// buttons.qc:946
void weapon_spear (Ent self)
{
	QCPP_FN (weapon_spear);
	qc::VR_WeaponClass_Spawn (self, WID_SWORD, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR)); // (tutfix3: as weapon_dagger's)
}

/*QUAKED weapon_chainsaw (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
An ogre's chainsaw lying ready to be picked up (Quake VR): a melee weapon with a full tank of fuel. It falls from its
origin and settles on the floor (func_weapon_grabbable with weapon 14). AS_PLACED: it lies as "angles" turn it (none:
any way).
*/
// buttons.qc:952
void weapon_chainsaw (Ent self)
{
	QCPP_FN (weapon_chainsaw);
	qc::VR_WeaponClass_Spawn (self, WID_CHAINSAW, 0.0f);
}

/*QUAKED weapon_drill (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A huge two-handed step drill lying ready to be picked up (Quake VR): started with its ripcord as the chainsaw is, its
spinning bit grinds monsters and, with the destructible world on (vr_geomod), bores holes in walls. A full tank of fuel.
It falls from its origin and settles on the floor (func_weapon_grabbable with weapon 14, weaponflags 1). AS_PLACED: it
lies as "angles" turn it (none: any way).
*/
void weapon_drill (Ent self)
{
	// drillgun: the chainsaw's id with QVR_WPNFLAG_USE_SECONDARY_AMMO (VR_WEAPONS' model2: progs/v_drill.mdl)
	QCPP_VM ();
	qc::VR_WeaponClass_Spawn (self, 14.0f, qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
}

/*QUAKED weapon_gruntgun (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A grunt's burst rifle lying ready to be picked up (Quake VR): a 3-round burst, its magazine full (it takes no ammunition
of yours). It falls from its origin and settles on the floor (func_weapon_grabbable with weapon 15). AS_PLACED: it lies
as "angles" turn it (none: any way).
*/
// buttons.qc:958
void weapon_gruntgun (Ent self)
{
	QCPP_FN (weapon_gruntgun);
	qc::VR_WeaponClass_Spawn (self, WID_GRUNTGUN, 0.0f);
}

/*QUAKED weapon_enfrifle (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
An enforcer's laser rifle lying ready to be picked up (Quake VR): its cell full (it takes no ammunition of yours). It
falls from its origin and settles on the floor (func_weapon_grabbable with weapon 16). AS_PLACED: it lies as "angles"
turn it (none: any way).
*/
// buttons.qc:964
void weapon_enfrifle (Ent self)
{
	QCPP_FN (weapon_enfrifle);
	qc::VR_WeaponClass_Spawn (self, WID_ENFRIFLE, 0.0f);
}

// buttons.qc:986
Str VR_EnemyDispenser_Model (float choice)
{
	QCPP_FN (VR_EnemyDispenser_Model);
	if (choice == 5.0f)
	{
		return QS ("progs/knight.mdl");
	}
	if (choice == 6.0f)
	{
		return QS ("progs/hknight.mdl");
	}
	if (choice == 7.0f)
	{
		return QS ("progs/dog.mdl");
	}
	if (choice == 8.0f)
	{
		return QS ("progs/enforcer.mdl");
	}
	if (choice == 9.0f)
	{
		return QS ("progs/demon.mdl");
	}
	if (choice == 10.0f)
	{
		return QS ("progs/shalrath.mdl");
	}
	if (choice == 11.0f)
	{
		return QS ("progs/tarbaby.mdl");
	}
	if (choice == 12.0f)
	{
		return QS ("progs/grem.mdl");
	}
	if (choice == 13.0f)
	{
		return QS ("progs/scor.mdl");
	}
	if (choice == 14.0f)
	{
		return QS ("progs/mummy.mdl");
	}
	if (choice == 15.0f)
	{
		return QS ("progs/sword.mdl");
	}
	if (choice == 16.0f)
	{
		return QS ("progs/wrath.mdl");
	}
	if (choice == 17.0f)
	{
		return QS ("progs/s_wrath.mdl");
	}
	if (choice == 18.0f)
	{
		return QS ("progs/morph_eg.mdl");
	}
	if (choice == 19.0f)
	{
		return QS ("progs/dragon.mdl");
	}
	// (Honey's model only in its maps: monster_ogre_marksman)
	if (choice == 20.0f)
	{
		return QS ("progs/ogre.mdl");
	}
	if (choice == 30.0f)
	{
		return QS ("progs/zombie.mdl");
	}
	if (choice == 31.0f)
	{
		return QS ("progs/zombie.mdl");
	}
	if (choice == 32.0f)
	{
		return QS ("progs/demon.mdl");
	}
	if (choice == 33.0f)
	{
		return QS ("progs/demon.mdl");
	}
	// (MG3's own: its pack's, read in place)
	if (choice == 34.0f)
	{
		return QS ("owned/mg3/progs/ogre_rocket.mdl");
	}
	if (choice == 35.0f)
	{
		return QS ("owned/mg3/progs/dog_explosive.mdl");
	}
	if (choice == 36.0f)
	{
		return QS ("owned/mg3/progs/rknight.mdl");
	}
	if (choice == 40.0f)
	{
		return QS ("owned/mg3/progs/teleporter_eye_blink.mdl");
	}
	if (choice == 41.0f)
	{
		return QS ("progs/tarbaby.mdl");
	}
	if (choice == 42.0f)
	{
		return QS ("progs/player.mdl");
	}
	if (choice == 43.0f)
	{
		return QS ("owned/mg3/progs/player_hanging_animated.mdl");
	}
	if (choice == 44.0f)
	{
		return QS ("owned/mg3/progs/lavaman.mdl");
	}
	if (choice == 45.0f)
	{
		return QS ("owned/mg3/progs/shambler_blood.mdl");
	}
	// (Shub: the registered game's model, her eyes MG3's)
	if (choice == 60.0f)
	{
		return QS ("owned/mg3/progs/teleporter_eye.mdl");
	}
	if (choice == 61.0f)
	{
		return QS ("progs/zombie.mdl");
	}
	if (choice == 62.0f)
	{
		return QS ("owned/mg3/progs/teleporter_eye.mdl");
	}
	if (choice == 63.0f)
	{
		return QS ("owned/mg3/progs/teleporter_eye.mdl");
	}
	// (id's: MG3's spheres too, its spawn checks)
	if (choice == 50.0f)
	{
		return QS ("progs/boss.mdl");
	}
	// Dwell's (dwell/dw_monsters.qc; DWELL.md P2b)
	if (choice == 70.0f)
	{
		return QS ("progs/e1/mon_kami.mdl");
	}
	if (choice == 71.0f)
	{
		return QS ("progs/e2/mon_brute.mdl");
	}
	if (choice == 72.0f)
	{
		return QS ("progs/e2/mon_excavator.mdl");
	}
	if (choice == 73.0f)
	{
		return QS ("progs/mon_d1boss.mdl");
	}
	// AD support: AD's monsters (vr_ad_monsters.qc)
	if (choice >= 200.0f && QCPP_SNE (qc::VR_AD_DispenserModel (choice), QS ("")))
	{
		return qc::VR_AD_DispenserModel (choice);
	}
	return Str (I (616));
}

// buttons.qc:1034
void VR_EnemyDispenser_Spawn (float choice)
{
	QCPP_FN (VR_EnemyDispenser_Spawn);
	if (qc::VR_AD_DispenserSpawn (choice) != 0.0f)
	{
		// AD support: AD's monsters, from 100 (vr_ad_monsters.qc)
		return;
	}
	if (choice == 0.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_army"));
		qc::monster_army ();
		return;
	}
	if (choice == 1.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_ogre"));
		qc::monster_ogre (game::self ());
		return;
	}
	if (choice == 2.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_zombie"));
		qc::monster_zombie ();
		return;
	}
	if (choice == 3.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_shambler"));
		qc::monster_shambler (game::self ());
		return;
	}
	if (choice == 4.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_wizard"));
		qc::monster_wizard (game::self ());
		return;
	}
	if (choice == 5.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_knight"));
		qc::monster_knight ();
		return;
	}
	if (choice == 6.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_hell_knight"));
		qc::monster_hell_knight ();
		return;
	}
	if (choice == 7.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_dog"));
		qc::monster_dog (game::self ());
		return;
	}
	if (choice == 8.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_enforcer"));
		qc::monster_enforcer ();
		return;
	}
	if (choice == 9.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_demon1"));
		qc::monster_demon1 (game::self ());
		return;
	}
	if (choice == 10.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_shalrath"));
		qc::monster_shalrath (game::self ());
		return;
	}
	if (choice == 11.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_tarbaby"));
		qc::monster_tarbaby (game::self ());
		return;
	}
	if (choice == 12.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_gremlin"));
		qc::monster_gremlin (game::self ());
		return;
	}
	if (choice == 13.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_scourge"));
		qc::monster_scourge (game::self ());
		return;
	}
	if (choice == 14.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_mummy"));
		qc::monster_mummy (game::self ());
		return;
	}
	if (choice == 15.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_sword"));
		qc::monster_sword (game::self ());
		return;
	}
	if (choice == 16.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_wrath"));
		qc::monster_wrath (game::self ());
		return;
	}
	if (choice == 17.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_super_wrath"));
		qc::monster_super_wrath (game::self ());
		return;
	}
	// else if(choice == 18) { self.classname = "monster_morph";       self.spawnflags = 4 /* MORPH_EGYPT ./; monster_morph(); }
	if (choice == 18.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_morph"));
		game::self ().set (&qfields::spawnflags, 4.0f);
		qc::monster_morph (game::self ());
		return;
	}
	if (choice == 19.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_dragon"));
		qc::monster_dragon (game::self ());
		return;
	}
	if (choice == 20.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_ogre_marksman"));
		qc::monster_ogre_marksman (game::self ());
		return;
	}
	if (choice == 30.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_army_infected"));
		qc::monster_army_infected ();
		return;
	}
	if (choice == 31.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_knight_infected"));
		qc::monster_knight_infected ();
		return;
	}
	if (choice == 32.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_enforcer_infected"));
		qc::monster_enforcer_infected ();
		return;
	}
	if (choice == 33.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_hell_knight_infected"));
		qc::monster_hell_knight_infected ();
		return;
	}
	if (choice == 34.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_ogre_rocket"));
		qc::monster_ogre_rocket (game::self ());
		return;
	}
	if (choice == 35.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_demodog"));
		qc::monster_demodog (game::self ());
		return;
	}
	if (choice == 36.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_ranged_knight"));
		qc::monster_ranged_knight (game::self ());
		return;
	}
	if (choice == 40.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_orb"));
		qc::monster_orb (game::self ());
		return;
	}
	if (choice == 41.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_slime"));
		qc::monster_slime (game::self ());
		return;
	}
	if (choice == 42.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_ghost"));
		qc::monster_ghost ();
		return;
	}
	if (choice == 43.0f)
	{
		game::self ().set (&qfields::classname, QS ("misc_sacrifice"));
		qc::misc_sacrifice (game::self ());
		return;
	}
	if (choice == 44.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_lava_man"));
		qc::monster_lava_man_mg3 (game::self ());
		return;
	}
	if (choice == 45.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_super_shambler"));
		qc::monster_super_shambler (game::self ());
		return;
	}
	if (choice == 60.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_oldone_new"));
		qc::monster_oldone_new (game::self ());
		game::self ().set (&qfields::mg3_shub_free, 1.0f);
		return;
	}
	if (choice == 61.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_szombie"));
		qc::monster_szombie (game::self ());
		return;
	}
	if (choice == 62.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_shub_eye"));
		qc::monster_shub_eye (game::self ());
		return;
	}
	if (choice == 63.0f)
	{
		game::self ().set (&qfields::classname, QS ("monster_shub_seeker"));
		qc::monster_shub_seeker (game::self ());
		return;
	}
	if (choice == 50.0f)
	{
		qc::MG3_Chthon_FromSpawner (game::self (), G->activator);
		return;
	}
	// Dwell's (their spawn functions set their classnames)
	if (choice == 70.0f)
	{
		qc::dw_monster_kamikaze ();
		return;
	}
	if (choice == 71.0f)
	{
		qc::dw_monster_brute ();
		return;
	}
	if (choice == 72.0f)
	{
		qc::dw_monster_excavator ();
		return;
	}
	if (choice == 73.0f)
	{
		qc::dw_monster_d1boss ();
	}
}

// buttons.qc:1087
void func_enemy_dispenser_use ()
{
	QCPP_FN (func_enemy_dispenser_use);
	glm::vec3 org = E (G->self)->origin;
	// (its "angle": the monster faces it, as a map's monster does)
	float yaw = E (G->self)->angles.y;
	float choice = E (G->self)->weapon;
	int mdl = qc::VR_EnemyDispenser_Model (choice).id ();
	// (its model there: the monster's own spawn checks the rest)
	if (QCPP_SNE (mdl, I (616)) && !bi::fileexists (Str (mdl)))
	{
		if (QCPP_SEQ (E (G->activator)->classname, QS ("player")))
		{
			if (choice >= 40.0f && QCPP_SEQ (bi::substring (Str (mdl), 0.0f, 6.0f).id (), QS ("owned/")))
			{
				qc::centerprint (G->activator, QS ("Needs Dawn of the Machine (from the Quake re-release)"));
				return;
			}
			if ((choice >= 30.0f) && (choice <= 33.0f))
			{
				qc::centerprint (G->activator, QS ("Needs the full Quake (not the shareware)"));
				return;
			}
			if (choice >= 30.0f)
			{
				qc::centerprint (G->activator, QS ("Needs Dawn of the Machine (from the Quake re-release)"));
				return;
			}
			if (choice >= 14.0f)
			{
				qc::centerprint (G->activator, QS ("Needs Dissolution of Eternity (a Quake mission pack)"));
				return;
			}
			if (choice >= 12.0f)
			{
				qc::centerprint (G->activator, QS ("Needs Scourge of Armagon (a Quake mission pack)"));
				return;
			}
			qc::centerprint (G->activator, QS ("Needs the full Quake (not the shareware)"));
		}
		return;
	}
	G->self = Ent (bi::spawn ().ofs ());
	// (0; the tests' variants: 2 a statue knight, a multi-grenade ogre)
	game::self ().set (&qfields::spawnflags, qbi::cvar_hget (G->cvarh_vr_test_spawn_flags));
	if ((float)((int)E (G->self)->spawnflags & (int)2.0f) && ((choice == 5.0f) || (choice == 6.0f)))
	{
		// (a statue wakes when used: woken below, as its map's trigger would)
		game::self ().set (&qfields::targetname, QS ("vr_test_statue"));
	}
	// (before its spawn function: walkmonster_start's ideal_yaw is taken from it)
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	bi::setorigin (G->self, org);
	// AD support: a scripted boss named, or its spawn drops it (no trigger)
	qc::VR_AD_DispenserBossPrepare (game::self (), choice);
	qc::VR_EnemyDispenser_Spawn (choice);
	bi::setorigin (G->self, org);
	if (QCPP_SEQ (E (G->self)->targetname, QS ("vr_test_statue")) && E (G->self)->use.bits ())
	{
		// (Rogue's statue knight or hell knight: stone come alive)
		QCALLD (E (G->self)->use);
	}
	// AD support: the scripted boss woken, as its map's trigger would
	qc::VR_AD_DispenserBossWake ();
}

// buttons.qc:1150
void func_enemy_dispenser (Ent self)
{
	QCPP_FN (func_enemy_dispenser);
	if (self->weapon < 5.0f)
	{
		qc::monster_army_precache ();
		qc::monster_ogre_precache ();
		qc::monster_zombie_precache ();
		qc::monster_shambler_precache ();
		qc::monster_wizard_precache ();
	}
	else
	{
		int mdl = qc::VR_EnemyDispenser_Model (self->weapon).id ();
		float t0 = QCPP_SNE (mdl, I (616));
		if (QI (t0))
		{
			bi::fileexists (Str (mdl));
		}
		if (t0 && F (OFS_RETURN))
		{
			bi::precache_model (Str (mdl));
			// (the phantom swordsman's sword, made for its fall: with the map, not in its first dispensing, 14-20 ms)
			if (self->weapon == 15.0f)
			{
				qc::VR_ADMelee_Ensure (7.0f);
			}
		}
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, self->model);
	self.set (&qfields::use, game::Fn (fnum::func_enemy_dispenser_use));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
