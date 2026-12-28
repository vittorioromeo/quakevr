// vr_tutorial.cpp -- the game code of QuakeC's vr_tutorial.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "cmd.h"
#include "common.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_tutorial.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Tut_CornerOrigin = 2674;
constexpr int VR_Tut_Make = 2675;
constexpr int VR_Tut_Precache = 2676;
constexpr int trigger_vr_health_gate_touch = 2677;
constexpr int trigger_vr_health_gate = 2678;
constexpr int VR_Spawner_Alive = 2679;
constexpr int VR_Spawner_Rouse = 2680;
constexpr int VR_Spawner_Unstrand = 2681;
constexpr int VR_Spawner_Make = 2682;
constexpr int func_vr_spawner_think = 2683;
constexpr int func_vr_spawner_use = 2684;
constexpr int func_vr_spawner = 2685;
constexpr int func_vr_target_die = 2686;
constexpr int func_vr_target = 2687;
constexpr int trap_vr_shooter_use = 2688;
constexpr int trap_vr_shooter = 2689;
constexpr int VR_Restock_Near = 2690;
constexpr int VR_Restock_Put = 2691;
constexpr int func_vr_restock_think = 2692;
constexpr int func_vr_restock_use = 2693;
constexpr int func_vr_restock = 2694;
constexpr int VR_Checkpoint_SaveName = 2695;
constexpr int VR_Checkpoint_Take = 2696;
constexpr int info_vr_checkpoint_think = 2697;
constexpr int info_vr_checkpoint_use = 2698;
constexpr int info_vr_checkpoint = 2699;
constexpr int VR_Checkpoint_Latest = 2700;
constexpr int VR_Checkpoint_Respawn = 2701;
constexpr int target_vr_music_use = 2702;
constexpr int target_vr_music = 2703;
constexpr int target_vr_message_think = 2704;
constexpr int target_vr_message_use = 2705;
constexpr int target_vr_message = 2706;
constexpr int VR_Tutorial_Frame = 2707;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int SUB_Remove = 881;
constexpr int OgreGrenadeExplode = 5605;
constexpr int OgreGrenadeTouch = 5606;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm checkpoint {56886}; // "_checkpoint"
constexpr game::StrImm checkpoint_back_at_v_nl {56894}; // "checkpoint: back at %v\n"
constexpr game::StrImm checkpoint_s_loading_s_nl {56891}; // "checkpoint: %s, loading %s\n"
constexpr game::StrImm checkpoint_s_taken_at_g_nl {56887}; // "checkpoint %s taken at %g\n"
constexpr game::StrImm cp_g {56898}; // "cp%g"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm info_vr_checkpoint {56889}; // "info_vr_checkpoint"
constexpr game::StrImm item_armor1 {51088}; // "item_armor1"
constexpr game::StrImm item_cells {51087}; // "item_cells"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_key1 {56869}; // "item_key1"
constexpr game::StrImm item_key2 {56870}; // "item_key2"
constexpr game::StrImm item_rockets {51083}; // "item_rockets"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm item_spikes {51082}; // "item_spikes"
constexpr game::StrImm items_itembk2_wav {53877}; // "items/itembk2.wav"
constexpr game::StrImm message_sent_at_g_for_g {56897}; // "message: sent at %g, for %g s\n"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm monster_vr_grunt {56874}; // "monster_vr_grunt"
constexpr game::StrImm music_no_s_track_g_unchanged {56895}; // "music: no %s track %g, unchanged at %g\n"
constexpr game::StrImm music_track_g_at_g_nl {56896}; // "music: track %g at %g\n"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm ogre_grenade {56879}; // "ogre_grenade"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm restock_a_new_s_at_v {56884}; // "restock: a new %s at %v (%g were near)\n"
constexpr game::StrImm restock_a_new_s_at_v_2 {56885}; // "restock: a new %s at %v could not be made\n"
constexpr game::StrImm restock_g_s_near_v_of {56883}; // "restock: %g %s near %v (of %g)\n"
constexpr game::StrImm sav {56890}; // ".sav"
constexpr game::StrImm spawner_s_all_dead_fires_s {56876}; // "spawner %s: all dead, fires %s\n"
constexpr game::StrImm spawner_s_its_s_stranded_out {56873}; // "spawner %s: its %s stranded out of sight at %v: back at %v\n"
constexpr game::StrImm spawner_s_made_a_s_at {56875}; // "spawner %s: made a %s at %v, %g to come\n"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm trap_vr_shooter_s_a_s {56877}; // "trap_vr_shooter %s: a %s at %v\n"
constexpr game::StrImm tutorial_to_lesson_g_at_v {56899}; // "tutorial: to lesson %g at %v\n"
constexpr game::StrImm vr_brick {55070}; // "vr_brick"
constexpr game::StrImm vr_crate {55168}; // "vr_crate"
constexpr game::StrImm vr_crate_break1_wav {55097}; // "vr/crate_break1.wav"
constexpr game::StrImm vr_crate_break2_wav {55098}; // "vr/crate_break2.wav"
constexpr game::StrImm vr_crate_break3_wav {55099}; // "vr/crate_break3.wav"
constexpr game::StrImm vr_debris_piece {56872}; // "vr_debris_piece"
constexpr game::StrImm vr_rock {55071}; // "vr_rock"
constexpr game::StrImm vrtutorial {54064}; // "vrtutorial"
constexpr game::StrImm weapon_axe {54086}; // "weapon_axe"
constexpr game::StrImm weapon_dagger {56871}; // "weapon_dagger"
constexpr game::StrImm weapon_knight_sword {54125}; // "weapon_knight_sword"
constexpr game::StrImm weapon_nailgun {54099}; // "weapon_nailgun"
constexpr game::StrImm weapon_shotgun {54093}; // "weapon_shotgun"
constexpr game::StrImm weapon_supernailgun {54103}; // "weapon_supernailgun"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_tutorial.qc:24
float VR_Tut_CornerOrigin (Str cls_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tut_CornerOrigin);
	return QCPP_SEQ (cls_, qstr::item_shells) || QCPP_SEQ (cls_, qstr::item_spikes) ||
	       QCPP_SEQ (cls_, qstr::item_rockets) || QCPP_SEQ (cls_, qstr::item_cells) || QCPP_SEQ (cls_, qstr::item_health);
}

