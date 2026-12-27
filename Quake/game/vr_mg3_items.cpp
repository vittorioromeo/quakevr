// vr_mg3_items.cpp -- the game code of QuakeC's vr_mg3_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "gview/vr_mg3_items.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_armor_shard_touch = 2747;
constexpr int item_armor_shard = 2748;
constexpr int MG3_ring_touch = 2749;
constexpr int MG3_draught_fx = 2750;
constexpr int MG3_DraughtSpawn = 2751;
constexpr int item_draught_insight = 2752;
constexpr int item_draught_stupor = 2753;
constexpr int item_artifact_lavasuit = 2754;
constexpr int MG3_hellknight_head_touch = 2755;
constexpr int MG3_tette_touch = 2756;
constexpr int item_head_hellknight = 2757;
constexpr int MG3_ItemSpawn = 2758;
constexpr int MG3_ItemUnspawn = 2759;
constexpr int MG3_sigil_touch = 2760;
constexpr int MG3_item_sigil = 2761;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_hum1_wav {56864}; // "ambience/hum1.wav"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm items_itembk2_wav {53877}; // "items/itembk2.wav"
constexpr game::StrImm items_suit2_wav {54008}; // "items/suit2.wav"
constexpr game::StrImm items_suit_wav {54007}; // "items/suit.wav"
constexpr game::StrImm lavasuit {56940}; // "Lavasuit"
constexpr game::StrImm mg3_qc_armor_shard_touch {56925}; // "$mg3_qc_armor_shard_touch"
constexpr game::StrImm mg3_qc_newgameplus_item {56943}; // "$mg3_qc_newgameplus_item"
constexpr game::StrImm mg3_qc_ring_of_insight {56934}; // "$mg3_qc_ring_of_insight"
constexpr game::StrImm mg3_qc_ring_of_oblivion {56937}; // "$mg3_qc_ring_of_oblivion"
constexpr game::StrImm mg3_qc_rune1 {56947}; // "$mg3_qc_rune1"
constexpr game::StrImm mg3_qc_rune2 {56948}; // "$mg3_qc_rune2"
constexpr game::StrImm mg3_qc_rune3 {56949}; // "$mg3_qc_rune3"
constexpr game::StrImm mg3_qc_rune4 {56950}; // "$mg3_qc_rune4"
constexpr game::StrImm mg3_selected_bloody_nightmare {55735}; // "$mg3_selected_bloody_nightmare"
constexpr game::StrImm misc_runekey_wav {53968}; // "misc/runekey.wav"
constexpr game::StrImm misc_secret_wav {56845}; // "misc/secret.wav"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm owned_mg3_progs_armorshard_mdl {56927}; // "owned/mg3/progs/armorshard.mdl"
constexpr game::StrImm owned_mg3_progs_gold_ring_mdl {56933}; // "owned/mg3/progs/gold_ring.mdl"
constexpr game::StrImm owned_mg3_progs_lavasuit_mdl {56939}; // "owned/mg3/progs/lavasuit.mdl"
constexpr game::StrImm owned_mg3_progs_onyx_ring_mdl {56936}; // "owned/mg3/progs/onyx_ring.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm progs_armorshard_mdl {56926}; // "progs/armorshard.mdl"
constexpr game::StrImm progs_end1_mdl {53990}; // "progs/end1.mdl"
constexpr game::StrImm progs_end2_mdl {53991}; // "progs/end2.mdl"
constexpr game::StrImm progs_end3_mdl {53992}; // "progs/end3.mdl"
constexpr game::StrImm progs_end4_mdl {53993}; // "progs/end4.mdl"
constexpr game::StrImm progs_g_bunny_mdl {56942}; // "progs/g_bunny.mdl"
constexpr game::StrImm progs_gold_ring_mdl {56932}; // "progs/gold_ring.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_item_h_hellkn_mdl {56945}; // "progs/item_h_hellkn.mdl"
constexpr game::StrImm progs_lavasuit_mdl {56938}; // "progs/lavasuit.mdl"
constexpr game::StrImm progs_onyx_ring_mdl {56935}; // "progs/onyx_ring.mdl"
constexpr game::StrImm progs_suit_mdl {54006}; // "progs/suit.mdl"
constexpr game::StrImm qc_got_item {56941}; // "$qc_got_item"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm the_hell_knight_s_head {56946}; // "the Hell Knight's head"
constexpr game::StrImm vr_mg3_bn_discovered {52669}; // "vr_mg3_bn_discovered"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_items.qc:29
void MG3_armor_shard_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_armor_shard_touch);
	float t0;
	int t1 = I (80793); // (read before written on a path: the VM's slot)
	// if(other.health <= 0 || other.classname != "player" || self.model == string_null) return;
	t0 = E (G->other)->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (G->self)->model, G->string_null));
	}
	if (t0 || QF (t1))
	{
		return;
	}
	// if(other.armortype < 0.3) other.armortype = 0.3;
	if (E (G->other)->armortype < 0.300000012f)
	{
		G->other.set (&qfields::armortype, 0.300000012f);
	}
	// if(other.armorvalue >= 200) return;
	if (E (G->other)->armorvalue >= 200.0f)
	{
		return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// if(!VR_ItemUtil_EntHasItem(other, IID_ARMOR1) && !VR_ItemUtil_EntHasItem(other, IID_ARMOR2) && !VR_ItemUtil_EntHasItem(other, IID_ARMOR3))
	t0 = !qc::VR_ItemUtil_EntHasItem (G->other, G->TRUE_);
	if (QI (t0))
	{
		t1 = QI (!qc::VR_ItemUtil_EntHasItem (G->other, G->VR_ATT_DAGGER_));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!qc::VR_ItemUtil_EntHasItem (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
	}
	if (t0 && QF (t1))
	{
		// VR_ItemUtil_EntAddItem(other, IID_ARMOR1);
		qc::VR_ItemUtil_EntAddItem (G->other, G->TRUE_);
	}
	// other.armorvalue = min(200, other.armorvalue + 5);
	F (OFS_RETURN) = qbi::min_ (200.0f, E (G->other)->armorvalue + 5.0f);
	G->other.set (&qfields::armorvalue, F (OFS_RETURN));
	// if(other.ishuman) sprint(other, "$mg3_qc_armor_shard_touch");
	if (E (G->other)->ishuman != 0.0f)
	{
		qc::sprint (G->other, qstr::mg3_qc_armor_shard_touch);
	}
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic (G->other);
	// sound(other, CHAN_ITEM, "items/armor1.wav", 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_armor1_wav, 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// };
}

/*QUAKED item_armor_shard (0 .5 .8) (-16 -16 0) (16 16 56)
5 armour (green when none is worn), up to 200 (Dawn of the Machine; needs its model).
*/
// vr_mg3_items.qc:47
void item_armor_shard (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_armor_shard);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has("progs/armorshard.mdl") || VR_Has("owned/mg3/progs/armorshard.mdl"), "Dawn of the Machine")) return;
	t0 = qc::VR_Has (qstr::progs_armorshard_mdl);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Has (qstr::owned_mg3_progs_armorshard_mdl);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 || F (OFS_RETURN)), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		return;
	}
	// precache_sound("items/armor1.wav");
	bi::precache_sound (qstr::items_armor1_wav);
	// if(VR_Has("progs/armorshard.mdl"))
	t0 = qc::VR_Has (qstr::progs_armorshard_mdl) != 0.0f;
	if (QI (t0))
	{
		// precache_model("progs/armorshard.mdl");
		bi::precache_model (qstr::progs_armorshard_mdl);
		// setmodel(self, "progs/armorshard.mdl");
		bi::setmodel (self, qstr::progs_armorshard_mdl);
		// else
		// precache_model("owned/mg3/progs/armorshard.mdl");
	}
	else
	{
		bi::precache_model (qstr::owned_mg3_progs_armorshard_mdl);
		// setmodel(self, "owned/mg3/progs/armorshard.mdl");
		bi::setmodel (self, qstr::owned_mg3_progs_armorshard_mdl);
		// self.handtouch = MG3_armor_shard_touch;
	}
	self.set (&qfields::handtouch, G->MG3_armor_shard_touch);
	// setsize(self, '-16 -16 0', '16 16 56');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// StartItem();
	qc::StartItem (self);
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_ARMOUR); // VR: an object as armour is: worn at the torso, or put in a holster or a pouch (items.qc)
	qc::VR_PickupObj_Mark (self, G->TRUE_);
	// };
}

