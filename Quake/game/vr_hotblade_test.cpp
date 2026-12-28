// vr_hotblade_test.cpp -- the game code of QuakeC's vr_hotblade_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_hotblade_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int mh_cp = 6534;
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
constexpr int VR_HotBlade_TestTip = 4006;
constexpr int VR_HotBlade_TestPut = 4007;
constexpr int VR_HotBlade_TestFlame = 4008;
constexpr int VR_HotBlade_TestFind = 4009;
constexpr int VR_HotBlade_TestFrame = 4010;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dropped {57357}; // "dropped"
constexpr game::StrImm hotblade_lying_g_blades_nl {58681}; // "hotblade: lying: %g blades\n"
constexpr game::StrImm hotblade_lying_s_sent_2f_speed {58680}; // "hotblade: lying: %s; sent %.2f speed %.0f\n"
constexpr game::StrImm hotblade_report_holsters_glow_g_g {58670}; // "hotblade: report: holsters' glow %g %g %g %g %g %g\n"
constexpr game::StrImm hotblade_report_main_s_off_s {58669}; // "hotblade: report: main %s; off %s; hud %g %g\n"
constexpr game::StrImm hotblade_test {58676}; // "hotblade test"
constexpr game::StrImm hotblade_test_aimed_at_s_from {58684}; // "hotblade: test: aimed at %s from %v (%.0f away), on the w..."
constexpr game::StrImm hotblade_test_blade_put_in_s {58665}; // "hotblade: test: blade put in %s at %v (moved %.0f)\n"
constexpr game::StrImm hotblade_test_g_hand_g_s {58668}; // "hotblade: test %g: hand %g %s\n"
constexpr game::StrImm hotblade_test_no_blade_in_the {58664}; // "hotblade: test: no blade in the main hand\n"
constexpr game::StrImm hotblade_test_no_flame_g_fire {58673}; // "hotblade: test: no flame (%g fire spots)\n"
constexpr game::StrImm hotblade_test_no_lit_torch_in {58679}; // "hotblade: test: no lit torch in the off hand\n"
constexpr game::StrImm hotblade_test_none_near_nl {58675}; // "hotblade: test: none near\n"
constexpr game::StrImm hotblade_test_nothing_in_the_main {58682}; // "hotblade: test: nothing in the main hand\n"
constexpr game::StrImm hotblade_test_strike_s_health_g {58671}; // "hotblade: test: strike %s (health %g, corpse %g) for %g\n"
constexpr game::StrImm hotblade_test_the_off_hand_s {58678}; // "hotblade: test: the off hand's torch's flame brought to t..."
constexpr game::StrImm hotblade_test_weapon_g_s_at {58685}; // "hotblade: test: weapon %g %s at %.0f u/s (%s)\n"
constexpr game::StrImm lava {55304}; // "lava"
constexpr game::StrImm light_torch_small_walltorch {55270}; // "light_torch_small_walltorch"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm the_nearest_map_flame {58672}; // "the nearest map flame"
constexpr game::StrImm thrown {55241}; // "thrown"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_hotblade_test {52459}; // "vr_hotblade_test"
constexpr game::StrImm vr_mock_hand_to_off_by {58677}; // "vr_mock_hand_to off by %g %g %g\n"
constexpr game::StrImm water {58674}; // "water"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_hotblade_test.qc:7
glm::vec3 VR_HotBlade_TestTip (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_TestTip);
	float t0;
	int b;
	glm::vec3 v0;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	// if(b.mh_n <= 0 || self.weapon == WID_FIST)
	if (E (b)->mh_n <= 0.0f || self->weapon == 0.0f)
	{
		// return '0 0 0';
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// return b.mh_cp[b.mh_n - 1];
	t0 = (E (b)->mh_n - 1.0f) * 3.0f;
	v0.x = F (g::mh_cp + game::arrayIndex (t0, 27));
	v0.y = F (g::mh_cp + game::arrayIndex (t0 + 1.0f, 27));
	v0.z = F (g::mh_cp + game::arrayIndex (t0 + 2.0f, 27));
	return QCPP_LOADV3 (b, QI (v0.x));
}

