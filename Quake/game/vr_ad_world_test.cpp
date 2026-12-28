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

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm adworld_button_mode_g_opened_g {70423}; // "adworld: button mode %g opened %g activator %g\n"
constexpr game::StrImm adworld_button_s_at_v_target {70421}; // "adworld: button %s at %v target %s handlers %g/%g/%g\n"
constexpr game::StrImm adworld_disabled_button_stayed_shut_g {70424}; // "adworld: disabled button stayed shut %g\n"
constexpr game::StrImm adworld_drop_missing_nl {70430}; // "adworld: drop missing\n"
constexpr game::StrImm adworld_flat_ladder_wall_g_g {70448}; // "adworld: flat ladder wall %g %g %g normal %g %g %g fracti..."
constexpr game::StrImm adworld_grabbed_g_carry_g_nl {70432}; // "adworld: grabbed %g carry %g\n"
constexpr game::StrImm adworld_holster_ammo_g_held_g {70433}; // "adworld: holster ammo %g held %g models %s/%s\n"
constexpr game::StrImm adworld_ladder_cfg_g_mode_g {70443}; // "adworld: ladder cfg %g mode %g velocity %v state %g gravi..."
constexpr game::StrImm adworld_map_bag_s_size_v {70425}; // "adworld: map bag %s size %v holster %g rigid %g\n"
constexpr game::StrImm adworld_map_bags_g_physical_g {70426}; // "adworld: map bags %g physical %g\n"
constexpr game::StrImm adworld_no_ad_touch_button_nl {70420}; // "adworld: no AD touch button\n"
constexpr game::StrImm adworld_no_ladder_nl {70439}; // "adworld: no ladder\n"
constexpr game::StrImm adworld_restored_bag_physical_g_same {70437}; // "adworld: restored bag physical %g same size %g holster %g\n"
constexpr game::StrImm adworld_walkover_ammo_g_bag_s {70431}; // "adworld: walkover ammo %g bag %s size %v rigid %g expiry ..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm item_backpack {68207}; // "item_backpack"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm trigger_ladder {70438}; // "trigger_ladder"
constexpr game::StrImm vr_ad_button_test_prop {70422}; // "vr_ad_button_test_prop"
constexpr game::StrImm vr_climb_ladders {51731}; // "vr_climb_ladders"
constexpr game::StrImm vr_test_flatladder {70444}; // "vr_test_flatladder"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_world_test.qc:4
void AD_WorldTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WorldTest);
	float t10 = F (86619); // (read before written on a path: the VM's slot)
	float best, d, savedbits, estate, mode, count, physical, savedflags, savedbits_77524, savedhotspot, bits, oldflags,
	    oldgrav, ladders, cfg, mode_77542, ternary_77543, t9;
	int os, oo, button, b, prop, b_77519, donor, bag, b_77522, placed, ladder, ternary_77541, flat;
	glm::vec3 savedhand, savedrot, savedhand_77526, firstsize, wall, n, lo, hi;
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// if(request == 61)
	if (request == 61.0f)
	{
		// entity button = world;
		button = G->world.ofs ();
		// float best = 999999;
		best = 999999.0f;
		// for(entity b = find(world, classname, "func_button"); b; b = find(b, classname, "func_button"))
		b = bi::find (G->world, fld::classname, qstr::func_button).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!b)
				break;
			// if(b.ad_classtype != ad_CT_FUNCBUTTON || b.max_health) continue;
			if ((E (b)->ad_classtype != qk::ad_CT_FUNCBUTTON) || E (b)->max_health)
			{
				// float d = vlen((b.absmin + b.absmax) * 0.5 - '338 314 -312');
			}
			else
			{
				d = qbi::vlen (((E (b)->absmin + E (b)->absmax) * 0.5f) - glm::vec3 (338.0f, 314.0f, -312.0f));
				// if(d < best) { best = d; button = b; }
				if (d < best)
				{
					best = d;
					button = b;
				}
				// }
			}
			b = bi::find (Ent (b), fld::classname, qstr::func_button).ofs ();
		}
		// if(!button) { bprint("adworld: no AD touch button\n"); return; }
		if (!button)
		{
			bi::bprint (qstr::adworld_no_ad_touch_button_nl);
			return;
		}
		// float savedbits = p.vrbits0;
		savedbits = E (p)->vrbits0;
		// vector savedhand = p.handpos, savedrot = p.handrot;
		savedhand = E (p)->handpos;
		savedrot = E (p)->handrot;
		// p.vrbits0 |= QVR_VRBITS0_HANDSTRACKED;
		p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_HANDSTRACKED));
		// self = button; other = p;
		G->self = Ent (button);
		G->other = p;
		// float estate = button.ad_estate;
		estate = E (button)->ad_estate;
		// (button.absmin + button.absmax)*0.5, button.target, button.handtouch == button_handtouch,
		// button.vr_wpntouch == button_wpntouch, button.touch == button_touch_any));
		bi::bprint (bi::sprintf (qstr::adworld_button_s_at_v_target,
		                         E (button)->model.bits (),
		                         (E (button)->absmin + E (button)->absmax) * 0.5f,
		                         E (button)->target.bits (),
		                         float (E (button)->handtouch == game::Fn (fnum::button_handtouch)),
		                         float (E (button)->vr_wpntouch == game::Fn (fnum::button_wpntouch)),
		                         float (E (button)->touch == game::Fn (fnum::button_touch_any))));
		// for(float mode = 0; mode < 4; ++mode)
		mode = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(mode < 4.0f))
				break;
			// self = button; other = p;
			G->self = Ent (button);
			G->other = p;
			// button.ad_estate = ad_ESTATE_ON;
			Ent (button).set (&qfields::ad_estate, qk::ad_ESTATE_ON);
			// ad_func_button_done();
			qc::ad_func_button_done (game::self ());
			// setorigin(button, button.pos1);
			bi::setorigin (Ent (button), E (button)->pos1);
			// if(mode == 0) button.handtouch();
			if (mode == 0.0f)
			{
				QCALLD (E (button)->handtouch);
				// else if(mode == 1)
			}
			else if (mode == 1.0f)
			{
				// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 0);
				qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 4.0f, 0.0f, 0.0f);
				// p.handpos = (button.absmin + button.absmax) * 0.5;
				p.set (&qfields::handpos, (E (button)->absmin + E (button)->absmax) * 0.5f);
				// p.handrot = '0 0 0';
				p.set (&qfields::handrot, glm::vec3 (0.0f, 0.0f, 0.0f));
				// self = p; VR_Buttons_WeaponFrame(); self = button;
				G->self = p;
				qc::VR_Buttons_WeaponFrame ();
				G->self = Ent (button);
				// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
				qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
				// else
				// entity prop = spawn();
			}
			else
			{
				prop = bi::spawn ().ofs ();
				// prop.vr_rigid = 1; prop.movetype = MOVETYPE_TOSS; prop.velocity = '200 0 0'; prop.carry_letgo = p;
				Ent (prop).set (&qfields::vr_rigid, 1.0f);
				Ent (prop).set (&qfields::movetype, qk::MOVETYPE_TOSS);
				Ent (prop).set (&qfields::velocity, glm::vec3 (200.0f, 0.0f, 0.0f));
				Ent (prop).set (&qfields::carry_letgo, p);
				// if(mode == 2) { other = prop; button.touch(); }
				if (mode == 2.0f)
				{
					G->other = Ent (prop);
					QCALLD (E (button)->touch);
					// else
					// prop.classname = "vr_ad_button_test_prop";
				}
				else
				{
					Ent (prop).set (&qfields::classname, qstr::vr_ad_button_test_prop);
					// setsize(prop, '-4 -4 -4', '4 4 4');
					bi::setsize (Ent (prop), glm::vec3 (-4.0f, -4.0f, -4.0f), glm::vec3 (4.0f, 4.0f, 4.0f));
					// setorigin(prop, (button.absmin + button.absmax) * 0.5);
					bi::setorigin (Ent (prop), (E (button)->absmin + E (button)->absmax) * 0.5f);
					// self = p; VR_Hand_Take(p, cVR_MainHand, prop);
					G->self = p;
					qc::VR_Hand_Take (p, qk::cVR_MainHand, Ent (prop));
					// VR_Buttons_PropFrame(p, cVR_MainHand);
					qc::VR_Buttons_PropFrame (p, qk::cVR_MainHand);
					// VR_Hand_Release(p, cVR_MainHand, "test"); self = button;
					qc::VR_Hand_Release (p, qk::cVR_MainHand, qstr::test);
					G->self = Ent (button);
					// remove(prop);
				}
				bi::remove (Ent (prop));
				// bprint(sprintf("adworld: button mode %g opened %g activator %g\n", mode, button.state == ad_STATE_UP, button.enemy == p));
			}
			bi::bprint (bi::sprintf (qstr::adworld_button_mode_g_opened_g,
			                         mode,
			                         float (E (button)->state == qk::STATE_UP),
			                         float (E (button)->enemy == p)));
			// ad_func_button_wait(); // real AD targets, with real player activator
			qc::ad_func_button_wait ();
			// }
			mode = mode + 1.0f;
		}
		// self = button; other = p;
		G->self = Ent (button);
		G->other = p;
		// button.state = ad_STATE_BOTTOM; button.ad_estate = ad_ESTATE_DISABLE;
		Ent (button).set (&qfields::state, qk::STATE_BOTTOM);
		Ent (button).set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
		// button.handtouch();
		QCALLD (E (button)->handtouch);
		// VR_Button_PressBy(p, cVR_MainHand, button);
		qc::VR_Button_PressBy (p, qk::cVR_MainHand, Ent (button));
		// bprint(sprintf("adworld: disabled button stayed shut %g\n", button.state == ad_STATE_BOTTOM));
		bi::bprint (
		    bi::sprintf (qstr::adworld_disabled_button_stayed_shut_g, float (E (button)->state == qk::STATE_BOTTOM)));
		// button.ad_estate = estate;
		Ent (button).set (&qfields::ad_estate, estate);
		// ad_func_button_done(); setorigin(button, button.pos1);
		qc::ad_func_button_done (game::self ());
		bi::setorigin (Ent (button), E (button)->pos1);
		// p.vrbits0 = savedbits; p.handpos = savedhand; p.handrot = savedrot;
		p.set (&qfields::vrbits0, savedbits);
		p.set (&qfields::handpos, savedhand);
		p.set (&qfields::handrot, savedrot);
		// else if(request == 62)
	}
	else if (request == 62.0f)
	{
		// float count = 0, physical = 0;
		count = 0.0f;
		physical = 0.0f;
		// for(entity b = nextent(world); b; b = nextent(b))
		b_77519 = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!b_77519)
				break;
			// if(b.ad_touch2 != ad_BackpackTouch || b.model == "") continue;
			t9 = E (b_77519)->ad_touch2 != game::Fn (fnum::ad_BackpackTouch);
			if (!QI (t9))
			{
				t10 = QCPP_SEQ (E (b_77519)->model, qstr::empty);
			}
			if (t9 || t10)
			{
				// count++;
			}
			else
			{
				count = count + 1.0f;
				// if(b.vr_rigid && b.handtouch == VR_Carry_Handtouch && b.touch == forcegrabbable_touch) physical++;
				t9 = E (b_77519)->vr_rigid;
				t10 = t9 != 0.0f;
				if (QI (t10))
				{
					t10 = E (b_77519)->handtouch == game::Fn (fnum::VR_Carry_Handtouch);
				}
				t9 = t9 && t10;
				if (QI (t9))
				{
					t10 = E (b_77519)->touch == game::Fn (fnum::forcegrabbable_touch);
				}
				if (t9 && t10)
				{
					physical = physical + 1.0f;
				}
				// if(count <= 3) bprint(sprintf("adworld: map bag %s size %v holster %g rigid %g\n", b.model,
				if (count <= 3.0f)
				{
					// b.maxs - b.mins, b.vr_pickup_obj, b.vr_rigid));
					bi::bprint (bi::sprintf (qstr::adworld_map_bag_s_size_v,
					                         E (b_77519)->model.bits (),
					                         E (b_77519)->maxs - E (b_77519)->mins,
					                         E (b_77519)->vr_pickup_obj,
					                         E (b_77519)->vr_rigid));
				}
				// }
			}
			b_77519 = bi::nextent (Ent (b_77519)).ofs ();
		}
		// bprint(sprintf("adworld: map bags %g physical %g\n", count, physical));
		bi::bprint (bi::sprintf (qstr::adworld_map_bags_g_physical_g, count, physical));
		// entity donor = spawn(); donor.origin = p.origin + '64 0 24'; donor.ad_classtype = ad_CT_MONENFORCER;
		donor = bi::spawn ().ofs ();
		Ent (donor).set (&qfields::origin, E (p)->origin + glm::vec3 (64.0f, 0.0f, 24.0f));
		Ent (donor).set (&qfields::ad_classtype, qk::ad_CT_MONENFORCER);
		// donor.ammo_shells = 5;
		Ent (donor).set (&qfields::ammo_shells, 5.0f);
		// self = donor; ad_DropBackpack(); remove(donor);
		G->self = Ent (donor);
		qc::ad_DropBackpack ();
		bi::remove (Ent (donor));
		// entity bag = world;
		bag = G->world.ofs ();
		// for(entity b = find(world, classname, "item_backpack"); b; b = find(b, classname, "item_backpack"))
		b_77522 = bi::find (G->world, fld::classname, qstr::item_backpack).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!b_77522)
				break;
			// if(b.ad_classtype == ad_CT_AMMODROPPACK && b.ammo_shells == 5) bag = b;
			t9 = E (b_77522)->ad_classtype == qk::ad_CT_AMMODROPPACK;
			if (QI (t9))
			{
				t10 = E (b_77522)->ammo_shells == 5.0f;
			}
			if (t9 && t10)
			{
				bag = b_77522;
			}
			b_77522 = bi::find (Ent (b_77522), fld::classname, qstr::item_backpack).ofs ();
		}
		// if(!bag) { bprint("adworld: drop missing\n"); self=os;other=oo;return; }
		if (!bag)
		{
			bi::bprint (qstr::adworld_drop_missing_nl);
			G->self = Ent (os);
			G->other = Ent (oo);
			return;
		}
		// float savedflags = p.flags, savedbits = p.vrbits0, savedhotspot = p.mainhand_hotspot;
		savedflags = E (p)->flags;
		savedbits_77524 = E (p)->vrbits0;
		savedhotspot = E (p)->mainhand_hotspot;
		// vector savedhand = p.handpos;
		savedhand_77526 = E (p)->handpos;
		// p.flags -= p.flags & FL_NOTARGET;
		t9 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET);
		p.set (&qfields::flags, t9);
		// p.vrbits0 |= QVR_VRBITS0_HANDSTRACKED;
		p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_HANDSTRACKED));
		// p.ammo_shells = 0;
		p.set (&qfields::ammo_shells, 0.0f);
		// self = bag; other = p; bag.touch();
		G->self = Ent (bag);
		G->other = p;
		QCALLD (E (bag)->touch);
		// bag.model, bag.maxs - bag.mins, bag.vr_rigid, bag.nextthink2 - time));
		bi::bprint (bi::sprintf (qstr::adworld_walkover_ammo_g_bag_s,
		                         E (p)->ammo_shells,
		                         E (bag)->model.bits (),
		                         E (bag)->maxs - E (bag)->mins,
		                         E (bag)->vr_rigid,
		                         E (bag)->nextthink2 - G->time));
		// p.touchinghand = cVR_MainHand; p.handpos = bag.origin;
		p.set (&qfields::touchinghand, qk::cVR_MainHand);
		p.set (&qfields::handpos, E (bag)->origin);
		// VRSetMainHandGrabbingBit(p, TRUE); VRSetMainHandPrevGrabbingBit(p, FALSE);
		qc::VRSetMainHandGrabbingBit (p, 1.0f);
		qc::VRSetMainHandPrevGrabbingBit (p, 0.0f);
		// self = bag; other = p; bag.handtouch();
		G->self = Ent (bag);
		G->other = p;
		QCALLD (E (bag)->handtouch);
		// bprint(sprintf("adworld: grabbed %g carry %g\n", VR_Carry_Held(p, cVR_MainHand) == bag, bag.carry_player == p));
		t9 = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs () == bag;
		bi::bprint (bi::sprintf (qstr::adworld_grabbed_g_carry_g_nl, t9, float (E (bag)->carry_player == p)));
		// VRSetMainHandGrabbingBit(p, FALSE);
		qc::VRSetMainHandGrabbingBit (p, 0.0f);
		// p.mainhand_hotspot = QVR_HS_RIGHT_SHOULDER_HOLSTER;
		p.set (&qfields::mainhand_hotspot, qk::QVR_HS_RIGHT_SHOULDER_HOLSTER);
		// self = p; VR_Carry_HandFrame(cVR_MainHand);
		G->self = p;
		qc::VR_Carry_HandFrame (qk::cVR_MainHand);
		// VR_Carry_Held(p, cVR_MainHand) != world, p.weaponmodel, p.weaponmodel2));
		I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_MainHand).ofs ();
		bi::bprint (bi::sprintf (qstr::adworld_holster_ammo_g_held_g,
		                         E (p)->ammo_shells,
		                         float (I (OFS_RETURN) != G->world.ofs ()),
		                         E (p)->weaponmodel.bits (),
		                         E (p)->weaponmodel2.bits ()));
		// entity placed = spawn(); placed.classname = "item_backpack";
		placed = bi::spawn ().ofs ();
		Ent (placed).set (&qfields::classname, qstr::item_backpack);
		// placed.origin = p.origin + '96 0 24'; placed.ammo_shells = 5;
		Ent (placed).set (&qfields::origin, E (p)->origin + glm::vec3 (96.0f, 0.0f, 24.0f));
		Ent (placed).set (&qfields::ammo_shells, 5.0f);
		// placed.spawnflags = ad_BACKPACK_SHELLS | ad_ITEM_RESPAWN;
		Ent (placed).set (&qfields::spawnflags, 17.0f);
		// self = placed; ad_item_backpack(); ad_item_backpack_setup();
		G->self = Ent (placed);
		qc::ad_item_backpack (game::self ());
		qc::ad_item_backpack_setup ();
		// placed.ad_attack_finished = 0; ad_item_on();
		Ent (placed).set (&qfields::ad_attack_finished, 0.0f);
		qc::ad_item_on ();
		// vector firstsize = placed.maxs - placed.mins;
		firstsize = E (placed)->maxs - E (placed)->mins;
		// ad_item_off(); ad_item_on();
		qc::ad_item_off (game::self ());
		qc::ad_item_on ();
		// placed.vr_rigid && placed.touch == forcegrabbable_touch && placed.handtouch == VR_Carry_Handtouch,
		t9 = E (placed)->vr_rigid;
		t10 = t9 != 0.0f;
		if (QI (t10))
		{
			t10 = E (placed)->touch == game::Fn (fnum::forcegrabbable_touch);
		}
		t9 = t9 && t10;
		if (QI (t9))
		{
			t10 = E (placed)->handtouch == game::Fn (fnum::VR_Carry_Handtouch);
		}
		t9 = t9 && t10;
		// firstsize == placed.maxs - placed.mins, placed.vr_pickup_obj == QVR_PICKUPOBJ_HOLSTER));
		bi::bprint (bi::sprintf (qstr::adworld_restored_bag_physical_g_same,
		                         t9,
		                         float (qveq (firstsize, E (placed)->maxs - E (placed)->mins)),
		                         float (E (placed)->vr_pickup_obj == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)));
		// remove(placed);
		bi::remove (Ent (placed));
		// p.flags = savedflags; p.vrbits0 = savedbits; p.mainhand_hotspot = savedhotspot; p.handpos = savedhand;
		p.set (&qfields::flags, savedflags);
		p.set (&qfields::vrbits0, savedbits_77524);
		p.set (&qfields::mainhand_hotspot, savedhotspot);
		p.set (&qfields::handpos, savedhand_77526);
		// else if(request == 63)
	}
	else if (request == 63.0f)
	{
		// entity ladder = find(world, classname, "trigger_ladder");
		ladder = bi::find (G->world, fld::classname, qstr::trigger_ladder).ofs ();
		// if(!ladder) { bprint("adworld: no ladder\n"); return; }
		if (!ladder)
		{
			bi::bprint (qstr::adworld_no_ladder_nl);
			return;
		}
		// float bits = p.vrbits0, oldflags = ladder.spawnflags, oldgrav = p.gravity;
		bits = E (p)->vrbits0;
		oldflags = E (ladder)->spawnflags;
		oldgrav = E (p)->gravity;
		// float ladders = cvar_hget(cvarh_vr_climb_ladders); (vr_climb retired, tutpanels: cfg 1, once climbing off, is
		// ladders off too)
		ladders = qbi::cvar_hget (G->cvarh_vr_climb_ladders);
		// p.vrbits0 |= QVR_VRBITS0_HANDSTRACKED;
		p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | (int)qk::QVR_VRBITS0_HANDSTRACKED));
		// ladder.ad_bmodel_act = p;
		Ent (ladder).set (&qfields::ad_bmodel_act, p);
		// for(float cfg = 0; cfg < 3; ++cfg)
		cfg = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(cfg < 3.0f))
				break;
			// cvar_set("vr_climb_ladders", cfg ? "0" : "1");
			if (cfg != 0.0f)
			{
				ternary_77541 = qstr::n0.id ();
			}
			else
			{
				ternary_77541 = qstr::n1.id ();
			}
			bi::cvar_set (qstr::vr_climb_ladders, Str (ternary_77541));
			// for(float mode = 0; mode < 2; ++mode)
			mode_77542 = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(mode_77542 < 2.0f))
					break;
				// p.velocity = '21 0 -17'; p.button2 = 1; p.ad_onladder = ad_LADDER_NONE; p.gravity = oldgrav;
				p.set (&qfields::velocity, glm::vec3 (21.0f, 0.0f, -17.0f));
				p.set (&qfields::button2, 1.0f);
				p.set (&qfields::ad_onladder, 0.0f);
				p.set (&qfields::gravity, oldgrav);
				// p.vr_ad_laddergravity = 0;
				p.set (&qfields::vr_ad_laddergravity, 0.0f);
				// ladder.spawnflags = mode ? ad_TRIG_LADDERVELOCITY : 0;
				if (mode_77542 != 0.0f)
				{
					ternary_77543 = qk::ad_TRIG_LADDERVELOCITY;
				}
				else
				{
					ternary_77543 = 0.0f;
				}
				Ent (ladder).set (&qfields::spawnflags, ternary_77543);
				// self = ladder; ad_trigger_ladder_fire();
				G->self = Ent (ladder);
				qc::ad_trigger_ladder_fire (game::self ());
				// self = p; AD_PlayerPreThink();
				G->self = p;
				qc::AD_PlayerPreThink (game::self ());
				// p.ad_onladder, p.gravity));
				bi::bprint (bi::sprintf (qstr::adworld_ladder_cfg_g_mode_g,
				                         cfg,
				                         mode_77542,
				                         E (p)->velocity,
				                         E (p)->ad_onladder,
				                         E (p)->gravity));
				// if(p.vr_ad_laddergravity) p.gravity = p.vr_ad_laddergravity;
				if (E (p)->vr_ad_laddergravity != 0.0f)
				{
					p.set (&qfields::gravity, E (p)->vr_ad_laddergravity);
				}
				// p.vr_ad_laddergravity = 0; p.ad_onladder = ad_LADDER_NONE;
				p.set (&qfields::vr_ad_laddergravity, 0.0f);
				p.set (&qfields::ad_onladder, 0.0f);
				// }
				mode_77542 = mode_77542 + 1.0f;
			}
			// }
			cfg = cfg + 1.0f;
		}
		// cvar_set("vr_climb_ladders", ftos(ladders));
		bi::cvar_set (qstr::vr_climb_ladders, Str (QI (bi::ftos (ladders).bits ())));
		// p.vrbits0 = bits; p.button2 = 0; ladder.spawnflags = oldflags; p.gravity = oldgrav; p.velocity = '0 0 0';
		p.set (&qfields::vrbits0, bits);
		p.set (&qfields::button2, 0.0f);
		Ent (ladder).set (&qfields::spawnflags, oldflags);
		p.set (&qfields::gravity, oldgrav);
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// else if(request == 64)
	}
	else if (request == 64.0f)
	{
		// makevectors('0 180 0');
		bi::makevectors (glm::vec3 (0.0f, 180.0f, 0.0f));
		// traceline(p.origin, p.origin + v_forward * 512, TRUE, p);
		bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * 512.0f), 1.0f, p);
		// vector wall = trace_endpos, n = trace_plane_normal;
		wall = G->trace_endpos;
		n = G->trace_plane_normal;
		// entity flat = spawn();
		flat = bi::spawn ().ofs ();
		// flat.classname = "vr_test_flatladder";
		Ent (flat).set (&qfields::classname, qstr::vr_test_flatladder);
		// flat.solid = SOLID_TRIGGER;
		Ent (flat).set (&qfields::solid, qk::SOLID_TRIGGER);
		// flat.vr_climb_ladder = 1;
		Ent (flat).set (&qfields::vr_climb_ladder, 1.0f);
		// setorigin(flat, '0 0 0');
		bi::setorigin (Ent (flat), glm::vec3 (0.0f, 0.0f, 0.0f));
		// vector lo = wall - '16 16 0', hi = wall + '16 16 128';
		lo = wall - glm::vec3 (16.0f, 16.0f, 0.0f);
		hi = wall + glm::vec3 (16.0f, 16.0f, 128.0f);
		// if(n_x > 0) { lo_x = wall_x; hi_x = wall_x + 24; } else { lo_x = wall_x - 24; hi_x = wall_x; }
		if (n.x > 0.0f)
		{
			lo.x = wall.x;
			hi.x = wall.x + 24.0f;
		}
		else
		{
			lo.x = wall.x - 24.0f;
			hi.x = wall.x;
			// lo_z = p.origin_z + p.mins_z;
		}
		lo.z = E (p)->origin.z + E (p)->mins.z;
		// setsize(flat, lo, hi);
		bi::setsize (Ent (flat), lo, hi);
		// n_z, trace_fraction));
		bi::bprint (
		    bi::sprintf (qstr::adworld_flat_ladder_wall_g_g, wall.x, wall.y, wall.z, n.x, n.y, n.z, G->trace_fraction));
	}
	// self = os; other = oo;
	G->self = Ent (os);
	G->other = Ent (oo);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
