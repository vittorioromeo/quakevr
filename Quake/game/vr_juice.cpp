// vr_juice.cpp -- the game code of QuakeC's vr_juice.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_juice.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
constexpr int bat_a = 6972;
constexpr int bat_b = 6996;
constexpr int bat_va = 7030;
constexpr int bat_vb = 7054;
} // namespace g
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Deflect_IsProjectile = 1286;
constexpr int VR_Deflect_Need = 1287;
constexpr int VR_Deflect_SwingWhy = 1288;
constexpr int VR_Deflect_WhyName = 1289;
constexpr int VR_Deflect_Gravity = 1290;
constexpr int VR_Deflect_Assist = 1291;
constexpr int VR_Deflect_Send = 1292;
constexpr int VR_Deflect_Pay = 1293;
constexpr int VR_Deflect_Bat = 1294;
constexpr int VR_Deflect = 1295;
constexpr int VR_Heartbeat = 1296;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm batted_back_by_a_s {54601}; // "batted back by a %s"
constexpr game::StrImm deflect {54604}; // "deflect"
constexpr game::StrImm deflect_accepted_s_of_s_0f {54620}; // "deflect: accepted %s of %s, %.0f units from the swing's l..."
constexpr game::StrImm deflect_aim_assist_towards_s_1f {54600}; // "deflect: aim assist towards %s, %.1f deg off, %.1f after\n"
constexpr game::StrImm deflect_its_face_v_off_it {54612}; // "deflect: its face %v; off it at %.0f u/s, sent at %.0f\n"
constexpr game::StrImm deflect_rejected_s_of_s_passing {54618}; // "deflect: rejected %s of %s, passing hand %g's weapon: %s%s\n"
constexpr game::StrImm deflect_s_by_a_s_in {54602}; // "deflect: %s by a %s, in %v (%.0f u/s), out %v (%.0f u/s)\n"
constexpr game::StrImm deflect_the_weapon_at_v_along {54611}; // "deflect: the weapon at %v along %v, moving %v (%.0f u/s)\n"
constexpr game::StrImm drawn_back {54598}; // "drawn back"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm from_too_near_2f_m_of {54595}; // "from too near, %.2f m of %.2f"
constexpr game::StrImm its_far_end_too_slow_1f {54593}; // "its far end too slow, %.1f m/s of %.1f"
constexpr game::StrImm its_last_batting_swing_2f_s {54619}; // "; its last batting swing %.2f s ago (the window %.2f s)"
constexpr game::StrImm no_swing {54599}; // "no swing"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm swing {54501}; // "swing"
constexpr game::StrImm taken_down_to_reload {54597}; // "taken down to reload"
constexpr game::StrImm the_hand_itself_too_slow_a {54594}; // "the hand itself too slow (a turn of the wrist), %.1f m/s ..."
constexpr game::StrImm waved_back_and_forth {54596}; // "waved back and forth"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_juice.qc:18
float VR_Deflect_IsProjectile (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_IsProjectile);
	float t0 = E (e)->vr_gib;
	float t1 = (t0 != 0.0f) || !((float)((int)E (E (e)->owner)->flags & (int)qk::FL_MONSTER) || E (e)->vr_foeshot);
	if (t0 || t1 || (E (e)->solid == qk::SOLID_NOT) || !(E (e)->touch) || (E (e)->takedamage && !E (e)->vr_shootnade))
	{
		return 0.0f;
	}
	return (E (e)->movetype == qk::MOVETYPE_FLYMISSILE) || (E (e)->movetype == qk::MOVETYPE_BOUNCE) ||
	       (E (e)->movetype == qk::MOVETYPE_FLY) || (E (e)->movetype == qk::MOVETYPE_BOUNCEMISSILE);
}

// vr_juice.qc:74
float VR_Deflect_Need (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Need);
	float share = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_speed));
	if (E (b)->mh_thing == qk::VR_MTHING_FIST)
	{
		share = qbi::max_ (share, qk::VR_BAT_FIST);
	}
	return qc::VR_Melee_MinSpeed () * share;
}

