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
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int spawn = 13;
constexpr int particle2 = 67;
constexpr int dprint = 22;
constexpr int haptic = 71;
constexpr int setorigin = 3;
constexpr int handimpact = 72;
constexpr int find = 17;
constexpr int findradius = 20;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_playerdisarm.qc:70
void VR_PD_Log (int s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Log, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_agrunt_shotdisarm_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_debug) != 0.0f;
	if (t0)
	{
		// bprint(sprintf("playerdisarm: %s\n", s));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71978, "playerdisarm: %s\n"), s));
	}
	// };
}

// vr_playerdisarm.qc:81
float VR_PD_ByOn (int by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ByOn, 4);
	float ternary, t0;
	// return (by.flags & FL_CLIENT) ? cvar_hget(cvarh_vr_player_disarm_pvp) : cvar_hget(cvarh_vr_player_disarm);
	if ((float)((int)E(by)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_player_disarm_pvp);
		ternary = t0;
		return ternary;
	}
	ternary = qbi::cvar_hget(G->cvarh_vr_player_disarm);
	return ternary;
}

// vr_playerdisarm.qc:87
float VR_PD_Can (int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Can, 2);
	float t0, t1;
	// return (cvar_hget(cvarh_vr_player_disarm) || ((coop || deathmatch) && cvar_hget(cvarh_vr_player_disarm_pvp))) &&
	t0 = qbi::cvar_hget(G->cvarh_vr_player_disarm);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = (G->coop || G->deathmatch) && qbi::cvar_hget(G->cvarh_vr_player_disarm_pvp);
	}
	t0 = t0 || t1;
	if (QI(t0))
	{
		// (pl.flags & FL_CLIENT) &&
		t1 = (float)((int)E(pl)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// pl.health > 0 && pl.deadflag == DEAD_NO && cvar_hget(cvarh_vr_player_disarm_chance) > 0;
		t1 = E(pl)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(pl)->deadflag == G->cVR_OffHand;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_player_disarm_chance) > 0.0f;
	}
	return t0 && t1;
}

// vr_playerdisarm.qc:96
float VR_PD_On (int pl, int by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_On, 2);
	float t0;
	// return VR_PD_ByOn(by) && VR_PD_Can(pl);
	t0 = qc::VR_PD_ByOn(by);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_PD_Can(pl);
	}
	return t0 && F(OFS_RETURN);
}

// vr_playerdisarm.qc:102
int VR_PD_Holder (int pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Holder, 2);
	int e, ternary;
	// entity e = h == cVR_MainHand ? pl.vr_pd_main : pl.vr_pd_off;
	if (h == G->TRUE_)
	{
		ternary = E(pl)->vr_pd_main.ofs ();
	}
	else
	{
		ternary = E(pl)->vr_pd_off.ofs ();
	}
	e = ternary;
	// if(e == world)
	if (e == G->world.ofs ())
	{
		// e = spawn();
		e = QBUILTINI(qb::spawn);
		// e.classname = "vr_pd_hand";
		Ent (e).set (&qfields::classname, game::Str (QSTR(71979, "vr_pd_hand")));
		// e.owner = pl;
		Ent (e).set (&qfields::owner, Ent (pl));
		// e.cnt = h;
		Ent (e).set (&qfields::cnt, h);
		// if(h == cVR_MainHand) { pl.vr_pd_main = e; } else { pl.vr_pd_off = e; }
		if (h == G->TRUE_)
		{
			Ent (pl).set (&qfields::vr_pd_main, Ent (e));
			// return e;
			return e;
		}
		// if(h == cVR_MainHand) { pl.vr_pd_main = e; } else { pl.vr_pd_off = e; }
		Ent (pl).set (&qfields::vr_pd_off, Ent (e));
	}
	// return e;
	return e;
}

// vr_playerdisarm.qc:118
void VR_PD_Meet (int pl, glm::vec3 a, glm::vec3 b, float near_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Meet, 5);
	float parts, d, h, t0, t1;
	glm::vec3 hp;
	// vr_pd_hand = -1;
	G->vr_pd_hand = -1.0f;
	// vr_pd_s = 2;
	G->vr_pd_s = 2.0f;
	// vr_pd_gap = 999;
	G->vr_pd_gap = 999.0f;
	// float parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
	parts = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_parts);
	// for(float h = 0; h <= 1; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h <= 1.0f)) break;
		// if(!VR_Parry_WeaponLine(pl, h)) // (an empty hand, a fist: nothing to knock out)
		t0 = qc::VR_Parry_WeaponLine(pl, h);
		if (!QI(t0))
		{
			// continue;
			// if(parts != 1)
		}
		else
		{
			if (parts != 1.0f)
			{
				// d = VR_AGS_Closest(a, b, vr_parry_butt, vr_parry_end) - VR_AGS_W_RADIUS -
				F(OFS_RETURN) = qc::VR_AGS_Closest(a, b, G->vr_parry_butt, G->vr_parry_end);
				t0 = F(OFS_RETURN) - G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				// cvar_hget(cvarh_vr_agrunt_vol_shot_weapon);
				d = t0 - qbi::cvar_hget(G->cvarh_vr_agrunt_vol_shot_weapon);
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
				hp = (E(pl)->handpos * float(h != G->cVR_OffHand)) + (E(pl)->offhandpos * float(h == G->cVR_OffHand));
				// d = VR_AGS_Closest(a, b, hp, hp) - VR_AGS_H_RADIUS - cvar_hget(cvarh_vr_agrunt_vol_shot_hand);
				F(OFS_RETURN) = qc::VR_AGS_Closest(a, b, hp, hp);
				t1 = F(OFS_RETURN) - G->VR_HEAD_MARGIN_;
				d = t1 - qbi::cvar_hget(G->cvarh_vr_agrunt_vol_shot_hand);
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
	const FnFrame frame (fnum::VR_PD_Struck, 2);
	// if(vr_pd_part == 1)
	if (G->vr_pd_part == 1.0f)
	{
		// particle2(at, '0 0 20', QVR_PARTICLE_PRESET_SPARKS, 2);
		QBUILTIN(qb::particle2, at, glm::vec3(0.0f, 0.0f, 20.0f), G->AID_LAVA_NAILS_, 2.0f);
	}
	// };
}

// vr_playerdisarm.qc:168
void VR_PD_Add (int pl, float h, float amount, glm::vec3 dir, int by, glm::vec3 at, int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Add, 2);
	float t0;
	int st;
	// if(amount <= 0)
	if (amount <= 0.0f)
	{
		// return;
		return;
	}
	// entity st = VR_PD_Holder(pl, h);
	st = qc::VR_PD_Holder(pl, h);
	// st.vr_ags_shooter = by;
	Ent (st).set (&qfields::vr_ags_shooter, Ent (by));
	// vr_pd_hits = vr_pd_hits + 1;
	G->vr_pd_hits = G->vr_pd_hits + 1.0f;
	// if(!VR_Disarm_Add(st, amount, dir))
	t0 = qc::VR_Disarm_Add(st, amount, dir);
	if (!QI(t0))
	{
		// VR_PD_Log(sprintf("%s: %.1f, cooling down (%.2f s)", what, amount, st.vr_ags_cool - time));
		qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(71883, "%s: %.1f, cooling down (%.2f s)"), what, amount, E(st)->vr_ags_cool - G->time)));
		// return;
		return;
	}
	// VR_PD_Struck(at);
	qc::VR_PD_Struck(at);
	// max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_damage))));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_damage);
	F(OFS_RETURN) = qbi::max_(0.00999999978f, F(OFS_RETURN));
	qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(71980, "%s: %.1f, %.1f of %g"), what, amount, E(st)->vr_ags_acc, F(OFS_RETURN))));
	// };
}

