// vr_mg3_shub.cpp -- the game code of QuakeC's vr_mg3_shub.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3_shub.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_shub.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int classname = 28;
constexpr int angles = 19;
constexpr int owner = 95;
constexpr int velocity_z = 18;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Shub_Available = 9090;
constexpr int MG3_Shub_Is = 9091;
constexpr int MG3_Shub_IsChild = 9092;
constexpr int MG3_SZombie_Is = 9093;
constexpr int MG3_FlatDot = 9094;
constexpr int MG3_Shub_Beam = 9095;
constexpr int MG3_Shub_Blast = 9096;
constexpr int MG3_Shub_CountMonster = 9097;
constexpr int oldnew_idle1 = 9098;
constexpr int oldnew_idle2 = 9099;
constexpr int oldnew_idle3 = 9100;
constexpr int oldnew_idle4 = 9101;
constexpr int oldnew_idle5 = 9102;
constexpr int oldnew_idle6 = 9103;
constexpr int oldnew_idle7 = 9104;
constexpr int oldnew_idle8 = 9105;
constexpr int oldnew_idle9 = 9106;
constexpr int oldnew_idle10 = 9107;
constexpr int oldnew_idle11 = 9108;
constexpr int oldnew_idle12 = 9109;
constexpr int oldnew_idle13 = 9110;
constexpr int oldnew_idle14 = 9111;
constexpr int oldnew_idle15 = 9112;
constexpr int oldnew_idle16 = 9113;
constexpr int oldnew_idle17 = 9114;
constexpr int oldnew_idle18 = 9115;
constexpr int oldnew_idle19 = 9116;
constexpr int oldnew_idle20 = 9117;
constexpr int oldnew_idle21 = 9118;
constexpr int oldnew_idle22 = 9119;
constexpr int oldnew_idle23 = 9120;
constexpr int oldnew_idle24 = 9121;
constexpr int oldnew_idle25 = 9122;
constexpr int oldnew_idle26 = 9123;
constexpr int oldnew_idle27 = 9124;
constexpr int oldnew_idle28 = 9125;
constexpr int oldnew_idle29 = 9126;
constexpr int oldnew_idle30 = 9127;
constexpr int oldnew_idle31 = 9128;
constexpr int oldnew_idle32 = 9129;
constexpr int oldnew_idle33 = 9130;
constexpr int oldnew_idle34 = 9131;
constexpr int oldnew_idle35 = 9132;
constexpr int oldnew_idle36 = 9133;
constexpr int oldnew_idle37 = 9134;
constexpr int oldnew_idle38 = 9135;
constexpr int oldnew_idle39 = 9136;
constexpr int oldnew_idle40 = 9137;
constexpr int oldnew_idle41 = 9138;
constexpr int oldnew_idle42 = 9139;
constexpr int oldnew_idle43 = 9140;
constexpr int oldnew_idle44 = 9141;
constexpr int oldnew_idle45 = 9142;
constexpr int oldnew_idle46 = 9143;
constexpr int oldnew_walk1 = 9144;
constexpr int oldnew_walk2 = 9145;
constexpr int oldnew_walk3 = 9146;
constexpr int oldnew_walk4 = 9147;
constexpr int oldnew_walk5 = 9148;
constexpr int oldnew_walk6 = 9149;
constexpr int oldnew_walk7 = 9150;
constexpr int oldnew_walk8 = 9151;
constexpr int oldnew_walk9 = 9152;
constexpr int oldnew_walk10 = 9153;
constexpr int oldnew_walk11 = 9154;
constexpr int oldnew_walk12 = 9155;
constexpr int oldnew_walk13 = 9156;
constexpr int oldnew_walk14 = 9157;
constexpr int oldnew_walk15 = 9158;
constexpr int oldnew_walk16 = 9159;
constexpr int oldnew_walk17 = 9160;
constexpr int oldnew_walk18 = 9161;
constexpr int oldnew_walk19 = 9162;
constexpr int oldnew_walk20 = 9163;
constexpr int oldnew_walk21 = 9164;
constexpr int oldnew_walk22 = 9165;
constexpr int oldnew_walk23 = 9166;
constexpr int oldnew_walk24 = 9167;
constexpr int oldnew_walk25 = 9168;
constexpr int oldnew_walk26 = 9169;
constexpr int oldnew_walk27 = 9170;
constexpr int oldnew_walk28 = 9171;
constexpr int oldnew_walk29 = 9172;
constexpr int oldnew_walk30 = 9173;
constexpr int oldnew_walk31 = 9174;
constexpr int oldnew_walk32 = 9175;
constexpr int oldnew_walk33 = 9176;
constexpr int oldnew_walk34 = 9177;
constexpr int oldnew_walk35 = 9178;
constexpr int oldnew_walk36 = 9179;
constexpr int oldnew_walk37 = 9180;
constexpr int oldnew_walk38 = 9181;
constexpr int oldnew_walk39 = 9182;
constexpr int oldnew_walk40 = 9183;
constexpr int oldnew_walk41 = 9184;
constexpr int oldnew_walk42 = 9185;
constexpr int oldnew_walk43 = 9186;
constexpr int oldnew_walk44 = 9187;
constexpr int oldnew_walk45 = 9188;
constexpr int oldnew_walk46 = 9189;
constexpr int oldnew_attack = 9190;
constexpr int oldnew_thrash1 = 9191;
constexpr int oldnew_thrash2 = 9192;
constexpr int oldnew_thrash3 = 9193;
constexpr int oldnew_thrash4 = 9194;
constexpr int oldnew_thrash5 = 9195;
constexpr int oldnew_thrash6 = 9196;
constexpr int oldnew_thrash7 = 9197;
constexpr int oldnew_thrash8 = 9198;
constexpr int oldnew_thrash9 = 9199;
constexpr int oldnew_thrash10 = 9200;
constexpr int oldnew_thrash11 = 9201;
constexpr int oldnew_thrash12 = 9202;
constexpr int oldnew_thrash13 = 9203;
constexpr int oldnew_thrash14 = 9204;
constexpr int oldnew_thrash15 = 9205;
constexpr int oldnew_death1 = 9206;
constexpr int oldnew_death2 = 9207;
constexpr int oldnew_death3 = 9208;
constexpr int oldnew_death4 = 9209;
constexpr int oldnew_death5 = 9210;
constexpr int oldnew_death6 = 9211;
constexpr int oldnew_death7 = 9212;
constexpr int oldnew_death8 = 9213;
constexpr int oldnew_death9 = 9214;
constexpr int oldnew_death10 = 9215;
constexpr int oldnew_death11 = 9216;
constexpr int oldnew_death12 = 9217;
constexpr int oldnew_death13 = 9218;
constexpr int oldnew_death14 = 9219;
constexpr int oldnew_death15 = 9220;
constexpr int oldnew_death16 = 9221;
constexpr int oldnew_death17 = 9222;
constexpr int oldnew_death18 = 9223;
constexpr int oldnew_death19 = 9224;
constexpr int oldnew_death20 = 9225;
constexpr int oldnew_finale_1 = 9226;
constexpr int MG3_Shub_ThrowGibVec = 9227;
constexpr int oldnew_finale_4 = 9228;
constexpr int oldnew_cleanup_think = 9229;
constexpr int oldnew_cleanup_zombies = 9230;
constexpr int oldnew_cleanup = 9231;
constexpr int MG3_Shub_Wave = 9232;
constexpr int oldnew_pain = 9233;
constexpr int monster_oldone_new_precache = 9234;
constexpr int monster_oldone_new = 9235;
constexpr int oldnew_spam_think2 = 9236;
constexpr int oldnew_spam_think = 9237;
constexpr int oldnew_spam_touch = 9238;
constexpr int oldnew_spam_shot = 9239;
constexpr int MG3_Shub_SpamStep = 9240;
constexpr int spammer_think = 9241;
constexpr int spawn_spammer = 9242;
constexpr int oldnew_swipe = 9243;
constexpr int spawn_swiper = 9244;
constexpr int blast_touch = 9245;
constexpr int blast = 9246;
constexpr int eye_die = 9247;
constexpr int tdeath_boss_touch = 9248;
constexpr int spawn_boss_tdeath = 9249;
constexpr int MG3_Shub_TurretEye = 9250;
constexpr int spawn_blaster = 9251;
constexpr int spawn_vortex = 9252;
constexpr int eye_chase = 9253;
constexpr int eye_pain = 9254;
constexpr int eye_touch = 9255;
constexpr int MG3_Shub_SeekerEye = 9256;
constexpr int spawn_eye = 9257;
constexpr int sphere_mis_touch = 9258;
constexpr int actual_sphere = 9259;
constexpr int spawn_sphere_manager = 9260;
constexpr int sphere_chunk = 9261;
constexpr int spawn_sphere_chunk_manager = 9262;
constexpr int auto_gun = 9263;
constexpr int oldnew_autogun_check = 9264;
constexpr int MG3_Shub_GrenadeHit = 9265;
constexpr int monster_shub_eye = 9266;
constexpr int monster_shub_seeker = 9267;
constexpr int MG3_Shub_SphereDir = 9268;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int monster_use = 2451;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm boss2_death_wav {62008}; // "boss2/death.wav"
constexpr game::StrImm boss2_idle_wav {62021}; // "boss2/idle.wav"
constexpr game::StrImm boss2_pop2_wav {62010}; // "boss2/pop2.wav"
constexpr game::StrImm boss2_sight_wav {53662}; // "boss2/sight.wav"
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g {55413}; // "g"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm mg3_shub_the_player_is_dead {63135}; // "MG3 Shub: the player is dead, no completion\n"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm monster_oldone_new {53860}; // "monster_oldone_new"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm oldnew_child {62059}; // "oldnew_child"
constexpr game::StrImm oldnew_chunks {63160}; // "oldnew_chunks"
constexpr game::StrImm oldnew_eye {63134}; // "oldnew_eye"
constexpr game::StrImm oldnew_spheres {63152}; // "oldnew_spheres"
constexpr game::StrImm oldnew_zombie_cleaner {63136}; // "oldnew_zombie_cleaner"
constexpr game::StrImm owned_mg3_maps_bmodel_b_splash {63133}; // "owned/mg3/maps/bmodel/b_splash.bsp"
constexpr game::StrImm owned_mg3_orb_orb_pain_wav {63068}; // "owned/mg3/orb/orb_pain.wav"
constexpr game::StrImm owned_mg3_progs_diamond_mdl {63132}; // "owned/mg3/progs/diamond.mdl"
constexpr game::StrImm owned_mg3_progs_rogue_plasma_mdl {63097}; // "owned/mg3/progs/rogue/plasma.mdl"
constexpr game::StrImm owned_mg3_progs_rogue_sphere_mdl {63066}; // "owned/mg3/progs/rogue/sphere.mdl"
constexpr game::StrImm owned_mg3_progs_teleporter_eye_mdl {56465}; // "owned/mg3/progs/teleporter_eye.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_oldone_mdl {62020}; // "progs/oldone.mdl"
constexpr game::StrImm spam {63144}; // "spam"
constexpr game::StrImm sphere {63145}; // "sphere"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_shub.qc:63
float MG3_Shub_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Available);
	float t0 = bi::fileexists (qstr::progs_oldone_mdl);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_teleporter_eye_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_sphere_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_plasma_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::fileexists (qstr::owned_mg3_progs_diamond_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::fileexists (qstr::owned_mg3_maps_bmodel_b_splash);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_shub.qc:69
float MG3_Shub_Is (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Is);
	return QCPP_SEQ (E (e)->classname, qstr::monster_oldone_new);
}

