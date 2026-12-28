// vr_beastarmour_test.cpp -- the game code of QuakeC's vr_beastarmour_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_beastarmour_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS
	#include "../vr/vr_view_probes.hpp"

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int think = 44;
constexpr int vr_ar_type = 986;
constexpr int flags = 76;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int scale = 1948;
constexpr int vr_ar_mask = 987;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BAT_Ent = 4072;
constexpr int VR_BAT_Spawn = 4073;
constexpr int VR_BAT_SpawnOwn = 4074;
constexpr int VR_BAT_Hit = 4075;
constexpr int VR_BAT_Slots = 4076;
constexpr int VR_BAT_Group = 4077;
constexpr int VR_BAT_CuirassWorn = 4078;
constexpr int VR_BAT_PairB = 4079;
constexpr int VR_BAT_Frames = 4080;
constexpr int VR_BAT_SizeSpread = 4081;
constexpr int VR_BAT_FrameA = 4082;
constexpr int VR_BAT_FrameB = 4083;
constexpr int VR_BAT_Count = 4084;
constexpr int VR_BAT_LimbAt = 4085;
constexpr int VR_BAT_RecordA = 4086;
constexpr int VR_BAT_BreakPart = 4087;
constexpr int VR_BAT_PartsAlone = 4088;
constexpr int VR_BAT_TailCutPrepare = 4089;
constexpr int VR_BAT_TailCut = 4090;
constexpr int VR_DLT_Name = 4092;
constexpr int VR_DLT_Spawn = 4093;
constexpr int VR_DLT_Move = 4094;
constexpr int VR_DLT_Frame = 4095;
constexpr int VR_ARC_Alive = 4096;
constexpr int VR_ARC_Shots = 4097;
constexpr int VR_ARC_Frame = 4098;
constexpr int VR_TTK_Name = 4099;
constexpr int VR_TTK_Weapon = 4100;
constexpr int VR_TTK_Refire = 4101;
constexpr int VR_TTK_State = 4102;
constexpr int VR_TTK_Type = 4103;
constexpr int VR_TTK_Mask = 4104;
constexpr int VR_TTK_Spawn = 4105;
constexpr int VR_TTK_Hold = 4106;
constexpr int VR_TTK_Fire = 4107;
constexpr int VR_TTK_Report = 4108;
constexpr int VR_TTK_Frame = 4109;
constexpr int VR_BMP_Pieces = 4110;
constexpr int VR_BMP_Say = 4111;
constexpr int VR_BMP_Kill = 4112;
constexpr int VR_BMP_Frame = 4113;
constexpr int SUB_Null = 879;
constexpr int dog_run1 = 5035;
constexpr int dog_leap1 = 5055;
constexpr int dog_painb1 = 5070;
constexpr int ogre_run1 = 5635;
constexpr int ogre_swing1 = 5643;
constexpr int sham_run1 = 5916;
constexpr int wiz_run1 = 6211;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm armour_ttk_test {59007}; // "armour ttk test"
constexpr game::StrImm armourcost {58990}; // "armourcost"
constexpr game::StrImm bare {58999}; // "bare"
constexpr game::StrImm beastarmour_test {58936}; // "beastarmour test"
constexpr game::StrImm beastmp_s_mask_g_pieces_g {59010}; // "beastmp: %s mask %g pieces %g wear %g/%g debris %g health..."
constexpr game::StrImm doglerp_test {58975}; // "doglerp test"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_part_drawn_g_entities_g {58955}; // "every part drawn: %g entities, %g pieces and %g parts"
constexpr game::StrImm every_piece_drawn_g_of_g {58951}; // "every piece drawn: %g of %g"
constexpr game::StrImm fiend {58997}; // "fiend"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm hard {59001}; // "Hard"
constexpr game::StrImm knight {55675}; // "knight"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_25 {58972}; // "0.25"
constexpr game::StrImm n0_25x {58981}; // "0.25x"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n10 {58874}; // "10"
constexpr game::StrImm n1x {58982}; // "1x"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm nailgun {58998}; // "nailgun"
constexpr game::StrImm nightmare {59002}; // "Nightmare"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm normal {59000}; // "Normal"
constexpr game::StrImm not_smooth {58985}; // "not smooth"
constexpr game::StrImm ogre {55674}; // "ogre"
constexpr game::StrImm ogre_chainsaw {58970}; // "ogre chainsaw"
constexpr game::StrImm ogre_running {58969}; // "ogre running"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm rottweiler {58995}; // "rottweiler"
constexpr game::StrImm rottweiler_leap {58965}; // "rottweiler leap"
constexpr game::StrImm rottweiler_roll_shoved {58967}; // "rottweiler roll (shoved)"
constexpr game::StrImm rottweiler_run {58966}; // "rottweiler run"
constexpr game::StrImm s_10_on_the_cuirass_takes {58959}; // "%s: 10 on the cuirass takes %g (bare %g)"
constexpr game::StrImm s_a_full_set_is_its {58942}; // "%s: a full set is its own pieces (%g), the cuirass's pool %g"
constexpr game::StrImm s_a_limb_s_piece_follows {58956}; // "%s: a limb's piece follows frame %g -> %g (moved %g)"
constexpr game::StrImm s_a_shot_at_piece_g {58958}; // "%s: a shot at piece %g meets %g, its point %g"
constexpr game::StrImm s_at_s_drawn_smoothly_the {58984}; // "%s at %s: drawn smoothly, the armour in step (%s)"
constexpr game::StrImm s_at_s_shots_at_the {58988}; // "%s at %s: shots at the drawn pieces' middles strike them ..."
constexpr game::StrImm s_dead_health_g_keeps_its {58962}; // "%s: dead (health %g), keeps its pieces %g, its cuirass on..."
constexpr game::StrImm s_g_g_s_gx {59005}; // "; %s %g (%g s, %gx)"
constexpr game::StrImm s_its_cuirass_s_model_s {58943}; // "%s: its cuirass's model %s"
constexpr game::StrImm s_its_pieces_keep_their_size {58946}; // "%s: its pieces keep their size through all %g frames (str..."
constexpr game::StrImm s_off_the_ground_in_it {58979}; // "%s: off the ground in it"
constexpr game::StrImm s_on_s_armoured_bare_g {59006}; // "%s on %s: armoured / bare %g, the humanoids' %g (%g of it)"
constexpr game::StrImm s_part_g_alone_broke_a {58930}; // "%s: part %g alone broke (a shot met %g; pieces left %g, t..."
constexpr game::StrImm s_part_g_with_slot_g {58929}; // "%s: part %g (with slot %g, %g pieces: 1) worn, its pool %..."
constexpr game::StrImm s_s_s_not_killed_after {59009}; // "%s, %s, %s: not killed after %g shots (took %g of %g; tim..."
constexpr game::StrImm s_slots_g_g_cuirass_group {58940}; // "%s: slots %g (%g), cuirass group %g (%g)"
constexpr game::StrImm s_the_client_heard_pieces_g {58947}; // "%s: the client heard pieces %g (%g)"
constexpr game::StrImm s_the_cuirass_alone_gives_its {58941}; // "%s: the cuirass alone gives its group (%g)"
constexpr game::StrImm s_the_helmet_broke_pieces_g {58960}; // "%s: the helmet broke (pieces %g, debris %g, took %g)"
constexpr game::StrImm s_timed_out_in_state_g {58976}; // "%s: timed out in state %g"
constexpr game::StrImm s_two_pieces_on_its_chest {58957}; // "%s: two pieces on its chest keep their distance (%g -> %g)"
constexpr game::StrImm scrag {58996}; // "scrag"
constexpr game::StrImm scrag_flying {58968}; // "scrag flying"
constexpr game::StrImm scrag_tail3_broke_first_met_g {58933}; // "scrag: tail3 broke first (met %g, debris %g, tail left %g..."
constexpr game::StrImm scrag_the_cut_at_joint_g {58934}; // "scrag: the cut at joint %g (cut %g; takes %g of the 4 seg..."
constexpr game::StrImm shambler_running {58971}; // "shambler running"
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm smooth {58987}; // "smooth"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm struck {58187}; // "struck"
constexpr game::StrImm super_shotgun {58865}; // "super shotgun"
constexpr game::StrImm ten_armoured_ogres_alive_through_g {58994}; // "ten armoured ogres alive through %g frames (%g)"
constexpr game::StrImm the_corpses_and_the_living_s {58964}; // "the corpses' and the living's pieces drawn: %g"
constexpr game::StrImm the_corpses_pieces_keep_their_size {58963}; // "the corpses' pieces keep their size through the fall and ..."
constexpr game::StrImm the_skill_s_roll_dresses_a {58961}; // "the skill's roll dresses a spawned ogre (type %g, pieces %g)"
constexpr game::StrImm timed_out_in_state_g {58939}; // "timed out in state %g"
constexpr game::StrImm too_few_frames {58986}; // "too few frames"
constexpr game::StrImm too_few_struck {58989}; // "too few struck"
constexpr game::StrImm ttk_s_s_bare_g_shots {59004}; // "ttk: %s, %s: bare %g shots (%g s)"
constexpr game::StrImm vr_agarmor_rule {51196}; // "vr_agarmor_rule"
constexpr game::StrImm vr_agarmor_skill3 {51206}; // "vr_agarmor_skill3"
constexpr game::StrImm vr_agarmor_skill3_pieces {51207}; // "vr_agarmor_skill3_pieces"
constexpr game::StrImm vr_anim_smooth_info_nl {58991}; // "vr_anim_smooth_info\n"
constexpr game::StrImm vr_drawnhits_check_0_s_at {58983}; // "vr_drawnhits_check 0 \"%s at %s\"\n"
constexpr game::StrImm vr_drawnhits_check_0_timedout_nl {58978}; // "vr_drawnhits_check 0 timedout\n"
constexpr game::StrImm vr_drawnhits_check_s_nl {58974}; // "vr_drawnhits_check %s\n"
constexpr game::StrImm vr_drawnlerp_watch_0_s_at {58980}; // "vr_drawnlerp_watch 0 \"%s at %s\"\n"
constexpr game::StrImm vr_drawnlerp_watch_0_timedout_nl {58977}; // "vr_drawnlerp_watch 0 timedout\n"
constexpr game::StrImm vr_drawnlerp_watch_s_nl {58973}; // "vr_drawnlerp_watch %s\n"
constexpr game::StrImm vr_hitmodel_stats_nl {58993}; // "vr_hitmodel_stats\n"
constexpr game::StrImm vr_hitmodel_stats_reset_nl {58992}; // "vr_hitmodel_stats reset\n"
constexpr game::StrImm vr_knockdown_chance {52554}; // "vr_knockdown_chance"
constexpr game::StrImm vr_timescale {53366}; // "vr_timescale"
constexpr game::StrImm vr_timescale_ramp {53367}; // "vr_timescale_ramp"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_beastarmour_test.qc:37
Ent VR_BAT_Ent (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_Ent);
	if (i == 0.0f)
	{
		return G->vr_bat_e0;
	}
	if (i == 1.0f)
	{
		return G->vr_bat_e1;
	}
	if (i == 2.0f)
	{
		return G->vr_bat_e2;
	}
	return G->vr_bat_e3;
}

