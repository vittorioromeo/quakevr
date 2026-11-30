// buttons.cpp -- the game code of QuakeC's buttons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/rogue.h"
#include "decls/rogue_dragon.h"
#include "decls/rogue_morph.h"
#include "decls/rogue_mummy.h"
#include "decls/rogue_s.h"
#include "decls/rogue_wrath.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/buttons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int state = 529;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int frame = 30;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int strlen = 60;
constexpr int substring = 62;
constexpr int precache_model = 19;
constexpr int haptic = 71;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int particle2 = 67;
constexpr int bprint = 21;
constexpr int localcmd = 39;
constexpr int nextent = 41;
constexpr int heldbox = 146;
constexpr int remove = 14;
constexpr int strcat = 9630;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int vectoangles = 44;
constexpr int str2chr = 63;
constexpr int worldtext_hmake = 244;
constexpr int worldtext_hsettext = 245;
constexpr int worldtext_hsetpos = 248;
constexpr int worldtext_hsetangles = 249;
constexpr int worldtext_hsethalign = 259;
constexpr int worldtext_hsetscale = 260;
constexpr int drawnbounds = 202;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int fileexists = 301;
constexpr int spawn = 13;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PrecacheOwnModel = 2243;
constexpr int VRButtonPressHaptic = 2244;
constexpr int button_done = 2246;
constexpr int button_return = 2247;
constexpr int button_blocked = 2248;
constexpr int button_campaign_unavailable = 2249;
constexpr int button_campaign_unavailable_text = 2250;
constexpr int button_fire = 2251;
constexpr int button_use = 2252;
constexpr int button_touch = 2253;
constexpr int button_handtouch = 2254;
constexpr int button_wpntouch = 2255;
constexpr int VR_Buttons_List = 2256;
constexpr int VR_Seg_Slab = 2257;
constexpr int VR_SegmentMeetsBox = 2258;
constexpr int VR_Button_Pressable = 2259;
constexpr int VR_Button_PressBy = 2260;
constexpr int VR_Buttons_PropFrame = 2261;
constexpr int VR_Buttons_WeaponFrame = 2262;
constexpr int VR_Button_Thrown = 2263;
constexpr int VR_Button_PressedBy = 2264;
constexpr int button_touch_any = 2265;
constexpr int button_killed = 2266;
constexpr int func_button = 2267;
constexpr int func_particle_emitter_think = 2268;
constexpr int func_particle_emitter = 2269;
constexpr int func_worldtext_banner_think = 2270;
constexpr int VR_WorldTextUtil_GetPageStringCharStartIdx = 2271;
constexpr int VR_WorldTextUtil_SetPageStringCharStartIdx = 2272;
constexpr int VR_WorldTextUtil_InitializePages = 2273;
constexpr int func_worldtext_banner = 2274;
constexpr int func_weapon_dispenser_use = 2275;
constexpr int func_weapon_dispenser = 2276;
constexpr int VR_WeaponGrabbable_Lowest = 2277;
constexpr int VR_WeaponGrabbable_Clear = 2278;
constexpr int VR_WeaponGrabbable_Make = 2279;
constexpr int func_weapon_grabbable = 2280;
constexpr int VR_WeaponClass_Spawn = 2281;
constexpr int weapon_axe = 2282;
constexpr int weapon_knight_sword = 2283;
constexpr int weapon_hknight_sword = 2284;
constexpr int weapon_dagger = 2285;
constexpr int weapon_spear = 2286;
constexpr int weapon_chainsaw = 2287;
constexpr int weapon_gruntgun = 2288;
constexpr int weapon_enfrifle = 2289;
constexpr int VR_EnemyDispenser_Model = 2290;
constexpr int VR_EnemyDispenser_Spawn = 2291;
constexpr int func_enemy_dispenser_use = 2292;
constexpr int func_enemy_dispenser = 2293;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// buttons.qc:8
void VR_PrecacheOwnModel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PrecacheOwnModel, 2);
	const Ent self = game::self ();
	// if(strlen(self.model) > 0 && substring(self.model, 0, 1) != "*")
	if (QBUILTINF(qb::strlen, self->model.bits ()) > 0.0f && QCPP_SNE(QBUILTINI(qb::substring, self->model.bits (), 0.0f, 1.0f), QSTR(55122, "*")))
	{
		// precache_model(self.model);
		QBUILTIN(qb::precache_model, self->model.bits ());
	}
	// };
}

// buttons.qc:16
void VRButtonPressHaptic (int entPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRButtonPressHaptic, 2);
	float t0;
	int oldSelf;
	// if(!entPlayer.ishuman)
	if (!QI(E(entPlayer)->ishuman))
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = entPlayer;
	G->self = Ent (entPlayer);
	// if(VRIsTouchingHandFake(entPlayer))
	t0 = qc::VRIsTouchingHandFake(entPlayer) != 0.0f;
	if (QI(t0))
	{
		// haptic(0, 0.0, 0.3, 75, 1.0);
		QBUILTIN(qb::haptic, 0.0f, 0.0f, 0.300000012f, 75.0f, 1.0f);
		// haptic(1, 0.0, 0.3, 75, 1.0);
		QBUILTIN(qb::haptic, 1.0f, 0.0f, 0.300000012f, 75.0f, 1.0f);
		// else
		// haptic(VRGetTouchingHand(entPlayer), 0.0, 0.3, 75, 1.0);
	}
	else
	{
		QBUILTIN(qb::haptic, qc::VRGetTouchingHand(entPlayer), 0.0f, 0.300000012f, 75.0f, 1.0f);
		// self = oldSelf;
	}
	G->self = Ent (oldSelf);
	// }
}

// buttons.qc:38
void button_wait ()
{
	QCPP_ENTERF(2245, 11);
	int t0;
	// self.state = STATE_TOP;
	QSETF(G->self, fld::state, 176482, 0.0f);
	// self.nextthink = self.ltime + self.wait;
	t0 = QI(E(G->self)->ltime + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 176487, QF(t0));
	// self.think = button_return;
	QSETI(G->self, fld::think, 176489, G->button_return);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.frame = 1;            // use alternate textures
	QSETF(G->self, fld::frame, 176493, 1.0f);
	// if(cvar_hget(cvarh_vr_debug_wallbuttons))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_debug_wallbuttons) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("button: %s in, frame %.0f, by %s\n", self.model, self.frame, self.enemy.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56402, "button: %s in, frame %.0f, by %s\n"), E(G->self)->model.bits (), E(G->self)->frame, E(E(G->self)->enemy)->classname.bits ()));
	}
	// };
	QCPP_LEAVE(); return;
}

// buttons.qc:52
void button_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_done, 3);
	const Ent self = game::self ();
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// };
}

// buttons.qc:57
void button_return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_return, 23);
	const Ent self = game::self ();
	glm::vec3 porg;
	// porg_x = self.absmin_x + ((self.absmax_x - self.absmin_x) / 2);
	porg.x = self->absmin.x + ((self->absmax.x - self->absmin.x) / 2.0f);
	// porg_y = self.absmin_y + ((self.absmax_y - self.absmin_y) / 2);
	porg.y = self->absmin.y + ((self->absmax.y - self->absmin.y) / 2.0f);
	// porg_z = self.absmin_z + ((self.absmax_z - self.absmin_z) / 2);
	porg.z = self->absmin.z + ((self->absmax.z - self->absmin.z) / 2.0f);
	// particle2(porg, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 64);
	QBUILTIN(qb::particle2, porg, glm::vec3(0.0f, 0.0f, 0.0f), G->AID_LAVA_NAILS_, 64.0f);
	// self.state = STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SUB_CalcMove (self.pos1, self.speed, button_done);
	qc::SUB_CalcMove(self->pos1, self->speed, G->button_done.num ());
	// self.frame = 0;            // use normal textures
	self.set (&qfields::frame, 0.0f);
	// if(self.health)
	if (self->health != 0.0f)
	{
		// self.takedamage = DAMAGE_YES;    // can be shot again
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// };
}

// buttons.qc:76
void button_blocked ()
{
	const FnFrame frame (fnum::button_blocked, 1);
	// };
}

// buttons.qc:87
float button_campaign_unavailable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_campaign_unavailable, 3);
	const Ent self = game::self ();
	float t0;
	int prefix;
	// if(self.buttonEffect != 3) return FALSE;
	if (self->buttonEffect != 3.0f)
	{
		return 0.0f;
	}
	// string prefix = substring(self.targetname, 0, 28);
	prefix = QBUILTINI(qb::substring, self->targetname.bits (), 0.0f, 28.0f);
	// if(prefix == "vr_activestartpaknameidx 1; ") return !VR_Pack_Hipnotic();
	if (QCPP_SEQ(prefix, QSTR(56403, "vr_activestartpaknameidx 1; ")))
	{
		t0 = !qc::VR_Pack_Hipnotic();
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 2; ") return !VR_Pack_Rogue();
	if (QCPP_SEQ(prefix, QSTR(56404, "vr_activestartpaknameidx 2; ")))
	{
		t0 = !qc::VR_Pack_Rogue();
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 3; ") return cvar_hget(cvarh_vr_dopa_status) != 1;
	if (QCPP_SEQ(prefix, QSTR(56405, "vr_activestartpaknameidx 3; ")))
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_dopa_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 4; ") return cvar_hget(cvarh_vr_mg1_status) != 1;
	if (QCPP_SEQ(prefix, QSTR(56406, "vr_activestartpaknameidx 4; ")))
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_mg1_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 5; ") return cvar_hget(cvarh_vr_mg3_status) != 1;
	if (QCPP_SEQ(prefix, QSTR(56407, "vr_activestartpaknameidx 5; ")))
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_mg3_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 6; ") return cvar_hget(cvarh_vr_ad_status) != 1;
	if (QCPP_SEQ(prefix, QSTR(56408, "vr_activestartpaknameidx 6; ")))
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_ad_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 7; ") return cvar_hget(cvarh_vr_dwell_status) != 1;
	if (QCPP_SEQ(prefix, QSTR(56409, "vr_activestartpaknameidx 7; ")))
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_dwell_status) != 1.0f;
		return t0;
	}
	// if(prefix == "vr_activestartpaknameidx 8; ") return cvar_hget(cvarh_vr_quoth_status) != 1;
	if (QCPP_SEQ(prefix, QSTR(56410, "vr_activestartpaknameidx 8; ")))
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_quoth_status) != 1.0f;
		return t0;
	}
	// return FALSE;
	return 0.0f;
}

// buttons.qc:103
int button_campaign_unavailable_text ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_campaign_unavailable_text, 4);
	const Ent self = game::self ();
	int prefix;
	// string prefix = substring(self.targetname, 0, 28);
	prefix = QBUILTINI(qb::substring, self->targetname.bits (), 0.0f, 28.0f);
	// if(prefix == "vr_activestartpaknameidx 6; ") return "Arcane Dimensions is not installed.\nOfficial Campaigns says what it needs.";
	if (QCPP_SEQ(prefix, QSTR(56408, "vr_activestartpaknameidx 6; ")))
	{
		return QSTR(56411, "Arcane Dimensions is not installed.\nOfficial Campaigns says ...");
	}
	// if(prefix == "vr_activestartpaknameidx 7; ") return "Dwell is not installed.\nOfficial Campaigns says what it needs.";
	if (QCPP_SEQ(prefix, QSTR(56409, "vr_activestartpaknameidx 7; ")))
	{
		return QSTR(56412, "Dwell is not installed.\nOfficial Campaigns says what it need...");
	}
	// if(prefix == "vr_activestartpaknameidx 8; ") return "Quoth is not installed.\nOfficial Campaigns says what it needs.";
	if (QCPP_SEQ(prefix, QSTR(56410, "vr_activestartpaknameidx 8; ")))
	{
		return QSTR(56413, "Quoth is not installed.\nOfficial Campaigns says what it need...");
	}
	// return "Campaign unavailable. Restore its owned data; Quake is available.";
	return QSTR(56414, "Campaign unavailable. Restore its owned data; Quake is avail...");
}

