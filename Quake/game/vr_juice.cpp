// vr_juice.cpp -- the game code of QuakeC's vr_juice.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0, t1, t2;
	// if(e.vr_gib || !((e.owner.flags & FL_MONSTER) || e.vr_foeshot) || e.solid == SOLID_NOT || !e.touch || (e.takedamage && !e.vr_shootnade))
	t0 = E (e)->vr_gib;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = (float)((int)E (E (e)->owner)->flags & (int)G->FL_MONSTER_);
		t1 = !(t1 || E (e)->vr_foeshot);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->solid == G->cVR_OffHand;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(E (e)->touch);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->takedamage;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = !E (e)->vr_shootnade;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return e.movetype == MOVETYPE_FLYMISSILE || e.movetype == MOVETYPE_BOUNCE || e.movetype == MOVETYPE_FLY ||
	t0 = E (e)->movetype == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	if (!QI (t0))
	{
		t1 = E (e)->movetype == G->MOVETYPE_BOUNCE_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->movetype == G->AID_LAVA_NAILS_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.movetype == MOVETYPE_BOUNCEMISSILE;
		t1 = E (e)->movetype == G->IID_WETSUIT_;
	}
	return t0 || t1;
}

// vr_juice.qc:74
float VR_Deflect_Need (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Need);
	float share, t0;
	// float share = max(0, cvar_hget(cvarh_vr_deflect_speed));
	share = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_speed));
	// if(b.mh_thing == VR_MTHING_FIST)
	if (E (b)->mh_thing == G->cVR_OffHand)
	{
		// share = max(share, VR_BAT_FIST);
		share = qbi::max_ (share, G->TRUE_);
	}
	// return VR_Melee_MinSpeed() * share;
	t0 = qc::VR_Melee_MinSpeed () * share;
	return t0;
}

// vr_juice.qc:85
float VR_Deflect_SwingWhy (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_SwingWhy);
	float v, need, why, t0;
	// float v = vlen(b.mh_vfar);
	v = qbi::vlen (E (b)->mh_vfar);
	// float need = VR_Deflect_Need(b);
	need = qc::VR_Deflect_Need (b);
	// float why = 0;
	why = 0.0f;
	// if(v < need)
	if (v < need)
	{
		// why = VR_BAT_WHY_SPEED;
		why = G->TRUE_;
		// else if(cvar_hget(cvarh_vr_deflect_swing))
	}
	else
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_deflect_swing) != 0.0f;
		if (QI (t0))
		{
			// v = meleewristspeed(b);
			v = bi::meleewristspeed (b);
			// need = max(0, cvar_hget(cvarh_vr_deflect_wrist));
			need = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_wrist));
			// if(v < need)
			if (v < need)
			{
				// why = VR_BAT_WHY_WRIST;
				why = G->VR_ATT_DAGGER_;
				// else
				// v = meleerun(b, TRUE);
			}
			else
			{
				v = bi::meleerun (b, G->TRUE_);
				// need = max(0, cvar_hget(cvarh_vr_deflect_run));
				need = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_run));
				// if(v < need)
				if (v < need)
				{
					// why = VR_BAT_WHY_RUN;
					why = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
					// else if(VR_Melee_Wiggled(b))
				}
				else
				{
					t0 = qc::VR_Melee_Wiggled (b) != 0.0f;
					if (QI (t0))
					{
						// why = VR_BAT_WHY_WIGGLE;
						why = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
						// else if(VR_Melee_Reloading(b))
					}
					else
					{
						t0 = qc::VR_Melee_Reloading (game::self (), b) != 0.0f;
						if (QI (t0))
						{
							// why = VR_BAT_WHY_RELOAD;
							why = G->AID_LAVA_NAILS_;
							// else if(VR_Melee_PulledBack(b))
						}
						else
						{
							t0 = qc::VR_Melee_PulledBack (b) != 0.0f;
							if (QI (t0))
							{
								// why = VR_BAT_WHY_BACK;
								why = G->QVR_HS_RIGHT_HIP_HOLSTER_;
							}
							// b.bat_why = why;
						}
					}
				}
			}
		}
	}
	b.set (&qfields::bat_why, why);
	// b.bat_why_v = v;
	b.set (&qfields::bat_why_v, v);
	// b.bat_why_need = need;
	b.set (&qfields::bat_why_need, need);
	// return why;
	return why;
}