// vr_tutorial.qc:33
Ent VR_Tut_Make (Str cls_, glm::vec3 at, float xFlags, Str xModel, glm::vec3 xAngles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tut_Make);
	int oself = G->self.ofs ();
	int e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, cls_);
	Ent (e).set (&qfields::spawnflags, xFlags);
	Ent (e).set (&qfields::angles, xAngles);
	if (qc::VR_Tut_CornerOrigin (cls_) != 0.0f)
	{
		bi::setorigin (Ent (e), at - glm::vec3 (16.0f, 16.0f, 0.0f));
	}
	else
	{
		if (QCPP_SEQ (cls_, qstr::item_key1) || QCPP_SEQ (cls_, qstr::item_key2))
		{
			// (a key's box: -24 .. 32 about its origin)
			bi::setorigin (Ent (e), at + glm::vec3 (0.0f, 0.0f, 24.0f));
		}
		else
		{
			bi::setorigin (Ent (e), at);
		}
	}
	float ok = 1.0f;
	float item = 1.0f;
	if (QCPP_SEQ (cls_, qstr::item_shells))
	{
		qc::item_shells (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::item_spikes))
	{
		qc::item_spikes (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::item_rockets))
	{
		qc::item_rockets (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::item_cells))
	{
		qc::item_cells (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::item_health))
	{
		qc::item_health (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::item_key1))
	{
		qc::item_key1 (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::item_key2))
	{
		qc::item_key2 (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_shotgun))
	{
		qc::weapon_shotgun (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_supershotgun))
	{
		qc::weapon_supershotgun (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_nailgun))
	{
		qc::weapon_nailgun (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_supernailgun))
	{
		qc::weapon_supernailgun (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_axe))
	{
		qc::weapon_axe (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_knight_sword))
	{
		qc::weapon_knight_sword (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_dagger))
	{
		qc::weapon_dagger (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::item_armor1))
	{
		qc::item_armor1 (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::vr_debris_piece))
	{
		Ent (e).set (&qfields::model, xModel);
		item = 0.0f;
		qc::vr_debris_piece (game::self ());
	}
	else if (QCPP_SEQ (cls_, qstr::vr_crate))
	{
		item = 0.0f;
		qc::vr_crate ();
	}
	else
	{
		ok = 0.0f;
	}
	if (ok && item && (E (e)->nextthink >= 0.0f) && (!G->vr_tut_precaching))
	{
		ok = qc::VRPlaceItemNow ();
	}
	G->self = Ent (oself);
	if (!QI (ok))
	{
		if (E (e)->nextthink >= 0.0f)
		{
			bi::remove (Ent (e));
		}
		return G->world;
	}
	if (E (e)->nextthink < 0.0f)
	{
		// (it removed itself: a freed entity's nextthink is -1)
		return G->world;
	}
	return Ent (e);
}

// vr_tutorial.qc:95
void VR_Tut_Precache (Str cls_, Str xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tut_Precache);
	if (QCPP_SEQ (cls_, I (616)) || QCPP_SEQ (cls_, qstr::none) || QCPP_SEQ (cls_, qstr::vr_debris_piece) ||
	    QCPP_SEQ (cls_, qstr::vr_crate))
	{
		// (the rocks, the bricks and the crates are always precached)
		return;
	}
	if (QCPP_SEQ (cls_, qstr::weapon_axe) || QCPP_SEQ (cls_, qstr::weapon_knight_sword) ||
	    QCPP_SEQ (cls_, qstr::weapon_dagger))
	{
		float ternary = QCPP_SEQ (cls_, qstr::weapon_axe) ? WID_AXE : WID_SWORD;
		float ternary_77502 = QCPP_SEQ (cls_, qstr::weapon_dagger) ? qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER) : 0.0f;
		bi::precache_model (Str (QI (qc::WeaponIdToModel (ternary, ternary_77502).bits ())));
		return;
	}
	G->vr_tut_precaching = 1.0f;
	int e = qc::VR_Tut_Make (cls_, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, xModel, glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
	G->vr_tut_precaching = 0.0f;
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
}

