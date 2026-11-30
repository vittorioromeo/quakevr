// vr_ad_shots_test.cpp -- the game code of QuakeC's vr_ad_shots_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/ad_ai.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_classtype = 3226;
constexpr int vr_ad_shotserial = 3904;
constexpr int vr_ad_shotweapon = 3905;
constexpr int vr_ad_shotpellets = 3906;
constexpr int vr_ad_shotfrom = 3908;
constexpr int vr_ad_shothand = 3907;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int vr_laser_damage = 2335;
constexpr int touch = 42;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int frame = 30;
constexpr int ad_th_pain = 3028;
constexpr int th_pain = 467;
constexpr int nextthink2 = 123;
constexpr int think2 = 122;
constexpr int takedamage = 59;
constexpr int health = 48;
constexpr int enemy = 75;
constexpr int weapon = 50;
constexpr int count = 527;
constexpr int dmg = 518;
constexpr int cnt = 519;
} // namespace fld
namespace qb
{
constexpr int ragdolllimbs = 184;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int isragdoll = 149;
constexpr int ragdollcut = 181;
constexpr int limbplace = 186;
constexpr int traceline = 15;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int drawnbounds = 202;
} // namespace qb
} // namespace

namespace qc
{

// vr_ad_shots_test.qc:6
void AD_ShotsPain (int, float)
{
	QCPP_ENTERF(19758, 1);
	// void(entity attacker, float damage) AD_ShotsPain = {};
	QCPP_LEAVE(); return;
}

// vr_ad_shots_test.qc:8
void AD_ShotsReport ()
{
	QCPP_ENTERF(19759, 7);
	float t0, t1, t2;
	int g_;
	// entity g = self.enemy;
	g_ = E(G->self)->enemy;
	// self.weapon, self.count, g.health, self.dmg - g.health, g.vr_headless,
	t0 = E(G->self)->dmg - E(g_)->health;
	// (ragdolllimbs(g, 2) & 2047), g.vr_gib || g.ad_gibbed));
	t1 = (float)((int)QBUILTINF(qb::ragdolllimbs, g_, 2.0f) & (int)2047.0f);
	t2 = E(g_)->vr_gib;
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70946, "adshots-test: mode %g region %g health %g damage %g head %g ..."), E(G->self)->weapon, E(G->self)->count, E(g_)->health, t0, E(g_)->vr_headless, t1, float(t2 || E(g_)->ad_gibbed)));
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_shots_test.qc:17
void AD_ShotsFire ()
{
	QCPP_ENTERF(19760, 9);
	float distance, ternary_77512, found, pass, headClear, ternary_77525, elevation, angle, along, head, limb, oldclass, oldsize, count, ternary_77546, spread, t0, t1;
	int report, p, g_, laser;
	glm::vec3 at, dir, ternary, from, headAt, ternary_77519, away, trial, flight, toHead, v0;
	// entity report = self, p = self.owner, g = self.enemy;
	report = G->self;
	p = E(G->self)->owner;
	g_ = E(G->self)->enemy;
	// self = p;
	G->self = p;
	// vector at = g.origin + '0 0 12';
	at = E(g_)->origin + glm::vec3(0.0f, 0.0f, 12.0f);
	// if(report.count == 0)
	if (E(report)->count == 0.0f)
	{
		// VR_Decap_HeadZone(g);
		qc::VR_Decap_HeadZone(g_);
		// makevectors(g.angles);
		QBUILTIN(qb::makevectors, E(g_)->angles);
		// at = g.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
		v0 = E(g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide(G->v_forward);
		at = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * G->xHeadUp);
		// if(isragdoll(g)) at = ragdollcut(g, 6);
		t0 = QBUILTINF(qb::isragdoll, g_) != 0.0f;
		if (QI(t0))
		{
			at = QBUILTINV(qb::ragdollcut, g_, 6.0f);
		}
		// if(report.count == 1) at = limbplace(g, 5, 3);
	}
	if (E(report)->count == 1.0f)
	{
		at = QBUILTINV(qb::limbplace, g_, 5.0f, 3.0f);
	}
	// if(report.count == 3) at = limbplace(g, 8, 3);
	if (E(report)->count == 3.0f)
	{
		at = QBUILTINV(qb::limbplace, g_, 8.0f, 3.0f);
	}
	// vector dir = report.count == 2 ? '1 0 0' : '-1 0 0';
	if (E(report)->count == 2.0f)
	{
		ternary = glm::vec3(1.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = glm::vec3(-1.0f, 0.0f, 0.0f);
	}
	dir = ternary;
	// if(isragdoll(g) && report.count == 2) at = limbplace(g, 1, 3);
	t0 = QBUILTINF(qb::isragdoll, g_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(report)->count == 2.0f;
	}
	if (t0 && t1)
	{
		at = QBUILTINV(qb::limbplace, g_, 1.0f, 3.0f);
	}
	// float distance = isragdoll(g) ? 20 : 64;
	t0 = QBUILTINF(qb::isragdoll, g_) != 0.0f;
	if (QI(t0))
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
	t0 = QBUILTINF(qb::isragdoll, g_) != 0.0f;
	if (QI(t0))
	{
		v0 = QBUILTINV(qb::ragdollcut, g_, 6.0f);
		ternary_77519 = v0;
	}
	else
	{
		ternary_77519 = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	headAt = ternary_77519;
	// if(isragdoll(g))
	t0 = QBUILTINF(qb::isragdoll, g_) != 0.0f;
	if (QI(t0))
	{
		// float found = FALSE;
		found = 0.0f;
		// for(float pass = 0; pass < 2 && !found; pass++)
		pass = 0.0f;
		for (;;)
		{
			QCPP_LOOP(4);
			t1 = !found;
			if (!((pass < 2.0f) && t1)) break;
			// float headClear = (pass == 0 && report.count == 1 && !cvar_hget(cvarh_scratch4)) ? 12 : 0;
			t0 = pass == 0.0f;
			if (QI(t0))
			{
				t1 = E(report)->count == 1.0f;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = !qbi::cvar_hget(G->cvarh_scratch4);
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
				QCPP_LOOP(4);
				if (!((elevation < 3.0f) && (!found))) break;
				// for(float angle = 0; angle < 16 && !found; angle++)
				angle = 0.0f;
				for (;;)
				{
					QCPP_LOOP(4);
					t1 = !found;
					if (!((angle < 16.0f) && t1)) break;
					// makevectors('0 1 0' * angle * 22.5);
					QBUILTIN(qb::makevectors, (glm::vec3(0.0f, 1.0f, 0.0f) * angle) * 22.5f);
					// vector away = normalize(v_forward + '0 0 1' * elevation);
					away = qbi::normalize(G->v_forward + (glm::vec3(0.0f, 0.0f, 1.0f) * elevation));
					// vector trial = at + away * distance;
					trial = at + (away * distance);
					// vector flight = normalize(at - trial);
					flight = qbi::normalize(at - trial);
					// traceline(trial, at + flight * 8, MOVE_HITMODEL | MOVE_HITGIBS, p);
					QBUILTIN(qb::traceline, trial, at + (flight * 8.0f), 768.0f, p);
					// if(trace_ent != g || trace_startsolid) continue;
					if ((G->trace_ent != g_) || G->trace_startsolid)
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
							F(OFS_RETURN) = qbi::vlen(at - trial);
							along = qbi::max_(0.0f, qbi::min_(F(OFS_RETURN), qdot(toHead, flight)));
							// if(vlen(toHead - flight * along) < headClear) continue; // (the head too near its way)
							t0 = qbi::vlen(toHead - (flight * along)) < headClear;
							if (QI(t0))
							{
								goto s640519;
							}
							// float head = VR_Decap_OnHead(g, trace_endpos, flight);
						}
						head = qc::VR_Decap_OnHead(g_, G->trace_endpos, flight);
						// float limb = VR_Limb_At(g, trace_endpos);
						limb = qc::VR_Limb_At(g_, G->trace_endpos);
						// if((report.count == 0 && head) || (report.count == 1 && limb == 5) ||
						t0 = (E(report)->count == 0.0f) && head;
						if (!QI(t0))
						{
							t1 = (E(report)->count == 1.0f) && (limb == 5.0f);
						}
						t0 = t0 || t1;
						if (!QI(t0))
						{
							// (report.count == 2 && !head && limb < 0))
							t1 = (E(report)->count == 2.0f) && (!head);
							t1 = t1 && (limb < 0.0f);
						}
						if (t0 || t1)
						{
							// from = trial;
							from = trial;
							// dir = flight;
							dir = flight;
							// found = TRUE;
							found = G->TRUE_;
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
		if (!QI(found))
		{
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70947, "adshots-test: FAIL no clear corpse region %g\n"), E(report)->count));
		}
		// traceline(from, at + dir * 16, MOVE_HITMODEL | MOVE_HITGIBS, p);
	}
	QBUILTIN(qb::traceline, from, at + (dir * 16.0f), 768.0f, p);
	// bprint(sprintf("adshots-test: trace model %s hit %s frac %.2f size %v\n", g.model, trace_ent.classname, trace_fraction, g.size));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70948, "adshots-test: trace model %s hit %s frac %.2f size %v\n"), QF(E(g_)->model), QF(E(G->trace_ent)->classname), G->trace_fraction, E(g_)->size));
	// if(report.weapon < 54)
	if (E(report)->weapon < 54.0f)
	{
		// vr_sgib_blastserial++;
		G->vr_sgib_blastserial = G->vr_sgib_blastserial + 1.0f;
		// float oldclass = p.ad_classtype, oldsize = ad_playerprojsize;
		oldclass = E(p)->ad_classtype;
		oldsize = G->ad_playerprojsize;
		// if(cvar_hget(cvarh_scratch4))
		t0 = qbi::cvar_hget(G->cvarh_scratch4) != 0.0f;
		if (QI(t0))
		{
			// p.ad_classtype = ad_CT_PLAYER;
			QSETF(p, fld::ad_classtype, 640556, G->AID_PLASMA_);
			// ad_playerprojsize = 1;
			G->ad_playerprojsize = 1.0f;
		}
		// float count = cvar_hget(cvarh_scratch3);
		count = qbi::cvar_hget(G->cvarh_scratch3);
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
			qc::VRGiveEntWeapon(p, G->TRUE_, ternary_77546, 0.0f, 30.0f);
			// float spread = cvar_hget(cvarh_vr_ad_pellet_spread);
			spread = qbi::cvar_hget(G->cvarh_vr_ad_pellet_spread);
			// cvar_set("vr_ad_pellet_spread", "0");
			QBUILTIN(qb::cvar_set, QSTR(51132, "vr_ad_pellet_spread"), QSTR(53525, "0"));
			// AD_FirePellets(cVR_MainHand, count, dir, '0 0 0', from);
			qc::AD_FirePellets(G->TRUE_, count, dir, glm::vec3(0.0f, 0.0f, 0.0f), from);
			// cvar_set("vr_ad_pellet_spread", ftos(spread));
			QBUILTIN(qb::ftos, spread);
			QBUILTIN(qb::cvar_set, QSTR(51132, "vr_ad_pellet_spread"), F(OFS_RETURN));
			// else
			// ad_Launch_Bullet(from, dir, ad_CT_PROJ_SG, 1000);
		}
		else
		{
			qc::ad_Launch_Bullet(from, dir, G->ad_CT_PROJ_SG, 1000.0f);
			// ad_newmis.vr_ad_shotserial = vr_sgib_blastserial;
			QSETF(G->ad_newmis, fld::vr_ad_shotserial, 640598, G->vr_sgib_blastserial);
			// ad_newmis.vr_ad_shotweapon = QVR_DECAP_SHOTGUN;
			QSETF(G->ad_newmis, fld::vr_ad_shotweapon, 640600, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// ad_newmis.vr_ad_shotpellets = 1;
			QSETF(G->ad_newmis, fld::vr_ad_shotpellets, 640602, 1.0f);
			// ad_newmis.vr_ad_shotfrom = from;
			QSETV3(G->ad_newmis, fld::vr_ad_shotfrom, 640604, from);
			// ad_newmis.vr_ad_shothand = cVR_MainHand;
			QSETF(G->ad_newmis, fld::vr_ad_shothand, 640606, G->TRUE_);
			// p.ad_classtype = oldclass;
		}
		QSETF(p, fld::ad_classtype, 640608, oldclass);
		// ad_playerprojsize = oldsize;
		G->ad_playerprojsize = oldsize;
		// ad_newmis.vr_ad_shotweapon, ad_newmis.vr_ad_shotpellets));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70949, "adshots-test: pellet movetype %g shot %g pellets %g\n"), E(G->ad_newmis)->movetype, E(G->ad_newmis)->vr_ad_shotweapon, E(G->ad_newmis)->vr_ad_shotpellets));
		// else
		// entity laser = spawn();
	}
	else
	{
		laser = QBUILTINI(qb::spawn);
		// laser.owner = p;
		QSETI(laser, fld::owner, 640621, p);
		// laser.classname = "rifle_laser";
		QSETI(laser, fld::classname, 640623, QSTR(58107, "rifle_laser"));
		// laser.movetype = MOVETYPE_FLYMISSILE;
		QSETF(laser, fld::movetype, 640625, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// laser.solid = SOLID_BBOX;
		QSETF(laser, fld::solid, 640627, G->VR_ATT_DAGGER_);
		// laser.velocity = dir * 1000;
		QSETV3(laser, fld::velocity, 640630, dir * 1000.0f);
		// laser.angles = vectoangles(dir);
		QBUILTIN(qb::vectoangles, dir);
		QSETV3(laser, fld::angles, 640634, QV(OFS_RETURN));
		// laser.vr_laser_damage = 18;
		QSETF(laser, fld::vr_laser_damage, 640636, 18.0f);
		// laser.touch = VR_RifleLaser_Touch;
		QSETI(laser, fld::touch, 640638, G->VR_RifleLaser_Touch);
		// laser.think = SUB_Remove;
		QSETI(laser, fld::think, 640640, G->SUB_Remove);
		// laser.nextthink = time + 1;
		QSETF(laser, fld::nextthink, 640643, G->time + 1.0f);
		// setmodel(laser, "progs/laser.mdl");
		QBUILTIN(qb::setmodel, laser, QSTR(55587, "progs/laser.mdl"));
		// setsize(laser, '0 0 0', '0 0 0');
		QBUILTIN(qb::setsize, laser, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(laser, from);
		QBUILTIN(qb::setorigin, laser, from);
		// bprint(sprintf("adshots-test: flight mode %g region %g at %v bone %g\n", report.weapon, report.count, at, VR_Limb_At(g, at)));
	}
	F(OFS_RETURN) = qc::VR_Limb_At(g_, at);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70950, "adshots-test: flight mode %g region %g at %v bone %g\n"), E(report)->weapon, E(report)->count, at, F(OFS_RETURN)));
	// self = report;
	G->self = report;
	// report.think = AD_ShotsReport;
	QSETI(report, fld::think, 640667, G->AD_ShotsReport);
	// report.nextthink = time + 0.25;
	QSETF(report, fld::nextthink, 640670, G->time + 0.25f);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_shots_test.qc:132
void AD_ShotsTest (float request, int p)
{
	QCPP_ENTERF(19761, 4);
	float ad, corpse, ternary_77512, ternary_77514, playerSpeed, enemySpeed, pmul, emul, pok, eok, bat, t0;
	int os, g_, ternary_77511, r, shooter, ternary_77522, shooter_77523, g__77524, rocket;
	glm::vec3 at, ternary, v0;
	// entity os = self;
	os = G->self;
	// self = p;
	G->self = p;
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
		v0 = E(p)->origin;
		if (corpse != 0.0f)
		{
			ternary = glm::vec3(200.0f, 0.0f, 0.0f);
		}
		else
		{
			ternary = glm::vec3(200.0f, 0.0f, 80.0f);
		}
		at = v0 + ternary;
		// entity g = AD_TestSpawn("monster_army", ad ? ad_monster_army : monster_army, at);
		if (ad != 0.0f)
		{
			ternary_77511 = G->ad_monster_army;
		}
		else
		{
			ternary_77511 = G->monster_army;
		}
		g_ = qc::AD_TestSpawn(QSTR(53651, "monster_army"), ternary_77511, at);
		// if(g.mdl != "") setmodel(g, g.mdl);
		if (QI(QCPP_SNE(E(g_)->mdl, QSTR(53425, ""))))
		{
			QBUILTIN(qb::setmodel, g_, QF(E(g_)->mdl));
		}
		// setsize(g, '-16 -16 -24', '16 16 32');
		QBUILTIN(qb::setsize, g_, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
		// g.flags = g.flags | FL_MONSTER | FL_ONGROUND;
		QSETF(g_, fld::flags, 640721, (float)((int)(float)((int)E(g_)->flags | (int)G->FL_MONSTER_) | (int)G->FL_ONGROUND_));
		// g.angles = '0 0 0';
		QSETV3(g_, fld::angles, 640723, glm::vec3(0.0f, 0.0f, 0.0f));
		// g.frame = 0;
		QSETF(g_, fld::frame, 640725, 0.0f);
		// g.solid = SOLID_SLIDEBOX;
		QSETF(g_, fld::solid, 640727, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// g.movetype = MOVETYPE_STEP;
		QSETF(g_, fld::movetype, 640729, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// g.think = SUB_Null;
		QSETI(g_, fld::think, 640731, G->SUB_Null);
		// g.nextthink = -1;
		QSETF(g_, fld::nextthink, 640733, -1.0f);
		// if(ad) g.ad_th_pain = AD_TestPelletPain;
		if (ad != 0.0f)
		{
			QSETI(g_, fld::ad_th_pain, 640737, G->AD_TestPelletPain);
		}
		// g.th_pain = AD_ShotsPain;
		QSETI(g_, fld::th_pain, 640739, G->AD_ShotsPain);
		// g.nextthink2 = 0;
		QSETF(g_, fld::nextthink2, 640741, 0.0f);
		// g.think2 = SUB_Null;
		QSETI(g_, fld::think2, 640743, G->SUB_Null);
		// g.takedamage = DAMAGE_AIM;
		QSETF(g_, fld::takedamage, 640745, G->VR_ATT_DAGGER_);
		// g.health = cvar_hget(cvarh_scratch2) ? 10000 : 1;
		t0 = qbi::cvar_hget(G->cvarh_scratch2) != 0.0f;
		if (QI(t0))
		{
			ternary_77512 = 10000.0f;
		}
		else
		{
			ternary_77512 = 1.0f;
		}
		QSETF(g_, fld::health, 640754, ternary_77512);
		// if(corpse)
		if (corpse != 0.0f)
		{
			// T_Damage(g, g, p, g.health + 1);
			qc::T_Damage(g_, g_, p, E(g_)->health + 1.0f);
		}
		// setorigin(g, g.origin);
		QBUILTIN(qb::setorigin, g_, E(g_)->origin);
		// entity r = spawn();
		r = QBUILTINI(qb::spawn);
		// r.enemy = g;
		QSETI(r, fld::enemy, 640770, g_);
		// r.owner = p;
		QSETI(r, fld::owner, 640772, p);
		// r.weapon = request;
		QSETF(r, fld::weapon, 640774, request);
		// r.count = cvar_hget(cvarh_scratch1);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_scratch1);
		QSETF(r, fld::count, 640778, F(OFS_RETURN));
		// r.dmg = g.health;
		QSETF(r, fld::dmg, 640781, E(g_)->health);
		// r.think = AD_ShotsFire;
		QSETI(r, fld::think, 640783, G->AD_ShotsFire);
		// r.nextthink = time + (corpse ? 2.5 : 0.1);
		if (corpse != 0.0f)
		{
			ternary_77514 = 2.5f;
		}
		else
		{
			ternary_77514 = 0.100000001f;
		}
		QSETF(r, fld::nextthink, 640791, G->time + ternary_77514);
		// else if(request == 58)
	}
	else if (request == 58.0f)
	{
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 6);
		qc::VRGiveEntWeapon(p, G->TRUE_, 4.0f, 0.0f, 6.0f);
		// AD_FirePellets(cVR_MainHand, 1, '1 0 0', '0 0 0', p.origin + '40 0 80');
		qc::AD_FirePellets(G->TRUE_, 1.0f, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), E(p)->origin + glm::vec3(40.0f, 0.0f, 80.0f));
		// float playerSpeed = vlen(ad_newmis.velocity);
		playerSpeed = qbi::vlen(E(G->ad_newmis)->velocity);
		// entity shooter = spawn();
		shooter = QBUILTINI(qb::spawn);
		// shooter.flags = FL_MONSTER;
		QSETF(shooter, fld::flags, 640815, G->FL_MONSTER_);
		// self = shooter;
		G->self = shooter;
		// AD_EnemyPellets(1, '1 0 0', '0 0 0', p.origin + '40 0 120');
		qc::AD_EnemyPellets(1.0f, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), E(p)->origin + glm::vec3(40.0f, 0.0f, 120.0f));
		// float enemySpeed = vlen(ad_newmis.velocity);
		enemySpeed = qbi::vlen(E(G->ad_newmis)->velocity);
		// bprint(sprintf("adshots-test: speeds player %.0f enemy %.0f\n", playerSpeed, enemySpeed));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70960, "adshots-test: speeds player %.0f enemy %.0f\n"), playerSpeed, enemySpeed));
		// float pmul = VR_AD_SHELL_FASTER * max(0.1, cvar_hget(cvarh_vr_ad_pellet_speed));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_ad_pellet_speed);
		pmul = G->VR_MELEE_GUN_BUTT_ * qbi::max_(0.100000001f, F(OFS_RETURN));
		// float emul = VR_AD_SHELL_FASTER * max(0.1, cvar_hget(cvarh_vr_ad_enemy_pellet_speed));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_ad_enemy_pellet_speed);
		emul = G->VR_MELEE_GUN_BUTT_ * qbi::max_(0.100000001f, F(OFS_RETURN));
		// float pok = fabs(playerSpeed - ad_SPEED_PLAYERSG * pmul) <= 10 * pmul + 1;
		pok = qbi::fabs(playerSpeed - (G->VR_LEAN_RANGE_ * pmul)) <= ((10.0f * pmul) + 1.0f);
		// float eok = fabs(enemySpeed - (ad_SPEED_MONSG + skill * ad_SPEED_MONSGMULT) * emul) <= 10 * emul + 1;
		eok = qbi::fabs(enemySpeed - ((G->ad_DEF_GRAVITY + (G->skill * G->MIN_CHARMER_DISTANCE_)) * emul)) <= ((10.0f * emul) + 1.0f);
		// (pok && eok) ? "PASS" : "FAIL", playerSpeed, ad_SPEED_PLAYERSG, pmul, enemySpeed,
		if (pok && eok)
		{
			ternary_77522 = QSTR(53506, "PASS");
		}
		else
		{
			ternary_77522 = QSTR(53507, "FAIL");
			// ad_SPEED_MONSG + skill * ad_SPEED_MONSGMULT, emul));
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70961, "adshots-test: speed %s player %.0f (AD %g x %.2f) enemy %.0f..."), ternary_77522, playerSpeed, G->VR_LEAN_RANGE_, pmul, enemySpeed, G->ad_DEF_GRAVITY + (G->skill * G->MIN_CHARMER_DISTANCE_), emul));
		// remove(shooter);
		QBUILTIN(qb::remove, shooter);
		// else
		// entity shooter = spawn();
	}
	else
	{
		shooter_77523 = QBUILTINI(qb::spawn);
		// shooter.flags = FL_MONSTER;
		QSETF(shooter_77523, fld::flags, 640884, G->FL_MONSTER_);
		// shooter.enemy = p;
		QSETI(shooter_77523, fld::enemy, 640886, p);
		// shooter.health = 100;
		QSETF(shooter_77523, fld::health, 640888, 100.0f);
		// self = shooter;
		G->self = shooter_77523;
		// if(request == 59)
		if (request == 59.0f)
		{
			// ad_Launch_Grenade(p.origin + '100 0 80', '0 0 100', '100 100 100', ad_CT_PROJ_GLMON);
			qc::ad_Launch_Grenade(E(p)->origin + glm::vec3(100.0f, 0.0f, 80.0f), glm::vec3(0.0f, 0.0f, 100.0f), glm::vec3(100.0f, 100.0f, 100.0f), G->ad_CT_PROJ_GLMON);
			// entity g = ad_newmis;
			g__77524 = G->ad_newmis;
			// g.model, g.vr_grenade, (g.flags & FL_FORCEGRABBABLE) != 0, g.vr_rigid, g.vr_shootnade,
			t0 = (float)((int)E(g__77524)->flags & (int)G->FL_FORCEGRABBABLE_) != 0.0f;
			// drawnbounds(g, 1) - drawnbounds(g, 0)));
			QBUILTIN(qb::drawnbounds, g__77524, 1.0f);
			v0 = QV(OFS_RETURN);
			v0 = v0 - QBUILTINV(qb::drawnbounds, g__77524, 0.0f);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70965, "adshots-test: grenade model %s catch %g force %g rigid %g sh..."), QF(E(g__77524)->model), E(g__77524)->vr_grenade, t0, E(g__77524)->vr_rigid, E(g__77524)->vr_shootnade, v0));
			// bprint(sprintf(" hull %v fuse %.2f\n", g.size, g.vr_gren_fuse - time));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70966, " hull %v fuse %.2f\n"), E(g__77524)->size, E(g__77524)->vr_gren_fuse - G->time));
			// self = p;
			G->self = p;
			// float bat = VR_GrenShot_Damage(g, p, p, 10, TRUE);
			bat = qc::VR_GrenShot_Damage(g__77524, p, p, 10.0f, G->TRUE_);
			// bprint(sprintf("adshots-test: grenade bat %g speed %.1f spent %g\n", bat, vlen(g.velocity), g.vr_shot_off));
			F(OFS_RETURN) = qbi::vlen(E(g__77524)->velocity);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70967, "adshots-test: grenade bat %g speed %.1f spent %g\n"), bat, F(OFS_RETURN), E(g__77524)->vr_shot_off));
			// VR_Carry_Start(p, cVR_MainHand, g);
			qc::VR_Carry_Start(p, G->TRUE_, g__77524);
			// bprint(sprintf("adshots-test: grenade grabbed %g\n", g.carry_player == p));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70968, "adshots-test: grenade grabbed %g\n"), float(E(g__77524)->carry_player == p)));
			// else
			// ad_Launch_Missile(p.origin + '200 0 100', '0 1 0', '0 0 0', ad_CT_PROJ_ARMY, 200);
		}
		else
		{
			qc::ad_Launch_Missile(E(p)->origin + glm::vec3(200.0f, 0.0f, 100.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_ARMY, 200.0f);
			// entity rocket = ad_newmis;
			rocket = G->ad_newmis;
			// rocket.vr_shootnade, rocket.vr_shot_radius, rocket.takedamage, rocket.ad_attack_rage));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70972, "adshots-test: rocket shoot %g radius %.1f damage %g steering..."), E(rocket)->vr_shootnade, E(rocket)->vr_shot_radius, E(rocket)->takedamage, E(rocket)->ad_attack_rage));
			// self = p;
			G->self = p;
			// VR_Test_Fire(10, rocket.origin);
			qc::VR_Test_Fire(10.0f, E(rocket)->origin);
			// rocket.vr_shot_boom == VR_AD_RocketBoom));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70973, "adshots-test: rocket intercepted %g callback %g\n"), E(rocket)->vr_shot_off, float(E(rocket)->vr_shot_boom == G->VR_AD_RocketBoom)));
			// shooter.think = SUB_Remove;
		}
		QSETI(shooter_77523, fld::think, 640986, G->SUB_Remove);
		// shooter.nextthink = time + 5;
		QSETF(shooter_77523, fld::nextthink, 640989, G->time + 5.0f);
		// self = os;
	}
	G->self = os;
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_shots_test.qc:238
void AD_PelletMat_Step ()
{
	QCPP_ENTERF(19762, 5);
	float k, metal, wood, blood, elsewhere, ok, spread, t0;
	int p, what, ternary, ternary_77507, ternary_77509, ternary_77510, ternary_77511, t, ternary_77513, ternary_77514, os;
	glm::vec3 eye, at, dir;
	// entity p = self.owner;
	p = E(G->self)->owner;
	// float k = self.count; // the target: 0 the tank, 1 the crate, 2 the grunt; then its check
	k = E(G->self)->count;
	// if(self.cnt)
	if (E(G->self)->cnt != 0.0f)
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
			ternary = QSTR(70974, "worn tank");
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77507 = QSTR(70975, "wooden crate");
			}
			else
			{
				ternary_77507 = QSTR(55662, "grunt");
			}
			ternary = ternary_77507;
		}
		what = ternary;
		// float ok = k == 0 ? (metal > 0 && blood == 0) : (k == 1 ? (wood > 0 && blood == 0) : (blood > 0 && metal == 0));
		if (k == 0.0f)
		{
			ternary_77509 = QI((metal > 0.0f) && (blood == 0.0f));
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77510 = QI((wood > 0.0f) && (blood == 0.0f));
			}
			else
			{
				ternary_77510 = QI((blood > 0.0f) && (metal == 0.0f));
			}
			ternary_77509 = ternary_77510;
		}
		ok = QF(ternary_77509);
		// VR_Test_Count(ok);
		qc::VR_Test_Count(ok);
		// blood, elsewhere, ok ? "PASS" : "FAIL"));
		if (ok != 0.0f)
		{
			ternary_77511 = QSTR(53506, "PASS");
		}
		else
		{
			ternary_77511 = QSTR(53507, "FAIL");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70976, "adpellets: %s: sparks %g, splinters %g, blood on it %g (else..."), what, metal, wood, blood, elsewhere, ternary_77511));
		// self.cnt = 0;
		QSETF(G->self, fld::cnt, 641049, 0.0f);
		// self.count = k + 1;
		QSETF(G->self, fld::count, 641052, k + 1.0f);
		// if(self.count > 2)
		if (E(G->self)->count > 2.0f)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict();
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 641062, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// entity t = k == 0 ? VR_FuelTank_TestWorn(p) : (k == 1 ? adpellets_crate : adpellets_grunt);
	if (k == 0.0f)
	{
		t0 = QF(qc::VR_FuelTank_TestWorn(p));
		ternary_77513 = QI(t0);
	}
	else
	{
		if (k == 1.0f)
		{
			ternary_77514 = G->adpellets_crate;
		}
		else
		{
			ternary_77514 = G->adpellets_grunt;
		}
		ternary_77513 = ternary_77514;
	}
	t = ternary_77513;
	// if(!t)
	if (!t)
	{
		// bprint(sprintf("adpellets: target %g missing: FAIL\n", k));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70977, "adpellets: target %g missing: FAIL\n"), k));
		// VR_Test_Count(FALSE);
		qc::VR_Test_Count(G->cVR_OffHand);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// adpellets_metal = vr_metal_hits;
	G->adpellets_metal = G->vr_metal_hits;
	// adpellets_wood = vr_splinters_sent;
	G->adpellets_wood = G->vr_splinters_sent;
	// adpellets_blood = vr_ad_blood_sent;
	G->adpellets_blood = G->vr_ad_blood_sent;
	// vr_ad_blood_watch = t;
	G->vr_ad_blood_watch = t;
	// vr_ad_blood_watched = 0;
	G->vr_ad_blood_watched = 0.0f;
	// entity os = self;
	os = G->self;
	// self = p;
	G->self = p;
	// vector eye = p.origin + p.view_ofs;
	eye = E(p)->origin + E(p)->view_ofs;
	// vector at = (t.absmin + t.absmax) * 0.5;
	at = (E(t)->absmin + E(t)->absmax) * 0.5f;
	// vector dir = normalize(at - eye);
	dir = qbi::normalize(at - eye);
	// float spread = cvar_hget(cvarh_vr_ad_pellet_spread);
	spread = qbi::cvar_hget(G->cvarh_vr_ad_pellet_spread);
	// cvar_set("vr_ad_pellet_spread", "0");
	QBUILTIN(qb::cvar_set, QSTR(51132, "vr_ad_pellet_spread"), QSTR(53525, "0"));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 6);
	qc::VRGiveEntWeapon(p, G->TRUE_, 4.0f, 0.0f, 6.0f);
	// AD_FirePellets(cVR_MainHand, 1, dir, '0 0 0', eye);
	qc::AD_FirePellets(G->TRUE_, 1.0f, dir, glm::vec3(0.0f, 0.0f, 0.0f), eye);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SUPER_SHOTGUN, 0, 6);
	qc::VRGiveEntWeapon(p, G->TRUE_, 5.0f, 0.0f, 6.0f);
	// AD_FirePellets(cVR_MainHand, 7, dir, '0 0 0', eye);
	qc::AD_FirePellets(G->TRUE_, 7.0f, dir, glm::vec3(0.0f, 0.0f, 0.0f), eye);
	// cvar_set("vr_ad_pellet_spread", ftos(spread));
	QBUILTIN(qb::ftos, spread);
	QBUILTIN(qb::cvar_set, QSTR(51132, "vr_ad_pellet_spread"), F(OFS_RETURN));
	// self = os;
	G->self = os;
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 641144, 1.0f);
	// self.nextthink = time + 0.4;
	QSETF(G->self, fld::nextthink, 641147, G->time + 0.400000006f);
	// };
	QCPP_LEAVE(); return;
}

