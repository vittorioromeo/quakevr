// vr_decap.cpp -- the game code of QuakeC's vr_decap.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
#include "vr_stumppulse.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
#ifdef QVR_TESTS
#endif
} // namespace g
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
constexpr int SUB_Null = 879;
constexpr int HeadThink = 2570;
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
#endif

#ifdef QVR_TESTS
#endif

#ifdef QVR_TESTS
#endif

#ifdef QVR_TESTS
#endif

#ifdef QVR_TESTS
#endif

#ifdef QVR_TESTS
#endif

#ifdef QVR_TESTS
#endif

#ifdef QVR_TESTS
#endif


// vr_decap.qc:66
Str VR_Decap_HowName (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HowName);
	// if(xHow == QVR_DECAP_THROWN) { return "a thrown axe"; }
	if (xHow == qk::QVR_DECAP_THROWN)
	{
		return qstr::a_thrown_axe;
	}
	// if(xHow == QVR_DECAP_SAW) { return "the chainsaw"; }
	if (xHow == qk::QVR_DECAP_SAW)
	{
		return qstr::the_chainsaw;
	}
	// if(xHow == QVR_DECAP_SHOTGUN) { return "a shotgun blast"; }
	if (xHow == qk::QVR_DECAP_SHOTGUN)
	{
		return qstr::a_shotgun_blast;
	}
	// if(xHow == QVR_DECAP_SSG) { return "a super shotgun blast"; }
	if (xHow == qk::QVR_DECAP_SSG)
	{
		return qstr::a_super_shotgun_blast;
	}
	// if(xHow == QVR_DECAP_REVOLVER) { return "a revolver slug"; }
	if (xHow == qk::QVR_DECAP_REVOLVER)
	{
		return qstr::a_revolver_slug;
	}
	// if(xHow == QVR_DECAP_LIGHTNING) { return "a lightning bolt"; }
	if (xHow == qk::QVR_DECAP_LIGHTNING)
	{
		return qstr::a_lightning_bolt;
	}
	// if(xHow == QVR_DECAP_BLUNT) { return "a blunt head blow"; }
	if (xHow == qk::QVR_DECAP_BLUNT)
	{
		return qstr::a_blunt_head_blow;
	}
	// if(xHow == QVR_DECAP_THROWN_BLUNT) { return "a thrown blunt thing"; }
	if (xHow == qk::QVR_DECAP_THROWN_BLUNT)
	{
		return qstr::a_thrown_blunt_thing;
	}
	// if(xHow == QVR_DECAP_QUAD) { return "a Quad Damage headshot"; }
	if (xHow == qk::QVR_DECAP_QUAD)
	{
		return qstr::a_quad_damage_headshot;
	}
	// if(xHow == QVR_DECAP_BLAST) { return "an explosion"; }
	if (xHow == qk::QVR_DECAP_BLAST)
	{
		return qstr::an_explosion;
	}
	// if(xHow == QVR_DECAP_LASER) { return "a laser bolt"; }
	if (xHow == qk::QVR_DECAP_LASER)
	{
		return qstr::a_laser_bolt;
	}
	// if(xHow == QVR_DECAP_CRUSH) { return "a crushing door"; }
	if (xHow == qk::QVR_DECAP_CRUSH)
	{
		return qstr::a_crushing_door;
	}
	if (xHow == VR_DECAP_TORN)
	{
		return Str (PR_SetEngineString ("bare hands"));
	}
	// return "a slash";
	return qstr::a_slash;
}

// vr_decap.qc:85
float VR_Decap_IsZombie (Ent e)
{
	const FnFrame frame (fnum::VR_Decap_IsZombie);
	return qc::VR_Limb_IsZombie (e); // (one rule for heads and limbs: Rogue's mummies too)
}

// vr_decap.qc:91
Str VR_Decap_HeadModel (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadModel);
	// string c = e.classname;
	int c = E (e)->classname.id ();
	// if(e.vr_ad_mon)
	if (E (e)->vr_ad_mon != 0.0f)
	{
		// return VR_AD_HeadModel(e); // AD support: AD's monsters' own heads (vr_ad_monsters.qc)
		return qc::VR_AD_HeadModel (e);
	}
	// if((c == "monster_knight" || c == "monster_hell_knight") && (e.spawnflags & 2))
	if ((QCPP_SEQ (c, qstr::monster_knight) || QCPP_SEQ (c, qstr::monster_hell_knight)) &&
	    (float)((int)E (e)->spawnflags & (int)2.0f))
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
	// if(!cvar_hget(cvarh_vr_decap) || e.vr_headless || e.vr_gib || !(e.flags & FL_MONSTER) || VR_Decap_HeadModel(e) == "")
	float t0 = !qbi::cvar_hget (G->cvarh_vr_decap) || E (e)->vr_headless;
	float t1 = E (e)->vr_gib;
	if ((t0 || t1 || !(float)((int)E (e)->flags & (int)qk::FL_MONSTER)) ||
	    QCPP_SEQ (qc::VR_Decap_HeadModel (e), qstr::empty))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Decap_IsZombie(e) && !cvar_hget(cvarh_vr_decap_zombies))
	if (qc::VR_Decap_IsZombie (e) && !qbi::cvar_hget (G->cvarh_vr_decap_zombies))
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return 1.0f;
}

// vr_decap.qc:137
float VR_Decap_HowOn (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HowOn);
	// if(xHow == QVR_DECAP_THROWN) { return cvar_hget(cvarh_vr_decap_thrown); }
	if (xHow == qk::QVR_DECAP_THROWN)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_thrown);
	}
	// if(xHow == QVR_DECAP_SAW) { return cvar_hget(cvarh_vr_decap_chainsaw); }
	if (xHow == qk::QVR_DECAP_SAW)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_chainsaw);
	}
	// if(xHow == QVR_DECAP_SHOTGUN) { return cvar_hget(cvarh_vr_decap_shotgun); }
	if (xHow == qk::QVR_DECAP_SHOTGUN)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_shotgun);
	}
	// if(xHow == QVR_DECAP_SSG) { return cvar_hget(cvarh_vr_decap_super_shotgun); }
	if (xHow == qk::QVR_DECAP_SSG)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_super_shotgun);
	}
	// if(xHow == QVR_DECAP_REVOLVER) { return cvar_hget(cvarh_vr_decap_revolver); }
	if (xHow == qk::QVR_DECAP_REVOLVER)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_revolver);
	}
	// if(xHow == QVR_DECAP_LIGHTNING) { return cvar_hget(cvarh_vr_decap_lightning); }
	if (xHow == qk::QVR_DECAP_LIGHTNING)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_lightning);
	}
	// if(xHow == QVR_DECAP_THROWN_BLUNT) { return cvar_hget(cvarh_vr_decap_pop_thrown); }
	if (xHow == qk::QVR_DECAP_THROWN_BLUNT)
	{
		return qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown);
	}
	// if(xHow == QVR_DECAP_LASER) { return cvar_hget(cvarh_vr_decap_pop_laser) > 0; }
	if (xHow == qk::QVR_DECAP_LASER)
	{
		return float (qbi::cvar_hget (G->cvarh_vr_decap_pop_laser) > 0.0f);
	}
	// return TRUE;
	return 1.0f;
}

// vr_decap.qc:151
float VR_Decap_IsPop (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_IsPop);
	// return xHow == QVR_DECAP_SHOTGUN || xHow == QVR_DECAP_SSG || xHow == QVR_DECAP_LIGHTNING || xHow == QVR_DECAP_BLUNT ||
	// xHow == QVR_DECAP_REVOLVER ||
	// xHow == QVR_DECAP_THROWN_BLUNT || xHow == QVR_DECAP_QUAD || xHow == QVR_DECAP_BLAST || xHow == QVR_DECAP_LASER;
	return (xHow == qk::QVR_DECAP_SHOTGUN) || (xHow == qk::QVR_DECAP_SSG) || (xHow == qk::QVR_DECAP_LIGHTNING) ||
	       (xHow == qk::QVR_DECAP_BLUNT) || (xHow == qk::QVR_DECAP_REVOLVER) || (xHow == qk::QVR_DECAP_THROWN_BLUNT) ||
	       (xHow == qk::QVR_DECAP_QUAD) || (xHow == qk::QVR_DECAP_BLAST) || (xHow == qk::QVR_DECAP_LASER);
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
	// if(!VR_Decap_HeadZone(e))
	if (!QI (qc::VR_Decap_HeadZone (e)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(hitmodel_target(e))
	if (bi::hitmodel_target (e) != 0.0f)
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
	// if(!VR_Decap_HeadZone(e))
	if (!QI (qc::VR_Decap_HeadZone (e)))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_zone_top = VR_HeadCentre(e);
	G->vr_decap_zone_top = qc::VR_HeadCentre (e);
	// vr_decap_zone_bottom = vr_decap_zone_top - '0 0 1' * max(0, cvar_hget(cvarh_vr_decap_neck));
	G->vr_decap_zone_bottom = G->vr_decap_zone_top -
	                          (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_neck)));
	// xHeadRadius = (xHeadRadius + (hitmodel_target(e) ? VR_HEAD_MARGIN : 0)) * max(0.1, cvar_hget(cvarh_vr_decap_head_size));
	float ternary = bi::hitmodel_target (e) != 0.0f ? qk::VR_HEAD_MARGIN : 0.0f;
	G->xHeadRadius = (G->xHeadRadius + ternary) * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_decap_head_size));
	// return TRUE;
	return 1.0f;
}

