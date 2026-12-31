// cu_w_rockets.cpp -- the game code of QuakeC's copper/cu_w_rockets.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "gview/copper/cu_w_rockets.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_w_rockets.qc:14
void cu_T_GibDownedZombies (glm::vec3 cu_org, float cu_rad)
{
	QCPP_FN (cu_T_GibDownedZombies);
	// not a big enough blast
	if (cu_rad < 72.0f)
	{
		return;
	}
	// (Copper's own walk of the shared chain: a zombie whose end blows something up cuts the rest off, as in Copper)
	SharedChain zombies (
	    qc::cu_findradiusplus (cu_org + glm::vec3 (0.0f, 0.0f, 16.0f), cu_rad, fld::cu_type, QS ("zombie")));
	int cu_head = zombies.next ();
	while (frame.turn () && cu_head)
	{
		// on ground
		float t0 = (float)((int)E (cu_head)->cu_customflags & (int)qk::cu_CFL_KNOCKEDDOWN);
		// can't be hurt otherwise
		float t1 = (t0 != 0.0f) && (E (cu_head)->solid == qk::SOLID_NOT);
		// in sight
		t0 = t0 && t1 && qc::cu_CanDamage (game::self (), Ent (cu_head), cu_org);
		if (QI (t0))
		{
			// close enough to hurt
			t1 = cu_rad - qbi::vlen (E (cu_head)->origin - cu_org);
			t1 = t1 > (0.5f * E (cu_head)->health);
		}
		if (t0 && t1)
		{
			qc::cu_T_Damage (Ent (cu_head),
			                 G->self,
			                 Ent (QI (E (G->self)->cu_trueowner.bits ())),
			                 E (cu_head)->health + 10.0f,
			                 0.0f);
		}
		cu_head = zombies.next ();
	}
}

// copper/cu_w_rockets.qc:40
void cu_T_ExplosiveTouch ()
{
	QCPP_FN (cu_T_ExplosiveTouch);
	if (QCPP_SEQ (E (G->other)->classname, QS ("monster_shambler")))
	{
		qc::cu_BecomeWeakExplosion (game::self ());
		return;
	}
	qc::cu_BecomeExplosion (game::self ());
}

// copper/cu_w_rockets.qc:48
void cu_T_MissileExplode ()
{
	QCPP_FN (cu_T_MissileExplode);
	float cu_damg = 100.0f + (qbi::random () * 20.0f);
	if (E (G->other)->health != 0.0f)
	{
		// cu_T_Damage (other, self, self.cu_trueowner, cu_damg, cu_DMGTYPE_EXPLOSION | cu_DMGTYPE_ZKILL ); // so ogre rockets kill zombies despite being too weak
		qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), cu_damg, 3.0f);
	}
	qc::cu_T_RadiusDamage (G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), 120.0f, G->other, qk::cu_DMGTYPE_EXPLOSION);
}

// copper/cu_w_rockets.qc:62
void cu_T_MissileTouch ()
{
	QCPP_FN (cu_T_MissileTouch);
	// don't explode on owner
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (qc::cu_CheckProjectilePassthru (game::self ()) != 0.0f)
	{
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	qc::cu_T_MissileExplode ();
	glm::vec3 v0 = E (G->self)->origin;
	glm::vec3 v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	qc::cu_T_ExplosiveTouch ();
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
