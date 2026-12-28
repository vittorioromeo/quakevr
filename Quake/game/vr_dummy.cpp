// vr_dummy.cpp -- the game code of QuakeC's vr_dummy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_dummy.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_axestick.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int vr_dummy_board = 2693;
constexpr int classname = 28;
constexpr int vr_dummy_streak_damage = 2688;
constexpr int vr_dummy_lean_x = 2682;
constexpr int vr_dummy_lean_z = 2684;
constexpr int nextthink = 46;
constexpr int vr_dummy_pose_x = 2714;
constexpr int angles = 19;
constexpr int vr_dummy_home_z = 2678;
constexpr int origin_z = 12;
constexpr int target = 90;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Dummy_Facing = 4638;
constexpr int VR_Dummy_ProjectileName = 4639;
constexpr int VR_Dummy_HandName = 4640;
constexpr int VR_Dummy_Speed = 4641;
constexpr int VR_Dummy_Kind = 4642;
constexpr int VR_Dummy_RegionName = 4643;
constexpr int VR_Dummy_Part = 4644;
constexpr int VR_Dummy_HitPoint = 4645;
constexpr int VR_Dummy_FullHealth = 4646;
constexpr int VR_Dummy_Health = 4647;
constexpr int VR_Dummy_Name = 4648;
constexpr int VR_IsDummy = 4649;
constexpr int VR_Dummy_Wanted = 4650;
constexpr int VR_Dummy_Bar = 4651;
constexpr int VR_Dummy_ShowBoard = 4652;
constexpr int VR_Dummy_HealthThink = 4653;
constexpr int VR_Dummy_Hit = 4654;
constexpr int VR_DamageNumber = 4655;
constexpr int VR_Dummy_Victim = 4656;
constexpr int VR_Dummy_Reach = 4657;
constexpr int VR_Dummy_Windup = 4658;
constexpr int VR_Dummy_NextWindup = 4659;
constexpr int VR_Dummy_WindUp = 4660;
constexpr int VR_Dummy_Strike = 4661;
constexpr int VR_Dummy_ReplayEvent = 4662;
constexpr int VR_Dummy_Replay = 4663;
constexpr int VR_Dummy_Attack = 4664;
constexpr int VR_Dummy_AttackFrame = 4665;
constexpr int vr_dummy_pain = 4666;
constexpr int vr_dummy_die = 4667;
constexpr int vr_dummy_think = 4668;
constexpr int VR_Dummy_Setup = 4669;
constexpr int VR_Dummy_Place = 4670;
constexpr int VR_Dummy_Keep = 4671;
constexpr int VR_Dummy_Blocked = 4672;
constexpr int VR_Dummy_Retype = 4673;
constexpr int VR_Dummy_RetypeAll = 4674;
constexpr int VR_Dummy_Return = 4675;
constexpr int VR_Dummy_Die = 4676;
constexpr int VR_Dummy_Killed = 4677;
constexpr int vr_dummy_start = 4678;
constexpr int vr_dummy = 4679;
constexpr int vr_dummy_attack_toggle_show = 4680;
constexpr int vr_dummy_attack_toggle_think = 4681;
constexpr int vr_dummy_attack_toggle_use = 4682;
constexpr int vr_dummy_attack_toggle = 4683;
constexpr int VR_Dummy_Nearest = 4684;
constexpr int SUB_Null = 879;
constexpr int superspike_touch = 2889;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_dummy.qc:76
glm::vec3 VR_Dummy_Facing (Ent e)
{
	const FnFrame frame (fnum::VR_Dummy_Facing);
	return E (e)->vr_dummy_angles + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (e)->vr_dummy_turn);
}

// vr_dummy.qc:85
Str VR_Dummy_ProjectileName (Ent e)
{
	QCPP_FN (VR_Dummy_ProjectileName);
	int ternary;
	int c = E (e)->classname.id ();
	if (QCPP_SEQ (c, QS ("missile")))
	{
		return QS ("rocket");
	}
	if (QCPP_SEQ (c, QS ("MultiRocket")))
	{
		return QS ("multi-rocket");
	}
	if (QCPP_SEQ (c, QS ("grenade")))
	{
		return QS ("grenade");
	}
	if (QCPP_SEQ (c, QS ("MiniGrenade")) || QCPP_SEQ (c, QS ("MultiGrenade")))
	{
		return QS ("multi-grenade");
	}
	if (QCPP_SEQ (c, QS ("proximity_grenade")))
	{
		return QS ("proximity mine");
	}
	if (QCPP_SEQ (c, QS ("spike")))
	{
		if (E (e)->touch == game::Fn (fnum::superspike_touch))
		{
			ternary = QS ("super nail").id ();
			return Str (ternary);
		}
		ternary = QS ("nail").id ();
		return Str (ternary);
	}
	if (QCPP_SEQ (c, QS ("lava_spike")))
	{
		return QS ("lava nail");
	}
	if (QCPP_SEQ (c, QS ("vr_burn")))
	{
		return QS ("fire");
	}
	if (QCPP_SEQ (c, QS ("plasma")))
	{
		return QS ("plasma bolt");
	}
	if (QCPP_SEQ (c, QS ("hiplaser")))
	{
		return QS ("laser");
	}
	if (QCPP_SEQ (c, QS ("hook")))
	{
		return QS ("grappling hook");
	}
	if (QCPP_SEQ (c, QS ("thrown_weapon")))
	{
		return bi::sprintf (QS ("thrown %s"), E (e)->netname.bits ());
	}
	if (QCPP_SEQ (c, QS ("")))
	{
		return QS ("something");
	}
	return Str (c);
}

// vr_dummy.qc:104
Str VR_Dummy_HandName (float xHand)
{
	QCPP_FN (VR_Dummy_HandName);
	int ternary;
	if (xHand == qc::VR_HAND_FOOT)
	{
		return Str (PR_SetEngineString ("foot")); // (kickmelee2: the kick's foot)
	}
	if (xHand == qk::cVR_OffHand)
	{
		ternary = QS ("off hand").id ();
		return Str (ternary);
	}
	ternary = QS ("main hand").id ();
	return Str (ternary);
}

// vr_dummy.qc:110
float VR_Dummy_Speed (Ent e)
{
	const FnFrame frame (fnum::VR_Dummy_Speed);
	float t0 = qbi::vlen (E (e)->velocity);
	return t0 / qc::VRMetersToUnits ();
}

