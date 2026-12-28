// vr_armourstudio.cpp -- the game code of QuakeC's vr_armourstudio.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_armourstudio.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_StudioSubject = 4132;
constexpr int VR_StudioSubject_Remove = 4133;
constexpr int VR_ArmourStudio_Spawn = 4134;
constexpr int VR_DazzleStudio_Spawn = 4135;
constexpr int VR_AS_BeastHold = 4136;
constexpr int VR_ArmourStudio_SpawnBeast = 4137;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_shambler_mdl {55478}; // "progs/shambler.mdl"
constexpr game::StrImm progs_wizard_mdl {55481}; // "progs/wizard.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armourstudio.qc:13
Ent VR_StudioSubject (float kind, float ahead, float wid, float wid2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_StudioSubject);
	float last = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f ? qk::VR_AM_ROWS : qk::VR_AM_COUNT;
	if (((kind < 0.0f) || (kind >= last)) || QCPP_SNE (E (G->self)->classname, qstr::player))
	{
		return G->world;
	}
	int p = G->self.ofs ();
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, E (p)->origin + (fw * ahead));
	bi::vectoyaw (E (p)->origin - E (G->self)->origin);
	QSETF (G->self, fld::angles_y, 283199, F (OFS_RETURN));
	game::self ().set (&qfields::weapon, wid);
	game::self ().set (&qfields::weapon2, wid2);
	qc::VR_AM_Spawn (kind);
	int g_ = G->self.ofs ();
	G->self = Ent (p);
	if (QCPP_SEQ (E (g_)->classname, qstr::empty) || !(float)((int)E (g_)->flags & (int)qk::FL_MONSTER))
	{
		return G->world;
	}
	Ent (g_).set (&qfields::takedamage, qk::DAMAGE_NO);
	Ent (g_).set (&qfields::health, 1000.0f);
	return Ent (g_);
}

// vr_armourstudio.qc:44
void VR_StudioSubject_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_StudioSubject_Remove);
	if (E (g_)->vr_ag_prop)
	{
		E (g_)->vr_ag_prop.set (&qfields::weaponinst, G->world);
		bi::remove (E (g_)->vr_ag_prop);
	}
	g_.set (&qfields::vr_ag_prop, G->world);
	if (E (g_)->vr_ag_prop2)
	{
		E (g_)->vr_ag_prop2.set (&qfields::weaponinst, G->world);
		bi::remove (E (g_)->vr_ag_prop2);
	}
	g_.set (&qfields::vr_ag_prop2, G->world);
	bi::remove (g_);
}

// vr_armourstudio.qc:62
Ent VR_ArmourStudio_Spawn (float kind, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ArmourStudio_Spawn);
	if (G->vr_as_subject)
	{
		bi::remove (G->vr_as_subject);
		G->vr_as_subject = G->world;
	}
	if (kind < 0.0f)
	{
		// (panelstudio: AD's death guard and crossbow knight (4, 5) made too, VR_StudioSubject's own
		// check: only with AD's data loaded; this refused every kind from VR_AM_COUNT, so the Armour Studio's two AD
		// subjects were never made: "no Death Guard made")
		return G->world;
	}
	G->vr_as_subject = qc::VR_StudioSubject (kind, ahead, -1.0f, 0.0f);
	return G->vr_as_subject;
}

// vr_armourstudio.qc:79
Ent VR_DazzleStudio_Spawn (float kind, float ahead, float wid, float wid2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DazzleStudio_Spawn);
	if (G->vr_dzs_subject)
	{
		qc::VR_StudioSubject_Remove (G->vr_dzs_subject);
		G->vr_dzs_subject = G->world;
	}
	if (kind < 0.0f)
	{
		return G->world;
	}
	G->vr_dzs_subject = qc::VR_StudioSubject (kind, ahead, wid, wid2);
	if (G->vr_dzs_subject)
	{
		G->vr_dzs_subject.set (&qfields::vr_ag_dazzle_hold, 1.0f);
	}
	return G->vr_dzs_subject;
}

// vr_armourstudio.qc:105
void VR_AS_BeastHold (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AS_BeastHold);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::enemy, G->world);
}

// vr_armourstudio.qc:114
Ent VR_ArmourStudio_SpawnBeast (game::Str mdl, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ArmourStudio_SpawnBeast);
	glm::vec3 ternary;
	if (G->vr_as_subject)
	{
		bi::remove (G->vr_as_subject);
		G->vr_as_subject = G->world;
	}
	if (QI (QCPP_SNE (E (G->self)->classname, qstr::player)))
	{
		return G->world;
	}
	int p = G->self.ofs ();
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	G->self = Ent (bi::spawn ().ofs ());
	glm::vec3 v0 = E (p)->origin + (fw * ahead);
	if (QCPP_SEQ (mdl, qstr::progs_wizard_mdl))
	{
		ternary = glm::vec3 (0.0f, 0.0f, 24.0f);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 8.0f);
	}
	bi::setorigin (G->self, v0 + ternary);
	bi::vectoyaw (E (p)->origin - E (G->self)->origin);
	QSETF (G->self, fld::angles_y, 283317, F (OFS_RETURN));
	G->vr_ar_hold_roll = 1.0f;
	if (QCPP_SEQ (mdl, qstr::progs_dog_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_dog);
		qc::monster_dog (game::self ());
	}
	else if (QCPP_SEQ (mdl, qstr::progs_ogre_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre);
		qc::monster_ogre (game::self ());
	}
	else if (QCPP_SEQ (mdl, qstr::progs_wizard_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_wizard);
		qc::monster_wizard (game::self ());
	}
	else if (QCPP_SEQ (mdl, qstr::progs_demon_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_demon1);
		qc::monster_demon1 (game::self ());
	}
	else if (QCPP_SEQ (mdl, qstr::progs_shambler_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_shambler);
		qc::monster_shambler (game::self ());
	}
	else
	{
		bi::remove (G->self);
		G->self = Ent (p);
		G->vr_ar_hold_roll = 0.0f;
		return G->world;
	}
	G->vr_ar_hold_roll = 0.0f;
	int g_ = G->self.ofs ();
	G->self = Ent (p);
	if (QCPP_SEQ (E (g_)->classname, qstr::empty) || QCPP_SEQ (E (g_)->model, qstr::empty))
	{
		return G->world;
	}
	// (VR_AgArmor_SetCmd's wearers)
	Ent (g_).set (&qfields::flags, (float)((int)E (g_)->flags | (int)qk::FL_MONSTER));
	Ent (g_).set (&qfields::takedamage, qk::DAMAGE_NO);
	Ent (g_).set (&qfields::health, 1000.0f);
	Ent (g_).set (&qfields::think, game::Fn (fnum::VR_AS_BeastHold));
	Ent (g_).set (&qfields::nextthink, G->time + 0.100000001f);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_NONE);
	G->vr_as_subject = Ent (g_);
	return Ent (g_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
