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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Burn_TestPieces = 3948;
constexpr int VR_Burn_TestCrate = 3949;
constexpr int VR_Burn_TestFlamesOff = 3950;
constexpr int VR_Burn_TestFrame = 3951;
constexpr int lavaspike_touch = 7397;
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
	float n = 0.0f;
	float charred = 0.0f;
	float burning = 0.0f;
	// pieces with another piece or a crate within Pieces Catch Within (their boxes)
	float near_ = 0.0f;
	float gap = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_piece_gap));
	int e = bi::find (G->world, fld::classname, qstr::vr_crate_piece).ofs ();
	while (frame.turn () && e)
	{
		if (qc::VR_CratePiece_Is (Ent (e)) != 0.0f)
		{
			n = n + 1.0f;
			charred = charred + (E (e)->vr_charred != 0.0f ? 1.0f : 0.0f);
			burning = burning + (E (e)->burn_fire != G->world ? 1.0f : 0.0f);
			RadiusList inRange ((E (e)->absmin + E (e)->absmax) * 0.5f, 128.0f);
			int o = inRange.next ();
			while (frame.turn () && o)
			{
				float t0 = o != e && qc::VR_Burn_Wood (Ent (o));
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
					t1 = E (o)->absmin.z <= (E (e)->absmax.z + gap);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (o)->absmax.z >= (E (e)->absmin.z - gap);
				}
				if (t0 && t1)
				{
					near_ = near_ + 1.0f;
					break;
				}
				o = inRange.next ();
			}
		}
		e = bi::find (Ent (e), fld::classname, qstr::vr_crate_piece).ofs ();
	}
	bi::dprint (bi::sprintf (qstr::burning_test_10_g_pieces_g, n, charred, burning, near_, gap));
}

// vr_burning_test.qc:42
void VR_Burn_TestCrate (Ent p, float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestCrate);
	int best = G->world.ofs ();
	float bestd = 100000.0f;
	RadiusList inRange (E (p)->origin, 1024.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		if (qc::VR_Crate_Is (Ent (e)) && E (e)->takedamage && (qbi::vlen (E (e)->origin - E (p)->origin) < bestd))
		{
			best = e;
			bestd = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		e = inRange.next ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (qstr::burning_test_no_crate_near_nl);
		return;
	}
	if (xAsk == 17.0f)
	{
		bi::dprint (bi::sprintf (qstr::burning_test_17_s_knocked_nl, E (best)->classname.bits ()));
		// (a blow it holds out against: VR_Crate_Pain's sound)
		qc::T_Damage (Ent (best), p, p, 5.0f);
		return;
	}
	if (xAsk == 8.0f)
	{
		bi::dprint (bi::sprintf (qstr::burning_test_8_s_smashed_nl, E (best)->classname.bits ()));
		qc::T_Damage (Ent (best), p, p, E (best)->health + 1000.0f);
		return;
	}
	if (E (best)->burn_fire == G->world)
	{
		glm::vec3 mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
		QSETV (OFS_RETURN, qc::VR_Burn_OnBody (Ent (best), mid + (qbi::normalize (E (p)->origin - mid) * 64.0f)));
		qc::VR_Burn_Ignite (Ent (best), p, QV (OFS_RETURN), mid - E (p)->origin, qk::VR_BURN_BLOW);
	}
	if (E (best)->burn_fire != G->world)
	{
		// (burnt through at its next think: VR_Burn_Think)
		E (best)->burn_fire.set (&qfields::burn_end, G->time);
		bi::dprint (bi::sprintf (qstr::burning_test_9_s_burns_through, E (best)->classname.bits ()));
	}
}