// vr_juice.qc:131
game::Str VR_Deflect_WhyName (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_WhyName);
	float w;
	// float w = b.bat_why;
	w = E (b)->bat_why;
	// if(w == VR_BAT_WHY_SPEED)  { return sprintf("its far end too slow, %.1f m/s of %.1f", b.bat_why_v, b.bat_why_need); }
	if (w == G->TRUE_)
	{
		return bi::sprintf (qstr::its_far_end_too_slow_1f, E (b)->bat_why_v, E (b)->bat_why_need);
	}
	// if(w == VR_BAT_WHY_WRIST)  { return sprintf("the hand itself too slow (a turn of the wrist), %.1f m/s of %.1f", b.bat_why_v, b.bat_why_need); }
	if (w == G->VR_ATT_DAGGER_)
	{
		return bi::sprintf (qstr::the_hand_itself_too_slow_a, E (b)->bat_why_v, E (b)->bat_why_need);
	}
	// if(w == VR_BAT_WHY_RUN)    { return sprintf("from too near, %.2f m of %.2f", b.bat_why_v, b.bat_why_need); }
	if (w == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return bi::sprintf (qstr::from_too_near_2f_m_of, E (b)->bat_why_v, E (b)->bat_why_need);
	}
	// if(w == VR_BAT_WHY_WIGGLE) { return "waved back and forth"; }
	if (w == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return qstr::waved_back_and_forth;
	}
	// if(w == VR_BAT_WHY_RELOAD) { return "taken down to reload"; }
	if (w == G->AID_LAVA_NAILS_)
	{
		return qstr::taken_down_to_reload;
	}
	// if(w == VR_BAT_WHY_BACK)   { return "drawn back"; }
	if (w == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return qstr::drawn_back;
	}
	// return "no swing";
	return qstr::no_swing;
}

// vr_juice.qc:144
float VR_Deflect_Gravity (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Gravity);
	float g_;
	// if(e.movetype != MOVETYPE_BOUNCE && e.movetype != MOVETYPE_TOSS)
	if (E (e)->movetype != G->MOVETYPE_BOUNCE_ && E (e)->movetype != G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return 0;
		return 0.0f;
	}
	// float g = cvar_hget(cvarh_sv_gravity);
	g_ = qbi::cvar_hget (G->cvarh_sv_gravity);
	// if(e.gravity)
	if (E (e)->gravity != 0.0f)
	{
		// g = g * e.gravity;
		g_ = g_ * E (e)->gravity;
	}
	// return g;
	return g_;
}

// vr_juice.qc:161
glm::vec3 VR_Deflect_Assist (Ent e, glm::vec3 xDir, float xSpeed, Ent xThrower)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Assist);
	float t2 = F (79345); // (read before written on a path: the VM's slot)
	float share, g_, bestScore, dist, tof, cone, off, t0;
	int best, m;
	glm::vec3 bestDir, mid, at, to, d;
	// float share = min(1, max(0, cvar_hget(cvarh_vr_deflect_aim_assist)));
	share = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_aim_assist)));
	// if(share <= 0)
	if (share <= 0.0f)
	{
		// return xDir;
		return xDir;
	}
	// float g = VR_Deflect_Gravity(e);
	g_ = qc::VR_Deflect_Gravity (e);
	// entity best = world;
	best = G->world.ofs ();
	// vector bestDir = xDir;
	bestDir = xDir;
	// float bestScore = 2;
	bestScore = 2.0f;
	// for(entity m = nextent(world); m; m = nextent(m))
	m = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if(!(m.flags & FL_MONSTER) || m.health <= 0 || !m.takedamage)
		t0 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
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
			// continue;
			// vector mid = m.origin + (m.mins + m.maxs) * 0.5;
		}
		else
		{
			mid = E (m)->origin + ((E (m)->mins + E (m)->maxs) * 0.5f);
			// float dist = vlen(mid - e.origin);
			dist = qbi::vlen (mid - E (e)->origin);
			// if(dist < 24 || dist > 2500)
			t2 = dist > 2500.0f;
			if ((dist < 24.0f) || t2)
			{
				// continue;
				// vector at = mid;
			}
			else
			{
				at = mid;
				// if(g > 0)
				if (g_ > 0.0f)
				{
					// float tof = dist / max(1, xSpeed);
					tof = dist / qbi::max_ (1.0f, xSpeed);
					// at_z = at_z + 0.5 * g * tof * tof; // (aimed above it: the arc falls onto it)
					at.z = at.z + (((0.5f * g_) * tof) * tof);
				}
				// vector to = normalize(at - e.origin);
				to = qbi::normalize (at - E (e)->origin);
				// float cone = VR_BAT_ASSIST_CONE;
				cone = G->QVR_HS_RIGHT_HIP_HOLSTER_;
				// if(m == xThrower)
				if (m == xThrower.ofs ())
				{
					// cone = VR_BAT_ASSIST_THROWER;
					cone = G->IID_EMPATHY_SHIELDS_;
				}
				// float off = VRAngleBetween(xDir, to);
				off = qc::VRAngleBetween (xDir, to);
				// if(off > cone || off / cone >= bestScore)
				t0 = off > cone;
				if (!QI (t0))
				{
					t2 = (off / cone) >= bestScore;
				}
				if (t0 || t2)
				{
					// continue;
					// traceline(e.origin, mid, TRUE, e);
				}
				else
				{
					bi::traceline (E (e)->origin, mid, G->TRUE_, e);
					// if(trace_fraction < 1)
					if (G->trace_fraction < 1.0f)
					{
						// continue; // (a wall between)
						// best = m;
					}
					else
					{
						best = m;
						// bestDir = to;
						bestDir = to;
						// bestScore = off / cone;
						bestScore = off / cone;
						// }
					}
				}
			}
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// return xDir;
		return xDir;
	}
	// vector d = normalize(xDir * (1 - share) + bestDir * share);
	d = qbi::normalize ((xDir * (1.0f - share)) + (bestDir * share));
	// VRAngleBetween(xDir, bestDir), VRAngleBetween(d, bestDir)));
	t0 = qc::VRAngleBetween (xDir, bestDir);
	F (OFS_RETURN) = qc::VRAngleBetween (d, bestDir);
	bi::dprint (bi::sprintf (qstr::deflect_aim_assist_towards_s_1f, E (best)->classname.bits (), t0, F (OFS_RETURN)));
	// return d;
	return d;
}

