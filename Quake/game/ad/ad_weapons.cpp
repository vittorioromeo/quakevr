// ad_weapons.cpp -- the game code of QuakeC's ad/ad_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_player.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/weapons.h"
#include "vr/vr_shootlights.hpp" // AD support: shootlights (a lamp of a light texture hit)
#include "gview/ad/ad_weapons.h"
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
constexpr int ad_bodyonflr = 3569;
constexpr int ad_attack_finished = 3034;
constexpr int punchangle_x = 25;
constexpr int velocity_z = 18;
constexpr int ad_powerup_sound = 3653;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_forceweaponswitch = 10600;
constexpr int ad_W_FireAxe = 10601;
constexpr int ad_ClearMultiDamage = 10602;
constexpr int ad_ApplyMultiDamage = 10603;
constexpr int ad_AddMultiDamage = 10604;
constexpr int ad_MarkAttack = 10605;
constexpr int ad_TraceAttack = 10606;
constexpr int ad_FireBullets = 10607;
constexpr int ad_W_FireShotgun = 10608;
constexpr int ad_W_FireSuperShotgun = 10609;
constexpr int ad_W_FireSpikes = 10610;
constexpr int ad_W_FireGrenade = 10611;
constexpr int ad_W_FireRocket = 10612;
constexpr int ad_W_FirePlasma = 10613;
constexpr int ad_LightningDamage = 10614;
constexpr int ad_LightningReflection = 10615;
constexpr int ad_PlayerLightningDamage = 10616;
constexpr int ad_W_FireLightning = 10617;
constexpr int ad_W_SetCurrentAmmo = 10618;
constexpr int ad_W_BestWeapon = 10619;
constexpr int ad_W_CheckNoAmmo = 10620;
constexpr int ad_W_Attack = 10621;
constexpr int ad_W_ChangeWeapon = 10622;
constexpr int ad_CycleWeaponCommand = 10623;
constexpr int ad_CycleWeaponReverseCommand = 10624;
constexpr int ad_W_WeaponFrame = 10625;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm nl_system_active_changing_monster_nl {68234}; // "\n....... system active, changing monster\n"
constexpr game::StrImm no_axe_available_nl {68235}; // "No Axe available\n"
constexpr game::StrImm no_grenade_launcher_available_nl {68240}; // "No Grenade Launcher available\n"
constexpr game::StrImm no_lightning_gun_available_nl {68242}; // "No Lightning Gun available\n"
constexpr game::StrImm no_nailgun_available_nl {68238}; // "No Nailgun available\n"
constexpr game::StrImm no_rocket_launcher_available_nl {68241}; // "No Rocket Launcher available\n"
constexpr game::StrImm no_shotgun_available_nl {68236}; // "No Shotgun available\n"
constexpr game::StrImm no_super_nailgun_available_nl {68239}; // "No Super Nailgun available\n"
constexpr game::StrImm no_super_shotgun_available_nl {68237}; // "No Super Shotgun available\n"
constexpr game::StrImm not_enough_ammo_nl {68243}; // "Not enough ammo\n"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_plasma_fire_wav {66913}; // "weapons/plasma_fire.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_sg1_wav {67735}; // "weapons/sg1.wav"
constexpr game::StrImm weapons_sg2_wav {67736}; // "weapons/sg2.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
constexpr game::StrImm weapons_ssg1_wav {67737}; // "weapons/ssg1.wav"
constexpr game::StrImm weapons_ssg2_wav {67738}; // "weapons/ssg2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_weapons.qc:53
void ad_forceweaponswitch (float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_forceweaponswitch);
	const Ent self = game::self ();
	float ad_nextweap;
	// ad_nextweap = ad_W_BestWeapon (self);
	ad_nextweap = qc::ad_W_BestWeapon (G->self);
	// if (self.weapon != ad_nextweap) {
	if (self->weapon != ad_nextweap)
	{
		// self.weapon = ad_nextweap;
		self.set (&qfields::weapon, ad_nextweap);
		// ad_W_SetCurrentAmmo (self);
		qc::ad_W_SetCurrentAmmo (G->self);
	}
	// };
}

// ad/ad_weapons.qc:69
void ad_W_FireAxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireAxe);
	float ad_axedmg = F (77240); // (read before written on a path: the VM's slot)
	float ad_src_dist, ad_dotprod, t3, t4;
	int ad_onflr;
	glm::vec3 ad_source, ad_org, ad_vec;
	// makevectors (self.v_angle);    // Player forward angle
	bi::makevectors (E (G->self)->v_angle);
	// ad_source = self.origin + '0 0 16';  // Move source point up body
	ad_source = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	// if (self.flags & ad_FL_GODMODE && self.flags & ad_FL_NOTARGET) {
	t3 = (float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t4 = t3 != 0.0f;
	if (QI (t4))
	{
		t4 = (float)((int)E (G->self)->flags & (int)G->VR_HANDGUARD_MAIN_);
	}
	if (t3 && t4)
	{
		// traceline (ad_source, ad_source + (v_forward* ad_RANGE_PLAYAXE), ad_FALSE, self);
		bi::traceline (ad_source, ad_source + (G->v_forward * G->VR_ARC_SETTLE_), G->cVR_OffHand, G->self);
		// if (trace_fraction < 1.0) {
		if (G->trace_fraction < 1.0f)
		{
			// if (trace_ent.flags & ad_FL_MONSTER && trace_ent.health > 0) {
			t3 = (float)((int)E (G->trace_ent)->flags & (int)G->FL_MONSTER_);
			t4 = t3 != 0.0f;
			if (QI (t4))
			{
				t4 = E (G->trace_ent)->health > 0.0f;
			}
			if (t3 && t4)
			{
				// dprint("\n\b[DEBUG]\b system active, changing monster\n");
				bi::dprint (qstr::nl_system_active_changing_monster_nl);
				// trace_ent.ad_debuglvl = 1 - trace_ent.ad_debuglvl;
				G->trace_ent.set (&qfields::ad_debuglvl, 1.0f - E (G->trace_ent)->ad_debuglvl);
			}
			// return;
		}
		return;
	}
	// if (self.ad_moditems & ad_IT_UPGRADE_AXE) {
	if ((float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// ad_onflr = find(world, ad_bodyonflr, ad_MON_ONFLR);
		ad_onflr = bi::find (G->world, fld::ad_bodyonflr, Str (G->ad_MON_ONFLR)).ofs ();
		// while (ad_onflr) {
		for (;;)
		{
			frame.loop ();
			if (!ad_onflr)
				break;
			// ad_src_dist = vlen(ad_source - ad_onflr.origin);
			ad_src_dist = qbi::vlen (ad_source - E (ad_onflr)->origin);
			// if (ad_src_dist < ad_RANGE_CHOPAXE) {   // Is the body close to the player?
			if (ad_src_dist < G->QVR_VRBITS0_OFFHAND_RELOADING_)
			{
				// ad_org = ad_onflr.origin - '0 0 16';  // move origin close to floor
				ad_org = E (ad_onflr)->origin - glm::vec3 (0.0f, 0.0f, 16.0f);
				// makevectors (self.v_angle);   // Calculate viewing angle
				bi::makevectors (E (G->self)->v_angle);
				// ad_vec = normalize (ad_org - self.origin);
				ad_vec = qbi::normalize (ad_org - E (G->self)->origin);
				// ad_dotprod = ad_vec * v_forward;
				ad_dotprod = qdot (ad_vec, G->v_forward);
				// if (ad_dotprod > 0.6) {    // Is the body infront of the player
				if (ad_dotprod > 0.600000024f)
				{
					// ad_onflr.origin = ad_org;    // Move gib closer to floor
					Ent (ad_onflr).set (&qfields::origin, ad_org);
					// ad_monster_flrbody_gib(ad_onflr, ad_axedmg*4);
					qc::ad_monster_flrbody_gib (Ent (ad_onflr), ad_axedmg * 4.0f);
					// return;
					return;
				}
				// ad_onflr = find(ad_onflr,ad_bodyonflr, ad_MON_ONFLR);
			}
			ad_onflr = bi::find (Ent (ad_onflr), fld::ad_bodyonflr, Str (G->ad_MON_ONFLR)).ofs ();
		}
		// }
	}
	// traceline (ad_source, ad_source + (v_forward* ad_RANGE_PLAYAXE), ad_FALSE, self);
	bi::traceline (ad_source, ad_source + (G->v_forward * G->VR_ARC_SETTLE_), G->cVR_OffHand, G->self);
	// if (trace_fraction == 1.0) return; // No contact, no hit
	if (G->trace_fraction == 1.0f)
	{
		return;
	}
	// ad_org = trace_endpos - v_forward*4; // Back 4 units to spawn blood
	ad_org = G->trace_endpos - (G->v_forward * 4.0f);
	// if (trace_ent.ad_reflectaxe) ad_Resist_Axe(self, ad_org);
	if (E (G->trace_ent)->ad_reflectaxe != 0.0f)
	{
		qc::ad_Resist_Axe (G->self, ad_org);
		// };
		return;
	}
	// else if (trace_ent.takedamage) {
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// if (self.ad_moditems & ad_IT_UPGRADE_AXE) {
		if ((float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// ad_axedmg = ad_DAMAGE_PLAYAXE2; trace_ent.ad_axhitme = 2; }
			ad_axedmg = G->ad_RND_OFFSET;
			G->trace_ent.set (&qfields::ad_axhitme, 2.0f);
			// else {
			// ad_axedmg = ad_DAMAGE_PLAYAXE1; trace_ent.ad_axhitme = 1; }
		}
		else
		{
			ad_axedmg = G->VR_MELEE_JUMP_;
			G->trace_ent.set (&qfields::ad_axhitme, 1.0f);
			// ad_SpawnBlood (trace_ent, ad_org, '0 0 1', ad_axedmg);
		}
		qc::ad_SpawnBlood (G->trace_ent, ad_org, glm::vec3 (0.0f, 0.0f, 1.0f), ad_axedmg);
		// ad_T_Damage (trace_ent, self, self, ad_axedmg, ad_DAMARMOR);
		qc::ad_T_Damage (G->trace_ent, G->self, G->self, ad_axedmg, G->TRUE_);
		// if (trace_ent.flags & ad_FL_MONSTER) {
		if ((float)((int)E (G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_HEAVY, 1, ad_ATTN_NORM);
			t3 = qbi::random () < 0.5f;
			if (QI (t3))
			{
				qc::sound (G->self, G->TRUE_, Str (G->ad_GIB_SOUND_HEAVY), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_HEAVY2, 1, ad_ATTN_NORM);
				return;
			}
			qc::sound (G->self, G->TRUE_, Str (G->ad_GIB_SOUND_HEAVY2), 1.0f, G->TRUE_);
			// else if (trace_ent.ad_classtype == ad_CT_FUNCBREAK) {
			return;
		}
		if (E (G->trace_ent)->ad_classtype == G->ad_CT_FUNCBREAK)
		{
			// if (trace_ent.style == ad_BTYPE_WOOD)
			if (E (G->trace_ent)->style == G->VR_ATT_DAGGER_)
			{
				// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_WOOD, 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_WOOD), 1.0f, G->TRUE_);
				// else if (trace_ent.style == ad_BTYPE_GLASS)
				return;
			}
			if (E (G->trace_ent)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_GLASS, 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_GLASS), 1.0f, G->TRUE_);
				// else if (trace_ent.style == ad_BTYPE_METAL)
				return;
			}
			if (E (G->trace_ent)->style == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_METAL, 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_METAL), 1.0f, G->TRUE_);
				// else if (trace_ent.style == ad_BTYPE_FLESH)
				return;
			}
			if (E (G->trace_ent)->style == G->QVR_HS_RIGHT_HIP_HOLSTER_)
			{
				// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_FLESH, 1, ad_ATTN_NORM);
				qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_FLESH), 1.0f, G->TRUE_);
				// else
				return;
			}
			// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_STONE, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_STONE), 1.0f, G->TRUE_);
			// else if (trace_ent.ad_classtype == ad_CT_FUNCPUSHABLE) {
			return;
		}
		if (!(E (G->trace_ent)->ad_classtype == G->ad_CT_FUNCPUSHABLE))
		{
			return;
		}
		// if (trace_ent.style == ad_PTYPE_WOOD)
		if (E (G->trace_ent)->style == G->VR_ATT_DAGGER_)
		{
			// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_WOOD, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_WOOD), 1.0f, G->TRUE_);
			// else if (trace_ent.style == ad_PTYPE_GLASS)
			return;
		}
		if (E (G->trace_ent)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_GLASS, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_GLASS), 1.0f, G->TRUE_);
			// else if (trace_ent.style == ad_PTYPE_METAL)
			return;
		}
		if (E (G->trace_ent)->style == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_METAL, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_METAL), 1.0f, G->TRUE_);
			// else
			return;
		}
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_STONE, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_STONE), 1.0f, G->TRUE_);
		// };
		return;
	}
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_STONE, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_STONE), 1.0f, G->TRUE_);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
	qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	// };
}

