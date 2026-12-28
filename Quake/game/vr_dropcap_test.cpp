// vr_dropcap_test.cpp -- the game code of QuakeC's vr_dropcap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_dropcap_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DropCapTest_Count = 4069;
constexpr int VR_DropCapTest_Think = 4070;
constexpr int VR_DropCapTest_Frame = 4071;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dctest_grunts_g_the_most_lying {58914}; // "dctest: grunts %g, the most lying at a tick %g (cap %g), ..."
constexpr game::StrImm dctest_lying_g_the_most_g {58911}; // "dctest: lying %g (the most %g), oldest made at %.2f, newe..."
constexpr game::StrImm dctest_no_player_or_already_running {58917}; // "dctest: no player, or already running\n"
constexpr game::StrImm dctest_others_s_s_s_a {58921}; // "dctest: others %s %s %s, a chainsaw thrown up\n"
constexpr game::StrImm dctest_s_nl {58916}; // "dctest: %s\n"
constexpr game::StrImm dctest_the_thrown_chainsaw_went_at {58912}; // "dctest: the thrown chainsaw went at %.2f (its speed %.0f ..."
constexpr game::StrImm dctest_took_one_hands_g_g {58913}; // "dctest: took one: hands %g %g\n"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm the_thrown_chainsaw_went_in_flight {58915}; // "the thrown chainsaw went in flight %g\n"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_dropcap_test {51941}; // "vr_dropcap_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_dropcap_test.qc:26
float VR_DropCapTest_Count (float xPrint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropCapTest_Count);
	float n, oldest, newest;
	int e;
	// float n = 0;
	n = 0.0f;
	// float oldest = 1000000;
	oldest = 1000000.0f;
	// float newest = -1000000;
	newest = -1000000.0f;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_EnemyWeapons_Counted(e))
		if (qc::VR_EnemyWeapons_Counted (Ent (e)) != 0.0f)
		{
			// n = n + 1;
			n = n + 1.0f;
			// oldest = min(oldest, e.vr_drop_born);
			oldest = qbi::min_ (oldest, E (e)->vr_drop_born);
			// newest = max(newest, e.vr_drop_born);
			newest = qbi::max_ (newest, E (e)->vr_drop_born);
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// if(xPrint)
	if (xPrint != 0.0f)
	{
		// cvar_hget(cvarh_vr_enemy_weapon_drop_max), oldest, newest, time));
		bi::dprint (bi::sprintf (qstr::dctest_lying_g_the_most_g,
		                         n,
		                         qbi::cvar_hget (G->cvarh_vr_enemy_weapon_drop_max),
		                         oldest,
		                         newest,
		                         G->time));
	}
	// return n;
	return n;
}