// vr_dummy.qc:116
Str VR_Dummy_Kind (Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_FN (VR_Dummy_Kind);
	float t6, t20;
	int ternary_77515, ternary_77518, ternary_77519, b, ternary_77526;
	glm::vec3 orange = glm::vec3 (1.0f, 0.600000024f, 0.150000006f);
	glm::vec3 cyan = glm::vec3 (0.400000006f, 0.899999976f, 1.0f);
	G->vr_dummy_colour = glm::vec3 (1.0f, 1.0f, 1.0f);
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		G->vr_dummy_colour = glm::vec3 (1.0f, 0.349999994f, 0.25f);
		if (inflictor == attacker)
		{
			return bi::sprintf (QS ("explosion: %s"),
			                    (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f
			                        ? QS ("discharge").id ()
			                        : E (attacker)->classname.id ());
		}
		int t90 = qc::VR_Dummy_ProjectileName (inflictor).id ();
		return bi::sprintf (QS ("explosion: %s"), QF (t90));
	}
	if (G->hit_kind == qk::QVR_HITKIND_HEADBUTT)
	{
		G->vr_dummy_colour = orange;
		float lunge = qbi::vlen (E (attacker)->headbutt_max_vec);
		float threshold = qbi::max_ (0.300000012f, qbi::cvar_hget (G->cvarh_vr_headbutt_speed));
		return bi::sprintf (QS ("headbutt, %.1f m/s (x%.2f)"), lunge, qbi::min_ (3.0f, lunge / threshold));
	}
	if (G->hit_kind == qk::QVR_HITKIND_BASH)
	{
		G->vr_dummy_colour = orange;
		float ternary_77512 = G->hit_hand >= 0.0f ? G->hit_hand : qk::cVR_MainHand;
		t6 = (E (attacker)->weapon * (ternary_77512 != 0.0f)) + (E (attacker)->weapon2 * (ternary_77512 == 0.0f));
		float ternary_77513 = G->hit_hand >= 0.0f ? G->hit_hand : qk::cVR_MainHand;
		float t9 = qc::WeaponNameOf (t6,
		                             (E (attacker)->weaponflags * (ternary_77513 != 0.0f)) +
		                                 (E (attacker)->weaponflags2 * (ternary_77513 == 0.0f)))
		               .bits ();
		int bash = bi::sprintf (QS ("bash with the %s, %s"),
		                        t9,
		                        G->vr_bash_both != 0.0f ? QS ("two hands").id () : QS ("one hand").id ())
		               .id ();
		if (G->vr_bash_counter != 0.0f)
		{
			t6 = bi::sprintf (QS ("counter %s (x%.2f)"), bash, G->vr_bash_counter).bits ();
			ternary_77515 = QI (t6);
		}
		else
		{
			ternary_77515 = bash;
		}
		bash = ternary_77515;
		if (G->vr_bash_exhaust_dmg > 0.0f)
		{
			t6 = bi::sprintf (QS ("%s, exhausted (damage x%.2f, knockback x%.2f)"), bash, G->vr_bash_exhaust_dmg, G->vr_bash_exhaust_push)
			         .bits ();
			return Str (QI (t6));
		}
		return Str (bash);
	}
	if (G->hit_kind == qk::QVR_HITKIND_SHOVE)
	{
		G->vr_dummy_colour = orange;
		if (G->hit_hand >= 0.0f)
		{
			int t92 = qc::VR_Dummy_HandName (G->hit_hand).id ();
			t6 = bi::sprintf (QS ("shove with the %s"), QF (t92)).bits ();
			ternary_77518 = QI (t6);
		}
		else
		{
			ternary_77518 = QS ("shove with both hands").id ();
		}
		int shove = ternary_77518;
		if (G->vr_bash_counter != 0.0f)
		{
			t6 = bi::sprintf (QS ("counter %s (x%.2f)"), shove, G->vr_bash_counter).bits ();
			ternary_77519 = QI (t6);
		}
		else
		{
			ternary_77519 = shove;
		}
		shove = ternary_77519;
		if (G->vr_bash_exhaust_dmg > 0.0f)
		{
			t6 = bi::sprintf (QS ("%s, exhausted (damage x%.2f, knockback x%.2f)"), shove, G->vr_bash_exhaust_dmg, G->vr_bash_exhaust_push)
			         .bits ();
			return Str (QI (t6));
		}
		return Str (shove);
	}
	if (G->hit_kind == qk::QVR_HITKIND_MELEE)
	{
		G->vr_dummy_colour = orange;
		float wid = (E (attacker)->weapon * (G->hit_hand != 0.0f)) + (E (attacker)->weapon2 * (G->hit_hand == 0.0f));
		if (G->hit_hand == qc::VR_HAND_FOOT)
		{
			wid = 0.0f; // (kickmelee2: the kick's foot, unarmed)
		}
		{
			const SelfScope selfScope (attacker);
			b = qc::VR_Blow (game::self (), G->hit_hand).ofs ();
		}
		int what = qc::VR_Melee_KindName (E (b)->mh_kind, E (b)->mh_thing).id ();
		if (QI (QCPP_SNE (E (b)->mh_way, QS (""))))
		{
			what = bi::sprintf (QS ("%s (%s)"), what, E (b)->mh_way.bits ()).id ();
		}
		if (wid == WID_FIST)
		{
			if (qc::VR_Carry_IsHolding (attacker, G->hit_hand) != 0.0f)
			{
				// blades2: a blade carried (the loose bayonet) is named as one: its thrust is a blade's stab, not a fist's
				const Ent held = qc::VR_Carry_Held (attacker, G->hit_hand);
				if (held != G->world && qvr::axestick::bladeHow (held.ed ()) > 0)
					what = bi::sprintf (QS ("%s with %s"), what, game::Str::engine ("a loose blade in hand").bits ()).id ();
				else
					what = bi::sprintf (QS ("%s with a box in hand"), what).id ();
			}
		}
		else
		{
			int t93 = qc::WeaponIdToWeaponName (wid).id ();
			what = bi::sprintf (QS ("%s, %s"), QF (t93), what).id ();
		}
		if (QI (QCPP_SNE (E (b)->mh_part, QS (""))))
		{
			what = bi::sprintf (QS ("%s with %s"), what, E (b)->mh_part.bits ()).id ();
		}
		int t94 = qc::VR_Dummy_HandName (G->hit_hand).id ();
		what = bi::sprintf (QS ("melee: %s, %s, %.1f m/s (x%.2f)"), what, QF (t94), E (b)->mh_dmgspeed, E (b)->mh_strength)
		           .id ();
		if (E (b)->mh_counter > 0.0f)
		{
			// after a parry (vr_counter)
			what = bi::sprintf (QS ("%s, counter x%.2f"), what, E (b)->mh_counter).id ();
		}
		if (E (b)->mh_exhaust > 0.0f)
		{
			// short of stamina (vr_strike_stamina)
			what = bi::sprintf (QS ("%s, exhausted x%.2f"), what, E (b)->mh_exhaust).id ();
		}
		return Str (what);
	}
	if (G->hit_kind == qk::QVR_HITKIND_SHOT)
	{
		int weapon = G->hit_weapon.id ();
		if (QCPP_SEQ (weapon, QS ("")))
		{
			if (G->hit_hand >= 0.0f)
			{
				t20 = (E (attacker)->weapon * (G->hit_hand != 0.0f)) + (E (attacker)->weapon2 * (G->hit_hand == 0.0f));
				t20 = qc::WeaponNameOf (t20,
				                        (E (attacker)->weaponflags * (G->hit_hand != 0.0f)) +
				                            (E (attacker)->weaponflags2 * (G->hit_hand == 0.0f)))
				          .bits ();
				ternary_77526 = QI (t20);
			}
			else
			{
				ternary_77526 = QS ("hitscan").id ();
			}
			weapon = ternary_77526;
		}
		return bi::sprintf (QS ("weapon fire: %s"), weapon);
	}
	if (isVRMelee != 0.0f)
	{
		G->vr_dummy_colour = orange;
		// a flat-screen player's swing
		return QS ("melee");
	}
	if ((inflictor == attacker) || (inflictor == G->world))
	{
		if ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			return QS ("hit");
		}
		return bi::sprintf (QS ("%s's attack"), E (attacker)->classname.bits ());
	}
	if (QCPP_SEQ (E (inflictor)->classname, QS ("thrown_weapon")))
	{
		G->vr_dummy_colour = cyan;
		float t95 = qc::VR_Dummy_Speed (inflictor);
		return bi::sprintf (QS ("thrown weapon: %s, %.1f m/s"), E (inflictor)->netname.bits (), t95);
	}
	t20 = E (inflictor)->vr_grenade;
	float t21 = E (inflictor)->vr_gren_set;
	t20 = t20 && t21;
	if (QI (t20))
	{
		t21 = !E (inflictor)->vr_deflect_time;
	}
	t20 = t20 && t21;
	if (QI (t20))
	{
		t21 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	if (t20 && t21)
	{
		G->vr_dummy_colour = glm::vec3 (0.5f, 1.0f, 0.5f);
		// (vr_grenade.qc; before a thrown box's)
		return bi::sprintf (QS ("caught and thrown %s"), E (inflictor)->classname.bits ());
	}
	if (E (inflictor)->vr_gib != 0.0f)
	{
		G->vr_dummy_colour = cyan;
		int gib = QCPP_SEQ (bi::substring (E (inflictor)->classname, 0.0f, 8.0f).id (), QS ("monster_"))
		              ? QS ("head").id ()
		              : QS ("gib").id ();
		return bi::sprintf (QS ("thrown %s, %.1f m/s"), gib, qc::VR_Dummy_Speed (inflictor));
	}
	t20 = E (inflictor)->carry_use.bits ();
	if (QI (t20))
	{
		t21 = !E (inflictor)->vr_grenade;
	}
	if (t20 && t21)
	{
		G->vr_dummy_colour = cyan;
		float t97 = qc::VR_Dummy_Speed (inflictor);
		return bi::sprintf (QS ("thrown box (%s), %.1f m/s"), E (inflictor)->classname.bits (), t97);
	}
	if (E (inflictor)->vr_deflect_time > 0.0f && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		G->vr_dummy_colour = glm::vec3 (0.5f, 1.0f, 0.5f);
		return bi::sprintf (QS ("deflected %s"), E (inflictor)->classname.bits ());
	}
	if ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		int t98 = qc::VR_Dummy_ProjectileName (inflictor).id ();
		return bi::sprintf (QS ("weapon fire: %s"), QF (t98));
	}
	int t99 = qc::VR_Dummy_ProjectileName (inflictor).id ();
	return bi::sprintf (QS ("%s of %s"), QF (t99), E (attacker)->classname.bits ());
}

// vr_dummy.qc:268
Str VR_Dummy_RegionName (float xRegion)
{
	QCPP_FN (VR_Dummy_RegionName);
	if (xRegion == 1.0f)
	{
		return QS ("head");
	}
	if (xRegion == 2.0f)
	{
		return QS ("limb");
	}
	if (xRegion == 3.0f)
	{
		return QS ("legs");
	}
	return QS ("body");
}