// vr_tutorial.qc:120
void trigger_vr_health_gate_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_vr_health_gate_touch);
	const Ent self = game::self ();
	float ternary;
	if (QCPP_SNE (E (G->other)->classname, qstr::player) || (E (G->other)->health <= 0.0f))
	{
		return;
	}
	if (self->health > 0.0f)
	{
		ternary = self->health;
	}
	else
	{
		ternary = E (G->other)->max_health;
	}
	float need = ternary;
	if (E (G->other)->health >= need)
	{
		G->activator = G->other;
		qc::SUB_UseTargets ();
		self.set (&qfields::touch, game::Fn (fnum::SUB_Null));
		self.set (&qfields::solid, qk::SOLID_NOT);
		self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	if ((G->time >= self->attack_finished) && QCPP_SNE (self->message, I (616)))
	{
		qc::centerprint (G->other, self->message);
		self.set (&qfields::attack_finished, G->time + 2.0f);
	}
}

/*QUAKED trigger_vr_health_gate (.5 .5 .5) ?
Quake VR: fires its "target" once, when the player touches it at full health (his max_health, or "health" if set: a
door that opens only then, as vrtutorial's). Below it, "message" is centerprinted (every 2 seconds while he stays in it).
*/
// vr_tutorial.qc:148
void trigger_vr_health_gate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_vr_health_gate);
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::trigger_vr_health_gate_touch));
}

// vr_tutorial.qc:158
float VR_Spawner_Alive (Ent xSpawner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Spawner_Alive);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (E (e)->vr_spawner == xSpawner);
		if (t0)
		{
			t1 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (e)->deadflag == qk::DEAD_NO;
		}
		if (QF (t0) && t1)
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_tutorial.qc:172
void VR_Spawner_Rouse (Ent xSpawner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Spawner_Rouse);
	int p = E (xSpawner)->vr_spawn_by.ofs ();
	if (QCPP_SNE (E (p)->classname, qstr::player) || (E (p)->health <= 0.0f) ||
	    (float)((int)E (p)->flags & (int)qk::FL_NOTARGET))
	{
		return;
	}
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((E (e)->vr_spawner == xSpawner) && (float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f) &&
		    (E (e)->enemy == G->world) && E (e)->th_run.bits () && (E (e)->takedamage != qk::DAMAGE_NO))
		{
			const SelfScope selfScope {Ent (e)};
			game::self ().set (&qfields::enemy, Ent (p));
			qc::FoundTarget (game::self ());
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// vr_tutorial.qc:200
void VR_Spawner_Unstrand (Ent xSpawner)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Spawner_Unstrand);
	float t2 = F (80793); // (read before written on a path: the VM's slot)
	int p = E (xSpawner)->vr_spawn_by.ofs ();
	glm::vec3 org = E (xSpawner)->origin;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int t1 = QI (E (e)->vr_spawner != xSpawner);
		if (!t1)
		{
			t2 = !(float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		}
		t1 = QI (QF (t1) || t2);
		if (!t1)
		{
			t2 = E (e)->health <= 0.0f;
		}
		t1 = QI (QF (t1) || t2);
		if (!t1)
		{
			t2 = E (e)->deadflag != qk::DEAD_NO;
		}
		if (QF (t1) || t2)
		{
		}
		else
		{
			t2 = org.z - 64.0f;
			float seen = E (e)->origin.z >= t2;
			t1 = QI (!seen);
			if (t1)
			{
				t2 = QCPP_SEQ (E (p)->classname, qstr::player);
			}
			t1 = QI (QF (t1) && t2);
			if (t1)
			{
				t2 = E (p)->health > 0.0f;
			}
			if (QF (t1) && t2)
			{
				bi::traceline (E (e)->origin + E (e)->view_ofs, E (p)->origin + E (p)->view_ofs, 1.0f, Ent (e));
				seen = G->trace_fraction == 1.0f;
			}
			if (seen || !E (e)->vr_spawn_seen)
			{
				Ent (e).set (&qfields::vr_spawn_seen, G->time);
			}
			else if ((G->time - E (e)->vr_spawn_seen) < qk::VR_SPAWNER_STRANDED)
			{
			}
			else
			{
				float clear = 1.0f;
				RadiusList inRange (org, 40.0f);
				int o = inRange.next ();
				while (frame.turn () && o)
				{
					t1 = QI (o != e);
					if (t1)
					{
						t2 = ((float)((int)E (o)->flags & (int)qk::FL_MONSTER) && (E (o)->health > 0.0f)) ||
						     QCPP_SEQ (E (o)->classname, qstr::player);
					}
					if (QF (t1) && t2)
					{
						clear = 0.0f;
					}
					o = inRange.next ();
				}
				if (!QI (clear))
				{
				}
				else
				{
					bi::dprint (bi::sprintf (qstr::spawner_s_its_s_stranded_out,
					                         E (xSpawner)->targetname.bits (),
					                         E (e)->classname.bits (),
					                         E (e)->origin,
					                         org));
					qc::spawn_tfog (E (e)->origin);
					bi::setorigin (Ent (e), org);
					Ent (e).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					t1 = QI (E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_ONGROUND));
					t2 = QF (QCPP_ADDRESS (e, fld::flags, 191143));
					QCPP_STOREP (QI (t2), t1);
					qc::spawn_tfog (org);
					Ent (e).set (&qfields::vr_spawn_seen, G->time);
				}
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// vr_tutorial.qc:249
void VR_Spawner_Make ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Spawner_Make);
	int sp = G->self.ofs ();
	glm::vec3 org = E (sp)->origin;
	RadiusList inRange (org, 40.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if ((t0 && (t0 != 0.0f) && (E (e)->health > 0.0f)) || QCPP_SEQ (E (e)->classname, qstr::player))
		{
			return;
		}
		e = inRange.next ();
	}
	G->self = Ent (bi::spawn ().ofs ());
	game::self ().set (&qfields::spawnflags, 0.0f);
	game::self ().set (&qfields::angles, E (sp)->angles);
	bi::setorigin (G->self, org);
	if (E (sp)->weapon == 0.0f && E (sp)->vr_spawn_arm != 0.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_vr_grunt);
		game::self ().set (&qfields::weapon, E (sp)->vr_spawn_arm);
		qc::monster_vr_grunt ();
	}
	else
	{
		qc::VR_EnemyDispenser_Spawn (E (sp)->weapon);
	}
	bi::setorigin (G->self, org);
	game::self ().set (&qfields::vr_spawner, Ent (sp));
	G->self = Ent (sp);
	qc::spawn_tfog (org);
	Ent (sp).set (&qfields::vr_spawn_left, E (sp)->vr_spawn_left + -1.0f);
	int t90 = qc::VR_EnemyDispenser_Model (E (sp)->weapon).id ();
	bi::dprint (bi::sprintf (qstr::spawner_s_made_a_s_at, E (sp)->targetname.bits (), QF (t90), org, E (sp)->vr_spawn_left));
}

