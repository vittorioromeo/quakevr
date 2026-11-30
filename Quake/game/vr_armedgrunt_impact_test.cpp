// vr_armedgrunt_impact_test.cpp -- the game code of QuakeC's vr_armedgrunt_impact_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_impact_test.h"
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
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int velocity_y = 17;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int localcmd = 39;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int ragdollshovetopple = 161;
constexpr int ragdollfling = 173;
constexpr int strcat = 9630;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGIT_Name = 21142;
constexpr int VR_AGIT_Side = 21143;
constexpr int VR_AGIT_HandTo = 21144;
constexpr int VR_AGIT_Swing = 21145;
constexpr int VR_AGIT_Press = 21146;
constexpr int VR_AGIT_HeadCheck = 21147;
constexpr int VR_AGIT_FindWall = 21148;
constexpr int VR_AGIT_LedgeName = 21149;
constexpr int VR_AGIT_Ledge = 21150;
constexpr int VR_AGIT_Frame = 21151;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_impact_test.qc:45
int VR_AGIT_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_Name, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509, ternary_77510, ternary_77511;
	// return c == VR_AGIT_PUSH ? "small push, lying" : c == VR_AGIT_WALK ? "you walking into it at 5 m/s, lying" :
	if (c == G->cVR_OffHand)
	{
		ternary = QSTR(73471, "small push, lying");
		// "gentle press, its torso on a wall";
		return ternary;
	}
	// return c == VR_AGIT_PUSH ? "small push, lying" : c == VR_AGIT_WALK ? "you walking into it at 5 m/s, lying" :
	if (c == G->TRUE_)
	{
		ternary_77501 = QSTR(73472, "you walking into it at 5 m/s, lying");
		// c == VR_AGIT_RUN ? "you walking into it at 10 m/s, lying" : c == VR_AGIT_TOPPLE ? "gentle topple" :
	}
	else
	{
		if (c == G->VR_ATT_DAGGER_)
		{
			ternary_77502 = QSTR(73473, "you walking into it at 10 m/s, lying");
		}
		else
		{
			if (c == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				ternary_77503 = QSTR(73474, "gentle topple");
				// c == VR_AGIT_SWING ? "held, the hand reversed in mid-air" : c == VR_AGIT_FALL ? "fall from height" :
			}
			else
			{
				if (c == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					ternary_77504 = QSTR(73475, "held, the hand reversed in mid-air");
				}
				else
				{
					if (c == G->AID_LAVA_NAILS_)
					{
						ternary_77505 = QSTR(73476, "fall from height");
						// c == VR_AGIT_FLOOR ? "thrown into the floor" : c == VR_AGIT_WALL ? "thrown into a wall" :
					}
					else
					{
						if (c == G->QVR_HS_RIGHT_HIP_HOLSTER_)
						{
							ternary_77506 = QSTR(73477, "thrown into the floor");
						}
						else
						{
							if (c == G->AID_PLASMA_)
							{
								ternary_77507 = QSTR(73478, "thrown into a wall");
								// c == VR_AGIT_BANG ? "held, banged into a wall" : c == VR_AGIT_PRESS ? "gentle press, its torso on the floor" :
							}
							else
							{
								if (c == G->FL_CLIENT_)
								{
									ternary_77508 = QSTR(73479, "held, banged into a wall");
								}
								else
								{
									if (c == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
									{
										ternary_77509 = QSTR(73480, "gentle press, its torso on the floor");
										// c == VR_AGIT_PRESS + 1 ? "gentle press, part 1 on the floor" : c == VR_AGIT_PRESS + 2 ? "gentle press, part 8 on the floor" :
									}
									else
									{
										if (c == 10.0f)
										{
											ternary_77510 = QSTR(73481, "gentle press, part 1 on the floor");
										}
										else
										{
											if (c == 11.0f)
											{
												ternary_77511 = QSTR(73482, "gentle press, part 8 on the floor");
												// "gentle press, its torso on a wall";
											}
											else
											{
												ternary_77511 = QSTR(73483, "gentle press, its torso on a wall");
											}
											ternary_77510 = ternary_77511;
										}
										ternary_77509 = ternary_77510;
									}
									ternary_77508 = ternary_77509;
								}
								ternary_77507 = ternary_77508;
							}
							ternary_77506 = ternary_77507;
						}
						ternary_77505 = ternary_77506;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_impact_test.qc:56
glm::vec3 VR_AGIT_Side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_Side, 4);
	// vector() VR_AGIT_Side = { return '1 0 0' * vr_agit_fw_y - '0 1 0' * vr_agit_fw_x; };
	return (glm::vec3(1.0f, 0.0f, 0.0f) * G->vr_agit_fw.y) - (glm::vec3(0.0f, 1.0f, 0.0f) * G->vr_agit_fw.x);
}

// vr_armedgrunt_impact_test.qc:60
void VR_AGIT_HandTo (glm::vec3 xAt, float xFor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_HandTo, 2);
	// localcmd(sprintf("vr_mock_hand_glide %g\nvr_mock_hand_to main %s\n", xFor, VR_AGTP_Xyz(xAt)));
	I(OFS_RETURN) = qc::VR_AGTP_Xyz(xAt);
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73484, "vr_mock_hand_glide %g\nvr_mock_hand_to main %s\n"), xFor, F(OFS_RETURN)));
	// };
}

