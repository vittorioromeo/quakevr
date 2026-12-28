// cu_m_zombie.cpp -- the game code of QuakeC's copper/cu_m_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_zombie.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_m_zombie.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_zombie_stand1 = 23529;
constexpr int cu_zombie_stand2 = 23530;
constexpr int cu_zombie_stand3 = 23531;
constexpr int cu_zombie_stand4 = 23532;
constexpr int cu_zombie_stand5 = 23533;
constexpr int cu_zombie_stand6 = 23534;
constexpr int cu_zombie_stand7 = 23535;
constexpr int cu_zombie_stand8 = 23536;
constexpr int cu_zombie_stand9 = 23537;
constexpr int cu_zombie_stand10 = 23538;
constexpr int cu_zombie_stand11 = 23539;
constexpr int cu_zombie_stand12 = 23540;
constexpr int cu_zombie_stand13 = 23541;
constexpr int cu_zombie_stand14 = 23542;
constexpr int cu_zombie_stand15 = 23543;
constexpr int cu_zombie_cruc1 = 23544;
constexpr int cu_zombie_cruc2 = 23545;
constexpr int cu_zombie_cruc3 = 23546;
constexpr int cu_zombie_cruc4 = 23547;
constexpr int cu_zombie_cruc5 = 23548;
constexpr int cu_zombie_cruc6 = 23549;
constexpr int cu_zombie_walk1 = 23550;
constexpr int cu_zombie_walk2 = 23551;
constexpr int cu_zombie_walk3 = 23552;
constexpr int cu_zombie_walk4 = 23553;
constexpr int cu_zombie_walk5 = 23554;
constexpr int cu_zombie_walk6 = 23555;
constexpr int cu_zombie_walk7 = 23556;
constexpr int cu_zombie_walk8 = 23557;
constexpr int cu_zombie_walk9 = 23558;
constexpr int cu_zombie_walk10 = 23559;
constexpr int cu_zombie_walk11 = 23560;
constexpr int cu_zombie_walk12 = 23561;
constexpr int cu_zombie_walk13 = 23562;
constexpr int cu_zombie_walk14 = 23563;
constexpr int cu_zombie_walk15 = 23564;
constexpr int cu_zombie_walk16 = 23565;
constexpr int cu_zombie_walk17 = 23566;
constexpr int cu_zombie_walk18 = 23567;
constexpr int cu_zombie_walk19 = 23568;
constexpr int cu_zombie_run1 = 23569;
constexpr int cu_zombie_run2 = 23570;
constexpr int cu_zombie_run3 = 23571;
constexpr int cu_zombie_run4 = 23572;
constexpr int cu_zombie_run5 = 23573;
constexpr int cu_zombie_run6 = 23574;
constexpr int cu_zombie_run7 = 23575;
constexpr int cu_zombie_run8 = 23576;
constexpr int cu_zombie_run9 = 23577;
constexpr int cu_zombie_run10 = 23578;
constexpr int cu_zombie_run11 = 23579;
constexpr int cu_zombie_run12 = 23580;
constexpr int cu_zombie_run13 = 23581;
constexpr int cu_zombie_run14 = 23582;
constexpr int cu_zombie_run15 = 23583;
constexpr int cu_zombie_run16 = 23584;
constexpr int cu_zombie_run17 = 23585;
constexpr int cu_zombie_run18 = 23586;
constexpr int cu_ZombieGrenadeTouch = 23587;
constexpr int cu_ZombieFireGrenade = 23588;
constexpr int cu_zombie_atta1 = 23589;
constexpr int cu_zombie_atta2 = 23590;
constexpr int cu_zombie_atta3 = 23591;
constexpr int cu_zombie_atta4 = 23592;
constexpr int cu_zombie_atta5 = 23593;
constexpr int cu_zombie_atta6 = 23594;
constexpr int cu_zombie_atta7 = 23595;
constexpr int cu_zombie_atta8 = 23596;
constexpr int cu_zombie_atta9 = 23597;
constexpr int cu_zombie_atta10 = 23598;
constexpr int cu_zombie_atta11 = 23599;
constexpr int cu_zombie_atta12 = 23600;
constexpr int cu_zombie_atta13 = 23601;
constexpr int cu_zombie_attb1 = 23602;
constexpr int cu_zombie_attb2 = 23603;
constexpr int cu_zombie_attb3 = 23604;
constexpr int cu_zombie_attb4 = 23605;
constexpr int cu_zombie_attb5 = 23606;
constexpr int cu_zombie_attb6 = 23607;
constexpr int cu_zombie_attb7 = 23608;
constexpr int cu_zombie_attb8 = 23609;
constexpr int cu_zombie_attb9 = 23610;
constexpr int cu_zombie_attb10 = 23611;
constexpr int cu_zombie_attb11 = 23612;
constexpr int cu_zombie_attb12 = 23613;
constexpr int cu_zombie_attb13 = 23614;
constexpr int cu_zombie_attb14 = 23615;
constexpr int cu_zombie_attc1 = 23616;
constexpr int cu_zombie_attc2 = 23617;
constexpr int cu_zombie_attc3 = 23618;
constexpr int cu_zombie_attc4 = 23619;
constexpr int cu_zombie_attc5 = 23620;
constexpr int cu_zombie_attc6 = 23621;
constexpr int cu_zombie_attc7 = 23622;
constexpr int cu_zombie_attc8 = 23623;
constexpr int cu_zombie_attc9 = 23624;
constexpr int cu_zombie_attc10 = 23625;
constexpr int cu_zombie_attc11 = 23626;
constexpr int cu_zombie_attc12 = 23627;
constexpr int cu_zombie_missile = 23628;
constexpr int cu_zombie_paina1 = 23629;
constexpr int cu_zombie_paina2 = 23630;
constexpr int cu_zombie_paina3 = 23631;
constexpr int cu_zombie_paina4 = 23632;
constexpr int cu_zombie_paina5 = 23633;
constexpr int cu_zombie_paina6 = 23634;
constexpr int cu_zombie_paina7 = 23635;
constexpr int cu_zombie_paina8 = 23636;
constexpr int cu_zombie_paina9 = 23637;
constexpr int cu_zombie_paina10 = 23638;
constexpr int cu_zombie_paina11 = 23639;
constexpr int cu_zombie_paina12 = 23640;
constexpr int cu_zombie_painb1 = 23641;
constexpr int cu_zombie_painb2 = 23642;
constexpr int cu_zombie_painb3 = 23643;
constexpr int cu_zombie_painb4 = 23644;
constexpr int cu_zombie_painb5 = 23645;
constexpr int cu_zombie_painb6 = 23646;
constexpr int cu_zombie_painb7 = 23647;
constexpr int cu_zombie_painb8 = 23648;
constexpr int cu_zombie_painb9 = 23649;
constexpr int cu_zombie_painb10 = 23650;
constexpr int cu_zombie_painb11 = 23651;
constexpr int cu_zombie_painb12 = 23652;
constexpr int cu_zombie_painb13 = 23653;
constexpr int cu_zombie_painb14 = 23654;
constexpr int cu_zombie_painb15 = 23655;
constexpr int cu_zombie_painb16 = 23656;
constexpr int cu_zombie_painb17 = 23657;
constexpr int cu_zombie_painb18 = 23658;
constexpr int cu_zombie_painb19 = 23659;
constexpr int cu_zombie_painb20 = 23660;
constexpr int cu_zombie_painb21 = 23661;
constexpr int cu_zombie_painb22 = 23662;
constexpr int cu_zombie_painb23 = 23663;
constexpr int cu_zombie_painb24 = 23664;
constexpr int cu_zombie_painb25 = 23665;
constexpr int cu_zombie_painb26 = 23666;
constexpr int cu_zombie_painb27 = 23667;
constexpr int cu_zombie_painb28 = 23668;
constexpr int cu_zombie_painc1 = 23669;
constexpr int cu_zombie_painc2 = 23670;
constexpr int cu_zombie_painc3 = 23671;
constexpr int cu_zombie_painc4 = 23672;
constexpr int cu_zombie_painc5 = 23673;
constexpr int cu_zombie_painc6 = 23674;
constexpr int cu_zombie_painc7 = 23675;
constexpr int cu_zombie_painc8 = 23676;
constexpr int cu_zombie_painc9 = 23677;
constexpr int cu_zombie_painc10 = 23678;
constexpr int cu_zombie_painc11 = 23679;
constexpr int cu_zombie_painc12 = 23680;
constexpr int cu_zombie_painc13 = 23681;
constexpr int cu_zombie_painc14 = 23682;
constexpr int cu_zombie_painc15 = 23683;
constexpr int cu_zombie_painc16 = 23684;
constexpr int cu_zombie_painc17 = 23685;
constexpr int cu_zombie_painc18 = 23686;
constexpr int cu_zombie_paind1 = 23687;
constexpr int cu_zombie_paind2 = 23688;
constexpr int cu_zombie_paind3 = 23689;
constexpr int cu_zombie_paind4 = 23690;
constexpr int cu_zombie_paind5 = 23691;
constexpr int cu_zombie_paind6 = 23692;
constexpr int cu_zombie_paind7 = 23693;
constexpr int cu_zombie_paind8 = 23694;
constexpr int cu_zombie_paind9 = 23695;
constexpr int cu_zombie_paind10 = 23696;
constexpr int cu_zombie_paind11 = 23697;
constexpr int cu_zombie_paind12 = 23698;
constexpr int cu_zombie_paind13 = 23699;
constexpr int cu_zombie_forget = 23700;
constexpr int cu_zombie_paine1 = 23701;
constexpr int cu_zombie_paine2 = 23702;
constexpr int cu_zombie_paine3 = 23703;
constexpr int cu_zombie_paine4 = 23704;
constexpr int cu_zombie_paine5 = 23705;
constexpr int cu_zombie_paine6 = 23706;
constexpr int cu_zombie_paine7 = 23707;
constexpr int cu_zombie_paine8 = 23708;
constexpr int cu_zombie_paine9 = 23709;
constexpr int cu_zombie_paine10 = 23710;
constexpr int cu_zombie_paine11 = 23711;
constexpr int cu_zombie_paine12 = 23712;
constexpr int cu_zombie_paine13 = 23713;
constexpr int cu_zombie_paine14 = 23714;
constexpr int cu_zombie_paine15 = 23715;
constexpr int cu_zombie_paine16 = 23716;
constexpr int cu_zombie_paine17 = 23717;
constexpr int cu_zombie_paine18 = 23718;
constexpr int cu_zombie_paine19 = 23719;
constexpr int cu_zombie_paine20 = 23720;
constexpr int cu_zombie_paine21 = 23721;
constexpr int cu_zombie_paine22 = 23722;
constexpr int cu_zombie_paine23 = 23723;
constexpr int cu_zombie_paine24 = 23724;
constexpr int cu_zombie_paine25 = 23725;
constexpr int cu_zombie_paine26 = 23726;
constexpr int cu_zombie_paine27 = 23727;
constexpr int cu_zombie_paine28 = 23728;
constexpr int cu_zombie_paine29 = 23729;
constexpr int cu_zombie_paine30 = 23730;
constexpr int cu_zombie_try_stand = 23731;
constexpr int cu_zombie_layidle = 23732;
constexpr int cu_zombie_getup = 23733;
constexpr int cu_zombie_getupw = 23734;
constexpr int cu_zombie_knockdown = 23735;
constexpr int cu_zombie_pain = 23736;
constexpr int cu_zombie_die = 23737;
constexpr int cu_zombie_return = 23738;
constexpr int cu_zombie_crucifix = 23739;
constexpr int cu_monster_zombie_spawn = 23740;
constexpr int cu_monster_zombie_spawner = 23741;
constexpr int cu_monster_zombie = 23742;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm joins_the_zombies {76074}; // "joins the Zombies"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_h_zombnm_mdl {76070}; // "progs/h_zombnm.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm progs_zombienm_mdl {76072}; // "progs/zombienm.mdl"
constexpr game::StrImm zgrenade {62060}; // "zgrenade"
constexpr game::StrImm zombie {55627}; // "zombie"
constexpr game::StrImm zombie_idle_w2_wav {55624}; // "zombie/idle_w2.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_z_res_wav {76071}; // "zombie/z_res.wav"
constexpr game::StrImm zombie_z_shot1_wav {55618}; // "zombie/z_shot1.wav"
constexpr game::StrImm zreturn_in_wall_at {76073}; // "zreturn in wall at: "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_m_zombie.qc:76
static void cu_zombie_cruc1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_cruc1 = [ $cruc_1, cu_zombie_cruc2 ] {
	// if (random() < 0.1 && !(self.cu_customflags & cu_CFL_RETURNED))
	if (qbi::random () < 0.100000001f && !(float)((int)self->cu_customflags & (int)G->TRUE_))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/idle_w2.wav", 1, cu_ATTN_STATIC);}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_idle_w2_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
}

