// vr_ad_shots_test.cpp -- the game code of QuakeC's vr_ad_shots_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "projectile_speeds.h"
#include "decls/vr_ad.h"
#include "decls/ad_ai.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/weapons.h"
#include "gview/vr_ad_shots_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_ShotsPain = 19758;
constexpr int AD_ShotsReport = 19759;
constexpr int AD_ShotsFire = 19760;
constexpr int AD_ShotsTest = 19761;
constexpr int AD_PelletMat_Step = 19762;
constexpr int AD_PelletMatTest = 19763;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int vr_crate = 1604;
constexpr int VR_RifleLaser_Touch = 3545;
constexpr int monster_army = 6104;
constexpr int ad_monster_army = 12708;
constexpr int VR_AD_RocketBoom = 19473;
constexpr int AD_TestPelletPain = 19534;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm adpellets {70978}; // "adpellets"
constexpr game::StrImm adpellets_s_sparks_g_splinters_g {70976}; // "adpellets: %s: sparks %g, splinters %g, blood on it %g (e..."
constexpr game::StrImm adpellets_target_g_missing_fail_nl {70977}; // "adpellets: target %g missing: FAIL\n"
constexpr game::StrImm adshots_test_fail_no_clear_corpse {70947}; // "adshots-test: FAIL no clear corpse region %g\n"
constexpr game::StrImm adshots_test_flight_mode_g_region {70950}; // "adshots-test: flight mode %g region %g at %v bone %g\n"
constexpr game::StrImm adshots_test_grenade_bat_g_speed {70967}; // "adshots-test: grenade bat %g speed %.1f spent %g\n"
constexpr game::StrImm adshots_test_grenade_grabbed_g_nl {70968}; // "adshots-test: grenade grabbed %g\n"
constexpr game::StrImm adshots_test_grenade_model_s_catch {70965}; // "adshots-test: grenade model %s catch %g force %g rigid %g..."
constexpr game::StrImm adshots_test_mode_g_region_g {70946}; // "adshots-test: mode %g region %g health %g damage %g head ..."
constexpr game::StrImm adshots_test_pellet_movetype_g_shot {70949}; // "adshots-test: pellet movetype %g shot %g pellets %g\n"
constexpr game::StrImm adshots_test_rocket_intercepted_g {70973}; // "adshots-test: rocket intercepted %g callback %g\n"
constexpr game::StrImm adshots_test_rocket_shoot_g_radius {70972}; // "adshots-test: rocket shoot %g radius %.1f damage %g steer..."
constexpr game::StrImm adshots_test_speed_s_player_0f {70961}; // "adshots-test: speed %s player %.0f (AD %g x %.2f) enemy %..."
constexpr game::StrImm adshots_test_speeds_player_0f_enemy {70960}; // "adshots-test: speeds player %.0f enemy %.0f\n"
constexpr game::StrImm adshots_test_trace_model_s_hit {70948}; // "adshots-test: trace model %s hit %s frac %.2f size %v\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm hull_v_fuse_2f_nl {70966}; // " hull %v fuse %.2f\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm rifle_laser {58107}; // "rifle_laser"
constexpr game::StrImm vr_ad_pellet_spread {51132}; // "vr_ad_pellet_spread"
constexpr game::StrImm vr_crate {55168}; // "vr_crate"
constexpr game::StrImm wooden_crate {70975}; // "wooden crate"
constexpr game::StrImm worn_tank {70974}; // "worn tank"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_shots_test.qc:6
void AD_ShotsPain (Ent, float)
{
	const FnFrame frame (fnum::AD_ShotsPain);
}

// vr_ad_shots_test.qc:8
void AD_ShotsReport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShotsReport);
	int g_ = self->enemy.ofs ();
	float t0 = self->dmg - E (g_)->health;
	float t1 = (float)((int)bi::ragdolllimbs (Ent (g_), 2.0f) & (int)2047.0f);
	bi::bprint (bi::sprintf (qstr::adshots_test_mode_g_region_g,
	                         self->weapon,
	                         self->count,
	                         E (g_)->health,
	                         t0,
	                         E (g_)->vr_headless,
	                         t1,
	                         float (E (g_)->vr_gib || E (g_)->ad_gibbed)));
	bi::remove (Ent (g_));
	bi::remove (self);
}