// vr_decap.qc:209
glm::vec3 VR_Decap_ZonePoint (Ent e, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_ZonePoint);
	// vector d = normalize(xDir);
	glm::vec3 d = qbi::normalize (xDir);
	// if(d != '0 0 0')
	if (qvne (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vector a = xAt - d * VR_DECAP_PATH_BACK;
		glm::vec3 a = xAt - (d * qk::VR_DECAP_PATH_BACK);
		// vector b = xAt + d * VR_DECAP_PATH_ON;
		glm::vec3 b = xAt + (d * qk::VR_DECAP_PATH_ON);
		// float t = hitmodel_skin(e, a, b);
		float t = bi::hitmodel_skin (e, a, b);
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
	// if(!VR_Decap_MeleeZone(e))
	if (!QI (qc::VR_Decap_MeleeZone (e)))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector top = vr_decap_zone_top;
	glm::vec3 top = G->vr_decap_zone_top;
	// vector bottom = vr_decap_zone_bottom;
	glm::vec3 bottom = G->vr_decap_zone_bottom;
	// if(hitmodel_target(e))
	if (bi::hitmodel_target (e) != 0.0f)
	{
		// p = VR_Decap_ZonePoint(e, xAt, xDir);
		glm::vec3 p = qc::VR_Decap_ZonePoint (e, xAt, xDir);
		// vector q = top;
		glm::vec3 q = top;
		// q_z = min(top_z, max(bottom_z, p_z));
		q.z = qbi::min_ (top.z, qbi::max_ (bottom.z, p.z));
		// return vlen(p - q) < xHeadRadius;
		return qbi::vlen (p - q) < G->xHeadRadius;
	}
	// vector d = normalize(xDir);
	glm::vec3 d = qbi::normalize (xDir);
	// float n = max(1, ceil((top_z - bottom_z) / max(0.5, xHeadRadius * 0.5)));
	float n = qbi::max_ (1.0f, qbi::ceil ((top.z - bottom.z) / qbi::max_ (0.5f, G->xHeadRadius * 0.5f)));
	// for(float i = 0; i <= n; i++)
	float i = 0.0f;
	while (frame.turn () && (i <= n))
	{
		// vector c = top + (bottom - top) * (i / n);
		glm::vec3 c = top + ((bottom - top) * (i / n));
		// float t = 0;
		float t = 0.0f;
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
			return 1.0f;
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
	// entity b = VR_Blow(xHand);
	int b = qc::VR_Blow (self, xHand).ofs ();
	// float thing = b.mh_thing;
	float thing = E (b)->mh_thing;
	// vr_decap_no = "not a blade held by its handle";
	G->vr_decap_no = qstr::not_a_blade_held_by_its;
	// if(b.mh_free || (thing != VR_MTHING_SWORD && thing != VR_MTHING_AXE && thing != VR_MTHING_SAW) ||
	// (thing == VR_MTHING_AXE && b.mh_wid != WID_AXE && b.mh_wid != WID_SUPERAXE))
	if (E (b)->mh_free || ((thing != qk::VR_MTHING_SWORD) && (thing != qk::VR_MTHING_AXE) && (thing != qk::VR_MTHING_SAW)) ||
	    (((thing == qk::VR_MTHING_AXE) && (E (b)->mh_wid != WID_AXE)) && E (b)->mh_wid != 18.0f))
	{
		// return 0; // (held off its handle: its pommel, hilt or handle struck with; Mjolnir: a hammer, not a blade)
		return 0.0f;
	}
	// vector line = b.mh_far - b.mh_grip;
	glm::vec3 line = E (b)->mh_far - E (b)->mh_grip;
	// float len = vlen(line);
	float len = qbi::vlen (line);
	// if(len < 1)
	if (len < 1.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float f = xLive ? b.mh_c_f : VR_Blade_Along(b.mh_grip, b.mh_far, xAt);
	float f = xLive != 0.0f ? E (b)->mh_c_f : qc::VR_Blade_Along (E (b)->mh_grip, E (b)->mh_far, xAt);
	// float from = VR_Blade_From(thing, b.mh_bfrom);  // (the drawn Blade Start: the only shape rule here)
	float from = qc::VR_Blade_From (thing, E (b)->mh_bfrom);
	// float how = QVR_DECAP_SWING;
	float how = qk::QVR_DECAP_SWING;
	// string no = "";
	int no = qstr::empty.id ();
	// if(thing == VR_MTHING_SAW)
	if (thing == qk::VR_MTHING_SAW)
	{
		// how = QVR_DECAP_SAW;
		how = qk::QVR_DECAP_SAW;
		// if(f < from || (xLive && b.mh_kind == VR_MKIND_POMMEL))
		if ((f < from) || (xLive && (E (b)->mh_kind == qk::VR_MKIND_POMMEL)))
		{
			// no = "the chainsaw's body or handle";
			no = qstr::the_chainsaw_s_body_or_handle.id ();
		}
		// else if(xLive && b.mh_kind != VR_MKIND_SLASH)
	}
	else
	{
		if (xLive && (E (b)->mh_kind != qk::VR_MKIND_SLASH))
		{
			// no = (b.mh_kind == VR_MKIND_STAB) ? "a stab" : "a pommel or hilt";
			no = E (b)->mh_kind == qk::VR_MKIND_STAB ? qstr::a_stab.id () : qstr::a_pommel_or_hilt.id ();
			// else if(f < from)
		}
		else if (f < from)
		{
			// no = (f < 0) ? "the pommel" : "the hilt or handle";
			no = f < 0.0f ? qstr::the_pommel.id () : qstr::the_hilt_or_handle.id ();
		}
		// vector vp = VR_Melee_PointVel(b, min(1, f));
	}
	glm::vec3 vp = qc::VR_Melee_PointVel (Ent (b), qbi::min_ (1.0f, f));
	// momentummelee: a blow landed this frame by momentum (a rocket jump, a rope's swing, a fall, a leaping monster
	// met: VR_Melee_DecideOn) cuts at the blade's speed relative to the target, the hand's own and that together
	vp = vp + qc::VR_Melee_MomentumOf (Ent (b));
	// float speed = vlen(vp);
	float speed = qbi::vlen (vp);
	// if(no == "" && how != QVR_DECAP_SAW)
	if (QCPP_SEQ (no, qstr::empty) && (how != qk::QVR_DECAP_SAW))
	{
		// vector axis = normalize(b.mh_rfar - b.mh_rgrip);
		glm::vec3 axis = qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip);
		// if(speed < cvar_hget(cvarh_vr_decap_speed))
		if (speed < qbi::cvar_hget (G->cvarh_vr_decap_speed))
		{
			// no = sprintf("too slow (%.1f m/s)", speed);
			no = bi::sprintf (qstr::too_slow_1f_m_s, speed).id ();
			// else if(fabs(vp * axis) > speed * cos(min(90, max(0, cvar_hget(cvarh_vr_decap_slash_angle))) * (3.14159265 / 180)))
		}
		else
		{
			if (qbi::fabs (qdot (vp, axis)) >
			    (speed * qbi::cos (qbi::min_ (90.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_slash_angle))) *
			                       0.0174532924f)))
			{
				// no = sprintf("along the blade, a stab (%.2f)", fabs(vp * axis) / speed);
				no = bi::sprintf (qstr::along_the_blade_a_stab_2f, qbi::fabs (qdot (vp, axis)) / speed).id ();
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
	glm::vec3 v0 = qc::VR_Blow_ToWorld (self, vp);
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
	if (xClass == qk::VR_DECAP_BCLASS_FIST)
	{
		return qstr::fist;
	}
	// if(xClass == VR_DECAP_BCLASS_GUN) { return "gun"; }
	if (xClass == qk::VR_DECAP_BCLASS_GUN)
	{
		return qstr::gun;
	}
	// if(xClass == VR_DECAP_BCLASS_CROWBAR) { return "crowbar"; }
	if (xClass == qk::VR_DECAP_BCLASS_CROWBAR)
	{
		return qstr::crowbar;
	}
	// if(xClass == VR_DECAP_BCLASS_CLUB) { return "club"; }
	if (xClass == qk::VR_DECAP_BCLASS_CLUB)
	{
		return qstr::club;
	}
	// if(xClass == VR_DECAP_BCLASS_MJOLNIR) { return "mjolnir"; }
	if (xClass == qk::VR_DECAP_BCLASS_MJOLNIR)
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
	if (xThing == qk::VR_MTHING_FIST)
	{
		return qk::VR_DECAP_BCLASS_FIST;
	}
	// if(xThing == VR_MTHING_GUN) { return VR_DECAP_BCLASS_GUN; }
	if (xThing == qk::VR_MTHING_GUN)
	{
		return qk::VR_DECAP_BCLASS_GUN;
	}
	// if(xThing == VR_MTHING_CROWBAR) { return VR_DECAP_BCLASS_CROWBAR; }
	if (xThing == qk::VR_MTHING_CROWBAR)
	{
		return qk::VR_DECAP_BCLASS_CROWBAR;
	}
	// if(xThing == VR_MTHING_CLUB) { return VR_DECAP_BCLASS_CLUB; }
	if (xThing == qk::VR_MTHING_CLUB)
	{
		return qk::VR_DECAP_BCLASS_CLUB;
	}
	// if(b.mh_wid == WID_MJOLNIR && b.mh_kind != VR_MKIND_POMMEL) { return VR_DECAP_BCLASS_MJOLNIR; }
	if (E (b)->mh_wid == WID_MJOLNIR && E (b)->mh_kind != qk::VR_MKIND_POMMEL)
	{
		return qk::VR_DECAP_BCLASS_MJOLNIR;
	}
	// return VR_DECAP_BCLASS_POMMEL;
	return qk::VR_DECAP_BCLASS_POMMEL;
}

// vr_decap.qc:379
float VR_Decap_BluntHardness (float xSpeed, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BluntHardness);
	// float s0 = cvar_hget(cvarh_vr_decap_pop_melee_soft_speed);
	float s0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_soft_speed);
	// float s1 = max(s0 + 0.01, cvar_hget(cvarh_vr_decap_pop_melee_hard_speed));
	float s1 = qbi::max_ (s0 + 0.00999999978f, qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_hard_speed));
	// float d0 = cvar_hget(cvarh_vr_decap_pop_melee_soft_damage);
	float d0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_soft_damage);
	// float d1 = max(d0 + 0.01, cvar_hget(cvarh_vr_decap_pop_melee_hard_damage));
	float d1 = qbi::max_ (d0 + 0.00999999978f, qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_hard_damage));
	// float w = min(1, max(0, cvar_hget(cvarh_vr_decap_pop_melee_damage_weight)));
	float w = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_damage_weight)));
	// float ts = min(1, max(0, (xSpeed - s0) / (s1 - s0)));
	float ts = qbi::min_ (1.0f, qbi::max_ (0.0f, (xSpeed - s0) / (s1 - s0)));
	// float td = min(1, max(0, (xDamage - d0) / (d1 - d0)));
	float td = qbi::min_ (1.0f, qbi::max_ (0.0f, (xDamage - d0) / (d1 - d0)));
	// return (1 - w) * ts + w * td;
	return ((1.0f - w) * ts) + (w * td);
}

// vr_decap.qc:392
float VR_Decap_BluntChance (float xClass, float xSpeed, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_BluntChance);
	// float h = VR_Decap_BluntHardness(xSpeed, xDamage);
	float h = qc::VR_Decap_BluntHardness (xSpeed, xDamage);
	// float scale = cvar_hget(cvarh_vr_decap_pop_pommel_scale);
	float scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_pommel_scale);
	// if(xClass == VR_DECAP_BCLASS_FIST) { scale = cvar_hget(cvarh_vr_decap_pop_fist_scale); }
	if (xClass == qk::VR_DECAP_BCLASS_FIST)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_fist_scale);
		// else if(xClass == VR_DECAP_BCLASS_GUN) { scale = cvar_hget(cvarh_vr_decap_pop_gun_scale); }
	}
	else if (xClass == qk::VR_DECAP_BCLASS_GUN)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_gun_scale);
		// else if(xClass == VR_DECAP_BCLASS_CROWBAR) { scale = cvar_hget(cvarh_vr_decap_pop_crowbar_scale); }
	}
	else if (xClass == qk::VR_DECAP_BCLASS_CROWBAR)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_crowbar_scale);
		// else if(xClass == VR_DECAP_BCLASS_CLUB) { scale = cvar_hget(cvarh_vr_decap_pop_club_scale); }
	}
	else if (xClass == qk::VR_DECAP_BCLASS_CLUB)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_club_scale);
		// else if(xClass == VR_DECAP_BCLASS_MJOLNIR) { scale = cvar_hget(cvarh_vr_decap_pop_mjolnir_scale); }
	}
	else if (xClass == qk::VR_DECAP_BCLASS_MJOLNIR)
	{
		scale = qbi::cvar_hget (G->cvarh_vr_decap_pop_mjolnir_scale);
	}
	// return min(1, max(0, scale) * pow(h, max(0, cvar_hget(cvarh_vr_decap_pop_melee_curve))));
	float t0 = qbi::max_ (0.0f, scale);
	return qbi::min_ (1.0f, t0 * bi::pow (h, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_melee_curve))));
}

