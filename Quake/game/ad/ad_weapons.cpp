// ad_weapons.cpp -- the game code of QuakeC's ad/ad_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int ad_bodyonflr = 3569;
constexpr int ad_attack_finished = 3034;
constexpr int punchangle_x = 25;
constexpr int velocity_z = 18;
constexpr int ad_powerup_sound = 3653;
} // namespace fld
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
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_player_axe1 = 10627;
constexpr int ad_player_axeb1 = 10631;
constexpr int ad_player_axec1 = 10635;
constexpr int ad_player_axed1 = 10639;
constexpr int ad_player_axee1 = 10643;
constexpr int ad_player_grapple1 = 10652;
constexpr int ad_player_sgreset = 10657;
constexpr int ad_player_sg1 = 10658;
constexpr int ad_player_ssgreset = 10663;
constexpr int ad_player_supersg1 = 10664;
constexpr int ad_player_nail1 = 10671;
constexpr int ad_player_snail1 = 10680;
constexpr int ad_player_plasma1 = 10688;
constexpr int ad_player_light1 = 10690;
constexpr int ad_player_rockreset = 10692;
constexpr int ad_player_rocket1 = 10693;
constexpr int ad_player_grenreset = 10699;
constexpr int ad_player_grenade1 = 10700;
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
	float ad_nextweap = qc::ad_W_BestWeapon (G->self);
	if (self->weapon != ad_nextweap)
	{
		self.set (&qfields::weapon, ad_nextweap);
		qc::ad_W_SetCurrentAmmo (G->self);
	}
}

// ad/ad_weapons.qc:69
void ad_W_FireAxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireAxe);
	float ad_axedmg = F (77240); // (read before written on a path: the VM's slot)
	glm::vec3 ad_org;
	// Player forward angle
	bi::makevectors (E (G->self)->v_angle);
	// Move source point up body
	glm::vec3 ad_source = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	float t3 = (float)((int)E (G->self)->flags & (int)qk::FL_GODMODE);
	float t4 = t3 != 0.0f;
	if (QI (t4))
	{
		t4 = (float)((int)E (G->self)->flags & (int)qk::FL_NOTARGET);
	}
	if (t3 && t4)
	{
		bi::traceline (ad_source, ad_source + (G->v_forward * qk::ad_RANGE_PLAYAXE), 0.0f, G->self);
		if (G->trace_fraction < 1.0f)
		{
			if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) && (E (G->trace_ent)->health > 0.0f))
			{
				bi::dprint (qstr::nl_system_active_changing_monster_nl);
				G->trace_ent.set (&qfields::ad_debuglvl, 1.0f - E (G->trace_ent)->ad_debuglvl);
			}
		}
		return;
	}
	if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
	{
		int ad_onflr = bi::find (G->world, fld::ad_bodyonflr, Str (G->ad_MON_ONFLR)).ofs ();
		while (frame.turn () && ad_onflr)
		{
			float ad_src_dist = qbi::vlen (ad_source - E (ad_onflr)->origin);
			// Is the body close to the player?
			if (ad_src_dist < qk::ad_RANGE_CHOPAXE)
			{
				// move origin close to floor
				ad_org = E (ad_onflr)->origin - glm::vec3 (0.0f, 0.0f, 16.0f);
				// Calculate viewing angle
				bi::makevectors (E (G->self)->v_angle);
				glm::vec3 ad_vec = qbi::normalize (ad_org - E (G->self)->origin);
				float ad_dotprod = qdot (ad_vec, G->v_forward);
				// Is the body infront of the player
				if (ad_dotprod > 0.600000024f)
				{
					// Move gib closer to floor
					Ent (ad_onflr).set (&qfields::origin, ad_org);
					qc::ad_monster_flrbody_gib (Ent (ad_onflr), ad_axedmg * 4.0f);
					return;
				}
			}
			ad_onflr = bi::find (Ent (ad_onflr), fld::ad_bodyonflr, Str (G->ad_MON_ONFLR)).ofs ();
		}
	}
	bi::traceline (ad_source, ad_source + (G->v_forward * qk::ad_RANGE_PLAYAXE), 0.0f, G->self);
	// No contact, no hit
	if (G->trace_fraction == 1.0f)
	{
		return;
	}
	// Back 4 units to spawn blood
	ad_org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->ad_reflectaxe != 0.0f)
	{
		qc::ad_Resist_Axe (G->self, ad_org);
		return;
	}
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
		{
			ad_axedmg = qk::ad_DAMAGE_PLAYAXE2;
			G->trace_ent.set (&qfields::ad_axhitme, 2.0f);
		}
		else
		{
			ad_axedmg = qk::ad_DAMAGE_PLAYAXE1;
			G->trace_ent.set (&qfields::ad_axhitme, 1.0f);
		}
		qc::ad_SpawnBlood (G->trace_ent, ad_org, glm::vec3 (0.0f, 0.0f, 1.0f), ad_axedmg);
		qc::ad_T_Damage (G->trace_ent, G->self, G->self, ad_axedmg, qk::ad_DAMARMOR);
		if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			if (qbi::random () < 0.5f)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_HEAVY), 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_HEAVY2), 1.0f, qk::ATTN_NORM);
			return;
		}
		if (E (G->trace_ent)->ad_classtype == qk::ad_CT_FUNCBREAK)
		{
			if (E (G->trace_ent)->style == qk::ad_BTYPE_WOOD)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_WOOD), 1.0f, qk::ATTN_NORM);
				return;
			}
			if (E (G->trace_ent)->style == qk::ad_BTYPE_GLASS)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_GLASS), 1.0f, qk::ATTN_NORM);
				return;
			}
			if (E (G->trace_ent)->style == qk::ad_BTYPE_METAL)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_METAL), 1.0f, qk::ATTN_NORM);
				return;
			}
			if (E (G->trace_ent)->style == qk::ad_BTYPE_FLESH)
			{
				qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_FLESH), 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_STONE), 1.0f, qk::ATTN_NORM);
			return;
		}
		if (!(E (G->trace_ent)->ad_classtype == qk::ad_CT_FUNCPUSHABLE))
		{
			return;
		}
		if (E (G->trace_ent)->style == qk::ad_PTYPE_WOOD)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_WOOD), 1.0f, qk::ATTN_NORM);
			return;
		}
		if (E (G->trace_ent)->style == qk::ad_PTYPE_GLASS)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_GLASS), 1.0f, qk::ATTN_NORM);
			return;
		}
		if (E (G->trace_ent)->style == qk::ad_PTYPE_METAL)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_METAL), 1.0f, qk::ATTN_NORM);
			return;
		}
		qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_STONE), 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_STONE), 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
}