// vr_dummy.qc:277
Str VR_Dummy_Part (Ent targ, float isVRMelee)
{
	QCPP_FN (VR_Dummy_Part);
	float t0;
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		return QS ("");
	}
	if (qc::VR_Hit_Pellets () > 0.0f)
	{
		t0 = qc::VR_Hit_Pellets ();
		int ternary = qc::VR_Hit_Pellets () == 1.0f ? QS ("").id () : QS ("s").id ();
		int s = bi::sprintf (QS (", %d pellet%s"), t0, ternary).id ();
		if (G->hit_pelparts.x > 0.0f)
		{
			float t90 = qc::PositionalDamageFactor (1.0f);
			s = bi::sprintf (QS ("%s, %d head (x%.2f)"), s, G->hit_pelparts.x, t90).id ();
			G->vr_dummy_colour = glm::vec3 (1.0f, 0.850000024f, 0.200000003f);
		}
		if (G->hit_pelparts.y > 0.0f)
		{
			float t91 = qc::PositionalDamageFactor (2.0f);
			s = bi::sprintf (QS ("%s, %d limb (x%.2f)"), s, G->hit_pelparts.y, t91).id ();
		}
		if (G->hit_pelparts.z > 0.0f)
		{
			float t92 = qc::PositionalDamageFactor (3.0f);
			s = bi::sprintf (QS ("%s, %d legs (x%.2f)"), s, G->hit_pelparts.z, t92).id ();
		}
		return Str (s);
	}
	if ((isVRMelee || (G->hit_kind == qk::QVR_HITKIND_BASH)) || (G->hit_kind == qk::QVR_HITKIND_SHOVE))
	{
		if (qc::VR_Hit_On (targ) && (G->hit_zone >= 0.0f))
		{
			// if(hit_zone == VR_REGION_HEAD)
			if (G->hit_zone == 1.0f)
			{
				G->vr_dummy_colour = glm::vec3 (1.0f, 0.850000024f, 0.200000003f);
			}
			t0 = qc::VR_Dummy_RegionName (G->hit_zone).bits ();
			return bi::sprintf (QS (", %s (x%.2f)"), t0, qc::PositionalDamageFactor (G->hit_zone));
		}
		if (qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)) && qvne (G->hit_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			float region = qc::PositionalRegion (targ, G->hit_pos, G->hit_dir);
			if (region >= 0.0f)
			{
				int t94 = qc::VR_Dummy_RegionName (region).id ();
				return bi::sprintf (QS (", at the %s"), QF (t94));
			}
		}
		return QS ("");
	}
	if (qc::VR_Hit_On (targ) && (G->hit_zone >= 0.0f))
	{
		// if(hit_zone == VR_REGION_HEAD)
		if (G->hit_zone == 1.0f)
		{
			G->vr_dummy_colour = glm::vec3 (1.0f, 0.850000024f, 0.200000003f);
		}
		t0 = qc::VR_Dummy_RegionName (G->hit_zone).bits ();
		return bi::sprintf (QS (", %s (x%.2f)"), t0, qc::PositionalDamageFactor (G->hit_zone));
	}
	return QS ("");
}

// vr_dummy.qc:342
glm::vec3 VR_Dummy_HitPoint (Ent targ, Ent inflictor, Ent attacker)
{
	QCPP_FN (VR_Dummy_HitPoint);
	glm::vec3 p;
	if ((G->hit_kind != qk::QVR_HITKIND_NONE) && qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		p = G->hit_pos;
	}
	else
	{
		if (qc::VR_Hit_On (targ) != 0.0f)
		{
			p = G->hit_at;
		}
		else if ((inflictor != attacker) && (inflictor != G->world))
		{
			p = E (inflictor)->origin;
		}
		else
		{
			p = E (attacker)->origin + E (attacker)->view_ofs;
		}
	}
	p.x = qbi::min_ (E (targ)->absmax.x, qbi::max_ (E (targ)->absmin.x, p.x));
	p.y = qbi::min_ (E (targ)->absmax.y, qbi::max_ (E (targ)->absmin.y, p.y));
	p.z = qbi::min_ (E (targ)->absmax.z, qbi::max_ (E (targ)->absmin.z, p.z));
	return p;
}

// vr_dummy.qc:372
float VR_Dummy_FullHealth (Ent d)
{
	QCPP_FN (VR_Dummy_FullHealth);
	float ternary;
	float h = qbi::cvar_hget (G->cvarh_vr_dummy_health);
	// (the menu: its leftmost step, Its Own, -1 or 0)
	if (h < 1.0f)
	{
		ternary = E (d)->vr_dummy_own_health;
		return ternary;
	}
	ternary = qbi::rint (h);
	return ternary;
}

// vr_dummy.qc:379
void VR_Dummy_Health (Ent d)
{
	const FnFrame frame (fnum::VR_Dummy_Health);
	float full = qc::VR_Dummy_FullHealth (d);
	if (full != E (d)->vr_dummy_hpmax)
	{
		d.set (&qfields::vr_dummy_hpmax, full);
		d.set (&qfields::vr_dummy_hp, full);
	}
}

// vr_dummy.qc:390
Str VR_Dummy_Name (Ent d)
{
	QCPP_FN (VR_Dummy_Name);
	qc::VR_Dummy_Type (E (d)->vr_dummy_enemy);
	return G->vr_dt_name;
}

// vr_dummy.qc:397
float VR_IsDummy (Ent e)
{
	const FnFrame frame (fnum::VR_IsDummy);
	return E (e)->vr_dummy_kind > 0.0f;
}

// vr_dummy.qc:405
float VR_Dummy_Wanted ()
{
	QCPP_FN (VR_Dummy_Wanted);
	int ternary, ternary_77501;
	float t = qbi::rint (qbi::cvar_hget (G->cvarh_vr_dummy_type));
	if ((t < 0.0f) || (t >= qk::VR_DUMMY_TYPES))
	{
		t = 0.0f;
	}
	if (!QI (qc::VR_Dummy_Available (t)))
	{
		if (G->vr_dummy_warned != (t + 1.0f))
		{
			G->vr_dummy_warned = t + 1.0f;
			qc::VR_Dummy_Type (t);
			if (G->vr_dt_pack == 1.0f)
			{
				ternary = QS ("Scourge of Armagon").id ();
			}
			else
			{
				if (G->vr_dt_pack == 3.0f)
				{
					ternary_77501 = QS ("Dawn of the Machine").id ();
				}
				else
				{
					ternary_77501 = QS ("Dissolution of Eternity").id ();
				}
				ternary = ternary_77501;
			}
			bi::bprint (bi::sprintf (QS ("Training dummy: the %s needs %s; a grunt instead\n"), G->vr_dt_name, ternary));
		}
		t = 0.0f;
	}
	return t;
}

// vr_dummy.qc:427
Str VR_Dummy_Bar (float xFrac)
{
	QCPP_FN (VR_Dummy_Bar);
	float n = xFrac > 0.0f ? qbi::max_ (1.0f, qbi::rint (xFrac * qk::VR_DUMMY_BAR_CELLS)) : 0.0f;
	int s = QS ("").id ();
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_DUMMY_BAR_CELLS))
	{
		float c = 139.0f;
		if (i < n)
		{
			c = 11.0f;
		}
		bi::sprintf (QS ("%c"), c);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		i = i + 1.0f;
	}
	return Str (s);
}

// vr_dummy.qc:445
void VR_Dummy_ShowBoard (Ent d, float xDead)
{
	QCPP_FN (VR_Dummy_ShowBoard);
	float t0;
	int text;
	if (!QI (E (d)->vr_dummy_board))
	{
		QSETF (d, fld::vr_dummy_board, 340751, 1.0f + bi::worldtext_hmake ());
		bi::worldtext_hsethalign (E (d)->vr_dummy_board - 1.0f, 1.0f);
		bi::worldtext_hsetscale (E (d)->vr_dummy_board - 1.0f, 0.300000012f);
		d.set (&qfields::vr_dummy_board_hp, -1.0f);
		d.set (&qfields::vr_dummy_board_z, -100000.0f);
		d.set (&qfields::vr_dummy_board_yaw, -1000.0f);
	}
	float wth = E (d)->vr_dummy_board - 1.0f;
	float shown = qbi::ceil (E (d)->vr_dummy_hp);
	if (xDead != 0.0f)
	{
		shown = -2.0f;
	}
	else
	{
		if (!QI (qbi::cvar_hget (G->cvarh_vr_dummy_healthbar)))
		{
			shown = -3.0f;
		}
	}
	if ((shown != E (d)->vr_dummy_board_hp) || ((shown >= 0.0f) && (E (d)->vr_dummy_hpmax != E (d)->vr_dummy_board_max)))
	{
		d.set (&qfields::vr_dummy_board_hp, shown);
		d.set (&qfields::vr_dummy_board_max, E (d)->vr_dummy_hpmax);
		if (shown == -2.0f)
		{
			int t90 = qc::VR_Dummy_Name (d).id ();
			text = bi::sprintf (QS ("%s\nkilled\n(stands again)"), QF (t90)).id ();
		}
		else if (shown == -3.0f)
		{
			int t91 = qc::VR_Dummy_Name (d).id ();
			text = bi::sprintf (QS ("Training dummy: %s\n(damage in the console)"), QF (t91)).id ();
		}
		else
		{
			I (OFS_RETURN) = qc::VR_Dummy_Name (d).id ();
			F (OFS_PARM0) = E (d)->vr_dummy_hp / E (d)->vr_dummy_hpmax;
			t0 = F (OFS_RETURN);
			QCPP_CALL (340821, 1, game::entry<qc::VR_Dummy_Bar>);
			text = bi::sprintf (QS ("%s\n%s\n%g / %g"), t0, F (OFS_RETURN), shown, E (d)->vr_dummy_hpmax).id ();
		}
		bi::worldtext_hsettext (wth, Str (text));
	}
	// (a stand-in has its box)
	int t3 = QI (E (d)->maxs.z);
	float z = (E (d)->vr_dummy_home.z + QF (t3)) + 17.0f;
	if (z != E (d)->vr_dummy_board_z)
	{
		d.set (&qfields::vr_dummy_board_z, z);
		glm::vec3 at = E (d)->vr_dummy_home;
		at.z = z;
		bi::worldtext_hsetpos (wth, at);
	}
	float yaw = E (d)->vr_dummy_angles.y;
	float best = 100000.0f;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && (p != G->world.ofs ()))
	{
		glm::vec3 to = E (p)->origin - E (d)->vr_dummy_home;
		to.z = 0.0f;
		t0 = qbi::vlen (to) < best;
		if (QI (t0))
		{
			t3 = QI (qbi::vlen (to) > 1.0f);
		}
		if (t0 && QF (t3))
		{
			best = qbi::vlen (to);
			yaw = bi::vectoyaw (to);
		}
		p = bi::find (Ent (p), fld::classname, QS ("player")).ofs ();
	}
	float off = bi::anglemod (yaw - E (d)->vr_dummy_board_yaw);
	if ((off > 4.0f) && (off < 356.0f))
	{
		d.set (&qfields::vr_dummy_board_yaw, yaw);
		bi::worldtext_hsetangles (wth, glm::vec3 (0.0f, 1.0f, 0.0f) * (yaw + 180.0f));
	}
}