// vr_playerdisarm.qc:191
void VR_PD_DisarmSound (int pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_DisarmSound, 2);
	float vol, ternary_77504;
	int at, ternary, ternary_77505;
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_player_disarm_sound)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_sound);
	vol = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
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
		ternary = pl;
	}
	at = ternary;
	// sound(at, at == pl ? CHAN_AUTO : CHAN_BODY, "vr/disarm_clang.wav", vol, ATTN_NORM);
	if (at == pl)
	{
		ternary_77504 = G->cVR_OffHand;
	}
	else
	{
		ternary_77504 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	qc::sound(at, ternary_77504, QSTR(61157, "vr/disarm_clang.wav"), vol, G->TRUE_);
	// if(pl.flags & FL_CLIENT)
	if ((float)((int)E(pl)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// stuffcmd(pl, sprintf("playvol vr/disarm_sting.wav %g\n", vol));
		QBUILTIN(qb::sprintf, QSTR(71981, "playvol vr/disarm_sting.wav %g\n"), vol);
		qc::stuffcmd(pl, QI(F(OFS_RETURN)));
	}
	// vr_pd_sounds = vr_pd_sounds + 1;
	G->vr_pd_sounds = G->vr_pd_sounds + 1.0f;
	// at == pl ? "your hand" : "the weapon", pl.netname, h, vol));
	if (at == pl)
	{
		ternary_77505 = QSTR(71983, "your hand");
	}
	else
	{
		ternary_77505 = QSTR(71984, "the weapon");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(71982, "playerdisarm: sounds: the clang at %s for everyone near, the..."), ternary_77505, E(pl)->netname.bits (), h, vol));
	// };
}

// vr_playerdisarm.qc:213
float VR_Player_Disarm (int v, float vh, int taker, float th, glm::vec3 dir, float speed, int why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Player_Disarm, 4);
	float t8 = F(77530); // (read before written on a path: the VM's slot)
	float ternary, catching, t0, t11, t14;
	int oldSelf, w, ternary_77512;
	glm::vec3 v3, v4;
	// if(!(v.flags & FL_CLIENT) || VRIsHandWeaponless(v, vh))
	t0 = !(float)((int)E(v)->flags & (int)G->FL_CLIENT_);
	if (!QI(t0))
	{
		t8 = ((E(v)->weapon * (vh != G->cVR_OffHand)) + (E(v)->weapon2 * (vh == G->cVR_OffHand))) == 0.0f;
	}
	if (t0 || t8)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = v; // (the hand's getters, the buzz and the drop read self)
	G->self = Ent (v);
	// haptic(vh, 0.0, 0.35, 120, 1.0);
	QBUILTIN(qb::haptic, vh, 0.0f, 0.349999994f, 120.0f, 1.0f);
	// vr_wpn_dropped = world;
	G->vr_wpn_dropped = G->world;
	// DropWeaponInHandScaled(v, vh, VRGetEntWeapon(v, vh), VRGetEntWeaponFlags(v, vh),
	t11 = (E(v)->weapon * (vh != G->cVR_OffHand)) + (E(v)->weapon2 * (vh == G->cVR_OffHand));
	t14 = (E(v)->weaponflags * (vh != G->cVR_OffHand)) + (E(v)->weaponflags2 * (vh == G->cVR_OffHand));
	// taker ? 0 : max(0, cvar_hget(cvarh_vr_weight_drop_velocity)));
	if (taker)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_weight_drop_velocity));
	}
	qc::DropWeaponInHandScaled(v, vh, t11, t14, ternary);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// entity w = vr_wpn_dropped;
	w = G->vr_wpn_dropped.ofs ();
	// VR_PD_DisarmSound(v, vh); // (the clang where it left the hand, before a taker takes it)
	qc::VR_PD_DisarmSound(v, vh);
	// if(w && taker)
	if (QF(w) && QF(taker))
	{
		// setorigin(w, VRGetEntHandPos(taker, th));
		QBUILTIN(qb::setorigin, w, (E(taker)->handpos * float(th != G->cVR_OffHand)) + (E(taker)->offhandpos * float(th == G->cVR_OffHand)));
		// w.velocity = '0 0 0';
		Ent (w).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// w.vr_spin = '0 0 0';
		Ent (w).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
		// w.handtouch_ent = taker;
		Ent (w).set (&qfields::handtouch_ent, Ent (taker));
		// w.handtouch_hand = th;
		Ent (w).set (&qfields::handtouch_hand, th);
		// float catching = forcegrabCatching;
		catching = G->forcegrabCatching;
		// forcegrabCatching = TRUE; // (taken now, however long ago the grab began)
		G->forcegrabCatching = G->TRUE_;
		// wpnthrow_handtouch_ent(w);
		qc::wpnthrow_handtouch_ent(w);
		// forcegrabCatching = catching;
		G->forcegrabCatching = catching;
		// else if(w && dir != '0 0 0')
	}
	else if (QF(w) && qvne(dir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// w.velocity = w.velocity + normalize(dir) * speed * 0.5 + '0 0 60';
		v3 = E(w)->velocity;
		v4 = qbi::normalize(dir) * speed;
		Ent (w).set (&qfields::velocity, (v3 + (v4 * 0.5f)) + glm::vec3(0.0f, 0.0f, 60.0f));
	}
	// if(taker)
	if (taker)
	{
		// sprint(v, sprintf("%s takes your weapon!\n", taker.netname));
		QBUILTIN(qb::sprintf, QSTR(71985, "%s takes your weapon!\n"), E(taker)->netname.bits ());
		qc::sprint(v, QI(F(OFS_RETURN)));
		// else
		// sprint(v, "Your weapon is knocked out of your hand!\n");
	}
	else
	{
		qc::sprint(v, QSTR(71986, "Your weapon is knocked out of your hand!\n"));
		// VR_PD_Log(sprintf("%s's hand %g: %s: %s", v.netname, vh, why, taker ? "taken" : "knocked out"));
	}
	if (taker)
	{
		ternary_77512 = QSTR(57365, "taken");
	}
	else
	{
		ternary_77512 = QSTR(71988, "knocked out");
	}
	qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(71987, "%s's hand %g: %s: %s"), E(v)->netname.bits (), vh, why, ternary_77512)));
	// return TRUE;
	return G->TRUE_;
}

