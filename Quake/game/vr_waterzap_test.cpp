// vr_waterzap_test.cpp -- the game code of QuakeC's vr_waterzap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_embed.h" // (VR_EH_HandTo)
#include "decls/vr_util.h"
#include "gview/vr_waterzap_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WZ_WaterAt = 4021;
constexpr int VR_WZ_Stretch = 4022;
constexpr int VR_WZ_Dir = 4023;
constexpr int VR_WZ_FindWater = 4024;
constexpr int VR_WZ_Pitch = 4025;
constexpr int VR_WaterZap_TestFrame = 4026;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm impulse_153_nl {58715}; // "impulse 153\n"
constexpr game::StrImm impulse_161_nl {58716}; // "impulse 161\n"
constexpr game::StrImm impulse_241_nl {58717}; // "impulse 241\n"
constexpr game::StrImm impulse_9_nl {58714}; // "impulse 9\n"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm vr_mock_look_35_0_nl {58713}; // "vr_mock_look 35 0\n"
constexpr game::StrImm vr_mock_look_g_0_nl {58709}; // "vr_mock_look %g 0\nvr_mock_hand main 0.2 1.2 -0.4 %g 0 0\n"
constexpr game::StrImm vr_waterzap_test {53384}; // "vr_waterzap_test"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
constexpr game::StrImm waterzap_case_g_the_surface_at {58708}; // "waterzap: case %g: the surface at %v, looking along yaw %g\n"
constexpr game::StrImm waterzap_g_the_screenshot_s_taken {58721}; // "waterzap: %g: the screenshot's taken\n"
constexpr game::StrImm waterzap_no_open_water_on_this {58707}; // "waterzap: no open water on this map: the screenshot's tak..."
} // namespace qstr
// Mjolnir's blow in the mock headset: the hand drawn back, then driven forward into the knight as an arm does it, the
// hammer upright, its head leading (vr_mock_swing's quick wave round the shoulder comes too short a way for a blow:
// VR_Melee_CameFar, VR_Melee_WristMoved).
constexpr float drawBackFrame = 28.0f; // the hand goes back here; the knight's place is found until then
constexpr float drawBack = 36.0f; // units
constexpr float blowReach = 46.0f; // units forward from there: past where it was, into him
constexpr float blowTime = 0.2f; // s: it lands at about 10 m/s, a hard swing
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_waterzap_test.qc:39
float VR_WZ_WaterAt (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WZ_WaterAt);
	// return VR_Liquid_Is(pointcontents(xAt - '0 0 8')) && pointcontents(xAt + '0 0 8') == CONTENT_EMPTY;
	return qc::VR_Liquid_Is (bi::pointcontents (xAt - glm::vec3 (0.0f, 0.0f, 8.0f))) &&
	       (bi::pointcontents (xAt + glm::vec3 (0.0f, 0.0f, 8.0f)) == qk::CONTENT_EMPTY);
}

// vr_waterzap_test.qc:45
float VR_WZ_Stretch (glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WZ_Stretch);
	float t90;
	float d, t0;
	// float d = 32;
	d = 32.0f;
	// while(d <= VR_WZ_REACH && VR_WZ_WaterAt(xAt + xDir * d))
	for (;;)
	{
		frame.loop ();
		t0 = d <= qk::VR_WZ_REACH;
		if (QI (t0))
		{
			t90 = qc::VR_WZ_WaterAt (xAt + (xDir * d));
		}
		if (!(t0 && t90))
			break;
		// d = d + 32;
		d = d + 32.0f;
	}
	// }
	// return d - 32;
	return d - 32.0f;
}