// vr_dummy.qc:520
void VR_Dummy_HealthThink (Ent d)
{
	QCPP_FN (VR_Dummy_HealthThink);
	qc::VR_Dummy_Health (d);
	float regen = qbi::cvar_hget (G->cvarh_vr_dummy_regen);
	if (((E (d)->vr_dummy_hp < E (d)->vr_dummy_hpmax) && (regen > 0.0f)) && (G->time - E (d)->vr_dummy_hit_time) >= regen)
	{
		d.set (&qfields::vr_dummy_hp,
		       qbi::min_ (E (d)->vr_dummy_hpmax,
		                  E (d)->vr_dummy_hp + ((E (d)->vr_dummy_hpmax * 0.0500000007f) / qk::VR_DUMMY_REFILL)));
	}
	qc::VR_Dummy_ShowBoard (d, 0.0f);
}

// vr_dummy.qc:538
float VR_Dummy_Hit (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_FN (VR_Dummy_Hit);
	float judged;
	glm::vec3 oldForward = G->v_forward;
	glm::vec3 oldRight = G->v_right;
	glm::vec3 oldUp = G->v_up;
	int kind = qc::VR_Dummy_Kind (inflictor, attacker, isVRMelee).id ();
	int part = qc::VR_Dummy_Part (targ, isVRMelee).id ();
	glm::vec3 at = qc::VR_Dummy_HitPoint (targ, inflictor, attacker);
	float shown = qbi::rint (damage * 10.0f) / 10.0f;
	if ((G->time - E (targ)->vr_dummy_streak_time) > 1.0f)
	{
		targ.set (&qfields::vr_dummy_streak_hits, 0.0f);
		targ.set (&qfields::vr_dummy_streak_damage, 0.0f);
	}
	targ.set (&qfields::vr_dummy_streak_time, G->time);
	targ.set (&qfields::vr_dummy_streak_hits, E (targ)->vr_dummy_streak_hits + 1.0f);
	int t4 = QCPP_ADDRESS (targ, fld::vr_dummy_streak_damage, 340962);
	QCPP_STOREP (t4, QI (E (targ)->vr_dummy_streak_damage + damage));
	int streak = QS ("").id ();
	if (E (targ)->vr_dummy_streak_hits > 1.0f)
	{
		streak = bi::sprintf (QS (" [%d hits: %g]"),
		                      E (targ)->vr_dummy_streak_hits,
		                      qbi::rint (E (targ)->vr_dummy_streak_damage * 10.0f) / 10.0f)
		             .id ();
	}
	qc::VR_Dummy_Health (targ);
	float gruntLeft = E (targ)->vr_dummy_hp;
	float t0 = E (targ)->health > 0.0f;
	if (QI (t0))
	{
		t4 = QI (E (targ)->health < qk::VR_DUMMY_HEALTH);
	}
	if (t0 && QF (t4))
	{
		gruntLeft = qbi::min_ (gruntLeft, E (targ)->health);
	}
	t0 = gruntLeft > 0.0f;
	if (QI (t0))
	{
		t4 = QI (gruntLeft - qbi::ceil (damage));
		t4 = QI (QF (t4) <= 0.0f);
	}
	float lethal = t0 && QF (t4);
	float killed = qbi::cvar_hget (G->cvarh_vr_dummy_gib) && lethal;
	targ.set (&qfields::vr_dummy_hp, qbi::max_ (0.0f, gruntLeft - qbi::ceil (damage)));
	targ.set (&qfields::vr_dummy_hit_time, G->time);
	int decap = QS ("").id ();
	if (isVRMelee && (G->hit_kind == qk::QVR_HITKIND_MELEE) && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		{
			const SelfScope selfScope (attacker);
			judged = qc::VR_Decap_Judge (game::self (), targ, G->hit_hand);
		}
		if ((judged > 0.0f) || ((judged == 0.0f) && G->vr_decap_judge_zone))
		{
			decap = bi::sprintf (QS (" - %s (%s)"),
			                     judged != 0.0f ? QS ("would behead").id () : QS ("would not behead").id (),
			                     G->vr_decap_judge_why)
			            .id ();
		}
	}
	int hpText = bi::sprintf (QS (" - health %g/%g%s"),
	                          E (targ)->vr_dummy_hp,
	                          E (targ)->vr_dummy_hpmax,
	                          killed != 0.0f ? QS (" - killed").id ()
	                                         : (lethal != 0.0f ? QS (" - would kill").id () : QS ("").id ()))
	                 .id ();
	int line = bi::sprintf (QS ("Dummy: %g damage - %s%s%s%s%s\n"), shown, kind, part, streak, hpText, decap).id ();
	if ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		qc::sprint (attacker, Str (line));
	}
	else
	{
		bi::dprint (Str (line));
	}
	at.x = at.x + (qc::crandom () * 3.0f);
	at.y = at.y + (qc::crandom () * 3.0f);
	bi::ftos (shown);
	F (OFS_PARM0) = 0.5f;
	F (OFS_PARM1) = damage / 160.0f;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (341092, 2, 57); // min
	bi::floattext (at, Str (QI (t0)), G->vr_dummy_colour, 0.449999988f + F (OFS_RETURN));
	if (killed != 0.0f)
	{
		qc::VR_Dummy_Die (targ.ofs (), gruntLeft);
		G->v_forward = oldForward;
		G->v_right = oldRight;
		G->v_up = oldUp;
		return 1.0f;
	}
	glm::vec3 dir = G->hit_dir;
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		dir = E (targ)->origin -
		      (inflictor != G->world ? (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f : E (attacker)->origin);
	}
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	bi::makevectors (qc::VR_Dummy_Facing (targ));
	float lean = qbi::min_ (15.0f, 3.0f + (damage * 0.25f));
	t0 = E (targ)->vr_dummy_lean.x - (qdot (dir, G->v_forward) * lean);
	QSETF (targ, fld::vr_dummy_lean_x, 341139, t0);
	t0 = E (targ)->vr_dummy_lean.z + (qdot (dir, G->v_right) * lean);
	QSETF (targ, fld::vr_dummy_lean_z, 341145, t0);
	QSETF (targ, fld::vr_dummy_lean_x, 341153, qbi::min_ (20.0f, qbi::max_ (-20.0f, E (targ)->vr_dummy_lean.x)));
	QSETF (targ, fld::vr_dummy_lean_z, 341161, qbi::min_ (20.0f, qbi::max_ (-20.0f, E (targ)->vr_dummy_lean.z)));
	{
		const SelfScope selfScope2 (targ);
		QCALLD (E (G->self)->th_pain, attacker, damage);
	}
	targ.set (&qfields::health, qk::VR_DUMMY_HEALTH);
	G->hit_targ = G->world;
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
	return 0.0f;
}

