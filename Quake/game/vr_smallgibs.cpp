// vr_smallgibs.cpp -- the game code of QuakeC's vr_smallgibs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_smallgibs.h"
#include "decls/combat.h"
#include "vr_gibblast.h"
#include "decls/player.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_smallgibs.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr_dmgflags.h"
#include "../vr/cvars/vr_cvars_smallgibs.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int vr_sgib_ring = 8719;
constexpr int VR_SGIB_INFLICTORS_ = 9271;
constexpr int VR_SGIB_INFLICTOR_KINDS_ = 9284;
constexpr int VR_SGIB_NAMES_ = 9298;
constexpr int VR_SGIB_CDMG_ = 9307;
} // namespace g
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SmallGib_Precache = 1609;
constexpr int VR_Gib_SquishSound = 1610;
constexpr int VR_Gib_Squish = 1611;
constexpr int VR_SmallGib_RockSize = 1612;
constexpr int VR_SmallGib_SlotLive = 1613;
constexpr int VR_SmallGib_Count = 1614;
constexpr int VR_SmallGib_TrimOld = 1615;
constexpr int VR_SmallGib_Compact = 1616;
constexpr int VR_SmallGib_Remove = 1617;
constexpr int VR_SmallGib_MakeRoom = 1618;
constexpr int VR_SmallGib_Touch = 1619;
constexpr int VR_SmallGib_Rigid = 1620;
constexpr int VR_SmallGib_SpawnAs = 1621;
constexpr int VR_SmallGib_Spawn = 1622;
constexpr int VR_SmallGib_Tag = 1623;
constexpr int VR_SmallGib_Think = 1624;
constexpr int VR_SmallGib_Bleeds = 1625;
constexpr int VR_SmallGib_Mult = 1626;
constexpr int VR_SmallGib_Times = 1627;
constexpr int VR_SmallGib_CarryMults = 1628;
constexpr int VR_SmallGib_Kind = 1629;
constexpr int VR_SmallGib_KindName = 1630;
constexpr int VR_SmallGib_KindMult = 1631;
constexpr int VR_Corpse_DamageKind = 1632;
constexpr int VR_Corpse_DamageKindName = 1633;
constexpr int VR_Corpse_DamageKindMult = 1634;
constexpr int VR_SmallGib_Situation = 1635;
constexpr int VR_SmallGib_SitName = 1636;
constexpr int VR_SmallGib_SitMult = 1637;
constexpr int VR_SmallGib_Chance = 1638;
constexpr int VR_SmallGib_Where = 1639;
constexpr int VR_SmallGib_Fling = 1640;
constexpr int VR_SmallGib_Tear = 1641;
constexpr int VR_SmallGib_Roll = 1642;
constexpr int VR_SmallGib_Hit = 1643;
constexpr int VR_SmallGib_BlastBegin = 1644;
constexpr int VR_SmallGib_Pellet = 1645;
constexpr int VR_SmallGib_BlastEnd = 1646;
constexpr int VR_SmallGib_Gibbed = 1647;
constexpr int VR_SmallGib_Burst = 1648;
constexpr int VR_SmallGib_BurstOf = 1649;
constexpr int VR_SmallGib_Brains = 1650;
constexpr int VR_SmallGib_Stomp = 1651;
constexpr int SUB_Null = 879;
constexpr int VR_Tooth_Touch = 3512;
constexpr int hknight_die = 5392;
constexpr int knight_die = 5601;
constexpr int VR_Decap_ZombieDie = 3376;
constexpr int demon_die = 5008;
constexpr int dog_die = 5105;
constexpr int enf_die = 5227;
constexpr int f_death1 = 5293;
constexpr int fish_die = 5314;
constexpr int ogre_die = 5749;
constexpr int shalrath_die = 5882;
constexpr int sham_die = 5985;
constexpr int army_die = 6102;
constexpr int wiz_die = 6247;
constexpr int zombie_die = 6456;
constexpr int gremlin_die = 6931;
constexpr int scourge_die = 7032;
constexpr int eel_death = 7301;
constexpr int mummy_die = 7919;
constexpr int rknight_die = 8626;
constexpr int supsham_die = 8922;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_head_gib_burst {55261}; // "a head gib burst"
constexpr game::StrImm a_head_pop {55260}; // "a head pop"
constexpr game::StrImm bash {54549}; // "bash"
constexpr game::StrImm blades {55228}; // "blades"
constexpr game::StrImm blunt {55229}; // "blunt"
constexpr game::StrImm brain_chunks {55257}; // "brain chunks"
constexpr game::StrImm burst {54220}; // "burst"
constexpr game::StrImm buzzsaw {53699}; // "buzzsaw"
constexpr game::StrImm chainsaw {55232}; // "chainsaw"
constexpr game::StrImm corpse_gibbing {55243}; // "corpse gibbing"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm explosions {55231}; // "explosions"
constexpr game::StrImm fire {55238}; // "fire"
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm gibbing {55242}; // "gibbing"
constexpr game::StrImm guns {55240}; // "guns"
constexpr game::StrImm lightning {55236}; // "lightning"
constexpr game::StrImm melee {55239}; // "melee"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm nails {54057}; // "nails"
constexpr game::StrImm other {55226}; // "other"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_gib_brain1_mdl {55193}; // "progs/gib_brain1.mdl"
constexpr game::StrImm progs_gib_brain2_mdl {55194}; // "progs/gib_brain2.mdl"
constexpr game::StrImm progs_gib_brain3_mdl {55195}; // "progs/gib_brain3.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm progs_vr_rock4_mdl {55056}; // "progs/vr_rock4.mdl"
constexpr game::StrImm progs_vr_rock5_mdl {55057}; // "progs/vr_rock5.mdl"
constexpr game::StrImm progs_vr_tooth_mdl {55196}; // "progs/vr_tooth.mdl"
constexpr game::StrImm props {55230}; // "props"
constexpr game::StrImm quad {55249}; // ", quad"
constexpr game::StrImm sgibtrace_g_3f_s_quake_touch {55204}; // "sgibtrace: #%g %.3f s: Quake touch with %s, %.0f u/s\n"
constexpr game::StrImm sgibtrace_g_made_at_v_situation {55207}; // "sgibtrace: #%g made at %v (situation %g), %.0f u/s (%v), ..."
constexpr game::StrImm shots {55227}; // "shots"
constexpr game::StrImm small_gibs {55258}; // "small gibs"
constexpr game::StrImm smallgib_a_gib_burst_d_nl {55255}; // "smallgib: a gib burst: %d\n"
constexpr game::StrImm smallgib_a_rock_s_size_1f {55198}; // "smallgib: a rock's size %.1f units\n"
constexpr game::StrImm smallgib_brains_d_s_nl {55259}; // "smallgib: brains: %d (%s)\n"
constexpr game::StrImm smallgib_d_faded_away_nl {55214}; // "smallgib: #%d faded away\n"
constexpr game::StrImm smallgib_d_popped_underfoot_landed_at {55263}; // "smallgib: %d popped underfoot (landed at %.0f u/s)\n"
constexpr game::StrImm smallgib_d_removed_the_most_is {55203}; // "smallgib: #%d removed (the most is %d)\n"
constexpr game::StrImm smallgib_s_gibbed_d_s_nl {55251}; // "smallgib: %s gibbed: %d (%s)\n"
constexpr game::StrImm smallgib_s_hit_for_1f_s {55248}; // "smallgib: %s hit for %.1f (%s%s, %s): chance %.2f, %d\n"
constexpr game::StrImm smallgib_s_s_s_x_2f {55256}; // "smallgib: %s's %s x%.2f: %d\n"
constexpr game::StrImm smallgib_s_s_small_gibs_x {55250}; // "smallgib: %s's small gibs x%.2f\n"
constexpr game::StrImm thrown {55241}; // "thrown"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
constexpr game::StrImm vr_squish1_wav {55185}; // "vr/squish1.wav"
constexpr game::StrImm vr_squish2_wav {55186}; // "vr/squish2.wav"
constexpr game::StrImm vr_squish3_wav {55187}; // "vr/squish3.wav"
constexpr game::StrImm vr_squish4_wav {55188}; // "vr/squish4.wav"
constexpr game::StrImm vr_squish_s1_wav {55189}; // "vr/squish_s1.wav"
constexpr game::StrImm vr_squish_s2_wav {55190}; // "vr/squish_s2.wav"
constexpr game::StrImm vr_squish_s3_wav {55191}; // "vr/squish_s3.wav"
constexpr game::StrImm vr_squish_s4_wav {55192}; // "vr/squish_s4.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_smallgibs.qc:104
void VR_SmallGib_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Precache);
	// a gib landing or sticking (make_sounds.py)
	bi::precache_sound (qstr::vr_squish1_wav);
	bi::precache_sound (qstr::vr_squish2_wav);
	bi::precache_sound (qstr::vr_squish3_wav);
	bi::precache_sound (qstr::vr_squish4_wav);
	// a small gib's
	bi::precache_sound (qstr::vr_squish_s1_wav);
	bi::precache_sound (qstr::vr_squish_s2_wav);
	bi::precache_sound (qstr::vr_squish_s3_wav);
	bi::precache_sound (qstr::vr_squish_s4_wav);
	// brain chunks (make_brains.py)
	bi::precache_model (qstr::progs_gib_brain1_mdl);
	bi::precache_model (qstr::progs_gib_brain2_mdl);
	bi::precache_model (qstr::progs_gib_brain3_mdl);
	// teeth (make_teeth.py, vr_teeth.qc)
	bi::precache_model (qstr::progs_vr_tooth_mdl);
}

