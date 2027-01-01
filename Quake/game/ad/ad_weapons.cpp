// ad_weapons.cpp -- the game code of QuakeC's ad/ad_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr_beam.h"
#include "game_consts.h"
#include "game_texts.h"
#include "projectile_speeds.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_player.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/weapons.h"
#include "vr/vr_breach.hpp"
#include "vr/vr_shootlights.hpp" // AD support: shootlights (a lamp of a light texture hit)
#include "gview/ad/ad_weapons.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_weapons.qc:178
void ad_ClearMultiDamage ()
{
	QCPP_FN (ad_ClearMultiDamage);
	G->ad_multi_ent = G->world;
	G->ad_multi_damage = 0.0f;
}

// ad/ad_weapons.qc:185
void ad_ApplyMultiDamage ()
{
	QCPP_FN (ad_ApplyMultiDamage);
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
	QCPP_FN (ad_AddMultiDamage);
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
	QCPP_FN (ad_MarkAttack);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_DEVMARKER);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_NONE);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (G->ad_newmis, QS (qk::ad_MODEL_IMPACT));
	G->ad_newmis.set (&qfields::skin, qbi::rint (qbi::random () * 7.0f));
	bi::setorigin (G->ad_newmis, ad_org);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	G->ad_newmis.set (&qfields::nextthink, G->time + ad_marker_time);
}

// ad/ad_weapons.qc:232
void ad_TraceAttack (float ad_damage, glm::vec3 ad_dir)
{
	QCPP_FN (ad_TraceAttack);
	float t90 = qc::ad_crandom ();
	glm::vec3 v0 = ad_dir + (G->v_up * t90);
	float t91 = qc::ad_crandom ();
	glm::vec3 ad_vel = qbi::normalize (v0 + (G->v_right * t91));
	ad_vel = ad_vel + (2.0f * G->trace_plane_normal);
	ad_vel = ad_vel * 200.0f;
	glm::vec3 ad_org = G->trace_endpos - (ad_dir * 4.0f);
	// AD support: a lamp of a light texture struck (shootlights, vr_shootlights.cpp)
	if (G->trace_fraction < 1.0f)
	{
		qvr::shootlights::bullet (G->trace_endpos, qbi::normalize (ad_vel), ad_damage, G->trace_ent.ed ());
		qvr::breach::hit (qvr::breach::Weapon::Pellet,
		                  G->self.ed (),
		                  G->trace_ent.ed (),
		                  G->trace_endpos,
		                  G->trace_plane_normal,
		                  ad_dir,
		                  ad_damage);
	}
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
	QCPP_FN (ad_FireBullets);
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

// ad/ad_weapons.qc:592
void ad_LightningDamage (glm::vec3 ad_lstart, glm::vec3 ad_lfinish, Ent ad_lsource, float ad_ldamage)
{
	QCPP_FN (ad_LightningDamage);
	float ad_lighthit = 0.0f;
	float ad_loffset = 8.0f;
	// QVR: a bolt into water electrifies its surface (weapons.qc)
	qc::VR_LGWater_Zap (ad_lstart, ad_lfinish);
	// QVR: and on a surface leaves a lasting burn
	qc::VR_Lightning_Burn (game::self (), ad_lstart, ad_lfinish);
	bi::traceline (ad_lstart, ad_lfinish, 0.0f, ad_lsource);
	// AD support: the beam's end on a lamp of a light texture (shootlights, vr_shootlights.cpp)
	if (G->trace_fraction < 1.0f)
	{
		qvr::shootlights::projectile (G->trace_endpos, ad_lfinish - ad_lstart, ad_ldamage, G->trace_ent.ed ());
		qvr::breach::hit (qvr::breach::Weapon::Lightning,
		                  ad_lsource.ed (),
		                  G->trace_ent.ed (),
		                  G->trace_endpos,
		                  G->trace_plane_normal,
		                  G->trace_endpos - ad_lstart,
		                  ad_ldamage);
	}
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
				qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE, G->trace_endpos, QS (""));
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
	QCPP_FN (ad_LightningReflection);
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

// ad/ad_weapons.qc:872
void ad_W_SetCurrentAmmo (Ent ad_targ)
{
	QCPP_FN (ad_W_SetCurrentAmmo);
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
			ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_GHOOK));
			return;
		}
		if ((float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
		{
			ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_UPAXE));
			return;
		}
		ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_AXE));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_SHOTGUN)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_shells);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_SG));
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
			ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_UPSSG));
		}
		else
		{
			ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_SSG));
		}
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_SHELLS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_NAILGUN)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_nails);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_NG));
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_NAILS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_SUPER_NAILGUN)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_nails);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_SNG));
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_NAILS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_GRENADE_LAUNCHER)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_rockets);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_GL));
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_ROCKETS));
		return;
	}
	if (E (ad_targ)->weapon == qk::IT_ROCKET_LAUNCHER)
	{
		ad_targ.set (&qfields::currentammo, E (ad_targ)->ammo_rockets);
		// reset before setting model
		ad_targ.set (&qfields::weaponframe, 0.0f);
		ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_RL));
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
			ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_UPLG));
		}
		else
		{
			ad_targ.set (&qfields::weaponmodel, QS (qk::ad_MODEL_VWEAP_LG));
		}
		ad_targ.set (&qfields::items, (float)((int)E (ad_targ)->items | (int)qk::IT_CELLS));
		return;
	}
	// Used on hud as well
	ad_targ.set (&qfields::currentammo, 0.0f);
	// reset before setting model
	ad_targ.set (&qfields::weaponframe, 0.0f);
	// no viewmodel
	ad_targ.set (&qfields::weaponmodel, QS (""));
}

// ad/ad_weapons.qc:950
float ad_W_BestWeapon (Ent ad_targ)
{
	QCPP_FN (ad_W_BestWeapon);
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

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