// vr_armedgrunt_impact_test.qc:67
float VR_AGIT_Swing (int p, int g_, float t, float bang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_Swing, 2);
	float t1 = F(77520); // (read before written on a path: the VM's slot)
	float speed, ternary, each, t0, t2, t3;
	int ternary_77515;
	glm::vec3 mid, back, far_, v0;
	// vector mid = p.origin + VR_AGIT_Side() * VR_AGIT_ARM + '0 0 24';
	v0 = E(p)->origin;
	QSETV(OFS_RETURN, qc::VR_AGIT_Side());
	mid = (v0 + (QV(OFS_RETURN) * G->FL_MONSTER_)) + glm::vec3(0.0f, 0.0f, 24.0f);
	// vector back = mid - vr_agit_fw * 32; // (a good swing's way: your grip gets the body up to speed before your hand arrives)
	back = mid - (G->vr_agit_fw * 32.0f);
	// vector far = mid + vr_agit_fw * 72;
	far_ = mid + (G->vr_agit_fw * 72.0f);
	// if(vr_agit_swing >= 4 && cvar_hget(cvarh_vr_agrunt_debug) >= 2)
	t0 = G->vr_agit_swing >= 4.0f;
	if (QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug) >= 2.0f;
	}
	if (t0 && t1)
	{
		// traceline(p.handpos, p.handpos + vr_agit_fw * 128, TRUE, g); // (the rule's: VR_AG_FallImpact)
		QBUILTIN(qb::traceline, E(p)->handpos, E(p)->handpos + (G->vr_agit_fw * 128.0f), G->TRUE_, g_);
		// VR_AGT_Print(sprintf("hand %.0f off the wall, its body %.0f; ahead %.1f units (solid %g) normal %v, reach %g share %g", (vr_agit_wall - p.handpos) * vr_agit_fw,
		t0 = qdot(G->vr_agit_wall - E(p)->handpos, G->vr_agit_fw);
		// (vr_agit_wall - g.origin) * vr_agit_fw, trace_fraction * 128, trace_startsolid, trace_plane_normal,
		t1 = qdot(G->vr_agit_wall - E(g_)->origin, G->vr_agit_fw);
		t2 = G->trace_fraction * 128.0f;
		// cvar_hget(cvarh_vr_agrunt_fall_impact_reach), cvar_hget(cvarh_vr_agrunt_fall_impact_held)));
		t3 = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_impact_reach);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_impact_held);
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73485, "hand %.0f off the wall, its body %.0f; ahead %.1f units (sol..."), t0, t1, t2, G->trace_startsolid, G->trace_plane_normal, t3, F(OFS_RETURN))));
	}
	// float speed = cvar_hget(cvarh_scratch3) > 0 ? cvar_hget(cvarh_scratch3) : VR_AGIT_HAND; // (scratch3: the hand's m/s)
	t0 = qbi::cvar_hget(G->cvarh_scratch3) > 0.0f;
	if (QI(t0))
	{
		t0 = qbi::cvar_hget(G->cvarh_scratch3);
		ternary = t0;
	}
	else
	{
		ternary = G->FL_CLIENT_;
	}
	speed = ternary;
	// float each = vlen(far - back) / (speed * VRMetersToUnits()); // s a swing's way
	t0 = qbi::vlen(far_ - back);
	t1 = speed * qc::VRMetersToUnits();
	each = t0 / t1;
	// if(vr_agit_swing == 0)
	if (G->vr_agit_swing == 0.0f)
	{
		// localcmd(cvar_hget(cvarh_scratch2) > 0 ? "vr_mock_hand_glide 0\nvr_mock_hand_to main ragdoll head 0\n" :
		t0 = qbi::cvar_hget(G->cvarh_scratch2) > 0.0f;
		if (QI(t0))
		{
			ternary_77515 = QSTR(73486, "vr_mock_hand_glide 0\nvr_mock_hand_to main ragdoll head 0\n");
			// "vr_mock_hand_glide 0\nvr_mock_hand_to main ragdoll 0\n"); // (scratch2 1: by its head)
		}
		else
		{
			ternary_77515 = QSTR(73487, "vr_mock_hand_glide 0\nvr_mock_hand_to main ragdoll 0\n");
		}
		QBUILTIN(qb::localcmd, ternary_77515);
		// vr_agit_swing = 1;
		G->vr_agit_swing = 1.0f;
		// else if(vr_agit_swing == 1 && t >= 0.1)
	}
	else if ((G->vr_agit_swing == 1.0f) && (t >= 0.100000001f))
	{
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// vr_agit_swing = 2;
		G->vr_agit_swing = 2.0f;
		// else if(vr_agit_swing == 2 && t >= 0.25)
	}
	else if ((G->vr_agit_swing == 2.0f) && (t >= 0.25f))
	{
		// vr_agit_held = VR_AG_HeldByHand(g);
		G->vr_agit_held = qc::VR_AG_HeldByHand(g_);
		// VR_AGT_Print(sprintf("%s: taken %g, up %.0f units", VR_AGIT_Name(vr_agit_case), vr_agit_held, g.origin_z - p.origin_z));
		I(OFS_RETURN) = qc::VR_AGIT_Name(G->vr_agit_case);
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73488, "%s: taken %g, up %.0f units"), F(OFS_RETURN), G->vr_agit_held, E(g_)->origin.z - E(p)->origin.z)));
		// VR_AGIT_HandTo(back, 0.5);
		qc::VR_AGIT_HandTo(back, 0.5f);
		// vr_agit_swing = 3;
		G->vr_agit_swing = 3.0f;
		// else if(vr_agit_swing == 3 && t >= 1)
	}
	else
	{
		t1 = t >= 1.0f;
		if ((G->vr_agit_swing == 3.0f) && t1)
		{
			// VR_AGT_Print(sprintf("%s: swung from %.0f units off the wall, up %.0f, at %g m/s", VR_AGIT_Name(vr_agit_case),
			I(OFS_RETURN) = qc::VR_AGIT_Name(G->vr_agit_case);
			// (vr_agit_wall - g.origin) * vr_agit_fw, g.origin_z - p.origin_z, speed));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73489, "%s: swung from %.0f units off the wall, up %.0f, at %g m/s"), F(OFS_RETURN), qdot(G->vr_agit_wall - E(g_)->origin, G->vr_agit_fw), E(g_)->origin.z - E(p)->origin.z, speed)));
			// VR_AGIT_HandTo(far, each);
			qc::VR_AGIT_HandTo(far_, each);
			// vr_agit_swing = 4;
			G->vr_agit_swing = 4.0f;
			// else if(vr_agit_swing == 4 && t >= 1 + each)
		}
		else
		{
			if (G->vr_agit_swing == 4.0f && t >= (1.0f + each))
			{
				// VR_AGT_Print(sprintf("%s: swung to %.0f units off the wall", VR_AGIT_Name(vr_agit_case), (vr_agit_wall - g.origin) * vr_agit_fw));
				I(OFS_RETURN) = qc::VR_AGIT_Name(G->vr_agit_case);
				qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73490, "%s: swung to %.0f units off the wall"), F(OFS_RETURN), qdot(G->vr_agit_wall - E(g_)->origin, G->vr_agit_fw))));
				// if(!bang)
				if (!QI(bang))
				{
					// VR_AGIT_HandTo(back, each); // (reversed in mid-air, at once)
					qc::VR_AGIT_HandTo(back, each);
				}
				// vr_agit_swing = 5;
				G->vr_agit_swing = 5.0f;
				// else if(vr_agit_swing == 5 && t >= 1 + each * 2 + 0.3)
			}
			else
			{
				if (G->vr_agit_swing == 5.0f && t >= ((1.0f + (each * 2.0f)) + 0.300000012f))
				{
					// localcmd("-grabmain\n");
					QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
					// return TRUE;
					return G->TRUE_;
				}
				// return vr_agit_swing > 5;
			}
		}
	}
	return G->vr_agit_swing > 5.0f;
}

