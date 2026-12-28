// vr_mg3_chthon.cpp -- the game code of QuakeC's vr_mg3_chthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_chthon.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int wait = 511;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int velocity_z = 18;
constexpr int count = 527;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Chthon_Available = 8925;
constexpr int boss_final_face = 8926;
constexpr int boss_final_rise1 = 8927;
constexpr int boss_final_rise2 = 8928;
constexpr int boss_final_rise3 = 8929;
constexpr int boss_final_rise4 = 8930;
constexpr int boss_final_rise5 = 8931;
constexpr int boss_final_rise6 = 8932;
constexpr int boss_final_rise7 = 8933;
constexpr int boss_final_rise8 = 8934;
constexpr int boss_final_rise9 = 8935;
constexpr int boss_final_rise10 = 8936;
constexpr int boss_final_rise11 = 8937;
constexpr int boss_final_rise12 = 8938;
constexpr int boss_final_rise13 = 8939;
constexpr int boss_final_rise14 = 8940;
constexpr int boss_final_rise15 = 8941;
constexpr int boss_final_rise16 = 8942;
constexpr int boss_final_rise17 = 8943;
constexpr int boss_final_idle1 = 8944;
constexpr int boss_final_idle2 = 8945;
constexpr int boss_final_idle3 = 8946;
constexpr int boss_final_idle4 = 8947;
constexpr int boss_final_idle5 = 8948;
constexpr int boss_final_idle6 = 8949;
constexpr int boss_final_idle7 = 8950;
constexpr int boss_final_idle8 = 8951;
constexpr int boss_final_idle9 = 8952;
constexpr int boss_final_idle10 = 8953;
constexpr int boss_final_idle11 = 8954;
constexpr int boss_final_idle12 = 8955;
constexpr int boss_final_idle13 = 8956;
constexpr int boss_final_idle14 = 8957;
constexpr int boss_final_idle15 = 8958;
constexpr int boss_final_idle16 = 8959;
constexpr int boss_final_idle17 = 8960;
constexpr int boss_final_idle18 = 8961;
constexpr int boss_final_idle19 = 8962;
constexpr int boss_final_idle20 = 8963;
constexpr int boss_final_idle21 = 8964;
constexpr int boss_final_idle22 = 8965;
constexpr int boss_final_idle23 = 8966;
constexpr int boss_final_idle24 = 8967;
constexpr int boss_final_idle25 = 8968;
constexpr int boss_final_idle26 = 8969;
constexpr int boss_final_idle27 = 8970;
constexpr int boss_final_idle28 = 8971;
constexpr int boss_final_idle29 = 8972;
constexpr int boss_final_idle30 = 8973;
constexpr int boss_final_idle31 = 8974;
constexpr int boss_final_mg1 = 8975;
constexpr int boss_final_mg2 = 8976;
constexpr int boss_final_mg3 = 8977;
constexpr int boss_final_mg4 = 8978;
constexpr int boss_final_mg5 = 8979;
constexpr int boss_final_mg6 = 8980;
constexpr int boss_final_mg7 = 8981;
constexpr int boss_final_mg8 = 8982;
constexpr int boss_final_missile1 = 8983;
constexpr int boss_final_missile2 = 8984;
constexpr int boss_final_missile3 = 8985;
constexpr int boss_final_missile4 = 8986;
constexpr int boss_final_missile5 = 8987;
constexpr int boss_final_missile6 = 8988;
constexpr int boss_final_missile7 = 8989;
constexpr int boss_final_missile8 = 8990;
constexpr int boss_final_missile9 = 8991;
constexpr int boss_final_missile10 = 8992;
constexpr int boss_final_missile11 = 8993;
constexpr int boss_final_missile12 = 8994;
constexpr int boss_final_missile13 = 8995;
constexpr int boss_final_missile14 = 8996;
constexpr int boss_final_missile15 = 8997;
constexpr int boss_final_missile16 = 8998;
constexpr int boss_final_missile17 = 8999;
constexpr int boss_final_missile18 = 9000;
constexpr int boss_final_missile19 = 9001;
constexpr int boss_final_missile20 = 9002;
constexpr int boss_final_missile21 = 9003;
constexpr int boss_final_missile22 = 9004;
constexpr int boss_final_missile23 = 9005;
constexpr int boss_final_decide = 9006;
constexpr int boss_final_shocka1 = 9007;
constexpr int boss_final_shocka2 = 9008;
constexpr int boss_final_shocka3 = 9009;
constexpr int boss_final_shocka4 = 9010;
constexpr int boss_final_shocka5 = 9011;
constexpr int boss_final_shocka6 = 9012;
constexpr int boss_final_shocka7 = 9013;
constexpr int boss_final_shocka8 = 9014;
constexpr int boss_final_shocka9 = 9015;
constexpr int boss_final_shocka10 = 9016;
constexpr int boss_final_shockb1 = 9017;
constexpr int boss_final_shockb2 = 9018;
constexpr int boss_final_shockb3 = 9019;
constexpr int boss_final_shockb4 = 9020;
constexpr int boss_final_shockb5 = 9021;
constexpr int boss_final_shockb6 = 9022;
constexpr int boss_final_shockb7 = 9023;
constexpr int boss_final_shockb8 = 9024;
constexpr int boss_final_shockb9 = 9025;
constexpr int boss_final_shockb10 = 9026;
constexpr int MG3_Chthon_HasArena = 9027;
constexpr int MG3_Chthon_UseField = 9028;
constexpr int boss_final_upgrade = 9029;
constexpr int boss_final_shockc1 = 9030;
constexpr int boss_final_shockc2 = 9031;
constexpr int boss_final_shockc3 = 9032;
constexpr int boss_final_shockc4 = 9033;
constexpr int boss_final_shockc5 = 9034;
constexpr int boss_final_shockc6 = 9035;
constexpr int boss_final_shockc7 = 9036;
constexpr int boss_final_shockc8 = 9037;
constexpr int boss_final_shockc9 = 9038;
constexpr int boss_final_shockc10 = 9039;
constexpr int boss_final_death1 = 9040;
constexpr int boss_final_death2 = 9041;
constexpr int boss_final_death3 = 9042;
constexpr int boss_final_death4 = 9043;
constexpr int boss_final_death5 = 9044;
constexpr int boss_final_death6 = 9045;
constexpr int boss_final_death7 = 9046;
constexpr int boss_final_death8 = 9047;
constexpr int boss_final_death9 = 9048;
constexpr int boss_final_death10 = 9049;
constexpr int MG3_Chthon_Rock = 9050;
constexpr int MG3_Chthon_RadiusDamage = 9051;
constexpr int boss_final_missile_line_b = 9052;
constexpr int boss_final_missile_blast = 9053;
constexpr int boss_final_missile = 9054;
constexpr int MG3_Chthon_SpiralStep = 9055;
constexpr int MG3_Chthon_Spiral = 9056;
constexpr int MG3_Chthon_Circle = 9057;
constexpr int MG3_Chthon_CircleLater = 9058;
constexpr int MG3_Chthon_Body = 9059;
constexpr int boss_final_awake = 9060;
constexpr int boss_final_pain = 9061;
constexpr int MG3_ChthonDamage = 9062;
constexpr int VR_ComfortFade = 9063;
constexpr int MG3_Chthon_Teleport = 9064;
constexpr int info_boss_teleport_first = 9065;
constexpr int info_boss_teleport_second = 9066;
constexpr int info_boss_teleport_boss = 9067;
constexpr int trigger_boss_teleport_use = 9068;
constexpr int trigger_boss_teleport = 9069;
constexpr int MG3_Chthon_Gib = 9070;
constexpr int MG3_Chthon_End = 9071;
constexpr int MG3_Chthon_Finale = 9072;
constexpr int MG3_Chthon_Precache = 9073;
constexpr int monster_boss_final = 9074;
constexpr int MG3_Chthon_SpawnerWake = 9075;
constexpr int MG3_Chthon_FromSpawner = 9076;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int monster_use = 2451;
constexpr int T_MissileTouch = 2856;
constexpr int T_OrbTouch = 8705;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss1_death_wav {61930}; // "boss1/death.wav"
constexpr game::StrImm boss1_out1_wav {61922}; // "boss1/out1.wav"
constexpr game::StrImm boss1_pain_wav {61941}; // "boss1/pain.wav"
constexpr game::StrImm boss1_sight1_wav {61923}; // "boss1/sight1.wav"
constexpr game::StrImm boss1_throw_wav {61934}; // "boss1/throw.wav"
constexpr game::StrImm boss2_pop2_wav {62010}; // "boss2/pop2.wav"
constexpr game::StrImm chthon_circle {63121}; // "chthon_circle"
constexpr game::StrImm chthon_ending {63129}; // "chthon_ending"
constexpr game::StrImm chthon_no_free_teleport_point_for {63127}; // "Chthon: no free teleport point for a player\n"
constexpr game::StrImm chthon_phase_g_nl {63109}; // "Chthon: phase %g\n"
constexpr game::StrImm chthon_spiral {63120}; // "chthon_spiral"
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm info_boss_teleport_boss {63126}; // "info_boss_teleport_boss"
constexpr game::StrImm info_boss_teleport_first {63108}; // "info_boss_teleport_first"
constexpr game::StrImm info_boss_teleport_second {63125}; // "info_boss_teleport_second"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_boss_final {55936}; // "monster_boss_final"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm owned_mg3_progs_rogue_plasma_mdl {63097}; // "owned/mg3/progs/rogue/plasma.mdl"
constexpr game::StrImm owned_mg3_progs_rogue_sphere_mdl {63066}; // "owned/mg3/progs/rogue/sphere.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_boss_mdl {56466}; // "progs/boss.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm rock {63110}; // "rock"
constexpr game::StrImm vr_comfort_fade_nl {63124}; // "vr_comfort_fade\n"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_chthon.qc:63
float MG3_Chthon_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Available);
	float t0 = bi::fileexists (qstr::progs_boss_mdl);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_sphere_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_plasma_mdl);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_chthon.qc:81
