// vr_burning_test.cpp -- the game code of QuakeC's vr_burning_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/rogue.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_burning_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Burn_TestPieces = 3948;
constexpr int VR_Burn_TestCrate = 3949;
constexpr int VR_Burn_TestFlamesOff = 3950;
constexpr int VR_Burn_TestFrame = 3951;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_ragdoll {58576}; // ", a ragdoll"
constexpr game::StrImm an_explosive_box_metal {58584}; // "an explosive box (metal)"
constexpr game::StrImm body_shapes {58556}; // "body shapes"
constexpr game::StrImm burning_flames_off_the_surface_s {58558}; // "burning: flames off the surface (%s, %g):%s; most %.1f\n"
constexpr game::StrImm burning_lava_nail_test_requires_the {58564}; // "burning: lava nail test requires the lava spike model (Ro..."
constexpr game::StrImm burning_s_at_v_health_g {58582}; // "burning: %s at %v, health %g, corpse %g, skin %g, charred..."
constexpr game::StrImm burning_test_10_g_pieces_g {58551}; // "burning: test 10: %g pieces, %g charred, %g burning, %g w..."
constexpr game::StrImm burning_test_11_a_lava_nail {58578}; // "burning: test 11: a lava nail at the piece at %v (charred..."
constexpr game::StrImm burning_test_11_no_piece_near {58577}; // "burning: test 11: no piece near\n"
constexpr game::StrImm burning_test_12_a_nail_at {58573}; // "burning: test 12: a nail at the map's flame (kind %g) at ..."
constexpr game::StrImm burning_test_12_no_map_flame {58572}; // "burning: test 12: no map flame\n"
constexpr game::StrImm burning_test_13_you_set_on {58559}; // "burning: test 13: you set on fire at %v\n"
constexpr game::StrImm burning_test_14_your_flames_g {58563}; // "burning: test 14: your flames %g\n"
constexpr game::StrImm burning_test_15_monster_s_flame {58574}; // "burning: test 15: monster '%s', flame kind %g (none: -1; ..."
constexpr game::StrImm burning_test_15_s_health_g {58575}; // "burning: test 15: %s (health %g%s) set against the map's ..."
constexpr game::StrImm burning_test_16_a_monster_s {58561}; // "burning: test 16: a monster's lava nail at you: %s (burni..."
constexpr game::StrImm burning_test_17_s_knocked_nl {58553}; // "burning: test 17: %s knocked\n"
constexpr game::StrImm burning_test_5_lava_nails_loaded {58566}; // "burning: test 5: lava nails loaded in the main hand\n"
constexpr game::StrImm burning_test_5_no_nailgun_in {58565}; // "burning: test 5: no nailgun in the main hand\n"
constexpr game::StrImm burning_test_6_a_nail_at {58571}; // "burning: test 6: a nail at the torch's flame at %v\n"
constexpr game::StrImm burning_test_6_no_lit_torch {58567}; // "burning: test 6: no lit torch\n"
constexpr game::StrImm burning_test_7_the_nearest_lit {58568}; // "burning: test 7: the nearest lit torch's flame at %v (%s)\n"
constexpr game::StrImm burning_test_8_s_smashed_nl {58554}; // "burning: test 8: %s smashed\n"
constexpr game::StrImm burning_test_9_s_burns_through {58555}; // "burning: test 9: %s burns through now\n"
constexpr game::StrImm burning_test_g_on_s_health {58585}; // "burning: test %g on %s (health %g, corpse %g)\n"
constexpr game::StrImm burning_test_g_s_can_t {58583}; // "burning: test %g: %s can't burn (health %g)\n"
constexpr game::StrImm burning_test_no_crate_near_nl {58552}; // "burning: test: no crate near\n"
constexpr game::StrImm burning_test_no_monster_or_corpse {58579}; // "burning: test: no monster or corpse near\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm g_flames_1f_s_left {58581}; // "%g flames, %.1f s left"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm light_torch_small_walltorch {55270}; // "light_torch_small_walltorch"
constexpr game::StrImm lying {58570}; // "lying"
constexpr game::StrImm model {57634}; // "model"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1f {58557}; // " %.1f"
constexpr game::StrImm not_burning {58580}; // "not burning"
constexpr game::StrImm on_its_wall {58569}; // "on its wall"
constexpr game::StrImm pass_you_burn {58562}; // "PASS you burn"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_lspike_mdl {53426}; // "progs/lspike.mdl"
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
constexpr game::StrImm vr_burn_test {51680}; // "vr_burn_test"
constexpr game::StrImm vr_burn_test_shooter {58560}; // "vr_burn_test_shooter"
constexpr game::StrImm vr_crate_piece {55119}; // "vr_crate_piece"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_burning_test.qc:7
void VR_Burn_TestPieces ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestPieces);
	float t1 = F (83922); // (read before written on a path: the VM's slot)
	float n, charred, burning, near_, gap, ternary, ternary_77506, t0;
	int e, o;
	// float n = 0;
	n = 0.0f;
	// float charred = 0;
	charred = 0.0f;
	// float burning = 0;
	burning = 0.0f;
	// float near = 0; // pieces with another piece or a crate within Pieces Catch Within (their boxes)
	near_ = 0.0f;
	// float gap = max(0, cvar_hget(cvarh_vr_burn_piece_gap));
	gap = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_piece_gap));
	// entity e = find(world, classname, "vr_crate_piece");
	e = bi::find (G->world, fld::classname, qstr::vr_crate_piece).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_CratePiece_Is(e))
		t0 = qc::VR_CratePiece_Is (Ent (e)) != 0.0f;
		if (QI (t0))
		{
			// n = n + 1;
			n = n + 1.0f;
			// charred = charred + (e.vr_charred ? 1 : 0);
			if (E (e)->vr_charred != 0.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			charred = charred + ternary;
			// burning = burning + (e.burn_fire != world ? 1 : 0);
			if (E (e)->burn_fire != G->world)
			{
				ternary_77506 = 1.0f;
			}
			else
			{
				ternary_77506 = 0.0f;
			}
			burning = burning + ternary_77506;
			// entity o = findradius((e.absmin + e.absmax) * 0.5, 128);
			RadiusList inRange ((E (e)->absmin + E (e)->absmax) * 0.5f, 128.0f);
			o = inRange.next ();
			// while(o)
			for (;;)
			{
				frame.loop ();
				if (!o)
					break;
				// if(o != e && VR_Burn_Wood(o) && o.absmin_x <= e.absmax_x + gap && o.absmax_x >= e.absmin_x - gap &&
				t0 = o != e && qc::VR_Burn_Wood (Ent (o));
				if (QI (t0))
				{
					t1 = E (o)->absmin.x <= (E (e)->absmax.x + gap);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (o)->absmax.x >= (E (e)->absmin.x - gap);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					// o.absmin_y <= e.absmax_y + gap && o.absmax_y >= e.absmin_y - gap &&
					t1 = E (o)->absmin.y <= (E (e)->absmax.y + gap);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (o)->absmax.y >= (E (e)->absmin.y - gap);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					// o.absmin_z <= e.absmax_z + gap && o.absmax_z >= e.absmin_z - gap)
					t1 = E (o)->absmin.z <= (E (e)->absmax.z + gap);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (o)->absmax.z >= (E (e)->absmin.z - gap);
				}
				if (t0 && t1)
				{
					// near = near + 1;
					near_ = near_ + 1.0f;
					// break;
					break;
				}
				// o = o.chain;
				o = inRange.next ();
			}
			// }
		}
		// e = find(e, classname, "vr_crate_piece");
		e = bi::find (Ent (e), fld::classname, qstr::vr_crate_piece).ofs ();
	}
	// }
	// near, gap));
	bi::dprint (bi::sprintf (qstr::burning_test_10_g_pieces_g, n, charred, burning, near_, gap));
	// };
}

