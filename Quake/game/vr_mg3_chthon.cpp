// vr_mg3_chthon.cpp -- the game code of QuakeC's vr_mg3_chthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	float t0;
	// return fileexists("progs/boss.mdl") && fileexists("owned/mg3/progs/rogue/sphere.mdl") &&
	t0 = bi::fileexists (qstr::progs_boss_mdl);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_rogue_sphere_mdl);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// fileexists("owned/mg3/progs/rogue/plasma.mdl");
		bi::fileexists (qstr::owned_mg3_progs_rogue_plasma_mdl);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_chthon.qc:81
void boss_final_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_face);
	float t1 = F (86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.enemy.health <= 0 || random() < 0.02)
	t0 = QI (E (self->enemy)->health <= 0.0f);
	if (!t0)
	{
		t1 = qbi::random () < 0.0199999996f;
	}
	if (QF (t0) || t1)
	{
		// self.enemy = VR_NextPlayer(self.enemy);
		self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		// if(!self.enemy)
		if (!self->enemy)
		{
			// self.enemy = VR_NextPlayer(self.enemy);
			self.set (&qfields::enemy, bi::find (self->enemy, fld::classname, qstr::player));
		}
		// if(self.enemy.health > 0)
	}
	if (E (self->enemy)->health > 0.0f)
	{
		// ai_face();
		qc::ai_face (self);
	}
	// };
}

// vr_mg3_chthon.qc:141
static void boss_final_idle31_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_idle31 = [$walk31, boss_final_idle1 ]
	// boss_final_face();
	qc::boss_final_face (self);
	// if(self.enemy)
	if (self->enemy)
	{
		// boss_final_missile1();
		game::playFrame (G->boss_final_missile1, self);
		// };
		return;
	}
	// boss_final_idle1();
	game::playFrame (G->boss_final_idle1);
	// };
}

// vr_mg3_chthon.qc:158
static void boss_final_mg7_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_mg7 = [$attack7, boss_final_mg8]
	float t0;
	int t1;
	// self.mg3_ch_volley = ((skill + 3) / 6) * 30;
	self.set (&qfields::mg3_ch_volley, ((G->skill + 3.0f) / 6.0f) * 30.0f);
	// self.mg3_ch_volley = self.mg3_ch_volley + floor(crandom() * 10 + 0.5);
	t0 = self->mg3_ch_volley;
	t1 = QI (qc::crandom () * 10.0f);
	t0 = t0 + qbi::floor (QF (t1) + 0.5f);
	self.set (&qfields::mg3_ch_volley, t0);
	// self.mg3_ch_left = self.mg3_ch_volley;
	self.set (&qfields::mg3_ch_left, self->mg3_ch_volley);
	// mg3_chthon_volleys = mg3_chthon_volleys + 1;
	G->mg3_chthon_volleys = G->mg3_chthon_volleys + 1.0f;
	// if(skill > 0)
	if (G->skill > 0.0f)
	{
		// self.attack_finished = time + 5; // (no fit interrupts it)
		self.set (&qfields::attack_finished, G->time + 5.0f);
	}
	// boss_final_face();
	qc::boss_final_face (self);
	// };
}

// vr_mg3_chthon.qc:168
static void boss_final_mg8_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_mg8 = [$attack8, boss_final_missile1]
	float spread, fx, t0;
	// float spread = 1 - (self.mg3_ch_left / max(1, self.mg3_ch_volley)); // 0 at first, 1 at the end
	t0 = self->mg3_ch_left;
	t0 = t0 / qbi::max_ (1.0f, self->mg3_ch_volley);
	spread = 1.0f - t0;
	// spread = spread * spread;
	spread = spread * spread;
	// float fx = 0;
	fx = 0.0f;
	// if(self.mg3_ch_left % 2 == 0)
	t0 = qc::mod (self->mg3_ch_left, 2.0f) == 0.0f;
	if (QI (t0))
	{
		// fx = 1; // (wide)
		fx = 1.0f;
		// else
		// spread = spread * 0.5; // (focused)
	}
	else
	{
		spread = spread * 0.5f;
		// boss_final_missile_blast('270 60 210', spread, fx);
	}
	qc::boss_final_missile_blast (glm::vec3 (270.0f, 60.0f, 210.0f), spread, fx);
	// if(self.mg3_ch_left > 0)
	if (self->mg3_ch_left > 0.0f)
	{
		// self.think = boss_final_mg8;
		self.set (&qfields::think, G->boss_final_mg8);
	}
	// self.mg3_ch_left = self.mg3_ch_left - 1;
	self.set (&qfields::mg3_ch_left, self->mg3_ch_left - 1.0f);
	// boss_final_face();
	qc::boss_final_face (self);
	// };
}

// vr_mg3_chthon.qc:210
void boss_final_decide (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_decide);
	// if(self.wait > 0 && random() < 0.3)
	if (self->wait > 0.0f && qbi::random () < 0.300000012f)
	{
		// boss_final_mg1();
		game::playFrame (G->boss_final_mg1, self);
		// };
		return;
	}
	// boss_final_missile1();
	game::playFrame (G->boss_final_missile1, self);
	// };
}

// vr_mg3_chthon.qc:242
float MG3_Chthon_HasArena ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_HasArena);
	// float() MG3_Chthon_HasArena = { return find(world, classname, "info_boss_teleport_first") != world; };
	return bi::find (G->world, fld::classname, qstr::info_boss_teleport_first).ofs () != G->world.ofs ();
}

// vr_mg3_chthon.qc:246
void MG3_Chthon_UseField (Str xTargets)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_UseField);
	const Ent self = game::self ();
	int oldtarget;
	// string oldtarget = self.target;
	oldtarget = self->target.id ();
	// self.target = xTargets;
	self.set (&qfields::target, xTargets);
	// activator = self.enemy;
	G->activator = self->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self.target = oldtarget;
	self.set (&qfields::target, game::Str (oldtarget));
	// };
}