// copper/cu_m_zombie.qc:79
static void cu_zombie_cruc2_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_cruc2 = [ $cruc_2, cu_zombie_cruc3 ] {self.nextthink = time + 0.1 + random()*0.1;}
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:80
static void cu_zombie_cruc3_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_cruc3 = [ $cruc_3, cu_zombie_cruc4 ] {self.nextthink = time + 0.1 + random()*0.1;}
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:81
static void cu_zombie_cruc4_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_cruc4 = [ $cruc_4, cu_zombie_cruc5 ] {self.nextthink = time + 0.1 + random()*0.1;}
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:82
static void cu_zombie_cruc5_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_cruc5 = [ $cruc_5, cu_zombie_cruc6 ] {self.nextthink = time + 0.1 + random()*0.1;}
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:83
static void cu_zombie_cruc6_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_cruc6 = [ $cruc_6, cu_zombie_cruc1 ] {self.nextthink = time + 0.1 + random()*0.1;}
	float t0, t1;
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
}

// copper/cu_m_zombie.qc:85
static void cu_zombie_walk1_act (Ent)
{
	QCPP_VM ();
	// void() cu_zombie_walk1  =[ $walk1,  cu_zombie_walk2 ] {cu_ai_walk(0);
	qc::cu_ai_walk (0.0f);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN); // defensive hack
	F (OFS_RETURN) = qc::cu_not (E (G->self)->cu_customflags, 48.0f);
	game::self ().set (&qfields::cu_customflags, F (OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:105
static void cu_zombie_walk19_act (Ent)
{
	QCPP_VM ();
	// void() cu_zombie_walk19 =[ $walk19, cu_zombie_walk1 ] {
	// cu_ai_walk(0);
	qc::cu_ai_walk (0.0f);
	// if (random() < 0.2 && !(self.cu_customflags & cu_CFL_RETURNED))
	if (qbi::random () < 0.200000003f && !(float)((int)E (G->self)->cu_customflags & (int)G->TRUE_))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_IDLE);}
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
}

// copper/cu_m_zombie.qc:110
static void cu_zombie_run1_act (Ent)
{
	QCPP_VM ();
	// void() cu_zombie_run1  =[ $run1, cu_zombie_run2 ] {
	// cu_ai_run(1);
	qc::cu_ai_run (1.0f);
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN); // defensive hack
	F (OFS_RETURN) = qc::cu_not (E (G->self)->cu_customflags, 48.0f);
	game::self ().set (&qfields::cu_customflags, F (OFS_RETURN));
	// }
}

// copper/cu_m_zombie.qc:130
static void cu_zombie_run18_act (Ent)
{
	QCPP_VM ();
	// void() cu_zombie_run18  =[ $run18, cu_zombie_run1 ] {
	float t0;
	// cu_ai_run(8);
	qc::cu_ai_run (8.0f);
	// if  (self.cu_customflags & cu_CFL_RETURNED) return;
	if ((float)((int)E (G->self)->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		return;
	}
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (QI (t0))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// if (random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (QI (t0))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle1.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_zombie.qc:148
void cu_ZombieGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ZombieGrenadeTouch);
	float t0;
	// if (cu_CheckProjectilePassthru()) return;
	t0 = qc::cu_CheckProjectilePassthru (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// cu_T_Damage (other, self, self.cu_trueowner, 10 );
		qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), 10.0f, 0.0f);
		// sound (self, cu_CHAN_WEAPON, "zombie/z_hit.wav", 1, cu_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::zombie_z_hit_wav, 1.0f, G->TRUE_);
		// remove (self);
		bi::remove (G->self);
		// return;
		return;
	}
	// sound (self, cu_CHAN_WEAPON, "zombie/z_miss.wav", 1, cu_ATTN_NORM); // bounce sound
	qc::sound (G->self, G->TRUE_, qstr::zombie_z_miss_wav, 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = cu_SUB_Remove;
	game::self ().set (&qfields::touch, G->cu_SUB_Remove);
	// }
}

