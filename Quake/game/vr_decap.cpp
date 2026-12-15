// vr_decap.cpp -- the game code of QuakeC's vr_decap.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_decap.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
#ifdef QVR_TESTS
constexpr int vr_poptest_bn = 14788;
constexpr int vr_poptest_bpop = 14803;
constexpr int vr_poptest_bsum = 14818;
constexpr int VR_DECAP_TEST_SPEED_ = 14833;
constexpr int VR_DECAP_TEST_STRENGTH_ = 14836;
#endif
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
#ifdef QVR_TESTS
#endif
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Decap_HowName = 3344;
constexpr int VR_Decap_IsZombie = 3345;
constexpr int VR_Decap_HeadModel = 3346;
constexpr int VR_Decap_Allowed = 3347;
constexpr int VR_Decap_HowOn = 3348;
constexpr int VR_Decap_IsPop = 3349;
constexpr int VR_Decap_HeadZone = 3350;
constexpr int VR_Decap_OnHead = 3351;
constexpr int VR_Decap_MeleeZone = 3352;
constexpr int VR_Decap_ZonePoint = 3353;
constexpr int VR_Decap_OnMeleeHead = 3354;
constexpr int VR_Decap_Slash = 3355;
constexpr int VR_Decap_BluntName = 3356;
constexpr int VR_Decap_BluntClass = 3357;
constexpr int VR_Decap_BluntHardness = 3358;
constexpr int VR_Decap_BluntChance = 3359;
constexpr int VR_Decap_QuadPops = 3360;
constexpr int VR_Decap_Arm = 3361;
constexpr int VR_Decap_HeadBlow = 3362;
constexpr int VR_Decap_Judged = 3363;
constexpr int VR_Decap_Judge = 3364;
constexpr int VR_Decap_Damage = 3365;
constexpr int VR_Decap_After = 3366;
constexpr int VR_Decap_ThrowHead = 3367;
constexpr int VR_GoreSnd_Mouthed = 3368;
constexpr int VR_GoreSnd_Choke = 3369;
constexpr int VR_GoreSnd_Tear = 3370;
constexpr int VR_Decap_FountainThink = 3371;
constexpr int VR_Decap_PopEffects = 3372;
constexpr int VR_Decap_Effects = 3373;
constexpr int VR_Decap_Cut = 3374;
constexpr int VR_Decap_Killed = 3375;
constexpr int VR_Decap_ZombieDie = 3376;
constexpr int VR_Decap_HeadCorpseBlow = 3377;
constexpr int VR_Decap_HeadSaw = 3378;
constexpr int VR_Decap_HeadThrown = 3379;
constexpr int VR_Decap_HeadPellet = 3380;
constexpr int VR_Decap_HeadBlastArm = 3381;
constexpr int VR_Decap_HeadBoltArm = 3382;
constexpr int VR_Decap_PopChance = 3383;
constexpr int VR_Decap_Roll = 3384;
constexpr int VR_Decap_HeadThrownArm = 3385;
constexpr int VR_Decap_HeadQuadArm = 3386;
constexpr int VR_Gore_Print = 3387;
constexpr int VR_Decap_Sweep = 3388;
constexpr int VR_Decap_DebugFrame = 3389;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blunt_head_blow {57723}; // "a blunt head blow"
constexpr game::StrImm a_bolt {57767}; // "a bolt"
constexpr game::StrImm a_crushing_door {57728}; // "a crushing door"
constexpr game::StrImm a_laser_bolt {57727}; // "a laser bolt"
constexpr game::StrImm a_lightning_bolt {57722}; // "a lightning bolt"
constexpr game::StrImm a_pommel_or_hilt {57733}; // "a pommel or hilt"
constexpr game::StrImm a_quad_damage_headshot {57725}; // "a Quad Damage headshot"
constexpr game::StrImm a_revolver_slug {57721}; // "a revolver slug"
constexpr game::StrImm a_shotgun_blast {57719}; // "a shotgun blast"
constexpr game::StrImm a_slash {57729}; // "a slash"
constexpr game::StrImm a_stab {57732}; // "a stab"
constexpr game::StrImm a_super_shotgun_blast {57720}; // "a super shotgun blast"
constexpr game::StrImm a_thrown_axe {57717}; // "a thrown axe"
constexpr game::StrImm a_thrown_blunt_thing {57724}; // "a thrown blunt thing"
constexpr game::StrImm along_the_blade_a_stab_2f {57736}; // "along the blade, a stab (%.2f)"
constexpr game::StrImm an_explosion {57726}; // "an explosion"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm club {57740}; // "club"
constexpr game::StrImm crowbar {57739}; // "crowbar"
constexpr game::StrImm decap_armed_quad_damage_s_at {57776}; // "decap: armed: Quad Damage, %s at %s's head\n"
constexpr game::StrImm decap_armed_s_s_1f_kg {57774}; // "decap: armed: %s (%s, %.1f kg) at %s's head, chance %.2f\n"
constexpr game::StrImm decap_no_a_blunt_blow_off {57743}; // "decap: no: a blunt blow off %s's head (frame %g)\n"
constexpr game::StrImm decap_no_a_slap_s_nl {57742}; // "decap: no: a slap (%s)\n"
constexpr game::StrImm decap_no_a_thrown_axe_too {57764}; // "decap: no: a thrown axe too slow (%.1f m/s) at the head\n"
constexpr game::StrImm decap_no_pop_s_1f_kg {57772}; // "decap: no pop: %s (%.1f kg, under %.1f) at %s's head\n"
constexpr game::StrImm decap_no_s_2f_of_the {57765}; // "decap: no: %s, %.2f of the blast at the head (Head Share ..."
constexpr game::StrImm decap_no_s_at_the_head {57737}; // "decap: no: %s at the head (%.2f along the blade)\n"
constexpr game::StrImm decap_no_s_has_no_ragdoll {57760}; // "decap: no: %s has no ragdoll to behead (Ragdolls off?)\n"
constexpr game::StrImm decap_no_the_blade_s_contact {57745}; // "decap: no: the blade's contact off %s's head zone (%.1f u..."
constexpr game::StrImm decap_pop_chance_3f_on_s {57768}; // "decap: pop chance %.3f on %s (%s, %s): Quad Damage, popped\n"
constexpr game::StrImm decap_pop_chance_3f_on_s_2 {57769}; // "decap: pop chance %.3f on %s (%s, %s): rolled %.3f, %s\n"
constexpr game::StrImm decap_s_beheaded_by_s_s {57762}; // "decap: %s beheaded by %s (%s at %.1f m/s): its head at %...."
constexpr game::StrImm decap_s_s_head_popped_by {57761}; // "decap: %s's head popped by %s (%s)\n"
constexpr game::StrImm decapsweep_s_g_of_g_contacts {57780}; // "decapsweep: %s: %g of %g contacts on the zone\n"
constexpr game::StrImm decapsweep_s_head_g_up_size {57779}; // "decapsweep: %s (head %g up, size %g, neck %g, down %g deg..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fist {57738}; // "fist"
constexpr game::StrImm g_g_g {57778}; // " %g:%g/%g"
constexpr game::StrImm g_of_g_pellets_at_the {57766}; // "%g of %g pellets at the head"
constexpr game::StrImm goresound_s_chokes_nl {57754}; // "goresound: %s chokes\n"
constexpr game::StrImm gun {54508}; // "gun"
constexpr game::StrImm in {55792}; // "in"
constexpr game::StrImm mjolnir {57741}; // "mjolnir"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm monster_ranged_knight {53640}; // "monster_ranged_knight"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n1f_kg {57773}; // "%.1f kg"
constexpr game::StrImm no_pop {57771}; // "no pop"
constexpr game::StrImm not_a_blade_held_by_its {57730}; // "not a blade held by its handle"
constexpr game::StrImm out {57748}; // "out"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm pommel {54509}; // "pommel"
constexpr game::StrImm popped {57770}; // "popped"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_h_dcrossbow_mdl {68892}; // "progs/h_dcrossbow.mdl"
constexpr game::StrImm progs_h_dguard_mdl {68952}; // "progs/h_dguard.mdl"
constexpr game::StrImm progs_h_grem_mdl {53718}; // "progs/h_grem.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_h_mega_mdl {53706}; // "progs/h_mega.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_h_scourg_mdl {53719}; // "progs/h_scourg.mdl"
constexpr game::StrImm progs_h_shal_mdl {53715}; // "progs/h_shal.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_h_wizard_mdl {53717}; // "progs/h_wizard.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm refused_chainsaw_off {57751}; // " - refused (Chainsaw off)"
constexpr game::StrImm refused_not_at_the_head_or {57749}; // " - refused (not at the head or neck)"
constexpr game::StrImm refused_s {57750}; // " - refused (%s)"
constexpr game::StrImm s_1f_m_s_0f_damage {57744}; // "%s %.1f m/s %.0f damage, hardness %.2f"
constexpr game::StrImm s_at_a_corpse_1f_m {57763}; // "%s at a corpse %.1f m/s %.0f damage"
constexpr game::StrImm s_at_the_head {57775}; // "%s at the head"
constexpr game::StrImm s_part_2f_s_s_speed {57753}; // "%s part %.2f (%s) %s speed %.1f m/s kind %s%s"
constexpr game::StrImm slash_0f_deg_flat_0f_deg {57752}; // "slash %.0f deg flat %.0f deg tilt %.0f deg"
constexpr game::StrImm the_chainsaw {57718}; // "the chainsaw"
constexpr game::StrImm the_chainsaw_s_body_or_handle {57731}; // "the chainsaw's body or handle"
constexpr game::StrImm the_hilt_or_handle {57734}; // "the hilt or handle"
constexpr game::StrImm the_pommel {54370}; // "the pommel"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm too_slow_1f_m_s {57735}; // "too slow (%.1f m/s)"
constexpr game::StrImm vr_decap_fountain {51828}; // "vr_decap_fountain"
constexpr game::StrImm zone_none {57746}; // "zone none"
constexpr game::StrImm zone_s_1f_1f_off_1f {57747}; // "zone %s %.1f/%.1f off %.1f below the head's middle"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

#ifdef QVR_TESTS
// vr_decap.qc:1404
void ArraySet_vr_poptest_bn (float indexs___, float value___)
{
	QCPP_ENTERF (24868);
	// float vr_poptest_bn[15];    // blasts with that many pellets at the head (VR_Decap_PopTest 45, 46)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_poptest_bn[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_poptest_bn[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_poptest_bn[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_poptest_bn[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_poptest_bn[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_poptest_bn[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_poptest_bn[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_poptest_bn[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_poptest_bn[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_poptest_bn[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_poptest_bn[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_poptest_bn[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_poptest_bn[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_poptest_bn[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_poptest_bn[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}
#endif

#ifdef QVR_TESTS
// vr_decap.qc:1405
void ArraySet_vr_poptest_bpop (float indexs___, float value___)
{
	QCPP_ENTERF (24869);
	// float vr_poptest_bpop[15];  // of which popped
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_poptest_bpop[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_poptest_bpop[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_poptest_bpop[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_poptest_bpop[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_poptest_bpop[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_poptest_bpop[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_poptest_bpop[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_poptest_bpop[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_poptest_bpop[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_poptest_bpop[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_poptest_bpop[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_poptest_bpop[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_poptest_bpop[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_poptest_bpop[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_poptest_bpop[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}
#endif

#ifdef QVR_TESTS
// vr_decap.qc:1406
void ArraySet_vr_poptest_bsum (float indexs___, float value___)
{
	QCPP_ENTERF (24870);
	// float vr_poptest_bsum[15];  // their chances summed
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_poptest_bsum[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_poptest_bsum[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_poptest_bsum[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_poptest_bsum[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_poptest_bsum[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_poptest_bsum[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_poptest_bsum[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_poptest_bsum[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_poptest_bsum[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_poptest_bsum[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_poptest_bsum[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_poptest_bsum[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_poptest_bsum[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_poptest_bsum[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_poptest_bsum[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}
#endif

#ifdef QVR_TESTS
// vr_decap.qc:1404
void ArrayGet_vr_poptest_bn (float __indexg)
{
	QCPP_ENTERF (24871);
	// float vr_poptest_bn[15];    // blasts with that many pellets at the head (VR_Decap_PopTest 45, 46)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bn);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bn + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bn + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bn + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bn + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bn + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bn + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bn + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bn + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bn + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bn + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bn + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bn + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bn + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bn + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_poptest_bn + 14);
	return;
}
#endif

#ifdef QVR_TESTS
// vr_decap.qc:1405
void ArrayGet_vr_poptest_bpop (float __indexg)
{
	QCPP_ENTERF (24872);
	// float vr_poptest_bpop[15];  // of which popped
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bpop);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bpop + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bpop + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bpop + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bpop + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bpop + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bpop + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bpop + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bpop + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bpop + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bpop + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bpop + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bpop + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bpop + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bpop + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_poptest_bpop + 14);
	return;
}
#endif

#ifdef QVR_TESTS
// vr_decap.qc:1406
void ArrayGet_vr_poptest_bsum (float __indexg)
{
	QCPP_ENTERF (24873);
	// float vr_poptest_bsum[15];  // their chances summed
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bsum);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bsum + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_poptest_bsum + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bsum + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bsum + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bsum + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bsum + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bsum + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bsum + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bsum + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_poptest_bsum + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bsum + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bsum + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bsum + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_poptest_bsum + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_poptest_bsum + 14);
	return;
}
#endif

#ifdef QVR_TESTS
// vr_decap.qc:1415
void ArrayGet_VR_DECAP_TEST_SPEED (float __indexg)
{
	QCPP_ENTERF (24874);
	// float VR_DECAP_TEST_SPEED[3] = {4, 7, 11};
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::VR_DECAP_TEST_SPEED_);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::VR_DECAP_TEST_SPEED_ + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::VR_DECAP_TEST_SPEED_ + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::VR_DECAP_TEST_SPEED_ + 2);
	return;
}
#endif

#ifdef QVR_TESTS
// vr_decap.qc:1416
void ArrayGet_VR_DECAP_TEST_STRENGTH (float __indexg)
{
	QCPP_ENTERF (24875);
	// float VR_DECAP_TEST_STRENGTH[3] = {0.6, 1.2, 2};
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::VR_DECAP_TEST_STRENGTH_);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::VR_DECAP_TEST_STRENGTH_ + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::VR_DECAP_TEST_STRENGTH_ + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::VR_DECAP_TEST_STRENGTH_ + 2);
	return;
}
#endif


// vr_decap.qc:66
Str VR_Decap_HowName (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HowName);
	// if(xHow == QVR_DECAP_THROWN) { return "a thrown axe"; }
	if (xHow == G->VR_ATT_DAGGER_)
	{
		return qstr::a_thrown_axe;
	}
	// if(xHow == QVR_DECAP_SAW) { return "the chainsaw"; }
	if (xHow == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::the_chainsaw;
	}
	// if(xHow == QVR_DECAP_SHOTGUN) { return "a shotgun blast"; }
	if (xHow == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return qstr::a_shotgun_blast;
	}
	// if(xHow == QVR_DECAP_SSG) { return "a super shotgun blast"; }
	if (xHow == G->AID_LAVA_NAILS_)
	{
		return qstr::a_super_shotgun_blast;
	}
	// if(xHow == QVR_DECAP_REVOLVER) { return "a revolver slug"; }
	if (xHow == G->IID_EMPATHY_SHIELDS_)
	{
		return qstr::a_revolver_slug;
	}
	// if(xHow == QVR_DECAP_LIGHTNING) { return "a lightning bolt"; }
	if (xHow == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return qstr::a_lightning_bolt;
	}
	// if(xHow == QVR_DECAP_BLUNT) { return "a blunt head blow"; }
	if (xHow == G->AID_PLASMA_)
	{
		return qstr::a_blunt_head_blow;
	}
	// if(xHow == QVR_DECAP_THROWN_BLUNT) { return "a thrown blunt thing"; }
	if (xHow == G->FL_CLIENT_)
	{
		return qstr::a_thrown_blunt_thing;
	}
	// if(xHow == QVR_DECAP_QUAD) { return "a Quad Damage headshot"; }
	if (xHow == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return qstr::a_quad_damage_headshot;
	}
	// if(xHow == QVR_DECAP_BLAST) { return "an explosion"; }
	if (xHow == G->MOVETYPE_BOUNCE_)
	{
		return qstr::an_explosion;
	}
	// if(xHow == QVR_DECAP_LASER) { return "a laser bolt"; }
	if (xHow == G->IID_WETSUIT_)
	{
		return qstr::a_laser_bolt;
	}
	// if(xHow == QVR_DECAP_CRUSH) { return "a crushing door"; }
	if (xHow == G->IID_HORN_OF_CONJURING_)
	{
		return qstr::a_crushing_door;
	}
	// return "a slash";
	return qstr::a_slash;
}

// vr_decap.qc:85
float VR_Decap_IsZombie (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_IsZombie);
	float t1 = F (82722); // (read before written on a path: the VM's slot)
	int t0;
	// return e.classname == "monster_zombie" || (e.vr_ad_mon & VR_ADM_ZOMBIE);
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_zombie));
	if (!t0)
	{
		t1 = (float)((int)E (e)->vr_ad_mon & (int)G->FL_CLIENT_);
	}
	return QF (t0) || t1;
}

// vr_decap.qc:91
Str VR_Decap_HeadModel (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadModel);
	float t1;
	int c;
	// string c = e.classname;
	c = E (e)->classname.id ();
	// if(e.vr_ad_mon)
	if (E (e)->vr_ad_mon != 0.0f)
	{
		// return VR_AD_HeadModel(e); // AD support: AD's monsters' own heads (vr_ad_monsters.qc)
		return qc::VR_AD_HeadModel (e);
	}
	// if((c == "monster_knight" || c == "monster_hell_knight") && (e.spawnflags & 2))
	t1 = QCPP_SEQ (c, qstr::monster_hell_knight);
	if ((QCPP_SEQ (c, qstr::monster_knight) || t1) && (float)((int)E (e)->spawnflags & (int)2.0f))
	{
		// return ""; // (a statue: stone, VR_Corpse_Parts)
		return qstr::empty;
	}
	// if(c == "monster_army")          { return "progs/h_guard.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		return qstr::progs_h_guard_mdl;
	}
	// if(c == "monster_knight")        { return "progs/h_knight.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_knight))
	{
		// (adhead: an armed AD knight, a knight to the game, throws its own head: the Death Guard's, the Crossbow Knight's)
		return qc::VR_AM_HeadOf (e, qstr::progs_h_knight_mdl);
	}
	// if(c == "monster_ogre" || c == "monster_ogre_marksman") { return "progs/h_ogre.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		return qstr::progs_h_ogre_mdl;
	}
	// if(c == "monster_enforcer")      { return "progs/h_mega.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_enforcer))
	{
		return qstr::progs_h_mega_mdl;
	}
	// if(c == "monster_hell_knight")   { return "progs/h_hellkn.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_hell_knight))
	{
		return qstr::progs_h_hellkn_mdl;
	}
	// if(c == "monster_ranged_knight") { return "progs/h_hellkn.mdl"; } // (Dawn of the Machine's: its gib head, upstream's)
	if (QCPP_SEQ (c, qstr::monster_ranged_knight))
	{
		return qstr::progs_h_hellkn_mdl;
	}
	// if(c == "monster_dog")           { return "progs/h_dog.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_dog))
	{
		return qstr::progs_h_dog_mdl;
	}
	// if(c == "monster_wizard")        { return "progs/h_wizard.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_wizard))
	{
		return qstr::progs_h_wizard_mdl;
	}
	// if(c == "monster_zombie")        { return "progs/h_zombie.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_zombie))
	{
		return qstr::progs_h_zombie_mdl;
	}
	// if(c == "monster_demon1")        { return "progs/h_demon.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_demon1))
	{
		return qstr::progs_h_demon_mdl;
	}
	// if(c == "monster_shambler")      { return "progs/h_shams.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_shambler))
	{
		return qstr::progs_h_shams_mdl;
	}
	// if(c == "monster_super_shambler") { return "progs/h_shams.mdl"; } // (Dawn of the Machine's: the shambler's head gib)
	if (QCPP_SEQ (c, qstr::monster_super_shambler))
	{
		return qstr::progs_h_shams_mdl;
	}
	// if(c == "monster_gremlin")       { return "progs/h_grem.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_gremlin))
	{
		return qstr::progs_h_grem_mdl;
	}
	// if(c == "monster_shalrath")      { return "progs/h_shal.mdl"; }
	if (QCPP_SEQ (c, qstr::monster_shalrath))
	{
		return qstr::progs_h_shal_mdl;
	}
	// if(c == "monster_scourge")       { return "progs/h_scourg.mdl"; } // (Hipnotic's centroid)
	if (QCPP_SEQ (c, qstr::monster_scourge))
	{
		return qstr::progs_h_scourg_mdl;
	}
	// if(c == "monster_mummy")         { return "progs/h_zombie.mdl"; } // (Rogue's: mummy_die throws a zombie's head)
	if (QCPP_SEQ (c, qstr::monster_mummy))
	{
		return qstr::progs_h_zombie_mdl;
	}
	// return "";
	return qstr::empty;
}

// vr_decap.qc:122
float VR_Decap_Allowed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Allowed);
	float t0, t1;
	// if(!cvar_hget(cvarh_vr_decap) || e.vr_headless || e.vr_gib || !(e.flags & FL_MONSTER) || VR_Decap_HeadModel(e) == "")
	t0 = !qbi::cvar_hget (G->cvarh_vr_decap);
	t0 = t0 || E (e)->vr_headless;
	t1 = E (e)->vr_gib;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t1) || QCPP_SEQ (qc::VR_Decap_HeadModel (e), qstr::empty))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Decap_IsZombie(e) && !cvar_hget(cvarh_vr_decap_zombies))
	t0 = qc::VR_Decap_IsZombie (e);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_decap_zombies);
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:137
float VR_Decap_HowOn (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HowOn);
	float t0;
	// if(xHow == QVR_DECAP_THROWN) { return cvar_hget(cvarh_vr_decap_thrown); }
	if (xHow == G->VR_ATT_DAGGER_)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_thrown);
	}
	// if(xHow == QVR_DECAP_SAW) { return cvar_hget(cvarh_vr_decap_chainsaw); }
	if (xHow == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_chainsaw);
	}
	// if(xHow == QVR_DECAP_SHOTGUN) { return cvar_hget(cvarh_vr_decap_shotgun); }
	if (xHow == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_shotgun);
	}
	// if(xHow == QVR_DECAP_SSG) { return cvar_hget(cvarh_vr_decap_super_shotgun); }
	if (xHow == G->AID_LAVA_NAILS_)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_super_shotgun);
	}
	// if(xHow == QVR_DECAP_REVOLVER) { return cvar_hget(cvarh_vr_decap_revolver); }
	if (xHow == G->IID_EMPATHY_SHIELDS_)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_revolver);
	}
	// if(xHow == QVR_DECAP_LIGHTNING) { return cvar_hget(cvarh_vr_decap_lightning); }
	if (xHow == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_lightning);
	}
	// if(xHow == QVR_DECAP_THROWN_BLUNT) { return cvar_hget(cvarh_vr_decap_pop_thrown); }
	if (xHow == G->FL_CLIENT_)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown);
	}
	// if(xHow == QVR_DECAP_LASER) { return cvar_hget(cvarh_vr_decap_pop_laser) > 0; }
	if (xHow == G->IID_WETSUIT_)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_laser) > 0.0f;
		return t0;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:151