// vr_waterzap_test.qc:55
glm::vec3 VR_WZ_Dir (float xYaw)
{
	const FnFrame frame (fnum::VR_WZ_Dir);
	float ternary, ternary_77504, ternary_77505, ternary_77506;
	glm::vec3 dir;
	// vector dir = '0 0 0';
	dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// dir_x = xYaw == 0 ? 1 : (xYaw == 180 ? -1 : 0);
	if (xYaw == 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		if (xYaw == 180.0f)
		{
			ternary_77504 = -1.0f;
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		ternary = ternary_77504;
	}
	dir.x = ternary;
	// dir_y = xYaw == 90 ? 1 : (xYaw == 270 ? -1 : 0);
	if (xYaw == 90.0f)
	{
		ternary_77505 = 1.0f;
	}
	else
	{
		if (xYaw == 270.0f)
		{
			ternary_77506 = -1.0f;
		}
		else
		{
			ternary_77506 = 0.0f;
		}
		ternary_77505 = ternary_77506;
	}
	dir.y = ternary_77505;
	// return dir;
	return dir;
}

// vr_waterzap_test.qc:65
float VR_WZ_FindWater ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WZ_FindWater);
	float t3 = F (83985); // (read before written on a path: the VM's slot)
	float best, x, y, yaw, along, t0;
	glm::vec3 top, at;
	// float best = -1;
	best = -1.0f;
	// for(float x = -4032; x <= 4032; x = x + 64)
	x = -4032.0f;
	for (;;)
	{
		frame.loop ();
		if (!(x <= 4032.0f))
			break;
		// for(float y = -4032; y <= 4032; y = y + 64)
		y = -4032.0f;
		for (;;)
		{
			frame.loop ();
			if (!(y <= 4032.0f))
				break;
			// vector top = '0 0 4032';
			top = glm::vec3 (0.0f, 0.0f, 4032.0f);
			// top_x = x;
			top.x = x;
			// top_y = y;
			top.y = y;
			// vector at = liquidentry(top, top - '0 0 8064');
			at = bi::liquidentry (top, top - glm::vec3 (0.0f, 0.0f, 8064.0f));
			// if(at == top || !VR_WZ_WaterAt(at) || !VR_WZ_WaterAt(at + '96 0 0') || !VR_WZ_WaterAt(at - '96 0 0')
			t0 = qveq (at, top);
			if (!QI (t0))
			{
				t3 = !qc::VR_WZ_WaterAt (at);
			}
			t0 = t0 || t3;
			if (!QI (t0))
			{
				t3 = !qc::VR_WZ_WaterAt (at + glm::vec3 (96.0f, 0.0f, 0.0f));
			}
			t0 = t0 || t3;
			if (!QI (t0))
			{
				t3 = !qc::VR_WZ_WaterAt (at - glm::vec3 (96.0f, 0.0f, 0.0f));
			}
			t0 = t0 || t3;
			// || !VR_WZ_WaterAt(at + '0 96 0') || !VR_WZ_WaterAt(at - '0 96 0'))
			if (!QI (t0))
			{
				t3 = !qc::VR_WZ_WaterAt (at + glm::vec3 (0.0f, 96.0f, 0.0f));
			}
			t0 = t0 || t3;
			if (!QI (t0))
			{
				t3 = !qc::VR_WZ_WaterAt (at - glm::vec3 (0.0f, 96.0f, 0.0f));
			}
			if (t0 || t3)
			{
				// continue; // (not at its edge: the stage has room all round)
				// traceline(at, at + '0 0 170', TRUE, world);
			}
			else
			{
				bi::traceline (at, at + glm::vec3 (0.0f, 0.0f, 170.0f), 1.0f, G->world);
				// if(trace_fraction != 1)
				if (G->trace_fraction != 1.0f)
				{
					// continue;
					// for(float yaw = 0; yaw < 360; yaw = yaw + 90)
				}
				else
				{
					yaw = 0.0f;
					for (;;)
					{
						frame.loop ();
						if (!(yaw < 360.0f))
							break;
						// float along = VR_WZ_Stretch(at, VR_WZ_Dir(yaw));
						along = qc::VR_WZ_Stretch (at, qc::VR_WZ_Dir (yaw));
						// if(along > best)
						if (along > best)
						{
							// best = along;
							best = along;
							// vr_wz_surface = at;
							G->vr_wz_surface = at;
							// vr_wz_yaw = yaw;
							G->vr_wz_yaw = yaw;
						}
						// }
						yaw = yaw + 90.0f;
					}
					// }
				}
			}
			y = y + 64.0f;
		}
		// }
		x = x + 64.0f;
	}
	// return best >= 96;
	return best >= 96.0f;
}

// vr_waterzap_test.qc:102
float VR_WZ_Pitch (float xCase)
{
	const FnFrame frame (fnum::VR_WZ_Pitch);
	// if(xCase == 1) { return 55; }
	if (xCase == 1.0f)
	{
		return 55.0f;
	}
	// if(xCase == 2) { return 14; }
	if (xCase == 2.0f)
	{
		return 14.0f;
	}
	// if(xCase == 3) { return 0; }
	if (xCase == 3.0f)
	{
		return 0.0f;
	}
	// return 30;
	return 30.0f;
}