// vr_decap.qc:406
float VR_Decap_QuadPops (Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_QuadPops);
	// return cvar_hget(cvarh_vr_decap_pop_quad) && (by.flags & FL_CLIENT) && by.super_damage_finished > time;
	float t0 = qbi::cvar_hget (G->cvarh_vr_decap_pop_quad);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (by)->flags & (int)qk::FL_CLIENT);
	}
	return t0 && t1 && (E (by)->super_damage_finished > G->time);
}

// vr_decap.qc:412
float VR_Decap_Arm (Ent targ, Ent attacker, glm::vec3 xAt, glm::vec3 xVel, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Arm);
	// if(!VR_Decap_Allowed(targ) || !VR_Decap_HowOn(xHow) ||
	// (targ.health <= 0 && (!VR_Decap_IsPop(xHow) || !cvar_hget(cvarh_vr_decap_corpses))))
	if (!qc::VR_Decap_Allowed (targ) || !qc::VR_Decap_HowOn (xHow) ||
	    (E (targ)->health <= 0.0f && (!qc::VR_Decap_IsPop (xHow) || !qbi::cvar_hget (G->cvarh_vr_decap_corpses))))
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
	return 1.0f;
}

// vr_decap.qc:432
float VR_Decap_HeadBlow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadBlow);
	// if(hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || attacker != self || !(self.flags & FL_CLIENT) ||
	float t0 = (G->hit_kind != qk::QVR_HITKIND_MELEE) ||
	           (G->hit_hand < 0.0f && G->hit_hand != qc::VR_HAND_FOOT); // (kickmelee2: the foot too)
	float t1 = attacker != self;
	// targ.health <= 0 || !VR_Decap_Allowed(targ))
	if (t0 || t1 || !(float)((int)self->flags & (int)qk::FL_CLIENT) || (E (targ)->health <= 0.0f) ||
	    !qc::VR_Decap_Allowed (targ))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity b = VR_Blow(hit_hand);
	int b = qc::VR_Blow (self, G->hit_hand).ofs ();
	// if(b.mh_kind == VR_MKIND_SLAP)
	if (E (b)->mh_kind == qk::VR_MKIND_SLAP)
	{
		// dprint(sprintf("decap: no: a slap (%s)\n", targ.classname));
		bi::dprint (bi::sprintf (qstr::decap_no_a_slap_s_nl, E (targ)->classname.bits ()));
		// return FALSE; // a slap never pops a head (vr_melee_slap)
		return 0.0f;
	}
	// if(b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR || b.mh_thing == VR_MTHING_FIST || b.mh_thing == VR_MTHING_GUN ||
	// b.mh_thing == VR_MTHING_CROWBAR || b.mh_thing == VR_MTHING_CLUB)
	if ((E (b)->mh_kind == qk::VR_MKIND_POMMEL) || (E (b)->mh_wid == 3.0f) || (E (b)->mh_thing == qk::VR_MTHING_FIST) ||
	    (E (b)->mh_thing == 3.0f) || (E (b)->mh_thing == qk::VR_MTHING_CROWBAR) || (E (b)->mh_thing == qk::VR_MTHING_CLUB))
	{
		// if(!VR_Decap_OnHead(targ, b.mh_c_pos, '0 0 0'))
		if (!QI (qc::VR_Decap_OnHead (targ, E (b)->mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			// dprint(sprintf("decap: no: a blunt blow off %s's head (frame %g)\n", targ.classname, targ.frame));
			bi::dprint (bi::sprintf (qstr::decap_no_a_blunt_blow_off, E (targ)->classname.bits (), E (targ)->frame));
			// return FALSE;
			return 0.0f;
		}
		// if(VR_Decap_IsZombie(targ) && xDamage < 25) { return FALSE; }
		if (qc::VR_Decap_IsZombie (targ) && (xDamage < 25.0f))
		{
			return 0.0f;
		}
		// if(!VR_Decap_Arm(targ, attacker, b.mh_c_pos, VRGetHandVel(hit_hand) * VRMetersToUnits(), QVR_DECAP_BLUNT))
		glm::vec3 v4 = qc::VR_BlowHandVel (self, G->hit_hand);
		glm::vec3 v3 = v4 * qc::VRMetersToUnits ();
		if (!QI (qc::VR_Decap_Arm (targ, attacker, E (b)->mh_c_pos, v3, qk::QVR_DECAP_BLUNT)))
		{
			// return FALSE;
			return 0.0f;
		}
		// float bc = VR_Decap_BluntClass(b, b.mh_thing);
		float bc = qc::VR_Decap_BluntClass (Ent (b), E (b)->mh_thing);
		// vr_decap_chance = VR_Decap_BluntChance(bc, b.mh_speed, xDamage);
		G->vr_decap_chance = qc::VR_Decap_BluntChance (bc, E (b)->mh_speed, xDamage);
		// vr_decap_why = sprintf("%s %.1f m/s %.0f damage, hardness %.2f", VR_Decap_BluntName(bc), b.mh_speed, xDamage,
		int t90 = qc::VR_Decap_BluntName (bc).id ();
		// VR_Decap_BluntHardness(b.mh_speed, xDamage));
		t1 = QF (t90);
		float t91 = qc::VR_Decap_BluntHardness (E (b)->mh_speed, xDamage);
		G->vr_decap_why = game::Str (bi::sprintf (qstr::s_1f_m_s_0f_damage, t1, E (b)->mh_speed, xDamage, t91).id ());
		// return TRUE;
		return 1.0f;
	}
	// if(b.mh_thing != VR_MTHING_SWORD && b.mh_thing != VR_MTHING_AXE && b.mh_thing != VR_MTHING_SAW)
	if ((E (b)->mh_thing != qk::VR_MTHING_SWORD) && (E (b)->mh_thing != qk::VR_MTHING_AXE) &&
	    (E (b)->mh_thing != qk::VR_MTHING_SAW))
	{
		// return FALSE;
		return 0.0f;
	}
	// float onHead = VR_Decap_OnMeleeHead(targ, b.mh_c_pos, b.mh_c_dir);
	float onHead = qc::VR_Decap_OnMeleeHead (targ, E (b)->mh_c_pos, E (b)->mh_c_dir);
	// if(!onHead)
	if (!QI (onHead))
	{
		// targ.classname, targ.origin_z + targ.maxs_z - b.mh_c_pos_z, b.mh_c_f));
		bi::dprint (bi::sprintf (qstr::decap_no_the_blade_s_contact,
		                         E (targ)->classname.bits (),
		                         (E (targ)->origin.z + E (targ)->maxs.z) - E (b)->mh_c_pos.z,
		                         E (b)->mh_c_f));
	}
	// if(onHead)
	if (onHead != 0.0f)
	{
		// float how = VR_Decap_Slash(hit_hand, b.mh_c_pos, TRUE);
		float how = qc::VR_Decap_Slash (self, G->hit_hand, E (b)->mh_c_pos, 1.0f);
		// if(how && VR_Decap_Arm(targ, attacker, b.mh_c_pos, vr_decap_slashvel, how))
		if (how != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Decap_Arm (targ, attacker, E (b)->mh_c_pos, G->vr_decap_slashvel, how);
		}
		if (how && F (OFS_RETURN))
		{
			// return TRUE;
			return 1.0f;
		}
		// if(VR_Decap_QuadPops(attacker) && VR_Decap_OnHead(targ, b.mh_c_pos, '0 0 0') &&
	}
	t1 = qc::VR_Decap_QuadPops (attacker);
	if (t1 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_OnHead (targ, E (b)->mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// (!VR_Decap_IsZombie(targ) || xDamage >= 25))
	if (t1 && F (OFS_RETURN) && (!qc::VR_Decap_IsZombie (targ) || (xDamage >= 25.0f)))
	{
		// return VR_Decap_Arm(targ, attacker, b.mh_c_pos, VRGetHandVel(hit_hand) * VRMetersToUnits(), QVR_DECAP_QUAD);
		glm::vec3 v6 = qc::VR_BlowHandVel (self, G->hit_hand);
		glm::vec3 v7 = v6 * qc::VRMetersToUnits ();
		return qc::VR_Decap_Arm (targ, attacker, E (b)->mh_c_pos, v7, qk::QVR_DECAP_QUAD);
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
	// vr_decap_judge_why = "";
	G->vr_decap_judge_why = qstr::empty;
	// vr_decap_judge_zone = 0;
	G->vr_decap_judge_zone = 0.0f;
	// if(xHand < 0 || !(self.flags & FL_CLIENT) || !VR_Decap_Judged(targ))
	if ((xHand < 0.0f) || !(float)((int)self->flags & (int)qk::FL_CLIENT) || !qc::VR_Decap_Judged (targ))
	{
		// return -1;
		return -1.0f;
	}
	// entity b = VR_Blow(xHand);
	int b = qc::VR_Blow (self, xHand).ofs ();
	// if(b.mh_thing != VR_MTHING_SWORD && b.mh_thing != VR_MTHING_AXE && b.mh_thing != VR_MTHING_SAW)
	if (((E (b)->mh_thing != qk::VR_MTHING_SWORD) && (E (b)->mh_thing != qk::VR_MTHING_AXE)) &&
	    E (b)->mh_thing != qk::VR_MTHING_SAW)
	{
		// return -1;
		return -1.0f;
	}
	// vector oldForward = v_forward;
	glm::vec3 oldForward = G->v_forward;
	// vector oldRight = v_right;
	glm::vec3 oldRight = G->v_right;
	// vector oldUp = v_up;
	glm::vec3 oldUp = G->v_up;
	// vector at = b.mh_c_pos;
	glm::vec3 at = E (b)->mh_c_pos;
	// float onZone = VR_Decap_OnMeleeHead(targ, at, b.mh_c_dir);
	float onZone = qc::VR_Decap_OnMeleeHead (targ, at, E (b)->mh_c_dir);
	// vr_decap_judge_zone = onZone;
	G->vr_decap_judge_zone = onZone;
	// string zone = "zone none";
	int zone = qstr::zone_none.id ();
	// if(VR_Decap_MeleeZone(targ))
	if (qc::VR_Decap_MeleeZone (targ) != 0.0f)
	{
		// vector p = hitmodel_target(targ) ? VR_Decap_ZonePoint(targ, at, b.mh_c_dir) : at;
		glm::vec3 p = bi::hitmodel_target (targ) != 0.0f ? qc::VR_Decap_ZonePoint (targ, at, E (b)->mh_c_dir) : at;
		// vector q = vr_decap_zone_top;
		glm::vec3 q = G->vr_decap_zone_top;
		// q_z = min(vr_decap_zone_top_z, max(vr_decap_zone_bottom_z, p_z));
		q.z = qbi::min_ (G->vr_decap_zone_top.z, qbi::max_ (G->vr_decap_zone_bottom.z, p.z));
		// zone = sprintf("zone %s %.1f/%.1f off %.1f below the head's middle", onZone ? "in" : "out", vlen(p - q),
		// xHeadRadius, vr_decap_zone_top_z - p_z);
		zone = bi::sprintf (qstr::zone_s_1f_1f_off_1f,
		                    onZone != 0.0f ? qstr::in.id () : qstr::out.id (),
		                    qbi::vlen (p - q),
		                    G->xHeadRadius,
		                    G->vr_decap_zone_top.z - p.z)
		           .id ();
	}
	// vector line = b.mh_far - b.mh_grip;
	glm::vec3 line = E (b)->mh_far - E (b)->mh_grip;
	// float len = max(1, vlen(line));
	float len = qbi::max_ (1.0f, qbi::vlen (line));
	// float f = ((at - b.mh_grip) * line) / (len * len);
	float f = qdot (at - E (b)->mh_grip, line) / (len * len);
	// vector vp = VR_Melee_PointVel(b, min(1, f));
	glm::vec3 vp = qc::VR_Melee_PointVel (Ent (b), qbi::min_ (1.0f, f));
	// momentummelee: a blow landed this frame by momentum (a rocket jump, a rope's swing, a fall, a leaping monster
	// met: VR_Melee_DecideOn) cuts at the blade's speed relative to the target, the hand's own and that together
	vp = vp + qc::VR_Melee_MomentumOf (Ent (b));
	// float speed = vlen(vp);
	float speed = qbi::vlen (vp);
	// vector axis = normalize(b.mh_rfar - b.mh_rgrip);
	glm::vec3 axis = qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip);
	// vector across = vp - axis * (vp * axis);
	glm::vec3 across = vp - (axis * qdot (vp, axis));
	// float slash = atan2(vlen(across), fabs(vp * axis)) * VR_DEG;
	float t0 = qbi::vlen (across);
	F (OFS_RETURN) = qbi::fabs (qdot (vp, axis));
	bi::atan2 (t0, F (OFS_RETURN));
	float slash = F (OFS_RETURN) * qk::VR_DEG;
	// makevectors(VRGetEntHandRot(self, xHand));
	bi::makevectors (
	    (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand)));
	// vector side = VR_Blow_ToPlaySpace(v_right);
	glm::vec3 side = qc::VR_Blow_ToPlaySpace (self, G->v_right);
	// side = normalize(side - axis * (side * axis));
	side = qbi::normalize (side - (axis * qdot (side, axis)));
	// float flatPart = fabs(across * side);
	float flatPart = qbi::fabs (qdot (across, side));
	// float flat = atan2(flatPart, vlen(across - side * (across * side))) * VR_DEG;
	F (OFS_RETURN) = qbi::vlen (across - (side * qdot (across, side)));
	bi::atan2 (flatPart, F (OFS_RETURN));
	float flat = F (OFS_RETURN) * qk::VR_DEG;
	// float tilt = atan2(vp_z, sqrt(vp_x * vp_x + vp_y * vp_y)) * VR_DEG;
	F (OFS_RETURN) = qbi::sqrt ((vp.x * vp.x) + (vp.y * vp.y));
	bi::atan2 (vp.z, F (OFS_RETURN));
	float tilt = F (OFS_RETURN) * qk::VR_DEG;
	// string kind = VR_Melee_Category(b.mh_kind, b.mh_thing);
	int kind = qc::VR_Melee_Category (E (b)->mh_kind, E (b)->mh_thing).id ();
	// vr_decap_quiet = TRUE;
	G->vr_decap_quiet = 1.0f;
	// float how = VR_Decap_Slash(xHand, at, TRUE);
	float how = qc::VR_Decap_Slash (self, xHand, at, 1.0f);
	// vr_decap_quiet = FALSE;
	G->vr_decap_quiet = 0.0f;
	// float yes = onZone && how && VR_Decap_HowOn(how);
	float yes = (onZone && how) && qc::VR_Decap_HowOn (how);
	// string no = "";
	int no = qstr::empty.id ();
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
	int angles = bi::sprintf (qstr::slash_0f_deg_flat_0f_deg, slash, flat, tilt).id ();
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
	// float r = T_Damage(targ, inflictor, attacker, damage);
	float r = qc::T_Damage (targ, inflictor, attacker, damage);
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
	// if(vr_decap_ent != targ)
	if (G->vr_decap_ent != targ)
	{
		// return;
		return;
	}
	const bool zombie = qc::VR_Decap_IsZombie (targ) != 0.0f;
	// if(vr_decap_time == time && zombie && targ.health > 0 && !targ.vr_gib &&
	// (targ.flags & FL_MONSTER) && (!VR_IsDummy(targ) || cvar_hget(cvarh_vr_dummy_gib))) // (the dummy: only if it dies)
	if ((G->vr_decap_time == G->time) && zombie && (E (targ)->health > 0.0f) && !E (targ)->vr_gib &&
	    (float)((int)E (targ)->flags & (int)qk::FL_MONSTER) &&
	    (!qc::VR_IsDummy (targ) || qbi::cvar_hget (G->cvarh_vr_dummy_gib)))
	{
		// entity by = vr_decap_by;
		int by = G->vr_decap_by.ofs ();
		// float oldHealth = targ.health;
		float oldHealth = E (targ)->health;
		// vr_decap_ent = world;
		G->vr_decap_ent = G->world;
		// if(!VR_Decap_Roll(targ))
		if (!QI (qc::VR_Decap_Roll (targ)))
		{
			// return;
			return;
		}
		// targ.health = -1;
		targ.set (&qfields::health, -1.0f);
		// float cut = (vr_decap_limb >= 0) ? VR_Limb_Cut(targ, by, vr_decap_vel, vr_decap_how, vr_decap_limb, TRUE) :
		// VR_Decap_Cut(targ, by, vr_decap_vel, vr_decap_how);
		float cut = G->vr_decap_limb >= 0.0f
		                ? qc::VR_Limb_Cut (targ, Ent (by), G->vr_decap_vel, G->vr_decap_how, G->vr_decap_limb, 1.0f)
		                : qc::VR_Decap_Cut (targ, Ent (by), G->vr_decap_vel, G->vr_decap_how);
		// if(!cut)
		if (!QI (cut))
		{
			// targ.health = oldHealth;
			targ.set (&qfields::health, oldHealth);
			// return;
			return;
		}
		// if(VR_AD_Code(targ))
		if (qc::VR_AD_Code (targ) != 0.0f)
		{
			// VR_AD_ZombieKilled(targ, by); // AD support: AD's Killed, its death the lying one (vr_ad_monsters.qc)
			qc::VR_AD_ZombieKilled (targ, Ent (by));
			// else
			// targ.th_die = VR_Decap_ZombieDie;
		}
		else
		{
			targ.set (&qfields::th_die, game::Fn (fnum::VR_Decap_ZombieDie));
			// Killed(targ, by); (sysdmg, A Damage 12: the kill tail too: T_Kill)
			qc::T_Kill (targ, Ent (by), Ent (by), 1.0f);
			// vr_decap_ent = world;
		}
	}
	G->vr_decap_ent = G->world;
	// };
}

// (limbsys) Its own head off its own model, with its skin and its wounds, a limb's model as the others cut off it
// (vr_limbmodel.cpp); `m`, the game's model of its head, where its own can't be made.
Str VR_Decap_OwnHead (Ent e, Str m)
{
	QCPP_VM ();
	const float bone = bi::ragdolllimbs (e, 3.0f);
	if (!QI (QCPP_SNE (m.id (), qstr::empty)) || !qbi::cvar_hget (G->cvarh_vr_limbs) || !(bone > 0.0f && bone < 32.0f))
	{
		return m;
	}
	const Str own = bi::limbmodel (e, bone);
	return QI (QCPP_SNE (own.id (), qstr::empty)) ? own : m;
}

// vr_decap.qc:641
Ent VR_Decap_ThrowHead (Ent c, Str m, glm::vec3 xAt, glm::vec3 xAng, glm::vec3 xVel, glm::vec3 xSpin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_ThrowHead);
	// entity h = spawn();
	int h = bi::spawn ().ofs ();
	// h.classname = c.classname; // (as the head a gibbing throws: the monster itself)
	Ent (h).set (&qfields::classname, E (c)->classname);
	// setmodel(h, m);
	bi::setmodel (Ent (h), m);
	// h.frame = 0;
	Ent (h).set (&qfields::frame, 0.0f);
	// h.model_scale = c.model_scale;
	Ent (h).set (&qfields::model_scale, E (c)->model_scale);
	Ent (h).set (&qfields::skin, E (c)->skin); // (limbsys: its own head's skins are its body's)
	// setorigin(h, xAt);
	bi::setorigin (Ent (h), xAt);
	// h.angles = xAng;
	Ent (h).set (&qfields::angles, xAng);
	// h.movetype = MOVETYPE_BOUNCE;
	Ent (h).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	// h.takedamage = DAMAGE_NO;
	Ent (h).set (&qfields::takedamage, qk::DAMAGE_NO);
	// h.solid = SOLID_NOT;
	Ent (h).set (&qfields::solid, qk::SOLID_NOT);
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
	Ent (h).set (&qfields::gorging, 1.0f);
	// h.think = HeadThink;
	Ent (h).set (&qfields::think, game::Fn (fnum::HeadThink));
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
	qc::VR_Limb_EndFountain (Ent (h), c, -1.0f, 1.0f);
	// particle2(xAt, xVel * 0.3, QVR_PARTICLE_PRESET_BLOOD, 30);
	bi::particle2 (xAt, xVel * 0.300000012f, qk::QVR_PARTICLE_PRESET_BLOOD, 30.0f);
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
	// string h = VR_Decap_HeadModel(e);
	int h = qc::VR_Decap_HeadModel (e).id ();
	// return h == "progs/h_guard.mdl" || h == "progs/h_mega.mdl" || h == "progs/h_knight.mdl" || h == "progs/h_hellkn.mdl" ||
	// (adhead: AD's helmeted knights' heads as the knight's: the Death Guard's, the Crossbow Knight's)
	// h == "progs/h_ogre.mdl";
	return QCPP_SEQ (h, qstr::progs_h_guard_mdl) || QCPP_SEQ (h, qstr::progs_h_mega_mdl) ||
	       QCPP_SEQ (h, qstr::progs_h_knight_mdl) || QCPP_SEQ (h, qstr::progs_h_hellkn_mdl) ||
	       QCPP_SEQ (h, qstr::progs_h_dguard_mdl) || QCPP_SEQ (h, qstr::progs_h_dcrossbow_mdl) ||
	       QCPP_SEQ (h, qstr::progs_h_ogre_mdl);
}

// vr_decap.qc:688
void VR_GoreSnd_Choke (Ent e, glm::vec3 xAt, float xStrength)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreSnd_Choke);
	// if(VR_GoreSnd_Mouthed(e) && goresound(QVR_GORESND_CHOKE, e, xAt, xStrength))
	float t0 = qc::VR_GoreSnd_Mouthed (e);
	if (t0 != 0.0f)
	{
		bi::goresound (qk::QVR_GORESND_CHOKE, e, xAt, xStrength);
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
	bi::goresound (qk::QVR_GORESND_TEAR, e, xAt, 1.0f);
	// };
}

