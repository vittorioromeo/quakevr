// vr_playerdisarm.cpp -- the game code of QuakeC's vr_playerdisarm.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_ownvolume_wire.hpp" // (the sounds each player has a volume of his own for)
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_playerdisarm.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
constexpr int superspike_touch = 2889;
constexpr int Laser_Touch = 5110;
constexpr int OgreGrenadeTouch = 5606;
constexpr int ShalMissileTouch = 5885;
constexpr int ZombieGrenadeTouch = 6311;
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
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_debug) != 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::playerdisarm_s_nl, s));
	}
}

// vr_playerdisarm.qc:81
float VR_PD_ByOn (Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ByOn);
	if ((float)((int)E (by)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
	}
	return qbi::cvar_hget (G->cvarh_vr_player_disarm);
}

// vr_playerdisarm.qc:87
float VR_PD_Can (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Can);
	return (qbi::cvar_hget (G->cvarh_vr_player_disarm) ||
	        ((G->coop || G->deathmatch) && qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp))) &&
	       (float)((int)E (pl)->flags & (int)qk::FL_CLIENT) && (E (pl)->health > 0.0f) &&
	       (E (pl)->deadflag == qk::DEAD_NO) && (qbi::cvar_hget (G->cvarh_vr_player_disarm_chance) > 0.0f);
}

// vr_playerdisarm.qc:96
float VR_PD_On (Ent pl, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_On);
	float t0 = qc::VR_PD_ByOn (by);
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
	int ternary;
	if (h == qk::cVR_MainHand)
	{
		ternary = E (pl)->vr_pd_main.ofs ();
	}
	else
	{
		ternary = E (pl)->vr_pd_off.ofs ();
	}
	int e = ternary;
	if (e == G->world.ofs ())
	{
		e = bi::spawn ().ofs ();
		Ent (e).set (&qfields::classname, qstr::vr_pd_hand);
		Ent (e).set (&qfields::owner, pl);
		Ent (e).set (&qfields::cnt, h);
		if (h == qk::cVR_MainHand)
		{
			pl.set (&qfields::vr_pd_main, Ent (e));
			return Ent (e);
		}
		// if(h == cVR_MainHand) { pl.vr_pd_main = e; } else { pl.vr_pd_off = e; }
		pl.set (&qfields::vr_pd_off, Ent (e));
	}
	return Ent (e);
}

// vr_playerdisarm.qc:118
void VR_PD_Meet (Ent pl, glm::vec3 a, glm::vec3 b, float near_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Meet);
	float d;
	G->vr_pd_hand = -1.0f;
	G->vr_pd_s = 2.0f;
	G->vr_pd_gap = 999.0f;
	float parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
	float h = 0.0f;
	while (frame.turn () && (h <= 1.0f))
	{
		// (an empty hand, a fist: nothing to knock out)
		if (!QI (qc::VR_Parry_WeaponLine (pl, h)))
		{
		}
		else
		{
			if (parts != 1.0f)
			{
				// d = VR_AGS_Closest(a, b, vr_parry_butt, vr_parry_end) - VR_AGS_W_RADIUS -
				float t90 = qc::VR_AGS_Closest (a, b, G->vr_parry_butt, G->vr_parry_end);
				d = (t90 - qk::VR_AGS_W_RADIUS) - qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon);
				if ((d <= near_) && (G->vr_ags_s < G->vr_pd_s))
				{
					G->vr_pd_hand = h;
					G->vr_pd_part = 1.0f;
					G->vr_pd_s = G->vr_ags_s;
					G->vr_pd_gap = d;
				}
			}
			if (parts != 0.0f)
			{
				glm::vec3 hp = (E (pl)->handpos * float (h != qk::cVR_OffHand)) +
				               (E (pl)->offhandpos * float (h == qk::cVR_OffHand));
				float t91 = qc::VR_AGS_Closest (a, b, hp, hp);
				d = (t91 - qk::VR_AGS_H_RADIUS) - qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand);
				if ((d <= near_) && (G->vr_ags_s < G->vr_pd_s))
				{
					G->vr_pd_hand = h;
					G->vr_pd_part = 2.0f;
					G->vr_pd_s = G->vr_ags_s;
					G->vr_pd_gap = d;
				}
			}
		}
		h = h + 1.0f;
	}
}