// ad/ad_weapons.qc:178
void ad_ClearMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClearMultiDamage);
	// ad_multi_ent = world;
	G->ad_multi_ent = G->world;
	// ad_multi_damage = 0;
	G->ad_multi_damage = 0.0f;
	// };
}

// ad/ad_weapons.qc:185
void ad_ApplyMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ApplyMultiDamage);
	float ad_temp_classgroup;
	// if (!ad_multi_ent) return;
	if (!G->ad_multi_ent)
	{
		return;
	}
	// if (ad_multi_ent.ad_resist_shells > 0)
	if (E (G->ad_multi_ent)->ad_resist_shells > 0.0f)
	{
		// ad_multi_damage = ad_Resist_Damage(ad_multi_ent, ad_IT_SHELLS, ad_multi_damage);
		G->ad_multi_damage = qc::ad_Resist_Damage (G->ad_multi_ent, G->QVR_VRBITS0_MAINHAND_RELOADING_, G->ad_multi_damage);
	}
	// ad_temp_classgroup = self.ad_classgroup;
	ad_temp_classgroup = E (G->self)->ad_classgroup;
	// self.ad_classgroup = ad_CG_PROJSHELLS;
	game::self ().set (&qfields::ad_classgroup, G->ad_PARTICLE_STYLE_PENT);
	// ad_T_Damage (ad_multi_ent, self, self, ad_multi_damage, ad_DAMARMOR);
	qc::ad_T_Damage (G->ad_multi_ent, G->self, G->self, G->ad_multi_damage, G->TRUE_);
	// self.ad_classgroup = ad_temp_classgroup;
	game::self ().set (&qfields::ad_classgroup, ad_temp_classgroup);
	// };
}

// ad/ad_weapons.qc:204
void ad_AddMultiDamage (Ent ad_hit, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_AddMultiDamage);
	// if (!ad_hit) return;
	if (!ad_hit)
	{
		return;
	}
	// if (ad_hit != ad_multi_ent) {
	if (ad_hit != G->ad_multi_ent)
	{
		// ad_ApplyMultiDamage ();
		qc::ad_ApplyMultiDamage ();
		// ad_multi_damage = ad_damage;
		G->ad_multi_damage = ad_damage;
		// ad_multi_ent = ad_hit;
		G->ad_multi_ent = ad_hit;
		// };
		return;
	}
	// else ad_multi_damage = ad_multi_damage + ad_damage;
	G->ad_multi_damage = G->ad_multi_damage + ad_damage;
	// };
}

// ad/ad_weapons.qc:217
void ad_MarkAttack (glm::vec3 ad_org, float ad_marker_time)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MarkAttack);
	// ad_newmis = spawn();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.ad_classtype = ad_CT_DEVMARKER;
	G->ad_newmis.set (&qfields::ad_classtype, G->VR_WALLTORCH_KNOCK_SPEED_);
	// ad_newmis.movetype = ad_MOVETYPE_NONE;
	G->ad_newmis.set (&qfields::movetype, 0.0f);
	// ad_newmis.solid = ad_SOLID_NOT;
	G->ad_newmis.set (&qfields::solid, 0.0f);
	// setmodel(ad_newmis, ad_MODEL_IMPACT);
	bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_IMPACT));
	// ad_newmis.skin = rint(random()*7);
	F (OFS_RETURN) = qbi::rint (qbi::random () * 7.0f);
	G->ad_newmis.set (&qfields::skin, F (OFS_RETURN));
	// setorigin(ad_newmis, ad_org);
	bi::setorigin (G->ad_newmis, ad_org);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_newmis.think = ad_SUB_Remove;
	G->ad_newmis.set (&qfields::think, G->ad_SUB_Remove);
	// ad_newmis.nextthink = time + ad_marker_time;
	G->ad_newmis.set (&qfields::nextthink, G->time + ad_marker_time);
	// };
}

// ad/ad_weapons.qc:232
void ad_TraceAttack (float ad_damage, glm::vec3 ad_dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TraceAttack);
	float t3;
	glm::vec3 ad_vel, ad_org, v0;
	// ad_vel = normalize(ad_dir + v_up*ad_crandom() + v_right*ad_crandom());
	F (OFS_RETURN) = qc::ad_crandom ();
	v0 = ad_dir + (G->v_up * F (OFS_RETURN));
	F (OFS_RETURN) = qc::ad_crandom ();
	ad_vel = qbi::normalize (v0 + (G->v_right * F (OFS_RETURN)));
	// ad_vel = ad_vel + 2*trace_plane_normal;
	ad_vel = ad_vel + (2.0f * G->trace_plane_normal);
	// ad_vel = ad_vel * 200;
	ad_vel = ad_vel * 200.0f;
	// ad_org = trace_endpos - ad_dir*4;
	ad_org = G->trace_endpos - (ad_dir * 4.0f);
	// AD support: a lamp of a light texture struck (shootlights, vr_shootlights.cpp)
	if (G->trace_fraction < 1.0f)
		qvr::shootlights::bullet (G->trace_endpos, qbi::normalize (ad_vel), ad_damage, G->trace_ent.ed ());
	// if (!ad_check_skycontent(ad_org)) {
	t3 = qc::ad_check_skycontent (game::self (), ad_org);
	if (!QI (t3))
	{
		// if (trace_ent.takedamage) {
		if (E (G->trace_ent)->takedamage != 0.0f)
		{
			// if (trace_ent.ad_resist_shells > 0)
			if (E (G->trace_ent)->ad_resist_shells > 0.0f)
			{
				// ad_Resist_Shells(trace_ent, ad_org, ad_vel, ad_damage);
				qc::ad_Resist_Shells (G->trace_ent, ad_org, ad_vel, ad_damage);
				// else {
				// if (trace_ent.flags & ad_FL_MONSTER) ad_SpawnBlood (trace_ent, ad_org, ad_vel*0.2, ad_damage*2);
			}
			else if ((float)((int)E (G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				qc::ad_SpawnBlood (G->trace_ent, ad_org, ad_vel * 0.200000003f, ad_damage * 2.0f);
				// else ad_SpawnBlood (trace_ent, ad_org, ad_vel*0.2, ad_damage);
			}
			else
			{
				qc::ad_SpawnBlood (G->trace_ent, ad_org, ad_vel * 0.200000003f, ad_damage);
				// ad_AddMultiDamage (trace_ent, ad_damage);
			}
			qc::ad_AddMultiDamage (G->trace_ent, ad_damage);
			// if (trace_ent.ad_classtype == ad_CT_TARGETDUMMY)
			if (!(E (G->trace_ent)->ad_classtype == G->VR_SLT_GIVEUP_))
			{
				return;
			}
			// ad_MarkAttack(ad_org, trace_ent.wait);
			qc::ad_MarkAttack (ad_org, E (G->trace_ent)->wait);
			// };
			return;
		}
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
		qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
		qc::WriteCoord (to::everyoneLossy (), ad_org.x);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
		qc::WriteCoord (to::everyoneLossy (), ad_org.y);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
		qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	}
	// };
}

// ad/ad_weapons.qc:272
void ad_FireBullets (float ad_shotcount, glm::vec3 ad_spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FireBullets);
	float t1;
	glm::vec3 ad_direction, ad_src, ad_dir, v0;
	// if (self.flags & ad_FL_CLIENT) {
	if ((float)((int)E (G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// makevectors(self.v_angle);
		bi::makevectors (E (G->self)->v_angle);
		// ad_src = self.origin + v_forward*10;
		ad_src = E (G->self)->origin + (G->v_forward * 10.0f);
		// ad_src_z = self.absmin_z + self.size_z * 0.7;
		ad_src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
		// if (ad_autoaim_cvar < 1) ad_dir = aim(self, ad_SPEED_PLAYAIM);
		if (G->ad_autoaim_cvar < 1.0f)
		{
			ad_dir = qc::aim (G->self, G->ad_SPEED_PLAYAIM);
			// else ad_dir = normalize(v_forward * ad_SPEED_PLAYAIM);
		}
		else
		{
			ad_dir = qbi::normalize (G->v_forward * G->ad_SPEED_PLAYAIM);
			// else {
			// makevectors(self.angles);
		}
	}
	else
	{
		bi::makevectors (E (G->self)->angles);
		// ad_src = self.origin + ad_attack_vector(self.ad_attack_offset);
		v0 = E (G->self)->origin;
		ad_src = v0 + qc::ad_attack_vector (E (G->self)->ad_attack_offset);
		// if (self.enemy.flags & ad_FL_MONSTER)
		if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// ad_dir = normalize(self.enemy.origin - ad_src);
			ad_dir = qbi::normalize (E (E (G->self)->enemy)->origin - ad_src);
			// else {
			// ad_dir = self.enemy.origin - self.enemy.velocity*0.2;
		}
		else
		{
			v0 = E (E (G->self)->enemy)->origin;
			ad_dir = v0 - (E (E (G->self)->enemy)->velocity * 0.200000003f);
			// ad_dir = normalize (ad_dir - ad_src);
			ad_dir = qbi::normalize (ad_dir - ad_src);
			// ad_dir = VR_AimCone_Bend(ad_dir, VR_AIM_NARROW); // AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
		}
		ad_dir = qc::VR_AimCone_Bend (game::self (), ad_dir, G->TRUE_);
		// ad_ClearMultiDamage ();
	}
	qc::ad_ClearMultiDamage ();
	// while (ad_shotcount > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_shotcount > 0.0f))
			break;
		// ad_direction = ad_dir + ad_crandom()*ad_spread_x*v_right + ad_crandom()*ad_spread_y*v_up;
		t1 = qc::ad_crandom () * ad_spread.x;
		v0 = ad_dir + (t1 * G->v_right);
		t1 = qc::ad_crandom () * ad_spread.y;
		ad_direction = v0 + (t1 * G->v_up);
		// traceline (ad_src, ad_src + ad_direction*2048, ad_FALSE, self);
		bi::traceline (ad_src, ad_src + (ad_direction * 2048.0f), G->cVR_OffHand, G->self);
		// if (trace_fraction != 1.0) ad_TraceAttack (ad_DAMAGE_SHELL, ad_direction);
		if (G->trace_fraction != 1.0f)
		{
			qc::ad_TraceAttack (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, ad_direction);
		}
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// ad_ApplyMultiDamage ();
	qc::ad_ApplyMultiDamage ();
	// };
}

// ad/ad_weapons.qc:313
void ad_W_FireShotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireShotgun);
	float t0;
	glm::vec3 ad_spread_pat;
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.ammo_shells < 1) { ad_forceweaponswitch(0.2); return;}
	if (E (G->self)->ammo_shells < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	// if (!ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	if (!QI (t0))
	{
		// sound (self ,ad_CHAN_WEAPON, "weapons/sg2.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::weapons_sg2_wav, 1.0f, G->TRUE_);
		// else
		// sound (self ,ad_CHAN_WEAPON, "weapons/sg1.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::weapons_sg1_wav, 1.0f, G->TRUE_);
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	}
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_finished = time + 0.5;
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 505560, -2.0f);
	// ad_player_sgreset();   // reset weaponframe
	game::playFrame (G->ad_player_sgreset);
	// self.currentammo = self.ammo_shells = self.ammo_shells - 1;
	t0 = E (G->self)->ammo_shells - 1.0f;
	game::self ().set (&qfields::ammo_shells, t0);
	game::self ().set (&qfields::currentammo, t0);
	// if (self.ad_moditems & ad_IT_ARTSHARP) ad_spread_pat = ad_SPREAD_SG2;
	if ((float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		ad_spread_pat = G->ad_SPREAD_SG2;
		// else ad_spread_pat = ad_SPREAD_SG;
	}
	else
	{
		ad_spread_pat = G->ad_SPREAD_SG;
		// if (ad_query_configflag(ad_SVR_SHOTGPROJ)) {
	}
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI (t0))
	{
		// ad_FireBullets (ad_QUANTITY_SG, ad_spread_pat);
		qc::ad_FireBullets (G->QVR_HS_RIGHT_HIP_HOLSTER_, ad_spread_pat);
		// ad_Launch_ShellCasing(1); // Shell casings
		qc::ad_Launch_ShellCasing (game::self (), 1.0f);
		// };
		return;
	}
	// ad_Launch_Shells(ad_QUANTITY_SG, ad_spread_pat, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells (game::self (), G->QVR_HS_RIGHT_HIP_HOLSTER_, ad_spread_pat, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(1); // Shell casings
	qc::ad_Launch_ShellCasing (game::self (), 1.0f);
	// };
}