void boss_final_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_face);
	if ((E (self->enemy)->health <= 0.0f) || (qbi::random () < 0.0199999996f))
	{
		self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		if (!self->enemy)
		{
			self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		}
	}
	if (E (self->enemy)->health > 0.0f)
	{
		qc::ai_face (self);
	}
}

// vr_mg3_chthon.qc:141
static void boss_final_idle31_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_idle31 = [$walk31, boss_final_idle1 ]
	qc::boss_final_face (self);
	if (self->enemy)
	{
		game::playFrame (game::Fn (fnum::boss_final_missile1), self);
		return;
	}
	game::playFrame (game::Fn (fnum::boss_final_idle1));
}

// vr_mg3_chthon.qc:158
static void boss_final_mg7_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_mg7 = [$attack7, boss_final_mg8]
	self.set (&qfields::mg3_ch_volley, ((G->skill + 3.0f) / 6.0f) * 30.0f);
	self.set (&qfields::mg3_ch_volley, self->mg3_ch_volley + qbi::floor ((qc::crandom () * 10.0f) + 0.5f));
	self.set (&qfields::mg3_ch_left, self->mg3_ch_volley);
	G->mg3_chthon_volleys = G->mg3_chthon_volleys + 1.0f;
	if (G->skill > 0.0f)
	{
		// (no fit interrupts it)
		self.set (&qfields::attack_finished, G->time + 5.0f);
	}
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:168
static void boss_final_mg8_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_mg8 = [$attack8, boss_final_missile1]
	// 0 at first, 1 at the end
	float spread = 1.0f - (self->mg3_ch_left / qbi::max_ (1.0f, self->mg3_ch_volley));
	spread = spread * spread;
	float fx = 0.0f;
	if (qc::mod (self->mg3_ch_left, 2.0f) == 0.0f)
	{
		// (wide)
		fx = 1.0f;
		// (focused)
	}
	else
	{
		spread = spread * 0.5f;
	}
	qc::boss_final_missile_blast (glm::vec3 (270.0f, 60.0f, 210.0f), spread, fx);
	if (self->mg3_ch_left > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::boss_final_mg8));
	}
	self.set (&qfields::mg3_ch_left, self->mg3_ch_left - 1.0f);
	qc::boss_final_face (self);
}

// vr_mg3_chthon.qc:210
void boss_final_decide (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_decide);
	if (self->wait > 0.0f && qbi::random () < 0.300000012f)
	{
		game::playFrame (game::Fn (fnum::boss_final_mg1), self);
		return;
	}
	game::playFrame (game::Fn (fnum::boss_final_missile1), self);
}

// vr_mg3_chthon.qc:242
float MG3_Chthon_HasArena ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_HasArena);
	return bi::find (G->world, fld::classname, qstr::info_boss_teleport_first).ofs () != G->world.ofs ();
}

// vr_mg3_chthon.qc:246
void MG3_Chthon_UseField (Str xTargets)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_UseField);
	const Ent self = game::self ();
	int oldtarget = self->target.id ();
	self.set (&qfields::target, xTargets);
	G->activator = self->enemy;
	qc::SUB_UseTargets ();
	self.set (&qfields::target, game::Str (oldtarget));
}

// vr_mg3_chthon.qc:257
void boss_final_upgrade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_upgrade);
	const Ent self = game::self ();
	self.set (&qfields::wait, self->wait + 1.0f);
	self.set (&qfields::mg3_chthon_immune, 0.0f);
	bi::dprint (bi::sprintf (qstr::chthon_phase_g_nl, self->wait));
	if (self->wait == 2.0f)
	{
		qc::MG3_Chthon_UseField (self->wave1);
		return;
	}
	if (self->wait == 3.0f)
	{
		qc::MG3_Chthon_UseField (self->tele_target);
		if (!(qc::MG3_Chthon_HasArena () != 0.0f))
		{
			return;
		}
		self.set (&qfields::think, game::Fn (fnum::SUB_Null));
		self.set (&qfields::frame, 0.0f);
		self.set (&qfields::nextthink, G->time);
		self.set (&qfields::mg3_chthon_immune, 1.0f);
		qc::MG3_Chthon_Teleport (0.0f);
		return;
	}
	if (self->wait == 4.0f)
	{
		qc::MG3_Chthon_UseField (self->wave2);
		return;
	}
	if (self->wait == 5.0f)
	{
		qc::MG3_Chthon_UseField (self->wave3);
		qc::MG3_Chthon_Spiral (self);
	}
}