// vr_mg3_chthon.qc:257
void boss_final_upgrade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_upgrade);
	const Ent self = game::self ();
	float t0;
	// self.wait = self.wait + 1;
	self.set (&qfields::wait, self->wait + 1.0f);
	// self.mg3_chthon_immune = 0;
	self.set (&qfields::mg3_chthon_immune, 0.0f);
	// dprint(sprintf("Chthon: phase %g\n", self.wait));
	bi::dprint (bi::sprintf (qstr::chthon_phase_g_nl, self->wait));
	// if(self.wait == 2)
	if (self->wait == 2.0f)
	{
		// MG3_Chthon_UseField(self.wave1);
		qc::MG3_Chthon_UseField (self->wave1);
		// };
		return;
	}
	// else if(self.wait == 3)
	if (self->wait == 3.0f)
	{
		// MG3_Chthon_UseField(self.tele_target);
		qc::MG3_Chthon_UseField (self->tele_target);
		// if(MG3_Chthon_HasArena())
		t0 = qc::MG3_Chthon_HasArena () != 0.0f;
		if (!QI (t0))
		{
			return;
		}
		// self.think = SUB_Null;
		self.set (&qfields::think, G->SUB_Null);
		// self.frame = 0;
		self.set (&qfields::frame, 0.0f);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// self.mg3_chthon_immune = 1;
		self.set (&qfields::mg3_chthon_immune, 1.0f);
		// MG3_Chthon_Teleport(FALSE);
		qc::MG3_Chthon_Teleport (G->cVR_OffHand);
		// };
		return;
	}
	// else if(self.wait == 4)
	if (self->wait == 4.0f)
	{
		// MG3_Chthon_UseField(self.wave2);
		qc::MG3_Chthon_UseField (self->wave2);
		// };
		return;
	}
	// else if(self.wait == 5)
	if (self->wait == 5.0f)
	{
		// MG3_Chthon_UseField(self.wave3);
		qc::MG3_Chthon_UseField (self->wave3);
		// MG3_Chthon_Spiral();
		qc::MG3_Chthon_Spiral (self);
	}
	// };
}

// vr_mg3_chthon.qc:302
static void boss_final_death1_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_death1 = [$death1, boss_final_death2]
	// sound(self, CHAN_VOICE, "boss1/death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_death_wav, 1.0f, G->TRUE_);
	// MG3_Chthon_CircleLater(1);
	qc::MG3_Chthon_CircleLater (self, 1.0f);
	// MG3_Chthon_CircleLater(3);
	qc::MG3_Chthon_CircleLater (self, 3.0f);
	// MG3_Chthon_CircleLater(5);
	qc::MG3_Chthon_CircleLater (self, 5.0f);
	// };
}

// vr_mg3_chthon.qc:316
static void boss_final_death9_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_death9 = [$death9, boss_final_death10]
	// sound(self, CHAN_BODY, "boss1/out1.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// };
}

// vr_mg3_chthon.qc:324
static void boss_final_death10_act (Ent self)
{
	QCPP_VM ();
	// void() boss_final_death10 = [$death9, boss_final_death10]
	// self.frags = self.frags + 1; // (the death already used his targets once: monster_death_use)
	self.set (&qfields::frags, self->frags + 1.0f);
	// activator = self.enemy;
	G->activator = self->enemy;
	// while(self.frags < 5)
	for (;;)
	{
		QCPP_LOOP ();
		if (!(self->frags < 5.0f))
			break;
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
		// self.frags = self.frags + 1;
		self.set (&qfields::frags, self->frags + 1.0f);
	}
	// }
	// MG3_Chthon_Finale();
	qc::MG3_Chthon_Finale (self);
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_mg3_chthon.qc:344
Ent MG3_Chthon_Rock (glm::vec3 org, glm::vec3 dir, float speed, Str mdl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Rock);
	int m, t0;
	// entity m = launch_spike(org, dir);
	m = qc::launch_spike (org, dir).ofs ();
	// m.classname = "rock";
	Ent (m).set (&qfields::classname, qstr::rock);
	// setmodel(m, mdl);
	bi::setmodel (Ent (m), mdl);
	// setsize(m, '0 0 0', '0 0 0');
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// m.velocity = dir * speed;
	Ent (m).set (&qfields::velocity, dir * speed);
	// m.avelocity = '300 300 300';
	Ent (m).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// m.avelocity_x = m.avelocity_x * crandom();
	t0 = QI (E (m)->avelocity.x);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity, 407399, QF (t0));
	// m.avelocity_y = m.avelocity_y * crandom();
	t0 = QI (E (m)->avelocity.y);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity_y, 407404, QF (t0));
	// m.avelocity_z = m.avelocity_z * crandom();
	t0 = QI (E (m)->avelocity.z);
	t0 = QI (QF (t0) * qc::crandom ());
	QSETF (m, fld::avelocity_z, 407409, QF (t0));
	// m.touch = T_OrbTouch;
	Ent (m).set (&qfields::touch, G->T_OrbTouch);
	// mg3_chthon_spheres = mg3_chthon_spheres + 1;
	G->mg3_chthon_spheres = G->mg3_chthon_spheres + 1.0f;
	// return m;
	return Ent (m);
}

// vr_mg3_chthon.qc:362
void MG3_Chthon_RadiusDamage (Ent inflictor, Ent attacker, float damage, Ent ignore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_RadiusDamage);
	float points, t0, t1;
	int head;
	glm::vec3 org;
	// entity head = findradius(inflictor.origin, damage + 40);
	RadiusList victims (E (inflictor)->origin, damage + 40.0f); // (listed first: a victim's own blast links .chain anew)
	head = victims.next ();
	// while(head)
	for (;;)
	{
		frame.loop ();
		if (!head)
			break;
		// if(head != ignore && head.takedamage && head.classname != "monster_lava_man")
		t1 = E (head)->takedamage;
		t0 = (head != ignore.ofs ()) && t1;
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (head)->classname, qstr::monster_lava_man);
		}
		if (t0 && t1)
		{
			// vector org = head.origin + (head.mins + head.maxs) * 0.5;
			org = E (head)->origin + ((E (head)->mins + E (head)->maxs) * 0.5f);
			// float points = damage - max(0, 0.5 * vlen(inflictor.origin - org));
			t0 = 0.5f * qbi::vlen (E (inflictor)->origin - org);
			points = damage - qbi::max_ (0.0f, t0);
			// if(head == attacker)
			if (head == attacker.ofs ())
			{
				// points = points * 0.5;
				points = points * 0.5f;
			}
			// if(points > 0 && CanDamage(head, inflictor))
			t0 = points > 0.0f;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::CanDamage (game::self (), Ent (head), inflictor);
			}
			if (t0 && F (OFS_RETURN))
			{
				// T_Damage(head, inflictor, attacker, points);
				qc::T_Damage (Ent (head), inflictor, attacker, points);
			}
			// head = head.chain;
		}
		head = victims.next ();
	}
	// }
	// };
}