float VR_Decap_IsPop (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_IsPop);
	float t0;
	// return xHow == QVR_DECAP_SHOTGUN || xHow == QVR_DECAP_SSG || xHow == QVR_DECAP_LIGHTNING || xHow == QVR_DECAP_BLUNT ||
	t0 = (xHow == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || (xHow == G->AID_LAVA_NAILS_);
	t0 = t0 || (xHow == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	t0 = t0 || (xHow == G->AID_PLASMA_);
	// xHow == QVR_DECAP_REVOLVER ||
	t0 = t0 || (xHow == G->IID_EMPATHY_SHIELDS_);
	// xHow == QVR_DECAP_THROWN_BLUNT || xHow == QVR_DECAP_QUAD || xHow == QVR_DECAP_BLAST || xHow == QVR_DECAP_LASER;
	t0 = t0 || (xHow == G->FL_CLIENT_);
	t0 = t0 || (xHow == G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	t0 = t0 || (xHow == G->MOVETYPE_BOUNCE_);
	return t0 || (xHow == G->IID_WETSUIT_);
}

// vr_decap.qc:160
float VR_Decap_HeadZone (Ent e)
{
	const FnFrame frame (fnum::VR_Decap_HeadZone);
	// return PositionalHead(e);
	return qc::PositionalHead (e);
}

// vr_decap.qc:167
float VR_Decap_OnHead (Ent e, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_OnHead);
	float t0;
	// if(!VR_Decap_HeadZone(e))
	t0 = qc::VR_Decap_HeadZone (e);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(hitmodel_target(e))
	t0 = bi::hitmodel_target (e) != 0.0f;
	if (QI (t0))
	{
		// return VR_HeadHolds(e, hitmodel_rest(e, xAt));
		return qc::VR_HeadHolds (e, bi::hitmodel_rest (e, xAt));
	}
	// return VR_HeadOnRay(e, xAt, normalize(xDir));
	return qc::VR_HeadOnRay (e, xAt, qbi::normalize (xDir));
}

// vr_decap.qc:186
float VR_Decap_MeleeZone (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_MeleeZone);
	float ternary, t0;
	glm::vec3 v0;
	// if(!VR_Decap_HeadZone(e))
	t0 = qc::VR_Decap_HeadZone (e);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_zone_top = VR_HeadCentre(e);
	G->vr_decap_zone_top = qc::VR_HeadCentre (e);
	// vr_decap_zone_bottom = vr_decap_zone_top - '0 0 1' * max(0, cvar_hget(cvarh_vr_decap_neck));
	v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_neck));
	G->vr_decap_zone_bottom = G->vr_decap_zone_top - v0;
	// xHeadRadius = (xHeadRadius + (hitmodel_target(e) ? VR_HEAD_MARGIN : 0)) * max(0.1, cvar_hget(cvarh_vr_decap_head_size));
	t0 = bi::hitmodel_target (e) != 0.0f;
	if (QI (t0))
	{
		ternary = G->VR_HEAD_MARGIN_;
	}
	else
	{
		ternary = 0.0f;
	}
	t0 = G->xHeadRadius + ternary;
	G->xHeadRadius = t0 * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_decap_head_size));
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:209
glm::vec3 VR_Decap_ZonePoint (Ent e, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_ZonePoint);
	float t;
	glm::vec3 d, a, b;
	// vector d = normalize(xDir);
	d = qbi::normalize (xDir);
	// if(d != '0 0 0')
	if (qvne (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vector a = xAt - d * VR_DECAP_PATH_BACK;
		a = xAt - (d * G->IID_EMPATHY_SHIELDS_);
		// vector b = xAt + d * VR_DECAP_PATH_ON;
		b = xAt + (d * G->FL_CLIENT_);
		// float t = hitmodel_skin(e, a, b);
		t = bi::hitmodel_skin (e, a, b);
		// if(t >= 0)
		if (t >= 0.0f)
		{
			// return hitmodel_rest(e, a + (b - a) * t);
			return bi::hitmodel_rest (e, a + ((b - a) * t));
		}
		// return hitmodel_rest(e, xAt);
	}
	return bi::hitmodel_rest (e, xAt);
}

// vr_decap.qc:229
float VR_Decap_OnMeleeHead (Ent e, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_OnMeleeHead);
	float n, i, t, t0;
	glm::vec3 top, bottom, p, q, d, c;
	// if(!VR_Decap_MeleeZone(e))
	t0 = qc::VR_Decap_MeleeZone (e);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector top = vr_decap_zone_top;
	top = G->vr_decap_zone_top;
	// vector bottom = vr_decap_zone_bottom;
	bottom = G->vr_decap_zone_bottom;
	// if(hitmodel_target(e))
	t0 = bi::hitmodel_target (e) != 0.0f;
	if (QI (t0))
	{
		// p = VR_Decap_ZonePoint(e, xAt, xDir);
		p = qc::VR_Decap_ZonePoint (e, xAt, xDir);
		// vector q = top;
		q = top;
		// q_z = min(top_z, max(bottom_z, p_z));
		q.z = qbi::min_ (top.z, qbi::max_ (bottom.z, p.z));
		// return vlen(p - q) < xHeadRadius;
		return qbi::vlen (p - q) < G->xHeadRadius;
	}
	// vector d = normalize(xDir);
	d = qbi::normalize (xDir);
	// float n = max(1, ceil((top_z - bottom_z) / max(0.5, xHeadRadius * 0.5)));
	t0 = top.z - bottom.z;
	n = qbi::max_ (1.0f, qbi::ceil (t0 / qbi::max_ (0.5f, G->xHeadRadius * 0.5f)));
	// for(float i = 0; i <= n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= n))
			break;
		// vector c = top + (bottom - top) * (i / n);
		c = top + ((bottom - top) * (i / n));
		// float t = 0;
		t = 0.0f;
		// if(d != '0 0 0')
		if (qvne (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// t = max(0, (c - xAt) * d);
			t = qbi::max_ (0.0f, qdot (c - xAt, d));
		}
		// if(vlen(c - (xAt + d * t)) < xHeadRadius)
		if (qbi::vlen (c - (xAt + (d * t))) < G->xHeadRadius)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// }
		i = i + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_decap.qc:270
float VR_Decap_Slash (Ent self, float xHand, glm::vec3 xAt, float xLive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Slash);
	float t2 = F (82723); // (read before written on a path: the VM's slot)
	float thing, len, f, ternary, from, how, speed, t0, t1;
	int b, no, ternary_77515, ternary_77516;
	glm::vec3 line, vp, axis, v0;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// float thing = b.mh_thing;
	thing = E (b)->mh_thing;
	// vr_decap_no = "not a blade held by its handle";
	G->vr_decap_no = qstr::not_a_blade_held_by_its;
	// if(b.mh_free || (thing != VR_MTHING_SWORD && thing != VR_MTHING_AXE && thing != VR_MTHING_SAW) ||
	t0 = E (b)->mh_free;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = (thing != G->TRUE_) && (thing != G->VR_ATT_DAGGER_);
		t2 = thing != G->QVR_HS_RIGHT_HIP_HOLSTER_;
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (thing == VR_MTHING_AXE && b.mh_wid != WID_AXE && b.mh_wid != WID_SUPERAXE))
		t1 = thing == G->VR_ATT_DAGGER_;
		if (QI (t1))
		{
			t2 = E (b)->mh_wid != 2.0f;
		}
		t1 = (t1 && t2) && E (b)->mh_wid != 18.0f;
	}
	if (t0 || t1)
	{
		// return 0; // (held off its handle: its pommel, hilt or handle struck with; Mjolnir: a hammer, not a blade)
		return 0.0f;
	}
	// vector line = b.mh_far - b.mh_grip;
	line = E (b)->mh_far - E (b)->mh_grip;
	// float len = vlen(line);
	len = qbi::vlen (line);
	// if(len < 1)
	if (len < 1.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float f = xLive ? b.mh_c_f : VR_Blade_Along(b.mh_grip, b.mh_far, xAt);
	if (xLive != 0.0f)
	{
		ternary = E (b)->mh_c_f;
	}
	else
	{
		ternary = qc::VR_Blade_Along (E (b)->mh_grip, E (b)->mh_far, xAt);
	}
	f = ternary;
	// float from = VR_Blade_From(thing, b.mh_bfrom);  // (the drawn Blade Start: the only shape rule here)
	from = qc::VR_Blade_From (thing, E (b)->mh_bfrom);
	// float how = QVR_DECAP_SWING;
	how = G->TRUE_;
	// string no = "";
	no = qstr::empty.id ();
	// if(thing == VR_MTHING_SAW)
	if (thing == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// how = QVR_DECAP_SAW;
		how = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		// if(f < from || (xLive && b.mh_kind == VR_MKIND_POMMEL))
		t0 = f < from;
		if (!QI (t0))
		{
			t1 = xLive != 0.0f;
			if (QI (t1))
			{
				t1 = E (b)->mh_kind == G->VR_ATT_DAGGER_;
			}
			t1 = xLive && t1;
		}
		if (t0 || t1)
		{
			// no = "the chainsaw's body or handle";
			no = qstr::the_chainsaw_s_body_or_handle.id ();
		}
		// else if(xLive && b.mh_kind != VR_MKIND_SLASH)
	}
	else
	{
		t0 = xLive != 0.0f;
		if (QI (t0))
		{
			t0 = E (b)->mh_kind != G->cVR_OffHand;
		}
		if (xLive && t0)
		{
			// no = (b.mh_kind == VR_MKIND_STAB) ? "a stab" : "a pommel or hilt";
			if (E (b)->mh_kind == G->TRUE_)
			{
				ternary_77515 = qstr::a_stab.id ();
			}
			else
			{
				ternary_77515 = qstr::a_pommel_or_hilt.id ();
			}
			no = ternary_77515;
			// else if(f < from)
		}
		else if (f < from)
		{
			// no = (f < 0) ? "the pommel" : "the hilt or handle";
			if (f < 0.0f)
			{
				ternary_77516 = qstr::the_pommel.id ();
			}
			else
			{
				ternary_77516 = qstr::the_hilt_or_handle.id ();
			}
			no = ternary_77516;
		}
		// vector vp = VR_Melee_PointVel(b, min(1, f));
	}
	vp = qc::VR_Melee_PointVel (Ent (b), qbi::min_ (1.0f, f));
	// momentummelee: a blow landed this frame by momentum (a rocket jump, a rope's swing, a fall, a leaping monster
	// met: VR_Melee_DecideOn) cuts at the blade's speed relative to the target, the hand's own and that together
	vp = vp + qc::VR_Melee_MomentumOf (Ent (b));
	// float speed = vlen(vp);
	speed = qbi::vlen (vp);
	// if(no == "" && how != QVR_DECAP_SAW)
	if (QCPP_SEQ (no, qstr::empty) && (how != G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// vector axis = normalize(b.mh_rfar - b.mh_rgrip);
		axis = qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip);
		// if(speed < cvar_hget(cvarh_vr_decap_speed))
		t0 = speed < qbi::cvar_hget (G->cvarh_vr_decap_speed);
		if (QI (t0))
		{
			// no = sprintf("too slow (%.1f m/s)", speed);
			no = bi::sprintf (qstr::too_slow_1f_m_s, speed).id ();
			// else if(fabs(vp * axis) > speed * cos(min(90, max(0, cvar_hget(cvarh_vr_decap_slash_angle))) * (3.14159265 / 180)))
		}
		else
		{
			t0 = qbi::fabs (qdot (vp, axis));
			t1 = speed * qbi::cos (qbi::min_ (90.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_slash_angle))) *
			                       0.0174532924f);
			if (t0 > t1)
			{
				// no = sprintf("along the blade, a stab (%.2f)", fabs(vp * axis) / speed);
				t0 = qbi::fabs (qdot (vp, axis)) / speed;
				no = bi::sprintf (qstr::along_the_blade_a_stab_2f, t0).id ();
			}
			// vr_decap_no = no;
		}
	}
	G->vr_decap_no = game::Str (no);
	// if(no != "")
	if (QI (QCPP_SNE (no, qstr::empty)))
	{
		// if(!vr_decap_quiet)
		if (!QI (G->vr_decap_quiet))
		{
			// dprint(sprintf("decap: no: %s at the head (%.2f along the blade)\n", no, f));
			bi::dprint (bi::sprintf (qstr::decap_no_s_at_the_head, no, f));
		}
		// return 0;
		return 0.0f;
	}
	// vr_decap_slashvel = VR_Blow_ToWorld(vp) * VRMetersToUnits();
	v0 = qc::VR_Blow_ToWorld (self, vp);
	G->vr_decap_slashvel = v0 * qc::VRMetersToUnits ();
	// return how;
	return how;
}

