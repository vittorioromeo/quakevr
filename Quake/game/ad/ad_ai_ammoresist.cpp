// ad_ai_ammoresist.cpp -- the game code of QuakeC's ad/ad_ai_ammoresist.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_ai_ammoresist.h"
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
constexpr int ad_pain_finished = 3035;
constexpr int ad_lightning_timer = 3625;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_Resist_Damage = 10139;
constexpr int ad_Resist_CheckRange = 10140;
constexpr int ad_Resist_Save = 10141;
constexpr int ad_Resist_ChangeType = 10142;
constexpr int ad_Resist_Axe = 10143;
constexpr int ad_Resist_Shells = 10144;
constexpr int ad_Resist_Nails = 10145;
constexpr int ad_Resist_Rockets = 10146;
constexpr int ad_Resist_Lightning = 10147;
constexpr int ad_Resist_Plasma = 10148;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm c {67600}; // " C="
constexpr game::StrImm dot_dot_dot_dot_dot_dot {67596}; // "............."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm n {67598}; // " N="
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm r {67599}; // " R="
constexpr game::StrImm s {67597}; // " S="
constexpr game::StrImm vr_ad_resistance {51137}; // "vr_ad_resistance"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_ammoresist.qc:11
float ad_Resist_Damage (Ent ad_targ, float ad_resist_type, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Resist_Damage);
	float ad_ret_damage = F (77219); // (read before written on a path: the VM's slot)
	float t0;
	// if (!VR_AD_FeatureScope(cvar("vr_ad_resistance"))) return ad_damage;
	t0 = qc::VR_AD_FeatureScope (bi::cvar (qstr::vr_ad_resistance));
	if (!QI (t0))
	{
		return ad_damage;
	}
	// if (ad_resist_type == ad_IT_SHELLS) ad_ret_damage = ad_damage * (1 - ad_targ.ad_resist_shells);
	if (ad_resist_type == G->QVR_VRBITS0_MAINHAND_RELOADING_)
	{
		ad_ret_damage = ad_damage * (1.0f - E (ad_targ)->ad_resist_shells);
		// return ad_ret_damage;
		return ad_ret_damage;
	}
	// else if (ad_resist_type == ad_IT_NAILS) ad_ret_damage = ad_damage * (1 - ad_targ.ad_resist_nails);
	if (ad_resist_type == G->FL_ONGROUND_)
	{
		ad_ret_damage = ad_damage * (1.0f - E (ad_targ)->ad_resist_nails);
		// return ad_ret_damage;
		return ad_ret_damage;
	}
	// else if (ad_resist_type == ad_IT_ROCKETS) ad_ret_damage = ad_damage * (1 - ad_targ.ad_resist_rockets);
	if (ad_resist_type == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		ad_ret_damage = ad_damage * (1.0f - E (ad_targ)->ad_resist_rockets);
		// return ad_ret_damage;
		return ad_ret_damage;
	}
	// else if (ad_resist_type == ad_IT_CELLS) ad_ret_damage = ad_damage * (1 - ad_targ.ad_resist_cells);
	if (ad_resist_type == G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_)
	{
		ad_ret_damage = ad_damage * (1.0f - E (ad_targ)->ad_resist_cells);
	}
	// return ad_ret_damage;
	return ad_ret_damage;
}