// vr_playerdisarm.qc:257
void VR_PD_Disarm (int pl, float h, glm::vec3 dir, float speed, int why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Disarm, 10);
	float t6;
	// if(VRIsHandWeaponless(pl, h))
	if ((((E(pl)->weapon * (h != G->cVR_OffHand)) + (E(pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f) != 0.0f)
	{
		// return;
		return;
	}
	// particle2(VRGetEntHandPos(pl, h), '0 0 60', QVR_PARTICLE_PRESET_SPARKS, 12);
	QBUILTIN(qb::particle2, (E(pl)->handpos * float(h != G->cVR_OffHand)) + (E(pl)->offhandpos * float(h == G->cVR_OffHand)), glm::vec3(0.0f, 0.0f, 60.0f), G->AID_LAVA_NAILS_, 12.0f);
	// sound(pl, CHAN_AUTO, sprintf("weapons/ric%g.wav", 1 + min(2, floor(random() * 3))), 1, ATTN_NORM);
	F(OFS_RETURN) = qbi::floor(qbi::random() * 3.0f);
	t6 = 1.0f + qbi::min_(2.0f, F(OFS_RETURN));
	QBUILTIN(qb::sprintf, QSTR(71885, "weapons/ric%g.wav"), t6);
	qc::sound(pl, G->cVR_OffHand, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
	// stuffcmd(pl, "bf\n"); // (a flash, as a pickup's)
	qc::stuffcmd(pl, QSTR(53897, "bf\n"));
	// if(VR_Player_Disarm(pl, h, world, 0, dir, speed, why))
	t6 = qc::VR_Player_Disarm(pl, h, G->world.ofs (), 0.0f, dir, speed, why) != 0.0f;
	if (QI(t6))
	{
		// vr_pd_disarms = vr_pd_disarms + 1;
		G->vr_pd_disarms = G->vr_pd_disarms + 1.0f;
		// vr_pd_last_hand = h;
		G->vr_pd_last_hand = h;
	}
	// };
}

// vr_playerdisarm.qc:275
float VR_PD_PvP (int by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_PvP, 4);
	// return (by.flags & FL_CLIENT) != 0;
	return (float)((int)E(by)->flags & (int)G->FL_CLIENT_) != 0.0f;
}

// vr_playerdisarm.qc:281
void VR_PD_Jolt (int pl, float h, float n, glm::vec3 dir, int why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Jolt, 4);
	float t5 = F(77513); // (read before written on a path: the VM's slot)
	float t8 = F(87401); // (read before written on a path: the VM's slot)
	float t0;
	int st, ternary;
	// if(n <= 0 || h < 0 || VRIsHandWeaponless(pl, h))
	t0 = (n <= 0.0f) || (h < 0.0f);
	if (!QI(t0))
	{
		t5 = h == G->cVR_OffHand;
		t8 = ((E(pl)->weapon * (h != G->cVR_OffHand)) + (E(pl)->weapon2 * t5)) == 0.0f;
	}
	if (t0 || t8)
	{
		// return;
		return;
	}
	// entity st = VR_PD_Holder(pl, h);
	st = qc::VR_PD_Holder(pl, h);
	// if(st.vr_pd_jolts > 0 && time - st.vr_pd_jolt_t > max(0, cvar_hget(cvarh_vr_player_disarm_window)))
	t0 = E(st)->vr_pd_jolts > 0.0f;
	if (QI(t0))
	{
		t5 = G->time - E(st)->vr_pd_jolt_t;
		t5 = t5 > qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_player_disarm_window));
	}
	if (t0 && t5)
	{
		// st.vr_pd_jolts = 0; // (the grip recovered)
		Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
	}
	// st.vr_pd_jolts = st.vr_pd_jolts + n;
	Ent (st).set (&qfields::vr_pd_jolts, E(st)->vr_pd_jolts + n);
	// st.vr_pd_jolt_t = time;
	Ent (st).set (&qfields::vr_pd_jolt_t, G->time);
	// st.vr_pd_jnew = st.vr_pd_jnew + n;
	Ent (st).set (&qfields::vr_pd_jnew, E(st)->vr_pd_jnew + n);
	// st.vr_pd_jdir = dir;
	Ent (st).set (&qfields::vr_pd_jdir, dir);
	// st.vr_pd_jwhy = why;
	Ent (st).set (&qfields::vr_pd_jwhy, game::Str (why));
	// vr_pd_jolted = vr_pd_jolted + n;
	G->vr_pd_jolted = G->vr_pd_jolted + n;
	// VR_PD_Log(sprintf("%s: %g jolt%s on hand %g (%g of %g)", why, n, n == 1 ? "" : "s", h, st.vr_pd_jolts,
	if (n == 1.0f)
	{
		ternary = QSTR(53425, "");
	}
	else
	{
		ternary = QSTR(54571, "s");
		// max(1, cvar_hget(cvarh_vr_player_disarm_jolts))));
	}
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_jolts);
	F(OFS_RETURN) = qbi::max_(1.0f, F(OFS_RETURN));
	qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(71989, "%s: %g jolt%s on hand %g (%g of %g)"), why, n, ternary, h, E(st)->vr_pd_jolts, F(OFS_RETURN))));
	// };
}

