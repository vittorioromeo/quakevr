// ad_mon_zombie.cpp -- the game code of QuakeC's ad/ad_mon_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_zombie.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_zombie.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int nextthink = 46;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_zombie_stand1 = 12807;
constexpr int ad_zombie_stand2 = 12808;
constexpr int ad_zombie_stand3 = 12809;
constexpr int ad_zombie_stand4 = 12810;
constexpr int ad_zombie_stand5 = 12811;
constexpr int ad_zombie_stand6 = 12812;
constexpr int ad_zombie_stand7 = 12813;
constexpr int ad_zombie_stand8 = 12814;
constexpr int ad_zombie_stand9 = 12815;
constexpr int ad_zombie_stand10 = 12816;
constexpr int ad_zombie_stand11 = 12817;
constexpr int ad_zombie_stand12 = 12818;
constexpr int ad_zombie_stand13 = 12819;
constexpr int ad_zombie_stand14 = 12820;
constexpr int ad_zombie_stand15 = 12821;
constexpr int ad_zombie_walk1 = 12822;
constexpr int ad_zombie_walk2 = 12823;
constexpr int ad_zombie_walk3 = 12824;
constexpr int ad_zombie_walk4 = 12825;
constexpr int ad_zombie_walk5 = 12826;
constexpr int ad_zombie_walk6 = 12827;
constexpr int ad_zombie_walk7 = 12828;
constexpr int ad_zombie_walk8 = 12829;
constexpr int ad_zombie_walk9 = 12830;
constexpr int ad_zombie_walk10 = 12831;
constexpr int ad_zombie_walk11 = 12832;
constexpr int ad_zombie_walk12 = 12833;
constexpr int ad_zombie_walk13 = 12834;
constexpr int ad_zombie_walk14 = 12835;
constexpr int ad_zombie_walk15 = 12836;
constexpr int ad_zombie_walk16 = 12837;
constexpr int ad_zombie_walk17 = 12838;
constexpr int ad_zombie_walk18 = 12839;
constexpr int ad_zombie_walk19 = 12840;
constexpr int ad_zombie_run1 = 12841;
constexpr int ad_zombie_run2 = 12842;
constexpr int ad_zombie_run3 = 12843;
constexpr int ad_zombie_run4 = 12844;
constexpr int ad_zombie_run5 = 12845;
constexpr int ad_zombie_run6 = 12846;
constexpr int ad_zombie_run7 = 12847;
constexpr int ad_zombie_run8 = 12848;
constexpr int ad_zombie_run9 = 12849;
constexpr int ad_zombie_run10 = 12850;
constexpr int ad_zombie_run11 = 12851;
constexpr int ad_zombie_run12 = 12852;
constexpr int ad_zombie_run13 = 12853;
constexpr int ad_zombie_run14 = 12854;
constexpr int ad_zombie_run15 = 12855;
constexpr int ad_zombie_run16 = 12856;
constexpr int ad_zombie_run17 = 12857;
constexpr int ad_zombie_run18 = 12858;
constexpr int ad_ZombieThrowFlesh = 12859;
constexpr int ad_zombie_atta1 = 12860;
constexpr int ad_zombie_atta2 = 12861;
constexpr int ad_zombie_atta3 = 12862;
constexpr int ad_zombie_atta4 = 12863;
constexpr int ad_zombie_atta5 = 12864;
constexpr int ad_zombie_atta6 = 12865;
constexpr int ad_zombie_atta7 = 12866;
constexpr int ad_zombie_atta8 = 12867;
constexpr int ad_zombie_atta9 = 12868;
constexpr int ad_zombie_atta10 = 12869;
constexpr int ad_zombie_atta11 = 12870;
constexpr int ad_zombie_atta12 = 12871;
constexpr int ad_zombie_atta13 = 12872;
constexpr int ad_zombie_attb1 = 12873;
constexpr int ad_zombie_attb2 = 12874;
constexpr int ad_zombie_attb3 = 12875;
constexpr int ad_zombie_attb4 = 12876;
constexpr int ad_zombie_attb5 = 12877;
constexpr int ad_zombie_attb6 = 12878;
constexpr int ad_zombie_attb7 = 12879;
constexpr int ad_zombie_attb8 = 12880;
constexpr int ad_zombie_attb9 = 12881;
constexpr int ad_zombie_attb10 = 12882;
constexpr int ad_zombie_attb11 = 12883;
constexpr int ad_zombie_attb12 = 12884;
constexpr int ad_zombie_attb13 = 12885;
constexpr int ad_zombie_attb14 = 12886;
constexpr int ad_zombie_attc1 = 12887;
constexpr int ad_zombie_attc2 = 12888;
constexpr int ad_zombie_attc3 = 12889;
constexpr int ad_zombie_attc4 = 12890;
constexpr int ad_zombie_attc5 = 12891;
constexpr int ad_zombie_attc6 = 12892;
constexpr int ad_zombie_attc7 = 12893;
constexpr int ad_zombie_attc8 = 12894;
constexpr int ad_zombie_attc9 = 12895;
constexpr int ad_zombie_attc10 = 12896;
constexpr int ad_zombie_attc11 = 12897;
constexpr int ad_zombie_attc12 = 12898;
constexpr int ad_zombie_missile = 12899;
constexpr int ad_zombie_paina1 = 12900;
constexpr int ad_zombie_paina2 = 12901;
constexpr int ad_zombie_paina3 = 12902;
constexpr int ad_zombie_paina4 = 12903;
constexpr int ad_zombie_paina5 = 12904;
constexpr int ad_zombie_paina6 = 12905;
constexpr int ad_zombie_paina7 = 12906;
constexpr int ad_zombie_paina8 = 12907;
constexpr int ad_zombie_paina9 = 12908;
constexpr int ad_zombie_paina10 = 12909;
constexpr int ad_zombie_paina11 = 12910;
constexpr int ad_zombie_paina12 = 12911;
constexpr int ad_zombie_painc1 = 12912;
constexpr int ad_zombie_painc2 = 12913;
constexpr int ad_zombie_painc3 = 12914;
constexpr int ad_zombie_painc4 = 12915;
constexpr int ad_zombie_painc5 = 12916;
constexpr int ad_zombie_painc6 = 12917;
constexpr int ad_zombie_painc7 = 12918;
constexpr int ad_zombie_painc8 = 12919;
constexpr int ad_zombie_painc9 = 12920;
constexpr int ad_zombie_painc10 = 12921;
constexpr int ad_zombie_painc11 = 12922;
constexpr int ad_zombie_painc12 = 12923;
constexpr int ad_zombie_painc13 = 12924;
constexpr int ad_zombie_painc14 = 12925;
constexpr int ad_zombie_painc15 = 12926;
constexpr int ad_zombie_painc16 = 12927;
constexpr int ad_zombie_painc17 = 12928;
constexpr int ad_zombie_painc18 = 12929;
constexpr int ad_zombie_paind1 = 12930;
constexpr int ad_zombie_paind2 = 12931;
constexpr int ad_zombie_paind3 = 12932;
constexpr int ad_zombie_paind4 = 12933;
constexpr int ad_zombie_paind5 = 12934;
constexpr int ad_zombie_paind6 = 12935;
constexpr int ad_zombie_paind7 = 12936;
constexpr int ad_zombie_paind8 = 12937;
constexpr int ad_zombie_paind9 = 12938;
constexpr int ad_zombie_paind10 = 12939;
constexpr int ad_zombie_paind11 = 12940;
constexpr int ad_zombie_paind12 = 12941;
constexpr int ad_zombie_paind13 = 12942;
constexpr int ad_zombie_painb1 = 12943;
constexpr int ad_zombie_painb2 = 12944;
constexpr int ad_zombie_painb3 = 12945;
constexpr int ad_zombie_painb4 = 12946;
constexpr int ad_zombie_painb5 = 12947;
constexpr int ad_zombie_painb6 = 12948;
constexpr int ad_zombie_painb7 = 12949;
constexpr int ad_zombie_painb8 = 12950;
constexpr int ad_zombie_painb9 = 12951;
constexpr int ad_zombie_painb10 = 12952;
constexpr int ad_zombie_painb11 = 12953;
constexpr int ad_zombie_painb12 = 12954;
constexpr int ad_zombie_painb13 = 12955;
constexpr int ad_zombie_painb14 = 12956;
constexpr int ad_zombie_painb15 = 12957;
constexpr int ad_zombie_painb16 = 12958;
constexpr int ad_zombie_painb17 = 12959;
constexpr int ad_zombie_painb18 = 12960;
constexpr int ad_zombie_painb19 = 12961;
constexpr int ad_zombie_painb20 = 12962;
constexpr int ad_zombie_painb21 = 12963;
constexpr int ad_zombie_painb22 = 12964;
constexpr int ad_zombie_painb23 = 12965;
constexpr int ad_zombie_painb24 = 12966;
constexpr int ad_zombie_painb25 = 12967;
constexpr int ad_zombie_painb26 = 12968;
constexpr int ad_zombie_painb27 = 12969;
constexpr int ad_zombie_painb28 = 12970;
constexpr int ad_zombie_paine1 = 12971;
constexpr int ad_zombie_paine2 = 12972;
constexpr int ad_zombie_paine3 = 12973;
constexpr int ad_zombie_paine4 = 12974;
constexpr int ad_zombie_paine5 = 12975;
constexpr int ad_zombie_paine6 = 12976;
constexpr int ad_zombie_paine7 = 12977;
constexpr int ad_zombie_paine8 = 12978;
constexpr int ad_zombie_paine9 = 12979;
constexpr int ad_zombie_paine10 = 12980;
constexpr int ad_zombie_paine11 = 12981;
constexpr int ad_zombie_paine12 = 12982;
constexpr int ad_zombie_paine13 = 12983;
constexpr int ad_zombie_paine14 = 12984;
constexpr int ad_zombie_paine15 = 12985;
constexpr int ad_zombie_paine16 = 12986;
constexpr int ad_zombie_paine17 = 12987;
constexpr int ad_zombie_paine18 = 12988;
constexpr int ad_zombie_paine19 = 12989;
constexpr int ad_zombie_paine20 = 12990;
constexpr int ad_zombie_paine21 = 12991;
constexpr int ad_zombie_paine22 = 12992;
constexpr int ad_zombie_paine23 = 12993;
constexpr int ad_zombie_paine24 = 12994;
constexpr int ad_zombie_paine25 = 12995;
constexpr int ad_zombie_paine26 = 12996;
constexpr int ad_zombie_paine27 = 12997;
constexpr int ad_zombie_paine28 = 12998;
constexpr int ad_zombie_paine29 = 12999;
constexpr int ad_zombie_paine30 = 13000;
constexpr int ad_zombie_pain = 13001;
constexpr int ad_zombie_wakeup = 13002;
constexpr int ad_zombie_onground = 13003;
constexpr int ad_zombie_sound = 13004;
constexpr int ad_zombie_die = 13005;
constexpr int ad_zombie_cruc1 = 13006;
constexpr int ad_zombie_cruc2 = 13007;
constexpr int ad_zombie_cruc3 = 13008;
constexpr int ad_zombie_cruc4 = 13009;
constexpr int ad_zombie_cruc5 = 13010;
constexpr int ad_zombie_cruc6 = 13011;
constexpr int ad_zombie_cruc_pain = 13012;
constexpr int ad_zombie_cruc_spawn = 13013;
constexpr int ad_zombie_cruc_setup = 13014;
constexpr int ad_monster_zombie = 13015;
constexpr int ad_monster_mummy = 13016;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm joins_the_zombies_nl {56602}; // " joins the Zombies\n"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_mon_zombie_mdl {68582}; // "progs/mon_zombie.mdl"
constexpr game::StrImm was_mummified_nl {56605}; // " was Mummified\n"
constexpr game::StrImm zombie_idle_w2_wav {55624}; // "zombie/idle_w2.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_z_shot1_wav {55618}; // "zombie/z_shot1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_zombie.qc:56
static void ad_zombie_stand1_act (Ent)
{
	QCPP_VM ();
	// void() ad_zombie_stand1 =[ $stand1,  ad_zombie_stand2 ] {
	// ad_zombie_sound(2); self.solid = ad_SOLID_SLIDEBOX; ad_ai_stand();
	qc::ad_zombie_sound (game::self (), 2.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_zombie.qc:75
static void ad_zombie_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_zombie_walk1  =[ $walk1,  ad_zombie_walk2 ] {
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_walk(0);};
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_zombie.qc:97
static void ad_zombie_run1_act (Ent)
{
	QCPP_VM ();
	// void() ad_zombie_run1  =[ $run1,  ad_zombie_run2 ] {
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_run(1);
	game::self ().set (&qfields::ad_inpain, 0.0f);
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_run (1.0f);
	// };
}

// ad/ad_mon_zombie.qc:122
void ad_ZombieThrowFlesh (Ent self, glm::vec3 ad_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ZombieThrowFlesh);
	float t2;
	glm::vec3 ad_org, ad_dir, ad_ang, ad_avel, v0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_st);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_st);
	// if ( ad_query_configflag(ad_SVR_ZAWARE) || self.ad_no_zaware ) {
	t2 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	if (t2 || self->ad_no_zaware)
	{
		// ad_dir = normalize(self.enemy.origin - ad_org);
		ad_dir = qbi::normalize (E (self->enemy)->origin - ad_org);
		// ad_dir = ad_dir * ad_SPEED_ZOMBFLESH;
		ad_dir = ad_dir * G->ad_CT_REFLECTLIGHT;
		// ad_dir_z = ad_ELEV_ZAXIS;
		ad_dir.z = G->MAX_CHARMER_DISTANCE_;
		// else {
		// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	}
	else
	{
		self.set (&qfields::ad_attack_speed, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
		// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, ad_org, self.enemy.origin, self.ad_attack_speed);
		self.set (&qfields::ad_attack_elev,
		          qc::ad_SUB_Elevation (self, self->ad_attack_elev, ad_org, E (self->enemy)->origin, self->ad_attack_speed));
		// ad_ang = vectoangles(self.enemy.origin - ad_org);
		ad_ang = bi::vectoangles (E (self->enemy)->origin - ad_org);
		// ad_ang_x = -self.ad_attack_elev;
		ad_ang.x = 0.0f - self->ad_attack_elev;
		// makevectors (ad_ang);
		bi::makevectors (ad_ang);
		// ad_dir = v_forward * self.ad_attack_speed;
		ad_dir = G->v_forward * self->ad_attack_speed;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
	}
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_FLESH);
	qc::ad_Launch_Grenade (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_FLESH);
	// };
}

