// vr_bots_test.cpp -- the game code of QuakeC's vr_bots_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_bots_test.h"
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
constexpr int attack_finished = 475;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int makevectors = 2;
constexpr int tracebox = 208;
constexpr int traceline = 15;
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int sprintf = 65;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BT_End = 20406;
constexpr int VR_BT_Place = 20407;
constexpr int VR_BT_Find = 20408;
constexpr int VR_BT_Hold = 20409;
constexpr int VR_BT_Shot = 20410;
constexpr int VR_BT_Arm = 20411;
constexpr int VR_BT_Skill = 20412;
constexpr int VR_BT_Weapons = 20413;
constexpr int VR_BT_Windup = 20414;
constexpr int VR_BT_Run = 20415;
constexpr int VR_BotsTest_Frame = 20416;
constexpr int VR_STT7_BotGoal = 20417;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_bots_test.qc:29
void ArraySet_vr_bt_rate (float indexs___, float value___)
{
	QCPP_ENTERF(25016, 2);
	// float vr_bt_rate[6]; // test 13's hit rates by case
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_bt_rate[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_bt_rate[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_bt_rate[2] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->vr_bt_rate[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->vr_bt_rate[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_bt_rate[5] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_bots_test.qc:30
void ArraySet_vr_bt_fs (float indexs___, float value___)
{
	QCPP_ENTERF(25017, 2);
	// float vr_bt_fs[6];   // ... first shots
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_bt_fs[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_bt_fs[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_bt_fs[2] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->vr_bt_fs[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->vr_bt_fs[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_bt_fs[5] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_bots_test.qc:31
void ArraySet_vr_bt_land (float indexs___, float value___)
{
	QCPP_ENTERF(25018, 2);
	// float vr_bt_land[2]; // test 15's blows' delays (default windup, none)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_bt_land[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_bt_land[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// vr_bots_test.qc:40
void VR_BT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_End, 2);
	// cvar_set("vr_bot_aim_error", ftos(vr_bt_aim));
	QBUILTIN(qb::ftos, G->vr_bt_aim);
	QBUILTIN(qb::cvar_set, QSTR(51620, "vr_bot_aim_error"), F(OFS_RETURN));
	// cvar_set("vr_bot_reaction", ftos(vr_bt_react));
	QBUILTIN(qb::ftos, G->vr_bt_react);
	QBUILTIN(qb::cvar_set, QSTR(51628, "vr_bot_reaction"), F(OFS_RETURN));
	// cvar_set("vr_bot_swing_windup", ftos(vr_bt_wind));
	QBUILTIN(qb::ftos, G->vr_bt_wind);
	QBUILTIN(qb::cvar_set, QSTR(51629, "vr_bot_swing_windup"), F(OFS_RETURN));
	// cvar_set("vr_bot_parry_chance", ftos(vr_bt_pch));
	QBUILTIN(qb::ftos, G->vr_bt_pch);
	QBUILTIN(qb::cvar_set, QSTR(51627, "vr_bot_parry_chance"), F(OFS_RETURN));
	// if(vr_dmt_bot)
	if (G->vr_dmt_bot)
	{
		// vr_dmt_bot.b_skill = vr_bt_skill;
		Ent (G->vr_dmt_bot).set (&qfields::b_skill, G->vr_bt_skill);
		// vr_dmt_bot.takedamage = DAMAGE_AIM;
		Ent (G->vr_dmt_bot).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	}
	// if(vr_dmt_human)
	if (G->vr_dmt_human)
	{
		// vr_dmt_human.health = 100;
		Ent (G->vr_dmt_human).set (&qfields::health, 100.0f);
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// cvar_set("vr_dm_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51903, "vr_dm_test"), QSTR(53525, "0"));
	// vr_bt_on = 0;
	G->vr_bt_on = 0.0f;
	// vr_bt_s = -1;
	G->vr_bt_s = -1.0f;
	// };
}

// vr_bots_test.qc:63
float VR_BT_Place (float d, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Place, 2);
	float k, ok, s;
	int h;
	glm::vec3 p;
	// entity h = vr_dmt_human;
	h = G->vr_dmt_human.ofs ();
	// for(float k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 8.0f)) break;
		// makevectors((h.angles_y + k * 45) * '0 1 0');
		QBUILTIN(qb::makevectors, (E(h)->angles.y + (k * 45.0f)) * glm::vec3(0.0f, 1.0f, 0.0f));
		// vector p = h.origin + v_forward * d;
		p = E(h)->origin + (G->v_forward * d);
		// tracebox(h.origin, VEC_HULL_MIN, VEC_HULL_MAX, p, TRUE, h);
		QBUILTIN(qb::tracebox, E(h)->origin, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, p, G->TRUE_, h);
		// float ok = ((trace_fraction == 1) && !trace_startsolid);
		ok = (G->trace_fraction == 1.0f) && (!G->trace_startsolid);
		// for(float s = -1; (s <= 1) && ok; s = s + 2)
		s = -1.0f;
		for (;;)
		{
			frame.loop (3);
			if (!((s <= 1.0f) && ok)) break;
			// tracebox(h.origin, VEC_HULL_MIN, VEC_HULL_MAX, h.origin + v_right * (side * s), TRUE, h);
			QBUILTIN(qb::tracebox, E(h)->origin, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, E(h)->origin + (G->v_right * (side * s)), G->TRUE_, h);
			// ok = ((trace_fraction == 1) && !trace_startsolid);
			ok = (G->trace_fraction == 1.0f) && (!G->trace_startsolid);
			// traceline(p + '0 0 22', h.origin + v_right * (side * s), TRUE, h);
			QBUILTIN(qb::traceline, p + glm::vec3(0.0f, 0.0f, 22.0f), E(h)->origin + (G->v_right * (side * s)), G->TRUE_, h);
			// ok = (ok && (trace_fraction == 1));
			ok = ok && (G->trace_fraction == 1.0f);
			// }
			s = s + 2.0f;
		}
		// if(ok)
		if (ok != 0.0f)
		{
			// vr_bt_spot = p;
			G->vr_bt_spot = p;
			// vr_bt_base = h.origin;
			G->vr_bt_base = E(h)->origin;
			// vr_bt_right = v_right;
			G->vr_bt_right = G->v_right;
			// vr_bt_side = side;
			G->vr_bt_side = side;
			// return TRUE;
			return G->TRUE_;
		}
		// }
		k = k + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_bots_test.qc:92
float VR_BT_Find (float two)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Find, 7);
	float t0, t1;
	int p, os;
	// vr_dmt_bot = vr_dmt_bot2 = vr_dmt_human = world;
	G->vr_dmt_human = G->world;
	G->vr_dmt_bot2 = G->world;
	G->vr_dmt_bot = G->world;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// if(p.ishuman && p.health > 0 && !vr_dmt_human) { vr_dmt_human = p; }
		t0 = E(p)->ishuman;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(p)->health > 0.0f;
		}
		t0 = t0 && t1;
		t1 = QCPP_ENOT(G->vr_dmt_human);
		if (t0 && t1)
		{
			G->vr_dmt_human = Ent (p);
		}
		// if(!p.ishuman && (p.flags & FL_CLIENT) && p.health > 0)
		t0 = !E(p)->ishuman;
		if (QI(t0))
		{
			t1 = (float)((int)E(p)->flags & (int)G->FL_CLIENT_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(p)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// if(!vr_dmt_bot) { vr_dmt_bot = p; }
			if (!G->vr_dmt_bot)
			{
				G->vr_dmt_bot = Ent (p);
				// else if(!vr_dmt_bot2) { vr_dmt_bot2 = p; }
			}
			else if (!G->vr_dmt_bot2)
			{
				G->vr_dmt_bot2 = Ent (p);
			}
			// }
		}
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// if(two && vr_dmt_human && vr_dmt_bot && !vr_dmt_bot2 && vr_bt_n == 36)
	t0 = ((two && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ()) && QCPP_ENOT(G->vr_dmt_bot2);
	t1 = G->vr_bt_n == 36.0f;
	if (t0 && t1)
	{
		// entity os = self;
		os = G->self.ofs ();
		// self = vr_dmt_human;
		G->self = G->vr_dmt_human;
		// BotConnect(0, 0, cvar_hget(cvarh_skill));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_skill);
		qc::BotConnect(0.0f, 0.0f, F(OFS_RETURN));
		// self = os;
		G->self = Ent (os);
	}
	// return vr_dmt_bot && vr_dmt_human && (!two || vr_dmt_bot2);
	t0 = G->vr_dmt_bot.bits () && G->vr_dmt_human.bits ();
	if (QI(t0))
	{
		t1 = (!two) || G->vr_dmt_bot2.bits ();
	}
	return t0 && t1;
}

// vr_bots_test.qc:116
void VR_BT_Hold (glm::vec3 at, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Hold, 5);
	int b, h;
	// entity b = vr_dmt_bot, h = vr_dmt_human;
	b = G->vr_dmt_bot.ofs ();
	h = G->vr_dmt_human.ofs ();
	// setorigin(b, vr_bt_spot);
	QBUILTIN(qb::setorigin, b, G->vr_bt_spot);
	// b.velocity = '0 0 0';
	Ent (b).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// b.health = max(b.health, 100);
	F(OFS_RETURN) = qbi::max_(E(b)->health, 100.0f);
	Ent (b).set (&qfields::health, F(OFS_RETURN));
	// setorigin(h, at);
	QBUILTIN(qb::setorigin, h, at);
	// h.velocity = vel;
	Ent (h).set (&qfields::velocity, vel);
	// if(!b.enemy)
	if (!E(b)->enemy)
	{
		// b.enemy = h; // (seen: its AI keeps him or loses him; held here, FrikBot's own look for players never ran)
		Ent (b).set (&qfields::enemy, Ent (h));
	}
	// };
}

// vr_bots_test.qc:131
float VR_BT_Shot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Shot, 3);
	float shot;
	// float shot = (vr_dmt_bot.attack_finished != vr_bt_af && vr_dmt_bot.attack_finished > time);
	shot = E(G->vr_dmt_bot)->attack_finished != G->vr_bt_af && E(G->vr_dmt_bot)->attack_finished > G->time;
	// vr_bt_af = vr_dmt_bot.attack_finished;
	G->vr_bt_af = E(G->vr_dmt_bot)->attack_finished;
	// return shot;
	return shot;
}

// vr_bots_test.qc:138
void VR_BT_Arm (int b, float wid, float aid, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Arm, 3);
	// VR_WeaponUtil_EntAddWeapon(b, wid);
	qc::VR_WeaponUtil_EntAddWeapon(b, wid);
	// VR_AmmoUtil_SetAmmoCountByAmmoId(b, aid, n);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId(b, aid, n);
	// VRGiveEntWeapon(b, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(b, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(b, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(wid);
	qc::VRGiveEntWeapon(b, G->TRUE_, wid, 0.0f, F(OFS_RETURN));
	// };
}

// vr_bots_test.qc:146
void VR_BT_Skill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Skill, 4);
	float tuned, ternary, shot, ternary_77506, tt, per, ph, off, ternary_77511, ternary_77512, rate, ternary_77514, t0;
	int b, h, ternary_77503, ternary_77504;
	glm::vec3 v0;
	// entity b = vr_dmt_bot, h = vr_dmt_human;
	b = G->vr_dmt_bot.ofs ();
	h = G->vr_dmt_human.ofs ();
	// if(vr_bt_s == 1) // a case's start
	if (G->vr_bt_s == 1.0f)
	{
		// float tuned = vr_bt_case < 4;
		tuned = G->vr_bt_case < 4.0f;
		// b.b_skill = tuned ? vr_bt_case : vr_bt_case - 4;
		if (tuned != 0.0f)
		{
			ternary = G->vr_bt_case;
		}
		else
		{
			ternary = G->vr_bt_case - 4.0f;
		}
		Ent (b).set (&qfields::b_skill, ternary);
		// cvar_set("vr_bot_aim_error", tuned ? "1" : "0");
		if (tuned != 0.0f)
		{
			ternary_77503 = QSTR(54853, "1");
		}
		else
		{
			ternary_77503 = QSTR(53525, "0");
		}
		QBUILTIN(qb::cvar_set, QSTR(51620, "vr_bot_aim_error"), ternary_77503);
		// cvar_set("vr_bot_reaction", tuned ? "1" : "0");
		if (tuned != 0.0f)
		{
			ternary_77504 = QSTR(54853, "1");
		}
		else
		{
			ternary_77504 = QSTR(53525, "0");
		}
		QBUILTIN(qb::cvar_set, QSTR(51628, "vr_bot_reaction"), ternary_77504);
		// VR_BT_Arm(b, WID_SHOTGUN, AID_SHELLS, 100);
		qc::VR_BT_Arm(b, 4.0f, G->TRUE_, 100.0f);
		// b.enemy = b.vr_botreact_of = world;
		Ent (b).set (&qfields::vr_botreact_of, G->world);
		Ent (b).set (&qfields::enemy, G->world);
		// b.v_angle = b.angles = vectoangles(vr_bt_base - vr_bt_spot);
		QBUILTIN(qb::vectoangles, G->vr_bt_base - G->vr_bt_spot);
		Ent (b).set (&qfields::angles, QV(OFS_RETURN));
		Ent (b).set (&qfields::v_angle, QV(OFS_RETURN));
		// b.fixangle = TRUE;
		Ent (b).set (&qfields::fixangle, G->TRUE_);
		// VR_BT_Hold(vr_bt_base, '0 0 0');
		qc::VR_BT_Hold(G->vr_bt_base, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_bt_t0 = time;
		G->vr_bt_t0 = G->time;
		// vr_bt_af = b.attack_finished;
		G->vr_bt_af = E(b)->attack_finished;
		// vr_bt_shots = vr_bt_hits = 0;
		G->vr_bt_hits = 0.0f;
		G->vr_bt_shots = 0.0f;
		// vr_bt_first = -1;
		G->vr_bt_first = -1.0f;
		// h.health = 999;
		Ent (h).set (&qfields::health, 999.0f);
		// vr_bt_s = 2;
		G->vr_bt_s = 2.0f;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
		// return;
		return;
	}
	// float shot = VR_BT_Shot();
	shot = qc::VR_BT_Shot();
	// if(shot)
	if (shot != 0.0f)
	{
		// vr_bt_shots++;
		G->vr_bt_shots = G->vr_bt_shots + 1.0f;
		// vr_bt_first = vr_bt_first < 0 ? time - vr_bt_t0 : vr_bt_first;
		if (G->vr_bt_first < 0.0f)
		{
			ternary_77506 = G->time - G->vr_bt_t0;
		}
		else
		{
			ternary_77506 = G->vr_bt_first;
		}
		G->vr_bt_first = ternary_77506;
		// vr_bt_hits = vr_bt_hits + (h.health < 999);
		G->vr_bt_hits = G->vr_bt_hits + (E(h)->health < 999.0f);
	}
	// h.health = 999;
	Ent (h).set (&qfields::health, 999.0f);
	// float tt = (time - vr_bt_t0) * 250;
	tt = (G->time - G->vr_bt_t0) * 250.0f;
	// float per = 4 * vr_bt_side;
	per = 4.0f * G->vr_bt_side;
	// float ph = tt - floor(tt / per) * per; // (a triangle wave: vr_bt_side each way)
	t0 = qbi::floor(tt / per) * per;
	ph = tt - t0;
	// float off = ph < per / 2 ? ph - vr_bt_side : 3 * vr_bt_side - ph;
	if (ph < (per / 2.0f))
	{
		ternary_77511 = ph - G->vr_bt_side;
	}
	else
	{
		ternary_77511 = (3.0f * G->vr_bt_side) - ph;
	}
	off = ternary_77511;
	// VR_BT_Hold(vr_bt_base + vr_bt_right * off, vr_bt_right * (ph < per / 2 ? 250 : -250));
	v0 = G->vr_bt_base + (G->vr_bt_right * off);
	if (ph < (per / 2.0f))
	{
		ternary_77512 = 250.0f;
	}
	else
	{
		ternary_77512 = -250.0f;
	}
	qc::VR_BT_Hold(v0, G->vr_bt_right * ternary_77512);
	// if(vr_bt_n < VR_BT_FRAMES)
	if (G->vr_bt_n < G->VR_BT_FRAMES_)
	{
		// return;
		return;
	}
	// float rate = vr_bt_shots > 0 ? vr_bt_hits / vr_bt_shots : 0;
	if (G->vr_bt_shots > 0.0f)
	{
		ternary_77514 = G->vr_bt_hits / G->vr_bt_shots;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	rate = ternary_77514;
	// vr_bt_rate[vr_bt_case] = rate;
	qc::ArraySet_vr_bt_rate(G->vr_bt_case, rate);
	// vr_bt_fs[vr_bt_case] = vr_bt_first;
	qc::ArraySet_vr_bt_fs(G->vr_bt_case, G->vr_bt_first);
	// b.b_skill, ftos(cvar_hget(cvarh_vr_bot_aim_error)), ftos(cvar_hget(cvarh_vr_bot_reaction)), vr_bt_first, vr_bt_shots, vr_bt_hits,
	QBUILTIN(qb::ftos, qbi::cvar_hget(G->cvarh_vr_bot_aim_error));
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::ftos, qbi::cvar_hget(G->cvarh_vr_bot_reaction));
	// rate * 100));
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72132, "dmtest: table: skill %g, aim error %s, reaction %s: first sh..."), E(b)->b_skill, t0, F(OFS_RETURN), G->vr_bt_first, G->vr_bt_shots, G->vr_bt_hits, rate * 100.0f)));
	// vr_bt_case++;
	G->vr_bt_case = G->vr_bt_case + 1.0f;
	// if(vr_bt_case < 6)
	if (G->vr_bt_case < 6.0f)
	{
		// vr_bt_s = 1;
		G->vr_bt_s = 1.0f;
		// return;
		return;
	}
	// VR_Test_Check(vr_bt_fs[0] >= 0.8 - 0.05 && vr_bt_fs[0] > vr_bt_fs[4], sprintf("skill 0's first shot after its reaction "
	t0 = (G->vr_bt_fs[0] >= 0.75f) && (G->vr_bt_fs[0] > G->vr_bt_fs[4]);
	// "(%.2f s; dead on and at once: %.2f s)", vr_bt_fs[0], vr_bt_fs[4]));
	QBUILTIN(qb::sprintf, QSTR(72133, "skill 0's first shot after its reaction (%.2f s; dead on and..."), G->vr_bt_fs[0], G->vr_bt_fs[4]);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_bt_rate[0] < vr_bt_rate[4], sprintf("skill 0 hits the strafing human less than dead on (%.0f%%, %.0f%%)",
	t0 = G->vr_bt_rate[0] < G->vr_bt_rate[4];
	// vr_bt_rate[0] * 100, vr_bt_rate[4] * 100));
	QBUILTIN(qb::sprintf, QSTR(72134, "skill 0 hits the strafing human less than dead on (%.0f%%, %..."), G->vr_bt_rate[0] * 100.0f, G->vr_bt_rate[4] * 100.0f);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_bt_rate[1] < vr_bt_rate[5], sprintf("skill 1 hits him less than dead on (%.0f%%, %.0f%%)",
	t0 = G->vr_bt_rate[1] < G->vr_bt_rate[5];
	// vr_bt_rate[1] * 100, vr_bt_rate[5] * 100));
	QBUILTIN(qb::sprintf, QSTR(72135, "skill 1 hits him less than dead on (%.0f%%, %.0f%%)"), G->vr_bt_rate[1] * 100.0f, G->vr_bt_rate[5] * 100.0f);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_bt_rate[0] <= vr_bt_rate[3] && vr_bt_fs[3] < vr_bt_fs[0], sprintf("skill 3 sharper than skill 0 "
	t0 = (G->vr_bt_rate[0] <= G->vr_bt_rate[3]) && (G->vr_bt_fs[3] < G->vr_bt_fs[0]);
	// "(hits %.0f%% and %.0f%%, first shots %.2f s and %.2f s)", vr_bt_rate[3] * 100, vr_bt_rate[0] * 100, vr_bt_fs[3],
	// vr_bt_fs[0]));
	QBUILTIN(qb::sprintf, QSTR(72136, "skill 3 sharper than skill 0 (hits %.0f%% and %.0f%%, first ..."), G->vr_bt_rate[3] * 100.0f, G->vr_bt_rate[0] * 100.0f, G->vr_bt_fs[3], G->vr_bt_fs[0]);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_BT_End();
	qc::VR_BT_End();
	// };
}

// vr_bots_test.qc:211
void VR_BT_Weapons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Weapons, 5);
	float t1 = F(77514); // (read before written on a path: the VM's slot)
	float w, pick, slugs, fired, melee, np, rh, ternary, ok, ternary_77512, t0, t2, t3, t11;
	int b, h, os, ternary_77511;
	// entity b = vr_dmt_bot, h = vr_dmt_human;
	b = G->vr_dmt_bot.ofs ();
	h = G->vr_dmt_human.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// if(vr_bt_s == 1) // only a revolver and shells: drawn
	if (G->vr_bt_s == 1.0f)
	{
		// for(float w = WID_AXE; w <= WID_LAST; w++)
		w = 2.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(w <= 31.0f)) break;
			// if(w != WID_SWORD && w != WID_AXE) { VR_WeaponUtil_EntDelWeapon(b, w); }
			t1 = w != 2.0f;
			if ((w != 13.0f) && t1)
			{
				qc::VR_WeaponUtil_EntDelWeapon(b, w);
			}
			// }
			w = w + 1.0f;
		}
		// VR_WeaponUtil_EntAddWeapon(b, WID_REVOLVER);
		qc::VR_WeaponUtil_EntAddWeapon(b, 31.0f);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(b, AID_SHELLS, 25);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId(b, G->TRUE_, 25.0f);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(b, AID_NAILS, 0);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId(b, G->VR_ATT_DAGGER_, 0.0f);
		// VRGiveEntWeapon(b, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(b, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
		// VRGiveEntWeapon(b, cVR_MainHand, WID_AXE, 0, 0);
		qc::VRGiveEntWeapon(b, G->TRUE_, 2.0f, 0.0f, 0.0f);
		// self = b;
		G->self = Ent (b);
		// float pick = bot_pick_weapon(-1);
		pick = qc::bot_pick_weapon(-1.0f);
		// bot_weapon_switch(-1);
		qc::bot_weapon_switch(-1.0f);
		// self = os;
		G->self = Ent (os);
		// VR_Test_Check(pick == WID_REVOLVER && b.weapon == WID_REVOLVER, sprintf("only a revolver and shells of its own: it "
		t0 = pick == 31.0f && E(b)->weapon == 31.0f;
		// "draws the revolver (%s, in hand %s)", WeaponIdToWeaponName(pick), WeaponIdToWeaponName(b.weapon)));
		I(OFS_RETURN) = qc::WeaponIdToWeaponName(pick);
		t1 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::WeaponIdToWeaponName(E(b)->weapon);
		QBUILTIN(qb::sprintf, QSTR(72137, "only a revolver and shells of its own: it draws the revolver..."), t1, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// b.enemy = b.vr_botreact_of = world;
		Ent (b).set (&qfields::vr_botreact_of, G->world);
		Ent (b).set (&qfields::enemy, G->world);
		// b.v_angle = b.angles = vectoangles(vr_bt_base - vr_bt_spot);
		QBUILTIN(qb::vectoangles, G->vr_bt_base - G->vr_bt_spot);
		Ent (b).set (&qfields::angles, QV(OFS_RETURN));
		Ent (b).set (&qfields::v_angle, QV(OFS_RETURN));
		// b.fixangle = TRUE;
		Ent (b).set (&qfields::fixangle, G->TRUE_);
		// vr_bt_af = b.attack_finished;
		G->vr_bt_af = E(b)->attack_finished;
		// vr_bt_t0 = time;
		G->vr_bt_t0 = G->time;
		// vr_bt_first = -1;
		G->vr_bt_first = -1.0f;
		// vr_bt_s = 2;
		G->vr_bt_s = 2.0f;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
		// return;
		return;
	}
	// if(vr_bt_s == 2) // it fires the revolver at him
	if (G->vr_bt_s == 2.0f)
	{
		// h.health = 999;
		Ent (h).set (&qfields::health, 999.0f);
		// VR_BT_Hold(vr_bt_base, '0 0 0');
		qc::VR_BT_Hold(G->vr_bt_base, glm::vec3(0.0f, 0.0f, 0.0f));
		// float slugs = 25 - VR_AmmoUtil_GetAmmoCountByAmmoId(b, AID_SHELLS);
		slugs = 25.0f - qc::VR_AmmoUtil_GetAmmoCountByAmmoId(b, G->TRUE_);
		// if(slugs >= 1 && vr_bt_first < 0)
		t1 = G->vr_bt_first < 0.0f;
		if ((slugs >= 1.0f) && t1)
		{
			// vr_bt_first = time - vr_bt_t0;
			G->vr_bt_first = G->time - G->vr_bt_t0;
		}
		// float fired = (slugs >= 3 && b.weapon == WID_REVOLVER);
		fired = slugs >= 3.0f && E(b)->weapon == 31.0f;
		// if(!fired && vr_bt_n < VR_BT_GIVEUP * 2)
		if ((!fired) && (G->vr_bt_n < 720.0f))
		{
			// return;
			return;
		}
		// "in hand %s)", slugs, time - vr_bt_t0, vr_bt_first, WeaponIdToWeaponName(b.weapon)));
		t0 = G->time - G->vr_bt_t0;
		I(OFS_RETURN) = qc::WeaponIdToWeaponName(E(b)->weapon);
		QBUILTIN(qb::sprintf, QSTR(72138, "its AI fires the revolver at the human: %g slugs in %.2f s (..."), slugs, t0, G->vr_bt_first, F(OFS_RETURN));
		qc::VR_Test_Check(fired, QI(F(OFS_RETURN)));
		// VR_AmmoUtil_SetAmmoCountByAmmoId(b, AID_SHELLS, 0);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId(b, G->TRUE_, 0.0f);
		// VRSetEntWeaponClip(b, cVR_MainHand, 0);
		qc::VRSetEntWeaponClip(b, G->TRUE_, 0.0f);
		// self = b;
		G->self = Ent (b);
		// float melee = bot_pick_weapon(-1);
		melee = qc::bot_pick_weapon(-1.0f);
		// VR_WeaponUtil_EntAddWeapon(b, WID_NAILPISTOL);
		qc::VR_WeaponUtil_EntAddWeapon(b, 29.0f);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(b, AID_NAILS, 50);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId(b, G->VR_ATT_DAGGER_, 50.0f);
		// float np = bot_pick_weapon(-1);
		np = qc::bot_pick_weapon(-1.0f);
		// self = os;
		G->self = Ent (os);
		// VR_Test_Check(VR_AG_Class(melee) == VR_AG_CLASS_MELEE, sprintf("no shells, its revolver empty: its melee weapon (%s)",
		t0 = qc::VR_AG_Class(melee) == 1.0f;
		// WeaponIdToWeaponName(melee)));
		I(OFS_RETURN) = qc::WeaponIdToWeaponName(melee);
		QBUILTIN(qb::sprintf, QSTR(72139, "no shells, its revolver empty: its melee weapon (%s)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(np == WID_NAILPISTOL, sprintf("a nail pistol and nails: the nail pistol (%s)", WeaponIdToWeaponName(np)));
		t0 = np == 29.0f;
		I(OFS_RETURN) = qc::WeaponIdToWeaponName(np);
		QBUILTIN(qb::sprintf, QSTR(72140, "a nail pistol and nails: the nail pistol (%s)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_WeaponUtil_EntDelWeapon(b, WID_NAILPISTOL);
		qc::VR_WeaponUtil_EntDelWeapon(b, 29.0f);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(b, AID_NAILS, 0);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId(b, G->VR_ATT_DAGGER_, 0.0f);
		// vr_bt_case = 0;
		G->vr_bt_case = 0.0f;
		// vr_bt_s = 3;
		G->vr_bt_s = 3.0f;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
		// return;
		return;
	}
	// if(vr_bt_s == 3) // a revolver taken (his, by a disarm: its clip loaded): case 0 in its main hand, no shells of its
	if (G->vr_bt_s == 3.0f)
	{
		// VR_WeaponUtil_EntAddWeapon(b, WID_REVOLVER);
		qc::VR_WeaponUtil_EntAddWeapon(b, 31.0f);
		// if(vr_bt_case == 0)
		if (G->vr_bt_case == 0.0f)
		{
			// VR_AmmoUtil_SetAmmoCountByAmmoId(b, AID_SHELLS, 0);
			qc::VR_AmmoUtil_SetAmmoCountByAmmoId(b, G->TRUE_, 0.0f);
			// VRGiveEntWeapon(b, cVR_OffHand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon(b, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
			// VRGiveEntWeapon(b, cVR_MainHand, WID_REVOLVER, 0, WeaponIdToBaseClipSize(WID_REVOLVER));
			F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(31.0f);
			qc::VRGiveEntWeapon(b, G->TRUE_, 31.0f, 0.0f, F(OFS_RETURN));
			// else
			// VR_WeaponUtil_EntAddWeapon(b, WID_SHOTGUN);
		}
		else
		{
			qc::VR_WeaponUtil_EntAddWeapon(b, 4.0f);
			// VR_AmmoUtil_SetAmmoCountByAmmoId(b, AID_SHELLS, 25);
			qc::VR_AmmoUtil_SetAmmoCountByAmmoId(b, G->TRUE_, 25.0f);
			// VRGiveEntWeapon(b, cVR_MainHand, WID_SHOTGUN, 0, 0);
			qc::VRGiveEntWeapon(b, G->TRUE_, 4.0f, 0.0f, 0.0f);
			// VRGiveEntWeapon(b, cVR_OffHand, WID_REVOLVER, 0, WeaponIdToBaseClipSize(WID_REVOLVER));
			F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(31.0f);
			qc::VRGiveEntWeapon(b, G->cVR_OffHand, 31.0f, 0.0f, F(OFS_RETURN));
			// b.weapon = VRGetEntWeapon(b, cVR_MainHand);
		}
		t0 = E(b)->weapon;
		t3 = t0 + (E(b)->weapon2 * 0.0f);
		Ent (b).set (&qfields::weapon, t3);
		// self = b;
		G->self = Ent (b);
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo();
		// self = os;
		G->self = Ent (os);
		// b.enemy = b.vr_botreact_of = world;
		Ent (b).set (&qfields::vr_botreact_of, G->world);
		Ent (b).set (&qfields::enemy, G->world);
		// b.v_angle = b.angles = vectoangles(vr_bt_base - vr_bt_spot);
		QBUILTIN(qb::vectoangles, G->vr_bt_base - G->vr_bt_spot);
		Ent (b).set (&qfields::angles, QV(OFS_RETURN));
		Ent (b).set (&qfields::v_angle, QV(OFS_RETURN));
		// b.fixangle = TRUE;
		Ent (b).set (&qfields::fixangle, G->TRUE_);
		// vr_rv_bot_slugs = 0;
		G->vr_rv_bot_slugs = 0.0f;
		// vr_bt_t0 = time;
		G->vr_bt_t0 = G->time;
		// vr_bt_first = -1;
		G->vr_bt_first = -1.0f;
		// vr_bt_s = 4;
		G->vr_bt_s = 4.0f;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
		// return;
		return;
	}
	// if(vr_bt_s == 4) // it fires the taken revolver at him: three slugs
	if (G->vr_bt_s == 4.0f)
	{
		// h.health = 999;
		Ent (h).set (&qfields::health, 999.0f);
		// VR_BT_Hold(vr_bt_base, '0 0 0');
		qc::VR_BT_Hold(G->vr_bt_base, glm::vec3(0.0f, 0.0f, 0.0f));
		// float rh = vr_bt_case == 0 ? cVR_MainHand : cVR_OffHand;
		if (G->vr_bt_case == 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		rh = ternary;
		// if(vr_rv_bot_slugs >= 1 && vr_bt_first < 0)
		if ((G->vr_rv_bot_slugs >= 1.0f) && (G->vr_bt_first < 0.0f))
		{
			// vr_bt_first = time - vr_bt_t0;
			G->vr_bt_first = G->time - G->vr_bt_t0;
		}
		// float ok = (vr_rv_bot_slugs >= 3 && VRGetEntWeapon(b, rh) == WID_REVOLVER);
		ok = G->vr_rv_bot_slugs >= 3.0f && ((E(b)->weapon * (rh != G->cVR_OffHand)) + (E(b)->weapon2 * (rh == G->cVR_OffHand))) == 31.0f;
		// if(!ok && vr_bt_n < VR_BT_GIVEUP * 2)
		if ((!ok) && (G->vr_bt_n < 720.0f))
		{
			// return;
			return;
		}
		// "in that hand %s, shells %g)", vr_bt_case == 0 ? "in its main hand, no shells of its own" :
		if (G->vr_bt_case == 0.0f)
		{
			ternary_77511 = QSTR(72142, "in its main hand, no shells of its own");
			// "in its off hand beside its shotgun", vr_rv_bot_slugs, time - vr_bt_t0, vr_bt_first,
		}
		else
		{
			ternary_77511 = QSTR(72143, "in its off hand beside its shotgun");
		}
		t2 = G->time - G->vr_bt_t0;
		// WeaponIdToWeaponName(VRGetEntWeapon(b, rh)), VR_AmmoUtil_GetAmmoCountByAmmoId(b, AID_SHELLS)));
		I(OFS_RETURN) = qc::WeaponIdToWeaponName((E(b)->weapon * (rh != G->cVR_OffHand)) + (E(b)->weapon2 * (rh == G->cVR_OffHand)));
		t11 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(b, G->TRUE_);
		QBUILTIN(qb::sprintf, QSTR(72141, "a revolver it took (its clip loaded), %s: %g slugs in %.2f s..."), ternary_77511, G->vr_rv_bot_slugs, t2, G->vr_bt_first, t11, F(OFS_RETURN));
		qc::VR_Test_Check(ok, QI(F(OFS_RETURN)));
		// VRGiveEntWeapon(b, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(b, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
		// vr_bt_case++;
		G->vr_bt_case = G->vr_bt_case + 1.0f;
		// vr_bt_s = vr_bt_case < 2 ? 3 : 5;
		if (G->vr_bt_case < 2.0f)
		{
			ternary_77512 = 3.0f;
		}
		else
		{
			ternary_77512 = 5.0f;
		}
		G->vr_bt_s = ternary_77512;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
		// if(vr_bt_s == 5)
		if (G->vr_bt_s == 5.0f)
		{
			// VR_BT_End();
			qc::VR_BT_End();
		}
		// };
	}
}

// vr_bots_test.qc:338
void VR_BT_Windup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Windup, 4);
	float landed, parried, want, t0, t1;
	int d, a, ternary, ternary_77502, os;
	// entity d = vr_dmt_bot, a = vr_dmt_bot2;
	d = G->vr_dmt_bot.ofs ();
	a = G->vr_dmt_bot2.ofs ();
	// if(vr_bt_s == 1) // held apart, then the swing (case 0, 1: the blow lands, windup default / none; 2: parried)
	if (G->vr_bt_s == 1.0f)
	{
		// cvar_set("vr_bot_swing_windup", vr_bt_case == 1 ? "0" : ftos(vr_bt_wind));
		if (G->vr_bt_case == 1.0f)
		{
			ternary = QSTR(53525, "0");
		}
		else
		{
			ternary = QBUILTINI(qb::ftos, G->vr_bt_wind);
		}
		QBUILTIN(qb::cvar_set, QSTR(51629, "vr_bot_swing_windup"), ternary);
		// cvar_set("vr_bot_parry_chance", vr_bt_case == 2 ? "100" : "0");
		if (G->vr_bt_case == 2.0f)
		{
			ternary_77502 = QSTR(61166, "100");
		}
		else
		{
			ternary_77502 = QSTR(53525, "0");
		}
		QBUILTIN(qb::cvar_set, QSTR(51627, "vr_bot_parry_chance"), ternary_77502);
		// cvar_set("vr_bot_aim_error", "0"); // (its blade's way the same each case: test 13 measures the aim's error)
		QBUILTIN(qb::cvar_set, QSTR(51620, "vr_bot_aim_error"), QSTR(53525, "0"));
		// a.b_skill = 1;
		Ent (a).set (&qfields::b_skill, 1.0f);
		// d.b_skill = 0;
		Ent (d).set (&qfields::b_skill, 0.0f);
		// if(vr_bt_n == 1 && vr_bt_case == 0 && !VR_DMT_PairFree())
		t1 = G->vr_bt_case == 0.0f;
		if (((G->vr_bt_n == 1.0f) && t1) && !qc::VR_DMT_PairFree())
		{
			// VR_Test_Check(FALSE, "a free place for the swinger 36 units from the other bot (8 ways tried)");
			qc::VR_Test_Check(G->cVR_OffHand, QSTR(72144, "a free place for the swinger 36 units from the other bot (8 ..."));
		}
		// VR_DMT_HoldPair();
		qc::VR_DMT_HoldPair();
		// if(vr_bt_n < VR_DMT_HOLD)
		if (G->vr_bt_n < G->VR_ARC_SETTLE_)
		{
			// return;
			return;
		}
		// vr_dmt_blows0 = vr_melee_blows;
		G->vr_dmt_blows0 = G->vr_melee_blows;
		// vr_dmt_parry0 = vr_parry_count;
		G->vr_dmt_parry0 = G->vr_parry_count;
		// a.attack_finished = 0;
		Ent (a).set (&qfields::attack_finished, 0.0f);
		// a.vr_botswing = 0;
		Ent (a).set (&qfields::vr_botswing, 0.0f);
		// entity os = self;
		os = G->self.ofs ();
		// self = a;
		G->self = Ent (a);
		// W_Fire_Melee(cVR_MainHand, &a.attack_finished);
		t0 = QF(QCPP_ADDRESS(a, fld::attack_finished, 684524));
		qc::W_Fire_Melee(G->TRUE_, QI(t0));
		// self = os;
		G->self = Ent (os);
		// vr_bt_t0 = time;
		G->vr_bt_t0 = G->time;
		// vr_bt_first = -1;
		G->vr_bt_first = -1.0f;
		// vr_bt_s = 2;
		G->vr_bt_s = 2.0f;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
		// return;
		return;
	}
	// VR_DMT_HoldPair();
	qc::VR_DMT_HoldPair();
	// float landed = (vr_melee_blows > vr_dmt_blows0 && vr_melee_blow_by == a && vr_melee_blow_on == d);
	t0 = (G->vr_melee_blows > G->vr_dmt_blows0) && (G->vr_melee_blow_by.ofs () == a);
	landed = t0 && (G->vr_melee_blow_on.ofs () == d);
	// if(landed && vr_bt_first < 0)
	if (landed && (G->vr_bt_first < 0.0f))
	{
		// vr_bt_first = time - vr_bt_t0;
		G->vr_bt_first = G->time - G->vr_bt_t0;
	}
	// if(time - vr_bt_t0 < BOT_SWING_LEN + a.vr_botwindup + 0.1)
	if ((G->time - G->vr_bt_t0) < ((G->VR_MELEE_RELOAD_DOWN_ + E(a)->vr_botwindup) + 0.100000001f))
	{
		// return;
		return;
	}
	// float parried = (vr_parry_count > vr_dmt_parry0 && vr_parry_count_by == a);
	parried = (G->vr_parry_count > G->vr_dmt_parry0) && (G->vr_parry_count_by.ofs () == a);
	// if(vr_bt_case < 2)
	if (G->vr_bt_case < 2.0f)
	{
		// vr_bt_land[vr_bt_case] = vr_bt_first;
		qc::ArraySet_vr_bt_land(G->vr_bt_case, G->vr_bt_first);
		// ftos(cvar_hget(cvarh_vr_bot_swing_windup)), vr_bt_first, a.vr_botwindup));
		QBUILTIN(qb::ftos, qbi::cvar_hget(G->cvarh_vr_bot_swing_windup));
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72146, "dmtest: skill 1's blow, windup %s: lands %.3f s after its st..."), F(OFS_RETURN), G->vr_bt_first, E(a)->vr_botwindup)));
		// vr_bt_case++;
		G->vr_bt_case = G->vr_bt_case + 1.0f;
		// vr_bt_s = 1;
		G->vr_bt_s = 1.0f;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
		// if(vr_bt_case == 2)
		if (G->vr_bt_case == 2.0f)
		{
			// float want = vr_bt_wind * 0.75;
			want = G->vr_bt_wind * 0.75f;
			// VR_Test_Check(vr_bt_land[0] >= 0.32 + want, sprintf("skill 1's blow lands %.3f s after its swing's start, held "
			t0 = G->vr_bt_land[0] >= (0.319999993f + want);
			// "raised %.3f s past a player's strike at 0.32 s", vr_bt_land[0], want));
			QBUILTIN(qb::sprintf, QSTR(72147, "skill 1's blow lands %.3f s after its swing's start, held ra..."), G->vr_bt_land[0], want);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_bt_land[1] >= 0.32 && vr_bt_land[1] < 0.55, sprintf("vr_bot_swing_windup 0: the old swing, "
			t0 = (G->vr_bt_land[1] >= 0.319999993f) && (G->vr_bt_land[1] < 0.550000012f);
			// "its blow lands %.3f s after its start (from 0.32 s, in its strike)", vr_bt_land[1]));
			QBUILTIN(qb::sprintf, QSTR(72148, "vr_bot_swing_windup 0: the old swing, its blow lands %.3f s ..."), G->vr_bt_land[1]);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		}
		// return;
		return;
	}
	// VR_Test_Check(parried && vr_bt_first < 0, sprintf("a skill 0 bot (its guard up 0.3 s after it sees the blow) parries "
	t0 = parried && (G->vr_bt_first < 0.0f);
	// "skill 1's telegraphed swing (parried %g, landed %g)", parried, vr_bt_first >= 0));
	QBUILTIN(qb::sprintf, QSTR(72149, "a skill 0 bot (its guard up 0.3 s after it sees the blow) pa..."), parried, float(G->vr_bt_first >= 0.0f));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_BT_End();
	qc::VR_BT_End();
	// };
}