// ad/ad_weapons.qc:352
void ad_W_FireSuperShotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireSuperShotgun);
	float ad_ssg_qty, ad_shell_qty, t0, t1;
	glm::vec3 ad_spread_pat;
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.ammo_shells < 2) { ad_forceweaponswitch(0.2); return;}
	if (E (G->self)->ammo_shells < 2.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	// makevectors (self.v_angle);  // Special view angle for the player
	bi::makevectors (E (G->self)->v_angle);
	// if (!(self.flags & ad_FL_ONGROUND))
	if (!QI ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_)))
	{
		// self.velocity = self.velocity - (v_forward * 35);
		game::self ().set (&qfields::velocity, E (G->self)->velocity - (G->v_forward * 35.0f));
	}
	// if (self.ad_moditems & ad_IT_UPGRADE_SSG || !ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = (float)((int)E (G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = !qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	}
	if (t0 || t1)
	{
		// sound (self ,ad_CHAN_WEAPON, "weapons/ssg2.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::weapons_ssg2_wav, 1.0f, G->TRUE_);
		// else
		// sound (self ,ad_CHAN_WEAPON, "weapons/ssg1.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::weapons_ssg1_wav, 1.0f, G->TRUE_);
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	}
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_finished = time + 0.7;
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.699999988f);
	// self.punchangle_x = -4;
	QSETF (G->self, fld::punchangle_x, 505642, -4.0f);
	// ad_player_ssgreset();   // reset weaponframe
	game::playFrame (G->ad_player_ssgreset);
	// ad_shell_qty = 2;    // Standard shell casings quantity
	ad_shell_qty = 2.0f;
	// if (self.ad_moditems & ad_IT_UPGRADE_SSG) {
	if ((float)((int)E (G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ammo_shells < 3) {
		if (E (G->self)->ammo_shells < 3.0f)
		{
			// self.ammo_shells = 0;
			game::self ().set (&qfields::ammo_shells, 0.0f);
			// ad_ssg_qty = ad_QUANTITY_SSG;
			ad_ssg_qty = G->VR_GRAB_GRENADE_POUCH_;
			// else {
			// ad_shell_qty = 3;
		}
		else
		{
			ad_shell_qty = 3.0f;
			// self.ammo_shells = self.ammo_shells - 3;
			game::self ().set (&qfields::ammo_shells, E (G->self)->ammo_shells - 3.0f);
			// ad_ssg_qty = ad_QUANTITY_WM;
			ad_ssg_qty = G->MGP_POISE_;
			// else {
			// self.ammo_shells = self.ammo_shells - 2;
		}
	}
	else
	{
		game::self ().set (&qfields::ammo_shells, E (G->self)->ammo_shells - 2.0f);
		// ad_ssg_qty = ad_QUANTITY_SSG;
		ad_ssg_qty = G->VR_GRAB_GRENADE_POUCH_;
		// self.currentammo = self.ammo_shells;
	}
	game::self ().set (&qfields::currentammo, E (G->self)->ammo_shells);
	// if (self.ad_moditems & ad_IT_ARTSHARP) ad_spread_pat = ad_SPREAD_SSG2;
	if ((float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		ad_spread_pat = G->ad_SPREAD_SG;
		// else ad_spread_pat = ad_SPREAD_SSG;
	}
	else
	{
		ad_spread_pat = G->ad_SPREAD_SSG;
		// if (ad_query_configflag(ad_SVR_SHOTGPROJ)) {
	}
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI (t0))
	{
		// ad_FireBullets (ad_ssg_qty, ad_spread_pat); // Hit-scan
		qc::ad_FireBullets (ad_ssg_qty, ad_spread_pat);
		// ad_Launch_ShellCasing(ad_shell_qty);
		qc::ad_Launch_ShellCasing (game::self (), ad_shell_qty);
		// };
		return;
	}
	// ad_Launch_Shells(ad_ssg_qty, ad_spread_pat, ad_CT_PROJ_SSG);
	qc::ad_Launch_Shells (game::self (), ad_ssg_qty, ad_spread_pat, G->ad_CT_PROJ_SSG);
	// ad_Launch_ShellCasing(ad_shell_qty);
	qc::ad_Launch_ShellCasing (game::self (), ad_shell_qty);
	// };
}

// ad/ad_weapons.qc:418
void ad_W_FireSpikes (float, float ad_ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireSpikes);
	const Ent self = game::self ();
	float t0;
	int t1;
	glm::vec3 ad_org, ad_dir;
	// if (self.ammo_nails < 1) { ad_forceweaponswitch(0.2); return; }
	if (self->ammo_nails < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_finished = time + 0.2;
	t1 = QCPP_ADDRESS (G->self, fld::ad_attack_finished, 505707);
	QCPP_STOREP (t1, QI (G->time + 0.200000003f));
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 505709, -2.0f);
	// makevectors (self.v_angle);
	bi::makevectors (self->v_angle);
	const float nailSpeed = G->VR_DUMMY_HEALTH_ * projectile::nailScale;
	// if (ad_autoaim_cvar < 1) ad_dir = aim(self, ad_SPEED_PLAYSPIKE);
	if (G->ad_autoaim_cvar < 1.0f)
	{
		ad_dir = qc::aim (G->self, nailSpeed);
		// else ad_dir = normalize(v_forward * ad_SPEED_PLAYSPIKE);
	}
	else
	{
		ad_dir = qbi::normalize (G->v_forward * nailSpeed);
		// if (self.ammo_nails > 1 && self.weapon == ad_IT_SUPER_NAILGUN) {
	}
	t0 = self->ammo_nails > 1.0f;
	if (QI (t0))
	{
		t1 = QI (self->weapon == G->FL_CLIENT_);
	}
	if (t0 && QF (t1))
	{
		// sound (self, ad_CHAN_WEAPON, "weapons/spike2.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::weapons_spike2_wav, 1.0f, G->TRUE_);
		// self.currentammo = self.ammo_nails = self.ammo_nails - 2;
		t0 = self->ammo_nails - 2.0f;
		self.set (&qfields::ammo_nails, t0);
		self.set (&qfields::currentammo, t0);
		// ad_org = self.origin + '0 0 16' + v_right*ad_ox;
		ad_org = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_right * ad_ox);
		// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_SNG, ad_SPEED_PLAYSPIKE);
		qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_SNG, nailSpeed);
		// };
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "weapons/rocket1i.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_rocket1i_wav, 1.0f, G->TRUE_);
	// self.currentammo = self.ammo_nails = self.ammo_nails - 1;
	t0 = self->ammo_nails - 1.0f;
	self.set (&qfields::ammo_nails, t0);
	self.set (&qfields::currentammo, t0);
	// ad_org = self.origin + '0 0 16' + v_right*ad_ox;
	ad_org = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_right * ad_ox);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_NG, ad_SPEED_PLAYSPIKE);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_NG, nailSpeed);
	// };
}

// ad/ad_weapons.qc:469
void ad_W_FireGrenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireGrenade);
	const Ent self = game::self ();
	float t1;
	glm::vec3 ad_dir, ad_avel, v0;
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.ammo_rockets < 1) { ad_forceweaponswitch(0.2); return;}
	if (self->ammo_rockets < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
	t1 = self->ammo_rockets - 1.0f;
	self.set (&qfields::ammo_rockets, t1);
	self.set (&qfields::currentammo, t1);
	// sound (self, ad_CHAN_WEAPON, "weapons/grenade.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_grenade_wav, 1.0f, G->TRUE_);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_finished = time + 0.6;
	self.set (&qfields::ad_attack_finished, G->time + 0.600000024f);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 505803, -2.0f);
	// ad_player_grenreset();   // reset weaponframe
	game::playFrame (G->ad_player_grenreset, self);
	// makevectors (self.v_angle);
	bi::makevectors (self->v_angle);
	// if (self.v_angle_x) {
	if (self->v_angle.x != 0.0f)
	{
		// ad_dir = v_forward*ad_SPEED_PLAYGRENADE + v_up * ad_ELEV_ZAXIS + ad_crandom()*v_right*10 + ad_crandom()*v_up*10;
		v0 = (G->v_forward * G->VR_TRAILER_CLEAN_RADIUS_) + (G->v_up * G->MAX_CHARMER_DISTANCE_);
		F (OFS_RETURN) = qc::ad_crandom ();
		v0 = v0 + ((F (OFS_RETURN) * G->v_right) * 10.0f);
		F (OFS_RETURN) = qc::ad_crandom ();
		ad_dir = v0 + ((F (OFS_RETURN) * G->v_up) * 10.0f);
		// else {
		// if (ad_autoaim_cvar < 1) ad_dir = aim(self, ad_SPEED_PLAYAIM);
	}
	else
	{
		if (G->ad_autoaim_cvar < 1.0f)
		{
			ad_dir = qc::aim (G->self, G->ad_SPEED_PLAYAIM);
			// else ad_dir = normalize(v_forward * ad_SPEED_PLAYGRENADE);
		}
		else
		{
			ad_dir = qbi::normalize (G->v_forward * G->VR_TRAILER_CLEAN_RADIUS_);
			// ad_dir = ad_dir * ad_SPEED_PLAYGRENADE;
		}
		ad_dir = ad_dir * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_dir_z = ad_ELEV_ZAXIS;
		ad_dir.z = G->MAX_CHARMER_DISTANCE_;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
	}
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(self.origin, ad_dir, ad_avel, ad_CT_PROJ_GL);
	qc::ad_Launch_Grenade (self, self->origin, ad_dir, ad_avel, G->VR_EF_HEALTH_);
	// };
}