// copper/cu_m_zombie.qc:170
void cu_ZombieFireGrenade (Ent self, glm::vec3 cu_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ZombieFireGrenade);
	float cu_dist;
	int cu_missile;
	glm::vec3 cu_org, cu_badvel, cu_goodvel, v0;
	// sound (self, cu_CHAN_WEAPON, "zombie/z_shot1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::zombie_z_shot1_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// cu_org = self.origin + cu_st_x * v_forward + cu_st_y * v_right + cu_st_z * v_up;
	v0 = self->origin + (cu_st.x * G->v_forward);
	v0 = v0 + (cu_st.y * G->v_right);
	cu_org = v0 + (cu_st.z * G->v_up);
	// cu_dist = vlen(cu_enemy_vispos() - cu_org);
	cu_dist = qbi::vlen (qc::cu_enemy_vispos (self) - cu_org);
	// cu_goodvel = normalize(cu_enemy_vispos() - cu_org);
	cu_goodvel = qbi::normalize (qc::cu_enemy_vispos (self) - cu_org);
	// cu_badvel = cu_vec_scale(cu_goodvel, '1 1 0') * 600;
	cu_badvel = qc::cu_vec_scale (cu_goodvel, glm::vec3 (1.0f, 1.0f, 0.0f)) * 600.0f;
	// cu_badvel_z = 200;
	cu_badvel.z = 200.0f;
	// cu_goodvel = cu_vec_scale(cu_goodvel, '1 1 1.1') * 750;
	cu_goodvel = qc::cu_vec_scale (cu_goodvel, glm::vec3 (1.0f, 1.0f, 1.10000002f)) * 750.0f;
	// cu_missile = cu_toss_projectile(cu_org, cu_lerpVector(cu_goodvel, cu_badvel, cu_saturate(0.2 + cu_dist/400)),"zgrenade");
	F (OFS_RETURN) = qc::cu_saturate (0.200000003f + (cu_dist / 400.0f));
	QSETV (OFS_RETURN, qc::cu_lerpVector (cu_goodvel, cu_badvel, F (OFS_RETURN)));
	cu_missile = qc::cu_toss_projectile (self, cu_org, QV (OFS_RETURN), qstr::zgrenade).ofs ();
	// cu_missile.cu_lifetime_finished = time + 2.5;
	Ent (cu_missile).set (&qfields::cu_lifetime_finished, G->time + 2.5f);
	// cu_missile.touch = cu_ZombieGrenadeTouch;
	Ent (cu_missile).set (&qfields::touch, G->cu_ZombieGrenadeTouch);
	// cu_missile.cu_th_die = cu_SUB_Remove;
	Ent (cu_missile).set (&qfields::cu_th_die, G->cu_SUB_Remove);
	// cu_SUB_ChangeModel (cu_missile, "progs/zom_gib.mdl");
	qc::cu_SUB_ChangeModel (Ent (cu_missile), qstr::progs_zom_gib_mdl);
	// }
}

// copper/cu_m_zombie.qc:241
void cu_zombie_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_missile);
	float cu_r;
	// cu_r = random();
	cu_r = qbi::random ();
	// if (cu_r < 0.3)
	if (cu_r < 0.300000012f)
	{
		// cu_zombie_atta1 ();
		game::playFrame (G->cu_zombie_atta1);
		// }
		return;
	}
	// else if (cu_r < 0.6)
	if (cu_r < 0.600000024f)
	{
		// cu_zombie_attb1 ();
		game::playFrame (G->cu_zombie_attb1);
		// }
		return;
	}
	// cu_zombie_attc1 ();
	game::playFrame (G->cu_zombie_attc1);
	// }
}

// copper/cu_m_zombie.qc:286
static void cu_zombie_painb9_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_painb9 =[ $painb9, cu_zombie_painb10 ] {sound (self, cu_CHAN_BODY, "zombie/z_fall.wav", 1, cu_ATTN_NORM);}
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
}

// copper/cu_m_zombie.qc:350
float cu_zombie_forget (game::Fn cu_lay, game::Fn cu_getup)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_forget);
	// if (self.enemy.classname != "player")
	if (QI (QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player)))
	{
		// if (self.cu_oldenemy.classname == "player")
		if (QCPP_SEQ (E (E (G->self)->cu_oldenemy)->classname, qstr::player))
		{
			// self.enemy = self.cu_oldenemy;
			game::self ().set (&qfields::enemy, E (G->self)->cu_oldenemy);
			// self.goalentity = self.enemy;
			game::self ().set (&qfields::goalentity, E (G->self)->enemy);
			// self.ideal_yaw = cu_enemy_yaw();
			F (OFS_RETURN) = qc::cu_enemy_yaw (game::self ());
			game::self ().set (&qfields::ideal_yaw, F (OFS_RETURN));
			// else
			// self.enemy = world;
		}
		else
		{
			game::self ().set (&qfields::enemy, G->world);
			// self.cu_oldenemy = world;
		}
		game::self ().set (&qfields::cu_oldenemy, G->world);
	}
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// self.cu_th_stand = cu_lay;
		game::self ().set (&qfields::cu_th_stand, cu_lay);
		// self.cu_th_run = cu_getup;
		game::self ().set (&qfields::cu_th_run, cu_getup);
		// cu_lay();
		QCALLD (cu_lay);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_zombie.qc:377
static void cu_zombie_paine1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_paine1 =[ $paine1, cu_zombie_paine2 ] {
	// self.cu_customflags = self.cu_customflags | cu_CFL_KNOCKEDDOWN;
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->FL_MONSTER_));
	// sound (self, cu_CHAN_VOICE, "zombie/z_pain.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_);
	// }
}

// copper/cu_m_zombie.qc:389
static void cu_zombie_paine10_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_paine10 =[ $paine10, cu_zombie_paine11 ] {
	// sound (self, cu_CHAN_BODY, "zombie/z_fall.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
	// }
}

// copper/cu_m_zombie.qc:397
static void cu_zombie_paine13_act (Ent)
{
	QCPP_VM ();
	// void() cu_zombie_paine13 =[ $paine13, cu_zombie_paine14 ]{
	int t0;
	// self.health = 60;
	game::self ().set (&qfields::health, 60.0f);
	// if (cu_zombie_forget(cu_zombie_layidle, cu_zombie_paine13)) // don't get up for infights
	t0 = QI (qc::cu_zombie_forget (G->cu_zombie_layidle, G->cu_zombie_paine13) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// cu_zombie_try_stand(cu_zombie_paine12); // see if ok to stand up
	qc::cu_zombie_try_stand (game::self (), G->cu_zombie_paine12);
	// self.cu_think1 = cu_zombie_run1;
	game::self ().set (&qfields::cu_think1, G->cu_zombie_run1);
	// }
}

// copper/cu_m_zombie.qc:405
static void cu_zombie_paine15_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_paine15 =[ $paine15, cu_zombie_paine16 ] {
	// self.cu_th_stand = cu_zombie_stand1;
	self.set (&qfields::cu_th_stand, G->cu_zombie_stand1);
	// self.cu_th_walk = cu_zombie_walk1;
	self.set (&qfields::cu_th_walk, G->cu_zombie_walk1);
	// self.cu_th_run = cu_zombie_run1;
	self.set (&qfields::cu_th_run, G->cu_zombie_run1);
	// }
}

// copper/cu_m_zombie.qc:421
static void cu_zombie_paine27_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_paine27 =[ $paine27, cu_zombie_paine28 ] {cu_ai_painforward(1);
	qc::cu_ai_painforward (self, 1.0f);
	// self.spawnflags = cu_not(self.spawnflags, cu_SPAWN_LYING); // clear lying spawnflag
	self.set (&qfields::spawnflags, qc::cu_not (self->spawnflags, G->VR_ATT_DAGGER_));
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, 48.0f));
	// }
}

// copper/cu_m_zombie.qc:430
void cu_zombie_try_stand (Ent self, game::Fn cu_giveup)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_try_stand);
	float t0;
	// if (time > self.cu_show_hostile)
	if (G->time > self->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->TRUE_);
	}
	// self.solid = cu_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// if (!walkmove (0, 0))
	t0 = bi::walkmove (0.0f, 0.0f);
	if (!QI (t0))
	{
		// self.think = cu_giveup;
		self.set (&qfields::think, cu_giveup);
		// self.solid = cu_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
	}
	// }
}

// copper/cu_m_zombie.qc:442
static void cu_zombie_layidle_act (Ent)
{
	QCPP_VM ();
	// void() cu_zombie_layidle =[ $paine12, cu_zombie_layidle ] {
	// cu_ai_stand();
	qc::cu_ai_stand ();
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	game::self ().set (&qfields::cu_customflags, (float)((int)E (G->self)->cu_customflags | (int)48.0f));
	// self.solid = cu_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// }
}

// copper/cu_m_zombie.qc:448
static void cu_zombie_getup_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_getup =[ $paine12, cu_zombie_paine13 ]{
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)48.0f));
	// cu_zombie_try_stand(cu_zombie_paine12);
	qc::cu_zombie_try_stand (self, G->cu_zombie_paine12);
	// self.cu_dmgtime = time + 1.5;
	self.set (&qfields::cu_dmgtime, G->time + 1.5f);
	// }
}

// copper/cu_m_zombie.qc:455
static void cu_zombie_getupw_act (Ent self)
{
	QCPP_VM ();
	// void() cu_zombie_getupw =[ $paine13, cu_zombie_paine14 ]{
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// cu_zombie_try_stand(cu_zombie_getupw); // see if ok to stand up
	qc::cu_zombie_try_stand (self, G->cu_zombie_getupw);
	// self.cu_customflags = self.cu_customflags | (cu_CFL_INPAIN | cu_CFL_KNOCKEDDOWN);
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)48.0f));
	// self.cu_think1 = cu_zombie_walk1;
	self.set (&qfields::cu_think1, G->cu_zombie_walk1);
	// self.cu_dmgtime = time + 1.5;
	self.set (&qfields::cu_dmgtime, G->time + 1.5f);
	// }
}