// vr_tutorial.qc:285
void func_vr_spawner_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_spawner_think);
	const Ent self = game::self ();
	QSETF (G->self, fld::nextthink, 191226, G->time + 0.25f);
	if ((self->vr_spawn_left > 0.0f) && (G->time >= self->attack_finished))
	{
		float before = self->vr_spawn_left;
		qc::VR_Spawner_Make ();
		if (self->vr_spawn_left < before)
		{
			self.set (&qfields::attack_finished, G->time + self->wait);
		}
	}
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		qc::VR_Spawner_Rouse (G->self);
	}
	qc::VR_Spawner_Unstrand (G->self);
	int t1 = QI (self->vr_spawn_armed);
	if ((self->vr_spawn_left <= 0.0f) && QF (t1) && (qc::VR_Spawner_Alive (G->self) == 0.0f))
	{
		self.set (&qfields::vr_spawn_armed, 0.0f);
		self.set (&qfields::nextthink, 0.0f);
		G->activator = self->vr_spawn_by;
		bi::dprint (bi::sprintf (qstr::spawner_s_all_dead_fires_s, self->targetname.bits (), self->target.bits ()));
		qc::SUB_UseTargets ();
	}
}

// vr_tutorial.qc:312
void func_vr_spawner_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_spawner_use);
	if ((float)((int)self->spawnflags & (int)1.0f) && (self->vr_spawn_left > 0.0f || qc::VR_Spawner_Alive (self) > 0.0f))
	{
		if (QCPP_SEQ (E (G->activator)->classname, qstr::player) && QCPP_SNE (self->message, I (616)))
		{
			qc::centerprint (G->activator, self->message);
		}
		return;
	}
	if (QCPP_SEQ (E (G->activator)->classname, qstr::player))
	{
		self.set (&qfields::vr_spawn_by, G->activator);
	}
	else if (self->vr_spawn_by == G->world)
	{
		bi::find (G->world, fld::classname, qstr::player);
		self.set (&qfields::vr_spawn_by, Ent (I (OFS_RETURN)));
	}
	self.set (&qfields::vr_spawn_left, self->vr_spawn_left + self->count);
	self.set (&qfields::vr_spawn_armed, 1.0f);
	self.set (&qfields::think, game::Fn (fnum::func_vr_spawner_think));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

/*QUAKED func_vr_spawner (1 0.4 0.2) (-16 -16 -24) (16 16 40) ONE_AT_A_TIME ANGRY
Quake VR: makes monsters here when used, with a teleporter's flash: "weapon" which kind (as func_enemy_dispenser's: 0
grunt, 1 ogre, 2 zombie, 7 dog, 8 enforcer...; with "weapon" 0, "vr_spawn_arm" makes armed grunts holding that weapon,
monster_vr_grunt's codes: 2 an axe, 13 a sword...), "count" how many a use makes (default 1), "wait" the seconds between
them (default 0.5; one waits while something stands on the spot), "angle" the way they face. "target" is fired (the
user the activator) once every monster of its latest use is dead: chain waves with trigger_counter and trigger_relay.
ONE_AT_A_TIME: a use while one of its monsters lives makes none ("message" centerprinted to the player who used it).
ANGRY: they go for the player who used it at once.
One stranded more than 64 units below the spot it came in at, out of the player's sight for 10 seconds (a pit it can't
climb out of), comes back to that spot.
*/
// vr_tutorial.qc:347
void func_vr_spawner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_spawner);
	if (self->weapon < 5.0f)
	{
		qc::monster_army_precache ();
		qc::monster_ogre_precache ();
		qc::monster_zombie_precache ();
		qc::monster_shambler_precache ();
		qc::monster_wizard_precache ();
	}
	else
	{
		int mdl = qc::VR_EnemyDispenser_Model (self->weapon).id ();
		float t0 = QCPP_SNE (mdl, I (616));
		if (QI (t0))
		{
			bi::fileexists (Str (mdl));
		}
		if (t0 && F (OFS_RETURN))
		{
			// (its other models and sounds: vr_probe.qc, as a dispenser's)
			bi::precache_model (Str (mdl));
		}
	}
	if (self->count <= 0.0f)
	{
		self.set (&qfields::count, 1.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 0.5f);
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::use, game::Fn (fnum::func_vr_spawner_use));
}

