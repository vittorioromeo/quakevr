// vr_burning_test.cpp -- the game code of QuakeC's vr_burning_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/rogue.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_burning_test.h"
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
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int findradius = 20;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int modelanchor = 216;
constexpr int strcat = 9630;
constexpr int cvar_set = 49;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int traceline = 15;
constexpr int findflags = 304;
constexpr int setorigin = 3;
constexpr int isragdoll = 149;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Burn_TestPieces = 3948;
constexpr int VR_Burn_TestCrate = 3949;
constexpr int VR_Burn_TestFlamesOff = 3950;
constexpr int VR_Burn_TestFrame = 3951;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_burning_test.qc:7
void VR_Burn_TestPieces ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestPieces, 6);
	float t1 = F(83922); // (read before written on a path: the VM's slot)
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
	gap = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_burn_piece_gap));
	// entity e = find(world, classname, "vr_crate_piece");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55119, "vr_crate_piece"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_CratePiece_Is(e))
		t0 = qc::VR_CratePiece_Is(e) != 0.0f;
		if (QI(t0))
		{
			// n = n + 1;
			n = n + 1.0f;
			// charred = charred + (e.vr_charred ? 1 : 0);
			if (E(e)->vr_charred != 0.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			charred = charred + ternary;
			// burning = burning + (e.burn_fire != world ? 1 : 0);
			if (E(e)->burn_fire != G->world)
			{
				ternary_77506 = 1.0f;
			}
			else
			{
				ternary_77506 = 0.0f;
			}
			burning = burning + ternary_77506;
			// entity o = findradius((e.absmin + e.absmax) * 0.5, 128);
			o = QBUILTINI(qb::findradius, (E(e)->absmin + E(e)->absmax) * 0.5f, 128.0f);
			// while(o)
			for (;;)
			{
				frame.loop (1);
				if (!o) break;
				// if(o != e && VR_Burn_Wood(o) && o.absmin_x <= e.absmax_x + gap && o.absmax_x >= e.absmin_x - gap &&
				t0 = o != e && qc::VR_Burn_Wood(o);
				if (QI(t0))
				{
					t1 = E(o)->absmin.x <= (E(e)->absmax.x + gap);
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					t1 = E(o)->absmax.x >= (E(e)->absmin.x - gap);
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					// o.absmin_y <= e.absmax_y + gap && o.absmax_y >= e.absmin_y - gap &&
					t1 = E(o)->absmin.y <= (E(e)->absmax.y + gap);
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					t1 = E(o)->absmax.y >= (E(e)->absmin.y - gap);
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					// o.absmin_z <= e.absmax_z + gap && o.absmax_z >= e.absmin_z - gap)
					t1 = E(o)->absmin.z <= (E(e)->absmax.z + gap);
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					t1 = E(o)->absmax.z >= (E(e)->absmin.z - gap);
				}
				if (t0 && t1)
				{
					// near = near + 1;
					near_ = near_ + 1.0f;
					// break;
					break;
				}
				// o = o.chain;
				o = E(o)->chain.ofs ();
			}
			// }
		}
		// e = find(e, classname, "vr_crate_piece");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(55119, "vr_crate_piece"));
	}
	// }
	// near, gap));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58551, "burning: test 10: %g pieces, %g charred, %g burning, %g with..."), n, charred, burning, near_, gap));
	// };
}