// buttons.qc:112
void button_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_fire, 3);
	const Ent self = game::self ();
	float h, t0;
	int t1 = I(80712); // (read before written on a path: the VM's slot)
	int ternary;
	glm::vec3 hp, ternary_77504, v0;
	// if(self.buttonEffect == 3 && !(self.enemy.flags & FL_CLIENT))
	t0 = self->buttonEffect == 3.0f;
	if (QI(t0))
	{
		t1 = QI(!(float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_));
	}
	if (t0 && QF(t1))
	{
		// return;
		return;
	}
	// if(VR_AD_ButtonFire()) return; // AD support: preserve AD targets and states
	t0 = qc::VR_AD_ButtonFire() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(button_campaign_unavailable())
	t0 = qc::button_campaign_unavailable() != 0.0f;
	if (QI(t0))
	{
		// if(self.enemy.classname == "player")
		if (QCPP_SEQ(E(self->enemy)->classname, QSTR(53483, "player")))
		{
			// centerprint(self.enemy, button_campaign_unavailable_text());
			I(OFS_RETURN) = qc::button_campaign_unavailable_text();
			qc::centerprint(QI(self->enemy.bits ()), QI(F(OFS_RETURN)));
		}
		// return;
		return;
	}
	// if(self.state == STATE_UP || self.state == STATE_TOP || self.state == STATE_DISABLED)
	t0 = self->state == G->VR_ATT_DAGGER_;
	if (!QI(t0))
	{
		t1 = QI(self->state == G->cVR_OffHand);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(self->state == G->AID_LAVA_NAILS_);
	}
	if (t0 || QF(t1))
	{
		// return;
		return;
	}
	// if(MG1_Campaign() && self.classname == "mge2m2_electrode_button") {
	t0 = qc::MG1_Campaign();
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SEQ(self->classname, QSTR(56415, "mge2m2_electrode_button")));
	}
	if (t0 && QF(t1))
	{
		// if(self.MG1_electrode_pressed) return;
		if (self->MG1_electrode_pressed != 0.0f)
		{
			return;
		}
		// MG1_ElectrodePressed();
		qc::MG1_ElectrodePressed();
	}
	// if(cvar_hget(cvarh_vr_debug_wallbuttons))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_wallbuttons) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("button: %s (target \"%s\") pressed by %s: %s\n", self.model, self.target, self.enemy.classname,
		t0 = self->enemy.bits ();
		// vr_button_how != NULLSTR ? vr_button_how : "used or shot"));
		if (QI(QCPP_SNE(G->vr_button_how, I(616))))
		{
			ternary = G->vr_button_how.id ();
		}
		else
		{
			ternary = QSTR(56417, "used or shot");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56416, "button: %s (target \"%s\") pressed by %s: %s\n"), self->model.bits (), self->target.bits (), E(QI(t0))->classname.bits (), ternary));
		// if(self.enemy.classname == "player")
		if (QCPP_SEQ(E(self->enemy)->classname, QSTR(53483, "player")))
		{
			// float h = VRGetTouchingHand(self.enemy);
			h = qc::VRGetTouchingHand(QI(self->enemy.bits ()));
			// vector hp = h == cVR_OffHand ? self.enemy.offhandpos : self.enemy.handpos;
			if (h == G->cVR_OffHand)
			{
				ternary_77504 = E(self->enemy)->offhandpos;
			}
			else
			{
				ternary_77504 = E(self->enemy)->handpos;
			}
			hp = ternary_77504;
			// h, hp, vlen(hp - realorigin(self)), realorigin(self), vlen(hp - self.enemy.origin), self.enemy.origin,
			F(OFS_RETURN) = qbi::vlen(hp - qc::realorigin(G->self.ofs ()));
			t0 = F(OFS_RETURN);
			QSETV(OFS_RETURN, qc::realorigin(G->self.ofs ()));
			QSETV(OFS_PARM0, hp - E(self->enemy)->origin);
			v0 = QV(OFS_RETURN);
			QCPP_BUILTIN(176715, 1, 11); // vlen
			// time));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56418, "button:   hand %g at %v, %.0f from the button's middle %v, %..."), h, hp, t0, v0, F(OFS_RETURN), E(self->enemy)->origin, G->time));
		}
		// vr_button_how = NULLSTR;
	}
	G->vr_button_how = game::Str (QI(0.0f));
	// particle2(realorigin(self), '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 64);
	QSETV(OFS_PARM0, qc::realorigin(G->self.ofs ()));
	QSETV(OFS_PARM1, glm::vec3(0.0f, 0.0f, 0.0f));
	F(OFS_PARM2) = G->AID_LAVA_NAILS_;
	F(OFS_PARM3) = 64.0f;
	QCPP_BUILTIN(176735, 4, 67); // particle2
	// if(MG_WorldCampaign() && self.items) {
	t0 = qc::MG_WorldCampaign();
	if (t0 && self->items)
	{
		// sound(self, CHAN_ITEM, self.noise4, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(self->noise4.bits ()), 1.0f, G->TRUE_);
		// if(MGH_Active()) MGH_horde_key_spend(self.items);
		t0 = qc::MGH_Active() != 0.0f;
		if (QI(t0))
		{
			qc::MGH_horde_key_spend(self->items);
		}
		// if(!(self.spawnflags & 32)) self.items = 0;
		if (!QI((float)((int)self->spawnflags & (int)32.0f)))
		{
			self.set (&qfields::items, 0.0f);
		}
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	}
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// self.state = STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// SUB_CalcMove(self.pos2, self.speed, button_wait);
	qc::SUB_CalcMove(self->pos2, self->speed, G->button_wait.num ());
	// if(self.buttonEffect == 1) // Test
	if (self->buttonEffect == 1.0f)
	{
		// bprint("EFFECTS BUTTON!");
		QBUILTIN(qb::bprint, QSTR(56419, "EFFECTS BUTTON!"));
		// };
		return;
	}
	// else if(self.buttonEffect == 2) // Tutorial button
	if (self->buttonEffect == 2.0f)
	{
		// bprint("Congratulations! You have hands.\n");
		QBUILTIN(qb::bprint, QSTR(56420, "Congratulations! You have hands.\n"));
		// };
		return;
	}
	// else if(self.buttonEffect == 3) // Command button
	if (self->buttonEffect == 3.0f)
	{
		// localcmd(self.targetname);
		QBUILTIN(qb::localcmd, self->targetname.bits ());
	}
	// };
}

// buttons.qc:185
void button_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_use, 3);
	const Ent self = game::self ();
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// button_fire();
	qc::button_fire();
	// };
}

// buttons.qc:191
void button_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_touch, 1);
	const Ent self = game::self ();
	float t1 = F(80712); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_AD_ButtonTouch()) return; // AD support
	t0 = qc::VR_AD_ButtonTouch() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(self.state == STATE_UP || self.state == STATE_TOP || self.state == STATE_DISABLED)
	t0 = self->state == G->VR_ATT_DAGGER_;
	if (!QI(t0))
	{
		t1 = self->state == G->cVR_OffHand;
	}
	if ((t0 || t1) || self->state == G->AID_LAVA_NAILS_)
	{
		// vr_button_how = NULLSTR;
		G->vr_button_how = game::Str (QI(0.0f));
		// return;
		return;
	}
	// if(!MG_ButtonCanTouch(other)) return;
	t0 = qc::MG_ButtonCanTouch(G->other.ofs ());
	if (!QI(t0))
	{
		return;
	}
	// VRButtonPressHaptic(other);
	qc::VRButtonPressHaptic(G->other.ofs ());
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// button_fire();
	qc::button_fire();
	// };
}

// buttons.qc:219
void button_handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_handtouch, 3);
	int ternary, t0;
	// if(other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// vr_button_how = VRIsTouchingHandFake(other) ? "the body (hands not tracked)" :
		t0 = QI(qc::VRIsTouchingHandFake(G->other.ofs ()) != 0.0f);
		if (t0)
		{
			ternary = QSTR(56421, "the body (hands not tracked)");
			// sprintf("hand %g", VRGetTouchingHand(other));
		}
		else
		{
			F(OFS_RETURN) = qc::VRGetTouchingHand(G->other.ofs ());
			ternary = QBUILTINI(qb::sprintf, QSTR(54540, "hand %g"), F(OFS_RETURN));
		}
		G->vr_button_how = game::Str (ternary);
	}
	// button_touch();
	qc::button_touch();
	// };
}

// buttons.qc:229
void button_wpntouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_wpntouch, 3);
	// if(other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// vr_button_how = sprintf("the line from hand %g to its muzzle", VRGetTouchingHand(other));
		F(OFS_RETURN) = qc::VRGetTouchingHand(G->other.ofs ());
		G->vr_button_how = game::Str (QBUILTINI(qb::sprintf, QSTR(56422, "the line from hand %g to its muzzle"), F(OFS_RETURN)));
	}
	// button_touch();
	qc::button_touch();
	// };
}

// buttons.qc:246
void VR_Buttons_List ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buttons_List, 3);
	float t1 = F(80712); // (read before written on a path: the VM's slot)
	float t0, t2;
	int b;
	// vr_buttons = world;
	G->vr_buttons = G->world;
	// entity b = nextent(world);
	b = QBUILTINI(qb::nextent, G->world);
	// while(b != world)
	for (;;)
	{
		frame.loop (2);
		if (!(b != G->world.ofs ())) break;
		// if(b.classname != "func_button" && !(MG1_Campaign() && b.classname == "mge2m2_electrode_button")) { b = nextent(b); continue; }
		t0 = QCPP_SNE(E(b)->classname, QSTR(54047, "func_button"));
		if (QI(t0))
		{
			t1 = qc::MG1_Campaign();
			t2 = t1 != 0.0f;
			if (QI(t2))
			{
				t2 = QCPP_SEQ(E(b)->classname, QSTR(56415, "mge2m2_electrode_button"));
			}
			t1 = !(t1 && t2);
		}
		if (t0 && t1)
		{
			b = QBUILTINI(qb::nextent, b);
			continue;
		}
		// if(b.vr_wpntouch == button_wpntouch)
		if (E(b)->vr_wpntouch == G->button_wpntouch)
		{
			// b.vr_button_next = vr_buttons;
			Ent (b).set (&qfields::vr_button_next, G->vr_buttons);
			// vr_buttons = b;
			G->vr_buttons = Ent (b);
		}
		// b = nextent(b);
		b = QBUILTINI(qb::nextent, b);
	}
	// }
	// vr_buttons_listed = TRUE;
	G->vr_buttons_listed = G->TRUE_;
	// };
}

// buttons.qc:266
float VR_Seg_Slab (float xA, float xD, float xLo, float xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Seg_Slab, 2);
	float ta, tb, t0;
	// if(fabs(xD) < 0.001)
	t0 = qbi::fabs(xD) < 0.00100000005f;
	if (QI(t0))
	{
		// return xA >= xLo && xA <= xHi;
		return (xA >= xLo) && (xA <= xHi);
	}
	// float ta = (xLo - xA) / xD;
	ta = (xLo - xA) / xD;
	// float tb = (xHi - xA) / xD;
	tb = (xHi - xA) / xD;
	// vr_seg_t0 = max(vr_seg_t0, min(ta, tb));
	G->vr_seg_t0 = qbi::max_(G->vr_seg_t0, qbi::min_(ta, tb));
	// vr_seg_t1 = min(vr_seg_t1, max(ta, tb));
	G->vr_seg_t1 = qbi::min_(G->vr_seg_t1, qbi::max_(ta, tb));
	// return vr_seg_t0 <= vr_seg_t1;
	return G->vr_seg_t0 <= G->vr_seg_t1;
}

// buttons.qc:279
float VR_SegmentMeetsBox (glm::vec3 xA, glm::vec3 xB, float xR, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SegmentMeetsBox, 11);
	float t3;
	glm::vec3 d, r;
	// vector d = xB - xA;
	d = xB - xA;
	// vector r = '1 1 1' * xR;
	r = glm::vec3(1.0f, 1.0f, 1.0f) * xR;
	// xLo = xLo - r;
	xLo = xLo - r;
	// xHi = xHi + r;
	xHi = xHi + r;
	// vr_seg_t0 = 0;
	G->vr_seg_t0 = 0.0f;
	// vr_seg_t1 = 1;
	G->vr_seg_t1 = 1.0f;
	// if(!VR_Seg_Slab(xA_x, d_x, xLo_x, xHi_x))
	t3 = qc::VR_Seg_Slab(xA.x, d.x, xLo.x, xHi.x);
	if (!QI(t3))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Seg_Slab(xA_y, d_y, xLo_y, xHi_y))
	t3 = qc::VR_Seg_Slab(xA.y, d.y, xLo.y, xHi.y);
	if (!QI(t3))
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_Seg_Slab(xA_z, d_z, xLo_z, xHi_z);
	return qc::VR_Seg_Slab(xA.z, d.z, xLo.z, xHi.z);
}

// buttons.qc:299
float VR_Button_Pressable (int xButton)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Button_Pressable, 2);
	float t0;
	int t1 = I(80712); // (read before written on a path: the VM's slot)
	// if(!VR_AD_ButtonEnabled(xButton)) return FALSE; // AD support: an AD button its map has disabled (vr_ad_bridge.qc)
	t0 = qc::VR_AD_ButtonEnabled(xButton);
	if (!QI(t0))
	{
		return 0.0f;
	}
	// return xButton.solid == SOLID_BSP && xButton.vr_wpntouch == button_wpntouch && xButton.state != STATE_UP &&
	t0 = E(xButton)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = QI(E(xButton)->vr_wpntouch == G->button_wpntouch);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(xButton)->state != G->VR_ATT_DAGGER_);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// xButton.state != STATE_TOP && xButton.state != STATE_DISABLED;
		t1 = QI(E(xButton)->state != G->cVR_OffHand);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(xButton)->state != G->AID_LAVA_NAILS_);
	}
	return t0 && QF(t1);
}