// ad/ad_weapons.qc:504
void ad_W_FireRocket ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireRocket);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_dir;
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.ammo_rockets < 1) { ad_forceweaponswitch(0.2); return;}
	if (self->ammo_rockets < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
	t0 = self->ammo_rockets - 1.0f;
	self.set (&qfields::ammo_rockets, t0);
	self.set (&qfields::currentammo, t0);
	// sound (self, ad_CHAN_WEAPON, "weapons/sgun1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_sgun1_wav, 1.0f, G->TRUE_);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_finished = time + 0.8;
	self.set (&qfields::ad_attack_finished, G->time + 0.800000012f);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 505875, -2.0f);
	// ad_player_rockreset();   // reset weaponframe
	game::playFrame (G->ad_player_rockreset, self);
	// makevectors (self.v_angle);
	bi::makevectors (self->v_angle);
	// ad_org = self.origin + v_forward * 8 + '0 0 16';
	ad_org = (self->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	// if (ad_autoaim_cvar < 1) ad_dir = aim(self, ad_SPEED_RLPLAYER);
	if (G->ad_autoaim_cvar < 1.0f)
	{
		ad_dir = qc::aim (G->self, G->VR_DUMMY_HEALTH_);
		// else ad_dir = normalize(v_forward * ad_SPEED_RLPLAYER);
	}
	else
	{
		ad_dir = qbi::normalize (G->v_forward * G->VR_DUMMY_HEALTH_);
		// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_ROCKET, ad_SPEED_RLPLAYER);
	}
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_ROCKET, G->VR_DUMMY_HEALTH_);
	// };
}

// ad/ad_weapons.qc:533
void ad_W_FirePlasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FirePlasma);
	float ad_cells, t0;
	glm::vec3 ad_org, ad_dir;
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.ammo_cells < 1) { ad_forceweaponswitch(0.2); return; }
	if (E (G->self)->ammo_cells < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	// if (self.waterlevel > 1) {
	if (E (G->self)->waterlevel > 1.0f)
	{
		// if (self.ad_moditems & ad_IT_ARTAIRTANK) {
		if ((float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// ad_cells = self.ammo_cells;
			ad_cells = E (G->self)->ammo_cells;
			// self.ammo_cells = 0;
			game::self ().set (&qfields::ammo_cells, 0.0f);
			// ad_W_SetCurrentAmmo (self);
			qc::ad_W_SetCurrentAmmo (G->self);
			// ad_PlayBlastBeltSound(self);
			qc::ad_PlayBlastBeltSound (G->self);
			// ad_T_RadiusDamage (self, self, 35*ad_cells, self, ad_IGNORECLASS);
			qc::ad_T_RadiusDamage (G->self, G->self, 35.0f * ad_cells, G->self, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// ad_T_Damage(self, world, world, self.health*0.5, ad_NOARMOR);
			qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->health * 0.5f, G->VR_ATT_DAGGER_);
			// return;
			return;
		}
		// self.ad_attack_finished = time + 0.2;
		game::self ().set (&qfields::ad_attack_finished, G->time + 0.200000003f);
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_MISFIRE, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_MISFIRE), 1.0f, G->TRUE_);
		// return;
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_finished = time + 0.2;
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.200000003f);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 505958, -2.0f);
	// makevectors (self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// if (ad_autoaim_cvar < 1) ad_dir = aim(self, ad_SPEED_PLAYPLASMA);
	if (G->ad_autoaim_cvar < 1.0f)
	{
		ad_dir = qc::aim (G->self, G->VR_SLT_GIVEUP_);
		// else ad_dir = normalize(v_forward * ad_SPEED_PLAYPLASMA);
	}
	else
	{
		ad_dir = qbi::normalize (G->v_forward * G->VR_SLT_GIVEUP_);
		// sound (self, ad_CHAN_WEAPON, "weapons/plasma_fire.wav", 1, ad_ATTN_NORM);
	}
	qc::sound (G->self, G->TRUE_, qstr::weapons_plasma_fire_wav, 1.0f, G->TRUE_);
	// self.currentammo = self.ammo_cells = self.ammo_cells - 1;
	t0 = E (G->self)->ammo_cells - 1.0f;
	game::self ().set (&qfields::ammo_cells, t0);
	game::self ().set (&qfields::currentammo, t0);
	// ad_org = self.origin + v_forward*8 + '0 0 16';
	ad_org = (E (G->self)->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	// ad_launch_plasma (ad_org, ad_dir, ad_CT_PLAYER, ad_SPEED_PLAYPLASMA);
	qc::ad_launch_plasma (game::self (), ad_org, ad_dir, G->AID_PLASMA_, G->VR_SLT_GIVEUP_);
	// };
}

// ad/ad_weapons.qc:592
void ad_LightningDamage (glm::vec3 ad_lstart, glm::vec3 ad_lfinish, Ent ad_lsource, float ad_ldamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LightningDamage);
	float ad_lighthit, ad_loffset, t0;
	glm::vec3 ad_spot1, ad_spot2, ad_lightdir;
	// ad_lighthit = ad_FALSE;
	ad_lighthit = G->cVR_OffHand;
	// ad_loffset = 8;
	ad_loffset = 8.0f;
	// VR_LGWater_Zap(ad_lstart, ad_lfinish); // QVR: a bolt into water electrifies its surface (weapons.qc)
	qc::VR_LGWater_Zap (ad_lstart, ad_lfinish);
	// VR_Lightning_Burn(ad_lstart, ad_lfinish); // QVR: and on a surface leaves a lasting burn
	qc::VR_Lightning_Burn (game::self (), ad_lstart, ad_lfinish);
	// traceline (ad_lstart, ad_lfinish, ad_FALSE, ad_lsource);
	bi::traceline (ad_lstart, ad_lfinish, G->cVR_OffHand, ad_lsource);
	// AD support: the beam's end on a lamp of a light texture (shootlights, vr_shootlights.cpp)
	if (G->trace_fraction < 1.0f)
		qvr::shootlights::projectile (G->trace_endpos, ad_lfinish - ad_lstart, ad_ldamage, G->trace_ent.ed ());
	// if (trace_ent.takedamage > ad_DAMAGE_NO) ad_lighthit = ad_TRUE;
	if (E (G->trace_ent)->takedamage > G->cVR_OffHand)
	{
		ad_lighthit = G->TRUE_;
		// else {
		// ad_lightdir = ad_lfinish - ad_lstart;
	}
	else
	{
		ad_lightdir = ad_lfinish - ad_lstart;
		// makevectors(ad_lightdir);
		bi::makevectors (ad_lightdir);
		// ad_spot1 = ad_lstart + v_right * ad_loffset;
		ad_spot1 = ad_lstart + (G->v_right * ad_loffset);
		// ad_spot2 = ad_lfinish + v_right * ad_loffset;
		ad_spot2 = ad_lfinish + (G->v_right * ad_loffset);
		// traceline (ad_spot1, ad_spot2, ad_FALSE, ad_lsource);
		bi::traceline (ad_spot1, ad_spot2, G->cVR_OffHand, ad_lsource);
		// if (trace_ent.takedamage > ad_DAMAGE_NO) ad_lighthit = ad_TRUE;
		if (E (G->trace_ent)->takedamage > G->cVR_OffHand)
		{
			ad_lighthit = G->TRUE_;
			// else {
			// ad_spot1 = ad_lstart - v_right * ad_loffset;
		}
		else
		{
			ad_spot1 = ad_lstart - (G->v_right * ad_loffset);
			// ad_spot2 = ad_lfinish - v_right * ad_loffset;
			ad_spot2 = ad_lfinish - (G->v_right * ad_loffset);
			// traceline (ad_spot1, ad_spot2, ad_FALSE, ad_lsource);
			bi::traceline (ad_spot1, ad_spot2, G->cVR_OffHand, ad_lsource);
			// if (trace_ent.takedamage > ad_DAMAGE_NO) ad_lighthit = ad_TRUE;
			if (E (G->trace_ent)->takedamage > G->cVR_OffHand)
			{
				ad_lighthit = G->TRUE_;
				// else {
				// ad_spot1 = ad_lstart + v_up * ad_loffset;
			}
			else
			{
				ad_spot1 = ad_lstart + (G->v_up * ad_loffset);
				// ad_spot2 = ad_lfinish + v_up * ad_loffset;
				ad_spot2 = ad_lfinish + (G->v_up * ad_loffset);
				// traceline (ad_spot1, ad_spot2, ad_FALSE, ad_lsource);
				bi::traceline (ad_spot1, ad_spot2, G->cVR_OffHand, ad_lsource);
				// if (trace_ent.takedamage > ad_DAMAGE_NO) ad_lighthit = ad_TRUE;
				if (E (G->trace_ent)->takedamage > G->cVR_OffHand)
				{
					ad_lighthit = G->TRUE_;
					// else {
					// ad_spot1 = ad_lstart - v_up * ad_loffset;
				}
				else
				{
					ad_spot1 = ad_lstart - (G->v_up * ad_loffset);
					// ad_spot2 = ad_lfinish - v_up * ad_loffset;
					ad_spot2 = ad_lfinish - (G->v_up * ad_loffset);
					// traceline (ad_spot1, ad_spot2, ad_FALSE, ad_lsource);
					bi::traceline (ad_spot1, ad_spot2, G->cVR_OffHand, ad_lsource);
					// if (trace_ent.takedamage > ad_DAMAGE_NO) ad_lighthit = ad_TRUE;
					if (E (G->trace_ent)->takedamage > G->cVR_OffHand)
					{
						ad_lighthit = G->TRUE_;
					}
					// if (ad_lighthit) {
				}
			}
		}
	}
	if (ad_lighthit != 0.0f)
	{
		// if (ad_ai_immunebreakable(self, trace_ent)) {
		t0 = qc::ad_ai_immunebreakable (G->self, G->trace_ent) != 0.0f;
		if (QI (t0))
		{
			// if (self.ad_lightning_timer < time) {
			if (E (G->self)->ad_lightning_timer < G->time)
			{
				// self.ad_lightning_timer = time + 0.3;
				game::self ().set (&qfields::ad_lightning_timer, G->time + 0.300000012f);
				// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, trace_endpos, "");
				qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_, G->trace_endpos, qstr::empty);
			}
			// ad_SpawnProjectileSmoke(trace_endpos, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke (G->trace_endpos, 200.0f, 50.0f, 150.0f);
			// else if (trace_ent.ad_resist_cells > 0) {
		}
		else if (E (G->trace_ent)->ad_resist_cells > 0.0f)
		{
			// ad_ldamage = ad_Resist_Damage(trace_ent, ad_IT_CELLS, ad_ldamage);
			ad_ldamage = qc::ad_Resist_Damage (G->trace_ent, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, ad_ldamage);
			// ad_Resist_Lightning(trace_ent, trace_endpos);
			qc::ad_Resist_Lightning (game::self (), G->trace_ent, G->trace_endpos);
			// if (ad_ldamage > 0)
			if (ad_ldamage > 0.0f)
			{
				// ad_T_Damage (trace_ent, ad_lsource, ad_lsource, ad_ldamage, ad_DAMARMOR);
				qc::ad_T_Damage (G->trace_ent, ad_lsource, ad_lsource, ad_ldamage, G->TRUE_);
			}
			// else {
			// ad_SpawnBlood(trace_ent, trace_endpos, '0 0 100', ad_ldamage*4);
		}
		else
		{
			qc::ad_SpawnBlood (G->trace_ent, G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), ad_ldamage * 4.0f);
			// ad_T_Damage (trace_ent, ad_lsource, ad_lsource, ad_ldamage, ad_DAMARMOR);
			qc::ad_T_Damage (G->trace_ent, ad_lsource, ad_lsource, ad_ldamage, G->TRUE_);
			// if (trace_ent.ad_reflectlightning) {
		}
		if (E (G->trace_ent)->ad_reflectlightning != 0.0f)
		{
			// ad_LightningReflection(trace_endpos, trace_ent, ad_ldamage*0.5);
			qc::ad_LightningReflection (G->trace_endpos, G->trace_ent, ad_ldamage * 0.5f);
		}
		// };
	}
}