// vr_playerdisarm.qc:159
void VR_PD_Struck (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Struck);
	if (G->vr_pd_part == 1.0f)
	{
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 20.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 2.0f);
	}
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
	const float other = h == qk::cVR_OffHand ? 1.0f : 0.0f;
	const float wid = h == qk::cVR_OffHand ? pl->weapon2 : pl->weapon;
	const float flags = h == qk::cVR_OffHand ? pl->weaponflags2 : pl->weaponflags;
	if (wid == 0.0f)
	{
		return 1.0f;
	}
	const bool otherEmpty = (other == 0.0f ? pl->weapon2 : pl->weapon) == 0.0f;
	constexpr int bits2hAiming = 1 << 5; // QVR_VRBITS0_2H_AIMING
	const bool supported = otherEmpty && (((int)pl->vrbits0 & bits2hAiming) != 0 || bi::weaponanygrip (pl, other) != 0.0f);
	const float heft = qbi::max_ (0.0f, qbi::min_ (1.0f, bi::weaponheft (qc::WeaponIdToModel (wid, flags))));
	return (supported ? pdSupportedHold : 1.0f) * (1.0f - (pdHeftHold * heft));
}

void VR_PD_Add (Ent pl, float h, float amount, glm::vec3 dir, Ent by, glm::vec3 at, game::Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Add);
	amount = amount * qc::VR_PD_HoldFactor (pl, h); // (sysweap: two hands and heft hold it firmer)
	if (amount <= 0.0f)
	{
		return;
	}
	int st = qc::VR_PD_Holder (pl, h).ofs ();
	Ent (st).set (&qfields::vr_ags_shooter, by);
	G->vr_pd_hits = G->vr_pd_hits + 1.0f;
	if (!QI (qc::VR_Disarm_Add (Ent (st), amount, dir)))
	{
		qc::VR_PD_Log (game::Str (
		    QI (bi::sprintf (qstr::s_1f_cooling_down_2f_s, what, amount, E (st)->vr_ags_cool - G->time).bits ())));
		return;
	}
	qc::VR_PD_Struck (at);
	float t91 = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage));
	qc::VR_PD_Log (game::Str (QI (bi::sprintf (qstr::s_1f_1f_of_g, what, amount, E (st)->vr_ags_acc, t91).bits ())));
}

// vr_playerdisarm.qc:191
void VR_PD_DisarmSound (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_DisarmSound);
	float ternary_77504;
	int ternary, ternary_77505;
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	float vol = qvr::ownvolume::disarmSent;
	if (G->vr_wpn_dropped != G->world)
	{
		ternary = G->vr_wpn_dropped.ofs ();
	}
	else
	{
		ternary = pl.ofs ();
	}
	int at = ternary;
	if (at == pl.ofs ())
	{
		ternary_77504 = qk::CHAN_AUTO;
	}
	else
	{
		ternary_77504 = qk::CHAN_BODY;
	}
	qc::sound (Ent (at), ternary_77504, qstr::vr_disarm_clang_wav, vol, qk::ATTN_NORM + qvr::ownvolume::mark);
	if ((float)((int)E (pl)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// stuffcmd(pl, sprintf("playvol vr/disarm_sting.wav %g\n", ...));
		bi::sprintf (qstr::playvol_vr_disarm_sting_wav_g, qvr::ownvolume::stingSent);
		qc::stuffcmd (pl, game::Str (QI (F (OFS_RETURN))));
	}
	G->vr_pd_sounds = G->vr_pd_sounds + 1.0f;
	if (at == pl.ofs ())
	{
		ternary_77505 = qstr::your_hand.id ();
	}
	else
	{
		ternary_77505 = qstr::the_weapon.id ();
	}
	bi::dprint (bi::sprintf (qstr::playerdisarm_sounds_the_clang_at_s, ternary_77505, E (pl)->netname.bits (), h, vol));
}

