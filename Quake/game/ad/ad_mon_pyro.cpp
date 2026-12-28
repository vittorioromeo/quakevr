// ad_mon_pyro.cpp -- the game code of QuakeC's ad/ad_mon_pyro.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon_pyro.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_mon_pyro.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_pyro_soundreset = 16827;
constexpr int ad_pyro_stand1 = 16828;
constexpr int ad_pyro_stand2 = 16829;
constexpr int ad_pyro_stand3 = 16830;
constexpr int ad_pyro_stand4 = 16831;
constexpr int ad_pyro_stand5 = 16832;
constexpr int ad_pyro_stand6 = 16833;
constexpr int ad_pyro_stand7 = 16834;
constexpr int ad_pyro_walk1 = 16835;
constexpr int ad_pyro_walk2 = 16836;
constexpr int ad_pyro_walk3 = 16837;
constexpr int ad_pyro_walk4 = 16838;
constexpr int ad_pyro_walk5 = 16839;
constexpr int ad_pyro_walk6 = 16840;
constexpr int ad_pyro_walk7 = 16841;
constexpr int ad_pyro_walk8 = 16842;
constexpr int ad_pyro_walk9 = 16843;
constexpr int ad_pyro_walk10 = 16844;
constexpr int ad_pyro_walk11 = 16845;
constexpr int ad_pyro_walk12 = 16846;
constexpr int ad_pyro_walk13 = 16847;
constexpr int ad_pyro_walk14 = 16848;
constexpr int ad_pyro_walk15 = 16849;
constexpr int ad_pyro_walk16 = 16850;
constexpr int ad_pyro_run1 = 16851;
constexpr int ad_pyro_run2 = 16852;
constexpr int ad_pyro_run3 = 16853;
constexpr int ad_pyro_run4 = 16854;
constexpr int ad_pyro_run5 = 16855;
constexpr int ad_pyro_run6 = 16856;
constexpr int ad_pyro_run7 = 16857;
constexpr int ad_pyro_run8 = 16858;
constexpr int ad_pyroflame_touch = 16859;
constexpr int ad_pyroflame_think = 16860;
constexpr int ad_pyroflame_spawn = 16861;
constexpr int ad_pyro_fire = 16862;
constexpr int ad_pyro_atk1 = 16863;
constexpr int ad_pyro_atk2 = 16864;
constexpr int ad_pyro_atk3 = 16865;
constexpr int ad_pyro_atk4 = 16866;
constexpr int ad_pyro_atk5 = 16867;
constexpr int ad_pyro_paina1 = 16868;
constexpr int ad_pyro_paina2 = 16869;
constexpr int ad_pyro_paina3 = 16870;
constexpr int ad_pyro_paina4 = 16871;
constexpr int ad_pyro_painb1 = 16872;
constexpr int ad_pyro_painb2 = 16873;
constexpr int ad_pyro_painb3 = 16874;
constexpr int ad_pyro_painb4 = 16875;
constexpr int ad_pyro_painb5 = 16876;
constexpr int ad_pyro_painc1 = 16877;
constexpr int ad_pyro_painc2 = 16878;
constexpr int ad_pyro_painc3 = 16879;
constexpr int ad_pyro_painc4 = 16880;
constexpr int ad_pyro_painc5 = 16881;
constexpr int ad_pyro_painc6 = 16882;
constexpr int ad_pyro_painc7 = 16883;
constexpr int ad_pyro_painc8 = 16884;
constexpr int ad_pyro_pain = 16885;
constexpr int ad_pyro_die1 = 16886;
constexpr int ad_pyro_die2 = 16887;
constexpr int ad_pyro_die3 = 16888;
constexpr int ad_pyro_die4 = 16889;
constexpr int ad_pyro_die5 = 16890;
constexpr int ad_pyro_die6 = 16891;
constexpr int ad_pyro_die7 = 16892;
constexpr int ad_pyro_die8 = 16893;
constexpr int ad_pyro_die9 = 16894;
constexpr int ad_pyro_die10 = 16895;
constexpr int ad_pyro_die11 = 16896;
constexpr int ad_pyro_die12 = 16897;
constexpr int ad_pyro_die13 = 16898;
constexpr int ad_pyro_die14 = 16899;
constexpr int ad_pyro_fdie1 = 16900;
constexpr int ad_pyro_fdie2 = 16901;
constexpr int ad_pyro_fdie3 = 16902;
constexpr int ad_pyro_fdie4 = 16903;
constexpr int ad_pyro_fdie5 = 16904;
constexpr int ad_pyro_fdie6 = 16905;
constexpr int ad_pyro_fdie7 = 16906;
constexpr int ad_pyro_fdie8 = 16907;
constexpr int ad_pyro_fdie9 = 16908;
constexpr int ad_pyro_fdie10 = 16909;
constexpr int ad_pyro_fdie11 = 16910;
constexpr int ad_pyro_die = 16911;
constexpr int ad_monster_pyro = 16912;
constexpr int ad_monster_fumigator = 16913;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_fum_poisonoff_wav {69385}; // "enforcer/fum_poisonoff.wav"
constexpr game::StrImm enforcer_fum_poisonon_wav {69384}; // "enforcer/fum_poisonon.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_pyro_flameoff_wav {69378}; // "enforcer/pyro_flameoff.wav"
constexpr game::StrImm enforcer_pyro_flameon_wav {69377}; // "enforcer/pyro_flameon.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm pburst {69374}; // "PBurst"
constexpr game::StrImm progs_h_pyro_mdl {69376}; // "progs/h_pyro.mdl"
constexpr game::StrImm progs_mon_fumigator_mdl {69383}; // "progs/mon_fumigator.mdl"
constexpr game::StrImm progs_mon_pyro_mdl {69375}; // "progs/mon_pyro.mdl"
constexpr game::StrImm progs_w_enforcergun_mdl {68763}; // "progs/w_enforcergun.mdl"
constexpr game::StrImm vr_adgun_fumigator_poison {69372}; // "vr_adgun_fumigator_poison"
constexpr game::StrImm vr_adgun_fumigator_poisontime {69373}; // "vr_adgun_fumigator_poisontime"
constexpr game::StrImm was_choked_by_a_fumigator_nl {69386}; // " was choked by a Fumigator\n"
constexpr game::StrImm was_toasted_by_a_pyro_nl {69382}; // " was toasted by a Pyro\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_pyro.qc:38
void ad_pyro_soundreset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pyro_soundreset);
	// if (self.ad_attack_finished > time)
	if (self->ad_attack_finished > G->time)
	{
		// sound (self, ad_CHAN_WEAPON, self.noise4, 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_WEAPON, self->noise4, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, ad_SOUND_EMPTY, 0, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_EMPTY), 0.0f, qk::ATTN_NORM);
	// };
}