// vr_armedgrunt_impact_test.qc:128
float VR_AGIT_Press (int p, int g_, float t, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_Press, 2);
	float part, ternary, ternary_77505, ternary_77506, ternary_77507, u, press, ternary_77525, t2;
	glm::vec3 way, ternary_77512, to, ternary_77518, at, v0, v1;
	// float part = c == VR_AGIT_PRESS + 1 ? 1 : c == VR_AGIT_PRESS + 2 ? 8 : 0;
	if (c == 10.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		if (c == 11.0f)
		{
			ternary_77505 = 8.0f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		ternary = ternary_77505;
	}
	part = ternary;
	// part = cvar_hget(cvarh_scratch2) > 0 ? cvar_hget(cvarh_scratch2) - 1 : part; // (scratch2 n: part n - 1)
	t2 = qbi::cvar_hget(G->cvarh_scratch2) > 0.0f;
	if (QI(t2))
	{
		ternary_77506 = qbi::cvar_hget(G->cvarh_scratch2) - 1.0f;
	}
	else
	{
		ternary_77506 = part;
	}
	part = ternary_77506;
	// part = cvar_hget(cvarh_scratch2) < 0 ? vr_agit_round : part; // (scratch2 -1, with scratch4: each round the next part)
	t2 = qbi::cvar_hget(G->cvarh_scratch2) < 0.0f;
	if (QI(t2))
	{
		ternary_77507 = G->vr_agit_round;
	}
	else
	{
		ternary_77507 = part;
	}
	part = ternary_77507;
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits();
	// vector way = c == VR_AGIT_PRESS_WALL ? vr_agit_fw : '0 0 -1';
	if (c == G->IID_EMPATHY_SHIELDS_)
	{
		ternary_77512 = G->vr_agit_fw;
	}
	else
	{
		ternary_77512 = glm::vec3(0.0f, 0.0f, -1.0f);
	}
	way = ternary_77512;
	// if(vr_agit_phase == 0)
	if (G->vr_agit_phase == 0.0f)
	{
		// vector to = c == VR_AGIT_PRESS_WALL ? vr_agit_fw : g.origin - p.origin;
		if (c == G->IID_EMPATHY_SHIELDS_)
		{
			ternary_77518 = G->vr_agit_fw;
		}
		else
		{
			ternary_77518 = E(g_)->origin - E(p)->origin;
		}
		to = ternary_77518;
		// to_z = 0;
		to.z = 0.0f;
		// vector at = g.origin - normalize(to) * 28; // (you step up to it)
		v0 = E(g_)->origin;
		v1 = qbi::normalize(to) * 28.0f;
		at = v0 - v1;
		// at_z = p.origin_z;
		at.z = E(p)->origin.z;
		// setorigin(p, at);
		QBUILTIN(qb::setorigin, p, at);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_AGIT_HandTo(p.origin + '0 0 8', 0);
		qc::VR_AGIT_HandTo(E(p)->origin + glm::vec3(0.0f, 0.0f, 8.0f), 0.0f);
		// vr_agit_health = g.health;
		G->vr_agit_health = E(g_)->health;
		// vr_agit_dealt = vr_rimp_dealt;
		G->vr_agit_dealt = G->vr_rimp_dealt;
		// vr_agit_phase = 1;
		G->vr_agit_phase = 1.0f;
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_agit_phase == 1 && t >= 0.1)
	if ((G->vr_agit_phase == 1.0f) && (t >= 0.100000001f))
	{
		// localcmd(sprintf("vr_mock_hand_glide 0.4\nvr_mock_hand_to main ragdoll %g\n", part));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73491, "vr_mock_hand_glide 0.4\nvr_mock_hand_to main ragdoll %g\n"), part));
		// vr_agit_phase = 2;
		G->vr_agit_phase = 2.0f;
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_agit_phase == 2 && t >= 0.55)
	if ((G->vr_agit_phase == 2.0f) && (t >= 0.550000012f))
	{
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// vr_agit_phase = 3;
		G->vr_agit_phase = 3.0f;
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_agit_phase == 3 && t >= 0.6)
	if ((G->vr_agit_phase == 3.0f) && (t >= 0.600000024f))
	{
		// float press = cvar_hget(cvarh_scratch3) > 0 ? cvar_hget(cvarh_scratch3) : 2; // (scratch3: the press's m/s)
		t2 = qbi::cvar_hget(G->cvarh_scratch3) > 0.0f;
		if (QI(t2))
		{
			t2 = qbi::cvar_hget(G->cvarh_scratch3);
			ternary_77525 = t2;
		}
		else
		{
			ternary_77525 = 2.0f;
		}
		press = ternary_77525;
		// VR_AGIT_HandTo(p.handpos + way * 16, 16 / (press * u));
		qc::VR_AGIT_HandTo(E(p)->handpos + (way * 16.0f), 16.0f / (press * u));
		// vr_agit_phase = 4;
		G->vr_agit_phase = 4.0f;
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_agit_phase == 4 && t >= 0.75)
	if ((G->vr_agit_phase == 4.0f) && (t >= 0.75f))
	{
		// vr_agit_held = VR_AG_HeldByHand(g);
		G->vr_agit_held = qc::VR_AG_HeldByHand(g_);
		// VR_AGT_Print(sprintf("%s: part %g taken %g, health %g, your hand %.0f up from your feet", VR_AGIT_Name(c), part, vr_agit_held, g.health,
		I(OFS_RETURN) = qc::VR_AGIT_Name(c);
		// p.handpos_z - p.absmin_z));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73492, "%s: part %g taken %g, health %g, your hand %.0f up from your..."), F(OFS_RETURN), part, G->vr_agit_held, E(g_)->health, E(p)->handpos.z - E(p)->absmin.z)));
		// vr_agit_phase = 5;
		G->vr_agit_phase = 5.0f;
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_agit_phase == 5 && t >= 1.5)
	if ((G->vr_agit_phase == 5.0f) && (t >= 1.5f))
	{
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_impact_test.qc:181
void VR_AGIT_HeadCheck (int p, int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_HeadCheck, 7);
	int oldself, far_, near_;
	glm::vec3 over, in;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// vector over = g.origin + '13 5 28';
	over = E(g_)->origin + glm::vec3(13.0f, 5.0f, 28.0f);
	// entity far = VR_Headbutt_Target(over, normalize(g.origin - over));
	QSETV(OFS_RETURN, qbi::normalize(E(g_)->origin - over));
	far_ = qc::VR_Headbutt_Target(over, QV(OFS_RETURN));
	// vector in = g.origin + '0 0 12';
	in = E(g_)->origin + glm::vec3(0.0f, 0.0f, 12.0f);
	// entity near = VR_Headbutt_Target(in, '0 0 -1');
	near_ = qc::VR_Headbutt_Target(in, glm::vec3(0.0f, 0.0f, -1.0f));
	// self = oldself;
	G->self = Ent (oldself);
	// near.classname), far != g && near == g);
	QBUILTIN(qb::sprintf, QSTR(73496, "impact bending over it, lying: a head 31 units off its middl..."), E(far_)->classname.bits (), E(near_)->classname.bits ());
	qc::VR_AGT_Check(QI(F(OFS_RETURN)), float((far_ != g_) && (near_ == g_)));
	// };
}

// vr_armedgrunt_impact_test.qc:196
void VR_AGIT_FindWall (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_FindWall, 1);
	float k, d, flat, i, t0;
	glm::vec3 fw, at, o, v0, v1;
	// for(float k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 8.0f)) break;
		// makevectors('0 1 0' * (p.angles_y + k * 45));
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * (E(p)->angles.y + (k * 45.0f)));
		// vector fw = v_forward;
		fw = G->v_forward;
		// traceline(p.origin, p.origin + fw * 3000, TRUE, p);
		QBUILTIN(qb::traceline, E(p)->origin, E(p)->origin + (fw * 3000.0f), G->TRUE_, p);
		// vector at = trace_endpos;
		at = G->trace_endpos;
		// float d = trace_fraction * 3000;
		d = G->trace_fraction * 3000.0f;
		// vr_agit_fw = fw;
		G->vr_agit_fw = fw;
		// vr_agit_wall = at;
		G->vr_agit_wall = at;
		// float flat = (d >= 100 && d < 2900);
		flat = (d >= 100.0f) && (d < 2900.0f);
		// for(float i = 0; i < 9 && flat; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (3);
			if (!((i < 9.0f) && flat)) break;
			// vector o = p.origin + VR_AGIT_Side() * (floor(i / 3) - 1) * 48 + '0 0 1' * ((i - floor(i / 3) * 3) * 32 - 16);
			v0 = E(p)->origin;
			QSETV(OFS_RETURN, qc::VR_AGIT_Side());
			v1 = QV(OFS_RETURN);
			t0 = qbi::floor(i / 3.0f) - 1.0f;
			v0 = v0 + ((v1 * t0) * 48.0f);
			t0 = qbi::floor(i / 3.0f) * 3.0f;
			o = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * (((i - t0) * 32.0f) - 16.0f));
			// traceline(o, o + fw * 3000, TRUE, p);
			QBUILTIN(qb::traceline, o, o + (fw * 3000.0f), G->TRUE_, p);
			// flat = (fabs(trace_fraction * 3000 - d) < 8);
			flat = qbi::fabs((G->trace_fraction * 3000.0f) - d) < 8.0f;
			// }
			i = i + 1.0f;
		}
		// if(flat)
		if (flat != 0.0f)
		{
			// VR_AGT_Print(sprintf("the wall: %.0f units off, way %g of 8", d, k));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73497, "the wall: %.0f units off, way %g of 8"), d, k)));
			// return;
			return;
		}
		// }
		k = k + 1.0f;
	}
	// VR_AGT_Print("no flat wall found");
	qc::VR_AGT_Print(QSTR(73498, "no flat wall found"));
	// };
}