// vr_dummy.qc:657
void VR_DamageNumber (Ent targ, Ent inflictor, Ent attacker, float xTake, float xSaved, float isVRMelee)
{
	QCPP_FN (VR_DamageNumber);
	int ternary_77524;
	float t0 = !qbi::cvar_hget (G->cvarh_vr_debug_damage_numbers);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_IsDummy (targ);
	}
	if (t0 || F (OFS_RETURN))
	{
		return;
	}
	glm::vec3 oldForward = G->v_forward;
	glm::vec3 oldRight = G->v_right;
	glm::vec3 oldUp = G->v_up;
	int kind = qc::VR_Dummy_Kind (inflictor, attacker, isVRMelee).id ();
	int part = qc::VR_Dummy_Part (targ, isVRMelee).id ();
	glm::vec3 at = qc::VR_Dummy_HitPoint (targ, inflictor, attacker);
	float shown = qbi::rint (xTake * 10.0f) / 10.0f;
	int what = E (targ)->classname.id ();
	int state = QS ("").id ();
	if ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		what = targ == attacker ? QS ("yourself").id () : QS ("you").id ();
	}
	if (xSaved < 0.0f)
	{
		if ((E (targ)->vr_corpse == 2.0f) || E (targ)->vr_corpse_dying)
		{
			what = bi::sprintf (QS ("corpse of %s"), E (targ)->classname.bits ()).id ();
		}
		else if (E (targ)->vr_cratekind == 3.0f)
		{
			what = QS ("crate piece").id ();
		}
		else if (E (targ)->vr_gib != 0.0f)
		{
			what = QCPP_SEQ (bi::substring (E (targ)->classname, 0.0f, 8.0f).id (), QS ("monster_"))
			           ? QS ("head").id ()
			           : QS ("gib").id ();
		}
	}
	else
	{
		t0 = qbi::rint ((E (targ)->health - xTake) * 10.0f) / 10.0f;
		if (xSaved > 0.0f)
		{
			float t3 = bi::sprintf (QS (", armour took %g"), xSaved).bits ();
			ternary_77524 = QI (t3);
		}
		else
		{
			ternary_77524 = QS ("").id ();
		}
		state = bi::sprintf (QS (" (%g left%s)"), t0, ternary_77524).id ();
	}
	int line = bi::sprintf (QS ("Damage: %g to %s%s - %s%s\n"), shown, what, state, kind, part).id ();
	if ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		qc::sprint (attacker, Str (line));
	}
	if (((float)((int)E (targ)->flags & (int)qk::FL_CLIENT)) && (targ != attacker))
	{
		qc::sprint (targ, Str (line));
	}
	if (!(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) && !(float)((int)E (targ)->flags & (int)qk::FL_CLIENT))
	{
		// monsters' blows on each other, a trap's
		bi::dprint (Str (line));
	}
	if (!QI ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT)))
	{
		at.x = at.x + (qc::crandom () * 3.0f);
		at.y = at.y + (qc::crandom () * 3.0f);
		bi::ftos (shown);
		F (OFS_PARM0) = 0.5f;
		F (OFS_PARM1) = xTake / 160.0f;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (341318, 2, 57); // min
		bi::floattext (at, Str (QI (t0)), G->vr_dummy_colour, 0.449999988f + F (OFS_RETURN));
	}
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
}

// vr_dummy.qc:761
Ent VR_Dummy_Victim (Ent d, float xReach)
{
	QCPP_FN (VR_Dummy_Victim);
	int best = G->world.ofs ();
	float bestDist = xReach;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && p)
	{
		float dist = qbi::vlen (E (p)->origin - E (d)->origin);
		if ((E (p)->health > 0.0f) && E (p)->takedamage && !(float)((int)E (p)->flags & (int)qk::FL_NOTARGET) &&
		    (dist <= bestDist))
		{
			best = p;
			bestDist = dist;
		}
		p = bi::find (Ent (p), fld::classname, QS ("player")).ofs ();
	}
	return Ent (best);
}

// vr_dummy.qc:780
float VR_Dummy_Reach ()
{
	QCPP_FN (VR_Dummy_Reach);
	F (OFS_PARM0) = G->cvarh_vr_dummy_attack_reach;
	QCPP_BUILTIN (341364, 1, 241); // cvar_hget
	F (OFS_PARM0) = 16.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (341367, 2, 58); // max
	F (OFS_PARM0) = 150.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (341370, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_dummy.qc:785
float VR_Dummy_Windup ()
{
	QCPP_FN (VR_Dummy_Windup);
	F (OFS_PARM0) = G->cvarh_vr_dummy_attack_windup;
	QCPP_BUILTIN (341373, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.100000001f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (341376, 2, 58); // max
	F (OFS_PARM0) = 2.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (341379, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_dummy.qc:791
float VR_Dummy_NextWindup (float xBlow)
{
	QCPP_FN (VR_Dummy_NextWindup);
	float jitter = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dummy_attack_jitter));
	float period = qbi::cvar_hget (G->cvarh_vr_dummy_attack_period) + (qc::crandom () * jitter);
	// return xBlow + max(VR_DUMMY_FOLLOW + 0.1, period - VR_Dummy_Windup());
	return xBlow + qbi::max_ (0.5f, period - qc::VR_Dummy_Windup ());
}

// vr_dummy.qc:799
void VR_Dummy_WindUp (Ent self, int xVictim, float xReplay)
{
	QCPP_FN (VR_Dummy_WindUp);
	float ternary;
	int ternary_77502;
	self.set (&qfields::vr_dummy_atk_phase, 1.0f);
	self.set (&qfields::vr_dummy_atk_start, G->time);
	if (xReplay != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		float t90 = qc::VR_Dummy_Windup ();
		ternary = G->time + t90;
	}
	self.set (&qfields::vr_dummy_atk_at, ternary);
	self.set (&qfields::vr_dummy_atk_victim, Ent (xVictim));
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_DIMLIGHT));
	qc::sound (self, qk::CHAN_WEAPON, QS ("vr/dummy_windup.wav"), 1.0f, qk::ATTN_NORM);
	qc::VR_Motion_Event (QS ("strike"), QS ("windup"), -1.0f, 0.0f, self->origin, self, QS (""));
	if (xReplay != 0.0f)
	{
		ternary_77502 = QS (" (replay)").id ();
	}
	else
	{
		float t91 = qc::VR_Dummy_Windup ();
		ternary_77502 = bi::sprintf (QS (", the blow in %.2f s"), t91).id ();
	}
	bi::dprint (bi::sprintf (QS ("dummy: winds up%s (%.2f)\n"), ternary_77502, G->time));
}

// vr_dummy.qc:812
void VR_Dummy_Strike (Ent xVictim, float xDamage)
{
	QCPP_FN (VR_Dummy_Strike);
	game::self ().set (&qfields::vr_dummy_atk_phase, 2.0f);
	game::self ().set (&qfields::vr_dummy_atk_start, G->time);
	game::self ().set (&qfields::vr_dummy_atk_at, G->time + qk::VR_DUMMY_FOLLOW);
	game::self ().set (&qfields::effects, E (G->self)->effects - (float)((int)E (G->self)->effects & (int)qk::EF_DIMLIGHT));
	qc::VR_SoundVaried (G->self, qk::CHAN_WEAPON, QS ("knight/sword1.wav"), 1.0f, qk::ATTN_NORM);
	if (xVictim == G->world)
	{
		qc::VR_Motion_Event (QS ("strike"), QS ("miss"), -1.0f, 0.0f, E (G->self)->origin, G->self, QS (""));
		bi::dprint (bi::sprintf (QS ("dummy: misses: nobody within reach (%.2f)\n"), G->time));
		return;
	}
	game::self ().set (&qfields::vr_dummy_striking, 1.0f);
	game::self ().set (&qfields::deathtype, QS ("was beaten by the training dummy"));
	qc::T_Damage (xVictim, G->self, G->self, xDamage);
	game::self ().set (&qfields::vr_dummy_striking, 0.0f);
	game::self ().set (&qfields::deathtype, game::Str (I (616)));
	float parried = G->vr_parried;
	int how = QS ("").id ();
	if (parried == 1.0f)
	{
		how = QS ("parried").id ();
	}
	else if (parried == 2.0f)
	{
		how = QS ("parried with the arms").id ();
	}
	qc::VR_Motion_Event (QS ("strike"), QS ("blow"), -1.0f, xDamage, E (G->self)->origin, G->self, Str (how));
	int t0 = QI (qbi::vlen (E (xVictim)->origin - E (G->self)->origin));
	int ternary = QI (QCPP_SNE (how, QS (""))) ? QI (bi::sprintf (QS (": %s"), how).bits ()) : QS ("").id ();
	bi::dprint (bi::sprintf (QS ("dummy: strikes %s for %g, %.0f units away%s (%.2f)\n"),
	                         E (xVictim)->netname.bits (),
	                         xDamage,
	                         t0,
	                         ternary,
	                         G->time));
	if (parried != 0.0f)
	{
		QSETF (G->self, fld::vr_dummy_lean_x, 341543, qbi::min_ (20.0f, E (G->self)->vr_dummy_lean.x + 14.0f));
	}
}

// vr_dummy.qc:853
void VR_Dummy_ReplayEvent ()
{
	QCPP_FN (VR_Dummy_ReplayEvent);
	float what = E (G->self)->vr_dummy_replay_what;
	game::self ().set (&qfields::vr_dummy_replay_what, 0.0f);
	int p = qc::VR_Dummy_Victim (G->self, 100000.0f).ofs ();
	if (what == 1.0f)
	{
		qc::VR_Dummy_WindUp (game::self (), p, 1.0f);
		return;
	}
	if ((what == 2.0f) && (p != G->world.ofs ()))
	{
		game::self ().set (&qfields::vr_dummy_atk_victim, Ent (p));
		qc::VR_Dummy_Strike (Ent (p), E (G->self)->vr_dummy_replay_damage);
		return;
	}
	qc::VR_Dummy_Strike (G->world, 0.0f);
}

// vr_dummy.qc:875
void VR_Dummy_Replay (float xWhat, float xDamage)
{
	QCPP_FN (VR_Dummy_Replay);
	if (!QI (qc::VR_IsDummy (G->self)))
	{
		return;
	}
	if (E (G->self)->vr_dummy_replay_what != 0.0f)
	{
		// (two before a think: the first now)
		qc::VR_Dummy_ReplayEvent ();
	}
	game::self ().set (&qfields::vr_dummy_replay_what, xWhat);
	game::self ().set (&qfields::vr_dummy_replay_damage, xDamage);
	game::self ().set (&qfields::nextthink, G->time);
}

// vr_dummy.qc:891
void VR_Dummy_Attack ()
{
	QCPP_FN (VR_Dummy_Attack);
	float u;
	if (E (G->self)->vr_dummy_replay_what != 0.0f)
	{
		qc::VR_Dummy_ReplayEvent ();
	}
	float live = qbi::cvar_hget (G->cvarh_vr_dummy_attacks) != 0.0f;
	if (!QI (live))
	{
		if (E (G->self)->vr_dummy_atk_live != 0.0f)
		{
			game::self ().set (&qfields::vr_dummy_atk_live, 0.0f);
			if ((E (G->self)->vr_dummy_atk_phase == 1.0f) && E (G->self)->vr_dummy_atk_at)
			{
				game::self ().set (&qfields::vr_dummy_atk_phase, 0.0f);
				game::self ().set (&qfields::effects,
				                   E (G->self)->effects - (float)((int)E (G->self)->effects & (int)qk::EF_DIMLIGHT));
			}
		}
	}
	else if (!QI (E (G->self)->vr_dummy_atk_live))
	{
		game::self ().set (&qfields::vr_dummy_atk_live, 1.0f);
		// the first wind-up a second after it's turned on
		game::self ().set (&qfields::vr_dummy_atk_next, G->time + 1.0f);
	}
	float reach = qc::VR_Dummy_Reach ();
	int near_ = G->world.ofs ();
	if (live != 0.0f)
	{
		near_ = qc::VR_Dummy_Victim (G->self, reach).ofs ();
	}
	if ((E (G->self)->vr_dummy_atk_phase == 1.0f) && E (G->self)->vr_dummy_atk_at)
	{
		if (G->time >= E (G->self)->vr_dummy_atk_at)
		{
			int v = E (G->self)->vr_dummy_atk_victim.ofs ();
			if ((E (v)->health <= 0.0f) || !E (v)->takedamage || (qbi::vlen (E (v)->origin - E (G->self)->origin) > reach))
			{
				v = G->world.ofs ();
			}
			qc::VR_Dummy_Strike (Ent (v), qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dummy_attack_damage)));
			F (OFS_RETURN) = qc::VR_Dummy_NextWindup (G->time);
			game::self ().set (&qfields::vr_dummy_atk_next, F (OFS_RETURN));
			// the blow on time
		}
		else
		{
			game::self ().set (&qfields::nextthink, qbi::min_ (E (G->self)->nextthink, E (G->self)->vr_dummy_atk_at));
		}
	}
	else if (E (G->self)->vr_dummy_atk_phase == 2.0f)
	{
		if (G->time >= E (G->self)->vr_dummy_atk_at)
		{
			game::self ().set (&qfields::vr_dummy_atk_phase, 0.0f);
		}
	}
	else if ((E (G->self)->vr_dummy_atk_phase == 0.0f) && live)
	{
		if (near_ == G->world.ofs ())
		{
			game::self ().set (&qfields::vr_dummy_atk_next,
			                   qbi::max_ (E (G->self)->vr_dummy_atk_next, G->time + qk::VR_DUMMY_SETTLE));
		}
		else if (G->time >= E (G->self)->vr_dummy_atk_next)
		{
			qc::VR_Dummy_WindUp (game::self (), near_, 0.0f);
		}
	}
	float turn = 0.0f;
	int face = near_;
	if (E (G->self)->vr_dummy_atk_phase != 0.0f)
	{
		face = E (G->self)->vr_dummy_atk_victim.ofs ();
	}
	if (face != G->world.ofs ())
	{
		bi::vectoyaw (E (face)->origin - E (G->self)->origin);
		turn = bi::anglemod ((F (OFS_RETURN) - E (G->self)->vr_dummy_angles.y) + 180.0f) - 180.0f;
	}
	if (turn != E (G->self)->vr_dummy_turn)
	{
		// float step = VR_DUMMY_TURN_SPEED * 0.05;
		float step = 15.0f;
		float d = bi::anglemod ((turn - E (G->self)->vr_dummy_turn) + 180.0f) - 180.0f;
		if (qbi::fabs (d) <= step)
		{
			game::self ().set (&qfields::vr_dummy_turn, turn);
		}
		else
		{
			game::self ().set (&qfields::vr_dummy_turn, E (G->self)->vr_dummy_turn + (d > 0.0f ? step : 0.0f - step));
		}
	}
	if (E (G->self)->vr_dummy_atk_phase == 1.0f)
	{
		float t0 = G->time - E (G->self)->vr_dummy_atk_start;
		u = qbi::min_ (1.0f, t0 / qc::VR_Dummy_Windup ());
		QSETF (G->self, fld::vr_dummy_pose_x, 341757, 12.0f * u);
		return;
	}
	if (E (G->self)->vr_dummy_atk_phase == 2.0f)
	{
		u = qbi::min_ (1.0f, (G->time - E (G->self)->vr_dummy_atk_start) / qk::VR_DUMMY_FOLLOW);
		if (u < 0.25f)
		{
			QSETF (G->self, fld::vr_dummy_pose_x, 341774, -22.0f * (u / 0.25f));
			return;
		}
		QSETF (G->self, fld::vr_dummy_pose_x, 341781, -22.0f * (1.0f - ((u - 0.25f) / 0.75f)));
		return;
	}
	QSETF (G->self, fld::vr_dummy_pose_x, 341784, 0.0f);
}