// vr_decap.qc:357
Str VR_Decap_BluntName (float xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BluntName);
	// if(xClass == VR_DECAP_BCLASS_FIST) { return "fist"; }
	if (xClass == G->cVR_OffHand)
	{
		return qstr::fist;
	}
	// if(xClass == VR_DECAP_BCLASS_GUN) { return "gun"; }
	if (xClass == G->TRUE_)
	{
		return qstr::gun;
	}
	// if(xClass == VR_DECAP_BCLASS_CROWBAR) { return "crowbar"; }
	if (xClass == G->VR_ATT_DAGGER_)
	{
		return qstr::crowbar;
	}
	// if(xClass == VR_DECAP_BCLASS_CLUB) { return "club"; }
	if (xClass == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return qstr::club;
	}
	// if(xClass == VR_DECAP_BCLASS_MJOLNIR) { return "mjolnir"; }
	if (xClass == G->AID_LAVA_NAILS_)
	{
		return qstr::mjolnir;
	}
	// return "pommel";
	return qstr::pommel;
}

// vr_decap.qc:368
float VR_Decap_BluntClass (Ent b, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BluntClass);
	// if(xThing == VR_MTHING_FIST) { return VR_DECAP_BCLASS_FIST; }
	if (xThing == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if(xThing == VR_MTHING_GUN) { return VR_DECAP_BCLASS_GUN; }
	if (xThing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return G->TRUE_;
	}
	// if(xThing == VR_MTHING_CROWBAR) { return VR_DECAP_BCLASS_CROWBAR; }
	if (xThing == G->AID_PLASMA_)
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(xThing == VR_MTHING_CLUB) { return VR_DECAP_BCLASS_CLUB; }
	if (xThing == G->AID_LAVA_NAILS_)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(b.mh_wid == WID_MJOLNIR && b.mh_kind != VR_MKIND_POMMEL) { return VR_DECAP_BCLASS_MJOLNIR; }
	if (E (b)->mh_wid == 3.0f && E (b)->mh_kind != G->VR_ATT_DAGGER_)
	{
		return G->AID_LAVA_NAILS_;
	}
	// return VR_DECAP_BCLASS_POMMEL;
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_decap.qc:379
float VR_Decap_BluntHardness (float xSpeed, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BluntHardness);
	float s0, s1, d0, d1, w, ts, td, t0;
	// float s0 = cvar_hget(cvarh_vr_decap_pop_melee_soft_speed);
	s0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_soft_speed);
	// float s1 = max(s0 + 0.01, cvar_hget(cvarh_vr_decap_pop_melee_hard_speed));
	t0 = s0 + 0.00999999978f;
	s1 = qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_hard_speed));
	// float d0 = cvar_hget(cvarh_vr_decap_pop_melee_soft_damage);
	d0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_soft_damage);
	// float d1 = max(d0 + 0.01, cvar_hget(cvarh_vr_decap_pop_melee_hard_damage));
	t0 = d0 + 0.00999999978f;
	d1 = qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_hard_damage));
	// float w = min(1, max(0, cvar_hget(cvarh_vr_decap_pop_melee_damage_weight)));
	w = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_damage_weight)));
	// float ts = min(1, max(0, (xSpeed - s0) / (s1 - s0)));
	ts = qbi::min_ (1.0f, qbi::max_ (0.0f, (xSpeed - s0) / (s1 - s0)));
	// float td = min(1, max(0, (xDamage - d0) / (d1 - d0)));
	td = qbi::min_ (1.0f, qbi::max_ (0.0f, (xDamage - d0) / (d1 - d0)));
	// return (1 - w) * ts + w * td;
	return ((1.0f - w) * ts) + (w * td);
}

// vr_decap.qc:392
float VR_Decap_BluntChance (float xClass, float xSpeed, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BluntChance);
	float h, scale, t0;
	// float h = VR_Decap_BluntHardness(xSpeed, xDamage);
	h = qc::VR_Decap_BluntHardness (xSpeed, xDamage);
	// float scale = cvar_hget(cvarh_vr_decap_pop_pommel_scale);
	scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_pommel_scale);
	// if(xClass == VR_DECAP_BCLASS_FIST) { scale = cvar_hget(cvarh_vr_decap_pop_fist_scale); }
	if (xClass == G->cVR_OffHand)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_fist_scale);
		// else if(xClass == VR_DECAP_BCLASS_GUN) { scale = cvar_hget(cvarh_vr_decap_pop_gun_scale); }
	}
	else if (xClass == G->TRUE_)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_gun_scale);
		// else if(xClass == VR_DECAP_BCLASS_CROWBAR) { scale = cvar_hget(cvarh_vr_decap_pop_crowbar_scale); }
	}
	else if (xClass == G->VR_ATT_DAGGER_)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_crowbar_scale);
		// else if(xClass == VR_DECAP_BCLASS_CLUB) { scale = cvar_hget(cvarh_vr_decap_pop_club_scale); }
	}
	else if (xClass == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_club_scale);
		// else if(xClass == VR_DECAP_BCLASS_MJOLNIR) { scale = cvar_hget(cvarh_vr_decap_pop_mjolnir_scale); }
	}
	else if (xClass == G->AID_LAVA_NAILS_)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_mjolnir_scale);
	}
	// return min(1, max(0, scale) * pow(h, max(0, cvar_hget(cvarh_vr_decap_pop_melee_curve))));
	t0 = qbi::max_ (0.0f, scale);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_curve);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	t0 = t0 * bi::pow (h, F (OFS_RETURN));
	return qbi::min_ (1.0f, t0);
}

// vr_decap.qc:406
float VR_Decap_QuadPops (Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_QuadPops);
	float t0, t1;
	// return cvar_hget(cvarh_vr_decap_pop_quad) && (by.flags & FL_CLIENT) && by.super_damage_finished > time;
	t0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_quad);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (by)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (by)->super_damage_finished > G->time;
	}
	return t0 && t1;
}

