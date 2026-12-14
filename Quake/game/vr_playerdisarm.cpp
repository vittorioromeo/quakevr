// vr_playerdisarm.cpp -- the game code of QuakeC's vr_playerdisarm.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_playerdisarm.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PD_Log = 20339;
constexpr int VR_PD_ByOn = 20340;
constexpr int VR_PD_Can = 20341;
constexpr int VR_PD_On = 20342;
constexpr int VR_PD_Holder = 20343;
constexpr int VR_PD_Meet = 20344;
constexpr int VR_PD_Struck = 20345;
constexpr int VR_PD_Add = 20346;
constexpr int VR_PD_DisarmSound = 20347;
constexpr int VR_Player_Disarm = 20348;
constexpr int VR_PD_Disarm = 20349;
constexpr int VR_PD_PvP = 20350;
constexpr int VR_PD_Jolt = 20351;
constexpr int VR_PD_ShotAdd = 20352;
constexpr int VR_PD_Warn = 20353;
constexpr int VR_PD_NearHand = 20354;
constexpr int VR_PD_Shot = 20355;
constexpr int VR_PD_ProjKind = 20356;
constexpr int VR_PD_ProjDamage = 20357;
constexpr int VR_PD_Projectiles = 20358;
constexpr int VR_PD_Frame = 20359;
constexpr int VR_PD_Blow = 20360;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_of_g {72004}; // "a blow of %g"
constexpr game::StrImm a_projectile {57869}; // "a projectile"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fist {57738}; // "fist"
constexpr game::StrImm hand {57368}; // "hand"
constexpr game::StrImm hand_g_g_jolts_chance_2f {71994}; // "hand %g: %g jolts, chance %.2f, rolled %.2f: holds on"
constexpr game::StrImm heavy {71999}; // "heavy "
constexpr game::StrImm heavy_blow {72002}; // "heavy blow"
constexpr game::StrImm holds_on {71996}; // ": holds on"
constexpr game::StrImm knocked_out {71988}; // "knocked out"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm playerdisarm_s_nl {71978}; // "playerdisarm: %s\n"
constexpr game::StrImm playerdisarm_sounds_the_clang_at_s {71982}; // "playerdisarm: sounds: the clang at %s for everyone near, ..."
constexpr game::StrImm playvol_vr_disarm_sting_wav_g {71981}; // "playvol vr/disarm_sting.wav %g\n"
constexpr game::StrImm roll_on_hand_g_1f_damage {71995}; // "roll on hand %g: %.1f damage, chance %.2f, rolled %.2f%s"
constexpr game::StrImm s {54571}; // "s"
constexpr game::StrImm s_0f_damage_chance_2f_rolled {71993}; // "%s: %.0f damage, chance %.2f, rolled %.2f"
constexpr game::StrImm s_1f_1f_of_g {71980}; // "%s: %.1f, %.1f of %g"
constexpr game::StrImm s_1f_1f_of_g_a {71990}; // "%s: %.1f, %.1f of %g a jolt"
constexpr game::StrImm s_1f_cooling_down_2f_s {71883}; // "%s: %.1f, cooling down (%.2f s)"
constexpr game::StrImm s_g_jolt_s_on_hand {71989}; // "%s: %g jolt%s on hand %g (%g of %g)"
constexpr game::StrImm s_on_your_s_hand_g {71992}; // "%s on your %s (hand %g)"
constexpr game::StrImm s_s_blow_of_g_on {72000}; // "%s's blow of %g on your body: too light to jolt"
constexpr game::StrImm s_s_blow_of_g_on_2 {72003}; // "%s's blow of %g on your weapon (hand %g, %.1f units): cha..."
constexpr game::StrImm s_s_hand_g_s_s {71987}; // "%s's hand %g: %s: %s"
constexpr game::StrImm s_s_s_of_g_on {72001}; // "%s's %s of %g on your body"
constexpr game::StrImm s_s_sblow_of_g_on {71998}; // "%s's %sblow of %g on your weapon"
constexpr game::StrImm s_takes_your_weapon_nl {71985}; // "%s takes your weapon!\n"
constexpr game::StrImm shot_1f_damage {71997}; // "shot, %.1f damage"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm the_weapon {71984}; // "the weapon"
constexpr game::StrImm vr_disarm_clang_wav {61157}; // "vr/disarm_clang.wav"
constexpr game::StrImm vr_pd_hand {71979}; // "vr_pd_hand"
constexpr game::StrImm weapon {54574}; // "weapon"
constexpr game::StrImm weapons_ric_g_wav {71885}; // "weapons/ric%g.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
constexpr game::StrImm your_grip_on_your_weapon_loosens {71991}; // "Your grip on your weapon loosens!\n"
constexpr game::StrImm your_hand {71983}; // "your hand"
constexpr game::StrImm your_weapon_is_knocked_out_of {71986}; // "Your weapon is knocked out of your hand!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_playerdisarm.qc:70
void VR_PD_Log (game::Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Log);
	bool t0;
	// if(cvar_hget(cvarh_vr_agrunt_shotdisarm_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_debug) != 0.0f;
	if (t0)
	{
		// bprint(sprintf("playerdisarm: %s\n", s));
		bi::bprint (bi::sprintf (qstr::playerdisarm_s_nl, s));
	}
	// };
}

// vr_playerdisarm.qc:81
float VR_PD_ByOn (Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ByOn);
	float ternary, t0;
	// return (by.flags & FL_CLIENT) ? cvar_hget(cvarh_vr_player_disarm_pvp) : cvar_hget(cvarh_vr_player_disarm);
	if ((float)((int)E (by)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		ternary = t0;
		return ternary;
	}
	ternary = qbi::cvar_hget (G->cvarh_vr_player_disarm);
	return ternary;
}

// vr_playerdisarm.qc:87
float VR_PD_Can (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Can);
	float t0, t1;
	// return (cvar_hget(cvarh_vr_player_disarm) || ((coop || deathmatch) && cvar_hget(cvarh_vr_player_disarm_pvp))) &&
	t0 = qbi::cvar_hget (G->cvarh_vr_player_disarm);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = (G->coop || G->deathmatch) && qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
	}
	t0 = t0 || t1;
	if (QI (t0))
	{
		// (pl.flags & FL_CLIENT) &&
		t1 = (float)((int)E (pl)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// pl.health > 0 && pl.deadflag == DEAD_NO && cvar_hget(cvarh_vr_player_disarm_chance) > 0;
		t1 = E (pl)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (pl)->deadflag == G->cVR_OffHand;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance) > 0.0f;
	}
	return t0 && t1;
}

// vr_playerdisarm.qc:96
float VR_PD_On (Ent pl, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_On);
	float t0;
	// return VR_PD_ByOn(by) && VR_PD_Can(pl);
	t0 = qc::VR_PD_ByOn (by);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_PD_Can (pl);
	}
	return t0 && F (OFS_RETURN);
}

// vr_playerdisarm.qc:102
Ent VR_PD_Holder (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Holder);
	int e, ternary;
	// entity e = h == cVR_MainHand ? pl.vr_pd_main : pl.vr_pd_off;
	if (h == G->TRUE_)
	{
		ternary = E (pl)->vr_pd_main.ofs ();
	}
	else
	{
		ternary = E (pl)->vr_pd_off.ofs ();
	}
	e = ternary;
	// if(e == world)
	if (e == G->world.ofs ())
	{
		// e = spawn();
		e = bi::spawn ().ofs ();
		// e.classname = "vr_pd_hand";
		Ent (e).set (&qfields::classname, qstr::vr_pd_hand);
		// e.owner = pl;
		Ent (e).set (&qfields::owner, pl);
		// e.cnt = h;
		Ent (e).set (&qfields::cnt, h);
		// if(h == cVR_MainHand) { pl.vr_pd_main = e; } else { pl.vr_pd_off = e; }
		if (h == G->TRUE_)
		{
			pl.set (&qfields::vr_pd_main, Ent (e));
			// return e;
			return Ent (e);
		}
		// if(h == cVR_MainHand) { pl.vr_pd_main = e; } else { pl.vr_pd_off = e; }
		pl.set (&qfields::vr_pd_off, Ent (e));
	}
	// return e;
	return Ent (e);
}