// vr_smallgibs.qc:120
Str VR_Gib_SquishSound (float xSmall)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_SquishSound);
	int ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	float k = qbi::floor (qbi::random () * 4.0f);
	if (xSmall != 0.0f)
	{
		if (k < 1.0f)
		{
			ternary = qstr::vr_squish_s1_wav.id ();
			return Str (ternary);
		}
		if (k < 2.0f)
		{
			ternary_77502 = qstr::vr_squish_s2_wav.id ();
		}
		else
		{
			if (k < 3.0f)
			{
				ternary_77503 = qstr::vr_squish_s3_wav.id ();
			}
			else
			{
				ternary_77503 = qstr::vr_squish_s4_wav.id ();
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
		return Str (ternary);
	}
	if (k < 1.0f)
	{
		ternary_77504 = qstr::vr_squish1_wav.id ();
		return Str (ternary_77504);
	}
	if (k < 2.0f)
	{
		ternary_77505 = qstr::vr_squish2_wav.id ();
	}
	else
	{
		if (k < 3.0f)
		{
			ternary_77506 = qstr::vr_squish3_wav.id ();
		}
		else
		{
			ternary_77506 = qstr::vr_squish4_wav.id ();
		}
		ternary_77505 = ternary_77506;
	}
	ternary_77504 = ternary_77505;
	return Str (ternary_77504);
}

// vr_smallgibs.qc:132
void VR_Gib_Squish (Ent g_, float xVolume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Squish);
	if (E (g_)->vr_sgib != 0.0f)
	{
		qc::VR_SoundVaried (g_, qk::CHAN_AUTO, qc::VR_Gib_SquishSound (1.0f), xVolume * 0.600000024f, qk::ATTN_NORM);
		return;
	}
	qc::VR_SoundVaried (g_,
	                    0.0f,
	                    Str (qbi::random () < 0.25f ? qstr::zombie_z_miss_wav.id ()
	                                                : qc::VR_Gib_SquishSound (qk::CHAN_AUTO).id ()),
	                    xVolume,
	                    qk::ATTN_NORM);
}

// vr_smallgibs.qc:143
float VR_SmallGib_RockSize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_RockSize);
	int ternary;
	if (G->vr_sgib_rocksize <= 0.0f)
	{
		int t = bi::spawn ().ofs ();
		float sum = 0.0f;
		float k = 1.0f;
		while (frame.turn () && (k <= 5.0f))
		{
			if (k == 1.0f)
			{
				ternary = qstr::progs_vr_rock1_mdl.id ();
			}
			else
			{
				ternary = k == 2.0f
				              ? qstr::progs_vr_rock2_mdl.id ()
				              : (k == 3.0f ? qstr::progs_vr_rock3_mdl.id ()
				                           : (k == 4.0f ? qstr::progs_vr_rock4_mdl.id () : qstr::progs_vr_rock5_mdl.id ()));
			}
			bi::setmodel (Ent (t), Str (ternary));
			glm::vec3 v0 = bi::modelbounds (Ent (t), 1.0f);
			glm::vec3 d = v0 - bi::modelbounds (Ent (t), 0.0f);
			sum = sum + qbi::max_ (d.x, qbi::max_ (d.y, d.z));
			k = k + 1.0f;
		}
		bi::remove (Ent (t));
		G->vr_sgib_rocksize = qbi::max_ (1.0f, sum / 5.0f);
		bi::dprint (bi::sprintf (qstr::smallgib_a_rock_s_size_1f, G->vr_sgib_rocksize));
	}
	return G->vr_sgib_rocksize * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_world_scale));
}

// vr_smallgibs.qc:172
float VR_SmallGib_SlotLive (float xSlot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_SlotLive);
	float id = game::at (G->vr_sgib_ringid, xSlot);
	if (id <= 0.0f)
	{
		return 0.0f;
	}
	int e = game::at (G->vr_sgib_ring, xSlot);
	return (e != G->world.ofs ()) && (E (e)->vr_sgib_id == id);
}

// vr_smallgibs.qc:183
float VR_SmallGib_Count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Count);
	float n = 0.0f;
	float k = 0.0f;
	while (frame.turn () && (k < G->vr_sgib_used))
	{
		if (qc::VR_SmallGib_SlotLive ((float)((int)(G->vr_sgib_head + k) & (int)255.0f)) != 0.0f)
		{
			n = n + 1.0f;
		}
		k = k + 1.0f;
	}
	return n;
}

// vr_smallgibs.qc:197
void VR_SmallGib_TrimOld ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TrimOld);
	float t1 = F (80424); // (read before written on a path: the VM's slot)
	while (frame.turn ())
	{
		float t0 = G->vr_sgib_used > 0.0f;
		if (QI (t0))
		{
			t1 = !qc::VR_SmallGib_SlotLive (G->vr_sgib_head);
		}
		if (!(t0 && t1))
			break;
		game::ref (G->vr_sgib_ringid, G->vr_sgib_head) = 0.0f;
		G->vr_sgib_head = (float)((int)(G->vr_sgib_head + 1.0f) & (int)255.0f);
		G->vr_sgib_used = G->vr_sgib_used + -1.0f;
	}
}

// vr_smallgibs.qc:208
void VR_SmallGib_Compact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Compact);
	float n = 0.0f;
	float k = 0.0f;
	while (frame.turn () && (k < G->vr_sgib_used))
	{
		float s = (float)((int)(G->vr_sgib_head + k) & (int)255.0f);
		if (qc::VR_SmallGib_SlotLive (s) != 0.0f)
		{
			float d = (float)((int)(G->vr_sgib_head + n) & (int)255.0f);
			if (d != s)
			{
				I (OFS_RETURN) = game::at (G->vr_sgib_ring, s);
				game::ref (G->vr_sgib_ring, d) = QI (F (OFS_RETURN));
				F (OFS_RETURN) = game::at (G->vr_sgib_ringid, s);
				game::ref (G->vr_sgib_ringid, d) = F (OFS_RETURN);
				game::ref (G->vr_sgib_ringid, s) = 0.0f;
			}
			n = n + 1.0f;
		}
		else
		{
			game::ref (G->vr_sgib_ringid, s) = 0.0f;
		}
		k = k + 1.0f;
	}
	G->vr_sgib_used = n;
}

// vr_smallgibs.qc:234
void VR_SmallGib_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Remove);
	qc::VR_Carry_Forget (g_);
	if (E (g_)->vr_sgib_id != 0.0f)
	{
		G->vr_sgib_live = qbi::max_ (0.0f, G->vr_sgib_live - 1.0f);
	}
	g_.set (&qfields::vr_sgib_id, 0.0f);
	g_.set (&qfields::think2, game::Fn (fnum::SUB_Null));
	g_.set (&qfields::nextthink2, 0.0f);
	bi::remove (g_);
}

// vr_smallgibs.qc:249
float VR_SmallGib_MakeRoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_MakeRoom);
	float most = qbi::min_ (256.0f, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_max)));
	qc::VR_SmallGib_TrimOld ();
	float live = G->vr_sgib_live;
	if ((live >= most) && (G->vr_sgib_counted != G->time))
	{
		// (the truth, once a frame: some went other ways)
		live = qc::VR_SmallGib_Count ();
		G->vr_sgib_counted = G->time;
	}
	while (frame.turn () && (live >= most))
	{
		float oldest = -1.0f;
		float k = 0.0f;
		while (frame.turn () && (k < G->vr_sgib_used) && (oldest < 0.0f))
		{
			float s = (float)((int)(G->vr_sgib_head + k) & (int)255.0f);
			float t0 = qc::VR_SmallGib_SlotLive (s);
			float t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (game::at (G->vr_sgib_ring, s))->carry_player.bits ();
				t1 = QI (t1) == G->world.ofs ();
			}
			if (t0 && t1)
			{
				oldest = s;
			}
			k = k + 1.0f;
		}
		if (oldest < 0.0f)
		{
			G->vr_sgib_live = live;
			return -1.0f;
		}
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			float t91 = game::at (G->vr_sgib_ringid, oldest);
			bi::dprint (bi::sprintf (qstr::smallgib_d_removed_the_most_is, t91, most));
		}
		qc::VR_SmallGib_Remove (Ent (QI (F (g::vr_sgib_ring + game::arrayIndex (oldest, 256)))));
		game::ref (G->vr_sgib_ringid, oldest) = 0.0f;
		live = live + -1.0f;
		qc::VR_SmallGib_TrimOld ();
	}
	G->vr_sgib_live = live;
	if (G->vr_sgib_used >= 256.0f)
	{
		qc::VR_SmallGib_Compact ();
		if (G->vr_sgib_used >= 256.0f)
		{
			return -1.0f;
		}
	}
	float slot = (float)((int)(G->vr_sgib_head + G->vr_sgib_used) & (int)255.0f);
	G->vr_sgib_used = G->vr_sgib_used + 1.0f;
	// (taken: VR_SmallGib_Spawn fills it)
	game::ref (G->vr_sgib_ringid, slot) = 0.0f;
	return slot;
}