// vr_playerdisarm.qc:304
void VR_PD_ShotAdd (int pl, float h, float amount, glm::vec3 dir, glm::vec3 at, int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ShotAdd, 2);
	float t1 = F(77514); // (read before written on a path: the VM's slot)
	float need, before, n, t0;
	int st;
	// if(amount <= 0)
	if (amount <= 0.0f)
	{
		// return;
		return;
	}
	// entity st = VR_PD_Holder(pl, h);
	st = qc::VR_PD_Holder(pl, h);
	// vr_pd_hits = vr_pd_hits + 1;
	G->vr_pd_hits = G->vr_pd_hits + 1.0f;
	// if(st.vr_pd_sum <= 0 || time - st.vr_pd_sum_t > cvar_hget(cvarh_vr_agrunt_shotdisarm_window))
	t0 = E(st)->vr_pd_sum <= 0.0f;
	if (!QI(t0))
	{
		t1 = G->time - E(st)->vr_pd_sum_t;
		t1 = t1 > qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_window);
	}
	if (t0 || t1)
	{
		// st.vr_pd_sum = 0;
		Ent (st).set (&qfields::vr_pd_sum, 0.0f);
		// st.vr_pd_sum_t = time;
		Ent (st).set (&qfields::vr_pd_sum_t, G->time);
	}
	// float need = max(0.5, cvar_hget(cvarh_vr_player_disarm_shot));
	need = qbi::max_(0.5f, qbi::cvar_hget(G->cvarh_vr_player_disarm_shot));
	// float before = floor(st.vr_pd_sum / need);
	before = qbi::floor(E(st)->vr_pd_sum / need);
	// st.vr_pd_sum = st.vr_pd_sum + amount;
	Ent (st).set (&qfields::vr_pd_sum, E(st)->vr_pd_sum + amount);
	// float n = floor(st.vr_pd_sum / need) - before;
	n = qbi::floor(E(st)->vr_pd_sum / need) - before;
	// VR_PD_Struck(at);
	qc::VR_PD_Struck(at);
	// VR_PD_Log(sprintf("%s: %.1f, %.1f of %g a jolt", what, amount, st.vr_pd_sum, need));
	qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(71990, "%s: %.1f, %.1f of %g a jolt"), what, amount, E(st)->vr_pd_sum, need)));
	// VR_PD_Jolt(pl, h, min(n, max(1, cvar_hget(cvarh_vr_player_disarm_jolts))), dir, what);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_jolts);
	F(OFS_RETURN) = qbi::max_(1.0f, F(OFS_RETURN));
	F(OFS_RETURN) = qbi::min_(n, F(OFS_RETURN));
	qc::VR_PD_Jolt(pl, h, F(OFS_RETURN), dir, what);
	// };
}

// vr_playerdisarm.qc:327
void VR_PD_Warn (int pl, float h, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Warn, 4);
	float vol;
	int oldSelf;
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = pl; // (the hand's knock and buzz read self)
	G->self = Ent (pl);
	// handimpact(h, 4, normalize(dir));
	QSETV(OFS_RETURN, qbi::normalize(dir));
	QBUILTIN(qb::handimpact, h, 4.0f, QV(OFS_RETURN));
	// haptic(h, 0.0, 0.2, 90, 0.8);
	QBUILTIN(qb::haptic, h, 0.0f, 0.200000003f, 90.0f, 0.800000012f);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_player_disarm_sound)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_sound);
	vol = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
	// if(vol > 0)
	if (vol > 0.0f)
	{
		// sound(pl, CHAN_AUTO, "weapons/tink1.wav", vol, ATTN_NORM);
		qc::sound(pl, G->cVR_OffHand, QSTR(54603, "weapons/tink1.wav"), vol, G->TRUE_);
	}
	// if(pl.flags & FL_CLIENT)
	if ((float)((int)E(pl)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// sprint(pl, "Your grip on your weapon loosens!\n");
		qc::sprint(pl, QSTR(71991, "Your grip on your weapon loosens!\n"));
	}
	// vr_pd_warns = vr_pd_warns + 1;
	G->vr_pd_warns = G->vr_pd_warns + 1.0f;
	// };
}