// vr_playerdisarm.qc:118
void VR_PD_Meet (Ent pl, glm::vec3 a, glm::vec3 b, float near_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Meet);
	float parts, d, h, t0, t1;
	glm::vec3 hp;
	// vr_pd_hand = -1;
	G->vr_pd_hand = -1.0f;
	// vr_pd_s = 2;
	G->vr_pd_s = 2.0f;
	// vr_pd_gap = 999;
	G->vr_pd_gap = 999.0f;
	// float parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
	parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
	// for(float h = 0; h <= 1; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h <= 1.0f))
			break;
		// if(!VR_Parry_WeaponLine(pl, h)) // (an empty hand, a fist: nothing to knock out)
		t0 = qc::VR_Parry_WeaponLine (pl, h);
		if (!QI (t0))
		{
			// continue;
			// if(parts != 1)
		}
		else
		{
			if (parts != 1.0f)
			{
				// d = VR_AGS_Closest(a, b, vr_parry_butt, vr_parry_end) - VR_AGS_W_RADIUS -
				F (OFS_RETURN) = qc::VR_AGS_Closest (a, b, G->vr_parry_butt, G->vr_parry_end);
				t0 = F (OFS_RETURN) - G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				// cvar_hget(cvarh_vr_agrunt_vol_shot_weapon);
				d = t0 - qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon);
				// if(d <= near && vr_ags_s < vr_pd_s)
				if ((d <= near_) && (G->vr_ags_s < G->vr_pd_s))
				{
					// vr_pd_hand = h;
					G->vr_pd_hand = h;
					// vr_pd_part = 1;
					G->vr_pd_part = 1.0f;
					// vr_pd_s = vr_ags_s;
					G->vr_pd_s = G->vr_ags_s;
					// vr_pd_gap = d;
					G->vr_pd_gap = d;
				}
				// if(parts != 0)
			}
			if (parts != 0.0f)
			{
				// vector hp = VRGetEntHandPos(pl, h);
				hp = (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand));
				// d = VR_AGS_Closest(a, b, hp, hp) - VR_AGS_H_RADIUS - cvar_hget(cvarh_vr_agrunt_vol_shot_hand);
				F (OFS_RETURN) = qc::VR_AGS_Closest (a, b, hp, hp);
				t1 = F (OFS_RETURN) - G->VR_HEAD_MARGIN_;
				d = t1 - qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand);
				// if(d <= near && vr_ags_s < vr_pd_s)
				if ((d <= near_) && (G->vr_ags_s < G->vr_pd_s))
				{
					// vr_pd_hand = h;
					G->vr_pd_hand = h;
					// vr_pd_part = 2;
					G->vr_pd_part = 2.0f;
					// vr_pd_s = vr_ags_s;
					G->vr_pd_s = G->vr_ags_s;
					// vr_pd_gap = d;
					G->vr_pd_gap = d;
				}
				// }
			}
		}
		h = h + 1.0f;
	}
	// };
}

// vr_playerdisarm.qc:159
void VR_PD_Struck (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Struck);
	// if(vr_pd_part == 1)
	if (G->vr_pd_part == 1.0f)
	{
		// particle2(at, '0 0 20', QVR_PARTICLE_PRESET_SPARKS, 2);
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 20.0f), G->AID_LAVA_NAILS_, 2.0f);
	}
	// };
}

// vr_playerdisarm.qc:168
// sysweap (B Dual 6): how firmly `pl` holds the weapon in hand `h` against a PvP disarm, a multiplier of each blow's,
// shot's and jolt's share, a projectile's chance and a grab's pull: 1 a light gun in one hand; half with the other hand
// steadying it (the two-hand bit with the other hand empty, or the other hand on it: weaponanygrip); down to half again
// by its heft (Weapon Weights' Heavy Handling class, 0 light .. 1 the heaviest).
constexpr float pdSupportedHold = 0.5f; // the share left with the other hand steadying it
constexpr float pdHeftHold = 0.5f; // the share the heaviest weapon takes off (heft 1)
float VR_PD_HoldFactor (Ent pl, float h)
{
	QCPP_VM ();
	const float other = h == G->cVR_OffHand ? 1.0f : 0.0f;
	const float wid = h == G->cVR_OffHand ? pl->weapon2 : pl->weapon;
	const float flags = h == G->cVR_OffHand ? pl->weaponflags2 : pl->weaponflags;
	if (wid == 0.0f)
	{
		return 1.0f;
	}
	const bool otherEmpty = (other == G->cVR_OffHand ? pl->weapon2 : pl->weapon) == 0.0f;
	constexpr int bits2hAiming = 1 << 5; // QVR_VRBITS0_2H_AIMING
	const bool supported = otherEmpty && (((int)pl->vrbits0 & bits2hAiming) != 0 || bi::weaponanygrip (pl, other) != 0.0f);
	const float heft = qbi::max_ (0.0f, qbi::min_ (1.0f, bi::weaponheft (qc::WeaponIdToModel (wid, flags))));
	return (supported ? pdSupportedHold : 1.0f) * (1.0f - (pdHeftHold * heft));
}

void VR_PD_Add (Ent pl, float h, float amount, glm::vec3 dir, Ent by, glm::vec3 at, game::Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Add);
	float t0;
	int st;
	amount = amount * qc::VR_PD_HoldFactor (pl, h); // (sysweap: two hands and heft hold it firmer)
	// if(amount <= 0)
	if (amount <= 0.0f)
	{
		// return;
		return;
	}
	// entity st = VR_PD_Holder(pl, h);
	st = qc::VR_PD_Holder (pl, h).ofs ();
	// st.vr_ags_shooter = by;
	Ent (st).set (&qfields::vr_ags_shooter, by);
	// vr_pd_hits = vr_pd_hits + 1;
	G->vr_pd_hits = G->vr_pd_hits + 1.0f;
	// if(!VR_Disarm_Add(st, amount, dir))
	t0 = qc::VR_Disarm_Add (Ent (st), amount, dir);
	if (!QI (t0))
	{
		// VR_PD_Log(sprintf("%s: %.1f, cooling down (%.2f s)", what, amount, st.vr_ags_cool - time));
		qc::VR_PD_Log (game::Str (
		    QI (bi::sprintf (qstr::s_1f_cooling_down_2f_s, what, amount, E (st)->vr_ags_cool - G->time).bits ())));
		// return;
		return;
	}
	// VR_PD_Struck(at);
	qc::VR_PD_Struck (at);
	// max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_damage))));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage);
	F (OFS_RETURN) = qbi::max_ (0.00999999978f, F (OFS_RETURN));
	qc::VR_PD_Log (
	    game::Str (QI (bi::sprintf (qstr::s_1f_1f_of_g, what, amount, E (st)->vr_ags_acc, F (OFS_RETURN)).bits ())));
	// };
}