// vr_smallgibs.qc:306
void VR_SmallGib_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Touch);
	if (E (G->other)->vr_gib && (E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT))
	{
		// another gib in its box (VR_Gib_Touch: a pile's n x n touches a frame)
		return;
	}
	float wasRigid = E (G->self)->vr_rigid;
	float speed = qbi::vlen (E (G->self)->velocity);
	if (G->other != G->world && qbi::cvar_hget (G->cvarh_vr_smallgibs_trace))
	{
		bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_quake_touch,
		                         E (G->self)->vr_sgib_id,
		                         G->time - E (G->self)->vr_sgib,
		                         E (G->other)->classname.bits (),
		                         speed));
	}
	if (!wasRigid && E (G->other)->solid == qk::SOLID_BSP && (speed > 120.0f) && (speed <= 220.0f))
	{
		// (VR_Gib_Touch squishes the faster ones)
		qc::VR_Gib_Squish (G->self, 0.800000012f);
	}
	qc::VR_Gib_Touch ();
	if ((!wasRigid) && E (G->self)->vr_rigid && E (G->self)->vr_sgib_grace)
	{
		game::self ().set (&qfields::vr_rigid, 0.0f);
		game::self ().set (&qfields::vr_sgib_rigidlater, 1.0f);
	}
}

// vr_smallgibs.qc:333
void VR_SmallGib_Rigid (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Rigid);
	g_.set (&qfields::vr_sgib_rigidlater, 0.0f);
	int t0 = QI (E (g_)->vr_gib);
	if (QF (t0) && (QF (t0) != 0.0f) && !E (g_)->vr_rigid && (E (g_)->carry_player == G->world) &&
	    (E (g_)->movetype == qk::MOVETYPE_BOUNCE))
	{
		// (as VR_Gib_Touch would have made it)
		g_.set (&qfields::vr_rigid, 1.0f);
		g_.set (&qfields::vr_spin, qc::VRThrowSpinCapped (E (g_)->avelocity * 0.00870000012f));
		g_.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// vr_smallgibs.qc:346
Ent VR_SmallGib_SpawnAs (glm::vec3 org, glm::vec3 vel, Ent from, float xBrain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_SpawnAs);
	float slot = qc::VR_SmallGib_MakeRoom ();
	if (slot < 0.0f)
	{
		return G->world;
	}
	int g_ = bi::spawn ().ofs ();
	Ent (g_).set (&qfields::classname, qstr::vr_smallgib);
	float smin = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_smallgibs_size_min));
	float smax = qbi::max_ (smin, qbi::cvar_hget (G->cvarh_vr_smallgibs_size_max));
	float t0 = qc::VR_SmallGib_RockSize ();
	float s = t0 * (smin + (qbi::random () * (smax - smin)));
	if (xBrain == 2.0f)
	{
		bi::setmodel (Ent (g_), qstr::progs_vr_tooth_mdl);
		Ent (g_).set (&qfields::vr_sgib_tooth, 1.0f);
		t0 = qbi::max_ (0.200000003f, qbi::cvar_hget (G->cvarh_vr_teeth_size)) * 0.00999999978f;
		s = t0 * qc::VRMetersToUnits ();
	}
	else if (xBrain != 0.0f)
	{
		float k = qbi::floor (qbi::random () * 3.0f);
		bi::setmodel (Ent (g_),
		              Str (k < 1.0f ? qstr::progs_gib_brain1_mdl.id ()
		                            : (k < 2.0f ? qstr::progs_gib_brain2_mdl.id () : qstr::progs_gib_brain3_mdl.id ())));
		// pinkish, greyish
		Ent (g_).set (&qfields::skin, qbi::random () < 0.5f ? 0.0f : 1.0f);
		Ent (g_).set (&qfields::vr_sgib_brain, 1.0f);
		s = s * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_smallgibs_brains_size));
		// the smaller two
	}
	else
	{
		bi::setmodel (Ent (g_), Str (qbi::random () < 0.5f ? qstr::progs_gib1_mdl.id () : qstr::progs_gib3_mdl.id ()));
	}
	glm::vec3 lo = bi::modelbounds (Ent (g_), 0.0f);
	glm::vec3 hi = bi::modelbounds (Ent (g_), 1.0f);
	glm::vec3 d = hi - lo;
	// (a tooth's model is a unit long)
	s = s / qbi::max_ (xBrain == 2.0f ? 0.100000001f : 1.0f, qbi::max_ (d.x, qbi::max_ (d.y, d.z)));
	Ent (g_).set (&qfields::model_scale, glm::vec3 (1.0f, 1.0f, 1.0f) * (s - 1.0f));
	bi::setorigin (Ent (g_), org);
	Ent (g_).set (&qfields::velocity, vel);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (g_).set (&qfields::solid, qk::SOLID_NOT);
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * (qbi::random () * 360.0f);
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (qbi::random () * 360.0f));
	Ent (g_).set (&qfields::angles, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (qbi::random () * 360.0f)));
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * (qc::crandom () * 600.0f);
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (qc::crandom () * 600.0f));
	Ent (g_).set (&qfields::avelocity, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (qc::crandom () * 600.0f)));
	Ent (g_).set (&qfields::ltime, G->time);
	Ent (g_).set (&qfields::flags, 0.0f);
	Ent (g_).set (&qfields::vr_sgib, G->time);
	float t91 = qbi::max_ (0.0500000007f,
	                       qbi::cvar_hget (xBrain != 0.0f ? G->cvarh_vr_smallgibs_brains_mass : G->cvarh_vr_smallgibs_mass));
	Ent (g_).set (&qfields::vr_prop_mass, t91);
	if (xBrain == 2.0f)
	{
		Ent (g_).set (&qfields::vr_prop_mass, qbi::max_ (0.00499999989f, qbi::cvar_hget (G->cvarh_vr_teeth_mass)));
	}
	// (vr_grab_gibs: else a bouncing thing that only fades)
	qc::VR_MakeGibGrabbable (Ent (g_));
	bi::setsize (Ent (g_), lo * s, hi * s);
	if (E (g_)->vr_gib && (xBrain == 2.0f))
	{
		// (no squish, no blood, never sticks to a wall)
		Ent (g_).set (&qfields::touch, game::Fn (fnum::VR_Tooth_Touch));
	}
	else if (E (g_)->vr_gib != 0.0f)
	{
		Ent (g_).set (&qfields::touch, game::Fn (fnum::VR_SmallGib_Touch));
		if (qbi::cvar_hget (G->cvarh_vr_smallgibs_destroy) != 0.0f)
		{
			qc::VR_Gib_MakeDestroyable (Ent (g_), 0.300000012f);
		}
		// it may stick to a ceiling or a wall (vr_gore_stick)
		qc::VR_Gore_WatchFling (Ent (g_));
	}
	float grace = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_grace));
	Ent (g_).set (&qfields::vr_sgib_grace, grace > 0.0f ? G->time + grace : 0.0f);
	Ent (g_).set (&qfields::owner, Ent (grace > 0.0f ? from.ofs () : G->world.ofs ()));
	if (!QI (E (g_)->vr_sgib_grace))
	{
		qc::VR_SmallGib_Rigid (Ent (g_));
	}
	Ent (g_).set (&qfields::vr_sgib_born, G->time);
	Ent (g_).set (&qfields::think, game::Fn (fnum::VR_SmallGib_Think));
	Ent (g_).set (&qfields::nextthink, G->time + qbi::max_ (0.00999999978f, qbi::min_ (grace, 0.5f)));
	G->vr_sgib_serial = G->vr_sgib_serial + 1.0f;
	G->vr_sgib_made = G->vr_sgib_made + 1.0f;
	G->vr_sgib_brains_made = G->vr_sgib_brains_made + (xBrain == 1.0f ? 1.0f : 0.0f);
	G->vr_sgib_live = G->vr_sgib_live + 1.0f;
	Ent (g_).set (&qfields::vr_sgib_id, G->vr_sgib_serial);
	game::ref (G->vr_sgib_ring, slot) = g_;
	game::ref (G->vr_sgib_ringid, slot) = G->vr_sgib_serial;
	return Ent (g_);
}

// vr_smallgibs.qc:433
Ent VR_SmallGib_Spawn (glm::vec3 org, glm::vec3 vel, Ent from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Spawn);
	return qc::VR_SmallGib_SpawnAs (org, vel, from, 0.0f);
}

// vr_smallgibs.qc:439
void VR_SmallGib_Tag (Ent g_, float xSit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Tag);
	if (g_ == G->world)
	{
		return;
	}
	g_.set (&qfields::vr_sgib_sit, xSit);
	g_.set (&qfields::vr_sgib_org, E (g_)->origin);
	if (qbi::cvar_hget (G->cvarh_vr_smallgibs_trace) != 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::sgibtrace_g_made_at_v_situation,
		                         E (g_)->vr_sgib_id,
		                         E (g_)->origin,
		                         xSit,
		                         qbi::vlen (E (g_)->velocity),
		                         E (g_)->velocity,
		                         E (g_)->vr_sgib_grace != 0.0f ? E (g_)->vr_sgib_grace - G->time : 0.0f,
		                         E (g_)->vr_rigid));
	}
	glm::vec3 v = E (g_)->velocity;
	float t0 = game::at (G->vr_sgib_st_n, xSit) + 1.0f;
	game::ref (G->vr_sgib_st_n, xSit) = t0;
	t0 = game::at (G->vr_sgib_st_v, xSit) + v.z;
	game::ref (G->vr_sgib_st_v, xSit) = t0;
	v.z = 0.0f;
	t0 = game::at (G->vr_sgib_st_h, xSit);
	t0 = t0 + qbi::vlen (v);
	game::ref (G->vr_sgib_st_h, xSit) = t0;
}

