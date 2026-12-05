// vr_armourstudio.cpp -- the game code of QuakeC's vr_armourstudio.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float last, ternary, t1, t2;
	int p, g_;
	glm::vec3 fw;
	// float last = cvar_hget(cvarh_vr_ad_mounted) ? VR_AM_ROWS : VR_AM_COUNT;
	t1 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
	if (QI (t1))
	{
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	else
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	last = ternary;
	// if(kind < 0 || kind >= last || self.classname != "player")
	t2 = kind >= last;
	if (((kind < 0.0f) || t2) || QCPP_SNE (E (G->self)->classname, qstr::player))
	{
		// return world;
		return G->world;
	}
	// entity p = self;
	p = G->self.ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, p.origin + fw * ahead);
	bi::setorigin (G->self, E (p)->origin + (fw * ahead));
	// self.angles_y = vectoyaw(p.origin - self.origin);
	bi::vectoyaw (E (p)->origin - E (G->self)->origin);
	QSETF (G->self, fld::angles_y, 283199, F (OFS_RETURN));
	// self.weapon = wid;
	game::self ().set (&qfields::weapon, wid);
	// self.weapon2 = wid2;
	game::self ().set (&qfields::weapon2, wid2);
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn (kind);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(g.classname == "" || !(g.flags & FL_MONSTER))
	if (QCPP_SEQ (E (g_)->classname, qstr::empty) || !(float)((int)E (g_)->flags & (int)G->FL_MONSTER_))
	{
		// return world;
		return G->world;
	}
	// g.takedamage = DAMAGE_NO;
	Ent (g_).set (&qfields::takedamage, 0.0f);
	// g.health = 1000;
	Ent (g_).set (&qfields::health, 1000.0f);
	// return g;
	return Ent (g_);
}

// vr_armourstudio.qc:44
void VR_StudioSubject_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_StudioSubject_Remove);
	// if(g.vr_ag_prop)
	if (E (g_)->vr_ag_prop)
	{
		// g.vr_ag_prop.weaponinst = world;
		E (g_)->vr_ag_prop.set (&qfields::weaponinst, G->world);
		// remove(g.vr_ag_prop);
		bi::remove (E (g_)->vr_ag_prop);
	}
	// g.vr_ag_prop = world;
	g_.set (&qfields::vr_ag_prop, G->world);
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// g.vr_ag_prop2.weaponinst = world;
		E (g_)->vr_ag_prop2.set (&qfields::weaponinst, G->world);
		// remove(g.vr_ag_prop2);
		bi::remove (E (g_)->vr_ag_prop2);
	}
	// g.vr_ag_prop2 = world;
	g_.set (&qfields::vr_ag_prop2, G->world);
	// remove(g);
	bi::remove (g_);
	// };
}

// vr_armourstudio.qc:62
Ent VR_ArmourStudio_Spawn (float kind, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ArmourStudio_Spawn);
	// if(vr_as_subject)
	if (G->vr_as_subject)
	{
		// remove(vr_as_subject);
		bi::remove (G->vr_as_subject);
		// vr_as_subject = world;
		G->vr_as_subject = G->world;
	}
	// if(kind < 0)
	if (kind < 0.0f)
	{
		// return world; // (panelstudio: AD's death guard and crossbow knight (4, 5) made too, VR_StudioSubject's own
		// check: only with AD's data loaded; this refused every kind from VR_AM_COUNT, so the Armour Studio's two AD
		// subjects were never made: "no Death Guard made")
		return G->world;
	}
	// vr_as_subject = VR_StudioSubject(kind, ahead, -1, 0);
	G->vr_as_subject = qc::VR_StudioSubject (kind, ahead, -1.0f, 0.0f);
	// return vr_as_subject;
	return G->vr_as_subject;
}

// vr_armourstudio.qc:79
Ent VR_DazzleStudio_Spawn (float kind, float ahead, float wid, float wid2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DazzleStudio_Spawn);
	// if(vr_dzs_subject)
	if (G->vr_dzs_subject)
	{
		// VR_StudioSubject_Remove(vr_dzs_subject);
		qc::VR_StudioSubject_Remove (G->vr_dzs_subject);
		// vr_dzs_subject = world;
		G->vr_dzs_subject = G->world;
	}
	// if(kind < 0)
	if (kind < 0.0f)
	{
		// return world;
		return G->world;
	}
	// vr_dzs_subject = VR_StudioSubject(kind, ahead, wid, wid2);
	G->vr_dzs_subject = qc::VR_StudioSubject (kind, ahead, wid, wid2);
	// if(vr_dzs_subject)
	if (G->vr_dzs_subject)
	{
		// vr_dzs_subject.vr_ag_dazzle_hold = 1;
		G->vr_dzs_subject.set (&qfields::vr_ag_dazzle_hold, 1.0f);
	}
	// return vr_dzs_subject;
	return G->vr_dzs_subject;
}

