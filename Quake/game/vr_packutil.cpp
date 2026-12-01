// vr_packutil.cpp -- the game code of QuakeC's vr_packutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_packutil.h"
#include "game_fields.h"
#include "game_ent.h"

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
using game::FnFrame;
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_packutil.qc:15
float VR_Ruleset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ruleset);
	// float() VR_Ruleset = { return cvar_hget(cvarh_vr_ruleset); };
	F(OFS_PARM0) = G->cvarh_vr_ruleset;
	QCPP_BUILTIN(82541, 1, 241); // cvar_hget
	return F(OFS_RETURN);
}

// vr_packutil.qc:21
float VR_Pack_Hipnotic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_Hipnotic);
	float t0;
	// float() VR_Pack_Hipnotic = { return cvar_hget(cvarh_vr_hipnotic_status) == 1; };
	t0 = qbi::cvar_hget(G->cvarh_vr_hipnotic_status) == 1.0f;
	return t0;
}

// vr_packutil.qc:22
float VR_Pack_Rogue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_Rogue);
	float t0;
	// float() VR_Pack_Rogue = { return cvar_hget(cvarh_vr_rogue_status) == 1; };
	t0 = qbi::cvar_hget(G->cvarh_vr_rogue_status) == 1.0f;
	return t0;
}

// vr_packutil.qc:32
float VR_Has (Str xPath)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Has);
	float t0;
	// float(string xPath) VR_Has = { return xPath == "" || fileexists(xPath); };
	t0 = QCPP_SEQ(xPath, QSTR(53425, ""));
	if (!QI(t0))
	{
		bi::fileexists (xPath);
	}
	return t0 || F(OFS_RETURN);
}

// vr_packutil.qc:33
float VR_Has4 (Str a, Str b, Str c, Str d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Has4);
	float t0;
	// float(string a, string b, string c, string d) VR_Has4 = { return VR_Has(a) && VR_Has(b) && VR_Has(c) && VR_Has(d); };
	t0 = qc::VR_Has(a);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has(b);
	}
	t0 = (t0 && F(OFS_RETURN)) && qc::VR_Has(c);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Has(d);
	}
	return t0 && F(OFS_RETURN);
}

// vr_packutil.qc:36
int VR_ModelOr (Str xPack, Str xOwn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ModelOr);
	bool t0;
	// string(string xPack, string xOwn) VR_ModelOr = { if(fileexists(xPack)) { return xPack; } return xOwn; };
	t0 = bi::fileexists (xPack) != 0.0f;
	if (t0)
	{
		return xPack.id ();
	}
	return xOwn.id ();
}

// vr_packutil.qc:39
int VR_StatueFile (Str xStatue, Str xOwn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_StatueFile);
	// string(string xStatue, string xOwn) VR_StatueFile = { if(!vr_pack_refreshed) { VR_Pack_Refresh(); } if(vr_have_statue) { return xStatue; } return xOwn; };
	if (!QI(G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh();
	}
	if (G->vr_have_statue != 0.0f)
	{
		return xStatue.id ();
	}
	return xOwn.id ();
}

// vr_packutil.qc:42
int VR_SoundOr (Str xPack, Str xOwn, Str xPackFile)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SoundOr);
	bool t0;
	// string(string xPack, string xOwn, string xPackFile) VR_SoundOr = { if(fileexists(xPackFile)) { return xPack; } return xOwn; };
	t0 = bi::fileexists (xPackFile) != 0.0f;
	if (t0)
	{
		return xPack.id ();
	}
	return xOwn.id ();
}