// vr_burning_test.qc:42
void VR_Burn_TestCrate (int p, float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestCrate, 5);
	float bestd, t0, t1;
	int best, e;
	glm::vec3 mid, v0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = 100000;
	bestd = 100000.0f;
	// entity e = findradius(p.origin, 1024);
	e = QBUILTINI(qb::findradius, E(p)->origin, 1024.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_Crate_Is(e) && e.takedamage && vlen(e.origin - p.origin) < bestd)
		t0 = qc::VR_Crate_Is(e);
		t1 = E(e)->takedamage;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = qbi::vlen(E(e)->origin - E(p)->origin) < bestd;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestd = vlen(e.origin - p.origin);
			bestd = qbi::vlen(E(e)->origin - E(p)->origin);
		}
		// e = e.chain;
		e = E(e)->chain.ofs ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("burning: test: no crate near\n");
		QBUILTIN(qb::dprint, QSTR(58552, "burning: test: no crate near\n"));
		// return;
		return;
	}
	// if(xAsk == 17)
	if (xAsk == 17.0f)
	{
		// dprint(sprintf("burning: test 17: %s knocked\n", best.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58553, "burning: test 17: %s knocked\n"), E(best)->classname.bits ()));
		// T_Damage(best, p, p, 5); // (a blow it holds out against: VR_Crate_Pain's sound)
		qc::T_Damage(best, p, p, 5.0f);
		// return;
		return;
	}
	// if(xAsk == 8)
	if (xAsk == 8.0f)
	{
		// dprint(sprintf("burning: test 8: %s smashed\n", best.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58554, "burning: test 8: %s smashed\n"), E(best)->classname.bits ()));
		// T_Damage(best, p, p, best.health + 1000);
		qc::T_Damage(best, p, p, E(best)->health + 1000.0f);
		// return;
		return;
	}
	// if(best.burn_fire == world)
	if (E(best)->burn_fire == G->world)
	{
		// vector mid = (best.absmin + best.absmax) * 0.5;
		mid = (E(best)->absmin + E(best)->absmax) * 0.5f;
		// VR_Burn_Ignite(best, p, VR_Burn_OnBody(best, mid + normalize(p.origin - mid) * 64), mid - p.origin, VR_BURN_BLOW);
		v0 = qbi::normalize(E(p)->origin - mid) * 64.0f;
		QSETV(OFS_RETURN, qc::VR_Burn_OnBody(best, mid + v0));
		qc::VR_Burn_Ignite(best, p, QV(OFS_RETURN), mid - E(p)->origin, G->cVR_OffHand);
	}
	// if(best.burn_fire != world)
	if (E(best)->burn_fire != G->world)
	{
		// best.burn_fire.burn_end = time; // (burnt through at its next think: VR_Burn_Think)
		Ent (E(best)->burn_fire).set (&qfields::burn_end, G->time);
		// dprint(sprintf("burning: test 9: %s burns through now\n", best.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58555, "burning: test 9: %s burns through now\n"), E(best)->classname.bits ()));
	}
	// };
}

// vr_burning_test.qc:87
void VR_Burn_TestFlamesOff (int v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestFlamesOff, 3);
	float most, n, d, ternary;
	int f, list, how, fl;
	glm::vec3 an;
	bool t1;
	// entity f = v.burn_fire;
	f = E(v)->burn_fire.ofs ();
	// if(f == world)
	if (f == G->world.ofs ())
	{
		// return;
		return;
	}
	// string list = "";
	list = QSTR(53425, "");
	// float most = 0;
	most = 0.0f;
	// float n = 0;
	n = 0.0f;
	// string how = "model";
	how = QSTR(57634, "model");
	// entity fl = f.burn_flames;
	fl = E(f)->burn_flames.ofs ();
	// while(fl != world)
	for (;;)
	{
		frame.loop (2);
		if (!(fl != G->world.ofs ())) break;
		// float d = -1;
		d = -1.0f;
		// if(VR_Burn_OnYourBody(v, fl.origin))
		t1 = qc::VR_Burn_OnYourBody(v, E(fl)->origin) != 0.0f;
		if (t1)
		{
			// d = vlen(fl.origin - vr_burn_yat);
			d = qbi::vlen(E(fl)->origin - G->vr_burn_yat);
			// how = "body shapes";
			how = QSTR(58556, "body shapes");
			// else
			// vector an = modelanchor(v, fl.origin);
		}
		else
		{
			an = QBUILTINV(qb::modelanchor, v, E(fl)->origin);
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
		QBUILTIN(qb::sprintf, QSTR(58557, " %.1f"), d);
		list = QBUILTINI(qb::strcat, list, F(OFS_RETURN));
		// most = max(most, d);
		most = qbi::max_(most, d);
		// n = n + 1;
		n = n + 1.0f;
		// fl = fl.burn_next;
		fl = E(fl)->burn_next.ofs ();
	}
	// }
	// dprint(sprintf("burning: flames off the surface (%s, %g):%s; most %.1f\n", how, n, list, most));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58558, "burning: flames off the surface (%s, %g):%s; most %.1f\n"), how, n, list, most));
	// };
}