// ad/ad_weapons.qc:178
void ad_ClearMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClearMultiDamage);
	G->ad_multi_ent = G->world;
	G->ad_multi_damage = 0.0f;
}

// ad/ad_weapons.qc:185
void ad_ApplyMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ApplyMultiDamage);
	if (!G->ad_multi_ent)
	{
		return;
	}
	if (E (G->ad_multi_ent)->ad_resist_shells > 0.0f)
	{
		G->ad_multi_damage = qc::ad_Resist_Damage (G->ad_multi_ent, qk::IT_SHELLS, G->ad_multi_damage);
	}
	float ad_temp_classgroup = E (G->self)->ad_classgroup;
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_PROJSHELLS);
	qc::ad_T_Damage (G->ad_multi_ent, G->self, G->self, G->ad_multi_damage, qk::ad_DAMARMOR);
	game::self ().set (&qfields::ad_classgroup, ad_temp_classgroup);
}

// ad/ad_weapons.qc:204
void ad_AddMultiDamage (Ent ad_hit, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_AddMultiDamage);
	if (!ad_hit)
	{
		return;
	}
	if (ad_hit != G->ad_multi_ent)
	{
		qc::ad_ApplyMultiDamage ();
		G->ad_multi_damage = ad_damage;
		G->ad_multi_ent = ad_hit;
		return;
	}
	G->ad_multi_damage = G->ad_multi_damage + ad_damage;
}

// ad/ad_weapons.qc:217
void ad_MarkAttack (glm::vec3 ad_org, float ad_marker_time)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_MarkAttack);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_DEVMARKER);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_NONE);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_IMPACT));
	G->ad_newmis.set (&qfields::skin, qbi::rint (qbi::random () * 7.0f));
	bi::setorigin (G->ad_newmis, ad_org);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	G->ad_newmis.set (&qfields::nextthink, G->time + ad_marker_time);
}

// ad/ad_weapons.qc:232
void ad_TraceAttack (float ad_damage, glm::vec3 ad_dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_TraceAttack);
	float t90 = qc::ad_crandom ();
	glm::vec3 v0 = ad_dir + (G->v_up * t90);
	float t91 = qc::ad_crandom ();
	glm::vec3 ad_vel = qbi::normalize (v0 + (G->v_right * t91));
	ad_vel = ad_vel + (2.0f * G->trace_plane_normal);
	ad_vel = ad_vel * 200.0f;
	glm::vec3 ad_org = G->trace_endpos - (ad_dir * 4.0f);
	// AD support: a lamp of a light texture struck (shootlights, vr_shootlights.cpp)
	if (G->trace_fraction < 1.0f)
		qvr::shootlights::bullet (G->trace_endpos, qbi::normalize (ad_vel), ad_damage, G->trace_ent.ed ());
	if (!QI (qc::ad_check_skycontent (game::self (), ad_org)))
	{
		if (E (G->trace_ent)->takedamage != 0.0f)
		{
			if (E (G->trace_ent)->ad_resist_shells > 0.0f)
			{
				qc::ad_Resist_Shells (G->trace_ent, ad_org, ad_vel, ad_damage);
			}
			else if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) != 0.0f)
			{
				qc::ad_SpawnBlood (G->trace_ent, ad_org, ad_vel * 0.200000003f, ad_damage * 2.0f);
			}
			else
			{
				qc::ad_SpawnBlood (G->trace_ent, ad_org, ad_vel * 0.200000003f, ad_damage);
			}
			qc::ad_AddMultiDamage (G->trace_ent, ad_damage);
			if (!(E (G->trace_ent)->ad_classtype == qk::ad_CT_TARGETDUMMY))
			{
				return;
			}
			qc::ad_MarkAttack (ad_org, E (G->trace_ent)->wait);
			return;
		}
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
		qc::WriteCoord (to::everyoneLossy (), ad_org.x);
		qc::WriteCoord (to::everyoneLossy (), ad_org.y);
		qc::WriteCoord (to::everyoneLossy (), ad_org.z);
	}
}

// ad/ad_weapons.qc:272
void ad_FireBullets (float ad_shotcount, glm::vec3 ad_spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FireBullets);
	glm::vec3 ad_src, ad_dir, v0;
	if ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		bi::makevectors (E (G->self)->v_angle);
		ad_src = E (G->self)->origin + (G->v_forward * 10.0f);
		ad_src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
		if (G->ad_autoaim_cvar < 1.0f)
		{
			ad_dir = qc::aim (G->self, qk::ad_SPEED_PLAYAIM);
		}
		else
		{
			ad_dir = qbi::normalize (G->v_forward * qk::ad_SPEED_PLAYAIM);
		}
	}
	else
	{
		bi::makevectors (E (G->self)->angles);
		v0 = E (G->self)->origin;
		ad_src = v0 + qc::ad_attack_vector (E (G->self)->ad_attack_offset);
		if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			ad_dir = qbi::normalize (E (E (G->self)->enemy)->origin - ad_src);
		}
		else
		{
			ad_dir = E (E (G->self)->enemy)->origin - (E (E (G->self)->enemy)->velocity * 0.200000003f);
			ad_dir = qbi::normalize (ad_dir - ad_src);
			// AD support: aim cone: bent to the shooter's facing (vr_aimcone.qc)
		}
		ad_dir = qc::VR_AimCone_Bend (game::self (), ad_dir, qk::VR_AIM_NARROW);
	}
	qc::ad_ClearMultiDamage ();
	while (frame.turn () && (ad_shotcount > 0.0f))
	{
		float t1 = qc::ad_crandom () * ad_spread.x;
		v0 = ad_dir + (t1 * G->v_right);
		t1 = qc::ad_crandom () * ad_spread.y;
		glm::vec3 ad_direction = v0 + (t1 * G->v_up);
		bi::traceline (ad_src, ad_src + (ad_direction * 2048.0f), 0.0f, G->self);
		if (G->trace_fraction != 1.0f)
		{
			qc::ad_TraceAttack (qk::ad_DAMAGE_SHELL, ad_direction);
		}
		ad_shotcount = ad_shotcount - 1.0f;
	}
	qc::ad_ApplyMultiDamage ();
}