// vr_mg3_items.qc:74
void MG3_ring_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ring_touch);
	const Ent self = game::self ();
	float t2 = F (80793); // (read before written on a path: the VM's slot)
	int t1;
	glm::vec3 from, org;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t1 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t1)
	{
		t2 = E (G->other)->health <= 0.0f;
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		t2 = QCPP_SEQ (self->model, G->string_null);
	}
	if (QF (t1) || t2)
	{
		return;
	}
	// if((self.spawnflags & MG3_RING_OVERRIDE_DEST) && self.target != string_null) { teleport_touch(); return; }
	t1 = QI ((float)((int)self->spawnflags & (int)G->TRUE_));
	t2 = QF (t1) != 0.0f;
	if (QI (t2))
	{
		t2 = QCPP_SNE (self->target, G->string_null);
	}
	if (QF (t1) && t2)
	{
		qc::teleport_touch ();
		return;
	}
	// vector from = other.origin;
	from = E (G->other)->origin;
	// vector org = other.origin;
	org = E (G->other)->origin;
	// org_z = other.origin_z + self.height;
	org.z = E (G->other)->origin.z + self->height;
	// if(self.height < 0) org_z = org_z + 1;
	if (self->height < 0.0f)
	{
		org.z = org.z + 1.0f;
	}
	// setorigin(other, org);
	bi::setorigin (G->other, org);
	// spawn_tfog(org);
	qc::spawn_tfog (org);
	// spawn_tdeath(org, other);
	qc::spawn_tdeath (org, G->other);
	// VR_Carry_Teleported(other, from);
	qc::VR_Carry_Teleported (G->other, from);
	// };
}