// ad/ad_weapons.qc:675
void ad_LightningReflection (glm::vec3 ad_lstart, Ent ad_lsource, float ad_ldamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LightningReflection);
	glm::vec3 ad_lfinish, ad_dir;
	bool t0;
	// ad_lfinish = ad_lstart + ad_vecrand(0,1000,1);
	ad_lfinish = ad_lstart + qc::ad_vecrand (0.0f, 1000.0f, 1.0f);
	// traceline(ad_lstart, ad_lfinish, ad_FALSE, ad_lsource);
	bi::traceline (ad_lstart, ad_lfinish, G->cVR_OffHand, ad_lsource);
	// if (random() < 0.5) {
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		// ad_dir = normalize(trace_endpos - ad_lstart);
		ad_dir = qbi::normalize (G->trace_endpos - ad_lstart);
		// ad_launch_plasma(ad_lstart, ad_dir, ad_CT_REFLECTLIGHT, ad_SPEED_REFLECTION);
		qc::ad_launch_plasma (game::self (), ad_lstart, ad_dir, G->ad_CT_REFLECTLIGHT, G->VR_TRAILER_CLEAN_RADIUS_);
		// };
		return;
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, ad_lsource); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), ad_lsource);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_lstart_x);
	qc::WriteCoord (to::everyoneLossy (), ad_lstart.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_lstart_y);
	qc::WriteCoord (to::everyoneLossy (), ad_lstart.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_lstart_z);
	qc::WriteCoord (to::everyoneLossy (), ad_lstart.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	// ad_LightningDamage(ad_lstart, trace_endpos, world, ad_ldamage);
	qc::ad_LightningDamage (ad_lstart, G->trace_endpos, G->world, ad_ldamage);
	// };
}

// ad/ad_weapons.qc:711
void ad_PlayerLightningDamage (glm::vec3 ad_p1, glm::vec3 ad_p2, Ent ad_from, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayerLightningDamage);
	float ad_lighthit, ad_temp_classgroup, t3;
	int ad_e1, ad_e2;
	glm::vec3 ad_f;
	// ad_f = ad_p2 - ad_p1;
	ad_f = ad_p2 - ad_p1;
	// normalize (ad_f);
	qbi::normalize (ad_f);
	// ad_f_x = 0 - ad_f_y;
	ad_f.x = 0.0f - ad_f.y;
	// ad_f_y = ad_f_x;
	ad_f.y = ad_f.x;
	// ad_f_z = 0;
	ad_f.z = 0.0f;
	// ad_f = ad_f*16;
	ad_f = ad_f * 16.0f;
	// ad_e1 = ad_e2 = world;
	ad_e2 = G->world.ofs ();
	ad_e1 = G->world.ofs ();
	// ad_lighthit = ad_FALSE;
	ad_lighthit = G->cVR_OffHand;
	// traceline (ad_p1, ad_p2, ad_FALSE, self);
	bi::traceline (ad_p1, ad_p2, G->cVR_OffHand, G->self);
	// if (trace_ent.takedamage) {
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// ad_lighthit = ad_TRUE;
		ad_lighthit = G->TRUE_;
		// if (self.ad_classtype == ad_CT_PLAYER) {
		if (E (G->self)->ad_classtype == G->AID_PLASMA_)
		{
			// if (other.ad_classtype == ad_CT_PLAYER)
			if (E (G->other)->ad_classtype == G->AID_PLASMA_)
			{
				// trace_ent.velocity_z = trace_ent.velocity_z + 400;
				QSETF (G->trace_ent, fld::velocity_z, 506219, E (G->trace_ent)->velocity.z + 400.0f);
			}
			// else {
			// ad_e1 = trace_ent;
		}
	}
	else
	{
		ad_e1 = G->trace_ent.ofs ();
		// traceline (ad_p1 + ad_f, ad_p2 + ad_f, ad_FALSE, self);
		bi::traceline (ad_p1 + ad_f, ad_p2 + ad_f, G->cVR_OffHand, G->self);
		// if (trace_ent != ad_e1 && trace_ent.takedamage) ad_lighthit = ad_TRUE;
		if ((G->trace_ent.ofs () != ad_e1) && E (G->trace_ent)->takedamage)
		{
			ad_lighthit = G->TRUE_;
			// else {
			// ad_e2 = trace_ent;
		}
		else
		{
			ad_e2 = G->trace_ent.ofs ();
			// traceline (ad_p1 - ad_f, ad_p2 - ad_f, ad_FALSE, self);
			bi::traceline (ad_p1 - ad_f, ad_p2 - ad_f, G->cVR_OffHand, G->self);
			// if (trace_ent != ad_e1 && trace_ent != ad_e2 && trace_ent.takedamage)
			t3 = (G->trace_ent.ofs () != ad_e1) && (G->trace_ent.ofs () != ad_e2);
			if (t3 && E (G->trace_ent)->takedamage)
			{
				// ad_lighthit = ad_TRUE;
				ad_lighthit = G->TRUE_;
			}
			// if (ad_lighthit) {
		}
	}
	if (ad_lighthit != 0.0f)
	{
		// if (trace_ent.ad_resist_cells > 0) {
		if (E (G->trace_ent)->ad_resist_cells > 0.0f)
		{
			// ad_damage = ad_Resist_Damage(trace_ent, ad_IT_CELLS, ad_damage);
			ad_damage = qc::ad_Resist_Damage (G->trace_ent, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, ad_damage);
			// ad_Resist_Lightning(trace_ent, trace_endpos);
			qc::ad_Resist_Lightning (game::self (), G->trace_ent, G->trace_endpos);
			// if (ad_damage > 0) {
			if (ad_damage > 0.0f)
			{
				// ad_temp_classgroup = ad_from.ad_classgroup;
				ad_temp_classgroup = E (ad_from)->ad_classgroup;
				// ad_from.ad_classgroup = ad_CG_PROJCELLS;
				ad_from.set (&qfields::ad_classgroup, G->ad_PARTICLE_STYLE_QUAD);
				// ad_T_Damage (trace_ent, ad_from, ad_from, ad_damage, ad_DAMARMOR);
				qc::ad_T_Damage (G->trace_ent, ad_from, ad_from, ad_damage, G->TRUE_);
				// ad_from.ad_classgroup = ad_temp_classgroup;
				ad_from.set (&qfields::ad_classgroup, ad_temp_classgroup);
			}
			// else {
			// ad_SpawnBlood(trace_ent, trace_endpos, '0 0 100', ad_damage*4);
		}
		else
		{
			qc::ad_SpawnBlood (G->trace_ent, G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), ad_damage * 4.0f);
			// ad_T_Damage (trace_ent, ad_from, ad_from, ad_damage, ad_DAMARMOR);
			qc::ad_T_Damage (G->trace_ent, ad_from, ad_from, ad_damage, G->TRUE_);
			// if (trace_ent.ad_reflectlightning) {
		}
		if (E (G->trace_ent)->ad_reflectlightning != 0.0f)
		{
			// ad_LightningReflection(trace_endpos, trace_ent, ad_damage*0.5);
			qc::ad_LightningReflection (G->trace_endpos, G->trace_ent, ad_damage * 0.5f);
		}
		// };
	}
}

// ad/ad_weapons.qc:800
void ad_W_FireLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireLightning);
	float ad_cells, t3;
	glm::vec3 ad_dir;
	// if (self.ammo_cells < 1) { ad_forceweaponswitch(0.2); return; }
	if (E (G->self)->ammo_cells < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	// if (self.waterlevel > 1) {
	if (E (G->self)->waterlevel > 1.0f)
	{
		// ad_cells = self.ammo_cells;
		ad_cells = E (G->self)->ammo_cells;
		// self.ammo_cells = 0;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// ad_W_SetCurrentAmmo (self);
		qc::ad_W_SetCurrentAmmo (G->self);
		// if (self.ad_moditems & ad_IT_ARTAIRTANK) {
		if ((float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
		{
			// ad_PlayBlastBeltSound(self);
			qc::ad_PlayBlastBeltSound (G->self);
			// ad_T_RadiusDamage (self, self, 35*ad_cells, self, ad_IGNORECLASS);
			qc::ad_T_RadiusDamage (G->self, G->self, 35.0f * ad_cells, G->self, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// ad_T_Damage(self, world, world, self.health*0.5, ad_NOARMOR);
			qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->health * 0.5f, G->VR_ATT_DAGGER_);
			// return;
			return;
		}
		// else ad_T_RadiusDamage (self, self, 35*ad_cells, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage (G->self, G->self, 35.0f * ad_cells, G->world, G->FL_CLIENT_);
		// return;
		return;
	}
	// if (self.t_width < time) {
	if (E (G->self)->t_width < G->time)
	{
		// sound (self, ad_CHAN_WEAPON, "weapons/lhit.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::weapons_lhit_wav, 1.0f, G->TRUE_);
		// self.t_width = time + 0.6;
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	// self.currentammo = self.ammo_cells = self.ammo_cells - 1;
	t3 = E (G->self)->ammo_cells - 1.0f;
	game::self ().set (&qfields::ammo_cells, t3);
	game::self ().set (&qfields::currentammo, t3);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_finished = time + 0.2;
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.200000003f);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 506368, -2.0f);
	// ad_dir = self.origin + '0 0 16';
	ad_dir = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	// traceline (ad_dir, ad_dir + v_forward*600, ad_TRUE, self);
	bi::traceline (ad_dir, ad_dir + (G->v_forward * 600.0f), G->TRUE_, G->self);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_dir_x);
	qc::WriteCoord (to::everyoneLossy (), ad_dir.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_dir_y);
	qc::WriteCoord (to::everyoneLossy (), ad_dir.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_dir_z);
	qc::WriteCoord (to::everyoneLossy (), ad_dir.z);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	// ad_PlayerLightningDamage (self.origin, trace_endpos + v_forward*4, self, ad_DAMAGE_LGPLAYER);
	qc::ad_PlayerLightningDamage (E (G->self)->origin, G->trace_endpos + (G->v_forward * 4.0f), G->self, G->IID_LAVA_NAILGUN_);
	// };
}