// vr_burning_test.qc:42
void VR_Burn_TestCrate (Ent p, float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestCrate);
	float bestd, t0, t1;
	int best, e;
	glm::vec3 mid, v0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = 100000;
	bestd = 100000.0f;
	// entity e = findradius(p.origin, 1024);
	RadiusList inRange (E (p)->origin, 1024.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_Crate_Is(e) && e.takedamage && vlen(e.origin - p.origin) < bestd)
		t0 = qc::VR_Crate_Is (Ent (e));
		t1 = E (e)->takedamage;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (p)->origin) < bestd;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestd = vlen(e.origin - p.origin);
			bestd = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		// e = e.chain;
		e = inRange.next ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("burning: test: no crate near\n");
		bi::dprint (qstr::burning_test_no_crate_near_nl);
		// return;
		return;
	}
	// if(xAsk == 17)
	if (xAsk == 17.0f)
	{
		// dprint(sprintf("burning: test 17: %s knocked\n", best.classname));
		bi::dprint (bi::sprintf (qstr::burning_test_17_s_knocked_nl, E (best)->classname.bits ()));
		// T_Damage(best, p, p, 5); // (a blow it holds out against: VR_Crate_Pain's sound)
		qc::T_Damage (Ent (best), p, p, 5.0f);
		// return;
		return;
	}
	// if(xAsk == 8)
	if (xAsk == 8.0f)
	{
		// dprint(sprintf("burning: test 8: %s smashed\n", best.classname));
		bi::dprint (bi::sprintf (qstr::burning_test_8_s_smashed_nl, E (best)->classname.bits ()));
		// T_Damage(best, p, p, best.health + 1000);
		qc::T_Damage (Ent (best), p, p, E (best)->health + 1000.0f);
		// return;
		return;
	}
	// if(best.burn_fire == world)
	if (E (best)->burn_fire == G->world)
	{
		// vector mid = (best.absmin + best.absmax) * 0.5;
		mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
		// VR_Burn_Ignite(best, p, VR_Burn_OnBody(best, mid + normalize(p.origin - mid) * 64), mid - p.origin, VR_BURN_BLOW);
		v0 = qbi::normalize (E (p)->origin - mid) * 64.0f;
		QSETV (OFS_RETURN, qc::VR_Burn_OnBody (Ent (best), mid + v0));
		qc::VR_Burn_Ignite (Ent (best), p, QV (OFS_RETURN), mid - E (p)->origin, qk::VR_BURN_BLOW);
	}
	// if(best.burn_fire != world)
	if (E (best)->burn_fire != G->world)
	{
		// best.burn_fire.burn_end = time; // (burnt through at its next think: VR_Burn_Think)
		E (best)->burn_fire.set (&qfields::burn_end, G->time);
		// dprint(sprintf("burning: test 9: %s burns through now\n", best.classname));
		bi::dprint (bi::sprintf (qstr::burning_test_9_s_burns_through, E (best)->classname.bits ()));
	}
	// };
}