// vr_playerdisarm.qc:191
void VR_PD_DisarmSound (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_DisarmSound);
	float vol, ternary_77504;
	int at, ternary, ternary_77505;
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_player_disarm_sound)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_sound);
	vol = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	// if(vol <= 0)
	if (vol <= 0.0f)
	{
		// return;
		return;
	}
	// entity at = vr_wpn_dropped != world ? vr_wpn_dropped : pl;
	if (G->vr_wpn_dropped != G->world)
	{
		ternary = G->vr_wpn_dropped.ofs ();
	}
	else
	{
		ternary = pl.ofs ();
	}
	at = ternary;
	// sound(at, at == pl ? CHAN_AUTO : CHAN_BODY, "vr/disarm_clang.wav", vol, ATTN_NORM);
	if (at == pl.ofs ())
	{
		ternary_77504 = G->cVR_OffHand;
	}
	else
	{
		ternary_77504 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	qc::sound (Ent (at), ternary_77504, qstr::vr_disarm_clang_wav, vol, G->TRUE_);
	// if(pl.flags & FL_CLIENT)
	if ((float)((int)E (pl)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// stuffcmd(pl, sprintf("playvol vr/disarm_sting.wav %g\n", vol));
		bi::sprintf (qstr::playvol_vr_disarm_sting_wav_g, vol);
		qc::stuffcmd (pl, game::Str (QI (F (OFS_RETURN))));
	}
	// vr_pd_sounds = vr_pd_sounds + 1;
	G->vr_pd_sounds = G->vr_pd_sounds + 1.0f;
	// at == pl ? "your hand" : "the weapon", pl.netname, h, vol));
	if (at == pl.ofs ())
	{
		ternary_77505 = qstr::your_hand.id ();
	}
	else
	{
		ternary_77505 = qstr::the_weapon.id ();
	}
	bi::dprint (bi::sprintf (qstr::playerdisarm_sounds_the_clang_at_s, ternary_77505, E (pl)->netname.bits (), h, vol));
	// };
}

// vr_playerdisarm.qc:213
float VR_Player_Disarm (Ent v, float vh, Ent taker, float th, glm::vec3 dir, float speed, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Player_Disarm);
	float t8 = F (77530); // (read before written on a path: the VM's slot)
	float ternary, catching, t0, t11, t14;
	int w, ternary_77512;
	glm::vec3 v3, v4;
	// if(!(v.flags & FL_CLIENT) || VRIsHandWeaponless(v, vh))
	t0 = !(float)((int)E (v)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t8 = ((E (v)->weapon * (vh != G->cVR_OffHand)) + (E (v)->weapon2 * (vh == G->cVR_OffHand))) == 0.0f;
	}
	if (t0 || t8)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity oldSelf = self;
	// self = v; // (the hand's getters, the buzz and the drop read self)
	{
		const SelfScope selfScope (v);
		// haptic(vh, 0.0, 0.35, 120, 1.0);
		bi::haptic (vh, 0.0f, 0.349999994f, 120.0f, 1.0f);
		// vr_wpn_dropped = world;
		G->vr_wpn_dropped = G->world;
		// DropWeaponInHandScaled(v, vh, VRGetEntWeapon(v, vh), VRGetEntWeaponFlags(v, vh),
		t11 = (E (v)->weapon * (vh != G->cVR_OffHand)) + (E (v)->weapon2 * (vh == G->cVR_OffHand));
		t14 = (E (v)->weaponflags * (vh != G->cVR_OffHand)) + (E (v)->weaponflags2 * (vh == G->cVR_OffHand));
		// taker ? 0 : max(0, cvar_hget(cvarh_vr_weight_drop_velocity)));
		if (taker)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_weight_drop_velocity));
		}
		qc::DropWeaponInHandScaled (game::self (), v, vh, t11, t14, ternary);

		// A bot selects either hand from its item bits, with the melee fallback in the left hip holster.
		// Dropping clears only the hand. Retire the bot's matching inventory entry before its next selection.
		if (!v->ishuman && v->weapon != t11 && v->weapon2 != t11)
		{
			qc::VR_WeaponUtil_EntDelWeapon (v, t11);
			for (int slot = 0; slot < 6; ++slot)
			{
				const float hs = qc::VR_FlatHolster_Hotspot (slot);
				if (qc::getHolsterWeapon (v, hs) != t11)
					continue;
				qc::setHolsterWeapon (v, hs, 0.0f);
				qc::setHolsterWeaponModel (v, hs, qc::WeaponIdToModel (0.0f, 0.0f));
				qc::setHolsterWeaponFlags (v, hs, 0.0f);
				qc::VRSetEntHolsterWeaponInst (v, hs, G->world);
				break;
			}
		}
		// self = oldSelf;
	}
	// entity w = vr_wpn_dropped;
	w = G->vr_wpn_dropped.ofs ();
	// VR_PD_DisarmSound(v, vh); // (the clang where it left the hand, before a taker takes it)
	qc::VR_PD_DisarmSound (v, vh);
	// if(w && taker)
	if (QF (w) && taker.bits ())
	{
		// setorigin(w, VRGetEntHandPos(taker, th));
		bi::setorigin (Ent (w),
		               (E (taker)->handpos * float (th != G->cVR_OffHand)) +
		                   (E (taker)->offhandpos * float (th == G->cVR_OffHand)));
		// w.velocity = '0 0 0';
		Ent (w).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// w.vr_spin = '0 0 0';
		Ent (w).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		// w.handtouch_ent = taker;
		Ent (w).set (&qfields::handtouch_ent, taker);
		// w.handtouch_hand = th;
		Ent (w).set (&qfields::handtouch_hand, th);
		// float catching = forcegrabCatching;
		catching = G->forcegrabCatching;
		// forcegrabCatching = TRUE; // (taken now, however long ago the grab began)
		G->forcegrabCatching = G->TRUE_;
		// wpnthrow_handtouch_ent(w);
		qc::wpnthrow_handtouch_ent (Ent (w));
		// forcegrabCatching = catching;
		G->forcegrabCatching = catching;
		// else if(w && dir != '0 0 0')
	}
	else if (QF (w) && qvne (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// w.velocity = w.velocity + normalize(dir) * speed * 0.5 + '0 0 60';
		v3 = E (w)->velocity;
		v4 = qbi::normalize (dir) * speed;
		Ent (w).set (&qfields::velocity, (v3 + (v4 * 0.5f)) + glm::vec3 (0.0f, 0.0f, 60.0f));
	}
	// if(taker)
	if (taker)
	{
		// sprint(v, sprintf("%s takes your weapon!\n", taker.netname));
		bi::sprintf (qstr::s_takes_your_weapon_nl, E (taker)->netname.bits ());
		qc::sprint (v, game::Str (QI (F (OFS_RETURN))));
		// else
		// sprint(v, "Your weapon is knocked out of your hand!\n");
	}
	else
	{
		qc::sprint (v, qstr::your_weapon_is_knocked_out_of);
		// VR_PD_Log(sprintf("%s's hand %g: %s: %s", v.netname, vh, why, taker ? "taken" : "knocked out"));
	}
	if (taker)
	{
		ternary_77512 = qstr::taken.id ();
	}
	else
	{
		ternary_77512 = qstr::knocked_out.id ();
	}
	qc::VR_PD_Log (
	    game::Str (QI (bi::sprintf (qstr::s_s_hand_g_s_s, E (v)->netname.bits (), vh, why, ternary_77512).bits ())));
	// return TRUE;
	return G->TRUE_;
}

