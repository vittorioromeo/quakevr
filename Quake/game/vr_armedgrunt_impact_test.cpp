// vr_armedgrunt_impact_test.cpp -- the game code of QuakeC's vr_armedgrunt_impact_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int velocity_y = 17;
} // namespace fld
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
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_impact_test.qc:45
Str VR_AGIT_Name (float c)
{
	QCPP_FN (VR_AGIT_Name);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506,
	    ternary_77507, ternary_77508, ternary_77509, ternary_77510, ternary_77511;
	// return c == VR_AGIT_PUSH ? "small push, lying" : c == VR_AGIT_WALK ? "you walking into it at 5 m/s, lying" :
	if (c == qk::VR_AGIT_PUSH)
	{
		ternary = QS ("small push, lying").id ();
		return Str (ternary);
	}
	// return c == VR_AGIT_PUSH ? "small push, lying" : c == VR_AGIT_WALK ? "you walking into it at 5 m/s, lying" :
	if (c == qk::VR_AGIT_WALK)
	{
		ternary_77501 = QS ("you walking into it at 5 m/s, lying").id ();
	}
	else
	{
		if (c == qk::VR_AGIT_RUN)
		{
			ternary_77502 = QS ("you walking into it at 10 m/s, lying").id ();
		}
		else
		{
			if (c == qk::VR_AGIT_TOPPLE)
			{
				ternary_77503 = QS ("gentle topple").id ();
			}
			else
			{
				if (c == qk::VR_AGIT_SWING)
				{
					ternary_77504 = QS ("held, the hand reversed in mid-air").id ();
				}
				else
				{
					if (c == qk::VR_AGIT_FALL)
					{
						ternary_77505 = QS ("fall from height").id ();
					}
					else
					{
						if (c == qk::VR_AGIT_FLOOR)
						{
							ternary_77506 = QS ("thrown into the floor").id ();
						}
						else
						{
							if (c == qk::VR_AGIT_WALL)
							{
								ternary_77507 = QS ("thrown into a wall").id ();
							}
							else
							{
								if (c == qk::VR_AGIT_BANG)
								{
									ternary_77508 = QS ("held, banged into a wall").id ();
								}
								else
								{
									if (c == qk::VR_AGIT_PRESS)
									{
										ternary_77509 = QS ("gentle press, its torso on the floor").id ();
										// c == VR_AGIT_PRESS + 1 ? "gentle press, part 1 on the floor" : c == VR_AGIT_PRESS + 2 ? "gentle press, part 8 on the floor" :
									}
									else
									{
										if (c == 10.0f)
										{
											ternary_77510 = QS ("gentle press, part 1 on the floor").id ();
										}
										else
										{
											if (c == 11.0f)
											{
												ternary_77511 = QS ("gentle press, part 8 on the floor").id ();
											}
											else
											{
												ternary_77511 = QS ("gentle press, its torso on a wall").id ();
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
	return Str (ternary);
}

// vr_armedgrunt_impact_test.qc:56
glm::vec3 VR_AGIT_Side ()
{
	QCPP_FN (VR_AGIT_Side);
	// vector() VR_AGIT_Side = { return '1 0 0' * vr_agit_fw_y - '0 1 0' * vr_agit_fw_x; };
	return (glm::vec3 (1.0f, 0.0f, 0.0f) * G->vr_agit_fw.y) - (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_agit_fw.x);
}

// vr_armedgrunt_impact_test.qc:60
void VR_AGIT_HandTo (glm::vec3 xAt, float xFor)
{
	QCPP_FN (VR_AGIT_HandTo);
	bi::localcmd (
	    bi::sprintf (QS ("vr_mock_hand_glide %g\nvr_mock_hand_to main %s\n"), xFor, qc::VR_AGTP_Xyz (xAt).bits ()));
}

// vr_armedgrunt_impact_test.qc:67
float VR_AGIT_Swing (Ent p, Ent g_, float t, float bang)
{
	QCPP_FN (VR_AGIT_Swing);
	float t0;
	glm::vec3 v0 = E (p)->origin;
	QSETV (OFS_RETURN, qc::VR_AGIT_Side ());
	glm::vec3 mid = (v0 + (QV (OFS_RETURN) * qk::VR_AGIT_ARM)) + glm::vec3 (0.0f, 0.0f, 24.0f);
	// (a good swing's way: your grip gets the body up to speed before your hand arrives)
	glm::vec3 back = mid - (G->vr_agit_fw * 32.0f);
	glm::vec3 far_ = mid + (G->vr_agit_fw * 72.0f);
	if ((G->vr_agit_swing >= 4.0f) && (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f))
	{
		// (the rule's: VR_AG_FallImpact)
		bi::traceline (E (p)->handpos, E (p)->handpos + (G->vr_agit_fw * 128.0f), 1.0f, g_);
		t0 = qdot (G->vr_agit_wall - E (p)->handpos, G->vr_agit_fw);
		float t1 = qdot (G->vr_agit_wall - E (g_)->origin, G->vr_agit_fw);
		float t2 = G->trace_fraction * 128.0f;
		float t3 = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_reach);
		float t90 = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_held);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("hand %.0f off the wall, its body %.0f; ahead %.1f units (solid %g) normal %v, reach %g share %g"),
		                 t0,
		                 t1,
		                 t2,
		                 G->trace_startsolid,
		                 G->trace_plane_normal,
		                 t3,
		                 t90)
		        .bits ())));
	}
	// (scratch3: the hand's m/s)
	float speed = qbi::cvar_hget (G->cvarh_scratch3) > 0.0f ? qbi::cvar_hget (G->cvarh_scratch3) : qk::VR_AGIT_HAND;
	// s a swing's way
	t0 = qbi::vlen (far_ - back);
	float each = t0 / (speed * qc::VRMetersToUnits ());
	if (G->vr_agit_swing == 0.0f)
	{
		// (scratch2 1: by its head)
		bi::localcmd (Str (qbi::cvar_hget (G->cvarh_scratch2) > 0.0f
		                       ? QS ("vr_mock_hand_glide 0\nvr_mock_hand_to main ragdoll head 0\n").id ()
		                       : QS ("vr_mock_hand_glide 0\nvr_mock_hand_to main ragdoll 0\n").id ()));
		G->vr_agit_swing = 1.0f;
	}
	else if ((G->vr_agit_swing == 1.0f) && (t >= 0.100000001f))
	{
		bi::localcmd (QS ("+grabmain\n"));
		G->vr_agit_swing = 2.0f;
	}
	else if ((G->vr_agit_swing == 2.0f) && (t >= 0.25f))
	{
		G->vr_agit_held = qc::VR_AG_HeldByHand (g_);
		int t91 = qc::VR_AGIT_Name (G->vr_agit_case).id ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("%s: taken %g, up %.0f units"), QF (t91), G->vr_agit_held, E (g_)->origin.z - E (p)->origin.z)
		        .bits ())));
		qc::VR_AGIT_HandTo (back, 0.5f);
		G->vr_agit_swing = 3.0f;
	}
	else
	{
		if ((G->vr_agit_swing == 3.0f) && (t >= 1.0f))
		{
			int t92 = qc::VR_AGIT_Name (G->vr_agit_case).id ();
			qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("%s: swung from %.0f units off the wall, up %.0f, at %g m/s"),
			                                        QF (t92),
			                                        qdot (G->vr_agit_wall - E (g_)->origin, G->vr_agit_fw),
			                                        E (g_)->origin.z - E (p)->origin.z,
			                                        speed)
			                               .bits ())));
			qc::VR_AGIT_HandTo (far_, each);
			G->vr_agit_swing = 4.0f;
		}
		else
		{
			if (G->vr_agit_swing == 4.0f && t >= (1.0f + each))
			{
				int t93 = qc::VR_AGIT_Name (G->vr_agit_case).id ();
				qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("%s: swung to %.0f units off the wall"),
				                                        QF (t93),
				                                        qdot (G->vr_agit_wall - E (g_)->origin, G->vr_agit_fw))
				                               .bits ())));
				if (!QI (bang))
				{
					// (reversed in mid-air, at once)
					qc::VR_AGIT_HandTo (back, each);
				}
				G->vr_agit_swing = 5.0f;
			}
			else
			{
				if (G->vr_agit_swing == 5.0f && t >= ((1.0f + (each * 2.0f)) + 0.300000012f))
				{
					bi::localcmd (QS ("-grabmain\n"));
					return 1.0f;
				}
			}
		}
	}
	return G->vr_agit_swing > 5.0f;
}