// vr_dummy.qc:1014
float VR_Dummy_AttackFrame (Ent self)
{
	QCPP_FN (VR_Dummy_AttackFrame);
	float u;
	float wind = qbi::max_ (1.0f, qbi::floor ((G->vr_dt_atks * 4.0f) / 9.0f));
	float blow = qbi::max_ (1.0f, G->vr_dt_atks - wind);
	if (self->vr_dummy_atk_phase == 1.0f)
	{
		float t0 = G->time - self->vr_dummy_atk_start;
		u = qbi::min_ (1.0f, t0 / qc::VR_Dummy_Windup ());
		return G->vr_dt_atk + qbi::min_ (wind - 1.0f, qbi::floor (u * wind));
	}
	u = qbi::min_ (1.0f, (G->time - self->vr_dummy_atk_start) / qk::VR_DUMMY_FOLLOW);
	return G->vr_dt_atk + qbi::min_ (G->vr_dt_atks - 1.0f, wind + qbi::min_ (blow - 1.0f, qbi::floor (u * blow)));
}

// vr_dummy.qc:1032
void vr_dummy_pain (Ent self, Ent, float)
{
	QCPP_FN (vr_dummy_pain);
	int ternary;
	qc::VR_Dummy_Type (self->vr_dummy_enemy);
	self.set (&qfields::vr_dummy_painframe, G->vr_dt_pains > 0.0f);
	if (self->pain_finished < G->time)
	{
		if ((qbi::random () < 0.5f) || QCPP_SEQ (G->vr_dt_snd2, QS ("")))
		{
			ternary = G->vr_dt_snd1.id ();
		}
		else
		{
			ternary = G->vr_dt_snd2.id ();
		}
		int snd = ternary;
		if (QI (QCPP_SNE (snd, QS (""))))
		{
			qc::sound (self, qk::CHAN_VOICE, Str (snd), 1.0f, qk::ATTN_NORM);
		}
		self.set (&qfields::pain_finished, G->time + 0.600000024f);
	}
}

// vr_dummy.qc:1049
void vr_dummy_die (Ent self)
{
	QCPP_FN (vr_dummy_die);
	self.set (&qfields::health, qk::VR_DUMMY_HEALTH);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
}