// vr_beastarmour_test.qc:48
Ent VR_BAT_Spawn (Ent p, float kind, float side, float ahead, float turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_Spawn);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self,
	               ((E (p)->origin + (G->v_forward * ahead)) + (G->v_right * side)) +
	                   (kind == 2.0f ? glm::vec3 (0.0f, 0.0f, 24.0f) : glm::vec3 (0.0f, 0.0f, 8.0f)));
	float t0 = bi::vectoyaw (E (p)->origin - E (G->self)->origin) + turn;
	QSETF (G->self, fld::angles_y, 278028, t0);
	switch (qcpp_case (kind))
	{
		case 0:
			game::self ().set (&qfields::classname, qstr::monster_dog);
			qc::monster_dog (game::self ());
			break;
		case 1:
			game::self ().set (&qfields::classname, qstr::monster_ogre);
			qc::VR_AGR_StockOgre (game::self ());
			break;
		case 2:
			game::self ().set (&qfields::classname, qstr::monster_wizard);
			qc::monster_wizard (game::self ());
			// (no armour: the drawn-shape check's)
			break;
		case 4:
			game::self ().set (&qfields::classname, qstr::monster_shambler);
			qc::monster_shambler (game::self ());
			break;
		default:
			game::self ().set (&qfields::classname, qstr::monster_demon1);
			qc::monster_demon1 (game::self ());
			break;
	}
	int g_ = G->self.ofs ();
	G->self = Ent (oself);
	G->vr_bat_spawn_health = E (g_)->health;
	Ent (g_).set (&qfields::health, 1000.0f);
	return Ent (g_);
}

// vr_beastarmour_test.qc:68
Ent VR_BAT_SpawnOwn (Ent p, float kind, float side, float ahead, float turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_SpawnOwn);
	int g_ = qc::VR_BAT_Spawn (p, kind, side, ahead, turn).ofs ();
	Ent (g_).set (&qfields::health, G->vr_bat_spawn_health);
	return Ent (g_);
}

// vr_beastarmour_test.qc:76
float VR_BAT_Hit (Ent g_, glm::vec3 at, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_Hit);
	float h0 = E (g_)->health;
	qc::VR_Hit_SetZone (g_, 0.0f, at);
	qc::T_Damage (g_, G->world, G->world, d);
	return h0 - E (g_)->health;
}

// vr_beastarmour_test.qc:86
float VR_BAT_Slots (float kind)
{
	const FnFrame frame (fnum::VR_BAT_Slots);
	float ternary, ternary_77501, ternary_77502;
	// float(float kind) VR_BAT_Slots = { return kind == 0 ? 975 : kind == 1 ? 4095 : kind == 2 ? 32575 : 1023; };
	if (kind == 0.0f)
	{
		ternary = 975.0f;
		return ternary;
	}
	if (kind == 1.0f)
	{
		ternary_77501 = 4095.0f;
	}
	else
	{
		if (kind == 2.0f)
		{
			ternary_77502 = 32575.0f;
		}
		else
		{
			ternary_77502 = 1023.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:87
float VR_BAT_Group (float kind)
{
	const FnFrame frame (fnum::VR_BAT_Group);
	float ternary;
	// float(float kind) VR_BAT_Group = { return kind == 0 ? 257 : 769; };
	if (kind == 0.0f)
	{
		ternary = 257.0f;
		return ternary;
	}
	ternary = 769.0f;
	return ternary;
}

// vr_beastarmour_test.qc:88
float VR_BAT_CuirassWorn (float kind)
{
	const FnFrame frame (fnum::VR_BAT_CuirassWorn);
	float ternary;
	// float(float kind) VR_BAT_CuirassWorn = { return kind == 2 ? 32513 : VR_BAT_Group(kind); };
	if (kind == 2.0f)
	{
		ternary = 32513.0f;
		return ternary;
	}
	ternary = qc::VR_BAT_Group (kind);
	return ternary;
}

// vr_beastarmour_test.qc:90
float VR_BAT_PairB (float kind)
{
	const FnFrame frame (fnum::VR_BAT_PairB);
	float ternary;
	// float(float kind) VR_BAT_PairB = { return kind == 1 ? 8 : 9; };
	if (kind == 1.0f)
	{
		ternary = 8.0f;
		return ternary;
	}
	ternary = 9.0f;
	return ternary;
}

// vr_beastarmour_test.qc:92
float VR_BAT_Frames (float kind)
{
	const FnFrame frame (fnum::VR_BAT_Frames);
	float ternary, ternary_77501, ternary_77502;
	// float(float kind) VR_BAT_Frames = { return kind == 0 ? 86 : kind == 1 ? 149 : kind == 2 ? 55 : 69; };
	if (kind == 0.0f)
	{
		ternary = 86.0f;
		return ternary;
	}
	if (kind == 1.0f)
	{
		ternary_77501 = 149.0f;
	}
	else
	{
		if (kind == 2.0f)
		{
			ternary_77502 = 55.0f;
		}
		else
		{
			ternary_77502 = 69.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:96
float VR_BAT_SizeSpread (float i, float first)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_SizeSpread);
	float ternary;
	int e = qc::VR_BAT_Ent (i).ofs ();
	float worst = 0.0f;
	float k = 0.0f;
	while (frame.turn () && (k < qk::VR_AR_PIECES))
	{
		if (!QI (qc::VR_AgArmor_On (Ent (e), k)))
		{
		}
		else
		{
			glm::vec3 size = bi::limbpiece (Ent (e), k, 18.0f);
			float sz = size.y;
			if (first != 0.0f)
			{
				game::ref (G->vr_bat_size0, (i * 10.0f) + k) = sz;
			}
			float s0 = game::at (G->vr_bat_size0, (i * 10.0f) + k);
			if (s0 > 0.0f)
			{
				ternary = qbi::fabs (sz - s0) / s0;
			}
			else
			{
				ternary = 1.0f;
			}
			worst = qbi::max_ (worst, ternary);
		}
		k = k + 1.0f;
	}
	return worst;
}

// vr_beastarmour_test.qc:112
float VR_BAT_FrameA (float kind)
{
	const FnFrame frame (fnum::VR_BAT_FrameA);
	float ternary;
	// float(float kind) VR_BAT_FrameA = { return kind == 0 ? 69 : 0; };
	if (kind == 0.0f)
	{
		ternary = 69.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_beastarmour_test.qc:114
float VR_BAT_FrameB (float kind)
{
	const FnFrame frame (fnum::VR_BAT_FrameB);
	float ternary, ternary_77501, ternary_77502;
	// float(float kind) VR_BAT_FrameB = { return kind == 0 ? 48 : kind == 1 ? 28 : kind == 2 ? 31 : 54; };
	if (kind == 0.0f)
	{
		ternary = 48.0f;
		return ternary;
	}
	if (kind == 1.0f)
	{
		ternary_77501 = 28.0f;
	}
	else
	{
		if (kind == 2.0f)
		{
			ternary_77502 = 31.0f;
		}
		else
		{
			ternary_77502 = 54.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:117
float VR_BAT_Count (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_Count);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_PIECES))
	{
		float t0 = E (e)->vr_ar_mask;
		n = n + (((float)((int)t0 & (int)qc::VR_AgArmor_Bit (i))) != 0.0f);
		i = i + 1.0f;
	}
	return n;
}

// vr_beastarmour_test.qc:129
glm::vec3 VR_BAT_LimbAt (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_LimbAt);
	float i = 2.0f;
	while (frame.turn () && (i < 8.0f))
	{
		if (qc::VR_AgArmor_On (e, i) != 0.0f)
		{
			bi::limbpiece (e, i, 10.0f);
			return QV (OFS_RETURN) - E (e)->origin;
		}
		i = i + 1.0f;
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_beastarmour_test.qc:139
void VR_BAT_RecordA (float i, Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_RecordA);
	glm::vec3 at = qc::VR_BAT_LimbAt (e);
	glm::vec3 v0 = bi::limbpiece (e, 0.0f, 10.0f);
	float gap = qbi::vlen (v0 - bi::limbpiece (e, qc::VR_BAT_PairB (kind), 10.0f));
	if (i == 0.0f)
	{
		G->vr_bat_was0 = at;
		G->vr_bat_gap0 = gap;
		return;
	}
	if (i == 1.0f)
	{
		G->vr_bat_was1 = at;
		G->vr_bat_gap1 = gap;
		return;
	}
	if (i == 2.0f)
	{
		G->vr_bat_was2 = at;
		G->vr_bat_gap2 = gap;
		return;
	}
	G->vr_bat_was3 = at;
	G->vr_bat_gap3 = gap;
}

// vr_beastarmour_test.qc:155
float VR_BAT_BreakPart (Ent e, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_BreakPart);
	glm::vec3 ternary, ternary_77512, ternary_77515;
	glm::vec3 at = bi::limbpiece (e, b, 10.0f);
	glm::vec3 out = qbi::normalize (at - ((E (e)->absmin + E (e)->absmax) * 0.5f));
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (e)->angles.y);
	float met = bi::ragdollbone (e, at, qk::QVR_ARMOR_SHOT, glm::vec3 (0.0f, 0.0f, 0.0f) - out);
	float k = 0.0f;
	while (frame.turn () && (k < 4.0f) && (met != b))
	{
		if (k == 0.0f)
		{
			ternary = G->v_right;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77512 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right;
			}
			else
			{
				if (k == 2.0f)
				{
					ternary_77515 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward;
				}
				else
				{
					ternary_77515 = glm::vec3 (0.0f, 0.0f, -1.0f);
				}
				ternary_77512 = ternary_77515;
			}
			ternary = ternary_77512;
		}
		out = ternary;
		met = bi::ragdollbone (e, at, qk::QVR_ARMOR_SHOT, glm::vec3 (0.0f, 0.0f, 0.0f) - out);
		k = k + 1.0f;
	}
	float made = G->vr_ar_debris_made;
	qc::VR_AgArmor_Shot (e, at, glm::vec3 (0.0f, 0.0f, 0.0f) - out);
	G->vr_bat_took = qc::VR_BAT_Hit (e, at, 400.0f);
	G->vr_bat_debris = G->vr_ar_debris_made - made;
	e.set (&qfields::health, 1000.0f);
	return met;
}

// vr_beastarmour_test.qc:175
void VR_BAT_PartsAlone (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_PartsAlone);
	float t1 = F (77519); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	float slots = bi::ragdollbone (e, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST);
	float b = qk::VR_AR_PIECES;
	while (frame.turn () && (b < qk::VR_AR_SLOTS))
	{
		if (!((float)((int)slots & (int)qc::VR_AgArmor_Bit (b))))
		{
		}
		else
		{
			qc::VR_AgArmor_Give (e, 2.0f, 1023.0f);
			v0.x = 4.0f;
			v0.y = b;
			v0.z = 0.0f;
			float owner = bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST);
			v0.x = 3.0f;
			v0.y = b;
			v0.z = 0.0f;
			float pieces = bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST);
			float split = qc::VR_AgArmor_FullOf (e, owner);
			float j = qk::VR_AR_PIECES;
			while (frame.turn () && (j < qk::VR_AR_SLOTS))
			{
				t0 = (float)((int)slots & (int)qc::VR_AgArmor_Bit (j));
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					v0.x = 4.0f;
					v0.y = j;
					v0.z = 0.0f;
					t1 = bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST) == owner;
				}
				float partOf = t0 && t1;
				split = split + (partOf != 0.0f ? qc::VR_AgArmor_FullOf (e, j) : 0.0f);
				j = j + 1.0f;
			}
			t0 = qc::VR_AgArmor_Full (2.0f, owner);
			float whole = qbi::rint (t0 * qc::VR_AgArmor_PoolScale (e));
			t0 = (owner >= 0.0f) && qc::VR_AgArmor_On (e, b);
			if (QI (t0))
			{
				t1 = QCPP_LOADF (e, game::at (G->vr_ar_hp, b));
				t1 = t1 == qc::VR_AgArmor_FullOf (e, b);
			}
			t0 = (t0 && t1) && qbi::fabs (split - whole) <= 2.0f && float (pieces == 1.0f);
			I (OFS_RETURN) = game::at (G->vr_ar_hp, b);
			bi::sprintf (qstr::s_part_g_with_slot_g,
			             E (e)->classname.bits (),
			             b,
			             owner,
			             pieces,
			             QCPP_LOADF (e, I (OFS_RETURN)),
			             split,
			             whole);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			float mask0 = E (e)->vr_ar_mask;
			float met = qc::VR_BAT_BreakPart (e, b);
			float others = mask0 - qc::VR_AgArmor_Bit (b);
			t0 = met == b && E (e)->vr_ar_mask == others && (G->vr_bat_took == 0.0f);
			t1 = G->vr_bat_debris == pieces;
			t0 = t0 && t1;
			bi::sprintf (qstr::s_part_g_alone_broke_a,
			             E (e)->classname.bits (),
			             b,
			             met,
			             E (e)->vr_ar_mask,
			             G->vr_bat_took,
			             G->vr_bat_debris,
			             pieces);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		b = b + 1.0f;
	}
	if (kind == 2.0f)
	{
		qc::VR_AgArmor_Give (e, 2.0f, 1023.0f);
		float tail = 30720.0f;
		float m13 = qc::VR_BAT_BreakPart (e, 13.0f);
		float d13 = G->vr_bat_debris;
		float left13 = (float)((int)E (e)->vr_ar_mask & (int)tail);
		float m11 = qc::VR_BAT_BreakPart (e, 11.0f);
		t0 = ((m13 == 13.0f) && (d13 == 1.0f)) && left13 == (tail - 8192.0f) && (m11 == 11.0f);
		t1 = G->vr_bat_debris == 1.0f;
		t0 = ((t0 && t1 && ((float)((int)E (e)->vr_ar_mask & (int)tail) == 20480.0f)) && qc::VR_AgArmor_On (e, 8.0f)) &&
		     qc::VR_AgArmor_On (e, 10.0f);
		bi::sprintf (qstr::scrag_tail3_broke_first_met_g,
		             m13,
		             d13,
		             left13,
		             m11,
		             G->vr_bat_debris,
		             (float)((int)E (e)->vr_ar_mask & (int)tail));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	qc::VR_AgArmor_Give (e, 2.0f, 1023.0f);
}

