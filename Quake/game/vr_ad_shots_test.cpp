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

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_ShotsPain = 19758;
constexpr int AD_ShotsReport = 19759;
constexpr int AD_ShotsFire = 19760;
constexpr int AD_ShotsTest = 19761;
constexpr int AD_PelletMat_Step = 19762;
constexpr int AD_PelletMatTest = 19763;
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
	// void(entity attacker, float damage) AD_ShotsPain = {};
}

// vr_ad_shots_test.qc:8
void AD_ShotsReport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShotsReport);
	float t0, t1, t2;
	int g_;
	// entity g = self.enemy;
	g_ = self->enemy.ofs ();
	// self.weapon, self.count, g.health, self.dmg - g.health, g.vr_headless,
	t0 = self->dmg - E (g_)->health;
	// (ragdolllimbs(g, 2) & 2047), g.vr_gib || g.ad_gibbed));
	t1 = (float)((int)bi::ragdolllimbs (Ent (g_), 2.0f) & (int)2047.0f);
	t2 = E (g_)->vr_gib;
	bi::bprint (bi::sprintf (qstr::adshots_test_mode_g_region_g,
	                         self->weapon,
	                         self->count,
	                         E (g_)->health,
	                         t0,
	                         E (g_)->vr_headless,
	                         t1,
	                         float (t2 || E (g_)->ad_gibbed)));
	// remove(g);
	bi::remove (Ent (g_));
	// remove(self);
	bi::remove (self);
	// };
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
	// entity report = self, p = self.owner, g = self.enemy;
	report = G->self.ofs ();
	p = E (G->self)->owner.ofs ();
	g_ = E (G->self)->enemy.ofs ();
	// self = p;
	G->self = Ent (p);
	// vector at = g.origin + '0 0 12';
	at = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 12.0f);
	// if(report.count == 0)
	if (E (report)->count == 0.0f)
	{
		// VR_Decap_HeadZone(g);
		qc::VR_Decap_HeadZone (Ent (g_));
		// makevectors(g.angles);
		bi::makevectors (E (g_)->angles);
		// at = g.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
		v0 = E (g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
		// if(isragdoll(g)) at = ragdollcut(g, 6);
		t0 = bi::isragdoll (Ent (g_)) != 0.0f;
		if (QI (t0))
		{
			at = bi::ragdollcut (Ent (g_), 6.0f);
		}
		// if(report.count == 1) at = limbplace(g, 5, 3);
	}
	if (E (report)->count == 1.0f)
	{
		at = bi::limbplace (Ent (g_), 5.0f, 3.0f);
	}
	// if(report.count == 3) at = limbplace(g, 8, 3);
	if (E (report)->count == 3.0f)
	{
		at = bi::limbplace (Ent (g_), 8.0f, 3.0f);
	}
	// vector dir = report.count == 2 ? '1 0 0' : '-1 0 0';
	if (E (report)->count == 2.0f)
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3 (-1.0f, 0.0f, 0.0f);
	}
	dir = ternary;
	// if(isragdoll(g) && report.count == 2) at = limbplace(g, 1, 3);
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
	// float distance = isragdoll(g) ? 20 : 64;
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
	// vector from = at - dir * distance;
	from = at - (dir * distance);
	// vector headAt = isragdoll(g) ? ragdollcut(g, 6) : '0 0 0';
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
	// if(isragdoll(g))
	t0 = bi::isragdoll (Ent (g_)) != 0.0f;
	if (QI (t0))
	{
		// float found = FALSE;
		found = 0.0f;
		// for(float pass = 0; pass < 2 && !found; pass++)
		pass = 0.0f;
		for (;;)
		{
			frame.loop ();
			t1 = !found;
			if (!((pass < 2.0f) && t1))
				break;
			// float headClear = (pass == 0 && report.count == 1 && !cvar_hget(cvarh_scratch4)) ? 12 : 0;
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
			// for(float elevation = 0; elevation < 3 && !found; elevation++)
			elevation = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!((elevation < 3.0f) && (!found)))
					break;
				// for(float angle = 0; angle < 16 && !found; angle++)
				angle = 0.0f;
				for (;;)
				{
					frame.loop ();
					t1 = !found;
					if (!((angle < 16.0f) && t1))
						break;
					// makevectors('0 1 0' * angle * 22.5);
					bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * angle) * 22.5f);
					// vector away = normalize(v_forward + '0 0 1' * elevation);
					away = qbi::normalize (G->v_forward + (glm::vec3 (0.0f, 0.0f, 1.0f) * elevation));
					// vector trial = at + away * distance;
					trial = at + (away * distance);
					// vector flight = normalize(at - trial);
					flight = qbi::normalize (at - trial);
					// traceline(trial, at + flight * 8, MOVE_HITMODEL | MOVE_HITGIBS, p);
					bi::traceline (trial, at + (flight * 8.0f), 768.0f, Ent (p));
					// if(trace_ent != g || trace_startsolid) continue;
					if ((G->trace_ent.ofs () != g_) || G->trace_startsolid)
					{
						// if(headClear > 0)
					}
					else
					{
						if (headClear > 0.0f)
						{
							// vector toHead = headAt - trial;
							toHead = headAt - trial;
							// float along = max(0, min(vlen(at - trial), toHead * flight));
							along = qbi::max_ (0.0f, qbi::min_ (qbi::vlen (at - trial), qdot (toHead, flight)));
							// if(vlen(toHead - flight * along) < headClear) continue; // (the head too near its way)
							t0 = qbi::vlen (toHead - (flight * along)) < headClear;
							if (QI (t0))
							{
								goto s640519;
							}
							// float head = VR_Decap_OnHead(g, trace_endpos, flight);
						}
						head = qc::VR_Decap_OnHead (Ent (g_), G->trace_endpos, flight);
						// float limb = VR_Limb_At(g, trace_endpos);
						limb = qc::VR_Limb_At (Ent (g_), G->trace_endpos);
						// if((report.count == 0 && head) || (report.count == 1 && limb == 5) ||
						t0 = (E (report)->count == 0.0f) && head;
						if (!QI (t0))
						{
							t1 = (E (report)->count == 1.0f) && (limb == 5.0f);
						}
						t0 = t0 || t1;
						if (!QI (t0))
						{
							// (report.count == 2 && !head && limb < 0))
							t1 = (E (report)->count == 2.0f) && (!head);
							t1 = t1 && (limb < 0.0f);
						}
						if (t0 || t1)
						{
							// from = trial;
							from = trial;
							// dir = flight;
							dir = flight;
							// found = TRUE;
							found = 1.0f;
						}
						// }
					}
				s640519:
					angle = angle + 1.0f;
				}
				// }
				elevation = elevation + 1.0f;
			}
			// }
			pass = pass + 1.0f;
		}
		// if(!found) bprint(sprintf("adshots-test: FAIL no clear corpse region %g\n", report.count));
		if (!QI (found))
		{
			bi::bprint (bi::sprintf (qstr::adshots_test_fail_no_clear_corpse, E (report)->count));
		}
		// traceline(from, at + dir * 16, MOVE_HITMODEL | MOVE_HITGIBS, p);
	}
	bi::traceline (from, at + (dir * 16.0f), 768.0f, Ent (p));
	// bprint(sprintf("adshots-test: trace model %s hit %s frac %.2f size %v\n", g.model, trace_ent.classname, trace_fraction, g.size));
	bi::bprint (bi::sprintf (qstr::adshots_test_trace_model_s_hit,
	                         E (g_)->model.bits (),
	                         E (G->trace_ent)->classname.bits (),
	                         G->trace_fraction,
	                         E (g_)->size));
	// if(report.weapon < 54)
	if (E (report)->weapon < 54.0f)
	{
		// vr_sgib_blastserial++;
		G->vr_sgib_blastserial = G->vr_sgib_blastserial + 1.0f;
		// float oldclass = p.ad_classtype, oldsize = ad_playerprojsize;
		oldclass = E (p)->ad_classtype;
		oldsize = G->ad_playerprojsize;
		// if(cvar_hget(cvarh_scratch4))
		t0 = qbi::cvar_hget (G->cvarh_scratch4) != 0.0f;
		if (QI (t0))
		{
			// p.ad_classtype = ad_CT_PLAYER;
			Ent (p).set (&qfields::ad_classtype, qk::ad_CT_PLAYER);
			// ad_playerprojsize = 1;
			G->ad_playerprojsize = 1.0f;
		}
		// float count = cvar_hget(cvarh_scratch3);
		count = qbi::cvar_hget (G->cvarh_scratch3);
		// if(count > 0)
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
			// float spread = cvar_hget(cvarh_vr_ad_pellet_spread);
			spread = qbi::cvar_hget (G->cvarh_vr_ad_pellet_spread);
			// cvar_set("vr_ad_pellet_spread", "0");
			bi::cvar_set (qstr::vr_ad_pellet_spread, qstr::n0);
			// AD_FirePellets(cVR_MainHand, count, dir, '0 0 0', from);
			qc::AD_FirePellets (game::self (), qk::cVR_MainHand, count, dir, glm::vec3 (0.0f, 0.0f, 0.0f), from);
			// cvar_set("vr_ad_pellet_spread", ftos(spread));
			bi::cvar_set (qstr::vr_ad_pellet_spread, Str (QI (bi::ftos (spread).bits ())));
			// else
			// ad_Launch_Bullet(from, dir, ad_CT_PROJ_SG, 1000);
		}
		else
		{
			qc::ad_Launch_Bullet (game::self (), from, dir, qk::ad_CT_PROJ_SG, 1000.0f);
			// ad_newmis.vr_ad_shotserial = vr_sgib_blastserial;
			G->ad_newmis.set (&qfields::vr_ad_shotserial, G->vr_sgib_blastserial);
			// ad_newmis.vr_ad_shotweapon = QVR_DECAP_SHOTGUN;
			G->ad_newmis.set (&qfields::vr_ad_shotweapon, qk::QVR_DECAP_SHOTGUN);
			// ad_newmis.vr_ad_shotpellets = 1;
			G->ad_newmis.set (&qfields::vr_ad_shotpellets, 1.0f);
			// ad_newmis.vr_ad_shotfrom = from;
			G->ad_newmis.set (&qfields::vr_ad_shotfrom, from);
			// ad_newmis.vr_ad_shothand = cVR_MainHand;
			G->ad_newmis.set (&qfields::vr_ad_shothand, qk::cVR_MainHand);
			// p.ad_classtype = oldclass;
		}
		Ent (p).set (&qfields::ad_classtype, oldclass);
		// ad_playerprojsize = oldsize;
		G->ad_playerprojsize = oldsize;
		// ad_newmis.vr_ad_shotweapon, ad_newmis.vr_ad_shotpellets));
		bi::bprint (bi::sprintf (qstr::adshots_test_pellet_movetype_g_shot,
		                         E (G->ad_newmis)->movetype,
		                         E (G->ad_newmis)->vr_ad_shotweapon,
		                         E (G->ad_newmis)->vr_ad_shotpellets));
		// else
		// entity laser = spawn();
	}
	else
	{
		laser = bi::spawn ().ofs ();
		// laser.owner = p;
		Ent (laser).set (&qfields::owner, Ent (p));
		// laser.classname = "rifle_laser";
		Ent (laser).set (&qfields::classname, qstr::rifle_laser);
		// laser.movetype = MOVETYPE_FLYMISSILE;
		Ent (laser).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
		// laser.solid = SOLID_BBOX;
		Ent (laser).set (&qfields::solid, qk::SOLID_BBOX);
		// laser.velocity = dir * 1000;
		Ent (laser).set (&qfields::velocity, dir * 1000.0f);
		// laser.angles = vectoangles(dir);
		Ent (laser).set (&qfields::angles, bi::vectoangles (dir));
		// laser.vr_laser_damage = 18;
		Ent (laser).set (&qfields::vr_laser_damage, 18.0f);
		// laser.touch = VR_RifleLaser_Touch;
		Ent (laser).set (&qfields::touch, G->VR_RifleLaser_Touch);
		// laser.think = SUB_Remove;
		Ent (laser).set (&qfields::think, G->SUB_Remove);
		// laser.nextthink = time + 1;
		Ent (laser).set (&qfields::nextthink, G->time + 1.0f);
		// setmodel(laser, "progs/laser.mdl");
		bi::setmodel (Ent (laser), qstr::progs_laser_mdl);
		// setsize(laser, '0 0 0', '0 0 0');
		bi::setsize (Ent (laser), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(laser, from);
		bi::setorigin (Ent (laser), from);
		// bprint(sprintf("adshots-test: flight mode %g region %g at %v bone %g\n", report.weapon, report.count, at, VR_Limb_At(g, at)));
	}
	F (OFS_RETURN) = qc::VR_Limb_At (Ent (g_), at);
	bi::bprint (
	    bi::sprintf (qstr::adshots_test_flight_mode_g_region, E (report)->weapon, E (report)->count, at, F (OFS_RETURN)));
	// self = report;
	G->self = Ent (report);
	// report.think = AD_ShotsReport;
	Ent (report).set (&qfields::think, G->AD_ShotsReport);
	// report.nextthink = time + 0.25;
	Ent (report).set (&qfields::nextthink, G->time + 0.25f);
	// };
}