// vr_playerdisarm.qc:213
float VR_Player_Disarm (Ent v, float vh, Ent taker, float th, glm::vec3 dir, float speed, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Player_Disarm);
	if (!(float)((int)E (v)->flags & (int)qk::FL_CLIENT) ||
	    (((E (v)->weapon * (vh != 0.0f)) + (E (v)->weapon2 * (vh == 0.0f))) == 0.0f))
	{
		return 0.0f;
	}
	// (the hand's getters, the buzz and the drop read self)
	{
		const SelfScope selfScope (v);
		bi::haptic (vh, 0.0f, 0.349999994f, 120.0f, 1.0f);
		G->vr_wpn_dropped = G->world;
		float t11 = (E (v)->weapon * (vh != 0.0f)) + (E (v)->weapon2 * (vh == 0.0f));
		float t14 = (E (v)->weaponflags * (vh != 0.0f)) + (E (v)->weaponflags2 * (vh == 0.0f));
		qc::DropWeaponInHandScaled (game::self (),
		                            v,
		                            vh,
		                            t11,
		                            t14,
		                            taker ? 0.0f : qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_weight_drop_velocity)));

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
	}
	int w = G->vr_wpn_dropped.ofs ();
	// (the clang where it left the hand, before a taker takes it)
	qc::VR_PD_DisarmSound (v, vh);
	if (QF (w) && taker.bits ())
	{
		bi::setorigin (Ent (w), (E (taker)->handpos * float (th != 0.0f)) + (E (taker)->offhandpos * float (th == 0.0f)));
		Ent (w).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (w).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (w).set (&qfields::handtouch_ent, taker);
		Ent (w).set (&qfields::handtouch_hand, th);
		float catching = G->forcegrabCatching;
		// (taken now, however long ago the grab began)
		G->forcegrabCatching = 1.0f;
		qc::wpnthrow_handtouch_ent (Ent (w));
		G->forcegrabCatching = catching;
	}
	else if (QF (w) && qvne (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		Ent (w).set (&qfields::velocity,
		             (E (w)->velocity + ((qbi::normalize (dir) * speed) * 0.5f)) + glm::vec3 (0.0f, 0.0f, 60.0f));
	}
	if (taker)
	{
		bi::sprintf (qstr::s_takes_your_weapon_nl, E (taker)->netname.bits ());
		qc::sprint (v, game::Str (QI (F (OFS_RETURN))));
	}
	else
	{
		qc::sprint (v, qstr::your_weapon_is_knocked_out_of);
	}
	qc::VR_PD_Log (game::Str (
	    QI (bi::sprintf (qstr::s_s_hand_g_s_s,
	                     E (v)->netname.bits (),
	                     vh,
	                     why,
	                     taker ? qstr::taken.id () : qstr::knocked_out.id ())
	            .bits ())));
	return 1.0f;
}

// vr_playerdisarm.qc:257
void VR_PD_Disarm (Ent pl, float h, glm::vec3 dir, float speed, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Disarm);
	if ((((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) != 0.0f)
	{
		return;
	}
	bi::particle2 ((E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 60.0f),
	               qk::QVR_PARTICLE_PRESET_SPARKS,
	               12.0f);
	// sound(pl, CHAN_AUTO, sprintf("weapons/ric%g.wav", 1 + min(2, floor(random() * 3))), 1, ATTN_NORM);
	F (OFS_RETURN) = qbi::floor (qbi::random () * 3.0f);
	bi::sprintf (qstr::weapons_ric_g_wav, 1.0f + qbi::min_ (2.0f, F (OFS_RETURN)));
	qc::sound (pl, qk::CHAN_AUTO, game::Str (QI (F (OFS_RETURN))), 1.0f, 1.0f);
	// (a flash, as a pickup's)
	qc::stuffcmd (pl, qstr::bf_nl);
	if (qc::VR_Player_Disarm (pl, h, G->world, 0.0f, dir, speed, why) != 0.0f)
	{
		G->vr_pd_disarms = G->vr_pd_disarms + 1.0f;
		G->vr_pd_last_hand = h;
	}
}

// vr_playerdisarm.qc:275
float VR_PD_PvP (Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_PvP);
	return (float)((int)E (by)->flags & (int)qk::FL_CLIENT) != 0.0f;
}