// vr_playerdisarm.qc:257
void VR_PD_Disarm (Ent pl, float h, glm::vec3 dir, float speed, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Disarm);
	float t6;
	// if(VRIsHandWeaponless(pl, h))
	if ((((E (pl)->weapon * (h != G->cVR_OffHand)) + (E (pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f) != 0.0f)
	{
		// return;
		return;
	}
	// particle2(VRGetEntHandPos(pl, h), '0 0 60', QVR_PARTICLE_PRESET_SPARKS, 12);
	bi::particle2 ((E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 60.0f),
	               G->AID_LAVA_NAILS_,
	               12.0f);
	// sound(pl, CHAN_AUTO, sprintf("weapons/ric%g.wav", 1 + min(2, floor(random() * 3))), 1, ATTN_NORM);
	F (OFS_RETURN) = qbi::floor (qbi::random () * 3.0f);
	t6 = 1.0f + qbi::min_ (2.0f, F (OFS_RETURN));
	bi::sprintf (qstr::weapons_ric_g_wav, t6);
	qc::sound (pl, G->cVR_OffHand, game::Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	// stuffcmd(pl, "bf\n"); // (a flash, as a pickup's)
	qc::stuffcmd (pl, qstr::bf_nl);
	// if(VR_Player_Disarm(pl, h, world, 0, dir, speed, why))
	t6 = qc::VR_Player_Disarm (pl, h, G->world, 0.0f, dir, speed, why) != 0.0f;
	if (QI (t6))
	{
		// vr_pd_disarms = vr_pd_disarms + 1;
		G->vr_pd_disarms = G->vr_pd_disarms + 1.0f;
		// vr_pd_last_hand = h;
		G->vr_pd_last_hand = h;
	}
	// };
}

// vr_playerdisarm.qc:275
float VR_PD_PvP (Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_PvP);
	// return (by.flags & FL_CLIENT) != 0;
	return (float)((int)E (by)->flags & (int)G->FL_CLIENT_) != 0.0f;
}

// vr_playerdisarm.qc:281
void VR_PD_Jolt (Ent pl, float h, float n, glm::vec3 dir, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Jolt);
	float t5 = F (77513); // (read before written on a path: the VM's slot)
	float t8 = F (87401); // (read before written on a path: the VM's slot)
	float t0;
	int st, ternary;
	if (h >= 0.0f)
	{
		n = n * qc::VR_PD_HoldFactor (pl, h); // (sysweap: two hands and heft hold it firmer)
	}
	// if(n <= 0 || h < 0 || VRIsHandWeaponless(pl, h))
	t0 = (n <= 0.0f) || (h < 0.0f);
	if (!QI (t0))
	{
		t5 = h == G->cVR_OffHand;
		t8 = ((E (pl)->weapon * (h != G->cVR_OffHand)) + (E (pl)->weapon2 * t5)) == 0.0f;
	}
	if (t0 || t8)
	{
		// return;
		return;
	}
	// entity st = VR_PD_Holder(pl, h);
	st = qc::VR_PD_Holder (pl, h).ofs ();
	// if(st.vr_pd_jolts > 0 && time - st.vr_pd_jolt_t > max(0, cvar_hget(cvarh_vr_player_disarm_window)))
	t0 = E (st)->vr_pd_jolts > 0.0f;
	if (QI (t0))
	{
		t5 = G->time - E (st)->vr_pd_jolt_t;
		t5 = t5 > qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_window));
	}
	if (t0 && t5)
	{
		// st.vr_pd_jolts = 0; // (the grip recovered)
		Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
	}
	// st.vr_pd_jolts = st.vr_pd_jolts + n;
	Ent (st).set (&qfields::vr_pd_jolts, E (st)->vr_pd_jolts + n);
	// st.vr_pd_jolt_t = time;
	Ent (st).set (&qfields::vr_pd_jolt_t, G->time);
	// st.vr_pd_jnew = st.vr_pd_jnew + n;
	Ent (st).set (&qfields::vr_pd_jnew, E (st)->vr_pd_jnew + n);
	// st.vr_pd_jdir = dir;
	Ent (st).set (&qfields::vr_pd_jdir, dir);
	// st.vr_pd_jwhy = why;
	Ent (st).set (&qfields::vr_pd_jwhy, why);
	// vr_pd_jolted = vr_pd_jolted + n;
	G->vr_pd_jolted = G->vr_pd_jolted + n;
	// VR_PD_Log(sprintf("%s: %g jolt%s on hand %g (%g of %g)", why, n, n == 1 ? "" : "s", h, st.vr_pd_jolts,
	if (n == 1.0f)
	{
		ternary = qstr::empty.id ();
	}
	else
	{
		ternary = qstr::s.id ();
		// max(1, cvar_hget(cvarh_vr_player_disarm_jolts))));
	}
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_jolts);
	F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
	qc::VR_PD_Log (game::Str (
	    QI (bi::sprintf (qstr::s_g_jolt_s_on_hand, why, n, ternary, h, E (st)->vr_pd_jolts, F (OFS_RETURN)).bits ())));
	// };
}

// vr_playerdisarm.qc:304
void VR_PD_ShotAdd (Ent pl, float h, float amount, glm::vec3 dir, glm::vec3 at, game::Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ShotAdd);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float need, before, n, t0;
	int st;
	// if(amount <= 0)
	if (amount <= 0.0f)
	{
		// return;
		return;
	}
	// entity st = VR_PD_Holder(pl, h);
	st = qc::VR_PD_Holder (pl, h).ofs ();
	// vr_pd_hits = vr_pd_hits + 1;
	G->vr_pd_hits = G->vr_pd_hits + 1.0f;
	// if(st.vr_pd_sum <= 0 || time - st.vr_pd_sum_t > cvar_hget(cvarh_vr_agrunt_shotdisarm_window))
	t0 = E (st)->vr_pd_sum <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time - E (st)->vr_pd_sum_t;
		t1 = t1 > qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_window);
	}
	if (t0 || t1)
	{
		// st.vr_pd_sum = 0;
		Ent (st).set (&qfields::vr_pd_sum, 0.0f);
		// st.vr_pd_sum_t = time;
		Ent (st).set (&qfields::vr_pd_sum_t, G->time);
	}
	// float need = max(0.5, cvar_hget(cvarh_vr_player_disarm_shot));
	need = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_player_disarm_shot));
	// float before = floor(st.vr_pd_sum / need);
	before = qbi::floor (E (st)->vr_pd_sum / need);
	// st.vr_pd_sum = st.vr_pd_sum + amount;
	Ent (st).set (&qfields::vr_pd_sum, E (st)->vr_pd_sum + amount);
	// float n = floor(st.vr_pd_sum / need) - before;
	n = qbi::floor (E (st)->vr_pd_sum / need) - before;
	// VR_PD_Struck(at);
	qc::VR_PD_Struck (at);
	// VR_PD_Log(sprintf("%s: %.1f, %.1f of %g a jolt", what, amount, st.vr_pd_sum, need));
	qc::VR_PD_Log (game::Str (QI (bi::sprintf (qstr::s_1f_1f_of_g_a, what, amount, E (st)->vr_pd_sum, need).bits ())));
	// VR_PD_Jolt(pl, h, min(n, max(1, cvar_hget(cvarh_vr_player_disarm_jolts))), dir, what);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_jolts);
	F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
	F (OFS_RETURN) = qbi::min_ (n, F (OFS_RETURN));
	qc::VR_PD_Jolt (pl, h, F (OFS_RETURN), dir, what);
	// };
}

// vr_playerdisarm.qc:327
void VR_PD_Warn (Ent pl, float h, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Warn);
	float vol;
	// entity oldSelf = self;
	// self = pl; // (the hand's knock and buzz read self)
	{
		const SelfScope selfScope (pl);
		// handimpact(h, 4, normalize(dir));
		bi::handimpact (h, 4.0f, qbi::normalize (dir));
		// haptic(h, 0.0, 0.2, 90, 0.8);
		bi::haptic (h, 0.0f, 0.200000003f, 90.0f, 0.800000012f);
		// self = oldSelf;
	}
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_player_disarm_sound)));
	vol = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_sound)));
	// if(vol > 0)
	if (vol > 0.0f)
	{
		// sound(pl, CHAN_AUTO, "weapons/tink1.wav", vol, ATTN_NORM);
		qc::sound (pl, G->cVR_OffHand, qstr::weapons_tink1_wav, vol, G->TRUE_);
	}
	// if(pl.flags & FL_CLIENT)
	if ((float)((int)E (pl)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// sprint(pl, "Your grip on your weapon loosens!\n");
		qc::sprint (pl, qstr::your_grip_on_your_weapon_loosens);
	}
	// vr_pd_warns = vr_pd_warns + 1;
	G->vr_pd_warns = G->vr_pd_warns + 1.0f;
	// };
}