// vr_mg3_items.qc:87
void MG3_draught_fx ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_draught_fx);
	int oself;
	// ambientsound(self.origin + '0 0 8', "ambience/hum1.wav", 0.7, ATTN_STATIC);
	bi::ambientsound (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 8.0f),
	                  qstr::ambience_hum1_wav,
	                  0.699999988f,
	                  G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, oself.origin + '0 0 8');
	bi::setorigin (G->self, E (oself)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
	// self.size = '24 24 0';
	game::self ().set (&qfields::size, glm::vec3 (24.0f, 24.0f, 0.0f));
	// self.distance = 48;
	game::self ().set (&qfields::distance, 48.0f);
	// particle_tele();
	qc::particle_tele (game::self ());
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_mg3_items.qc:97
void MG3_DraughtSpawn (Str mdl, Str name, float defheight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DraughtSpawn);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has(mdl), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn (self, qc::VR_Has (mdl), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		return;
	}
	// precache_sound("ambience/hum1.wav");
	bi::precache_sound (qstr::ambience_hum1_wav);
	// precache_model(mdl);
	bi::precache_model (mdl);
	// setmodel(self, mdl);
	bi::setmodel (G->self, mdl);
	// self.netname = name;
	self.set (&qfields::netname, name);
	// setsize(self, '-16 -16 -24', '16 16 32');
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// self.health = 1;
	self.set (&qfields::health, 1.0f);
	// if(!self.height) self.height = defheight;
	if (!QI (self->height))
	{
		self.set (&qfields::height, defheight);
	}
	// self.handtouch = MG3_ring_touch;
	self.set (&qfields::handtouch, G->MG3_ring_touch);
	// if(!(self.spawnflags & MG3_ITEM_SPAWNED)) MG3_draught_fx();
	if (!QI ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
	{
		qc::MG3_draught_fx ();
	}
	// StartItem();
	qc::StartItem (self);
	// };
}

/*QUAKED item_draught_insight (0 .5 .8) (0 0 0) (32 32 32) OVERRIDE_DEST
A ring that moves the player who touches it by "height" (default -2048: down), or with OVERRIDE_DEST to its target
teleport destination (Dawn of the Machine; needs its model).
*/
// vr_mg3_items.qc:115
void item_draught_insight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_draught_insight);
	// void() item_draught_insight = { MG3_DraughtSpawn(VR_ModelOr("progs/gold_ring.mdl", "owned/mg3/progs/gold_ring.mdl"), "$mg3_qc_ring_of_insight", -2048); };
	qc::MG3_DraughtSpawn (Str (QI (qc::VR_ModelOr (qstr::progs_gold_ring_mdl, qstr::owned_mg3_progs_gold_ring_mdl).bits ())),
	                      qstr::mg3_qc_ring_of_insight,
	                      -2048.0f);
}