// vr_juice.qc:85
float VR_Deflect_SwingWhy (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_SwingWhy);
	float v = qbi::vlen (E (b)->mh_vfar);
	float need = qc::VR_Deflect_Need (b);
	float why = 0.0f;
	if (v < need)
	{
		why = qk::VR_BAT_WHY_SPEED;
	}
	else
	{
		if (qbi::cvar_hget (G->cvarh_vr_deflect_swing) != 0.0f)
		{
			v = bi::meleewristspeed (b);
			need = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_wrist));
			if (v < need)
			{
				why = qk::VR_BAT_WHY_WRIST;
			}
			else
			{
				v = bi::meleerun (b, 1.0f);
				need = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_run));
				if (v < need)
				{
					why = qk::VR_BAT_WHY_RUN;
				}
				else
				{
					if (qc::VR_Melee_Wiggled (b) != 0.0f)
					{
						why = qk::VR_BAT_WHY_WIGGLE;
					}
					else
					{
						if (qc::VR_Melee_Reloading (game::self (), b) != 0.0f)
						{
							why = qk::VR_BAT_WHY_RELOAD;
						}
						else
						{
							if (qc::VR_Melee_PulledBack (b) != 0.0f)
							{
								why = qk::VR_BAT_WHY_BACK;
							}
						}
					}
				}
			}
		}
	}
	b.set (&qfields::bat_why, why);
	b.set (&qfields::bat_why_v, v);
	b.set (&qfields::bat_why_need, need);
	return why;
}

// vr_juice.qc:131
game::Str VR_Deflect_WhyName (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_WhyName);
	float w = E (b)->bat_why;
	if (w == qk::VR_BAT_WHY_SPEED)
	{
		return bi::sprintf (qstr::its_far_end_too_slow_1f, E (b)->bat_why_v, E (b)->bat_why_need);
	}
	if (w == qk::VR_BAT_WHY_WRIST)
	{
		return bi::sprintf (qstr::the_hand_itself_too_slow_a, E (b)->bat_why_v, E (b)->bat_why_need);
	}
	if (w == qk::VR_BAT_WHY_RUN)
	{
		return bi::sprintf (qstr::from_too_near_2f_m_of, E (b)->bat_why_v, E (b)->bat_why_need);
	}
	if (w == qk::VR_BAT_WHY_WIGGLE)
	{
		return qstr::waved_back_and_forth;
	}
	if (w == qk::VR_BAT_WHY_RELOAD)
	{
		return qstr::taken_down_to_reload;
	}
	if (w == qk::VR_BAT_WHY_BACK)
	{
		return qstr::drawn_back;
	}
	return qstr::no_swing;
}

// vr_juice.qc:144
float VR_Deflect_Gravity (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Gravity);
	if (E (e)->movetype != qk::MOVETYPE_BOUNCE && E (e)->movetype != qk::MOVETYPE_TOSS)
	{
		return 0.0f;
	}
	float g_ = qbi::cvar_hget (G->cvarh_sv_gravity);
	if (E (e)->gravity != 0.0f)
	{
		g_ = g_ * E (e)->gravity;
	}
	return g_;
}