// vr_smallgibs.qc:460
void VR_SmallGib_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Think);
	if (self->vr_sgib_grace && (G->time >= self->vr_sgib_grace))
	{
		self.set (&qfields::vr_sgib_grace, 0.0f);
		if (self->owner.ofs () != QI (self->carry_player.bits ()) && self->owner != self->carry_letgo)
		{
			self.set (&qfields::owner, G->world);
		}
		qc::VR_SmallGib_Rigid (self);
	}
	if (self->carry_player != G->world)
	{
		self.set (&qfields::vr_sgib_born, G->time);
		self.set (&qfields::vr_sgib_air, 1.0f);
	}
	else if (self->vr_sgib_air != 0.0f)
	{
		if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			self.set (&qfields::vr_sgib_air, 0.0f);
		}
		else
		{
			self.set (&qfields::vr_sgib_born, G->time);
		}
	}
	float life = qbi::cvar_hget (G->cvarh_vr_smallgibs_time);
	if (((self->carry_player != G->world) || (life <= 0.0f)) || G->time < (self->vr_sgib_born + life))
	{
		self.set (&qfields::alpha, 0.0f);
		self.set (&qfields::nextthink, G->time + 0.25f);
		return;
	}
	if (!QI (self->alpha))
	{
		self.set (&qfields::alpha, 1.0f);
	}
	self.set (&qfields::alpha, self->alpha - 0.0500000007f);
	if (self->alpha <= 0.0500000007f)
	{
		bi::dprint (bi::sprintf (qstr::smallgib_d_faded_away_nl, self->vr_sgib_id));
		qc::VR_SmallGib_Remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_smallgibs.qc:515
float VR_SmallGib_Bleeds (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Bleeds);
	if (!QI (qc::VR_Hit_TargetBleeds (targ)))
	{
		// (the one target rule: a gib, no model, a statue, the clean dummy, not a monster nor a player)
		return 0.0f;
	}
	return !(float)((int)E (targ)->flags & (int)qk::FL_CLIENT) || (qbi::cvar_hget (G->cvarh_vr_smallgibs_player) != 0.0f);
}

// (qcidiom2) The monsters' small-gib multipliers by th_die (the death function names the kind), a table instead of the
// 19-compare chain: the first row whose death function e has; its cvar handles, the brains' and the rest.
struct VR_SmallGibRow
{
	int die; // (fnum::)
	float QG_VIEW::*mult, QG_VIEW::*brains;
};
static constexpr VR_SmallGibRow vr_smallgib_rows[] = {
    // clang-format off
	{fnum::army_die, &QG_VIEW::cvarh_vr_smallgibs_mult_grunt, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_grunt},
	{fnum::enf_die, &QG_VIEW::cvarh_vr_smallgibs_mult_enforcer, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_enforcer},
	{fnum::dog_die, &QG_VIEW::cvarh_vr_smallgibs_mult_dog, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_dog},
	{fnum::demon_die, &QG_VIEW::cvarh_vr_smallgibs_mult_fiend, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_fiend},
	{fnum::ogre_die, &QG_VIEW::cvarh_vr_smallgibs_mult_ogre, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_ogre},
	{fnum::knight_die, &QG_VIEW::cvarh_vr_smallgibs_mult_knight, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_knight},
	{fnum::hknight_die, &QG_VIEW::cvarh_vr_smallgibs_mult_hellknight, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_hellknight},
	{fnum::rknight_die, &QG_VIEW::cvarh_vr_smallgibs_mult_hellknight, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_hellknight}, // (MG3's ranged knight)
	{fnum::shalrath_die, &QG_VIEW::cvarh_vr_smallgibs_mult_vore, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_vore},
	{fnum::sham_die, &QG_VIEW::cvarh_vr_smallgibs_mult_shambler, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_shambler},
	{fnum::supsham_die, &QG_VIEW::cvarh_vr_smallgibs_mult_shambler, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_shambler},
	{fnum::wiz_die, &QG_VIEW::cvarh_vr_smallgibs_mult_scrag, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_scrag},
	{fnum::fish_die, &QG_VIEW::cvarh_vr_smallgibs_mult_fish, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_fish},
	{fnum::f_death1, &QG_VIEW::cvarh_vr_smallgibs_mult_fish, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_fish},
	{fnum::gremlin_die, &QG_VIEW::cvarh_vr_smallgibs_mult_gremlin, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_gremlin},
	{fnum::scourge_die, &QG_VIEW::cvarh_vr_smallgibs_mult_scourge, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_scourge},
	{fnum::eel_death, &QG_VIEW::cvarh_vr_smallgibs_mult_eel, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_eel},
    // clang-format on
    // a zombie or a mummy beheaded (vr_decap.qc): as VR_Corpse_Parts reads them (the mummy's row by its classname, below)
    {fnum::VR_Decap_ZombieDie, &QG_VIEW::cvarh_vr_smallgibs_mult_zombie, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_zombie},
    {fnum::zombie_die, &QG_VIEW::cvarh_vr_smallgibs_mult_zombie, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_zombie},
    {fnum::mummy_die, &QG_VIEW::cvarh_vr_smallgibs_mult_mummy, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_mummy},
};
static constexpr VR_SmallGibRow vr_smallgib_mummy =
    {fnum::mummy_die, &QG_VIEW::cvarh_vr_smallgibs_mult_mummy, &QG_VIEW::cvarh_vr_smallgibs_brains_mult_mummy};

// vr_smallgibs.qc:528
float VR_SmallGib_Mult (Ent e, float xBrains)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Mult);
	// if(e == world) return 1;
	if (e == G->world)
		return 1.0f;
	// if(e.vr_sgib_multset) return max(0, xBrains ? e.vr_sgib_brains_mult : e.vr_sgib_mult);
	if (E (e)->vr_sgib_multset != 0.0f)
		return qbi::max_ (0.0f, xBrains != 0.0f ? E (e)->vr_sgib_brains_mult : E (e)->vr_sgib_mult);
	const game::Fn die = E (e)->th_die;
	for (const VR_SmallGibRow& row : vr_smallgib_rows)
	{
		if (die.num () != row.die)
			continue;
		const bool mummy = row.die == fnum::VR_Decap_ZombieDie && QCPP_SEQ (E (e)->classname, qstr::monster_mummy);
		const VR_SmallGibRow& pick = mummy ? vr_smallgib_mummy : row;
		return qbi::max_ (0.0f, qbi::cvar_hget (G->*(xBrains != 0.0f ? pick.brains : pick.mult)));
	}
	// (no known kind) return 1;
	return 1.0f;
}

// vr_smallgibs.qc:576
float VR_SmallGib_Times (float n, float mult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Times);
	if ((n <= 0.0f) || (mult <= 0.0f))
	{
		return 0.0f;
	}
	// if(mult != 1) n = max(1, floor(n * mult + 0.5));
	if (mult != 1.0f)
	{
		n = qbi::max_ (1.0f, qbi::floor ((n * mult) + 0.5f));
	}
	// (qcidiom1) then the platform's share, vr_smallgibs_count_mult (the Standalone preset's 0.6: his call, questspikes2):
	// n times it, its fraction a chance (0.6 of one: one 60% of the hits, none the rest), so the gibs made average 0.6x of
	// the usual (a hit's one or two rounded to at least one would leave them nearly all); 1: as before, no random drawn.
	const float platform = qvr::vr_smallgibs_count_mult.value;
	if (platform != 1.0f)
	{
		n = qbi::floor ((n * qbi::max_ (0.0f, platform)) + qbi::random ());
	}
	return n;
}

// vr_smallgibs.qc:592
void VR_SmallGib_CarryMults (Ent xFrom, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_CarryMults);
	if ((xFrom == G->world) || (xFrom == g_) || E (g_)->vr_sgib_multset)
	{
		return;
	}
	g_.set (&qfields::vr_sgib_mult, qc::VR_SmallGib_Mult (xFrom, 0.0f));
	g_.set (&qfields::vr_sgib_brains_mult, qc::VR_SmallGib_Mult (xFrom, 1.0f));
	g_.set (&qfields::vr_sgib_multset, 1.0f);
}

