// ad_ai_combat.cpp -- the game code of QuakeC's ad/ad_ai_combat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "vr/vr_blastcarve.hpp" // AD support (geomodkinds: AD's blasts carve the world too: qvr::blastcarve::blast)
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_ai_combat.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_gibblast.h"
#include "../vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int ad_plasma_burn = 3461;
constexpr int items = 58;
constexpr int armorvalue = 82;
constexpr int dmg_save = 93;
constexpr int ad_pain_finished = 3035;
constexpr int ad_switchtimer = 3527;
constexpr int ad_pain_finstate = 3491;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_CanDamage = 10202;
constexpr int ad_Killed = 10203;
constexpr int ad_T_Damage = 10204;
constexpr int ad_T_RadiusDamage = 10205;
constexpr int ad_SUB_Null = 9730;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_add_hp_triggers_to_bosses {67608}; // "......... Cannot add HP triggers to bosses!\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hp {67610}; // ") HP ("
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm rp_space_pct_space_lp {67611}; // ") % ("
constexpr game::StrImm second_hp_trigger_high_than_first {67613}; // "......... Second HP % trigger high than first!\n"
constexpr game::StrImm target {67609}; // "Target ("
constexpr game::StrImm trig {67612}; // ") Trig ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_combat.qc:15
float ad_CanDamage (Ent ad_targ, Ent ad_inflictor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CanDamage);
	if (E (ad_targ)->takedamage == qk::DAMAGE_NO)
	{
		return 0.0f;
	}
	if (E (ad_targ)->ad_bsporigin == 1.0f)
	{
		bi::traceline (E (ad_inflictor)->origin, 0.5f * (E (ad_targ)->absmin + E (ad_targ)->absmax), 1.0f, ad_inflictor);
		if (G->trace_fraction == 1.0f)
		{
			return 1.0f;
		}
		if (G->trace_ent == ad_targ)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	bi::traceline (E (ad_inflictor)->origin, E (ad_targ)->origin, 1.0f, ad_inflictor);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (E (ad_inflictor)->origin, E (ad_targ)->origin + glm::vec3 (15.0f, 15.0f, 0.0f), 1.0f, ad_inflictor);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (E (ad_inflictor)->origin, E (ad_targ)->origin + glm::vec3 (-15.0f, -15.0f, 0.0f), 1.0f, ad_inflictor);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (E (ad_inflictor)->origin, E (ad_targ)->origin + glm::vec3 (-15.0f, 15.0f, 0.0f), 1.0f, ad_inflictor);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (E (ad_inflictor)->origin, E (ad_targ)->origin + glm::vec3 (15.0f, -15.0f, 0.0f), 1.0f, ad_inflictor);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_combat.qc:46
void ad_Killed (Ent ad_targ, Ent ad_attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Killed);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	const SelfScope selfScope (ad_targ);
	// Always keep track of what did damage
	game::self ().set (&qfields::ad_activate, ad_attacker);
	int t0 = QI (E (G->self)->movetype == qk::MOVETYPE_PUSH);
	if (!t0)
	{
		t1 = (E (G->self)->movetype == qk::MOVETYPE_NONE) && !(float)((int)E (G->self)->flags & (int)qk::FL_MONSTER);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		// VR: or an explosive box, a loose prop (MOVETYPE_TOSS: ad_misc_explobox_on, vr_explobox_physics)
		t1 = (E (G->self)->ad_classtype == qk::ad_CT_FUNCPUSHABLE) || E (G->self)->ad_classtype == 6650.0f;
	}
	if (QF (t0) || t1)
	{
		QCALLD (E (G->self)->ad_th_die);
	}
	else
	{
		t0 = QI (!E (G->self)->deadflag);
		if (t0)
		{
			t1 = (float)((int)E (G->self)->flags & (int)qk::FL_MONSTER);
			float t2 = t1 != 0.0f;
			if (!QI (t2))
			{
				t2 = (float)((int)E (G->self)->flags & (int)qk::FL_CLIENT);
			}
			t1 = t1 || t2;
		}
		// AD support (mpgame): an infected monster of AD's turns as it dies, as Quake VR's do (Killed): the monster
		// it is infected with rises in its place, never this death (vr_ad_monsters.cpp VR_AD_InfectedTurn)
		if (QF (t0) && t1 && qc::VR_AD_InfectedTurn (game::self (), ad_attacker))
		{
			return;
		}
		if (QF (t0) && t1)
		{
			game::self ().set (&qfields::deadflag, qk::DEAD_DYING);
			// AD support (infectdog): its own death: no longer infected, its body never turns later (combat.cpp Killed's)
			game::self ().set (&qfields::vr_mg3_infected, 0.0f);
			// Enemy dealing final blow
			game::self ().set (&qfields::enemy, ad_attacker);
			if (E (E (G->self)->enemy)->ad_classtype == qk::ad_CT_WORLD)
			{
				game::self ().set (&qfields::enemy, G->self);
			}
			if ((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER) != 0.0f)
			{
				if (E (G->self)->ad_nomonstercount != 0.0f)
				{
					G->total_monsters = G->total_monsters + 1.0f;
					qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
				}
				G->killed_monsters = G->killed_monsters + 1.0f;
				qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
			}
			qc::ad_ClientObituary (G->self, ad_attacker);
			game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
			if ((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER) != 0.0f)
			{
				qc::ad_monster_death_use ();
			}
			qc::VR_AD_Dying (ad_attacker);
			QCALLD (E (G->self)->ad_th_die);
			qc::VR_AD_Died ();
		}
		else
		{
			if (!E (G->self)->deadflag && (E (G->self)->ad_classtype == qk::ad_CT_MONIDSHUB))
			{
				game::self ().set (&qfields::deadflag, qk::DEAD_DEAD);
				G->killed_monsters = G->killed_monsters + 1.0f;
				qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
				QCALLD (E (G->self)->ad_th_die);
			}
		}
	}
}