// vr_mg3_shub.qc:70
float MG3_Shub_IsChild (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_IsChild);
	return QCPP_SEQ (E (e)->classname, qstr::oldnew_child) || QCPP_SEQ (E (e)->classname, qstr::oldnew_eye);
}

// vr_mg3_shub.qc:85
float MG3_SZombie_Is (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_SZombie_Is);
	return E (e)->mg3_szombie && (E (e)->health > 0.0f);
}

// vr_mg3_shub.qc:89
float MG3_FlatDot (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_FlatDot);
	a.z = 0.0f;
	b.z = 0.0f;
	float t0 = qdot (qbi::normalize (a), qbi::normalize (b));
	return t0;
}

// vr_mg3_shub.qc:99
void MG3_Shub_Beam (Ent self, float te, float id, glm::vec3 from, glm::vec3 to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Beam);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), te);
	qc::WriteEntity (to::everyoneLossy (), self);
	// (Quake VR's beam id: VR_ParseBeamEntity)
	qc::WriteByte (to::everyoneLossy (), id);
	qc::WriteVec3 (to::everyoneLossy (), from);
	qc::WriteVec3 (to::everyoneLossy (), to);
}

// vr_mg3_shub.qc:110
void MG3_Shub_Blast (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Blast);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
	qc::WriteVec3 (to::everyoneLossy (), org);
	qc::WriteByte (to::everyoneLossy (), 244.0f);
	qc::WriteByte (to::everyoneLossy (), 3.0f);
}

// vr_mg3_shub.qc:120
void MG3_Shub_CountMonster ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_CountMonster);
	G->total_monsters = G->total_monsters + 1.0f;
	qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
	qc::WriteByte (to::everyone (), qk::STAT_TOTALMONSTERS);
	qc::WriteLong (to::everyone (), G->total_monsters);
}

// vr_mg3_shub.qc:229
void oldnew_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_attack);
	if (self->mg3_shub_immune != 0.0f)
	{
		return;
	}
	if (qc::mod (self->cnt, 3.0f) != 0.0f)
	{
		if (self->mg3_shub_phase <= 3.0f)
		{
			qc::spawn_sphere_chunk_manager (self, 1.0f);
		}
		else
		{
			qc::spawn_sphere_chunk_manager (self, 2.0f);
			// the prelude
		}
	}
	else if (self->mg3_shub_phase == 0.0f)
	{
		qc::spawn_sphere_chunk_manager (self, 1.0f);
	}
	else if (self->mg3_shub_phase == 1.0f)
	{
		if (self->count == 0.0f)
		{
			qc::spawn_spammer (self);
		}
		else
		{
			qc::spawn_swiper (self);
		}
		self.set (&qfields::count, self->count + 1.0f);
		if (self->count > 1.0f)
		{
			self.set (&qfields::count, 0.0f);
		}
	}
	else if (self->mg3_shub_phase == 2.0f)
	{
		if (self->count == 0.0f)
		{
			qc::spawn_vortex (self);
		}
		else if (self->count == 1.0f)
		{
			qc::spawn_swiper (self);
		}
		else
		{
			qc::spawn_spammer (self);
		}
		self.set (&qfields::count, self->count + 1.0f);
		if (self->count > 2.0f)
		{
			self.set (&qfields::count, 0.0f);
		}
	}
	else if (self->mg3_shub_phase == 3.0f)
	{
		if (self->count == 0.0f)
		{
			qc::spawn_blaster (self);
			// (upstream: the seeker was once the second)
		}
		else
		{
			qc::spawn_swiper (self);
		}
		self.set (&qfields::count, self->count + 1.0f);
		if (self->count > 3.0f)
		{
			self.set (&qfields::count, 0.0f);
		}
	}
	else
	{
		switch (qcpp_case (self->count))
		{
			case 0:
				qc::spawn_spammer (self);
				break;
			case 1:
				qc::spawn_eye (self);
				break;
			case 2:
				qc::spawn_swiper (self);
				break;
			default:
				qc::spawn_blaster (self);
				break;
		}
		self.set (&qfields::count, self->count + 1.0f);
		if (self->count > 3.0f)
		{
			self.set (&qfields::count, 0.0f);
		}
	}
	self.set (&qfields::cnt, self->cnt + 1.0f);
}

// vr_mg3_shub.qc:308
static void oldnew_thrash14_act (Ent self)
{
	QCPP_VM ();
	// void() oldnew_thrash14       =[ $shake14, oldnew_thrash15      ]
	self.set (&qfields::mg3_shub_immune, 1.0f);
	if (G->skill > 2.0f)
	{
		qc::spawn_sphere_manager (self, self->mg3_shub_phase);
		return;
	}
	qc::spawn_sphere_manager (self, 1.0f);
}

// vr_mg3_shub.qc:335
static void oldnew_death15_act (Ent self)
{
	QCPP_VM ();
	// void() oldnew_death15       =[ $shake15, oldnew_death16      ]
	self.set (&qfields::cnt, self->cnt + 1.0f);
	if (self->cnt != 3.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::oldnew_death1));
	}
}

// vr_mg3_shub.qc:349
void oldnew_finale_1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_finale_1);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::mg3_shub_immune, 1.0f);
	self.set (&qfields::cnt, 0.0f);
	game::playFrame (game::Fn (fnum::oldnew_death1), self);
	qc::oldnew_cleanup ();
	if (G->skill > 2.0f)
	{
		qc::spawn_sphere_manager (self, self->mg3_shub_phase);
		return;
	}
	qc::spawn_sphere_manager (self, 1.0f);
}

// vr_mg3_shub.qc:363
void MG3_Shub_ThrowGibVec (glm::vec3 org, glm::vec3 vec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_ThrowGibVec);
	int g_ = bi::spawn ().ofs ();
	Ent (g_).set (&qfields::origin, org);
	float r = qbi::random ();
	if (r < 0.300000012f)
	{
		bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
	}
	else if (r < 0.600000024f)
	{
		bi::setmodel (Ent (g_), qstr::progs_gib2_mdl);
	}
	else
	{
		bi::setmodel (Ent (g_), qstr::progs_gib3_mdl);
	}
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::velocity, vec * (800.0f + (qc::crandom () * 200.0f)));
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (g_).set (&qfields::solid, qk::SOLID_NOT);
	QSETF (g_, fld::avelocity_x, 409564, qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity_y, 409568, qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity_z, 409572, qbi::random () * 600.0f);
	Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (g_).set (&qfields::ltime, G->time);
	Ent (g_).set (&qfields::nextthink, (G->time + 10.0f) + (qbi::random () * 10.0f));
	Ent (g_).set (&qfields::frame, 0.0f);
	Ent (g_).set (&qfields::flags, 0.0f);
	G->mg3_shub_gibs = G->mg3_shub_gibs + 1.0f;
}

// vr_mg3_shub.qc:393
void oldnew_finale_4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_finale_4);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::boss2_pop2_wav, 1.0f, qk::ATTN_NORM);
	if (!QI (G->coop))
	{
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (E (p)->health <= 0.0f)
		{
			bi::dprint (qstr::mg3_shub_the_player_is_dead);
			game::playFrame (game::Fn (fnum::oldnew_idle1));
			return;
		}
	}
	float i = 0.0f;
	while (frame.turn () && (i < 100.0f))
	{
		glm::vec3 vec = qc::MG3_Shub_SphereDir (i);
		if (vec.z > 0.0f)
		{
			qc::MG3_Shub_ThrowGibVec ((E (G->self)->origin + (vec * 64.0f)) + glm::vec3 (0.0f, 0.0f, 48.0f), vec);
		}
		i = i + 1.0f;
	}
	float free = E (G->self)->mg3_shub_free;
	bi::remove (G->self);
	bi::lightstyle (0.0f, qstr::m);
	if (free != 0.0f)
	{
		return;
	}
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	qc::WriteByte (to::everyone (), 3.0f);
	qc::WriteByte (to::everyone (), 3.0f);
	qc::MG3_ShubEnding ();
}

// vr_mg3_shub.qc:432
void oldnew_cleanup_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_cleanup_think);
	if (E (G->self)->takedamage != 0.0f)
	{
		qc::T_Damage (G->self, G->self, G->self, 5000.0f);
		return;
	}
	bi::remove (G->self);
}

// vr_mg3_shub.qc:441
void oldnew_cleanup_zombies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_cleanup_zombies);
	float t0 = F (86366); // (read before written on a path: the VM's slot)
	int f = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	while (frame.turn ())
	{
		if (f)
		{
			t0 = !qc::MG3_SZombie_Is (Ent (f));
		}
		t0 = QF (f) && t0;
		if (!QI (t0))
			break;
		f = bi::find (Ent (f), fld::classname, qstr::monster_zombie).ofs ();
	}
	if (f)
	{
		qc::T_Damage (Ent (f), G->world, G->world, 500.0f);
		game::self ().set (&qfields::nextthink, (G->time + 0.200000003f) + (qbi::random () * 0.5f));
		return;
	}
	// (None left, and she raises no more: made at her death, oldnew_cleanup. It looked again every 1.5 s for good.)
	bi::remove (G->self);
}

// vr_mg3_shub.qc:457
void oldnew_cleanup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_cleanup);
	int f = bi::find (G->world, fld::classname, qstr::oldnew_child).ofs ();
	while (frame.turn () && f)
	{
		Ent (f).set (&qfields::nextthink, G->time + 0.100000001f);
		Ent (f).set (&qfields::think, game::Fn (fnum::oldnew_cleanup_think));
		f = bi::find (Ent (f), fld::classname, qstr::oldnew_child).ofs ();
	}
	f = bi::find (G->world, fld::classname, qstr::oldnew_eye).ofs ();
	while (frame.turn () && f)
	{
		Ent (f).set (&qfields::think, game::Fn (fnum::oldnew_cleanup_think));
		Ent (f).set (&qfields::nextthink, G->time + 0.100000001f);
		f = bi::find (Ent (f), fld::classname, qstr::oldnew_eye).ofs ();
	}
	f = bi::spawn ().ofs ();
	Ent (f).set (&qfields::classname, qstr::oldnew_zombie_cleaner);
	Ent (f).set (&qfields::think, game::Fn (fnum::oldnew_cleanup_zombies));
	Ent (f).set (&qfields::nextthink, G->time + 2.0f);
}

