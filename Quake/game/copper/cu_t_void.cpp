// cu_t_void.cpp -- the game code of QuakeC's copper/cu_t_void.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_t.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_t_void.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_TintScreen = 22697;
constexpr int cu_TintScreenColor = 22698;
constexpr int cu_void_unplunge = 22700;
constexpr int cu_void_salvation = 22701;
constexpr int cu_void_func_touch = 22702;
constexpr int cu_void_fall_hitbottom = 22703;
constexpr int cu_void_fall_unplunge = 22704;
constexpr int cu_void_fallthink = 22705;
constexpr int cu_player_void_monitor_think = 22706;
constexpr int cu_player_spawn_void_monitor = 22707;
constexpr int cu_void_trigger_touch = 22708;
constexpr int cu_void_find_teleport = 22709;
constexpr int cu_void_lock = 22710;
constexpr int cu_func_void = 22711;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm gl_cshiftpercent {76027}; // "gl_cshiftpercent"
constexpr game::StrImm gl_farclip {76028}; // "gl_farclip"
constexpr game::StrImm info_teleport_destination {59625}; // "info_teleport_destination"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_v_cshift {76024}; // "\nv_cshift "
constexpr game::StrImm nl_v_cshift_0_0_0 {76023}; // "\nv_cshift 0 0 0 "
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_land2_wav {56591}; // "player/land2.wav"
constexpr game::StrImm player_q3fall_wav {76029}; // "player/q3fall.wav"
constexpr game::StrImm player_splat1_wav {76030}; // "player/splat1.wav"
constexpr game::StrImm player_voidmonitor {76026}; // "player_voidmonitor"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm trigger_void {75903}; // "trigger_void"
constexpr game::StrImm void_ghost {76031}; // "void_ghost"
constexpr game::StrImm void_plunge_trigger {76032}; // "void_plunge_trigger"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_t_void.qc:39
void cu_TintScreen (Ent cu_who, float cu_amt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_TintScreen);
	// if (cu_noTint)
	if (G->cu_noTint != 0.0f)
	{
		// cu_who.cu_tint = cu_amt;
		cu_who.set (&qfields::cu_tint, cu_amt);
		// cu_who.cu_tint_color = '0 0 0';
		cu_who.set (&qfields::cu_tint_color, glm::vec3 (0.0f, 0.0f, 0.0f));
		// }
		return;
	}
	// stuffcmd(cu_who, "\nv_cshift 0 0 0 ");
	qc::stuffcmd (cu_who, qstr::nl_v_cshift_0_0_0);
	// stuffcmd(cu_who, ftos(cu_amt));
	qc::stuffcmd (cu_who, game::Str (QI (bi::ftos (cu_amt).bits ())));
	// stuffcmd(cu_who, "\n");
	qc::stuffcmd (cu_who, qstr::nl);
	// }
}

// copper/cu_t_void.qc:61
void cu_TintScreenColor (Ent cu_who, float cu_amt, glm::vec3 cu_color)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_TintScreenColor);
	float t0;
	// if (cu_color_x <= 1 && cu_color_y <= 1 && cu_color_z <= 1)
	t0 = (cu_color.x <= 1.0f) && (cu_color.y <= 1.0f);
	if (t0 && (cu_color.z <= 1.0f))
	{
		// cu_color *= 255;
		cu_color = cu_color * 255.0f;
	}
	// cu_color_x = ceil(cu_color_x);
	cu_color.x = qbi::ceil (cu_color.x);
	// cu_color_y = ceil(cu_color_y);
	cu_color.y = qbi::ceil (cu_color.y);
	// cu_color_z = ceil(cu_color_z);
	cu_color.z = qbi::ceil (cu_color.z);
	// if (cu_noTint)
	if (G->cu_noTint != 0.0f)
	{
		// cu_who.cu_tint = cu_amt;
		cu_who.set (&qfields::cu_tint, cu_amt);
		// cu_who.cu_tint_color = cu_color;
		cu_who.set (&qfields::cu_tint_color, cu_color);
		// }
		return;
	}
	// stuffcmd(cu_who, "\nv_cshift ");
	qc::stuffcmd (cu_who, qstr::nl_v_cshift);
	// stuffcmd(cu_who, ftos(cu_color_x));
	qc::stuffcmd (cu_who, game::Str (QI (bi::ftos (cu_color.x).bits ())));
	// stuffcmd(cu_who, " ");
	qc::stuffcmd (cu_who, qstr::space);
	// stuffcmd(cu_who, ftos(cu_color_y));
	qc::stuffcmd (cu_who, game::Str (QI (bi::ftos (cu_color.y).bits ())));
	// stuffcmd(cu_who, " ");
	qc::stuffcmd (cu_who, qstr::space);
	// stuffcmd(cu_who, ftos(cu_color_z));
	qc::stuffcmd (cu_who, game::Str (QI (bi::ftos (cu_color.z).bits ())));
	// stuffcmd(cu_who, " ");
	qc::stuffcmd (cu_who, qstr::space);
	// stuffcmd(cu_who, ftos(cu_amt));
	qc::stuffcmd (cu_who, game::Str (QI (bi::ftos (cu_amt).bits ())));
	// stuffcmd(cu_who, "\n");
	qc::stuffcmd (cu_who, qstr::nl);
	// }
}