// vr_mg3_chthon.qc:302
static void boss_final_death1_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_death1 = [$death1, boss_final_death2]
	qc::sound (self, qk::CHAN_VOICE, qstr::boss1_death_wav, 1.0f, qk::ATTN_NORM);
	qc::MG3_Chthon_CircleLater (self, 1.0f);
	qc::MG3_Chthon_CircleLater (self, 3.0f);
	qc::MG3_Chthon_CircleLater (self, 5.0f);
}

// vr_mg3_chthon.qc:316
static void boss_final_death9_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_death9 = [$death9, boss_final_death10]
	qc::sound (self, qk::CHAN_BODY, qstr::boss1_out1_wav, 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
}

// vr_mg3_chthon.qc:324
static void boss_final_death10_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_death10 = [$death9, boss_final_death10]
	// (the death already used his targets once: monster_death_use)
	self.set (&qfields::frags, self->frags + 1.0f);
	G->activator = self->enemy;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(self->frags < 5.0f))
			break;
		qc::SUB_UseTargets ();
		self.set (&qfields::frags, self->frags + 1.0f);
	}
	qc::MG3_Chthon_Finale (self);
	bi::remove (G->self);
}

// vr_mg3_chthon.qc:344
Ent MG3_Chthon_Rock (glm::vec3 org, glm::vec3 dir, float speed, Str mdl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Rock);
	int m = qc::launch_spike (org, dir).ofs ();
	Ent (m).set (&qfields::classname, qstr::rock);
	bi::setmodel (Ent (m), mdl);
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (m).set (&qfields::velocity, dir * speed);
	Ent (m).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	QSETF (m, fld::avelocity, 407399, E (m)->avelocity.x * qc::crandom ());
	QSETF (m, fld::avelocity_y, 407404, E (m)->avelocity.y * qc::crandom ());
	QSETF (m, fld::avelocity_z, 407409, E (m)->avelocity.z * qc::crandom ());
	Ent (m).set (&qfields::touch, game::Fn (fnum::T_OrbTouch));
	G->mg3_chthon_spheres = G->mg3_chthon_spheres + 1.0f;
	return Ent (m);
}

// vr_mg3_chthon.qc:362
void MG3_Chthon_RadiusDamage (Ent inflictor, Ent attacker, float damage, Ent ignore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_RadiusDamage);
	float t90;
	RadiusList victims (E (inflictor)->origin, damage + 40.0f); // (listed first: a victim's own blast links .chain anew)
	int head = victims.next ();
	while (frame.turn () && head)
	{
		if ((head != ignore.ofs ()) && E (head)->takedamage && QCPP_SNE (E (head)->classname, qstr::monster_lava_man))
		{
			glm::vec3 org = E (head)->origin + ((E (head)->mins + E (head)->maxs) * 0.5f);
			float points = damage - qbi::max_ (0.0f, 0.5f * qbi::vlen (E (inflictor)->origin - org));
			if (head == attacker.ofs ())
			{
				points = points * 0.5f;
			}
			float t0 = points > 0.0f;
			if (QI (t0))
			{
				t90 = qc::CanDamage (game::self (), Ent (head), inflictor);
			}
			if (t0 && t90)
			{
				qc::T_Damage (Ent (head), inflictor, attacker, points);
			}
		}
		head = victims.next ();
	}
}

// vr_mg3_chthon.qc:382
void boss_final_missile_line_b (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile_line_b);
	float offset, spread;
	float count = 11.0f;
	switch (qcpp_case (G->skill))
	{
		case 0:
			count = 4.0f;
			break;
		case 1:
			count = 8.0f;
			break;
		case 3:
			count = 15.0f;
			break;
	}
	bi::makevectors (E (G->self)->angles);
	glm::vec3 org = ((E (G->self)->origin + (p.x * G->v_forward)) + (p.y * G->v_right)) +
	                (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	if (!QI (qc::VR_AI_ShotReady (game::self (), org)))
	{
		return;
	}
	glm::vec3 vec = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) - org;
	// (along the ground)
	vec.z = 0.0f;
	vec = qbi::normalize (vec);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), org);
	// (his left hand: the fan sweeps left)
	if (p.y < 0.0f)
	{
		offset = (1.0f / count) * 4.0f;
		spread = (1.0f / count) * -2.0f;
	}
	else
	{
		offset = (1.0f / count) * -4.0f;
		spread = (1.0f / count) * 2.0f;
	}
	float i = 0.0f;
	while (frame.turn () && (i < count))
	{
		qc::MG3_Chthon_RadiusDamage (G->self, G->self, (10.0f * qbi::random ()) + 10.0f, G->self);
		glm::vec3 nv = qbi::normalize ((vec + (G->v_right * offset)) + ((G->v_right * spread) * i));
		nv.z = 0.0f;
		nv = qbi::normalize (nv);
		int m = qc::MG3_Chthon_Rock (org + (nv * 8.0f), nv, 300.0f + (qc::crandom () * 100.0f), qstr::owned_mg3_progs_rogue_sphere_mdl)
		            .ofs ();
		if (qbi::random () > 0.5f)
		{
			QSETF (m, fld::velocity_z, 407553, (qbi::random () + 1.0f) * 8.0f);
		}
		if (qc::mod (i, 2.0f) == 0.0f)
		{
			// (upstream also lit these with KEX's candle light, which Quake VR doesn't draw)
			Ent (m).set (&qfields::frags, 1.0f);
		}
		i = i + 1.0f;
	}
}

// vr_mg3_chthon.qc:435
void boss_final_missile_blast (glm::vec3 p, float spread, float fx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile_blast);
	const Ent self = game::self ();
	float baseSpeed = 400.0f;
	if (G->skill > 2.0f)
	{
		baseSpeed = 500.0f;
	}
	else if (G->skill > 0.0f)
	{
		baseSpeed = 450.0f;
	}
	glm::vec3 spreadVec = glm::vec3 (0.150000006f, 0.150000006f, 0.0f) +
	                      (glm::vec3 (0.200000003f, 0.200000003f, 0.0f) * qbi::fabs (spread));
	float orbs = qbi::floor ((qbi::random () * 6.0f) + 0.5f);
	glm::vec3 target = qc::VR_AI_Origin (self, self->enemy);
	bi::makevectors (bi::vectoangles (target - self->origin));
	glm::vec3 org = ((self->origin + (p.x * G->v_forward)) + (p.y * G->v_right)) + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	if (!QI (qc::VR_AI_ShotReady (self, org)))
	{
		return;
	}
	float t = qbi::vlen (target - org) / baseSpeed;
	glm::vec3 vel = qc::VR_AI_Vector (self, E (self->enemy)->velocity);
	vel.z = 0.0f;
	glm::vec3 vec = qbi::normalize ((target + ((t / 4.0f) * vel)) - org);
	if (fx != 0.0f)
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
		qc::WriteVec3 (to::everyoneLossy (), org);
	}
	while (frame.turn () && (orbs > 0.0f))
	{
		glm::vec3 v0 = vec + ((qc::crandom () * spreadVec.x) * G->v_right);
		glm::vec3 nv = qbi::normalize (v0 + ((qc::crandom () * spreadVec.y) * G->v_up));
		qc::MG3_Chthon_Rock (org + (nv * 8.0f), nv, baseSpeed + (qc::crandom () * 100.0f), qstr::owned_mg3_progs_rogue_sphere_mdl);
		orbs = orbs - 1.0f;
	}
}