// vr_beastarmour_test.qc:228
void VR_BAT_TailCutPrepare ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_TailCutPrepare);
	int e = G->vr_bat_cut.ofs ();
	qc::VR_AgArmor_Give (Ent (e), 2.0f, 1023.0f);
	Ent (e).set (&qfields::health, 2.0f);
	Ent (e).set (&qfields::think, game::Fn (fnum::SUB_Null));
	float type4 = E (e)->vr_ar_type;
	// (the killing blow past its plates)
	Ent (e).set (&qfields::vr_ar_type, 0.0f);
	qc::T_Damage (Ent (e), G->world, G->world, 5.0f);
	Ent (e).set (&qfields::vr_ar_type, type4);
}

// vr_beastarmour_test.qc:239
void VR_BAT_TailCut (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_TailCut);
	float b, t0;
	int e = G->vr_bat_cut.ofs ();
	G->vr_bat_cut = G->world;
	float limbs = bi::ragdolllimbs (Ent (e), 0.0f);
	float joint = -1.0f;
	float most = 0.0f;
	float j = 0.0f;
	while (frame.turn () && (j < 24.0f))
	{
		if (!((float)((int)limbs & (int)qc::VR_AgArmor_Bit (j))))
		{
		}
		else
		{
			float takes = bi::ragdolllimbs (Ent (e), 4.0f, j);
			float n = 0.0f;
			b = 11.0f;
			while (frame.turn () && (b < 15.0f))
			{
				n = n +
				    (((float)((int)bi::ragdollbone (Ent (e), glm::vec3 (1.0f, 0.0f, 0.0f) * b, qk::QVR_ARMOR_PIECE_BONES) &
				              (int)takes)) != 0.0f);
				b = b + 1.0f;
			}
			joint = n > most ? j : joint;
			most = qbi::max_ (most, n);
		}
		j = j + 1.0f;
	}
	qc::VR_AgArmor_Break (Ent (e), 14.0f);
	float on = 0.0f;
	float cutBits = 0.0f;
	float takes2 = joint >= 0.0f ? bi::ragdolllimbs (Ent (e), 4.0f, joint) : 0.0f;
	b = 11.0f;
	while (frame.turn () && (b < 15.0f))
	{
		t0 = qc::VR_AgArmor_On (Ent (e), b);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)bi::ragdollbone (Ent (e), glm::vec3 (1.0f, 0.0f, 0.0f) * b, qk::QVR_ARMOR_PIECE_BONES) &
			             (int)takes2);
		}
		float hit = t0 && t1;
		on = on + hit;
		cutBits = cutBits + (hit != 0.0f ? qc::VR_AgArmor_Bit (b) : 0.0f);
		b = b + 1.0f;
	}
	float mask0 = E (e)->vr_ar_mask;
	float made = G->vr_ar_debris_made;
	t0 = joint >= 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Limb_Cut (Ent (e),
		                                  p,
		                                  qbi::normalize (E (e)->origin - E (p)->origin) * 200.0f,
		                                  qk::QVR_DECAP_SWING,
		                                  joint,
		                                  0.0f);
	}
	float cut = t0 && F (OFS_RETURN);
	t0 = ((cut && (most == 4.0f)) && (on == 3.0f) && ((G->vr_ar_debris_made - made) == on)) &&
	     E (e)->vr_ar_mask == (mask0 - cutBits);
	bi::sprintf (qstr::scrag_the_cut_at_joint_g, joint, cut, most, G->vr_ar_debris_made - made, on, mask0, E (e)->vr_ar_mask);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (e));
}