// ad/ad_ai_ammoresist.qc:27
void ad_Resist_CheckRange (Ent ad_targ)
{
	const FnFrame frame (fnum::ad_Resist_CheckRange);
	// if (ad_targ.ad_resist_shells < -1) ad_targ.ad_resist_shells = -1;
	if (E (ad_targ)->ad_resist_shells < -1.0f)
	{
		ad_targ.set (&qfields::ad_resist_shells, -1.0f);
		// else if (ad_targ.ad_resist_shells > 1) ad_targ.ad_resist_shells = 1;
	}
	else if (E (ad_targ)->ad_resist_shells > 1.0f)
	{
		ad_targ.set (&qfields::ad_resist_shells, 1.0f);
	}
	// if (ad_targ.ad_resist_nails < -1) ad_targ.ad_resist_nails = -1;
	if (E (ad_targ)->ad_resist_nails < -1.0f)
	{
		ad_targ.set (&qfields::ad_resist_nails, -1.0f);
		// else if (ad_targ.ad_resist_nails > 1) ad_targ.ad_resist_nails = 1;
	}
	else if (E (ad_targ)->ad_resist_nails > 1.0f)
	{
		ad_targ.set (&qfields::ad_resist_nails, 1.0f);
	}
	// if (ad_targ.ad_resist_rockets < -1) ad_targ.ad_resist_rockets = -1;
	if (E (ad_targ)->ad_resist_rockets < -1.0f)
	{
		ad_targ.set (&qfields::ad_resist_rockets, -1.0f);
		// else if (ad_targ.ad_resist_rockets > 1) ad_targ.ad_resist_rockets = 1;
	}
	else if (E (ad_targ)->ad_resist_rockets > 1.0f)
	{
		ad_targ.set (&qfields::ad_resist_rockets, 1.0f);
	}
	// if (ad_targ.ad_resist_cells < -1) ad_targ.ad_resist_cells = -1;
	if (E (ad_targ)->ad_resist_cells < -1.0f)
	{
		ad_targ.set (&qfields::ad_resist_cells, -1.0f);
		// };
		return;
	}
	// else if (ad_targ.ad_resist_cells > 1) ad_targ.ad_resist_cells = 1;
	if (E (ad_targ)->ad_resist_cells > 1.0f)
	{
		ad_targ.set (&qfields::ad_resist_cells, 1.0f);
	}
	// };
}

// ad/ad_ai_ammoresist.qc:44
void ad_Resist_Save (Ent ad_targ)
{
	const FnFrame frame (fnum::ad_Resist_Save);
	// ad_targ.ammo_shells = ad_targ.ad_resist_shells;
	ad_targ.set (&qfields::ammo_shells, E (ad_targ)->ad_resist_shells);
	// ad_targ.ammo_nails = ad_targ.ad_resist_nails;
	ad_targ.set (&qfields::ammo_nails, E (ad_targ)->ad_resist_nails);
	// ad_targ.ammo_rockets = ad_targ.ad_resist_rockets;
	ad_targ.set (&qfields::ammo_rockets, E (ad_targ)->ad_resist_rockets);
	// ad_targ.ammo_cells = ad_targ.ad_resist_cells;
	ad_targ.set (&qfields::ammo_cells, E (ad_targ)->ad_resist_cells);
	// };
}

// ad/ad_ai_ammoresist.qc:58
void ad_Resist_ChangeType (Ent ad_targ, float ad_artype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Resist_ChangeType);
	// if (ad_artype == ad_TRUE) {
	if (ad_artype == G->TRUE_)
	{
		// ad_targ.ad_resist_shells = ad_targ.ad_resist_nails = 1;
		ad_targ.set (&qfields::ad_resist_nails, 1.0f);
		ad_targ.set (&qfields::ad_resist_shells, 1.0f);
		// ad_targ.ad_resist_rockets = ad_targ.ad_resist_cells = 1;
		ad_targ.set (&qfields::ad_resist_cells, 1.0f);
		ad_targ.set (&qfields::ad_resist_rockets, 1.0f);
		// ad_targ.ad_pain_finished = ad_LARGE_TIMER;
		ad_targ.set (&qfields::ad_pain_finished, G->ad_LARGE_TIMER);
		// else {
		// ad_targ.ad_resist_shells = ad_targ.ammo_shells;
	}
	else
	{
		ad_targ.set (&qfields::ad_resist_shells, E (ad_targ)->ammo_shells);
		// ad_targ.ad_resist_nails = ad_targ.ammo_nails;
		ad_targ.set (&qfields::ad_resist_nails, E (ad_targ)->ammo_nails);
		// ad_targ.ad_resist_rockets = ad_targ.ammo_rockets;
		ad_targ.set (&qfields::ad_resist_rockets, E (ad_targ)->ammo_rockets);
		// ad_targ.ad_resist_cells = ad_targ.ammo_cells;
		ad_targ.set (&qfields::ad_resist_cells, E (ad_targ)->ammo_cells);
		// ad_targ.ad_pain_finished = time + 1;
		ad_targ.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// dprint("\b[AMMO RESIST]\b");
	}
	// dprint(" S="); dprint(ftos(ad_targ.ad_resist_shells));
	// dprint(" N="); dprint(ftos(ad_targ.ad_resist_nails));
	// dprint(" R="); dprint(ftos(ad_targ.ad_resist_rockets));
	// dprint(" C="); dprint(ftos(ad_targ.ad_resist_cells));
	// dprint("\n");
	game::dprint (qstr::dot_dot_dot_dot_dot_dot,
	              qstr::s,
	              E (ad_targ)->ad_resist_shells,
	              qstr::n,
	              E (ad_targ)->ad_resist_nails,
	              qstr::r,
	              E (ad_targ)->ad_resist_rockets,
	              qstr::c,
	              E (ad_targ)->ad_resist_cells,
	              qstr::nl);
	// };
}