// vr_juice.qc:223
void VR_Deflect_Send (Ent self, Ent e, glm::vec3 xVel, float xHand, game::Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Send);
	float speed;
	int oldOwner, what, t0;
	glm::vec3 vin, dir;
	// entity oldOwner = e.owner;
	oldOwner = E (e)->owner.ofs ();
	// vector vin = e.velocity;
	vin = E (e)->velocity;
	// float speed = vlen(xVel);
	speed = qbi::vlen (xVel);
	// vector dir = VR_Deflect_Assist(e, normalize(xVel), speed, oldOwner);
	dir = qc::VR_Deflect_Assist (e, qbi::normalize (xVel), speed, Ent (oldOwner));
	// e.velocity = dir * speed;
	e.set (&qfields::velocity, dir * speed);
	// e.angles = vectoangles(e.velocity);
	e.set (&qfields::angles, bi::vectoangles (E (e)->velocity));
	// e.owner = self;
	e.set (&qfields::owner, self);
	// e.enemy = oldOwner; // homing ones (a vore's ball) go for their thrower
	e.set (&qfields::enemy, Ent (oldOwner));
	// e.vr_deflect_time = time;
	e.set (&qfields::vr_deflect_time, G->time);
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t0 = QI (E (e)->flags - (float)((int)E (e)->flags & (int)G->FL_ONGROUND_));
	e.set (&qfields::flags, QF (t0));
	// VR_Grenade_Return(e, sprintf("batted back by a %s", xHow)); // (an ogre's: it goes off as your launcher's)
	bi::sprintf (qstr::batted_back_by_a_s, xHow);
	qc::VR_Grenade_Return (e, game::Str (QI (F (OFS_RETURN))));
	// string what = e.classname;
	what = E (e)->classname.id ();
	// if(what == "")
	if (QCPP_SEQ (what, qstr::empty))
	{
		// what = e.model; // (a vore's ball has no name)
		what = E (e)->model.id ();
	}
	// dprint(sprintf("deflect: %s by a %s, in %v (%.0f u/s), out %v (%.0f u/s)\n", what, xHow, vin, vlen(vin),
	F (OFS_RETURN) = qbi::vlen (vin);
	// e.velocity, speed));
	bi::dprint (bi::sprintf (qstr::deflect_s_by_a_s_in, what, xHow, vin, F (OFS_RETURN), E (e)->velocity, speed));
	// VR_SoundVaried(self, VRGetHandChannel(xHand), "weapons/tink1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (self,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::weapons_tink1_wav,
	                    1.0f,
	                    G->TRUE_);
	// VR_SoundVaried(self, VRGetHandChannel(xHand), "player/axhit2.wav", 0.6, ATTN_NORM);
	qc::VR_SoundVaried (self,
	                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                    qstr::player_axhit2_wav,
	                    0.600000024f,
	                    G->TRUE_);
	// particle2(e.origin, dir * 120, QVR_PARTICLE_PRESET_SPARKS, 20);
	bi::particle2 (E (e)->origin, dir * 120.0f, G->AID_LAVA_NAILS_, 20.0f);
	// VR_Motion_Event("deflect", what, xHand, 0, e.origin, oldOwner, xHow);
	qc::VR_Motion_Event (qstr::deflect, game::Str (what), xHand, 0.0f, E (e)->origin, Ent (oldOwner), xHow);
	// if(xHand != cVR_OffHand)
	if (xHand != G->cVR_OffHand)
	{
		// haptic(cVR_MainHand, 0.0, 0.2, 90, 1.0);
		bi::haptic (G->TRUE_, 0.0f, 0.200000003f, 90.0f, 1.0f);
		// handimpact(cVR_MainHand, 3, dir * -1);
		bi::handimpact (G->TRUE_, 3.0f, dir * -1.0f);
	}
	// if(xHand != cVR_MainHand)
	if (xHand != G->TRUE_)
	{
		// haptic(cVR_OffHand, 0.0, 0.2, 90, 1.0);
		bi::haptic (G->cVR_OffHand, 0.0f, 0.200000003f, 90.0f, 1.0f);
		// handimpact(cVR_OffHand, 3, dir * -1);
		bi::handimpact (G->cVR_OffHand, 3.0f, dir * -1.0f);
	}
	// };
}