// vr_mg3_shub.qc:480
void MG3_Shub_Wave (game::Str wave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_Wave);
	const Ent self = game::self ();
	if (QCPP_SEQ (wave, qstr::empty))
	{
		return;
	}
	int otarget = self->target.id ();
	self.set (&qfields::target, wave);
	qc::SUB_UseTargets ();
	self.set (&qfields::target, game::Str (otarget));
	G->mg3_shub_waves = G->mg3_shub_waves + 1.0f;
}

// vr_mg3_shub.qc:493
void oldnew_pain (Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_pain);
	const Ent self = game::self ();
	if (self->mg3_shub_immune != 0.0f)
	{
		return;
	}
	float change = 0.0f;
	if (self->mg3_shub_phase == 0.0f)
	{
		change = 1.0f;
		self.set (&qfields::mg3_shub_phase, 1.0f);
	}
	if (self->mg3_shub_phase == 1.0f && self->health < (self->max_health * 0.75f))
	{
		change = 1.0f;
		self.set (&qfields::mg3_shub_phase, 2.0f);
		qc::spawn_eye (self);
		qc::MG3_Shub_Wave (self->wave1);
	}
	if (self->mg3_shub_phase == 2.0f && self->health < (self->max_health * 0.5f))
	{
		change = 1.0f;
		self.set (&qfields::mg3_shub_phase, 3.0f);
		qc::MG3_Shub_Wave (self->wave2);
	}
	if (self->mg3_shub_phase == 3.0f && self->health < (self->max_health * 0.25f))
	{
		change = 1.0f;
		self.set (&qfields::mg3_shub_phase, 4.0f);
		qc::MG3_Shub_Wave (self->wave2);
	}
	if (change != 0.0f)
	{
		self.set (&qfields::mg3_shub_immune, 1.0f);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::owned_mg3_orb_orb_pain_wav, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::pain_finished, G->time + 2.0999999f);
		game::playFrame (game::Fn (fnum::oldnew_thrash1));
	}
}

// vr_mg3_shub.qc:531
void monster_oldone_new_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_oldone_new_precache);
	bi::precache_model (qstr::progs_oldone_mdl);
	bi::precache_model (qstr::owned_mg3_progs_rogue_plasma_mdl);
	bi::precache_model (qstr::owned_mg3_maps_bmodel_b_splash);
	bi::precache_model (qstr::owned_mg3_progs_rogue_sphere_mdl);
	bi::precache_model (qstr::owned_mg3_progs_teleporter_eye_mdl);
	bi::precache_model (qstr::owned_mg3_progs_diamond_mdl);
	bi::precache_sound (qstr::boss2_death_wav);
	bi::precache_sound (qstr::boss2_idle_wav);
	bi::precache_sound (qstr::boss2_sight_wav);
	bi::precache_sound (qstr::boss2_pop2_wav);
	bi::precache_sound (qstr::misc_power_wav);
	bi::precache_sound (qstr::owned_mg3_orb_orb_pain_wav);
	bi::precache_sound (qstr::weapons_spike2_wav);
	bi::precache_sound (qstr::weapons_grenade_wav);
	bi::precache_sound (qstr::weapons_lhit_wav);
	bi::precache_sound (qstr::weapons_lstart_wav);
	qc::MG3_SZombie_Precache ();
}

/*QUAKED monster_oldone_new (1 0 0) (-128 -128 -24) (128 128 256) X X X X X X X Tiny_box
Dawn of the Machine's Shub-Niggurath (needs the owned Dawn of the Machine data, else nothing spawns): 12000 health, killable. She faces you, firing volleys of diamonds, autoguns and, by her phase (her first wound, then under 3/4, 1/2 and 1/4 of her health), lobbed plasma, a sweeping lightning beam, eyes that spiral spheres at you and a seeker eye; she raises shub zombies at the map's info_szombie_spawn. Killed: the final text, then the credits. 'wave1': fired at phase 2; 'wave2': at phases 3 and 4.
*/
// vr_mg3_shub.qc:555
void monster_oldone_new (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_oldone_new);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_Shub_Available (), qstr::dawn_of_the_machine)))
	{
		return;
	}
	qc::monster_oldone_new_precache ();
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (self, qstr::progs_oldone_mdl);
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		bi::setsize (self, glm::vec3 (1.0f, 1.0f, -24.0f), glm::vec3 (1.0f, 1.0f, 0.0f));
	}
	else
	{
		bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
	}
	self.set (&qfields::health, 12000.0f);
	self.set (&qfields::max_health, self->health);
	self.set (&qfields::think, game::Fn (fnum::oldnew_idle1));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::flags, qk::FL_MONSTER);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	self.set (&qfields::th_pain, game::Fn (fnum::oldnew_pain));
	self.set (&qfields::th_die, game::Fn (fnum::oldnew_finale_1));
	self.set (&qfields::th_walk, game::Fn (fnum::SUB_Null));
	self.set (&qfields::use, game::Fn (fnum::monster_use));
	self.set (&qfields::th_run, game::Fn (fnum::oldnew_walk1));
	self.set (&qfields::yaw_speed, 10.0f);
	self.set (&qfields::ideal_yaw, qdot (self->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	qc::monster_add_to_counter (self);
}

// vr_mg3_shub.qc:598
void oldnew_spam_think2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_spam_think2);
	qc::MG3_Shub_Blast (E (G->self)->origin);
	qc::T_RadiusDamage (G->self, G->self, 100.0f, G->world);
	G->mg3_shub_spamblasts = G->mg3_shub_spamblasts + 1.0f;
	bi::remove (G->self);
}

// vr_mg3_shub.qc:606
void oldnew_spam_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_spam_think);
	qc::MG3_Shub_Beam (self, TE_LIGHTNING1, 0.0f, self->origin, self->origin + glm::vec3 (0.0f, 0.0f, 500.0f));
	self.set (&qfields::think, game::Fn (fnum::oldnew_spam_think2));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg3_shub.qc:613
void oldnew_spam_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_spam_touch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (G->other == G->world)
	{
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		glm::vec3 v0 = glm::vec3 (0.0f, 360.0f, 0.0f) * qbi::random ();
		game::self ().set (&qfields::angles, v0);
		game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		bi::setmodel (G->self, qstr::owned_mg3_maps_bmodel_b_splash);
		game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
		game::self ().set (&qfields::think, game::Fn (fnum::oldnew_spam_think));
		game::self ().set (&qfields::nextthink, G->time + 2.0f);
		return;
	}
	if (E (G->other)->health != 0.0f)
	{
		// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
		qc::T_Damage (G->other, Ent (QI (E (G->self)->owner.bits ())), G->self, 10.0f);
		G->mg3_shub_spamhits = G->mg3_shub_spamhits + 1.0f;
		bi::remove (G->self);
	}
	else if (constexpr float solidBsp = 4.0f; E (G->other)->solid == solidBsp)
	{
		bi::remove (G->self); // (stopped by a door or a lift: it lay there for good, neither armed nor gone)
	}
}

// vr_mg3_shub.qc:637
void oldnew_spam_shot (Ent self, glm::vec3 offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_spam_shot);
	glm::vec3 vec = self->angles;
	vec.y = vec.y + (offset.y * 6.0f);
	bi::makevectors (vec);
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::owner, self->owner);
	Ent (m).set (&qfields::classname, qstr::spam);
	qc::VR_AI_Tag (self, Ent (m));
	bi::setmodel (Ent (m), qstr::owned_mg3_progs_rogue_plasma_mdl);
	bi::setorigin (Ent (m), (self->origin + glm::vec3 (0.0f, 0.0f, 50.0f)) + (G->v_forward * 48.0f));
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (m).set (&qfields::touch, game::Fn (fnum::oldnew_spam_touch));
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_grenade_wav, 1.0f, qk::ATTN_NORM);
	Ent (m).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (m).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	float oomph = qbi::vlen (E (self->enemy)->origin - self->origin) * 0.800000012f;
	if (oomph < 200.0f)
	{
		oomph = 200.0f;
	}
	glm::vec3 v0 = G->v_forward * (oomph + (25.0f * self->count));
	Ent (m).set (&qfields::velocity, v0);
	QSETF (m, fld::velocity_z, 410041, 200.0f);
	self.set (&qfields::count, self->count + 1.0f);
	G->mg3_shub_spam = G->mg3_shub_spam + 1.0f;
}

// vr_mg3_shub.qc:665
float MG3_Shub_SpamStep (float n)
{
	const FnFrame frame (fnum::MG3_Shub_SpamStep);
	if (n == 1.0f)
	{
		return 1.0f;
	}
	if (n == 2.0f)
	{
		return -3.0f;
	}
	if (n == 3.0f)
	{
		return 2.0f;
	}
	if (n == 4.0f)
	{
		return -2.0f;
	}
	if (n == 5.0f)
	{
		return 3.0f;
	}
	if (n == 6.0f)
	{
		return -1.0f;
	}
	if (n == 7.0f)
	{
		return 4.0f;
	}
	if (n == 8.0f)
	{
		return 2.0f;
	}
	if (n == 9.0f)
	{
		return -1.0f;
	}
	if (n == 10.0f)
	{
		return -3.0f;
	}
	if (n == 11.0f)
	{
		return 2.0f;
	}
	if (n == 12.0f)
	{
		return -4.0f;
	}
	return 0.0f;
}

// vr_mg3_shub.qc:682
void spammer_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spammer_think);
	if (self->owner)
	{
		glm::vec3 v0 = E (self->owner)->angles;
		self.set (&qfields::angles, v0);
	}
	if (self->count > 12.0f)
	{
		bi::remove (self);
		return;
	}
	qc::oldnew_spam_shot (self, glm::vec3 (0.0f, 1.0f, 0.0f) * qc::MG3_Shub_SpamStep (self->count));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg3_shub.qc:695