// vr_armedgrunt_impact_test.qc:236
int VR_AGIT_LedgeName (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_LedgeName, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return c == 0 ? "off the tower (280)" : c == 1 ? "off the long ledge (240)" : c == 2 ? "off the block (96)" :
	if (c == 0.0f)
	{
		ternary = QSTR(73499, "off the tower (280)");
		// c == 3 ? "off the tower, staggering (280)" : c == 4 ? "off the tower, on its feet (280)" : "off the block, on its feet (96)";
		return ternary;
	}
	// return c == 0 ? "off the tower (280)" : c == 1 ? "off the long ledge (240)" : c == 2 ? "off the block (96)" :
	if (c == 1.0f)
	{
		ternary_77501 = QSTR(73500, "off the long ledge (240)");
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = QSTR(73501, "off the block (96)");
			// c == 3 ? "off the tower, staggering (280)" : c == 4 ? "off the tower, on its feet (280)" : "off the block, on its feet (96)";
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = QSTR(73502, "off the tower, staggering (280)");
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77504 = QSTR(73503, "off the tower, on its feet (280)");
				}
				else
				{
					ternary_77504 = QSTR(73504, "off the block, on its feet (96)");
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_impact_test.qc:242
void VR_AGIT_Ledge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_Ledge, 3);
	float t1 = F(77531); // (read before written on a path: the VM's slot)
	float u, c, t, ternary_77525, fell, t0, t2, t4;
	int p, g_, ternary_77518, ternary_77519, oldself, ternary_77527, ternary_77528, ternary_77529;
	glm::vec3 at, ternary, ternary_77509, ternary_77512, ternary_77515, oldpos;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits();
	// float c = vr_agit_lc;
	c = G->vr_agit_lc;
	// vector at = c == 1 ? '112 400 72' : (c == 2 || c == 5) ? '16 -310 120' : '112 -160 304';
	if (c == 1.0f)
	{
		ternary = glm::vec3(112.0f, 400.0f, 72.0f);
	}
	else
	{
		t1 = c == 5.0f;
		if ((c == 2.0f) || t1)
		{
			ternary_77509 = glm::vec3(16.0f, -310.0f, 120.0f);
		}
		else
		{
			ternary_77509 = glm::vec3(112.0f, -160.0f, 304.0f);
		}
		ternary = ternary_77509;
	}
	at = ternary;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c == 0)
		if (c == 0.0f)
		{
			// vr_agit_lkeep1 = cvar_hget(cvarh_vr_knockdown_ledge);
			G->vr_agit_lkeep1 = qbi::cvar_hget(G->cvarh_vr_knockdown_ledge);
			// vr_agit_lkeep2 = cvar_hget(cvarh_vr_knockdown_chance);
			G->vr_agit_lkeep2 = qbi::cvar_hget(G->cvarh_vr_knockdown_chance);
			// if(cvar_hget(cvarh_scratch1) > 0)
			t0 = qbi::cvar_hget(G->cvarh_scratch1) > 0.0f;
			if (QI(t0))
			{
				// c = vr_agit_lc = cvar_hget(cvarh_scratch1) - 1;
				G->vr_agit_lc = qbi::cvar_hget(G->cvarh_scratch1) - 1.0f;
				c = G->vr_agit_lc;
				// at = c == 1 ? '112 400 72' : (c == 2 || c == 5) ? '16 -310 120' : '112 -160 304';
				if (c == 1.0f)
				{
					ternary_77512 = glm::vec3(112.0f, 400.0f, 72.0f);
				}
				else
				{
					if ((c == 2.0f) || (c == 5.0f))
					{
						ternary_77515 = glm::vec3(16.0f, -310.0f, 120.0f);
					}
					else
					{
						ternary_77515 = glm::vec3(112.0f, -160.0f, 304.0f);
					}
					ternary_77512 = ternary_77515;
				}
				at = ternary_77512;
			}
			// cvar_set("vr_knockdown_ledge", c == 3 ? "0" : ftos(vr_agit_lkeep1));
		}
		if (c == 3.0f)
		{
			ternary_77518 = QSTR(53525, "0");
		}
		else
		{
			ternary_77518 = QBUILTINI(qb::ftos, G->vr_agit_lkeep1);
		}
		QBUILTIN(qb::cvar_set, QSTR(52577, "vr_knockdown_ledge"), ternary_77518);
		// cvar_set("vr_knockdown_chance", c >= 4 ? "0" : "100");
		if (c >= 4.0f)
		{
			ternary_77519 = QSTR(53525, "0");
		}
		else
		{
			ternary_77519 = QSTR(61166, "100");
		}
		QBUILTIN(qb::cvar_set, QSTR(52554, "vr_knockdown_chance"), ternary_77519);
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// setorigin(p, at + '40 0 0');
		QBUILTIN(qb::setorigin, p, at + glm::vec3(40.0f, 0.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 40);
		I(OFS_RETURN) = qc::VR_AGT_Spawn(4.0f, 40.0f);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = Ent (I(OFS_RETURN));
		// setorigin(g, at);
		QBUILTIN(qb::setorigin, g_, at);
		// g.angles_y = 180;
		QSETF(g_, fld::angles_y, 732539, 180.0f);
		// vr_agit_t0 = time;
		G->vr_agit_t0 = G->time;
		// vr_agit_drop_at = 0;
		G->vr_agit_drop_at = 0.0f;
		// vr_agit_still = 0;
		G->vr_agit_still = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_agit_t0 + 0.4)
		t0 = !E(g_)->takedamage;
		if (!QI(t0))
		{
			t1 = G->time < (G->vr_agit_t0 + 0.400000006f);
		}
		if (t0 || t1)
		{
			// return; // (started)
			return;
		}
		// if(g.vr_wp_pack)
		if (E(g_)->vr_wp_pack)
		{
			// remove(g.vr_wp_pack); // (as VR_AGIT_Frame)
			QBUILTIN(qb::remove, E(g_)->vr_wp_pack.bits ());
			// g.vr_wp_pack = world;
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// g.health = 2000; // (the fall's damage never kills it: a death drops it anyway)
		Ent (g_).set (&qfields::health, 2000.0f);
		// traceline(g.origin - '40 0 0', g.origin - '40 0 2000', TRUE, g);
		QBUILTIN(qb::traceline, E(g_)->origin - glm::vec3(40.0f, 0.0f, 0.0f), E(g_)->origin - glm::vec3(40.0f, 0.0f, 2000.0f), G->TRUE_, g_);
		// VR_AGT_Print(sprintf("%s: at %v, on the floor %g, the ground past its edge %.0f units below it", VR_AGIT_LedgeName(c), g.origin,
		I(OFS_RETURN) = qc::VR_AGIT_LedgeName(c);
		// (g.flags & FL_ONGROUND) != 0, g.absmin_z - trace_endpos_z));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73517, "%s: at %v, on the floor %g, the ground past its edge %.0f un..."), F(OFS_RETURN), E(g_)->origin, float((float)((int)E(g_)->flags & (int)G->FL_ONGROUND_) != 0.0f), E(g_)->absmin.z - G->trace_endpos.z)));
		// vector oldpos = g.origin;
		oldpos = E(g_)->origin;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// vr_bash_exhaust_dmg = 0;
		G->vr_bash_exhaust_dmg = 0.0f;
		// vr_bash_exhaust_push = 0;
		G->vr_bash_exhaust_push = 0.0f;
		// VR_Bash_Hit(g, g.origin, '-1 0 0', QVR_HITKIND_SHOVE, -1, 1, 1);
		qc::VR_Bash_Hit(g_, E(g_)->origin, glm::vec3(-1.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, -1.0f, 1.0f, 1.0f);
		// self = oldself;
		G->self = Ent (oldself);
		// VR_AGT_Print(sprintf("%s: shoved: down %g, stagger %g, velocity %v", VR_AGIT_LedgeName(c), g.vr_knockdown, g.vr_kd_stagger, g.velocity));
		I(OFS_RETURN) = qc::VR_AGIT_LedgeName(c);
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73518, "%s: shoved: down %g, stagger %g, velocity %v"), F(OFS_RETURN), E(g_)->vr_knockdown, E(g_)->vr_kd_stagger, E(g_)->velocity)));
		// vr_agit_lz = oldpos_z;
		G->vr_agit_lz = oldpos.z;
		// vr_agit_lowest = oldpos_z;
		G->vr_agit_lowest = oldpos.z;
		// vr_agit_llast = g.origin;
		G->vr_agit_llast = E(g_)->origin;
		// vr_agit_t0 = time;
		G->vr_agit_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// float t = time - vr_agit_t0;
		t = G->time - G->vr_agit_t0;
		// vr_agit_lowest = min(vr_agit_lowest, g.origin_z);
		G->vr_agit_lowest = qbi::min_(G->vr_agit_lowest, E(g_)->origin.z);
		// if(!g.vr_ag_prop && vr_agit_drop_at == 0)
		if (QCPP_ENOT(E(g_)->vr_ag_prop) && (G->vr_agit_drop_at == 0.0f))
		{
			// vr_agit_drop_at = time;
			G->vr_agit_drop_at = G->time;
		}
		// vr_agit_still = (vlen(g.origin - vr_agit_llast) < 1) ? vr_agit_still + 1 : 0;
		t0 = qbi::vlen(E(g_)->origin - G->vr_agit_llast) < 1.0f;
		if (QI(t0))
		{
			ternary_77525 = G->vr_agit_still + 1.0f;
		}
		else
		{
			ternary_77525 = 0.0f;
		}
		G->vr_agit_still = ternary_77525;
		// vr_agit_llast = g.origin;
		G->vr_agit_llast = E(g_)->origin;
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 2)
		t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug) >= 2.0f;
		if (QI(t0))
		{
			// VR_AGT_Print(sprintf("t %.2f z %.0f health %g down %g stagger %g", t, g.origin_z, g.health, g.vr_knockdown, g.vr_kd_stagger));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73519, "t %.2f z %.0f health %g down %g stagger %g"), t, E(g_)->origin.z, E(g_)->health, E(g_)->vr_knockdown, E(g_)->vr_kd_stagger)));
		}
		// float fell = vr_agit_lz - vr_agit_lowest;
		fell = G->vr_agit_lz - G->vr_agit_lowest;
		// if(vr_agit_drop_at == 0 && t < 7 && vr_agit_still < 40)
		t0 = (G->vr_agit_drop_at == 0.0f) && (t < 7.0f);
		if (t0 && (G->vr_agit_still < 40.0f))
		{
			// return;
			return;
		}
		// VR_AGIT_LedgeName(c), vr_agit_drop_at > 0 ? sprintf("dropped at %.2f s", vr_agit_drop_at - vr_agit_t0) : "kept", fell, g.health,
		I(OFS_RETURN) = qc::VR_AGIT_LedgeName(c);
		t1 = F(OFS_RETURN);
		if (G->vr_agit_drop_at > 0.0f)
		{
			t0 = QBUILTINF(qb::sprintf, QSTR(73470, "dropped at %.2f s"), G->vr_agit_drop_at - G->vr_agit_t0);
			ternary_77527 = QI(t0);
		}
		else
		{
			ternary_77527 = QSTR(72802, "kept");
			// g.vr_ag_fall_hit / u, g.vr_ag_fall_down / u, g.vr_knockdown),
		}
		QBUILTIN(qb::sprintf, QSTR(73520, "ledge %s: %s; fell %.0f units, health 2000 to %g; hardest im..."), t1, ternary_77527, fell, E(g_)->health, E(g_)->vr_ag_fall_hit / u, E(g_)->vr_ag_fall_down / u, E(g_)->vr_knockdown);
		// c == 2 ? (vr_agit_drop_at > 0) == (g.vr_ag_fall_hit >= cvar_hget(cvarh_vr_agrunt_fall_keep_impact) * u) : ((c == 5 ? vr_agit_drop_at == 0 : vr_agit_drop_at > 0)
		t1 = F(OFS_RETURN);
		if (c == 2.0f)
		{
			t0 = G->vr_agit_drop_at > 0.0f;
			t2 = E(g_)->vr_ag_fall_hit;
			t4 = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_keep_impact) * u;
			ternary_77528 = QI(t0 == (t2 >= t4));
		}
		else
		{
			if (c == 5.0f)
			{
				ternary_77529 = QI(G->vr_agit_drop_at == 0.0f);
			}
			else
			{
				ternary_77529 = QI(G->vr_agit_drop_at > 0.0f);
			}
			ternary_77528 = QI(QF(ternary_77529) && (fell >= 64.0f));
		}
		qc::VR_AGT_Check(QI(t1), QF(ternary_77528));
		// vr_agit_lc = vr_agit_lc + 1;
		G->vr_agit_lc = G->vr_agit_lc + 1.0f;
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
		// if(vr_agit_lc >= VR_AGIT_LEDGES || cvar_hget(cvarh_scratch1) > 0)
		t0 = G->vr_agit_lc >= G->QVR_HS_RIGHT_HIP_HOLSTER_;
		if (!QI(t0))
		{
			t1 = qbi::cvar_hget(G->cvarh_scratch1) > 0.0f;
		}
		if (t0 || t1)
		{
			// vr_agit_lc = 0;
			G->vr_agit_lc = 0.0f;
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear();
			// cvar_set("vr_knockdown_ledge", ftos(vr_agit_lkeep1));
			QBUILTIN(qb::ftos, G->vr_agit_lkeep1);
			QBUILTIN(qb::cvar_set, QSTR(52577, "vr_knockdown_ledge"), F(OFS_RETURN));
			// cvar_set("vr_knockdown_chance", ftos(vr_agit_lkeep2));
			QBUILTIN(qb::ftos, G->vr_agit_lkeep2);
			QBUILTIN(qb::cvar_set, QSTR(52554, "vr_knockdown_chance"), F(OFS_RETURN));
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
		}
		// };
	}
}