// vr_juice.qc:264
float VR_Deflect_Pay (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Pay);
	float t7 = F (79357); // (read before written on a path: the VM's slot)
	float t4;
	// if(b.mh_stam_paid && VRGetMeleeHitSoundPlayed(xHand))
	t4 = E (b)->mh_stam_paid;
	if (t4 != 0.0f)
	{
		t7 = (self->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		     (self->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand));
	}
	if (t4 && t7)
	{
		// if(b.mh_exhaust > 0)
		if (E (b)->mh_exhaust > 0.0f)
		{
			// return b.mh_exhaust;
			return E (b)->mh_exhaust;
		}
		// return 1;
		return 1.0f;
	}
	// if(time - b.bat_paid_time >= VR_BAT_PAID_KEEP)
	if ((G->time - E (b)->bat_paid_time) >= G->VR_RAGDOLL_LETGO_SPARE_)
	{
		// b.mh_stam_paid = FALSE;
		b.set (&qfields::mh_stam_paid, 0.0f);
		// VR_Stamina_Strike(xHand, b);
		qc::VR_Stamina_Strike (self, xHand, b);
		// b.bat_paid_time = time;
		b.set (&qfields::bat_paid_time, G->time);
		// b.bat_exhaust = b.mh_exhaust;
		b.set (&qfields::bat_exhaust, E (b)->mh_exhaust);
	}
	// if(b.bat_exhaust > 0)
	if (E (b)->bat_exhaust > 0.0f)
	{
		// return b.bat_exhaust;
		return E (b)->bat_exhaust;
	}
	// return 1;
	return 1.0f;
}

// vr_juice.qc:291
void VR_Deflect_Bat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect_Bat);
	float xS = F (OFS_PARM7);
	float t1 = F (79355); // (read before written on a path: the VM's slot)
	float xT, xReach, xHand, into, speed, want, t0;
	int e = I (OFS_PARM0);
	int b;
	glm::vec3 xA = QV (OFS_PARM1);
	glm::vec3 xB = QV (OFS_PARM2);
	glm::vec3 xVA = QV (OFS_PARM3);
	glm::vec3 xVB = QV (OFS_PARM4);
	glm::vec3 xFrom = QV (OFS_PARM5);
	glm::vec3 xTo = QV (OFS_PARM6);
	glm::vec3 c, vbat, p, axis, w, across, n, off, along, v, v0;
	// float xReach, float xHand, entity b) VR_Deflect_Bat =
	xT = F (54559);
	xReach = F (54562);
	xHand = F (54605);
	b = QI (F (54608));
	// vector c = xA + (xB - xA) * xT;        // the weapon's point,
	c = xA + ((xB - xA) * xT);
	// vector vbat = xVA + (xVB - xVA) * xT;  // its velocity,
	vbat = xVA + ((xVB - xVA) * xT);
	// vector p = xFrom + (xTo - xFrom) * xS; // and the projectile's
	p = xFrom + ((xTo - xFrom) * xS);
	// vector axis = '0 0 0';
	axis = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(vlen(xB - xA) > 0.5 && b.mh_thing != VR_MTHING_FIST)
	t0 = qbi::vlen (xB - xA) > 0.5f;
	if (QI (t0))
	{
		t1 = E (b)->mh_thing != G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// axis = normalize(xB - xA);
		axis = qbi::normalize (xB - xA);
	}
	// vector w = e.velocity - vbat;
	w = E (e)->velocity - vbat;
	// vector across = w - axis * (w * axis);
	across = w - (axis * qdot (w, axis));
	// vector n = normalize(across) * -1;
	n = qbi::normalize (across) * -1.0f;
	// if(vlen(across) < 1)
	t0 = qbi::vlen (across) < 1.0f;
	if (QI (t0))
	{
		// n = normalize(vbat - axis * (vbat * axis)); // (it rides along the line: the swing's way)
		n = qbi::normalize (vbat - (axis * qdot (vbat, axis)));
	}
	// vector off = p - c;
	off = p - c;
	// off = off - axis * (off * axis);
	off = off - (axis * qdot (off, axis));
	// if(vlen(off) > 0.5 && off * n > 0)
	t0 = qbi::vlen (off) > 0.5f;
	if (QI (t0))
	{
		t1 = qdot (off, n) > 0.0f;
	}
	if (t0 && t1)
	{
		// n = normalize(n + normalize(off) * VR_BAT_GLANCE * min(1, vlen(off) / max(1, xReach)));
		v0 = qbi::normalize (off) * G->cVR_Forcegrab_AfterFoe;
		t0 = qbi::vlen (off);
		t0 = t0 / qbi::max_ (1.0f, xReach);
		v0 = v0 * qbi::min_ (1.0f, t0);
		n = qbi::normalize (n + v0);
	}
	// float into = w * n;
	into = qdot (w, n);
	// vector along = w - n * into;
	along = w - (n * into);
	// vector v = vbat + n * (fabs(into) * min(1, max(0, cvar_hget(cvarh_vr_deflect_bounce)))) + along * (1 - VR_BAT_GRIP);
	t0 = qbi::fabs (into);
	t0 = t0 * qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_bounce)));
	v = (vbat + (n * t0)) + (along * 0.800000012f);
	// float speed = vlen(v);
	speed = qbi::vlen (v);
	// if(speed < 1)
	if (speed < 1.0f)
	{
		// v = n;
		v = n;
		// speed = 1;
		speed = 1.0f;
	}
	// float want = min(VR_BAT_MAX_SPEED, max(VR_BAT_MIN_SPEED, speed));
	want = qbi::min_ (G->CHARMED_RADIUS_, qbi::max_ (G->VR_BAT_MIN_SPEED_, speed));
	// want = want * VR_Deflect_Pay(xHand, b); // (short of stamina: weaker, as a blow is)
	want = want * qc::VR_Deflect_Pay (game::self (), xHand, Ent (b));
	// dprint(sprintf("deflect: the weapon at %v along %v, moving %v (%.0f u/s)\n", c, axis, vbat, vlen(vbat)));
	F (OFS_RETURN) = qbi::vlen (vbat);
	bi::dprint (bi::sprintf (qstr::deflect_the_weapon_at_v_along, c, axis, vbat, F (OFS_RETURN)));
	// dprint(sprintf("deflect: its face %v; off it at %.0f u/s, sent at %.0f\n", n, speed, want));
	bi::dprint (bi::sprintf (qstr::deflect_its_face_v_off_it, n, speed, want));
	// VR_Deflect_Send(e, v * (want / speed), xHand, "swing");
	qc::VR_Deflect_Send (game::self (), Ent (e), v * (want / speed), xHand, qstr::swing);
	// };
	QCPP_DONE ();
	return;
}