// buttons.qc:307
void VR_Button_PressBy (int xPlayer, float xHand, int xButton)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Button_PressBy, 6);
	int oself, t0;
	// xPlayer.touchinghand = xHand; // the buzz's hand (VRButtonPressHaptic)
	Ent (xPlayer).set (&qfields::touchinghand, xHand);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = xButton;
	G->self = Ent (xButton);
	// if(!MG_ButtonCanTouch(xPlayer)) { self = oself; return; }
	t0 = QI(qc::MG_ButtonCanTouch(xPlayer));
	if (!t0)
	{
		G->self = Ent (oself);
		return;
	}
	// self.enemy = xPlayer;
	game::self ().set (&qfields::enemy, Ent (xPlayer));
	// VRButtonPressHaptic(xPlayer);
	qc::VRButtonPressHaptic(xPlayer);
	// button_fire();
	qc::button_fire();
	// self = oself;
	G->self = Ent (oself);
	// };
}

// buttons.qc:322
void VR_Buttons_PropFrame (int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buttons_PropFrame, 3);
	float t7 = F(80712); // (read before written on a path: the VM's slot)
	float reach, meets, overlaps, t0;
	int t8 = I(80715); // (read before written on a path: the VM's slot)
	int held, b, how;
	glm::vec3 lo, hi;
	// entity held = VR_Carry_Held(xPlayer, xHand);
	held = qc::VR_Carry_Held(xPlayer, xHand);
	// if(held == world || (xHand == cVR_OffHand && held == xPlayer.mainhand_held)) // (held in both: once)
	t0 = held == G->world.ofs ();
	if (!QI(t0))
	{
		t7 = xHand == G->cVR_OffHand;
		if (QI(t7))
		{
			t8 = QI(held == E(xPlayer)->mainhand_held.ofs ());
		}
		t7 = t7 && QF(t8);
	}
	if (t0 || t7)
	{
		// return;
		return;
	}
	// float reach = max(0, cvar_hget(cvarh_vr_button_prop_reach)) * 0.01 * VRMetersToUnits();
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_button_prop_reach)) * 0.00999999978f;
	reach = t0 * qc::VRMetersToUnits();
	// if(cvar_hget(cvarh_vr_debug_wallbuttons) >= 2)
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_wallbuttons) >= 2.0f;
	if (QI(t0))
	{
		// held.absmax, reach));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56423, "button: hand %g holds %s, box %v to %v, reach %.1f\n"), xHand, E(held)->classname.bits (), E(held)->absmin, E(held)->absmax, reach));
	}
	// for(b = vr_buttons; b != world; b = b.vr_button_next)
	b = G->vr_buttons.ofs ();
	for (;;)
	{
		frame.loop (2);
		if (!(b != G->world.ofs ())) break;
		// if(!VR_Button_Pressable(b))
		t0 = qc::VR_Button_Pressable(b);
		if (!QI(t0))
		{
			// continue;
			// vector lo = b.origin + b.mins;
		}
		else
		{
			lo = E(b)->origin + E(b)->mins;
			// vector hi = b.origin + b.maxs;
			hi = E(b)->origin + E(b)->maxs;
			// float meets = heldbox(held, lo, hi, reach);
			meets = QBUILTINF(qb::heldbox, held, lo, hi, reach);
			// string how = "shape";
			how = QSTR(56424, "shape");
			// if(meets < 0)
			if (meets < 0.0f)
			{
				// how = "box";
				how = QSTR(56425, "box");
				// float overlaps = (held.absmin_x <= hi_x + reach) && (held.absmax_x >= lo_x - reach) &&
				t7 = hi.x + reach;
				t0 = E(held)->absmin.x <= t7;
				if (QI(t0))
				{
					t7 = E(held)->absmax.x >= (lo.x - reach);
				}
				t0 = t0 && t7;
				if (QI(t0))
				{
					// (held.absmin_y <= hi_y + reach) && (held.absmax_y >= lo_y - reach) &&
					t7 = E(held)->absmin.y <= (hi.y + reach);
				}
				t0 = t0 && t7;
				if (QI(t0))
				{
					t7 = E(held)->absmax.y >= (lo.y - reach);
				}
				t0 = t0 && t7;
				if (QI(t0))
				{
					// (held.absmin_z <= hi_z + reach) && (held.absmax_z >= lo_z - reach);
					t7 = E(held)->absmin.z <= (hi.z + reach);
				}
				t0 = t0 && t7;
				if (QI(t0))
				{
					t7 = E(held)->absmax.z >= (lo.z - reach);
				}
				overlaps = t0 && t7;
				// meets = overlaps;
				meets = overlaps;
			}
			// if(meets > 0)
			if (meets > 0.0f)
			{
				// vr_button_how = sprintf("the %s held in hand %g (its %s)", held.classname, xHand, how);
				G->vr_button_how = game::Str (QBUILTINI(qb::sprintf, QSTR(56426, "the %s held in hand %g (its %s)"), E(held)->classname.bits (), xHand, how));
				// VR_Button_PressBy(xPlayer, xHand, b);
				qc::VR_Button_PressBy(xPlayer, xHand, b);
			}
			// }
		}
		b = E(b)->vr_button_next.ofs ();
	}
	// };
}

// buttons.qc:367
void VR_Buttons_WeaponFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Buttons_WeaponFrame, 1);
	const Ent self = game::self ();
	float t4 = F(80717); // (read before written on a path: the VM's slot)
	float props, reach, h, thing, t0;
	int p, b;
	glm::vec3 lineNear, lineFar, v0;
	// if(!vr_buttons_listed)
	if (!QI(G->vr_buttons_listed))
	{
		// VR_Buttons_List();
		qc::VR_Buttons_List();
	}
	// if(vr_buttons == world || !VRHandsTracked(self))
	t0 = G->vr_buttons == G->world;
	if (!QI(t0))
	{
		t4 = !(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	}
	if (t0 || t4)
	{
		// return;
		return;
	}
	// float props = cvar_hget(cvarh_vr_button_prop);
	props = qbi::cvar_hget(G->cvarh_vr_button_prop);
	// float reach = max(0, cvar_hget(cvarh_vr_button_weapon_reach)) * 0.01 * VRMetersToUnits();
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_button_weapon_reach)) * 0.00999999978f;
	reach = t0 * qc::VRMetersToUnits();
	// entity p = self;
	p = G->self.ofs ();
	// for(h = 0; h < 2; ++h)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// if(props)
		if (props != 0.0f)
		{
			// VR_Buttons_PropFrame(p, h);
			qc::VR_Buttons_PropFrame(p, h);
		}
		// float thing = VR_Melee_Thing(p, h);
		thing = qc::VR_Melee_Thing(p, h);
		// if(!VR_Melee_HoldsWeapon(thing) || !VR_Melee_Line(p, h, thing))
		t0 = !qc::VR_Melee_HoldsWeapon(thing);
		if (!QI(t0))
		{
			t4 = !qc::VR_Melee_Line(p, h, thing);
		}
		if (t0 || t4)
		{
			// continue;
			// vector lineNear = vr_mline_near;
		}
		else
		{
			lineNear = G->vr_mline_near;
			// vector lineFar = vr_mline_far;
			lineFar = G->vr_mline_far;
			// if(cvar_hget(cvarh_vr_debug_wallbuttons) >= 2)
			t0 = qbi::cvar_hget(G->cvarh_vr_debug_wallbuttons) >= 2.0f;
			if (QI(t0))
			{
				// dprint(sprintf("button: hand %g weapon line %v to %v, reach %.1f\n", h, lineNear, lineFar, reach));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56427, "button: hand %g weapon line %v to %v, reach %.1f\n"), h, lineNear, lineFar, reach));
			}
			// for(b = vr_buttons; b != world; b = b.vr_button_next)
			b = G->vr_buttons.ofs ();
			for (;;)
			{
				frame.loop (2);
				if (!(b != G->world.ofs ())) break;
				// if(!VR_Button_Pressable(b) ||
				t0 = !qc::VR_Button_Pressable(b);
				if (!QI(t0))
				{
					// !VR_SegmentMeetsBox(lineNear, lineFar, reach, b.origin + b.mins, b.origin + b.maxs))
					v0 = E(b)->origin + E(b)->mins;
					t4 = !qc::VR_SegmentMeetsBox(lineNear, lineFar, reach, v0, E(b)->origin + E(b)->maxs);
				}
				if (t0 || t4)
				{
					// continue;
					// vr_button_how = sprintf("the weapon in hand %g (all of it: %v to %v)", h, lineNear, lineFar);
				}
				else
				{
					G->vr_button_how = game::Str (QBUILTINI(qb::sprintf, QSTR(56428, "the weapon in hand %g (all of it: %v to %v)"), h, lineNear, lineFar));
					// VR_Button_PressBy(p, h, b);
					qc::VR_Button_PressBy(p, h, b);
					// }
				}
				b = E(b)->vr_button_next.ofs ();
			}
			// }
		}
		h = h + 1.0f;
	}
	// };
}

// buttons.qc:415
float VR_Button_Thrown (int xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Button_Thrown, 3);
	float t0, t1;
	// if(xThing.vr_sgib || xThing.classname == "vr_smallgib")
	t0 = E(xThing)->vr_sgib;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = QCPP_SEQ(E(xThing)->classname, QSTR(55205, "vr_smallgib"));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if((xThing.flags & (FL_CLIENT | FL_MONSTER)) || xThing.movetype == MOVETYPE_FLYMISSILE ||
	t0 = (float)((int)E(xThing)->flags & (int)40.0f);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(xThing)->movetype == G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// xThing.movetype == MOVETYPE_BOUNCEMISSILE || xThing.movetype == MOVETYPE_FLY)
		t1 = E(xThing)->movetype == G->IID_WETSUIT_;
	}
	if ((t0 || t1) || E(xThing)->movetype == G->AID_LAVA_NAILS_)
	{
		// return FALSE;
		return 0.0f;
	}
	// return xThing.classname == "thrown_weapon" || xThing.vr_rigid || xThing.handtouch == VR_Carry_Handtouch;
	t1 = E(xThing)->vr_rigid;
	t0 = QCPP_SEQ(E(xThing)->classname, QSTR(53762, "thrown_weapon")) || t1;
	if (!QI(t0))
	{
		t1 = E(xThing)->handtouch == G->VR_Carry_Handtouch;
	}
	return t0 || t1;
}