// vr_playerdisarm.qc:281
void VR_PD_Jolt (Ent pl, float h, float n, glm::vec3 dir, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Jolt);
	float t5 = F (77513); // (read before written on a path: the VM's slot)
	float t8 = F (87401); // (read before written on a path: the VM's slot)
	if (h >= 0.0f)
	{
		n = n * qc::VR_PD_HoldFactor (pl, h); // (sysweap: two hands and heft hold it firmer)
	}
	float t0 = (n <= 0.0f) || (h < 0.0f);
	if (!QI (t0))
	{
		t5 = h == qk::cVR_OffHand;
		t8 = ((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * t5)) == 0.0f;
	}
	if (t0 || t8)
	{
		return;
	}
	int st = qc::VR_PD_Holder (pl, h).ofs ();
	t0 = E (st)->vr_pd_jolts > 0.0f;
	if (QI (t0))
	{
		t5 = G->time - E (st)->vr_pd_jolt_t;
		t5 = t5 > qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_window));
	}
	if (t0 && t5)
	{
		// (the grip recovered)
		Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
	}
	Ent (st).set (&qfields::vr_pd_jolts, E (st)->vr_pd_jolts + n);
	Ent (st).set (&qfields::vr_pd_jolt_t, G->time);
	Ent (st).set (&qfields::vr_pd_jnew, E (st)->vr_pd_jnew + n);
	Ent (st).set (&qfields::vr_pd_jdir, dir);
	Ent (st).set (&qfields::vr_pd_jwhy, why);
	G->vr_pd_jolted = G->vr_pd_jolted + n;
	int ternary = n == 1.0f ? qstr::empty.id () : qstr::s.id ();
	float t91 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_jolts));
	qc::VR_PD_Log (
	    game::Str (QI (bi::sprintf (qstr::s_g_jolt_s_on_hand, why, n, ternary, h, E (st)->vr_pd_jolts, t91).bits ())));
}

// vr_playerdisarm.qc:304
void VR_PD_ShotAdd (Ent pl, float h, float amount, glm::vec3 dir, glm::vec3 at, game::Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ShotAdd);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	if (amount <= 0.0f)
	{
		return;
	}
	int st = qc::VR_PD_Holder (pl, h).ofs ();
	G->vr_pd_hits = G->vr_pd_hits + 1.0f;
	float t0 = E (st)->vr_pd_sum <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time - E (st)->vr_pd_sum_t;
		t1 = t1 > qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_window);
	}
	if (t0 || t1)
	{
		Ent (st).set (&qfields::vr_pd_sum, 0.0f);
		Ent (st).set (&qfields::vr_pd_sum_t, G->time);
	}
	float need = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_player_disarm_shot));
	float before = qbi::floor (E (st)->vr_pd_sum / need);
	Ent (st).set (&qfields::vr_pd_sum, E (st)->vr_pd_sum + amount);
	float n = qbi::floor (E (st)->vr_pd_sum / need) - before;
	qc::VR_PD_Struck (at);
	qc::VR_PD_Log (game::Str (QI (bi::sprintf (qstr::s_1f_1f_of_g_a, what, amount, E (st)->vr_pd_sum, need).bits ())));
	qc::VR_PD_Jolt (pl, h, qbi::min_ (n, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_jolts))), dir, what);
}

// vr_playerdisarm.qc:327
void VR_PD_Warn (Ent pl, float h, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Warn);
	// (the hand's knock and buzz read self)
	{
		const SelfScope selfScope (pl);
		bi::handimpact (h, 4.0f, qbi::normalize (dir));
		bi::haptic (h, 0.0f, 0.200000003f, 90.0f, 0.800000012f);
	}
	// sound(pl, CHAN_AUTO, "weapons/tink1.wav", ..., ATTN_NORM);
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	qc::sound (pl, qk::CHAN_AUTO, qstr::weapons_tink1_wav, qvr::ownvolume::disarmSent, qk::ATTN_NORM + qvr::ownvolume::mark);
	if ((float)((int)E (pl)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		qc::sprint (pl, qstr::your_grip_on_your_weapon_loosens);
	}
	G->vr_pd_warns = G->vr_pd_warns + 1.0f;
}