// vr_armedgrunt_impact_test.qc:128
float VR_AGIT_Press (Ent p, Ent g_, float t, float c)
{
	QCPP_FN (VR_AGIT_Press);
	// float part = c == VR_AGIT_PRESS + 1 ? 1 : c == VR_AGIT_PRESS + 2 ? 8 : 0;
	float part = c == 10.0f ? 1.0f : (c == 11.0f ? 8.0f : 0.0f);
	// (scratch2 n: part n - 1)
	part = qbi::cvar_hget (G->cvarh_scratch2) > 0.0f ? qbi::cvar_hget (G->cvarh_scratch2) - 1.0f : part;
	// (scratch2 -1, with scratch4: each round the next part)
	part = qbi::cvar_hget (G->cvarh_scratch2) < 0.0f ? G->vr_agit_round : part;
	float u = qc::VRMetersToUnits ();
	glm::vec3 way = c == qk::VR_AGIT_PRESS_WALL ? G->vr_agit_fw : glm::vec3 (0.0f, 0.0f, -1.0f);
	if (G->vr_agit_phase == 0.0f)
	{
		glm::vec3 to = c == qk::VR_AGIT_PRESS_WALL ? G->vr_agit_fw : E (g_)->origin - E (p)->origin;
		to.z = 0.0f;
		// (you step up to it)
		glm::vec3 at = E (g_)->origin - (qbi::normalize (to) * 28.0f);
		at.z = E (p)->origin.z;
		bi::setorigin (p, at);
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_AGIT_HandTo (E (p)->origin + glm::vec3 (0.0f, 0.0f, 8.0f), 0.0f);
		G->vr_agit_health = E (g_)->health;
		G->vr_agit_dealt = G->vr_rimp_dealt;
		G->vr_agit_phase = 1.0f;
		return 0.0f;
	}
	if ((G->vr_agit_phase == 1.0f) && (t >= 0.100000001f))
	{
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_glide 0.4\nvr_mock_hand_to main ragdoll %g\n"), part));
		G->vr_agit_phase = 2.0f;
		return 0.0f;
	}
	if ((G->vr_agit_phase == 2.0f) && (t >= 0.550000012f))
	{
		bi::localcmd (QS ("+grabmain\n"));
		G->vr_agit_phase = 3.0f;
		return 0.0f;
	}
	if ((G->vr_agit_phase == 3.0f) && (t >= 0.600000024f))
	{
		// (scratch3: the press's m/s)
		float press = qbi::cvar_hget (G->cvarh_scratch3) > 0.0f ? qbi::cvar_hget (G->cvarh_scratch3) : 2.0f;
		qc::VR_AGIT_HandTo (E (p)->handpos + (way * 16.0f), 16.0f / (press * u));
		G->vr_agit_phase = 4.0f;
		return 0.0f;
	}
	if ((G->vr_agit_phase == 4.0f) && (t >= 0.75f))
	{
		G->vr_agit_held = qc::VR_AG_HeldByHand (g_);
		int t90 = qc::VR_AGIT_Name (c).id ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("%s: part %g taken %g, health %g, your hand %.0f up from your feet"),
		                 QF (t90),
		                 part,
		                 G->vr_agit_held,
		                 E (g_)->health,
		                 E (p)->handpos.z - E (p)->absmin.z)
		        .bits ())));
		G->vr_agit_phase = 5.0f;
		return 0.0f;
	}
	if ((G->vr_agit_phase == 5.0f) && (t >= 1.5f))
	{
		bi::localcmd (QS ("-grabmain\n"));
		return 1.0f;
	}
	return 0.0f;
}