// ad/ad_weapons.qc:313
void ad_W_FireShotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireShotgun);
	glm::vec3 ad_spread_pat;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (G->self)->ammo_shells < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	if (!QI (qc::ad_query_configflag (qk::ad_SVR_SHOTGPROJ)))
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_sg2_wav, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_sg1_wav, 1.0f, qk::ATTN_NORM);
	}
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	QSETF (G->self, fld::punchangle_x, 505560, -2.0f);
	// reset weaponframe
	game::playFrame (game::Fn (fnum::ad_player_sgreset));
	float t0 = E (G->self)->ammo_shells - 1.0f;
	game::self ().set (&qfields::ammo_shells, t0);
	game::self ().set (&qfields::currentammo, t0);
	if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTSHARP) != 0.0f)
	{
		ad_spread_pat = qk::ad_SPREAD_SG2;
	}
	else
	{
		ad_spread_pat = qk::ad_SPREAD_SG;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_SHOTGPROJ) != 0.0f)
	{
		qc::ad_FireBullets (qk::ad_QUANTITY_SG, ad_spread_pat);
		// Shell casings
		qc::ad_Launch_ShellCasing (game::self (), 1.0f);
		return;
	}
	qc::ad_Launch_Shells (game::self (), qk::ad_QUANTITY_SG, ad_spread_pat, qk::ad_CT_PROJ_SG);
	// Shell casings
	qc::ad_Launch_ShellCasing (game::self (), 1.0f);
}

// ad/ad_weapons.qc:352
void ad_W_FireSuperShotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireSuperShotgun);
	float ad_ssg_qty;
	glm::vec3 ad_spread_pat;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (G->self)->ammo_shells < 2.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	// Special view angle for the player
	bi::makevectors (E (G->self)->v_angle);
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)))
	{
		game::self ().set (&qfields::velocity, E (G->self)->velocity - (G->v_forward * 35.0f));
	}
	if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) ||
	    !qc::ad_query_configflag (qk::ad_SVR_SHOTGPROJ))
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_ssg2_wav, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_ssg1_wav, 1.0f, qk::ATTN_NORM);
	}
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.699999988f);
	QSETF (G->self, fld::punchangle_x, 505642, -4.0f);
	// reset weaponframe
	game::playFrame (game::Fn (fnum::ad_player_ssgreset));
	// Standard shell casings quantity
	float ad_shell_qty = 2.0f;
	if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f)
	{
		if (E (G->self)->ammo_shells < 3.0f)
		{
			game::self ().set (&qfields::ammo_shells, 0.0f);
			ad_ssg_qty = qk::ad_QUANTITY_SSG;
		}
		else
		{
			ad_shell_qty = 3.0f;
			game::self ().set (&qfields::ammo_shells, E (G->self)->ammo_shells - 3.0f);
			ad_ssg_qty = qk::ad_QUANTITY_WM;
		}
	}
	else
	{
		game::self ().set (&qfields::ammo_shells, E (G->self)->ammo_shells - 2.0f);
		ad_ssg_qty = qk::ad_QUANTITY_SSG;
	}
	game::self ().set (&qfields::currentammo, E (G->self)->ammo_shells);
	if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTSHARP) != 0.0f)
	{
		ad_spread_pat = qk::ad_SPREAD_SSG2;
	}
	else
	{
		ad_spread_pat = qk::ad_SPREAD_SSG;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_SHOTGPROJ) != 0.0f)
	{
		// Hit-scan
		qc::ad_FireBullets (ad_ssg_qty, ad_spread_pat);
		qc::ad_Launch_ShellCasing (game::self (), ad_shell_qty);
		return;
	}
	qc::ad_Launch_Shells (game::self (), ad_ssg_qty, ad_spread_pat, qk::ad_CT_PROJ_SSG);
	qc::ad_Launch_ShellCasing (game::self (), ad_shell_qty);
}

// ad/ad_weapons.qc:418
void ad_W_FireSpikes (float, float ad_ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireSpikes);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_dir;
	if (self->ammo_nails < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	QSETF (G->self, fld::ad_attack_finished, 505707, G->time + 0.200000003f);
	QSETF (G->self, fld::punchangle_x, 505709, -2.0f);
	bi::makevectors (self->v_angle);
	const float nailSpeed = 1000.0f * projectile::nailScale;
	// if (ad_autoaim_cvar < 1) ad_dir = aim(self, ad_SPEED_PLAYSPIKE);
	if (G->ad_autoaim_cvar < 1.0f)
	{
		ad_dir = qc::aim (G->self, nailSpeed);
		// else ad_dir = normalize(v_forward * ad_SPEED_PLAYSPIKE);
	}
	else
	{
		ad_dir = qbi::normalize (G->v_forward * nailSpeed);
	}
	if ((self->ammo_nails > 1.0f) && (self->weapon == qk::IT_SUPER_NAILGUN))
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
		t0 = self->ammo_nails - 2.0f;
		self.set (&qfields::ammo_nails, t0);
		self.set (&qfields::currentammo, t0);
		ad_org = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_right * ad_ox);
		// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_SNG, ad_SPEED_PLAYSPIKE);
		qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_SNG, nailSpeed);
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_rocket1i_wav, 1.0f, qk::ATTN_NORM);
	t0 = self->ammo_nails - 1.0f;
	self.set (&qfields::ammo_nails, t0);
	self.set (&qfields::currentammo, t0);
	ad_org = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_right * ad_ox);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_NG, ad_SPEED_PLAYSPIKE);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_NG, nailSpeed);
}

// ad/ad_weapons.qc:469
void ad_W_FireGrenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireGrenade);
	const Ent self = game::self ();
	glm::vec3 ad_dir;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (self->ammo_rockets < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	float t1 = self->ammo_rockets - 1.0f;
	self.set (&qfields::ammo_rockets, t1);
	self.set (&qfields::currentammo, t1);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_grenade_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	self.set (&qfields::ad_attack_finished, G->time + 0.600000024f);
	QSETF (G->self, fld::punchangle_x, 505803, -2.0f);
	// reset weaponframe
	game::playFrame (game::Fn (fnum::ad_player_grenreset), self);
	bi::makevectors (self->v_angle);
	if (self->v_angle.x != 0.0f)
	{
		glm::vec3 v0 = (G->v_forward * qk::ad_SPEED_PLAYGRENADE) + (G->v_up * qk::ad_ELEV_ZAXIS);
		float t90 = qc::ad_crandom ();
		v0 = v0 + ((t90 * G->v_right) * 10.0f);
		float t91 = qc::ad_crandom ();
		ad_dir = v0 + ((t91 * G->v_up) * 10.0f);
	}
	else
	{
		if (G->ad_autoaim_cvar < 1.0f)
		{
			ad_dir = qc::aim (G->self, qk::ad_SPEED_PLAYAIM);
		}
		else
		{
			ad_dir = qbi::normalize (G->v_forward * qk::ad_SPEED_PLAYGRENADE);
		}
		ad_dir = ad_dir * qk::ad_SPEED_PLAYGRENADE;
		ad_dir.z = qk::ad_ELEV_ZAXIS;
	}
	glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
	qc::ad_Launch_Grenade (self, self->origin, ad_dir, ad_avel, qk::ad_CT_PROJ_GL);
}