// vr_mg3_chthon.qc:471
void boss_final_missile (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::MG3_CHTHON_KILLABLE) != 0.0f)
	{
		qc::boss_final_missile_line_b (p);
		return;
	}
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
	bi::makevectors (bi::vectoangles (QV (OFS_RETURN) - E (G->self)->origin));
	glm::vec3 v0 = E (G->self)->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	glm::vec3 org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	if (!QI (qc::VR_AI_ShotReady (game::self (), org)))
	{
		return;
	}
	// (upstream: no lead on any skill)
	glm::vec3 vec = qbi::normalize (qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) - org);
	int m = qc::launch_spike (org, vec).ofs ();
	bi::setmodel (Ent (m), qstr::progs_lavaball_mdl);
	Ent (m).set (&qfields::avelocity, glm::vec3 (200.0f, 100.0f, 300.0f));
	bi::setsize (Ent (m), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	Ent (m).set (&qfields::velocity, vec * 300.0f);
	// (a rocket's blast)
	Ent (m).set (&qfields::touch, game::Fn (fnum::T_MissileTouch));
	G->mg3_chthon_lavaballs = G->mg3_chthon_lavaballs + 1.0f;
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::boss1_throw_wav, 1.0f, qk::ATTN_NORM);
	if (E (E (G->self)->enemy)->health <= 0.0f)
	{
		game::playFrame (game::Fn (fnum::boss_final_idle1));
	}
}

// vr_mg3_chthon.qc:499
void MG3_Chthon_SpiralStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_SpiralStep);
	const Ent self = game::self ();
	if (QCPP_ENOT (self->owner) || (E (self->owner)->health <= 0.0f) ||
	    QCPP_SNE (E (self->owner)->classname, qstr::monster_boss))
	{
		bi::remove (G->self);
		return;
	}
	self.set (&qfields::nextthink, G->time + self->delay);
	self.set (&qfields::angles, self->angles + glm::vec3 (0.0f, 5.0f, 0.0f));
	QSETF (G->self, fld::count, 407740, self->count - 1.0f);
	if ((G->skill < 2.0f) && (qc::mod (self->count, 10.0f) < 5.0f))
	{
		return;
	}
	float arm = 3.0f;
	while (frame.turn () && (arm >= 0.0f))
	{
		bi::makevectors (self->angles + (glm::vec3 (0.0f, 90.0f, 0.0f) * arm));
		int m = qc::MG3_Chthon_Rock (self->origin + (G->v_forward * 100.0f), G->v_forward, 100.0f, qstr::owned_mg3_progs_rogue_plasma_mdl)
		            .ofs ();
		Ent (m).set (&qfields::owner, self->owner);
		Ent (m).set (&qfields::nextthink, G->time + 30.0f);
		arm = arm - 1.0f;
	}
}

// vr_mg3_chthon.qc:521
void MG3_Chthon_Spiral (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Spiral);
	float ternary;
	int s = bi::spawn ().ofs ();
	Ent (s).set (&qfields::classname, qstr::chthon_spiral);
	bi::setorigin (Ent (s), self->origin + glm::vec3 (0.0f, 0.0f, 60.0f));
	glm::vec3 vec = E (self->enemy)->origin - self->origin;
	vec.z = 0.0f;
	Ent (s).set (&qfields::angles, bi::vectoangles (qbi::normalize (vec)));
	Ent (s).set (&qfields::owner, self);
	if (G->skill <= 2.0f)
	{
		ternary = 0.200000003f;
	}
	else
	{
		ternary = 0.150000006f;
	}
	Ent (s).set (&qfields::delay, ternary);
	Ent (s).set (&qfields::count, 50.0f);
	Ent (s).set (&qfields::think, game::Fn (fnum::MG3_Chthon_SpiralStep));
	Ent (s).set (&qfields::nextthink, G->time + E (s)->delay);
	G->mg3_chthon_spirals = G->mg3_chthon_spirals + 1.0f;
}

// vr_mg3_chthon.qc:539
void MG3_Chthon_Circle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Circle);
	const Ent self = game::self ();
	glm::vec3 tang = glm::vec3 (0.0f, 0.0f, 0.0f);
	float steps = 72.0f;
	while (frame.turn () && (steps > 0.0f))
	{
		bi::makevectors (tang);
		int m = qc::MG3_Chthon_Rock (self->origin, G->v_forward, 250.0f + (qc::crandom () * 100.0f), qstr::owned_mg3_progs_rogue_sphere_mdl)
		            .ofs ();
		Ent (m).set (&qfields::nextthink, G->time + 20.0f);
		if (qc::mod (steps, 4.0f) == 0.0f)
		{
			Ent (m).set (&qfields::effects, (float)((int)E (m)->effects | (int)qk::EF_DIMLIGHT));
		}
		tang = tang + glm::vec3 (0.0f, 5.0f, 0.0f);
		steps = steps - 1.0f;
	}
	self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
	self.set (&qfields::nextthink, G->time + 21.0f);
}

// vr_mg3_chthon.qc:556
void MG3_Chthon_CircleLater (Ent self, float wait)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_CircleLater);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::chthon_circle);
	Ent (t).set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 60.0f));
	Ent (t).set (&qfields::think, game::Fn (fnum::MG3_Chthon_Circle));
	Ent (t).set (&qfields::nextthink, G->time + wait);
}

// vr_mg3_chthon.qc:569
void MG3_Chthon_Body (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Body);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (self, qstr::progs_boss_mdl);
	bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
}

// vr_mg3_chthon.qc:578
void boss_final_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_awake);
	qc::MG3_Chthon_Body (self);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::attack_finished, G->time + 3.0f);
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::th_die, game::Fn (fnum::boss_final_death1));
	self.set (&qfields::health, 12000.0f);
	self.set (&qfields::max_health, self->health);
	// (not woken twice)
	self.set (&qfields::use, game::Fn (fnum::monster_use));
	self.set (&qfields::th_pain, game::Fn (fnum::boss_final_pain));
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	self.set (&qfields::yaw_speed, 20.0f);
	game::playFrame (game::Fn (fnum::boss_final_rise1), self);
}

// vr_mg3_chthon.qc:600
void boss_final_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_pain);
	if (self->attack_finished > G->time || self->pain_finished > G->time || self->mg3_chthon_immune)
	{
		return;
	}
	// 1 shock a, 2 shock b
	float fit = 0.0f;
	if (self->frags == 0.0f)
	{
		fit = 1.0f;
		self.set (&qfields::frags, 1.0f);
	}
	if (self->frags == 1.0f && self->health < (self->max_health * 0.829999983f))
	{
		fit = 1.0f;
		self.set (&qfields::frags, 2.0f);
	}
	if (self->frags == 2.0f && self->health < (self->max_health * 0.660000026f))
	{
		fit = 1.0f;
		self.set (&qfields::frags, 3.0f);
	}
	if (self->frags == 3.0f && self->health < (self->max_health * 0.5f))
	{
		fit = 2.0f;
		self.set (&qfields::frags, 4.0f);
	}
	if (self->frags == 4.0f && self->health < (self->max_health * 0.330000013f))
	{
		fit = 1.0f;
		self.set (&qfields::frags, 5.0f);
	}
	if (self->frags == 5.0f && self->health < (self->max_health * 0.159999996f))
	{
		fit = 2.0f;
		self.set (&qfields::frags, 6.0f);
	}
	if (!QI (fit))
	{
		return;
	}
	self.set (&qfields::mg3_chthon_immune, 1.0f);
	qc::sound (self, qk::CHAN_WEAPON, qstr::boss1_pain_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::pain_finished, G->time + 3.0f);
	if (fit == 2.0f)
	{
		game::playFrame (game::Fn (fnum::boss_final_shockb1));
		return;
	}
	game::playFrame (game::Fn (fnum::boss_final_shocka1));
}