// vr_decap.qc:412
float VR_Decap_Arm (Ent targ, Ent attacker, glm::vec3 xAt, glm::vec3 xVel, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Arm);
	float t1 = F (77509); // (read before written on a path: the VM's slot)
	bool t0;
	// if(!VR_Decap_Allowed(targ) || !VR_Decap_HowOn(xHow) ||
	t0 = !qc::VR_Decap_Allowed (targ);
	if (!t0)
	{
		t1 = !qc::VR_Decap_HowOn (xHow);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		// (targ.health <= 0 && (!VR_Decap_IsPop(xHow) || !cvar_hget(cvarh_vr_decap_corpses))))
		t1 = E (targ)->health <= 0.0f && (!qc::VR_Decap_IsPop (xHow) || !qbi::cvar_hget (G->cvarh_vr_decap_corpses));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_ent = targ;
	G->vr_decap_ent = targ;
	// vr_decap_by = attacker;
	G->vr_decap_by = attacker;
	// vr_decap_time = time;
	G->vr_decap_time = G->time;
	// vr_decap_vel = xVel;
	G->vr_decap_vel = xVel;
	// vr_decap_at = xAt;
	G->vr_decap_at = xAt;
	// vr_decap_how = xHow;
	G->vr_decap_how = xHow;
	// vr_decap_chance = 1;
	G->vr_decap_chance = 1.0f;
	// vr_decap_limb = -1;
	G->vr_decap_limb = -1.0f;
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:432
float VR_Decap_HeadBlow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadBlow);
	float t2 = F (82723); // (read before written on a path: the VM's slot)
	float bc, onHead, how, t0, t1;
	int b;
	glm::vec3 v3, v4, v6, v7;
	// if(hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || attacker != self || !(self.flags & FL_CLIENT) ||
	t0 = (G->hit_kind != G->TRUE_) || (G->hit_hand < 0.0f && G->hit_hand != qc::VR_HAND_FOOT); // (kickmelee2: the foot too)
	t1 = attacker != self;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// targ.health <= 0 || !VR_Decap_Allowed(targ))
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Decap_Allowed (targ);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity b = VR_Blow(hit_hand);
	b = qc::VR_Blow (self, G->hit_hand).ofs ();
	// if(b.mh_kind == VR_MKIND_SLAP)
	if (E (b)->mh_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// dprint(sprintf("decap: no: a slap (%s)\n", targ.classname));
		bi::dprint (bi::sprintf (qstr::decap_no_a_slap_s_nl, E (targ)->classname.bits ()));
		// return FALSE; // a slap never pops a head (vr_melee_slap)
		return 0.0f;
	}
	// if(b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR || b.mh_thing == VR_MTHING_FIST || b.mh_thing == VR_MTHING_GUN ||
	t0 = E (b)->mh_kind == G->VR_ATT_DAGGER_;
	if (!QI (t0))
	{
		t1 = E (b)->mh_wid == 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->cVR_OffHand;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// b.mh_thing == VR_MTHING_CROWBAR || b.mh_thing == VR_MTHING_CLUB)
		t1 = E (b)->mh_thing == G->AID_PLASMA_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->AID_LAVA_NAILS_;
	}
	if (t0 || t1)
	{
		// if(!VR_Decap_OnHead(targ, b.mh_c_pos, '0 0 0'))
		t0 = qc::VR_Decap_OnHead (targ, E (b)->mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
		{
			// dprint(sprintf("decap: no: a blunt blow off %s's head (frame %g)\n", targ.classname, targ.frame));
			bi::dprint (bi::sprintf (qstr::decap_no_a_blunt_blow_off, E (targ)->classname.bits (), E (targ)->frame));
			// return FALSE;
			return 0.0f;
		}
		// if(VR_Decap_IsZombie(targ) && xDamage < 25) { return FALSE; }
		t0 = qc::VR_Decap_IsZombie (targ);
		if (t0 && (xDamage < 25.0f))
		{
			return 0.0f;
		}
		// if(!VR_Decap_Arm(targ, attacker, b.mh_c_pos, VRGetHandVel(hit_hand) * VRMetersToUnits(), QVR_DECAP_BLUNT))
		v4 = qc::VR_BlowHandVel (self, G->hit_hand);
		v3 = v4 * qc::VRMetersToUnits ();
		t1 = qc::VR_Decap_Arm (targ, attacker, E (b)->mh_c_pos, v3, G->AID_PLASMA_);
		if (!QI (t1))
		{
			// return FALSE;
			return 0.0f;
		}
		// float bc = VR_Decap_BluntClass(b, b.mh_thing);
		bc = qc::VR_Decap_BluntClass (Ent (b), E (b)->mh_thing);
		// vr_decap_chance = VR_Decap_BluntChance(bc, b.mh_speed, xDamage);
		G->vr_decap_chance = qc::VR_Decap_BluntChance (bc, E (b)->mh_speed, xDamage);
		// vr_decap_why = sprintf("%s %.1f m/s %.0f damage, hardness %.2f", VR_Decap_BluntName(bc), b.mh_speed, xDamage,
		I (OFS_RETURN) = qc::VR_Decap_BluntName (bc).id ();
		// VR_Decap_BluntHardness(b.mh_speed, xDamage));
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_Decap_BluntHardness (E (b)->mh_speed, xDamage);
		G->vr_decap_why = game::Str (
		    bi::sprintf (qstr::s_1f_m_s_0f_damage, t1, E (b)->mh_speed, xDamage, F (OFS_RETURN)).id ());
		// return TRUE;
		return G->TRUE_;
	}
	// if(b.mh_thing != VR_MTHING_SWORD && b.mh_thing != VR_MTHING_AXE && b.mh_thing != VR_MTHING_SAW)
	t1 = E (b)->mh_thing != G->TRUE_;
	if (QI (t1))
	{
		t2 = E (b)->mh_thing != G->VR_ATT_DAGGER_;
	}
	t1 = t1 && t2;
	if (QI (t1))
	{
		t2 = E (b)->mh_thing != G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	if (t1 && t2)
	{
		// return FALSE;
		return 0.0f;
	}
	// float onHead = VR_Decap_OnMeleeHead(targ, b.mh_c_pos, b.mh_c_dir);
	onHead = qc::VR_Decap_OnMeleeHead (targ, E (b)->mh_c_pos, E (b)->mh_c_dir);
	// if(!onHead)
	if (!QI (onHead))
	{
		// targ.classname, targ.origin_z + targ.maxs_z - b.mh_c_pos_z, b.mh_c_f));
		t1 = E (targ)->origin.z + E (targ)->maxs.z;
		bi::dprint (
		    bi::sprintf (qstr::decap_no_the_blade_s_contact, E (targ)->classname.bits (), t1 - E (b)->mh_c_pos.z, E (b)->mh_c_f));
	}
	// if(onHead)
	if (onHead != 0.0f)
	{
		// float how = VR_Decap_Slash(hit_hand, b.mh_c_pos, TRUE);
		how = qc::VR_Decap_Slash (self, G->hit_hand, E (b)->mh_c_pos, G->TRUE_);
		// if(how && VR_Decap_Arm(targ, attacker, b.mh_c_pos, vr_decap_slashvel, how))
		if (how != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Decap_Arm (targ, attacker, E (b)->mh_c_pos, G->vr_decap_slashvel, how);
		}
		if (how && F (OFS_RETURN))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(VR_Decap_QuadPops(attacker) && VR_Decap_OnHead(targ, b.mh_c_pos, '0 0 0') &&
	}
	t1 = qc::VR_Decap_QuadPops (attacker);
	t2 = t1 != 0.0f;
	if (QI (t2))
	{
		F (OFS_RETURN) = qc::VR_Decap_OnHead (targ, E (b)->mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	t1 = t1 && F (OFS_RETURN);
	if (QI (t1))
	{
		// (!VR_Decap_IsZombie(targ) || xDamage >= 25))
		t2 = !qc::VR_Decap_IsZombie (targ);
		t2 = t2 || (xDamage >= 25.0f);
	}
	if (t1 && t2)
	{
		// return VR_Decap_Arm(targ, attacker, b.mh_c_pos, VRGetHandVel(hit_hand) * VRMetersToUnits(), QVR_DECAP_QUAD);
		v6 = qc::VR_BlowHandVel (self, G->hit_hand);
		v7 = v6 * qc::VRMetersToUnits ();
		return qc::VR_Decap_Arm (targ, attacker, E (b)->mh_c_pos, v7, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	}
	// return FALSE;
	return 0.0f;
}

// vr_decap.qc:496
float VR_Decap_Judged (Ent e)
{
	const FnFrame frame (fnum::VR_Decap_Judged);
	// return VR_Decap_Allowed(e);
	return qc::VR_Decap_Allowed (e);
}

// vr_decap.qc:513
float VR_Decap_Judge (Ent self, Ent targ, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Judge);
	float t1 = F (77554); // (read before written on a path: the VM's slot)
	float onZone, len, f, speed, slash, flatPart, flat, tilt, how, yes, t0;
	int b, zone, ternary_77525, kind, no, angles;
	glm::vec3 oldForward, oldRight, oldUp, at, p, ternary, q, line, vp, axis, across, side, v0;
	// vr_decap_judge_why = "";
	G->vr_decap_judge_why = qstr::empty;
	// vr_decap_judge_zone = 0;
	G->vr_decap_judge_zone = 0.0f;
	// if(xHand < 0 || !(self.flags & FL_CLIENT) || !VR_Decap_Judged(targ))
	t0 = xHand < 0.0f;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Decap_Judged (targ);
	}
	if (t0 || t1)
	{
		// return -1;
		return -1.0f;
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// if(b.mh_thing != VR_MTHING_SWORD && b.mh_thing != VR_MTHING_AXE && b.mh_thing != VR_MTHING_SAW)
	t0 = E (b)->mh_thing != G->TRUE_;
	if (QI (t0))
	{
		t1 = E (b)->mh_thing != G->VR_ATT_DAGGER_;
	}
	if ((t0 && t1) && E (b)->mh_thing != G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return -1;
		return -1.0f;
	}
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// vector at = b.mh_c_pos;
	at = E (b)->mh_c_pos;
	// float onZone = VR_Decap_OnMeleeHead(targ, at, b.mh_c_dir);
	onZone = qc::VR_Decap_OnMeleeHead (targ, at, E (b)->mh_c_dir);
	// vr_decap_judge_zone = onZone;
	G->vr_decap_judge_zone = onZone;
	// string zone = "zone none";
	zone = qstr::zone_none.id ();
	// if(VR_Decap_MeleeZone(targ))
	t0 = qc::VR_Decap_MeleeZone (targ) != 0.0f;
	if (QI (t0))
	{
		// vector p = hitmodel_target(targ) ? VR_Decap_ZonePoint(targ, at, b.mh_c_dir) : at;
		t0 = bi::hitmodel_target (targ) != 0.0f;
		if (QI (t0))
		{
			v0 = qc::VR_Decap_ZonePoint (targ, at, E (b)->mh_c_dir);
			ternary = v0;
		}
		else
		{
			ternary = at;
		}
		p = ternary;
		// vector q = vr_decap_zone_top;
		q = G->vr_decap_zone_top;
		// q_z = min(vr_decap_zone_top_z, max(vr_decap_zone_bottom_z, p_z));
		q.z = qbi::min_ (G->vr_decap_zone_top.z, qbi::max_ (G->vr_decap_zone_bottom.z, p.z));
		// zone = sprintf("zone %s %.1f/%.1f off %.1f below the head's middle", onZone ? "in" : "out", vlen(p - q),
		if (onZone != 0.0f)
		{
			ternary_77525 = qstr::in.id ();
		}
		else
		{
			ternary_77525 = qstr::out.id ();
		}
		F (OFS_RETURN) = qbi::vlen (p - q);
		// xHeadRadius, vr_decap_zone_top_z - p_z);
		zone = bi::sprintf (qstr::zone_s_1f_1f_off_1f,
		                    ternary_77525,
		                    F (OFS_RETURN),
		                    G->xHeadRadius,
		                    G->vr_decap_zone_top.z - p.z)
		           .id ();
	}
	// vector line = b.mh_far - b.mh_grip;
	line = E (b)->mh_far - E (b)->mh_grip;
	// float len = max(1, vlen(line));
	len = qbi::max_ (1.0f, qbi::vlen (line));
	// float f = ((at - b.mh_grip) * line) / (len * len);
	f = qdot (at - E (b)->mh_grip, line) / (len * len);
	// vector vp = VR_Melee_PointVel(b, min(1, f));
	vp = qc::VR_Melee_PointVel (Ent (b), qbi::min_ (1.0f, f));
	// momentummelee: a blow landed this frame by momentum (a rocket jump, a rope's swing, a fall, a leaping monster
	// met: VR_Melee_DecideOn) cuts at the blade's speed relative to the target, the hand's own and that together
	vp = vp + qc::VR_Melee_MomentumOf (Ent (b));
	// float speed = vlen(vp);
	speed = qbi::vlen (vp);
	// vector axis = normalize(b.mh_rfar - b.mh_rgrip);
	axis = qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip);
	// vector across = vp - axis * (vp * axis);
	across = vp - (axis * qdot (vp, axis));
	// float slash = atan2(vlen(across), fabs(vp * axis)) * VR_DEG;
	t0 = qbi::vlen (across);
	F (OFS_RETURN) = qbi::fabs (qdot (vp, axis));
	bi::atan2 (t0, F (OFS_RETURN));
	slash = F (OFS_RETURN) * G->VR_AIMCONE_DEG_;
	// makevectors(VRGetEntHandRot(self, xHand));
	bi::makevectors (
	    (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)));
	// vector side = VR_Blow_ToPlaySpace(v_right);
	side = qc::VR_Blow_ToPlaySpace (self, G->v_right);
	// side = normalize(side - axis * (side * axis));
	side = qbi::normalize (side - (axis * qdot (side, axis)));
	// float flatPart = fabs(across * side);
	flatPart = qbi::fabs (qdot (across, side));
	// float flat = atan2(flatPart, vlen(across - side * (across * side))) * VR_DEG;
	F (OFS_RETURN) = qbi::vlen (across - (side * qdot (across, side)));
	bi::atan2 (flatPart, F (OFS_RETURN));
	flat = F (OFS_RETURN) * G->VR_AIMCONE_DEG_;
	// float tilt = atan2(vp_z, sqrt(vp_x * vp_x + vp_y * vp_y)) * VR_DEG;
	F (OFS_RETURN) = qbi::sqrt ((vp.x * vp.x) + (vp.y * vp.y));
	bi::atan2 (vp.z, F (OFS_RETURN));
	tilt = F (OFS_RETURN) * G->VR_AIMCONE_DEG_;
	// string kind = VR_Melee_Category(b.mh_kind, b.mh_thing);
	kind = qc::VR_Melee_Category (E (b)->mh_kind, E (b)->mh_thing).id ();
	// vr_decap_quiet = TRUE;
	G->vr_decap_quiet = G->TRUE_;
	// float how = VR_Decap_Slash(xHand, at, TRUE);
	how = qc::VR_Decap_Slash (self, xHand, at, G->TRUE_);
	// vr_decap_quiet = FALSE;
	G->vr_decap_quiet = G->cVR_OffHand;
	// float yes = onZone && how && VR_Decap_HowOn(how);
	yes = (onZone && how) && qc::VR_Decap_HowOn (how);
	// string no = "";
	no = qstr::empty.id ();
	// if(!onZone)
	if (!QI (onZone))
	{
		// no = " - refused (not at the head or neck)";
		no = qstr::refused_not_at_the_head_or.id ();
		// else if(!how)
	}
	else if (!QI (how))
	{
		// no = sprintf(" - refused (%s)", vr_decap_no);
		no = bi::sprintf (qstr::refused_s, G->vr_decap_no).id ();
		// else if(!yes)
	}
	else if (!QI (yes))
	{
		// no = " - refused (Chainsaw off)";
		no = qstr::refused_chainsaw_off.id ();
	}
	// string angles = sprintf("slash %.0f deg flat %.0f deg tilt %.0f deg", slash, flat, tilt);
	angles = bi::sprintf (qstr::slash_0f_deg_flat_0f_deg, slash, flat, tilt).id ();
	// vr_decap_judge_why = sprintf("%s part %.2f (%s) %s speed %.1f m/s kind %s%s", zone, f, b.mh_part, angles, speed, kind, no);
	G->vr_decap_judge_why = game::Str (
	    bi::sprintf (qstr::s_part_2f_s_s_speed, zone, f, E (b)->mh_part.bits (), angles, speed, kind, no).id ());
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// return yes;
	return yes;
}

// vr_decap.qc:588
float VR_Decap_Damage (Ent targ, Ent inflictor, Ent attacker, float damage, float pop)
{
	const FnFrame frame (fnum::VR_Decap_Damage);
	float r;
	// float r = T_Damage(targ, inflictor, attacker, damage);
	r = qc::T_Damage (targ, inflictor, attacker, damage);
	// if(pop)
	if (pop != 0.0f)
	{
		// VR_Decap_After(targ);
		qc::VR_Decap_After (targ);
	}
	// return r;
	return r;
}

// vr_decap.qc:599
void VR_Decap_After (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_After);
	float zombie, oldHealth, cut, ternary, t0, t1;
	int by;
	// if(vr_decap_ent != targ)
	if (G->vr_decap_ent != targ)
	{
		// return;
		return;
	}
	// float zombie = VR_Decap_IsZombie(targ) || (vr_decap_limb >= 0 && VR_Limb_IsZombie(targ)); // (a limb: a mummy too)
	t0 = qc::VR_Decap_IsZombie (targ);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = G->vr_decap_limb >= 0.0f && qc::VR_Limb_IsZombie (targ);
	}
	zombie = t0 || t1;
	// if(vr_decap_time == time && zombie && targ.health > 0 && !targ.vr_gib &&
	t0 = (G->vr_decap_time == G->time) && zombie;
	if (QI (t0))
	{
		t1 = E (targ)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (targ)->vr_gib;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (targ.flags & FL_MONSTER) && (!VR_IsDummy(targ) || cvar_hget(cvarh_vr_dummy_gib))) // (the dummy: only if it dies)
		t1 = (float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_IsDummy (targ) || qbi::cvar_hget (G->cvarh_vr_dummy_gib);
	}
	if (t0 && t1)
	{
		// entity by = vr_decap_by;
		by = G->vr_decap_by.ofs ();
		// float oldHealth = targ.health;
		oldHealth = E (targ)->health;
		// vr_decap_ent = world;
		G->vr_decap_ent = G->world;
		// if(!VR_Decap_Roll(targ))
		t0 = qc::VR_Decap_Roll (targ);
		if (!QI (t0))
		{
			// return;
			return;
		}
		// targ.health = -1;
		targ.set (&qfields::health, -1.0f);
		// float cut = (vr_decap_limb >= 0) ? VR_Limb_Cut(targ, by, vr_decap_vel, vr_decap_how, vr_decap_limb, TRUE) :
		if (G->vr_decap_limb >= 0.0f)
		{
			t0 = qc::VR_Limb_Cut (targ, Ent (by), G->vr_decap_vel, G->vr_decap_how, G->vr_decap_limb, G->TRUE_);
			ternary = t0;
			// VR_Decap_Cut(targ, by, vr_decap_vel, vr_decap_how);
		}
		else
		{
			ternary = qc::VR_Decap_Cut (targ, Ent (by), G->vr_decap_vel, G->vr_decap_how);
		}
		cut = ternary;
		// if(!cut)
		if (!QI (cut))
		{
			// targ.health = oldHealth;
			targ.set (&qfields::health, oldHealth);
			// return;
			return;
		}
		// if(VR_AD_Code(targ))
		t0 = qc::VR_AD_Code (targ) != 0.0f;
		if (QI (t0))
		{
			// VR_AD_ZombieKilled(targ, by); // AD support: AD's Killed, its death the lying one (vr_ad_monsters.qc)
			qc::VR_AD_ZombieKilled (targ, Ent (by));
			// else
			// targ.th_die = VR_Decap_ZombieDie;
		}
		else
		{
			targ.set (&qfields::th_die, G->VR_Decap_ZombieDie);
			// Killed(targ, by); (sysdmg, A Damage 12: the kill tail too: T_Kill)
			qc::T_Kill (targ, Ent (by), Ent (by), 1.0f);
			// vr_decap_ent = world;
		}
	}
	G->vr_decap_ent = G->world;
	// };
}

// vr_decap.qc:641
Ent VR_Decap_ThrowHead (Ent c, Str m, glm::vec3 xAt, glm::vec3 xAng, glm::vec3 xVel, glm::vec3 xSpin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_ThrowHead);
	int h;
	// entity h = spawn();
	h = bi::spawn ().ofs ();
	// h.classname = c.classname; // (as the head a gibbing throws: the monster itself)
	Ent (h).set (&qfields::classname, E (c)->classname);
	// setmodel(h, m);
	bi::setmodel (Ent (h), m);
	// h.frame = 0;
	Ent (h).set (&qfields::frame, 0.0f);
	// h.model_scale = c.model_scale;
	Ent (h).set (&qfields::model_scale, E (c)->model_scale);
	// setorigin(h, xAt);
	bi::setorigin (Ent (h), xAt);
	// h.angles = xAng;
	Ent (h).set (&qfields::angles, xAng);
	// h.movetype = MOVETYPE_BOUNCE;
	Ent (h).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// h.takedamage = DAMAGE_NO;
	Ent (h).set (&qfields::takedamage, 0.0f);
	// h.solid = SOLID_NOT;
	Ent (h).set (&qfields::solid, 0.0f);
	// h.view_ofs = '0 0 8';
	Ent (h).set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
	// setsize(h, '-10 -10 0', '10 10 10');
	bi::setsize (Ent (h), glm::vec3 (-10.0f, -10.0f, 0.0f), glm::vec3 (10.0f, 10.0f, 10.0f));
	// h.velocity = xVel;
	Ent (h).set (&qfields::velocity, xVel);
	// h.avelocity = '0 0 0';
	Ent (h).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.flags = 0;
	Ent (h).set (&qfields::flags, 0.0f);
	// h.gorging = TRUE;
	Ent (h).set (&qfields::gorging, G->TRUE_);
	// h.think = HeadThink;
	Ent (h).set (&qfields::think, G->HeadThink);
	// h.nextthink = time + 1.5;
	Ent (h).set (&qfields::nextthink, G->time + 1.5f);
	// VR_MakeGibGrabbable(h);
	qc::VR_MakeGibGrabbable (Ent (h));
	// VR_Gib_MakeDestroyable(h, 1.5);
	qc::VR_Gib_MakeDestroyable (Ent (h), 1.5f);
	// VR_SmallGib_CarryMults(c, h); // (vr_smallgibs.qc) it carries its enemy's gib and brain counts: bursting it later
	qc::VR_SmallGib_CarryMults (c, Ent (h));
	// VR_Gore_WatchFling(h); // (it may stick to a ceiling or a wall)
	qc::VR_Gore_WatchFling (Ent (h));
	// h.vr_rigid = 1;
	Ent (h).set (&qfields::vr_rigid, 1.0f);
	// h.vr_spin = xSpin;
	Ent (h).set (&qfields::vr_spin, xSpin);
	// VR_Limb_SetMass(h, c, -1); // (its share of the ragdoll's mass; vr_limbs.qc)
	qc::VR_Limb_SetMass (Ent (h), c, -1.0f);
	// VR_Limb_EndFountain(h, c, -1, TRUE); // (its neck spurts as it flies)
	qc::VR_Limb_EndFountain (Ent (h), c, -1.0f, G->TRUE_);
	// particle2(xAt, xVel * 0.3, QVR_PARTICLE_PRESET_BLOOD, 30);
	bi::particle2 (xAt, xVel * 0.300000012f, G->TRUE_, 30.0f);
	// vr_decap_lasthead = h;
	G->vr_decap_lasthead = Ent (h);
	// return h;
	return Ent (h);
}

// vr_decap.qc:680
float VR_GoreSnd_Mouthed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreSnd_Mouthed);
	float t0;
	int h;
	// string h = VR_Decap_HeadModel(e);
	h = qc::VR_Decap_HeadModel (e).id ();
	// return h == "progs/h_guard.mdl" || h == "progs/h_mega.mdl" || h == "progs/h_knight.mdl" || h == "progs/h_hellkn.mdl" ||
	t0 = QCPP_SEQ (h, qstr::progs_h_guard_mdl) || QCPP_SEQ (h, qstr::progs_h_mega_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_knight_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_hellkn_mdl);
	// (adhead: AD's helmeted knights' heads as the knight's: the Death Guard's, the Crossbow Knight's)
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_dguard_mdl) || QCPP_SEQ (h, qstr::progs_h_dcrossbow_mdl);
	// h == "progs/h_ogre.mdl";
	return t0 || QCPP_SEQ (h, qstr::progs_h_ogre_mdl);
}

// vr_decap.qc:688
void VR_GoreSnd_Choke (Ent e, glm::vec3 xAt, float xStrength)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreSnd_Choke);
	float t0;
	// if(VR_GoreSnd_Mouthed(e) && goresound(QVR_GORESND_CHOKE, e, xAt, xStrength))
	t0 = qc::VR_GoreSnd_Mouthed (e);
	if (t0 != 0.0f)
	{
		bi::goresound (G->VR_ATT_DAGGER_, e, xAt, xStrength);
	}
	if (t0 && F (OFS_RETURN))
	{
		// dprint(sprintf("goresound: %s chokes\n", e.classname));
		bi::dprint (bi::sprintf (qstr::goresound_s_chokes_nl, E (e)->classname.bits ()));
	}
	// };
}

// vr_decap.qc:697
void VR_GoreSnd_Tear (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreSnd_Tear);
	// goresound(QVR_GORESND_TEAR, e, xAt, 1);
	bi::goresound (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, e, xAt, 1.0f);
	// };
}