// vr_dummy.qc:1057
void vr_dummy_think ()
{
	QCPP_FN (vr_dummy_think);
	QSETF (G->self, fld::nextthink, 341873, G->time + 0.0500000007f);
	float wanted = qc::VR_Dummy_Wanted ();
	if (((wanted != E (G->self)->vr_dummy_enemy) && !E (G->self)->vr_dummy_atk_phase) &&
	    qc::VR_Dummy_Retype (G->self, wanted, 0.0f))
	{
		// (self is gone)
		return;
	}
	qc::VR_Dummy_HealthThink (G->self);
	// (its frames)
	qc::VR_Dummy_Type (E (G->self)->vr_dummy_enemy);
	if (E (G->self)->vr_dummy_atk_phase || E (G->self)->vr_dummy_atk_live || E (G->self)->vr_dummy_turn ||
	    E (G->self)->vr_dummy_replay_what || qbi::cvar_hget (G->cvarh_vr_dummy_attacks))
	{
		qc::VR_Dummy_Attack ();
	}
	if (E (G->self)->vr_dummy_atk_phase != 0.0f)
	{
		float t91 = qc::VR_Dummy_AttackFrame (game::self ());
		game::self ().set (&qfields::frame, t91);
		// (a hit's lean still shows)
		game::self ().set (&qfields::vr_dummy_painframe, 0.0f);
	}
	else if (E (G->self)->vr_dummy_painframe != 0.0f)
	{
		game::self ().set (&qfields::frame, (G->vr_dt_pain + E (G->self)->vr_dummy_painframe) - 1.0f);
		game::self ().set (&qfields::vr_dummy_painframe, E (G->self)->vr_dummy_painframe + 1.0f);
		if (E (G->self)->vr_dummy_painframe > G->vr_dt_pains)
		{
			game::self ().set (&qfields::vr_dummy_painframe, 0.0f);
		}
	}
	else
	{
		float f = qbi::floor (G->time * 10.0f);
		game::self ().set (&qfields::frame, (G->vr_dt_stand + f) - (qbi::floor (f / G->vr_dt_stands) * G->vr_dt_stands));
	}
	QSETV3 (G->self, fld::vr_dummy_lean_x, 341948, E (G->self)->vr_dummy_lean * 0.800000012f);
	if (qbi::vlen (E (G->self)->vr_dummy_lean) < 0.300000012f)
	{
		QSETV3 (G->self, fld::vr_dummy_lean_x, 341954, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	QSETV (OFS_RETURN, qc::VR_Dummy_Facing (G->self));
	QSETV3 (G->self, fld::angles, 341962, (QV (OFS_RETURN) + E (G->self)->vr_dummy_lean) + E (G->self)->vr_dummy_pose);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (qvne (E (G->self)->origin, E (G->self)->vr_dummy_home))
	{
		bi::setorigin (G->self, E (G->self)->vr_dummy_home);
	}
}

// vr_dummy.qc:1122
void VR_Dummy_Setup (float xType)
{
	QCPP_FN (VR_Dummy_Setup);
	if (!QI (qc::VR_Dummy_Make (xType)))
	{
		// (cannot be: VR_Dummy_Wanted's are available)
		return;
	}
	game::self ().set (&qfields::vr_dummy_enemy, xType);
	game::self ().set (&qfields::vr_dummy_kind, xType + 1.0f);
	game::self ().set (&qfields::vr_dummy_th_die, E (G->self)->th_die);
	game::self ().set (&qfields::vr_dummy_th_pain, E (G->self)->th_pain);
	game::self ().set (&qfields::vr_dummy_movetype, E (G->self)->movetype);
	game::self ().set (&qfields::vr_dummy_own_health, E (G->self)->health);
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::health, qk::VR_DUMMY_HEALTH);
	game::self ().set (&qfields::max_health, qk::VR_DUMMY_HEALTH);
	float t90 = qc::VR_Dummy_FullHealth (G->self);
	game::self ().set (&qfields::vr_dummy_hpmax, t90);
	game::self ().set (&qfields::vr_dummy_hp, E (G->self)->vr_dummy_hpmax);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	// a target like a monster (bashes, throw aim); not counted
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_MONSTER));
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	game::self ().set (&qfields::netname, QS ("training dummy"));
	game::self ().set (&qfields::th_pain, game::Fn (fnum::vr_dummy_pain));
	game::self ().set (&qfields::th_die, game::Fn (fnum::vr_dummy_die));
	game::self ().set (&qfields::frame, G->vr_dt_stand);
	game::self ().set (&qfields::think, game::Fn (fnum::vr_dummy_think));
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// vr_dummy.qc:1153
void VR_Dummy_Place (Ent self)
{
	QCPP_FN (VR_Dummy_Place);
	self.set (&qfields::vr_dummy_home, self->origin);
	QSETF (self, fld::vr_dummy_home_z, 342039, self->vr_dummy_floor - self->mins.z);
	self.set (&qfields::angles, self->vr_dummy_angles);
	bi::setorigin (self, self->vr_dummy_home);
}

// vr_dummy.qc:1162
void VR_Dummy_Keep (Ent n, Ent d)
{
	QCPP_FN (VR_Dummy_Keep);
	n.set (&qfields::vr_dummy_floor, E (d)->vr_dummy_floor);
	n.set (&qfields::vr_dummy_home, E (d)->vr_dummy_home);
	n.set (&qfields::vr_dummy_angles, E (d)->vr_dummy_angles);
	n.set (&qfields::vr_dummy_enemy, E (d)->vr_dummy_enemy);
	n.set (&qfields::vr_dummy_board, E (d)->vr_dummy_board);
	n.set (&qfields::vr_dummy_board_hp, E (d)->vr_dummy_board_hp);
	n.set (&qfields::vr_dummy_board_max, E (d)->vr_dummy_board_max);
	n.set (&qfields::vr_dummy_board_yaw, E (d)->vr_dummy_board_yaw);
	n.set (&qfields::vr_dummy_board_z, E (d)->vr_dummy_board_z);
	d.set (&qfields::vr_dummy_board, 0.0f);
	bi::setorigin (n, E (d)->vr_dummy_home);
}

// vr_dummy.qc:1179
float VR_Dummy_Blocked (glm::vec3 xAt, glm::vec3 xMins, glm::vec3 xMaxs, Ent xSelf)
{
	QCPP_FN (VR_Dummy_Blocked);
	bi::tracebox (xAt, xMins, xMaxs, xAt, 0.0f, xSelf);
	// return trace_ent != world && (trace_ent.flags & (FL_CLIENT | FL_MONSTER)) && trace_ent.health > 0; // (not a body)
	return (G->trace_ent != G->world) && (float)((int)E (G->trace_ent)->flags & (int)40.0f) &&
	       (E (G->trace_ent)->health > 0.0f);
}

// vr_dummy.qc:1188
float VR_Dummy_Retype (Ent d, float xType, float xForce)
{
	QCPP_FN (VR_Dummy_Retype);
	int n = bi::spawn ().ofs ();
	qc::VR_Dummy_Keep (Ent (n), d);
	// (its name changes)
	Ent (n).set (&qfields::vr_dummy_board_hp, -1.0f);
	// (out of the new one's way)
	d.set (&qfields::solid, qk::SOLID_NOT);
	bi::setorigin (d, E (d)->origin);
	int oldSelf = G->self.ofs ();
	G->self = Ent (n);
	qc::VR_Dummy_Setup (xType);
	qc::VR_Dummy_Place (game::self ());
	if (!xForce && qc::VR_Dummy_Blocked (E (G->self)->vr_dummy_home, E (G->self)->mins, E (G->self)->maxs, G->self))
	{
		d.set (&qfields::vr_dummy_board, E (G->self)->vr_dummy_board);
		d.set (&qfields::solid, qk::SOLID_SLIDEBOX);
		bi::setorigin (d, E (d)->origin);
		bi::remove (G->self);
		G->self = Ent (oldSelf);
		return 0.0f;
	}
	bi::remove (d);
	bi::dprint (bi::sprintf (QS ("dummy: stands as %s (%s)\n"), G->vr_dt_name, G->vr_dt_class));
	G->self = Ent (oldSelf);
	return 1.0f;
}