// vr_mg3_chthon.qc:382
void boss_final_missile_line_b (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile_line_b);
	float count, offset, spread, i, t2;
	int m;
	glm::vec3 org, vec, nv, v0;
	// float count = 11;
	count = 11.0f;
	// if(skill == 0)
	switch (qcpp_case (G->skill))
	{
		case 0:
			// count = 4;
			count = 4.0f;
			// else if(skill == 1)
			break;
		case 1:
			// count = 8;
			count = 8.0f;
			// else if(skill == 3)
			break;
		case 3:
			// count = 15;
			count = 15.0f;
			break;
	}
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = E (G->self)->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t2 = qc::VR_AI_ShotReady (game::self (), org);
	if (!QI (t2))
	{
		return;
	}
	// vector vec = VR_AI_Origin(self.enemy) - org;
	vec = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) - org;
	// vec_z = 0; // (along the ground)
	vec.z = 0.0f;
	// vec = normalize(vec);
	vec = qbi::normalize (vec);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, org);
	qc::WriteVec3 (to::everyoneLossy (), org);
	// if(p_y < 0) // (his left hand: the fan sweeps left)
	if (p.y < 0.0f)
	{
		// offset = (1 / count) * 4;
		offset = (1.0f / count) * 4.0f;
		// spread = (1 / count) * -2;
		spread = (1.0f / count) * -2.0f;
		// else
		// offset = (1 / count) * -4;
	}
	else
	{
		offset = (1.0f / count) * -4.0f;
		// spread = (1 / count) * 2;
		spread = (1.0f / count) * 2.0f;
		// float i = 0;
	}
	i = 0.0f;
	// while(i < count)
	for (;;)
	{
		frame.loop ();
		if (!(i < count))
			break;
		// MG3_Chthon_RadiusDamage(self, self, 10 * random() + 10, self);
		t2 = 10.0f * qbi::random ();
		qc::MG3_Chthon_RadiusDamage (G->self, G->self, t2 + 10.0f, G->self);
		// vector nv = normalize(vec + (v_right * offset) + (v_right * spread * i));
		nv = qbi::normalize ((vec + (G->v_right * offset)) + ((G->v_right * spread) * i));
		// nv_z = 0;
		nv.z = 0.0f;
		// nv = normalize(nv);
		nv = qbi::normalize (nv);
		// entity m = MG3_Chthon_Rock(org + nv * 8, nv, 300 + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		v0 = org + (nv * 8.0f);
		t2 = qc::crandom () * 100.0f;
		m = qc::MG3_Chthon_Rock (v0, nv, 300.0f + t2, qstr::owned_mg3_progs_rogue_sphere_mdl).ofs ();
		// if(random() > 0.5)
		t2 = qbi::random () > 0.5f;
		if (QI (t2))
		{
			// m.velocity_z = (random() + 1) * 8;
			t2 = qbi::random () + 1.0f;
			QSETF (m, fld::velocity_z, 407553, t2 * 8.0f);
		}
		// if(i % 2 == 0)
		t2 = qc::mod (i, 2.0f) == 0.0f;
		if (QI (t2))
		{
			// m.frags = 1; // (upstream also lit these with KEX's candle light, which Quake VR doesn't draw)
			Ent (m).set (&qfields::frags, 1.0f);
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// };
}

// vr_mg3_chthon.qc:435
void boss_final_missile_blast (glm::vec3 p, float spread, float fx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile_blast);
	const Ent self = game::self ();
	float baseSpeed, orbs, t, t3;
	glm::vec3 spreadVec, target, org, vel, vec, nv, v0;
	// float baseSpeed = 400;
	baseSpeed = 400.0f;
	// if(skill > 2)
	if (G->skill > 2.0f)
	{
		// baseSpeed = 500;
		baseSpeed = 500.0f;
		// else if(skill > 0)
	}
	else if (G->skill > 0.0f)
	{
		// baseSpeed = 450;
		baseSpeed = 450.0f;
	}
	// vector spreadVec = '0.15 0.15 0' + '0.2 0.2 0' * fabs(spread);
	v0 = glm::vec3 (0.200000003f, 0.200000003f, 0.0f) * qbi::fabs (spread);
	spreadVec = glm::vec3 (0.150000006f, 0.150000006f, 0.0f) + v0;
	// float orbs = floor(random() * 6 + 0.5);
	t3 = qbi::random () * 6.0f;
	orbs = qbi::floor (t3 + 0.5f);
	// vector target = VR_AI_Origin(self.enemy);
	target = qc::VR_AI_Origin (self, self->enemy);
	// makevectors(vectoangles(target - self.origin));
	bi::makevectors (bi::vectoangles (target - self->origin));
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = self->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t3 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t3))
	{
		return;
	}
	// float t = vlen(target - org) / baseSpeed;
	t = qbi::vlen (target - org) / baseSpeed;
	// vector vel = VR_AI_Vector(self.enemy.velocity);
	vel = qc::VR_AI_Vector (self, E (self->enemy)->velocity);
	// vel_z = 0;
	vel.z = 0.0f;
	// vector vec = normalize(target + t / 4 * vel - org);
	vec = qbi::normalize ((target + ((t / 4.0f) * vel)) - org);
	// if(fx)
	if (fx != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, org);
		qc::WriteVec3 (to::everyoneLossy (), org);
	}
	// while(orbs > 0)
	for (;;)
	{
		frame.loop ();
		if (!(orbs > 0.0f))
			break;
		// vector nv = normalize(vec + crandom() * spreadVec_x * v_right + crandom() * spreadVec_y * v_up);
		t3 = qc::crandom () * spreadVec.x;
		v0 = vec + (t3 * G->v_right);
		t3 = qc::crandom () * spreadVec.y;
		nv = qbi::normalize (v0 + (t3 * G->v_up));
		// MG3_Chthon_Rock(org + nv * 8, nv, baseSpeed + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		v0 = org + (nv * 8.0f);
		t3 = qc::crandom () * 100.0f;
		qc::MG3_Chthon_Rock (v0, nv, baseSpeed + t3, qstr::owned_mg3_progs_rogue_sphere_mdl);
		// orbs = orbs - 1;
		orbs = orbs - 1.0f;
	}
	// }
	// };
}