// vr_beastarmour_test.qc:280
void VR_BAT_Frame (float req)
{
	QCPP_ENTERF (4091);
	float i, ternary, ternary_77504, tier, ternary_77506, sl, gr, sp, ternary_77511, ternary_77515, want, heard, drawn,
	    parts, ents, gap0, ternary_77534, ternary_77535, ternary_77536, moved, gap, k, met, turn, ternary_77548, near_,
	    d, type, mask, bare, made, s0, s1, sk, type4, drawn4, t0;
	int p, e, m, t1;
	glm::vec3 sc, was, ternary_77524, ternary_77527, ternary_77530, at, out, pc, died, ternary_77565, pc4, v0;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (req >= 16.0f)
	{
		QSETF (p, fld::flags, 278707, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		if (req == 16.0f)
		{
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_BAT_SpawnOwn (Ent (p), 0.0f, -84.0f, 150.0f, 0.0f).bits ())), 1.0f, 1023.0f);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_BAT_SpawnOwn (Ent (p), 1.0f, -28.0f, 170.0f, 0.0f).bits ())), 2.0f, 1023.0f);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_BAT_SpawnOwn (Ent (p), 2.0f, 28.0f, 150.0f, 0.0f).bits ())), 3.0f, 1023.0f);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_BAT_SpawnOwn (Ent (p), 3.0f, 84.0f, 170.0f, 0.0f).bits ())), 2.0f, 1023.0f);
			QCPP_LEAVE ();
			return;
		}
		if (G->vr_bat_render)
		{
			// (the one before: one at a time, for a row of renders)
			bi::remove (G->vr_bat_render);
		}
		t0 = req - 17.0f;
		if (req == 19.0f)
		{
			ternary = 100.0f;
		}
		else
		{
			if (req == 18.0f)
			{
				ternary_77504 = 150.0f;
			}
			else
			{
				ternary_77504 = 130.0f;
			}
			ternary = ternary_77504;
		}
		G->vr_bat_render = qc::VR_BAT_SpawnOwn (Ent (p), t0, 0.0f, ternary, 35.0f);
		// (temp1 1-3: that tier, else yellow)
		tier = qbi::cvar_hget (G->cvarh_temp1);
		if ((tier >= 1.0f) && (tier <= 3.0f))
		{
			ternary_77506 = tier;
		}
		else
		{
			ternary_77506 = 2.0f;
		}
		qc::VR_AgArmor_Give (G->vr_bat_render, ternary_77506, 1023.0f);
		QCPP_LEAVE ();
		return;
	}
	if (req == 15.0f)
	{
		qc::VR_Test_BeginFlags (qstr::beastarmour_test, qk::VR_TEST_LOUD);
		G->vr_bat_busy = 1.0f;
		G->vr_bat_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
		G->vr_bat_spreadd = 0.0f;
		QSETF (p, fld::flags, 278800, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_bat_e0 = qc::VR_BAT_Spawn (Ent (p), 0.0f, -96.0f, 170.0f, 0.0f);
		G->vr_bat_e1 = qc::VR_BAT_Spawn (Ent (p), 1.0f, -32.0f, 190.0f, 0.0f);
		G->vr_bat_e2 = qc::VR_BAT_Spawn (Ent (p), 2.0f, 32.0f, 170.0f, 0.0f);
		G->vr_bat_e3 = qc::VR_BAT_Spawn (Ent (p), 3.0f, 96.0f, 190.0f, 0.0f);
		// (scragtail's tail cut: bare until then, settled with the others)
		G->vr_bat_cut = qc::VR_BAT_Spawn (Ent (p), 2.0f, 0.0f, 100.0f, 0.0f);
		G->vr_bat_state = 1.0f;
		// (their start_go: up to half a second's spread)
		G->vr_bat_wait = G->time + 0.800000012f;
		G->vr_bat_until = G->time + 20.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->time > G->vr_bat_until)
	{
		bi::sprintf (qstr::timed_out_in_state_g, G->vr_bat_state);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		G->vr_bat_state = 9.0f;
	}
	if (G->vr_bat_state == 4.0f)
	{
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 2.0f))
				break;
			F (OFS_RETURN) = qc::VR_BAT_SizeSpread (i, 0.0f);
			G->vr_bat_spreadd = qbi::max_ (G->vr_bat_spreadd, F (OFS_RETURN));
			i = i + 1.0f;
		}
	}
	t1 = QI (G->vr_bat_state != 9.0f);
	if ((G->time < G->vr_bat_wait) && QF (t1))
	{
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_bat_state == 1.0f)
	{
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 4.0f))
				break;
			e = qc::VR_BAT_Ent (i).ofs ();
			sl = bi::ragdollbone (Ent (e), glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST);
			gr = bi::ragdollbone (Ent (e), glm::vec3 (1.0f, 0.0f, 0.0f), qk::QVR_ARMOR_BEAST);
			t0 = sl == qc::VR_BAT_Slots (i);
			if (QI (t0))
			{
				t1 = QI (gr == qc::VR_BAT_Group (i));
			}
			t0 = t0 && QF (t1);
			F (OFS_RETURN) = qc::VR_BAT_Slots (i);
			t1 = QI (F (OFS_RETURN));
			F (OFS_RETURN) = qc::VR_BAT_Group (i);
			bi::sprintf (qstr::s_slots_g_g_cuirass_group, E (e)->classname.bits (), sl, t1, gr, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_AgArmor_Give (Ent (e), 2.0f, 1.0f);
			t0 = E (e)->vr_ar_mask;
			t0 = t0 == qc::VR_BAT_CuirassWorn (i);
			bi::sprintf (qstr::s_the_cuirass_alone_gives_its, E (e)->classname.bits (), E (e)->vr_ar_mask);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_AgArmor_Give (Ent (e), 2.0f, 1023.0f);
			t0 = E (e)->vr_ar_mask;
			t0 = t0 == qc::VR_BAT_Slots (i);
			if (QI (t0))
			{
				t1 = QI (E (e)->vr_ar_hp_0_);
				t1 = QI (QF (t1) == qc::VR_AgArmor_FullOf (Ent (e), 0.0f));
			}
			t0 = t0 && QF (t1);
			bi::sprintf (qstr::s_a_full_set_is_its, E (e)->classname.bits (), E (e)->vr_ar_mask, E (e)->vr_ar_hp_0_);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			m = qc::VR_AgArmor_Model (Ent (e), 0.0f).id ();
			t0 = QCPP_SNE (m, qstr::empty);
			if (QI (t0))
			{
				t1 = QI (QCPP_SEQ (qc::VR_AgArmor_Model (Ent (e), 4.0f), qstr::empty));
				t1 = QI (QF (t1) == (i == 0.0f));
			}
			t0 = t0 && QF (t1);
			bi::sprintf (qstr::s_its_cuirass_s_model_s, E (e)->classname.bits (), m);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// (frozen: its frames are the test's)
			t1 = QCPP_ADDRESS (e, fld::nextthink, 278969);
			QCPP_STOREP (t1, QI (G->time + 60.0f));
			QSETI (e, fld::think, 278971, game::Fn (fnum::SUB_Null));
			QSETF (e, fld::frame, 278973, 0.0f);
			i = i + 1.0f;
		}
		QSETF (G->vr_bat_e2, fld::scale, 278977, 1.25f);
		G->vr_bat_sweep = 0.0f;
		G->vr_bat_state = 5.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_bat_state == 5.0f)
	{
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 4.0f))
				break;
			e = qc::VR_BAT_Ent (i).ofs ();
			sp = qc::VR_BAT_SizeSpread (i, float (G->vr_bat_sweep == 0.0f));
			if (G->vr_bat_sweep == 0.0f)
			{
				ternary_77511 = 0.0f;
			}
			else
			{
				ternary_77511 = qbi::max_ ((F (OFS_RETURN) = game::at (G->vr_bat_spread, i)), sp);
			}
			game::ref (G->vr_bat_spread, i) = ternary_77511;
			t0 = qc::VR_BAT_Frames (i) - 1.0f;
			F (OFS_RETURN) = qbi::min_ (G->vr_bat_sweep, t0);
			QSETF (e, fld::frame, 279014, F (OFS_RETURN));
			i = i + 1.0f;
		}
		G->vr_bat_sweep = G->vr_bat_sweep + 1.0f;
		F (OFS_RETURN) = qc::VR_BAT_Frames (1.0f);
		if (G->vr_bat_sweep <= F (OFS_RETURN))
		{
			QCPP_LEAVE ();
			return;
		}
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 4.0f))
				break;
			e = qc::VR_BAT_Ent (i).ofs ();
			sc = bi::limbpiece (Ent (e), 0.0f, 18.0f);
			t0 = (F (OFS_RETURN) = game::at (G->vr_bat_spread, i)) < 0.00999999978f;
			if (QI (t0))
			{
				if (i == 2.0f)
				{
					ternary_77515 = 1.25f;
				}
				else
				{
					ternary_77515 = 1.0f;
				}
				t1 = QI (qbi::fabs (sc.x - ternary_77515) < 0.00999999978f);
			}
			t0 = t0 && QF (t1);
			F (OFS_RETURN) = qc::VR_BAT_Frames (i);
			t1 = QI (F (OFS_RETURN));
			F (OFS_RETURN) = game::at (G->vr_bat_spread, i);
			bi::sprintf (qstr::s_its_pieces_keep_their_size, E (e)->classname.bits (), t1, F (OFS_RETURN), sc.x);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			F (OFS_RETURN) = qc::VR_BAT_FrameA (i);
			QSETF (e, fld::frame, 279064, F (OFS_RETURN));
			i = i + 1.0f;
		}
		QSETF (G->vr_bat_e2, fld::scale, 279068, 0.0f);
		G->vr_bat_state = 2.0f;
		// (the client told, the frame's lerp done)
		G->vr_bat_wait = G->time + 0.400000006f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_bat_state == 2.0f)
	{
		want = 0.0f;
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 4.0f))
				break;
			e = qc::VR_BAT_Ent (i).ofs ();
			want = want + qc::VR_BAT_Count (Ent (e));
	#ifndef QVR_DEDICATED
			// float heard = ragdollbone(e, '1 0 0', QVR_ARMOR_CLIENT);
			heard = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (Ent (e).ed ()), 1);
			t0 = heard == E (e)->vr_ar_mask;
			bi::sprintf (qstr::s_the_client_heard_pieces_g, E (e)->classname.bits (), heard, E (e)->vr_ar_mask);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	#else
			(void)heard;
	#endif
			qc::VR_BAT_RecordA (i, Ent (e), i);
			F (OFS_RETURN) = qc::VR_BAT_FrameB (i);
			QSETF (e, fld::frame, 279106, F (OFS_RETURN));
			i = i + 1.0f;
		}
	#ifndef QVR_DEDICATED
		// float drawn = ragdollbone(world, '2 0 0', QVR_ARMOR_BEAST);
		drawn = qvr::viewprobes::drawnBeastPieces (NUM_FOR_EDICT (Ent (p).ed ()), false);
		t0 = drawn == want;
		bi::sprintf (qstr::every_piece_drawn_g_of_g, drawn, want);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	#else
		(void)drawn;
	#endif
		F (OFS_RETURN) = qc::VR_AgArmor_On (G->vr_bat_e1, 10.0f);
		t0 = F (OFS_RETURN);
		t0 = t0 + qc::VR_AgArmor_On (G->vr_bat_e1, 11.0f);
		t0 = t0 + qc::VR_AgArmor_On (G->vr_bat_e2, 10.0f);
		t0 = t0 + qc::VR_AgArmor_On (G->vr_bat_e2, 11.0f);
		// (scragtail: a bit each segment)
		t0 = t0 + qc::VR_AgArmor_On (G->vr_bat_e2, 12.0f);
		t0 = t0 + qc::VR_AgArmor_On (G->vr_bat_e2, 13.0f);
		parts = t0 + qc::VR_AgArmor_On (G->vr_bat_e2, 14.0f);
	#ifndef QVR_DEDICATED
		// float ents = ragdollbone(world, '2 1 0', QVR_ARMOR_BEAST);
		ents = qvr::viewprobes::drawnBeastPieces (NUM_FOR_EDICT (Ent (p).ed ()), true);
		t0 = (ents == (want + parts)) && (parts == 7.0f);
		bi::sprintf (qstr::every_part_drawn_g_entities_g, ents, want, parts);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	#else
		(void)ents;
		(void)parts;
	#endif
		G->vr_bat_state = 3.0f;
		G->vr_bat_wait = G->time + 0.400000006f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_bat_state == 3.0f)
	{
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 4.0f))
				break;
			e = qc::VR_BAT_Ent (i).ofs ();
			if (i == 0.0f)
			{
				ternary_77524 = G->vr_bat_was0;
			}
			else
			{
				if (i == 1.0f)
				{
					ternary_77527 = G->vr_bat_was1;
				}
				else
				{
					if (i == 2.0f)
					{
						ternary_77530 = G->vr_bat_was2;
					}
					else
					{
						ternary_77530 = G->vr_bat_was3;
					}
					ternary_77527 = ternary_77530;
				}
				ternary_77524 = ternary_77527;
			}
			was = ternary_77524;
			if (i == 0.0f)
			{
				ternary_77534 = G->vr_bat_gap0;
			}
			else
			{
				if (i == 1.0f)
				{
					ternary_77535 = G->vr_bat_gap1;
				}
				else
				{
					if (i == 2.0f)
					{
						ternary_77536 = G->vr_bat_gap2;
					}
					else
					{
						ternary_77536 = G->vr_bat_gap3;
					}
					ternary_77535 = ternary_77536;
				}
				ternary_77534 = ternary_77535;
			}
			gap0 = ternary_77534;
			moved = qbi::vlen (qc::VR_BAT_LimbAt (Ent (e)) - was);
			v0 = bi::limbpiece (Ent (e), 0.0f, 10.0f);
			F (OFS_RETURN) = qc::VR_BAT_PairB (i);
			gap = qbi::vlen (v0 - bi::limbpiece (Ent (e), F (OFS_RETURN), 10.0f));
			t0 = (moved > 0.5f) && (moved < 40.0f);
			F (OFS_RETURN) = qc::VR_BAT_FrameA (i);
			t1 = QI (F (OFS_RETURN));
			F (OFS_RETURN) = qc::VR_BAT_FrameB (i);
			bi::sprintf (qstr::s_a_limb_s_piece_follows, E (e)->classname.bits (), t1, F (OFS_RETURN), moved);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = qbi::fabs (gap - gap0) < 0.75f;
			t1 = QI (gap0 > 0.5f);
			t0 = t0 && QF (t1);
			bi::sprintf (qstr::s_two_pieces_on_its_chest, E (e)->classname.bits (), gap0, gap);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			k = 0.0f;
			for (;;)
			{
				QCPP_LOOP ();
				if (!(k < 2.0f))
					break;
				at = bi::limbpiece (Ent (e), k, 10.0f);
				out = qbi::normalize (at - ((E (e)->absmin + E (e)->absmax) * 0.5f));
				t0 = k == 0.0f;
				if (QI (t0))
				{
					t1 = QI ((i == 1.0f) || (i == 2.0f));
				}
				if (t0 && QF (t1))
				{
					met = -1.0f;
					turn = 0.0f;
					for (;;)
					{
						QCPP_LOOP ();
						if (!((turn <= 40.0f) && (met != k)))
							goto s279315;
						bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (e)->angles.y + turn));
						out = G->v_forward;
						met = bi::ragdollbone (Ent (e), at, qk::QVR_ARMOR_SHOT, glm::vec3 (0.0f, 0.0f, 0.0f) - out);
						if (turn > 0.0f)
						{
							ternary_77548 = 0.0f - turn;
						}
						else
						{
							ternary_77548 = 10.0f - turn;
						}
						turn = ternary_77548;
					}
				}
				met = bi::ragdollbone (Ent (e), at, qk::QVR_ARMOR_SHOT, glm::vec3 (0.0f, 0.0f, 0.0f) - out);
			s279315:
				near_ = bi::ragdollbone (Ent (e), at, qk::QVR_ARMOR_PIECE_AT);
				t1 = QI (near_ == k);
				t0 = (met == k) && QF (t1);
				bi::sprintf (qstr::s_a_shot_at_piece_g, E (e)->classname.bits (), k, met, near_);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				k = k + 1.0f;
			}
			bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
			pc = bi::limbpiece (Ent (e), 0.0f, 10.0f);
			d = qc::VR_BAT_Hit (Ent (e), pc, 10.0f);
			type = E (e)->vr_ar_type;
			mask = E (e)->vr_ar_mask;
			QSETF (e, fld::vr_ar_type, 279349, 0.0f);
			bare = qc::VR_BAT_Hit (Ent (e), pc, 10.0f);
			QSETF (e, fld::vr_ar_type, 279356, type);
			QSETF (e, fld::vr_ar_mask, 279358, mask);
			t0 = (d == 0.0f) && (bare > 0.0f);
			bi::sprintf (qstr::s_10_on_the_cuirass_takes, E (e)->classname.bits (), d, bare);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			made = G->vr_ar_debris_made;
			d = qc::VR_BAT_Hit (Ent (e), bi::limbpiece (Ent (e), 1.0f, 10.0f), 400.0f);
			t0 = !qc::VR_AgArmor_On (Ent (e), 1.0f);
			t0 = t0 && (G->vr_ar_debris_made > made);
			t0 = t0 && (d == 0.0f);
			bi::sprintf (qstr::s_the_helmet_broke_pieces_g,
			             E (e)->classname.bits (),
			             E (e)->vr_ar_mask,
			             G->vr_ar_debris_made - made,
			             d);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			QSETF (e, fld::health, 279399, 1000.0f);
			t1 = QI (i == 2.0f);
			if ((i == 1.0f) || QF (t1))
			{
				qc::VR_BAT_PartsAlone (Ent (e), i);
			}
			i = i + 1.0f;
		}
		bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_bat_rule).bits ())));
		s0 = qbi::cvar_hget (G->cvarh_vr_agarmor_skill3);
		s1 = qbi::cvar_hget (G->cvarh_vr_agarmor_skill3_pieces);
		sk = qbi::cvar_hget (G->cvarh_skill);
		bi::cvar_set (qstr::vr_agarmor_skill3, qstr::n1);
		bi::cvar_set (qstr::vr_agarmor_skill3_pieces, qstr::n10);
		bi::cvar_set (qstr::skill, qstr::n3);
		e = qc::VR_BAT_Spawn (Ent (p), 1.0f, 0.0f, 300.0f, 0.0f).ofs ();
		t0 = E (e)->vr_ar_type > 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (e)->vr_ar_mask == 4095.0f);
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::the_skill_s_roll_dresses_a, E (e)->vr_ar_type, E (e)->vr_ar_mask);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (e));
		bi::cvar_set (qstr::vr_agarmor_skill3, Str (QI (bi::ftos (s0).bits ())));
		bi::cvar_set (qstr::vr_agarmor_skill3_pieces, Str (QI (bi::ftos (s1).bits ())));
		bi::cvar_set (qstr::skill, Str (QI (bi::ftos (sk).bits ())));
		G->vr_bat_dead0 = E (G->vr_bat_e0)->origin;
		G->vr_bat_dead1 = E (G->vr_bat_e1)->origin;
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 2.0f))
				break;
			e = qc::VR_BAT_Ent (i).ofs ();
			QSETF (e, fld::health, 279478, 2.0f);
			QSETI (e, fld::think, 279480, game::Fn (fnum::SUB_Null));
			type4 = E (e)->vr_ar_type;
			// (the killing blow past its plates: a corpse wearing them, not a hit they absorb)
			QSETF (e, fld::vr_ar_type, 279483, 0.0f);
			qc::T_Damage (Ent (e), G->world, G->world, 5.0f);
			QSETF (e, fld::vr_ar_type, 279490, type4);
			i = i + 1.0f;
		}
		qc::VR_BAT_TailCutPrepare ();
		G->vr_bat_state = 4.0f;
		// (their death animations and ragdolls)
		G->vr_bat_wait = G->time + 3.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_bat_state == 4.0f)
	{
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 2.0f))
				break;
			e = qc::VR_BAT_Ent (i).ofs ();
			if (i == 0.0f)
			{
				ternary_77565 = G->vr_bat_dead0;
			}
			else
			{
				ternary_77565 = G->vr_bat_dead1;
			}
			died = ternary_77565;
			pc4 = bi::limbpiece (Ent (e), 0.0f, 10.0f);
			t0 = E (e)->health <= 0.0f;
			if (QI (t0))
			{
				t1 = QI (E (e)->vr_ar_mask != 0.0f);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (qbi::vlen (pc4 - ((E (e)->absmin + E (e)->absmax) * 0.5f)) < 48.0f);
			}
			t0 = t0 && QF (t1);
			t1 = QI (qbi::vlen (pc4 - ((E (e)->absmin + E (e)->absmax) * 0.5f)));
			F (OFS_RETURN) = qbi::vlen (E (e)->origin - died);
			bi::sprintf (qstr::s_dead_health_g_keeps_its,
			             E (e)->classname.bits (),
			             E (e)->health,
			             E (e)->vr_ar_mask,
			             t1,
			             F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			i = i + 1.0f;
		}
		t0 = G->vr_bat_spreadd < 0.00999999978f;
		bi::sprintf (qstr::the_corpses_pieces_keep_their_size, G->vr_bat_spreadd);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	#ifndef QVR_DEDICATED
		// float drawn4 = ragdollbone(world, '2 0 0', QVR_ARMOR_BEAST);
		drawn4 = qvr::viewprobes::drawnBeastPieces (NUM_FOR_EDICT (Ent (p).ed ()), false);
		t0 = drawn4 > 0.0f;
		bi::sprintf (qstr::the_corpses_and_the_living_s, drawn4);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	#else
		(void)drawn4;
	#endif
		qc::VR_BAT_TailCut (Ent (p));
		G->vr_bat_state = 9.0f;
	}
	if (G->vr_bat_state == 9.0f)
	{
		bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_bat_rule).bits ())));
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(i < 4.0f))
				break;
			e = qc::VR_BAT_Ent (i).ofs ();
			if (e)
			{
				bi::remove (Ent (e));
			}
			i = i + 1.0f;
		}
		// (timed out before its cut)
		if (G->vr_bat_cut)
		{
			bi::remove (G->vr_bat_cut);
		}
		G->vr_bat_cut = G->world;
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET);
		QSETF (p, fld::flags, 279602, t0);
		G->vr_bat_busy = 0.0f;
		G->vr_bat_state = 0.0f;
		qc::VR_Test_Verdict ();
	}
	QCPP_LEAVE ();
	return;
}