// vr_mg3_chthon.qc:644
float MG3_ChthonDamage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ChthonDamage);
	if (!QI ((float)((int)E (targ)->spawnflags & (int)qk::MG3_CHTHON_KILLABLE)))
	{
		return damage;
	}
	if (E (targ)->mg3_chthon_immune != 0.0f)
	{
		return 0.0f;
	}
	if (QCPP_SEQ (E (attacker)->classname, qstr::monster_lava_man))
	{
		return 0.0f;
	}
	if (QCPP_SEQ (E (inflictor)->classname, qstr::hiplaser))
	{
		return damage;
	}
	if (QCPP_SEQ (E (attacker)->classname, qstr::player) && (G->hit_kind == qk::QVR_HITKIND_SHOT) && (G->hit_hand >= 0.0f) &&
	    (((E (attacker)->weapon * (G->hit_hand != 0.0f)) + (E (attacker)->weapon2 * (G->hit_hand == 0.0f))) == WID_LIGHTNING))
	{
		return damage;
	}
	return damage * 0.800000012f;
}

// vr_mg3_chthon.qc:665
void VR_ComfortFade (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ComfortFade);
	if (!QI (E (p)->ishuman))
	{
		return;
	}
	qc::stuffcmd (p, qstr::vr_comfort_fade_nl);
	G->mg3_chthon_fades = G->mg3_chthon_fades + 1.0f;
}

// vr_mg3_chthon.qc:677
void MG3_Chthon_Teleport (float variant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Teleport);
	int pt;
	int pointClass = qstr::info_boss_teleport_first.id ();
	float t0 = variant != 0.0f;
	if (QI (t0))
	{
		pointClass = qstr::info_boss_teleport_second.id ();
		// (the map's Chthon of Dawn of the Machine first, then any)
		int e = bi::find (G->world, fld::classname, qstr::monster_boss).ofs ();
		while (frame.turn ())
		{
			if (e)
			{
				t0 = !E (e)->mg3_chthon;
			}
			t0 = QF (e) && t0;
			if (!QI (t0))
				break;
			e = bi::find (Ent (e), fld::classname, qstr::monster_boss).ofs ();
		}
		if (!e)
		{
			e = bi::find (G->world, fld::classname, qstr::monster_boss).ofs ();
		}
		pt = bi::find (G->world, fld::classname, qstr::info_boss_teleport_boss).ofs ();
		t0 = QF (pt) && QF (e);
		if (QI (t0))
		{
			bi::setorigin (Ent (e), E (pt)->origin);
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
			qc::WriteVec3 (to::everyoneLossy (), E (e)->origin);
			Ent (e).set (&qfields::think, game::Fn (fnum::boss_final_rise1));
			t0 = G->time + 0.100000001f;
			Ent (e).set (&qfields::nextthink, t0);
		}
	}
	pt = bi::find (G->world, fld::classname, Str (pointClass)).ofs ();
	while (frame.turn () && pt)
	{
		// (free)
		t0 = QF (QCPP_ADDRESS (pt, fld::wait, 408104));
		QCPP_STOREP (QI (t0), I (616));
		pt = bi::find (Ent (pt), fld::classname, Str (pointClass)).ofs ();
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		pt = bi::find (G->world, fld::classname, Str (pointClass)).ofs ();
		while (frame.turn ())
		{
			if (pt)
			{
				t0 = E (pt)->wait != 0.0f;
			}
			t0 = QF (pt) && t0;
			if (!QI (t0))
				break;
			pt = bi::find (Ent (pt), fld::classname, Str (pointClass)).ofs ();
		}
		if (!pt)
		{
			bi::dprint (qstr::chthon_no_free_teleport_point_for);
			return;
		}
		Ent (pt).set (&qfields::wait, 1.0f);
		glm::vec3 from = E (p)->origin;
		bi::setorigin (Ent (p), E (pt)->origin);
		Ent (p).set (&qfields::angles, E (pt)->mangle);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND));
		Ent (p).set (&qfields::fixangle, 1.0f);
		t0 = QF (QCPP_ADDRESS (p, fld::velocity, 408155));
		QCPP_STOREPV3 (QI (t0), glm::vec3 (0.0f, 0.0f, 300.0f));
		qc::VR_Carry_Teleported (Ent (p), from);
		qc::VR_ComfortFade (Ent (p));
		bi::makevectors (E (pt)->mangle);
		qc::spawn_tfog (E (pt)->origin + (G->v_forward * 32.0f));
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

/*QUAKED info_boss_teleport_first (1 0 0) (-16 -16 -24) (16 16 32)
Where Dawn of the Machine's Chthon sends the players at his third phase (one point each).
*/
// vr_mg3_chthon.qc:737
void info_boss_teleport_first (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_first);
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::model, qstr::empty);
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 27.0f));
}

/*QUAKED info_boss_teleport_second (1 0 0) (-16 -16 -24) (16 16 32)
Where trigger_boss_teleport (spawnflag 1) sends the players (one point each).
*/
// vr_mg3_chthon.qc:748
void info_boss_teleport_second (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_second);
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::model, qstr::empty);
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 27.0f));
}

/*QUAKED info_boss_teleport_boss (1 0 0) (-16 -16 -24) (16 16 32)
Where trigger_boss_teleport (spawnflag 1) sends Dawn of the Machine's Chthon; he rises there.
*/
// vr_mg3_chthon.qc:759
void info_boss_teleport_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_boss);
	self.set (&qfields::mangle, self->angles);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::model, qstr::empty);
}

// vr_mg3_chthon.qc:766
void trigger_boss_teleport_use (Ent self)
{
	const FnFrame frame (fnum::trigger_boss_teleport_use);
	qc::MG3_Chthon_Teleport ((float)((int)self->spawnflags & (int)1.0f));
}

/*QUAKED trigger_boss_teleport (.5 .5 .5) (-8 -8 -8) (8 8 8) BOSS
When used: the players to the info_boss_teleport_first points; with BOSS, to the info_boss_teleport_second points and
Chthon to info_boss_teleport_boss, rising (Dawn of the Machine).
*/
// vr_mg3_chthon.qc:775
void trigger_boss_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_boss_teleport);
	self.set (&qfields::use, game::Fn (fnum::trigger_boss_teleport_use));
}