// vr_mg3_chthon.qc:471
void boss_final_missile (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_missile);
	float t0;
	int m;
	glm::vec3 org, vec, v0;
	// if(self.spawnflags & MG3_CHTHON_KILLABLE)
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// boss_final_missile_line_b(p);
		qc::boss_final_missile_line_b (p);
		// return;
		return;
	}
	// makevectors(vectoangles(VR_AI_Origin(self.enemy) - self.origin));
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
	bi::makevectors (bi::vectoangles (QV (OFS_RETURN) - E (G->self)->origin));
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = E (G->self)->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady (game::self (), org);
	if (!QI (t0))
	{
		return;
	}
	// vector vec = normalize(VR_AI_Origin(self.enemy) - org); // (upstream: no lead on any skill)
	vec = qbi::normalize (qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) - org);
	// entity m = launch_spike(org, vec);
	m = qc::launch_spike (org, vec).ofs ();
	// setmodel(m, "progs/lavaball.mdl");
	bi::setmodel (Ent (m), qstr::progs_lavaball_mdl);
	// m.avelocity = '200 100 300';
	Ent (m).set (&qfields::avelocity, glm::vec3 (200.0f, 100.0f, 300.0f));
	// setsize(m, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (m), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// m.velocity = vec * 300;
	Ent (m).set (&qfields::velocity, vec * 300.0f);
	// m.touch = T_MissileTouch; // (a rocket's blast)
	Ent (m).set (&qfields::touch, G->T_MissileTouch);
	// mg3_chthon_lavaballs = mg3_chthon_lavaballs + 1;
	G->mg3_chthon_lavaballs = G->mg3_chthon_lavaballs + 1.0f;
	// sound(self, CHAN_WEAPON, "boss1/throw.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::boss1_throw_wav, 1.0f, G->TRUE_);
	// if(self.enemy.health <= 0)
	if (E (E (G->self)->enemy)->health <= 0.0f)
	{
		// boss_final_idle1();
		game::playFrame (G->boss_final_idle1);
	}
	// };
}

// vr_mg3_chthon.qc:499
void MG3_Chthon_SpiralStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_SpiralStep);
	const Ent self = game::self ();
	float arm;
	int t1 = I (86383); // (read before written on a path: the VM's slot)
	int m, t0;
	// if(!self.owner || self.owner.health <= 0 || self.owner.classname != "monster_boss")
	t0 = QI (QCPP_ENOT (self->owner));
	if (!t0)
	{
		t1 = QI (E (self->owner)->health <= 0.0f);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (self->owner)->classname, qstr::monster_boss));
	}
	if (QF (t0) || QF (t1))
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// self.angles = self.angles + '0 5 0';
	self.set (&qfields::angles, self->angles + glm::vec3 (0.0f, 5.0f, 0.0f));
	// self.count = self.count - 1;
	t1 = QCPP_ADDRESS (G->self, fld::count, 407740);
	QCPP_STOREP (t1, QI (self->count - 1.0f));
	// if(skill < 2 && (self.count % 10) < 5)
	t0 = QI (G->skill < 2.0f);
	if (t0)
	{
		t1 = QI (qc::mod (self->count, 10.0f) < 5.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// return;
		return;
	}
	// float arm = 3;
	arm = 3.0f;
	// while(arm >= 0)
	for (;;)
	{
		frame.loop ();
		if (!(arm >= 0.0f))
			break;
		// makevectors(self.angles + '0 1 0' * 90 * arm);
		bi::makevectors (self->angles + (glm::vec3 (0.0f, 90.0f, 0.0f) * arm));
		// entity m = MG3_Chthon_Rock(self.origin + v_forward * 100, v_forward, 100, "owned/mg3/progs/rogue/plasma.mdl");
		m = qc::MG3_Chthon_Rock (self->origin + (G->v_forward * 100.0f), G->v_forward, 100.0f, qstr::owned_mg3_progs_rogue_plasma_mdl)
		        .ofs ();
		// m.owner = self.owner;
		Ent (m).set (&qfields::owner, self->owner);
		// m.nextthink = time + 30;
		Ent (m).set (&qfields::nextthink, G->time + 30.0f);
		// arm = arm - 1;
		arm = arm - 1.0f;
	}
	// }
	// };
}

// vr_mg3_chthon.qc:521
void MG3_Chthon_Spiral (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Spiral);
	float ternary;
	int s;
	glm::vec3 vec;
	// entity s = spawn();
	s = bi::spawn ().ofs ();
	// s.classname = "chthon_spiral";
	Ent (s).set (&qfields::classname, qstr::chthon_spiral);
	// setorigin(s, self.origin + '0 0 60');
	bi::setorigin (Ent (s), self->origin + glm::vec3 (0.0f, 0.0f, 60.0f));
	// vector vec = self.enemy.origin - self.origin;
	vec = E (self->enemy)->origin - self->origin;
	// vec_z = 0;
	vec.z = 0.0f;
	// s.angles = vectoangles(normalize(vec));
	Ent (s).set (&qfields::angles, bi::vectoangles (qbi::normalize (vec)));
	// s.owner = self;
	Ent (s).set (&qfields::owner, self);
	// s.delay = (skill <= 2) ? 0.2 : 0.15;
	if (G->skill <= 2.0f)
	{
		ternary = 0.200000003f;
	}
	else
	{
		ternary = 0.150000006f;
	}
	Ent (s).set (&qfields::delay, ternary);
	// s.count = 50;
	Ent (s).set (&qfields::count, 50.0f);
	// s.think = MG3_Chthon_SpiralStep;
	Ent (s).set (&qfields::think, G->MG3_Chthon_SpiralStep);
	// s.nextthink = time + s.delay;
	Ent (s).set (&qfields::nextthink, G->time + E (s)->delay);
	// mg3_chthon_spirals = mg3_chthon_spirals + 1;
	G->mg3_chthon_spirals = G->mg3_chthon_spirals + 1.0f;
	// };
}