// vr_beastarmour_test.qc:573
Str VR_DLT_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DLT_Name);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	c = c - (qbi::floor (c / qk::VR_DLT_CASES) * qk::VR_DLT_CASES);
	// return c == 0 ? "rottweiler leap" : c == 1 ? "rottweiler run" : c == 2 ? "rottweiler roll (shoved)" : c == 3 ? "scrag flying" : c == 4 ? "ogre running" : c == 5
	if (c == 0.0f)
	{
		ternary = qstr::rottweiler_leap.id ();
		return Str (ternary);
	}
	if (c == 1.0f)
	{
		ternary_77501 = qstr::rottweiler_run.id ();
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = qstr::rottweiler_roll_shoved.id ();
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = qstr::scrag_flying.id ();
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77504 = qstr::ogre_running.id ();
				}
				else
				{
					if (c == 5.0f)
					{
						ternary_77505 = qstr::ogre_chainsaw.id ();
					}
					else
					{
						ternary_77505 = qstr::shambler_running.id ();
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_beastarmour_test.qc:580
void VR_DLT_Spawn (Ent p, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DLT_Spawn);
	float ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507;
	int ternary_77508;
	float k = c - (qbi::floor (c / qk::VR_DLT_CASES) * qk::VR_DLT_CASES);
	if (k <= 2.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		if (k == 3.0f)
		{
			ternary_77504 = 2.0f;
		}
		else
		{
			if (k == 6.0f)
			{
				ternary_77505 = 4.0f;
			}
			else
			{
				ternary_77505 = 1.0f;
			}
			ternary_77504 = ternary_77505;
		}
		ternary = ternary_77504;
	}
	float kind = ternary;
	if (k == 1.0f)
	{
		ternary_77506 = 420.0f;
	}
	else
	{
		if (k >= 4.0f)
		{
			ternary_77507 = 360.0f;
		}
		else
		{
			ternary_77507 = 220.0f;
		}
		ternary_77506 = ternary_77507;
	}
	G->vr_dlt_e = qc::VR_BAT_Spawn (p, kind, 0.0f, ternary_77506, 0.0f);
	if (kind != 4.0f)
	{
		qc::VR_AgArmor_Give (G->vr_dlt_e, 2.0f, 1023.0f);
	}
	if (c < qk::VR_DLT_CASES)
	{
		ternary_77508 = qstr::n0_25.id ();
	}
	else
	{
		ternary_77508 = qstr::n1.id ();
	}
	bi::cvar_set (qstr::vr_timescale, Str (ternary_77508));
	G->vr_dlt_flew = 0.0f;
	G->vr_dlt_state = 1.0f;
	// (its start_go: up to half a second's spread)
	G->vr_dlt_wait = G->time + 0.800000012f;
	G->vr_dlt_until = G->time + 6.0f;
}

// vr_beastarmour_test.qc:597
void VR_DLT_Move (Ent p, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DLT_Move);
	float ternary, ternary_77504;
	float k = c - (qbi::floor (c / qk::VR_DLT_CASES) * qk::VR_DLT_CASES);
	int oself = G->self.ofs ();
	G->self = G->vr_dlt_e;
	game::self ().set (&qfields::goalentity, p);
	game::self ().set (&qfields::enemy, p);
	// (no attacks: a muzzle flash's frames are drawn unlerped on purpose, cl_main.c)
	game::self ().set (&qfields::attack_finished, G->time + 100.0f);
	switch (qcpp_case (k))
	{
		case 0:
			game::playFrame (game::Fn (fnum::dog_leap1));
			break;
		case 1:
			game::playFrame (game::Fn (fnum::dog_run1));
			break;
		case 2:
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->angles.y);
			qc::VR_Push (G->self, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward, 300.0f, 120.0f);
			game::playFrame (game::Fn (fnum::dog_painb1));
			break;
		case 3:
			game::playFrame (game::Fn (fnum::wiz_run1));
			break;
		case 4:
			game::playFrame (game::Fn (fnum::ogre_run1));
			break;
		case 5:
			// (its chainsaw's frames: the player out of its reach)
			game::playFrame (game::Fn (fnum::ogre_swing1));
			break;
		default:
			game::playFrame (game::Fn (fnum::sham_run1));
			break;
	}
	G->self = Ent (oself);
	bi::localcmd (bi::sprintf (qstr::vr_drawnlerp_watch_s_nl, E (G->vr_dlt_e)->classname.bits ()));
	bi::localcmd (bi::sprintf (qstr::vr_drawnhits_check_s_nl, E (G->vr_dlt_e)->classname.bits ()));
	G->vr_dlt_state = 2.0f;
	// (the run, the flight: 8 frames; the roll: its 16; the swing its 14)
	if (k == 2.0f)
	{
		ternary = 1.60000002f;
	}
	else
	{
		if (k == 5.0f)
		{
			ternary_77504 = 1.39999998f;
		}
		else
		{
			ternary_77504 = 0.800000012f;
		}
		ternary = ternary_77504;
	}
	G->vr_dlt_wait = G->time + ternary;
}