// vr_armedgrunt_impact_test.qc:181
void VR_AGIT_HeadCheck (Ent p, Ent g_)
{
	QCPP_FN (VR_AGIT_HeadCheck);
	int far_, near_;
	{
		const SelfScope selfScope (p);
		glm::vec3 over = E (g_)->origin + glm::vec3 (13.0f, 5.0f, 28.0f);
		QSETV (OFS_RETURN, qbi::normalize (E (g_)->origin - over));
		far_ = qc::VR_Headbutt_Target (game::self (), over, QV (OFS_RETURN)).ofs ();
		glm::vec3 in = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 12.0f);
		near_ = qc::VR_Headbutt_Target (game::self (), in, glm::vec3 (0.0f, 0.0f, -1.0f)).ofs ();
	}
	bi::sprintf (QS ("impact bending over it, lying: a head 31 units off its middle hits %s, one in its body hits %s:"),
	             E (far_)->classname.bits (),
	             E (near_)->classname.bits ());
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((far_ != g_.ofs ()) && (near_ == g_.ofs ())));
}

// vr_armedgrunt_impact_test.qc:196
void VR_AGIT_FindWall (Ent p)
{
	QCPP_FN (VR_AGIT_FindWall);
	float k = 0.0f;
	while (frame.turn () && (k < 8.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + (k * 45.0f)));
		glm::vec3 fw = G->v_forward;
		bi::traceline (E (p)->origin, E (p)->origin + (fw * 3000.0f), 1.0f, p);
		glm::vec3 at = G->trace_endpos;
		float d = G->trace_fraction * 3000.0f;
		G->vr_agit_fw = fw;
		G->vr_agit_wall = at;
		float flat = (d >= 100.0f) && (d < 2900.0f);
		float i = 0.0f;
		while (frame.turn () && (i < 9.0f) && flat)
		{
			glm::vec3 v0 = E (p)->origin;
			glm::vec3 v1 = qc::VR_AGIT_Side ();
			v0 = v0 + ((v1 * (qbi::floor (i / 3.0f) - 1.0f)) * 48.0f);
			glm::vec3 o = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (((i - (qbi::floor (i / 3.0f) * 3.0f)) * 32.0f) - 16.0f));
			bi::traceline (o, o + (fw * 3000.0f), 1.0f, p);
			flat = qbi::fabs ((G->trace_fraction * 3000.0f) - d) < 8.0f;
			i = i + 1.0f;
		}
		if (flat != 0.0f)
		{
			qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("the wall: %.0f units off, way %g of 8"), d, k).bits ())));
			return;
		}
		k = k + 1.0f;
	}
	qc::VR_AGT_Print (QS ("no flat wall found"));
}