// copper/cu_t_void.qc:149
void cu_void_unplunge (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_unplunge);
	float t0;
	// cu_e.cu_customflags &~= cu_CFL_PLUNGE;
	t0 = E (cu_e)->cu_customflags;
	t0 = t0 - (float)((int)t0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	cu_e.set (&qfields::cu_customflags, t0);
	// cu_e.takedamage = cu_DAMAGE_AIM;
	cu_e.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// cu_e.solid = cu_SOLID_SLIDEBOX;
	cu_e.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (cu_e.movetype != cu_MOVETYPE_NOCLIP)
	if (E (cu_e)->movetype != G->FL_CLIENT_)
	{
		// cu_e.movetype = cu_MOVETYPE_WALK;
		cu_e.set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// cu_e.model = "progs/player.mdl";
	cu_e.set (&qfields::model, qstr::progs_player_mdl);
	// cu_SUB_CallAsSelf(cu_W_ResetWeaponState, cu_e); // restore weaponmodel
	qc::cu_SUB_CallAsSelf (G->cu_W_ResetWeaponState, cu_e);
	// cu_TintScreen(cu_e,0);
	qc::cu_TintScreen (cu_e, 0.0f);
	// }
}

// copper/cu_t_void.qc:167
float cu_void_salvation (Ent cu_me, Ent cu_o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_salvation);
	float t0;
	int cu_spot;
	// entity cu_spot = cu_void_find_teleport(cu_me);
	cu_spot = qc::cu_void_find_teleport (cu_me).ofs ();
	// if (!cu_spot)
	if (!cu_spot)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if ( cu_DamageCanKill(cu_o, cu_me.dmg) )
	t0 = qc::cu_DamageCanKill (cu_o, E (cu_me)->dmg) != 0.0f;
	if (QI (t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_void_unplunge(cu_o);
	qc::cu_void_unplunge (cu_o);
	// cu_o.velocity = '0 0 0';
	cu_o.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (cu_me.dmg > 0)
	if (E (cu_me)->dmg > 0.0f)
	{
		// cu_T_Damage(cu_o, cu_me, cu_me, cu_me.dmg, cu_DMGTYPE_FALLING);
		qc::cu_T_Damage (cu_o, cu_me, cu_me, E (cu_me)->dmg, G->VR_HANDGUARD_MAIN_);
		// cu_teleport(cu_o, cu_spot, cu_TRUE, cu_TRUE);
		qc::cu_teleport (cu_o, Ent (cu_spot), G->TRUE_, G->TRUE_);
		// sound (cu_o, cu_CHAN_VOICE, "player/land2.wav", 1, cu_ATTN_NORM);
		qc::sound (cu_o, G->VR_ATT_DAGGER_, qstr::player_land2_wav, 1.0f, G->TRUE_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_teleport(cu_o, cu_spot, cu_TRUE, cu_TRUE);
	qc::cu_teleport (cu_o, Ent (cu_spot), G->TRUE_, G->TRUE_);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_t_void.qc:197
void cu_void_func_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_func_touch);
	float t0;
	// if ( other.solid == cu_SOLID_BSP || other.solid == cu_SOLID_TRIGGER )
	if (E (G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E (G->other)->solid == G->TRUE_)
	{
		// return;
		return;
	}
	// if ( cu_CheckValidTouch() ) // a living player not in noclip
	t0 = qc::cu_CheckValidTouch () != 0.0f;
	if (QI (t0))
	{
		// cu_TintScreenColor(other, 255, self.cu_fadecolor);
		qc::cu_TintScreenColor (G->other, 255.0f, E (G->self)->fog_color);
		// other.velocity = '0 0 0';
		G->other.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// other.solid = cu_SOLID_NOT;
		G->other.set (&qfields::solid, 0.0f);
		// other.movetype = cu_MOVETYPE_NONE;
		G->other.set (&qfields::movetype, 0.0f);
		// other.weaponmodel = cu_string_null;
		G->other.set (&qfields::weaponmodel, G->cu_string_null);
		// other.model = cu_string_null;
		G->other.set (&qfields::model, G->cu_string_null);
		// if (!(other.cu_customflags & cu_CFL_PLUNGE))
		if (!QI ((float)((int)E (G->other)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
		{
			// other.armorvalue = 0;
			G->other.set (&qfields::armorvalue, 0.0f);
			// if (!cu_void_salvation(self, other))  // maybe save him anyway?
			t0 = qc::cu_void_salvation (G->self, G->other);
			if (!QI (t0))
			{
				// cu_T_Damage(other, self, self, 5000, cu_DMGTYPE_FALLING); // or just blast him now and forget about it
				qc::cu_T_Damage (G->other, G->self, G->self, 5000.0f, G->VR_HANDGUARD_MAIN_);
			}
			// return;
			return;
		}
		// other.takedamage = cu_DAMAGE_NO;
		G->other.set (&qfields::takedamage, 0.0f);
		// return;
		return;
	}
	// else if (other.classname != "player") // not a living player who IS in noclip
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// if (other.takedamage)
		if (E (G->other)->takedamage != 0.0f)
		{
			// other.cu_customflags |= cu_CFL_PLUNGE; // set this so Killed() doesn't throw gibs
			G->other.set (&qfields::cu_customflags,
			              (float)((int)E (G->other)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// if (other.enemy.classname == "player")
			if (QCPP_SEQ (E (E (G->other)->enemy)->classname, qstr::player))
			{
				// cu_Killed(other,other.enemy, cu_DMGTYPE_FALLING);
				qc::cu_Killed (G->other, Ent (QI (E (G->other)->enemy.bits ())), G->VR_HANDGUARD_MAIN_);
				// return;
				return;
			}
			// else if (other.cu_oldenemy.classname == "player")
			if (QCPP_SEQ (E (E (G->other)->cu_oldenemy)->classname, qstr::player))
			{
				// cu_Killed(other,other.cu_oldenemy, cu_DMGTYPE_FALLING);
				qc::cu_Killed (G->other, Ent (QI (E (G->other)->cu_oldenemy.bits ())), G->VR_HANDGUARD_MAIN_);
			}
			// return;
			return;
		}
		// cu_SUB_CallAsSelf(cu_SUB_Remove,other);
		qc::cu_SUB_CallAsSelf (G->cu_SUB_Remove, G->other);
	}
	// }
}

// copper/cu_t_void.qc:255
void cu_void_fall_hitbottom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_fall_hitbottom);
	int t0, t1;
	// self.enemy.takedamage = cu_DAMAGE_YES; // need this first for salvation damage check
	Ent (E (G->self)->enemy).set (&qfields::takedamage, G->TRUE_);
	// if (cu_void_salvation(self.owner, self.enemy))
	t0 = QI (qc::cu_void_salvation (Ent (QI (E (G->self)->owner.bits ())), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// self.enemy.cu_customflags = cu_not(self.enemy.cu_customflags, cu_CFL_UNDYING);
	t0 = E (G->self)->enemy.ofs ();
	Ent (t0).set (&qfields::cu_customflags,
	              qc::cu_not (E (E (G->self)->enemy)->cu_customflags, G->QVR_VRBITS0_MAINHAND_RELOADING_));
	// self.enemy.flags = cu_not(self.enemy.flags, cu_FL_GODMODE);
	t0 = E (G->self)->enemy.ofs ();
	Ent (t0).set (&qfields::flags, qc::cu_not (E (E (G->self)->enemy)->flags, G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// if (cu_has_invuln(self.enemy))
	t0 = QI (qc::cu_has_invuln (Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f);
	if (t0)
	{
		// self.enemy.items = self.enemy.items - (self.enemy.items & cu_IT_INVULNERABILITY);
		t1 = QI (E (E (G->self)->enemy)->items -
		         (float)((int)E (E (G->self)->enemy)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
		Ent (E (G->self)->enemy).set (&qfields::items, QF (t1));
		// self.enemy.cu_invincible_finished = 0;
		Ent (E (G->self)->enemy).set (&qfields::cu_invincible_finished, 0.0f);
		// self.enemy.cu_invincible_time = 0;
		Ent (E (G->self)->enemy).set (&qfields::cu_invincible_time, 0.0f);
	}
	// self.enemy.armorvalue = 0;
	Ent (E (G->self)->enemy).set (&qfields::armorvalue, 0.0f);
	// cu_T_Damage(self.enemy, self.owner, self.owner, 5000, cu_DMGTYPE_FALLING);
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())),
	                 Ent (QI (E (G->self)->owner.bits ())),
	                 Ent (QI (E (G->self)->owner.bits ())),
	                 5000.0f,
	                 G->VR_HANDGUARD_MAIN_);
	// cu_SUB_RemoveSoon();
	qc::cu_SUB_RemoveSoon (game::self ());
	// }
}

// copper/cu_t_void.qc:279
void cu_void_fall_unplunge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_fall_unplunge);
	const Ent self = game::self ();
	// cu_void_unplunge(self.enemy);
	qc::cu_void_unplunge (Ent (QI (self->enemy.bits ())));
	// }
}

// copper/cu_t_void.qc:288
void cu_void_fallthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_fallthink);
	float cu_plummet, t1;
	int t0;
	// if ( self.enemy.origin_z > self.oldorigin_z  // player rose back up out of the pit, mostly convenience for noclipping around
	t1 = E (G->self)->oldorigin.z;
	t0 = QI (E (E (G->self)->enemy)->origin.z > t1);
	// || self.owner.flags & cu_CFL_LOCKED )   // player fell into a void as it was LOCKed :(
	if (!t0)
	{
		t1 = (float)((int)E (E (G->self)->owner)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (QF (t0) || t1)
	{
		// cu_void_fall_unplunge();
		qc::cu_void_fall_unplunge ();
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon (game::self ());
		// return;
		return;
	}
	// if (self.enemy.cu_customflags & cu_CFL_LIMBO)
	if ((float)((int)E (E (G->self)->enemy)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// self.cu_pain_finished += 0.1; // don't instagib the player while waiting for the salvation spot to clear
		game::self ().set (&qfields::cu_pain_finished, E (G->self)->cu_pain_finished + 0.100000001f);
		// return;
		return;
	}
	// if ( self.enemy.movetype == cu_MOVETYPE_NONE ) // has touched the func
	if (E (E (G->self)->enemy)->movetype == G->cVR_OffHand)
	{
		// if (self.cu_pain_finished <= time)
		if (E (G->self)->cu_pain_finished <= G->time)
		{
			// cu_void_fall_hitbottom();
			qc::cu_void_fall_hitbottom ();
			// return;
			return;
		}
		// self.think = cu_void_fall_hitbottom;
		game::self ().set (&qfields::think, G->cu_void_fall_hitbottom);
		// self.nextthink = self.cu_pain_finished;
		game::self ().set (&qfields::nextthink, E (G->self)->cu_pain_finished);
		// return;
		return;
	}
	// cu_plummet = (self.enemy.origin_z - self.lip) / self.height;
	t0 = QI (E (E (G->self)->enemy)->origin.z - E (G->self)->lip);
	cu_plummet = QF (t0) / E (G->self)->height;
	// cu_plummet = 1 - cu_plummet * cu_plummet; // exponential falloff seems to look more linear, since the player accelerates exponentially
	cu_plummet = 1.0f - (cu_plummet * cu_plummet);
	// cu_plummet = cu_min( ceil( cu_plummet * 255 ), 255);
	cu_plummet = qc::cu_min (qbi::ceil (cu_plummet * 255.0f), 255.0f);
	// cu_TintScreenColor(self.enemy, cu_plummet, self.cu_fadecolor);
	qc::cu_TintScreenColor (Ent (QI (E (G->self)->enemy.bits ())), cu_plummet, E (G->self)->fog_color);
	// self.nextthink = time + 0.0333;
	game::self ().set (&qfields::nextthink, G->time + 0.0333000012f);
	// }
}

// copper/cu_t_void.qc:331
void cu_player_void_monitor_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_void_monitor_think);
	float t1;
	int t0;
	glm::vec3 v0;
	// if (self.owner.flags & cu_FL_ONGROUND || self.owner.deadflag == cu_DEAD_NO )
	t0 = QI ((float)((int)E (self->owner)->flags & (int)G->FL_ONGROUND_));
	t1 = QF (t0) != 0.0f;
	if (!QI (t1))
	{
		t1 = E (self->owner)->deadflag == G->cVR_OffHand;
	}
	if (QF (t0) || t1)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// setorigin (self, self.owner.origin + self.owner.view_ofs);
	v0 = E (self->owner)->origin;
	bi::setorigin (self, v0 + E (self->owner)->view_ofs);
	// self.velocity = self.owner.velocity;
	v0 = E (self->owner)->velocity;
	self.set (&qfields::velocity, v0);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// }
}

// copper/cu_t_void.qc:351
void cu_player_spawn_void_monitor (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_spawn_void_monitor);
	int cu_vmon;
	// entity cu_vmon = spawn();
	cu_vmon = bi::spawn ().ofs ();
	// cu_vmon.owner = self;
	Ent (cu_vmon).set (&qfields::owner, self);
	// cu_vmon.classname = "player_voidmonitor";
	Ent (cu_vmon).set (&qfields::classname, qstr::player_voidmonitor);
	// cu_vmon.movetype = cu_MOVETYPE_TOSS;
	Ent (cu_vmon).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// cu_vmon.solid = cu_SOLID_BBOX;
	Ent (cu_vmon).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setsize (cu_vmon, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
	bi::setsize (Ent (cu_vmon), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (cu_vmon, self.origin + self.view_ofs);
	bi::setorigin (Ent (cu_vmon), self->origin + self->view_ofs);
	// cu_vmon.velocity = self.velocity;
	Ent (cu_vmon).set (&qfields::velocity, self->velocity);
	// cu_vmon.think = cu_player_void_monitor_think;
	Ent (cu_vmon).set (&qfields::think, G->cu_player_void_monitor_think);
	// cu_vmon.nextthink = time;
	Ent (cu_vmon).set (&qfields::nextthink, G->time);
	// }
}

// copper/cu_t_void.qc:372
void cu_void_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_trigger_touch);
	const Ent self = game::self ();
	int cu_e, cu_fall, t0;
	// if (other.classname == "player_voidmonitor")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player_voidmonitor))
	{
		// cu_e = other.owner;
		cu_e = E (G->other)->owner.ofs ();
		// other.think = cu_SUB_Remove;
		G->other.set (&qfields::think, G->cu_SUB_Remove);
		// cu_e.movetype = cu_MOVETYPE_TOSS; // so gib head doesn't bounce 'out' of the fog
		Ent (cu_e).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// if (cu_e.cu_customflags & cu_CFL_PLUNGE) return;
		if (!((float)((int)E (cu_e)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f))
			goto s812537;
		return;
	}
	// if (!cu_CheckValidTouch()) return;
	t0 = QI (qc::cu_CheckValidTouch ());
	if (!t0)
	{
		return;
	}
	// cu_e = other;
	cu_e = G->other.ofs ();
	// if (cu_e.cu_customflags & cu_CFL_PLUNGE) return; // don't touch the trigger a bunch of times on the way down
	if ((float)((int)E (cu_e)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// sound (cu_e, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NONE);
	qc::sound (Ent (cu_e), G->VR_ATT_DAGGER_, self->noise, 1.0f, G->cVR_OffHand);
	// if (time > self.cu_attack_finished)
s812537:
	if (G->time > self->cu_attack_finished)
	{
		// cu_activator = cu_e;
		G->cu_activator = Ent (cu_e);
		// cu_SUB_UseTargets();
		qc::cu_SUB_UseTargets ();
		// self.cu_attack_finished = time + 0.5;
		self.set (&qfields::cu_attack_finished, G->time + 0.5f);
	}
	// cu_e.cu_customflags = cu_e.cu_customflags | cu_CFL_PLUNGE;
	Ent (cu_e).set (&qfields::cu_customflags,
	                (float)((int)E (cu_e)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// cu_e.weaponmodel = cu_string_null;
	Ent (cu_e).set (&qfields::weaponmodel, G->cu_string_null);
	// cu_fall = spawn();
	cu_fall = bi::spawn ().ofs ();
	// cu_fall.classname = "trigger_void";
	Ent (cu_fall).set (&qfields::classname, qstr::trigger_void);
	// cu_fall.deathtype = self.deathtype;
	Ent (cu_fall).set (&qfields::deathtype, self->deathtype);
	// cu_fall.nextthink = time + 0.05;
	Ent (cu_fall).set (&qfields::nextthink, G->time + 0.0500000007f);
	// cu_fall.think = cu_void_fallthink;
	Ent (cu_fall).set (&qfields::think, G->cu_void_fallthink);
	// cu_fall.enemy = cu_e;
	Ent (cu_fall).set (&qfields::enemy, Ent (cu_e));
	// cu_fall.owner = self.owner;
	Ent (cu_fall).set (&qfields::owner, self->owner);
	// cu_fall.height = self.height;
	Ent (cu_fall).set (&qfields::height, self->height);
	// cu_fall.oldorigin = cu_e.origin; // track player's descent
	Ent (cu_fall).set (&qfields::oldorigin, E (cu_e)->origin);
	// cu_fall.lip = cu_e.origin_z - self.height; // z at bottom
	t0 = QI (E (cu_e)->origin.z - self->height);
	Ent (cu_fall).set (&qfields::lip, QF (t0));
	// cu_fall.cu_pain_finished = time + self.wait;
	Ent (cu_fall).set (&qfields::cu_pain_finished, G->time + self->wait);
	// cu_fall.cu_fadecolor = self.cu_fadecolor;
	Ent (cu_fall).set (&qfields::fog_color, self->fog_color);
	// cu_noTint = ((cvar("gl_cshiftpercent") < cu_CSHIFT_CUTOFF) && cvar("gl_farclip") && !coop); // QVR: Copper's bug fixed as meant (QC reads `x = a && b` as `(x =
	t0 = QI (bi::cvar (qstr::gl_cshiftpercent) < G->VR_GREN_BOUNCE_);
	if (t0)
	{
		bi::cvar (qstr::gl_farclip);
	}
	G->cu_noTint = (QF (t0) && F (OFS_RETURN)) && (!G->coop);
	// }
}

// copper/cu_t_void.qc:425
Ent cu_void_find_teleport (Ent cu_me)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_find_teleport);
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_head, t0;
	// if (cu_me.target == cu_string_null &&
	t0 = QI (QCPP_SEQ (E (cu_me)->target, G->cu_string_null));
	if (t0)
	{
		// cu_me.cu_target2 == cu_string_null &&
		t1 = QI (QCPP_SEQ (E (cu_me)->cu_target2, G->cu_string_null));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		// cu_me.cu_target3 == cu_string_null &&
		t1 = QI (QCPP_SEQ (E (cu_me)->cu_target3, G->cu_string_null));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		// cu_me.cu_target4 == cu_string_null)
		t1 = QI (QCPP_SEQ (E (cu_me)->cu_target4, G->cu_string_null));
	}
	if (QF (t0) && QF (t1))
	{
		// return world;
		return G->world;
	}
	// cu_head = world;
	cu_head = G->world.ofs ();
	// cu_head = find(cu_head, targetname, cu_me.target);
s812613:
	frame.loop ();
	cu_head = bi::find (Ent (cu_head), fld::targetname, E (cu_me)->target).ofs ();
	// if (!cu_head)
	if (!cu_head)
	{
		// break;
		// if (cu_head.classname == "info_teleport_destination" && !(cu_head.cu_customflags & cu_CFL_LOCKED))
	}
	else
	{
		t0 = QI (QCPP_SEQ (E (cu_head)->classname, qstr::info_teleport_destination));
		if (t0)
		{
			t1 = QI (!(float)((int)E (cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		if (!(QF (t0) && QF (t1)))
			goto s812613;
		// return cu_head;
		return Ent (cu_head);
		// cu_head = world;
	}
	cu_head = G->world.ofs ();
	// cu_head = find(cu_head, targetname, cu_me.cu_target2);
s812631:
	frame.loop ();
	cu_head = bi::find (Ent (cu_head), fld::targetname, E (cu_me)->cu_target2).ofs ();
	// if (!cu_head)
	if (!cu_head)
	{
		// break;
		// if (cu_head.classname == "info_teleport_destination" && !(cu_head.cu_customflags & cu_CFL_LOCKED))
	}
	else
	{
		t0 = QI (QCPP_SEQ (E (cu_head)->classname, qstr::info_teleport_destination));
		if (t0)
		{
			t1 = QI (!(float)((int)E (cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		if (!(QF (t0) && QF (t1)))
			goto s812631;
		// return cu_head;
		return Ent (cu_head);
		// cu_head = world;
	}
	cu_head = G->world.ofs ();
	// cu_head = find(cu_head, targetname, cu_me.cu_target3);
s812649:
	frame.loop ();
	cu_head = bi::find (Ent (cu_head), fld::targetname, E (cu_me)->cu_target3).ofs ();
	// if (!cu_head)
	if (!cu_head)
	{
		// break;
		// if (cu_head.classname == "info_teleport_destination" && !(cu_head.cu_customflags & cu_CFL_LOCKED))
	}
	else
	{
		t0 = QI (QCPP_SEQ (E (cu_head)->classname, qstr::info_teleport_destination));
		if (t0)
		{
			t1 = QI (!(float)((int)E (cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		if (!(QF (t0) && QF (t1)))
			goto s812649;
		// return cu_head;
		return Ent (cu_head);
		// cu_head = world;
	}
	cu_head = G->world.ofs ();
	// cu_head = find(cu_head, targetname, cu_me.cu_target4);
	do
	{
		frame.loop ();
		cu_head = bi::find (Ent (cu_head), fld::targetname, E (cu_me)->cu_target4).ofs ();
		// if (!cu_head)
		if (!cu_head)
		{
			// return world;
			return G->world;
		}
		// if (cu_head.classname == "info_teleport_destination" && !(cu_head.cu_customflags & cu_CFL_LOCKED))
		t0 = QI (QCPP_SEQ (E (cu_head)->classname, qstr::info_teleport_destination));
		if (t0)
		{
			t1 = QI (!(float)((int)E (cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
	} while (!(QF (t0) && QF (t1)));
	// return cu_head;
	return Ent (cu_head);
}

// copper/cu_t_void.qc:474
void cu_void_lock (Ent self, float cu_unlock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_void_lock);
	float t0;
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// self.solid = cu_SOLID_TRIGGER;
		self.set (&qfields::solid, G->TRUE_);
		// self.enemy.touch = cu_void_trigger_touch;
		self->enemy.set (&qfields::touch, G->cu_void_trigger_touch);
		// self.cu_buddy.modelindex = self.modelindex;
		self->cu_buddy.set (&qfields::modelindex, self->modelindex);
		// self.flags = cu_not(self.flags, cu_CFL_LOCKED);
		self.set (&qfields::flags, qc::cu_not (self->flags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		// self.enemy.flags = cu_not(self.enemy.flags, cu_CFL_LOCKED);
		t0 = self->enemy.bits ();
		F (OFS_RETURN) = qc::cu_not (E (self->enemy)->flags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		Ent (QI (t0)).set (&qfields::flags, F (OFS_RETURN));
		// self.cu_buddy.flags = cu_not(self.cu_buddy.flags, cu_CFL_LOCKED);
		t0 = self->cu_buddy.bits ();
		F (OFS_RETURN) = qc::cu_not (E (self->cu_buddy)->flags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		Ent (QI (t0)).set (&qfields::flags, F (OFS_RETURN));
		// }
		return;
	}
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.enemy.touch = cu_SUB_Null;
	self->enemy.set (&qfields::touch, G->cu_SUB_Null);
	// self.cu_buddy.modelindex = 0;
	self->cu_buddy.set (&qfields::modelindex, 0.0f);
	// self.flags |= cu_CFL_LOCKED;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self.enemy.flags |= cu_CFL_LOCKED;
	t0 = self->enemy.bits ();
	Ent (QI (t0)).set (&qfields::flags, (float)((int)E (QI (t0))->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self.cu_buddy.flags |= cu_CFL_LOCKED;
	t0 = self->cu_buddy.bits ();
	Ent (QI (t0)).set (&qfields::flags, (float)((int)E (QI (t0))->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// }
}

/*cu:QUAKED func_void (.5 .2 0) ?
for holes into which one should not fall

Texture this with black (or sky?) and cover the bottom of the pit with it.  Automatically offsets its own visual model upward, to hide pesky heads and scrag corpses underneath.  Also automatically spawns a start-of-plunge trigger of the same size "height" units above itself that plays a yell sound and fades out the view of clients as they start to fall in.

The player's view will have faded completely by the time they touch the bottom, so we hold them in stasis for a little while longer there before splatting them, to imply the pit is deeper than it really is. The player can therefore feel like they fall for a long time before crash landing in darkness without you having to build a pit that deep.

Keyvalues
"delay" how long the player should 'fall' before the splat, default 3
"height" how high above the func_void the plunge trigger should spawn. do not make this high enough that players will touch it without falling in or they'll hear random screaming noises as they walk around and that'll be strange. default 128
"lip" distance to raise the visual model, default 32
"fadecolor" color to fade the screen to while falling, default black
"noise"/"noise2" override fall and splat sounds

Fires all "target"s/"killtarget"s when a client touches the plunge trigger (ie the yell, not the splat).
If the func_void's first target is an info_teleport_destination, it will hurt the player for "dmg" damage and teleport him to the destination. If "dmg" is enough to kill the player when he falls in, it continues with the fade and splat as normal.
*/
// copper/cu_t_void.qc:540
void cu_func_void (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_void);
	float t0;
	glm::vec3 cu_offset;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.noise == cu_string_null) self.noise = "player/q3fall.wav";
	if (QCPP_SEQ (self->noise, G->cu_string_null))
	{
		self.set (&qfields::noise, qstr::player_q3fall_wav);
	}
	// if (self.noise2 == cu_string_null) self.noise2 = "player/splat1.wav";
	if (QCPP_SEQ (self->noise2, G->cu_string_null))
	{
		self.set (&qfields::noise2, qstr::player_splat1_wav);
	}
	// cu_precache_sound3(self.noise);
	qc::cu_precache_sound3 (self->noise);
	// cu_precache_sound3(self.noise2);
	qc::cu_precache_sound3 (self->noise2);
	// self.solid = cu_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = cu_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// self.touch = cu_void_func_touch;
	self.set (&qfields::touch, G->cu_void_func_touch);
	// self.lip = cu_zeroconvertdefault(self.lip, 32);
	self.set (&qfields::lip, qc::cu_zeroconvertdefault (self->lip, 32.0f));
	// cu_offset = cu_VEC_UP * self.lip;
	cu_offset = G->cu_VEC_UP * self->lip;
	// self.cu_buddy = spawn();
	self.set (&qfields::cu_buddy, bi::spawn ());
	// self.cu_buddy.solid = cu_SOLID_NOT;
	self->cu_buddy.set (&qfields::solid, 0.0f);
	// self.cu_buddy.movetype = cu_MOVETYPE_NONE;
	self->cu_buddy.set (&qfields::movetype, 0.0f);
	// setorigin(self.cu_buddy, cu_offset);
	bi::setorigin (self->cu_buddy, cu_offset);
	// setmodel (self.cu_buddy, self.model);
	bi::setmodel (self->cu_buddy, self->model);
	// self.cu_buddy.modelindex = self.modelindex;
	self->cu_buddy.set (&qfields::modelindex, self->modelindex);
	// self.cu_buddy.classname = "void_ghost";
	self->cu_buddy.set (&qfields::classname, qstr::void_ghost);
	// self.cu_buddy.owner = self;
	self->cu_buddy.set (&qfields::owner, self);
	// self.model = cu_string_null;
	self.set (&qfields::model, G->cu_string_null);
	// if (!self.height) self.height = 128; // height above func to spawn plunge trigger
	if (!QI (self->height))
	{
		self.set (&qfields::height, 128.0f);
	}
	// self.delay = cu_zeroconvertdefault(self.delay,3); // time to spend "falling" after touching plunge trigger
	self.set (&qfields::delay, qc::cu_zeroconvertdefault (self->delay, 3.0f));
	// self.dmg = cu_zeroconvertdefault(self.dmg, 60);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 60.0f));
	// self.enemy = spawn();
	self.set (&qfields::enemy, bi::spawn ());
	// self.enemy.classname = "void_plunge_trigger";
	self->enemy.set (&qfields::classname, qstr::void_plunge_trigger);
	// self.enemy.movetype = cu_MOVETYPE_NONE;
	self->enemy.set (&qfields::movetype, 0.0f);
	// self.enemy.solid = cu_SOLID_TRIGGER;
	self->enemy.set (&qfields::solid, G->TRUE_);
	// self.enemy.owner = self;
	self->enemy.set (&qfields::owner, self);
	// self.enemy.touch = cu_void_trigger_touch;
	self->enemy.set (&qfields::touch, G->cu_void_trigger_touch);
	// self.enemy.height = self.height + 32;
	self->enemy.set (&qfields::height, self->height + 32.0f);
	// self.enemy.wait = self.delay; // if trigger has 'delay' field it adds a delay to its own usetargets
	self->enemy.set (&qfields::wait, self->delay);
	// self.enemy.deathtype = self.deathtype;
	self->enemy.set (&qfields::deathtype, self->deathtype);
	// self.enemy.cu_fadecolor = self.cu_fadecolor;
	self->enemy.set (&qfields::fog_color, self->fog_color);
	// self.enemy.noise = self.noise;
	self->enemy.set (&qfields::noise, self->noise);
	// self.enemy.noise2 = self.noise2;
	self->enemy.set (&qfields::noise2, self->noise2);
	// cu_SUB_CopyTargets(self.enemy);
	qc::cu_SUB_CopyTargets (self, self->enemy);
	// self.enemy.targetname = self.targetname;
	self->enemy.set (&qfields::targetname, self->targetname);
	// cu_offset = cu_VEC_UP * self.height;
	cu_offset = G->cu_VEC_UP * self->height;
	// setsize (self.enemy, self.mins + cu_offset - '0 0 32', self.maxs + cu_offset + '0 0 32');
	bi::setsize (self->enemy,
	             (self->mins + cu_offset) - glm::vec3 (0.0f, 0.0f, 32.0f),
	             (self->maxs + cu_offset) + glm::vec3 (0.0f, 0.0f, 32.0f));
	// self.cu_lock = cu_void_lock;
	self.set (&qfields::cu_lock, G->cu_void_lock);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_TintScreen ()
{
	float* const qg = qcvm->globals;
	qc::cu_TintScreen (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_TintScreenColor ()
{
	float* const qg = qcvm->globals;
	qc::cu_TintScreenColor (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void cu_void_unplunge ()
{
	float* const qg = qcvm->globals;
	qc::cu_void_unplunge (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_void_salvation ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_void_salvation (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void cu_void_func_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_void_func_touch ();
	QCPP_DONEG ();
}
void cu_void_fall_hitbottom ()
{
	float* const qg = qcvm->globals;
	qc::cu_void_fall_hitbottom ();
	QCPP_DONEG ();
}
void cu_void_fall_unplunge ()
{
	float* const qg = qcvm->globals;
	qc::cu_void_fall_unplunge ();
	QCPP_DONEG ();
}
void cu_void_fallthink ()
{
	float* const qg = qcvm->globals;
	qc::cu_void_fallthink ();
	QCPP_DONEG ();
}
void cu_player_void_monitor_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_void_monitor_think (game::self ());
	QCPP_DONEG ();
}
void cu_player_spawn_void_monitor ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_spawn_void_monitor (game::self ());
	QCPP_DONEG ();
}
void cu_void_trigger_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_void_trigger_touch ();
	QCPP_DONEG ();
}
void cu_void_find_teleport ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_void_find_teleport (Ent (I (OFS_PARM0))).ofs ();
}
void cu_void_lock ()
{
	float* const qg = qcvm->globals;
	qc::cu_void_lock (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_func_void ()
{
	float* const qg = qcvm->globals;
	qc::cu_func_void (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