// vr_beastarmour_test.qc:641
void VR_DLT_Frame (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DLT_Frame);
	float t0;
	int ternary;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (req == 21.0f)
	{
		qc::VR_Test_BeginFlags (qstr::doglerp_test, qk::VR_TEST_LOUD);
		G->vr_dlt_busy = 1.0f;
		G->vr_dlt_scale0 = qbi::cvar_hget (G->cvarh_vr_timescale);
		G->vr_dlt_ramp0 = qbi::cvar_hget (G->cvarh_vr_timescale_ramp);
		G->vr_dlt_kd0 = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
		bi::cvar_set (qstr::vr_timescale_ramp, qstr::n0);
		// (the roll is its pain frames, not a knockdown's ragdoll)
		bi::cvar_set (qstr::vr_knockdown_chance, qstr::n0);
		Ent (p).set (&qfields::flags,
		             (float)((int)(float)((int)E (p)->flags | (int)qk::FL_NOTARGET) | (int)qk::FL_GODMODE));
		G->vr_dlt_case = 0.0f;
		qc::VR_DLT_Spawn (Ent (p), 0.0f);
		return;
	}
	if ((G->time > G->vr_dlt_until) && (G->vr_dlt_state < 3.0f))
	{
		I (OFS_RETURN) = qc::VR_DLT_Name (G->vr_dlt_case).id ();
		bi::sprintf (qstr::s_timed_out_in_state_g, F (OFS_RETURN), G->vr_dlt_state);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_drawnlerp_watch_0_timedout_nl);
		bi::localcmd (qstr::vr_drawnhits_check_0_timedout_nl);
		G->vr_dlt_state = 3.0f;
		// (no result read)
		G->vr_dlt_ticks = -1000.0f;
	}
	if (G->vr_dlt_state == 1.0f)
	{
		if (G->time >= G->vr_dlt_wait)
		{
			qc::VR_DLT_Move (Ent (p), G->vr_dlt_case);
		}
		return;
	}
	if (G->vr_dlt_state == 2.0f)
	{
		float k = G->vr_dlt_case - (qbi::floor (G->vr_dlt_case / qk::VR_DLT_CASES) * qk::VR_DLT_CASES);
		if (!QI ((float)((int)E (G->vr_dlt_e)->flags & (int)qk::FL_ONGROUND)))
		{
			G->vr_dlt_flew = 1.0f;
		}
		if (k == 0.0f)
		{
			t0 = G->vr_dlt_flew != 0.0f;
			if (QI (t0))
			{
				t0 = (float)((int)E (G->vr_dlt_e)->flags & (int)qk::FL_ONGROUND);
			}
			ternary = QI (G->vr_dlt_flew && t0 && (G->time >= (G->vr_dlt_wait - 0.600000024f)));
		}
		else
		{
			ternary = QI (G->time >= G->vr_dlt_wait);
		}
		float done = QF (ternary);
		if (!QI (done))
		{
			return;
		}
		if ((k == 0.0f) || (k == 2.0f))
		{
			I (OFS_RETURN) = qc::VR_DLT_Name (G->vr_dlt_case).id ();
			bi::sprintf (qstr::s_off_the_ground_in_it, F (OFS_RETURN));
			qc::VR_Test_Check (G->vr_dlt_flew, Str (QI (F (OFS_RETURN))));
		}
		int t1 = QI (qc::VR_DLT_Name (G->vr_dlt_case).bits ());
		bi::localcmd (bi::sprintf (qstr::vr_drawnlerp_watch_0_s_at,
		                           t1,
		                           G->vr_dlt_case < qk::VR_DLT_CASES ? qstr::n0_25x.id () : qstr::n1x.id ()));
		t1 = QI (qc::VR_DLT_Name (G->vr_dlt_case).bits ());
		bi::localcmd (bi::sprintf (qstr::vr_drawnhits_check_0_s_at,
		                           t1,
		                           G->vr_dlt_case < qk::VR_DLT_CASES ? qstr::n0_25x.id () : qstr::n1x.id ()));
		G->vr_dlt_state = 3.0f;
		G->vr_dlt_ticks = 0.0f;
		return;
	}
	if (G->vr_dlt_state == 3.0f)
	{
		G->vr_dlt_ticks = G->vr_dlt_ticks + 1.0f;
		if ((G->vr_dlt_ticks >= 0.0f) && (G->vr_dlt_ticks < 3.0f))
		{
			// (the watch's end runs at the next frame's commands)
			return;
		}
		if (G->vr_dlt_ticks >= 0.0f)
		{
			float r = qbi::cvar_hget (G->cvarh_vr_drawnlerp_result);
			t0 = r == 1.0f;
			I (OFS_RETURN) = qc::VR_DLT_Name (G->vr_dlt_case).id ();
			float t2 = F (OFS_RETURN);
			int ternary_77507 = G->vr_dlt_case < qk::VR_DLT_CASES ? qstr::n0_25x.id () : qstr::n1x.id ();
			bi::sprintf (qstr::s_at_s_drawn_smoothly_the,
			             t2,
			             ternary_77507,
			             r == 0.0f ? qstr::not_smooth.id () : (r < 0.0f ? qstr::too_few_frames.id () : qstr::smooth.id ()));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			float hr = qbi::cvar_hget (G->cvarh_vr_drawnhits_result);
			if (hr >= 0.0f)
			{
				t0 = hr == 1.0f;
				I (OFS_RETURN) = qc::VR_DLT_Name (G->vr_dlt_case).id ();
				bi::sprintf (qstr::s_at_s_shots_at_the,
				             F (OFS_RETURN),
				             G->vr_dlt_case < qk::VR_DLT_CASES ? qstr::n0_25x.id () : qstr::n1x.id (),
				             hr == 1.0f ? qstr::struck.id () : qstr::too_few_struck.id ());
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
		}
		if (G->vr_dlt_e)
		{
			bi::remove (G->vr_dlt_e);
		}
		G->vr_dlt_e = G->world;
		G->vr_dlt_case = G->vr_dlt_case + 1.0f;
		// if(vr_dlt_case < 2 * VR_DLT_CASES)
		if (G->vr_dlt_case < 14.0f)
		{
			qc::VR_DLT_Spawn (Ent (p), G->vr_dlt_case);
			return;
		}
		bi::cvar_set (qstr::vr_timescale, Str (QI (bi::ftos (G->vr_dlt_scale0).bits ())));
		bi::cvar_set (qstr::vr_timescale_ramp, Str (QI (bi::ftos (G->vr_dlt_ramp0).bits ())));
		bi::cvar_set (qstr::vr_knockdown_chance, Str (QI (bi::ftos (G->vr_dlt_kd0).bits ())));
		// p.flags = p.flags - (p.flags & (FL_NOTARGET | FL_GODMODE));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)192.0f));
		G->vr_dlt_busy = 0.0f;
		G->vr_dlt_state = 0.0f;
		qc::VR_Test_Verdict ();
	}
}

// vr_beastarmour_test.qc:745
float VR_ARC_Alive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARC_Alive);
	float ternary;
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::monster_ogre).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->health > 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		e = bi::find (Ent (e), fld::classname, qstr::monster_ogre).ofs ();
	}
	return n;
}

// vr_beastarmour_test.qc:758
void VR_ARC_Shots (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARC_Shots);
	int e = bi::find (G->world, fld::classname, qstr::monster_ogre).ofs ();
	while (frame.turn () && e)
	{
		glm::vec3 v0 = E (p)->origin + E (p)->view_ofs;
		bi::traceline (v0, E (e)->origin + glm::vec3 (0.0f, 0.0f, 8.0f), MOVE_HITMODEL, p);
		e = bi::find (Ent (e), fld::classname, qstr::monster_ogre).ofs ();
	}
}