// vr_playerdisarm.qc:347
float VR_PD_NearHand (int pl, glm::vec3 from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_NearHand, 3);
	float best, bestD, h, d, t0;
	// float best = -1;
	best = -1.0f;
	// float bestD = 0;
	bestD = 0.0f;
	// for(float h = 0; h <= 1; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h <= 1.0f)) break;
		// if(!VR_Parry_WeaponLine(pl, h))
		t0 = qc::VR_Parry_WeaponLine(pl, h);
		if (!QI(t0))
		{
			// continue;
			// float d = vlen(VRGetEntHandPos(pl, h) - from);
		}
		else
		{
			d = qbi::vlen(((E(pl)->handpos * float(h != G->cVR_OffHand)) + (E(pl)->offhandpos * float(h == G->cVR_OffHand))) - from);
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
void VR_PD_Shot (int xFrom, glm::vec3 xA, glm::vec3 xB, glm::vec3 xDir, float xDamage, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Shot, 2);
	float t1 = F(87399); // (read before written on a path: the VM's slot)
	float tf, near_, w, ternary_77537, amt, ternary_77539, t0;
	int te, pl, what, ternary_77541;
	glm::vec3 fw, rt, up, tp, tn, b, ternary, v0;
	// if(!VR_PD_ByOn(xFrom))
	t0 = qc::VR_PD_ByOn(xFrom);
	if (!QI(t0))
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
	near_ = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_near));
	// for(entity pl = VR_Player(); pl; pl = VR_NextPlayer(pl))
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!pl) break;
		// if(pl != xFrom && VR_PD_On(pl, xFrom) && VR_AGS_Closest(xA, xB, pl.origin, pl.origin) < 128)
		t0 = pl != xFrom && qc::VR_PD_On(pl, xFrom);
		if (QI(t0))
		{
			t1 = qc::VR_AGS_Closest(xA, xB, E(pl)->origin, E(pl)->origin) < 128.0f;
		}
		if (t0 && t1)
		{
			// vector b = (tf < 1 && te == pl) ? xB + normalize(xDir) * 24 : xB;
			t1 = te == pl;
			if ((tf < 1.0f) && t1)
			{
				v0 = qbi::normalize(xDir) * 24.0f;
				ternary = xB + v0;
			}
			else
			{
				ternary = xB;
			}
			b = ternary;
			// VR_PD_Meet(pl, xA, b, near);
			qc::VR_PD_Meet(pl, xA, b, near_);
			// if(vr_pd_hand >= 0)
			if (G->vr_pd_hand >= 0.0f)
			{
				// float w = vr_pd_part == 1 ? cvar_hget(cvarh_vr_agrunt_shotdisarm_weapon_w) :
				if (G->vr_pd_part == 1.0f)
				{
					t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_weapon_w);
					ternary_77537 = t0;
					// cvar_hget(cvarh_vr_agrunt_shotdisarm_hand_w);
				}
				else
				{
					ternary_77537 = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_hand_w);
				}
				w = ternary_77537;
				// float amt = xDamage * VR_AGS_KindWeight(xKind) * w * (vr_pd_gap <= 0 ? 1 : 0.5);
				t0 = xDamage * qc::VR_AGS_KindWeight(xKind);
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
				I(OFS_RETURN) = qc::VR_AGS_KindName(xKind);
				t1 = F(OFS_RETURN);
				if (G->vr_pd_part == 1.0f)
				{
					ternary_77541 = QSTR(54574, "weapon");
				}
				else
				{
					ternary_77541 = QSTR(57368, "hand");
					// vr_pd_hand);
				}
				what = QBUILTINI(qb::sprintf, QSTR(71992, "%s on your %s (hand %g)"), t1, ternary_77541, G->vr_pd_hand);
				// if(VR_PD_PvP(xFrom))
				t0 = qc::VR_PD_PvP(xFrom) != 0.0f;
				if (QI(t0))
				{
					// VR_PD_Add(pl, vr_pd_hand, amt, xDir, xFrom, xA + (b - xA) * vr_pd_s, what);
					qc::VR_PD_Add(pl, G->vr_pd_hand, amt, xDir, xFrom, xA + ((b - xA) * G->vr_pd_s), what);
					// else
					// VR_PD_ShotAdd(pl, vr_pd_hand, amt, xDir, xA + (b - xA) * vr_pd_s, what);
				}
				else
				{
					qc::VR_PD_ShotAdd(pl, G->vr_pd_hand, amt, xDir, xA + ((b - xA) * G->vr_pd_s), what);
					// }
				}
			}
		}
		pl = QBUILTINI(qb::find, pl, fld::classname, QSTR(53483, "player"));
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
float VR_PD_ProjKind (int e, int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ProjKind, 3);
	float k;
	int t1 = I(87399); // (read before written on a path: the VM's slot)
	int t2 = I(87401); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.owner == pl || e.owner == world || !e.owner.takedamage || e.velocity == '0 0 0' ||
	t0 = QI(E(e)->owner.ofs () == pl);
	if (!t0)
	{
		t1 = QI(E(e)->owner == G->world);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(!E(E(e)->owner)->takedamage);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(qveq(E(e)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// (e.flags & (FL_MONSTER | FL_CLIENT)) || (e.vr_ags_by.classname == "vr_pd_hand" && e.vr_ags_by.owner == pl))
		t1 = QI((float)((int)E(e)->flags & (int)40.0f));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(E(e)->vr_ags_by)->classname, QSTR(71979, "vr_pd_hand")));
		if (t1)
		{
			t2 = QI(E(E(e)->vr_ags_by)->owner.ofs () == pl);
		}
		t1 = QI(QF(t1) && QF(t2));
	}
	if (QF(t0) || QF(t1))
	{
		// return -1;
		return -1.0f;
	}
	// float k = VR_AGS_ProjKind(e); // (nails, rockets, grenades: a monster's or a player's)
	k = qc::VR_AGS_ProjKind(e);
	// if(k >= 0)
	if (k >= 0.0f)
	{
		// return k;
		return k;
	}
	// if(e.touch == Laser_Touch || e.touch == ZombieGrenadeTouch)
	t0 = QI(E(e)->touch == G->Laser_Touch);
	if (!t0)
	{
		t1 = QI(E(e)->touch == G->ZombieGrenadeTouch);
	}
	if (QF(t0) || QF(t1))
	{
		// return QVR_AGS_NAIL;
		return G->TRUE_;
	}
	// if(e.touch == OgreGrenadeTouch || e.touch == ShalMissileTouch)
	t0 = QI(E(e)->touch == G->OgreGrenadeTouch);
	if (!t0)
	{
		t1 = QI(E(e)->touch == G->ShalMissileTouch);
	}
	if (QF(t0) || QF(t1))
	{
		// return QVR_AGS_BLAST;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return -1;
	return -1.0f;
}