// buttons.qc:433
float VR_Button_PressedBy (int xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Button_PressedBy, 2);
	const Ent self = game::self ();
	float t1 = F(77505); // (read before written on a path: the VM's slot)
	float t2 = F(77506); // (read before written on a path: the VM's slot)
	float monster, t0;
	glm::vec3 dir;
	// if(!cvar_hget(cvarh_vr_monsters_press_buttons) || (xThing.flags & FL_CLIENT) || self.state == STATE_UP ||
	t0 = !qbi::cvar_hget(G->cvarh_vr_monsters_press_buttons);
	if (!QI(t0))
	{
		t1 = (float)((int)E(xThing)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = self->state == G->VR_ATT_DAGGER_;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// self.state == STATE_TOP || self.state == STATE_DISABLED)
		t1 = self->state == G->cVR_OffHand;
	}
	if ((t0 || t1) || self->state == G->AID_LAVA_NAILS_)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector dir = normalize(self.movedir);
	dir = qbi::normalize(self->movedir);
	// if(dir_z >= -0.7)
	if (dir.z >= -0.699999988f)
	{
		// return FALSE; // (a wall button: a hand's, or a thing thrown at it: VR_Button_Thrown)
		return 0.0f;
	}
	// float monster = (xThing.flags & FL_MONSTER) && xThing.health > 0;
	t0 = (float)((int)E(xThing)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(xThing)->health > 0.0f;
	}
	monster = t0 && t1;
	// if(!monster && (!VR_Button_Thrown(xThing) || VR_Thrown_Mass(xThing) < cvar_hget(cvarh_vr_monsters_press_buttons_mass)))
	t0 = !monster;
	if (QI(t0))
	{
		t1 = !qc::VR_Button_Thrown(xThing);
		if (!QI(t1))
		{
			F(OFS_RETURN) = qc::VR_Thrown_Mass(xThing);
			t2 = F(OFS_RETURN);
			t2 = t2 < qbi::cvar_hget(G->cvarh_vr_monsters_press_buttons_mass);
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!MG_ButtonCanTouch(xThing)) return FALSE;
	t0 = qc::MG_ButtonCanTouch(xThing);
	if (!QI(t0))
	{
		return 0.0f;
	}
	// vr_button_how = sprintf("%s on it", xThing.classname);
	G->vr_button_how = game::Str (QBUILTINI(qb::sprintf, QSTR(56429, "%s on it"), E(xThing)->classname.bits ()));
	// self.enemy = xThing;
	self.set (&qfields::enemy, Ent (xThing));
	// button_fire();
	qc::button_fire();
	// return TRUE;
	return G->TRUE_;
}

// buttons.qc:459
void button_touch_any ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_touch_any, 3);
	const Ent self = game::self ();
	float t2 = F(80717); // (read before written on a path: the VM's slot)
	float speed;
	int who, t0;
	glm::vec3 dir;
	// if(other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// dir = normalize(self.movedir);
		dir = qbi::normalize(self->movedir);
		// if(dir_z < -0.7)
		if (dir.z < -0.699999988f)
		{
			// vr_button_how = "stepped on";
			G->vr_button_how = game::Str (QSTR(56430, "stepped on"));
			// button_touch();
			qc::button_touch();
		}
		// return;
		return;
	}
	// if(VR_Button_PressedBy(other))
	t0 = QI(qc::VR_Button_PressedBy(G->other.ofs ()) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_button_throw) || !VR_Button_Thrown(other))
	t0 = QI(!qbi::cvar_hget(G->cvarh_vr_button_throw));
	if (!t0)
	{
		t2 = !qc::VR_Button_Thrown(G->other.ofs ());
	}
	if (QF(t0) || t2)
	{
		// return;
		return;
	}
	// float speed = vlen(other.velocity);
	speed = qbi::vlen(E(G->other)->velocity);
	// if(speed < cvar_hget(cvarh_vr_button_throw_speed) || self.state == STATE_UP || self.state == STATE_TOP ||
	t0 = QI(speed < qbi::cvar_hget(G->cvarh_vr_button_throw_speed));
	if (!t0)
	{
		t2 = self->state == G->VR_ATT_DAGGER_;
	}
	t0 = QI(QF(t0) || t2);
	if (!t0)
	{
		t2 = self->state == G->cVR_OffHand;
	}
	t0 = QI(QF(t0) || t2);
	if (!t0)
	{
		// self.state == STATE_DISABLED)
		t2 = self->state == G->AID_LAVA_NAILS_;
	}
	if (QF(t0) || t2)
	{
		// return;
		return;
	}
	// entity who = other;
	who = G->other.ofs ();
	// if(other.owner.flags & FL_CLIENT)
	if ((float)((int)E(E(G->other)->owner)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// who = other.owner;
		who = E(G->other)->owner.ofs ();
		// else if(other.carry_letgo.flags & FL_CLIENT)
	}
	else if ((float)((int)E(E(G->other)->carry_letgo)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// who = other.carry_letgo;
		who = E(G->other)->carry_letgo.ofs ();
	}
	// if(!MG_ButtonCanTouch(who)) return;
	t0 = QI(qc::MG_ButtonCanTouch(who));
	if (!t0)
	{
		return;
	}
	// vr_button_how = sprintf("%s thrown at it, %.0f u/s", other.classname, speed);
	G->vr_button_how = game::Str (QBUILTINI(qb::sprintf, QSTR(56431, "%s thrown at it, %.0f u/s"), E(G->other)->classname.bits (), speed));
	// self.enemy = who;
	self.set (&qfields::enemy, Ent (who));
	// button_fire();
	qc::button_fire();
	// };
}

// buttons.qc:504
void button_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::button_killed, 8);
	const Ent self = game::self ();
	// self.enemy = damage_attacker;
	self.set (&qfields::enemy, G->damage_attacker);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = DAMAGE_NO;    // wil be reset upon return
	self.set (&qfields::takedamage, 0.0f);
	// button_fire();
	qc::button_fire();
	// };
}

/*QUAKED func_button (0 .5 .8) ?
When a button is touched, it moves some distance in the direction of it's angle, triggers all of it's targets, waits some time, then returns to it's original position where it can be triggered again.

"angle"        determines the opening direction
"target"    all entities with a matching targetname will be used
"speed"        override the default 40 speed
"wait"        override the default 1 second wait (-1 = never return)
"lip"        override the default 4 pixel lip remaining at end of move
"health"    if set, the button must be killed instead of touched
"sounds"
0) steam metal
1) wooden clunk
2) metallic click
3) in-out
"buttonEffect" // VR
0) normal button
N) code button
*/
// buttons.qc:531
void func_button ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_button, 1);
	const Ent self = game::self ();
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float mgExplicitMove, sc, ternary, rows, n, i, half, up, wth, t0;
	glm::vec3 dir, ang, v0, v1;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(MG_WorldCampaign()) MG_ButtonInit();
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		qc::MG_ButtonInit();
	}
	// if(self.buttonEffect == 3 && substring(self.targetname, 0, 11) == "vr_continue" && !cvar_hget(cvarh_vr_continue_available))
	t0 = self->buttonEffect == 3.0f;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(QBUILTINI(qb::substring, self->targetname.bits (), 0.0f, 11.0f), QSTR(56432, "vr_continue"));
	}
	if ((t0 && t1) && !qbi::cvar_hget(G->cvarh_vr_continue_available))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(button_campaign_unavailable())
	t0 = qc::button_campaign_unavailable() != 0.0f;
	if (QI(t0))
	{
		// self.worldtext = strcat(self.worldtext, "\n(unavailable)");
		QBUILTIN(qb::strcat, self->worldtext.bits (), QSTR(56433, "\n(unavailable)"));
		self.set (&qfields::worldtext, game::Str (I(OFS_RETURN)));
	}
	// if(self.sounds == 0)
	switch (qcpp_case(self->sounds))
	{
	case 0:
		// precache_sound("buttons/airbut1.wav");
		QBUILTIN(qb::precache_sound, QSTR(56434, "buttons/airbut1.wav"));
		// self.noise = "buttons/airbut1.wav";
		self.set (&qfields::noise, game::Str (QSTR(56434, "buttons/airbut1.wav")));
		// else if(self.sounds == 1)
		break;
	case 1:
		// precache_sound("buttons/switch21.wav");
		QBUILTIN(qb::precache_sound, QSTR(56435, "buttons/switch21.wav"));
		// self.noise = "buttons/switch21.wav";
		self.set (&qfields::noise, game::Str (QSTR(56435, "buttons/switch21.wav")));
		// else if(self.sounds == 2)
		break;
	case 2:
		// precache_sound("buttons/switch02.wav");
		QBUILTIN(qb::precache_sound, QSTR(56436, "buttons/switch02.wav"));
		// self.noise = "buttons/switch02.wav";
		self.set (&qfields::noise, game::Str (QSTR(56436, "buttons/switch02.wav")));
		// else if(self.sounds == 3)
		break;
	case 3:
		// precache_sound("buttons/switch04.wav");
		QBUILTIN(qb::precache_sound, QSTR(56437, "buttons/switch04.wav"));
		// self.noise = "buttons/switch04.wav";
		self.set (&qfields::noise, game::Str (QSTR(56437, "buttons/switch04.wav")));
		break;
	}
	// float mgExplicitMove = MG_ExplicitMoveDir();
	mgExplicitMove = qc::MG_ExplicitMoveDir();
	// SetMovedir();
	qc::SetMovedir();
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// VR_PrecacheOwnModel();
	qc::VR_PrecacheOwnModel();
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.blocked = button_blocked;
	self.set (&qfields::blocked, G->button_blocked);
	// self.use = button_use;
	self.set (&qfields::use, G->button_use);
	// if(self.health)
	if (self->health != 0.0f)
	{
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// self.th_die = button_killed;
		self.set (&qfields::th_die, G->button_killed);
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// else
		// self.touch = button_touch_any;
	}
	else
	{
		self.set (&qfields::touch, G->button_touch_any);
		// self.handtouch = button_handtouch;
		self.set (&qfields::handtouch, G->button_handtouch);
		// self.vr_wpntouch = button_wpntouch;
		self.set (&qfields::vr_wpntouch, G->button_wpntouch);
		// if(!self.speed)
	}
	if (!QI(self->speed))
	{
		// self.speed = 40;
		self.set (&qfields::speed, 40.0f);
	}
	// if(!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// if(!self.lip)
	if (!QI(self->lip))
	{
		// self.lip = 4;
		self.set (&qfields::lip, 4.0f);
	}
	// if(!MG_WorldCampaign() && self.items) {
	t0 = !qc::MG_WorldCampaign();
	t1 = self->items;
	if (t0 && t1)
	{
		// self.flags = self.flags | FL_SPECIFICDAMAGE;
		t1 = QF(QCPP_ADDRESS(G->self, fld::flags, 177484));
		QCPP_STOREP(QI(t1), QI((float)((int)self->flags | (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	}
	// self.state = STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// if(mgExplicitMove) self.pos2 = self.pos1 + self.movedir;
	if (mgExplicitMove != 0.0f)
	{
		self.set (&qfields::pos2, self->pos1 + self->movedir);
		// else self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	}
	else
	{
		v0 = self->pos1;
		v1 = self->movedir;
		v0 = v0 + (v1 * (qbi::fabs(qdot(self->movedir, self->size)) - self->lip));
		self.set (&qfields::pos2, v0);
		// if(!VR_OtherFlags() && (self.spawnflags & START_DISABLED)) {
	}
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	}
	if (t0 && t1)
	{
		// button_disable(self);
		qc::button_disable(G->self.ofs ());
	}
	// if(self.worldtext != NULLSTR)
	if (QI(QCPP_SNE(self->worldtext, I(616))))
	{
		// vector dir = self.movedir;
		dir = self->movedir;
		// vector ang = vectoangles(dir);
		ang = QBUILTINV(qb::vectoangles, dir);
		// float sc = self.worldtext_scale != 0 ? self.worldtext_scale : 1;
		if (self->worldtext_scale != 0.0f)
		{
			ternary = self->worldtext_scale;
		}
		else
		{
			ternary = 1.0f;
		}
		sc = ternary;
		// float rows = 1;
		rows = 1.0f;
		// float n = strlen(self.worldtext);
		n = QBUILTINF(qb::strlen, self->worldtext.bits ());
		// for(float i = 0; i < n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < n)) break;
			// if(str2chr(self.worldtext, i) == 10) rows++;
			t0 = QBUILTINF(qb::str2chr, self->worldtext.bits (), i) == 10.0f;
			if (QI(t0))
			{
				rows = rows + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// float half = 8 * sc * (rows * 0.5 + 1.2);
		half = (8.0f * sc) * ((rows * 0.5f) + 1.20000005f);
		// float up = 12;
		up = 12.0f;
		// if(self.size_z < 24) up = self.size_z * 0.5 + 2 + half;
		if (self->size.z < 24.0f)
		{
			up = ((self->size.z * 0.5f) + 2.0f) + half;
		}
		// self.vr_button_label_top = up + half - self.size_z * 0.5;
		t0 = (up + half) - (self->size.z * 0.5f);
		self.set (&qfields::vr_button_label_top, t0);
		// float wth = worldtext_hmake();
		wth = QBUILTINF(qb::worldtext_hmake);
		// worldtext_hsettext(wth, self.worldtext);
		QBUILTIN(qb::worldtext_hsettext, wth, self->worldtext.bits ());
		// worldtext_hsetpos(wth, realorigin(self) + '0 0 1' * up - dir * 6.0);
		QSETV(OFS_RETURN, qc::realorigin(G->self.ofs ()));
		QBUILTIN(qb::worldtext_hsetpos, wth, (QV(OFS_RETURN) + (glm::vec3(0.0f, 0.0f, 1.0f) * up)) - (dir * 6.0f));
		// worldtext_hsetangles(wth, ang);
		QBUILTIN(qb::worldtext_hsetangles, wth, ang);
		// worldtext_hsethalign(wth, self.worldtext_halign);
		QBUILTIN(qb::worldtext_hsethalign, wth, self->worldtext_halign);
		// if(self.worldtext_scale != 0)
		if (self->worldtext_scale != 0.0f)
		{
			// worldtext_hsetscale(wth, self.worldtext_scale);
			QBUILTIN(qb::worldtext_hsetscale, wth, self->worldtext_scale);
		}
		// };
	}
}

// buttons.qc:652
void func_particle_emitter_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_particle_emitter_think, 5);
	const Ent self = game::self ();
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_BIGSMOKE, 1);
	QBUILTIN(qb::particle2, self->origin, glm::vec3(0.0f, 0.0f, 0.0f), G->IID_WETSUIT_, 1.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// buttons.qc:658
void func_particle_emitter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_particle_emitter, 6);
	const Ent self = game::self ();
	// self.think = func_particle_emitter_think;
	self.set (&qfields::think, G->func_particle_emitter_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// buttons.qc:664
void func_worldtext_banner_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_worldtext_banner_think, 6);
	const Ent self = game::self ();
	float wth, len, nPages, startIdx, endIdx, t0;
	int newText;
	// float wth = self.weapon;
	wth = self->weapon;
	// float len = self.t_length;
	len = self->t_length;
	// float nPages = self.lip;
	nPages = self->lip;
	// if(self.state == 0) // On first page
	if (self->state == 0.0f)
	{
		// startIdx = 0;
		startIdx = 0.0f;
		// endIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, 0);
		endIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx(G->self.ofs (), 0.0f);
		// else if(self.state == (nPages - 1)) // On last page
	}
	else if (self->state == (nPages - 1.0f))
	{
		// startIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state - 1) + 1;
		startIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx(G->self.ofs (), self->state - 1.0f) + 1.0f;
		// endIdx = len;
		endIdx = len;
		// else
		// startIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state - 1) + 1;
	}
	else
	{
		startIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx(G->self.ofs (), self->state - 1.0f) + 1.0f;
		// endIdx = VR_WorldTextUtil_GetPageStringCharStartIdx(self, self.state);
		endIdx = qc::VR_WorldTextUtil_GetPageStringCharStartIdx(G->self.ofs (), self->state);
		// string newText = substring(self.worldtext, startIdx, endIdx - startIdx);
	}
	newText = QBUILTINI(qb::substring, self->worldtext.bits (), startIdx, endIdx - startIdx);
	// worldtext_hsettext(wth, newText);
	QBUILTIN(qb::worldtext_hsettext, wth, newText);
	// self.state += 1;
	self.set (&qfields::state, self->state + 1.0f);
	// if(self.state == nPages)
	if (self->state == nPages)
	{
		// self.state = 0;
		self.set (&qfields::state, 0.0f);
	}
	// self.nextthink = time + (self.speed * (endIdx - startIdx));
	t0 = G->time + (self->speed * (endIdx - startIdx));
	self.set (&qfields::nextthink, t0);
	// }
}

// buttons.qc:702
float VR_WorldTextUtil_GetPageStringCharStartIdx (int xEntWorldText, float xPageIdx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WorldTextUtil_GetPageStringCharStartIdx, 2);
	float t0;
	// ASSERT(xPageIdx >= 0);
	if (!(xPageIdx >= 0.0f))
	{
		QBUILTIN(qb::bprint, QSTR(56438, "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharStartI..."));
	}
	// ASSERT(xPageIdx < 6);
	if (!(xPageIdx < 6.0f))
	{
		QBUILTIN(qb::bprint, QSTR(56439, "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharStartI..."));
	}
	// ASSERT(xPageIdx < xEntWorldText.lip);
	if (!(xPageIdx < E(xEntWorldText)->lip))
	{
		QBUILTIN(qb::bprint, QSTR(56440, "Assertion failure!\n'VR_WorldTextUtil_GetPageStringCharStartI..."));
	}
	// return xEntWorldText.holsterhover[xPageIdx];
	t0 = QCPP_LOADF(xEntWorldText, (qc::ArrayGet_holsterhover(xPageIdx), I(OFS_RETURN)));
	return t0;
}