// vr_playerdisarm.qc:347
float VR_PD_NearHand (Ent pl, glm::vec3 from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_NearHand);
	float best = -1.0f;
	float bestD = 0.0f;
	float h = 0.0f;
	while (frame.turn () && (h <= 1.0f))
	{
		if (!QI (qc::VR_Parry_WeaponLine (pl, h)))
		{
		}
		else
		{
			float d = qbi::vlen (
			    ((E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand))) -
			    from);
			if ((best < 0.0f) || (d < bestD))
			{
				best = h;
				bestD = d;
			}
		}
		h = h + 1.0f;
	}
	return best;
}

// vr_playerdisarm.qc:367
void VR_PD_Shot (Ent xFrom, glm::vec3 xA, glm::vec3 xB, glm::vec3 xDir, float xDamage, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Shot);
	float t1 = F (87399); // (read before written on a path: the VM's slot)
	if (!QI (qc::VR_PD_ByOn (xFrom)))
	{
		return;
	}
	glm::vec3 fw = G->v_forward;
	glm::vec3 rt = G->v_right;
	glm::vec3 up = G->v_up;
	int te = G->trace_ent.ofs ();
	glm::vec3 tp = G->trace_endpos;
	float tf = G->trace_fraction;
	glm::vec3 tn = G->trace_plane_normal;
	float near_ = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_near));
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && pl)
	{
		float t0 = pl != xFrom.ofs () && qc::VR_PD_On (Ent (pl), xFrom);
		if (QI (t0))
		{
			t1 = qc::VR_AGS_Closest (xA, xB, E (pl)->origin, E (pl)->origin) < 128.0f;
		}
		if (t0 && t1)
		{
			t1 = te == pl;
			glm::vec3 b = (tf < 1.0f) && t1 ? xB + (qbi::normalize (xDir) * 24.0f) : xB;
			qc::VR_PD_Meet (Ent (pl), xA, b, near_);
			if (G->vr_pd_hand >= 0.0f)
			{
				float w = G->vr_pd_part == 1.0f ? qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w)
				                                : qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
				t0 = xDamage * qc::VR_AGS_KindWeight (xKind);
				float amt = (t0 * w) * (G->vr_pd_gap <= 0.0f ? 1.0f : 0.5f);
				t1 = qc::VR_AGS_KindName (xKind).bits ();
				int what = bi::sprintf (qstr::s_on_your_s_hand_g,
				                        t1,
				                        G->vr_pd_part == 1.0f ? qstr::weapon.id () : qstr::hand.id (),
				                        G->vr_pd_hand)
				               .id ();
				if (qc::VR_PD_PvP (xFrom) != 0.0f)
				{
					qc::VR_PD_Add (Ent (pl), G->vr_pd_hand, amt, xDir, xFrom, xA + ((b - xA) * G->vr_pd_s), game::Str (what));
				}
				else
				{
					qc::VR_PD_ShotAdd (Ent (pl), G->vr_pd_hand, amt, xDir, xA + ((b - xA) * G->vr_pd_s), game::Str (what));
				}
			}
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	G->v_forward = fw;
	G->v_right = rt;
	G->v_up = up;
	G->trace_ent = Ent (te);
	G->trace_endpos = tp;
	G->trace_fraction = tf;
	G->trace_plane_normal = tn;
}

// vr_playerdisarm.qc:417
float VR_PD_ProjKind (Ent e, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ProjKind);
	// (e.flags & (FL_MONSTER | FL_CLIENT)) || (e.vr_ags_by.classname == "vr_pd_hand" && e.vr_ags_by.owner == pl))
	if ((E (e)->owner == pl) || (E (e)->owner == G->world) || !E (E (e)->owner)->takedamage ||
	    qveq (E (e)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) || (float)((int)E (e)->flags & (int)40.0f) ||
	    (QCPP_SEQ (E (E (e)->vr_ags_by)->classname, qstr::vr_pd_hand) && (E (E (e)->vr_ags_by)->owner == pl)))
	{
		return -1.0f;
	}
	// (nails, rockets, grenades: a monster's or a player's)
	float k = qc::VR_AGS_ProjKind (e);
	if (k >= 0.0f)
	{
		return k;
	}
	if ((E (e)->touch == game::Fn (fnum::Laser_Touch)) || (E (e)->touch == game::Fn (fnum::ZombieGrenadeTouch)))
	{
		return qk::QVR_AGS_NAIL;
	}
	if ((E (e)->touch == game::Fn (fnum::OgreGrenadeTouch)) || (E (e)->touch == game::Fn (fnum::ShalMissileTouch)))
	{
		return qk::QVR_AGS_BLAST;
	}
	return -1.0f;
}