// vr_tutorial.qc:381
void func_vr_target_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_target_die);
	const Ent self = game::self ();
	glm::vec3 mid = (self->absmin + self->absmax) * 0.5f;
	glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((G->damage_inflictor != G->world) && (G->damage_inflictor != G->self))
	{
		dir = qbi::normalize (mid - ((E (G->damage_inflictor)->absmin + E (G->damage_inflictor)->absmax) * 0.5f));
	}
	G->activator = G->damage_attacker;
	qc::SUB_UseTargets ();
	float k = qbi::floor (qbi::random () * 3.0f);
	// sound(self, CHAN_AUTO, k < 1 ? "vr/crate_break1.wav" : (k < 2 ? "vr/crate_break2.wav" : "vr/crate_break3.wav"),
	int ternary = k < 1.0f ? qstr::vr_crate_break1_wav.id ()
	                       : (k < 2.0f ? qstr::vr_crate_break2_wav.id () : qstr::vr_crate_break3_wav.id ());
	float t91 = qc::VR_Crate_Volume (1.0f, qbi::cvar_hget (G->cvarh_vr_crate_break_volume));
	qc::sound (G->self, 0.0f, Str (ternary), t91, qk::ATTN_NORM);
	bi::particle2 (mid, dir, qk::QVR_PARTICLE_PRESET_WOODDUST, 24.0f);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::th_die, game::Fn (fnum::SUB_Null));
	self.set (&qfields::solid, qk::SOLID_NOT);
	// (a small crate's splinters: VR_Crate_Pieces reads its kind, box and skin)
	self.set (&qfields::vr_cratekind, 1.0f);
	self.set (&qfields::skin, 2.0f);
	qc::VR_Crate_Pieces (G->self, mid, dir);
	self.set (&qfields::vr_cratekind, 0.0f);
	self.set (&qfields::model, G->string_null);
	self.set (&qfields::modelindex, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

/*QUAKED func_vr_target (0.8 0.5 0.2) ?
Quake VR: a target board (a brush) that breaks into splinters when it is shot, struck or blown up ("health", default
10), firing its "target" (the activator: what broke it). vrtutorial's firing range: a trigger_counter opens the way on.
*/
// vr_tutorial.qc:413
void func_vr_target (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_target);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	if (self->health <= 0.0f)
	{
		self.set (&qfields::health, 10.0f);
	}
	self.set (&qfields::max_health, self->health);
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	self.set (&qfields::th_die, game::Fn (fnum::func_vr_target_die));
}

// vr_tutorial.qc:436
void trap_vr_shooter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_vr_shooter_use);
	const Ent self = game::self ();
	int p = QCPP_SEQ (E (G->activator)->classname, qstr::player)
	            ? G->activator.ofs ()
	            : bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	// (his chest)
	glm::vec3 at = E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::dprint (bi::sprintf (qstr::trap_vr_shooter_s_a_s,
	                         self->targetname.bits (),
	                         self->style == 1.0f ? qstr::grenade.id () : qstr::spike.id (),
	                         at));
	if (self->style == 1.0f)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_grenade_wav, 1.0f, qk::ATTN_NORM);
		int g_ = bi::spawn ().ofs ();
		Ent (g_).set (&qfields::owner, G->self);
		Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		Ent (g_).set (&qfields::solid, qk::SOLID_BBOX);
		Ent (g_).set (&qfields::classname, qstr::ogre_grenade);
		float flight = 1.0f;
		Ent (g_).set (&qfields::velocity,
		              ((at - self->origin) * (1.0f / flight)) +
		                  (glm::vec3 (0.0f, 0.0f, 1.0f) * ((0.5f * qbi::cvar_hget (G->cvarh_sv_gravity)) * flight)));
		Ent (g_).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
		Ent (g_).set (&qfields::angles, bi::vectoangles (E (g_)->velocity));
		Ent (g_).set (&qfields::touch, game::Fn (fnum::OgreGrenadeTouch));
		float t90 = qc::VR_Grenade_Fuse ();
		Ent (g_).set (&qfields::nextthink, G->time + t90);
		Ent (g_).set (&qfields::think, game::Fn (fnum::OgreGrenadeExplode));
		bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
		bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (Ent (g_), self->origin);
		qc::VR_Grenade_Make (Ent (g_), game::Fn (fnum::OgreGrenadeExplode), E (g_)->nextthink - G->time, 0.0f);
		return;
	}
	glm::vec3 dir = qbi::normalize (at - self->origin);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
	int s = qc::launch_spike (self->origin, dir).ofs ();
	Ent (s).set (&qfields::velocity, dir * 500.0f);
	// (an enemy's shot though no monster fired it: a swing bats it back, VR_Deflect_IsProjectile)
	Ent (s).set (&qfields::vr_foeshot, 1.0f);
}