// vr_ad_shots_test.qc:17
void AD_ShotsFire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShotsFire);
	float distance, ternary_77512, found, pass, headClear, ternary_77525, elevation, angle, along, head, limb, oldclass,
	    oldsize, count, ternary_77546, spread, t0, t1;
	int report, p, g_, laser;
	glm::vec3 at, dir, ternary, from, headAt, ternary_77519, away, trial, flight, toHead, v0;
	report = G->self.ofs ();
	p = E (G->self)->owner.ofs ();
	g_ = E (G->self)->enemy.ofs ();
	G->self = Ent (p);
	at = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 12.0f);
	if (E (report)->count == 0.0f)
	{
		qc::VR_Decap_HeadZone (Ent (g_));
		bi::makevectors (E (g_)->angles);
		v0 = E (g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
		t0 = bi::isragdoll (Ent (g_)) != 0.0f;
		if (QI (t0))
		{
			at = bi::ragdollcut (Ent (g_), 6.0f);
		}
	}
	if (E (report)->count == 1.0f)
	{
		at = bi::limbplace (Ent (g_), 5.0f, 3.0f);
	}
	if (E (report)->count == 3.0f)
	{
		at = bi::limbplace (Ent (g_), 8.0f, 3.0f);
	}
	if (E (report)->count == 2.0f)
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3 (-1.0f, 0.0f, 0.0f);
	}
	dir = ternary;
	t0 = bi::isragdoll (Ent (g_));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (report)->count == 2.0f;
	}
	if (t0 && t1)
	{
		at = bi::limbplace (Ent (g_), 1.0f, 3.0f);
	}
	t0 = bi::isragdoll (Ent (g_)) != 0.0f;
	if (QI (t0))
	{
		ternary_77512 = 20.0f;
	}
	else
	{
		ternary_77512 = 64.0f;
	}
	distance = ternary_77512;
	from = at - (dir * distance);
	t0 = bi::isragdoll (Ent (g_)) != 0.0f;
	if (QI (t0))
	{
		v0 = bi::ragdollcut (Ent (g_), 6.0f);
		ternary_77519 = v0;
	}
	else
	{
		ternary_77519 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	headAt = ternary_77519;
	t0 = bi::isragdoll (Ent (g_)) != 0.0f;
	if (QI (t0))
	{
		found = 0.0f;
		pass = 0.0f;
		for (;;)
		{
			frame.loop ();
			t1 = !found;
			if (!((pass < 2.0f) && t1))
				break;
			t0 = pass == 0.0f;
			if (QI (t0))
			{
				t1 = E (report)->count == 1.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = !qbi::cvar_hget (G->cvarh_scratch4);
			}
			if (t0 && t1)
			{
				ternary_77525 = 12.0f;
			}
			else
			{
				ternary_77525 = 0.0f;
			}
			headClear = ternary_77525;
			elevation = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!((elevation < 3.0f) && (!found)))
					break;
				angle = 0.0f;
				for (;;)
				{
					frame.loop ();
					t1 = !found;
					if (!((angle < 16.0f) && t1))
						break;
					bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * angle) * 22.5f);
					away = qbi::normalize (G->v_forward + (glm::vec3 (0.0f, 0.0f, 1.0f) * elevation));
					trial = at + (away * distance);
					flight = qbi::normalize (at - trial);
					// traceline(trial, at + flight * 8, MOVE_HITMODEL | MOVE_HITGIBS, p);
					bi::traceline (trial, at + (flight * 8.0f), 768.0f, Ent (p));
					if ((G->trace_ent.ofs () != g_) || G->trace_startsolid)
					{
					}
					else
					{
						if (headClear > 0.0f)
						{
							toHead = headAt - trial;
							along = qbi::max_ (0.0f, qbi::min_ (qbi::vlen (at - trial), qdot (toHead, flight)));
							// (the head too near its way)
							t0 = qbi::vlen (toHead - (flight * along)) < headClear;
							if (QI (t0))
							{
								goto s640519;
							}
						}
						head = qc::VR_Decap_OnHead (Ent (g_), G->trace_endpos, flight);
						limb = qc::VR_Limb_At (Ent (g_), G->trace_endpos);
						t0 = (E (report)->count == 0.0f) && head;
						if (!QI (t0))
						{
							t1 = (E (report)->count == 1.0f) && (limb == 5.0f);
						}
						t0 = t0 || t1;
						if (!QI (t0))
						{
							t1 = (E (report)->count == 2.0f) && (!head);
							t1 = t1 && (limb < 0.0f);
						}
						if (t0 || t1)
						{
							from = trial;
							dir = flight;
							found = 1.0f;
						}
					}
				s640519:
					angle = angle + 1.0f;
				}
				elevation = elevation + 1.0f;
			}
			pass = pass + 1.0f;
		}
		if (!QI (found))
		{
			bi::bprint (bi::sprintf (qstr::adshots_test_fail_no_clear_corpse, E (report)->count));
		}
		// traceline(from, at + dir * 16, MOVE_HITMODEL | MOVE_HITGIBS, p);
	}
	bi::traceline (from, at + (dir * 16.0f), 768.0f, Ent (p));
	bi::bprint (bi::sprintf (qstr::adshots_test_trace_model_s_hit,
	                         E (g_)->model.bits (),
	                         E (G->trace_ent)->classname.bits (),
	                         G->trace_fraction,
	                         E (g_)->size));
	if (E (report)->weapon < 54.0f)
	{
		G->vr_sgib_blastserial = G->vr_sgib_blastserial + 1.0f;
		oldclass = E (p)->ad_classtype;
		oldsize = G->ad_playerprojsize;
		t0 = qbi::cvar_hget (G->cvarh_scratch4) != 0.0f;
		if (QI (t0))
		{
			Ent (p).set (&qfields::ad_classtype, qk::ad_CT_PLAYER);
			G->ad_playerprojsize = 1.0f;
		}
		count = qbi::cvar_hget (G->cvarh_scratch3);
		if (count > 0.0f)
		{
			// VRGiveEntWeapon(p, cVR_MainHand, count > 6 ? WID_SUPER_SHOTGUN : WID_SHOTGUN, 0, 30);
			if (count > 6.0f)
			{
				ternary_77546 = 5.0f;
			}
			else
			{
				ternary_77546 = 4.0f;
			}
			qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, ternary_77546, 0.0f, 30.0f);
			spread = qbi::cvar_hget (G->cvarh_vr_ad_pellet_spread);
			bi::cvar_set (qstr::vr_ad_pellet_spread, qstr::n0);
			qc::AD_FirePellets (game::self (), qk::cVR_MainHand, count, dir, glm::vec3 (0.0f, 0.0f, 0.0f), from);
			bi::cvar_set (qstr::vr_ad_pellet_spread, Str (QI (bi::ftos (spread).bits ())));
		}
		else
		{
			qc::ad_Launch_Bullet (game::self (), from, dir, qk::ad_CT_PROJ_SG, 1000.0f);
			G->ad_newmis.set (&qfields::vr_ad_shotserial, G->vr_sgib_blastserial);
			G->ad_newmis.set (&qfields::vr_ad_shotweapon, qk::QVR_DECAP_SHOTGUN);
			G->ad_newmis.set (&qfields::vr_ad_shotpellets, 1.0f);
			G->ad_newmis.set (&qfields::vr_ad_shotfrom, from);
			G->ad_newmis.set (&qfields::vr_ad_shothand, qk::cVR_MainHand);
		}
		Ent (p).set (&qfields::ad_classtype, oldclass);
		G->ad_playerprojsize = oldsize;
		bi::bprint (bi::sprintf (qstr::adshots_test_pellet_movetype_g_shot,
		                         E (G->ad_newmis)->movetype,
		                         E (G->ad_newmis)->vr_ad_shotweapon,
		                         E (G->ad_newmis)->vr_ad_shotpellets));
	}
	else
	{
		laser = bi::spawn ().ofs ();
		Ent (laser).set (&qfields::owner, Ent (p));
		Ent (laser).set (&qfields::classname, qstr::rifle_laser);
		Ent (laser).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
		Ent (laser).set (&qfields::solid, qk::SOLID_BBOX);
		Ent (laser).set (&qfields::velocity, dir * 1000.0f);
		Ent (laser).set (&qfields::angles, bi::vectoangles (dir));
		Ent (laser).set (&qfields::vr_laser_damage, 18.0f);
		Ent (laser).set (&qfields::touch, game::Fn (fnum::VR_RifleLaser_Touch));
		Ent (laser).set (&qfields::think, game::Fn (fnum::SUB_Remove));
		Ent (laser).set (&qfields::nextthink, G->time + 1.0f);
		bi::setmodel (Ent (laser), qstr::progs_laser_mdl);
		bi::setsize (Ent (laser), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (Ent (laser), from);
	}
	F (OFS_RETURN) = qc::VR_Limb_At (Ent (g_), at);
	bi::bprint (
	    bi::sprintf (qstr::adshots_test_flight_mode_g_region, E (report)->weapon, E (report)->count, at, F (OFS_RETURN)));
	G->self = Ent (report);
	Ent (report).set (&qfields::think, game::Fn (fnum::AD_ShotsReport));
	Ent (report).set (&qfields::nextthink, G->time + 0.25f);
}