// vr_burning_test.qc:87
void VR_Burn_TestFlamesOff (Ent v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestFlamesOff);
	float ternary;
	int f = E (v)->burn_fire.ofs ();
	if (f == G->world.ofs ())
	{
		return;
	}
	int list = qstr::empty.id ();
	float most = 0.0f;
	float n = 0.0f;
	int how = qstr::model.id ();
	int fl = E (f)->burn_flames.ofs ();
	while (frame.turn () && (fl != G->world.ofs ()))
	{
		float d = -1.0f;
		if (qc::VR_Burn_OnYourBody (v, E (fl)->origin) != 0.0f)
		{
			d = qbi::vlen (E (fl)->origin - G->vr_burn_yat);
			how = qstr::body_shapes.id ();
		}
		else
		{
			glm::vec3 an = bi::modelanchor (v, E (fl)->origin);
			if (an.x < 0.0f)
			{
				ternary = -1.0f;
			}
			else
			{
				ternary = G->trace_plane_dist;
			}
			d = ternary;
		}
		bi::sprintf (qstr::n1f, d);
		list = bi::strcat (Str (list), Str (QI (F (OFS_RETURN)))).id ();
		most = qbi::max_ (most, d);
		n = n + 1.0f;
		fl = E (fl)->burn_next.ofs ();
	}
	bi::dprint (bi::sprintf (qstr::burning_flames_off_the_surface_s, how, n, list, most));
}