// vr_playerdisarm.qc:347
float VR_PD_NearHand (Ent pl, glm::vec3 from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_NearHand);
	float best, bestD, h, d, t0;
	// float best = -1;
	best = -1.0f;
	// float bestD = 0;
	bestD = 0.0f;
	// for(float h = 0; h <= 1; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h <= 1.0f))
			break;
		// if(!VR_Parry_WeaponLine(pl, h))
		t0 = qc::VR_Parry_WeaponLine (pl, h);
		if (!QI (t0))
		{
			// continue;
			// float d = vlen(VRGetEntHandPos(pl, h) - from);
		}
		else
		{
			d = qbi::vlen (
			    ((E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand))) -
			    from);
			// if(best < 0 || d < bestD)
			if ((best < 0.0f) || (d < bestD))
			{
				// best = h;
				best = h;
				// bestD = d;
				bestD = d;
			}
			// }
		}
		h = h + 1.0f;
	}
	// return best;
	return best;
}

// vr_playerdisarm.qc:367
void VR_PD_Shot (Ent xFrom, glm::vec3 xA, glm::vec3 xB, glm::vec3 xDir, float xDamage, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Shot);
	float t1 = F (87399); // (read before written on a path: the VM's slot)
	float tf, near_, w, ternary_77537, amt, ternary_77539, t0;
	int te, pl, what, ternary_77541;
	glm::vec3 fw, rt, up, tp, tn, b, ternary, v0;
	// if(!VR_PD_ByOn(xFrom))
	t0 = qc::VR_PD_ByOn (xFrom);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// vector fw = v_forward;
	fw = G->v_forward;
	// vector rt = v_right;
	rt = G->v_right;
	// vector up = v_up;
	up = G->v_up;
	// entity te = trace_ent;
	te = G->trace_ent.ofs ();
	// vector tp = trace_endpos;
	tp = G->trace_endpos;
	// float tf = trace_fraction;
	tf = G->trace_fraction;
	// vector tn = trace_plane_normal;
	tn = G->trace_plane_normal;
	// float near = max(0, cvar_hget(cvarh_vr_agrunt_shotdisarm_near));
	near_ = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_near));
	// for(entity pl = VR_Player(); pl; pl = VR_NextPlayer(pl))
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!pl)
			break;
		// if(pl != xFrom && VR_PD_On(pl, xFrom) && VR_AGS_Closest(xA, xB, pl.origin, pl.origin) < 128)
		t0 = pl != xFrom.ofs () && qc::VR_PD_On (Ent (pl), xFrom);
		if (QI (t0))
		{
			t1 = qc::VR_AGS_Closest (xA, xB, E (pl)->origin, E (pl)->origin) < 128.0f;
		}
		if (t0 && t1)
		{
			// vector b = (tf < 1 && te == pl) ? xB + normalize(xDir) * 24 : xB;
			t1 = te == pl;
			if ((tf < 1.0f) && t1)
			{
				v0 = qbi::normalize (xDir) * 24.0f;
				ternary = xB + v0;
			}
			else
			{
				ternary = xB;
			}
			b = ternary;
			// VR_PD_Meet(pl, xA, b, near);
			qc::VR_PD_Meet (Ent (pl), xA, b, near_);
			// if(vr_pd_hand >= 0)
			if (G->vr_pd_hand >= 0.0f)
			{
				// float w = vr_pd_part == 1 ? cvar_hget(cvarh_vr_agrunt_shotdisarm_weapon_w) :
				if (G->vr_pd_part == 1.0f)
				{
					t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w);
					ternary_77537 = t0;
					// cvar_hget(cvarh_vr_agrunt_shotdisarm_hand_w);
				}
				else
				{
					ternary_77537 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
				}
				w = ternary_77537;
				// float amt = xDamage * VR_AGS_KindWeight(xKind) * w * (vr_pd_gap <= 0 ? 1 : 0.5);
				t0 = xDamage * qc::VR_AGS_KindWeight (xKind);
				t0 = t0 * w;
				if (G->vr_pd_gap <= 0.0f)
				{
					ternary_77539 = 1.0f;
				}
				else
				{
					ternary_77539 = 0.5f;
				}
				amt = t0 * ternary_77539;
				// string what = sprintf("%s on your %s (hand %g)", VR_AGS_KindName(xKind), vr_pd_part == 1 ? "weapon" : "hand",
				t1 = qc::VR_AGS_KindName (xKind).bits ();
				if (G->vr_pd_part == 1.0f)
				{
					ternary_77541 = qstr::weapon.id ();
				}
				else
				{
					ternary_77541 = qstr::hand.id ();
					// vr_pd_hand);
				}
				what = bi::sprintf (qstr::s_on_your_s_hand_g, t1, ternary_77541, G->vr_pd_hand).id ();
				// if(VR_PD_PvP(xFrom))
				t0 = qc::VR_PD_PvP (xFrom) != 0.0f;
				if (QI (t0))
				{
					// VR_PD_Add(pl, vr_pd_hand, amt, xDir, xFrom, xA + (b - xA) * vr_pd_s, what);
					qc::VR_PD_Add (Ent (pl), G->vr_pd_hand, amt, xDir, xFrom, xA + ((b - xA) * G->vr_pd_s), game::Str (what));
					// else
					// VR_PD_ShotAdd(pl, vr_pd_hand, amt, xDir, xA + (b - xA) * vr_pd_s, what);
				}
				else
				{
					qc::VR_PD_ShotAdd (Ent (pl), G->vr_pd_hand, amt, xDir, xA + ((b - xA) * G->vr_pd_s), game::Str (what));
					// }
				}
			}
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// v_forward = fw;
	G->v_forward = fw;
	// v_right = rt;
	G->v_right = rt;
	// v_up = up;
	G->v_up = up;
	// trace_ent = te;
	G->trace_ent = Ent (te);
	// trace_endpos = tp;
	G->trace_endpos = tp;
	// trace_fraction = tf;
	G->trace_fraction = tf;
	// trace_plane_normal = tn;
	G->trace_plane_normal = tn;
	// };
}