// vr_burning_test.qc:120
void VR_Burn_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestFrame, 2);
	float ask, before16, lit16, ok16, yourFlames, wid, btd, bi, bd, i, fk, back, d13, fd13, k13, i13, sk13, half13, npd, bestd, cand, ternary_77597, ternary_77598, ternary_77599, t0, t2, t4, t11;
	int t1 = I(77604); // (read before written on a path: the VM's slot)
	int p, mo, os16, oo16, n16, ternary, oself, bt, tt, ternary_77524, ternary_77525, os, fs, m13, e13, t13, ternary_77569, np, q, os11, nl, best, e, f, how, ternary_77590;
	glm::vec3 hit, from16, flame, way, so, fo, fm, fway, f13, s13, w13, o13, pm, from, emid, mid, at, v0, v1;
	// float ask = cvar_hget(cvarh_vr_burn_test);
	ask = qbi::cvar_hget(G->cvarh_vr_burn_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_burn_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51680, "vr_burn_test"), QSTR(53525, "0"));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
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
		QBUILTIN(qb::makevectors, E(p)->angles);
		// vector hit = p.origin + v_forward * 20 + '0 0 12';
		hit = (E(p)->origin + (G->v_forward * 20.0f)) + glm::vec3(0.0f, 0.0f, 12.0f);
		// dprint(sprintf("burning: test 13: you set on fire at %v\n", hit));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58559, "burning: test 13: you set on fire at %v\n"), hit));
		// VR_Burn_Ignite(p, world, hit, v_forward * -1, VR_BURN_NAIL); // (not by you: your own fire never lights you)
		qc::VR_Burn_Ignite(p, G->world.ofs (), hit, G->v_forward * -1.0f, G->VR_ATT_DAGGER_);
		// return;
		return;
	}
	// if(ask == 16)
	if (ask == 16.0f)
	{
		// entity mo = spawn();
		mo = QBUILTINI(qb::spawn);
		// mo.classname = "vr_burn_test_shooter";
		Ent (mo).set (&qfields::classname, game::Str (QSTR(58560, "vr_burn_test_shooter")));
		// mo.flags = FL_MONSTER;
		Ent (mo).set (&qfields::flags, G->FL_MONSTER_);
		// makevectors(p.angles);
		QBUILTIN(qb::makevectors, E(p)->angles);
		// vector from16 = p.origin + v_forward * 48 + '0 0 12';
		from16 = (E(p)->origin + (G->v_forward * 48.0f)) + glm::vec3(0.0f, 0.0f, 12.0f);
		// float before16 = p.burn_fire != world;
		before16 = E(p)->burn_fire != G->world;
		// entity os16 = self;
		os16 = G->self.ofs ();
		// entity oo16 = other;
		oo16 = G->other.ofs ();
		// self = mo;
		G->self = Ent (mo);
		// entity n16 = launch_spike(from16, normalize(p.origin + '0 0 12' - from16));
		QSETV(OFS_RETURN, qbi::normalize((E(p)->origin + glm::vec3(0.0f, 0.0f, 12.0f)) - from16));
		n16 = qc::launch_spike(from16, QV(OFS_RETURN));
		// n16.classname = "lava_spike";
		Ent (n16).set (&qfields::classname, game::Str (QSTR(55219, "lava_spike")));
		// n16.touch = lavaspike_touch;
		Ent (n16).set (&qfields::touch, G->lavaspike_touch);
		// self = n16;
		G->self = Ent (n16);
		// other = p;
		G->other = Ent (p);
		// lavaspike_touch();
		qc::lavaspike_touch();
		// self = os16;
		G->self = Ent (os16);
		// other = oo16;
		G->other = Ent (oo16);
		// float lit16 = (p.burn_fire != world) && (p.burn_fire.classname == "vr_burn") && (p.burn_fire.enemy == p);
		t0 = E(p)->burn_fire != G->world;
		if (QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(E(p)->burn_fire)->classname, QSTR(55234, "vr_burn")));
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(E(p)->burn_fire)->enemy.ofs () == p);
		}
		lit16 = t0 && QF(t1);
		// float ok16 = lit16 && !before16;
		ok16 = lit16 && (!before16);
		// ok16 ? "PASS you burn" : "FAIL", before16));
		if (ok16 != 0.0f)
		{
			ternary = QSTR(58562, "PASS you burn");
		}
		else
		{
			ternary = QSTR(53507, "FAIL");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58561, "burning: test 16: a monster's lava nail at you: %s (burning ..."), ternary, before16));
		// return;
		return;
	}
	// if(ask == 14)
	if (ask == 14.0f)
	{
		// float yourFlames = 0;
		yourFlames = 0.0f;
		// if(p.burn_fire != world)
		if (E(p)->burn_fire != G->world)
		{
			// yourFlames = p.burn_fire.burn_count;
			yourFlames = E(E(p)->burn_fire)->burn_count;
		}
		// dprint(sprintf("burning: test 14: your flames %g\n", yourFlames));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58563, "burning: test 14: your flames %g\n"), yourFlames));
		// VR_Burn_TestFlamesOff(p);
		qc::VR_Burn_TestFlamesOff(p);
		// return;
		return;
	}
	// if(ask == 5)
	if (ask == 5.0f)
	{
		// if(!vr_have_lava) { dprint("burning: lava nail test requires the lava spike model (Rogue)\n"); return; }
		if (!QI(G->vr_have_lava))
		{
			QBUILTIN(qb::dprint, QSTR(58564, "burning: lava nail test requires the lava spike model (Rogue..."));
			return;
		}
		// float wid = VRGetEntWeapon(p, cVR_MainHand);
		t0 = E(p)->weapon;
		wid = t0 + (E(p)->weapon2 * 0.0f);
		// if(wid != WID_NAILGUN && wid != WID_SUPER_NAILGUN)
		if ((wid != 6.0f) && (wid != 7.0f))
		{
			// dprint("burning: test 5: no nailgun in the main hand\n");
			QBUILTIN(qb::dprint, QSTR(58565, "burning: test 5: no nailgun in the main hand\n"));
			// return;
			return;
		}
		// p.ammo_lava_nails = max(p.ammo_lava_nails, 100);
		F(OFS_RETURN) = qbi::max_(E(p)->ammo_lava_nails, 100.0f);
		Ent (p).set (&qfields::ammo_lava_nails, F(OFS_RETURN));
		// VRSetEntWeaponFlags(p, cVR_MainHand, VRGetEntWeaponFlags(p, cVR_MainHand) | QVR_WPNFLAG_USE_SECONDARY_AMMO);
		t2 = E(p)->weaponflags;
		qc::VRSetEntWeaponFlags(p, G->TRUE_, (float)((int)(t2 + (E(p)->weaponflags2 * 0.0f)) | (int)G->TRUE_));
		// VRSetEntWeaponClip(p, cVR_MainHand, WeaponIdToBaseClipSize(wid));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(wid);
		qc::VRSetEntWeaponClip(p, G->TRUE_, F(OFS_RETURN));
		// entity oself = self;
		oself = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor(G->TRUE_);
		// self = oself;
		G->self = Ent (oself);
		// dprint("burning: test 5: lava nails loaded in the main hand\n");
		QBUILTIN(qb::dprint, QSTR(58566, "burning: test 5: lava nails loaded in the main hand\n"));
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
		tt = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55270, "light_torch_small_walltorch"));
		// while(tt)
		for (;;)
		{
			frame.loop (1);
			if (!tt) break;
			// if(tt.modelindex && (tt.wt_state == 0 || tt.wt_fire > 0) && vlen(VR_WallTorch_Head(tt) - p.origin) < btd)
			t4 = E(tt)->modelindex;
			t11 = t4 != 0.0f;
			if (QI(t11))
			{
				t11 = E(tt)->wt_state == 0.0f || E(tt)->wt_fire > 0.0f;
			}
			t4 = t4 && t11;
			if (QI(t4))
			{
				QSETV(OFS_RETURN, qc::VR_WallTorch_Head(tt));
				t11 = qbi::vlen(QV(OFS_RETURN) - E(p)->origin) < btd;
			}
			if (t4 && t11)
			{
				// bt = tt;
				bt = tt;
				// btd = vlen(VR_WallTorch_Head(tt) - p.origin);
				QSETV(OFS_RETURN, qc::VR_WallTorch_Head(tt));
				btd = qbi::vlen(QV(OFS_RETURN) - E(p)->origin);
			}
			// tt = find(tt, classname, "light_torch_small_walltorch");
			tt = QBUILTINI(qb::find, tt, fld::classname, QSTR(55270, "light_torch_small_walltorch"));
		}
		// }
		// if(bt == world)
		if (bt == G->world.ofs ())
		{
			// dprint("burning: test 6: no lit torch\n");
			QBUILTIN(qb::dprint, QSTR(58567, "burning: test 6: no lit torch\n"));
			// return;
			return;
		}
		// vector flame = VR_WallTorch_Head(bt) + '0 0 8';
		flame = qc::VR_WallTorch_Head(bt) + glm::vec3(0.0f, 0.0f, 8.0f);
		// if(ask == 7)
		if (ask == 7.0f)
		{
			// bt.carry_player != world ? "held" : (bt.wt_state == 0 ? "on its wall" : "lying")));
			if (E(bt)->carry_player != G->world)
			{
				ternary_77524 = QSTR(54759, "held");
			}
			else
			{
				if (E(bt)->wt_state == 0.0f)
				{
					ternary_77525 = QSTR(58569, "on its wall");
				}
				else
				{
					ternary_77525 = QSTR(58570, "lying");
				}
				ternary_77524 = ternary_77525;
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58568, "burning: test 7: the nearest lit torch's flame at %v (%s)\n"), flame, ternary_77524));
			// return;
			return;
		}
		// vector way = normalize(flame - (p.origin + '0 0 16'));
		way = qbi::normalize(flame - (E(p)->origin + glm::vec3(0.0f, 0.0f, 16.0f)));
		// entity os = self;
		os = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// launch_spike(flame - way * 48, way);
		qc::launch_spike(flame - (way * 48.0f), way);
		// self = os;
		G->self = Ent (os);
		// dprint(sprintf("burning: test 6: a nail at the torch's flame at %v\n", flame));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58571, "burning: test 6: a nail at the torch's flame at %v\n"), flame));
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
			frame.loop (2);
			if (!(i < G->vr_fire_spots)) break;
			// vector so = vr_fire_spot[i];
			so = (qc::ArrayGet_vr_fire_spot((i * 3.0f) / 3.0f), QV(OFS_RETURN));
			// if(vlen(so - p.origin) < bd)
			t4 = qbi::vlen(so - E(p)->origin) < bd;
			if (QI(t4))
			{
				// bd = vlen(so - p.origin);
				bd = qbi::vlen(so - E(p)->origin);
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
			QBUILTIN(qb::dprint, QSTR(58572, "burning: test 12: no map flame\n"));
			// return;
			return;
		}
		// vector fo = vr_fire_spot[bi];
		fo = (qc::ArrayGet_vr_fire_spot((bi * 3.0f) / 3.0f), QV(OFS_RETURN));
		// float fk = vr_fire_spot_large[bi];
		fk = (qc::ArrayGet_vr_fire_spot_large(bi), F(OFS_RETURN));
		// VR_Burn_FireVolume(fk);
		qc::VR_Burn_FireVolume(fk);
		// vector fm = fo + (vr_fv_lo + vr_fv_hi) * 0.5;
		fm = fo + ((G->vr_fv_lo + G->vr_fv_hi) * 0.5f);
		// vector fway = fm - p.origin;
		fway = fm - E(p)->origin;
		// fway_z = 0;
		fway.z = 0.0f;
		// fway = normalize(fway);
		fway = qbi::normalize(fway);
		// traceline(fm, fm - fway * 64, TRUE, p);
		QBUILTIN(qb::traceline, fm, fm - (fway * 64.0f), G->TRUE_, p);
		// float back = max(8, vlen(trace_endpos - fm) - 4);
		t4 = qbi::vlen(G->trace_endpos - fm) - 4.0f;
		back = qbi::max_(8.0f, t4);
		// entity fs = self;
		fs = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// launch_spike(fm - fway * back, fway);
		qc::launch_spike(fm - (fway * back), fway);
		// self = fs;
		G->self = Ent (fs);
		// fk, fm, bd, back));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58573, "burning: test 12: a nail at the map's flame (kind %g) at %v,..."), fk, fm, bd, back));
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
		e13 = QBUILTINI(qb::findflags, G->world, fld::flags, G->FL_MONSTER_);
		for (;;)
		{
			frame.loop (1);
			if (!e13) break;
			// if(e13.modelindex && !e13.vr_gib && vlen(e13.origin - p.origin) < d13)
			t4 = E(e13)->modelindex;
			t11 = t4 != 0.0f;
			if (QI(t11))
			{
				t11 = !E(e13)->vr_gib;
			}
			t4 = t4 && t11;
			if (QI(t4))
			{
				t11 = qbi::vlen(E(e13)->origin - E(p)->origin) < d13;
			}
			if (t4 && t11)
			{
				// d13 = vlen(e13.origin - p.origin);
				d13 = qbi::vlen(E(e13)->origin - E(p)->origin);
				// m13 = e13;
				m13 = e13;
			}
			// }
			e13 = QBUILTINI(qb::findflags, e13, fld::flags, G->FL_MONSTER_);
		}
		// vector f13 = '0 0 0';
		f13 = glm::vec3(0.0f, 0.0f, 0.0f);
		// float fd13 = 100000;
		fd13 = 100000.0f;
		// float k13 = -1;
		k13 = -1.0f;
		// for(i13 = 0; i13 < vr_fire_spots; i13++)
		i13 = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i13 < G->vr_fire_spots)) break;
			// vector s13 = vr_fire_spot[i13];
			s13 = (qc::ArrayGet_vr_fire_spot((i13 * 3.0f) / 3.0f), QV(OFS_RETURN));
			// float sk13 = vr_fire_spot_large[i13];
			sk13 = (qc::ArrayGet_vr_fire_spot_large(i13), F(OFS_RETURN));
			// if(sk13 != 3 && vlen(s13 - p.origin) < fd13)
			t4 = sk13 != 3.0f;
			if (QI(t4))
			{
				t11 = qbi::vlen(s13 - E(p)->origin) < fd13;
			}
			if (t4 && t11)
			{
				// fd13 = vlen(s13 - p.origin);
				fd13 = qbi::vlen(s13 - E(p)->origin);
				// f13 = s13;
				f13 = s13;
				// k13 = sk13;
				k13 = sk13;
			}
			// }
			i13 = i13 + 1.0f;
		}
		// for(entity t13 = find(world, classname, "light_torch_small_walltorch"); t13; t13 = find(t13, classname, "light_torch_small_walltorch"))
		t13 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55270, "light_torch_small_walltorch"));
		for (;;)
		{
			frame.loop (1);
			if (!t13) break;
			// if(t13.wt_state == 0 && t13.wt_fire > 0 && t13.modelindex && vlen(t13.origin - p.origin) < fd13)
			t4 = E(t13)->wt_state == 0.0f && E(t13)->wt_fire > 0.0f;
			t11 = E(t13)->modelindex;
			t4 = t4 && t11;
			if (QI(t4))
			{
				t11 = qbi::vlen(E(t13)->origin - E(p)->origin) < fd13;
			}
			if (t4 && t11)
			{
				// fd13 = vlen(t13.origin - p.origin);
				fd13 = qbi::vlen(E(t13)->origin - E(p)->origin);
				// f13 = t13.origin;
				f13 = E(t13)->origin;
				// k13 = 2;
				k13 = 2.0f;
			}
			// }
			t13 = QBUILTINI(qb::find, t13, fld::classname, QSTR(55270, "light_torch_small_walltorch"));
		}
		// if(m13 == world || k13 < 0)
		if ((m13 == G->world.ofs ()) || (k13 < 0.0f))
		{
			// m13.classname, k13));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58574, "burning: test 15: monster '%s', flame kind %g (none: -1; a m..."), E(m13)->classname.bits (), k13));
			// return;
			return;
		}
		// vector w13 = p.origin - f13;
		w13 = E(p)->origin - f13;
		// w13_z = 0;
		w13.z = 0.0f;
		// w13 = normalize(w13);
		w13 = qbi::normalize(w13);
		// float half13 = max(m13.maxs_x, m13.maxs_y);
		half13 = qbi::max_(E(m13)->maxs.x, E(m13)->maxs.y);
		// vector o13 = f13 + w13 * (half13 - 1);
		o13 = f13 + (w13 * (half13 - 1.0f));
		// o13_z = f13_z + 6 - m13.mins_z - (m13.maxs_z - m13.mins_z) * 0.5;
		t4 = (f13.z + 6.0f) - E(m13)->mins.z;
		o13.z = t4 - ((E(m13)->maxs.z - E(m13)->mins.z) * 0.5f);
		// setorigin(m13, o13);
		QBUILTIN(qb::setorigin, m13, o13);
		// if(m13.health > 0)
		if (E(m13)->health > 0.0f)
		{
			// m13.enemy = p;
			Ent (m13).set (&qfields::enemy, Ent (p));
		}
		// m13.health, isragdoll(m13) ? ", a ragdoll" : "", k13, f13));
		t4 = QBUILTINF(qb::isragdoll, m13) != 0.0f;
		if (QI(t4))
		{
			ternary_77569 = QSTR(58576, ", a ragdoll");
		}
		else
		{
			ternary_77569 = QSTR(53425, "");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58575, "burning: test 15: %s (health %g%s) set against the map's fla..."), E(m13)->classname.bits (), E(m13)->health, ternary_77569, k13, f13));
		// return;
		return;
	}
	// if(ask == 8 || ask == 9 || ask == 17)
	t4 = (ask == 8.0f) || (ask == 9.0f);
	if (t4 || (ask == 17.0f))
	{
		// VR_Burn_TestCrate(p, ask);
		qc::VR_Burn_TestCrate(p, ask);
		// return;
		return;
	}
	// if(ask == 10)
	if (ask == 10.0f)
	{
		// VR_Burn_TestPieces();
		qc::VR_Burn_TestPieces();
		// return;
		return;
	}
	// if(ask == 11)
	if (ask == 11.0f)
	{
		// if(!vr_have_lava) { dprint("burning: lava nail test requires the lava spike model (Rogue)\n"); return; }
		if (!QI(G->vr_have_lava))
		{
			QBUILTIN(qb::dprint, QSTR(58564, "burning: lava nail test requires the lava spike model (Rogue..."));
			return;
		}
		// entity np = world;
		np = G->world.ofs ();
		// float npd = 100000;
		npd = 100000.0f;
		// entity q = find(world, classname, "vr_crate_piece");
		q = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55119, "vr_crate_piece"));
		// while(q)
		for (;;)
		{
			frame.loop (1);
			if (!q) break;
			// if(VR_CratePiece_Is(q) && vlen(q.origin - p.origin) < npd)
			t4 = qc::VR_CratePiece_Is(q);
			t11 = t4 != 0.0f;
			if (QI(t11))
			{
				t11 = qbi::vlen(E(q)->origin - E(p)->origin) < npd;
			}
			if (t4 && t11)
			{
				// np = q;
				np = q;
				// npd = vlen(q.origin - p.origin);
				npd = qbi::vlen(E(q)->origin - E(p)->origin);
			}
			// q = find(q, classname, "vr_crate_piece");
			q = QBUILTINI(qb::find, q, fld::classname, QSTR(55119, "vr_crate_piece"));
		}
		// }
		// if(np == world)
		if (np == G->world.ofs ())
		{
			// dprint("burning: test 11: no piece near\n");
			QBUILTIN(qb::dprint, QSTR(58577, "burning: test 11: no piece near\n"));
			// return;
			return;
		}
		// vector pm = (np.absmin + np.absmax) * 0.5;
		pm = (E(np)->absmin + E(np)->absmax) * 0.5f;
		// vector from = pm + '0 0 40' + normalize(p.origin - pm) * 20;
		v0 = pm + glm::vec3(0.0f, 0.0f, 40.0f);
		v1 = qbi::normalize(E(p)->origin - pm) * 20.0f;
		from = v0 + v1;
		// entity os11 = self;
		os11 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// entity nl = launch_spike(from, normalize(pm - from));
		QSETV(OFS_RETURN, qbi::normalize(pm - from));
		nl = qc::launch_spike(from, QV(OFS_RETURN));
		// self = os11;
		G->self = Ent (os11);
		// nl.classname = "lava_spike";
		Ent (nl).set (&qfields::classname, game::Str (QSTR(55219, "lava_spike")));
		// nl.touch = lavaspike_touch;
		Ent (nl).set (&qfields::touch, G->lavaspike_touch);
		// setmodel(nl, "progs/lspike.mdl");
		QBUILTIN(qb::setmodel, nl, QSTR(53426, "progs/lspike.mdl"));
		// setsize(nl, VEC_ORIGIN, VEC_ORIGIN);
		QBUILTIN(qb::setsize, nl, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// dprint(sprintf("burning: test 11: a lava nail at the piece at %v (charred %g)\n", pm, np.vr_charred));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58578, "burning: test 11: a lava nail at the piece at %v (charred %g..."), pm, E(np)->vr_charred));
		// return;
		return;
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = 100000;
	bestd = 100000.0f;
	// entity e = findradius(p.origin, 1024);
	e = QBUILTINI(qb::findradius, E(p)->origin, 1024.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// float cand = (e.flags & FL_MONSTER) || VR_Burn_Wood(e) || VR_Prop_Metal(e);
		t4 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		if (!(t4 != 0.0f))
		{
			F(OFS_RETURN) = qc::VR_Burn_Wood(e);
		}
		cand = (t4 || F(OFS_RETURN)) || qc::VR_Prop_Metal(e);
		// vector emid = (e.absmin + e.absmax) * 0.5; // (an explosive box's origin is its corner)
		emid = (E(e)->absmin + E(e)->absmax) * 0.5f;
		// if(e != p && cand && e.modelindex && vlen(emid - p.origin) < bestd)
		t11 = E(e)->modelindex;
		t4 = ((e != p) && cand) && t11;
		if (QI(t4))
		{
			t11 = qbi::vlen(emid - E(p)->origin) < bestd;
		}
		if (t4 && t11)
		{
			// best = e;
			best = e;
			// bestd = vlen(emid - p.origin);
			bestd = qbi::vlen(emid - E(p)->origin);
		}
		// e = e.chain;
		e = E(e)->chain.ofs ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("burning: test: no monster or corpse near\n");
		QBUILTIN(qb::dprint, QSTR(58579, "burning: test: no monster or corpse near\n"));
		// return;
		return;
	}
	// if(ask == 4)
	if (ask == 4.0f)
	{
		// entity f = best.burn_fire;
		f = E(best)->burn_fire.ofs ();
		// string how = "not burning";
		how = QSTR(58580, "not burning");
		// if(f != world)
		if (f != G->world.ofs ())
		{
			// how = sprintf("%g flames, %.1f s left", f.burn_count, f.burn_end - time);
			how = QBUILTINI(qb::sprintf, QSTR(58581, "%g flames, %.1f s left"), E(f)->burn_count, E(f)->burn_end - G->time);
		}
		// best.health, best.vr_corpse, best.skin, best.vr_charred, how));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58582, "burning: %s at %v, health %g, corpse %g, skin %g, charred %g..."), E(best)->classname.bits (), E(best)->origin, E(best)->health, E(best)->vr_corpse, E(best)->skin, E(best)->vr_charred, how));
		// VR_Burn_TestFlamesOff(best);
		qc::VR_Burn_TestFlamesOff(best);
		// return;
		return;
	}
	// if(!VR_Burn_Can(best))
	t4 = qc::VR_Burn_Can(best);
	if (!QI(t4))
	{
		// VR_Prop_Metal(best) ? "an explosive box (metal)" : best.classname, best.health));
		t4 = qc::VR_Prop_Metal(best) != 0.0f;
		if (QI(t4))
		{
			ternary_77590 = QSTR(58584, "an explosive box (metal)");
		}
		else
		{
			ternary_77590 = E(best)->classname.id ();
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58583, "burning: test %g: %s can't burn (health %g)\n"), ask, ternary_77590, E(best)->health));
		// return;
		return;
	}
	// vector mid = (best.absmin + best.absmax) * 0.5;
	mid = (E(best)->absmin + E(best)->absmax) * 0.5f;
	// vector at = mid + normalize(p.origin - mid) * 64;
	v0 = qbi::normalize(E(p)->origin - mid) * 64.0f;
	at = mid + v0;
	// at_z = mid_z + (best.health > 0 ? (best.absmax_z - mid_z) * 0.3 : 0);
	if (E(best)->health > 0.0f)
	{
		ternary_77597 = (E(best)->absmax.z - mid.z) * 0.300000012f;
	}
	else
	{
		ternary_77597 = 0.0f;
	}
	at.z = mid.z + ternary_77597;
	// at = VR_Burn_OnBody(best, at);
	at = qc::VR_Burn_OnBody(best, at);
	// dprint(sprintf("burning: test %g on %s (health %g, corpse %g)\n", ask, best.classname, best.health, best.vr_corpse));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58585, "burning: test %g on %s (health %g, corpse %g)\n"), ask, E(best)->classname.bits (), E(best)->health, E(best)->vr_corpse));
	// VR_Burn_Ignite(best, p, at, mid - p.origin, ask == 2 ? VR_BURN_NAIL : (ask == 3 ? VR_BURN_TOUCH : VR_BURN_BLOW));
	v0 = mid - E(p)->origin;
	if (ask == 2.0f)
	{
		ternary_77598 = G->VR_ATT_DAGGER_;
	}
	else
	{
		if (ask == 3.0f)
		{
			ternary_77599 = G->TRUE_;
		}
		else
		{
			ternary_77599 = G->cVR_OffHand;
		}
		ternary_77598 = ternary_77599;
	}
	qc::VR_Burn_Ignite(best, p, at, v0, ternary_77598);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Burn_TestPieces ()
{
	float *const qg = qcvm->globals;
	qc::VR_Burn_TestPieces ();
	QCPP_DONEG();
}
void VR_Burn_TestCrate ()
{
	float *const qg = qcvm->globals;
	qc::VR_Burn_TestCrate (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Burn_TestFlamesOff ()
{
	float *const qg = qcvm->globals;
	qc::VR_Burn_TestFlamesOff (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Burn_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Burn_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