// vr_mg3_chthon.qc:539
void MG3_Chthon_Circle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Circle);
	const Ent self = game::self ();
	float steps, t0;
	int m;
	glm::vec3 tang;
	// vector tang = '0 0 0';
	tang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float steps = 72;
	steps = 72.0f;
	// while(steps > 0)
	for (;;)
	{
		frame.loop ();
		if (!(steps > 0.0f))
			break;
		// makevectors(tang);
		bi::makevectors (tang);
		// entity m = MG3_Chthon_Rock(self.origin, v_forward, 250 + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		t0 = qc::crandom () * 100.0f;
		m = qc::MG3_Chthon_Rock (self->origin, G->v_forward, 250.0f + t0, qstr::owned_mg3_progs_rogue_sphere_mdl).ofs ();
		// m.nextthink = time + 20;
		Ent (m).set (&qfields::nextthink, G->time + 20.0f);
		// if(steps % 4 == 0)
		t0 = qc::mod (steps, 4.0f) == 0.0f;
		if (QI (t0))
		{
			// m.effects = m.effects | EF_DIMLIGHT;
			Ent (m).set (&qfields::effects, (float)((int)E (m)->effects | (int)G->FL_CLIENT_));
		}
		// tang = tang + '0 5 0';
		tang = tang + glm::vec3 (0.0f, 5.0f, 0.0f);
		// steps = steps - 1;
		steps = steps - 1.0f;
	}
	// }
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// self.nextthink = time + 21;
	self.set (&qfields::nextthink, G->time + 21.0f);
	// };
}

// vr_mg3_chthon.qc:556
void MG3_Chthon_CircleLater (Ent self, float wait)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_CircleLater);
	int t;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "chthon_circle";
	Ent (t).set (&qfields::classname, qstr::chthon_circle);
	// t.origin = self.origin + '0 0 60';
	Ent (t).set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 60.0f));
	// t.think = MG3_Chthon_Circle;
	Ent (t).set (&qfields::think, G->MG3_Chthon_Circle);
	// t.nextthink = time + wait;
	Ent (t).set (&qfields::nextthink, G->time + wait);
	// };
}

// vr_mg3_chthon.qc:569
void MG3_Chthon_Body (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Body);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/boss.mdl");
	bi::setmodel (self, qstr::progs_boss_mdl);
	// setsize(self, '-128 -128 -24', '128 128 256');
	bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
	// };
}

// vr_mg3_chthon.qc:578
void boss_final_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_awake);
	// MG3_Chthon_Body();
	qc::MG3_Chthon_Body (self);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.attack_finished = time + 3;
	self.set (&qfields::attack_finished, G->time + 3.0f);
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.th_die = boss_final_death1;
	self.set (&qfields::th_die, G->boss_final_death1);
	// self.health = 12000;
	self.set (&qfields::health, 12000.0f);
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// self.use = monster_use; // (not woken twice)
	self.set (&qfields::use, G->monster_use);
	// self.th_pain = boss_final_pain;
	self.set (&qfields::th_pain, G->boss_final_pain);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// boss_final_rise1();
	game::playFrame (G->boss_final_rise1, self);
	// };
}

// vr_mg3_chthon.qc:600
void boss_final_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::boss_final_pain);
	float t1 = F (86383); // (read before written on a path: the VM's slot)
	float fit, t0;
	// if(self.attack_finished > time || self.pain_finished > time || self.mg3_chthon_immune)
	t0 = self->attack_finished > G->time || self->pain_finished > G->time;
	t1 = self->mg3_chthon_immune;
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float fit = 0; // 1 shock a, 2 shock b
	fit = 0.0f;
	// if(self.frags == 0)
	if (self->frags == 0.0f)
	{
		// fit = 1; self.frags = 1;
		fit = 1.0f;
		self.set (&qfields::frags, 1.0f);
	}
	// if(self.frags == 1 && self.health < self.max_health * 0.83)
	if (self->frags == 1.0f && self->health < (self->max_health * 0.829999983f))
	{
		// fit = 1; self.frags = 2;
		fit = 1.0f;
		self.set (&qfields::frags, 2.0f);
	}
	// if(self.frags == 2 && self.health < self.max_health * 0.66)
	if (self->frags == 2.0f && self->health < (self->max_health * 0.660000026f))
	{
		// fit = 1; self.frags = 3;
		fit = 1.0f;
		self.set (&qfields::frags, 3.0f);
	}
	// if(self.frags == 3 && self.health < self.max_health * 0.5)
	if (self->frags == 3.0f && self->health < (self->max_health * 0.5f))
	{
		// fit = 2; self.frags = 4;
		fit = 2.0f;
		self.set (&qfields::frags, 4.0f);
	}
	// if(self.frags == 4 && self.health < self.max_health * 0.33)
	if (self->frags == 4.0f && self->health < (self->max_health * 0.330000013f))
	{
		// fit = 1; self.frags = 5;
		fit = 1.0f;
		self.set (&qfields::frags, 5.0f);
	}
	// if(self.frags == 5 && self.health < self.max_health * 0.16)
	if (self->frags == 5.0f && self->health < (self->max_health * 0.159999996f))
	{
		// fit = 2; self.frags = 6;
		fit = 2.0f;
		self.set (&qfields::frags, 6.0f);
	}
	// if(!fit)
	if (!QI (fit))
	{
		// return;
		return;
	}
	// self.mg3_chthon_immune = 1;
	self.set (&qfields::mg3_chthon_immune, 1.0f);
	// sound(self, CHAN_WEAPON, "boss1/pain.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::boss1_pain_wav, 1.0f, G->TRUE_);
	// self.pain_finished = time + 3;
	self.set (&qfields::pain_finished, G->time + 3.0f);
	// if(fit == 2)
	if (fit == 2.0f)
	{
		// boss_final_shockb1();
		game::playFrame (G->boss_final_shockb1);
		// };
		return;
	}
	// boss_final_shocka1();
	game::playFrame (G->boss_final_shocka1);
	// };
}