// vr_playerdisarm.qc:440
float VR_PD_ProjDamage (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ProjDamage);
	if ((float)((int)E (E (e)->owner)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		return qc::VR_AGS_ProjDamage (e, kind);
	}
	if (E (e)->touch == game::Fn (fnum::Laser_Touch))
	{
		return 15.0f;
	}
	if (E (e)->touch == game::Fn (fnum::superspike_touch))
	{
		return 18.0f;
	}
	if (E (e)->touch == game::Fn (fnum::ZombieGrenadeTouch))
	{
		return 10.0f;
	}
	if (kind == qk::QVR_AGS_NAIL)
	{
		return 9.0f;
	}
	// (an ogre's grenade, a vore's ball: their blast's)
	return 40.0f;
}

// vr_playerdisarm.qc:454
void VR_PD_Projectiles (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Projectiles);
	float t90;
	float rolls = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj);
	float near_ = qbi::max_ (0.0f,
	                         rolls != 0.0f ? qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_near)
	                                       : qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_near));
	RadiusList inRange (E (pl)->origin + glm::vec3 (0.0f, 0.0f, 16.0f), 112.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float kind = qc::VR_PD_ProjKind (Ent (e), pl);
		// (a player's projectile: PvP; a monster's: PvE)
		float t0 = kind >= 0.0f;
		if (QI (t0))
		{
			t90 = qc::VR_PD_ByOn (E (e)->owner);
		}
		if (t0 && t90)
		{
			glm::vec3 a = E (e)->origin - (E (e)->velocity * G->frametime);
			glm::vec3 b = E (e)->origin + (E (e)->velocity * G->frametime);
			qc::VR_PD_Meet (pl, a, b, near_);
			if (G->vr_pd_hand >= 0.0f)
			{
				int st = qc::VR_PD_Holder (pl, G->vr_pd_hand).ofs ();
				// (counted once)
				Ent (e).set (&qfields::vr_ags_by, Ent (st));
				float dmg = qc::VR_PD_ProjDamage (Ent (e), kind);
				float w = G->vr_pd_part == 1.0f ? qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_weapon_w)
				                                : qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_hand_w);
				int t91 = qc::VR_AGS_KindName (kind).id ();
				int what = bi::sprintf (qstr::s_on_your_s_hand_g,
				                        QF (t91),
				                        G->vr_pd_part == 1.0f ? qstr::weapon.id () : qstr::hand.id (),
				                        G->vr_pd_hand)
				               .id ();
				if (!QI (qc::VR_PD_PvP (E (e)->owner)))
				{
					t0 = dmg * qc::VR_AGS_KindWeight (kind);
					qc::VR_PD_ShotAdd (pl, G->vr_pd_hand, t0 * w, E (e)->velocity, a + ((b - a) * G->vr_pd_s), game::Str (what));
				}
				else if (rolls != 0.0f)
				{
					float f = G->vr_pd_gap <= 0.0f
					              ? 1.0f
					              : (near_ > 0.0f ? qbi::max_ (0.0f, 1.0f - (G->vr_pd_gap / near_)) : 0.0f);
					float chance = qc::VR_Disarm_ProjChance (dmg, kind, f * w, qbi::cvar_hget (G->cvarh_vr_player_disarm_chance));
					chance = chance * qc::VR_PD_HoldFactor (pl, G->vr_pd_hand); // (sysweap: two hands and heft)
					float r = qbi::random ();
					G->vr_pd_hits = G->vr_pd_hits + 1.0f;
					G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
					qc::VR_PD_Log (
					    game::Str (QI (bi::sprintf (qstr::s_0f_damage_chance_2f_rolled, what, dmg, chance, r).bits ())));
					if (r < chance)
					{
						Ent (st).set (&qfields::vr_pd_projwon, 1.0f);
						Ent (st).set (&qfields::vr_ags_dir, E (e)->velocity);
						Ent (st).set (&qfields::vr_ags_acc, 0.0f);
					}
				}
				else
				{
					t0 = dmg * qc::VR_AGS_KindWeight (kind);
					qc::VR_PD_Add (pl,
					               G->vr_pd_hand,
					               (t0 * w) * (G->vr_pd_gap <= 0.0f ? 1.0f : 0.5f),
					               E (e)->velocity,
					               E (e)->owner,
					               a + ((b - a) * G->vr_pd_s),
					               game::Str (what));
				}
			}
		}
		e = inRange.next ();
	}
}