// vr_juice.qc:336
void VR_Deflect (float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Deflect);
	const Ent self = game::self ();
	float t2 = F (77536); // (read before written on a path: the VM's slot)
	[[maybe_unused]] float t4;
	[[maybe_unused]] float t5;
	[[maybe_unused]] float t7;
	[[maybe_unused]] float t8;
	float t9 = F (79356); // (read before written on a path: the VM's slot)
	float c, m2u, window, logging, radius, dt, hadSwing, nearSwing, j, near_, when, nearK, nearS, nearT, k, d, t0, t1,
	    t3, t6;
	int e, ternary;
	glm::vec3 from, to, v0, v1, v3, v4;
	// if(!cvar_hget(cvarh_vr_deflect))
	t0 = qbi::cvar_hget (G->cvarh_vr_deflect);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(b.mh_pushing || (time <= self.vr_bashdef_until && (self.vr_bashdef_hand == xHand || self.vr_bashdef_hand < 0)))
	t0 = E (b)->mh_pushing;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = G->time <= self->vr_bashdef_until;
		if (QI (t1))
		{
			t9 = self->vr_bashdef_hand == xHand;
			if (!QI (t9))
			{
				t2 = self->vr_bashdef_hand < 0.0f;
			}
			t9 = t9 || t2;
		}
		t1 = t1 && t9;
	}
	if (t0 || t1)
	{
		// if(b.bat_newest > 0)
		if (E (b)->bat_newest > 0.0f)
		{
			// b.bat_newest = 0;
			b.set (&qfields::bat_newest, 0.0f);
			// for(float c = 0; c < VR_BAT_KEEP; ++c)
			c = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(c < G->FL_CLIENT_))
					break;
				// b.bat_t[c] = 0; // (nor its lines from before the push)
				I (OFS_RETURN) = game::at (G->bat_t, c);
				QSETF (b, I (OFS_RETURN), 123491, 0.0f);
				// }
				c = c + 1.0f;
			}
		}
		// return;
		return;
	}
	// if(!VR_Melee_HoldsWeapon(b.mh_thing))
	t0 = qc::VR_Melee_HoldsWeapon (E (b)->mh_thing);
	if (!QI (t0))
	{
		// return; // an empty hand bats nothing (nor its lines from before it let go of its weapon)
		return;
	}
	// if(b.mh_fresh) // (a new pose: the line moved)
	if (E (b)->mh_fresh != 0.0f)
	{
		// if(!VR_Deflect_SwingWhy(b))
		t0 = qc::VR_Deflect_SwingWhy (b);
		if (!QI (t0))
		{
			// b.bat_wrist = meleewristspeed(b);
			b.set (&qfields::bat_wrist, bi::meleewristspeed (b));
			// b.bat_run = meleerun(b, TRUE);
			b.set (&qfields::bat_run, bi::meleerun (b, G->TRUE_));
			// b.bat_i = b.bat_i + 1;
			b.set (&qfields::bat_i, E (b)->bat_i + 1.0f);
			// if(b.bat_i >= VR_BAT_KEEP)
			if (E (b)->bat_i >= G->FL_CLIENT_)
			{
				// b.bat_i = 0;
				b.set (&qfields::bat_i, 0.0f);
			}
			// float m2u = VRMetersToUnits();
			m2u = qc::VRMetersToUnits ();
			// b.bat_a[b.bat_i] = b.mh_near;
			t0 = E (b)->bat_i * 3.0f;
			v0.x = F (g::bat_a + game::arrayIndex (t0, 24));
			v0.y = F (g::bat_a + game::arrayIndex (t0 + 1.0f, 24));
			v0.z = F (g::bat_a + game::arrayIndex (t0 + 2.0f, 24));
			QSETV3 (b, QI (v0.x), 123540, E (b)->mh_near);
			// b.bat_b[b.bat_i] = b.mh_far;
			t0 = E (b)->bat_i * 3.0f;
			v0.x = F (g::bat_b + game::arrayIndex (t0, 24));
			v0.y = F (g::bat_b + game::arrayIndex (t0 + 1.0f, 24));
			v0.z = F (g::bat_b + game::arrayIndex (t0 + 2.0f, 24));
			QSETV3 (b, QI (v0.x), 123554, E (b)->mh_far);
			// b.bat_va[b.bat_i] = VR_Blow_ToWorld(b.mh_vnear) * m2u + self.velocity;
			t0 = E (b)->bat_i * 3.0f;
			v0.x = F (g::bat_va + game::arrayIndex (t0, 24));
			v0.y = F (g::bat_va + game::arrayIndex (t0 + 1.0f, 24));
			v0.z = F (g::bat_va + game::arrayIndex (t0 + 2.0f, 24));
			v1 = qc::VR_Blow_ToWorld (self, E (b)->mh_vnear) * m2u;
			QSETV3 (b, QI (v0.x), 123572, v1 + self->velocity);
			// b.bat_vb[b.bat_i] = VR_Blow_ToWorld(b.mh_vfar) * m2u + self.velocity;
			t0 = E (b)->bat_i * 3.0f;
			v0.x = F (g::bat_vb + game::arrayIndex (t0, 24));
			v0.y = F (g::bat_vb + game::arrayIndex (t0 + 1.0f, 24));
			v0.z = F (g::bat_vb + game::arrayIndex (t0 + 2.0f, 24));
			v1 = qc::VR_Blow_ToWorld (self, E (b)->mh_vfar) * m2u;
			QSETV3 (b, QI (v0.x), 123590, v1 + self->velocity);
			// b.bat_t[b.bat_i] = time;
			I (OFS_RETURN) = game::at (G->bat_t, E (b)->bat_i);
			QSETF (b, I (OFS_RETURN), 123594, G->time);
			// b.bat_newest = time;
			b.set (&qfields::bat_newest, G->time);
		}
		// float window = max(0, cvar_hget(cvarh_vr_deflect_window));
	}
	window = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_window));
	// float logging = cvar_hget(cvarh_developer) >= 1;
	logging = qbi::cvar_hget (G->cvarh_developer) >= 1.0f;
	// if(time - b.bat_newest > window && !logging) // (bat_t[bat_i], without the array's accessor call)
	if (((G->time - E (b)->bat_newest) > window) && (!logging))
	{
		// return; // no batting swing lately
		return;
	}
	// float radius = max(0, cvar_hget(cvarh_vr_deflect_radius));
	radius = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_deflect_radius));
	// float dt = max(frametime, 0.011);
	dt = qbi::max_ (G->frametime, 0.0109999999f);
	// entity e = findradius(VRGetHandPos(xHand), 160);
	RadiusList inRange ((self->handpos * float (xHand != G->cVR_OffHand)) +
	                        (self->offhandpos * float (xHand == G->cVR_OffHand)),
	                    160.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_Deflect_IsProjectile(e) && time >= e.vr_deflect_time + 0.3)
		t1 = qc::VR_Deflect_IsProjectile (Ent (e));
		t9 = t1 != 0.0f;
		if (QI (t9))
		{
			t9 = G->time >= (E (e)->vr_deflect_time + 0.300000012f);
		}
		if (t1 && t9)
		{
			// vector from = e.origin - e.velocity * max(dt, VR_BAT_LATE);
			v3 = E (e)->origin;
			v4 = E (e)->velocity;
			v4 = v4 * qbi::max_ (dt, G->VR_MELEE_FREE_GRIP_);
			from = v3 - v4;
			// vector to = e.origin + e.velocity * dt;
			to = E (e)->origin + (E (e)->velocity * dt);
			// if(logging && !e.vr_deflect_rejected &&
			t1 = logging != 0.0f;
			if (QI (t1))
			{
				t1 = !E (e)->vr_deflect_rejected;
			}
			t1 = logging && t1;
			if (QI (t1))
			{
				// VR_SegmentDistance(from, to, b.mh_near, b.mh_far) < radius + e.maxs_x)
				F (OFS_RETURN) = qc::VR_SegmentDistanceEps (from, to, E (b)->mh_near, E (b)->mh_far, 9.99999975e-05f, 9.99999975e-05f);
				t9 = F (OFS_RETURN) < (radius + E (e)->maxs.x);
			}
			if (t1 && t9)
			{
				// float hadSwing = time - b.bat_newest <= window;
				hadSwing = (G->time - E (b)->bat_newest) <= window;
				// float nearSwing = 9999;
				nearSwing = 9999.0f;
				// for(float j = 0; j < VR_BAT_KEEP && hadSwing; ++j)
				j = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!((j < G->FL_CLIENT_) && hadSwing))
						break;
					// if(b.bat_t[j] > 0 && time - b.bat_t[j] <= window)
					t1 = QCPP_LOADF (b, game::at (G->bat_t, j));
					t1 = t1 > 0.0f;
					if (QI (t1))
					{
						t9 = QCPP_LOADF (b, game::at (G->bat_t, j));
						t9 = (G->time - t9) <= window;
					}
					if (t1 && t9)
					{
						// nearSwing = min(nearSwing, VR_SegmentDistance(from, to, b.bat_a[j], b.bat_b[j]));
						t1 = j * 3.0f;
						v3.x = F (g::bat_a + game::arrayIndex (t1, 24));
						v3.y = F (g::bat_a + game::arrayIndex (t1 + 1.0f, 24));
						v3.z = F (g::bat_a + game::arrayIndex (t1 + 2.0f, 24));
						t1 = j * 3.0f;
						v4.x = F (g::bat_b + game::arrayIndex (t1, 24));
						v4.y = F (g::bat_b + game::arrayIndex (t1 + 1.0f, 24));
						v4.z = F (g::bat_b + game::arrayIndex (t1 + 2.0f, 24));
						F (OFS_RETURN) = qc::VR_SegmentDistanceEps (from,
						                                            to,
						                                            QCPP_LOADV3 (b, QI (v3.x)),
						                                            QCPP_LOADV3 (b, QI (v4.x)),
						                                            9.99999975e-05f,
						                                            9.99999975e-05f);
						nearSwing = qbi::min_ (nearSwing, F (OFS_RETURN));
					}
					// }
					j = j + 1.0f;
				}
				// if(nearSwing >= radius + e.maxs_x)
				if (nearSwing >= (radius + E (e)->maxs.x))
				{
					// e.vr_deflect_rejected = time;
					Ent (e).set (&qfields::vr_deflect_rejected, G->time);
					// e.owner.classname, xHand, VR_Deflect_WhyName(b), b.bat_newest > 0 ?
					t1 = E (e)->owner.bits ();
					I (OFS_RETURN) = qc::VR_Deflect_WhyName (b).id ();
					t9 = E (b)->bat_newest > 0.0f;
					t2 = F (OFS_RETURN);
					if (QI (t9))
					{
						// sprintf("; its last batting swing %.2f s ago (the window %.2f s)", time - b.bat_newest, window) : ""));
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
				// float near = 9999;
			}
			near_ = 9999.0f;
			// float when = 0;
			when = 0.0f;
			// float nearK = 0;
			nearK = 0.0f;
			// float nearS = 0;
			nearS = 0.0f;
			// float nearT = 0;
			nearT = 0.0f;
			// for(float k = 0; k < VR_BAT_KEEP; ++k)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < G->FL_CLIENT_))
					break;
				// if(b.bat_t[k] > 0 && time - b.bat_t[k] <= window)
				t1 = QCPP_LOADF (b, game::at (G->bat_t, k));
				t1 = t1 > 0.0f;
				if (QI (t1))
				{
					t9 = QCPP_LOADF (b, game::at (G->bat_t, k));
					t9 = (G->time - t9) <= window;
				}
				if (t1 && t9)
				{
					// float d = VR_SegmentDistance(from, to, b.bat_a[k], b.bat_b[k]);
					t1 = k * 3.0f;
					v3.x = F (g::bat_a + game::arrayIndex (t1, 24));
					v3.y = F (g::bat_a + game::arrayIndex (t1 + 1.0f, 24));
					v3.z = F (g::bat_a + game::arrayIndex (t1 + 2.0f, 24));
					t1 = k * 3.0f;
					v4.x = F (g::bat_b + game::arrayIndex (t1, 24));
					v4.y = F (g::bat_b + game::arrayIndex (t1 + 1.0f, 24));
					v4.z = F (g::bat_b + game::arrayIndex (t1 + 2.0f, 24));
					d = qc::VR_SegmentDistanceEps (from,
					                               to,
					                               QCPP_LOADV3 (b, QI (v3.x)),
					                               QCPP_LOADV3 (b, QI (v4.x)),
					                               9.99999975e-05f,
					                               9.99999975e-05f);
					// if(d < near)
					if (d < near_)
					{
						// near = d;
						near_ = d;
						// when = time - b.bat_t[k];
						t1 = QCPP_LOADF (b, game::at (G->bat_t, k));
						when = G->time - t1;
						// nearK = k;
						nearK = k;
						// nearS = vr_seg_s;
						nearS = G->vr_seg_s;
						// nearT = vr_seg_t;
						nearT = G->vr_seg_t;
					}
					// }
				}
				k = k + 1.0f;
			}
			// if(near < radius + e.maxs_x)
			if (near_ < (radius + E (e)->maxs.x))
			{
				// "from %.2f m)\n", e.classname, e.owner.classname, near, when, b.bat_wrist, b.bat_run));
				bi::dprint (bi::sprintf (qstr::deflect_accepted_s_of_s_0f,
				                         E (e)->classname.bits (),
				                         E (E (e)->owner)->classname.bits (),
				                         near_,
				                         when,
				                         E (b)->bat_wrist,
				                         E (b)->bat_run));
				// VR_Deflect_Bat(e, b.bat_a[nearK], b.bat_b[nearK], b.bat_va[nearK], b.bat_vb[nearK], from, to, nearS,
				t1 = nearK * 3.0f;
				v3.x = F (g::bat_a + game::arrayIndex (t1, 24));
				v3.y = F (g::bat_a + game::arrayIndex (t1 + 1.0f, 24));
				v3.z = F (g::bat_a + game::arrayIndex (t1 + 2.0f, 24));
				t1 = nearK * 3.0f;
				v4.x = F (g::bat_b + game::arrayIndex (t1, 24));
				v4.y = F (g::bat_b + game::arrayIndex (t1 + 1.0f, 24));
				v4.z = F (g::bat_b + game::arrayIndex (t1 + 2.0f, 24));
				t1 = nearK * 3.0f;
				t3 = F (g::bat_va + game::arrayIndex (t1, 24));
				t4 = F (g::bat_va + game::arrayIndex (t1 + 1.0f, 24));
				t5 = F (g::bat_va + game::arrayIndex (t1 + 2.0f, 24));
				t1 = nearK * 3.0f;
				t6 = F (g::bat_vb + game::arrayIndex (t1, 24));
				t7 = F (g::bat_vb + game::arrayIndex (t1 + 1.0f, 24));
				t8 = F (g::bat_vb + game::arrayIndex (t1 + 2.0f, 24));
				// nearT, radius + e.maxs_x, xHand, b);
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
			// e = e.chain;
		}
		e = inRange.next ();
	}
	// }
	// };
}