// vr_mg3_chthon.qc:644
float MG3_ChthonDamage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ChthonDamage);
	float t5 = F (86387); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(targ.spawnflags & MG3_CHTHON_KILLABLE))
	if (!QI ((float)((int)E (targ)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// return damage;
		return damage;
	}
	// if(targ.mg3_chthon_immune)
	if (E (targ)->mg3_chthon_immune != 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// if(attacker.classname == "monster_lava_man")
	if (QCPP_SEQ (E (attacker)->classname, qstr::monster_lava_man))
	{
		// return 0;
		return 0.0f;
	}
	// if(inflictor.classname == "hiplaser")
	if (QCPP_SEQ (E (inflictor)->classname, qstr::hiplaser))
	{
		// return damage;
		return damage;
	}
	// if(attacker.classname == "player" && hit_kind == QVR_HITKIND_SHOT && hit_hand >= 0 &&
	t0 = QCPP_SEQ (E (attacker)->classname, qstr::player) && (G->hit_kind == G->AID_LAVA_NAILS_);
	t0 = t0 && (G->hit_hand >= 0.0f);
	if (QI (t0))
	{
		// VRGetEntWeapon(attacker, hit_hand) == WID_LIGHTNING)
		t5 = ((E (attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) +
		      (E (attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand))) == 11.0f;
	}
	if (t0 && t5)
	{
		// return damage;
		return damage;
	}
	// return damage * 0.8;
	return damage * 0.800000012f;
}

// vr_mg3_chthon.qc:665
void VR_ComfortFade (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ComfortFade);
	// if(!p.ishuman)
	if (!QI (E (p)->ishuman))
	{
		// return;
		return;
	}
	// stuffcmd(p, "vr_comfort_fade\n");
	qc::stuffcmd (p, qstr::vr_comfort_fade_nl);
	// mg3_chthon_fades = mg3_chthon_fades + 1;
	G->mg3_chthon_fades = G->mg3_chthon_fades + 1.0f;
	// };
}

// vr_mg3_chthon.qc:677
void MG3_Chthon_Teleport (float variant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Teleport);
	float t0;
	int pointClass, e, pt, p;
	glm::vec3 from;
	// string pointClass = "info_boss_teleport_first";
	pointClass = qstr::info_boss_teleport_first.id ();
	// if(variant)
	t0 = variant != 0.0f;
	if (QI (t0))
	{
		// pointClass = "info_boss_teleport_second";
		pointClass = qstr::info_boss_teleport_second.id ();
		// e = find(world, classname, "monster_boss"); // (the map's Chthon of Dawn of the Machine first, then any)
		e = bi::find (G->world, fld::classname, qstr::monster_boss).ofs ();
		// while(e && !e.mg3_chthon)
		for (;;)
		{
			frame.loop ();
			if (e)
			{
				t0 = !E (e)->mg3_chthon;
			}
			t0 = QF (e) && t0;
			if (!QI (t0))
				break;
			// e = find(e, classname, "monster_boss");
			e = bi::find (Ent (e), fld::classname, qstr::monster_boss).ofs ();
		}
		// if(!e)
		if (!e)
		{
			// e = find(world, classname, "monster_boss");
			e = bi::find (G->world, fld::classname, qstr::monster_boss).ofs ();
		}
		// pt = find(world, classname, "info_boss_teleport_boss");
		pt = bi::find (G->world, fld::classname, qstr::info_boss_teleport_boss).ofs ();
		// if(pt && e)
		t0 = QF (pt) && QF (e);
		if (QI (t0))
		{
			// setorigin(e, pt.origin);
			bi::setorigin (Ent (e), E (pt)->origin);
			// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
			qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
			// WriteVec3(MSG_BROADCAST, e.origin);
			qc::WriteVec3 (to::everyoneLossy (), E (e)->origin);
			// e.think = boss_final_rise1;
			Ent (e).set (&qfields::think, G->boss_final_rise1);
			// e.nextthink = time + 0.1;
			t0 = G->time + 0.100000001f;
			Ent (e).set (&qfields::nextthink, t0);
		}
		// pt = find(world, classname, pointClass);
	}
	pt = bi::find (G->world, fld::classname, Str (pointClass)).ofs ();
	// while(pt)
	for (;;)
	{
		frame.loop ();
		if (!pt)
			break;
		// pt.wait = 0; // (free)
		t0 = QF (QCPP_ADDRESS (pt, fld::wait, 408104));
		QCPP_STOREP (QI (t0), I (616));
		// pt = find(pt, classname, pointClass);
		pt = bi::find (Ent (pt), fld::classname, Str (pointClass)).ofs ();
	}
	// }
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// pt = find(world, classname, pointClass);
		pt = bi::find (G->world, fld::classname, Str (pointClass)).ofs ();
		// while(pt && pt.wait != 0)
		for (;;)
		{
			frame.loop ();
			if (pt)
			{
				t0 = E (pt)->wait != 0.0f;
			}
			t0 = QF (pt) && t0;
			if (!QI (t0))
				break;
			// pt = find(pt, classname, pointClass);
			pt = bi::find (Ent (pt), fld::classname, Str (pointClass)).ofs ();
		}
		// if(!pt)
		if (!pt)
		{
			// dprint("Chthon: no free teleport point for a player\n");
			bi::dprint (qstr::chthon_no_free_teleport_point_for);
			// return;
			return;
		}
		// pt.wait = 1;
		Ent (pt).set (&qfields::wait, 1.0f);
		// vector from = p.origin;
		from = E (p)->origin;
		// setorigin(p, pt.origin);
		bi::setorigin (Ent (p), E (pt)->origin);
		// p.angles = pt.mangle;
		Ent (p).set (&qfields::angles, E (pt)->mangle);
		// p.flags = p.flags - (p.flags & FL_ONGROUND);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->FL_ONGROUND_);
		Ent (p).set (&qfields::flags, t0);
		// p.fixangle = TRUE;
		Ent (p).set (&qfields::fixangle, G->TRUE_);
		// p.velocity = '0 0 300';
		t0 = QF (QCPP_ADDRESS (p, fld::velocity, 408155));
		QCPP_STOREPV3 (QI (t0), glm::vec3 (0.0f, 0.0f, 300.0f));
		// VR_Carry_Teleported(p, from);
		qc::VR_Carry_Teleported (Ent (p), from);
		// VR_ComfortFade(p);
		qc::VR_ComfortFade (Ent (p));
		// makevectors(pt.mangle);
		bi::makevectors (E (pt)->mangle);
		// spawn_tfog(pt.origin + v_forward * 32);
		qc::spawn_tfog (E (pt)->origin + (G->v_forward * 32.0f));
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

/*QUAKED info_boss_teleport_first (1 0 0) (-16 -16 -24) (16 16 32)
Where Dawn of the Machine's Chthon sends the players at his third phase (one point each).
*/
// vr_mg3_chthon.qc:737
void info_boss_teleport_first (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_first);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// self.origin = self.origin + '0 0 27';
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 27.0f));
	// };
}

/*QUAKED info_boss_teleport_second (1 0 0) (-16 -16 -24) (16 16 32)
Where trigger_boss_teleport (spawnflag 1) sends the players (one point each).
*/
// vr_mg3_chthon.qc:748
void info_boss_teleport_second (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_second);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// self.origin = self.origin + '0 0 27';
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 27.0f));
	// };
}