// vr_packutil.qc:57
void VR_Pack_Refresh ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_Refresh);
	float t0;
	// vr_have_lava = VR_Has("progs/lspike.mdl");
	G->vr_have_lava = qc::VR_Has(Str (QSTR(53426, "progs/lspike.mdl")));
	// vr_have_multirockets = VR_Has4("progs/rockup.mdl", "progs/rockup_d.mdl", "", "");
	G->vr_have_multirockets = qc::VR_Has4(Str (QSTR(53427, "progs/rockup.mdl")), Str (QSTR(53428, "progs/rockup_d.mdl")), Str (QSTR(53425, "")), Str (QSTR(53425, "")));
	// vr_have_plasma = VR_Has4("progs/plasma.mdl", "sound/plasma/fire.wav", "sound/plasma/flight.wav", "sound/plasma/explode.wav");
	G->vr_have_plasma = qc::VR_Has4(Str (QSTR(53429, "progs/plasma.mdl")), Str (QSTR(53430, "sound/plasma/fire.wav")), Str (QSTR(53431, "sound/plasma/flight.wav")), Str (QSTR(53432, "sound/plasma/explode.wav")));
	// vr_have_wetsuit = VR_Has("progs/wetsuit.mdl");
	G->vr_have_wetsuit = qc::VR_Has(Str (QSTR(53433, "progs/wetsuit.mdl")));
	// vr_have_empathy = VR_Has4("progs/empathy.mdl", "sound/hipitems/empathy.wav", "sound/hipitems/empathy2.wav", "");
	G->vr_have_empathy = qc::VR_Has4(Str (QSTR(53434, "progs/empathy.mdl")), Str (QSTR(53435, "sound/hipitems/empathy.wav")), Str (QSTR(53436, "sound/hipitems/empathy2.wav")), Str (QSTR(53425, "")));
	// vr_have_horn = VR_Has4("progs/horn.mdl", "sound/hipitems/horn.wav", "", "");
	G->vr_have_horn = qc::VR_Has4(Str (QSTR(53437, "progs/horn.mdl")), Str (QSTR(53438, "sound/hipitems/horn.wav")), Str (QSTR(53425, "")), Str (QSTR(53425, "")));
	// vr_have_shield = (VR_Has4("progs/shield.mdl", "progs/p_shield.mdl", "sound/shield/hit.wav", "sound/shield/pickup.wav") &&
	t0 = qc::VR_Has4(Str (QSTR(53439, "progs/shield.mdl")), Str (QSTR(53440, "progs/p_shield.mdl")), Str (QSTR(53441, "sound/shield/hit.wav")), Str (QSTR(53442, "sound/shield/pickup.wav")));
	if (t0 != 0.0f)
	{
		// VR_Has("sound/shield/fadeout.wav"));
		F(OFS_RETURN) = qc::VR_Has(Str (QSTR(53443, "sound/shield/fadeout.wav")));
	}
	G->vr_have_shield = t0 && F(OFS_RETURN);
	// vr_have_belt = VR_Has4("progs/beltup.mdl", "sound/belt/use.wav", "sound/belt/pickup.wav", "sound/belt/fadeout.wav");
	G->vr_have_belt = qc::VR_Has4(Str (QSTR(53444, "progs/beltup.mdl")), Str (QSTR(53445, "sound/belt/use.wav")), Str (QSTR(53446, "sound/belt/pickup.wav")), Str (QSTR(53447, "sound/belt/fadeout.wav")));
	// vr_have_equake = TRUE; // (Rogue's rumble, else Quake's own misc/quake.wav: rogue_earthq.qc)
	G->vr_have_equake = G->TRUE_;
	// vr_have_sphere = VR_Has4("progs/sphere.mdl", "sound/sphere/sphere.wav", "", "");
	G->vr_have_sphere = qc::VR_Has4(Str (QSTR(53448, "progs/sphere.mdl")), Str (QSTR(53449, "sound/sphere/sphere.wav")), Str (QSTR(53425, "")), Str (QSTR(53425, "")));
	// vr_have_fireball = VR_Has("progs/fireball.mdl");
	G->vr_have_fireball = qc::VR_Has(Str (QSTR(53450, "progs/fireball.mdl")));
	// vr_have_lavarock = VR_Has("progs/lavarock.mdl");
	G->vr_have_lavarock = qc::VR_Has(Str (QSTR(53451, "progs/lavarock.mdl")));
	// vr_have_statue = (VR_Has4("progs/statgib1.mdl", "progs/statgib2.mdl", "progs/statgib3.mdl", "sound/statue/see.wav") &&
	t0 = qc::VR_Has4(Str (QSTR(53452, "progs/statgib1.mdl")), Str (QSTR(53453, "progs/statgib2.mdl")), Str (QSTR(53454, "progs/statgib3.mdl")), Str (QSTR(53455, "sound/statue/see.wav")));
	if (t0 != 0.0f)
	{
		// VR_Has4("sound/statue/idle.wav", "sound/statue/pain.wav", "sound/statue/death.wav", ""));
		F(OFS_RETURN) = qc::VR_Has4(Str (QSTR(53456, "sound/statue/idle.wav")), Str (QSTR(53457, "sound/statue/pain.wav")), Str (QSTR(53458, "sound/statue/death.wav")), Str (QSTR(53425, "")));
	}
	G->vr_have_statue = t0 && F(OFS_RETURN);
	// vr_have_ctf = (VR_Has4("progs/ctfbase.mdl", "progs/ctfmodel.mdl", "sound/misc/flagcap.wav", "sound/misc/flagret.wav") &&
	t0 = qc::VR_Has4(Str (QSTR(53459, "progs/ctfbase.mdl")), Str (QSTR(53460, "progs/ctfmodel.mdl")), Str (QSTR(53461, "sound/misc/flagcap.wav")), Str (QSTR(53462, "sound/misc/flagret.wav")));
	if (t0 != 0.0f)
	{
		// VR_Has("sound/misc/flagtk.wav"));
		F(OFS_RETURN) = qc::VR_Has(Str (QSTR(53463, "sound/misc/flagtk.wav")));
	}
	G->vr_have_ctf = t0 && F(OFS_RETURN);
	// vr_have_superaxe = VR_Has4("owned/mg3/progs/v_hammer.mdl", "owned/mg3/progs/v_hammer_glow.mdl", "", "");
	G->vr_have_superaxe = qc::VR_Has4(Str (QSTR(53464, "owned/mg3/progs/v_hammer.mdl")), Str (QSTR(53465, "owned/mg3/progs/v_hammer_glow.mdl")), Str (QSTR(53425, "")), Str (QSTR(53425, "")));
	// vr_pack_refreshed = TRUE;
	G->vr_pack_refreshed = G->TRUE_;
	// };
}