// vr_decap.qc:704
void VR_Decap_FountainThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_FountainThink);
	float ternary, t0;
	glm::vec3 jitter;
	// entity c = self.owner;
	int c = self->owner.ofs ();
	// float age = time - self.ltime;
	float age = G->time - self->ltime;
	// float bone = self.vr_limb_bone; // (-1 the neck; a limb's stump: its joint, vr_limbs.qc)
	float bone = self->vr_limb_bone;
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
	float stump = ternary;
	// if(age > self.wait || !stump || c.modelindex != self.cnt || !isragdoll(c))
	float t5 = !stump;
	if (((age > self->wait) || t5 || (E (c)->modelindex != self->cnt)) || !bi::isragdoll (Ent (c)))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.nextthink = time + VR_DECAP_SPURT_TICK;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// vector neck = ragdollcut(c, 4, bone);
	glm::vec3 neck = bi::ragdollcut (Ent (c), 4.0f, bone);
	// vector out = ragdollcut(c, 5, bone);
	glm::vec3 out = bi::ragdollcut (Ent (c), 5.0f, bone);
	// (stumppulse: heartbeats, each a spurt that dies away, slower and weaker as he bleeds out: vr_stumppulse.h)
	const stumppulse::Pulse pulse = stumppulse::at (age, self->wait, 2.20000005f);
	float fade = pulse.fade;
	float s = pulse.strength;
	const bool newBeat = pulse.beat > self->vr_goresnd_beat; // (the beat last heard; the first is the cut's own sound)
	if (newBeat)
	{
		self.set (&qfields::vr_goresnd_beat, pulse.beat);
		// goresound(QVR_GORESND_SPURT, c, neck, fade * ((bone < 0) ? 1 : 0.8));
		bi::goresound (0.0f, Ent (c), neck, fade * (bone < 0.0f ? 1.0f : 0.800000012f));
	}
	// jitter_x = crandom() * 10;
	jitter.x = qc::crandom () * 10.0f;
	// jitter_y = crandom() * 10;
	jitter.y = qc::crandom () * 10.0f;
	// jitter_z = crandom() * 6;
	jitter.z = qc::crandom () * 6.0f;
	// Its jet (vr_stumpjet.cpp): how strong now, and which joint; the way out is the client's own, as he is drawn.
	bi::particle2 (neck, glm::vec3 (s * 7.0f, bone / 16.0f, 0.0f), 45.0f, (float)NUM_FOR_EDICT (Ent (c).ed ()));
	// The spray round it.
	t0 = qbi::ceil (6.0f * s);
	if (s > 0.05f)
	{
		bi::particle2 (neck + (out * 1.5f), (out * (2.0f + (8.0f * s))) + (jitter * 0.0399999991f), 13.0f, t0);
	}
	// Marks right by it, once a beat.
	if (newBeat && s > 0.2f)
	{
		glm::vec3 down = out;
		down.z = 0.0f;
		down = qbi::normalize ((down + (jitter * 0.100000001f)) - glm::vec3 (0.0f, 0.0f, 0.699999988f));
		// particle2(neck, down * 7, QVR_GORE_HIT, 6 + 3000); // (a blade's hit: kind 3)
		bi::particle2 (neck, down * 7.0f, qk::QVR_GORE_HIT, 3006.0f);
	}
	// };
}