// vr_playerdisarm.qc:417
float VR_PD_ProjKind (Ent e, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ProjKind);
	float k;
	int t1 = I (87399); // (read before written on a path: the VM's slot)
	int t2 = I (87401); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.owner == pl || e.owner == world || !e.owner.takedamage || e.velocity == '0 0 0' ||
	t0 = QI (E (e)->owner == pl);
	if (!t0)
	{
		t1 = QI (E (e)->owner == G->world);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (!E (E (e)->owner)->takedamage);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (qveq (E (e)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// (e.flags & (FL_MONSTER | FL_CLIENT)) || (e.vr_ags_by.classname == "vr_pd_hand" && e.vr_ags_by.owner == pl))
		t1 = QI ((float)((int)E (e)->flags & (int)40.0f));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (E (e)->vr_ags_by)->classname, qstr::vr_pd_hand));
		if (t1)
		{
			t2 = QI (E (E (e)->vr_ags_by)->owner == pl);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	if (QF (t0) || QF (t1))
	{
		// return -1;
		return -1.0f;
	}
	// float k = VR_AGS_ProjKind(e); // (nails, rockets, grenades: a monster's or a player's)
	k = qc::VR_AGS_ProjKind (e);
	// if(k >= 0)
	if (k >= 0.0f)
	{
		// return k;
		return k;
	}
	// if(e.touch == Laser_Touch || e.touch == ZombieGrenadeTouch)
	t0 = QI (E (e)->touch == G->Laser_Touch);
	if (!t0)
	{
		t1 = QI (E (e)->touch == G->ZombieGrenadeTouch);
	}
	if (QF (t0) || QF (t1))
	{
		// return QVR_AGS_NAIL;
		return G->TRUE_;
	}
	// if(e.touch == OgreGrenadeTouch || e.touch == ShalMissileTouch)
	t0 = QI (E (e)->touch == G->OgreGrenadeTouch);
	if (!t0)
	{
		t1 = QI (E (e)->touch == G->ShalMissileTouch);
	}
	if (QF (t0) || QF (t1))
	{
		// return QVR_AGS_BLAST;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return -1;
	return -1.0f;
}

// vr_playerdisarm.qc:440
float VR_PD_ProjDamage (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ProjDamage);
	// if(e.owner.flags & FL_CLIENT)
	if ((float)((int)E (E (e)->owner)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return VR_AGS_ProjDamage(e, kind);
		return qc::VR_AGS_ProjDamage (e, kind);
	}
	// if(e.touch == Laser_Touch) { return 15; }
	if (E (e)->touch == G->Laser_Touch)
	{
		return 15.0f;
	}
	// if(e.touch == superspike_touch) { return 18; }
	if (E (e)->touch == G->superspike_touch)
	{
		return 18.0f;
	}
	// if(e.touch == ZombieGrenadeTouch) { return 10; }
	if (E (e)->touch == G->ZombieGrenadeTouch)
	{
		return 10.0f;
	}
	// if(kind == QVR_AGS_NAIL) { return 9; }
	if (kind == G->TRUE_)
	{
		return 9.0f;
	}
	// return 40; // (an ogre's grenade, a vore's ball: their blast's)
	return 40.0f;
}

// vr_playerdisarm.qc:454
void VR_PD_Projectiles (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Projectiles);
	float rolls, near_, ternary, kind, dmg, w, ternary_77515, f, ternary_77519, ternary_77520, chance, r, ternary_77523,
	    t0, t1;
	int e, next, st, what, ternary_77517;
	glm::vec3 a, b;
	// float rolls = cvar_hget(cvarh_vr_agrunt_shotdisarm_proj);
	rolls = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj);
	// float near = max(0, rolls ? cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_near) : cvar_hget(cvarh_vr_agrunt_shotdisarm_near));
	if (rolls != 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_near);
		ternary = t0;
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_near);
	}
	near_ = qbi::max_ (0.0f, ternary);
	// entity e = findradius(pl.origin + '0 0 16', 112);
	e = bi::findradius (E (pl)->origin + glm::vec3 (0.0f, 0.0f, 16.0f), 112.0f).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = e.chain;
		next = E (e)->chain.ofs ();
		// float kind = VR_PD_ProjKind(e, pl);
		kind = qc::VR_PD_ProjKind (Ent (e), pl);
		// if(kind >= 0 && VR_PD_ByOn(e.owner)) // (a player's projectile: PvP; a monster's: PvE)
		t0 = kind >= 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_PD_ByOn (E (e)->owner);
		}
		if (t0 && F (OFS_RETURN))
		{
			// vector a = e.origin - e.velocity * frametime;
			a = E (e)->origin - (E (e)->velocity * G->frametime);
			// vector b = e.origin + e.velocity * frametime;
			b = E (e)->origin + (E (e)->velocity * G->frametime);
			// VR_PD_Meet(pl, a, b, near);
			qc::VR_PD_Meet (pl, a, b, near_);
			// if(vr_pd_hand >= 0)
			if (G->vr_pd_hand >= 0.0f)
			{
				// entity st = VR_PD_Holder(pl, vr_pd_hand);
				st = qc::VR_PD_Holder (pl, G->vr_pd_hand).ofs ();
				// e.vr_ags_by = st; // (counted once)
				Ent (e).set (&qfields::vr_ags_by, Ent (st));
				// float dmg = VR_PD_ProjDamage(e, kind);
				dmg = qc::VR_PD_ProjDamage (Ent (e), kind);
				// float w = vr_pd_part == 1 ? cvar_hget(cvarh_vr_agrunt_shotdisarm_weapon_w) :
				if (G->vr_pd_part == 1.0f)
				{
					t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w);
					ternary_77515 = t0;
					// cvar_hget(cvarh_vr_agrunt_shotdisarm_hand_w);
				}
				else
				{
					ternary_77515 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
				}
				w = ternary_77515;
				// string what = sprintf("%s on your %s (hand %g)", VR_AGS_KindName(kind), vr_pd_part == 1 ? "weapon" : "hand",
				I (OFS_RETURN) = qc::VR_AGS_KindName (kind).id ();
				t1 = F (OFS_RETURN);
				if (G->vr_pd_part == 1.0f)
				{
					ternary_77517 = qstr::weapon.id ();
				}
				else
				{
					ternary_77517 = qstr::hand.id ();
					// vr_pd_hand);
				}
				what = bi::sprintf (qstr::s_on_your_s_hand_g, t1, ternary_77517, G->vr_pd_hand).id ();
				// if(!VR_PD_PvP(e.owner))
				t0 = qc::VR_PD_PvP (E (e)->owner);
				if (!QI (t0))
				{
					// VR_PD_ShotAdd(pl, vr_pd_hand, dmg * VR_AGS_KindWeight(kind) * w, e.velocity, a + (b - a) * vr_pd_s, what);
					t0 = dmg * qc::VR_AGS_KindWeight (kind);
					qc::VR_PD_ShotAdd (pl, G->vr_pd_hand, t0 * w, E (e)->velocity, a + ((b - a) * G->vr_pd_s), game::Str (what));
					// else if(rolls)
				}
				else if (rolls != 0.0f)
				{
					// float f = vr_pd_gap <= 0 ? 1 : (near > 0 ? max(0, 1 - vr_pd_gap / near) : 0);
					if (G->vr_pd_gap <= 0.0f)
					{
						ternary_77519 = 1.0f;
					}
					else
					{
						if (near_ > 0.0f)
						{
							t0 = qbi::max_ (0.0f, 1.0f - (G->vr_pd_gap / near_));
							ternary_77520 = t0;
						}
						else
						{
							ternary_77520 = 0.0f;
						}
						ternary_77519 = ternary_77520;
					}
					f = ternary_77519;
					// float chance = VR_Disarm_ProjChance(dmg, kind, f * w, cvar_hget(cvarh_vr_player_disarm_chance));
					t0 = f * w;
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
					chance = qc::VR_Disarm_ProjChance (dmg, kind, t0, F (OFS_RETURN));
					chance = chance * qc::VR_PD_HoldFactor (pl, G->vr_pd_hand); // (sysweap: two hands and heft)
					// float r = random();
					r = qbi::random ();
					// vr_pd_hits = vr_pd_hits + 1;
					G->vr_pd_hits = G->vr_pd_hits + 1.0f;
					// vr_pd_rolls = vr_pd_rolls + 1;
					G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
					// VR_PD_Log(sprintf("%s: %.0f damage, chance %.2f, rolled %.2f", what, dmg, chance, r));
					qc::VR_PD_Log (
					    game::Str (QI (bi::sprintf (qstr::s_0f_damage_chance_2f_rolled, what, dmg, chance, r).bits ())));
					// if(r < chance)
					if (r < chance)
					{
						// st.vr_pd_projwon = TRUE;
						Ent (st).set (&qfields::vr_pd_projwon, G->TRUE_);
						// st.vr_ags_dir = e.velocity;
						Ent (st).set (&qfields::vr_ags_dir, E (e)->velocity);
						// st.vr_ags_acc = 0;
						Ent (st).set (&qfields::vr_ags_acc, 0.0f);
					}
					// else
					// VR_PD_Add(pl, vr_pd_hand, dmg * VR_AGS_KindWeight(kind) * w * (vr_pd_gap <= 0 ? 1 : 0.5), e.velocity,
				}
				else
				{
					t0 = dmg * qc::VR_AGS_KindWeight (kind);
					t0 = t0 * w;
					if (G->vr_pd_gap <= 0.0f)
					{
						ternary_77523 = 1.0f;
					}
					else
					{
						ternary_77523 = 0.5f;
					}
					// e.owner, a + (b - a) * vr_pd_s, what);
					qc::VR_PD_Add (pl,
					               G->vr_pd_hand,
					               t0 * ternary_77523,
					               E (e)->velocity,
					               E (e)->owner,
					               a + ((b - a) * G->vr_pd_s),
					               game::Str (what));
					// e = next;
				}
			}
		}
		e = next;
	}
	// }
	// };
}