/*QUAKED info_boss_teleport_boss (1 0 0) (-16 -16 -24) (16 16 32)
Where trigger_boss_teleport (spawnflag 1) sends Dawn of the Machine's Chthon; he rises there.
*/
// vr_mg3_chthon.qc:759
void info_boss_teleport_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_boss_teleport_boss);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// };
}

// vr_mg3_chthon.qc:766
void trigger_boss_teleport_use (Ent self)
{
	const FnFrame frame (fnum::trigger_boss_teleport_use);
	// MG3_Chthon_Teleport(self.spawnflags & 1);
	qc::MG3_Chthon_Teleport ((float)((int)self->spawnflags & (int)1.0f));
	// };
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
	// self.use = trigger_boss_teleport_use;
	self.set (&qfields::use, G->trigger_boss_teleport_use);
	// };
}

// vr_mg3_chthon.qc:785
void MG3_Chthon_Gib (glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Gib);
	float r;
	int g_, t0, t1;
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.origin = org;
	Ent (g_).set (&qfields::origin, org);
	// float r = random();
	r = qbi::random ();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// setmodel(g, "progs/gib1.mdl");
		bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
		// else if(r < 0.6)
	}
	else if (r < 0.600000024f)
	{
		// setmodel(g, "progs/gib2.mdl");
		bi::setmodel (Ent (g_), qstr::progs_gib2_mdl);
		// else
		// setmodel(g, "progs/gib3.mdl");
	}
	else
	{
		bi::setmodel (Ent (g_), qstr::progs_gib3_mdl);
		// setsize(g, '0 0 0', '0 0 0');
	}
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.velocity = VR_Gore_Fling(dir * (800 + crandom() * 200));
	t0 = QI (qc::crandom () * 200.0f);
	Ent (g_).set (&qfields::velocity, qc::VR_Gore_Fling (dir * (800.0f + QF (t0))));
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_NOT;
	Ent (g_).set (&qfields::solid, 0.0f);
	// g.avelocity_x = random() * 600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity, 408252, QF (t0));
	// g.avelocity_y = random() * 600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity_y, 408256, QF (t0));
	// g.avelocity_z = random() * 600;
	t0 = QI (qbi::random () * 600.0f);
	QSETF (g_, fld::avelocity_z, 408260, QF (t0));
	// g.think = SUB_Remove;
	Ent (g_).set (&qfields::think, G->SUB_Remove);
	// g.ltime = time;
	Ent (g_).set (&qfields::ltime, G->time);
	// g.nextthink = time + 10 + random() * 10;
	t0 = QI (G->time + 10.0f);
	t1 = QI (qbi::random () * 10.0f);
	t0 = QI (QF (t0) + QF (t1));
	Ent (g_).set (&qfields::nextthink, QF (t0));
	// g.frame = 0;
	Ent (g_).set (&qfields::frame, 0.0f);
	// g.flags = 0;
	Ent (g_).set (&qfields::flags, 0.0f);
	// VR_MakeGibGrabbable(g);
	qc::VR_MakeGibGrabbable (Ent (g_));
	// VR_Gib_MakeDestroyable(g, 1);
	qc::VR_Gib_MakeDestroyable (Ent (g_), 1.0f);
	// VR_Gore_WatchFling(g);
	qc::VR_Gore_WatchFling (Ent (g_));
	// particle2(org, g.velocity, QVR_PARTICLE_PRESET_BLOOD, 40);
	bi::particle2 (org, E (g_)->velocity, G->TRUE_, 40.0f);
	// mg3_chthon_gibs = mg3_chthon_gibs + 1;
	G->mg3_chthon_gibs = G->mg3_chthon_gibs + 1.0f;
	// };
}

// vr_mg3_chthon.qc:817
void MG3_Chthon_End (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_End);
	// mg3_chthon_endings = mg3_chthon_endings + 1;
	G->mg3_chthon_endings = G->mg3_chthon_endings + 1.0f;
	// MG3_BossEnding();
	qc::MG3_BossEnding ();
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg3_chthon.qc:827
void MG3_Chthon_Finale (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Finale);
	float i, z, rad, a;
	int t;
	glm::vec3 dir;
	// sound(self, CHAN_VOICE, "boss2/pop2.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss2_pop2_wav, 1.0f, G->TRUE_);
	// float i = 1;
	i = 1.0f;
	// while(i < 51)
	for (;;)
	{
		frame.loop ();
		if (!(i < 51.0f))
			break;
		// if(i != 19)
		if (i != 19.0f)
		{
			// float z = 1.01 - 0.02 * i;
			z = 1.00999999f - (0.0199999996f * i);
			// float rad = sqrt(1 - z * z);
			rad = qbi::sqrt (1.0f - (z * z));
			// float a = (i - 1) * -137.508;
			a = (i - 1.0f) * -137.507996f;
			// vector dir = '0 0 0';
			dir = glm::vec3 (0.0f, 0.0f, 0.0f);
			// dir_x = rad * cos(a * (3.14159265 / 180));
			dir.x = rad * qbi::cos (a * 0.0174532924f);
			// dir_y = rad * sin(a * (3.14159265 / 180));
			dir.y = rad * qbi::sin (a * 0.0174532924f);
			// dir_z = z;
			dir.z = z;
			// MG3_Chthon_Gib(self.origin + dir * 64 + '0 0 48', dir);
			qc::MG3_Chthon_Gib ((self->origin + (dir * 64.0f)) + glm::vec3 (0.0f, 0.0f, 48.0f), dir);
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// if(self.mg3_chthon == 1 && MG3_Campaign())
	if (self->mg3_chthon == 1.0f && qc::MG3_Campaign ())
	{
		// entity t = spawn();
		t = bi::spawn ().ofs ();
		// t.classname = "chthon_ending";
		Ent (t).set (&qfields::classname, qstr::chthon_ending);
		// t.think = MG3_Chthon_End;
		Ent (t).set (&qfields::think, G->MG3_Chthon_End);
		// t.nextthink = time + 8;
		Ent (t).set (&qfields::nextthink, G->time + 8.0f);
	}
	// };
}

// vr_mg3_chthon.qc:857
void MG3_Chthon_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_Precache);
	// precache_model("progs/boss.mdl");
	bi::precache_model (qstr::progs_boss_mdl);
	// precache_model("progs/lavaball.mdl");
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_model("owned/mg3/progs/rogue/sphere.mdl");
	bi::precache_model (qstr::owned_mg3_progs_rogue_sphere_mdl);
	// precache_model("owned/mg3/progs/rogue/plasma.mdl");
	bi::precache_model (qstr::owned_mg3_progs_rogue_plasma_mdl);
	// precache_model("progs/gib1.mdl");
	bi::precache_model (qstr::progs_gib1_mdl);
	// precache_model("progs/gib2.mdl");
	bi::precache_model (qstr::progs_gib2_mdl);
	// precache_model("progs/gib3.mdl");
	bi::precache_model (qstr::progs_gib3_mdl);
	// precache_sound("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound("boss1/out1.wav");
	bi::precache_sound (qstr::boss1_out1_wav);
	// precache_sound("boss1/sight1.wav");
	bi::precache_sound (qstr::boss1_sight1_wav);
	// precache_sound("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// precache_sound("boss1/throw.wav");
	bi::precache_sound (qstr::boss1_throw_wav);
	// precache_sound("boss1/pain.wav");
	bi::precache_sound (qstr::boss1_pain_wav);
	// precache_sound("boss1/death.wav");
	bi::precache_sound (qstr::boss1_death_wav);
	// precache_sound("boss2/pop2.wav");
	bi::precache_sound (qstr::boss2_pop2_wav);
	// };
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
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_Chthon_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_Chthon_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		return;
	}
	// MG3_Chthon_Precache();
	qc::MG3_Chthon_Precache ();
	// self.classname = "monster_boss";
	self.set (&qfields::classname, qstr::monster_boss);
	// self.mg3_chthon = 1;
	self.set (&qfields::mg3_chthon, 1.0f);
	// self.mg3_chthon_immune = 1;
	self.set (&qfields::mg3_chthon_immune, 1.0f);
	// self.flags = FL_MONSTER;
	self.set (&qfields::flags, G->FL_MONSTER_);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.th_run = boss_final_missile1; // (HuntTarget's, upstream)
	self.set (&qfields::th_run, G->boss_final_missile1);
	// self.frags = 0;
	self.set (&qfields::frags, 0.0f);
	// self.use = boss_final_awake;
	self.set (&qfields::use, G->boss_final_awake);
	// };
}