// vr_juice.qc:161
glm::vec3 VR_Deflect_Assist (Ent e, glm::vec3 xDir, float xSpeed, Ent xThrower)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Assist);
	float t2 = F (79345); // (read before written on a path: the VM's slot)
	float t0;
	float share = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_aim_assist)));
	if (share <= 0.0f)
	{
		return xDir;
	}
	float g_ = qc::VR_Deflect_Gravity (e);
	int best = G->world.ofs ();
	glm::vec3 bestDir = xDir;
	float bestScore = 2.0f;
	int m = bi::nextent (G->world).ofs ();
	while (frame.turn () && m)
	{
		t0 = !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		if (!QI (t0))
		{
			t2 = E (m)->health <= 0.0f;
		}
		t0 = t0 || t2;
		if (!QI (t0))
		{
			t2 = !E (m)->takedamage;
		}
		if (t0 || t2)
		{
		}
		else
		{
			glm::vec3 mid = E (m)->origin + ((E (m)->mins + E (m)->maxs) * 0.5f);
			float dist = qbi::vlen (mid - E (e)->origin);
			t2 = dist > 2500.0f;
			if ((dist < 24.0f) || t2)
			{
			}
			else
			{
				glm::vec3 at = mid;
				if (g_ > 0.0f)
				{
					float tof = dist / qbi::max_ (1.0f, xSpeed);
					// (aimed above it: the arc falls onto it)
					at.z = at.z + (((0.5f * g_) * tof) * tof);
				}
				glm::vec3 to = qbi::normalize (at - E (e)->origin);
				float cone = qk::VR_BAT_ASSIST_CONE;
				if (m == xThrower.ofs ())
				{
					cone = qk::VR_BAT_ASSIST_THROWER;
				}
				float off = qc::VRAngleBetween (xDir, to);
				t0 = off > cone;
				if (!QI (t0))
				{
					t2 = (off / cone) >= bestScore;
				}
				if (t0 || t2)
				{
				}
				else
				{
					bi::traceline (E (e)->origin, mid, 1.0f, e);
					if (G->trace_fraction < 1.0f)
					{
						// (a wall between)
					}
					else
					{
						best = m;
						bestDir = to;
						bestScore = off / cone;
					}
				}
			}
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		return xDir;
	}
	glm::vec3 d = qbi::normalize ((xDir * (1.0f - share)) + (bestDir * share));
	t0 = qc::VRAngleBetween (xDir, bestDir);
	float t90 = qc::VRAngleBetween (d, bestDir);
	bi::dprint (bi::sprintf (qstr::deflect_aim_assist_towards_s_1f, E (best)->classname.bits (), t0, t90));
	return d;
}

// vr_juice.qc:223
void VR_Deflect_Send (Ent self, Ent e, glm::vec3 xVel, float xHand, game::Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Send);
	int oldOwner = E (e)->owner.ofs ();
	glm::vec3 vin = E (e)->velocity;
	float speed = qbi::vlen (xVel);
	glm::vec3 dir = qc::VR_Deflect_Assist (e, qbi::normalize (xVel), speed, Ent (oldOwner));
	e.set (&qfields::velocity, dir * speed);
	e.set (&qfields::angles, bi::vectoangles (E (e)->velocity));
	e.set (&qfields::owner, self);
	// homing ones (a vore's ball) go for their thrower
	e.set (&qfields::enemy, Ent (oldOwner));
	e.set (&qfields::vr_deflect_time, G->time);
	e.set (&qfields::flags, E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_ONGROUND));
	// (an ogre's: it goes off as your launcher's)
	bi::sprintf (qstr::batted_back_by_a_s, xHow);
	qc::VR_Grenade_Return (e, game::Str (QI (F (OFS_RETURN))));
	int what = E (e)->classname.id ();
	if (QCPP_SEQ (what, qstr::empty))
	{
		// (a vore's ball has no name)
		what = E (e)->model.id ();
	}
	bi::dprint (bi::sprintf (qstr::deflect_s_by_a_s_in, what, xHow, vin, qbi::vlen (vin), E (e)->velocity, speed));
	qc::VR_SoundVaried (self,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::weapons_tink1_wav,
	                    1.0f,
	                    qk::ATTN_NORM);
	qc::VR_SoundVaried (self,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::player_axhit2_wav,
	                    0.600000024f,
	                    qk::ATTN_NORM);
	bi::particle2 (E (e)->origin, dir * 120.0f, qk::QVR_PARTICLE_PRESET_SPARKS, 20.0f);
	qc::VR_Motion_Event (qstr::deflect, game::Str (what), xHand, 0.0f, E (e)->origin, Ent (oldOwner), xHow);
	if (xHand != qk::cVR_OffHand)
	{
		bi::haptic (qk::cVR_MainHand, 0.0f, 0.200000003f, 90.0f, 1.0f);
		bi::handimpact (qk::cVR_MainHand, 3.0f, dir * -1.0f);
	}
	if (xHand != qk::cVR_MainHand)
	{
		bi::haptic (qk::cVR_OffHand, 0.0f, 0.200000003f, 90.0f, 1.0f);
		bi::handimpact (qk::cVR_OffHand, 3.0f, dir * -1.0f);
	}
}