// vr_ad_shots_test.qc:132
void AD_ShotsTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShotsTest);
	float ad, corpse, ternary_77512, ternary_77514, playerSpeed, enemySpeed, pmul, emul, pok, eok, bat, t0;
	int g_, ternary_77511, r, shooter, ternary_77522, shooter_77523, g__77524, rocket;
	glm::vec3 at, ternary, v0;
	// entity os = self;
	// self = p;
	const SelfScope selfScope (p);
	// if(request <= 57)
	if (request <= 57.0f)
	{
		// float ad = request == 50 || request == 51 || request == 54 || request == 55;
		t0 = (request == 50.0f) || (request == 51.0f);
		t0 = t0 || (request == 54.0f);
		ad = t0 || (request == 55.0f);
		// float corpse = request == 51 || request == 53 || request == 55 || request == 57;
		t0 = (request == 51.0f) || (request == 53.0f);
		t0 = t0 || (request == 55.0f);
		corpse = t0 || (request == 57.0f);
		// vector at = p.origin + (corpse ? '200 0 0' : '200 0 80');
		v0 = E (p)->origin;
		if (corpse != 0.0f)
		{
			ternary = glm::vec3 (200.0f, 0.0f, 0.0f);
		}
		else
		{
			ternary = glm::vec3 (200.0f, 0.0f, 80.0f);
		}
		at = v0 + ternary;
		// entity g = AD_TestSpawn("monster_army", ad ? ad_monster_army : monster_army, at);
		if (ad != 0.0f)
		{
			ternary_77511 = G->ad_monster_army.num ();
		}
		else
		{
			ternary_77511 = G->monster_army.num ();
		}
		g_ = qc::AD_TestSpawn (qstr::monster_army, game::Fn (ternary_77511), at).ofs ();
		// if(g.mdl != "") setmodel(g, g.mdl);
		if (QI (QCPP_SNE (E (g_)->mdl, qstr::empty)))
		{
			bi::setmodel (Ent (g_), E (g_)->mdl);
		}
		// setsize(g, '-16 -16 -24', '16 16 32');
		bi::setsize (Ent (g_), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
		// g.flags = g.flags | FL_MONSTER | FL_ONGROUND;
		Ent (g_).set (&qfields::flags,
		              (float)((int)(float)((int)E (g_)->flags | (int)qk::FL_MONSTER) | (int)qk::FL_ONGROUND));
		// g.angles = '0 0 0';
		Ent (g_).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		// g.frame = 0;
		Ent (g_).set (&qfields::frame, 0.0f);
		// g.solid = SOLID_SLIDEBOX;
		Ent (g_).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// g.movetype = MOVETYPE_STEP;
		Ent (g_).set (&qfields::movetype, qk::MOVETYPE_STEP);
		// g.think = SUB_Null;
		Ent (g_).set (&qfields::think, G->SUB_Null);
		// g.nextthink = -1;
		Ent (g_).set (&qfields::nextthink, -1.0f);
		// if(ad) g.ad_th_pain = AD_TestPelletPain;
		if (ad != 0.0f)
		{
			Ent (g_).set (&qfields::ad_th_pain, G->AD_TestPelletPain);
		}
		// g.th_pain = AD_ShotsPain;
		Ent (g_).set (&qfields::th_pain, G->AD_ShotsPain);
		// g.nextthink2 = 0;
		Ent (g_).set (&qfields::nextthink2, 0.0f);
		// g.think2 = SUB_Null;
		Ent (g_).set (&qfields::think2, G->SUB_Null);
		// g.takedamage = DAMAGE_AIM;
		Ent (g_).set (&qfields::takedamage, qk::DAMAGE_AIM);
		// g.health = cvar_hget(cvarh_scratch2) ? 10000 : 1;
		t0 = qbi::cvar_hget (G->cvarh_scratch2) != 0.0f;
		if (QI (t0))
		{
			ternary_77512 = 10000.0f;
		}
		else
		{
			ternary_77512 = 1.0f;
		}
		Ent (g_).set (&qfields::health, ternary_77512);
		// if(corpse)
		if (corpse != 0.0f)
		{
			// T_Damage(g, g, p, g.health + 1);
			qc::T_Damage (Ent (g_), Ent (g_), p, E (g_)->health + 1.0f);
		}
		// setorigin(g, g.origin);
		bi::setorigin (Ent (g_), E (g_)->origin);
		// entity r = spawn();
		r = bi::spawn ().ofs ();
		// r.enemy = g;
		Ent (r).set (&qfields::enemy, Ent (g_));
		// r.owner = p;
		Ent (r).set (&qfields::owner, p);
		// r.weapon = request;
		Ent (r).set (&qfields::weapon, request);
		// r.count = cvar_hget(cvarh_scratch1);
		Ent (r).set (&qfields::count, qbi::cvar_hget (G->cvarh_scratch1));
		// r.dmg = g.health;
		Ent (r).set (&qfields::dmg, E (g_)->health);
		// r.think = AD_ShotsFire;
		Ent (r).set (&qfields::think, G->AD_ShotsFire);
		// r.nextthink = time + (corpse ? 2.5 : 0.1);
		if (corpse != 0.0f)
		{
			ternary_77514 = 2.5f;
		}
		else
		{
			ternary_77514 = 0.100000001f;
		}
		Ent (r).set (&qfields::nextthink, G->time + ternary_77514);
		// else if(request == 58)
	}
	else if (request == 58.0f)
	{
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 6);
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 4.0f, 0.0f, 6.0f);
		// AD_FirePellets(cVR_MainHand, 1, '1 0 0', '0 0 0', p.origin + '40 0 80');
		qc::AD_FirePellets (game::self (),
		                    1.0f,
		                    1.0f,
		                    glm::vec3 (1.0f, 0.0f, 0.0f),
		                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                    E (p)->origin + glm::vec3 (40.0f, 0.0f, 80.0f));
		// float playerSpeed = vlen(ad_newmis.velocity);
		playerSpeed = qbi::vlen (E (G->ad_newmis)->velocity);
		// entity shooter = spawn();
		shooter = bi::spawn ().ofs ();
		// shooter.flags = FL_MONSTER;
		Ent (shooter).set (&qfields::flags, qk::FL_MONSTER);
		// self = shooter;
		G->self = Ent (shooter);
		// AD_EnemyPellets(1, '1 0 0', '0 0 0', p.origin + '40 0 120');
		qc::AD_EnemyPellets (game::self (),
		                     1.0f,
		                     glm::vec3 (1.0f, 0.0f, 0.0f),
		                     glm::vec3 (0.0f, 0.0f, 0.0f),
		                     E (p)->origin + glm::vec3 (40.0f, 0.0f, 120.0f));
		// float enemySpeed = vlen(ad_newmis.velocity);
		enemySpeed = qbi::vlen (E (G->ad_newmis)->velocity);
		// bprint(sprintf("adshots-test: speeds player %.0f enemy %.0f\n", playerSpeed, enemySpeed));
		bi::bprint (bi::sprintf (qstr::adshots_test_speeds_player_0f_enemy, playerSpeed, enemySpeed));
		// float pmul = VR_AD_SHELL_FASTER * max(0.1, cvar_hget(cvarh_vr_ad_pellet_speed));
		pmul = qc::projectile::pelletScale * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_pellet_speed));
		// float emul = VR_AD_SHELL_FASTER * max(0.1, cvar_hget(cvarh_vr_ad_enemy_pellet_speed));
		emul = qc::projectile::pelletScale * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_enemy_pellet_speed));
		// float pok = fabs(playerSpeed - ad_SPEED_PLAYERSG * pmul) <= 10 * pmul + 1;
		pok = qbi::fabs (playerSpeed - (qk::ad_SPEED_PLAYERSG * pmul)) <= ((10.0f * pmul) + 1.0f);
		// float eok = fabs(enemySpeed - (ad_SPEED_MONSG + skill * ad_SPEED_MONSGMULT) * emul) <= 10 * emul + 1;
		eok = qbi::fabs (enemySpeed - ((qk::ad_SPEED_MONSG + (G->skill * qk::ad_SPEED_MONSGMULT)) * emul)) <=
		      ((10.0f * emul) + 1.0f);
		// (pok && eok) ? "PASS" : "FAIL", playerSpeed, ad_SPEED_PLAYERSG, pmul, enemySpeed,
		if (pok && eok)
		{
			ternary_77522 = qstr::pass.id ();
		}
		else
		{
			ternary_77522 = qstr::fail.id ();
			// ad_SPEED_MONSG + skill * ad_SPEED_MONSGMULT, emul));
		}
		bi::bprint (bi::sprintf (qstr::adshots_test_speed_s_player_0f,
		                         ternary_77522,
		                         playerSpeed,
		                         2000.0f,
		                         pmul,
		                         enemySpeed,
		                         qk::ad_SPEED_MONSG + (G->skill * qk::ad_SPEED_MONSGMULT),
		                         emul));
		// remove(shooter);
		bi::remove (Ent (shooter));
		// else
		// entity shooter = spawn();
	}
	else
	{
		shooter_77523 = bi::spawn ().ofs ();
		// shooter.flags = FL_MONSTER;
		Ent (shooter_77523).set (&qfields::flags, qk::FL_MONSTER);
		// shooter.enemy = p;
		Ent (shooter_77523).set (&qfields::enemy, p);
		// shooter.health = 100;
		Ent (shooter_77523).set (&qfields::health, 100.0f);
		// self = shooter;
		G->self = Ent (shooter_77523);
		// if(request == 59)
		if (request == 59.0f)
		{
			// ad_Launch_Grenade(p.origin + '100 0 80', '0 0 100', '100 100 100', ad_CT_PROJ_GLMON);
			qc::ad_Launch_Grenade (game::self (),
			                       E (p)->origin + glm::vec3 (100.0f, 0.0f, 80.0f),
			                       glm::vec3 (0.0f, 0.0f, 100.0f),
			                       glm::vec3 (100.0f, 100.0f, 100.0f),
			                       qk::ad_CT_PROJ_GLMON);
			// entity g = ad_newmis;
			g__77524 = G->ad_newmis.ofs ();
			// g.model, g.vr_grenade, (g.flags & FL_FORCEGRABBABLE) != 0, g.vr_rigid, g.vr_shootnade,
			t0 = (float)((int)E (g__77524)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f;
			// drawnbounds(g, 1) - drawnbounds(g, 0)));
			v0 = bi::drawnbounds (Ent (g__77524), 1.0f);
			v0 = v0 - bi::drawnbounds (Ent (g__77524), 0.0f);
			bi::bprint (bi::sprintf (qstr::adshots_test_grenade_model_s_catch,
			                         E (g__77524)->model.bits (),
			                         E (g__77524)->vr_grenade,
			                         t0,
			                         E (g__77524)->vr_rigid,
			                         E (g__77524)->vr_shootnade,
			                         v0));
			// bprint(sprintf(" hull %v fuse %.2f\n", g.size, g.vr_gren_fuse - time));
			bi::bprint (bi::sprintf (qstr::hull_v_fuse_2f_nl, E (g__77524)->size, E (g__77524)->vr_gren_fuse - G->time));
			// self = p;
			G->self = p;
			// float bat = VR_GrenShot_Damage(g, p, p, 10, TRUE);
			bat = qc::VR_GrenShot_Damage (game::self (), Ent (g__77524), p, p, 10.0f, 1.0f);
			// bprint(sprintf("adshots-test: grenade bat %g speed %.1f spent %g\n", bat, vlen(g.velocity), g.vr_shot_off));
			bi::bprint (bi::sprintf (qstr::adshots_test_grenade_bat_g_speed,
			                         bat,
			                         qbi::vlen (E (g__77524)->velocity),
			                         E (g__77524)->vr_shot_off));
			// VR_Carry_Start(p, cVR_MainHand, g);
			qc::VR_Carry_Start (p, qk::cVR_MainHand, Ent (g__77524));
			// bprint(sprintf("adshots-test: grenade grabbed %g\n", g.carry_player == p));
			bi::bprint (bi::sprintf (qstr::adshots_test_grenade_grabbed_g_nl, float (E (g__77524)->carry_player == p)));
			// else
			// ad_Launch_Missile(p.origin + '200 0 100', '0 1 0', '0 0 0', ad_CT_PROJ_ARMY, 200);
		}
		else
		{
			qc::ad_Launch_Missile (game::self (),
			                       E (p)->origin + glm::vec3 (200.0f, 0.0f, 100.0f),
			                       glm::vec3 (0.0f, 1.0f, 0.0f),
			                       glm::vec3 (0.0f, 0.0f, 0.0f),
			                       qk::ad_CT_PROJ_ARMY,
			                       200.0f);
			// entity rocket = ad_newmis;
			rocket = G->ad_newmis.ofs ();
			// rocket.vr_shootnade, rocket.vr_shot_radius, rocket.takedamage, rocket.ad_attack_rage));
			bi::bprint (bi::sprintf (qstr::adshots_test_rocket_shoot_g_radius,
			                         E (rocket)->vr_shootnade,
			                         E (rocket)->vr_shot_radius,
			                         E (rocket)->takedamage,
			                         E (rocket)->ad_attack_rage));
			// self = p;
			G->self = p;
			// VR_Test_Fire(10, rocket.origin);
			qc::VR_Test_Fire (10.0f, E (rocket)->origin);
			// rocket.vr_shot_boom == VR_AD_RocketBoom));
			bi::bprint (bi::sprintf (qstr::adshots_test_rocket_intercepted_g,
			                         E (rocket)->vr_shot_off,
			                         float (E (rocket)->vr_shot_boom == G->VR_AD_RocketBoom)));
			// shooter.think = SUB_Remove;
		}
		Ent (shooter_77523).set (&qfields::think, G->SUB_Remove);
		// shooter.nextthink = time + 5;
		Ent (shooter_77523).set (&qfields::nextthink, G->time + 5.0f);
		// self = os;
	}
	// };
}

