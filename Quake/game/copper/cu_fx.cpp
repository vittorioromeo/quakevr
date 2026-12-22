// cu_fx.cpp -- the game code of QuakeC's copper/cu_fx.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "gview/copper/cu_fx.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int targetname = 91;
constexpr int punchangle_x = 25;
constexpr int punchangle_y = 26;
constexpr int punchangle_z = 27;
constexpr int view_ofs_z = 64;
constexpr int v_angle_z = 72;
constexpr int count = 527;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int cu_rand = 1085;
constexpr int cu_model2 = 456;
constexpr int cu_model3 = 457;
constexpr int cu_target4 = 4277;
constexpr int cu_target3 = 4276;
constexpr int cu_target2 = 4275;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_gunshot = 22712;
constexpr int cu_fx_beam = 22713;
constexpr int cu_s_explode1 = 22714;
constexpr int cu_s_explode2 = 22715;
constexpr int cu_s_explode3 = 22716;
constexpr int cu_s_explode4 = 22717;
constexpr int cu_s_explode5 = 22718;
constexpr int cu_s_explode6 = 22719;
constexpr int cu_BecomeBlast = 22720;
constexpr int cu_BecomeExplosion = 22721;
constexpr int cu_BecomeTarExplosion = 22722;
constexpr int cu_BecomeWeakExplosion = 22723;
constexpr int cu_fx_explode = 22724;
constexpr int cu_kaboom = 22725;
constexpr int cu_fx_trail = 22726;
constexpr int cu_fx_ring = 22727;
constexpr int cu_particlefield_should_sleep = 22728;
constexpr int cu_particlefield_dir = 22729;
constexpr int cu_particlefield_sweep = 22730;
constexpr int cu_particlefield_burst = 22731;
constexpr int cu_particlefield_think = 22732;
constexpr int cu_particlefield_get_spot = 22733;
constexpr int cu_particlefield_use = 22734;
constexpr int cu_misc_particlefield_box = 22735;
constexpr int cu_misc_particlefield = 22736;
constexpr int cu_screenshake_go = 22737;
constexpr int cu_screenshake_think = 22738;
constexpr int cu_screenshake_use = 22739;
constexpr int cu_target_screenshake = 22740;
constexpr int cu_screenshake_oneshot = 22741;
constexpr int cu_target_explosion_go = 22742;
constexpr int cu_target_explosion_use = 22743;
constexpr int cu_target_explosion = 22744;
constexpr int cu_target_telefog_use = 22745;
constexpr int cu_target_telefog = 22746;
constexpr int cu_bubble_split = 22747;
constexpr int cu_bubble_remove = 22748;
constexpr int cu_bubble_bob = 22749;
constexpr int cu_bubble_spawn = 22750;
constexpr int cu_make_bubbles = 22751;
constexpr int cu_air_bubbles_make = 22752;
constexpr int cu_air_bubbles_think = 22753;
constexpr int cu_air_bubbles_use = 22754;
constexpr int cu_air_bubbles = 22755;
constexpr int cu_target_debris_use = 22756;
constexpr int cu_target_debris = 22757;
constexpr int cu_target_fade_add = 22758;
constexpr int cu_target_fade_find = 22759;
constexpr int cu_target_fade_cleanup = 22760;
constexpr int cu_target_fade_set = 22761;
constexpr int cu_target_fade_lerp = 22762;
constexpr int cu_target_fade_think = 22763;
constexpr int cu_target_fade_to = 22764;
constexpr int cu_target_fade_time_done = 22765;
constexpr int cu_target_fade_time = 22766;
constexpr int cu_target_fade_dist_done = 22767;
constexpr int cu_target_fade_dist = 22768;
constexpr int cu_target_fade_hold_bottom = 22769;
constexpr int cu_target_fade_down = 22770;
constexpr int cu_target_fade_hold_top = 22771;
constexpr int cu_target_fade_hold = 22772;
constexpr int cu_target_fade_init = 22773;
constexpr int cu_target_fade = 22774;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm air_bubbles_at {76036}; // "........ air_bubbles at "
constexpr game::StrImm blob_death1_wav {62050}; // "blob/death1.wav"
constexpr game::StrImm bubble {56743}; // "bubble"
constexpr game::StrImm convert_target_screenshake_to_strength {76034}; // "........ convert target_screenshake to .strength please"
constexpr game::StrImm debris {76038}; // "debris"
constexpr game::StrImm fader {76042}; // "fader"
constexpr game::StrImm joins_the_smithereens {76035}; // "joins the smithereens"
constexpr game::StrImm misc_screenshake_will_last_0_seconds {76033}; // "misc_screenshake will last 0 seconds\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_debris1_mdl {76039}; // "progs/debris1.mdl"
constexpr game::StrImm progs_debris2_mdl {76040}; // "progs/debris2.mdl"
constexpr game::StrImm progs_debris3_mdl {76041}; // "progs/debris3.mdl"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm progs_s_explo2_spr {75870}; // "progs/s_explo2.spr"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm target_fade_has_no_targets_nl {76043}; // "...... target_fade has no targets\n"
constexpr game::StrImm with_start_off_and_no_targetname {76037}; // " with start_off and no targetname\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_fx.qc:14
void cu_gunshot (glm::vec3 cu_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_gunshot);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_BROADCAST, cu_TE_GUNSHOT);
	qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
	// WriteCoord (cu_MSG_BROADCAST, cu_org_x);
	qc::WriteCoord (to::everyoneLossy (), cu_org.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_org_y);
	qc::WriteCoord (to::everyoneLossy (), cu_org.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_org_z);
	qc::WriteCoord (to::everyoneLossy (), cu_org.z);
	// }
}

// copper/cu_fx.qc:23
void cu_fx_beam (glm::vec3 cu_a, glm::vec3 cu_b, Ent cu_who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fx_beam);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_BROADCAST, cu_TE_LIGHTNING1);
	qc::WriteByte (to::everyoneLossy (), G->AID_LAVA_NAILS_);
	// WriteEntity (cu_MSG_BROADCAST, cu_who); WriteByte (cu_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), cu_who);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (cu_MSG_BROADCAST, cu_a_x);
	qc::WriteCoord (to::everyoneLossy (), cu_a.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_a_y);
	qc::WriteCoord (to::everyoneLossy (), cu_a.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_a_z);
	qc::WriteCoord (to::everyoneLossy (), cu_a.z);
	// WriteCoord (cu_MSG_BROADCAST, cu_b_x);
	qc::WriteCoord (to::everyoneLossy (), cu_b.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_b_y);
	qc::WriteCoord (to::everyoneLossy (), cu_b.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_b_z);
	qc::WriteCoord (to::everyoneLossy (), cu_b.z);
	// }
}

// copper/cu_fx.qc:36
void cu_s_explode1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_s_explode1);
	// void() cu_s_explode1 = [0,  cu_s_explode2] {}
	game::self ().state (0.0f, G->cu_s_explode2);
}

// copper/cu_fx.qc:37
void cu_s_explode2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_s_explode2);
	// void() cu_s_explode2 = [1,  cu_s_explode3] {}
	game::self ().state (1.0f, G->cu_s_explode3);
}

// copper/cu_fx.qc:38
void cu_s_explode3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_s_explode3);
	// void() cu_s_explode3 = [2,  cu_s_explode4] {}
	game::self ().state (2.0f, G->cu_s_explode4);
}

// copper/cu_fx.qc:39
void cu_s_explode4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_s_explode4);
	// void() cu_s_explode4 = [3,  cu_s_explode5] {}
	game::self ().state (3.0f, G->cu_s_explode5);
}

// copper/cu_fx.qc:40
void cu_s_explode5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_s_explode5);
	// void() cu_s_explode5 = [4,  cu_s_explode6] {}
	game::self ().state (4.0f, G->cu_s_explode6);
}

// copper/cu_fx.qc:41
void cu_s_explode6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_s_explode6);
	// void() cu_s_explode6 = [5,  cu_SUB_Remove] {}
	game::self ().state (5.0f, G->cu_SUB_Remove);
}

// copper/cu_fx.qc:47
void cu_BecomeBlast (Ent self, float cu_blasttype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BecomeBlast);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// if (cu_blasttype == 1)
	if (cu_blasttype == 1.0f)
	{
		// WriteByte (cu_MSG_BROADCAST, cu_TE_TAREXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else
		// WriteByte (cu_MSG_BROADCAST, cu_TE_EXPLOSION);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord (cu_MSG_BROADCAST, self.origin_x);
	}
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	// if (cu_blasttype == 2)
	if (cu_blasttype == 2.0f)
	{
		// setmodel (self, VR_ModelOr("progs/s_explo2.spr", "progs/s_explod.spr"));
		I (OFS_RETURN) = qc::VR_ModelOr (qstr::progs_s_explo2_spr, qstr::progs_s_explod_spr).id ();
		bi::setmodel (self, Str (QI (F (OFS_RETURN))));
		// else
		// setmodel (self, "progs/s_explod.spr");
	}
	else
	{
		bi::setmodel (self, qstr::progs_s_explod_spr);
		// self.movetype = cu_MOVETYPE_NONE;
	}
	self.set (&qfields::movetype, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// cu_s_explode1 ();
	qc::cu_s_explode1 ();
	// }
}

// copper/cu_fx.qc:69
void cu_BecomeExplosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BecomeExplosion);
	// void() cu_BecomeExplosion = { cu_BecomeBlast(0); }
	qc::cu_BecomeBlast (self, 0.0f);
}

// copper/cu_fx.qc:70
void cu_BecomeTarExplosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BecomeTarExplosion);
	// void() cu_BecomeTarExplosion = { cu_BecomeBlast(1); }
	qc::cu_BecomeBlast (self, 1.0f);
}

// copper/cu_fx.qc:71
void cu_BecomeWeakExplosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BecomeWeakExplosion);
	// void() cu_BecomeWeakExplosion = { cu_BecomeBlast(2); }
	qc::cu_BecomeBlast (self, 2.0f);
}

// copper/cu_fx.qc:74
void cu_fx_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fx_explode);
	// cu_kaboom(self.origin, 0, self, 0);
	qc::cu_kaboom (E (G->self)->origin, 0.0f, G->self, 0.0f);
	// }
}

// copper/cu_fx.qc:86
Ent cu_kaboom (glm::vec3 cu_org, float cu_damg, Ent cu_parent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_kaboom);
	int cu_boom;
	// cu_boom = spawn();
	cu_boom = bi::spawn ().ofs ();
	// setorigin(cu_boom, cu_org);
	bi::setorigin (Ent (cu_boom), cu_org);
	// cu_boom.nextthink = time;
	Ent (cu_boom).set (&qfields::nextthink, G->time);
	// cu_boom.think = cu_BecomeExplosion;
	Ent (cu_boom).set (&qfields::think, G->cu_BecomeExplosion);
	// if (cu_damg > 0) cu_T_RadiusDamage (cu_boom, cu_parent, cu_damg, cu_boom, cu_DMGTYPE_EXPLOSION);
	if (cu_damg > 0.0f)
	{
		qc::cu_T_RadiusDamage (Ent (cu_boom), cu_parent, cu_damg, Ent (cu_boom), G->TRUE_);
	}
	// return cu_boom;
	return Ent (cu_boom);
}

// copper/cu_fx.qc:104
void cu_fx_trail (glm::vec3 cu_a, glm::vec3 cu_b, float cu_color)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fx_trail);
	float cu_i, cu_maxd;
	glm::vec3 cu_dir;
	// cu_maxd = floor(vlen(cu_b-cu_a));
	cu_maxd = qbi::floor (qbi::vlen (cu_b - cu_a));
	// cu_dir = normalize(cu_b-cu_a);
	cu_dir = qbi::normalize (cu_b - cu_a);
	// for (cu_i=0; cu_i<cu_maxd; cu_i+=8)
	cu_i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(cu_i < cu_maxd))
			break;
		// particle(cu_a + cu_dir * cu_i, cu_dir, cu_color, 2);
		bi::particle (cu_a + (cu_dir * cu_i), cu_dir, cu_color, 2.0f);
		cu_i = cu_i + 8.0f;
	}
	// }
}

// copper/cu_fx.qc:115
void cu_fx_ring (glm::vec3 cu_c, float cu_r, float cu_color)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fx_ring);
	float cu_segments, cu_ang, cu_i;
	glm::vec3 cu_a, cu_b;
	// cu_segments = ceil(cu_sqrt(2 * cu_r));
	cu_segments = qbi::ceil (qc::cu_sqrt (2.0f * cu_r));
	// for (cu_i=0; cu_i<cu_segments; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(cu_i < cu_segments))
			break;
		// cu_ang = (360.0/cu_segments) * cu_i;
		cu_ang = (360.0f / cu_segments) * cu_i;
		// makevectors('0 1 0' * cu_ang);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * cu_ang);
		// cu_a = v_forward * cu_r + cu_c;
		cu_a = (G->v_forward * cu_r) + cu_c;
		// cu_ang = (360.0/cu_segments) * (cu_i + 1);
		cu_ang = (360.0f / cu_segments) * (cu_i + 1.0f);
		// makevectors('0 1 0' * cu_ang);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * cu_ang);
		// cu_b = v_forward * cu_r + cu_c;
		cu_b = (G->v_forward * cu_r) + cu_c;
		// cu_fx_trail(cu_a,cu_b,cu_color);
		qc::cu_fx_trail (cu_a, cu_b, cu_color);
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
}