// vr_decap.qc:751
void VR_Decap_PopEffects (Ent e, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_PopEffects);
	// VR_BloodMist(xAt, xVel, VR_DECAP_POP_SIZE);
	qc::VR_BloodMist (xAt, xVel, qk::VR_DECAP_POP_SIZE);
	// VR_Gore_Burst(xAt, xVel, VR_DECAP_POP_SIZE);
	qc::VR_Gore_Burst (xAt, xVel, qk::VR_DECAP_POP_SIZE);
	// VR_SmallGib_Burst(xAt, xVel, VR_DECAP_POP_SIZE, e); // its small gibs (vr_smallgibs.qc)
	qc::VR_SmallGib_Burst (xAt, xVel, qk::VR_DECAP_POP_SIZE, e);
	// VR_SmallGib_Brains(xAt, xVel, TRUE, e); // and its brain (vr_smallgibs.qc)
	qc::VR_SmallGib_Brains (xAt, xVel, 1.0f, e);
	// VR_SoundVaried(e, CHAN_AUTO, VR_Gib_SquishSound(FALSE), 1, ATTN_NORM);
	qc::VR_SoundVaried (e, 0.0f, qc::VR_Gib_SquishSound (qk::CHAN_AUTO), 1.0f, qk::ATTN_NORM);
	// sound(e, CHAN_BODY, "player/udeath.wav", 0.8, ATTN_NORM);
	qc::sound (e, qk::CHAN_BODY, qstr::player_udeath_wav, 0.800000012f, qk::ATTN_NORM);
	// vr_decap_pops++;
	G->vr_decap_pops = G->vr_decap_pops + 1.0f;
	// };
}

// vr_decap.qc:764
void VR_Decap_Effects (Ent e, glm::vec3 xVel, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Effects);
	glm::vec3 side, side2, v0;
	// float pop = VR_Decap_IsPop(xHow);
	float pop = qc::VR_Decap_IsPop (xHow);
	// string m = VR_Decap_HeadModel(e);
	int m = qc::VR_Decap_HeadModel (e).id ();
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
		glm::vec3 v1 = bi::ragdollcut (e, 1.0f);
		glm::vec3 v2 = bi::ragdollcut (e, 2.0f);
		qc::VR_Decap_ThrowHead (e, qc::VR_Decap_OwnHead (e, Str (m)), v0, v1, v2, bi::ragdollcut (e, 3.0f));
	}
	// vector neck = ragdollcut(e, 4);
	glm::vec3 neck = bi::ragdollcut (e, 4.0f);
	// vector out = ragdollcut(e, 5);
	glm::vec3 out = bi::ragdollcut (e, 5.0f);
	// side_x = out_y;
	side.x = out.y;
	// side_y = -out_x;
	side.y = 0.0f - out.x;
	// side_z = 0;
	side.z = 0.0f;
	// side = (vlen(side) > 0.1) ? normalize(side) : '1 0 0';
	side = qbi::vlen (side) > 0.100000001f ? qbi::normalize (side) : glm::vec3 (1.0f, 0.0f, 0.0f);
	// side2_x = out_y * side_z - out_z * side_y;
	side2.x = (out.y * side.z) - (out.z * side.y);
	// side2_y = out_z * side_x - out_x * side_z;
	side2.y = (out.z * side.x) - (out.x * side.z);
	// side2_z = out_x * side_y - out_y * side_x;
	side2.z = (out.x * side.y) - (out.y * side.x);
	// woundevent(e, neck + out * 4, out * -1, QVR_WOUND_MELEE, 60, 0);
	bi::woundevent (e, neck + (out * 4.0f), out * -1.0f, qk::QVR_WOUND_MELEE, 60.0f, 0.0f);
	// woundevent(e, neck + side * 4, side * -1, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, neck + (side * 4.0f), side * -1.0f, qk::QVR_WOUND_MELEE, 50.0f, 0.0f);
	// woundevent(e, neck - side * 4, side, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, neck - (side * 4.0f), side, qk::QVR_WOUND_MELEE, 50.0f, 0.0f);
	// woundevent(e, neck + side2 * 4, side2 * -1, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, neck + (side2 * 4.0f), side2 * -1.0f, qk::QVR_WOUND_MELEE, 50.0f, 0.0f);
	// woundevent(e, neck - side2 * 4, side2, QVR_WOUND_MELEE, 50, 0);
	bi::woundevent (e, neck - (side2 * 4.0f), side2, qk::QVR_WOUND_MELEE, 50.0f, 0.0f);
	// if(e.vr_decap_died && time - e.vr_decap_died < 1.5)
	if (E (e)->vr_decap_died && ((G->time - E (e)->vr_decap_died) < 1.5f))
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
		qc::VR_SoundVaried (e, 0.0f, qc::VR_Gib_SquishSound (qk::CHAN_AUTO), 1.0f, qk::ATTN_NORM);
		// sound(e, CHAN_BODY, "player/udeath.wav", 0.5, ATTN_NORM);
		qc::sound (e, qk::CHAN_BODY, qstr::player_udeath_wav, 0.5f, qk::ATTN_NORM);
		// VR_BloodMist(neck, xVel, 0.6);
		qc::VR_BloodMist (neck, xVel, 0.600000024f);
		// VR_Gore_Burst(neck, out, 0.5);
		qc::VR_Gore_Burst (neck, out, 0.5f);
	}
	// if(!pop && cvar_hget(cvarh_vr_smallgibs))
	if (!pop && qbi::cvar_hget (G->cvarh_vr_smallgibs))
	{
		// for(float i = 0; i < 3; i++)
		float i = 0.0f;
		while (frame.turn () && (i < 3.0f))
		{
			// vector v = out * (60 + random() * 60) + normalize(xVel) * 40 + side * (crandom() * 40) + '0 0 40';
			v0 = out * (60.0f + (qbi::random () * 60.0f));
			glm::vec3 v = ((v0 + (qbi::normalize (xVel) * 40.0f)) + (side * (qc::crandom () * 40.0f))) +
			              glm::vec3 (0.0f, 0.0f, 40.0f);
			// VR_SmallGib_Tag(VR_SmallGib_Spawn(neck + out * 2, v, e), QVR_SGIB_SIT_MELEE);
			F (OFS_PARM0) = qc::VR_SmallGib_Spawn (neck + (out * 2.0f), v, e).bits ();
			F (OFS_PARM1) = qk::QVR_SGIB_SIT_MELEE;
			QCPP_CALL (229083, 2, game::entry<qc::VR_SmallGib_Tag>);
			// }
			i = i + 1.0f;
		}
	}
	// float len = cvar_hget(cvarh_vr_decap_fountain);
	float len = qbi::cvar_hget (G->cvarh_vr_decap_fountain);
	// if(len > 0)
	if (len > 0.0f)
	{
		// entity f = spawn();
		int f = bi::spawn ().ofs ();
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
		Ent (f).set (&qfields::think, game::Fn (fnum::VR_Decap_FountainThink));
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
	// float oldSolid = e.solid;
	float oldSolid = E (e)->solid;
	// if(e.solid != SOLID_NOT && e.solid != SOLID_NOT_BUT_TOUCHABLE)
	if (E (e)->solid != qk::SOLID_NOT && E (e)->solid != qk::SOLID_NOT_BUT_TOUCHABLE)
	{
		// e.solid = SOLID_NOT; // (a dead monster to the engine: its ragdoll)
		e.set (&qfields::solid, qk::SOLID_NOT);
	}
	// VR_AgArmor_CutPrepare(e, ragdolllimbs(e, 1)); // (its helmet: vr_agarmor.qc)
	qc::VR_AgArmor_CutPrepare (e, bi::ragdolllimbs (e, 1.0f));
	// VR_AxeStick_CutPrepare(e, ragdolllimbs(e, 1)); // (the blades stuck in its head fall: vr_axestick.qc)
	qc::VR_AxeStick_CutPrepare (e, bi::ragdolllimbs (e, 1.0f));
	// if(!ragdolldecap(e, xVel, VR_Decap_IsPop(xHow) ? max(0, cvar_hget(cvarh_vr_decap_pop_body_speed)) : 1))
	float ternary = qc::VR_Decap_IsPop (xHow) != 0.0f
	                    ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_body_speed))
	                    : 1.0f;
	if (!QI (bi::ragdolldecap (e, xVel, ternary, by)))
	{
		// VR_AgArmor_CutDone(e, FALSE, xVel);
		qc::VR_AgArmor_CutDone (e, 0.0f, xVel);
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
	qc::VR_AgArmor_CutDone (e, 1.0f, qc::VR_Decap_IsPop (xHow) != 0.0f ? xVel * 0.5f : bi::ragdollcut (e, 2.0f));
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
	if (qc::VR_Decap_IsPop (xHow) != 0.0f)
	{
		// dprint(sprintf("decap: %s's head popped by %s (%s)\n", e.classname, by.classname, VR_Decap_HowName(xHow)));
		int t90 = qc::VR_Decap_HowName (xHow).id ();
		bi::dprint (
		    bi::sprintf (qstr::decap_s_s_head_popped_by, E (e)->classname.bits (), E (by)->classname.bits (), QF (t90)));
		// return TRUE;
		return 1.0f;
	}
	// VR_Decap_HowName(xHow), vlen(xVel) / VRMetersToUnits(), vlen(ragdollcut(e, 2))));
	float t0 = qc::VR_Decap_HowName (xHow).bits ();
	float t1 = qbi::vlen (xVel);
	t1 = t1 / qc::VRMetersToUnits ();
	float t91 = qbi::vlen (bi::ragdollcut (e, 2.0f));
	bi::dprint (
	    bi::sprintf (qstr::decap_s_beheaded_by_s_s, E (e)->classname.bits (), E (by)->classname.bits (), t0, t1, t91));
	// return TRUE;
	return 1.0f;
}