// ad/ad_weapons.qc:504
void ad_W_FireRocket ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireRocket);
	const Ent self = game::self ();
	glm::vec3 ad_dir;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (self->ammo_rockets < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	float t0 = self->ammo_rockets - 1.0f;
	self.set (&qfields::ammo_rockets, t0);
	self.set (&qfields::currentammo, t0);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_sgun1_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	self.set (&qfields::ad_attack_finished, G->time + 0.800000012f);
	QSETF (G->self, fld::punchangle_x, 505875, -2.0f);
	// reset weaponframe
	game::playFrame (game::Fn (fnum::ad_player_rockreset), self);
	bi::makevectors (self->v_angle);
	glm::vec3 ad_org = (self->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	if (G->ad_autoaim_cvar < 1.0f)
	{
		ad_dir = qc::aim (G->self, qk::ad_SPEED_RLPLAYER);
	}
	else
	{
		ad_dir = qbi::normalize (G->v_forward * qk::ad_SPEED_RLPLAYER);
	}
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_ROCKET, qk::ad_SPEED_RLPLAYER);
}

// ad/ad_weapons.qc:533
void ad_W_FirePlasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FirePlasma);
	glm::vec3 ad_dir;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (G->self)->ammo_cells < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	if (E (G->self)->waterlevel > 1.0f)
	{
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTAIRTANK) != 0.0f)
		{
			float ad_cells = E (G->self)->ammo_cells;
			game::self ().set (&qfields::ammo_cells, 0.0f);
			qc::ad_W_SetCurrentAmmo (G->self);
			qc::ad_PlayBlastBeltSound (G->self);
			qc::ad_T_RadiusDamage (G->self, G->self, 35.0f * ad_cells, G->self, qk::ad_IGNORECLASS);
			qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->health * 0.5f, qk::ad_NOARMOR);
			return;
		}
		game::self ().set (&qfields::ad_attack_finished, G->time + 0.200000003f);
		qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_MISFIRE), 1.0f, qk::ATTN_NORM);
		return;
	}
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.200000003f);
	QSETF (G->self, fld::punchangle_x, 505958, -2.0f);
	bi::makevectors (E (G->self)->v_angle);
	if (G->ad_autoaim_cvar < 1.0f)
	{
		ad_dir = qc::aim (G->self, qk::ad_SPEED_PLAYPLASMA);
	}
	else
	{
		ad_dir = qbi::normalize (G->v_forward * qk::ad_SPEED_PLAYPLASMA);
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_plasma_fire_wav, 1.0f, qk::ATTN_NORM);
	float t0 = E (G->self)->ammo_cells - 1.0f;
	game::self ().set (&qfields::ammo_cells, t0);
	game::self ().set (&qfields::currentammo, t0);
	glm::vec3 ad_org = (E (G->self)->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	qc::ad_launch_plasma (game::self (), ad_org, ad_dir, qk::ad_CT_PLAYER, qk::ad_SPEED_PLAYPLASMA);
}

// ad/ad_weapons.qc:592
void ad_LightningDamage (glm::vec3 ad_lstart, glm::vec3 ad_lfinish, Ent ad_lsource, float ad_ldamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LightningDamage);
	float ad_lighthit = 0.0f;
	float ad_loffset = 8.0f;
	// QVR: a bolt into water electrifies its surface (weapons.qc)
	qc::VR_LGWater_Zap (ad_lstart, ad_lfinish);
	// QVR: and on a surface leaves a lasting burn
	qc::VR_Lightning_Burn (game::self (), ad_lstart, ad_lfinish);
	bi::traceline (ad_lstart, ad_lfinish, 0.0f, ad_lsource);
	// AD support: the beam's end on a lamp of a light texture (shootlights, vr_shootlights.cpp)
	if (G->trace_fraction < 1.0f)
		qvr::shootlights::projectile (G->trace_endpos, ad_lfinish - ad_lstart, ad_ldamage, G->trace_ent.ed ());
	if (E (G->trace_ent)->takedamage > qk::DAMAGE_NO)
	{
		ad_lighthit = 1.0f;
	}
	else
	{
		glm::vec3 ad_lightdir = ad_lfinish - ad_lstart;
		bi::makevectors (ad_lightdir);
		glm::vec3 ad_spot1 = ad_lstart + (G->v_right * ad_loffset);
		glm::vec3 ad_spot2 = ad_lfinish + (G->v_right * ad_loffset);
		bi::traceline (ad_spot1, ad_spot2, 0.0f, ad_lsource);
		if (E (G->trace_ent)->takedamage > qk::DAMAGE_NO)
		{
			ad_lighthit = 1.0f;
		}
		else
		{
			ad_spot1 = ad_lstart - (G->v_right * ad_loffset);
			ad_spot2 = ad_lfinish - (G->v_right * ad_loffset);
			bi::traceline (ad_spot1, ad_spot2, 0.0f, ad_lsource);
			if (E (G->trace_ent)->takedamage > qk::DAMAGE_NO)
			{
				ad_lighthit = 1.0f;
			}
			else
			{
				ad_spot1 = ad_lstart + (G->v_up * ad_loffset);
				ad_spot2 = ad_lfinish + (G->v_up * ad_loffset);
				bi::traceline (ad_spot1, ad_spot2, 0.0f, ad_lsource);
				if (E (G->trace_ent)->takedamage > qk::DAMAGE_NO)
				{
					ad_lighthit = 1.0f;
				}
				else
				{
					ad_spot1 = ad_lstart - (G->v_up * ad_loffset);
					ad_spot2 = ad_lfinish - (G->v_up * ad_loffset);
					bi::traceline (ad_spot1, ad_spot2, 0.0f, ad_lsource);
					if (E (G->trace_ent)->takedamage > qk::DAMAGE_NO)
					{
						ad_lighthit = 1.0f;
					}
				}
			}
		}
	}
	if (ad_lighthit != 0.0f)
	{
		if (qc::ad_ai_immunebreakable (G->self, G->trace_ent) != 0.0f)
		{
			if (E (G->self)->ad_lightning_timer < G->time)
			{
				game::self ().set (&qfields::ad_lightning_timer, G->time + 0.300000012f);
				qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE, G->trace_endpos, qstr::empty);
			}
			qc::ad_SpawnProjectileSmoke (G->trace_endpos, 200.0f, 50.0f, 150.0f);
		}
		else if (E (G->trace_ent)->ad_resist_cells > 0.0f)
		{
			ad_ldamage = qc::ad_Resist_Damage (G->trace_ent, qk::IT_CELLS, ad_ldamage);
			qc::ad_Resist_Lightning (game::self (), G->trace_ent, G->trace_endpos);
			if (ad_ldamage > 0.0f)
			{
				qc::ad_T_Damage (G->trace_ent, ad_lsource, ad_lsource, ad_ldamage, qk::ad_DAMARMOR);
			}
		}
		else
		{
			qc::ad_SpawnBlood (G->trace_ent, G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), ad_ldamage * 4.0f);
			qc::ad_T_Damage (G->trace_ent, ad_lsource, ad_lsource, ad_ldamage, qk::ad_DAMARMOR);
		}
		if (E (G->trace_ent)->ad_reflectlightning != 0.0f)
		{
			qc::ad_LightningReflection (G->trace_endpos, G->trace_ent, ad_ldamage * 0.5f);
		}
	}
}