// vr_burning_test.qc:87
void VR_Burn_TestFlamesOff (Ent v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestFlamesOff);
	float most, n, d, ternary;
	int f, list, how, fl;
	glm::vec3 an;
	bool t1;
	// entity f = v.burn_fire;
	f = E (v)->burn_fire.ofs ();
	// if(f == world)
	if (f == G->world.ofs ())
	{
		// return;
		return;
	}
	// string list = "";
	list = qstr::empty.id ();
	// float most = 0;
	most = 0.0f;
	// float n = 0;
	n = 0.0f;
	// string how = "model";
	how = qstr::model.id ();
	// entity fl = f.burn_flames;
	fl = E (f)->burn_flames.ofs ();
	// while(fl != world)
	for (;;)
	{
		frame.loop ();
		if (!(fl != G->world.ofs ()))
			break;
		// float d = -1;
		d = -1.0f;
		// if(VR_Burn_OnYourBody(v, fl.origin))
		t1 = qc::VR_Burn_OnYourBody (v, E (fl)->origin) != 0.0f;
		if (t1)
		{
			// d = vlen(fl.origin - vr_burn_yat);
			d = qbi::vlen (E (fl)->origin - G->vr_burn_yat);
			// how = "body shapes";
			how = qstr::body_shapes.id ();
			// else
			// vector an = modelanchor(v, fl.origin);
		}
		else
		{
			an = bi::modelanchor (v, E (fl)->origin);
			// d = an_x < 0 ? -1 : trace_plane_dist;
			if (an.x < 0.0f)
			{
				ternary = -1.0f;
			}
			else
			{
				ternary = G->trace_plane_dist;
			}
			d = ternary;
			// list = strcat(list, sprintf(" %.1f", d));
		}
		bi::sprintf (qstr::n1f, d);
		list = bi::strcat (Str (list), Str (QI (F (OFS_RETURN)))).id ();
		// most = max(most, d);
		most = qbi::max_ (most, d);
		// n = n + 1;
		n = n + 1.0f;
		// fl = fl.burn_next;
		fl = E (fl)->burn_next.ofs ();
	}
	// }
	// dprint(sprintf("burning: flames off the surface (%s, %g):%s; most %.1f\n", how, n, list, most));
	bi::dprint (bi::sprintf (qstr::burning_flames_off_the_surface_s, how, n, list, most));
	// };
}