void spawn_spammer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_spammer);
	int s = bi::spawn ().ofs ();
	Ent (s).set (&qfields::classname, qstr::oldnew_child);
	bi::setorigin (Ent (s), self->origin);
	Ent (s).set (&qfields::think, game::Fn (fnum::spammer_think));
	Ent (s).set (&qfields::owner, self);
	if (self->enemy)
	{
		Ent (s).set (&qfields::enemy, self->enemy);
	}
	else
	{
		Ent (s).set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	}
	Ent (s).set (&qfields::nextthink, G->time + 0.100000001f);
	G->mg3_shub_spammers = G->mg3_shub_spammers + 1.0f;
}

// vr_mg3_shub.qc:714
void oldnew_swipe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_swipe);
	float t1;
	float a = E (G->self)->count / 50.0f;
	a = a * a;
	if (!QI (E (G->self)->aflag))
	{
		t1 = a * 180.0f;
		a = -60.0f + t1;
	}
	else
	{
		t1 = a * 180.0f;
		a = 60.0f - t1;
	}
	glm::vec3 ang = E (G->self)->angles;
	ang.y = ang.y + a;
	bi::makevectors (ang);
	glm::vec3 org = E (G->self)->origin + (G->v_forward * 130.0f);
	bi::traceline (org, E (G->self)->origin + (G->v_forward * 1000.0f), 0.0f, G->self);
	if (G->trace_ent)
	{
		t1 = E (G->trace_ent)->health != 0.0f;
	}
	if (G->trace_ent.bits () && t1)
	{
		if (qc::MG3_SZombie_Is (G->trace_ent) != 0.0f)
		{
			qc::T_Damage (G->trace_ent, Ent (QI (E (G->self)->owner.bits ())), Ent (QI (E (G->self)->owner.bits ())), 100.0f);
		}
		else
		{
			qc::T_Damage (G->trace_ent, Ent (QI (E (G->self)->owner.bits ())), Ent (QI (E (G->self)->owner.bits ())), 25.0f);
		}
	}
	if (qc::mod (E (G->self)->count, 2.0f) == 0.0f)
	{
		qc::MG3_Shub_Beam (game::self (), TE_LIGHTNING3, 0.0f, org, G->trace_endpos);
	}
	if (E (G->self)->t_width < G->time)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	if (E (G->self)->count > 50.0f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::SUB_Remove));
	}
	game::self ().set (&qfields::nextthink, G->time + 0.0250000004f);
}

// vr_mg3_shub.qc:752
void spawn_swiper (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_swiper);
	int s = bi::spawn ().ofs ();
	Ent (s).set (&qfields::classname, qstr::oldnew_child);
	Ent (s).set (&qfields::think, game::Fn (fnum::oldnew_swipe));
	Ent (s).set (&qfields::nextthink, G->time + 0.0250000004f);
	Ent (s).set (&qfields::count, 0.0f);
	bi::setorigin (Ent (s), self->origin);
	Ent (s).set (&qfields::angles, self->angles);
	Ent (s).set (&qfields::owner, self);
	qc::sound (self, qk::CHAN_AUTO, qstr::weapons_lstart_wav, 1.0f, qk::ATTN_NORM);
	Ent (s).set (&qfields::aflag, self->aflag);
	self.set (&qfields::aflag, !self->aflag);
	G->mg3_shub_swipers = G->mg3_shub_swipers + 1.0f;
}

// vr_mg3_shub.qc:772
void blast_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::blast_touch);
	if (G->other == G->world)
	{
		bi::remove (G->self);
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::sphere))
	{
		return;
	}
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (qc::MG3_Shub_Is (G->other) != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	if (E (G->other)->health != 0.0f)
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 15.0f);
	}
	bi::remove (G->self);
}

// vr_mg3_shub.qc:796
void blast ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::blast);
	if (qc::MG3_Shub_Is (Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		// (upstream: "accidentally set itself as its enemy")
		game::self ().set (&qfields::enemy, G->world);
	}
	if (QCPP_ENOT (E (G->self)->enemy) || QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player))
	{
		game::self ().set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	}
	glm::vec3 vec = qbi::normalize (E (E (G->self)->enemy)->origin - E (G->self)->origin);
	glm::vec3 cross = qc::VR_Cross (vec, glm::vec3 (0.0f, 0.0f, 1.0f));
	vec = qbi::normalize (vec + (((qbi::cos (E (G->self)->count * 15.0f) * 0.5f) * E (G->self)->aflag) * cross));
	bi::vectoangles (vec);
	QSETV3 (G->self, fld::angles, 410328, QV (OFS_RETURN));
	int m = qc::launch_spike (E (G->self)->origin + (vec * 8.0f), vec).ofs ();
	Ent (m).set (&qfields::touch, game::Fn (fnum::blast_touch));
	Ent (m).set (&qfields::owner, G->self);
	bi::setmodel (Ent (m), qstr::owned_mg3_progs_rogue_sphere_mdl);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (m).set (&qfields::velocity, vec * 500.0f);
	glm::vec3 v0 = glm::vec3 (300.0f, 300.0f, 300.0f) * qc::crandom ();
	QSETV3 (m, fld::avelocity_x, 410358, v0);
	G->mg3_shub_blasts = G->mg3_shub_blasts + 1.0f;
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	if (E (G->self)->count > 72.0f)
	{
		qc::T_Damage (G->self, G->world, G->world, 500.0f);
	}
}

// vr_mg3_shub.qc:824
void eye_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::eye_die);
	qc::MG3_Shub_Blast (self->origin);
	bi::remove (self);
}

// vr_mg3_shub.qc:830
void tdeath_boss_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tdeath_boss_touch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::player) || qc::MG3_Shub_Is (G->other))
	{
		if (E (G->other)->invincible_finished > G->time)
		{
			game::self ().set (&qfields::classname, qstr::teledeath2);
		}
		if (QI (QCPP_SNE (E (E (G->self)->owner)->classname, qstr::player)))
		{
			qc::T_Damage (Ent (QI (E (G->self)->owner.bits ())), G->self, G->self, 50000.0f);
			return;
		}
	}
	if (E (G->other)->health != 0.0f)
	{
		qc::T_Damage (G->other, G->self, G->self, 50000.0f);
	}
}

// vr_mg3_shub.qc:850
void spawn_boss_tdeath (glm::vec3 org, Ent death_owner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_boss_tdeath);
	int death = bi::spawn ().ofs ();
	Ent (death).set (&qfields::classname, qstr::teledeath);
	Ent (death).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (death).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (death).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setsize (Ent (death),
	             E (death_owner)->mins - glm::vec3 (1.0f, 1.0f, 1.0f),
	             E (death_owner)->maxs + glm::vec3 (1.0f, 1.0f, 1.0f));
	bi::setorigin (Ent (death), org);
	Ent (death).set (&qfields::touch, game::Fn (fnum::tdeath_boss_touch));
	Ent (death).set (&qfields::nextthink, G->time + 0.200000003f);
	Ent (death).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (death).set (&qfields::owner, death_owner);
	// make sure even still objects get hit
	G->force_retouch = 2.0f;
}

// vr_mg3_shub.qc:867
Ent MG3_Shub_TurretEye (Ent self, glm::vec3 org, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_TurretEye);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, qstr::oldnew_child);
	bi::setorigin (Ent (e), org);
	bi::setmodel (Ent (e), qstr::owned_mg3_progs_teleporter_eye_mdl);
	Ent (e).set (&qfields::solid, qk::SOLID_SLIDEBOX);
	Ent (e).set (&qfields::th_die, game::Fn (fnum::eye_die));
	Ent (e).set (&qfields::th_run, game::Fn (fnum::blast));
	Ent (e).set (&qfields::movetype, qk::MOVETYPE_STEP);
	// e.flags = FL_MONSTER | FL_FLY;
	Ent (e).set (&qfields::flags, 33.0f);
	bi::setsize (Ent (e), qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	qc::spawn_boss_tdeath (org, Ent (e));
	Ent (e).set (&qfields::health, 120.0f);
	Ent (e).set (&qfields::max_health, 120.0f);
	Ent (e).set (&qfields::takedamage, qk::DAMAGE_AIM);
	qc::MG3_Shub_CountMonster ();
	Ent (e).set (&qfields::owner, self);
	Ent (e).set (&qfields::angles, self->angles);
	qc::spawn_tfog (org);
	Ent (e).set (&qfields::aflag, side);
	Ent (e).set (&qfields::count, 0.0f);
	Ent (e).set (&qfields::think, game::Fn (fnum::blast));
	Ent (e).set (&qfields::nextthink, G->time + 2.0f);
	return Ent (e);
}

// vr_mg3_shub.qc:894
void spawn_blaster (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_blaster);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin + (G->v_right * 300.0f);
	v0 = v0 + (G->v_up * 80.0f);
	qc::MG3_Shub_TurretEye (self, v0 + (G->v_forward * 200.0f), 1.0f);
	v0 = self->origin - (G->v_right * 300.0f);
	v0 = v0 + (G->v_up * 80.0f);
	qc::MG3_Shub_TurretEye (self, v0 + (G->v_forward * 200.0f), -1.0f);
	G->mg3_shub_blasters = G->mg3_shub_blasters + 1.0f;
}

// vr_mg3_shub.qc:902
void spawn_vortex (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_vortex);
	float ternary;
	bi::makevectors (self->angles);
	if (self->ammo_cells != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	float side = ternary;
	glm::vec3 v0 = self->origin + ((G->v_right * side) * 300.0f);
	v0 = v0 + (G->v_up * 80.0f);
	int v = qc::MG3_Shub_TurretEye (self, v0 + (G->v_forward * 200.0f), side).ofs ();
	Ent (v).set (&qfields::enemy, self->enemy);
	self.set (&qfields::ammo_cells, 1.0f - self->ammo_cells);
	G->mg3_shub_vortices = G->mg3_shub_vortices + 1.0f;
}

// vr_mg3_shub.qc:916
void eye_chase (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::eye_chase);
	self.set (&qfields::speed, qbi::vlen (self->velocity));
	if (self->speed < 300.0f)
	{
		self.set (&qfields::speed, self->speed + 10.0f);
	}
	glm::vec3 v = qbi::normalize (E (self->enemy)->origin - self->origin);
	glm::vec3 v0 = v * 0.300000012f;
	glm::vec3 v1 = qbi::normalize (self->velocity) * 0.699999988f;
	self.set (&qfields::velocity, v0 + v1);
	if (self->origin.z < (E (self->enemy)->origin.z + 32.0f))
	{
		QSETF (self, fld::velocity_z, 410581, 0.0f);
		self.set (&qfields::velocity, qbi::normalize (self->velocity));
	}
	self.set (&qfields::angles, bi::vectoangles (self->velocity));
	v0 = self->velocity * self->speed;
	self.set (&qfields::velocity, v0);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (qc::mod (self->count, 2.0f) == 0.0f)
	{
		self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
		qc::sound (self, qk::CHAN_VOICE, qstr::misc_power_wav, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::count, self->count + 1.0f);
}