// vr_smallgibs.qc:618
float VR_SmallGib_Kind (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Kind);
	float t10 = F (80487); // (read before written on a path: the VM's slot)
	float t4, t9;
	float k = G->hit_kind;
	if (G->vr_sgib_flushing != 0.0f)
	{
		// a shotgun blast's (a player's or a grunt's)
		return qk::QVR_SGIB_SHOTS;
	}
	if (k == qk::QVR_HITKIND_SPLASH)
	{
		// (the discharge: lightning)
		if (qc::VR_Hit_Discharge (inflictor, attacker) != 0.0f)
		{
			return qk::QVR_SGIB_OTHER;
		}
		return qk::QVR_SGIB_EXPLOSIONS;
	}
	if (k == qk::QVR_HITKIND_BLEED)
	{
		// a stuck blade's bleeding (his call 2026-11-01)
		return qk::QVR_SGIB_BLADES;
	}
	if ((k == qk::QVR_HITKIND_MELEE) && (G->hit_hand >= 0.0f) && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		float w = (E (attacker)->weapon * (G->hit_hand != 0.0f)) + (E (attacker)->weapon2 * (G->hit_hand == 0.0f));
		if (w == WID_CHAINSAW)
		{
			return qk::QVR_SGIB_SAW;
		}
		if (G->vr_melee_blunt != 0.0f)
		{
			// a pommel, a hilt, a butt (client.qc: the blow's part)
			return qk::QVR_SGIB_BLUNT;
		}
		// if(w == WID_AXE || w == WID_SWORD || w == WID_SUPERAXE)
		t4 = (w == WID_AXE) || (w == WID_SWORD);
		t9 = w == 18.0f;
		if (t4 || t9)
		{
			return qk::QVR_SGIB_BLADES;
		}
		t4 = w == WID_FIST;
		if (QI (t4))
		{
			int t90 = qc::VR_Carry_Held (attacker, G->hit_hand).ofs ();
			t9 = t90 != G->world.ofs ();
		}
		if (t4 && t9)
		{
			// a rock, a brick, a gib in the fist
			return qk::QVR_SGIB_PROPS;
		}
		// a punch, a gun or the crowbar swung, Mjolnir
		return qk::QVR_SGIB_BLUNT;
	}
	if ((k == qk::QVR_HITKIND_MELEE) || (k == qk::QVR_HITKIND_HEADBUTT) || (k == qk::QVR_HITKIND_BASH) ||
	    (k == qk::QVR_HITKIND_SHOVE))
	{
		return qk::QVR_SGIB_BLUNT;
	}
	// (a projectile's hit: its inflictor's kind, below)
	if (qc::VR_Hit_Hitscan () != 0.0f)
	{
		if (QCPP_SNE (G->hit_weapon, qstr::empty) ||
		    (G->hit_hand >= 0.0f && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) &&
		     (((E (attacker)->weapon * (G->hit_hand != 0.0f)) + (E (attacker)->weapon2 * (G->hit_hand == 0.0f))) ==
		      WID_LIGHTNING)))
		{
			// lightning
			return qk::QVR_SGIB_OTHER;
		}
		return qk::QVR_SGIB_SHOTS;
	}
	if (QCPP_SEQ (E (inflictor)->classname, qstr::buzzsaw))
	{
		// Rogue's buzzsaw trap (its own inflictor and attacker): a saw (rogue_buzzsaw.qc)
		return qk::QVR_SGIB_SAW;
	}
	if ((inflictor == G->world) || (inflictor == attacker))
	{
		// a monster's own blow, a kick, a stuck axe's bleeding
		return qk::QVR_SGIB_OTHER;
	}
	int c = E (inflictor)->classname.id ();
	// for(float i = 0; i < VR_SGIB_INFLICTORS_N; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 13.0f))
	{
		// if(c == VR_SGIB_INFLICTORS[i]) { return VR_SGIB_INFLICTOR_KINDS[i]; }
		if (QCPP_SEQ (c, I (g::VR_SGIB_INFLICTORS_ + game::arrayIndex (i, 13))))
		{
			return F (g::VR_SGIB_INFLICTOR_KINDS_ + game::arrayIndex (i, 13));
		}
		i = i + 1.0f;
	}
	if (QCPP_SEQ (c, qstr::thrown_weapon))
	{
		// inflictor.weapon == WID_SUPERAXE) ?
		if ((E (inflictor)->weapon == WID_AXE) || (E (inflictor)->weapon == WID_SWORD) ||
		    (E (inflictor)->weapon == WID_CHAINSAW) || (E (inflictor)->weapon == 18.0f))
		{
			return qk::QVR_SGIB_BLADES;
		}
		return qk::QVR_SGIB_PROPS;
	}
	t4 = E (inflictor)->vr_gib;
	t9 = t4 != 0.0f;
	if (!QI (t9))
	{
		t9 = E (inflictor)->carry_use.bits ();
		if (QI (t9))
		{
			t10 = !E (inflictor)->vr_grenade;
		}
		t9 = t9 && t10;
	}
	if ((t4 || t9) || E (inflictor)->vr_deflect_time > 0.0f)
	{
		// thrown or flung things, a projectile batted back
		return qk::QVR_SGIB_PROPS;
	}
	return qk::QVR_SGIB_OTHER;
}

// vr_smallgibs.qc:699
Str VR_SmallGib_KindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_KindName);
	if ((xKind < qk::QVR_SGIB_SHOTS) || (xKind > qk::QVR_SGIB_SAW))
	{
		return qstr::other;
	}
	// return VR_SGIB_NAMES[xKind];
	return Str (I (g::VR_SGIB_NAMES_ + game::arrayIndex (xKind, 9)));
}

// vr_smallgibs.qc:705
float VR_SmallGib_KindMult (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_KindMult);
	float h = G->cvarh_vr_smallgibs_other;
	if (xKind == qk::QVR_SGIB_SHOTS)
	{
		h = G->cvarh_vr_smallgibs_shots;
	}
	else if (xKind == qk::QVR_SGIB_NAILS)
	{
		h = G->cvarh_vr_smallgibs_nails;
	}
	else if (xKind == qk::QVR_SGIB_BLADES)
	{
		h = G->cvarh_vr_smallgibs_blades;
	}
	else if (xKind == qk::QVR_SGIB_BLUNT)
	{
		h = G->cvarh_vr_smallgibs_blunt;
	}
	else if (xKind == qk::QVR_SGIB_PROPS)
	{
		h = G->cvarh_vr_smallgibs_props;
	}
	else if (xKind == qk::QVR_SGIB_EXPLOSIONS)
	{
		h = G->cvarh_vr_smallgibs_explosions;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (h));
}

// vr_smallgibs.qc:722
float VR_Corpse_DamageKind (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_DamageKind);
	float t5 = F (80490); // (read before written on a path: the VM's slot)
	float t0;
	float k = G->hit_kind;
	if ((k == qk::QVR_HITKIND_HEADBUTT) || (k == qk::QVR_HITKIND_BASH) || (k == qk::QVR_HITKIND_SHOVE))
	{
		return qk::QVR_CDMG_BASH;
	}
	if (k == qk::QVR_HITKIND_BLEED)
	{
		// a thrown axe stuck in it
		return qk::QVR_CDMG_BLADES;
	}
	if ((k == qk::QVR_HITKIND_SPLASH) && (inflictor == attacker) && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		// the lightning gun's discharge under water
		return qk::QVR_CDMG_LIGHTNING;
	}
	// if(inflictor.classname == "vr_burn") (sysdmg: a pure burn by its flags: a burn's ticks, AD's flame)
	{
		const int df = qc::VR_Hit_InflictorFlags (inflictor);
		t0 = (df & dmgf::fire) != 0 && (df & dmgf::noImpulse) != 0;
	}
	if (QI (t0))
	{
		// (vr_burning.qc)
		return qk::QVR_CDMG_FIRE;
	}
	float s = qc::VR_SmallGib_Kind (inflictor, attacker);
	// if(s != QVR_SGIB_BLUNT && s != QVR_SGIB_OTHER) { return VR_SGIB_CDMG[s]; }
	if ((s != qk::QVR_SGIB_BLUNT) && (s != qk::QVR_SGIB_OTHER))
	{
		return F (g::VR_SGIB_CDMG_ + game::arrayIndex (s, 9));
	}
	if (s == qk::QVR_SGIB_BLUNT)
	{
		t0 = ((k == qk::QVR_HITKIND_MELEE) && (G->hit_hand >= 0.0f)) &&
		     (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) && (!G->vr_melee_blunt);
		if (QI (t0))
		{
			t5 = ((E (attacker)->weapon * (G->hit_hand != 0.0f)) + (E (attacker)->weapon2 * (G->hit_hand == 0.0f))) ==
			     WID_FIST;
		}
		t0 = t0 && t5;
		if (QI (t0))
		{
			int t90 = qc::VR_Carry_Held (attacker, G->hit_hand).ofs ();
			t5 = t90 == G->world.ofs ();
		}
		if (t0 && t5)
		{
			return qk::QVR_CDMG_FISTS;
		}
		return qk::QVR_CDMG_BLUNT;
	}
	if (qc::VR_Hit_Hitscan () != 0.0f)
	{
		// (VR_SmallGib_Kind: a hitscan's "other" is lightning: the gun's, Mjolnir's)
		return qk::QVR_CDMG_LIGHTNING;
	}
	// return QVR_CDMG_OTHER;
	return 0.0f;
}

// vr_smallgibs.qc:760
Str VR_Corpse_DamageKindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_DamageKindName);
	if (xKind == qk::QVR_CDMG_SHOTS)
	{
		return qstr::shots;
	}
	if (xKind == qk::QVR_CDMG_NAILS)
	{
		return qstr::nails;
	}
	if (xKind == qk::QVR_CDMG_EXPLOSIONS)
	{
		return qstr::explosions;
	}
	if (xKind == qk::QVR_CDMG_LIGHTNING)
	{
		return qstr::lightning;
	}
	if (xKind == qk::QVR_CDMG_BLUNT)
	{
		return qstr::blunt;
	}
	if (xKind == qk::QVR_CDMG_FISTS)
	{
		return qstr::fists;
	}
	if (xKind == qk::QVR_CDMG_BLADES)
	{
		return qstr::blades;
	}
	if (xKind == qk::QVR_CDMG_CHAINSAW)
	{
		return qstr::chainsaw;
	}
	if (xKind == qk::QVR_CDMG_PROPS)
	{
		return qstr::props;
	}
	if (xKind == qk::QVR_CDMG_FIRE)
	{
		return qstr::fire;
	}
	if (xKind == qk::QVR_CDMG_BASH)
	{
		return qstr::bash;
	}
	return qstr::other;
}