// vr_playerdisarm.qc:440
float VR_PD_ProjDamage (int e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_ProjDamage, 5);
	// if(e.owner.flags & FL_CLIENT)
	if ((float)((int)E(E(e)->owner)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return VR_AGS_ProjDamage(e, kind);
		return qc::VR_AGS_ProjDamage(e, kind);
	}
	// if(e.touch == Laser_Touch) { return 15; }
	if (E(e)->touch == G->Laser_Touch)
	{
		return 15.0f;
	}
	// if(e.touch == superspike_touch) { return 18; }
	if (E(e)->touch == G->superspike_touch)
	{
		return 18.0f;
	}
	// if(e.touch == ZombieGrenadeTouch) { return 10; }
	if (E(e)->touch == G->ZombieGrenadeTouch)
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
void VR_PD_Projectiles (int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Projectiles, 2);
	float rolls, near_, ternary, kind, dmg, w, ternary_77515, f, ternary_77519, ternary_77520, chance, r, ternary_77523, t0, t1;
	int e, next, st, what, ternary_77517;
	glm::vec3 a, b;
	// float rolls = cvar_hget(cvarh_vr_agrunt_shotdisarm_proj);
	rolls = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj);
	// float near = max(0, rolls ? cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_near) : cvar_hget(cvarh_vr_agrunt_shotdisarm_near));
	if (rolls != 0.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj_near);
		ternary = t0;
	}
	else
	{
		ternary = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_near);
	}
	near_ = qbi::max_(0.0f, ternary);
	// entity e = findradius(pl.origin + '0 0 16', 112);
	e = QBUILTINI(qb::findradius, E(pl)->origin + glm::vec3(0.0f, 0.0f, 16.0f), 112.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next = e.chain;
		next = E(e)->chain.ofs ();
		// float kind = VR_PD_ProjKind(e, pl);
		kind = qc::VR_PD_ProjKind(e, pl);
		// if(kind >= 0 && VR_PD_ByOn(e.owner)) // (a player's projectile: PvP; a monster's: PvE)
		t0 = kind >= 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_PD_ByOn(QI(E(e)->owner.bits ()));
		}
		if (t0 && F(OFS_RETURN))
		{
			// vector a = e.origin - e.velocity * frametime;
			a = E(e)->origin - (E(e)->velocity * G->frametime);
			// vector b = e.origin + e.velocity * frametime;
			b = E(e)->origin + (E(e)->velocity * G->frametime);
			// VR_PD_Meet(pl, a, b, near);
			qc::VR_PD_Meet(pl, a, b, near_);
			// if(vr_pd_hand >= 0)
			if (G->vr_pd_hand >= 0.0f)
			{
				// entity st = VR_PD_Holder(pl, vr_pd_hand);
				st = qc::VR_PD_Holder(pl, G->vr_pd_hand);
				// e.vr_ags_by = st; // (counted once)
				Ent (e).set (&qfields::vr_ags_by, Ent (st));
				// float dmg = VR_PD_ProjDamage(e, kind);
				dmg = qc::VR_PD_ProjDamage(e, kind);
				// float w = vr_pd_part == 1 ? cvar_hget(cvarh_vr_agrunt_shotdisarm_weapon_w) :
				if (G->vr_pd_part == 1.0f)
				{
					t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_weapon_w);
					ternary_77515 = t0;
					// cvar_hget(cvarh_vr_agrunt_shotdisarm_hand_w);
				}
				else
				{
					ternary_77515 = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_hand_w);
				}
				w = ternary_77515;
				// string what = sprintf("%s on your %s (hand %g)", VR_AGS_KindName(kind), vr_pd_part == 1 ? "weapon" : "hand",
				I(OFS_RETURN) = qc::VR_AGS_KindName(kind);
				t1 = F(OFS_RETURN);
				if (G->vr_pd_part == 1.0f)
				{
					ternary_77517 = QSTR(54574, "weapon");
				}
				else
				{
					ternary_77517 = QSTR(57368, "hand");
					// vr_pd_hand);
				}
				what = QBUILTINI(qb::sprintf, QSTR(71992, "%s on your %s (hand %g)"), t1, ternary_77517, G->vr_pd_hand);
				// if(!VR_PD_PvP(e.owner))
				t0 = qc::VR_PD_PvP(QI(E(e)->owner.bits ()));
				if (!QI(t0))
				{
					// VR_PD_ShotAdd(pl, vr_pd_hand, dmg * VR_AGS_KindWeight(kind) * w, e.velocity, a + (b - a) * vr_pd_s, what);
					t0 = dmg * qc::VR_AGS_KindWeight(kind);
					qc::VR_PD_ShotAdd(pl, G->vr_pd_hand, t0 * w, E(e)->velocity, a + ((b - a) * G->vr_pd_s), what);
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
							t0 = qbi::max_(0.0f, 1.0f - (G->vr_pd_gap / near_));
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
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_chance);
					chance = qc::VR_Disarm_ProjChance(dmg, kind, t0, F(OFS_RETURN));
					// float r = random();
					r = qbi::random();
					// vr_pd_hits = vr_pd_hits + 1;
					G->vr_pd_hits = G->vr_pd_hits + 1.0f;
					// vr_pd_rolls = vr_pd_rolls + 1;
					G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
					// VR_PD_Log(sprintf("%s: %.0f damage, chance %.2f, rolled %.2f", what, dmg, chance, r));
					qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(71993, "%s: %.0f damage, chance %.2f, rolled %.2f"), what, dmg, chance, r)));
					// if(r < chance)
					if (r < chance)
					{
						// st.vr_pd_projwon = TRUE;
						Ent (st).set (&qfields::vr_pd_projwon, G->TRUE_);
						// st.vr_ags_dir = e.velocity;
						Ent (st).set (&qfields::vr_ags_dir, E(e)->velocity);
						// st.vr_ags_acc = 0;
						Ent (st).set (&qfields::vr_ags_acc, 0.0f);
					}
					// else
					// VR_PD_Add(pl, vr_pd_hand, dmg * VR_AGS_KindWeight(kind) * w * (vr_pd_gap <= 0 ? 1 : 0.5), e.velocity,
				}
				else
				{
					t0 = dmg * qc::VR_AGS_KindWeight(kind);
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
					qc::VR_PD_Add(pl, G->vr_pd_hand, t0 * ternary_77523, E(e)->velocity, QI(E(e)->owner.bits ()), a + ((b - a) * G->vr_pd_s), what);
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
void VR_PD_Frame (int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Frame, 2);
	float c, h, need, jc, jr, won, t0, t9;
	int st, ternary, ternary_77504, ternary_77509;
	// if(!VR_PD_Can(pl))
	t0 = qc::VR_PD_Can(pl);
	if (!QI(t0))
	{
		// for(float c = 0; c <= 1; c++)
		c = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(c <= 1.0f)) break;
			// st = c == cVR_MainHand ? pl.vr_pd_main : pl.vr_pd_off;
			if (c == G->TRUE_)
			{
				ternary = E(pl)->vr_pd_main.ofs ();
			}
			else
			{
				ternary = E(pl)->vr_pd_off.ofs ();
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
	qc::VR_PD_Projectiles(pl);
	// for(float h = 0; h <= 1; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h <= 1.0f)) break;
		// st = h == cVR_MainHand ? pl.vr_pd_main : pl.vr_pd_off;
		if (h == G->TRUE_)
		{
			ternary_77504 = E(pl)->vr_pd_main.ofs ();
		}
		else
		{
			ternary_77504 = E(pl)->vr_pd_off.ofs ();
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
			if (E(st)->vr_pd_jnew > 0.0f)
			{
				// st.vr_pd_jnew = 0;
				Ent (st).set (&qfields::vr_pd_jnew, 0.0f);
				// float need = max(1, cvar_hget(cvarh_vr_player_disarm_jolts));
				need = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_player_disarm_jolts));
				// if(VRIsHandWeaponless(pl, h))
				if ((((E(pl)->weapon * (h != G->cVR_OffHand)) + (E(pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f) != 0.0f)
				{
					// st.vr_pd_jolts = 0;
					Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
					// else if(st.vr_pd_jolts >= need)
				}
				else if (E(st)->vr_pd_jolts >= need)
				{
					// float jc = min(1, max(0, cvar_hget(cvarh_vr_player_disarm_chance)));
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_chance);
					jc = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
					// float jr = random();
					jr = qbi::random();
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
						qc::VR_PD_Disarm(pl, h, E(st)->vr_pd_jdir, 150.0f + (75.0f * need), QI(E(st)->vr_pd_jwhy.bits ()));
						// continue;
						goto s678890;
					}
					// VR_PD_Log(sprintf("hand %g: %g jolts, chance %.2f, rolled %.2f: holds on", h, st.vr_pd_jolts, jc, jr));
					qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(71994, "hand %g: %g jolts, chance %.2f, rolled %.2f: holds on"), h, E(st)->vr_pd_jolts, jc, jr)));
					// st.vr_pd_jolts = need - 1;
					Ent (st).set (&qfields::vr_pd_jolts, need - 1.0f);
					// VR_PD_Warn(pl, h, st.vr_pd_jdir);
					qc::VR_PD_Warn(pl, h, E(st)->vr_pd_jdir);
					// else
					// VR_PD_Warn(pl, h, st.vr_pd_jdir);
				}
				else
				{
					qc::VR_PD_Warn(pl, h, E(st)->vr_pd_jdir);
					// if(st.vr_pd_projwon)
				}
			}
			if (E(st)->vr_pd_projwon != 0.0f)
			{
				// st.vr_pd_projwon = FALSE;
				Ent (st).set (&qfields::vr_pd_projwon, 0.0f);
				// st.vr_ags_pend = FALSE;
				Ent (st).set (&qfields::vr_ags_pend, 0.0f);
				// VR_PD_Disarm(pl, h, st.vr_ags_dir, 300, "a projectile");
				qc::VR_PD_Disarm(pl, h, E(st)->vr_ags_dir, 300.0f, QSTR(57869, "a projectile"));
				// continue;
				// if(!st.vr_ags_pend)
			}
			else if (!QI(E(st)->vr_ags_pend))
			{
				// continue;
				// if(VRIsHandWeaponless(pl, h))
			}
			else if ((((E(pl)->weapon * (h != G->cVR_OffHand)) + (E(pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f) != 0.0f)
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
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_chance);
				won = qc::VR_Disarm_Roll(st, F(OFS_RETURN));
				// vr_disarm_r, won ? "" : ": holds on"));
				if (won != 0.0f)
				{
					ternary_77509 = QSTR(53425, "");
				}
				else
				{
					ternary_77509 = QSTR(71996, ": holds on");
				}
				qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(71995, "roll on hand %g: %.1f damage, chance %.2f, rolled %.2f%s"), h, G->vr_disarm_acc, G->vr_disarm_chance, G->vr_disarm_r, ternary_77509)));
				// if(won)
				if (won != 0.0f)
				{
					// VR_PD_Disarm(pl, h, vr_disarm_dir, 150 + min(150, vr_disarm_acc * 3), sprintf("shot, %.1f damage", vr_disarm_acc));
					t9 = 150.0f + qbi::min_(150.0f, G->vr_disarm_acc * 3.0f);
					QBUILTIN(qb::sprintf, QSTR(71997, "shot, %.1f damage"), G->vr_disarm_acc);
					qc::VR_PD_Disarm(pl, h, G->vr_disarm_dir, t9, QI(F(OFS_RETURN)));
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
void VR_PD_Blow (int pl, int by, float h, float damage, float gap, float line)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PD_Blow, 3);
	float t5 = F(77528); // (read before written on a path: the VM's slot)
	float t6 = F(77529); // (read before written on a path: the VM's slot)
	float t15 = F(87451); // (read before written on a path: the VM's slot)
	float reach, heavy, ternary, fist, nh, chance, r, t0, t13;
	int ternary_77508, ternary_77511;
	glm::vec3 v3, v4, v6, v7, v9, v10;
	// if(!VR_PD_On(pl, by) || damage <= 0)
	t0 = !qc::VR_PD_On(pl, by);
	if (t0 || (damage <= 0.0f))
	{
		// return;
		return;
	}
	// vr_pd_blows = vr_pd_blows + 1;
	G->vr_pd_blows = G->vr_pd_blows + 1.0f;
	// float reach = max(0.5, cvar_hget(cvarh_vr_dirparry_contact)) + max(0, cvar_hget(cvarh_vr_agrunt_vol_blow));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dirparry_contact);
	t0 = qbi::max_(0.5f, F(OFS_RETURN));
	reach = t0 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_agrunt_vol_blow));
	// if(!VR_PD_PvP(by))
	t0 = qc::VR_PD_PvP(by);
	if (!QI(t0))
	{
		// float heavy = damage >= max(1, cvar_hget(cvarh_vr_player_disarm_heavy));
		heavy = damage >= qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_player_disarm_heavy));
		// if(h >= 0 && !VRIsHandWeaponless(pl, h) && gap <= reach)
		t0 = h >= 0.0f;
		if (QI(t0))
		{
			t6 = E(pl)->weapon2 * (h == G->cVR_OffHand);
			t5 = !(((E(pl)->weapon * (h != G->cVR_OffHand)) + t6) == 0.0f);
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
			v4 = (E(pl)->handpos * float(h != G->cVR_OffHand)) + (E(pl)->offhandpos * float(h == G->cVR_OffHand));
			v3 = v4 - E(by)->origin;
			// by.classname, heavy ? "heavy " : "", damage));
			if (heavy != 0.0f)
			{
				ternary_77508 = QSTR(71999, "heavy ");
			}
			else
			{
				ternary_77508 = QSTR(53425, "");
			}
			QBUILTIN(qb::sprintf, QSTR(71998, "%s's %sblow of %g on your weapon"), E(by)->classname.bits (), ternary_77508, damage);
			qc::VR_PD_Jolt(pl, h, ternary, v3, QI(F(OFS_RETURN)));
			// return;
			return;
		}
		// float fist = !line && (by.vr_ag || by.vr_eshove_striking); // (an armed humanoid's punch, butt or shove)
		t5 = !line;
		if (QI(t5))
		{
			t6 = E(by)->vr_ag;
			t6 = t6 || E(by)->vr_eshove_striking;
		}
		fist = t5 && t6;
		// if(!fist && !heavy)
		if ((!fist) && (!heavy))
		{
			// VR_PD_Log(sprintf("%s's blow of %g on your body: too light to jolt", by.classname, damage));
			qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(72000, "%s's blow of %g on your body: too light to jolt"), E(by)->classname.bits (), damage)));
			// return;
			return;
		}
		// float nh = VR_PD_NearHand(pl, by.origin);
		nh = qc::VR_PD_NearHand(pl, E(by)->origin);
		// if(nh < 0)
		if (nh < 0.0f)
		{
			// return; // (no weapon held: nothing to knock out)
			return;
		}
		// VR_PD_Jolt(pl, nh, 1, VRGetEntHandPos(pl, nh) - by.origin, sprintf("%s's %s of %g on your body", by.classname,
		v7 = (E(pl)->handpos * float(nh != G->cVR_OffHand)) + (E(pl)->offhandpos * float(nh == G->cVR_OffHand));
		v6 = v7 - E(by)->origin;
		// fist ? "fist" : "heavy blow", damage));
		if (fist != 0.0f)
		{
			ternary_77511 = QSTR(57738, "fist");
		}
		else
		{
			ternary_77511 = QSTR(72002, "heavy blow");
		}
		QBUILTIN(qb::sprintf, QSTR(72001, "%s's %s of %g on your body"), E(by)->classname.bits (), ternary_77511, damage);
		qc::VR_PD_Jolt(pl, nh, 1.0f, v6, QI(F(OFS_RETURN)));
		// return;
		return;
	}
	// if(h < 0 || VRIsHandWeaponless(pl, h) || gap > reach || damage < cvar_hget(cvarh_vr_agrunt_disarm_damage))
	t6 = h < 0.0f;
	if (!QI(t6))
	{
		t15 = ((E(pl)->weapon * (h != G->cVR_OffHand)) + (E(pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f;
	}
	t13 = gap > reach;
	if (((t6 || t15) || t13) || damage < qbi::cvar_hget(G->cvarh_vr_agrunt_disarm_damage))
	{
		// return;
		return;
	}
	// float chance = min(1, max(0, cvar_hget(cvarh_vr_player_disarm_chance)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_chance);
	chance = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
	// float r = random();
	r = qbi::random();
	// vr_pd_rolls = vr_pd_rolls + 1;
	G->vr_pd_rolls = G->vr_pd_rolls + 1.0f;
	// h, gap, chance, r));
	qc::VR_PD_Log(QI(QBUILTINF(qb::sprintf, QSTR(72003, "%s's blow of %g on your weapon (hand %g, %.1f units): chance..."), E(by)->classname.bits (), damage, h, gap, chance, r)));
	// if(r < chance)
	if (r < chance)
	{
		// VR_PD_Disarm(pl, h, VRGetEntHandPos(pl, h) - by.origin, 150, sprintf("a blow of %g", damage));
		v10 = (E(pl)->handpos * float(h != G->cVR_OffHand)) + (E(pl)->offhandpos * float(h == G->cVR_OffHand));
		v9 = v10 - E(by)->origin;
		QBUILTIN(qb::sprintf, QSTR(72004, "a blow of %g"), damage);
		qc::VR_PD_Disarm(pl, h, v9, 150.0f, QI(F(OFS_RETURN)));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PD_Log ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Log (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PD_ByOn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PD_ByOn (I(OFS_PARM0));
}
void VR_PD_Can ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PD_Can (I(OFS_PARM0));
}
void VR_PD_On ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PD_On (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_PD_Holder ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PD_Holder (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_PD_Meet ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Meet (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_PD_Struck ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Struck (QV(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PD_Add ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Add (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), I(OFS_PARM4), QV(OFS_PARM5), I(OFS_PARM6));
	QCPP_DONEG();
}
void VR_PD_DisarmSound ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_DisarmSound (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Player_Disarm ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Player_Disarm (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4), F(OFS_PARM5), I(OFS_PARM6));
}
void VR_PD_Disarm ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Disarm (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void VR_PD_PvP ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PD_PvP (I(OFS_PARM0));
}
void VR_PD_Jolt ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Jolt (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void VR_PD_ShotAdd ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_ShotAdd (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void VR_PD_Warn ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Warn (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void VR_PD_NearHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PD_NearHand (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_PD_Shot ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Shot (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
	QCPP_DONEG();
}
void VR_PD_ProjKind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PD_ProjKind (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_PD_ProjDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PD_ProjDamage (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_PD_Projectiles ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Projectiles (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PD_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Frame (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PD_Blow ()
{
	float *const qg = qcvm->globals;
	qc::VR_PD_Blow (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
	QCPP_DONEG();
}
} // namespace qct