// vr_mg3_chthon.qc:904
void MG3_Chthon_SpawnerWake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_SpawnerWake);
	// activator = self.enemy;
	G->activator = self->enemy;
	// if(!activator)
	if (!G->activator)
	{
		// activator = VR_Player();
		G->activator = bi::find (G->world, fld::classname, qstr::player);
	}
	// boss_final_awake();
	qc::boss_final_awake (self);
	// };
}

// vr_mg3_chthon.qc:911
void MG3_Chthon_FromSpawner (Ent self, Ent user)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Chthon_FromSpawner);
	// self.classname = "monster_boss_final";
	self.set (&qfields::classname, qstr::monster_boss_final);
	// monster_boss_final();
	qc::monster_boss_final (self);
	// if(self.classname != "monster_boss")
	if (QI (QCPP_SNE (self->classname, qstr::monster_boss)))
	{
		// return; // (removed: no data)
		return;
	}
	// self.mg3_chthon = 2;
	self.set (&qfields::mg3_chthon, 2.0f);
	// self.spawnflags = MG3_CHTHON_KILLABLE;
	self.set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
	// self.enemy = user;
	self.set (&qfields::enemy, user);
	// self.think = MG3_Chthon_SpawnerWake;
	self.set (&qfields::think, G->MG3_Chthon_SpawnerWake);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_vr_mg3_chthon[] = {
	// vr_mg3_chthon.qc:92
	{fnum::boss_final_rise1, 0, fnum::boss_final_rise2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, qstr::boss1_out1_wav, 1.0f, G->TRUE_); }}, // $rise1
	{fnum::boss_final_rise2, 1, fnum::boss_final_rise3, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_); }}, // $rise2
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
namespace qct
{
void MG3_Chthon_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_Chthon_Available ();
}
void boss_final_face ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_face (game::self ());
	QCPP_DONEG ();
}
void boss_final_decide ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_decide (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_HasArena ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_Chthon_HasArena ();
}
void MG3_Chthon_UseField ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_UseField (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void boss_final_upgrade ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_upgrade ();
	QCPP_DONEG ();
}
void MG3_Chthon_Rock ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_Chthon_Rock (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3))).ofs ();
}
void MG3_Chthon_RadiusDamage ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_RadiusDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void boss_final_missile_line_b ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile_line_b (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void boss_final_missile_blast ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile_blast (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void boss_final_missile ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_missile (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_Chthon_SpiralStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_SpiralStep ();
	QCPP_DONEG ();
}
void MG3_Chthon_Spiral ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Spiral (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_Circle ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Circle ();
	QCPP_DONEG ();
}
void MG3_Chthon_CircleLater ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_CircleLater (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_Chthon_Body ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Body (game::self ());
	QCPP_DONEG ();
}
void boss_final_awake ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_awake (game::self ());
	QCPP_DONEG ();
}
void boss_final_pain ()
{
	float* const qg = qcvm->globals;
	qc::boss_final_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_ChthonDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ChthonDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_ComfortFade ()
{
	float* const qg = qcvm->globals;
	qc::VR_ComfortFade (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG3_Chthon_Teleport ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Teleport (F (OFS_PARM0));
	QCPP_DONEG ();
}
void info_boss_teleport_first ()
{
	float* const qg = qcvm->globals;
	qc::info_boss_teleport_first (game::self ());
	QCPP_DONEG ();
}
void info_boss_teleport_second ()
{
	float* const qg = qcvm->globals;
	qc::info_boss_teleport_second (game::self ());
	QCPP_DONEG ();
}
void info_boss_teleport_boss ()
{
	float* const qg = qcvm->globals;
	qc::info_boss_teleport_boss (game::self ());
	QCPP_DONEG ();
}
void trigger_boss_teleport_use ()
{
	float* const qg = qcvm->globals;
	qc::trigger_boss_teleport_use (game::self ());
	QCPP_DONEG ();
}
void trigger_boss_teleport ()
{
	float* const qg = qcvm->globals;
	qc::trigger_boss_teleport (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_Gib ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Gib (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_Chthon_End ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_End (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_Finale ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Finale (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_Precache ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_Precache ();
	QCPP_DONEG ();
}
void monster_boss_final ()
{
	float* const qg = qcvm->globals;
	qc::monster_boss_final (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_SpawnerWake ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_SpawnerWake (game::self ());
	QCPP_DONEG ();
}
void MG3_Chthon_FromSpawner ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Chthon_FromSpawner (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