// vr_ad_shots_test.qc:238
void AD_PelletMat_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PelletMat_Step);
	float k, metal, wood, blood, elsewhere, ok, spread, t0;
	int p, what, ternary, ternary_77507, ternary_77509, ternary_77510, ternary_77511, t, ternary_77513, ternary_77514;
	glm::vec3 eye, at, dir;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// float k = self.count; // the target: 0 the tank, 1 the crate, 2 the grunt; then its check
	k = E (G->self)->count;
	// if(self.cnt)
	if (E (G->self)->cnt != 0.0f)
	{
		// float metal = vr_metal_hits - adpellets_metal, wood = vr_splinters_sent - adpellets_wood,
		metal = G->vr_metal_hits - G->adpellets_metal;
		wood = G->vr_splinters_sent - G->adpellets_wood;
		// blood = vr_ad_blood_watched, elsewhere = vr_ad_blood_sent - adpellets_blood - blood;
		blood = G->vr_ad_blood_watched;
		elsewhere = (G->vr_ad_blood_sent - G->adpellets_blood) - blood;
		// vr_ad_blood_watch = world;
		G->vr_ad_blood_watch = G->world;
		// string what = k == 0 ? "worn tank" : (k == 1 ? "wooden crate" : "grunt");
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
		// float ok = k == 0 ? (metal > 0 && blood == 0) : (k == 1 ? (wood > 0 && blood == 0) : (blood > 0 && metal == 0));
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
		// VR_Test_Count(ok);
		qc::VR_Test_Count (ok);
		// blood, elsewhere, ok ? "PASS" : "FAIL"));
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
		// self.cnt = 0;
		game::self ().set (&qfields::cnt, 0.0f);
		// self.count = k + 1;
		game::self ().set (&qfields::count, k + 1.0f);
		// if(self.count > 2)
		if (E (G->self)->count > 2.0f)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// entity t = k == 0 ? VR_FuelTank_TestWorn(p) : (k == 1 ? adpellets_crate : adpellets_grunt);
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
	// if(!t)
	if (!t)
	{
		// bprint(sprintf("adpellets: target %g missing: FAIL\n", k));
		bi::bprint (bi::sprintf (qstr::adpellets_target_g_missing_fail_nl, k));
		// VR_Test_Count(FALSE);
		qc::VR_Test_Count (0.0f);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// adpellets_metal = vr_metal_hits;
	G->adpellets_metal = G->vr_metal_hits;
	// adpellets_wood = vr_splinters_sent;
	G->adpellets_wood = G->vr_splinters_sent;
	// adpellets_blood = vr_ad_blood_sent;
	G->adpellets_blood = G->vr_ad_blood_sent;
	// vr_ad_blood_watch = t;
	G->vr_ad_blood_watch = Ent (t);
	// vr_ad_blood_watched = 0;
	G->vr_ad_blood_watched = 0.0f;
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// vector eye = p.origin + p.view_ofs;
		eye = E (p)->origin + E (p)->view_ofs;
		// vector at = (t.absmin + t.absmax) * 0.5;
		at = (E (t)->absmin + E (t)->absmax) * 0.5f;
		// vector dir = normalize(at - eye);
		dir = qbi::normalize (at - eye);
		// float spread = cvar_hget(cvarh_vr_ad_pellet_spread);
		spread = qbi::cvar_hget (G->cvarh_vr_ad_pellet_spread);
		// cvar_set("vr_ad_pellet_spread", "0");
		bi::cvar_set (qstr::vr_ad_pellet_spread, qstr::n0);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 6);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 4.0f, 0.0f, 6.0f);
		// AD_FirePellets(cVR_MainHand, 1, dir, '0 0 0', eye);
		qc::AD_FirePellets (game::self (), qk::cVR_MainHand, 1.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f), eye);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SUPER_SHOTGUN, 0, 6);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 5.0f, 0.0f, 6.0f);
		// AD_FirePellets(cVR_MainHand, 7, dir, '0 0 0', eye);
		qc::AD_FirePellets (game::self (), qk::cVR_MainHand, 7.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f), eye);
		// cvar_set("vr_ad_pellet_spread", ftos(spread));
		bi::cvar_set (qstr::vr_ad_pellet_spread, Str (QI (bi::ftos (spread).bits ())));
		// self = os;
	}
	// self.cnt = 1;
	game::self ().set (&qfields::cnt, 1.0f);
	// self.nextthink = time + 0.4;
	game::self ().set (&qfields::nextthink, G->time + 0.400000006f);
	// };
}