// copper/cu_fx.qc:141
float cu_particlefield_should_sleep (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_particlefield_should_sleep);
	int cu_client;
	// if (self.distance <= 0) return cu_FALSE;
	if (self->distance <= 0.0f)
	{
		return 0.0f;
	}
	// if (cu_clients > 4) return cu_FALSE; // probably dropping tons of particles anyway, don't bother
	if (G->cu_clients > 4.0f)
	{
		return 0.0f;
	}
	// entity cu_client = nextent(world);
	cu_client = bi::nextent (G->world).ofs ();
	// while (cu_client.classname == "player")
	for (;;)
	{
		frame.loop ();
		if (!QCPP_SEQ (E (cu_client)->classname, qstr::player))
			break;
		// if (vlen(cu_BoundsCenter(self.cu_buddy) - cu_client.origin) < self.distance)
		QSETV (OFS_RETURN, qc::cu_BoundsCenter (self->cu_buddy));
		if (qbi::vlen (QV (OFS_RETURN) - E (cu_client)->origin) < self->distance)
		{
			// return cu_FALSE;
			return 0.0f;
		}
		// cu_client = nextent(cu_client);
		cu_client = bi::nextent (Ent (cu_client)).ofs ();
	}
	// }
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_fx.qc:158
glm::vec3 cu_particlefield_dir (Ent self, glm::vec3 cu_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_particlefield_dir);
	glm::vec3 cu_dir, v0;
	// cu_dir = self.movedir;
	cu_dir = self->movedir;
	// if (self.spawnflags & cu_PFIELD_INWARD) // in
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// cu_dir -= cu_org * vlen(self.movedir);
		v0 = cu_org * qbi::vlen (self->movedir);
		cu_dir = cu_dir - v0;
		// return cu_dir;
		return cu_dir;
	}
	// else if (self.spawnflags & cu_PFIELD_OUTWARD) // out
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// cu_dir += cu_org * vlen(self.movedir);
		v0 = cu_org * qbi::vlen (self->movedir);
		cu_dir = cu_dir + v0;
	}
	// return cu_dir;
	return cu_dir;
}

// copper/cu_fx.qc:173
void cu_particlefield_sweep (Ent self, float cu_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_particlefield_sweep);
	float cu_d, cu_t, z, cu_frac, t6;
	glm::vec3 cu_plane, cu_porg, v0;
	// cu_plane = normalize(self.pos1);
	cu_plane = qbi::normalize (self->pos1);
	// cu_d = cu_vabs(cu_plane) * self.dest * 2; // total distance
	QSETV (OFS_RETURN, qc::cu_vabs (cu_plane));
	cu_d = qdot (QV (OFS_RETURN), self->dest) * 2.0f;
	// cu_t = time - self.cu_attack_finished;
	cu_t = G->time - self->cu_attack_finished;
	// cu_frac = cu_t / (cu_d / vlen(self.pos1));
	t6 = cu_d / qbi::vlen (self->pos1);
	cu_frac = cu_t / t6;
	// if (cu_frac > 1)
	if (cu_frac > 1.0f)
	{
		// if (self.spawnflags & cu_PFIELD_BURST)
		if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.state = 0;
			self.set (&qfields::state, 0.0f);
			// self.cu_buddy = world;
			self.set (&qfields::cu_buddy, G->world);
			// return; // done with a loop
			return;
		}
		// cu_frac = 0;
		cu_frac = 0.0f;
		// self.cu_attack_finished = time;
		self.set (&qfields::cu_attack_finished, G->time);
	}
	// if (cu_particlefield_should_sleep()) return;
	t6 = qc::cu_particlefield_should_sleep (self) != 0.0f;
	if (QI (t6))
	{
		return;
	}
	// z = cu_d * (cu_frac - 0.5);
	z = cu_d * (cu_frac - 0.5f);
	// while (cu_num > 0)
	for (;;)
	{
		frame.loop ();
		if (!(cu_num > 0.0f))
			break;
		// cu_num -= 1;
		cu_num = cu_num - 1.0f;
		// cu_porg_x = cu_crandom() * self.dest_x;
		F (OFS_RETURN) = qc::cu_crandom ();
		cu_porg.x = F (OFS_RETURN) * self->dest.x;
		// cu_porg_y = cu_crandom() * self.dest_y;
		F (OFS_RETURN) = qc::cu_crandom ();
		cu_porg.y = F (OFS_RETURN) * self->dest.y;
		// cu_porg_z = (z - cu_plane_x * cu_porg_x - cu_plane_y * cu_porg_y) / cu_plane_z;
		cu_porg.z = ((z - (cu_plane.x * cu_porg.x)) - (cu_plane.y * cu_porg.y)) / cu_plane.z;
		// if (fabs(cu_porg_z) > self.dest_z)
		if (qbi::fabs (cu_porg.z) > self->dest.z)
		{
			// continue; // reject outside bounds
			continue;
		}
		// if (self.worldtype == 0) // sweeping down x
		if (self->worldtype == 0.0f)
		{
			// cu_porg = cu_Vector(cu_porg_z, cu_porg_x, cu_porg_y);
			cu_porg = qc::cu_Vector (cu_porg.z, cu_porg.x, cu_porg.y);
			// else if (self.worldtype == 1) // sweeping down y
		}
		else if (self->worldtype == 1.0f)
		{
			// cu_porg = cu_Vector(cu_porg_x, cu_porg_z, cu_porg_y);
			cu_porg = qc::cu_Vector (cu_porg.x, cu_porg.z, cu_porg.y);
		}
		// particle (cu_porg + cu_BoundsCenter(self.cu_buddy), cu_particlefield_dir(cu_porg), self.health, self.speed2);
		v0 = cu_porg + qc::cu_BoundsCenter (self->cu_buddy);
		QSETV (OFS_RETURN, qc::cu_particlefield_dir (self, cu_porg));
		bi::particle (v0, QV (OFS_RETURN), self->health, self->speed2);
	}
	// }
	// }
}

// copper/cu_fx.qc:237
void cu_particlefield_burst (Ent self, float cu_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_particlefield_burst);
	float t0, t1;
	glm::vec3 cu_org, cu_org2, v0;
	// if (cu_particlefield_should_sleep()) return;
	t0 = qc::cu_particlefield_should_sleep (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// while (cu_num > 0)
	for (;;)
	{
		frame.loop ();
		if (!(cu_num > 0.0f))
			break;
		// cu_num -= 1;
		cu_num = cu_num - 1.0f;
		// cu_org = cu_Vector(cu_crandom(), cu_crandom(), cu_crandom());
		t0 = qc::cu_crandom ();
		t1 = qc::cu_crandom ();
		cu_org = qc::cu_Vector (t0, t1, qc::cu_crandom ());
		// cu_org2 = cu_vec_scale(cu_org, self.size);
		cu_org2 = qc::cu_vec_scale (cu_org, self->size);
		// particle (cu_org2 + cu_BoundsCenter(self.cu_buddy), cu_particlefield_dir(cu_org), self.health, self.speed2);
		v0 = cu_org2 + qc::cu_BoundsCenter (self->cu_buddy);
		QSETV (OFS_RETURN, qc::cu_particlefield_dir (self, cu_org));
		bi::particle (v0, QV (OFS_RETURN), self->health, self->speed2);
	}
	// }
	// }
}

// copper/cu_fx.qc:252
void cu_particlefield_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_particlefield_think);
	float cu_accum, t0;
	// if (self.cu_finaldest == cu_VEC_ORIGIN)
	if (qveq (self->cu_finaldest, G->VEC_ORIGIN_))
	{
		// self.cu_cnt += self.speed * self.wait;
		t0 = self->speed * self->wait;
		t0 = self->cu_cnt + t0;
		self.set (&qfields::cu_cnt, t0);
		// cu_accum = floor(self.cu_cnt);
		cu_accum = qbi::floor (self->cu_cnt);
		// if (cu_accum > 0)
		if (cu_accum > 0.0f)
		{
			// cu_particlefield_burst(cu_accum);
			qc::cu_particlefield_burst (self, cu_accum);
			// self.cu_cnt -= cu_accum;
			self.set (&qfields::cu_cnt, self->cu_cnt - cu_accum);
		}
		// else
		// cu_particlefield_sweep(self.speed);
	}
	else
	{
		qc::cu_particlefield_sweep (self, self->speed);
		// if (self.state)
	}
	if (self->state != 0.0f)
	{
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
	}
	// }
}

// copper/cu_fx.qc:274
void cu_particlefield_get_spot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_particlefield_get_spot);
	// if (self.cu_buddy) return;
	if (self->cu_buddy)
	{
		return;
	}
	// if (self.target == cu_string_null)
	if (QCPP_SEQ (self->target, G->cu_string_null))
	{
		// self.cu_buddy = self;
		self.set (&qfields::cu_buddy, self);
		// }
		return;
	}
	// self.cu_buddy = find(world, targetname, self.target);
	self.set (&qfields::cu_buddy, bi::find (G->world, fld::targetname, self->target));
	// if (!self.cu_buddy) self.cu_buddy = self;
	if (!self->cu_buddy)
	{
		self.set (&qfields::cu_buddy, self);
	}
	// }
}

// copper/cu_fx.qc:289
void cu_particlefield_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_particlefield_use);
	// if (self.spawnflags & cu_PFIELD_BURST)
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// cu_particlefield_get_spot();
		qc::cu_particlefield_get_spot (self);
		// if (self.cu_finaldest == cu_VEC_ORIGIN)
		if (qveq (self->cu_finaldest, G->VEC_ORIGIN_))
		{
			// cu_particlefield_burst(self.speed);
			qc::cu_particlefield_burst (self, self->speed);
			// self.cu_buddy = world;
			self.set (&qfields::cu_buddy, G->world);
			// return;
			return;
		}
		// self.cu_attack_finished = time;
		self.set (&qfields::cu_attack_finished, G->time);
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// cu_particlefield_sweep(self.speed);
		qc::cu_particlefield_sweep (self, self->speed);
		// return;
		return;
	}
	// self.state = !self.state;
	self.set (&qfields::state, !self->state);
	// if (self.state)
	if (self->state != 0.0f)
	{
		// cu_particlefield_get_spot();
		qc::cu_particlefield_get_spot (self);
		// self.cu_cnt = 0;
		self.set (&qfields::cu_cnt, 0.0f);
		// self.think = cu_particlefield_think;
		self.set (&qfields::think, G->cu_particlefield_think);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// }
		return;
	}
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// self.cu_buddy = world;
	self.set (&qfields::cu_buddy, G->world);
	// }
}

/*cu:QUAKED misc_particlefield_box (0 .6 1) (-8 -8 -8) (8 8 8) START_ON INWARD OUTWARD BURST
Makes dots appear continuously within its bounds. Trigger to toggle on or off. 

"size" dimensions of sparkly zone
"speed" number of clumps per second, default 10
"speed2" number of dots per clump, default 16
"health" color index (0-255). quake will use every color in the row (each row is 16 colors)
"movedir" give particles a velocity
"velocity" add a sweep effect - vector specifies direction and speed
"wait" dot interval, default 0.1
"distance" don't make dots if all players are farther away than this. 0 = always dots.

Flags:
INWARD		particles are sucked toward origin. additive with movedir.
OUTWARD		particles are blown out from origin. additive with movedir.
BURST		spew one second's worth of particles in one shot when triggered rather than toggling on/off

Color Reference:
0-15 grey (higher = lighter)
16-31 dirt brown (higher = lighter)
32-47 sky blue (higher = lighter)
48-63 grass green (higher = lighter)
64-79 red (higher = lighter)
80-95 green/orange (higher = lighter)
96-111 copper/gold (higher = lighter)
112-127 flesh tone (higher = lighter)
128-143 pale purple (higher = darker)
144-159 reddish purple (higher = darker)
160-175 pale beige (higher = darker)
176-191 turquoise (higher = darker)
192-207 yellow (higher = darker)
208-223 deep blue (higher = darker)
224-239 fire/lava (higher = lighter)
240-255 fullbright mess
*/
// copper/cu_fx.qc:418
void cu_misc_particlefield_box (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_particlefield_box);
	float x, y, z, t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.think = cu_particlefield_think;
	self.set (&qfields::think, G->cu_particlefield_think);
	// self.use = cu_particlefield_use;
	self.set (&qfields::use, G->cu_particlefield_use);
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 10;
		self.set (&qfields::speed, 10.0f);
	}
	// if (!self.speed2)
	if (!QI (self->speed2))
	{
		// self.speed2 = 16;
		self.set (&qfields::speed2, 16.0f);
	}
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 0.1;
		self.set (&qfields::wait, 0.100000001f);
	}
	// if (self.size == '0 0 0')
	if (qveq (self->size, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// if (self.mangle != '0 0 0')
		if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// self.size = self.mangle;
			self.set (&qfields::size, self->mangle);
			// else
			// self.size = '64 64 64';
		}
		else
		{
			self.set (&qfields::size, glm::vec3 (64.0f, 64.0f, 64.0f));
			// setsize(self, -self.size * 0.5, self.size * 0.5); // set all values so we can see the field with r_showbboxes
		}
	}
	bi::setsize (self, (glm::vec3 (0.0f, 0.0f, 0.0f) - self->size) * 0.5f, self->size * 0.5f);
	// self.size = self.size * 0.5;
	self.set (&qfields::size, self->size * 0.5f);
	// self.cu_finaldest = self.velocity;
	self.set (&qfields::cu_finaldest, self->velocity);
	// if (self.cu_finaldest != cu_VEC_ORIGIN)
	if (qvne (self->cu_finaldest, G->VEC_ORIGIN_))
	{
		// self.velocity = cu_VEC_ORIGIN;
		self.set (&qfields::velocity, G->VEC_ORIGIN_);
		// x = fabs(self.cu_finaldest_x);
		x = qbi::fabs (self->cu_finaldest.x);
		// y = fabs(self.cu_finaldest_y);
		y = qbi::fabs (self->cu_finaldest.y);
		// z = fabs(self.cu_finaldest_z);
		z = qbi::fabs (self->cu_finaldest.z);
		// if (z < y || z < x)
		if ((z < y) || (z < x))
		{
			// if (y < x)
			if (y < x)
			{
				// self.worldtype = 0;
				self.set (&qfields::worldtype, 0.0f);
				// self.dest = cu_Vector(self.size_y, self.size_z, self.size_x);
				self.set (&qfields::dest, qc::cu_Vector (self->size.y, self->size.z, self->size.x));
				// self.pos1 = cu_Vector(self.cu_finaldest_y, self.cu_finaldest_z, self.cu_finaldest_x);
				self.set (&qfields::pos1, qc::cu_Vector (self->cu_finaldest.y, self->cu_finaldest.z, self->cu_finaldest.x));
				// else
				// self.worldtype = 1;
			}
			else
			{
				self.set (&qfields::worldtype, 1.0f);
				// self.dest = cu_Vector(self.size_x, self.size_z, self.size_y);
				self.set (&qfields::dest, qc::cu_Vector (self->size.x, self->size.z, self->size.y));
				// self.pos1 = cu_Vector(self.cu_finaldest_x, self.cu_finaldest_z, self.cu_finaldest_y);
				self.set (&qfields::pos1, qc::cu_Vector (self->cu_finaldest.x, self->cu_finaldest.z, self->cu_finaldest.y));
				// else
				// self.worldtype = 2;
			}
		}
		else
		{
			self.set (&qfields::worldtype, 2.0f);
			// self.dest = self.size;
			self.set (&qfields::dest, self->size);
			// self.pos1 = self.cu_finaldest;
			self.set (&qfields::pos1, self->cu_finaldest);
			// if (self.spawnflags & cu_PFIELD_START_ON)
		}
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.think = cu_particlefield_use;
		self.set (&qfields::think, G->cu_particlefield_use);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
	}
	// if ((self.spawnflags & (cu_PFIELD_INWARD | cu_PFIELD_OUTWARD)) == (cu_PFIELD_INWARD | cu_PFIELD_OUTWARD))
	if ((float)((int)self->spawnflags & (int)6.0f) == 6.0f)
	{
		// self.spawnflags -= 6;
		self.set (&qfields::spawnflags, self->spawnflags - 6.0f);
	}
	// self.cu_cnt = 0;
	self.set (&qfields::cu_cnt, 0.0f);
	// }
}