// copper/cu_m_zombie.qc:468
void cu_zombie_knockdown (Ent cu_zom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_knockdown);
	int cu_oself;
	// cu_oself = self;
	cu_oself = G->self.ofs ();
	// self = cu_zom;
	G->self = cu_zom;
	// if (self.cu_pain_finished < time)
	if (E (G->self)->cu_pain_finished < G->time)
	{
		// self.cu_pain_finished = time + 0.1;
		game::self ().set (&qfields::cu_pain_finished, G->time + 0.100000001f);
	}
	// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_INPAIN);
	F (OFS_RETURN) = qc::cu_not (E (G->self)->cu_customflags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	game::self ().set (&qfields::cu_customflags, F (OFS_RETURN));
	// self.cu_th_pain(cu_oself, 50);
	QCALLD (E (G->self)->cu_th_pain, cu_oself, 50.0f);
	// self = cu_oself;
	G->self = Ent (cu_oself);
	// }
}

// copper/cu_m_zombie.qc:501
void cu_zombie_pain (Ent self, Ent, float cu_take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_pain);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_r;
	int t0;
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// if (cu_take < 9)
	if (cu_take < 9.0f)
	{
		// return;
		return;
	}
	// if (self.cu_customflags & cu_CFL_KNOCKEDDOWN )
	if ((float)((int)self->cu_customflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// return;
		return;
	}
	// if (cu_take >= 25 || self.cu_pain_finished > time)
	t0 = QI (cu_take >= 25.0f);
	if (!t0)
	{
		t1 = self->cu_pain_finished > G->time;
	}
	if (QF (t0) || t1)
	{
		// self.health = 60;
		self.set (&qfields::health, 60.0f);
		// cu_zombie_paine1();
		game::playFrame (G->cu_zombie_paine1, self);
		// return;
		return;
	}
	// if (self.cu_customflags & cu_CFL_INPAIN )
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.cu_pain_finished = time + 3;
		self.set (&qfields::cu_pain_finished, G->time + 3.0f);
		// return;
		return;
	}
	// self.cu_customflags = self.cu_customflags | cu_CFL_INPAIN;
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// cu_r = random();
	cu_r = qbi::random ();
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// cu_zombie_paina1 ();
		game::playFrame (G->cu_zombie_paina1, self);
		// }
		return;
	}
	// else if (cu_r <  0.5)
	if (cu_r < 0.5f)
	{
		// cu_zombie_painb1 ();
		game::playFrame (G->cu_zombie_painb1, self);
		// }
		return;
	}
	// else if (cu_r <  0.75)
	if (cu_r < 0.75f)
	{
		// cu_zombie_painc1 ();
		game::playFrame (G->cu_zombie_painc1, self);
		// }
		return;
	}
	// cu_zombie_paind1 ();
	game::playFrame (G->cu_zombie_paind1, self);
	// }
}

// copper/cu_m_zombie.qc:541
void cu_zombie_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_die);
	float t0;
	int t1;
	// sound (self, cu_CHAN_VOICE, "zombie/z_gib.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_gib_wav, 1.0f, G->TRUE_);
	// if (self.cu_customflags & cu_CFL_RETURNED)
	if ((float)((int)self->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_GibSpray (VR_ModelOr("progs/h_zombnm.mdl", "progs/h_zombie.mdl"), self.health);
		I (OFS_RETURN) = qc::VR_ModelOr (qstr::progs_h_zombnm_mdl, qstr::progs_h_zombie_mdl).id ();
		qc::cu_GibSpray (self, Str (QI (F (OFS_RETURN))), self->health);
		// else
		// cu_GibSpray ("progs/h_zombie.mdl", self.health);
	}
	else
	{
		qc::cu_GibSpray (self, qstr::progs_h_zombie_mdl, self->health);
		// if (cu_skill != 3) return;
	}
	if (G->cu_skill != 3.0f)
	{
		return;
	}
	// if (self.cu_customflags & cu_CFL_RETURNED)
	if ((float)((int)self->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// self.flags = cu_not(self.flags, cu_FL_MONSTER);
		self.set (&qfields::flags, qc::cu_not (self->flags, G->FL_MONSTER_));
		// else
		// self.cu_customflags |= cu_CFL_RETURNED; // remember not to count this as a kill again
	}
	else
	{
		self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->TRUE_));
		// self.think = cu_zombie_return;
	}
	self.set (&qfields::think, G->cu_zombie_return);
	// if (cu_has_quad(cu_activator))
	t0 = qc::cu_has_quad (G->cu_activator) != 0.0f;
	if (QI (t0))
	{
		// self.cu_cnt += 2; // quads kill zombies hard enough to keep them away for a minute or two
		self.set (&qfields::cu_cnt, self->cu_cnt + 2.0f);
	}
	// 5 + // initial min
	t0 = G->time + 5.0f;
	// random() * 3 + // randomness on initial min
	t1 = QI (qbi::random () * 3.0f);
	t0 = t0 + QF (t1);
	// (1 + random() + random()) * 15 * self.cu_cnt; // escalating buffer
	t1 = QI (1.0f + qbi::random ());
	t1 = QI (QF (t1) + qbi::random ());
	t0 = t0 + ((QF (t1) * 15.0f) * self->cu_cnt);
	self.set (&qfields::nextthink, t0);
	// }
}

// copper/cu_m_zombie.qc:569
void cu_zombie_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_return);
	float cu_pc, t0, t1;
	glm::vec3 cu_org;
	// cu_pc = pointcontents(self.origin);
	cu_pc = bi::pointcontents (E (G->self)->origin);
	// if (cu_pc == cu_CONTENT_SOLID || cu_pc == cu_CONTENT_LAVA || cu_pc == cu_CONTENT_SKY)
	t0 = (cu_pc == G->CONTENT_SOLID_) || (cu_pc == G->CONTENT_LAVA_);
	if (t0 || (cu_pc == G->CONTENT_SKY_))
	{
		// return; // in something
		return;
	}
	// self.cu_customflags |= cu_CFL_OMNIVISION;
	game::self ().set (&qfields::cu_customflags,
	                   (float)((int)E (G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	// if (self.velocity != '0 0 0' || cu_has_invis(self.enemy))
	if (qvne (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) ||
	    qc::cu_has_invis (Ent (QI (E (G->self)->enemy.bits ()))))
	{
		// self.nextthink = time + 5;
		game::self ().set (&qfields::nextthink, G->time + 5.0f);
		// return;
		return;
	}
	// self.cu_cnt += 1;
	game::self ().set (&qfields::cu_cnt, E (G->self)->cu_cnt + 1.0f);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setorigin(self,self.origin + '0 0 25');
	bi::setorigin (G->self, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 25.0f));
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.movetype = cu_MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (walkmove(0,0))
	t0 = bi::walkmove (0.0f, 0.0f) != 0.0f;
	if (QI (t0))
	{
		// self.deadflag = 0;
		game::self ().set (&qfields::deadflag, 0.0f);
		// self.spawnflags |= cu_SPAWN_LYING;
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
		// self.flags |= cu_FL_MONSTER;
		t1 = QF (QCPP_ADDRESS (G->self, fld::flags, 821620));
		QCPP_STOREP (QI (t1), QI ((float)((int)E (G->self)->flags | (int)G->FL_MONSTER_)));
		// if (!cu_alive(self.enemy) || self.enemy.classname != "player")
		if (!qc::cu_alive (Ent (QI (E (G->self)->enemy.bits ()))) ||
		    QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player))
		{
			// self.enemy = world;
			game::self ().set (&qfields::enemy, G->world);
		}
		// self.avelocity = cu_VEC_ORIGIN;
		game::self ().set (&qfields::avelocity, G->VEC_ORIGIN_);
		// cu_org = self.origin - '0 0 16';
		cu_org = E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 16.0f);
		// particle(cu_org, '8 8 0', 73, 16);
		bi::particle (cu_org, glm::vec3 (8.0f, 8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '8 -8 0', 73, 16);
		bi::particle (cu_org, glm::vec3 (8.0f, -8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '-8 8 0', 73, 16);
		bi::particle (cu_org, glm::vec3 (-8.0f, 8.0f, 0.0f), 73.0f, 16.0f);
		// particle(cu_org, '-8 -8 0', 73, 16);
		bi::particle (cu_org, glm::vec3 (-8.0f, -8.0f, 0.0f), 73.0f, 16.0f);
		// sound (self, cu_CHAN_BODY, "zombie/z_res.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_res_wav, 1.0f, G->VR_ATT_DAGGER_);
		// self.angles_y = cu_anglemod(self.angles_y);
		F (OFS_RETURN) = qc::cu_anglemod (E (G->self)->angles.y);
		QSETF (G->self, fld::angles_y, 821665, F (OFS_RETURN));
		// cu_monster_zombie_spawn();
		qc::cu_monster_zombie_spawn ();
		// setmodel (self, VR_ModelOr("progs/zombienm.mdl", "progs/zombie.mdl"));
		I (OFS_RETURN) = qc::VR_ModelOr (qstr::progs_zombienm_mdl, qstr::progs_zombie_mdl).id ();
		bi::setmodel (G->self, Str (QI (F (OFS_RETURN))));
		// setsize (self, '-16 -16 -24', '16 16 40');
		bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
		// return;
		return;
	}
	// dprint ("zreturn in wall at: ");
	// dprint (vtos(self.origin));
	// dprint ("\n");
	game::dprint (qstr::zreturn_in_wall_at, E (G->self)->origin, qstr::nl);
	// self.solid = cu_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = cu_MOVETYPE_BOUNCE;
	game::self ().set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// setsize (self, '-16 -16 0', '16 16 56');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// setorigin(self,self.origin - '0 0 25');
	bi::setorigin (G->self, E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 25.0f));
	// if (self.cu_cnt >= 10)
	if (E (G->self)->cu_cnt >= 10.0f)
	{
		// return;
		return;
	}
	// self.nextthink = time + self.cu_cnt;
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->cu_cnt);
	// }
}