// ad/ad_mon_zombie.qc:161
static void ad_zombie_atta10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_atta10 =[ $atta10, ad_zombie_atta11 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	self.set (&qfields::ad_attack_speed, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_zombie.qc:164
static void ad_zombie_atta11_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_atta11 =[ $atta11, ad_zombie_atta12 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	self.set (&qfields::ad_attack_speed, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_zombie.qc:167
static void ad_zombie_atta12_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_atta12 =[ $atta12, ad_zombie_atta13 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_zombie_atta12, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_zombie_atta12, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// ad_ZombieThrowFlesh('8 12 28');};
	qc::ad_ZombieThrowFlesh (self, glm::vec3 (8.0f, 12.0f, 28.0f));
}

// ad/ad_mon_zombie.qc:184
static void ad_zombie_attb11_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_attb11 =[ $attb11, ad_zombie_attb12 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, G->ad_CT_REFLECTLIGHT));
}

// ad/ad_mon_zombie.qc:186
static void ad_zombie_attb12_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_attb12 =[ $attb12, ad_zombie_attb13 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, G->ad_CT_REFLECTLIGHT));
}

// ad/ad_mon_zombie.qc:188
static void ad_zombie_attb13_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_attb13 =[ $attb13, ad_zombie_attb14 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_zombie_attb13, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_zombie_attb13, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// ad_ZombieThrowFlesh('6 -6 26');};
	qc::ad_ZombieThrowFlesh (self, glm::vec3 (6.0f, -6.0f, 26.0f));
}

// ad/ad_mon_zombie.qc:203
static void ad_zombie_attc9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_attc9  =[ $attc9,  ad_zombie_attc10 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, G->ad_CT_REFLECTLIGHT));
}

// ad/ad_mon_zombie.qc:205
static void ad_zombie_attc10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_attc10 =[ $attc10, ad_zombie_attc11 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, G->ad_CT_REFLECTLIGHT));
}