// vr_juice.qc:264
float VR_Deflect_Pay (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Pay);
	if (E (b)->mh_stam_paid && (self->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	                               (self->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand)))
	{
		if (E (b)->mh_exhaust > 0.0f)
		{
			return E (b)->mh_exhaust;
		}
		return 1.0f;
	}
	if ((G->time - E (b)->bat_paid_time) >= qk::VR_BAT_PAID_KEEP)
	{
		b.set (&qfields::mh_stam_paid, 0.0f);
		qc::VR_Stamina_Strike (self, xHand, b);
		b.set (&qfields::bat_paid_time, G->time);
		b.set (&qfields::bat_exhaust, E (b)->mh_exhaust);
	}
	if (E (b)->bat_exhaust > 0.0f)
	{
		return E (b)->bat_exhaust;
	}
	return 1.0f;
}

// vr_juice.qc:291
void VR_Deflect_Bat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Bat);
	float xS = F (OFS_PARM7);
	int e = I (OFS_PARM0);
	glm::vec3 xA = QV (OFS_PARM1);
	glm::vec3 xB = QV (OFS_PARM2);
	glm::vec3 xVA = QV (OFS_PARM3);
	glm::vec3 xVB = QV (OFS_PARM4);
	glm::vec3 xFrom = QV (OFS_PARM5);
	glm::vec3 xTo = QV (OFS_PARM6);
	// float xReach, float xHand, entity b) VR_Deflect_Bat =
	float xT = F (54559);
	float xReach = F (54562);
	float xHand = F (54605);
	int b = QI (F (54608));
	// the weapon's point,
	glm::vec3 c = xA + ((xB - xA) * xT);
	// its velocity,
	glm::vec3 vbat = xVA + ((xVB - xVA) * xT);
	// and the projectile's
	glm::vec3 p = xFrom + ((xTo - xFrom) * xS);
	glm::vec3 axis = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((qbi::vlen (xB - xA) > 0.5f) && (E (b)->mh_thing != qk::VR_MTHING_FIST))
	{
		axis = qbi::normalize (xB - xA);
	}
	glm::vec3 w = E (e)->velocity - vbat;
	glm::vec3 across = w - (axis * qdot (w, axis));
	glm::vec3 n = qbi::normalize (across) * -1.0f;
	if (qbi::vlen (across) < 1.0f)
	{
		// (it rides along the line: the swing's way)
		n = qbi::normalize (vbat - (axis * qdot (vbat, axis)));
	}
	glm::vec3 off = p - c;
	off = off - (axis * qdot (off, axis));
	if ((qbi::vlen (off) > 0.5f) && (qdot (off, n) > 0.0f))
	{
		n = qbi::normalize (n + ((qbi::normalize (off) * qk::VR_BAT_GLANCE) *
		                         qbi::min_ (1.0f, qbi::vlen (off) / qbi::max_ (1.0f, xReach))));
	}
	float into = qdot (w, n);
	glm::vec3 along = w - (n * into);
	// vector v = vbat + n * (fabs(into) * min(1, max(0, cvar_hget(cvarh_vr_deflect_bounce)))) + along * (1 - VR_BAT_GRIP);
	glm::vec3 v = (vbat + (n * (qbi::fabs (into) *
	                            qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_bounce)))))) +
	              (along * 0.800000012f);
	float speed = qbi::vlen (v);
	if (speed < 1.0f)
	{
		v = n;
		speed = 1.0f;
	}
	float want = qbi::min_ (qk::VR_BAT_MAX_SPEED, qbi::max_ (qk::VR_BAT_MIN_SPEED, speed));
	// (short of stamina: weaker, as a blow is)
	want = want * qc::VR_Deflect_Pay (game::self (), xHand, Ent (b));
	bi::dprint (bi::sprintf (qstr::deflect_the_weapon_at_v_along, c, axis, vbat, qbi::vlen (vbat)));
	bi::dprint (bi::sprintf (qstr::deflect_its_face_v_off_it, n, speed, want));
	qc::VR_Deflect_Send (game::self (), Ent (e), v * (want / speed), xHand, qstr::swing);
	QCPP_DONE ();
	return;
}