// vr_armourstudio.qc:105
void VR_AS_BeastHold (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AS_BeastHold);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// };
}

// vr_armourstudio.qc:114
Ent VR_ArmourStudio_SpawnBeast (game::Str mdl, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ArmourStudio_SpawnBeast);
	int t2 = I (84051); // (read before written on a path: the VM's slot)
	int p, g_, t1;
	glm::vec3 fw, ternary, v0;
	// if(vr_as_subject)
	if (G->vr_as_subject)
	{
		// remove(vr_as_subject);
		bi::remove (G->vr_as_subject);
		// vr_as_subject = world;
		G->vr_as_subject = G->world;
	}
	// if(self.classname != "player")
	if (QI (QCPP_SNE (E (G->self)->classname, qstr::player)))
	{
		// return world;
		return G->world;
	}
	// entity p = self;
	p = G->self.ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, p.origin + fw * ahead + (mdl == "progs/wizard.mdl" ? '0 0 24' : '0 0 8'));
	v0 = E (p)->origin + (fw * ahead);
	if (QCPP_SEQ (mdl, qstr::progs_wizard_mdl))
	{
		ternary = glm::vec3 (0.0f, 0.0f, 24.0f);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 8.0f);
	}
	bi::setorigin (G->self, v0 + ternary);
	// self.angles_y = vectoyaw(p.origin - self.origin);
	bi::vectoyaw (E (p)->origin - E (G->self)->origin);
	QSETF (G->self, fld::angles_y, 283317, F (OFS_RETURN));
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// if(mdl == "progs/dog.mdl") { self.classname = "monster_dog"; monster_dog(); }
	if (QCPP_SEQ (mdl, qstr::progs_dog_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_dog);
		qc::monster_dog (game::self ());
		// else if(mdl == "progs/ogre.mdl") { self.classname = "monster_ogre"; monster_ogre(); }
	}
	else if (QCPP_SEQ (mdl, qstr::progs_ogre_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_ogre);
		qc::monster_ogre (game::self ());
		// else if(mdl == "progs/wizard.mdl") { self.classname = "monster_wizard"; monster_wizard(); }
	}
	else if (QCPP_SEQ (mdl, qstr::progs_wizard_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_wizard);
		qc::monster_wizard (game::self ());
		// else if(mdl == "progs/demon.mdl") { self.classname = "monster_demon1"; monster_demon1(); }
	}
	else if (QCPP_SEQ (mdl, qstr::progs_demon_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_demon1);
		qc::monster_demon1 (game::self ());
		// else if(mdl == "progs/shambler.mdl") { self.classname = "monster_shambler"; monster_shambler(); }
	}
	else if (QCPP_SEQ (mdl, qstr::progs_shambler_mdl))
	{
		game::self ().set (&qfields::classname, qstr::monster_shambler);
		qc::monster_shambler (game::self ());
		// else { remove(self); self = p; vr_ar_hold_roll = 0; return world; }
	}
	else
	{
		bi::remove (G->self);
		G->self = Ent (p);
		G->vr_ar_hold_roll = 0.0f;
		return G->world;
		// vr_ar_hold_roll = 0;
	}
	G->vr_ar_hold_roll = 0.0f;
	// entity g = self;
	g_ = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(g.classname == "" || g.model == "")
	t1 = QI (QCPP_SEQ (E (g_)->classname, qstr::empty));
	if (!t1)
	{
		t2 = QI (QCPP_SEQ (E (g_)->model, qstr::empty));
	}
	if (QF (t1) || QF (t2))
	{
		// return world;
		return G->world;
	}
	// g.flags = g.flags | FL_MONSTER; // (VR_AgArmor_SetCmd's wearers)
	Ent (g_).set (&qfields::flags, (float)((int)E (g_)->flags | (int)G->FL_MONSTER_));
	// g.takedamage = DAMAGE_NO;
	Ent (g_).set (&qfields::takedamage, 0.0f);
	// g.health = 1000;
	Ent (g_).set (&qfields::health, 1000.0f);
	// g.think = VR_AS_BeastHold;
	Ent (g_).set (&qfields::think, G->VR_AS_BeastHold);
	// g.nextthink = time + 0.1;
	Ent (g_).set (&qfields::nextthink, G->time + 0.100000001f);
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// vr_as_subject = g;
	G->vr_as_subject = Ent (g_);
	// return g;
	return Ent (g_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_StudioSubject ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_StudioSubject (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void VR_StudioSubject_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_StudioSubject_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ArmourStudio_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ArmourStudio_Spawn (F (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_DazzleStudio_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DazzleStudio_Spawn (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void VR_AS_BeastHold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AS_BeastHold (game::self ());
	QCPP_DONEG ();
}
void VR_ArmourStudio_SpawnBeast ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ArmourStudio_SpawnBeast (game::Str (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
} // namespace qct