// vr_decap.qc:704
void VR_Decap_FountainThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_FountainThink);
	float age, bone, stump, ternary, fade, beat, s, ternary_77513, t0, t5;
	int c;
	glm::vec3 neck, out, jitter, down, v0, v1;
	// entity c = self.owner;
	c = self->owner.ofs ();
	// float age = time - self.ltime;
	age = G->time - self->ltime;
	// float bone = self.vr_limb_bone; // (-1 the neck; a limb's stump: its joint, vr_limbs.qc)
	bone = self->vr_limb_bone;
	// float stump = (bone < 0) ? c.vr_headless : (ragdolllimbs(c, 2) & (1 << bone));
	if (bone < 0.0f)
	{
		ternary = E (c)->vr_headless;
	}
	else
	{
		t0 = bi::ragdolllimbs (Ent (c), 2.0f);
		ternary = (float)((int)t0 & (int)qbi::floor (bi::pow (2.0f, bone)));
	}
	stump = ternary;
	// if(age > self.wait || !stump || c.modelindex != self.cnt || !isragdoll(c))
	t5 = !stump;
	t0 = (age > self->wait) || t5;
	if (!QI (t0))
	{
		t5 = E (c)->modelindex != self->cnt;
	}
	if ((t0 || t5) || !bi::isragdoll (Ent (c)))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.nextthink = time + VR_DECAP_SPURT_TICK;
	self.set (&qfields::nextthink, G->time + G->VR_MELEE_FREE_GRIP_);
	// vector neck = ragdollcut(c, 4, bone);
	neck = bi::ragdollcut (Ent (c), 4.0f, bone);
	// vector out = ragdollcut(c, 5, bone);
	out = bi::ragdollcut (Ent (c), 5.0f, bone);
	// float fade = 1 - age / max(0.1, self.wait);
	t0 = age / qbi::max_ (0.100000001f, self->wait);
	fade = 1.0f - t0;
	// float beat = 0.55 + 0.45 * cos(age * VR_DECAP_BEAT * 2 * 3.14159265);
	t0 = 0.449999988f * qbi::cos (((age * G->VR_DECAP_BEAT_) * 2.0f) * 3.14159274f);
	beat = 0.550000012f + t0;
	// float s = fade * beat;
	s = fade * beat;
	// if(!self.vr_goresnd_beat)
	if (!QI (self->vr_goresnd_beat))
	{
		// self.vr_goresnd_beat = 1 / VR_DECAP_BEAT;
		self.set (&qfields::vr_goresnd_beat, 0.454545438f);
	}
	// if(age >= self.vr_goresnd_beat)
	if (age >= self->vr_goresnd_beat)
	{
		// self.vr_goresnd_beat = (floor(age * VR_DECAP_BEAT) + 1) / VR_DECAP_BEAT;
		t0 = qbi::floor (age * G->VR_DECAP_BEAT_) + 1.0f;
		self.set (&qfields::vr_goresnd_beat, t0 / G->VR_DECAP_BEAT_);
		// goresound(QVR_GORESND_SPURT, c, neck, fade * ((bone < 0) ? 1 : 0.8));
		if (bone < 0.0f)
		{
			ternary_77513 = 1.0f;
		}
		else
		{
			ternary_77513 = 0.800000012f;
		}
		bi::goresound (G->cVR_OffHand, Ent (c), neck, fade * ternary_77513);
	}
	// jitter_x = crandom() * 10;
	jitter.x = qc::crandom () * 10.0f;
	// jitter_y = crandom() * 10;
	jitter.y = qc::crandom () * 10.0f;
	// jitter_z = crandom() * 6;
	jitter.z = qc::crandom () * 6.0f;
	// particle2(neck + out * 1.5, out * (3 + 7 * s) + jitter * 0.04, QVR_PARTICLE_PRESET_BLOODTRAIL, 2 + ceil(4 * s));
	v0 = neck + (out * 1.5f);
	v1 = (out * (3.0f + (7.0f * s))) + (jitter * 0.0399999991f);
	t0 = 2.0f + qbi::ceil (4.0f * s);
	bi::particle2 (v0, v1, G->IID_HORN_OF_CONJURING_, t0);
	// if(time >= self.pausetime && s > 0.3)
	if ((G->time >= self->pausetime) && (s > 0.300000012f))
	{
		// self.pausetime = time + 0.3;
		self.set (&qfields::pausetime, G->time + 0.300000012f);
		// vector down = out;
		down = out;
		// down_z = 0;
		down.z = 0.0f;
		// down = normalize(down + jitter * 0.1 - '0 0 0.7');
		down = qbi::normalize ((down + (jitter * 0.100000001f)) - glm::vec3 (0.0f, 0.0f, 0.699999988f));
		// particle2(neck, down * 7, QVR_GORE_HIT, 6 + 3000); // (a blade's hit: kind 3)
		bi::particle2 (neck, down * 7.0f, G->IID_ANTIGRAV_, 3006.0f);
	}
	// };
}

// vr_decap.qc:751
void VR_Decap_PopEffects (Ent e, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_PopEffects);
	// VR_BloodMist(xAt, xVel, VR_DECAP_POP_SIZE);
	qc::VR_BloodMist (xAt, xVel, G->VR_MELEE_GUN_LAND_);
	// VR_Gore_Burst(xAt, xVel, VR_DECAP_POP_SIZE);
	qc::VR_Gore_Burst (xAt, xVel, G->VR_MELEE_GUN_LAND_);
	// VR_SmallGib_Burst(xAt, xVel, VR_DECAP_POP_SIZE, e); // its small gibs (vr_smallgibs.qc)
	qc::VR_SmallGib_Burst (xAt, xVel, G->VR_MELEE_GUN_LAND_, e);
	// VR_SmallGib_Brains(xAt, xVel, TRUE, e); // and its brain (vr_smallgibs.qc)
	qc::VR_SmallGib_Brains (xAt, xVel, G->TRUE_, e);
	// VR_SoundVaried(e, CHAN_AUTO, VR_Gib_SquishSound(FALSE), 1, ATTN_NORM);
	I (OFS_RETURN) = qc::VR_Gib_SquishSound (G->cVR_OffHand).id ();
	qc::VR_SoundVaried (e, G->cVR_OffHand, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	// sound(e, CHAN_BODY, "player/udeath.wav", 0.8, ATTN_NORM);
	qc::sound (e, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_udeath_wav, 0.800000012f, G->TRUE_);
	// vr_decap_pops++;
	G->vr_decap_pops = G->vr_decap_pops + 1.0f;
	// };
}

// vr_decap.qc:764
void VR_Decap_Effects (Ent e, glm::vec3 xVel, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Effects);
	float pop, i, len, t0, t10;
	int m, f;
	glm::vec3 neck, out, side, ternary, side2, v, v0, v1, v2;
	// float pop = VR_Decap_IsPop(xHow);
	pop = qc::VR_Decap_IsPop (xHow);
	// string m = VR_Decap_HeadModel(e);
	m = qc::VR_Decap_HeadModel (e).id ();
	// if(pop)
	if (pop != 0.0f)
	{
		// VR_Decap_PopEffects(e, ragdollcut(e, 0), xVel);
		qc::VR_Decap_PopEffects (e, bi::ragdollcut (e, 0.0f), xVel);
		// else if(m != "")
	}
	else if (QI (QCPP_SNE (m, qstr::empty)))
	{
		// VR_Decap_ThrowHead(e, m, ragdollcut(e, 0), ragdollcut(e, 1), ragdollcut(e, 2), ragdollcut(e, 3));
		v0 = bi::ragdollcut (e, 0.0f);
		v1 = bi::ragdollcut (e, 1.0f);
		v2 = bi::ragdollcut (e, 2.0f);
		qc::VR_Decap_ThrowHead (e, Str (m), v0, v1, v2, bi::ragdollcut (e, 3.0f));
	}
	// vector neck = ragdollcut(e, 4);
	neck = bi::ragdollcut (e, 4.0f);
	// vector out = ragdollcut(e, 5);
	out = bi::ragdollcut (e, 5.0f);
	// side_x = out_y;
	side.x = out.y;
	// side_y = -out_x;
	side.y = 0.0f - out.x;
	// side_z = 0;
	side.z = 0.0f;
	// side = (vlen(side) > 0.1) ? normalize(side) : '1 0 0';
	t0 = qbi::vlen (side) > 0.100000001f;
	if (QI (t0))
	{
		v0 = qbi::normalize (side);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	side = ternary;
	// side2_x = out_y * side_z - out_z * side_y;
	side2.x = (out.y * side.z) - (out.z * side.y);
	// side2_y = out_z * side_x - out_x * side_z;
	side2.y = (out.z * side.x) - (out.x * side.z);
	// side2_z = out_x * side_y - out_y * side_x;
	side2.z = (out.x * side.y) - (out.y * side.x);
	// woundevent(e, neck + out * 4, out * -1, QVR_WOUND_MELEE, 60, 0);
	bi::woundevent (e, neck + (out * 4.0f), out * -1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 60.0f, 0.0f);
	// woundevent(e, neck + side * 4, side * -1, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, neck + (side * 4.0f), side * -1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 50.0f, 0.0f);
	// woundevent(e, neck - side * 4, side, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, neck - (side * 4.0f), side, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 50.0f, 0.0f);
	// woundevent(e, neck + side2 * 4, side2 * -1, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, neck + (side2 * 4.0f), side2 * -1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 50.0f, 0.0f);
	// woundevent(e, neck - side2 * 4, side2, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, neck - (side2 * 4.0f), side2, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 50.0f, 0.0f);
	// if(e.vr_decap_died && time - e.vr_decap_died < 1.5)
	t0 = E (e)->vr_decap_died;
	t10 = t0 != 0.0f;
	if (QI (t10))
	{
		t10 = (G->time - E (e)->vr_decap_died) < 1.5f;
	}
	if (t0 && t10)
	{
		// VR_GoreSnd_Choke(e, neck, 1);
		qc::VR_GoreSnd_Choke (e, neck, 1.0f);
	}
	// if(!pop)
	if (!QI (pop))
	{
		// VR_GoreSnd_Tear(e, neck);
		qc::VR_GoreSnd_Tear (e, neck);
	}
	// if(!pop) // (a head pop's burst is there already)
	if (!QI (pop))
	{
		// VR_SoundVaried(e, CHAN_AUTO, VR_Gib_SquishSound(FALSE), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_Gib_SquishSound (G->cVR_OffHand).id ();
		qc::VR_SoundVaried (e, G->cVR_OffHand, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// sound(e, CHAN_BODY, "player/udeath.wav", 0.5, ATTN_NORM);
		qc::sound (e, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_udeath_wav, 0.5f, G->TRUE_);
		// VR_BloodMist(neck, xVel, 0.6);
		qc::VR_BloodMist (neck, xVel, 0.600000024f);
		// VR_Gore_Burst(neck, out, 0.5);
		qc::VR_Gore_Burst (neck, out, 0.5f);
	}
	// if(!pop && cvar_hget(cvarh_vr_smallgibs))
	t0 = !pop;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs);
	}
	if (t0 && F (OFS_RETURN))
	{
		// for(float i = 0; i < 3; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 3.0f))
				break;
			// vector v = out * (60 + random() * 60) + normalize(xVel) * 40 + side * (crandom() * 40) + '0 0 40';
			t0 = qbi::random () * 60.0f;
			v0 = out * (60.0f + t0);
			v1 = qbi::normalize (xVel) * 40.0f;
			v0 = v0 + v1;
			t0 = qc::crandom () * 40.0f;
			v = (v0 + (side * t0)) + glm::vec3 (0.0f, 0.0f, 40.0f);
			// VR_SmallGib_Tag(VR_SmallGib_Spawn(neck + out * 2, v, e), QVR_SGIB_SIT_MELEE);
			F (OFS_PARM0) = qc::VR_SmallGib_Spawn (neck + (out * 2.0f), v, e).bits ();
			F (OFS_PARM1) = G->TRUE_;
			QCPP_CALL (229083, 2, qct::VR_SmallGib_Tag);
			// }
			i = i + 1.0f;
		}
	}
	// float len = cvar_hget(cvarh_vr_decap_fountain);
	len = qbi::cvar_hget (G->cvarh_vr_decap_fountain);
	// if(len > 0)
	if (len > 0.0f)
	{
		// entity f = spawn();
		f = bi::spawn ().ofs ();
		// f.classname = "vr_decap_fountain";
		Ent (f).set (&qfields::classname, qstr::vr_decap_fountain);
		// f.owner = e;
		Ent (f).set (&qfields::owner, e);
		// f.ltime = time;
		Ent (f).set (&qfields::ltime, G->time);
		// f.wait = len;
		Ent (f).set (&qfields::wait, len);
		// f.cnt = e.modelindex;
		Ent (f).set (&qfields::cnt, E (e)->modelindex);
		// f.vr_limb_bone = -1; // (the neck)
		Ent (f).set (&qfields::vr_limb_bone, -1.0f);
		// f.think = VR_Decap_FountainThink;
		Ent (f).set (&qfields::think, G->VR_Decap_FountainThink);
		// f.nextthink = time;
		Ent (f).set (&qfields::nextthink, G->time);
	}
	// };
}

// vr_decap.qc:841
float VR_Decap_Cut (Ent e, Ent by, glm::vec3 xVel, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Cut);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float oldSolid, ternary, t0;
	glm::vec3 ternary_77507;
	// float oldSolid = e.solid;
	oldSolid = E (e)->solid;
	// if(e.solid != SOLID_NOT && e.solid != SOLID_NOT_BUT_TOUCHABLE)
	if (E (e)->solid != G->cVR_OffHand && E (e)->solid != G->AID_LAVA_NAILS_)
	{
		// e.solid = SOLID_NOT; // (a dead monster to the engine: its ragdoll)
		e.set (&qfields::solid, 0.0f);
	}
	// VR_AgArmor_CutPrepare(e, ragdolllimbs(e, 1)); // (its helmet: vr_agarmor.qc)
	qc::VR_AgArmor_CutPrepare (e, bi::ragdolllimbs (e, 1.0f));
	// VR_AxeStick_CutPrepare(e, ragdolllimbs(e, 1)); // (the blades stuck in its head fall: vr_axestick.qc)
	qc::VR_AxeStick_CutPrepare (e, bi::ragdolllimbs (e, 1.0f));
	// if(!ragdolldecap(e, xVel, VR_Decap_IsPop(xHow) ? max(0, cvar_hget(cvarh_vr_decap_pop_body_speed)) : 1))
	t0 = qc::VR_Decap_IsPop (xHow) != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_body_speed));
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	t0 = bi::ragdolldecap (e, xVel, ternary, by);
	if (!QI (t0))
	{
		// VR_AgArmor_CutDone(e, FALSE, xVel);
		qc::VR_AgArmor_CutDone (e, G->cVR_OffHand, xVel);
		// e.solid = oldSolid;
		e.set (&qfields::solid, oldSolid);
		// dprint(sprintf("decap: no: %s has no ragdoll to behead (Ragdolls off?)\n", e.classname));
		bi::dprint (bi::sprintf (qstr::decap_no_s_has_no_ragdoll, E (e)->classname.bits ()));
		// return FALSE;
		return 0.0f;
	}
	// VR_AxeStick_CutDone(e);
	qc::VR_AxeStick_CutDone (e);
	// e.vr_headless = 1; // (the engine's too)
	e.set (&qfields::vr_headless, 1.0f);
	// VR_AgArmor_CutDone(e, TRUE, VR_Decap_IsPop(xHow) ? xVel * 0.5 : ragdollcut(e, 2)); // (dislodged with the head)
	t0 = qc::VR_Decap_IsPop (xHow) != 0.0f;
	if (QI (t0))
	{
		ternary_77507 = xVel * 0.5f;
	}
	else
	{
		ternary_77507 = bi::ragdollcut (e, 2.0f);
	}
	qc::VR_AgArmor_CutDone (e, G->TRUE_, ternary_77507);
	// vr_decap_lasthead = world;
	G->vr_decap_lasthead = G->world;
	// VR_Decap_Effects(e, xVel, xHow);
	qc::VR_Decap_Effects (e, xVel, xHow);
	// VR_Skewer_CutOn(vr_decap_lasthead, e, by, xHow, ragdollcut(e, 4)); // (on the blade that cut it: vr_skewer.qc)
	bi::ragdollcut (e, 4.0f);
	qc::VR_Skewer_CutOn (G->vr_decap_lasthead, e, by, xHow, QV (OFS_RETURN));
	// vr_decap_count++;
	G->vr_decap_count = G->vr_decap_count + 1.0f;
	// VR_ARK_Decap(e, by, xHow); // QVR: Survival Arena's Neck Snapper (vr_arena_perks.qc)
	qc::VR_ARK_Decap (e, by, xHow);
	// if(VR_Decap_IsPop(xHow))
	t0 = qc::VR_Decap_IsPop (xHow) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("decap: %s's head popped by %s (%s)\n", e.classname, by.classname, VR_Decap_HowName(xHow)));
		I (OFS_RETURN) = qc::VR_Decap_HowName (xHow).id ();
		bi::dprint (
		    bi::sprintf (qstr::decap_s_s_head_popped_by, E (e)->classname.bits (), E (by)->classname.bits (), F (OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// VR_Decap_HowName(xHow), vlen(xVel) / VRMetersToUnits(), vlen(ragdollcut(e, 2))));
	t0 = qc::VR_Decap_HowName (xHow).bits ();
	t1 = qbi::vlen (xVel);
	t1 = t1 / qc::VRMetersToUnits ();
	F (OFS_RETURN) = qbi::vlen (bi::ragdollcut (e, 2.0f));
	bi::dprint (
	    bi::sprintf (qstr::decap_s_beheaded_by_s_s, E (e)->classname.bits (), E (by)->classname.bits (), t0, t1, F (OFS_RETURN)));
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:878
void VR_Decap_Killed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Killed);
	float t1;
	int t0;
	// e.vr_decap_died = time;
	e.set (&qfields::vr_decap_died, G->time);
	// if(vr_decap_ent != e || vr_decap_time != time)
	t1 = G->vr_decap_time != G->time;
	if ((G->vr_decap_ent != e) || t1)
	{
		// VR_Limb_BlastKilled(e); // (an explosion's kill: its limbs near the blast may pop, vr_limbs.qc)
		qc::VR_Limb_BlastKilled (e);
		// return;
		return;
	}
	// vr_decap_ent = world;
	G->vr_decap_ent = G->world;
	// if(vr_decap_limb >= 0)
	if (G->vr_decap_limb >= 0.0f)
	{
		// VR_Limb_Killed(e); // (the blow at a limb: vr_limbs.qc)
		qc::VR_Limb_Killed (e);
		// return;
		return;
	}
	// if(!VR_Decap_Roll(e) || !VR_Decap_Cut(e, vr_decap_by, vr_decap_vel, vr_decap_how))
	t0 = QI (!qc::VR_Decap_Roll (e));
	if (!t0)
	{
		t1 = !qc::VR_Decap_Cut (e, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how);
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// if(e.health < -1)
	if (E (e)->health < -1.0f)
	{
		// e.health = -1;
		e.set (&qfields::health, -1.0f);
	}
	// if(e.classname == "monster_zombie" || e.classname == "monster_mummy")
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_zombie));
	if (!t0)
	{
		t1 = QCPP_SEQ (E (e)->classname, qstr::monster_mummy);
	}
	if (QF (t0) || t1)
	{
		// e.th_die = VR_Decap_ZombieDie; // (a mummy's death always gibs it: mummy_die)
		e.set (&qfields::th_die, G->VR_Decap_ZombieDie);
	}
	// };
}

