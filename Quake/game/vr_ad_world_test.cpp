// vr_ad_world_test.cpp -- the game code of QuakeC's vr_ad_world_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/ad_func.h"
#include "decls/ad_items.h"
#include "decls/ad_triggers.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "gview/vr_ad_world_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_WorldTest = 19531;
constexpr int VR_Carry_Handtouch = 1073;
constexpr int button_handtouch = 2254;
constexpr int button_wpntouch = 2255;
constexpr int button_touch_any = 2265;
constexpr int forcegrabbable_touch = 3016;
constexpr int ad_BackpackTouch = 10578;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_world_test.qc:4
void AD_WorldTest (float request, Ent p)
{
	QCPP_FN (AD_WorldTest);
	float t10 = F (86619); // (read before written on a path: the VM's slot)
	float t9;
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	if (request == 61.0f)
	{
		int button = G->world.ofs ();
		float best = 999999.0f;
		int b = bi::find (G->world, fld::classname, QS ("func_button")).ofs ();
		while (frame.turn () && b)
		{
			if ((E (b)->ad_classtype != qk::ad_CT_FUNCBUTTON) || E (b)->max_health)
			{
			}
			else
			{
				float d = qbi::vlen (((E (b)->absmin + E (b)->absmax) * 0.5f) - glm::vec3 (338.0f, 314.0f, -312.0f));
				if (d < best)
				{
					best = d;
					button = b;
				}
			}
			b = bi::find (Ent (b), fld::classname, QS ("func_button")).ofs ();
		}
		if (!button)
		{
			bi::bprint (QS ("adworld: no AD touch button\n"));
			return;
		}
		float savedbits = E (p)->vrbits0;
		glm::vec3 savedhand = E (p)->handpos;
		glm::vec3 savedrot = E (p)->handrot;
		p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_HANDSTRACKED));
		G->self = Ent (button);
		G->other = p;
		float estate = E (button)->ad_estate;
		bi::bprint (bi::sprintf (QS ("adworld: button %s at %v target %s handlers %g/%g/%g\n"),
		                         E (button)->model.bits (),
		                         (E (button)->absmin + E (button)->absmax) * 0.5f,
		                         E (button)->target.bits (),
		                         float (E (button)->handtouch == game::Fn (fnum::button_handtouch)),
		                         float (E (button)->vr_wpntouch == game::Fn (fnum::button_wpntouch)),
		                         float (E (button)->touch == game::Fn (fnum::button_touch_any))));
		float mode = 0.0f;
		while (frame.turn () && (mode < 4.0f))
		{
			G->self = Ent (button);
			G->other = p;
			Ent (button).set (&qfields::ad_estate, qk::ad_ESTATE_ON);
			qc::ad_func_button_done (game::self ());
			bi::setorigin (Ent (button), E (button)->pos1);
			if (mode == 0.0f)
			{
				QCALLD (E (button)->handtouch);
			}
			else if (mode == 1.0f)
			{
				qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 0.0f);
				p.set (&qfields::handpos, (E (button)->absmin + E (button)->absmax) * 0.5f);
				p.set (&qfields::handrot, glm::vec3 (0.0f, 0.0f, 0.0f));
				G->self = p;
				qc::VR_Buttons_WeaponFrame ();
				G->self = Ent (button);
				// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
				qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
			}
			else
			{
				int prop = bi::spawn ().ofs ();
				Ent (prop).set (&qfields::vr_rigid, 1.0f);
				Ent (prop).set (&qfields::movetype, qk::MOVETYPE_TOSS);
				Ent (prop).set (&qfields::velocity, glm::vec3 (200.0f, 0.0f, 0.0f));
				Ent (prop).set (&qfields::carry_letgo, p);
				if (mode == 2.0f)
				{
					G->other = Ent (prop);
					QCALLD (E (button)->touch);
				}
				else
				{
					Ent (prop).set (&qfields::classname, QS ("vr_ad_button_test_prop"));
					bi::setsize (Ent (prop), glm::vec3 (-4.0f, -4.0f, -4.0f), glm::vec3 (4.0f, 4.0f, 4.0f));
					bi::setorigin (Ent (prop), (E (button)->absmin + E (button)->absmax) * 0.5f);
					G->self = p;
					qc::VR_Hand_Take (p, qk::cVR_MainHand, Ent (prop));
					qc::VR_Buttons_PropFrame (p, qk::cVR_MainHand);
					qc::VR_Hand_Release (p, qk::cVR_MainHand, QS ("test"));
					G->self = Ent (button);
				}
				bi::remove (Ent (prop));
			}
			bi::bprint (bi::sprintf (QS ("adworld: button mode %g opened %g activator %g\n"),
			                         mode,
			                         float (E (button)->state == qk::STATE_UP),
			                         float (E (button)->enemy == p)));
			// real AD targets, with real player activator
			qc::ad_func_button_wait ();
			mode = mode + 1.0f;
		}
		G->self = Ent (button);
		G->other = p;
		Ent (button).set (&qfields::state, qk::STATE_BOTTOM);
		Ent (button).set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
		QCALLD (E (button)->handtouch);
		qc::VR_Button_PressBy (p, qk::cVR_MainHand, Ent (button));
		bi::bprint (bi::sprintf (QS ("adworld: disabled button stayed shut %g\n"),
		                         float (E (button)->state == qk::STATE_BOTTOM)));
		Ent (button).set (&qfields::ad_estate, estate);
		qc::ad_func_button_done (game::self ());
		bi::setorigin (Ent (button), E (button)->pos1);
		p.set (&qfields::vrbits0, savedbits);
		p.set (&qfields::handpos, savedhand);
		p.set (&qfields::handrot, savedrot);
	}
	else if (request == 62.0f)
	{
		float count = 0.0f;
		float physical = 0.0f;
		int b_77519 = bi::nextent (G->world).ofs ();
		while (frame.turn () && b_77519)
		{
			t9 = E (b_77519)->ad_touch2 != game::Fn (fnum::ad_BackpackTouch);
			if (!QI (t9))
			{
				t10 = QCPP_SEQ (E (b_77519)->model, QS (""));
			}
			if (t9 || t10)
			{
			}
			else
			{
				count = count + 1.0f;
				t9 = E (b_77519)->vr_rigid;
				t10 = (t9 != 0.0f) && (E (b_77519)->handtouch == game::Fn (fnum::VR_Carry_Handtouch));
				t9 = t9 && t10;
				if (QI (t9))
				{
					t10 = E (b_77519)->touch == game::Fn (fnum::forcegrabbable_touch);
				}
				if (t9 && t10)
				{
					physical = physical + 1.0f;
				}
				if (count <= 3.0f)
				{
					bi::bprint (bi::sprintf (QS ("adworld: map bag %s size %v holster %g rigid %g\n"),
					                         E (b_77519)->model.bits (),
					                         E (b_77519)->maxs - E (b_77519)->mins,
					                         E (b_77519)->vr_pickup_obj,
					                         E (b_77519)->vr_rigid));
				}
			}
			b_77519 = bi::nextent (Ent (b_77519)).ofs ();
		}
		bi::bprint (bi::sprintf (QS ("adworld: map bags %g physical %g\n"), count, physical));
		int donor = bi::spawn ().ofs ();
		Ent (donor).set (&qfields::origin, E (p)->origin + glm::vec3 (64.0f, 0.0f, 24.0f));
		Ent (donor).set (&qfields::ad_classtype, qk::ad_CT_MONENFORCER);
		Ent (donor).set (&qfields::ammo_shells, 5.0f);
		G->self = Ent (donor);
		qc::ad_DropBackpack ();
		bi::remove (Ent (donor));
		int bag = G->world.ofs ();
		int b_77522 = bi::find (G->world, fld::classname, QS ("item_backpack")).ofs ();
		while (frame.turn () && b_77522)
		{
			t9 = E (b_77522)->ad_classtype == qk::ad_CT_AMMODROPPACK;
			if (QI (t9))
			{
				t10 = E (b_77522)->ammo_shells == 5.0f;
			}
			if (t9 && t10)
			{
				bag = b_77522;
			}
			b_77522 = bi::find (Ent (b_77522), fld::classname, QS ("item_backpack")).ofs ();
		}
		if (!bag)
		{
			bi::bprint (QS ("adworld: drop missing\n"));
			G->self = Ent (os);
			G->other = Ent (oo);
			return;
		}
		float savedflags = E (p)->flags;
		float savedbits_77524 = E (p)->vrbits0;
		float savedhotspot = E (p)->mainhand_hotspot;
		glm::vec3 savedhand_77526 = E (p)->handpos;
		p.set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_HANDSTRACKED));
		p.set (&qfields::ammo_shells, 0.0f);
		G->self = Ent (bag);
		G->other = p;
		QCALLD (E (bag)->touch);
		bi::bprint (bi::sprintf (QS ("adworld: walkover ammo %g bag %s size %v rigid %g expiry %g\n"),
		                         E (p)->ammo_shells,
		                         E (bag)->model.bits (),
		                         E (bag)->maxs - E (bag)->mins,
		                         E (bag)->vr_rigid,
		                         E (bag)->nextthink2 - G->time));
		p.set (&qfields::touchinghand, qk::cVR_MainHand);
		p.set (&qfields::handpos, E (bag)->origin);
		qc::VRSetMainHandGrabbingBit (p, 1.0f);
		qc::VRSetMainHandPrevGrabbingBit (p, 0.0f);
		G->self = Ent (bag);
		G->other = p;
		QCALLD (E (bag)->handtouch);
		t9 = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs () == bag;
		bi::bprint (bi::sprintf (QS ("adworld: grabbed %g carry %g\n"), t9, float (E (bag)->carry_player == p)));
		qc::VRSetMainHandGrabbingBit (p, 0.0f);
		p.set (&qfields::mainhand_hotspot, qk::QVR_HS_RIGHT_SHOULDER_HOLSTER);
		G->self = p;
		qc::VR_Carry_HandFrame (qk::cVR_MainHand);
		int t90 = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
		bi::bprint (bi::sprintf (QS ("adworld: holster ammo %g held %g models %s/%s\n"),
		                         E (p)->ammo_shells,
		                         float (t90 != G->world.ofs ()),
		                         E (p)->weaponmodel.bits (),
		                         E (p)->weaponmodel2.bits ()));
		int placed = bi::spawn ().ofs ();
		Ent (placed).set (&qfields::classname, QS ("item_backpack"));
		Ent (placed).set (&qfields::origin, E (p)->origin + glm::vec3 (96.0f, 0.0f, 24.0f));
		Ent (placed).set (&qfields::ammo_shells, 5.0f);
		// placed.spawnflags = ad_BACKPACK_SHELLS | ad_ITEM_RESPAWN;
		Ent (placed).set (&qfields::spawnflags, 17.0f);
		G->self = Ent (placed);
		qc::ad_item_backpack (game::self ());
		qc::ad_item_backpack_setup ();
		Ent (placed).set (&qfields::ad_attack_finished, 0.0f);
		qc::ad_item_on ();
		glm::vec3 firstsize = E (placed)->maxs - E (placed)->mins;
		qc::ad_item_off (game::self ());
		qc::ad_item_on ();
		t9 = E (placed)->vr_rigid && (E (placed)->touch == game::Fn (fnum::forcegrabbable_touch)) &&
		     (E (placed)->handtouch == game::Fn (fnum::VR_Carry_Handtouch));
		bi::bprint (bi::sprintf (QS ("adworld: restored bag physical %g same size %g holster %g\n"),
		                         t9,
		                         float (qveq (firstsize, E (placed)->maxs - E (placed)->mins)),
		                         float (E (placed)->vr_pickup_obj == qk::QVR_PICKUPOBJ_HOLSTER)));
		bi::remove (Ent (placed));
		p.set (&qfields::flags, savedflags);
		p.set (&qfields::vrbits0, savedbits_77524);
		p.set (&qfields::mainhand_hotspot, savedhotspot);
		p.set (&qfields::handpos, savedhand_77526);
	}
	else if (request == 63.0f)
	{
		int ladder = bi::find (G->world, fld::classname, QS ("trigger_ladder")).ofs ();
		if (!ladder)
		{
			bi::bprint (QS ("adworld: no ladder\n"));
			return;
		}
		float bits = E (p)->vrbits0;
		float oldflags = E (ladder)->spawnflags;
		float oldgrav = E (p)->gravity;
		// float ladders = cvar_hget(cvarh_vr_climb_ladders); (vr_climb retired, tutpanels: cfg 1, once climbing off, is
		// ladders off too)
		float ladders = qbi::cvar_hget (G->cvarh_vr_climb_ladders);
		p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_HANDSTRACKED));
		Ent (ladder).set (&qfields::ad_bmodel_act, p);
		float cfg = 0.0f;
		while (frame.turn () && (cfg < 3.0f))
		{
			// cvar_set("vr_climb_ladders", cfg ? "0" : "1");
			bi::cvar_set (QS ("vr_climb_ladders"), Str (cfg != 0.0f ? QS ("0").id () : QS ("1").id ()));
			float mode_77542 = 0.0f;
			while (frame.turn () && (mode_77542 < 2.0f))
			{
				// p.velocity = '21 0 -17'; p.button2 = 1; p.ad_onladder = ad_LADDER_NONE; p.gravity = oldgrav;
				p.set (&qfields::velocity, glm::vec3 (21.0f, 0.0f, -17.0f));
				p.set (&qfields::button2, 1.0f);
				p.set (&qfields::ad_onladder, 0.0f);
				p.set (&qfields::gravity, oldgrav);
				p.set (&qfields::vr_ad_laddergravity, 0.0f);
				Ent (ladder).set (&qfields::spawnflags, mode_77542 != 0.0f ? qk::ad_TRIG_LADDERVELOCITY : 0.0f);
				G->self = Ent (ladder);
				qc::ad_trigger_ladder_fire (game::self ());
				G->self = p;
				qc::AD_PlayerPreThink (game::self ());
				bi::bprint (bi::sprintf (QS ("adworld: ladder cfg %g mode %g velocity %v state %g gravity %g\n"),
				                         cfg,
				                         mode_77542,
				                         E (p)->velocity,
				                         E (p)->ad_onladder,
				                         E (p)->gravity));
				if (E (p)->vr_ad_laddergravity != 0.0f)
				{
					p.set (&qfields::gravity, E (p)->vr_ad_laddergravity);
				}
				// p.vr_ad_laddergravity = 0; p.ad_onladder = ad_LADDER_NONE;
				p.set (&qfields::vr_ad_laddergravity, 0.0f);
				p.set (&qfields::ad_onladder, 0.0f);
				mode_77542 = mode_77542 + 1.0f;
			}
			cfg = cfg + 1.0f;
		}
		// cvar_set("vr_climb_ladders", ftos(ladders));
		bi::cvar_set (QS ("vr_climb_ladders"), Str (QI (bi::ftos (ladders).bits ())));
		p.set (&qfields::vrbits0, bits);
		p.set (&qfields::button2, 0.0f);
		Ent (ladder).set (&qfields::spawnflags, oldflags);
		p.set (&qfields::gravity, oldgrav);
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else if (request == 64.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 180.0f, 0.0f));
		bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * 512.0f), 1.0f, p);
		glm::vec3 wall = G->trace_endpos;
		glm::vec3 n = G->trace_plane_normal;
		int flat = bi::spawn ().ofs ();
		Ent (flat).set (&qfields::classname, QS ("vr_test_flatladder"));
		Ent (flat).set (&qfields::solid, qk::SOLID_TRIGGER);
		Ent (flat).set (&qfields::vr_climb_ladder, 1.0f);
		bi::setorigin (Ent (flat), glm::vec3 (0.0f, 0.0f, 0.0f));
		glm::vec3 lo = wall - glm::vec3 (16.0f, 16.0f, 0.0f);
		glm::vec3 hi = wall + glm::vec3 (16.0f, 16.0f, 128.0f);
		if (n.x > 0.0f)
		{
			lo.x = wall.x;
			hi.x = wall.x + 24.0f;
		}
		else
		{
			lo.x = wall.x - 24.0f;
			hi.x = wall.x;
		}
		lo.z = E (p)->origin.z + E (p)->mins.z;
		bi::setsize (Ent (flat), lo, hi);
		bi::bprint (bi::sprintf (QS ("adworld: flat ladder wall %g %g %g normal %g %g %g fraction %g\n"),
		                         wall.x,
		                         wall.y,
		                         wall.z,
		                         n.x,
		                         n.y,
		                         n.z,
		                         G->trace_fraction));
	}
	G->self = Ent (os);
	G->other = Ent (oo);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