// vr_waterzap_test.qc:110
void VR_WaterZap_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterZap_TestFrame);
	float ask, t0, t4;
	int ternary;
	int p, m;
	glm::vec3 look, ahead, head, v0, v3;
	// float ask = cvar_hget(cvarh_vr_waterzap_test);
	ask = qbi::cvar_hget (G->cvarh_vr_waterzap_test);
	// if(ask)
	if (ask != 0.0f)
	{
		// cvar_set("vr_waterzap_test", "0");
		bi::cvar_set (qstr::vr_waterzap_test, qstr::n0);
		// if(!VR_WZ_FindWater())
		if (!QI (qc::VR_WZ_FindWater ()))
		{
			// bprint("waterzap: no open water on this map: the screenshot's taken\n");
			bi::bprint (qstr::waterzap_no_open_water_on_this);
			// return;
			return;
		}
		// vr_wz_case = ask;
		G->vr_wz_case = ask;
		// vr_wz_frame = 0;
		G->vr_wz_frame = 0.0f;
		// vr_wz_lit = 0;
		G->vr_wz_lit = 0.0f;
		// vr_wz_shot = 0;
		G->vr_wz_shot = 0.0f;
		// vr_wz_eye = vr_wz_surface + '0 0 80';
		G->vr_wz_eye = G->vr_wz_surface + glm::vec3 (0.0f, 0.0f, 80.0f);
		// if(ask == 3) { vr_wz_eye = vr_wz_surface + '0 0 50'; }
		if (ask == 3.0f)
		{
			G->vr_wz_eye = G->vr_wz_surface + glm::vec3 (0.0f, 0.0f, 50.0f);
		}
		// if(ask == 4) { vr_wz_eye = vr_wz_surface + '0 0 6'; }
		if (ask == 4.0f)
		{
			G->vr_wz_eye = G->vr_wz_surface + glm::vec3 (0.0f, 0.0f, 6.0f);
		}
		// bprint(sprintf("waterzap: case %g: the surface at %v, looking along yaw %g\n", ask, vr_wz_surface, vr_wz_yaw));
		bi::bprint (bi::sprintf (qstr::waterzap_case_g_the_surface_at, ask, G->vr_wz_surface, G->vr_wz_yaw));
		// cvar_set("vr_weapon_grip_mode", "1"); // (a weapon stays in the mock's hand, not gripping)
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// localcmd(sprintf("vr_mock_look %g 0\nvr_mock_hand main 0.2 1.2 -0.4 %g 0 0\n", VR_WZ_Pitch(ask), 70 - VR_WZ_Pitch(ask)));
		t0 = qc::VR_WZ_Pitch (ask);
		bi::localcmd (bi::sprintf (qstr::vr_mock_look_g_0_nl, t0, 70.0f - qc::VR_WZ_Pitch (ask)));
	}
	// if(!vr_wz_case)
	if (!QI (G->vr_wz_case))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// vr_wz_frame = vr_wz_frame + 1;
	G->vr_wz_frame = G->vr_wz_frame + 1.0f;
	// p.movetype = MOVETYPE_NOCLIP;
	Ent (p).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// p.flags = p.flags | FL_GODMODE;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
	// if(vr_wz_frame == VR_WZ_FRAME_FIRE)
	if (G->vr_wz_frame == qk::VR_WZ_FRAME_FIRE)
	{
		// vr_wz_drawn = watershockdrawn();
		G->vr_wz_drawn = bi::watershockdrawn ();
	}
	// if(vr_wz_frame > VR_WZ_FRAME_FIRE && !vr_wz_lit && watershockdrawn() > vr_wz_drawn)
	t4 = !G->vr_wz_lit;
	t0 = (G->vr_wz_frame > qk::VR_WZ_FRAME_FIRE) && t4;
	if (QI (t0))
	{
		bi::watershockdrawn ();
		t4 = F (OFS_RETURN) > G->vr_wz_drawn;
	}
	if (t0 && t4)
	{
		// vr_wz_lit = vr_wz_frame;
		G->vr_wz_lit = G->vr_wz_frame;
		// if(vr_wz_case == 3)
		if (G->vr_wz_case == 3.0f)
		{
			// vr_wz_eye = vr_wz_surface + '0 0 150' - VR_WZ_Dir(vr_wz_yaw) * 90;
			v0 = G->vr_wz_surface + glm::vec3 (0.0f, 0.0f, 150.0f);
			G->vr_wz_eye = v0 - (qc::VR_WZ_Dir (G->vr_wz_yaw) * 90.0f);
			// localcmd("vr_mock_look 35 0\n");
			bi::localcmd (qstr::vr_mock_look_35_0_nl);
		}
		// if(!vr_wz_shot && (vr_wz_lit ? vr_wz_frame >= vr_wz_lit + VR_WZ_FRAME_LIT : vr_wz_frame >= VR_WZ_FRAME_FIRE + VR_WZ_FRAME_GIVEUP))
	}
	t0 = !G->vr_wz_shot;
	if (QI (t0))
	{
		ternary = G->vr_wz_lit != 0.0f ? QI (G->vr_wz_frame >= (G->vr_wz_lit + qk::VR_WZ_FRAME_LIT))
		                               : QI (G->vr_wz_frame >= 160.0f);
	}
	if (t0 && QF (ternary))
	{
		// vr_wz_shot = vr_wz_frame;
		G->vr_wz_shot = G->vr_wz_frame;
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
	}
	// setorigin(p, vr_wz_eye - p.view_ofs);
	bi::setorigin (Ent (p), G->vr_wz_eye - E (p)->view_ofs);
	// vector look = '0 0 0';
	look = glm::vec3 (0.0f, 0.0f, 0.0f);
	// look_x = (vr_wz_case == 3 && vr_wz_lit) ? 35 : VR_WZ_Pitch(vr_wz_case);
	look.x = (G->vr_wz_case == 3.0f) && G->vr_wz_lit ? 35.0f : qc::VR_WZ_Pitch (G->vr_wz_case);
	// look_y = vr_wz_yaw;
	look.y = G->vr_wz_yaw;
	// p.angles = look;
	Ent (p).set (&qfields::angles, look);
	// p.v_angle = look;
	Ent (p).set (&qfields::v_angle, look);
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, 1.0f);
	// if(vr_wz_frame == VR_WZ_FRAME_GIVE)
	if (G->vr_wz_frame == qk::VR_WZ_FRAME_GIVE)
	{
		// localcmd("impulse 9\n");
		bi::localcmd (qstr::impulse_9_nl);
		// else if(vr_wz_frame == VR_WZ_FRAME_HAND)
	}
	else if (G->vr_wz_frame == qk::VR_WZ_FRAME_HAND)
	{
		// localcmd(vr_wz_case == 3 ? "impulse 153\n" : "impulse 161\n");
		bi::localcmd (Str (G->vr_wz_case == 3.0f ? qstr::impulse_153_nl.id () : qstr::impulse_161_nl.id ()));
		// else if(vr_wz_frame == VR_WZ_FRAME_HAND + 6 && vr_wz_case == 3)
	}
	else if ((G->vr_wz_frame == 14.0f) && (G->vr_wz_case == 3.0f))
	{
		// localcmd("impulse 241\n");
		bi::localcmd (qstr::impulse_241_nl);
		// else if(vr_wz_frame == VR_WZ_FRAME_FIRE && vr_wz_case == 3)
	}
	else if ((G->vr_wz_frame == drawBackFrame) && (G->vr_wz_case == 3.0f))
	{
		qc::VR_EH_HandTo (E (p)->handpos - (qc::VR_WZ_Dir (G->vr_wz_yaw) * drawBack), 0.0f);
	}
	else if ((G->vr_wz_frame == qk::VR_WZ_FRAME_FIRE) && (G->vr_wz_case == 3.0f))
	{
		// (the trigger: flat-screen's blow)
		bi::localcmd (qstr::attack_nl);
		qc::VR_EH_HandTo (E (p)->handpos + (qc::VR_WZ_Dir (G->vr_wz_yaw) * blowReach), blowTime);
		// else if(vr_wz_frame == VR_WZ_FRAME_FIRE && vr_wz_case != 4)
	}
	else if ((G->vr_wz_frame == qk::VR_WZ_FRAME_FIRE) && (G->vr_wz_case != 4.0f))
	{
		// localcmd("+attack\n");
		bi::localcmd (qstr::attack_nl);
		// else if(vr_wz_shot && vr_wz_frame == vr_wz_shot + VR_WZ_FRAME_END)
	}
	else
	{
		if (G->vr_wz_shot && (G->vr_wz_shot != 0.0f) && (G->vr_wz_frame == (G->vr_wz_shot + qk::VR_WZ_FRAME_END)))
		{
			// localcmd("-attack\n");
			bi::localcmd (qstr::attack_nl_2);
			// bprint(sprintf("waterzap: %g: the screenshot's taken\n", vr_wz_case));
			bi::bprint (bi::sprintf (qstr::waterzap_g_the_screenshot_s_taken, G->vr_wz_case));
			// vr_wz_case = 0;
			G->vr_wz_case = 0.0f;
		}
		// if(vr_wz_case == 3 && vr_wz_frame > VR_WZ_FRAME_HAND + 6)
	}
	if ((G->vr_wz_case == 3.0f) && (G->vr_wz_frame > 14.0f))
	{
		// (the knight impulse 241 made, by its name: the maps' own grunts come first among the monsters)
		m = bi::find (G->world, fld::classname, qstr::monster_knight).ofs ();
		// if(m)
		if (m)
		{
			// m.movetype = MOVETYPE_NONE;
			Ent (m).set (&qfields::movetype, qk::MOVETYPE_NONE);
			// m.health = 5000;
			Ent (m).set (&qfields::health, 5000.0f);
			// (DAMAGE_AIM: his start's own think gives it, held off below; without it no VR blow strikes him)
			Ent (m).set (&qfields::takedamage, 2.0f);
			// m.nextthink = time + 1;
			Ent (m).set (&qfields::nextthink, G->time + 1.0f);
			// (his place, until the hand goes back)
			if (G->vr_wz_frame < drawBackFrame)
			{
				// entity held = self;
				// self = p;
				{
					const SelfScope selfScope {Ent (p)};
					// vector ahead = VRGetWeaponFireRotFwd(cVR_MainHand);
					ahead = qc::VRGetWeaponFireRotFwd (game::self (), qk::cVR_MainHand);
					// vector head = VRGetMuzzlePos(cVR_MainHand);
					head = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
					// self = held;
				}
				// ahead_z = 0;
				ahead.z = 0.0f;
				// vr_wz_knight = head + normalize(ahead) * 14 - '0 0 12';
				G->vr_wz_knight = (head + (qbi::normalize (ahead) * 14.0f)) - glm::vec3 (0.0f, 0.0f, 12.0f);
			}
			// setorigin(m, vr_wz_knight);
			bi::setorigin (Ent (m), G->vr_wz_knight);
		}
		// if(vr_wz_case == 4 && vr_wz_frame >= VR_WZ_FRAME_FIRE && !vr_wz_shot)
	}
	if ((G->vr_wz_case == 4.0f) && (G->vr_wz_frame >= qk::VR_WZ_FRAME_FIRE) && (!G->vr_wz_shot))
	{
		// if(vr_wz_caster == world)
		if (G->vr_wz_caster == G->world)
		{
			// vr_wz_caster = spawn();
			G->vr_wz_caster = Ent (bi::spawn ().ofs ());
			// vr_wz_caster.classname = "monster_shambler";
			G->vr_wz_caster.set (&qfields::classname, qstr::monster_shambler);
			// vr_wz_caster.flags = FL_MONSTER;
			G->vr_wz_caster.set (&qfields::flags, qk::FL_MONSTER);
			// setorigin(vr_wz_caster, vr_wz_surface + VR_WZ_Dir(vr_wz_yaw) * 150 + '0 0 110');
			v3 = qc::VR_WZ_Dir (G->vr_wz_yaw) * 150.0f;
			bi::setorigin (G->vr_wz_caster, (G->vr_wz_surface + v3) + glm::vec3 (0.0f, 0.0f, 110.0f));
			// vr_wz_caster.enemy = p;
			G->vr_wz_caster.set (&qfields::enemy, Ent (p));
		}
		// if(vr_wz_frame - VR_WZ_FRAME_FIRE == floor((vr_wz_frame - VR_WZ_FRAME_FIRE) / 7) * 7)
		if ((G->vr_wz_frame - qk::VR_WZ_FRAME_FIRE) == (qbi::floor ((G->vr_wz_frame - qk::VR_WZ_FRAME_FIRE) / 7.0f) * 7.0f))
		{
			// entity oself = self;
			// self = vr_wz_caster;
			const SelfScope selfScope2 (G->vr_wz_caster);
			// CastLightning();
			qc::CastLightning ();
			// self = oself;
		}
		// };
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