// vr_hotblade_test.qc:19
void VR_HotBlade_TestPut (Ent self, glm::vec3 xTo, game::Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_TestPut);
	glm::vec3 tip, d;
	// vector tip = VR_HotBlade_TestTip();
	tip = qc::VR_HotBlade_TestTip (self);
	// if(tip == '0 0 0')
	if (qveq (tip, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dprint("hotblade: test: no blade in the main hand\n");
		bi::dprint (qstr::hotblade_test_no_blade_in_the);
		// return;
		return;
	}
	// vector d = xTo - tip;
	d = xTo - tip;
	// setorigin(self, self.origin + d);
	bi::setorigin (self, self->origin + d);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// dprint(sprintf("hotblade: test: blade put in %s at %v (moved %.0f)\n", xWhat, xTo, vlen(d)));
	F (OFS_RETURN) = qbi::vlen (d);
	bi::dprint (bi::sprintf (qstr::hotblade_test_blade_put_in_s, xWhat, xTo, F (OFS_RETURN)));
	// };
}

// vr_hotblade_test.qc:34
glm::vec3 VR_HotBlade_TestFlame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_TestFlame);
	float t1 = F (83977); // (read before written on a path: the VM's slot)
	float bestD, i, kind, t0;
	int e;
	glm::vec3 tip, best, o, ternary;
	// vector tip = VR_HotBlade_TestTip();
	tip = qc::VR_HotBlade_TestTip (self);
	// vector best = '0 0 0';
	best = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float bestD = 100000;
	bestD = 100000.0f;
	// for(i = 0; i < vr_fire_spots; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_fire_spots))
			break;
		// float kind = vr_fire_spot_large[i]; // (one array read a statement: the getters clobber each other)
		kind = game::at (G->vr_fire_spot_large, i);
		// vector o = vr_fire_spot[i];
		o = game::at (G->vr_fire_spot, (i * 3.0f) / 3.0f);
		// if(kind == 3)
		if (kind == 3.0f)
		{
			// continue; // (a candle: nails only)
			// o = o + (kind == 1 ? '0 0 18' : '0 0 8');
		}
		else
		{
			if (kind == 1.0f)
			{
				ternary = glm::vec3 (0.0f, 0.0f, 18.0f);
			}
			else
			{
				ternary = glm::vec3 (0.0f, 0.0f, 8.0f);
			}
			o = o + ternary;
			// if(vlen(o - tip) < bestD)
			t0 = qbi::vlen (o - tip) < bestD;
			if (QI (t0))
			{
				// bestD = vlen(o - tip);
				bestD = qbi::vlen (o - tip);
				// best = o;
				best = o;
			}
			// }
		}
		i = i + 1.0f;
	}
	// for(e = find(world, classname, "light_torch_small_walltorch"); e; e = find(e, classname, "light_torch_small_walltorch"))
	e = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.wt_state == 0 && vlen(e.origin + '0 0 10' - tip) < bestD)
		t0 = E (e)->wt_state == 0.0f;
		if (QI (t0))
		{
			t1 = qbi::vlen ((E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f)) - tip) < bestD;
		}
		if (t0 && t1)
		{
			// bestD = vlen(e.origin + '0 0 10' - tip);
			bestD = qbi::vlen ((E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f)) - tip);
			// best = e.origin + '0 0 10';
			best = E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::light_torch_small_walltorch).ofs ();
	}
	// return best;
	return best;
}