// vr_decap.qc:908
void VR_Decap_ZombieDie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_ZombieDie);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// self.inpain = 0;
	self.set (&qfields::inpain, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.deadflag = DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// };
}

// vr_decap.qc:919
float VR_Decap_HeadCorpseBlow (Ent c, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadCorpseBlow);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float t8 = F (82767); // (read before written on a path: the VM's slot)
	float thing, head, speed, dmg, ternary, bc, on, how, t0, t6;
	int b;
	glm::vec3 v6, v7;
	// if(!cvar_hget(cvarh_vr_decap) || !cvar_hget(cvarh_vr_decap_corpses) || !VR_Decap_Allowed(c))
	t0 = !qbi::cvar_hget (G->cvarh_vr_decap);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_decap_corpses);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Decap_Allowed (c);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_limb = -1;
	G->vr_decap_limb = -1.0f;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (game::self (), xHand).ofs ();
	// float thing = VR_Melee_Thing(self, xHand);
	thing = qc::VR_Melee_Thing (G->self, xHand);
	// if((b.mh_thing == thing && (b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR)) || thing == VR_MTHING_FIST || thing == VR_MTHING_GUN ||
	t0 = E (b)->mh_thing == thing;
	if (QI (t0))
	{
		t1 = E (b)->mh_kind == G->VR_ATT_DAGGER_ || E (b)->mh_wid == 3.0f;
	}
	t0 = t0 && t1;
	t0 = t0 || (thing == G->cVR_OffHand);
	t0 = t0 || (thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// thing == VR_MTHING_CROWBAR || thing == VR_MTHING_CLUB)
	t0 = t0 || (thing == G->AID_PLASMA_);
	if (t0 || (thing == G->AID_LAVA_NAILS_))
	{
		// float head = ragdollhead(c, xAt, 0); // a head hit, without the blade's neck extension
		head = bi::ragdollhead (c, xAt, 0.0f);
		// if(head < 0) { head = VR_Decap_OnHead(c, xAt, '0 0 0'); }
		if (head < 0.0f)
		{
			head = qc::VR_Decap_OnHead (c, xAt, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// if(!head)
		if (!QI (head))
		{
			// return FALSE;
			return 0.0f;
		}
		// float speed = vlen(VRGetHandVel(xHand));
		speed = qbi::vlen ((E (G->self)->handvel * float (xHand != G->cVR_OffHand)) +
		                   (E (G->self)->offhandvel * float (xHand == G->cVR_OffHand)));
		// float dmg = VR_Gib_StrikeDamage(speed) * (VRIsHandWeaponless(self, xHand) ? 1 : 1.5);
		t1 = qc::VR_Gib_StrikeDamage (speed);
		if ((((E (G->self)->weapon * (xHand != G->cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) ==
		     0.0f) != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 1.5f;
		}
		dmg = t1 * ternary;
		// float bc = VR_Decap_BluntClass(b, thing);
		bc = qc::VR_Decap_BluntClass (Ent (b), thing);
		// if(!VR_Decap_QuadPops(self))
		t1 = qc::VR_Decap_QuadPops (G->self);
		if (!QI (t1))
		{
			// vr_decap_by = self;
			G->vr_decap_by = G->self;
			// vr_decap_chance = VR_Decap_BluntChance(bc, speed, dmg);
			G->vr_decap_chance = qc::VR_Decap_BluntChance (bc, speed, dmg);
			// vr_decap_how = QVR_DECAP_BLUNT;
			G->vr_decap_how = G->AID_PLASMA_;
			// vr_decap_why = sprintf("%s at a corpse %.1f m/s %.0f damage", VR_Decap_BluntName(bc), speed, dmg);
			I (OFS_RETURN) = qc::VR_Decap_BluntName (bc).id ();
			G->vr_decap_why = game::Str (bi::sprintf (qstr::s_at_a_corpse_1f_m, F (OFS_RETURN), speed, dmg).id ());
			// if(!VR_Decap_Roll(c))
			t1 = qc::VR_Decap_Roll (c);
			if (!QI (t1))
			{
				// return FALSE;
				return 0.0f;
			}
			// return VR_Decap_Cut(c, self, VRGetHandVel(xHand) * VRMetersToUnits(), QVR_DECAP_BLUNT);
		}
		v6 = (E (G->self)->handvel * float (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhandvel * float (xHand == G->cVR_OffHand));
		v7 = v6 * qc::VRMetersToUnits ();
		return qc::VR_Decap_Cut (c, G->self, v7, G->AID_PLASMA_);
	}
	// if(b.mh_thing != VR_MTHING_SWORD && b.mh_thing != VR_MTHING_AXE && b.mh_thing != VR_MTHING_SAW)
	t6 = E (b)->mh_thing != G->TRUE_;
	if (QI (t6))
	{
		t8 = E (b)->mh_thing != G->VR_ATT_DAGGER_;
	}
	t6 = t6 && t8;
	if (QI (t6))
	{
		t8 = E (b)->mh_thing != G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	if (t6 && t8)
	{
		// return FALSE;
		return 0.0f;
	}
	// float on = ragdollhead(c, xAt, cvar_hget(cvarh_vr_decap_neck));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_decap_neck);
	on = bi::ragdollhead (c, xAt, F (OFS_RETURN));
	// if(on < 0)
	if (on < 0.0f)
	{
		// on = (hitmodel_target(c) && VR_Decap_OnMeleeHead(c, xAt, VR_Blow_ToWorld(b.mh_vfar)));
		t6 = bi::hitmodel_target (c);
		if (t6 != 0.0f)
		{
			QSETV (OFS_RETURN, qc::VR_Blow_ToWorld (game::self (), E (b)->mh_vfar));
			F (OFS_RETURN) = qc::VR_Decap_OnMeleeHead (c, xAt, QV (OFS_RETURN));
		}
		on = t6 && F (OFS_RETURN);
	}
	// if(!on)
	if (!QI (on))
	{
		// return FALSE;
		return 0.0f;
	}
	// float how = VR_Decap_Slash(xHand, xAt, FALSE);
	how = qc::VR_Decap_Slash (game::self (), xHand, xAt, G->cVR_OffHand);
	// return how && VR_Decap_HowOn(how) && VR_Decap_Cut(c, self, vr_decap_slashvel, how);
	if (how != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_HowOn (how);
	}
	t6 = how && F (OFS_RETURN);
	if (QI (t6))
	{
		F (OFS_RETURN) = qc::VR_Decap_Cut (c, G->self, G->vr_decap_slashvel, how);
	}
	return t6 && F (OFS_RETURN);
}

// vr_decap.qc:974
float VR_Decap_HeadSaw (Ent e, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadSaw);
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float on, ternary, ternary_77516, t0, t2;
	int b;
	glm::vec3 vel, dir, ternary_77513, v0, v6;
	// if(!cvar_hget(cvarh_vr_decap) || !cvar_hget(cvarh_vr_decap_chainsaw) || !VR_Decap_Allowed(e))
	t0 = !qbi::cvar_hget (G->cvarh_vr_decap);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_decap_chainsaw);
	}
	if ((t0 || t1) || !qc::VR_Decap_Allowed (e))
	{
		// return 0;
		return 0.0f;
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (game::self (), xHand).ofs ();
	// vector vel = VR_Blow_ToWorld(VR_Melee_PointVel(b, 1)) * VRMetersToUnits();
	v0 = qc::VR_Blow_ToWorld (game::self (), qc::VR_Melee_PointVel (Ent (b), 1.0f));
	vel = v0 * qc::VRMetersToUnits ();
	// vector dir = normalize(VRGetMuzzlePos(xHand) - VRGetHandPos(xHand));
	v6 = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	     (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
	dir = qbi::normalize (v6 - ((E (G->self)->handpos * float (xHand != G->cVR_OffHand)) +
	                            (E (G->self)->offhandpos * float (xHand == G->cVR_OffHand))));
	// if(e.health <= 0 || e.vr_corpse == 2 || e.vr_corpse_dying)
	t2 = E (e)->health <= 0.0f || E (e)->vr_corpse == 2.0f;
	if (t2 || E (e)->vr_corpse_dying)
	{
		// if(!cvar_hget(cvarh_vr_decap_corpses))
		t2 = qbi::cvar_hget (G->cvarh_vr_decap_corpses);
		if (!QI (t2))
		{
			// return 0;
			return 0.0f;
		}
		// float on = ragdollhead(e, xAt, cvar_hget(cvarh_vr_decap_neck));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_decap_neck);
		on = bi::ragdollhead (e, xAt, F (OFS_RETURN));
		// if(on < 0)
		if (on < 0.0f)
		{
			// on = (hitmodel_target(e) && VR_Decap_OnMeleeHead(e, xAt, vel));
			t2 = bi::hitmodel_target (e);
			if (t2 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_Decap_OnMeleeHead (e, xAt, vel);
			}
			on = t2 && F (OFS_RETURN);
		}
		// return (on && VR_Decap_Cut(e, self, vel, QVR_DECAP_SAW)) ? 2 : 0;
		if (on != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Decap_Cut (e, G->self, vel, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		if (on && F (OFS_RETURN))
		{
			ternary = 2.0f;
			return ternary;
		}
		ternary = 0.0f;
		return ternary;
	}
	// if(!VR_Decap_OnMeleeHead(e, xAt, hitmodel_target(e) ? vel : dir))
	t2 = bi::hitmodel_target (e) != 0.0f;
	if (QI (t2))
	{
		ternary_77513 = vel;
	}
	else
	{
		ternary_77513 = dir;
	}
	t2 = qc::VR_Decap_OnMeleeHead (e, xAt, ternary_77513);
	if (!QI (t2))
	{
		// return 0;
		return 0.0f;
	}
	// return VR_Decap_Arm(e, self, xAt, vel, QVR_DECAP_SAW) ? 1 : 0;
	t2 = qc::VR_Decap_Arm (e, G->self, xAt, vel, G->QVR_HS_LEFT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI (t2))
	{
		ternary_77516 = 1.0f;
		return ternary_77516;
	}
	ternary_77516 = 0.0f;
	return ternary_77516;
}

// vr_decap.qc:1005
float VR_Decap_HeadThrown (Ent m, Ent xAxe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadThrown);
	float t1 = F (82770); // (read before written on a path: the VM's slot)
	float speed, t0;
	int by;
	glm::vec3 vel, at;
	// if(!cvar_hget(cvarh_vr_decap) || !cvar_hget(cvarh_vr_decap_thrown) || !VR_Decap_Allowed(m))
	t0 = !qbi::cvar_hget (G->cvarh_vr_decap);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_decap_thrown);
	}
	if ((t0 || t1) || !qc::VR_Decap_Allowed (m))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector vel = xAxe.velocity;
	vel = E (xAxe)->velocity;
	// vector at = xAxe.vr_stick_at;
	at = E (xAxe)->vr_stick_at;
	// if(!VR_Decap_OnHead(m, at, vel))
	t0 = qc::VR_Decap_OnHead (m, at, vel);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float speed = vlen(vel) / VRMetersToUnits();
	t0 = qbi::vlen (vel);
	speed = t0 / qc::VRMetersToUnits ();
	// if(speed < cvar_hget(cvarh_vr_decap_speed))
	t0 = speed < qbi::cvar_hget (G->cvarh_vr_decap_speed);
	if (QI (t0))
	{
		// dprint(sprintf("decap: no: a thrown axe too slow (%.1f m/s) at the head\n", speed));
		bi::dprint (bi::sprintf (qstr::decap_no_a_thrown_axe_too, speed));
		// return FALSE;
		return 0.0f;
	}
	// entity by = VR_Throw_Thrower(xAxe);
	by = qc::VR_Throw_Thrower (xAxe).ofs ();
	// if(m.health > 0)
	if (E (m)->health > 0.0f)
	{
		// return VR_Decap_Arm(m, by, at, vel, QVR_DECAP_THROWN);
		return qc::VR_Decap_Arm (m, Ent (by), at, vel, G->VR_ATT_DAGGER_);
	}
	// if(time - m.vr_decap_died < VR_DECAP_DIED_LATE)
	if ((G->time - E (m)->vr_decap_died) < G->VR_BLADE_FROM_CLUB_)
	{
		// VR_Decap_Cut(m, by, vel, QVR_DECAP_THROWN);
		qc::VR_Decap_Cut (m, Ent (by), vel, G->VR_ATT_DAGGER_);
	}
	// return FALSE;
	return 0.0f;
}

// vr_decap.qc:1059
void VR_Decap_HeadPellet (Ent e, float xDamage, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadPellet);
	float t0, t1;
	glm::vec3 v0;
	// if(!vr_decap_weapon || !vr_sgib_blast || !VR_Decap_Allowed(e))
	t1 = !G->vr_sgib_blast;
	if (((!G->vr_decap_weapon) || t1) || !qc::VR_Decap_Allowed (e))
	{
		// return;
		return;
	}
	// if(e.vr_decap_bserial != vr_sgib_blastserial)
	if (E (e)->vr_decap_bserial != G->vr_sgib_blastserial)
	{
		// e.vr_decap_bserial = vr_sgib_blastserial;
		e.set (&qfields::vr_decap_bserial, G->vr_sgib_blastserial);
		// e.vr_decap_bdmg = 0;
		e.set (&qfields::vr_decap_bdmg, 0.0f);
		// e.vr_decap_bhead = 0;
		e.set (&qfields::vr_decap_bhead, 0.0f);
		// e.vr_decap_bat = '0 0 0';
		e.set (&qfields::vr_decap_bat, glm::vec3 (0.0f, 0.0f, 0.0f));
		// e.vr_decap_bn = 0;
		e.set (&qfields::vr_decap_bn, 0.0f);
		// e.vr_decap_bdir = '0 0 0';
		e.set (&qfields::vr_decap_bdir, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// e.vr_decap_bdmg = e.vr_decap_bdmg + xDamage;
	e.set (&qfields::vr_decap_bdmg, E (e)->vr_decap_bdmg + xDamage);
	// e.vr_decap_bdir = e.vr_decap_bdir + normalize(xDir);
	v0 = E (e)->vr_decap_bdir;
	v0 = v0 + qbi::normalize (xDir);
	e.set (&qfields::vr_decap_bdir, v0);
	// if(VR_Decap_OnHead(e, xAt, xDir))
	t0 = qc::VR_Decap_OnHead (e, xAt, xDir) != 0.0f;
	if (QI (t0))
	{
		// e.vr_decap_bhead = e.vr_decap_bhead + xDamage;
		e.set (&qfields::vr_decap_bhead, E (e)->vr_decap_bhead + xDamage);
		// e.vr_decap_bat = e.vr_decap_bat + xAt;
		e.set (&qfields::vr_decap_bat, E (e)->vr_decap_bat + xAt);
		// e.vr_decap_bn = e.vr_decap_bn + 1;
		e.set (&qfields::vr_decap_bn, E (e)->vr_decap_bn + 1.0f);
	}
	// };
}

// vr_decap.qc:1086
float VR_Decap_HeadBlastArm (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadBlastArm);
	float share, least, t0, t1;
	glm::vec3 at;
	// if(!vr_decap_weapon || !vr_sgib_blast || !(self.flags & FL_CLIENT) || targ.vr_decap_bserial != vr_sgib_blastserial ||
	t1 = !G->vr_sgib_blast;
	t0 = (!G->vr_decap_weapon) || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (targ)->vr_decap_bserial != G->vr_sgib_blastserial;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// targ.vr_decap_bn <= 0)
		t1 = E (targ)->vr_decap_bn <= 0.0f;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float share = targ.vr_decap_bhead / max(0.001, targ.vr_decap_bdmg);
	t0 = E (targ)->vr_decap_bhead;
	share = t0 / qbi::max_ (0.00100000005f, E (targ)->vr_decap_bdmg);
	// float least = min(1, max(0, cvar_hget(cvarh_vr_decap_head_share)));
	least = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_head_share)));
	// if(share < least && !VR_Decap_QuadPops(self))
	if (share < least && !qc::VR_Decap_QuadPops (self))
	{
		// least));
		bi::dprint (bi::sprintf (qstr::decap_no_s_2f_of_the, E (targ)->classname.bits (), share, least));
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Decap_IsZombie(targ) && targ.vr_decap_bdmg < VR_DECAP_ZOMBIE_DOWN)
	t0 = qc::VR_Decap_IsZombie (targ);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (targ)->vr_decap_bdmg < G->IID_ROCKETS_;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector at = targ.vr_decap_bat * (1 / targ.vr_decap_bn);
	at = E (targ)->vr_decap_bat * (1.0f / E (targ)->vr_decap_bn);
	// if(!VR_Decap_Arm(targ, self, at, normalize(targ.vr_decap_bdir) * VR_DECAP_SHOT_SPEED, vr_decap_weapon))
	t0 = qc::VR_Decap_Arm (targ, self, at, qbi::normalize (E (targ)->vr_decap_bdir) * G->VR_GRENSHOT_KNOCK_MIN_, G->vr_decap_weapon);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = VR_Decap_PopChance(vr_decap_weapon, vlen(at - vr_decap_src),
	F (OFS_RETURN) = qbi::vlen (at - G->vr_decap_src);
	// targ.vr_decap_bn / max(1, vr_decap_pellets));
	t0 = E (targ)->vr_decap_bn;
	t1 = F (OFS_RETURN);
	t0 = t0 / qbi::max_ (1.0f, G->vr_decap_pellets);
	G->vr_decap_chance = qc::VR_Decap_PopChance (G->vr_decap_weapon, t1, t0);
	// vr_decap_why = sprintf("%g of %g pellets at the head", targ.vr_decap_bn, vr_decap_pellets);
	G->vr_decap_why = game::Str (
	    bi::sprintf (qstr::g_of_g_pellets_at_the, E (targ)->vr_decap_bn, G->vr_decap_pellets).id ());
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:1118
float VR_Decap_HeadBoltArm (Ent self, Ent targ, glm::vec3 xAt, glm::vec3 xDir, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadBoltArm);
	float t1 = F (82770); // (read before written on a path: the VM's slot)
	float t0;
	// if(vr_decap_weapon != QVR_DECAP_LIGHTNING || !(self.flags & FL_CLIENT) || !targ.takedamage ||
	t0 = G->vr_decap_weapon != G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !E (targ)->takedamage;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// !VR_Decap_Allowed(targ) || !VR_Decap_OnHead(targ, xAt, xDir))
		t1 = !qc::VR_Decap_Allowed (targ);
	}
	if ((t0 || t1) || !qc::VR_Decap_OnHead (targ, xAt, xDir))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Decap_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN)
	t0 = qc::VR_Decap_IsZombie (targ);
	if (t0 && (xDamage < G->IID_ROCKETS_))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Decap_Arm(targ, self, xAt, normalize(xDir) * VR_DECAP_SHOT_SPEED, QVR_DECAP_LIGHTNING))
	t0 = qc::VR_Decap_Arm (targ, self, xAt, qbi::normalize (xDir) * G->VR_GRENSHOT_KNOCK_MIN_, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = VR_Decap_PopChance(QVR_DECAP_LIGHTNING, vlen(xAt - (self.origin + self.view_ofs)), 1);
	G->vr_decap_chance = qc::VR_Decap_PopChance (G->QVR_HS_RIGHT_HIP_HOLSTER_,
	                                             qbi::vlen (xAt - (self->origin + self->view_ofs)),
	                                             1.0f);
	// vr_decap_why = "a bolt";
	G->vr_decap_why = qstr::a_bolt;
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:1154
float VR_Decap_PopChance (float xHow, float xDist, float xShare)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_PopChance);
	float near_, far_, t, ssg, scale, ternary, falloff, ternary_77509, w, pellets, t0, t1;
	// if(xHow != QVR_DECAP_SHOTGUN && xHow != QVR_DECAP_SSG && xHow != QVR_DECAP_LIGHTNING && xHow != QVR_DECAP_REVOLVER)
	t0 = (xHow != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (xHow != G->AID_LAVA_NAILS_);
	t0 = t0 && (xHow != G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (t0 && (xHow != G->IID_EMPATHY_SHIELDS_))
	{
		// return 1;
		return 1.0f;
	}
	// if(xHow == QVR_DECAP_LIGHTNING && cvar_hget(cvarh_vr_decap_pop_lightning_always))
	if (xHow == G->QVR_HS_RIGHT_HIP_HOLSTER_ && qbi::cvar_hget (G->cvarh_vr_decap_pop_lightning_always))
	{
		// return 1;
		return 1.0f;
	}
	// float near = max(0, cvar_hget(cvarh_vr_decap_pop_always_range)) * VR_DECAP_PLAYER_LENGTH;
	near_ = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_always_range)) * G->AR_NAV_NEAR_;
	// float far = max(near, cvar_hget(cvarh_vr_decap_pop_never_range) * VR_DECAP_PLAYER_LENGTH);
	far_ = qbi::max_ (near_, qbi::cvar_hget (G->cvarh_vr_decap_pop_never_range) * G->AR_NAV_NEAR_);
	// if(xDist <= near)
	if (xDist <= near_)
	{
		// return 1;
		return 1.0f;
	}
	// if(xDist >= far)
	if (xDist >= far_)
	{
		// return 0;
		return 0.0f;
	}
	// float t = (xDist - near) / (far - near);
	t = (xDist - near_) / (far_ - near_);
	// float ssg = xHow != QVR_DECAP_SHOTGUN;
	ssg = xHow != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// float scale = max(0, cvar_hget(ssg ? cvarh_vr_decap_pop_ssg_scale : cvarh_vr_decap_pop_sg_scale));
	if (ssg != 0.0f)
	{
		ternary = G->cvarh_vr_decap_pop_ssg_scale;
	}
	else
	{
		ternary = G->cvarh_vr_decap_pop_sg_scale;
	}
	scale = qbi::max_ (0.0f, qbi::cvar_hget (ternary));
	// float falloff = max(0, cvar_hget(ssg ? cvarh_vr_decap_pop_ssg_falloff : cvarh_vr_decap_pop_sg_falloff));
	if (ssg != 0.0f)
	{
		ternary_77509 = G->cvarh_vr_decap_pop_ssg_falloff;
	}
	else
	{
		ternary_77509 = G->cvarh_vr_decap_pop_sg_falloff;
	}
	falloff = qbi::max_ (0.0f, qbi::cvar_hget (ternary_77509));
	// if(xHow == QVR_DECAP_REVOLVER)
	if (xHow == G->IID_EMPATHY_SHIELDS_)
	{
		// scale = max(0, cvar_hget(cvarh_vr_decap_pop_revolver_scale));
		scale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_revolver_scale));
		// falloff = max(0, cvar_hget(cvarh_vr_decap_pop_revolver_falloff));
		falloff = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_revolver_falloff));
	}
	// float w = min(1, max(0, cvar_hget(cvarh_vr_decap_pop_pellet_weight)));
	w = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_pellet_weight)));
	// float pellets = (1 - w) + w * min(1, max(0, xShare));
	t0 = 1.0f - w;
	t1 = w * qbi::min_ (1.0f, qbi::max_ (0.0f, xShare));
	pellets = t0 + t1;
	// return min(1, scale * pow(1 - t, falloff) * pellets);
	t0 = scale * bi::pow (1.0f - t, falloff);
	return qbi::min_ (1.0f, t0 * pellets);
}