// buttons.qc:712
void VR_WorldTextUtil_SetPageStringCharStartIdx (int xEntWorldText, float xPageIdx, float xCharStartIdx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WorldTextUtil_SetPageStringCharStartIdx, 2);
	// ASSERT(xPageIdx >= 0);
	if (!(xPageIdx >= 0.0f))
	{
		QBUILTIN(qb::bprint, QSTR(56442, "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharStartI..."));
	}
	// ASSERT(xPageIdx < 6);
	if (!(xPageIdx < 6.0f))
	{
		QBUILTIN(qb::bprint, QSTR(56443, "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharStartI..."));
	}
	// ASSERT(xPageIdx < xEntWorldText.lip);
	if (!(xPageIdx < E(xEntWorldText)->lip))
	{
		QBUILTIN(qb::bprint, QSTR(56444, "Assertion failure!\n'VR_WorldTextUtil_SetPageStringCharStartI..."));
	}
	// xEntWorldText.holsterhover[xPageIdx] = xCharStartIdx;
	qc::ArrayGet_holsterhover(xPageIdx);
	QSETF(xEntWorldText, I(OFS_RETURN), 177700, xCharStartIdx);
	// }
}

// buttons.qc:722
float VR_WorldTextUtil_InitializePages (int xEntWorldText)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WorldTextUtil_InitializePages, 3);
	float nSeps, len, i, t0;
	int s;
	// string s = xEntWorldText.worldtext;
	s = E(xEntWorldText)->worldtext.id ();
	// // button and multiple button
	// ASSERT(s != NULLSTR);
	if (!QI(QCPP_SNE(s, I(616))))
	{
		QBUILTIN(qb::bprint, QSTR(56445, "Assertion failure!\n'VR_WorldTextUtil_InitializePages' at 724..."));
	}
	// float nSeps = 0;
	nSeps = 0.0f;
	// float len = xEntWorldText.t_length;
	len = E(xEntWorldText)->t_length;
	// for(float i = 0; i < len; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < len)) break;
		// if(str2chr(s, i) == '$')
		t0 = QBUILTINF(qb::str2chr, s, i) == 36.0f;
		if (QI(t0))
		{
			// VR_WorldTextUtil_SetPageStringCharStartIdx(xEntWorldText, nSeps, i);
			qc::VR_WorldTextUtil_SetPageStringCharStartIdx(xEntWorldText, nSeps, i);
			// ++nSeps;
			nSeps = nSeps + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return nSeps + 1;
	return nSeps + 1.0f;
}

// buttons.qc:747
void func_worldtext_banner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_worldtext_banner, 3);
	const Ent self = game::self ();
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float wth, t0;
	// self.worldtext_halign == 2);
	t0 = self->worldtext_halign == 0.0f;
	if (!QI(t0))
	{
		// 
		t1 = self->worldtext_halign == 1.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// self.movetype = MOVETYPE_NONE;
		t1 = self->worldtext_halign == 2.0f;
	}
	if (!(t0 || t1))
	{
		// setmodel(self, self.model);
		QBUILTIN(qb::bprint, QSTR(56446, "Assertion failure!\n'func_worldtext_banner' at 750\nExpression..."));
	}
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if(self.worldtext == NULLSTR)
	if (QCPP_SEQ(self->worldtext, I(616)))
	{
		// return;
		return;
	}
	// self.t_length = strlen(self.worldtext);
	QBUILTIN(qb::strlen, self->worldtext.bits ());
	self.set (&qfields::t_length, F(OFS_RETURN));
	// self.state = 0; // Current page
	self.set (&qfields::state, 0.0f);
	// self.lip = VR_WorldTextUtil_InitializePages(self); // Number of pages
	F(OFS_RETURN) = qc::VR_WorldTextUtil_InitializePages(G->self.ofs ());
	self.set (&qfields::lip, F(OFS_RETURN));
	// float wth = worldtext_hmake();
	wth = QBUILTINF(qb::worldtext_hmake);
	// self.weapon = wth;
	self.set (&qfields::weapon, wth);
	// worldtext_hsetpos(wth, realorigin(self));
	QSETV(OFS_RETURN, qc::realorigin(G->self.ofs ()));
	QBUILTIN(qb::worldtext_hsetpos, wth, QV(OFS_RETURN));
	// worldtext_hsetangles(wth, self.angles + '0 180 0');
	QBUILTIN(qb::worldtext_hsetangles, wth, self->angles + glm::vec3(0.0f, 180.0f, 0.0f));
	// worldtext_hsethalign(wth, self.worldtext_halign);
	QBUILTIN(qb::worldtext_hsethalign, wth, self->worldtext_halign);
	// if(self.worldtext_scale != 0)
	if (self->worldtext_scale != 0.0f)
	{
		// worldtext_hsetscale(wth, self.worldtext_scale);
		QBUILTIN(qb::worldtext_hsetscale, wth, self->worldtext_scale);
	}
	// if(self.lip > 1)
	if (self->lip > 1.0f)
	{
		// self.think = func_worldtext_banner_think;
		self.set (&qfields::think, G->func_worldtext_banner_think);
		// self.nextthink = time + 0.05;
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		// }
		return;
	}
	// worldtext_hsettext(wth, self.worldtext);
	QBUILTIN(qb::worldtext_hsettext, wth, self->worldtext.bits ());
	// }
}

// buttons.qc:793
void func_weapon_dispenser_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_weapon_dispenser_use, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0, v1;
	// WeaponInst_New(WeaponIdToBaseClipSize(self.weapon)) /* a new one, loaded ./,
	I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(self->weapon));
	// self.origin, randomVec(180),
	t0 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(180.0f));
	// '0 0 0', LegacyThrowSpin('0 0 0', randomVec(20)),
	v0 = QV(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(20.0f));
	QSETV(OFS_RETURN, qc::LegacyThrowSpin(glm::vec3(0.0f, 0.0f, 0.0f), QV(OFS_RETURN)));
	// WeaponIdToThrowDamage(self.weapon)
	v1 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(self->weapon);
	// );
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	QCALL(qc::CreateThrownWeapon, G->self, self->weapon, 0.0f, t0, self->origin, v0, glm::vec3(0.0f, 0.0f, 0.0f), v1);
	// }
}

// buttons.qc:805
void func_weapon_dispenser ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_weapon_dispenser, 7);
	const Ent self = game::self ();
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.use = func_weapon_dispenser_use;
	self.set (&qfields::use, G->func_weapon_dispenser_use);
	// }
}

// buttons.qc:827
float VR_WeaponGrabbable_Lowest (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponGrabbable_Lowest, 3);
	float lo, c, ternary, ternary_77512, ternary_77513, t9;
	glm::vec3 dlo, dhi, k, v0;
	// vector dlo = drawnbounds(w, 0);
	dlo = QBUILTINV(qb::drawnbounds, w, 0.0f);
	// vector dhi = drawnbounds(w, 1);
	dhi = QBUILTINV(qb::drawnbounds, w, 1.0f);
	// makevectors('-1 0 0' * w.angles_x + '0 1 0' * w.angles_y + '0 0 1' * w.angles_z);
	v0 = glm::vec3(-1.0f, 0.0f, 0.0f) * E(w)->angles.x;
	v0 = v0 + (glm::vec3(0.0f, 1.0f, 0.0f) * E(w)->angles.y);
	QBUILTIN(qb::makevectors, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(w)->angles.z));
	// float lo = 100000;
	lo = 100000.0f;
	// for(float c = 0; c < 8; c++)
	c = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(c < 8.0f)) break;
		// vector k = '1 0 0' * ((c & 1) ? dhi_x : dlo_x) + '0 1 0' * ((c & 2) ? dhi_y : dlo_y) + '0 0 1' * ((c & 4) ? dhi_z : dlo_z);
		if ((float)((int)c & (int)1.0f) != 0.0f)
		{
			ternary = dhi.x;
		}
		else
		{
			ternary = dlo.x;
		}
		v0 = glm::vec3(1.0f, 0.0f, 0.0f) * ternary;
		if ((float)((int)c & (int)2.0f) != 0.0f)
		{
			ternary_77512 = dhi.y;
		}
		else
		{
			ternary_77512 = dlo.y;
		}
		v0 = v0 + (glm::vec3(0.0f, 1.0f, 0.0f) * ternary_77512);
		if ((float)((int)c & (int)4.0f) != 0.0f)
		{
			ternary_77513 = dhi.z;
		}
		else
		{
			ternary_77513 = dlo.z;
		}
		k = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * ternary_77513);
		// lo = min(lo, v_forward_z * k_x - v_right_z * k_y + v_up_z * k_z);
		t9 = (G->v_forward.z * k.x) - (G->v_right.z * k.y);
		lo = qbi::min_(lo, t9 + (G->v_up.z * k.z));
		// }
		c = c + 1.0f;
	}
	// return lo;
	return lo;
}

// buttons.qc:844
void VR_WeaponGrabbable_Clear (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponGrabbable_Clear, 2);
	float lo, lift;
	// float lo = VR_WeaponGrabbable_Lowest(w);
	lo = qc::VR_WeaponGrabbable_Lowest(w);
	// traceline(w.origin, w.origin + '0 0 1' * (lo - 8), TRUE, w);
	QBUILTIN(qb::traceline, E(w)->origin, E(w)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (lo - 8.0f)), G->TRUE_, w);
	// if(trace_fraction >= 1 || trace_startsolid)
	if ((G->trace_fraction >= 1.0f) || G->trace_startsolid)
	{
		// return;
		return;
	}
	// float lift = trace_endpos_z + 1 - (w.origin_z + lo);
	lift = (G->trace_endpos.z + 1.0f) - (E(w)->origin.z + lo);
	// if(lift > 0)
	if (lift > 0.0f)
	{
		// setorigin(w, w.origin + '0 0 1' * lift);
		QBUILTIN(qb::setorigin, w, E(w)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * lift));
	}
	// };
}

