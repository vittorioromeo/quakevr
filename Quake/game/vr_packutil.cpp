// vr_packutil.cpp -- the game code of QuakeC's vr_packutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_packutil.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Ruleset = 339;
constexpr int VR_Pack_Hipnotic = 340;
constexpr int VR_Pack_Rogue = 341;
constexpr int VR_Has = 342;
constexpr int VR_Has4 = 343;
constexpr int VR_ModelOr = 344;
constexpr int VR_StatueFile = 345;
constexpr int VR_SoundOr = 346;
constexpr int VR_Pack_Refresh = 347;
constexpr int VR_Pack_WeaponAvailable = 348;
constexpr int VR_Pack_AmmoAvailable = 349;
constexpr int VR_Pack_WeaponFlags = 350;
constexpr int VR_Pack_ItemAvailable = 351;
constexpr int VR_Pack_KeepBit = 352;
constexpr int VR_Pack_RequireSpawn = 353;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_packutil.qc:15
float VR_Ruleset ()
{
	QCPP_FN (VR_Ruleset);
	// float() VR_Ruleset = { return cvar_hget(cvarh_vr_ruleset); };
	F (OFS_PARM0) = G->cvarh_vr_ruleset;
	QCPP_BUILTIN (82541, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_packutil.qc:21
float VR_Pack_Hipnotic ()
{
	QCPP_FN (VR_Pack_Hipnotic);
	// float() VR_Pack_Hipnotic = { return cvar_hget(cvarh_vr_hipnotic_status) == 1; };
	return float (qbi::cvar_hget (G->cvarh_vr_hipnotic_status) == 1.0f);
}

// vr_packutil.qc:22
float VR_Pack_Rogue ()
{
	QCPP_FN (VR_Pack_Rogue);
	// float() VR_Pack_Rogue = { return cvar_hget(cvarh_vr_rogue_status) == 1; };
	return float (qbi::cvar_hget (G->cvarh_vr_rogue_status) == 1.0f);
}

// vr_packutil.qc:32
float VR_Has (Str xPath)
{
	QCPP_FN (VR_Has);
	// float(string xPath) VR_Has = { return xPath == "" || fileexists(xPath); };
	float t0 = QCPP_SEQ (xPath, QS (""));
	if (!QI (t0))
	{
		bi::fileexists (xPath);
	}
	return t0 || F (OFS_RETURN);
}

// vr_packutil.qc:33
float VR_Has4 (Str a, Str b, Str c, Str d)
{
	QCPP_FN (VR_Has4);
	// float(string a, string b, string c, string d) VR_Has4 = { return VR_Has(a) && VR_Has(b) && VR_Has(c) && VR_Has(d); };
	float t0 = qc::VR_Has (a);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has (b);
	}
	return (t0 && F (OFS_RETURN)) && qc::VR_Has (c) && qc::VR_Has (d);
}

// vr_packutil.qc:36
Str VR_ModelOr (Str xPack, Str xOwn)
{
	QCPP_FN (VR_ModelOr);
	// string(string xPack, string xOwn) VR_ModelOr = { if(fileexists(xPack)) { return xPack; } return xOwn; };
	if (bi::fileexists (xPack) != 0.0f)
	{
		return xPack;
	}
	return xOwn;
}

// vr_packutil.qc:39
Str VR_StatueFile (Str xStatue, Str xOwn)
{
	QCPP_FN (VR_StatueFile);
	// string(string xStatue, string xOwn) VR_StatueFile = { if(!vr_pack_refreshed) { VR_Pack_Refresh(); } if(vr_have_statue) { return xStatue; } return xOwn; };
	if (!QI (G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh ();
	}
	if (G->vr_have_statue != 0.0f)
	{
		return xStatue;
	}
	return xOwn;
}

// vr_packutil.qc:42
Str VR_SoundOr (Str xPack, Str xOwn, Str xPackFile)
{
	QCPP_FN (VR_SoundOr);
	// string(string xPack, string xOwn, string xPackFile) VR_SoundOr = { if(fileexists(xPackFile)) { return xPack; } return xOwn; };
	if (bi::fileexists (xPackFile) != 0.0f)
	{
		return xPack;
	}
	return xOwn;
}

// vr_packutil.qc:57
void VR_Pack_Refresh ()
{
	QCPP_FN (VR_Pack_Refresh);
	G->vr_have_lava = qc::VR_Has (QS ("progs/lspike.mdl"));
	G->vr_have_multirockets = qc::VR_Has4 (QS ("progs/rockup.mdl"), QS ("progs/rockup_d.mdl"), QS (""), QS (""));
	G->vr_have_plasma = qc::VR_Has4 (QS ("progs/plasma.mdl"),
	                                 QS ("sound/plasma/fire.wav"),
	                                 QS ("sound/plasma/flight.wav"),
	                                 QS ("sound/plasma/explode.wav"));
	G->vr_have_wetsuit = qc::VR_Has (QS ("progs/wetsuit.mdl"));
	G->vr_have_empathy = qc::VR_Has4 (QS ("progs/empathy.mdl"),
	                                  QS ("sound/hipitems/empathy.wav"),
	                                  QS ("sound/hipitems/empathy2.wav"),
	                                  QS (""));
	G->vr_have_horn = qc::VR_Has4 (QS ("progs/horn.mdl"), QS ("sound/hipitems/horn.wav"), QS (""), QS (""));
	float t0 = qc::VR_Has4 (QS ("progs/shield.mdl"),
	                        QS ("progs/p_shield.mdl"),
	                        QS ("sound/shield/hit.wav"),
	                        QS ("sound/shield/pickup.wav"));
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has (QS ("sound/shield/fadeout.wav"));
	}
	G->vr_have_shield = t0 && F (OFS_RETURN);
	G->vr_have_belt = qc::VR_Has4 (QS ("progs/beltup.mdl"),
	                               QS ("sound/belt/use.wav"),
	                               QS ("sound/belt/pickup.wav"),
	                               QS ("sound/belt/fadeout.wav"));
	// (Rogue's rumble, else Quake's own misc/quake.wav: rogue_earthq.qc)
	G->vr_have_equake = 1.0f;
	G->vr_have_sphere = qc::VR_Has4 (QS ("progs/sphere.mdl"), QS ("sound/sphere/sphere.wav"), QS (""), QS (""));
	G->vr_have_fireball = qc::VR_Has (QS ("progs/fireball.mdl"));
	G->vr_have_lavarock = qc::VR_Has (QS ("progs/lavarock.mdl"));
	t0 = qc::VR_Has4 (QS ("progs/statgib1.mdl"),
	                  QS ("progs/statgib2.mdl"),
	                  QS ("progs/statgib3.mdl"),
	                  QS ("sound/statue/see.wav"));
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (QS ("sound/statue/idle.wav"),
		                              QS ("sound/statue/pain.wav"),
		                              QS ("sound/statue/death.wav"),
		                              QS (""));
	}
	G->vr_have_statue = t0 && F (OFS_RETURN);
	t0 = qc::VR_Has4 (QS ("progs/ctfbase.mdl"),
	                  QS ("progs/ctfmodel.mdl"),
	                  QS ("sound/misc/flagcap.wav"),
	                  QS ("sound/misc/flagret.wav"));
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has (QS ("sound/misc/flagtk.wav"));
	}
	G->vr_have_ctf = t0 && F (OFS_RETURN);
	G->vr_have_superaxe = qc::VR_Has4 (QS ("owned/mg3/progs/v_hammer.mdl"),
	                                   QS ("owned/mg3/progs/v_hammer_glow.mdl"),
	                                   QS (""),
	                                   QS (""));
	G->vr_pack_refreshed = 1.0f;
}