/*QUAKED trap_vr_shooter (0 .5 .8) (-8 -8 -8) (8 8 8)
Quake VR: when used, fires at the player who used it (single player: the player): "style" 0 a spike straight at him,
1 a grenade lobbed to come down at him a second later (the ogre's: catch it and throw it back). For batting and
catching practice (vrtutorial's lesson 13).
*/
// vr_tutorial.qc:482
void trap_vr_shooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_vr_shooter);
	bi::precache_model (qstr::progs_grenade_mdl);
	bi::precache_sound (qstr::weapons_grenade_wav);
	bi::precache_sound (qstr::weapons_spike2_wav);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::use, game::Fn (fnum::trap_vr_shooter_use));
}

// vr_tutorial.qc:496
float VR_Restock_Near (Ent xRestock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Restock_Near);
	float n = 0.0f;
	int cls_ = E (xRestock)->contents.id ();
	int cls2 = cls_;
	if (QCPP_SEQ (cls_, qstr::vr_debris_piece))
	{
		cls_ = qstr::vr_rock.id ();
		cls2 = qstr::vr_brick.id ();
	}
	float wid = 0.0f;
	// (the sword's kind bits: a dagger's, a knight's sword's none)
	float wkind = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
	float wflags = 0.0f;
	if (QCPP_SEQ (cls_, qstr::weapon_axe))
	{
		wid = WID_AXE;
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_knight_sword))
	{
		wid = WID_SWORD;
	}
	else if (QCPP_SEQ (cls_, qstr::weapon_dagger))
	{
		wid = WID_SWORD;
		wflags = wkind;
	}
	if (wid != 0.0f)
	{
		cls_ = qstr::thrown_weapon.id ();
		cls2 = cls_;
	}
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((QCPP_SEQ (E (e)->classname, cls_) || QCPP_SEQ (E (e)->classname, cls2)) && E (e)->modelindex &&
		    QCPP_SNE (E (e)->model, I (616)) && (E (e)->solid != qk::SOLID_NOT) &&
		    (!wid || (E (e)->weapon == wid && (float)((int)E (e)->weaponflags & (int)wkind) == wflags)) &&
		    (qbi::vlen (((E (e)->absmin + E (e)->absmax) * 0.5f) - E (xRestock)->origin) <= E (xRestock)->distance))
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_tutorial.qc:530
void VR_Restock_Put ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Restock_Put);
	const Ent self = game::self ();
	float near_ = qc::VR_Restock_Near (G->self);
	if (qbi::cvar_hget (G->cvarh_developer) >= 2.0f)
	{
		bi::dprint (bi::sprintf (qstr::restock_g_s_near_v_of, near_, self->contents.bits (), self->origin, self->count));
	}
	if (near_ >= self->count)
	{
		return;
	}
	// (tutfix3, his words 2026-12-01: "regardless the swords should not spawn forever") Bounded whatever the count
	// matched: none made while `count` + VR_RESTOCK_PILE things of its class (a weapon's: any thrown weapon) lie within
	// its distance, e.g. a weapon spawned with other flags than the kind it counts (weapon_dagger's, before the fix).
	{
		const int cls_ = self->contents.id ();
		constexpr float VR_RESTOCK_PILE = 3.0f;
		float pile = 0.0f;
		for (int p = bi::nextent (G->world).ofs (); p; p = bi::nextent (Ent (p)).ofs ())
		{
			frame.loop ();
			const bool kind = QCPP_SEQ (E (p)->classname, cls_) || QCPP_SEQ (E (p)->classname, qstr::thrown_weapon);
			if (kind && E (p)->modelindex &&
			    qbi::vlen ((E (p)->absmin + E (p)->absmax) * 0.5f - self->origin) <= self->distance)
			{
				pile = pile + 1.0f;
			}
		}
		if (pile >= self->count + VR_RESTOCK_PILE)
		{
			return;
		}
	}
	int e = qc::VR_Tut_Make (self->contents, self->origin, self->contentsflags, self->model, self->angles).ofs ();
	if (e != G->world.ofs ())
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::items_itembk2_wav, 0.600000024f, qk::ATTN_NORM);
		bi::dprint (bi::sprintf (qstr::restock_a_new_s_at_v, self->contents.bits (), self->origin, near_));
		return;
	}
	bi::dprint (bi::sprintf (qstr::restock_a_new_s_at_v_2, self->contents.bits (), self->origin));
}

// vr_tutorial.qc:553
void func_vr_restock_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_restock_think);
	const Ent self = game::self ();
	qc::VR_Restock_Put ();
	self.set (&qfields::nextthink, G->time + self->wait);
}

// vr_tutorial.qc:559
void func_vr_restock_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_restock_use);
	QCPP_CALL (191721, 0, game::entry<qc::VR_Restock_Put>);
}