// ad/ad_mon_pyro.qc:88
void ad_pyroflame_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pyroflame_touch);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (other == self.owner) return;
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// if (other == world || other.solid == ad_SOLID_BSP) VR_ADGun_FlameScorch(self);
	t0 = QI (G->other == G->world);
	if (!t0)
	{
		t1 = E (G->other)->solid == qk::SOLID_BSP;
	}
	if (QF (t0) || t1)
	{
		qc::VR_ADGun_FlameScorch (G->self);
	}
	// if (other.health < 1) return;
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (other.ad_classtype == self.owner.ad_classtype) return; // Pyro proof!
	if (E (G->other)->ad_classtype == E (E (G->self)->owner)->ad_classtype)
	{
		return;
	}
	// if (other != world) self.velocity = self.movedir;
	if (G->other != G->world)
	{
		game::self ().set (&qfields::velocity, E (G->self)->movedir);
		// else self.velocity = '0 0 0';
	}
	else
	{
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.ad_attack_finished = time + 1;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + 1.0f);
	// VR_Hit_BeginAs(-1, ad_TRUE);
	qc::VR_Hit_BeginAs (-1.0f, 1.0f);
	// if (self.owner.ad_classtype == ad_CT_MONPYRO) {
	if (E (E (G->self)->owner)->ad_classtype == qk::ad_CT_MONPYRO)
	{
		// ad_ApplyFireDmg(other, ad_DAMAGE_PYROFLAME, ad_DAMAGE_MONFLAME);
		qc::ad_ApplyFireDmg (G->other, qk::ad_DAMAGE_PYROFLAME, qk::ad_DAMAGE_MONFLAME);
		// else {
		// if (other.flags & ad_FL_CLIENT) {
	}
	else if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// if (other.ad_poisoned) ad_T_Damage (other, self, self, ad_DAMAGE_FUMPOISON, ad_DAMARMOR);
		if (E (G->other)->ad_poisoned != 0.0f)
		{
			qc::ad_T_Damage (G->other, G->self, G->self, qk::ad_DAMAGE_FUMPOISON, qk::ad_DAMARMOR);
			// else ad_PoisonDeBuff(other);
		}
		else
		{
			qc::ad_PoisonDeBuff (G->other);
			// else {
			// ad_T_Damage (other, self, self, ad_DAMAGE_MONFLAME, ad_DAMARMOR);
		}
	}
	else
	{
		qc::ad_T_Damage (G->other, G->self, G->self, qk::ad_DAMAGE_MONFLAME, qk::ad_DAMARMOR);
		// if (other.flags & ad_FL_MONSTER) VR_ADGun_Poison(other, self, self.owner, cvar("vr_adgun_fumigator_poison"), cvar("vr_adgun_fumigator_poisontime"));
		if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			t0 = QI (bi::cvar (qstr::vr_adgun_fumigator_poison));
			qc::VR_ADGun_Poison (G->other,
			                     G->self,
			                     Ent (QI (E (G->self)->owner.bits ())),
			                     QF (t0),
			                     bi::cvar (qstr::vr_adgun_fumigator_poisontime));
		}
		// VR_Hit_End();
	}
	qc::VR_Hit_End ();
	// };
}