// vr_decap.qc:1191
float VR_Decap_Roll (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Roll);
	float c, ternary, r, won, t1;
	int ternary_77504;
	bool t0;
	// float c = vr_decap_chance * max(0, cvar_hget(vr_decap_limb >= 0 ? cvarh_vr_limbs_chance_scale : cvarh_vr_decap_chance_scale));
	if (G->vr_decap_limb >= 0.0f)
	{
		ternary = G->cvarh_vr_limbs_chance_scale;
	}
	else
	{
		ternary = G->cvarh_vr_decap_chance_scale;
	}
	c = G->vr_decap_chance * qbi::max_ (0.0f, qbi::cvar_hget (ternary));
	// vr_decap_chance = 1;
	G->vr_decap_chance = 1.0f;
	// if(c >= 1)
	if (c >= 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(VR_Decap_QuadPops(vr_decap_by))
	t0 = qc::VR_Decap_QuadPops (G->vr_decap_by) != 0.0f;
	if (t0)
	{
		// VR_Decap_HowName(vr_decap_how), vr_decap_why));
		I (OFS_RETURN) = qc::VR_Decap_HowName (G->vr_decap_how).id ();
		bi::dprint (
		    bi::sprintf (qstr::decap_pop_chance_3f_on_s, c, E (e)->classname.bits (), F (OFS_RETURN), G->vr_decap_why));
		// return TRUE;
		return G->TRUE_;
	}
	// float r = cvar_hget(cvarh_vr_decap_pop_roll);
	r = qbi::cvar_hget (G->cvarh_vr_decap_pop_roll);
	// if(r < 0)
	if (r < 0.0f)
	{
		// r = random();
		r = qbi::random ();
	}
	// float won = r < c;
	won = r < c;
	// vr_decap_rolls++;
	G->vr_decap_rolls = G->vr_decap_rolls + 1.0f;
	// if(won)
	if (won != 0.0f)
	{
		// vr_decap_rollpops++;
		G->vr_decap_rollpops = G->vr_decap_rollpops + 1.0f;
	}
	// dprint(sprintf("decap: pop chance %.3f on %s (%s, %s): rolled %.3f, %s\n", c, e.classname, VR_Decap_HowName(vr_decap_how),
	// vr_decap_why, r, won ? "popped" : "no pop"));
	t1 = qc::VR_Decap_HowName (G->vr_decap_how).bits ();
	if (won != 0.0f)
	{
		ternary_77504 = qstr::popped.id ();
	}
	else
	{
		ternary_77504 = qstr::no_pop.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::decap_pop_chance_3f_on_s_2, c, E (e)->classname.bits (), t1, G->vr_decap_why, r, ternary_77504));
	// return won;
	return won;
}

// vr_decap.qc:1225
float VR_Decap_HeadThrownArm (Ent targ, Ent xThing, Ent by, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadThrownArm);
	float t1 = F (82770); // (read before written on a path: the VM's slot)
	float t2 = F (82801); // (read before written on a path: the VM's slot)
	float quad, mass, least, chance, ternary, t0;
	glm::vec3 vel;
	// if(!(by.flags & FL_CLIENT) || targ.health <= 0 || !(targ.flags & FL_MONSTER) || !VR_Decap_Allowed(targ) ||
	t0 = !(float)((int)E (by)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Decap_Allowed (targ);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (vr_decap_ent == targ && vr_decap_time == time))
		t2 = G->vr_decap_time == G->time;
		t1 = (G->vr_decap_ent == targ) && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float quad = VR_Decap_QuadPops(by);
	quad = qc::VR_Decap_QuadPops (by);
	// if(xThing.classname == "thrown_weapon" && !quad &&
	t1 = !quad;
	t0 = QCPP_SEQ (E (xThing)->classname, qstr::thrown_weapon) && t1;
	if (QI (t0))
	{
		// (xThing.weapon == WID_SWORD || xThing.weapon == WID_AXE || xThing.weapon == WID_CHAINSAW || xThing.weapon == WID_SUPERAXE))
		t1 = E (xThing)->weapon == 13.0f;
		if (!QI (t1))
		{
			t2 = E (xThing)->weapon == 2.0f;
		}
		t1 = t1 || t2;
		if (!QI (t1))
		{
			t2 = E (xThing)->weapon == 14.0f;
		}
		t1 = (t1 || t2) || E (xThing)->weapon == 18.0f;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector vel = xThing.velocity;
	vel = E (xThing)->velocity;
	// if(!VR_Decap_OnHead(targ, xThing.origin, vel) || (VR_Decap_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN))
	t0 = !qc::VR_Decap_OnHead (targ, E (xThing)->origin, vel);
	if (!QI (t0))
	{
		t1 = qc::VR_Decap_IsZombie (targ);
		t1 = t1 && (xDamage < G->IID_ROCKETS_);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float mass = VR_Thrown_Mass(xThing);
	mass = qc::VR_Thrown_Mass (xThing);
	// float least = cvar_hget(cvarh_vr_decap_pop_thrown_mass);
	least = qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown_mass);
	// float chance = (mass >= least || quad) ? 1 : min(1, max(0, cvar_hget(cvarh_vr_decap_pop_thrown_light_chance)));
	if ((mass >= least) || quad)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown_light_chance)));
	}
	chance = ternary;
	// if(chance <= 0)
	if (chance <= 0.0f)
	{
		// targ.classname));
		bi::dprint (
		    bi::sprintf (qstr::decap_no_pop_s_1f_kg, E (xThing)->classname.bits (), mass, least, E (targ)->classname.bits ()));
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Decap_Arm(targ, by, xThing.origin, vel, QVR_DECAP_THROWN_BLUNT))
	t0 = qc::VR_Decap_Arm (targ, by, E (xThing)->origin, vel, G->FL_CLIENT_);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = chance;
	G->vr_decap_chance = chance;
	// vr_decap_why = sprintf("%.1f kg", mass);
	G->vr_decap_why = game::Str (bi::sprintf (qstr::n1f_kg, mass).id ());
	// targ.classname, chance));
	bi::dprint (bi::sprintf (qstr::decap_armed_s_s_1f_kg,
	                         E (xThing)->classname.bits (),
	                         E (xThing)->netname.bits (),
	                         mass,
	                         E (targ)->classname.bits (),
	                         chance));
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:1268
float VR_Decap_HeadQuadArm (Ent targ, Ent inflictor, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadQuadArm);
	float t4 = F (82770); // (read before written on a path: the VM's slot)
	float m, t0, t5;
	glm::vec3 at, dir;
	// if(!VR_Decap_QuadPops(attacker) || vr_decap_weapon || targ.health <= 0 || !targ.takedamage ||
	t0 = !qc::VR_Decap_QuadPops (attacker);
	t0 = t0 || G->vr_decap_weapon;
	if (!QI (t0))
	{
		t4 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		t4 = !E (targ)->takedamage;
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		// !VR_Decap_Allowed(targ) || (vr_decap_ent == targ && vr_decap_time == time))
		t4 = !qc::VR_Decap_Allowed (targ);
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		t4 = (G->vr_decap_ent == targ) && (G->vr_decap_time == G->time);
	}
	if (t0 || t4)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector dir = inflictor.velocity;
	dir = E (inflictor)->velocity;
	// if(VR_Hit_On(targ))
	t0 = qc::VR_Hit_On (targ) != 0.0f;
	if (QI (t0))
	{
		// at = hit_at;
		at = G->hit_at;
		// if(inflictor == attacker || vlen(dir) < 1)
		t0 = inflictor == attacker;
		if (!QI (t0))
		{
			t4 = qbi::vlen (dir) < 1.0f;
		}
		if (t0 || t4)
		{
			// dir = at - (attacker.origin + attacker.view_ofs);
			dir = at - (E (attacker)->origin + E (attacker)->view_ofs);
		}
		// else if(inflictor != attacker && inflictor != world)
	}
	else
	{
		t4 = inflictor != G->world;
		if ((inflictor != attacker) && t4)
		{
			// at = inflictor.origin;
			at = E (inflictor)->origin;
			// float m = 16;
			m = 16.0f;
			// if(at_x < targ.absmin_x - m || at_y < targ.absmin_y - m || at_z < targ.absmin_z - m ||
			t0 = at.x < (E (targ)->absmin.x - m);
			if (!QI (t0))
			{
				t4 = at.y < (E (targ)->absmin.y - m);
			}
			t0 = t0 || t4;
			if (!QI (t0))
			{
				t4 = at.z < (E (targ)->absmin.z - m);
			}
			t0 = t0 || t4;
			if (!QI (t0))
			{
				// at_x > targ.absmax_x + m || at_y > targ.absmax_y + m || at_z > targ.absmax_z + m)
				t4 = at.x > (E (targ)->absmax.x + m);
			}
			t0 = t0 || t4;
			if (!QI (t0))
			{
				t4 = at.y > (E (targ)->absmax.y + m);
			}
			t0 = t0 || t4;
			if (!QI (t0))
			{
				t4 = at.z > (E (targ)->absmax.z + m);
			}
			if (!(t0 || t4))
				goto s230213;
			// return FALSE;
			return 0.0f;
		}
		// return FALSE;
		return 0.0f;
		// if(!VR_Decap_OnHead(targ, at, dir) || (VR_Decap_IsZombie(targ) && xDamage * 4 < VR_DECAP_ZOMBIE_DOWN))
	}