// ad/ad_ai_ammoresist.qc:83
void ad_Resist_Axe (Ent ad_targ, glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Resist_Axe);
	float t0;
	// if (!VR_AD_FeatureScope(cvar("vr_ad_resistance"))) return;
	t0 = qc::VR_AD_FeatureScope (bi::cvar (qstr::vr_ad_resistance));
	if (!QI (t0))
	{
		return;
	}
	// sound (ad_targ, ad_CHAN_WEAPON, ad_SOUND_AXE_STONE, 1, ad_ATTN_NORM);
	qc::sound (ad_targ, G->TRUE_, game::Str (G->ad_SOUND_AXE_STONE), 1.0f, G->TRUE_);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// if (random() < 0.5) WriteByte (ad_MSG_BROADCAST, ad_TE_SPIKE);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::WriteByte (to::everyoneLossy (), G->cVR_OffHand);
		// else WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	}
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	// if (random() < 0.5) ad_SpawnProjectileSmoke(ad_org, 200, 50, 150);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::ad_SpawnProjectileSmoke (ad_org, 200.0f, 50.0f, 150.0f);
	}
	// };
}

// ad/ad_ai_ammoresist.qc:100
void ad_Resist_Shells (Ent ad_targ, glm::vec3 ad_org, glm::vec3 ad_vel, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Resist_Shells);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (!VR_AD_FeatureScope(cvar("vr_ad_resistance"))) return;
	t0 = qc::VR_AD_FeatureScope (bi::cvar (qstr::vr_ad_resistance));
	if (!QI (t0))
	{
		return;
	}
	// if (ad_targ.health > 0 && ad_targ.ad_pain_finished < time) {
	t0 = E (ad_targ)->health > 0.0f;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_pain_finished < G->time;
	}
	if (t0 && t1)
	{
		// ad_targ.ad_pain_finished = time + 0.3 + random();
		t0 = G->time + 0.300000012f;
		t0 = t0 + qbi::random ();
		ad_targ.set (&qfields::ad_pain_finished, t0);
		// sound (ad_targ, ad_CHAN_VOICE, ad_targ.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (ad_targ, G->VR_ATT_DAGGER_, E (ad_targ)->ad_pain_sound, 1.0f, G->TRUE_);
	}
	// if (ad_targ.ad_resist_shells < 1) {
	if (E (ad_targ)->ad_resist_shells < 1.0f)
	{
		// ad_SpawnBlood (ad_targ, ad_org, ad_vel*0.2, rint(ad_DAMAGE_SHELL*ad_targ.ad_resist_shells));
		v0 = ad_vel * 0.200000003f;
		qc::ad_SpawnBlood (ad_targ, ad_org, v0, qbi::rint (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ * E (ad_targ)->ad_resist_shells));
	}
	// if (random() < 0.3) {
	t0 = qbi::random () < 0.300000012f;
	if (QI (t0))
	{
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// if (random() < 0.5) WriteByte (ad_MSG_BROADCAST, ad_TE_SPIKE);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::WriteByte (to::everyoneLossy (), G->cVR_OffHand);
			// else WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
		}
		else
		{
			qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
			// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
		}
		qc::WriteCoord (to::everyoneLossy (), ad_org.x);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
		qc::WriteCoord (to::everyoneLossy (), ad_org.y);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
		qc::WriteCoord (to::everyoneLossy (), ad_org.z);
		// if (random() < 0.5) ad_SpawnProjectileSmoke(ad_org, 200, 50, 150);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::ad_SpawnProjectileSmoke (ad_org, 200.0f, 50.0f, 150.0f);
		}
		// };
	}
}

