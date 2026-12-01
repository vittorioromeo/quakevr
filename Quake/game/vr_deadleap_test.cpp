// vr_deadleap_test.cpp -- the game code of QuakeC's vr_deadleap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/vr_melee.h"
#include "gview/vr_deadleap_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int enemy = 75;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DL_Name = 19750;
constexpr int VR_DL_PreyDie = 19751;
constexpr int VR_DL_Kill = 19752;
constexpr int VR_DL_Next = 19753;
constexpr int VR_DL_DoKill = 19754;
constexpr int VR_DL_Poke = 19755;
[[maybe_unused]] constexpr int VR_DeadLeap_Frame = 19756; // (its function keeps QCPP_ENTERF: unused unless a release build)
constexpr int VR_DeadLeap_Start = 19757;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_in_mid_leap {70920}; // "a blow in mid-leap"
constexpr game::StrImm a_blow_on_the_ground {70919}; // "a blow on the ground"
constexpr game::StrImm corpse_knocked_down {70933}; // "corpse knocked down"
constexpr game::StrImm corpse_provoked {70932}; // "corpse provoked"
constexpr game::StrImm corpse_s_use_fired {70934}; // "corpse's use fired"
constexpr game::StrImm corpse_shot {70928}; // "corpse shot"
constexpr game::StrImm corpse_shoved {70930}; // "corpse shoved"
constexpr game::StrImm corpse_struck {70929}; // "corpse struck"
constexpr game::StrImm corpse_taken_hold_of {70931}; // "corpse taken hold of"
constexpr game::StrImm deadleap {70945}; // "deadleap"
constexpr game::StrImm deadleap_g_runs_its_ai_which {70942}; // "deadleap: %g: runs its AI (which %g) %.2f s after its dea..."
constexpr game::StrImm deadleap_g_s_never_left_the {70940}; // "deadleap: %g %s: never left the ground: killed where it s..."
constexpr game::StrImm dies_inside_its_own_leap_s {70925}; // "dies inside its own leap's touch"
constexpr game::StrImm g_s_gibbed {70941}; // "%g %s: gibbed"
constexpr game::StrImm g_s_s_ai_frames_g {70944}; // "%g %s (%s; AI frames %g, touch frames %g, moved %.0f afte..."
constexpr game::StrImm health_g_frame_g_ragdoll_g {70943}; // "health %g, frame %g, ragdoll %g, corpse %g, solid %g"
constexpr game::StrImm killed_by_a_thrown_thing {70926}; // "killed by a thrown thing"
constexpr game::StrImm knocked_down_shot {70923}; // "knocked down, shot"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm neck_snapped_in_mid_leap {70922}; // "neck snapped in mid-leap"
constexpr game::StrImm neck_snapped_standing {70921}; // "neck snapped standing"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm shot_in_mid_leap {70918}; // "shot in mid-leap"
constexpr game::StrImm shot_in_mid_leap_by_a {70927}; // "shot in mid-leap by a thrown thing"
constexpr game::StrImm shot_on_the_ground {70917}; // "shot on the ground"
constexpr game::StrImm staggered_shot {70924}; // "staggered, shot"
constexpr game::StrImm vr_dl_prey {70935}; // "vr_dl_prey"
constexpr game::StrImm vr_dl_thrown {70939}; // "vr_dl_thrown"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_deadleap_test.qc:23
game::Str VR_DL_Name (float xScene)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_Name);
	// if(xScene == 1) { return "shot on the ground"; }
	if (xScene == 1.0f)
	{
		return qstr::shot_on_the_ground;
	}
	// if(xScene == 2) { return "shot in mid-leap"; }
	if (xScene == 2.0f)
	{
		return qstr::shot_in_mid_leap;
	}
	// if(xScene == 3) { return "a blow on the ground"; }
	if (xScene == 3.0f)
	{
		return qstr::a_blow_on_the_ground;
	}
	// if(xScene == 4) { return "a blow in mid-leap"; }
	if (xScene == 4.0f)
	{
		return qstr::a_blow_in_mid_leap;
	}
	// if(xScene == 5) { return "neck snapped standing"; }
	if (xScene == 5.0f)
	{
		return qstr::neck_snapped_standing;
	}
	// if(xScene == 6) { return "neck snapped in mid-leap"; }
	if (xScene == 6.0f)
	{
		return qstr::neck_snapped_in_mid_leap;
	}
	// if(xScene == 7) { return "knocked down, shot"; }
	if (xScene == 7.0f)
	{
		return qstr::knocked_down_shot;
	}
	// if(xScene == 8) { return "staggered, shot"; }
	if (xScene == 8.0f)
	{
		return qstr::staggered_shot;
	}
	// if(xScene == 9) { return "dies inside its own leap's touch"; }
	if (xScene == 9.0f)
	{
		return qstr::dies_inside_its_own_leap_s;
	}
	// if(xScene == 10) { return "killed by a thrown thing"; }
	if (xScene == 10.0f)
	{
		return qstr::killed_by_a_thrown_thing;
	}
	// if(xScene == 11) { return "shot in mid-leap by a thrown thing"; }
	if (xScene == 11.0f)
	{
		return qstr::shot_in_mid_leap_by_a;
	}
	// if(xScene == 12) { return "corpse shot"; }
	if (xScene == 12.0f)
	{
		return qstr::corpse_shot;
	}
	// if(xScene == 13) { return "corpse struck"; }
	if (xScene == 13.0f)
	{
		return qstr::corpse_struck;
	}
	// if(xScene == 14) { return "corpse shoved"; }
	if (xScene == 14.0f)
	{
		return qstr::corpse_shoved;
	}
	// if(xScene == 15) { return "corpse taken hold of"; }
	if (xScene == 15.0f)
	{
		return qstr::corpse_taken_hold_of;
	}
	// if(xScene == 16) { return "corpse provoked"; }
	if (xScene == 16.0f)
	{
		return qstr::corpse_provoked;
	}
	// if(xScene == 17) { return "corpse knocked down"; }
	if (xScene == 17.0f)
	{
		return qstr::corpse_knocked_down;
	}
	// return "corpse's use fired";
	return qstr::corpse_s_use_fired;
}