// ad/ad_ai_combat.qc:116
void ad_T_Damage (Ent ad_targ, Ent ad_inflictor, Ent ad_attacker, float ad_damage, float ad_checkarmor)
{
	QVR_TRACY_SCOPE (tracyZone, "game: ad_T_Damage");
	QCPP_VM ();
	const FnFrame frame (fnum::ad_T_Damage);
	float ad_take, ad_flinch, ad_noarmordmg;
	if (qc::VR_AD_DamageOurs (ad_targ, ad_inflictor, ad_attacker, ad_damage, ad_checkarmor) != 0.0f)
	{
		return;
	}
	if (E (ad_targ)->ad_classtype == qk::ad_CT_WORLD)
	{
		return;
	}
	if (E (ad_targ)->ad_classtype == qk::ad_CT_ENEMYTARGET)
	{
		return;
	}
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER) && (E (ad_targ)->health < 1.0f))
	{
		if (E (ad_targ)->health > E (ad_targ)->ad_gibhealth)
		{
			if (E (ad_inflictor)->ad_classtype == qk::ad_CT_PROJ_SSG)
			{
				ad_take = 1.0f + (qbi::random () * 0.25f);
			}
			else
			{
				ad_take = 1.0f;
			}
			ad_targ.set (&qfields::health, E (ad_targ)->health - (qbi::ceil (ad_damage) * ad_take));
		}
		return;
	}
	if (E (ad_targ)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	G->ad_damage_attacker = ad_attacker;
	if (E (ad_attacker)->super_damage_finished > 0.0f)
	{
		ad_damage = qbi::ceil (ad_damage * 4.0f);
	}
	if (((G->teamplay == 1.0f) && (E (ad_targ)->team > 0.0f)) && E (ad_targ)->team == E (ad_attacker)->team)
	{
		return;
	}
	if (E (ad_targ)->ad_classgroup == qk::ad_CG_ZOMBIE)
	{
		if (E (ad_targ)->watertype == qk::CONTENT_SLIME || E (ad_targ)->watertype == qk::CONTENT_LAVA)
		{
			ad_damage = qbi::fabs (E (ad_targ)->ad_gibhealth * 4.0f);
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_MONBOIL)
		{
			ad_damage = qbi::fabs (E (ad_targ)->ad_gibhealth * 2.0f);
		}
	}
	float t0 = E (ad_attacker)->ad_infightextra;
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER);
	}
	if (t0 && t1)
	{
		ad_damage = qbi::ceil (ad_damage * E (ad_attacker)->ad_infightextra);
	}
	if ((E (ad_inflictor)->ad_classtype == qk::ad_CT_PROJ_PLASMA) &&
	    (float)((int)E (ad_attacker)->flags & (int)qk::FL_CLIENT))
	{
		if (((E (ad_targ)->health - ad_damage) < 0.0f) && (E (ad_attacker)->ad_plasma_burn < G->time) &&
		    (qbi::random () < 0.200000003f))
		{
			QSETF (ad_attacker, fld::ad_plasma_burn, 472384, (G->time + 4.0f) + (qbi::random () * 4.0f));
			if (E (ad_attacker)->super_damage_finished == 0.0f)
			{
				ad_damage = E (ad_targ)->health - E (ad_targ)->ad_gibhealth;
			}
			glm::vec3 v0 = E (ad_targ)->origin - glm::vec3 (0.0f, 0.0f, 16.0f);
			qc::ad_particle_explode (game::self (),
			                         v0,
			                         50.0f + (qbi::random () * 50.0f),
			                         2.0f,
			                         qk::ad_PARTICLE_BURST_BLUE,
			                         qk::ad_PARTICLE_BURST_UPWARD);
			qc::ad_SpawnExplosion (qk::ad_EXPLODE_PLASMA_BIG,
			                       E (ad_inflictor)->origin + glm::vec3 (0.0f, 0.0f, 8.0f),
			                       game::Str (G->ad_SOUND_REXP3));
		}
	}
	if ((E (ad_targ)->ad_classgroup == qk::ad_CG_BREAKABLE) && (float)((int)E (ad_attacker)->flags & (int)qk::FL_MONSTER))
	{
		if (E (ad_targ)->ad_brkmondmg > 0.0f)
		{
			ad_damage = qbi::ceil (ad_damage + E (ad_targ)->ad_brkmondmg);
		}
		// if (ad_checkarmor == ad_DAMSPLASH && ad_targ.flags & ad_FL_CLIENT
	}
	if ((ad_checkarmor == qk::ad_DAMSPLASH) && (float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) &&
	    (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT))
	{
		ad_noarmordmg = 1.0f;
	}
	else
	{
		ad_noarmordmg = 0.0f;
	}
	t0 = (float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT);
	}
	if (t0 && t1 && (float)((int)E (ad_targ)->items & (int)qk::IT_QUAD))
	{
		ad_damage = qbi::ceil (ad_damage * 0.5f);
	}
	t0 = (float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD);
	}
	if (t0 && t1 && (float)((int)E (ad_targ)->items & (int)qk::IT_INVULNERABILITY))
	{
		ad_noarmordmg = 1.0f;
	}
	float ad_save = 0.0f;
	if ((ad_checkarmor == qk::ad_DAMARMOR) || (ad_checkarmor == qk::ad_DAMSPLASH))
	{
		ad_save = qbi::ceil (E (ad_targ)->armortype * ad_damage);
		if (ad_save >= E (ad_targ)->armorvalue)
		{
			ad_save = E (ad_targ)->armorvalue;
			if (ad_noarmordmg == 0.0f)
			{
				// lost all armor
				ad_targ.set (&qfields::armortype, 0.0f);
				// ad_targ.items = ad_targ.items - (ad_targ.items & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3));
				QSETF (ad_targ, fld::items, 472485, E (ad_targ)->items - (float)((int)E (ad_targ)->items & (int)57344.0f));
			}
		}
		if (ad_noarmordmg == 0.0f)
		{
			QSETF (ad_targ, fld::armorvalue, 472491, E (ad_targ)->armorvalue - ad_save);
		}
		ad_take = qbi::ceil (ad_damage - ad_save);
	}
	else
	{
		ad_take = ad_damage;
	}
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ad_targ.set (&qfields::dmg_take, E (ad_targ)->dmg_take + ad_take);
		QSETF (ad_targ, fld::dmg_save, 472508, E (ad_targ)->dmg_save + ad_save);
		ad_targ.set (&qfields::dmg_inflictor, ad_inflictor);
	}
	if ((ad_inflictor != G->world) && (E (ad_targ)->movetype == qk::MOVETYPE_WALK))
	{
		glm::vec3 ad_dir = E (ad_targ)->origin - ((E (ad_inflictor)->absmin + E (ad_inflictor)->absmax) * 0.5f);
		ad_dir = qbi::normalize (ad_dir);
		ad_targ.set (&qfields::velocity, E (ad_targ)->velocity + ((ad_dir * ad_damage) * 8.0f));
	}
	if ((ad_checkarmor == qk::ad_DAMSPLASH) && (float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) &&
	    (float)((int)E (ad_targ)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT))
	{
		qc::ad_PlayBlastBeltSound (ad_targ);
		return;
	}
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_GODMODE) || (E (ad_targ)->ad_invincible_finished >= G->time))
	{
		qc::ad_PlayPentagramSound (ad_targ);
		return;
	}
	qc::VR_AD_KdSave (ad_targ, ad_inflictor);
	ad_targ.set (&qfields::health, E (ad_targ)->health - ad_take);
	qc::VR_AD_Splash (float (ad_checkarmor == qk::ad_DAMSPLASH));
	qc::VR_AD_Hit (ad_targ, ad_inflictor, ad_attacker, ad_take);
	qc::VR_AD_Splash (0.0f);
	if (E (ad_targ)->ad_turrethealth > 0.0f)
	{
		if (E (ad_targ)->ad_bossflag > 0.0f)
		{
			bi::dprint (qstr::cannot_add_hp_triggers_to_bosses);
			ad_targ.set (&qfields::ad_turrethealth2, 0.0f);
			ad_targ.set (&qfields::ad_turrethealth, 0.0f);
			ad_targ.set (&qfields::ad_turrettarget2, qstr::empty);
			ad_targ.set (&qfields::ad_turrettarget, qstr::empty);
		}
		else if ((float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			if (E (ad_targ)->health < (E (ad_targ)->max_health * E (ad_targ)->ad_turrethealth))
			{
				game::dprint (qstr::target,
				              E (ad_targ)->classname,
				              qstr::hp,
				              E (ad_targ)->health,
				              qstr::rp_space_pct_space_lp,
				              E (ad_targ)->ad_turrethealth,
				              qstr::trig,
				              E (ad_targ)->ad_turrettarget,
				              qstr::nl);
				if (QI (QCPP_SNE (E (ad_targ)->ad_turrettarget, qstr::empty)))
				{
					qc::ad_trigger_strs (E (ad_targ)->ad_turrettarget, ad_attacker);
				}
				if (E (ad_targ)->ad_movespeed < 0.0f)
				{
					ad_targ.set (&qfields::ad_movespeed, 1.0f);
				}
				if (E (ad_targ)->ad_turrethealth2 > 0.0f)
				{
					if (E (ad_targ)->ad_turrethealth2 >= E (ad_targ)->ad_turrethealth)
					{
						bi::dprint (qstr::second_hp_trigger_high_than_first);
						ad_targ.set (&qfields::ad_turrethealth2, 0.0f);
						ad_targ.set (&qfields::ad_turrethealth, 0.0f);
						ad_targ.set (&qfields::ad_turrettarget2, qstr::empty);
						ad_targ.set (&qfields::ad_turrettarget, qstr::empty);
					}
					else
					{
						ad_targ.set (&qfields::ad_turrethealth, E (ad_targ)->ad_turrethealth2);
						ad_targ.set (&qfields::ad_turrettarget, E (ad_targ)->ad_turrettarget2);
						// Reset
						ad_targ.set (&qfields::ad_turrethealth2, 0.0f);
					}
				}
				else
				{
					ad_targ.set (&qfields::ad_turrethealth, 0.0f);
					ad_targ.set (&qfields::ad_turrettarget, qstr::empty);
				}
			}
		}
	}
	if (E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJSHELLS)
	{
		if (E (ad_targ)->ad_dmgtimeframe <= G->time)
		{
			ad_targ.set (&qfields::ad_dmgtimeframe, G->time + 0.100000001f);
			ad_targ.set (&qfields::ad_dmgcombined, 0.0f);
		}
		ad_targ.set (&qfields::ad_dmgcombined, E (ad_targ)->ad_dmgcombined + ad_take);
	}
	if (E (ad_targ)->ad_classgroup == qk::ad_CG_ZOMBIE)
	{
		game::self ().set (&qfields::ad_pain_finished, 0.0f);
		if ((E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJSHELLS) && E (ad_inflictor)->weapon)
		{
			if (E (ad_targ)->ad_dmgcombined > E (ad_targ)->max_health)
			{
				ad_targ.set (&qfields::health, E (ad_targ)->ad_gibhealth);
			}
		}
	}
	if (E (ad_targ)->health < 1.0f)
	{
		qc::ad_Killed (ad_targ, ad_attacker);
		return;
	}
	int ad_oldself = G->self.ofs ();
	G->self = ad_targ;
	t0 = (float)((int)E (G->self)->flags & (int)qk::FL_MONSTER);
	t1 = ad_attacker != G->world;
	if (t0 && t1)
	{
		t0 = G->self != ad_attacker;
		if (QI (t0))
		{
			t1 = ad_attacker != qc::ad_SUB_entEnemyTarget (game::self ());
		}
		if (t0 && t1)
		{
			t0 = E (G->self)->ad_noinfighting == 1.0f;
			if (QI (t0))
			{
				t1 = (float)((int)E (ad_attacker)->flags & (int)qk::FL_MONSTER);
			}
			t0 = t0 && t1;
			if (!QI (t0))
			{
				t1 = E (ad_attacker)->ad_noinfighting == 1.0f;
			}
			if (t0 || t1)
			{
			}
			else
			{
				if (E (E (G->self)->ad_switchattacker)->health < 1.0f)
				{
					game::self ().set (&qfields::ad_switchtimer, 0.0f);
				}
				t1 = E (ad_attacker)->ad_classgroup;
				t0 = E (G->self)->ad_classgroup != t1;
				if (QI (t0))
				{
					t1 = E (G->self)->ad_switchtimer < G->time;
				}
				if (t0 && t1)
				{
					if (E (G->self)->ad_switchattacker != ad_attacker)
					{
						t1 = QF (QCPP_ADDRESS (G->self, fld::ad_switchtimer, 472748));
						QCPP_STOREP (QI (t1), QI (G->time + E (G->self)->ad_switchoverride));
					}
					else
					{
						t0 = E (G->self)->ad_switchoverride;
						t0 = t0 + qbi::random ();
						t1 = QF (QCPP_ADDRESS (G->self, fld::ad_switchtimer, 472756));
						QCPP_STOREP (QI (t1), QI (G->time + (t0 * 0.5f)));
					}
					game::self ().set (&qfields::ad_switchattacker, ad_attacker);
					if (qc::ad_SUB_flagsEnemyTarget (game::self (), qk::FL_CLIENT) != 0.0f)
					{
						int t90 = qc::ad_SUB_entEnemyTarget (game::self ()).ofs ();
						game::self ().set (&qfields::ad_oldenemy, Ent (t90));
					}
					if (E (E (G->self)->enemy)->ad_classtype == qk::ad_CT_ENEMYTARGET)
					{
						qc::ad_SUB_switchEnemyTarget (game::self ());
					}
					// attack the attacker!
					game::self ().set (&qfields::enemy, ad_attacker);
					// Run+turn towards new enemy
					qc::ad_FoundTarget (game::self ());
				}
			}
		}
	}
	G->self = Ent (ad_oldself);
	if (qc::VR_AD_PainDown (ad_targ) != 0.0f)
	{
		return;
	}
	if (E (ad_targ)->ad_classtype != qk::ad_CT_TARGETDUMMY)
	{
		t0 = E (ad_targ)->ad_resist_shells > 0.0f;
		if (QI (t0))
		{
			t1 = E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJSHELLS;
		}
		if (t0 && t1)
		{
			return;
		}
		t0 = E (ad_targ)->ad_resist_nails > 0.0f;
		if (QI (t0))
		{
			t1 = E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJNAILS;
		}
		if (t0 && t1)
		{
			return;
		}
		t0 = E (ad_targ)->ad_resist_rockets > 0.0f;
		if (QI (t0))
		{
			t1 = E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJROCKETS;
		}
		if (t0 && t1)
		{
			return;
		}
		t0 = E (ad_targ)->ad_resist_rockets > 0.0f;
		if (QI (t0))
		{
			t1 = E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJGRENADES;
		}
		if (t0 && t1)
		{
			return;
		}
		t0 = E (ad_targ)->ad_resist_cells > 0.0f;
		if (QI (t0))
		{
			t1 = E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJCELLS;
		}
		if (t0 && t1)
		{
			return;
		}
	}
	ad_oldself = G->self.ofs ();
	G->self = ad_targ;
	t0 = E (G->self)->ad_th_pain.bits ();
	if (QI (t0))
	{
		t1 = E (G->self)->ad_pain_finished < G->time;
	}
	if (t0 && t1)
	{
		QSETF (G->self, fld::ad_pain_finstate, 472833, E (G->self)->ad_pain_finished);
		if (E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJSHELLS && E (ad_targ)->ad_classgroup != qk::ad_CG_ZOMBIE)
		{
			if (E (G->self)->ad_pain_flinch > 40.0f)
			{
				ad_flinch = 40.0f;
			}
			else
			{
				ad_flinch = E (G->self)->ad_pain_flinch + 1.0f;
			}
			if (E (G->self)->ad_dmgcombined < ad_flinch)
			{
				G->self = Ent (ad_oldself);
				return;
			}
		}
		game::self ().set (&qfields::ad_pain_finished, G->time + E (G->self)->ad_pain_timeout);
		t0 = E (G->self)->ad_pain_ignore;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (ad_attacker)->flags & (int)qk::FL_MONSTER);
		}
		if (t0 && t1)
		{
			game::self ().set (&qfields::ad_pain_finished, (E (G->self)->ad_pain_finished + 1.0f) + qbi::random ());
		}
		else
		{
			if ((E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJSHELLS) && (ad_take < E (G->self)->ad_dmgcombined))
			{
				QCALLD (E (G->self)->ad_th_pain, ad_inflictor, ad_attacker, E (G->self)->ad_dmgcombined);
			}
			else
			{
				QCALLD (E (G->self)->ad_th_pain, ad_inflictor, ad_attacker, ad_take);
			}
			if ((G->ad_skill == qk::ad_SKILL_NIGHTMARE) && (E (ad_targ)->ad_classgroup != qk::ad_CG_ZOMBIE))
			{
				QSETF (G->self, fld::ad_pain_finished, 472897, G->time + 5.0f);
			}
			if (E (G->self)->watertype == qk::CONTENT_SLIME || E (G->self)->watertype == qk::CONTENT_LAVA)
			{
				game::self ().set (&qfields::ad_pain_finished, G->time + 0.300000012f);
			}
		}
	}
	G->self = Ent (ad_oldself);
}