// ad/ad_weapons.qc:675
void ad_LightningReflection (glm::vec3 ad_lstart, Ent ad_lsource, float ad_ldamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LightningReflection);
	glm::vec3 ad_lfinish = ad_lstart + qc::ad_vecrand (0.0f, 1000.0f, 1.0f);
	bi::traceline (ad_lstart, ad_lfinish, 0.0f, ad_lsource);
	if (qbi::random () < 0.5f)
	{
		glm::vec3 ad_dir = qbi::normalize (G->trace_endpos - ad_lstart);
		qc::ad_launch_plasma (game::self (), ad_lstart, ad_dir, qk::ad_CT_REFLECTLIGHT, qk::ad_SPEED_REFLECTION);
		return;
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	qc::WriteEntity (to::everyoneLossy (), ad_lsource);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteCoord (to::everyoneLossy (), ad_lstart.x);
	qc::WriteCoord (to::everyoneLossy (), ad_lstart.y);
	qc::WriteCoord (to::everyoneLossy (), ad_lstart.z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	qc::ad_LightningDamage (ad_lstart, G->trace_endpos, G->world, ad_ldamage);
}

// ad/ad_weapons.qc:711
void ad_PlayerLightningDamage (glm::vec3 ad_p1, glm::vec3 ad_p2, Ent ad_from, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayerLightningDamage);
	glm::vec3 ad_f = ad_p2 - ad_p1;
	qbi::normalize (ad_f);
	ad_f.x = 0.0f - ad_f.y;
	ad_f.y = ad_f.x;
	ad_f.z = 0.0f;
	ad_f = ad_f * 16.0f;
	int ad_e2 = G->world.ofs ();
	int ad_e1 = G->world.ofs ();
	float ad_lighthit = 0.0f;
	bi::traceline (ad_p1, ad_p2, 0.0f, G->self);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		ad_lighthit = 1.0f;
		if (E (G->self)->ad_classtype == qk::ad_CT_PLAYER)
		{
			if (E (G->other)->ad_classtype == qk::ad_CT_PLAYER)
			{
				QSETF (G->trace_ent, fld::velocity_z, 506219, E (G->trace_ent)->velocity.z + 400.0f);
			}
		}
	}
	else
	{
		ad_e1 = G->trace_ent.ofs ();
		bi::traceline (ad_p1 + ad_f, ad_p2 + ad_f, 0.0f, G->self);
		if ((G->trace_ent.ofs () != ad_e1) && E (G->trace_ent)->takedamage)
		{
			ad_lighthit = 1.0f;
		}
		else
		{
			ad_e2 = G->trace_ent.ofs ();
			bi::traceline (ad_p1 - ad_f, ad_p2 - ad_f, 0.0f, G->self);
			if ((G->trace_ent.ofs () != ad_e1) && (G->trace_ent.ofs () != ad_e2) && E (G->trace_ent)->takedamage)
			{
				ad_lighthit = 1.0f;
			}
		}
	}
	if (ad_lighthit != 0.0f)
	{
		if (E (G->trace_ent)->ad_resist_cells > 0.0f)
		{
			ad_damage = qc::ad_Resist_Damage (G->trace_ent, qk::IT_CELLS, ad_damage);
			qc::ad_Resist_Lightning (game::self (), G->trace_ent, G->trace_endpos);
			if (ad_damage > 0.0f)
			{
				float ad_temp_classgroup = E (ad_from)->ad_classgroup;
				ad_from.set (&qfields::ad_classgroup, qk::ad_CG_PROJCELLS);
				qc::ad_T_Damage (G->trace_ent, ad_from, ad_from, ad_damage, qk::ad_DAMARMOR);
				ad_from.set (&qfields::ad_classgroup, ad_temp_classgroup);
			}
		}
		else
		{
			qc::ad_SpawnBlood (G->trace_ent, G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), ad_damage * 4.0f);
			qc::ad_T_Damage (G->trace_ent, ad_from, ad_from, ad_damage, qk::ad_DAMARMOR);
		}
		if (E (G->trace_ent)->ad_reflectlightning != 0.0f)
		{
			qc::ad_LightningReflection (G->trace_endpos, G->trace_ent, ad_damage * 0.5f);
		}
	}
}