// vr_mg3_shub.qc:941
void eye_pain (Ent self, Ent attacker, float take)
{
	const FnFrame frame (fnum::eye_pain);
	glm::vec3 v = self->origin - E (attacker)->origin;
	v.z = 0.0f;
	glm::vec3 v0 = qbi::normalize (v) * 0.800000012f;
	v = v0 + glm::vec3 (0.0f, 0.0f, 0.200000003f);
	self.set (&qfields::velocity, self->velocity + ((v * take) * 10.0f));
}

// vr_mg3_shub.qc:949
void eye_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eye_touch);
	if (G->other == G->world)
	{
		return;
	}
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, 0.0f);
	if (E (G->other)->health != 0.0f)
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 500.0f);
	}
	qc::VR_Proj_End ();
}

// vr_mg3_shub.qc:961
Ent MG3_Shub_SeekerEye (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_SeekerEye);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, qstr::oldnew_eye);
	qc::spawn_tfog (org);
	bi::setorigin (Ent (e), org);
	bi::setmodel (Ent (e), qstr::owned_mg3_progs_teleporter_eye_mdl);
	bi::setsize (Ent (e), qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	Ent (e).set (&qfields::solid, qk::SOLID_SLIDEBOX);
	Ent (e).set (&qfields::movetype, qk::MOVETYPE_FLY);
	// (a projectile: it meets corpses, gibs, knocked-down bodies: weapons.qc)
	qc::VR_Proj_Mark (Ent (e));
	Ent (e).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (e).set (&qfields::think, game::Fn (fnum::eye_chase));
	Ent (e).set (&qfields::th_run, game::Fn (fnum::eye_chase));
	Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
	Ent (e).set (&qfields::th_pain, game::Fn (fnum::eye_pain));
	Ent (e).set (&qfields::owner, self);
	Ent (e).set (&qfields::speed, 100.0f);
	Ent (e).set (&qfields::health, 300.0f);
	Ent (e).set (&qfields::max_health, 300.0f);
	Ent (e).set (&qfields::th_die, game::Fn (fnum::eye_die));
	Ent (e).set (&qfields::touch, game::Fn (fnum::eye_touch));
	Ent (e).set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	return Ent (e);
}

// vr_mg3_shub.qc:987
void spawn_eye (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_eye);
	qc::MG3_Shub_SeekerEye (self, self->origin + glm::vec3 (0.0f, 0.0f, 300.0f));
	G->mg3_shub_eyes = G->mg3_shub_eyes + 1.0f;
}

// vr_mg3_shub.qc:996
void sphere_mis_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_mis_touch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	int t0 = QI (qc::MG3_Shub_IsChild (G->other));
	if (!(QF (t0) != 0.0f))
	{
		F (OFS_RETURN) = qc::MG3_SZombie_Is (G->other);
	}
	if (QF (t0) || F (OFS_RETURN))
	{
		bi::remove (G->self);
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	if (E (G->other)->takedamage != 0.0f)
	{
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 18.0f);
	}
	bi::remove (G->self);
}

// vr_mg3_shub.qc:1019
void actual_sphere ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::actual_sphere);
	const Ent self = game::self ();
	if (!self->enemy)
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	}
	bi::makevectors (self->angles);
	glm::vec3 vec = G->v_forward;
	float i = 0.0f;
	while (frame.turn () && (i < 100.0f))
	{
		glm::vec3 org = qc::MG3_Shub_SphereDir (i);
		glm::vec3 v0 = vec * 0.649999976f;
		glm::vec3 v1 = qbi::normalize (org) * 0.349999994f;
		glm::vec3 vec2 = v0 + v1;
		int m = qc::launch_spike ((self->origin + glm::vec3 (0.0f, 0.0f, 32.0f)) + (org * 32.0f), vec2).ofs ();
		Ent (m).set (&qfields::owner, self->owner);
		Ent (m).set (&qfields::touch, game::Fn (fnum::sphere_mis_touch));
		Ent (m).set (&qfields::velocity, vec2 * 800.0f);
		Ent (m).set (&qfields::dmg, 18.0f);
		bi::setmodel (Ent (m), qstr::owned_mg3_progs_rogue_sphere_mdl);
		bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		i = i + 1.0f;
	}
	G->mg3_shub_spheres = G->mg3_shub_spheres + 1.0f;
	self.set (&qfields::count, self->count - 1.0f);
	if (self->count > 0.0f)
	{
		self.set (&qfields::nextthink, G->time + 0.800000012f);
		if (self->aflag != 0.0f)
		{
			self.set (&qfields::angles, self->angles + glm::vec3 (0.0f, 20.0f, 0.0f));
			return;
		}
		self.set (&qfields::angles, self->angles - glm::vec3 (0.0f, 20.0f, 0.0f));
		return;
	}
	bi::remove (G->self);
}

// vr_mg3_shub.qc:1054
void spawn_sphere_manager (Ent self, float max_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_sphere_manager);
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::classname, qstr::oldnew_spheres);
	bi::setorigin (Ent (m), self->origin);
	Ent (m).set (&qfields::owner, self);
	if (!self->enemy)
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	}
	glm::vec3 vec = E (self->enemy)->origin - self->origin;
	vec.z = 0.0f;
	vec = qbi::normalize (vec);
	bi::makevectors (self->angles);
	QSETV (OFS_RETURN, qc::VR_Cross (vec, glm::vec3 (0.0f, 0.0f, 1.0f)));
	int t1 = QI (qc::MG3_FlatDot (G->v_right, QV (OFS_RETURN)) > 1.0f);
	Ent (m).set (&qfields::aflag, QF (t1));
	Ent (m).set (&qfields::angles, bi::vectoangles (vec));
	Ent (m).set (&qfields::count, max_);
	Ent (m).set (&qfields::think, game::Fn (fnum::actual_sphere));
	Ent (m).set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg3_shub.qc:1075
void sphere_chunk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_chunk);
	const Ent self = game::self ();
	float t1 = F (77512); // (read before written on a path: the VM's slot)
	glm::vec3 attack = E (self->enemy)->origin - self->origin;
	attack.z = 0.0f;
	attack = qbi::normalize (attack);
	self.set (&qfields::angles, bi::vectoangles (attack));
	bi::makevectors (self->angles + glm::vec3 (0.0f, 22.5f, 0.0f));
	glm::vec3 exclude1 = G->v_forward;
	bi::makevectors (self->angles - glm::vec3 (0.0f, 22.5f, 0.0f));
	glm::vec3 exclude2 = G->v_forward;
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
	float y = -1.0f;
	while (frame.turn () && (y < 1.0f))
	{
		float x = 0.0f;
		while (frame.turn () && (x < 45.0f))
		{
			bi::makevectors (self->angles + ((glm::vec3 (0.0f, 1.0f, 0.0f) * x) * 8.0f));
			int t0 = QI (qc::MG3_FlatDot (G->v_forward, attack) > 0.5f);
			if (t0)
			{
				t1 = !((qc::MG3_FlatDot (G->v_forward, exclude1) > 0.985000014f) ||
				       (qc::MG3_FlatDot (G->v_forward, exclude2) > 0.985000014f));
			}
			if (QF (t0) && t1)
			{
				int m = qc::launch_spike (((self->origin + (G->v_forward * 64.0f)) + ((G->v_up * y) * 16.0f)) +
				                              glm::vec3 (0.0f, 0.0f, 8.0f),
				                          G->v_forward * 200.0f)
				            .ofs ();
				t1 = QF (QCPP_ADDRESS (m, fld::owner, 410943));
				QCPP_STOREP (QI (t1), self->owner);
				Ent (m).set (&qfields::touch, game::Fn (fnum::sphere_mis_touch));
				bi::setmodel (Ent (m), qstr::owned_mg3_progs_diamond_mdl);
				bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				Ent (m).set (&qfields::velocity, qbi::normalize (E (m)->velocity) * 400.0f);
				QSETV3 (m, fld::avelocity_x, 410959, glm::vec3 (0.0f, 0.0f, -100.0f));
			}
			x = x + 1.0f;
		}
		t1 = QF (QCPP_ADDRESS (G->self, fld::angles_y, 410965));
		QCPP_STOREP (QI (t1), QI (self->angles.y + 4.0f));
		y = y + 1.0f;
	}
	G->mg3_shub_chunks = G->mg3_shub_chunks + 1.0f;
	self.set (&qfields::count, self->count + 1.0f);
	if (self->count > self->cnt)
	{
		bi::remove (G->self);
	}
}

// vr_mg3_shub.qc:1118
void spawn_sphere_chunk_manager (Ent self, float max_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_sphere_chunk_manager);
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::classname, qstr::oldnew_chunks);
	bi::setorigin (Ent (m), self->origin);
	Ent (m).set (&qfields::aflag, 1.0f);
	Ent (m).set (&qfields::owner, self);
	Ent (m).set (&qfields::wait, 22.5f);
	Ent (m).set (&qfields::delay, 0.800000012f);
	Ent (m).set (&qfields::angles, self->angles);
	Ent (m).set (&qfields::count, 0.0f);
	Ent (m).set (&qfields::cnt, max_);
	if (self->enemy)
	{
		Ent (m).set (&qfields::enemy, self->enemy);
	}
	else
	{
		Ent (m).set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	}
	Ent (m).set (&qfields::think, game::Fn (fnum::sphere_chunk));
	Ent (m).set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg3_shub.qc:1142
void auto_gun (glm::vec3 org, float a)
{
	QCPP_VM ();
	const FnFrame frame (fnum::auto_gun);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	glm::vec3 vec = qbi::normalize (E (p)->origin - org);
	if (a != 0.0f)
	{
		glm::vec3 v0 = qc::VR_Cross (vec, glm::vec3 (0.0f, 0.0f, 1.0f)) * a;
		vec = v0 + (vec * (1.0f - qbi::fabs (a)));
	}
	int m = qc::launch_spike (org, vec).ofs ();
	Ent (m).set (&qfields::owner, G->self);
	Ent (m).set (&qfields::touch, game::Fn (fnum::sphere_mis_touch));
	if (a == 0.0f)
	{
		Ent (m).set (&qfields::velocity, vec * 600.0f);
	}
	else
	{
		Ent (m).set (&qfields::velocity, vec * 800.0f);
	}
	bi::setmodel (Ent (m), qstr::owned_mg3_progs_rogue_sphere_mdl);
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	G->mg3_shub_autogun = G->mg3_shub_autogun + 1.0f;
}