// copper/cu_m_zombie.qc:635
float cu_zombie_crucifix (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_zombie_crucifix);
	float cu_lowflags, cu_hiflags;
	// cu_lowflags = self.spawnflags & 15;
	cu_lowflags = (float)((int)self->spawnflags & (int)15.0f);
	// cu_hiflags = self.spawnflags - cu_lowflags;
	cu_hiflags = self->spawnflags - cu_lowflags;
	// if (cu_lowflags & cu_SPAWN_CRUCIFIEDX)
	if ((float)((int)cu_lowflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_hiflags |= cu_SPAWN_CRUCIFIED;
		cu_hiflags = (float)((int)cu_hiflags | (int)G->FL_FORCEGRABBABLE_);
	}
	// cu_lowflags = floor((cu_lowflags / 2) + 0.5);
	cu_lowflags = qbi::floor ((cu_lowflags / 2.0f) + 0.5f);
	// self.spawnflags = cu_lowflags + cu_hiflags;
	self.set (&qfields::spawnflags, cu_lowflags + cu_hiflags);
	// return (self.spawnflags & cu_SPAWN_CRUCIFIED);
	return (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
}

// copper/cu_m_zombie.qc:652
void cu_monster_zombie_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_zombie_spawn);
	// self.classname = "monster_zombie";
	game::self ().set (&qfields::classname, qstr::monster_zombie);
	// self.cu_type = "zombie";
	game::self ().set (&qfields::cu_type, qstr::zombie);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/zombie.mdl");
	bi::setmodel (G->self, qstr::progs_zombie_mdl);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "joins the Zombies";
		game::self ().set (&qfields::deathtype, qstr::joins_the_zombies);
	}
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// if (self.spawnflags & cu_SPAWN_CRUCIFIED)
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		// self.movetype = cu_MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// self.use = cu_zombie_die;
		game::self ().set (&qfields::use, G->cu_zombie_die);
		// cu_zombie_cruc1 ();
		game::playFrame (G->cu_zombie_cruc1);
		// }
		return;
	}
	// self.health = 60;
	game::self ().set (&qfields::health, 60.0f);
	// if (self.spawnflags & cu_SPAWN_LYING) // lying in wait flag for zombehs
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.cu_th_stand = cu_zombie_layidle;
		game::self ().set (&qfields::cu_th_stand, G->cu_zombie_layidle);
		// self.cu_th_walk = cu_zombie_getupw;
		game::self ().set (&qfields::cu_th_walk, G->cu_zombie_getupw);
		// self.cu_th_run = cu_zombie_getup;
		game::self ().set (&qfields::cu_th_run, G->cu_zombie_getup);
		// self.frame = $paine12; // don't display frame 1 in the split second before first think
		game::self ().set (&qfields::frame, 173.0f);
		// else
		// self.cu_th_stand = cu_zombie_stand1;
	}
	else
	{
		game::self ().set (&qfields::cu_th_stand, G->cu_zombie_stand1);
		// self.cu_th_walk = cu_zombie_walk1;
		game::self ().set (&qfields::cu_th_walk, G->cu_zombie_walk1);
		// self.cu_th_run = cu_zombie_run1;
		game::self ().set (&qfields::cu_th_run, G->cu_zombie_run1);
		// self.cu_th_pain = cu_zombie_pain;
	}
	game::self ().set (&qfields::cu_th_pain, G->cu_zombie_pain);
	// self.cu_th_die = cu_zombie_die;
	game::self ().set (&qfields::cu_th_die, G->cu_zombie_die);
	// self.cu_th_missile = cu_zombie_missile;
	game::self ().set (&qfields::cu_th_missile, G->cu_zombie_missile);
	// self.cu_th_checkattack = cu_CheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_CheckAttack);
	// self.skin = 0;
	game::self ().set (&qfields::skin, 0.0f);
	// cu_walkmonster_start();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_zombie.qc:698
void cu_monster_zombie_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_zombie_spawner);
	// void() cu_monster_zombie_spawner = {cu_mon_spawner_use(cu_monster_zombie_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_zombie_spawn);
}