// vr_deadleap_test.qc:46
void VR_DL_PreyDie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_PreyDie);
	// self.takedamage = DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// dl_m.health = 1;
	G->dl_m.set (&qfields::health, 1.0f);
	// T_RadiusDamage(self, self, 160, world);
	qc::T_RadiusDamage (G->self, G->self, 160.0f, G->world);
	// };
}

// vr_deadleap_test.qc:53
void VR_DL_Kill (Ent xBy, float xBlow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_Kill);
	// entity oself = self;
	// self = xBy;
	const SelfScope selfScope (xBy);
	// if(xBlow)
	if (xBlow != 0.0f)
	{
		// hit_kind = QVR_HITKIND_MELEE;
		G->hit_kind = G->TRUE_;
		// hit_hand = 0;
		G->hit_hand = 0.0f;
		// T_Damage_VRMelee(dl_m, xBy, xBy, dl_m.health + 5);
		qc::T_Damage_VRMelee (G->dl_m, xBy, xBy, E (G->dl_m)->health + 5.0f);
		// hit_kind = QVR_HITKIND_NONE;
		G->hit_kind = G->cVR_OffHand;
		// else
		// T_Damage(dl_m, xBy, xBy, dl_m.health + 5);
	}
	else
	{
		qc::T_Damage (G->dl_m, xBy, xBy, E (G->dl_m)->health + 5.0f);
		// self = oself;
	}
	// };
}