// vr_bots_test.qc:407
void VR_BT_Run (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Run, 2);
	float ok, t0;
	// if(vr_bt_on != ask)
	if (G->vr_bt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags(QSTR(72053, "dmtest"), 5.0f);
		// vr_bt_on = ask;
		G->vr_bt_on = ask;
		// vr_bt_aim = cvar_hget(cvarh_vr_bot_aim_error);
		G->vr_bt_aim = qbi::cvar_hget(G->cvarh_vr_bot_aim_error);
		// vr_bt_react = cvar_hget(cvarh_vr_bot_reaction);
		G->vr_bt_react = qbi::cvar_hget(G->cvarh_vr_bot_reaction);
		// vr_bt_wind = cvar_hget(cvarh_vr_bot_swing_windup);
		G->vr_bt_wind = qbi::cvar_hget(G->cvarh_vr_bot_swing_windup);
		// vr_bt_pch = cvar_hget(cvarh_vr_bot_parry_chance);
		G->vr_bt_pch = qbi::cvar_hget(G->cvarh_vr_bot_parry_chance);
		// vr_bt_case = 0;
		G->vr_bt_case = 0.0f;
		// vr_bt_s = 0;
		G->vr_bt_s = 0.0f;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
	}
	// if(vr_bt_s < 0)
	if (G->vr_bt_s < 0.0f)
	{
		// return;
		return;
	}
	// vr_bt_n++;
	G->vr_bt_n = G->vr_bt_n + 1.0f;
	// if(vr_bt_s == 0) // the human and living bots (two for 15), a place for the bot (13, 14)
	if (G->vr_bt_s == 0.0f)
	{
		// float ok = VR_BT_Find((ask == 15));
		ok = qc::VR_BT_Find(float(ask == 15.0f));
		// if(!ok && (vr_bt_n < VR_BT_GIVEUP))
		if ((!ok) && (G->vr_bt_n < G->ad_ART_JUMPHEIGHT))
		{
			// return;
			return;
		}
		// vr_bt_skill = vr_dmt_bot.b_skill;
		G->vr_bt_skill = E(G->vr_dmt_bot)->b_skill;
		// ok = (ok && ((ask == 15) || VR_BT_Place(350, 128) || VR_BT_Place(300, 96) || VR_BT_Place(250, 64) ||
		t0 = ok != 0.0f;
		if (QI(t0))
		{
			t0 = ((ask == 15.0f || qc::VR_BT_Place(350.0f, 128.0f)) || qc::VR_BT_Place(300.0f, 96.0f)) || qc::VR_BT_Place(250.0f, 64.0f);
			if (!QI(t0))
			{
				// VR_BT_Place(200, 48)));
				F(OFS_RETURN) = qc::VR_BT_Place(200.0f, 48.0f);
			}
			t0 = t0 || F(OFS_RETURN);
		}
		ok = ok && t0;
		// vr_dmt_human.netname, vr_dmt_bot.netname, vr_dmt_bot2.netname, vlen(vr_bt_spot - vr_bt_base), vr_bt_side));
		F(OFS_RETURN) = qbi::vlen(G->vr_bt_spot - G->vr_bt_base);
		QBUILTIN(qb::sprintf, QSTR(72150, "a human (%s), living bots (%s, %s) and room for them (%.0f u..."), E(G->vr_dmt_human)->netname.bits (), E(G->vr_dmt_bot)->netname.bits (), E(G->vr_dmt_bot2)->netname.bits (), F(OFS_RETURN), G->vr_bt_side);
		qc::VR_Test_Check(ok, QI(F(OFS_RETURN)));
		// if(!ok)
		if (!QI(ok))
		{
			// VR_BT_End();
			qc::VR_BT_End();
			// return;
			return;
		}
		// if(ask != 15)
		if (ask != 15.0f)
		{
			// vr_dmt_bot.takedamage = DAMAGE_NO; // (15: its blow lands on it)
			Ent (G->vr_dmt_bot).set (&qfields::takedamage, 0.0f);
		}
		// vr_bt_s = 1;
		G->vr_bt_s = 1.0f;
		// vr_bt_n = 0;
		G->vr_bt_n = 0.0f;
	}
	// if(ask == 13) { VR_BT_Skill(); }
	if (ask == 13.0f)
	{
		qc::VR_BT_Skill();
	}
	// if(ask == 14) { VR_BT_Weapons(); }
	if (ask == 14.0f)
	{
		qc::VR_BT_Weapons();
	}
	// if(ask == 15) { VR_BT_Windup(); }
	if (ask == 15.0f)
	{
		qc::VR_BT_Windup();
	}
	// };
}