// vr_mg3_chthon.qc:785
void MG3_Chthon_Gib (glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Gib);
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
	Ent (g_).set (&qfields::velocity, qc::VR_Gore_Fling (dir * (800.0f + (qc::crandom () * 200.0f))));
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (g_).set (&qfields::solid, qk::SOLID_NOT);
	QSETF (g_, fld::avelocity, 408252, qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity_y, 408256, qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity_z, 408260, qbi::random () * 600.0f);
	Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (g_).set (&qfields::ltime, G->time);
	Ent (g_).set (&qfields::nextthink, (G->time + 10.0f) + (qbi::random () * 10.0f));
	Ent (g_).set (&qfields::frame, 0.0f);
	Ent (g_).set (&qfields::flags, 0.0f);
	qc::VR_MakeGibGrabbable (Ent (g_));
	qc::VR_Gib_MakeDestroyable (Ent (g_), 1.0f);
	qc::VR_Gore_WatchFling (Ent (g_));
	bi::particle2 (org, E (g_)->velocity, qk::QVR_PARTICLE_PRESET_BLOOD, 40.0f);
	G->mg3_chthon_gibs = G->mg3_chthon_gibs + 1.0f;
}

// vr_mg3_chthon.qc:817
void MG3_Chthon_End (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_End);
	G->mg3_chthon_endings = G->mg3_chthon_endings + 1.0f;
	qc::MG3_BossEnding ();
	bi::remove (self);
}

// vr_mg3_chthon.qc:827
void MG3_Chthon_Finale (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Finale);
	qc::sound (self, qk::CHAN_VOICE, qstr::boss2_pop2_wav, 1.0f, qk::ATTN_NORM);
	float i = 1.0f;
	while (frame.turn () && (i < 51.0f))
	{
		if (i != 19.0f)
		{
			float z = 1.00999999f - (0.0199999996f * i);
			float rad = qbi::sqrt (1.0f - (z * z));
			float a = (i - 1.0f) * -137.507996f;
			glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
			dir.x = rad * qbi::cos (a * 0.0174532924f);
			dir.y = rad * qbi::sin (a * 0.0174532924f);
			dir.z = z;
			qc::MG3_Chthon_Gib ((self->origin + (dir * 64.0f)) + glm::vec3 (0.0f, 0.0f, 48.0f), dir);
		}
		i = i + 1.0f;
	}
	if (self->mg3_chthon == 1.0f && qc::MG3_Campaign ())
	{
		int t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::classname, qstr::chthon_ending);
		Ent (t).set (&qfields::think, game::Fn (fnum::MG3_Chthon_End));
		Ent (t).set (&qfields::nextthink, G->time + 8.0f);
	}
}

// vr_mg3_chthon.qc:857
void MG3_Chthon_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Precache);
	bi::precache_model (qstr::progs_boss_mdl);
	bi::precache_model (qstr::progs_lavaball_mdl);
	bi::precache_model (qstr::owned_mg3_progs_rogue_sphere_mdl);
	bi::precache_model (qstr::owned_mg3_progs_rogue_plasma_mdl);
	bi::precache_model (qstr::progs_gib1_mdl);
	bi::precache_model (qstr::progs_gib2_mdl);
	bi::precache_model (qstr::progs_gib3_mdl);
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	bi::precache_sound (qstr::boss1_out1_wav);
	bi::precache_sound (qstr::boss1_sight1_wav);
	bi::precache_sound (qstr::misc_power_wav);
	bi::precache_sound (qstr::boss1_throw_wav);
	bi::precache_sound (qstr::boss1_pain_wav);
	bi::precache_sound (qstr::boss1_death_wav);
	bi::precache_sound (qstr::boss2_pop2_wav);
}

/*QUAKED monster_boss_final (1 0 0) (-128 -128 -24) (128 128 256) X KILLABLE
Dawn of the Machine's Chthon (needs the owned Dawn of the Machine data, else nothing spawns): waits under the lava until
used, then rises at whoever used him; 12000 health, six fits as he is hurt. 'wave1', 'wave2', 'wave3': fired at his
phases 2, 4 and 5; 'tele_target' at phase 3, when he and the players move to the info_boss_teleport points (if the map
has them). KILLABLE: fans of spheres, 0.8 damage but from lightning and lasers, none during his fits.
*/
// vr_mg3_chthon.qc:882
void monster_boss_final (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_boss_final);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_Chthon_Available (), qstr::dawn_of_the_machine)))
	{
		return;
	}
	qc::MG3_Chthon_Precache ();
	self.set (&qfields::classname, qstr::monster_boss);
	self.set (&qfields::mg3_chthon, 1.0f);
	self.set (&qfields::mg3_chthon_immune, 1.0f);
	self.set (&qfields::flags, qk::FL_MONSTER);
	G->total_monsters = G->total_monsters + 1.0f;
	// (HuntTarget's, upstream)
	self.set (&qfields::th_run, game::Fn (fnum::boss_final_missile1));
	self.set (&qfields::frags, 0.0f);
	self.set (&qfields::use, game::Fn (fnum::boss_final_awake));
}

// vr_mg3_chthon.qc:904
void MG3_Chthon_SpawnerWake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_SpawnerWake);
	G->activator = self->enemy;
	if (!G->activator)
	{
		G->activator = bi::find (G->world, fld::classname, qstr::player);
	}
	qc::boss_final_awake (self);
}