s230213:
	t0 = !qc::VR_Decap_OnHead (targ, at, dir);
	if (!QI (t0))
	{
		t4 = qc::VR_Decap_IsZombie (targ);
		t5 = t4 != 0.0f;
		if (QI (t5))
		{
			t5 = (xDamage * 4.0f) < G->IID_ROCKETS_;
		}
		t4 = t4 && t5;
	}
	if (t0 || t4)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Decap_Arm(targ, attacker, at, normalize(dir) * VR_DECAP_SHOT_SPEED, QVR_DECAP_QUAD))
	t0 = qc::VR_Decap_Arm (targ, attacker, at, qbi::normalize (dir) * G->VR_GRENSHOT_KNOCK_MIN_, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_why = sprintf("%s at the head", inflictor.classname);
	G->vr_decap_why = game::Str (bi::sprintf (qstr::s_at_the_head, E (inflictor)->classname.bits ()).id ());
	// dprint(sprintf("decap: armed: Quad Damage, %s at %s's head\n", inflictor.classname, targ.classname));
	bi::dprint (
	    bi::sprintf (qstr::decap_armed_quad_damage_s_at, E (inflictor)->classname.bits (), E (targ)->classname.bits ()));
	// return TRUE;
	return G->TRUE_;
}

// vr_decap.qc:1334
void VR_Gore_Print (Str xText)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Print);
	// if(!vr_gore_test_quiet)
	if (!QI (G->vr_gore_test_quiet))
	{
		// bprint(xText);
		bi::bprint (xText);
	}
	// };
}

// vr_decap.qc:1353
void VR_Decap_Sweep (Ent m, float xTilt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Sweep);
	float up, yaw, contacts, on, z, n, k, a, t, t0;
	int row;
	glm::vec3 axis, dir, end, start, v0, v1;
	// VR_Decap_HeadZone(m);
	qc::VR_Decap_HeadZone (m);
	// float up = xHeadUp;
	up = G->xHeadUp;
	// float yaw = m.angles_y * (3.14159265 / 180);
	yaw = E (m)->angles.y * 0.0174532924f;
	// vector axis = m.origin;
	axis = E (m)->origin;
	// axis_x = axis_x + cos(yaw) * xHeadForward;
	axis.x = axis.x + (qbi::cos (yaw) * G->xHeadForward);
	// axis_y = axis_y + sin(yaw) * xHeadForward;
	axis.y = axis.y + (qbi::sin (yaw) * G->xHeadForward);
	// axis = axis + VR_HeadSide('1 0 0' * cos(yaw) + '0 1 0' * sin(yaw));
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (yaw);
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (yaw);
	axis = axis + qc::VR_HeadSide (v0 + v1);
	// float contacts = 0;
	contacts = 0.0f;
	// float on = 0;
	on = 0.0f;
	// string row = "";
	row = qstr::empty.id ();
	// for(float z = up - 24; z <= up + 16; z = z + 2)
	z = up - 24.0f;
	for (;;)
	{
		frame.loop ();
		if (!(z <= (up + 16.0f)))
			break;
		// float n = 0;
		n = 0.0f;
		// float k = 0;
		k = 0.0f;
		// for(float a = 0; a < 16; a++)
		a = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(a < 16.0f))
				break;
			// vector dir = '0 0 0';
			dir = glm::vec3 (0.0f, 0.0f, 0.0f);
			// dir_x = cos(a * (3.14159265 / 8));
			dir.x = qbi::cos (a * 0.392699093f);
			// dir_y = sin(a * (3.14159265 / 8));
			dir.y = qbi::sin (a * 0.392699093f);
			// vector end = axis + '0 0 1' * z;
			end = axis + (glm::vec3 (0.0f, 0.0f, 1.0f) * z);
			// vector start = end + dir * (96 * cos(xTilt * (3.14159265 / 180))) + '0 0 96' * sin(xTilt * (3.14159265 / 180));
			t0 = 96.0f * qbi::cos (xTilt * 0.0174532924f);
			v0 = end + (dir * t0);
			v1 = glm::vec3 (0.0f, 0.0f, 96.0f) * qbi::sin (xTilt * 0.0174532924f);
			start = v0 + v1;
			// float t = hitmodel_segment(m, start, end, 3, HITCLASS_MELEE);
			t = bi::hitmodel_segment (m, start, end, 3.0f, G->VR_ATT_DAGGER_);
			// if(t <= 0)
			if (t <= 0.0f)
			{
				// continue;
				// n++;
			}
			else
			{
				n = n + 1.0f;
				// if(VR_Decap_OnMeleeHead(m, start + (end - start) * t, end - start))
				t0 = qc::VR_Decap_OnMeleeHead (m, start + ((end - start) * t), end - start) != 0.0f;
				if (QI (t0))
				{
					// k++;
					k = k + 1.0f;
				}
				// }
			}
			a = a + 1.0f;
		}
		// contacts = contacts + n;
		contacts = contacts + n;
		// on = on + k;
		on = on + k;
		// row = strcat(row, sprintf(" %g:%g/%g", z - up, k, n));
		bi::sprintf (qstr::g_g_g, z - up, k, n);
		row = bi::strcat (Str (row), Str (QI (F (OFS_RETURN)))).id ();
		// }
		z = z + 2.0f;
	}
	// m.classname, up, cvar_hget(cvarh_vr_decap_head_size), cvar_hget(cvarh_vr_decap_neck), xTilt, row));
	t0 = qbi::cvar_hget (G->cvarh_vr_decap_head_size);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_decap_neck);
	bi::bprint (
	    bi::sprintf (qstr::decapsweep_s_head_g_up_size, E (m)->classname.bits (), up, t0, F (OFS_RETURN), xTilt, row));
	// bprint(sprintf("decapsweep: %s: %g of %g contacts on the zone\n", m.classname, on, contacts));
	bi::bprint (bi::sprintf (qstr::decapsweep_s_g_of_g_contacts, E (m)->classname.bits (), on, contacts));
	// };
}

// vr_decap.qc:1427
void VR_Decap_DebugFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_DebugFrame);
	float mode, client, precise, w, side, out, ternary, ternary_77519, t0, t7;
	int e;
	glm::vec3 lo, hi, c, top, v0;
	// float mode = cvar_hget(cvarh_vr_debug_hitzones);
	mode = qbi::cvar_hget (G->cvarh_vr_debug_hitzones);
	// if(!mode)
	if (!QI (mode))
	{
		// return;
		return;
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float client = (e.flags & FL_CLIENT) && e.health > 0 && e.deadflag == DEAD_NO;
		t0 = (float)((int)E (e)->flags & (int)G->FL_CLIENT_);
		t7 = t0 != 0.0f;
		if (QI (t7))
		{
			t7 = E (e)->health > 0.0f;
		}
		t0 = t0 && t7;
		if (QI (t0))
		{
			t7 = E (e)->deadflag == G->cVR_OffHand;
		}
		client = t0 && t7;
		// if(!((e.flags & FL_MONSTER) || client) || e.vr_gib)
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		if ((!(t0 || client)) || E (e)->vr_gib)
		{
			// continue;
			// float precise = hitmodel_target(e);
		}
		else
		{
			precise = bi::hitmodel_target (Ent (e));
			// if(mode != 2 && PositionalHead(e))
			if (mode != 2.0f && qc::PositionalHead (Ent (e)))
			{
				// float w = e.maxs_x - e.mins_x;
				w = E (e)->maxs.x - E (e)->mins.x;
				// float side = w * 0.35;
				side = w * 0.349999994f;
				// float out = w * 0.75;
				out = w * 0.75f;
				// vector lo = '0 0 0';
				lo = glm::vec3 (0.0f, 0.0f, 0.0f);
				// vector hi = '0 0 0';
				hi = glm::vec3 (0.0f, 0.0f, 0.0f);
				// lo_x = e.mins_x; hi_x = e.maxs_x;
				lo.x = E (e)->mins.x;
				hi.x = E (e)->maxs.x;
				// lo_y = -side; hi_y = side;
				lo.y = 0.0f - side;
				hi.y = side;
				// lo_z = 0; hi_z = e.maxs_z;
				lo.z = 0.0f;
				hi.z = E (e)->maxs.z;
				// debughitzone(e, 0, lo, hi, 0);
				bi::debughitzone (Ent (e), 0.0f, lo, hi, 0.0f);
				// lo_z = e.mins_z; hi_z = 0;
				lo.z = E (e)->mins.z;
				hi.z = 0.0f;
				// debughitzone(e, 3, lo, hi, 0);
				bi::debughitzone (Ent (e), 3.0f, lo, hi, 0.0f);
				// lo_y = side; hi_y = out; hi_z = e.maxs_z;
				lo.y = side;
				hi.y = out;
				hi.z = E (e)->maxs.z;
				// debughitzone(e, 2, lo, hi, 0);
				bi::debughitzone (Ent (e), 2.0f, lo, hi, 0.0f);
				// lo_y = -out; hi_y = -side;
				lo.y = 0.0f - out;
				hi.y = 0.0f - side;
				// debughitzone(e, 2, lo, hi, 0);
				bi::debughitzone (Ent (e), 2.0f, lo, hi, 0.0f);
				// vector c = '1 0 0' * xHeadForward + '0 1 0' * xHeadLeft + '0 0 1' * xHeadUp;
				v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * G->xHeadForward) + (glm::vec3 (0.0f, 1.0f, 0.0f) * G->xHeadLeft);
				c = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
				// debughitzone(e, 1, c, c, xHeadRadius + (precise ? VR_HEAD_MARGIN : 0));
				if (precise != 0.0f)
				{
					ternary = G->VR_HEAD_MARGIN_;
				}
				else
				{
					ternary = 0.0f;
				}
				bi::debughitzone (Ent (e), 1.0f, c, c, G->xHeadRadius + ternary);
			}
			// if(mode >= 2 && !client && e.health > 0 && VR_Decap_Judged(e) && VR_Decap_HeadZone(e))
			t7 = !client;
			t0 = (mode >= 2.0f) && t7;
			if (QI (t0))
			{
				t7 = E (e)->health > 0.0f;
			}
			t0 = (t0 && t7) && qc::VR_Decap_Judged (Ent (e));
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_Decap_HeadZone (Ent (e));
			}
			if (t0 && F (OFS_RETURN))
			{
				// vector top = '1 0 0' * xHeadForward + '0 1 0' * xHeadLeft + '0 0 1' * xHeadUp;
				v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * G->xHeadForward) + (glm::vec3 (0.0f, 1.0f, 0.0f) * G->xHeadLeft);
				top = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
				// if(mode == 2)
				if (mode == 2.0f)
				{
					// debughitzone(e, 1, top, top, xHeadRadius + (precise ? VR_HEAD_MARGIN : 0));
					if (precise != 0.0f)
					{
						ternary_77519 = G->VR_HEAD_MARGIN_;
					}
					else
					{
						ternary_77519 = 0.0f;
					}
					bi::debughitzone (Ent (e), 1.0f, top, top, G->xHeadRadius + ternary_77519);
				}
				// VR_Decap_MeleeZone(e);
				qc::VR_Decap_MeleeZone (Ent (e));
				// debughitzone(e, 4, top - '0 0 1' * (vr_decap_zone_top_z - vr_decap_zone_bottom_z), top, xHeadRadius);
				bi::debughitzone (Ent (e),
				                  4.0f,
				                  top - (glm::vec3 (0.0f, 0.0f, 1.0f) *
				                         (G->vr_decap_zone_top.z - G->vr_decap_zone_bottom.z)),
				                  top,
				                  G->xHeadRadius);
			}
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
#ifdef QVR_TESTS
void ArraySet_vr_poptest_bn ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_poptest_bn (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_poptest_bpop ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_poptest_bpop (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_poptest_bsum ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_poptest_bsum (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_poptest_bn ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_poptest_bn (F (OFS_PARM0));
}
void ArrayGet_vr_poptest_bpop ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_poptest_bpop (F (OFS_PARM0));
}
void ArrayGet_vr_poptest_bsum ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_poptest_bsum (F (OFS_PARM0));
}
void ArrayGet_VR_DECAP_TEST_SPEED ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_DECAP_TEST_SPEED (F (OFS_PARM0));
}
void ArrayGet_VR_DECAP_TEST_STRENGTH ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_DECAP_TEST_STRENGTH (F (OFS_PARM0));
}
#endif
void VR_Decap_HowName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Decap_HowName (F (OFS_PARM0)).id ();
}
void VR_Decap_IsZombie ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_IsZombie (Ent (I (OFS_PARM0)));
}
void VR_Decap_HeadModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Decap_HeadModel (Ent (I (OFS_PARM0))).id ();
}
void VR_Decap_Allowed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Allowed (Ent (I (OFS_PARM0)));
}
void VR_Decap_HowOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HowOn (F (OFS_PARM0));
}
void VR_Decap_IsPop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_IsPop (F (OFS_PARM0));
}
void VR_Decap_HeadZone ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadZone (Ent (I (OFS_PARM0)));
}
void VR_Decap_OnHead ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_OnHead (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Decap_MeleeZone ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_MeleeZone (Ent (I (OFS_PARM0)));
}
void VR_Decap_ZonePoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Decap_ZonePoint (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Decap_OnMeleeHead ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_OnMeleeHead (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Decap_Slash ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Slash (game::self (), F (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_Decap_BluntName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Decap_BluntName (F (OFS_PARM0)).id ();
}
void VR_Decap_BluntClass ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_BluntClass (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Decap_BluntHardness ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_BluntHardness (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Decap_BluntChance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_BluntChance (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Decap_QuadPops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_QuadPops (Ent (I (OFS_PARM0)));
}
void VR_Decap_Arm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Arm (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4));
}
void VR_Decap_HeadBlow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadBlow (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Decap_Judged ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Judged (Ent (I (OFS_PARM0)));
}
void VR_Decap_Judge ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Judge (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Decap_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Damage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_Decap_After ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_After (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Decap_ThrowHead ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Decap_ThrowHead (Ent (I (OFS_PARM0)),
	                                         Str (I (OFS_PARM1)),
	                                         QV (OFS_PARM2),
	                                         QV (OFS_PARM3),
	                                         QV (OFS_PARM4),
	                                         QV (OFS_PARM5))
	                     .ofs ();
}
void VR_GoreSnd_Mouthed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GoreSnd_Mouthed (Ent (I (OFS_PARM0)));
}
void VR_GoreSnd_Choke ()
{
	float* const qg = qcvm->globals;
	qc::VR_GoreSnd_Choke (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_GoreSnd_Tear ()
{
	float* const qg = qcvm->globals;
	qc::VR_GoreSnd_Tear (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Decap_FountainThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_FountainThink (game::self ());
	QCPP_DONEG ();
}
void VR_Decap_PopEffects ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_PopEffects (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Decap_Effects ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_Effects (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Decap_Cut ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Cut (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Decap_Killed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_Killed (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Decap_ZombieDie ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_ZombieDie (game::self ());
	QCPP_DONEG ();
}
void VR_Decap_HeadCorpseBlow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadCorpseBlow (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Decap_HeadSaw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadSaw (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Decap_HeadThrown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadThrown (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Decap_HeadPellet ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_HeadPellet (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Decap_HeadBlastArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadBlastArm (game::self (), Ent (I (OFS_PARM0)));
}
void VR_Decap_HeadBoltArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadBoltArm (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Decap_PopChance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_PopChance (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Decap_Roll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_Roll (Ent (I (OFS_PARM0)));
}
void VR_Decap_HeadThrownArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadThrownArm (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Decap_HeadQuadArm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Decap_HeadQuadArm (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Gore_Print ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gore_Print (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Decap_Sweep ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_Sweep (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Decap_DebugFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Decap_DebugFrame ();
	QCPP_DONEG ();
}
} // namespace qct