// vr_dropcap_test.qc:48
void VR_DropCapTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropCapTest_Think);
	float k, others, held, most, t0, t3;
	int p, m, w, g_, t1;
	glm::vec3 at, v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 277637);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// vr_dct_maxseen = max(vr_dct_maxseen, VR_DropCapTest_Count(FALSE));
	F (OFS_RETURN) = qc::VR_DropCapTest_Count (0.0f);
	G->vr_dct_maxseen = qbi::max_ (G->vr_dct_maxseen, F (OFS_RETURN));
	// if(vr_dct_flyer)
	if (G->vr_dct_flyer)
	{
		// if(vr_dct_flyer.vr_drop_fade && vr_dct_lastspeed > VR_DROPCAP_FLYING && vr_dct_flyer.vr_drop_fade > time - 0.1)
		if (E (G->vr_dct_flyer)->vr_drop_fade && (G->vr_dct_lastspeed > qk::VR_DROPCAP_FLYING) &&
		    (E (G->vr_dct_flyer)->vr_drop_fade > (G->time - 0.100000001f)))
		{
			// vr_dct_flyfaded = 1;
			G->vr_dct_flyfaded = 1.0f;
		}
		// if(vr_dct_flyer.classname != "thrown_weapon" || vr_dct_flyer.vr_drop_fade)
		if (QCPP_SNE (E (G->vr_dct_flyer)->classname, qstr::thrown_weapon) || E (G->vr_dct_flyer)->vr_drop_fade)
		{
			// dprint(sprintf("dctest: the thrown chainsaw went at %.2f (its speed %.0f just before)\n", time, vr_dct_lastspeed));
			bi::dprint (bi::sprintf (qstr::dctest_the_thrown_chainsaw_went_at, G->time, G->vr_dct_lastspeed));
			// vr_dct_flyer = world;
			G->vr_dct_flyer = G->world;
			// else
			// vr_dct_lastspeed = vlen(vr_dct_flyer.velocity);
		}
		else
		{
			G->vr_dct_lastspeed = qbi::vlen (E (G->vr_dct_flyer)->velocity);
			// for(entity m = find(world, classname, "monster_army"); m; m = find(m, classname, "monster_army"))
		}
	}
	m = bi::find (G->world, fld::classname, qstr::monster_army).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if(m.health > 0 && m.takedamage && (m.flags & FL_MONSTER))
		if ((E (m)->health > 0.0f) && E (m)->takedamage && (float)((int)E (m)->flags & (int)qk::FL_MONSTER))
		{
			// T_Damage(m, p, p, m.health + 1);
			qc::T_Damage (Ent (m), Ent (p), Ent (p), E (m)->health + 1.0f);
		}
		// }
		m = bi::find (Ent (m), fld::classname, qstr::monster_army).ofs ();
	}
	// if(!vr_dct_tookone && find(world, classname, "thrown_weapon"))
	t0 = !G->vr_dct_tookone;
	if (QI (t0))
	{
		bi::find (G->world, fld::classname, qstr::thrown_weapon);
	}
	if (t0 && F (OFS_RETURN))
	{
		// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
		w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!w)
				break;
			// if(w.weapon == WID_GRUNTGUN && vlen(w.velocity) < 5 && !vr_dct_tookone)
			if ((E (w)->weapon == WID_GRUNTGUN) && (qbi::vlen (E (w)->velocity) < 5.0f) && !G->vr_dct_tookone)
			{
				// entity runner = self;
				// self = p;
				{
					const SelfScope selfScope {Ent (p)};
					// VR_EnemyGuns_TakeNearest();
					qc::VR_EnemyGuns_TakeNearest ();
					// self = runner;
				}
				// vr_dct_tookone = 1;
				G->vr_dct_tookone = 1.0f;
				// dprint(sprintf("dctest: took one: hands %g %g\n", VRGetEntWeapon(p, cVR_MainHand), VRGetEntWeapon(p, cVR_OffHand)));
				bi::dprint (bi::sprintf (qstr::dctest_took_one_hands_g_g,
				                         E (p)->weapon + (E (p)->weapon2 * 0.0f),
				                         (E (p)->weapon * 0.0f) + E (p)->weapon2));
			}
			// }
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
	}
	// if(vr_dct_made < vr_dct_total)
	if (G->vr_dct_made < G->vr_dct_total)
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		// float k = vr_dct_made;
		k = G->vr_dct_made;
		// vector at = p.origin + v_forward * (140 + 40 * (k - 3 * floor(k / 3))) + v_right * (-60 + 40 * (floor(k / 3) - 4 * floor(k / 12)));
		v0 = E (p)->origin;
		v0 = v0 + (G->v_forward * (140.0f + (40.0f * (k - (3.0f * qbi::floor (k / 3.0f))))));
		at = v0 + (G->v_right * (-60.0f + (40.0f * (qbi::floor (k / 3.0f) - (4.0f * qbi::floor (k / 12.0f))))));
		// entity g = spawn();
		g_ = bi::spawn ().ofs ();
		// setorigin(g, at);
		bi::setorigin (Ent (g_), at);
		// g.angles_y = p.v_viewangle_y + 180;
		QSETF (g_, fld::angles_y, 277785, E (p)->v_viewangle.y + 180.0f);
		// entity runner2 = self;
		// self = g;
		{
			const SelfScope selfScope2 {Ent (g_)};
			// VR_EnemyDispenser_Spawn(0);
			qc::VR_EnemyDispenser_Spawn (0.0f);
			// self = runner2;
		}
		// vr_dct_made = vr_dct_made + 1;
		G->vr_dct_made = G->vr_dct_made + 1.0f;
		// return;
		return;
	}
	// if(!vr_dct_done)
	if (!QI (G->vr_dct_done))
	{
		// vr_dct_done = time + 4; // (the last ones' deaths and drops, settled)
		G->vr_dct_done = G->time + 4.0f;
		// return;
		return;
	}
	// if(time < vr_dct_done)
	if (G->time < G->vr_dct_done)
	{
		// return;
		return;
	}
	// float others = (vr_dct_other1.classname == "thrown_weapon") + (vr_dct_other2.classname == "thrown_weapon") +
	t3 = QCPP_SEQ (E (G->vr_dct_other1)->classname, qstr::thrown_weapon) +
	     QCPP_SEQ (E (G->vr_dct_other2)->classname, qstr::thrown_weapon);
	// (vr_dct_other3.classname == "thrown_weapon");
	others = t3 + QCPP_SEQ (E (G->vr_dct_other3)->classname, qstr::thrown_weapon);
	// float held = VRGetEntWeapon(p, cVR_MainHand) == WID_GRUNTGUN || VRGetEntWeapon(p, cVR_OffHand) == WID_GRUNTGUN;
	held = ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == WID_GRUNTGUN) ||
	       (((E (p)->weapon * 0.0f) + E (p)->weapon2) == WID_GRUNTGUN);
	// float most = cvar_hget(cvarh_vr_enemy_weapon_drop_max);
	most = qbi::cvar_hget (G->cvarh_vr_enemy_weapon_drop_max);
	// vr_dct_made, vr_dct_maxseen, most, others, held));
	bi::dprint (bi::sprintf (qstr::dctest_grunts_g_the_most_lying, G->vr_dct_made, G->vr_dct_maxseen, most, others, held));
	// dprint(sprintf("the thrown chainsaw went in flight %g\n", vr_dct_flyfaded));
	bi::dprint (bi::sprintf (qstr::the_thrown_chainsaw_went_in_flight, G->vr_dct_flyfaded));
	// VR_DropCapTest_Count(TRUE);
	qc::VR_DropCapTest_Count (1.0f);
	// dprint(sprintf("dctest: %s\n", ((most <= 0 || vr_dct_maxseen <= most) && others == 3 && held && !vr_dct_flyfaded) ?
	// "PASS" : "FAIL"));
	bi::dprint (
	    bi::sprintf (qstr::dctest_s_nl,
	                 (((most <= 0.0f) || (G->vr_dct_maxseen <= most)) && (others == 3.0f)) && held && (!G->vr_dct_flyfaded)
	                     ? qstr::pass.id ()
	                     : qstr::fail.id ()));
	// remove(self);
	bi::remove (G->self);
	// vr_dct_runner = world;
	G->vr_dct_runner = G->world;
	// };
}