/*cu:QUAKED misc_particlefield (0 .6 1) ? START_ON INWARD OUTWARD BURST
Makes dots appear continuously within its bounds. Trigger to toggle on or off. 

"speed" number of clumps per second
"speed2" number of dots per clump
"health" color index (0-255). quake will use every color in the row (each row is 16 colors)
"movedir" give particles a velocity
"distance" don't make dots if all players are farther away than this. 0 = always dots.

Flags:
INWARD		particles are sucked toward origin. additive with movedir.
OUTWARD		particles are blown out from origin. additive with movedir.
BURST		spew one second's worth of particles in one shot when triggered rather than toggling on/off

Color Reference:
0-15 grey (higher = lighter)
16-31 dirt brown (higher = lighter)
32-47 sky blue (higher = lighter)
48-63 grass green (higher = lighter)
64-79 red (higher = lighter)
80-95 green/orange (higher = lighter)
96-111 copper/gold (higher = lighter)
112-127 flesh tone (higher = lighter)
128-143 pale purple (higher = darker)
144-159 reddish purple (higher = darker)
160-175 pale beige (higher = darker)
176-191 turquoise (higher = darker)
192-207 yellow (higher = darker)
208-223 deep blue (higher = darker)
224-239 fire/lava (higher = lighter)
240-255 fullbright mess
*/
// copper/cu_fx.qc:519
void cu_misc_particlefield (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_particlefield);
	// setmodel(self,self.model);
	bi::setmodel (self, self->model);
	// setorigin(self,(self.absmin + self.absmax) * 0.5);
	bi::setorigin (self, (self->absmin + self->absmax) * 0.5f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = cu_string_null;
	self.set (&qfields::model, G->cu_string_null);
	// self.mins = self.maxs = cu_VEC_ORIGIN;
	self.set (&qfields::maxs, G->VEC_ORIGIN_);
	self.set (&qfields::mins, G->VEC_ORIGIN_);
	// cu_misc_particlefield_box();
	qc::cu_misc_particlefield_box (self);
	// }
}

// copper/cu_fx.qc:533
void cu_screenshake_go (Ent cu_targ, float cu_mag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_screenshake_go);
	float t0, t1;
	glm::vec3 cu_kick;
	// if (cu_intermission)
	if (G->cu_intermission != 0.0f)
	{
		// cu_kick = cu_Vector(cu_crandom(),cu_crandom(),cu_crandom());
		t0 = qc::cu_crandom ();
		t1 = qc::cu_crandom ();
		cu_kick = qc::cu_Vector (t0, t1, qc::cu_crandom ());
		// cu_kick *= cu_clamp(cu_mag,1,4); // don't let vp wander too far, it might clip
		cu_kick = cu_kick * qc::cu_clamp (cu_mag, 1.0f, 4.0f);
		// setorigin(cu_targ, cu_targ.goalentity.origin + cu_kick); // goalentity = current info_intermission
		bi::setorigin (cu_targ, E (E (cu_targ)->goalentity)->origin + cu_kick);
		// if (cu_mag >= 1)
		if (cu_mag >= 1.0f)
		{
			// cu_kick_z = cu_crandom() * cu_mag;
			cu_kick.z = qc::cu_crandom () * cu_mag;
			// cu_mag *= 0.5;
			cu_mag = cu_mag * 0.5f;
			// cu_kick_x = cu_crandom() * cu_mag;
			cu_kick.x = qc::cu_crandom () * cu_mag;
			// cu_kick_y = cu_crandom() * cu_mag;
			cu_kick.y = qc::cu_crandom () * cu_mag;
			// cu_targ.angles = cu_targ.mangle + cu_kick;
			cu_targ.set (&qfields::angles, E (cu_targ)->mangle + cu_kick);
			// cu_targ.fixangle = 1;
			cu_targ.set (&qfields::fixangle, 1.0f);
		}
		// return;
		return;
	}
	// cu_mag += 0.4;
	cu_mag = cu_mag + 0.400000006f;
	// if (cu_mag > 0.2)
	if (cu_mag > 0.200000003f)
	{
		// cu_targ.punchangle_x = cu_crandom() * cu_mag;
		t0 = qc::cu_crandom () * cu_mag;
		QSETF (cu_targ, fld::punchangle_x, 813512, t0);
		// cu_targ.punchangle_y = cu_crandom() * cu_mag;
		t0 = qc::cu_crandom () * cu_mag;
		QSETF (cu_targ, fld::punchangle_y, 813516, t0);
	}
	// if (cu_mag > 0.1)
	if (cu_mag > 0.100000001f)
	{
		// cu_targ.punchangle_z = cu_crandom() * cu_mag * 2;
		t0 = qc::cu_crandom () * cu_mag;
		QSETF (cu_targ, fld::punchangle_z, 813523, t0 * 2.0f);
	}
	// if (cu_targ.health > 0) // view_ofs_z == 0 is a byword for 'dead' elsewhere :/
	if (E (cu_targ)->health > 0.0f)
	{
		// cu_targ.view_ofs_z = cu_crandom() * cu_clamp(cu_mag * 2, 0, 4) + 22;
		t0 = qc::cu_crandom ();
		t0 = t0 * qc::cu_clamp (cu_mag * 2.0f, 0.0f, 4.0f);
		QSETF (cu_targ, fld::view_ofs_z, 813536, t0 + 22.0f);
	}
	// }
}

// copper/cu_fx.qc:579
void cu_screenshake_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_screenshake_think);
	float cu_mag, cu_dmag, t0;
	int cu_t;
	// if (time > self.cu_pain_finished)
	if (G->time > self->cu_pain_finished)
	{
		// cu_t = nextent(world);
		cu_t = bi::nextent (G->world).ofs ();
		// while (cu_t.classname == "player")
		for (;;)
		{
			frame.loop ();
			if (!QCPP_SEQ (E (cu_t)->classname, qstr::player))
				break;
			// cu_t.v_angle_z = 0; // unroll
			QSETF (cu_t, fld::v_angle_z, 813548, 0.0f);
			// if (cu_intermission || cu_t.health <= 0)
			t0 = G->cu_intermission != 0.0f;
			if (!QI (t0))
			{
				t0 = E (cu_t)->health <= 0.0f;
			}
			if (G->cu_intermission || t0)
			{
				// cu_t.view_ofs_z = 0;
				QSETF (cu_t, fld::view_ofs_z, 813556, 0.0f);
				// else
				// cu_t.view_ofs_z = 22;
			}
			else
			{
				QSETF (cu_t, fld::view_ofs_z, 813559, 22.0f);
				// cu_t = nextent(cu_t);
			}
			cu_t = bi::nextent (Ent (cu_t)).ofs ();
		}
		// }
		// self.state = 0;
		self.set (&qfields::state, 0.0f);
		// return;
		return;
	}
	// if (time < self.cu_super_time + self.delay)
	if (G->time < (self->cu_super_time + self->delay))
	{
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
		// cu_mag = 1 - ((self.cu_super_time + self.delay) - time) / self.delay;
		t0 = (self->cu_super_time + self->delay) - G->time;
		cu_mag = 1.0f - (t0 / self->delay);
		// else if (time < self.cu_super_time + self.delay + self.cu_length)
	}
	else
	{
		t0 = self->cu_super_time + self->delay;
		if (G->time < (t0 + self->cu_length))
		{
			// self.state = 2;
			self.set (&qfields::state, 2.0f);
			// cu_mag = 1;
			cu_mag = 1.0f;
			// else if (time < self.cu_pain_finished)
		}
		else if (G->time < self->cu_pain_finished)
		{
			// cu_mag = (self.cu_pain_finished - time) / self.wait;
			cu_mag = (self->cu_pain_finished - G->time) / self->wait;
			// self.state = 3;
			self.set (&qfields::state, 3.0f);
			// else cu_mag = 0;
		}
		else
		{
			cu_mag = 0.0f;
			// cu_mag *= cu_mag; // power of 2 falloff seems smoother than linear
		}
	}
	cu_mag = cu_mag * cu_mag;
	// cu_t = nextent(world);
	cu_t = bi::nextent (G->world).ofs ();
	// while (cu_t.classname == "player")
	for (;;)
	{
		frame.loop ();
		if (!QCPP_SEQ (E (cu_t)->classname, qstr::player))
			break;
		// cu_dmag = 1;
		cu_dmag = 1.0f;
		// if (self.distance)
		if (self->distance != 0.0f)
		{
			// cu_dmag = cu_max(0, 1 - (vlen(self.origin - cu_t.origin) / self.distance));
			cu_dmag = qc::cu_max (0.0f, 1.0f - (qbi::vlen (self->origin - E (cu_t)->origin) / self->distance));
		}
		// if (cu_dmag > 0)
		if (cu_dmag > 0.0f)
		{
			// cu_screenshake_go(cu_t, self.cu_strength * cu_mag * cu_dmag * cu_dmag);
			qc::cu_screenshake_go (Ent (cu_t), ((self->cu_strength * cu_mag) * cu_dmag) * cu_dmag);
		}
		// cu_t = nextent(cu_t);
		cu_t = bi::nextent (Ent (cu_t)).ofs ();
	}
	// }
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// copper/cu_fx.qc:633
void cu_screenshake_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_screenshake_use);
	float t0;
	// self.cu_pain_finished = time + self.wait + self.delay + self.cu_length;
	t0 = (G->time + self->wait) + self->delay;
	t0 = t0 + self->cu_length;
	self.set (&qfields::cu_pain_finished, t0);
	// self.cu_super_time = time;
	self.set (&qfields::cu_super_time, G->time);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// self.think = cu_screenshake_think;
	self.set (&qfields::think, G->cu_screenshake_think);
	// }
}

/*cu:QUAKED target_screenshake (0 .5 .8) (-8 -8 -8) (8 8 8)
Shakes the screen. Jostles the view of all clients, but doesn't physically move their bounding boxes or apply velocities.
Keys
"length" Duration of full intensity quake. -1 will last literally forever.
"delay" Time to ramp up quake intensity from 0
"wait" Time to ramp down quake intensity to 0. Total quake duration is length + delay + wait.
"strength" Intensity of quake. 1 is a hearty rumble, 10 is spasmodic bordering on hilarious.
"distance" Fade the intensity to 0 at this distance from the entity. Default is 0 (global).
*/
// copper/cu_fx.qc:663
void cu_target_screenshake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_screenshake);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.wait = cu_max(0, self.wait);
	self.set (&qfields::wait, qc::cu_max (0.0f, self->wait));
	// self.delay = cu_max(0, self.delay);
	self.set (&qfields::delay, qc::cu_max (0.0f, self->delay));
	// self.cu_length = cu_max(0, self.cu_length);
	self.set (&qfields::cu_length, qc::cu_max (0.0f, self->cu_length));
	// self.distance = cu_max(0, self.distance);
	self.set (&qfields::distance, qc::cu_max (0.0f, self->distance));
	// if (!self.delay && !self.cu_length && !self.wait)
	t0 = !self->delay;
	if (QI (t0))
	{
		t1 = !self->cu_length;
	}
	if ((t0 && t1) && !self->wait)
	{
		// dprint("misc_screenshake will last 0 seconds\n");
		bi::dprint (qstr::misc_screenshake_will_last_0_seconds);
	}
	// if (!self.cu_strength)
	if (!QI (self->cu_strength))
	{
		// if (self.volume)
		if (self->volume != 0.0f)
		{
			// dprint("\bwarning:\b convert target_screenshake to .strength please");
			bi::dprint (qstr::convert_target_screenshake_to_strength);
		}
		// self.cu_strength = 1;
		self.set (&qfields::cu_strength, 1.0f);
	}
	// self.use = cu_screenshake_use;
	self.set (&qfields::use, G->cu_screenshake_use);
	// }
}