// vr_armedgrunt_impact_test.qc:236
Str VR_AGIT_LedgeName (float c)
{
	QCPP_FN (VR_AGIT_LedgeName);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	if (c == 0.0f)
	{
		ternary = QS ("off the tower (280)").id ();
		return Str (ternary);
	}
	if (c == 1.0f)
	{
		ternary_77501 = QS ("off the long ledge (240)").id ();
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = QS ("off the block (96)").id ();
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = QS ("off the tower, staggering (280)").id ();
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77504 = QS ("off the tower, on its feet (280)").id ();
				}
				else
				{
					ternary_77504 = QS ("off the block, on its feet (96)").id ();
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_impact_test.qc:242
void VR_AGIT_Ledge ()
{
	QCPP_FN (VR_AGIT_Ledge);
	int ternary_77527, ternary_77528;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float u = qc::VRMetersToUnits ();
	float c = G->vr_agit_lc;
	glm::vec3 at = c == 1.0f ? glm::vec3 (112.0f, 400.0f, 72.0f)
	                         : ((c == 2.0f) || float (c == 5.0f) ? glm::vec3 (16.0f, -310.0f, 120.0f)
	                                                             : glm::vec3 (112.0f, -160.0f, 304.0f));
	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0.0f)
		{
			G->vr_agit_lkeep1 = qbi::cvar_hget (G->cvarh_vr_knockdown_ledge);
			G->vr_agit_lkeep2 = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
			if (qbi::cvar_hget (G->cvarh_scratch1) > 0.0f)
			{
				G->vr_agit_lc = qbi::cvar_hget (G->cvarh_scratch1) - 1.0f;
				c = G->vr_agit_lc;
				at = c == 1.0f ? glm::vec3 (112.0f, 400.0f, 72.0f)
				               : ((c == 2.0f) || (c == 5.0f) ? glm::vec3 (16.0f, -310.0f, 120.0f)
				                                             : glm::vec3 (112.0f, -160.0f, 304.0f));
			}
		}
		bi::cvar_set (QS ("vr_knockdown_ledge"), Str (c == 3.0f ? QS ("0").id () : bi::ftos (G->vr_agit_lkeep1).id ()));
		bi::cvar_set (QS ("vr_knockdown_chance"), Str (c >= 4.0f ? QS ("0").id () : QS ("100").id ()));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		qc::VR_AGPT_Clear ();
		bi::setorigin (Ent (p), at + glm::vec3 (40.0f, 0.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		int t90 = qc::VR_AGT_Spawn (WID_SHOTGUN, 40.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		bi::setorigin (Ent (g_), at);
		QSETF (g_, fld::angles_y, 732539, 180.0f);
		G->vr_agit_t0 = G->time;
		G->vr_agit_drop_at = 0.0f;
		G->vr_agit_still = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || (G->time < (G->vr_agit_t0 + 0.400000006f)))
		{
			// (started)
			return;
		}
		if (E (g_)->vr_wp_pack)
		{
			// (as VR_AGIT_Frame)
			bi::remove (E (g_)->vr_wp_pack);
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// (the fall's damage never kills it: a death drops it anyway)
		Ent (g_).set (&qfields::health, 2000.0f);
		bi::traceline (E (g_)->origin - glm::vec3 (40.0f, 0.0f, 0.0f),
		               E (g_)->origin - glm::vec3 (40.0f, 0.0f, 2000.0f),
		               1.0f,
		               Ent (g_));
		int t91 = qc::VR_AGIT_LedgeName (c).id ();
		qc::VR_AGT_Print (Str (
		    QI (bi::sprintf (QS ("%s: at %v, on the floor %g, the ground past its edge %.0f units below it"),
		                     QF (t91),
		                     E (g_)->origin,
		                     float ((float)((int)E (g_)->flags & (int)qk::FL_ONGROUND) != 0.0f),
		                     E (g_)->absmin.z - G->trace_endpos.z)
		            .bits ())));
		glm::vec3 oldpos = E (g_)->origin;
		{
			const SelfScope selfScope {Ent (p)};
			G->vr_bash_exhaust_dmg = 0.0f;
			G->vr_bash_exhaust_push = 0.0f;
			qc::VR_Bash_Hit (Ent (g_), E (g_)->origin, glm::vec3 (-1.0f, 0.0f, 0.0f), qk::QVR_HITKIND_SHOVE, -1.0f, 1.0f, 1.0f);
		}
		int t92 = qc::VR_AGIT_LedgeName (c).id ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("%s: shoved: down %g, stagger %g, velocity %v"),
		                                        QF (t92),
		                                        E (g_)->vr_knockdown,
		                                        E (g_)->vr_kd_stagger,
		                                        E (g_)->velocity)
		                               .bits ())));
		G->vr_agit_lz = oldpos.z;
		G->vr_agit_lowest = oldpos.z;
		G->vr_agit_llast = E (g_)->origin;
		G->vr_agit_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		float t = G->time - G->vr_agit_t0;
		G->vr_agit_lowest = qbi::min_ (G->vr_agit_lowest, E (g_)->origin.z);
		if (QCPP_ENOT (E (g_)->vr_ag_prop) && (G->vr_agit_drop_at == 0.0f))
		{
			G->vr_agit_drop_at = G->time;
		}
		G->vr_agit_still = qbi::vlen (E (g_)->origin - G->vr_agit_llast) < 1.0f ? G->vr_agit_still + 1.0f : 0.0f;
		G->vr_agit_llast = E (g_)->origin;
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f)
		{
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("t %.2f z %.0f health %g down %g stagger %g"),
			                 t,
			                 E (g_)->origin.z,
			                 E (g_)->health,
			                 E (g_)->vr_knockdown,
			                 E (g_)->vr_kd_stagger)
			        .bits ())));
		}
		float fell = G->vr_agit_lz - G->vr_agit_lowest;
		if ((G->vr_agit_drop_at == 0.0f) && (t < 7.0f) && (G->vr_agit_still < 40.0f))
		{
			return;
		}
		I (OFS_RETURN) = qc::VR_AGIT_LedgeName (c).id ();
		float t1 = F (OFS_RETURN);
		if (G->vr_agit_drop_at > 0.0f)
		{
			float t0 = bi::sprintf (QS ("dropped at %.2f s"), G->vr_agit_drop_at - G->vr_agit_t0).bits ();
			ternary_77527 = QI (t0);
		}
		else
		{
			ternary_77527 = QS ("kept").id ();
		}
		bi::sprintf (QS ("ledge %s: %s; fell %.0f units, health 2000 to %g; hardest impact %.1f m/s, fell at %.1f m/s, down %g:"),
		             t1,
		             ternary_77527,
		             fell,
		             E (g_)->health,
		             E (g_)->vr_ag_fall_hit / u,
		             E (g_)->vr_ag_fall_down / u,
		             E (g_)->vr_knockdown);
		// c == 2 ? (vr_agit_drop_at > 0) == (g.vr_ag_fall_hit >= cvar_hget(cvarh_vr_agrunt_fall_keep_impact) * u) : ((c == 5 ? vr_agit_drop_at == 0 : vr_agit_drop_at > 0)
		t1 = F (OFS_RETURN);
		if (c == 2.0f)
		{
			ternary_77528 = QI (float (G->vr_agit_drop_at > 0.0f) ==
			                    (E (g_)->vr_ag_fall_hit >= (qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact) * u)));
		}
		else
		{
			int ternary_77529 = c == 5.0f ? QI (G->vr_agit_drop_at == 0.0f) : QI (G->vr_agit_drop_at > 0.0f);
			ternary_77528 = QI (QF (ternary_77529) && (fell >= 64.0f));
		}
		qc::VR_AGT_Check (Str (QI (t1)), QF (ternary_77528));
		G->vr_agit_lc = G->vr_agit_lc + 1.0f;
		G->vr_agt_step = 0.0f;
		if ((G->vr_agit_lc >= qk::VR_AGIT_LEDGES) || (qbi::cvar_hget (G->cvarh_scratch1) > 0.0f))
		{
			G->vr_agit_lc = 0.0f;
			qc::VR_AGPT_Clear ();
			bi::cvar_set (QS ("vr_knockdown_ledge"), Str (QI (bi::ftos (G->vr_agit_lkeep1).bits ())));
			bi::cvar_set (QS ("vr_knockdown_chance"), Str (QI (bi::ftos (G->vr_agit_lkeep2).bits ())));
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
		}
	}
}