// vr_mg3_chthon.qc:911
void MG3_Chthon_FromSpawner (Ent self, Ent user)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_FromSpawner);
	self.set (&qfields::classname, qstr::monster_boss_final);
	qc::monster_boss_final (self);
	if (QI (QCPP_SNE (self->classname, qstr::monster_boss)))
	{
		// (removed: no data)
		return;
	}
	self.set (&qfields::mg3_chthon, 2.0f);
	self.set (&qfields::spawnflags, qk::MG3_CHTHON_KILLABLE);
	self.set (&qfields::enemy, user);
	self.set (&qfields::think, game::Fn (fnum::MG3_Chthon_SpawnerWake));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_vr_mg3_chthon[] = {
	// vr_mg3_chthon.qc:92
	{fnum::boss_final_rise1, 0, fnum::boss_final_rise2, [] (Ent self) { qc::sound (self, qk::CHAN_WEAPON, qstr::boss1_out1_wav, 1.0f, qk::ATTN_NORM); }}, // $rise1
	{fnum::boss_final_rise2, 1, fnum::boss_final_rise3, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, qstr::boss1_sight1_wav, 1.0f, qk::ATTN_NORM); }}, // $rise2
	{fnum::boss_final_rise3, 2, fnum::boss_final_rise4}, // $rise3
	{fnum::boss_final_rise4, 3, fnum::boss_final_rise5}, // $rise4
	{fnum::boss_final_rise5, 4, fnum::boss_final_rise6}, // $rise5
	{fnum::boss_final_rise6, 5, fnum::boss_final_rise7}, // $rise6
	{fnum::boss_final_rise7, 6, fnum::boss_final_rise8}, // $rise7
	{fnum::boss_final_rise8, 7, fnum::boss_final_rise9}, // $rise8
	{fnum::boss_final_rise9, 8, fnum::boss_final_rise10}, // $rise9
	{fnum::boss_final_rise10, 9, fnum::boss_final_rise11}, // $rise10
	{fnum::boss_final_rise11, 10, fnum::boss_final_rise12}, // $rise11
	{fnum::boss_final_rise12, 11, fnum::boss_final_rise13}, // $rise12
	{fnum::boss_final_rise13, 12, fnum::boss_final_rise14}, // $rise13
	{fnum::boss_final_rise14, 13, fnum::boss_final_rise15}, // $rise14
	{fnum::boss_final_rise15, 14, fnum::boss_final_rise16}, // $rise15
	{fnum::boss_final_rise16, 15, fnum::boss_final_rise17}, // $rise16
	{fnum::boss_final_rise17, 16, fnum::boss_final_missile1}, // $rise17

	// vr_mg3_chthon.qc:110
	{fnum::boss_final_idle1, 17, fnum::boss_final_idle2}, // $walk1
	{fnum::boss_final_idle2, 18, fnum::boss_final_idle3, [] (Ent self) { qc::boss_final_face (self); }}, // $walk2
	{fnum::boss_final_idle3, 19, fnum::boss_final_idle4, [] (Ent self) { qc::boss_final_face (self); }}, // $walk3
	{fnum::boss_final_idle4, 20, fnum::boss_final_idle5, [] (Ent self) { qc::boss_final_face (self); }}, // $walk4
	{fnum::boss_final_idle5, 21, fnum::boss_final_idle6, [] (Ent self) { qc::boss_final_face (self); }}, // $walk5
	{fnum::boss_final_idle6, 22, fnum::boss_final_idle7, [] (Ent self) { qc::boss_final_face (self); }}, // $walk6
	{fnum::boss_final_idle7, 23, fnum::boss_final_idle8, [] (Ent self) { qc::boss_final_face (self); }}, // $walk7
	{fnum::boss_final_idle8, 24, fnum::boss_final_idle9, [] (Ent self) { qc::boss_final_face (self); }}, // $walk8
	{fnum::boss_final_idle9, 25, fnum::boss_final_idle10, [] (Ent self) { qc::boss_final_face (self); }}, // $walk9
	{fnum::boss_final_idle10, 26, fnum::boss_final_idle11, [] (Ent self) { qc::boss_final_face (self); }}, // $walk10
	{fnum::boss_final_idle11, 27, fnum::boss_final_idle12, [] (Ent self) { qc::boss_final_face (self); }}, // $walk11
	{fnum::boss_final_idle12, 28, fnum::boss_final_idle13, [] (Ent self) { qc::boss_final_face (self); }}, // $walk12
	{fnum::boss_final_idle13, 29, fnum::boss_final_idle14, [] (Ent self) { qc::boss_final_face (self); }}, // $walk13
	{fnum::boss_final_idle14, 30, fnum::boss_final_idle15, [] (Ent self) { qc::boss_final_face (self); }}, // $walk14
	{fnum::boss_final_idle15, 31, fnum::boss_final_idle16, [] (Ent self) { qc::boss_final_face (self); }}, // $walk15
	{fnum::boss_final_idle16, 32, fnum::boss_final_idle17, [] (Ent self) { qc::boss_final_face (self); }}, // $walk16
	{fnum::boss_final_idle17, 33, fnum::boss_final_idle18, [] (Ent self) { qc::boss_final_face (self); }}, // $walk17
	{fnum::boss_final_idle18, 34, fnum::boss_final_idle19, [] (Ent self) { qc::boss_final_face (self); }}, // $walk18
	{fnum::boss_final_idle19, 35, fnum::boss_final_idle20, [] (Ent self) { qc::boss_final_face (self); }}, // $walk19
	{fnum::boss_final_idle20, 36, fnum::boss_final_idle21, [] (Ent self) { qc::boss_final_face (self); }}, // $walk20
	{fnum::boss_final_idle21, 37, fnum::boss_final_idle22, [] (Ent self) { qc::boss_final_face (self); }}, // $walk21
	{fnum::boss_final_idle22, 38, fnum::boss_final_idle23, [] (Ent self) { qc::boss_final_face (self); }}, // $walk22
	{fnum::boss_final_idle23, 39, fnum::boss_final_idle24, [] (Ent self) { qc::boss_final_face (self); }}, // $walk23
	{fnum::boss_final_idle24, 40, fnum::boss_final_idle25, [] (Ent self) { qc::boss_final_face (self); }}, // $walk24
	{fnum::boss_final_idle25, 41, fnum::boss_final_idle26, [] (Ent self) { qc::boss_final_face (self); }}, // $walk25
	{fnum::boss_final_idle26, 42, fnum::boss_final_idle27, [] (Ent self) { qc::boss_final_face (self); }}, // $walk26
	{fnum::boss_final_idle27, 43, fnum::boss_final_idle28, [] (Ent self) { qc::boss_final_face (self); }}, // $walk27
	{fnum::boss_final_idle28, 44, fnum::boss_final_idle29, [] (Ent self) { qc::boss_final_face (self); }}, // $walk28
	{fnum::boss_final_idle29, 45, fnum::boss_final_idle30, [] (Ent self) { qc::boss_final_face (self); }}, // $walk29
	{fnum::boss_final_idle30, 46, fnum::boss_final_idle31, [] (Ent self) { qc::boss_final_face (self); }}, // $walk30
	{fnum::boss_final_idle31, 47, fnum::boss_final_idle1, boss_final_idle31_act}, // $walk31

	// vr_mg3_chthon.qc:152
	{fnum::boss_final_mg1, 57, fnum::boss_final_mg2, [] (Ent self) { qc::boss_final_face (self); }}, // $attack1
	{fnum::boss_final_mg2, 58, fnum::boss_final_mg3, [] (Ent self) { qc::boss_final_face (self); }}, // $attack2
	{fnum::boss_final_mg3, 59, fnum::boss_final_mg4, [] (Ent self) { qc::boss_final_face (self); }}, // $attack3
	{fnum::boss_final_mg4, 60, fnum::boss_final_mg5, [] (Ent self) { qc::boss_final_face (self); }}, // $attack4
	{fnum::boss_final_mg5, 61, fnum::boss_final_mg6, [] (Ent self) { qc::boss_final_face (self); }}, // $attack5
	{fnum::boss_final_mg6, 62, fnum::boss_final_mg7, [] (Ent self) { qc::boss_final_face (self); }}, // $attack6
	{fnum::boss_final_mg7, 63, fnum::boss_final_mg8, boss_final_mg7_act}, // $attack7
	{fnum::boss_final_mg8, 64, fnum::boss_final_missile1, boss_final_mg8_act}, // $attack8

	// vr_mg3_chthon.qc:184
	{fnum::boss_final_missile1, 57, fnum::boss_final_missile2, [] (Ent self) { self.set (&qfields::mg3_chthon_immune, 0.0f); qc::boss_final_face (self); }}, // $attack1
	{fnum::boss_final_missile2, 58, fnum::boss_final_missile3, [] (Ent self) { qc::boss_final_face (self); }}, // $attack2
	{fnum::boss_final_missile3, 59, fnum::boss_final_missile4, [] (Ent self) { qc::boss_final_face (self); }}, // $attack3
	{fnum::boss_final_missile4, 60, fnum::boss_final_missile5, [] (Ent self) { qc::boss_final_face (self); }}, // $attack4
	{fnum::boss_final_missile5, 61, fnum::boss_final_missile6, [] (Ent self) { qc::boss_final_face (self); }}, // $attack5
	{fnum::boss_final_missile6, 62, fnum::boss_final_missile7, [] (Ent self) { qc::boss_final_face (self); }}, // $attack6
	{fnum::boss_final_missile7, 63, fnum::boss_final_missile8, [] (Ent self) { qc::boss_final_face (self); }}, // $attack7
	{fnum::boss_final_missile8, 64, fnum::boss_final_missile9, [] (Ent self) { qc::boss_final_face (self); }}, // $attack8
	{fnum::boss_final_missile9, 65, fnum::boss_final_missile10, [] (Ent self) { qc::boss_final_face (self); }}, // $attack9
	{fnum::boss_final_missile10, 66, fnum::boss_final_missile11, [] (Ent) { qc::boss_final_missile (glm::vec3 (200.0f, 100.0f, 60.0f)); }}, // $attack10
	{fnum::boss_final_missile11, 67, fnum::boss_final_missile12, [] (Ent self) { qc::boss_final_face (self); }}, // $attack11
	{fnum::boss_final_missile12, 68, fnum::boss_final_missile13, [] (Ent self) { qc::boss_final_face (self); }}, // $attack12
	{fnum::boss_final_missile13, 69, fnum::boss_final_missile14, [] (Ent self) { qc::boss_final_face (self); }}, // $attack13
	{fnum::boss_final_missile14, 70, fnum::boss_final_missile15, [] (Ent self) { qc::boss_final_face (self); }}, // $attack14
	{fnum::boss_final_missile15, 71, fnum::boss_final_missile16, [] (Ent self) { qc::boss_final_face (self); }}, // $attack15
	{fnum::boss_final_missile16, 72, fnum::boss_final_missile17, [] (Ent self) { qc::boss_final_face (self); }}, // $attack16
	{fnum::boss_final_missile17, 73, fnum::boss_final_missile18, [] (Ent self) { qc::boss_final_face (self); }}, // $attack17
	{fnum::boss_final_missile18, 74, fnum::boss_final_missile19, [] (Ent self) { qc::boss_final_face (self); }}, // $attack18
	{fnum::boss_final_missile19, 75, fnum::boss_final_missile20, [] (Ent self) { qc::boss_final_face (self); }}, // $attack19
	{fnum::boss_final_missile20, 76, fnum::boss_final_missile21, [] (Ent self) { qc::boss_final_face (self); }}, // $attack20
	{fnum::boss_final_missile21, 77, fnum::boss_final_missile22, [] (Ent) { qc::boss_final_missile (glm::vec3 (200.0f, -100.0f, 60.0f)); }}, // $attack21
	{fnum::boss_final_missile22, 78, fnum::boss_final_missile23, [] (Ent self) { qc::boss_final_face (self); }}, // $attack22
	{fnum::boss_final_missile23, 79, fnum::boss_final_decide, [] (Ent self) { qc::boss_final_face (self); }}, // $attack23

	// vr_mg3_chthon.qc:218
	{fnum::boss_final_shocka1, 80, fnum::boss_final_shocka2}, // $shocka1
	{fnum::boss_final_shocka2, 81, fnum::boss_final_shocka3, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shocka2
	{fnum::boss_final_shocka3, 82, fnum::boss_final_shocka4}, // $shocka3
	{fnum::boss_final_shocka4, 83, fnum::boss_final_shocka5}, // $shocka4
	{fnum::boss_final_shocka5, 84, fnum::boss_final_shocka6, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shocka5
	{fnum::boss_final_shocka6, 85, fnum::boss_final_shocka7}, // $shocka6
	{fnum::boss_final_shocka7, 86, fnum::boss_final_shocka8}, // $shocka7
	{fnum::boss_final_shocka8, 87, fnum::boss_final_shocka9, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shocka8
	{fnum::boss_final_shocka9, 88, fnum::boss_final_shocka10}, // $shocka9
	{fnum::boss_final_shocka10, 89, fnum::boss_final_missile1, [] (Ent) { qc::boss_final_upgrade (); }}, // $shocka10

	// vr_mg3_chthon.qc:229
	{fnum::boss_final_shockb1, 90, fnum::boss_final_shockb2}, // $shockb1
	{fnum::boss_final_shockb2, 91, fnum::boss_final_shockb3, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shockb2
	{fnum::boss_final_shockb3, 92, fnum::boss_final_shockb4}, // $shockb3
	{fnum::boss_final_shockb4, 93, fnum::boss_final_shockb5}, // $shockb4
	{fnum::boss_final_shockb5, 94, fnum::boss_final_shockb6, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shockb5
	{fnum::boss_final_shockb6, 95, fnum::boss_final_shockb7}, // $shockb6
	{fnum::boss_final_shockb7, 90, fnum::boss_final_shockb8}, // $shockb1
	{fnum::boss_final_shockb8, 91, fnum::boss_final_shockb9, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shockb2
	{fnum::boss_final_shockb9, 92, fnum::boss_final_shockb10}, // $shockb3
	{fnum::boss_final_shockb10, 93, fnum::boss_final_missile1, [] (Ent) { qc::boss_final_upgrade (); }}, // $shockb4

	// vr_mg3_chthon.qc:289
	{fnum::boss_final_shockc1, 96, fnum::boss_final_shockc2}, // $shockc1
	{fnum::boss_final_shockc2, 97, fnum::boss_final_shockc3, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shockc2
	{fnum::boss_final_shockc3, 98, fnum::boss_final_shockc4}, // $shockc3
	{fnum::boss_final_shockc4, 99, fnum::boss_final_shockc5}, // $shockc4
	{fnum::boss_final_shockc5, 100, fnum::boss_final_shockc6, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shockc5
	{fnum::boss_final_shockc6, 101, fnum::boss_final_shockc7}, // $shockc6
	{fnum::boss_final_shockc7, 102, fnum::boss_final_shockc8}, // $shockc7
	{fnum::boss_final_shockc8, 103, fnum::boss_final_shockc9, [] (Ent self) { qc::MG3_PainLightning (self, glm::vec3 (0.0f, 0.0f, 100.0f)); }}, // $shockc8
	{fnum::boss_final_shockc9, 104, fnum::boss_final_shockc10}, // $shockc9
	{fnum::boss_final_shockc10, 105, fnum::boss_final_death1}, // $shockc10

	// vr_mg3_chthon.qc:302
	{fnum::boss_final_death1, 48, fnum::boss_final_death2, boss_final_death1_act}, // $death1
	{fnum::boss_final_death2, 49, fnum::boss_final_death3}, // $death2
	{fnum::boss_final_death3, 50, fnum::boss_final_death4}, // $death3
	{fnum::boss_final_death4, 51, fnum::boss_final_death5}, // $death4
	{fnum::boss_final_death5, 52, fnum::boss_final_death6}, // $death5
	{fnum::boss_final_death6, 53, fnum::boss_final_death7}, // $death6
	{fnum::boss_final_death7, 54, fnum::boss_final_death8}, // $death7
	{fnum::boss_final_death8, 55, fnum::boss_final_death9}, // $death8
	{fnum::boss_final_death9, 56, fnum::boss_final_death10, boss_final_death9_act}, // $death9
	{fnum::boss_final_death10, 56, fnum::boss_final_death10, boss_final_death10_act}, // $death9
};
// clang-format on
extern const game::FrameTable vr_mg3_chthon_frames {frames_vr_mg3_chthon, (int)Q_COUNTOF (frames_vr_mg3_chthon)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