// ad/ad_mon_zombie.qc:207
static void ad_zombie_attc11_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_attc11 =[ $attc11, ad_zombie_attc12 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_zombie_attc11, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_zombie_attc11, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// ad_ZombieThrowFlesh('18 13 24');};
	qc::ad_ZombieThrowFlesh (self, glm::vec3 (18.0f, 13.0f, 24.0f));
}

// ad/ad_mon_zombie.qc:215
void ad_zombie_missile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_missile);
	// self.lip = self.ad_meleeattack;
	self.set (&qfields::lip, self->ad_meleeattack);
	// while (self.lip == self.ad_meleeattack) {
	for (;;)
	{
		frame.loop ();
		if (!(self->lip == self->ad_meleeattack))
			break;
		// self.lip = rint(random()*3);
		self.set (&qfields::lip, qbi::rint (qbi::random () * 3.0f));
	}
	// }
	// self.ad_meleeattack = self.lip;
	self.set (&qfields::ad_meleeattack, self->lip);
	// if (self.ad_meleeattack == 1) ad_zombie_atta1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		game::playFrame (G->ad_zombie_atta1, self);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_zombie_attb1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		game::playFrame (G->ad_zombie_attb1, self);
		// };
		return;
	}
	// else ad_zombie_attc1 ();
	game::playFrame (G->ad_zombie_attc1, self);
	// };
}

// ad/ad_mon_zombie.qc:312
static void ad_zombie_painb28_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_painb28 =[ $painb28, ad_zombie_run1  ] {
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets (self);
	}
	// };
}

// ad/ad_mon_zombie.qc:353
static void ad_zombie_paine30_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_paine30 =[ $paine30, ad_zombie_run1  ] {
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets (self);
	}
	// };
}

// ad/ad_mon_zombie.qc:368
void ad_zombie_pain (Ent, Ent ad_attacker, float ad_take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_pain);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.deadflag > ad_DEAD_NO) return;
	if (self->deadflag > G->cVR_OffHand)
	{
		return;
	}
	// self.health = self.max_health;
	t1 = QCPP_ADDRESS (G->self, fld::health, 549515);
	QCPP_STOREP (t1, QI (self->max_health));
	// if (self.ad_inpain > 0 && self.ad_axhitme == 2) {
	t0 = self->ad_inpain > 0.0f;
	if (QI (t0))
	{
		t1 = QI (self->ad_axhitme == 2.0f);
	}
	if (t0 && QF (t1))
	{
		// self.ad_axhitme = 0;    // Reset axe
		self.set (&qfields::ad_axhitme, 0.0f);
		// self.health = self.ad_gibhealth; // Reset Health
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed (self, ad_attacker);  // Gib time
		qc::ad_Killed (G->self, ad_attacker);
		// return;
		return;
	}
	// else self.ad_axhitme = 0; // Reset axe
	self.set (&qfields::ad_axhitme, 0.0f);
	// if (ad_take < ad_MONAI_ZOMBIELOW_DAM || self.ad_inpain == 2) return;
	t0 = ad_take < G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	if (!QI (t0))
	{
		t1 = QI (self->ad_inpain == 2.0f);
	}
	if (t0 || QF (t1))
	{
		return;
	}
	// if (ad_take > ad_MONAI_ZOMBIEHGH_DAM) {
	if (ad_take > G->SVC_FOUNDSECRET_)
	{
		// ad_zombie_paine1();
		game::playFrame (G->ad_zombie_paine1, self);
		// return;
		return;
	}
	// if (self.lefty < time && self.ad_inpain == 1) {
	t0 = self->lefty < G->time;
	if (QI (t0))
	{
		t1 = QI (self->ad_inpain == 1.0f);
	}
	if (t0 && QF (t1))
	{
		// ad_zombie_paine1 ();
		game::playFrame (G->ad_zombie_paine1, self);
		// return;
		return;
	}
	// if (self.ad_inpain) return; // Already in minor pain
	if (self->ad_inpain != 0.0f)
	{
		return;
	}
	// self.ad_inpain = 1;   // Minor pain active
	self.set (&qfields::ad_inpain, 1.0f);
	// self.lefty = time + 0.5; // Wait for second hit
	self.set (&qfields::lefty, G->time + 0.5f);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) ad_zombie_paina1 ();  // 12 frames (bent over, short)
	if (self->lip < 0.25f)
	{
		game::playFrame (G->ad_zombie_paina1, self);
		// };
		return;
	}
	// else if (self.lip < 0.5) ad_zombie_painb1 (); // 28 frames (9 = on ground)
	if (self->lip < 0.5f)
	{
		game::playFrame (G->ad_zombie_painb1, self);
		// };
		return;
	}
	// else if (self.lip < 0.75) ad_zombie_painc1 (); // 18 frames (bent over, long)
	if (self->lip < 0.75f)
	{
		game::playFrame (G->ad_zombie_painc1, self);
		// };
		return;
	}
	// else ad_zombie_paind1 ();      // 13 frames (slight hit)
	game::playFrame (G->ad_zombie_paind1, self);
	// };
}

// ad/ad_mon_zombie.qc:426
void ad_zombie_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_wakeup);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_gibbed || self.deadflag) return; // Do nothing dead (QVR: or killed whole, beheaded)
	t0 = self->ad_gibbed;
	if (t0 || self->deadflag)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // No more using at this point
	self.set (&qfields::use, G->ad_SUB_Null);
	// if (!self.enemy) ad_FindTarget();  // If no enemy, look around?
	if (!self->enemy)
	{
		qc::ad_FindTarget ();
	}
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (!ad_walkmove (0, 0))
	t0 = qc::ad_walkmove (self, 0.0f, 0.0f);
	if (!QI (t0))
	{
		// self.ad_inpain = 2;    // On ground
		self.set (&qfields::ad_inpain, 2.0f);
		// self.nextthink = time + 0.1; // Keep checking
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = self.ad_th_wakeup; // Same function
		self.set (&qfields::think, self->ad_th_wakeup);
		// self.solid = ad_SOLID_NOT;   // No world interaction yet
		self.set (&qfields::solid, 0.0f);
		// self.count = self.count + 1;
		self.set (&qfields::count, self->count + 1.0f);
		// if (self.count > ad_MONAI_ZOMBGRDBLOCK) {
		if (!(self->count > G->VR_GRENSHOT_KNOCK_MIN_))
		{
			return;
		}
		// self.health = self.ad_gibhealth; // Gib time
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);    // Register death
		qc::ad_Killed (G->self, G->self);
		// return;
		return;
	}
	// self.ad_bodyonflr = "";   // Body is chop proof!
	self.set (&qfields::ad_bodyonflr, qstr::empty);
	// self.ad_inpain = 2;    // Animation not finished
	self.set (&qfields::ad_inpain, 2.0f);
	// ad_zombie_sound(6);    // Wake up sound
	qc::ad_zombie_sound (self, 6.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.use = ad_monster_use;   // Just in case interruption
	self.set (&qfields::use, G->ad_monster_use);
	// if (self.ad_zombieflr == ad_MONAI_ZOMBIEUPB) self.think = ad_zombie_painb10;
	if (self->ad_zombieflr == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::think, G->ad_zombie_painb10);
		// };
		return;
	}
	// else self.think = ad_zombie_paine13;
	self.set (&qfields::think, G->ad_zombie_paine13);
	// };
}