/*QUAKED func_vr_restock (0.3 0.8 1) (-8 -8 -8) (8 8 8)
Quake VR: keeps a supply going (single player). Every "wait" seconds (default 5; -1: only when used), when fewer than
"count" (default 1) of "contents" lie within "distance" (default 96) of it, it puts a new one here: item_shells,
item_spikes, item_rockets, item_cells, item_health, item_key1, item_key2, weapon_shotgun, weapon_supershotgun,
weapon_nailgun, weapon_supernailgun, vr_debris_piece (a rock or a brick: "model", e.g. progs/vr_rock3.mdl) or
vr_crate. "contentsflags": its spawnflags (item_health 1: the small kit). Its origin is the middle of the new one's
floor. Place one of them in the map as well (what it makes is precached by it).
*/
// vr_tutorial.qc:572
void func_vr_restock ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_vr_restock);
	const Ent self = game::self ();
	if (G->deathmatch || G->coop || QCPP_SEQ (self->contents, I (616)))
	{
		bi::remove (G->self);
		return;
	}
	bi::precache_sound (qstr::items_itembk2_wav);
	qc::VR_Tut_Precache (self->contents, self->model);
	if (self->count <= 0.0f)
	{
		self.set (&qfields::count, 1.0f);
	}
	if (self->distance <= 0.0f)
	{
		self.set (&qfields::distance, 96.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 5.0f);
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::use, game::Fn (fnum::func_vr_restock_use));
	if (self->wait > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::func_vr_restock_think));
		self.set (&qfields::nextthink, (G->time + self->wait) + qbi::random ());
	}
}

// vr_tutorial.qc:610
Str VR_Checkpoint_SaveName ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Checkpoint_SaveName);
	I (OFS_PARM0) = G->mapname.id ();
	I (OFS_PARM1) = qstr::checkpoint.id ();
	QCPP_BUILTIN (191772, 2, 9630); // strcat
	return Str (I (OFS_RETURN));
}

// vr_tutorial.qc:615
void VR_Checkpoint_Take (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Checkpoint_Take);
	if (self->vr_cp_taken != 0.0f)
	{
		return;
	}
	self.set (&qfields::vr_cp_taken, G->time + 0.00100000005f);
	self.set (&qfields::nextthink, 0.0f);
	bi::dprint (bi::sprintf (qstr::checkpoint_s_taken_at_g_nl, self->targetname.bits (), G->time));
	if ((float)((int)self->spawnflags & (int)qk::VR_CP_SAVE) && (!G->coop) && (!G->deathmatch))
	{
		Cbuf_AddText (va ("save %s\n", Cmd_Quote (qc::VR_Checkpoint_SaveName ().c_str ()))); // (its name is the map's)
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (QCPP_SNE (self->message, I (616)) && (p != G->world.ofs ()))
		{
			qc::centerprint (Ent (p), self->message);
		}
	}
}

// vr_tutorial.qc:636
void info_vr_checkpoint_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_vr_checkpoint_think);
	int t1 = QCPP_ADDRESS (self, fld::nextthink, 191818);
	QCPP_STOREP (t1, QI (G->time + 0.25f));
	RadiusList inRange (self->origin, self->distance);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t0 = QCPP_SEQ (E (e)->classname, qstr::player);
		if (QI (t0))
		{
			t1 = QI (E (e)->health > 0.0f);
		}
		if (t0 && QF (t1))
		{
			qc::VR_Checkpoint_Take (self);
			return;
		}
		e = inRange.next ();
	}
}

// vr_tutorial.qc:649
void info_vr_checkpoint_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_vr_checkpoint_use);
	QCPP_CALL (191837, 0, game::entrySelf<qc::VR_Checkpoint_Take>);
}

/*QUAKED info_vr_checkpoint (0.3 1 0.3) (-16 -16 -24) (16 16 32)
Quake VR: where a player who dies comes back (single player), instead of the level restarting: taken when he comes
within "distance" (default 96) of it, or when it is used. He comes back at the latest one taken, facing its "angle",
with a new life (the level's starting items and health; the keys he holds kept), the level as he left it. No
checkpoint taken: the level restarts, as Quake's.
SAVE: taken, the game is saved ("<map>_checkpoint", written over each time) and "message" centerprinted; while it is the
latest one taken, a death loads that save (the level as it was then: a fight after it starts again) instead.
*/
// vr_tutorial.qc:662
void info_vr_checkpoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_vr_checkpoint);
	if (self->distance <= 0.0f)
	{
		self.set (&qfields::distance, 96.0f);
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::use, game::Fn (fnum::info_vr_checkpoint_use));
	self.set (&qfields::think, game::Fn (fnum::info_vr_checkpoint_think));
	self.set (&qfields::nextthink, (G->time + 0.5f) + (qbi::random () * 0.25f));
}

// vr_tutorial.qc:676
Ent VR_Checkpoint_Latest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Checkpoint_Latest);
	int best = G->world.ofs ();
	int e = bi::find (G->world, fld::classname, qstr::info_vr_checkpoint).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->vr_cp_taken && (best == G->world.ofs () || E (e)->vr_cp_taken > E (best)->vr_cp_taken))
		{
			best = e;
		}
		e = bi::find (Ent (e), fld::classname, qstr::info_vr_checkpoint).ofs ();
	}
	return Ent (best);
}