// vr_deadleap_test.qc:71
void VR_DL_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_Next);
	int p, oself;
	// if(dl_m)
	if (G->dl_m)
	{
		// remove(dl_m);
		bi::remove (G->dl_m);
		// dl_m = world;
		G->dl_m = G->world;
	}
	// dl_scene = dl_scene + 1;
	G->dl_scene = G->dl_scene + 1.0f;
	// if(dl_scene > VR_DL_LAST)
	if (G->dl_scene > G->QVR_PARTICLE_PRESET_BATTERYSMOKE_)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// dl_ask = 0;
		G->dl_ask = 0.0f;
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, p.origin + v_forward * 220 + '0 0 8');
	bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 220.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	// self.angles_y = p.angles_y + 180;
	QSETF (G->self, fld::angles_y, 639866, E (p)->angles.y + 180.0f);
	// if(dl_ask == 21)
	if (G->dl_ask == 21.0f)
	{
		// self.classname = "monster_dog";
		game::self ().set (&qfields::classname, qstr::monster_dog);
		// monster_dog();
		qc::monster_dog (game::self ());
		// else if(dl_ask == 22)
	}
	else if (G->dl_ask == 22.0f)
	{
		// self.classname = "monster_tarbaby";
		game::self ().set (&qfields::classname, qstr::monster_tarbaby);
		// monster_tarbaby();
		qc::monster_tarbaby (game::self ());
		// else
		// self.classname = "monster_demon1";
	}
	else
	{
		game::self ().set (&qfields::classname, qstr::monster_demon1);
		// monster_demon1();
		qc::monster_demon1 (game::self ());
		// dl_m = self;
	}
	G->dl_m = G->self;
	// self = oself;
	G->self = Ent (oself);
	// dl_stage = 0;
	G->dl_stage = 0.0f;
	// dl_t0 = time;
	G->dl_t0 = G->time;
	// dl_ai = 0;
	G->dl_ai = 0.0f;
	// dl_touch = 0;
	G->dl_touch = 0.0f;
	// dl_far = 0;
	G->dl_far = 0.0f;
	// dl_poked = 0;
	G->dl_poked = 0.0f;
	// dl_settled = '0 0 0';
	G->dl_settled = glm::vec3 (0.0f, 0.0f, 0.0f);
	// };
}