// ad/ad_mon_zombie.qc:468
void ad_zombie_onground (Ent self, float ad_frameno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_onground);
	float t0;
	int t1;
	// self.health = self.max_health; // reset health
	self.set (&qfields::health, self->max_health);
	// self.ad_inpain = 2;    // Lying on floor, no pain
	self.set (&qfields::ad_inpain, 2.0f);
	// self.count = 0;     // Reset get up tries
	self.set (&qfields::count, 0.0f);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.ad_bodyonflr = ad_MON_ONFLR;  // mark body for the chop
	self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	// if (ad_frameno == ad_MONAI_ZOMBIEFLR) {
	if (ad_frameno == G->TRUE_)
	{
		// self.nextthink = self.ad_pausetime;
		t1 = QCPP_ADDRESS (self, fld::nextthink, 549665);
		QCPP_STOREP (t1, QI (self->ad_pausetime));
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
		// if (self.aflag < 1 || self.aflag > 2) {
		t0 = self->aflag < 1.0f;
		if (!QI (t0))
		{
			t1 = QI (self->aflag > 2.0f);
		}
		if (t0 || QF (t1))
		{
			// if (random() < 0.5) self.aflag = 1;
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				self.set (&qfields::aflag, 1.0f);
				// else self.aflag = 2;
			}
			else
			{
				self.set (&qfields::aflag, 2.0f);
				// if (self.aflag == 1) {
			}
		}
		if (self->aflag == 1.0f)
		{
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPB;
			self.set (&qfields::ad_zombieflr, G->VR_ATT_DAGGER_);
			// self.frame = $painb9;
			self.set (&qfields::frame, 111.0f);
			// else {
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPE;
		}
		else
		{
			self.set (&qfields::ad_zombieflr, G->FL_CLIENT_);
			// self.frame = $paine12;
			self.set (&qfields::frame, 173.0f);
			// if (self.angles_y < 1) self.angles_y = rint(random()*359);
		}
		if (self->angles.y < 1.0f)
		{
			F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
			QSETF (self, fld::angles_y, 549702, F (OFS_RETURN));
		}
		// self.use = self.ad_th_wakeup;
		self.set (&qfields::use, self->ad_th_wakeup);
		// self.fixangle = ad_TRUE;
		self.set (&qfields::fixangle, G->TRUE_);
		// self.aflag = 0;
		self.set (&qfields::aflag, 0.0f);
		// };
		return;
	}
	// self.ad_zombieflr = ad_frameno; // Wakeup pose for later
	self.set (&qfields::ad_zombieflr, ad_frameno);
	// self.nextthink = self.nextthink + ad_MONAI_ZOMBGRDTIMER;
	self.set (&qfields::nextthink, self->nextthink + G->VR_ATT_DAGGER_);
	// self.think = self.ad_th_wakeup;
	self.set (&qfields::think, self->ad_th_wakeup);
	// };
}

// ad/ad_mon_zombie.qc:523
void ad_zombie_sound (Ent self, float ad_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_sound);
	float t0, t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOIDLE && ad_type < 3) return;
	t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t1 = ad_type < 3.0f;
	if (t0 && t1)
	{
		return;
	}
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (ad_type == 1) {
	if (ad_type == 1.0f)
	{
		// if (self.lip < 0.1)
		if (!(self->lip < 0.100000001f))
		{
			return;
		}
		// sound (self, ad_CHAN_VOICE, "zombie/idle_w2.wav", 1, ad_ATTN_STATIC);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_idle_w2_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// else if (ad_type == 2 && self.ad_idletimer < time) {
	t0 = ad_type == 2.0f;
	if (QI (t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random () * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_idletimer, t0);
		// if (self.lip < 0.2)
		if (!(self->lip < 0.200000003f))
		{
			return;
		}
		// sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 3 && self.ad_idletimer < time) {
	t0 = ad_type == 3.0f;
	if (QI (t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random () * 2.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_idletimer, t0);
		// if (self.lip < 0.2) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (self->lip < 0.200000003f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (self.lip > 0.8) sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
		if (!(self->lip > 0.800000012f))
		{
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 4) {
	if (ad_type == 4.0f)
	{
		// if (self.lip < 0.25) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.25f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			return;
		}
		if (!(self->lip < 0.5f))
		{
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_type == 5) {
	if (ad_type == 5.0f)
	{
		// sound (self, ad_CHAN_BODY, "zombie/z_fall.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_type == 6) {
	if (ad_type == 6.0f)
	{
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (self->lip < 0.5f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
			// else sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
			return;
		}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_type == 7) {
	if (ad_type == 7.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "zombie/z_shot1.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::zombie_z_shot1_wav, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_zombie.qc:562
void ad_zombie_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_die);
	// self.health = self.ad_gibhealth; // Force gib
	game::self ().set (&qfields::health, E (G->self)->ad_gibhealth);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// };
}

// ad/ad_mon_zombie.qc:569
static void ad_zombie_cruc2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_cruc2 = [$cruc_2,ad_zombie_cruc3] {self.nextthink = time + 0.1 + random()*0.1;};
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:570
static void ad_zombie_cruc3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_cruc3 = [$cruc_3,ad_zombie_cruc4] {self.nextthink = time + 0.1 + random()*0.1;};
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:571
static void ad_zombie_cruc4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_cruc4 = [$cruc_4,ad_zombie_cruc5] {self.nextthink = time + 0.1 + random()*0.1;};
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:572
static void ad_zombie_cruc5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_cruc5 = [$cruc_5,ad_zombie_cruc6] {self.nextthink = time + 0.1 + random()*0.1;};
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:573
static void ad_zombie_cruc6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_zombie_cruc6 = [$cruc_6,ad_zombie_cruc1] {self.nextthink = time + 0.1 + random()*0.1;};
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// ad/ad_mon_zombie.qc:577
void ad_zombie_cruc_pain (Ent self, Ent, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc_pain);
	float t0;
	// self.health = self.max_health;    // reset health
	self.set (&qfields::health, self->max_health);
	// if (self.ad_pain_finished < time) ad_zombie_sound(4);
	if (self->ad_pain_finished < G->time)
	{
		qc::ad_zombie_sound (self, 4.0f);
	}
	// self.ad_pain_finished = time + 1 + random();
	t0 = G->time + 1.0f;
	t0 = t0 + qbi::random ();
	self.set (&qfields::ad_pain_finished, t0);
	// };
}

// ad/ad_mon_zombie.qc:586
void ad_zombie_cruc_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc_spawn);
	// self.use = ad_SUB_Null;    // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.solid = ad_SOLID_BBOX;   // Interact with objects
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_FLY;  // Cannot be movetype_none
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// setmodel(self, self.mdl);   // Nail to cross
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// self.ad_randomskin = 4;
	self.set (&qfields::ad_randomskin, 4.0f);
	// if (self.ad_exactskin > 0) self.skin = rint(self.ad_exactskin);
	if (self->ad_exactskin > 0.0f)
	{
		self.set (&qfields::skin, qbi::rint (self->ad_exactskin));
		// else self.skin = rint(random()*(self.ad_randomskin-1));
	}
	else
	{
		F (OFS_RETURN) = qbi::random ();
		F (OFS_RETURN) = qbi::rint (F (OFS_RETURN) * (self->ad_randomskin + -1.0f));
		self.set (&qfields::skin, F (OFS_RETURN));
		// if (self.skin < 0) self.skin = 0; // Double check no negatives
	}
	if (self->skin < 0.0f)
	{
		self.set (&qfields::skin, 0.0f);
	}
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.velocity = '0 0 0';   // Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;   // used to stop death re-triggering
	self.set (&qfields::deadflag, 0.0f);
	// self.view_ofs = '0 0 -24';   // Standard setup
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, -24.0f));
	// self.ad_pain_timeout = 1;    // Default
	self.set (&qfields::ad_pain_timeout, 1.0f);
	// ad_zombie_cruc1 ();     // Time to do some moaning
	game::playFrame (G->ad_zombie_cruc1, self);
	// };
}

// ad/ad_mon_zombie.qc:610
void ad_zombie_cruc_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zombie_cruc_setup);
	int t0, t1;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_zombie_cruc1;
	self.set (&qfields::ad_th_run, G->ad_zombie_cruc1);
	self.set (&qfields::ad_th_walk, G->ad_zombie_cruc1);
	self.set (&qfields::ad_th_stand, G->ad_zombie_cruc1);
	// self.ad_th_pain = ad_zombie_cruc_pain; self.ad_th_die = ad_zombie_die;
	self.set (&qfields::ad_th_pain, G->ad_zombie_cruc_pain);
	self.set (&qfields::ad_th_die, G->ad_zombie_die);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.health = self.max_health = 60; // Save for later
	self.set (&qfields::max_health, 60.0f);
	self.set (&qfields::health, 60.0f);
	// self.ad_gibhealth = 0 - self.health; // Work out damage trigger
	self.set (&qfields::ad_gibhealth, 0.0f - self->health);
	// self.ad_pain_flinch = 10;    // Always in pain
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_nomonstercount = ad_TRUE;   // Don't include in initial total
	self.set (&qfields::ad_nomonstercount, G->TRUE_);
	// if (self.angles_y < 0) self.angles_y = 0;
	if (self->angles.y < 0.0f)
	{
		QSETF (self, fld::angles_y, 549997, 0.0f);
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (self->angles.y > 360.0f)
	{
		QSETF (self, fld::angles_y, 550002, 360.0f);
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_ONFLOOR);
	t0 = QI (self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	self.set (&qfields::spawnflags, QF (t0));
	// self.flags = ad_FL_MONSTER;   // Always reset this flag
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.effects = 0;     // Always reset
	self.set (&qfields::effects, 0.0f);
	// self.oldorigin = self.origin;  // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.ad_bbmins = '-8 -8 -24';   // Narrow pole
	self.set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, -24.0f));
	// self.ad_bbmaxs = '8 8 32';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 32.0f));
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// setmodel(self, ad_string_null);
		bi::setmodel (self, G->ad_string_null);
		// self.solid = ad_SOLID_NOT;    // No world interaction
		self.set (&qfields::solid, 0.0f);
		// self.use = ad_zombie_cruc_spawn;  // Wait for trigger
		self.set (&qfields::use, G->ad_zombie_cruc_spawn);
		// };
		return;
	}
	// self.nextthink = time + 0.1 + random()*0.4;
	t0 = QI (G->time + 0.100000001f);
	t1 = QI (qbi::random () * 0.400000006f);
	t0 = QI (QF (t0) + QF (t1));
	self.set (&qfields::nextthink, QF (t0));
	// self.think = ad_zombie_cruc_spawn;
	self.set (&qfields::think, G->ad_zombie_cruc_spawn);
	// };
}