// ad/ad_mon_pyro.qc:132
void ad_pyroflame_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pyroflame_think);
	float t0;
	int t1;
	// if (VR_ADGun_FlameDoused(self, 0.1)) { remove(self); return; }
	t0 = qc::VR_ADGun_FlameDoused (self, 0.100000001f) != 0.0f;
	if (QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if (self.cnt > 6) remove(self);
	if (self->cnt > 6.0f)
	{
		bi::remove (self);
		// }
		return;
	}
	// self.frame = self.cnt;
	self.set (&qfields::frame, self->cnt);
	// self.velocity_z = self.velocity_z + 10 + (random() * 20);
	t0 = self->velocity.z + 10.0f;
	t1 = QI (qbi::random () * 20.0f);
	t0 = t0 + QF (t1);
	QSETF (self, fld::velocity_z, 578279, t0);
	// self.velocity = self.velocity - (self.movedir * 0.125);
	self.set (&qfields::velocity, self->velocity - (self->movedir * 0.125f));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// VR_ADGun_StreamFx(self, self.owner.ad_classtype != ad_CT_MONPYRO); // Quake VR: our fire with it (vr_ad_enemyguns.qc)
	qc::VR_ADGun_StreamFx (self, float (E (self->owner)->ad_classtype != qk::ad_CT_MONPYRO));
	// }
}

// ad/ad_mon_pyro.qc:149
void ad_pyroflame_spawn (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pyroflame_spawn);
	float ad_roll, ad_pointc;
	int t0;
	glm::vec3 ad_variance, v0;
	// ad_newmis = spawn();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.ad_classtype = ad_CT_TEMPSTREAM;
	G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_TEMPSTREAM);
	// ad_newmis.classname = "PBurst";
	G->ad_newmis.set (&qfields::classname, qstr::pburst);
	// ad_newmis.owner = self;
	G->ad_newmis.set (&qfields::owner, self);
	// ad_newmis.frame = ad_newmis.cnt = 0;
	G->ad_newmis.set (&qfields::cnt, 0.0f);
	G->ad_newmis.set (&qfields::frame, 0.0f);
	// if (self.enemy.flags & ad_FL_MONSTER) ad_newmis.movetype = ad_MOVETYPE_FLYMISSILE;
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
		// else ad_newmis.movetype = ad_MOVETYPE_FLY; // Standard flame size
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		// ad_newmis.solid = ad_SOLID_TRIGGER;   // collision, touch required
	}
	G->ad_newmis.set (&qfields::solid, qk::SOLID_TRIGGER);
	// if (self.ad_classtype == ad_CT_MONPYRO) {
	if (self->ad_classtype == qk::ad_CT_MONPYRO)
	{
		// ad_pointc = pointcontents(self.origin);
		ad_pointc = bi::pointcontents (self->origin);
		// if (ad_pointc <= ad_CONTENT_WATER) {
		if (ad_pointc <= qk::CONTENT_WATER)
		{
			// if (ad_ext_dppart) {
			if (G->ad_ext_dppart != 0.0f)
			{
				// pointparticles(particleeffectnum(ad_DPP_PYROFLAME2), ad_org, ad_dir, 1);
				bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_PYROFLAME2)), ad_org, ad_dir, 1.0f);
				// setmodel (ad_newmis, ad_SBURST_FLAMEDP);
				bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_FLAMEDP));
				// else setmodel (ad_newmis, ad_SBURST_SMOKE);
			}
			else
			{
				bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_SMOKE));
				// else {
				// if (ad_ext_dppart) {
			}
		}
		else if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_PYROFLAME1), ad_org, ad_dir, 1);
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_PYROFLAME1)), ad_org, ad_dir, 1.0f);
			// setmodel (ad_newmis, ad_SBURST_FLAMEDP);
			bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_FLAMEDP));
			// else setmodel (ad_newmis, ad_SBURST_FLAME);
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_FLAME));
			// else {
			// if (ad_ext_dppart) {
		}
	}
	else if (G->ad_ext_dppart != 0.0f)
	{
		// pointparticles(particleeffectnum(ad_DPP_PYROFLAME3), ad_org, ad_dir, 1);
		bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_PYROFLAME3)), ad_org, ad_dir, 1.0f);
		// setmodel (ad_newmis, ad_SBURST_POISONDP);
		bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_POISONDP));
		// else setmodel (ad_newmis, ad_SBURST_POISON);
	}
	else
	{
		bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_POISON));
		// setorigin (ad_newmis, ad_org);
	}
	bi::setorigin (G->ad_newmis, ad_org);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// ad_variance = ad_vecrand(0,10,ad_TRUE); // +/- 10 on all axis
	ad_variance = qc::ad_vecrand (0.0f, 10.0f, 1.0f);
	// ad_newmis.ad_attack_speed = ad_SPEED_PYROFLAME + ad_skill * ad_SPEED_PYROSKILL;
	G->ad_newmis.set (&qfields::ad_attack_speed, qk::ad_SPEED_PYROFLAME + (G->ad_skill * qk::ad_SPEED_PYROSKILL));
	// ad_newmis.movedir = (ad_dir * ad_newmis.ad_attack_speed) + '0 0 -50' + ad_variance;
	v0 = ((ad_dir * E (G->ad_newmis)->ad_attack_speed) + glm::vec3 (0.0f, 0.0f, -50.0f)) + ad_variance;
	G->ad_newmis.set (&qfields::movedir, v0);
	// ad_newmis.velocity = ad_newmis.movedir;
	G->ad_newmis.set (&qfields::velocity, E (G->ad_newmis)->movedir);
	// ad_roll = 350 + random() * 20;
	t0 = QI (qbi::random () * 20.0f);
	ad_roll = 350.0f + QF (t0);
	// ad_newmis.angles_z = ad_anglemod(ad_roll);
	F (OFS_RETURN) = qc::ad_anglemod (ad_roll);
	QSETF (G->ad_newmis, fld::angles_z, 578409, F (OFS_RETURN));
	// if (ad_engine == ad_ENG_DPEXT) ad_newmis.effects = ad_newmis.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		G->ad_newmis.set (&qfields::effects, E (G->ad_newmis)->effects + qk::ad_EF_NOSHADOW);
	}
	// ad_newmis.nextthink = time + 0.1;
	G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
	// ad_newmis.think = ad_pyroflame_think;
	G->ad_newmis.set (&qfields::think, G->ad_pyroflame_think);
	// ad_newmis.touch = ad_pyroflame_touch;
	G->ad_newmis.set (&qfields::touch, G->ad_pyroflame_touch);
	// VR_ADGun_StreamFx(ad_newmis, self.ad_classtype != ad_CT_MONPYRO);
	qc::VR_ADGun_StreamFx (G->ad_newmis, float (self->ad_classtype != qk::ad_CT_MONPYRO));
	// VR_ADGun_StreamMuzzle(ad_org, ad_dir, self.ad_classtype != ad_CT_MONPYRO, pointcontents(ad_org) <= ad_CONTENT_WATER);
	t0 = QI (self->ad_classtype != qk::ad_CT_MONPYRO);
	qc::VR_ADGun_StreamMuzzle (ad_org, ad_dir, QF (t0), float (bi::pointcontents (ad_org) <= qk::CONTENT_WATER));
	// };
}