// copper/cu_fx.qc:685
void cu_screenshake_oneshot (float cu_attack, float cu_sustain, float cu_release, float cu_str)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_screenshake_oneshot);
	int cu_shake;
	// cu_shake = spawn();
	cu_shake = bi::spawn ().ofs ();
	// cu_shake.delay = cu_attack;
	Ent (cu_shake).set (&qfields::delay, cu_attack);
	// cu_shake.cu_length = cu_sustain;
	Ent (cu_shake).set (&qfields::cu_length, cu_sustain);
	// cu_shake.wait = cu_release;
	Ent (cu_shake).set (&qfields::wait, cu_release);
	// cu_shake.cu_strength = cu_str;
	Ent (cu_shake).set (&qfields::cu_strength, cu_str);
	// cu_oself = self;
	// self = cu_shake;
	const SelfScope selfScope {Ent (cu_shake)};
	// cu_target_screenshake();
	qc::cu_target_screenshake (game::self ());
	// cu_screenshake_use();
	qc::cu_screenshake_use (game::self ());
	// self = cu_oself;
	// }
}

// copper/cu_fx.qc:707
void cu_target_explosion_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_explosion_go);
	// if (self.dmg) cu_T_RadiusDamage (self, self.enemy, self.dmg, self, cu_DMGTYPE_EXPLOSION);
	if (E (G->self)->dmg != 0.0f)
	{
		qc::cu_T_RadiusDamage (G->self, Ent (QI (E (G->self)->enemy.bits ())), E (G->self)->dmg, G->self, G->TRUE_);
	}
	// if (self.spawnflags & 1)
	if ((float)((int)E (G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "blob/death1.wav", 1, cu_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::blob_death1_wav, 1.0f, G->TRUE_);
		// cu_BecomeBlast(1);
		qc::cu_BecomeBlast (game::self (), 1.0f);
		// }
		return;
	}
	// else if (self.spawnflags & 2)
	if ((float)((int)E (G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_BecomeBlast(2);
		qc::cu_BecomeBlast (game::self (), 2.0f);
		// }
		return;
	}
	// cu_BecomeBlast(0);
	qc::cu_BecomeBlast (game::self (), 0.0f);
	// }
}

// copper/cu_fx.qc:722
void cu_target_explosion_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_explosion_use);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_i, cu_tnext;
	int cu_bewm, t0;
	glm::vec3 cu_offset = QV (77445); // (read before written on a path: the VM's slot)
	// self.enemy = cu_SUB_PlayerizeActivator();
	self.set (&qfields::enemy, qc::cu_SUB_PlayerizeActivator ());
	// cu_playercount_convert(count);
	qc::cu_playercount_convert (self, fld::count);
	// if (self.count == 1 && self.delay == 0 && self.cu_rand == 0)
	t0 = QI (self->count == 1.0f);
	if (t0)
	{
		t1 = self->delay == 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = self->healamount == 0.0f;
	}
	if (QF (t0) && t1)
	{
		// cu_bewm = spawn();
		cu_bewm = bi::spawn ().ofs ();
		// if (self.size != cu_VEC_ORIGIN)
		if (qvne (self->size, G->VEC_ORIGIN_))
		{
			// cu_offset = cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
			F (OFS_RETURN) = qbi::random ();
			t0 = QI (F (OFS_RETURN) * self->size.x);
			F (OFS_RETURN) = qbi::random ();
			t1 = F (OFS_RETURN) * self->size.y;
			F (OFS_RETURN) = qbi::random ();
			QSETV (OFS_RETURN, qc::cu_Vector (QF (t0), t1, F (OFS_RETURN) * self->size.z));
			cu_offset = QV (OFS_RETURN) - (self->size * 0.5f);
		}
		// setorigin(cu_bewm, self.origin + cu_offset);
		bi::setorigin (Ent (cu_bewm), self->origin + cu_offset);
		// cu_bewm.think = cu_target_explosion_go;
		Ent (cu_bewm).set (&qfields::think, G->cu_target_explosion_go);
		// cu_bewm.enemy = self.enemy;
		Ent (cu_bewm).set (&qfields::enemy, self->enemy);
		// cu_bewm.spawnflags = self.spawnflags;
		Ent (cu_bewm).set (&qfields::spawnflags, self->spawnflags);
		// cu_bewm.nextthink = time;
		Ent (cu_bewm).set (&qfields::nextthink, G->time);
		// cu_bewm.dmg = self.dmg;
		Ent (cu_bewm).set (&qfields::dmg, self->dmg);
		// cu_bewm.deathtype = self.deathtype;
		Ent (cu_bewm).set (&qfields::deathtype, self->deathtype);
		// return;
		return;
	}
	// cu_tnext = self.delay + self.cu_rand * random();
	t0 = QI (self->delay);
	t1 = self->healamount;
	t1 = t1 * qbi::random ();
	cu_tnext = QF (t0) + t1;
	// for (cu_i = 0; cu_i < self.count; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(cu_i < self->count))
			break;
		// cu_bewm = spawn();
		cu_bewm = bi::spawn ().ofs ();
		// if (self.size != cu_VEC_ORIGIN)
		if (qvne (self->size, G->VEC_ORIGIN_))
		{
			// cu_offset = cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
			F (OFS_RETURN) = qbi::random ();
			t0 = QI (F (OFS_RETURN) * self->size.x);
			F (OFS_RETURN) = qbi::random ();
			t1 = F (OFS_RETURN) * self->size.y;
			F (OFS_RETURN) = qbi::random ();
			QSETV (OFS_RETURN, qc::cu_Vector (QF (t0), t1, F (OFS_RETURN) * self->size.z));
			cu_offset = QV (OFS_RETURN) - (self->size * 0.5f);
		}
		// setorigin(cu_bewm, self.origin + cu_offset);
		bi::setorigin (Ent (cu_bewm), self->origin + cu_offset);
		// cu_bewm.think = cu_target_explosion_go;
		Ent (cu_bewm).set (&qfields::think, G->cu_target_explosion_go);
		// cu_bewm.enemy = self.enemy;
		Ent (cu_bewm).set (&qfields::enemy, self->enemy);
		// cu_bewm.spawnflags = self.spawnflags;
		Ent (cu_bewm).set (&qfields::spawnflags, self->spawnflags);
		// cu_bewm.nextthink = time + cu_tnext;
		Ent (cu_bewm).set (&qfields::nextthink, G->time + cu_tnext);
		// cu_bewm.dmg = self.dmg;
		Ent (cu_bewm).set (&qfields::dmg, self->dmg);
		// cu_bewm.deathtype = self.deathtype;
		Ent (cu_bewm).set (&qfields::deathtype, self->deathtype);
		// cu_tnext += self.wait + random() * self.cu_rand;
		t0 = QI (self->wait);
		F (OFS_RETURN) = qbi::random ();
		cu_tnext = cu_tnext + (QF (t0) + (F (OFS_RETURN) * self->healamount));
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
}

/*cu:QUAKED target_explosion (0 .5 .8) (-8 -8 -8) (8 8 8) TARBABY PUFF
Causes explosions, same appearance as a rocket/grenade blast. Set 'TARBABY' for a purple spawn-style explosion or 'PUFF' for the weak anti-shambler-style burst instead.

Keys
"count" number of times to explode after triggering, default 1
"delay" Time to wait before first explode
"wait" Static time to wait between explosions
"rand" Random time to wait before explosions (will sum both)
"dmg" Do splash damage, default 0
"deathtype" death message if the player is killed by your horrible trap
"size" explode somewhere randomly chosen within a box of this size
*/
// copper/cu_fx.qc:791
void cu_target_explosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_explosion);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.count = cu_zeroconvertdefault(self.count, 1);
	self.set (&qfields::count, qc::cu_zeroconvertdefault (self->count, 1.0f));
	// self.use = cu_target_explosion_use;
	self.set (&qfields::use, G->cu_target_explosion_use);
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_precache_sound_safe("blob/death1.wav");
		qc::cu_precache_sound_safe (qstr::blob_death1_wav);
	}
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (self->deathtype, G->cu_string_null))
	{
		// self.deathtype = "joins the smithereens";
		self.set (&qfields::deathtype, qstr::joins_the_smithereens);
	}
	// }
}

// copper/cu_fx.qc:806
void cu_target_telefog_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_telefog_use);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_i, cu_tnext, t0;
	int cu_tfog;
	glm::vec3 cu_offset = QV (77451); // (read before written on a path: the VM's slot)
	// cu_playercount_convert(count);
	qc::cu_playercount_convert (self, fld::count);
	// if (self.count == 1 && self.delay == 0 && self.cu_rand == 0)
	t0 = self->count == 1.0f;
	if (QI (t0))
	{
		t1 = self->delay == 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = self->healamount == 0.0f;
	}
	if (t0 && t1)
	{
		// cu_tfog = spawn();
		cu_tfog = bi::spawn ().ofs ();
		// if (self.size != cu_VEC_ORIGIN)
		if (qvne (self->size, G->VEC_ORIGIN_))
		{
			// cu_offset = cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
			F (OFS_RETURN) = qbi::random ();
			t0 = F (OFS_RETURN) * self->size.x;
			F (OFS_RETURN) = qbi::random ();
			t1 = F (OFS_RETURN) * self->size.y;
			F (OFS_RETURN) = qbi::random ();
			QSETV (OFS_RETURN, qc::cu_Vector (t0, t1, F (OFS_RETURN) * self->size.z));
			cu_offset = QV (OFS_RETURN) - (self->size * 0.5f);
		}
		// setorigin(cu_tfog, self.origin + cu_offset);
		bi::setorigin (Ent (cu_tfog), self->origin + cu_offset);
		// cu_tfog.think = cu_teleport_flasher;
		Ent (cu_tfog).set (&qfields::think, G->cu_teleport_flasher);
		// cu_tfog.nextthink = time;
		Ent (cu_tfog).set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// cu_tnext = self.delay + self.cu_rand * random();
	t0 = self->delay;
	t1 = self->healamount;
	t1 = t1 * qbi::random ();
	cu_tnext = t0 + t1;
	// for (cu_i = 0; cu_i < self.count; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(cu_i < self->count))
			break;
		// cu_tfog = spawn();
		cu_tfog = bi::spawn ().ofs ();
		// if (self.size != cu_VEC_ORIGIN)
		if (qvne (self->size, G->VEC_ORIGIN_))
		{
			// cu_offset = cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
			F (OFS_RETURN) = qbi::random ();
			t0 = F (OFS_RETURN) * self->size.x;
			F (OFS_RETURN) = qbi::random ();
			t1 = F (OFS_RETURN) * self->size.y;
			F (OFS_RETURN) = qbi::random ();
			QSETV (OFS_RETURN, qc::cu_Vector (t0, t1, F (OFS_RETURN) * self->size.z));
			cu_offset = QV (OFS_RETURN) - (self->size * 0.5f);
		}
		// setorigin(cu_tfog, self.origin + cu_offset);
		bi::setorigin (Ent (cu_tfog), self->origin + cu_offset);
		// cu_tfog.think = cu_teleport_flasher;
		Ent (cu_tfog).set (&qfields::think, G->cu_teleport_flasher);
		// cu_tfog.nextthink = time + cu_tnext;
		Ent (cu_tfog).set (&qfields::nextthink, G->time + cu_tnext);
		// cu_tnext += self.wait + self.cu_rand * random();
		t0 = self->wait;
		t1 = self->healamount;
		t1 = t1 * qbi::random ();
		cu_tnext = cu_tnext + (t0 + t1);
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
}

/*cu:QUAKED target_telefog (0 .5 .8) (-8 -8 -8) (8 8 8) 
Causes a flash of teleport fog.

Keys
"count" number of times to flash after triggering, default 1
"delay" Time to wait before first flash
"wait" Static ime to wait between flashes
"rand" Random time to wait before flashes (will sum both)
"size" Flash somewhere randomly chosen within a box of this size
*/
// copper/cu_fx.qc:858
void cu_target_telefog (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_telefog);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.count = cu_zeroconvertdefault(self.count, 1);
	self.set (&qfields::count, qc::cu_zeroconvertdefault (self->count, 1.0f));
	// self.use = cu_target_telefog_use;
	self.set (&qfields::use, G->cu_target_telefog_use);
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// }
}

// copper/cu_fx.qc:873
void cu_bubble_split (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bubble_split);
	float t0;
	int cu_bubble;
	// if (pointcontents(self.origin + '0 0 8') != self.watertype)
	if (bi::pointcontents (self->origin + glm::vec3 (0.0f, 0.0f, 8.0f)) != self->watertype)
	{
		// return;
		return;
	}
	// cu_bubble = cu_bubble_spawn(self.origin);
	cu_bubble = qc::cu_bubble_spawn (self->origin).ofs ();
	// cu_bubble.frame = 1;
	Ent (cu_bubble).set (&qfields::frame, 1.0f);
	// cu_bubble.cu_cnt = floor(9 + random()*4);
	t0 = qbi::random () * 4.0f;
	Ent (cu_bubble).set (&qfields::cu_cnt, qbi::floor (9.0f + t0));
	// cu_bubble.velocity = self.velocity + '0 0 2';
	Ent (cu_bubble).set (&qfields::velocity, self->velocity + glm::vec3 (0.0f, 0.0f, 2.0f));
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// self.cu_cnt = 10;
	self.set (&qfields::cu_cnt, 10.0f);
	// }
}