// vr_smallgibs.qc:777
float VR_Corpse_DamageKindMult (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_DamageKindMult);
	float h = G->cvarh_vr_corpse_dmg_other;
	if (xKind == qk::QVR_CDMG_SHOTS)
	{
		h = G->cvarh_vr_corpse_dmg_shots;
	}
	else if (xKind == qk::QVR_CDMG_NAILS)
	{
		h = G->cvarh_vr_corpse_dmg_nails;
	}
	else if (xKind == qk::QVR_CDMG_EXPLOSIONS)
	{
		h = G->cvarh_vr_corpse_dmg_explosions;
	}
	else if (xKind == qk::QVR_CDMG_LIGHTNING)
	{
		h = G->cvarh_vr_corpse_dmg_lightning;
	}
	else if (xKind == qk::QVR_CDMG_BLUNT)
	{
		h = G->cvarh_vr_corpse_dmg_blunt;
	}
	else if (xKind == qk::QVR_CDMG_FISTS)
	{
		h = G->cvarh_vr_corpse_dmg_fists;
	}
	else if (xKind == qk::QVR_CDMG_BLADES)
	{
		h = G->cvarh_vr_corpse_dmg_blades;
	}
	else if (xKind == qk::QVR_CDMG_CHAINSAW)
	{
		h = G->cvarh_vr_corpse_dmg_chainsaw;
	}
	else if (xKind == qk::QVR_CDMG_PROPS)
	{
		h = G->cvarh_vr_corpse_dmg_props;
	}
	else if (xKind == qk::QVR_CDMG_FIRE)
	{
		h = G->cvarh_vr_corpse_dmg_fire;
	}
	else if (xKind == qk::QVR_CDMG_BASH)
	{
		h = G->cvarh_vr_corpse_dmg_bash;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (h));
}

// vr_smallgibs.qc:797
float VR_SmallGib_Situation (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Situation);
	float k = G->hit_kind;
	if (xKind == qk::QVR_SGIB_SAW)
	{
		return qk::QVR_SGIB_SIT_SAW;
	}
	if ((k == qk::QVR_HITKIND_MELEE) || (k == qk::QVR_HITKIND_HEADBUTT) || (k == qk::QVR_HITKIND_BASH) ||
	    (k == qk::QVR_HITKIND_SHOVE))
	{
		return qk::QVR_SGIB_SIT_MELEE;
	}
	if ((xKind == qk::QVR_SGIB_SHOTS) || (xKind == qk::QVR_SGIB_NAILS) || (k == qk::QVR_HITKIND_SHOT))
	{
		return qk::QVR_SGIB_SIT_GUNS;
	}
	if (xKind == qk::QVR_SGIB_EXPLOSIONS)
	{
		return qk::QVR_SGIB_SIT_EXPLOSIONS;
	}
	if ((xKind == qk::QVR_SGIB_BLADES) || (xKind == qk::QVR_SGIB_PROPS))
	{
		return qk::QVR_SGIB_SIT_THROWN;
	}
	return qk::QVR_SGIB_SIT_OTHER;
}

// vr_smallgibs.qc:823
Str VR_SmallGib_SitName (float xSit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_SitName);
	if (xSit == qk::QVR_SGIB_SIT_MELEE)
	{
		return qstr::melee;
	}
	if (xSit == qk::QVR_SGIB_SIT_SAW)
	{
		return qstr::chainsaw;
	}
	if (xSit == qk::QVR_SGIB_SIT_GUNS)
	{
		return qstr::guns;
	}
	if (xSit == qk::QVR_SGIB_SIT_EXPLOSIONS)
	{
		return qstr::explosions;
	}
	if (xSit == qk::QVR_SGIB_SIT_THROWN)
	{
		return qstr::thrown;
	}
	if (xSit == qk::QVR_SGIB_SIT_GIBBED)
	{
		return qstr::gibbing;
	}
	if (xSit == qk::QVR_SGIB_SIT_CORPSE)
	{
		return qstr::corpse_gibbing;
	}
	if (xSit == qk::QVR_SGIB_SIT_BURST)
	{
		return qstr::burst;
	}
	return qstr::other;
}

// vr_smallgibs.qc:837
float VR_SmallGib_SitMult (float xSit, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_SitMult);
	float h, ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509, ternary_77510;
	if (xSit == qk::QVR_SGIB_SIT_MELEE)
	{
		if (xUp != 0.0f)
		{
			ternary = G->cvarh_vr_smallgibs_up_melee;
		}
		else
		{
			ternary = G->cvarh_vr_smallgibs_speed_melee;
		}
		h = ternary;
	}
	else if (xSit == qk::QVR_SGIB_SIT_SAW)
	{
		if (xUp != 0.0f)
		{
			ternary_77503 = G->cvarh_vr_smallgibs_up_saw;
		}
		else
		{
			ternary_77503 = G->cvarh_vr_smallgibs_speed_saw;
		}
		h = ternary_77503;
	}
	else if (xSit == qk::QVR_SGIB_SIT_GUNS)
	{
		if (xUp != 0.0f)
		{
			ternary_77504 = G->cvarh_vr_smallgibs_up_guns;
		}
		else
		{
			ternary_77504 = G->cvarh_vr_smallgibs_speed_guns;
		}
		h = ternary_77504;
	}
	else if (xSit == qk::QVR_SGIB_SIT_EXPLOSIONS)
	{
		if (xUp != 0.0f)
		{
			ternary_77505 = G->cvarh_vr_smallgibs_up_explosions;
		}
		else
		{
			ternary_77505 = G->cvarh_vr_smallgibs_speed_explosions;
		}
		h = ternary_77505;
	}
	else if (xSit == qk::QVR_SGIB_SIT_THROWN)
	{
		if (xUp != 0.0f)
		{
			ternary_77506 = G->cvarh_vr_smallgibs_up_thrown;
		}
		else
		{
			ternary_77506 = G->cvarh_vr_smallgibs_speed_thrown;
		}
		h = ternary_77506;
	}
	else if (xSit == qk::QVR_SGIB_SIT_GIBBED)
	{
		if (xUp != 0.0f)
		{
			ternary_77507 = G->cvarh_vr_smallgibs_up_gibbing;
		}
		else
		{
			ternary_77507 = G->cvarh_vr_smallgibs_speed_gibbing;
		}
		h = ternary_77507;
	}
	else if (xSit == qk::QVR_SGIB_SIT_CORPSE)
	{
		if (xUp != 0.0f)
		{
			ternary_77508 = G->cvarh_vr_smallgibs_up_corpse;
		}
		else
		{
			ternary_77508 = G->cvarh_vr_smallgibs_speed_corpse;
		}
		h = ternary_77508;
	}
	else if (xSit == qk::QVR_SGIB_SIT_BURST)
	{
		if (xUp != 0.0f)
		{
			ternary_77509 = G->cvarh_vr_smallgibs_up_burst;
		}
		else
		{
			ternary_77509 = G->cvarh_vr_smallgibs_speed_burst;
		}
		h = ternary_77509;
	}
	else
	{
		if (xUp != 0.0f)
		{
			ternary_77510 = G->cvarh_vr_smallgibs_up_other;
		}
		else
		{
			ternary_77510 = G->cvarh_vr_smallgibs_speed_other;
		}
		h = ternary_77510;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (h));
}

// vr_smallgibs.qc:852
float VR_SmallGib_Chance (float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Chance);
	float lo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_min_damage));
	float hi = qbi::max_ (lo + 1.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_full_damage));
	if (xDamage < lo)
	{
		return 0.0f;
	}
	return bi::pow (qbi::min_ (1.0f, (xDamage - lo) / (hi - lo)),
	                qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_smallgibs_curve)));
}

// vr_smallgibs.qc:865
glm::vec3 VR_SmallGib_Where (Ent targ, Ent inflictor, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Where);
	glm::vec3 lo = E (targ)->absmin - glm::vec3 (16.0f, 16.0f, 16.0f);
	glm::vec3 hi = E (targ)->absmax + glm::vec3 (16.0f, 16.0f, 16.0f);
	if (qvne (xAt, glm::vec3 (0.0f, 0.0f, 0.0f)) && (xAt.x >= lo.x) && (xAt.x <= hi.x) && (xAt.y >= lo.y) &&
	    (xAt.y <= hi.y) && (xAt.z >= lo.z) && (xAt.z <= hi.z))
	{
		return xAt;
	}
	glm::vec3 p = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	if ((inflictor != G->world) && (inflictor != targ))
	{
		p = E (inflictor)->origin;
		if (qvne (E (inflictor)->absmax, E (inflictor)->absmin))
		{
			p = (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
		}
	}
	p.x = qbi::min_ (E (targ)->absmax.x, qbi::max_ (E (targ)->absmin.x, p.x));
	p.y = qbi::min_ (E (targ)->absmax.y, qbi::max_ (E (targ)->absmin.y, p.y));
	p.z = qbi::min_ (E (targ)->absmax.z - 2.0f, qbi::max_ (E (targ)->absmin.z + 4.0f, p.z));
	return p;
}