// vr_juice.qc:336
void VR_Deflect (float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect);
	const Ent self = game::self ();
	int ternary;
	glm::vec3 v0;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_deflect)))
	{
		return;
	}
	if (E (b)->mh_pushing ||
	    ((G->time <= self->vr_bashdef_until) && ((self->vr_bashdef_hand == xHand) || (self->vr_bashdef_hand < 0.0f))))
	{
		if (E (b)->bat_newest > 0.0f)
		{
			b.set (&qfields::bat_newest, 0.0f);
			float c = 0.0f;
			while (frame.turn () && (c < qk::VR_BAT_KEEP))
			{
				// (nor its lines from before the push)
				int t90 = game::at (G->bat_t, c);
				QSETF (b, t90, 123491, 0.0f);
				c = c + 1.0f;
			}
		}
		return;
	}
	if (!QI (qc::VR_Melee_HoldsWeapon (E (b)->mh_thing)))
	{
		// an empty hand bats nothing (nor its lines from before it let go of its weapon)
		return;
	}
	// (a new pose: the line moved)
	if (E (b)->mh_fresh != 0.0f)
	{
		if (!QI (qc::VR_Deflect_SwingWhy (b)))
		{
			b.set (&qfields::bat_wrist, bi::meleewristspeed (b));
			b.set (&qfields::bat_run, bi::meleerun (b, 1.0f));
			b.set (&qfields::bat_i, E (b)->bat_i + 1.0f);
			if (E (b)->bat_i >= qk::VR_BAT_KEEP)
			{
				b.set (&qfields::bat_i, 0.0f);
			}
			float m2u = qc::VRMetersToUnits ();
			float t0 = E (b)->bat_i * 3.0f;
			v0.x = F (g::bat_a + game::arrayIndex (t0, 24));
			v0.y = F (g::bat_a + game::arrayIndex (t0 + 1.0f, 24));
			v0.z = F (g::bat_a + game::arrayIndex (t0 + 2.0f, 24));
			QSETV3 (b, QI (v0.x), 123540, E (b)->mh_near);
			t0 = E (b)->bat_i * 3.0f;
			v0.x = F (g::bat_b + game::arrayIndex (t0, 24));
			v0.y = F (g::bat_b + game::arrayIndex (t0 + 1.0f, 24));
			v0.z = F (g::bat_b + game::arrayIndex (t0 + 2.0f, 24));
			QSETV3 (b, QI (v0.x), 123554, E (b)->mh_far);
			t0 = E (b)->bat_i * 3.0f;
			v0.x = F (g::bat_va + game::arrayIndex (t0, 24));
			v0.y = F (g::bat_va + game::arrayIndex (t0 + 1.0f, 24));
			v0.z = F (g::bat_va + game::arrayIndex (t0 + 2.0f, 24));
			glm::vec3 v1 = qc::VR_Blow_ToWorld (self, E (b)->mh_vnear) * m2u;
			QSETV3 (b, QI (v0.x), 123572, v1 + self->velocity);
			t0 = E (b)->bat_i * 3.0f;
			v0.x = F (g::bat_vb + game::arrayIndex (t0, 24));
			v0.y = F (g::bat_vb + game::arrayIndex (t0 + 1.0f, 24));
			v0.z = F (g::bat_vb + game::arrayIndex (t0 + 2.0f, 24));
			v1 = qc::VR_Blow_ToWorld (self, E (b)->mh_vfar) * m2u;
			QSETV3 (b, QI (v0.x), 123590, v1 + self->velocity);
			int t91 = game::at (G->bat_t, E (b)->bat_i);
			QSETF (b, t91, 123594, G->time);
			b.set (&qfields::bat_newest, G->time);
		}
	}
	float window = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_window));
	float logging = qbi::cvar_hget (G->cvarh_developer) >= 1.0f;
	// (bat_t[bat_i], without the array's accessor call)
	if (((G->time - E (b)->bat_newest) > window) && (!logging))
	{
		// no batting swing lately
		return;
	}
	float radius = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_radius));
	float dt = qbi::max_ (G->frametime, 0.0109999999f);
	RadiusList inRange ((self->handpos * float (xHand != qk::cVR_OffHand)) +
	                        (self->offhandpos * float (xHand == qk::cVR_OffHand)),
	                    160.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t1 = qc::VR_Deflect_IsProjectile (Ent (e));
		float t9 = (t1 != 0.0f) && (G->time >= (E (e)->vr_deflect_time + 0.300000012f));
		if (t1 && t9)
		{
			// vector from = e.origin - e.velocity * max(dt, VR_BAT_LATE);
			glm::vec3 v3 = E (e)->origin;
			glm::vec3 v4 = E (e)->velocity;
			v4 = v4 * qbi::max_ (dt, 0.0500000007f);
			glm::vec3 from = v3 - v4;
			glm::vec3 to = E (e)->origin + (E (e)->velocity * dt);
			t1 = logging && !E (e)->vr_deflect_rejected;
			if (QI (t1))
			{
				float t92 = qc::VR_SegmentDistanceEps (from, to, E (b)->mh_near, E (b)->mh_far, 9.99999975e-05f, 9.99999975e-05f);
				t9 = t92 < (radius + E (e)->maxs.x);
			}
			if (t1 && t9)
			{
				float hadSwing = (G->time - E (b)->bat_newest) <= window;
				float nearSwing = 9999.0f;
				float j = 0.0f;
				while (frame.turn () && (j < qk::VR_BAT_KEEP) && hadSwing)
				{
					t1 = QCPP_LOADF (b, game::at (G->bat_t, j));
					t1 = t1 > 0.0f;
					if (QI (t1))
					{
						t9 = QCPP_LOADF (b, game::at (G->bat_t, j));
						t9 = (G->time - t9) <= window;
					}
					if (t1 && t9)
					{
						t1 = j * 3.0f;
						v3.x = F (g::bat_a + game::arrayIndex (t1, 24));
						v3.y = F (g::bat_a + game::arrayIndex (t1 + 1.0f, 24));
						v3.z = F (g::bat_a + game::arrayIndex (t1 + 2.0f, 24));
						t1 = j * 3.0f;
						v4.x = F (g::bat_b + game::arrayIndex (t1, 24));
						v4.y = F (g::bat_b + game::arrayIndex (t1 + 1.0f, 24));
						v4.z = F (g::bat_b + game::arrayIndex (t1 + 2.0f, 24));
						float t93 = qc::VR_SegmentDistanceEps (from,
						                                       to,
						                                       QCPP_LOADV3 (b, QI (v3.x)),
						                                       QCPP_LOADV3 (b, QI (v4.x)),
						                                       9.99999975e-05f,
						                                       9.99999975e-05f);
						nearSwing = qbi::min_ (nearSwing, t93);
					}
					j = j + 1.0f;
				}
				if (nearSwing >= (radius + E (e)->maxs.x))
				{
					Ent (e).set (&qfields::vr_deflect_rejected, G->time);
					t1 = E (e)->owner.bits ();
					int t94 = qc::VR_Deflect_WhyName (b).id ();
					t9 = E (b)->bat_newest > 0.0f;
					float t2 = QF (t94);
					if (QI (t9))
					{
						t9 = bi::sprintf (qstr::its_last_batting_swing_2f_s, G->time - E (b)->bat_newest, window).bits ();
						ternary = QI (t9);
					}
					else
					{
						ternary = qstr::empty.id ();
					}
					bi::dprint (bi::sprintf (qstr::deflect_rejected_s_of_s_passing,
					                         E (e)->classname.bits (),
					                         E (QI (t1))->classname.bits (),
					                         xHand,
					                         t2,
					                         ternary));
				}
			}
			float near_ = 9999.0f;
			float when = 0.0f;
			float nearK = 0.0f;
			float nearS = 0.0f;
			float nearT = 0.0f;
			float k = 0.0f;
			while (frame.turn () && (k < qk::VR_BAT_KEEP))
			{
				t1 = QCPP_LOADF (b, game::at (G->bat_t, k));
				t1 = t1 > 0.0f;
				if (QI (t1))
				{
					t9 = QCPP_LOADF (b, game::at (G->bat_t, k));
					t9 = (G->time - t9) <= window;
				}
				if (t1 && t9)
				{
					t1 = k * 3.0f;
					v3.x = F (g::bat_a + game::arrayIndex (t1, 24));
					v3.y = F (g::bat_a + game::arrayIndex (t1 + 1.0f, 24));
					v3.z = F (g::bat_a + game::arrayIndex (t1 + 2.0f, 24));
					t1 = k * 3.0f;
					v4.x = F (g::bat_b + game::arrayIndex (t1, 24));
					v4.y = F (g::bat_b + game::arrayIndex (t1 + 1.0f, 24));
					v4.z = F (g::bat_b + game::arrayIndex (t1 + 2.0f, 24));
					float d = qc::VR_SegmentDistanceEps (from,
					                                     to,
					                                     QCPP_LOADV3 (b, QI (v3.x)),
					                                     QCPP_LOADV3 (b, QI (v4.x)),
					                                     9.99999975e-05f,
					                                     9.99999975e-05f);
					if (d < near_)
					{
						near_ = d;
						t1 = QCPP_LOADF (b, game::at (G->bat_t, k));
						when = G->time - t1;
						nearK = k;
						nearS = G->vr_seg_s;
						nearT = G->vr_seg_t;
					}
				}
				k = k + 1.0f;
			}
			if (near_ < (radius + E (e)->maxs.x))
			{
				bi::dprint (bi::sprintf (qstr::deflect_accepted_s_of_s_0f,
				                         E (e)->classname.bits (),
				                         E (E (e)->owner)->classname.bits (),
				                         near_,
				                         when,
				                         E (b)->bat_wrist,
				                         E (b)->bat_run));
				t1 = nearK * 3.0f;
				v3.x = F (g::bat_a + game::arrayIndex (t1, 24));
				v3.y = F (g::bat_a + game::arrayIndex (t1 + 1.0f, 24));
				v3.z = F (g::bat_a + game::arrayIndex (t1 + 2.0f, 24));
				t1 = nearK * 3.0f;
				v4.x = F (g::bat_b + game::arrayIndex (t1, 24));
				v4.y = F (g::bat_b + game::arrayIndex (t1 + 1.0f, 24));
				v4.z = F (g::bat_b + game::arrayIndex (t1 + 2.0f, 24));
				float t3 = F (g::bat_va + game::arrayIndex (nearK * 3.0f, 24));
				float t6 = F (g::bat_vb + game::arrayIndex (nearK * 3.0f, 24));
				F (54559) = nearT;
				F (54562) = radius + E (e)->maxs.x;
				F (54605) = xHand;
				I (54608) = b.ofs ();
				QCALL (qc::VR_Deflect_Bat,
				       e,
				       QCPP_LOADV3 (b, QI (v3.x)),
				       QCPP_LOADV3 (b, QI (v4.x)),
				       QCPP_LOADV3 (b, QI (t3)),
				       QCPP_LOADV3 (b, QI (t6)),
				       from,
				       to,
				       nearS);
			}
		}
		e = inRange.next ();
	}
}

// vr_juice.qc:456
void VR_Heartbeat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Heartbeat);
	if (!qbi::cvar_hget (G->cvarh_vr_heartbeat) || !self->ishuman || (self->health <= 0.0f) ||
	    (self->health >= 30.0f) || (G->time < self->vr_heartbeat_time))
	{
		return;
	}
	self.set (&qfields::vr_heartbeat_time, (G->time + 0.550000012f) + (0.5f * (self->health / 30.0f)));
	bi::haptic (qk::cVR_OffHand, 0.0f, 0.0700000003f, 25.0f, 0.800000012f);
	bi::haptic (qk::cVR_MainHand, 0.0f, 0.0700000003f, 25.0f, 0.800000012f);
	bi::haptic (qk::cVR_OffHand, 0.180000007f, 0.0599999987f, 25.0f, 0.449999988f);
	bi::haptic (qk::cVR_MainHand, 0.180000007f, 0.0599999987f, 25.0f, 0.449999988f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