/*QUAKED item_draught_stupor (0 .5 .8) (0 0 0) (32 32 32) OVERRIDE_DEST
A ring that moves the player who touches it by "height" (default 2048: up), or with OVERRIDE_DEST to its target
teleport destination (Dawn of the Machine; needs its model).
*/
// vr_mg3_items.qc:120
void item_draught_stupor ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_draught_stupor);
	// void() item_draught_stupor = { MG3_DraughtSpawn(VR_ModelOr("progs/onyx_ring.mdl", "owned/mg3/progs/onyx_ring.mdl"), "$mg3_qc_ring_of_oblivion", 2048); };
	qc::MG3_DraughtSpawn (Str (QI (qc::VR_ModelOr (qstr::progs_onyx_ring_mdl, qstr::owned_mg3_progs_onyx_ring_mdl).bits ())),
	                      qstr::mg3_qc_ring_of_oblivion,
	                      2048.0f);
}

/*QUAKED item_artifact_lavasuit (0 .5 .8) (-16 -16 -24) (16 16 32)
The player takes no damage from lava or slime for 30 seconds (Dawn of the Machine; the biosuit's model without its
data).
*/
// vr_mg3_items.qc:129
void item_artifact_lavasuit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_artifact_lavasuit);
	int mdl;
	// string mdl = VR_ModelOr("progs/lavasuit.mdl", VR_ModelOr("owned/mg3/progs/lavasuit.mdl", "progs/suit.mdl"));
	mdl = qc::VR_ModelOr (qstr::progs_lavasuit_mdl,
	                      Str (QI (qc::VR_ModelOr (qstr::owned_mg3_progs_lavasuit_mdl, qstr::progs_suit_mdl).bits ())))
	          .id ();
	// self.handtouch = powerup_touch;
	self.set (&qfields::handtouch, G->powerup_touch);
	// precache_model(mdl);
	bi::precache_model (Str (mdl));
	// precache_sound("items/suit.wav");
	bi::precache_sound (qstr::items_suit_wav);
	// precache_sound("items/suit2.wav");
	bi::precache_sound (qstr::items_suit2_wav);
	// self.noise = "items/suit.wav";
	self.set (&qfields::noise, qstr::items_suit_wav);
	// setmodel(self, mdl);
	bi::setmodel (self, Str (mdl));
	// self.netname = "Lavasuit";
	self.set (&qfields::netname, qstr::lavasuit);
	// self.vr_itemId = IID_SUIT;
	self.set (&qfields::vr_itemId, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// setsize(self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem (self);
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_mg3_items.qc:149
void MG3_hellknight_head_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_hellknight_head_touch);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ (E (G->self)->model, G->string_null);
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	achieve::bloodyNightmare ();
	// bprint("$mg3_selected_bloody_nightmare");
	bi::bprint (qstr::mg3_selected_bloody_nightmare);
	// serverflags = serverflags | MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED;
	G->serverflags = (float)((int)(float)((int)G->serverflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                         (int)G->VR_HANDGUARD_MAIN_);
	// cvar_set("vr_mg3_bn_discovered", "1");
	bi::cvar_set (qstr::vr_mg3_bn_discovered, qstr::n1);
	// skill = 3;
	G->skill = 3.0f;
	// cvar_set("skill", "3");
	bi::cvar_set (qstr::skill, qstr::n3);
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic (G->other);
	// sound(other, CHAN_ITEM, "player/tornoff2.wav", 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::player_tornoff2_wav, 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// };
}

// vr_mg3_items.qc:163
void MG3_tette_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_tette_touch);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ (E (G->self)->model, G->string_null);
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// if(other.ishuman) MG3_sprint_args(other, "$qc_got_item", self.netname);
	if (E (G->other)->ishuman != 0.0f)
	{
		bi::MG3_sprint_args (G->other, qstr::qc_got_item.id (), E (G->self)->netname.bits ());
	}
	// serverflags = serverflags | MG3_SF_TETTE;
	G->serverflags = (float)((int)G->serverflags | (int)G->FL_ONGROUND_);
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic (G->other);
	// sound(other, CHAN_ITEM, "misc/secret.wav", 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::misc_secret_wav, 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// };
}