// vr_ad_shots_test.qc:132
void AD_ShotsTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShotsTest);
	const SelfScope selfScope (p);
	if (request <= 57.0f)
	{
		float ad = (request == 50.0f) || (request == 51.0f) || (request == 54.0f) || (request == 55.0f);
		float corpse = (request == 51.0f) || (request == 53.0f) || (request == 55.0f) || (request == 57.0f);
		glm::vec3 at = E (p)->origin + (corpse != 0.0f ? glm::vec3 (200.0f, 0.0f, 0.0f) : glm::vec3 (200.0f, 0.0f, 80.0f));
		int g_ = qc::AD_TestSpawn (qstr::monster_army,
		                           game::Fn (ad != 0.0f ? game::Fn (fnum::ad_monster_army).num ()
		                                                : game::Fn (fnum::monster_army).num ()),
		                           at)
		             .ofs ();
		if (QI (QCPP_SNE (E (g_)->mdl, qstr::empty)))
		{
			bi::setmodel (Ent (g_), E (g_)->mdl);
		}
		bi::setsize (Ent (g_), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
		Ent (g_).set (&qfields::flags,
		              (float)((int)(float)((int)E (g_)->flags | (int)qk::FL_MONSTER) | (int)qk::FL_ONGROUND));
		Ent (g_).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (g_).set (&qfields::frame, 0.0f);
		Ent (g_).set (&qfields::solid, qk::SOLID_SLIDEBOX);
		Ent (g_).set (&qfields::movetype, qk::MOVETYPE_STEP);
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::nextthink, -1.0f);
		if (ad != 0.0f)
		{
			Ent (g_).set (&qfields::ad_th_pain, game::Fn (fnum::AD_TestPelletPain));
		}
		Ent (g_).set (&qfields::th_pain, game::Fn (fnum::AD_ShotsPain));
		Ent (g_).set (&qfields::nextthink2, 0.0f);
		Ent (g_).set (&qfields::think2, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::takedamage, qk::DAMAGE_AIM);
		Ent (g_).set (&qfields::health, qbi::cvar_hget (G->cvarh_scratch2) != 0.0f ? 10000.0f : 1.0f);
		if (corpse != 0.0f)
		{
			qc::T_Damage (Ent (g_), Ent (g_), p, E (g_)->health + 1.0f);
		}
		bi::setorigin (Ent (g_), E (g_)->origin);
		int r = bi::spawn ().ofs ();
		Ent (r).set (&qfields::enemy, Ent (g_));
		Ent (r).set (&qfields::owner, p);
		Ent (r).set (&qfields::weapon, request);
		Ent (r).set (&qfields::count, qbi::cvar_hget (G->cvarh_scratch1));
		Ent (r).set (&qfields::dmg, E (g_)->health);
		Ent (r).set (&qfields::think, game::Fn (fnum::AD_ShotsFire));
		Ent (r).set (&qfields::nextthink, G->time + (corpse != 0.0f ? 2.5f : 0.100000001f));
	}
	else if (request == 58.0f)
	{
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 6.0f);
		// AD_FirePellets(cVR_MainHand, 1, '1 0 0', '0 0 0', p.origin + '40 0 80');
		qc::AD_FirePellets (game::self (),
		                    1.0f,
		                    1.0f,
		                    glm::vec3 (1.0f, 0.0f, 0.0f),
		                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                    E (p)->origin + glm::vec3 (40.0f, 0.0f, 80.0f));
		float playerSpeed = qbi::vlen (E (G->ad_newmis)->velocity);
		int shooter = bi::spawn ().ofs ();
		Ent (shooter).set (&qfields::flags, qk::FL_MONSTER);
		G->self = Ent (shooter);
		qc::AD_EnemyPellets (game::self (),
		                     1.0f,
		                     glm::vec3 (1.0f, 0.0f, 0.0f),
		                     glm::vec3 (0.0f, 0.0f, 0.0f),
		                     E (p)->origin + glm::vec3 (40.0f, 0.0f, 120.0f));
		float enemySpeed = qbi::vlen (E (G->ad_newmis)->velocity);
		bi::bprint (bi::sprintf (qstr::adshots_test_speeds_player_0f_enemy, playerSpeed, enemySpeed));
		// float pmul = VR_AD_SHELL_FASTER * max(0.1, cvar_hget(cvarh_vr_ad_pellet_speed));
		float pmul = qc::projectile::pelletScale * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_pellet_speed));
		// float emul = VR_AD_SHELL_FASTER * max(0.1, cvar_hget(cvarh_vr_ad_enemy_pellet_speed));
		float emul = qc::projectile::pelletScale *
		             qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_enemy_pellet_speed));
		float pok = qbi::fabs (playerSpeed - (qk::ad_SPEED_PLAYERSG * pmul)) <= ((10.0f * pmul) + 1.0f);
		float eok = qbi::fabs (enemySpeed - ((qk::ad_SPEED_MONSG + (G->skill * qk::ad_SPEED_MONSGMULT)) * emul)) <=
		            ((10.0f * emul) + 1.0f);
		bi::bprint (bi::sprintf (qstr::adshots_test_speed_s_player_0f,
		                         pok && eok ? qstr::pass.id () : qstr::fail.id (),
		                         playerSpeed,
		                         qk::ad_SPEED_PLAYERSG,
		                         pmul,
		                         enemySpeed,
		                         qk::ad_SPEED_MONSG + (G->skill * qk::ad_SPEED_MONSGMULT),
		                         emul));
		bi::remove (Ent (shooter));
	}
	else
	{
		int shooter_77523 = bi::spawn ().ofs ();
		Ent (shooter_77523).set (&qfields::flags, qk::FL_MONSTER);
		Ent (shooter_77523).set (&qfields::enemy, p);
		Ent (shooter_77523).set (&qfields::health, 100.0f);
		G->self = Ent (shooter_77523);
		if (request == 59.0f)
		{
			qc::ad_Launch_Grenade (game::self (),
			                       E (p)->origin + glm::vec3 (100.0f, 0.0f, 80.0f),
			                       glm::vec3 (0.0f, 0.0f, 100.0f),
			                       glm::vec3 (100.0f, 100.0f, 100.0f),
			                       qk::ad_CT_PROJ_GLMON);
			int g__77524 = G->ad_newmis.ofs ();
			float t0 = (float)((int)E (g__77524)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f;
			glm::vec3 v0 = bi::drawnbounds (Ent (g__77524), 1.0f);
			v0 = v0 - bi::drawnbounds (Ent (g__77524), 0.0f);
			bi::bprint (bi::sprintf (qstr::adshots_test_grenade_model_s_catch,
			                         E (g__77524)->model.bits (),
			                         E (g__77524)->vr_grenade,
			                         t0,
			                         E (g__77524)->vr_rigid,
			                         E (g__77524)->vr_shootnade,
			                         v0));
			bi::bprint (bi::sprintf (qstr::hull_v_fuse_2f_nl, E (g__77524)->size, E (g__77524)->vr_gren_fuse - G->time));
			G->self = p;
			float bat = qc::VR_GrenShot_Damage (game::self (), Ent (g__77524), p, p, 10.0f, 1.0f);
			bi::bprint (bi::sprintf (qstr::adshots_test_grenade_bat_g_speed,
			                         bat,
			                         qbi::vlen (E (g__77524)->velocity),
			                         E (g__77524)->vr_shot_off));
			qc::VR_Carry_Start (p, qk::cVR_MainHand, Ent (g__77524));
			bi::bprint (bi::sprintf (qstr::adshots_test_grenade_grabbed_g_nl, float (E (g__77524)->carry_player == p)));
		}
		else
		{
			qc::ad_Launch_Missile (game::self (),
			                       E (p)->origin + glm::vec3 (200.0f, 0.0f, 100.0f),
			                       glm::vec3 (0.0f, 1.0f, 0.0f),
			                       glm::vec3 (0.0f, 0.0f, 0.0f),
			                       qk::ad_CT_PROJ_ARMY,
			                       200.0f);
			int rocket = G->ad_newmis.ofs ();
			bi::bprint (bi::sprintf (qstr::adshots_test_rocket_shoot_g_radius,
			                         E (rocket)->vr_shootnade,
			                         E (rocket)->vr_shot_radius,
			                         E (rocket)->takedamage,
			                         E (rocket)->ad_attack_rage));
			G->self = p;
			qc::VR_Test_Fire (10.0f, E (rocket)->origin);
			bi::bprint (bi::sprintf (qstr::adshots_test_rocket_intercepted_g,
			                         E (rocket)->vr_shot_off,
			                         float (E (rocket)->vr_shot_boom == game::Fn (fnum::VR_AD_RocketBoom))));
		}
		Ent (shooter_77523).set (&qfields::think, game::Fn (fnum::SUB_Remove));
		Ent (shooter_77523).set (&qfields::nextthink, G->time + 5.0f);
	}
}