// ad/ad_weapons.qc:872
void ad_W_SetCurrentAmmo (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_SetCurrentAmmo);
	float t0;
	// if (VR_AD_SetCurrentAmmo(ad_targ)) return;
	t0 = qc::VR_AD_SetCurrentAmmo (ad_targ) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_intermission_running > 0) return; // intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;  // Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// ad_remoteplayer_run (ad_targ);    // get out of any weapon firing states
	qc::ad_remoteplayer_run (ad_targ);
	// ad_targ.items = ad_targ.items - ( ad_targ.items & (ad_IT_SHELLS | ad_IT_NAILS | ad_IT_ROCKETS | ad_IT_CELLS) );
	t0 = E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)3840.0f);
	ad_targ.set (&qfields::items, t0);
	// if (ad_targ.weapon == ad_IT_AXE) {
	if (E (ad_targ)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// ad_targ.currentammo = 0;
		ad_targ.set (&qfields::currentammo, 0.0f);
		// ad_targ.weaponframe = 0; // reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		// if (ad_targ.ad_moditems & ad_IT_UPGRADE_GHOOK)
		if ((float)((int)E (ad_targ)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// ad_targ.weaponmodel = ad_MODEL_VWEAP_GHOOK;
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_GHOOK));
			// else if (ad_targ.ad_moditems & ad_IT_UPGRADE_AXE)
			return;
		}
		if ((float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// ad_targ.weaponmodel = ad_MODEL_VWEAP_UPAXE;
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_UPAXE));
			// else ad_targ.weaponmodel = ad_MODEL_VWEAP_AXE;
			return;
		}
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_AXE));
		// };
		return;
	}
	// else if (ad_targ.weapon == ad_IT_SHOTGUN) {
	if (E (ad_targ)->weapon == G->TRUE_)
	{
		// ad_targ.currentammo = ad_targ.ammo_shells;
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_shells);
		// ad_targ.weaponframe = 0; // reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		// ad_targ.weaponmodel = ad_MODEL_VWEAP_SG;
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_SG));
		// ad_targ.items = ad_targ.items | ad_IT_SHELLS;
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
		// };
		return;
	}
	// else if (ad_targ.weapon == ad_IT_SUPER_SHOTGUN) {
	if (E (ad_targ)->weapon == G->VR_ATT_DAGGER_)
	{
		// ad_targ.currentammo = ad_targ.ammo_shells;
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_shells);
		// ad_targ.weaponframe = 0; // reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		// if (ad_targ.ad_moditems & ad_IT_UPGRADE_SSG)
		if ((float)((int)E (ad_targ)->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_targ.weaponmodel = ad_MODEL_VWEAP_UPSSG;
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_UPSSG));
			// else ad_targ.weaponmodel = ad_MODEL_VWEAP_SSG;
		}
		else
		{
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_SSG));
			// ad_targ.items = ad_targ.items | ad_IT_SHELLS;
		}
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
		// };
		return;
	}
	// else if (ad_targ.weapon == ad_IT_NAILGUN) {
	if (E (ad_targ)->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ad_targ.currentammo = ad_targ.ammo_nails;
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_nails);
		// ad_targ.weaponframe = 0; // reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		// ad_targ.weaponmodel = ad_MODEL_VWEAP_NG;
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_NG));
		// ad_targ.items = ad_targ.items | ad_IT_NAILS;
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)G->FL_ONGROUND_));
		// };
		return;
	}
	// else if (ad_targ.weapon == ad_IT_SUPER_NAILGUN) {
	if (E (ad_targ)->weapon == G->FL_CLIENT_)
	{
		// ad_targ.currentammo = ad_targ.ammo_nails;
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_nails);
		// ad_targ.weaponframe = 0; // reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		// ad_targ.weaponmodel = ad_MODEL_VWEAP_SNG;
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_SNG));
		// ad_targ.items = ad_targ.items | ad_IT_NAILS;
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)G->FL_ONGROUND_));
		// };
		return;
	}
	// else if (ad_targ.weapon == ad_IT_GRENADE_LAUNCHER) {
	if (E (ad_targ)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// ad_targ.currentammo = ad_targ.ammo_rockets;
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_rockets);
		// ad_targ.weaponframe = 0; // reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		// ad_targ.weaponmodel = ad_MODEL_VWEAP_GL;
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_GL));
		// ad_targ.items = ad_targ.items | ad_IT_ROCKETS;
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		// };
		return;
	}
	// else if (ad_targ.weapon == ad_IT_ROCKET_LAUNCHER) {
	if (E (ad_targ)->weapon == G->FL_MONSTER_)
	{
		// ad_targ.currentammo = ad_targ.ammo_rockets;
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_rockets);
		// ad_targ.weaponframe = 0; // reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		// ad_targ.weaponmodel = ad_MODEL_VWEAP_RL;
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_RL));
		// ad_targ.items = ad_targ.items | ad_IT_ROCKETS;
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		// };
		return;
	}
	// else if (ad_targ.weapon == ad_IT_LIGHTNING) {
	if (E (ad_targ)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// ad_targ.currentammo = ad_targ.ammo_cells;
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_cells);
		// ad_targ.weaponframe = 0; // reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		// if (ad_targ.ad_moditems & ad_IT_UPGRADE_LG)
		if ((float)((int)E (ad_targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			// ad_targ.weaponmodel = ad_MODEL_VWEAP_UPLG;
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_UPLG));
			// else ad_targ.weaponmodel = ad_MODEL_VWEAP_LG;
		}
		else
		{
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_LG));
			// ad_targ.items = ad_targ.items | ad_IT_CELLS;
		}
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
		// };
		return;
	}
	// ad_targ.currentammo = 0; // Used on hud as well
	ad_targ.set (&qfields::currentammo, 0.0f);
	// ad_targ.weaponframe = 0; // reset before setting model
	ad_targ.set (&qfields::weaponframe, 0.0f);
	// ad_targ.weaponmodel = ""; // no viewmodel
	ad_targ.set (&qfields::weaponmodel, qstr::empty);
	// };
}