// vr_armedgrunt_impact_test.qc:344
void VR_AGIT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGIT_Frame, 2);
	float t1 = F(77539); // (read before written on a path: the VM's slot)
	float u, c, wallcase, off, ternary, ternary_77508, ternary_77509, right, ternary_77517, t, over, ternary_77520, ternary_77524, ternary_77525, most, wants, dropped, hard, alone, ternary_77534, t0, t6;
	int p, g_, w, k, ternary_77530, ternary_77531, ternary_77532;
	glm::vec3 stand, side, to, v0;
	// if(mapname == "vrclimb")
	if (QCPP_SEQ(G->mapname, QSTR(73521, "vrclimb")))
	{
		// VR_AGIT_Ledge();
		qc::VR_AGIT_Ledge();
		// return;
		return;
	}
	// if(mapname != "vrfiringrange")
	if (QI(QCPP_SNE(G->mapname, QSTR(73522, "vrfiringrange"))))
	{
		// VR_AGT_Print(sprintf("impact: NOT RUN on %s: map vrfiringrange (its ledges: map vrclimb)", mapname));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73523, "impact: NOT RUN on %s: map vrfiringrange (its ledges: map vr..."), G->mapname)));
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
		// return;
		return;
	}
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits();
	// float c = vr_agit_case;
	c = G->vr_agit_case;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c == 0 && vr_agit_round == 0)
		if ((c == 0.0f) && (G->vr_agit_round == 0.0f))
		{
			// vr_agit_home = p.origin;
			G->vr_agit_home = E(p)->origin;
			// VR_AGIT_FindWall(p);
			qc::VR_AGIT_FindWall(p);
			// vr_agit_keep_yank = cvar_hget(cvarh_vr_agrunt_disarm_yank);
			G->vr_agit_keep_yank = qbi::cvar_hget(G->cvarh_vr_agrunt_disarm_yank);
			// cvar_set("vr_agrunt_disarm_yank", "0"); // (a hand on its body here, never on its weapon)
			QBUILTIN(qb::cvar_set, QSTR(51267, "vr_agrunt_disarm_yank"), QSTR(53525, "0"));
			// vr_agit_keep_impact = cvar_hget(cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agit_keep_impact = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_keep_impact);
			// cvar_set("vr_agrunt_fall_keep_impact", ftos(VR_AGIT_IMPACT));
			QBUILTIN(qb::ftos, G->VR_AGIT_IMPACT_);
			QBUILTIN(qb::cvar_set, QSTR(51279, "vr_agrunt_fall_keep_impact"), F(OFS_RETURN));
			// if(cvar_hget(cvarh_scratch1) > 0)
			t0 = qbi::cvar_hget(G->cvarh_scratch1) > 0.0f;
			if (QI(t0))
			{
				// c = vr_agit_case = cvar_hget(cvarh_scratch1) - 1;
				G->vr_agit_case = qbi::cvar_hget(G->cvarh_scratch1) - 1.0f;
				c = G->vr_agit_case;
			}
			// p.flags = p.flags | FL_NOTARGET;
		}
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// p.weapon2 = WID_FIST;
		Ent (p).set (&qfields::weapon2, 0.0f);
		// p.mainhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// for(entity w = find(world, classname, "thrown_weapon"); w != world; w = find(world, classname, "thrown_weapon"))
		w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		for (;;)
		{
			frame.loop (2);
			if (!(w != G->world.ofs ())) break;
			// remove(w);
			QBUILTIN(qb::remove, w);
			// }
			w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		}
		// for(entity k = find(world, classname, "vr_wornpack"); k != world; k = find(world, classname, "vr_wornpack"))
		k = QBUILTINI(qb::find, G->world, fld::classname, QSTR(58772, "vr_wornpack"));
		for (;;)
		{
			frame.loop (2);
			if (!(k != G->world.ofs ())) break;
			// remove(k);
			QBUILTIN(qb::remove, k);
			// }
			k = QBUILTINI(qb::find, G->world, fld::classname, QSTR(58772, "vr_wornpack"));
		}
		// float wallcase = c == VR_AGIT_WALL || c == VR_AGIT_BANG;
		wallcase = (c == G->AID_PLASMA_) || (c == G->FL_CLIENT_);
		// float off = c == VR_AGIT_BANG ? 40 : (vlen(vr_agit_wall - vr_agit_home) > 900 ? 900 : vlen(vr_agit_wall - vr_agit_home) - 16);
		if (c == G->FL_CLIENT_)
		{
			ternary = 40.0f;
		}
		else
		{
			t0 = qbi::vlen(G->vr_agit_wall - G->vr_agit_home) > 900.0f;
			if (QI(t0))
			{
				ternary_77508 = 900.0f;
			}
			else
			{
				ternary_77508 = qbi::vlen(G->vr_agit_wall - G->vr_agit_home) - 16.0f;
			}
			ternary = ternary_77508;
		}
		off = ternary;
		// off = wallcase ? min(off, 240) : off;
		if (wallcase != 0.0f)
		{
			t0 = qbi::min_(off, 240.0f);
			ternary_77509 = t0;
		}
		else
		{
			ternary_77509 = off;
		}
		off = ternary_77509;
		// vector stand = vr_agit_wall - vr_agit_fw * off;
		stand = G->vr_agit_wall - (G->vr_agit_fw * off);
		// stand_z = vr_agit_home_z;
		stand.z = G->vr_agit_home.z;
		// if(c == VR_AGIT_BANG)
		if (c == G->FL_CLIENT_)
		{
			// stand = stand - VR_AGIT_Side() * VR_AGIT_ARM; // (your hand and the body on the line the wall was measured on)
			QSETV(OFS_RETURN, qc::VR_AGIT_Side());
			stand = stand - (QV(OFS_RETURN) * G->FL_MONSTER_);
		}
		// if(c == VR_AGIT_SWING)
		if (c == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// vector side = VR_AGIT_Side();
			side = qc::VR_AGIT_Side();
			// traceline(stand, stand + side * 2000, TRUE, p);
			QBUILTIN(qb::traceline, stand, stand + (side * 2000.0f), G->TRUE_, p);
			// float right = trace_fraction * 2000;
			right = G->trace_fraction * 2000.0f;
			// traceline(stand, stand - side * 2000, TRUE, p);
			QBUILTIN(qb::traceline, stand, stand - (side * 2000.0f), G->TRUE_, p);
			// stand = stand + side * (right - trace_fraction * 2000) * 0.5;
			stand = stand + ((side * (right - (G->trace_fraction * 2000.0f))) * 0.5f);
			// VR_AGT_Print(sprintf("%s: the side walls %.0f units off", VR_AGIT_Name(c), (right + trace_fraction * 2000) * 0.5));
			I(OFS_RETURN) = qc::VR_AGIT_Name(c);
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73524, "%s: the side walls %.0f units off"), F(OFS_RETURN), (right + (G->trace_fraction * 2000.0f)) * 0.5f)));
		}
		// setorigin(p, stand);
		QBUILTIN(qb::setorigin, p, stand);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_AGIT_HandTo(p.origin + '0 0 8', 0); // (out of any wall the last case left it in)
		qc::VR_AGIT_HandTo(E(p)->origin + glm::vec3(0.0f, 0.0f, 8.0f), 0.0f);
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, (c == VR_AGIT_BANG || c == VR_AGIT_SWING) ? 40 : 110);
		if ((c == G->FL_CLIENT_) || (c == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
		{
			ternary_77517 = 40.0f;
		}
		else
		{
			ternary_77517 = 110.0f;
		}
		I(OFS_RETURN) = qc::VR_AGT_Spawn(4.0f, ternary_77517);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = Ent (I(OFS_RETURN));
		// if(c == VR_AGIT_BANG || c == VR_AGIT_SWING)
		if ((c == G->FL_CLIENT_) || (c == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
		{
			// setorigin(g, p.origin + VR_AGIT_Side() * VR_AGIT_ARM);
			v0 = E(p)->origin;
			QSETV(OFS_RETURN, qc::VR_AGIT_Side());
			QBUILTIN(qb::setorigin, g_, v0 + (QV(OFS_RETURN) * G->FL_MONSTER_));
		}
		// if(c == VR_AGIT_WALL)
		if (c == G->AID_PLASMA_)
		{
			// setorigin(g, vr_agit_wall - vr_agit_fw * 72); // (it reaches the wall before it touches the floor)
			QBUILTIN(qb::setorigin, g_, G->vr_agit_wall - (G->vr_agit_fw * 72.0f));
		}
		// if(c == VR_AGIT_PRESS_WALL)
		if (c == G->IID_EMPATHY_SHIELDS_)
		{
			// setorigin(p, vr_agit_wall - vr_agit_fw * 48 - VR_AGIT_Side() * VR_AGIT_ARM);
			v0 = G->vr_agit_wall - (G->vr_agit_fw * 48.0f);
			QSETV(OFS_RETURN, qc::VR_AGIT_Side());
			QBUILTIN(qb::setorigin, p, v0 - (QV(OFS_RETURN) * G->FL_MONSTER_));
			// setorigin(g, vr_agit_wall - vr_agit_fw * 24);
			QBUILTIN(qb::setorigin, g_, G->vr_agit_wall - (G->vr_agit_fw * 24.0f));
		}
		// vr_agit_phase = 0;
		G->vr_agit_phase = 0.0f;
		// if(c < VR_AGIT_PRESS)
		if (c < G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// g.health = 400; // (an impact's damage never kills it: a death drops it anyway; a press: its own, it must lose none)
			Ent (g_).set (&qfields::health, 400.0f);
		}
		// VR_AGT_Print(sprintf("%s: you %.0f units off the wall, it %.0f", VR_AGIT_Name(c), vlen(p.origin - vr_agit_wall),
		I(OFS_RETURN) = qc::VR_AGIT_Name(c);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::vlen(E(p)->origin - G->vr_agit_wall);
		// vlen(g.origin - vr_agit_wall)));
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::vlen(E(g_)->origin - G->vr_agit_wall);
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73525, "%s: you %.0f units off the wall, it %.0f"), t0, t1, F(OFS_RETURN))));
		// vr_agit_t0 = time;
		G->vr_agit_t0 = G->time;
		// vr_agit_still = 0;
		G->vr_agit_still = 0.0f;
		// vr_agit_drop_at = 0;
		G->vr_agit_drop_at = 0.0f;
		// vr_agit_swing = 0;
		G->vr_agit_swing = 0.0f;
		// vr_agit_held = 0;
		G->vr_agit_held = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_agit_t0 + 0.3)
		t0 = !E(g_)->takedamage;
		if (!QI(t0))
		{
			t1 = G->time < (G->vr_agit_t0 + 0.300000012f);
		}
		if (t0 || t1)
		{
			// return; // (started)
			return;
		}
		// if(g.vr_wp_pack)
		if (E(g_)->vr_wp_pack)
		{
			// remove(g.vr_wp_pack); // (a worn pack torn off by the landing can hit its weapon: another rule)
			QBUILTIN(qb::remove, E(g_)->vr_wp_pack.bits ());
			// g.vr_wp_pack = world;
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// makevectors('0 1 0' * g.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
		// VR_Knockdown_Start(g);
		qc::VR_Knockdown_Start(g_);
		// g.vr_kd_until = time + 30; // (it lies till the case ends)
		Ent (g_).set (&qfields::vr_kd_until, G->time + 30.0f);
		// if(c == VR_AGIT_TOPPLE || c == VR_AGIT_PUSH || c == VR_AGIT_WALK || c == VR_AGIT_RUN || c == VR_AGIT_SWING || c == VR_AGIT_BANG || c >= VR_AGIT_PRESS)
		t0 = (c == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (c == G->cVR_OffHand);
		t0 = t0 || (c == G->TRUE_);
		t0 = t0 || (c == G->VR_ATT_DAGGER_);
		t0 = t0 || (c == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t0 = t0 || (c == G->FL_CLIENT_);
		if (t0 || (c >= G->QVR_HS_RIGHT_UPPER_HOLSTER_))
		{
			// ragdollshovetopple(g, v_forward * -1, 1, FALSE, 40);
			QBUILTIN(qb::ragdollshovetopple, g_, G->v_forward * -1.0f, 1.0f, G->cVR_OffHand, 40.0f);
			// else if(c == VR_AGIT_FALL)
		}
		else if (c == G->AID_LAVA_NAILS_)
		{
			// ragdollfling(g, '0 0 8' * u); // (up about 1.3 m, and down)
			QBUILTIN(qb::ragdollfling, g_, glm::vec3(0.0f, 0.0f, 8.0f) * u);
			// else if(c == VR_AGIT_FLOOR)
		}
		else if (c == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// ragdollfling(g, '0 0 6' * u);
			QBUILTIN(qb::ragdollfling, g_, glm::vec3(0.0f, 0.0f, 6.0f) * u);
			// else if(c == VR_AGIT_WALL)
		}
		else if (c == G->AID_PLASMA_)
		{
			// ragdollfling(g, (vr_agit_fw * 9 + '0 0 3') * u);
			QBUILTIN(qb::ragdollfling, g_, ((G->vr_agit_fw * 9.0f) + glm::vec3(0.0f, 0.0f, 3.0f)) * u);
		}
		// vr_agit_t0 = time;
		G->vr_agit_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float t = time - vr_agit_t0;
	t = G->time - G->vr_agit_t0;
	// if(vr_agit_drop_at == 0 && !g.vr_ag_prop)
	t0 = G->vr_agit_drop_at == 0.0f;
	if (QI(t0))
	{
		t1 = QCPP_ENOT(E(g_)->vr_ag_prop);
	}
	if (t0 && t1)
	{
		// vr_agit_drop_at = time;
		G->vr_agit_drop_at = G->time;
	}
	// float over = FALSE;
	over = 0.0f;
	// if(vr_agit_drop_at > 0)
	if (G->vr_agit_drop_at > 0.0f)
	{
		// over = TRUE;
		over = G->TRUE_;
		// else if(c == VR_AGIT_PUSH || c == VR_AGIT_WALK || c == VR_AGIT_RUN || c >= VR_AGIT_PRESS)
	}
	else
	{
		t0 = (c == G->cVR_OffHand) || (c == G->TRUE_);
		t0 = t0 || (c == G->VR_ATT_DAGGER_);
		if (t0 || (c >= G->QVR_HS_RIGHT_UPPER_HOLSTER_))
		{
			// if(vr_agt_step == 2)
			if (G->vr_agt_step == 2.0f)
			{
				// vr_agit_still = (vlen(g.vr_ag_fall_v) < 40 && t > 0.5) ? vr_agit_still + 1 : 0;
				t0 = qbi::vlen(E(g_)->vr_ag_fall_v) < 40.0f;
				if (t0 && (t > 0.5f))
				{
					ternary_77520 = G->vr_agit_still + 1.0f;
				}
				else
				{
					ternary_77520 = 0.0f;
				}
				G->vr_agit_still = ternary_77520;
				// if(vr_agit_still >= 15 || t > 2.5)
				if ((G->vr_agit_still >= 15.0f) || (t > 2.5f))
				{
					// vr_agit_still = 0;
					G->vr_agit_still = 0.0f;
					// vr_agit_t0 = time;
					G->vr_agit_t0 = G->time;
					// vr_agt_step = 3;
					G->vr_agt_step = 3.0f;
					// if(c == VR_AGIT_PUSH)
					if (c == G->cVR_OffHand)
					{
						// ragdollfling(g, vr_agit_fw * 3 * u);
						QBUILTIN(qb::ragdollfling, g_, (G->vr_agit_fw * 3.0f) * u);
						// return;
						return;
					}
					// VR_AGT_Print(sprintf("%s: lying, you %.0f units off", VR_AGIT_Name(c), vlen(g.origin - p.origin)));
					I(OFS_RETURN) = qc::VR_AGIT_Name(c);
					t0 = F(OFS_RETURN);
					F(OFS_RETURN) = qbi::vlen(E(g_)->origin - E(p)->origin);
					qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73526, "%s: lying, you %.0f units off"), t0, F(OFS_RETURN))));
				}
				// return;
				return;
			}
			// if(c >= VR_AGIT_PRESS)
			if (c >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
			{
				// if(vr_agit_phase == 0 && c == VR_AGIT_PRESS)
				if ((G->vr_agit_phase == 0.0f) && (c == G->QVR_HS_RIGHT_UPPER_HOLSTER_))
				{
					// VR_AGIT_HeadCheck(p, g);
					qc::VR_AGIT_HeadCheck(p, g_);
				}
				// over = VR_AGIT_Press(p, g, t, c);
				over = qc::VR_AGIT_Press(p, g_, t, c);
				// else if(c == VR_AGIT_PUSH)
			}
			else if (c == G->cVR_OffHand)
			{
				// over = t >= 1;
				over = t >= 1.0f;
				// else
				// vector to = g.origin - p.origin;
			}
			else
			{
				to = E(g_)->origin - E(p)->origin;
				// to_z = 0;
				to.z = 0.0f;
				// if(p.flags & FL_ONGROUND)
				if ((float)((int)E(p)->flags & (int)G->FL_ONGROUND_) != 0.0f)
				{
					// to = normalize(to) * (c == VR_AGIT_RUN ? 10 : 5) * u;
					QSETV(OFS_RETURN, qbi::normalize(to));
					v0 = QV(OFS_RETURN);
					if (c == G->VR_ATT_DAGGER_)
					{
						ternary_77524 = 10.0f;
					}
					else
					{
						ternary_77524 = 5.0f;
					}
					to = (v0 * ternary_77524) * u;
					// p.velocity_x = to_x;
					QSETF(p, fld::velocity, 733163, to.x);
					// p.velocity_y = to_y;
					QSETF(p, fld::velocity_y, 733165, to.y);
				}
				// over = t >= 1.2;
				over = t >= 1.20000005f;
				// else if(c == VR_AGIT_SWING || c == VR_AGIT_BANG)
			}
		}
		else if ((c == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (c == G->FL_CLIENT_))
		{
			// over = VR_AGIT_Swing(p, g, t, c == VR_AGIT_BANG);
			over = qc::VR_AGIT_Swing(p, g_, t, float(c == G->FL_CLIENT_));
			// else
			// if(c == VR_AGIT_FLOOR && t >= 0.2 && t - frametime < 0.2)
		}
		else
		{
			t1 = t >= 0.200000003f;
			if (((c == G->QVR_HS_RIGHT_HIP_HOLSTER_) && t1) && (t - G->frametime) < 0.200000003f)
			{
				// ragdollfling(g, (vr_agit_fw * 2 + '0 0 -8') * u); // (thrown down from above your head)
				QBUILTIN(qb::ragdollfling, g_, ((G->vr_agit_fw * 2.0f) + glm::vec3(0.0f, 0.0f, -8.0f)) * u);
			}
			// vr_agit_still = (vlen(g.vr_ag_fall_v) < 40 && t > 0.5) ? vr_agit_still + 1 : 0;
			t0 = qbi::vlen(E(g_)->vr_ag_fall_v) < 40.0f;
			if (t0 && (t > 0.5f))
			{
				ternary_77525 = G->vr_agit_still + 1.0f;
			}
			else
			{
				ternary_77525 = 0.0f;
			}
			G->vr_agit_still = ternary_77525;
			// over = vr_agit_still >= 15;
			over = G->vr_agit_still >= 15.0f;
			// if(!over && t < VR_AGIT_GIVEUP)
		}
	}
	if ((!over) && (t < G->AID_LAVA_NAILS_))
	{
		// return;
		return;
	}
	// if(g.health <= 0 && c >= VR_AGIT_PRESS && vr_agit_phase < 4)
	t0 = (E(g_)->health <= 0.0f) && (c >= G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	if (t0 && (G->vr_agit_phase < 4.0f))
	{
		// VR_AGT_Print("press: it died before the press");
		qc::VR_AGT_Print(QSTR(73527, "press: it died before the press"));
	}
	// float most = cvar_hget(cvarh_vr_agrunt_fall_keep_impact) * u;
	most = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_keep_impact) * u;
	// float wants = (c >= VR_AGIT_FALL && c < VR_AGIT_PRESS);
	wants = (c >= G->AID_LAVA_NAILS_) && (c < G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// float dropped = vr_agit_drop_at > 0;
	dropped = G->vr_agit_drop_at > 0.0f;
	// float hard = g.vr_ag_fall_hit >= most;
	hard = E(g_)->vr_ag_fall_hit >= most;
	// localcmd("-grabmain\n");
	QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
	// if(c == VR_AGIT_PRESS_WALL && !vr_agit_held)
	t1 = !G->vr_agit_held;
	if ((c == G->IID_EMPATHY_SHIELDS_) && t1)
	{
		// VR_AGT_Print(sprintf("impact %s: NOT RUN, no grip (health %g to %g)", VR_AGIT_Name(c), vr_agit_health, g.health));
		I(OFS_RETURN) = qc::VR_AGIT_Name(c);
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73528, "impact %s: NOT RUN, no grip (health %g to %g)"), F(OFS_RETURN), G->vr_agit_health, E(g_)->health)));
		// else if(c >= VR_AGIT_PRESS)
	}
	else if (c >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// VR_AGT_Check(sprintf("impact %s: %s; hardest impact %.1f m/s, health %g to %g, %g impacts dealt, held %g:", VR_AGIT_Name(c),
		I(OFS_RETURN) = qc::VR_AGIT_Name(c);
		// dropped ? "dropped" : "kept", g.vr_ag_fall_hit / u, vr_agit_health, g.health, vr_rimp_dealt - vr_agit_dealt, vr_agit_held),
		t1 = F(OFS_RETURN);
		if (dropped != 0.0f)
		{
			ternary_77530 = QSTR(57357, "dropped");
		}
		else
		{
			ternary_77530 = QSTR(72802, "kept");
		}
		QBUILTIN(qb::sprintf, QSTR(73529, "impact %s: %s; hardest impact %.1f m/s, health %g to %g, %g ..."), t1, ternary_77530, E(g_)->vr_ag_fall_hit / u, G->vr_agit_health, E(g_)->health, G->vr_rimp_dealt - G->vr_agit_dealt, G->vr_agit_held);
		// t < VR_AGIT_GIVEUP + 10 && !dropped && !hard && vr_agit_held && g.health == vr_agit_health && vr_rimp_dealt == vr_agit_dealt);
		t1 = F(OFS_RETURN);
		t0 = (t < 15.0f) && (!dropped);
		t6 = !hard;
		t0 = (t0 && t6) && G->vr_agit_held;
		if (QI(t0))
		{
			t6 = E(g_)->health == G->vr_agit_health;
		}
		t0 = t0 && t6;
		qc::VR_AGT_Check(QI(t1), float(t0 && (G->vr_rimp_dealt == G->vr_agit_dealt)));
		// else
		// VR_AGIT_Name(c), dropped ? sprintf("dropped at %.2f s", vr_agit_drop_at - vr_agit_t0) : "kept", g.vr_ag_fall_hit / u,
	}
	else
	{
		I(OFS_RETURN) = qc::VR_AGIT_Name(c);
		t1 = F(OFS_RETURN);
		if (dropped != 0.0f)
		{
			t0 = QBUILTINF(qb::sprintf, QSTR(73470, "dropped at %.2f s"), G->vr_agit_drop_at - G->vr_agit_t0);
			ternary_77531 = QI(t0);
		}
		else
		{
			ternary_77531 = QSTR(72802, "kept");
		}
		// most / u, g.vr_ag_fall_fling / u, g.vr_ag_fall_down / u, vr_agit_held), t >= VR_AGIT_GIVEUP ? " GAVE UP:" : ""),
		QBUILTIN(qb::sprintf, QSTR(73530, "impact %s: %s; hardest impact %.1f m/s (lets go at %g), flun..."), t1, ternary_77531, E(g_)->vr_ag_fall_hit / u, most / u, E(g_)->vr_ag_fall_fling / u, E(g_)->vr_ag_fall_down / u, G->vr_agit_held);
		t1 = F(OFS_RETURN);
		if (t >= G->AID_LAVA_NAILS_)
		{
			ternary_77532 = QSTR(73531, " GAVE UP:");
		}
		else
		{
			ternary_77532 = QSTR(53425, "");
		}
		QBUILTIN(qb::strcat, t1, ternary_77532);
		// t < VR_AGIT_GIVEUP && dropped == wants && hard == wants && ((c != VR_AGIT_SWING && c != VR_AGIT_BANG) || vr_agit_held));
		t1 = F(OFS_RETURN);
		t0 = (t < G->AID_LAVA_NAILS_) && (dropped == wants);
		t6 = hard == wants;
		t0 = t0 && t6;
		if (QI(t0))
		{
			t6 = ((c != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (c != G->FL_CLIENT_)) || G->vr_agit_held;
		}
		qc::VR_AGT_Check(QI(t1), float(t0 && t6));
		// vr_agit_case = vr_agit_case + 1;
	}
	G->vr_agit_case = G->vr_agit_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// float alone = cvar_hget(cvarh_scratch1) > 0;
	alone = qbi::cvar_hget(G->cvarh_scratch1) > 0.0f;
	// if((vr_agit_case >= VR_AGIT_CASES || alone) && vr_agit_round + 1 < cvar_hget(cvarh_scratch4))
	t0 = (G->vr_agit_case >= G->IID_HORN_OF_CONJURING_) || alone;
	if (QI(t0))
	{
		t1 = G->vr_agit_round + 1.0f;
		t1 = t1 < qbi::cvar_hget(G->cvarh_scratch4);
	}
	if (t0 && t1)
	{
		// vr_agit_round = vr_agit_round + 1;
		G->vr_agit_round = G->vr_agit_round + 1.0f;
		// vr_agit_case = alone ? c : 0;
		if (alone != 0.0f)
		{
			ternary_77534 = c;
		}
		else
		{
			ternary_77534 = 0.0f;
		}
		G->vr_agit_case = ternary_77534;
		// return;
		return;
	}
	// if(vr_agit_case >= VR_AGIT_CASES || alone)
	if ((G->vr_agit_case >= G->IID_HORN_OF_CONJURING_) || alone)
	{
		// vr_agit_case = 0;
		G->vr_agit_case = 0.0f;
		// vr_agit_round = 0;
		G->vr_agit_round = 0.0f;
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// cvar_set("vr_agrunt_disarm_yank", ftos(vr_agit_keep_yank));
		QBUILTIN(qb::ftos, G->vr_agit_keep_yank);
		QBUILTIN(qb::cvar_set, QSTR(51267, "vr_agrunt_disarm_yank"), F(OFS_RETURN));
		// cvar_set("vr_agrunt_fall_keep_impact", ftos(vr_agit_keep_impact));
		QBUILTIN(qb::ftos, G->vr_agit_keep_impact);
		QBUILTIN(qb::cvar_set, QSTR(51279, "vr_agrunt_fall_keep_impact"), F(OFS_RETURN));
		// cvar_set("vr_mock_hand_glide", "0");
		QBUILTIN(qb::cvar_set, QSTR(73532, "vr_mock_hand_glide"), QSTR(53525, "0"));
		// setorigin(p, vr_agit_home);
		QBUILTIN(qb::setorigin, p, G->vr_agit_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGIT_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGIT_Name (F(OFS_PARM0));
}
void VR_AGIT_Side ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGIT_Side ();
	QSETV(OFS_RETURN, r);
}
void VR_AGIT_HandTo ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGIT_HandTo (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGIT_Swing ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGIT_Swing (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_AGIT_Press ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGIT_Press (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_AGIT_HeadCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGIT_HeadCheck (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGIT_FindWall ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGIT_FindWall (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGIT_LedgeName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGIT_LedgeName (F(OFS_PARM0));
}
void VR_AGIT_Ledge ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGIT_Ledge ();
	QCPP_DONEG();
}
void VR_AGIT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGIT_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