// vr_burning_test.qc:120
void VR_Burn_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TestFrame);
	float t4;
	int nl;
	float ask = qbi::cvar_hget (G->cvarh_vr_burn_test);
	if (!QI (ask))
	{
		return;
	}
	bi::cvar_set (qstr::vr_burn_test, qstr::n0);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (ask == 13.0f)
	{
		bi::makevectors (E (p)->angles);
		glm::vec3 hit = (E (p)->origin + (G->v_forward * 20.0f)) + glm::vec3 (0.0f, 0.0f, 12.0f);
		bi::dprint (bi::sprintf (qstr::burning_test_13_you_set_on, hit));
		// (not by you: your own fire never lights you)
		qc::VR_Burn_Ignite (Ent (p), G->world, hit, G->v_forward * -1.0f, qk::VR_BURN_NAIL);
		return;
	}
	if (ask == 16.0f)
	{
		int mo = bi::spawn ().ofs ();
		Ent (mo).set (&qfields::classname, qstr::vr_burn_test_shooter);
		Ent (mo).set (&qfields::flags, qk::FL_MONSTER);
		bi::makevectors (E (p)->angles);
		glm::vec3 from16 = (E (p)->origin + (G->v_forward * 48.0f)) + glm::vec3 (0.0f, 0.0f, 12.0f);
		float before16 = E (p)->burn_fire != G->world;
		int os16 = G->self.ofs ();
		int oo16 = G->other.ofs ();
		G->self = Ent (mo);
		QSETV (OFS_RETURN, qbi::normalize ((E (p)->origin + glm::vec3 (0.0f, 0.0f, 12.0f)) - from16));
		int n16 = qc::launch_spike (from16, QV (OFS_RETURN)).ofs ();
		Ent (n16).set (&qfields::classname, qstr::lava_spike);
		Ent (n16).set (&qfields::touch, game::Fn (fnum::lavaspike_touch));
		G->self = Ent (n16);
		G->other = Ent (p);
		qc::lavaspike_touch ();
		G->self = Ent (os16);
		G->other = Ent (oo16);
		float lit16 = (E (p)->burn_fire != G->world) && QCPP_SEQ (E (E (p)->burn_fire)->classname, qstr::vr_burn) &&
		              (E (E (p)->burn_fire)->enemy.ofs () == p);
		float ok16 = lit16 && (!before16);
		bi::dprint (bi::sprintf (qstr::burning_test_16_a_monster_s,
		                         ok16 != 0.0f ? qstr::pass_you_burn.id () : qstr::fail.id (),
		                         before16));
		return;
	}
	if (ask == 14.0f)
	{
		float yourFlames = 0.0f;
		if (E (p)->burn_fire != G->world)
		{
			yourFlames = E (E (p)->burn_fire)->burn_count;
		}
		bi::dprint (bi::sprintf (qstr::burning_test_14_your_flames_g, yourFlames));
		qc::VR_Burn_TestFlamesOff (Ent (p));
		return;
	}
	if (ask == 5.0f)
	{
		if (!QI (G->vr_have_lava))
		{
			bi::dprint (qstr::burning_lava_nail_test_requires_the);
			return;
		}
		// float wid = VRGetEntWeapon(p, cVR_MainHand);
		float wid = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		if ((wid != WID_NAILGUN) && (wid != WID_SUPER_NAILGUN))
		{
			bi::dprint (qstr::burning_test_5_no_nailgun_in);
			return;
		}
		Ent (p).set (&qfields::ammo_lava_nails, qbi::max_ (E (p)->ammo_lava_nails, 100.0f));
		// VRSetEntWeaponFlags(p, cVR_MainHand, VRGetEntWeaponFlags(p, cVR_MainHand) | QVR_WPNFLAG_USE_SECONDARY_AMMO);
		qc::VRSetEntWeaponFlags (Ent (p), 1.0f, (float)((int)(E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f)) | 1));
		qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, qc::WeaponIdToBaseClipSize (wid));
		{
			const SelfScope selfScope {Ent (p)};
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		}
		bi::dprint (qstr::burning_test_5_lava_nails_loaded);
		return;
	}
	float t11 = ask == 7.0f;
	if ((ask == 6.0f) || t11)
	{
		int bt = G->world.ofs ();
		float btd = 100000.0f;
		int tt = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
		while (frame.turn () && tt)
		{
			t4 = E (tt)->modelindex;
			t11 = (t4 != 0.0f) && (E (tt)->wt_state == 0.0f || E (tt)->wt_fire > 0.0f);
			t4 = t4 && t11;
			if (QI (t4))
			{
				QSETV (OFS_RETURN, qc::VR_WallTorch_Head (Ent (tt)));
				t11 = qbi::vlen (QV (OFS_RETURN) - E (p)->origin) < btd;
			}
			if (t4 && t11)
			{
				bt = tt;
				QSETV (OFS_RETURN, qc::VR_WallTorch_Head (Ent (tt)));
				btd = qbi::vlen (QV (OFS_RETURN) - E (p)->origin);
			}
			tt = bi::find (Ent (tt), fld::classname, qstr::light_torch_small_walltorch).ofs ();
		}
		if (bt == G->world.ofs ())
		{
			bi::dprint (qstr::burning_test_6_no_lit_torch);
			return;
		}
		glm::vec3 flame = qc::VR_WallTorch_Head (Ent (bt)) + glm::vec3 (0.0f, 0.0f, 8.0f);
		if (ask == 7.0f)
		{
			bi::dprint (bi::sprintf (qstr::burning_test_7_the_nearest_lit,
			                         flame,
			                         E (bt)->carry_player != G->world
			                             ? qstr::held.id ()
			                             : (E (bt)->wt_state == 0.0f ? qstr::on_its_wall.id () : qstr::lying.id ())));
			return;
		}
		glm::vec3 way = qbi::normalize (flame - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)));
		{
			const SelfScope selfScope2 {Ent (p)};
			qc::launch_spike (flame - (way * 48.0f), way);
		}
		bi::dprint (bi::sprintf (qstr::burning_test_6_a_nail_at, flame));
		return;
	}
	if (ask == 12.0f)
	{
		float bi = -1.0f;
		float bd = 100000.0f;
		float i = 0.0f;
		while (frame.turn () && (i < G->vr_fire_spots))
		{
			glm::vec3 so = qcpp_slotv (qg, game::at (G->vr_fire_spot, (i * 3.0f) / 3.0f));
			if (qbi::vlen (so - E (p)->origin) < bd)
			{
				bd = qbi::vlen (so - E (p)->origin);
				bi = i;
			}
			i = i + 1.0f;
		}
		if (bi < 0.0f)
		{
			bi::dprint (qstr::burning_test_12_no_map_flame);
			return;
		}
		glm::vec3 fo = qcpp_slotv (qg, game::at (G->vr_fire_spot, (bi * 3.0f) / 3.0f));
		float fk = (F (OFS_RETURN) = game::at (G->vr_fire_spot_large, bi));
		qc::VR_Burn_FireVolume (fk);
		glm::vec3 fm = fo + ((G->vr_fv_lo + G->vr_fv_hi) * 0.5f);
		glm::vec3 fway = fm - E (p)->origin;
		fway.z = 0.0f;
		fway = qbi::normalize (fway);
		bi::traceline (fm, fm - (fway * 64.0f), 1.0f, Ent (p));
		float back = qbi::max_ (8.0f, qbi::vlen (G->trace_endpos - fm) - 4.0f);
		{
			const SelfScope selfScope3 {Ent (p)};
			qc::launch_spike (fm - (fway * back), fway);
		}
		bi::dprint (bi::sprintf (qstr::burning_test_12_a_nail_at, fk, fm, bd, back));
		return;
	}
	if (ask == 15.0f)
	{
		int m13 = G->world.ofs ();
		float d13 = 100000.0f;
		int e13 = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
		while (frame.turn () && e13)
		{
			t4 = E (e13)->modelindex;
			t11 = (t4 != 0.0f) && !E (e13)->vr_gib;
			t4 = t4 && t11;
			if (QI (t4))
			{
				t11 = qbi::vlen (E (e13)->origin - E (p)->origin) < d13;
			}
			if (t4 && t11)
			{
				d13 = qbi::vlen (E (e13)->origin - E (p)->origin);
				m13 = e13;
			}
			e13 = bi::findflags (Ent (e13), fld::flags, qk::FL_MONSTER).ofs ();
		}
		glm::vec3 f13 = glm::vec3 (0.0f, 0.0f, 0.0f);
		float fd13 = 100000.0f;
		float k13 = -1.0f;
		float i13 = 0.0f;
		while (frame.turn () && (i13 < G->vr_fire_spots))
		{
			glm::vec3 s13 = qcpp_slotv (qg, game::at (G->vr_fire_spot, (i13 * 3.0f) / 3.0f));
			float sk13 = (F (OFS_RETURN) = game::at (G->vr_fire_spot_large, i13));
			t4 = sk13 != 3.0f;
			if (QI (t4))
			{
				t11 = qbi::vlen (s13 - E (p)->origin) < fd13;
			}
			if (t4 && t11)
			{
				fd13 = qbi::vlen (s13 - E (p)->origin);
				f13 = s13;
				k13 = sk13;
			}
			i13 = i13 + 1.0f;
		}
		int t13 = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
		while (frame.turn () && t13)
		{
			if (E (t13)->wt_state == 0.0f && E (t13)->wt_fire > 0.0f && E (t13)->modelindex &&
			    (qbi::vlen (E (t13)->origin - E (p)->origin) < fd13))
			{
				fd13 = qbi::vlen (E (t13)->origin - E (p)->origin);
				f13 = E (t13)->origin;
				k13 = 2.0f;
			}
			t13 = bi::find (Ent (t13), fld::classname, qstr::light_torch_small_walltorch).ofs ();
		}
		if ((m13 == G->world.ofs ()) || (k13 < 0.0f))
		{
			bi::dprint (bi::sprintf (qstr::burning_test_15_monster_s_flame, E (m13)->classname.bits (), k13));
			return;
		}
		glm::vec3 w13 = E (p)->origin - f13;
		w13.z = 0.0f;
		w13 = qbi::normalize (w13);
		float half13 = qbi::max_ (E (m13)->maxs.x, E (m13)->maxs.y);
		glm::vec3 o13 = f13 + (w13 * (half13 - 1.0f));
		o13.z = ((f13.z + 6.0f) - E (m13)->mins.z) - ((E (m13)->maxs.z - E (m13)->mins.z) * 0.5f);
		bi::setorigin (Ent (m13), o13);
		if (E (m13)->health > 0.0f)
		{
			Ent (m13).set (&qfields::enemy, Ent (p));
		}
		int ternary_77569 = bi::isragdoll (Ent (m13)) != 0.0f ? qstr::a_ragdoll.id () : qstr::empty.id ();
		bi::dprint (
		    bi::sprintf (qstr::burning_test_15_s_health_g, E (m13)->classname.bits (), E (m13)->health, ternary_77569, k13, f13));
		return;
	}
	if ((ask == 8.0f) || (ask == 9.0f) || (ask == 17.0f))
	{
		qc::VR_Burn_TestCrate (Ent (p), ask);
		return;
	}
	if (ask == 10.0f)
	{
		qc::VR_Burn_TestPieces ();
		return;
	}
	if (ask == 11.0f)
	{
		if (!QI (G->vr_have_lava))
		{
			bi::dprint (qstr::burning_lava_nail_test_requires_the);
			return;
		}
		int np = G->world.ofs ();
		float npd = 100000.0f;
		int q = bi::find (G->world, fld::classname, qstr::vr_crate_piece).ofs ();
		while (frame.turn () && q)
		{
			if (qc::VR_CratePiece_Is (Ent (q)) && (qbi::vlen (E (q)->origin - E (p)->origin) < npd))
			{
				np = q;
				npd = qbi::vlen (E (q)->origin - E (p)->origin);
			}
			q = bi::find (Ent (q), fld::classname, qstr::vr_crate_piece).ofs ();
		}
		if (np == G->world.ofs ())
		{
			bi::dprint (qstr::burning_test_11_no_piece_near);
			return;
		}
		glm::vec3 pm = (E (np)->absmin + E (np)->absmax) * 0.5f;
		glm::vec3 from = (pm + glm::vec3 (0.0f, 0.0f, 40.0f)) + (qbi::normalize (E (p)->origin - pm) * 20.0f);
		{
			const SelfScope selfScope4 {Ent (p)};
			QSETV (OFS_RETURN, qbi::normalize (pm - from));
			nl = qc::launch_spike (from, QV (OFS_RETURN)).ofs ();
		}
		Ent (nl).set (&qfields::classname, qstr::lava_spike);
		Ent (nl).set (&qfields::touch, game::Fn (fnum::lavaspike_touch));
		bi::setmodel (Ent (nl), qstr::progs_lspike_mdl);
		bi::setsize (Ent (nl), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		bi::dprint (bi::sprintf (qstr::burning_test_11_a_lava_nail, pm, E (np)->vr_charred));
		return;
	}
	int best = G->world.ofs ();
	float bestd = 100000.0f;
	RadiusList inRange (E (p)->origin, 1024.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		t4 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (!(t4 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Burn_Wood (Ent (e));
		}
		float cand = (t4 || F (OFS_RETURN)) || qc::VR_Prop_Metal (Ent (e));
		// (an explosive box's origin is its corner)
		glm::vec3 emid = (E (e)->absmin + E (e)->absmax) * 0.5f;
		if (((e != p) && cand) && E (e)->modelindex && (qbi::vlen (emid - E (p)->origin) < bestd))
		{
			best = e;
			bestd = qbi::vlen (emid - E (p)->origin);
		}
		e = inRange.next ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (qstr::burning_test_no_monster_or_corpse);
		return;
	}
	if (ask == 4.0f)
	{
		int f = E (best)->burn_fire.ofs ();
		int how = qstr::not_burning.id ();
		if (f != G->world.ofs ())
		{
			how = bi::sprintf (qstr::g_flames_1f_s_left, E (f)->burn_count, E (f)->burn_end - G->time).id ();
		}
		bi::dprint (bi::sprintf (qstr::burning_s_at_v_health_g,
		                         E (best)->classname.bits (),
		                         E (best)->origin,
		                         E (best)->health,
		                         E (best)->vr_corpse,
		                         E (best)->skin,
		                         E (best)->vr_charred,
		                         how));
		qc::VR_Burn_TestFlamesOff (Ent (best));
		return;
	}
	if (!QI (qc::VR_Burn_Can (Ent (best))))
	{
		int ternary_77590 = qc::VR_Prop_Metal (Ent (best)) != 0.0f ? qstr::an_explosive_box_metal.id ()
		                                                           : E (best)->classname.id ();
		bi::dprint (bi::sprintf (qstr::burning_test_g_s_can_t, ask, ternary_77590, E (best)->health));
		return;
	}
	glm::vec3 mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
	glm::vec3 at = mid + (qbi::normalize (E (p)->origin - mid) * 64.0f);
	at.z = mid.z + (E (best)->health > 0.0f ? (E (best)->absmax.z - mid.z) * 0.300000012f : 0.0f);
	at = qc::VR_Burn_OnBody (Ent (best), at);
	bi::dprint (
	    bi::sprintf (qstr::burning_test_g_on_s_health, ask, E (best)->classname.bits (), E (best)->health, E (best)->vr_corpse));
	glm::vec3 v0 = mid - E (p)->origin;
	qc::VR_Burn_Ignite (Ent (best),
	                    Ent (p),
	                    at,
	                    v0,
	                    ask == 2.0f ? qk::VR_BURN_NAIL : (ask == 3.0f ? qk::VR_BURN_TOUCH : qk::VR_BURN_BLOW));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