// vr_decap.qc:878
void VR_Decap_Killed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Killed);
	// e.vr_decap_died = time;
	e.set (&qfields::vr_decap_died, G->time);
	// if(vr_decap_ent != e || vr_decap_time != time)
	if ((G->vr_decap_ent != e) || (G->vr_decap_time != G->time))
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
	if (!qc::VR_Decap_Roll (e) || !qc::VR_Decap_Cut (e, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how))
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
	if (QCPP_SEQ (E (e)->classname, qstr::monster_zombie) || QCPP_SEQ (E (e)->classname, qstr::monster_mummy))
	{
		// e.th_die = VR_Decap_ZombieDie; // (a mummy's death always gibs it: mummy_die)
		e.set (&qfields::th_die, game::Fn (fnum::VR_Decap_ZombieDie));
	}
	// };
}

// vr_decap.qc:908
void VR_Decap_ZombieDie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_ZombieDie);
	// self.think = SUB_Null;
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// self.inpain = 0;
	self.set (&qfields::inpain, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, qk::SOLID_NOT);
	// self.deadflag = DEAD_DEAD;
	self.set (&qfields::deadflag, qk::DEAD_DEAD);
	// };
}

// vr_decap.qc:919
float VR_Decap_HeadCorpseBlow (Ent c, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadCorpseBlow);
	// if(!cvar_hget(cvarh_vr_decap) || !cvar_hget(cvarh_vr_decap_corpses) || !VR_Decap_Allowed(c))
	if (!qbi::cvar_hget (G->cvarh_vr_decap) || !qbi::cvar_hget (G->cvarh_vr_decap_corpses) || !qc::VR_Decap_Allowed (c))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_limb = -1;
	G->vr_decap_limb = -1.0f;
	// entity b = VR_Blow(xHand);
	int b = qc::VR_Blow (game::self (), xHand).ofs ();
	// float thing = VR_Melee_Thing(self, xHand);
	float thing = qc::VR_Melee_Thing (G->self, xHand);
	// if((b.mh_thing == thing && (b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR)) || thing == VR_MTHING_FIST || thing == VR_MTHING_GUN ||
	// thing == VR_MTHING_CROWBAR || thing == VR_MTHING_CLUB)
	if (((E (b)->mh_thing == thing) && (E (b)->mh_kind == qk::VR_MKIND_POMMEL || E (b)->mh_wid == 3.0f)) ||
	    (thing == qk::VR_MTHING_FIST) || (thing == 3.0f) || (thing == qk::VR_MTHING_CROWBAR) ||
	    (thing == qk::VR_MTHING_CLUB))
	{
		// float head = ragdollhead(c, xAt, 0); // a head hit, without the blade's neck extension
		float head = bi::ragdollhead (c, xAt, 0.0f);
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
		float speed = qbi::vlen ((E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
		                         (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand)));
		// float dmg = VR_Gib_StrikeDamage(speed) * (VRIsHandWeaponless(self, xHand) ? 1 : 1.5);
		float t1 = qc::VR_Gib_StrikeDamage (speed);
		float dmg = t1 * ((((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) +
		                    (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f) != 0.0f
		                      ? 1.0f
		                      : 1.5f);
		// float bc = VR_Decap_BluntClass(b, thing);
		float bc = qc::VR_Decap_BluntClass (Ent (b), thing);
		// if(!VR_Decap_QuadPops(self))
		if (!QI (qc::VR_Decap_QuadPops (G->self)))
		{
			// vr_decap_by = self;
			G->vr_decap_by = G->self;
			// vr_decap_chance = VR_Decap_BluntChance(bc, speed, dmg);
			G->vr_decap_chance = qc::VR_Decap_BluntChance (bc, speed, dmg);
			// vr_decap_how = QVR_DECAP_BLUNT;
			G->vr_decap_how = qk::QVR_DECAP_BLUNT;
			// vr_decap_why = sprintf("%s at a corpse %.1f m/s %.0f damage", VR_Decap_BluntName(bc), speed, dmg);
			int t90 = qc::VR_Decap_BluntName (bc).id ();
			G->vr_decap_why = game::Str (bi::sprintf (qstr::s_at_a_corpse_1f_m, QF (t90), speed, dmg).id ());
			// if(!VR_Decap_Roll(c))
			if (!QI (qc::VR_Decap_Roll (c)))
			{
				// return FALSE;
				return 0.0f;
			}
			// return VR_Decap_Cut(c, self, VRGetHandVel(xHand) * VRMetersToUnits(), QVR_DECAP_BLUNT);
		}
		glm::vec3 v6 = (E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
		               (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand));
		glm::vec3 v7 = v6 * qc::VRMetersToUnits ();
		return qc::VR_Decap_Cut (c, G->self, v7, qk::QVR_DECAP_BLUNT);
	}
	// if(b.mh_thing != VR_MTHING_SWORD && b.mh_thing != VR_MTHING_AXE && b.mh_thing != VR_MTHING_SAW)
	if ((E (b)->mh_thing != qk::VR_MTHING_SWORD) && (E (b)->mh_thing != qk::VR_MTHING_AXE) &&
	    (E (b)->mh_thing != qk::VR_MTHING_SAW))
	{
		// return FALSE;
		return 0.0f;
	}
	// float on = ragdollhead(c, xAt, cvar_hget(cvarh_vr_decap_neck));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_decap_neck);
	float on = bi::ragdollhead (c, xAt, F (OFS_RETURN));
	// if(on < 0)
	if (on < 0.0f)
	{
		// on = (hitmodel_target(c) && VR_Decap_OnMeleeHead(c, xAt, VR_Blow_ToWorld(b.mh_vfar)));
		float t6 = bi::hitmodel_target (c);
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
	float how = qc::VR_Decap_Slash (game::self (), xHand, xAt, 0.0f);
	// return how && VR_Decap_HowOn(how) && VR_Decap_Cut(c, self, vr_decap_slashvel, how);
	if (how != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_HowOn (how);
	}
	return how && F (OFS_RETURN) && qc::VR_Decap_Cut (c, G->self, G->vr_decap_slashvel, how);
}

// vr_decap.qc:974
float VR_Decap_HeadSaw (Ent e, float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadSaw);
	// if(!cvar_hget(cvarh_vr_decap) || !cvar_hget(cvarh_vr_decap_chainsaw) || !VR_Decap_Allowed(e))
	if ((!qbi::cvar_hget (G->cvarh_vr_decap) || !qbi::cvar_hget (G->cvarh_vr_decap_chainsaw)) || !qc::VR_Decap_Allowed (e))
	{
		// return 0;
		return 0.0f;
	}
	// entity b = VR_Blow(xHand);
	int b = qc::VR_Blow (game::self (), xHand).ofs ();
	// vector vel = VR_Blow_ToWorld(VR_Melee_PointVel(b, 1)) * VRMetersToUnits();
	glm::vec3 v0 = qc::VR_Blow_ToWorld (game::self (), qc::VR_Melee_PointVel (Ent (b), 1.0f));
	glm::vec3 vel = v0 * qc::VRMetersToUnits ();
	// vector dir = normalize(VRGetMuzzlePos(xHand) - VRGetHandPos(xHand));
	glm::vec3 v6 = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	glm::vec3 dir = qbi::normalize (v6 - ((E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
	                                      (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand))));
	// if(e.health <= 0 || e.vr_corpse == 2 || e.vr_corpse_dying)
	if (E (e)->health <= 0.0f || E (e)->vr_corpse == 2.0f || E (e)->vr_corpse_dying)
	{
		// if(!cvar_hget(cvarh_vr_decap_corpses))
		if (!QI (qbi::cvar_hget (G->cvarh_vr_decap_corpses)))
		{
			// return 0;
			return 0.0f;
		}
		// float on = ragdollhead(e, xAt, cvar_hget(cvarh_vr_decap_neck));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_decap_neck);
		float on = bi::ragdollhead (e, xAt, F (OFS_RETURN));
		// if(on < 0)
		if (on < 0.0f)
		{
			// on = (hitmodel_target(e) && VR_Decap_OnMeleeHead(e, xAt, vel));
			float t2 = bi::hitmodel_target (e);
			if (t2 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_Decap_OnMeleeHead (e, xAt, vel);
			}
			on = t2 && F (OFS_RETURN);
		}
		// return (on && VR_Decap_Cut(e, self, vel, QVR_DECAP_SAW)) ? 2 : 0;
		if (on != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Decap_Cut (e, G->self, vel, qk::QVR_DECAP_SAW);
		}
		if (on && F (OFS_RETURN))
		{
			return 2.0f;
		}
		return 0.0f;
	}
	// if(!VR_Decap_OnMeleeHead(e, xAt, hitmodel_target(e) ? vel : dir))
	glm::vec3 ternary_77513 = bi::hitmodel_target (e) != 0.0f ? vel : dir;
	if (!QI (qc::VR_Decap_OnMeleeHead (e, xAt, ternary_77513)))
	{
		// return 0;
		return 0.0f;
	}
	// return VR_Decap_Arm(e, self, xAt, vel, QVR_DECAP_SAW) ? 1 : 0;
	if (qc::VR_Decap_Arm (e, G->self, xAt, vel, qk::QVR_DECAP_SAW) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// vr_decap.qc:1005
float VR_Decap_HeadThrown (Ent m, Ent xAxe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadThrown);
	// if(!cvar_hget(cvarh_vr_decap) || !cvar_hget(cvarh_vr_decap_thrown) || !VR_Decap_Allowed(m))
	if ((!qbi::cvar_hget (G->cvarh_vr_decap) || !qbi::cvar_hget (G->cvarh_vr_decap_thrown)) || !qc::VR_Decap_Allowed (m))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector vel = xAxe.velocity;
	glm::vec3 vel = E (xAxe)->velocity;
	// vector at = xAxe.vr_stick_at;
	glm::vec3 at = E (xAxe)->vr_stick_at;
	// if(!VR_Decap_OnHead(m, at, vel))
	if (!QI (qc::VR_Decap_OnHead (m, at, vel)))
	{
		// return FALSE;
		return 0.0f;
	}
	// float speed = vlen(vel) / VRMetersToUnits();
	float t0 = qbi::vlen (vel);
	float speed = t0 / qc::VRMetersToUnits ();
	// if(speed < cvar_hget(cvarh_vr_decap_speed))
	if (speed < qbi::cvar_hget (G->cvarh_vr_decap_speed))
	{
		// dprint(sprintf("decap: no: a thrown axe too slow (%.1f m/s) at the head\n", speed));
		bi::dprint (bi::sprintf (qstr::decap_no_a_thrown_axe_too, speed));
		// return FALSE;
		return 0.0f;
	}
	// entity by = VR_Throw_Thrower(xAxe);
	int by = qc::VR_Throw_Thrower (xAxe).ofs ();
	// if(m.health > 0)
	if (E (m)->health > 0.0f)
	{
		// return VR_Decap_Arm(m, by, at, vel, QVR_DECAP_THROWN);
		return qc::VR_Decap_Arm (m, Ent (by), at, vel, qk::QVR_DECAP_THROWN);
	}
	// if(time - m.vr_decap_died < VR_DECAP_DIED_LATE)
	if ((G->time - E (m)->vr_decap_died) < qk::VR_DECAP_DIED_LATE)
	{
		// VR_Decap_Cut(m, by, vel, QVR_DECAP_THROWN);
		qc::VR_Decap_Cut (m, Ent (by), vel, qk::QVR_DECAP_THROWN);
	}
	// return FALSE;
	return 0.0f;
}

// vr_decap.qc:1059
void VR_Decap_HeadPellet (Ent e, float xDamage, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadPellet);
	// if(!vr_decap_weapon || !vr_sgib_blast || !VR_Decap_Allowed(e))
	float t1 = !G->vr_sgib_blast;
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
	e.set (&qfields::vr_decap_bdir, E (e)->vr_decap_bdir + qbi::normalize (xDir));
	// if(VR_Decap_OnHead(e, xAt, xDir))
	if (qc::VR_Decap_OnHead (e, xAt, xDir) != 0.0f)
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
	// if(!vr_decap_weapon || !vr_sgib_blast || !(self.flags & FL_CLIENT) || targ.vr_decap_bserial != vr_sgib_blastserial ||
	// targ.vr_decap_bn <= 0)
	if ((!G->vr_decap_weapon) || !G->vr_sgib_blast || !(float)((int)self->flags & (int)qk::FL_CLIENT) ||
	    (E (targ)->vr_decap_bserial != G->vr_sgib_blastserial) || (E (targ)->vr_decap_bn <= 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// float share = targ.vr_decap_bhead / max(0.001, targ.vr_decap_bdmg);
	float share = E (targ)->vr_decap_bhead / qbi::max_ (0.00100000005f, E (targ)->vr_decap_bdmg);
	// float least = min(1, max(0, cvar_hget(cvarh_vr_decap_head_share)));
	float least = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_head_share)));
	// if(share < least && !VR_Decap_QuadPops(self))
	if (share < least && !qc::VR_Decap_QuadPops (self))
	{
		// least));
		bi::dprint (bi::sprintf (qstr::decap_no_s_2f_of_the, E (targ)->classname.bits (), share, least));
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Decap_IsZombie(targ) && targ.vr_decap_bdmg < VR_DECAP_ZOMBIE_DOWN)
	if (qc::VR_Decap_IsZombie (targ) && (E (targ)->vr_decap_bdmg < qk::VR_DECAP_ZOMBIE_DOWN))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector at = targ.vr_decap_bat * (1 / targ.vr_decap_bn);
	glm::vec3 at = E (targ)->vr_decap_bat * (1.0f / E (targ)->vr_decap_bn);
	// if(!VR_Decap_Arm(targ, self, at, normalize(targ.vr_decap_bdir) * VR_DECAP_SHOT_SPEED, vr_decap_weapon))
	if (!QI (qc::VR_Decap_Arm (targ, self, at, qbi::normalize (E (targ)->vr_decap_bdir) * qk::VR_DECAP_SHOT_SPEED, G->vr_decap_weapon)))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = VR_Decap_PopChance(vr_decap_weapon, vlen(at - vr_decap_src),
	// targ.vr_decap_bn / max(1, vr_decap_pellets));
	G->vr_decap_chance = qc::VR_Decap_PopChance (G->vr_decap_weapon,
	                                             qbi::vlen (at - G->vr_decap_src),
	                                             E (targ)->vr_decap_bn / qbi::max_ (1.0f, G->vr_decap_pellets));
	// vr_decap_why = sprintf("%g of %g pellets at the head", targ.vr_decap_bn, vr_decap_pellets);
	G->vr_decap_why = game::Str (
	    bi::sprintf (qstr::g_of_g_pellets_at_the, E (targ)->vr_decap_bn, G->vr_decap_pellets).id ());
	// return TRUE;
	return 1.0f;
}

// vr_decap.qc:1118
float VR_Decap_HeadBoltArm (Ent self, Ent targ, glm::vec3 xAt, glm::vec3 xDir, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadBoltArm);
	// if(vr_decap_weapon != QVR_DECAP_LIGHTNING || !(self.flags & FL_CLIENT) || !targ.takedamage ||
	// !VR_Decap_Allowed(targ) || !VR_Decap_OnHead(targ, xAt, xDir))
	if (((G->vr_decap_weapon != qk::QVR_DECAP_LIGHTNING) || !(float)((int)self->flags & (int)qk::FL_CLIENT) ||
	     !E (targ)->takedamage || !qc::VR_Decap_Allowed (targ)) ||
	    !qc::VR_Decap_OnHead (targ, xAt, xDir))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Decap_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN)
	if (qc::VR_Decap_IsZombie (targ) && (xDamage < qk::VR_DECAP_ZOMBIE_DOWN))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Decap_Arm(targ, self, xAt, normalize(xDir) * VR_DECAP_SHOT_SPEED, QVR_DECAP_LIGHTNING))
	if (!QI (qc::VR_Decap_Arm (targ, self, xAt, qbi::normalize (xDir) * qk::VR_DECAP_SHOT_SPEED, qk::QVR_DECAP_LIGHTNING)))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_decap_chance = VR_Decap_PopChance(QVR_DECAP_LIGHTNING, vlen(xAt - (self.origin + self.view_ofs)), 1);
	G->vr_decap_chance = qc::VR_Decap_PopChance (qk::QVR_DECAP_LIGHTNING,
	                                             qbi::vlen (xAt - (self->origin + self->view_ofs)),
	                                             1.0f);
	// vr_decap_why = "a bolt";
	G->vr_decap_why = qstr::a_bolt;
	// return TRUE;
	return 1.0f;
}