// vr_ad_shots_test.qc:295
void AD_PelletMatTest (int p)
{
	QCPP_ENTERF(19763, 3);
	int r;
	glm::vec3 fw, rt, v0;
	// VR_Test_BeginFlags("adpellets", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(70978, "adpellets"), G->TRUE_);
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// vector fw = v_forward, rt = v_right;
	fw = G->v_forward;
	rt = G->v_right;
	// VR_FuelTank_TestWearer(p, WID_ADPYRO, 160);
	qc::VR_FuelTank_TestWearer(p, 26.0f, 160.0f);
	// adpellets_crate = AD_TestSpawn("vr_crate", vr_crate, p.origin + fw * 110 - rt * 70 + '0 0 -8');
	v0 = E(p)->origin + (fw * 110.0f);
	G->adpellets_crate = qc::AD_TestSpawn(QSTR(55168, "vr_crate"), G->vr_crate, (v0 - (rt * 70.0f)) + glm::vec3(0.0f, 0.0f, -8.0f));
	// adpellets_grunt = AD_TestSpawn("monster_army", monster_army, p.origin + fw * 130 + rt * 80);
	v0 = E(p)->origin + (fw * 130.0f);
	G->adpellets_grunt = qc::AD_TestSpawn(QSTR(53651, "monster_army"), G->monster_army, v0 + (rt * 80.0f));
	// setsize(adpellets_grunt, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->adpellets_grunt, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// adpellets_grunt.flags = adpellets_grunt.flags | FL_MONSTER | FL_ONGROUND;
	QSETF(G->adpellets_grunt, fld::flags, 641190, (float)((int)(float)((int)E(G->adpellets_grunt)->flags | (int)G->FL_MONSTER_) | (int)G->FL_ONGROUND_));
	// adpellets_grunt.solid = SOLID_SLIDEBOX;
	QSETF(G->adpellets_grunt, fld::solid, 641192, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// adpellets_grunt.movetype = MOVETYPE_STEP;
	QSETF(G->adpellets_grunt, fld::movetype, 641194, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// adpellets_grunt.think = SUB_Null;
	QSETI(G->adpellets_grunt, fld::think, 641196, G->SUB_Null);
	// adpellets_grunt.nextthink = -1;
	QSETF(G->adpellets_grunt, fld::nextthink, 641198, -1.0f);
	// adpellets_grunt.takedamage = DAMAGE_AIM;
	QSETF(G->adpellets_grunt, fld::takedamage, 641200, G->VR_ATT_DAGGER_);
	// adpellets_grunt.health = 10000;
	QSETF(G->adpellets_grunt, fld::health, 641202, 10000.0f);
	// setorigin(adpellets_grunt, adpellets_grunt.origin);
	QBUILTIN(qb::setorigin, G->adpellets_grunt, E(G->adpellets_grunt)->origin);
	// entity r = spawn();
	r = QBUILTINI(qb::spawn);
	// r.owner = p;
	QSETI(r, fld::owner, 641209, p);
	// r.think = AD_PelletMat_Step;
	QSETI(r, fld::think, 641211, G->AD_PelletMat_Step);
	// r.nextthink = time + 0.5;
	QSETF(r, fld::nextthink, 641214, G->time + 0.5f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void AD_ShotsPain ()
{
	float *const qg = qcvm->globals;
	qc::AD_ShotsPain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void AD_ShotsReport ()
{
	float *const qg = qcvm->globals;
	qc::AD_ShotsReport ();
	QCPP_DONEG();
}
void AD_ShotsFire ()
{
	float *const qg = qcvm->globals;
	qc::AD_ShotsFire ();
	QCPP_DONEG();
}
void AD_ShotsTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_ShotsTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void AD_PelletMat_Step ()
{
	float *const qg = qcvm->globals;
	qc::AD_PelletMat_Step ();
	QCPP_DONEG();
}
void AD_PelletMatTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_PelletMatTest (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