// vr_beastarmour_test.qc:768
void VR_ARC_Frame (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARC_Frame);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (req == 23.0f)
	{
		qc::VR_Test_BeginFlags (qstr::armourcost, qk::VR_TEST_LOUD);
		G->vr_arc_busy = 1.0f;
		Ent (p).set (&qfields::flags,
		             (float)((int)(float)((int)E (p)->flags | (int)qk::FL_NOTARGET) | (int)qk::FL_GODMODE));
		float i = 0.0f;
		while (frame.turn () && (i < 10.0f))
		{
			float row = qbi::floor (i / 5.0f);
			int g_ = qc::VR_BAT_Spawn (Ent (p), 1.0f, ((i - (row * 5.0f)) - 2.0f) * 72.0f, 320.0f + (row * 110.0f), 0.0f)
			             .ofs ();
			qc::VR_AgArmor_Give (Ent (g_), 2.0f, qc::VR_BAT_Slots (1.0f));
			{
				const SelfScope selfScope {Ent (g_)};
				game::self ().set (&qfields::goalentity, Ent (p));
				game::self ().set (&qfields::enemy, Ent (p));
				game::self ().set (&qfields::attack_finished, G->time + 100.0f);
				game::playFrame (game::Fn (fnum::ogre_run1));
			}
			i = i + 1.0f;
		}
		G->vr_arc_state = 1.0f;
		G->vr_arc_frames = 0.0f;
		return;
	}
	G->vr_arc_frames = G->vr_arc_frames + 1.0f;
	if ((G->vr_arc_state == 1.0f) && (G->vr_arc_frames >= qk::VR_ARC_SETTLE))
	{
		// (its counts reset)
		bi::localcmd (qstr::vr_anim_smooth_info_nl);
		bi::localcmd (qstr::vr_hitmodel_stats_reset_nl);
		G->vr_arc_state = 2.0f;
		G->vr_arc_frames = 0.0f;
		return;
	}
	if (G->vr_arc_state == 2.0f)
	{
		qc::VR_ARC_Shots (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ())));
	}
	if ((G->vr_arc_state == 2.0f) && (G->vr_arc_frames >= qk::VR_ARC_FRAMES))
	{
		bi::localcmd (qstr::vr_anim_smooth_info_nl);
		bi::localcmd (qstr::vr_hitmodel_stats_nl);
		float t0 = qc::VR_ARC_Alive () == 10.0f;
		F (OFS_RETURN) = qc::VR_ARC_Alive ();
		bi::sprintf (qstr::ten_armoured_ogres_alive_through_g, qk::VR_ARC_FRAMES, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_arc_state = 3.0f;
		G->vr_arc_frames = 0.0f;
		return;
	}
	// (the info runs at the next frame's commands)
	if ((G->vr_arc_state == 3.0f) && (G->vr_arc_frames >= 3.0f))
	{
		int e = bi::find (G->world, fld::classname, qstr::monster_ogre).ofs ();
		while (frame.turn () && e)
		{
			int nx = bi::find (Ent (e), fld::classname, qstr::monster_ogre).ofs ();
			bi::remove (Ent (e));
			e = nx;
		}
		// p.flags = p.flags - (p.flags & (FL_NOTARGET | FL_GODMODE));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)192.0f));
		G->vr_arc_busy = 0.0f;
		G->vr_arc_state = 0.0f;
		qc::VR_Test_Verdict ();
	}
}

// vr_beastarmour_test.qc:864
Str VR_TTK_Name (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Name);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	if (t == 0.0f)
	{
		ternary = qstr::rottweiler.id ();
		return Str (ternary);
	}
	if (t == 1.0f)
	{
		ternary_77501 = qstr::ogre.id ();
	}
	else
	{
		if (t == 2.0f)
		{
			ternary_77502 = qstr::scrag.id ();
		}
		else
		{
			if (t == 3.0f)
			{
				ternary_77503 = qstr::fiend.id ();
			}
			else
			{
				if (t == 4.0f)
				{
					ternary_77504 = qstr::grunt.id ();
				}
				else
				{
					ternary_77504 = qstr::knight.id ();
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_beastarmour_test.qc:867
Str VR_TTK_Weapon (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Weapon);
	int ternary, ternary_77501;
	// string(float w) VR_TTK_Weapon = { return w == 0 ? "shotgun" : w == 1 ? "super shotgun" : "nailgun"; };
	if (w == 0.0f)
	{
		ternary = qstr::shotgun.id ();
		return Str (ternary);
	}
	if (w == 1.0f)
	{
		ternary_77501 = qstr::super_shotgun.id ();
	}
	else
	{
		ternary_77501 = qstr::nailgun.id ();
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_beastarmour_test.qc:868
float VR_TTK_Refire (float w)
{
	const FnFrame frame (fnum::VR_TTK_Refire);
	float ternary, ternary_77501;
	// float(float w) VR_TTK_Refire = { return w == 0 ? 0.5 : w == 1 ? 0.7 : 0.1; };
	if (w == 0.0f)
	{
		ternary = 0.5f;
		return ternary;
	}
	if (w == 1.0f)
	{
		ternary_77501 = 0.699999988f;
	}
	else
	{
		ternary_77501 = 0.100000001f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:869
Str VR_TTK_State (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_State);
	int ternary, ternary_77501, ternary_77502;
	// string(float s) VR_TTK_State = { return s == 0 ? "bare" : s == 1 ? "Normal" : s == 2 ? "Hard" : "Nightmare"; };
	if (s == 0.0f)
	{
		ternary = qstr::bare.id ();
		return Str (ternary);
	}
	if (s == 1.0f)
	{
		ternary_77501 = qstr::normal.id ();
	}
	else
	{
		if (s == 2.0f)
		{
			ternary_77502 = qstr::hard.id ();
		}
		else
		{
			ternary_77502 = qstr::nightmare.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_beastarmour_test.qc:872
float VR_TTK_Type (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Type);
	float ternary;
	// float(float s) VR_TTK_Type = { return s <= 0 ? 0 : max(1, min(3, floor(VR_AgArmor_SkillValue(s, 1)))); };
	if (s <= 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = qbi::max_ (1.0f, qbi::min_ (3.0f, qbi::floor (qc::VR_AgArmor_SkillValue (s, 1.0f))));
	return ternary;
}

// vr_beastarmour_test.qc:874
float VR_TTK_Mask (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Mask);
	float n = qbi::max_ (1.0f, qbi::min_ (qk::VR_AR_PIECES, qbi::floor (qc::VR_AgArmor_SkillValue (s, 2.0f))));
	return qc::VR_AgArmor_Bit (n) - 1.0f;
}

// vr_beastarmour_test.qc:880
Ent VR_TTK_Spawn (Ent p, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Spawn);
	float ternary;
	int g_;
	if (t < 4.0f)
	{
		g_ = qc::VR_BAT_SpawnOwn (p, t, 0.0f, 128.0f, 0.0f).ofs ();
	}
	else
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		int oself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self, E (p)->origin + (G->v_forward * 128.0f));
		bi::vectoyaw (E (p)->origin - E (G->self)->origin);
		QSETF (G->self, fld::angles_y, 280299, F (OFS_RETURN));
		// (its fists)
		game::self ().set (&qfields::weapon, -1.0f);
		if (t == 4.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		qc::VR_AM_Spawn (ternary);
		g_ = G->self.ofs ();
		G->self = Ent (oself);
		// (its own roll's off)
	}
	qc::VR_AgArmor_Give (Ent (g_), 0.0f, 0.0f);
	return Ent (g_);
}

// vr_beastarmour_test.qc:904
void VR_TTK_Hold (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Hold);
	e.set (&qfields::think, game::Fn (fnum::SUB_Null));
	e.set (&qfields::nextthink, G->time + 60.0f);
	e.set (&qfields::enemy, G->world);
	e.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::angles, G->vr_ttk_ang);
	e.set (&qfields::frame, G->vr_ttk_frame0);
	bi::setorigin (e, G->vr_ttk_org);
}

// vr_beastarmour_test.qc:916
void VR_TTK_Fire (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Fire);
	int e = G->vr_ttk_e.ofs ();
	float w = G->vr_ttk_run - (qbi::floor (G->vr_ttk_run / 3.0f) * 3.0f);
	glm::vec3 mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	glm::vec3 to = E (p)->origin - mid;
	to.z = 0.0f;
	to = qbi::normalize (to);
	glm::vec3 src = mid + (to * 128.0f);
	float a1 = 0.5f + (G->vr_ttk_aim * 0.754877687f);
	float a2 = 0.5f + (G->vr_ttk_aim * 0.569840312f);
	a1 = a1 - qbi::floor (a1);
	a2 = a2 - qbi::floor (a2);
	G->vr_ttk_aim = G->vr_ttk_aim + 1.0f;
	bi::makevectors (bi::vectoangles (glm::vec3 (0.0f, 0.0f, 0.0f) - to));
	glm::vec3 v0 = (G->v_right * (a1 - 0.5f)) * 0.600000024f;
	glm::vec3 aim = (mid + (v0 * E (e)->size.x)) +
	                (((glm::vec3 (0.0f, 0.0f, 1.0f) * (a2 - 0.5f)) * 0.600000024f) * E (e)->size.z);
	glm::vec3 dir = qbi::normalize (aim - src);
	{
		const SelfScope selfScope (p);
		if (w == 2.0f)
		{
			// (on the same line, near: a frame or two in flight)
			G->vr_ttk_nail = qc::launch_spike (aim - (dir * 48.0f), dir);
			G->vr_ttk_nail_until = G->time + 0.5f;
		}
		else
		{
			qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
			G->vr_pellet_damage = qbi::cvar_hget (w == 0.0f ? G->cvarh_vr_dmg_shotgun : G->cvarh_vr_dmg_super_shotgun);
			qc::FireBulletsImpl (w == 0.0f ? 6.0f : 14.0f,
			                     dir,
			                     w == 0.0f ? glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f)
			                               : glm::vec3 (0.0350000001f, 0.0250000004f, 0.0f),
			                     src,
			                     2048.0f,
			                     0.0f);
			G->vr_pellet_damage = 0.0f;
			qc::VR_Hit_End ();
		}
	}
	G->vr_ttk_shots = G->vr_ttk_shots + 1.0f;
}

// vr_beastarmour_test.qc:953
void VR_TTK_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Report);
	float t1;
	float s, w, t0;
	float t = 0.0f;
	while (frame.turn () && (t < qk::VR_TTK_TARGETS))
	{
		w = 0.0f;
		while (frame.turn () && (w < 3.0f))
		{
			float b = game::at (G->vr_ttk_res, (t * 12.0f) + w) / qk::VR_TTK_TRIALS;
			int t90 = qc::VR_TTK_Name (t).id ();
			t0 = QF (t90);
			int t91 = qc::VR_TTK_Weapon (w).id ();
			t1 = QF (t91);
			float t2 = b * qc::VR_TTK_Refire (w);
			int line = bi::sprintf (qstr::ttk_s_s_bare_g_shots, t0, t1, b, t2).id ();
			s = 1.0f;
			while (frame.turn () && (s < 4.0f))
			{
				float a = game::at (G->vr_ttk_res, ((t * 12.0f) + (s * 3.0f)) + w) / qk::VR_TTK_TRIALS;
				I (OFS_RETURN) = qc::VR_TTK_State (s).id ();
				t0 = F (OFS_RETURN);
				t1 = a * qc::VR_TTK_Refire (w);
				bi::sprintf (qstr::s_g_g_s_gx, t0, a, t1, b > 0.0f ? qbi::rint ((a / b) * 100.0f) / 100.0f : 0.0f);
				line = bi::strcat (Str (line), Str (QI (F (OFS_RETURN)))).id ();
				s = s + 1.0f;
			}
			qc::VR_Test_Print (Str (QI (bi::strcat (Str (line), qstr::nl).bits ())));
			w = w + 1.0f;
		}
		t = t + 1.0f;
	}
	s = 1.0f;
	while (frame.turn () && (s < 4.0f))
	{
		float hr = 0.0f;
		t = 4.0f;
		while (frame.turn () && (t < 6.0f))
		{
			float hb = 0.0f;
			float ha = 0.0f;
			w = 0.0f;
			while (frame.turn () && (w < 3.0f))
			{
				hb = hb + game::at (G->vr_ttk_res, (t * 12.0f) + w);
				ha = ha + game::at (G->vr_ttk_res, ((t * 12.0f) + (s * 3.0f)) + w);
				w = w + 1.0f;
			}
			hr = hr + ((ha / qbi::max_ (1.0f, hb)) / 2.0f);
			t = t + 1.0f;
		}
		t = 0.0f;
		while (frame.turn () && (t < 4.0f))
		{
			float bb = 0.0f;
			float ba = 0.0f;
			w = 0.0f;
			while (frame.turn () && (w < 3.0f))
			{
				bb = bb + game::at (G->vr_ttk_res, (t * 12.0f) + w);
				ba = ba + game::at (G->vr_ttk_res, ((t * 12.0f) + (s * 3.0f)) + w);
				w = w + 1.0f;
			}
			float br = ba / qbi::max_ (1.0f, bb);
			t0 = br >= (hr * qk::VR_TTK_LO) && br <= (hr * qk::VR_TTK_HI);
			int t92 = qc::VR_TTK_Name (t).id ();
			t1 = QF (t92);
			I (OFS_RETURN) = qc::VR_TTK_State (s).id ();
			bi::sprintf (qstr::s_on_s_armoured_bare_g,
			             t1,
			             F (OFS_RETURN),
			             qbi::rint (br * 100.0f) / 100.0f,
			             qbi::rint (hr * 100.0f) / 100.0f,
			             qbi::rint ((br / qbi::max_ (0.00999999978f, hr)) * 100.0f) / 100.0f);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t = t + 1.0f;
		}
		s = s + 1.0f;
	}
}