// vr_hotblade_test.qc:68
glm::vec3 VR_HotBlade_TestFind (Ent self, float xContents)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_TestFind);
	float t1 = F (83977); // (read before written on a path: the VM's slot)
	float bestD, x, y, z;
	glm::vec3 best, p, v1;
	bool t0;
	// vector best = '0 0 0';
	best = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float bestD = 100000;
	bestD = 100000.0f;
	// for(z = 64; z >= -256; z = z - 16)
	z = 64.0f;
	for (;;)
	{
		frame.loop ();
		if (!(z >= -256.0f))
			break;
		// for(y = -384; y <= 384; y = y + 16)
		y = -384.0f;
		for (;;)
		{
			frame.loop ();
			if (!(y <= 384.0f))
				break;
			// for(x = -384; x <= 384; x = x + 16)
			x = -384.0f;
			for (;;)
			{
				frame.loop ();
				if (!(x <= 384.0f))
					break;
				// vector p = self.origin + [x, y, z];
				v1.x = x;
				v1.y = y;
				v1.z = z;
				p = self->origin + v1;
				// if(pointcontents(p) == xContents && pointcontents(p + '0 0 8') == xContents && vlen(p - self.origin) < bestD)
				t0 = bi::pointcontents (p) == xContents;
				if (t0)
				{
					t1 = bi::pointcontents (p + glm::vec3 (0.0f, 0.0f, 8.0f)) == xContents;
				}
				t0 = t0 && t1;
				if (t0)
				{
					t1 = qbi::vlen (p - self->origin) < bestD;
				}
				if (t0 && t1)
				{
					// bestD = vlen(p - self.origin);
					bestD = qbi::vlen (p - self->origin);
					// best = p;
					best = p;
				}
				// }
				x = x + 16.0f;
			}
			// }
			y = y + 16.0f;
		}
		// }
		z = z - 16.0f;
	}
	// return best;
	return best;
}

