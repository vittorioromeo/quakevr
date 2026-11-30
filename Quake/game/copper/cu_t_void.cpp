// cu_t_void.cpp -- the game code of QuakeC's copper/cu_t_void.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_t.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_tint = 4313;
constexpr int cu_tint_color = 4314;
constexpr int cu_fog_density2 = 4320;
constexpr int fog_color = 1965;
constexpr int cu_fog_color2 = 4317;
constexpr int cu_fog_sky2 = 4322;
constexpr int cu_customflags = 4335;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int model = 29;
constexpr int velocity = 16;
constexpr int weaponmodel = 51;
constexpr int armorvalue = 82;
constexpr int flags = 76;
constexpr int items = 58;
constexpr int cu_invincible_finished = 4297;
constexpr int cu_invincible_time = 4295;
constexpr int nextthink = 46;
constexpr int cu_pain_finished = 4291;
constexpr int think = 44;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int cu_attack_finished = 4290;
constexpr int deathtype = 495;
constexpr int enemy = 75;
constexpr int height = 536;
constexpr int oldorigin = 13;
constexpr int lip = 528;
constexpr int targetname = 91;
constexpr int touch = 42;
constexpr int modelindex = 0;
constexpr int noise = 101;
constexpr int noise2 = 103;
constexpr int cu_buddy = 4340;
constexpr int delay = 512;
constexpr int dmg = 518;
constexpr int wait = 511;
constexpr int cu_lock = 4348;
} // namespace fld
namespace qb
{
constexpr int ftos = 23;
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int cvar = 38;
constexpr int find = 17;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_t_void.qc:39
void cu_TintScreen (int cu_who, float cu_amt)
{
	QCPP_ENTERF(22697, 2);
	// if (cu_noTint)
	if (G->cu_noTint != 0.0f)
	{
		// cu_who.cu_tint = cu_amt;
		QSETF(cu_who, fld::cu_tint, 812048, cu_amt);
		// cu_who.cu_tint_color = '0 0 0';
		QSETV3(cu_who, fld::cu_tint_color, 812050, glm::vec3(0.0f, 0.0f, 0.0f));
		// }
		QCPP_LEAVE(); return;
	}
	// stuffcmd(cu_who, "\nv_cshift 0 0 0 ");
	qc::stuffcmd(cu_who, QSTR(76023, "\nv_cshift 0 0 0 "));
	// stuffcmd(cu_who, ftos(cu_amt));
	QBUILTIN(qb::ftos, cu_amt);
	qc::stuffcmd(cu_who, QI(F(OFS_RETURN)));
	// stuffcmd(cu_who, "\n");
	qc::stuffcmd(cu_who, QSTR(53510, "\n"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:61
void cu_TintScreenColor (int cu_who, float cu_amt, glm::vec3 cu_color)
{
	QCPP_ENTERF(22698, 6);
	float t0;
	// if (cu_color_x <= 1 && cu_color_y <= 1 && cu_color_z <= 1)
	t0 = (cu_color.x <= 1.0f) && (cu_color.y <= 1.0f);
	if (t0 && (cu_color.z <= 1.0f))
	{
		// cu_color *= 255;
		cu_color = cu_color * 255.0f;
	}
	// cu_color_x = ceil(cu_color_x);
	cu_color.x = qbi::ceil(cu_color.x);
	// cu_color_y = ceil(cu_color_y);
	cu_color.y = qbi::ceil(cu_color.y);
	// cu_color_z = ceil(cu_color_z);
	cu_color.z = qbi::ceil(cu_color.z);
	// if (cu_noTint)
	if (G->cu_noTint != 0.0f)
	{
		// cu_who.cu_tint = cu_amt;
		QSETF(cu_who, fld::cu_tint, 812083, cu_amt);
		// cu_who.cu_tint_color = cu_color;
		QSETV3(cu_who, fld::cu_tint_color, 812085, cu_color);
		// }
		QCPP_LEAVE(); return;
	}
	// stuffcmd(cu_who, "\nv_cshift ");
	qc::stuffcmd(cu_who, QSTR(76024, "\nv_cshift "));
	// stuffcmd(cu_who, ftos(cu_color_x));
	QBUILTIN(qb::ftos, cu_color.x);
	qc::stuffcmd(cu_who, QI(F(OFS_RETURN)));
	// stuffcmd(cu_who, " ");
	qc::stuffcmd(cu_who, QSTR(53739, " "));
	// stuffcmd(cu_who, ftos(cu_color_y));
	QBUILTIN(qb::ftos, cu_color.y);
	qc::stuffcmd(cu_who, QI(F(OFS_RETURN)));
	// stuffcmd(cu_who, " ");
	qc::stuffcmd(cu_who, QSTR(53739, " "));
	// stuffcmd(cu_who, ftos(cu_color_z));
	QBUILTIN(qb::ftos, cu_color.z);
	qc::stuffcmd(cu_who, QI(F(OFS_RETURN)));
	// stuffcmd(cu_who, " ");
	qc::stuffcmd(cu_who, QSTR(53739, " "));
	// stuffcmd(cu_who, ftos(cu_amt));
	QBUILTIN(qb::ftos, cu_amt);
	qc::stuffcmd(cu_who, QI(F(OFS_RETURN)));
	// stuffcmd(cu_who, "\n");
	qc::stuffcmd(cu_who, QSTR(53510, "\n"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:97
void cu_TintScreenFog (int cu_who, float cu_amt, glm::vec3 cu_color)
{
	QCPP_ENTERF(22699, 2);
	float cu_s, cu_d, cu_dx, t0;
	glm::vec3 cu_c;
	// if (!cu_who.cu_fog_density2)
	if (!QI(E(cu_who)->cu_fog_density2))
	{
		// if (!cu_who.fog_density)
		if (!QI(E(cu_who)->fog_density))
		{
			// cu_who.cu_fog_density2 = -1;
			QSETF(cu_who, fld::cu_fog_density2, 812128, -1.0f);
			// cu_who.fog_color = cu_color;
			QSETV3(cu_who, fld::fog_color, 812130, cu_color);
			// cu_who.cu_fog_color2 = cu_color;
			QSETV3(cu_who, fld::cu_fog_color2, 812132, cu_color);
			// else
			// cu_who.cu_fog_color2 = cu_who.fog_color;
		}
		else
		{
			QSETV3(cu_who, fld::cu_fog_color2, 812136, E(cu_who)->fog_color);
			// cu_who.cu_fog_density2 = cu_who.fog_density;
			QSETF(cu_who, fld::cu_fog_density2, 812139, E(cu_who)->fog_density);
			// cu_who.cu_fog_sky2 = cu_who.cu_fog_sky;
			QSETF(cu_who, fld::cu_fog_sky2, 812142, E(cu_who)->cu_fog_sky);
			// if (cu_color_x > 1 || cu_color_y > 1 || cu_color_z > 1)
		}
	}
	t0 = (cu_color.x > 1.0f) || (cu_color.y > 1.0f);
	if (t0 || (cu_color.z > 1.0f))
	{
		// cu_color /= 255;
		cu_color = cu_color * 0.00392156886f;
	}
	// cu_c = cu_lerpVector(cu_who.cu_fog_color2, cu_color, cu_amt);
	cu_c = qc::cu_lerpVector(E(cu_who)->cu_fog_color2, cu_color, cu_amt);
	// cu_s = cu_lerp(cu_who.cu_fog_sky2, 1, cu_amt);
	cu_s = qc::cu_lerp(E(cu_who)->cu_fog_sky2, 1.0f, cu_amt);
	// cu_d = cu_sqrt(cu_sqrt(cu_who.cu_fog_density2)); // un-steepen the existing value so we can map it linearly
	cu_d = qc::cu_sqrt(qc::cu_sqrt(E(cu_who)->cu_fog_density2));
	// cu_d = cu_lerp(cu_d, 1, cu_amt);
	cu_d = qc::cu_lerp(cu_d, 1.0f, cu_amt);
	// cu_d = cu_d * cu_d * cu_d * cu_d; // the re-steepening
	cu_d = ((cu_d * cu_d) * cu_d) * cu_d;
	// if (cu_d > 0.5)
	if (cu_d > 0.5f)
	{
		// cu_dx = (cu_d-0.5) * 2;
		cu_dx = (cu_d + -0.5f) * 2.0f;
		// cu_d += cu_dx*cu_dx*20;
		cu_d = cu_d + ((cu_dx * cu_dx) * 20.0f);
	}
	// cu_noTint = 0; // hack
	G->cu_noTint = 0.0f;
	// cu_fog_set(cu_who, cu_d, cu_c, cu_s);
	qc::cu_fog_set(cu_who, cu_d, cu_c, cu_s);
	// cu_noTint = 1;
	G->cu_noTint = 1.0f;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:149
void cu_void_unplunge (int cu_e)
{
	QCPP_ENTERF(22700, 12);
	float t0;
	// cu_e.cu_customflags &~= cu_CFL_PLUNGE;
	t0 = E(cu_e)->cu_customflags;
	t0 = t0 - (float)((int)t0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(cu_e, fld::cu_customflags, 812192, t0);
	// cu_e.takedamage = cu_DAMAGE_AIM;
	QSETF(cu_e, fld::takedamage, 812194, G->VR_ATT_DAGGER_);
	// cu_e.solid = cu_SOLID_SLIDEBOX;
	QSETF(cu_e, fld::solid, 812196, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (cu_e.movetype != cu_MOVETYPE_NOCLIP)
	if (E(cu_e)->movetype != G->FL_CLIENT_)
	{
		// cu_e.movetype = cu_MOVETYPE_WALK;
		QSETF(cu_e, fld::movetype, 812201, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// cu_e.model = "progs/player.mdl";
	QSETI(cu_e, fld::model, 812203, QSTR(55482, "progs/player.mdl"));
	// cu_SUB_CallAsSelf(cu_W_ResetWeaponState, cu_e); // restore weaponmodel
	qc::cu_SUB_CallAsSelf(G->cu_W_ResetWeaponState, cu_e);
	// cu_TintScreen(cu_e,0);
	qc::cu_TintScreen(cu_e, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:167
float cu_void_salvation (int cu_me, int cu_o)
{
	QCPP_ENTERF(22701, 2);
	float t0;
	int cu_spot;
	// entity cu_spot = cu_void_find_teleport(cu_me);
	cu_spot = qc::cu_void_find_teleport(cu_me);
	// if (!cu_spot)
	if (!cu_spot)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if ( cu_DamageCanKill(cu_o, cu_me.dmg) )
	t0 = qc::cu_DamageCanKill(cu_o, E(cu_me)->dmg) != 0.0f;
	if (QI(t0))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// cu_void_unplunge(cu_o);
	qc::cu_void_unplunge(cu_o);
	// cu_o.velocity = '0 0 0';
	QSETV3(cu_o, fld::velocity, 812225, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (cu_me.dmg > 0)
	if (E(cu_me)->dmg > 0.0f)
	{
		// cu_T_Damage(cu_o, cu_me, cu_me, cu_me.dmg, cu_DMGTYPE_FALLING);
		qc::cu_T_Damage(cu_o, cu_me, cu_me, E(cu_me)->dmg, G->VR_HANDGUARD_MAIN_);
		// cu_teleport(cu_o, cu_spot, cu_TRUE, cu_TRUE);
		qc::cu_teleport(cu_o, cu_spot, G->TRUE_, G->TRUE_);
		// sound (cu_o, cu_CHAN_VOICE, "player/land2.wav", 1, cu_ATTN_NORM);
		qc::sound(cu_o, G->VR_ATT_DAGGER_, QSTR(56591, "player/land2.wav"), 1.0f, G->TRUE_);
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_teleport(cu_o, cu_spot, cu_TRUE, cu_TRUE);
	qc::cu_teleport(cu_o, cu_spot, G->TRUE_, G->TRUE_);
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_t_void.qc:197
void cu_void_func_touch ()
{
	QCPP_ENTERF(22702, 3);
	float t0;
	// if ( other.solid == cu_SOLID_BSP || other.solid == cu_SOLID_TRIGGER )
	if (E(G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E(G->other)->solid == G->TRUE_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if ( cu_CheckValidTouch() ) // a living player not in noclip
	t0 = qc::cu_CheckValidTouch() != 0.0f;
	if (QI(t0))
	{
		// cu_TintScreenColor(other, 255, self.cu_fadecolor);
		qc::cu_TintScreenColor(G->other, 255.0f, E(G->self)->fog_color);
		// other.velocity = '0 0 0';
		QSETV3(G->other, fld::velocity, 812269, glm::vec3(0.0f, 0.0f, 0.0f));
		// other.solid = cu_SOLID_NOT;
		QSETF(G->other, fld::solid, 812271, 0.0f);
		// other.movetype = cu_MOVETYPE_NONE;
		QSETF(G->other, fld::movetype, 812273, 0.0f);
		// other.weaponmodel = cu_string_null;
		QSETI(G->other, fld::weaponmodel, 812275, G->cu_string_null);
		// other.model = cu_string_null;
		QSETI(G->other, fld::model, 812277, G->cu_string_null);
		// if (!(other.cu_customflags & cu_CFL_PLUNGE))
		if (!QI((float)((int)E(G->other)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
		{
			// other.armorvalue = 0;
			QSETF(G->other, fld::armorvalue, 812282, 0.0f);
			// if (!cu_void_salvation(self, other))  // maybe save him anyway?
			t0 = qc::cu_void_salvation(G->self, G->other);
			if (!QI(t0))
			{
				// cu_T_Damage(other, self, self, 5000, cu_DMGTYPE_FALLING); // or just blast him now and forget about it
				qc::cu_T_Damage(G->other, G->self, G->self, 5000.0f, G->VR_HANDGUARD_MAIN_);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// other.takedamage = cu_DAMAGE_NO;
		QSETF(G->other, fld::takedamage, 812296, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (other.classname != "player") // not a living player who IS in noclip
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// if (other.takedamage)
		if (E(G->other)->takedamage != 0.0f)
		{
			// other.cu_customflags |= cu_CFL_PLUNGE; // set this so Killed() doesn't throw gibs
			QSETF(G->other, fld::cu_customflags, 812307, (float)((int)E(G->other)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// if (other.enemy.classname == "player")
			if (QCPP_SEQ(E(E(G->other)->enemy)->classname, QSTR(53483, "player")))
			{
				// cu_Killed(other,other.enemy, cu_DMGTYPE_FALLING);
				qc::cu_Killed(G->other, QI(QF(E(G->other)->enemy)), G->VR_HANDGUARD_MAIN_);
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (other.cu_oldenemy.classname == "player")
			if (QCPP_SEQ(E(E(G->other)->cu_oldenemy)->classname, QSTR(53483, "player")))
			{
				// cu_Killed(other,other.cu_oldenemy, cu_DMGTYPE_FALLING);
				qc::cu_Killed(G->other, QI(QF(E(G->other)->cu_oldenemy)), G->VR_HANDGUARD_MAIN_);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_SUB_CallAsSelf(cu_SUB_Remove,other);
		qc::cu_SUB_CallAsSelf(G->cu_SUB_Remove, G->other);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:255
void cu_void_fall_hitbottom ()
{
	QCPP_ENTERF(22703, 6);
	int t0, t1;
	// self.enemy.takedamage = cu_DAMAGE_YES; // need this first for salvation damage check
	QSETF(E(G->self)->enemy, fld::takedamage, 812332, G->TRUE_);
	// if (cu_void_salvation(self.owner, self.enemy))
	t0 = QI(qc::cu_void_salvation(QI(QF(E(G->self)->owner)), QI(QF(E(G->self)->enemy))) != 0.0f);
	if (t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.enemy.cu_customflags = cu_not(self.enemy.cu_customflags, cu_CFL_UNDYING);
	t0 = E(G->self)->enemy;
	F(OFS_RETURN) = qc::cu_not(E(E(G->self)->enemy)->cu_customflags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	QSETF(t0, fld::cu_customflags, 812345, F(OFS_RETURN));
	// self.enemy.flags = cu_not(self.enemy.flags, cu_FL_GODMODE);
	t0 = E(G->self)->enemy;
	F(OFS_RETURN) = qc::cu_not(E(E(G->self)->enemy)->flags, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(t0, fld::flags, 812352, F(OFS_RETURN));
	// if (cu_has_invuln(self.enemy))
	t0 = QI(qc::cu_has_invuln(QI(QF(E(G->self)->enemy))) != 0.0f);
	if (t0)
	{
		// self.enemy.items = self.enemy.items - (self.enemy.items & cu_IT_INVULNERABILITY);
		t1 = QI(E(E(G->self)->enemy)->items - (float)((int)E(E(G->self)->enemy)->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
		QSETF(E(G->self)->enemy, fld::items, 812365, QF(t1));
		// self.enemy.cu_invincible_finished = 0;
		QSETF(E(G->self)->enemy, fld::cu_invincible_finished, 812368, 0.0f);
		// self.enemy.cu_invincible_time = 0;
		QSETF(E(G->self)->enemy, fld::cu_invincible_time, 812371, 0.0f);
	}
	// self.enemy.armorvalue = 0;
	QSETF(E(G->self)->enemy, fld::armorvalue, 812374, 0.0f);
	// cu_T_Damage(self.enemy, self.owner, self.owner, 5000, cu_DMGTYPE_FALLING);
	qc::cu_T_Damage(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->owner)), QI(QF(E(G->self)->owner)), 5000.0f, G->VR_HANDGUARD_MAIN_);
	// cu_SUB_RemoveSoon();
	qc::cu_SUB_RemoveSoon();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:279
void cu_void_fall_unplunge ()
{
	QCPP_ENTERF(22704, 2);
	// cu_void_unplunge(self.enemy);
	F(OFS_PARM0) = QF(E(G->self)->enemy);
	QCPP_CALL(812385, 1, qct::cu_void_unplunge);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:288
void cu_void_fallthink ()
{
	QCPP_ENTERF(22705, 5);
	float cu_plummet, t1;
	int t0;
	// if ( self.enemy.origin_z > self.oldorigin_z  // player rose back up out of the pit, mostly convenience for noclipping around
	t1 = E(G->self)->oldorigin.z;
	t0 = QI(E(E(G->self)->enemy)->origin.z > t1);
	// || self.owner.flags & cu_CFL_LOCKED )   // player fell into a void as it was LOCKed :(
	if (!t0)
	{
		t1 = (float)((int)E(E(G->self)->owner)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (QF(t0) || t1)
	{
		// cu_void_fall_unplunge();
		qc::cu_void_fall_unplunge();
		// cu_SUB_RemoveSoon();
		qc::cu_SUB_RemoveSoon();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.cu_customflags & cu_CFL_LIMBO)
	if ((float)((int)E(E(G->self)->enemy)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 812406, G->time + 0.100000001f);
		// self.cu_pain_finished += 0.1; // don't instagib the player while waiting for the salvation spot to clear
		QSETF(G->self, fld::cu_pain_finished, 812410, E(G->self)->cu_pain_finished + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if ( self.enemy.movetype == cu_MOVETYPE_NONE ) // has touched the func
	if (E(E(G->self)->enemy)->movetype == G->cVR_OffHand)
	{
		// if (self.cu_pain_finished <= time)
		if (E(G->self)->cu_pain_finished <= G->time)
		{
			// cu_void_fall_hitbottom();
			qc::cu_void_fall_hitbottom();
			// return;
			QCPP_LEAVE(); return;
		}
		// self.think = cu_void_fall_hitbottom;
		QSETI(G->self, fld::think, 812422, G->cu_void_fall_hitbottom);
		// self.nextthink = self.cu_pain_finished;
		QSETF(G->self, fld::nextthink, 812425, E(G->self)->cu_pain_finished);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_plummet = (self.enemy.origin_z - self.lip) / self.height;
	t0 = QI(E(E(G->self)->enemy)->origin.z - E(G->self)->lip);
	cu_plummet = QF(t0) / E(G->self)->height;
	// cu_plummet = 1 - cu_plummet * cu_plummet; // exponential falloff seems to look more linear, since the player accelerates exponentially
	cu_plummet = 1.0f - (cu_plummet * cu_plummet);
	// cu_plummet = cu_min( ceil( cu_plummet * 255 ), 255);
	cu_plummet = qc::cu_min(qbi::ceil(cu_plummet * 255.0f), 255.0f);
	// cu_TintScreenColor(self.enemy, cu_plummet, self.cu_fadecolor);
	qc::cu_TintScreenColor(QI(QF(E(G->self)->enemy)), cu_plummet, E(G->self)->fog_color);
	// self.nextthink = time + 0.0333;
	QSETF(G->self, fld::nextthink, 812447, G->time + 0.0333000012f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:331
void cu_player_void_monitor_think ()
{
	QCPP_ENTERF(22706, 5);
	float t1;
	int t0;
	glm::vec3 v0;
	// if (self.owner.flags & cu_FL_ONGROUND || self.owner.deadflag == cu_DEAD_NO )
	t0 = QI((float)((int)E(E(G->self)->owner)->flags & (int)G->FL_ONGROUND_));
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = E(E(G->self)->owner)->deadflag == G->cVR_OffHand;
	}
	if (QF(t0) || t1)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// setorigin (self, self.owner.origin + self.owner.view_ofs);
	v0 = E(E(G->self)->owner)->origin;
	QBUILTIN(qb::setorigin, G->self, v0 + E(E(G->self)->owner)->view_ofs);
	// self.velocity = self.owner.velocity;
	v0 = E(E(G->self)->owner)->velocity;
	QSETV3(G->self, fld::velocity, 812473, v0);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 812476, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:351
void cu_player_spawn_void_monitor ()
{
	QCPP_ENTERF(22707, 1);
	int cu_vmon;
	// entity cu_vmon = spawn();
	cu_vmon = QBUILTINI(qb::spawn);
	// cu_vmon.owner = self;
	QSETI(cu_vmon, fld::owner, 812481, G->self);
	// cu_vmon.classname = "player_voidmonitor";
	QSETI(cu_vmon, fld::classname, 812483, QSTR(76026, "player_voidmonitor"));
	// cu_vmon.movetype = cu_MOVETYPE_TOSS;
	QSETF(cu_vmon, fld::movetype, 812485, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// cu_vmon.solid = cu_SOLID_BBOX;
	QSETF(cu_vmon, fld::solid, 812487, G->VR_ATT_DAGGER_);
	// setsize (cu_vmon, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
	QBUILTIN(qb::setsize, cu_vmon, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (cu_vmon, self.origin + self.view_ofs);
	QBUILTIN(qb::setorigin, cu_vmon, E(G->self)->origin + E(G->self)->view_ofs);
	// cu_vmon.velocity = self.velocity;
	QSETV3(cu_vmon, fld::velocity, 812500, E(G->self)->velocity);
	// cu_vmon.think = cu_player_void_monitor_think;
	QSETI(cu_vmon, fld::think, 812502, G->cu_player_void_monitor_think);
	// cu_vmon.nextthink = time;
	QSETF(cu_vmon, fld::nextthink, 812504, G->time);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:372
void cu_void_trigger_touch ()
{
	QCPP_ENTERF(22708, 3);
	int cu_e, cu_fall, t0;
	// if (other.classname == "player_voidmonitor")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(76026, "player_voidmonitor")))
	{
		// cu_e = other.owner;
		cu_e = E(G->other)->owner;
		// other.think = cu_SUB_Remove;
		QSETI(G->other, fld::think, 812511, G->cu_SUB_Remove);
		// cu_e.movetype = cu_MOVETYPE_TOSS; // so gib head doesn't bounce 'out' of the fog
		QSETF(cu_e, fld::movetype, 812513, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// if (cu_e.cu_customflags & cu_CFL_PLUNGE) return;
		if (!((float)((int)E(cu_e)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)) goto s812537;
		QCPP_LEAVE(); return;
	}
	// if (!cu_CheckValidTouch()) return;
	t0 = QI(qc::cu_CheckValidTouch());
	if (!t0)
	{
		QCPP_LEAVE(); return;
	}
	// cu_e = other;
	cu_e = G->other;
	// if (cu_e.cu_customflags & cu_CFL_PLUNGE) return; // don't touch the trigger a bunch of times on the way down
	if ((float)((int)E(cu_e)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// sound (cu_e, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NONE);
	qc::sound(cu_e, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->cVR_OffHand);
	// if (time > self.cu_attack_finished)
s812537:
	if (G->time > E(G->self)->cu_attack_finished)
	{
		// cu_activator = cu_e;
		G->cu_activator = cu_e;
		// cu_SUB_UseTargets();
		qc::cu_SUB_UseTargets();
		// self.cu_attack_finished = time + 0.5;
		QSETF(G->self, fld::cu_attack_finished, 812543, G->time + 0.5f);
	}
	// cu_e.cu_customflags = cu_e.cu_customflags | cu_CFL_PLUNGE;
	QSETF(cu_e, fld::cu_customflags, 812547, (float)((int)E(cu_e)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// cu_e.weaponmodel = cu_string_null;
	QSETI(cu_e, fld::weaponmodel, 812549, G->cu_string_null);
	// cu_fall = spawn();
	cu_fall = QBUILTINI(qb::spawn);
	// cu_fall.classname = "trigger_void";
	QSETI(cu_fall, fld::classname, 812553, QSTR(75903, "trigger_void"));
	// cu_fall.deathtype = self.deathtype;
	QSETI(cu_fall, fld::deathtype, 812556, E(G->self)->deathtype);
	// cu_fall.nextthink = time + 0.05;
	QSETF(cu_fall, fld::nextthink, 812559, G->time + 0.0500000007f);
	// cu_fall.think = cu_void_fallthink;
	QSETI(cu_fall, fld::think, 812561, G->cu_void_fallthink);
	// cu_fall.enemy = cu_e;
	QSETI(cu_fall, fld::enemy, 812563, cu_e);
	// cu_fall.owner = self.owner;
	QSETI(cu_fall, fld::owner, 812566, E(G->self)->owner);
	// cu_fall.height = self.height;
	QSETF(cu_fall, fld::height, 812569, E(G->self)->height);
	// cu_fall.oldorigin = cu_e.origin; // track player's descent
	QSETV3(cu_fall, fld::oldorigin, 812572, E(cu_e)->origin);
	// cu_fall.lip = cu_e.origin_z - self.height; // z at bottom
	t0 = QI(E(cu_e)->origin.z - E(G->self)->height);
	QSETF(cu_fall, fld::lip, 812577, QF(t0));
	// cu_fall.cu_pain_finished = time + self.wait;
	QSETF(cu_fall, fld::cu_pain_finished, 812581, G->time + E(G->self)->wait);
	// cu_fall.cu_fadecolor = self.cu_fadecolor;
	QSETV3(cu_fall, fld::fog_color, 812584, E(G->self)->fog_color);
	// cu_noTint = ((cvar("gl_cshiftpercent") < cu_CSHIFT_CUTOFF) && cvar("gl_farclip") && !coop); // QVR: Copper's bug fixed as meant (QC reads `x = a && b` as `(x = 
	QBUILTIN(qb::cvar, QSTR(76027, "gl_cshiftpercent"));
	t0 = QI(F(OFS_RETURN) < G->VR_GREN_BOUNCE_);
	if (t0)
	{
		QBUILTIN(qb::cvar, QSTR(76028, "gl_farclip"));
	}
	G->cu_noTint = (QF(t0) && F(OFS_RETURN)) && (!G->coop);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_t_void.qc:425
int cu_void_find_teleport (int cu_me)
{
	QCPP_ENTERF(22709, 3);
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_head, t0;
	// if (cu_me.target == cu_string_null &&
	t0 = QI(QCPP_SEQ(E(cu_me)->target, G->cu_string_null));
	if (t0)
	{
		// cu_me.cu_target2 == cu_string_null &&
		t1 = QI(QCPP_SEQ(E(cu_me)->cu_target2, G->cu_string_null));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		// cu_me.cu_target3 == cu_string_null &&
		t1 = QI(QCPP_SEQ(E(cu_me)->cu_target3, G->cu_string_null));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		// cu_me.cu_target4 == cu_string_null)
		t1 = QI(QCPP_SEQ(E(cu_me)->cu_target4, G->cu_string_null));
	}
	if (QF(t0) && QF(t1))
	{
		// return world;
		return QRET(G->world);
	}
	// cu_head = world;
	cu_head = G->world;
	// cu_head = find(cu_head, targetname, cu_me.target);
s812613:
	QCPP_LOOP(4);
	cu_head = QBUILTINI(qb::find, cu_head, fld::targetname, QF(E(cu_me)->target));
	// if (!cu_head)
	if (!cu_head)
	{
		// break;
		// if (cu_head.classname == "info_teleport_destination" && !(cu_head.cu_customflags & cu_CFL_LOCKED))
	}
	else
	{
		t0 = QI(QCPP_SEQ(E(cu_head)->classname, QSTR(59625, "info_teleport_destination")));
		if (t0)
		{
			t1 = QI(!(float)((int)E(cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		if (!(QF(t0) && QF(t1))) goto s812613;
		// return cu_head;
		return QRET(cu_head);
		// cu_head = world;
	}
	cu_head = G->world;
	// cu_head = find(cu_head, targetname, cu_me.cu_target2);
s812631:
	QCPP_LOOP(4);
	cu_head = QBUILTINI(qb::find, cu_head, fld::targetname, QF(E(cu_me)->cu_target2));
	// if (!cu_head)
	if (!cu_head)
	{
		// break;
		// if (cu_head.classname == "info_teleport_destination" && !(cu_head.cu_customflags & cu_CFL_LOCKED))
	}
	else
	{
		t0 = QI(QCPP_SEQ(E(cu_head)->classname, QSTR(59625, "info_teleport_destination")));
		if (t0)
		{
			t1 = QI(!(float)((int)E(cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		if (!(QF(t0) && QF(t1))) goto s812631;
		// return cu_head;
		return QRET(cu_head);
		// cu_head = world;
	}
	cu_head = G->world;
	// cu_head = find(cu_head, targetname, cu_me.cu_target3);
s812649:
	QCPP_LOOP(4);
	cu_head = QBUILTINI(qb::find, cu_head, fld::targetname, QF(E(cu_me)->cu_target3));
	// if (!cu_head)
	if (!cu_head)
	{
		// break;
		// if (cu_head.classname == "info_teleport_destination" && !(cu_head.cu_customflags & cu_CFL_LOCKED))
	}
	else
	{
		t0 = QI(QCPP_SEQ(E(cu_head)->classname, QSTR(59625, "info_teleport_destination")));
		if (t0)
		{
			t1 = QI(!(float)((int)E(cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		if (!(QF(t0) && QF(t1))) goto s812649;
		// return cu_head;
		return QRET(cu_head);
		// cu_head = world;
	}
	cu_head = G->world;
	// cu_head = find(cu_head, targetname, cu_me.cu_target4);
s812667:
	QCPP_LOOP(4);
	cu_head = QBUILTINI(qb::find, cu_head, fld::targetname, QF(E(cu_me)->cu_target4));
	// if (!cu_head)
	if (!cu_head)
	{
		// return world;
		return QRET(G->world);
	}
	// if (cu_head.classname == "info_teleport_destination" && !(cu_head.cu_customflags & cu_CFL_LOCKED))
	t0 = QI(QCPP_SEQ(E(cu_head)->classname, QSTR(59625, "info_teleport_destination")));
	if (t0)
	{
		t1 = QI(!(float)((int)E(cu_head)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	if (!(QF(t0) && QF(t1))) goto s812667;
	// return cu_head;
	return QRET(cu_head);
}

// copper/cu_t_void.qc:474
void cu_void_lock (float cu_unlock)
{
	QCPP_ENTERF(22710, 2);
	float t0;
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// self.solid = cu_SOLID_TRIGGER;
		QSETF(G->self, fld::solid, 812687, G->TRUE_);
		// self.enemy.touch = cu_void_trigger_touch;
		QSETI(E(G->self)->enemy, fld::touch, 812690, G->cu_void_trigger_touch);
		// self.cu_buddy.modelindex = self.modelindex;
		QSETF(E(G->self)->cu_buddy, fld::modelindex, 812694, E(G->self)->modelindex);
		// self.flags = cu_not(self.flags, cu_CFL_LOCKED);
		F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		QSETF(G->self, fld::flags, 812699, F(OFS_RETURN));
		// self.enemy.flags = cu_not(self.enemy.flags, cu_CFL_LOCKED);
		t0 = QF(E(G->self)->enemy);
		F(OFS_RETURN) = qc::cu_not(E(E(G->self)->enemy)->flags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		QSETF(QI(t0), fld::flags, 812706, F(OFS_RETURN));
		// self.cu_buddy.flags = cu_not(self.cu_buddy.flags, cu_CFL_LOCKED);
		t0 = QF(E(G->self)->cu_buddy);
		F(OFS_RETURN) = qc::cu_not(E(E(G->self)->cu_buddy)->flags, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		QSETF(QI(t0), fld::flags, 812713, F(OFS_RETURN));
		// }
		QCPP_LEAVE(); return;
	}
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 812716, 0.0f);
	// self.enemy.touch = cu_SUB_Null;
	QSETI(E(G->self)->enemy, fld::touch, 812719, G->cu_SUB_Null);
	// self.cu_buddy.modelindex = 0;
	QSETF(E(G->self)->cu_buddy, fld::modelindex, 812722, 0.0f);
	// self.flags |= cu_CFL_LOCKED;
	QSETF(G->self, fld::flags, 812726, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self.enemy.flags |= cu_CFL_LOCKED;
	t0 = QF(E(G->self)->enemy);
	QSETF(QI(t0), fld::flags, 812731, (float)((int)E(QI(t0))->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self.cu_buddy.flags |= cu_CFL_LOCKED;
	t0 = QF(E(G->self)->cu_buddy);
	QSETF(QI(t0), fld::flags, 812736, (float)((int)E(QI(t0))->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// }
	QCPP_LEAVE(); return;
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
void cu_func_void ()
{
	QCPP_ENTERF(22711, 1);
	float t0;
	glm::vec3 cu_offset;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise == cu_string_null) self.noise = "player/q3fall.wav";
	if (QCPP_SEQ(E(G->self)->noise, G->cu_string_null))
	{
		QSETI(G->self, fld::noise, 812746, QSTR(76029, "player/q3fall.wav"));
	}
	// if (self.noise2 == cu_string_null) self.noise2 = "player/splat1.wav";
	if (QCPP_SEQ(E(G->self)->noise2, G->cu_string_null))
	{
		QSETI(G->self, fld::noise2, 812751, QSTR(76030, "player/splat1.wav"));
	}
	// cu_precache_sound3(self.noise);
	qc::cu_precache_sound3(QI(QF(E(G->self)->noise)));
	// cu_precache_sound3(self.noise2);
	qc::cu_precache_sound3(QI(QF(E(G->self)->noise2)));
	// self.solid = cu_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 812757, G->TRUE_);
	// self.movetype = cu_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 812759, 0.0f);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.touch = cu_void_func_touch;
	QSETI(G->self, fld::touch, 812764, G->cu_void_func_touch);
	// self.lip = cu_zeroconvertdefault(self.lip, 32);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->lip, 32.0f);
	QSETF(G->self, fld::lip, 812769, F(OFS_RETURN));
	// cu_offset = cu_VEC_UP * self.lip;
	cu_offset = G->cu_VEC_UP * E(G->self)->lip;
	// self.cu_buddy = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::cu_buddy, 812774, I(OFS_RETURN));
	// self.cu_buddy.solid = cu_SOLID_NOT;
	QSETF(E(G->self)->cu_buddy, fld::solid, 812777, 0.0f);
	// self.cu_buddy.movetype = cu_MOVETYPE_NONE;
	QSETF(E(G->self)->cu_buddy, fld::movetype, 812780, 0.0f);
	// setorigin(self.cu_buddy, cu_offset);
	QBUILTIN(qb::setorigin, QF(E(G->self)->cu_buddy), cu_offset);
	// setmodel (self.cu_buddy, self.model);
	QBUILTIN(qb::setmodel, QF(E(G->self)->cu_buddy), QF(E(G->self)->model));
	// self.cu_buddy.modelindex = self.modelindex;
	QSETF(E(G->self)->cu_buddy, fld::modelindex, 812790, E(G->self)->modelindex);
	// self.cu_buddy.classname = "void_ghost";
	QSETI(E(G->self)->cu_buddy, fld::classname, 812793, QSTR(76031, "void_ghost"));
	// self.cu_buddy.owner = self;
	QSETI(E(G->self)->cu_buddy, fld::owner, 812796, G->self);
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 812798, G->cu_string_null);
	// if (!self.height) self.height = 128; // height above func to spawn plunge trigger
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 812802, 128.0f);
	}
	// self.delay = cu_zeroconvertdefault(self.delay,3); // time to spend "falling" after touching plunge trigger
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->delay, 3.0f);
	QSETF(G->self, fld::delay, 812807, F(OFS_RETURN));
	// self.dmg = cu_zeroconvertdefault(self.dmg, 60);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 60.0f);
	QSETF(G->self, fld::dmg, 812812, F(OFS_RETURN));
	// self.enemy = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::enemy, 812815, I(OFS_RETURN));
	// self.enemy.classname = "void_plunge_trigger";
	QSETI(E(G->self)->enemy, fld::classname, 812818, QSTR(76032, "void_plunge_trigger"));
	// self.enemy.movetype = cu_MOVETYPE_NONE;
	QSETF(E(G->self)->enemy, fld::movetype, 812821, 0.0f);
	// self.enemy.solid = cu_SOLID_TRIGGER;
	QSETF(E(G->self)->enemy, fld::solid, 812824, G->TRUE_);
	// self.enemy.owner = self;
	QSETI(E(G->self)->enemy, fld::owner, 812827, G->self);
	// self.enemy.touch = cu_void_trigger_touch;
	QSETI(E(G->self)->enemy, fld::touch, 812830, G->cu_void_trigger_touch);
	// self.enemy.height = self.height + 32;
	QSETF(E(G->self)->enemy, fld::height, 812835, E(G->self)->height + 32.0f);
	// self.enemy.wait = self.delay; // if trigger has 'delay' field it adds a delay to its own usetargets
	QSETF(E(G->self)->enemy, fld::wait, 812839, E(G->self)->delay);
	// self.enemy.deathtype = self.deathtype;
	QSETI(E(G->self)->enemy, fld::deathtype, 812843, E(G->self)->deathtype);
	// self.enemy.cu_fadecolor = self.cu_fadecolor;
	QSETV3(E(G->self)->enemy, fld::fog_color, 812847, E(G->self)->fog_color);
	// self.enemy.noise = self.noise;
	QSETI(E(G->self)->enemy, fld::noise, 812851, E(G->self)->noise);
	// self.enemy.noise2 = self.noise2;
	QSETI(E(G->self)->enemy, fld::noise2, 812855, E(G->self)->noise2);
	// cu_SUB_CopyTargets(self.enemy);
	qc::cu_SUB_CopyTargets(QI(QF(E(G->self)->enemy)));
	// self.enemy.targetname = self.targetname;
	QSETI(E(G->self)->enemy, fld::targetname, 812861, E(G->self)->targetname);
	// cu_offset = cu_VEC_UP * self.height;
	cu_offset = G->cu_VEC_UP * E(G->self)->height;
	// setsize (self.enemy, self.mins + cu_offset - '0 0 32', self.maxs + cu_offset + '0 0 32');
	QBUILTIN(qb::setsize, QF(E(G->self)->enemy), (E(G->self)->mins + cu_offset) - glm::vec3(0.0f, 0.0f, 32.0f), (E(G->self)->maxs + cu_offset) + glm::vec3(0.0f, 0.0f, 32.0f));
	// self.cu_lock = cu_void_lock;
	QSETI(G->self, fld::cu_lock, 812875, G->cu_void_lock);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_TintScreen ()
{
	float *const qg = qcvm->globals;
	qc::cu_TintScreen (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_TintScreenColor ()
{
	float *const qg = qcvm->globals;
	qc::cu_TintScreenColor (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void cu_TintScreenFog ()
{
	float *const qg = qcvm->globals;
	qc::cu_TintScreenFog (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void cu_void_unplunge ()
{
	float *const qg = qcvm->globals;
	qc::cu_void_unplunge (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_void_salvation ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_void_salvation (I(OFS_PARM0), I(OFS_PARM1));
}
void cu_void_func_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_void_func_touch ();
	QCPP_DONEG();
}
void cu_void_fall_hitbottom ()
{
	float *const qg = qcvm->globals;
	qc::cu_void_fall_hitbottom ();
	QCPP_DONEG();
}
void cu_void_fall_unplunge ()
{
	float *const qg = qcvm->globals;
	qc::cu_void_fall_unplunge ();
	QCPP_DONEG();
}
void cu_void_fallthink ()
{
	float *const qg = qcvm->globals;
	qc::cu_void_fallthink ();
	QCPP_DONEG();
}
void cu_player_void_monitor_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_player_void_monitor_think ();
	QCPP_DONEG();
}
void cu_player_spawn_void_monitor ()
{
	float *const qg = qcvm->globals;
	qc::cu_player_spawn_void_monitor ();
	QCPP_DONEG();
}
void cu_void_trigger_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_void_trigger_touch ();
	QCPP_DONEG();
}
void cu_void_find_teleport ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_void_find_teleport (I(OFS_PARM0));
}
void cu_void_lock ()
{
	float *const qg = qcvm->globals;
	qc::cu_void_lock (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_func_void ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_void ();
	QCPP_DONEG();
}
} // namespace qct