// vr_smallgibs.qc:890
glm::vec3 VR_SmallGib_Fling (Ent targ, glm::vec3 xAt, glm::vec3 xBlow, float xSit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Fling);
	glm::vec3 v0;
	glm::vec3 mid = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	glm::vec3 out = xAt - mid;
	out.z = 0.0f;
	if (qbi::vlen (out) < 1.0f)
	{
		out = glm::vec3 (0.0f, 0.0f, 0.0f) - xBlow;
		out.z = 0.0f;
	}
	if (qbi::vlen (out) < 1.0f)
	{
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		out = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ());
	}
	if (((xSit == qk::QVR_SGIB_SIT_MELEE) || (xSit == qk::QVR_SGIB_SIT_SAW)) && qbi::vlen (xBlow) > 0.00100000005f)
	{
		// the actual swing, including upward and downward blows
		out = qbi::normalize (xBlow);
	}
	v0 = qbi::normalize (out);
	glm::vec3 v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
	out = v0 + ((v1 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ())) * 0.200000003f);
	out = qbi::normalize (out);
	float m2u = qc::VRMetersToUnits ();
	float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_speed));
	t0 = t0 * qc::VR_SmallGib_SitMult (xSit, 0.0f);
	v0 = out * ((t0 * m2u) * (0.670000017f + (qbi::random () * 0.670000017f)));
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_up));
	t0 = t0 * qc::VR_SmallGib_SitMult (xSit, 1.0f);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ((t0 * m2u) * (0.670000017f + (qbi::random () * 0.670000017f))));
}

// vr_smallgibs.qc:916
void VR_SmallGib_Tear (Ent targ, glm::vec3 xAt, glm::vec3 xBlow, float n, float xSit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Tear);
	glm::vec3 v0;
	glm::vec3 mid = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	bi::traceline (mid, xAt, 1.0f, targ);
	glm::vec3 at = G->trace_endpos;
	if (G->trace_fraction < 1.0f)
	{
		v0 = qbi::normalize (xAt - mid) * 2.0f;
		at = at - v0;
	}
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v0 = at + v0;
		glm::vec3 v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ();
		v0 = v0 + v1;
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qc::crandom ();
		v0 = v0 + v1;
		QSETV (OFS_RETURN, qc::VR_SmallGib_Fling (targ, at, xBlow, xSit));
		qc::VR_SmallGib_Tag (Ent (QI (qc::VR_SmallGib_Spawn (v0, QV (OFS_RETURN), targ).bits ())), xSit);
		i = i + 1.0f;
	}
}

// vr_smallgibs.qc:933
void VR_SmallGib_Roll (Ent targ, Ent inflictor, Ent attacker, float xDamage, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Roll);
	G->vr_sgib_rolls = G->vr_sgib_rolls + 1.0f;
	G->vr_sgib_rolldmg = G->vr_sgib_rolldmg + xDamage;
	float kind = qc::VR_SmallGib_Kind (inflictor, attacker);
	float quad = E (attacker)->super_damage_finished > G->time;
	float n = 0.0f;
	float chance = 1.0f;
	if (kind == qk::QVR_SGIB_SAW)
	{
		if (G->time < (E (targ)->vr_sgib_sawtime + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_saw_interval))))
		{
			return;
		}
		targ.set (&qfields::vr_sgib_sawtime, G->time);
		n = 1.0f;
	}
	else
	{
		if (!QI (quad))
		{
			float t0 = qc::VR_SmallGib_Chance (xDamage);
			chance = t0 * qc::VR_SmallGib_KindMult (kind);
		}
		if (qbi::random () < chance)
		{
			n = qbi::floor (
			    (xDamage / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_damage_per_gib))) + qbi::random ());
			n = qbi::min_ (qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_per_hit)), qbi::max_ (1.0f, n));
		}
	}
	if (gibblast::direct (targ))
	{
		n = qbi::max_ (n, 2.0f + qbi::floor (qbi::random () * 2.0f)); // (a rocket or a grenade going off on it: always)
	}
	float sit = qc::VR_SmallGib_Situation (kind);
	// its own vr_smallgibs_mult_<monster> (1: as every other monster)
	float mult = qc::VR_SmallGib_Mult (targ, 0.0f);
	n = qc::VR_SmallGib_Times (n, mult);
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		float t1 = qc::VR_SmallGib_KindName (kind).bits ();
		int ternary = quad != 0.0f ? qstr::quad.id () : qstr::empty.id ();
		int t90 = qc::VR_SmallGib_SitName (sit).id ();
		bi::dprint (
		    bi::sprintf (qstr::smallgib_s_hit_for_1f_s, E (targ)->classname.bits (), xDamage, t1, ternary, QF (t90), chance, n));
	}
	if (mult != 1.0f)
	{
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::smallgib_s_s_small_gibs_x, E (targ)->classname.bits (), mult));
		}
	}
	if (n > 0.0f)
	{
		QSETV (OFS_RETURN, qc::VR_SmallGib_Where (targ, inflictor, xAt));
		qc::VR_SmallGib_Tear (targ, QV (OFS_RETURN), G->hit_dir, n, sit);
	}
}

// vr_smallgibs.qc:978
void VR_SmallGib_Hit (Ent targ, Ent inflictor, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Hit);
	float t0 = !qbi::cvar_hget (G->cvarh_vr_smallgibs);
	float t1 = xDamage <= 0.0f;
	if ((t0 || t1) || !qc::VR_SmallGib_Bleeds (targ))
	{
		return;
	}
	if (G->vr_sgib_blast && (inflictor == G->vr_sgib_blastself))
	{
		if (E (targ)->vr_sgib_bmark != G->vr_sgib_blastserial)
		{
			targ.set (&qfields::vr_sgib_bmark, G->vr_sgib_blastserial);
			targ.set (&qfields::vr_sgib_bdmg, 0.0f);
			targ.set (&qfields::vr_sgib_bpos, glm::vec3 (0.0f, 0.0f, 0.0f));
			targ.set (&qfields::vr_sgib_bn, 0.0f);
			targ.set (&qfields::vr_sgib_bnext, G->vr_sgib_blastlist);
			G->vr_sgib_blastlist = targ;
		}
		targ.set (&qfields::vr_sgib_bdmg, E (targ)->vr_sgib_bdmg + xDamage);
		G->vr_sgib_blastinf = inflictor;
		G->vr_sgib_blastby = attacker;
		return;
	}
	if (!QI (qc::VR_Hit_Bleeds (inflictor, attacker)))
	{
		// a slap, a shove or a bash, a burn, the level's tear nothing out (vr_melee_slap, combat.qc VR_Hit_Bloodless)
		return;
	}
	glm::vec3 at = G->hit_pos;
	if ((G->hit_kind == qk::QVR_HITKIND_MELEE) && qvne (G->vr_sgib_at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		at = G->vr_sgib_at;
	}
	qc::VR_SmallGib_Roll (targ, inflictor, attacker, xDamage, at);
}

// vr_smallgibs.qc:1014
void VR_SmallGib_BlastBegin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlastBegin);
	G->vr_sgib_blast = 1.0f;
	G->vr_sgib_blastself = self;
	G->vr_sgib_blastserial = G->vr_sgib_blastserial + 1.0f;
	G->vr_sgib_blastlist = G->world;
}

// vr_smallgibs.qc:1023
void VR_SmallGib_Pellet (Ent e, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Pellet);
	if (!G->vr_sgib_blast || !E (e)->takedamage || (e == G->world))
	{
		return;
	}
	if (E (e)->vr_sgib_bmark != G->vr_sgib_blastserial)
	{
		e.set (&qfields::vr_sgib_bmark, G->vr_sgib_blastserial);
		e.set (&qfields::vr_sgib_bdmg, 0.0f);
		e.set (&qfields::vr_sgib_bpos, glm::vec3 (0.0f, 0.0f, 0.0f));
		e.set (&qfields::vr_sgib_bn, 0.0f);
		e.set (&qfields::vr_sgib_bnext, G->vr_sgib_blastlist);
		G->vr_sgib_blastlist = e;
	}
	e.set (&qfields::vr_sgib_bpos, E (e)->vr_sgib_bpos + xAt);
	e.set (&qfields::vr_sgib_bn, E (e)->vr_sgib_bn + 1.0f);
}

// vr_smallgibs.qc:1042
void VR_SmallGib_BlastEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlastEnd);
	glm::vec3 ternary;
	G->vr_sgib_blast = 0.0f;
	G->vr_sgib_flushing = 1.0f;
	int e = G->vr_sgib_blastlist.ofs ();
	G->vr_sgib_blastlist = G->world;
	while (frame.turn () && (e != G->world.ofs ()))
	{
		int next = E (e)->vr_sgib_bnext.ofs ();
		Ent (e).set (&qfields::vr_sgib_bnext, G->world);
		if (E (e)->vr_sgib_bdmg > 0.0f && qc::VR_SmallGib_Bleeds (Ent (e)))
		{
			if (E (e)->vr_sgib_bn > 0.0f)
			{
				ternary = E (e)->vr_sgib_bpos * (1.0f / E (e)->vr_sgib_bn);
			}
			else
			{
				ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			glm::vec3 at = ternary;
			qc::VR_SmallGib_Roll (Ent (e), G->vr_sgib_blastinf, G->vr_sgib_blastby, E (e)->vr_sgib_bdmg, at);
		}
		Ent (e).set (&qfields::vr_sgib_bdmg, 0.0f);
		e = next;
	}
	G->vr_sgib_flushing = 0.0f;
}