// vr_playerdisarm.qc:508
void VR_PD_Frame (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Frame);
	float c, h, need, jc, jr, won, t0, t9;
	int st, ternary, ternary_77504, ternary_77509;
	t0 = qc::VR_PD_Can (pl);
	if (!QI (t0))
	{
		c = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(c <= 1.0f))
				break;
			if (c == qk::cVR_MainHand)
			{
				ternary = E (pl)->vr_pd_main.ofs ();
			}
			else
			{
				ternary = E (pl)->vr_pd_off.ofs ();
			}
			st = ternary;
			if (st)
			{
				Ent (st).set (&qfields::vr_ags_pend, 0.0f);
				Ent (st).set (&qfields::vr_pd_projwon, 0.0f);
				Ent (st).set (&qfields::vr_pd_jnew, 0.0f);
				Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
			}
			c = c + 1.0f;
		}
		return;
	}
	qc::VR_PD_Projectiles (pl);
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h <= 1.0f))
			break;
		if (h == qk::cVR_MainHand)
		{
			ternary_77504 = E (pl)->vr_pd_main.ofs ();
		}
		else
		{
			ternary_77504 = E (pl)->vr_pd_off.ofs ();
		}
		st = ternary_77504;
		if (st == G->world.ofs ())
		{
		}
		else
		{
			if (E (st)->vr_pd_jnew > 0.0f)
			{
				Ent (st).set (&qfields::vr_pd_jnew, 0.0f);
				need = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_jolts));
				if ((((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) != 0.0f)
				{
					Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
				}
				else if (E (st)->vr_pd_jolts >= need)
				{
					jc = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_chance)));
					jr = qbi::random ();
					G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
					if ((jc >= 1.0f) || (jr < jc))
					{
						Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
						Ent (st).set (&qfields::vr_pd_sum, 0.0f);
						qc::VR_PD_Disarm (pl, h, E (st)->vr_pd_jdir, 150.0f + (75.0f * need), E (st)->vr_pd_jwhy);
						goto s678890;
					}
					qc::VR_PD_Log (game::Str (
					    QI (bi::sprintf (qstr::hand_g_g_jolts_chance_2f, h, E (st)->vr_pd_jolts, jc, jr).bits ())));
					Ent (st).set (&qfields::vr_pd_jolts, need - 1.0f);
					qc::VR_PD_Warn (pl, h, E (st)->vr_pd_jdir);
				}
				else
				{
					qc::VR_PD_Warn (pl, h, E (st)->vr_pd_jdir);
				}
			}
			if (E (st)->vr_pd_projwon != 0.0f)
			{
				Ent (st).set (&qfields::vr_pd_projwon, 0.0f);
				Ent (st).set (&qfields::vr_ags_pend, 0.0f);
				qc::VR_PD_Disarm (pl, h, E (st)->vr_ags_dir, 300.0f, qstr::a_projectile);
			}
			else if (!QI (E (st)->vr_ags_pend))
			{
			}
			else if ((((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) !=
			         0.0f)
			{
				Ent (st).set (&qfields::vr_ags_pend, 0.0f);
				Ent (st).set (&qfields::vr_ags_acc, 0.0f);
			}
			else
			{
				G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
				won = qc::VR_Disarm_Roll (Ent (st), F (OFS_RETURN));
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
				if (won != 0.0f)
				{
					t9 = 150.0f + qbi::min_ (150.0f, G->vr_disarm_acc * 3.0f);
					bi::sprintf (qstr::shot_1f_damage, G->vr_disarm_acc);
					qc::VR_PD_Disarm (pl, h, G->vr_disarm_dir, t9, game::Str (QI (F (OFS_RETURN))));
				}
			}
		}
	s678890:
		h = h + 1.0f;
	}
}