// ad/ad_ai_ammoresist.qc:125
void ad_Resist_Nails (Ent ad_targ, glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Resist_Nails);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!VR_AD_FeatureScope(cvar("vr_ad_resistance"))) return;
	t0 = qc::VR_AD_FeatureScope (bi::cvar (qstr::vr_ad_resistance));
	if (!QI (t0))
	{
		return;
	}
	// if (ad_targ.health > 0 && ad_targ.ad_pain_finished < time && ad_targ.ad_resist_nails < 1) {
	t0 = E (ad_targ)->health > 0.0f;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_pain_finished < G->time;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_resist_nails < 1.0f;
	}
	if (t0 && t1)
	{
		// ad_targ.ad_pain_finished = time + 0.3 + random();
		t0 = G->time + 0.300000012f;
		t0 = t0 + qbi::random ();
		ad_targ.set (&qfields::ad_pain_finished, t0);
		// sound (ad_targ, ad_CHAN_VOICE, ad_targ.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (ad_targ, G->VR_ATT_DAGGER_, E (ad_targ)->ad_pain_sound, 1.0f, G->TRUE_);
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// if (random() < 0.5) WriteByte (ad_MSG_BROADCAST, ad_TE_SPIKE);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::WriteByte (to::everyoneLossy (), G->cVR_OffHand);
		// else WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	}
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	// if (random() < 0.5) ad_SpawnProjectileSmoke(ad_org, 200, 50, 150);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::ad_SpawnProjectileSmoke (ad_org, 200.0f, 50.0f, 150.0f);
	}
	// };
}

// ad/ad_ai_ammoresist.qc:143
void ad_Resist_Rockets (Ent ad_targ, glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Resist_Rockets);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!VR_AD_FeatureScope(cvar("vr_ad_resistance"))) return;
	t0 = qc::VR_AD_FeatureScope (bi::cvar (qstr::vr_ad_resistance));
	if (!QI (t0))
	{
		return;
	}
	// if (ad_targ.health > 0 && ad_targ.ad_pain_finished < time && ad_targ.ad_resist_rockets < 1) {
	t0 = E (ad_targ)->health > 0.0f;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_pain_finished < G->time;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_resist_rockets < 1.0f;
	}
	if (t0 && t1)
	{
		// ad_targ.ad_pain_finished = time + 0.3 + random();
		t0 = G->time + 0.300000012f;
		t0 = t0 + qbi::random ();
		ad_targ.set (&qfields::ad_pain_finished, t0);
		// sound (ad_targ, ad_CHAN_VOICE, ad_targ.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (ad_targ, G->VR_ATT_DAGGER_, E (ad_targ)->ad_pain_sound, 1.0f, G->TRUE_);
	}
	// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE,ad_org,ad_SOUND_RESIST_ROCKET);
	qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, ad_org, game::Str (G->ad_SOUND_RESIST_ROCKET));
	// ad_SpawnProjectileSmoke(ad_org, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke (ad_org, 200.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(ad_org, 200, 50, 250);
	qc::ad_SpawnProjectileSmoke (ad_org, 200.0f, 50.0f, 250.0f);
	// ad_SpawnProjectileSmoke(ad_org, 300, 50, 150);
	qc::ad_SpawnProjectileSmoke (ad_org, 300.0f, 50.0f, 150.0f);
	// if (ad_targ.ad_resist_rockets < 1) {
	if (E (ad_targ)->ad_resist_rockets < 1.0f)
	{
		// ad_SpawnProjectileMeat(ad_targ, ad_org, 200, 50, 150);
		qc::ad_SpawnProjectileMeat (ad_targ, ad_org, 200.0f, 50.0f, 150.0f);
		// ad_SpawnProjectileMeat(ad_targ, ad_org, 300, 50, 150);
		qc::ad_SpawnProjectileMeat (ad_targ, ad_org, 300.0f, 50.0f, 150.0f);
	}
	// };
}