// vr_playerdisarm.qc:508
void VR_PD_Frame (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Frame);
	float c, h, need, jc, jr, won, t0, t9;
	int st, ternary, ternary_77504, ternary_77509;
	// if(!VR_PD_Can(pl))
	t0 = qc::VR_PD_Can (pl);
	if (!QI (t0))
	{
		// for(float c = 0; c <= 1; c++)
		c = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(c <= 1.0f))
				break;
			// st = c == cVR_MainHand ? pl.vr_pd_main : pl.vr_pd_off;
			if (c == G->TRUE_)
			{
				ternary = E (pl)->vr_pd_main.ofs ();
			}
			else
			{
				ternary = E (pl)->vr_pd_off.ofs ();
			}
			st = ternary;
			// if(st)
			if (st)
			{
				// st.vr_ags_pend = FALSE;
				Ent (st).set (&qfields::vr_ags_pend, 0.0f);
				// st.vr_pd_projwon = FALSE;
				Ent (st).set (&qfields::vr_pd_projwon, 0.0f);
				// st.vr_pd_jnew = 0;
				Ent (st).set (&qfields::vr_pd_jnew, 0.0f);
				// st.vr_pd_jolts = 0;
				Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
			}
			// }
			c = c + 1.0f;
		}
		// return;
		return;
	}
	// VR_PD_Projectiles(pl);
	qc::VR_PD_Projectiles (pl);
	// for(float h = 0; h <= 1; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h <= 1.0f))
			break;
		// st = h == cVR_MainHand ? pl.vr_pd_main : pl.vr_pd_off;
		if (h == G->TRUE_)
		{
			ternary_77504 = E (pl)->vr_pd_main.ofs ();
		}
		else
		{
			ternary_77504 = E (pl)->vr_pd_off.ofs ();
		}
		st = ternary_77504;
		// if(st == world)
		if (st == G->world.ofs ())
		{
			// continue;
			// if(st.vr_pd_jnew > 0)
		}
		else
		{
			if (E (st)->vr_pd_jnew > 0.0f)
			{
				// st.vr_pd_jnew = 0;
				Ent (st).set (&qfields::vr_pd_jnew, 0.0f);
				// float need = max(1, cvar_hget(cvarh_vr_player_disarm_jolts));
				need = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_jolts));
				// if(VRIsHandWeaponless(pl, h))
				if ((((E (pl)->weapon * (h != G->cVR_OffHand)) + (E (pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f) != 0.0f)
				{
					// st.vr_pd_jolts = 0;
					Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
					// else if(st.vr_pd_jolts >= need)
				}
				else if (E (st)->vr_pd_jolts >= need)
				{
					// float jc = min(1, max(0, cvar_hget(cvarh_vr_player_disarm_chance)));
					jc = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_chance)));
					// float jr = random();
					jr = qbi::random ();
					// vr_pd_rolls = vr_pd_rolls + 1;
					G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
					// if(jc >= 1 || jr < jc)
					if ((jc >= 1.0f) || (jr < jc))
					{
						// st.vr_pd_jolts = 0;
						Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
						// st.vr_pd_sum = 0;
						Ent (st).set (&qfields::vr_pd_sum, 0.0f);
						// VR_PD_Disarm(pl, h, st.vr_pd_jdir, 150 + 75 * need, st.vr_pd_jwhy);
						qc::VR_PD_Disarm (pl, h, E (st)->vr_pd_jdir, 150.0f + (75.0f * need), E (st)->vr_pd_jwhy);
						// continue;
						goto s678890;
					}
					// VR_PD_Log(sprintf("hand %g: %g jolts, chance %.2f, rolled %.2f: holds on", h, st.vr_pd_jolts, jc, jr));
					qc::VR_PD_Log (game::Str (
					    QI (bi::sprintf (qstr::hand_g_g_jolts_chance_2f, h, E (st)->vr_pd_jolts, jc, jr).bits ())));
					// st.vr_pd_jolts = need - 1;
					Ent (st).set (&qfields::vr_pd_jolts, need - 1.0f);
					// VR_PD_Warn(pl, h, st.vr_pd_jdir);
					qc::VR_PD_Warn (pl, h, E (st)->vr_pd_jdir);
					// else
					// VR_PD_Warn(pl, h, st.vr_pd_jdir);
				}
				else
				{
					qc::VR_PD_Warn (pl, h, E (st)->vr_pd_jdir);
					// if(st.vr_pd_projwon)
				}
			}
			if (E (st)->vr_pd_projwon != 0.0f)
			{
				// st.vr_pd_projwon = FALSE;
				Ent (st).set (&qfields::vr_pd_projwon, 0.0f);
				// st.vr_ags_pend = FALSE;
				Ent (st).set (&qfields::vr_ags_pend, 0.0f);
				// VR_PD_Disarm(pl, h, st.vr_ags_dir, 300, "a projectile");
				qc::VR_PD_Disarm (pl, h, E (st)->vr_ags_dir, 300.0f, qstr::a_projectile);
				// continue;
				// if(!st.vr_ags_pend)
			}
			else if (!QI (E (st)->vr_ags_pend))
			{
				// continue;
				// if(VRIsHandWeaponless(pl, h))
			}
			else if ((((E (pl)->weapon * (h != G->cVR_OffHand)) + (E (pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f) != 0.0f)
			{
				// st.vr_ags_pend = FALSE;
				Ent (st).set (&qfields::vr_ags_pend, 0.0f);
				// st.vr_ags_acc = 0;
				Ent (st).set (&qfields::vr_ags_acc, 0.0f);
				// continue;
				// vr_pd_rolls = vr_pd_rolls + 1;
			}
			else
			{
				G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
				// float won = VR_Disarm_Roll(st, cvar_hget(cvarh_vr_player_disarm_chance));
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
				won = qc::VR_Disarm_Roll (Ent (st), F (OFS_RETURN));
				// vr_disarm_r, won ? "" : ": holds on"));
				if (won != 0.0f)
				{
					ternary_77509 = qstr::empty.id ();
				}
				else
				{
					ternary_77509 = qstr::holds_on.id ();
				}
				qc::VR_PD_Log (game::Str (QI (
				    bi::sprintf (qstr::roll_on_hand_g_1f_damage, h, G->vr_disarm_acc, G->vr_disarm_chance, G->vr_disarm_r, ternary_77509)
				        .bits ())));
				// if(won)
				if (won != 0.0f)
				{
					// VR_PD_Disarm(pl, h, vr_disarm_dir, 150 + min(150, vr_disarm_acc * 3), sprintf("shot, %.1f damage", vr_disarm_acc));
					t9 = 150.0f + qbi::min_ (150.0f, G->vr_disarm_acc * 3.0f);
					bi::sprintf (qstr::shot_1f_damage, G->vr_disarm_acc);
					qc::VR_PD_Disarm (pl, h, G->vr_disarm_dir, t9, game::Str (QI (F (OFS_RETURN))));
				}
				// }
			}
		}
	s678890:
		h = h + 1.0f;
	}
	// };
}