// vr_mg3_shub.qc:1160
void oldnew_autogun_check (float b, float a, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::oldnew_autogun_check);
	const Ent self = game::self ();
	if (self->mg3_shub_immune != 0.0f)
	{
		return;
	}
	if (c > (self->mg3_shub_phase + 2.0f))
	{
		return;
	}
	if (G->skill == 0.0f)
	{
		return;
	}
	if (c > (G->skill + 1.0f))
	{
		return;
	}
	bi::makevectors (self->angles);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
	qc::auto_gun ((self->origin + glm::vec3 (0.0f, 0.0f, 80.0f)) + ((G->v_right * b) * 64.0f), a);
}

// vr_mg3_shub.qc:1177
void MG3_Shub_GrenadeHit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Shub_GrenadeHit);
	float dmg = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_grenade, 120.0f);
	qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), dmg, G->other);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

/*QUAKED monster_shub_eye (1 0 0) (-32 -32 -24) (32 32 64)
One of Dawn of the Machine's Shub's eyes (needs the owned Dawn of the Machine data, else nothing spawns): it hangs where it is and after 2 s spirals 72 spheres at you (15 each), then bursts. 120 health.
*/
// vr_mg3_shub.qc:1195
void monster_shub_eye (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shub_eye);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_Shub_Available (), qstr::dawn_of_the_machine)))
	{
		return;
	}
	qc::monster_oldone_new_precache ();
	int e = self.ofs ();
	Ent (e).set (&qfields::classname, qstr::oldnew_child);
	bi::setmodel (Ent (e), qstr::owned_mg3_progs_teleporter_eye_mdl);
	Ent (e).set (&qfields::solid, qk::SOLID_SLIDEBOX);
	Ent (e).set (&qfields::th_die, game::Fn (fnum::eye_die));
	Ent (e).set (&qfields::th_run, game::Fn (fnum::blast));
	Ent (e).set (&qfields::movetype, qk::MOVETYPE_STEP);
	// e.flags = FL_MONSTER | FL_FLY;
	Ent (e).set (&qfields::flags, 33.0f);
	bi::setsize (Ent (e), qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	Ent (e).set (&qfields::health, 120.0f);
	Ent (e).set (&qfields::max_health, 120.0f);
	Ent (e).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (e).set (&qfields::aflag, 1.0f);
	Ent (e).set (&qfields::count, 0.0f);
	Ent (e).set (&qfields::think, game::Fn (fnum::blast));
	Ent (e).set (&qfields::nextthink, G->time + 2.0f);
	qc::monster_add_to_counter (self);
}

/*QUAKED monster_shub_seeker (1 0 0) (-32 -32 -24) (32 32 64)
Dawn of the Machine's Shub's seeker eye (needs the owned Dawn of the Machine data, else nothing spawns): it chases you, faster and faster (up to 300), and its touch does 500. 300 health; not counted.
*/
// vr_mg3_shub.qc:1228
void monster_shub_seeker (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shub_seeker);
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_Shub_Available (), qstr::dawn_of_the_machine)))
	{
		return;
	}
	qc::monster_oldone_new_precache ();
	int e = self.ofs ();
	Ent (e).set (&qfields::classname, qstr::oldnew_eye);
	bi::setmodel (Ent (e), qstr::owned_mg3_progs_teleporter_eye_mdl);
	bi::setsize (Ent (e), qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	Ent (e).set (&qfields::solid, qk::SOLID_SLIDEBOX);
	Ent (e).set (&qfields::movetype, qk::MOVETYPE_FLY);
	Ent (e).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (e).set (&qfields::think, game::Fn (fnum::eye_chase));
	Ent (e).set (&qfields::th_run, game::Fn (fnum::eye_chase));
	Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
	Ent (e).set (&qfields::th_pain, game::Fn (fnum::eye_pain));
	Ent (e).set (&qfields::speed, 100.0f);
	Ent (e).set (&qfields::health, 300.0f);
	Ent (e).set (&qfields::max_health, 300.0f);
	Ent (e).set (&qfields::th_die, game::Fn (fnum::eye_die));
	Ent (e).set (&qfields::touch, game::Fn (fnum::eye_touch));
	Ent (e).set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
}