// vr_dropcap_test.qc:140
void VR_DropCapTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropCapTest_Frame);
	int t90, t91, t92, t93;
	float request;
	int p;
	glm::vec3 ahead;
	// float request = cvar_hget(cvarh_vr_dropcap_test);
	request = qbi::cvar_hget (G->cvarh_vr_dropcap_test);
	// if(!request)
	if (!QI (request))
	{
		// return;
		return;
	}
	// cvar_set("vr_dropcap_test", "0");
	bi::cvar_set (qstr::vr_dropcap_test, qstr::n0);
	// if(request == 2)
	if (request == 2.0f)
	{
		// VR_DropCapTest_Count(TRUE);
		qc::VR_DropCapTest_Count (1.0f);
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!p || vr_dct_runner)
	if (QCPP_ENOT (p) || G->vr_dct_runner.bits ())
	{
		// dprint("dctest: no player, or already running\n");
		bi::dprint (qstr::dctest_no_player_or_already_running);
		// return;
		return;
	}
	// makevectors('0 1 0' * p.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	// vector ahead = p.origin + v_forward * 100;
	ahead = E (p)->origin + (G->v_forward * 100.0f);
	// vr_dct_other1 = CreateThrownWeapon(p, WID_SHOTGUN, 0, WeaponInst_New(0), ahead + v_right * 30, '0 0 0', '0 0 0',
	t90 = qc::WeaponInst_New (0.0f).ofs ();
	// '0 0 0', FALSE, FALSE, 0);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	G->vr_dct_other1 = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            4.0f,
	            0.0f,
	            QF (t90),
	            ahead + (G->v_right * 30.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// vr_dct_other2 = CreateThrownWeapon(p, WID_NAILGUN, 0, WeaponInst_New(0), ahead, '0 0 0', '0 0 0', '0 0 0', FALSE,
	t91 = qc::WeaponInst_New (0.0f).ofs ();
	// FALSE, 0);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	G->vr_dct_other2 = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            6.0f,
	            0.0f,
	            QF (t91),
	            ahead,
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// vr_dct_other3 = CreateThrownWeapon(p, WID_LASER_CANNON, 0, WeaponInst_New(0), ahead - v_right * 30, '0 0 0', '0 0 0',
	t92 = qc::WeaponInst_New (0.0f).ofs ();
	// '0 0 0', FALSE, FALSE, 0);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	G->vr_dct_other3 = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            12.0f,
	            0.0f,
	            QF (t92),
	            ahead - (G->v_right * 30.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// vr_dct_flyer = CreateThrownWeapon(p, WID_CHAINSAW, 0, WeaponInst_New(50), ahead + '0 0 40', '0 0 0', '0 0 900',
	t93 = qc::WeaponInst_New (50.0f).ofs ();
	// '0 0 0', FALSE, FALSE, 0);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	G->vr_dct_flyer = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            14.0f,
	            0.0f,
	            QF (t93),
	            ahead + glm::vec3 (0.0f, 0.0f, 40.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 900.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// vr_dct_flyer.weaponinst.vr_enemy_drop = 1; // (as an ogre's)
	Ent (E (G->vr_dct_flyer)->weaponinst).set (&qfields::vr_enemy_drop, 1.0f);
	// vr_dct_flyer.vr_drop_born = -1; // (the oldest of all)
	G->vr_dct_flyer.set (&qfields::vr_drop_born, -1.0f);
	// VR_EnemyWeapons_MakeRoom(vr_dct_flyer); // (counted from now: as an ogre's drop would be)
	qc::VR_EnemyWeapons_MakeRoom (G->vr_dct_flyer);
	// vr_dct_lastspeed = 900;
	G->vr_dct_lastspeed = 900.0f;
	// vr_dct_other3.netname));
	bi::dprint (bi::sprintf (qstr::dctest_others_s_s_s_a,
	                         E (G->vr_dct_other1)->netname.bits (),
	                         E (G->vr_dct_other2)->netname.bits (),
	                         E (G->vr_dct_other3)->netname.bits ()));
	// vr_dct_made = 0;
	G->vr_dct_made = 0.0f;
	// vr_dct_total = cvar_hget(cvarh_vr_dropcap_test_n);
	G->vr_dct_total = qbi::cvar_hget (G->cvarh_vr_dropcap_test_n);
	// if(vr_dct_total <= 0)
	if (G->vr_dct_total <= 0.0f)
	{
		// vr_dct_total = 60;
		G->vr_dct_total = 60.0f;
	}
	// vr_dct_maxseen = 0;
	G->vr_dct_maxseen = 0.0f;
	// vr_dct_tookone = 0;
	G->vr_dct_tookone = 0.0f;
	// vr_dct_flyfaded = 0;
	G->vr_dct_flyfaded = 0.0f;
	// vr_dct_done = 0;
	G->vr_dct_done = 0.0f;
	// vr_dct_runner = spawn();
	G->vr_dct_runner = Ent (bi::spawn ().ofs ());
	// vr_dct_runner.classname = "vr_dropcap_test";
	G->vr_dct_runner.set (&qfields::classname, qstr::vr_dropcap_test);
	// vr_dct_runner.think = VR_DropCapTest_Think;
	G->vr_dct_runner.set (&qfields::think, game::Fn (fnum::VR_DropCapTest_Think));
	// vr_dct_runner.nextthink = time + 0.1;
	G->vr_dct_runner.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