// vr_bots_test.qc:455
void VR_BotsTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BotsTest_Frame, 2);
	float ask;
	// float ask = cvar_hget(cvarh_vr_dm_test);
	ask = qbi::cvar_hget(G->cvarh_vr_dm_test);
	// if(ask >= 13 && ask <= 15) { VR_BT_Run(ask); }
	if ((ask >= 13.0f) && (ask <= 15.0f))
	{
		qc::VR_BT_Run(ask);
	}
	// };
}

// vr_bots_test.qc:462
void VR_STT7_BotGoal (int b, float what, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_BotGoal, 2);
	int os;
	// if(what == 0)
	if (what == 0.0f)
	{
		// b.target1 = b.target2 = b.target3 = b.target4 = b.enemy = world;
		Ent (b).set (&qfields::enemy, G->world);
		Ent (b).set (&qfields::target4, G->world);
		Ent (b).set (&qfields::target3, G->world);
		Ent (b).set (&qfields::target2, G->world);
		Ent (b).set (&qfields::target1, G->world);
		// b.b_aiflags = 0;
		Ent (b).set (&qfields::b_aiflags, 0.0f);
		// return;
		return;
	}
	// entity os = self;
	os = G->self.ofs ();
	// self = b;
	G->self = Ent (b);
	// SpawnTempWaypoint(at);
	qc::SpawnTempWaypoint(at);
	// self = os;
	G->self = Ent (os);
	// if(what == 2)
	if (what == 2.0f)
	{
		// b.search_time = time + 5;
		Ent (b).set (&qfields::search_time, G->time + 5.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_bt_rate ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_bt_rate (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_bt_fs ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_bt_fs (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_bt_land ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_bt_land (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_BT_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_BT_End ();
	QCPP_DONEG();
}
void VR_BT_Place ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BT_Place (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_BT_Find ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BT_Find (F(OFS_PARM0));
}
void VR_BT_Hold ()
{
	float *const qg = qcvm->globals;
	qc::VR_BT_Hold (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_BT_Shot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BT_Shot ();
}
void VR_BT_Arm ()
{
	float *const qg = qcvm->globals;
	qc::VR_BT_Arm (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_BT_Skill ()
{
	float *const qg = qcvm->globals;
	qc::VR_BT_Skill ();
	QCPP_DONEG();
}
void VR_BT_Weapons ()
{
	float *const qg = qcvm->globals;
	qc::VR_BT_Weapons ();
	QCPP_DONEG();
}
void VR_BT_Windup ()
{
	float *const qg = qcvm->globals;
	qc::VR_BT_Windup ();
	QCPP_DONEG();
}
void VR_BT_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_BT_Run (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_BotsTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_BotsTest_Frame ();
	QCPP_DONEG();
}
void VR_STT7_BotGoal ()
{
	float *const qg = qcvm->globals;
	qc::VR_STT7_BotGoal (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