// vr_deadleap_test.qc:118
void VR_DL_DoKill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_DoKill);
	float s, t1;
	int p, oself;
	glm::vec3 dir;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oself = self;
	oself = G->self.ofs ();
	// vector dir = dl_m.origin - p.origin;
	dir = E (G->dl_m)->origin - E (p)->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// float s = dl_scene;
	s = G->dl_scene;
	// if(s == 3 || s == 4)
	if ((s == 3.0f) || (s == 4.0f))
	{
		// VR_DL_Kill(p, TRUE);
		qc::VR_DL_Kill (Ent (p), G->TRUE_);
		// };
		return;
	}
	// else if(s == 5 || s == 6)
	if ((s == 5.0f) || (s == 6.0f))
	{
		// self = p;
		G->self = Ent (p);
		// VR_FoeGrab_NeckSnap(dl_m, 1, 0);
		qc::VR_FoeGrab_NeckSnap (G->dl_m, 1.0f, 0.0f);
		// self = oself;
		G->self = Ent (oself);
		// };
		return;
	}
	// else if(s == 7)
	if (s == 7.0f)
	{
		// VR_Knockdown_Start(dl_m);
		qc::VR_Knockdown_Start (G->dl_m);
		// VR_DL_Kill(p, FALSE);
		qc::VR_DL_Kill (Ent (p), G->cVR_OffHand);
		// };
		return;
	}
	// else if(s == 8)
	if (s == 8.0f)
	{
		// if(ragdollcanstagger(dl_m))
		t1 = bi::ragdollcanstagger (G->dl_m) != 0.0f;
		if (QI (t1))
		{
			// VR_Knockdown_Stagger(dl_m, dir, 0.4, 1);
			qc::VR_Knockdown_Stagger (G->dl_m, dir, 0.400000006f, 1.0f);
		}
		// VR_DL_Kill(p, FALSE);
		qc::VR_DL_Kill (Ent (p), G->cVR_OffHand);
		// };
		return;
	}
	// else if(s == 9)
	if (s == 9.0f)
	{
		// dl_prey = spawn();
		G->dl_prey = Ent (bi::spawn ().ofs ());
		// dl_prey.classname = "vr_dl_prey";
		G->dl_prey.set (&qfields::classname, qstr::vr_dl_prey);
		// dl_prey.takedamage = DAMAGE_YES;
		G->dl_prey.set (&qfields::takedamage, G->TRUE_);
		// dl_prey.health = 1;
		G->dl_prey.set (&qfields::health, 1.0f);
		// dl_prey.th_die = VR_DL_PreyDie;
		G->dl_prey.set (&qfields::th_die, G->VR_DL_PreyDie);
		// dl_prey.solid = SOLID_NOT;
		G->dl_prey.set (&qfields::solid, 0.0f);
		// setorigin(dl_prey, dl_m.origin + '16 0 0');
		bi::setorigin (G->dl_prey, E (G->dl_m)->origin + glm::vec3 (16.0f, 0.0f, 0.0f));
		// dl_m.velocity = '600 0 -50';
		G->dl_m.set (&qfields::velocity, glm::vec3 (600.0f, 0.0f, -50.0f));
		// tracebox(dl_m.origin, dl_m.mins, dl_m.maxs, dl_m.origin - '0 0 200', TRUE, dl_m);
		bi::tracebox (E (G->dl_m)->origin,
		              E (G->dl_m)->mins,
		              E (G->dl_m)->maxs,
		              E (G->dl_m)->origin - glm::vec3 (0.0f, 0.0f, 200.0f),
		              G->TRUE_,
		              G->dl_m);
		// setorigin(dl_m, trace_endpos + '0 0 1');
		bi::setorigin (G->dl_m, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f));
		// self = dl_m;
		G->self = G->dl_m;
		// other = dl_prey;
		G->other = G->dl_prey;
		// if(self.touch != SUB_Null)
		if (E (G->self)->touch != G->SUB_Null)
		{
			// self.touch();
			QCALLD (E (G->self)->touch);
		}
		// self = oself;
		G->self = Ent (oself);
		// remove(dl_prey);
		bi::remove (G->dl_prey);
		// dl_prey = world;
		G->dl_prey = G->world;
		// if(dl_m.health > 0)
		if (!(E (G->dl_m)->health > 0.0f))
		{
			return;
		}
		// VR_DL_Kill(p, FALSE); // (a leap whose touch deals no blow, the velocity gone: killed all the same)
		qc::VR_DL_Kill (Ent (p), G->cVR_OffHand);
		// };
		return;
	}
	// else if(s == 10 || s == 11)
	if ((s == 10.0f) || (s == 11.0f))
	{
		// dl_prey = spawn();
		G->dl_prey = Ent (bi::spawn ().ofs ());
		// dl_prey.classname = "vr_dl_thrown";
		G->dl_prey.set (&qfields::classname, qstr::vr_dl_thrown);
		// dl_prey.solid = SOLID_NOT;
		G->dl_prey.set (&qfields::solid, 0.0f);
		// VR_DL_Kill(dl_prey, FALSE);
		qc::VR_DL_Kill (G->dl_prey, G->cVR_OffHand);
		// remove(dl_prey);
		bi::remove (G->dl_prey);
		// dl_prey = world;
		G->dl_prey = G->world;
		// };
		return;
	}
	// VR_DL_Kill(p, FALSE);
	qc::VR_DL_Kill (Ent (p), G->cVR_OffHand);
	// };
}