// vr_tutorial.qc:690
float VR_Checkpoint_Respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Checkpoint_Respawn);
	int cp = qc::VR_Checkpoint_Latest ().ofs ();
	if ((G->coop || G->deathmatch) || (cp == G->world.ofs ()))
	{
		return 0.0f;
	}
	int save = bi::strcat (Str (QI (qc::VR_Checkpoint_SaveName ().bits ())), qstr::sav).id ();
	float t0 = (float)((int)E (cp)->spawnflags & (int)qk::VR_CP_SAVE);
	if (t0 != 0.0f)
	{
		bi::fileexists (Str (save));
	}
	if (t0 && F (OFS_RETURN))
	{
		// (asked once: the load comes on the next frame's commands)
		if (!QI (G->vr_cp_loading))
		{
			G->vr_cp_loading = 1.0f;
			bi::dprint (bi::sprintf (qstr::checkpoint_s_loading_s_nl, E (cp)->targetname.bits (), save));
			Cbuf_AddText (va ("load %s\n", Cmd_Quote (qc::VR_Checkpoint_SaveName ().c_str ()))); // (its name is the map's)
		}
		return 1.0f;
	}
	// float keys = self.items & (IT_KEY1 | IT_KEY2);
	float keys = (float)((int)E (G->self)->items & (int)393216.0f);
	qc::SetNewParms ();
	qc::PutClientInServer ();
	game::self ().set (&qfields::items, (float)((int)E (G->self)->items | (int)keys));
	bi::dprint (bi::sprintf (qstr::checkpoint_back_at_v_nl, E (G->self)->origin));
	return 1.0f;
}

// vr_tutorial.qc:724
void target_vr_music_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_music_use);
	float ternary;
	float want = self->sounds;
	if (QCPP_SNE (self->music_folder, qstr::empty) && want)
	{
		want = bi::campaignmusic (self->music_folder, self->sounds);
		if (!QI (want))
		{
			bi::dprint (bi::sprintf (qstr::music_no_s_track_g_unchanged, self->music_folder.bits (), self->sounds, G->time));
			return;
		}
	}
	G->vr_music_track = want;
	if (want != 0.0f)
	{
		ternary = want;
	}
	else
	{
		ternary = E (G->world)->sounds;
	}
	float track = ternary;
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	qc::WriteByte (to::everyone (), track);
	qc::WriteByte (to::everyone (), track);
	bi::dprint (bi::sprintf (qstr::music_track_g_at_g_nl, track, G->time));
}

/*QUAKED target_vr_music (0.6 0.3 1) (-8 -8 -8) (8 8 8)
Quake VR: when used, the music changes to CD track "sounds" (as worldspawn's "sounds": 2 to 11 are Quake's own), or
back to the map's own track with "sounds" 0. The tracks play from the player's own Quake (its music folders), at his
music volume; none there: silence, as the map's own. A saved game keeps the track. With "music_folder" (a campaign's
folder: "hipnotic", "rogue", "dopa", "mg1", "mg3", "id1") "sounds" is that campaign's own track (2 to 15), whatever
the game; when the player's Quake has no such track the music is left as it is.
*/
// vr_tutorial.qc:753
void target_vr_music (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_music);
	self.set (&qfields::use, game::Fn (fnum::target_vr_music_use));
}

// vr_tutorial.qc:761
void target_vr_message_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_message_think);
	float sent = 0.0f;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if ((float)((int)E (p)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			bi::viewmessage (Ent (p), self->message, self->wait);
			qc::sound (Ent (p), qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
			sent = 1.0f;
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	if (sent != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::message_sent_at_g_for_g, G->time, self->wait));
		// (kept, not removed: the edicts the game spawns later stay where they were)
		self.set (&qfields::nextthink, 0.0f);
		return;
	}
	// no player yet
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_tutorial.qc:783
void target_vr_message_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_message_use);
	self.set (&qfields::think, game::Fn (fnum::target_vr_message_think));
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

/*QUAKED target_vr_message (0.6 0.3 1) (-8 -8 -8) (8 8 8)
Quake VR: a message ("message") floating in the middle of every player's view (at eye level, as VR Calibration's text;
not in the wrist's hologram) for "wait" seconds (default 8), not a centre print's 2; on a flat screen a centre print held
that long. No new tip shows until it is gone. Shown when used, or with no "targetname" by itself
"delay" seconds (default 1) after the map starts.
*/
// vr_tutorial.qc:795
void target_vr_message (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_vr_message);
	float ternary;
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 8.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::target_vr_message_use));
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		self.set (&qfields::think, game::Fn (fnum::target_vr_message_think));
		if (self->delay > 0.0f)
		{
			ternary = self->delay;
		}
		else
		{
			ternary = 1.0f;
		}
		self.set (&qfields::nextthink, G->time + ternary);
	}
}

// vr_tutorial.qc:816
void VR_Tutorial_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tutorial_Frame);
	if (QI (QCPP_SNE (G->mapname, qstr::vrtutorial)))
	{
		return;
	}
	float n = qbi::cvar_hget (G->cvarh_vr_tutorial_goto);
	if (!QI (G->vr_tut_goto_ready))
	{
		G->vr_tut_goto_ready = 1.0f;
		G->vr_tut_goto_seen = n;
		return;
	}
	if (n == G->vr_tut_goto_seen)
	{
		return;
	}
	G->vr_tut_goto_seen = n;
	bi::sprintf (qstr::cp_g, n);
	int cp = bi::find (G->world, fld::targetname, Str (QI (F (OFS_RETURN)))).ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if ((cp == G->world.ofs ()) || (p == G->world.ofs ()))
	{
		return;
	}
	{
		const SelfScope selfScope {Ent (cp)};
		qc::VR_Checkpoint_Take (game::self ());
	}
	bi::setorigin (Ent (p), E (cp)->origin);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (p).set (&qfields::angles, E (cp)->angles);
	Ent (p).set (&qfields::fixangle, 1.0f);
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND));
	bi::dprint (bi::sprintf (qstr::tutorial_to_lesson_g_at_v, n, E (cp)->origin));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