// vr_dummy.qc:1217
void VR_Dummy_RetypeAll ()
{
	QCPP_FN (VR_Dummy_RetypeAll);
	float wanted = qc::VR_Dummy_Wanted ();
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = qc::VR_IsDummy (Ent (e));
		if (t0 && (t0 != 0.0f) && (E (e)->vr_dummy_enemy != wanted) && !E (e)->vr_dummy_atk_phase)
		{
			qc::VR_Dummy_Retype (Ent (e), wanted, 1.0f);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// vr_dummy.qc:1231
void VR_Dummy_Return ()
{
	QCPP_FN (VR_Dummy_Return);
	if (qc::VR_Dummy_Blocked (E (G->self)->vr_dummy_home, E (G->self)->mins, E (G->self)->maxs, G->self) != 0.0f)
	{
		game::self ().set (&qfields::nextthink, G->time + 0.25f);
		return;
	}
	game::self ().set (&qfields::vr_dummy_board_hp, -1.0f);
	qc::VR_Dummy_Setup (qc::VR_Dummy_Wanted ());
	qc::VR_Dummy_Place (game::self ());
	qc::spawn_tfog (E (G->self)->origin);
}

// vr_dummy.qc:1251
void VR_Dummy_Die (int d, float xHealth)
{
	QCPP_FN (VR_Dummy_Die);
	int n = bi::spawn ().ofs ();
	Ent (n).set (&qfields::classname, QS ("vr_dummy_gibbed"));
	// (its board, showing it killed)
	qc::VR_Dummy_Keep (Ent (n), Ent (d));
	// (not solid: the room it needs to stand again)
	bi::setsize (Ent (n), E (d)->mins, E (d)->maxs);
	qc::VR_Dummy_ShowBoard (Ent (n), 1.0f);
	Ent (n).set (&qfields::think, game::Fn (fnum::VR_Dummy_Return));
	Ent (n).set (&qfields::nextthink, G->time + qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_dummy_gib_respawn)));
	int t92 = qc::VR_Dummy_Name (Ent (d)).id ();
	bi::dprint (bi::sprintf (QS ("dummy: killed as its enemy, %s (%g health before the blow); stands again in %.1f s\n"),
	                         QF (t92),
	                         xHealth,
	                         E (n)->nextthink - G->time));
	Ent (d).set (&qfields::vr_dummy_kind, 0.0f);
	Ent (d).set (&qfields::vr_dummy_dead, 1.0f);
	Ent (d).set (&qfields::health, xHealth);
	Ent (d).set (&qfields::max_health, E (d)->vr_dummy_own_health);
	Ent (d).set (&qfields::th_die, E (d)->vr_dummy_th_die);
	Ent (d).set (&qfields::th_pain, E (d)->vr_dummy_th_pain);
	Ent (d).set (&qfields::movetype, E (d)->vr_dummy_movetype);
	Ent (d).set (&qfields::angles, qc::VR_Dummy_Facing (Ent (d)));
	Ent (d).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (its death code's frames take over: never vr_dummy_think again)
	Ent (d).set (&qfields::think, game::Fn (fnum::SUB_Null));
	Ent (d).set (&qfields::nextthink, 0.0f);
	Ent (d).set (&qfields::vr_dummy_painframe, 0.0f);
	QSETV3 (d, fld::vr_dummy_lean_x, 342259, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (d).set (&qfields::vr_dummy_atk_phase, 0.0f);
	Ent (d).set (&qfields::vr_dummy_atk_live, 0.0f);
	Ent (d).set (&qfields::vr_dummy_turn, 0.0f);
	Ent (d).set (&qfields::vr_dummy_replay_what, 0.0f);
	// (a wind-up's glow)
	Ent (d).set (&qfields::effects, E (d)->effects - (float)((int)E (d)->effects & (int)qk::EF_DIMLIGHT));
}

// vr_dummy.qc:1286
float VR_Dummy_Killed (Ent d)
{
	QCPP_FN (VR_Dummy_Killed);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_dummy_gib)))
	{
		d.set (&qfields::health, qk::VR_DUMMY_HEALTH);
		return 0.0f;
	}
	if (E (d)->th_die != game::Fn (fnum::vr_dummy_die))
	{
		d.set (&qfields::vr_dummy_th_die, E (d)->th_die);
	}
	qc::VR_Dummy_Die (d.ofs (), E (d)->health);
	return 1.0f;
}

// vr_dummy.qc:1302
void vr_dummy_start (Ent self)
{
	QCPP_FN (vr_dummy_start);
	QSETF (self, fld::origin_z, 342295, self->origin.z + 1.0f);
	bi::droptofloor ();
	self.set (&qfields::vr_dummy_floor, self->origin.z + self->mins.z);
	qc::VR_Dummy_Place (self);
	qc::VR_Dummy_ShowBoard (self, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::vr_dummy_think));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

/*QUAKED vr_dummy (1 0.5 0) (-12 -12 -24) (12 12 27)
Quake VR: a training dummy that cannot be hurt and reports every hit: the damage, the kind of blow and where it struck,
in the attacker's console and as numbers rising from it. It stands as the enemy chosen in the menu (vr_dummy_type: a
grunt by default), with its health over its head. Not counted as a monster.
*/
// vr_dummy.qc:1319
void vr_dummy ()
{
	QCPP_FN (vr_dummy);
	qc::monster_army_precache ();
	// its attacks (vr_dummy_attacks)
	bi::precache_sound (QS ("vr/dummy_windup.wav"));
	bi::precache_sound (QS ("knight/sword1.wav"));
	// (a grunt's: here for fgdgen.py, the editor's model)
	bi::setmodel (G->self, QS ("progs/soldier.mdl"));
	game::self ().set (&qfields::vr_dummy_angles, E (G->self)->angles);
	qc::VR_Dummy_Setup (qc::VR_Dummy_Wanted ());
	game::self ().set (&qfields::think, game::Fn (fnum::vr_dummy_start));
	game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.100000001f));
}

// vr_dummy.qc:1340
void vr_dummy_attack_toggle_show (Ent self)
{
	QCPP_FN (vr_dummy_attack_toggle_show);
	int ternary;
	float on = qbi::cvar_hget (G->cvarh_vr_dummy_attacks) != 0.0f;
	if (on != self->vr_dummy_label_shown)
	{
		self.set (&qfields::vr_dummy_label_shown, on);
		if (on != 0.0f)
		{
			ternary = QS ("dummy\nattacks\non").id ();
		}
		else
		{
			ternary = QS ("dummy\nattacks\noff").id ();
		}
		bi::worldtext_hsettext (self->vr_dummy_label, Str (ternary));
	}
	int b = self->enemy.ofs ();
	if (((b != G->world.ofs ()) && (E (b)->state == qk::STATE_BOTTOM || E (b)->state == qk::STATE_DOWN)) &&
	    E (b)->frame != on)
	{
		Ent (b).set (&qfields::frame, on);
	}
}

// vr_dummy.qc:1356
void vr_dummy_attack_toggle_think (Ent self)
{
	QCPP_FN (vr_dummy_attack_toggle_think);
	float ternary;
	if (self->enemy == G->world)
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::target, self->targetname));
	}
	qc::vr_dummy_attack_toggle_show (self);
	if ((self->enemy != G->world) && (E (self->enemy)->state != qk::STATE_BOTTOM))
	{
		ternary = 0.00999999978f;
	}
	else
	{
		ternary = 0.100000001f;
	}
	self.set (&qfields::nextthink, G->time + ternary);
}

// vr_dummy.qc:1367
void vr_dummy_attack_toggle_use (Ent self)
{
	QCPP_FN (vr_dummy_attack_toggle_use);
	float on = qbi::cvar_hget (G->cvarh_vr_dummy_attacks) == 0.0f;
	bi::cvar_set (QS ("vr_dummy_attacks"), Str (on != 0.0f ? QS ("1").id () : QS ("0").id ()));
	qc::vr_dummy_attack_toggle_show (self);
	if (!QI ((float)((int)E (G->activator)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (!QI (on))
	{
		qc::centerprint (G->activator, QS ("Dummy attacks OFF"));
		return;
	}
	qc::centerprint (G->activator, QS ("Dummy attacks ON"));
	float t0 = qbi::cvar_hget (G->cvarh_vr_dummy_attack_damage);
	float t1 = qbi::cvar_hget (G->cvarh_vr_dummy_attack_period);
	float t2 = qbi::cvar_hget (G->cvarh_vr_dummy_attack_jitter);
	float t3 = qc::VR_Dummy_Reach ();
	F (OFS_RETURN) = qc::VR_Dummy_Windup ();
	bi::sprintf (QS ("Dummy attacks on: a blow of %g every %g s (give or take %g) within %g units, after a %g s wind-up (Gameplay > Parry, Bash and Headbutt)\n"),
	             t0,
	             t1,
	             t2,
	             t3,
	             F (OFS_RETURN));
	qc::sprint (G->activator, Str (QI (F (OFS_RETURN))));
}

/*QUAKED vr_dummy_attack_toggle (1 0.5 0) (-8 -8 -8) (8 8 8)
Quake VR: the switch of the training dummies' attacks (vr_dummy_attacks: parry practice). Used by the button whose
target it is, it turns them on or off, and it shows which on a label at its origin ("angle": the way the label
faces, as a func_worldtext_banner's; "worldtext_scale", 0.75 if not given). The button stays lit while they're on.
Not saved: off at every map load.
*/
// vr_dummy.qc:1393
void vr_dummy_attack_toggle (Ent self)
{
	QCPP_FN (vr_dummy_attack_toggle);
	float ternary;
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::use, game::Fn (fnum::vr_dummy_attack_toggle_use));
	bi::worldtext_hmake ();
	self.set (&qfields::vr_dummy_label, F (OFS_RETURN));
	self.set (&qfields::vr_dummy_label_shown, -1.0f);
	bi::worldtext_hsetpos (self->vr_dummy_label, self->origin);
	bi::worldtext_hsetangles (self->vr_dummy_label, self->angles + glm::vec3 (0.0f, 180.0f, 0.0f));
	bi::worldtext_hsethalign (self->vr_dummy_label, 1.0f);
	if (self->worldtext_scale != 0.0f)
	{
		ternary = self->worldtext_scale;
	}
	else
	{
		ternary = 0.75f;
	}
	bi::worldtext_hsetscale (self->vr_dummy_label, ternary);
	qc::vr_dummy_attack_toggle_show (self);
	self.set (&qfields::think, game::Fn (fnum::vr_dummy_attack_toggle_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_dummy.qc:1415
Ent VR_Dummy_Nearest (Ent p)
{
	QCPP_FN (VR_Dummy_Nearest);
	int best = G->world.ofs ();
	float bestDist = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (qc::VR_IsDummy (Ent (e)) && (qbi::vlen (E (e)->origin - E (p)->origin) < bestDist))
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return Ent (best);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