/*cu:QUAKED monster_zombie (1 0 0) (-16 -16 -24) (16 16 32) CRUCIFIED AMBUSH LYING ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Zombie, 60 health points.  If crucified, stick the bounding box back 12 pixels into the wall to look right.

Flags:
"crucified" stick the bounding box 12 pixels back into a wall to look right.
"ambush" only wake up on seeing the player, not another monster getting angry
"lying" will spawn knocked down and will get up when awakened - good for hiding in water

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_zombie.qc:730
void cu_monster_zombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_zombie);
	float cu_crux, t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (game::self ());
	if (!QI (t0))
	{
		return;
	}
	// float cu_crux = cu_zombie_crucifix();
	cu_crux = qc::cu_zombie_crucifix (game::self ());
	// if (!cu_crux)
	if (!QI (cu_crux))
	{
		// if (cu_nomonster()) return;
		t0 = qc::cu_nomonster (game::self ()) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// precache_model ("progs/zombie.mdl");
	}
	bi::precache_model (qstr::progs_zombie_mdl);
	// precache_model (VR_ModelOr("progs/zombienm.mdl", "progs/zombie.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_zombienm_mdl, qstr::progs_zombie_mdl).bits ())));
	// precache_model ("progs/h_zombie.mdl");
	bi::precache_model (qstr::progs_h_zombie_mdl);
	// precache_model (VR_ModelOr("progs/h_zombnm.mdl", "progs/h_zombie.mdl"));
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_h_zombnm_mdl, qstr::progs_h_zombie_mdl).bits ())));
	// precache_model ("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// precache_sound ("zombie/z_idle.wav");
	bi::precache_sound (qstr::zombie_z_idle_wav);
	// precache_sound ("zombie/z_idle1.wav");
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	// precache_sound ("zombie/z_shot1.wav");
	bi::precache_sound (qstr::zombie_z_shot1_wav);
	// precache_sound ("zombie/z_gib.wav");
	bi::precache_sound (qstr::zombie_z_gib_wav);
	// precache_sound ("zombie/z_pain.wav");
	bi::precache_sound (qstr::zombie_z_pain_wav);
	// precache_sound ("zombie/z_pain1.wav");
	bi::precache_sound (qstr::zombie_z_pain1_wav);
	// precache_sound ("zombie/z_fall.wav");
	bi::precache_sound (qstr::zombie_z_fall_wav);
	// precache_sound ("zombie/z_miss.wav");
	bi::precache_sound (qstr::zombie_z_miss_wav);
	// precache_sound ("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// cu_precache_sound3 ("zombie/z_res.wav");
	qc::cu_precache_sound3 (qstr::zombie_z_res_wav);
	// precache_sound ("zombie/idle_w2.wav");
	bi::precache_sound (qstr::zombie_idle_w2_wav);
	// setsize (self, '-16 -16 -24', '16 16 40');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.cu_type = "zombie";
	game::self ().set (&qfields::cu_type, qstr::zombie);
	// if ( !cu_crux )
	if (!QI (cu_crux))
	{
		// if ( cu_monster_spawnsetup( cu_monster_zombie_spawner ) ) return;
		t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_zombie_spawner) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// cu_addmonster(1);
		qc::cu_addmonster (game::self (), 1.0f);
	}
	// cu_monster_zombie_spawn();
	qc::cu_monster_zombie_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_zombie[] = {
	// copper/cu_m_zombie.qc:60
	{fnum::cu_zombie_stand1, 0, fnum::cu_zombie_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_zombie_stand2, 1, fnum::cu_zombie_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_zombie_stand3, 2, fnum::cu_zombie_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_zombie_stand4, 3, fnum::cu_zombie_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_zombie_stand5, 4, fnum::cu_zombie_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $stand5
	{fnum::cu_zombie_stand6, 5, fnum::cu_zombie_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_zombie_stand7, 6, fnum::cu_zombie_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7
	{fnum::cu_zombie_stand8, 7, fnum::cu_zombie_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $stand8
	{fnum::cu_zombie_stand9, 8, fnum::cu_zombie_stand10, [] (Ent) { qc::cu_ai_stand (); }}, // $stand9
	{fnum::cu_zombie_stand10, 9, fnum::cu_zombie_stand11, [] (Ent) { qc::cu_ai_stand (); }}, // $stand10
	{fnum::cu_zombie_stand11, 10, fnum::cu_zombie_stand12, [] (Ent) { qc::cu_ai_stand (); }}, // $stand11
	{fnum::cu_zombie_stand12, 11, fnum::cu_zombie_stand13, [] (Ent) { qc::cu_ai_stand (); }}, // $stand12
	{fnum::cu_zombie_stand13, 12, fnum::cu_zombie_stand14, [] (Ent) { qc::cu_ai_stand (); }}, // $stand13
	{fnum::cu_zombie_stand14, 13, fnum::cu_zombie_stand15, [] (Ent) { qc::cu_ai_stand (); }}, // $stand14
	{fnum::cu_zombie_stand15, 14, fnum::cu_zombie_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand15

	// copper/cu_m_zombie.qc:76
	{fnum::cu_zombie_cruc1, 192, fnum::cu_zombie_cruc2, cu_zombie_cruc1_act}, // $cruc_1
	{fnum::cu_zombie_cruc2, 193, fnum::cu_zombie_cruc3, cu_zombie_cruc2_act}, // $cruc_2
	{fnum::cu_zombie_cruc3, 194, fnum::cu_zombie_cruc4, cu_zombie_cruc3_act}, // $cruc_3
	{fnum::cu_zombie_cruc4, 195, fnum::cu_zombie_cruc5, cu_zombie_cruc4_act}, // $cruc_4
	{fnum::cu_zombie_cruc5, 196, fnum::cu_zombie_cruc6, cu_zombie_cruc5_act}, // $cruc_5
	{fnum::cu_zombie_cruc6, 197, fnum::cu_zombie_cruc1, cu_zombie_cruc6_act}, // $cruc_6

	// copper/cu_m_zombie.qc:85
	{fnum::cu_zombie_walk1, 15, fnum::cu_zombie_walk2, cu_zombie_walk1_act}, // $walk1
	{fnum::cu_zombie_walk2, 16, fnum::cu_zombie_walk3, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk2
	{fnum::cu_zombie_walk3, 17, fnum::cu_zombie_walk4, [] (Ent) { qc::cu_ai_walk (3.0f); }}, // $walk3
	{fnum::cu_zombie_walk4, 18, fnum::cu_zombie_walk5, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk4
	{fnum::cu_zombie_walk5, 19, fnum::cu_zombie_walk6, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk5
	{fnum::cu_zombie_walk6, 20, fnum::cu_zombie_walk7, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk6
	{fnum::cu_zombie_walk7, 21, fnum::cu_zombie_walk8, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk7
	{fnum::cu_zombie_walk8, 22, fnum::cu_zombie_walk9, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk8
	{fnum::cu_zombie_walk9, 23, fnum::cu_zombie_walk10, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk9
	{fnum::cu_zombie_walk10, 24, fnum::cu_zombie_walk11, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk10
	{fnum::cu_zombie_walk11, 25, fnum::cu_zombie_walk12, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk11
	{fnum::cu_zombie_walk12, 26, fnum::cu_zombie_walk13, [] (Ent) { qc::cu_ai_walk (2.0f); }}, // $walk12
	{fnum::cu_zombie_walk13, 27, fnum::cu_zombie_walk14, [] (Ent) { qc::cu_ai_walk (1.0f); }}, // $walk13
	{fnum::cu_zombie_walk14, 28, fnum::cu_zombie_walk15, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk14
	{fnum::cu_zombie_walk15, 29, fnum::cu_zombie_walk16, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk15
	{fnum::cu_zombie_walk16, 30, fnum::cu_zombie_walk17, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk16
	{fnum::cu_zombie_walk17, 31, fnum::cu_zombie_walk18, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk17
	{fnum::cu_zombie_walk18, 32, fnum::cu_zombie_walk19, [] (Ent) { qc::cu_ai_walk (0.0f); }}, // $walk18
	{fnum::cu_zombie_walk19, 33, fnum::cu_zombie_walk1, cu_zombie_walk19_act}, // $walk19

	// copper/cu_m_zombie.qc:110
	{fnum::cu_zombie_run1, 34, fnum::cu_zombie_run2, cu_zombie_run1_act}, // $run1
	{fnum::cu_zombie_run2, 35, fnum::cu_zombie_run3, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run2
	{fnum::cu_zombie_run3, 36, fnum::cu_zombie_run4, [] (Ent) { qc::cu_ai_run (0.0f); }}, // $run3
	{fnum::cu_zombie_run4, 37, fnum::cu_zombie_run5, [] (Ent) { qc::cu_ai_run (1.0f); }}, // $run4
	{fnum::cu_zombie_run5, 38, fnum::cu_zombie_run6, [] (Ent) { qc::cu_ai_run (2.0f); }}, // $run5
	{fnum::cu_zombie_run6, 39, fnum::cu_zombie_run7, [] (Ent) { qc::cu_ai_run (3.0f); }}, // $run6
	{fnum::cu_zombie_run7, 40, fnum::cu_zombie_run8, [] (Ent) { qc::cu_ai_run (4.0f); }}, // $run7
	{fnum::cu_zombie_run8, 41, fnum::cu_zombie_run9, [] (Ent) { qc::cu_ai_run (4.0f); }}, // $run8
	{fnum::cu_zombie_run9, 42, fnum::cu_zombie_run10, [] (Ent) { qc::cu_ai_run (2.0f); }}, // $run9
	{fnum::cu_zombie_run10, 43, fnum::cu_zombie_run11, [] (Ent) { qc::cu_ai_run (0.0f); }}, // $run10
	{fnum::cu_zombie_run11, 44, fnum::cu_zombie_run12, [] (Ent) { qc::cu_ai_run (0.0f); }}, // $run11
	{fnum::cu_zombie_run12, 45, fnum::cu_zombie_run13, [] (Ent) { qc::cu_ai_run (0.0f); }}, // $run12
	{fnum::cu_zombie_run13, 46, fnum::cu_zombie_run14, [] (Ent) { qc::cu_ai_run (2.0f); }}, // $run13
	{fnum::cu_zombie_run14, 47, fnum::cu_zombie_run15, [] (Ent) { qc::cu_ai_run (4.0f); }}, // $run14
	{fnum::cu_zombie_run15, 48, fnum::cu_zombie_run16, [] (Ent) { qc::cu_ai_run (6.0f); }}, // $run15
	{fnum::cu_zombie_run16, 49, fnum::cu_zombie_run17, [] (Ent) { qc::cu_ai_run (7.0f); }}, // $run16
	{fnum::cu_zombie_run17, 50, fnum::cu_zombie_run18, [] (Ent) { qc::cu_ai_run (3.0f); }}, // $run17
	{fnum::cu_zombie_run18, 51, fnum::cu_zombie_run1, cu_zombie_run18_act}, // $run18

	// copper/cu_m_zombie.qc:198
	{fnum::cu_zombie_atta1, 52, fnum::cu_zombie_atta2, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta1
	{fnum::cu_zombie_atta2, 53, fnum::cu_zombie_atta3, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta2
	{fnum::cu_zombie_atta3, 54, fnum::cu_zombie_atta4, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta3
	{fnum::cu_zombie_atta4, 55, fnum::cu_zombie_atta5, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta4
	{fnum::cu_zombie_atta5, 56, fnum::cu_zombie_atta6, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta5
	{fnum::cu_zombie_atta6, 57, fnum::cu_zombie_atta7, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta6
	{fnum::cu_zombie_atta7, 58, fnum::cu_zombie_atta8, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta7
	{fnum::cu_zombie_atta8, 59, fnum::cu_zombie_atta9, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta8
	{fnum::cu_zombie_atta9, 60, fnum::cu_zombie_atta10, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta9
	{fnum::cu_zombie_atta10, 61, fnum::cu_zombie_atta11, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta10
	{fnum::cu_zombie_atta11, 62, fnum::cu_zombie_atta12, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta11
	{fnum::cu_zombie_atta12, 63, fnum::cu_zombie_atta13, [] (Ent self) { qc::cu_ai_face (self); }}, // $atta12
	{fnum::cu_zombie_atta13, 64, fnum::cu_zombie_run1, [] (Ent self) { qc::cu_ai_face (self); qc::cu_ZombieFireGrenade (self, glm::vec3 (10.0f, 14.0f, 8.0f)); }}, // $atta13

	// copper/cu_m_zombie.qc:212
	{fnum::cu_zombie_attb1, 65, fnum::cu_zombie_attb2, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb1
	{fnum::cu_zombie_attb2, 66, fnum::cu_zombie_attb3, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb2
	{fnum::cu_zombie_attb3, 67, fnum::cu_zombie_attb4, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb3
	{fnum::cu_zombie_attb4, 68, fnum::cu_zombie_attb5, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb4
	{fnum::cu_zombie_attb5, 69, fnum::cu_zombie_attb6, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb5
	{fnum::cu_zombie_attb6, 70, fnum::cu_zombie_attb7, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb6
	{fnum::cu_zombie_attb7, 71, fnum::cu_zombie_attb8, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb7
	{fnum::cu_zombie_attb8, 72, fnum::cu_zombie_attb9, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb8
	{fnum::cu_zombie_attb9, 73, fnum::cu_zombie_attb10, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb9
	{fnum::cu_zombie_attb10, 74, fnum::cu_zombie_attb11, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb10
	{fnum::cu_zombie_attb11, 75, fnum::cu_zombie_attb12, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb11
	{fnum::cu_zombie_attb12, 76, fnum::cu_zombie_attb13, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb12
	{fnum::cu_zombie_attb13, 77, fnum::cu_zombie_attb14, [] (Ent self) { qc::cu_ai_face (self); }}, // $attb13
	{fnum::cu_zombie_attb14, 77, fnum::cu_zombie_run1, [] (Ent self) { qc::cu_ai_face (self); qc::cu_ZombieFireGrenade (self, glm::vec3 (10.0f, -10.0f, 16.0f)); }}, // $attb13

	// copper/cu_m_zombie.qc:227
	{fnum::cu_zombie_attc1, 79, fnum::cu_zombie_attc2, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc1
	{fnum::cu_zombie_attc2, 80, fnum::cu_zombie_attc3, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc2
	{fnum::cu_zombie_attc3, 81, fnum::cu_zombie_attc4, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc3
	{fnum::cu_zombie_attc4, 82, fnum::cu_zombie_attc5, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc4
	{fnum::cu_zombie_attc5, 83, fnum::cu_zombie_attc6, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc5
	{fnum::cu_zombie_attc6, 84, fnum::cu_zombie_attc7, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc6
	{fnum::cu_zombie_attc7, 85, fnum::cu_zombie_attc8, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc7
	{fnum::cu_zombie_attc8, 86, fnum::cu_zombie_attc9, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc8
	{fnum::cu_zombie_attc9, 87, fnum::cu_zombie_attc10, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc9
	{fnum::cu_zombie_attc10, 88, fnum::cu_zombie_attc11, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc10
	{fnum::cu_zombie_attc11, 89, fnum::cu_zombie_attc12, [] (Ent self) { qc::cu_ai_face (self); }}, // $attc11
	{fnum::cu_zombie_attc12, 90, fnum::cu_zombie_run1, [] (Ent self) { qc::cu_ai_face (self); qc::cu_ZombieFireGrenade (self, glm::vec3 (10.0f, 14.0f, 8.0f)); }}, // $attc12

	// copper/cu_m_zombie.qc:263
	{fnum::cu_zombie_paina1, 91, fnum::cu_zombie_paina2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_); }}, // $paina1
	{fnum::cu_zombie_paina2, 92, fnum::cu_zombie_paina3, [] (Ent self) { qc::cu_ai_painforward (self, 3.0f); }}, // $paina2
	{fnum::cu_zombie_paina3, 93, fnum::cu_zombie_paina4, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $paina3
	{fnum::cu_zombie_paina4, 94, fnum::cu_zombie_paina5, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $paina4
	{fnum::cu_zombie_paina5, 95, fnum::cu_zombie_paina6, [] (Ent self) { qc::cu_ai_pain (self, 3.0f); }}, // $paina5
	{fnum::cu_zombie_paina6, 96, fnum::cu_zombie_paina7, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $paina6
	{fnum::cu_zombie_paina7, 97, fnum::cu_zombie_paina8}, // $paina7
	{fnum::cu_zombie_paina8, 98, fnum::cu_zombie_paina9}, // $paina8
	{fnum::cu_zombie_paina9, 99, fnum::cu_zombie_paina10}, // $paina9
	{fnum::cu_zombie_paina10, 100, fnum::cu_zombie_paina11, [] (Ent self) { self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, 48.0f)); }}, // $paina10
	{fnum::cu_zombie_paina11, 101, fnum::cu_zombie_paina12}, // $paina11
	{fnum::cu_zombie_paina12, 102, fnum::cu_zombie_run1}, // $paina12

	// copper/cu_m_zombie.qc:278
	{fnum::cu_zombie_painb1, 103, fnum::cu_zombie_painb2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain1_wav, 1.0f, G->TRUE_); }}, // $painb1
	{fnum::cu_zombie_painb2, 104, fnum::cu_zombie_painb3, [] (Ent self) { qc::cu_ai_pain (self, 2.0f); }}, // $painb2
	{fnum::cu_zombie_painb3, 105, fnum::cu_zombie_painb4, [] (Ent self) { qc::cu_ai_pain (self, 8.0f); }}, // $painb3
	{fnum::cu_zombie_painb4, 106, fnum::cu_zombie_painb5, [] (Ent self) { qc::cu_ai_pain (self, 6.0f); }}, // $painb4
	{fnum::cu_zombie_painb5, 107, fnum::cu_zombie_painb6, [] (Ent self) { qc::cu_ai_pain (self, 2.0f); }}, // $painb5
	{fnum::cu_zombie_painb6, 108, fnum::cu_zombie_painb7}, // $painb6
	{fnum::cu_zombie_painb7, 109, fnum::cu_zombie_painb8}, // $painb7
	{fnum::cu_zombie_painb8, 110, fnum::cu_zombie_painb9}, // $painb8
	{fnum::cu_zombie_painb9, 111, fnum::cu_zombie_painb10, cu_zombie_painb9_act}, // $painb9
	{fnum::cu_zombie_painb10, 112, fnum::cu_zombie_painb11}, // $painb10
	{fnum::cu_zombie_painb11, 113, fnum::cu_zombie_painb12}, // $painb11
	{fnum::cu_zombie_painb12, 114, fnum::cu_zombie_painb13}, // $painb12
	{fnum::cu_zombie_painb13, 115, fnum::cu_zombie_painb14}, // $painb13
	{fnum::cu_zombie_painb14, 116, fnum::cu_zombie_painb15}, // $painb14
	{fnum::cu_zombie_painb15, 117, fnum::cu_zombie_painb16}, // $painb15
	{fnum::cu_zombie_painb16, 118, fnum::cu_zombie_painb17}, // $painb16
	{fnum::cu_zombie_painb17, 119, fnum::cu_zombie_painb18}, // $painb17
	{fnum::cu_zombie_painb18, 120, fnum::cu_zombie_painb19}, // $painb18
	{fnum::cu_zombie_painb19, 121, fnum::cu_zombie_painb20}, // $painb19
	{fnum::cu_zombie_painb20, 122, fnum::cu_zombie_painb21}, // $painb20
	{fnum::cu_zombie_painb21, 123, fnum::cu_zombie_painb22}, // $painb21
	{fnum::cu_zombie_painb22, 124, fnum::cu_zombie_painb23}, // $painb22
	{fnum::cu_zombie_painb23, 125, fnum::cu_zombie_painb24}, // $painb23
	{fnum::cu_zombie_painb24, 126, fnum::cu_zombie_painb25}, // $painb24
	{fnum::cu_zombie_painb25, 127, fnum::cu_zombie_painb26, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $painb25
	{fnum::cu_zombie_painb26, 128, fnum::cu_zombie_painb27, [] (Ent self) { self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, 48.0f)); }}, // $painb26
	{fnum::cu_zombie_painb27, 129, fnum::cu_zombie_painb28}, // $painb27
	{fnum::cu_zombie_painb28, 130, fnum::cu_zombie_run1}, // $painb28

	// copper/cu_m_zombie.qc:309
	{fnum::cu_zombie_painc1, 131, fnum::cu_zombie_painc2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain1_wav, 1.0f, G->TRUE_); }}, // $painc1
	{fnum::cu_zombie_painc2, 132, fnum::cu_zombie_painc3}, // $painc2
	{fnum::cu_zombie_painc3, 133, fnum::cu_zombie_painc4, [] (Ent self) { qc::cu_ai_pain (self, 3.0f); }}, // $painc3
	{fnum::cu_zombie_painc4, 134, fnum::cu_zombie_painc5, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $painc4
	{fnum::cu_zombie_painc5, 135, fnum::cu_zombie_painc6}, // $painc5
	{fnum::cu_zombie_painc6, 136, fnum::cu_zombie_painc7}, // $painc6
	{fnum::cu_zombie_painc7, 137, fnum::cu_zombie_painc8}, // $painc7
	{fnum::cu_zombie_painc8, 138, fnum::cu_zombie_painc9}, // $painc8
	{fnum::cu_zombie_painc9, 139, fnum::cu_zombie_painc10}, // $painc9
	{fnum::cu_zombie_painc10, 140, fnum::cu_zombie_painc11}, // $painc10
	{fnum::cu_zombie_painc11, 141, fnum::cu_zombie_painc12, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $painc11
	{fnum::cu_zombie_painc12, 142, fnum::cu_zombie_painc13, [] (Ent self) { qc::cu_ai_painforward (self, 1.0f); }}, // $painc12
	{fnum::cu_zombie_painc13, 143, fnum::cu_zombie_painc14}, // $painc13
	{fnum::cu_zombie_painc14, 144, fnum::cu_zombie_painc15}, // $painc14
	{fnum::cu_zombie_painc15, 145, fnum::cu_zombie_painc16}, // $painc15
	{fnum::cu_zombie_painc16, 146, fnum::cu_zombie_painc17, [] (Ent self) { self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, 48.0f)); }}, // $painc16
	{fnum::cu_zombie_painc17, 147, fnum::cu_zombie_painc18}, // $painc17
	{fnum::cu_zombie_painc18, 148, fnum::cu_zombie_run1}, // $painc18

	// copper/cu_m_zombie.qc:330
	{fnum::cu_zombie_paind1, 149, fnum::cu_zombie_paind2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_); }}, // $paind1
	{fnum::cu_zombie_paind2, 150, fnum::cu_zombie_paind3}, // $paind2
	{fnum::cu_zombie_paind3, 151, fnum::cu_zombie_paind4}, // $paind3
	{fnum::cu_zombie_paind4, 152, fnum::cu_zombie_paind5}, // $paind4
	{fnum::cu_zombie_paind5, 153, fnum::cu_zombie_paind6}, // $paind5
	{fnum::cu_zombie_paind6, 154, fnum::cu_zombie_paind7}, // $paind6
	{fnum::cu_zombie_paind7, 155, fnum::cu_zombie_paind8}, // $paind7
	{fnum::cu_zombie_paind8, 156, fnum::cu_zombie_paind9}, // $paind8
	{fnum::cu_zombie_paind9, 157, fnum::cu_zombie_paind10, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $paind9
	{fnum::cu_zombie_paind10, 158, fnum::cu_zombie_paind11}, // $paind10
	{fnum::cu_zombie_paind11, 159, fnum::cu_zombie_paind12, [] (Ent self) { self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, 48.0f)); }}, // $paind11
	{fnum::cu_zombie_paind12, 160, fnum::cu_zombie_paind13}, // $paind12
	{fnum::cu_zombie_paind13, 161, fnum::cu_zombie_run1}, // $paind13

	// copper/cu_m_zombie.qc:377
	{fnum::cu_zombie_paine1, 162, fnum::cu_zombie_paine2, cu_zombie_paine1_act}, // $paine1
	{fnum::cu_zombie_paine2, 163, fnum::cu_zombie_paine3, [] (Ent self) { qc::cu_ai_pain (self, 8.0f); }}, // $paine2
	{fnum::cu_zombie_paine3, 164, fnum::cu_zombie_paine4, [] (Ent self) { qc::cu_ai_pain (self, 5.0f); }}, // $paine3
	{fnum::cu_zombie_paine4, 165, fnum::cu_zombie_paine5, [] (Ent self) { qc::cu_ai_pain (self, 3.0f); }}, // $paine4
	{fnum::cu_zombie_paine5, 166, fnum::cu_zombie_paine6, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $paine5
	{fnum::cu_zombie_paine6, 167, fnum::cu_zombie_paine7, [] (Ent self) { qc::cu_ai_pain (self, 2.0f); }}, // $paine6
	{fnum::cu_zombie_paine7, 168, fnum::cu_zombie_paine8, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); self.set (&qfields::solid, 0.0f); }}, // $paine7
	{fnum::cu_zombie_paine8, 169, fnum::cu_zombie_paine9, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $paine8
	{fnum::cu_zombie_paine9, 170, fnum::cu_zombie_paine10, [] (Ent self) { qc::cu_ai_pain (self, 2.0f); }}, // $paine9
	{fnum::cu_zombie_paine10, 171, fnum::cu_zombie_paine11, cu_zombie_paine10_act}, // $paine10
	{fnum::cu_zombie_paine11, 172, fnum::cu_zombie_paine12}, // $paine11
	{fnum::cu_zombie_paine12, 173, fnum::cu_zombie_paine13, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 5.0f); self.set (&qfields::health, 60.0f); }}, // $paine12
	{fnum::cu_zombie_paine13, 174, fnum::cu_zombie_paine14, cu_zombie_paine13_act}, // $paine13
	{fnum::cu_zombie_paine14, 175, fnum::cu_zombie_paine15}, // $paine14
	{fnum::cu_zombie_paine15, 176, fnum::cu_zombie_paine16, cu_zombie_paine15_act}, // $paine15
	{fnum::cu_zombie_paine16, 177, fnum::cu_zombie_paine17}, // $paine16
	{fnum::cu_zombie_paine17, 178, fnum::cu_zombie_paine18}, // $paine17
	{fnum::cu_zombie_paine18, 179, fnum::cu_zombie_paine19}, // $paine18
	{fnum::cu_zombie_paine19, 180, fnum::cu_zombie_paine20}, // $paine19
	{fnum::cu_zombie_paine20, 181, fnum::cu_zombie_paine21}, // $paine20
	{fnum::cu_zombie_paine21, 182, fnum::cu_zombie_paine22}, // $paine21
	{fnum::cu_zombie_paine22, 183, fnum::cu_zombie_paine23}, // $paine22
	{fnum::cu_zombie_paine23, 184, fnum::cu_zombie_paine24}, // $paine23
	{fnum::cu_zombie_paine24, 185, fnum::cu_zombie_paine25}, // $paine24
	{fnum::cu_zombie_paine25, 186, fnum::cu_zombie_paine26, [] (Ent self) { qc::cu_ai_painforward (self, 5.0f); }}, // $paine25
	{fnum::cu_zombie_paine26, 187, fnum::cu_zombie_paine27, [] (Ent self) { qc::cu_ai_painforward (self, 3.0f); }}, // $paine26
	{fnum::cu_zombie_paine27, 188, fnum::cu_zombie_paine28, cu_zombie_paine27_act}, // $paine27
	{fnum::cu_zombie_paine28, 189, fnum::cu_zombie_paine29, [] (Ent self) { qc::cu_ai_pain (self, 1.0f); }}, // $paine28
	{fnum::cu_zombie_paine29, 190, fnum::cu_zombie_paine30}, // $paine29
	{fnum::cu_zombie_paine30, 191, fnum::cu_zombie_run1, [] (Ent self) { qc::cu_ai_attack_finished (self, 1.0f); self.set (&qfields::think, self->cu_think1); }}, // $paine30

	// copper/cu_m_zombie.qc:442
	{fnum::cu_zombie_layidle, 173, fnum::cu_zombie_layidle, cu_zombie_layidle_act}, // $paine12

	// copper/cu_m_zombie.qc:448
	{fnum::cu_zombie_getup, 173, fnum::cu_zombie_paine13, cu_zombie_getup_act}, // $paine12

	// copper/cu_m_zombie.qc:455
	{fnum::cu_zombie_getupw, 174, fnum::cu_zombie_paine14, cu_zombie_getupw_act}, // $paine13
};
// clang-format on
extern const game::FrameTable cu_m_zombie_frames {frames_cu_m_zombie, (int)Q_COUNTOF (frames_cu_m_zombie)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_ZombieGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_ZombieGrenadeTouch ();
	QCPP_DONEG ();
}
void cu_ZombieFireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::cu_ZombieFireGrenade (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_zombie_missile ()
{
	float* const qg = qcvm->globals;
	qc::cu_zombie_missile ();
	QCPP_DONEG ();
}
void cu_zombie_forget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_zombie_forget (game::Fn (I (OFS_PARM0)), game::Fn (I (OFS_PARM1)));
}
void cu_zombie_try_stand ()
{
	float* const qg = qcvm->globals;
	qc::cu_zombie_try_stand (game::self (), game::Fn (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_zombie_knockdown ()
{
	float* const qg = qcvm->globals;
	qc::cu_zombie_knockdown (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_zombie_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_zombie_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_zombie_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_zombie_die (game::self ());
	QCPP_DONEG ();
}
void cu_zombie_return ()
{
	float* const qg = qcvm->globals;
	qc::cu_zombie_return ();
	QCPP_DONEG ();
}
void cu_zombie_crucifix ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_zombie_crucifix (game::self ());
}
void cu_monster_zombie_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_zombie_spawn ();
	QCPP_DONEG ();
}
void cu_monster_zombie_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_zombie_spawner ();
	QCPP_DONEG ();
}
void cu_monster_zombie ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_zombie ();
	QCPP_DONEG ();
}
} // namespace qct