// ad/ad_weapons.qc:800
void ad_W_FireLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireLightning);
	if (E (G->self)->ammo_cells < 1.0f)
	{
		qc::ad_forceweaponswitch (0.200000003f);
		return;
	}
	if (E (G->self)->waterlevel > 1.0f)
	{
		float ad_cells = E (G->self)->ammo_cells;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		qc::ad_W_SetCurrentAmmo (G->self);
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTAIRTANK) != 0.0f)
		{
			qc::ad_PlayBlastBeltSound (G->self);
			qc::ad_T_RadiusDamage (G->self, G->self, 35.0f * ad_cells, G->self, qk::ad_IGNORECLASS);
			qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->health * 0.5f, qk::ad_NOARMOR);
			return;
		}
		qc::ad_T_RadiusDamage (G->self, G->self, 35.0f * ad_cells, G->world, qk::ad_DAMAGEALL);
		return;
	}
	if (E (G->self)->t_width < G->time)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	float t3 = E (G->self)->ammo_cells - 1.0f;
	game::self ().set (&qfields::ammo_cells, t3);
	game::self ().set (&qfields::currentammo, t3);
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.200000003f);
	QSETF (G->self, fld::punchangle_x, 506368, -2.0f);
	glm::vec3 ad_dir = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::traceline (ad_dir, ad_dir + (G->v_forward * 600.0f), 1.0f, G->self);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteCoord (to::everyoneLossy (), ad_dir.x);
	qc::WriteCoord (to::everyoneLossy (), ad_dir.y);
	qc::WriteCoord (to::everyoneLossy (), ad_dir.z);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
	qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
	qc::ad_PlayerLightningDamage (E (G->self)->origin, G->trace_endpos + (G->v_forward * 4.0f), G->self, qk::ad_DAMAGE_LGPLAYER);
}

// ad/ad_weapons.qc:872
void ad_W_SetCurrentAmmo (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_SetCurrentAmmo);
	if (qc::VR_AD_SetCurrentAmmo (ad_targ) != 0.0f)
	{
		return;
	}
	// intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// get out of any weapon firing states
	qc::ad_remoteplayer_run (ad_targ);
	// ad_targ.items = ad_targ.items - ( ad_targ.items & (ad_IT_SHELLS | ad_IT_NAILS | ad_IT_ROCKETS | ad_IT_CELLS) );
	ad_targ.set (&qfields::items, E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)3840.0f));
	if (E (ad_targ)->weapon == qk::IT_AXE)
	{
		ad_targ.set (&qfields::currentammo, 0.0f);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
		{
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_GHOOK));
			return;
		}
		if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
		{
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_UPAXE));
			return;
		}
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_AXE));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_SHOTGUN)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_shells);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_SG));
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_SHELLS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_SUPER_SHOTGUN)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_shells);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f)
		{
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_UPSSG));
		}
		else
		{
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_SSG));
		}
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_SHELLS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_NAILGUN)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_nails);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_NG));
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_NAILS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_SUPER_NAILGUN)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_nails);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_SNG));
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_NAILS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_GRENADE_LAUNCHER)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_rockets);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_GL));
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_ROCKETS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_ROCKET_LAUNCHER)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_rockets);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_RL));
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_ROCKETS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_LIGHTNING)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_cells);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_UPGRADE_LG) != 0.0f)
		{
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_UPLG));
		}
		else
		{
			ad_targ.set (&qfields::weaponmodel, game::Str (G->ad_MODEL_VWEAP_LG));
		}
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_CELLS));
		return;
	}
	// Used on hud as well
	ad_targ.set (&qfields::currentammo, 0.0f);
	// reset before setting model
	ad_targ.set (&qfields::weaponframe, 0.0f);
	// no viewmodel
	ad_targ.set (&qfields::weaponmodel, qstr::empty);
}

// ad/ad_weapons.qc:950
float ad_W_BestWeapon (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_BestWeapon);
	if (((E (ad_targ)->waterlevel < 2.0f) && (E (ad_targ)->ammo_cells > 0.0f)) &&
	    (float)((int)E (ad_targ)->items & (int)qk::IT_LIGHTNING))
	{
		return qk::IT_LIGHTNING;
	}
	if (E (ad_targ)->ammo_nails > 1.0f && (float)((int)E (ad_targ)->items & (int)qk::IT_SUPER_NAILGUN))
	{
		return qk::IT_SUPER_NAILGUN;
	}
	if (E (ad_targ)->ammo_shells > 1.0f && (float)((int)E (ad_targ)->items & (int)qk::IT_SUPER_SHOTGUN))
	{
		return qk::IT_SUPER_SHOTGUN;
	}
	if (E (ad_targ)->ammo_nails > 0.0f && (float)((int)E (ad_targ)->items & (int)qk::IT_NAILGUN))
	{
		return qk::IT_NAILGUN;
	}
	if (E (ad_targ)->ammo_shells > 0.0f && (float)((int)E (ad_targ)->items & (int)qk::IT_SHOTGUN))
	{
		return qk::IT_SHOTGUN;
	}
	if (!QI ((float)((int)E (ad_targ)->items & (int)qk::IT_AXE)))
	{
		return 0.0f;
	}
	return qk::IT_AXE;
}

// ad/ad_weapons.qc:969
float ad_W_CheckNoAmmo (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_CheckNoAmmo);
	if (E (ad_targ)->currentammo > 0.0f)
	{
		return 1.0f;
	}
	if (E (ad_targ)->weapon == qk::IT_AXE)
	{
		return 1.0f;
	}
	ad_targ.set (&qfields::weapon, qc::ad_W_BestWeapon (ad_targ));
	qc::ad_W_SetCurrentAmmo (ad_targ);
	return 0.0f;
}