/*QUAKED item_head_hellknight (0 .5 .8) (-16 -16 -16) (16 16 40)
The hell knight's head: taking it starts Bloody Nightmare (skill 3, harder monsters) and makes it selectable for good
(Dawn of the Machine).
*/
// vr_mg3_items.qc:178
void item_head_hellknight (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_head_hellknight);
	float t0, t1;
	int mdl;
	glm::vec3 v0;
	// if(serverflags & MG3_SF_BN_ACTIVE) {
	if ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// if((serverflags & MG3_SF_BN_NEWGAME) && !(serverflags & MG3_SF_TETTE) && VR_Has("progs/g_bunny.mdl")) {
		t0 = (float)((int)G->serverflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !(float)((int)G->serverflags & (int)G->FL_ONGROUND_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Has (qstr::progs_g_bunny_mdl);
		}
		if (t0 && F (OFS_RETURN))
		{
			// precache_model("progs/g_bunny.mdl");
			bi::precache_model (qstr::progs_g_bunny_mdl);
			// setmodel(self, "progs/g_bunny.mdl");
			bi::setmodel (self, qstr::progs_g_bunny_mdl);
			// self.handtouch = MG3_tette_touch;
			self.set (&qfields::handtouch, G->MG3_tette_touch);
			// self.netname = "$mg3_qc_newgameplus_item";
			self.set (&qfields::netname, qstr::mg3_qc_newgameplus_item);
			// else { // a megahealth instead
			goto s193410;
		}
		// self.classname = "item_health";
		self.set (&qfields::classname, qstr::item_health);
		// self.spawnflags = H_MEGA;
		self.set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// setorigin(self, self.origin + v_right * 16 + v_forward * -16);
		v0 = self->origin + (G->v_right * 16.0f);
		bi::setorigin (self, v0 + (G->v_forward * -16.0f));
		// item_health();
		qc::item_health (self);
		// return;
		return;
	}
	// string mdl = VR_ModelOr("progs/item_h_hellkn.mdl", "progs/h_hellkn.mdl");
	mdl = qc::VR_ModelOr (qstr::progs_item_h_hellkn_mdl, qstr::progs_h_hellkn_mdl).id ();
	// precache_model(mdl);
	bi::precache_model (Str (mdl));
	// precache_sound("player/tornoff2.wav");
	bi::precache_sound (qstr::player_tornoff2_wav);
	// setmodel(self, mdl);
	bi::setmodel (self, Str (mdl));
	// self.netname = "the Hell Knight's head";
	self.set (&qfields::netname, qstr::the_hell_knight_s_head);
	// self.handtouch = MG3_hellknight_head_touch;
	self.set (&qfields::handtouch, G->MG3_hellknight_head_touch);
	// setsize(self, '-16 -16 -16', '16 16 40');
s193410:
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// StartItem();
	qc::StartItem (self);
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_mg3_items.qc:211
void MG3_ItemSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ItemSpawn);
	// item_spawn();
	qc::item_spawn (self);
	// sound(self, CHAN_VOICE, "items/itembk2.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::items_itembk2_wav, 1.0f, G->TRUE_);
	// };
}

// vr_mg3_items.qc:215
void MG3_ItemUnspawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ItemUnspawn);
	// precache_sound("items/itembk2.wav");
	bi::precache_sound (qstr::items_itembk2_wav);
	// item_unspawn();
	qc::item_unspawn (self);
	// self.use = MG3_ItemSpawn;
	self.set (&qfields::use, G->MG3_ItemSpawn);
	// };
}

// vr_mg3_items.qc:225
void MG3_sigil_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_sigil_touch);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ (E (G->self)->model, G->string_null);
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic (G->other);
	// MG_PrintAll(self.netname);
	qc::MG_PrintAll (Str (QI (E (G->self)->netname.bits ())));
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// serverflags = serverflags | self.style;
	G->serverflags = (float)((int)G->serverflags | (int)E (G->self)->style);
	// };
}