// ad/ad_mon_pyro.qc:222
void ad_pyro_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pyro_fire);
	glm::vec3 ad_org, ad_dir, ad_targ_org, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_targ_org = self.enemy.origin - '0 0 20';
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ad_targ_org = E (self->enemy)->origin - glm::vec3 (0.0f, 0.0f, 20.0f);
		// else ad_targ_org = self.enemy.origin - self.enemy.view_ofs;
	}
	else
	{
		v0 = E (self->enemy)->origin;
		ad_targ_org = v0 - E (self->enemy)->view_ofs;
		// ad_dir = normalize(ad_targ_org - self.origin);
	}
	ad_dir = qbi::normalize (ad_targ_org - self->origin);
	// ad_pyroflame_spawn(ad_org, ad_dir);
	qc::ad_pyroflame_spawn (self, ad_org, ad_dir);
	// };
}

// ad/ad_mon_pyro.qc:239
static void ad_pyro_atk3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pyro_atk3 =[ $attack5, ad_pyro_atk4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// sound (self, ad_CHAN_WEAPON, self.noise3, 1, ad_ATTN_NORM); // ON
	qc::sound (self, qk::CHAN_WEAPON, self->noise3, 1.0f, qk::ATTN_NORM);
	// ad_pyro_fire();
	qc::ad_pyro_fire (self);
	// self.ad_attack_finished = time + 0.3;
	self.set (&qfields::ad_attack_finished, G->time + 0.300000012f);
	// };
}

// ad/ad_mon_pyro.qc:244
static void ad_pyro_atk4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pyro_atk4 =[ $attack5, ad_pyro_atk5 ] {ad_ai_face();
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I (86476); // (read before written on a path: the VM's slot)
	qc::ad_ai_face (self);
	// ad_pyro_fire();
	qc::ad_pyro_fire (self);
	// if (self.ad_attack_finished > time ||
	t0 = self->ad_attack_finished > G->time;
	if (!QI (t0))
	{
		// (ad_range(self.enemy) == ad_RANGE_MELEE && self.enemy.health > 0) )
		F (OFS_RETURN) = qc::ad_range (self, self->enemy);
		t1 = F (OFS_RETURN) == qk::RANGE_MELEE;
		if (QI (t1))
		{
			t2 = QI (E (self->enemy)->health > 0.0f);
		}
		t1 = t1 && QF (t2);
	}
	if (t0 || t1)
	{
		// self.think = ad_pyro_atk4;
		self.set (&qfields::think, G->ad_pyro_atk4);
	}
	// };
}

// ad/ad_mon_pyro.qc:250
static void ad_pyro_atk5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pyro_atk5 =[ $attack10, ad_pyro_run1 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// sound (self, ad_CHAN_WEAPON, self.noise4, 1, ad_ATTN_NORM); // OFF
	F (OFS_PARM2) = self->noise4.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = qk::CHAN_WEAPON;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = qk::ATTN_NORM;
	QCPP_CALL (578517, 5, qct::sound);
	// ad_SUB_CheckRefire (ad_pyro_atk1);
	qc::ad_SUB_CheckRefire (self, G->ad_pyro_atk1);
	// };
}