// vr_packutil.qc:81
float VR_Pack_WeaponAvailable (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_WeaponAvailable);
	bool t0;
	// if(wid == WID_SUPERAXE) { if(!vr_pack_refreshed) { VR_Pack_Refresh(); } return vr_have_superaxe; } // (MG3's, read in place)
	if (wid == 18.0f)
	{
		if (!QI(G->vr_pack_refreshed))
		{
			qc::VR_Pack_Refresh();
		}
		return G->vr_have_superaxe;
	}
	// if(VR_IsADGun(wid)) { return VR_ADGun_Available(); } // AD support: AD's soldiers' guns (vr_ad_guns_defs.qc)
	t0 = qc::VR_IsADGun(wid) != 0.0f;
	if (t0)
	{
		return qc::VR_ADGun_Available();
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_packutil.qc:89
float VR_Pack_AmmoAvailable (float aid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_AmmoAvailable);
	// if(!vr_pack_refreshed) { VR_Pack_Refresh(); }
	if (!QI(G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh();
	}
	// if(aid == AID_LAVA_NAILS) { return vr_have_lava; }
	if (aid == G->AID_LAVA_NAILS_)
	{
		return G->vr_have_lava;
	}
	// if(aid == AID_PLASMA) { return vr_have_plasma; }
	if (aid == G->AID_PLASMA_)
	{
		return G->vr_have_plasma;
	}
	// return TRUE; // (multi-rockets: the grenade launcher's are Quake VR's own; the rocket launcher's are checked below)
	return G->TRUE_;
}

// vr_packutil.qc:98
float VR_Pack_WeaponFlags (float wid, float flags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_WeaponFlags);
	float t0;
	bool t1;
	// if(!vr_pack_refreshed) { VR_Pack_Refresh(); }
	if (!QI(G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh();
	}
	// if(((wid == WID_NAILGUN || wid == WID_SUPER_NAILGUN || wid == WID_NAILPISTOL) && !vr_have_lava) ||
	t0 = (wid == 6.0f) || (wid == 7.0f);
	t0 = t0 || (wid == 29.0f);
	t1 = !G->vr_have_lava;
	t0 = t0 && t1;
	if (!QI(t0))
	{
		// (wid == WID_ROCKET_LAUNCHER && !vr_have_multirockets) || (wid == WID_LIGHTNING && !vr_have_plasma))
		t1 = (wid == 10.0f) && (!G->vr_have_multirockets);
	}
	if ((t0 || t1) || ((wid == 11.0f) && (!G->vr_have_plasma)))
	{
		// return flags - (flags & QVR_WPNFLAG_USE_SECONDARY_AMMO);
		return flags - (float)((int)flags & (int)G->TRUE_);
	}
	// return flags;
	return flags;
}

// vr_packutil.qc:109
float VR_Pack_ItemAvailable (float iid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_ItemAvailable);
	bool t0;
	// if(!vr_pack_refreshed) { VR_Pack_Refresh(); }
	if (!QI(G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh();
	}
	// if(iid == IID_WETSUIT) { return vr_have_wetsuit; }
	if (iid == G->IID_WETSUIT_)
	{
		return G->vr_have_wetsuit;
	}
	// if(iid == IID_EMPATHY_SHIELDS) { return vr_have_empathy; }
	if (iid == G->IID_EMPATHY_SHIELDS_)
	{
		return G->vr_have_empathy;
	}
	// if(iid == IID_HORN_OF_CONJURING) { return vr_have_horn; }
	if (iid == G->IID_HORN_OF_CONJURING_)
	{
		return G->vr_have_horn;
	}
	// if(iid == IID_LAVA_NAILGUN || iid == IID_LAVA_SUPER_NAILGUN || iid == IID_LAVA_NAILS) { return vr_have_lava; }
	t0 = (iid == G->IID_LAVA_NAILGUN_) || (iid == G->IID_LAVA_SUPER_NAILGUN_);
	if (t0 || (iid == G->IID_LAVA_NAILS_))
	{
		return G->vr_have_lava;
	}
	// if(iid == IID_MULTI_ROCKET) { return vr_have_multirockets; }
	if (iid == G->IID_MULTI_ROCKET_)
	{
		return G->vr_have_multirockets;
	}
	// if(iid == IID_PLASMA_GUN || iid == IID_PLASMA_AMMO) { return vr_have_plasma; }
	if ((iid == G->IID_PLASMA_GUN_) || (iid == G->IID_PLASMA_AMMO_))
	{
		return G->vr_have_plasma;
	}
	// if(iid == IID_SHIELD) { return vr_have_shield; }
	if (iid == G->IID_SHIELD_)
	{
		return G->vr_have_shield;
	}
	// if(iid == IID_ANTIGRAV) { return vr_have_belt; }
	if (iid == G->IID_ANTIGRAV_)
	{
		return G->vr_have_belt;
	}
	// if(iid == IID_EARTHQUAKE) { return vr_have_equake; }
	if (iid == G->IID_EARTHQUAKE_)
	{
		return G->vr_have_equake;
	}
	// if(iid == IID_V_SPHERE) { return vr_have_sphere; }
	if (iid == G->IID_V_SPHERE_)
	{
		return G->vr_have_sphere;
	}
	// return TRUE; // (Mjolnir, the proximity and laser cannons, the grapple, the multi-grenade, the multi-rocket ammo box)
	return G->TRUE_;
}

// vr_packutil.qc:126
float VR_Pack_KeepBit (float bits, float bit, float iid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_KeepBit);
	float t0;
	// if(VR_Pack_ItemAvailable(iid)) { return bits; }
	t0 = qc::VR_Pack_ItemAvailable(iid) != 0.0f;
	if (QI(t0))
	{
		return bits;
	}
	// return bits - (bits & bit);
	return bits - (float)((int)bits & (int)bit);
}