// vr_ad_shots_test.qc:295
void AD_PelletMatTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PelletMatTest);
	int r;
	glm::vec3 fw, rt, v0;
	// VR_Test_BeginFlags("adpellets", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::adpellets, qk::VR_TEST_LOUD);
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// vector fw = v_forward, rt = v_right;
	fw = G->v_forward;
	rt = G->v_right;
	// VR_FuelTank_TestWearer(p, WID_ADPYRO, 160);
	qc::VR_FuelTank_TestWearer (p, 26.0f, 160.0f);
	// adpellets_crate = AD_TestSpawn("vr_crate", vr_crate, p.origin + fw * 110 - rt * 70 + '0 0 -8');
	v0 = E (p)->origin + (fw * 110.0f);
	G->adpellets_crate = qc::AD_TestSpawn (qstr::vr_crate, G->vr_crate, (v0 - (rt * 70.0f)) + glm::vec3 (0.0f, 0.0f, -8.0f));
	// adpellets_grunt = AD_TestSpawn("monster_army", monster_army, p.origin + fw * 130 + rt * 80);
	v0 = E (p)->origin + (fw * 130.0f);
	G->adpellets_grunt = qc::AD_TestSpawn (qstr::monster_army, G->monster_army, v0 + (rt * 80.0f));
	// setsize(adpellets_grunt, '-16 -16 -24', '16 16 32');
	bi::setsize (G->adpellets_grunt, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// adpellets_grunt.flags = adpellets_grunt.flags | FL_MONSTER | FL_ONGROUND;
	G->adpellets_grunt.set (&qfields::flags,
	                        (float)((int)(float)((int)E (G->adpellets_grunt)->flags | (int)qk::FL_MONSTER) |
	                                (int)qk::FL_ONGROUND));
	// adpellets_grunt.solid = SOLID_SLIDEBOX;
	G->adpellets_grunt.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// adpellets_grunt.movetype = MOVETYPE_STEP;
	G->adpellets_grunt.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// adpellets_grunt.think = SUB_Null;
	G->adpellets_grunt.set (&qfields::think, G->SUB_Null);
	// adpellets_grunt.nextthink = -1;
	G->adpellets_grunt.set (&qfields::nextthink, -1.0f);
	// adpellets_grunt.takedamage = DAMAGE_AIM;
	G->adpellets_grunt.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// adpellets_grunt.health = 10000;
	G->adpellets_grunt.set (&qfields::health, 10000.0f);
	// setorigin(adpellets_grunt, adpellets_grunt.origin);
	bi::setorigin (G->adpellets_grunt, E (G->adpellets_grunt)->origin);
	// entity r = spawn();
	r = bi::spawn ().ofs ();
	// r.owner = p;
	Ent (r).set (&qfields::owner, p);
	// r.think = AD_PelletMat_Step;
	Ent (r).set (&qfields::think, G->AD_PelletMat_Step);
	// r.nextthink = time + 0.5;
	Ent (r).set (&qfields::nextthink, G->time + 0.5f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void AD_ShotsPain ()
{
	float* const qg = qcvm->globals;
	qc::AD_ShotsPain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void AD_ShotsReport ()
{
	float* const qg = qcvm->globals;
	qc::AD_ShotsReport (game::self ());
	QCPP_DONEG ();
}
void AD_ShotsFire ()
{
	float* const qg = qcvm->globals;
	qc::AD_ShotsFire ();
	QCPP_DONEG ();
}
void AD_ShotsTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_ShotsTest (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void AD_PelletMat_Step ()
{
	float* const qg = qcvm->globals;
	qc::AD_PelletMat_Step ();
	QCPP_DONEG ();
}
void AD_PelletMatTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_PelletMatTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