// ad/ad_weapons.qc:984
void ad_W_Attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_Attack);
	// intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// No weapons available
	if (E (G->self)->weapon == 0.0f)
	{
		return;
	}
	// Out of ammo?
	if (!QI (qc::ad_W_CheckNoAmmo (G->self)))
	{
		return;
	}
	// calculate forward angle for velocity
	bi::makevectors (E (G->self)->v_angle);
	// wake monsters up
	game::self ().set (&qfields::ad_show_hostile, G->time + 1.0f);
	if (E (G->self)->weapon == qk::IT_AXE)
	{
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
		{
			game::playFrame (game::Fn (fnum::ad_player_grapple1));
			return;
		}
		if (qbi::random () < 0.5f)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_SWIPE1), 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_AXE_SWIPE2), 1.0f, qk::ATTN_NORM);
		}
		game::self ().set (&qfields::lip, E (G->self)->ad_meleeattack);
		while (frame.turn () && (E (G->self)->ad_meleeattack == E (G->self)->lip))
		{
			game::self ().set (&qfields::lip, qbi::rint (qbi::random () * 4.4000001f));
		}
		game::self ().set (&qfields::ad_meleeattack, E (G->self)->lip);
		switch (qcpp_case (E (G->self)->ad_meleeattack))
		{
			case 0:
				game::playFrame (game::Fn (fnum::ad_player_axe1));
				break;
			case 1:
				game::playFrame (game::Fn (fnum::ad_player_axeb1));
				break;
			case 2:
				game::playFrame (game::Fn (fnum::ad_player_axec1));
				break;
			case 3:
				game::playFrame (game::Fn (fnum::ad_player_axed1));
				break;
			default:
				game::playFrame (game::Fn (fnum::ad_player_axee1));
				break;
		}
		game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
		return;
	}
	if (E (G->self)->weapon == qk::IT_SHOTGUN)
	{
		game::playFrame (game::Fn (fnum::ad_player_sg1));
		return;
	}
	if (E (G->self)->weapon == qk::IT_SUPER_SHOTGUN)
	{
		game::playFrame (game::Fn (fnum::ad_player_supersg1));
		return;
	}
	if (E (G->self)->weapon == qk::IT_NAILGUN)
	{
		game::playFrame (game::Fn (fnum::ad_player_nail1));
		return;
	}
	if (E (G->self)->weapon == qk::IT_SUPER_NAILGUN)
	{
		game::playFrame (game::Fn (fnum::ad_player_snail1));
		return;
	}
	if (E (G->self)->weapon == qk::IT_GRENADE_LAUNCHER)
	{
		game::playFrame (game::Fn (fnum::ad_player_grenade1));
		return;
	}
	if (E (G->self)->weapon == qk::IT_ROCKET_LAUNCHER)
	{
		game::playFrame (game::Fn (fnum::ad_player_rocket1));
		return;
	}
	if (E (G->self)->weapon == qk::IT_LIGHTNING)
	{
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_UPGRADE_LG) != 0.0f)
		{
			game::playFrame (game::Fn (fnum::ad_player_plasma1));
			return;
		}
		game::playFrame (game::Fn (fnum::ad_player_light1));
		qc::sound (G->self, qk::CHAN_AUTO, qstr::weapons_lstart_wav, 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_weapons.qc:1038
void ad_W_ChangeWeapon (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_ChangeWeapon);
	[[maybe_unused]] float ad_it;
	float ad_fl = F (77245); // (read before written on a path: the VM's slot)
	// intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	ad_it = E (ad_targ)->items;
	float ad_am = 0.0f;
	switch (qcpp_case (E (ad_targ)->impulse))
	{
		case 1:
			ad_fl = qk::IT_AXE;
			break;
		case 2:
			ad_fl = qk::IT_SHOTGUN;
			if (E (ad_targ)->ammo_shells < 1.0f)
			{
				ad_am = 1.0f;
			}
			break;
		case 3:
			ad_fl = qk::IT_SUPER_SHOTGUN;
			if (E (ad_targ)->ammo_shells < 2.0f)
			{
				ad_am = 1.0f;
			}
			break;
		case 4:
			ad_fl = qk::IT_NAILGUN;
			if (E (ad_targ)->ammo_nails < 1.0f)
			{
				ad_am = 1.0f;
			}
			break;
		case 5:
			ad_fl = qk::IT_SUPER_NAILGUN;
			if (E (ad_targ)->ammo_nails < 2.0f)
			{
				ad_am = 1.0f;
			}
			break;
		case 6:
			ad_fl = qk::IT_GRENADE_LAUNCHER;
			if (E (ad_targ)->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
			break;
		case 7:
			ad_fl = qk::IT_ROCKET_LAUNCHER;
			if (E (ad_targ)->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
			break;
		case 8:
			ad_fl = qk::IT_LIGHTNING;
			if (E (ad_targ)->ammo_cells < 1.0f)
			{
				ad_am = 1.0f;
			}
			// Clear impulse
			break;
	}
	ad_targ.set (&qfields::impulse, 0.0f);
	if (!QI ((float)((int)E (ad_targ)->items & (int)ad_fl)))
	{
		if ((float)((int)ad_fl & (int)qk::IT_AXE) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_axe_available_nl);
			return;
		}
		if ((float)((int)ad_fl & (int)qk::IT_SHOTGUN) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_shotgun_available_nl);
			return;
		}
		if ((float)((int)ad_fl & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_super_shotgun_available_nl);
			return;
		}
		if ((float)((int)ad_fl & (int)qk::IT_NAILGUN) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_nailgun_available_nl);
			return;
		}
		if ((float)((int)ad_fl & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_super_nailgun_available_nl);
			return;
		}
		if ((float)((int)ad_fl & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_grenade_launcher_available_nl);
			return;
		}
		if ((float)((int)ad_fl & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
		{
			qc::sprint (ad_targ, qstr::no_rocket_launcher_available_nl);
			return;
		}
		if (!((float)((int)ad_fl & (int)qk::IT_LIGHTNING) != 0.0f))
		{
			return;
		}
		qc::sprint (ad_targ, qstr::no_lightning_gun_available_nl);
		return;
	}
	if (ad_am != 0.0f)
	{
		qc::sprint (ad_targ, qstr::not_enough_ammo_nl);
		return;
	}
	// Switch to weapon (internal number)
	ad_targ.set (&qfields::weapon, ad_fl);
	qc::ad_W_SetCurrentAmmo (ad_targ);
}

// ad/ad_weapons.qc:1103
void ad_CycleWeaponCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleWeaponCommand);
	const Ent self = game::self ();
	float ad_am, t1;
	int t0;
	// reset impulse
	self.set (&qfields::impulse, 0.0f);
	// intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// No weapons available
	if (self->weapon == 0.0f)
	{
		return;
	}
	do
	{
		frame.loop ();
		ad_am = 0.0f;
		if (self->weapon == qk::IT_LIGHTNING)
		{
			self.set (&qfields::weapon, qk::IT_AXE);
		}
		else if (self->weapon == qk::IT_AXE)
		{
			self.set (&qfields::weapon, qk::IT_SHOTGUN);
			if (self->ammo_shells < 1.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_SHOTGUN)
		{
			self.set (&qfields::weapon, qk::IT_SUPER_SHOTGUN);
			if (self->ammo_shells < 2.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_SUPER_SHOTGUN)
		{
			t0 = QI (qc::ad_query_configflag (qk::ad_SVR_MWHEELSKIP) != 0.0f);
			if (t0)
			{
				self.set (&qfields::weapon, qk::IT_NAILGUN);
				if (self->ammo_nails < 1.0f)
				{
					ad_am = 1.0f;
				}
			}
			else
			{
				t0 = QI ((float)((int)self->items & (int)qk::IT_SUPER_NAILGUN));
				t1 = QF (t0) != 0.0f;
				if (QI (t1))
				{
					t1 = (float)((int)self->items & (int)qk::IT_NAILGUN);
				}
				if (QF (t0) && t1)
				{
					self.set (&qfields::weapon, qk::IT_SUPER_NAILGUN);
					if (self->ammo_nails < 2.0f)
					{
						ad_am = 1.0f;
					}
				}
				else
				{
					self.set (&qfields::weapon, qk::IT_NAILGUN);
					if (self->ammo_nails < 1.0f)
					{
						ad_am = 1.0f;
					}
				}
			}
		}
		else if (self->weapon == qk::IT_NAILGUN)
		{
			self.set (&qfields::weapon, qk::IT_SUPER_NAILGUN);
			if (self->ammo_nails < 2.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_SUPER_NAILGUN)
		{
			self.set (&qfields::weapon, qk::IT_GRENADE_LAUNCHER);
			if (self->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_GRENADE_LAUNCHER)
		{
			self.set (&qfields::weapon, qk::IT_ROCKET_LAUNCHER);
			if (self->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_ROCKET_LAUNCHER)
		{
			self.set (&qfields::weapon, qk::IT_LIGHTNING);
			if (self->ammo_cells < 1.0f)
			{
				ad_am = 1.0f;
			}
		}
		t0 = QI ((float)((int)self->items & (int)self->weapon));
	} while (!(QF (t0) && (!ad_am)));
	qc::ad_W_SetCurrentAmmo (G->self);
}

// ad/ad_weapons.qc:1172
void ad_CycleWeaponReverseCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleWeaponReverseCommand);
	const Ent self = game::self ();
	float ad_am, t1;
	int t0;
	// reset impulse
	self.set (&qfields::impulse, 0.0f);
	// intermission or finale
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// Remote camera active
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// No weapons available
	if (self->weapon == 0.0f)
	{
		return;
	}
	do
	{
		frame.loop ();
		ad_am = 0.0f;
		if (self->weapon == qk::IT_LIGHTNING)
		{
			self.set (&qfields::weapon, qk::IT_ROCKET_LAUNCHER);
			if (self->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_ROCKET_LAUNCHER)
		{
			self.set (&qfields::weapon, qk::IT_GRENADE_LAUNCHER);
			if (self->ammo_rockets < 1.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_GRENADE_LAUNCHER)
		{
			self.set (&qfields::weapon, qk::IT_SUPER_NAILGUN);
			if (self->ammo_nails < 2.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_SUPER_NAILGUN)
		{
			t0 = QI (qc::ad_query_configflag (qk::ad_SVR_MWHEELSKIP) != 0.0f);
			if (t0)
			{
				self.set (&qfields::weapon, qk::IT_NAILGUN);
				if (self->ammo_nails < 1.0f)
				{
					ad_am = 1.0f;
				}
			}
			else
			{
				t0 = QI ((float)((int)self->items & (int)qk::IT_SUPER_NAILGUN));
				t1 = QF (t0) != 0.0f;
				if (QI (t1))
				{
					t1 = (float)((int)self->items & (int)qk::IT_SUPER_SHOTGUN);
				}
				if (QF (t0) && t1)
				{
					self.set (&qfields::weapon, qk::IT_SUPER_SHOTGUN);
					if (self->ammo_shells < 2.0f)
					{
						ad_am = 1.0f;
					}
				}
				else
				{
					self.set (&qfields::weapon, qk::IT_NAILGUN);
					if (self->ammo_nails < 1.0f)
					{
						ad_am = 1.0f;
					}
				}
			}
		}
		else if (self->weapon == qk::IT_NAILGUN)
		{
			self.set (&qfields::weapon, qk::IT_SUPER_SHOTGUN);
			if (self->ammo_shells < 2.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_SUPER_SHOTGUN)
		{
			self.set (&qfields::weapon, qk::IT_SHOTGUN);
			if (self->ammo_shells < 1.0f)
			{
				ad_am = 1.0f;
			}
		}
		else if (self->weapon == qk::IT_SHOTGUN)
		{
			self.set (&qfields::weapon, qk::IT_AXE);
		}
		else if (self->weapon == qk::IT_AXE)
		{
			self.set (&qfields::weapon, qk::IT_LIGHTNING);
			if (self->ammo_cells < 1.0f)
			{
				ad_am = 1.0f;
			}
		}
		t0 = QI ((float)((int)self->items & (int)self->weapon));
	} while (!(QF (t0) && (!ad_am)));
	qc::ad_W_SetCurrentAmmo (G->self);
}

// ad/ad_weapons.qc:1241
void ad_W_WeaponFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_WeaponFrame);
	qc::ad_ImpulseCommands ();
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (E (G->self)->button0 != 0.0f)
	{
		if ((E (G->self)->super_damage_finished > 0.0f) && (E (G->self)->ad_powerup_sound < G->time))
		{
			if (E (G->self)->ad_super_sound < G->time)
			{
				game::self ().set (&qfields::ad_super_sound, G->time + 1.0f);
				QSETF (G->self, fld::ad_powerup_sound, 507204, G->time + 1.0f);
				qc::sound (G->self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTQUAD3), 1.0f, qk::ATTN_NORM);
			}
		}
		if ((E (G->self)->ad_sharpshoot_finished > 0.0f) && (E (G->self)->ad_powerup_sound < G->time))
		{
			if ((E (G->self)->weapon == qk::IT_SHOTGUN) || (E (G->self)->weapon == qk::IT_SUPER_SHOTGUN))
			{
				if (E (G->self)->ad_sharpshooter_sound < G->time)
				{
					game::self ().set (&qfields::ad_sharpshooter_sound, G->time + 0.5f);
					QSETF (G->self, fld::ad_powerup_sound, 507233, G->time + 1.0f);
					qc::sound (G->self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTSHARP3), 1.0f, qk::ATTN_NORM);
				}
			}
		}
		if (E (G->self)->ad_nailpiercer_finished > 0.0f && E (G->self)->ad_powerup_sound < G->time)
		{
			if (E (G->self)->weapon == qk::IT_NAILGUN || E (G->self)->weapon == qk::IT_SUPER_NAILGUN)
			{
				if (E (G->self)->ad_nailpiercer_sound < G->time)
				{
					game::self ().set (&qfields::ad_nailpiercer_sound, G->time + 0.5f);
					game::self ().set (&qfields::ad_powerup_sound, G->time + 1.0f);
					qc::sound (G->self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTNAILP3), 1.0f, qk::ATTN_NORM);
				}
			}
		}
		qc::ad_W_Attack ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