// ad/ad_ai_combat.qc:494
void ad_T_RadiusDamage (Ent ad_inflictor, Ent ad_attacker, float ad_damage, Ent ad_ignore, float ad_checkclass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_T_RadiusDamage);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	glm::vec3 ad_imporg;
	if (E (ad_attacker)->ad_noradiusdmg != 0.0f)
	{
		return;
	}
	if (E (ad_attacker)->ad_classtype == qk::ad_CT_WORLD)
	{
		return;
	}
	if (E (ad_attacker)->ad_classtype == qk::ad_CT_ENEMYTARGET)
	{
		return;
	}
	if (E (ad_inflictor)->ad_bsporigin != 0.0f)
	{
		ad_imporg = qc::ad_bmodel_origin (ad_inflictor);
	}
	else
	{
		ad_imporg = E (ad_inflictor)->origin;
		// QVR: the props and ragdolls round it thrown (Box3D; a plasma blast harder)
	}
	bi::physicsblast (ad_imporg, qc::VR_ADGun_BlastPush (ad_inflictor, ad_damage));
	// AD support (geomodkinds): the blast carves the world as T_RadiusDamage's do (vr_blastcarve.cpp), at its centre (a
	// brush model's middle), of an AD kind (vr_blastkinds.hpp: its rockets, grenades, plasma, the rest).
	{
		qvr::blastcarve::Source from;
		from.ad = true;
		from.hasOrigin = true;
		from.origin = ad_imporg;
		qvr::blastcarve::blast (ad_inflictor.ed (), ad_damage, ad_ignore.ed (), from);
	}
	RadiusList victims (ad_imporg, ad_damage + 40.0f); // (listed first: a victim's own blast links .chain anew)
	int ad_head = victims.next ();
	while (frame.turn () && ad_head)
	{
		if (ad_head != ad_ignore.ofs ())
		{
			float t0 = ad_checkclass == qk::ad_IGNORECLASS;
			if (QI (t0))
			{
				t1 = E (ad_head)->ad_classtype == E (ad_ignore)->ad_classtype;
			}
			if (t0 && t1)
			{
			}
			else
			{
				if (qc::ad_ai_immunebreakable (ad_attacker, Ent (ad_head)) != 0.0f)
				{
				}
				else
				{
					t0 = qc::ad_ai_foundbreakable (ad_attacker, Ent (ad_head), 1.0f);
					t1 = (t0 != 0.0f) && (E (ad_head)->ad_brktrigmissile != 0.0f);
					if (t0 && t1)
					{
						qc::ad_trigger_ent (Ent (ad_head), ad_attacker);
					}
					else
					{
						t0 = E (ad_head)->takedamage > 0.0f;
						if (QI (t0))
						{
							t1 = E (ad_head)->ad_noradiusdmg == 0.0f;
						}
						if (t0 && t1)
						{
							glm::vec3 ad_org = E (ad_head)->origin + ((E (ad_head)->mins + E (ad_head)->maxs) * 0.5f);
							float ad_points = 0.5f * qbi::vlen (ad_imporg - ad_org);
							if (ad_points < 0.0f)
							{
								ad_points = 0.0f;
							}
							ad_points = ad_damage - ad_points;
							if (ad_head == ad_attacker.ofs ())
							{
								ad_points = ad_points * 0.5f;
							}
							t0 = ad_points > 0.0f;
							if (QI (t0))
							{
								t1 = E (ad_head)->health > 0.0f;
							}
							if (t0 && t1)
							{
								if (qc::ad_CanDamage (Ent (ad_head), ad_inflictor) != 0.0f)
								{
									if (E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJCELLS)
									{
										if (E (ad_head)->ad_resist_cells != 0.0f)
										{
											ad_points = qc::ad_Resist_Damage (Ent (ad_head), qk::IT_CELLS, ad_points);
										}
									}
									else if (E (ad_head)->ad_resist_rockets != 0.0f)
									{
										ad_points = qc::ad_Resist_Damage (Ent (ad_head), qk::IT_ROCKETS, ad_points);
									}
									t0 = E (ad_head)->ad_classgroup == qk::ad_CG_ZOMBIE;
									if (QI (t0))
									{
										t1 = ad_points > (E (ad_head)->health * 0.25f);
									}
									if (t0 && t1)
									{
										ad_points = qk::ad_DAMAGE_ZOMBIECLASS;
									}
									if (ad_points > 0.0f)
									{
										const gibblast::Scope gibScope (ad_imporg);
										qc::ad_T_Damage (Ent (ad_head), ad_inflictor, ad_attacker, ad_points, qk::ad_DAMSPLASH);
									}
									if (E (ad_attacker)->ad_poisonous != 0.0f)
									{
										qc::ad_PoisonDeBuff (Ent (ad_head));
									}
								}
							}
						}
					}
				}
			}
		}
		ad_head = victims.next ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