// vr_burning_test.qc:120
void VR_Burn_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestFrame);
	float ask, before16, lit16, ok16, yourFlames, wid, btd, bi, bd, i, fk, back, d13, fd13, k13, i13, sk13, half13, npd,
	    bestd, cand, ternary_77597, ternary_77598, ternary_77599, t0, t2, t4, t11;
	int t1 = I (77604); // (read before written on a path: the VM's slot)
	int p, mo, os16, oo16, n16, ternary, bt, tt, ternary_77524, ternary_77525, m13, e13, t13, ternary_77569, np, q, nl,
	    best, e, f, how, ternary_77590;
	glm::vec3 hit, from16, flame, way, so, fo, fm, fway, f13, s13, w13, o13, pm, from, emid, mid, at, v0, v1;
	// float ask = cvar_hget(cvarh_vr_burn_test);
	ask = qbi::cvar_hget (G->cvarh_vr_burn_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_burn_test", "0");
	bi::cvar_set (qstr::vr_burn_test, qstr::n0);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(ask == 13)
	if (ask == 13.0f)
	{
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// vector hit = p.origin + v_forward * 20 + '0 0 12';
		hit = (E (p)->origin + (G->v_forward * 20.0f)) + glm::vec3 (0.0f, 0.0f, 12.0f);
		// dprint(sprintf("burning: test 13: you set on fire at %v\n", hit));
		bi::dprint (bi::sprintf (qstr::burning_test_13_you_set_on, hit));
		// VR_Burn_Ignite(p, world, hit, v_forward * -1, VR_BURN_NAIL); // (not by you: your own fire never lights you)
		qc::VR_Burn_Ignite (Ent (p), G->world, hit, G->v_forward * -1.0f, qk::VR_BURN_NAIL);
		// return;
		return;
	}
	// if(ask == 16)
	if (ask == 16.0f)
	{
		// entity mo = spawn();
		mo = bi::spawn ().ofs ();
		// mo.classname = "vr_burn_test_shooter";
		Ent (mo).set (&qfields::classname, qstr::vr_burn_test_shooter);
		// mo.flags = FL_MONSTER;
		Ent (mo).set (&qfields::flags, qk::FL_MONSTER);
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// vector from16 = p.origin + v_forward * 48 + '0 0 12';
		from16 = (E (p)->origin + (G->v_forward * 48.0f)) + glm::vec3 (0.0f, 0.0f, 12.0f);
		// float before16 = p.burn_fire != world;
		before16 = E (p)->burn_fire != G->world;
		// entity os16 = self;
		os16 = G->self.ofs ();
		// entity oo16 = other;
		oo16 = G->other.ofs ();
		// self = mo;
		G->self = Ent (mo);
		// entity n16 = launch_spike(from16, normalize(p.origin + '0 0 12' - from16));
		QSETV (OFS_RETURN, qbi::normalize ((E (p)->origin + glm::vec3 (0.0f, 0.0f, 12.0f)) - from16));
		n16 = qc::launch_spike (from16, QV (OFS_RETURN)).ofs ();
		// n16.classname = "lava_spike";
		Ent (n16).set (&qfields::classname, qstr::lava_spike);
		// n16.touch = lavaspike_touch;
		Ent (n16).set (&qfields::touch, G->lavaspike_touch);
		// self = n16;
		G->self = Ent (n16);
		// other = p;
		G->other = Ent (p);
		// lavaspike_touch();
		qc::lavaspike_touch ();
		// self = os16;
		G->self = Ent (os16);
		// other = oo16;
		G->other = Ent (oo16);
		// float lit16 = (p.burn_fire != world) && (p.burn_fire.classname == "vr_burn") && (p.burn_fire.enemy == p);
		t0 = E (p)->burn_fire != G->world;
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (E (p)->burn_fire)->classname, qstr::vr_burn));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (p)->burn_fire)->enemy.ofs () == p);
		}
		lit16 = t0 && QF (t1);
		// float ok16 = lit16 && !before16;
		ok16 = lit16 && (!before16);
		// ok16 ? "PASS you burn" : "FAIL", before16));
		if (ok16 != 0.0f)
		{
			ternary = qstr::pass_you_burn.id ();
		}
		else
		{
			ternary = qstr::fail.id ();
		}
		bi::dprint (bi::sprintf (qstr::burning_test_16_a_monster_s, ternary, before16));
		// return;
		return;
	}
	// if(ask == 14)
	if (ask == 14.0f)
	{
		// float yourFlames = 0;
		yourFlames = 0.0f;
		// if(p.burn_fire != world)
		if (E (p)->burn_fire != G->world)
		{
			// yourFlames = p.burn_fire.burn_count;
			yourFlames = E (E (p)->burn_fire)->burn_count;
		}
		// dprint(sprintf("burning: test 14: your flames %g\n", yourFlames));
		bi::dprint (bi::sprintf (qstr::burning_test_14_your_flames_g, yourFlames));
		// VR_Burn_TestFlamesOff(p);
		qc::VR_Burn_TestFlamesOff (Ent (p));
		// return;
		return;
	}
	// if(ask == 5)
	if (ask == 5.0f)
	{
		// if(!vr_have_lava) { dprint("burning: lava nail test requires the lava spike model (Rogue)\n"); return; }
		if (!QI (G->vr_have_lava))
		{
			bi::dprint (qstr::burning_lava_nail_test_requires_the);
			return;
		}
		// float wid = VRGetEntWeapon(p, cVR_MainHand);
		t0 = E (p)->weapon;
		wid = t0 + (E (p)->weapon2 * 0.0f);
		// if(wid != WID_NAILGUN && wid != WID_SUPER_NAILGUN)
		if ((wid != 6.0f) && (wid != 7.0f))
		{
			// dprint("burning: test 5: no nailgun in the main hand\n");
			bi::dprint (qstr::burning_test_5_no_nailgun_in);
			// return;
			return;
		}
		// p.ammo_lava_nails = max(p.ammo_lava_nails, 100);
		F (OFS_RETURN) = qbi::max_ (E (p)->ammo_lava_nails, 100.0f);
		Ent (p).set (&qfields::ammo_lava_nails, F (OFS_RETURN));
		// VRSetEntWeaponFlags(p, cVR_MainHand, VRGetEntWeaponFlags(p, cVR_MainHand) | QVR_WPNFLAG_USE_SECONDARY_AMMO);
		t2 = E (p)->weaponflags;
		qc::VRSetEntWeaponFlags (Ent (p), 1.0f, (float)((int)(t2 + (E (p)->weaponflags2 * 0.0f)) | 1));
		// VRSetEntWeaponClip(p, cVR_MainHand, WeaponIdToBaseClipSize(wid));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (wid);
		qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, F (OFS_RETURN));
		// entity oself = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			// self = oself;
		}
		// dprint("burning: test 5: lava nails loaded in the main hand\n");
		bi::dprint (qstr::burning_test_5_lava_nails_loaded);
		// return;
		return;
	}
	// if(ask == 6 || ask == 7)
	t11 = ask == 7.0f;
	if ((ask == 6.0f) || t11)
	{
		// entity bt = world;
		bt = G->world.ofs ();
		// float btd = 100000;
		btd = 100000.0f;
		// entity tt = find(world, classname, "light_torch_small_walltorch");
		tt = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
		// while(tt)
		for (;;)
		{
			frame.loop ();
			if (!tt)
				break;
			// if(tt.modelindex && (tt.wt_state == 0 || tt.wt_fire > 0) && vlen(VR_WallTorch_Head(tt) - p.origin) < btd)
			t4 = E (tt)->modelindex;
			t11 = t4 != 0.0f;
			if (QI (t11))
			{
				t11 = E (tt)->wt_state == 0.0f || E (tt)->wt_fire > 0.0f;
			}
			t4 = t4 && t11;
			if (QI (t4))
			{
				QSETV (OFS_RETURN, qc::VR_WallTorch_Head (Ent (tt)));
				t11 = qbi::vlen (QV (OFS_RETURN) - E (p)->origin) < btd;
			}
			if (t4 && t11)
			{
				// bt = tt;
				bt = tt;
				// btd = vlen(VR_WallTorch_Head(tt) - p.origin);
				QSETV (OFS_RETURN, qc::VR_WallTorch_Head (Ent (tt)));
				btd = qbi::vlen (QV (OFS_RETURN) - E (p)->origin);
			}
			// tt = find(tt, classname, "light_torch_small_walltorch");
			tt = bi::find (Ent (tt), fld::classname, qstr::light_torch_small_walltorch).ofs ();
		}
		// }
		// if(bt == world)
		if (bt == G->world.ofs ())
		{
			// dprint("burning: test 6: no lit torch\n");
			bi::dprint (qstr::burning_test_6_no_lit_torch);
			// return;
			return;
		}
		// vector flame = VR_WallTorch_Head(bt) + '0 0 8';
		flame = qc::VR_WallTorch_Head (Ent (bt)) + glm::vec3 (0.0f, 0.0f, 8.0f);
		// if(ask == 7)
		if (ask == 7.0f)
		{
			// bt.carry_player != world ? "held" : (bt.wt_state == 0 ? "on its wall" : "lying")));
			if (E (bt)->carry_player != G->world)
			{
				ternary_77524 = qstr::held.id ();
			}
			else
			{
				if (E (bt)->wt_state == 0.0f)
				{
					ternary_77525 = qstr::on_its_wall.id ();
				}
				else
				{
					ternary_77525 = qstr::lying.id ();
				}
				ternary_77524 = ternary_77525;
			}
			bi::dprint (bi::sprintf (qstr::burning_test_7_the_nearest_lit, flame, ternary_77524));
			// return;
			return;
		}
		// vector way = normalize(flame - (p.origin + '0 0 16'));
		way = qbi::normalize (flame - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)));
		// entity os = self;
		// self = p;
		{
			const SelfScope selfScope2 {Ent (p)};
			// launch_spike(flame - way * 48, way);
			qc::launch_spike (flame - (way * 48.0f), way);
			// self = os;
		}
		// dprint(sprintf("burning: test 6: a nail at the torch's flame at %v\n", flame));
		bi::dprint (bi::sprintf (qstr::burning_test_6_a_nail_at, flame));
		// return;
		return;
	}
	// if(ask == 12)
	if (ask == 12.0f)
	{
		// float bi = -1;
		bi = -1.0f;
		// float bd = 100000;
		bd = 100000.0f;
		// for(i = 0; i < vr_fire_spots; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->vr_fire_spots))
				break;
			// vector so = vr_fire_spot[i];
			so = qcpp_slotv (qg, game::at (G->vr_fire_spot, (i * 3.0f) / 3.0f));
			// if(vlen(so - p.origin) < bd)
			t4 = qbi::vlen (so - E (p)->origin) < bd;
			if (QI (t4))
			{
				// bd = vlen(so - p.origin);
				bd = qbi::vlen (so - E (p)->origin);
				// bi = i;
				bi = i;
			}
			// }
			i = i + 1.0f;
		}
		// if(bi < 0)
		if (bi < 0.0f)
		{
			// dprint("burning: test 12: no map flame\n");
			bi::dprint (qstr::burning_test_12_no_map_flame);
			// return;
			return;
		}
		// vector fo = vr_fire_spot[bi];
		fo = qcpp_slotv (qg, game::at (G->vr_fire_spot, (bi * 3.0f) / 3.0f));
		// float fk = vr_fire_spot_large[bi];
		fk = (F (OFS_RETURN) = game::at (G->vr_fire_spot_large, bi));
		// VR_Burn_FireVolume(fk);
		qc::VR_Burn_FireVolume (fk);
		// vector fm = fo + (vr_fv_lo + vr_fv_hi) * 0.5;
		fm = fo + ((G->vr_fv_lo + G->vr_fv_hi) * 0.5f);
		// vector fway = fm - p.origin;
		fway = fm - E (p)->origin;
		// fway_z = 0;
		fway.z = 0.0f;
		// fway = normalize(fway);
		fway = qbi::normalize (fway);
		// traceline(fm, fm - fway * 64, TRUE, p);
		bi::traceline (fm, fm - (fway * 64.0f), 1.0f, Ent (p));
		// float back = max(8, vlen(trace_endpos - fm) - 4);
		t4 = qbi::vlen (G->trace_endpos - fm) - 4.0f;
		back = qbi::max_ (8.0f, t4);
		// entity fs = self;
		// self = p;
		{
			const SelfScope selfScope3 {Ent (p)};
			// launch_spike(fm - fway * back, fway);
			qc::launch_spike (fm - (fway * back), fway);
			// self = fs;
		}
		// fk, fm, bd, back));
		bi::dprint (bi::sprintf (qstr::burning_test_12_a_nail_at, fk, fm, bd, back));
		// return;
		return;
	}
	// if(ask == 15)
	if (ask == 15.0f)
	{
		// entity m13 = world;
		m13 = G->world.ofs ();
		// float d13 = 100000;
		d13 = 100000.0f;
		// for(entity e13 = findflags(world, flags, FL_MONSTER); e13; e13 = findflags(e13, flags, FL_MONSTER))
		e13 = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e13)
				break;
			// if(e13.modelindex && !e13.vr_gib && vlen(e13.origin - p.origin) < d13)
			t4 = E (e13)->modelindex;
			t11 = t4 != 0.0f;
			if (QI (t11))
			{
				t11 = !E (e13)->vr_gib;
			}
			t4 = t4 && t11;
			if (QI (t4))
			{
				t11 = qbi::vlen (E (e13)->origin - E (p)->origin) < d13;
			}
			if (t4 && t11)
			{
				// d13 = vlen(e13.origin - p.origin);
				d13 = qbi::vlen (E (e13)->origin - E (p)->origin);
				// m13 = e13;
				m13 = e13;
			}
			// }
			e13 = bi::findflags (Ent (e13), fld::flags, qk::FL_MONSTER).ofs ();
		}
		// vector f13 = '0 0 0';
		f13 = glm::vec3 (0.0f, 0.0f, 0.0f);
		// float fd13 = 100000;
		fd13 = 100000.0f;
		// float k13 = -1;
		k13 = -1.0f;
		// for(i13 = 0; i13 < vr_fire_spots; i13++)
		i13 = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i13 < G->vr_fire_spots))
				break;
			// vector s13 = vr_fire_spot[i13];
			s13 = qcpp_slotv (qg, game::at (G->vr_fire_spot, (i13 * 3.0f) / 3.0f));
			// float sk13 = vr_fire_spot_large[i13];
			sk13 = (F (OFS_RETURN) = game::at (G->vr_fire_spot_large, i13));
			// if(sk13 != 3 && vlen(s13 - p.origin) < fd13)
			t4 = sk13 != 3.0f;
			if (QI (t4))
			{
				t11 = qbi::vlen (s13 - E (p)->origin) < fd13;
			}
			if (t4 && t11)
			{
				// fd13 = vlen(s13 - p.origin);
				fd13 = qbi::vlen (s13 - E (p)->origin);
				// f13 = s13;
				f13 = s13;
				// k13 = sk13;
				k13 = sk13;
			}
			// }
			i13 = i13 + 1.0f;
		}
		// for(entity t13 = find(world, classname, "light_torch_small_walltorch"); t13; t13 = find(t13, classname, "light_torch_small_walltorch"))
		t13 = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!t13)
				break;
			// if(t13.wt_state == 0 && t13.wt_fire > 0 && t13.modelindex && vlen(t13.origin - p.origin) < fd13)
			t4 = E (t13)->wt_state == 0.0f && E (t13)->wt_fire > 0.0f;
			t11 = E (t13)->modelindex;
			t4 = t4 && t11;
			if (QI (t4))
			{
				t11 = qbi::vlen (E (t13)->origin - E (p)->origin) < fd13;
			}
			if (t4 && t11)
			{
				// fd13 = vlen(t13.origin - p.origin);
				fd13 = qbi::vlen (E (t13)->origin - E (p)->origin);
				// f13 = t13.origin;
				f13 = E (t13)->origin;
				// k13 = 2;
				k13 = 2.0f;
			}
			// }
			t13 = bi::find (Ent (t13), fld::classname, qstr::light_torch_small_walltorch).ofs ();
		}
		// if(m13 == world || k13 < 0)
		if ((m13 == G->world.ofs ()) || (k13 < 0.0f))
		{
			// m13.classname, k13));
			bi::dprint (bi::sprintf (qstr::burning_test_15_monster_s_flame, E (m13)->classname.bits (), k13));
			// return;
			return;
		}
		// vector w13 = p.origin - f13;
		w13 = E (p)->origin - f13;
		// w13_z = 0;
		w13.z = 0.0f;
		// w13 = normalize(w13);
		w13 = qbi::normalize (w13);
		// float half13 = max(m13.maxs_x, m13.maxs_y);
		half13 = qbi::max_ (E (m13)->maxs.x, E (m13)->maxs.y);
		// vector o13 = f13 + w13 * (half13 - 1);
		o13 = f13 + (w13 * (half13 - 1.0f));
		// o13_z = f13_z + 6 - m13.mins_z - (m13.maxs_z - m13.mins_z) * 0.5;
		t4 = (f13.z + 6.0f) - E (m13)->mins.z;
		o13.z = t4 - ((E (m13)->maxs.z - E (m13)->mins.z) * 0.5f);
		// setorigin(m13, o13);
		bi::setorigin (Ent (m13), o13);
		// if(m13.health > 0)
		if (E (m13)->health > 0.0f)
		{
			// m13.enemy = p;
			Ent (m13).set (&qfields::enemy, Ent (p));
		}
		// m13.health, isragdoll(m13) ? ", a ragdoll" : "", k13, f13));
		t4 = bi::isragdoll (Ent (m13)) != 0.0f;
		if (QI (t4))
		{
			ternary_77569 = qstr::a_ragdoll.id ();
		}
		else
		{
			ternary_77569 = qstr::empty.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::burning_test_15_s_health_g, E (m13)->classname.bits (), E (m13)->health, ternary_77569, k13, f13));
		// return;
		return;
	}
	// if(ask == 8 || ask == 9 || ask == 17)
	t4 = (ask == 8.0f) || (ask == 9.0f);
	if (t4 || (ask == 17.0f))
	{
		// VR_Burn_TestCrate(p, ask);
		qc::VR_Burn_TestCrate (Ent (p), ask);
		// return;
		return;
	}
	// if(ask == 10)
	if (ask == 10.0f)
	{
		// VR_Burn_TestPieces();
		qc::VR_Burn_TestPieces ();
		// return;
		return;
	}
	// if(ask == 11)
	if (ask == 11.0f)
	{
		// if(!vr_have_lava) { dprint("burning: lava nail test requires the lava spike model (Rogue)\n"); return; }
		if (!QI (G->vr_have_lava))
		{
			bi::dprint (qstr::burning_lava_nail_test_requires_the);
			return;
		}
		// entity np = world;
		np = G->world.ofs ();
		// float npd = 100000;
		npd = 100000.0f;
		// entity q = find(world, classname, "vr_crate_piece");
		q = bi::find (G->world, fld::classname, qstr::vr_crate_piece).ofs ();
		// while(q)
		for (;;)
		{
			frame.loop ();
			if (!q)
				break;
			// if(VR_CratePiece_Is(q) && vlen(q.origin - p.origin) < npd)
			t4 = qc::VR_CratePiece_Is (Ent (q));
			t11 = t4 != 0.0f;
			if (QI (t11))
			{
				t11 = qbi::vlen (E (q)->origin - E (p)->origin) < npd;
			}
			if (t4 && t11)
			{
				// np = q;
				np = q;
				// npd = vlen(q.origin - p.origin);
				npd = qbi::vlen (E (q)->origin - E (p)->origin);
			}
			// q = find(q, classname, "vr_crate_piece");
			q = bi::find (Ent (q), fld::classname, qstr::vr_crate_piece).ofs ();
		}
		// }
		// if(np == world)
		if (np == G->world.ofs ())
		{
			// dprint("burning: test 11: no piece near\n");
			bi::dprint (qstr::burning_test_11_no_piece_near);
			// return;
			return;
		}
		// vector pm = (np.absmin + np.absmax) * 0.5;
		pm = (E (np)->absmin + E (np)->absmax) * 0.5f;
		// vector from = pm + '0 0 40' + normalize(p.origin - pm) * 20;
		v0 = pm + glm::vec3 (0.0f, 0.0f, 40.0f);
		v1 = qbi::normalize (E (p)->origin - pm) * 20.0f;
		from = v0 + v1;
		// entity os11 = self;
		// self = p;
		{
			const SelfScope selfScope4 {Ent (p)};
			// entity nl = launch_spike(from, normalize(pm - from));
			QSETV (OFS_RETURN, qbi::normalize (pm - from));
			nl = qc::launch_spike (from, QV (OFS_RETURN)).ofs ();
			// self = os11;
		}
		// nl.classname = "lava_spike";
		Ent (nl).set (&qfields::classname, qstr::lava_spike);
		// nl.touch = lavaspike_touch;
		Ent (nl).set (&qfields::touch, G->lavaspike_touch);
		// setmodel(nl, "progs/lspike.mdl");
		bi::setmodel (Ent (nl), qstr::progs_lspike_mdl);
		// setsize(nl, VEC_ORIGIN, VEC_ORIGIN);
		bi::setsize (Ent (nl), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// dprint(sprintf("burning: test 11: a lava nail at the piece at %v (charred %g)\n", pm, np.vr_charred));
		bi::dprint (bi::sprintf (qstr::burning_test_11_a_lava_nail, pm, E (np)->vr_charred));
		// return;
		return;
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = 100000;
	bestd = 100000.0f;
	// entity e = findradius(p.origin, 1024);
	RadiusList inRange (E (p)->origin, 1024.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float cand = (e.flags & FL_MONSTER) || VR_Burn_Wood(e) || VR_Prop_Metal(e);
		t4 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (!(t4 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Burn_Wood (Ent (e));
		}
		cand = (t4 || F (OFS_RETURN)) || qc::VR_Prop_Metal (Ent (e));
		// vector emid = (e.absmin + e.absmax) * 0.5; // (an explosive box's origin is its corner)
		emid = (E (e)->absmin + E (e)->absmax) * 0.5f;
		// if(e != p && cand && e.modelindex && vlen(emid - p.origin) < bestd)
		t11 = E (e)->modelindex;
		t4 = ((e != p) && cand) && t11;
		if (QI (t4))
		{
			t11 = qbi::vlen (emid - E (p)->origin) < bestd;
		}
		if (t4 && t11)
		{
			// best = e;
			best = e;
			// bestd = vlen(emid - p.origin);
			bestd = qbi::vlen (emid - E (p)->origin);
		}
		// e = e.chain;
		e = inRange.next ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("burning: test: no monster or corpse near\n");
		bi::dprint (qstr::burning_test_no_monster_or_corpse);
		// return;
		return;
	}
	// if(ask == 4)
	if (ask == 4.0f)
	{
		// entity f = best.burn_fire;
		f = E (best)->burn_fire.ofs ();
		// string how = "not burning";
		how = qstr::not_burning.id ();
		// if(f != world)
		if (f != G->world.ofs ())
		{
			// how = sprintf("%g flames, %.1f s left", f.burn_count, f.burn_end - time);
			how = bi::sprintf (qstr::g_flames_1f_s_left, E (f)->burn_count, E (f)->burn_end - G->time).id ();
		}
		// best.health, best.vr_corpse, best.skin, best.vr_charred, how));
		bi::dprint (bi::sprintf (qstr::burning_s_at_v_health_g,
		                         E (best)->classname.bits (),
		                         E (best)->origin,
		                         E (best)->health,
		                         E (best)->vr_corpse,
		                         E (best)->skin,
		                         E (best)->vr_charred,
		                         how));
		// VR_Burn_TestFlamesOff(best);
		qc::VR_Burn_TestFlamesOff (Ent (best));
		// return;
		return;
	}
	// if(!VR_Burn_Can(best))
	t4 = qc::VR_Burn_Can (Ent (best));
	if (!QI (t4))
	{
		// VR_Prop_Metal(best) ? "an explosive box (metal)" : best.classname, best.health));
		t4 = qc::VR_Prop_Metal (Ent (best)) != 0.0f;
		if (QI (t4))
		{
			ternary_77590 = qstr::an_explosive_box_metal.id ();
		}
		else
		{
			ternary_77590 = E (best)->classname.id ();
		}
		bi::dprint (bi::sprintf (qstr::burning_test_g_s_can_t, ask, ternary_77590, E (best)->health));
		// return;
		return;
	}
	// vector mid = (best.absmin + best.absmax) * 0.5;
	mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
	// vector at = mid + normalize(p.origin - mid) * 64;
	v0 = qbi::normalize (E (p)->origin - mid) * 64.0f;
	at = mid + v0;
	// at_z = mid_z + (best.health > 0 ? (best.absmax_z - mid_z) * 0.3 : 0);
	if (E (best)->health > 0.0f)
	{
		ternary_77597 = (E (best)->absmax.z - mid.z) * 0.300000012f;
	}
	else
	{
		ternary_77597 = 0.0f;
	}
	at.z = mid.z + ternary_77597;
	// at = VR_Burn_OnBody(best, at);
	at = qc::VR_Burn_OnBody (Ent (best), at);
	// dprint(sprintf("burning: test %g on %s (health %g, corpse %g)\n", ask, best.classname, best.health, best.vr_corpse));
	bi::dprint (
	    bi::sprintf (qstr::burning_test_g_on_s_health, ask, E (best)->classname.bits (), E (best)->health, E (best)->vr_corpse));
	// VR_Burn_Ignite(best, p, at, mid - p.origin, ask == 2 ? VR_BURN_NAIL : (ask == 3 ? VR_BURN_TOUCH : VR_BURN_BLOW));
	v0 = mid - E (p)->origin;
	if (ask == 2.0f)
	{
		ternary_77598 = 2.0f;
	}
	else
	{
		if (ask == 3.0f)
		{
			ternary_77599 = qk::VR_BURN_TOUCH;
		}
		else
		{
			ternary_77599 = qk::VR_BURN_BLOW;
		}
		ternary_77598 = ternary_77599;
	}
	qc::VR_Burn_Ignite (Ent (best), Ent (p), at, v0, ternary_77598);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Burn_TestPieces ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_TestPieces ();
	QCPP_DONEG ();
}
void VR_Burn_TestCrate ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_TestCrate (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Burn_TestFlamesOff ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_TestFlamesOff (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Burn_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