// vr_hotblade_test.qc:93
void VR_HotBlade_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HotBlade_TestFrame);
	float t5 = F (77561); // (read before written on a path: the VM's slot)
	float ask, h, nearD, dmg, ternary, bestD, n, wid, m2u, aimD, ternary_77545, t0, t8, t9, t10, t11, t12;
	int oldSelf, r, m, near_, ternary_77517, t, best, c, w, mon, aim, thrown, ternary_77546;
	glm::vec3 mid, f, l, tip, d, from, vel, mid_77541, v3, v6;
	// float ask = cvar_hget(cvarh_vr_hotblade_test);
	ask = qbi::cvar_hget (G->cvarh_vr_hotblade_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_hotblade_test", "0");
	bi::cvar_set (qstr::vr_hotblade_test, qstr::n0);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = VR_Player();
	G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	// if(self == world)
	if (G->self == G->world)
	{
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// return;
		return;
	}
	// if(ask == 1 || ask == 2 || ask == 4 || ask == 5)
	t0 = (ask == 1.0f) || (ask == 2.0f);
	t0 = t0 || (ask == 4.0f);
	if (t0 || (ask == 5.0f))
	{
		// for(h = 0; h < 2; ++h)
		h = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(h < 2.0f))
				goto s271757;
			// r = VRGetEntWeaponInst(self, h);
			r = qc::VRGetEntWeaponInst (G->self, h).ofs ();
			// if(r == world || !VR_HotBlade_Heatable(VRGetEntWeapon(self, h)))
			t0 = r == G->world.ofs ();
			if (!QI (t0))
			{
				t5 = !qc::VR_HotBlade_Heatable (
				    (E (G->self)->weapon * (h != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (h == qk::cVR_OffHand)));
			}
			if (t0 || t5)
			{
				// continue;
				// if(ask == 1)
			}
			else
			{
				switch (qcpp_case (ask))
				{
					case 1:
						// VR_HotBlade_Heat(r);
						qc::VR_HotBlade_Heat (Ent (r));
						// else if(ask == 2)
						break;
					case 2:
						// VR_HotBlade_Cool(r);
						qc::VR_HotBlade_Cool (Ent (r));
						// else if(ask == 4)
						break;
					case 4:
						// r.wi_hot_end = time + max(0.2, cvar_hget(cvarh_vr_hotblade_fade)) * 0.5;
						t0 = qbi::max_ (0.200000003f, qbi::cvar_hget (G->cvarh_vr_hotblade_fade)) * 0.5f;
						Ent (r).set (&qfields::wi_hot_end, G->time + t0);
						// else
						// r.wi_hot_end = 0;
						break;
					default:
						Ent (r).set (&qfields::wi_hot_end, 0.0f);
						// r.wi_heat = 0.5;
						Ent (r).set (&qfields::wi_heat, 0.5f);
						// r.wi_heat_at = time + 600; // (held there: the test's screenshot)
						Ent (r).set (&qfields::wi_heat_at, G->time + 600.0f);
						// dprint(sprintf("hotblade: test %g: hand %g %s\n", ask, h, VR_HotBlade_Desc(r, VRGetEntWeapon(self, h))));
						break;
				}
				t5 = h != qk::cVR_OffHand;
				I (OFS_RETURN) = qc::VR_HotBlade_Desc (Ent (r),
				                                       (E (G->self)->weapon * t5) +
				                                           (E (G->self)->weapon2 * (h == qk::cVR_OffHand)))
				                     .id ();
				bi::dprint (bi::sprintf (qstr::hotblade_test_g_hand_g_s, ask, h, F (OFS_RETURN)));
				// }
			}
			h = h + 1.0f;
		}
	}
	// else if(ask == 3)
	if (ask == 3.0f)
	{
		// dprint(sprintf("hotblade: report: main %s; off %s; hud %g %g\n", VR_HotBlade_Desc(self.weaponinst, self.weapon),
		I (OFS_RETURN) = qc::VR_HotBlade_Desc (Ent (QI (E (G->self)->weaponinst.bits ())), E (G->self)->weapon).id ();
		// VR_HotBlade_Desc(self.weaponinst2, self.weapon2), self.vr_hot_hud, self.vr_hot_hud2));
		t8 = F (OFS_RETURN);
		I (OFS_RETURN) = qc::VR_HotBlade_Desc (Ent (QI (E (G->self)->weaponinst2.bits ())), E (G->self)->weapon2).id ();
		bi::dprint (
		    bi::sprintf (qstr::hotblade_report_main_s_off_s, t8, F (OFS_RETURN), E (G->self)->vr_hot_hud, E (G->self)->vr_hot_hud2));
		// dprint(sprintf("hotblade: report: holsters' glow %g %g %g %g %g %g\n", VR_HotBlade_Glow(self.holsterweaponinst0),
		F (OFS_RETURN) = qc::VR_HotBlade_Glow (Ent (QI (E (G->self)->holsterweaponinst0.bits ())));
		// VR_HotBlade_Glow(self.holsterweaponinst1), VR_HotBlade_Glow(self.holsterweaponinst2),
		t8 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_HotBlade_Glow (Ent (QI (E (G->self)->holsterweaponinst1.bits ())));
		t9 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_HotBlade_Glow (Ent (QI (E (G->self)->holsterweaponinst2.bits ())));
		// VR_HotBlade_Glow(self.holsterweaponinst3), VR_HotBlade_Glow(self.holsterweaponinst4),
		t10 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_HotBlade_Glow (Ent (QI (E (G->self)->holsterweaponinst3.bits ())));
		t11 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_HotBlade_Glow (Ent (QI (E (G->self)->holsterweaponinst4.bits ())));
		// VR_HotBlade_Glow(self.holsterweaponinst5)));
		t12 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_HotBlade_Glow (Ent (QI (E (G->self)->holsterweaponinst5.bits ())));
		bi::dprint (bi::sprintf (qstr::hotblade_report_holsters_glow_g_g, t8, t9, t10, t11, t12, F (OFS_RETURN)));
		// else if(ask == 6)
	}
	else if (ask == 6.0f)
	{
		// entity m = findradius(self.origin, 400);
		RadiusList inRange (E (G->self)->origin, 400.0f);
		m = inRange.next ();
		// entity near = world;
		near_ = G->world.ofs ();
		// float nearD = 100000;
		nearD = 100000.0f;
		// for(; m; m = m.chain)
		for (;;)
		{
			frame.loop ();
			if (!m)
				break;
			// if((m.flags & FL_MONSTER) && m.takedamage && vlen(m.origin - self.origin) < nearD)
			t8 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
			t9 = E (m)->takedamage;
			t8 = t8 && t9;
			if (QI (t8))
			{
				t9 = qbi::vlen (E (m)->origin - E (G->self)->origin) < nearD;
			}
			if (t8 && t9)
			{
				// nearD = vlen(m.origin - self.origin);
				nearD = qbi::vlen (E (m)->origin - E (G->self)->origin);
				// near = m;
				near_ = m;
			}
			// }
			m = inRange.next ();
		}
		// if(near != world)
		if (near_ != G->world.ofs ())
		{
			// float dmg = (20 + VR_HotBlade_Extra(self, cVR_MainHand));
			dmg = 20.0f + qc::VR_HotBlade_Extra (G->self, qk::cVR_MainHand);
			// vector mid = (near.absmin + near.absmax) * 0.5;
			mid = (E (near_)->absmin + E (near_)->absmax) * 0.5f;
			// near.vr_corpse, dmg));
			bi::dprint (bi::sprintf (qstr::hotblade_test_strike_s_health_g,
			                         E (near_)->classname.bits (),
			                         E (near_)->health,
			                         E (near_)->vr_corpse,
			                         dmg));
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, mid, normalize(mid - self.origin));
			QSETV (OFS_RETURN, qbi::normalize (mid - E (G->self)->origin));
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, mid, QV (OFS_RETURN));
			// T_Damage_VRMelee(near, self, self, dmg);
			qc::T_Damage_VRMelee (Ent (near_), G->self, G->self, dmg);
			// VR_Hit_End();
			qc::VR_Hit_End ();
		}
		// else if(ask == 7)
	}
	else if (ask == 7.0f)
	{
		// vector f = VR_HotBlade_TestFlame();
		f = qc::VR_HotBlade_TestFlame (game::self ());
		// if(f != '0 0 0')
		if (qvne (f, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// VR_HotBlade_TestPut(f, "the nearest map flame");
			qc::VR_HotBlade_TestPut (game::self (), f, qstr::the_nearest_map_flame);
			// else
			// dprint(sprintf("hotblade: test: no flame (%g fire spots)\n", vr_fire_spots));
		}
		else
		{
			bi::dprint (bi::sprintf (qstr::hotblade_test_no_flame_g_fire, G->vr_fire_spots));
			// else if(ask == 8 || ask == 11)
		}
	}
	else
	{
		t9 = ask == 11.0f;
		if ((ask == 8.0f) || t9)
		{
			// vector l = VR_HotBlade_TestFind(ask == 8 ? CONTENT_LAVA : CONTENT_SLIME);
			if (ask == 8.0f)
			{
				ternary = qk::CONTENT_LAVA;
			}
			else
			{
				ternary = qk::CONTENT_SLIME;
			}
			l = qc::VR_HotBlade_TestFind (game::self (), ternary);
			// if(l == '0 0 0' && ask == 11)
			if (qveq (l, glm::vec3 (0.0f, 0.0f, 0.0f)) && (ask == 11.0f))
			{
				// l = VR_HotBlade_TestFind(CONTENT_WATER);
				l = qc::VR_HotBlade_TestFind (game::self (), qk::CONTENT_WATER);
			}
			// if(l != '0 0 0')
			if (qvne (l, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// VR_HotBlade_TestPut(l, ask == 8 ? "lava" : "water");
				if (ask == 8.0f)
				{
					ternary_77517 = qstr::lava.id ();
				}
				else
				{
					ternary_77517 = qstr::water.id ();
				}
				qc::VR_HotBlade_TestPut (game::self (), l, game::Str (ternary_77517));
				// else
				// dprint("hotblade: test: none near\n");
			}
			else
			{
				bi::dprint (qstr::hotblade_test_none_near_nl);
				// else if(ask == 9)
			}
		}
		else if (ask == 9.0f)
		{
			// entity t = findradius(self.origin, 1000);
			RadiusList inRange (E (G->self)->origin, 1000.0f);
			t = inRange.next ();
			// entity best = world;
			best = G->world.ofs ();
			// float bestD = 100000;
			bestD = 100000.0f;
			// for(; t; t = t.chain)
			for (;;)
			{
				frame.loop ();
				if (!t)
					break;
				// if(t.classname == "light_torch_small_walltorch" && t.wt_state == 0 && vlen(t.origin - self.origin) < bestD)
				t8 = QCPP_SEQ (E (t)->classname, qstr::light_torch_small_walltorch);
				if (QI (t8))
				{
					t9 = E (t)->wt_state == 0.0f;
				}
				t8 = t8 && t9;
				if (QI (t8))
				{
					t9 = qbi::vlen (E (t)->origin - E (G->self)->origin) < bestD;
				}
				if (t8 && t9)
				{
					// bestD = vlen(t.origin - self.origin);
					bestD = qbi::vlen (E (t)->origin - E (G->self)->origin);
					// best = t;
					best = t;
				}
				// }
				t = inRange.next ();
			}
			// if(best == world)
			if (best == G->world.ofs ())
			{
				// for(t = find(world, classname, "light_torch_small_walltorch"); t; t = find(t, classname, "light_torch_small_walltorch"))
				t = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!t)
						break;
					// if(t.wt_state == 0 && vlen(t.origin - self.origin) < bestD)
					t8 = E (t)->wt_state == 0.0f;
					if (QI (t8))
					{
						t9 = qbi::vlen (E (t)->origin - E (G->self)->origin) < bestD;
					}
					if (t8 && t9)
					{
						// bestD = vlen(t.origin - self.origin);
						bestD = qbi::vlen (E (t)->origin - E (G->self)->origin);
						// best = t;
						best = t;
					}
					// }
					t = bi::find (Ent (t), fld::classname, qstr::light_torch_small_walltorch).ofs ();
				}
			}
			// if(best != world)
			if (best != G->world.ofs ())
			{
				// VR_WallTorch_Grip(best, self, cVR_OffHand, "hotblade test");
				qc::VR_WallTorch_Grip (Ent (best), G->self, qk::cVR_OffHand, qstr::hotblade_test);
			}
			// else if(ask == 10)
		}
		else if (ask == 10.0f)
		{
			// entity c = VR_Carry_Held(self, cVR_OffHand);
			c = qc::VR_Carry_Held (G->self, qk::cVR_OffHand).ofs ();
			// vector tip = VR_HotBlade_TestTip();
			tip = qc::VR_HotBlade_TestTip (game::self ());
			// if(c != world && VR_WallTorch_IsTorch(c) && c.wt_state == 1 && c.wt_fire > 0 && tip != '0 0 0')
			t8 = c != G->world.ofs ();
			if (QI (t8))
			{
				F (OFS_RETURN) = qc::VR_WallTorch_IsTorch (Ent (c));
			}
			t8 = t8 && F (OFS_RETURN);
			if (QI (t8))
			{
				t9 = E (c)->wt_state == 1.0f;
			}
			t8 = t8 && t9;
			if (QI (t8))
			{
				t9 = E (c)->wt_fire > 0.0f;
			}
			t8 = t8 && t9;
			if (t8 && qvne (tip, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// vector d = tip - (VR_WallTorch_Head(c) + '0 0 1' * (6 * c.wt_fire));
				QSETV (OFS_RETURN, qc::VR_WallTorch_Head (Ent (c)));
				d = tip - (QV (OFS_RETURN) + (glm::vec3 (0.0f, 0.0f, 1.0f) * (6.0f * E (c)->wt_fire)));
				// localcmd(sprintf("vr_mock_hand_to off by %g %g %g\n", d_x, d_y, d_z));
				bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_by, d.x, d.y, d.z));
				// vlen(d), d_x, d_y, d_z));
				F (OFS_RETURN) = qbi::vlen (d);
				bi::dprint (bi::sprintf (qstr::hotblade_test_the_off_hand_s, F (OFS_RETURN), d.x, d.y, d.z));
				// else
				// dprint("hotblade: test: no lit torch in the off hand\n");
			}
			else
			{
				bi::dprint (qstr::hotblade_test_no_lit_torch_in);
				// else if(ask == 12)
			}
		}
		else if (ask == 12.0f)
		{
			// float n = 0;
			n = 0.0f;
			// for(w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
			w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!w)
					break;
				// if(VR_HotBlade_Heatable(w.weapon))
				t8 = qc::VR_HotBlade_Heatable (E (w)->weapon) != 0.0f;
				if (QI (t8))
				{
					// n = n + 1;
					n = n + 1.0f;
					// dprint(sprintf("hotblade: lying: %s; sent %.2f speed %.0f\n", VR_HotBlade_Desc(w.weaponinst, w.weapon),
					I (OFS_RETURN) = qc::VR_HotBlade_Desc (E (w)->weaponinst, E (w)->weapon).id ();
					// w.vr_hot_glow, vlen(w.velocity)));
					t8 = F (OFS_RETURN);
					F (OFS_RETURN) = qbi::vlen (E (w)->velocity);
					bi::dprint (bi::sprintf (qstr::hotblade_lying_s_sent_2f_speed, t8, E (w)->vr_hot_glow, F (OFS_RETURN)));
				}
				// }
				w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
			}
			// dprint(sprintf("hotblade: lying: %g blades\n", n));
			bi::dprint (bi::sprintf (qstr::hotblade_lying_g_blades_nl, n));
			// else if(ask == 13 || ask == 14)
		}
		else if ((ask == 13.0f) || (ask == 14.0f))
		{
			// float wid = self.weapon;
			wid = E (G->self)->weapon;
			// if(wid == WID_FIST)
			if (wid == 0.0f)
			{
				// dprint("hotblade: test: nothing in the main hand\n");
				bi::dprint (qstr::hotblade_test_nothing_in_the_main);
				// else
				// vector from = VRGetHandPos(cVR_MainHand);
			}
			else
			{
				from = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
				// vector vel = '0 0 0';
				vel = glm::vec3 (0.0f, 0.0f, 0.0f);
				// float m2u = VRMetersToUnits();
				m2u = qc::VRMetersToUnits ();
				// if(ask == 13)
				if (ask == 13.0f)
				{
					// entity mon = findradius(self.origin, 600);
					RadiusList inRange (E (G->self)->origin, 600.0f);
					mon = inRange.next ();
					// entity aim = world;
					aim = G->world.ofs ();
					// float aimD = 100000;
					aimD = 100000.0f;
					// for(; mon; mon = mon.chain)
					for (;;)
					{
						frame.loop ();
						if (!mon)
							break;
						// if((mon.flags & FL_MONSTER) && mon.takedamage && vlen(mon.origin - self.origin) < aimD)
						t8 = (float)((int)E (mon)->flags & (int)qk::FL_MONSTER);
						t9 = E (mon)->takedamage;
						t8 = t8 && t9;
						if (QI (t8))
						{
							t9 = qbi::vlen (E (mon)->origin - E (G->self)->origin) < aimD;
						}
						if (t8 && t9)
						{
							// aimD = vlen(mon.origin - self.origin);
							aimD = qbi::vlen (E (mon)->origin - E (G->self)->origin);
							// aim = mon;
							aim = mon;
						}
						// }
						mon = inRange.next ();
					}
					// if(aim != world)
					if (aim != G->world.ofs ())
					{
						// vector mid = (aim.absmin + aim.absmax) * 0.5;
						mid_77541 = (E (aim)->absmin + E (aim)->absmax) * 0.5f;
						// vel = normalize(mid - from) * (1.5 * 700 * m2u / 120);
						QSETV (OFS_RETURN, qbi::normalize (mid_77541 - from));
						vel = QV (OFS_RETURN) * ((1050.0f * m2u) / 120.0f);
						// from = mid - normalize(vel) * (24 + vlen(aim.size) * 0.25);
						QSETV (OFS_RETURN, qbi::normalize (vel));
						v3 = QV (OFS_RETURN);
						t8 = qbi::vlen (E (aim)->size) * 0.25f;
						from = mid_77541 - (v3 * (24.0f + t8));
						// traceline(from, mid, FALSE, self);
						bi::traceline (from, mid_77541, 0.0f, G->self);
						// from, vlen(mid - from), trace_ent.classname, trace_fraction));
						F (OFS_RETURN) = qbi::vlen (mid_77541 - from);
						bi::dprint (bi::sprintf (qstr::hotblade_test_aimed_at_s_from,
						                         E (aim)->classname.bits (),
						                         from,
						                         F (OFS_RETURN),
						                         E (G->trace_ent)->classname.bits (),
						                         G->trace_fraction));
					}
					// entity thrown = CreateThrownWeapon(self, wid, self.weaponflags, self.weaponinst, from, VRGetHandRot(cVR_MainHand),
				}
				v6 = (E (G->self)->handrot * 1.0f) + (E (G->self)->offhandrot * 0.0f);
				// vel, '0 0 0', FALSE, ask == 13, WeaponIdToThrowDamage(wid));
				t8 = ask == 13.0f;
				F (OFS_RETURN) = qc::WeaponIdToThrowDamage (wid);
				F (54559) = 0.0f;
				F (54562) = t8;
				F (54605) = F (OFS_RETURN);
				thrown = QCALLI (qc::CreateThrownWeapon,
				                 G->self,
				                 wid,
				                 E (G->self)->weaponflags,
				                 E (G->self)->weaponinst.bits (),
				                 from,
				                 v6,
				                 vel,
				                 glm::vec3 (0.0f, 0.0f, 0.0f));
				// if(thrown != world)
				if (thrown != G->world.ofs ())
				{
					// thrown.vr_wpn_from = self;
					Ent (thrown).set (&qfields::vr_wpn_from, G->self);
					// thrown.throwdmgspeed = 700 * m2u / 120;
					Ent (thrown).set (&qfields::throwdmgspeed, (700.0f * m2u) / 120.0f);
					// thrown.gravity = ask == 13 ? 0.01 : 1;
					if (ask == 13.0f)
					{
						ternary_77545 = 0.00999999978f;
					}
					else
					{
						ternary_77545 = 1.0f;
					}
					Ent (thrown).set (&qfields::gravity, ternary_77545);
					// thrown.vr_rigid = 1; // (as a real throw: DropWeaponInHandScaled)
					Ent (thrown).set (&qfields::vr_rigid, 1.0f);
					// dprint(sprintf("hotblade: test: weapon %g %s at %.0f u/s (%s)\n", wid, ask == 13 ? "thrown" : "dropped",
					if (ask == 13.0f)
					{
						ternary_77546 = qstr::thrown.id ();
					}
					else
					{
						ternary_77546 = qstr::dropped.id ();
						// vlen(vel), VR_HotBlade_Desc(thrown.weaponinst, wid)));
					}
					t8 = qbi::vlen (vel);
					I (OFS_RETURN) = qc::VR_HotBlade_Desc (E (thrown)->weaponinst, wid).id ();
					bi::dprint (bi::sprintf (qstr::hotblade_test_weapon_g_s_at, wid, ternary_77546, t8, F (OFS_RETURN)));
				}
				// VRSetHandEmpty(self, cVR_MainHand);
				qc::VRSetHandEmpty (G->self, qk::cVR_MainHand);
				// W_SetCurrentAmmoFor(cVR_MainHand);
				qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
				// self = oldSelf;
			}
		}
	}
s271757:
	G->self = Ent (oldSelf);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HotBlade_TestTip ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_HotBlade_TestTip (game::self ());
	QSETV (OFS_RETURN, r);
}
void VR_HotBlade_TestPut ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_TestPut (game::self (), QV (OFS_PARM0), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_HotBlade_TestFlame ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_HotBlade_TestFlame (game::self ());
	QSETV (OFS_RETURN, r);
}
void VR_HotBlade_TestFind ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_HotBlade_TestFind (game::self (), F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_HotBlade_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_HotBlade_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