// copper/cu_fx.qc:887
void cu_bubble_remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bubble_remove);
	// remove(self);
	bi::remove (self);
	// }
}

// copper/cu_fx.qc:892
void cu_bubble_bob (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bubble_bob);
	float cu_rnd1, cu_rnd2, cu_rnd3, t0;
	int t1;
	// if (pointcontents(self.origin + '0 0 8') != self.watertype)
	if (bi::pointcontents (self->origin + glm::vec3 (0.0f, 0.0f, 8.0f)) != self->watertype)
	{
		// cu_SUB_Remove();
		qc::cu_SUB_Remove (self);
		// return;
		return;
	}
	// if (random() < 0.65)
	t0 = qbi::random () < 0.649999976f;
	if (QI (t0))
	{
		// self.cu_cnt = self.cu_cnt + 1;
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
	}
	// if (self.cu_cnt >= 18)
	if (self->cu_cnt >= 18.0f)
	{
		// remove(self);
		bi::remove (self);
	}
	// if (self.cu_cnt == 8)
	if (self->cu_cnt == 8.0f)
	{
		// cu_bubble_split();
		qc::cu_bubble_split (self);
	}
	// cu_rnd1 = self.velocity_x + cu_crandom() * 20;
	t0 = self->velocity.x;
	t1 = QI (qc::cu_crandom () * 20.0f);
	cu_rnd1 = t0 + QF (t1);
	// cu_rnd2 = self.velocity_y + cu_crandom() * 20;
	t0 = self->velocity.y;
	t1 = QI (qc::cu_crandom () * 20.0f);
	cu_rnd2 = t0 + QF (t1);
	// cu_rnd3 = self.velocity_z + cu_crandom() * 15;
	t0 = self->velocity.z;
	t1 = QI (qc::cu_crandom () * 15.0f);
	cu_rnd3 = t0 + QF (t1);
	// if (cu_rnd1 > 10)
	if (cu_rnd1 > 10.0f)
	{
		// cu_rnd1 = 5;
		cu_rnd1 = 5.0f;
	}
	// if (cu_rnd1 < -10)
	if (cu_rnd1 < -10.0f)
	{
		// cu_rnd1 = -5;
		cu_rnd1 = -5.0f;
	}
	// if (cu_rnd2 > 10)
	if (cu_rnd2 > 10.0f)
	{
		// cu_rnd2 = 5;
		cu_rnd2 = 5.0f;
	}
	// if (cu_rnd2 < -10)
	if (cu_rnd2 < -10.0f)
	{
		// cu_rnd2 = -5;
		cu_rnd2 = -5.0f;
	}
	// if (cu_rnd3 < 20)
	if (cu_rnd3 < 20.0f)
	{
		// cu_rnd3 = 25;
		cu_rnd3 = 25.0f;
	}
	// if (cu_rnd3 > 40)
	if (cu_rnd3 > 40.0f)
	{
		// cu_rnd3 = 35;
		cu_rnd3 = 35.0f;
	}
	// self.velocity_x = cu_rnd1;
	QSETF (self, fld::velocity, 814097, cu_rnd1);
	// self.velocity_y = cu_rnd2;
	QSETF (self, fld::velocity_y, 814099, cu_rnd2);
	// self.velocity_z = cu_rnd3;
	QSETF (self, fld::velocity_z, 814101, cu_rnd3);
	// self.nextthink = time + 0.25;
	self.set (&qfields::nextthink, G->time + 0.25f);
	// self.think = cu_bubble_bob;
	self.set (&qfields::think, G->cu_bubble_bob);
	// }
}

// copper/cu_fx.qc:937
Ent cu_bubble_spawn (glm::vec3 cu_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bubble_spawn);
	int cu_bubble, t0;
	// cu_bubble = spawn();
	cu_bubble = bi::spawn ().ofs ();
	// cu_bubble.watertype = pointcontents(cu_org);
	Ent (cu_bubble).set (&qfields::watertype, bi::pointcontents (cu_org));
	// setmodel (cu_bubble, "progs/s_bubble.spr");
	bi::setmodel (Ent (cu_bubble), qstr::progs_s_bubble_spr);
	// setorigin (cu_bubble, cu_org);
	bi::setorigin (Ent (cu_bubble), cu_org);
	// cu_bubble.movetype = cu_MOVETYPE_NOCLIP;
	Ent (cu_bubble).set (&qfields::movetype, G->FL_CLIENT_);
	// cu_bubble.solid = cu_SOLID_NOT;
	Ent (cu_bubble).set (&qfields::solid, 0.0f);
	// setsize (cu_bubble, '-8 -8 -8', '8 8 8');
	bi::setsize (Ent (cu_bubble), glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// cu_bubble.velocity = '0 0 18';
	Ent (cu_bubble).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 18.0f));
	// cu_bubble.nextthink = time + 0.25;
	Ent (cu_bubble).set (&qfields::nextthink, G->time + 0.25f);
	// cu_bubble.think = cu_bubble_bob;
	Ent (cu_bubble).set (&qfields::think, G->cu_bubble_bob);
	// cu_bubble.touch = cu_SUB_RemoveSoon;
	Ent (cu_bubble).set (&qfields::touch, G->cu_SUB_RemoveSoon);
	// cu_bubble.classname = "bubble";
	Ent (cu_bubble).set (&qfields::classname, qstr::bubble);
	// if (random() < 0.2)
	t0 = QI (qbi::random () < 0.200000003f);
	if (t0)
	{
		// cu_bubble.frame = 1;
		Ent (cu_bubble).set (&qfields::frame, 1.0f);
		// cu_bubble.cu_cnt = 11;
		Ent (cu_bubble).set (&qfields::cu_cnt, 11.0f);
		// return cu_bubble;
		return Ent (cu_bubble);
	}
	// cu_bubble.frame = 0;
	Ent (cu_bubble).set (&qfields::frame, 0.0f);
	// cu_bubble.cu_cnt = 0;
	Ent (cu_bubble).set (&qfields::cu_cnt, 0.0f);
	// return cu_bubble;
	return Ent (cu_bubble);
}

// copper/cu_fx.qc:971
void cu_make_bubbles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_make_bubbles);
	// cu_bubble_spawn(self.origin);
	qc::cu_bubble_spawn (self->origin);
	// self.nextthink = time + random() + 0.5;
	F (OFS_RETURN) = qbi::random ();
	self.set (&qfields::nextthink, (G->time + F (OFS_RETURN)) + 0.5f);
	// self.think = cu_make_bubbles;
	self.set (&qfields::think, G->cu_make_bubbles);
	// };
}

// copper/cu_fx.qc:979
void cu_air_bubbles_make (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_air_bubbles_make);
	float t0, t1;
	glm::vec3 cu_org;
	// cu_org = self.origin;
	cu_org = self->origin;
	// if (self.size != cu_VEC_ORIGIN)
	if (qvne (self->size, G->VEC_ORIGIN_))
	{
		// cu_org += cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
		F (OFS_RETURN) = qbi::random ();
		t0 = F (OFS_RETURN) * self->size.x;
		F (OFS_RETURN) = qbi::random ();
		t1 = F (OFS_RETURN) * self->size.y;
		F (OFS_RETURN) = qbi::random ();
		QSETV (OFS_RETURN, qc::cu_Vector (t0, t1, F (OFS_RETURN) * self->size.z));
		cu_org = cu_org + (QV (OFS_RETURN) - (self->size * 0.5f));
	}
	// cu_bubble_spawn(cu_org);
	qc::cu_bubble_spawn (cu_org);
	// }
}

// copper/cu_fx.qc:989
void cu_air_bubbles_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_air_bubbles_think);
	float t0;
	// if (!self.state)
	if (!QI (self->state))
	{
		// return;
		return;
	}
	// if (!self.wait && !self.cu_rand)
	if (!self->wait && !self->healamount)
	{
		// self.wait = cu_zeroconvertdefault(self.wait, 1);
		self.set (&qfields::wait, qc::cu_zeroconvertdefault (self->wait, 1.0f));
		// self.cu_rand = cu_zeroconvertdefault(self.cu_rand, 1);
		F (OFS_RETURN) = qc::cu_zeroconvertdefault (self->healamount, 1.0f);
		QSETF (self, fld::cu_rand, 814205, F (OFS_RETURN));
	}
	// if (!cu_particlefield_should_sleep())
	t0 = qc::cu_particlefield_should_sleep (self);
	if (!QI (t0))
	{
		// cu_air_bubbles_make();
		qc::cu_air_bubbles_make (self);
	}
	// self.nextthink = time + random() * self.cu_rand + self.wait;
	F (OFS_RETURN) = qbi::random ();
	t0 = (G->time + (F (OFS_RETURN) * self->healamount)) + self->wait;
	self.set (&qfields::nextthink, t0);
	// self.think = cu_air_bubbles_think;
	self.set (&qfields::think, G->cu_air_bubbles_think);
	// }
}

// copper/cu_fx.qc:1012
void cu_air_bubbles_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_air_bubbles_use);
	float cu_i, t0;
	// if (self.spawnflags & 8)
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		// if (cu_particlefield_should_sleep())
		t0 = qc::cu_particlefield_should_sleep (self) != 0.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// for (float cu_i = 0; cu_i < self.count; cu_i++)
		cu_i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(cu_i < self->count))
				break;
			// cu_air_bubbles_make();
			qc::cu_air_bubbles_make (self);
			// }
			cu_i = cu_i + 1.0f;
		}
		// return;
		return;
	}
	// self.state = !(self.state);
	self.set (&qfields::state, !self->state);
	// if (self.state)
	if (self->state != 0.0f)
	{
		// self.think = cu_air_bubbles_think;
		self.set (&qfields::think, G->cu_air_bubbles_think);
		// self.nextthink = time + random() * self.cu_rand + self.wait;
		F (OFS_RETURN) = qbi::random ();
		t0 = (G->time + (F (OFS_RETURN) * self->healamount)) + self->wait;
		self.set (&qfields::nextthink, t0);
	}
	// }
}

/*cu:QUAKED air_bubbles (0 .5 .8) (-8 -8 -8) (8 8 8) START_OFF ? ? BURST
air bubble emitter. always bubbles. trigger to toggle on or off. check BURST to make a one-time triggerable bubbler.

"wait" bubble interval, default 1
"rand" random extra interval, default 1
"size" size of random bubble emission zone, default '0 0 0'
"count" bubbles to emit at once if single burst
"distance" don't emit bubbles if no players are closer than this distance, default 1024
*/
// copper/cu_fx.qc:1056
void cu_air_bubbles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_air_bubbles);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove (self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model ("progs/s_bubble.spr");
	bi::precache_model (qstr::progs_s_bubble_spr);
	// self.wait = cu_zeroconvertdefault(self.wait, 1);
	self.set (&qfields::wait, qc::cu_zeroconvertdefault (self->wait, 1.0f));
	// self.cu_rand = cu_zeroconvertdefault(self.cu_rand, 1);
	F (OFS_RETURN) = qc::cu_zeroconvertdefault (self->healamount, 1.0f);
	QSETF (self, fld::cu_rand, 814275, F (OFS_RETURN));
	// self.think = cu_air_bubbles_think;
	self.set (&qfields::think, G->cu_air_bubbles_think);
	// if (self.targetname == cu_string_null && (self.spawnflags & 1))
	t0 = QCPP_SEQ (self->targetname, G->cu_string_null);
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)1.0f);
	}
	if (t0 && t1)
	{
		// cu_dprint3("\bwarning:\b air_bubbles at ", vtos(self.origin), " with start_off and no targetname\n");
		qc::cu_dprint3 (qstr::air_bubbles_at,
		                Str (QI (bi::vtos (self->origin).bits ())),
		                qstr::with_start_off_and_no_targetname);
	}
	// if (self.targetname != cu_string_null)
	if (QI (QCPP_SNE (self->targetname, G->cu_string_null)))
	{
		// self.use = cu_air_bubbles_use;
		self.set (&qfields::use, G->cu_air_bubbles_use);
		// self.state = !(self.spawnflags & 1);
		self.set (&qfields::state, !(float)((int)self->spawnflags & (int)1.0f));
		// if (!self.state)
		if (QI (self->state))
			goto s814308;
		// return;
		return;
	}
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// if (self.spawnflags & 8)
s814308:
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		// return;
		return;
	}
	// self.nextthink = time + self.wait;
	self.set (&qfields::nextthink, G->time + self->wait);
	// }
}