// vr_juice.qc:456
void VR_Heartbeat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Heartbeat);
	float t1 = F (79356); // (read before written on a path: the VM's slot)
	float t0;
	// if(!cvar_hget(cvarh_vr_heartbeat) || !self.ishuman || self.health <= 0 || self.health >= 30 ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_heartbeat);
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->health >= 30.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// time < self.vr_heartbeat_time)
		t1 = G->time < self->vr_heartbeat_time;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// self.vr_heartbeat_time = time + 0.55 + 0.5 * (self.health / 30);
	t0 = (G->time + 0.550000012f) + (0.5f * (self->health / 30.0f));
	self.set (&qfields::vr_heartbeat_time, t0);
	// haptic(cVR_OffHand, 0.0, 0.07, 25, 0.8);
	bi::haptic (G->cVR_OffHand, 0.0f, 0.0700000003f, 25.0f, 0.800000012f);
	// haptic(cVR_MainHand, 0.0, 0.07, 25, 0.8);
	bi::haptic (G->TRUE_, 0.0f, 0.0700000003f, 25.0f, 0.800000012f);
	// haptic(cVR_OffHand, 0.18, 0.06, 25, 0.45);
	bi::haptic (G->cVR_OffHand, 0.180000007f, 0.0599999987f, 25.0f, 0.449999988f);
	// haptic(cVR_MainHand, 0.18, 0.06, 25, 0.45);
	bi::haptic (G->TRUE_, 0.180000007f, 0.0599999987f, 25.0f, 0.449999988f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Deflect_IsProjectile ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Deflect_IsProjectile (Ent (I (OFS_PARM0)));
}
void VR_Deflect_Need ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Deflect_Need (Ent (I (OFS_PARM0)));
}
void VR_Deflect_SwingWhy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Deflect_SwingWhy (Ent (I (OFS_PARM0)));
}
void VR_Deflect_WhyName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Deflect_WhyName (Ent (I (OFS_PARM0))).id ();
}
void VR_Deflect_Gravity ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Deflect_Gravity (Ent (I (OFS_PARM0)));
}
void VR_Deflect_Assist ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Deflect_Assist (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QSETV (OFS_RETURN, r);
}
void VR_Deflect_Send ()
{
	float* const qg = qcvm->globals;
	qc::VR_Deflect_Send (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), game::Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Deflect_Pay ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Deflect_Pay (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Deflect ()
{
	float* const qg = qcvm->globals;
	qc::VR_Deflect (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Heartbeat ()
{
	float* const qg = qcvm->globals;
	qc::VR_Heartbeat (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