// vr_armedgrunt_impact_test.qc:344
void VR_AGIT_Frame ()
{
	QCPP_FN (VR_AGIT_Frame);
	float t1;
	float t0, t6;
	int ternary_77531;
	glm::vec3 v0;
	if (QCPP_SEQ (G->mapname, QS ("vrclimb")))
	{
		qc::VR_AGIT_Ledge ();
		return;
	}
	if (QI (QCPP_SNE (G->mapname, QS ("vrfiringrange"))))
	{
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("impact: NOT RUN on %s: map vrfiringrange (its ledges: map vrclimb)"), G->mapname).bits ())));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
		return;
	}
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float u = qc::VRMetersToUnits ();
	float c = G->vr_agit_case;
	if (G->vr_agt_step == 0.0f)
	{
		if ((c == 0.0f) && (G->vr_agit_round == 0.0f))
		{
			G->vr_agit_home = E (p)->origin;
			qc::VR_AGIT_FindWall (Ent (p));
			G->vr_agit_keep_yank = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
			// (a hand on its body here, never on its weapon)
			bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
			G->vr_agit_keep_impact = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			bi::cvar_set (QS ("vr_agrunt_fall_keep_impact"), Str (QI (bi::ftos (qk::VR_AGIT_IMPACT).bits ())));
			if (qbi::cvar_hget (G->cvarh_scratch1) > 0.0f)
			{
				G->vr_agit_case = qbi::cvar_hget (G->cvarh_scratch1) - 1.0f;
				c = G->vr_agit_case;
			}
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		Ent (p).set (&qfields::weapon2, WID_FIST);
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		bi::localcmd (QS ("-grabmain\n"));
		qc::VR_AGPT_Clear ();
		int w = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		while (frame.turn () && (w != G->world.ofs ()))
		{
			bi::remove (Ent (w));
			w = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		}
		int k = bi::find (G->world, fld::classname, QS ("vr_wornpack")).ofs ();
		while (frame.turn () && (k != G->world.ofs ()))
		{
			bi::remove (Ent (k));
			k = bi::find (G->world, fld::classname, QS ("vr_wornpack")).ofs ();
		}
		float wallcase = (c == qk::VR_AGIT_WALL) || (c == qk::VR_AGIT_BANG);
		float off = c == qk::VR_AGIT_BANG
		                ? 40.0f
		                : (qbi::vlen (G->vr_agit_wall - G->vr_agit_home) > 900.0f
		                       ? 900.0f
		                       : qbi::vlen (G->vr_agit_wall - G->vr_agit_home) - 16.0f);
		off = wallcase != 0.0f ? qbi::min_ (off, 240.0f) : off;
		glm::vec3 stand = G->vr_agit_wall - (G->vr_agit_fw * off);
		stand.z = G->vr_agit_home.z;
		if (c == qk::VR_AGIT_BANG)
		{
			// (your hand and the body on the line the wall was measured on)
			QSETV (OFS_RETURN, qc::VR_AGIT_Side ());
			stand = stand - (QV (OFS_RETURN) * qk::VR_AGIT_ARM);
		}
		if (c == qk::VR_AGIT_SWING)
		{
			glm::vec3 side = qc::VR_AGIT_Side ();
			bi::traceline (stand, stand + (side * 2000.0f), 1.0f, Ent (p));
			float right = G->trace_fraction * 2000.0f;
			bi::traceline (stand, stand - (side * 2000.0f), 1.0f, Ent (p));
			stand = stand + ((side * (right - (G->trace_fraction * 2000.0f))) * 0.5f);
			int t90 = qc::VR_AGIT_Name (c).id ();
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("%s: the side walls %.0f units off"), QF (t90), (right + (G->trace_fraction * 2000.0f)) * 0.5f)
			        .bits ())));
		}
		bi::setorigin (Ent (p), stand);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// (out of any wall the last case left it in)
		qc::VR_AGIT_HandTo (E (p)->origin + glm::vec3 (0.0f, 0.0f, 8.0f), 0.0f);
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, (c == VR_AGIT_BANG || c == VR_AGIT_SWING) ? 40 : 110);
		int t91 = qc::VR_AGT_Spawn (4.0f, (c == qk::VR_AGIT_BANG) || (c == WID_SHOTGUN) ? 40.0f : 110.0f).ofs ();
		g_ = t91;
		G->vr_agt_grunt = Ent (t91);
		if ((c == qk::VR_AGIT_BANG) || (c == qk::VR_AGIT_SWING))
		{
			v0 = E (p)->origin;
			QSETV (OFS_RETURN, qc::VR_AGIT_Side ());
			bi::setorigin (Ent (g_), v0 + (QV (OFS_RETURN) * qk::VR_AGIT_ARM));
		}
		if (c == qk::VR_AGIT_WALL)
		{
			// (it reaches the wall before it touches the floor)
			bi::setorigin (Ent (g_), G->vr_agit_wall - (G->vr_agit_fw * 72.0f));
		}
		if (c == qk::VR_AGIT_PRESS_WALL)
		{
			v0 = G->vr_agit_wall - (G->vr_agit_fw * 48.0f);
			QSETV (OFS_RETURN, qc::VR_AGIT_Side ());
			bi::setorigin (Ent (p), v0 - (QV (OFS_RETURN) * qk::VR_AGIT_ARM));
			bi::setorigin (Ent (g_), G->vr_agit_wall - (G->vr_agit_fw * 24.0f));
		}
		G->vr_agit_phase = 0.0f;
		if (c < qk::VR_AGIT_PRESS)
		{
			// (an impact's damage never kills it: a death drops it anyway; a press: its own, it must lose none)
			Ent (g_).set (&qfields::health, 400.0f);
		}
		t0 = qc::VR_AGIT_Name (c).bits ();
		t1 = qbi::vlen (E (p)->origin - G->vr_agit_wall);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("%s: you %.0f units off the wall, it %.0f"), t0, t1, qbi::vlen (E (g_)->origin - G->vr_agit_wall))
		        .bits ())));
		G->vr_agit_t0 = G->time;
		G->vr_agit_still = 0.0f;
		G->vr_agit_drop_at = 0.0f;
		G->vr_agit_swing = 0.0f;
		G->vr_agit_held = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || (G->time < (G->vr_agit_t0 + 0.300000012f)))
		{
			// (started)
			return;
		}
		if (E (g_)->vr_wp_pack)
		{
			// (a worn pack torn off by the landing can hit its weapon: another rule)
			bi::remove (E (g_)->vr_wp_pack);
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		qc::VR_Knockdown_Start (Ent (g_));
		// (it lies till the case ends)
		Ent (g_).set (&qfields::vr_kd_until, G->time + 30.0f);
		if ((c == qk::VR_AGIT_TOPPLE) || (c == qk::VR_AGIT_PUSH) || (c == qk::VR_AGIT_WALK) || (c == qk::VR_AGIT_RUN) ||
		    (c == qk::VR_AGIT_SWING) || (c == qk::VR_AGIT_BANG) || (c >= qk::VR_AGIT_PRESS))
		{
			bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, 0.0f, 40.0f);
		}
		else if (c == qk::VR_AGIT_FALL)
		{
			// (up about 1.3 m, and down)
			bi::ragdollfling (Ent (g_), glm::vec3 (0.0f, 0.0f, 8.0f) * u);
		}
		else if (c == qk::VR_AGIT_FLOOR)
		{
			bi::ragdollfling (Ent (g_), glm::vec3 (0.0f, 0.0f, 6.0f) * u);
		}
		else if (c == qk::VR_AGIT_WALL)
		{
			bi::ragdollfling (Ent (g_), ((G->vr_agit_fw * 9.0f) + glm::vec3 (0.0f, 0.0f, 3.0f)) * u);
		}
		G->vr_agit_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	float t = G->time - G->vr_agit_t0;
	if ((G->vr_agit_drop_at == 0.0f) && QCPP_ENOT (E (g_)->vr_ag_prop))
	{
		G->vr_agit_drop_at = G->time;
	}
	float over = 0.0f;
	if (G->vr_agit_drop_at > 0.0f)
	{
		over = 1.0f;
	}
	else
	{
		if ((c == qk::VR_AGIT_PUSH) || (c == qk::VR_AGIT_WALK) || (c == qk::VR_AGIT_RUN) || (c >= qk::VR_AGIT_PRESS))
		{
			if (G->vr_agt_step == 2.0f)
			{
				G->vr_agit_still = (qbi::vlen (E (g_)->vr_ag_fall_v) < 40.0f) && (t > 0.5f) ? G->vr_agit_still + 1.0f : 0.0f;
				if ((G->vr_agit_still >= 15.0f) || (t > 2.5f))
				{
					G->vr_agit_still = 0.0f;
					G->vr_agit_t0 = G->time;
					G->vr_agt_step = 3.0f;
					if (c == qk::VR_AGIT_PUSH)
					{
						bi::ragdollfling (Ent (g_), (G->vr_agit_fw * 3.0f) * u);
						return;
					}
					t0 = qc::VR_AGIT_Name (c).bits ();
					qc::VR_AGT_Print (Str (QI (
					    bi::sprintf (QS ("%s: lying, you %.0f units off"), t0, qbi::vlen (E (g_)->origin - E (p)->origin))
					        .bits ())));
				}
				return;
			}
			if (c >= qk::VR_AGIT_PRESS)
			{
				if ((G->vr_agit_phase == 0.0f) && (c == qk::VR_AGIT_PRESS))
				{
					qc::VR_AGIT_HeadCheck (Ent (p), Ent (g_));
				}
				over = qc::VR_AGIT_Press (Ent (p), Ent (g_), t, c);
			}
			else if (c == qk::VR_AGIT_PUSH)
			{
				over = t >= 1.0f;
			}
			else
			{
				glm::vec3 to = E (g_)->origin - E (p)->origin;
				to.z = 0.0f;
				if ((float)((int)E (p)->flags & (int)qk::FL_ONGROUND) != 0.0f)
				{
					to = (qbi::normalize (to) * (c == qk::VR_AGIT_RUN ? 10.0f : 5.0f)) * u;
					QSETF (p, fld::velocity, 733163, to.x);
					QSETF (p, fld::velocity_y, 733165, to.y);
				}
				over = t >= 1.20000005f;
			}
		}
		else if ((c == qk::VR_AGIT_SWING) || (c == qk::VR_AGIT_BANG))
		{
			over = qc::VR_AGIT_Swing (Ent (p), Ent (g_), t, float (c == qk::VR_AGIT_BANG));
		}
		else
		{
			if (((c == qk::VR_AGIT_FLOOR) && (t >= 0.200000003f)) && (t - G->frametime) < 0.200000003f)
			{
				// (thrown down from above your head)
				bi::ragdollfling (Ent (g_), ((G->vr_agit_fw * 2.0f) + glm::vec3 (0.0f, 0.0f, -8.0f)) * u);
			}
			G->vr_agit_still = (qbi::vlen (E (g_)->vr_ag_fall_v) < 40.0f) && (t > 0.5f) ? G->vr_agit_still + 1.0f : 0.0f;
			over = G->vr_agit_still >= 15.0f;
		}
	}
	if ((!over) && (t < qk::VR_AGIT_GIVEUP))
	{
		return;
	}
	if ((E (g_)->health <= 0.0f) && (c >= qk::VR_AGIT_PRESS) && (G->vr_agit_phase < 4.0f))
	{
		qc::VR_AGT_Print (QS ("press: it died before the press"));
	}
	float most = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact) * u;
	float wants = (c >= qk::VR_AGIT_FALL) && (c < qk::VR_AGIT_PRESS);
	float dropped = G->vr_agit_drop_at > 0.0f;
	float hard = E (g_)->vr_ag_fall_hit >= most;
	bi::localcmd (QS ("-grabmain\n"));
	t1 = !G->vr_agit_held;
	if ((c == qk::VR_AGIT_PRESS_WALL) && t1)
	{
		int t94 = qc::VR_AGIT_Name (c).id ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("impact %s: NOT RUN, no grip (health %g to %g)"), QF (t94), G->vr_agit_health, E (g_)->health)
		        .bits ())));
	}
	else if (c >= qk::VR_AGIT_PRESS)
	{
		I (OFS_RETURN) = qc::VR_AGIT_Name (c).id ();
		bi::sprintf (QS ("impact %s: %s; hardest impact %.1f m/s, health %g to %g, %g impacts dealt, held %g:"),
		             F (OFS_RETURN),
		             dropped != 0.0f ? QS ("dropped").id () : QS ("kept").id (),
		             E (g_)->vr_ag_fall_hit / u,
		             G->vr_agit_health,
		             E (g_)->health,
		             G->vr_rimp_dealt - G->vr_agit_dealt,
		             G->vr_agit_held);
		// t < VR_AGIT_GIVEUP + 10 && !dropped && !hard && vr_agit_held && g.health == vr_agit_health && vr_rimp_dealt == vr_agit_dealt);
		t1 = F (OFS_RETURN);
		t0 = ((t < 15.0f) && (!dropped) && !hard) && G->vr_agit_held && (E (g_)->health == G->vr_agit_health);
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && (G->vr_rimp_dealt == G->vr_agit_dealt)));
	}
	else
	{
		I (OFS_RETURN) = qc::VR_AGIT_Name (c).id ();
		t1 = F (OFS_RETURN);
		if (dropped != 0.0f)
		{
			t0 = bi::sprintf (QS ("dropped at %.2f s"), G->vr_agit_drop_at - G->vr_agit_t0).bits ();
			ternary_77531 = QI (t0);
		}
		else
		{
			ternary_77531 = QS ("kept").id ();
		}
		// most / u, g.vr_ag_fall_fling / u, g.vr_ag_fall_down / u, vr_agit_held), t >= VR_AGIT_GIVEUP ? " GAVE UP:" : ""),
		bi::sprintf (QS ("impact %s: %s; hardest impact %.1f m/s (lets go at %g), flung %.1f, fell %.1f m/s, held %g:"),
		             t1,
		             ternary_77531,
		             E (g_)->vr_ag_fall_hit / u,
		             most / u,
		             E (g_)->vr_ag_fall_fling / u,
		             E (g_)->vr_ag_fall_down / u,
		             G->vr_agit_held);
		t1 = F (OFS_RETURN);
		t1 = bi::strcat (Str (QI (t1)), Str (t >= qk::VR_AGIT_GIVEUP ? QS (" GAVE UP:").id () : QS ("").id ())).bits ();
		t0 = (t < qk::VR_AGIT_GIVEUP) && (dropped == wants) && float (hard == wants);
		if (QI (t0))
		{
			t6 = ((c != qk::VR_AGIT_SWING) && (c != qk::VR_AGIT_BANG)) || G->vr_agit_held;
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t6));
	}
	G->vr_agit_case = G->vr_agit_case + 1.0f;
	G->vr_agt_step = 0.0f;
	float alone = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
	t0 = (G->vr_agit_case >= qk::VR_AGIT_CASES) || alone;
	if (QI (t0))
	{
		t1 = G->vr_agit_round + 1.0f;
		t1 = t1 < qbi::cvar_hget (G->cvarh_scratch4);
	}
	if (t0 && t1)
	{
		G->vr_agit_round = G->vr_agit_round + 1.0f;
		G->vr_agit_case = alone != 0.0f ? c : 0.0f;
		return;
	}
	if ((G->vr_agit_case >= qk::VR_AGIT_CASES) || alone)
	{
		G->vr_agit_case = 0.0f;
		G->vr_agit_round = 0.0f;
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), Str (QI (bi::ftos (G->vr_agit_keep_yank).bits ())));
		bi::cvar_set (QS ("vr_agrunt_fall_keep_impact"), Str (QI (bi::ftos (G->vr_agit_keep_impact).bits ())));
		bi::cvar_set (QS ("vr_mock_hand_glide"), QS ("0"));
		bi::setorigin (Ent (p), G->vr_agit_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