// ad/ad_mon_pyro.qc:280
void ad_pyro_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pyro_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// ad_pyro_soundreset();
	qc::ad_pyro_soundreset (self);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		self.set (&qfields::lip, qbi::random ());
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.lip < 0.3) ad_pyro_paina1 ();
			if (self->lip < 0.300000012f)
			{
				game::playFrame (G->ad_pyro_paina1);
				// else if (self.lip < 0.6) ad_pyro_painb1 ();
				return;
			}
			if (self->lip < 0.600000024f)
			{
				game::playFrame (G->ad_pyro_painb1);
				// else ad_pyro_painc1 ();
				return;
			}
			game::playFrame (G->ad_pyro_painc1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.8;
			self.set (&qfields::ad_pain_finished, G->time + 0.800000012f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_pyro_painc1 ();
			game::playFrame (G->ad_pyro_painc1);
		}
		// };
	}
}

// ad/ad_mon_pyro.qc:310
static void ad_pyro_die3_act (Ent)
{
	QCPP_VM ();
	// void() ad_pyro_die3 =[ $death3, ad_pyro_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_pyro.qc:327
static void ad_pyro_fdie3_act (Ent)
{
	QCPP_VM ();
	// void() ad_pyro_fdie3 =[ $fdeath3, ad_pyro_fdie4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_pyro.qc:340
void ad_pyro_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pyro_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// ad_pyro_soundreset();
	qc::ad_pyro_soundreset (game::self ());
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::enforcer_death1_wav, 1.0f, qk::ATTN_NORM);
		// if (random() > 0.5) ad_pyro_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_pyro_die1);
			// };
			return;
		}
		// else ad_pyro_fdie1 ();
		game::playFrame (G->ad_pyro_fdie1);
	}
	// };
}