// vr_packutil.qc:132
float VR_Pack_RequireSpawn (float available, Str pack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Pack_RequireSpawn);
	const Ent self = game::self ();
	// if(available) { return TRUE; }
	if (available != 0.0f)
	{
		return G->TRUE_;
	}
	// dprint(sprintf("VR: unavailable %s entity %s skipped\n", pack, self.classname));
	bi::dprint (bi::sprintf (QSTRS(53466, "VR: unavailable %s entity %s skipped\n"), pack, self->classname.bits ()));
	// remove(self);
	bi::remove (G->self);
	// return FALSE;
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Ruleset ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Ruleset ();
}
void VR_Pack_Hipnotic ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Pack_Hipnotic ();
}
void VR_Pack_Rogue ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Pack_Rogue ();
}
void VR_Has ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Has (Str (I(OFS_PARM0)));
}
void VR_Has4 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Has4 (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)), Str (I(OFS_PARM3)));
}
void VR_ModelOr ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ModelOr (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)));
}
void VR_StatueFile ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_StatueFile (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)));
}
void VR_SoundOr ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_SoundOr (Str (I(OFS_PARM0)), Str (I(OFS_PARM1)), Str (I(OFS_PARM2)));
}
void VR_Pack_Refresh ()
{
	float *const qg = qcvm->globals;
	qc::VR_Pack_Refresh ();
	QCPP_DONEG();
}
void VR_Pack_WeaponAvailable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Pack_WeaponAvailable (F(OFS_PARM0));
}
void VR_Pack_AmmoAvailable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Pack_AmmoAvailable (F(OFS_PARM0));
}
void VR_Pack_WeaponFlags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Pack_WeaponFlags (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Pack_ItemAvailable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Pack_ItemAvailable (F(OFS_PARM0));
}
void VR_Pack_KeepBit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Pack_KeepBit (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Pack_RequireSpawn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Pack_RequireSpawn (F(OFS_PARM0), Str (I(OFS_PARM1)));
}
} // namespace qct