// vr_smallgibs.qc:1068
void VR_SmallGib_Gibbed (Ent self, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Gibbed);
	if (!qbi::cvar_hget (G->cvarh_vr_smallgibs) ||
	    ((float)((int)self->flags & (int)qk::FL_CLIENT) && !qbi::cvar_hget (G->cvarh_vr_smallgibs_player)) ||
	    (((self->th_die == game::Fn (fnum::knight_die)) || (self->th_die == game::Fn (fnum::hknight_die))) &&
	     (float)((int)self->spawnflags & (int)2.0f)))
	{
		return;
	}
	float n = qbi::floor (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_gibbing)) + 0.5f);
	// its own vr_smallgibs_mult_<monster>
	float mult = qc::VR_SmallGib_Mult (self, 0.0f);
	n = qc::VR_SmallGib_Times (n, mult);
	float sit = G->vr_sgib_corpsegib != 0.0f ? qk::QVR_SGIB_SIT_CORPSE : qk::QVR_SGIB_SIT_GIBBED;
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		int t90 = qc::VR_SmallGib_SitName (sit).id ();
		bi::dprint (bi::sprintf (qstr::smallgib_s_gibbed_d_s_nl, self->classname.bits (), n, QF (t90)));
	}
	float m2u = qc::VRMetersToUnits ();
	float sm = qc::VR_SmallGib_SitMult (sit, 0.0f);
	float um = qc::VR_SmallGib_SitMult (sit, 1.0f);
	float speed = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_speed)) * m2u;
	float up = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_up)) * m2u;
	if (gibblast::active ())
		up *= 0.4f; // (gibblast: away from the blast rather than up)
	glm::vec3 mid = (self->absmin + self->absmax) * 0.5f;
	glm::vec3 lo = self->absmin;
	glm::vec3 size = self->absmax - self->absmin;
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		glm::vec3 v0 = lo + (glm::vec3 (1.0f, 0.0f, 0.0f) * (size.x * (0.200000003f + (qbi::random () * 0.600000024f))));
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (size.y * (0.200000003f + (qbi::random () * 0.600000024f))));
		glm::vec3 at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (size.z * (0.300000012f + (qbi::random () * 0.600000024f))));
		glm::vec3 out = at - mid;
		out.z = 0.0f;
		v0 = qbi::normalize (out);
		glm::vec3 v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		out = v0 + ((v1 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ())) * 0.600000024f);
		out.z = 0.0f;
		out = qbi::normalize (out + glm::vec3 (0.00999999978f, 0.0f, 0.0f));
		v0 = qc::VR_Gore_Fling (qc::VelocityForDamage (self, dm)) * 0.600000024f;
		v0 = v0 + ((out * speed) * (0.670000017f + (qbi::random () * 0.670000017f)));
		glm::vec3 v = v0 + ((glm::vec3 (0.0f, 0.0f, 1.0f) * up) * (0.670000017f + (qbi::random () * 0.670000017f)));
		v.x = v.x * sm;
		v.y = v.y * sm;
		v.z = v.z * um;
		qc::VR_SmallGib_Tag (Ent (QI (qc::VR_SmallGib_Spawn (at, v, self).bits ())), sit);
		i = i + 1.0f;
	}
}

// vr_smallgibs.qc:1108
void VR_SmallGib_Burst (glm::vec3 org, glm::vec3 xDir, float xSize, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Burst);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_smallgibs)))
	{
		return;
	}
	float n = qbi::floor ((qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_burst)) * qbi::max_ (1.0f, xSize)) + 0.5f);
	bi::dprint (bi::sprintf (qstr::smallgib_a_gib_burst_d_nl, n));
	qc::VR_SmallGib_BurstOf (org, xDir, n, 0.0f, xFrom);
}

// vr_smallgibs.qc:1122
void VR_SmallGib_BurstOf (glm::vec3 org, glm::vec3 xDir, float n, float xBrain, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BurstOf);
	float mult = qc::VR_SmallGib_Mult (xFrom, xBrain);
	n = qc::VR_SmallGib_Times (n, mult);
	if (mult != 1.0f)
	{
		bi::dprint (bi::sprintf (qstr::smallgib_s_s_s_x_2f,
		                         E (xFrom)->classname.bits (),
		                         xBrain != 0.0f ? qstr::brain_chunks.id () : qstr::small_gibs.id (),
		                         mult,
		                         n));
	}
	float m2u = qc::VRMetersToUnits ();
	float t0 = qbi::max_ (0.0f,
	                      qbi::cvar_hget (xBrain != 0.0f ? G->cvarh_vr_smallgibs_brains_speed : G->cvarh_vr_smallgibs_speed));
	float speed = (t0 * qc::VR_SmallGib_SitMult (qk::QVR_SGIB_SIT_BURST, 0.0f)) * m2u;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (xBrain != 0.0f ? G->cvarh_vr_smallgibs_brains_up : G->cvarh_vr_smallgibs_up));
	float up = (t0 * qc::VR_SmallGib_SitMult (qk::QVR_SGIB_SIT_BURST, 1.0f)) * m2u;
	glm::vec3 along = qvne (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)) ? qbi::normalize (xDir) : glm::vec3 (0.0f, 0.0f, 0.0f);
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		glm::vec3 out = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ());
		v0 = qbi::normalize (out + glm::vec3 (0.00999999978f, 0.0f, 0.0f)) * speed;
		out = (v0 * (0.670000017f + (qbi::random () * 0.670000017f))) + ((along * speed) * 0.5f);
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::crandom ();
		v0 = org + (v0 * 2.0f);
		v0 = v0 + ((glm::vec3 (0.0f, 1.0f, 0.0f) * qc::crandom ()) * 2.0f);
		v0 = v0 + ((glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::random ()) * 2.0f);
		F (OFS_PARM0) = qc::VR_SmallGib_SpawnAs (v0,
		                                         out + ((glm::vec3 (0.0f, 0.0f, 1.0f) * up) *
		                                                (0.670000017f + (qbi::random () * 0.670000017f))),
		                                         G->world,
		                                         xBrain)
		                    .bits ();
		F (OFS_PARM1) = qk::QVR_SGIB_SIT_BURST;
		QCPP_CALL (145280, 2, game::entry<qc::VR_SmallGib_Tag>);
		i = i + 1.0f;
	}
}

// vr_smallgibs.qc:1148
void VR_SmallGib_Brains (glm::vec3 org, glm::vec3 xDir, float xPop, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Brains);
	float ternary;
	int ternary_77509;
	if (!qbi::cvar_hget (G->cvarh_vr_smallgibs) || !qbi::cvar_hget (G->cvarh_vr_smallgibs_brains))
	{
		return;
	}
	if (xPop != 0.0f)
	{
		ternary = G->cvarh_vr_smallgibs_brains_pop;
	}
	else
	{
		ternary = G->cvarh_vr_smallgibs_brains_burst;
	}
	float n = qbi::floor (qbi::max_ (0.0f, qbi::cvar_hget (ternary)) + 0.5f);
	if (xPop != 0.0f)
	{
		ternary_77509 = qstr::a_head_pop.id ();
	}
	else
	{
		ternary_77509 = qstr::a_head_gib_burst.id ();
	}
	bi::dprint (bi::sprintf (qstr::smallgib_brains_d_s_nl, n, ternary_77509));
	qc::VR_SmallGib_BurstOf (org, xDir, n, 1.0f, xFrom);
}

// vr_smallgibs.qc:1170
void VR_SmallGib_Stomp (Ent p, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_Stomp);
	if (!qbi::cvar_hget (G->cvarh_vr_smallgibs_stomp) || (xSpeed < qbi::cvar_hget (G->cvarh_vr_smallgibs_stomp_speed)))
	{
		return;
	}
	glm::vec3 feet = E (p)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (p)->mins.z);
	float n = 0.0f;
	// for(entity g = findradius(feet, VR_SGIB_STOMP_REACH + 24); g; g = g.chain)
	RadiusList inRange (feet, 36.0f);
	int g_ = inRange.next ();
	while (frame.turn () && g_)
	{
		if (!E (g_)->vr_sgib || !E (g_)->vr_sgib_id || E (g_)->vr_sgib_tooth || (E (g_)->carry_player != G->world) ||
		    (E (g_)->absmax.z < (feet.z - qk::VR_SGIB_STOMP_ABOVE)) ||
		    (E (g_)->absmin.z > (feet.z + qk::VR_SGIB_STOMP_BELOW)))
		{
		}
		else
		{
			float gx = qbi::max_ (0.0f, qbi::max_ (E (g_)->absmin.x - feet.x, feet.x - E (g_)->absmax.x));
			float gy = qbi::max_ (0.0f, qbi::max_ (E (g_)->absmin.y - feet.y, feet.y - E (g_)->absmax.y));
			// if(gx * gx + gy * gy > VR_SGIB_STOMP_REACH * VR_SGIB_STOMP_REACH)
			if (((gx * gx) + (gy * gy)) > 144.0f)
			{
			}
			else
			{
				glm::vec3 away = ((E (g_)->absmin + E (g_)->absmax) * 0.5f) - feet;
				away.z = 0.0f;
				qc::VR_Gib_Burst (Ent (g_), qbi::normalize (away) + glm::vec3 (0.0f, 0.0f, 0.5f));
				n = n + 1.0f;
			}
		}
		g_ = inRange.next ();
	}
	if (n > 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::smallgib_d_popped_underfoot_landed_at, n, xSpeed));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