// buttons.qc:859
int VR_WeaponGrabbable_Make (int xSpawner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponGrabbable_Make, 4);
	float ternary_77508;
	int inst, w;
	glm::vec3 rot, ternary;
	// vector rot = (xSpawner.spawnflags & WEAPON_GRABBABLE_AS_PLACED) ? xSpawner.angles : randomVec(180);
	if ((float)((int)E(xSpawner)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		ternary = E(xSpawner)->angles;
	}
	else
	{
		ternary = qc::randomVec(180.0f);
	}
	rot = ternary;
	// VR_ADGun_Placed(xSpawner.weapon); // AD support: an AD soldier's gun (20..27): its model and sounds (vr_ad_enemyguns.qc)
	qc::VR_ADGun_Placed(E(xSpawner)->weapon);
	// VR_ADMelee_Placed(xSpawner.weapon, xSpawner.weaponflags); // AD support: an AD melee weapon (vr_ad_melee.qc)
	qc::VR_ADMelee_Placed(E(xSpawner)->weapon, E(xSpawner)->weaponflags);
	// entity inst = WeaponInst_New(WeaponIdToBaseClipSize(xSpawner.weapon)); // a new one, loaded
	inst = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(E(xSpawner)->weapon));
	// inst.wi_adup = vr_grab_adup; // AD support: an upgrade's prop (the toolgun)
	Ent (inst).set (&qfields::wi_adup, G->vr_grab_adup);
	// inst.wi_dwvar = vr_grab_dwvar; // Dwell's weapons: a variant's prop (the toolgun; dw_items.qc DW_WeaponProp)
	Ent (inst).set (&qfields::wi_dwvar, G->vr_grab_dwvar);
	// if(inst.wi_dwvar) { inst.wi_adup = 0; }
	if (E(inst)->wi_dwvar != 0.0f)
	{
		Ent (inst).set (&qfields::wi_adup, 0.0f);
	}
	// inst.wi_clip = VR_ClipSizeOf(xSpawner.weapon, inst); // (the Widowmaker's: its whole tube, not the super shotgun's 2)
	F(OFS_RETURN) = qc::VR_ClipSizeOf(E(xSpawner)->weapon, inst);
	Ent (inst).set (&qfields::wi_clip, F(OFS_RETURN));
	// WeaponIdToThrowDamage(xSpawner.weapon)
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(E(xSpawner)->weapon);
	// );
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	w = QCALLI(qc::CreateThrownWeapon, xSpawner, E(xSpawner)->weapon, E(xSpawner)->weaponflags, inst, E(xSpawner)->origin, rot, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// vr_grab_made = w;
	G->vr_grab_made = Ent (w);
	// w.vr_grab_by_handle = (xSpawner.spawnflags & WEAPON_GRABBABLE_BY_HANDLE) ? 1 : 0;
	if ((float)((int)E(xSpawner)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		ternary_77508 = 1.0f;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	Ent (w).set (&qfields::vr_grab_by_handle, ternary_77508);
	// if(w)
	if (w)
	{
		// VR_WeaponGrabbable_Clear(w);
		qc::VR_WeaponGrabbable_Clear(w);
	}
	// return w;
	return w;
}

/*QUAKED func_weapon_grabbable (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A weapon lying about (Quake VR): "weapon" its id, "weaponflags" its flags. It falls from its origin and settles on its
shape. AS_PLACED: it lies as "angles" turn it (none: any way). BY_HANDLE: a hand closing anywhere on it takes it by its
handle, ready to use (never carried by one of its hotspots).
*/
// buttons.qc:892
void func_weapon_grabbable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_weapon_grabbable, 7);
	const Ent self = game::self ();
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(self.model != NULLSTR) { precache_model(self.model); }
	if (QI(QCPP_SNE(self->model, I(616))))
	{
		QBUILTIN(qb::precache_model, self->model.bits ());
	}
	// self.model = NULLSTR;
	self.set (&qfields::model, game::Str (I(616)));
	// setmodel(self, NULLSTR);
	QBUILTIN(qb::setmodel, G->self, 0.0f);
	// VR_WeaponGrabbable_Make(self);
	qc::VR_WeaponGrabbable_Make(G->self.ofs ());
	// }
}

// buttons.qc:909
void VR_WeaponClass_Spawn (float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponClass_Spawn, 2);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_WeaponAvailable(xWid)) { remove(self); return; }
	t0 = qc::VR_Pack_WeaponAvailable(xWid);
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.weapon = xWid;
	self.set (&qfields::weapon, xWid);
	// self.weaponflags = xFlags;
	self.set (&qfields::weaponflags, xFlags);
	// precache_model(WeaponIdToModel(xWid, xFlags)); // (the weapon's; the spawner itself draws nothing)
	QBUILTIN(qb::precache_model, QF(qc::WeaponIdToModel(xWid, xFlags)));
	// func_weapon_grabbable();
	qc::func_weapon_grabbable();
	// };
}

/*QUAKED weapon_axe (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
The axe lying ready to be picked up (Quake VR): a melee weapon. It falls from its origin and settles on the floor, a
physics object as func_weapon_grabbable's weapons (the same as one with weapon 2). In an Arcane Dimensions map AD's
own axe pickup spawns instead. AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:922
void weapon_axe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_axe, 3);
	// void() weapon_axe = { VR_WeaponClass_Spawn(WID_AXE, 0); };
	F(OFS_PARM0) = 2.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(178021, 2, qct::VR_WeaponClass_Spawn);
}

/*QUAKED weapon_knight_sword (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A knight's sword lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its origin and
settles on the floor (func_weapon_grabbable with weapon 13). AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:927
void weapon_knight_sword ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_knight_sword, 3);
	// void() weapon_knight_sword = { VR_WeaponClass_Spawn(WID_SWORD, 0); };
	F(OFS_PARM0) = 13.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(178025, 2, qct::VR_WeaponClass_Spawn);
}

/*QUAKED weapon_hknight_sword (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A death knight's sword lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its
origin and settles on the floor (func_weapon_grabbable with weapon 13, weaponflags 1). AS_PLACED: it lies as "angles"
turn it (none: any way).
*/
// buttons.qc:933
void weapon_hknight_sword ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_hknight_sword, 3);
	// void() weapon_hknight_sword = { VR_WeaponClass_Spawn(WID_SWORD, QVR_WPNFLAG_USE_SECONDARY_AMMO); };
	F(OFS_PARM0) = 13.0f;
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(178029, 2, qct::VR_WeaponClass_Spawn);
}

/*QUAKED weapon_dagger (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A dagger lying ready to be picked up (Quake VR): a short one-handed blade, the knight's sword's kind (it swings, stabs,
sticks in and is thrown as a sword does). It falls from its origin and settles on the floor (func_weapon_grabbable with
weapon 13, weaponflags 3072). AS_PLACED: it lies as "angles" turn it (none: any way).
*/
// buttons.qc:939
void weapon_dagger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_dagger, 2);
	// void() weapon_dagger = { VR_WeaponClass_Spawn(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER)); };
	F(OFS_PARM0) = G->IID_EMPATHY_SHIELDS_;
	QCPP_CALL(178032, 1, qct::VR_ADMelee_Flags);
	F(OFS_PARM0) = 13.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(178035, 2, qct::VR_WeaponClass_Spawn);
}

/*QUAKED weapon_spear (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A spear lying ready to be picked up (Quake VR): an ash shaft with a steel head, held as a pole weapon as the Crystal Lance
is (the other hand anywhere on it); it thrusts, sticks in by its point, is thrown point first and uses no ammo. It falls
from its origin and settles on the floor (func_weapon_grabbable with weapon 13, weaponflags 3328). AS_PLACED: it lies as
"angles" turn it (none: any way).
*/
// buttons.qc:946
void weapon_spear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_spear, 2);
	// void() weapon_spear = { VR_WeaponClass_Spawn(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_SPEAR)); };
	F(OFS_PARM0) = G->IID_HORN_OF_CONJURING_;
	QCPP_CALL(178038, 1, qct::VR_ADMelee_Flags);
	F(OFS_PARM0) = 13.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(178041, 2, qct::VR_WeaponClass_Spawn);
}

/*QUAKED weapon_chainsaw (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
An ogre's chainsaw lying ready to be picked up (Quake VR): a melee weapon with a full tank of fuel. It falls from its
origin and settles on the floor (func_weapon_grabbable with weapon 14). AS_PLACED: it lies as "angles" turn it (none:
any way).
*/
// buttons.qc:952
void weapon_chainsaw ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_chainsaw, 3);
	// void() weapon_chainsaw = { VR_WeaponClass_Spawn(WID_CHAINSAW, 0); };
	F(OFS_PARM0) = 14.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(178045, 2, qct::VR_WeaponClass_Spawn);
}

/*QUAKED weapon_gruntgun (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
A grunt's burst rifle lying ready to be picked up (Quake VR): a 3-round burst, its magazine full (it takes no ammunition
of yours). It falls from its origin and settles on the floor (func_weapon_grabbable with weapon 15). AS_PLACED: it lies
as "angles" turn it (none: any way).
*/
// buttons.qc:958
void weapon_gruntgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_gruntgun, 3);
	// void() weapon_gruntgun = { VR_WeaponClass_Spawn(WID_GRUNTGUN, 0); };
	F(OFS_PARM0) = 15.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(178049, 2, qct::VR_WeaponClass_Spawn);
}

/*QUAKED weapon_enfrifle (0 .5 .8) (-8 -8 -8) (8 8 8) AS_PLACED BY_HANDLE
An enforcer's laser rifle lying ready to be picked up (Quake VR): its cell full (it takes no ammunition of yours). It
falls from its origin and settles on the floor (func_weapon_grabbable with weapon 16). AS_PLACED: it lies as "angles"
turn it (none: any way).
*/
// buttons.qc:964
void weapon_enfrifle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_enfrifle, 3);
	// void() weapon_enfrifle = { VR_WeaponClass_Spawn(WID_ENFRIFLE, 0); };
	F(OFS_PARM0) = 16.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(178053, 2, qct::VR_WeaponClass_Spawn);
}

// buttons.qc:986
int VR_EnemyDispenser_Model (float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyDispenser_Model, 2);
	// if(choice == 5)  { return "progs/knight.mdl"; }
	if (choice == 5.0f)
	{
		return QSTR(55473, "progs/knight.mdl");
	}
	// else if(choice == 6)  { return "progs/hknight.mdl"; }
	if (choice == 6.0f)
	{
		return QSTR(55472, "progs/hknight.mdl");
	}
	// else if(choice == 7)  { return "progs/dog.mdl"; }
	if (choice == 7.0f)
	{
		return QSTR(55469, "progs/dog.mdl");
	}
	// else if(choice == 8)  { return "progs/enforcer.mdl"; }
	if (choice == 8.0f)
	{
		return QSTR(55470, "progs/enforcer.mdl");
	}
	// else if(choice == 9)  { return "progs/demon.mdl"; }
	if (choice == 9.0f)
	{
		return QSTR(55468, "progs/demon.mdl");
	}
	// else if(choice == 10) { return "progs/shalrath.mdl"; }
	if (choice == 10.0f)
	{
		return QSTR(55477, "progs/shalrath.mdl");
	}
	// else if(choice == 11) { return "progs/tarbaby.mdl"; }
	if (choice == 11.0f)
	{
		return QSTR(56450, "progs/tarbaby.mdl");
	}
	// else if(choice == 12) { return "progs/grem.mdl"; }
	if (choice == 12.0f)
	{
		return QSTR(56451, "progs/grem.mdl");
	}
	// else if(choice == 13) { return "progs/scor.mdl"; }
	if (choice == 13.0f)
	{
		return QSTR(56452, "progs/scor.mdl");
	}
	// else if(choice == 14) { return "progs/mummy.mdl"; }
	if (choice == 14.0f)
	{
		return QSTR(56453, "progs/mummy.mdl");
	}
	// else if(choice == 15) { return "progs/sword.mdl"; }
	if (choice == 15.0f)
	{
		return QSTR(53587, "progs/sword.mdl");
	}
	// else if(choice == 16) { return "progs/wrath.mdl"; }
	if (choice == 16.0f)
	{
		return QSTR(56454, "progs/wrath.mdl");
	}
	// else if(choice == 17) { return "progs/s_wrath.mdl"; }
	if (choice == 17.0f)
	{
		return QSTR(56455, "progs/s_wrath.mdl");
	}
	// else if(choice == 18) { return "progs/morph_eg.mdl"; }
	if (choice == 18.0f)
	{
		return QSTR(56456, "progs/morph_eg.mdl");
	}
	// else if(choice == 19) { return "progs/dragon.mdl"; }
	if (choice == 19.0f)
	{
		return QSTR(56457, "progs/dragon.mdl");
	}
	// else if(choice == 20) { return "progs/ogre.mdl"; } // (Honey's model only in its maps: monster_ogre_marksman)
	if (choice == 20.0f)
	{
		return QSTR(55360, "progs/ogre.mdl");
	}
	// else if(choice == 30) { return "progs/zombie.mdl"; }
	if (choice == 30.0f)
	{
		return QSTR(55615, "progs/zombie.mdl");
	}
	// else if(choice == 31) { return "progs/zombie.mdl"; }
	if (choice == 31.0f)
	{
		return QSTR(55615, "progs/zombie.mdl");
	}
	// else if(choice == 32) { return "progs/demon.mdl"; }
	if (choice == 32.0f)
	{
		return QSTR(55468, "progs/demon.mdl");
	}
	// else if(choice == 33) { return "progs/demon.mdl"; }
	if (choice == 33.0f)
	{
		return QSTR(55468, "progs/demon.mdl");
	}
	// else if(choice == 34) { return "owned/mg3/progs/ogre_rocket.mdl"; } // (MG3's own: its pack's, read in place)
	if (choice == 34.0f)
	{
		return QSTR(56458, "owned/mg3/progs/ogre_rocket.mdl");
	}
	// else if(choice == 35) { return "owned/mg3/progs/dog_explosive.mdl"; }
	if (choice == 35.0f)
	{
		return QSTR(56459, "owned/mg3/progs/dog_explosive.mdl");
	}
	// else if(choice == 36) { return "owned/mg3/progs/rknight.mdl"; }
	if (choice == 36.0f)
	{
		return QSTR(56460, "owned/mg3/progs/rknight.mdl");
	}
	// else if(choice == 40) { return "owned/mg3/progs/teleporter_eye_blink.mdl"; }
	if (choice == 40.0f)
	{
		return QSTR(56461, "owned/mg3/progs/teleporter_eye_blink.mdl");
	}
	// else if(choice == 41) { return "progs/tarbaby.mdl"; }
	if (choice == 41.0f)
	{
		return QSTR(56450, "progs/tarbaby.mdl");
	}
	// else if(choice == 42) { return "progs/player.mdl"; }
	if (choice == 42.0f)
	{
		return QSTR(55482, "progs/player.mdl");
	}
	// else if(choice == 43) { return "owned/mg3/progs/player_hanging_animated.mdl"; }
	if (choice == 43.0f)
	{
		return QSTR(56462, "owned/mg3/progs/player_hanging_animated.mdl");
	}
	// else if(choice == 44) { return "owned/mg3/progs/lavaman.mdl"; }
	if (choice == 44.0f)
	{
		return QSTR(56463, "owned/mg3/progs/lavaman.mdl");
	}
	// else if(choice == 45) { return "owned/mg3/progs/shambler_blood.mdl"; }
	if (choice == 45.0f)
	{
		return QSTR(56464, "owned/mg3/progs/shambler_blood.mdl");
	}
	// else if(choice == 60) { return "owned/mg3/progs/teleporter_eye.mdl"; } // (Shub: the registered game's model, her eyes MG3's)
	if (choice == 60.0f)
	{
		return QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl");
	}
	// else if(choice == 61) { return "progs/zombie.mdl"; }
	if (choice == 61.0f)
	{
		return QSTR(55615, "progs/zombie.mdl");
	}
	// else if(choice == 62) { return "owned/mg3/progs/teleporter_eye.mdl"; }
	if (choice == 62.0f)
	{
		return QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl");
	}
	// else if(choice == 63) { return "owned/mg3/progs/teleporter_eye.mdl"; }
	if (choice == 63.0f)
	{
		return QSTR(56465, "owned/mg3/progs/teleporter_eye.mdl");
	}
	// else if(choice == 50) { return "progs/boss.mdl"; } // (id's: MG3's spheres too, its spawn checks)
	if (choice == 50.0f)
	{
		return QSTR(56466, "progs/boss.mdl");
	}
	// else if(choice == 70) { return "progs/e1/mon_kami.mdl"; }      // Dwell's (dwell/dw_monsters.qc; DWELL.md P2b)
	if (choice == 70.0f)
	{
		return QSTR(56467, "progs/e1/mon_kami.mdl");
	}
	// else if(choice == 71) { return "progs/e2/mon_brute.mdl"; }
	if (choice == 71.0f)
	{
		return QSTR(56469, "progs/e2/mon_brute.mdl");
	}
	// else if(choice == 72) { return "progs/e2/mon_excavator.mdl"; }
	if (choice == 72.0f)
	{
		return QSTR(56470, "progs/e2/mon_excavator.mdl");
	}
	// else if(choice == 73) { return "progs/mon_d1boss.mdl"; }
	if (choice == 73.0f)
	{
		return QSTR(56471, "progs/mon_d1boss.mdl");
	}
	// else if(choice >= 200 && VR_AD_DispenserModel(choice) != "") { return VR_AD_DispenserModel(choice); } // AD support: AD's monsters (vr_ad_monsters.qc)
	if (choice >= 200.0f && QCPP_SNE(qc::VR_AD_DispenserModel(choice), QSTR(53425, "")))
	{
		return qc::VR_AD_DispenserModel(choice);
	}
	// return NULLSTR;
	return I(616);
}