// ad/ad_mon_pyro.qc:357
void ad_monster_pyro ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_pyro);
	float t0;
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_PYRO)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (qk::VR_HUM_V_PYRO) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.mdl = "progs/mon_pyro.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_pyro_mdl);
	// self.ad_headmdl = "progs/h_pyro.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_pyro_mdl);
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_enforcergun_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// self.ad_gib1skin = 3;
	game::self ().set (&qfields::ad_gib1skin, 3.0f);
	// precache_sound ("enforcer/death1.wav");
	bi::precache_sound (qstr::enforcer_death1_wav);
	// self.ad_pain_sound = "enforcer/pain1.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::enforcer_pain1_wav);
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	game::self ().set (&qfields::ad_pain_sound2, qstr::enforcer_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (E (G->self)->ad_pain_sound2);
	// self.ad_idle_sound = "enforcer/idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::enforcer_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_sight_sound = "enforcer/sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::enforcer_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound ("enforcer/sight2.wav");
	bi::precache_sound (qstr::enforcer_sight2_wav);
	// precache_sound ("enforcer/sight3.wav");
	bi::precache_sound (qstr::enforcer_sight3_wav);
	// precache_sound ("enforcer/sight4.wav");
	bi::precache_sound (qstr::enforcer_sight4_wav);
	// self.noise3 = "enforcer/pyro_flameon.wav";
	game::self ().set (&qfields::noise3, qstr::enforcer_pyro_flameon_wav);
	// self.noise4 = "enforcer/pyro_flameoff.wav";
	game::self ().set (&qfields::noise4, qstr::enforcer_pyro_flameoff_wav);
	// precache_sound (self.noise3);
	bi::precache_sound (E (G->self)->noise3);
	// precache_sound (self.noise4);
	bi::precache_sound (E (G->self)->noise4);
	// precache_model (ad_SBURST_FLAME);  // Flame on
	bi::precache_model (Str (G->ad_SBURST_FLAME));
	// precache_model (ad_SBURST_SMOKE);  // Underwater
	bi::precache_model (Str (G->ad_SBURST_SMOKE));
	// precache_model (ad_SBURST_FLAMEDP); // DP Collision
	bi::precache_model (Str (G->ad_SBURST_FLAMEDP));
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	// if (self.health < 1) self.health = 100;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 100.0f);
	}
	// self.ad_gibhealth = -35;
	game::self ().set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.yaw_speed = 35;    // Can turn really fast
	game::self ().set (&qfields::yaw_speed, 35.0f);
	// self.ad_pain_flinch = 100;    // extremely high pain tolerance
	game::self ().set (&qfields::ad_pain_flinch, 100.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, 1.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy feet
	game::self ().set (&qfields::ad_steptype, qk::ad_FS_TYPEHEAVY);
	// self.ad_attack_offset = '24 8.5 16'; // End of Gun
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (24.0f, 8.5f, 16.0f));
	// if (self.ammo_nails < 0) self.ammo_nails = 0;
	if (E (G->self)->ammo_nails < 0.0f)
	{
		game::self ().set (&qfields::ammo_nails, 0.0f);
		// else if (self.ammo_nails == 0) self.ammo_nails = 5;
	}
	else if (E (G->self)->ammo_nails == 0.0f)
	{
		game::self ().set (&qfields::ammo_nails, 5.0f);
	}
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI (E (G->self)->ad_exactskin))
	{
		game::self ().set (&qfields::ad_randomskin, 4.0f);
	}
	// self.ad_poisonous = ad_FALSE;    // Use Fumigator instead
	game::self ().set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was toasted by a Pyro\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_toasted_by_a_pyro_nl);
	// self.ad_resist_shells = 0; self.ad_resist_nails = 0.5;
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	game::self ().set (&qfields::ad_resist_nails, 0.5f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_PyroCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_PyroCheckAttack);
	// self.ad_th_stand = ad_pyro_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_pyro_stand1);
	// self.ad_th_walk = ad_pyro_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_pyro_walk1);
	// self.ad_th_run = ad_pyro_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_pyro_run1);
	// self.ad_th_pain = ad_pyro_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_pyro_pain);
	// self.ad_th_die = ad_pyro_die;
	game::self ().set (&qfields::ad_th_die, G->ad_pyro_die);
	// self.ad_th_melee = ad_pyro_atk1;
	game::self ().set (&qfields::ad_th_melee, G->ad_pyro_atk1);
	// self.ad_th_missile = ad_pyro_atk1;  // For monster_turret function
	game::self ().set (&qfields::ad_th_missile, G->ad_pyro_atk1);
	// self.ad_classtype = ad_CT_MONPYRO;
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MONPYRO);
	// self.ad_classgroup = ad_CG_ENFORCER;
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_pyro.qc:432
void ad_monster_fumigator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_fumigator);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_FUMIGATOR)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (qk::VR_HUM_V_FUMIGATOR) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.mdl = "progs/mon_fumigator.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_fumigator_mdl);
	// self.ad_headmdl = "progs/h_pyro.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_pyro_mdl);
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_enforcergun_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	game::self ().set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_WOOD);
	// self.ad_gib1skin = 4;
	game::self ().set (&qfields::ad_gib1skin, 4.0f);
	// precache_sound ("enforcer/death1.wav");
	bi::precache_sound (qstr::enforcer_death1_wav);
	// self.ad_pain_sound = "enforcer/pain1.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::enforcer_pain1_wav);
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	game::self ().set (&qfields::ad_pain_sound2, qstr::enforcer_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (E (G->self)->ad_pain_sound2);
	// self.ad_idle_sound = "enforcer/idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::enforcer_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_sight_sound = "enforcer/sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::enforcer_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound ("enforcer/sight2.wav");
	bi::precache_sound (qstr::enforcer_sight2_wav);
	// precache_sound ("enforcer/sight3.wav");
	bi::precache_sound (qstr::enforcer_sight3_wav);
	// precache_sound ("enforcer/sight4.wav");
	bi::precache_sound (qstr::enforcer_sight4_wav);
	// self.noise3 = "enforcer/fum_poisonon.wav";
	game::self ().set (&qfields::noise3, qstr::enforcer_fum_poisonon_wav);
	// self.noise4 = "enforcer/fum_poisonoff.wav";
	game::self ().set (&qfields::noise4, qstr::enforcer_fum_poisonoff_wav);
	// precache_sound (self.noise3);
	bi::precache_sound (E (G->self)->noise3);
	// precache_sound (self.noise4);
	bi::precache_sound (E (G->self)->noise4);
	// precache_model (ad_SBURST_POISON);  // Poison on
	bi::precache_model (Str (G->ad_SBURST_POISON));
	// precache_model (ad_SBURST_POISONDP); // DP Collision
	bi::precache_model (Str (G->ad_SBURST_POISONDP));
	// ad_precache_poisongibs();    // precache gibs
	qc::ad_precache_poisongibs ();
	// self.ad_gibtype = ad_GIBTYPE_POISON;  // Poison gibs!
	game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
	// self.ad_poisonous = ad_TRUE;    // Oh yeah! Always!
	game::self ().set (&qfields::ad_poisonous, 1.0f);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	// if (self.health < 1) self.health = 100;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 100.0f);
	}
	// self.ad_gibhealth = -35;
	game::self ().set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.yaw_speed = 35;    // Can turn really fast
	game::self ().set (&qfields::yaw_speed, 35.0f);
	// self.ad_pain_flinch = 100;    // extremely high pain tolerance
	game::self ().set (&qfields::ad_pain_flinch, 100.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, 1.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy feet
	game::self ().set (&qfields::ad_steptype, qk::ad_FS_TYPEHEAVY);
	// self.ad_attack_offset = '24 8.5 16'; // End of Gun
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (24.0f, 8.5f, 16.0f));
	// self.ammo_shells = 4;    // drops armor shards instead
	game::self ().set (&qfields::ammo_shells, 4.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	game::self ().set (&qfields::ad_no_liquiddmg, 1.0f);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI (E (G->self)->ad_exactskin))
	{
		game::self ().set (&qfields::ad_randomskin, 4.0f);
	}
	// self.ad_deathstring = " was choked by a Fumigator\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_choked_by_a_fumigator_nl);
	// self.ad_resist_shells = 0; self.ad_resist_nails = 0.5;
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	game::self ().set (&qfields::ad_resist_nails, 0.5f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	game::self ().set (&qfields::ad_reflectnails, 1.0f);
	// self.ad_th_checkattack = ad_PyroCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_PyroCheckAttack);
	// self.ad_th_stand = ad_pyro_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_pyro_stand1);
	// self.ad_th_walk = ad_pyro_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_pyro_walk1);
	// self.ad_th_run = ad_pyro_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_pyro_run1);
	// self.ad_th_pain = ad_pyro_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_pyro_pain);
	// self.ad_th_die = ad_pyro_die;
	game::self ().set (&qfields::ad_th_die, G->ad_pyro_die);
	// self.ad_th_melee = ad_pyro_atk1;
	game::self ().set (&qfields::ad_th_melee, G->ad_pyro_atk1);
	// self.ad_th_missile = ad_pyro_atk1;  // For monster_turret function
	game::self ().set (&qfields::ad_th_missile, G->ad_pyro_atk1);
	// self.ad_classtype = ad_CT_MONFUMIGATOR;
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MONFUMIGATOR);
	// self.ad_classgroup = ad_CG_ENFORCER;
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_pyro[] = {
	// ad/ad_mon_pyro.qc:47
	{fnum::ad_pyro_stand1, 0, fnum::ad_pyro_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_pyro_stand2, 1, fnum::ad_pyro_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_pyro_stand3, 2, fnum::ad_pyro_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_pyro_stand4, 3, fnum::ad_pyro_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_pyro_stand5, 4, fnum::ad_pyro_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_pyro_stand6, 5, fnum::ad_pyro_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_pyro_stand7, 6, fnum::ad_pyro_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7

	// ad/ad_mon_pyro.qc:56
	{fnum::ad_pyro_walk1, 7, fnum::ad_pyro_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (2.0f); }}, // $walk1
	{fnum::ad_pyro_walk2, 8, fnum::ad_pyro_walk3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (4.0f); }}, // $walk2
	{fnum::ad_pyro_walk3, 9, fnum::ad_pyro_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_pyro_walk4, 10, fnum::ad_pyro_walk5, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk4
	{fnum::ad_pyro_walk5, 11, fnum::ad_pyro_walk6, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk5
	{fnum::ad_pyro_walk6, 12, fnum::ad_pyro_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_pyro_walk7, 13, fnum::ad_pyro_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_pyro_walk8, 14, fnum::ad_pyro_walk9, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk8
	{fnum::ad_pyro_walk9, 15, fnum::ad_pyro_walk10, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk9
	{fnum::ad_pyro_walk10, 16, fnum::ad_pyro_walk11, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_pyro_walk11, 17, fnum::ad_pyro_walk12, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk11
	{fnum::ad_pyro_walk12, 18, fnum::ad_pyro_walk13, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk12
	{fnum::ad_pyro_walk13, 19, fnum::ad_pyro_walk14, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk13
	{fnum::ad_pyro_walk14, 20, fnum::ad_pyro_walk15, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk14
	{fnum::ad_pyro_walk15, 21, fnum::ad_pyro_walk16, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk15
	{fnum::ad_pyro_walk16, 22, fnum::ad_pyro_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk16

	// ad/ad_mon_pyro.qc:75
	{fnum::ad_pyro_run1, 23, fnum::ad_pyro_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (27.0f); }}, // $run1
	{fnum::ad_pyro_run2, 24, fnum::ad_pyro_run3, [] (Ent) { qc::ad_ai_run (21.0f); }}, // $run2
	{fnum::ad_pyro_run3, 25, fnum::ad_pyro_run4, [] (Ent) { qc::ad_ai_run (10.5f); }}, // $run3
	{fnum::ad_pyro_run4, 26, fnum::ad_pyro_run5, [] (Ent) { qc::ad_ai_run (18.0f); }}, // $run4
	{fnum::ad_pyro_run5, 27, fnum::ad_pyro_run6, [] (Ent) { qc::ad_ai_run (21.0f); }}, // $run5
	{fnum::ad_pyro_run6, 28, fnum::ad_pyro_run7, [] (Ent) { qc::ad_ai_run (21.0f); }}, // $run6
	{fnum::ad_pyro_run7, 29, fnum::ad_pyro_run8, [] (Ent) { qc::ad_ai_run (10.5f); }}, // $run7
	{fnum::ad_pyro_run8, 30, fnum::ad_pyro_run1, [] (Ent) { qc::ad_ai_run (16.5f); }}, // $run8

	// ad/ad_mon_pyro.qc:237
	{fnum::ad_pyro_atk1, 31, fnum::ad_pyro_atk2, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack1
	{fnum::ad_pyro_atk2, 33, fnum::ad_pyro_atk3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack3
	{fnum::ad_pyro_atk3, 35, fnum::ad_pyro_atk4, ad_pyro_atk3_act}, // $attack5
	{fnum::ad_pyro_atk4, 35, fnum::ad_pyro_atk5, ad_pyro_atk4_act}, // $attack5
	{fnum::ad_pyro_atk5, 40, fnum::ad_pyro_run1, ad_pyro_atk5_act}, // $attack10

	// ad/ad_mon_pyro.qc:256
	{fnum::ad_pyro_paina1, 66, fnum::ad_pyro_paina2}, // $paina1
	{fnum::ad_pyro_paina2, 67, fnum::ad_pyro_paina3}, // $paina2
	{fnum::ad_pyro_paina3, 68, fnum::ad_pyro_paina4}, // $paina3
	{fnum::ad_pyro_paina4, 69, fnum::ad_pyro_run1}, // $paina4

	// ad/ad_mon_pyro.qc:262
	{fnum::ad_pyro_painb1, 70, fnum::ad_pyro_painb2}, // $painb1
	{fnum::ad_pyro_painb2, 71, fnum::ad_pyro_painb3}, // $painb2
	{fnum::ad_pyro_painb3, 72, fnum::ad_pyro_painb4}, // $painb3
	{fnum::ad_pyro_painb4, 73, fnum::ad_pyro_painb5}, // $painb4
	{fnum::ad_pyro_painb5, 74, fnum::ad_pyro_run1}, // $painb5

	// ad/ad_mon_pyro.qc:269
	{fnum::ad_pyro_painc1, 75, fnum::ad_pyro_painc2}, // $painc1
	{fnum::ad_pyro_painc2, 76, fnum::ad_pyro_painc3}, // $painc2
	{fnum::ad_pyro_painc3, 77, fnum::ad_pyro_painc4}, // $painc3
	{fnum::ad_pyro_painc4, 78, fnum::ad_pyro_painc5}, // $painc4
	{fnum::ad_pyro_painc5, 79, fnum::ad_pyro_painc6}, // $painc5
	{fnum::ad_pyro_painc6, 80, fnum::ad_pyro_painc7}, // $painc6
	{fnum::ad_pyro_painc7, 81, fnum::ad_pyro_painc8}, // $painc7
	{fnum::ad_pyro_painc8, 82, fnum::ad_pyro_run1}, // $painc8

	// ad/ad_mon_pyro.qc:308
	{fnum::ad_pyro_die1, 41, fnum::ad_pyro_die2}, // $death1
	{fnum::ad_pyro_die2, 42, fnum::ad_pyro_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_pyro_die3, 43, fnum::ad_pyro_die4, ad_pyro_die3_act}, // $death3
	{fnum::ad_pyro_die4, 44, fnum::ad_pyro_die5, [] (Ent self) { qc::ad_ai_forward (self, 14.0f); }}, // $death4
	{fnum::ad_pyro_die5, 45, fnum::ad_pyro_die6, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $death5
	{fnum::ad_pyro_die6, 46, fnum::ad_pyro_die7}, // $death6
	{fnum::ad_pyro_die7, 47, fnum::ad_pyro_die8}, // $death7
	{fnum::ad_pyro_die8, 48, fnum::ad_pyro_die9}, // $death8
	{fnum::ad_pyro_die9, 49, fnum::ad_pyro_die10, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $death9
	{fnum::ad_pyro_die10, 50, fnum::ad_pyro_die11, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $death10
	{fnum::ad_pyro_die11, 51, fnum::ad_pyro_die12, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $death11
	{fnum::ad_pyro_die12, 52, fnum::ad_pyro_die13, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $death12
	{fnum::ad_pyro_die13, 53, fnum::ad_pyro_die14, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death13
	{fnum::ad_pyro_die14, 54, fnum::ad_pyro_die14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death14

	// ad/ad_mon_pyro.qc:325
	{fnum::ad_pyro_fdie1, 55, fnum::ad_pyro_fdie2}, // $fdeath1
	{fnum::ad_pyro_fdie2, 56, fnum::ad_pyro_fdie3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $fdeath2
	{fnum::ad_pyro_fdie3, 57, fnum::ad_pyro_fdie4, ad_pyro_fdie3_act}, // $fdeath3
	{fnum::ad_pyro_fdie4, 58, fnum::ad_pyro_fdie5}, // $fdeath4
	{fnum::ad_pyro_fdie5, 59, fnum::ad_pyro_fdie6}, // $fdeath5
	{fnum::ad_pyro_fdie6, 60, fnum::ad_pyro_fdie7}, // $fdeath6
	{fnum::ad_pyro_fdie7, 61, fnum::ad_pyro_fdie8}, // $fdeath7
	{fnum::ad_pyro_fdie8, 62, fnum::ad_pyro_fdie9}, // $fdeath8
	{fnum::ad_pyro_fdie9, 63, fnum::ad_pyro_fdie10}, // $fdeath9
	{fnum::ad_pyro_fdie10, 64, fnum::ad_pyro_fdie11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $fdeath10
	{fnum::ad_pyro_fdie11, 65, fnum::ad_pyro_fdie11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $fdeath11
};
// clang-format on
extern const game::FrameTable ad_mon_pyro_frames {frames_ad_mon_pyro, (int)Q_COUNTOF (frames_ad_mon_pyro)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_pyro_soundreset ()
{
	float* const qg = qcvm->globals;
	qc::ad_pyro_soundreset (game::self ());
	QCPP_DONEG ();
}
void ad_pyroflame_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_pyroflame_touch ();
	QCPP_DONEG ();
}
void ad_pyroflame_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_pyroflame_think (game::self ());
	QCPP_DONEG ();
}
void ad_pyroflame_spawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_pyroflame_spawn (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_pyro_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_pyro_fire (game::self ());
	QCPP_DONEG ();
}
void ad_pyro_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_pyro_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_pyro_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_pyro_die ();
	QCPP_DONEG ();
}
void ad_monster_pyro ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_pyro ();
	QCPP_DONEG ();
}
void ad_monster_fumigator ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_fumigator ();
	QCPP_DONEG ();
}
} // namespace qct