// ad/ad_mon_zombie.qc:651
void ad_monster_zombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_zombie);
	float t0, t1;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.ad_classtype != ad_CT_MONMUMMY) {
	if (E (G->self)->ad_classtype != G->ad_CT_MONMUMMY)
	{
		// if (self.spawnflags & ad_MON_ZOMCRUCIFIED || self.spawnflags & ad_MON_ZOMBAMBUSH) {
		t0 = (float)((int)E (G->self)->spawnflags & (int)G->TRUE_);
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = (float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		}
		if (t0 || t1)
		{
			// self.health = 0;  // Temporarily use this variable
			game::self ().set (&qfields::health, 0.0f);
			// if (self.spawnflags & ad_MON_ZOMCRUCIFIED) self.health = self.health + ad_MON_CRUCIFIED;
			if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
			{
				game::self ().set (&qfields::health, E (G->self)->health + G->VR_ATT_DAGGER_);
			}
			// if (self.spawnflags & ad_MON_ZOMBAMBUSH) self.health = self.health + ad_MON_AMBUSH;
			if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				game::self ().set (&qfields::health, E (G->self)->health + G->TRUE_);
			}
			// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_ZOMIDHACK);
			t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			game::self ().set (&qfields::spawnflags, t0);
			// self.spawnflags = self.spawnflags + self.health;
			t0 = E (G->self)->spawnflags + E (G->self)->health;
			game::self ().set (&qfields::spawnflags, t0);
		}
		// self.mdl = "progs/mon_zombie.mdl";
	}
	game::self ().set (&qfields::mdl, qstr::progs_mon_zombie_mdl);
	// self.ad_headmdl = "progs/h_zombie.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_zombie_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_FLESH);  // Also in world.qc
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESH));
	// precache_sound ("zombie/z_idle.wav"); // Idle A
	bi::precache_sound (qstr::zombie_z_idle_wav);
	// precache_sound ("zombie/z_idle1.wav"); // Idle B
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	// precache_sound ("zombie/idle_w2.wav"); // Crucified
	bi::precache_sound (qstr::zombie_idle_w2_wav);
	// self.ad_pain_sound = "zombie/z_pain.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::zombie_z_pain_wav);
	// self.ad_pain_sound2 = "zombie/z_pain1.wav";
	game::self ().set (&qfields::ad_pain_sound2, qstr::zombie_z_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (E (G->self)->ad_pain_sound2);
	// precache_sound ("zombie/z_shot1.wav"); // Swipe sound
	bi::precache_sound (qstr::zombie_z_shot1_wav);
	// precache_sound ("zombie/z_fall.wav"); // Impact - floor
	bi::precache_sound (qstr::zombie_z_fall_wav);
	// precache_sound ("zombie/z_miss.wav"); // Impact - miss
	bi::precache_sound (qstr::zombie_z_miss_wav);
	// precache_sound ("zombie/z_hit.wav"); // Impact - hit
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// precache_sound ("zombie/z_gib.wav"); // Death sound
	bi::precache_sound (qstr::zombie_z_gib_wav);
	// self.ad_sight_sound = "zombie/z_idle.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::zombie_z_idle_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();    // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON;  // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_FLESHP); // Green flesh!?!
		bi::precache_model (Str (G->ad_MODEL_PROJ_FLESHP));
	}
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (!self.ad_classtype) self.ad_classtype = ad_CT_MONZOMBIE;
	if (!QI (E (G->self)->ad_classtype))
	{
		game::self ().set (&qfields::ad_classtype, G->ad_CT_MONZOMBIE);
	}
	// self.ad_classgroup = ad_CG_ZOMBIE;   // One big happy zombie family!
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_ZOMBIE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI (E (G->self)->ad_exactskin))
	{
		game::self ().set (&qfields::ad_randomskin, 4.0f);
	}
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ (E (G->self)->ad_deathstring, qstr::empty))
	{
		// self.ad_deathstring = " joins the Zombies\n";
		game::self ().set (&qfields::ad_deathstring, qstr::joins_the_zombies_nl);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MON_CRUCIFIED) ad_zombie_cruc_setup();
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_zombie_cruc_setup (game::self ());
		// };
		return;
	}
	// self.health = ad_HP_MONZOMBIE;    // Basic health (cannot override)
	game::self ().set (&qfields::health, G->VR_MELEE_TIPJUMP_);
	// self.ad_gibhealth = -60;     // Gib value, not used
	game::self ().set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;     // In one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = ad_MONAI_ZOMBIEHGH_DAM;
	game::self ().set (&qfields::ad_pain_flinch, G->SVC_FOUNDSECRET_);
	// self.ad_steptype = ad_FS_TYPESLOW;   // Small leg
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_altsteptype = ad_FS_TYPEDRAG;   // Clubfoot
	game::self ().set (&qfields::ad_altsteptype, G->VR_ATT_DAGGER_);
	// self.ad_pain_timeout = -5;     // Always go into pain (health reset)
	game::self ().set (&qfields::ad_pain_timeout, -5.0f);
	// if (!self.ad_movespeed) self.ad_movespeed = 1;// Adjustable speed via skill level
	if (!QI (E (G->self)->ad_movespeed))
	{
		game::self ().set (&qfields::ad_movespeed, 1.0f);
	}
	// self.ad_inpain = 0;      // Zombie starts with no pain lock
	game::self ().set (&qfields::ad_inpain, 0.0f);
	// self.count = 0;       // Reset get up timer
	game::self ().set (&qfields::count, 0.0f);
	// if (self.angles_y < 0) self.angles_y = rint(random()*359);
	if (E (G->self)->angles.y < 0.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
		QSETF (G->self, fld::angles_y, 550204, F (OFS_RETURN));
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (E (G->self)->angles.y > 360.0f)
	{
		QSETF (G->self, fld::angles_y, 550209, 360.0f);
	}
	// self.ad_th_stand = ad_zombie_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_zombie_stand1);
	// self.ad_th_walk = ad_zombie_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_zombie_walk1);
	// self.ad_th_run = ad_zombie_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_zombie_run1);
	// self.ad_th_pain = ad_zombie_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_zombie_pain);
	// self.ad_th_die = ad_zombie_die;
	game::self ().set (&qfields::ad_th_die, G->ad_zombie_die);
	// self.ad_th_missile = ad_zombie_missile;
	game::self ().set (&qfields::ad_th_missile, G->ad_zombie_missile);
	// self.ad_th_wakeup = ad_zombie_wakeup;   // Get off floor
	game::self ().set (&qfields::ad_th_wakeup, G->ad_zombie_wakeup);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_zombie.qc:752
void ad_monster_mummy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_mummy);
	int t0;
	// self.ad_classtype = ad_CT_MONMUMMY;   // Special poison zombie
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONMUMMY);
	// self.ad_exactskin = 6;      // Mouldly bandages
	game::self ().set (&qfields::ad_exactskin, 6.0f);
	// self.ad_no_liquiddmg = ad_TRUE;    // Immune to slime/lava
	game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.spawnflags  = self.spawnflags - (self.spawnflags & ad_MON_CRUCIFIED);
	t0 = QI (E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	game::self ().set (&qfields::spawnflags, QF (t0));
	// self.ad_deathstring = " was Mummified\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_mummified_nl);
	// ad_monster_zombie();
	qc::ad_monster_zombie ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_zombie[] = {
	// ad/ad_mon_zombie.qc:56
	{fnum::ad_zombie_stand1, 0, fnum::ad_zombie_stand2, ad_zombie_stand1_act}, // $stand1
	{fnum::ad_zombie_stand2, 1, fnum::ad_zombie_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_zombie_stand3, 2, fnum::ad_zombie_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_zombie_stand4, 3, fnum::ad_zombie_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_zombie_stand5, 4, fnum::ad_zombie_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_zombie_stand6, 5, fnum::ad_zombie_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_zombie_stand7, 6, fnum::ad_zombie_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_zombie_stand8, 7, fnum::ad_zombie_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_zombie_stand9, 8, fnum::ad_zombie_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_zombie_stand10, 9, fnum::ad_zombie_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_zombie_stand11, 10, fnum::ad_zombie_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_zombie_stand12, 11, fnum::ad_zombie_stand13, [] (Ent) { qc::ad_ai_stand (); }}, // $stand12
	{fnum::ad_zombie_stand13, 12, fnum::ad_zombie_stand14, [] (Ent) { qc::ad_ai_stand (); }}, // $stand13
	{fnum::ad_zombie_stand14, 13, fnum::ad_zombie_stand15, [] (Ent) { qc::ad_ai_stand (); }}, // $stand14
	{fnum::ad_zombie_stand15, 14, fnum::ad_zombie_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand15

	// ad/ad_mon_zombie.qc:75
	{fnum::ad_zombie_walk1, 15, fnum::ad_zombie_walk2, ad_zombie_walk1_act}, // $walk1
	{fnum::ad_zombie_walk2, 16, fnum::ad_zombie_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->TRUE_); qc::ad_ai_walk (2.0f); }}, // $walk2
	{fnum::ad_zombie_walk3, 17, fnum::ad_zombie_walk4, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk3
	{fnum::ad_zombie_walk4, 18, fnum::ad_zombie_walk5, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk4
	{fnum::ad_zombie_walk5, 19, fnum::ad_zombie_walk6, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk5
	{fnum::ad_zombie_walk6, 20, fnum::ad_zombie_walk7, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk6
	{fnum::ad_zombie_walk7, 21, fnum::ad_zombie_walk8, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk7
	{fnum::ad_zombie_walk8, 22, fnum::ad_zombie_walk9, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk8
	{fnum::ad_zombie_walk9, 23, fnum::ad_zombie_walk10, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk9
	{fnum::ad_zombie_walk10, 24, fnum::ad_zombie_walk11, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk10
	{fnum::ad_zombie_walk11, 25, fnum::ad_zombie_walk12, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk11
	{fnum::ad_zombie_walk12, 26, fnum::ad_zombie_walk13, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (2.0f); }}, // $walk12
	{fnum::ad_zombie_walk13, 27, fnum::ad_zombie_walk14, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk13
	{fnum::ad_zombie_walk14, 28, fnum::ad_zombie_walk15, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk14
	{fnum::ad_zombie_walk15, 29, fnum::ad_zombie_walk16, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk15
	{fnum::ad_zombie_walk16, 30, fnum::ad_zombie_walk17, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk16
	{fnum::ad_zombie_walk17, 31, fnum::ad_zombie_walk18, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk17
	{fnum::ad_zombie_walk18, 32, fnum::ad_zombie_walk19, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk18
	{fnum::ad_zombie_walk19, 33, fnum::ad_zombie_walk1, [] (Ent self) { qc::ad_zombie_sound (self, 2.0f); qc::ad_ai_walk (0.0f); }}, // $walk19

	// ad/ad_mon_zombie.qc:97
	{fnum::ad_zombie_run1, 34, fnum::ad_zombie_run2, ad_zombie_run1_act}, // $run1
	{fnum::ad_zombie_run2, 35, fnum::ad_zombie_run3, [] (Ent) { qc::ad_ai_run (1.0f); }}, // $run2
	{fnum::ad_zombie_run3, 36, fnum::ad_zombie_run4, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $run3
	{fnum::ad_zombie_run4, 37, fnum::ad_zombie_run5, [] (Ent) { qc::ad_ai_run (1.0f); }}, // $run4
	{fnum::ad_zombie_run5, 38, fnum::ad_zombie_run6, [] (Ent) { qc::ad_ai_run (2.0f); }}, // $run5
	{fnum::ad_zombie_run6, 39, fnum::ad_zombie_run7, [] (Ent) { qc::ad_ai_run (3.0f); }}, // $run6
	{fnum::ad_zombie_run7, 40, fnum::ad_zombie_run8, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $run7
	{fnum::ad_zombie_run8, 41, fnum::ad_zombie_run9, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $run8
	{fnum::ad_zombie_run9, 42, fnum::ad_zombie_run10, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (2.0f); }}, // $run9
	{fnum::ad_zombie_run10, 43, fnum::ad_zombie_run11, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $run10
	{fnum::ad_zombie_run11, 44, fnum::ad_zombie_run12, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $run11
	{fnum::ad_zombie_run12, 45, fnum::ad_zombie_run13, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $run12
	{fnum::ad_zombie_run13, 46, fnum::ad_zombie_run14, [] (Ent) { qc::ad_ai_run (2.0f); }}, // $run13
	{fnum::ad_zombie_run14, 47, fnum::ad_zombie_run15, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $run14
	{fnum::ad_zombie_run15, 48, fnum::ad_zombie_run16, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $run15
	{fnum::ad_zombie_run16, 49, fnum::ad_zombie_run17, [] (Ent) { qc::ad_ai_run (7.0f); }}, // $run16
	{fnum::ad_zombie_run17, 50, fnum::ad_zombie_run18, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (3.0f); }}, // $run17
	{fnum::ad_zombie_run18, 51, fnum::ad_zombie_run1, [] (Ent self) { qc::ad_zombie_sound (self, 3.0f); qc::ad_ai_run (8.0f); }}, // $run18

	// ad/ad_mon_zombie.qc:152
	{fnum::ad_zombie_atta1, 52, fnum::ad_zombie_atta2, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta1
	{fnum::ad_zombie_atta2, 53, fnum::ad_zombie_atta3, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta2
	{fnum::ad_zombie_atta3, 54, fnum::ad_zombie_atta4, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta3
	{fnum::ad_zombie_atta4, 55, fnum::ad_zombie_atta5, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta4
	{fnum::ad_zombie_atta5, 56, fnum::ad_zombie_atta6, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta5
	{fnum::ad_zombie_atta6, 57, fnum::ad_zombie_atta7, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta6
	{fnum::ad_zombie_atta7, 58, fnum::ad_zombie_atta8, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta7
	{fnum::ad_zombie_atta8, 59, fnum::ad_zombie_atta9, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta8
	{fnum::ad_zombie_atta9, 60, fnum::ad_zombie_atta10, [] (Ent self) { qc::ad_ai_face (self); }}, // $atta9
	{fnum::ad_zombie_atta10, 61, fnum::ad_zombie_atta11, ad_zombie_atta10_act}, // $atta10
	{fnum::ad_zombie_atta11, 62, fnum::ad_zombie_atta12, ad_zombie_atta11_act}, // $atta11
	{fnum::ad_zombie_atta12, 63, fnum::ad_zombie_atta13, ad_zombie_atta12_act}, // $atta12
	{fnum::ad_zombie_atta13, 64, fnum::ad_zombie_run1}, // $atta13

	// ad/ad_mon_zombie.qc:174
	{fnum::ad_zombie_attb1, 65, fnum::ad_zombie_attb2, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb1
	{fnum::ad_zombie_attb2, 66, fnum::ad_zombie_attb3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb2
	{fnum::ad_zombie_attb3, 67, fnum::ad_zombie_attb4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb3
	{fnum::ad_zombie_attb4, 68, fnum::ad_zombie_attb5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb4
	{fnum::ad_zombie_attb5, 69, fnum::ad_zombie_attb6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb5
	{fnum::ad_zombie_attb6, 70, fnum::ad_zombie_attb7, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb6
	{fnum::ad_zombie_attb7, 71, fnum::ad_zombie_attb8, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb7
	{fnum::ad_zombie_attb8, 72, fnum::ad_zombie_attb9, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb8
	{fnum::ad_zombie_attb9, 73, fnum::ad_zombie_attb10, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb9
	{fnum::ad_zombie_attb10, 74, fnum::ad_zombie_attb11, [] (Ent self) { qc::ad_ai_face (self); }}, // $attb10
	{fnum::ad_zombie_attb11, 75, fnum::ad_zombie_attb12, ad_zombie_attb11_act}, // $attb11
	{fnum::ad_zombie_attb12, 76, fnum::ad_zombie_attb13, ad_zombie_attb12_act}, // $attb12
	{fnum::ad_zombie_attb13, 77, fnum::ad_zombie_attb14, ad_zombie_attb13_act}, // $attb13
	{fnum::ad_zombie_attb14, 77, fnum::ad_zombie_run1}, // $attb13

	// ad/ad_mon_zombie.qc:195
	{fnum::ad_zombie_attc1, 79, fnum::ad_zombie_attc2, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc1
	{fnum::ad_zombie_attc2, 80, fnum::ad_zombie_attc3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc2
	{fnum::ad_zombie_attc3, 81, fnum::ad_zombie_attc4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc3
	{fnum::ad_zombie_attc4, 82, fnum::ad_zombie_attc5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc4
	{fnum::ad_zombie_attc5, 83, fnum::ad_zombie_attc6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc5
	{fnum::ad_zombie_attc6, 84, fnum::ad_zombie_attc7, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc6
	{fnum::ad_zombie_attc7, 85, fnum::ad_zombie_attc8, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc7
	{fnum::ad_zombie_attc8, 86, fnum::ad_zombie_attc9, [] (Ent self) { qc::ad_ai_face (self); }}, // $attc8
	{fnum::ad_zombie_attc9, 87, fnum::ad_zombie_attc10, ad_zombie_attc9_act}, // $attc9
	{fnum::ad_zombie_attc10, 88, fnum::ad_zombie_attc11, ad_zombie_attc10_act}, // $attc10
	{fnum::ad_zombie_attc11, 89, fnum::ad_zombie_attc12, ad_zombie_attc11_act}, // $attc11
	{fnum::ad_zombie_attc12, 90, fnum::ad_zombie_run1}, // $attc12

	// ad/ad_mon_zombie.qc:231
	{fnum::ad_zombie_paina1, 91, fnum::ad_zombie_paina2, [] (Ent self) { qc::ad_zombie_sound (self, 4.0f); }}, // $paina1
	{fnum::ad_zombie_paina2, 92, fnum::ad_zombie_paina3, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paina2
	{fnum::ad_zombie_paina3, 93, fnum::ad_zombie_paina4, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paina3
	{fnum::ad_zombie_paina4, 94, fnum::ad_zombie_paina5, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paina4
	{fnum::ad_zombie_paina5, 95, fnum::ad_zombie_paina6, [] (Ent self) { qc::ad_ai_pain (self, 3.0f); }}, // $paina5
	{fnum::ad_zombie_paina6, 96, fnum::ad_zombie_paina7, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paina6
	{fnum::ad_zombie_paina7, 97, fnum::ad_zombie_paina8}, // $paina7
	{fnum::ad_zombie_paina8, 98, fnum::ad_zombie_paina9}, // $paina8
	{fnum::ad_zombie_paina9, 99, fnum::ad_zombie_paina10}, // $paina9
	{fnum::ad_zombie_paina10, 100, fnum::ad_zombie_paina11}, // $paina10
	{fnum::ad_zombie_paina11, 101, fnum::ad_zombie_paina12}, // $paina11
	{fnum::ad_zombie_paina12, 102, fnum::ad_zombie_run1}, // $paina12

	// ad/ad_mon_zombie.qc:245
	{fnum::ad_zombie_painc1, 131, fnum::ad_zombie_painc2, [] (Ent self) { qc::ad_zombie_sound (self, 4.0f); }}, // $painc1
	{fnum::ad_zombie_painc2, 132, fnum::ad_zombie_painc3}, // $painc2
	{fnum::ad_zombie_painc3, 133, fnum::ad_zombie_painc4, [] (Ent self) { qc::ad_ai_pain (self, 3.0f); }}, // $painc3
	{fnum::ad_zombie_painc4, 134, fnum::ad_zombie_painc5, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $painc4
	{fnum::ad_zombie_painc5, 135, fnum::ad_zombie_painc6}, // $painc5
	{fnum::ad_zombie_painc6, 136, fnum::ad_zombie_painc7}, // $painc6
	{fnum::ad_zombie_painc7, 137, fnum::ad_zombie_painc8}, // $painc7
	{fnum::ad_zombie_painc8, 138, fnum::ad_zombie_painc9}, // $painc8
	{fnum::ad_zombie_painc9, 139, fnum::ad_zombie_painc10}, // $painc9
	{fnum::ad_zombie_painc10, 140, fnum::ad_zombie_painc11}, // $painc10
	{fnum::ad_zombie_painc11, 141, fnum::ad_zombie_painc12, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $painc11
	{fnum::ad_zombie_painc12, 142, fnum::ad_zombie_painc13, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $painc12
	{fnum::ad_zombie_painc13, 143, fnum::ad_zombie_painc14}, // $painc13
	{fnum::ad_zombie_painc14, 144, fnum::ad_zombie_painc15}, // $painc14
	{fnum::ad_zombie_painc15, 145, fnum::ad_zombie_painc16}, // $painc15
	{fnum::ad_zombie_painc16, 146, fnum::ad_zombie_painc17}, // $painc16
	{fnum::ad_zombie_painc17, 147, fnum::ad_zombie_painc18}, // $painc17
	{fnum::ad_zombie_painc18, 148, fnum::ad_zombie_run1}, // $painc18

	// ad/ad_mon_zombie.qc:265
	{fnum::ad_zombie_paind1, 149, fnum::ad_zombie_paind2, [] (Ent self) { qc::ad_zombie_sound (self, 4.0f); }}, // $paind1
	{fnum::ad_zombie_paind2, 150, fnum::ad_zombie_paind3}, // $paind2
	{fnum::ad_zombie_paind3, 151, fnum::ad_zombie_paind4}, // $paind3
	{fnum::ad_zombie_paind4, 152, fnum::ad_zombie_paind5}, // $paind4
	{fnum::ad_zombie_paind5, 153, fnum::ad_zombie_paind6}, // $paind5
	{fnum::ad_zombie_paind6, 154, fnum::ad_zombie_paind7}, // $paind6
	{fnum::ad_zombie_paind7, 155, fnum::ad_zombie_paind8}, // $paind7
	{fnum::ad_zombie_paind8, 156, fnum::ad_zombie_paind9}, // $paind8
	{fnum::ad_zombie_paind9, 157, fnum::ad_zombie_paind10, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind9
	{fnum::ad_zombie_paind10, 158, fnum::ad_zombie_paind11}, // $paind10
	{fnum::ad_zombie_paind11, 159, fnum::ad_zombie_paind12}, // $paind11
	{fnum::ad_zombie_paind12, 160, fnum::ad_zombie_paind13}, // $paind12
	{fnum::ad_zombie_paind13, 161, fnum::ad_zombie_run1}, // $paind13

	// ad/ad_mon_zombie.qc:282
	{fnum::ad_zombie_painb1, 103, fnum::ad_zombie_painb2, [] (Ent self) { self.set (&qfields::ad_inpain, 2.0f); }}, // $painb1
	{fnum::ad_zombie_painb2, 104, fnum::ad_zombie_painb3, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painb2
	{fnum::ad_zombie_painb3, 105, fnum::ad_zombie_painb4, [] (Ent self) { qc::ad_ai_pain (self, 8.0f); }}, // $painb3
	{fnum::ad_zombie_painb4, 106, fnum::ad_zombie_painb5, [] (Ent self) { qc::ad_ai_pain (self, 6.0f); }}, // $painb4
	{fnum::ad_zombie_painb5, 107, fnum::ad_zombie_painb6, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painb5
	{fnum::ad_zombie_painb6, 108, fnum::ad_zombie_painb7}, // $painb6
	{fnum::ad_zombie_painb7, 109, fnum::ad_zombie_painb8, [] (Ent self) { qc::ad_zombie_sound (self, 5.0f); }}, // $painb7
	{fnum::ad_zombie_painb8, 110, fnum::ad_zombie_painb9, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $painb8
	{fnum::ad_zombie_painb9, 111, fnum::ad_zombie_painb9, [] (Ent self) { QCPP_VM (); qc::ad_zombie_onground (self, G->VR_ATT_DAGGER_); }}, // $painb9
	{fnum::ad_zombie_painb10, 112, fnum::ad_zombie_painb11}, // $painb10
	{fnum::ad_zombie_painb11, 113, fnum::ad_zombie_painb12}, // $painb11
	{fnum::ad_zombie_painb12, 114, fnum::ad_zombie_painb13}, // $painb12
	{fnum::ad_zombie_painb13, 115, fnum::ad_zombie_painb14}, // $painb13
	{fnum::ad_zombie_painb14, 116, fnum::ad_zombie_painb15}, // $painb14
	{fnum::ad_zombie_painb15, 117, fnum::ad_zombie_painb16}, // $painb15
	{fnum::ad_zombie_painb16, 118, fnum::ad_zombie_painb17}, // $painb16
	{fnum::ad_zombie_painb17, 119, fnum::ad_zombie_painb18}, // $painb17
	{fnum::ad_zombie_painb18, 120, fnum::ad_zombie_painb19}, // $painb18
	{fnum::ad_zombie_painb19, 121, fnum::ad_zombie_painb20}, // $painb19
	{fnum::ad_zombie_painb20, 122, fnum::ad_zombie_painb21}, // $painb20
	{fnum::ad_zombie_painb21, 123, fnum::ad_zombie_painb22}, // $painb21
	{fnum::ad_zombie_painb22, 124, fnum::ad_zombie_painb23}, // $painb22
	{fnum::ad_zombie_painb23, 125, fnum::ad_zombie_painb24}, // $painb23
	{fnum::ad_zombie_painb24, 126, fnum::ad_zombie_painb25}, // $painb24
	{fnum::ad_zombie_painb25, 127, fnum::ad_zombie_painb26, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_painforward (self, 1.0f); }}, // $painb25
	{fnum::ad_zombie_painb26, 128, fnum::ad_zombie_painb27}, // $painb26
	{fnum::ad_zombie_painb27, 129, fnum::ad_zombie_painb28}, // $painb27
	{fnum::ad_zombie_painb28, 130, fnum::ad_zombie_run1, ad_zombie_painb28_act}, // $painb28

	// ad/ad_mon_zombie.qc:321
	{fnum::ad_zombie_paine1, 162, fnum::ad_zombie_paine2, [] (Ent self) { self.set (&qfields::ad_inpain, 2.0f); }}, // $paine1
	{fnum::ad_zombie_paine2, 163, fnum::ad_zombie_paine3, [] (Ent self) { qc::ad_ai_pain (self, 8.0f); }}, // $paine2
	{fnum::ad_zombie_paine3, 164, fnum::ad_zombie_paine4, [] (Ent self) { qc::ad_ai_pain (self, 5.0f); }}, // $paine3
	{fnum::ad_zombie_paine4, 165, fnum::ad_zombie_paine5, [] (Ent self) { qc::ad_ai_pain (self, 3.0f); }}, // $paine4
	{fnum::ad_zombie_paine5, 166, fnum::ad_zombie_paine6, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paine5
	{fnum::ad_zombie_paine6, 167, fnum::ad_zombie_paine7, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $paine6
	{fnum::ad_zombie_paine7, 168, fnum::ad_zombie_paine8, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paine7
	{fnum::ad_zombie_paine8, 169, fnum::ad_zombie_paine9, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paine8
	{fnum::ad_zombie_paine9, 170, fnum::ad_zombie_paine10, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $paine9
	{fnum::ad_zombie_paine10, 171, fnum::ad_zombie_paine11, [] (Ent self) { qc::ad_zombie_sound (self, 5.0f); }}, // $paine10
	{fnum::ad_zombie_paine11, 172, fnum::ad_zombie_paine12, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $paine11
	{fnum::ad_zombie_paine12, 173, fnum::ad_zombie_paine12, [] (Ent self) { QCPP_VM (); qc::ad_zombie_onground (self, G->FL_CLIENT_); }}, // $paine12
	{fnum::ad_zombie_paine13, 174, fnum::ad_zombie_paine14}, // $paine13
	{fnum::ad_zombie_paine14, 175, fnum::ad_zombie_paine15}, // $paine14
	{fnum::ad_zombie_paine15, 176, fnum::ad_zombie_paine16}, // $paine15
	{fnum::ad_zombie_paine16, 177, fnum::ad_zombie_paine17}, // $paine16
	{fnum::ad_zombie_paine17, 178, fnum::ad_zombie_paine18}, // $paine17
	{fnum::ad_zombie_paine18, 179, fnum::ad_zombie_paine19}, // $paine18
	{fnum::ad_zombie_paine19, 180, fnum::ad_zombie_paine20}, // $paine19
	{fnum::ad_zombie_paine20, 181, fnum::ad_zombie_paine21}, // $paine20
	{fnum::ad_zombie_paine21, 182, fnum::ad_zombie_paine22}, // $paine21
	{fnum::ad_zombie_paine22, 183, fnum::ad_zombie_paine23}, // $paine22
	{fnum::ad_zombie_paine23, 184, fnum::ad_zombie_paine24}, // $paine23
	{fnum::ad_zombie_paine24, 185, fnum::ad_zombie_paine25, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $paine24
	{fnum::ad_zombie_paine25, 186, fnum::ad_zombie_paine26, [] (Ent self) { qc::ad_ai_painforward (self, 5.0f); }}, // $paine25
	{fnum::ad_zombie_paine26, 187, fnum::ad_zombie_paine27, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $paine26
	{fnum::ad_zombie_paine27, 188, fnum::ad_zombie_paine28, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paine27
	{fnum::ad_zombie_paine28, 189, fnum::ad_zombie_paine29, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paine28
	{fnum::ad_zombie_paine29, 190, fnum::ad_zombie_paine30}, // $paine29
	{fnum::ad_zombie_paine30, 191, fnum::ad_zombie_run1, ad_zombie_paine30_act}, // $paine30

	// ad/ad_mon_zombie.qc:568
	{fnum::ad_zombie_cruc1, 192, fnum::ad_zombie_cruc2, [] (Ent self) { qc::ad_zombie_sound (self, 1.0f); }}, // $cruc_1
	{fnum::ad_zombie_cruc2, 193, fnum::ad_zombie_cruc3, ad_zombie_cruc2_act}, // $cruc_2
	{fnum::ad_zombie_cruc3, 194, fnum::ad_zombie_cruc4, ad_zombie_cruc3_act}, // $cruc_3
	{fnum::ad_zombie_cruc4, 195, fnum::ad_zombie_cruc5, ad_zombie_cruc4_act}, // $cruc_4
	{fnum::ad_zombie_cruc5, 196, fnum::ad_zombie_cruc6, ad_zombie_cruc5_act}, // $cruc_5
	{fnum::ad_zombie_cruc6, 197, fnum::ad_zombie_cruc1, ad_zombie_cruc6_act}, // $cruc_6
};
// clang-format on
extern const game::FrameTable ad_mon_zombie_frames {frames_ad_mon_zombie, (int)Q_COUNTOF (frames_ad_mon_zombie)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ZombieThrowFlesh ()
{
	float* const qg = qcvm->globals;
	qc::ad_ZombieThrowFlesh (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_zombie_missile ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_missile (game::self ());
	QCPP_DONEG ();
}
void ad_zombie_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_zombie_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_wakeup ();
	QCPP_DONEG ();
}
void ad_zombie_onground ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_onground (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_zombie_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_zombie_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_die ();
	QCPP_DONEG ();
}
void ad_zombie_cruc_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_cruc_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_zombie_cruc_spawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_cruc_spawn (game::self ());
	QCPP_DONEG ();
}
void ad_zombie_cruc_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_zombie_cruc_setup (game::self ());
	QCPP_DONEG ();
}
void ad_monster_zombie ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_zombie ();
	QCPP_DONEG ();
}
void ad_monster_mummy ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_mummy ();
	QCPP_DONEG ();
}
} // namespace qct