// vr_decap.qc:1154
float VR_Decap_PopChance (float xHow, float xDist, float xShare)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_PopChance);
	// if(xHow != QVR_DECAP_SHOTGUN && xHow != QVR_DECAP_SSG && xHow != QVR_DECAP_LIGHTNING && xHow != QVR_DECAP_REVOLVER)
	if ((xHow != qk::QVR_DECAP_SHOTGUN) && (xHow != qk::QVR_DECAP_SSG) && (xHow != qk::QVR_DECAP_LIGHTNING) &&
	    (xHow != qk::QVR_DECAP_REVOLVER))
	{
		// return 1;
		return 1.0f;
	}
	// if(xHow == QVR_DECAP_LIGHTNING && cvar_hget(cvarh_vr_decap_pop_lightning_always))
	if (xHow == qk::QVR_DECAP_LIGHTNING && qbi::cvar_hget (G->cvarh_vr_decap_pop_lightning_always))
	{
		// return 1;
		return 1.0f;
	}
	// float near = max(0, cvar_hget(cvarh_vr_decap_pop_always_range)) * VR_DECAP_PLAYER_LENGTH;
	float near_ = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_always_range)) * qk::VR_DECAP_PLAYER_LENGTH;
	// float far = max(near, cvar_hget(cvarh_vr_decap_pop_never_range) * VR_DECAP_PLAYER_LENGTH);
	float far_ = qbi::max_ (near_, qbi::cvar_hget (G->cvarh_vr_decap_pop_never_range) * qk::VR_DECAP_PLAYER_LENGTH);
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
	float t = (xDist - near_) / (far_ - near_);
	// float ssg = xHow != QVR_DECAP_SHOTGUN;
	float ssg = xHow != qk::QVR_DECAP_SHOTGUN;
	// float scale = max(0, cvar_hget(ssg ? cvarh_vr_decap_pop_ssg_scale : cvarh_vr_decap_pop_sg_scale));
	float scale = qbi::max_ (0.0f,
	                         qbi::cvar_hget (ssg != 0.0f ? G->cvarh_vr_decap_pop_ssg_scale : G->cvarh_vr_decap_pop_sg_scale));
	// float falloff = max(0, cvar_hget(ssg ? cvarh_vr_decap_pop_ssg_falloff : cvarh_vr_decap_pop_sg_falloff));
	float falloff = qbi::max_ (0.0f,
	                           qbi::cvar_hget (
	                               ssg != 0.0f ? G->cvarh_vr_decap_pop_ssg_falloff : G->cvarh_vr_decap_pop_sg_falloff));
	// if(xHow == QVR_DECAP_REVOLVER)
	if (xHow == qk::QVR_DECAP_REVOLVER)
	{
		// scale = max(0, cvar_hget(cvarh_vr_decap_pop_revolver_scale));
		scale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_revolver_scale));
		// falloff = max(0, cvar_hget(cvarh_vr_decap_pop_revolver_falloff));
		falloff = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_revolver_falloff));
	}
	// float w = min(1, max(0, cvar_hget(cvarh_vr_decap_pop_pellet_weight)));
	float w = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_pellet_weight)));
	// float pellets = (1 - w) + w * min(1, max(0, xShare));
	float pellets = (1.0f - w) + (w * qbi::min_ (1.0f, qbi::max_ (0.0f, xShare)));
	// return min(1, scale * pow(1 - t, falloff) * pellets);
	return qbi::min_ (1.0f, (scale * bi::pow (1.0f - t, falloff)) * pellets);
}