// vr_ad_shots_test.qc:238
void AD_PelletMat_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PelletMat_Step);
	float k, metal, wood, blood, elsewhere, ok, spread, t0;
	int p, what, ternary, ternary_77507, ternary_77509, ternary_77510, ternary_77511, t, ternary_77513, ternary_77514;
	glm::vec3 eye, at, dir;
	p = E (G->self)->owner.ofs ();
	// the target: 0 the tank, 1 the crate, 2 the grunt; then its check
	k = E (G->self)->count;
	if (E (G->self)->cnt != 0.0f)
	{
		metal = G->vr_metal_hits - G->adpellets_metal;
		wood = G->vr_splinters_sent - G->adpellets_wood;
		blood = G->vr_ad_blood_watched;
		elsewhere = (G->vr_ad_blood_sent - G->adpellets_blood) - blood;
		G->vr_ad_blood_watch = G->world;
		if (k == 0.0f)
		{
			ternary = qstr::worn_tank.id ();
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77507 = qstr::wooden_crate.id ();
			}
			else
			{
				ternary_77507 = qstr::grunt.id ();
			}
			ternary = ternary_77507;
		}
		what = ternary;
		if (k == 0.0f)
		{
			ternary_77509 = QI ((metal > 0.0f) && (blood == 0.0f));
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77510 = QI ((wood > 0.0f) && (blood == 0.0f));
			}
			else
			{
				ternary_77510 = QI ((blood > 0.0f) && (metal == 0.0f));
			}
			ternary_77509 = ternary_77510;
		}
		ok = QF (ternary_77509);
		qc::VR_Test_Count (ok);
		if (ok != 0.0f)
		{
			ternary_77511 = qstr::pass.id ();
		}
		else
		{
			ternary_77511 = qstr::fail.id ();
		}
		bi::bprint (
		    bi::sprintf (qstr::adpellets_s_sparks_g_splinters_g, what, metal, wood, blood, elsewhere, ternary_77511));
		game::self ().set (&qfields::cnt, 0.0f);
		game::self ().set (&qfields::count, k + 1.0f);
		if (E (G->self)->count > 2.0f)
		{
			qc::VR_Test_Verdict ();
			bi::remove (G->self);
			return;
		}
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	if (k == 0.0f)
	{
		t0 = qc::VR_FuelTank_TestWorn (Ent (p)).bits ();
		ternary_77513 = QI (t0);
	}
	else
	{
		if (k == 1.0f)
		{
			ternary_77514 = G->adpellets_crate.ofs ();
		}
		else
		{
			ternary_77514 = G->adpellets_grunt.ofs ();
		}
		ternary_77513 = ternary_77514;
	}
	t = ternary_77513;
	if (!t)
	{
		bi::bprint (bi::sprintf (qstr::adpellets_target_g_missing_fail_nl, k));
		qc::VR_Test_Count (0.0f);
		qc::VR_Test_Verdict ();
		bi::remove (G->self);
		return;
	}
	G->adpellets_metal = G->vr_metal_hits;
	G->adpellets_wood = G->vr_splinters_sent;
	G->adpellets_blood = G->vr_ad_blood_sent;
	G->vr_ad_blood_watch = Ent (t);
	G->vr_ad_blood_watched = 0.0f;
	{
		const SelfScope selfScope {Ent (p)};
		eye = E (p)->origin + E (p)->view_ofs;
		at = (E (t)->absmin + E (t)->absmax) * 0.5f;
		dir = qbi::normalize (at - eye);
		spread = qbi::cvar_hget (G->cvarh_vr_ad_pellet_spread);
		bi::cvar_set (qstr::vr_ad_pellet_spread, qstr::n0);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 6.0f);
		qc::AD_FirePellets (game::self (), qk::cVR_MainHand, 1.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f), eye);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_SUPER_SHOTGUN, 0.0f, 6.0f);
		qc::AD_FirePellets (game::self (), qk::cVR_MainHand, 7.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f), eye);
		bi::cvar_set (qstr::vr_ad_pellet_spread, Str (QI (bi::ftos (spread).bits ())));
	}
	game::self ().set (&qfields::cnt, 1.0f);
	game::self ().set (&qfields::nextthink, G->time + 0.400000006f);
}