// copper/cu_fx.qc:1091
void cu_target_debris_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_debris_use);
	float cu_tries = F (77455); // (read before written on a path: the VM's slot)
	float cu_i, cu_spd, t7;
	int cu_chunk, t0;
	glm::vec3 cu_org = QV (77458); // (read before written on a path: the VM's slot)
	glm::vec3 cu_dir, v0;
	// if (self.noise != cu_string_null)
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		// sound (self, cu_CHAN_VOICE, self.noise, self.volume, self.distance);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise, self->volume, self->distance);
	}
	// for (cu_i = 0; cu_i < self.count; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(cu_i < self->count))
			break;
		// while (cu_tries < 32)
	s814331:
		frame.loop ();
		if (cu_tries < 32.0f)
		{
			// cu_org_x = (random()-0.5) * self.size_x + self.origin_x;
			t0 = QI (qbi::random () + -0.5f);
			t0 = QI (QF (t0) * self->size.x);
			cu_org.x = QF (t0) + self->origin.x;
			// cu_org_y = (random()-0.5) * self.size_y + self.origin_y;
			t0 = QI (qbi::random () + -0.5f);
			t0 = QI (QF (t0) * self->size.y);
			cu_org.y = QF (t0) + self->origin.y;
			// cu_org_z = (random()-0.5) * self.size_z + self.origin_z;
			t0 = QI (qbi::random () + -0.5f);
			t0 = QI (QF (t0) * self->size.z);
			cu_org.z = QF (t0) + self->origin.z;
			// if (pointcontents(cu_org) == cu_CONTENT_SOLID)
			if (bi::pointcontents (cu_org) == G->CONTENT_SOLID_)
			{
				// cu_tries += 1;
				cu_tries = cu_tries + 1.0f;
				// if (cu_tries == 32) return;
				if (!(cu_tries == 32.0f))
					goto s814331;
				return;
			}
			// cu_dir_x = cu_crandom() + self.mangle_x * 2;
		}
		F (OFS_RETURN) = qc::cu_crandom ();
		cu_dir.x = F (OFS_RETURN) + (self->mangle.x * 2.0f);
		// cu_dir_y = cu_crandom() + self.mangle_y * 2;
		F (OFS_RETURN) = qc::cu_crandom ();
		cu_dir.y = F (OFS_RETURN) + (self->mangle.y * 2.0f);
		// cu_dir_z = cu_crandom() + self.mangle_z * 2;
		F (OFS_RETURN) = qc::cu_crandom ();
		cu_dir.z = F (OFS_RETURN) + (self->mangle.z * 2.0f);
		// cu_spd = self.speed * (0.8 + 0.4 * random());
		t0 = QI (self->speed);
		t7 = 0.400000006f * qbi::random ();
		t7 = 0.800000012f + t7;
		cu_spd = QF (t0) * t7;
		// cu_chunk = cu_toss_projectile(cu_org, normalize(cu_dir) * cu_spd, "debris");
		v0 = qbi::normalize (cu_dir) * cu_spd;
		cu_chunk = qc::cu_toss_projectile (self, cu_org, v0, qstr::debris).ofs ();
		// cu_chunk.cu_type = "debris";
		Ent (cu_chunk).set (&qfields::cu_type, qstr::debris);
		// cu_chunk.solid = cu_SOLID_NOT;
		Ent (cu_chunk).set (&qfields::solid, 0.0f);
		// if (self.cu_cnt == 3 && cu_i % self.cu_cnt == 2)
		t0 = QI (self->cu_cnt == 3.0f);
		if (t0)
		{
			t7 = qc::mod (cu_i, self->cu_cnt) == 2.0f;
		}
		if (QF (t0) && t7)
		{
			// setmodel(cu_chunk, self.cu_model3);
			bi::setmodel (Ent (cu_chunk), self->map);
			// else if (self.cu_cnt >= 2 && cu_i % self.cu_cnt == 1)
		}
		else
		{
			t0 = QI (self->cu_cnt >= 2.0f);
			if (t0)
			{
				t7 = qc::mod (cu_i, self->cu_cnt) == 1.0f;
			}
			if (QF (t0) && t7)
			{
				// setmodel(cu_chunk, self.cu_model2);
				bi::setmodel (Ent (cu_chunk), self->wad);
				// else if (cu_i % self.cu_cnt == 0)
			}
			else
			{
				t0 = QI (qc::mod (cu_i, self->cu_cnt) == 0.0f);
				if (t0)
				{
					// setmodel(cu_chunk, self.model);
					bi::setmodel (Ent (cu_chunk), self->model);
				}
				// setsize(cu_chunk, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
			}
		}
		bi::setsize (Ent (cu_chunk), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// cu_chunk.frame = self.frame;
		Ent (cu_chunk).set (&qfields::frame, self->frame);
		// cu_chunk.alpha = self.alpha;
		Ent (cu_chunk).set (&qfields::alpha, self->alpha);
		// cu_chunk.skin = self.skin;
		Ent (cu_chunk).set (&qfields::skin, self->skin);
		// cu_chunk.avelocity = cu_Vector(random(),random(),random()) * 400;
		t0 = QI (qbi::random ());
		t7 = qbi::random ();
		F (OFS_RETURN) = qbi::random ();
		v0 = qc::cu_Vector (QF (t0), t7, F (OFS_RETURN)) * 400.0f;
		Ent (cu_chunk).set (&qfields::avelocity, v0);
		// cu_chunk.angles = cu_Vector(random(),random(),random()) * 120;
		t0 = QI (qbi::random ());
		t7 = qbi::random ();
		F (OFS_RETURN) = qbi::random ();
		v0 = qc::cu_Vector (QF (t0), t7, F (OFS_RETURN)) * 120.0f;
		Ent (cu_chunk).set (&qfields::angles, v0);
		// cu_chunk.cu_lifetime_finished = time + 6 + random() * 6;
		t0 = QI (G->time + 6.0f);
		t7 = qbi::random () * 6.0f;
		t0 = QI (QF (t0) + t7);
		Ent (cu_chunk).set (&qfields::cu_lifetime_finished, QF (t0));
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
}

/*cu:QUAKED target_debris (0.5 0.5 0.5) (-8 -8 -8) (8 8 8)
emitter of chunks of debris

Keys
"count" number of chunks to emit, default 3
"delay" time to wait before first emit
"speed" speed of chunks
"mangle" override chunk direction, defaults to omni
"size" random location of chunks within bounds of this size

"model"	specify a different model for debris (use "model2" and "model3" for variety)
"frame"	will be copied to spawned chunks
"skin"	will be copied to spawned chunks
"alpha"	will be copied to spawned chunks
*/
// copper/cu_fx.qc:1191
void cu_target_debris (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_debris);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.speed = cu_zeroconvertdefault(self.speed, 128);
	self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 128.0f));
	// self.count = cu_zeroconvertdefault(self.count, 3);
	self.set (&qfields::count, qc::cu_zeroconvertdefault (self->count, 3.0f));
	// self.use = cu_target_debris_use;
	self.set (&qfields::use, G->cu_target_debris_use);
	// self.volume = cu_zeroconvertdefault_saturate(self.volume, 1);
	self.set (&qfields::volume, qc::cu_zeroconvertdefault_saturate (self->volume, 1.0f));
	// if (!self.distance)
	if (!QI (self->distance))
	{
		// self.distance = 1;
		self.set (&qfields::distance, 1.0f);
	}
	// if (self.mangle != cu_VEC_ORIGIN)
	if (qvne (self->mangle, G->VEC_ORIGIN_))
	{
		// if (cu_is_angular(self.mangle))
		t0 = qc::cu_is_angular (self->mangle) != 0.0f;
		if (QI (t0))
		{
			// makevectors(self.mangle);
			bi::makevectors (self->mangle);
			// self.mangle = v_forward;
			self.set (&qfields::mangle, G->v_forward);
			// else
			// self.mangle = normalize(self.mangle);
		}
		else
		{
			self.set (&qfields::mangle, qbi::normalize (self->mangle));
			// if (self.noise != cu_string_null)
		}
	}
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		// precache_sound(self.noise);
		bi::precache_sound (self->noise);
	}
	// if (self.model != cu_string_null)
	if (QI (QCPP_SNE (self->model, G->cu_string_null)))
	{
		// precache_model(self.model);
		bi::precache_model (self->model);
		// self.cu_cnt = 1;
		self.set (&qfields::cu_cnt, 1.0f);
		// if (self.cu_model2 != cu_string_null)
		if (!QI (QCPP_SNE (self->wad, G->cu_string_null)))
		{
			return;
		}
		// precache_model(self.cu_model2);
		bi::precache_model (self->wad);
		// self.cu_cnt = 2;
		self.set (&qfields::cu_cnt, 2.0f);
		// if (self.cu_model3 != cu_string_null)
		if (!QI (QCPP_SNE (self->map, G->cu_string_null)))
		{
			return;
		}
		// precache_model(self.cu_model3);
		bi::precache_model (self->map);
		// self.cu_cnt = 3;
		self.set (&qfields::cu_cnt, 3.0f);
		// }
		return;
	}
	// self.cu_cnt = 3;
	self.set (&qfields::cu_cnt, 3.0f);
	// self.model = VR_ModelOr("progs/debris1.mdl", "progs/vr_rock1.mdl");
	self.set (&qfields::model, qc::VR_ModelOr (qstr::progs_debris1_mdl, qstr::progs_vr_rock1_mdl));
	// self.cu_model2 = VR_ModelOr("progs/debris2.mdl", "progs/vr_rock1.mdl");
	I (OFS_RETURN) = qc::VR_ModelOr (qstr::progs_debris2_mdl, qstr::progs_vr_rock1_mdl).id ();
	QSETI (self, fld::cu_model2, 814552, I (OFS_RETURN));
	// self.cu_model3 = VR_ModelOr("progs/debris3.mdl", "progs/vr_rock1.mdl");
	I (OFS_RETURN) = qc::VR_ModelOr (qstr::progs_debris3_mdl, qstr::progs_vr_rock1_mdl).id ();
	QSETI (self, fld::cu_model3, 814557, I (OFS_RETURN));
	// precache_model(VR_ModelOr("progs/debris1.mdl", "progs/vr_rock1.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_debris1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	// precache_model(VR_ModelOr("progs/debris2.mdl", "progs/vr_rock1.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_debris2_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	// precache_model(VR_ModelOr("progs/debris3.mdl", "progs/vr_rock1.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_debris3_mdl, qstr::progs_vr_rock1_mdl).bits ())));
	// }
}

// copper/cu_fx.qc:1263
void cu_target_fade_add (Ent self, Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_add);
	int cu_fader;
	// if (self.enemy)
	if (self->enemy)
	{
		// cu_fader = spawn();
		cu_fader = bi::spawn ().ofs ();
		// cu_fader.classname = "fader";
		Ent (cu_fader).set (&qfields::classname, qstr::fader);
		// cu_fader.enemy = cu_e;
		Ent (cu_fader).set (&qfields::enemy, cu_e);
		// cu_fader.chain = self.chain;
		Ent (cu_fader).set (&qfields::chain, self->chain);
		// self.chain = cu_fader;
		self.set (&qfields::chain, Ent (cu_fader));
		// }
		return;
	}
	// self.enemy = cu_e;
	self.set (&qfields::enemy, cu_e);
	// }
}

// copper/cu_fx.qc:1284
void cu_target_fade_find (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_find);
	int cu_tf;
	// if (self.enemy) return;
	if (self->enemy)
	{
		return;
	}
	// entity cu_tf = world;
	cu_tf = G->world.ofs ();
	// if (self.target != cu_string_null) do {
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		// cu_tf = find(cu_tf, targetname, self.target);
		for (;;)
		{
			frame.loop ();
			cu_tf = bi::find (Ent (cu_tf), fld::targetname, self->target).ofs ();
			// if (!cu_tf) break;
			if (!cu_tf)
			{
				break;
			}
			// cu_target_fade_add(cu_tf);
			qc::cu_target_fade_add (self, Ent (cu_tf));
		}
		// } while (1);
	}
	// if (!(self.spawnflags & cu_SPAWN_ALT_TARG))
	if (!QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_)))
	{
		// if (self.cu_target2 != cu_string_null) do {
		if (QI (QCPP_SNE (self->cu_target2, G->cu_string_null)))
		{
			// cu_tf = find(cu_tf, targetname, self.cu_target2);
			for (;;)
			{
				frame.loop ();
				cu_tf = bi::find (Ent (cu_tf), fld::targetname, self->cu_target2).ofs ();
				// if (!cu_tf) break;
				if (!cu_tf)
				{
					break;
				}
				// cu_target_fade_add(cu_tf);
				qc::cu_target_fade_add (self, Ent (cu_tf));
			}
			// } while (1);
		}
		// if (self.cu_target3 != cu_string_null) do {
		if (QI (QCPP_SNE (self->cu_target3, G->cu_string_null)))
		{
			// cu_tf = find(cu_tf, targetname, self.cu_target3);
			for (;;)
			{
				frame.loop ();
				cu_tf = bi::find (Ent (cu_tf), fld::targetname, self->cu_target3).ofs ();
				// if (!cu_tf) break;
				if (!cu_tf)
				{
					break;
				}
				// cu_target_fade_add(cu_tf);
				qc::cu_target_fade_add (self, Ent (cu_tf));
			}
			// } while (1);
		}
		// if (self.cu_target4 != cu_string_null) do {
		if (QI (QCPP_SNE (self->cu_target4, G->cu_string_null)))
		{
			// cu_tf = find(cu_tf, targetname, self.cu_target4);
			for (;;)
			{
				frame.loop ();
				cu_tf = bi::find (Ent (cu_tf), fld::targetname, self->cu_target4).ofs ();
				// if (!cu_tf) break;
				if (!cu_tf)
				{
					// }
					return;
				}
				// cu_target_fade_add(cu_tf);
				qc::cu_target_fade_add (self, Ent (cu_tf));
			}
			// } while (1);
		}
		// }
	}
}

// copper/cu_fx.qc:1315
void cu_target_fade_cleanup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_cleanup);
	int cu_t, cu_ot;
	// entity cu_t = self.chain;
	cu_t = self->chain.ofs ();
	// while (cu_t)
	for (;;)
	{
		frame.loop ();
		if (!cu_t)
			break;
		// cu_ot = cu_t;
		cu_ot = cu_t;
		// cu_t = cu_t.chain;
		cu_t = E (cu_t)->chain.ofs ();
		// remove(cu_ot);
		bi::remove (Ent (cu_ot));
	}
	// }
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// self.chain = world;
	self.set (&qfields::chain, G->world);
	// }
}