// vr_decap.qc:1191
float VR_Decap_Roll (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_Roll);
	// float c = vr_decap_chance * max(0, cvar_hget(vr_decap_limb >= 0 ? cvarh_vr_limbs_chance_scale : cvarh_vr_decap_chance_scale));
	float c = G->vr_decap_chance *
	          qbi::max_ (0.0f,
	                     qbi::cvar_hget (
	                         G->vr_decap_limb >= 0.0f ? G->cvarh_vr_limbs_chance_scale : G->cvarh_vr_decap_chance_scale));
	// vr_decap_chance = 1;
	G->vr_decap_chance = 1.0f;
	// if(c >= 1)
	if (c >= 1.0f)
	{
		// return TRUE;
		return 1.0f;
	}
	// if(VR_Decap_QuadPops(vr_decap_by))
	if (qc::VR_Decap_QuadPops (G->vr_decap_by) != 0.0f)
	{
		// VR_Decap_HowName(vr_decap_how), vr_decap_why));
		int t90 = qc::VR_Decap_HowName (G->vr_decap_how).id ();
		bi::dprint (bi::sprintf (qstr::decap_pop_chance_3f_on_s, c, E (e)->classname.bits (), QF (t90), G->vr_decap_why));
		// return TRUE;
		return 1.0f;
	}
	// float r = cvar_hget(cvarh_vr_decap_pop_roll);
	float r = qbi::cvar_hget (G->cvarh_vr_decap_pop_roll);
	// if(r < 0)
	if (r < 0.0f)
	{
		// r = random();
		r = qbi::random ();
	}
	// float won = r < c;
	float won = r < c;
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
	float t1 = qc::VR_Decap_HowName (G->vr_decap_how).bits ();
	bi::dprint (bi::sprintf (qstr::decap_pop_chance_3f_on_s_2,
	                         c,
	                         E (e)->classname.bits (),
	                         t1,
	                         G->vr_decap_why,
	                         r,
	                         won != 0.0f ? qstr::popped.id () : qstr::no_pop.id ()));
	// return won;
	return won;
}

// vr_decap.qc:1225
float VR_Decap_HeadThrownArm (Ent targ, Ent xThing, Ent by, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_HeadThrownArm);
	// if(!(by.flags & FL_CLIENT) || targ.health <= 0 || !(targ.flags & FL_MONSTER) || !VR_Decap_Allowed(targ) ||
	// (vr_decap_ent == targ && vr_decap_time == time))
	if (!(float)((int)E (by)->flags & (int)qk::FL_CLIENT) || (E (targ)->health <= 0.0f) ||
	    !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER) || !qc::VR_Decap_Allowed (targ) ||
	    ((G->vr_decap_ent == targ) && (G->vr_decap_time == G->time)))
	{
		// return FALSE;
		return 0.0f;
	}
	// float quad = VR_Decap_QuadPops(by);
	float quad = qc::VR_Decap_QuadPops (by);
	// if(xThing.classname == "thrown_weapon" && !quad &&
	// (xThing.weapon == WID_SWORD || xThing.weapon == WID_AXE || xThing.weapon == WID_CHAINSAW || xThing.weapon == WID_SUPERAXE))
	if (QCPP_SEQ (E (xThing)->classname, qstr::thrown_weapon) && !quad &&
	    (((E (xThing)->weapon == WID_SWORD) || (E (xThing)->weapon == WID_AXE) || (E (xThing)->weapon == WID_CHAINSAW)) ||
	     E (xThing)->weapon == 18.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector vel = xThing.velocity;
	glm::vec3 vel = E (xThing)->velocity;
	// if(!VR_Decap_OnHead(targ, xThing.origin, vel) || (VR_Decap_IsZombie(targ) && xDamage < VR_DECAP_ZOMBIE_DOWN))
	if (!qc::VR_Decap_OnHead (targ, E (xThing)->origin, vel) ||
	    (qc::VR_Decap_IsZombie (targ) && (xDamage < qk::VR_DECAP_ZOMBIE_DOWN)))
	{
		// return FALSE;
		return 0.0f;
	}
	// float mass = VR_Thrown_Mass(xThing);
	float mass = qc::VR_Thrown_Mass (xThing);
	// float least = cvar_hget(cvarh_vr_decap_pop_thrown_mass);
	float least = qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown_mass);
	// float chance = (mass >= least || quad) ? 1 : min(1, max(0, cvar_hget(cvarh_vr_decap_pop_thrown_light_chance)));
	float chance = (mass >= least) || quad
	                   ? 1.0f
	                   : qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_decap_pop_thrown_light_chance)));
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
	if (!QI (qc::VR_Decap_Arm (targ, by, E (xThing)->origin, vel, qk::QVR_DECAP_THROWN_BLUNT)))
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
	return 1.0f;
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
			t5 = (xDamage * 4.0f) < qk::VR_DECAP_ZOMBIE_DOWN;
		}
		t4 = t4 && t5;
	}
	if (t0 || t4)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Decap_Arm(targ, attacker, at, normalize(dir) * VR_DECAP_SHOT_SPEED, QVR_DECAP_QUAD))
	t0 = qc::VR_Decap_Arm (targ, attacker, at, qbi::normalize (dir) * qk::VR_DECAP_SHOT_SPEED, qk::QVR_DECAP_QUAD);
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
	return 1.0f;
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
	// VR_Decap_HeadZone(m);
	qc::VR_Decap_HeadZone (m);
	// float up = xHeadUp;
	float up = G->xHeadUp;
	// float yaw = m.angles_y * (3.14159265 / 180);
	float yaw = E (m)->angles.y * 0.0174532924f;
	// vector axis = m.origin;
	glm::vec3 axis = E (m)->origin;
	// axis_x = axis_x + cos(yaw) * xHeadForward;
	axis.x = axis.x + (qbi::cos (yaw) * G->xHeadForward);
	// axis_y = axis_y + sin(yaw) * xHeadForward;
	axis.y = axis.y + (qbi::sin (yaw) * G->xHeadForward);
	// axis = axis + VR_HeadSide('1 0 0' * cos(yaw) + '0 1 0' * sin(yaw));
	axis = axis + qc::VR_HeadSide (
	                  (glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (yaw)) + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (yaw)));
	// float contacts = 0;
	float contacts = 0.0f;
	// float on = 0;
	float on = 0.0f;
	// string row = "";
	int row = qstr::empty.id ();
	// for(float z = up - 24; z <= up + 16; z = z + 2)
	float z = up - 24.0f;
	while (frame.turn () && (z <= (up + 16.0f)))
	{
		// float n = 0;
		float n = 0.0f;
		// float k = 0;
		float k = 0.0f;
		// for(float a = 0; a < 16; a++)
		float a = 0.0f;
		while (frame.turn () && (a < 16.0f))
		{
			// vector dir = '0 0 0';
			glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
			// dir_x = cos(a * (3.14159265 / 8));
			dir.x = qbi::cos (a * 0.392699093f);
			// dir_y = sin(a * (3.14159265 / 8));
			dir.y = qbi::sin (a * 0.392699093f);
			// vector end = axis + '0 0 1' * z;
			glm::vec3 end = axis + (glm::vec3 (0.0f, 0.0f, 1.0f) * z);
			// vector start = end + dir * (96 * cos(xTilt * (3.14159265 / 180))) + '0 0 96' * sin(xTilt * (3.14159265 / 180));
			glm::vec3 start = (end + (dir * (96.0f * qbi::cos (xTilt * 0.0174532924f)))) +
			                  (glm::vec3 (0.0f, 0.0f, 96.0f) * qbi::sin (xTilt * 0.0174532924f));
			// float t = hitmodel_segment(m, start, end, 3, HITCLASS_MELEE);
			float t = bi::hitmodel_segment (m, start, end, 3.0f, qk::HITCLASS_MELEE);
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
				if (qc::VR_Decap_OnMeleeHead (m, start + ((end - start) * t), end - start) != 0.0f)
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
	float t0 = qbi::cvar_hget (G->cvarh_vr_decap_head_size);
	bi::bprint (bi::sprintf (qstr::decapsweep_s_head_g_up_size,
	                         E (m)->classname.bits (),
	                         up,
	                         t0,
	                         qbi::cvar_hget (G->cvarh_vr_decap_neck),
	                         xTilt,
	                         row));
	// bprint(sprintf("decapsweep: %s: %g of %g contacts on the zone\n", m.classname, on, contacts));
	bi::bprint (bi::sprintf (qstr::decapsweep_s_g_of_g_contacts, E (m)->classname.bits (), on, contacts));
	// };
}

// vr_decap.qc:1427
void VR_Decap_DebugFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Decap_DebugFrame);
	float t90;
	// float mode = cvar_hget(cvarh_vr_debug_hitzones);
	float mode = qbi::cvar_hget (G->cvarh_vr_debug_hitzones);
	// if(!mode)
	if (!QI (mode))
	{
		// return;
		return;
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		// float client = (e.flags & FL_CLIENT) && e.health > 0 && e.deadflag == DEAD_NO;
		float client = (float)((int)E (e)->flags & (int)qk::FL_CLIENT) && (E (e)->health > 0.0f) &&
		               (E (e)->deadflag == qk::DEAD_NO);
		// if(!((e.flags & FL_MONSTER) || client) || e.vr_gib)
		if ((!((float)((int)E (e)->flags & (int)qk::FL_MONSTER) || client)) || E (e)->vr_gib)
		{
			// continue;
			// float precise = hitmodel_target(e);
		}
		else
		{
			float precise = bi::hitmodel_target (Ent (e));
			// if(mode != 2 && PositionalHead(e))
			if (mode != 2.0f && qc::PositionalHead (Ent (e)))
			{
				// float w = e.maxs_x - e.mins_x;
				float w = E (e)->maxs.x - E (e)->mins.x;
				// float side = w * 0.35;
				float side = w * 0.349999994f;
				// float out = w * 0.75;
				float out = w * 0.75f;
				// vector lo = '0 0 0';
				glm::vec3 lo = glm::vec3 (0.0f, 0.0f, 0.0f);
				// vector hi = '0 0 0';
				glm::vec3 hi = glm::vec3 (0.0f, 0.0f, 0.0f);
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
				glm::vec3 c = ((glm::vec3 (1.0f, 0.0f, 0.0f) * G->xHeadForward) +
				               (glm::vec3 (0.0f, 1.0f, 0.0f) * G->xHeadLeft)) +
				              (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
				// debughitzone(e, 1, c, c, xHeadRadius + (precise ? VR_HEAD_MARGIN : 0));
				bi::debughitzone (Ent (e), 1.0f, c, c, G->xHeadRadius + (precise != 0.0f ? qk::VR_HEAD_MARGIN : 0.0f));
			}
			// if(mode >= 2 && !client && e.health > 0 && VR_Decap_Judged(e) && VR_Decap_HeadZone(e))
			float t7 = !client;
			float t0 = ((mode >= 2.0f) && t7 && (E (e)->health > 0.0f)) && qc::VR_Decap_Judged (Ent (e));
			if (QI (t0))
			{
				t90 = qc::VR_Decap_HeadZone (Ent (e));
			}
			if (t0 && t90)
			{
				// vector top = '1 0 0' * xHeadForward + '0 1 0' * xHeadLeft + '0 0 1' * xHeadUp;
				glm::vec3 v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * G->xHeadForward) +
				               (glm::vec3 (0.0f, 1.0f, 0.0f) * G->xHeadLeft);
				glm::vec3 top = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
				// if(mode == 2)
				if (mode == 2.0f)
				{
					// debughitzone(e, 1, top, top, xHeadRadius + (precise ? VR_HEAD_MARGIN : 0));
					bi::debughitzone (Ent (e), 1.0f, top, top, G->xHeadRadius + (precise != 0.0f ? qk::VR_HEAD_MARGIN : 0.0f));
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
#endif
} // namespace qct