// vr_playerdisarm.qc:595
void VR_PD_Blow (Ent pl, Ent by, float h, float damage, float gap, float line, float bodyBlow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Blow);
	float t5 = F (77528); // (read before written on a path: the VM's slot)
	float t6 = F (77529); // (read before written on a path: the VM's slot)
	float t15 = F (87451); // (read before written on a path: the VM's slot)
	float reach, heavy, ternary, fist, nh, chance, r, t0, t13;
	int ternary_77508, ternary_77511;
	glm::vec3 v3, v4, v6, v7, v9, v10;
	// if(!VR_PD_On(pl, by) || damage <= 0)
	t0 = !qc::VR_PD_On (pl, by);
	if (t0 || (damage <= 0.0f))
	{
		// return;
		return;
	}
	// vr_pd_blows = vr_pd_blows + 1;
	G->vr_pd_blows = G->vr_pd_blows + 1.0f;
	// float reach = max(0.5, cvar_hget(cvarh_vr_dirparry_contact)) + max(0, cvar_hget(cvarh_vr_agrunt_vol_blow));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dirparry_contact);
	t0 = qbi::max_ (0.5f, F (OFS_RETURN));
	reach = t0 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_vol_blow));
	// if(!VR_PD_PvP(by))
	t0 = qc::VR_PD_PvP (by);
	if (!QI (t0))
	{
		// float heavy = damage >= max(1, cvar_hget(cvarh_vr_player_disarm_heavy));
		heavy = damage >= qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_heavy));
		// if(h >= 0 && !VRIsHandWeaponless(pl, h) && gap <= reach)
		t0 = h >= 0.0f;
		if (QI (t0))
		{
			t6 = E (pl)->weapon2 * (h == G->cVR_OffHand);
			t5 = !(((E (pl)->weapon * (h != G->cVR_OffHand)) + t6) == 0.0f);
		}
		t0 = t0 && t5;
		if (t0 && (gap <= reach))
		{
			// VR_PD_Jolt(pl, h, heavy ? 2 : 1, VRGetEntHandPos(pl, h) - by.origin, sprintf("%s's %sblow of %g on your weapon",
			if (heavy != 0.0f)
			{
				ternary = 2.0f;
			}
			else
			{
				ternary = 1.0f;
			}
			v4 = (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand));
			v3 = v4 - E (by)->origin;
			// by.classname, heavy ? "heavy " : "", damage));
			if (heavy != 0.0f)
			{
				ternary_77508 = qstr::heavy.id ();
			}
			else
			{
				ternary_77508 = qstr::empty.id ();
			}
			bi::sprintf (qstr::s_s_sblow_of_g_on, E (by)->classname.bits (), ternary_77508, damage);
			qc::VR_PD_Jolt (pl, h, ternary, v3, game::Str (QI (F (OFS_RETURN))));
			// return;
			return;
		}
		// float fist = !line && (by.vr_ag || by.vr_eshove_striking); // (an armed humanoid's punch, butt or shove)
		t5 = !line;
		if (QI (t5))
		{
			t6 = E (by)->vr_ag;
			t6 = t6 || E (by)->vr_eshove_striking;
			// (sysdmg, A Armed 11: or the blow's kind: any monster's body blow, a zombie's swipe as a grunt's punch;
			// VR_Hit_BodyBlow, decided by the hit, not by who struck)
			t6 = t6 || bodyBlow > 0.0f;
		}
		fist = t5 && t6;
		// if(!fist && !heavy)
		if ((!fist) && (!heavy))
		{
			// VR_PD_Log(sprintf("%s's blow of %g on your body: too light to jolt", by.classname, damage));
			qc::VR_PD_Log (game::Str (QI (bi::sprintf (qstr::s_s_blow_of_g_on, E (by)->classname.bits (), damage).bits ())));
			// return;
			return;
		}
		// float nh = VR_PD_NearHand(pl, by.origin);
		nh = qc::VR_PD_NearHand (pl, E (by)->origin);
		// if(nh < 0)
		if (nh < 0.0f)
		{
			// return; // (no weapon held: nothing to knock out)
			return;
		}
		// VR_PD_Jolt(pl, nh, 1, VRGetEntHandPos(pl, nh) - by.origin, sprintf("%s's %s of %g on your body", by.classname,
		v7 = (E (pl)->handpos * float (nh != G->cVR_OffHand)) + (E (pl)->offhandpos * float (nh == G->cVR_OffHand));
		v6 = v7 - E (by)->origin;
		// fist ? "fist" : "heavy blow", damage));
		if (fist != 0.0f)
		{
			ternary_77511 = qstr::fist.id ();
		}
		else
		{
			ternary_77511 = qstr::heavy_blow.id ();
		}
		bi::sprintf (qstr::s_s_s_of_g_on, E (by)->classname.bits (), ternary_77511, damage);
		qc::VR_PD_Jolt (pl, nh, 1.0f, v6, game::Str (QI (F (OFS_RETURN))));
		// return;
		return;
	}
	// if(h < 0 || VRIsHandWeaponless(pl, h) || gap > reach || damage < cvar_hget(cvarh_vr_agrunt_disarm_damage))
	t6 = h < 0.0f;
	if (!QI (t6))
	{
		t15 = ((E (pl)->weapon * (h != G->cVR_OffHand)) + (E (pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f;
	}
	t13 = gap > reach;
	if (((t6 || t15) || t13) || damage < qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_damage))
	{
		// return;
		return;
	}
	// float chance = min(1, max(0, cvar_hget(cvarh_vr_player_disarm_chance)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
	chance = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	// float r = random();
	r = qbi::random ();
	// vr_pd_rolls = vr_pd_rolls + 1;
	G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
	// h, gap, chance, r));
	qc::VR_PD_Log (game::Str (
	    QI (bi::sprintf (qstr::s_s_blow_of_g_on_2, E (by)->classname.bits (), damage, h, gap, chance, r).bits ())));
	// if(r < chance)
	if (r < chance)
	{
		// VR_PD_Disarm(pl, h, VRGetEntHandPos(pl, h) - by.origin, 150, sprintf("a blow of %g", damage));
		v10 = (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand));
		v9 = v10 - E (by)->origin;
		bi::sprintf (qstr::a_blow_of_g, damage);
		qc::VR_PD_Disarm (pl, h, v9, 150.0f, game::Str (QI (F (OFS_RETURN))));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PD_Log ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Log (game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PD_ByOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PD_ByOn (Ent (I (OFS_PARM0)));
}
void VR_PD_Can ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PD_Can (Ent (I (OFS_PARM0)));
}
void VR_PD_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PD_On (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_PD_Holder ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PD_Holder (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_PD_Meet ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Meet (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_PD_Struck ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Struck (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_PD_Add ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Add (Ent (I (OFS_PARM0)),
	               F (OFS_PARM1),
	               F (OFS_PARM2),
	               QV (OFS_PARM3),
	               Ent (I (OFS_PARM4)),
	               QV (OFS_PARM5),
	               game::Str (I (OFS_PARM6)));
	QCPP_DONEG ();
}
void VR_PD_DisarmSound ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_DisarmSound (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Player_Disarm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Player_Disarm (Ent (I (OFS_PARM0)),
	                                       F (OFS_PARM1),
	                                       Ent (I (OFS_PARM2)),
	                                       F (OFS_PARM3),
	                                       QV (OFS_PARM4),
	                                       F (OFS_PARM5),
	                                       game::Str (I (OFS_PARM6)));
}
void VR_PD_Disarm ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Disarm (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), game::Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void VR_PD_PvP ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PD_PvP (Ent (I (OFS_PARM0)));
}
void VR_PD_Jolt ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Jolt (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3), game::Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void VR_PD_ShotAdd ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_ShotAdd (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4), game::Str (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void VR_PD_Warn ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Warn (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_PD_NearHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PD_NearHand (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_PD_Shot ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Shot (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_PD_ProjKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PD_ProjKind (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_PD_ProjDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PD_ProjDamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_PD_Projectiles ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Projectiles (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PD_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Frame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PD_Blow ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Blow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
} // namespace qct