// buttons.qc:1034
void VR_EnemyDispenser_Spawn (float choice)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyDispenser_Spawn, 2);
	float t0;
	// if(VR_AD_DispenserSpawn(choice))
	t0 = qc::VR_AD_DispenserSpawn(choice) != 0.0f;
	if (QI(t0))
	{
		// return; // AD support: AD's monsters, from 100 (vr_ad_monsters.qc)
		return;
	}
	// if(choice == 0)  { self.classname = "monster_army";        monster_army(); }
	if (choice == 0.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
		qc::monster_army();
		// };
		return;
	}
	// else if(choice == 1)  { self.classname = "monster_ogre";        monster_ogre(); }
	if (choice == 1.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53624, "monster_ogre")));
		qc::monster_ogre();
		// };
		return;
	}
	// else if(choice == 2)  { self.classname = "monster_zombie";      monster_zombie(); }
	if (choice == 2.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53635, "monster_zombie")));
		qc::monster_zombie();
		// };
		return;
	}
	// else if(choice == 3)  { self.classname = "monster_shambler";    monster_shambler(); }
	if (choice == 3.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53630, "monster_shambler")));
		qc::monster_shambler();
		// };
		return;
	}
	// else if(choice == 4)  { self.classname = "monster_wizard";      monster_wizard(); }
	if (choice == 4.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53633, "monster_wizard")));
		qc::monster_wizard();
		// };
		return;
	}
	// else if(choice == 5)  { self.classname = "monster_knight";      monster_knight(); }
	if (choice == 5.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53524, "monster_knight")));
		qc::monster_knight();
		// };
		return;
	}
	// else if(choice == 6)  { self.classname = "monster_hell_knight"; monster_hell_knight(); }
	if (choice == 6.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53638, "monster_hell_knight")));
		qc::monster_hell_knight();
		// };
		return;
	}
	// else if(choice == 7)  { self.classname = "monster_dog";         monster_dog(); }
	if (choice == 7.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53519, "monster_dog")));
		qc::monster_dog();
		// };
		return;
	}
	// else if(choice == 8)  { self.classname = "monster_enforcer";    monster_enforcer(); }
	if (choice == 8.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53646, "monster_enforcer")));
		qc::monster_enforcer();
		// };
		return;
	}
	// else if(choice == 9)  { self.classname = "monster_demon1";      monster_demon1(); }
	if (choice == 9.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53520, "monster_demon1")));
		qc::monster_demon1();
		// };
		return;
	}
	// else if(choice == 10) { self.classname = "monster_shalrath";    monster_shalrath(); }
	if (choice == 10.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53653, "monster_shalrath")));
		qc::monster_shalrath();
		// };
		return;
	}
	// else if(choice == 11) { self.classname = "monster_tarbaby";     monster_tarbaby(); }
	if (choice == 11.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53521, "monster_tarbaby")));
		qc::monster_tarbaby();
		// };
		return;
	}
	// else if(choice == 12) { self.classname = "monster_gremlin";     monster_gremlin(); }
	if (choice == 12.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53518, "monster_gremlin")));
		qc::monster_gremlin();
		// };
		return;
	}
	// else if(choice == 13) { self.classname = "monster_scourge";     monster_scourge(); }
	if (choice == 13.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53656, "monster_scourge")));
		qc::monster_scourge();
		// };
		return;
	}
	// else if(choice == 14) { self.classname = "monster_mummy";       monster_mummy(); }
	if (choice == 14.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53721, "monster_mummy")));
		qc::monster_mummy();
		// };
		return;
	}
	// else if(choice == 15) { self.classname = "monster_sword";       monster_sword(); }
	if (choice == 15.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53775, "monster_sword")));
		qc::monster_sword();
		// };
		return;
	}
	// else if(choice == 16) { self.classname = "monster_wrath";       monster_wrath(); }
	if (choice == 16.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53644, "monster_wrath")));
		qc::monster_wrath();
		// };
		return;
	}
	// else if(choice == 17) { self.classname = "monster_super_wrath"; monster_super_wrath(); }
	if (choice == 17.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53774, "monster_super_wrath")));
		qc::monster_super_wrath();
		// };
		return;
	}
	// else if(choice == 18) { self.classname = "monster_morph";       self.spawnflags = 4 /* MORPH_EGYPT ./; monster_morph(); }
	if (choice == 18.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53776, "monster_morph")));
		game::self ().set (&qfields::spawnflags, 4.0f);
		qc::monster_morph();
		// };
		return;
	}
	// else if(choice == 19) { self.classname = "monster_dragon";      monster_dragon(); }
	if (choice == 19.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53660, "monster_dragon")));
		qc::monster_dragon();
		// };
		return;
	}
	// else if(choice == 20) { self.classname = "monster_ogre_marksman"; monster_ogre_marksman(); }
	if (choice == 20.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53665, "monster_ogre_marksman")));
		qc::monster_ogre_marksman();
		// };
		return;
	}
	// else if(choice == 30) { self.classname = "monster_army_infected"; monster_army_infected(); }
	if (choice == 30.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(56472, "monster_army_infected")));
		qc::monster_army_infected();
		// };
		return;
	}
	// else if(choice == 31) { self.classname = "monster_knight_infected"; monster_knight_infected(); }
	if (choice == 31.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(56473, "monster_knight_infected")));
		qc::monster_knight_infected();
		// };
		return;
	}
	// else if(choice == 32) { self.classname = "monster_enforcer_infected"; monster_enforcer_infected(); }
	if (choice == 32.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(56474, "monster_enforcer_infected")));
		qc::monster_enforcer_infected();
		// };
		return;
	}
	// else if(choice == 33) { self.classname = "monster_hell_knight_infected"; monster_hell_knight_infected(); }
	if (choice == 33.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(56475, "monster_hell_knight_infected")));
		qc::monster_hell_knight_infected();
		// };
		return;
	}
	// else if(choice == 34) { self.classname = "monster_ogre_rocket"; monster_ogre_rocket(); }
	if (choice == 34.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53870, "monster_ogre_rocket")));
		qc::monster_ogre_rocket();
		// };
		return;
	}
	// else if(choice == 35) { self.classname = "monster_demodog"; monster_demodog(); }
	if (choice == 35.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(55938, "monster_demodog")));
		qc::monster_demodog();
		// };
		return;
	}
	// else if(choice == 36) { self.classname = "monster_ranged_knight"; monster_ranged_knight(); }
	if (choice == 36.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53640, "monster_ranged_knight")));
		qc::monster_ranged_knight();
		// };
		return;
	}
	// else if(choice == 40) { self.classname = "monster_orb";         monster_orb(); }
	if (choice == 40.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53627, "monster_orb")));
		qc::monster_orb();
		// };
		return;
	}
	// else if(choice == 41) { self.classname = "monster_slime";       monster_slime(); }
	if (choice == 41.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(56476, "monster_slime")));
		qc::monster_slime();
		// };
		return;
	}
	// else if(choice == 42) { self.classname = "monster_ghost";       monster_ghost(); }
	if (choice == 42.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(56477, "monster_ghost")));
		qc::monster_ghost();
		// };
		return;
	}
	// else if(choice == 43) { self.classname = "misc_sacrifice";      misc_sacrifice(); }
	if (choice == 43.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(56478, "misc_sacrifice")));
		qc::misc_sacrifice();
		// };
		return;
	}
	// else if(choice == 44) { self.classname = "monster_lava_man";    monster_lava_man_mg3(); }
	if (choice == 44.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53859, "monster_lava_man")));
		qc::monster_lava_man_mg3();
		// };
		return;
	}
	// else if(choice == 45) { self.classname = "monster_super_shambler"; monster_super_shambler(); }
	if (choice == 45.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53773, "monster_super_shambler")));
		qc::monster_super_shambler();
		// };
		return;
	}
	// else if(choice == 60) { self.classname = "monster_oldone_new"; monster_oldone_new(); self.mg3_shub_free = TRUE; }
	if (choice == 60.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53860, "monster_oldone_new")));
		qc::monster_oldone_new();
		game::self ().set (&qfields::mg3_shub_free, G->TRUE_);
		// };
		return;
	}
	// else if(choice == 61) { self.classname = "monster_szombie"; monster_szombie(); }
	if (choice == 61.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(56479, "monster_szombie")));
		qc::monster_szombie();
		// };
		return;
	}
	// else if(choice == 62) { self.classname = "monster_shub_eye"; monster_shub_eye(); }
	if (choice == 62.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53861, "monster_shub_eye")));
		qc::monster_shub_eye();
		// };
		return;
	}
	// else if(choice == 63) { self.classname = "monster_shub_seeker"; monster_shub_seeker(); }
	if (choice == 63.0f)
	{
		game::self ().set (&qfields::classname, game::Str (QSTR(53862, "monster_shub_seeker")));
		qc::monster_shub_seeker();
		// };
		return;
	}
	// else if(choice == 50) { MG3_Chthon_FromSpawner(activator); }
	if (choice == 50.0f)
	{
		qc::MG3_Chthon_FromSpawner(G->activator.ofs ());
		// };
		return;
	}
	// else if(choice == 70) { dw_monster_kamikaze(); } // Dwell's (their spawn functions set their classnames)
	if (choice == 70.0f)
	{
		qc::dw_monster_kamikaze();
		// };
		return;
	}
	// else if(choice == 71) { dw_monster_brute(); }
	if (choice == 71.0f)
	{
		qc::dw_monster_brute();
		// };
		return;
	}
	// else if(choice == 72) { dw_monster_excavator(); }
	if (choice == 72.0f)
	{
		qc::dw_monster_excavator();
		// };
		return;
	}
	// else if(choice == 73) { dw_monster_d1boss(); }
	if (choice == 73.0f)
	{
		qc::dw_monster_d1boss();
	}
	// };
}