// vr_beastarmour_test.qc:999
void VR_TTK_Frame (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Frame);
	int t1;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (req == 22.0f)
	{
		qc::VR_Test_BeginFlags (qstr::armour_ttk_test, qk::VR_TEST_LOUD);
		G->vr_ttk_busy = 1.0f;
		// vr_ttk_god = p.flags & (FL_GODMODE | FL_NOTARGET);
		G->vr_ttk_god = (float)((int)E (p)->flags & (int)192.0f);
		Ent (p).set (&qfields::flags,
		             (float)((int)(float)((int)E (p)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET));
		float i = 0.0f;
		while (frame.turn () && (i < 72.0f))
		{
			game::ref (G->vr_ttk_res, i) = 0.0f;
			i = i + 1.0f;
		}
		G->vr_ttk_run = 0.0f;
		G->vr_ttk_trial = 0.0f;
		G->vr_ttk_step = 0.0f;
		// (the level settled: the player standing where he spawned)
		G->vr_ttk_until = G->time + 1.0f;
		return;
	}
	if (G->vr_ttk_step == 0.0f)
	{
		if (G->time < G->vr_ttk_until)
		{
			return;
		}
		G->vr_ttk_e = qc::VR_TTK_Spawn (Ent (p), qbi::floor (G->vr_ttk_run / 12.0f));
		G->vr_ttk_step = 1.0f;
		// (its start_go: up to half a second's spread)
		G->vr_ttk_nail_until = G->time + 0.600000024f;
		G->vr_ttk_until = G->time + 2.0f;
		return;
	}
	if (G->vr_ttk_step == 1.0f)
	{
		if (((E (G->vr_ttk_e)->takedamage == qk::DAMAGE_NO) || (G->time < G->vr_ttk_nail_until)) &&
		    (G->time < G->vr_ttk_until))
		{
			// (walkmonster_start_go not run yet)
			return;
		}
		G->vr_ttk_own = E (G->vr_ttk_e)->health;
		G->vr_ttk_org = E (G->vr_ttk_e)->origin;
		G->vr_ttk_ang = E (G->vr_ttk_e)->angles;
		// (VR_BAT_FrameA: standing)
		G->vr_ttk_frame0 = qbi::floor (G->vr_ttk_run / 12.0f) == 0.0f ? 69.0f : 0.0f;
		G->vr_ttk_step = 3.0f;
	}
	int e = G->vr_ttk_e.ofs ();
	if (G->vr_ttk_step == 3.0f)
	{
		float st = qbi::floor (G->vr_ttk_run / 3.0f) - (qbi::floor (G->vr_ttk_run / 12.0f) * 4.0f);
		float t91 = qc::VR_TTK_Type (st);
		t1 = QI (t91);
		float ternary_77505 = st > 0.0f ? qc::VR_TTK_Mask (st) : 0.0f;
		qc::VR_AgArmor_Give (Ent (e), QF (t1), ternary_77505);
		Ent (e).set (&qfields::health, G->vr_ttk_own + 100000.0f);
		qc::VR_TTK_Hold (Ent (e));
		G->vr_ttk_shots = 0.0f;
		G->vr_ttk_aim = 0.0f;
		G->vr_ttk_nail = G->world;
		G->vr_ttk_step = 2.0f;
		G->vr_ttk_until = G->time + 120.0f;
		return;
	}
	// (every frame: a hit's flinch never carries it out of the next nail's way)
	qc::VR_TTK_Hold (Ent (e));
	if ((G->vr_ttk_nail != G->world) && (E (G->vr_ttk_nail)->modelindex != 0.0f) &&
	    QCPP_SEQ (E (G->vr_ttk_nail)->classname, qstr::spike) && (G->time < G->vr_ttk_nail_until))
	{
		return;
	}
	G->vr_ttk_nail = G->world;
	float dead = (((G->vr_ttk_own + 100000.0f) - E (e)->health) >= G->vr_ttk_own) || (E (e)->modelindex == 0.0f);
	if ((!dead) && (G->vr_ttk_shots < qk::VR_TTK_MAXSHOTS) && (G->time < G->vr_ttk_until))
	{
		qc::VR_TTK_Fire (Ent (p));
		return;
	}
	if (!QI (dead))
	{
		int t92 = qc::VR_TTK_Name (qbi::floor (G->vr_ttk_run / 12.0f)).id ();
		float t0 = QF (t92);
		t1 = qc::VR_TTK_State (qbi::floor (G->vr_ttk_run / 3.0f) - (qbi::floor (G->vr_ttk_run / 12.0f) * 4.0f)).id ();
		I (OFS_RETURN) = qc::VR_TTK_Weapon (G->vr_ttk_run - (qbi::floor (G->vr_ttk_run / 3.0f) * 3.0f)).id ();
		bi::sprintf (qstr::s_s_s_not_killed_after,
		             t0,
		             t1,
		             F (OFS_RETURN),
		             G->vr_ttk_shots,
		             (G->vr_ttk_own + 100000.0f) - E (e)->health,
		             G->vr_ttk_own);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
	}
	F (OFS_RETURN) = game::at (G->vr_ttk_res, G->vr_ttk_run);
	game::ref (G->vr_ttk_res, G->vr_ttk_run) = F (OFS_RETURN) + G->vr_ttk_shots;
	G->vr_ttk_run = G->vr_ttk_run + 1.0f;
	G->vr_ttk_step = 3.0f;
	if ((G->vr_ttk_run - (qbi::floor (G->vr_ttk_run / 12.0f) * 12.0f)) != 0.0f)
	{
		// (this body's next run)
		return;
	}
	G->vr_ttk_trial = G->vr_ttk_trial + 1.0f;
	if (G->vr_ttk_trial < qk::VR_TTK_TRIALS)
	{
		// (its runs again)
		G->vr_ttk_run = G->vr_ttk_run - 12.0f;
		return;
	}
	G->vr_ttk_trial = 0.0f;
	if (E (e)->modelindex != 0.0f)
	{
		bi::remove (Ent (e));
	}
	G->vr_ttk_e = G->world;
	G->vr_ttk_step = 0.0f;
	// if(vr_ttk_run < VR_TTK_TARGETS * 12)
	if (G->vr_ttk_run < 72.0f)
	{
		return;
	}
	qc::VR_TTK_Report ();
	// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET)) + vr_ttk_god;
	Ent (p).set (&qfields::flags, (E (p)->flags - (float)((int)E (p)->flags & (int)192.0f)) + G->vr_ttk_god);
	G->vr_ttk_busy = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_beastarmour_test.qc:1114
float VR_BMP_Pieces (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BMP_Pieces);
	float ternary;
	glm::vec3 v0;
	float n = 0.0f;
	float b = 0.0f;
	while (frame.turn () && (b < qk::VR_AR_SLOTS))
	{
		if (qc::VR_AgArmor_On (e, b) != 0.0f)
		{
			v0.x = 3.0f;
			v0.y = b;
			v0.z = 0.0f;
			ternary = bi::ragdollbone (e, v0, qk::QVR_ARMOR_BEAST);
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		b = b + 1.0f;
	}
	return n;
}

// vr_beastarmour_test.qc:1124
void VR_BMP_Say (Ent e, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BMP_Say);
	float t90 = qc::VR_BMP_Pieces (e);
	bi::bprint (bi::sprintf (qstr::beastmp_s_mask_g_pieces_g,
	                         what,
	                         E (e)->vr_ar_mask,
	                         t90,
	                         E (e)->vr_ar_wear,
	                         E (e)->vr_ar_wear2,
	                         G->vr_ar_debris_made,
	                         E (e)->health));
}

// vr_beastarmour_test.qc:1130
void VR_BMP_Kill (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BMP_Kill);
	e.set (&qfields::health, 2.0f);
	float type = E (e)->vr_ar_type;
	// (the killing blow past its plates)
	e.set (&qfields::vr_ar_type, 0.0f);
	qc::T_Damage (e, G->world, G->world, 5.0f);
	e.set (&qfields::vr_ar_type, type);
}

// vr_beastarmour_test.qc:1139
void VR_BMP_Frame (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BMP_Frame);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (req == 25.0f)
	{
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_bmp_ogre = qc::VR_BAT_SpawnOwn (Ent (p), 1.0f, -40.0f, 170.0f, 0.0f);
		G->vr_bmp_scrag = qc::VR_BAT_SpawnOwn (Ent (p), 2.0f, 40.0f, 150.0f, 0.0f);
		qc::VR_AgArmor_Give (G->vr_bmp_ogre, 2.0f, 1023.0f);
		qc::VR_AgArmor_Give (G->vr_bmp_scrag, 2.0f, 1023.0f);
	}
	else if (((req == 26.0f) && G->vr_bmp_ogre.bits ()) && G->vr_bmp_scrag.bits ())
	{
		qc::VR_AgArmor_Break (G->vr_bmp_ogre, 10.0f);
		qc::VR_AgArmor_Break (G->vr_bmp_scrag, 13.0f);
		float t90 = qc::VR_AgArmor_Bit (0.0f);
		G->vr_bmp_ogre.set (&qfields::vr_ar_wear, t90);
	}
	else if (((req == 27.0f) && G->vr_bmp_ogre.bits ()) && G->vr_bmp_scrag.bits ())
	{
		qc::VR_BMP_Kill (G->vr_bmp_ogre);
		qc::VR_BMP_Kill (G->vr_bmp_scrag);
	}
	if (G->vr_bmp_ogre.bits () && G->vr_bmp_scrag.bits ())
	{
		qc::VR_BMP_Say (G->vr_bmp_ogre, qstr::ogre);
		qc::VR_BMP_Say (G->vr_bmp_scrag, qstr::scrag);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