// vr_playerdisarm.qc:595
void VR_PD_Blow (Ent pl, Ent by, float h, float damage, float gap, float line, float bodyBlow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Blow);
	if (!qc::VR_PD_On (pl, by) || (damage <= 0.0f))
	{
		return;
	}
	G->vr_pd_blows = G->vr_pd_blows + 1.0f;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dirparry_contact);
	float reach = qbi::max_ (0.5f, F (OFS_RETURN)) + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_vol_blow));
	if (!QI (qc::VR_PD_PvP (by)))
	{
		float heavy = damage >= qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_player_disarm_heavy));
		if ((h >= 0.0f) &&
		    !(((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f) &&
		    (gap <= reach))
		{
			float ternary = heavy != 0.0f ? 2.0f : 1.0f;
			glm::vec3 v3 = ((E (pl)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (pl)->offhandpos * float (h == qk::cVR_OffHand))) -
			               E (by)->origin;
			bi::sprintf (qstr::s_s_sblow_of_g_on,
			             E (by)->classname.bits (),
			             heavy != 0.0f ? qstr::heavy.id () : qstr::empty.id (),
			             damage);
			qc::VR_PD_Jolt (pl, h, ternary, v3, game::Str (QI (F (OFS_RETURN))));
			return;
		}
		// (an armed humanoid's punch, butt or shove)
		// (sysdmg, A Armed 11: or the blow's kind: any monster's body blow, a zombie's swipe as a grunt's punch;
		// VR_Hit_BodyBlow, decided by the hit, not by who struck)
		float fist = !line && (E (by)->vr_ag || E (by)->vr_eshove_striking || bodyBlow > 0.0f);
		if ((!fist) && (!heavy))
		{
			qc::VR_PD_Log (game::Str (QI (bi::sprintf (qstr::s_s_blow_of_g_on, E (by)->classname.bits (), damage).bits ())));
			return;
		}
		float nh = qc::VR_PD_NearHand (pl, E (by)->origin);
		if (nh < 0.0f)
		{
			// (no weapon held: nothing to knock out)
			return;
		}
		glm::vec3 v6 = ((E (pl)->handpos * float (nh != 0.0f)) + (E (pl)->offhandpos * float (nh == 0.0f))) - E (by)->origin;
		bi::sprintf (qstr::s_s_s_of_g_on,
		             E (by)->classname.bits (),
		             fist != 0.0f ? qstr::fist.id () : qstr::heavy_blow.id (),
		             damage);
		qc::VR_PD_Jolt (pl, nh, 1.0f, v6, game::Str (QI (F (OFS_RETURN))));
		return;
	}
	if ((((h < 0.0f) || (((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f)) ||
	     (gap > reach)) ||
	    damage < qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_damage))
	{
		return;
	}
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
	float chance = qbi::min_ (1.0f, qbi::max_ (0.0f, F (OFS_RETURN)));
	float r = qbi::random ();
	G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
	qc::VR_PD_Log (game::Str (
	    QI (bi::sprintf (qstr::s_s_blow_of_g_on_2, E (by)->classname.bits (), damage, h, gap, chance, r).bits ())));
	if (r < chance)
	{
		glm::vec3 v9 = ((E (pl)->handpos * float (h != qk::cVR_OffHand)) +
		                (E (pl)->offhandpos * float (h == qk::cVR_OffHand))) -
		               E (by)->origin;
		bi::sprintf (qstr::a_blow_of_g, damage);
		qc::VR_PD_Disarm (pl, h, v9, 150.0f, game::Str (QI (F (OFS_RETURN))));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PD_Blow ()
{
	float* const qg = qcvm->globals;
	qc::VR_PD_Blow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
} // namespace qct