// vr_ad_shots_test.qc:295
void AD_PelletMatTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PelletMatTest);
	qc::VR_Test_BeginFlags (qstr::adpellets, qk::VR_TEST_LOUD);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	glm::vec3 fw = G->v_forward;
	glm::vec3 rt = G->v_right;
	qc::VR_FuelTank_TestWearer (p, WID_ADPYRO, 160.0f);
	glm::vec3 v0 = E (p)->origin + (fw * 110.0f);
	G->adpellets_crate = qc::AD_TestSpawn (qstr::vr_crate,
	                                       game::Fn (fnum::vr_crate),
	                                       (v0 - (rt * 70.0f)) + glm::vec3 (0.0f, 0.0f, -8.0f));
	v0 = E (p)->origin + (fw * 130.0f);
	G->adpellets_grunt = qc::AD_TestSpawn (qstr::monster_army, game::Fn (fnum::monster_army), v0 + (rt * 80.0f));
	bi::setsize (G->adpellets_grunt, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	G->adpellets_grunt.set (&qfields::flags,
	                        (float)((int)(float)((int)E (G->adpellets_grunt)->flags | (int)qk::FL_MONSTER) |
	                                (int)qk::FL_ONGROUND));
	G->adpellets_grunt.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	G->adpellets_grunt.set (&qfields::movetype, qk::MOVETYPE_STEP);
	G->adpellets_grunt.set (&qfields::think, game::Fn (fnum::SUB_Null));
	G->adpellets_grunt.set (&qfields::nextthink, -1.0f);
	G->adpellets_grunt.set (&qfields::takedamage, qk::DAMAGE_AIM);
	G->adpellets_grunt.set (&qfields::health, 10000.0f);
	bi::setorigin (G->adpellets_grunt, E (G->adpellets_grunt)->origin);
	int r = bi::spawn ().ofs ();
	Ent (r).set (&qfields::owner, p);
	Ent (r).set (&qfields::think, game::Fn (fnum::AD_PelletMat_Step));
	Ent (r).set (&qfields::nextthink, G->time + 0.5f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