// vr_mg3_shub.qc:1258
glm::vec3 MG3_Shub_SphereDir (float index)
{
	const FnFrame frame (fnum::MG3_Shub_SphereDir);
	switch (qcpp_case (index))
	{
		case 0:
			return glm::vec3 (0.0560000017f, 0.129999995f, -0.99000001f);
		case 1:
			return glm::vec3 (0.141000003f, 0.0f, 0.99000001f);
		case 2:
			return glm::vec3 (-0.179000005f, -0.164000005f, 0.970000029f);
		case 3:
			return glm::vec3 (0.0270000007f, 0.31099999f, 0.949999988f);
		case 4:
			return glm::vec3 (0.224000007f, -0.291999996f, 0.930000007f);
		case 5:
			return glm::vec3 (-0.407999992f, 0.0719999969f, 0.910000026f);
		case 6:
			return glm::vec3 (0.38499999f, 0.245000005f, 0.889999986f);
		case 7:
			return glm::vec3 (-0.128000006f, -0.476000011f, 0.870000005f);
		case 8:
			return glm::vec3 (-0.243000001f, 0.467000008f, 0.850000024f);
		case 9:
			return glm::vec3 (0.523999989f, -0.191f, 0.829999983f);
		case 10:
			return glm::vec3 (-0.541999996f, -0.224000007f, 0.810000002f);
		case 11:
			return glm::vec3 (0.25999999f, 0.555000007f, 0.790000021f);
		case 12:
			return glm::vec3 (0.191f, -0.609000027f, 0.769999981f);
		case 13:
			return glm::vec3 (-0.572000027f, 0.331999987f, 0.75f);
		case 14:
			return glm::vec3 (0.667999983f, 0.147f, 0.730000019f);
		case 15:
			return glm::vec3 (-0.405000001f, -0.575999975f, 0.709999979f);
		case 16:
			return glm::vec3 (-0.0930000022f, 0.717999995f, 0.689999998f);
		case 17:
			return glm::vec3 (0.568000019f, -0.477999985f, 0.670000017f);
		case 18:
			return glm::vec3 (-0.759000003f, -0.0309999995f, 0.649999976f);
			// (upstream's "oops")
		case 19:
			return glm::vec3 (-0.222000003f, -0.100000001f, -0.970000029f);
		case 20:
			return glm::vec3 (0.550000012f, 0.547999978f, 0.629999995f);
		case 21:
			return glm::vec3 (-0.0370000005f, -0.791000009f, 0.610000014f);
		case 22:
			return glm::vec3 (-0.51700002f, 0.620000005f, 0.589999974f);
		case 23:
			return glm::vec3 (0.81400001f, -0.109999999f, 0.569999993f);
		case 24:
			return glm::vec3 (-0.68599999f, -0.476999998f, 0.550000012f);
		case 25:
			return glm::vec3 (0.186000004f, 0.827000022f, 0.529999971f);
		case 26:
			return glm::vec3 (0.428000003f, -0.745999992f, 0.50999999f);
		case 27:
			return glm::vec3 (-0.829999983f, 0.264999986f, 0.49000001f);
		case 28:
			return glm::vec3 (0.800999999f, 0.370000005f, 0.469999999f);
		case 29:
			return glm::vec3 (-0.344999999f, -0.824000001f, 0.449999988f);
		case 30:
			return glm::vec3 (-0.305999994f, 0.850000024f, 0.430000007f);
		case 31:
			return glm::vec3 (0.806999981f, -0.423999995f, 0.409999996f);
		case 32:
			return glm::vec3 (-0.889999986f, -0.234999999f, 0.389999986f);
		case 33:
			return glm::vec3 (0.501999974f, 0.781000018f, 0.370000005f);
		case 34:
			return glm::vec3 (0.158999994f, -0.922999978f, 0.349999994f);
		case 35:
			return glm::vec3 (-0.745999992f, 0.578000009f, 0.330000013f);
		case 36:
			return glm::vec3 (0.947000027f, 0.0780000016f, 0.310000002f);
		case 37:
			return glm::vec3 (-0.649999976f, -0.703000009f, 0.289999992f);
		case 38:
			return glm::vec3 (0.00499999989f, 0.963f, 0.270000011f);
		case 39:
			return glm::vec3 (0.651000023f, -0.717000008f, 0.25f);
		case 40:
			return glm::vec3 (-0.968999982f, 0.0900000036f, 0.230000004f);
		case 41:
			return glm::vec3 (0.778999984f, 0.591000021f, 0.209999993f);
		case 42:
			return glm::vec3 (-0.175999999f, -0.966000021f, 0.189999998f);
		case 43:
			return glm::vec3 (-0.524999976f, 0.833999991f, 0.170000002f);
		case 44:
			return glm::vec3 (0.953999996f, -0.25999999f, 0.150000006f);
		case 45:
			return glm::vec3 (-0.882000029f, -0.453000009f, 0.129999995f);
		case 46:
			return glm::vec3 (0.345999986f, 0.931999981f, 0.109999999f);
		case 47:
			return glm::vec3 (0.375999987f, -0.921999991f, 0.0900000036f);
		case 48:
			return glm::vec3 (-0.901000023f, 0.426999986f, 0.0700000003f);
		case 49:
			return glm::vec3 (0.953999996f, 0.294f, 0.0500000007f);
		case 50:
			return glm::vec3 (-0.504999995f, -0.861999989f, 0.0299999993f);
		case 51:
			return glm::vec3 (-0.209999993f, 0.977999985f, 0.00999999978f);
		case 52:
			return glm::vec3 (0.814999998f, -0.578999996f, -0.00999999978f);
		case 53:
			return glm::vec3 (-0.991999984f, -0.123999998f, -0.0299999993f);
		case 54:
			return glm::vec3 (0.647000015f, 0.760999978f, -0.0500000007f);
		case 55:
			return glm::vec3 (0.0359999985f, -0.996999979f, -0.0700000003f);
		case 56:
			return glm::vec3 (-0.699000001f, 0.708999991f, -0.0900000036f);
		case 57:
			return glm::vec3 (0.992999971f, -0.050999999f, -0.109999999f);
		case 58:
			return glm::vec3 (-0.763999999f, -0.632000029f, -0.129999995f);
		case 59:
			return glm::vec3 (0.136999995f, 0.978999972f, -0.150000006f);
		case 60:
			return glm::vec3 (0.559000015f, -0.811999977f, -0.170000002f);
		case 61:
			return glm::vec3 (-0.957000017f, 0.219999999f, -0.189999998f);
		case 62:
			return glm::vec3 (0.851000011f, 0.481999993f, -0.209999993f);
		case 63:
			return glm::vec3 (-0.300000012f, -0.925999999f, -0.230000004f);
		case 64:
			return glm::vec3 (-0.40200001f, 0.880999982f, -0.25f);
		case 65:
			return glm::vec3 (0.885999978f, -0.375999987f, -0.270000011f);
		case 66:
			return glm::vec3 (-0.90200001f, -0.319999993f, -0.289999992f);
		case 67:
			return glm::vec3 (0.44600001f, 0.838999987f, -0.310000002f);
		case 68:
			return glm::vec3 (0.236000001f, -0.913999975f, -0.330000013f);
		case 69:
			return glm::vec3 (-0.785000026f, 0.50999999f, -0.349999994f);
		case 70:
			return glm::vec3 (0.916000009f, 0.152999997f, -0.370000005f);
		case 71:
			return glm::vec3 (-0.566999972f, -0.725000024f, -0.389999986f);
		case 72:
			return glm::vec3 (-0.0710000023f, 0.908999979f, -0.409999996f);
		case 73:
			return glm::vec3 (0.660000026f, -0.615999997f, -0.430000007f);
		case 74:
			return glm::vec3 (-0.893000007f, 0.00899999961f, -0.449999988f);
		case 75:
			return glm::vec3 (0.657000005f, 0.598999977f, -0.469999999f);
		case 76:
			return glm::vec3 (-0.0850000009f, -0.867999971f, -0.49000001f);
		case 77:
			return glm::vec3 (-0.51700002f, 0.688000023f, -0.50999999f);
		case 78:
			return glm::vec3 (0.833999991f, -0.156000003f, -0.529999971f);
		case 79:
			return glm::vec3 (-0.708999991f, -0.441000015f, -0.550000012f);
		case 80:
			return glm::vec3 (0.221000001f, 0.791000009f, -0.569999993f);
		case 81:
			return glm::vec3 (0.36500001f, -0.720000029f, -0.589999974f);
		case 82:
			return glm::vec3 (-0.741999984f, 0.279000014f, -0.610000014f);
		case 83:
			return glm::vec3 (0.721000016f, 0.289000005f, -0.629999995f);
		case 84:
			return glm::vec3 (-0.328999996f, -0.685000002f, -0.649999976f);
		case 85:
			return glm::vec3 (-0.215000004f, 0.709999979f, -0.670000017f);
		case 86:
			return glm::vec3 (0.623000026f, -0.368999988f, -0.689999998f);
		case 87:
			return glm::vec3 (-0.68900001f, -0.143999994f, -0.709999979f);
		case 88:
			return glm::vec3 (0.398999989f, 0.555000007f, -0.730000019f);
		case 89:
			return glm::vec3 (0.0790000036f, -0.657000005f, -0.75f);
		case 90:
			return glm::vec3 (-0.483999997f, 0.416000009f, -0.769999981f);
		case 91:
			return glm::vec3 (0.612999976f, 0.0189999994f, -0.790000021f);
		case 92:
			return glm::vec3 (-0.419999987f, -0.409999996f, -0.810000002f);
		case 93:
			return glm::vec3 (0.0309999995f, 0.556999981f, -0.829999983f);
		case 94:
			return glm::vec3 (0.333999991f, -0.407999992f, -0.850000024f);
		case 95:
			return glm::vec3 (-0.488000005f, 0.0710000023f, -0.870000005f);
		case 96:
			return glm::vec3 (0.377000004f, 0.256999999f, -0.889999986f);
		case 97:
			return glm::vec3 (-0.0949999988f, -0.404000014f, -0.910000026f);
		case 98:
			return glm::vec3 (-0.180000007f, 0.32100001f, -0.930000007f);
		case 99:
			return glm::vec3 (0.296999991f, -0.0979999974f, -0.949999988f);
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_vr_mg3_shub[] = {
	// vr_mg3_shub.qc:131
	{fnum::oldnew_idle1, 0, fnum::oldnew_idle2, [] (Ent) { qc::ai_stand (); }}, // $old1
	{fnum::oldnew_idle2, 1, fnum::oldnew_idle3, [] (Ent) { qc::ai_stand (); }}, // $old2
	{fnum::oldnew_idle3, 2, fnum::oldnew_idle4, [] (Ent) { qc::ai_stand (); }}, // $old3
	{fnum::oldnew_idle4, 3, fnum::oldnew_idle5, [] (Ent) { qc::ai_stand (); }}, // $old4
	{fnum::oldnew_idle5, 4, fnum::oldnew_idle6, [] (Ent) { qc::ai_stand (); }}, // $old5
	{fnum::oldnew_idle6, 5, fnum::oldnew_idle7, [] (Ent) { qc::ai_stand (); }}, // $old6
	{fnum::oldnew_idle7, 6, fnum::oldnew_idle8, [] (Ent) { qc::ai_stand (); }}, // $old7
	{fnum::oldnew_idle8, 7, fnum::oldnew_idle9, [] (Ent) { qc::ai_stand (); }}, // $old8
	{fnum::oldnew_idle9, 8, fnum::oldnew_idle10, [] (Ent) { qc::ai_stand (); }}, // $old9
	{fnum::oldnew_idle10, 9, fnum::oldnew_idle11, [] (Ent) { qc::ai_stand (); }}, // $old10
	{fnum::oldnew_idle11, 10, fnum::oldnew_idle12, [] (Ent) { qc::ai_stand (); }}, // $old11
	{fnum::oldnew_idle12, 11, fnum::oldnew_idle13, [] (Ent) { qc::ai_stand (); }}, // $old12
	{fnum::oldnew_idle13, 12, fnum::oldnew_idle14, [] (Ent) { qc::ai_stand (); }}, // $old13
	{fnum::oldnew_idle14, 13, fnum::oldnew_idle15, [] (Ent) { qc::ai_stand (); }}, // $old14
	{fnum::oldnew_idle15, 14, fnum::oldnew_idle16, [] (Ent) { qc::ai_stand (); }}, // $old15
	{fnum::oldnew_idle16, 15, fnum::oldnew_idle17, [] (Ent) { qc::ai_stand (); }}, // $old16
	{fnum::oldnew_idle17, 16, fnum::oldnew_idle18, [] (Ent) { qc::ai_stand (); }}, // $old17
	{fnum::oldnew_idle18, 17, fnum::oldnew_idle19, [] (Ent) { qc::ai_stand (); }}, // $old18
	{fnum::oldnew_idle19, 18, fnum::oldnew_idle20, [] (Ent) { qc::ai_stand (); }}, // $old19
	{fnum::oldnew_idle20, 19, fnum::oldnew_idle21, [] (Ent) { qc::ai_stand (); }}, // $old20
	{fnum::oldnew_idle21, 20, fnum::oldnew_idle22, [] (Ent) { qc::ai_stand (); }}, // $old21
	{fnum::oldnew_idle22, 21, fnum::oldnew_idle23, [] (Ent) { qc::ai_stand (); }}, // $old22
	{fnum::oldnew_idle23, 22, fnum::oldnew_idle24, [] (Ent) { qc::ai_stand (); }}, // $old23
	{fnum::oldnew_idle24, 23, fnum::oldnew_idle25, [] (Ent) { qc::ai_stand (); }}, // $old24
	{fnum::oldnew_idle25, 24, fnum::oldnew_idle26, [] (Ent) { qc::ai_stand (); }}, // $old25
	{fnum::oldnew_idle26, 25, fnum::oldnew_idle27, [] (Ent) { qc::ai_stand (); }}, // $old26
	{fnum::oldnew_idle27, 26, fnum::oldnew_idle28, [] (Ent) { qc::ai_stand (); }}, // $old27
	{fnum::oldnew_idle28, 27, fnum::oldnew_idle29, [] (Ent) { qc::ai_stand (); }}, // $old28
	{fnum::oldnew_idle29, 28, fnum::oldnew_idle30, [] (Ent) { qc::ai_stand (); }}, // $old29
	{fnum::oldnew_idle30, 29, fnum::oldnew_idle31, [] (Ent) { qc::ai_stand (); }}, // $old30
	{fnum::oldnew_idle31, 30, fnum::oldnew_idle32, [] (Ent) { qc::ai_stand (); }}, // $old31
	{fnum::oldnew_idle32, 31, fnum::oldnew_idle33, [] (Ent) { qc::ai_stand (); }}, // $old32
	{fnum::oldnew_idle33, 32, fnum::oldnew_idle34, [] (Ent) { qc::ai_stand (); }}, // $old33
	{fnum::oldnew_idle34, 33, fnum::oldnew_idle35, [] (Ent) { qc::ai_stand (); }}, // $old34
	{fnum::oldnew_idle35, 34, fnum::oldnew_idle36, [] (Ent) { qc::ai_stand (); }}, // $old35
	{fnum::oldnew_idle36, 35, fnum::oldnew_idle37, [] (Ent) { qc::ai_stand (); }}, // $old36
	{fnum::oldnew_idle37, 36, fnum::oldnew_idle38, [] (Ent) { qc::ai_stand (); }}, // $old37
	{fnum::oldnew_idle38, 37, fnum::oldnew_idle39, [] (Ent) { qc::ai_stand (); }}, // $old38
	{fnum::oldnew_idle39, 38, fnum::oldnew_idle40, [] (Ent) { qc::ai_stand (); }}, // $old39
	{fnum::oldnew_idle40, 39, fnum::oldnew_idle41, [] (Ent) { qc::ai_stand (); }}, // $old40
	{fnum::oldnew_idle41, 40, fnum::oldnew_idle42, [] (Ent) { qc::ai_stand (); }}, // $old41
	{fnum::oldnew_idle42, 41, fnum::oldnew_idle43, [] (Ent) { qc::ai_stand (); }}, // $old42
	{fnum::oldnew_idle43, 42, fnum::oldnew_idle44, [] (Ent) { qc::ai_stand (); }}, // $old43
	{fnum::oldnew_idle44, 43, fnum::oldnew_idle45, [] (Ent) { qc::ai_stand (); }}, // $old44
	{fnum::oldnew_idle45, 44, fnum::oldnew_idle46, [] (Ent) { qc::ai_stand (); }}, // $old45
	{fnum::oldnew_idle46, 45, fnum::oldnew_idle1, [] (Ent) { qc::ai_stand (); }}, // $old46

	// vr_mg3_shub.qc:178
	{fnum::oldnew_walk1, 0, fnum::oldnew_walk2, [] (Ent self) { qc::ai_face (self); self.set (&qfields::mg3_shub_immune, 0.0f); }}, // $old1
	{fnum::oldnew_walk2, 1, fnum::oldnew_walk3, [] (Ent self) { qc::ai_face (self); }}, // $old2
	{fnum::oldnew_walk3, 2, fnum::oldnew_walk4, [] (Ent self) { qc::ai_face (self); }}, // $old3
	{fnum::oldnew_walk4, 3, fnum::oldnew_walk5, [] (Ent self) { qc::ai_face (self); }}, // $old4
	{fnum::oldnew_walk5, 4, fnum::oldnew_walk6, [] (Ent self) { qc::ai_face (self); }}, // $old5
	{fnum::oldnew_walk6, 5, fnum::oldnew_walk7, [] (Ent self) { qc::ai_face (self); }}, // $old6
	{fnum::oldnew_walk7, 6, fnum::oldnew_walk8, [] (Ent self) { qc::ai_face (self); }}, // $old7
	{fnum::oldnew_walk8, 7, fnum::oldnew_walk9, [] (Ent self) { qc::ai_face (self); }}, // $old8
	{fnum::oldnew_walk9, 8, fnum::oldnew_walk10, [] (Ent self) { qc::ai_face (self); }}, // $old9
	{fnum::oldnew_walk10, 9, fnum::oldnew_walk11, [] (Ent self) { qc::ai_face (self); }}, // $old10
	{fnum::oldnew_walk11, 10, fnum::oldnew_walk12, [] (Ent self) { qc::ai_face (self); }}, // $old11
	{fnum::oldnew_walk12, 11, fnum::oldnew_walk13, [] (Ent self) { qc::ai_face (self); }}, // $old12
	{fnum::oldnew_walk13, 12, fnum::oldnew_walk14, [] (Ent self) { qc::ai_face (self); }}, // $old13
	{fnum::oldnew_walk14, 13, fnum::oldnew_walk15, [] (Ent self) { qc::ai_face (self); qc::oldnew_attack (self); }}, // $old14
	{fnum::oldnew_walk15, 14, fnum::oldnew_walk16, [] (Ent self) { qc::ai_face (self); }}, // $old15
	{fnum::oldnew_walk16, 15, fnum::oldnew_walk17, [] (Ent self) { qc::ai_face (self); }}, // $old16
	{fnum::oldnew_walk17, 16, fnum::oldnew_walk18, [] (Ent self) { qc::ai_face (self); }}, // $old17
	{fnum::oldnew_walk18, 17, fnum::oldnew_walk19, [] (Ent self) { qc::ai_face (self); }}, // $old18
	{fnum::oldnew_walk19, 18, fnum::oldnew_walk20, [] (Ent self) { qc::ai_face (self); }}, // $old19
	{fnum::oldnew_walk20, 19, fnum::oldnew_walk21, [] (Ent self) { qc::ai_face (self); }}, // $old20
	{fnum::oldnew_walk21, 20, fnum::oldnew_walk22, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (1.0f, 0.0500000007f, 1.0f); }}, // $old21
	{fnum::oldnew_walk22, 21, fnum::oldnew_walk23, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (1.0f, 0.0f, 2.0f); }}, // $old22
	{fnum::oldnew_walk23, 22, fnum::oldnew_walk24, [] (Ent self) { qc::ai_face (self); qc::MG3_SZombie_Raise (); qc::oldnew_autogun_check (1.0f, -0.0500000007f, 3.0f); }}, // $old23
	{fnum::oldnew_walk24, 23, fnum::oldnew_walk25, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (1.0f, -0.100000001f, 4.0f); }}, // $old24
	{fnum::oldnew_walk25, 24, fnum::oldnew_walk26, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (1.0f, -0.150000006f, 5.0f); }}, // $old25
	{fnum::oldnew_walk26, 25, fnum::oldnew_walk27, [] (Ent self) { qc::ai_face (self); }}, // $old26
	{fnum::oldnew_walk27, 26, fnum::oldnew_walk28, [] (Ent self) { qc::ai_face (self); }}, // $old27
	{fnum::oldnew_walk28, 27, fnum::oldnew_walk29, [] (Ent self) { qc::ai_face (self); }}, // $old28
	{fnum::oldnew_walk29, 28, fnum::oldnew_walk30, [] (Ent self) { qc::ai_face (self); qc::oldnew_attack (self); }}, // $old29
	{fnum::oldnew_walk30, 29, fnum::oldnew_walk31, [] (Ent self) { qc::ai_face (self); }}, // $old30
	{fnum::oldnew_walk31, 30, fnum::oldnew_walk32, [] (Ent self) { qc::ai_face (self); }}, // $old31
	{fnum::oldnew_walk32, 31, fnum::oldnew_walk33, [] (Ent self) { qc::ai_face (self); }}, // $old32
	{fnum::oldnew_walk33, 32, fnum::oldnew_walk34, [] (Ent self) { qc::ai_face (self); }}, // $old33
	{fnum::oldnew_walk34, 33, fnum::oldnew_walk35, [] (Ent self) { qc::ai_face (self); }}, // $old34
	{fnum::oldnew_walk35, 34, fnum::oldnew_walk36, [] (Ent self) { qc::ai_face (self); }}, // $old35
	{fnum::oldnew_walk36, 35, fnum::oldnew_walk37, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (-1.0f, -0.0500000007f, 1.0f); }}, // $old36
	{fnum::oldnew_walk37, 36, fnum::oldnew_walk38, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (-1.0f, 0.0f, 2.0f); }}, // $old37
	{fnum::oldnew_walk38, 37, fnum::oldnew_walk39, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (-1.0f, 0.0500000007f, 3.0f); }}, // $old38
	{fnum::oldnew_walk39, 38, fnum::oldnew_walk40, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (-1.0f, 0.100000001f, 4.0f); }}, // $old39
	{fnum::oldnew_walk40, 39, fnum::oldnew_walk41, [] (Ent self) { qc::ai_face (self); qc::oldnew_autogun_check (-1.0f, 0.150000006f, 5.0f); }}, // $old40
	{fnum::oldnew_walk41, 40, fnum::oldnew_walk42, [] (Ent self) { qc::ai_face (self); }}, // $old41
	{fnum::oldnew_walk42, 41, fnum::oldnew_walk43, [] (Ent self) { qc::ai_face (self); }}, // $old42
	{fnum::oldnew_walk43, 42, fnum::oldnew_walk44, [] (Ent self) { qc::ai_face (self); }}, // $old43
	{fnum::oldnew_walk44, 43, fnum::oldnew_walk45, [] (Ent self) { qc::ai_face (self); qc::oldnew_attack (self); }}, // $old44
	{fnum::oldnew_walk45, 44, fnum::oldnew_walk46, [] (Ent self) { qc::ai_face (self); qc::MG3_SZombie_Raise (); }}, // $old45
	{fnum::oldnew_walk46, 45, fnum::oldnew_walk1, [] (Ent self) { qc::ai_face (self); }}, // $old46

	// vr_mg3_shub.qc:295
	{fnum::oldnew_thrash1, 46, fnum::oldnew_thrash2}, // $shake1
	{fnum::oldnew_thrash2, 47, fnum::oldnew_thrash3}, // $shake2
	{fnum::oldnew_thrash3, 48, fnum::oldnew_thrash4}, // $shake3
	{fnum::oldnew_thrash4, 49, fnum::oldnew_thrash5, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shake4
	{fnum::oldnew_thrash5, 50, fnum::oldnew_thrash6}, // $shake5
	{fnum::oldnew_thrash6, 51, fnum::oldnew_thrash7}, // $shake6
	{fnum::oldnew_thrash7, 52, fnum::oldnew_thrash8, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shake7
	{fnum::oldnew_thrash8, 53, fnum::oldnew_thrash9}, // $shake8
	{fnum::oldnew_thrash9, 54, fnum::oldnew_thrash10}, // $shake9
	{fnum::oldnew_thrash10, 55, fnum::oldnew_thrash11}, // $shake10
	{fnum::oldnew_thrash11, 56, fnum::oldnew_thrash12, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shake11
	{fnum::oldnew_thrash12, 57, fnum::oldnew_thrash13}, // $shake12
	{fnum::oldnew_thrash13, 58, fnum::oldnew_thrash14}, // $shake13
	{fnum::oldnew_thrash14, 59, fnum::oldnew_thrash15, oldnew_thrash14_act}, // $shake14
	{fnum::oldnew_thrash15, 60, fnum::oldnew_walk1, [] (Ent self) { self.set (&qfields::mg3_shub_immune, 0.0f); }}, // $shake15

	// vr_mg3_shub.qc:321
	{fnum::oldnew_death1, 46, fnum::oldnew_death2, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, qstr::boss2_death_wav, 1.0f, qk::ATTN_NORM); }}, // $shake1
	{fnum::oldnew_death2, 47, fnum::oldnew_death3}, // $shake2
	{fnum::oldnew_death3, 48, fnum::oldnew_death4}, // $shake3
	{fnum::oldnew_death4, 49, fnum::oldnew_death5, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shake4
	{fnum::oldnew_death5, 50, fnum::oldnew_death6}, // $shake5
	{fnum::oldnew_death6, 51, fnum::oldnew_death7}, // $shake6
	{fnum::oldnew_death7, 52, fnum::oldnew_death8, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shake7
	{fnum::oldnew_death8, 53, fnum::oldnew_death9}, // $shake8
	{fnum::oldnew_death9, 54, fnum::oldnew_death10}, // $shake9
	{fnum::oldnew_death10, 55, fnum::oldnew_death11, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shake10
	{fnum::oldnew_death11, 56, fnum::oldnew_death12}, // $shake11
	{fnum::oldnew_death12, 57, fnum::oldnew_death13}, // $shake12
	{fnum::oldnew_death13, 58, fnum::oldnew_death14}, // $shake13
	{fnum::oldnew_death14, 59, fnum::oldnew_death15}, // $shake14
	{fnum::oldnew_death15, 60, fnum::oldnew_death16, oldnew_death15_act}, // $shake15
	{fnum::oldnew_death16, 61, fnum::oldnew_death17, [] (Ent) { bi::lightstyle (0.0f, qstr::g); }}, // $shake16
	{fnum::oldnew_death17, 62, fnum::oldnew_death18, [] (Ent) { bi::lightstyle (0.0f, qstr::c); }}, // $shake17
	{fnum::oldnew_death18, 63, fnum::oldnew_death19, [] (Ent) { bi::lightstyle (0.0f, qstr::b); }}, // $shake18
	{fnum::oldnew_death19, 64, fnum::oldnew_death20, [] (Ent) { bi::lightstyle (0.0f, qstr::a); }}, // $shake19
	{fnum::oldnew_death20, 65, fnum::oldnew_death20, [] (Ent) { qc::oldnew_finale_4 (); }}, // $shake20
};
// clang-format on
extern const game::FrameTable vr_mg3_shub_frames {frames_vr_mg3_shub, (int)Q_COUNTOF (frames_vr_mg3_shub)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