// copper/cu_fx.qc:1329
void cu_target_fade_set (Ent self, float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_set);
	int cu_t, cu_e, t0;
	// self.cu_strength = cu_f;
	self.set (&qfields::cu_strength, cu_f);
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (cu_f == 0) cu_f = -1;
	if (cu_f == 0.0f)
	{
		cu_f = -1.0f;
	}
	// entity cu_t = self;
	cu_t = self.ofs ();
	// while (cu_t)
	for (;;)
	{
		frame.loop ();
		if (!cu_t)
			break;
		// cu_e = cu_t.enemy;
		cu_e = E (cu_t)->enemy.ofs ();
		// cu_e.alpha = cu_f;
		Ent (cu_e).set (&qfields::alpha, cu_f);
		// if ((cu_e.style || cu_e.cu_switchshadstyle))
		t0 = QI (E (cu_e)->style);
		if (QF (t0) || E (cu_e)->cu_switchshadstyle)
		{
			// if (cu_e.cu_alpha2)
			if (E (cu_e)->cu_alpha2 != 0.0f)
			{
				// cu_bmodel_lightstyle(cu_e, cu_zeroconvert(cu_e.cu_alpha2));
				qc::cu_bmodel_lightstyle (Ent (cu_e), qc::cu_zeroconvert (E (cu_e)->cu_alpha2));
				// else if (cu_e.style)
			}
			else if (E (cu_e)->style != 0.0f)
			{
				// lightstyle(cu_e.style, cu_light_str(cu_f));
				I (OFS_RETURN) = qc::cu_light_str (cu_f).id ();
				bi::lightstyle (E (cu_e)->style, Str (QI (F (OFS_RETURN))));
			}
			// cu_t = cu_t.chain;
		}
		cu_t = E (cu_t)->chain.ofs ();
	}
	// }
	// if (self.style)
	if (self->style != 0.0f)
	{
		// lightstyle(self.style, cu_light_str(cu_f));
		I (OFS_RETURN) = qc::cu_light_str (cu_f).id ();
		bi::lightstyle (self->style, Str (QI (F (OFS_RETURN))));
	}
	// }
}

// copper/cu_fx.qc:1354
void cu_target_fade_lerp (Ent self, float cu_a_from, float cu_a_to, float cu_f)
{
	const FnFrame frame (fnum::cu_target_fade_lerp);
	float cu_blend;
	// if (cu_f >= 1)
	if (cu_f >= 1.0f)
	{
		// cu_blend = cu_a_to;
		cu_blend = cu_a_to;
		// else if (cu_f <= 0)
	}
	else if (cu_f <= 0.0f)
	{
		// cu_blend = cu_a_from;
		cu_blend = cu_a_from;
		// else
		// cu_blend = cu_lerp(cu_a_from, cu_a_to, cu_f);
	}
	else
	{
		cu_blend = qc::cu_lerp (cu_a_from, cu_a_to, cu_f);
		// cu_target_fade_set(cu_blend);
	}
	qc::cu_target_fade_set (self, cu_blend);
	// }
}

// copper/cu_fx.qc:1370
void cu_target_fade_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_think);
	float cu_f, cu_n, cu_d;
	// cu_n = time - self.cu_TIME_START;
	cu_n = G->time - E (G->self)->cu_healthtime;
	// cu_d = self.cu_TIME_END - self.cu_TIME_START;
	cu_d = E (G->self)->cu_pain_finished - E (G->self)->cu_healthtime;
	// if (cu_d == 0)
	if (cu_d == 0.0f)
	{
		// cu_f = 1;
		cu_f = 1.0f;
		// else
		// cu_f = cu_n / cu_d;
	}
	else
	{
		cu_f = cu_n / cu_d;
		// cu_target_fade_lerp(self.cu_ALPHA_START, self.cu_ALPHA_END, cu_f);
	}
	qc::cu_target_fade_lerp (game::self (), E (G->self)->health, E (G->self)->max_health, cu_f);
	// if (cu_f >= 1)
	if (cu_f >= 1.0f)
	{
		// self.cu_think1();
		QCALLD (E (G->self)->cu_think1);
		// }
		return;
	}
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// copper/cu_fx.qc:1387
void cu_target_fade_to (Ent self, float cu_a, float cu_tlen, game::Fn cu_endfn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_to);
	// self.cu_ALPHA_START = self.cu_strength;
	self.set (&qfields::health, self->cu_strength);
	// self.cu_ALPHA_END = cu_a;
	self.set (&qfields::max_health, cu_a);
	// self.cu_TIME_START = time;
	self.set (&qfields::cu_healthtime, G->time);
	// self.cu_TIME_END = time + cu_tlen;
	self.set (&qfields::cu_pain_finished, G->time + cu_tlen);
	// self.think = cu_target_fade_think;
	self.set (&qfields::think, G->cu_target_fade_think);
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// self.cu_think1 = cu_endfn;
	self.set (&qfields::cu_think1, cu_endfn);
	// }
}

// copper/cu_fx.qc:1399
void cu_target_fade_time_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_time_done);
	// if (self.state)
	if (self->state != 0.0f)
	{
		// if (self.noise2 != cu_string_null)
		if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
		{
			// sound (self, cu_CHAN_VOICE, self.noise2, self.volume, cu_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, self->volume, G->TRUE_);
		}
		// else
		// if (self.noise4 != cu_string_null)
	}
	else if (QI (QCPP_SNE (self->noise4, G->cu_string_null)))
	{
		// sound (self, cu_CHAN_VOICE, self.noise4, self.volume, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise4, self->volume, G->TRUE_);
	}
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// self.think = cu_target_fade_cleanup;
	self.set (&qfields::think, G->cu_target_fade_cleanup);
	// }
}

// copper/cu_fx.qc:1415
void cu_target_fade_time (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_time);
	float t0;
	// if (time < self.cu_attack_finished) return;
	if (G->time < self->cu_attack_finished)
	{
		return;
	}
	// cu_target_fade_find();
	qc::cu_target_fade_find (self);
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
		// cu_target_fade_set(self.alpha);
		qc::cu_target_fade_set (self, self->alpha);
		// else
		// self.state = 1 - self.state;
	}
	else
	{
		self.set (&qfields::state, 1.0f - self->state);
		// if (self.state)
	}
	if (self->state != 0.0f)
	{
		// if (self.noise != cu_string_null)
		if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
		{
			// sound(self, cu_CHAN_VOICE, self.noise, self.volume, cu_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
		}
		// cu_target_fade_to(self.cu_alpha2, self.delay + self.speed, cu_target_fade_time_done);
		qc::cu_target_fade_to (self, self->cu_alpha2, self->delay + self->speed, G->cu_target_fade_time_done);
		// self.cu_attack_finished = time + self.delay + self.speed;
		t0 = (G->time + self->delay) + self->speed;
		self.set (&qfields::cu_attack_finished, t0);
		// else
		// if (self.noise3 != cu_string_null)
	}
	else
	{
		if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
		{
			// sound(self, cu_CHAN_VOICE, self.noise3, self.volume, cu_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->noise3, self->volume, G->TRUE_);
		}
		// cu_target_fade_to(self.alpha, self.delay + self.speed2, cu_target_fade_time_done);
		qc::cu_target_fade_to (self, self->alpha, self->delay + self->speed2, G->cu_target_fade_time_done);
		// self.cu_attack_finished = time + self.delay + self.speed2;
		t0 = (G->time + self->delay) + self->speed2;
		self.set (&qfields::cu_attack_finished, t0);
		// if (self.delay > 0)
	}
	if (self->delay > 0.0f)
	{
		// self.cu_TIME_START = time + self.delay;
		self.set (&qfields::cu_healthtime, G->time + self->delay);
		// self.nextthink = self.cu_TIME_START;
		self.set (&qfields::nextthink, self->cu_healthtime);
	}
	// }
}

// copper/cu_fx.qc:1455
void cu_target_fade_dist_done (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_dist_done);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// self.think = cu_target_fade_cleanup;
	self.set (&qfields::think, G->cu_target_fade_cleanup);
	// }
}

// copper/cu_fx.qc:1461
void cu_target_fade_dist ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_dist);
	const Ent self = game::self ();
	float cu_dist, cu_f, t0;
	int t1;
	glm::vec3 cu_dir, v0;
	// if (time < self.cu_attack_finished)
	if (G->time < self->cu_attack_finished)
	{
		// return;
		return;
	}
	// self.cu_attack_finished = time + self.speed;
	self.set (&qfields::cu_attack_finished, G->time + self->speed);
	// cu_target_fade_find();
	qc::cu_target_fade_find (self);
	// cu_dir = cu_vec_scale(cu_SUB_PlayerizeActivator().origin - self.origin, self.dest);
	v0 = E (qc::cu_SUB_PlayerizeActivator ())->origin;
	cu_dir = qc::cu_vec_scale (v0 - self->origin, self->dest);
	// if (self.movedir)
	if (!qvnot (self->movedir))
	{
		// cu_dist = cu_dir * self.movedir;
		cu_dist = qdot (cu_dir, self->movedir);
		// if (self.spawnflags & 1)
		if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
		{
			// cu_dist = cu_max(0,cu_dist);
			cu_dist = qc::cu_max (0.0f, cu_dist);
			// else
			// cu_dist = fabs(cu_dist);
		}
		else
		{
			cu_dist = qbi::fabs (cu_dist);
			// else
			// cu_dist = vlen(cu_dir);
		}
	}
	else
	{
		cu_dist = qbi::vlen (cu_dir);
		// cu_f = (cu_dist - self.lip) / self.distance;
	}
	t1 = QI (self->distance);
	cu_f = (cu_dist - self->lip) / QF (t1);
	// if (cu_f > 1) // outside
	if (cu_f > 1.0f)
	{
		// cu_f = 1;
		cu_f = 1.0f;
		// if (self.state == 3 || self.state == 1)
		t0 = self->state == 3.0f;
		if (!QI (t0))
		{
			t1 = QI (self->state == 1.0f);
		}
		if (t0 || QF (t1))
		{
			// self.state = 0;
			self.set (&qfields::state, 0.0f);
			// if (self.noise4 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise4, self.volume, cu_ATTN_NORM);
			if (QI (QCPP_SNE (self->noise4, G->cu_string_null)))
			{
				qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise4, self->volume, G->TRUE_);
			}
			// cu_SUB_UseTargetsAlt(cu_target4);
			qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
		}
		// else if (cu_f < 0) // center
	}
	else if (cu_f < 0.0f)
	{
		// cu_f = 0;
		cu_f = 0.0f;
		// if (self.state == 1)
		if (self->state == 1.0f)
		{
			// self.state = 2;
			self.set (&qfields::state, 2.0f);
			// if (self.noise2 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise2, self.volume, cu_ATTN_NORM);
			if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
			{
				qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise2, self->volume, G->TRUE_);
			}
			// cu_SUB_UseTargetsAlt(cu_target3);
			qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
		}
		// else // transition
		// if (self.state == 0)
	}
	else if (self->state == 0.0f)
	{
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
		// if (self.noise != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise, self.volume, cu_ATTN_NORM);
		if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
		}
		// cu_SUB_UseTargetsAlt(cu_target2);
		qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
		// else if (self.state == 2)
	}
	else if (self->state == 2.0f)
	{
		// self.state = 3;
		self.set (&qfields::state, 3.0f);
		// if (self.noise3 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise3, self.volume, cu_ATTN_NORM);
		if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise3, self->volume, G->TRUE_);
		}
		// cu_f = cu_lerp(self.alpha, self.cu_alpha2, 1 - cu_f);
	}
	cu_f = qc::cu_lerp (self->alpha, self->cu_alpha2, 1.0f - cu_f);
	// cu_target_fade_to(cu_f, self.speed, cu_target_fade_dist_done);
	qc::cu_target_fade_to (self, cu_f, self->speed, G->cu_target_fade_dist_done);
	// }
}

// copper/cu_fx.qc:1535
void cu_target_fade_hold_bottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_hold_bottom);
	const Ent self = game::self ();
	// self.state = cu_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// if (self.noise4 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise4, self.volume, cu_ATTN_NORM);
	if (QI (QCPP_SNE (self->noise4, G->cu_string_null)))
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise4, self->volume, G->TRUE_);
	}
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target4);
	// self.think = cu_target_fade_cleanup;
	self.set (&qfields::think, G->cu_target_fade_cleanup);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// }
}

// copper/cu_fx.qc:1544
void cu_target_fade_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_down);
	// self.state = cu_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_target_fade_to(self.alpha, self.speed2, cu_target_fade_hold_bottom);
	qc::cu_target_fade_to (self, self->alpha, self->speed2, G->cu_target_fade_hold_bottom);
	// }
}

// copper/cu_fx.qc:1550
void cu_target_fade_hold_top ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_hold_top);
	const Ent self = game::self ();
	// self.state = cu_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// if (self.noise2 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise2, self.volume, cu_ATTN_NORM);
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise2, self->volume, G->TRUE_);
	}
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt (fld::cu_target3);
	// self.nextthink = time + self.wait;
	self.set (&qfields::nextthink, G->time + self->wait);
	// self.think = cu_target_fade_down;
	self.set (&qfields::think, G->cu_target_fade_down);
	// }
}