// buttons.qc:1087
void func_enemy_dispenser_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_enemy_dispenser_use, 5);
	float t1 = F(80717); // (read before written on a path: the VM's slot)
	float yaw, choice, t0;
	int mdl;
	glm::vec3 org;
	// vector org = self.origin;
	org = E(G->self)->origin;
	// float yaw = self.angles_y; // (its "angle": the monster faces it, as a map's monster does)
	yaw = E(G->self)->angles.y;
	// float choice = self.weapon;
	choice = E(G->self)->weapon;
	// string mdl = VR_EnemyDispenser_Model(choice);
	mdl = qc::VR_EnemyDispenser_Model(choice);
	// if(mdl != NULLSTR && !fileexists(mdl)) // (its model there: the monster's own spawn checks the rest)
	t0 = QCPP_SNE(mdl, I(616));
	if (QI(t0))
	{
		t1 = !QBUILTINF(qb::fileexists, mdl);
	}
	if (t0 && t1)
	{
		// if(activator.classname == "player")
		if (QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player")))
		{
			// if(choice >= 40 && substring(mdl, 0, 6) == "owned/")
			if (choice >= 40.0f && QCPP_SEQ(QBUILTINI(qb::substring, mdl, 0.0f, 6.0f), QSTR(56480, "owned/")))
			{
				// centerprint(activator, "Needs Dawn of the Machine (from the Quake re-release)");
				qc::centerprint(G->activator.ofs (), QSTR(56481, "Needs Dawn of the Machine (from the Quake re-release)"));
				// return;
				return;
			}
			// else if(choice >= 30 && choice <= 33)
			if ((choice >= 30.0f) && (choice <= 33.0f))
			{
				// centerprint(activator, "Needs the full Quake (not the shareware)");
				qc::centerprint(G->activator.ofs (), QSTR(56482, "Needs the full Quake (not the shareware)"));
				// return;
				return;
			}
			// else if(choice >= 30)
			if (choice >= 30.0f)
			{
				// centerprint(activator, "Needs Dawn of the Machine (from the Quake re-release)");
				qc::centerprint(G->activator.ofs (), QSTR(56481, "Needs Dawn of the Machine (from the Quake re-release)"));
				// return;
				return;
			}
			// else if(choice >= 14)
			if (choice >= 14.0f)
			{
				// centerprint(activator, "Needs Dissolution of Eternity (a Quake mission pack)");
				qc::centerprint(G->activator.ofs (), QSTR(56483, "Needs Dissolution of Eternity (a Quake mission pack)"));
				// return;
				return;
			}
			// else if(choice >= 12)
			if (choice >= 12.0f)
			{
				// centerprint(activator, "Needs Scourge of Armagon (a Quake mission pack)");
				qc::centerprint(G->activator.ofs (), QSTR(56484, "Needs Scourge of Armagon (a Quake mission pack)"));
				// return;
				return;
			}
			// centerprint(activator, "Needs the full Quake (not the shareware)");
			qc::centerprint(G->activator.ofs (), QSTR(56482, "Needs the full Quake (not the shareware)"));
		}
		// return;
		return;
	}
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// self.spawnflags = cvar_hget(cvarh_vr_test_spawn_flags); // (0; the tests' variants: 2 a statue knight, a multi-grenade ogre)
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_test_spawn_flags);
	game::self ().set (&qfields::spawnflags, F(OFS_RETURN));
	// if((self.spawnflags & 2) && (choice == 5 || choice == 6))
	t0 = (float)((int)E(G->self)->spawnflags & (int)2.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (choice == 5.0f) || (choice == 6.0f);
	}
	if (t0 && t1)
	{
		// self.targetname = "vr_test_statue"; // (a statue wakes when used: woken below, as its map's trigger would)
		game::self ().set (&qfields::targetname, game::Str (QSTR(56485, "vr_test_statue")));
	}
	// self.angles = '0 1 0' * yaw; // (before its spawn function: walkmonster_start's ideal_yaw is taken from it)
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 1.0f, 0.0f) * yaw);
	// setorigin(self, org);
	QBUILTIN(qb::setorigin, G->self, org);
	// VR_AD_DispenserBossPrepare(choice); // AD support: a scripted boss named, or its spawn drops it (no trigger)
	qc::VR_AD_DispenserBossPrepare(choice);
	// VR_EnemyDispenser_Spawn(choice);
	qc::VR_EnemyDispenser_Spawn(choice);
	// setorigin(self, org);
	QBUILTIN(qb::setorigin, G->self, org);
	// if(self.targetname == "vr_test_statue" && self.use)
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(56485, "vr_test_statue")) && E(G->self)->use.bits ())
	{
		// self.use(); // (Rogue's statue knight or hell knight: stone come alive)
		QCALLD(E(G->self)->use);
	}
	// VR_AD_DispenserBossWake(); // AD support: the scripted boss woken, as its map's trigger would
	qc::VR_AD_DispenserBossWake();
	// }
}

// buttons.qc:1150
void func_enemy_dispenser ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_enemy_dispenser, 3);
	const Ent self = game::self ();
	float t0;
	int mdl;
	// if(self.weapon < 5)
	if (self->weapon < 5.0f)
	{
		// monster_army_precache();
		qc::monster_army_precache();
		// monster_ogre_precache();
		qc::monster_ogre_precache();
		// monster_zombie_precache();
		qc::monster_zombie_precache();
		// monster_shambler_precache();
		qc::monster_shambler_precache();
		// monster_wizard_precache();
		qc::monster_wizard_precache();
		// else
		// string mdl = VR_EnemyDispenser_Model(self.weapon);
	}
	else
	{
		mdl = qc::VR_EnemyDispenser_Model(self->weapon);
		// if(mdl != NULLSTR && fileexists(mdl))
		t0 = QCPP_SNE(mdl, I(616));
		if (QI(t0))
		{
			QBUILTIN(qb::fileexists, mdl);
		}
		if (t0 && F(OFS_RETURN))
		{
			// precache_model(mdl);
			QBUILTIN(qb::precache_model, mdl);
		}
		// self.movetype = MOVETYPE_NONE;
	}
	self.set (&qfields::movetype, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.use = func_enemy_dispenser_use;
	self.set (&qfields::use, G->func_enemy_dispenser_use);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PrecacheOwnModel ()
{
	float *const qg = qcvm->globals;
	qc::VR_PrecacheOwnModel ();
	QCPP_DONEG();
}
void VRButtonPressHaptic ()
{
	float *const qg = qcvm->globals;
	qc::VRButtonPressHaptic (I(OFS_PARM0));
	QCPP_DONEG();
}
void button_wait ()
{
	float *const qg = qcvm->globals;
	qc::button_wait ();
	QCPP_DONEG();
}
void button_done ()
{
	float *const qg = qcvm->globals;
	qc::button_done ();
	QCPP_DONEG();
}
void button_return ()
{
	float *const qg = qcvm->globals;
	qc::button_return ();
	QCPP_DONEG();
}
void button_blocked ()
{
	float *const qg = qcvm->globals;
	qc::button_blocked ();
	QCPP_DONEG();
}
void button_campaign_unavailable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::button_campaign_unavailable ();
}
void button_campaign_unavailable_text ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::button_campaign_unavailable_text ();
}
void button_fire ()
{
	float *const qg = qcvm->globals;
	qc::button_fire ();
	QCPP_DONEG();
}
void button_use ()
{
	float *const qg = qcvm->globals;
	qc::button_use ();
	QCPP_DONEG();
}
void button_touch ()
{
	float *const qg = qcvm->globals;
	qc::button_touch ();
	QCPP_DONEG();
}
void button_handtouch ()
{
	float *const qg = qcvm->globals;
	qc::button_handtouch ();
	QCPP_DONEG();
}
void button_wpntouch ()
{
	float *const qg = qcvm->globals;
	qc::button_wpntouch ();
	QCPP_DONEG();
}
void VR_Buttons_List ()
{
	float *const qg = qcvm->globals;
	qc::VR_Buttons_List ();
	QCPP_DONEG();
}
void VR_Seg_Slab ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Seg_Slab (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_SegmentMeetsBox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SegmentMeetsBox (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4));
}
void VR_Button_Pressable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Button_Pressable (I(OFS_PARM0));
}
void VR_Button_PressBy ()
{
	float *const qg = qcvm->globals;
	qc::VR_Button_PressBy (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Buttons_PropFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Buttons_PropFrame (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Buttons_WeaponFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Buttons_WeaponFrame ();
	QCPP_DONEG();
}
void VR_Button_Thrown ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Button_Thrown (I(OFS_PARM0));
}
void VR_Button_PressedBy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Button_PressedBy (I(OFS_PARM0));
}
void button_touch_any ()
{
	float *const qg = qcvm->globals;
	qc::button_touch_any ();
	QCPP_DONEG();
}
void button_killed ()
{
	float *const qg = qcvm->globals;
	qc::button_killed ();
	QCPP_DONEG();
}
void func_button ()
{
	float *const qg = qcvm->globals;
	qc::func_button ();
	QCPP_DONEG();
}
void func_particle_emitter_think ()
{
	float *const qg = qcvm->globals;
	qc::func_particle_emitter_think ();
	QCPP_DONEG();
}
void func_particle_emitter ()
{
	float *const qg = qcvm->globals;
	qc::func_particle_emitter ();
	QCPP_DONEG();
}
void func_worldtext_banner_think ()
{
	float *const qg = qcvm->globals;
	qc::func_worldtext_banner_think ();
	QCPP_DONEG();
}
void VR_WorldTextUtil_GetPageStringCharStartIdx ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WorldTextUtil_GetPageStringCharStartIdx (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_WorldTextUtil_SetPageStringCharStartIdx ()
{
	float *const qg = qcvm->globals;
	qc::VR_WorldTextUtil_SetPageStringCharStartIdx (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_WorldTextUtil_InitializePages ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WorldTextUtil_InitializePages (I(OFS_PARM0));
}
void func_worldtext_banner ()
{
	float *const qg = qcvm->globals;
	qc::func_worldtext_banner ();
	QCPP_DONEG();
}
void func_weapon_dispenser_use ()
{
	float *const qg = qcvm->globals;
	qc::func_weapon_dispenser_use ();
	QCPP_DONEG();
}
void func_weapon_dispenser ()
{
	float *const qg = qcvm->globals;
	qc::func_weapon_dispenser ();
	QCPP_DONEG();
}
void VR_WeaponGrabbable_Lowest ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_WeaponGrabbable_Lowest (I(OFS_PARM0));
}
void VR_WeaponGrabbable_Clear ()
{
	float *const qg = qcvm->globals;
	qc::VR_WeaponGrabbable_Clear (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_WeaponGrabbable_Make ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_WeaponGrabbable_Make (I(OFS_PARM0));
}
void func_weapon_grabbable ()
{
	float *const qg = qcvm->globals;
	qc::func_weapon_grabbable ();
	QCPP_DONEG();
}
void VR_WeaponClass_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_WeaponClass_Spawn (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void weapon_axe ()
{
	float *const qg = qcvm->globals;
	qc::weapon_axe ();
	QCPP_DONEG();
}
void weapon_knight_sword ()
{
	float *const qg = qcvm->globals;
	qc::weapon_knight_sword ();
	QCPP_DONEG();
}
void weapon_hknight_sword ()
{
	float *const qg = qcvm->globals;
	qc::weapon_hknight_sword ();
	QCPP_DONEG();
}
void weapon_dagger ()
{
	float *const qg = qcvm->globals;
	qc::weapon_dagger ();
	QCPP_DONEG();
}
void weapon_spear ()
{
	float *const qg = qcvm->globals;
	qc::weapon_spear ();
	QCPP_DONEG();
}
void weapon_chainsaw ()
{
	float *const qg = qcvm->globals;
	qc::weapon_chainsaw ();
	QCPP_DONEG();
}
void weapon_gruntgun ()
{
	float *const qg = qcvm->globals;
	qc::weapon_gruntgun ();
	QCPP_DONEG();
}
void weapon_enfrifle ()
{
	float *const qg = qcvm->globals;
	qc::weapon_enfrifle ();
	QCPP_DONEG();
}
void VR_EnemyDispenser_Model ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_EnemyDispenser_Model (F(OFS_PARM0));
}
void VR_EnemyDispenser_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyDispenser_Spawn (F(OFS_PARM0));
	QCPP_DONEG();
}
void func_enemy_dispenser_use ()
{
	float *const qg = qcvm->globals;
	qc::func_enemy_dispenser_use ();
	QCPP_DONEG();
}
void func_enemy_dispenser ()
{
	float *const qg = qcvm->globals;
	qc::func_enemy_dispenser ();
	QCPP_DONEG();
}
} // namespace qct