// vr_mg3_items.qc:236
void MG3_item_sigil (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_item_sigil);
	float hidden;
	int mdl;
	// float hidden = self.spawnflags & 128;
	hidden = (float)((int)self->spawnflags & (int)128.0f);
	// if(!(self.spawnflags & 15)) self.spawnflags = self.spawnflags | 1;
	if (!QI ((float)((int)self->spawnflags & (int)15.0f)))
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)1.0f));
	}
	// precache_sound("misc/runekey.wav");
	bi::precache_sound (qstr::misc_runekey_wav);
	// self.noise = "misc/runekey.wav";
	self.set (&qfields::noise, qstr::misc_runekey_wav);
	// if(self.spawnflags & 1) { self.style = 1; mdl = "progs/end1.mdl"; self.netname = "$mg3_qc_rune1"; }
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::style, 1.0f);
		mdl = qstr::progs_end1_mdl.id ();
		self.set (&qfields::netname, qstr::mg3_qc_rune1);
		// else if(self.spawnflags & 2) { self.style = 2; mdl = "progs/end2.mdl"; self.netname = "$mg3_qc_rune2"; }
	}
	else if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		self.set (&qfields::style, 2.0f);
		mdl = qstr::progs_end2_mdl.id ();
		self.set (&qfields::netname, qstr::mg3_qc_rune2);
		// else if(self.spawnflags & 4) { self.style = 4; mdl = "progs/end3.mdl"; self.netname = "$mg3_qc_rune3"; }
	}
	else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		self.set (&qfields::style, 4.0f);
		mdl = qstr::progs_end3_mdl.id ();
		self.set (&qfields::netname, qstr::mg3_qc_rune3);
		// else { self.style = 8; mdl = "progs/end4.mdl"; self.netname = "$mg3_qc_rune4"; }
	}
	else
	{
		self.set (&qfields::style, 8.0f);
		mdl = qstr::progs_end4_mdl.id ();
		self.set (&qfields::netname, qstr::mg3_qc_rune4);
		// self.spawnflags = self.style + hidden;
	}
	self.set (&qfields::spawnflags, self->style + hidden);
	// precache_model(mdl);
	bi::precache_model (Str (mdl));
	// setmodel(self, mdl);
	bi::setmodel (self, Str (mdl));
	// self.handtouch = MG3_sigil_touch;
	self.set (&qfields::handtouch, G->MG3_sigil_touch);
	// setsize(self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem (self);
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_armor_shard_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_armor_shard_touch ();
	QCPP_DONEG ();
}
void item_armor_shard ()
{
	float* const qg = qcvm->globals;
	qc::item_armor_shard (game::self ());
	QCPP_DONEG ();
}
void MG3_ring_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ring_touch ();
	QCPP_DONEG ();
}
void MG3_draught_fx ()
{
	float* const qg = qcvm->globals;
	qc::MG3_draught_fx ();
	QCPP_DONEG ();
}
void MG3_DraughtSpawn ()
{
	float* const qg = qcvm->globals;
	qc::MG3_DraughtSpawn (Str (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void item_draught_insight ()
{
	float* const qg = qcvm->globals;
	qc::item_draught_insight ();
	QCPP_DONEG ();
}
void item_draught_stupor ()
{
	float* const qg = qcvm->globals;
	qc::item_draught_stupor ();
	QCPP_DONEG ();
}
void item_artifact_lavasuit ()
{
	float* const qg = qcvm->globals;
	qc::item_artifact_lavasuit (game::self ());
	QCPP_DONEG ();
}
void MG3_hellknight_head_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_hellknight_head_touch ();
	QCPP_DONEG ();
}
void MG3_tette_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_tette_touch ();
	QCPP_DONEG ();
}
void item_head_hellknight ()
{
	float* const qg = qcvm->globals;
	qc::item_head_hellknight (game::self ());
	QCPP_DONEG ();
}
void MG3_ItemSpawn ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ItemSpawn (game::self ());
	QCPP_DONEG ();
}
void MG3_ItemUnspawn ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ItemUnspawn (game::self ());
	QCPP_DONEG ();
}
void MG3_sigil_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_sigil_touch ();
	QCPP_DONEG ();
}
void MG3_item_sigil ()
{
	float* const qg = qcvm->globals;
	qc::MG3_item_sigil (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