// vr_deadleap_test.qc:192
void VR_DL_Poke ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_Poke);
	float s;
	int p, oself;
	glm::vec3 dir;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oself = self;
	oself = G->self.ofs ();
	// vector dir = dl_m.origin - p.origin;
	dir = E (G->dl_m)->origin - E (p)->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// float s = dl_scene;
	s = G->dl_scene;
	// self = p;
	G->self = Ent (p);
	// if(s == 12)
	switch (qcpp_case (s))
	{
		case 12:
			// T_Damage(dl_m, p, p, 1);
			qc::T_Damage (G->dl_m, Ent (p), Ent (p), 1.0f);
			// else if(s == 13)
			break;
		case 13:
			// hit_kind = QVR_HITKIND_MELEE;
			G->hit_kind = G->TRUE_;
			// hit_hand = 0;
			G->hit_hand = 0.0f;
			// T_Damage_VRMelee(dl_m, p, p, 1);
			qc::T_Damage_VRMelee (G->dl_m, Ent (p), Ent (p), 1.0f);
			// hit_kind = QVR_HITKIND_NONE;
			G->hit_kind = G->cVR_OffHand;
			// else if(s == 14)
			break;
		case 14:
			// VR_Bash_Hit(dl_m, dl_m.origin, dir, QVR_HITKIND_SHOVE, 0, 1, 1);
			qc::VR_Bash_Hit (G->dl_m, E (G->dl_m)->origin, dir, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, 1.0f, 1.0f);
			// else if(s == 15)
			break;
		case 15:
			// dl_m.enemy = world; // (killed by nothing: as a fall's or a slime's)
			G->dl_m.set (&qfields::enemy, G->world);
			// VR_FoeGrab_Taken(dl_m, 0, 0);
			qc::VR_FoeGrab_Taken (G->dl_m, 0.0f, 0.0f);
			// else if(s == 16)
			break;
		case 16:
			// VR_Provoke(dl_m, p);
			qc::VR_Provoke (G->dl_m, Ent (p));
			// else if(s == 17)
			break;
		case 17:
			// VR_Knockdown_Try(dl_m, dir, QVR_HITKIND_SHOVE, 0, 1);
			qc::VR_Knockdown_Try (G->dl_m, dir, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, 1.0f);
			// else if(dl_m.use)
			break;
		default:
			if (E (G->dl_m)->use)
			{
				// activator = p;
				G->activator = Ent (p);
				// self = dl_m;
				G->self = G->dl_m;
				// self.use();
				QCALLD (E (G->self)->use);
			}
			break;
	}
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_deadleap_test.qc:238
void VR_DeadLeap_Frame ()
{
	QCPP_ENTERF (19756);
	float t1 = F (86936); // (read before written on a path: the VM's slot)
	float s, pass, t0;
	int p, state;
	// if(!dl_ask)
	if (!QI (G->dl_ask))
	{
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(!dl_m)
	if (!G->dl_m)
	{
		// VR_DL_Next();
		qc::VR_DL_Next ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(dl_stage == 0)
	if (G->dl_stage == 0.0f)
	{
		// if((time < dl_t0 + 0.8) || !dl_m.takedamage)
		t0 = G->time < (G->dl_t0 + 0.800000012f);
		if (!QI (t0))
		{
			t1 = !E (G->dl_m)->takedamage;
		}
		if (t0 || t1)
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// entity p = VR_Player();
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// dl_m.enemy = p;
		QSETI (G->dl_m, fld::enemy, 640119, p);
		// float s = dl_scene;
		s = G->dl_scene;
		// if(s == 2 || s == 4 || s == 6 || s == 9 || s == 11)
		t0 = (s == 2.0f) || (s == 4.0f);
		t0 = t0 || (s == 6.0f);
		t0 = t0 || (s == 9.0f);
		if (t0 || (s == 11.0f))
		{
			// entity oself = self;
			// self = dl_m;
			{
				const SelfScope selfScope (G->dl_m);
				// self.th_missile();
				QCALLD (E (G->self)->th_missile);
				// self = oself;
			}
			// dl_stage = 1;
			G->dl_stage = 1.0f;
			// dl_t0 = time;
			G->dl_t0 = G->time;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// VR_DL_DoKill();
		qc::VR_DL_DoKill ();
		// dl_stage = 2;
		G->dl_stage = 2.0f;
		// dl_t0 = time;
		G->dl_t0 = G->time;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(dl_stage == 1)
	if (G->dl_stage == 1.0f)
	{
		// if(!(dl_m.flags & FL_ONGROUND) && (dl_m.velocity_z != 0))
		t0 = !(float)((int)E (G->dl_m)->flags & (int)G->FL_ONGROUND_);
		if (QI (t0))
		{
			t1 = E (G->dl_m)->velocity.z != 0.0f;
		}
		if (t0 && t1)
		{
			// VR_DL_DoKill();
			qc::VR_DL_DoKill ();
			// dl_stage = 2;
			G->dl_stage = 2.0f;
			// dl_t0 = time;
			G->dl_t0 = G->time;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// else if(time > dl_t0 + 3)
		if (G->time > (G->dl_t0 + 3.0f))
		{
			// bprint(sprintf("deadleap: %g %s: never left the ground: killed where it stands\n", dl_scene, VR_DL_Name(dl_scene)));
			I (OFS_RETURN) = qc::VR_DL_Name (G->dl_scene).id ();
			bi::bprint (bi::sprintf (qstr::deadleap_g_s_never_left_the, G->dl_scene, F (OFS_RETURN)));
			// VR_DL_DoKill();
			qc::VR_DL_DoKill ();
			// dl_stage = 2;
			G->dl_stage = 2.0f;
			// dl_t0 = time;
			G->dl_t0 = G->time;
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(!dl_m.modelindex || dl_m.vr_gib)
	if ((!E (G->dl_m)->modelindex) || E (G->dl_m)->vr_gib)
	{
		// VR_Test_Check(TRUE, sprintf("%g %s: gibbed", dl_scene, VR_DL_Name(dl_scene)));
		I (OFS_RETURN) = qc::VR_DL_Name (G->dl_scene).id ();
		bi::sprintf (qstr::g_s_gibbed, G->dl_scene, F (OFS_RETURN));
		qc::VR_Test_Check (G->TRUE_, game::Str (QI (F (OFS_RETURN))));
		// dl_m = world;
		G->dl_m = G->world;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if((dl_scene >= 12) && !dl_poked && (time > dl_t0 + 2))
	t1 = !G->dl_poked;
	if (((G->dl_scene >= 12.0f) && t1) && G->time > (G->dl_t0 + 2.0f))
	{
		// dl_poked = TRUE;
		G->dl_poked = G->TRUE_;
		// VR_DL_Poke();
		qc::VR_DL_Poke ();
	}
	// if(VR_DeadAnim_AiThink(dl_m) && (dl_m.nextthink > 0))
	t0 = qc::VR_DeadAnim_AiThink (G->dl_m);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->dl_m)->nextthink > 0.0f;
	}
	if (t0 && t1)
	{
		// if(!dl_ai)
		if (!QI (G->dl_ai))
		{
			// VR_DeadAnim_AiThink(dl_m), time - dl_t0, dl_m.frame));
			F (OFS_RETURN) = qc::VR_DeadAnim_AiThink (G->dl_m);
			bi::bprint (bi::sprintf (qstr::deadleap_g_runs_its_ai_which,
			                         G->dl_scene,
			                         F (OFS_RETURN),
			                         G->time - G->dl_t0,
			                         E (G->dl_m)->frame));
		}
		// dl_ai = dl_ai + 1;
		G->dl_ai = G->dl_ai + 1.0f;
	}
	// if(dl_m.touch != SUB_Null)
	if (E (G->dl_m)->touch != G->SUB_Null)
	{
		// dl_touch = dl_touch + 1;
		G->dl_touch = G->dl_touch + 1.0f;
	}
	// if((time > dl_t0 + 1.5) && !dl_settled)
	if ((G->time > (G->dl_t0 + 1.5f)) && qvnot (G->dl_settled))
	{
		// dl_settled = dl_m.origin;
		G->dl_settled = E (G->dl_m)->origin;
	}
	// if(dl_settled)
	if (!qvnot (G->dl_settled))
	{
		// dl_far = max(dl_far, vlen(dl_m.origin - dl_settled));
		G->dl_far = qbi::max_ (G->dl_far, qbi::vlen (E (G->dl_m)->origin - G->dl_settled));
	}
	// if(time < dl_t0 + VR_DL_WATCH)
	if (G->time < (G->dl_t0 + G->AID_LAVA_NAILS_))
	{
		// return;
		QCPP_LEAVE ();
		return;
	}
	// float pass = ((dl_ai == 0) && (dl_touch == 0) && (dl_far <= VR_DL_FAR) && (dl_m.health <= 0));
	t0 = (G->dl_ai == 0.0f) && (G->dl_touch == 0.0f);
	t1 = G->dl_far <= G->QVR_VRBITS0_OFFHAND_RELOADING_;
	pass = (t0 && t1) && E (G->dl_m)->health <= 0.0f;
	// string state = sprintf("health %g, frame %g, ragdoll %g, corpse %g, solid %g", dl_m.health, dl_m.frame, isragdoll(dl_m),
	bi::isragdoll (G->dl_m);
	// dl_m.vr_corpse, dl_m.solid);
	state = bi::sprintf (qstr::health_g_frame_g_ragdoll_g,
	                     E (G->dl_m)->health,
	                     E (G->dl_m)->frame,
	                     F (OFS_RETURN),
	                     E (G->dl_m)->vr_corpse,
	                     E (G->dl_m)->solid)
	            .id ();
	// VR_DL_Name(dl_scene), state, dl_ai, dl_touch, dl_far));
	I (OFS_RETURN) = qc::VR_DL_Name (G->dl_scene).id ();
	bi::sprintf (qstr::g_s_s_ai_frames_g, G->dl_scene, F (OFS_RETURN), state, G->dl_ai, G->dl_touch, G->dl_far);
	qc::VR_Test_Check (pass, game::Str (QI (F (OFS_RETURN))));
	// VR_DL_Next();
	qc::VR_DL_Next ();
	// };
	QCPP_LEAVE ();
	return;
}

// vr_deadleap_test.qc:337
void VR_DeadLeap_Start (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeadLeap_Start);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// p.flags = p.flags | FL_NOTARGET | FL_GODMODE;
	Ent (p).set (&qfields::flags,
	             (float)((int)(float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_) |
	                     (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// dl_ask = xAsk;
	G->dl_ask = xAsk;
	// dl_scene = 0;
	G->dl_scene = 0.0f;
	// VR_Test_BeginFlags("deadleap", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::deadleap, G->TRUE_);
	// dl_m = world;
	G->dl_m = G->world;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DL_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DL_Name (F (OFS_PARM0)).id ();
}
void VR_DL_PreyDie ()
{
	float* const qg = qcvm->globals;
	qc::VR_DL_PreyDie ();
	QCPP_DONEG ();
}
void VR_DL_Kill ()
{
	float* const qg = qcvm->globals;
	qc::VR_DL_Kill (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DL_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_DL_Next ();
	QCPP_DONEG ();
}
void VR_DL_DoKill ()
{
	float* const qg = qcvm->globals;
	qc::VR_DL_DoKill ();
	QCPP_DONEG ();
}
void VR_DL_Poke ()
{
	float* const qg = qcvm->globals;
	qc::VR_DL_Poke ();
	QCPP_DONEG ();
}
void VR_DeadLeap_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeadLeap_Frame ();
	QCPP_DONEG ();
}
void VR_DeadLeap_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeadLeap_Start (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#else // (a release: the QuakeC's empty stubs)

namespace // (the tests' fnum and FnFrame above are inside QVR_TESTS: the stubs' own, the same numbers)
{
namespace fnum
{
constexpr int VR_DeadLeap_Frame = 19756;
constexpr int VR_DeadLeap_Start = 19757;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{
void VR_DeadLeap_Frame ()
{
	const FnFrame frame (fnum::VR_DeadLeap_Frame);
}
void VR_DeadLeap_Start (float xAsk)
{
	const FnFrame frame (fnum::VR_DeadLeap_Start);
}
} // namespace qc

namespace qct
{
void VR_DeadLeap_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeadLeap_Frame ();
	QCPP_DONEG ();
}
void VR_DeadLeap_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_DeadLeap_Start (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
