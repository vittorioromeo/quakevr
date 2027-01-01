// vr_gunprep.cpp -- the weapon models a map precaches only when something in it has them, for Setup's preparation run
// (vr_prepare_server.cpp prepareGuns), which has their shapes cut on the hub. A map's own guns need no list: the engine
// cuts each weapon model as it is precached (vr_box3d_ragdoll.cpp prepareHeldGuns).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/dwell.h"
#include "gview/vr_gunprep.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#include "Zancle/Container/Array.hpp"

namespace
{
using game::Str;

// The weapons with a model of their own from Arcane Dimensions or Dwell (AD_VRModelName, DW_VRModelOf).
constexpr za::Array<float, 3> upgraded {WID_AXE, WID_SUPER_SHOTGUN, WID_LIGHTNING};

constexpr int numADGuns = WID_ADCROSSBOW - WID_ADROCKET + 1;
constexpr int numSwords = static_cast<int> (qk::VR_SWORDKIND_SPEAR); // (the kinds from 1 on)
constexpr int numOwn = static_cast<int> (upgraded.size ());
} // namespace

namespace qc
{

float VR_GunPrep_Count ()
{
	return static_cast<float> (numADGuns + numSwords + 2 * numOwn);
}

// The `k`th one's model, "" when this game has none.
Str VR_GunPrep_Model (float k)
{
	QCPP_FN (VR_GunPrep_Model);
	if (!(k >= 0.0f && k < VR_GunPrep_Count ()))
		return QS ("");
	int at = static_cast<int> (k);
	if (at < numADGuns)
	{
		const float wid = static_cast<float> (WID_ADROCKET + at);
		return qc::VR_Pack_WeaponAvailable (wid) != 0.0f ? qc::WeaponIdToModel (wid, 0.0f) : QS ("");
	}
	at -= numADGuns;
	if (at < numSwords)
	{
		return qc::VR_ADMelee_Model (static_cast<float> (at + 1));
	}
	at -= numSwords;
	const float wid = upgraded[static_cast<za::SizeT> (at % numOwn)];
	return at < numOwn ? qc::AD_VRModelName (wid) : qc::DW_VRModelOf (wid);
}
} // namespace qc