// ad/ad_weapons.qc:950
float ad_W_BestWeapon (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_BestWeapon);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_targ.waterlevel < 2 && ad_targ.ammo_cells > 0 && (ad_targ.items & ad_IT_LIGHTNING) )
	t0 = E (ad_targ)->waterlevel < 2.0f;
	if (QI (t0))
	{
		t1 = E (ad_targ)->ammo_cells > 0.0f;
	}
	if ((t0 && t1) && (float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		// return ad_IT_LIGHTNING;
		return G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	// else if(ad_targ.ammo_nails > 1 && (ad_targ.items & ad_IT_SUPER_NAILGUN) )
	if (E (ad_targ)->ammo_nails > 1.0f && (float)((int)E (ad_targ)->items & (int)G->FL_CLIENT_))
	{
		// return ad_IT_SUPER_NAILGUN;
		return G->FL_CLIENT_;
	}
	// else if(ad_targ.ammo_shells > 1 && (ad_targ.items & ad_IT_SUPER_SHOTGUN) )
	if (E (ad_targ)->ammo_shells > 1.0f && (float)((int)E (ad_targ)->items & (int)G->VR_ATT_DAGGER_))
	{
		// return ad_IT_SUPER_SHOTGUN;
		return G->VR_ATT_DAGGER_;
	}
	// else if(ad_targ.ammo_nails > 0 && (ad_targ.items & ad_IT_NAILGUN) )
	if (E (ad_targ)->ammo_nails > 0.0f && (float)((int)E (ad_targ)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// return ad_IT_NAILGUN;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// else if(ad_targ.ammo_shells > 0 && (ad_targ.items & ad_IT_SHOTGUN) )
	if (E (ad_targ)->ammo_shells > 0.0f && (float)((int)E (ad_targ)->items & (int)G->TRUE_))
	{
		// return ad_IT_SHOTGUN;
		return G->TRUE_;
	}
	// else if(!(ad_targ.items & ad_IT_AXE)) return ad_FALSE;
	if (!QI ((float)((int)E (ad_targ)->items & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
	{
		return 0.0f;
	}
	// else return ad_IT_AXE;
	return G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
}

// ad/ad_weapons.qc:969
float ad_W_CheckNoAmmo (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_CheckNoAmmo);
	// if (ad_targ.currentammo > 0) return ad_TRUE;
	if (E (ad_targ)->currentammo > 0.0f)
	{
		return G->TRUE_;
	}
	// if (ad_targ.weapon == ad_IT_AXE) return ad_TRUE;
	if (E (ad_targ)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		return G->TRUE_;
	}
	// ad_targ.weapon = ad_W_BestWeapon (ad_targ);
	ad_targ.set (&qfields::weapon, qc::ad_W_BestWeapon (ad_targ));
	// ad_W_SetCurrentAmmo (ad_targ);
	qc::ad_W_SetCurrentAmmo (ad_targ);
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_weapons.qc:984
void ad_W_Attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_Attack);
	float t0;
	// if (ad_intermission_running > 0) return; // intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;  // Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// if (self.weapon == 0) return;   // No weapons available
	if (E (G->self)->weapon == 0.0f)
	{
		return;
	}
	// if ( !ad_W_CheckNoAmmo(self) ) return;  // Out of ammo?
	t0 = qc::ad_W_CheckNoAmmo (G->self);
	if (!QI (t0))
	{
		return;
	}
	// makevectors (self.v_angle);  // calculate forward angle for velocity
	bi::makevectors (E (G->self)->v_angle);
	// self.ad_show_hostile = time + 1; // wake monsters up
	game::self ().set (&qfields::ad_show_hostile, G->time + 1.0f);
	// if (self.weapon == ad_IT_AXE) {
	if (E (G->self)->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.ad_moditems & ad_IT_UPGRADE_GHOOK) ad_player_grapple1();
		if ((float)((int)E (G->self)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			game::playFrame (G->ad_player_grapple1);
			// else {
			return;
		}
		// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_SWIPE1, 1, ad_ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_SWIPE1), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_SWIPE2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_SWIPE2), 1.0f, G->TRUE_);
			// self.lip = self.ad_meleeattack;
		}
		game::self ().set (&qfields::lip, E (G->self)->ad_meleeattack);
		// while (self.ad_meleeattack == self.lip) {
		for (;;)
		{
			frame.loop ();
			if (!(E (G->self)->ad_meleeattack == E (G->self)->lip))
				break;
			// self.lip = rint(random()*4.4);
			F (OFS_RETURN) = qbi::rint (qbi::random () * 4.4000001f);
			game::self ().set (&qfields::lip, F (OFS_RETURN));
		}
		// }
		// self.ad_meleeattack = self.lip;
		game::self ().set (&qfields::ad_meleeattack, E (G->self)->lip);
		// if (self.ad_meleeattack == 0) ad_player_axe1();
		switch (qcpp_case (E (G->self)->ad_meleeattack))
		{
			case 0:
				game::playFrame (G->ad_player_axe1);
				// else if (self.ad_meleeattack == 1) ad_player_axeb1();
				break;
			case 1:
				game::playFrame (G->ad_player_axeb1);
				// else if (self.ad_meleeattack == 2) ad_player_axec1();
				break;
			case 2:
				game::playFrame (G->ad_player_axec1);
				// else if (self.ad_meleeattack == 3) ad_player_axed1();
				break;
			case 3:
				game::playFrame (G->ad_player_axed1);
				// else ad_player_axee1();
				break;
			default:
				game::playFrame (G->ad_player_axee1);
				// self.ad_attack_finished = time + 0.5;
				break;
		}
		game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
		// };
		return;
	}
	// else if (self.weapon == ad_IT_SHOTGUN) ad_player_sg1();
	if (E (G->self)->weapon == G->TRUE_)
	{
		game::playFrame (G->ad_player_sg1);
		// };
		return;
	}
	// else if (self.weapon == ad_IT_SUPER_SHOTGUN) ad_player_supersg1();
	if (E (G->self)->weapon == G->VR_ATT_DAGGER_)
	{
		game::playFrame (G->ad_player_supersg1);
		// };
		return;
	}
	// else if (self.weapon == ad_IT_NAILGUN) ad_player_nail1();
	if (E (G->self)->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		game::playFrame (G->ad_player_nail1);
		// };
		return;
	}
	// else if (self.weapon == ad_IT_SUPER_NAILGUN) ad_player_snail1();
	if (E (G->self)->weapon == G->FL_CLIENT_)
	{
		game::playFrame (G->ad_player_snail1);
		// };
		return;
	}
	// else if (self.weapon == ad_IT_GRENADE_LAUNCHER) ad_player_grenade1();
	if (E (G->self)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		game::playFrame (G->ad_player_grenade1);
		// };
		return;
	}
	// else if (self.weapon == ad_IT_ROCKET_LAUNCHER) ad_player_rocket1();
	if (E (G->self)->weapon == G->FL_MONSTER_)
	{
		game::playFrame (G->ad_player_rocket1);
		// };
		return;
	}
	// else if (self.weapon == ad_IT_LIGHTNING) {
	if (E (G->self)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// if (self.ad_moditems & ad_IT_UPGRADE_LG) ad_player_plasma1();
		if ((float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			game::playFrame (G->ad_player_plasma1);
			// };
			return;
		}
		// ad_player_light1();
		game::playFrame (G->ad_player_light1);
		// sound (self, ad_CHAN_AUTO, "weapons/lstart.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->cVR_OffHand, qstr::weapons_lstart_wav, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_weapons.qc:1038
void ad_W_ChangeWeapon (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_ChangeWeapon);
	[[maybe_unused]] float ad_it;
	float ad_fl = F (77245); // (read before written on a path: the VM's slot)
	float ad_am;
	// if (ad_intermission_running > 0) return; // intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;  // Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// ad_it = ad_targ.items;
	ad_it = E (ad_targ)->items;
	// ad_am = ad_FALSE;
	ad_am = G->cVR_OffHand;
	// if (ad_targ.impulse == 1) ad_fl = ad_IT_AXE;
	switch (qcpp_case (E (ad_targ)->impulse))
	{
		case 1:
			ad_fl = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
			// else if (ad_targ.impulse == 2) {
			break;
		case 2:
			// ad_fl = ad_IT_SHOTGUN;
			ad_fl = G->TRUE_;
			// if (ad_targ.ammo_shells < 1) ad_am = ad_TRUE;
			if (E (ad_targ)->ammo_shells < 1.0f)
			{
				ad_am = G->TRUE_;
			}
			// else if (ad_targ.impulse == 3) {
			break;
		case 3:
			// ad_fl = ad_IT_SUPER_SHOTGUN;
			ad_fl = G->VR_ATT_DAGGER_;
			// if (ad_targ.ammo_shells < 2) ad_am = ad_TRUE;
			if (E (ad_targ)->ammo_shells < 2.0f)
			{
				ad_am = G->TRUE_;
			}
			// else if (ad_targ.impulse == 4) {
			break;
		case 4:
			// ad_fl = ad_IT_NAILGUN;
			ad_fl = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// if (ad_targ.ammo_nails < 1) ad_am = ad_TRUE;
			if (E (ad_targ)->ammo_nails < 1.0f)
			{
				ad_am = G->TRUE_;
			}
			// else if (ad_targ.impulse == 5) {
			break;
		case 5:
			// ad_fl = ad_IT_SUPER_NAILGUN;
			ad_fl = G->FL_CLIENT_;
			// if (ad_targ.ammo_nails < 2) ad_am = ad_TRUE;
			if (E (ad_targ)->ammo_nails < 2.0f)
			{
				ad_am = G->TRUE_;
			}
			// else if (ad_targ.impulse == 6) {
			break;
		case 6:
			// ad_fl = ad_IT_GRENADE_LAUNCHER;
			ad_fl = G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
			// if (ad_targ.ammo_rockets < 1) ad_am = ad_TRUE;
			if (E (ad_targ)->ammo_rockets < 1.0f)
			{
				ad_am = G->TRUE_;
			}
			// else if (ad_targ.impulse == 7) {
			break;
		case 7:
			// ad_fl = ad_IT_ROCKET_LAUNCHER;
			ad_fl = G->FL_MONSTER_;
			// if (ad_targ.ammo_rockets < 1) ad_am = ad_TRUE;
			if (E (ad_targ)->ammo_rockets < 1.0f)
			{
				ad_am = G->TRUE_;
			}
			// else if (ad_targ.impulse == 8) {
			break;
		case 8:
			// ad_fl = ad_IT_LIGHTNING;
			ad_fl = G->QVR_VRBITS0_OFFHAND_RELOADING_;
			// if (ad_targ.ammo_cells < 1) ad_am = ad_TRUE;
			if (E (ad_targ)->ammo_cells < 1.0f)
			{
				ad_am = G->TRUE_;
			}
			// ad_targ.impulse = 0;  // Clear impulse
			break;
	}
	ad_targ.set (&qfields::impulse, 0.0f);
	// if (!(ad_targ.items & ad_fl)) {
	if (!QI ((float)((int)E (ad_targ)->items & (int)ad_fl)))
	{
		// if (ad_fl & ad_IT_AXE) sprint(ad_targ, "No Axe available\n");
		if ((float)((int)ad_fl & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_axe_available_nl);
			// else if (ad_fl & ad_IT_SHOTGUN) sprint(ad_targ, "No Shotgun available\n");
			return;
		}
		if ((float)((int)ad_fl & (int)G->TRUE_) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_shotgun_available_nl);
			// else if (ad_fl & ad_IT_SUPER_SHOTGUN) sprint(ad_targ, "No Super Shotgun available\n");
			return;
		}
		if ((float)((int)ad_fl & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_super_shotgun_available_nl);
			// else if (ad_fl & ad_IT_NAILGUN) sprint(ad_targ, "No Nailgun available\n");
			return;
		}
		if ((float)((int)ad_fl & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_nailgun_available_nl);
			// else if (ad_fl & ad_IT_SUPER_NAILGUN) sprint(ad_targ, "No Super Nailgun available\n");
			return;
		}
		if ((float)((int)ad_fl & (int)G->FL_CLIENT_) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_super_nailgun_available_nl);
			// else if (ad_fl & ad_IT_GRENADE_LAUNCHER) sprint(ad_targ, "No Grenade Launcher available\n");
			return;
		}
		if ((float)((int)ad_fl & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_grenade_launcher_available_nl);
			// else if (ad_fl & ad_IT_ROCKET_LAUNCHER) sprint(ad_targ, "No Rocket Launcher available\n");
			return;
		}
		if ((float)((int)ad_fl & (int)G->FL_MONSTER_) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_rocket_launcher_available_nl);
			// else if (ad_fl & ad_IT_LIGHTNING) sprint(ad_targ, "No Lightning Gun available\n");
			return;
		}
		if (!((float)((int)ad_fl & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f))
		{
			return;
		}
		qc::sprint (ad_targ, qstr::no_lightning_gun_available_nl);
		// };
		return;
	}
	// else if (ad_am) sprint (ad_targ, "Not enough ammo\n");
	if (ad_am != 0.0f)
	{
		qc::sprint (ad_targ, qstr::not_enough_ammo_nl);
		// };
		return;
	}
	// ad_targ.weapon = ad_fl;  // Switch to weapon (internal number)
	ad_targ.set (&qfields::weapon, ad_fl);
	// ad_W_SetCurrentAmmo (ad_targ);
	qc::ad_W_SetCurrentAmmo (ad_targ);
	// };
}

// ad/ad_weapons.qc:1103
void ad_CycleWeaponCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleWeaponCommand);
	const Ent self = game::self ();
	float ad_am, t1;
	int t0;
	// self.impulse = 0;      // reset impulse
	self.set (&qfields::impulse, 0.0f);
	// if (ad_intermission_running > 0) return; // intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;  // Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// if (self.weapon == 0) return;   // No weapons available
	if (self->weapon == 0.0f)
	{
		return;
	}
	// ad_am = 0;
	do
	{
		frame.loop ();
		ad_am = 0.0f;
		// if (self.weapon == ad_IT_LIGHTNING) {
		if (self->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// self.weapon = ad_IT_AXE;
			self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// else if (self.weapon == ad_IT_AXE) {
		}
		else if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
		{
			// self.weapon = ad_IT_SHOTGUN;
			self.set (&qfields::weapon, G->TRUE_);
			// if (self.ammo_shells < 1) ad_am = 1;
			if (self->ammo_shells < 1.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_SHOTGUN) {
		}
		else if (self->weapon == G->TRUE_)
		{
			// self.weapon = ad_IT_SUPER_SHOTGUN;
			self.set (&qfields::weapon, G->VR_ATT_DAGGER_);
			// if (self.ammo_shells < 2) ad_am = 1;
			if (self->ammo_shells < 2.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_SUPER_SHOTGUN) {
		}
		else if (self->weapon == G->VR_ATT_DAGGER_)
		{
			// if (ad_query_configflag(ad_SVR_MWHEELSKIP)) {
			t0 = QI (qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f);
			if (t0)
			{
				// self.weapon = ad_IT_NAILGUN;
				self.set (&qfields::weapon, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// if (self.ammo_nails < 1) ad_am = 1;
				if (self->ammo_nails < 1.0f)
				{
					ad_am = 1.0f;
				}
				// else {
				// if (self.items & ad_IT_SUPER_NAILGUN && self.items & ad_IT_NAILGUN) {
			}
			else
			{
				t0 = QI ((float)((int)self->items & (int)G->FL_CLIENT_));
				t1 = QF (t0) != 0.0f;
				if (QI (t1))
				{
					t1 = (float)((int)self->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				}
				if (QF (t0) && t1)
				{
					// self.weapon = ad_IT_SUPER_NAILGUN;
					self.set (&qfields::weapon, G->FL_CLIENT_);
					// if (self.ammo_nails < 2) ad_am = 1;
					if (self->ammo_nails < 2.0f)
					{
						ad_am = 1.0f;
					}
					// else {
					// self.weapon = ad_IT_NAILGUN;
				}
				else
				{
					self.set (&qfields::weapon, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
					// if (self.ammo_nails < 1) ad_am = 1;
					if (self->ammo_nails < 1.0f)
					{
						ad_am = 1.0f;
					}
					// else if (self.weapon == ad_IT_NAILGUN) {
				}
			}
		}
		else if (self->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// self.weapon = ad_IT_SUPER_NAILGUN;
			self.set (&qfields::weapon, G->FL_CLIENT_);
			// if (self.ammo_nails < 2) ad_am = 1;
			if (self->ammo_nails < 2.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_SUPER_NAILGUN) {
		}
		else if (self->weapon == G->FL_CLIENT_)
		{
			// self.weapon = ad_IT_GRENADE_LAUNCHER;
			self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// if (self.ammo_rockets < 1) ad_am = 1;
			if (self->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_GRENADE_LAUNCHER) {
		}
		else if (self->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// self.weapon = ad_IT_ROCKET_LAUNCHER;
			self.set (&qfields::weapon, G->FL_MONSTER_);
			// if (self.ammo_rockets < 1) ad_am = 1;
			if (self->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_ROCKET_LAUNCHER) {
		}
		else if (self->weapon == G->FL_MONSTER_)
		{
			// self.weapon = ad_IT_LIGHTNING;
			self.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// if (self.ammo_cells < 1) ad_am = 1;
			if (self->ammo_cells < 1.0f)
			{
				ad_am = 1.0f;
			}
			// if ( (self.items & self.weapon) && !ad_am) {
		}
		t0 = QI ((float)((int)self->items & (int)self->weapon));
	} while (!(QF (t0) && (!ad_am)));
	// ad_W_SetCurrentAmmo (self);
	qc::ad_W_SetCurrentAmmo (G->self);
	// return;
}

// ad/ad_weapons.qc:1172
void ad_CycleWeaponReverseCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleWeaponReverseCommand);
	const Ent self = game::self ();
	float ad_am, t1;
	int t0;
	// self.impulse = 0;      // reset impulse
	self.set (&qfields::impulse, 0.0f);
	// if (ad_intermission_running > 0) return; // intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;  // Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// if (self.weapon == 0) return;   // No weapons available
	if (self->weapon == 0.0f)
	{
		return;
	}
	// ad_am = 0;
	do
	{
		frame.loop ();
		ad_am = 0.0f;
		// if (self.weapon == ad_IT_LIGHTNING) {
		if (self->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// self.weapon = ad_IT_ROCKET_LAUNCHER;
			self.set (&qfields::weapon, G->FL_MONSTER_);
			// if (self.ammo_rockets < 1) ad_am = 1;
			if (self->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_ROCKET_LAUNCHER) {
		}
		else if (self->weapon == G->FL_MONSTER_)
		{
			// self.weapon = ad_IT_GRENADE_LAUNCHER;
			self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// if (self.ammo_rockets < 1) ad_am = 1;
			if (self->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_GRENADE_LAUNCHER) {
		}
		else if (self->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// self.weapon = ad_IT_SUPER_NAILGUN;
			self.set (&qfields::weapon, G->FL_CLIENT_);
			// if (self.ammo_nails < 2) ad_am = 1;
			if (self->ammo_nails < 2.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_SUPER_NAILGUN) {
		}
		else if (self->weapon == G->FL_CLIENT_)
		{
			// if (ad_query_configflag(ad_SVR_MWHEELSKIP)) {
			t0 = QI (qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f);
			if (t0)
			{
				// self.weapon = ad_IT_NAILGUN;
				self.set (&qfields::weapon, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// if (self.ammo_nails < 1) ad_am = 1;
				if (self->ammo_nails < 1.0f)
				{
					ad_am = 1.0f;
				}
				// else {
				// if (self.items & ad_IT_SUPER_NAILGUN && self.items & ad_IT_SUPER_SHOTGUN) {
			}
			else
			{
				t0 = QI ((float)((int)self->items & (int)G->FL_CLIENT_));
				t1 = QF (t0) != 0.0f;
				if (QI (t1))
				{
					t1 = (float)((int)self->items & (int)G->VR_ATT_DAGGER_);
				}
				if (QF (t0) && t1)
				{
					// self.weapon = ad_IT_SUPER_SHOTGUN;
					self.set (&qfields::weapon, G->VR_ATT_DAGGER_);
					// if (self.ammo_shells < 2) ad_am = 1;
					if (self->ammo_shells < 2.0f)
					{
						ad_am = 1.0f;
					}
					// else {
					// self.weapon = ad_IT_NAILGUN;
				}
				else
				{
					self.set (&qfields::weapon, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
					// if (self.ammo_nails < 1) ad_am = 1;
					if (self->ammo_nails < 1.0f)
					{
						ad_am = 1.0f;
					}
					// else if (self.weapon == ad_IT_NAILGUN) {
				}
			}
		}
		else if (self->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// self.weapon = ad_IT_SUPER_SHOTGUN;
			self.set (&qfields::weapon, G->VR_ATT_DAGGER_);
			// if (self.ammo_shells < 2) ad_am = 1;
			if (self->ammo_shells < 2.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_SUPER_SHOTGUN) {
		}
		else if (self->weapon == G->VR_ATT_DAGGER_)
		{
			// self.weapon = ad_IT_SHOTGUN;
			self.set (&qfields::weapon, G->TRUE_);
			// if (self.ammo_shells < 1) ad_am = 1;
			if (self->ammo_shells < 1.0f)
			{
				ad_am = 1.0f;
			}
			// else if (self.weapon == ad_IT_SHOTGUN) {
		}
		else if (self->weapon == G->TRUE_)
		{
			// self.weapon = ad_IT_AXE;
			self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// else if (self.weapon == ad_IT_AXE) {
		}
		else if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
		{
			// self.weapon = ad_IT_LIGHTNING;
			self.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// if (self.ammo_cells < 1) ad_am = 1;
			if (self->ammo_cells < 1.0f)
			{
				ad_am = 1.0f;
			}
			// if ( (self.items & self.weapon) && !ad_am) {
		}
		t0 = QI ((float)((int)self->items & (int)self->weapon));
	} while (!(QF (t0) && (!ad_am)));
	// ad_W_SetCurrentAmmo (self);
	qc::ad_W_SetCurrentAmmo (G->self);
	// return;
}

// ad/ad_weapons.qc:1241
void ad_W_WeaponFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_WeaponFrame);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_ImpulseCommands ();
	qc::ad_ImpulseCommands ();
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.button0) {
	if (E (G->self)->button0 != 0.0f)
	{
		// if (self.super_damage_finished > 0 && self.ad_powerup_sound < time) {
		t0 = E (G->self)->super_damage_finished > 0.0f;
		if (QI (t0))
		{
			t1 = E (G->self)->ad_powerup_sound < G->time;
		}
		if (t0 && t1)
		{
			// if (self.ad_super_sound < time) {
			if (E (G->self)->ad_super_sound < G->time)
			{
				// self.ad_super_sound = time + 1;
				game::self ().set (&qfields::ad_super_sound, G->time + 1.0f);
				// self.ad_powerup_sound = time + 1;
				t1 = QF (QCPP_ADDRESS (G->self, fld::ad_powerup_sound, 507204));
				QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
				// sound (self, ad_CHAN_BODY, ad_SOUND_ARTQUAD3, 1, ad_ATTN_NORM);
				qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTQUAD3), 1.0f, G->TRUE_);
			}
			// if (self.ad_sharpshoot_finished > 0 && self.ad_powerup_sound < time) {
		}
		t0 = E (G->self)->ad_sharpshoot_finished > 0.0f;
		if (QI (t0))
		{
			t1 = E (G->self)->ad_powerup_sound < G->time;
		}
		if (t0 && t1)
		{
			// if (self.weapon == ad_IT_SHOTGUN || self.weapon == ad_IT_SUPER_SHOTGUN) {
			t0 = E (G->self)->weapon == G->TRUE_;
			if (!QI (t0))
			{
				t1 = E (G->self)->weapon == G->VR_ATT_DAGGER_;
			}
			if (t0 || t1)
			{
				// if (self.ad_sharpshooter_sound < time) {
				if (E (G->self)->ad_sharpshooter_sound < G->time)
				{
					// self.ad_sharpshooter_sound = time + 0.5;
					game::self ().set (&qfields::ad_sharpshooter_sound, G->time + 0.5f);
					// self.ad_powerup_sound = time + 1;
					t1 = QF (QCPP_ADDRESS (G->self, fld::ad_powerup_sound, 507233));
					QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
					// sound (self, ad_CHAN_BODY, ad_SOUND_ARTSHARP3, 1, ad_ATTN_NORM);
					qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTSHARP3), 1.0f, G->TRUE_);
				}
				// if (self.ad_nailpiercer_finished > 0 && self.ad_powerup_sound < time) {
			}
		}
		if (E (G->self)->ad_nailpiercer_finished > 0.0f && E (G->self)->ad_powerup_sound < G->time)
		{
			// if (self.weapon == ad_IT_NAILGUN || self.weapon == ad_IT_SUPER_NAILGUN) {
			if (E (G->self)->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E (G->self)->weapon == G->FL_CLIENT_)
			{
				// if (self.ad_nailpiercer_sound < time) {
				if (E (G->self)->ad_nailpiercer_sound < G->time)
				{
					// self.ad_nailpiercer_sound = time + 0.5;
					game::self ().set (&qfields::ad_nailpiercer_sound, G->time + 0.5f);
					// self.ad_powerup_sound = time + 1;
					game::self ().set (&qfields::ad_powerup_sound, G->time + 1.0f);
					// sound (self, ad_CHAN_BODY, ad_SOUND_ARTNAILP3, 1, ad_ATTN_NORM);
					qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTNAILP3), 1.0f, G->TRUE_);
				}
				// ad_W_Attack ();
			}
		}
		qc::ad_W_Attack ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_forceweaponswitch ()
{
	float* const qg = qcvm->globals;
	qc::ad_forceweaponswitch (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_W_FireAxe ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FireAxe ();
	QCPP_DONEG ();
}
void ad_ClearMultiDamage ()
{
	float* const qg = qcvm->globals;
	qc::ad_ClearMultiDamage ();
	QCPP_DONEG ();
}
void ad_ApplyMultiDamage ()
{
	float* const qg = qcvm->globals;
	qc::ad_ApplyMultiDamage ();
	QCPP_DONEG ();
}
void ad_AddMultiDamage ()
{
	float* const qg = qcvm->globals;
	qc::ad_AddMultiDamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_MarkAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_MarkAttack (QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_TraceAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_TraceAttack (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_FireBullets ()
{
	float* const qg = qcvm->globals;
	qc::ad_FireBullets (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_W_FireShotgun ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FireShotgun ();
	QCPP_DONEG ();
}
void ad_W_FireSuperShotgun ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FireSuperShotgun ();
	QCPP_DONEG ();
}
void ad_W_FireSpikes ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FireSpikes (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_W_FireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FireGrenade ();
	QCPP_DONEG ();
}
void ad_W_FireRocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FireRocket ();
	QCPP_DONEG ();
}
void ad_W_FirePlasma ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FirePlasma ();
	QCPP_DONEG ();
}
void ad_LightningDamage ()
{
	float* const qg = qcvm->globals;
	qc::ad_LightningDamage (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_LightningReflection ()
{
	float* const qg = qcvm->globals;
	qc::ad_LightningReflection (QV (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_PlayerLightningDamage ()
{
	float* const qg = qcvm->globals;
	qc::ad_PlayerLightningDamage (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_W_FireLightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FireLightning ();
	QCPP_DONEG ();
}
void ad_W_SetCurrentAmmo ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_SetCurrentAmmo (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_W_BestWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_W_BestWeapon (Ent (I (OFS_PARM0)));
}
void ad_W_CheckNoAmmo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_W_CheckNoAmmo (Ent (I (OFS_PARM0)));
}
void ad_W_Attack ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_Attack ();
	QCPP_DONEG ();
}
void ad_W_ChangeWeapon ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_ChangeWeapon (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_CycleWeaponCommand ()
{
	float* const qg = qcvm->globals;
	qc::ad_CycleWeaponCommand ();
	QCPP_DONEG ();
}
void ad_CycleWeaponReverseCommand ()
{
	float* const qg = qcvm->globals;
	qc::ad_CycleWeaponReverseCommand ();
	QCPP_DONEG ();
}
void ad_W_WeaponFrame ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_WeaponFrame ();
	QCPP_DONEG ();
}
} // namespace qct