// copper/cu_fx.qc:1560
void cu_target_fade_hold ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_hold);
	const Ent self = game::self ();
	float cu_t;
	// if (self.state == cu_STATE_BOTTOM)
	if (self->state == G->TRUE_)
	{
		// cu_target_fade_find();
		qc::cu_target_fade_find (self);
		// self.state = cu_STATE_UP;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
		// if (self.noise != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise, self.volume, cu_ATTN_NORM);
		if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
		}
		// cu_target_fade_to(self.cu_alpha2, self.speed, cu_target_fade_hold_top);
		qc::cu_target_fade_to (self, self->cu_alpha2, self->speed, G->cu_target_fade_hold_top);
		// cu_SUB_UseTargetsAlt(cu_target2);
		qc::cu_SUB_UseTargetsAlt (fld::cu_target2);
		// }
		return;
	}
	// else if (self.state == cu_STATE_TOP)
	if (self->state == G->cVR_OffHand)
	{
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// }
		return;
	}
	// else if (self.state == cu_STATE_DOWN)
	if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.state = cu_STATE_UP;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
		// cu_t = (self.cu_TIME_END - time) / self.speed2;
		cu_t = (self->cu_pain_finished - G->time) / self->speed2;
		// cu_target_fade_to(self.cu_alpha2, cu_t * self.speed, cu_target_fade_hold_top);
		qc::cu_target_fade_to (self, self->cu_alpha2, cu_t * self->speed, G->cu_target_fade_hold_top);
		// }
		return;
	}
	// else if (self.state == cu_STATE_UP)
	if (self->state == G->VR_ATT_DAGGER_)
	{
	}
	// }
}

// copper/cu_fx.qc:1591
void cu_target_fade_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade_init);
	// cu_target_fade_find();
	qc::cu_target_fade_find (self);
	// if (!self.enemy)
	if (!self->enemy)
	{
		// dprint("\bERROR:\b target_fade has no targets\n");
		bi::dprint (qstr::target_fade_has_no_targets_nl);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// cu_target_fade_set(self.alpha);
	qc::cu_target_fade_set (self, self->alpha);
	// self.think = cu_target_fade_cleanup;
	self.set (&qfields::think, G->cu_target_fade_cleanup);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// }
}

/*cu:QUAKED target_fade (.5 .5 .2) (-8 -8 -8) (8 8 8) ONE_WAY REVERSE BY_DISTANCE HOLD
Changes the alpha of its targets over time from 'alpha' to 'alpha2'. Triggering again will fade it back, unless ONE_WAY is set.
Set REVERSE to swap the values.

If this targets brushmodels with switchable shadows or lightstyles, the lighting will fade appropriately.

"alpha"		starting translucency. -1 for clear
"alpha2"	ending translucency. -1 for clear
"delay"		pause before beginning to blend
"speed"		time to spend blending, -1 for instant.
"speed2"	time to spend blending back, if different than "speed". -1 for instant.
"style"		fade this lightstyle directly
"noise"		sound to play on begin fade
"noise2"	sound to play on end fade
"noise3"	sound to play on begin reverse fade
"noise4"	sound to play on end reverse fade
"volume"	volume for sounds (default 1.0)

If BY_DISTANCE is checked, it will set alpha immediately based on how far the activator is from its origin. 
"distance"	max distance beyond which alpha will be set to 'alpha'
"lip"		min distance within which alpha will be set to 'alpha2'
"angle/angles"	constrain distance measurement to this axis (like a fogblend)
ONE_WAY in distance mode constrains motion along 'angle' to the positive direction, instead of symmetrically.
"dest"		alternate distance constraint (scale position by these three values)

If HOLD is checked, it will exhibit door-like behavior when triggered: triggering multiple times while fading is ignored, triggering while faded extends the wait, and triggering while fading back starts fading out again. If not triggered when faded out, it will wait for 'wait' seconds until returning.

Alt Target Pattern: in distance mode, target is fading object, target2 on begin fade (enter distance range), target3 on complete fade (enter lip range), target4 on exit distance range
*/
// copper/cu_fx.qc:1665
void cu_target_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fade);
	float cu_ta, t0;
	int t1;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.state = 0;
	self.set (&qfields::state, 0.0f);
	// self.alpha = cu_zeroconvertdefault(self.alpha, 1);
	self.set (&qfields::alpha, qc::cu_zeroconvertdefault (self->alpha, 1.0f));
	// self.cu_alpha2 = cu_zeroconvert(self.cu_alpha2);
	self.set (&qfields::cu_alpha2, qc::cu_zeroconvert (self->cu_alpha2));
	// self.volume = cu_zeroconvertdefault_saturate(self.volume, 1);
	self.set (&qfields::volume, qc::cu_zeroconvertdefault_saturate (self->volume, 1.0f));
	// if (self.noise != cu_string_null) precache_sound(self.noise);
	if (QI (QCPP_SNE (self->noise, G->cu_string_null)))
	{
		bi::precache_sound (self->noise);
	}
	// if (self.noise2 != cu_string_null) precache_sound(self.noise2);
	if (QI (QCPP_SNE (self->noise2, G->cu_string_null)))
	{
		bi::precache_sound (self->noise2);
	}
	// if (self.noise3 != cu_string_null) precache_sound(self.noise3);
	if (QI (QCPP_SNE (self->noise3, G->cu_string_null)))
	{
		bi::precache_sound (self->noise3);
	}
	// if (self.noise4 != cu_string_null) precache_sound(self.noise4);
	if (QI (QCPP_SNE (self->noise4, G->cu_string_null)))
	{
		bi::precache_sound (self->noise4);
	}
	// if (self.spawnflags & 2)
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_ta = self.alpha;
		cu_ta = self->alpha;
		// self.alpha = self.cu_alpha2;
		self.set (&qfields::alpha, self->cu_alpha2);
		// self.cu_alpha2 = cu_ta;
		self.set (&qfields::cu_alpha2, cu_ta);
		// self.spawnflags -= 2;
		self.set (&qfields::spawnflags, self->spawnflags - 2.0f);
	}
	// if ((self.spawnflags & 4) && self.distance > 0)
	t0 = (float)((int)self->spawnflags & (int)4.0f);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (self->distance > 0.0f);
	}
	if (t0 && QF (t1))
	{
		// self.speed = cu_zeroconvertdefault(self.speed, 0.2);
		self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 0.200000003f));
		// if (!self.dest) self.dest = '1 1 1';
		if (qvnot (self->dest))
		{
			self.set (&qfields::dest, glm::vec3 (1.0f, 1.0f, 1.0f));
		}
		// self.use = cu_target_fade_dist;
		self.set (&qfields::use, G->cu_target_fade_dist);
		// self.distance -= self.lip;
		t0 = self->distance - self->lip;
		self.set (&qfields::distance, t0);
		// if (self.angles)
		if (!qvnot (self->angles))
		{
			// cu_SetMovedir();
			qc::cu_SetMovedir (self);
		}
		// else
		// self.speed = cu_zeroconvertdefault(self.speed, 1);
	}
	else
	{
		self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 1.0f));
		// self.speed2 = cu_zeroconvertdefault(self.speed2, self.speed);
		self.set (&qfields::speed2, qc::cu_zeroconvertdefault (self->speed2, self->speed));
		// if (self.spawnflags & 8)
		if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
		{
			// self.use = cu_target_fade_hold;
			self.set (&qfields::use, G->cu_target_fade_hold);
			// self.state = cu_STATE_BOTTOM;
			self.set (&qfields::state, G->TRUE_);
			// self.wait = cu_zeroconvertdefault(self.wait, 3);
			self.set (&qfields::wait, qc::cu_zeroconvertdefault (self->wait, 3.0f));
			// else
			// self.use = cu_target_fade_time;
		}
		else
		{
			self.set (&qfields::use, G->cu_target_fade_time);
			// self.think = cu_target_fade_init;
		}
	}
	self.set (&qfields::think, G->cu_target_fade_init);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_gunshot ()
{
	float* const qg = qcvm->globals;
	qc::cu_gunshot (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_fx_beam ()
{
	float* const qg = qcvm->globals;
	qc::cu_fx_beam (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void cu_s_explode1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_s_explode1 ();
	QCPP_DONEG ();
}
void cu_s_explode2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_s_explode2 ();
	QCPP_DONEG ();
}
void cu_s_explode3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_s_explode3 ();
	QCPP_DONEG ();
}
void cu_s_explode4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_s_explode4 ();
	QCPP_DONEG ();
}
void cu_s_explode5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_s_explode5 ();
	QCPP_DONEG ();
}
void cu_s_explode6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_s_explode6 ();
	QCPP_DONEG ();
}
void cu_BecomeBlast ()
{
	float* const qg = qcvm->globals;
	qc::cu_BecomeBlast (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_BecomeExplosion ()
{
	float* const qg = qcvm->globals;
	qc::cu_BecomeExplosion (game::self ());
	QCPP_DONEG ();
}
void cu_BecomeTarExplosion ()
{
	float* const qg = qcvm->globals;
	qc::cu_BecomeTarExplosion (game::self ());
	QCPP_DONEG ();
}
void cu_BecomeWeakExplosion ()
{
	float* const qg = qcvm->globals;
	qc::cu_BecomeWeakExplosion (game::self ());
	QCPP_DONEG ();
}
void cu_fx_explode ()
{
	float* const qg = qcvm->globals;
	qc::cu_fx_explode ();
	QCPP_DONEG ();
}
void cu_kaboom ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_kaboom (QV (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3)).ofs ();
}
void cu_fx_trail ()
{
	float* const qg = qcvm->globals;
	qc::cu_fx_trail (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void cu_fx_ring ()
{
	float* const qg = qcvm->globals;
	qc::cu_fx_ring (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void cu_particlefield_should_sleep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_particlefield_should_sleep (game::self ());
}
void cu_particlefield_dir ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_particlefield_dir (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void cu_particlefield_sweep ()
{
	float* const qg = qcvm->globals;
	qc::cu_particlefield_sweep (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_particlefield_burst ()
{
	float* const qg = qcvm->globals;
	qc::cu_particlefield_burst (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_particlefield_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_particlefield_think (game::self ());
	QCPP_DONEG ();
}
void cu_particlefield_get_spot ()
{
	float* const qg = qcvm->globals;
	qc::cu_particlefield_get_spot (game::self ());
	QCPP_DONEG ();
}
void cu_particlefield_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_particlefield_use (game::self ());
	QCPP_DONEG ();
}
void cu_misc_particlefield_box ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_particlefield_box (game::self ());
	QCPP_DONEG ();
}
void cu_misc_particlefield ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_particlefield (game::self ());
	QCPP_DONEG ();
}
void cu_screenshake_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_screenshake_go (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_screenshake_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_screenshake_think (game::self ());
	QCPP_DONEG ();
}
void cu_screenshake_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_screenshake_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_screenshake ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_screenshake (game::self ());
	QCPP_DONEG ();
}
void cu_screenshake_oneshot ()
{
	float* const qg = qcvm->globals;
	qc::cu_screenshake_oneshot (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void cu_target_explosion_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_explosion_go ();
	QCPP_DONEG ();
}
void cu_target_explosion_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_explosion_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_explosion ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_explosion (game::self ());
	QCPP_DONEG ();
}
void cu_target_telefog_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_telefog_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_telefog ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_telefog (game::self ());
	QCPP_DONEG ();
}
void cu_bubble_split ()
{
	float* const qg = qcvm->globals;
	qc::cu_bubble_split (game::self ());
	QCPP_DONEG ();
}
void cu_bubble_remove ()
{
	float* const qg = qcvm->globals;
	qc::cu_bubble_remove (game::self ());
	QCPP_DONEG ();
}
void cu_bubble_bob ()
{
	float* const qg = qcvm->globals;
	qc::cu_bubble_bob (game::self ());
	QCPP_DONEG ();
}
void cu_bubble_spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_bubble_spawn (QV (OFS_PARM0)).ofs ();
}
void cu_make_bubbles ()
{
	float* const qg = qcvm->globals;
	qc::cu_make_bubbles (game::self ());
	QCPP_DONEG ();
}
void cu_air_bubbles_make ()
{
	float* const qg = qcvm->globals;
	qc::cu_air_bubbles_make (game::self ());
	QCPP_DONEG ();
}
void cu_air_bubbles_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_air_bubbles_think (game::self ());
	QCPP_DONEG ();
}
void cu_air_bubbles_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_air_bubbles_use (game::self ());
	QCPP_DONEG ();
}
void cu_air_bubbles ()
{
	float* const qg = qcvm->globals;
	qc::cu_air_bubbles (game::self ());
	QCPP_DONEG ();
}
void cu_target_debris_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_debris_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_debris ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_debris (game::self ());
	QCPP_DONEG ();
}
void cu_target_fade_add ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_add (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_target_fade_find ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_find (game::self ());
	QCPP_DONEG ();
}
void cu_target_fade_cleanup ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_cleanup (game::self ());
	QCPP_DONEG ();
}
void cu_target_fade_set ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_set (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_target_fade_lerp ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_lerp (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void cu_target_fade_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_think ();
	QCPP_DONEG ();
}
void cu_target_fade_to ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_to (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void cu_target_fade_time_done ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_time_done (game::self ());
	QCPP_DONEG ();
}
void cu_target_fade_time ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_time (game::self ());
	QCPP_DONEG ();
}
void cu_target_fade_dist_done ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_dist_done (game::self ());
	QCPP_DONEG ();
}
void cu_target_fade_dist ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_dist ();
	QCPP_DONEG ();
}
void cu_target_fade_hold_bottom ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_hold_bottom ();
	QCPP_DONEG ();
}
void cu_target_fade_down ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_down (game::self ());
	QCPP_DONEG ();
}
void cu_target_fade_hold_top ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_hold_top ();
	QCPP_DONEG ();
}
void cu_target_fade_hold ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_hold ();
	QCPP_DONEG ();
}
void cu_target_fade_init ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade_init (game::self ());
	QCPP_DONEG ();
}
void cu_target_fade ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_fade (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