// vr_packutil.qc:81
float VR_Pack_WeaponAvailable (float wid)
{
	QCPP_FN (VR_Pack_WeaponAvailable);
	// if(wid == WID_SUPERAXE) { if(!vr_pack_refreshed) { VR_Pack_Refresh(); } return vr_have_superaxe; } // (MG3's, read in place)
	if (wid == 18.0f)
	{
		if (!QI (G->vr_pack_refreshed))
		{
			qc::VR_Pack_Refresh ();
		}
		return G->vr_have_superaxe;
	}
	// AD support: AD's soldiers' guns (vr_ad_guns_defs.qc)
	if (qc::VR_IsADGun (wid) != 0.0f)
	{
		return qc::VR_ADGun_Available ();
	}
	return 1.0f;
}

// vr_packutil.qc:89
float VR_Pack_AmmoAvailable (float aid)
{
	QCPP_FN (VR_Pack_AmmoAvailable);
	if (!QI (G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh ();
	}
	if (aid == qk::AID_LAVA_NAILS)
	{
		return G->vr_have_lava;
	}
	if (aid == qk::AID_PLASMA)
	{
		return G->vr_have_plasma;
	}
	// (multi-rockets: the grenade launcher's are Quake VR's own; the rocket launcher's are checked below)
	return 1.0f;
}

// vr_packutil.qc:98
float VR_Pack_WeaponFlags (float wid, float flags)
{
	QCPP_FN (VR_Pack_WeaponFlags);
	if (!QI (G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh ();
	}
	float t0 = (wid == WID_NAILGUN) || (wid == WID_SUPER_NAILGUN) || (wid == WID_NAILPISTOL);
	bool t1 = !G->vr_have_lava;
	if (((t0 && t1) || ((wid == WID_ROCKET_LAUNCHER) && (!G->vr_have_multirockets))) ||
	    ((wid == WID_LIGHTNING) && (!G->vr_have_plasma)))
	{
		return flags - (float)((int)flags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
	}
	return flags;
}

// vr_packutil.qc:109
float VR_Pack_ItemAvailable (float iid)
{
	QCPP_FN (VR_Pack_ItemAvailable);
	if (!QI (G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh ();
	}
	if (iid == qk::IID_WETSUIT)
	{
		return G->vr_have_wetsuit;
	}
	if (iid == qk::IID_EMPATHY_SHIELDS)
	{
		return G->vr_have_empathy;
	}
	if (iid == qk::IID_HORN_OF_CONJURING)
	{
		return G->vr_have_horn;
	}
	if ((iid == qk::IID_LAVA_NAILGUN) || (iid == qk::IID_LAVA_SUPER_NAILGUN) || (iid == qk::IID_LAVA_NAILS))
	{
		return G->vr_have_lava;
	}
	if (iid == qk::IID_MULTI_ROCKET)
	{
		return G->vr_have_multirockets;
	}
	if ((iid == qk::IID_PLASMA_GUN) || (iid == qk::IID_PLASMA_AMMO))
	{
		return G->vr_have_plasma;
	}
	if (iid == qk::IID_SHIELD)
	{
		return G->vr_have_shield;
	}
	if (iid == qk::IID_ANTIGRAV)
	{
		return G->vr_have_belt;
	}
	if (iid == qk::IID_EARTHQUAKE)
	{
		return G->vr_have_equake;
	}
	if (iid == qk::IID_V_SPHERE)
	{
		return G->vr_have_sphere;
	}
	// (Mjolnir, the proximity and laser cannons, the grapple, the multi-grenade, the multi-rocket ammo box)
	return 1.0f;
}

// vr_packutil.qc:126
float VR_Pack_KeepBit (float bits, float bit, float iid)
{
	QCPP_FN (VR_Pack_KeepBit);
	if (qc::VR_Pack_ItemAvailable (iid) != 0.0f)
	{
		return bits;
	}
	return bits - (float)((int)bits & (int)bit);
}

// vr_packutil.qc:132
float VR_Pack_RequireSpawn (Ent self, float available, Str pack)
{
	QCPP_FN (VR_Pack_RequireSpawn);
	if (available != 0.0f)
	{
		return 1.0f;
	}
	bi::dprint (bi::sprintf (QS ("VR: unavailable %s entity %s skipped\n"), pack, self->classname.bits ()));
	bi::remove (self);
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