// ad/ad_ai_ammoresist.qc:163
void ad_Resist_Lightning (Ent self, Ent ad_targ, glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Resist_Lightning);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!VR_AD_FeatureScope(cvar("vr_ad_resistance"))) return;
	t0 = qc::VR_AD_FeatureScope (bi::cvar (qstr::vr_ad_resistance));
	if (!QI (t0))
	{
		return;
	}
	// if (ad_targ.health > 0 && ad_targ.ad_pain_finished < time && ad_targ.ad_resist_cells < 1) {
	t0 = E (ad_targ)->health > 0.0f;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_pain_finished < G->time;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_resist_cells < 1.0f;
	}
	if (t0 && t1)
	{
		// ad_targ.ad_pain_finished = time + 0.3 + random();
		t0 = G->time + 0.300000012f;
		t0 = t0 + qbi::random ();
		t1 = QF (QCPP_ADDRESS (ad_targ, fld::ad_pain_finished, 469938));
		QCPP_STOREP (QI (t1), QI (t0));
		// sound (ad_targ, ad_CHAN_VOICE, ad_targ.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (ad_targ, G->VR_ATT_DAGGER_, E (ad_targ)->ad_pain_sound, 1.0f, G->TRUE_);
	}
	// if (self.ad_lightning_timer < time) {
	if (self->ad_lightning_timer < G->time)
	{
		// self.ad_lightning_timer = time + 0.3;
		t1 = QF (QCPP_ADDRESS (self, fld::ad_lightning_timer, 469950));
		QCPP_STOREP (QI (t1), QI (G->time + 0.300000012f));
		// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, ad_org, "");
		qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, ad_org, qstr::empty);
	}
	// ad_SpawnProjectileSmoke(ad_org, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke (ad_org, 200.0f, 50.0f, 150.0f);
	// if (ad_targ.ad_resist_cells < 1 && random() < 0.4)
	if (E (ad_targ)->ad_resist_cells < 1.0f && qbi::random () < 0.400000006f)
	{
		// ad_SpawnProjectileMeat(ad_targ, ad_org, 200, 50, 150);
		qc::ad_SpawnProjectileMeat (ad_targ, ad_org, 200.0f, 50.0f, 150.0f);
	}
	// };
}

// ad/ad_ai_ammoresist.qc:183
void ad_Resist_Plasma (Ent ad_targ, glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Resist_Plasma);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (!VR_AD_FeatureScope(cvar("vr_ad_resistance"))) return;
	t0 = qc::VR_AD_FeatureScope (bi::cvar (qstr::vr_ad_resistance));
	if (!QI (t0))
	{
		return;
	}
	// if (ad_targ.health > 0 && ad_targ.ad_pain_finished < time && ad_targ.ad_resist_cells < 1) {
	t0 = E (ad_targ)->health > 0.0f;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_pain_finished < G->time;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ad_resist_cells < 1.0f;
	}
	if (t0 && t1)
	{
		// ad_targ.ad_pain_finished = time + 0.3 + random();
		t0 = G->time + 0.300000012f;
		t0 = t0 + qbi::random ();
		t1 = QF (QCPP_ADDRESS (ad_targ, fld::ad_pain_finished, 469996));
		QCPP_STOREP (QI (t1), QI (t0));
		// sound (ad_targ, ad_CHAN_VOICE, ad_targ.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (ad_targ, G->VR_ATT_DAGGER_, E (ad_targ)->ad_pain_sound, 1.0f, G->TRUE_);
	}
	// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, ad_org, ad_SOUND_PLASMA_HIT);
	qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, ad_org, game::Str (G->ad_SOUND_PLASMA_HIT));
	// ad_SpawnProjectileSmoke(ad_org, 200, 50, 150);
	qc::ad_SpawnProjectileSmoke (ad_org, 200.0f, 50.0f, 150.0f);
	// ad_SpawnProjectileSmoke(ad_org, 200, 50, 250);
	qc::ad_SpawnProjectileSmoke (ad_org, 200.0f, 50.0f, 250.0f);
	// ad_SpawnProjectileSmoke(ad_org, 300, 50, 150);
	qc::ad_SpawnProjectileSmoke (ad_org, 300.0f, 50.0f, 150.0f);
	// if (ad_targ.ad_resist_cells < 1 && random() < 0.3)
	if (E (ad_targ)->ad_resist_cells < 1.0f && qbi::random () < 0.300000012f)
	{
		// ad_SpawnProjectileMeat(ad_targ,ad_org, 200, 50, 150);
		qc::ad_SpawnProjectileMeat (ad_targ, ad_org, 200.0f, 50.0f, 150.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_Resist_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_Resist_Damage (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void ad_Resist_CheckRange ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_CheckRange (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_Resist_Save ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_Save (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_Resist_ChangeType ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_ChangeType (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_Resist_Axe ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_Axe (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_Resist_Shells ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_Shells (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_Resist_Nails ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_Nails (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_Resist_Rockets ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_Rockets (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_Resist_Lightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_Lightning (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_Resist_Plasma ()
{
	float* const qg = qcvm->globals;
	qc::ad_Resist_Plasma (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
} // namespace qct
